/*
 * Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include "ot_proc.h"
#include "securec.h"
#include "osal_ioctl.h"

static osal_dev *g_proc_dev = TD_NULL;

typedef struct {
    osal_wait wq_for_read;
    osal_wait wq_for_write;
    osal_wait wq_for_cmd;
} proc_wait_queue;

typedef struct {
    td_s32 cond_for_read;
    td_s32 cond_for_write;
    td_s32 cond_for_cmd;
    td_s32 cond_for_exit;
} proc_wait_cond;

#define proc_err_trace(fmt, ...) \
    osal_printk("[ot_proc] [func]:%s [line]:%d [error]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

typedef struct entrylist {
    td_u32 private_data;
    td_char entry_name[MAX_PROC_NAME_LEN];
    struct entrylist *next;
} proc_entry_list;

typedef struct waitlist {
    td_u32 private_data;
    proc_wait_queue wq;
    proc_wait_cond cond;
    td_proc_para para;
    struct waitlist *next;
} proc_wait_list;

static proc_entry_list *g_proc_head = TD_NULL;
static proc_wait_list *g_wait_head = TD_NULL;

static osal_mutex g_proc_mutex = {
    .mutex = TD_NULL
};

static td_void proc_wq_deinit(proc_wait_list *proc_wait)
{
    proc_wait->cond.cond_for_read = 1;
    if (proc_wait->wq.wq_for_read.wait != TD_NULL) {
        osal_wait_wakeup_interruptible(&proc_wait->wq.wq_for_read);
        osal_wait_destroy(&proc_wait->wq.wq_for_read);
    }
    proc_wait->cond.cond_for_write = 1;
    if (proc_wait->wq.wq_for_write.wait != TD_NULL) {
        osal_wait_wakeup_interruptible(&proc_wait->wq.wq_for_write);
        osal_wait_destroy(&proc_wait->wq.wq_for_write);
    }
    proc_wait->cond.cond_for_cmd = 1;
    if (proc_wait->wq.wq_for_cmd.wait != TD_NULL) {
        osal_wait_wakeup_interruptible(&proc_wait->wq.wq_for_cmd);
        osal_wait_destroy(&proc_wait->wq.wq_for_cmd);
    }
}

static td_s32 proc_wq_init(proc_wait_list *proc_wait)
{
    if (osal_wait_init(&proc_wait->wq.wq_for_read) != 0) {
        goto fail;
    }
    if (osal_wait_init(&proc_wait->wq.wq_for_write) != 0) {
        goto fail;
    }
    if (osal_wait_init(&proc_wait->wq.wq_for_cmd) != 0) {
        goto fail;
    }
    proc_wait->cond.cond_for_read = 0;
    proc_wait->cond.cond_for_write = 0;
    proc_wait->cond.cond_for_cmd = 0;
    proc_wait->cond.cond_for_exit = 0;
    return TD_SUCCESS;
fail:
    proc_wq_deinit(proc_wait);
    return TD_FAILURE;
}

/* 每次open("/dev/ot_proc")创建一个wait节点，用户态根据创建的节点进行循环操作 */
static proc_wait_list *proc_add_wait_node(const td_u32 private_data)
{
    proc_wait_list *cur = TD_NULL;

    cur = (proc_wait_list *)osal_kmalloc(sizeof(proc_wait_list), OSAL_GFP_KERNEL);
    if (cur == TD_NULL) {
        return TD_NULL;
    }
    (td_void)memset_s(cur, sizeof(proc_wait_list), 0, sizeof(proc_wait_list));
    if (proc_wq_init(cur) != TD_SUCCESS) {
        osal_kfree(cur);
        return TD_NULL;
    }
    cur->private_data = private_data;
    cur->next = g_wait_head;
    g_wait_head = cur;
    return cur;
}

static td_void proc_del_wait_node(const td_u32 private_data)
{
    proc_wait_list *cur = g_wait_head;
    proc_wait_list *pre = TD_NULL;

    while (cur != TD_NULL) {
        if (cur->private_data == private_data) {
            if (pre == TD_NULL) {
                g_wait_head = cur->next;
            } else {
                pre->next = cur->next;
            }
            proc_wq_deinit(cur);
            osal_kfree(cur);
            return;
        }
        pre = cur;
        cur = cur->next;
    }
}

static proc_wait_list *proc_get_wait_node(const td_u32 private_data)
{
    proc_wait_list *cur = g_wait_head;
    while (cur != NULL) {
        if (cur->private_data == private_data) {
            return cur;
        }
        cur = cur->next;
    }
    return TD_NULL;
}

static void proc_del_all_wait_node(td_void)
{
    proc_wait_list *cur = g_wait_head;
    proc_wait_list *next = TD_NULL;

    while (cur != TD_NULL) {
        next = cur->next;
        proc_wq_deinit(cur);
        osal_kfree(cur);
        cur = next;
    }
    g_wait_head = TD_NULL;
}

static proc_entry_list *proc_add_entry_node(const td_char *name, const td_u32 private_data)
{
    proc_entry_list *cur = TD_NULL;

    cur = (proc_entry_list *)osal_kmalloc(sizeof(proc_entry_list), OSAL_GFP_KERNEL);
    if (cur == TD_NULL) {
        return TD_NULL;
    }
    (td_void)memset_s(cur->entry_name, sizeof(cur->entry_name), 0, sizeof(cur->entry_name));
    (td_void)memcpy_s(cur->entry_name, sizeof(cur->entry_name), name, strlen(name) + 1);
    cur->private_data = private_data;
    cur->next = g_proc_head;
    g_proc_head = cur;
    return cur;
}

static td_void proc_del_entry_node(const td_char *name)
{
    proc_entry_list *cur = g_proc_head;
    proc_entry_list *pre = TD_NULL;

    while (cur != TD_NULL) {
        if (osal_strcmp(cur->entry_name, name) == 0) {
            if (pre == TD_NULL) {
                g_proc_head = cur->next;
            } else {
                pre->next = cur->next;
            }
            osal_kfree(cur);
            return;
        }
        pre = cur;
        cur = cur->next;
    }
}

static td_void proc_del_entry_node_by_private_data(td_u32 private_data)
{
    proc_entry_list *cur = g_proc_head;
    proc_entry_list *pre = TD_NULL;
    proc_entry_list *next = TD_NULL;

    while (cur != TD_NULL) {
        next = cur->next;
        if (cur->private_data == private_data) {
            if (pre == TD_NULL) {
                g_proc_head = next;
            } else {
                pre->next = next;
            }
            osal_remove_proc_entry(cur->entry_name, TD_NULL);
            osal_kfree(cur);
            cur = next;
            continue;
        }
        pre = cur;
        cur = next;
    }
}

static proc_entry_list *proc_get_entry_node(const td_char *name)
{
    proc_entry_list *cur = g_proc_head;
    while (cur != NULL) {
        if (osal_strcmp(cur->entry_name, name) == 0) {
            return cur;
        }
        cur = cur->next;
    }
    return TD_NULL;
}

static void proc_del_all_entry_node(td_void)
{
    proc_entry_list *cur = g_proc_head;
    proc_entry_list *next = TD_NULL;

    while (cur != TD_NULL) {
        next = cur->next;
        osal_remove_proc_entry(cur->entry_name, TD_NULL);
        osal_kfree(cur);
        cur = next;
    }
    g_proc_head = TD_NULL;
}

static td_s32 proc_open(td_void *private_data)
{
    osal_mutex_lock(&g_proc_mutex);
    if (proc_add_wait_node((td_u32)(td_uintptr_t)private_data) == TD_NULL) {
        proc_err_trace("proc add wait node failed!\n");
        osal_mutex_unlock(&g_proc_mutex);
        return TD_FAILURE;
    }
    osal_mutex_unlock(&g_proc_mutex);
    return TD_SUCCESS;
}

static td_s32 proc_release(td_void *private_data)
{
    osal_mutex_lock(&g_proc_mutex);
    proc_del_entry_node_by_private_data((td_u32)(td_uintptr_t)private_data);
    proc_del_wait_node((td_u32)(td_uintptr_t)private_data);
    osal_mutex_unlock(&g_proc_mutex);
    return TD_SUCCESS;
}

static td_s32 proc_check_validate_name(td_char const *name)
{
    td_u32 index;

    for (index = 0; (index < MAX_PROC_NAME_LEN - 1) && (*(name + index) != '\0'); index++) {
        if ((*(name + index) >= 'a' && *(name + index) <= 'z') ||
            (*(name + index) >= '0' && *(name + index) <= '9') || // number 0~9
            *(name + index) == '_') {
            continue;
        } else {
            return TD_FAILURE;
        }
    }
    return TD_SUCCESS;
}

static td_s32 proc_cond_call_back(const td_void *param)
{
    td_s32 cond = *(td_s32 *)param;
    return cond;
}

static int proc_read(osal_proc_entry *entry)
{
    proc_entry_list *proc_entry = TD_NULL;
    proc_wait_list *proc_wait = TD_NULL;

    osal_mutex_lock(&g_proc_mutex);

    proc_entry = (proc_entry_list *)entry->private_data;
    if (proc_entry == TD_NULL) {
        osal_mutex_unlock(&g_proc_mutex);
        proc_err_trace("proc entry is not create\n");
        return TD_FAILURE;
    }
    proc_wait = proc_get_wait_node(proc_entry->private_data);
    if (proc_wait == TD_NULL) {
        osal_mutex_unlock(&g_proc_mutex);
        proc_err_trace("proc wait is NULL\n");
        return TD_FAILURE;
    }

    /* only these two parameters are used */
    (td_void)memcpy_s(&proc_wait->para.entry.name, sizeof(proc_wait->para.entry.name), proc_entry->entry_name,
        sizeof(proc_wait->para.entry.name));
    (td_void)memcpy_s(&proc_wait->para.cmd, sizeof(proc_wait->para.cmd),
        OT_USER_PROC_READ_CMD, strlen(OT_USER_PROC_READ_CMD) + 1);

    entry->private_data = (td_void *)proc_entry;  /* deliver proc_entry */

    proc_wait->cond.cond_for_cmd = 1;
    /* 唤醒用户态指定命令操作 */
    osal_wait_wakeup_interruptible(&proc_wait->wq.wq_for_cmd);
    /* 等待用户态read操作完成 */
    osal_wait_interruptible(&proc_wait->wq.wq_for_read, proc_cond_call_back, &proc_wait->cond.cond_for_read);
    proc_wait->cond.cond_for_read = 0;
    if (proc_wait->para.entry.read != TD_NULL) {
        if (entry->seqfile != TD_NULL) {
            osal_seq_printf(entry->seqfile, "%s", (char *)proc_wait->para.entry.read);
        }
        osal_vfree(proc_wait->para.entry.read);
        proc_wait->para.entry.read = TD_NULL;
    }
    (td_void)memset_s(&proc_wait->para.entry, sizeof(osal_proc_entry), 0, sizeof(osal_proc_entry));
    (td_void)memset_s(&proc_wait->para.cmd, sizeof(proc_wait->para.cmd), 0, sizeof(proc_wait->para.cmd));
    osal_mutex_unlock(&g_proc_mutex);
    return TD_SUCCESS;
}

static int proc_write(osal_proc_entry *entry, const char *buf, int count, long long *ppos)
{
    proc_entry_list *proc_entry = TD_NULL;
    proc_wait_list *proc_wait = TD_NULL;

    osal_mutex_lock(&g_proc_mutex);
    proc_entry = (proc_entry_list *)entry->private_data;
    if (proc_entry == TD_NULL) {
        osal_mutex_unlock(&g_proc_mutex);
        proc_err_trace("proc entry is not create\n");
        return TD_FAILURE;
    }

    proc_wait = proc_get_wait_node(proc_entry->private_data);
    if (proc_wait == TD_NULL) {
        osal_mutex_unlock(&g_proc_mutex);
        proc_err_trace("proc wait is NULL\n");
        return TD_FAILURE;
    }

    (td_void)memcpy_s(&proc_wait->para.cmd, sizeof(proc_wait->para.cmd),
        OT_USER_PROC_WRITE_CMD, strlen(OT_USER_PROC_WRITE_CMD) + 1);
    (td_void)memcpy_s(&proc_wait->para.entry, sizeof(osal_proc_entry), entry, sizeof(osal_proc_entry));
    osal_copy_from_user(proc_wait->para.write_buf.buf, buf, sizeof(proc_wait->para.write_buf.buf));
    proc_wait->para.write_buf.ppos = *ppos;
    proc_wait->para.write_buf.count = count;

    proc_wait->cond.cond_for_cmd = 1;
    /* 唤醒用户态指定命令操作 */
    osal_wait_wakeup_interruptible(&proc_wait->wq.wq_for_cmd);
    /* 等待用户态write操作完成 */
    osal_wait_interruptible(&proc_wait->wq.wq_for_write, proc_cond_call_back, &proc_wait->cond.cond_for_write);
    proc_wait->cond.cond_for_write = 0;

    (td_void)memset_s(&proc_wait->para.entry, sizeof(osal_proc_entry), 0, sizeof(osal_proc_entry));
    (td_void)memset_s(&proc_wait->para.cmd, sizeof(proc_wait->para.cmd), 0, sizeof(proc_wait->para.cmd));
    (td_void)memset_s(proc_wait->para.write_buf.buf, sizeof(proc_wait->para.write_buf.buf),
        0, sizeof(proc_wait->para.write_buf.buf));
    proc_wait->para.write_buf.ppos = 0;
    proc_wait->para.write_buf.count = 0;
    osal_mutex_unlock(&g_proc_mutex);
    return count;
}

static td_s32 proc_user_create_entry(td_proc_name *proc_name, td_u32 private_data)
{
    osal_proc_entry *entry_info = TD_NULL;
    proc_entry_list *proc_entry = TD_NULL;

    osal_mutex_lock(&g_proc_mutex);
    proc_name->name[sizeof(proc_name->name) - 1] = '\0';
    if (proc_check_validate_name(proc_name->name) != TD_SUCCESS) {
        osal_mutex_unlock(&g_proc_mutex);
        proc_err_trace("invalied name:%s.\n", proc_name->name);
        return TD_FAILURE;
    }

    if (proc_get_entry_node(proc_name->name) != TD_NULL) {
        osal_mutex_unlock(&g_proc_mutex);
        proc_err_trace("proc entry:%s already exist.\n", proc_name->name);
        return TD_FAILURE;
    }

    entry_info = osal_create_proc_entry(proc_name->name, TD_NULL);
    if (entry_info == TD_NULL) {
        osal_mutex_unlock(&g_proc_mutex);
        proc_err_trace("can't create proc entry\n");
        return TD_FAILURE;
    }

    proc_entry = proc_add_entry_node(entry_info->name, (td_u32)(td_uintptr_t)private_data);
    if (proc_entry == TD_NULL) {
        osal_mutex_unlock(&g_proc_mutex);
        osal_remove_proc_entry(proc_name->name, TD_NULL);
        proc_err_trace("proc add entry failed!\n");
        return TD_FAILURE;
    }
    entry_info->read = proc_read;
    entry_info->write = proc_write;
    entry_info->private_data = (void *)proc_entry; /* 用于read/write函数获取节点信息，osal当前无法直接获取节点名称 */
    osal_mutex_unlock(&g_proc_mutex);
    return TD_SUCCESS;
}

static td_s32 proc_user_remove_entry(td_proc_name *proc_name, td_u32 private_data)
{
    proc_entry_list *proc_entry = TD_NULL;

    osal_mutex_lock(&g_proc_mutex);
    proc_entry = proc_get_entry_node(proc_name->name);
    if (proc_entry == TD_NULL) {
        osal_mutex_unlock(&g_proc_mutex);
        return TD_SUCCESS;
    }
    proc_del_entry_node(proc_name->name);
    osal_remove_proc_entry(proc_name->name, TD_NULL);
    osal_mutex_unlock(&g_proc_mutex);
    return TD_SUCCESS;
}

static td_s32 proc_user_get_cmd(td_proc_para *user_proc_info, td_u32 private_data)
{
    proc_wait_list *proc_wait = TD_NULL;

    proc_wait = proc_get_wait_node(private_data);
    if (proc_wait == TD_NULL) {
        return TD_FAILURE;
    }

    /* 等待/proc/umap/xxx节点的读或写操作 */
    osal_wait_interruptible(&proc_wait->wq.wq_for_cmd, proc_cond_call_back, &proc_wait->cond.cond_for_cmd);
    if (proc_wait->cond.cond_for_exit == 1) {
        proc_wait->cond.cond_for_cmd = 0;
        proc_wait->cond.cond_for_exit = 0;
        return TD_FAILURE;
    }
    proc_wait->cond.cond_for_cmd = 0;
    if (((strlen(proc_wait->para.cmd) > 0) && (strlen(proc_wait->para.entry.name) > 0))) {
        (td_void)memcpy_s(&user_proc_info->cmd, sizeof(user_proc_info->cmd),
            proc_wait->para.cmd, sizeof(proc_wait->para.cmd));
        (td_void)memcpy_s(&user_proc_info->entry, sizeof(osal_proc_entry),
            &proc_wait->para.entry, sizeof(osal_proc_entry));
        (td_void)memcpy_s(&user_proc_info->write_buf.buf, sizeof(user_proc_info->write_buf.buf),
            proc_wait->para.write_buf.buf, sizeof(user_proc_info->write_buf.buf));
        user_proc_info->write_buf.ppos = proc_wait->para.write_buf.ppos;
        user_proc_info->write_buf.count = proc_wait->para.write_buf.count;
    } else {
        return TD_FAILURE;
    }
    return TD_SUCCESS;
}

static td_s32 proc_user_wake_read_task(td_proc_show_buf *show_buf, td_u32 private_data)
{
    proc_wait_list *proc_wait = TD_NULL;

    proc_wait = proc_get_wait_node(private_data);
    if (proc_wait == TD_NULL) {
        return TD_FAILURE;
    }

    if (strlen(proc_wait->para.entry.name) <= 0) {
        proc_err_trace("entry info is NULL\n");
        return TD_FAILURE;
    }
    if (proc_wait->para.entry.read != TD_NULL) {
        proc_err_trace("entry read is not NULL\n");
        return TD_FAILURE;
    }
    if (show_buf == TD_NULL) {
        proc_err_trace("show_buf is NULL\n");
        return TD_FAILURE;
    }
    if (show_buf->size > OT_PROC_BUF_SIZE || show_buf->size == 0) {
        proc_err_trace("show_buf (size = %u) is overflow or zero\n", show_buf->size);
        return TD_FAILURE;
    }
    if (show_buf->buf == TD_NULL) {
        proc_err_trace("show_buf is NULL\n");
        return TD_FAILURE;
    }

    proc_wait->para.entry.read = osal_vmalloc(show_buf->size);
    /* 显示proc信息 */
    if (proc_wait->para.entry.read) {
        if (osal_copy_from_user(proc_wait->para.entry.read, (void __user *)show_buf->buf, show_buf->size)) {
            osal_vfree(proc_wait->para.entry.read);
            proc_wait->para.entry.read = TD_NULL;
        }
    }
    proc_wait->cond.cond_for_read = 1;
    /* 唤醒节点的read流程 */
    osal_wait_wakeup_interruptible(&proc_wait->wq.wq_for_read);
    return TD_SUCCESS;
}

static td_void proc_user_wake_write_task(td_u32 private_data)
{
    proc_wait_list *proc_wait = TD_NULL;

    proc_wait = proc_get_wait_node(private_data);
    if (proc_wait == TD_NULL) {
        return;
    }
    proc_wait->cond.cond_for_write = 1;
     /* 唤醒节点的write流程 */
    osal_wait_wakeup_interruptible(&proc_wait->wq.wq_for_write);
}

static td_void proc_user_wake_cmd_get_cmd(td_u32 private_data)
{
    proc_wait_list *proc_wait = TD_NULL;

    proc_wait = proc_get_wait_node(private_data);
    if (proc_wait == TD_NULL) {
        return;
    }

    proc_wait->cond.cond_for_cmd = 1;
    proc_wait->cond.cond_for_exit = 1;
    /* 唤醒命令等待并结束进程 */
    osal_wait_wakeup_interruptible(&proc_wait->wq.wq_for_cmd);
}

static td_s32 proc_ioctl(td_u32 cmd, td_void *para, td_void *private_data)
{
    td_s32 ret = 0;

    switch (cmd) {
        case USER_CREATE_PROC_ENTRY:
            ret = proc_user_create_entry((td_proc_name *)(td_uintptr_t)para, (td_u32)(td_uintptr_t)private_data);
            break;
        case USER_REMOVE_PROC_ENTRY:
            ret = proc_user_remove_entry((td_proc_name *)(td_uintptr_t)para, (td_u32)(td_uintptr_t)private_data);
            break;
        case USER_PROC_GET_CMD:
            ret = proc_user_get_cmd((td_proc_para *)(td_uintptr_t)para, (td_u32)(td_uintptr_t)private_data);
            break;
        case USER_PROC_WAKE_READ_TASK:
            ret = proc_user_wake_read_task((td_proc_show_buf *)(td_uintptr_t)para, (td_u32)(td_uintptr_t)private_data);
            break;
        case USER_PROC_WAKE_WRITE_TASK:
            proc_user_wake_write_task((td_u32)(td_uintptr_t)private_data);
            break;
        case USER_PROC_WAKE_GET_CMD:
            proc_user_wake_cmd_get_cmd((td_u32)(td_uintptr_t)private_data);
            break;
        default:
            proc_err_trace("Inappropriate ioctl for device. cmd=%u\n", cmd);
            ret = TD_FAILURE;
            break;
    }
    return ret;
}

static osal_ioctl_cmd g_ioctl_cmd[8] = {
    {
        .handler = proc_ioctl,
        .cmd = USER_CREATE_PROC_ENTRY
    },
    {
        .handler = proc_ioctl,
        .cmd = USER_REMOVE_PROC_ENTRY
    },
    {
        .handler = proc_ioctl,
        .cmd = USER_PROC_GET_CMD
    },
    {
        .handler = proc_ioctl,
        .cmd = USER_PROC_WAKE_GET_CMD
    },
    {
        .handler = proc_ioctl,
        .cmd = USER_PROC_WAKE_READ_TASK
    },
    {
        .handler = proc_ioctl,
        .cmd = USER_PROC_WAKE_WRITE_TASK
    },
};

static osal_fileops g_proc_fops = {
    open : proc_open,
    release : proc_release,
    cmd_list : g_ioctl_cmd,
    cmd_cnt : 8,
};

static int proc_init(td_void)
{
    g_proc_dev = osal_dev_create(OT_PROC_DEVICE_NAME);
    if (g_proc_dev == TD_NULL) {
        proc_err_trace("Can't create dev\n");
        return TD_FAILURE;
    }

    g_proc_dev->minor = 0xFF;
    g_proc_dev->fops = &g_proc_fops;
    if (osal_dev_register(g_proc_dev) != 0) {
        proc_err_trace("Can't register\n");
        osal_dev_destroy(g_proc_dev);
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

int user_proc_init(td_void)
{
    int ret;

    if (osal_mutex_init(&g_proc_mutex) != 0) {
        osal_printk("load user_proc.ko ....fail!\n");
        return TD_FAILURE;
    }
    ret = proc_init();
    if (ret != 0) {
        osal_mutex_destroy(&g_proc_mutex);
        osal_printk("load user_proc.ko ....fail!\n");
        return ret;
    }
    osal_printk("load user_proc.ko ....OK!\n");
    return ret;
}

void user_proc_exit(td_void)
{
    proc_del_all_entry_node();
    proc_del_all_wait_node();
    osal_dev_unregister(g_proc_dev);
    osal_dev_destroy(g_proc_dev);
    osal_mutex_destroy(&g_proc_mutex);
    osal_printk("unload user_proc.ko ....OK!\n");
    return;
}
