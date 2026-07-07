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

#ifndef OT_MPI_AUDIO_INNER_H
#define OT_MPI_AUDIO_INNER_H

#include "ot_common_audio_inner.h"

#ifdef __cplusplus
extern "C" {
#endif

td_s32 mpi_ai_get_pool_addr(td_u32 pool_id, td_void **pool_virt_addr, td_phys_addr_t *phys_addr);

td_s32 ot_mpi_audio_get_hr_timer(td_void);

td_s32 mpi_audio_get_mem_cfg(const ot_mpp_chn *mpp_chn, td_char *mmz_name, td_u32 mmz_name_len);

#ifdef __cplusplus
}
#endif

#endif /* OT_MPI_AUDIO_INNER_H */
