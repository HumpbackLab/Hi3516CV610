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

#ifndef OT_ADC_HAL_H
#define OT_ADC_HAL_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define LSADC_IRQ_ID        68
#define LSADC_BASE_ADDR     0x11100000
#define LSADC_REGS_LENGTH   0x100

#define LSADC_CRG_ADDR      0x110146C0
#define ADC_BIT             4
#define ADC_RESET_BIT       0

#define LSADC_MAX_CHN_NUM   4
#define LSADC_NUM_BITS      10
#define LSADC_CHN_MASK      0xF

#define GLITCH              3000
#define TIME_SCAN           0x20
#define LSADC_ZERO          0x1

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
