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
#ifndef DRV_MIPIRX_IOCTL_H
#define DRV_MIPIRX_IOCTL_H

#include "drv_mipirx_osal.h"

#define MIPIRX_DEV_NAME "ot_mipi_rx"

td_s32 drv_mipirx_ioctl_init(td_void);
td_void drv_mipirx_ioctl_deinit(td_void);

#endif
