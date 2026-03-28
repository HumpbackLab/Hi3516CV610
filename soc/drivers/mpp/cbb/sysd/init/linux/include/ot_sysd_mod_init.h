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
#ifndef OT_SYS_MOD_INIT_H
#define OT_SYS_MOD_INIT_H

#include "ot_type.h"

#ifdef __cplusplus
extern "C" {
#endif /* end of #ifdef __cplusplus */

td_void sys_set_reg_by_dts(td_bool is_reg_by_dts);

td_void sys_set_crg_base_addr(td_void *crg_base_addr);

td_void sys_set_sys_base_addr(td_void *sys_base_addr);

td_void sys_set_ddr0_base_addr(td_void *ddr0_base_addr);

td_void sys_set_misc_base_addr(td_void *misc_base_addr);

td_s32 sys_do_mod_init(td_void);

td_void sys_do_mod_exit(td_void);

#ifdef __cplusplus
}
#endif /* end of #ifdef __cplusplus */
#endif /* end of #ifndef OT_SYS_MOD_INIT_H */
