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

#ifndef AUDIO_FB_H
#define AUDIO_FB_H

#include "ot_osal.h"
#include "ot_common_audio_inner.h"

#define audio_fb_check_null_ptr_return(ptr) \
    do {                                    \
        if ((ptr) == TD_NULL) {             \
            return TD_FAILURE;              \
        }                                   \
    } while (0)

typedef struct {
    struct osal_list_head list;
    audio_frame_combine audio_frm;
} audio_buf_blk;

typedef struct {
    td_void *buf_vir_addr;

    struct osal_list_head free_list;
    struct osal_list_head busy_list;

    volatile td_u32 free_num;
    volatile td_u32 busy_num;
} audio_frame_buf;

td_s32 audio_fb_init(td_u32 depth, audio_frame_buf *buf);

static inline td_s32 audio_fb_release(audio_frame_buf *buf)
{
    audio_fb_check_null_ptr_return(buf);
    if (buf->buf_vir_addr != TD_NULL) {
        osal_vfree(buf->buf_vir_addr);
        buf->buf_vir_addr = TD_NULL;
    }

    return TD_SUCCESS;
}

audio_buf_blk *audio_fb_get_free(audio_frame_buf *buf);
audio_buf_blk *audio_fb_get_busy(audio_frame_buf *buf);

static inline audio_buf_blk *audio_fb_query_busy(audio_frame_buf *buf)
{
    struct osal_list_head *list = TD_NULL;
    audio_buf_blk *node = TD_NULL;

    if (osal_list_empty(&buf->busy_list)) {
        return TD_NULL;
    }
    list = buf->busy_list.next;
    node = osal_list_entry(list, audio_buf_blk, list);
    return node;
}

td_s32 audio_fb_put_free(audio_frame_buf *buf, audio_buf_blk *node);
td_s32 audio_fb_put_busy(audio_frame_buf *buf, audio_buf_blk *node);

static inline td_u32 audio_fb_query_free_num(audio_frame_buf *buf)
{
    audio_fb_check_null_ptr_return(buf);

    return buf->free_num;
}

td_u32 audio_fb_query_busy_num(const audio_frame_buf *buf);

#endif /* end of #ifndef AUDIO_FB_H */
