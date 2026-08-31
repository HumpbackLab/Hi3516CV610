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

#include "sys_drv.h"

#include "securec.h"

#include "ot_osal.h"
#include "ot_common.h"
#include "valg_plat.h"
#include "mm_ext.h"
#include "sys_ext.h"
#include "sys_hal.h"
#if (defined(CONFIG_AMP) && defined(CONFIG_LITEOS_OS)) || defined(CONFIG_SMP)
#include "sys_ctrl.h"
#endif

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* end of #ifdef __cplusplus */

/*
 * ot_defines.h中#define OT_DEFAULT_ALIGN 32行压缩和段压缩的stride需要32_bytes对齐，
 * 不压缩时16对齐即可。为了统一，都使用32_bytes对齐
 */
#define PHASE      32
#define COEFF_BUTT (PHASE / 2 + 1)

#define SYS_FMU_BUF_NAME_MAX_LEN 32
#define SYS_FMU_DEFAULT_PAGE_SIZE 0x8000

/* 模块优先级配置 */
#define OFFLINE_PRI_VICAP_R 0x7
#define OFFLINE_PRI_VICAP_W 0x7
#define ONLINE_PRI_VICAP_R  0x7
#define ONLINE_PRI_VICAP_W  0x6

#define OFFLINE_PRI_VIPROC_R 0x7
#define OFFLINE_PRI_VIPROC_W 0x6
#define ONLINE_PRI_VIPROC_R  0x7
#define ONLINE_PRI_VIPROC_W  0x6

#define SYS_DCI_ADJ_COEF_NUM 33
#define SYS_DCI_DIV_LUT_NUM  64

#ifndef arry_size
#define arry_size(x) ((sizeof(x)) / sizeof((x)[0]))
#endif

td_u32 sys_drv_get_chip_version(td_void)
{
    return 0;
}

static td_s32 sys_drv_set_aio_clk_sel(const ot_mpp_chn *mpp_chn, td_void *io_args)
{
    td_u32 *clk_sel = (td_u32 *)io_args;
    sys_hal_set_aio_clk_sel(*clk_sel);
    return TD_SUCCESS;
}

static td_s32 sys_drv_get_aio_clk_sel(const ot_mpp_chn *mpp_chn, td_void *io_args)
{
    td_u32 *clk_sel = (td_u32 *)io_args;
    sys_hal_get_aio_clk_sel(clk_sel);
    return TD_SUCCESS;
}

static td_s32 sys_drv_aio_reset_sel(const ot_mpp_chn *mpp_chn, td_void *io_args)
{
    td_bool *reset = (td_bool *)io_args;
    sys_hal_aio_reset_sel(*reset);
    return TD_SUCCESS;
}

#ifdef CONFIG_SYS_CLK_CTRL_SUPPORT
static td_s32 sys_drv_aio_clk_en(const ot_mpp_chn *mpp_chn, td_void *io_args)
{
    td_bool *clk_en = (td_bool *)io_args;
    sys_hal_aio_clk_en(*clk_en);
    return TD_SUCCESS;
}
#endif

#ifdef CONFIG_SYS_CLK_CTRL_SUPPORT
static td_s32 sys_drv_acodec_apb_clk_en(const ot_mpp_chn *mpp_chn, td_void *io_args)
{
    td_bool *clk_en = (td_bool *)io_args;
    sys_hal_acodec_apb_clk_en(*clk_en);
    return TD_SUCCESS;
}
#endif

static td_s32 sys_drv_acodec_reset_sel(const ot_mpp_chn *mpp_chn, td_void *io_args)
{
    td_bool *reset = (td_bool *)io_args;
    sys_hal_acodec_reset_sel(*reset);
    return TD_SUCCESS;
}

#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
static td_s32 sys_drv_dmic_reset_sel(const ot_mpp_chn *mpp_chn, td_void *io_args)
{
    td_bool *reset = (td_bool *)io_args;
    sys_hal_dmic_reset_sel(*reset);
    return TD_SUCCESS;
}

#ifdef CONFIG_SYS_CLK_CTRL_SUPPORT
static td_s32 sys_drv_dmic_clk_en(const ot_mpp_chn *mpp_chn, td_void *io_args)
{
    td_bool *clk_en = (td_bool *)io_args;
    sys_hal_dmic_clk_en(*clk_en);
    return TD_SUCCESS;
}
#endif
#endif

typedef struct {
    sys_func func_id;
    td_s32 (*func)(const ot_mpp_chn *mpp_chn, td_void *io_args);
} sys_drv_ioctl_info;

sys_drv_ioctl_info g_sys_drv_ioctl_info[] = {
#ifdef CONFIG_SYS_CLK_CTRL_SUPPORT
    {SYS_AIO_CLK_EN, sys_drv_aio_clk_en},
    {SYS_ACODEC_APB_CLK_EN, sys_drv_acodec_apb_clk_en},
#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
    {SYS_DMIC_CLK_EN, sys_drv_dmic_clk_en},
#endif
#endif
    {SYS_SET_AIO_CLK_SEL, sys_drv_set_aio_clk_sel},
    {SYS_GET_AIO_CLK_SEL, sys_drv_get_aio_clk_sel},
    {SYS_AIO_RESET_SEL, sys_drv_aio_reset_sel},
    {SYS_ACODEC_RESET_SEL, sys_drv_acodec_reset_sel},
#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
    {SYS_DMIC_RESET_SEL, sys_drv_dmic_reset_sel},
#endif
};
static td_s32 g_sys_drv_ioctl_map[SYS_BUTT] = { 0 };

static td_void sys_drv_init_ioctl_info(td_void)
{
    td_s32 i;
    sys_func fun_id;
    td_s32 cmd_num;

    /* -1: 初始化为非法值 */
    (td_void)memset_s(g_sys_drv_ioctl_map, sizeof(g_sys_drv_ioctl_map), -1, sizeof(g_sys_drv_ioctl_map));
    cmd_num = sizeof(g_sys_drv_ioctl_info) / sizeof(g_sys_drv_ioctl_info[0]); /* 0: 存在对外接口，全局数组不会为空 */
    for (i = 0; i < cmd_num; i++) {
        fun_id = g_sys_drv_ioctl_info[i].func_id;
        if (fun_id >= SYS_BUTT) {
            continue;
        }
        g_sys_drv_ioctl_map[fun_id] = i;
    }
}

td_s32 sys_drv_drv_ioctrl(const ot_mpp_chn *mpp_chn, sys_func func_id, td_void *io_args)
{
    td_s32 index;

    sys_check_null_ptr_return(mpp_chn);
    sys_check_null_ptr_return(io_args);

    if (func_id >= SYS_BUTT) {
        sys_err_trace("invalid sys ioctl cmd %u!\n", func_id);
        return TD_FAILURE;
    }

    index = g_sys_drv_ioctl_map[func_id];
    if (index == -1) {
        sys_err_trace("invalid sys ioctl cmd %u!\n", func_id);
        return TD_FAILURE;
    }
    return g_sys_drv_ioctl_info[index].func(mpp_chn, io_args);
}

td_bool sys_drv_is_support_tuning_connect(td_void)
{
    return TD_TRUE;
}

#ifdef CONFIG_OT_TZASC_SUPPORT
td_s32 sys_drv_get_security_version(sys_security_version *version)
{
    *version = NON_TEE_VERSION;

    return TD_SUCCESS;
}
#endif

td_u64 sys_drv_get_local_pts(td_void)
{
    td_u64 sys_cnt = sys_hal_get_local_sys_cnt();

    return osal_div_u64(sys_cnt, 24); /* 24MHz时钟 */
}

td_s32 sys_drv_init(td_void)
{
    if (sys_hal_init() != 0) {
        return -1;
    }
    sys_drv_init_ioctl_info();
    return 0;
}

td_s32 sys_drv_exit(td_void)
{
    sys_hal_exit();
    return TD_SUCCESS;
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* end of #ifdef __cplusplus */
