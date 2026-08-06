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

#ifndef __LITEOS__
#include "sample_ist.h"
#ifdef __KERNEL__
#include <linux/miscdevice.h>
#include <linux/proc_fs.h>
#endif
#include "ot_debug.h"
#include "ot_common.h"
#include "isp_ext.h"
#include "securec.h"
#include "mm_ext.h"
#include "ot_osal.h"
#include "osal_ioctl.h"

#define MAX_TEST_NODES 4
#define MAX_DATA_STR_LEN 256
#define ENOIOCTLCMD 515
#define sync_task_info_trace(fmt, ...) \
    OT_INFO_TRACE(OT_ID_ISP, fmt, ##__VA_ARGS__)

td_s32 sync_callback(td_u64 data);
td_s32 sync_af_calc(td_u64 data);
td_s32 sync_ae_calc(td_u64 data);

ot_vi_pipe g_vi_pipe = 0;
ot_isp_drv_af_statistics g_focus_stat;
ot_isp_ae_stats g_ae_stats;
#ifdef CONFIG_USER_SPACE
static osal_dev *g_sample_ist_device = TD_NULL;
#endif
ot_isp_sync_task_node g_sync_node[MAX_TEST_NODES] = {
    {
        .method = ISP_SYNC_TSK_METHOD_HW_IRQ,
        .isp_sync_tsk_callback = sync_af_calc,
        .data = 0,
        .focus_stat = &g_focus_stat, /* if don't need af stats, can delete this task or */
                                     /* set focus_stat = TD_NULL and let isp_sync_tsk_callback do nothing */
        .ae_stat = TD_NULL,
        .sz_id = "hw_0"
    },
    {
        .method = ISP_SYNC_TSK_METHOD_HW_IRQ,
        .isp_sync_tsk_callback = sync_ae_calc,
        .data = 1,
        .focus_stat = TD_NULL,
        .ae_stat = &g_ae_stats, /* if don't need ae stats, can delete this task or */
                                /* set ae_stat = TD_NULL and let isp_sync_tsk_callback do nothing */
        .sz_id = "hw_1"
    },
    {
        .method = ISP_SYNC_TSK_METHOD_WORKQUE,
        .isp_sync_tsk_callback = sync_callback,
        .data = 3, /* 3 */
        .focus_stat = TD_NULL,
        .ae_stat = TD_NULL,
        .sz_id = "wq_0"
    },
    {
        .method = ISP_SYNC_TSK_METHOD_WORKQUE,
        .isp_sync_tsk_callback = sync_callback,
        .data = 4, /* 4 */
        .focus_stat = TD_NULL,
        .ae_stat = TD_NULL,
        .sz_id = "wq_1"
    }
};

td_s32 sync_af_calc(td_u64 data)
{
    td_s32 i, j;
    static td_s32 cnt = 0;
    td_u16 stat_data;
    td_char stat_data_str[MAX_DATA_STR_LEN] = {0};
    td_char *temp_str_ptr = TD_NULL;

    ot_isp_drv_be_focus_statistics *isp_focus_st = TD_NULL;
    isp_focus_st = &g_focus_stat.be_af_stat;

    ot_unused(data);

    /* get af statistics */
    if (cnt++ % 30 == 0) { /* calculate every 30 frames */
        sync_task_info_trace("h1:\n");
        for (i = 0; i < 15; i++) { /* this is a 15 * 17 matrix */
            memset_s(stat_data_str, sizeof(td_char) * MAX_DATA_STR_LEN, 0, sizeof(td_char) * MAX_DATA_STR_LEN);
            temp_str_ptr = stat_data_str;
            for (j = 0; j < 17; j++) { /* this is a 15 * 17 matrix */
                stat_data = isp_focus_st->zone_metrics[i][j].h1;
                sprintf_s(temp_str_ptr, sizeof(td_char) * 8, "%6hu ", stat_data); /* sizeof "%6d " is 8 */
                temp_str_ptr += 7; /* length of "%6d " is 7 */
            }
            sync_task_info_trace("%s\n", stat_data_str);
        }
    }

    /* af algorithm */
    return 0;
}

td_s32 sync_ae_calc(td_u64 data)
{
    td_s32 i, j;
    static td_s32 cnt = 0;
    td_u16 stat_data;
    td_char stat_data_str[MAX_DATA_STR_LEN] = {0};
    td_char *temp_str_ptr = TD_NULL;

    ot_isp_ae_stats *isp_ae_stat = TD_NULL;
    isp_ae_stat = &g_ae_stats;

    ot_unused(data);
    /* for example, print be_zone_avg[i][j][0] stats. if need, can print all ot_isp_ae_stats */
    /* get af statistics */
    if (cnt++ % 30 == 0) { /* calculate every 30 frames */
        sync_task_info_trace("be_ae_zone_stats:\n");
        for (i = 0; i < OT_ISP_BE_AE_ZONE_ROW; i++) { /* this is a matrix */
            memset_s(stat_data_str, sizeof(td_char) * MAX_DATA_STR_LEN, 0, sizeof(td_char) * MAX_DATA_STR_LEN);
            temp_str_ptr = stat_data_str;
            for (j = 0; j < OT_ISP_BE_AE_ZONE_COLUMN; j++) { /* this is a matrix */
                stat_data = isp_ae_stat->be_zone_avg[i][j][0];
                sprintf_s(temp_str_ptr, sizeof(td_char) * 8, "%6hu ", stat_data); /* sizeof "%6d "=8, max=65535(%6d) */
                temp_str_ptr += 7; /* length of "%6d " is 7 */
            }
            sync_task_info_trace("%s\n", stat_data_str);
        }
    }

    /* af algorithm */
    return 0;
}

td_s32 sync_callback(td_u64 data)
{
    sync_task_info_trace("%d\n", (td_s32)data);
    return 0;
}

#ifdef __KERNEL__
/* file operation */
td_s32 sample_ist_open(struct inode *inode, struct file *file)
{
    ot_unused(inode);
    ot_unused(file);

    return 0;
}

td_s32 sample_ist_close(struct inode *inode, struct file *file)
{
    ot_unused(inode);
    ot_unused(file);

    return 0;
}
#endif

#ifdef CONFIG_USER_SPACE
static td_s32 sample_ist_open(td_void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static td_s32 sample_ist_close(td_void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}
#endif

static td_s32 sample_ist_add_node(td_s32 node_index)
{
    if (ckfn_isp_register_sync_task()) {
        if (call_isp_register_sync_task(g_vi_pipe, &g_sync_node[node_index]) != TD_SUCCESS) {
            sync_task_info_trace("register sync task failed!\n");
            return -1;
        }
    } else {
        sync_task_info_trace("register sample_ist failed!\n");
        return -1;
    }
    return 0;
}

#ifdef __KERNEL__
static td_slong sample_ist_ioctl(struct file *file, td_u32 cmd, td_ulong arg)
#endif
#ifdef CONFIG_USER_SPACE
static long sample_ist_ioctl(td_u32 cmd, td_ulong arg, td_void *private_data)
#endif
{
    td_u32 node_index;
#ifdef __KERNEL__
    ot_unused(file);
#endif

    if (arg == TD_NULL) {
        return -1;
    }

    if (read_user_linear_space_valid((td_u8 *)(td_uintptr_t)arg, sizeof(node_index)) == 0) {
        sync_task_info_trace("address is invalid!\n");
        return -EFAULT;
    }
#ifdef __KERNEL__
    if (osal_copy_from_user(&node_index, (td_u32 __user *)(td_uintptr_t)arg, sizeof(node_index))) {
        return -1;
    }
#endif
#ifdef CONFIG_USER_SPACE
    if (memcpy_s(&node_index, sizeof(node_index), (td_u32 *)(td_uintptr_t)arg, sizeof(node_index)) != EOK) {
        return -1;
    }
#endif

    if (node_index >= MAX_TEST_NODES) {
        return -1;
    }

    switch (cmd) {
        case SAMPLE_IST_ADD_NODE:
            if (sample_ist_add_node(node_index)) {
                return -1;
            }
            break;

        case SAMPLE_IST_DEL_NODE:
            if (ckfn_isp_unregister_sync_task()) {
                if (call_isp_unregister_sync_task(g_vi_pipe, &g_sync_node[node_index]) == TD_FAILURE) {
                    sync_task_info_trace("del node err %d\n", node_index);
                }
            } else {
                sync_task_info_trace("unregister sample_ist failed!\n");
                return -1;
            }
            break;

        default: {
            sync_task_info_trace("invalid ioctl command!\n");
            return -ENOIOCTLCMD;
        }
    }

    return 0;
}

#ifdef __KERNEL__
static struct file_operations g_sample_ist_fops = {
    .owner      = THIS_MODULE,
    .unlocked_ioctl = sample_ist_ioctl,
    .open       = sample_ist_open,
    .release    = sample_ist_close,
};

static struct miscdevice g_sample_ist_dev = {
    .minor   = MISC_DYNAMIC_MINOR,
    .name    = "sample_ist",
    .fops    = &g_sample_ist_fops,
};
#endif

#ifdef CONFIG_USER_SPACE
static td_s32 sample_ist_adpt_ioctl(unsigned int cmd, void *arg, void *private_data)
{
    return sample_ist_ioctl(cmd, (unsigned long)(td_uintptr_t)arg, private_data);
}

static osal_ioctl_cmd g_sample_ist_ioctl_cmd_list[] = {
    {SAMPLE_IST_ADD_NODE, sample_ist_adpt_ioctl},
    {SAMPLE_IST_DEL_NODE, sample_ist_adpt_ioctl}
};

static osal_fileops g_sample_ist_fops = {
    .open           = sample_ist_open,
    .release        = sample_ist_close,
    .cmd_list = g_sample_ist_ioctl_cmd_list,
    .cmd_cnt = sizeof(g_sample_ist_ioctl_cmd_list)/sizeof(g_sample_ist_ioctl_cmd_list[0]),
};
#endif

/* module init and exit */
#ifdef __KERNEL__
td_s32 sample_ist_mod_init(td_void)
{
    td_s32  i, j, ret;

    ret = misc_register(&g_sample_ist_dev);
    if (ret != 0) {
        osal_printk("register sample_ist device failed with %#x!\n", ret);
        return -1;
    }

    j = 0;
    for (i = 0; i < MAX_TEST_NODES; i++) {
        if (ckfn_isp_register_sync_task()) {
            ret = call_isp_register_sync_task(g_vi_pipe, &g_sync_node[i]);
            if (ret != TD_SUCCESS) {
                osal_printk("register sync_task to isp[%d] failed!\n", i);
                j++;
            }
        } else {
            goto OUT1;
        }
    }

    if (j == MAX_TEST_NODES) {
        goto OUT1;
    }
    osal_printk("load sample_ist.ko ....OK!\n");

    return 0;

OUT1:
    misc_deregister(&g_sample_ist_dev);

    return -1;
}

td_void sample_ist_mod_exit(td_void)
{
    td_s32 i;

    misc_deregister(&g_sample_ist_dev);

    for (i = 0; i < MAX_TEST_NODES; i++) {
        if (ckfn_isp_unregister_sync_task()) {
            call_isp_unregister_sync_task(g_vi_pipe, &g_sync_node[i]);
        }
    }
    osal_printk("unload sample_ist.ko ....OK!\n");
}
#endif

#ifdef CONFIG_USER_SPACE
static td_void ot_sample_ist_unregister(td_s32 dev)
{
    int i;
    for (i = 0; i < dev; i++) {
        if (ckfn_isp_unregister_sync_task()) {
            call_isp_unregister_sync_task(g_vi_pipe, &g_sync_node[i]);
        }
    }
}

td_s32 sample_ist_mod_init(td_void)
{
    td_s32  i, ret;

    g_sample_ist_device = osal_dev_create("sample_ist");
    if (g_sample_ist_device == TD_NULL) {
        osal_printk("sample_ist createdev failed!\n");
        return -1;
    }
    g_sample_ist_device->fops = &g_sample_ist_fops;
    g_sample_ist_device->minor = 0; // user mode will be allocated by default
    if (osal_dev_register(g_sample_ist_device)) {
        osal_printk("register sample_ist device failed!\n");
        osal_dev_destroy(g_sample_ist_device);
        g_sample_ist_device = TD_NULL;
        return -1;
    }

    for (i = 0; i < MAX_TEST_NODES; i++) {
        if (ckfn_isp_register_sync_task()) {
            ret = call_isp_register_sync_task(g_vi_pipe, &g_sync_node[i]);
            if (ret != TD_SUCCESS) {
                osal_printk("register sync_task to isp[%d] failed!\n", i);
                ot_sample_ist_unregister(i);
                goto OUT1;
            }
        } else {
            goto OUT1;
        }
    }

    osal_printk("load sample_ist.ko ....OK!\n");

    return 0;

OUT1:
    osal_dev_unregister(g_sample_ist_device);
    osal_dev_destroy(g_sample_ist_device);
    g_sample_ist_device = TD_NULL;
    return -1;
}

td_void sample_ist_mod_exit(td_void)
{
    td_s32 i;

    osal_dev_unregister(g_sample_ist_device);
    osal_dev_destroy(g_sample_ist_device);
    g_sample_ist_device = TD_NULL;

    for (i = 0; i < MAX_TEST_NODES; i++) {
        if (ckfn_isp_unregister_sync_task()) {
            call_isp_unregister_sync_task(g_vi_pipe, &g_sync_node[i]);
        }
    }
    osal_printk("unload sample_ist.ko ....OK!\n");
}
#endif
#endif
