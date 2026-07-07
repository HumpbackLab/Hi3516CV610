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

#ifndef ACODEC_EXT_H
#define ACODEC_EXT_H

#include "ot_common.h"
#include "ot_common_aio.h"
#include "mod_ext.h"

typedef struct {
    td_void (*pfn_acodec_set_i2s_rate)(ot_audio_sample_rate i2s_rate);
} acodec_export_func;

#define ckfn_acodec_entry() check_func_entry(OT_ID_ACODEC)

#define ckfn_acodec_set_i2s_rate() \
    (func_entry(acodec_export_func, OT_ID_ACODEC)->pfn_acodec_set_i2s_rate != NULL)
#define call_acodec_set_i2s_rate(i2s_rate) \
    func_entry(acodec_export_func, OT_ID_ACODEC)->pfn_acodec_set_i2s_rate(i2s_rate)

#endif /* ACODEC_EXT_H */
