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

#ifndef HAL_MIPIRX_CTRL_REG_H
#define HAL_MIPIRX_CTRL_REG_H

#define REG_SENSOR_CLK_RST                          0x0
#define CFG_SENSOR_CKSEL_M                          mipirx_bits(12, 15)
#define CFG_SENSOR_CKEN_M                           mipirx_bit(4)
#define CFG_SENSOR_CTRL_SRST_REQ_M                  mipirx_bit(1)
#define CFG_SENSOR_SRST_REQ_M                       mipirx_bit(0)

#endif
