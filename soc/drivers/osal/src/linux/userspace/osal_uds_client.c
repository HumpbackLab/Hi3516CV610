/*
 * Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include <sys/mman.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/select.h>
#include <sys/prctl.h>
#include <stdarg.h>
#include <errno.h>
#include <stdint.h>
#include <pthread.h>
#include <signal.h>
#include <poll.h>
#include "securec.h"
#include "ot_osal_user.h"
#include "osal_ioctl.h"
#include "osal_uds.h"
#include "osal_inner.h"

static unsigned int g_msg_seq = 0;
static pthread_t g_heartbeat_thread = 0;
static int g_heartbeat_running = 0;

/* ======================= UDS connection pool =======================
 * Purpose: cap the number of UDS connections (and hence server-side
 * server_process threads) at UDS_POOL_MAX instead of growing one per
 * calling thread (previously TLS-per-thread).
 *
 * Design:
 *  - A global pool holds up to UDS_POOL_MAX live connections.
 *  - Each pool entry is owned by ONE client thread at a time ("in_use"),
 *    and each entry carries its own conn_lock so that request->response
 *    is atomic (UDS is SOCK_STREAM; a conn must be exclusively held for a
 *    full RPC to avoid interleaved responses).
 *  - No more TLS thread-local context (osal_uds_thread_ctx_t removed):
 *    each RPC function directly acquires a pool slot, operates on its
 *    socket, then releases the slot.
 *  - If the pool is full and a thread needs a connection, it blocks on
 *    a condvar (no busy-wait) until an entry is released (or timeout).
 * ==================================================================== */
#define UDS_POOL_MAX 8

typedef struct {
    int  socket;               /* UDS fd; -1 if unused slot */
    int  connected;            /* 1 = underlying socket is live */
    int  in_use;               /* 1 = currently lent to a client thread */
    pid_t owner_pid;           /* owner thread pid (for debug) */
    pthread_mutex_t conn_lock; /* serializes full RPC on this connection */
} uds_pool_entry_t;

typedef struct {
    uds_pool_entry_t entries[UDS_POOL_MAX];
    int  established;          /* how many slots have a live socket */
    int  active;               /* how many entries currently in_use */
    pthread_mutex_t pool_mutex;    /* protects pool bookkeeping */
    pthread_cond_t  pool_cond;     /* signaled when a slot is released */
} uds_pool_t;

/*
 *   all path must : pool_mutex → conn_lock。
 *   acquire:      lock pool_mutex, then lock conn_lock
 *   release:      lock pool_mutex, then unlock conn_lock
 *   closed_slot:  only pool_mutex
 *   DONOT HOLD conn_lock THEN TRY GET lock pool_mutex! */
static uds_pool_t g_uds_pool;

static void uds_pool_init(void)
{
    int i;
    pthread_mutex_init(&g_uds_pool.pool_mutex, NULL);
    pthread_cond_init(&g_uds_pool.pool_cond, NULL);
    for (i = 0; i < UDS_POOL_MAX; i++) {
        g_uds_pool.entries[i].socket = -1;
        g_uds_pool.entries[i].connected = 0;
        g_uds_pool.entries[i].in_use = 0;
        g_uds_pool.entries[i].owner_pid = 0;
        pthread_mutex_init(&g_uds_pool.entries[i].conn_lock, NULL);
    }
    g_uds_pool.established = 0;
    g_uds_pool.active = 0;
}

static pthread_once_t g_uds_pool_once = PTHREAD_ONCE_INIT;
static void uds_pool_once_init(void)
{
    uds_pool_init();
}

/* Establish a fresh connection into pool slot at index i.
 * Must be called with pool_mutex held. */
static int uds_pool_connect_slot(int i)
{
    struct sockaddr_un addr;
    int fd;

    fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) {
        osal_log("pool[%d] socket create fail: %s\n", i, strerror(errno));
        return OSAL_FAILURE;
    }

    (void)memset_s(&addr, sizeof(addr), 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    (void)memcpy_s(addr.sun_path, sizeof(addr.sun_path) - 1, OSAL_UDS_SOCKET_PATH, strlen(OSAL_UDS_SOCKET_PATH));

    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        osal_log("pool[%d] connect %s fail: %s\n", i, OSAL_UDS_SOCKET_PATH, strerror(errno));
        close(fd);
        return OSAL_FAILURE;
    }

    g_uds_pool.entries[i].socket = fd;
    g_uds_pool.entries[i].connected = 1;
    g_uds_pool.established++;
    return OSAL_SUCCESS;
}

/* Acquire a pool connection for the calling thread.
 * 1) reuse an established & free slot;
 * 2) else if pool not full, establish a new one;
 * 3) else block on pool_cond (bounded, no busy-wait) until a slot is freed.
 * Returns acquired slot index, or -1 on failure/timeout. */
static int uds_pool_acquire_slot(void)
{
    int i, idx = -1;
    struct timespec ts;

    pthread_mutex_lock(&g_uds_pool.pool_mutex);
    for (;;) {
        /* 1) reuse free live slot */
        for (i = 0; i < UDS_POOL_MAX; i++) {
            if (!g_uds_pool.entries[i].in_use &&
                g_uds_pool.entries[i].socket >= 0 &&
                g_uds_pool.entries[i].connected) {
                idx = i;
                break;
            }
        }
        if (idx >= 0) {
            g_uds_pool.entries[idx].in_use = 1;
            g_uds_pool.entries[idx].owner_pid = getpid();
            g_uds_pool.active++;
            /* lock the connection so the borrower exclusively owns it for its RPC */
            pthread_mutex_lock(&g_uds_pool.entries[idx].conn_lock);
            pthread_mutex_unlock(&g_uds_pool.pool_mutex);
            return idx;
        }

        /* 2) grow pool if not full */
        if (g_uds_pool.established < UDS_POOL_MAX) {
            for (i = 0; i < UDS_POOL_MAX; i++) {
                if (g_uds_pool.entries[i].socket < 0) {
                    idx = i;
                    break;
                }
            }
            if (idx >= 0 && uds_pool_connect_slot(idx) == OSAL_SUCCESS) {
                g_uds_pool.entries[idx].in_use = 1;
                g_uds_pool.entries[idx].owner_pid = getpid();
                g_uds_pool.active++;
                pthread_mutex_lock(&g_uds_pool.entries[idx].conn_lock);
                pthread_mutex_unlock(&g_uds_pool.pool_mutex);
                return idx;
            }
            /* connect failed: leave as empty too */
            pthread_mutex_unlock(&g_uds_pool.pool_mutex);
            return -1;
        }

        /* 3) full: wait for a release */
        clock_gettime(CLOCK_REALTIME, &ts);
        ts.tv_sec += 3;   /* bounded 3s guard, no busy-wait */
        if (pthread_cond_timedwait(&g_uds_pool.pool_cond, &g_uds_pool.pool_mutex, &ts) != 0) {
            osal_log("uds pool full; acquire timeout\n");
            pthread_mutex_unlock(&g_uds_pool.pool_mutex);
            return -1;
        }
        /* loop re-scans for a free slot */
    }
}

/* Release a previously acquired slot back to the pool. */
static void uds_pool_release_slot(int idx)
{
    if (idx < 0 || idx >= UDS_POOL_MAX) {
        return;
    }
    pthread_mutex_lock(&g_uds_pool.pool_mutex);
    if (g_uds_pool.entries[idx].in_use) {
        g_uds_pool.entries[idx].in_use = 0;
        g_uds_pool.entries[idx].owner_pid = 0;
        g_uds_pool.active--;
        /* unlock the connection: borrower's RPC is done */
        pthread_mutex_unlock(&g_uds_pool.entries[idx].conn_lock);
        pthread_cond_broadcast(&g_uds_pool.pool_cond);
    }
    pthread_mutex_unlock(&g_uds_pool.pool_mutex);
}

/* Server closed the connection on a pool slot. Mark disconnected;
 * the slot is returned to the pool and the next acquirer will see
 * connected==0 and re-establish. */
static void process_server_closed_slot(int slot_idx)
{
    if (slot_idx < 0 || slot_idx >= UDS_POOL_MAX) {
        return;
    }
    pthread_mutex_lock(&g_uds_pool.pool_mutex);
    g_uds_pool.entries[slot_idx].connected = 0;
    if (g_uds_pool.entries[slot_idx].socket >= 0) {
        close(g_uds_pool.entries[slot_idx].socket);
        g_uds_pool.entries[slot_idx].socket = -1;
    }
    g_uds_pool.established--;
    pthread_mutex_unlock(&g_uds_pool.pool_mutex);
}

static int osal_uds_send_recv(osal_uds_msg *req, osal_uds_msg *resp)
{
    int total_len, ret;
    int slot;

    slot = uds_pool_acquire_slot();
    if (slot < 0) {
        return OSAL_FAILURE;
    }

    int sock = g_uds_pool.entries[slot].socket;
    /* conn_lock is already held by acquire/release */
    if (sock < 0 || !g_uds_pool.entries[slot].connected) {
        osal_log("send_recv: slot %d not connected\n", slot);
        uds_pool_release_slot(slot);
        return OSAL_FAILURE;
    }

    total_len = sizeof(osal_uds_msg_header) + req->header.len;
    ret = osal_uds_send_all(sock, req, total_len);
    if (ret < 0) {
        osal_log("fd %d send fail, err: %s\n", sock, strerror(errno));
        process_server_closed_slot(slot);
        uds_pool_release_slot(slot);
        return OSAL_FAILURE;
    }

    ret = osal_uds_recv_all(sock, &resp->header, sizeof(osal_uds_msg_header));
    if (ret <= 0) {
        osal_log("fd %d recv head fail, err: %s\n", sock, strerror(errno));
        process_server_closed_slot(slot);
        uds_pool_release_slot(slot);
        return OSAL_FAILURE;
    }

    if (resp->header.type == OSAL_UDS_SERVER_CLOSE) {
        process_server_closed_slot(slot);
        osal_log("recv server close msg on slot %d\n", slot);
        uds_pool_release_slot(slot);
        return OSAL_FAILURE;
    }

    if (resp->header.len > 0) {
        ret = osal_uds_recv_all(sock, (void *)(uintptr_t)resp->data, resp->header.len);
        if (ret <= 0) {
            osal_log("fd %d recv body fail, err: %s\n", sock, strerror(errno));
            process_server_closed_slot(slot);
            uds_pool_release_slot(slot);
            return OSAL_FAILURE;
        }
    }

    ret = resp->header.ret;
    uds_pool_release_slot(slot);
    return ret;
}

#define IOV_SEND_NUM_MAX 3
static void add_iovec(struct iovec *iov, int *index, void *buf, unsigned int len)
{
    if (*index >= IOV_SEND_NUM_MAX) {
        return;
    }

    if (buf) {
        iov[*index].iov_base = buf;
        iov[*index].iov_len = len;
        *index = *index + 1;
    }
}

static int osal_uds_send_recv_multi(osal_uds_msg_header *s_header, void *s_body, unsigned int s_body_len,
    void *s_ext_data, unsigned int s_ext_data_len, osal_uds_msg_header *r_header,
    void *r_body, unsigned int r_body_len, void *r_ext_data, unsigned int r_ext_data_len)
{
    int ret, slot, sock, iov_num = 0;
    struct iovec iov[IOV_SEND_NUM_MAX];
    struct msghdr msg = {0};

    if (s_header == NULL || r_header == NULL) {
        return OSAL_FAILURE;
    }

    slot = uds_pool_acquire_slot();
    if (slot < 0) {
        return OSAL_FAILURE;
    }

    sock = g_uds_pool.entries[slot].socket;
    if (sock < 0 || !g_uds_pool.entries[slot].connected) {
        osal_log("send_recv_multi: slot %d not connected\n", slot);
        uds_pool_release_slot(slot);
        return OSAL_FAILURE;
    }

    add_iovec(iov, &iov_num, s_header, sizeof(osal_uds_msg_header));
    add_iovec(iov, &iov_num, s_body, s_body_len);
    add_iovec(iov, &iov_num, s_ext_data, s_ext_data_len);
    msg.msg_iov = iov;
    msg.msg_iovlen = iov_num;
    ret = osal_uds_sendmsg_all(sock, &msg);
    if (ret != OSAL_SUCCESS) {
        osal_log("send to %d err:%#x in thread(%u)!\n", sock, ret, (unsigned int)pthread_self());
        goto fail;
    }

    iov_num = 0;
    add_iovec(iov, &iov_num, r_header, sizeof(osal_uds_msg_header));
    add_iovec(iov, &iov_num, r_body, r_body_len);
    add_iovec(iov, &iov_num, r_ext_data, r_ext_data_len);
    msg.msg_iov = iov;
    msg.msg_iovlen = iov_num;
    ret = osal_uds_recvmsg_all(sock, &msg);
    if (ret != OSAL_SUCCESS) {
        osal_log("recv from %d err:%#x in thread(%u)!\n", sock, ret, (unsigned int)pthread_self());
        goto fail;
    }

    if (r_header->type == OSAL_UDS_SERVER_CLOSE) {
        osal_log("recv OSAL_UDS_SERVER_CLOSE for %d in thread(%u)!\n", sock, (unsigned int)pthread_self());
        goto fail;
    }

    uds_pool_release_slot(slot);
    return OSAL_SUCCESS;

fail:
    process_server_closed_slot(slot);
    uds_pool_release_slot(slot);
    return OSAL_FAILURE;
}

static void uds_init_msghdr(struct msghdr *msg, struct iovec *iov, int iov_num,
    char *ctrl_buf, unsigned long ctrl_buf_size, int shm_fd)
{
    struct cmsghdr *cmsg;

    if (!msg) {
        return;
    }

    msg->msg_iov = iov;
    msg->msg_iovlen = iov_num;

    if (ctrl_buf != NULL && ctrl_buf_size > 0) {
        msg->msg_control = ctrl_buf;
        msg->msg_controllen = ctrl_buf_size;
        if (shm_fd >= 0) {
            cmsg = CMSG_FIRSTHDR(msg);
            if (cmsg != NULL) {
                cmsg->cmsg_len = CMSG_LEN(sizeof(int));
                cmsg->cmsg_level = SOL_SOCKET;
                cmsg->cmsg_type = SCM_RIGHTS;
                *(int *)CMSG_DATA(cmsg) = shm_fd;
            }
        }
    }
}

/* Send request with SCM_RIGHTS fd and receive response.
 * Acquires a pool slot for the RPC duration. */
static int osal_uds_send_recv_with_shm_fd(osal_uds_msg_header *s_header, void *s_body, unsigned int s_body_len,
    int shm_fd, osal_uds_msg_header *r_header, void *r_body, unsigned int r_body_len)
{
    int ret, slot, sock, iov_num = 0;
    struct iovec iov[IOV_SEND_NUM_MAX];
    struct msghdr msg = {0};
    char ctrl_buf[CMSG_SPACE(sizeof(int))];

    if (s_header == NULL || r_header == NULL) {
        return OSAL_FAILURE;
    }

    slot = uds_pool_acquire_slot();
    if (slot < 0) {
        return OSAL_FAILURE;
    }

    sock = g_uds_pool.entries[slot].socket;
    if (sock < 0 || !g_uds_pool.entries[slot].connected) {
        osal_log("send_recv_shm: slot %d not connected\n", slot);
        uds_pool_release_slot(slot);
        return OSAL_FAILURE;
    }

    add_iovec(iov, &iov_num, s_header, sizeof(osal_uds_msg_header));
    add_iovec(iov, &iov_num, s_body, s_body_len);

    (void)memset_s(ctrl_buf, sizeof(ctrl_buf), 0, sizeof(ctrl_buf));
    uds_init_msghdr(&msg, iov, iov_num, ctrl_buf, sizeof(ctrl_buf), shm_fd);

    ret = osal_uds_sendmsg_all(sock, &msg);
    if (ret != OSAL_SUCCESS) {
        osal_log("send with fd err:%#x in thread(%u)!\n", ret, (unsigned int)pthread_self());
        goto fail;
    }

    iov_num = 0;
    add_iovec(iov, &iov_num, r_header, sizeof(osal_uds_msg_header));
    add_iovec(iov, &iov_num, r_body, r_body_len);
    msg.msg_iov = iov;
    msg.msg_iovlen = iov_num;
    ret = osal_uds_recvmsg_all(sock, &msg);
    if (ret != OSAL_SUCCESS) {
        osal_log("recv with fd err:%#x in thread(%u)!\n", ret, (unsigned int)pthread_self());
        goto fail;
    }

    if (r_header->type == OSAL_UDS_SERVER_CLOSE) {
        osal_log("recv server CLOSE for %d in thread(%u)!\n", sock, (unsigned int)pthread_self());
        goto fail;
    }

    uds_pool_release_slot(slot);
    return OSAL_SUCCESS;

fail:
    process_server_closed_slot(slot);
    uds_pool_release_slot(slot);
    return OSAL_FAILURE;
}

static int copy_to_shm(const void *data, size_t data_size, void *shm, size_t shm_size)
{
    if (memcpy_s(shm, shm_size, data, data_size) != EOK) {
        return OSAL_FAILURE;
    }
    return OSAL_SUCCESS;
}

static int copy_to_usr(void *data, size_t data_size, const void *shm, size_t shm_size)
{
    if (memcpy_s(data, data_size, shm, shm_size) != EOK) {
        return OSAL_FAILURE;
    }
    return OSAL_SUCCESS;
}

static int uds_client_ioctl_shm(int fd, unsigned int cmd, int shmfd, size_t shm_size)
{
    int ret;
    osal_uds_msg_header send_header, recv_header;
    osal_uds_ioctl_shm_req send_req, recv_req;

    send_header.magic = OSAL_UDS_MAGIC;
    send_header.type = OSAL_UDS_IOCTL;
    send_header.seq = g_msg_seq++;
    send_header.len = sizeof(osal_uds_ioctl_shm_req);

    send_req.virtual_fd = fd;
    send_req.cmd = cmd;
    send_req.data_size = (unsigned int)shm_size;
    send_req.shm_fd = -1;  /* Will be sent via CMSG */
    ret = osal_uds_send_recv_with_shm_fd(&send_header, &send_req, sizeof(send_req), shmfd,
        &recv_header, &recv_req, sizeof(recv_req));
    if (ret != OSAL_SUCCESS) {
        osal_log("osal_uds_send_recv_with_shm_fd failed\n");
        return OSAL_FAILURE;
    }

    return recv_header.ret;
}

static int uds_client_ioctl_convert_to_shm(int fd, unsigned int cmd, void *data, size_t data_size)
{
    int ret;
    int shmfd = -1;

    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    }

    shmfd = osal_uds_create_shm(data_size);
    if (shmfd < 0) {
        return OSAL_FAILURE;
    }

    ret = osal_uds_copy_to_shm(shmfd, data_size, data, data_size, copy_to_shm);
    if (ret < 0) {
        osal_uds_close_shm(shmfd);
        return OSAL_FAILURE;
    }

    ret = uds_client_ioctl_shm(fd, cmd, shmfd, data_size);
    if (ret == OSAL_SUCCESS) {
        if (_IOC_DIR(cmd) & _IOC_READ) {
            ret = osal_uds_copy_to_usr(shmfd, data_size, (void *)data, data_size, copy_to_usr);
        }
    }
    
    osal_uds_close_shm(shmfd);
    return ret;
}

static void *osal_uds_client_heartbeat_thread(void *arg)
{
    (void)arg;
    int ret;
    char req_buf[sizeof(osal_uds_msg) + sizeof(osal_uds_heartbeat_req)];
    osal_uds_msg *req = (osal_uds_msg *)req_buf;
    osal_uds_msg resp;

    prctl(PR_SET_NAME, "client_hb", 0, 0, 0);

    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL);

    while (g_heartbeat_running) {
        sleep(OSAL_UDS_HEARTBEAT_INTERVAL);
        if (!g_heartbeat_running) {
            break;
        }

        osal_uds_heartbeat_req *hb = (osal_uds_heartbeat_req *)req->data;
        req->header.magic = OSAL_UDS_MAGIC;
        req->header.type = OSAL_UDS_HEARTBEAT;
        req->header.seq = 0;
        hb->pid = getpid();
        hb->timestamp = (unsigned int)time(NULL);
        req->header.len = sizeof(osal_uds_heartbeat_req);

        ret = osal_uds_send_recv(req, &resp);
        if (ret < 0) {
            continue;
        }

        if (resp.header.type == OSAL_UDS_SERVER_CLOSE) {
            break;
        }
    }

    return NULL;
}

int osal_uds_reconnect(void)
{
    int i, live = 0;
    pthread_mutex_lock(&g_uds_pool.pool_mutex);
    for (i = 0; i < UDS_POOL_MAX; i++) {
        if (!g_uds_pool.entries[i].in_use &&
            g_uds_pool.entries[i].socket >= 0) {
            close(g_uds_pool.entries[i].socket);
            g_uds_pool.entries[i].socket = -1;
            g_uds_pool.entries[i].connected = 0;
        }

        if (g_uds_pool.entries[i].socket >= 0) {
            live++;
        }
    }
    g_uds_pool.established = live;
    pthread_mutex_unlock(&g_uds_pool.pool_mutex);
    return OSAL_SUCCESS;
}

static void uds_create_heartbeat_thread(void)
{
    if (g_heartbeat_running == 0) {
        g_heartbeat_running = 1;
        (void)pthread_create(&g_heartbeat_thread, NULL, osal_uds_client_heartbeat_thread, NULL);
        osal_log("thread(%u) create threadbeat thread(%u)\n", (unsigned int)pthread_self(),
            (unsigned int)g_heartbeat_thread);
    }
}

int osal_uds_client_connect(void)
{
    (void)pthread_once(&g_uds_pool_once, uds_pool_once_init);
    uds_create_heartbeat_thread();
    return OSAL_SUCCESS;
}

void osal_uds_client_disconnect(void)
{
    int i;
    g_heartbeat_running = 0;
    if (g_heartbeat_thread != 0) {
        pthread_join(g_heartbeat_thread, NULL);
        g_heartbeat_thread = 0;
    }

    pthread_mutex_lock(&g_uds_pool.pool_mutex);
    for (i = 0; i < UDS_POOL_MAX; i++) {
        if (!g_uds_pool.entries[i].in_use &&
            g_uds_pool.entries[i].socket >= 0) { /* in_use release by caller */
            close(g_uds_pool.entries[i].socket);
            g_uds_pool.entries[i].socket = -1;
            g_uds_pool.entries[i].connected = 0;
        }
    }
    g_uds_pool.established = 0;
    g_uds_pool.active = 0;
    pthread_mutex_unlock(&g_uds_pool.pool_mutex);
}

int osal_uds_client_init(void)
{
    (void)pthread_once(&g_uds_pool_once, uds_pool_once_init);
    return OSAL_SUCCESS;
}

void osal_uds_client_exit(void)
{
    osal_uds_client_disconnect();
}

int osal_uds_client_is_connected(void)
{
    int i;
    int connected = 0;
    pthread_mutex_lock(&g_uds_pool.pool_mutex);
    for (i = 0; i < UDS_POOL_MAX; i++) {
        if (g_uds_pool.entries[i].socket >= 0 && g_uds_pool.entries[i].connected) {
            connected = 1;
            break;
        }
    }
    pthread_mutex_unlock(&g_uds_pool.pool_mutex);
    return connected;
}

static void uds_msg_header_init(osal_uds_msg_header *header, unsigned int magic, osal_uds_msg_type type,
    unsigned int seq, unsigned int len)
{
    header->magic = magic;
    header->type = type;
    header->seq = seq;
    header->len = len;
    header->ret = 0;
}

int osal_uds_client_open(const char *path, int flag, ...)
{
    int ret;
    osal_uds_open_req *open_req;
    osal_uds_open_resp *open_resp;
    osal_uds_msg *req, *resp;
    char req_buf[sizeof(osal_uds_msg) + sizeof(osal_uds_open_req)];
    char resp_buf[sizeof(osal_uds_msg) + sizeof(osal_uds_open_resp)];

    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    }

    if (path == NULL) {
        return OSAL_FAILURE;
    }

    (void)memset_s(req_buf, sizeof(req_buf), 0, sizeof(req_buf));
    (void)memset_s(resp_buf, sizeof(resp_buf), 0, sizeof(resp_buf));

    req = (osal_uds_msg *)req_buf;
    resp = (osal_uds_msg *)resp_buf;
    open_req = (osal_uds_open_req *)req->data;
    open_resp = (osal_uds_open_resp *)resp->data;

    uds_msg_header_init(&req->header, OSAL_UDS_MAGIC, OSAL_UDS_OPEN, g_msg_seq++, sizeof(osal_uds_open_req));
    if (memcpy_s(open_req->device_path, OSAL_UDS_MAX_DEV_NAME_LEN - 1, path, strlen(path)) != EOK) {
        return OSAL_FAILURE;
    }
    open_req->flags = flag;
    open_req->pid = getpid();

    ret = osal_uds_send_recv(req, resp);
    if (ret != OSAL_SUCCESS) {
        return OSAL_FAILURE;
    }

    return open_resp->virtual_fd;
}

int osal_uds_client_read(int fd, void *buf, unsigned long count)
{
    int ret;
    osal_uds_msg *req;
    osal_uds_read_req *read_req;
    char req_buf[sizeof(osal_uds_msg) + sizeof(osal_uds_read_req)] = {0};

    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    }

    req = (osal_uds_msg *)req_buf;
    read_req = (osal_uds_read_req *)req->data;

    req->header.magic = OSAL_UDS_MAGIC;
    req->header.type = OSAL_UDS_READ;
    req->header.seq = g_msg_seq++;
    read_req->virtual_fd = fd;
    read_req->count = count;
    req->header.len = sizeof(osal_uds_read_req);

    ret = osal_uds_send_recv_multi(&(req->header), read_req, sizeof(osal_uds_read_req), NULL, 0,
        &(req->header), NULL, 0, buf, count);
    if (ret != OSAL_SUCCESS) {
        return OSAL_FAILURE;
    }

    return req->header.ret;
}

int osal_uds_client_write(int fd, const void *buf, unsigned long count)
{
    int ret;
    osal_uds_msg_header header;
    osal_uds_write_req write_req;

    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    }

    header.magic = OSAL_UDS_MAGIC;
    header.type = OSAL_UDS_WRITE;
    header.seq = g_msg_seq++;
    header.len = sizeof(osal_uds_write_req) + count;
    header.ret = 0;
    write_req.virtual_fd = fd;
    write_req.count = count;

    ret = osal_uds_send_recv_multi(&header, &write_req, sizeof(osal_uds_write_req), (void *)buf, count,
        &header, NULL, 0, NULL, 0);
    if (ret != OSAL_SUCCESS) {
        return OSAL_FAILURE;
    }

    return header.ret;
}

static int uds_client_ioctl(int fd, unsigned int cmd, void *data, size_t data_size)
{
    int ret;
    char buf[sizeof(osal_uds_msg_header) + sizeof(osal_uds_ioctl_req)];
    osal_uds_msg_header *header;
    osal_uds_ioctl_req *ioctl_arg;

    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    }

    header = (osal_uds_msg_header *)buf;
    ioctl_arg = (osal_uds_ioctl_req *)(buf + sizeof(osal_uds_msg_header));

    header->magic = OSAL_UDS_MAGIC;
    header->type = OSAL_UDS_IOCTL;
    header->seq = g_msg_seq++;
    header->len = sizeof(osal_uds_ioctl_req) + data_size;
    header->ret = 1;
    ioctl_arg->virtual_fd = fd;
    ioctl_arg->cmd = cmd;

    if (!(_IOC_DIR(cmd) & _IOC_READ)) { /* no need read */
        ret = osal_uds_send_recv_multi(header, ioctl_arg, sizeof(osal_uds_ioctl_req), (void *)data, data_size,
            header, ioctl_arg, sizeof(osal_uds_ioctl_req), NULL, 0);
    } else {
        ret = osal_uds_send_recv_multi(header, ioctl_arg, sizeof(osal_uds_ioctl_req), (void *)data, data_size,
            header, ioctl_arg, sizeof(osal_uds_ioctl_req), (void *)data, data_size);
    }

    if (ret != OSAL_SUCCESS) {
        return OSAL_FAILURE;
    }

    return header->ret;
}

int osal_uds_client_ioctl_ex(int fd, unsigned int cmd, void *data, size_t data_size)
{
    if (data_size >= OSAL_UDS_SHM_THRESHOLD) {
        return uds_client_ioctl_convert_to_shm(fd, cmd, data, data_size);
    }
    return uds_client_ioctl(fd, cmd, data, data_size);
}

int osal_uds_client_ioctl_shm(int fd, unsigned int cmd, int shmfd, size_t shm_size)
{
    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    }
    return uds_client_ioctl_shm(fd, cmd, shmfd, shm_size);
}

int osal_uds_client_ioctl(int fd, unsigned int cmd, ...)
{
    unsigned long arg = 0;
    unsigned long arg_size = 0;
    
    if (_IOC_DIR(cmd) != _IOC_NONE) {
        va_list arg_ptr;
        va_start(arg_ptr, cmd);
        arg = va_arg(arg_ptr, unsigned long);
        va_end(arg_ptr);
    }

    arg_size = _IOC_SIZE(cmd);
    if (((arg_size == 0) && (_IOC_DIR(cmd) != _IOC_NONE))) {
        return OSAL_FAILURE;
    }

    if ((_IOC_DIR(cmd) != _IOC_NONE) && (((char *)(uintptr_t)arg) == NULL)) {
        osal_log("Input param err, it is null!\n");
        return OSAL_FAILURE;
    }

    if (arg_size >= OSAL_UDS_SHM_THRESHOLD) {
        return uds_client_ioctl_convert_to_shm(fd, cmd, (void *)(uintptr_t)arg, arg_size);
    }

    return uds_client_ioctl(fd, cmd, (void *)(uintptr_t)arg, arg_size);
}

#ifdef OSAL_UDS_TEST
int osal_uds_test(void *data, size_t data_size, int copy_to_user)
{
    int ret;
    osal_uds_msg_header send_header, recv_header = {.ret = OSAL_FAILURE};
    osal_uds_test_req test_req;
    char *data_new;

    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    };

    data_new = (char *)malloc(data_size);
    if (data_new == NULL) {
        return OSAL_FAILURE;
    }
    (void)memcpy_s(data_new, data_size, data, data_size);

    test_req.data_size = (unsigned int)data_size;

    send_header.magic = OSAL_UDS_MAGIC;
    send_header.type = OSAL_UDS_CMD_TEST;
    send_header.seq = g_msg_seq++;
    send_header.len = sizeof(osal_uds_test_req) + test_req.data_size;
    send_header.ret = 1;

    ret = osal_uds_send_recv_multi(&send_header, &test_req, sizeof(osal_uds_test_req), data_new, data_size,
        &recv_header, &test_req, sizeof(osal_uds_test_req), data_new, data_size);
    if (ret != OSAL_SUCCESS) {
        osal_log("send recv test failed\n");
        goto exit;
    }

    if (copy_to_user) {
        (void)memcpy_s(data, data_size, data_new, data_size);
    }

exit:
    free(data_new);
    return ret;
}

int osal_uds_test_with_shm(void *data, size_t data_size, int copy_to_user)
{
    int ret, shmfd = -1;
    osal_uds_msg_header send_header, recv_header;
    osal_uds_test_req test_req;

    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    };

    shmfd = osal_uds_create_shm(data_size);
    if (shmfd < 0) {
        return OSAL_FAILURE;
    }

    ret = osal_uds_copy_to_shm(shmfd, data_size, data, data_size, copy_to_shm);
    if (ret < 0) {
        osal_uds_close_shm(shmfd);
        return OSAL_FAILURE;
    }

    send_header.magic = OSAL_UDS_MAGIC;
    send_header.type = OSAL_UDS_CMD_TEST_WITH_SHM;
    send_header.seq = g_msg_seq++;
    send_header.len = sizeof(osal_uds_test_req);
    send_header.ret = 1;

    test_req.data_size = (unsigned int)data_size;

    ret = osal_uds_send_recv_with_shm_fd(&send_header, &test_req, sizeof(test_req), shmfd,
        &recv_header, NULL, 0);
    if (ret != OSAL_SUCCESS) {
        osal_log("send recv with shm %d failed\n", shmfd);
        osal_uds_close_shm(shmfd);
        return OSAL_FAILURE;
    }

    if (copy_to_user) {
        (void)osal_uds_copy_to_usr(shmfd, data_size, (void *)data, data_size, copy_to_usr);
    }
    osal_uds_close_shm(shmfd);
    return ret;
}
#endif

int osal_uds_client_close(int fd)
{
    osal_uds_msg resp;
    char buf[sizeof(osal_uds_msg_header) + sizeof(osal_uds_close_req)];
    osal_uds_msg *req = (osal_uds_msg *)buf;
    osal_uds_close_req *close_req = (osal_uds_close_req *)req->data;

    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    }

    req->header.magic = OSAL_UDS_MAGIC;
    req->header.type = OSAL_UDS_CLOSE;
    req->header.seq = g_msg_seq++;
    close_req->virtual_fd = fd;
    req->header.len = sizeof(osal_uds_close_req);

    return osal_uds_send_recv(req, &resp);
}

#define DEV_COUNT_MASK 0x3ff
#define DEV_COUNT_SHIFT 8
#define BITS_PER_LONG (sizeof(long) * 8)
#define OSAL_US_PER_SECOND 1000000
#define FD_PARTS_NUM 6 /* 6:fd for six parts */

static inline int osal_fd_copy(long fds_bytes, fd_set *fd_in, unsigned long *fd_out)
{
    long copy_bytes = fds_bytes * (long)sizeof(unsigned long);
    if (fd_in) {
        return memcpy_s(fd_out, copy_bytes, fd_in, copy_bytes);
    }
    memset_s(fd_out, copy_bytes, 0, copy_bytes);
    return 0;
}

static int validate_parameters(int nfds, struct timeval *timeout)
{
    if (nfds <= 0 || timeout == NULL) {
        return OSAL_FAILURE;
    }
    if (timeout->tv_sec < 0 || timeout->tv_usec < 0) {
        return OSAL_FAILURE;
    }
    return OSAL_SUCCESS;
}

static long long calculate_time(struct timeval *timeout)
{
    long long time = timeout->tv_sec * OSAL_US_PER_SECOND + timeout->tv_usec;
    if (time <= 0) {
        osal_log("time param invalid\n");
        return 0;
    }
    return time;
}

static int copy_and_initialize_fd_sets(long fds_bytes, osal_dev_fd_set *readfds, osal_dev_fd_set *writefds,
    osal_dev_fd_set *exceptfds, unsigned long *read_fd, unsigned long *write_fd, unsigned long *exp_fd,
    unsigned long *res_read, unsigned long *res_write, unsigned long *res_exp)
{
    long copy_bytes = fds_bytes * (long)sizeof(unsigned long);
    if (osal_fd_copy(fds_bytes, &(readfds->fds), read_fd) || osal_fd_copy(fds_bytes, &(writefds->fds), write_fd) ||
        osal_fd_copy(fds_bytes, &(exceptfds->fds), exp_fd)) {
        return OSAL_FAILURE;
    }
    (void)memset_s(res_read, copy_bytes, 0, copy_bytes);
    (void)memset_s(res_write, copy_bytes, 0, copy_bytes);
    (void)memset_s(res_exp, copy_bytes, 0, copy_bytes);
    return 0;
}

static int send_select_request(osal_uds_msg_header *header, osal_uds_select_req *select_req,
    unsigned long *fds, unsigned long fds_len, unsigned long *res_fds, unsigned long res_fds_len)
{
    osal_uds_msg_header resp;
    int ret = osal_uds_send_recv_multi(header, select_req, sizeof(osal_uds_select_req),
        (void *)fds, fds_len, &resp, NULL, 0, (void *)res_fds, res_fds_len);
    if (ret != OSAL_SUCCESS) {
        return OSAL_FAILURE;
    }
    return resp.ret;
}

static int perform_select_loop(int nfds, long fds_bytes, unsigned long *fds, unsigned long fds_len,
    unsigned long *res_fds, unsigned long res_fds_len, int dev, long long time, struct timeval *timeout)
{
    int ret;
    struct timespec start_tp, end_tp;
    long tv_sec, tv_usec;
    osal_uds_msg_header header;
    osal_uds_select_req select_req;

    header.magic = OSAL_UDS_MAGIC;
    header.type = OSAL_UDS_SELECT;
    header.seq = g_msg_seq++;
    header.len = sizeof(osal_uds_select_req) + fds_len;
    header.ret = 0;
    select_req.nfds = nfds;
    select_req.dev = dev;
    select_req.fds_bytes = fds_bytes;
    select_req.fds_len = fds_len;

    (void)clock_gettime(CLOCK_MONOTONIC, &start_tp);
    do {
        ret = send_select_request(&header, &select_req, fds, fds_len, res_fds, res_fds_len);
        if (ret < 0) {
            osal_log("dev(%#x) select fail\n", select_req.dev);
            ret = OSAL_FAILURE;
            break;
        } else if (ret > 0) {
            break;
        } else {
            (void)clock_gettime(CLOCK_MONOTONIC, &end_tp);
            tv_sec = end_tp.tv_sec - start_tp.tv_sec;
            tv_usec = (end_tp.tv_nsec - start_tp.tv_nsec) / 1000; /* 1000:coefficient */
            if ((tv_sec * OSAL_US_PER_SECOND + tv_usec) >= time) {
                timeout->tv_sec = 0;
                timeout->tv_usec = 0;
                break;
            }
            timeout->tv_sec = tv_sec > 0 ? tv_sec : 0;
            timeout->tv_usec = tv_usec > 0 ? tv_usec : 0;
        }
        (void)usleep(10 * 1000); /* 10 * 1000 : sleep microseconds */
    } while (1);

    return ret;
}

static int osal_uds_select_do(int real_nfds, long fds_bytes, int dev, long long time,
    osal_dev_fd_set *readfds, osal_dev_fd_set *writefds, osal_dev_fd_set *exceptfds,
    struct timeval *timeout)
{
    int ret;
    unsigned long stack_fds[8192];
    unsigned long *bits = stack_fds;
    unsigned long *read_fd = bits;
    unsigned long *write_fd = bits + fds_bytes;
    unsigned long *exp_fd = bits + 2 * fds_bytes; /* 2:exp_fd addr index */
    unsigned long *res_read = bits + 3 * fds_bytes; /* 3:res_read addr index */
    unsigned long *res_write = bits + 4 * fds_bytes; /* 4:res_write addr index */
    unsigned long *res_exp = bits + 5 * fds_bytes; /* 5:res_exp addr index */

    if (fds_bytes > (long)(sizeof(stack_fds) / FD_PARTS_NUM)) {
        bits = (unsigned long *)malloc(fds_bytes * FD_PARTS_NUM * sizeof(unsigned long));
        if (!bits) {
            osal_log("malloc %ld fail\n", fds_bytes * FD_PARTS_NUM);
            return OSAL_FAILURE;
        }
        read_fd = bits;
        write_fd = bits + fds_bytes;
        exp_fd = bits + 2 * fds_bytes; /* 2:exp_fd addr index */
        res_read = bits + 3 * fds_bytes; /* 3:res_read addr index */
        res_write = bits + 4 * fds_bytes; /* 4:res_write addr index */
        res_exp = bits + 5 * fds_bytes; /* 5:res_exp addr index */
    }

    ret = copy_and_initialize_fd_sets(fds_bytes, readfds, writefds, exceptfds,
        read_fd, write_fd, exp_fd, res_read, res_write, res_exp);
    if (ret != 0) {
        osal_log("init fds fail\n");
        goto out;
    }

    ret = perform_select_loop(real_nfds, fds_bytes, bits,
        fds_bytes * FD_PARTS_NUM * sizeof(unsigned long),
        res_read, fds_bytes * 3 * sizeof(unsigned long), dev, time, timeout); /* 3:result fd sets */
    if (ret >= 0) {
        (void)memcpy_s(&(readfds->fds), fds_bytes * sizeof(unsigned long),
            res_read, fds_bytes * sizeof(unsigned long));
        (void)memcpy_s(&(writefds->fds), fds_bytes * sizeof(unsigned long),
            res_write, fds_bytes * sizeof(unsigned long));
        (void)memcpy_s(&(exceptfds->fds), fds_bytes * sizeof(unsigned long),
            res_exp, fds_bytes * sizeof(unsigned long));
    }

out:
    if (bits != stack_fds) {
        free(bits);
    }
    return ret;
}

int osal_uds_client_select(int nfds, osal_dev_fd_set *readfds,
    osal_dev_fd_set *writefds, osal_dev_fd_set *exceptfds,
    struct timeval *timeout)
{
    int dev, real_nfds;
    long fds_bytes;
    long long time_val;

    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    }

    if (validate_parameters(nfds, timeout) != 0) {
        return OSAL_FAILURE;
    }

    time_val = calculate_time(timeout);
    if (time_val == 0) {
        return OSAL_FAILURE;
    }

    dev = readfds->dev;
    real_nfds = (((unsigned int)nfds >> DEV_COUNT_SHIFT) & DEV_COUNT_MASK) + 1;
    fds_bytes = (long)((real_nfds + BITS_PER_LONG - 1) / BITS_PER_LONG);

    return osal_uds_select_do(real_nfds, fds_bytes, dev, time_val,
        readfds, writefds, exceptfds, timeout);
}

int osal_uds_create_shm(size_t size)
{
    int shmfd = memfd_create(OSAL_UDS_SHM_NAME, 0);
    if (shmfd < 0) {
        osal_log("memfd_create err:%s\n", strerror(errno));
        return OSAL_FAILURE;
    }

    if (ftruncate(shmfd, size) < 0) {
        osal_log("ftruncate err:%s\n", strerror(errno));
        osal_uds_close_shm(shmfd);
        return OSAL_FAILURE;
    }

    return shmfd;
}

void osal_uds_close_shm(int shmfd)
{
    if (shmfd < 0) {
        return;
    }

    close(shmfd);
}

int osal_uds_copy_to_shm(int shmfd, size_t shm_size, const void *data, size_t data_size,
    osal_uds_copy_to_shm_func copy_to_shm)
{
    void *shm_addr = NULL;
    int ret;

    if (shmfd < 0) {
        osal_log("unvalid shmfd %d\n", shmfd);
        return OSAL_FAILURE;
    }

    shm_addr = mmap(NULL, shm_size, PROT_READ | PROT_WRITE, MAP_SHARED, shmfd, 0);
    if (shm_addr == MAP_FAILED) {
        osal_log("mmap err:%s\n", strerror(errno));
        return OSAL_FAILURE;
    }

    ret = copy_to_shm(data, data_size, shm_addr, shm_size);
    if (ret != OSAL_SUCCESS) {
        osal_log("copy_to_shm fail\n");
        munmap(shm_addr, shm_size);
        return OSAL_FAILURE;
    }

    munmap(shm_addr, shm_size);
    return OSAL_SUCCESS;
}

int osal_uds_copy_to_usr(int shmfd, size_t shm_size, void *data, size_t data_size,
    osal_uds_copy_to_usr_func copy_to_usr)
{
    int ret;
    void *shm_addr = NULL;

    if (shmfd < 0) {
        osal_log("unvalid shmfd %d\n", shmfd);
        return OSAL_FAILURE;
    }

    shm_addr = mmap(NULL, shm_size, PROT_READ | PROT_WRITE, MAP_SHARED, shmfd, 0);
    if (shm_addr == MAP_FAILED) {
        osal_log("mmap err:%s\n", strerror(errno));
        return OSAL_FAILURE;
    }
    
    ret = copy_to_usr(data, data_size, shm_addr, shm_size);
    if (ret != OSAL_SUCCESS) {
        osal_log("copy_to_usr fail\n");
        munmap(shm_addr, shm_size);
        return OSAL_FAILURE;
    }

    munmap(shm_addr, shm_size);
    return OSAL_SUCCESS;
}

int osal_uds_sendmsg_all(int sock, struct msghdr *msg)
{
    int ret;
    size_t sent, control_sent = 0;
    while (msg->msg_iovlen > 0) {
        ret = sendmsg(sock, msg, MSG_NOSIGNAL);
        if (ret < 0) {
            if (errno == EINTR) {
                continue;
            }
            osal_log("sendmsg to %d err:%#x(%s) in thread(%u)!\n", sock, ret, strerror(errno),
                (unsigned int)pthread_self());
            return OSAL_FAILURE;
        } else if (ret == 0) {
            osal_log("sendmsg to %d err:%#x(%s) in thread(%u)!\n", sock, ret, strerror(errno),
                (unsigned int)pthread_self());
            return OSAL_FAILURE;
        }

        if (!control_sent) {
            msg->msg_control = NULL;
            msg->msg_controllen = 0;
            control_sent = 1;
        }

        sent = ret;
        while (sent > 0 && msg->msg_iovlen > 0) {
            if (sent >= msg->msg_iov[0].iov_len) {
                sent -= msg->msg_iov[0].iov_len;
                msg->msg_iov++;
                msg->msg_iovlen--;
            } else {
                msg->msg_iov[0].iov_base = (char *)msg->msg_iov[0].iov_base + sent;
                msg->msg_iov[0].iov_len -= sent;
                sent = 0;
            }
        }

        if (msg->msg_iovlen == 0) {
            break;
        }
    }
    return OSAL_SUCCESS;
}

static size_t uds_get_msg_len(const struct msghdr *msg)
{
    size_t len = 0;
    int i;
    if (!msg) {
        return 0;
    }

    for (i = 0; i < msg->msg_iovlen; i++) {
        len += msg->msg_iov[i].iov_len;
    }
    return len;
}

static void uds_refresh_msg_control(int *control_received, struct msghdr *msg)
{
    if (!(*control_received)) {
        msg->msg_control = NULL;
        msg->msg_controllen = 0;
        *control_received = 1;
    }
}

int osal_uds_recvmsg_all(int sock, struct msghdr *msg)
{
    char *control_buf = msg->msg_control;
    int ret, control_received = 0;
    size_t tmp, received = 0, total, control_len =  msg->msg_controllen;

    total = uds_get_msg_len(msg);
    if (control_buf == NULL || control_len == 0) {
        control_received = 1;
    }

    while (msg->msg_iovlen > 0) {
        ret = recvmsg(sock, msg, MSG_NOSIGNAL);
        if (ret < 0) {
            if (errno == EINTR) {
                continue;
            }
            osal_log("%d recvmsg err:%#x(%s) in t(%u)!\n", sock, ret, strerror(errno), (unsigned int)pthread_self());
            return OSAL_FAILURE;
        }

        if (ret == 0) {
            osal_log("%d recvmsg peer closed connection in thread(%u)!\n", sock, (unsigned int)pthread_self());
            return OSAL_FAILURE;
        }

        received += ret;
        uds_refresh_msg_control(&control_received, msg);

        tmp = ret;
        while (tmp > 0 && msg->msg_iovlen > 0) {
            if (tmp >= msg->msg_iov[0].iov_len) {
                tmp -= msg->msg_iov[0].iov_len;
                msg->msg_iov++;
                msg->msg_iovlen--;
            } else {
                msg->msg_iov[0].iov_base = (char *)msg->msg_iov[0].iov_base + tmp;
                msg->msg_iov[0].iov_len -= tmp;
                tmp = 0;
            }
        }

        if (received >= total) { /* recv all finished */
            break;
        }

        if (msg->msg_iovlen == 0 && received < total) {
            osal_log("recv incomplete: received %zu, expect %zu\n", received, total);
            return OSAL_FAILURE;
        }
    }

    msg->msg_control = control_buf;
    msg->msg_controllen = control_len;
    return OSAL_SUCCESS;
}

ssize_t osal_uds_recv_all(int sock, void *buf, size_t len)
{
    char *ptr = (char *)buf;
    size_t remaining = len;
    ssize_t n;

    while (remaining > 0) {
        n = recv(sock, ptr, remaining, MSG_NOSIGNAL);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            osal_log("recv from %d err:%#x(%s) in thread(%u)!\n", sock, n, strerror(errno),
                (unsigned int)pthread_self());
            return OSAL_FAILURE;
        } else if (n == 0) {
            osal_log("%d recv peer closed connection in thread(%u)!\n", sock, (unsigned int)pthread_self());
            return 0;
        }

        ptr += n;
        remaining -= n;
    }
    return len;
}

ssize_t osal_uds_send_all(int sock, const void *buf, size_t len)
{
    const char *ptr = (const char *)buf;
    size_t remaining = len;
    ssize_t n;

    while (remaining > 0) {
        n = send(sock, ptr, remaining, MSG_NOSIGNAL);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            osal_log("send from %d err:%#x(%s) in thread(%u)!\n", sock, n, strerror(errno),
                (unsigned int)pthread_self());
            return OSAL_FAILURE;
        } else if (n == 0) {
            osal_log("%d send returned 0(connection issue?) in thread(%u)!\n", sock, (unsigned int)pthread_self());
            return OSAL_FAILURE;
        }

        ptr += n;
        remaining -= n;
    }
    return len;
}
