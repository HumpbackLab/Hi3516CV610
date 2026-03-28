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
#include <lib.h>

#ifdef CFG_DEBUG
#ifdef PRINT_TO_MEM
#define MEM_FOR_PRINT_BASE 0xf8400000
u32 mem_print_base;
#endif

#define CFG_PBSIZE 256

void printf(const char *fmt, ...)
{
}

size_t strnlen(const char *s, size_t count)
{
	const char *sc;
	for (sc = s; count-- && *sc != '\0'; ++sc);
	return sc - s;
}

void set_time_mark()
{
	timer_start();
}

unsigned long  get_time_ms()
{
	return timer_get_val() / timer_get_divider();
}
#endif
