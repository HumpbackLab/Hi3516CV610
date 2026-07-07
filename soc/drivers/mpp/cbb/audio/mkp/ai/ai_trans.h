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

#ifndef AI_TRANS_H
#define AI_TRANS_H

#include "aio_pub.h"
#include "aiao_ext.h"

#define ai_check_func_entrance_return(id) \
    do { \
        if (func_entry_null(id)) { \
            return OT_ERR_AI_NOT_READY; \
        } \
    } while (0)

td_s32 ai_set_dev_attr(ot_audio_dev audio_dev_id, const ot_aio_attr *attr);
td_s32 ai_get_dev_attr(ot_audio_dev audio_dev_id, ot_aio_attr *attr);
td_s32 ai_clr_dev_attr(ot_audio_dev audio_dev_id);

td_s32 ai_enable_dev(ot_audio_dev audio_dev_id);
td_s32 ai_disable_dev(ot_audio_dev audio_dev_id, td_bool force_exit);

td_s32 ai_dev_init(ot_audio_dev audio_dev_id);
td_s32 ai_dev_exit(ot_audio_dev audio_dev_id);

ai_chn_ctx *ai_get_chn_ctx(td_s32 chn_id);
aio_dev_ctx *ai_get_dev_ctx(ot_audio_dev audio_dev_id);

td_s32 ai_add_ab(const audio_frame_combine *audio_frm, td_u32 uid);
td_s32 ai_sub_ab(const audio_frame_combine *audio_frm, td_u32 uid);
td_s32 ai_get_pool_user_cnt(ot_audio_dev ai_dev, td_u32 *ab_user_cnt);

td_s32 ai_set_alsa_dma_attr(ot_audio_dev ai_dev, cir_buf cir_buf_attr, td_u32 trans_len);

td_s32 ai_free_busy_frm(audio_frame_buf *buf, td_u32 busy_num);

#endif
