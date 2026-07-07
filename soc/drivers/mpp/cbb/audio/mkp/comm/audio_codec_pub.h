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

#ifndef AUDIO_CODEC_PUB_H
#define AUDIO_CODEC_PUB_H

#include "ot_common.h"
#include "ot_common_aio.h"

static inline td_char *audio_print_boolean(td_bool value)
{
    return (value) ? "y" : "n";
}

td_char *audio_print_pt(ot_payload_type type);

td_char *audio_print_adpcm_type(ot_adpcm_type adpcm_type);

td_char *audio_print_g726_bps(ot_g726_bps g726bps);

static inline td_char *audio_print_decode_mode(td_bool stream)
{
    if (stream == TD_TRUE) {
        return "stream";
    } else if (stream == TD_FALSE) {
        return "packet";
    } else {
        return "NULL";
    }
}

#endif /* end of #ifndef AUDIO_CODEC_PUB_H */
