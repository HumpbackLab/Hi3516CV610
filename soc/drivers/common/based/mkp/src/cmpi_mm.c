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
#include "mmz.h"
#include "ot_debug.h"
#include "ot_common.h"
#include "mm_ext.h"

td_phys_addr_t cmpi_mmz_malloc(const mm_malloc_param *param)
{
    ot_mmb_t *mmb = NULL;
    ot_mmz_alloc_para_in para_in = {0};

    if (param == NULL) {
        return 0;
    }

    para_in.mmz_name = param->mmz_name;
    para_in.buf_name = param->buf_name;
    para_in.size = param->size;
    para_in.kernel_only = param->kernel_only;

    mmb = ot_mmb_alloc(&para_in);
    if (mmb == NULL) {
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "mmz malloc failed!\n");
        return 0;
    }

    return ot_mmb_phys(mmb);
}

td_void cmpi_mmz_free(td_phys_addr_t phys_addr, td_void *virt_addr)
{
    if (virt_addr != NULL) {
        ot_mmb_t *mmb = ot_mmb_getby_kvirt(virt_addr);
        if (mmb != NULL) {
            ot_mmb_unmap(mmb);
        }
    }

    if (phys_addr != 0) {
        ot_mmb_freeby_phys((td_ulong)phys_addr);
    }
}

td_void *cmpi_remap_cached(td_phys_addr_t phys_addr, td_ulong size)
{
    td_u32 diff;
    td_phys_addr_t page_phy;
    td_u8 *page_addr;
    td_ulong page_size;

    /* the mmap address should align with page */
    page_phy = (td_phys_addr_t)(phys_addr & 0xfffffffffffff000ULL);
    diff = (td_u32)(phys_addr - page_phy);

    if (diff != 0 && size > size + diff - 1) {
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "size(0x%lx) err!\n", size);
        return NULL;
    }

    /* the mmap size should be multiples of 1024 */
    page_size = ((size + diff - 1) & 0xfffff000UL) + 0x1000;

    page_addr = ot_mmf_map2kern_cache((td_ulong)page_phy, (td_s32)page_size);
    if (page_addr == NULL) {
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "phy(0x%lx) size(0x%lx) map cache err!\n", (td_ulong)page_phy, page_size);
        return NULL;
    }

    return (page_addr + diff);
}

td_void *cmpi_remap_nocache(td_phys_addr_t phys_addr, td_ulong size)
{
    td_u32 diff;
    td_phys_addr_t page_phy;
    td_u8 *page_addr;
    td_ulong page_size;

    /* the mmap address should align with page */
    page_phy = (td_phys_addr_t)(phys_addr & 0xfffffffffffff000ULL);
    diff = (td_u32)(phys_addr - page_phy);

    /* the mmap size should be multiples of 1024 */
    page_size = ((size + diff - 1) & 0xfffff000UL) + 0x1000;

    page_addr = ot_mmf_map2kern_nocache((td_ulong)page_phy, (td_s32)page_size);
    if (page_addr == NULL) {
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "phy(0x%lx) size(0x%lx) map nocache err!\n", (td_ulong)page_phy, page_size);
        return NULL;
    }

    return (page_addr + diff);
}

td_void cmpi_unmap(td_void *virt_addr)
{
    ot_mmf_unmap(virt_addr);
}

td_s32 cmpi_mmz_malloc_nocache(const mm_malloc_param *param, td_phys_addr_t *phys_addr, td_void **virt_addr)
{
    ot_mmb_t *mmb = NULL;
    ot_mmz_alloc_para_in para_in = {0};

    if (param == NULL || phys_addr == NULL || virt_addr == NULL) {
        return TD_FAILURE;
    }

    para_in.mmz_name = param->mmz_name;
    para_in.buf_name = param->buf_name;
    para_in.size = param->size;
    para_in.kernel_only = param->kernel_only;

    mmb = ot_mmb_alloc(&para_in);
    if (mmb == NULL) {
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "mmz malloc failed!\n");
        return TD_FAILURE;
    }

    /* the buffer allocated by mmz is 4k align */
    *virt_addr = ot_mmb_map2kern(mmb);
    if (*virt_addr == NULL) {
        ot_mmb_free(mmb);
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "mmz remap no cache failed!\n");
        return TD_FAILURE;
    }
    *phys_addr = ot_mmb_phys(mmb);

    return TD_SUCCESS;
}

td_s32 cmpi_mmz_malloc_cached(const mm_malloc_param *param, td_phys_addr_t *phys_addr, td_void **virt_addr)
{
    ot_mmb_t *mmb = NULL;
    ot_mmz_alloc_para_in para_in = {0};

    if (param == NULL || phys_addr == NULL || virt_addr == NULL) {
        return TD_FAILURE;
    }

    para_in.mmz_name = param->mmz_name;
    para_in.buf_name = param->buf_name;
    para_in.size = param->size;
    para_in.kernel_only = param->kernel_only;

    mmb = ot_mmb_alloc(&para_in);
    if (mmb == NULL) {
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "mmz malloc failed!\n");
        return TD_FAILURE;
    }

    /* the buffer allocated by mmz is 4k align */
    *virt_addr = ot_mmb_map2kern_cached(mmb);
    if (*virt_addr == NULL) {
        ot_mmb_free(mmb);
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "mmz remap cache failed!\n");
        return TD_FAILURE;
    }
    *phys_addr = ot_mmb_phys(mmb);

    return TD_SUCCESS;
}

td_s32 cmpi_check_mmz_phy_addr(td_phys_addr_t phys_addr, td_ulong len)
{
    /* if address in mmz of current system */
    if (ot_is_phys_in_mmz((td_ulong)phys_addr, len) != 0) {
        /* if in other system */
        if (ot_map_mmz_check_phys((td_ulong)phys_addr, len) != 0) {
            return TD_FAILURE;
        }
    }

    return TD_SUCCESS;
}

td_void cmpi_dcache_region_wb(td_void *virt_addr, td_phys_addr_t phys_addr, td_ulong len)
{
    osal_dcache_region_wb(virt_addr, phys_addr, len);
}

td_s32 cmpi_invalid_cache_byaddr(td_void *virt_addr, td_phys_addr_t phys_addr, td_ulong len)
{
    return ot_mmb_invalid_cache_byaddr(virt_addr, phys_addr, len);
}

td_void *cmpi_mmz_phys_to_handle(td_phys_addr_t phys_addr)
{
    ot_mmb_t *mmb = NULL;
    td_ulong offset = 0;
    mmb = ot_mmb_getby_phys_2(phys_addr, &offset);
    if (mmb == NULL) {
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "get mmb failed!\n");
    }
    ot_unused(offset);
    return (td_void *)mmb;
}
