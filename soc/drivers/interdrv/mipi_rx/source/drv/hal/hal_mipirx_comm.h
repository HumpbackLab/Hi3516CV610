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
#ifndef PLAT_MIPIRX_COMM_H
#define PLAT_MIPIRX_COMM_H

#include "drv_mipirx_osal.h"
#include "hal_mipirx_custom.h"

typedef struct {
    td_bool phy_rg_drveclk2_enz;
    td_bool phy_rg_drveclk_enz;
    td_bool phy_rg_extbus_en;
    td_bool phy_rg_ext_en;
    td_bool phy_rg_ext2_en;
    td_bool phy_rg_int_en;
} mipirx_phy_mode_link;

typedef struct {
    td_u8 phy_lane_bit[MIPIRX_PHY_NUM_MAX];
} mipirx_lane_bit_map;

td_s32 hal_mipirx_reg_base_init(td_void *pdev);

td_s32 hal_mipirx_reg_base_deinit(td_void);

td_u32 *hal_mipirx_get_global_addr(td_void);

td_u32 *hal_mipirx_get_pixel_crg_addr(td_void);

td_u32 *hal_mipirx_get_sys_addr(td_void);

td_u32 *hal_mipirx_get_fpga_phy_addr(td_void);

td_u32 *hal_mipirx_get_fpga_ctrl_addr(td_void);

td_u32 *hal_mipirx_get_sns_addr(td_u8 port_id);

td_u32 *hal_mipirx_get_ctrl_addr(td_u8 port_id);

td_u32 *hal_mipirx_get_phy_addr(td_u8 port_id);

td_u32 hal_mipirx_reg_read(const td_void *base, td_u32 offset);

td_void hal_mipirx_reg_write(const td_void *base, td_u32 offset, td_u32 value);

td_u32 hal_mipirx_reg_readb(const td_void *base, td_u32 offset, td_u32 mask);

td_void hal_mipirx_reg_writeb(const td_void *base, td_u32 offset, td_u32 mask, td_u32 val);

#endif
