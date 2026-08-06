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

#ifndef ISP_MEM_SHARE_H
#define ISP_MEM_SHARE_H

#include "ot_type.h"
#include "ot_common.h"


#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

td_s32 isp_drv_mem_share_owner(ot_vi_pipe vi_pipe);
td_s32 isp_drv_mem_share_pid(ot_vi_pipe vi_pipe, td_s32 pid);
td_s32 isp_drv_mem_unshare_pid(ot_vi_pipe vi_pipe, td_s32 pid);
td_s32 isp_drv_mem_share_all(ot_vi_pipe vi_pipe);
td_s32 isp_drv_mem_unshare_all(ot_vi_pipe vi_pipe);
td_s32 isp_drv_mem_verify_pid(ot_vi_pipe vi_pipe, td_s32 pid);
td_s32 isp_drv_mem_share_exit(ot_vi_pipe vi_pipe);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* ISP_MEM_SHARE_H */

