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

#include "ai.h"

#include "ot_osal.h"
#include "securec.h"

#include "ot_common.h"
#include "ot_debug.h"
#include "dev_ext.h"
#include "ai_trans.h"
#include "ai_drv.h"
#include "mod_ext.h"
#include "ai_ext.h"
#include "ao_ext.h"
#include "proc_ext.h"
#include "mkp_aio.h"
#include "ab_ext.h"
#include "audio_fb.h"
#include "sys_ext.h"
#include "proc_ext.h"
#include "mm_ext.h"
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
#include "ai_proc.h"
#endif

#define AI_STATE_STARTED 0
#define AI_STATE_STOPING 1
#define AI_STATE_STOPED  2

#define AI_STEREO_CHN_NUM 2

#define ai_check_mod_start_return() \
    do { \
        if (g_ai_state != AI_STATE_STARTED) { \
            /* 双核时 从ARM在初始化时调用ai的接口 但此时系统可能并未初始化 调试级别降低 */ \
            return OT_ERR_AI_NOT_READY; \
        } \
    } while (0)

#ifdef CONFIG_OT_AUDIO_ONLY_DRIVER_SUPPORT
/* 只支持驱动的情况下无须开放ioctl，直接返回 */
#define ai_check_ioctl_return() \
    do { \
        return OT_ERR_AI_NOT_PERM; \
    } while (0)
#else
#define ai_check_ioctl_return() \
    do { \
        ai_check_mod_start_return(); \
    } while (0)
#endif

typedef enum {
    AI_FRAME_TYPE_USER,
    AI_FRAME_TYPE_AIE,
    AI_FRAME_TYPE_RAW,
} ai_frame_type;

typedef td_s32 (*fn_wait_call_bak)(const td_void *param);

static osal_atomic g_user_ref = { 0 };
static osal_dev *g_ai_umapd = TD_NULL;

static td_u32 g_ai_state = AI_STATE_STOPED;

static int ai_open(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static int ai_close(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static td_s32 ai_enable_chn(ot_audio_dev aio_dev, ot_ai_chn ai_chn)
{
    aio_dev_ctx *dev_ctx = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 chn_id, i, chn_per_frm;
    ot_ai_chn ai_chn_num = ai_chn;
    unsigned long lock_flag;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    dev_ctx = ai_get_dev_ctx(aio_dev);
    if (osal_sem_down(&dev_ctx->sem)) {
        return (-ERESTARTSYS);
    }

    /* check device is enable */
    if (dev_ctx->enable != TD_TRUE) {
        ai_err_trace("ai_dev(%d) is not enabled.\n", aio_dev);
        osal_sem_up(&dev_ctx->sem);
        return OT_ERR_AI_NOT_ENABLED;
    }

    chn_per_frm = aio_chn_num_per_frm(dev_ctx->aio_attr.snd_mode);
    if (ai_chn_num >= (ot_ai_chn)(dev_ctx->aio_attr.chn_cnt / chn_per_frm)) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("no ai_chn(%d,%d), or can't handle right channels for stereo mode.\n", aio_dev, ai_chn_num);
        return OT_ERR_AI_INVALID_CHN_ID;
    }

    for (i = 0; i < chn_per_frm; i++) {
        ai_chn_num += (dev_ctx->aio_attr.chn_cnt / AI_STEREO_CHN_NUM) * i;
        chn_id = ai_get_chn_id(aio_dev, ai_chn_num);
        chn_ctx = ai_get_chn_ctx(chn_id);
        if (osal_sem_down(&chn_ctx->sem)) {
            osal_sem_up(&dev_ctx->sem);
            return -ERESTARTSYS;
        }

        chn_ctx->user_dbg.user_get_cnt = 0;
        chn_ctx->user_dbg.user_release_cnt = 0;
        chn_ctx->user_dbg.aie_get_cnt = 0;
        chn_ctx->user_dbg.aie_release_cnt = 0;

        chn_ctx->chn_param.usr_frame_depth = (dev_ctx->aio_attr.frame_num > OT_MAX_AI_USER_FRAME_DEPTH) ?
            OT_MAX_AI_USER_FRAME_DEPTH : dev_ctx->aio_attr.frame_num;

        aio_spin_lock_irqsave(&(ai_get_dev_ctx(aio_dev)->spinlock), lock_flag);
        chn_ctx->chn_state = AIO_CHN_ENABLE;
        aio_spin_unlock_irqrestore(&(ai_get_dev_ctx(aio_dev)->spinlock), lock_flag);

        osal_sem_up(&chn_ctx->sem);

        ai_info_trace("enable ai_chn(%d,%d) ok.\n", aio_dev, ai_chn_num);
    }

    osal_sem_up(&dev_ctx->sem);
    return TD_SUCCESS;
}

static td_void ai_release_chn_fb(ot_audio_dev aio_dev, ot_ai_chn ai_chn, ai_chn_ctx *chn_ctx)
{
    td_s32 ret;
    td_u32 busy_num;
    audio_frame_buf *buf = TD_NULL;

    /* 释放USER FB */
    buf = &chn_ctx->user_frm_buf;
    busy_num = audio_fb_query_busy_num(buf);
    ret = ai_free_busy_frm(buf, busy_num);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_chn(%d,%d) user buf free all busy frame node fail with ret = 0x%x.\n", aio_dev, ai_chn, ret);
    }

    /* 释放AIE FB */
    buf = &chn_ctx->aie_frm_buf;
    busy_num = audio_fb_query_busy_num(buf);
    ret = ai_free_busy_frm(buf, busy_num);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_chn(%d,%d) aie buf free all busy frame node fail with ret = 0x%x.\n", aio_dev, ai_chn, ret);
    }

    /* 释放RAW FB */
    buf = &chn_ctx->raw_frm_buf;
    busy_num = audio_fb_query_busy_num(buf);
    ret = ai_free_busy_frm(buf, busy_num);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_chn(%d,%d) raw buf free all busy frame node fail with ret = 0x%x.\n", aio_dev, ai_chn, ret);
    }
}

static td_s32 ai_disable_chn(ot_audio_dev aio_dev, ot_ai_chn ai_chn)
{
    aio_dev_ctx *dev_ctx = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 chn_id, i, chn_per_frm;
    ot_ai_chn ai_chn_num = ai_chn;
    unsigned long lock_flag;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    dev_ctx = ai_get_dev_ctx(aio_dev);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 如果设备当前没有使能则返回成功 */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        return TD_SUCCESS;
    }

    chn_per_frm = aio_chn_num_per_frm(dev_ctx->aio_attr.snd_mode);
    /* 如果设备当前不存在此通道则返回成功 */
    if (ai_chn_num >= ((td_s32)dev_ctx->aio_attr.chn_cnt / chn_per_frm)) {
        osal_sem_up(&dev_ctx->sem);
        return TD_SUCCESS;
    }

    for (i = 0; i < chn_per_frm; i++) {
        ai_chn_num += (dev_ctx->aio_attr.chn_cnt / AI_STEREO_CHN_NUM) * i;
        chn_id = ai_get_chn_id(aio_dev, ai_chn_num);
        chn_ctx = ai_get_chn_ctx(chn_id);
        if (osal_sem_down(&chn_ctx->sem)) {
            osal_sem_up(&dev_ctx->sem);
            return -ERESTARTSYS;
        }

        if ((chn_ctx->chn_state == AIO_CHN_DISABLE) || (chn_ctx->chn_state == AIO_CHN_ORIGINAL)) {
            chn_ctx->chn_state = AIO_CHN_DISABLE;
            osal_sem_up(&chn_ctx->sem);
            osal_sem_up(&dev_ctx->sem);
            return TD_SUCCESS;
        }

        aio_spin_lock_irqsave(&dev_ctx->spinlock, lock_flag);

        ai_release_chn_fb(aio_dev, ai_chn, chn_ctx);

        chn_ctx->chn_state = AIO_CHN_DISABLE;
        aio_spin_unlock_irqrestore(&dev_ctx->spinlock, lock_flag);

        chn_ctx->save_file_info.cfg = TD_FALSE;

        osal_wait_wakeup(&chn_ctx->user_wait);
        osal_wait_wakeup(&chn_ctx->aie_wait);
        osal_wait_wakeup(&chn_ctx->raw_wait);
        osal_sem_up(&chn_ctx->sem);
    }

    osal_sem_up(&dev_ctx->sem);
    return TD_SUCCESS;
}

static td_void ai_set_vqe_aec_ref(ot_audio_dev ai_dev, ot_ai_chn ai_chn, ot_audio_dev ao_dev, ot_ao_chn ao_chn)
{
    td_s32 chn_id = ai_get_chn_id(ai_dev, ai_chn);
    ai_chn_ctx *chn_ctx = ai_get_chn_ctx(chn_id);

    chn_ctx->aec_ao_dev = ao_dev;
    chn_ctx->aec_ao_chn = ao_chn;
    chn_ctx->vqe_enable = TD_TRUE;

    if (chn_ctx->aec_ao_dev != -1) {
        ao_export_func *pfn_ao_export_func = (ao_export_func *)cmpi_get_module_func_by_id(OT_ID_AO);
        if ((pfn_ao_export_func == TD_NULL) || (pfn_ao_export_func->pfn_set_ao_rd_offset_flag == TD_NULL)) {
            ai_err_trace("ao has no export functions!\n");
        } else {
            pfn_ao_export_func->pfn_set_ao_rd_offset_flag(chn_ctx->aec_ao_dev, chn_ctx->aec_ao_chn);
        }
    }
}

static td_s32 ai_enable_vqe(ot_audio_dev ai_dev, ot_ai_chn ai_chn, const ai_enable_aec *frame_combine)
{
    td_s32 chn_id = ai_get_chn_id(ai_dev, ai_chn);
    ai_chn_ctx *chn_ctx = TD_NULL;
    aio_dev_ctx *dev_ctx = TD_NULL;
    unsigned long lock_flag;

    ai_check_dev_return(ai_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(frame_combine);

    ao_check_dev_return(frame_combine->ao_dev);
    ao_check_chn_id_return(frame_combine->ao_chn);

    dev_ctx = ai_get_dev_ctx(ai_dev);
    chn_ctx = ai_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* AI不使能时要返回错误，不允许用户这样操作 */
    if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
        osal_sem_up(&chn_ctx->sem);
        ai_err_trace("ai_chn(%d,%d) is not enabled.\n", ai_dev, ai_chn);
        return OT_ERR_AI_NOT_ENABLED;
    }

    /* 确认是否已指定AO */
    if (chn_ctx->aec_ao_dev != -1) {
        /* 多次启用，属性相同视为成功 */
        if ((chn_ctx->aec_ao_dev == frame_combine->ao_dev) && (chn_ctx->aec_ao_chn == frame_combine->ao_chn)) {
            osal_sem_up(&chn_ctx->sem);
            return TD_SUCCESS;
        } else {
            osal_sem_up(&chn_ctx->sem);
            ai_err_trace("aec has been enabled for ai_chn(%d,%d), but the attr is not the same as before.\n",
                         ai_dev, ai_chn);
            return OT_ERR_AI_NOT_PERM;
        }
    }

    /* 将回声抵消参考的ao_dev ao_chn记录在通道上下文 */
    aio_spin_lock_irqsave(&(dev_ctx->spinlock), lock_flag);
    ai_set_vqe_aec_ref(ai_dev, ai_chn, frame_combine->ao_dev, frame_combine->ao_chn);
    if (dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        td_u32 chn_offset = dev_ctx->aio_attr.chn_cnt / 2; /* 2: stereo */
        ai_set_vqe_aec_ref(ai_dev, ai_chn + chn_offset, frame_combine->ao_dev, frame_combine->ao_chn + chn_offset);
    }
    aio_spin_unlock_irqrestore(&(dev_ctx->spinlock), lock_flag);

    osal_sem_up(&chn_ctx->sem);
    return TD_SUCCESS;
}

static td_s32 ai_disable_vqe(ot_audio_dev ai_dev, ot_ai_chn ai_chn)
{
    td_s32 chn_id;
    aio_dev_ctx *dev_ctx = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;
    unsigned long lock_flag;

    ai_check_dev_return(ai_dev);
    ai_check_chn_id_return(ai_chn);

    dev_ctx = ai_get_dev_ctx(ai_dev);
    chn_id = ai_get_chn_id(ai_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);

    aio_spin_lock_irqsave(&(dev_ctx->spinlock), lock_flag);
    chn_ctx->aec_ao_dev = -1;
    chn_ctx->aec_ao_chn = -1;
    chn_ctx->vqe_enable = TD_FALSE;
    if (dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        td_u32 chn_offset = dev_ctx->aio_attr.chn_cnt / 2; /* 2: stereo */
        ai_chn_ctx *stereo_chn_ctx = ai_get_chn_ctx(chn_id + chn_offset);
        stereo_chn_ctx->aec_ao_dev = -1;
        stereo_chn_ctx->aec_ao_chn = -1;
        stereo_chn_ctx->vqe_enable = TD_FALSE;
    }
    aio_spin_unlock_irqrestore(&(dev_ctx->spinlock), lock_flag);

    return TD_SUCCESS;
}

static td_s32 ai_get_pool_id(ot_audio_dev aio_dev_id, td_u32 *pool_id)
{
    aio_dev_ctx *dev_ctx = TD_NULL;

    ai_check_dev_return(aio_dev_id);
    ai_check_null_ptr_return(pool_id);

    dev_ctx = ai_get_dev_ctx(aio_dev_id);

    *pool_id = dev_ctx->pool_id;

    return TD_SUCCESS;
}

static td_s32 ai_get_chn_param(ot_audio_dev aio_dev, ot_ai_chn ai_chn, ot_ai_chn_param *chn_param)
{
    aio_dev_ctx *dev_ctx = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 chn_id;

    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(chn_param);

    dev_ctx = ai_get_dev_ctx(aio_dev);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("ai_dev(%d) is not enabled!\n", aio_dev);
        return OT_ERR_AI_NOT_ENABLED;
    }

    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx->sem)) {
        osal_sem_up(&dev_ctx->sem);
        return -ERESTARTSYS;
    }
    if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
        osal_sem_up(&chn_ctx->sem);
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("ai_chn(%d,%d) is not enabled.\n", aio_dev, ai_chn);
        return OT_ERR_AI_NOT_ENABLED;
    }

    /* 立体声的用户音频帧buf的深度，分别记在左右声道的通道上下文中 */
    if (ai_chn >= (ot_ai_chn)(dev_ctx->aio_attr.chn_cnt / aio_chn_num_per_frm(dev_ctx->aio_attr.snd_mode))) {
        osal_sem_up(&chn_ctx->sem);
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("no ai_chn(%d,%d), or can't handle right channels for stereo mode!\n", aio_dev, ai_chn);
        return OT_ERR_AI_INVALID_CHN_ID;
    }

    chn_param->usr_frame_depth = chn_ctx->chn_param.usr_frame_depth;

    osal_sem_up(&chn_ctx->sem);
    osal_sem_up(&dev_ctx->sem);

    return TD_SUCCESS;
}

static td_s32 ai_set_single_chn_param(ot_audio_dev aio_dev, ot_ai_chn ai_chn, const ot_ai_chn_param *chn_param)
{
    td_s32 chn_id;
    ai_chn_ctx *chn_ctx = TD_NULL;

    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
        /* 通道参数须在使能通道后设置 */
        osal_sem_up(&chn_ctx->sem);
        ai_err_trace("ai_chn(%d,%d) is not enabled.\n", aio_dev, ai_chn);
        return OT_ERR_AI_NOT_ENABLED;
    }

    chn_ctx->chn_param.usr_frame_depth = chn_param->usr_frame_depth;
    osal_sem_up(&chn_ctx->sem);

    return TD_SUCCESS;
}

static td_s32 ai_set_chn_param(ot_audio_dev aio_dev, ot_ai_chn ai_chn, const ot_ai_chn_param *chn_param)
{
    td_s32 i;
    td_s32 ret;
    td_s32 chn_per_frm;
    ot_ai_chn ai_chn_num = ai_chn;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(chn_param);

    dev_ctx = ai_get_dev_ctx(aio_dev);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("ai_dev(%d) is not enabled.\n", aio_dev);
        return OT_ERR_AI_NOT_ENABLED;
    }

    /* 立体声的用户音频帧buf的深度，分别记在左右声道的通道上下文中 */
    chn_per_frm = aio_chn_num_per_frm(dev_ctx->aio_attr.snd_mode);
    if (ai_chn_num >= (ot_ai_chn)(dev_ctx->aio_attr.chn_cnt / chn_per_frm)) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("no ai_chn(%d,%d) or can't handle right channels for stereo mode.\n",
                     aio_dev, ai_chn_num);
        return OT_ERR_AI_INVALID_CHN_ID;
    }

    if ((chn_param->usr_frame_depth > OT_MAX_AI_USER_FRAME_DEPTH) ||
        (dev_ctx->aio_attr.frame_num < chn_param->usr_frame_depth) ||
        (chn_param->usr_frame_depth < OT_MIN_AI_USER_FRAME_DEPTH)) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("the depth(%d) of user frame buf should be in [%d, min(%d, %d(frame_num))]!\n",
            chn_param->usr_frame_depth, OT_MIN_AI_USER_FRAME_DEPTH, OT_MAX_AI_USER_FRAME_DEPTH,
            dev_ctx->aio_attr.frame_num);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    for (i = 0; i < chn_per_frm; i++) {
        ai_chn_num += (dev_ctx->aio_attr.chn_cnt / AI_STEREO_CHN_NUM) * i;
        ret = ai_set_single_chn_param(aio_dev, ai_chn_num, chn_param);
        if (ret != TD_SUCCESS) {
            osal_sem_up(&dev_ctx->sem);
            return ret;
        }
    }

    osal_sem_up(&dev_ctx->sem);
    return TD_SUCCESS;
}

td_s32 ai_get_frame_user_wait_condition_call_back(const td_void *param)
{
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 condition;

    if (param == TD_NULL) {
        return TD_FALSE;
    }

    chn_ctx = (ai_chn_ctx *)param;
    condition = (td_s32)((g_ai_state != AI_STATE_STARTED) ||
        ((audio_fb_query_busy_num(&chn_ctx->user_frm_buf) != 0) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) ||
        ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)));

    return condition;
}

td_s32 ai_get_frame_aie_wait_condition_call_back(const td_void *param)
{
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 condition;

    if (param == TD_NULL) {
        return TD_FALSE;
    }

    chn_ctx = (ai_chn_ctx *)param;
    condition = (td_s32)((g_ai_state != AI_STATE_STARTED) ||
        ((audio_fb_query_busy_num(&chn_ctx->aie_frm_buf) != 0) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) ||
        ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)));

    return condition;
}

td_s32 ai_get_frame_raw_wait_condition_call_back(const td_void *param)
{
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 condition;

    if (param == TD_NULL) {
        return TD_FALSE;
    }

    chn_ctx = (ai_chn_ctx *)param;
    condition = (td_s32)((g_ai_state != AI_STATE_STARTED) ||
        ((audio_fb_query_busy_num(&chn_ctx->raw_frm_buf) != 0) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) ||
        ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)));

    return condition;
}

static td_s32 check_mmz_phy_addr(td_u64 phys_addr, td_ulong addr_len)
{
    /* ot_mmz_check_phys_addr接口内部自带pid校验 */
    if (ot_mmz_check_phys_addr(phys_addr, addr_len)) {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_void *ai_ab_phy2_vir(td_u64 phys_addr)
{
    return (td_void *)(td_uintptr_t)call_ab_handle_to_kern((call_ab_phy_to_handle((td_phys_addr_t)phys_addr)));
}

static td_s32 check_frame_addr_valid(const aio_dev_ctx *dev_ctx, const ot_audio_frame *frame)
{
    if (frame->len > (OT_MAX_AUDIO_POINT_BYTES * OT_MAX_AUDIO_POINT_NUM)) {
        ai_err_trace("frame len(%d) is too long, it should be no more than %d.\n", frame->len,
                     OT_MAX_AUDIO_POINT_BYTES * OT_MAX_AUDIO_POINT_NUM);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (check_mmz_phy_addr(frame->phys_addr[0], (td_ulong)frame->len) != TD_SUCCESS) {
        ai_err_trace("invalid frame virt_addr[0](0x%llx).\n", (td_u64)frame->phys_addr[0]);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (frame->pool_id[0] != dev_ctx->pool_id) {
        ai_err_trace("pool_id[0](%d) of frame is not equal to %d.\n",
                     frame->pool_id[0], dev_ctx->pool_id);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (call_ab_is_blk_valid(frame->pool_id[0], frame->phys_addr[0]) != TD_TRUE) {
        ai_err_trace("frame error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                     frame->pool_id[0], (td_u64)frame->phys_addr[0]);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (call_ab_is_pid_valid(frame->pool_id[0], frame->phys_addr[0]) != TD_TRUE) {
        ai_err_trace("frame error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                     frame->pool_id[0], (td_u64)frame->phys_addr[0]);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (frame->snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        if (check_mmz_phy_addr(frame->phys_addr[1], (td_ulong)frame->len) != TD_SUCCESS) {
            ai_err_trace("invalid frame virt_addr[1](0x%llx).\n", (td_u64)frame->phys_addr[1]);
            return OT_ERR_AI_ILLEGAL_PARAM;
        }

        if (frame->pool_id[1] != dev_ctx->pool_id) {
            ai_err_trace("pool_id[1](%d) of frame is not equal to %d.\n",
                         frame->pool_id[1], dev_ctx->pool_id);
            return OT_ERR_AI_ILLEGAL_PARAM;
        }

        if (call_ab_is_blk_valid(frame->pool_id[1], frame->phys_addr[1]) != TD_TRUE) {
            ai_err_trace("frame error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                         frame->pool_id[1], (td_u64)frame->phys_addr[1]);
            return OT_ERR_AI_ILLEGAL_PARAM;
        }

        if (call_ab_is_pid_valid(frame->pool_id[1], frame->phys_addr[1]) != TD_TRUE) {
            ai_err_trace("frame error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                         frame->pool_id[1], (td_u64)frame->phys_addr[1]);
            return OT_ERR_AI_ILLEGAL_PARAM;
        }
    }

    return TD_SUCCESS;
}

static td_s32 check_aie_frame(ot_audio_dev aio_dev, ot_ai_chn ai_chn, const audio_frame_combine *audio_frm)
{
    td_s32 ret, chn_id;
    aio_dev_ctx *dev_ctx = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    ai_check_null_ptr_return(audio_frm);

    dev_ctx = ai_get_dev_ctx(aio_dev);

    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);
    if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
        return OT_ERR_AI_INVALID_CHN_ID;
    }

    ret = check_frame_addr_valid(dev_ctx, &(audio_frm->frm));
    if (ret != TD_SUCCESS) {
        return ret;
    }

    if (audio_frm->ref_frm.valid == TD_TRUE) {
        ret = check_frame_addr_valid(dev_ctx, &(audio_frm->ref_frm.ref_frame));
        if (ret != TD_SUCCESS) {
            return ret;
        }
    }

    return TD_SUCCESS;
}

static audio_buf_blk *get_aie_node(audio_frame_buf *buf, ot_audio_dev ai_dev, ot_ai_chn ai_chn, td_u32 depth)
{
    td_s32 ret;
    td_u32 exceed_num;
    td_u32 busy_num;
    audio_buf_blk *node = TD_NULL;

    /* 出现卡顿时，可能存在多帧的情况，需要丢弃多余帧 */
    busy_num = audio_fb_query_busy_num(buf);
    if (busy_num >= depth) {
        exceed_num = busy_num - depth + 2; /* 2: extra frame */
        ret = ai_free_busy_frm(buf, exceed_num);
        if (ret != TD_SUCCESS) {
            ai_err_trace("ai_chn(%d,%d) aie buf free exceed busy frame node fail with ret = 0x%x.\n",
                ai_dev, ai_chn, ret);
            return TD_NULL;
        }
    }

    node = audio_fb_get_free(buf);

    return node;
}

static td_void update_aie_frame_virt_addr(audio_frame_combine *audio_frm)
{
    audio_frm->frm.virt_addr[0] = ai_ab_phy2_vir(audio_frm->frm.phys_addr[0]);

    if (audio_frm->frm.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        audio_frm->frm.virt_addr[1] = ai_ab_phy2_vir(audio_frm->frm.phys_addr[1]);
    }

    if (audio_frm->ref_frm.valid == TD_TRUE) {
        audio_frm->ref_frm.ref_frame.virt_addr[0] = ai_ab_phy2_vir(audio_frm->ref_frm.ref_frame.phys_addr[0]);

        if (audio_frm->frm.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
            audio_frm->ref_frm.ref_frame.virt_addr[1] = ai_ab_phy2_vir(
                audio_frm->ref_frm.ref_frame.phys_addr[1]);
        }
    }
}

static td_void ai_call_sys_send(ot_audio_dev aio_dev, ot_ai_chn ai_chn, audio_frame_combine *audio_frm)
{
    ot_mpp_chn mpp_chn;
    call_sys_set_mpp_chn(&mpp_chn, OT_ID_AI, aio_dev, ai_chn);
    call_sys_send_data(&mpp_chn, TD_FALSE, MPP_DATA_AUDIO_FRAME, audio_frm);
}

static td_s32 ai_put_aie_frame(ot_audio_dev aio_dev, ot_ai_chn ai_chn, audio_frame_combine *audio_frm)
{
    td_s32 ret;
    unsigned long lock_flag;
    audio_frame_buf *buf = TD_NULL;
    audio_buf_blk *node = TD_NULL;
    aio_dev_ctx *dev_ctx = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(audio_frm);

    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_send_data() == TD_FALSE)) {
        ai_err_trace("sys mod may not be loaded.\n");
        return OT_ERR_AI_NOT_READY;
    }

    ret = check_aie_frame(aio_dev, ai_chn, audio_frm);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    dev_ctx = ai_get_dev_ctx(aio_dev);
    chn_ctx = ai_get_chn_ctx(ai_get_chn_id(aio_dev, ai_chn));
    buf = &(chn_ctx->aie_frm_buf);

    aio_spin_lock_irqsave(&dev_ctx->spinlock, lock_flag);
    node = get_aie_node(buf, aio_dev, ai_chn, chn_ctx->chn_param.usr_frame_depth);
    if (node == TD_NULL) {
        ai_err_trace("aie node of ai_chn(%d,%d) is null.\n", aio_dev, ai_chn);
        aio_spin_unlock_irqrestore(&dev_ctx->spinlock, lock_flag);
        return OT_ERR_AI_NULL_PTR;
    }

    update_aie_frame_virt_addr(audio_frm);

    ret = memcpy_s(&node->audio_frm, sizeof(node->audio_frm), audio_frm, sizeof(*audio_frm));
    if (ret != EOK) {
        ai_err_trace("ai_chn(%d,%d) audio_frm memcpy_s failed with 0x%x.\n", aio_dev, ai_chn, ret);
        aio_spin_unlock_irqrestore(&dev_ctx->spinlock, lock_flag);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    audio_fb_put_busy(buf, node);

    ret = ai_add_ab(audio_frm, OT_AB_UID_AI);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_chn(%d,%d) add ab failed with 0x%x.\n", aio_dev, ai_chn, ret);
    }
    ret = ai_sub_ab(audio_frm, OT_AB_UID_USER);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_chn(%d,%d) sub ab failed with 0x%x.\n", aio_dev, ai_chn, ret);
    }

    chn_ctx->user_dbg.user_release_cnt++;

    ai_call_sys_send(aio_dev, ai_chn, audio_frm);
    aio_spin_unlock_irqrestore(&dev_ctx->spinlock, lock_flag);

    /* 成功获取音频帧后唤醒等待队列 */
    osal_wait_wakeup(&(chn_ctx->aie_wait));

    return TD_SUCCESS;
}

static td_s32 check_get_frame_status(const aio_dev_ctx *dev_ctx, ot_audio_dev aio_dev, ai_chn_ctx *chn_ctx,
    td_s32 chn_id, ot_ai_chn ai_chn)
{
    td_s32 chn_per_frm;

    /* check device is enable */
    if (dev_ctx->enable != TD_TRUE) {
        ai_err_trace("ai_dev(%d) is not enabled.\n", aio_dev);
        return OT_ERR_AI_NOT_ENABLED;
    }

    chn_per_frm = aio_chn_num_per_frm(dev_ctx->aio_attr.snd_mode);
    if (ai_chn >= (ot_ai_chn)(dev_ctx->aio_attr.chn_cnt / chn_per_frm)) {
        ai_err_trace("no ai_chn(%d,%d), or can't handle right channels for stereo mode.\n", aio_dev, ai_chn);
        return OT_ERR_AI_INVALID_CHN_ID;
    }

    /* 通道状态必须是使能，或者暂停 */
    if ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) {
        ai_err_trace("ai_chn(%d,%d) state is disabled or paused.\n", aio_dev, chn_id);
        return OT_ERR_AI_NOT_ENABLED;
    }
    if (chn_ctx->chn_param.usr_frame_depth == 0) {
        ai_err_trace("ai_chn(%d,%d) user frame depth is 0, please set it first.\n", aio_dev, chn_id);
        return OT_ERR_AI_NOT_SUPPORT;
    }

    return TD_SUCCESS;
}

static td_void get_frame_wait_cond(ai_chn_ctx *chn_ctx, ai_frame_type frame_type,
    osal_wait **wait, fn_wait_call_bak *fn_wait)
{
    switch (frame_type) {
        case AI_FRAME_TYPE_USER:
            *wait = &chn_ctx->user_wait;
            *fn_wait = ai_get_frame_user_wait_condition_call_back;
            break;

        case AI_FRAME_TYPE_AIE:
            *wait = &chn_ctx->aie_wait;
            *fn_wait = ai_get_frame_aie_wait_condition_call_back;
            break;

        default:
            *wait = &chn_ctx->raw_wait;
            *fn_wait = ai_get_frame_raw_wait_condition_call_back;
            break;
    }
}

static td_s32 ai_wait_frame(const audio_frame_buf *buf, aio_dev_ctx *dev_ctx, ai_chn_ctx *chn_ctx,
    const aio_frame *aio_frm, ai_frame_type frame_type)
{
    td_s32 ret;
    osal_wait *wait = TD_NULL;
    fn_wait_call_bak fn_wait = TD_NULL;

    get_frame_wait_cond(chn_ctx, frame_type, &wait, &fn_wait);

    while (audio_fb_query_busy_num(buf) == 0) {
        osal_sem_up(&dev_ctx->sem);

        /*
         * 如果buf为空，就陷入等待队列中。
         * 当出现通道BUF不为空且通道不是暂停状态时，唤醒等待。
         * 当通道不是使能状态且通道不是暂停状态时(即通道停掉)，唤醒等待。
         * 即如果暂停状态，等待；如果使能状态而buf为空，等待。
         * 陷入等待时需要先释放互斥锁。
         */
        if (aio_frm->milli_sec == -1) {
            ret = osal_wait_interruptible(wait, fn_wait, (td_void *)chn_ctx);
            if (ret != TD_SUCCESS) {
                ai_warn_trace("wait failed with ret = %d, state:%d.\n", ret, chn_ctx->chn_state);
                return -ERESTARTSYS;
            }
        } else if (aio_frm->milli_sec == 0) {
            return OT_ERR_AI_BUF_EMPTY;
        } else {
            ret = osal_wait_timeout_interruptible(wait, fn_wait, (td_void *)chn_ctx, aio_frm->milli_sec);
            if (ret < 0) {
                ai_warn_trace("wait failed with ret = %d, state:%d.\n", ret, chn_ctx->chn_state);
                return -ERESTARTSYS;
            } else if (ret == 0) {
                ai_err_trace("frame buf is empty and timeout.\n");
                return OT_ERR_AI_BUF_EMPTY;
            }
        }

        if (osal_sem_down(&dev_ctx->sem)) {
            return -ERESTARTSYS;
        }

        if (g_ai_state != AI_STATE_STARTED) {
            osal_sem_up(&dev_ctx->sem);
            return OT_ERR_AI_NOT_READY;
        }

        /* 等待队列被唤醒后，检查是否是因为通道禁用而引起的唤醒 */
        if ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) {
            ai_warn_trace("ai_chn is not enabled.\n");
            osal_sem_up(&dev_ctx->sem);
            return OT_ERR_AI_NOT_ENABLED;
        }
    }

    return TD_SUCCESS;
}

static td_s32 frame_check_mem_share(const audio_frame_combine *audio_frm)
{
    td_s32 i;
    td_s32 chn_per_frm;
    const ot_audio_frame *frm_tmp = TD_NULL;

    frm_tmp = &audio_frm->frm;
    chn_per_frm = aio_chn_num_per_frm(frm_tmp->snd_mode);
    for (i = 0; i < chn_per_frm; i++) {
        if (call_ab_is_pid_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
            ai_err_trace("frame error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                frm_tmp->pool_id[i], (td_u64)frm_tmp->phys_addr[i]);
            return OT_ERR_AI_NOT_PERM;
        }
    }

    if (audio_frm->ref_frm.valid == TD_FALSE) {
        return TD_SUCCESS;
    }

    frm_tmp = &audio_frm->ref_frm.ref_frame;
    chn_per_frm = aio_chn_num_per_frm(frm_tmp->snd_mode);
    for (i = 0; i < chn_per_frm; i++) {
        if (call_ab_is_pid_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
            ai_err_trace("ref frame error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                frm_tmp->pool_id[i], (td_u64)frm_tmp->phys_addr[i]);
            return OT_ERR_AI_NOT_PERM;
        }
    }

    return TD_SUCCESS;
}

static td_s32 ai_check_mem_share(audio_frame_buf *buf)
{
    audio_buf_blk *node = TD_NULL;

    /*
     * 这里仅从busy队列查询node节点，用于校验pid，不从busy队列将node节点取出
     * 是为了防止恶意进程将busy队列中node取完，影响正常进程数据获取。
     */
    node = audio_fb_query_busy(buf);
    if (node == TD_NULL) {
        ai_err_trace("busy list is empty.\n");
        return OT_ERR_AI_BUF_EMPTY;
    }

    return frame_check_mem_share(&node->audio_frm);
}

static td_s32 get_frame_inner(ot_audio_dev ai_dev, ot_ai_chn ai_chn, aio_dev_ctx *dev_ctx,
    aio_frame *aio_frm, audio_frame_buf *buf)
{
    audio_buf_blk *node = TD_NULL;
    unsigned long lock_flag;
    td_s32 ret;

    aio_spin_lock_irqsave(&dev_ctx->spinlock, lock_flag);
    /* 用户获取音频帧需要检查pid合法性 */
    ret = ai_check_mem_share(buf);
    if (ret != TD_SUCCESS) {
        aio_spin_unlock_irqrestore(&dev_ctx->spinlock, lock_flag);
        return ret;
    }

    node = audio_fb_get_busy(buf);
    if (node == TD_NULL) {
        ai_err_trace("busy list empty.\n");
        aio_spin_unlock_irqrestore(&dev_ctx->spinlock, lock_flag);
        return OT_ERR_AI_BUF_EMPTY;
    }

    ret = memcpy_s(&aio_frm->audio_frm, sizeof(aio_frm->audio_frm), &node->audio_frm, sizeof(node->audio_frm));
    if (ret != EOK) {
        ai_err_trace("audio_frm memcpy_s fail, ret = 0x%x.\n", ret);
        audio_fb_put_free(buf, node);
        aio_spin_unlock_irqrestore(&dev_ctx->spinlock, lock_flag);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    ret = ai_add_ab(&aio_frm->audio_frm, OT_AB_UID_USER);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_chn(%d,%d) add ab failed.\n", ai_dev, ai_chn);
    }
    ret = ai_sub_ab(&aio_frm->audio_frm, OT_AB_UID_AI);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_chn(%d,%d) sub ab failed.\n", ai_dev, ai_chn);
    }

    audio_fb_put_free(buf, node);

    aio_spin_unlock_irqrestore(&dev_ctx->spinlock, lock_flag);

    return TD_SUCCESS;
}

static td_s32 ai_get_frame(ot_audio_dev aio_dev, ot_ai_chn ai_chn, aio_frame *aio_frm, ai_frame_type frame_type)
{
    td_s32 ret, chn_id;
    ai_chn_ctx *chn_ctx = TD_NULL;
    audio_frame_buf *buf = TD_NULL;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(aio_frm);

    if (aio_frm->milli_sec < -1) {
        ai_err_trace("invalid milli_sec(%d).\n", aio_frm->milli_sec);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    dev_ctx = ai_get_dev_ctx(aio_dev);
    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);

    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    ret = check_get_frame_status(dev_ctx, aio_dev, chn_ctx, chn_id, ai_chn);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&dev_ctx->sem);
        return ret;
    }

    if (frame_type == AI_FRAME_TYPE_USER) {
        buf = &chn_ctx->user_frm_buf;
    } else if (frame_type == AI_FRAME_TYPE_AIE) {
        buf = &chn_ctx->aie_frm_buf;
    } else {
        buf = &chn_ctx->raw_frm_buf;
    }

    /* wait frame会对锁进行操作，异常时内部会销毁锁，外部无需再销毁 */
    ret = ai_wait_frame(buf, dev_ctx, chn_ctx, aio_frm, frame_type);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    ret = get_frame_inner(aio_dev, ai_chn, dev_ctx, aio_frm, buf);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&dev_ctx->sem);
        return ret;
    }

    if (frame_type == AI_FRAME_TYPE_USER) {
        chn_ctx->user_dbg.user_get_cnt++;
    } else if (frame_type == AI_FRAME_TYPE_AIE) {
        chn_ctx->user_dbg.aie_get_cnt++;
    } else if (frame_type == AI_FRAME_TYPE_RAW) {
        chn_ctx->user_dbg.raw_get_cnt++;
    }

    osal_sem_up(&dev_ctx->sem);
    return TD_SUCCESS;
}

static td_s32 ai_release_frame_check(ot_audio_dev ai_dev, ot_ai_chn ai_chn,
    const audio_frame_combine *audio_frm)
{
    if ((audio_frm->frm.snd_mode != OT_AUDIO_SOUND_MODE_MONO) &&
        (audio_frm->frm.snd_mode != OT_AUDIO_SOUND_MODE_STEREO)) {
        ai_err_trace("ai_chn(%d,%d) invalid frm.snd_mode(%d).\n", ai_dev,
            ai_chn, audio_frm->frm.snd_mode);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if ((audio_frm->ref_frm.valid != TD_TRUE) &&
        (audio_frm->ref_frm.valid != TD_FALSE)) {
        ai_err_trace("ai_chn(%d,%d) invalid ref_frm.valid(%d).\n", ai_dev,
            ai_chn, audio_frm->ref_frm.valid);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (audio_frm->ref_frm.valid == TD_TRUE) {
        if (audio_frm->ref_frm.ref_frame.snd_mode != audio_frm->frm.snd_mode) {
            ai_err_trace("ai_chn(%d,%d) invalid ref_frm.snd_mode(%d) when frm.snd_mode(%d).\n",
                ai_dev, ai_chn, audio_frm->ref_frm.ref_frame.snd_mode, audio_frm->frm.snd_mode);
            return OT_ERR_AI_ILLEGAL_PARAM;
        }
    }

    if (audio_frm->frm.len > (OT_MAX_AUDIO_POINT_BYTES * OT_MAX_AUDIO_POINT_NUM)) {
        ai_err_trace("frm len(%d) is too long, it should be no more than %d.\n", audio_frm->frm.len,
                     OT_MAX_AUDIO_POINT_BYTES * OT_MAX_AUDIO_POINT_NUM);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 ai_release_frame_inner(ot_audio_dev aio_dev, ot_ai_chn ai_chn, const audio_frame_combine *audio_frm,
    td_s32 chn_per_frm)
{
    td_s32 i;
    const ot_audio_frame *frm_tmp = TD_NULL;

    for (i = 0; i < chn_per_frm; i++) {
        /* 此处不检查通道是否DISABLE，以防止用户disable_chn后释放frame的情况 */
        frm_tmp = &audio_frm->frm;
        if (call_ab_is_blk_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
            ai_err_trace("ai_chn(%d, %d) invalid addr(0x%llx).\n",
                aio_dev, ai_chn, (td_u64)frm_tmp->phys_addr[i]);
            return OT_ERR_AI_ILLEGAL_PARAM;
        }

        if (call_ab_is_pid_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
            ai_err_trace("frame error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                         frm_tmp->pool_id[i], (td_u64)frm_tmp->phys_addr[i]);
            return OT_ERR_AI_ILLEGAL_PARAM;
        }

        if (audio_frm->ref_frm.valid == TD_TRUE) {
            frm_tmp = &audio_frm->ref_frm.ref_frame;
            if (call_ab_is_blk_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
                ai_err_trace("ai_chn(%d, %d) invalid addr(0x%llx).\n",
                             aio_dev, ai_chn, (td_u64)frm_tmp->phys_addr[i]);
                return OT_ERR_AI_ILLEGAL_PARAM;
            }

            if (call_ab_is_pid_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
                ai_err_trace("frame error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                             frm_tmp->pool_id[i], (td_u64)frm_tmp->phys_addr[i]);
                return OT_ERR_AI_ILLEGAL_PARAM;
            }
        }
    }

    return TD_SUCCESS;
}

td_void release_frame_update_cnt(ai_chn_ctx *chn_ctx, ai_frame_type frame_type)
{
    if (frame_type == AI_FRAME_TYPE_USER) {
        chn_ctx->user_dbg.user_release_cnt++;
    } else if (frame_type == AI_FRAME_TYPE_AIE) {
        chn_ctx->user_dbg.aie_release_cnt++;
    } else {
        chn_ctx->user_dbg.raw_release_cnt++;
    }
}

static td_s32 ai_release_frame(ot_audio_dev aio_dev, ot_ai_chn ai_chn, const audio_frame_combine *audio_frm,
    ai_frame_type frame_type)
{
    td_s32 chn_id, chn_per_frm, ret;
    aio_dev_ctx *dev_ctx = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(audio_frm);

    dev_ctx = ai_get_dev_ctx(aio_dev);
    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);

    ret = ai_release_frame_check(aio_dev, ai_chn, audio_frm);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* check device is enable */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("ai_dev(%d) is not enabled.\n", aio_dev);
        return OT_ERR_AI_NOT_ENABLED;
    }

    chn_per_frm = aio_chn_num_per_frm(audio_frm->frm.snd_mode);
    if (ai_chn >= (ot_ai_chn)(dev_ctx->aio_attr.chn_cnt / chn_per_frm)) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("no ai_chn(%d,%d), or can't handle right channels for stereo mode.\n", aio_dev, ai_chn);
        return OT_ERR_AI_INVALID_CHN_ID;
    }

    if (ai_release_frame_inner(aio_dev, ai_chn, audio_frm, chn_per_frm) != TD_SUCCESS) {
        osal_sem_up(&dev_ctx->sem);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (ai_sub_ab(audio_frm, OT_AB_UID_USER) != TD_SUCCESS) {
        osal_sem_up(&dev_ctx->sem);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (dev_ctx->pool_id == audio_frm->frm.pool_id[0]) {
        release_frame_update_cnt(chn_ctx, frame_type);
    }

    osal_sem_up(&dev_ctx->sem);

    return TD_SUCCESS;
}

static td_s32 ai_set_chn_resmp_info(ot_audio_dev aio_dev, ot_ai_chn ai_chn, aio_resmp_info *resmp_info)
{
    td_s32 chn_id;
    ai_chn_ctx *chn_ctx = TD_NULL;

    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(resmp_info);

    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);

    chn_ctx->resmp_dbg.resmp_enable = resmp_info->resmp_enable;
    chn_ctx->resmp_dbg.resmp_attr.in_point_num = resmp_info->resmp_attr.in_point_num;
    chn_ctx->resmp_dbg.resmp_attr.in_sample_rate = resmp_info->resmp_attr.in_sample_rate;
    chn_ctx->resmp_dbg.resmp_attr.out_sample_rate = resmp_info->resmp_attr.out_sample_rate;

    return TD_SUCCESS;
}

static td_s32 ai_get_chn_resmp_info(ot_audio_dev aio_dev, ot_ai_chn ai_chn, aio_resmp_info *resmp_info)
{
    td_s32 chn_id;
    ai_chn_ctx *chn_ctx = TD_NULL;

    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(resmp_info);

    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);

    resmp_info->resmp_enable = chn_ctx->resmp_dbg.resmp_enable;
    resmp_info->resmp_attr.in_point_num = chn_ctx->resmp_dbg.resmp_attr.in_point_num;
    resmp_info->resmp_attr.in_sample_rate = chn_ctx->resmp_dbg.resmp_attr.in_sample_rate;
    resmp_info->resmp_attr.out_sample_rate = chn_ctx->resmp_dbg.resmp_attr.out_sample_rate;

    return TD_SUCCESS;
}

static td_s32 ai_set_chn_vqe_info(ot_audio_dev aio_dev, ot_ai_chn ai_chn, const ai_vqe_info *vqe_info)
{
    td_s32 chn_id;
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 ret;

    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(vqe_info);

    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);

    ret = memcpy_s(&chn_ctx->ai_vqe_dbg, sizeof(chn_ctx->ai_vqe_dbg), vqe_info, sizeof(*vqe_info));
    if (ret != EOK) {
        ai_err_trace("ai_chn(%d, %d) vqe_info memcpy_s fail, ret = 0x%x.\n", aio_dev, ai_chn, ret);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 ai_set_chn_vqe_vol_info(ot_audio_dev aio_dev, ot_ai_chn ai_chn, const td_s32 *vqe_vol_info)
{
    td_s32 chn_id;
    ai_chn_ctx *chn_ctx = TD_NULL;

    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(vqe_vol_info);

    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);

    chn_ctx->ai_vqe_vol = *vqe_vol_info;
    return TD_SUCCESS;
}

static td_s32 ai_set_track_mode(ot_audio_dev audio_dev_id, ot_audio_track_mode track_mode)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(audio_dev_id);

    dev_ctx = ai_get_dev_ctx(audio_dev_id);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备没有使用时，不能设置track mode */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("ai_dev(%d) is not enabled.\n", audio_dev_id);
        return OT_ERR_AI_NOT_ENABLED;
    }

    ret = ai_drv_set_track_mode(audio_dev_id, track_mode);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

static td_s32 ai_get_track_mode(ot_audio_dev audio_dev_id, ot_audio_track_mode *track_mode)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(audio_dev_id);

    dev_ctx = ai_get_dev_ctx(audio_dev_id);

    ai_check_null_ptr_return(track_mode);

    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备没有使用时，不能设置track mode */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("ai_dev(%d) is not enabled.\n", audio_dev_id);
        return OT_ERR_AI_NOT_ENABLED;
    }

    ret = ai_drv_get_track_mode(audio_dev_id, track_mode);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

static td_s32 ai_set_clk_dir(ot_audio_dev audio_dev_id, audio_clkdir clk_dir)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(audio_dev_id);

    dev_ctx = ai_get_dev_ctx(audio_dev_id);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备设置属性前或使能后，不能设置clock dir */
    if ((dev_ctx->cfg == TD_FALSE) || (dev_ctx->enable == TD_TRUE)) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("ai_dev(%d) cannot set clock direction, cfg:%d, enable:%d.\n", audio_dev_id, dev_ctx->cfg,
                     dev_ctx->enable);
        return OT_ERR_AI_NOT_PERM;
    }

    ret = ai_drv_set_clk_dir(audio_dev_id, clk_dir);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

static td_void ai_set_user_aec_ref(ot_audio_dev ai_dev, ot_ai_chn ai_chn,
    ot_audio_dev ao_dev, ot_ao_chn ao_chn, td_bool enable)
{
    td_s32 chn_id = ai_get_chn_id(ai_dev, ai_chn);
    ai_chn_ctx *chn_ctx = ai_get_chn_ctx(chn_id);

    chn_ctx->aec_ao_dev = ao_dev;
    chn_ctx->aec_ao_chn = ao_chn;
    chn_ctx->enable_aec_ref_frame = enable;
}

static td_s32 ai_enable_aec_ref_frame(ot_audio_dev ai_dev, ot_ai_chn ai_chn, const ai_enable_aec *frame_combine)
{
    td_s32 chn_id = ai_get_chn_id(ai_dev, ai_chn);
    aio_dev_ctx *dev_ctx = ai_get_dev_ctx(ai_dev);
    ai_chn_ctx *chn_ctx = TD_NULL;
    unsigned long lock_flag;
    td_s32 chn_per_frm;

    ai_check_dev_return(ai_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(frame_combine);
    ao_check_dev_return(frame_combine->ao_dev);
    ao_check_chn_id_return(frame_combine->ao_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 立体声的AEC参考设备和通道信息，分别记在左右声道的通道上下文中 */
    chn_per_frm = aio_chn_num_per_frm(dev_ctx->aio_attr.snd_mode);
    if (ai_chn >= (ot_ai_chn)(dev_ctx->aio_attr.chn_cnt / chn_per_frm)) {
        osal_sem_up(&chn_ctx->sem);
        ai_err_trace("no ai_chn(%d, %d) or can't handle right channels for stereo mode.\n", ai_dev, ai_chn);
        return OT_ERR_AI_INVALID_CHN_ID;
    }

    /* AI不使能时要返回错误，不允许用户这样操作 */
    if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
        osal_sem_up(&chn_ctx->sem);
        ai_err_trace("ai_chn(%d,%d) is not enabled.\n", ai_dev, ai_chn);
        return OT_ERR_AI_NOT_ENABLED;
    }

    /* 确认是否已指定AO */
    if (chn_ctx->aec_ao_dev != -1) {
        /* 多次启用，属性相同视为成功 */
        if ((chn_ctx->aec_ao_dev == frame_combine->ao_dev) && (chn_ctx->aec_ao_chn == frame_combine->ao_chn)) {
            osal_sem_up(&chn_ctx->sem);
            return TD_SUCCESS;
        } else {
            osal_sem_up(&chn_ctx->sem);
            ai_err_trace("aec ref has been enabled for ai_chn(%d, %d), but attr is not the same as before.\n",
                ai_dev, ai_chn);
            return OT_ERR_AI_NOT_PERM;
        }
    }

    /* 将回声抵消参考的ao_dev ao_chn记录在通道上下文 */
    aio_spin_lock_irqsave(&(dev_ctx->spinlock), lock_flag);
    ai_set_user_aec_ref(ai_dev, ai_chn, frame_combine->ao_dev, frame_combine->ao_chn, TD_TRUE);
    if (dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        td_u32 chn_offset = dev_ctx->aio_attr.chn_cnt / 2; /* 2: stereo */
        ai_set_user_aec_ref(ai_dev, ai_chn + chn_offset,
            frame_combine->ao_dev, frame_combine->ao_chn + chn_offset, TD_TRUE);
    }
    aio_spin_unlock_irqrestore(&(dev_ctx->spinlock), lock_flag);

    osal_sem_up(&chn_ctx->sem);
    return TD_SUCCESS;
}

static td_s32 ai_disable_aec_ref_frame(ot_audio_dev ai_dev, ot_ai_chn ai_chn)
{
    aio_dev_ctx *dev_ctx = TD_NULL;
    unsigned long lock_flag;

    ai_check_dev_return(ai_dev);
    ai_check_chn_id_return(ai_chn);

    dev_ctx = ai_get_dev_ctx(ai_dev);

    aio_spin_lock_irqsave(&(dev_ctx->spinlock), lock_flag);
    ai_set_user_aec_ref(ai_dev, ai_chn, -1, -1, TD_FALSE);
    if (dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        td_u32 chn_offset = dev_ctx->aio_attr.chn_cnt / 2; /* 2: stereo */
        ai_set_user_aec_ref(ai_dev, ai_chn + chn_offset, -1, -1, TD_FALSE);
    }
    aio_spin_unlock_irqrestore(&(dev_ctx->spinlock), lock_flag);

    return TD_SUCCESS;
}

static td_s32 ai_set_acodec_gain(td_s32 gain)
{
    return ai_drv_set_acodec_gain(gain);
}

static td_s32 ai_get_acodec_gain(td_s32 *gain)
{
    ai_check_null_ptr_return(gain);
    return ai_drv_get_acodec_gain(gain);
}

static td_s32 ai_set_dmic_gain(ot_audio_dev ai_dev, td_s32 gain)
{
    ai_check_dev_return(ai_dev);

    return ai_drv_set_dmic_gain(ai_dev, gain);
}

static td_s32 ai_get_dmic_gain(ot_audio_dev ai_dev, td_s32 *gain)
{
    ai_check_dev_return(ai_dev);
    ai_check_null_ptr_return(gain);

    return ai_drv_get_dmic_gain(ai_dev, gain);
}

static td_s32 ai_get_clk_dir(ot_audio_dev audio_dev_id, audio_clkdir *clk_dir)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = TD_NULL;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(audio_dev_id);
    ai_check_null_ptr_return(clk_dir);

    dev_ctx = ai_get_dev_ctx(audio_dev_id);
    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备设置属性前或使能后，不能获取clock dir */
    if ((dev_ctx->cfg == TD_FALSE) || (dev_ctx->enable == TD_TRUE)) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("ai_dev(%d) cannot get clock direction.\n", audio_dev_id);
        return OT_ERR_AI_NOT_PERM;
    }

    ret = ai_drv_get_clk_dir(audio_dev_id, clk_dir);

    osal_sem_up(&dev_ctx->sem);
    return ret;
}

#define AI_PATH_NAME_MAXLEN  256
#define AI_SAVE_FILE_MAXSIZE (10 * 1024) /* 10M */
#define AI_SAVE_FILE_MINSIZE 1           /* 1K */
static td_s32 ai_set_save_file_check(ai_chn_ctx *chn_ctx, ot_audio_dev aio_dev, ot_ai_chn ai_chn,
    const ot_audio_save_file_info *save_file_info)
{
    if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
        ai_err_trace("ai_chn(%d,%d) is not enabled.\n", aio_dev, ai_chn);
        return OT_ERR_AI_NOT_ENABLED;
    }

    if ((save_file_info->cfg != TD_TRUE) && (save_file_info->cfg != TD_FALSE)) {
        ai_err_trace("ai_chn(%d,%d) save file cfg(%d) error, it should be 0 or 1.\n",
            aio_dev, ai_chn, save_file_info->cfg);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if ((chn_ctx->save_file_info.cfg == TD_TRUE) && (save_file_info->cfg == TD_TRUE)) {
        ai_err_trace("ai_chn(%d,%d) saving file has been configured.\n", aio_dev, ai_chn);
        return OT_ERR_AI_NOT_PERM;
    }

    if (save_file_info->file_path[0] == '\0') {
        ai_err_trace("ai_chn(%d,%d) save file path can't be empty!\n", aio_dev, ai_chn);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (osal_strnlen(save_file_info->file_path, OT_MAX_AUDIO_FILE_PATH_LEN) >= OT_MAX_AUDIO_FILE_PATH_LEN) {
        ai_err_trace("ai_chn(%d,%d) save file path strlen(%d) is not less than %d!\n", aio_dev,
            ai_chn, osal_strnlen(save_file_info->file_path, OT_MAX_AUDIO_FILE_PATH_LEN), OT_MAX_AUDIO_FILE_PATH_LEN);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (save_file_info->file_name[0] == '\0') {
        ai_err_trace("ai_chn(%d,%d) save file name can't be empty!\n", aio_dev, ai_chn);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (osal_strnlen(save_file_info->file_name, OT_MAX_AUDIO_FILE_PATH_LEN) >= OT_MAX_AUDIO_FILE_NAME_LEN) {
        ai_err_trace("ai_chn(%d,%d) save file name strlen(%d) is not less than %d!\n", aio_dev,
            ai_chn, osal_strnlen(save_file_info->file_name, OT_MAX_AUDIO_FILE_PATH_LEN), OT_MAX_AUDIO_FILE_NAME_LEN);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if ((save_file_info->file_size < AI_SAVE_FILE_MINSIZE) || (save_file_info->file_size > AI_SAVE_FILE_MAXSIZE)) {
        ai_err_trace("ai_chn(%d,%d) save file size(%d) failed, it should be in [%d, %d].\n", aio_dev, ai_chn,
            save_file_info->file_size, AI_SAVE_FILE_MINSIZE, AI_SAVE_FILE_MAXSIZE);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 ai_check_if_no_sys_bind(ot_audio_dev aio_dev, ot_ai_chn ai_chn)
{
    ot_mpp_chn src_chn = {0};
    ot_mpp_bind_dst *bind_src = TD_NULL;
    td_s32 ret;

    src_chn.mod_id = OT_ID_AI;
    src_chn.dev_id = aio_dev;
    src_chn.chn_id = ai_chn;

    bind_src = (ot_mpp_bind_dst *)osal_vmalloc(sizeof(ot_mpp_bind_dst));
    if (bind_src == TD_NULL) {
        ai_err_trace("ai_chn(%d,%d) osal_vmalloc failed!\n", aio_dev, ai_chn);
        return OT_ERR_AI_NO_MEM;
    }
    (td_void)memset_s(bind_src, sizeof(ot_mpp_bind_dst), 0, sizeof(ot_mpp_bind_dst));

    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_get_bind_by_src() == TD_FALSE)) {
        osal_vfree(bind_src);
        ai_err_trace("sys module may not be loaded!\n");
        return OT_ERR_AI_NOT_READY;
    }

    ret = call_sys_get_bind_by_src(&src_chn, bind_src);
    if ((ret == TD_SUCCESS) && (bind_src->num > 0)) {
        osal_vfree(bind_src);
        ai_err_trace("cannot save ai file in sys bind mode!\n");
        return OT_ERR_AI_NOT_PERM;
    }

    osal_vfree(bind_src);
    return TD_SUCCESS;
}

static td_s32 ai_set_save_file(ot_audio_dev aio_dev, ot_ai_chn ai_chn, const ot_audio_save_file_info *save_file_info)
{
    td_s32 chn_id;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;
    td_s32 ret;

    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(save_file_info);

    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx_temp = ai_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx_temp->sem)) {
        return -ERESTARTSYS;
    }

    ret = ai_set_save_file_check(chn_ctx_temp, aio_dev, ai_chn, save_file_info);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&chn_ctx_temp->sem);
        return ret;
    }

    /* ai_dump在快速模式下的系统绑定时不可用 */
    if (chn_ctx_temp->chn_attr.mode == OT_AI_CHN_MODE_FAST) {
        ret = ai_check_if_no_sys_bind(aio_dev, ai_chn);
        if (ret != TD_SUCCESS) {
            osal_sem_up(&chn_ctx_temp->sem);
            return ret;
        }
    }

    ret = memcpy_s(&chn_ctx_temp->save_file_info, sizeof(chn_ctx_temp->save_file_info),
        save_file_info, sizeof(*save_file_info));
    if (ret != EOK) {
        ai_err_trace("ai_chn(%d, %d) save_file_info memcpy_s fail, ret = 0x%x.\n", aio_dev, ai_chn, ret);
        osal_sem_up(&chn_ctx_temp->sem);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    osal_sem_up(&chn_ctx_temp->sem);
    return TD_SUCCESS;
}

static td_s32 ai_get_save_file(ot_audio_dev aio_dev, ot_ai_chn ai_chn, ot_audio_save_file_info *save_file_info)
{
    td_s32 chn_id;
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 ret;

    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(save_file_info);

    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);
    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    if ((chn_ctx->chn_state != AIO_CHN_ENABLE) && (chn_ctx->chn_state != AIO_CHN_PAUSE)) {
        osal_sem_up(&chn_ctx->sem);
        ai_err_trace("ai_chn(%d,%d) is not enabled.\n", aio_dev, ai_chn);
        return OT_ERR_AI_NOT_ENABLED;
    }

    ret = memcpy_s(save_file_info, sizeof(*save_file_info),
        &chn_ctx->save_file_info, sizeof(chn_ctx->save_file_info));
    if (ret != EOK) {
        osal_sem_up(&chn_ctx->sem);
        ai_err_trace("ai_chn(%d, %d) save_file_info memcpy_s fail, ret = 0x%x.\n", aio_dev, ai_chn, ret);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    osal_sem_up(&chn_ctx->sem);

    return TD_SUCCESS;
}

static td_s32 ai_get_chn_attr(ot_audio_dev aio_dev, ot_ai_chn ai_chn, ot_ai_chn_attr *chn_attr)
{
    aio_dev_ctx *dev_ctx = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 chn_id;

    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn);
    ai_check_null_ptr_return(chn_attr);

    dev_ctx = ai_get_dev_ctx(aio_dev);

    chn_id = ai_get_chn_id(aio_dev, ai_chn);
    chn_ctx = ai_get_chn_ctx(chn_id);

    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* check device is enable */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("ai_dev(%d) is not enabled.\n", aio_dev);
        return OT_ERR_AI_NOT_ENABLED;
    }

    /* 立体声的通道属性，分别记在左右声道的通道上下文中 */
    if (ai_chn >= (ot_ai_chn)(dev_ctx->aio_attr.chn_cnt / aio_chn_num_per_frm(dev_ctx->aio_attr.snd_mode))) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("no ai_chn(%d, %d), or can't handle right channels for stereo mode.\n",
                     aio_dev, ai_chn);
        return OT_ERR_AI_INVALID_CHN_ID;
    }

    (td_void)memcpy_s(chn_attr, sizeof(ot_ai_chn_attr), &chn_ctx->chn_attr, sizeof(chn_ctx->chn_attr));

    osal_sem_up(&dev_ctx->sem);

    return TD_SUCCESS;
}

static td_s32 check_chn_attr(ot_audio_dev ai_dev, ot_ai_chn ai_chn, const ot_ai_chn_attr *attr)
{
    if (attr->mode >= OT_AI_CHN_MODE_BUTT) {
        ai_err_trace("invalid mode(%d) for ai_chn(%d,%d).\n", attr->mode, ai_dev, ai_chn);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (attr->raw_frame_enable != TD_TRUE && attr->raw_frame_enable != TD_FALSE) {
        ai_err_trace("invalid raw_frame_enable(%d) for ai_chn(%d,%d).\n", attr->raw_frame_enable, ai_dev, ai_chn);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 ai_set_chn_attr(ot_audio_dev aio_dev, ot_ai_chn ai_chn, const ot_ai_chn_attr *chn_attr)
{
    aio_dev_ctx *dev_ctx = ai_get_dev_ctx(aio_dev);
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 i, chn_per_frm, ret;
    ot_ai_chn ai_chn_num = ai_chn;

    ai_check_dev_return(aio_dev);
    ai_check_chn_id_return(ai_chn_num);
    ai_check_null_ptr_return(chn_attr);

    ret = check_chn_attr(aio_dev, ai_chn, chn_attr);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    if (osal_sem_down(&dev_ctx->sem)) {
        return -ERESTARTSYS;
    }

    /* check device is enable */
    if (dev_ctx->enable != TD_TRUE) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("ai_dev(%d) is not enabled.\n", aio_dev);
        return OT_ERR_AI_NOT_ENABLED;
    }

    /* 立体声的通道属性，分别记在左右声道的通道上下文中 */
    chn_per_frm = aio_chn_num_per_frm(dev_ctx->aio_attr.snd_mode);
    if (ai_chn_num >= (ot_ai_chn)(dev_ctx->aio_attr.chn_cnt / chn_per_frm)) {
        osal_sem_up(&dev_ctx->sem);
        ai_err_trace("no ai_chn(%d, %d) or can't handle right channels for stereo mode.\n", aio_dev, ai_chn_num);
        return OT_ERR_AI_INVALID_CHN_ID;
    }

    for (i = 0; i < chn_per_frm; i++) {
        ai_chn_num += (dev_ctx->aio_attr.chn_cnt / AI_STEREO_CHN_NUM) * i;
        chn_ctx = ai_get_chn_ctx(ai_get_chn_id(aio_dev, ai_chn_num));
        if (chn_ctx == TD_NULL) {
            osal_sem_up(&dev_ctx->sem);
            ai_err_trace("ai_chn(%d,%d) chn_ctx is null.\n", aio_dev, ai_chn_num);
            return OT_ERR_AI_INVALID_CHN_ID;
        }

        if (osal_sem_down(&chn_ctx->sem)) {
            osal_sem_up(&dev_ctx->sem);
            return -ERESTARTSYS;
        }

        if (chn_ctx->chn_state == AIO_CHN_ENABLE) {
            /* 通道属性须在使能通道前设置 */
            osal_sem_up(&chn_ctx->sem);
            osal_sem_up(&dev_ctx->sem);
            ai_err_trace("ai_chn(%d,%d) is enabled.\n", aio_dev, ai_chn_num);
            return OT_ERR_AI_NOT_PERM;
        }

        (td_void)memcpy_s(&chn_ctx->chn_attr, sizeof(chn_ctx->chn_attr), chn_attr, sizeof(ot_ai_chn_attr));
        osal_sem_up(&chn_ctx->sem);
    }

    osal_sem_up(&dev_ctx->sem);
    return TD_SUCCESS;
}

static int ai_ioctl_bind_channel_to_fd(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    umap_set_chn(private_data, *((td_u32 *)arg));
    osal_atomic_dec_return(&g_user_ref);

    return TD_SUCCESS;
}

static int ai_ioctl_set_dev_attr(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_dev_attr(ai_dev, (ot_aio_attr *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_dev_attr(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_dev_attr(ai_dev, (ot_aio_attr *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_clr_dev_attr(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_clr_dev_attr(ai_dev);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_enable_dev(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_enable_dev(ai_dev);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_disable_dev(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_disable_dev(ai_dev, TD_FALSE);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_pool_id(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_pool_id(ai_dev, (td_u32 *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_pool_user_cnt(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_pool_user_cnt(ai_dev, (td_u32 *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_set_track_mode(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_track_mode(ai_dev, *(ot_audio_track_mode *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_track_mode(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_track_mode(ai_dev, (ot_audio_track_mode *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_set_clk_dir(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_clk_dir(ai_dev, *(audio_clkdir *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_clk_dir(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_clk_dir(ai_dev, (audio_clkdir *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_set_acodec_gain(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);
    ot_unused(private_data);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_acodec_gain(*(td_s32 *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_acodec_gain(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);
    ot_unused(private_data);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_acodec_gain((td_s32 *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_set_dmic_gain(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_dmic_gain(ai_dev, *(td_s32 *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_dmic_gain(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_dmic_gain(ai_dev, (td_s32 *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_set_chn_param(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_chn_param(ai_dev, ai_chn, (ot_ai_chn_param *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_chn_param(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_chn_param(ai_dev, ai_chn, (ot_ai_chn_param *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_enable_chn(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_enable_chn(ai_dev, ai_chn);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_disable_chn(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_disable_chn(ai_dev, ai_chn);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_set_chn_attr(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_chn_attr(ai_dev, ai_chn, (ot_ai_chn_attr *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_chn_attr(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_chn_attr(ai_dev, ai_chn, (ot_ai_chn_attr *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_user_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_frame(ai_dev, ai_chn, (aio_frame *)arg, AI_FRAME_TYPE_USER);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_release_user_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_release_frame(ai_dev, ai_chn, (audio_frame_combine *)arg, AI_FRAME_TYPE_USER);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_enable_aec_ref_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_enable_aec_ref_frame(ai_dev, ai_chn, (ai_enable_aec *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_disable_aec_ref_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_disable_aec_ref_frame(ai_dev, ai_chn);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_put_aie_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_put_aie_frame(ai_dev, ai_chn, (audio_frame_combine *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_aie_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_frame(ai_dev, ai_chn, (aio_frame *)arg, AI_FRAME_TYPE_AIE);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_release_aie_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_release_frame(ai_dev, ai_chn, (audio_frame_combine *)arg, AI_FRAME_TYPE_AIE);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_raw_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_frame(ai_dev, ai_chn, (aio_frame *)arg, AI_FRAME_TYPE_RAW);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_release_raw_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_release_frame(ai_dev, ai_chn, (audio_frame_combine *)arg, AI_FRAME_TYPE_RAW);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_enable_vqe(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_enable_vqe(ai_dev, ai_chn, (ai_enable_aec *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_disable_vqe(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ot_unused(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_disable_vqe(ai_dev, ai_chn);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_set_chn_resample(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_chn_resmp_info(ai_dev, ai_chn, (aio_resmp_info *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_chn_resample(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_chn_resmp_info(ai_dev, ai_chn, (aio_resmp_info *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_set_chn_vqe(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_chn_vqe_info(ai_dev, ai_chn, (ai_vqe_info *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_set_chn_vqe_gain(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_chn_vqe_vol_info(ai_dev, ai_chn, (td_s32 *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_set_save_file(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_set_save_file(ai_dev, ai_chn, (ot_audio_save_file_info *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static int ai_ioctl_get_save_file(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    td_s32 chn_id = umap_get_chn(private_data);
    ot_audio_dev ai_dev = ai_get_dev_by_chn_id(chn_id);
    ot_ai_chn ai_chn = ai_get_chn_by_chn_id(chn_id);

    ot_unused(cmd);
    ai_check_null_ptr_return(arg);

    ai_check_ioctl_return();

    osal_atomic_inc_return(&g_user_ref);
    ret = ai_get_save_file(ai_dev, ai_chn, (ot_audio_save_file_info *)arg);
    osal_atomic_dec_return(&g_user_ref);

    return ret;
}

static osal_ioctl_cmd g_ai_ioctl_cmd_list[] = {
    { AI_BIND_CHANNEL2FD, ai_ioctl_bind_channel_to_fd },
    /* device */
    { SET_AI_ATTR, ai_ioctl_set_dev_attr },
    { GET_AI_ATTR, ai_ioctl_get_dev_attr },
    { AI_CLR_ATTR, ai_ioctl_clr_dev_attr },
    { ENABLE_AI_TRANS, ai_ioctl_enable_dev },
    { DISABLE_AI_TRANS, ai_ioctl_disable_dev },
    { GET_AI_POOLID, ai_ioctl_get_pool_id },
    { GET_AI_POOL_USER_CNT, ai_ioctl_get_pool_user_cnt },
    { AI_SET_TRACK_MODE, ai_ioctl_set_track_mode },
    { AI_GET_TRACK_MODE, ai_ioctl_get_track_mode },
    { AI_SET_CLKDIR, ai_ioctl_set_clk_dir },
    { AI_GET_CLKDIR, ai_ioctl_get_clk_dir },
    { AI_SET_DMIC_GAIN, ai_ioctl_set_dmic_gain },
    { AI_GET_DMIC_GAIN, ai_ioctl_get_dmic_gain },
    /* acodec */
    { AI_SET_ACODECGAIN, ai_ioctl_set_acodec_gain },
    { AI_GET_ACODECGAIN, ai_ioctl_get_acodec_gain },
    /* channel */
    { SET_AI_CHNPARAM, ai_ioctl_set_chn_param },
    { GET_AI_CHNPARAM, ai_ioctl_get_chn_param },
    { ENABLE_AI_CHN, ai_ioctl_enable_chn },
    { DISABLE_AI_CHN, ai_ioctl_disable_chn },
    { SET_AI_CHN_ATTR, ai_ioctl_set_chn_attr },
    { GET_AI_CHN_ATTR, ai_ioctl_get_chn_attr },
    /* frame */
    { GET_AI_USER_FRAME, ai_ioctl_get_user_frame },
    { RELEASE_AI_USER_FRAME, ai_ioctl_release_user_frame },
    { AI_ENABLE_AECREFFRAME, ai_ioctl_enable_aec_ref_frame },
    { AI_DISABLE_AECREFFRAME, ai_ioctl_disable_aec_ref_frame },
    { PUT_AI_AIE_FRAME, ai_ioctl_put_aie_frame },
    { GET_AI_AIE_FRAME, ai_ioctl_get_aie_frame },
    { RELEASE_AI_AIE_FRAME, ai_ioctl_release_aie_frame },
    { GET_AI_RAW_FRAME, ai_ioctl_get_raw_frame },
    { RELEASE_AI_RAW_FRAME, ai_ioctl_release_raw_frame },
    /* vqe */
    { AI_ENABLE_VQE, ai_ioctl_enable_vqe },
    { AI_DISABLE_VQE, ai_ioctl_disable_vqe },
    { SET_AI_CHN_RESMP, ai_ioctl_set_chn_resample },
    { GET_AI_CHN_RESMP, ai_ioctl_get_chn_resample },
    { SET_AI_CHN_VQE, ai_ioctl_set_chn_vqe },
    { SET_AI_CHN_VQEGAIN, ai_ioctl_set_chn_vqe_gain },
    { SET_AI_SAVEFILE, ai_ioctl_set_save_file },
    { GET_AI_SAVEFILE, ai_ioctl_get_save_file },
};

static unsigned int ai_poll(osal_poll *poll, void *data)
{
    unsigned long lock_flag;
    td_u32 mask = 0;
    td_u32 busy_num;
    td_s32 chn_id = umap_get_chn(data);
    ai_chn_ctx *chn_ctx = ai_get_chn_ctx(chn_id);
    aio_dev_ctx *dev_ctx = ai_get_dev_ctx(ai_get_dev_by_chn_id(chn_id));

    if ((chn_ctx == TD_NULL) || (dev_ctx == TD_NULL)) {
        return mask;
    }

    if ((dev_ctx->enable != TD_TRUE) || (chn_ctx->chn_state != AIO_CHN_ENABLE) ||
        (chn_ctx->chn_param.usr_frame_depth == 0)) {
        return mask;
    }

    if (chn_ctx->chn_attr.mode == OT_AI_CHN_MODE_NORMAL) {
        osal_poll_wait(poll, &chn_ctx->aie_wait);
    } else {
        osal_poll_wait(poll, &chn_ctx->user_wait);
    }

    aio_spin_lock_irqsave(&dev_ctx->spinlock, lock_flag);

    if (chn_ctx->chn_attr.mode == OT_AI_CHN_MODE_NORMAL) {
        busy_num = audio_fb_query_busy_num(&chn_ctx->aie_frm_buf);
    } else {
        busy_num = audio_fb_query_busy_num(&chn_ctx->user_frm_buf);
    }
    if (busy_num != 0) {
        mask |= OSAL_POLLIN | OSAL_POLLRDNORM; /* 可读取 */
    }

    aio_spin_unlock_irqrestore(&dev_ctx->spinlock, lock_flag);
    return mask;
}

static osal_fileops g_ai_fops = {
    .open = ai_open,
    .release = ai_close,
    .poll = ai_poll,
    .cmd_list = g_ai_ioctl_cmd_list,
    .cmd_cnt = sizeof(g_ai_ioctl_cmd_list) / sizeof(g_ai_ioctl_cmd_list[0]),
};

static td_s32 ai_ctx_init(ot_audio_dev audio_dev_id)
{
    td_u32 i;
    ai_chn_ctx *chn_ctx = TD_NULL;
    td_s32 ret;

    ai_check_dev_return(audio_dev_id);

    /* init DMA trans */
    ret = ai_dev_init(audio_dev_id);
    if (ret != TD_SUCCESS) {
        ai_warn_trace("failed to init ai_dev(%d).\n", audio_dev_id);
        return ret;
    }

    /* register all g_ai_umapd */
    for (i = (audio_dev_id * OT_AI_MAX_CHN_NUM); i < (td_u32)((audio_dev_id + 1) * OT_AI_MAX_CHN_NUM); i++) {
        chn_ctx = ai_get_chn_ctx(i);
        if (chn_ctx == TD_NULL) {
            ai_err_trace("ai_chn(%d,%d) ctx is null.\n", audio_dev_id, i - (audio_dev_id * OT_AI_MAX_CHN_NUM));
            return OT_ERR_AI_NOT_READY;
        }

        chn_ctx->dev_enable = TD_FALSE;
        /* 这段代码和ai_trans.c中的ai_enable_dev重复 */
        chn_ctx->aec_ao_dev = -1;
        chn_ctx->aec_ao_chn = -1;
    }

    return TD_SUCCESS;
}

static td_void ai_ctx_exit(ot_audio_dev audio_dev_id)
{
    /* if audio_dev_id >= OT_AI_DEV_MAX_NUM,return */
    if ((audio_dev_id < 0) || (audio_dev_id >= OT_AI_DEV_MAX_NUM)) {
        return;
    }

    /* release DMA trans */
    ai_dev_exit(audio_dev_id);
}

static td_s32 ai_init(void *p)
{
    td_s32 i, ret;
    bind_sender_info sender_info = { 0 };
    ot_unused(p);

    if (g_ai_state == AI_STATE_STARTED) {
        ai_info_trace("initialize again!\n");
        return TD_SUCCESS;
    }
    if (g_ai_state == AI_STATE_STOPING) {
        ai_err_trace("ai is busy now!\n");
        return OT_ERR_AI_BUSY;
    }

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        ret = ai_ctx_init(i);
        if (ret != TD_SUCCESS) {
            return ret;
        }
    }

    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_register_sender() == TD_FALSE)) {
        ai_err_trace("sys module may not be loaded.\n");
        return OT_ERR_AI_NOT_READY;
    }

    /* 向SYS模块注册发送端口 */
    sender_info.mod_id = OT_ID_AI;
    sender_info.max_dev_cnt = OT_AI_DEV_MAX_NUM;
    sender_info.max_chn_cnt = OT_AI_MAX_CHN_NUM;
    sender_info.give_bind_call_back = TD_NULL;
    ret = call_sys_register_sender(&sender_info);
    if (ret != TD_SUCCESS) {
        ai_err_trace("failed to register sender with 0x%x!\n", ret);
        return OT_ERR_AI_NOT_READY;
    }

    g_ai_state = AI_STATE_STARTED;

    return TD_SUCCESS;
}

static td_void ai_exit(void)
{
    int i;

    if (g_ai_state == AI_STATE_STOPED) {
        return;
    }

    if ((ckfn_sys_entry() == TD_TRUE) && (ckfn_sys_unregister_sender() == TD_TRUE)) {
        call_sys_unregister_sender(OT_ID_AI);
    }

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        ai_ctx_exit(i);
    }

    g_ai_state = AI_STATE_STOPED;
}

static td_void ai_notify(mod_notice_id notice)
{
    td_s32 i;
    ot_unused(notice);

    g_ai_state = AI_STATE_STOPING;

    for (i = 0; i < OT_AI_MAX_CHN_NUM * OT_AI_DEV_MAX_NUM; i++) {
        if (osal_sem_down(&(ai_get_chn_ctx(i)->sem)) == TD_SUCCESS) {
            if (ai_get_chn_ctx(i)->chn_state == AIO_CHN_ENABLE) {
                osal_wait_wakeup(&(ai_get_chn_ctx(i)->user_wait));
                osal_wait_wakeup(&(ai_get_chn_ctx(i)->aie_wait));
                osal_wait_wakeup(&(ai_get_chn_ctx(i)->raw_wait));
            }
            osal_sem_up(&(ai_get_chn_ctx(i)->sem));
        }
    }
    return;
}

static td_void ai_query_state(mod_state *state)
{
    if (osal_atomic_read(&g_user_ref) == 0) {
        *state = MOD_STATE_FREE;
    } else {
        *state = MOD_STATE_BUSY;
    }
    return;
}

static td_s32 ai_disable_dev_with_force_exit(ot_audio_dev audio_dev_id)
{
    td_bool force_exit = TD_TRUE;
    return ai_disable_dev(audio_dev_id, force_exit);
}

static ai_export_func g_export_funcs = {
    .pfn_trans_init = ai_dev_init,
    .pfn_trans_begin = ai_enable_dev,
    .pfn_trans_stop = ai_disable_dev_with_force_exit,
    .pfn_trans_release = ai_dev_exit,

#ifdef CONFIG_OT_AUDIO_ALSA_SUPPORT
    /* alsa */
    .pfn_ai_set_alsa_dma_attr = ai_set_alsa_dma_attr,
    .pfn_ai_set_dev_attr = ai_set_dev_attr,
    .pfn_ai_set_dma_ext_isr = ai_drv_set_dma_ext_isr,
    .pfn_ai_reset_dma_ext_isr = ai_drv_reset_dma_ext_isr,
#else
    .pfn_ai_set_alsa_dma_attr = TD_NULL,
    .pfn_ai_set_dev_attr = TD_NULL,
    .pfn_ai_set_dma_ext_isr = TD_NULL,
    .pfn_ai_reset_dma_ext_isr = TD_NULL,
#endif
};

static td_u32 ai_get_ver_magic(td_void)
{
    return VERSION_MAGIC;
}

#ifdef CONFIG_OT_AUDIO_ONLY_DRIVER_SUPPORT
/* 只支持驱动的情况下无须受base模块控制init和exit，直接返回 */
static td_s32 ai_init_empty(void *p)
{
    return TD_SUCCESS;
}

static td_void ai_exit_empty(void)
{
    return;
}

static umap_module g_ai_module = {
    .mod_id = OT_ID_AI,
    .mod_name = "ai",

    .pfn_init = ai_init_empty,
    .pfn_exit = ai_exit_empty,
    .pfn_query_state = ai_query_state,
    .pfn_notify = ai_notify,
    .pfn_ver_checker = ai_get_ver_magic,

    .export_funcs = &g_export_funcs,
    .data = TD_NULL,
};
#else
/* 正常情况 */
static umap_module g_ai_module = {
    .mod_id = OT_ID_AI,
    .mod_name = "ai",

    .pfn_init = ai_init,
    .pfn_exit = ai_exit,
    .pfn_query_state = ai_query_state,
    .pfn_notify = ai_notify,
    .pfn_ver_checker = ai_get_ver_magic,

    .export_funcs = &g_export_funcs,
    .data = TD_NULL,
};
#endif

static td_s32 ai_init_umap_dev(td_void)
{
   /* init g_ai_umapd */
    g_ai_umapd = osal_dev_create(UMAP_DEVNAME_AI_BASE);
    if (g_ai_umapd == TD_NULL) {
        ai_err_trace("failed to create ai_dev.\n");
        return TD_FAILURE;
    }
    g_ai_umapd->fops = &g_ai_fops;
    g_ai_umapd->minor = UMAP_AI_MINOR_BASE;

    if (osal_dev_register(g_ai_umapd) != TD_SUCCESS) {
        ai_err_trace("failed to register ai_dev.\n");
        osal_dev_destroy(g_ai_umapd);
        g_ai_umapd = TD_NULL;
        return TD_FAILURE;
    }

    if (cmpi_register_module(&g_ai_module)) {
        ai_err_trace("failed to register ai module.\n");
        osal_dev_unregister(g_ai_umapd);
        osal_dev_destroy(g_ai_umapd);
        g_ai_umapd = TD_NULL;
        return TD_FAILURE;
    }

#ifdef CONFIG_OT_AUDIO_ONLY_DRIVER_SUPPORT
    /* 只支持驱动的情况下需要模块自己调用init，之前是在注册模块时base调用的 */
    if (ai_init(TD_NULL) != TD_SUCCESS) {
        cmpi_unregister_module(OT_ID_AI);
        osal_dev_unregister(g_ai_umapd);
        osal_dev_destroy(g_ai_umapd);
        g_ai_umapd = TD_NULL;
        return TD_FAILURE;
    }
#endif

    return TD_SUCCESS;
}


int ai_module_init(void)
{
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_proc_entry *sub_proc = TD_NULL;
#endif

    td_s32 ret;

    ret = ai_drv_check_aio_export_func();
    if (ret != TD_SUCCESS) {
        return ret;
    }

    ai_drv_open_clock();

    /* create proc interface */
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    sub_proc = osal_create_proc_entry(PROC_ENTRY_AI, TD_NULL);
    if (sub_proc == TD_NULL) {
        ai_info_trace("failed to create ai proc.\n");
        return TD_FAILURE;
    }
    sub_proc->read = ai_proc_show;
#endif

    /* init g_ai_umapd */
    ret = ai_init_umap_dev();
    if (ret != TD_SUCCESS) {
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_AI, TD_NULL);
#endif
        return TD_FAILURE;
    }

    ai_drv_close_clock();

    osal_atomic_set(&g_user_ref, 0);
    osal_printk("load ai.ko ....OK!\n");

    return TD_SUCCESS;
}

void ai_module_exit(void)
{
    cmpi_unregister_module(OT_ID_AI);

    if (g_ai_umapd != TD_NULL) {
        osal_dev_unregister(g_ai_umapd);
        osal_dev_destroy(g_ai_umapd);
        g_ai_umapd = TD_NULL;
    }
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(PROC_ENTRY_AI, TD_NULL);
#endif

    osal_printk("unload ai.ko ....OK!\n");
    return;
}
