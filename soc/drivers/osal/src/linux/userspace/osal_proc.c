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

#include <fcntl.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <stdint.h>
#include "securec.h"
#include "ot_osal.h"
#include "osal_inner.h"
#include "ot_proc.h"
#include "osal_inner.h"

typedef struct {
    int         thread_stop;
    pthread_t       thread;
} proc_thread;

typedef struct proc_hdl {
    osal_proc_entry proc_info;
    unsigned long show_buf;
    struct proc_hdl *next;
} proc_handler;
proc_handler *proc_head = NULL;
static proc_thread g_proc_thread;
static int g_proc_fd = -1;

static proc_handler *add_list(const char *name)
{
    proc_handler *tmp;
    tmp = (proc_handler*)malloc(sizeof(proc_handler));
    if (tmp == NULL) {
        return NULL;
    }
    (void)memset_s(&tmp->proc_info, sizeof(tmp->proc_info), 0, sizeof(tmp->proc_info));
    (void)strncpy_s(tmp->proc_info.name, sizeof(tmp->proc_info.name), name, strlen(name));
    tmp->next = proc_head;
    proc_head = tmp;
    return tmp;
}

static void del_list(void)
{
    proc_handler *tmp = proc_head;
    proc_handler *tmp2 = NULL;

    while (tmp != NULL) {
        tmp2 = tmp->next;
        free(tmp);
        tmp = tmp2;
    }
    proc_head = NULL;
}

static proc_handler *get_list_node(const char *name)
{
    proc_handler *tmp = proc_head;
    while (tmp != NULL) {
        if (strcmp(tmp->proc_info.name, name) == 0) {
            return tmp;
        }
        tmp = tmp->next;
    }
    return NULL;
}

static int del_list_node(const char *name)
{
    proc_handler *tmp = proc_head;
    proc_handler *pre = proc_head;
    while (tmp != NULL) {
        if (strcmp(tmp->proc_info.name, name) == 0) {
            if (tmp == pre) { // del head
                proc_head = tmp->next;
            } else {
                pre->next = tmp->next;
            }
            free(tmp);
            tmp = NULL;
            return OSAL_SUCCESS;
        }
        pre = tmp;
        tmp = tmp->next;
    }
    return OSAL_FAILURE;
}

osal_proc_entry *osal_create_proc_entry(const char *name, osal_proc_entry *parent)
{
    proc_handler *user_proc_info = NULL;
    td_proc_name proc_name;
    if (name == NULL) {
        osal_log("name is NULL\n");
        return NULL;
    }

    if (strncpy_s(proc_name.name, sizeof(proc_name.name), name, strnlen(name, MAX_PROC_NAME_LEN)) != EOK) {
        osal_log("strncpy_s failed!\n");
        return NULL;
    }

    user_proc_info = get_list_node(name);
    if (user_proc_info != NULL) {
        osal_log("name has created\n");
        return &(user_proc_info->proc_info);
    }
    user_proc_info = add_list(name);
    if (user_proc_info == NULL) {
        return NULL;
    }
    if (ioctl(g_proc_fd, USER_CREATE_PROC_ENTRY, &proc_name) != 0) {
        del_list_node(name);
        osal_printk("USER_CREATE_PROC_ENTRY ioctl failed\n");
        return NULL;
    }

    return &(user_proc_info->proc_info);
}

void osal_remove_proc_entry(const char *name, osal_proc_entry *parent)
{
    td_proc_name proc_name;
    if (name == NULL) {
        osal_log("proc name is NULL,can't remove\n");
        return;
    }

    if (strncpy_s(proc_name.name, sizeof(proc_name.name), name, strnlen(name, MAX_PROC_NAME_LEN)) != EOK) {
        osal_log("strncpy_s failed!\n");
        return;
    }

    if (ioctl(g_proc_fd, USER_REMOVE_PROC_ENTRY, &proc_name) != 0) {
        osal_log("USER_REMOVE_PROC_ENTRY ioctl failed\n");
        return;
    }

    if (del_list_node(name) != 0) {
        osal_log("remove proc %s entry failed\n", name);
        return;
    }
    return;
}

osal_proc_entry *osal_proc_mkdir(const char *name, osal_proc_entry *parent)
{
    osal_log("osal_proc_mkdir return NULL");
    return NULL;
}

void osal_seq_printf(void *seqfile, const char *fmt, ...)
{
    int len;
    va_list args;

    td_proc_show_buf *show_buf = NULL;
    if (seqfile == NULL) {
        osal_log("seqfile is NULL\n");
        return;
    }
    osal_proc_entry *entry = (osal_proc_entry *)seqfile;

    proc_handler *user_proc_info = get_list_node(entry->name);
    if (user_proc_info == NULL || fmt == NULL) {
        osal_log("user_proc_info or fmt is NULL\n");
        return;
    }
    show_buf = (td_proc_show_buf*)(uintptr_t)(user_proc_info->show_buf);

    if (show_buf == NULL) {
        osal_log("show_buf is NULL\n");
        return;
    }
    /* log buffer overflow */
    if (show_buf->offset >= show_buf->size) {
        osal_log("userproc buffer(size=%u) overflow\n", show_buf->size);
        return;
    }
    va_start(args, fmt);

    len = vsnprintf_s(show_buf->buf + show_buf->offset, show_buf->size - show_buf->offset,
                      show_buf->size - show_buf->offset - 1, fmt, args);

    va_end(args);
    if (len == -1) {
        osal_log("vsnprintf_s failed\n");
        return;
    }
    show_buf->offset += (unsigned int)len;
    return;
}

void osal_user_proc_exit(void)
{
    int ret = 0;
    del_list();
    g_proc_thread.thread_stop = TRUE;
    if (g_proc_fd < 0) {
        osal_log("g_proc_fd(%#x) error", g_proc_fd);
        return;
    }
    ioctl(g_proc_fd, USER_PROC_WAKE_GET_CMD, &ret);
    pthread_join(g_proc_thread.thread, NULL);
    if (g_proc_fd >= 0) {
        close(g_proc_fd);
        g_proc_fd = -1;
    }
    return;
}

static void osal_proc_read_write(proc_handler *user_proc_info, td_proc_para *user_info, int is_write)
{
    int ret;
    td_proc_show_buf *show_buf = (td_proc_show_buf*)malloc(sizeof(td_proc_show_buf));
    if (show_buf == NULL) {
        osal_log("show_buf malloc failed\n");
        return;
    }
    show_buf->buf = (char *)malloc(OT_PROC_BUF_SIZE);
    if (show_buf->buf == NULL) {
        osal_log("show_buf->buf malloc failed\n");
        goto free_show_buff;
    }
    memset_s(show_buf->buf, OT_PROC_BUF_SIZE, 0, OT_PROC_BUF_SIZE);
    show_buf->offset = 0;
    show_buf->size   = OT_PROC_BUF_SIZE;

    user_proc_info->show_buf = (unsigned long)((uintptr_t)show_buf);

    /* To transmit pri_data to user space */
    user_info->entry.private_data = user_proc_info->proc_info.private_data;
    user_info->entry.seqfile = (void *)&user_proc_info->proc_info;
    if (is_write == 0) {
        /* need wake read task even if read func is empty */
        if (user_proc_info->proc_info.read != TD_NULL) {
            user_proc_info->proc_info.read(&(user_info->entry));
        }
        ret = ioctl(g_proc_fd, USER_PROC_WAKE_READ_TASK, show_buf);
        if (ret != 0) {
            osal_log("proc print failed\n");
        }
    } else {
        /* need wake write task even if write func is empty */
        if (user_proc_info->proc_info.write != TD_NULL) {
            user_proc_info->proc_info.write(&(user_info->entry), user_info->write_buf.buf,
                (int)user_info->write_buf.count, &(user_info->write_buf.ppos));
        }
        ret = ioctl(g_proc_fd, USER_PROC_WAKE_WRITE_TASK, show_buf);
        if (ret != 0) {
            osal_log("proc write failed\n");
        }
    }
    if (show_buf != NULL) {
        if (show_buf->buf != NULL) {
            free(show_buf->buf);
            show_buf->buf = NULL;
        }
        user_proc_info->show_buf = 0;
        goto free_show_buff;
    }
    return;
free_show_buff:
    free(show_buf);
    show_buf = NULL;
}

static void *osal_proc_thread(void *arg)
{
    td_proc_para user_info;
    while (g_proc_thread.thread_stop == 0) {
        memset_s(user_info.cmd, sizeof(user_info.cmd), 0, sizeof(user_info.cmd));
        memset_s(user_info.entry.name, sizeof(user_info.entry.name), 0, sizeof(user_info.entry.name));
        int ret = ioctl(g_proc_fd, USER_PROC_GET_CMD, &user_info);
        if (ret != 0) {
            continue;
        }
        if (strlen(user_info.cmd) == 0 || strlen(user_info.entry.name) == 0) {
            osal_log("cmd or name length is 0,continue\n");
            continue;
        }

        proc_handler *user_proc_info = get_list_node(user_info.entry.name);
        if (user_proc_info == NULL) {
            osal_log("can't find entry of this name\n");
            continue;
        }
        int is_write = strncmp(OT_USER_PROC_READ_CMD, user_info.cmd, strlen(OT_USER_PROC_READ_CMD));
        osal_proc_read_write(user_proc_info, &user_info, is_write);
    }
    return NULL;
}

int osal_user_proc_init(void)
{
    int ret;
    if (g_proc_fd < 0) {
        g_proc_fd = open("/dev/"OT_PROC_DEVICE_NAME, O_RDWR);
    }
    if (g_proc_fd < 0) {
        osal_log("can not open /dev/%s, return %d\n", OT_PROC_DEVICE_NAME, g_proc_fd);
        return -1;
    }
    g_proc_thread.thread_stop = FALSE;

    ret = pthread_create(&g_proc_thread.thread, NULL, osal_proc_thread, NULL);
    if (ret != 0) {
        close(g_proc_fd);
        g_proc_fd = -1;
        osal_log("Create userproc thread err!\n");
        return -1;
    }

    return 0;
}
