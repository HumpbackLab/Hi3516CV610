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

#ifndef OT_TYPE_H
#define OT_TYPE_H

#ifdef __KERNEL__

#include <linux/types.h>
#else

#include <stdint.h>
#include <stdbool.h>
#endif
#include "autoconf.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif /* __cplusplus */

#ifndef NULL
    #define NULL                0L
#endif

#define TD_NULL                 0L
#define TD_SUCCESS              0
#define TD_FAILURE              (-1)

typedef unsigned char           td_uchar;
typedef unsigned char           td_u8;
typedef unsigned short          td_u16;
typedef unsigned int            td_u32;
typedef unsigned long           td_ulong;

typedef char                    td_char;
typedef signed char             td_s8;
typedef short                   td_s16;
typedef int                     td_s32;
typedef long                    td_slong;

typedef float                   td_float;
typedef double                  td_double;

typedef void                    td_void;

typedef unsigned long long  td_u64;
typedef long long           td_s64;

#ifdef CONFIG_PHYS_ADDR_BIT_WIDTH_64
    typedef unsigned long long  td_phys_addr_t;
#else
    typedef unsigned int        td_phys_addr_t;
#endif

typedef td_u32                  td_handle;
typedef uintptr_t               td_uintptr_t;
typedef unsigned int            td_fr32;

typedef enum {
    TD_FALSE = 0,
    TD_TRUE  = 1,
} td_bool;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* OT_TYPE_H */

