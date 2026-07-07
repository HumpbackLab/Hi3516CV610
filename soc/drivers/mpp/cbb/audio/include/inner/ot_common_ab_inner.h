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

#ifndef OT_COMMON_AB_INNER_H
#define OT_COMMON_AB_INNER_H

#include "ot_type.h"
#include "ot_errno.h"
#include "ot_debug.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OT_AB_MAX_POOLS     4

typedef td_u32 ot_ab_pool;
typedef td_u32 ot_ab_blk;

#define OT_AB_INVALID_POOL_ID   (-1U)
#define OT_AB_INVALID_HANDLE    (-1U)

/* user ID for AB */
#define OT_AB_MAX_USER  OT_AB_UID_BUTT

typedef enum {
    OT_AB_UID_AI = 0,
    OT_AB_UID_AENC = 1,
    OT_AB_UID_USER = 2,
    OT_AB_UID_BUTT = 3,
} ot_ab_uid;

/* General common pool use this owner id, module common pool use AB_UID as owner id */
#define OT_POOL_OWNER_COMMON              (-1)

/* Private pool use this owner id */
#define OT_POOL_OWNER_PRIVATE             (-2)
#define OT_POOL_OWNER_MODULE              (-3)
#define OT_POOL_OWNER_USER                (-4)

typedef struct {
    td_u64 blk_size;
    td_u32 blk_cnt;
    td_char mmz_name[OT_MAX_MMZ_NAME_LEN];
} ot_ab_pool_cfg;

typedef struct {
    td_u32 max_pool_cnt;
} ot_ab_cfg;

typedef struct {
    td_bool is_common_pool;
    td_u32 blk_cnt;
    td_u32 free_blk_cnt;
} ot_ab_pool_status;

typedef struct {
    td_u32 blk_cnt;
    td_u64 blk_size;
    td_u64 pool_size;
    td_phys_addr_t pool_phy_addr;
} ot_ab_pool_info;

#define OT_ERR_AB_NULL_PTR             OT_DEFINE_ERR(OT_ID_AB, OT_ERR_LEVEL_ERROR, OT_ERR_NULL_PTR)
#define OT_ERR_AB_NO_MEM               OT_DEFINE_ERR(OT_ID_AB, OT_ERR_LEVEL_ERROR, OT_ERR_NO_MEM)
#define OT_ERR_AB_NO_BUF               OT_DEFINE_ERR(OT_ID_AB, OT_ERR_LEVEL_ERROR, OT_ERR_NO_BUF)
#define OT_ERR_AB_UNEXIST              OT_DEFINE_ERR(OT_ID_AB, OT_ERR_LEVEL_ERROR, OT_ERR_UNEXIST)
#define OT_ERR_AB_ILLEGAL_PARAM        OT_DEFINE_ERR(OT_ID_AB, OT_ERR_LEVEL_ERROR, OT_ERR_ILLEGAL_PARAM)
#define OT_ERR_AB_NOT_READY            OT_DEFINE_ERR(OT_ID_AB, OT_ERR_LEVEL_ERROR, OT_ERR_NOT_READY)
#define OT_ERR_AB_BUSY                 OT_DEFINE_ERR(OT_ID_AB, OT_ERR_LEVEL_ERROR, OT_ERR_BUSY)
#define OT_ERR_AB_NOT_PERM             OT_DEFINE_ERR(OT_ID_AB, OT_ERR_LEVEL_ERROR, OT_ERR_NOT_PERM)
#define OT_ERR_AB_SIZE_NOT_ENOUGH      OT_DEFINE_ERR(OT_ID_AB, OT_ERR_LEVEL_ERROR, OT_ERR_SIZE_NOT_ENOUGH)

#define ot_trace_ab(level, fmt, ...) \
    OT_TRACE(level, OT_ID_AB, "[Func]:%s [Line]:%d [Info]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* OT_COMMON_AB_INNER_H */
