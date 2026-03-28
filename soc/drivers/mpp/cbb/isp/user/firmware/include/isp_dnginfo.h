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

#ifndef ISP_DNGINFO_H
#define ISP_DNGINFO_H

#include "ot_common_isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

typedef struct {
    ot_isp_dng_image_static_info *isp_dng;
} isp_dng_info_ctrl;

typedef struct {
    td_double a_color_matrix[OT_ISP_CCM_MATRIX_NUM];
    td_double d50_color_matrix[OT_ISP_CCM_MATRIX_NUM];
    td_double a_forward_matrix[OT_ISP_CCM_MATRIX_NUM];
    td_double d50_forward_matrix[OT_ISP_CCM_MATRIX_NUM];
} dng_matrix;

td_s32 isp_update_dng_image_dynamic_info(ot_vi_pipe vi_pipe);

td_s32 isp_dng_info_init(ot_vi_pipe vi_pipe);
td_void isp_dng_info_exit(ot_vi_pipe vi_pipe);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif
