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

#ifndef AIO_PUB_H
#define AIO_PUB_H

#include "ot_common.h"
#include "ot_common_aio.h"
#include "ot_common_audio_inner.h"
#include "ot_type.h"
#include "aio_buf.h"
#include "mkp_aio.h"
#include "audio_fb.h"

typedef osal_spinlock                        aio_spin_lock_s;
#define aio_spin_lock_init(lock)               osal_spin_lock_init(lock)
#define aio_spin_lock_destroy(lock)            osal_spin_lock_destroy(lock)
#define aio_spin_lock_irqsave(lock, flag)      osal_spin_lock_irqsave(lock, &(flag))
#define aio_spin_unlock_irqrestore(lock, flag) osal_spin_unlock_irqrestore(lock, &(flag))

typedef struct {
    /* user帧计数 */
    td_u32 user_get_cnt;
    td_u32 user_release_cnt;

    /* aie帧计数 */
    td_u32 aie_get_cnt;
    td_u32 aie_release_cnt;

    /* raw帧计数 */
    td_u32 raw_get_cnt;
    td_u32 raw_release_cnt;
} ai_user_dbg_info;

typedef struct {
    osal_semaphore sem;

    td_s32 index;   /* 当前通道的数据在DMA buffer中的序号 */
    audio_buf buf; /* audio channel buffer */

    aio_chn_state chn_state;  /* once user send/get frame,set this chn active */
    volatile td_bool dev_enable; /* when AI/AO device enable set it true */

    td_u32 int_lost; /* int lost times (use for debug) */
    td_u32 int_lost_time;

    td_u32 aec_offset;
    td_bool aec_offset_init;

    td_bool vqe_enable;

    ao_vqe_info ao_vqe_dbg;
    aio_resmp_info resmp_dbg;
    ot_audio_save_file_info save_file_info;
} ao_chn_ctx;

typedef struct {
    /* sem和wait必须放在结构体的最前面，确保在通道初始化时不被重置，注意memset是按偏移进行操作的 */
    osal_semaphore sem;

    osal_wait user_wait; /* wait_queue for user getting frame */
    osal_wait aie_wait;  /* wait_queue for ai engine getting frame */
    osal_wait raw_wait;  /* wait_queue for raw getting frame */

    td_s32 index; /* 当前通道的数据在DMA buffer中的序号 */
    audio_frame_combine audio_frm;
    td_bool frm_valid;
    ot_ai_chn_param chn_param; /* 通道参数 */

    audio_frame_buf user_frm_buf; /* frame buffer for user */
    td_void *user_buf_virt_addr; /* virt_addr of frame buffer for user */

    audio_frame_buf aie_frm_buf; /* frame buffer for ai engine */
    td_void *aie_buf_virt_addr; /* virt_addr of frame buffer for aie */

    audio_frame_buf raw_frm_buf; /* frame buffer for raw */
    td_void *raw_buf_virt_addr; /* virt_addr of frame buffer for raw */

    ot_ai_chn_attr chn_attr;

    aio_chn_state chn_state;  /* once user send/get frame,set this chn active */
    volatile td_bool dev_enable; /* when AI/AO device enable set it true */

    ot_audio_dev aec_ao_dev; /* ao device for aec, -1 means aec not enable */
    ot_ao_chn aec_ao_chn;    /* ao chn for aec */
    td_u32 aec_fail;  /* AEC fail times */
    td_u32 int_lost;  /* int lost times (use for debug) */
    td_u32 raw_lost;  /* lost num of raw frame */

    td_bool vqe_enable;

    ai_vqe_info ai_vqe_dbg;
    td_s32 ai_vqe_vol;
    aio_resmp_info resmp_dbg;
    ot_audio_save_file_info save_file_info;
    td_bool enable_aec_ref_frame; /* 在AEC功能不开启的情况下是否返回AEC参考帧供用户使用 */

    ai_user_dbg_info user_dbg;
} ai_chn_ctx;

typedef struct {
    td_u32 pool_id; /* 音频私有缓存池的ID */

    volatile td_bool inited; /* 初始化标志 */
    volatile td_bool cfg;    /* 是否设置属性 */
    volatile td_bool enable; /* 设备是否启用标志 */

    ot_aio_attr aio_attr;

    td_u64 dma_phy_addr;
    td_u8 *dma_vir_addr;

    /* 存放各通道音频帧AB的信息，用于传给DRV层 */
    aio_chn_data_addr ast_chn_data_addr[OT_AIO_MAX_CHN_NUM];

    osal_wait wait;            /* wait for data */
    osal_semaphore sem; /* semphone */
    aio_spin_lock_s spinlock;
} aio_dev_ctx;

aio_spin_lock_s *ao_get_buf_lock(td_void);

td_char *audio_print_i2s_type(ot_aio_i2s_type i2s_type);

td_char *audio_print_work_mode(ot_aio_mode workmode);

td_char *audio_print_sample_rate(ot_audio_sample_rate sample_rate);

td_char *audio_print_bit_width(ot_audio_bit_width bit_width);

static inline td_char *audio_print_sound_mode(ot_audio_snd_mode snd_mode)
{
    if (snd_mode == OT_AUDIO_SOUND_MODE_MONO) {
        return "mono";
    } else if (snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        return "stereo";
    } else {
        return TD_NULL;
    }
}

td_char *audio_print_chn_state(aio_chn_state chn_state);

static inline td_char *audio_print_state(td_bool enable)
{
    if (enable == TD_TRUE) {
        return "Y";
    } else if (enable == TD_FALSE) {
        return "N";
    } else {
        return TD_NULL;
    }
}

static inline td_char *audio_print_vqe_state(td_bool mannul)
{
    if (mannul == TD_TRUE) {
        return "Y";
    } else {
        return "N";
    }
}

static inline td_char *audio_print_aec_mode(audio_aec_mode aec_mode)
{
    if (aec_mode == AUDIO_AEC_MODE_OPEN) {
        return "open";
    } else {
        return "close";
    }
}

td_char *audio_print_vqe_mode(ot_vqe_work_state vqe_mode);

static inline td_char *audio_print_ai_chn_mode(ot_ai_chn_mode mode)
{
    if (mode == OT_AI_CHN_MODE_NORMAL) {
        return "normal";
    } else if (mode == OT_AI_CHN_MODE_FAST) {
        return "fast";
    } else {
        return TD_NULL;
    }
}
#endif
