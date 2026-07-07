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

#include "kapi_inner.h"

#include "crypto_drv_common.h"

td_s32 kapi_env_init(td_void)
{
    td_s32 ret;
    /* KAPI Init. */
    ret = kapi_cipher_hash_env_init();
    crypto_chk_return(ret != TD_SUCCESS, ret, "kapi_cipher_hash_env_init failed, ret is 0x%x.\n", ret);

    ret = kapi_cipher_trng_env_init();
    crypto_chk_goto(ret != TD_SUCCESS, error_kapi_hash_env_deinit,
        "kapi_cipher_trng_env_init failed, ret is 0x%x.\n", ret);

    ret = kapi_cipher_symc_env_init();
    crypto_chk_goto(ret != TD_SUCCESS, error_kapi_trng_env_deinit,
        "kapi_cipher_symc_env_init failed, ret is 0x%x.\n", ret);

    ret = kapi_cipher_pke_env_init();
    crypto_chk_goto(ret != TD_SUCCESS, error_kapi_symc_env_deinit,
        "kapi_cipher_pke_env_init failed, ret is 0x%x.\n", ret);

    return ret;
error_kapi_symc_env_deinit:
    kapi_cipher_symc_env_deinit();
error_kapi_trng_env_deinit:
    kapi_cipher_trng_env_deinit();
error_kapi_hash_env_deinit:
    kapi_cipher_hash_env_deinit();
    return ret;
}

td_void kapi_env_deinit(td_void)
{
    kapi_cipher_pke_env_deinit();
    kapi_cipher_symc_env_deinit();
    kapi_cipher_trng_env_deinit();
    kapi_cipher_hash_env_deinit();
}
