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

#ifndef MKP_AB_H
#define MKP_AB_H

#include "osal_ioctl.h"
#include "ot_common.h"
#include "ot_common_ab_inner.h"
#include "mkp_ioctl.h"
#include "ab_ext.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    td_u32 pool_id;
    td_u64 blk_size;
    td_u32 blk_cnt;
    td_u32 blk_handle;
    td_bool is_comm_pool;
    td_char mmz_name[OT_MAX_MMZ_NAME_LEN];
} ab_ioc_arg;

typedef enum {
    IOC_NR_AB_CREATE = 1,
    IOC_NR_AB_DESTROY,

    IOC_NR_AB_PHYS2H,
    IOC_NR_AB_H2PHYS,
    IOC_NR_AB_H2POOL,
    IOC_NR_AB_H2USERCNT,

    IOC_NR_AB_INITCPOOL,
    IOC_NR_AB_EXITCPOOL,

    IOC_NR_AB_GETINFO,
    IOC_NR_AB_QRYUSER,
} ioc_nr_ab;

#define AB_CREATE_CTRL              _IOWR(IOC_TYPE_AB, IOC_NR_AB_CREATE, ab_ioc_arg)
#define AB_DESTROY_CTRL             _IOWR(IOC_TYPE_AB, IOC_NR_AB_DESTROY, td_u32)

#define AB_PHYS2H_CTRL              _IOWR(IOC_TYPE_AB, IOC_NR_AB_PHYS2H, td_phys_addr_t)
#define AB_H2PHYS_CTRL              _IOWR(IOC_TYPE_AB, IOC_NR_AB_H2PHYS, td_phys_addr_t)
#define AB_H2POOL_CTRL              _IOWR(IOC_TYPE_AB, IOC_NR_AB_H2POOL, td_u32)
#define AB_H2USERCNT_CTRL           _IOWR(IOC_TYPE_AB, IOC_NR_AB_H2USERCNT, td_u32)

#define AB_INIT_POOL_CTRL           _IO(IOC_TYPE_AB, IOC_NR_AB_INITCPOOL)
#define AB_EXIT_POOL_CTRL           _IO(IOC_TYPE_AB, IOC_NR_AB_EXITCPOOL)

#define AB_GET_INFO_CTRL            _IOWR(IOC_TYPE_AB, IOC_NR_AB_GETINFO, ab_pool_info)
#define AB_QRY_USER_CTRL            _IOWR(IOC_TYPE_AB, IOC_NR_AB_QRYUSER, td_u32)

#ifdef __cplusplus
}
#endif

#endif /* MKP_AB_H */
