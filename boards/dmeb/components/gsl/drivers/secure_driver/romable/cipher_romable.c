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
#include "cipher_romable.h"
#include "cipher_romable_inner.h"
#include "drv_hash.h"
#include "hal_trng.h"
#include "hal_hash.h"

#include "crypto_drv_common.h"
#include "crypto_pke_common.h"

int32_t gsl_drv_cipher_init(void)
{
#if defined(CONFIG_SYMC_ROMABLE_API_SUPPORT)
    inner_symc_romable_init();
#endif
    drv_cipher_hash_init();
    crypto_curve_param_init();
    return CRYPTO_SUCCESS;
}

int32_t gsl_drv_cipher_deinit(void)
{
#if defined(CONFIG_SYMC_ROMABLE_API_SUPPORT)
    inner_symc_romable_deinit();
#endif
    drv_cipher_hash_deinit();
    return CRYPTO_SUCCESS;
}

int32_t gsl_drv_cipher_func_register(const ext_drv_func *func)
{
    return crypto_drv_func_register(
        (const crypto_romable_drv_func *)func
    );
}
