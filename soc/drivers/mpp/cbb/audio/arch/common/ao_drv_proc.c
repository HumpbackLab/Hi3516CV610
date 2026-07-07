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

#include "ao_drv_proc.h"
#include "aio_pub.h"
#include "ao_drv.h"
#include "sys_ext.h"

static td_void ao_drv_proc_show_attr(struct osal_proc_dir_entry *s)
{
    td_u32 i;
    aio_drv_dev_ctx *ao_drv_ctx = TD_NULL;

    /* 设备属性 */
    call_sys_print_proc_title(s, "ao dev attr");
    osal_seq_printf(s->seqfile, "%6s" "%10s" "%11s" "%13s" "%11s" "%9s" "%11s" "%10s" "%11s" "%13s" "%11s\n",
                    "ao_dev", "i2s_type", "work_mode", "sample_rate", "bit_width", "chn_cnt",
                    "clk_share", "snd_mode", "point_num", "expand_flag", "frame_num");
    for (i = OT_AO_DEV_MIN_NUM; i < OT_AO_DEV_MAX_NUM; i++) {
        ao_drv_ctx = ao_drv_get_drv_dev_ctx(i);
        if (ao_drv_ctx->enable == TD_FALSE) {
            continue;
        }

        osal_seq_printf(s->seqfile, "%6d" "%10s" "%11s" "%13s" "%11s" "%9d" "%11d" "%10s" "%11d" "%13d" "%11d\n",
                        i,
                        audio_print_i2s_type(ao_drv_ctx->aio_attr.i2s_type),
                        audio_print_work_mode(ao_drv_ctx->aio_attr.work_mode),
                        audio_print_sample_rate(ao_drv_ctx->aio_attr.sample_rate),
                        audio_print_bit_width(ao_drv_ctx->aio_attr.bit_width),
                        ao_drv_ctx->aio_attr.chn_cnt,
                        ao_drv_ctx->aio_attr.clk_share,
                        audio_print_sound_mode(ao_drv_ctx->aio_attr.snd_mode),
                        ao_drv_ctx->aio_attr.point_num_per_frame,
                        ao_drv_ctx->aio_attr.expand_flag,
                        ao_drv_ctx->aio_attr.frame_num);
    }
}

static td_void ao_drv_proc_show_status(struct osal_proc_dir_entry *s)
{
    td_u32 i;
    aio_drv_dev_ctx *ao_drv_ctx = TD_NULL;

    /* 设备状态 */
    call_sys_print_proc_title(s, "ao dev status0");
    osal_seq_printf(s->seqfile, "%6s" "%15s" "%11s" "%15s" "%12s" "%16s" "%16s" "%11s" "%10s\n",
                    "ao_dev", "interrupt_cnt", "fifo_cnt", "buf_empty_cnt",
                    "frame_time", "min_frame_time", "max_frame_time", "trans_len", "isr_time");
    for (i = OT_AO_DEV_MIN_NUM; i < OT_AO_DEV_MAX_NUM; i++) {
        ao_drv_ctx = ao_drv_get_drv_dev_ctx(i);
        if (ao_drv_ctx->enable == TD_FALSE) {
            continue;
        }

        osal_seq_printf(s->seqfile, "%6d" "%15u" "%11u" "%15u" "%12d" "%16d" "%16d" "%11d" "%10d\n",
                        i,
                        ao_drv_ctx->int_cnt,
                        ao_drv_ctx->fifo_int_cnt,
                        ao_drv_ctx->buf_int_cnt,
                        ao_drv_ctx->frm_time,
                        ao_drv_ctx->min_frm_time,
                        ao_drv_ctx->max_frm_time,
                        ao_drv_ctx->trans_len,
                        ao_drv_ctx->isr_time);
    }

    call_sys_print_proc_title(s, "ao dev status1");
    osal_seq_printf(s->seqfile, "%6s" "%14s" "%14s" "%11s" "%9s" "%13s" "%14s\n",
                    "ao_dev", "min_isr_time", "max_isr_time", "cb_phys", "cb_size", "read_offset", "write_offset");
    for (i = OT_AO_DEV_MIN_NUM; i < OT_AO_DEV_MAX_NUM; i++) {
        ao_drv_ctx = ao_drv_get_drv_dev_ctx(i);
        if (ao_drv_ctx->enable == TD_FALSE) {
            continue;
        }

        osal_seq_printf(s->seqfile, "%6d" "%14d" "%14d" "%11llx" "%9d" "%13x" "%14x\n",
                        i,
                        ao_drv_ctx->min_isr_time,
                        ao_drv_ctx->max_isr_time,
                        ao_drv_ctx->cir_buf.phys_addr,
                        ao_drv_ctx->cir_buf.buf_size,
                        ao_drv_ctx->cir_buf.rptr_off_set,
                        ao_drv_ctx->cir_buf.wptr_off_set);
    }
}

static td_void ao_drv_proc_show_extend_status(struct osal_proc_dir_entry *s)
{
    td_u32 i;
    aio_drv_dev_ctx *ao_drv_ctx = TD_NULL;

    /* 设备扩展状态 */
    call_sys_print_proc_title(s, "ao dev extend status");
    osal_seq_printf(s->seqfile, "%6s"    "%12s"      "%6s"    "%8s\n",
                    "ao_dev", "track_mode", "mute", "volume");
    for (i = OT_AO_DEV_MIN_NUM; i < OT_AO_DEV_MAX_NUM; i++) {
        ao_drv_ctx = ao_drv_get_drv_dev_ctx(i);
        if (ao_drv_ctx->enable == TD_FALSE) {
            continue;
        }

        osal_seq_printf(s->seqfile, "%6d" "%12d" "%6s" "%8d\n",
                        i,
                        ao_drv_ctx->track_mode,
                        audio_print_state(ao_drv_ctx->mute),
                        ao_drv_ctx->volume);
    }
}

td_s32 ao_drv_proc_show(struct osal_proc_dir_entry *s)
{
    /* 设备属性 */
    ao_drv_proc_show_attr(s);

    /* 设备状态 */
    ao_drv_proc_show_status(s);

    /* 设备扩展状态 */
    ao_drv_proc_show_extend_status(s);

    return 0;
}
