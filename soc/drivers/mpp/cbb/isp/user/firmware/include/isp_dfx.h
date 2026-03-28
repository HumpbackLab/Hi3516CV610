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

#ifndef ISP_DFX_H
#define ISP_DFX_H

#include "isp_main.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

td_void isp_dfx_get_lock_time(isp_usr_ctx *isp_ctx);
td_void isp_dfx_get_unlock_time(isp_usr_ctx *isp_ctx);
td_void isp_dfx_get_run_begin_time(isp_usr_ctx *isp_ctx);
td_void isp_dfx_get_run_end_time(isp_usr_ctx *isp_ctx);
td_void isp_dfx_update_frame_edge_info(isp_usr_ctx *isp_ctx, isp_frame_edge_info *frame_edge_info);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif
