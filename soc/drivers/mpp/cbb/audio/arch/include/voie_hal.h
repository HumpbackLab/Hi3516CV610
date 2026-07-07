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

#ifndef VOIE_HAL_H
#define VOIE_HAL_H

#include "voie_reg.h"

td_s32 voie_hal_init(td_void);

td_void voie_hal_exit(td_void);

td_void voie_hal_set_clk(td_bool enable);

td_void voie_hal_get_int_status(td_u32 *int_status);

td_void voie_hal_clear_int_status(td_void);

td_void voie_hal_start(td_u32 phys_addr);

td_void voie_hal_set_g726_state(td_u32 *g726_state);

td_void voie_hal_set_adpcm_state(td_u32 *adpcm_state);

#endif /* end of VOIE_HAL_H */

