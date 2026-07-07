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
#ifndef SDK_MODULE_PARAM
#define SDK_MODULE_PARAM

#include "ot_type.h"
#include "ot_defines.h"

#ifdef __cplusplus
extern "C" {
#endif

#define VB_FORCE_RELEASE_DISABLED   0
#define VB_FORCE_RELEASE_ENABLED    1

typedef struct ot_vgs_module_params {
    td_u32 max_vgs_job;
    td_u32 max_vgs_task;
    td_u32 max_vgs_node;
    td_u32 max_vgs_ver_split_handle;
} vgs_module_params_s;

typedef struct ot_svp_npu_module_params_s {
    td_u32 prof_buf_size;
    td_u16 max_stream_num;
    td_u16 max_task_node_num;
    td_u16 max_event_num;
    td_u8 power_save_en;
    td_u8 ops_sel;
} svp_npu_module_params_s;

typedef struct ot_ive_module_params_s {
    td_u16 mod_node_num;
    td_u8 power_save_en;
} ive_module_params_s;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SDK_MODULE_PARAM */
