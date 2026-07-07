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

#ifndef CRYPTO_INIT_H
#define CRYPTO_INIT_H

#include "crypto_type.h"

#define UMAP_SPACC_MINOR_BASE       53
#define UMAP_KM_MINOR_BASE          54
#define UMAP_PKE_MINOR_BASE         56
#define UMAP_OTP_MINOR_BASE         57

/* SPACC. */
td_s32 crypto_spacc_init(td_void);
td_void crypto_spacc_deinit(td_void);

/* KM. */
td_s32 crypto_km_init(td_void);
td_void crypto_km_deinit(td_void);

/* PKE. */
td_s32 crypto_pke_init(td_void);
td_void crypto_pke_deinit(td_void);

/* OTP. */
td_s32 crypto_otp_init(td_void);
td_void crypto_otp_deinit(td_void);

#endif
