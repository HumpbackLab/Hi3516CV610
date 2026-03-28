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

#ifndef HAL_MIPIRX_CRG_H
#define HAL_MIPIRX_CRG_H

#include "drv_mipirx_comm.h"
#include "drv_mipirx_osal.h"

td_void hal_mipirx_crg_enable_sys_clock(td_bool enable);
td_void hal_mipirx_crg_enable_pix_clock(td_u8 port_id, td_bool enable);
td_bool hal_mipirx_crg_get_pix_clock_stat(td_u8 port_id);
td_void hal_mipirx_crg_reset_pix_clock(td_u8 port_id, td_bool reset);

#endif
