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

#include "sys_ext.h"

#include "securec.h"

#include "ot_osal.h"
#include "osal_ioctl.h"
#include "mmz.h"
#include "mm_ext.h"
#include "mod_ext.h"
#include "proc_ext.h"
#include "dev_ext.h"

#include "vi_ext.h"

#include "valg_plat.h"

#include "ot_common_sys.h"
#include "ot_common_syskol.h"
#include "ot_common_sys_inner.h"
#include "mkp_sys.h"
#include "sys_drv.h"
#include "sys_bind.h"
#include "sys.h"
#include "sys_hal.h"
#if (defined(CONFIG_AMP) && defined(CONFIG_LITEOS_OS)) || defined(CONFIG_SMP) || defined(CONFIG_OT_SYS_KOL_SUPPORT)
#include "sys_ctrl.h"
#endif
#if (defined(CONFIG_OT_VSIPS_SUPPORT))
#include "vsips_ext.h"
#endif

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define TIME_YEAR_LEN  5
#define TIME_NON_YEAR_LEN  3

#define SYS_MAX_PTS (~0ULL)

static td_s32 g_hr_timer = 0;
static td_s32 g_rr_mode = 0;

static sys_context g_sys_ctx;

static const unsigned char g_days_in_month[] = {
    31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};

/*
 * customer check default: 1 - check ok
 */
static sys_customer_check g_sys_customer_check = { 0, 0, 1 };
static td_bool g_conf = TD_FALSE;
static td_u64 g_global_pts_base = 0;
static td_u64 g_local_pts_base = 0;
static td_u64 g_global_pts_last = 0;
static sys_mem_ctx g_mem_ctx[OT_ID_BUTT];
static struct osal_list_head g_list_mmz;

static osal_spinlock g_sys_spin_lock;

static td_s32 g_sys_sync_frc_src_pipe[OT_VPSS_MAX_GRP_NUM][OT_VPSS_MAX_PHYS_CHN_NUM] = { { -1 } };

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
static ot_syskol_capture_mode g_effect_capture_mode = OT_SYSKOL_CAPTURE_MODE_NORMAL;
static ot_syskol_param g_syskol_param;
static td_bool         g_syskol_is_sleeping = TD_FALSE;
static td_bool         g_syskol_wakeup = TD_FALSE;
#endif

#define sys_spin_lock(flags)   osal_spin_lock_irqsave(&g_sys_spin_lock, &(flags))
#define sys_spin_unlock(flags) osal_spin_unlock_irqrestore(&g_sys_spin_lock, &(flags))

#define SYS_STATE_STARTED    0
#define SYS_STATE_STOPPING   1
#define SYS_STATE_STOPPED    2

#define PROC_MAX_TITLE_FORMAT_LEN 120
#define PROC_TITLE_PREFIX_LEN     40
#define PROC_MAX_TITLE_LEN        (PROC_MAX_TITLE_FORMAT_LEN - PROC_TITLE_PREFIX_LEN)

#define INTERVAL_MS          60000
#define GAP_MS               15000
#define OT_SYS_MAX_EXIT_SLEEP_TIME 50

#define SYS_SECS_OF_A_DAY           86400
#define SYS_SECS_OF_AN_HOUR         3600
#define SYS_SECS_OF_A_MIN           60
#define SYS_DAYS_OF_A_WEEK          7
#define SYS_MONTHS_OF_A_YEAR        12
#define SYS_DAYS_OF_A_NOLEAP_YEAR   365
#define SYS_START_YEAR_OF_UNIX_TIME 1970
#define SYS_START_YEAR_OF_RTC_TIME  1900

/* function description: 获取内核高精度时间，单位是纳秒 */
static td_u64 sys_get_sched_clock(td_void)
{
    return osal_sched_clock();
}

/*
 * the return value of sched_clock may loopback after some years.
 * but we should better deal with 'loopback'.
 */
static td_u64 sys_get_local_cur_pts(td_void)
{
    static td_u64 time_last = 0;
    td_u64 time_now;

    time_now = sys_drv_get_local_pts();
    /*
     * 机器运行208天时间戳跳变
     * 问题原因：当在208天时，sched_clock()函数内部发生溢出，执行if语句，time_base的单位是ns，而time_now经做do_div
     * 除法后，单位是us.此时返回 time_now + time_base 作为此时时间戳是错误的，时间戳发生跳变。
     * 修改之处：1.time_base += ((~(0LLU)) >> 10);这里溢出补回2^54-1，实际内部溢出是2^54，故加回1；
     *           2.将time_now加上time_base去做do_div，保证时间戳不再跳变
     */
    if (time_last > time_now && time_last > (1UL << 31)) { /* 31: pts回绕 */
        /* pts回绕由os处理,此处不做运算 */
        osal_printk("sys_get_local_cur_pts error time_now=%llu,time_last=%llu\n", time_now, time_last);
    }

    time_last = time_now;

    return time_now;
}

static td_u64 sys_calc_time_stamp_with_pts_base(td_u64 local_pts)
{
    td_u64 pts_diff = local_pts - g_local_pts_base;
    td_u64 pts = g_global_pts_base + pts_diff;
    /*
     * the local_pts will never overflow.
     * if the g_global_pts_base is very large, the pts overflow clearly;
     * if the g_global_pts_base is reduced, the pts shouldn't recycle, so we adjust it bigger than g_global_pts_last.
     */
    if ((pts < g_global_pts_last) && (SYS_MAX_PTS - pts_diff >= g_global_pts_base)) {
        pts = g_global_pts_last + 10;   /* 10 interval */
    }
    g_global_pts_last = pts;
    return pts;
}

/* using example: pts = sys_get_time_stamp(), unit is us. */
static td_u64 sys_get_time_stamp(td_void)
{
    td_u64 pts, local_pts;
    unsigned long flags;

    sys_spin_lock(flags);
    local_pts = sys_get_local_cur_pts();
    pts = sys_calc_time_stamp_with_pts_base(local_pts);
    sys_spin_unlock(flags);

    return pts;
}

/*
 * sys_sync_time_stamp using sample:
 * if no media bussines running, we should set init=TD_TRUE.
 * but if media bussines is running, we only should use init=TD_FALSE to
 * gently adjust the PTS.
 * !!!!! if no necessary, don't call it !!!!
 */
static td_void sys_sync_time_stamp(td_u64 base, td_bool init)
{
    unsigned long flags;

    sys_spin_lock(flags);
    g_global_pts_base = base;
    g_local_pts_base = sys_get_local_cur_pts();
    if (init) {
        g_global_pts_last = 0;
    }
    sys_spin_unlock(flags);
}

static td_void sys_tuning_connect_init(td_void)
{
    g_sys_customer_check.connect_status = 1;
    g_sys_customer_check.set_value = 0;
    g_sys_customer_check.set_count = 0;
}

static td_void sys_sync_frc_init(td_void)
{
    td_s32 i, j;

    for (i = 0; i < OT_VPSS_MAX_GRP_NUM; i++) {
        for (j = 0; j < OT_VPSS_MAX_PHYS_CHN_NUM; j++) {
            g_sys_sync_frc_src_pipe[i][j] = -1;
        }
    }
}

static td_s32 sys_user_init(td_void)
{
    if (g_sys_ctx.state == SYS_STATE_STARTED) {
        sys_info_trace("sys init again!\n");
        return TD_SUCCESS;
    }

    if (g_sys_ctx.state == SYS_STATE_STOPPING) {
        sys_err_trace("sys is busy!\n");
        return OT_ERR_SYS_BUSY;
    }
    sys_sync_frc_init();
#ifndef CONFIG_OT_FPGA
#if (defined(CONFIG_AMP) && defined(CONFIG_LITEOS_OS)) || defined(CONFIG_SMP)
    sys_ctl(VI_VPSS_ONLINE_MODE_DEF); /* 注意：默认全离线 */
#endif
#endif
    if (cmpi_init_modules()) {
        sys_err_trace("init modules failed!\n");
        return OT_ERR_SYS_BUSY;
    }

    g_sys_ctx.state = SYS_STATE_STARTED;

    sys_debug_trace("sys init ok!\n");

    return TD_SUCCESS;
}

static td_s32 sys_user_exit(td_void)
{
    td_u32 try_times = 10;

    if (g_sys_ctx.state == SYS_STATE_STOPPED) {
        sys_info_trace("sys exit again!\n");
        return TD_SUCCESS;
    }

    /* notify all modules to stop only one time. */
    if (g_sys_ctx.state == SYS_STATE_STARTED) {
        cmpi_stop_modules();
    }

    while (try_times) {
        try_times--;
        if (!cmpi_query_modules()) {
            break;
        }
        osal_msleep(OT_SYS_MAX_EXIT_SLEEP_TIME);
    }

    /* if timeout */
    if (!try_times) {
        g_sys_ctx.state = SYS_STATE_STOPPING;
        return OT_ERR_SYS_BUSY;
    }
    osal_msleep(OT_SYS_MAX_EXIT_SLEEP_TIME);

    cmpi_exit_modules();
    g_sys_ctx.state = SYS_STATE_STOPPED;

    sys_tuning_connect_init();

#ifdef CONFIG_OT_VSIPS_SUPPORT
    if (check_func_entry(OT_ID_VSIPS) == TD_TRUE && ckfn_vsips_clear_proc_info()) {
        call_vsips_clear_proc_info();
    }
#endif

    g_conf = TD_FALSE;

    sys_debug_trace("sys exit ok!\n");
    return TD_SUCCESS;
}

#ifdef CONFIG_OT_AUDIO_SUPPORT
static td_s32 sys_user_audio_init(td_void)
{
    if (g_sys_ctx.audio_state == SYS_STATE_STARTED) {
        sys_info_trace("sys init audio again!\n");
        return TD_SUCCESS;
    }

    if (g_sys_ctx.audio_state == SYS_STATE_STOPPING) {
        sys_err_trace("sys audio is busy!\n");
        return OT_ERR_SYS_BUSY;
    }

    if (cmpi_init_modules_for_audio()) {
        sys_err_trace("init audio modules failed!\n");
        return OT_ERR_SYS_BUSY;
    }

    g_sys_ctx.audio_state = SYS_STATE_STARTED;
    sys_debug_trace("sys init audio ok!\n");

    return TD_SUCCESS;
}

static td_s32 sys_user_audio_exit(td_void)
{
    td_u32 try_times = 10; /* 10: times */

    if (g_sys_ctx.audio_state == SYS_STATE_STOPPED) {
        sys_info_trace("sys exit audio again!\n");
        return TD_SUCCESS;
    }

    /* notify all modules to stop only one time. */
    if (g_sys_ctx.audio_state == SYS_STATE_STARTED) {
        cmpi_stop_modules_for_audio();
    }

    while (try_times) {
        try_times--;
        if (!cmpi_query_modules_for_audio()) {
            break;
        }
        osal_msleep(OT_SYS_MAX_EXIT_SLEEP_TIME);
    }

    /* if timeout */
    if (!try_times) {
        g_sys_ctx.audio_state = SYS_STATE_STOPPING;
        return OT_ERR_SYS_BUSY;
    }
    osal_msleep(OT_SYS_MAX_EXIT_SLEEP_TIME);

    cmpi_exit_modules_for_audio();
    g_sys_ctx.audio_state = SYS_STATE_STOPPED;

    sys_debug_trace("sys exit audio ok!\n");
    return TD_SUCCESS;
}
#endif

static td_void sys_init_audio_mem_cnt(td_void)
{
#ifdef CONFIG_OT_AUDIO_SUPPORT
    g_mem_ctx[OT_ID_AIO].max_dev_cnt = OT_AIO_MAX_NUM;
    g_mem_ctx[OT_ID_AIO].max_chn_cnt = 1;

    g_mem_ctx[OT_ID_AI].max_dev_cnt = OT_AI_DEV_MAX_NUM;
    g_mem_ctx[OT_ID_AI].max_chn_cnt = OT_AI_MAX_CHN_NUM;

    g_mem_ctx[OT_ID_AO].max_dev_cnt = OT_AO_DEV_MAX_NUM;
    g_mem_ctx[OT_ID_AO].max_chn_cnt = OT_AO_MAX_CHN_NUM;

#ifdef CONFIG_OT_AENC_SUPPORT
    g_mem_ctx[OT_ID_AENC].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_AENC].max_chn_cnt = OT_AENC_MAX_CHN_NUM;
#endif

#ifdef CONFIG_OT_ADEC_SUPPORT
    g_mem_ctx[OT_ID_ADEC].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_ADEC].max_chn_cnt = OT_ADEC_MAX_CHN_NUM;
#endif
#endif
}

static td_void sys_init_video_mem_cnt(td_void)
{
#ifdef CONFIG_OT_AVS_SUPPORT
    g_mem_ctx[OT_ID_AVS].max_dev_cnt = OT_AVS_MAX_GRP_NUM;
    g_mem_ctx[OT_ID_AVS].max_chn_cnt = OT_AVS_MAX_CHN_NUM;
#endif

#ifdef CONFIG_OT_VDEC_SUPPORT
    g_mem_ctx[OT_ID_VDEC].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_VDEC].max_chn_cnt = OT_VDEC_MAX_CHN_NUM;
    g_mem_ctx[OT_ID_VFMW].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_VFMW].max_chn_cnt = 1;
    g_mem_ctx[OT_ID_JPEGD].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_JPEGD].max_chn_cnt = 1;
    g_mem_ctx[OT_ID_VDEC_ADAPT].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_VDEC_ADAPT].max_chn_cnt = OT_VDEC_MAX_CHN_NUM;
    g_mem_ctx[OT_ID_VDEC_SERVER].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_VDEC_SERVER].max_chn_cnt = OT_VDEC_MAX_CHN_NUM;
#endif

#ifdef CONFIG_OT_VO_SUPPORT
    g_mem_ctx[OT_ID_VO].max_dev_cnt = OT_VO_MAX_LAYER_NUM;
    g_mem_ctx[OT_ID_VO].max_chn_cnt = OT_VO_MAX_CHN_NUM;
    g_mem_ctx[OT_ID_VO_DEV].max_dev_cnt = OT_VO_MAX_LAYER_NUM;
    g_mem_ctx[OT_ID_VO_DEV].max_chn_cnt = OT_VO_MAX_CHN_NUM;
#endif

    g_mem_ctx[OT_ID_VPSS].max_dev_cnt = OT_VPSS_MAX_GRP_NUM;
    g_mem_ctx[OT_ID_VPSS].max_chn_cnt = 1;

    g_mem_ctx[OT_ID_VENC].max_dev_cnt = OT_VENC_MAX_RECV_SRC;
    g_mem_ctx[OT_ID_VENC].max_chn_cnt = OT_VENC_MAX_CHN_NUM;

    g_mem_ctx[OT_ID_RGN].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_RGN].max_chn_cnt = 1;

#ifdef CONFIG_OT_GFBG_SUPPORT
    g_mem_ctx[OT_ID_FB].max_dev_cnt = OT_VO_MAX_GFX_LAYER_NUM;
    g_mem_ctx[OT_ID_FB].max_chn_cnt = 1;
#endif

#ifdef CONFIG_OT_PCIV_SUPPORT
    g_mem_ctx[OT_ID_PCIV].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_PCIV].max_chn_cnt = OT_PCIV_MAX_CHN_NUM;
#endif

    g_mem_ctx[OT_ID_VGS].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_VGS].max_chn_cnt = 1;

#ifdef CONFIG_OT_VDA_SUPPORT
    g_mem_ctx[OT_ID_VDA].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_VDA].max_chn_cnt = OT_VDA_CHN_NUM_MAX;
#endif

#ifdef CONFIG_OT_GDC_SUPPORT
    g_mem_ctx[OT_ID_GDC].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_GDC].max_chn_cnt = 1;
#endif

#ifdef CONFIG_OT_MCF_SUPPORT
    g_mem_ctx[OT_ID_MCF].max_dev_cnt = OT_MCF_MAX_GRP_NUM;
    g_mem_ctx[OT_ID_MCF].max_chn_cnt = OT_MCF_MAX_CHN_NUM;
#endif

#ifdef CONFIG_OT_PQP_SUPPORT
    g_mem_ctx[OT_ID_PQP].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_PQP].max_chn_cnt = 1;
#endif

#ifdef CONFIG_OT_DCC_SUPPORT
    g_mem_ctx[OT_ID_DCC].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_DCC].max_chn_cnt = 1;
#endif

#ifdef CONFIG_OT_UVC_SUPPORT
    g_mem_ctx[OT_ID_UVC].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_UVC].max_chn_cnt = OT_UVC_MAX_CHN_NUM;
#endif

#ifdef CONFIG_OT_AIISP_SUPPORT
    g_mem_ctx[OT_ID_AIISP].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_AIISP].max_chn_cnt = 1;
#endif

#ifdef CONFIG_OT_UVC_HOST_SUPPORT
    g_mem_ctx[OT_ID_UVC_HOST].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_UVC_HOST].max_chn_cnt = OT_UVC_HOST_MAX_CHN_NUM;
#endif
}

static td_void sys_init_svp_mem_cnt(td_void)
{
#ifdef CONFIG_OT_SVP_SUPPORT
    g_mem_ctx[OT_ID_SVP].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_SVP].max_chn_cnt = 1;

#ifdef CONFIG_OT_SVP_DSP
    g_mem_ctx[OT_ID_SVP_DSP].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_SVP_DSP].max_chn_cnt = 1;
#endif

#ifdef CONFIG_OT_SVP_CNN
    g_mem_ctx[OT_ID_SVP_NNIE].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_SVP_NNIE].max_chn_cnt = 1;
#endif
#endif

#ifdef CONFIG_OT_SVP_DPU_RECT
    g_mem_ctx[OT_ID_DPU_RECT].max_dev_cnt = OT_DPU_RECT_MAX_GRP_NUM;
    g_mem_ctx[OT_ID_DPU_RECT].max_chn_cnt = 1;
#endif

#ifdef CONFIG_OT_SVP_DPU_MATCH
    g_mem_ctx[OT_ID_DPU_MATCH].max_dev_cnt = OT_DPU_MATCH_MAX_GRP_NUM;
    g_mem_ctx[OT_ID_DPU_MATCH].max_chn_cnt = 1;
#endif

#ifdef CONFIG_OT_SVP_MAU
    g_mem_ctx[OT_ID_SVP_MAU].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_SVP_MAU].max_chn_cnt = 1;
#endif

#if defined(CONFIG_OT_SVP_IVE) || defined(CONFIG_OT_SVP_IVE_NPU)
    g_mem_ctx[OT_ID_IVE].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_IVE].max_chn_cnt = 1;
#endif

#if defined(CONFIG_OT_SVP_IVE) || defined(CONFIG_OT_SVP_IVE_NPU)
#ifdef CONFIG_OT_SVP_IVE_MULTI_KCF
    g_mem_ctx[OT_ID_KCF].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_KCF].max_chn_cnt = 1;
#endif
#endif
#ifdef CONFIG_OT_SVP_FD
    g_mem_ctx[OT_ID_FD].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_FD].max_chn_cnt = 1;
#endif
}

static td_void sys_init_svp_npu_mem_cnt(td_void)
{
#ifdef CONFIG_OT_SVP_NPU_V1R1
    g_mem_ctx[OT_ID_NPUDEV].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_NPUDEV].max_chn_cnt = 1;

    g_mem_ctx[OT_ID_AICPU].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_AICPU].max_chn_cnt = 1;

    g_mem_ctx[OT_ID_NPUDFX].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_NPUDFX].max_chn_cnt = 1;

    g_mem_ctx[OT_ID_TSFW].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_TSFW].max_chn_cnt = 1;
#endif

#if defined(CONFIG_OT_SVP_NPU_V2R1) || defined(CONFIG_OT_SVP_NPU_V2R2)
    g_mem_ctx[OT_ID_SVP_NPU].max_dev_cnt = 1;
    g_mem_ctx[OT_ID_SVP_NPU].max_chn_cnt = 1;
#endif
}

static td_s32 sys_malloc_mmz_tbl(td_void)
{
    td_s32 ret;
    td_s32 i;
    td_u32 size;

    for (i = 0; i < OT_ID_BUTT; i++) {
        if ((g_mem_ctx[i].max_dev_cnt != 0) &&
            (g_mem_ctx[i].max_chn_cnt != 0)) {
            size = sizeof(sys_mod_chn_mmz) * g_mem_ctx[i].max_dev_cnt * g_mem_ctx[i].max_chn_cnt;

            g_mem_ctx[i].mmz_tbl = osal_kmalloc(size, OSAL_GFP_KERNEL);
            if (g_mem_ctx[i].mmz_tbl == TD_NULL) {
                sys_err_trace("no memory for mmz_tbl!\n");
                ret = OT_ERR_SYS_NO_MEM;
                goto failed;
            }
            (td_void)memset_s(g_mem_ctx[i].mmz_tbl, size, 0, size);
        }
    }

    OSAL_INIT_LIST_HEAD(&g_list_mmz);
    return TD_SUCCESS;

failed:
    for (i = 0; i < OT_ID_BUTT; i++) {
        if ((g_mem_ctx[i].max_dev_cnt != 0) &&
            (g_mem_ctx[i].max_chn_cnt != 0)) {
            if (g_mem_ctx[i].mmz_tbl != TD_NULL) {
                osal_kfree(g_mem_ctx[i].mmz_tbl);
                g_mem_ctx[i].mmz_tbl = TD_NULL;
            }
        }
    }

    return ret;
}

td_s32 sys_init_mem_conf(td_void)
{
    (td_void)memset_s(g_mem_ctx, sizeof(g_mem_ctx), 0, sizeof(g_mem_ctx));
    sys_init_audio_mem_cnt();
    sys_init_video_mem_cnt();
    sys_init_svp_mem_cnt();
    sys_init_svp_npu_mem_cnt();
    return sys_malloc_mmz_tbl();
}

td_s32 sys_exit_mem_conf(td_void)
{
    td_s32 ret = TD_SUCCESS;
    td_s32 i;
    sys_mem_node *node = TD_NULL;
    struct osal_list_head *list_tmp = TD_NULL, *list_node = TD_NULL;

    for (i = 0; i < OT_ID_BUTT; i++) {
        if ((g_mem_ctx[i].max_dev_cnt != 0) &&
            (g_mem_ctx[i].max_chn_cnt != 0)) {
            if (g_mem_ctx[i].mmz_tbl != TD_NULL) {
                osal_kfree(g_mem_ctx[i].mmz_tbl);
                g_mem_ctx[i].mmz_tbl = TD_NULL;
            }
        }
    }

    osal_list_for_each_safe(list_node, list_tmp, &g_list_mmz) {
        node = osal_list_entry(list_node, sys_mem_node, list);
        osal_list_del(list_node);
        osal_vfree(node);
    }

    return ret;
}

static td_s32 sys_check_mem_chn(const ot_mpp_chn *chn)
{
    if (chn->mod_id >= OT_ID_BUTT) {
        sys_err_trace("mod_id:%d is invalid !\n", chn->mod_id);
        return OT_ERR_SYS_ILLEGAL_PARAM;
    }

    /* 检测设备号和通道号是否超出范围 */
    if ((chn->dev_id < 0) || (chn->dev_id >= (td_s32)g_mem_ctx[chn->mod_id].max_dev_cnt) ||
        (chn->chn_id < 0) || (chn->chn_id >= (td_s32)g_mem_ctx[chn->mod_id].max_chn_cnt)) {
        sys_err_trace("mod_id:%d mod dev or chn is invalid, dev:%d, chn:%d !\n",
            chn->mod_id, chn->dev_id, chn->chn_id);
        return OT_ERR_SYS_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

/* 根据设备号和通道号获取绑定关系记录表的数组下标(二维转一维) */
static td_u32 sys_mem_get_idx(const sys_mem_ctx *mem_ctx, td_s32 dev_id, td_s32 chn_id)
{
    return (mem_ctx->max_chn_cnt * dev_id) + chn_id;
}

static td_s32 sys_get_valid_mmz_tbl(const ot_mpp_chn *mpp_chn, sys_mod_chn_mmz **mmz_tbl)
{
    td_s32 ret;
    td_u32 index;
    sys_mem_ctx *mem_ctx = TD_NULL;

    ret = sys_check_mem_chn(mpp_chn);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    mem_ctx = &g_mem_ctx[mpp_chn->mod_id];
    index = sys_mem_get_idx(mem_ctx, mpp_chn->dev_id, mpp_chn->chn_id);

    *mmz_tbl = &mem_ctx->mmz_tbl[index];

    return TD_SUCCESS;
}

static td_s32 sys_set_mem_conf(const ot_mpp_chn *mpp_chn, const td_char *pc_mmz_name)
{
    td_s32 ret;
    td_bool find;
    sys_mod_chn_mmz *mmz_tbl = TD_NULL;
    sys_mem_node *node = TD_NULL;
    struct osal_list_head *list_tmp = TD_NULL;
    struct osal_list_head *list_node = TD_NULL;

    sys_check_null_ptr_return(mpp_chn);

    if (osal_strnlen(pc_mmz_name, OT_MAX_MMZ_NAME_LEN) >= OT_MAX_MMZ_NAME_LEN) {
        sys_err_trace("mmz_name is too long!\n");
        return OT_ERR_SYS_ILLEGAL_PARAM;
    }

    ret = sys_get_valid_mmz_tbl(mpp_chn, &mmz_tbl);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    if ((pc_mmz_name == TD_NULL) || (osal_strcmp(pc_mmz_name, "\0") == 0)) {
        mmz_tbl->mmz_name = TD_NULL;
    } else {
        find = TD_FALSE;
        osal_list_for_each_safe(list_node, list_tmp, &g_list_mmz) {
            node = osal_list_entry(list_node, sys_mem_node, list);
            if (!osal_strcmp(pc_mmz_name, node->mmz_name)) {
                find = TD_TRUE;
                mmz_tbl->mmz_name = node->mmz_name;
                break;
            }
        }

        if (!find) {
            node = osal_vmalloc(sizeof(sys_mem_node));
            if (node == TD_NULL) {
                sys_err_trace("no memory for set memconf!\n");
                return OT_ERR_SYS_NO_MEM;
            }

            (td_void)memset_s(node->mmz_name, sizeof(node->mmz_name), 0, sizeof(node->mmz_name));

            if (strncpy_s(node->mmz_name, sizeof(node->mmz_name), pc_mmz_name, sizeof(node->mmz_name) - 1) != EOK) {
                osal_vfree(node);
                return OT_ERR_SYS_ILLEGAL_PARAM;
            }
            osal_list_add_tail(&node->list, &g_list_mmz);
            mmz_tbl->mmz_name = node->mmz_name;
        }
    }

    return TD_SUCCESS;
}

static td_s32 sys_get_mem_conf(const ot_mpp_chn *mpp_chn, td_char *pc_mmz_name, td_u32 mmz_name_len)
{
    td_s32 ret;
    td_u32 index;
    const td_char *name = "\0";
    sys_mem_ctx *mem_ctx = TD_NULL;
    sys_mod_chn_mmz *mmz_tbl = TD_NULL;

    if (mpp_chn == TD_NULL) {
        sys_err_trace("mpp_chn is null!\n");
        return OT_ERR_SYS_NULL_PTR;
    }

    ret = sys_check_mem_chn(mpp_chn);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    mem_ctx = &g_mem_ctx[mpp_chn->mod_id];
    index = sys_mem_get_idx(mem_ctx, mpp_chn->dev_id, mpp_chn->chn_id);

    mmz_tbl = &mem_ctx->mmz_tbl[index];

    ot_assert(mmz_tbl != TD_NULL);

    if (mmz_tbl->mmz_name == TD_NULL) {
        if (strncpy_s(pc_mmz_name, mmz_name_len, name, OT_MAX_MMZ_NAME_LEN - 1) != EOK) {
            return OT_ERR_SYS_ILLEGAL_PARAM;
        }
    } else {
        if (strncpy_s(pc_mmz_name, mmz_name_len, mmz_tbl->mmz_name, OT_MAX_MMZ_NAME_LEN - 1) != EOK) {
            return OT_ERR_SYS_ILLEGAL_PARAM;
        }
    }

    return ret;
}

static td_s32 sys_get_mmz_name(const ot_mpp_chn *chn, td_void **pp_mmz_name)
{
    td_s32 ret;
    td_u32 index;
    sys_mem_ctx *mem_ctx = TD_NULL;
    sys_mod_chn_mmz *mmz_tbl = TD_NULL;

    if (chn == TD_NULL) {
        sys_err_trace("chn is null!\n");
        return OT_ERR_SYS_NULL_PTR;
    }

    if (pp_mmz_name == TD_NULL) {
        sys_err_trace("pp_mmz_name is null!\n");
        return OT_ERR_SYS_NULL_PTR;
    }

    ret = sys_check_mem_chn(chn);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    mem_ctx = &g_mem_ctx[chn->mod_id];
    index = sys_mem_get_idx(mem_ctx, chn->dev_id, chn->chn_id);

    mmz_tbl = &mem_ctx->mmz_tbl[index];

    ot_assert(mmz_tbl != TD_NULL);

    *pp_mmz_name = mmz_tbl->mmz_name;

    return ret;
}

static td_s32 sys_print_proc_title(osal_proc_entry *s, const td_char *format, ...)
{
    td_s32  i;
    td_s32 len;
    va_list args;

    td_char title[PROC_MAX_TITLE_FORMAT_LEN + 1] = {0};
    td_char title_format[] = {
        [0 ... PROC_MAX_TITLE_FORMAT_LEN - 1] = '-', '\n', '\0'
    };

    va_start(args, format);
    len = vsnprintf_s(title, PROC_MAX_TITLE_FORMAT_LEN, PROC_MAX_TITLE_FORMAT_LEN - 1, format, args);
    va_end(args);

    if (len < 0 || len > PROC_MAX_TITLE_LEN) {
        return TD_FAILURE;
    }

    for (i = PROC_TITLE_PREFIX_LEN; i < PROC_TITLE_PREFIX_LEN + len; i++) {
        title_format[i] = title[i - PROC_TITLE_PREFIX_LEN];
    }
    osal_seq_printf(s->seqfile, "\n");
    osal_seq_printf(s->seqfile, "%s", title_format);

    return TD_SUCCESS;
}

static td_void sys_time_zone_init(td_void)
{
    unsigned long flags;

    sys_spin_lock(flags);
    g_sys_ctx.time_zone = 0;
    sys_spin_unlock(flags);
}

/* pts is used in both video and audio, should be initialized at first */
static td_void sys_time_stamp_init(td_void)
{
    unsigned long flags;

    /* init the PTS system */
    sys_spin_lock(flags);
    g_global_pts_base = sys_get_local_cur_pts();
    g_local_pts_base = g_global_pts_base;
    sys_spin_unlock(flags);
}

osal_timeval sys_get_local_time(td_void)
{
    osal_timeval currtime;

    osal_gettimeofday(&currtime);
    currtime.tv_sec += g_sys_ctx.time_zone;

    return currtime;
}

static inline td_bool sys_is_leap_year(td_u32 year)
{
    /* Leap years are years that can be divided by 400, or can be divided by 4 but cannot be divided by 100. */
    return (!(year % 4) && (year % 100)) || !(year % 400);
}

static inline td_s32 sys_month_days(td_u32 month, td_u32 year)
{
    return g_days_in_month[month] + (sys_is_leap_year(year) && month == 1);
}

static inline td_s32 sys_leaps_thru_end_of(td_s32 year)
{
    /* Leap years are years that can be divided by 400, or can be divided by 4 but cannot be divided by 100. */
    return year / 4 - year / 100 + year / 400;
}

/* time size should be larger than 20B ? */
td_void sys_get_format_time(const osal_rtc_time *tm, td_u8 *time)
{
    td_u32 temp_data;
    td_char *ptr = (td_char *)time;

    /* 年 */
    temp_data = (td_u32)(tm->tm_year + SYS_START_YEAR_OF_RTC_TIME);

    (td_void)snprintf_s(ptr, TIME_YEAR_LEN, TIME_YEAR_LEN - 1, "%4d", temp_data);
    ptr += 4; /* 4:year occupy 4-bit */
    ptr[0] = ':';
    ptr += 1;

    /* 月 */
    temp_data = (td_u32)(tm->tm_mon + 1);
    (td_void)snprintf_s(ptr, TIME_NON_YEAR_LEN, TIME_NON_YEAR_LEN - 1, "%02d", temp_data);
    ptr += 2; /* 2:month occupy 2-bit */
    ptr[0] = ':';
    ptr += 1;

    /* 日 */
    temp_data = (td_u32)(tm->tm_mday);
    (td_void)snprintf_s(ptr, TIME_NON_YEAR_LEN, TIME_NON_YEAR_LEN - 1, "%02d", temp_data);
    ptr += 2; /* 2:day occupy 2-bit */

    /* 空格 */
    ptr[0] = ' ';
    ptr += 1;

    /* 小时 */
    temp_data = (td_u32)(tm->tm_hour);
    (td_void)snprintf_s(ptr, TIME_NON_YEAR_LEN, TIME_NON_YEAR_LEN - 1, "%02d", temp_data);
    ptr += 2; /* 2:hour occupy 2-bit */
    ptr[0] = ':';
    ptr += 1;

    /* 分 */
    temp_data = (td_u32)(tm->tm_min);
    (td_void)snprintf_s(ptr, TIME_NON_YEAR_LEN, TIME_NON_YEAR_LEN - 1, "%02d", temp_data);
    ptr += 2; /* 2:minute occupy 2-bit */
    ptr[0] = ':';
    ptr += 1;

    /* 秒 */
    temp_data = (td_u32)(tm->tm_sec);
    (td_void)snprintf_s(ptr, TIME_NON_YEAR_LEN, TIME_NON_YEAR_LEN - 1, "%02d", temp_data);
    ptr += 2; /* 2:second occupy 2-bit */
    ptr[0] = 0x00;
}

static td_s32 open(td_void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static td_s32 close(td_void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static int sys_mmap(osal_vm *vm, unsigned long start, unsigned long end,
                    unsigned long vm_pgoff, td_void *private_data)
{
    unsigned long phys_addr = (vm_pgoff << SYS_PAGE_SHIFT);
    unsigned long size = end - start;
    ot_unused(private_data);

    if (ot_mmz_check_phys_addr(phys_addr, size) < 0) {
        sys_err_trace("addr: %#lx, size: %lu, invalid phys_addr!\n", phys_addr, size);
        return TD_FAILURE;
    }

    osal_pgprot_cached(vm);
    if (osal_remap_pfn_range(vm, start, vm_pgoff, size)) {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT

static td_void sys_mem_proc_show(osal_proc_entry *s)
{
    td_u32 i, j;
    td_u32 tbl_size;
    sys_mem_ctx *mem_ctx = TD_NULL;

    call_sys_print_proc_title(s, "mem table");
    osal_seq_printf(s->seqfile, "%8s" "%17s" "%8s" "%8s" "%17s" "\n", "mod", "mod_name", "dev", "chn", "mmz_name");
    for (i = 0; i < OT_ID_BUTT; i++) {
        mem_ctx = &g_mem_ctx[i];
        if ((mem_ctx->max_dev_cnt == 0) || (mem_ctx->max_chn_cnt == 0)) {
            continue;
        }

        tbl_size = mem_ctx->max_dev_cnt * mem_ctx->max_chn_cnt;
        for (j = 0; j < tbl_size; j++) {
            if (mem_ctx->mmz_tbl[j].mmz_name != TD_NULL) {
                osal_seq_printf(s->seqfile, "%8u" "%17s" "%8u" "%8u" "%17s" "\n",
                    i, cmpi_get_module_name(i), (j / (mem_ctx->max_chn_cnt)),
                    (j % (mem_ctx->max_chn_cnt)), mem_ctx->mmz_tbl[j].mmz_name);
            }
        }
    }
}

char *g_sys_state_string[] = { "run", "exiting", "exited" };

static td_void sys_module_param_proc_show(osal_proc_entry *s)
{
    call_sys_print_proc_title(s, "module param");
    osal_seq_printf(s->seqfile, "%10s", "profile");
    osal_seq_printf(s->seqfile, "\n");
    osal_seq_printf(s->seqfile, "%10u", sys_hal_get_profile());
    osal_seq_printf(s->seqfile, "\n");
}

static td_void sys_module_status_proc_show(osal_proc_entry *s)
{
    call_sys_print_proc_title(s, "module status");
    osal_seq_printf(s->seqfile, "%12s" "%14s", "sys_status", "audio_status");
    osal_seq_printf(s->seqfile, "%10s", "3dnr_pos");
    osal_seq_printf(s->seqfile, "\n");
    osal_seq_printf(s->seqfile, "%12s" "%14s",
        g_sys_state_string[g_sys_ctx.state], g_sys_state_string[g_sys_ctx.audio_state]);
    osal_seq_printf(s->seqfile, "%10s", "n/a");
#endif
    osal_seq_printf(s->seqfile, "\n");
}

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
static const td_char *syskol_capture_mode_to_str(ot_syskol_capture_mode mode)
{
    switch (mode) {
        case OT_SYSKOL_CAPTURE_MODE_NORMAL:
            return "NORMAL";
        case OT_SYSKOL_CAPTURE_MODE_SINGLE:
            return "SINGLE";
        default:
            return "UNKNOWN";
    }
}

static const td_char *syskol_sleep_mode_to_str(ot_syskol_sleep_mode mode)
{
    switch (mode) {
        case OT_SYSKOL_SLEEP_MODE_NONE:
            return "NONE";
        case OT_SYSKOL_SLEEP_MODE_LIGHT:
            return "LIGHT";
        case OT_SYSKOL_SLEEP_MODE_DEEP:
            return "DEEP";
        case OT_SYSKOL_SLEEP_MODE_USER:
            return "USER";
        default:
            return "UNKNOWN";
    }
}

static td_void syskol_proc_show(osal_proc_entry *s)
{
    call_sys_print_proc_title(s, "syskol param");
    osal_seq_printf(s->seqfile, "%14s%14s%14s\n", "capture_mode", "sleep_mode", "cken_mask");
    osal_seq_printf(s->seqfile, "%14s%14s%#14x\n",
        syskol_capture_mode_to_str(g_syskol_param.capture_mode),
        syskol_sleep_mode_to_str(g_syskol_param.sleep_mode), g_syskol_param.user_param.cken_mask);
}
#endif

static td_s32 sys_proc_show(osal_proc_entry *s)
{
    osal_seq_printf(s->seqfile, "\n[SYS] Version: [" OT_MPP_VERSION "], Build Time["__DATE__", "__TIME__"]\n\n");

    sys_module_param_proc_show(s);

    if (g_sys_ctx.state != SYS_STATE_STARTED && g_sys_ctx.audio_state != SYS_STATE_STARTED) {
        return TD_SUCCESS;
    }
    sys_module_status_proc_show(s);

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
    syskol_proc_show(s);
#endif
    sys_mem_proc_show(s);
    sys_bind_proc_show(s);

    return TD_SUCCESS;
}

#define sys_down_sem_return(sema)       \
    do {                                \
        if (osal_sem_down(&(sema))) {   \
            return -ERESTARTSYS;        \
        }                               \
    } while (0)

#define sys_up_sem(sema) osal_sem_up(&(sema))


static int sys_ioctl_user_init(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;

    ot_unused(cmd);
    ot_unused(arg);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    ret = sys_user_init();
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_user_exit(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;

    ot_unused(cmd);
    ot_unused(arg);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    /* 由于sys exit时，调用sys模块的退出函数，所有只有针对这个命令不进行user_ref的加减 */
    ret = sys_user_exit();
#ifdef CONFIG_OT_SYS_KOL_SUPPORT
    if (ret == TD_SUCCESS) {
        g_effect_capture_mode = OT_SYSKOL_CAPTURE_MODE_NORMAL;
        g_syskol_param.capture_mode = OT_SYSKOL_CAPTURE_MODE_NORMAL;
        g_syskol_param.sleep_mode = OT_SYSKOL_SLEEP_MODE_NONE;
    }
#endif
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

#ifdef CONFIG_OT_AUDIO_SUPPORT
static int sys_ioctl_user_audio_init(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;

    ot_unused(cmd);
    ot_unused(arg);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    ret = sys_user_audio_init();
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_user_audio_exit(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;

    ot_unused(cmd);
    ot_unused(arg);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    /* 由于sys exit时，调用sys模块的退出函数，所有只有针对这个命令不进行user_ref的加减 */
    ret = sys_user_audio_exit();
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}
#endif

static int sys_ioctl_init_pts_base(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = OT_ERR_SYS_ILLEGAL_PARAM;

    ot_unused(cmd);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    if (arg != TD_NULL) {
        sys_sync_time_stamp(*(td_u64 *)arg, TD_TRUE);
        ret = TD_SUCCESS;
    }
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_sync_pts(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = OT_ERR_SYS_ILLEGAL_PARAM;

    ot_unused(cmd);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    if (arg != TD_NULL) {
        sys_sync_time_stamp(*(td_u64 *)arg, TD_FALSE);
        ret = TD_SUCCESS;
    }
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_get_cur_pts(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = OT_ERR_SYS_ILLEGAL_PARAM;

    ot_unused(cmd);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    if (arg != TD_NULL) {
        *(td_u64 *)arg = sys_get_time_stamp();
        ret = TD_SUCCESS;
    }
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_user_bind(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = OT_ERR_SYS_ILLEGAL_PARAM;

    ot_unused(cmd);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    if (arg != TD_NULL) {
        const sys_bind_args *bind_arg = (const sys_bind_args *)arg;
        ret = sys_user_bind(&bind_arg->src_chn, &bind_arg->dest_chn);
    }
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_user_unbind(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = OT_ERR_SYS_ILLEGAL_PARAM;

    ot_unused(cmd);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    if (arg != TD_NULL) {
        const sys_bind_args *bind_arg = (const sys_bind_args *)arg;
        ret = sys_user_unbind(&bind_arg->src_chn, &bind_arg->dest_chn);
    }
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_get_bind_by_dest(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = OT_ERR_SYS_ILLEGAL_PARAM;

    ot_unused(cmd);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    if (arg != TD_NULL) {
        sys_bind_args *bind_arg = (sys_bind_args *)arg;
        ret = sys_get_bind_by_dest(&bind_arg->dest_chn, &bind_arg->src_chn, TD_FALSE);
    }
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_get_bind_by_src(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = OT_ERR_SYS_ILLEGAL_PARAM;

    ot_unused(cmd);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    if (arg != TD_NULL) {
        sys_bind_src_args *bind_src_arg = (sys_bind_src_args *)arg;
        ret = sys_get_bind_by_src(&bind_src_arg->src_chn, &bind_src_arg->dest_chns);
    }
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_set_mem_cfg(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = OT_ERR_SYS_ILLEGAL_PARAM;

    ot_unused(cmd);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    if (arg != TD_NULL) {
        sys_mem_args *mem_arg = (sys_mem_args *)arg;
        ret = sys_set_mem_conf(&mem_arg->mpp_chn, mem_arg->mmz_name);
    }
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_get_mem_cfg(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = OT_ERR_SYS_ILLEGAL_PARAM;

    ot_unused(cmd);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    if (arg != TD_NULL) {
        sys_mem_args *mem_arg = (sys_mem_args *)arg;
        ret = sys_get_mem_conf(&mem_arg->mpp_chn, mem_arg->mmz_name, OT_MAX_MMZ_NAME_LEN);
    }
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_get_kernel_cfg(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = OT_ERR_SYS_ILLEGAL_PARAM;

    ot_unused(cmd);
    ot_unused(private_data);
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    if (arg != TD_NULL) {
        kernel_config *config = (kernel_config *)arg;
        config->hr_timer = g_hr_timer;
        config->rr_mode = g_rr_mode;
        ret = TD_SUCCESS;
    }
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
static td_s32 sys_check_kol_param(const ot_syskol_param *param)
{
    if (g_sys_ctx.state != SYS_STATE_STARTED) {
        sys_err_trace("sys is not init!\n");
        return OT_ERR_SYS_NOT_PERM;
    }

    if (param->capture_mode < OT_SYSKOL_CAPTURE_MODE_NORMAL || param->capture_mode >= OT_SYSKOL_CAPTURE_MODE_BUTT) {
        sys_err_trace("kol capture mode should be in [%u, %u)\n",
            OT_SYSKOL_CAPTURE_MODE_NORMAL, OT_SYSKOL_CAPTURE_MODE_BUTT);
        return OT_ERR_SYS_ILLEGAL_PARAM;
    }

    if (param->sleep_mode < OT_SYSKOL_SLEEP_MODE_NONE || param->sleep_mode >= OT_SYSKOL_SLEEP_MODE_BUTT) {
        sys_err_trace("kol sleep mode should be in [%u, %u)\n", OT_SYSKOL_SLEEP_MODE_NONE, OT_SYSKOL_SLEEP_MODE_BUTT);
        return OT_ERR_SYS_ILLEGAL_PARAM;
    }
    return TD_SUCCESS;
}

static td_s32 sys_set_kol_param(const ot_syskol_param *param)
{
    td_s32 ret;

    ret = sys_check_kol_param(param);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    if (osal_memcmp(&g_syskol_param, param, sizeof(ot_syskol_param)) == 0) {
        return TD_SUCCESS;
    }

    if (param->capture_mode == OT_SYSKOL_CAPTURE_MODE_NORMAL) {
        g_effect_capture_mode = param->capture_mode;
    }
    (td_void)memcpy_s(&g_syskol_param, sizeof(ot_syskol_param), param, sizeof(ot_syskol_param));
#ifndef CONFIG_USER_SPACE
    if (check_func_entry(OT_ID_VI) != TD_TRUE || ckfn_vi_clear_kol_int_num() != TD_TRUE) {
        sys_err_trace("vi is not exist!\n");
        return OT_ERR_SYS_NOT_PERM;
    }
    (td_void)call_vi_clear_kol_int_num();
#endif
    return TD_SUCCESS;
}

static td_s32 sys_query_kol_param(ot_syskol_param *param)
{
    ot_syskol_sleep_mode sleep_mode;

    sys_check_null_ptr_return(param);

    sleep_mode = param->sleep_mode;

    (td_void)memcpy_s(param, sizeof(ot_syskol_param), &g_syskol_param, sizeof(ot_syskol_param));

    /* sleep mode use as input parameter to get effect capture mode when set to non-NONE */
    if (sleep_mode != OT_SYSKOL_SLEEP_MODE_NONE) {
        param->capture_mode = g_effect_capture_mode;
    }
    return TD_SUCCESS;
}

static int sys_ioctl_set_syskol_param(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_syskol_param *param = (ot_syskol_param *)arg;

    ot_unused(cmd);
    ot_unused(private_data);

    sys_check_null_ptr_return(param);

    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    ret = sys_set_kol_param(param);
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_get_syskol_param(unsigned int cmd, void *arg, void *private_data)
{
    ot_syskol_param *param = (ot_syskol_param *)arg;

    ot_unused(cmd);
    ot_unused(private_data);

    sys_check_null_ptr_return(param);

    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);
    (td_void)memcpy_s(param, sizeof(ot_syskol_param), &g_syskol_param, sizeof(ot_syskol_param));
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return TD_SUCCESS;
}

static int sys_check_syskol_sleep_param(td_s32 milli_sec)
{
    if (milli_sec == -1) {
        return TD_SUCCESS;
    }

    if (milli_sec >= 100 && milli_sec <= 5000) { /* [100, 5000]: sleep time range */
        return TD_SUCCESS;
    }
    sys_err_trace("sleep time:%d out of range [100, 5000] and not -1\n", milli_sec);
    return OT_ERR_SYS_ILLEGAL_PARAM;
}

td_s32 syskol_wait_cond_call_back(const td_void *param)
{
    return g_syskol_wakeup;
}

static syskol_sleep_mode sys_get_syskol_sleep_mode(ot_syskol_sleep_mode mode)
{
    switch (mode) {
        case OT_SYSKOL_SLEEP_MODE_NONE:
            return SYSKOL_SLEEP_MODE_NONE;
        case OT_SYSKOL_SLEEP_MODE_LIGHT:
            return SYSKOL_SLEEP_MODE_LIGHT;
        case OT_SYSKOL_SLEEP_MODE_DEEP:
            return SYSKOL_SLEEP_MODE_DEEP;
        case OT_SYSKOL_SLEEP_MODE_USER:
            return SYSKOL_SLEEP_MODE_USER;
        default:
            return SYSKOL_SLEEP_MODE_BUTT;
    }
}

static td_void sys_kol_do_sleep(syskol_sleep_mode sleep_mode, const syskol_sleep_user_param *user_param,
    td_s32 milli_sec)
{
    osal_pm_media_suspend();
    syskol_sleep_suspend(sleep_mode, user_param);
    if (milli_sec != -1) {
        osal_wait_timeout_interruptible(&g_sys_ctx.kol_sleep_wait,
            syskol_wait_cond_call_back, TD_NULL, milli_sec);
    } else {
        osal_wait_interruptible(&g_sys_ctx.kol_sleep_wait, syskol_wait_cond_call_back, TD_NULL);
    }

    syskol_sleep_resume(sleep_mode, user_param);
    osal_pm_media_resume();
}

static int sys_ioctl_syskol_sleep(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret = TD_SUCCESS;
    sys_kol_sleep_args *args = (sys_kol_sleep_args *)arg;
    syskol_sleep_mode sleep_mode;
    syskol_sleep_user_param user_param;

    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);

    if (g_sys_ctx.state != SYS_STATE_STARTED) {
        ret = OT_ERR_SYS_NOT_READY;
        sys_err_trace("sys is not init!!\n");
        goto end;
    }

    ret = sys_check_syskol_sleep_param(args->milli_sec);
    if (ret != TD_SUCCESS) {
        goto end;
    }

    if (g_syskol_is_sleeping == TD_TRUE) {
        sys_err_trace("can not sleep, because it is sleeping now!\n");
        ret = OT_ERR_SYS_ILLEGAL_PARAM;
        goto end;
    }

    g_effect_capture_mode = g_syskol_param.capture_mode;
    args->sleep_mode = g_syskol_param.sleep_mode;
    if (g_syskol_param.sleep_mode == OT_SYSKOL_SLEEP_MODE_DEEP) {
        goto end;
    }
    g_syskol_is_sleeping = TD_TRUE;
    g_syskol_wakeup = TD_FALSE;

    sleep_mode = sys_get_syskol_sleep_mode(g_syskol_param.sleep_mode);
    user_param.cken_mask = g_syskol_param.user_param.cken_mask;
    sys_up_sem(g_sys_ctx.sem);

    sys_kol_do_sleep(sleep_mode, &user_param, args->milli_sec);

    sys_down_sem_return(g_sys_ctx.sem);
    g_syskol_is_sleeping = TD_FALSE;
    sys_up_sem(g_sys_ctx.sem);

    osal_atomic_dec_return(&g_sys_ctx.user_ref);

    return TD_SUCCESS;
end:
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    return ret;
}

static int sys_ioctl_syskol_wakeup(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 count = 10;
    sys_down_sem_return(g_sys_ctx.sem);
    osal_atomic_inc_return(&g_sys_ctx.user_ref);

    if (g_syskol_is_sleeping == TD_FALSE) {
        goto end;
    }
    g_syskol_wakeup = TD_TRUE;

    osal_wait_wakeup(&g_sys_ctx.kol_sleep_wait);
end:
    osal_atomic_dec_return(&g_sys_ctx.user_ref);
    sys_up_sem(g_sys_ctx.sem);
    while (g_syskol_is_sleeping == TD_TRUE && count > 0) {
        /* wait syskol sleep finish */
        osal_msleep(10); /* 10: sleep 10ms */
        count--;
    }
    return TD_SUCCESS;
}
#endif

static osal_ioctl_cmd g_sys_ioctl_cmd_list[] = {
    { SYS_INIT_CTRL, sys_ioctl_user_init },
    { SYS_EXIT_CTRL, sys_ioctl_user_exit },
#ifdef CONFIG_OT_AUDIO_SUPPORT
    { SYS_INIT_AUDIO_CTRL, sys_ioctl_user_audio_init },
    { SYS_EXIT_AUDIO_CTRL, sys_ioctl_user_audio_exit },
#endif

    { SYS_INIT_PTSBASE, sys_ioctl_init_pts_base },
    { SYS_SYNC_PTS, sys_ioctl_sync_pts },
    { SYS_GET_CURPTS, sys_ioctl_get_cur_pts },

    { SYS_BIND_CTRL, sys_ioctl_user_bind },
    { SYS_UNBIND_CTRL, sys_ioctl_user_unbind },
    { SYS_GETBINDBYDEST, sys_ioctl_get_bind_by_dest },
    { SYS_GETBINDBYSRC, sys_ioctl_get_bind_by_src },

    { SYS_MEM_SET_CTRL, sys_ioctl_set_mem_cfg },
    { SYS_MEM_GET_CTRL, sys_ioctl_get_mem_cfg },
    { SYS_GET_KERNELCONFIG, sys_ioctl_get_kernel_cfg },

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
    { SYS_SET_KOL_PARAM, sys_ioctl_set_syskol_param },
    { SYS_GET_KOL_PARAM, sys_ioctl_get_syskol_param },
    { SYS_KOL_SLEEP, sys_ioctl_syskol_sleep },
    { SYS_KOL_WAKEUP, sys_ioctl_syskol_wakeup },
#endif
};

static osal_fileops file_op = {
    .open = open,
    .release = close,
    .mmap = sys_mmap,
    .cmd_list = g_sys_ioctl_cmd_list,
    .cmd_cnt = sizeof(g_sys_ioctl_cmd_list) / sizeof(g_sys_ioctl_cmd_list[0]),
};

static osal_dev *g_sys_device = TD_NULL;

static sys_export_func s_export_funcs = {
    .pfn_sys_get_time_stamp = sys_get_time_stamp,
    .pfn_sys_sync_time_stamp = sys_sync_time_stamp,
    .pfn_sys_get_chip_version = sys_drv_get_chip_version,
    .pfn_sys_drv_ioctrl = sys_drv_drv_ioctrl,

    .pfn_sys_register_sender = sys_bind_register_sender,
    .pfn_sys_unregister_sender = sys_bind_unregister_sender,
    .pfn_sys_register_receiver = sys_bind_register_receiver,
    .pfn_sys_unregister_receiver = sys_bind_unregister_receiver,
    .pfn_sys_send_data = sys_bind_send_data,
    .pfn_sys_reset_data = sys_bind_reset_data,
    .pfn_get_bind_by_src = sys_get_bind_by_src_with_lock,
    .pfn_get_bind_num_by_src = sys_get_bind_num_by_src,
    .pfn_get_bind_by_dest = sys_get_bind_by_dest_inner,
    .pfn_get_mmz_name = sys_get_mmz_name,
    .pfn_sys_get_sched_clock = sys_get_sched_clock,
    .pfn_sys_get_full_chip_id = TD_NULL,
    .pfn_sys_get_chip_id = TD_NULL,
    .pfn_sys_get_efuse_addr = sys_hal_get_efuse_addr,
    .pfn_sys_get_sys_base_addr = sys_hal_get_sys_base_addr,
    .pfn_sys_get_time_zone = TD_NULL,
    .pfn_sys_get_gps_info = TD_NULL,
    .pfn_sys_get_now_string = TD_NULL,

    .pfn_sys_print_proc_title = sys_print_proc_title,

#ifdef CONFIG_OT_TZASC_SUPPORT
    .pfn_sys_get_security_version = sys_drv_get_security_version,
#endif
#ifdef CONFIG_OT_VI_PTS
    .pfn_sys_get_vi_time_stamp = TD_NULL,
#endif
    .pfn_sys_get_vi_vpss_mode = TD_NULL,
    .pfn_sys_get_mipirx_ext_cfg = TD_NULL,
#ifdef CONFIG_OT_SYS_KOL_SUPPORT
    .pfn_sys_query_kol_param = sys_query_kol_param,
#endif
};

td_s32 sys_do_init(td_void *arg)
{
    /*
     * 各模块改成mod加载时进行pfn_init操作，如果在sys_do_init进行sys_bind_init
     * 操作会清除掉mod加载时注册的bind关系；
     * 改成: mod_init时做一次初始化，后续根据pfn_init, pfn_exit进行绑定关系的维护
     */
    ot_unused(arg);
    return TD_SUCCESS;
}

td_void sys_do_exit(td_void)
{
    sys_debug_trace("sys mod exit ok!\n");
}

static td_void sys_query_state(mod_state *state)
{
    if (osal_atomic_read(&g_sys_ctx.user_ref) == 0) {
        *state = MOD_STATE_FREE;
    } else {
        *state = MOD_STATE_BUSY;
    }
}

static td_void sys_notify(mod_notice_id notice)
{
    ot_unused(notice);
}

static td_u32 sys_get_ver_magic(td_void)
{
    return VERSION_MAGIC;
}

static umap_module s_module = {
    .mod_id = OT_ID_SYS,
    .mod_name = "sys",

    .pfn_init = sys_do_init,
    .pfn_exit = sys_do_exit,
    .pfn_query_state = sys_query_state,
    .pfn_notify = sys_notify,
    .pfn_ver_checker = sys_get_ver_magic,

    .export_funcs = &s_export_funcs,
    .data = TD_NULL,
};

static td_s32 sys_lock_init(td_void)
{
    if (osal_spin_lock_init(&g_sys_spin_lock) < 0) {
        return TD_FAILURE;
    }

    osal_atomic_set(&g_sys_ctx.user_ref, 0);

    if (osal_sem_init(&g_sys_ctx.sem, 1) < 0) {
        osal_spin_lock_destroy(&g_sys_spin_lock);
        return TD_FAILURE;
    }

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
    if (osal_wait_init(&g_sys_ctx.kol_sleep_wait) < 0) {
        osal_sem_destroy(&g_sys_ctx.sem);
        osal_spin_lock_destroy(&g_sys_spin_lock);
        return TD_FAILURE;
    }
#endif

    return TD_SUCCESS;
}

static td_void sys_lock_destory(td_void)
{
#ifdef CONFIG_OT_SYS_KOL_SUPPORT
    osal_wait_destroy(&g_sys_ctx.kol_sleep_wait);
#endif
    osal_sem_destroy(&g_sys_ctx.sem);
    osal_spin_lock_destroy(&g_sys_spin_lock);
}

static inline td_void sys_device_deinit(td_void)
{
    osal_dev_unregister(g_sys_device);
    osal_dev_destroy(g_sys_device);
    g_sys_device = TD_NULL;
}

static td_s32 sys_device_init(td_void)
{
    /* 创建设备 */
    g_sys_device = osal_dev_create(UMAP_DEVNAME_SYSCTL);
    if (g_sys_device == TD_NULL) {
        sys_err_trace("SYS createdev failed!\n");
        return TD_FAILURE;
    }
    g_sys_device->fops = &file_op;
    g_sys_device->minor = UMAP_SYS_MINOR_BASE;
    if (osal_dev_register(g_sys_device)) {
        sys_err_trace("register system device failed!\n");
        osal_dev_destroy(g_sys_device);
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_void sys_do_mpp_deinit(td_void)
{
    sys_bind_exit();
    sys_bind_mod_exit();
    sys_drv_exit();
    sys_exit_mem_conf();
}

static td_s32 sys_do_mpp_init(td_void)
{
    if (sys_init_mem_conf() != TD_SUCCESS) {
        sys_err_trace("sys_init_mem_conf failed!\n");
        return TD_FAILURE;
    }

    if (sys_drv_init()) {
        sys_err_trace("sys_drv_init failed!\n");
        goto mem_exit;
    }

    if (sys_bind_mod_init() != TD_SUCCESS) {
        sys_err_trace("sys_bind_mod_init failed!\n");
        goto drv_exit;
    }

    sys_bind_init();
    sys_time_zone_init();
    sys_time_stamp_init();

    return TD_SUCCESS;

drv_exit:
    sys_drv_exit();
mem_exit:
    sys_exit_mem_conf();

    return TD_FAILURE;
}

static td_void sys_ctx_init(td_void)
{
    g_sys_ctx.state = SYS_STATE_STOPPED;
    g_sys_ctx.audio_state = SYS_STATE_STOPPED;
    g_sys_ctx.sys_cfg.align = OT_DEFAULT_ALIGN;
}

td_s32 sys_do_mod_init(td_void)
{
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_proc_entry *proc = TD_NULL;
    const td_char *name = PROC_ENTRY_SYS;
#endif
    if (sys_lock_init() != TD_SUCCESS) {
        sys_err_trace("SYS lock init failed!\n");
        return TD_FAILURE;
        return TD_FAILURE;
    }

    g_conf = TD_FALSE;
    sys_ctx_init();

    if (sys_device_init()) {
        goto lock_destroy;
    }

    if (cmpi_register_module(&s_module)) {
        sys_err_trace("register mod failed!\n");
        goto dev_deinit;
    }

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    proc = osal_create_proc_entry(name, TD_NULL);
    if (proc == TD_NULL) {
        sys_err_trace("create proc failed!\n");
        goto mod_unregister;
    }
    proc->read = sys_proc_show;
#endif

    if (sys_do_mpp_init() != TD_SUCCESS) {
        goto proc_remove;
    }

    OT_PRINT("load sys.ko ....OK!\n");
    return TD_SUCCESS;

proc_remove:
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(name, TD_NULL);
mod_unregister:
#endif
    cmpi_unregister_module(OT_ID_SYS);
dev_deinit:
    sys_device_deinit();
lock_destroy:
    sys_lock_destory();
    OT_PRINT("load sys.ko ....FAILURE!\n");
    return TD_FAILURE;
}

td_void sys_do_mod_exit(td_void)
{
    sys_do_mpp_deinit();

    if (g_sys_ctx.state != SYS_STATE_STOPPED || g_sys_ctx.audio_state != SYS_STATE_STOPPED) {
        OT_PRINT("sys_status is %s, audio_status is %s!",
            g_sys_state_string[g_sys_ctx.state], g_sys_state_string[g_sys_ctx.audio_state]);
    }

    cmpi_unregister_module(OT_ID_SYS);
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(PROC_ENTRY_SYS, TD_NULL);
#endif
    sys_device_deinit();
    sys_lock_destory();
    OT_PRINT("unload sys.ko ....OK!\n");
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
