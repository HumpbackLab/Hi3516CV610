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

#ifndef OT_MPI_SYS_MEM_H
#define OT_MPI_SYS_MEM_H

#include "ot_type.h"
#include "ot_common_sys_mem.h"

#ifdef __cplusplus
extern "C" {
#endif

td_void *ot_mpi_sys_mmap(td_phys_addr_t phys_addr, td_u32 size);

td_void *ot_mpi_sys_mmap_cached(td_phys_addr_t phys_addr, td_u32 size);

td_s32 ot_mpi_sys_munmap(const td_void *virt_addr, td_u32 size);

/* alloc mmz memory in user context */
td_s32 ot_mpi_sys_mmz_alloc(td_phys_addr_t *phys_addr, td_void **virt_addr,
    const td_char *mmb, const td_char *zone, td_u32 len);

/* alloc mmz memory with cache in user context */
td_s32 ot_mpi_sys_mmz_alloc_cached(td_phys_addr_t *phys_addr, td_void **virt_addr,
    const td_char *mmb, const td_char *zone, td_u32 len);

/* free mmz memory in user context */
td_s32 ot_mpi_sys_mmz_free(td_phys_addr_t phys_addr, const td_void *virt_addr);

/* flush cache */
td_s32 ot_mpi_sys_flush_cache(td_phys_addr_t phys_addr, td_void *virt_addr, td_u32 size);

/* get virtual meminfo according to virtual addr, should be in one process */
td_s32 ot_mpi_sys_get_virt_mem_info(const td_void *virt_addr, ot_sys_virt_mem_info *mem_info);

td_s32 ot_mpi_sys_mem_share(const td_void *mem_handle, td_s32 pid);
td_s32 ot_mpi_sys_mem_unshare(const td_void *mem_handle, td_s32 pid);
td_s32 ot_mpi_sys_mem_share_all(const td_void *mem_handle);
td_s32 ot_mpi_sys_mem_unshare_all(const td_void *mem_handle);

td_s32 ot_mpi_sys_get_mem_info_by_virt(const td_void *virt_addr, ot_sys_mem_info *mem_info);
td_s32 ot_mpi_sys_get_mem_info_by_phys(td_phys_addr_t phys_addr, ot_sys_mem_info *mem_info);
td_s32 ot_mpi_sys_get_mem_info_by_handle(const td_void *mem_handle, ot_sys_mem_info *mem_info);
td_s32 ot_mpi_sys_query_mmz_status(ot_sys_mmz_status *mmz_status);

#ifdef __cplusplus
}
#endif

#endif /* OT_MPI_SYS_MEM_H */
