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

#include "aenc.h"

#include "ot_osal.h"
#include "securec.h"

#include "ot_common.h"
#include "ot_debug.h"
#include "dev_ext.h"
#include "mm_ext.h"
#include "mod_ext.h"
#include "proc_ext.h"
#include "ot_math.h"
#include "mkp_aenc.h"
#include "aio_pub.h"
#include "mkp_sys.h"
#include "audio_fb.h"
#include "sys_ext.h"
#include "proc_ext.h"
#include "ab_ext.h"
#include "aenc_drv.h"
#include "voie.h"
#include "mmz.h"
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
#include "aenc_proc.h"
#endif

#ifdef CONFIG_OT_AUDIO_ONLY_DRIVER_SUPPORT
/* 只支持驱动的情况下无须开放ioctl，直接返回 */
#define aenc_check_ioctl_return() \
    do { \
        return OT_ERR_AENC_NOT_PERM; \
    } while (0)
#else
#define aenc_check_ioctl_return()
#endif

static osal_atomic g_aenc_user_ref = { 0 };
static td_u32 g_aenc_state = AENC_STATE_STOPPED;

static osal_dev *g_aenc_umap_dev = TD_NULL;
static osal_wait g_wait_user_frm; /* wait_queue for user mode frame to release */

static aenc_chn_ctx g_aenc_chn[OT_AENC_MAX_CHN_NUM];

aenc_chn_ctx *aenc_get_chn_ctx(td_s32 chn_id)
{
    return &g_aenc_chn[chn_id];
}

#ifndef VOIE_SUPPORT
inline td_s32 voie_get_type(const ot_aenc_chn_attr *chn_attr, voie_code_type *voie_type)
{
    ot_unused(chn_attr);
    ot_unused(voie_type);
    return 0;
}
#endif

static td_s32 check_mmz_phy_addr(td_u64 phy_addr, td_ulong addr_len)
{
    if (ot_mmz_check_phys_addr(phy_addr, addr_len)) {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_s32 aenc_strm_buf_remap(ot_aenc_chn ae_chn, const aenc_cb_info *buf_info,
    valg_crcl_buf **ref_cb, td_void **virt_base)
{
    *ref_cb = cmpi_remap_nocache((td_phys_addr_t)buf_info->cb_phy, buf_info->strm_offset);
    if (*ref_cb == TD_NULL) {
        aenc_err_trace("failed to remap cb for ae_chn(%d).\n", ae_chn);
        return OT_ERR_AENC_NO_MEM;
    }

    *virt_base = cmpi_remap_nocache((td_phys_addr_t)(buf_info->cb_phy + buf_info->strm_offset),
        buf_info->cb_all_pack_len);
    if (*virt_base == TD_NULL) {
        cmpi_unmap(*ref_cb);
        aenc_err_trace("failed to remap strm for ae_chn(%d).\n", ae_chn);
        return OT_ERR_AENC_NO_MEM;
    }

    return TD_SUCCESS;
}

static td_s32 aenc_strm_buf_init(ot_aenc_chn ae_chn, const aenc_cb_info *buf_info)
{
    td_s32 ret;
    aenc_chn_ctx *aenc_chn = TD_NULL;
    valg_crcl_buf *ref_cb = TD_NULL;
    td_void *virt_base = TD_NULL;
    unsigned long u_chn_lock_flag;
    td_u64 buf_len_max = 0;

    aenc_check_null_ptr_return(buf_info);

    aenc_check_chn_return(ae_chn);
    aenc_chn = &g_aenc_chn[ae_chn];

    if (osal_sem_down(&aenc_chn->sem)) {
        return -ERESTARTSYS;
    }

    buf_len_max = (td_u64)buf_info->strm_offset + buf_info->cb_all_pack_len;
    if (buf_len_max > 0xffff0000) {
        osal_sem_up(&aenc_chn->sem);
        aenc_err_trace("invalid buf_len(%lld).\n", buf_len_max);
        return OT_ERR_AENC_NO_MEM;
    }

    if (check_mmz_phy_addr(buf_info->cb_phy, (td_ulong)buf_len_max) != TD_SUCCESS) {
        osal_sem_up(&aenc_chn->sem);
        aenc_err_trace("invalid cb_phy(0x%llx) or addr_len(%lld).\n", buf_info->cb_phy, buf_len_max);
        return OT_ERR_AENC_NO_MEM;
    }

    /* 统一映射为cached方式，方便退出时注销cache */
    ret = aenc_strm_buf_remap(ae_chn, buf_info, &ref_cb, &virt_base);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&aenc_chn->sem);
        return ret;
    }

    /* 初始化共享缓存 */
    ret = valg_cb_init(&aenc_chn->strm_buf, virt_base, buf_info->cb_all_pack_len, buf_info->cb_pack_len);
    if (ret != TD_SUCCESS) {
        cmpi_unmap(ref_cb);
        cmpi_unmap(virt_base);
        osal_sem_up(&aenc_chn->sem);
        aenc_err_trace("ae_chn(%d) valg_cb_init fail with 0x%x.\n", ae_chn, ret);
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }

    /* 设置码流BUF的物理内存地址 */
    valg_cb_set_phy_base(&aenc_chn->strm_buf, buf_info->cb_phy + buf_info->strm_offset);

    aenc_chn->cb_ctl_vir = (td_u8 *)ref_cb;
    aenc_chn->cb_base_vir = (td_u8 *)virt_base;
    aenc_chn->cb_pack_len = buf_info->cb_pack_len;
    aenc_chn->offset = buf_info->strm_offset;

    aenc_spin_lock_irqsave(&aenc_chn->spin_lock, u_chn_lock_flag);
    aenc_chn->buf_init = TD_TRUE;
    aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, u_chn_lock_flag);

    osal_sem_up(&aenc_chn->sem);
    return TD_SUCCESS;
}

static td_s32 aenc_strm_buf_exit(ot_aenc_chn ae_chn)
{
    aenc_chn_ctx *aenc_chn = TD_NULL;
    unsigned long u_chn_lock_flag;

    aenc_check_chn_return(ae_chn);

    aenc_chn = &g_aenc_chn[ae_chn];

    if (osal_sem_down(&aenc_chn->sem)) {
        return -ERESTARTSYS;
    }
    aenc_spin_lock_irqsave(&aenc_chn->spin_lock, u_chn_lock_flag);

    if (aenc_chn->buf_init == TD_FALSE) {
        aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, u_chn_lock_flag);
        osal_sem_up(&aenc_chn->sem);
        return TD_SUCCESS;
    }

    aenc_chn->buf_init = TD_FALSE; /* 先置标志，再unmap */
    aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, u_chn_lock_flag);

    cmpi_unmap(aenc_chn->cb_ctl_vir);
    cmpi_unmap(aenc_chn->cb_base_vir);

    osal_sem_up(&aenc_chn->sem);
    return TD_SUCCESS;
}

static td_s32 aenc_get_stream_wait_condition_call_back(const td_void *param)
{
    aenc_chn_ctx *aenc_chn = (aenc_chn_ctx *)param;

    return (td_s32)((aenc_chn->created != TD_TRUE) || (valg_cb_get_data_len(&aenc_chn->strm_buf) > 0) ||
                    (g_aenc_state != AENC_STATE_STARTED));
}

static td_s32 aenc_get_frame_wait_condition_call_back(const td_void *param)
{
    aenc_chn_ctx *aenc_chn = (aenc_chn_ctx *)param;
    td_s32 condition;

    condition = (td_s32)((aenc_chn->created != TD_TRUE) || (g_aenc_state != AENC_STATE_STARTED) ||
        ((audio_fb_query_busy_num(&aenc_chn->ai_frm_buf) != 0) &&
        (aenc_chn->voie_code_type == VOIE_CODE_TYPE_NONE)));

    return condition;
}

static td_s32 aenc_get_stream_wait_condition(ot_aenc_chn ae_chn, td_s32 milli_sec)
{
    td_s32 ret;
    aenc_chn_ctx *aenc_chn = TD_NULL;
    aenc_chn = &g_aenc_chn[ae_chn];

    if (milli_sec == 0) {
        return OT_ERR_AENC_BUF_EMPTY;
    } else if (milli_sec == -1) {
        if (osal_wait_interruptible(&aenc_chn->strm_wait, aenc_get_stream_wait_condition_call_back,
            (td_void *)aenc_chn)) {
            aenc_warn_trace("failed to wait ae_chn(%d) stream.\n", ae_chn);
            return -ERESTARTSYS;
        }
    } else {
        ret = osal_wait_timeout_interruptible(&aenc_chn->strm_wait,
            aenc_get_stream_wait_condition_call_back, (td_void *)aenc_chn, milli_sec);
        if (ret == 0) {
            aenc_err_trace("ae_chn(%d) stream buf is empty and timeout.\n", ae_chn);
            return OT_ERR_AENC_BUF_EMPTY;
        } else if (ret < 0) {
            return -ERESTARTSYS;
        }
    }

    return TD_SUCCESS;
}

static td_s32 aenc_set_stream_info(ot_aenc_chn ae_chn, ot_audio_stream *strm)
{
    aenc_stream_header *strm_header = TD_NULL;
    valg_cb_rdinfo rd_info;
    aenc_chn_ctx *aenc_chn = TD_NULL;
    aenc_chn = &g_aenc_chn[ae_chn];

    /* 有数据时，首先读取数据头 */
    strm_header = (aenc_stream_header *)valg_cb_get_rd_head(&aenc_chn->strm_buf);

    /* 读取数据 */
    if (valg_cb_read(&aenc_chn->strm_buf, aenc_chn->cb_pack_len, &rd_info)) {
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }

    /* 检查读取数据信息，地址和长度不能为0，且不应该有CB折回情况出现 */
    if ((rd_info.len[0] == 0) || (rd_info.phy_addr[0] == 0) || (rd_info.len[1] != 0)) {
        aenc_err_trace("invalid ae_chn(%d) rd_info. len[0] or phy_addr[0] is 0, or len[1] is not 0.\n", ae_chn);
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }

    /* 码流信息赋值 */
    strm->phys_addr = (td_phys_addr_t)(rd_info.phy_addr[0] + sizeof(aenc_stream_header));
    strm->stream = TD_NULL;
    strm->len = strm_header->len;
    strm->seq = strm_header->seq;
    strm->time_stamp = strm_header->time_stamp;

    return TD_SUCCESS;
}

static td_s32 aenc_get_stream(ot_aenc_chn ae_chn, ot_audio_stream *strm, td_s32 milli_sec)
{
    aenc_chn_ctx *aenc_chn = TD_NULL;
    unsigned long lock_flag;
    td_s32 ret;

    aenc_check_null_ptr_return(strm);

    aenc_check_chn_return(ae_chn);
    aenc_chn = &g_aenc_chn[ae_chn];
    aenc_check_cb_null_ptr_return(aenc_chn->strm_buf);

    if (osal_sem_down(&aenc_chn->sem)) {
        return -ERESTARTSYS;
    }

    aenc_spin_lock_irqsave(&aenc_chn->spin_lock, lock_flag);

    if ((aenc_chn->created == TD_FALSE) || (aenc_chn->buf_init == TD_FALSE)) {
        aenc_err_trace("ae_chn(%d) has not been created!\n", ae_chn);
        ret = OT_ERR_AENC_UNEXIST;
        goto err;
    }

    /* 查询共享缓存中是否有可读数据 */
    while (valg_cb_get_data_len(&aenc_chn->strm_buf) == 0) {
        aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
        osal_sem_up(&aenc_chn->sem);

        /* 等待码流数据可读 */
        ret = aenc_get_stream_wait_condition(ae_chn, milli_sec);
        if (ret != TD_SUCCESS) {
            return ret;
        }

        if (osal_sem_down(&aenc_chn->sem)) {
            return -ERESTARTSYS;
        }

        if (g_aenc_state != AENC_STATE_STARTED) {
            osal_sem_up(&aenc_chn->sem);
            return OT_ERR_AENC_NOT_READY;
        }

        aenc_spin_lock_irqsave(&aenc_chn->spin_lock, lock_flag);

        if ((aenc_chn->created == TD_FALSE) || (aenc_chn->buf_init == TD_FALSE)) {
            aenc_err_trace("ae_chn(%d) has been destroyed!\n", ae_chn);
            ret = OT_ERR_AENC_UNEXIST;
            goto err;
        }
    }

    /* 读取数据并对码流信息赋值 */
    ret = aenc_set_stream_info(ae_chn, strm);
    if (ret != TD_SUCCESS) {
        goto err;
    }

    aenc_chn->send_dbg.get_strm++;
    ret = TD_SUCCESS;

err:
    aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
    osal_sem_up(&aenc_chn->sem);
    return ret;
}

static td_s32 aenc_put_stream(ot_aenc_chn ae_chn, const ot_audio_stream *strm)
{
    aenc_chn_ctx *aenc_chn = TD_NULL;
    unsigned long lock_flag;

    aenc_check_null_ptr_return(strm);

    aenc_check_chn_return(ae_chn);
    aenc_chn = &g_aenc_chn[ae_chn];
    aenc_check_cb_null_ptr_return(aenc_chn->strm_buf);

    if (osal_sem_down(&aenc_chn->sem)) {
        return -ERESTARTSYS;
    }
    aenc_spin_lock_irqsave(&aenc_chn->spin_lock, lock_flag);

    if (aenc_chn->buf_init != TD_TRUE) {
        aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
        osal_sem_up(&aenc_chn->sem);
        aenc_err_trace("ae_chn(%d) has not been created!\n", ae_chn);
        return OT_ERR_AENC_UNEXIST;
    }

    /* 对用户传入码流信息作检测：要求strm指向的地址必须落在CB的范围内，并且长度不能超出cb_pack_len */
    if ((strm->phys_addr < aenc_chn->strm_buf.phy_base) ||
        (strm->phys_addr > (aenc_chn->strm_buf.phy_base + aenc_chn->strm_buf.buf_len))) {
        aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
        osal_sem_up(&aenc_chn->sem);
        aenc_err_trace("illegal stream's phys_addr(0x%llx) for ae_chn(%d).\n",
            (td_u64)strm->phys_addr, ae_chn);
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }
    if ((strm->len > aenc_chn->cb_pack_len) || (strm->len == 0)) {
        aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
        osal_sem_up(&aenc_chn->sem);
        aenc_err_trace("ae_chn(%d) stream's len(%d) should be in (0,%d].\n",
            ae_chn, strm->len, aenc_chn->cb_pack_len);
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }

    if (valg_cb_update_rp(&aenc_chn->strm_buf, aenc_chn->cb_pack_len)) {
        aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
        osal_sem_up(&aenc_chn->sem);
        return OT_ERR_AENC_NOT_PERM;
    }

    aenc_chn->send_dbg.rls_strm++;

    aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
    osal_sem_up(&aenc_chn->sem);
    return TD_SUCCESS;
}

td_s32 aenc_wakeup_get_stream(ot_aenc_chn ae_chn)
{
    aenc_chn_ctx *aenc_chn = TD_NULL;

    aenc_check_chn_return(ae_chn);
    aenc_chn = &g_aenc_chn[ae_chn];
    aenc_check_cb_null_ptr_return(aenc_chn->strm_buf);

    /*
     * 三处需要唤醒等待队列:
     * 1、用户态编码成功，通过ioctl唤醒；
     * 用户态通过pthread_mutex_lock(&aenc_chn->lock);确保了调用此函数时，destroy函数互斥
     * 2、voie编码完成中断
     * 中断通过aenc_spin_lock_irqsave(&aenc_chn->spin_lock, u_chn_lock_flag);确保了通道处于已经创建；
     * 3、销毁通道前
     * 在销毁前调用；
     * 以上三种运行上下文，均可确保:
     * 1、通道处于创建状态；
     * 2、通道的锁处于保护状态；
     */
    aenc_chn->cb_cur_len = valg_cb_get_data_len(&aenc_chn->strm_buf);
    if (aenc_chn->cb_cur_len > 0) {
        osal_wait_wakeup(&aenc_chn->strm_wait);
    }

    return TD_SUCCESS;
}

static td_s32 aenc_add_ab(const audio_frame_combine *audio_frm_info, td_u32 uid)
{
    td_s32 i, chn_per_frm, ret;
    chn_per_frm = aio_chn_num_per_frm(audio_frm_info->frm.snd_mode);

    for (i = 0; i < chn_per_frm; i++) {
        ret = call_ab_user_add(audio_frm_info->frm.pool_id[i], audio_frm_info->frm.phys_addr[i], uid);
        if (ret != TD_SUCCESS) {
            aenc_err_trace("call_ab_user_add fail with 0x%x.\n", ret);
        }
        if (audio_frm_info->ref_frm.valid == TD_TRUE) {
            ret = call_ab_user_add(audio_frm_info->ref_frm.ref_frame.pool_id[i],
                audio_frm_info->ref_frm.ref_frame.phys_addr[i], uid);
            if (ret != TD_SUCCESS) {
                aenc_err_trace("call_ab_user_add fail with 0x%x.\n", ret);
            }
        }
    }

    return TD_SUCCESS;
}

td_s32 aenc_sub_ab(const audio_frame_combine *audio_frm, td_u32 uid)
{
    td_s32 i, chn_per_frm, ret;
    chn_per_frm = aio_chn_num_per_frm(audio_frm->frm.snd_mode);

    for (i = 0; i < chn_per_frm; i++) {
        ret = call_ab_user_sub(audio_frm->frm.pool_id[i], audio_frm->frm.phys_addr[i], uid);
        if (ret != TD_SUCCESS) {
            aenc_err_trace("call_ab_user_sub fail with 0x%x.\n", ret);
        }
        if (audio_frm->ref_frm.valid == TD_TRUE) {
            ret = call_ab_user_sub(audio_frm->ref_frm.ref_frame.pool_id[i],
                audio_frm->ref_frm.ref_frame.phys_addr[i], uid);
            if (ret != TD_SUCCESS) {
                aenc_err_trace("call_ab_user_sub fail with 0x%x.\n", ret);
            }
        }
    }

    return TD_SUCCESS;
}

static td_s32 aenc_chn_buf_init(ot_aenc_chn ae_chn, const ot_aenc_chn_attr *chn_attr)
{
    td_s32 ret;
    aenc_chn_ctx *aenc_chn = TD_NULL;
    aenc_chn = &g_aenc_chn[ae_chn];

    ret = audio_fb_init(chn_attr->buf_size, &aenc_chn->ai_frm_buf);
    if (ret != TD_SUCCESS) {
        return OT_ERR_AENC_NO_MEM;
    }

    if ((aenc_chn->voie_code_type != VOIE_CODE_TYPE_NONE) &&
        (aenc_chn->voie_code_type != VOIE_CODE_TYPE_BUTT)) {
        /* 初始化user_frm_list以保存用户态发送下来的帧 */
        ret = audio_fb_init(AENC_USER_FRM_MAXCNT, &aenc_chn->user_frm_buf);
        if (ret != TD_SUCCESS) {
            audio_fb_release(&aenc_chn->ai_frm_buf);
            return OT_ERR_AENC_NO_MEM;
        }
        if (aenc_is_support_voie()) {
#ifdef VOIE_SUPPORT
            ret = voie_open();
            if (ret != TD_SUCCESS) {
                audio_fb_release(&aenc_chn->user_frm_buf);
                audio_fb_release(&aenc_chn->ai_frm_buf);
                return ret;
            }
#endif
        }
    }

    return TD_SUCCESS;
}

static td_void aenc_frame_buf_put_free(audio_frame_buf *frm_buf)
{
    td_s32 ret;
    td_u32 busy_num, i;
    audio_buf_blk *node = TD_NULL;

    busy_num = audio_fb_query_busy_num(frm_buf);
    for (i = 0; i < busy_num; i++) {
        node = audio_fb_get_busy(frm_buf);
        if (node == TD_NULL) {
            aenc_err_trace("frame node is null.\n");
            continue;
        }

        ret = aenc_sub_ab(&node->audio_frm, OT_AB_UID_AENC);
        if (ret != TD_SUCCESS) {
            aenc_err_trace("aenc_sub_ab fail with 0x%x.\n", ret);
        }
        audio_fb_put_free(frm_buf, node);
    }
}

static td_void aenc_chn_buf_exit(ot_aenc_chn ae_chn)
{
    aenc_chn_ctx *aenc_chn = TD_NULL;
    audio_frame_buf *buf = TD_NULL;
    td_void *buf_vir_addr_tmp = TD_NULL;
    unsigned long lock_flag;

    aenc_chn = &g_aenc_chn[ae_chn];

    if ((aenc_chn->voie_code_type != VOIE_CODE_TYPE_NONE) &&
        (aenc_chn->voie_code_type != VOIE_CODE_TYPE_BUTT)) {
        if (aenc_is_support_voie()) {
#ifdef VOIE_SUPPORT
            voie_close(ae_chn);
#endif
        }

        aenc_spin_lock_irqsave(&aenc_chn->spin_lock, lock_flag);

        /* 销毁user_frm_buf */
        buf = &(aenc_chn->user_frm_buf);
        aenc_frame_buf_put_free(buf);

        /*
         * spin lock中不允许直接调用vfree，所以不能直接调用audio_fb_release。
         * 这里先将地址置为空，然后在spin unlock之后再进行vfree。
         */
        if (buf->buf_vir_addr != TD_NULL) {
            buf_vir_addr_tmp = buf->buf_vir_addr;
            buf->buf_vir_addr = TD_NULL;
        }

        aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
        if (buf_vir_addr_tmp != TD_NULL) {
            osal_vfree(buf_vir_addr_tmp);
            buf_vir_addr_tmp = TD_NULL;
        }
    }

    aenc_spin_lock_irqsave(&aenc_chn->spin_lock, lock_flag);

    /* 销毁ai_frm_buf */
    buf = &(aenc_chn->ai_frm_buf);
    aenc_frame_buf_put_free(&(aenc_chn->ai_frm_buf));

    /*
     * spin lock中不允许直接调用vfree，所以不能直接调用audio_fb_release。
     * 这里先将地址置为空，然后在spin unlock之后再进行vfree。
     */
    if (buf->buf_vir_addr != TD_NULL) {
        buf_vir_addr_tmp = buf->buf_vir_addr;
        buf->buf_vir_addr = TD_NULL;
    }

    aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
    if (buf_vir_addr_tmp != TD_NULL) {
        osal_vfree(buf_vir_addr_tmp);
        buf_vir_addr_tmp = TD_NULL;
    }
}

static td_s32 aenc_create_chn(ot_aenc_chn ae_chn, const ot_aenc_chn_attr *chn_attr)
{
    td_s32 ret;
    aenc_chn_ctx *aenc_chn = TD_NULL;
    unsigned long lock_flag;

    aenc_check_null_ptr_return(chn_attr);

    aenc_check_chn_return(ae_chn);
    aenc_chn = &g_aenc_chn[ae_chn];

    if (osal_sem_down(&aenc_chn->sem)) {
        return -ERESTARTSYS;
    }

    if (aenc_chn->created == TD_TRUE) {
        osal_sem_up(&aenc_chn->sem);
        return TD_SUCCESS;
    }

    ret = memcpy_s(&aenc_chn->chn_attr, sizeof(aenc_chn->chn_attr), chn_attr, sizeof(*chn_attr));
    if (ret != EOK) {
        aenc_err_trace("ae_chn(%d) chn_attr memcpy_s fail with 0x%x.\n", ae_chn, ret);
        osal_sem_up(&aenc_chn->sem);
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }

    ret = voie_get_type(chn_attr, &aenc_chn->voie_code_type);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&aenc_chn->sem);
        return ret;
    }

    /* buf_size等于1时，会导致获取不到空闲buf,因使用一个buf作为预留空间 */
    if ((chn_attr->buf_size < 2) || (chn_attr->buf_size > OT_MAX_AUDIO_FRAME_NUM)) { /* 2: min size */
        aenc_err_trace("invalid buf_size(%d) for ae_chn(%d).\n", chn_attr->buf_size, ae_chn);
        osal_sem_up(&aenc_chn->sem);
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }

    /* 创建frmae buf和VOIE专用的buf */
    ret = aenc_chn_buf_init(ae_chn, chn_attr);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&aenc_chn->sem);
        return ret;
    }

    /* 初始化调试信息 */
    (td_void)memset_s(&aenc_chn->send_dbg, sizeof(aenc_send_frm_dbg), 0, sizeof(aenc_send_frm_dbg));

    aenc_chn->send_dbg.g726_rate = OT_G726_BUTT;
    aenc_chn->send_dbg.adpcm_type = OT_ADPCM_TYPE_BUTT;
    aenc_chn->has_frm_in_user_mode = TD_FALSE;
    aenc_chn->usr_que_lost = 0;
    aenc_chn->mute = TD_FALSE;

    aenc_spin_lock_irqsave(&aenc_chn->spin_lock, lock_flag);
    aenc_chn->created = TD_TRUE;
    aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);

    osal_sem_up(&aenc_chn->sem);

    return TD_SUCCESS;
}

static td_s32 aenc_destroy_chn(ot_aenc_chn ae_chn)
{
    aenc_chn_ctx *aenc_chn = TD_NULL;
    unsigned long lock_flag;
    aenc_check_chn_return(ae_chn);
    aenc_chn = &g_aenc_chn[ae_chn];

    if (osal_sem_down(&aenc_chn->sem)) {
        return -ERESTARTSYS;
    }

    if (aenc_chn->created != TD_TRUE) {
        osal_sem_up(&aenc_chn->sem);
        return TD_SUCCESS;
    }

    /* 由于VOIE中断也会访问created标志，所以要用自旋锁进行保护 */
    aenc_spin_lock_irqsave(&aenc_chn->spin_lock, lock_flag);
    aenc_chn->created = TD_FALSE;
    aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);

    osal_wait_wakeup(&aenc_chn->ai_frm_wait);
    osal_wait_wakeup(&aenc_chn->strm_wait);

    /* 销毁buf */
    aenc_chn_buf_exit(ae_chn);

    osal_sem_up(&aenc_chn->sem);
    return TD_SUCCESS;
}

static td_void aenc_put_ai_frm_to_buf(ot_aenc_chn ae_chn, const audio_frame_combine *audio_frm)
{
    td_s32 ret;
    td_u32 depth, busy_num, i;
    aenc_chn_ctx *aenc_chn = &g_aenc_chn[ae_chn];
    audio_frame_buf *buf = TD_NULL;
    audio_buf_blk *node = TD_NULL;

    depth = aenc_chn->chn_attr.buf_size;
    buf = &aenc_chn->ai_frm_buf;
    busy_num = audio_fb_query_busy_num(buf);

    /*
     *  如果freelist不为空，从freelist队头获取一个节点挂到busylist队尾
     *  如果busy_num>=depth，先从busylist摘busy_num-depth个节点到freelist，
     *  再判断depth是否为0，否则从busylist队头摘一个节点到队尾
     */
    if (audio_fb_query_free_num(buf) != 0) {
        node = audio_fb_get_free(buf);
        if (node == TD_NULL) {
            aenc_err_trace("ae_chn(%d) fb node is null.\n", ae_chn);
            return;
        }

        ret = memcpy_s(&node->audio_frm, sizeof(node->audio_frm), audio_frm, sizeof(*audio_frm));
        if (ret != EOK) {
            aenc_warn_trace("ae_chn(%d) frm memcpy_s fail with 0x%x.\n", ae_chn, ret);
            return;
        }

        audio_fb_put_busy(buf, node);
        aenc_add_ab(audio_frm, OT_AB_UID_AENC);
    } else if (busy_num >= depth) {
        for (i = 0; i < (busy_num - depth); i++) {
            node = audio_fb_get_busy(buf);
            if (node == TD_NULL) {
                aenc_err_trace("ae_chn(%d) fb node is null.\n", ae_chn);
                continue;
            }

            aenc_sub_ab(&node->audio_frm, OT_AB_UID_AENC);

            audio_fb_put_free(buf, node);
        }
        if (depth != 0) {
            node = audio_fb_get_busy(buf);
            if (node == TD_NULL) {
                aenc_err_trace("ae_chn(%d) fb node is null.\n", ae_chn);
                return;
            }

            aenc_sub_ab(&node->audio_frm, OT_AB_UID_AENC);

            ret = memcpy_s(&node->audio_frm, sizeof(node->audio_frm), audio_frm, sizeof(*audio_frm));
            if (ret != EOK) {
                aenc_warn_trace("ae_chn(%d) frm memcpy_s fail with 0x%x.\n", ae_chn, ret);
                return;
            }

            audio_fb_put_busy(buf, node);
            aenc_add_ab(audio_frm, OT_AB_UID_AENC);

            aenc_chn->usr_que_lost++;
        }
    }
}

static td_s32 aenc_receive_frm(td_s32 dev_id, td_s32 chn_id, td_bool block,
    mpp_data_type data_type, td_void *data)
{
    ot_aenc_chn ae_chn;
    aenc_chn_ctx *aenc_chn = TD_NULL;
    audio_frame_combine *audio_frm = TD_NULL;
    unsigned long lock_flag;
    td_u32 scr_point_num_per_frame;

    ot_unused(dev_id);
    ot_unused(block);

    /* 解析SYS_BIND传递来的参数 */
    aenc_check_null_ptr_return(data);
    if (data_type != MPP_DATA_AUDIO_FRAME) {
        aenc_err_trace("data_type(%d) is not audio frame!\n", data_type);
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }

    audio_frm = (audio_frame_combine *)data;
    ae_chn = (ot_aenc_chn)chn_id;
    aenc_check_chn_return(ae_chn);

    aenc_chn = &g_aenc_chn[ae_chn];
    if (aenc_chn->created != TD_TRUE) {
        osal_wait_wakeup(&aenc_chn->ai_frm_wait);
        aenc_warn_trace("ae_chn(%d) has not been created!\n", ae_chn);
        return OT_ERR_AENC_NOT_READY;
    }

    /* check point num for voie type */
    if (aenc_chn->voie_code_type != VOIE_CODE_TYPE_NONE) {
        td_u32 sample_per_bit = (audio_frm->frm.bit_width == OT_AUDIO_BIT_WIDTH_24) ? 4 : /* 4: bytes */
                                (audio_frm->frm.bit_width + 1);
        scr_point_num_per_frame = audio_frm->frm.len / sample_per_bit;

        if (scr_point_num_per_frame > OT_MAX_VOICE_POINT_NUM) {
            aenc_err_trace("points(%d) of frame is larger than %d for voie.\n",
                scr_point_num_per_frame, OT_MAX_VOICE_POINT_NUM);
            return OT_ERR_AENC_NOT_SUPPORT;
        }
    }
    aenc_spin_lock_irqsave(&aenc_chn->spin_lock, lock_flag);

    /* 写入ai_frm_buf */
    aenc_put_ai_frm_to_buf(ae_chn, audio_frm);

    /* 对于要做AEC或是非VOIE的编码的帧，则唤醒用户态获取音频帧的线程 */
    if (aenc_chn->voie_code_type == VOIE_CODE_TYPE_NONE) {
        /* 由于到用户态后，会在其他地方进行rcv_frm++，所以这里不用rcv_frm++ */
        osal_wait_wakeup(&aenc_chn->ai_frm_wait);
    } else {
        aenc_chn->send_dbg.rcv_frm++;
    }

    aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);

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
            aenc_err_trace("frame error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                frm_tmp->pool_id[i], (td_u64)frm_tmp->phys_addr[i]);
            return OT_ERR_AENC_NOT_PERM;
        }
    }

    if (audio_frm->ref_frm.valid == TD_FALSE) {
        return TD_SUCCESS;
    }

    frm_tmp = &audio_frm->ref_frm.ref_frame;
    chn_per_frm = aio_chn_num_per_frm(frm_tmp->snd_mode);
    for (i = 0; i < chn_per_frm; i++) {
        if (call_ab_is_pid_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
            aenc_err_trace("ref frame error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                frm_tmp->pool_id[i], (td_u64)frm_tmp->phys_addr[i]);
            return OT_ERR_AENC_NOT_PERM;
        }
    }

    return TD_SUCCESS;
}

static td_s32 aenc_check_get_frm(audio_frame_buf *buf)
{
    audio_buf_blk *node = TD_NULL;

     /*
     * 这里仅从busy队列查询node节点，用于校验pid，不从busy队列将node节点取出
     * 是为了防止恶意进程将busy队列中node取完，影响正常进程数据获取。
     */
    node = audio_fb_query_busy(buf);
    if (node == TD_NULL) {
        aenc_err_trace("busy list is empty.\n");
        return OT_ERR_AENC_BUF_EMPTY;
    }

    return frame_check_mem_share(&node->audio_frm);
}

static td_s32 aenc_get_frm_from_buf(audio_frame_buf *buf, audio_frame_combine *audio_frm)
{
    td_s32 ret;
    audio_buf_blk *node = TD_NULL;

    node = audio_fb_get_busy(buf);
    if (node == TD_NULL) {
        aenc_err_trace("busy list is empty.\n");
        return OT_ERR_AENC_BUF_EMPTY;
    }

    ret = memcpy_s(audio_frm, sizeof(*audio_frm), &node->audio_frm, sizeof(node->audio_frm));
    if (ret != EOK) {
        aenc_err_trace("audio_frm memcpy_s fail with 0x%x.\n", ret);
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }

    ret = aenc_add_ab(audio_frm, OT_AB_UID_USER);
    if (ret != TD_SUCCESS) {
        aenc_err_trace("aenc_add_ab fail with 0x%x.\n", ret);
    }
    ret = aenc_sub_ab(audio_frm, OT_AB_UID_AENC);
    if (ret != TD_SUCCESS) {
        aenc_err_trace("aenc_sub_ab fail with 0x%x.\n", ret);
    }

    audio_fb_put_free(buf, node);

    return TD_SUCCESS;
}

static td_s32 aenc_get_frame(ot_aenc_chn ae_chn, audio_frame_combine *audio_frm)
{
    aenc_chn_ctx *aenc_chn = TD_NULL;
    audio_frame_buf *buf = TD_NULL;
    unsigned long lock_flag;
    td_s32 ret;

    aenc_check_null_ptr_return(audio_frm);

    aenc_check_chn_return(ae_chn);
    aenc_chn = &g_aenc_chn[ae_chn];

    if (osal_sem_down(&aenc_chn->sem)) {
        return -ERESTARTSYS;
    }

    buf = &aenc_chn->ai_frm_buf;

    /*
     * 同时满足下面两个条件时需要等待：
     *  1）当通道使能时；
     *  2）队列为空，或者队列不为空但它属性VOIE编码类型且不需要做AEC
     */
    while ((aenc_chn->created == TD_TRUE) && ((audio_fb_query_busy_num(buf) == 0) ||
           ((audio_fb_query_busy_num(buf) != 0) && (aenc_chn->voie_code_type != VOIE_CODE_TYPE_NONE)))) {
        /* 等待时不能占有互斥锁 */
        osal_sem_up(&aenc_chn->sem);

        /*
         * 出现下面三种情况时则等待返回：
         *  1）当出现通道禁用时；
         *  2）通道BUF不为空且通道为非VOIE编码类型；
         *  3）通道BUF不为空且需要做AEC时
         */
        if (osal_wait_interruptible(&aenc_chn->ai_frm_wait, aenc_get_frame_wait_condition_call_back,
            (td_void *)aenc_chn)) {
            aenc_warn_trace("ae_chn(%d) get frame failed.\n", ae_chn);
            return -ERESTARTSYS;
        }

        if (osal_sem_down(&aenc_chn->sem)) {
            return -ERESTARTSYS;
        }

        if (g_aenc_state != AENC_STATE_STARTED) {
            osal_sem_up(&aenc_chn->sem);
            return OT_ERR_AENC_NOT_READY;
        }
    }

    /* 等待队列被唤醒后，检查是否是因为通道禁用而引起的唤醒 */
    if (aenc_chn->created != TD_TRUE) {
        osal_sem_up(&aenc_chn->sem);
        aenc_warn_trace("ae_chn(%d) is disabled!\n", ae_chn);
        return OT_ERR_AENC_NOT_READY;
    }

    /* 用户获取音频帧需要检查pid合法性 */
    ret = aenc_check_get_frm(buf);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&aenc_chn->sem);
        return ret;
    }

    aenc_spin_lock_irqsave(&aenc_chn->spin_lock, lock_flag);

    ret = aenc_get_frm_from_buf(buf, audio_frm);
    if (ret != TD_SUCCESS) {
        aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
        osal_sem_up(&aenc_chn->sem);
        return ret;
    }

    aenc_chn->has_frm_in_user_mode = TD_TRUE;

    aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);

    osal_sem_up(&aenc_chn->sem);

    return TD_SUCCESS;
}

static td_s32 aenc_check_release_frame(const ot_aenc_chn ae_chn, const audio_frame_combine *audio_frm)
{
    td_s32 i;
    td_s32 chn_per_frm = aio_chn_num_per_frm(audio_frm->frm.snd_mode);
    const ot_audio_frame *frm_tmp = TD_NULL;

    if (audio_frm->frm.len > (OT_MAX_AUDIO_POINT_BYTES * OT_MAX_AUDIO_POINT_NUM)) {
        aenc_err_trace("frm len(%d) is too long, it should be no more than %d.\n", audio_frm->frm.len,
                       OT_MAX_AUDIO_POINT_BYTES * OT_MAX_AUDIO_POINT_NUM);
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }

    for (i = 0; i < chn_per_frm; i++) {
        /* 此处不检查通道是否DISABLE，以防止用户disable_chn后释放frame的情况 */
        frm_tmp = &audio_frm->frm;
        if (call_ab_is_blk_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
            aenc_err_trace("ae_chn(%d) invalid frm addr(0x%llx).\n",
                           ae_chn, (td_u64)frm_tmp->phys_addr[i]);
            return OT_ERR_AENC_ILLEGAL_PARAM;
        }

        if (call_ab_is_pid_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
            aenc_err_trace("frm error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                           frm_tmp->pool_id[i], (td_u64)frm_tmp->phys_addr[i]);
            return OT_ERR_AENC_ILLEGAL_PARAM;
        }

        if (audio_frm->ref_frm.valid == TD_TRUE) {
            frm_tmp = &audio_frm->ref_frm.ref_frame;
            if (call_ab_is_blk_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
                aenc_err_trace("ae_chn(%d) invalid ref addr(0x%llx).\n",
                               ae_chn, (td_u64)frm_tmp->phys_addr[i]);
                return OT_ERR_AENC_ILLEGAL_PARAM;
            }

            if (call_ab_is_pid_valid(frm_tmp->pool_id[i], frm_tmp->phys_addr[i]) != TD_TRUE) {
                aenc_err_trace("ref error, invalid pool_id(%d), invalid addr(0x%llx).\n",
                               frm_tmp->pool_id[i], (td_u64)frm_tmp->phys_addr[i]);
                return OT_ERR_AENC_ILLEGAL_PARAM;
            }
        }
    }

    return TD_SUCCESS;
}

static td_s32 aenc_release_frame(ot_aenc_chn ae_chn, audio_frame_combine *audio_frm)
{
    td_s32 ret;
    aenc_chn_ctx *aenc_chn = TD_NULL;

    aenc_check_null_ptr_return(audio_frm);
    aenc_check_chn_return(ae_chn);
    aenc_chn = &g_aenc_chn[ae_chn];

    if (osal_sem_down(&aenc_chn->sem)) {
        return -ERESTARTSYS;
    }

    if (aenc_check_release_frame(ae_chn, audio_frm) != TD_SUCCESS) {
        osal_sem_up(&aenc_chn->sem);
        return OT_ERR_AENC_ILLEGAL_PARAM;
    }

    ret = aenc_sub_ab(audio_frm, OT_AB_UID_USER);
    if (ret != TD_SUCCESS) {
        aenc_err_trace("aenc_sub_ab fail with 0x%x.\n", ret);
    }

    aenc_chn->has_frm_in_user_mode = TD_FALSE;
    osal_wait_wakeup(&g_wait_user_frm);

    osal_sem_up(&aenc_chn->sem);

    return TD_SUCCESS;
}

#ifdef VOIE_SUPPORT
static td_s32 send_frm_to_user_fb(ot_aenc_chn ae_chn, aenc_chn_ctx *chn_ctx, const ot_audio_frame *user_frm)
{
    audio_buf_blk *node = TD_NULL;
    audio_frame_buf *buf = &chn_ctx->user_frm_buf;

    if (audio_fb_query_free_num(buf) != 0) {
        node = audio_fb_get_free(buf);
        if (node == TD_NULL) {
            aenc_err_trace("ae_chn(%d) frame node is null.\n", ae_chn);
            return OT_ERR_AENC_NULL_PTR;
        }

        if (memcpy_s(&node->audio_frm.frm, sizeof(node->audio_frm.frm), user_frm, sizeof(*user_frm)) != EOK) {
            aenc_err_trace("ae_chn(%d) frm memcpy_s fail.\n", ae_chn);
            return OT_ERR_AENC_ILLEGAL_PARAM;
        }

        node->audio_frm.ref_frm.valid = TD_FALSE;
        audio_fb_put_busy(buf, node);

        aenc_add_ab(&node->audio_frm, OT_AB_UID_AENC);
    } else {
        /* 没有空闲空间的时候出错返回 */
        aenc_warn_trace("ae_chn(%d) user_frm_buf is full.\n", ae_chn);
        return OT_ERR_AENC_NO_BUF;
    }

    return TD_SUCCESS;
}

/* 把音频帧添加到user_frm_list中 */
static td_s32 aenc_send_frm_to_voie(ot_aenc_chn ae_chn, const ot_audio_frame *user_frm)
{
    aenc_chn_ctx *aenc_chn = TD_NULL;
    unsigned long lock_flag;
    td_s32 chn_per_frm, i, ret;

    aenc_check_null_ptr_return(user_frm);
    aenc_check_chn_return(ae_chn);

    chn_per_frm = aio_chn_num_per_frm(user_frm->snd_mode);
    for (i = 0; i < chn_per_frm; i++) {
        /* VOIE编码的音频帧要求用AB来存储 */
        if (call_ab_is_blk_valid(user_frm->pool_id[i], user_frm->phys_addr[i]) != TD_TRUE) {
            aenc_err_trace("frame is not a ab block for voie.\n");
            return OT_ERR_AENC_ILLEGAL_PARAM;
        }

        if (call_ab_is_pid_valid(user_frm->pool_id[i], user_frm->phys_addr[i]) != TD_TRUE) {
            aenc_err_trace("current process cannot attach ab.\n");
            return OT_ERR_AENC_ILLEGAL_PARAM;
        }
    }

    aenc_chn = &g_aenc_chn[ae_chn];

    if (osal_sem_down(&aenc_chn->sem)) {
        return -ERESTARTSYS;
    }

    if (aenc_chn->created == TD_FALSE) {
        osal_sem_up(&aenc_chn->sem);
        aenc_err_trace("ae_chn(%d) is disabled!\n", ae_chn);
        return OT_ERR_AENC_NOT_CFG;
    }

    aenc_spin_lock_irqsave(&aenc_chn->spin_lock, lock_flag);

    ret = send_frm_to_user_fb(ae_chn, aenc_chn, user_frm);
    if (ret != TD_SUCCESS) {
        aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);
        osal_sem_up(&aenc_chn->sem);
        return ret;
    }

    aenc_chn->send_dbg.rcv_frm++;
    aenc_spin_unlock_irqrestore(&aenc_chn->spin_lock, lock_flag);

    osal_sem_up(&aenc_chn->sem);

    return TD_SUCCESS;
}
#endif

static td_s32 aenc_set_send_info(ot_aenc_chn ae_chn, const aenc_send_frm_dbg *dbg_info)
{
    aenc_chn_ctx *aenc_chn = TD_NULL;

    aenc_check_null_ptr_return(dbg_info);

    aenc_check_chn_return(ae_chn);
    aenc_chn = &g_aenc_chn[ae_chn];

    aenc_chn->send_dbg.rcv_frm = dbg_info->rcv_frm;
    aenc_chn->send_dbg.enc_ok = dbg_info->enc_ok;
    aenc_chn->send_dbg.buf_full = dbg_info->buf_full;
    aenc_chn->send_dbg.frm_err = dbg_info->frm_err;
    aenc_chn->send_dbg.g726_rate = dbg_info->g726_rate;
    aenc_chn->send_dbg.adpcm_type = dbg_info->adpcm_type;

    return TD_SUCCESS;
}

static td_s32 aenc_update_stream_buf_wr_tail(ot_aenc_chn ae_chn, td_u32 *wr_tail)
{
    aenc_chn_ctx *aenc_chn = TD_NULL;

    aenc_check_null_ptr_return(wr_tail);

    aenc_check_chn_return(ae_chn);
    aenc_chn = &g_aenc_chn[ae_chn];
    aenc_check_cb_null_ptr_return(aenc_chn->strm_buf);

    if (aenc_chn->strm_buf.buf_len == *wr_tail) {
        *wr_tail = 0;
    }

    *(aenc_chn->strm_buf.write_tail) = *wr_tail;
    *(aenc_chn->strm_buf.write_head) = *wr_tail;

    return TD_SUCCESS;
}

static td_s32 aenc_set_mute(ot_aenc_chn ae_chn, const td_bool *mute)
{
    aenc_chn_ctx *ae_chn_ctx_tmp = TD_NULL;

    aenc_check_null_ptr_return(mute);
    aenc_check_chn_return(ae_chn);
    ae_chn_ctx_tmp = &g_aenc_chn[ae_chn];

    if (osal_sem_down(&(ae_chn_ctx_tmp->sem))) {
        return -ERESTARTSYS;
    }

    if (ae_chn_ctx_tmp->created == TD_FALSE) {
        osal_sem_up(&ae_chn_ctx_tmp->sem);
        aenc_err_trace("ae_chn(%d) is disabled!\n", ae_chn);
        return OT_ERR_AENC_NOT_CFG;
    }

    ae_chn_ctx_tmp->mute = *mute;

    osal_sem_up(&(ae_chn_ctx_tmp->sem));

    return TD_SUCCESS;
}

static td_s32 aenc_get_mute(ot_aenc_chn ae_chn, td_bool *mute)
{
    aenc_chn_ctx *ae_chn_ctx_tmp = TD_NULL;

    aenc_check_null_ptr_return(mute);
    aenc_check_chn_return(ae_chn);
    ae_chn_ctx_tmp = &g_aenc_chn[ae_chn];

    if (osal_sem_down(&(ae_chn_ctx_tmp->sem))) {
        return -ERESTARTSYS;
    }

    if (ae_chn_ctx_tmp->created == TD_FALSE) {
        osal_sem_up(&ae_chn_ctx_tmp->sem);
        aenc_err_trace("ae_chn(%d) is disabled!\n", ae_chn);
        return OT_ERR_AENC_NOT_CFG;
    }

    *mute = ae_chn_ctx_tmp->mute;

    osal_sem_up(&(ae_chn_ctx_tmp->sem));

    return TD_SUCCESS;
}

static td_s32 aenc_clr_buf(ot_aenc_chn ae_chn)
{
    aenc_chn_ctx *chn_ctx = TD_NULL;
    unsigned long lock_flag;

    aenc_check_chn_return(ae_chn);
    chn_ctx = &g_aenc_chn[ae_chn];
    aenc_check_cb_null_ptr_return(chn_ctx->strm_buf);

    if (osal_sem_down(&chn_ctx->sem)) {
        return -ERESTARTSYS;
    }

    if ((chn_ctx->created == TD_FALSE) || (chn_ctx->buf_init == TD_FALSE)) {
        osal_sem_up(&chn_ctx->sem);
        aenc_err_trace("ae_chn(%d) is disabled.\n", ae_chn);
        return OT_ERR_AENC_NOT_CFG;
    }

    aenc_spin_lock_irqsave(&chn_ctx->spin_lock, lock_flag);

    valg_cb_reset(&(chn_ctx->strm_buf));

    aenc_frame_buf_put_free(&(chn_ctx->ai_frm_buf));

    if ((chn_ctx->voie_code_type != VOIE_CODE_TYPE_NONE) && (chn_ctx->voie_code_type != VOIE_CODE_TYPE_BUTT)) {
        aenc_frame_buf_put_free(&(chn_ctx->user_frm_buf));
    }

    aenc_spin_unlock_irqrestore(&chn_ctx->spin_lock, lock_flag);

    osal_sem_up(&(chn_ctx->sem));

    return TD_SUCCESS;
}

static int aenc_open(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static int aenc_close(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static td_s32 aenc_get_voie_support(aenc_voie_support *voie_support)
{
    aenc_check_null_ptr_return(voie_support);

    voie_support->voie_support = TD_FALSE;
    if (aenc_is_support_voie()) {
#ifdef VOIE_SUPPORT
        voie_code_type code_type = VOIE_CODE_TYPE_NONE;
        voie_get_type(&voie_support->chn_attr, &code_type);

        if ((code_type != VOIE_CODE_TYPE_NONE) && (code_type != VOIE_CODE_TYPE_BUTT)) {
            voie_support->voie_support = TD_TRUE;
        }
#endif
    }

    return TD_SUCCESS;
}

static unsigned int aenc_do_poll(osal_poll *poll, const void *data)
{
    td_s32 ae_chn = umap_get_chn(data);
    aenc_chn_ctx *aenc_chn = TD_NULL;
    unsigned int mask = 0;

    aenc_check_chn_return(ae_chn);

    aenc_chn = &g_aenc_chn[ae_chn];

    osal_poll_wait(poll, &aenc_chn->strm_wait);

    if (!aenc_chn->buf_init) {
        aenc_notice_trace("ae_chn(%d) has not been created!\n", ae_chn);
        return mask;
    }

    if (valg_cb_get_data_len(&aenc_chn->strm_buf) > 0) {
        mask |= OSAL_POLLIN | OSAL_POLLRDNORM;
    }

    return mask;
}

static int aenc_ioctl_bind_channel_to_fd(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    umap_set_chn(private_data, *((td_u32 *)arg));
    osal_atomic_dec_return(&g_aenc_user_ref);

    return TD_SUCCESS;
}

static int aenc_ioctl_create_chn(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_create_chn(aenc_chn, (ot_aenc_chn_attr *)arg);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_destroy_chn(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    ot_unused(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_destroy_chn(aenc_chn);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_read_buf_init(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_strm_buf_init(aenc_chn, (aenc_cb_info *)arg);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_read_buf_exit(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    ot_unused(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_strm_buf_exit(aenc_chn);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static td_s32 aenc_ioctl_get_stream(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);
    aenc_stream_get *strm = (aenc_stream_get *)arg;

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_get_stream(aenc_chn, &(strm->stream), strm->mill_sec);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_put_stream(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_put_stream(aenc_chn, (ot_audio_stream *)arg);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_set_mute(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_set_mute(aenc_chn, (td_bool *)arg);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_get_mute(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_get_mute(aenc_chn, (td_bool *)arg);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_clear_buf(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    ot_unused(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_clr_buf(aenc_chn);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_get_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_get_frame(aenc_chn, (audio_frame_combine *)arg);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_release_frame(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_release_frame(aenc_chn, (audio_frame_combine *)arg);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_set_debug_info(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_set_send_info(aenc_chn, (aenc_send_frm_dbg *)arg);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_update_stream_buf_wr_tail(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_update_stream_buf_wr_tail(aenc_chn, (td_u32 *)arg);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_wakeup_get_stream(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);

    ot_unused(cmd);
    ot_unused(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_wakeup_get_stream(aenc_chn);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_get_voie_support(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);
    ot_unused(private_data);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_get_voie_support((aenc_voie_support *)arg);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static int aenc_ioctl_send_frm_to_voie(unsigned int cmd, void *arg, void *private_data)
{
    td_s32 ret;

    ot_unused(cmd);
    aenc_check_null_ptr_return(arg);

    aenc_check_ioctl_return();

    osal_atomic_inc_return(&g_aenc_user_ref);
#ifdef VOIE_SUPPORT
    ot_aenc_chn aenc_chn = umap_get_chn(private_data);
    ret = aenc_send_frm_to_voie(aenc_chn, (ot_audio_frame *)arg);
#else
    ret = OT_ERR_AENC_NOT_PERM;
#endif
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static osal_ioctl_cmd g_aenc_ioctl_cmd_list[] = {
    { AENC_BINDCHN2FD_CTRL, aenc_ioctl_bind_channel_to_fd },
    { AENC_CREATE_CHN_CTRL, aenc_ioctl_create_chn },
    { AENC_DESTROY_CHN_CTRL, aenc_ioctl_destroy_chn },
    { AENC_READBUF_INIT_CTRL, aenc_ioctl_read_buf_init },
    { AENC_READBUF_EXIT_CTRL, aenc_ioctl_read_buf_exit },
    { AENC_CHN_GET_STRM_CTRL, aenc_ioctl_get_stream },
    { AENC_CHN_PUT_STRM_CTRL, aenc_ioctl_put_stream },
    { AENC_SET_MUTE, aenc_ioctl_set_mute },
    { AENC_GET_MUTE, aenc_ioctl_get_mute },
    { AENC_CLR_BUF, aenc_ioctl_clear_buf },
    { AENC_GET_FRAME, aenc_ioctl_get_frame },
    { AENC_RELEASE_FRAME, aenc_ioctl_release_frame },
    { AENC_SEND_FRM_DBG_CTRL, aenc_ioctl_set_debug_info },
    { AENC_UPDATE_STREAM_WR_TAIL, aenc_ioctl_update_stream_buf_wr_tail },
    { AENC_WAKEUP_GETSTREAM, aenc_ioctl_wakeup_get_stream },
    /* VOIE */
    { AENC_GET_VOIE_SUPPORT, aenc_ioctl_get_voie_support },
    { AENC_SEND_FRM_VOIE_CTRL, aenc_ioctl_send_frm_to_voie },
};

static unsigned int aenc_poll(osal_poll *poll, void *data)
{
    unsigned int ret;

    osal_atomic_inc_return(&g_aenc_user_ref);
    ret = aenc_do_poll(poll, data);
    osal_atomic_dec_return(&g_aenc_user_ref);

    return ret;
}

static osal_fileops g_aenc_fops = {
    .open = aenc_open,
    .release = aenc_close,
    .poll = aenc_poll,
    .cmd_list = g_aenc_ioctl_cmd_list,
    .cmd_cnt = sizeof(g_aenc_ioctl_cmd_list) / sizeof(g_aenc_ioctl_cmd_list[0]),
};

/* AENC 的MPP业务初始化函数 */
static td_s32 aenc_init(void *p)
{
    td_s32 ret;
    bind_receiver_info receiver_info = {0};

    ot_unused(p);

    if (g_aenc_state == AENC_STATE_STARTED) {
        aenc_warn_trace("init aenc again.\n");
        return TD_SUCCESS;
    }

    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_register_receiver() == TD_FALSE)) {
        aenc_err_trace("sys mod may not be loaded!\n");
        return OT_ERR_AENC_NOT_READY;
    }

    /* 向SYS模块注册接收端口 */
    receiver_info.mod_id = OT_ID_AENC;
    receiver_info.max_dev_cnt = 1;
    receiver_info.max_chn_cnt = OT_AENC_MAX_CHN_NUM;
    receiver_info.support_delay_data = TD_FALSE;
    receiver_info.call_back = aenc_receive_frm;
    ret = call_sys_register_receiver(&receiver_info);
    if (ret != TD_SUCCESS) {
        aenc_err_trace("register receiver failed with 0x%x!\n", ret);
        return OT_ERR_AENC_NOT_READY;
    }

    ret = osal_wait_init(&g_wait_user_frm);
    if (ret != TD_SUCCESS) {
        call_sys_unregister_receiver(OT_ID_AENC);
        aenc_err_trace("osal_wait_init failed with 0x%x!\n", ret);
        return OT_ERR_AENC_NOT_READY;
    }

    g_aenc_state = AENC_STATE_STARTED;
    return TD_SUCCESS;
}

/* AENC 的MPP业务去初始化函数 */
static td_void aenc_exit(void)
{
    td_s32 i, ret;

    if (g_aenc_state == AENC_STATE_STOPPED) {
        return;
    }

    if ((ckfn_sys_entry() == TD_TRUE) && (ckfn_sys_unregister_receiver() == TD_TRUE)) {
        call_sys_unregister_receiver(OT_ID_AENC);
    }

    for (i = 0; i < OT_AENC_MAX_CHN_NUM; i++) {
        ret = aenc_strm_buf_exit(i);
        if (ret != TD_SUCCESS) {
            aenc_info_trace("free ae_chn(%d) strm_buf fail with 0x%x.\n", i, ret);
        }
        ret = aenc_destroy_chn(i);
        if (ret != TD_SUCCESS) {
            aenc_info_trace("destroy ae_chn(%d) fail with 0x%x.\n", i, ret);
        }
    }

    osal_wait_destroy(&g_wait_user_frm);

    g_aenc_state = AENC_STATE_STOPPED;
    return;
}

static td_u32 aenc_get_ver_magic(td_void)
{
    return VERSION_MAGIC;
}

static td_void aenc_notify(mod_notice_id notice)
{
    td_s32 i;
    ot_unused(notice);

    g_aenc_state = AENC_STATE_STOPPING;

    for (i = 0; i < OT_AENC_MAX_CHN_NUM; i++) {
        if (osal_sem_down(&g_aenc_chn[i].sem) == TD_SUCCESS) {
            if (g_aenc_chn[i].created == TD_TRUE) {
                osal_wait_wakeup(&g_aenc_chn[i].ai_frm_wait);
                osal_wait_wakeup(&g_aenc_chn[i].strm_wait);
            }
            osal_sem_up(&g_aenc_chn[i].sem);
        }
    }

    return;
}

static umap_module g_aenc_module = {
    .mod_id = OT_ID_AENC,
    .mod_name = "aenc",

    .pfn_init = aenc_init,
    .pfn_exit = aenc_exit,
    .pfn_ver_checker = aenc_get_ver_magic,
    .pfn_notify = aenc_notify,

    .data = TD_NULL,
};

static td_s32 aenc_chn_sem_init(td_void)
{
    td_s32 i, j, ret;

    for (i = 0; i < OT_AENC_MAX_CHN_NUM; i++) {
        ret = osal_sem_init(&g_aenc_chn[i].sem, 1);
        if (ret != TD_SUCCESS) {
            aenc_err_trace("aenc_chn(%d) sem init failed with 0x%x.\n", i, ret);
            goto destroy_sema;
        }
    }

    return TD_SUCCESS;
destroy_sema:
    for (j = i - 1; j >= 0; j--) {
        osal_sem_destroy(&g_aenc_chn[j].sem);
    }

    return OT_ERR_AENC_NOT_READY;
}

static td_void aenc_chn_sem_destroy(td_void)
{
    td_s32 i;

    for (i = 0; i < OT_AENC_MAX_CHN_NUM; i++) {
        osal_sem_destroy(&g_aenc_chn[i].sem);
    }
}

static td_s32 aenc_chn_wait_init(td_void)
{
    td_s32 i, j, ret;

    for (i = 0; i < OT_AENC_MAX_CHN_NUM; i++) {
        ret = osal_wait_init(&g_aenc_chn[i].strm_wait);
        if (ret != TD_SUCCESS) {
            aenc_err_trace("aenc_chn(%d) strm_wait init failed with 0x%x.\n", i, ret);
            goto destroy_wait;
        }

        ret = osal_wait_init(&g_aenc_chn[i].ai_frm_wait);
        if (ret != TD_SUCCESS) {
            aenc_err_trace("aenc_chn(%d) ai_frm_wait init failed with 0x%x.\n", i, ret);
            osal_wait_destroy(&g_aenc_chn[i].strm_wait);
            goto destroy_wait;
        }
    }

    return TD_SUCCESS;
destroy_wait:
    for (j = i - 1; j >= 0; j--) {
        osal_wait_destroy(&g_aenc_chn[j].ai_frm_wait);
        osal_wait_destroy(&g_aenc_chn[j].strm_wait);
    }

    return OT_ERR_AENC_NOT_READY;
}

static td_void aenc_chn_wait_destroy(td_void)
{
    td_s32 i;

    for (i = 0; i < OT_AENC_MAX_CHN_NUM; i++) {
        osal_wait_destroy(&g_aenc_chn[i].ai_frm_wait);
        osal_wait_destroy(&g_aenc_chn[i].strm_wait);
    }
}

static td_s32 aenc_chn_spin_lock_init(td_void)
{
    td_s32 i, j, ret;

    for (i = 0; i < OT_AENC_MAX_CHN_NUM; i++) {
        ret = aenc_spin_lock_init(&g_aenc_chn[i].spin_lock);
        if (ret != TD_SUCCESS) {
            aenc_err_trace("aenc_chn(%d) spin_lock init failed with 0x%x.\n", i, ret);
            goto destroy_spin_lock;
        }
    }

    return TD_SUCCESS;
destroy_spin_lock:
    for (j = i - 1; j >= 0; j--) {
        aenc_spin_lock_destroy(&g_aenc_chn[j].spin_lock);
    }

    return OT_ERR_AENC_NOT_READY;
}

#ifdef VOIE_SUPPORT
static td_void aenc_chn_spin_lock_destroy(td_void)
{
    td_s32 i;

    for (i = 0; i < OT_AENC_MAX_CHN_NUM; i++) {
        aenc_spin_lock_destroy(&g_aenc_chn[i].spin_lock);
    }
}
#endif

static int aenc_init_chn(void)
{
    td_s32 i, ret;
    aenc_chn_ctx *aenc_chn = TD_NULL;

    for (i = 0; i < OT_AENC_MAX_CHN_NUM; i++) {
        aenc_chn = &g_aenc_chn[i];

        (td_void)memset_s(aenc_chn, sizeof(aenc_chn_ctx), 0, sizeof(aenc_chn_ctx));
        aenc_chn->created = TD_FALSE;
    }

    ret = aenc_chn_sem_init();
    if (ret != TD_SUCCESS) {
        return ret;
    }

    ret = aenc_chn_wait_init();
    if (ret != TD_SUCCESS) {
        goto destroy_sema;
    }

    ret = aenc_chn_spin_lock_init();
    if (ret != TD_SUCCESS) {
        goto destroy_wait;
    }

    if (aenc_is_support_voie()) {
#ifdef VOIE_SUPPORT
        ret = voie_init();
        if (ret != TD_SUCCESS) {
            goto destroy_spin_lock;
        }
#endif
    }

    return TD_SUCCESS;
#ifdef VOIE_SUPPORT
destroy_spin_lock:
    aenc_chn_spin_lock_destroy();
#endif
destroy_wait:
    aenc_chn_wait_destroy();
destroy_sema:
    aenc_chn_sem_destroy();

    return ret;
}

static td_s32 aenc_register_dev(td_void)
{
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_proc_entry *sub_proc = TD_NULL;

    /* create proc interface */
    sub_proc = osal_create_proc_entry(PROC_ENTRY_AENC, TD_NULL);
    if (sub_proc == TD_NULL) {
        aenc_err_trace("failed to create aenc proc!\n");
        return TD_FAILURE;
    }
    sub_proc->read = aenc_proc_show;
#endif

    g_aenc_umap_dev = osal_dev_create(UMAP_DEVNAME_AENC_BASE);
    if (g_aenc_umap_dev == TD_NULL) {
        aenc_err_trace("failed to create aenc dev!\n");
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_AENC, TD_NULL);
#endif
        return TD_FAILURE;
    }

    g_aenc_umap_dev->fops = &g_aenc_fops;
    g_aenc_umap_dev->minor = UMAP_AENC_MINOR_BASE;

    if (osal_dev_register(g_aenc_umap_dev) != TD_SUCCESS) {
        osal_dev_destroy(g_aenc_umap_dev);
        g_aenc_umap_dev = TD_NULL;
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_AENC, TD_NULL);
#endif
        return TD_FAILURE;
    }

    if (cmpi_register_module(&g_aenc_module)) {
        osal_dev_unregister(g_aenc_umap_dev);
        osal_dev_destroy(g_aenc_umap_dev);
        g_aenc_umap_dev = TD_NULL;
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_AENC, TD_NULL);
#endif
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_void aenc_unregister_dev(td_void)
{
    cmpi_unregister_module(OT_ID_AENC);

    if (g_aenc_umap_dev != TD_NULL) {
        osal_dev_unregister(g_aenc_umap_dev);
        osal_dev_destroy(g_aenc_umap_dev);
        g_aenc_umap_dev = TD_NULL;
    }

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(PROC_ENTRY_AENC, TD_NULL);
#endif
}

int aenc_module_init(void)
{
    if (aenc_register_dev() != TD_SUCCESS) {
        return TD_FAILURE;
    }

    if (aenc_init_chn() != TD_SUCCESS) {
        aenc_unregister_dev();
        return TD_FAILURE;
    }

    osal_atomic_set(&g_aenc_user_ref, 0);
    osal_printk("load aenc.ko ....OK!\n");

    return TD_SUCCESS;
}

void aenc_module_exit(void)
{
    td_s32 i;
    aenc_chn_ctx *aenc_chn = TD_NULL;

    cmpi_unregister_module(OT_ID_AENC);

    for (i = 0; i < OT_AENC_MAX_CHN_NUM; i++) {
        aenc_chn = &g_aenc_chn[i];

        aenc_chn->created = TD_FALSE;
        osal_sem_destroy(&aenc_chn->sem);
        osal_wait_destroy(&aenc_chn->strm_wait);
        osal_wait_destroy(&aenc_chn->ai_frm_wait);
        aenc_spin_lock_destroy(&aenc_chn->spin_lock);
    }

    if (g_aenc_umap_dev != TD_NULL) {
        osal_dev_unregister(g_aenc_umap_dev);
        osal_dev_destroy(g_aenc_umap_dev);
        g_aenc_umap_dev = TD_NULL;
    }

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(PROC_ENTRY_AENC, TD_NULL);
#endif

    if (aenc_is_support_voie()) {
#ifdef VOIE_SUPPORT
        voie_exit();
#endif
    }
    osal_printk("unload aenc.ko ....OK!\n");

    return;
}
