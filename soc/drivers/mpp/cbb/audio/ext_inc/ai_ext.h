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

#ifndef AI_EXT_H
#define AI_EXT_H

#include "ot_type.h"
#include "ot_common_aio.h"
#include "aiao_ext.h"

typedef td_s32 fn_ai_init(ot_audio_dev audio_dev_id);
typedef td_void fn_ai_exit(ot_audio_dev audio_dev_id);
typedef td_s32 fn_ai_trans_init(ot_audio_dev audio_dev_id);
typedef td_s32 fn_ai_trans_begin(ot_audio_dev audio_dev_id);
typedef td_s32 fn_ai_trans_stop(ot_audio_dev audio_dev_id);
typedef td_s32 fn_ai_trans_release(ot_audio_dev audio_dev_id);

/* alsa */
typedef td_s32 fn_ai_set_alsa_dma_attr(ot_audio_dev ai_dev, cir_buf cir_buf_attr, td_u32 trans_len);
typedef td_s32 fn_ai_set_dev_attr(ot_audio_dev ai_dev, const ot_aio_attr *attr);
typedef td_s32 (*fn_ai_alsa_dma_callback)(td_void *substream);
typedef td_void fn_ai_set_dma_ext_isr(ot_audio_dev ai_dev, fn_ai_alsa_dma_callback pf_callback, td_void *substream);
typedef td_void fn_ai_reset_dma_ext_isr(ot_audio_dev ai_dev);

typedef struct {
    fn_ai_init *pfn_init;
    fn_ai_exit *pfn_exit;
    /* trans function */
    fn_ai_trans_init *pfn_trans_init;
    fn_ai_trans_begin *pfn_trans_begin;
    fn_ai_trans_stop *pfn_trans_stop;
    fn_ai_trans_release *pfn_trans_release;

    /* alsa */
    fn_ai_set_alsa_dma_attr *pfn_ai_set_alsa_dma_attr;
    fn_ai_set_dev_attr *pfn_ai_set_dev_attr;
    fn_ai_set_dma_ext_isr *pfn_ai_set_dma_ext_isr;
    fn_ai_reset_dma_ext_isr *pfn_ai_reset_dma_ext_isr;
} ai_export_func;

#endif
