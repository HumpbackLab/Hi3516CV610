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

#include "ao.h"

#include "ot_osal.h"
#include "securec.h"

#include "ot_common.h"
#include "ot_debug.h"
#include "dev_ext.h"
#include "ao_trans.h"
#include "ao_drv.h"
#include "mod_ext.h"
#include "ao_ext.h"
#include "proc_ext.h"
#include "mkp_aio.h"
#include "mkp_sys.h"
#include "sys_ext.h"
#include "aiao_hal_comm.h"
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
#include "ao_proc.h"
#endif

#include "ot_ao_export.h"

#define AO_STATE_STARTED   0
#define AO_STATE_STOPING   1
#define AO_STATE_STOPED    2

#define ao_check_mod_start_return() \
    do { \
        if (g_ao_state != AO_STATE_STARTED) { \
            ao_warn_trace("ao_state is not started.\n"); \
            return OT_ERR_AO_NOT_READY; \
        } \
    } while (0)

#ifdef CONFIG_OT_AUDIO_ONLY_DRIVER_SUPPORT
/* 只支持驱动的情况下无须开放ioctl，直接返回 */
#define ao_check_ioctl_return() \
    do { \
        return OT_ERR_AO_NOT_PERM; \
    } while (0)
#else
#define ao_check_ioctl_return() \
    do { \
        ao_check_mod_start_return(); \
    } while (0)
#endif
static osal_dev *g_ao_umapd;
static osal_atomic g_ao_user_ref = { 0 };
static td_u32 g_ao_state = AO_STATE_STOPED;

static aio_spin_lock_s g_ao_buf_lock;

aio_spin_lock_s *ao_get_buf_lock(td_void)
{
    return &g_ao_buf_lock;
}

static ot_ao_export_symbol g_ao_export_symbol = {0};

ot_ao_export_symbol *ot_ao_get_export_symbol(td_void)
{
    return &g_ao_export_symbol;
}

td_s32 ao_register_extern_call_back(ot_ao_export_callback *ao_export_callback)
{
    if (ao_export_callback == TD_NULL) {
        ao_err_trace("ao_export_callback is null.\n");
        return OT_ERR_AO_NULL_PTR;
    }

    (ao_drv_get_export_callback())->ao_notify = ao_export_callback->ao_notify;
    return TD_SUCCESS;
}

static int ao_open(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static int ao_close(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static td_s32 ao_receive_frm_check(td_s32 dev_id, td_s32 chn_id,
    const aio_dev_ctx *dev_ctx, const audio_frame_combine *audio_frm)
{
    td_u32 scr_point_num_per_frame;

    if (dev_ctx->enable != TD_TRUE) {
        ao_err_trace("ao_chn(%d,%d) is disabled or paused.\n", dev_id, chn_id);
        return OT_ERR_AO_NOT_ENABLED;
    }

    /* 避免因AO的声道模式为立体声时时可能发生coredump的情况 */
    if ((dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) &&
        (chn_id >= (td_s32)(dev_ctx->aio_attr.chn_cnt / 2))) { /* 2: stereo */
        ao_err_trace("ao_dev(%d) in stereo mode, invalid chn_id(%d) for chn_cnt(%d)!\n",
            dev_id, chn_id, dev_ctx->aio_attr.chn_cnt);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* 避免当AI和AO的采样点数不匹配时可能发生coredump的情况，24bit裁剪的情况单独考虑 */
    if ((dev_ctx->aio_attr.bit_width != audio_frm->frm.bit_width) &&
        !((audio_frm->frm.bit_width == OT_AUDIO_BIT_WIDTH_16) &&
        (dev_ctx->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_24) && (dev_ctx->aio_attr.expand_flag == OT_AI_CUT))) {
        ao_err_trace("ao_chn(%d,%d) receive a frame which not match its bit_width.\n", dev_id, chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (audio_frm->frm.bit_width == OT_AUDIO_BIT_WIDTH_24) {
        scr_point_num_per_frame = (audio_frm->frm.len / (audio_frm->frm.bit_width + 2)); /* 2:bytes */
    } else {
        scr_point_num_per_frame = (audio_frm->frm.len / (audio_frm->frm.bit_width + 1));
    }

    if (dev_ctx->aio_attr.point_num_per_frame != scr_point_num_per_frame) {
        ao_err_trace("ao_chn(%d,%d) receive a frame which not match its points(%d to %d).\n",
            dev_id, chn_id, scr_point_num_per_frame, dev_ctx->aio_attr.point_num_per_frame);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_void ao_frm_16bit_to_24bit(td_u8 *virt_addr, td_u32 point_num_per_frame)
{
    td_u16 *src_buf = (td_u16 *)virt_addr;
    td_u32 *dest_buf = (td_u32 *)virt_addr;
    td_s32 index;
    td_u32 temp;
    for (index = (point_num_per_frame - 1); index >= 0; index--) {
        temp = ((td_u32)(src_buf[index])) << 16; /* 16bit位宽数据左移16位成为24bit位宽数据（用4字节的高24bit储存） */
        dest_buf[index] = temp;
    }
}

static td_s32 ao_receive_frame_to_chn_buf(ao_chn_ctx *chn_ctx, td_s32 dev_id,
    td_s32 chn_id, const audio_frame_combine *audio_frm, td_s32 frm_index)
{
    td_s32 ret;
    audio_pack *pack = TD_NULL;
    aio_dev_ctx *dev_ctx = ao_get_dev_ctx(dev_id);

    /* 通道状态必须是使能，或者暂停 */
    if ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) {
        ao_err_trace("ao_chn(%d,%d) is disabled or paused.\n", dev_id, chn_id);
        return OT_ERR_AO_NOT_ENABLED;
    }

    /* 将音频帧数据拷贝到chn buf，如果buf满直接丢帧 */
    if (buf_is_full(&chn_ctx->buf)) {
        ao_warn_trace("chn buf of ao_chn(%d,%d) is full.\n", dev_id, chn_id);
        return OT_ERR_AO_BUF_FULL;
    }

    pack = &(buf_get_write(&chn_ctx->buf));
    /* 避免MONO--》STEREO时由于audio_frm->frm.virt_addr[1]为NULL而引起coredump的情况 */
    if (audio_frm->frm.virt_addr[frm_index] != TD_NULL) {
        ret = memcpy_s(pack->data, chn_ctx->buf.pack_len,
            (void *)audio_frm->frm.virt_addr[frm_index], audio_frm->frm.len);
        if (ret != EOK) {
            ao_err_trace("ao_chn(%d,%d) data memcpy_s failed with 0x%x.\n", dev_id, chn_id, ret);
            return OT_ERR_AO_ILLEGAL_PARAM;
        }

        /* 16bit扩展到24bit处理 */
        if ((dev_ctx->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_24) && (dev_ctx->aio_attr.expand_flag == OT_AI_CUT) &&
            (audio_frm->frm.bit_width == OT_AUDIO_BIT_WIDTH_16)) {
            ao_frm_16bit_to_24bit(pack->data, dev_ctx->aio_attr.point_num_per_frame);
        }
    }
    buf_finish_write(&chn_ctx->buf);

    return TD_SUCCESS;
}

static td_s32 ao_receive_frm(td_s32 dev_id, td_s32 chn_id, td_bool block,
    mpp_data_type data_type, td_void *data)
{
    audio_frame_combine *audio_frm = TD_NULL;
    td_s32 chn_per_frm, i, ao_chn_id, ret;
    ao_chn_ctx *chn_ctx = TD_NULL;
    aio_dev_ctx *dev_ctx = TD_NULL;
    unsigned long lockflag;
    ot_audio_snd_mode snd_mode;

    ot_unused(block);
    ao_check_null_ptr_return(data);
    audio_frm = (audio_frame_combine *)data;

    if (data_type != MPP_DATA_AUDIO_FRAME) {
        ao_err_trace("data_type(%d) is not audio frame.\n", data_type);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    ao_check_dev_return(dev_id);
    ao_check_chn_id_return(chn_id);
    dev_ctx = ao_get_dev_ctx(dev_id);

    snd_mode = (chn_id == OT_AO_SYS_CHN_ID) ? OT_AUDIO_SOUND_MODE_MONO : dev_ctx->aio_attr.snd_mode;

    aio_spin_lock_irqsave(&g_ao_buf_lock, lockflag);

    ret = ao_receive_frm_check(dev_id, chn_id, dev_ctx, audio_frm);
    if (ret != TD_SUCCESS) {
        aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);
        return ret;
    }

    chn_per_frm = aio_chn_num_per_frm(snd_mode);

    for (i = 0; i < chn_per_frm; i++) {
        ao_chn_id = ao_get_chn_id(dev_id, chn_id) + (dev_ctx->aio_attr.chn_cnt / 2) * i; /* 2: stereo */
        chn_ctx = ao_get_chn_ctx(ao_chn_id);
        if (chn_ctx == TD_NULL) {
            ao_err_trace("ao_chn(%d,%d) ctx is null.\n", dev_id, chn_id);
            aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);
            return OT_ERR_AO_NOT_READY;
        }

        ret = ao_receive_frame_to_chn_buf(chn_ctx, dev_id, chn_id, audio_frm, i);
        if (ret != TD_SUCCESS) {
            aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);
            return ret;
        }
    }

    aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);

    return TD_SUCCESS;
}

static td_s32 ao_enable_chn_set_ctx(ot_audio_dev ao_dev, ot_ao_chn ao_chn)
{
    ao_chn_ctx *chn_ctx = TD_NULL;
    td_s32 chn_id;
    unsigned long lock_flag;

    chn_id = ao_get_chn_id(ao_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    aio_spin_lock_irqsave(&g_ao_buf_lock, lock_flag);
    chn_ctx->chn_state = AIO_CHN_ENABLE;
    aio_spin_unlock_irqrestore(&g_ao_buf_lock, lock_flag);

    osal_sem_up(&chn_ctx->sem);

    ao_info_trace("ao_chn(%d,%d) enable ok!\n", ao_dev, ao_chn);

    return TD_SUCCESS;
}

static td_s32 ao_disable_chn_set_ctx(ot_audio_dev ao_dev, ot_ao_chn ao_chn, aio_dev_ctx *dev_ctx)
{
    ao_chn_ctx *chn_ctx = TD_NULL;
    td_s32 chn_id;
    unsigned long lock_flag;

    chn_id = ao_get_chn_id(ao_dev, ao_chn);

    chn_ctx = ao_get_chn_ctx(chn_id);
    if (chn_ctx == TD_NULL) {
        ao_err_trace("ao_chn(%d,%d) ctx is null.\n", ao_dev, ao_chn);
        return OT_ERR_AO_INVALID_CHN_ID;
    }

    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }
    if ((chn_ctx->chn_state == AIO_CHN_DISABLE) || (chn_ctx->chn_state == AIO_CHN_ORIGINAL)) {
        chn_ctx->chn_state = AIO_CHN_DISABLE;
        osal_sem_up(&chn_ctx->sem);
        return TD_SUCCESS;
    }

    aio_spin_lock_irqsave(&g_ao_buf_lock, lock_flag);
    /* set disable state, and must wake the putframe proc */
    chn_ctx->chn_state = AIO_CHN_DISABLE;
    aio_spin_unlock_irqrestore(&g_ao_buf_lock, lock_flag);

    chn_ctx->save_file_info.cfg = TD_FALSE;

    osal_wait_wakeup(&dev_ctx->wait);

    osal_sem_up(&chn_ctx->sem);

    ao_info_trace("ao_chn(%d,%d) disable ok!\n", ao_dev, ao_chn);

    return TD_SUCCESS;
}

static td_s32 ao_enable_chn(ot_audio_dev aio_dev, ot_ao_chn ao_chn)
{
    aio_dev_ctx *dev_ctx = TD_NULL;
    td_s32 ret, i, chn_per_frm;
    ot_audio_snd_mode snd_mode;

    ao_check_func_entrance_return(OT_ID_AIO);
    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);

    dev_ctx = ao_get_dev_ctx(aio_dev);

    snd_mode = (ao_chn == OT_AO_SYS_CHN_ID) ? OT_AUDIO_SOUND_MODE_MONO : dev_ctx->aio_attr.snd_mode;

    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备需要使能 */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ao_err_trace("ao_dev(%d) is disabled.\n", aio_dev);
        return OT_ERR_AO_NOT_ENABLED;
    }

    if (ao_chn == OT_AO_SYS_CHN_ID) {
        ret = ao_enable_chn_set_ctx(aio_dev, ao_chn);
        if (ret != TD_SUCCESS) {
            osal_sem_up(&dev_ctx->sem);
            return ret;
        }
    } else {
        chn_per_frm = aio_chn_num_per_frm(snd_mode);
        if (ao_chn >= ((td_s32)dev_ctx->aio_attr.chn_cnt / chn_per_frm)) {
            osal_sem_up(&dev_ctx->sem);
            ao_err_trace("invalid ao_chn(%d,%d), or can't handle right channels for stereo mode.\n",
                aio_dev, ao_chn);
            return OT_ERR_AO_INVALID_CHN_ID;
        }
        for (i = 0; i < chn_per_frm; i++) {
            ao_chn += (dev_ctx->aio_attr.chn_cnt / 2) * i; /* 2: stereo */
            ret = ao_enable_chn_set_ctx(aio_dev, ao_chn);
            if (ret != TD_SUCCESS) {
                osal_sem_up(&dev_ctx->sem);
                return ret;
            }
        }
    }

    osal_sem_up(&dev_ctx->sem);
    return TD_SUCCESS;
}

static td_s32 ao_disable_chn(ot_audio_dev aio_dev, ot_ao_chn ao_chn)
{
    td_s32 ret, i, chn_per_frm;
    aio_dev_ctx *dev_ctx = TD_NULL;
    ot_audio_snd_mode snd_mode;

    ao_check_func_entrance_return(OT_ID_AIO);
    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);

    dev_ctx = ao_get_dev_ctx(aio_dev);

    snd_mode = (ao_chn == OT_AO_SYS_CHN_ID) ? OT_AUDIO_SOUND_MODE_MONO : dev_ctx->aio_attr.snd_mode;

    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }
    chn_per_frm = aio_chn_num_per_frm(snd_mode);
    /* 如果设备当前不存在此通道则返回成功 */
    if (ao_chn >= ((td_s32)dev_ctx->aio_attr.chn_cnt / chn_per_frm)) {
        osal_sem_up(&dev_ctx->sem);
        return TD_SUCCESS;
    }
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        return TD_SUCCESS;
    }

    for (i = 0; i < chn_per_frm; i++) {
        ao_chn += (dev_ctx->aio_attr.chn_cnt / 2) * i; /* 2: stereo */
        ret = ao_disable_chn_set_ctx(aio_dev, ao_chn, dev_ctx);
        if (ret != TD_SUCCESS) {
            osal_sem_up(&dev_ctx->sem);
            return ret;
        }
    }

    osal_sem_up(&dev_ctx->sem);
    return TD_SUCCESS;
}

static td_s32 ao_pause_chn(ot_audio_dev aio_dev, ot_ao_chn ao_chn)
{
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx_temp = TD_NULL;
    aio_dev_ctx *dev_ctx = TD_NULL;
    td_s32 chn_per_frm;
    unsigned long lockflag;
    ot_audio_snd_mode snd_mode;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);

    chn_id = ao_get_chn_id(aio_dev, ao_chn);
    chn_ctx_temp = ao_get_chn_ctx(chn_id);
    dev_ctx = ao_get_dev_ctx(aio_dev);

    snd_mode = (ao_chn == OT_AO_SYS_CHN_ID) ? OT_AUDIO_SOUND_MODE_MONO : dev_ctx->aio_attr.snd_mode;

    chn_per_frm = aio_chn_num_per_frm(snd_mode);
    ao_check_chn_id_for_dev_return(ao_chn, aio_dev, dev_ctx->aio_attr.chn_cnt, chn_per_frm);

    if (osal_sem_down(&chn_ctx_temp->sem)) {
        return -ERESTARTSYS;
    }

    /* check AO chn is enable or pause state */
    if ((chn_ctx_temp->chn_state == AIO_CHN_DISABLE) || (chn_ctx_temp->chn_state == AIO_CHN_ORIGINAL)) {
        osal_sem_up(&chn_ctx_temp->sem);
        ao_err_trace("when ao_chn(%d,%d) is disabled, can not pause it.\n", aio_dev, ao_chn);
        return OT_ERR_AO_NOT_ENABLED;
    }

    aio_spin_lock_irqsave(&g_ao_buf_lock, lockflag);
    chn_ctx_temp->chn_state = AIO_CHN_PAUSE;

    if (snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        td_s32 smp_chn;
        ao_chn_ctx *other_chn_ctx_tmp = TD_NULL;
        if (ao_chn < (ot_ao_chn)(dev_ctx->aio_attr.chn_cnt / 2)) { /* 2: stereo */
            smp_chn = chn_id + (dev_ctx->aio_attr.chn_cnt / 2); /* 2: stereo */
        } else {
            smp_chn = chn_id - (dev_ctx->aio_attr.chn_cnt / 2); /* 2: stereo */
        }

        other_chn_ctx_tmp = ao_get_chn_ctx(smp_chn);
        if (other_chn_ctx_tmp == TD_NULL) {
            ao_err_trace("ao_chn(%d,%d) ctx is null.\n", aio_dev, smp_chn);
            aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);
            osal_sem_up(&chn_ctx_temp->sem);
            return OT_ERR_AO_NOT_READY;
        }

        other_chn_ctx_tmp->chn_state = AIO_CHN_PAUSE;
    }
    aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);

    osal_sem_up(&chn_ctx_temp->sem);

    ao_info_trace("pause ao_chn(%d,%d) ok.\n", aio_dev, ao_chn);
    return TD_SUCCESS;
}

static td_s32 ao_resume_chn(ot_audio_dev aio_dev, ot_ao_chn ao_chn)
{
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx = TD_NULL;
    ao_chn_ctx *right_chn_buf = TD_NULL;
    aio_dev_ctx *dev_ctx = TD_NULL;
    td_s32 chn_per_frm;
    unsigned long lockflag;
    ot_audio_snd_mode snd_mode;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);

    chn_id = ao_get_chn_id(aio_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);
    dev_ctx = ao_get_dev_ctx(aio_dev);

    snd_mode = (ao_chn == OT_AO_SYS_CHN_ID) ? OT_AUDIO_SOUND_MODE_MONO : dev_ctx->aio_attr.snd_mode;

    chn_per_frm = aio_chn_num_per_frm(snd_mode);
    ao_check_chn_id_for_dev_return(ao_chn, aio_dev, dev_ctx->aio_attr.chn_cnt, chn_per_frm);

    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }
    /* check AO chn is enable or pause state */
    if ((chn_ctx->chn_state == AIO_CHN_DISABLE) || (chn_ctx->chn_state == AIO_CHN_ORIGINAL)) {
        osal_sem_up(&chn_ctx->sem);
        ao_err_trace("ao_chn(%d,%d) is not paused or enabled, can not resume it.\n", aio_dev, ao_chn);
        return OT_ERR_AO_NOT_ENABLED;
    }

    aio_spin_lock_irqsave(&g_ao_buf_lock, lockflag);
    /* change chn state to enable, note:there is not resume state */
    if (snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        ot_ao_chn ao_right_chn = ao_chn + (dev_ctx->aio_attr.chn_cnt / 2); /* 2: stereo */
        if (ao_right_chn < 0 || ao_right_chn >= OT_AO_MAX_CHN_NUM) {
            aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);
            osal_sem_up(&chn_ctx->sem);
            ao_err_trace("invalid ao_right_chn(%d) for stereo mode.\n", ao_right_chn);
            return OT_ERR_AO_INVALID_CHN_ID;
        }

        right_chn_buf = ao_get_chn_ctx(ao_get_chn_id(aio_dev, ao_right_chn));
        right_chn_buf->chn_state = AIO_CHN_ENABLE;
    }
    chn_ctx->chn_state = AIO_CHN_ENABLE;
    aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);

    osal_wait_wakeup(&dev_ctx->wait);

    osal_sem_up(&chn_ctx->sem);

    ao_info_trace("resume ao_chn(%d,%d) ok.\n", aio_dev, ao_chn);
    return TD_SUCCESS;
}

static td_s32 ao_clear_chn_buf(ot_audio_dev aio_dev, ot_ao_chn ao_chn)
{
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx = TD_NULL;
    aio_dev_ctx *dev_ctx = TD_NULL;
    td_s32 i, chn_per_frm;
    unsigned long lockflag;
    ot_audio_snd_mode snd_mode;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);

    dev_ctx = ao_get_dev_ctx(aio_dev);

    snd_mode = (ao_chn == OT_AO_SYS_CHN_ID) ? OT_AUDIO_SOUND_MODE_MONO : dev_ctx->aio_attr.snd_mode;

    chn_per_frm = aio_chn_num_per_frm(snd_mode);
    ao_check_chn_id_for_dev_return(ao_chn, aio_dev, dev_ctx->aio_attr.chn_cnt, chn_per_frm);

    for (i = 0; i < chn_per_frm; i++) {
        chn_id = ao_get_chn_id(aio_dev, ao_chn) + (dev_ctx->aio_attr.chn_cnt / 2) * i; /* 2: stereo */
        chn_ctx = ao_get_chn_ctx(chn_id);
        if (chn_ctx == TD_NULL) {
            ao_err_trace("ao_chn(%d,%d) ctx is null.\n", aio_dev, ao_chn);
            return OT_ERR_AO_NOT_READY;
        }

        if (osal_sem_down(&chn_ctx->sem)) {
            return -ERESTARTSYS;
        }

        if (chn_ctx->dev_enable != TD_TRUE) {
            osal_sem_up(&chn_ctx->sem);
            ao_err_trace("ao_dev(%d) is disabled.\n", aio_dev);
            return OT_ERR_AO_NOT_ENABLED;
        }

        /* 通道未使能或暂停的情况下，返回出错 */
        if ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) {
            osal_sem_up(&chn_ctx->sem);
            ao_err_trace("ao_chn(%d,%d) is disabled.\n",
                aio_dev, ao_chn + (dev_ctx->aio_attr.chn_cnt / 2) * i); /* 2: stereo */
            return OT_ERR_AO_NOT_ENABLED;
        }

        /* 将读写指针都置为0 */
        aio_spin_lock_irqsave(&g_ao_buf_lock, lockflag);
        aio_buf_reset(&chn_ctx->buf);
        aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);
        /*
          * 必须唤醒发送音频帧的等待队列， 因为其可能正在阻塞状态中，无人将其唤醒;
          * 由于已经将缓冲区置为空，因此中断中一直没有数据，也就无法唤醒等待队列。
          */
        osal_wait_wakeup(&dev_ctx->wait);

        osal_sem_up(&chn_ctx->sem);
    }

    return TD_SUCCESS;
}

static td_s32 ao_get_chn_state(ot_audio_dev aio_dev, ot_ao_chn ao_chn, aio_chn_state *chn_state)
{
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx = TD_NULL;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);
    ao_check_null_ptr_return(chn_state);

    chn_id = ao_get_chn_id(aio_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);

    *chn_state = chn_ctx->chn_state;
    return TD_SUCCESS;
}

static td_s32 ao_query_chn_state(ot_audio_dev aio_dev, ot_ao_chn ao_chn, ot_ao_chn_state *status)
{
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx = TD_NULL;
    unsigned long lockflag;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);
    ao_check_null_ptr_return(status);

    chn_id = ao_get_chn_id(aio_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    if (chn_ctx->dev_enable != TD_TRUE) {
        osal_sem_up(&chn_ctx->sem);
        ao_err_trace("ao_dev(%d) is disabled.\n", aio_dev);
        return OT_ERR_AO_NOT_ENABLED;
    }

    /* 通道已经关闭或初始状态的情况下，返回出错 */
    if ((chn_ctx->chn_state == AIO_CHN_DISABLE) || (chn_ctx->chn_state == AIO_CHN_ORIGINAL)) {
        osal_sem_up(&chn_ctx->sem);
        ao_err_trace("ao_chn(%d,%d) is disabled or in original state, it's not permit to query chn state.\n",
            aio_dev, ao_chn);
        return OT_ERR_AO_NOT_ENABLED;
    }

    /* 获取通道buffer的空闲个数,使用个数，总个数 */
    aio_spin_lock_irqsave(&g_ao_buf_lock, lockflag);

    status->chn_total_num = chn_ctx->buf.pack_cnt;
    status->chn_free_num  = buf_free_count(&chn_ctx->buf);
    status->chn_busy_num  = buf_busy_count(&chn_ctx->buf);

    aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);

    osal_sem_up(&chn_ctx->sem);

    return TD_SUCCESS;
}

static td_u32 ao_get_chn_buf_left_data_len(ot_audio_dev aio_dev, ot_ao_chn ao_chn)
{
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx = TD_NULL;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);

    chn_id = ao_get_chn_id(aio_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);

    return (chn_ctx->buf.pack_len * buf_busy_count(&chn_ctx->buf));
}

static td_s32 ao_get_byte_per_sample(ot_audio_bit_width bit_width, td_u32 *byte_per_sample)
{
    switch (bit_width) {
        case OT_AUDIO_BIT_WIDTH_8:
            *byte_per_sample = 1;
            break;

        case OT_AUDIO_BIT_WIDTH_16:
            *byte_per_sample = 2; /* 2: bytes */
            break;

        case OT_AUDIO_BIT_WIDTH_24:
            *byte_per_sample = 4; /* 4: bytes */
            break;

        default:
            ao_err_trace("invalid bit_width(%d).\n", bit_width);
            return OT_ERR_AO_ILLEGAL_PARAM;
    }
    return TD_SUCCESS;
}

static td_s32 ao_get_chn_delay(ot_audio_dev aio_dev, ot_ao_chn ao_chn, td_u32 *delay_ms)
{
    td_s32 ret;
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx = TD_NULL;
    aio_dev_ctx *dev_ctx = TD_NULL;
    td_u32 chn_buf_left, dma_buf_left, byte_per_sample;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);
    ao_check_null_ptr_return(delay_ms);

    dev_ctx = ao_get_dev_ctx(aio_dev);

    chn_id = ao_get_chn_id(aio_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    if (chn_ctx->dev_enable != TD_TRUE) {
        osal_sem_up(&chn_ctx->sem);
        ao_err_trace("ao_dev(%d) is disabled.\n", aio_dev);
        return OT_ERR_AO_NOT_ENABLED;
    }

    /* 通道已经关闭或初始状态的情况下，返回出错 */
    if ((chn_ctx->chn_state == AIO_CHN_DISABLE) || (chn_ctx->chn_state == AIO_CHN_ORIGINAL)) {
        osal_sem_up(&chn_ctx->sem);
        ao_err_trace("ao_chn(%d,%d) is disabled or in original state, it's not permit to query chn state.\n",
            aio_dev, ao_chn);
        return OT_ERR_AO_NOT_ENABLED;
    }

    /* 获取DMA buf中所有通道总共的剩余数据量 */
    ret = ao_drv_get_dma_buf_left_len(aio_dev, &dma_buf_left);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&chn_ctx->sem);
        return ret;
    }

    /* 获取通道buf的剩余数据量 */
    chn_buf_left = ao_get_chn_buf_left_data_len(aio_dev, ao_chn);

    /* 获取单个采样点数据对应的字节数 */
    ret = ao_get_byte_per_sample(dev_ctx->aio_attr.bit_width, &byte_per_sample);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&chn_ctx->sem);
        return ret;
    }

    /* 计算delay */
    *delay_ms = ((chn_buf_left + dma_buf_left / dev_ctx->aio_attr.chn_cnt) * 1000) / /* 1000: 1s=1000ms */
        (byte_per_sample * dev_ctx->aio_attr.sample_rate);

    osal_sem_up(&chn_ctx->sem);

    return TD_SUCCESS;
}

static td_s32 ao_put_frame_wait_condition_call_back(const td_void *param)
{
    ao_chn_ctx *chn_ctx = TD_NULL;
    td_s32 condition;

    if (param == TD_NULL) {
        return TD_FALSE;
    }

    chn_ctx = (ao_chn_ctx*)param;
    condition = (td_s32)(((!buf_is_full(&chn_ctx->buf)) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) ||
                         ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) ||
                         (g_ao_state != AO_STATE_STARTED));

    return condition;
}

static td_s32 ao_get_put_frame_wait_condition(ot_audio_dev ao_dev, ot_ao_chn ao_chn, td_s32 milli_sec)
{
    td_s32 ret;
    td_s32 chn_id;
    aio_dev_ctx *dev_ctx = TD_NULL;
    ao_chn_ctx *chn_ctx = TD_NULL;

    chn_id = ao_get_chn_id(ao_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);
    dev_ctx = ao_get_dev_ctx(ao_dev);

    if (milli_sec == -1) {
        ret = osal_wait_interruptible(&dev_ctx->wait,
            ao_put_frame_wait_condition_call_back, (td_void *)chn_ctx);
        if (ret != TD_SUCCESS) {
            ao_err_trace("wait frm error, ao_chn(%d,%d) state:%d.\n", ao_dev, ao_chn, chn_ctx->chn_state);
            return -ERESTARTSYS;
        }
    } else if (milli_sec == 0) {
        ao_warn_trace("ao_chn(%d, %d) frame buf is full.\n", ao_dev, ao_chn);
        return OT_ERR_AO_BUF_FULL;
    } else {
        ret = osal_wait_timeout_interruptible(&dev_ctx->wait,
            ao_put_frame_wait_condition_call_back, (td_void *)chn_ctx, milli_sec);
        if (ret < 0) {
            ao_err_trace("wait frm error, ao_chn(%d,%d) state:%d.\n", ao_dev, ao_chn, chn_ctx->chn_state);
            return -ERESTARTSYS;
        } else if (ret == 0) {
            ao_warn_trace("ao_chn(%d,%d) frame buf is full and timeout.\n", ao_dev, ao_chn);
            return OT_ERR_AO_BUF_FULL;
        }
    }

    return TD_SUCCESS;
}

static td_s32 ao_put_chn_frame(ot_audio_dev ao_dev, ot_ao_chn ao_chn, td_s32 milli_sec,
    const td_u8 *virt_addr, td_u32 len)
{
    td_s32 chn_id = ao_get_chn_id(ao_dev, ao_chn);
    ao_chn_ctx *chn_ctx = ao_get_chn_ctx(chn_id);
    audio_pack *pack = TD_NULL;
    unsigned long lockflag;
    td_s32 ret;

    if (chn_ctx == TD_NULL) {
        ao_err_trace("ao_chn(%d,%d) ctx is null.\n", ao_dev, ao_chn);
        return OT_ERR_AO_INVALID_CHN_ID;
    }

    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 通道状态必须是使能，或者暂停 */
    if ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) {
        osal_sem_up(&chn_ctx->sem);
        ao_warn_trace("ao_chn(%d,%d) is disabled or paused.\n", ao_dev, ao_chn);
        return OT_ERR_AO_NOT_ENABLED;
    }

    /* 阻塞方式时，等到buf非空为止 */
    aio_spin_lock_irqsave(&g_ao_buf_lock, lockflag);
    while (buf_is_full(&chn_ctx->buf)) {
        aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);
        osal_sem_up(&chn_ctx->sem);

        ret = ao_get_put_frame_wait_condition(ao_dev, ao_chn, milli_sec);
        if (ret != TD_SUCCESS) {
            return ret;
        }

        if (osal_sem_down(&chn_ctx->sem)) {
            return -ERESTARTSYS;
        }

        if (g_ao_state != AO_STATE_STARTED) {
            osal_sem_up(&chn_ctx->sem);
            return OT_ERR_AO_NOT_READY;
        }

        if ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) {
            osal_sem_up(&chn_ctx->sem);
            ao_err_trace("ao_chn(%d,%d) is disabled or paused.\n", ao_dev, ao_chn);
            return OT_ERR_AO_NOT_ENABLED;
        }

        aio_spin_lock_irqsave(&g_ao_buf_lock, lockflag);
    }

    /* 获取通道buf的写指针 */
    pack = &(buf_get_write(&chn_ctx->buf));
    buf_finish_write(&chn_ctx->buf);
    aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);

    /* 由于copy_from_user不能在加自旋锁的情况下调用，故先更新写指针，再将数据拷入节点 */
    if (osal_copy_from_user(pack->data, (void *)virt_addr, len)) {
        osal_sem_up(&chn_ctx->sem);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    osal_sem_up(&chn_ctx->sem);

    return TD_SUCCESS;
}

static td_s32 ao_put_frame(ot_audio_dev aio_dev, ot_ao_chn ao_chn, const aio_frame *aio_frm)
{
    aio_dev_ctx *dev_ctx = TD_NULL;
    const ot_audio_frame *frm = TD_NULL;
    td_s32 i, chn_per_frm;
    td_u32 scr_point_num_per_frame;
    td_s32 ret;
    ot_audio_snd_mode snd_mode;
    td_u32 sample_per_bit;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);
    if (aio_frm == TD_NULL) {
        ao_err_trace("frm for ao_chn(%d,%d) is null.\n", aio_dev, ao_chn);
        return OT_ERR_AO_NULL_PTR;
    }

    frm = &aio_frm->audio_frm.frm;

    dev_ctx = ao_get_dev_ctx(aio_dev);

    snd_mode = (ao_chn == OT_AO_SYS_CHN_ID) ? OT_AUDIO_SOUND_MODE_MONO : dev_ctx->aio_attr.snd_mode;

    chn_per_frm = aio_chn_num_per_frm(snd_mode);
    ao_check_chn_id_for_dev_return(ao_chn, aio_dev, dev_ctx->aio_attr.chn_cnt, chn_per_frm);

    if (dev_ctx->aio_attr.bit_width != frm->bit_width) {
        ao_err_trace("ao_chn(%d,%d) receive a frame(%d) which not match its bit_width(%d).\n",
            aio_dev, ao_chn, frm->bit_width, dev_ctx->aio_attr.bit_width);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (frm->len > (OT_MAX_AO_POINT_NUM * OT_MAX_AUDIO_POINT_BYTES)) {
        ao_err_trace("frame len(%d) is too long.\n", frm->len);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    sample_per_bit = aio_get_bit_cnt(frm->bit_width) / 8; /* 8: 1byte */
    scr_point_num_per_frame = frm->len / sample_per_bit;
    if (dev_ctx->aio_attr.point_num_per_frame != scr_point_num_per_frame) {
        ao_err_trace("ao_chn(%d,%d) receive a frame which not match its points(%d to %d).\n",
                     aio_dev, ao_chn, scr_point_num_per_frame, dev_ctx->aio_attr.point_num_per_frame);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    for (i = 0; i < chn_per_frm; i++) {
        ao_chn += (dev_ctx->aio_attr.chn_cnt / 2) * i; /* 2: stereo */
        ret = ao_put_chn_frame(aio_dev, ao_chn, aio_frm->milli_sec, frm->virt_addr[i], frm->len);
        if (ret != TD_SUCCESS) {
            return ret;
        }
    }

    return TD_SUCCESS;
}

static td_s32 ao_set_chn_resmp_info(ot_audio_dev aio_dev, ot_ao_chn ao_chn, const aio_resmp_info *resmp_info)
{
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx = TD_NULL;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);
    ao_check_null_ptr_return(resmp_info);

    chn_id = ao_get_chn_id(aio_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);

    chn_ctx->resmp_dbg.resmp_enable = resmp_info->resmp_enable;
    chn_ctx->resmp_dbg.resmp_attr.in_point_num = resmp_info->resmp_attr.in_point_num;
    chn_ctx->resmp_dbg.resmp_attr.in_sample_rate = resmp_info->resmp_attr.in_sample_rate;
    chn_ctx->resmp_dbg.resmp_attr.out_sample_rate = resmp_info->resmp_attr.out_sample_rate;

    return TD_SUCCESS;
}

static td_s32 ao_get_chn_resmp_info(ot_audio_dev ao_dev, ot_ao_chn ao_chn, aio_resmp_info *resmp_info)
{
    td_s32 chn_id, ret;
    ao_chn_ctx *chn_ctx = TD_NULL;

    ao_check_dev_return(ao_dev);
    ao_check_chn_id_return(ao_chn);
    ao_check_null_ptr_return(resmp_info);

    chn_id = ao_get_chn_id(ao_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);

    ret = memcpy_s(resmp_info, sizeof(*resmp_info), &(chn_ctx->resmp_dbg), sizeof(chn_ctx->resmp_dbg));
    if (ret != EOK) {
        ao_err_trace("ao_chn(%d,%d) resmp_info memcpy_s failed with 0x%x.\n", ao_dev, ao_chn, ret);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 ao_set_chn_vqe_info(ot_audio_dev aio_dev, ot_ao_chn ao_chn, const ao_vqe_info *vqe_info)
{
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx = TD_NULL;
    td_s32 ret;

    ao_check_chn_id_return(ao_chn);
    ao_check_dev_return(aio_dev);
    ao_check_null_ptr_return(vqe_info);

    chn_id = ao_get_chn_id(aio_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);

    ret = memcpy_s(&chn_ctx->ao_vqe_dbg, sizeof(chn_ctx->ao_vqe_dbg), vqe_info, sizeof(*vqe_info));
    if (ret != EOK) {
        ao_warn_trace("ao_chn(%d,%d) vqe_dbg memcpy_s failed with 0x%x.\n", aio_dev, ao_chn, ret);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static unsigned int ao_poll(osal_poll *poll, void *data)
{
    td_u32 mask = 0;
    td_s32 chn_id = umap_get_chn(data);
    ao_chn_ctx *audio_chn = ao_get_chn_ctx(chn_id);
    aio_dev_ctx *dev_ctx = ao_get_dev_ctx(ao_get_dev_by_chn_id(chn_id));
    unsigned long lockflag;

    if ((audio_chn == TD_NULL) || (dev_ctx == TD_NULL)) {
        return mask;
    }

    if ((dev_ctx->enable != TD_TRUE) ||
        ((audio_chn->chn_state != AIO_CHN_ENABLE) && (audio_chn->chn_state != AIO_CHN_PAUSE))) {
            return mask;
        }

    osal_poll_wait(poll, &dev_ctx->wait);
    /* can write */
    aio_spin_lock_irqsave(&g_ao_buf_lock, lockflag);
    if (!buf_is_full(&audio_chn->buf)) {
        mask |= OSAL_POLLOUT | OSAL_POLLRDNORM;
    }
    aio_spin_unlock_irqrestore(&g_ao_buf_lock, lockflag);
    return mask;
}

static td_s32 ao_set_track_mode(ot_audio_dev aio_dev, ot_audio_track_mode track_mode)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ao_check_func_entrance_return(OT_ID_AIO);
    ao_check_dev_return(aio_dev);
    dev_ctx = ao_get_dev_ctx(aio_dev);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备没有使用时，不能设置track mode */
    if (dev_ctx->enable != TD_TRUE) {
        ao_err_trace("ao_dev(%d) is disabled.\n", aio_dev);
        osal_sem_up(&dev_ctx->sem);
        return OT_ERR_AO_NOT_ENABLED;
    }

    ret = ao_drv_set_track_mode(aio_dev, track_mode);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

static td_s32 ao_get_track_mode(ot_audio_dev aio_dev, ot_audio_track_mode *track_mode)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ao_check_func_entrance_return(OT_ID_AIO);
    ao_check_dev_return(aio_dev);
    ao_check_null_ptr_return(track_mode);

    dev_ctx = ao_get_dev_ctx(aio_dev);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备没有使用时，不能设置track mode */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ao_err_trace("ao_dev(%d) is disabled.\n", aio_dev);
        return OT_ERR_AO_NOT_ENABLED;
    }

    ret = ao_drv_get_track_mode(aio_dev, track_mode);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

static td_s32 ao_set_volume(ot_audio_dev aio_dev, td_s32 volume_db)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ao_check_func_entrance_return(OT_ID_AIO);
    ao_check_dev_return(aio_dev);
    dev_ctx = ao_get_dev_ctx(aio_dev);
    if (osal_sem_down(&dev_ctx->sem)) {
        return (-ERESTARTSYS);
    }

    /* 设备没有使用时，不能设置track mode */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ao_err_trace("ao_dev(%d) is disabled.\n", aio_dev);
        return OT_ERR_AO_NOT_ENABLED;
    }

    ret = ao_drv_set_volume(aio_dev, volume_db);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

static td_s32 ao_get_volume(ot_audio_dev aio_dev, td_s32 *volume_db)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ao_check_func_entrance_return(OT_ID_AIO);
    ao_check_dev_return(aio_dev);
    ao_check_null_ptr_return(volume_db);

    dev_ctx = ao_get_dev_ctx(aio_dev);
    if (osal_sem_down(&dev_ctx->sem)) {
        return (-ERESTARTSYS);
    }

    /* 设备没有使用时，不能设置track mode */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ao_err_trace("ao_dev(%d) is disabled.\n", aio_dev);
        return OT_ERR_AO_NOT_ENABLED;
    }

    ret = ao_drv_get_volume(aio_dev, volume_db);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

static td_s32 ao_set_clk_dir(ot_audio_dev audio_dev_id, audio_clkdir clk_dir)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ao_check_func_entrance_return(OT_ID_AIO);
    ao_check_dev_return(audio_dev_id);

    dev_ctx = ao_get_dev_ctx(audio_dev_id);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备设置属性前或使能后，不能设置clock dir */
    if ((dev_ctx->cfg == TD_FALSE) || (dev_ctx->enable == TD_TRUE)) {
        osal_sem_up(&dev_ctx->sem);
        ao_err_trace("ao_dev(%d) cannot set clock dir.\n", audio_dev_id);
        return OT_ERR_AO_NOT_PERM;
    }

    ret = ao_drv_set_clk_dir(audio_dev_id, clk_dir);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

static td_s32 ao_get_clk_dir(ot_audio_dev audio_dev_id, audio_clkdir *clk_dir)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ao_check_func_entrance_return(OT_ID_AIO);
    ao_check_dev_return(audio_dev_id);
    ao_check_null_ptr_return(clk_dir);

    dev_ctx = ao_get_dev_ctx(audio_dev_id);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备设置属性前或使能后，不能获取clock dir */
    if ((dev_ctx->cfg == TD_FALSE) || (dev_ctx->enable == TD_TRUE)) {
        osal_sem_up(&dev_ctx->sem);
        ao_err_trace("ao_dev(%d) cannot get clock dir.\n", audio_dev_id);
        return OT_ERR_AO_NOT_PERM;
    }

    ret = ao_drv_get_clk_dir(audio_dev_id, clk_dir);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

static td_s32 ao_set_mute(ot_audio_dev aio_dev, const audio_mute *mute)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ao_check_func_entrance_return(OT_ID_AIO);
    ao_check_dev_return(aio_dev);
    ao_check_null_ptr_return(mute);

    dev_ctx = ao_get_dev_ctx(aio_dev);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备没有使用时，不能设置track mode */
    if (dev_ctx->enable != TD_TRUE) {
        ao_err_trace("ao_dev(%d) is disabled.\n", aio_dev);
        osal_sem_up(&dev_ctx->sem);
        return OT_ERR_AO_NOT_ENABLED;
    }

    ret = ao_drv_set_mute(aio_dev, mute->enable, &mute->fade);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

#define AO_PATH_NAME_MAXLEN  256
#define AO_SAVE_FILE_MAXSIZE (10 * 1024) /* 10M */
#define AO_SAVE_FILE_MINSIZE 1           /* 1K */
static td_s32 ao_set_save_file_check(ao_chn_ctx *chn_ctx, ot_audio_dev aio_dev, ot_ao_chn ao_chn,
    const ot_audio_save_file_info *save_file_info)
{
    if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
        ao_err_trace("ao_chn(%d,%d) is disabled.\n", aio_dev, ao_chn);
        return OT_ERR_AO_NOT_ENABLED;
    }

    if ((save_file_info->cfg != TD_TRUE) && (save_file_info->cfg != TD_FALSE)) {
        ao_err_trace("ao_chn(%d,%d) save file cfg(%d) error, it should be 0 or 1.\n",
            aio_dev, ao_chn, save_file_info->cfg);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if ((chn_ctx->save_file_info.cfg == TD_TRUE) && (save_file_info->cfg == TD_TRUE)) {
        ao_err_trace("ao_chn(%d,%d) save file has been configured.\n", aio_dev, ao_chn);
        return OT_ERR_AO_NOT_PERM;
    }

    if (save_file_info->file_path[0] == '\0') {
        ao_err_trace("ao_chn(%d,%d) save file path can't be empty.\n", aio_dev, ao_chn);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (osal_strnlen(save_file_info->file_path, OT_MAX_AUDIO_FILE_PATH_LEN) >= OT_MAX_AUDIO_FILE_PATH_LEN) {
        ao_err_trace("ao_chn(%d,%d) save file path strlen(%d) is not less than %d.\n",
            aio_dev, ao_chn, osal_strnlen(save_file_info->file_path, OT_MAX_AUDIO_FILE_PATH_LEN),
            OT_MAX_AUDIO_FILE_PATH_LEN);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (save_file_info->file_name[0] == '\0') {
        ao_err_trace("ao_chn(%d,%d) save file name can't be empty.\n", aio_dev, ao_chn);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (osal_strnlen(save_file_info->file_name, OT_MAX_AUDIO_FILE_PATH_LEN) >= OT_MAX_AUDIO_FILE_NAME_LEN) {
        ao_err_trace("ao_chn(%d,%d) save file name strlen(%d) is not less than %d.\n",
            aio_dev, ao_chn, osal_strnlen(save_file_info->file_name, OT_MAX_AUDIO_FILE_PATH_LEN),
            OT_MAX_AUDIO_FILE_NAME_LEN);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if ((save_file_info->file_size < AO_SAVE_FILE_MINSIZE) || (save_file_info->file_size > AO_SAVE_FILE_MAXSIZE)) {
        ao_err_trace("ao_chn(%d,%d) save file size(%d) error, should be in [%d, %d].\n",
            aio_dev, ao_chn, save_file_info->file_size, AO_SAVE_FILE_MINSIZE, AO_SAVE_FILE_MAXSIZE);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 ao_check_if_no_sys_bind(ot_audio_dev ao_dev, ot_ao_chn ao_chn)
{
    ot_mpp_chn src_chn = {0};
    ot_mpp_chn dest_chn = {0};
    td_s32 ret;

    /* ao_dump在系统绑定时不可用 */
    dest_chn.mod_id = OT_ID_AO;
    dest_chn.dev_id = ao_dev;
    dest_chn.chn_id = ao_chn;

    src_chn.mod_id = 0;
    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_get_bind_by_dest() == TD_FALSE)) {
        ao_err_trace("sys mod may not be loaded.\n");
        return OT_ERR_AO_NOT_READY;
    }

    ret = call_sys_get_bind_by_dest(&dest_chn, &src_chn);
    if ((ret == TD_SUCCESS) && (src_chn.mod_id == OT_ID_AI)) {
        ao_err_trace("cannot save ao file when sys bind!\n");
        return OT_ERR_AO_NOT_PERM;
    }

    return TD_SUCCESS;
}

static td_s32 ao_set_save_file(ot_audio_dev aio_dev, ot_ao_chn ao_chn, const ot_audio_save_file_info *save_file_info)
{
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx = TD_NULL;
    td_s32 ret;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);
    ao_check_null_ptr_return(save_file_info);

    chn_id = ao_get_chn_id(aio_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    ret = ao_set_save_file_check(chn_ctx, aio_dev, ao_chn, save_file_info);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&chn_ctx->sem);
        return ret;
    }

    /* ao_dump在系统绑定时不可用 */
    ret = ao_check_if_no_sys_bind(aio_dev, ao_chn);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&chn_ctx->sem);
        return ret;
    }

    ret = memcpy_s(&chn_ctx->save_file_info, sizeof(chn_ctx->save_file_info),
        save_file_info, sizeof(*save_file_info));
    if (ret != EOK) {
        osal_sem_up(&chn_ctx->sem);
        ao_err_trace("ao_chn(%d,%d) save_file_info memcpy_s failed with 0x%x.\n", aio_dev, ao_chn, ret);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    osal_sem_up(&chn_ctx->sem);

    return TD_SUCCESS;
}

static td_s32 ao_get_save_file(ot_audio_dev aio_dev, ot_ao_chn ao_chn, ot_audio_save_file_info *save_file_info)
{
    td_s32 chn_id;
    ao_chn_ctx *chn_ctx = TD_NULL;
    td_s32 ret;

    ao_check_dev_return(aio_dev);
    ao_check_chn_id_return(ao_chn);
    ao_check_null_ptr_return(save_file_info);

    chn_id = ao_get_chn_id(aio_dev, ao_chn);
    chn_ctx = ao_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    if ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) {
        osal_sem_up(&chn_ctx->sem);
        ao_err_trace("ao_chn(%d,%d) is disabled.\n", aio_dev, ao_chn);
        return OT_ERR_AO_NOT_ENABLED;
    }

    ret = memcpy_s(save_file_info, sizeof(*save_file_info),
        &chn_ctx->save_file_info, sizeof(chn_ctx->save_file_info));
    if (ret != EOK) {
        ao_err_trace("ao_chn(%d,%d) save_file_info memcpy_s failed with 0x%x.\n", aio_dev, ao_chn, ret);
        osal_sem_up(&chn_ctx->sem);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    osal_sem_up(&chn_ctx->sem);

    return TD_SUCCESS;
}

static td_s32 ao_get_mute(ot_audio_dev aio_dev, audio_mute *mute)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ao_check_func_entrance_return(OT_ID_AIO);
    ao_check_null_ptr_return(mute);
    ao_check_dev_return(aio_dev);

    dev_ctx = ao_get_dev_ctx(aio_dev);
    if (osal_sem_down(&dev_ctx->sem)) {
        return (-ERESTARTSYS);
    }

    /* 设备没有使用时，不能设置track mode */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ao_err_trace("ai_dev(%d) is disabled.\n", aio_dev);
        return OT_ERR_AO_NOT_ENABLED;
    }

    ret = ao_drv_get_mute(aio_dev, &mute->enable, &mute->fade);
    osal_sem_up(&dev_ctx->sem);
    return ret;
}

static int ao_ioctl_bind_channel_to_fd(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    umap_set_chn(private_data, *((td_u32 *)arg));
    osal_atomic_dec_return(&g_ao_user_ref);

    return TD_SUCCESS;
}

static int ao_ioctl_set_dev_attr(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_set_dev_attr(ao_dev, (ot_aio_attr *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_get_dev_attr(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_get_dev_attr(ao_dev, (ot_aio_attr *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_clr_dev_attr(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_clr_dev_attr(ao_dev);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_enable_dev(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_enable_dev(ao_dev);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_disable_dev(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_disable_dev(ao_dev);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_set_track_mode(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_set_track_mode(ao_dev, *(ot_audio_track_mode *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_get_track_mode(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_get_track_mode(ao_dev, (ot_audio_track_mode *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_set_clk_dir(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_set_clk_dir(ao_dev, *(audio_clkdir *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_get_clk_dir(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_get_clk_dir(ao_dev, (audio_clkdir *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_set_volume(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_set_volume(ao_dev, *(td_s32 *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_get_volume(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_get_volume(ao_dev, (td_s32 *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_set_mute(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_set_mute(ao_dev, (audio_mute *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_get_mute(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_get_mute(ao_dev, (audio_mute *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_put_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_put_frame(ao_dev, ao_chn, (aio_frame *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_enable_chn(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_enable_chn(ao_dev, ao_chn);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_disable_chn(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_disable_chn(ao_dev, ao_chn);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_pause_chn(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_pause_chn(ao_dev, ao_chn);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_resume_chn(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_resume_chn(ao_dev, ao_chn);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_clear_chn_buf(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_clear_chn_buf(ao_dev, ao_chn);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_query_chn_state(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_query_chn_state(ao_dev, ao_chn, (ot_ao_chn_state *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_get_chn_state(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_get_chn_state(ao_dev, ao_chn, (aio_chn_state *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_get_chn_delay(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_get_chn_delay(ao_dev, ao_chn, (td_u32 *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_set_chn_resample(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_set_chn_resmp_info(ao_dev, ao_chn, (aio_resmp_info *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_get_chn_resample(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_get_chn_resmp_info(ao_dev, ao_chn, (aio_resmp_info *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_set_chn_vqe(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_set_chn_vqe_info(ao_dev, ao_chn, (ao_vqe_info *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_set_save_file(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_set_save_file(ao_dev, ao_chn, (ot_audio_save_file_info *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static int ao_ioctl_get_save_file(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ao_dev = ao_get_dev_by_chn_id(chn_id);
    ot_ao_chn ao_chn = ao_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ao_check_null_ptr_return(arg);

    ao_check_ioctl_return();

    osal_atomic_inc_return(&g_ao_user_ref);
    ret = ao_get_save_file(ao_dev, ao_chn, (ot_audio_save_file_info *)arg);
    osal_atomic_dec_return(&g_ao_user_ref);

    return ret;
}

static osal_ioctl_cmd g_ao_ioctl_cmd_list[] = {
    { AO_BIND_CHANNEL2FD, ao_ioctl_bind_channel_to_fd },
    /* device */
    { SET_AO_ATTR, ao_ioctl_set_dev_attr },
    { GET_AO_ATTR, ao_ioctl_get_dev_attr },
    { AO_CLR_ATTR, ao_ioctl_clr_dev_attr },
    { ENABLE_AO_TRANS, ao_ioctl_enable_dev },
    { DISABLE_AO_TRANS, ao_ioctl_disable_dev },
    { AO_SET_TRACK_MODE, ao_ioctl_set_track_mode },
    { AO_GET_TRACK_MODE, ao_ioctl_get_track_mode },
    { AO_SET_CLKDIR, ao_ioctl_set_clk_dir },
    { AO_GET_CLKDIR, ao_ioctl_get_clk_dir },
    { AO_SET_VOLUME, ao_ioctl_set_volume },
    { AO_GET_VOLUME, ao_ioctl_get_volume },
    { AO_SET_MUTE, ao_ioctl_set_mute },
    { AO_GET_MUTE, ao_ioctl_get_mute },
    /* channel */
    { PUT_AO_FRAME, ao_ioctl_put_frame },
    { ENABLE_AO_CHN, ao_ioctl_enable_chn },
    { DISABLE_AO_CHN, ao_ioctl_disable_chn },
    { PAUSE_AO_CHN, ao_ioctl_pause_chn },
    { RESUME_AO_CHN, ao_ioctl_resume_chn },
    { AO_CLEAR_BUF_CTRL, ao_ioctl_clear_chn_buf },
    { AO_QUERY_CHN_STATE, ao_ioctl_query_chn_state },
    { AO_GET_CHN_STATE, ao_ioctl_get_chn_state },
    { AO_GET_CHN_DELAY, ao_ioctl_get_chn_delay },
    /* vqe */
    { SET_AO_CHN_RESMP, ao_ioctl_set_chn_resample },
    { GET_AO_CHN_RESMP, ao_ioctl_get_chn_resample },
    { SET_AO_CHN_VQE, ao_ioctl_set_chn_vqe },
    { SET_AO_SAVEFILE, ao_ioctl_set_save_file },
    { GET_AO_SAVEFILE, ao_ioctl_get_save_file },
};

static osal_fileops g_ao_fops = {
    .open       = ao_open,
    .release    = ao_close,
#ifdef TEST_AO_UNDER_RUN
    .write      = ao_write,
#endif
    .poll       = ao_poll,
    .cmd_list = g_ao_ioctl_cmd_list,
    .cmd_cnt = sizeof(g_ao_ioctl_cmd_list) / sizeof(g_ao_ioctl_cmd_list[0]),
};

static td_s32 ao_ctx_init(ot_audio_dev audio_dev_id)
{
    td_s32 i;
    ao_chn_ctx *chn_ctx = TD_NULL;
    td_s32 ret;

    ao_check_dev_return(audio_dev_id);

    /* init DMA trans */
    ret = ao_dev_init(audio_dev_id);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* register all g_ao_umapd */
    for (i = audio_dev_id * OT_AO_MAX_CHN_NUM; i < (audio_dev_id + 1) * OT_AO_MAX_CHN_NUM; i++) {
        chn_ctx = ao_get_chn_ctx(i);
        if (chn_ctx == TD_NULL) {
            ao_err_trace("ao_chn(%d,%d) ctx is null.\n", audio_dev_id, i - (audio_dev_id * OT_AO_MAX_CHN_NUM));
            return OT_ERR_AO_NOT_READY;
        }

        chn_ctx->dev_enable = TD_FALSE;
    }

    return TD_SUCCESS;
}

static td_void ao_ctx_exit(ot_audio_dev audio_dev_id)
{
    ao_dev_exit(audio_dev_id);
}

static td_s32 ao_init(void *p)
{
    td_s32 ret, i;
    bind_receiver_info receiver_info = {0};

    ot_unused(p);

    if (g_ao_state == AO_STATE_STARTED) {
        ao_info_trace("initialize again!\n");
        return TD_SUCCESS;
    }
    if (g_ao_state == AO_STATE_STOPING) {
        ao_err_trace("ao is busy now!\n");
        return OT_ERR_AO_BUSY;
    }

    ret = aio_spin_lock_init(&g_ao_buf_lock);
    if (ret != TD_SUCCESS) {
        ao_err_trace("ao_buf spin_lock init failed with 0x%x.\n", ret);
        return OT_ERR_AO_NOT_READY;
    }

    /* init dev context */
    for (i = OT_AO_DEV_MIN_NUM; i < OT_AO_DEV_MAX_NUM; i++) {
        ret = ao_ctx_init(i);
        if (ret != TD_SUCCESS) {
            return ret;
        }
    }

    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_register_receiver() == TD_FALSE)) {
        ao_err_trace("sys mod may not be loaded.\n");
        return OT_ERR_AO_NOT_READY;
    }

    /* 向SYS模块注册发送端口，发送数据给AENC和AO */
    receiver_info.mod_id = OT_ID_AO;
    receiver_info.max_dev_cnt = OT_AO_DEV_MAX_NUM;
    receiver_info.max_chn_cnt = OT_AO_MAX_CHN_NUM;
    receiver_info.support_delay_data = TD_FALSE;
    receiver_info.call_back = ao_receive_frm;
    ret = call_sys_register_receiver(&receiver_info);
    if (ret != TD_SUCCESS) {
        ao_err_trace("register receiver failed with 0x%x!\n", ret);
        return OT_ERR_AO_NOT_READY;
    }

    g_ao_state = AO_STATE_STARTED;

    return TD_SUCCESS;
}

static td_void ao_exit(void)
{
    td_s32 ret, i;

    if (g_ao_state == AO_STATE_STOPED) {
        return;
    }

    if ((ckfn_sys_entry() == TD_TRUE) && (ckfn_sys_unregister_receiver() == TD_TRUE)) {
        ret = call_sys_unregister_receiver(OT_ID_AO);
        if (ret != TD_SUCCESS) {
            ao_warn_trace("unregister receiver failed with 0x%x.\n", ret);
        }
    }

    /* exit dev context */
    for (i = OT_AO_DEV_MIN_NUM; i < OT_AO_DEV_MAX_NUM; i++) {
        ao_ctx_exit(i);
    }

    aio_spin_lock_destroy(&g_ao_buf_lock);

    g_ao_state = AO_STATE_STOPED;
}

static td_void ao_notify(mod_notice_id notice)
{
    td_s32 i;
    aio_dev_ctx *aio_dev = TD_NULL;

    ot_unused(notice);

    g_ao_state = AO_STATE_STOPING;

    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        aio_dev = ao_get_dev_ctx(i);
        if (osal_sem_down(&aio_dev->sem) == TD_SUCCESS) {
            if (ao_get_dev_ctx(i)->inited == TD_TRUE) {
                osal_wait_wakeup(&aio_dev->wait);
            }
            osal_sem_up(&aio_dev->sem);
        }
    }

    return;
}

static td_void ao_query_state(mod_state *state)
{
    if (osal_atomic_read(&g_ao_user_ref) == 0) {
        *state = MOD_STATE_FREE;
    } else {
        *state = MOD_STATE_BUSY;
    }
    return;
}

static td_u32 ao_get_ver_magic(td_void)
{
    return VERSION_MAGIC;
}

static ao_export_func g_export_funcs = {
    .pfn_trans_init       = ao_dev_init,
    .pfn_trans_begin      = ao_enable_dev,
    .pfn_trans_stop       = ao_disable_dev,
    .pfn_trans_release    = ao_dev_exit,
    .pfn_get_dma_inf       = ao_get_dev_ctx,
    .pfn_get_data         = ao_get_data,
    .pfn_save_ao_rdptr     = ao_save_dma_rd_ptr,
    .pfn_set_ao_rd_offset_flag = ao_set_dma_rd_offset_init_flag,

#ifdef CONFIG_OT_AUDIO_ALSA_SUPPORT
    /* alsa */
    .pfn_ao_set_alsa_dma_attr = ao_set_alsa_dma_attr,
    .pfn_ao_set_dev_attr = ao_set_dev_attr,
    .pfn_ao_set_dma_ext_isr = ao_drv_set_dma_ext_isr,
    .pfn_ao_reset_dma_ext_isr = ao_drv_reset_dma_ext_isr,
#else
    .pfn_ao_set_alsa_dma_attr = TD_NULL,
    .pfn_ao_set_dev_attr = TD_NULL,
    .pfn_ao_set_dma_ext_isr = TD_NULL,
    .pfn_ao_reset_dma_ext_isr = TD_NULL,
#endif
};

#ifdef CONFIG_OT_AUDIO_ONLY_DRIVER_SUPPORT
/* 只支持驱动的情况下无须受base模块控制init和exit，直接返回 */
static td_s32 ao_init_empty(void *p)
{
    return TD_SUCCESS;
}

static td_void ao_exit_empty(void)
{
    return;
}

static umap_module g_ao_module = {
    .mod_id = OT_ID_AO,
    .mod_name = "ao",

    .pfn_init = ao_init_empty,
    .pfn_exit = ao_exit_empty,
    .pfn_query_state = ao_query_state,
    .pfn_notify = ao_notify,
    .pfn_ver_checker  = ao_get_ver_magic,

    .export_funcs = &g_export_funcs,
    .data = TD_NULL,
};
#else
/* 正常情况 */
static umap_module g_ao_module = {
    .mod_id = OT_ID_AO,
    .mod_name = "ao",

    .pfn_init = ao_init,
    .pfn_exit = ao_exit,
    .pfn_query_state = ao_query_state,
    .pfn_notify = ao_notify,
    .pfn_ver_checker  = ao_get_ver_magic,

    .export_funcs = &g_export_funcs,
    .data = TD_NULL,
};
#endif

static td_s32 ao_init_umap_dev(td_void)
{
    g_ao_umapd = osal_dev_create(UMAP_DEVNAME_AO_BASE);
    if (g_ao_umapd == TD_NULL) {
        ao_err_trace("failed to create ao dev.\n");
        return TD_FAILURE;
    }
    g_ao_umapd->fops  = &g_ao_fops;
    g_ao_umapd->minor = UMAP_AO_MINOR_BASE;

    if (osal_dev_register(g_ao_umapd) != TD_SUCCESS) {
        ao_err_trace("failed to register ao dev.\n");
        osal_dev_destroy(g_ao_umapd);
        g_ao_umapd = TD_NULL;
        return TD_FAILURE;
    }

    if (cmpi_register_module(&g_ao_module)) {
        ao_err_trace("failed to register ao mod.\n");
        osal_dev_unregister(g_ao_umapd);
        osal_dev_destroy(g_ao_umapd);
        g_ao_umapd = TD_NULL;
        return TD_FAILURE;
    }

#ifdef CONFIG_OT_AUDIO_ONLY_DRIVER_SUPPORT
    /* 只支持驱动的情况下需要模块自己调用init，之前是在注册模块时base调用的 */
    if (ao_init(TD_NULL) != TD_SUCCESS) {
        cmpi_unregister_module(OT_ID_AO);
        osal_dev_unregister(g_ao_umapd);
        osal_dev_destroy(g_ao_umapd);
        g_ao_umapd = TD_NULL;
        return TD_FAILURE;
    }
#endif

    return TD_SUCCESS;
}

int ao_module_init(void)
{
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_proc_entry *sub_proc = TD_NULL;
#endif
    td_s32 ret;

    ret = ao_drv_check_aio_export_func();
    if (ret != TD_SUCCESS) {
        return ret;
    }

    ao_drv_open_clock();

    /* create proc interface */
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    sub_proc = osal_create_proc_entry(PROC_ENTRY_AO, TD_NULL);
    if (sub_proc == TD_NULL) {
        ao_info_trace("failed to create ao proc.\n");
        return TD_FAILURE;
    }
    sub_proc->read = ao_proc_show;
#endif

    /* init g_ao_umapd */
    ret = ao_init_umap_dev();
    if (ret != TD_SUCCESS) {
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_AO, TD_NULL);
#endif
        return TD_FAILURE;
    }

    ao_drv_close_clock();

    osal_atomic_set(&g_ao_user_ref, 0);

    (td_void)memset_s(&g_ao_export_symbol, sizeof(ot_ao_export_symbol), 0, sizeof(ot_ao_export_symbol));
    (td_void)memset_s(ao_drv_get_export_callback(), sizeof(ot_ao_export_callback), 0, sizeof(ot_ao_export_callback));
    g_ao_export_symbol.register_export_callback = ao_register_extern_call_back;

    osal_printk("load ao.ko ....OK!\n");
    return TD_SUCCESS;
}

void ao_module_exit(void)
{
    cmpi_unregister_module(OT_ID_AO);

    if (g_ao_umapd != TD_NULL) {
        osal_dev_unregister(g_ao_umapd);
        osal_dev_destroy(g_ao_umapd);
        g_ao_umapd = TD_NULL;
    }

    (td_void)memset_s(&g_ao_export_symbol, sizeof(ot_ao_export_symbol), 0, sizeof(ot_ao_export_symbol));
    (td_void)memset_s(ao_drv_get_export_callback(), sizeof(ot_ao_export_callback), 0, sizeof(ot_ao_export_callback));

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(PROC_ENTRY_AO, TD_NULL);
#endif
    osal_printk("unload ao.ko ....OK!\n");
    return;
}
