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
#if defined(CONFIG_HASH_HARDEN_INTERFACE_SUPPORT)
#include "hash_harden_impl.h"
#include "uapi_hash.h"

int mbedtls_alt_hash_start_adapt(mbedtls_alt_hash_clone_ctx *clone_ctx, mbedtls_alt_hash_type hash_type)
{
    return unify_uapi_cipher_hash_start_impl((crypto_hash_clone_ctx *)clone_ctx, (crypto_hash_type)hash_type);
}

int mbedtls_alt_hash_update_adapt(mbedtls_alt_hash_clone_ctx *clone_ctx,
    const unsigned char *data, unsigned int data_len)
{
    return unify_uapi_cipher_hash_update_impl((crypto_hash_clone_ctx *)clone_ctx, (const td_u8 *)data, data_len);
}

int mbedtls_alt_hash_finish_adapt(mbedtls_alt_hash_clone_ctx *clone_ctx, unsigned char *out, unsigned int *out_len)
{
    return unify_uapi_cipher_hash_finish_impl((crypto_hash_clone_ctx *)clone_ctx, (td_u8 *)out, (td_u32 *)out_len);
}
#endif
