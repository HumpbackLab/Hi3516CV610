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
#ifndef DRV_HASH_INNER_H
#define DRV_HASH_INNER_H

#include "crypto_drv_common.h"
#include "crypto_hash_struct.h"
#include "hal_hash.h"

#define HASH_COMPAT_ERRNO(err_code)     DRV_COMPAT_ERRNO(ERROR_MODULE_HASH, err_code)

#define hash_null_ptr_chk(ptr)   \
    crypto_chk_return((ptr) == TD_NULL, HASH_COMPAT_ERRNO(ERROR_PARAM_IS_NULL), #ptr" is NULL\n")

typedef struct {
    td_bool open;
    td_u32 chn_num;
    crypto_hash_type hash_type;
    td_u32 state[CRYPTO_HASH_RESULT_SIZE_MAX_IN_WORD];
    td_u8 tail[CRYPTO_HASH_BLOCK_SIZE_MAX];
    td_u32 tail_length;
    td_u32 length[2];
    td_bool is_keyslot;
#if defined(CONFIG_HASH_SOFT_HMAC_SUPPORT)
    td_u8 o_key_pad[CRYPTO_HASH_BLOCK_SIZE_MAX];
    td_u8 i_key_pad[CRYPTO_HASH_BLOCK_SIZE_MAX];
#endif
} drv_hash_simple_context;

typedef struct {
    td_u32 length[2];
    td_u32 state[CRYPTO_HASH_RESULT_SIZE_MAX_IN_WORD];
#if defined(CONFIG_HASH_SOFT_HMAC_SUPPORT)
    td_u8 o_key_pad[CRYPTO_HASH_BLOCK_SIZE_MAX];
    td_u8 i_key_pad[CRYPTO_HASH_BLOCK_SIZE_MAX];
#endif
    td_u8 tail[CRYPTO_HASH_BLOCK_SIZE_MAX];
    td_u32 tail_len;
    td_u8 *data_buffer;
    td_u32 data_buffer_len;
} crypto_hash_ctx;

typedef struct {
    td_bool open;
    td_bool is_keyslot;
    crypto_hash_type hash_type;
    crypto_hash_ctx hash_ctx;
} hal_hash_channel_context;

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

td_void inner_drv_hash_length_add(td_u32 length[2], td_u32 addition);

td_s32 inner_drv_hmac_start(drv_hash_simple_context *ctx, const crypto_hash_attr *hash_attr);

td_s32 inner_drv_hmac_finish(drv_hash_simple_context *ctx, td_u8 *out, td_u32 out_len);

td_u8 *inner_drv_hash_get_dma_buf(td_void);

drv_hash_simple_context *inner_get_hash_ctx(td_handle hash_handle);

td_s32 inner_drv_hash_process(td_u32 chn_num, drv_hash_simple_context *ctx,
    td_u8 *data_buffer, td_u32 data_length, td_u32 node_type);

td_s32 drv_hash_get_state_iv(crypto_hash_type hash_type, td_u32 *iv_size, td_u32 *state_iv, td_u32 state_iv_len);

td_s32 inner_hash_drv_handle_chk(td_handle hash_handle);

td_s32 inner_hash_start_param_chk(td_handle *drv_hash_handle, const crypto_hash_attr *hash_attr);

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif
