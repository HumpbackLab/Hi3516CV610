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

#ifndef OT_WTDG_HAL_H
#define OT_WTDG_HAL_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define OSDRV_MODULE_VERSION_STRING "WDT-MDC030001"

#define OT_WDT_BASE      0x11030000    /* define watchdog IO */
#define WDT_REGS_LENGTH  0x1000
#define WATCHDOG_MINOR  101

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
