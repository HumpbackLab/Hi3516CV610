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

#include "ot_osal.h"
#include "ot_common.h"
#include "securec.h"
#include "ot_debug.h"
#include "mkp_ab.h"
#include "proc_ext.h"
#include "dev_ext.h"
#include "mod_ext.h"
#include "ab_ext.h"
#include "mm_ext.h"

#define ab_mk_handle(pool_id, blk_id) ((((pool_id) & 0xffff) << 16) | ((blk_id) & 0xffff))
#define ab_hdle_to_pool_id(handle) ((handle) >> 16)
#define ab_handle_to_blk_id(handle) ((handle) & 0xffff)

#define AB_MAX_BLK_CNT   10240
#define AB_MAX_POOL_SIZE 4294967295ULL /* 4GB */
#define CHN_INFO_NONE 9999

#define AB_POOL_IDLE     0x10 /* none operating this pool */
#define AB_POOL_DEAD     0x12 /* destroying */

#define AB_USER_POOL_NAME "user_pool"

#define AB_ALIGN_LEN     256
#define ab_get_aligned_size(len) (AB_ALIGN_LEN * (((len) + AB_ALIGN_LEN - 1) / AB_ALIGN_LEN))

#define POOL_STATUS_STR_MAX_LEN 256

#define ab_check_initialization_status_return(ret)                    \
    do {                                                              \
        if (g_pools == TD_NULL) {                                 \
            ot_trace_ab(OT_DBG_ERR, "ab not initialized!\n"); \
            return ret;                                               \
        }                                                             \
    } while (0)

#define ab_check_pool_id_return(pool_id, ret)                       \
    do {                                                              \
        if ((pool_id) >= g_ab_conf.max_pool_cnt) {                      \
            ot_trace_ab(OT_DBG_ERR, "pool ID [%u] is great than max pool id [%u]!\n", \
                        pool_id, g_ab_conf.max_pool_cnt);             \
            return ret;                                               \
        }                                                             \
    } while (0)

#define ab_check_user_id_return(uid, ret)                           \
    do {                                                              \
        if ((uid) >= OT_AB_MAX_USER) {                                     \
            ot_trace_ab(OT_DBG_ERR, "uid should between [0, %d)!\n", OT_AB_MAX_USER); \
            return ret;                                               \
        }                                                             \
    } while (0)

#define ab_check_null_ptr_return(ptr) \
    do { \
        if (((td_void *)(td_uintptr_t)(ptr)) == TD_NULL) { \
            ot_trace_ab(OT_DBG_ERR, "illegal parameter is null!\n"); \
            return OT_ERR_AB_NULL_PTR; \
        } \
    } while (0)

typedef struct {
    td_u32 blk_cnt;
    td_u64 blk_size;
    td_s32 owner;
    ot_ab_uid uid;
    td_char buf_name[OT_MAX_MMZ_NAME_LEN];
} ab_pool_common_info;

typedef struct {
    td_u64 align_blk_size;
    td_u32 align_sup_cached_size;
    td_u32 align_sup_no_cache_size;
    td_u32 align_sup_cached_blk_size;
    td_u32 align_sup_no_cache_blk_size;
} ab_create_pool_size_set;

typedef struct {
    struct osal_list_head list;
    td_u32 blk_id;

    td_void *mem_handle;

    td_phys_addr_t phys_addr;
    td_void *vir_addr;

    td_s32 sum_cnt; /* sum of total user count */
    td_s32 user_cnt[OT_AB_MAX_USER];

    td_u64 blk_size;
} ab_blk_info;

typedef struct {
    td_u32 pool_id;
    ab_blk_info *blk;

    td_bool is_comm_pool;

    td_u32 blk_cnt;
    td_u64 blk_size;
    td_u64 pool_size;

    td_phys_addr_t pool_phy_addr;
    td_void *pool_vir_addr;

    struct osal_list_head free;
    struct osal_list_head busy;

    /* being used to link common pools */
    struct osal_list_head list;

    /* count of free block. */
    td_u32 free_blk_cnt;
    td_u32 min_free_blk_cnt;
    td_s32 user_cnt_sum[OT_AB_MAX_USER];

    td_u32 state;
    td_bool user;

    td_char ac_pool_name[OT_MAX_MMZ_NAME_LEN];

    /* pool owner (who create the pool) */
    td_s32 pool_owner;
    ot_ab_uid uid;
} ab_pool_attr;

typedef struct {
    struct {
        td_u32 blk_cnt;
        td_u32 free_blk_cnt;
        td_u32 user_blk_cnt[OT_AB_MAX_USER];
    } pool_status[OT_AB_MAX_POOLS];
} ab_pool_status;

/* array of pointer to the pool */
static ab_pool_attr **g_pools = TD_NULL;

/* array of pointer to the first block in every pool */
static ab_blk_info **g_blks = TD_NULL;

/* video buffer configuration */
static ot_ab_cfg g_ab_conf;

/* common pools list */
static struct osal_list_head g_comm_pools;

/* the semaphore is used to avoid race condition for allocation of pool ID and list of common pools. */
static osal_semaphore g_sema;

/* ab init flag */
static int g_ab_init = TD_FALSE;

static osal_spinlock g_ab_spin_lock;

static td_u32 g_ab_force_exit = 0;

#define ab_spin_lock(flags) osal_spin_lock_irqsave(&g_ab_spin_lock, &(flags))

#define ab_spin_unlock(flags) osal_spin_unlock_irqrestore(&g_ab_spin_lock, &(flags))

static td_s32 ab_check_block_id(td_u32 pool_id, td_u32 blk_id)
{
    if (blk_id >= g_pools[pool_id]->blk_cnt) {
        ot_trace_ab(OT_DBG_ERR, "Pool [%u] invalid block id [0x%x]!\n", pool_id, blk_id);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }
    return TD_SUCCESS;
}

void ab_set_force_exit(td_u32 value)
{
    g_ab_force_exit = value;
}

static td_s32 ab_check_phy_addr(const ab_pool_attr *pool, td_phys_addr_t phys_addr)
{
    if ((phys_addr < pool->pool_phy_addr) ||
        (phys_addr >= pool->pool_phy_addr + pool->pool_size)) {
        ot_trace_ab(OT_DBG_ERR, "phy_addr = %lx error! pool[%d]: phy_addr = %lx, size = %llu\n",
            (td_ulong)phys_addr, pool->pool_id, (td_ulong)pool->pool_phy_addr, pool->pool_size);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 ab_check_create_pool_param(const ab_pool_common_info *info, const td_u32 *pool_id)
{
    if ((info->owner < OT_POOL_OWNER_USER) && (info->owner > OT_POOL_OWNER_COMMON)) {
        ot_trace_ab(OT_DBG_EMERG, "ab owner:%d is illegal!\n", info->owner);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    if (pool_id == TD_NULL) {
        ot_trace_ab(OT_DBG_EMERG, "pool_id is null!\n");
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    if (osal_strnlen(info->buf_name, OT_MAX_MMZ_NAME_LEN) <= 0 ||
        osal_strnlen(info->buf_name, OT_MAX_MMZ_NAME_LEN) >= OT_MAX_MMZ_NAME_LEN) {
        ot_trace_ab(OT_DBG_EMERG, "buf_name err!\n");
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    if (info->uid >= OT_AB_UID_BUTT) {
        ot_trace_ab(OT_DBG_EMERG, "ab_uid:%d err!\n", info->uid);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    /* 由于音频业务最大有用到300x2x16个AB的情况，这里限制到10240 */
    if (info->blk_cnt > AB_MAX_BLK_CNT) {
        ot_trace_ab(OT_DBG_EMERG, "illegal blk_cnt(%d), [1, %d]!\n", info->blk_cnt, AB_MAX_BLK_CNT);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }
    return TD_SUCCESS;
}

static td_s32 ab_create_common_ab_pool(const ab_pool_common_info *info, ab_pool_attr *pool,
    const td_char *pc_mmz_name, ab_create_pool_size_set *pool_size_set)
{
    td_s32 ret;
    const td_u64 align_blk_size = ab_get_aligned_size(info->blk_size);
    mm_malloc_param malloc_param;

    pool_size_set->align_blk_size = align_blk_size;

    /* 此处增加AB池大小的判断限制在4G，MMZ限制1G，防止32位系统AB池大小处于[4G, 5G]之间出现越界反而申请成功的情况 */
    if ((align_blk_size > AB_MAX_POOL_SIZE) || (align_blk_size * info->blk_cnt > AB_MAX_POOL_SIZE)) {
        ot_trace_ab(OT_DBG_EMERG, "[size = %llu, cnt = %u]ab mmz alloc:%s total size is larger than 4GB!\n",
            align_blk_size, info->blk_cnt, pc_mmz_name);
        return OT_ERR_AB_NO_MEM;
    }

    malloc_param.mmz_name = pc_mmz_name;
    malloc_param.buf_name = info->buf_name;
    malloc_param.size = (td_ulong)(align_blk_size * info->blk_cnt);
    malloc_param.kernel_only = TD_FALSE;
    ret = cmpi_mmz_malloc_nocache(&malloc_param, &pool->pool_phy_addr, (td_void **)&pool->pool_vir_addr);
    if (ret != TD_SUCCESS) {
        ot_trace_ab(OT_DBG_EMERG, "[size = %llu, cnt = %u]ab mmz alloc:%s failed!\n",
            align_blk_size, info->blk_cnt, pc_mmz_name);
        return OT_ERR_AB_NO_MEM;
    }

    return TD_SUCCESS;
}

static td_void ab_init_pool_common_attr(const ab_pool_common_info *info, ab_pool_attr *pool,
    ab_blk_info *blk, const ab_create_pool_size_set *pool_size_set)
{
    /* initialize this pool structure */
    pool->blk = blk;
    pool->blk_cnt = info->blk_cnt;
    pool->blk_size = pool_size_set->align_blk_size;
    pool->pool_size = pool_size_set->align_blk_size * info->blk_cnt;
    pool->free_blk_cnt = info->blk_cnt;
    pool->min_free_blk_cnt = info->blk_cnt;
    (td_void)memset_s(pool->user_cnt_sum, sizeof(pool->user_cnt_sum), 0, sizeof(pool->user_cnt_sum));

    OSAL_INIT_LIST_HEAD(&pool->busy);
    OSAL_INIT_LIST_HEAD(&pool->free);

    pool->user = (info->owner == OT_POOL_OWNER_USER);
    pool->is_comm_pool = (info->owner == OT_POOL_OWNER_COMMON || info->owner == OT_POOL_OWNER_MODULE);
    pool->pool_owner = info->owner;
    pool->uid = info->uid;
}

static td_s32 ab_init_pool_attr(const ab_pool_common_info *info, ab_pool_attr *pool, ab_blk_info *blk,
    const td_char *pc_mmz_name, const ab_create_pool_size_set *pool_size_set)
{
    td_u32 j;
    ab_blk_info *blk_tmp = TD_NULL;
    td_void *mem_handle = cmpi_mmz_phys_to_handle(pool->pool_phy_addr);

    /* initialize this pool structure */
    ab_init_pool_common_attr(info, pool, blk, pool_size_set);

    /* initialize all buffer block structure */
    blk_tmp = blk;

    for (j = 0; j < info->blk_cnt; j++, blk_tmp++) {
        osal_list_add_tail(&blk_tmp->list, &pool->free);

        blk_tmp->blk_id = j;
        blk_tmp->mem_handle = mem_handle; /* AB池中所有blk的mem_handle是相同的 */
        blk_tmp->phys_addr = (td_phys_addr_t)(pool->pool_phy_addr + j * pool_size_set->align_blk_size);
        blk_tmp->vir_addr = (td_void *)((td_u8 *)pool->pool_vir_addr + j * pool_size_set->align_blk_size);
        blk_tmp->sum_cnt = 0;
        (td_void)memset_s(blk_tmp->user_cnt, sizeof(blk_tmp->user_cnt), 0, sizeof(blk_tmp->user_cnt));
        blk_tmp->blk_size = pool_size_set->align_blk_size;
    }

    if (pc_mmz_name != TD_NULL) {
        if (strncpy_s(pool->ac_pool_name, sizeof(pool->ac_pool_name), pc_mmz_name,
            sizeof(pool->ac_pool_name) - 1) != EOK) {
            ot_trace_ab(OT_DBG_ERR, "copy err!\n");
            return OT_ERR_AB_NO_MEM;
        }
    }

    pool->state = AB_POOL_IDLE;

    return TD_SUCCESS;
}

static td_s32 ab_search_and_set_pool(const ab_pool_common_info *info, ab_pool_attr *pool,
    ab_blk_info *blk, td_u32 *pool_id)
{
    td_u32 i;
    unsigned long flags;

    /* search a free pool */
    for (i = 0; i < g_ab_conf.max_pool_cnt; i++) {
        if (g_pools[i] == TD_NULL) {
            break;
        }
    }

    if (i >= g_ab_conf.max_pool_cnt) {
        ot_trace_ab(OT_DBG_ERR, "too many pools, max_pool_cnt = %d!\n", g_ab_conf.max_pool_cnt);
        return OT_ERR_AB_NO_MEM;
    }

    if (info->owner == OT_POOL_OWNER_COMMON || info->owner == OT_POOL_OWNER_MODULE) {
        osal_list_add_tail(&pool->list, &g_comm_pools);
    }

    *pool_id = i;
    pool->pool_id = i;

    /* finally set g_pools and g_blks */
    ab_spin_lock(flags);
    g_pools[i] = pool;
    g_blks[i] = blk;
    ab_spin_unlock(flags);
    ot_trace_ab(OT_DBG_DEBUG, "created pool %u!\n", i);
    return TD_SUCCESS;
}

static td_s32 ab_create_pool_process(const ab_pool_common_info *info, const td_char *mmz_name,
    ab_pool_attr *pool, ab_blk_info *blk)
{
    td_s32 ret;
    const td_char *pc_mmz_name = "\0";
    ab_create_pool_size_set pool_size_set = {0};

    /* alloc memory from MMZ */
    if (mmz_name == TD_NULL) {
        pc_mmz_name = TD_NULL;
    } else {
        if (osal_strcmp(pc_mmz_name, mmz_name) != 0) {
            pc_mmz_name = mmz_name;
        } else {
            pc_mmz_name = TD_NULL;
        }
    }
    ret = ab_create_common_ab_pool(info, pool, pc_mmz_name, &pool_size_set);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    ret = ab_init_pool_attr(info, pool, blk, pc_mmz_name, &pool_size_set);
    if (ret != TD_SUCCESS) {
        goto mmz_failed_1;
    }

    return TD_SUCCESS;

mmz_failed_1:
    cmpi_mmz_free(pool->pool_phy_addr, pool->pool_vir_addr);

    return ret;
}

static td_s32 create_pool(const ab_pool_common_info *info, td_u32 *pool_id, const td_char *mmz_name)
{
    td_s32 ret;
    ab_blk_info *blk = TD_NULL;
    ab_pool_attr *pool = TD_NULL;

    ret = ab_check_create_pool_param(info, pool_id);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* first alloc resources for pool, then search a free pool */
    pool = (ab_pool_attr *)osal_kmalloc(sizeof(*pool), OSAL_GFP_KERNEL);
    blk = (ab_blk_info *)osal_kmalloc(sizeof(*blk) * info->blk_cnt, OSAL_GFP_KERNEL);
    if ((pool == TD_NULL) || (blk == TD_NULL)) {
        ot_trace_ab(OT_DBG_EMERG, "failed to malloc memory(pool=%p, blk=%p, info->blk_cnt=%u, size=%llu)\n",
            pool, blk, info->blk_cnt, info->blk_size);
        ret = OT_ERR_AB_NO_MEM;
        goto malloc_failed;
    }

    (td_void)memset_s(pool, sizeof(*pool), 0, sizeof(*pool));
    (td_void)memset_s(blk, sizeof(*blk) * info->blk_cnt, 0, sizeof(*blk) * info->blk_cnt);

    /* alloc memory from MMZ */
    ret = ab_create_pool_process(info, mmz_name, pool, blk);
    if (ret != TD_SUCCESS) {
        goto malloc_failed;
    }

    ret = ab_search_and_set_pool(info, pool, blk, pool_id);
    if (ret != TD_SUCCESS) {
        goto mmz_failed;
    }

    return TD_SUCCESS;

mmz_failed:
    cmpi_mmz_free(pool->pool_phy_addr, pool->pool_vir_addr);
malloc_failed:
    if (pool != TD_NULL) {
        osal_kfree(pool);
    }
    if (blk != TD_NULL) {
        osal_kfree(blk);
    }

    return ret;
}

td_s32 ab_create_pool(td_u32 *pool_id, const td_char *pc_mmz_name, const ab_info *info)
{
    td_s32 ret;
    ab_pool_common_info common_info;

    ab_check_initialization_status_return(OT_ERR_AB_NOT_READY);
    if (info == TD_NULL) {
        ot_trace_ab(OT_DBG_EMERG, "ab info is null!\n");
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    if (osal_sem_down(&g_sema)) {
        return -ERESTARTSYS;
    }
    common_info.blk_cnt = info->blk_cnt;
    common_info.blk_size = info->blk_size;
    common_info.uid = info->uid;
    common_info.owner = OT_POOL_OWNER_PRIVATE;
    if (strncpy_s(common_info.buf_name, OT_MAX_MMZ_NAME_LEN, info->buf_name, OT_MAX_MMZ_NAME_LEN - 1) != EOK) {
        ot_trace_ab(OT_DBG_ERR, "memcpy_s fail!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }
    ret = create_pool(&common_info, pool_id, pc_mmz_name);
    osal_sem_up(&g_sema);

    return ret;
}

static td_s32 destroy_pool(ab_pool_attr *pool)
{
    unsigned long flags;
    td_u32 pool_id;
    ab_pool_attr *destroy_pool = TD_NULL;
    ab_blk_info *destroy_blk = TD_NULL;

    pool_id = pool->pool_id;

    ab_spin_lock(flags);
    /* avoid destroying pool while someone using AB which belong to this pool */
    if (pool->blk_cnt != pool->free_blk_cnt) {
        ot_trace_ab(OT_DBG_ERR, "blk in this pool(%d) occupied by someone, please release first!\n", pool_id);

        /*
         * 调试过程中经常异常退出，如果这个地方返回了，板子需要重启。
         * 为了调试方便，暂时关闭检查返回，只打印错误提醒。
         * 20180108: 网络安全要求，应用程序异常不能导致整个操作系统挂死，因此限制AB不能强制销毁
         */
        if (!g_ab_force_exit) {
            ab_spin_unlock(flags);
            return OT_ERR_AB_BUSY;
        }
    }

    if (pool->state == AB_POOL_IDLE) {
        pool->state = AB_POOL_DEAD;
    } else if (pool->state == AB_POOL_DEAD) {
        /* avoid destroying the same pool in different process */
        ab_spin_unlock(flags);
        return TD_FAILURE;
    }
    ab_spin_unlock(flags);

    destroy_blk = pool->blk;
    destroy_pool = pool;

    ab_spin_lock(flags);
    g_blks[pool_id] = TD_NULL;
    g_pools[pool_id] = TD_NULL;
    ab_spin_unlock(flags);

    if (pool->is_comm_pool != TD_FALSE) {
        /*
         * 将本处信号量互斥移到每处调用destroy_pool外，
         * 防止多线程调度ab_do_ab_exit()导致s_apst_pools空指针访问的bug
         */
        osal_list_del(&pool->list);
    }

    cmpi_mmz_free(pool->pool_phy_addr, pool->pool_vir_addr);

    osal_kfree(destroy_blk);
    osal_kfree(destroy_pool);

    ot_trace_ab(OT_DBG_DEBUG, "destroyed pool %u!\n", pool_id);
    return TD_SUCCESS;
}

td_s32 ab_destroy_pool(td_u32 pool_id)
{
    td_s32 ret;
    ab_pool_attr *pool = TD_NULL;

    ab_check_initialization_status_return(OT_ERR_AB_NOT_READY);
    ab_check_pool_id_return(pool_id, OT_ERR_AB_ILLEGAL_PARAM);

    ret = osal_sem_down(&g_sema);
    if (ret) {
        return -ERESTARTSYS;
    }

    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        osal_sem_up(&g_sema);
        ot_trace_ab(OT_DBG_ERR, "null ptr, pool %u!\n", pool_id);
        return TD_FAILURE;
    }

    ret = destroy_pool(pool);
    osal_sem_up(&g_sema);

    return ret;
}

static td_void ab_inquire_pool_status(ab_pool_status *status)
{
    td_u32 i;
    td_u32 j;
    struct osal_list_head *pos = TD_NULL;
    ab_blk_info *blk = TD_NULL;

    (td_void)memset_s(status, sizeof(ab_pool_status), 0, sizeof(ab_pool_status));
    for (i = 0; i < g_ab_conf.max_pool_cnt; i++) {
        if (g_pools[i] == TD_NULL) {
            continue;
        }

        osal_list_for_each(pos, &g_pools[i]->busy) {
            blk = osal_list_entry(pos, ab_blk_info, list);
            for (j = 0; j < OT_AB_MAX_USER; j++) {
                if (blk->user_cnt[j] > 0) {
                    status->pool_status[i].user_blk_cnt[j]++;
                }
            }
        }

        status->pool_status[i].blk_cnt = g_pools[i]->blk_cnt;
        status->pool_status[i].free_blk_cnt = g_pools[i]->free_blk_cnt;
    }
}

static td_void ab_show_pool_status(td_void)
{
    td_s32 ret;
    td_u32 i;
    td_u32 j;
    ab_pool_status status;
    size_t str_len = 0;
    td_char str[POOL_STATUS_STR_MAX_LEN] = {0};
    td_char *ab_user_name[OT_AB_MAX_USER] = {"ai", "aenc", "user"};

    ab_inquire_pool_status(&status);
    for (i = 0; i < OT_AB_MAX_POOLS; i++) {
        if (status.pool_status[i].blk_cnt == 0) {
            continue;
        }
        str[0] = '\0';
        str_len = 0;

        ret = snprintf_s(str, sizeof(str), sizeof(str) - 1, "pool[%d],total(%d),free(%d),busy(%d)",
            i,
            status.pool_status[i].blk_cnt,
            status.pool_status[i].free_blk_cnt,
            status.pool_status[i].blk_cnt - status.pool_status[i].free_blk_cnt);
        if (ret < 0) {
            goto snprintf_s_fail;
        }

        str_len += ret;
        for (j = 0; j < OT_AB_MAX_USER; j++) {
            ret = snprintf_s(str + str_len, sizeof(str) - str_len, sizeof(str) - str_len - 1,
                ",%s(%d)", ab_user_name[j], status.pool_status[i].user_blk_cnt[j]);
            if (ret < 0) {
                goto snprintf_s_fail;
            }
            str_len += ret;
        }

        ret = snprintf_s(str + str_len, sizeof(str) - str_len, sizeof(str) - str_len - 1, "\n");
        if (ret < 0) {
            goto snprintf_s_fail;
        }
    }

    ot_trace_ab(OT_DBG_ERR, "%s", str);

    return;

snprintf_s_fail:
    ot_trace_ab(OT_DBG_ERR, "snprintf_s fail, ret = %d.\n", ret);
    return;
}

static ab_blk_handle ab_get_blk_handle_by_pool_id(td_u32 pool_id, td_u32 uid, td_u32 chn)
{
    ab_blk_info *blk = TD_NULL;
    ab_pool_attr *pool = TD_NULL;

    ab_check_pool_id_return(pool_id, OT_AB_INVALID_HANDLE);

    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_ERR, "pool %u is already destroyed!\n", pool_id);
        return OT_AB_INVALID_HANDLE;
    }
    if (pool->state == AB_POOL_DEAD) {
        ot_trace_ab(OT_DBG_ERR, "pool %u is dead!\n", pool_id);
        return OT_AB_INVALID_HANDLE;
    }

    if (osal_list_empty(&pool->free)) {
        ab_show_pool_status();
        ot_trace_ab(OT_DBG_WARN, "no free buffer in pool %u!\n", pool_id);
        return OT_AB_INVALID_HANDLE;
    }
    ot_assert(pool->free_blk_cnt != 0);
    pool->free_blk_cnt--;
    if (pool->free_blk_cnt < pool->min_free_blk_cnt) {
        pool->min_free_blk_cnt = pool->free_blk_cnt;
    }

    blk = osal_list_entry(pool->free.next, ab_blk_info, list);
    osal_list_del(pool->free.next);
    osal_list_add_tail(&blk->list, &pool->busy);

    blk->user_cnt[uid]++;
    blk->sum_cnt++;

    ot_trace_ab(OT_DBG_DEBUG, "Uid: [%u] blk [%u] in pool[%u]:is allocated!\n",
        uid, blk->blk_id, pool_id);

    return ab_mk_handle(pool_id, blk->blk_id);
}

ab_blk_handle ab_get_blk_by_pool_id(td_u32 pool_id, td_u32 uid)
{
    unsigned long flags;
    ab_blk_handle handle;

    ab_check_initialization_status_return(OT_AB_INVALID_HANDLE);
    ab_check_user_id_return(uid, OT_AB_INVALID_HANDLE);
    ab_check_pool_id_return(pool_id, OT_AB_INVALID_HANDLE);

    /* when called in process context, we do this */
    ab_spin_lock(flags);
    handle = ab_get_blk_handle_by_pool_id(pool_id, uid, CHN_INFO_NONE);
    ab_spin_unlock(flags);
    return handle;
}

td_s32 ab_get_pool_info(ab_pool_info *info)
{
    td_u32 pool_id;
    unsigned long flags;
    ab_pool_attr *pool = TD_NULL;

    if (info == TD_NULL) {
        ot_trace_ab(OT_DBG_ERR, "info is null!\n");
        return OT_ERR_AB_NULL_PTR;
    }

    ab_check_initialization_status_return(OT_ERR_AB_NOT_READY);
    ab_check_pool_id_return(info->pool_id, OT_AB_INVALID_POOL_ID);

    pool_id = info->pool_id;

    ab_spin_lock(flags);
    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool %u is already destroyed!\n", pool_id);
        ab_spin_unlock(flags);
        return OT_AB_INVALID_POOL_ID;
    }

    info->pool_info.pool_size = pool->pool_size;
    info->pool_info.pool_phy_addr = pool->pool_phy_addr;
    info->pool_info.blk_cnt = pool->blk_cnt;
    info->pool_info.blk_size = pool->blk_size;
    info->is_user_ab = pool->user;
    ab_spin_unlock(flags);
    return TD_SUCCESS;
}

ab_blk_handle ab_phy_to_handle(td_phys_addr_t phy_addr)
{
    td_u32 pool_id, blk_id;
    ab_pool_attr *pool = TD_NULL;
    unsigned long flags;

    ab_check_initialization_status_return(OT_AB_INVALID_HANDLE);

    ab_spin_lock(flags);

    /* search the pool_id */
    for (pool_id = 0; pool_id < g_ab_conf.max_pool_cnt; pool_id++) {
        pool = g_pools[pool_id];
        if (pool == TD_NULL) {
            continue;
        }

        if ((pool->pool_phy_addr <= phy_addr) &&
            ((pool->pool_phy_addr + pool->pool_size) > phy_addr)) {
                /* caculte the blk_id */
            blk_id = (td_u32)osal_div64_u64(phy_addr - pool->pool_phy_addr, pool->blk_size);
            ot_assert(blk_id < pool->blk_cnt);

            ab_spin_unlock(flags);

            return ab_mk_handle(pool_id, blk_id);
        }
    }

    ab_spin_unlock(flags);

    return OT_AB_INVALID_HANDLE;
}

td_u32 ab_handle_to_pool_id(ab_blk_handle handle)
{
    ab_check_initialization_status_return(OT_AB_INVALID_POOL_ID);
    ab_check_pool_id_return(ab_hdle_to_pool_id(handle), OT_AB_INVALID_POOL_ID);

    return ab_hdle_to_pool_id(handle);
}

td_phys_addr_t ab_handle_to_phys(ab_blk_handle handle)
{
    td_s32 ret;
    unsigned long flags;
    td_phys_addr_t phys_addr;
    td_u32 pool_id = ab_hdle_to_pool_id(handle);
    td_u32 blk_id = ab_handle_to_blk_id(handle);
    ab_check_initialization_status_return(0);
    ab_check_pool_id_return(pool_id, 0);

    ab_spin_lock(flags);
    if (g_pools[pool_id] == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool %u is already destroyed!\n", pool_id);
        ab_spin_unlock(flags);
        return 0;
    }

    ret = ab_check_block_id(pool_id, blk_id);
    if (ret != TD_SUCCESS) {
        ab_spin_unlock(flags);
        return 0;
    }

    phys_addr = (td_phys_addr_t)(td_uintptr_t)((g_blks[pool_id] + blk_id)->phys_addr);
    ab_spin_unlock(flags);
    return phys_addr;
}

td_phys_addr_t ab_handle_to_kern(ab_blk_handle handle)
{
    td_s32 ret;
    unsigned long flags;
    td_phys_addr_t vir_addr;
    td_u32 pool_id = ab_hdle_to_pool_id(handle);
    td_u32 blk_id = ab_handle_to_blk_id(handle);
    ab_check_initialization_status_return(0);
    ab_check_pool_id_return(pool_id, 0);

    ab_spin_lock(flags);
    if (g_pools[pool_id] == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool %u is already destroyed!\n", pool_id);
        ab_spin_unlock(flags);
        return 0;
    }

    ret = ab_check_block_id(pool_id, blk_id);
    if (ret != TD_SUCCESS) {
        ab_spin_unlock(flags);
        return 0;
    }

    vir_addr = (td_ulong)(td_uintptr_t)((g_blks[pool_id] + blk_id)->vir_addr);
    ab_spin_unlock(flags);
    return vir_addr;
}

td_s32 ab_user_add(td_u32 pool_id, td_phys_addr_t phys_addr, td_u32 uid)
{
    unsigned long flags;
    ab_blk_info *blk = TD_NULL;
    const ab_pool_attr *pool = TD_NULL;

    ab_check_initialization_status_return(OT_ERR_AB_NOT_READY);
    ab_check_user_id_return(uid, OT_ERR_AB_ILLEGAL_PARAM);
    ab_check_pool_id_return(pool_id, OT_ERR_AB_ILLEGAL_PARAM);

    ab_spin_lock(flags);
    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool %u is already destroyed!\n", pool_id);
        ab_spin_unlock(flags);
        return OT_ERR_AB_NULL_PTR;
    }
    if (pool->state == AB_POOL_DEAD) {
        ot_trace_ab(OT_DBG_WARN, "pool %u is dead!\n", pool_id);
        ab_spin_unlock(flags);
        return OT_ERR_AB_UNEXIST;
    }

    if (ab_check_phy_addr(pool, phys_addr)) {
        ab_spin_unlock(flags);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    blk = pool->blk + osal_div64_u64(phys_addr - pool->pool_phy_addr, pool->blk_size);
    if ((blk->sum_cnt <= 0)) {
        ab_spin_unlock(flags);
        ot_trace_ab(OT_DBG_WARN, "try to increase counter for a free buffer!\n");
        return OT_ERR_AB_NOT_PERM;
    }
    blk->user_cnt[uid]++;
    blk->sum_cnt++;

    ab_spin_unlock(flags);
    return TD_SUCCESS;
}

static td_s32 ab_user_sub_process(td_u32 pool_id, ab_pool_attr *pool,
    td_phys_addr_t phys_addr, td_u32 uid)
{
#ifdef OT_DEBUG
    td_u32 i;
#endif
    ab_blk_info *blk = TD_NULL;

    if (ab_check_phy_addr(pool, phys_addr)) {
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    blk = pool->blk + osal_div64_u64(phys_addr - pool->pool_phy_addr, pool->blk_size);
    if (((blk->sum_cnt <= 0) || (blk->user_cnt[uid] == 0))) {
        ot_trace_ab(OT_DBG_WARN, "try to sub user for a free buffer!\n");
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    ot_trace_ab(OT_DBG_DEBUG, "blk [%u] in pool[%u]:is subed!\n", blk->blk_id, pool_id);
    blk->user_cnt[uid]--;
    blk->sum_cnt--;

    if (blk->sum_cnt) {
        return TD_SUCCESS;
    }

    /* now this buffer is free. */
    osal_list_del(&blk->list);
    osal_list_add_tail(&blk->list, &pool->free);
    pool->free_blk_cnt++;

#ifdef OT_DEBUG
    for (i = 0; i < OT_AB_MAX_USER; i++) {
        ot_assert(blk->user_cnt[i] == 0);
    }
#endif /* OT_DEBUG */
    return TD_SUCCESS;
}

static td_s32 ab_do_user_sub(td_u32 pool_id, td_phys_addr_t phys_addr, td_u32 uid, td_s32 milli_sec)
{
    unsigned long flags;
    ab_pool_attr *pool = TD_NULL;
    td_s32 ret;

    ab_check_initialization_status_return(OT_ERR_AB_NOT_READY);
    ab_check_user_id_return(uid, OT_ERR_AB_ILLEGAL_PARAM);
    ab_check_pool_id_return(pool_id, OT_ERR_AB_ILLEGAL_PARAM);

    ab_spin_lock(flags);
    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool %u is already destroyed!\n", pool_id);
        ab_spin_unlock(flags);
        return OT_ERR_AB_NULL_PTR;
    }
    if (pool->state == AB_POOL_DEAD) {
        ot_trace_ab(OT_DBG_WARN, "pool %u is dead!\n", pool_id);
        ab_spin_unlock(flags);
        return OT_ERR_AB_UNEXIST;
    }

    ret = ab_user_sub_process(pool_id, pool, phys_addr, uid);
    ab_spin_unlock(flags);
    return ret;
}

td_s32 ab_user_sub(td_u32 pool_id, td_phys_addr_t phys_addr, td_u32 uid)
{
    /* 内部模块AB--操作不支持阻塞 */
    return ab_do_user_sub(pool_id, phys_addr, uid, 0);
}

td_u32 ab_inquire_user_cnt(ab_blk_handle handle)
{
    td_s32 ret;
    td_u32 i, cnt;
    td_u32 pool_id = ab_hdle_to_pool_id(handle);
    ab_blk_info *blk = TD_NULL;
    unsigned long flags;
    ab_pool_attr *pool = TD_NULL;

    ab_check_initialization_status_return(0);
    ab_check_pool_id_return(pool_id, 0);

    ab_spin_lock(flags);
    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool %u is already destroyed!\n", pool_id);
        ab_spin_unlock(flags);
        return 0;
    }

    ret = ab_check_block_id(pool_id, ab_handle_to_blk_id(handle));
    if (ret != TD_SUCCESS) {
        ab_spin_unlock(flags);
        return 0;
    }

    blk = g_blks[pool_id] + ab_handle_to_blk_id(handle);
    if (blk == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool [%u] doesn't have blocks!\n", pool_id);
        ab_spin_unlock(flags);
        return 0;
    }

    for (i = 0, cnt = 0; i < OT_AB_MAX_USER; i++) {
        if (blk->user_cnt[i]) {
            cnt++;
        }
    }
    ab_spin_unlock(flags);
    return cnt;
}

td_s32 ab_inquire_pool_user_cnt(td_u32 pool_id, td_u32 uid, td_u32 *cnt)
{
    td_u32 i;
    td_u32 count = 0;
    ab_blk_info *blk = TD_NULL;
    ab_pool_attr *pool = TD_NULL;
    unsigned long flags;

    ab_check_initialization_status_return(OT_ERR_AB_NOT_READY);
    ab_check_user_id_return(uid, OT_ERR_AB_ILLEGAL_PARAM);
    ab_check_pool_id_return(pool_id, OT_ERR_AB_ILLEGAL_PARAM);

    ab_spin_lock(flags);
    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool id [%u] does not existed!\n", pool_id);
        ab_spin_unlock(flags);
        return OT_ERR_AB_UNEXIST;
    }

    blk = g_blks[pool_id];
    if (blk == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool [%u] doesn't have blocks!\n", pool_id);
        ab_spin_unlock(flags);
        return OT_ERR_AB_UNEXIST;
    }

    for (i = 0; i < pool->blk_cnt; i++, blk++) {
        count += blk->user_cnt[uid];
    }

    *cnt = count;
    ab_spin_unlock(flags);

    return TD_SUCCESS;
}

td_s32 ab_inquire_pool_busy_blk_cnt(td_u32 pool_id, td_u32 *cnt)
{
    ab_pool_attr *pool = TD_NULL;

    ab_check_initialization_status_return(OT_ERR_AB_NOT_READY);
    ab_check_pool_id_return(pool_id, OT_ERR_AB_ILLEGAL_PARAM);

    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool id [%u] does not existed!\n", pool_id);
        return OT_ERR_AB_UNEXIST;
    }

    *cnt = pool->blk_cnt - pool->free_blk_cnt;
    ot_assert(*cnt <= pool->blk_cnt);

    return TD_SUCCESS;
}

td_bool ab_is_blk_valid(td_u32 pool_id, td_phys_addr_t phys_addr)
{
    unsigned long flags;
    ab_pool_attr *pool = TD_NULL;

    ab_check_initialization_status_return(TD_FALSE);
    ab_check_pool_id_return(pool_id, TD_FALSE);

    ab_spin_lock(flags);
    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool id [%u] does not existed!\n", pool_id);
        ab_spin_unlock(flags);
        return TD_FALSE;
    }

    if ((phys_addr < pool->pool_phy_addr) || (phys_addr >= pool->pool_phy_addr + pool->pool_size)) {
        ot_trace_ab(OT_DBG_WARN, "id%d, phys_addr = %lx, pool_phys_addr = 0x%lx, pool_size = %llu\n",
                    pool_id, (td_ulong)phys_addr, (td_ulong)pool->pool_phy_addr, pool->pool_size);
        ab_spin_unlock(flags);
        return TD_FALSE;
    }
    ab_spin_unlock(flags);
    return TD_TRUE;
}

/*
 * 从pool中查找phys_addr对应的blk，调用者保证持有AB的自旋锁。
 * 此处不能使用ot_mmz_check_phys_addr，因为其内部使用了信号量，会导致休眠。
 */
static ab_blk_info *ab_find_blk_in_pool(const ab_pool_attr *pool, td_phys_addr_t phys_addr)
{
    td_u32 blk_id;

    if ((phys_addr < pool->pool_phy_addr) || (phys_addr >= pool->pool_phy_addr + pool->pool_size)) {
        ot_trace_ab(OT_DBG_WARN, "id(%u), phys_addr(%#lx), pool_phys_addr(%#lx), pool_size(%llu).\n",
            pool->pool_id, (td_ulong)phys_addr, (td_ulong)pool->pool_phy_addr, pool->pool_size);
        return TD_NULL;
    }
    blk_id = (td_u32)osal_div64_u64(phys_addr - pool->pool_phy_addr, pool->blk_size);
    ot_assert(blk_id < pool->blk_cnt);
    return &pool->blk[blk_id];
}

td_bool ab_is_pid_valid(td_u32 pool_id, td_phys_addr_t phys_addr)
{
    unsigned long flags;
    ab_pool_attr *pool = TD_NULL;
    ab_blk_info *blk = TD_NULL;

    ab_check_initialization_status_return(TD_FALSE);
    ab_check_pool_id_return(pool_id, TD_FALSE);
    ab_spin_lock(flags);

    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool id [%u] does not existed!\n", pool_id);
        ab_spin_unlock(flags);
        return TD_FALSE;
    }

    blk = ab_find_blk_in_pool(pool, phys_addr);
    if (blk == TD_NULL) {
        ab_spin_unlock(flags);
        return TD_FALSE;
    }

    if (ot_mmb_check_mem_share(blk->mem_handle) < 0) {
        ot_trace_ab(OT_DBG_ERR, "pool[%u] is not shared with this process!\n", pool_id);
        ab_spin_unlock(flags);
        return TD_FALSE;
    }

    ab_spin_unlock(flags);
    return TD_TRUE;
}

td_bool ab_is_pool_id_valid(td_u32 pool_id)
{
    unsigned long flags;
    ab_pool_attr *pool = TD_NULL;

    ab_check_initialization_status_return(TD_FALSE);
    ab_check_pool_id_return(pool_id, TD_FALSE);

    ab_spin_lock(flags);
    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "pool id [%u] does not existed!\n", pool_id);
        ab_spin_unlock(flags);
        return TD_FALSE;
    }
    ab_spin_unlock(flags);

    return TD_TRUE;
}

static td_void ab_free_pools_and_blks_buf(td_void)
{
    if (g_blks != TD_NULL) {
        osal_kfree(g_blks);
    }
    if (g_pools != TD_NULL) {
        osal_kfree(g_pools);
    }
    g_blks = TD_NULL;
    g_pools = TD_NULL;
}

static td_s32 ab_init_pool_cfg(td_void)
{
    td_u32 buf_len = g_ab_conf.max_pool_cnt * sizeof(td_void *);

    OSAL_INIT_LIST_HEAD(&g_comm_pools);
    g_pools = (ab_pool_attr **)osal_kmalloc(buf_len, OSAL_GFP_KERNEL);
    g_blks = (ab_blk_info **)osal_kmalloc(buf_len, OSAL_GFP_KERNEL);
    if ((g_pools == TD_NULL) || (g_blks == TD_NULL)) {
        ot_trace_ab(OT_DBG_EMERG, "no memory!\n");
        goto no_memory;
    }

    (td_void)memset_s(g_pools, buf_len, 0, buf_len);
    (td_void)memset_s(g_blks, buf_len, 0, buf_len);

    return TD_SUCCESS;

no_memory:
    ab_free_pools_and_blks_buf();
    return TD_FAILURE;
}

static td_s32 ab_do_ab_init(td_void)
{
    /* just for supplement configure */
    if (osal_sem_down(&g_sema)) {
        return -ERESTARTSYS;
    }

    if (g_pools != TD_NULL) {
        ot_trace_ab(OT_DBG_INFO, "ab_init again!\n");
        osal_sem_up(&g_sema);
        return TD_SUCCESS;
    }

    if (ab_init_pool_cfg() != TD_SUCCESS) {
        osal_sem_up(&g_sema);
        return OT_ERR_AB_NO_MEM;
    }

    ot_trace_ab(OT_DBG_DEBUG, "ab init ok!\n");

    osal_sem_up(&g_sema);

    return TD_SUCCESS;
}

static td_s32 ab_do_ab_exit(td_void)
{
    td_u32 i;
    td_s32 ret;
    /* 增加信号量互斥，防止多线程调度导致destroy_pool()内的s_apst_pools空指针访问bug */
    ret = osal_sem_down(&g_sema);
    if (ret) {
        ot_trace_ab(OT_DBG_ERR, "osal_sem_down error!\n");
        return -ERESTARTSYS;
    }

    if (g_pools == TD_NULL) {
        osal_sem_up(&g_sema);
        ot_trace_ab(OT_DBG_INFO, "ab already exited!\n");
        return TD_SUCCESS;
    }

    if (g_ab_init) {
        osal_sem_up(&g_sema);
        ot_trace_ab(OT_DBG_ERR, "please exit sys first!\n");
        return OT_ERR_AB_NOT_PERM;
    }

    for (i = 0; i < g_ab_conf.max_pool_cnt; i++) {
        if (g_pools[i] != TD_NULL) {
            ret = destroy_pool(g_pools[i]);
            if (ret != TD_SUCCESS) {
                osal_sem_up(&g_sema);
                return ret;
            }
        }
    }

    ret = osal_list_empty(&g_comm_pools);

    ot_assert(ret == TD_TRUE);

    osal_kfree(g_pools);
    osal_kfree(g_blks);
    g_blks = TD_NULL;
    g_pools = TD_NULL;
    osal_sem_up(&g_sema);
    ot_trace_ab(OT_DBG_DEBUG, "ab exited ok!\n");
    return TD_SUCCESS;
}

#ifdef AB_EXTEND_INTF_SUPPORT
td_s32 ab_do_create_pool(ab_ioc_arg *ioc_arg)
{
    td_s32 ret;
    ab_pool_common_info common_info;

    if (ioc_arg->blk_size == 0 || ioc_arg->blk_cnt == 0) {
        ot_trace_ab(OT_DBG_ERR, "blk_size(%llu) or blk_cnt(%u) illegal, should not be 0!\n",
            ioc_arg->blk_size, ioc_arg->blk_cnt);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    if (osal_sem_down(&g_sema)) {
        return -ERESTARTSYS;
    }

    if (g_pools == TD_NULL) {
        OT_TRACE(OT_DBG_ERR, OT_ID_AB, "ab not initialized!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_NOT_READY;
    }

    common_info.blk_cnt = ioc_arg->blk_cnt;
    common_info.blk_size = ioc_arg->blk_size;
    common_info.owner = OT_POOL_OWNER_USER;
    common_info.uid = OT_AB_UID_USER;
    ret = strncpy_s(common_info.buf_name, sizeof(common_info.buf_name), AB_USER_POOL_NAME, strlen(AB_USER_POOL_NAME));
    if (ret != EOK) {
        OT_TRACE(OT_DBG_WARN, OT_ID_AB, "copy pool name failed!\n");
    }
    ret = create_pool(&common_info, &ioc_arg->pool_id, ioc_arg->mmz_name);
    osal_sem_up(&g_sema);
    return ret;
}

td_s32 ab_do_destroy_pool(td_u32 pool_id)
{
    ab_pool_attr *pool = TD_NULL;
    td_u32 cnt = 0;
    td_s32 ret;

    if (osal_sem_down(&g_sema)) {
        return -ERESTARTSYS;
    }

    if (g_pools == TD_NULL) {
        OT_TRACE(OT_DBG_WARN, OT_ID_AB, "ab not initialized!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_NOT_READY;
    }

    if (pool_id >= g_ab_conf.max_pool_cnt) {
        ot_trace_ab(OT_DBG_ERR, "invalid pool id [%u]!\n", pool_id);
        osal_sem_up(&g_sema);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    pool = g_pools[pool_id];
    if (pool == TD_NULL) {
        ot_trace_ab(OT_DBG_ERR, "try to destroy a bot existed pool!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_UNEXIST;
    }
    if (pool->user == TD_FALSE) {
        ot_trace_ab(OT_DBG_ERR, "try to destroy a kernel pool!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_NOT_PERM;
    }

    /*
     * 检查用户是否仍在使用AB，如果是，则禁止用户进行AB POOL的销毁。
     * AB销毁引起VENC内部ASSERT
     * 备注: 当前修改主要确保对稳定性的影响最小。后续优化可以考虑
     * 这段代码下沉到destroy_pool内部，减少其他模块重复检查的冗余。
     */
    if (ab_inquire_pool_busy_blk_cnt(pool_id, &cnt) != TD_SUCCESS) {
        osal_sem_up(&g_sema);
        return OT_ERR_AB_NOT_PERM;
    } else {
        if ((cnt != 0) && (!g_ab_force_exit)) {
            osal_sem_up(&g_sema);
            ot_trace_ab(OT_DBG_ERR, "someone is using ab now, please make sure to release ab block first!\n");
            return OT_ERR_AB_NOT_PERM;
        }
    }

    ret = destroy_pool(pool);
    osal_sem_up(&g_sema);

    return ret;
}

td_s32 ab_do_handle_to_phys_addr(ot_ab_blk handle, td_phys_addr_t *phys_addr)
{
    if (osal_sem_down(&g_sema)) {
        return -ERESTARTSYS;
    }

    if (g_pools == TD_NULL) {
        *phys_addr = TD_NULL;
        ot_trace_ab(OT_DBG_WARN, "ab not initialized!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_NOT_READY;
    }

    if (ab_hdle_to_pool_id(handle) >= g_ab_conf.max_pool_cnt) {
        *phys_addr = TD_NULL;
        ot_trace_ab(OT_DBG_ERR, "bad argument!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    if ((g_pools[ab_hdle_to_pool_id(handle)] == TD_NULL) ||
        (ab_handle_to_blk_id(handle) >= g_pools[ab_hdle_to_pool_id(handle)]->blk_cnt)) {
        *phys_addr = TD_NULL;
        ot_trace_ab(OT_DBG_ERR, "bad argument!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    *phys_addr = ab_handle_to_phys(handle);

    osal_sem_up(&g_sema);

    return TD_SUCCESS;
}

td_s32 ab_do_handle_to_pool_id(ot_ab_blk handle, ot_ab_pool *pool_id)
{
    if (osal_sem_down(&g_sema)) {
        return -ERESTARTSYS;
    }

    if (g_pools == TD_NULL) {
        *pool_id = OT_AB_INVALID_POOL_ID;
        ot_trace_ab(OT_DBG_WARN, "ab not initialized!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_NOT_READY;
    }

    if (ab_hdle_to_pool_id(handle) >= g_ab_conf.max_pool_cnt) {
        *pool_id = OT_AB_INVALID_POOL_ID;
        ot_trace_ab(OT_DBG_ERR, "bad argument!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    if ((g_pools[ab_hdle_to_pool_id(handle)] == TD_NULL) ||
        (ab_handle_to_blk_id(handle) >= g_pools[ab_hdle_to_pool_id(handle)]->blk_cnt)) {
        *pool_id = OT_AB_INVALID_POOL_ID;
        ot_trace_ab(OT_DBG_ERR, "bad argument!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    *pool_id = ab_hdle_to_pool_id(handle);

    osal_sem_up(&g_sema);

    return TD_SUCCESS;
}

td_s32 ab_do_inquire_user_cnt(ot_ab_blk handle, td_u32 *user_cnt)
{
    if (osal_sem_down(&g_sema)) {
        return -ERESTARTSYS;
    }

    if (g_pools == TD_NULL) {
        ot_trace_ab(OT_DBG_WARN, "ab not initialized!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_NOT_READY;
    }

    if (ab_hdle_to_pool_id(handle) >= g_ab_conf.max_pool_cnt) {
        *user_cnt = OT_AB_INVALID_HANDLE;
        ot_trace_ab(OT_DBG_ERR, "bad argument!\n");
        osal_sem_up(&g_sema);
        return OT_AB_INVALID_HANDLE;
    }

    if ((g_pools[ab_hdle_to_pool_id(handle)] == TD_NULL) ||
        (ab_handle_to_blk_id(handle) >= g_pools[ab_hdle_to_pool_id(handle)]->blk_cnt)) {
        *user_cnt = OT_AB_INVALID_HANDLE;
        ot_trace_ab(OT_DBG_ERR, "bad argument!\n");
        osal_sem_up(&g_sema);
        return OT_AB_INVALID_HANDLE;
    }

    *user_cnt = ab_inquire_user_cnt(handle);
    osal_sem_up(&g_sema);

    return TD_SUCCESS;
}

static int ab_ioctl_create_pool(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    ot_unused(private_data);
    ab_check_null_ptr_return(arg);
    return ab_do_create_pool((ab_ioc_arg *)arg);
}

static int ab_ioctl_destroy_pool(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    ot_unused(private_data);
    ab_check_null_ptr_return(arg);
    return ab_do_destroy_pool(*(td_u32 *)arg);
}

static int ab_ioctl_phys_addr_to_handle(unsigned int cmd, void *arg, void *private_data)
{
    td_phys_addr_t *phy_addr = (td_phys_addr_t *)arg;
    ot_unused(cmd);
    ot_unused(private_data);
    ab_check_null_ptr_return(phy_addr);
    osal_sem_down(&g_sema);
    *phy_addr = ab_phy_to_handle(*phy_addr);
    osal_sem_up(&g_sema);
    return TD_SUCCESS;
}

static int ab_ioctl_handle_to_phys_addr(unsigned int cmd, void *arg, void *private_data)
{
    ot_ab_blk handle;
    ot_unused(cmd);
    ot_unused(private_data);
    ab_check_null_ptr_return(arg);
    handle = *(ot_ab_blk *)arg;
    return ab_do_handle_to_phys_addr(handle, (td_phys_addr_t *)arg);
}

static int ab_ioctl_handle_to_pool_id(unsigned int cmd, void *arg, void *private_data)
{
    ot_ab_blk handle;
    ot_unused(cmd);
    ot_unused(private_data);
    ab_check_null_ptr_return(arg);
    handle = *(ot_ab_blk *)arg;
    return ab_do_handle_to_pool_id(handle, (ot_ab_pool *)arg);
}

static int ab_ioctl_handle_to_user_cnt(unsigned int cmd, void *arg, void *private_data)
{
    ot_ab_blk handle;
    ot_unused(cmd);
    ot_unused(private_data);
    ab_check_null_ptr_return(arg);
    handle = *(ot_ab_blk *)arg;
    return ab_do_inquire_user_cnt(handle, (td_u32 *)arg);
}
#endif

static int ab_ioctl_get_pool_info(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_unused(cmd);
    ot_unused(private_data);
    ab_check_null_ptr_return(arg);
    osal_sem_down(&g_sema);
    /* 获取pool的物理地址和缓冲池大小 */
    ret = ab_get_pool_info((ab_pool_info *)arg);
    osal_sem_up(&g_sema);
    return ret;
}

#ifdef AB_EXTEND_INTF_SUPPORT
static int ab_ioctl_query_user_cnt(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_u32 pool_id;
    ot_unused(cmd);
    ot_unused(private_data);
    ab_check_null_ptr_return(arg);
    osal_sem_down(&g_sema);

    if (g_pools == TD_NULL) {
        OT_TRACE(OT_DBG_WARN, OT_ID_AB, "ab not initialized!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_NOT_READY;
    }

    pool_id = *(td_u32 *)arg;
    if ((pool_id >= g_ab_conf.max_pool_cnt) || !g_pools[pool_id]) {
        *(td_u32 *)arg = TD_NULL;
        ot_trace_ab(OT_DBG_ERR, "bad argument!\n");
        osal_sem_up(&g_sema);
        return OT_ERR_AB_ILLEGAL_PARAM;
    }

    ret = ab_inquire_pool_user_cnt(pool_id, OT_AB_UID_USER, (td_u32 *)arg);
    osal_sem_up(&g_sema);

    return ret;
}
#endif

static int ab_ioctl_init_pool(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    ot_unused(private_data);
    ot_unused(arg);
    ab_do_ab_init();
    return TD_SUCCESS;
}

static int ab_ioctl_exit_pool(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    ot_unused(private_data);
    ot_unused(arg);
    ab_do_ab_exit();
    return TD_SUCCESS;
}

static osal_ioctl_cmd g_ab_ioctl_cmd_list[] = {
#ifdef AB_EXTEND_INTF_SUPPORT
    { AB_CREATE_CTRL, ab_ioctl_create_pool },
    { AB_DESTROY_CTRL, ab_ioctl_destroy_pool },
    { AB_PHYS2H_CTRL, ab_ioctl_phys_addr_to_handle },
    { AB_H2PHYS_CTRL, ab_ioctl_handle_to_phys_addr },
    { AB_H2POOL_CTRL, ab_ioctl_handle_to_pool_id },
    { AB_H2USERCNT_CTRL, ab_ioctl_handle_to_user_cnt },
    { AB_QRY_USER_CTRL, ab_ioctl_query_user_cnt },
#endif
    { AB_GET_INFO_CTRL, ab_ioctl_get_pool_info },
    { AB_INIT_POOL_CTRL, ab_ioctl_init_pool },
    { AB_EXIT_POOL_CTRL, ab_ioctl_exit_pool },
};

static td_s32 ab_open(td_void *data)
{
    ot_unused(data);
    return 0;
}

static td_s32 ab_close(td_void *data)
{
    ot_unused(data);
    return 0;
}

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
static void ab_show_blk_by_module_pool(struct osal_proc_dir_entry *s, ab_pool_attr *pool)
{
    td_u32 k;
    ab_blk_info *blk = TD_NULL;
    struct osal_list_head *pos = TD_NULL;

    /* do not change the order, OT_AB_UID_COMMON not print! */
    td_char *apc_user_name[OT_AB_MAX_USER] = {
        "ai    ", "aenc  ", "user  "
    };

    osal_seq_printf(s->seqfile, "blk   ");
    for (k = 0; k < OT_AB_MAX_USER; k++) {
        if (!apc_user_name[k]) {
            continue;
        }
        osal_seq_printf(s->seqfile, "%6s", apc_user_name[k]);
    }
    osal_seq_printf(s->seqfile, "\n");

    osal_list_for_each(pos, &pool->busy) {
        blk = osal_list_entry(pos, ab_blk_info, list);
        osal_seq_printf(s->seqfile, "%-6u", blk->blk_id);

        for (k = 0; k < OT_AB_MAX_USER; k++) {
            osal_seq_printf(s->seqfile, "%-6u", blk->user_cnt[k]);
            if (blk->user_cnt[k] > 0) {
                pool->user_cnt_sum[k]++;
            }
        }
        osal_seq_printf(s->seqfile, "\n");
    }

    osal_seq_printf(s->seqfile, "sum   ");
    for (k = 0; k < OT_AB_MAX_USER; k++) {
        osal_seq_printf(s->seqfile, "%-6u", pool->user_cnt_sum[k]);
        pool->user_cnt_sum[k] = 0;
    }
    osal_seq_printf(s->seqfile, "\n");
}

static void ab_proc_show_module_pool(struct osal_proc_dir_entry *s)
{
    td_u32 i, j;
    unsigned long flags;
    ab_pool_attr *pool = TD_NULL;
    struct osal_list_head *pos = TD_NULL;

    /* module common pool configure proc show */
    for (i = 0, j = 0; i < g_ab_conf.max_pool_cnt; i++) {
        ab_spin_lock(flags);
        if (g_pools[i] == TD_NULL) {
            ab_spin_unlock(flags);
            continue;
        }

        pool = g_pools[i];
        j = 0;
        osal_list_for_each(pos, &pool->free) {
            j++;
        }
        osal_seq_printf(s->seqfile, "----------------------------------------%s----------------"
            "----------------------------------------------------------------\n", pool->ac_pool_name);
        osal_seq_printf(s->seqfile, "%-8s" "%-20s" "%-20s" "%-8s" "%-7s" "%-10s" "%-8s" "%-8s" "%-8s" "\n",
            "pool_id", "phys_addr", "virt_addr", "is_comm", "owner", "blk_sz", "blk_cnt", "free", "min_free");
        osal_seq_printf(s->seqfile, "%-8u" "0x%-18lx" "0x%-18lx" "%-8d" "%-7d" "%-10llu" "%-8d" "%-8u" "%-8u" "\n",
            pool->pool_id, (td_ulong)pool->pool_phy_addr, (td_ulong)(td_uintptr_t)pool->pool_vir_addr,
            pool->is_comm_pool, pool->pool_owner, pool->blk_size, pool->blk_cnt,
            pool->free_blk_cnt, pool->min_free_blk_cnt);

        if (j == pool->blk_cnt) {
            ab_spin_unlock(flags);
            continue;
        }

        ab_show_blk_by_module_pool(s, pool);

        ab_spin_unlock(flags);
    }
}

static td_s32 ab_proc_show(struct osal_proc_dir_entry *s)
{
    td_u32 i;
    unsigned long flags;
    ab_pool_attr *pool = TD_NULL;
    td_u32 cnt = 0;

    osal_seq_printf(s->seqfile, "\n[AB] Version: [" OT_MPP_VERSION "], Build Time["__DATE__", "__TIME__"]\n");
    osal_seq_printf(s->seqfile, "\n");

    osal_seq_printf(s->seqfile, "----------------------------------------ab pub config---------------------"
        "----------------------------------------------\n");

    if (osal_sem_down(&g_sema)) {
        return -ERESTARTSYS;
    }

    if (g_pools == TD_NULL) {
        osal_sem_up(&g_sema);
        return 0;
    }

    ab_spin_lock(flags);
    for (i = 0; i < g_ab_conf.max_pool_cnt; i++) {
        if (g_pools[i] == TD_NULL) {
            continue;
        }
        pool = g_pools[i];
        cnt += pool->blk_cnt;
    }
    ab_spin_unlock(flags);

    osal_seq_printf(s->seqfile, "max_pool_cnt" "  ab_cnt" "\n");
    osal_seq_printf(s->seqfile, "%12d" "%8d" "\n", g_ab_conf.max_pool_cnt, cnt);

    ab_proc_show_module_pool(s);

    osal_sem_up(&g_sema);
    osal_seq_printf(s->seqfile, "\n");

    return 0;
}
#endif

static osal_fileops g_file_op = {
    .open = ab_open,
    .release = ab_close,
    .cmd_list = g_ab_ioctl_cmd_list,
    .cmd_cnt = sizeof(g_ab_ioctl_cmd_list) / sizeof(g_ab_ioctl_cmd_list[0]),
};

static osal_dev *g_ab_umap_dev = TD_NULL;

static td_s32 ab_init(td_void *p)
{
    ot_unused(p);
    g_ab_init = TD_TRUE;
    return TD_SUCCESS;
}

static td_void ab_exit(td_void)
{
    g_ab_init = TD_FALSE;
    return;
}

static td_u32 ab_get_ver_magic(td_void)
{
    return VERSION_MAGIC;
}

static ab_export_func g_export_funcs = {
    .pfn_ab_create_pool = ab_create_pool,
    .pfn_ab_destroy_pool = ab_destroy_pool,
    .pfn_ab_get_blk_by_pool_id = ab_get_blk_by_pool_id,
    .pfn_ab_get_pool_info = ab_get_pool_info,
    .pfn_ab_phy_to_handle = ab_phy_to_handle,
    .pfn_ab_handle_to_pool_id = ab_handle_to_pool_id,
    .pfn_ab_handle_to_kern = ab_handle_to_kern,
    .pfn_ab_handle_to_phys = ab_handle_to_phys,
    .pfn_ab_user_add = ab_user_add,
    .pfn_ab_user_sub = ab_user_sub,
    .pfn_ab_inquire_user_cnt = ab_inquire_user_cnt,
    .pfn_ab_is_pool_id_valid = ab_is_pool_id_valid,
    .pfn_ab_is_blk_valid = ab_is_blk_valid,
    .pfn_ab_is_pid_valid = ab_is_pid_valid,
    .pfn_ab_inquire_pool_user_cnt = ab_inquire_pool_user_cnt,
};

static umap_module g_ab_module = {
    .mod_id = OT_ID_AB,
    .mod_name = OT_MPP_MOD_AB,

    .pfn_init = ab_init,
    .pfn_exit = ab_exit,
    .pfn_ver_checker = ab_get_ver_magic,

    .export_funcs = &g_export_funcs,
    .data = TD_NULL,
};

static td_s32 ab_default_init(td_void)
{
    (td_void)memset_s(&g_ab_conf, sizeof(g_ab_conf), 0, sizeof(g_ab_conf));
    g_pools = TD_NULL;
    g_blks = TD_NULL;
    g_ab_conf.max_pool_cnt = OT_AB_MAX_POOLS;

    if (osal_sem_init(&g_sema, 1) < 0) {
        ot_trace_ab(OT_DBG_EMERG, "sema init failed!\n");
        return TD_FAILURE;
    }

    /* 初始化自旋锁 */
    if (osal_spin_lock_init(&g_ab_spin_lock) < 0) {
        osal_sem_destroy(&g_sema);
        ot_trace_ab(OT_DBG_EMERG, "spinlock init failed!\n");
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

td_s32 ab_module_init(td_void)
{
    td_s32 ret;
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_proc_entry *proc = TD_NULL;
#endif
    g_ab_umap_dev = osal_dev_create(UMAP_DEVNAME_AB_BASE);
    if (g_ab_umap_dev == TD_NULL) {
        ot_trace_ab(OT_DBG_EMERG, "ab createdev failed!\n");
        goto fail0;
    }
    g_ab_umap_dev->fops = &g_file_op;
    g_ab_umap_dev->minor = UMAP_AB_MINOR_BASE;
    ret = osal_dev_register(g_ab_umap_dev);
    if (ret != TD_SUCCESS) {
        ot_trace_ab(OT_DBG_EMERG, "ab register device failed with 0x%x!\n", ret);
        goto fail1;
    }
    if (cmpi_register_module(&g_ab_module)) {
        ot_trace_ab(OT_DBG_EMERG, "ab register module failed!\n");
        goto fail2;
    }

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    /* create proc interface */
    proc = osal_create_proc_entry(PROC_ENTRY_AB, TD_NULL);
    if (proc == TD_NULL) {
        ot_trace_ab(OT_DBG_EMERG, "ab register module failed!\n");
        goto fail3;
    }

    proc->read = ab_proc_show;
#endif
    /* 初始化默认参数, 自旋锁 */
    if (ab_default_init() != TD_SUCCESS) {
        goto fail4;
    }

    ot_trace_ab(OT_DBG_INFO, "ab init ok!\n");
    return TD_SUCCESS;

fail4:
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(PROC_ENTRY_AB, TD_NULL);
fail3:
#endif
    cmpi_unregister_module(OT_ID_AB);
fail2:
    osal_dev_unregister(g_ab_umap_dev);
fail1:
    osal_dev_destroy(g_ab_umap_dev);
    g_ab_umap_dev = TD_NULL;
fail0:
    osal_printk("ab init fail!\n");
    return TD_FAILURE;
}

td_s32 ab_module_exit(td_void)
{
    cmpi_unregister_module(OT_ID_AB);
    osal_remove_proc_entry(PROC_ENTRY_AB, TD_NULL);

    osal_dev_unregister(g_ab_umap_dev);
    osal_dev_destroy(g_ab_umap_dev);

    if (ab_do_ab_exit() != TD_SUCCESS) {
        ot_trace_ab(OT_DBG_ERR, "ab exit failed!\n");
    } else {
        ot_trace_ab(OT_DBG_INFO, "ab exit ok!\n");
    }

    osal_sem_destroy(&g_sema);
    osal_spin_lock_destroy(&g_ab_spin_lock);

    return TD_SUCCESS;
}
