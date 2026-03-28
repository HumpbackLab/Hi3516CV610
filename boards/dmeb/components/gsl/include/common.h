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
#ifndef __COMMON_H_
#define __COMMON_H_
#include "td_type.h"
#include "platform.h"
#include "share_drivers.h"
#define BYTE_NUMS 4
#define NO_CHECK_WORD	0
#define DELAY_TIME_MS	2

extern unsigned char _ddr_load_start[];
extern unsigned char _ddr_text_start[];
extern unsigned char _ddr_text_end[];

typedef struct {
	const td_u8 *r; /* r/x component of the signature. */
	const td_u8 *s; /* s/y component of the signature. */
	td_u32 length;
} ext_pke_sig;

#define TEE_VERSION_BOUND 64

#define ALWAYS_INLINE inline __attribute__((always_inline))

void call_reset(void);
/*-----------------------------------------------------------------
 * timer interface
------------------------------------------------------------------*/
unsigned long timer_get_divider(void);

#endif /* __COMMON_H_ */
