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


#ifndef ISP_STATS_H
#define ISP_STATS_H

#include "ot_type.h"
#include "ot_common.h"
#include "mkp_isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

td_s32  isp_drv_fe_stats_buf_busy_put(ot_vi_pipe vi_pipe);
td_s32  isp_drv_stats_buf_busy_put(ot_vi_pipe vi_pipe);
td_void isp_drv_stats_be_end_read(ot_vi_pipe vi_pipe);
td_void isp_drv_stats_be_af_offline_end_int_read(ot_vi_pipe vi_pipe);

td_s32 isp_drv_stats_buf_init(ot_vi_pipe vi_pipe, td_phys_addr_t *point_phy_addr);
td_s32 isp_drv_stats_buf_exit(ot_vi_pipe vi_pipe);
td_s32 isp_drv_stats_buf_user_get(ot_vi_pipe vi_pipe, isp_stat_info *stat);
td_s32 isp_drv_stats_buf_user_put(ot_vi_pipe vi_pipe, isp_stat_info *stat_info);
td_s32 isp_drv_stats_query_active(ot_vi_pipe vi_pipe, isp_stat_info *stat_info);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif

