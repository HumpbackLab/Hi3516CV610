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

#ifndef OT_MPI_SYS_INNER_H
#define OT_MPI_SYS_INNER_H

#include "ot_common.h"
#include "ot_common_sys_inner.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef OT_DEBUG
td_void *ot_mpi_sys_io_mmap(td_phys_addr_t phy_addr, td_u32 size);

td_s32 ot_mpi_sys_set_reg(td_phys_addr_t addr, td_u32 value);
td_s32 ot_mpi_sys_get_reg(td_phys_addr_t addr, td_u32 *value);

td_s32 ot_mpi_sys_set_compress_param(const sys_compress_param *compress_param);
td_s32 ot_mpi_sys_get_compress_param(sys_compress_param *compress_param);
#endif

#ifdef __cplusplus
}
#endif

#endif /* OT_MPI_SYS_INNER_H */
