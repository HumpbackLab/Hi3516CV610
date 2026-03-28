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

#ifndef SYS_DRV_H
#define SYS_DRV_H

#include "ot_osal.h"

#include "ot_common_sys.h"
#include "ot_common_sys_inner.h"

#include "sys_ext.h"
#include "mkp_sys.h"

#ifdef __cplusplus
extern "C" {
#endif

td_s32 sys_drv_init(td_void);
td_s32 sys_drv_exit(td_void);

td_void sys_drv_fmu_init(td_void);
td_void sys_drv_fmu_exit(td_void);

td_s32 sys_drv_set_align(td_u32 align);

td_u32 sys_drv_get_chip_version(td_void);

td_s32 sys_drv_drv_ioctrl(const ot_mpp_chn *mpp_chn, sys_func func_id, td_void *io_args);

td_s32 sys_drv_get_custom_code(td_u32 *custom_code);

td_bool sys_drv_is_tee_enable_otp(td_void);

td_void sys_drv_get_cmp_cfg(const td_void *video_frame, const td_void *y_cmp_cfg, const td_void *c_cmp_cfg,
    const td_void *cmp_mode_ex_param);

td_void sys_drv_vi_vpss_mode_init(td_void);

td_s32 sys_drv_update_vi_vpss_mode(td_void);

td_s32 sys_drv_set_fmu_attr(ot_fmu_id id, const ot_fmu_attr *attr);
td_s32 sys_drv_get_fmu_attr(ot_fmu_id id, ot_fmu_attr *attr);
td_s32 sys_drv_get_fmu_page_num(ot_fmu_id id, td_u32 *page_num);

#ifdef CONFIG_OT_SYS_3DNR_POS_SET_SUPPORT
td_s32 sys_drv_set_3dnr_pos(ot_3dnr_pos_type pos);
ot_3dnr_pos_type sys_drv_get_3dnr_pos(td_void);
td_void sys_drv_init_3dnr_pos(td_void);
#endif

#ifdef CONFIG_OT_SYS_VPSS_VENC_WRAP_SUPPORT
td_s32 sys_drv_get_vpss_venc_wrap_buf_line(ot_vpss_venc_wrap_param *wrap_param, td_u32 *buf_line);
#endif

#ifdef CONFIG_OT_SYS_VI_WRAP_SUPPORT
td_s32 sys_drv_get_vi_wrap_buf_line(ot_vi_wrap_in_param *in_param, ot_vi_wrap_out_param *out_param);
#endif

td_bool sys_drv_is_support_tuning_connect(td_void);

#ifdef CONFIG_OT_TZASC_SUPPORT
td_s32 sys_drv_get_security_version(sys_security_version *version);
#endif

td_u64 sys_drv_get_local_pts(td_void);
#ifdef __cplusplus
}
#endif

#endif /* end of #ifndef SYS_DRV_H */
