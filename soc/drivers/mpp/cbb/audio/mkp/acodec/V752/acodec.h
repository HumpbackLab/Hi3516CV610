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

#ifndef ACODEC_H
#define ACODEC_H

#include "ot_acodec.h"
#include "acodec_def.h"
#include "ot_common_aio.h"

td_u32 acodec_hal_read_reg(td_u32 offset);
td_void acodec_hal_write_reg(td_u32 offset, td_u32 value);

ot_acodec_fs acodec_get_i2s1_fs_sel(td_void);

td_u32 acodec_get_init_mode(td_void);

acodec_power_state acodec_get_power_state(td_void);

ot_audio_sample_rate acodec_get_tune_rate(td_void);

#endif /* End of #ifndef ACODEC_H */
