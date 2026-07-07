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

#ifndef KAPI_KM_IMPL_H
#define KAPI_KM_IMPL_H
#include "crypto_km_struct.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

td_s32 kapi_km_init_impl(td_void);

td_void kapi_km_deinit_impl(td_void);

td_s32 kapi_km_create_key_impl(td_handle *kapi_keyslot_handle);

td_s32 kapi_km_set_key_impl(td_handle kapi_keyslot_handle, const td_u8 *key, td_u32 key_len, td_bool tee_open);

td_s32 kapi_km_desroy_key_impl(td_handle kapi_keyslot_handle);

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif /* KAPI_KM_IMPL_H */
