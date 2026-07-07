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

#include "ao_proc.h"
#include "ao_drv_proc.h"
#include "aio_pub.h"
#include "ao_trans.h"
#include "sys_ext.h"

typedef struct {
    td_bool anr_show;
    td_bool agc_show;
    td_bool eq_show;
    td_bool hpf_show;
    td_bool hs_show;
} ao_proc_vqe_show_state;

static td_void ao_anr_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ao_chn_ctx *ao_chn_info = TD_NULL;

    /* 通道状态 */
    call_sys_print_proc_title(s, "ao chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%14s" "%19s" "%20s\n",
                    "ao_dev", "ao_chn", "state", "anr_open", "usr_mode",
                    "nr_intensity", "noise_db_threshold", "music_probe_switch");

    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        aio_dev = ao_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ao_get_chn_id(i, j);
            ao_chn_info = ao_get_chn_ctx(chn);
            if (ao_chn_info->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s",
                            i, j, audio_print_chn_state(ao_chn_info->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%14d" "%19d" "%20d\n",
                            audio_print_state(ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.anr_open),
                            audio_print_vqe_state(ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.anr_cfg.usr_mode),
                            ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.anr_cfg.nr_intensity,
                            ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.anr_cfg.noise_db_threshold,
                            ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.anr_cfg.music_probe_switch);
        }
    }
}

static td_void ao_agc_basic_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ao_chn_ctx *ao_chn = TD_NULL;

    /* 通道状态 */
    call_sys_print_proc_title(s, "ao chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%23s" "%14s" "%13s" "%10s" "%13s\n",
                    "ao_dev", "ao_chn", "state", "agc_open", "usr_mode", "noise_suppress_switch", "adjust_speed",
                    "improve_snr", "max_gain", "noise_floor");
    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        aio_dev = ao_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ao_get_chn_id(i, j);
            ao_chn = ao_get_chn_ctx(chn);
            if (ao_chn->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s",
                            i, j, audio_print_chn_state(ao_chn->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%23d" "%14d" "%13d" "%10d" "%13d\n",
                            audio_print_state(ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_open),
                            audio_print_vqe_state(ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_cfg.usr_mode),
                            ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_cfg.noise_suppress_switch,
                            ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_cfg.adjust_speed,
                            ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_cfg.improve_snr,
                            ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_cfg.max_gain,
                            ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_cfg.noise_floor);
        }
    }
}

static td_void ao_agc_extend_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ao_chn_ctx *ao_chn = TD_NULL;

    /* 通道状态 */
    call_sys_print_proc_title(s, "ao chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%13s" "%14s" "%9s\n",
                    "ao_dev", "ao_chn", "state", "agc_open", "usr_mode", "output_mode", "target_level", "use_hpf");
    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        aio_dev = ao_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ao_get_chn_id(i, j);
            ao_chn = ao_get_chn_ctx(chn);
            if (ao_chn->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s",
                            i, j, audio_print_chn_state(ao_chn->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%13d" "%14d" "%9d\n",
                            audio_print_state(ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_open),
                            audio_print_vqe_state(ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_cfg.usr_mode),
                            ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_cfg.output_mode,
                            ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_cfg.target_level,
                            ao_chn->ao_vqe_dbg.ao_vqe_cfg.agc_cfg.use_hpf);
        }
    }
}

static td_void ao_agc_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    /* AGC basic参数 */
    ao_agc_basic_proc(s, vqe_index);

    /* AGC extend参数 */
    ao_agc_extend_proc(s, vqe_index);
}

static td_void ao_eq_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ao_chn_ctx *ao_chn_temp = TD_NULL;

    /* 通道状态 */
    call_sys_print_proc_title(s, "ao chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%9s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s\n",
                    "ao_dev", "ao_chn", "state", "eq_open",
                    "100", "200", "250", "350", "500", "800", "1.2k", "2.5k", "4k", "8k");

    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        aio_dev = ao_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ao_get_chn_id(i, j);
            ao_chn_temp = ao_get_chn_ctx(chn);
            if (ao_chn_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s",
                            i, j, audio_print_chn_state(ao_chn_temp->chn_state));
            osal_seq_printf(s->seqfile, "%9s" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d\n",
                            audio_print_state(ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_open),
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_cfg.gain_db[0],
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_cfg.gain_db[1],
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_cfg.gain_db[2], /* 2:index */
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_cfg.gain_db[3], /* 3:index */
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_cfg.gain_db[4], /* 4:index */
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_cfg.gain_db[5], /* 5:index */
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_cfg.gain_db[6], /* 6:index */
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_cfg.gain_db[7], /* 7:index */
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_cfg.gain_db[8], /* 8:index */
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_cfg.gain_db[9]); /* 9:index */
        }
    }
}

static td_void ao_hpf_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ao_chn_ctx *ao_chn = TD_NULL;

    /* 通道状态 */
    call_sys_print_proc_title(s, "ao chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s"    "%8s"   "%8s"   "%10s"   "%10s"     "%10s\n",
                    "ao_dev", "ao_chn", "state", "hpf_open", "usr_mode", "hpf_freq");

    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        aio_dev = ao_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ao_get_chn_id(i, j);
            ao_chn = ao_get_chn_ctx(chn);
            if (ao_chn->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s",
                            i, j, audio_print_chn_state(ao_chn->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%10d\n",
                            audio_print_state(ao_chn->ao_vqe_dbg.ao_vqe_cfg.hpf_open),
                            audio_print_vqe_state(ao_chn->ao_vqe_dbg.ao_vqe_cfg.hpf_cfg.usr_mode),
                            ao_chn->ao_vqe_dbg.ao_vqe_cfg.hpf_cfg.hpf_freq);
        }
    }
}

static td_void ao_hs_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ao_chn_ctx *ao_chn_info = TD_NULL;

    /* 通道状态 */
    call_sys_print_proc_title(s, "ao chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%9s" "%10s" "%11s" "%10s" "%11s" "%13s" "%11s\n",
                    "ao_dev", "ao_chn", "state", "hs_open", "usr_mode",
                    "hold_time", "min_gain", "threshold", "smooth_time", "freq_move");

    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        aio_dev = ao_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ao_get_chn_id(i, j);
            ao_chn_info = ao_get_chn_ctx(chn);
            if (ao_chn_info->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s",
                            i, j, audio_print_chn_state(ao_chn_info->chn_state));
            osal_seq_printf(s->seqfile, "%9s" "%10s" "%11d" "%10d" "%11d" "%13d" "%11d\n",
                            audio_print_state(ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.hs_open),
                            audio_print_vqe_state(ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.hs_cfg.usr_mode),
                            ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.hs_cfg.hold_time,
                            ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.hs_cfg.min_gain,
                            ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.hs_cfg.threshold,
                            ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.hs_cfg.smooth_time,
                            ao_chn_info->ao_vqe_dbg.ao_vqe_cfg.hs_cfg.freq_move);
        }
    }
}

static td_void ao_chn_vqe_mod_proc(struct osal_proc_dir_entry *s, ao_proc_vqe_show_state *vqe_mod_show)
{
    td_u32 vqe_index_temp = 0;

    if (vqe_mod_show->anr_show) {
        ao_anr_proc(s, &vqe_index_temp);
    }

    if (vqe_mod_show->agc_show) {
        ao_agc_proc(s, &vqe_index_temp);
    }

    if (vqe_mod_show->eq_show) {
        ao_eq_proc(s, &vqe_index_temp);
    }

    if (vqe_mod_show->hpf_show) {
        ao_hpf_proc(s, &vqe_index_temp);
    }

    if (vqe_mod_show->hs_show) {
        ao_hs_proc(s, &vqe_index_temp);
    }
}

static td_void ao_chn_set_vqe_mod_state(ao_vqe_info *ao_vqe_dbg_info, ao_proc_vqe_show_state *vqe_mod_show)
{
    if (ao_vqe_dbg_info->ao_vqe_cfg.anr_open) {
        vqe_mod_show->anr_show = TD_TRUE;
    }

    if (ao_vqe_dbg_info->ao_vqe_cfg.agc_open) {
        vqe_mod_show->agc_show = TD_TRUE;
    }

    if (ao_vqe_dbg_info->ao_vqe_cfg.eq_open) {
        vqe_mod_show->eq_show = TD_TRUE;
    }

    if (ao_vqe_dbg_info->ao_vqe_cfg.hpf_open) {
        vqe_mod_show->hpf_show = TD_TRUE;
    }

    if (ao_vqe_dbg_info->ao_vqe_cfg.hs_open) {
        vqe_mod_show->hs_show = TD_TRUE;
    }
}

static td_void ao_chn_vqe_proc(struct osal_proc_dir_entry *s)
{
    td_u32 i, j, chn;

    td_bool vqe_show = TD_FALSE;
    ao_proc_vqe_show_state ao_vqe_mod_show_temp = { 0 };

    aio_dev_ctx *aio_dev = TD_NULL;
    ao_chn_ctx *ao_chn_temp = TD_NULL;

    /* 通道状态 */
    call_sys_print_proc_title(s, "ao chn vqe status0");
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%12s" "%8s" "%11s" "%5s" "%5s" "%5s" "%5s" "%5s" "%12s\n",
                    "ao_dev", "ao_chn", "state", "vqe_open", "work_state", "rate",
                    "point_num", "anr", "agc", "eq", "hpf", "hs", "write_file");

    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        aio_dev = ao_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ao_get_chn_id(i, j);
            ao_chn_temp = ao_get_chn_ctx(chn);
            if (ao_chn_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            if (ao_chn_temp->ao_vqe_dbg.vqe_enable) {
                vqe_show = TD_TRUE;
            }

            /* 配置待显示proc信息的vqe模块 */
            ao_chn_set_vqe_mod_state(&(ao_chn_temp->ao_vqe_dbg), &ao_vqe_mod_show_temp);

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s",
                            i, j, audio_print_chn_state(ao_chn_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%12s" "%8s" "%11d" "%5s" "%5s" "%5s" "%5s" "%5s" "%12s\n",
                            audio_print_state(ao_chn_temp->ao_vqe_dbg.vqe_enable),
                            audio_print_vqe_mode(ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.work_state),
                            audio_print_sample_rate(ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.work_sample_rate),
                            ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.frame_sample,
                            audio_print_state(ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.anr_open),
                            audio_print_state(ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.agc_open),
                            audio_print_state(ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.eq_open),
                            audio_print_state(ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.hpf_open),
                            audio_print_state(ao_chn_temp->ao_vqe_dbg.ao_vqe_cfg.hs_open),
                            audio_print_state(ao_chn_temp->save_file_info.cfg));
        }
    }

    if (!vqe_show) {
        return;
    }

    /* 各vqe模块的proc */
    ao_chn_vqe_mod_proc(s, &ao_vqe_mod_show_temp);

    return;
}

static td_void ao_chn_status_proc(struct osal_proc_dir_entry *s)
{
    td_u32 i, j, chn;
    td_s16 *data0 = TD_NULL;
    td_s16 *data1 = TD_NULL;

    aio_dev_ctx *aio_dev = TD_NULL;
    ao_chn_ctx *ao_chn_temp = TD_NULL;

    /* 通道状态 */
    call_sys_print_proc_title(s, "ao chn status");
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%8s" "%8s" "%12s" "%11s" "%11s" "%15s" "%11s" "%9s" "%10s\n",
                    "ao_dev", "ao_chn", "state", "read", "write", "buf_empty",
                    "data0", "data1", "resample_open", "point_num", "in_rate", "out_rate");

    for (i = OT_AO_DEV_MIN_NUM; i < OT_AO_DEV_MAX_NUM; i++) {
        aio_dev = ao_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        for (j = 0; j < OT_AO_MAX_CHN_NUM; j++) {
            chn = i * OT_AO_MAX_CHN_NUM + j;
            ao_chn_temp = ao_get_chn_ctx(chn);
            if ((ao_chn_temp->chn_state != AIO_CHN_ENABLE) && (ao_chn_temp->chn_state != AIO_CHN_PAUSE)) {
                continue;
            }

            data0 = (td_s16*)(ao_chn_temp->buf.pack[0].data);
            data1 = data0 + 1;
            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s" "%8d" "%8d" "%12u" "%11x" "%11x" "%15s" "%11d" "%9s" "%10s\n",
                            i, j,
                            audio_print_chn_state(ao_chn_temp->chn_state),
                            ao_chn_temp->buf.read,
                            ao_chn_temp->buf.write,
                            ao_chn_temp->int_lost,
                            ot_check_signal_16bit(data0),
                            ot_check_signal_16bit(data1),
                            audio_print_state(ao_chn_temp->resmp_dbg.resmp_enable),
                            ao_chn_temp->resmp_dbg.resmp_attr.in_point_num,
                            audio_print_sample_rate(ao_chn_temp->resmp_dbg.resmp_attr.in_sample_rate),
                            audio_print_sample_rate(ao_chn_temp->resmp_dbg.resmp_attr.out_sample_rate));
        }
    }
}

td_s32 ao_proc_show(struct osal_proc_dir_entry *s)
{
    if (ckfn_sys_entry() == TD_FALSE) {
        ao_err_trace("sys module not insert!\n");
        return OT_ERR_AO_NOT_READY;
    }

    if (ckfn_sys_print_proc_title() == TD_FALSE) {
        ao_err_trace("print proc title is null!\n");
        return OT_ERR_AO_NOT_READY;
    }

    osal_seq_printf(s->seqfile, "\n[AO] Version: ["OT_MPP_VERSION"], Build Time["__DATE__", "__TIME__"]\n\n");

    /* AO设备状态 */
    ao_drv_proc_show(s);

    /* AO通道状态 */
    ao_chn_status_proc(s);

    /* AO通道的VQE状态 */
    ao_chn_vqe_proc(s);

    return TD_SUCCESS;
}
