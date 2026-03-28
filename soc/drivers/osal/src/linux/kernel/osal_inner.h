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

#ifndef OSAL_INNER_H
#define OSAL_INNER_H

#include "autoconf.h"

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

#define va_num_args_impl(_1, _2, _3, _4, _5, N, ...) N
#define va_num_args(...) va_num_args_impl(__VA_ARGS__, 5, 4, 3, 2, 1)
#define all_unused_impl_(nargs) osal_unused##nargs
#define all_unused_impl(nargs) all_unused_impl_(nargs)

#define osal_unused1(var) (void)(var)
#define osal_unused2(y, z) osal_unused1(y), osal_unused1(z)
#define osal_unused3(x, y, z) osal_unused1(x), osal_unused2(y, z)
#define osal_unused4(a, b, x, y) osal_unused2(a, b), osal_unused2(x, y)
#define osal_unused5(a, b, x, y, z) osal_unused2(a, b), osal_unused3(x, y, z)
#define osal_unused(...) all_unused_impl(va_num_args(__VA_ARGS__))(__VA_ARGS__)

#ifdef CONFIG_OT_LOG_TRACE_SUPPORT
#define osal_log(fmt, ...) osal_printk("[%s:%d]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#else
#define osal_log(fmt, ...)
#endif

int osal_get_irq_by_name(const char *name);

#endif
