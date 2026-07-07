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

#ifndef VOIE_DRV_H
#define VOIE_DRV_H

#include "ot_type.h"
#include "ot_common.h"

#include "ot_common_aenc.h"

#include "voie_hal.h"

typedef enum {
    VOIE_CODE_TYPE_NONE = 0,
    VOIE_CODE_G711A = 1,
    VOIE_CODE_G711U = 2,
    VOIE_CODE_ADPCM_DIV4 = 3,
    VOIE_CODE_G726_16KBPS = 4,
    VOIE_CODE_G726_24KBPS = 5,
    VOIE_CODE_G726_32KBPS = 6,
    VOIE_CODE_G726_40KBPS = 7,
    VOIE_CODE_MEIDA_G726_16KBPS = 0x24,
    VOIE_CODE_MEIDA_G726_24KBPS = 0x25,
    VOIE_CODE_MEIDA_G726_32KBPS = 0x26,
    VOIE_CODE_MEIDA_G726_40KBPS = 0x27,
    VOIE_CODE_ADPCM_ORG_DIV4 = 0x43,
    VOIE_CODE_TYPE_BUTT,
} voie_code_type;

td_s32 _voie_get_type(const ot_aenc_chn_attr *chn_attr, voie_code_type *voie_type);

td_s32 voie_drv_init(td_void);

td_void voie_drv_exit(td_void);

td_void voie_drv_set_clk(td_bool enable);

td_void voie_drv_get_int_status(td_u32 *int_status);

td_void voie_drv_clear_int_status(td_void);

td_void voie_drv_start(td_u32 phys_addr);

td_void voie_drv_set_g726_state(td_u32 *g726_state);

td_void voie_drv_set_adpcm_state(td_u32 *adpcm_state);

#endif /* end of VOIE_DRV_H */
