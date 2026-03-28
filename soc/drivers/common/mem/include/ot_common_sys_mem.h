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

#ifndef OT_COMMON_SYS_MEM_H
#define OT_COMMON_SYS_MEM_H

#include "ot_type.h"
#include "ot_errno.h"

#define OT_ERR_MEM_ILLEGAL_PARAM OT_DEFINE_ERR(OT_ID_MEM, OT_ERR_LEVEL_ERROR, OT_ERR_ILLEGAL_PARAM)
#define OT_ERR_MEM_NULL_PTR      OT_DEFINE_ERR(OT_ID_MEM, OT_ERR_LEVEL_ERROR, OT_ERR_NULL_PTR)
#define OT_ERR_MEM_NOT_PERM      OT_DEFINE_ERR(OT_ID_MEM, OT_ERR_LEVEL_ERROR, OT_ERR_NOT_PERM)
#define OT_ERR_MEM_NOT_READY     OT_DEFINE_ERR(OT_ID_MEM, OT_ERR_LEVEL_ERROR, OT_ERR_NOT_READY)
#define OT_ERR_MEM_BUSY          OT_DEFINE_ERR(OT_ID_MEM, OT_ERR_LEVEL_ERROR, OT_ERR_BUSY)

typedef struct {
    td_phys_addr_t phys_addr;
    td_bool is_cached;
} ot_sys_virt_mem_info;

typedef struct {
    td_phys_addr_t phys_addr;
    td_u64 offset;
    td_void *mem_handle;
} ot_sys_mem_info;

typedef struct {
    td_u32 mmz_total; /* RO; unit: KB */
    td_u32 mmz_free;  /* RO; unit: KB */
} ot_sys_mmz_status;

#endif /* OT_COMMON_SYS_MEM_H */
