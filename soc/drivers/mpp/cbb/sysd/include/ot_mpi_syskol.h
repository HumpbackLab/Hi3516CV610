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

#ifndef OT_MPI_SYSKOL_H
#define OT_MPI_SYSKOL_H

#include "ot_common.h"
#include "ot_common_syskol.h"

#ifdef __cplusplus
extern "C" {
#endif

td_s32 ot_mpi_syskol_set_param(const ot_syskol_param *param);
td_s32 ot_mpi_syskol_get_param(ot_syskol_param *param);

td_s32 ot_mpi_syskol_sleep(td_s32 milli_sec);
td_s32 ot_mpi_syskol_wakeup(td_void);

td_s32 ot_mpi_syskol_suspend(td_void);

#ifdef __cplusplus
}
#endif
#endif /* OT_MPI_SYSKOL_H */
