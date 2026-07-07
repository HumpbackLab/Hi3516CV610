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

typedef struct {
    int socket;
    int connected;
    osal_mutex mutex;
} osal_uds_thread_ctx_t;

static pthread_key_t g_uds_thread_key;
static pthread_once_t g_uds_thread_key_once = PTHREAD_ONCE_INIT;

static void osal_uds_thread_key_destructor(void *ctx)
{
    if (ctx == NULL) {
        return;
    }
    osal_uds_thread_ctx_t *thread_ctx = (osal_uds_thread_ctx_t *)ctx;
    if (thread_ctx->socket >= 0) {
        close(thread_ctx->socket);
        thread_ctx->socket = -1;
    }
    osal_mutex_destroy(&thread_ctx->mutex);
    free(thread_ctx);
}

static void osal_uds_thread_key_init(void)
{
    (void)pthread_key_create(&g_uds_thread_key, osal_uds_thread_key_destructor);
}

static osal_uds_thread_ctx_t* osal_uds_get_thread_ctx(void)
{
    osal_uds_thread_ctx_t *ctx = NULL;

    (void)pthread_once(&g_uds_thread_key_once, osal_uds_thread_key_init);

    ctx = pthread_getspecific(g_uds_thread_key);
    if (ctx != NULL) {
        return ctx;
    }

    ctx = (osal_uds_thread_ctx_t *)malloc(sizeof(osal_uds_thread_ctx_t));
    if (ctx == NULL) {
        osal_log("malloc thread ctx fail\n");
        return NULL;
    }

    ctx->socket = -1;
    ctx->connected = 0;
    ctx->mutex.mutex = NULL;
    (void)osal_mutex_init(&ctx->mutex);

    (void)pthread_setspecific(g_uds_thread_key, ctx);
    osal_log("create thread ctx by thread %u\n", (unsigned int)pthread_self());
    return ctx;
}

static int uds_connect_with_ctx(osal_uds_thread_ctx_t *ctx)
{
    struct sockaddr_un addr;
    if (ctx == NULL) {
        return OSAL_FAILURE;
    }

    ctx->socket = socket(AF_UNIX, SOCK_STREAM, 0);
    if (ctx->socket < 0) {
        osal_log("create socket error\n");
        return OSAL_FAILURE;
    }

    (void)memset_s(&addr, sizeof(addr), 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    (void)memcpy_s(addr.sun_path, sizeof(addr.sun_path) - 1, OSAL_UDS_SOCKET_PATH, strlen(OSAL_UDS_SOCKET_PATH));

    if (connect(ctx->socket, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        osal_log("fd %d connect to server %s fail\n", ctx->socket, OSAL_UDS_SOCKET_PATH);
        close(ctx->socket);
        ctx->socket = -1;
        return OSAL_FAILURE;
    }
    ctx->connected = 1;

    osal_log("thread(%u) fd %d connect to server %s success\n", (unsigned int)pthread_self(),
        ctx->socket, OSAL_UDS_SOCKET_PATH);

    return OSAL_SUCCESS;
}

static void process_server_closed(void)
{
    osal_uds_thread_ctx_t *ctx = osal_uds_get_thread_ctx();
    if (ctx == NULL) {
        return;
    }
    ctx->connected = 0;
    if (ctx->socket >= 0) {
        close(ctx->socket);
        ctx->socket = -1;
    }
}

static int osal_uds_send_recv(osal_uds_msg *req, osal_uds_msg *resp)
{
    int total_len, ret;
    osal_uds_thread_ctx_t *ctx = osal_uds_get_thread_ctx();
    if (ctx == NULL) {
        return OSAL_FAILURE;
    }

    osal_mutex_lock(&ctx->mutex);

    if (ctx->socket < 0 || !ctx->connected) {
        osal_mutex_unlock(&ctx->mutex);
        return OSAL_FAILURE;
    }

    total_len = sizeof(osal_uds_msg_header) + req->header.len;
    ret = osal_uds_send_all(ctx->socket, req, total_len);
    if (ret < 0) {
        osal_mutex_unlock(&ctx->mutex);
        osal_log("fd %d send fail, err: %s\n", ctx->socket, strerror(errno));
        return OSAL_FAILURE;
    }

    ret = osal_uds_recv_all(ctx->socket, &resp->header, sizeof(osal_uds_msg_header));
    if (ret <= 0) {
        osal_mutex_unlock(&ctx->mutex);
        osal_log("fd %d recv head fail, err: %s\n", ctx->socket, strerror(errno));
        return OSAL_FAILURE;
    }

    if (resp->header.type == OSAL_UDS_SERVER_CLOSE) {
        process_server_closed();
        osal_mutex_unlock(&ctx->mutex);
        osal_log("recv server close msg\n");
        return OSAL_FAILURE;
    }

    if (resp->header.len > 0) {
        ret = osal_uds_recv_all(ctx->socket, (void *)(uintptr_t)resp->data, resp->header.len);
        if (ret <= 0) {
            osal_mutex_unlock(&ctx->mutex);
            osal_log("fd %d recv body fail, err: %s\n", ctx->socket, strerror(errno));
            return OSAL_FAILURE;
        }
    }

    osal_mutex_unlock(&ctx->mutex);
    return resp->header.ret;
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
    int ret, iov_num = 0;
    struct iovec iov[IOV_SEND_NUM_MAX];
    struct msghdr msg = {0};
    osal_uds_thread_ctx_t *ctx = osal_uds_get_thread_ctx();
    if (ctx == NULL) {
        return OSAL_FAILURE;
    }

    if (s_header == NULL || r_header == NULL) {
        return OSAL_FAILURE;
    }

    osal_mutex_lock(&ctx->mutex);

    if (ctx->socket < 0 || !ctx->connected) {
        osal_mutex_unlock(&ctx->mutex);
        return OSAL_FAILURE;
    }

    add_iovec(iov, &iov_num, s_header, sizeof(osal_uds_msg_header));
    add_iovec(iov, &iov_num, s_body, s_body_len);
    add_iovec(iov, &iov_num, s_ext_data, s_ext_data_len);
    msg.msg_iov = iov;
    msg.msg_iovlen = iov_num;
    ret = osal_uds_sendmsg_all(ctx->socket, &msg);
    if (ret != OSAL_SUCCESS) {
        osal_mutex_unlock(&ctx->mutex);
        osal_log("send to %d err:%#x in thread(%u)!\n", ctx->socket, ret, (unsigned int)pthread_self());
        return OSAL_FAILURE;
    }

    iov_num = 0;
    add_iovec(iov, &iov_num, r_header, sizeof(osal_uds_msg_header));
    add_iovec(iov, &iov_num, r_body, r_body_len);
    add_iovec(iov, &iov_num, r_ext_data, r_ext_data_len);
    msg.msg_iov = iov;
    msg.msg_iovlen = iov_num;
    ret = osal_uds_recvmsg_all(ctx->socket, &msg);
    if (ret != OSAL_SUCCESS) {
        osal_mutex_unlock(&ctx->mutex);
        osal_log("recv from %d err:%#x in thread(%u)!\n", ctx->socket, ret, (unsigned int)pthread_self());
        return OSAL_FAILURE;
    }

    if (r_header->type == OSAL_UDS_SERVER_CLOSE) {
        ctx->connected = 0;
        osal_mutex_unlock(&ctx->mutex);
        osal_log("server return OSAL_UDS_SERVER_CLOSE for %d in thread(%u)!\n",
            ctx->socket, (unsigned int)pthread_self());
        return OSAL_FAILURE;
    }

    osal_mutex_unlock(&ctx->mutex);
    return OSAL_SUCCESS;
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

/* Send request with SCM_RIGHTS fd and receive response */
static int osal_uds_send_recv_with_shm_fd(osal_uds_msg_header *s_header, void *s_body, unsigned int s_body_len,
    int shm_fd, osal_uds_msg_header *r_header, void *r_body, unsigned int r_body_len)
{
    int ret, iov_num = 0;
    struct iovec iov[IOV_SEND_NUM_MAX];
    struct msghdr msg = {0};
    char ctrl_buf[CMSG_SPACE(sizeof(int))];
    osal_uds_thread_ctx_t *ctx = osal_uds_get_thread_ctx();
    if (ctx == NULL || s_header == NULL || r_header == NULL) {
        return OSAL_FAILURE;
    }

    osal_mutex_lock(&ctx->mutex);
    if (ctx->socket < 0 || !ctx->connected) {
        osal_mutex_unlock(&ctx->mutex);
        return OSAL_FAILURE;
    }

    add_iovec(iov, &iov_num, s_header, sizeof(osal_uds_msg_header));
    add_iovec(iov, &iov_num, s_body, s_body_len);

    (void)memset_s(ctrl_buf, sizeof(ctrl_buf), 0, sizeof(ctrl_buf));
    uds_init_msghdr(&msg, iov, iov_num, ctrl_buf, sizeof(ctrl_buf), shm_fd);

    ret = osal_uds_sendmsg_all(ctx->socket, &msg);
    if (ret != OSAL_SUCCESS) {
        osal_mutex_unlock(&ctx->mutex);
        osal_log("send with fd err:%#x in thread(%u)!\n", ret, (unsigned int)pthread_self());
        return OSAL_FAILURE;
    }

    iov_num = 0;
    add_iovec(iov, &iov_num, r_header, sizeof(osal_uds_msg_header));
    add_iovec(iov, &iov_num, r_body, r_body_len);
    msg.msg_iov = iov;
    msg.msg_iovlen = iov_num;
    ret = osal_uds_recvmsg_all(ctx->socket, &msg);
    if (ret != OSAL_SUCCESS) {
        osal_mutex_unlock(&ctx->mutex);
        osal_log("recv with fd err:%#x in thread(%u)!\n", ret, (unsigned int)pthread_self());
        return OSAL_FAILURE;
    }

    if (r_header->type == OSAL_UDS_SERVER_CLOSE) {
        ctx->connected = 0;
        osal_mutex_unlock(&ctx->mutex);
        osal_log("recv server CLOSE for %d in thread(%u)!\n", ctx->socket, (unsigned int)pthread_self());
        return OSAL_FAILURE;
    }

    osal_mutex_unlock(&ctx->mutex);
    return OSAL_SUCCESS;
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

    osal_uds_thread_ctx_t *ctx = osal_uds_get_thread_ctx();
    if (ctx == NULL) {
        osal_log("get ctx failed\n");
        return NULL;
    }

    ret = uds_connect_with_ctx(ctx);
    if (ret != OSAL_SUCCESS) {
        osal_log("connect failed\n");
        return NULL;
    }

    prctl(PR_SET_NAME, "client_hb", 0, 0, 0);

    while (g_heartbeat_running) {
        sleep(OSAL_UDS_HEARTBEAT_INTERVAL);

        osal_uds_heartbeat_req *hb = (osal_uds_heartbeat_req *)req->data;
        req->header.magic = OSAL_UDS_MAGIC;
        req->header.type = OSAL_UDS_HEARTBEAT;
        req->header.seq = 0;
        hb->pid = getpid();
        hb->timestamp = (unsigned int)time(NULL);
        req->header.len = sizeof(osal_uds_heartbeat_req);

        ret = osal_uds_send_recv(req, &resp);
        if (ret < 0 || resp.header.type == OSAL_UDS_SERVER_CLOSE) {
            ctx->connected = 0;
            break;
        }
    }

    return NULL;
}

int osal_uds_reconnect(void)
{
    osal_uds_thread_ctx_t *ctx = osal_uds_get_thread_ctx();
    if (ctx == NULL) {
        return OSAL_FAILURE;
    }

    osal_mutex_lock(&ctx->mutex);

    if (ctx->socket >= 0) {
        close(ctx->socket);
        ctx->socket = -1;
    }
    ctx->connected = 0;

    for (int i = 0; i < OSAL_UDS_RETRY_MAX; i++) {
        ctx->socket = socket(AF_UNIX, SOCK_STREAM, 0);
        if (ctx->socket < 0) {
            usleep(OSAL_UDS_RETRY_INTERVAL_US);
            continue;
        }

        struct sockaddr_un addr;
        (void)memset_s(&addr, sizeof(addr), 0, sizeof(addr));
        addr.sun_family = AF_UNIX;
        (void)strncpy_s(addr.sun_path, sizeof(addr.sun_path), OSAL_UDS_SOCKET_PATH, sizeof(addr.sun_path) - 1);

        if (connect(ctx->socket, (struct sockaddr *)&addr, sizeof(addr)) == 0) {
            ctx->connected = 1;
            osal_mutex_unlock(&ctx->mutex);
            return OSAL_SUCCESS;
        }

        close(ctx->socket);
        ctx->socket = -1;
        usleep(OSAL_UDS_RETRY_INTERVAL_US);
    }

    osal_mutex_unlock(&ctx->mutex);
    return OSAL_FAILURE;
}

static void uds_create_heartbeat_thread()
{
    if (g_heartbeat_running == 0) {
        (void)pthread_create(&g_heartbeat_thread, NULL, osal_uds_client_heartbeat_thread, NULL);
        osal_log("thread(%u) create threadbeat thread(%u)\n", (unsigned int)pthread_self(),
            (unsigned int)g_heartbeat_thread);
        g_heartbeat_running = 1;
    }
}

int osal_uds_client_connect(void)
{
    osal_uds_thread_ctx_t *ctx = osal_uds_get_thread_ctx();
    if (ctx == NULL) {
        return OSAL_FAILURE;
    }

    if (ctx->socket >= 0 && ctx->connected) {
        osal_log("client thread %u already connectd, socket=%d\n", (unsigned int)pthread_self(), ctx->socket);
        return OSAL_SUCCESS;
    }

    if (uds_connect_with_ctx(ctx) != OSAL_SUCCESS) {
        return OSAL_FAILURE;
    }

    uds_create_heartbeat_thread();
    return OSAL_SUCCESS;
}

void osal_uds_client_disconnect(void)
{
    osal_uds_thread_ctx_t *ctx = osal_uds_get_thread_ctx();
    if (ctx == NULL) {
        return;
    }

    osal_mutex_lock(&ctx->mutex);

    if (ctx->socket >= 0) {
        close(ctx->socket);
        ctx->socket = -1;
    }
    ctx->connected = 0;

    osal_mutex_unlock(&ctx->mutex);
}

int osal_uds_client_init(void)
{
    return OSAL_SUCCESS;
}

void osal_uds_client_exit(void)
{
    g_heartbeat_running = 0;
    if (g_heartbeat_thread != 0) {
        pthread_cancel(g_heartbeat_thread);
        pthread_join(g_heartbeat_thread, NULL);
        g_heartbeat_thread = 0;
    }

    osal_uds_client_disconnect();

    osal_uds_thread_ctx_t *ctx = pthread_getspecific(g_uds_thread_key);
    if (ctx != NULL) {
        osal_mutex_destroy(&ctx->mutex);
        free(ctx);
        (void)pthread_key_delete(g_uds_thread_key);
    }
}

int osal_uds_client_is_connected(void)
{
    osal_uds_thread_ctx_t *ctx = osal_uds_get_thread_ctx();
    if (ctx == NULL) {
        return 0;
    }
    return ctx->connected;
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
    (void)memcpy_s(open_req->device_path, OSAL_UDS_MAX_DEV_NAME_LEN - 1, path, strlen(path));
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
    memcpy_s(data_new, data_size, data, data_size);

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
        memcpy_s(data, data_size, data_new, data_size);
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
    if (fd_in) {
        return memcpy_s(fd_out, fds_bytes, fd_in, fds_bytes);
    }
    memset_s(fd_out, fds_bytes, 0, fds_bytes);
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
    if (osal_fd_copy(fds_bytes, &(readfds->fds), read_fd) || osal_fd_copy(fds_bytes, &(writefds->fds), write_fd) ||
        osal_fd_copy(fds_bytes, &(exceptfds->fds), exp_fd)) {
        return OSAL_FAILURE;
    }
    (void)memset_s(res_read, fds_bytes, 0, fds_bytes);
    (void)memset_s(res_write, fds_bytes, 0, fds_bytes);
    (void)memset_s(res_exp, fds_bytes, 0, fds_bytes);
    return 0;
}

static int send_select_request(osal_uds_msg_header *header, osal_uds_select_req *select_req,
    unsigned long *fds, unsigned long fds_len)
{
    osal_uds_msg_header resp;
    int ret = osal_uds_send_recv_multi(header, select_req, sizeof(osal_uds_select_req),
        (void *)fds, fds_len, &resp, NULL, 0, NULL, 0);
    if (ret != OSAL_SUCCESS) {
        return OSAL_FAILURE;
    }
    return resp.ret;
}

static int perform_select_loop(int nfds, long fds_bytes, unsigned long *fds, unsigned long fds_len, int dev,
    long long time, struct timeval *timeout)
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
        ret = send_select_request(&header, &select_req, fds, fds_len);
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

int osal_uds_client_select(int nfds, osal_dev_fd_set *readfds,
    osal_dev_fd_set *writefds, osal_dev_fd_set *exceptfds,
    struct timeval *timeout)
{
    int ret, dev, real_nfds;
    long fds_bytes;
    unsigned long *bits;
    unsigned long stack_fds[8192];
    unsigned long *read_fd, *write_fd, *exp_fd, *res_read, *res_write, *res_exp;
    long long time;

    if (!osal_uds_client_is_connected()) {
        if (osal_uds_client_connect() != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
    }

    ret = validate_parameters(nfds, timeout);
    if (ret != 0) {
        return ret;
    }

    time = calculate_time(timeout);
    if (time == 0) {
        return OSAL_FAILURE;
    }

    dev = readfds->dev;
    real_nfds = (((unsigned int)nfds >> DEV_COUNT_SHIFT) & DEV_COUNT_MASK) + 1;
    fds_bytes = (long)(real_nfds + ((BITS_PER_LONG - 1)) / BITS_PER_LONG);

    bits = stack_fds;
    if (fds_bytes > (long)(sizeof(stack_fds) / FD_PARTS_NUM)) {
        bits = (unsigned long *)malloc(fds_bytes * FD_PARTS_NUM);
        if (!bits) {
            osal_log("malloc %ld fail\n", fds_bytes * FD_PARTS_NUM);
            return OSAL_FAILURE;
        }
    }

    read_fd = bits;
    write_fd = bits + fds_bytes;
    exp_fd = bits + 2 * fds_bytes; /* 2:exp_fd addr index */
    res_read = bits + 3 * fds_bytes; /* 3:res_read addr index */
    res_write = bits + 4 * fds_bytes; /* 4:res_write addr index */
    res_exp = bits + 5 * fds_bytes; /* 5:res_exp addr index */

    ret = copy_and_initialize_fd_sets(fds_bytes, readfds, writefds, exceptfds, read_fd, write_fd, exp_fd,
        res_read, res_write, res_exp);
    if (ret != 0) {
        osal_log("init fds fail\n");
        goto out;
    }

    ret = perform_select_loop(real_nfds, fds_bytes, bits, fds_bytes * FD_PARTS_NUM, dev, time, timeout);

out:
    if (bits != stack_fds) {
        free(bits);
    }
    return ret;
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
            return len - remaining;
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
