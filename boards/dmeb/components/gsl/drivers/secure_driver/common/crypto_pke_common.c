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
#include "crypto_pke_common.h"

static const pke_default_parameters *g_ecc_params;
static td_u32 g_ecc_num = 0;

td_void hal_pke_alg_init_ecc_param(const pke_default_parameters *ecc_params, uint32_t ecc_num)
{
    g_ecc_params = ecc_params;
    g_ecc_num = ecc_num;
}

int get_ecc_param(drv_pke_ecc_curve_type curve_type,
    const drv_pke_ecc_curve **ecc_curve, const pke_ecc_init_param **ecc_init_param)
{
    uint32_t i;
    const pke_default_parameters *param = NULL;
    if (g_ecc_params == NULL) {
        crypto_log_err("call drv_cipher_pke_init_ecc_param first!\n");
        return CRYPTO_FAILURE;
    }

    crypto_chk_return(ecc_curve == NULL, CRYPTO_FAILURE, "ecc_curve is NULL\n");
    crypto_chk_return(ecc_init_param == NULL, CRYPTO_FAILURE, "ecc_init_param is NULL\n");

    for (i = 0; i < g_ecc_num; i++) {
        param = &g_ecc_params[i];
        if (param->curve_param == NULL) {
            continue;
        }
        if (param->curve_param->ecc_type == curve_type) {
            *ecc_curve = param->curve_param;
            *ecc_init_param = param->default_param;
            return CRYPTO_SUCCESS;
        }
    }

    *ecc_curve = NULL;
    *ecc_init_param = NULL;
    crypto_log_err("curve_type 0x%x not register!\n", curve_type);
    return DRV_COMPAT_ERRNO(ERROR_MODULE_PKE, ERROR_UNSUPPORT);
}
