/*
 * Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include "kapi_trng.h"
#include "kapi_inner.h"

#include "drv_trng.h"
#include "crypto_drv_common.h"

#define TRNG_COMPAT_ERRNO(err_code)     KAPI_COMPAT_ERRNO(ERROR_MODULE_TRNG, err_code)

crypto_mutex g_trng_mutex;

#define kapi_trng_mutex_lock() do {          \
    crypto_mutex_lock(&g_trng_mutex);            \
} while (0)

#define kapi_trng_mutex_unlock() do {        \
    crypto_mutex_unlock(&g_trng_mutex);          \
} while (0)

td_s32 kapi_cipher_trng_env_init(td_void)
{
    td_s32 ret = TD_SUCCESS;

    ret = drv_cipher_trng_init();
    if (ret != TD_SUCCESS) {
        crypto_log_err("drv_cipher_trng_init failed, ret is 0x%x\n", ret);
        return ret;
    }

    ret = crypto_mutex_init(&g_trng_mutex);
    if (ret != TD_SUCCESS) {
        crypto_log_err("crypto_mutex_init failed\n");
        goto error_trng_deinit;
    }

error_trng_deinit:
    return ret;
}

td_s32 kapi_cipher_trng_env_deinit(td_void)
{
    crypto_mutex_destroy(&g_trng_mutex);
    drv_cipher_trng_deinit();
    return TD_SUCCESS;
}

td_void inner_kapi_trng_lock(td_void)
{
    kapi_trng_mutex_lock();
}

td_void inner_kapi_trng_unlock(td_void)
{
    kapi_trng_mutex_unlock();
}

td_s32 kapi_cipher_trng_get_random(td_u32 *randnum)
{
    td_s32 ret = TD_FAILURE;
    crypto_chk_return(crypto_is_drv_init() != TD_TRUE, TRNG_COMPAT_ERRNO(ERROR_NOT_INIT),
                      "crypto driver not initialized\n");
    crypto_chk_return(randnum == TD_NULL, TRNG_COMPAT_ERRNO(ERROR_PARAM_IS_NULL), "randnum is NULL\n");
    inner_kapi_trng_lock();
    ret = drv_cipher_trng_get_random(randnum);
    inner_kapi_trng_unlock();
    return ret;
}
CRYPTO_EXPORT_SYMBOL(kapi_cipher_trng_get_random);

td_s32 kapi_cipher_trng_get_multi_random(td_u32 size, td_u8 *randnum)
{
    td_s32 ret = TD_FAILURE;
    crypto_chk_return(crypto_is_drv_init() != TD_TRUE, TRNG_COMPAT_ERRNO(ERROR_NOT_INIT),
                      "crypto driver not initialized\n");
    crypto_chk_return(randnum == TD_NULL, TRNG_COMPAT_ERRNO(ERROR_PARAM_IS_NULL), "randnum is NULL\n");
    inner_kapi_trng_lock();
    ret = drv_cipher_trng_get_multi_random(size, randnum);
    inner_kapi_trng_unlock();
    return ret;
}
CRYPTO_EXPORT_SYMBOL(kapi_cipher_trng_get_multi_random);
