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

#ifndef AB_EXT_H
#define AB_EXT_H

#include "ot_common_ab_inner.h"
#include "ot_errno.h"
#include "ot_common.h"
#include "mod_ext.h"

typedef td_u32 ab_blk_handle;

typedef struct {
    ot_mpp_chn mod;
    td_s32 (*call_back)(ot_mpp_chn mod, td_phys_addr_t phy_addr);
} ab_create_ex_info;

typedef struct {
    ot_ab_pool pool_id;
    td_bool is_user_ab;
    ot_ab_pool_info pool_info;
} ab_pool_info;

typedef struct {
    td_u32 blk_cnt;
    td_u64 blk_size;
    ot_ab_uid uid;
    td_char buf_name[OT_MAX_MMZ_NAME_LEN];
} ab_info;

/* create a private AB pool */
extern td_s32 ab_create_pool(td_u32 *pool_id, const td_char *pc_mmz_name, const ab_info *info);

extern td_s32 ab_destroy_pool(td_u32 pool_id);

/* get a buffer block from a specified pool */
extern ab_blk_handle ab_get_blk_by_pool_id(td_u32 pool_id, td_u32 uid);

/* add a buffer block to a specified pool */
extern td_s32 ab_get_pool_info(ab_pool_info *info);

/* convert physical address to handle */
extern ab_blk_handle ab_phy_to_handle(td_phys_addr_t phy_addr);

/* convert handle to physical address of a buffer */
extern td_phys_addr_t ab_handle_to_phys(ab_blk_handle handle);

/* convert handle to kernel virtual address of a buffer */
extern td_phys_addr_t ab_handle_to_kern(ab_blk_handle handle);

/* convert handle to pool ID */
extern td_u32 ab_handle_to_pool_id(ab_blk_handle handle);

/* convert handle to pool ID */
extern td_u32 ab_handle_to_blk_id(ab_blk_handle handle);

/* increase one to reference counter of  a buffer */
extern td_s32 ab_user_add(td_u32 pool_id, td_phys_addr_t phys_addr, td_u32 uid);

/* decrease one to reference counter of a buffer */
extern td_s32 ab_user_sub(td_u32 pool_id, td_phys_addr_t phys_addr, td_u32 uid);

/* inquire how many users are using the buffer */
extern td_u32 ab_inquire_user_cnt(ab_blk_handle handle);

/* inquire how many blocks the user used in this pool */
extern td_s32 ab_inquire_pool_user_cnt(td_u32 pool_id, td_u32 uid, td_u32 *cnt);

/* check if the address is valid */
extern td_bool ab_is_blk_valid(td_u32 pool_id, td_phys_addr_t phys_addr);

/* check if the pid is valid */
extern td_bool ab_is_pid_valid(td_u32 pool_id, td_phys_addr_t phys_addr);

/* check if the pool id is valid */
extern td_bool ab_is_pool_id_valid(td_u32 pool_id);

/* initialize audio buffer modules */
extern td_s32 ab_module_init(td_void);

/* cleanup audio buffer module */
extern td_s32 ab_module_exit(td_void);

typedef struct {
    td_s32 (*pfn_ab_create_pool)(td_u32 *pool_id, const td_char *pc_mmz_name, const ab_info *info);
    td_s32 (*pfn_ab_destroy_pool)(td_u32 pool_id);
    ab_blk_handle (*pfn_ab_get_blk_by_pool_id)(td_u32 pool_id, td_u32 uid);
    td_s32 (*pfn_ab_get_pool_info)(ab_pool_info *info);
    ab_blk_handle (*pfn_ab_phy_to_handle)(td_phys_addr_t phy_addr);
    td_u32 (*pfn_ab_handle_to_pool_id)(ab_blk_handle handle);
    td_u32 (*pfn_ab_handle_to_blk_id)(ab_blk_handle handle);
    td_phys_addr_t (*pfn_ab_handle_to_kern)(ab_blk_handle handle);
    td_phys_addr_t (*pfn_ab_handle_to_phys)(ab_blk_handle handle);
    td_s32 (*pfn_ab_user_add)(td_u32 pool_id, td_phys_addr_t phy_addr, td_u32 uid);
    td_s32 (*pfn_ab_user_sub)(td_u32 pool_id, td_phys_addr_t phy_addr, td_u32 uid);
    td_u32 (*pfn_ab_inquire_user_cnt)(ab_blk_handle handle);
    td_s32 (*pfn_ab_inquire_pool_user_cnt)(td_u32 pool_id, td_u32 uid, td_u32 *cnt);
    td_bool (*pfn_ab_is_blk_valid)(td_u32 pool_id, td_phys_addr_t phy_addr);
    td_bool (*pfn_ab_is_pid_valid)(td_u32 pool_id, td_phys_addr_t phy_addr);
    td_bool (*pfn_ab_is_pool_id_valid)(td_u32 pool_id);
} ab_export_func;

#define ckfn_ab_create_pool() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_create_pool != NULL)
#define call_ab_create_pool(pool_id, pc_mmz_name, info) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_create_pool(pool_id, pc_mmz_name, info)

#define ckfn_ab_destroy_pool() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_destroy_pool != NULL)
#define call_ab_destroy_pool(pool_id) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_destroy_pool(pool_id)

#define ckfn_ab_get_blk_by_pool_id() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_get_blk_by_pool_id != NULL)
#define call_ab_get_blk_by_pool_id(pool_id, uid) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_get_blk_by_pool_id(pool_id, uid)

#define ckfn_ab_get_pool_info() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_get_pool_info != NULL)
#define call_ab_get_pool_info(info) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_get_pool_info(info)

#define ckfn_ab_phy_to_handle() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_phy_to_handle != NULL)
#define call_ab_phy_to_handle(phy_addr) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_phy_to_handle(phy_addr)

#define ckfn_ab_handle_to_pool_id() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_handle_to_pool_id != NULL)
#define call_ab_handle_to_pool_id(handle) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_handle_to_pool_id(handle)

#define ckfn_ab_handle_to_blk_id() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_handle_to_blk_id != NULL)
#define call_ab_handle_to_blk_id(handle) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_handle_to_blk_id(handle)

#define ckfn_ab_handle_to_kern() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_handle_to_kern != NULL)
#define call_ab_handle_to_kern(handle) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_handle_to_kern(handle)

#define ckfn_ab_handle_to_phys() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_handle_to_phys != NULL)
#define call_ab_handle_to_phys(handle) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_handle_to_phys(handle)

#define ckfn_ab_user_add() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_user_add != NULL)
#define call_ab_user_add(pool_id, phy_addr, uid) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_user_add(pool_id, phy_addr, uid)

#define ckfn_ab_user_sub() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_user_sub != NULL)
#define call_ab_user_sub(pool_id, phy_addr, uid) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_user_sub(pool_id, phy_addr, uid)

#define ckfn_ab_inquire_user_cnt() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_inquire_user_cnt != NULL)
#define call_ab_inquire_user_cnt(handle) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_inquire_user_cnt(handle)

#define ckfn_ab_inquire_pool_user_cnt() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_inquire_pool_user_cnt != NULL)
#define call_ab_inquire_pool_user_cnt(pool_id, uid, cnt) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_inquire_pool_user_cnt(pool_id, uid, cnt)

#define ckfn_ab_is_blk_valid() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_is_blk_valid != NULL)
#define call_ab_is_blk_valid(pool_id, phy_addr) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_is_blk_valid(pool_id, phy_addr)

#define ckfn_ab_is_pid_valid() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_is_pid_valid != NULL)
#define call_ab_is_pid_valid(pool_id, phy_addr) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_is_pid_valid(pool_id, phy_addr)

#define ckfn_ab_is_pool_id_valid() \
    (func_entry(ab_export_func, OT_ID_AB)->pfn_ab_is_pool_id_valid != NULL)
#define call_ab_is_pool_id_valid(pool_id) \
    func_entry(ab_export_func, OT_ID_AB)->pfn_ab_is_pool_id_valid(pool_id)

#endif /* AB_EXT_H */
