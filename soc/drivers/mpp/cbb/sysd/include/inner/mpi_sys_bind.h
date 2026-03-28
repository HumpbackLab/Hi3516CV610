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

#ifndef MPI_SYS_BIND_H
#define MPI_SYS_BIND_H

#include "ot_common.h"
#include "ot_common_sys.h"
#include "sys_ext.h"

#ifdef __cplusplus
extern "C" {
#endif

#define mpi_sys_bind_check_null_ptr_return(ptr)                     \
    do {                                                            \
        td_s32 _ret = mpi_sys_bind_check_null((td_void *)(ptr));    \
        if (_ret != TD_SUCCESS) {                                   \
            return _ret;                                            \
        }                                                           \
    } while (0)

td_s32 mpi_sys_bind_init(td_void);
td_void mpi_sys_bind_exit(td_void);

td_s32 mpi_sys_bind(const ot_mpp_chn *src_chn, const ot_mpp_chn *dest_chn);
td_s32 mpi_sys_unbind(const ot_mpp_chn *src_chn, const ot_mpp_chn *dest_chn);

td_s32 mpi_sys_get_bind_by_dest(const ot_mpp_chn *dest_chn, ot_mpp_chn *src_chn);
td_s32 mpi_sys_get_bind_by_src(const ot_mpp_chn *src_chn, ot_mpp_bind_dst *bind_src);

/* sender */
td_s32 mpi_sys_bind_register_sender(const bind_sender_info *info);
td_s32 mpi_sys_bind_unregister_sender(ot_mod_id mod_id);
td_s32 mpi_sys_bind_send_data(ot_mpp_chn *bind_chn, td_bool block, mpp_data_type data_type, td_void *pv_data);

/* receiver */
td_s32 mpi_sys_bind_register_receiver(const bind_receiver_info *info);
td_s32 mpi_sys_bind_unregister_receiver(ot_mod_id mod_id);

td_s32 mpi_sys_bind_check_null(const td_void *ptr);

#ifdef __cplusplus
}
#endif

#endif /* MPI_SYS_BIND_H */
