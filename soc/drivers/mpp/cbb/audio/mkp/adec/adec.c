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

#include "adec.h"

#include "ot_osal.h"

#include "dev_ext.h"
#include "mod_ext.h"
#include "sys_ext.h"
#include "proc_ext.h"
#include "ot_math.h"
#include "valg_plat.h"
#include "valg_ext.h"
#include "ot_common.h"
#include "ot_common_adec.h"
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
#include "adec_proc.h"
#endif

#define ADEC_STATE_STARTED  0
#define ADEC_STATE_STOPPING 1
#define ADEC_STATE_STOPPED  2

#ifdef CONFIG_OT_AUDIO_ONLY_DRIVER_SUPPORT
/* 只支持驱动的情况下无须开放ioctl，直接返回 */
#define adec_check_ioctl_return() \
    do { \
        return OT_ERR_ADEC_NOT_PERM; \
    } while (0)
#else
#define adec_check_ioctl_return()
#endif

static osal_atomic g_adec_user_ref = { 0 };
static td_u32 g_adec_state = ADEC_STATE_STOPPED;

static osal_dev *g_adec_umap_dev = TD_NULL;

static adec_chn_ctx g_adec_chn[OT_ADEC_MAX_CHN_NUM];

adec_chn_ctx *adec_get_chn_ctx(td_s32 chn_id)
{
    return &g_adec_chn[chn_id];
}

static td_s32 adec_create_chn(ot_adec_chn ad_chn, const ot_adec_chn_attr *chn_attr)
{
    adec_chn_ctx *adec_chn = TD_NULL;
    td_s32 ret;

    adec_check_chn_return(ad_chn);
    adec_check_null_ptr_return(chn_attr);

    adec_chn = &g_adec_chn[ad_chn];

    ret = memcpy_s(&adec_chn->chn_attr, sizeof(adec_chn->chn_attr), chn_attr, sizeof(*chn_attr));
    if (ret != EOK) {
        adec_err_trace("ad_chn(%d) chn_attr memcpy_s fail with 0x%x.\n", ad_chn, ret);
        return OT_ERR_ADEC_ILLEGAL_PARAM;
    }

    adec_chn->created = TD_TRUE;
    return TD_SUCCESS;
}

static td_s32 adec_destroy_chn(ot_adec_chn ad_chn)
{
    adec_chn_ctx *adec_chn = TD_NULL;

    adec_check_chn_return(ad_chn);

    adec_chn = &g_adec_chn[ad_chn];

    adec_chn->created = TD_FALSE;
    return TD_SUCCESS;
}

static td_s32 adec_set_dbg_info(ot_adec_chn ad_chn, const adec_dbg_info *dbg_info)
{
    adec_chn_ctx *adec_chn = TD_NULL;

    adec_check_chn_return(ad_chn);
    adec_check_null_ptr_return(dbg_info);

    adec_chn = &g_adec_chn[ad_chn];

    adec_chn->dbg_info.get_cnt = dbg_info->get_cnt;
    adec_chn->dbg_info.put_cnt = dbg_info->put_cnt;
    adec_chn->dbg_info.send_cnt = dbg_info->send_cnt;
    adec_chn->dbg_info.ori_send_cnt = dbg_info->ori_send_cnt;
    adec_chn->dbg_info.g726_rate = dbg_info->g726_rate;
    adec_chn->dbg_info.adpcm_type = dbg_info->adpcm_type;
    adec_chn->dbg_info.stream = dbg_info->stream;

    return TD_SUCCESS;
}

static unsigned int adec_poll(osal_poll *poll, void *data)
{
    ot_unused(poll);
    ot_unused(data);
    return TD_SUCCESS;
}

static int adec_ioctl_bind_channel_to_fd(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    adec_check_null_ptr_return(arg);

    adec_check_ioctl_return();

    osal_atomic_inc_return(&g_adec_user_ref);
    umap_set_chn(private_data, *((td_u32 *)arg));
    osal_atomic_dec_return(&g_adec_user_ref);

    return TD_SUCCESS;
}

static int adec_ioctl_create_chn(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_adec_chn adec_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    adec_check_null_ptr_return(arg);

    adec_check_ioctl_return();

    osal_atomic_inc_return(&g_adec_user_ref);
    ret = adec_create_chn(adec_chn, (ot_adec_chn_attr *)arg);
    osal_atomic_dec_return(&g_adec_user_ref);

    return ret;
}

static int adec_ioctl_destroy_chn(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_adec_chn adec_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    ot_unused(arg);

    adec_check_ioctl_return();

    osal_atomic_inc_return(&g_adec_user_ref);
    ret = adec_destroy_chn(adec_chn);
    osal_atomic_dec_return(&g_adec_user_ref);

    return ret;
}

static int adec_ioctl_set_debug_info(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_adec_chn adec_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    adec_check_null_ptr_return(arg);

    adec_check_ioctl_return();

    osal_atomic_inc_return(&g_adec_user_ref);
    ret = adec_set_dbg_info(adec_chn, (adec_dbg_info *)arg);
    osal_atomic_dec_return(&g_adec_user_ref);

    return ret;
}

static osal_ioctl_cmd g_adec_ioctl_cmd_list[] = {
    { ADEC_BINDCHN2FD_CTRL, adec_ioctl_bind_channel_to_fd },
    { ADEC_CREATE_CHN_CTRL, adec_ioctl_create_chn },
    { ADEC_DESTROY_CHN_CTRL, adec_ioctl_destroy_chn },
    { ADEC_SET_DBGINFO_CTRL, adec_ioctl_set_debug_info },
};

static int adec_open(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static int adec_close(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static osal_fileops g_adec_fops = {
    .open = adec_open,
    .release = adec_close,
    .poll = adec_poll,
    .cmd_list = g_adec_ioctl_cmd_list,
    .cmd_cnt = sizeof(g_adec_ioctl_cmd_list) / sizeof(g_adec_ioctl_cmd_list[0]),
};

/* ADEC 的MPP业务初始化函数 */
static td_s32 adec_init(void *p)
{
    td_s32 i, ret;
    bind_sender_info sender_info = { 0 };
    ot_unused(p);

    if (g_adec_state == ADEC_STATE_STARTED) {
        adec_warn_trace("adec mod init again.\n");
        return TD_SUCCESS;
    }

    for (i = 0; i < OT_ADEC_MAX_CHN_NUM; i++) {
        (td_void)memset_s(&g_adec_chn[i], sizeof(adec_chn_ctx), 0, sizeof(adec_chn_ctx));
        g_adec_chn[i].dbg_info.g726_rate = OT_G726_BUTT;
        g_adec_chn[i].dbg_info.adpcm_type = OT_ADPCM_TYPE_BUTT;
    }

    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_register_sender() == TD_FALSE)) {
        adec_err_trace("sys module may not be loaded.\n");
        return OT_ERR_ADEC_NOT_READY;
    }

    /* 向SYS模块注册接收端口 */
    sender_info.mod_id = OT_ID_ADEC;
    sender_info.max_dev_cnt = 1;
    sender_info.max_chn_cnt = OT_ADEC_MAX_CHN_NUM;
    sender_info.give_bind_call_back = TD_NULL;
    ret = call_sys_register_sender(&sender_info);
    if (ret != TD_SUCCESS) {
        adec_err_trace("failed to register sender with 0x%x!\n", ret);
        return OT_ERR_ADEC_NOT_READY;
    }

    g_adec_state = ADEC_STATE_STARTED;
    return TD_SUCCESS;
}

/* ADEC 的MPP业务去初始化函数 */
static td_void adec_exit(void)
{
    if (g_adec_state == ADEC_STATE_STOPPED) {
        return;
    }

    if ((ckfn_sys_entry() == TD_TRUE) && (ckfn_sys_unregister_sender() == TD_TRUE)) {
        call_sys_unregister_sender(OT_ID_ADEC);
    }

    g_adec_state = ADEC_STATE_STOPPED;
    return;
}

static td_void adec_notify(mod_notice_id notice)
{
    ot_unused(notice);
    return;
}

static td_void adec_query_state(mod_state *state)
{
    if (osal_atomic_read(&g_adec_user_ref) == 0) {
        *state = MOD_STATE_FREE;
    } else {
        *state = MOD_STATE_BUSY;
    }
    return;
}

static td_u32 adec_get_ver_magic(td_void)
{
    return VERSION_MAGIC;
}

static umap_module g_adec_module = {
    .mod_id = OT_ID_ADEC,
    .mod_name = "adec",

    .pfn_init = adec_init,
    .pfn_exit = adec_exit,
    .pfn_query_state = adec_query_state,
    .pfn_notify = adec_notify,
    .pfn_ver_checker = adec_get_ver_magic,

    .data = TD_NULL,
};

int adec_module_init(void)
{
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_proc_entry *sub_proc = TD_NULL;

    /* create proc interface */
    sub_proc = osal_create_proc_entry(PROC_ENTRY_ADEC, TD_NULL);
    if (sub_proc == TD_NULL) {
        adec_err_trace("failed to create adec proc.\n");
        return TD_FAILURE;
    }
    sub_proc->read = adec_proc_show;
#endif

    g_adec_umap_dev = osal_dev_create(UMAP_DEVNAME_ADEC_BASE);
    if (g_adec_umap_dev == TD_NULL) {
        adec_err_trace("failed to create adec dev.\n");
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_ADEC, TD_NULL);
#endif
        return TD_FAILURE;
    }
    g_adec_umap_dev->fops = &g_adec_fops;
    g_adec_umap_dev->minor = UMAP_ADEC_MINOR_BASE;
    if (osal_dev_register(g_adec_umap_dev) != TD_SUCCESS) {
        adec_err_trace("failed to register adec dev.\n");
        osal_dev_destroy(g_adec_umap_dev);
        g_adec_umap_dev = TD_NULL;
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_ADEC, TD_NULL);
#endif
        return TD_FAILURE;
    }

    if (cmpi_register_module(&g_adec_module)) {
        adec_err_trace("failed to register adec mod.\n");
        osal_dev_unregister(g_adec_umap_dev);
        osal_dev_destroy(g_adec_umap_dev);
        g_adec_umap_dev = TD_NULL;
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_ADEC, TD_NULL);
#endif
        return TD_FAILURE;
    }

    osal_atomic_set(&g_adec_user_ref, 0);
    osal_printk("load adec.ko ....OK!\n");
    return TD_SUCCESS;
}

void adec_module_exit(void)
{
    cmpi_unregister_module(OT_ID_ADEC);

    if (g_adec_umap_dev != TD_NULL) {
        osal_dev_unregister(g_adec_umap_dev);
        osal_dev_destroy(g_adec_umap_dev);
        g_adec_umap_dev = TD_NULL;
    }

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(PROC_ENTRY_ADEC, TD_NULL);
#endif
    osal_printk("unload adec.ko ....OK!\n");
    return;
}
