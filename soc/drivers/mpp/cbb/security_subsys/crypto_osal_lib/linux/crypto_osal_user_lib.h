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

#ifndef CRYPTO_OSAL_USER_LIB_H
#define CRYPTO_OSAL_USER_LIB_H

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include "ot_type.h"
#include "crypto_common_macro.h"

#define crypto_print            printf
#define crypto_log_err(fmt, ...)  crypto_log_fmt("ERROR", fmt, ##__VA_ARGS__)
#define crypto_log_fmt(LOG_LEVEL_LABEL, fmt, ...)   \
    crypto_print("[%s:%d]" LOG_LEVEL_LABEL ": " fmt, __func__, __LINE__, ##__VA_ARGS__)

#define crypto_malloc(x)          (((x) > 0) ? malloc((x)) : TD_NULL)
#define crypto_free(x)            {if (((x) != TD_NULL)) free((x));}

#define crypto_open             open
#define crypto_close            close
#define crypto_ioctl            ioctl
#define crypto_km_ioctl         ioctl
#define crypto_otp_ioctl        ioctl

typedef pthread_mutex_t                             crypto_mutex_t;
#define crypto_pthread_mutex_lock(lock)             pthread_mutex_lock(lock)
#define crypto_pthread_mutex_unlock(lock)           pthread_mutex_unlock(lock)
#define CRYPTO_PTHREAD_MUTEX_INITIALIZER            PTHREAD_MUTEX_INITIALIZER

#define CRYPTO_ERROR_ENV                            ERROR_ENV_LINUX

#endif
