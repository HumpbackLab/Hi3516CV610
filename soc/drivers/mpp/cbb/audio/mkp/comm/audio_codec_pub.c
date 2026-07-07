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

#include "audio_codec_pub.h"

td_char *audio_print_pt(ot_payload_type type)
{
    if (type == OT_PT_G711A) {
        return "g711a";
    } else if (type == OT_PT_G711U) {
        return "g711u";
    } else if (type == OT_PT_ADPCMA) {
        return "adpcm";
    } else if (type == OT_PT_G726) {
        return "g726";
    } else if (type == OT_PT_AMR) {
        return "amrnb";
    } else if (type == OT_PT_AMRWB) {
        return "amrwb";
    } else if (type == OT_PT_AAC) {
        return "aac";
    } else if (type == OT_PT_LPCM) {
        return "lpcm";
    } else if (type == OT_PT_MP3) {
        return "mp3";
    } else if (type == OT_PT_OPUS) {
        return "opus";
    } else {
        return " ";
    }
}

td_char *audio_print_adpcm_type(ot_adpcm_type adpcm_type)
{
    if (adpcm_type == OT_ADPCM_TYPE_DVI4) {
        return "dvi4";
    } else if (adpcm_type == OT_ADPCM_TYPE_IMA) {
        return "ima";
    } else if (adpcm_type == OT_ADPCM_TYPE_ORG_DVI4) {
        return "org_dvi4";
    } else {
        return "na";
    }
}

td_char *audio_print_g726_bps(ot_g726_bps g726bps)
{
    if (g726bps == OT_G726_16K) {
        return "g726_16k";
    } else if (g726bps == OT_G726_24K) {
        return "g726_24k";
    } else if (g726bps == OT_G726_32K) {
        return "g726_32k";
    } else if (g726bps == OT_G726_40K) {
        return "g726_40k";
    } else if (g726bps == OT_MEDIA_G726_16K) {
        return "media_g726_16k";
    } else if (g726bps == OT_MEDIA_G726_24K) {
        return "media_g726_24k";
    } else if (g726bps == OT_MEDIA_G726_32K) {
        return "media_g726_32k";
    } else if (g726bps == OT_MEDIA_G726_40K) {
        return "media_g726_40k";
    } else {
        return "na";
    }
}
