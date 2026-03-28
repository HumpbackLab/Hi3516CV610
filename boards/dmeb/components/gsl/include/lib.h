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
#ifndef __LIB_H__
#define __LIB_H__

#include <types.h>

errno_t memcpy_s(void *dest, size_t dest_max, const void *src, size_t count);
errno_t memset_s(void *dest, size_t dest_max, int c, size_t count);
errno_t strcpy_s(char *strDest, size_t dest_max, const char *strSrc);

#ifdef CFG_DEBUG_INFO
size_t strnlen(const char *s, size_t count);
void printf(const char *fmt, ...);
void set_time_mark();
unsigned long get_time_ms();

#else /* CFG_DEBUG_INFO */

#define printf(...)
#define set_time_mark(...)
#define get_time_ms(...)

#endif /* CFG_DEBUG_INFO */

int malloc_init(unsigned int start, unsigned size);

errno_t memmove_s(void *dest, size_t dest_max, const void *src, size_t count);
void *malloc(size_t size);
void free(void *mem_ptr);

void udelay(unsigned long usec);
void mdelay(unsigned long msec);

#ifndef readl
#define readl(addr) (*(volatile unsigned int *)(uintptr_t)(addr))
#endif

#ifndef writel
#define writel(val, addr) (*(volatile unsigned int *)(uintptr_t)(addr) = (val))
#endif

#endif /* __LIB_H__ */
