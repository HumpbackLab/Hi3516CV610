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

#ifndef IOCTL_CMD_OTP_H
#define IOCTL_CMD_OTP_H

#include "crypto_ioctl.h"
#include "crypto_type.h"

#define IOC_TYPE_OTP    'm'

typedef enum {
    /* OTP. */
    OTP_IOC_NR_READ_WORD,
    OTP_IOC_NR_READ_BYTE,
    OTP_IOC_NR_WRITE_BYTE,
    OTP_IOC_NR_BUTT,
} otp_ioc_nr;

typedef struct {
    td_u32 addr;
    td_u32 word;
} otp_word_ctl_t;

typedef struct {
    td_u32 addr;
    td_u8 byte;
} otp_byte_ctl_t;

#define OTP_IOWR(nr, struct_name)           CRYPTO_IOC(CRYPTO_IOC_RW, IOC_TYPE_OTP, (nr), sizeof(struct_name))

#define CMD_OTP_READ_WORD           OTP_IOWR(OTP_IOC_NR_READ_WORD, otp_word_ctl_t)
#define CMD_OTP_READ_BYTE           OTP_IOWR(OTP_IOC_NR_READ_BYTE, otp_byte_ctl_t)
#define CMD_OTP_WRITE_BYTE          OTP_IOWR(OTP_IOC_NR_WRITE_BYTE, otp_byte_ctl_t)

#define CMD_OTP_MAX_NUM              OTP_IOC_NR_BUTT

#endif
