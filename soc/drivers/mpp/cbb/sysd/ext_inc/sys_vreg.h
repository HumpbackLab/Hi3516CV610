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

#ifndef SYS_VREG_H
#define SYS_VREG_H

#include "ot_common.h"

#ifdef __cplusplus
extern "C" {
#endif

td_s32 sys_vreg_init(td_void);
td_void sys_vreg_exit(td_void);

td_u32 sys_vreg_read(td_u32 addr, td_u32 bytes);
td_s32 sys_vreg_write(td_u32 addr, td_u32 value, td_u32 bytes);

td_u32 sys_vreg_get_addr(td_void);

#ifdef __cplusplus
}
#endif

#endif /* end of #ifndef SYS_VREG_H */
