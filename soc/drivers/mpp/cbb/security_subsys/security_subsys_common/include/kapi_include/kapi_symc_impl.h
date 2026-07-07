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

#ifndef KAPI_SYMC_IMPL_H
#define KAPI_SYMC_IMPL_H
#include "crypto_symc_struct.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

td_s32 kapi_cipher_symc_crypt_impl(crypto_symc_ctrl_t *symc_ctrl, const crypto_buf_attr *src_buf,
    const crypto_buf_attr *dst_buf, td_u32 data_len, td_handle keyslot_handle, td_bool is_decrypt);

td_s32 kapi_cipher_ccm_update_ad_impl(crypto_symc_ctrl_t *symc_ctrl,
    crypto_symc_ccm_ctx *ccm_ctx, td_handle keyslot_handle);

td_s32 kapi_cipher_ccm_update_impl(crypto_symc_ctrl_t *symc_ctrl, crypto_symc_ccm_ctx *ccm_ctx,
    const crypto_buf_attr *src_buf, const crypto_buf_attr *dst_buf, td_u32 data_len, td_handle keyslot_handle,
    td_bool is_decrypt);

td_s32 kapi_cipher_ccm_finish_impl(crypto_symc_ctrl_t *symc_ctrl, crypto_symc_ccm_ctx *ccm_ctx,
    td_handle keyslot_handle, td_u8 *tag, td_u32 tag_len);

td_s32 kapi_symc_init_impl(td_void);

td_void kapi_symc_destroy_impl(td_void);


#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif /* KAPI_HASH_IMPL_H */
