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

#ifndef OT_MPI_AB_INNER_H
#define OT_MPI_AB_INNER_H

#include "ot_common_ab_inner.h"

#ifdef __cplusplus
extern "C" {
#endif

td_s32 mpi_ab_init(td_void);
td_s32 mpi_ab_exit(td_void);

ot_ab_blk ot_mpi_ab_phys_addr_to_handle(td_phys_addr_t phys_addr);
td_phys_addr_t ot_mpi_ab_handle_to_phys_addr(ot_ab_blk ab_blk);
ot_ab_pool ot_mpi_ab_handle_to_pool_id(ot_ab_blk ab_blk);

td_s32 ot_mpi_ab_inquire_user_cnt(ot_ab_blk ab_blk);

td_s32 ot_mpi_ab_get_pool_info(ot_ab_pool pool, ot_ab_pool_info *pool_info);

#ifdef __cplusplus
}
#endif

#endif /* OT_MPI_AB_INNER_H */
