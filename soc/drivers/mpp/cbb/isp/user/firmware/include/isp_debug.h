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

#ifndef ISP_DEBUG_H
#define ISP_DEBUG_H

#include <stdio.h>
#include "ot_type.h"
#include "ot_errno.h"
#include "ot_common_isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

typedef struct {
    td_bool debug_en;
    td_phys_addr_t  phy_addr;
    td_u32  depth;

    td_u32  size;
    ot_isp_debug_attr   *dbg_attr;
    ot_isp_debug_status *dbg_status;
} isp_dbg_ctrl;

td_s32 isp_dbg_reg_set(ot_vi_pipe vi_pipe, const ot_isp_debug_info *dbg_info);
td_s32 isp_dbg_reg_get(ot_vi_pipe vi_pipe, ot_isp_debug_info *dbg_info);

td_s32 isp_blc_dbg_set(ot_vi_pipe vi_pipe, const ot_isp_debug_info *dbg_info);
td_s32 isp_blc_dbg_get(ot_vi_pipe vi_pipe, ot_isp_debug_info *dbg_info);
td_s32 isp_blc_dbg_run_bgn(isp_dbg_ctrl *dbg, td_u32 frm_cnt);
td_s32 isp_blc_dbg_run_end(ot_vi_pipe vi_pipe, isp_dbg_ctrl *dbg, td_u32 frm_cnt);
td_s32 isp_blc_dbg_exit(ot_vi_pipe vi_pipe, isp_dbg_ctrl *dbg);

td_s32 isp_ae_dbg_set(ot_vi_pipe vi_pipe, ot_isp_debug_info *dbg_info);
td_s32 isp_awb_dbg_set(ot_vi_pipe vi_pipe, ot_isp_debug_info *dbg_info);
td_s32 isp_dehaze_dbg_set(ot_vi_pipe vi_pipe, ot_isp_debug_info *dbg_info);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
#endif

