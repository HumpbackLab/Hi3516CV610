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

#ifndef ISP_DEFAULTS_H
#define ISP_DEFAULTS_H

#include "isp_main.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

/* ext register default value */
td_void isp_ext_regs_default(ot_vi_pipe vi_pipe);

/* initialize ext register */
td_void isp_ext_regs_initialize(ot_vi_pipe vi_pipe);

/* isp register default value */
td_void isp_regs_default(ot_vi_pipe vi_pipe);

/* initialize isp register */
td_void isp_regs_initialize(ot_vi_pipe vi_pipe);

/* this function initialises an instance of isp_usr_ctx */
td_void isp_global_initialize(ot_vi_pipe vi_pipe, isp_usr_ctx *isp_ctx);

td_void isp_dng_ext_regs_initialize(ot_vi_pipe vi_pipe, ot_isp_dng_color_param *dng_color_param);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* ISP_DEFAULTS_H */
