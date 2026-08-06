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

#ifndef ISP_WRAP_H
#define ISP_WRAP_H

#include "ot_common.h"
#include "ot_common_isp.h"
#include "ot_common_sys.h"
#include "isp.h"
#include "isp_drv_define.h"
#ifdef CONFIG_OT_SYS_KOL_SUPPORT
#include "ot_common_syskol.h"
#endif

td_void isp_drv_kol_get_delay_max(ot_vi_pipe vi_pipe, td_u8 *delay_max);
td_void isp_drv_dist_get_target_cfg_num(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx, td_u32 *target_cfg_num);
td_void isp_drv_dist_get_sync_index(const isp_drv_ctx *drv_ctx, td_u8 *index);

td_void isp_slave_wrap_update_fps_status(ot_vi_pipe phy_pipe, td_u32 vicap_int_status);
td_void isp_drv_cfg_vs_slave(ot_vi_pipe vi_pipe, td_u32 slave_dev, isp_sync_cfg_buf_node *cfg_node);

td_void isp_drv_reset_wrap_dist_ctx(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx);
td_void isp_drv_dist_trans_int_process(ot_vi_pipe phy_pipe, ot_vi_pipe *vi_pipe, isp_drv_ctx **drv_ctx);
td_void isp_dist_trans_ctx(ot_vi_pipe phy_pipe, td_u32 vicap_int_status, isp_drv_ctx **drv_ctx);
td_void isp_dist_clear_int(ot_vi_pipe phy_pipe, td_u32 vicap_int_status);
td_void isp_drv_dist_trans_pipe(ot_vi_pipe *pipe);
td_s32 isp_drv_dist_switch_sns_config_sensor(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx, td_u8 cfg_node_idx,
    td_u32 update_pos, isp_sync_cfg_buf_node *cur_node, td_u8 stay_cnt);

td_void isp_drv_slave_standby_sensor(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx);
td_void isp_drv_slave_restart_sensor(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx, td_u32 isp_int_status);

osal_pmops* isp_drv_get_pm_ops(td_void);
#endif
