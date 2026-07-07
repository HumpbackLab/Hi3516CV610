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

#include "ai_trans.h"

#include "ot_osal.h"
#include "securec.h"

#include "ot_common.h"
#include "ai_drv.h"
#include "ot_debug.h"
#include "proc_ext.h"
#include "ao_ext.h"
#include "mkp_aio.h"
#include "mod_ext.h"
#include "ot_board.h"

#include "sys_ext.h"
#include "mm_ext.h"
#include "ab_ext.h"

#define AI_MMZ_NAME_LEN     16
#define AI_AB_POOL_NAME_LEN 16

static aio_dev_ctx g_ai_dev[OT_AI_DEV_MAX_NUM] = {0};
static ai_chn_ctx g_ai_chn[OT_AI_MAX_CHN_NUM * OT_AI_DEV_MAX_NUM] = {0};

extern td_void ai_dma_callback(ot_audio_dev audio_dev_id);

#ifdef CONFIG_OT_AUDIO_ALSA_SUPPORT
td_s32 ai_set_alsa_dma_attr(ot_audio_dev ai_dev, cir_buf cir_buf_attr, td_u32 trans_len)
{
    td_s32 ret;
    ret = ai_drv_set_dma_attr(ai_dev, cir_buf_attr, trans_len);
    if (ret != TD_SUCCESS) {
        ai_warn_trace("ai_drv_set_dma_attr fail with ret = 0x%x.\n", ret);
    }
    return ret;
}
#endif

static td_bool ai_aec_check_ao(const ot_aio_attr *ao_attr, ot_ao_chn ao_chn)
{
    if (ao_attr->bit_width > OT_AUDIO_BIT_WIDTH_16) {
        ai_warn_trace("ao bit_width(%d) is invalid, it should be no more than 16bit.\n",
            ao_attr->bit_width);
        return TD_FALSE;
    }

    if (ao_chn >= (ot_ao_chn)ao_attr->chn_cnt) {
        ai_warn_trace("ao chn(%d) for aec is invalid, it should be less than %d.\n",
            ao_chn, ao_attr->chn_cnt);
        return TD_FALSE;
    }

    return TD_TRUE;
}

/* 各通道单独获取AB，申请到的AB信息放到左声道中 */
static td_s32 ai_get_frm_ab_blk(const aio_dev_ctx *dev_ctx, ot_audio_frame *frm)
{
    ab_blk_handle ab_handle;

    ai_check_null_ptr_return(dev_ctx);
    ai_check_null_ptr_return(frm);

    ab_handle = call_ab_get_blk_by_pool_id(dev_ctx->pool_id, OT_AB_UID_AI);
    if (ab_handle == OT_AB_INVALID_HANDLE) {
        return TD_FAILURE;
    }

    frm->bit_width = dev_ctx->aio_attr.bit_width;
    frm->snd_mode = dev_ctx->aio_attr.snd_mode;
    frm->virt_addr[0] = (td_u8 *)(td_uintptr_t)(call_ab_handle_to_kern(ab_handle));
    frm->phys_addr[0] = call_ab_handle_to_phys(ab_handle);
    frm->pool_id[0] = call_ab_handle_to_pool_id(ab_handle);
    frm->virt_addr[1] = TD_NULL;
    frm->phys_addr[1] = 0;
    frm->pool_id[1] = 0;

    return TD_SUCCESS;
}

static td_s32 ai_put_frm_ab_blk(const ot_audio_frame *frm)
{
    td_s32 ret;
    ai_check_null_ptr_return(frm);

    ret = call_ab_user_sub(frm->pool_id[0], frm->phys_addr[0], OT_AB_UID_AI);
    if (ret != TD_SUCCESS) {
        ai_err_trace("call_ab_user_sub fail with 0x%x.\n", ret);
        return ret;
    }

    return TD_SUCCESS;
}

static td_s32 add_single_frame_ab(const ot_audio_frame *frame, td_u32 uid)
{
    td_s32 i, j, chn_per_frm, ret;

    chn_per_frm = aio_chn_num_per_frm(frame->snd_mode);

    for (i = 0; i < chn_per_frm; i++) {
        ret = call_ab_user_add(frame->pool_id[i], frame->phys_addr[i], uid);
        if (ret != TD_SUCCESS) {
            ai_err_trace("frm[%d] add user(%d) failed with 0x%x, pool_id:%d, phys_addr:0x%llx!\n",
                i, uid, ret, frame->pool_id[i], (td_u64)frame->phys_addr[i]);
            goto fail;
        }
    }

    return TD_SUCCESS;

fail:
    for (j = 0; j < i; j++) {
        call_ab_user_sub(frame->pool_id[j], frame->phys_addr[j], uid);
    }
    return ret;
}

static td_s32 sub_single_frame_ab(const ot_audio_frame *frame, td_u32 uid)
{
    td_s32 i, chn_per_frm, ret;
    td_u32 cnt = 0;
    td_s32 final_ret = TD_SUCCESS;

    chn_per_frm = aio_chn_num_per_frm(frame->snd_mode);

    for (i = 0; i < chn_per_frm; i++) {
        ret = call_ab_inquire_pool_user_cnt(frame->pool_id[i], uid, &cnt);
        if (ret != TD_SUCCESS) {
            ai_err_trace("frm[%d] get user(%d) cnt failed with 0x%x!\n", i, ret, uid);
            final_ret = ret;
            continue;
        }

        if (cnt <= 0) {
            ai_err_trace("user(%d) cnt of frm[%d] is %d, may be released!\n", uid, i, cnt);
            final_ret = OT_ERR_AI_NOT_SUPPORT;
            continue;
        }

        ret = call_ab_user_sub(frame->pool_id[i], frame->phys_addr[i], uid);
        if (ret != TD_SUCCESS) {
            ai_err_trace("frm[%d] sub user failed with 0x%x, pool_id:%d, phys_addr:0x%llx, uid:%d.\n",
                         i, ret, frame->pool_id[i],
                         (td_u64)frame->phys_addr[i], uid);
            final_ret = ret;
            continue;
        }
    }

    return final_ret;
}

/* 需确保传进来的结构体中的AB有效 */
td_s32 ai_add_ab(const audio_frame_combine *audio_frm, td_u32 uid)
{
    td_s32 ret;

    ai_check_null_ptr_return(audio_frm);

    ret = add_single_frame_ab(&audio_frm->frm, uid);
    if (ret != TD_SUCCESS) {
        ai_err_trace("add frm failed with 0x%x!\n", ret);
        return ret;
    }

    if (audio_frm->ref_frm.valid == TD_TRUE) {
        ret = add_single_frame_ab(&audio_frm->ref_frm.ref_frame, uid);
        if (ret != TD_SUCCESS) {
            ai_err_trace("add ref_frm failed with 0x%x!\n", ret);
            sub_single_frame_ab(&audio_frm->frm, uid);
            return ret;
        }
    }

    return TD_SUCCESS;
}

td_s32 ai_sub_ab(const audio_frame_combine *audio_frm, td_u32 uid)
{
    td_s32 ret;
    td_s32 final_ret = TD_SUCCESS;

    ai_check_null_ptr_return(audio_frm);

    ret = sub_single_frame_ab(&audio_frm->frm, uid);
    if (ret != TD_SUCCESS) {
        ai_err_trace("sub frm failed with 0x%x!\n", ret);
        final_ret = ret;
    }

    if (audio_frm->ref_frm.valid == TD_TRUE) {
        ret = sub_single_frame_ab(&audio_frm->ref_frm.ref_frame, uid);
        if (ret != TD_SUCCESS) {
            ai_err_trace("sub ref_frm failed with 0x%x!\n", ret);
            final_ret = ret;
        }
    }

    return final_ret;
}

td_s32 ai_get_pool_user_cnt(ot_audio_dev ai_dev, td_u32 *ab_user_cnt)
{
    aio_dev_ctx *dev_ctx = TD_NULL;
    td_u32 i, use_cnt, all_use_cnt;
    td_s32 ret;

    ai_check_dev_return(ai_dev);
    ai_check_null_ptr_return(ab_user_cnt);

    dev_ctx = ai_get_dev_ctx(ai_dev);

    /* 统计其它模块在使用AI的总AB数量 */
    all_use_cnt = 0;
    for (i = 0; i < OT_AB_MAX_USER; i++) {
        use_cnt = 0;

        ret = call_ab_inquire_pool_user_cnt(dev_ctx->pool_id, i, &use_cnt);
        if (ret != TD_SUCCESS) {
            ai_info_trace("get user(%d) cnt of pool(%d) failed.\n", i, dev_ctx->pool_id);
            continue;
        }

        if ((use_cnt != 0) && (i != OT_AB_UID_AI)) {
            all_use_cnt += use_cnt;
        }
    }

    *ab_user_cnt = all_use_cnt;

    return TD_SUCCESS;
}

td_s32 ai_free_busy_frm(audio_frame_buf *buf, td_u32 busy_num)
{
    td_u32 i;
    td_s32 ret;
    audio_buf_blk *node = TD_NULL;

    for (i = 0; i < busy_num; i++) {
        node = audio_fb_get_busy(buf);
        if (node == TD_NULL) {
            ai_err_trace("frame node is null.\n");
            return OT_ERR_AI_NULL_PTR;
        }

        ret = ai_sub_ab(&node->audio_frm, OT_AB_UID_AI);
        if (ret != TD_SUCCESS) {
            ai_err_trace("frame node sub ab fail with ret = 0x%x.\n", ret);
        }

        audio_fb_put_free(buf, node);
    }

    return TD_SUCCESS;
}

static td_s32 ai_free_exceed_busy_frm(ot_audio_dev ai_dev, ot_ai_chn ai_chn,
    td_u32 exceed_num, td_u32 aie_busy_num)
{
    td_s32 ret;
    td_u32 busy_num;
    td_s32 chn_id;

    chn_id = ai_get_chn_id(ai_dev, ai_chn);
    if (g_ai_chn[chn_id].chn_attr.mode == OT_AI_CHN_MODE_NORMAL) {
        /* free aie 段. */
        busy_num = (exceed_num > aie_busy_num) ? aie_busy_num : exceed_num;
        ret = ai_free_busy_frm(&g_ai_chn[chn_id].aie_frm_buf, busy_num);
        if (ret != TD_SUCCESS) {
            ai_err_trace("ai_chn(%d,%d) aie buf free exceed busy frame node fail with ret = 0x%x.\n",
                ai_dev, ai_chn, ret);
            return ret;
        }
    } else {
        busy_num = 0;
    }

    /* free user 段. */
    busy_num = exceed_num - busy_num;
    ret = ai_free_busy_frm(&g_ai_chn[chn_id].user_frm_buf, busy_num);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_chn(%d,%d) user buf free exceed busy frame node fail with ret = 0x%x.\n",
            ai_dev, ai_chn, ret);
        return ret;
    }

    return TD_SUCCESS;
}

static td_s32 ai_usr_frm_rsv_data(ot_audio_dev audio_dev_id, ot_ai_chn ai_chn, const audio_frame_combine *audio_frm)
{
    td_s32 ret;
    td_u32 depth, user_busy_num, aie_busy_num, total_busy_num, exceed_num;
    audio_buf_blk *node = TD_NULL;

    td_s32 chn_id = ai_get_chn_id(audio_dev_id, ai_chn);
    audio_frame_buf *user_buf = &g_ai_chn[chn_id].user_frm_buf;
    audio_frame_buf *aie_buf = &g_ai_chn[chn_id].aie_frm_buf;

    ai_check_null_ptr_return(audio_frm);

    depth = g_ai_chn[chn_id].chn_param.usr_frame_depth;
    user_busy_num = audio_fb_query_busy_num(user_buf);
    if (g_ai_chn[chn_id].chn_attr.mode == OT_AI_CHN_MODE_NORMAL) {
        aie_busy_num = audio_fb_query_busy_num(aie_buf);
    } else {
        aie_busy_num = 0;
    }
    total_busy_num = user_busy_num + aie_busy_num;

    /*
     * 如果total_busy_num<depth，从freelist队头获取一个节点挂到busylist队尾；
     * 如果total_busy_num>=depth，先从busylist摘busy_num-depth个节点到freelist，
     * 再判断depth是否为0，否则从busylist队头摘一个节点到队尾。
     */
    if (total_busy_num >= depth) {
        exceed_num = total_busy_num - depth + 1;
        ret = ai_free_exceed_busy_frm(audio_dev_id, ai_chn, exceed_num, aie_busy_num);
        if (ret != TD_SUCCESS) {
            return ret;
        }
    }

    node = audio_fb_get_free(user_buf);
    if (node == TD_NULL) {
        ai_err_trace("ai chn(%d,%d) frame node is null.\n", audio_dev_id, ai_chn);
        return OT_ERR_AI_NULL_PTR;
    }

    (td_void)memcpy_s(&node->audio_frm, sizeof(node->audio_frm), audio_frm, sizeof(*audio_frm));
    audio_fb_put_busy(user_buf, node);
    ret = ai_add_ab(audio_frm, OT_AB_UID_AI);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_chn(%d,%d) add vb fail.\n", audio_dev_id, ai_chn);
    }

    /* 成功获取音频帧后唤醒等待队列 */
    osal_wait_wakeup(&g_ai_chn[chn_id].user_wait);
    return TD_SUCCESS;
}

static td_s32 raw_buf_free_exceed_busy(ot_audio_dev ai_dev, ot_ai_chn ai_chn, td_u32 exceed_num)
{
    td_s32 ret;
    td_s32 chn_id = ai_get_chn_id(ai_dev, ai_chn);

    /* free 原始帧. */
    ret = ai_free_busy_frm(&g_ai_chn[chn_id].raw_frm_buf, exceed_num);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_chn(%d,%d) raw buf free exceed busy frame node fail with ret = 0x%x.\n",
            ai_dev, ai_chn, ret);
        return ret;
    }

    return TD_SUCCESS;
}

static td_s32 raw_frm_update_ab(ot_audio_dev ai_dev, ot_ai_chn ai_chn, audio_buf_blk *node)
{
    td_s32 ret;
    aio_dev_ctx *dev_ctx = ai_get_dev_ctx(ai_dev);
    ot_audio_frame left_frm = {0};
    ot_audio_frame right_frm = {0};
    td_u32 frm_len = node->audio_frm.frm.len;

    /* 获取ab */
    ret = ai_get_frm_ab_blk(dev_ctx, &left_frm);
    if (ret != TD_SUCCESS) {
        ai_warn_trace("ai_chn(%d,%d) get left ab failed.\n", ai_dev, ai_chn);
        return OT_ERR_AI_BUF_FULL;
    }
    if (dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        ret = ai_get_frm_ab_blk(dev_ctx, &right_frm);
        if (ret != TD_SUCCESS) {
            ai_put_frm_ab_blk(&left_frm);
            ai_warn_trace("ai_chn(%d,%d) get right ab failed.\n", ai_dev, ai_chn);
            return OT_ERR_AI_BUF_FULL;
        }
    }

    /* 原始帧暂时不需要获取参考信号 */
    node->audio_frm.ref_frm.valid = TD_FALSE;

    /* 先拷贝数据到新的地址 */
    ret = memcpy_s(left_frm.virt_addr[0], frm_len,
        node->audio_frm.frm.virt_addr[0], node->audio_frm.frm.len);
    if (ret != EOK) {
        ai_err_trace("left_frm memcpy_s fail, ret = 0x%x.\n", ret);
    }
    if (dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        ret = memcpy_s(right_frm.virt_addr[0], frm_len,
            node->audio_frm.frm.virt_addr[1], node->audio_frm.frm.len);
        if (ret != EOK) {
            ai_err_trace("right_frm memcpy_s fail, ret = 0x%x.\n", ret);
        }
    }

    /* 更新为新获取的ab地址，确保和默认音频帧的通路隔离开 */
    node->audio_frm.frm.virt_addr[0] = left_frm.virt_addr[0];
    node->audio_frm.frm.phys_addr[0] = left_frm.phys_addr[0];
    if (dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        node->audio_frm.frm.virt_addr[1] = right_frm.virt_addr[0];
        node->audio_frm.frm.phys_addr[1] = right_frm.phys_addr[0];
    }

    return TD_SUCCESS;
}

static td_s32 ai_raw_frm_rsv_data(ot_audio_dev ai_dev, ot_ai_chn ai_chn, const audio_frame_combine *audio_frm)
{
    td_s32 ret;
    td_u32 depth, busy_num;
    audio_buf_blk *node = TD_NULL;
    td_s32 chn_id = ai_get_chn_id(ai_dev, ai_chn);
    ai_chn_ctx *chn_ctx = &g_ai_chn[chn_id];
    audio_frame_buf *raw_buf = &(chn_ctx->raw_frm_buf);

    ai_check_null_ptr_return(audio_frm);

    /*
     * 如果busy_num < depth，从free_list队头获取一个节点挂到busy_list队尾；
     * 如果busy_num >= depth，先从busy_list摘(busy_num - depth)个节点到free_list，
     * 再判断depth是否为0，否则从busy_list队头摘一个节点到队尾。
     */
    depth = chn_ctx->chn_param.usr_frame_depth;
    busy_num = audio_fb_query_busy_num(raw_buf);
    if (busy_num >= depth) {
        td_u32 exceed_num = busy_num - depth + 1;
        ret = raw_buf_free_exceed_busy(ai_dev, ai_chn, exceed_num);
        if (ret != TD_SUCCESS) {
            return ret;
        }
    }

    node = audio_fb_get_free(raw_buf);
    if (node == TD_NULL) {
        ai_err_trace("ai chn(%d,%d) has no free raw node.\n", ai_dev, ai_chn);
        return OT_ERR_AI_NO_BUF;
    }

    (td_void)memcpy_s(&node->audio_frm, sizeof(node->audio_frm), audio_frm, sizeof(*audio_frm));

    /* 更新ab地址 */
    ret = raw_frm_update_ab(ai_dev, ai_chn, node);
    if (ret != TD_SUCCESS) {
        chn_ctx->raw_lost++;
        (td_void)audio_fb_put_free(raw_buf, node);
        return ret;
    }

    (td_void)audio_fb_put_busy(raw_buf, node);

    /* 成功获取音频帧后唤醒等待队列 */
    osal_wait_wakeup(&(chn_ctx->raw_wait));
    return TD_SUCCESS;
}

static td_void ai_frm_24bit_to_16bit(td_u8 *virt_addr, td_u32 point_num_per_frame)
{
    td_u32 temp, i;
    td_u32 *src_buf = (td_u32 *)virt_addr;
    td_u16 *dest_buf = (td_u16 *)virt_addr;
    for (i = 0; i < point_num_per_frame; i++) {
        temp = (*src_buf) >> 16; /* 24bit位宽数据（用4字节的高24bit储存）右移16位成为16bit位宽数据 */
        *dest_buf = temp;
        src_buf++;
        dest_buf++;
    }
}

static td_void ai_frm_extra_proc(ot_audio_dev ai_dev, ot_ai_chn ai_chn, audio_frame_combine *audio_frm)
{
    aio_dev_ctx *dev_ctx = &g_ai_dev[ai_dev];

    /* 立体声处理 */
    if (dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) {
        td_s32 chn_id = ai_get_chn_id(ai_dev, ai_chn);
        ot_audio_frame *frm_tmp = TD_NULL;

        chn_id += (dev_ctx->aio_attr.chn_cnt / 2); /* 2: stereo */
        if (g_ai_chn[chn_id].frm_valid == TD_FALSE) {
            ai_err_trace("invalid stereo frm for ai chn(%d,%d).\n", ai_dev, ai_chn);
            goto cut_24bit_proc;
        }

        /* 如果是立体声，还要额外拷贝右声道的ab信息 */
        frm_tmp = &g_ai_chn[chn_id].audio_frm.frm;
        audio_frm->frm.pool_id[1] = frm_tmp->pool_id[0];
        audio_frm->frm.phys_addr[1] = frm_tmp->phys_addr[0];
        audio_frm->frm.virt_addr[1] = frm_tmp->virt_addr[0];

        if (audio_frm->ref_frm.valid == TD_FALSE) {
            goto cut_24bit_proc;
        }
        /* 如果是立体声，还要额外拷贝回声抵消参考帧右声道的ab信息 */
        frm_tmp = &g_ai_chn[chn_id].audio_frm.ref_frm.ref_frame;
        audio_frm->ref_frm.ref_frame.pool_id[1] = frm_tmp->pool_id[0];
        audio_frm->ref_frm.ref_frame.phys_addr[1] = frm_tmp->phys_addr[0];
        audio_frm->ref_frm.ref_frame.virt_addr[1] = frm_tmp->virt_addr[0];
    }

cut_24bit_proc:
    /* 24bit裁剪处理 */
    if ((dev_ctx->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_24) && (dev_ctx->aio_attr.expand_flag == OT_AI_CUT)) {
        ai_frm_24bit_to_16bit(audio_frm->frm.virt_addr[0], dev_ctx->aio_attr.point_num_per_frame);
        if ((dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO) && (audio_frm->frm.virt_addr[1] != TD_NULL)) {
            ai_frm_24bit_to_16bit(audio_frm->frm.virt_addr[1], dev_ctx->aio_attr.point_num_per_frame);
        }
        audio_frm->frm.bit_width = OT_AUDIO_BIT_WIDTH_16;
        audio_frm->frm.len = dev_ctx->aio_attr.point_num_per_frame << 1;
    }
}

static td_void ai_trans_call_sys_send(ot_audio_dev aio_dev, ot_ai_chn ai_chn, audio_frame_combine *audio_frm)
{
    ot_mpp_chn mpp_chn;
    call_sys_set_mpp_chn(&mpp_chn, OT_ID_AI, aio_dev, ai_chn);
    call_sys_send_data(&mpp_chn, TD_FALSE, MPP_DATA_AUDIO_FRAME, audio_frm);
}

static td_s32 ai_send_chn_data(ot_audio_dev audio_dev_id)
{
    td_s32 ai_chn, ret, chn_id, chn_per_frm;
    aio_dev_ctx *aio_dev = TD_NULL;
    audio_frame_combine audio_frm;

    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_send_data() == TD_FALSE)) {
        ai_err_trace("sys module may not insert.\n");
        return OT_ERR_AI_NOT_READY;
    }

    aio_dev = &g_ai_dev[audio_dev_id];
    /* 调用函数已做检测，这里的检测没必要 */
    chn_per_frm = aio_chn_num_per_frm(aio_dev->aio_attr.snd_mode);
    for (ai_chn = 0; ai_chn < (td_s32)(aio_dev->aio_attr.chn_cnt / chn_per_frm); ai_chn++) {
        chn_id = ai_get_chn_id(audio_dev_id, ai_chn);
        /* 如果某通道没有使能，则不对其进行操作 */
        if (g_ai_chn[chn_id].chn_state != AIO_CHN_ENABLE) {
            continue;
        }

        /* 检查音频帧有效性，并合并左右声道音频帧到一个结构体中 */
        if (g_ai_chn[chn_id].frm_valid == TD_FALSE) {
            continue;
        }

        (td_void)memcpy_s(&audio_frm, sizeof(audio_frm),
            &g_ai_chn[chn_id].audio_frm, sizeof(g_ai_chn[chn_id].audio_frm));

        ai_frm_extra_proc(audio_dev_id, ai_chn, &audio_frm);

        /* 发送数据给user_buf */
        ret = ai_usr_frm_rsv_data(audio_dev_id, ai_chn, &audio_frm);
        if (ret != TD_SUCCESS) {
            ai_warn_trace("ai_chn(%d,%d) fails to send usr frame.\n", audio_dev_id, ai_chn);
        }

        /* Fast模式下通过系统绑定发送给AENC/AO */
        if (g_ai_chn[chn_id].chn_attr.mode == OT_AI_CHN_MODE_FAST) {
            ai_trans_call_sys_send(audio_dev_id, ai_chn, &audio_frm);
        }

        /* 开启原始帧功能时，拷贝原始数据到raw帧队列 */
        if (g_ai_chn[chn_id].chn_attr.raw_frame_enable == TD_TRUE) {
            ai_raw_frm_rsv_data(audio_dev_id, ai_chn, &audio_frm);
        }
    }

    /* 之所以不在上面的循环体内发送完音频帧之后释放ab，是考虑到可能右声道ab没分到，直接break */
    for (ai_chn = 0; ai_chn < (td_s32)(aio_dev->aio_attr.chn_cnt); ai_chn++) {
        chn_id = ai_get_chn_id(audio_dev_id, ai_chn);
        if (g_ai_chn[chn_id].frm_valid == TD_TRUE) {
            /* 每个通道的音频帧都存放在左声道，只释放左声道AB */
            g_ai_chn[chn_id].audio_frm.frm.snd_mode = OT_AUDIO_SOUND_MODE_MONO;
            if (g_ai_chn[chn_id].audio_frm.ref_frm.valid == TD_TRUE) {
                g_ai_chn[chn_id].audio_frm.ref_frm.ref_frame.snd_mode = OT_AUDIO_SOUND_MODE_MONO;
            }
            ret = ai_sub_ab(&g_ai_chn[chn_id].audio_frm, OT_AB_UID_AI);
            if (ret != TD_SUCCESS) {
                ai_err_trace("ai_chn(%d,%d) fails to sub frame.\n", audio_dev_id, ai_chn);
            }
        }
    }

    return TD_SUCCESS;
}

static td_void save_chn_read_ptr(aio_dev_ctx *aio_dev, ot_audio_dev audio_dev_id)
{
    td_s32 ai_chn, chn_id;
    ai_chn_ctx *chn_ctx = TD_NULL;

    for (ai_chn = 0; ai_chn < (td_s32)(aio_dev->aio_attr.chn_cnt); ai_chn++) {
        chn_id = ai_get_chn_id(audio_dev_id, ai_chn);
        chn_ctx = &g_ai_chn[chn_id];

        /* AEC延时方案：获取AO的读指针 */
        if (chn_ctx->aec_ao_dev != -1) {
            ot_audio_dev ao_dev = chn_ctx->aec_ao_dev;

            ao_export_func *pfn_ao_export_func = TD_NULL;
            pfn_ao_export_func = (ao_export_func *)cmpi_get_module_func_by_id(OT_ID_AO);
            if ((pfn_ao_export_func == TD_NULL) || (pfn_ao_export_func->pfn_save_ao_rdptr == TD_NULL)) {
                ai_warn_trace("ai_chn(%d,%d): ao has no export functions!\n", audio_dev_id, ai_chn);
                continue;
            }

            pfn_ao_export_func->pfn_save_ao_rdptr(ao_dev);
        }
    }
}

static td_void get_ab_blk(aio_dev_ctx *aio_dev, ot_audio_dev audio_dev_id,
    ot_audio_frame **ai_frm_handle, ot_aec_frame **aec_frm_handle)
{
    td_s32 ai_chn, chn_id, ret;
    ai_chn_ctx *chn_ctx = TD_NULL;
    ot_audio_frame *ai_frm = *ai_frm_handle;
    ot_aec_frame *aec_frm = *aec_frm_handle;

    for (ai_chn = 0; ai_chn < (td_s32)(aio_dev->aio_attr.chn_cnt); ai_chn++) {
        chn_id = ai_get_chn_id(audio_dev_id, ai_chn);
        chn_ctx = &g_ai_chn[chn_id];

        if (chn_ctx->ai_vqe_dbg.vqe_enable || chn_ctx->resmp_dbg.resmp_enable) {
            chn_ctx->audio_frm.enable_vqe = TD_TRUE;
        } else {
            chn_ctx->audio_frm.enable_vqe = TD_FALSE;
        }

        ai_frm = &chn_ctx->audio_frm.frm;
        aec_frm = &chn_ctx->audio_frm.ref_frm;

        chn_ctx->frm_valid = TD_FALSE;
        aio_dev->ast_chn_data_addr[ai_chn].valid = TD_FALSE;
        aec_frm->valid = TD_FALSE;
        aec_frm->sys_bind = TD_FALSE;
        ai_frm->len = 0;             /* set len to 0,means this pack is invalid */
        aec_frm->ref_frame.len = 0; /* set len to 0,means this pack is invalid */

        /* 如果某通道没有使能，则不对其进行操作 */
        if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
            continue;
        }

        /* 为音频帧分配AB */
        ret = ai_get_frm_ab_blk(aio_dev, ai_frm);
        if (ret != TD_SUCCESS) {
            chn_ctx->int_lost++;
            ai_warn_trace("ai_chn(%d,%d) get ab failed!\n", audio_dev_id, ai_chn);
            continue;
        } else {
            chn_ctx->frm_valid = TD_TRUE;

            aio_dev->ast_chn_data_addr[ai_chn].valid = TD_TRUE;
            aio_dev->ast_chn_data_addr[ai_chn].phys_addr = ai_frm->phys_addr[0];
            aio_dev->ast_chn_data_addr[ai_chn].virt_addr = ai_frm->virt_addr[0];
        }
    }

    *ai_frm_handle = ai_frm;
    *aec_frm_handle = aec_frm;
}

static td_void aec_frm_init(const ot_audio_frame *ai_frm, ot_aec_frame *aec_frm)
{
    aec_frm->valid = TD_TRUE;
    aec_frm->sys_bind = TD_TRUE;

    aec_frm->ref_frame.len = ai_frm->len;
    aec_frm->ref_frame.bit_width = ai_frm->bit_width;
    aec_frm->ref_frame.snd_mode = ai_frm->snd_mode;

    /* pts and seq is equal to ai pack */
    aec_frm->ref_frame.time_stamp = ai_frm->time_stamp;
    aec_frm->ref_frame.seq = ai_frm->seq;
}

static td_void aec_frm_deinit(ot_aec_frame *aec_frm)
{
    aec_frm->valid = TD_FALSE;
    aec_frm->sys_bind = TD_FALSE;

    aec_frm->ref_frame.len = 0; /* set len to 0,means this pack is invalid */
}

static td_void save_aec_frm(ot_audio_dev ai_dev, td_s32 ai_chn, const ot_audio_frame *ai_frm, ot_aec_frame *aec_frm)
{
    aio_dev_ctx *ai_dev_ctx = &g_ai_dev[ai_dev];
    ai_chn_ctx *chn_ctx = &g_ai_chn[ai_get_chn_id(ai_dev, ai_chn)];

    aio_dev_ctx *ao_dev_ctx = TD_NULL;
    ot_audio_dev ao_dev = chn_ctx->aec_ao_dev;
    ot_ao_chn ao_chn = chn_ctx->aec_ao_chn;
    td_bool virtul_ao_chn_flag = TD_FALSE;

    ao_export_func *pfn_ao_export_func = (ao_export_func *)cmpi_get_module_func_by_id(OT_ID_AO);

    if ((pfn_ao_export_func == TD_NULL) || (pfn_ao_export_func->pfn_get_dma_inf == TD_NULL) ||
        (pfn_ao_export_func->pfn_get_data == TD_NULL)) {
        ai_warn_trace("ai_chn(%d, %d): AO has no export functions!\n", ai_dev, ai_chn);
        return;
    }

    ao_dev_ctx = pfn_ao_export_func->pfn_get_dma_inf(ao_dev);
    if (ao_dev_ctx == TD_NULL) {
        ai_warn_trace("ai_chn(%d, %d): get null ao_dev_ctx!\n", ai_dev, ai_chn);
        return;
    }

    if (!((chn_ctx->vqe_enable == TD_TRUE) || (chn_ctx->enable_aec_ref_frame == TD_TRUE))) {
        /* 没有开启AEC算法且没有设置手动获取参考帧时，无须获取参考帧 */
        return;
    }

    /* 如果AO设备为单声道模式且当前AI通道为右声道时，则将AI通道对应的参考通道标定为虚拟参考通道，直接提供静音参考数据 */
    if ((ao_dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_MONO) &&
        (ai_dev_ctx->aio_attr.snd_mode == OT_AUDIO_SOUND_MODE_STEREO &&
        (ai_chn >= (td_s32)(ai_dev_ctx->aio_attr.chn_cnt) / 2))) { /* 2: stereo */
        virtul_ao_chn_flag = TD_TRUE;
    }

    if ((chn_ctx->vqe_enable == TD_TRUE) && (ao_dev_ctx->enable == TD_TRUE) && (virtul_ao_chn_flag == TD_FALSE) &&
        (ai_aec_check_ao(&ao_dev_ctx->aio_attr, ao_chn) != TD_TRUE)) {
        /* 开启AEC算法且使能AO设备时，需要校验AO参数是否合理，否则即返回 */
        chn_ctx->aec_fail++;
        ai_err_trace("ai_chn(%d, %d) check aec ao attr failed!\n", ai_dev, ai_chn);
        return;
    }

    /* 回声抵消参考帧获取不成功，不影响正常音频帧 */
    if (ai_get_frm_ab_blk(ai_dev_ctx, &aec_frm->ref_frame) != TD_SUCCESS) {
        chn_ctx->aec_fail++;
        ai_err_trace("ai_chn(%d, %d) fails to get aec ab!\n", ai_dev, ai_chn);
        return;
    }

    aec_frm_init(ai_frm, aec_frm);

    if (ao_dev_ctx->enable == TD_FALSE || (virtul_ao_chn_flag == TD_TRUE)) {
        /* 如果AO设备未使能或者参考通道为虚拟通道时，直接提供静音参考数据 */
        (td_void)memset_s(aec_frm->ref_frame.virt_addr[0], ai_frm->len, 0, aec_frm->ref_frame.len);
    } else {
        /* 正常情况下，从AO获取参考帧 */
        if (pfn_ao_export_func->pfn_get_data(ao_dev, ao_chn, &aec_frm->ref_frame) != TD_SUCCESS) {
            ai_put_frm_ab_blk(&aec_frm->ref_frame);
            aec_frm_deinit(aec_frm);
            chn_ctx->aec_fail++;
            ai_err_trace("ai_chn(%d, %d) fails to get aec frame!\n", ai_dev, ai_chn);
        }
    }
}

static td_s32 ai_get_chn_data(ot_audio_dev ai_dev)
{
    aio_dev_ctx *dev_ctx = &g_ai_dev[ai_dev];
    ai_chn_ctx *chn_ctx = TD_NULL;
    ot_audio_frame *ai_frm = TD_NULL;
    ot_aec_frame *aec_frm = TD_NULL;
    td_s32 ai_chn, chn_id, ret;
    td_u64 pts = 0;

    /* 保存AO读指针 */
    save_chn_read_ptr(dev_ctx, ai_dev);

    /* 准备各通道音频帧AB */
    get_ab_blk(dev_ctx, ai_dev, &ai_frm, &aec_frm);

    /* 从DMA BUF中获取各通道音频帧数据 */
    ret = ai_drv_get_chn_data(ai_dev, dev_ctx->ast_chn_data_addr, dev_ctx->aio_attr.chn_cnt);
    if (ret != TD_SUCCESS) {
        /* 释放各通道ab */
        for (ai_chn = 0; ai_chn < (td_s32)(dev_ctx->aio_attr.chn_cnt); ai_chn++) {
            chn_id = ai_get_chn_id(ai_dev, ai_chn);
            chn_ctx = &g_ai_chn[chn_id];

            if (chn_ctx->frm_valid == TD_TRUE) {
                ai_put_frm_ab_blk(&chn_ctx->audio_frm.frm);
                chn_ctx->frm_valid = TD_FALSE;
                chn_ctx->int_lost++;
            }
        }

        ai_err_trace("ai_dev(%d) fails to separate channel data from dma buffer!\n", ai_dev);
        return ret;
    }

    if ((ckfn_sys_entry() == TD_TRUE) && (ckfn_sys_get_time_stamp() == TD_TRUE)) {
        pts = call_sys_get_time_stamp();
    }

    for (ai_chn = 0; ai_chn < (td_s32)(dev_ctx->aio_attr.chn_cnt); ai_chn++) {
        chn_id = ai_get_chn_id(ai_dev, ai_chn);
        chn_ctx = &g_ai_chn[chn_id];

        if (chn_ctx->frm_valid != TD_TRUE) {
            continue;
        }

        ai_frm = &chn_ctx->audio_frm.frm;
        aec_frm = &chn_ctx->audio_frm.ref_frm;
        /* 时间戳等信息 */
        ai_frm->time_stamp = pts;
        ai_frm->seq++;

        /* 计算音频帧的长度 */
        if ((dev_ctx->aio_attr.expand_flag == OT_AI_EXPAND) && (dev_ctx->aio_attr.bit_width == OT_AUDIO_BIT_WIDTH_8)) {
            ai_frm->len = (dev_ctx->aio_attr.point_num_per_frame << 1);
            ai_frm->bit_width = OT_AUDIO_BIT_WIDTH_16;
        } else {
            ai_frm->len = (dev_ctx->aio_attr.point_num_per_frame << ((td_u32)dev_ctx->aio_attr.bit_width));
            ai_frm->bit_width = dev_ctx->aio_attr.bit_width;
        }

        /* 从AO获取回声抵消参考帧数据 */
        if (chn_ctx->aec_ao_dev != -1) {
            save_aec_frm(ai_dev, ai_chn, ai_frm, aec_frm);
        }
    }

    return TD_SUCCESS;
}

td_s32 ai_dma_buf_init(ot_audio_dev audio_dev_id)
{
    td_u32 dma_buf_bytes; /* DMA buf是ping-pong buf */
    aio_dev_ctx *aio_dev = &g_ai_dev[audio_dev_id];
    td_char ac_name[AI_MMZ_NAME_LEN] = { 0 };
    td_s32 ret;
    ot_mpp_chn chn;
    mm_malloc_param malloc_param = {0};

    ret = ai_drv_dma_buf_info_init(audio_dev_id, &dma_buf_bytes);
    if (ret != TD_SUCCESS) {
        ai_warn_trace("failed to calculate dma buffer size!\n");
        return ret;
    }

    /* 分配buf大小 */
    chn.mod_id = OT_ID_AI;
    chn.dev_id = audio_dev_id;
    chn.chn_id = 0;
    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_get_mmz_name() == TD_FALSE)) {
        ai_err_trace("sys module may not be loaded.\n");
        return OT_ERR_AI_NOT_READY;
    }

    if (call_sys_get_mmz_name(&chn, (td_void **)&malloc_param.mmz_name) != TD_SUCCESS) {
        ai_warn_trace("failed to get mmz name!\n");
        return OT_ERR_AI_NO_MEM;
    }

    ret = snprintf_s(ac_name, AI_MMZ_NAME_LEN, AI_MMZ_NAME_LEN - 1, "ai(%d)_dma", audio_dev_id);
    if (ret < 0) {
        ai_err_trace("dma buf name snprintf_s err, ret = 0x%x.\n", ret);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    malloc_param.buf_name = ac_name;
    malloc_param.size = dma_buf_bytes;
    malloc_param.kernel_only = TD_TRUE;
    ret = cmpi_mmz_malloc_nocache(&malloc_param, (td_phys_addr_t *)&aio_dev->dma_phy_addr,
        (td_void *)&aio_dev->dma_vir_addr);
    if (ret != TD_SUCCESS) {
        ai_emerg_trace("failed to alloc dma buf.\n");
        return OT_ERR_AI_NO_MEM;
    }

    /* 消除acodec上电后跑业务后的初次pop音，但11k无效? */
    (td_void)memset_s(aio_dev->dma_vir_addr, dma_buf_bytes, 0, dma_buf_bytes);
    ai_drv_set_dma_buf_addr(audio_dev_id, aio_dev->dma_phy_addr, aio_dev->dma_vir_addr);

    return TD_SUCCESS;
}

td_void ai_dma_buf_exit(ot_audio_dev audio_dev_id)
{
    aio_dev_ctx *aio_dev = &g_ai_dev[audio_dev_id];

    cmpi_mmz_free((td_phys_addr_t)aio_dev->dma_phy_addr, aio_dev->dma_vir_addr);
    aio_dev->dma_phy_addr = 0;
    aio_dev->dma_vir_addr = TD_NULL;

    ai_drv_clr_dma_buf_addr(audio_dev_id);

    return;
}

static td_void get_ai_ab_blk_info(td_u32 *blk_size, td_u32 *blk_cnt, const ot_aio_attr *attr)
{
    /* 分配ab缓存池时需要考虑到为回声抵消分配ab，故而乘2。兼容重采样，按照最大buff分配 */
    td_u32 sample_per_bit = (attr->bit_width == OT_AUDIO_BIT_WIDTH_24) ? 4 : 2; /* 2,4: bytes */
    /* 重采样上采样仅支持到48k，位宽仅支持16bit. */
    if ((attr->sample_rate <= OT_AUDIO_SAMPLE_RATE_48000) && (attr->bit_width == OT_AUDIO_BIT_WIDTH_16)) {
        /* 计算公式: 48->重采样到48k，bit位归一化到16. */
        if ((attr->point_num_per_frame * OT_AUDIO_SAMPLE_RATE_48000 / attr->sample_rate + 1) >
            OT_MAX_AUDIO_POINT_NUM) {
            *blk_size = sample_per_bit * OT_MAX_AUDIO_POINT_NUM;
        } else {
            *blk_size = sample_per_bit * ((attr->point_num_per_frame) *
                OT_AUDIO_SAMPLE_RATE_48000 / attr->sample_rate + 1);
        }
    } else {
        *blk_size = OT_MAX_AUDIO_POINT_BYTES * (attr->point_num_per_frame);
    }

    /*
     * 乘2是考虑在开启AEC场景下，AEC帧需要的AB数量。
     * 加2是考虑normal模式下，AIE线程，USER队列和AIE队列可能会将（attr->frame_num + 1）帧的AB占满，
     * 导致中断来临时没有可用的AB，所以开辟的数量在attr->frame_num + 1的基础上再加1
     */
    *blk_cnt = 2 * (attr->frame_num + 2) * attr->chn_cnt; /* 2: add aec buf，2：add aie thread */
}

td_s32 ai_ab_init(ot_audio_dev audio_dev_id, const ot_aio_attr *attr)
{
    aio_dev_ctx *aio_dev = &g_ai_dev[audio_dev_id];
    td_u32 blk_size, blk_cnt;
    td_s32 ret;
    td_char *mmz_name = TD_NULL;
    ot_mpp_chn chn;
    ab_info info = { 0 };

    get_ai_ab_blk_info(&blk_size, &blk_cnt, attr);

    /* 分配buf大小 */
    chn.mod_id = OT_ID_AI;
    chn.dev_id = audio_dev_id;
    chn.chn_id = 0;
    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_get_mmz_name() == TD_FALSE)) {
        ai_err_trace("sys module may not be loaded.\n");
        return OT_ERR_AI_NOT_READY;
    }

    if (call_sys_get_mmz_name(&chn, (td_void **)&mmz_name) != TD_SUCCESS) {
        ai_err_trace("failed to get mmz name!\n");
        return OT_ERR_AI_NO_MEM;
    }

    ret = snprintf_s(info.buf_name, sizeof(info.buf_name), sizeof(info.buf_name) - 1, "ai(%d)_frm", audio_dev_id);
    if (ret < 0) {
        ai_err_trace("ab pool name snprintf_s err, ret = 0x%x.\n", ret);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    info.blk_cnt = blk_cnt;
    info.blk_size = blk_size;
    info.uid = OT_AB_UID_AI;
    ret = call_ab_create_pool(&aio_dev->pool_id, mmz_name, &info);
    if (ret != TD_SUCCESS) {
        ai_emerg_trace("failed to init vb pool, blk_size(%d), blk_cnt(%d), ret = 0x%x.\n", blk_size, blk_cnt, ret);
        aio_dev->pool_id = OT_AB_INVALID_POOL_ID;
        return OT_ERR_AI_NO_MEM;
    }

    return TD_SUCCESS;
}

td_s32 ai_ab_free(ot_audio_dev audio_dev_id)
{
    td_s32 ret;
    aio_dev_ctx *aio_dev = TD_NULL;

    aio_dev = &g_ai_dev[audio_dev_id];

    if (aio_dev->pool_id == OT_AB_INVALID_POOL_ID) {
        ai_err_trace("ab pool haven't been created!\n");
        return OT_ERR_AI_NO_BUF;
    }

    ret = call_ab_destroy_pool(aio_dev->pool_id);
    if (ret != TD_SUCCESS) {
        ai_err_trace("failed to destroy ab pool, ret = 0x%x!\n", ret);
        return OT_ERR_AI_NOT_PERM;
    }

    aio_dev->pool_id = OT_AB_INVALID_POOL_ID;

    return TD_SUCCESS;
}

td_s32 ai_set_dev_attr(ot_audio_dev audio_dev_id, const ot_aio_attr *attr)
{
    td_s32 ret;
    aio_dev_ctx *aio_dev = &g_ai_dev[audio_dev_id];

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(audio_dev_id);
    ai_check_null_ptr_return(attr);

    if (osal_sem_down(&aio_dev->sem)) {
        return -ERESTARTSYS;
    }

    if (aio_dev->inited == TD_FALSE) {
        osal_sem_up(&aio_dev->sem);
        ai_err_trace("ai_dev(%d) is not inited.\n", audio_dev_id);
        return OT_ERR_AI_NOT_PERM;
    }

    /* 设置设备属性时，设备需要禁用 */
    if (aio_dev->enable != TD_FALSE) {
        osal_sem_up(&aio_dev->sem);
        ai_err_trace("ai_dev(%d) must be disabled before configuring dev attr.\n", audio_dev_id);
        return OT_ERR_AI_NOT_PERM;
    }

    ret = ai_drv_set_dev_attr(audio_dev_id, attr);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&aio_dev->sem);
        return ret;
    }

    ret = memcpy_s(&aio_dev->aio_attr, sizeof(aio_dev->aio_attr), attr, sizeof(*attr));
    if (ret != EOK) {
        ai_err_trace("ai_dev(%d) attr memcpy_s fail, ret = 0x%x.\n", audio_dev_id, ret);
        osal_sem_up(&aio_dev->sem);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    aio_dev->cfg = TD_TRUE;

    osal_sem_up(&aio_dev->sem);
    return TD_SUCCESS;
}

td_s32 ai_get_dev_attr(ot_audio_dev audio_dev_id, ot_aio_attr *attr)
{
    aio_dev_ctx *aio_dev = &g_ai_dev[audio_dev_id];
    td_s32 ret;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(audio_dev_id);
    ai_check_null_ptr_return(attr);

    if (osal_sem_down(&aio_dev->sem)) {
        return -ERESTARTSYS;
    }

    if (aio_dev->inited == TD_FALSE) {
        ai_err_trace("ai_dev(%d) is not inited.\n", audio_dev_id);
        osal_sem_up(&aio_dev->sem);
        return OT_ERR_AI_NOT_PERM;
    }

    if (aio_dev->cfg != TD_TRUE) {
        ai_err_trace("ai_dev(%d) is not configured.\n", audio_dev_id);
        osal_sem_up(&aio_dev->sem);
        return OT_ERR_AI_NOT_CFG;
    }

    ret = memcpy_s(attr, sizeof(*attr), &aio_dev->aio_attr, sizeof(aio_dev->aio_attr));
    if (ret != EOK) {
        ai_err_trace("ai_dev(%d) attr memcpy_s fail, ret = 0x%x.\n", audio_dev_id, ret);
        osal_sem_up(&aio_dev->sem);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    osal_sem_up(&aio_dev->sem);

    return TD_SUCCESS;
}

static td_void ai_chn_ctx_init(ot_audio_dev ai_dev)
{
    td_u32 i, chn;
    td_u8 *addr = TD_NULL;
    const td_u32 offset = 3 * sizeof(osal_wait) + sizeof(osal_semaphore); /* 3: user_wait, aie_wait, raw_wait */

    /* init chn info of this dev */
    for (i = 0; i < OT_AI_MAX_CHN_NUM; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        addr = (td_u8 *)&g_ai_chn[chn];

        if (memset_s(addr + offset, sizeof(ai_chn_ctx) - offset, 0, sizeof(ai_chn_ctx) - offset) != EOK) {
            ai_warn_trace("ai_chn(%d, %d) memset_s failed.\n", ai_dev, i);
        }

        g_ai_chn[chn].chn_attr.mode = OT_AI_CHN_MODE_NORMAL;
        g_ai_chn[chn].chn_attr.raw_frame_enable = TD_FALSE;

        g_ai_chn[chn].aec_ao_dev = -1;
        g_ai_chn[chn].aec_ao_chn = -1;
        g_ai_chn[chn].chn_state = AIO_CHN_ORIGINAL;
        g_ai_chn[chn].dev_enable = TD_TRUE;
        g_ai_chn[chn].ai_vqe_dbg.vqe_enable = TD_FALSE;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.anr_open = TD_FALSE;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.aec_open = TD_FALSE;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_open = TD_FALSE;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.rnr_open = TD_FALSE;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.hpf_open = TD_FALSE;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.eq_open = TD_FALSE;

        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.work_sample_rate = 0;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.work_state = OT_VQE_WORK_STATE_COMMON;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.work_sample_rate = OT_AUDIO_SAMPLE_RATE_BUTT;

        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.aec_cfg.usr_mode = 0;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.aec_cfg.cozy_noisy_mode = AUDIO_AEC_MODE_BUTT;

        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_cfg.usr_mode = 0;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_cfg.noise_suppress_switch = 0;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_cfg.adjust_speed = 0;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_cfg.improve_snr = 0;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_cfg.max_gain = 0;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_cfg.noise_floor = -50; /* -50: floor */
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_cfg.output_mode = 0;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_cfg.target_level = -40; /* -40: level */
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_cfg.use_hpf = 0;

        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.anr_cfg.usr_mode = 0;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.anr_cfg.nr_intensity = 0;
        g_ai_chn[chn].ai_vqe_dbg.ai_vqe_cfg.agc_cfg.improve_snr = 0;

        g_ai_chn[chn].ai_vqe_vol = 0;

        g_ai_chn[chn].resmp_dbg.resmp_enable = TD_FALSE;
        g_ai_chn[chn].resmp_dbg.resmp_attr.in_point_num = 0;
        g_ai_chn[chn].resmp_dbg.resmp_attr.in_sample_rate = OT_AUDIO_SAMPLE_RATE_BUTT;
        g_ai_chn[chn].resmp_dbg.resmp_attr.out_sample_rate = OT_AUDIO_SAMPLE_RATE_BUTT;
    }
}

static td_void ai_chn_ctx_exit(ot_audio_dev ai_dev, const ot_aio_attr *ai_attr)
{
    td_u32 i, chn;

    /* 重置通道上下文 */
    for (i = 0; i < ai_attr->chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        g_ai_chn[chn].dev_enable = TD_FALSE;
        g_ai_chn[chn].chn_state = AIO_CHN_ORIGINAL;
        g_ai_chn[chn].aec_ao_dev = -1;
        g_ai_chn[chn].int_lost = 0;
        g_ai_chn[chn].aec_fail = 0;
    }
}

static td_s32 ai_chn_fb_init(ot_audio_dev ai_dev, const ot_aio_attr *ai_attr)
{
    td_s32 ret;
    td_u32 i, k, chn;

    /* 分配USER队列节点buf */
    for (i = 0; i < ai_attr->chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        ret = audio_fb_init(OT_MAX_AI_USER_FRAME_DEPTH, &g_ai_chn[chn].user_frm_buf);
        if (ret != TD_SUCCESS) {
            for (k = 0; k < i; k++) {
                chn = ai_get_chn_id(ai_dev, k);
                audio_fb_release(&g_ai_chn[chn].user_frm_buf);
            }
            goto fail;
        }
    }

    /* 分配AIE队列节点buf */
    for (i = 0; i < ai_attr->chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        ret = audio_fb_init(OT_MAX_AI_USER_FRAME_DEPTH, &g_ai_chn[chn].aie_frm_buf);
        if (ret != TD_SUCCESS) {
            for (k = 0; k < i; k++) {
                chn = ai_get_chn_id(ai_dev, k);
                audio_fb_release(&g_ai_chn[chn].aie_frm_buf);
            }
            goto user_release;
        }
    }

    /* 分配RAW队列节点buf */
    for (i = 0; i < ai_attr->chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        ret = audio_fb_init(OT_MAX_AI_USER_FRAME_DEPTH, &g_ai_chn[chn].raw_frm_buf);
        if (ret != TD_SUCCESS) {
            for (k = 0; k < i; k++) {
                chn = ai_get_chn_id(ai_dev, k);
                audio_fb_release(&g_ai_chn[chn].raw_frm_buf);
            }
            goto aie_release;
        }
    }

    return TD_SUCCESS;

aie_release:
    for (i = 0; i < ai_attr->chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        audio_fb_release(&g_ai_chn[chn].aie_frm_buf);
    }

user_release:
    for (i = 0; i < ai_attr->chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        audio_fb_release(&g_ai_chn[chn].user_frm_buf);
    }

fail:
    return OT_ERR_AI_NO_MEM;
}

static td_void ai_chn_fb_put_free(ot_audio_dev ai_dev, const ot_aio_attr *ai_attr)
{
    td_s32 ret;
    td_u32 busy_num, i, chn;
    audio_frame_buf *buf = TD_NULL;

    /* 关闭DMA后，就没有中断了，可以直接释放 */
    for (i = 0; i < ai_attr->chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);

        osal_wait_wakeup(&g_ai_chn[chn].user_wait);

        /* USER队列 */
        buf = &g_ai_chn[chn].user_frm_buf;
        busy_num = audio_fb_query_busy_num(buf);
        ret = ai_free_busy_frm(buf, busy_num);
        if (ret != TD_SUCCESS) {
            ai_err_trace("ai_chn(%d,%d) user buf free all busy frame node fail with ret = 0x%x.\n", ai_dev, i, ret);
        }

        osal_wait_wakeup(&g_ai_chn[chn].aie_wait);

        /* AIE队列 */
        buf = &g_ai_chn[chn].aie_frm_buf;
        busy_num = audio_fb_query_busy_num(buf);
        ret = ai_free_busy_frm(buf, busy_num);
        if (ret != TD_SUCCESS) {
            ai_err_trace("ai_chn(%d,%d) aie buf free all busy frame node fail with ret = 0x%x.\n", ai_dev, i, ret);
        }

        osal_wait_wakeup(&g_ai_chn[chn].raw_wait);

        /* RAW队列 */
        buf = &g_ai_chn[chn].raw_frm_buf;
        busy_num = audio_fb_query_busy_num(buf);
        ret = ai_free_busy_frm(buf, busy_num);
        if (ret != TD_SUCCESS) {
            ai_err_trace("ai_chn(%d,%d) raw buf free all busy frame node fail with ret = 0x%x.\n", ai_dev, i, ret);
        }
    }
}

static td_void ai_chn_fb_exit(ot_audio_dev ai_dev, const ot_aio_attr *ai_attr)
{
    td_u32 i, chn;

    for (i = 0; i < ai_attr->chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        audio_fb_release(&g_ai_chn[chn].user_frm_buf);
        audio_fb_release(&g_ai_chn[chn].aie_frm_buf);
        audio_fb_release(&g_ai_chn[chn].raw_frm_buf);
    }
}

static td_void ai_chn_fb_set_null(ot_audio_dev ai_dev, const ot_aio_attr *ai_attr)
{
    td_u32 i, chn;

    for (i = 0; i < ai_attr->chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        /* 备份虚拟地址用于后续真正的release，此处仅对原来的虚拟地址置空 */
        g_ai_chn[chn].user_buf_virt_addr = g_ai_chn[chn].user_frm_buf.buf_vir_addr;
        g_ai_chn[chn].user_frm_buf.buf_vir_addr = TD_NULL;

        g_ai_chn[chn].aie_buf_virt_addr = g_ai_chn[chn].aie_frm_buf.buf_vir_addr;
        g_ai_chn[chn].aie_frm_buf.buf_vir_addr = TD_NULL;

        g_ai_chn[chn].raw_buf_virt_addr = g_ai_chn[chn].raw_frm_buf.buf_vir_addr;
        g_ai_chn[chn].raw_frm_buf.buf_vir_addr = TD_NULL;
    }
}

static td_void ai_chn_fb_free(ot_audio_dev ai_dev, const ot_aio_attr *ai_attr)
{
    td_u32 i, chn;

    for (i = 0; i < ai_attr->chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        /* 对备份的虚拟地址进行真正的free操作 */
        if (g_ai_chn[chn].user_buf_virt_addr != TD_NULL) {
            osal_vfree(g_ai_chn[chn].user_buf_virt_addr);
            g_ai_chn[chn].user_buf_virt_addr = TD_NULL;
        }

        if (g_ai_chn[chn].aie_buf_virt_addr != TD_NULL) {
            osal_vfree(g_ai_chn[chn].aie_buf_virt_addr);
            g_ai_chn[chn].aie_buf_virt_addr = TD_NULL;
        }

        if (g_ai_chn[chn].raw_buf_virt_addr != TD_NULL) {
            osal_vfree(g_ai_chn[chn].raw_buf_virt_addr);
            g_ai_chn[chn].raw_buf_virt_addr = TD_NULL;
        }
    }
}

static td_s32 enable_dev_inner(ot_audio_dev audio_dev_id, const ot_aio_attr *attr)
{
    td_s32 ret;

    /* 分配队列节点buf */
    ret = ai_chn_fb_init(audio_dev_id, attr);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 分配并初始化DMA buf */
    ret = ai_dma_buf_init(audio_dev_id);
    if (ret != TD_SUCCESS) {
        ai_chn_fb_exit(audio_dev_id, attr);
        return ret;
    }

    /* 分配并初始化ab缓存池 */
    ret = ai_ab_init(audio_dev_id, attr);
    if (ret != TD_SUCCESS) {
        ai_dma_buf_exit(audio_dev_id);
        ai_chn_fb_exit(audio_dev_id, attr);
        return ret;
    }

    ret = ai_drv_enable_dev(audio_dev_id);
    if (ret != TD_SUCCESS) {
        ai_ab_free(audio_dev_id);
        ai_dma_buf_exit(audio_dev_id);
        ai_chn_fb_exit(audio_dev_id, attr);
        return ret;
    }

    return TD_SUCCESS;
}

td_s32 ai_enable_dev(ot_audio_dev audio_dev_id)
{
    td_s32 ret;
    aio_dev_ctx *aio_dev = TD_NULL;
    ot_aio_attr *attr = TD_NULL;
    unsigned long lock_flag;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(audio_dev_id);

    aio_dev = &g_ai_dev[audio_dev_id];

    if (osal_sem_down(&aio_dev->sem)) {
        return -ERESTARTSYS;
    }

    if (!aio_dev->inited) {
        ai_err_trace("ai_dev(%d) is not initialized.\n", audio_dev_id);
        osal_sem_up(&aio_dev->sem);
        return OT_ERR_AI_NOT_PERM;
    }

    if (aio_dev->enable == TD_TRUE) {
        osal_sem_up(&aio_dev->sem);
        return TD_SUCCESS;
    }

    if (aio_dev->cfg != TD_TRUE) {
        ai_err_trace("ai_dev(%d) is not configured.\n", audio_dev_id);
        osal_sem_up(&aio_dev->sem);
        return OT_ERR_AI_NOT_CFG;
    }

    attr = &(aio_dev->aio_attr);

    /* 初始化通道上下文 */
    ai_chn_ctx_init(audio_dev_id);

    ret = enable_dev_inner(audio_dev_id, attr);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&aio_dev->sem);
        return ret;
    }

    aio_spin_lock_irqsave(&aio_dev->spinlock, lock_flag);
    aio_dev->enable = TD_TRUE;
    aio_spin_unlock_irqrestore(&aio_dev->spinlock, lock_flag);

    ai_info_trace("ai_dev(%d) enable ok!\n", audio_dev_id);

    osal_sem_up(&aio_dev->sem);
    return TD_SUCCESS;
}

static td_s32 ai_disable_dev_check(ot_audio_dev ai_dev, const aio_dev_ctx *aio_dev, td_bool force_exit)
{
    td_s32 ret;
    td_u32 i, chn, use_cnt;

    /* 需要首先禁用所有通道 */
    for (i = 0; i < aio_dev->aio_attr.chn_cnt; i++) {
        chn = ai_get_chn_id(ai_dev, i);
        if ((g_ai_chn[chn].chn_state == AIO_CHN_ENABLE) || (g_ai_chn[chn].chn_state == AIO_CHN_PAUSE)) {
            ai_err_trace("ai_chn(%d, %d) is not disabled, all chn must be disabled before disabling ai_dev.\n",
                         ai_dev, i);
            return OT_ERR_AI_NOT_PERM;
        }
    }

    /* 检查是否有模块在使用AI的AB */
    for (i = 0; i < OT_AB_MAX_USER; i++) {
        use_cnt = 0;

        ret = call_ab_inquire_pool_user_cnt(aio_dev->pool_id, i, &use_cnt);
        if (ret != TD_SUCCESS) {
            continue;
        }

        if ((use_cnt != 0) && (i != OT_AB_UID_AI)) {
            ai_err_trace("someone(%d) occupies ai_dev(%d)'s ab %d, force_exit = %d!\n",
                         i, ai_dev, use_cnt, force_exit);
            if (force_exit == TD_FALSE) {
                return OT_ERR_AI_BUSY;
            }
        }
    }

    return TD_SUCCESS;
}

td_s32 ai_disable_dev(ot_audio_dev audio_dev_id, td_bool force_exit)
{
    td_s32 ret;
    aio_dev_ctx *aio_dev = TD_NULL;
    unsigned long lock_flag;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(audio_dev_id);

    aio_dev = &g_ai_dev[audio_dev_id];

    if (osal_sem_down(&aio_dev->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备没有使能或配置时调此接口，不视为失败 */
    if ((aio_dev->inited == TD_FALSE) || (aio_dev->enable == TD_FALSE)) {
        osal_sem_up(&aio_dev->sem);
        return TD_SUCCESS;
    }

    /* 检查通道是否全部禁用以及AB是否在占用 */
    ret = ai_disable_dev_check(audio_dev_id, aio_dev, force_exit);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&aio_dev->sem);
        return ret;
    }

    ai_drv_disable_dev(audio_dev_id);

    /* iounmap函数会休眠，故不能加锁 */
    ai_dma_buf_exit(audio_dev_id);

    aio_spin_lock_irqsave(&aio_dev->spinlock, lock_flag);

    /* 释放busy fb */
    ai_chn_fb_put_free(audio_dev_id, &(aio_dev->aio_attr));

    /* 关闭DMA后，就没有中断了，可以直接释放。vfee会导致睡眠，因此这里只置空，在锁外面free */
    ai_chn_fb_set_null(audio_dev_id, &(aio_dev->aio_attr));

    aio_dev->enable = TD_FALSE;
    aio_spin_unlock_irqrestore(&aio_dev->spinlock, lock_flag);

    /* audio_fb_release内部用到了vfree，会导致睡眠，不能放在锁里面，因此单独free */
    ai_chn_fb_free(audio_dev_id, &(aio_dev->aio_attr));

    /* 销毁AB缓存池，前面已检查过是否有模块在使用，所以这里不检查返回值 */
    ret = ai_ab_free(audio_dev_id);
    if (ret != TD_SUCCESS) {
        ai_warn_trace("ai_dev(%d) fails to free ab.\n", audio_dev_id);
    }

    /* 重置通道上下文 */
    ai_chn_ctx_exit(audio_dev_id, &(aio_dev->aio_attr));

    /* clear dev pub attr:when enable dev */
    if (aio_dev->cfg && (aio_dev->enable == TD_FALSE)) {
        /* reggie  清属性 */
        ret = ai_drv_clr_dev_attr(audio_dev_id);
        if (ret != TD_SUCCESS) {
            osal_sem_up(&aio_dev->sem);
            return ret;
        }
    }

    osal_sem_up(&aio_dev->sem);

    ai_info_trace("ai_dev(%d) disable ok!\n", audio_dev_id);
    return TD_SUCCESS;
}

static td_s32 ai_chn_sem_init(ot_audio_dev dev_id)
{
    td_s32 i, j, chn_id, ret;

    for (i = 0; i < OT_AI_MAX_CHN_NUM; i++) {
        chn_id = ai_get_chn_id(dev_id, i);
        ret = osal_sem_init(&g_ai_chn[chn_id].sem, 1);
        if (ret != TD_SUCCESS) {
            ai_err_trace("ai_chn(%d,%d) sem init failed with 0x%x.\n", dev_id, i, ret);
            goto destroy_sema;
        }
    }

    return TD_SUCCESS;
destroy_sema:
    for (j = i - 1; j >= 0; j--) {
        chn_id = ai_get_chn_id(dev_id, j);
        osal_sem_destroy(&g_ai_chn[chn_id].sem);
    }

    return OT_ERR_AI_NOT_READY;
}

static td_void ai_chn_sem_destroy(ot_audio_dev dev_id)
{
    td_s32 i, chn_id;

    for (i = 0; i < OT_AI_MAX_CHN_NUM; i++) {
        chn_id = ai_get_chn_id(dev_id, i);
        osal_sem_destroy(&g_ai_chn[chn_id].sem);
    }
}

static td_s32 ai_chn_wait_init(ot_audio_dev dev_id)
{
    td_s32 i, j, chn_id, ret;

    for (i = 0; i < OT_AI_MAX_CHN_NUM; i++) {
        chn_id = ai_get_chn_id(dev_id, i);

        ret = osal_wait_init(&g_ai_chn[chn_id].user_wait);
        if (ret != TD_SUCCESS) {
            ai_err_trace("ai_chn(%d,%d) user_wait init failed with 0x%x.\n", dev_id, i, ret);
            goto destroy_wait;
        }

        ret = osal_wait_init(&g_ai_chn[chn_id].aie_wait);
        if (ret != TD_SUCCESS) {
            ai_err_trace("ai_chn(%d,%d) aie_wait init failed with 0x%x.\n", dev_id, i, ret);
            osal_wait_destroy(&g_ai_chn[chn_id].user_wait);
            goto destroy_wait;
        }

        ret = osal_wait_init(&g_ai_chn[chn_id].raw_wait);
        if (ret != TD_SUCCESS) {
            ai_err_trace("ai_chn(%d,%d) raw_wait init failed with 0x%x.\n", dev_id, i, ret);
            osal_wait_destroy(&g_ai_chn[chn_id].aie_wait);
            osal_wait_destroy(&g_ai_chn[chn_id].user_wait);
            goto destroy_wait;
        }
    }

    return TD_SUCCESS;
destroy_wait:
    for (j = i - 1; j >= 0; j--) {
        chn_id = ai_get_chn_id(dev_id, j);
        osal_wait_destroy(&g_ai_chn[chn_id].raw_wait);
        osal_wait_destroy(&g_ai_chn[chn_id].aie_wait);
        osal_wait_destroy(&g_ai_chn[chn_id].user_wait);
    }

    return OT_ERR_AI_NOT_READY;
}

static td_void ai_chn_wait_destroy(ot_audio_dev dev_id)
{
    td_s32 i, chn_id;

    for (i = 0; i < OT_AI_MAX_CHN_NUM; i++) {
        chn_id = ai_get_chn_id(dev_id, i);
        osal_wait_destroy(&g_ai_chn[chn_id].raw_wait);
        osal_wait_destroy(&g_ai_chn[chn_id].aie_wait);
        osal_wait_destroy(&g_ai_chn[chn_id].user_wait);
    }
}

static td_s32 ai_drv_sem_wait_init(ot_audio_dev dev_id)
{
    td_s32 ret;
    aio_dev_ctx *aio_dev = &g_ai_dev[dev_id];

    ret = ai_chn_sem_init(dev_id);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    ret = ai_chn_wait_init(dev_id);
    if (ret != TD_SUCCESS) {
        goto destroy_sema;
    }

    ret = osal_sem_init(&aio_dev->sem, 1);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_dev(%d) sem init failed with 0x%x.\n", dev_id, ret);
        ret = OT_ERR_AI_NOT_READY;
        goto destroy_wait;
    }

    return TD_SUCCESS;
destroy_wait:
    ai_chn_wait_destroy(dev_id);
destroy_sema:
    ai_chn_sem_destroy(dev_id);

    return ret;
}

static td_void ai_drv_sem_wait_destroy(ot_audio_dev dev_id)
{
    aio_dev_ctx *aio_dev = &g_ai_dev[dev_id];

    osal_sem_destroy(&aio_dev->sem);

    ai_chn_wait_destroy(dev_id);

    ai_chn_sem_destroy(dev_id);
}

td_s32 ai_dev_init(ot_audio_dev audio_dev_id)
{
    aio_dev_ctx *aio_dev = &g_ai_dev[audio_dev_id];
    td_s32 i, chn_id;
    td_s32 ret;

    if ((aio_dev->inited == TD_TRUE) || (aio_dev->enable == TD_TRUE)) {
        return TD_SUCCESS;
    }

    (td_void)memset_s(aio_dev, sizeof(aio_dev_ctx), 0, sizeof(aio_dev_ctx));
    aio_dev->enable = TD_FALSE;

    ret = ai_drv_dev_init(audio_dev_id);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    ai_drv_set_dma_isr(ai_dma_callback);

    for (i = 0; i < OT_AI_MAX_CHN_NUM; i++) {
        chn_id = ai_get_chn_id(audio_dev_id, i);
        (td_void)memset_s(&g_ai_chn[chn_id], sizeof(ai_chn_ctx), 0, sizeof(ai_chn_ctx));
    }

    ret = ai_drv_sem_wait_init(audio_dev_id);
    if (ret != TD_SUCCESS) {
        goto dev_deinit;
    }

    ret = aio_spin_lock_init(&aio_dev->spinlock);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_dev(%d) spin_lock init failed with 0x%x.\n", audio_dev_id, ret);
        ret = OT_ERR_AI_NOT_READY;
        goto sema_wait_destroy;
    }

    aio_dev->inited = TD_TRUE;
    aio_dev->cfg = TD_FALSE;

    return TD_SUCCESS;

sema_wait_destroy:
    ai_drv_sem_wait_destroy(audio_dev_id);
dev_deinit:
    ai_drv_dev_deinit(audio_dev_id);

    return ret;
}

td_s32 ai_dev_exit(ot_audio_dev audio_dev_id)
{
    td_s32 ret;
    td_u32 chn, i;
    aio_dev_ctx *aio_dev = &g_ai_dev[audio_dev_id];
    td_bool force_exit;

    if (!aio_dev->inited) {
        return TD_SUCCESS;
    }

    ret = ai_drv_dev_deinit(audio_dev_id);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* disable all AI channel */
    for (i = 0; i < aio_dev->aio_attr.chn_cnt; i++) {
        chn = ai_get_chn_id(audio_dev_id, i);
        if (g_ai_chn[chn].chn_state != AIO_CHN_ORIGINAL) {
            g_ai_chn[chn].aec_ao_dev = -1;
            g_ai_chn[chn].chn_state = AIO_CHN_DISABLE;

            /*
             * 系统退出时，唤醒可能一直阻塞的等待队列。
             * (否则在某些异常情况下，再次运行程序时，由于重新初始化等待队列导致正阻塞中的队列挂死)
             */
            osal_wait_wakeup(&g_ai_chn[chn].user_wait);
            osal_wait_wakeup(&g_ai_chn[chn].aie_wait);
            osal_wait_wakeup(&g_ai_chn[chn].raw_wait);
        }
    }

    force_exit = TD_TRUE;
    ret = ai_disable_dev(audio_dev_id, force_exit);
    if (ret != TD_SUCCESS) {
        ai_err_trace("ai_dev(%d) exit failed with 0x%x!\n", audio_dev_id, ret);
        return ret;
    }

    for (i = 0; i < OT_AI_MAX_CHN_NUM; i++) {
        chn = ai_get_chn_id(audio_dev_id, i);
        osal_wait_destroy(&g_ai_chn[chn].user_wait);
        osal_wait_destroy(&g_ai_chn[chn].aie_wait);
        osal_wait_destroy(&g_ai_chn[chn].raw_wait);
        osal_sem_destroy(&g_ai_chn[chn].sem);
    }

    aio_spin_lock_destroy(&aio_dev->spinlock);
    osal_sem_destroy(&aio_dev->sem);
    aio_dev->inited = TD_FALSE;

    return TD_SUCCESS;
}

/* register DMA ISR */
td_void ai_dma_callback(ot_audio_dev audio_dev_id)
{
    unsigned long lock_flag;
    td_s32 ret;

    aio_spin_lock_irqsave(&g_ai_dev[audio_dev_id].spinlock, lock_flag);

    /* if device had stopped,return */
    if (g_ai_dev[audio_dev_id].enable == TD_FALSE) {
        aio_spin_unlock_irqrestore(&g_ai_dev[audio_dev_id].spinlock, lock_flag);
        return;
    }

    ret = ai_get_chn_data(audio_dev_id);
    if (ret != TD_SUCCESS) {
        ai_warn_trace("ai_dev(%d) fails to get chn data.\n", audio_dev_id);
    }

    ret = ai_send_chn_data(audio_dev_id);
    if (ret != TD_SUCCESS) {
        ai_warn_trace("ai_dev(%d) fails to send chn data.\n", audio_dev_id);
    }

    aio_spin_unlock_irqrestore(&g_ai_dev[audio_dev_id].spinlock, lock_flag);

    return;
}

ai_chn_ctx *ai_get_chn_ctx(td_s32 chn_id)
{
    return &g_ai_chn[chn_id];
}

aio_dev_ctx *ai_get_dev_ctx(ot_audio_dev audio_dev_id)
{
    return &g_ai_dev[audio_dev_id];
}

td_s32 ai_clr_dev_attr(ot_audio_dev audio_dev_id)
{
    td_s32 ret;
    aio_dev_ctx *aio_dev = TD_NULL;

    ai_check_func_entrance_return(OT_ID_AIO);
    ai_check_dev_return(audio_dev_id);

    aio_dev = &g_ai_dev[audio_dev_id];

    if (osal_sem_down(&aio_dev->sem)) {
        return -ERESTARTSYS;
    }

    /* 设备没有禁止时不能清设备属性 */
    if (aio_dev->enable == TD_TRUE) {
        ai_err_trace("ai_dev(%d) is busy, disable it first.\n", audio_dev_id);
        osal_sem_up(&aio_dev->sem);
        return OT_ERR_AI_NOT_PERM;
    }

    ret = ai_drv_clr_dev_attr(audio_dev_id);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&aio_dev->sem);
        return ret;
    }

    aio_dev->cfg = TD_FALSE;
    osal_sem_up(&aio_dev->sem);

    return ret;
}
