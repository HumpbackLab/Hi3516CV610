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
#ifndef CRYPTO_PKE_COMMON_H
#define CRYPTO_PKE_COMMON_H

#include "crypto_pke_struct.h"
#include "crypto_drv_common.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

td_void hal_pke_alg_init_ecc_param(const pke_default_parameters *ecc_params, uint32_t ecc_num);

const drv_pke_ecc_curve *get_ecc_curve(drv_pke_ecc_curve_type curve_type);

const pke_ecc_init_param *get_ecc_init_param(drv_pke_ecc_curve_type curve_type);

int get_ecc_param(drv_pke_ecc_curve_type curve_type,
    const drv_pke_ecc_curve **ecc_curve, const pke_ecc_init_param **ecc_init_param);

td_void crypto_curve_param_init(td_void);

td_void crypto_curve_param_deinit(td_void);

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif
