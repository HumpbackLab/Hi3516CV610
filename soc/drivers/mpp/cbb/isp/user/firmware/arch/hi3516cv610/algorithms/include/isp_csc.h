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
#ifndef ISP_CSC_H
#define ISP_CSC_H

#include "ot_type.h"
#include "ot_common_isp.h"
#include "mkp_isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

typedef struct {
    td_bool update;
    ot_isp_csc_attr mpi_cfg;
} isp_csc;

td_void isp_csc_read_ext_regs(ot_vi_pipe vi_pipe, isp_csc *csc);
td_void isp_csc_param_init(ot_vi_pipe vi_pipe, isp_reg_cfg *reg_cfg);
td_s32  isp_csc_reg_update(ot_vi_pipe vi_pipe, isp_reg_cfg *reg_cfg, isp_csc *csc);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif
