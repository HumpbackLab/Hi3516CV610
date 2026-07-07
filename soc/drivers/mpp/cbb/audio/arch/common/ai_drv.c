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

#include "ot_osal.h"
#include "securec.h"

#include "ot_common.h"
#include "ot_common_aio.h"
#include "proc_ext.h"

#include "mod_ext.h"
#include "ot_board.h"
#include "aiao_ext.h"
#include "sys_ext.h"
#include "mm_ext.h"
#include "ai_drv.h"

static aio_drv_dev_ctx g_ai_drv_dev[OT_AI_DEV_MAX_NUM];

static fn_ai_dma_callback g_pf_dma_callback;
static fn_ai_alsa_dma_callback g_pf_dma_ext_callback = TD_NULL;

aio_drv_dev_ctx *ai_drv_get_drv_dev_ctx(ot_audio_dev ai_dev)
{
    return &(g_ai_drv_dev[ai_dev]);
}

static td_s32 ai_get_quadratic_root(td_s32 len)
{
    if (len == 64) { /* 64: fifo len */
        return 6; /* 6: bytes */
    } else if (len == 48) { /* 48: fifo len */
        return 5; /* 5: bytes */
    } else if (len == 32) { /* 32: fifo len */
        return 5; /* 5: bytes */
    } else if (len == 16) { /* 16: fifo len */
        return 4; /* 4: bytes */
    } else if (len == 8) { /* 8: fifo len */
        return 3; /* 3: bytes */
    } else if (len == 4) { /* 4: fifo len */
        return 2; /* 2: bytes */
    } else if (len == 2) { /* 2: fifo len */
        return 1;
    } else {
        return -1;
    }
}

static __inline td_s8 clip_to_8bit(td_s16 x)
{
    td_s16 sign;
    td_s8 clip = x; /* 正数直接取低8位 */

    /* clip to [-128, 127] */
    sign = x >> 15; /* 15: offset */
    if (sign != (x >> 7)) { /* 7: offset */
        clip = sign ^ ((1 << 7) - 1); /* 7: offset */
    }

    return clip;
}

static __inline td_s16 clip_to_16bit(td_s32 x)
{
    td_s32 sign;
    td_s16 clip = x; /* 正数直接取低16位 */

    /* clip to [-32768, 32767] */
    sign = x >> 31; /* 31: offset */
    if (sign != (x >> 15)) { /* 15: offset */
        clip = sign ^ ((1 << 15) - 1); /* 15: offset */
    }

    return clip;
}

static td_u32 ai_drv_get_trans_chn_cnt(const aio_drv_dev_ctx *aio_drv_dev)
{
    td_u32 trans_chn_cnt = aio_drv_dev->aio_attr.chn_cnt; /* 总的通道数目 */

    if (aio_drv_dev->aio_attr.chn_cnt == 20) { /* 20: 通道数 */
        if (aio_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_8) {
            trans_chn_cnt = 32; /* 32: 256/8=32，使用256bit FIFO */
        } else if (aio_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_16) {
            trans_chn_cnt = 24; /* 24: 384/16=24，使用384bit FIFO */
        } else {
            /* need to modify when 24bit is used */
            ai_err_trace("invalid bit_width(%d).\n",
                aio_drv_dev->aio_attr.bit_width);
        }
    } else {
        trans_chn_cnt = aio_drv_dev->aio_attr.chn_cnt;
    }

    return trans_chn_cnt;
}

static td_void dma_buf_info_init_chn_index(ot_audio_dev ai_dev, const ot_aio_attr *ai_attr)
{
    td_u32 i, sd_num;
    td_bool rx_multislot_enable = TD_FALSE;

    /* 小于和等于2通道时，无须考虑多根数据线和时分复用输出的特殊情况 */
    if (ai_attr->chn_cnt <= 2) {
        for (i = 0; i < ai_attr->chn_cnt; i++) {
            g_ai_drv_dev[ai_dev].chn_index[i] = i;
        }
        return;
    }

    /* 对于通道数>2的场景，先判断是否为DMIC，目前仅DMIC涉及到多根数据线Normal模式 */
    if (ai_attr->i2s_type == OT_AIO_I2STYPE_DMIC) {
        rx_multislot_enable = TD_FALSE;
    } else {
        rx_multislot_enable = TD_TRUE;
    }

    if (rx_multislot_enable == TD_TRUE) {
        /* 对于时分复用的情况，其DDR数据从0通道开始递增排布 */
        for (i = 0; i < ai_attr->chn_cnt; i++) {
            g_ai_drv_dev[ai_dev].chn_index[i] = i;
        }
    } else {
        /* 对于多根数据线发送的情况，其DDR数据按sd0_l/sd0_r/sd1_l/sd1_r/.../sdn_l/sdn_r的方式进行排布 */
        sd_num = ai_attr->chn_cnt / 2; /* 2: 1根数据线仅传输左右声道 */
        for (i = 0; i < sd_num; i++) {
            g_ai_drv_dev[ai_dev].chn_index[i] = 2 * i; /* 2: 左右声道 */
            g_ai_drv_dev[ai_dev].chn_index[i + sd_num] = 2 * i + 1; /* 2: 左右声道 */
        }
    }

    return;
}

/* 根据设备的属性初始化DMA buf的信息，并返回DMA buf的总长度 */
td_s32 ai_drv_dma_buf_info_init(ot_audio_dev audio_dev_id, td_u32 *dma_buf_bytes)
{
    td_s32 fifo_len_base;
    td_u32 aio_fifo_len;
    aio_drv_dev_ctx *aio_drv_dev = &g_ai_drv_dev[audio_dev_id];
    td_u32 trach_chn_cnt; /* 总的通道数目 */
    td_u32 bit_cnt;
    td_s32 track_bit;

    trach_chn_cnt = ai_drv_get_trans_chn_cnt(aio_drv_dev);
    if (trach_chn_cnt == 0) {
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    /* 一个通道的位宽 */
    if ((aio_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_8) &&
        (aio_drv_dev->aio_attr.expand_flag == OT_AI_EXPAND)) {
        bit_cnt = aio_get_bit_cnt(OT_AUDIO_BIT_WIDTH_16);
    } else {
        bit_cnt = aio_get_bit_cnt(aio_drv_dev->aio_attr.bit_width);
    }

    /* 所有通道的总位宽 */
    track_bit = bit_cnt * trach_chn_cnt;

    aio_fifo_len = track_bit / 8; /* 8: 1字节的bit数 */

    /* 初始化通道在DMA BUF中的位置索引 */
    dma_buf_info_init_chn_index(audio_dev_id, &(aio_drv_dev->aio_attr));

    /* 获取fifo位宽 */
    aio_drv_dev->aio_fifo_len = aio_fifo_len;
    fifo_len_base = ai_get_quadratic_root(aio_fifo_len);
    if (fifo_len_base <= 0) {
        ai_err_trace("invalid aio_fifo_len(%d).\n", aio_fifo_len);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    aio_drv_dev->fifo_len_base = fifo_len_base;
    aio_drv_dev->trans_len = aio_drv_dev->aio_attr.point_num_per_frame * aio_drv_dev->aio_fifo_len;

    aio_drv_dev->cir_buf.rptr_off_set = 0;
    aio_drv_dev->cir_buf.wptr_off_set = 0;

    /*
     * buff满中断上报条件有原先的(3*128)bit变为((3+8)*128)bit，且dma搬移每次搬128_byte，
     * 因此buff长度应满足:首次上报完成中断时buff剩余空间不小于((3+8)*128)bit，
     * 否则声音异常。当buff长度为2帧时，场景为单通道80p时不满足此要求
     */
    aio_drv_dev->cir_buf.buf_size = (aio_drv_dev->aio_fifo_len) *
                                    (aio_drv_dev->aio_attr.point_num_per_frame) * 3; /* 3: 3frame */
    /* 需要对buffer大小做128字节对齐 */
    if (aio_drv_dev->cir_buf.buf_size % 128 != 0) { /* 128: 128字节对齐 */
        aio_drv_dev->cir_buf.buf_size = (aio_drv_dev->cir_buf.buf_size / 128 + 1) * 128; /* 128: 128字节对齐 */
    }

    *dma_buf_bytes = aio_drv_dev->cir_buf.buf_size;

    return TD_SUCCESS;
}

td_s32 ai_drv_set_dma_buf_addr(ot_audio_dev audio_dev_id, td_u64 dma_phy_addr, td_u8 *dma_vir_addr)
{
    aio_drv_dev_ctx *aio_drv_dev = &g_ai_drv_dev[audio_dev_id];

    /* init cir_buf addr */
    aio_drv_dev->cir_buf.phys_addr = dma_phy_addr;
    aio_drv_dev->cir_buf.vir_addr = dma_vir_addr;

    return TD_SUCCESS;
}

td_s32 ai_drv_clr_dma_buf_addr(ot_audio_dev audio_dev_id)
{
    aio_drv_dev_ctx *aio_drv_dev = &g_ai_drv_dev[audio_dev_id];

    /* clear cir_buf addr */
    aio_drv_dev->cir_buf.phys_addr = 0;
    aio_drv_dev->cir_buf.vir_addr = TD_NULL;

    return TD_SUCCESS;
}

td_void ai_drv_set_dma_isr(fn_ai_dma_callback pf_callback)
{
    g_pf_dma_callback = pf_callback;
}

#ifdef CONFIG_OT_AUDIO_ALSA_SUPPORT
/* 设置DMA外部回调，供ALSA使用 */
td_void ai_drv_set_dma_ext_isr(ot_audio_dev ai_dev, fn_ai_alsa_dma_callback pf_callback, td_void *substream)
{
    aio_drv_dev_ctx *aio_drv_dev = &g_ai_drv_dev[ai_dev];
    aio_drv_dev->alsa_substream = substream;
    g_pf_dma_ext_callback = pf_callback;
}

/* 复位DMA外部回调，供ALSA使用 */
td_void ai_drv_reset_dma_ext_isr(ot_audio_dev ai_dev)
{
    aio_drv_dev_ctx *aio_drv_dev = &g_ai_drv_dev[ai_dev];
    aio_drv_dev->alsa_substream = TD_NULL;
    g_pf_dma_ext_callback = TD_NULL;
}
#endif

/* 以导出接口的方式设置AIP设备的属性 */
td_s32 ai_drv_set_dev_attr(ot_audio_dev audio_dev_id, const ot_aio_attr *attr)
{
    td_s32 ret;

    aio_drv_dev_ctx *ai_drv_dev = &g_ai_drv_dev[audio_dev_id];
    aio_export_func *aio_exp_func = TD_NULL;

    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_set_ai_attr == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    ret = aio_exp_func->pfn_set_ai_attr(audio_dev_id, attr);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    ai_drv_dev->track_mode = OT_AUDIO_TRACK_NORMAL;
    ai_drv_dev->mute = TD_FALSE;
    ai_drv_dev->fade.fade = TD_FALSE;
    ai_drv_dev->fade.fade_in_rate = OT_AUDIO_FADE_RATE_1;
    ai_drv_dev->fade.fade_out_rate = OT_AUDIO_FADE_RATE_1;
    ai_drv_dev->volume = 0;

    ai_drv_dev->dmic_gain = 0;
    if (attr->i2s_type == OT_AIO_I2STYPE_DMIC) {
        if (aio_exp_func->pfn_get_ai_dmic_gain == TD_NULL) {
            ai_err_trace("aio mod can't get dmic gain.\n");
            return OT_ERR_AI_NOT_SUPPORT;
        }
        ret = aio_exp_func->pfn_get_ai_dmic_gain(audio_dev_id, &ai_drv_dev->dmic_gain);
        if (ret != TD_SUCCESS) {
            return ret;
        }
    }

    ret = memcpy_s(&ai_drv_dev->aio_attr, sizeof(ai_drv_dev->aio_attr), attr, sizeof(*attr));
    if (ret != EOK) {
        ai_err_trace("ai_dev(%d) attr memcpy_s failed with 0x%x.\n", audio_dev_id, ret);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

td_s32 ai_drv_clr_dev_attr(ot_audio_dev audio_dev_id)
{
    td_s32 ret;
    aio_export_func *aio_exp_func = TD_NULL;

    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_clr_ai_attr == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    ret = aio_exp_func->pfn_clr_ai_attr(audio_dev_id);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    return TD_SUCCESS;
}

/* 所有芯片都使用该接口，启动DMA及设备 */
td_s32 ai_drv_enable_dev(ot_audio_dev audio_dev_id)
{
    aio_drv_dev_ctx *aio_drv_dev = &g_ai_drv_dev[audio_dev_id];
    aio_export_func *aio_exp_func = TD_NULL;

    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_set_ai_dev_buf_addr == TD_NULL) ||
        (aio_exp_func->pfn_set_ai_dev_buf_size == TD_NULL) ||
        (aio_exp_func->pfn_set_ai_dev_buf_rptr == TD_NULL) ||
        (aio_exp_func->pfn_set_ai_dev_buf_wptr == TD_NULL) ||
        (aio_exp_func->pfn_set_ai_dev_trans_size == TD_NULL) ||
        (aio_exp_func->pfn_enable_ai_dev == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    /* 设置DMA buf地址、大小、读写偏移 */
    aio_exp_func->pfn_set_ai_dev_buf_addr(audio_dev_id, aio_drv_dev->cir_buf.phys_addr);
    aio_exp_func->pfn_set_ai_dev_buf_size(audio_dev_id, aio_drv_dev->cir_buf.buf_size);
    aio_exp_func->pfn_set_ai_dev_buf_rptr(audio_dev_id, 0);
    aio_exp_func->pfn_set_ai_dev_buf_wptr(audio_dev_id, 0);

    /* 为传输完成中断设置上报中断的传输长度，即软件上所有通道一帧数据的长度 */
    aio_exp_func->pfn_set_ai_dev_trans_size(audio_dev_id, aio_drv_dev->trans_len);

    /* 初始化中断统计信息 */
    aio_drv_dev->int_cnt = 0;
    aio_drv_dev->fifo_int_cnt = 0;
    aio_drv_dev->buf_int_cnt = 0;
    aio_drv_dev->max_frm_time = 0;
    aio_drv_dev->min_frm_time = 0xffffffff;
    aio_drv_dev->max_isr_time = 0;
    aio_drv_dev->min_isr_time = 0xffffffff;

    /* 使能中断，清除原始中断，启动设备 */
    aio_exp_func->pfn_enable_ai_dev(audio_dev_id);

    aio_drv_dev->enable = TD_TRUE;

    return TD_SUCCESS;
}

td_void ai_drv_disable_dev(ot_audio_dev audio_dev_id)
{
    aio_export_func *aio_exp_func = TD_NULL;

    g_ai_drv_dev[audio_dev_id].enable = TD_FALSE;
    g_ai_drv_dev[audio_dev_id].frm_time = 0;

    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_disable_ai_dev == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return;
    }

    /* 配置设备启动/停止寄存器，停止设备 */
    aio_exp_func->pfn_disable_ai_dev(audio_dev_id);
}

#ifdef CONFIG_OT_AUDIO_ALSA_SUPPORT
/* 单独设置DMA属性，供ALSA使用 */
td_s32 ai_drv_set_dma_attr(ot_audio_dev ai_dev, cir_buf cir_buf_attr, td_u32 trans_len)
{
    aio_export_func *aio_exp_func = TD_NULL;

    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_set_ai_dev_buf_addr == TD_NULL) ||
        (aio_exp_func->pfn_set_ai_dev_buf_size == TD_NULL) ||
        (aio_exp_func->pfn_set_ai_dev_buf_rptr == TD_NULL) ||
        (aio_exp_func->pfn_set_ai_dev_buf_wptr == TD_NULL) ||
        (aio_exp_func->pfn_set_ai_dev_trans_size == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    aio_exp_func->pfn_set_ai_dev_buf_addr(ai_dev, cir_buf_attr.phy_addr);
    aio_exp_func->pfn_set_ai_dev_buf_size(ai_dev, cir_buf_attr.buf_size);
    aio_exp_func->pfn_set_ai_dev_buf_rptr(ai_dev, 0);
    aio_exp_func->pfn_set_ai_dev_buf_wptr(ai_dev, 0);

    aio_exp_func->pfn_set_ai_dev_trans_size(ai_dev, trans_len);

    return TD_SUCCESS;
}
#endif

static td_void ai_get_chn_data_8bit(td_u8 *dest_buf, const td_u8 *src_buf, td_u32 point_num,
    td_u32 base, td_s32 index, td_bool soft_diff)
{
    td_u32 k, excess_point;

    const td_s8 *tmp_buf = (td_s8 *)src_buf + index;
    td_s8 *data = (td_s8 *)dest_buf;

    const td_s8 *other_tmp_buf = (td_s8 *)src_buf + index + 1;

    if (point_num == 0) {
        /* 无须处理，直接返回 */
        return;
    }

    if (soft_diff == TD_TRUE) {
        if (index % 2) { /* 2: stereo */
            other_tmp_buf = (td_s8 *)src_buf + index - 1;
        }
    }

    excess_point = point_num % 4; /* 用于处理不能被4整除的采样点 */

    /* 先处理不能被4整除的采样点 */
    for (k = 0; k < excess_point; k++) {
        data[k] = (*(tmp_buf + (k << base)));

        if (soft_diff == TD_TRUE) {
            /* 软差分模式下需要减去相邻采样点 */
            data[k] = clip_to_8bit((td_s16)(data[k]) - (td_s16)(*(other_tmp_buf + (k << base))));
        }
    }

    /* 再处理能被4整除的采样点 */
    for (k = excess_point; k < point_num; k += 4) { /* 4: period */
        data[k] = (*(tmp_buf + (k << base)));
        data[k + 1] = (*(tmp_buf + ((k + 1) << base)));
        data[k + 2] = (*(tmp_buf + ((k + 2) << base))); /* 2: offset */
        data[k + 3] = (*(tmp_buf + ((k + 3) << base))); /* 3: offset */

        if (soft_diff == TD_TRUE) {
            /* 软差分模式下需要减去相邻采样点 */
            data[k] = clip_to_8bit((td_s16)(data[k]) - (td_s16)(*(other_tmp_buf + (k << base))));
            data[k + 1] = clip_to_8bit((td_s16)(data[k + 1]) -
                (td_s16)(*(other_tmp_buf + ((k + 1) << base))));
            data[k + 2] = clip_to_8bit((td_s16)(data[k + 2]) - /* 2: offset */
                (td_s16)(*(other_tmp_buf + ((k + 2) << base)))); /* 2: offset */
            data[k + 3] = clip_to_8bit((td_s16)(data[k + 3]) - /* 3: offset */
                (td_s16)(*(other_tmp_buf + ((k + 3) << base)))); /* 3: offset */
        }
    }
}

static td_void ai_get_chn_data_16bit(td_u16 *dest_buf, const td_u8 *src_buf, td_u32 point_num,
    td_u32 base, td_s32 index, td_bool soft_diff)
{
    td_u32 excess_point, k;

    const td_u8 *tmp_buf = src_buf + index * 2; /* 2: 16bit使用2byte储存 */
    const td_u8 *other_tmp_buf = src_buf + index * 2 + 2; /* 2: 16bit使用2byte储存 */
    td_s16 *data = (td_s16 *)dest_buf;
    if (point_num == 0) {
        /* 无须处理，直接返回 */
        return;
    }

    if (soft_diff == TD_TRUE) {
        if (index % 2) { /* 2: stereo */
            other_tmp_buf = src_buf + index * 2 - 2; /* 2: 16bit使用2byte储存 */
        }
    }

    excess_point = point_num % 4; /* 用于处理不能被4整除的采样点 */

    /* 先处理不能被4整除的采样点 */
    for (k = 0; k < excess_point; k++) {
        data[k] = (*(td_s16 *)(tmp_buf + (k << base)));

        if (soft_diff == TD_TRUE) {
            /* 软差分模式下需要减去相邻采样点 */
            data[k] = clip_to_16bit((td_s32)(data[k]) - (td_s32)(*(td_s16 *)(other_tmp_buf + (k << base))));
        }
    }

    /* 再处理能被4整除的采样点 */
    for (k = excess_point; k < point_num; k += 4) { /* 4: period */
        data[k] = (*(td_s16 *)(tmp_buf + (k << base)));
        data[k + 1] = (*(td_s16 *)(tmp_buf + ((k + 1) << base)));
        data[k + 2] = (*(td_s16 *)(tmp_buf + ((k + 2) << base))); /* 2: offset */
        data[k + 3] = (*(td_s16 *)(tmp_buf + ((k + 3) << base))); /* 3: offset */

        if (soft_diff == TD_TRUE) {
            /* 软差分模式下需要减去相邻采样点 */
            data[k] = clip_to_16bit((td_s32)(data[k]) - (td_s32)(*(td_s16 *)(other_tmp_buf + (k << base))));
            data[k + 1] = clip_to_16bit((td_s32)(data[k + 1]) -
                (td_s32)(*(td_s16 *)(other_tmp_buf + ((k + 1) << base))));
            data[k + 2] = clip_to_16bit((td_s32)(data[k + 2]) - /* 2: offset */
                (td_s32)(*(td_s16 *)(other_tmp_buf + ((k + 2) << base)))); /* 2: offset */
            data[k + 3] = clip_to_16bit((td_s32)(data[k + 3]) - /* 3: offset */
                (td_s32)(*(td_s16 *)(other_tmp_buf + ((k + 3) << base)))); /* 3: offset */
        }
    }
}

static td_void ai_get_chn_data_16bit_24chn(td_u16 *dest_buf, const td_u8 *src_buf, td_u32 point_num,
    td_u32 base, td_s32 index, td_bool soft_diff)
{
    td_u32 k, excess_point;

    /* 24传输通道处理,每个采样点偏移24*16/2Byte,分解成32+16,((j<<base)+j<<4),base为5(2^5=32) */
    const td_u8 *tmp_buf = src_buf + index * 2; /* 2: 16bit使用2byte储存 */
    td_u16 *data = dest_buf;

    const td_u8 *other_tmp_buf = src_buf + index * 2 + 2; /* 2: 16bit使用2byte储存 */

    if (point_num == 0) {
        /* 无须处理，直接返回 */
        return;
    }

    if (soft_diff == TD_TRUE) {
        if (index % 2) { /* 2: stereo */
            other_tmp_buf = src_buf + index * 2 - 2; /* 2: 16bit使用2byte储存 */
        }
    }

    excess_point = point_num % 4; /* 用于处理不能被4整除的采样点 */

    /* 先处理不能被4整除的采样点 */
    for (k = 0; k < excess_point; k++) {
        data[k] = (*(td_u16 *)(tmp_buf + (k << base) + (k << 4))); /* 4: offset */

        if (soft_diff == TD_TRUE) {
            /* 软差分模式下需要减去相邻采样点 */
            data[k] -= (*(td_u16 *)(other_tmp_buf + (k << base) + (k << 4))); /* 4: offset */
        }
    }

    /* 再处理能被4整除的采样点 */
    for (k = excess_point; k < point_num; k += 4) { /* 4: period */
        data[k] = (*(td_u16 *)(tmp_buf + (k << base) + (k << 4))); /* 4: offset */
        data[k + 1] = (*(td_u16 *)(tmp_buf + ((k + 1) << base) + ((k + 1) << 4))); /* 4: offset */
        data[k + 2] = (*(td_u16 *)(tmp_buf + ((k + 2) << base) + ((k + 2) << 4))); /* 2,4: offset */
        data[k + 3] = (*(td_u16 *)(tmp_buf + ((k + 3) << base) + ((k + 3) << 4))); /* 3,4: offset */

        if (soft_diff == TD_TRUE) {
            /* 软差分模式下需要减去相邻采样点 */
            data[k] -= (*(td_u16 *)(other_tmp_buf + (k << base) + (k << 4))); /* 4: offset */
            data[k + 1] -= (*(td_u16 *)(other_tmp_buf + ((k + 1) << base) + ((k + 1) << 4))); /* 4: offset */
            data[k + 2] -= (*(td_u16 *)(other_tmp_buf + ((k + 2) << base) + ((k + 2) << 4))); /* 2,4: offset */
            data[k + 3] -= (*(td_u16 *)(other_tmp_buf + ((k + 3) << base) + ((k + 3) << 4))); /* 3,4: offset */
        }
    }
}

static td_void ai_get_chn_data_24bit(td_u32 *dest_buf, const td_u8 *src_buf, td_u32 point_num,
    td_u32 base, td_s32 index, td_bool soft_diff)
{
    td_u32 k, excess_point;

    const td_u8 *tmp_buf = src_buf + index * 4; /* 4: 24bit使用4byte储存 */
    td_u32 *data = dest_buf;

    const td_u8 *other_tmp_buf = src_buf + index * 4 + 4; /* 4: 24bit使用4byte储存 */

    if (point_num == 0) {
        /* 无须处理，直接返回 */
        return;
    }

    if (soft_diff == TD_TRUE) {
        if (index % 2) { /* 2: stereo */
            other_tmp_buf = src_buf + index * 4 - 4; /* 4: 24bit使用4byte储存 */
        }
    }

    excess_point = point_num % 4; /* 用于处理不能被4整除的采样点 */

    /* 先处理不能被4整除的采样点 */
    for (k = 0; k < excess_point; k++) {
        data[k] = (*(td_u32 *)(tmp_buf + (k << base)));

        if (soft_diff == TD_TRUE) {
            /* 软差分模式下需要减去相邻采样点 */
            data[k] -= (*(td_u32 *)(other_tmp_buf + (k << base)));
        }
    }

    /* 再处理能被4整除的采样点 */
    for (k = excess_point; k < point_num; k += 4) { /* 4: period */
        data[k] = (*(td_u32 *)(tmp_buf + (k << base)));
        data[k + 1] = (*(td_u32 *)(tmp_buf + ((k + 1) << base)));
        data[k + 2] = (*(td_u32 *)(tmp_buf + ((k + 2) << base))); /* 2: offset */
        data[k + 3] = (*(td_u32 *)(tmp_buf + ((k + 3) << base))); /* 3: offset */

        if (soft_diff == TD_TRUE) {
            /* 软差分模式下需要减去相邻采样点 */
            data[k] -= (*(td_u32 *)(other_tmp_buf + (k << base)));
            data[k + 1] -= (*(td_u32 *)(other_tmp_buf + ((k + 1) << base)));
            data[k + 2] -= (*(td_u32 *)(other_tmp_buf + ((k + 2) << base))); /* 2: offset */
            data[k + 3] -= (*(td_u32 *)(other_tmp_buf + ((k + 3) << base))); /* 3: offset */
        }
    }
}

static td_u32 ai_cir_buf_get_spare_point_num(const aio_drv_dev_ctx *ai_drv_dev)
{
    td_u32 bit_cnt, trans_chn_cnt, len, point_num_to_end;

    if ((ai_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_8) &&
        (ai_drv_dev->aio_attr.expand_flag == OT_AI_EXPAND)) {
        bit_cnt = aio_get_bit_cnt(OT_AUDIO_BIT_WIDTH_16);
    } else {
        bit_cnt = aio_get_bit_cnt(ai_drv_dev->aio_attr.bit_width);
    }

    /* 获取传输的通道数 */
    trans_chn_cnt = ai_drv_get_trans_chn_cnt(ai_drv_dev);

    /* 计算当前读指针到循环buffer结尾的长度 */
    len = ai_drv_dev->cir_buf.buf_size - ai_drv_dev->cir_buf.rptr_off_set;
    point_num_to_end = (len * 8) / (bit_cnt * trans_chn_cnt); /* 8: 1Byte的bit数 */
    if (point_num_to_end > ai_drv_dev->aio_attr.point_num_per_frame) {
        point_num_to_end = ai_drv_dev->aio_attr.point_num_per_frame;
    }

    return point_num_to_end;
}

#ifdef CONFIG_OT_ACODEC_DIFF_SOFT_INVERT
static td_void invert_chn_data_8bit(td_u8 *chn_data, td_u32 point_num)
{
    td_u32 i;

    for (i = 0; i < point_num; i++) {
        chn_data[i] = (chn_data[i] == 0x80) ? 0x7f : (~chn_data[i]) + 1;
    }
}

static td_void invert_chn_data_16bit(td_u16 *chn_data, td_u32 point_num)
{
    td_u32 i;

    for (i = 0; i < point_num; i++) {
        chn_data[i] = (chn_data[i] == 0x8000) ? 0x7fff : (~chn_data[i]) + 1;
    }
}

static td_void invert_chn_data_24bit(td_u32 *chn_data, td_u32 point_num)
{
    td_u32 i;

    for (i = 0; i < point_num; i++) {
        chn_data[i] = (chn_data[i] == 0x80000000) ? 0x7fffffff : (~chn_data[i]) + 1;
    }
}

static td_s32 ai_invert_chn_data(ot_audio_dev ai_dev_id, td_u8 *chn_data)
{
    td_s32 ret;
    td_bool in_diff = TD_FALSE;
    aio_export_func *aio_exp_func = TD_NULL;
    aio_drv_dev_ctx *ai_drv_dev = &g_ai_drv_dev[ai_dev_id];
    td_u32 point_num = ai_drv_dev->aio_attr.point_num_per_frame;

    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_get_acodec_mixer_in_diff == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    ret = aio_exp_func->pfn_get_acodec_mixer_in_diff(&in_diff);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    if (!in_diff) {
        return TD_SUCCESS;
    }

    if ((ai_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_8) && (ai_drv_dev->aio_attr.expand_flag == 0)) {
        invert_chn_data_8bit(chn_data, point_num);
    } else if (((ai_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_8) &&
        (ai_drv_dev->aio_attr.expand_flag == OT_AI_EXPAND)) ||
        (ai_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_16)) {
        invert_chn_data_16bit((td_u16 *)chn_data, point_num);
    }  else if (ai_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_24) {
        invert_chn_data_24bit((td_u32 *)chn_data, point_num);
    } else {
        ai_info_trace("invalid bit_width(%d).\n", ai_drv_dev->aio_attr.bit_width);
        return OT_ERR_AI_NOT_SUPPORT;
    }

    return TD_SUCCESS;
}
#endif

static td_s32 ai_update_buf_rptr_after_read(ot_audio_dev ai_dev_id)
{
    td_u32 len;
    aio_export_func *aio_exp_func = TD_NULL;
    aio_drv_dev_ctx *ai_drv_dev = &g_ai_drv_dev[ai_dev_id];

    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_set_ai_dev_buf_rptr == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    /* 计算当前读指针到循环buffer结尾的长度 */
    len = ai_drv_dev->cir_buf.buf_size - ai_drv_dev->cir_buf.rptr_off_set;

    /* 更新读指针，并更新读地址寄存器中的读指针 */
    if ((len != 0) && (len < ai_drv_dev->trans_len)) {
        ai_drv_dev->cir_buf.rptr_off_set = ai_drv_dev->trans_len - len;
    } else {
        ai_drv_dev->cir_buf.rptr_off_set += ai_drv_dev->trans_len;
    }
    if (ai_drv_dev->cir_buf.rptr_off_set == ai_drv_dev->cir_buf.buf_size) {
        ai_drv_dev->cir_buf.rptr_off_set = 0;
    }

    /* 更新读地址寄存器中的读指针偏移量 */
    aio_exp_func->pfn_set_ai_dev_buf_rptr(ai_dev_id,
                                          (ai_drv_dev->cir_buf.rptr_off_set & (~(16 - 1)))); /* 16: free>=32byte */

    return TD_SUCCESS;
}

static td_s32 ai_drv_get_buf_info(aio_drv_dev_ctx *ai_drv_dev, td_u8 **dma_buf,
    td_u8 **start_buf, td_bool *soft_diff, td_u32 *trans_chn_cnt)
{
    aio_export_func *aio_exp_func = TD_NULL;

    if (ai_drv_dev->cir_buf.rptr_off_set == ai_drv_dev->cir_buf.buf_size) {
        ai_drv_dev->cir_buf.rptr_off_set = 0;
    }

    if (ai_drv_dev->cir_buf.vir_addr == TD_NULL) {
        ai_err_trace("ai cb is null.\n");
        return OT_ERR_AI_NOT_ENABLED;
    }

    *dma_buf = ai_drv_dev->cir_buf.vir_addr + ai_drv_dev->cir_buf.rptr_off_set;
    if (*dma_buf > ai_drv_dev->cir_buf.vir_addr + ai_drv_dev->cir_buf.buf_size) {
        ai_err_trace("illegal buf addr(%p)!\n", *dma_buf);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    *start_buf = ai_drv_dev->cir_buf.vir_addr;

    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_get_acodec_soft_diff == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    /* 获取是否需要进行软件差分处理，目前仅HI3516CV500使用，并且HI3516CV500只有一个AIP0，如要支持多AIP则须重构代码 */
    aio_exp_func->pfn_get_acodec_soft_diff(soft_diff);

    /* 获取传输的通道数 */
    *trans_chn_cnt = ai_drv_get_trans_chn_cnt(ai_drv_dev);

    return TD_SUCCESS;
}

td_s32 ai_drv_read_buf(ot_audio_dev audio_dev_id, aio_chn_data_addr *chn_data_addr, td_u32 chn_cnt)
{
    td_s32 index, ret;
    td_u8 *dma_buf = TD_NULL;
    td_u8 *start_buf = TD_NULL;
    td_u32 i, pt_num_to_end, trans_chn_cnt;
    aio_drv_dev_ctx *aio_drv_dev = &g_ai_drv_dev[audio_dev_id];
    td_u32 base = aio_drv_dev->fifo_len_base;
    td_u32 point_num = aio_drv_dev->aio_attr.point_num_per_frame;
    td_u8 *data = TD_NULL;
    td_bool soft_diff = TD_FALSE;

    /* 获取dma_buf、start_buf、软差分、传输通道数信息 */
    ret = ai_drv_get_buf_info(aio_drv_dev, &dma_buf, &start_buf, &soft_diff, &trans_chn_cnt);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 计算当前读指针到循环buffer结尾的长度 */
    pt_num_to_end = ai_cir_buf_get_spare_point_num(aio_drv_dev);

    for (i = 0; i < chn_cnt; ++i) {
        if (chn_data_addr[i].valid == TD_FALSE) {
            continue;
        }
        index = aio_drv_dev->chn_index[i];
        data = (td_u8 *)chn_data_addr[i].virt_addr;

        if ((aio_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_8) && (aio_drv_dev->aio_attr.expand_flag == 0)) {
            ai_get_chn_data_8bit(data, dma_buf, pt_num_to_end, base, index, soft_diff);

            /* 必要时处理需要折回的情况 */
            ai_get_chn_data_8bit(data + pt_num_to_end, start_buf, point_num - pt_num_to_end,
                base, index, soft_diff);
        } else if (((aio_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_8) &&
                   (aio_drv_dev->aio_attr.expand_flag == OT_AI_EXPAND)) ||
                   (aio_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_16)) {
            if (trans_chn_cnt != 24) { /* 24: 20chn时使用384bit FIFO */
                /* 非24传输通道处理 */
                ai_get_chn_data_16bit((td_u16 *)data, dma_buf, pt_num_to_end, base, index, soft_diff);

                /* 必要时处理需要折回的情况 */
                ai_get_chn_data_16bit((td_u16 *)data + pt_num_to_end, start_buf, point_num - pt_num_to_end,
                    base, index, soft_diff);
            } else {
                /* 24传输通道处理 */
                ai_get_chn_data_16bit_24chn((td_u16 *)data, dma_buf, pt_num_to_end, base, index, soft_diff);

                /* 必要时处理需要折回的情况 */
                ai_get_chn_data_16bit_24chn((td_u16 *)data + pt_num_to_end, start_buf, point_num - pt_num_to_end,
                    base, index, soft_diff);
            }
        } else if (aio_drv_dev->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_24) {
            ai_get_chn_data_24bit((td_u32 *)data, dma_buf, pt_num_to_end, base, index, soft_diff);

            /* 必要时处理需要折回的情况 */
            ai_get_chn_data_24bit((td_u32 *)data + pt_num_to_end, start_buf, point_num - pt_num_to_end,
                base, index, soft_diff);
        } else {
            ai_info_trace("invalid bit_width(%d).\n", aio_drv_dev->aio_attr.bit_width);
            return OT_ERR_AI_NOT_SUPPORT;
        }
    }

    return TD_SUCCESS;
}

td_s32 ai_drv_get_chn_data(ot_audio_dev audio_dev_id, aio_chn_data_addr *chn_data_addr, td_u32 chn_cnt)
{
    td_s32 ret;
#ifdef CONFIG_OT_ACODEC_DIFF_SOFT_INVERT
    aio_drv_dev_ctx *aio_drv_dev = &g_ai_drv_dev[audio_dev_id];
#endif

    ret = ai_drv_read_buf(audio_dev_id, chn_data_addr, chn_cnt);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 更新读指针，并更新读地址寄存器中的读指针 */
    ret = ai_update_buf_rptr_after_read(audio_dev_id);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 解决acodec在IN_D模式下对mic_in和line_in处理行为不一致，导致左右声道反相问题，当前仅Hi3519DV500需要进行该操作 */
#ifdef CONFIG_OT_ACODEC_DIFF_SOFT_INVERT
    /* 2: 只有chn_cnt为2时才对右声道进行反相处理 */
    if (aio_drv_dev->aio_attr.i2s_type == OT_AIO_I2STYPE_INNERCODEC && chn_cnt == 2 &&
        chn_data_addr[1].valid == TD_TRUE) {
        ret = ai_invert_chn_data(audio_dev_id, (td_u8 *)chn_data_addr[1].virt_addr);
        if (ret != TD_SUCCESS) {
            ai_warn_trace("ai_invert_chn_data failed with 0x%x.\n", ret);
        }
    }
#endif

    return TD_SUCCESS;
}

static td_void ai_drv_isr_buf_full_process(ot_audio_dev dev_id, const aio_export_func *aio_exp_func,
                                           aio_drv_dev_ctx *aio_drv_dev)
{
    td_u32 rptr_off_set, len;

    /* 异常中断处理，将读指针更新，丢掉一帧 */
    rptr_off_set = aio_exp_func->pfn_get_ai_dev_buf_rptr(dev_id);
    len = aio_drv_dev->cir_buf.buf_size - rptr_off_set;
    if ((len != 0) && (len < aio_drv_dev->trans_len)) {
        rptr_off_set = aio_drv_dev->trans_len - len;
    } else {
        rptr_off_set += aio_drv_dev->trans_len;
    }
    if (rptr_off_set == aio_drv_dev->cir_buf.buf_size) {
        rptr_off_set = 0;
    }

    aio_exp_func->pfn_set_ai_dev_buf_rptr(dev_id, (rptr_off_set & (~(16 - 1)))); /* 16: 1字节对齐 */

    /* 更新软件记录的读指针，与硬件寄存器中的读指针保持一致，用于异常中断处理 */
    aio_drv_dev->cir_buf.rptr_off_set = aio_exp_func->pfn_get_ai_dev_buf_rptr(dev_id);
}

static td_void ai_drv_isr_core(ot_audio_dev ai_dev, aio_drv_dev_ctx *ai_drv_ctx)
{
    if (g_pf_dma_ext_callback == TD_NULL) {
        if (g_pf_dma_callback == TD_NULL) {
            ai_err_trace("dma_callback is null.\n");
        } else {
            g_pf_dma_callback(ai_dev);
        }
    } else {
        g_pf_dma_ext_callback(ai_drv_ctx->alsa_substream); /* update read in alsa dma isr */
    }
}

static td_void ai_isr_calculate_frame_time(aio_drv_dev_ctx *drv_ctx)
{
    td_u64 pts;

    /* calculate frame time */
    if ((ckfn_sys_entry() == TD_TRUE) && (ckfn_sys_get_time_stamp() == TD_TRUE)) {
        pts = call_sys_get_time_stamp();
        drv_ctx->frm_time = (td_u32)(pts - drv_ctx->last_pts);
        drv_ctx->last_pts = pts;
    }

    /* get max/min frame time */
    if (drv_ctx->int_cnt != 1) {
        if (drv_ctx->frm_time > drv_ctx->max_frm_time) {
            drv_ctx->max_frm_time = drv_ctx->frm_time;
        }
        if (drv_ctx->frm_time < drv_ctx->min_frm_time) {
            drv_ctx->min_frm_time = drv_ctx->frm_time;
        }
    }
}

static td_void ai_drv_isr(ot_audio_dev ai_dev)
{
    td_u32 int_status;
    osal_timeval time1, time2;
    aio_export_func *aio_exp_func = TD_NULL;
    aio_drv_dev_ctx *drv_ctx = &g_ai_drv_dev[ai_dev];

    /* get int status */
    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_get_ai_int_status == TD_NULL) ||
        (aio_exp_func->pfn_clr_ai_int_status == TD_NULL) || (aio_exp_func->pfn_get_ai_dev_buf_rptr == TD_NULL) ||
        (aio_exp_func->pfn_set_ai_dev_buf_rptr == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return;
    }
    (td_void)aio_exp_func->pfn_get_ai_int_status(ai_dev, &int_status);

    if (int_status & 0x08) { /* bit[3], fifo over */
        drv_ctx->fifo_int_cnt++;
        ai_err_trace("ai_dev(%d) fifo over, int status:0x%x, cnt:%d.\n", ai_dev, int_status, drv_ctx->fifo_int_cnt);
    }
    if (int_status & 0x02) { /* bit[1]，buffer is full */
        drv_ctx->buf_int_cnt++;
        /* 异常中断处理，将读指针更新，丢掉一帧 */
        ai_drv_isr_buf_full_process(ai_dev, aio_exp_func, drv_ctx);
        ai_err_trace("ai_dev(%d) buf full, int status:0x%x, cnt:%d.\n", ai_dev, int_status, drv_ctx->buf_int_cnt);
    }

    (td_void)aio_exp_func->pfn_clr_ai_int_status(ai_dev);

    if (int_status & 0x01) { /* bit[0]，transfer finish */
        drv_ctx->int_cnt++;

        ai_isr_calculate_frame_time(drv_ctx);

        osal_gettimeofday(&time1);

        ai_drv_isr_core(ai_dev, drv_ctx);

        osal_gettimeofday(&time2);
        drv_ctx->isr_time = aio_time_diff_us(time2, time1);

        /* 获取最长/最短的中断处理时间 */
        if (drv_ctx->isr_time > drv_ctx->max_isr_time) {
            drv_ctx->max_isr_time = drv_ctx->isr_time;
        }
        if (drv_ctx->isr_time < drv_ctx->min_isr_time) {
            drv_ctx->min_isr_time = drv_ctx->isr_time;
        }
    }
}

td_s32 ai_drv_dev_init(ot_audio_dev audio_dev_id)
{
    aio_export_func *aio_exp_func = TD_NULL;
    aio_drv_dev_ctx *aio_drv_dev = &g_ai_drv_dev[audio_dev_id];

    (td_void)memset_s(aio_drv_dev, sizeof(aio_drv_dev_ctx), 0, sizeof(aio_drv_dev_ctx));
    aio_drv_dev->enable = TD_FALSE;

    /* 注册DMA传输完成中断函数 */
    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_set_ai_isr == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }
    aio_exp_func->pfn_set_ai_isr(ai_drv_isr);

    return TD_SUCCESS;
}

td_s32 ai_drv_dev_deinit(ot_audio_dev audio_dev_id)
{
    aio_drv_dev_ctx *aio_drv_dev = &g_ai_drv_dev[audio_dev_id];

    aio_drv_dev->enable = TD_FALSE;
    return TD_SUCCESS;
}

td_s32 ai_drv_check_aio_export_func(td_void)
{
    aio_export_func *aio_exp_func = TD_NULL;
    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if (aio_exp_func == TD_NULL) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    return TD_SUCCESS;
}

td_s32 ai_drv_open_clock(td_void)
{
    return TD_SUCCESS;
}

td_s32 ai_drv_close_clock(td_void)
{
    return TD_SUCCESS;
}

td_s32 ai_drv_set_track_mode(ot_audio_dev audio_dev_id, ot_audio_track_mode track_mode)
{
    td_s32 ret;
    aio_export_func *aio_exp_func = TD_NULL;
    aio_drv_dev_ctx *aio_drv_dev = TD_NULL;

    aio_drv_dev = &g_ai_drv_dev[audio_dev_id];

    if ((aio_drv_dev->aio_attr.work_mode != OT_AIO_MODE_I2S_SLAVE) &&
        (aio_drv_dev->aio_attr.work_mode != OT_AIO_MODE_I2S_MASTER)) {
        ai_err_trace("invalid work_mode(%d), only i2s support track mode.\n", aio_drv_dev->aio_attr.work_mode);
        return OT_ERR_AI_NOT_SUPPORT;
    }

    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_set_ai_track_mode == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    ret = aio_exp_func->pfn_set_ai_track_mode(audio_dev_id, track_mode);
    if (ret == TD_SUCCESS) {
        aio_drv_dev->track_mode = track_mode;
    }
    return ret;
}

td_s32 ai_drv_get_track_mode(ot_audio_dev audio_dev_id, ot_audio_track_mode *track_mode)
{
    td_s32 ret;
    aio_export_func *aio_exp_func = TD_NULL;
    aio_drv_dev_ctx *aio_drv_dev = TD_NULL;
    ot_audio_track_mode tmp_track = OT_AUDIO_TRACK_NORMAL;

    aio_drv_dev = &g_ai_drv_dev[audio_dev_id];

    if ((aio_drv_dev->aio_attr.work_mode != OT_AIO_MODE_I2S_MASTER) &&
        (aio_drv_dev->aio_attr.work_mode != OT_AIO_MODE_I2S_SLAVE)) {
        ai_err_trace("invalid work_mode(%d), only i2s support track mode.\n", aio_drv_dev->aio_attr.work_mode);
        return OT_ERR_AI_NOT_SUPPORT;
    }
    aio_exp_func = func_entry(aio_export_func, OT_ID_AIO);
    if (aio_exp_func == TD_NULL) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    ret = aio_exp_func->pfn_get_ai_track_mode(audio_dev_id, &tmp_track);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    *track_mode = tmp_track;

    return TD_SUCCESS;
}

td_s32 ai_drv_set_clk_dir(ot_audio_dev audio_dev_id, audio_clkdir clk_dir)
{
    td_s32 ret;
    aio_export_func *aio_exp_func = TD_NULL;
    aio_drv_dev_ctx *aio_drv_dev = TD_NULL;

    aio_drv_dev = &g_ai_drv_dev[audio_dev_id];

    aio_exp_func = (aio_export_func *)cmpi_get_module_func_by_id(OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_set_ai_clk_dir == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    ret = aio_exp_func->pfn_set_ai_clk_dir(audio_dev_id, clk_dir);
    if (ret == TD_SUCCESS) {
        aio_drv_dev->clk_dir = clk_dir;
    }
    return ret;
}

td_s32 ai_drv_get_clk_dir(ot_audio_dev audio_dev_id, audio_clkdir *clk_dir)
{
    aio_export_func *aio_exp_func = TD_NULL;

    aio_exp_func = (aio_export_func *)cmpi_get_module_func_by_id(OT_ID_AIO);
    if ((aio_exp_func == TD_NULL) || (aio_exp_func->pfn_get_ai_clk_dir == TD_NULL)) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }
    return aio_exp_func->pfn_get_ai_clk_dir(audio_dev_id, clk_dir);
}

td_s32 ai_drv_set_acodec_gain(td_s32 gain)
{
    aio_export_func *aio_exp_func = TD_NULL;

    aio_exp_func = (aio_export_func *)cmpi_get_module_func_by_id(OT_ID_AIO);
    if (aio_exp_func == TD_NULL) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    if (aio_exp_func->pfn_set_acodec_gain == TD_NULL) {
        ai_err_trace("aio mod can't set acodec gain.\n");
        return OT_ERR_AI_NOT_SUPPORT;
    }

    return aio_exp_func->pfn_set_acodec_gain(gain);
}

td_s32 ai_drv_get_acodec_gain(td_s32 *gain)
{
    aio_export_func *aio_exp_func = TD_NULL;

    aio_exp_func = (aio_export_func *)cmpi_get_module_func_by_id(OT_ID_AIO);
    if (aio_exp_func == TD_NULL) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    if (aio_exp_func->pfn_get_acodec_gain == TD_NULL) {
        ai_err_trace("aio mod can't get acodec gain.\n");
        return OT_ERR_AI_NOT_SUPPORT;
    }

    return aio_exp_func->pfn_get_acodec_gain(gain);
}

td_s32 ai_drv_set_dmic_gain(ot_audio_dev ai_dev, td_s32 gain)
{
    td_s32 ret;
    aio_export_func *aio_exp_func = TD_NULL;
    aio_drv_dev_ctx *aio_drv_dev = TD_NULL;

    aio_drv_dev = &g_ai_drv_dev[ai_dev];

    aio_exp_func = (aio_export_func *)cmpi_get_module_func_by_id(OT_ID_AIO);
    if (aio_exp_func == TD_NULL) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    if (aio_exp_func->pfn_set_ai_dmic_gain == TD_NULL) {
        ai_err_trace("aio mod can't set dmic gain.\n");
        return OT_ERR_AI_NOT_SUPPORT;
    }

    ret = aio_exp_func->pfn_set_ai_dmic_gain(ai_dev, gain);
    if (ret == TD_SUCCESS) {
        aio_drv_dev->dmic_gain = gain;
    }
    return ret;
}

td_s32 ai_drv_get_dmic_gain(ot_audio_dev ai_dev, td_s32 *gain)
{
    aio_export_func *aio_exp_func = TD_NULL;

    aio_exp_func = (aio_export_func *)cmpi_get_module_func_by_id(OT_ID_AIO);
    if (aio_exp_func == TD_NULL) {
        ai_emerg_trace("aio mod may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    if (aio_exp_func->pfn_get_ai_dmic_gain == TD_NULL) {
        ai_err_trace("aio mod can't get dmic gain.\n");
        return OT_ERR_AI_NOT_SUPPORT;
    }

    return aio_exp_func->pfn_get_ai_dmic_gain(ai_dev, gain);
}
