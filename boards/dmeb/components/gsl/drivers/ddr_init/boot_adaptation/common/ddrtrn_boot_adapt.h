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

#ifndef DDRTRN_BOOT_ADAPT_H
#define DDRTRN_BOOT_ADAPT_H

#include "types.h"
#include "ddrtrn_boot_common.h"
#include "ddrtrn_log.h"

/*
 * DDR_BOOT_TYPE_AUX_CODE : aux_code,
 * DDR_BOOT_TYPE_HSL : hsl,
 * DDR_BOOT_TYPE_UBOOT : uboot
*/
#define BOOTLOADER DDR_BOOT_TYPE_HSL

/* register operations */
static inline unsigned int ddrtrn_reg_read(unsigned long addr)
{
	return (*(volatile unsigned int *)((uintptr_t)addr));
}
static inline void ddrtrn_reg_write(unsigned int val, unsigned long addr)
{
	(*(volatile unsigned int *)((uintptr_t)addr)) = val;
}

#else /* DDRTRN_BOOT_ADAPT_H */
#if BOOTLOADER != DDR_BOOT_TYPE_HSL
#error "do not input more than one ddrtrn_boot_adapt.h"
#endif /* BOOTLOADER */
#endif /* DDRTRN_BOOT_ADAPT_H */
