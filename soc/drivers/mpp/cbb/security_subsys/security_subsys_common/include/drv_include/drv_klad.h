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

#ifndef DRV_KLAD_H
#define DRV_KLAD_H

#include "crypto_type.h"
#include "crypto_km_struct.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

td_s32 drv_klad_create(td_handle *klad_handle);

td_s32 drv_klad_destroy(td_handle klad_handle);

td_s32 drv_klad_attach(td_handle klad_handle, crypto_klad_dest klad_dest, td_handle keyslot_handle);

td_s32 drv_klad_detach(td_handle klad_handle, crypto_klad_dest klad_dest, td_handle keyslot_handle);

td_s32 drv_klad_set_attr(td_handle klad_handle, const crypto_klad_attr *attr);

td_s32 drv_klad_get_attr(td_handle klad_handle, crypto_klad_attr *attr);

td_s32 drv_klad_set_clear_key(td_handle klad_handle, const crypto_klad_clear_key *clear_key);

td_s32 drv_klad_set_session_key(td_handle klad_handle, const crypto_klad_session_key *session_key);

td_s32 drv_klad_set_content_key(td_handle klad_handle, const crypto_klad_content_key *content_key);

td_s32 drv_klad_set_effective_key(td_handle klad_handle, const crypto_klad_effective_key *content_key);

td_s32 drv_kdf_update(crypto_kdf_otp_key otp_key, crypto_kdf_update_alg alg);

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif
