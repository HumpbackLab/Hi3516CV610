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

#ifndef DRV_OTP_API_H
#define DRV_OTP_API_H

#include "crypto_type.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif  /* __cplusplus */

/**
\brief  otp word read.
\attention \n
N/A

\param[in] addr: read address(0x00 ~ 0x1ff), requires 4 bytes align.
\param[out] data: read word buffer(data is put in little endian).
\param[in] check_word: the checksum of the parameters.
\retval ::TD_SUCCESS  Call this API succussful.
\retval ::TD_FAILURE  Call this API fails.

\see \n
N/A
*/
td_s32 drv_otp_read_word(const td_u32 addr, td_u32 *data);

/**
\brief  otp byte read.
\attention \n
N/A

\param[in] addr: read address(0x00 ~ 0x1ff).
\param[out] data: read byte buffer(data is put in little endian).
\param[in] chech_word: the checksum of the parameters.
\retval ::TD_SUCCESS  Call this API succussful.
\retval ::TD_FAILURE  Call this API fails.

\see \n
N/A
*/
td_s32 drv_otp_read_byte(const td_u32 addr, td_u8 *data);

/**
\brief  otp byte write.
\attention \n
N/A

\param[in] addr: write address(0x00 ~ 0x1ff).
\param[in] data: write data.
\param[in] chech_word: the checksum of the parameters.
\retval ::TD_SUCCESS  Call this API succussful.
\retval ::TD_FAILURE  Call this API fails.

\see \n
N/A
*/
td_s32 drv_otp_write_byte(const td_u32 addr, const td_u8 data);

td_s32 drv_otp_get_die_id(td_u8 *die_id, const td_u32 len);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
