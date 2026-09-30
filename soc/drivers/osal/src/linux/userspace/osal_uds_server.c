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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/select.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/prctl.h>
#include <sys/uio.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <pthread.h>
#include <errno.h>
#include <time.h>
#include <stdint.h>
#include <signal.h>
#include "securec.h"
#include "ot_osal.h"
#include "osal_ioctl.h"
#include "osal_uds.h"
#include "module/osal_device.h"
#include "osal_inner.h"

#define OSAL_UDS_MAX_STACK_BUF  4096    /* < 4KB use stack */
#define LISTEN_BACKLOG  10

/* Virtual fd entry */
typedef struct osal_uds_virtual_fd_ {
    int fd;
    struct osal_list_head node;
} osal_uds_virtual_fd;

/* PID heartbeat state */
typedef struct osal_uds_pid_heartbeat_ {
    pid_t client_pid;
    time_t last_heartbeat;
    struct osal_list_head virtual_fds;  /* Virtual fds opened by this PID */
    struct osal_list_head node;
} osal_uds_pid_heartbeat;

/* Server global state */
typedef struct {
    int listen_fd;
    int running;
    pid_t server_pid;
    pthread_t server_thread;
    pthread_t monitor_thread;  /* Heartbeat monitor thread */
    osal_mutex client_mutex;
    osal_mutex pid_heartbeat_mutex;  /* Protect pid_heartbeat_list */
    struct osal_list_head client_list;  /* Client state list */
    struct osal_list_head pid_heartbeat_list;  /* PID heartbeat state list */
} osal_uds_server_global;

static osal_uds_server_global g_server = {
    .listen_fd = -1,
    .running = 0,
    .server_pid = -1,
    .server_thread = 0,
    .monitor_thread = 0,
    .client_mutex = { .mutex = NULL },
    .pid_heartbeat_mutex = { .mutex = NULL },
};

/* Per-handler-thread key pointing at the client_state currently being served, so
 * that a device ioctl handler can mark its shm mapping as retained. */
static pthread_key_t g_uds_server_client_key;
static pthread_once_t g_uds_server_client_key_once = PTHREAD_ONCE_INIT;

static void osal_uds_server_client_key_init(void)
{
    (void)pthread_key_create(&g_uds_server_client_key, NULL);
}

/* Client state structure */
typedef struct osal_uds_client_state_ {
    int client_fd;
    pid_t client_pid;
    time_t last_heartbeat;
    struct osal_list_head node;
    pthread_t handler_thread;
    int pending_shm_fd;             /* SCM_RIGHTS fd */
    int shm_retained;               /* handler asked to keep the shm mapping */
} osal_uds_client_state;

/* Forward declarations */
static int osal_uds_server_create_socket(void);
static void *osal_uds_server_loop(void *arg);
static void *osal_uds_client_handler(void *arg);
static void *osal_uds_heartbeat_monitor(void *arg);
static void osal_uds_cleanup_client(osal_uds_client_state *client_state);
static void osal_uds_broadcast_server_close(void);
static osal_uds_pid_heartbeat *osal_uds_find_pid_heartbeat(pid_t client_pid);
static void osal_uds_close_pid_virtual_fds(pid_t client_pid);

static int osal_uds_mkdir_socket_parent(const char *socket_path)
{
    struct stat dir_stat = {0};
    char socket_dir[sizeof(((struct sockaddr_un *)0)->sun_path)];
    const char *last_slash = strrchr(socket_path, '/');

    if (last_slash == NULL) {
        return OSAL_SUCCESS;  /* no parent directory, nothing to create */
    }

    size_t dir_len = (size_t)(last_slash - socket_path);
    if (dir_len >= sizeof(socket_dir)) {
        dir_len = sizeof(socket_dir) - 1;
    }

    if (memcpy_s(socket_dir, sizeof(socket_dir), socket_path, dir_len) != EOK) {
        osal_log("memcpy %zu bytes failed\n", dir_len);
        return OSAL_FAILURE;
    }
    socket_dir[dir_len] = '\0';

    if (stat(socket_dir, &dir_stat) == 0) {
        return OSAL_SUCCESS;  /* directory already exists */
    }

    if (mkdir(socket_dir, 0755) != 0) { /* 0755 rwxr-xr-x */
        osal_log("mkdir %s failed, %s\n", socket_dir, strerror(errno));
        return OSAL_FAILURE;
    }

    osal_log("created socket directory: %s\n", socket_dir);
    return OSAL_SUCCESS;
}

static int osal_uds_clean_socket(void)
{
    struct stat stat_buf;
    if (stat(OSAL_UDS_SOCKET_PATH, &stat_buf) == 0) {
        if (unlink(OSAL_UDS_SOCKET_PATH) != 0) {
            osal_log("socket file in use, cannot remove\n");
            return OSAL_FAILURE;
        }
    }
    return OSAL_SUCCESS;
}

void osal_uds_close_server_fd(void)
{
    close(g_server.listen_fd);
    g_server.listen_fd = -1;
}

static int osal_uds_server_create_socket(void)
{
    int err;
    /* Create socket */
    g_server.listen_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (g_server.listen_fd < 0) {
        err = errno;
        osal_log("create socket failed, %s\n", strerror(err));
        return OSAL_FAILURE;
    }

    /* Set socket options */
    int opt = 1;
    setsockopt(g_server.listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    /* Ensure parent directory of socket path exists */
    if (osal_uds_mkdir_socket_parent(OSAL_UDS_SOCKET_PATH) != OSAL_SUCCESS) {
        close(g_server.listen_fd);
        g_server.listen_fd = -1;
        return OSAL_FAILURE;
    }

    /* Clean old socket file */
    if (osal_uds_clean_socket() != OSAL_SUCCESS) {
        return OSAL_FAILURE;
    }

    /* Bind address */
    struct sockaddr_un addr;
    (void)memset_s(&addr, sizeof(addr), 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    (void)strncpy_s(addr.sun_path, sizeof(addr.sun_path), OSAL_UDS_SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (bind(g_server.listen_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        err = errno;
        osal_log("bind to %d failed, %s\n", g_server.listen_fd, strerror(err));
        close(g_server.listen_fd);
        g_server.listen_fd = -1;
        return OSAL_FAILURE;
    }

    /* Listen */
    if (listen(g_server.listen_fd, LISTEN_BACKLOG) < 0) {
        err = errno;
        osal_log("listen on %d failed, %s\n", g_server.listen_fd, strerror(err));
        close(g_server.listen_fd);
        g_server.listen_fd = -1;
        (void)osal_uds_clean_socket();
        return OSAL_FAILURE;
    }

    /* Set socket permission */
    chmod(OSAL_UDS_SOCKET_PATH, 0x1b6);  /* 0666 in octal */

    return OSAL_SUCCESS;
}

static void osal_uds_cleanup_client(osal_uds_client_state *client_state)
{
    if (client_state == NULL) {
        return;
    }

    /* [POOL-DECOUP] Per-connection fd_list removed. virtual fds are owned and
     * cleaned up by the PID heartbeat mechanism (osal_uds_close_pid_virtual_fds),
     * independent of any single UDS connection. A pooled connection may be
     * closed while its client thread's vfds live on until PID heartbeat timeout. */

    if (client_state->client_fd >= 0) {
        int fd = client_state->client_fd;
        client_state->client_fd = -1;
        close(fd);
    }

    osal_mutex_lock(&g_server.client_mutex);
    osal_list_del(&client_state->node);
    osal_mutex_unlock(&g_server.client_mutex);

    free(client_state);
}

/* Find PID heartbeat state */
static osal_uds_pid_heartbeat *osal_uds_find_pid_heartbeat(pid_t client_pid)
{
    osal_uds_pid_heartbeat *entry;
    osal_list_for_each_entry(entry, &g_server.pid_heartbeat_list, node) {
        if (entry->client_pid == client_pid) {
            return entry;
        }
    }
    return NULL;
}

/* Add virtual fd to PID's tracking list */
static void osal_uds_add_virtual_fd_to_pid(pid_t client_pid, int virtual_fd)
{
    osal_uds_pid_heartbeat *pid_hb = osal_uds_find_pid_heartbeat(client_pid);

    if (pid_hb == NULL) {
        pid_hb = malloc(sizeof(osal_uds_pid_heartbeat));
        if (pid_hb == NULL) {
            osal_log("failed to alloc pid_heartbeat for pid=%d\n", client_pid);
            return;
        }
        pid_hb->client_pid = client_pid;
        pid_hb->last_heartbeat = time(NULL);
        OSAL_INIT_LIST_HEAD(&pid_hb->virtual_fds);
        osal_mutex_lock(&g_server.pid_heartbeat_mutex);
        osal_list_add(&pid_hb->node, &g_server.pid_heartbeat_list);
        osal_mutex_unlock(&g_server.pid_heartbeat_mutex);
        osal_log("created pid_heartbeat for pid=%d, vfd=%d\n", client_pid, virtual_fd);
    }

    /* Add virtual fd to list (check duplicates) */
    osal_uds_virtual_fd *vfd;
    int found = 0;
    osal_mutex_lock(&g_server.pid_heartbeat_mutex);
    osal_list_for_each_entry(vfd, &pid_hb->virtual_fds, node) {
        if (vfd->fd == virtual_fd) {
            found = 1;
            break;
        }
    }
    if (!found) {
        osal_uds_virtual_fd *vfd_copy = malloc(sizeof(osal_uds_virtual_fd));
        if (vfd_copy) {
            vfd_copy->fd = virtual_fd;
            osal_list_add(&vfd_copy->node, &pid_hb->virtual_fds);
        }
    }
    osal_mutex_unlock(&g_server.pid_heartbeat_mutex);
}

/* Remove virtual fd from PID's tracking list */
static void osal_uds_remove_virtual_fd_from_pid(pid_t client_pid, int virtual_fd)
{
    osal_uds_pid_heartbeat *pid_hb = osal_uds_find_pid_heartbeat(client_pid);
    if (pid_hb == NULL) {
        return;
    }

    osal_uds_virtual_fd *vfd, *vfd_tmp;
    osal_mutex_lock(&g_server.pid_heartbeat_mutex);
    osal_list_for_each_entry_safe(vfd, vfd_tmp, &pid_hb->virtual_fds, node) {
        if (vfd->fd == virtual_fd) {
            osal_list_del(&vfd->node);
            free(vfd);
            break;
        }
    }
    osal_mutex_unlock(&g_server.pid_heartbeat_mutex);
}

/* Update heartbeat time for PID */
static void osal_uds_update_heartbeat(pid_t client_pid)
{
    osal_uds_pid_heartbeat *pid_hb = osal_uds_find_pid_heartbeat(client_pid);
    if (pid_hb == NULL) {
        /* First heartbeat, create entry */
        pid_hb = malloc(sizeof(osal_uds_pid_heartbeat));
        if (pid_hb == NULL) {
            return;
        }
        pid_hb->client_pid = client_pid;
        pid_hb->last_heartbeat = time(NULL);
        OSAL_INIT_LIST_HEAD(&pid_hb->virtual_fds);
        osal_mutex_lock(&g_server.pid_heartbeat_mutex);
        osal_list_add(&pid_hb->node, &g_server.pid_heartbeat_list);
        osal_mutex_unlock(&g_server.pid_heartbeat_mutex);
        osal_log("created pid_heartbeat on first heartbeat for pid=%d\n", client_pid);
    } else {
        osal_mutex_lock(&g_server.pid_heartbeat_mutex);
        pid_hb->last_heartbeat = time(NULL);
        osal_mutex_unlock(&g_server.pid_heartbeat_mutex);
    }
}

/* Close all virtual fds for a PID */
static void osal_uds_close_pid_virtual_fds(pid_t client_pid)
{
    osal_uds_pid_heartbeat *pid_hb = osal_uds_find_pid_heartbeat(client_pid);
    if (pid_hb == NULL) {
        return;
    }

    osal_log("closing all virtual fds for pid=%d\n", client_pid);

    osal_uds_virtual_fd *vfd, *vfd_tmp;
    osal_mutex_lock(&g_server.pid_heartbeat_mutex);
    osal_list_for_each_entry_safe(vfd, vfd_tmp, &pid_hb->virtual_fds, node) {
        osal_log("closing virtual_fd=%d\n", vfd->fd);
        osal_closedev(vfd->fd);
        osal_list_del(&vfd->node);
        free(vfd);
    }
    osal_list_del(&pid_hb->node);
    free(pid_hb);
    osal_mutex_unlock(&g_server.pid_heartbeat_mutex);
}

/* Heartbeat monitor thread - check timeout */
static void *osal_uds_heartbeat_monitor(void *arg)
{
    (void)arg;
    prctl(PR_SET_NAME, "heartbeat_monitor", 0, 0, 0);

    while (g_server.running) {
        sleep(1);  /* Check every second */

        time_t now = time(NULL);
        osal_uds_pid_heartbeat *entry, *tmp;

        osal_mutex_lock(&g_server.pid_heartbeat_mutex);
        osal_list_for_each_entry_safe(entry, tmp, (struct osal_list_head *)&g_server.pid_heartbeat_list, node) {
            double elapsed = difftime(now, entry->last_heartbeat);
            if (elapsed > OSAL_UDS_HEARTBEAT_TIMEOUT) {
                if (elapsed > OSAL_UDS_HEARTBEAT_TIMEOUT * 2) { /* 2x timeout */
                    /* System clock jumped (e.g. NTP sync on boot). Refresh instead of timeout. */
                    entry->last_heartbeat = now;
                    continue;
                }
                pid_t expired_pid = entry->client_pid;
                osal_mutex_unlock(&g_server.pid_heartbeat_mutex);

                osal_log("heartbeat timeout for pid=%d, closing all virtual fds\n", expired_pid);
                osal_uds_close_pid_virtual_fds(expired_pid);

                osal_mutex_lock(&g_server.pid_heartbeat_mutex);
            }
        }
        osal_mutex_unlock(&g_server.pid_heartbeat_mutex);
    }

    return NULL;
}

static void osal_uds_broadcast_server_close(void)
{
    osal_uds_client_state *client;
    osal_uds_client_state *tmp;

    osal_uds_msg resp;
    (void)memset_s(&resp, sizeof(resp), 0, sizeof(resp));
    resp.header.magic = OSAL_UDS_MAGIC;
    resp.header.type = OSAL_UDS_SERVER_CLOSE;
    resp.header.seq = 0;
    resp.header.ret = OSAL_SUCCESS;
    resp.header.len = 0;

    osal_list_for_each_entry_safe(client, tmp, (struct osal_list_head *)&g_server.client_list, node) {
        (void)send(client->client_fd, &resp, sizeof(resp), MSG_NOSIGNAL);
    }
}

static int osal_uds_cmd_reply_simple(osal_uds_msg_header *header, osal_uds_client_state *client_state, int result)
{
    int ret;
    osal_uds_msg_header resp_header;
    resp_header.magic = OSAL_UDS_MAGIC;
    resp_header.seq = header->seq;
    resp_header.type = OSAL_UDS_RESPONSE;
    resp_header.len = 0;
    resp_header.ret = result;

    ret = send(client_state->client_fd, &resp_header, sizeof(osal_uds_msg_header), MSG_NOSIGNAL);
    if (ret <= 0) {
        return OSAL_FAILURE;
    }
    return OSAL_SUCCESS;
}

#define IOV_SEND_NUM 2
static int osal_uds_cmd_reply(osal_uds_client_state *client_state, osal_uds_msg_header *resp_header, void *resp_body)
{
    int ret;
    struct iovec iov[IOV_SEND_NUM];
    struct msghdr msg = {0};

    if (resp_header == NULL || client_state == NULL) {
        return OSAL_FAILURE;
    }

    iov[0].iov_base = resp_header;
    iov[0].iov_len = sizeof(osal_uds_msg_header);
    iov[1].iov_base = resp_body;
    iov[1].iov_len = resp_header->len;

    msg.msg_iov = iov;
    msg.msg_iovlen = IOV_SEND_NUM;

    ret = osal_uds_sendmsg_all(client_state->client_fd, &msg);
    if (ret != OSAL_SUCCESS) {
        return OSAL_FAILURE;
    }

    return OSAL_SUCCESS;
}

/* [POOL-DECOUP] Per-connection virtual-fd tracking (add/remove_client_virtual_fd,
 * osal_uds_client_fd, client_state->fd_list) removed. Virtual fds are owned by
 * PID via pid_heartbeat and resolved globally via osal_device's minor-map. */


static int osal_uds_cmd_open(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret, virtual_fd;
    osal_uds_open_req open_req_data;
    osal_uds_open_resp open_resp_data;
    osal_uds_msg_header resp_header;

    ret = osal_uds_recv_all(client_state->client_fd, &open_req_data, sizeof(osal_uds_open_req));
    if (ret <= 0) {
        osal_log("recv from %d error:%d(%s)\n", client_state->client_fd, ret, strerror(errno));
        return OSAL_FAILURE;
    }

    client_state->client_pid = open_req_data.pid; /* refresh client pid */

    virtual_fd = osal_opendev(open_req_data.device_path, open_req_data.flags);
    if (virtual_fd < 0) {
        ret = osal_uds_cmd_reply_simple(header, client_state, OSAL_FAILURE);
    } else {
        resp_header.magic = OSAL_UDS_MAGIC;
        resp_header.seq = header->seq;
        resp_header.type = OSAL_UDS_RESPONSE;
        resp_header.len = sizeof(osal_uds_open_resp);
        resp_header.ret = OSAL_SUCCESS;
        open_resp_data.virtual_fd = virtual_fd;

        /* [POOL-DECOUP] Virtual fd ownership is now tracked purely by PID
         * (pid_heartbeat) for heartbeat-based cleanup. The per-connection
         * fd_list tracking is removed: device ops (osd_*dev) resolve the fd
         * via the global g_osal_minor_map and do not depend on the connection.
         * This allows multiple client threads to share a pooled connection. */
        osal_uds_add_virtual_fd_to_pid(client_state->client_pid, virtual_fd);
        ret = osal_uds_cmd_reply(client_state, &resp_header, &open_resp_data);
    }

    return ret;
}

static int osal_uds_cmd_close(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;
    osal_uds_close_req close_req_data;

    ret = osal_uds_recv_all(client_state->client_fd, &close_req_data, sizeof(osal_uds_close_req));
    if (ret <= 0) {
        osal_log("recv from %d error:%d(%s)\n", client_state->client_fd, ret, strerror(errno));
        return OSAL_FAILURE;
    }

    ret = osal_closedev(close_req_data.virtual_fd);
    if (ret == OSAL_SUCCESS) {
        /* [POOL-DECOUP] Per-connection fd_list tracking removed.
         * osal_closedev() already frees the global minor-map entry; we only
         * sync the PID-owned vfd record so heartbeat cleanup stays consistent. */
        if (client_state->client_pid > 0) {
            osal_uds_remove_virtual_fd_from_pid(client_state->client_pid, close_req_data.virtual_fd);
        }
    }

    return osal_uds_cmd_reply_simple(header, client_state, ret);
}

static int osal_uds_cmd_readdev(osal_uds_msg_header *header, osal_uds_client_state *client_state,
    osal_uds_read_req *read_req_data, void *buf)
{
    osal_uds_msg_header resp_header;
    int count = osal_readdev(read_req_data->virtual_fd, buf, read_req_data->count);

    resp_header.magic = OSAL_UDS_MAGIC;
    resp_header.seq = header->seq;
    resp_header.type = OSAL_UDS_RESPONSE;
    resp_header.len = (count > 0) ? (unsigned int)count : 0;
    resp_header.ret = count;

    return osal_uds_cmd_reply(client_state, &resp_header, buf);
}

static int osal_uds_cmd_read_small(osal_uds_msg_header *header, osal_uds_client_state *client_state,
    osal_uds_read_req *read_req_data)
{
    char buf[OSAL_UDS_MAX_STACK_BUF];
    return osal_uds_cmd_readdev(header, client_state, read_req_data, buf);
}

static int osal_uds_cmd_read_big(osal_uds_msg_header *header, osal_uds_client_state *client_state,
    osal_uds_read_req *read_req_data)
{
    int ret;
    char *buf = (char *)malloc(read_req_data->count);
    if (buf == NULL) {
        return osal_uds_cmd_reply_simple(header, client_state, OSAL_FAILURE);
    }

    ret = osal_uds_cmd_readdev(header, client_state, read_req_data, buf);
    free(buf);
    return ret;
}

static int osal_uds_cmd_read(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;
    osal_uds_read_req read_req_data;

    ret = osal_uds_recv_all(client_state->client_fd, &read_req_data, sizeof(osal_uds_read_req));
    if (ret <= 0) {
        osal_log("recv from %d error:%d(%s)\n", client_state->client_fd, ret, strerror(errno));
        return OSAL_FAILURE;
    }

    if (read_req_data.count <= OSAL_UDS_MAX_STACK_BUF) {
        ret = osal_uds_cmd_read_small(header, client_state, &read_req_data);
    } else {
        ret = osal_uds_cmd_read_big(header, client_state, &read_req_data);
    }

    return ret;
}

static int osal_uds_cmd_writedev(osal_uds_msg_header *header, osal_uds_client_state *client_state, void *buf)
{
    int ret;
    osal_uds_write_req *write_req_data;

    ret = osal_uds_recv_all(client_state->client_fd, buf, header->len);
    if (ret <= 0) {
        osal_log("recv from %d error:%d(%s)\n", client_state->client_fd, ret, strerror(errno));
        return OSAL_FAILURE;
    }

    write_req_data = (osal_uds_write_req *)buf;
    ret = osal_writedev(write_req_data->virtual_fd, write_req_data->buf, write_req_data->count);
    return osal_uds_cmd_reply_simple(header, client_state, ret);
}

static int osal_uds_cmd_write_small(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    char buf[OSAL_UDS_MAX_STACK_BUF + sizeof(osal_uds_write_req)];
    return osal_uds_cmd_writedev(header, client_state, buf);
}

static int osal_uds_cmd_write_big(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;

    char *buf = (char *)malloc(header->len);
    if (buf == NULL) {
        return osal_uds_cmd_reply_simple(header, client_state, OSAL_FAILURE);
    }

    ret = osal_uds_cmd_writedev(header, client_state, buf);

    free(buf);
    return ret;
}

static int osal_uds_cmd_write(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;

    if (header->len < sizeof(osal_uds_write_req) + OSAL_UDS_MAX_STACK_BUF) {
        ret = osal_uds_cmd_write_small(header, client_state);
    } else {
        ret = osal_uds_cmd_write_big(header, client_state);
    }

    return ret;
}

static int osal_uds_cmd_ioctldev(osal_uds_msg_header *header, osal_uds_client_state *client_state, void *buf)
{
    int ret;
    unsigned int arg_size = 0;
    osal_uds_ioctl_req *ioctl_req;
    osal_uds_msg_header resp_header;

    ret = osal_uds_recv_all(client_state->client_fd, buf, header->len);
    if (ret <= 0) {
        osal_log("recv from %d error:%d(%s)\n", client_state->client_fd, ret, strerror(errno));
        return OSAL_FAILURE;
    }

    if (header->len > sizeof(osal_uds_ioctl_req)) {
        arg_size = header->len - sizeof(osal_uds_ioctl_req);
    }
    
    ioctl_req = (osal_uds_ioctl_req *)buf;
    if (arg_size == 0) {
        ret = osal_ioctldev(ioctl_req->virtual_fd, ioctl_req->cmd, 0);
    } else {
        ret = osal_ioctldev(ioctl_req->virtual_fd, ioctl_req->cmd, (unsigned long)(uintptr_t)ioctl_req->arg);
    }

    resp_header.magic = OSAL_UDS_MAGIC;
    resp_header.seq = header->seq;
    resp_header.type = OSAL_UDS_RESPONSE;
    resp_header.len = header->len;
    resp_header.ret = ret;

    if (!(_IOC_DIR(ioctl_req->cmd) & _IOC_READ)) {
        resp_header.len -= arg_size; /* ioctl not read */
    }

    return osal_uds_cmd_reply(client_state, &resp_header, buf);
}

static int osal_uds_cmd_ioctl_small(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    char buf[OSAL_UDS_MAX_STACK_BUF + sizeof(osal_uds_ioctl_req)];
    return osal_uds_cmd_ioctldev(header, client_state, buf);
}

static int osal_uds_cmd_ioctl_big(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;

    char *buf = (char *)malloc(header->len);
    if (buf == NULL) {
        return osal_uds_cmd_reply_simple(header, client_state, OSAL_FAILURE);
    }

    ret = osal_uds_cmd_ioctldev(header, client_state, buf);

    free(buf);
    return ret;
}

static int osal_uds_cmd_ioctl_with_shm(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;
    int shm_fd;
    void *shm_addr = NULL;
    osal_uds_ioctl_shm_req ioctl_req;
    osal_uds_msg_header resp_header;

    shm_fd = client_state->pending_shm_fd;
    if (shm_fd < 0) {
        osal_log("no valid shm fd in client_state\n");
        return OSAL_FAILURE;
    }

    ret = osal_uds_recv_all(client_state->client_fd, &ioctl_req, sizeof(ioctl_req));
    if (ret <= 0) {
        osal_log("recv ioctl_req failed, ret=%d\n", ret);
        close(shm_fd);
        return OSAL_FAILURE;
    }

    /* mmap shared memory */
    shm_addr = mmap(NULL, ioctl_req.data_size, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    close(shm_fd);  /* Close fd, mmap remains valid */

    if (shm_addr == MAP_FAILED) {
        osal_log("mmap failed, size=%u, errno=%d\n", ioctl_req.data_size, errno);
        return OSAL_FAILURE;
    }

    client_state->shm_retained = 0;
    ret = osal_ioctldev(ioctl_req.virtual_fd, ioctl_req.cmd, (unsigned long)(uintptr_t)shm_addr);

    resp_header.magic = OSAL_UDS_MAGIC;
    resp_header.seq = header->seq;
    resp_header.type = OSAL_UDS_RESPONSE;
    resp_header.len = sizeof(ioctl_req);
    resp_header.ret = ret;
    ret = osal_uds_cmd_reply(client_state, &resp_header, &ioctl_req);
    if (ret != OSAL_SUCCESS) {
        osal_log("reply failed\n");
    }

    if (!client_state->shm_retained) {
        munmap(shm_addr, ioctl_req.data_size);
    }
    client_state->shm_retained = 0;
    return ret;
}

void osal_uds_retain_shm(void)
{
    osal_uds_client_state *client_state = pthread_getspecific(g_uds_server_client_key);
    if (client_state != NULL) {
        client_state->shm_retained = 1;
    }
}

void osal_uds_release_shm(void *shm_addr, size_t shm_size)
{
    if (shm_addr != NULL && shm_size > 0) {
        munmap(shm_addr, shm_size);
    }
}

static int osal_uds_cmd_ioctl(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;

    if (client_state && (client_state->pending_shm_fd >= 0)) {
        return osal_uds_cmd_ioctl_with_shm(header, client_state);
    }

    if (header->len < sizeof(osal_uds_ioctl_req) + OSAL_UDS_MAX_STACK_BUF) {
        ret = osal_uds_cmd_ioctl_small(header, client_state);
    } else {
        ret = osal_uds_cmd_ioctl_big(header, client_state);
    }

    return ret;
}

#ifdef OSAL_UDS_TEST
static int osal_uds_cmd_test(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;
    char *buf = NULL;
    unsigned int data_size = 0;
    osal_uds_test_req *test_req;
    osal_uds_msg_header resp_header;

    buf = (char *)malloc(header->len);
    if (buf == NULL) {
        return osal_uds_cmd_reply_simple(header, client_state, OSAL_FAILURE);
    }

    ret = osal_uds_recv_all(client_state->client_fd, buf, header->len);
    if (ret <= 0) {
        osal_log("recv from %d error:%d(%s)\n", client_state->client_fd, ret, strerror(errno));
        ret = OSAL_FAILURE;
        goto exit;
    }

    test_req = (osal_uds_test_req *)buf;
    data_size = test_req->data_size;
    if (data_size > 0) {
        *(buf + sizeof(osal_uds_test_req)) = UDS_TEST_MAGIC_BYTE;
    }

    resp_header.magic = OSAL_UDS_MAGIC;
    resp_header.seq = header->seq;
    resp_header.type = OSAL_UDS_RESPONSE;
    resp_header.len = header->len;
    resp_header.ret = ret;

    ret = osal_uds_cmd_reply(client_state, &resp_header, buf);
exit:
    free(buf);
    return ret;
}

static int osal_uds_cmd_test_with_shm(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;
    int shm_fd;
    void *shm_addr = NULL;
    osal_uds_test_req test_req;

    shm_fd = client_state->pending_shm_fd;
    if (shm_fd < 0) {
        osal_log("no valid shm fd in client_state\n");
        return OSAL_FAILURE;
    }

    ret = osal_uds_recv_all(client_state->client_fd, &test_req, sizeof(test_req));
    if (ret <= 0) {
        osal_log("recv test req failed, ret=%d\n", ret);
        close(shm_fd);
        return OSAL_FAILURE;
    }

    /* mmap shared memory */
    shm_addr = mmap(NULL, test_req.data_size, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    close(shm_fd);  /* Close fd, mmap remains valid */

    if (shm_addr == MAP_FAILED) {
        osal_log("mmap failed, size=%u, errno=%d\n", test_req.data_size, errno);
        return OSAL_FAILURE;
    }

    if (test_req.data_size > 0) {
        *(char *)shm_addr = UDS_TEST_MAGIC_BYTE;
    }

    ret = osal_uds_cmd_reply_simple(header, client_state, ret);
    if (ret != OSAL_SUCCESS) {
        osal_log("reply failed\n");
    }

    munmap(shm_addr, test_req.data_size);
    return ret;
}
#endif

static int osal_uds_cmd_selectdev(osal_uds_msg_header *header, osal_uds_client_state *client_state, void *buf)
{
    int ret;
    osal_uds_select_req *select_req;
    unsigned long *read_fd, *write_fd, *exp_fd, *res_read, *res_write, *res_exp;
    osal_uds_msg_header resp_header;

    ret = osal_uds_recv_all(client_state->client_fd, buf, header->len);
    if (ret <= 0) {
        osal_log("recv from %d error:%d(%s)\n", client_state->client_fd, ret, strerror(errno));
        return OSAL_FAILURE;
    }

    select_req = (osal_uds_select_req *)buf;
    read_fd = (unsigned long *)(uintptr_t)select_req->fds;
    write_fd = read_fd + select_req->fds_bytes;
    exp_fd = read_fd + 2 * select_req->fds_bytes; /* 2:exp_fd addr index */
    res_read = read_fd + 3 * select_req->fds_bytes; /* 3:res_read addr index */
    res_write = read_fd + 4 * select_req->fds_bytes; /* 4:res_write addr index */
    res_exp = read_fd + 5 * select_req->fds_bytes; /* 5:res_exp addr index */
    (void)memset_s(res_read, 3 * select_req->fds_bytes * sizeof(unsigned long), 0, /* 3:result fd sets */
        3 * select_req->fds_bytes * sizeof(unsigned long)); /* 3:result fd sets */

    ret = osal_select(select_req->nfds, read_fd, write_fd, exp_fd, res_read, res_write, res_exp, select_req->dev);

    resp_header.magic = OSAL_UDS_MAGIC;
    resp_header.seq = header->seq;
    resp_header.type = OSAL_UDS_RESPONSE;
    /* Always send the full result buffer so the client's recvmsg (which expects a
     * fixed payload size) does not block indefinitely on error paths. */
    resp_header.len = (unsigned int)(3 * select_req->fds_bytes * sizeof(unsigned long)); /* 3:result fd sets */
    resp_header.ret = ret;

    return osal_uds_cmd_reply(client_state, &resp_header, res_read);
}

static int osal_uds_cmd_select_small(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    char buf[OSAL_UDS_MAX_STACK_BUF + sizeof(osal_uds_select_req)];
    return osal_uds_cmd_selectdev(header, client_state, buf);
}

static int osal_uds_cmd_select_big(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;
    char *buf = (char *)malloc(header->len);
    if (buf == NULL) {
        return osal_uds_cmd_reply_simple(header, client_state, OSAL_FAILURE);
    }

    ret = osal_uds_cmd_selectdev(header, client_state, buf);
    free(buf);
    return ret;
}

static int osal_uds_cmd_select(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;

    if (header->len < sizeof(osal_uds_select_req) + OSAL_UDS_MAX_STACK_BUF) {
        ret = osal_uds_cmd_select_small(header, client_state);
    } else {
        ret = osal_uds_cmd_select_big(header, client_state);
    }

    return ret;
}

static int osal_uds_cmd_heartbeat(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret;
    osal_uds_heartbeat_req hb_req_data;
    osal_uds_heartbeat_resp hb_resp_data;
    osal_uds_msg_header resp_header;

    ret = osal_uds_recv_all(client_state->client_fd, &hb_req_data, sizeof(osal_uds_heartbeat_req));
    if (ret <= 0) {
        osal_log("recv from %d error:%d(%s)\n", client_state->client_fd, ret, strerror(errno));
        return OSAL_FAILURE;
    }

    client_state->client_pid = hb_req_data.pid;
    client_state->last_heartbeat = time(NULL);

    /* Update heartbeat time for PID-based timeout detection */
    osal_uds_update_heartbeat(hb_req_data.pid);

    resp_header.magic = OSAL_UDS_MAGIC;
    resp_header.seq = header->seq;
    resp_header.type = OSAL_UDS_RESPONSE;
    resp_header.len = sizeof(osal_uds_heartbeat_resp);
    resp_header.ret = OSAL_SUCCESS;
    hb_resp_data.server_pid = getpid();
    ret = osal_uds_cmd_reply(client_state, &resp_header, &hb_resp_data);

    return ret;
}

static int osal_uds_cmd_distribute(osal_uds_msg_header *header, osal_uds_client_state *client_state)
{
    int ret = OSAL_SUCCESS;
    switch (header->type) {
        case OSAL_UDS_OPEN:
            ret = osal_uds_cmd_open(header, client_state);
            break;
        case OSAL_UDS_CLOSE:
            ret = osal_uds_cmd_close(header, client_state);
            break;
        case OSAL_UDS_READ:
            ret = osal_uds_cmd_read(header, client_state);
            break;
        case OSAL_UDS_WRITE:
            ret = osal_uds_cmd_write(header, client_state);
            break;
        case OSAL_UDS_IOCTL:
            ret = osal_uds_cmd_ioctl(header, client_state);
            break;
        case OSAL_UDS_SELECT:
            ret = osal_uds_cmd_select(header, client_state);
            break;
        case OSAL_UDS_HEARTBEAT:
            ret = osal_uds_cmd_heartbeat(header, client_state);
            break;
#ifdef OSAL_UDS_TEST
        case OSAL_UDS_CMD_TEST:
            ret = osal_uds_cmd_test(header, client_state);
            break;
        case OSAL_UDS_CMD_TEST_WITH_SHM:
            ret = osal_uds_cmd_test_with_shm(header, client_state);
            break;
#endif
        default:
            ret = OSAL_FAILURE;
            osal_log("unkown type: %#x\n", header->type);
            break;
    }
    return ret;
}

static void *osal_uds_client_handler(void *arg)
{
    int ret;
    osal_uds_msg_header header;
    osal_uds_client_state *client_state = (osal_uds_client_state *)arg;
    struct iovec iov[1];
    struct msghdr msg = {0};
    char ctrl_buf[CMSG_SPACE(sizeof(int))];

    prctl(PR_SET_NAME, "server_process", 0, 0, 0);
    osal_log("client(%d) process thread(%u) START\n", client_state->client_fd, (unsigned int)pthread_self());

    (void)pthread_once(&g_uds_server_client_key_once, osal_uds_server_client_key_init);
    (void)pthread_setspecific(g_uds_server_client_key, client_state);

    while (g_server.running) {
        /* recv SCM_RIGHTS */
        (void)memset_s(ctrl_buf, sizeof(ctrl_buf), 0, sizeof(ctrl_buf));
        iov[0].iov_base = &header;
        iov[0].iov_len = sizeof(header);
        msg.msg_iov = iov;
        msg.msg_iovlen = 1;
        msg.msg_control = ctrl_buf;
        msg.msg_controllen = sizeof(ctrl_buf);

        ret = osal_uds_recvmsg_all(client_state->client_fd, &msg);
        if (ret != OSAL_SUCCESS) {
            osal_log("recv msg header from %d error:%d(%s)\n", client_state->client_fd, ret, strerror(errno));
            break;
        }

        if (header.magic != OSAL_UDS_MAGIC) {
            osal_log("magic dismatch: expect %#x but %#x, msg type: %#x\n", OSAL_UDS_MAGIC, header.magic, header.type);
            break;
        }

        /* Save fd to client_state if SCM_RIGHTS was received (for WITH_SHM type) */
        struct cmsghdr *cmsg = CMSG_FIRSTHDR(&msg);
        if (cmsg && cmsg->cmsg_level == SOL_SOCKET && cmsg->cmsg_type == SCM_RIGHTS) {
            client_state->pending_shm_fd = *(int *)CMSG_DATA(cmsg);
        } else {
            client_state->pending_shm_fd = -1;
        }

        ret = osal_uds_cmd_distribute(&header, client_state);
        if (ret != OSAL_SUCCESS) {
            break;
        }
    }

    osal_log("client(%d) process thread(%u) EXIT!!!\n", client_state->client_fd, (unsigned int)pthread_self());
    osal_uds_cleanup_client(client_state);
    return NULL;
}

static void *osal_uds_server_loop(void *arg)
{
    (void)arg;
    int client_fd;
    struct sockaddr_un client_addr;
    socklen_t client_len = sizeof(client_addr);
    OSAL_INIT_LIST_HEAD(&g_server.client_list);
    OSAL_INIT_LIST_HEAD(&g_server.pid_heartbeat_list);
    osal_mutex_init(&g_server.client_mutex);
    osal_mutex_init(&g_server.pid_heartbeat_mutex);

    prctl(PR_SET_NAME, "server_main", 0, 0, 0);

    while (g_server.running) {
        client_fd = accept(g_server.listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            if (g_server.running) {
                usleep(10000);  /* 10000 = 10ms */
            }
            continue;
        }
        osal_log("accept client %d\n", client_fd);

        osal_uds_client_state *client_state = malloc(sizeof(osal_uds_client_state));
        if (!client_state) {
            osal_log("%d client_state malloc failed\n", client_fd);
            close(client_fd);
            continue;
        }

        client_state->client_fd = client_fd;
        client_state->client_pid = -1;
        client_state->last_heartbeat = time(NULL);
        client_state->shm_retained = 0;

        osal_mutex_lock(&g_server.client_mutex);
        osal_list_add(&client_state->node, (struct osal_list_head *)&g_server.client_list);
        osal_mutex_unlock(&g_server.client_mutex);

        pthread_attr_t attr;
        pthread_attr_init(&attr);
        pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
        if (pthread_create(&client_state->handler_thread, &attr, osal_uds_client_handler, client_state) != 0) {
            osal_log("%d client thread create failed\n", client_fd);
            osal_uds_cleanup_client(client_state);
        }
        pthread_attr_destroy(&attr);
    }

    return NULL;
}

int osal_uds_server_start(void)
{
    if (g_server.running) {
        return OSAL_SUCCESS;
    }

    /* Ignore SIGPIPE to prevent server crash when client disconnects */
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        osal_log("sig PIPE ignore failed\n");
        return OSAL_FAILURE;
    }

    /* Create listening socket */
    if (osal_uds_server_create_socket() != OSAL_SUCCESS) {
        return OSAL_FAILURE;
    }

    /* Start server thread */
    g_server.running = 1;
    g_server.server_pid = getpid();

    int ret = pthread_create(&g_server.server_thread, NULL, osal_uds_server_loop, NULL);
    if (ret != 0) {
        g_server.running = 0;
        close(g_server.listen_fd);
        g_server.listen_fd = -1;
        (void)osal_uds_clean_socket();
        osal_log("pthread_create failed\n");
        return OSAL_FAILURE;
    }

    /* Start heartbeat monitor thread */
    ret = pthread_create(&g_server.monitor_thread, NULL, osal_uds_heartbeat_monitor, NULL);
    if (ret != 0) {
        osal_log("heartbeat monitor pthread_create failed\n");
        /* Server continues even if monitor fails */
    }

    return OSAL_SUCCESS;
}

void osal_uds_server_stop(void)
{
    if (!g_server.running) {
        return;
    }

    g_server.running = 0;

    /* Broadcast server close to all clients */
    osal_uds_broadcast_server_close();

    /* Close listening socket to unblock accept */
    if (g_server.listen_fd >= 0) {
        close(g_server.listen_fd);
        g_server.listen_fd = -1;
    }

    /* Wait for server thread */
    if (g_server.server_thread != 0) {
        pthread_cancel(g_server.server_thread);
        pthread_join(g_server.server_thread, NULL);
        g_server.server_thread = 0;
    }

    /* Wait for heartbeat monitor thread */
    if (g_server.monitor_thread != 0) {
        pthread_join(g_server.monitor_thread, NULL);
        g_server.monitor_thread = 0;
    }

    /* Clean up all clients */
    osal_uds_client_state *client, *tmp;
    osal_list_for_each_entry_safe(client, tmp, (struct osal_list_head *)&g_server.client_list, node) {
        osal_uds_cleanup_client(client);
    }

    osal_mutex_destroy(&g_server.client_mutex);

    /* Clean up PID heartbeat list and close all virtual fds */
    osal_uds_pid_heartbeat *pid_hb, *pid_hb_tmp;
    osal_mutex_lock(&g_server.pid_heartbeat_mutex);
    osal_list_for_each_entry_safe(pid_hb, pid_hb_tmp, &g_server.pid_heartbeat_list, node) {
        /* Close all virtual fds for this PID */
        osal_uds_virtual_fd *vfd, *vfd_tmp;
        osal_list_for_each_entry_safe(vfd, vfd_tmp, &pid_hb->virtual_fds, node) {
            osal_log("server_stop: closing virtual_fd=%d\n", vfd->fd);
            osal_closedev(vfd->fd);
            osal_list_del(&vfd->node);
            free(vfd);
        }
        osal_list_del(&pid_hb->node);
        free(pid_hb);
    }
    osal_mutex_unlock(&g_server.pid_heartbeat_mutex);
    osal_mutex_destroy(&g_server.pid_heartbeat_mutex);

    /* Remove socket file */
    (void)osal_uds_clean_socket();

    g_server.server_pid = -1;
}

int osal_uds_is_server_running(void)
{
    return g_server.running;
}
