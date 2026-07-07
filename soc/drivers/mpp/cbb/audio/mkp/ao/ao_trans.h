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

#ifndef AO_TRANS_H
#define AO_TRANS_H

#include "aio_pub.h"
#include "aiao_ext.h"

#define ao_check_func_entrance_return(id) \
do { \
    if (func_entry_null(id)) { \
        return OT_ERR_AO_NOT_READY; \
    } \
} while (0)

td_s32 ao_set_dev_attr(ot_audio_dev audio_dev_id, const ot_aio_attr *attr);
td_s32 ao_get_dev_attr(ot_audio_dev audio_dev_id, ot_aio_attr *attr);
td_s32 ao_enable_dev(ot_audio_dev audio_dev_id);
td_s32 ao_disable_dev(ot_audio_dev audio_dev_id);

td_s32 ao_dev_init(ot_audio_dev audio_dev_id);
td_s32 ao_dev_exit(ot_audio_dev audio_dev_id);

aio_dev_ctx *ao_get_dev_ctx(ot_audio_dev audio_dev_id);
ao_chn_ctx *ao_get_chn_ctx(td_s32 chn_id);
td_s32 ao_get_data(ot_audio_dev ao_dev, ot_ao_chn ao_chn, ot_audio_frame *frm);
td_s32 ao_clr_dev_attr(ot_audio_dev audio_dev_id);

td_void ao_save_dma_rd_ptr(ot_audio_dev ao_dev);
td_void ao_set_dma_rd_offset_init_flag(ot_audio_dev ao_dev, ot_ao_chn ao_chn);

td_s32 ao_set_alsa_dma_attr(ot_audio_dev ao_dev, cir_buf cir_buf_attr, td_u32 trans_len);
#endif
