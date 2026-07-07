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

#include "ai_proc.h"
#include "ai_drv_proc.h"
#include "aio_pub.h"
#include "ai_trans.h"
#include "sys_ext.h"

typedef struct {
    td_bool anr_show;
    td_bool agc_show;
    td_bool aec_show;
    td_bool eq_show;
    td_bool hpf_show;
    td_bool rnr_show;
    td_bool hdr_show;
    td_bool drc_show;
    td_bool peq_show;

    /* TalkV2 VQE */
    td_bool talkv2_pnr_show;
    td_bool talkv2_nr_show;
    td_bool talkv2_agc_show;
    td_bool talkv2_eq_show;
    td_bool talkv2_drc_show;
    td_bool talkv2_limiter_show;
    td_bool talkv2_dereverb_show;
    td_bool talkv2_fmp_show;
    td_bool talkv2_aec_show;
    td_bool talkv2_wnr_show;
    td_bool talkv2_hs_show;
} ai_proc_vqe_show_state;

static td_char *ai_print_vqe_type(ai_vqe_intf intf)
{
    switch (intf) {
        case AI_VQE_INTF_NONE:
            return "none";
        case AI_VQE_INTF_HIFI:
            return "hifi";
        case AI_VQE_INTF_TALK:
            return "talk";
        case AI_VQE_INTF_RECORD:
            return "record";
        case AI_VQE_INTF_TALKV2:
            return "talkv2";
        default:
            return TD_NULL;
    }
}

static td_void ai_anr_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s"    "%8s"    "%8s"    "%10s"    "%10s"    "%14s"    "%19s"    "%20s\n",
                    "ai_dev", "ai_chn", "state", "anr_open", "usr_mode",
                    "nr_intensity", "noise_db_threshold", "music_probe_switch");
    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%14d" "%19d" "%20d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.anr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.anr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.anr_cfg.nr_intensity,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.anr_cfg.noise_db_threshold,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.anr_cfg.music_probe_switch);
        }
    }
}

static td_void ai_agc_basic_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%23s" "%14s"
                    "%13s" "%10s" "%13s\n",
                    "ai_dev", "ai_chn", "state", "agc_open", "usr_mode", "noise_suppress_switch", "adjust_speed",
                    "improve_snr", "max_gain", "noise_floor");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%23d" "%14d" "%13d" "%10d" "%13d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_cfg.noise_suppress_switch,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_cfg.adjust_speed,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_cfg.improve_snr,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_cfg.max_gain,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_cfg.noise_floor);
        }
    }
}

static td_void ai_agc_extend_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%13s" "%14s" "%9s\n",
                    "ai_dev", "ai_chn", "state", "agc_open", "usr_mode", "output_mode", "target_level", "use_hpf");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%13d" "%14d" "%9d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_cfg.output_mode,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_cfg.target_level,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.agc_cfg.use_hpf);
        }
    }
}

static td_void ai_agc_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    /* AGC basic参数 */
    ai_agc_basic_proc(s, vqe_index);

    /* AGC extend参数 */
    ai_agc_extend_proc(s, vqe_index);
}

static td_void ai_eq_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%9s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s\n",
                    "ai_dev", "ai_chn", "state", "eq_open",
                    "100", "200", "250", "350", "500", "800", "1.2k", "2.5k", "4k", "8k");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }
            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%9s" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_open),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_cfg.gain_db[0],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_cfg.gain_db[1],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_cfg.gain_db[2], /* 2:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_cfg.gain_db[3], /* 3:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_cfg.gain_db[4], /* 4:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_cfg.gain_db[5], /* 5:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_cfg.gain_db[6], /* 6:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_cfg.gain_db[7], /* 7:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_cfg.gain_db[8], /* 8:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_cfg.gain_db[9]); /* 9:index */
        }
    }
}

static td_void ai_hpf_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%10s\n",
                    "ai_dev", "ai_chn", "state", "hpf_open", "usr_mode", "hpf_freq");
    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%10d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.hpf_open),
                            audio_print_vqe_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.hpf_cfg.usr_mode),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.hpf_cfg.hpf_freq);
        }
    }
}

static td_void ai_rnr_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%14s" "%17s" "%9s\n",
                    "ai_dev", "ai_chn", "state", "rnr_open", "usr_mode", "max_nr_level", "noise_threshold", "nr_mode");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%14d" "%17d" "%9d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.rnr_open),
                            audio_print_vqe_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.rnr_cfg.usr_mode),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.rnr_cfg.max_nr_level,
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.rnr_cfg.noise_threshold,
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.rnr_cfg.nr_mode);
        }
    }
}

static td_void ai_aec_base_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%8s" "%10s" "%17s" "%23s\n",
                    "ai_dev", "ai_chn", "state", "aec_open", "usr_mode",  "aec_ao", "aec_fail",
                    "cozy_noisy_mode", "double_talk_threshold");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" " (%2d,%2d)" "%10d" "%17s" "%23d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.usr_mode),
                            chn_ctx->aec_ao_dev, chn_ctx->aec_ao_chn,
                            chn_ctx->aec_fail,
                            audio_print_aec_mode(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.cozy_noisy_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.double_talk_threshold);
        }
    }
}

static td_void ai_aec_extend_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%22s" "%23s\n",
                    "ai_dev", "ai_chn", "state", "aec_open", "usr_mode",
                    "near_all_pass_energy", "near_clean_sup_energy");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%22d" "%23d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.near_all_pass_energy,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.near_clean_sup_energy);
        }
    }
}

static td_void ai_aec_voice_protect_freq_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%22s" "%23s\n",
                    "ai_dev", "ai_chn", "state", "aec_open", "usr_mode",
                    "voice_protect_freq_l", "voice_protect_freq_l1");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%22d" "%23d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.voice_protect_freq_l,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.voice_protect_freq_l1);
        }
    }
}

static td_void ai_aec_echo_band_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    /* 通道状态--------------------------------------------------------------- */
    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%15s" "%16s" "%16s" "%17s\n",
                    "ai_dev", "ai_chn", "state", "aec_open", "usr_mode",
                    "echo_band_low", "echo_band_high", "echo_band_low2", "echo_band_high2");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%15d" "%16d" "%16d" "%17d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.echo_band_low,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.echo_band_high,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.echo_band_low2,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.echo_band_high2);
        }
    }
}

static td_void ai_aec_erl_band_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    /* 通道状态--------------------------------------------------------------- */
    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%13s" "%13s" "%13s" "%13s" "%13s" "%13s\n",
                    "ai_dev", "ai_chn", "state", "aec_open", "usr_mode",
                    "erl_band[0]", "erl_band[1]", "erl_band[2]", "erl_band[3]", "erl_band[4]", "erl_band[5]");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%13d" "%13d" "%13d" "%13d" "%13d" "%13d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_open),
                            audio_print_vqe_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.usr_mode),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl_band[0],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl_band[1],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl_band[2], /* 2:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl_band[3], /* 3:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl_band[4], /* 4:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl_band[5]); /* 5:index */
        }
    }
}

static td_void ai_aec_erl_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    /* 通道状态--------------------------------------------------------------- */
    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s\n",
                    "ai_dev", "ai_chn", "state", "aec_open", "usr_mode",
                    "erl[0]", "erl[1]", "erl[2]", "erl[3]", "erl[4]", "erl[5]", "erl[6]");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_open),
                            audio_print_vqe_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.usr_mode),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl[0],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl[1],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl[2], /* 2:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl[3], /* 3:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl[4], /* 4:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl[5], /* 5:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_cfg.erl[6]); /* 6:index */
        }
    }
}

static td_void ai_aec_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    /* AEC基本参数 */
    ai_aec_base_proc(s, vqe_index);

    /* AEC extend参数 */
    ai_aec_extend_proc(s, vqe_index);

    /* AEC voice_protect_freq参数 */
    ai_aec_voice_protect_freq_proc(s, vqe_index);

    /* Echo Band参数 */
    ai_aec_echo_band_proc(s, vqe_index);

    /* ERL Band参数 */
    ai_aec_erl_band_proc(s, vqe_index);

    /* ERL参数 */
    ai_aec_erl_proc(s, vqe_index);
}

static td_void ai_drc_base_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%13s" "%14s\n",
                    "ai_dev", "ai_chn", "state", "drc_open", "usr_mode", "attack_time", "release_time");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%5d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%13d" "%14d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.drc_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.attack_time,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.release_time);
        }
    }
}

static td_void ai_drc_old_level_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%12s" "%12s" "%12s" "%12s" "%12s\n",
                    "ai_dev", "ai_chn", "state", "drc_open", "usr_mode",
                    "old_level0", "old_level1", "old_level2", "old_level3", "old_level4");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%12d" "%12d" "%12d" "%12d" "%12d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_open),
                            audio_print_vqe_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.usr_mode),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.old_level_db[0],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.old_level_db[1],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.old_level_db[2], /* 2:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.old_level_db[3], /* 3:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.old_level_db[4]); /* 4:index */
        }
    }
}

static td_void ai_drc_new_level_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%12s" "%12s" "%12s" "%12s" "%12s\n",
                    "ai_dev", "ai_chn", "state", "drc_open", "usr_mode",
                    "new_level0", "new_level1", "new_level2", "new_level3", "new_level4");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%12d" "%12d" "%12d" "%12d" "%12d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_open),
                            audio_print_vqe_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.usr_mode),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.new_level_db[0],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.new_level_db[1],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.new_level_db[2], /* 2:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.new_level_db[3], /* 3:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_cfg.new_level_db[4]); /* 4:index */
        }
    }
}

static td_void ai_drc_proc(struct osal_proc_dir_entry *entry, td_u32 *vqe_index)
{
    /* DRC基本参数 */
    ai_drc_base_proc(entry, vqe_index);

    /* Old Level参数 */
    ai_drc_old_level_proc(entry, vqe_index);

    /* New Level参数 */
    ai_drc_new_level_proc(entry, vqe_index);
}

#ifdef CONFIG_OT_HIFIVQE_SUPPORT
static td_void ai_peq_filter_type_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%10s"
                    "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s\n",
                    "ai_dev", "ai_chn", "state", "peq_open", "usr_mode", "band_num",
                    "filter0", "filter1", "filter2", "filter3", "filter4",
                    "filter5", "filter6", "filter7", "filter8", "filter9");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%10d"
                            "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_open),
                            audio_print_vqe_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.usr_mode),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.band_num,
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.filter_type[0],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.filter_type[1],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.filter_type[2], /* 2:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.filter_type[3], /* 3:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.filter_type[4], /* 4:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.filter_type[5], /* 5:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.filter_type[6], /* 6:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.filter_type[7], /* 7:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.filter_type[8], /* 8:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.filter_type[9]); /* 9:index */
        }
    }
}

static td_void ai_peq_gain_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    /* 通道状态--------------------------------------------------------------- */
    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%10s"
                    "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s\n",
                    "ai_dev", "ai_chn", "state", "peq_open", "usr_mode", "band_num",
                    "gain0", "gain1", "gain2", "gain3", "gain4",
                    "gain5", "gain6", "gain7", "gain8", "gain9");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%10d"
                            "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_open),
                            audio_print_vqe_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.usr_mode),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.band_num,
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.gain_db[0],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.gain_db[1],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.gain_db[2], /* 2:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.gain_db[3], /* 3:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.gain_db[4], /* 4:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.gain_db[5], /* 5:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.gain_db[6], /* 6:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.gain_db[7], /* 7:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.gain_db[8], /* 8:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.gain_db[9]); /* 9:index */
        }
    }
}

static td_void ai_peq_frequency_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    /* 通道状态--------------------------------------------------------------- */
    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%10s"
                    "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s\n",
                    "ai_dev", "ai_chn", "state", "peq_open", "usr_mode", "band_num",
                    "freq0", "freq1", "freq2", "freq3", "freq4", "freq5", "freq6", "freq7", "freq8", "freq9");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%10d"
                            "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_open),
                            audio_print_vqe_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.usr_mode),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.band_num,
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.frequency[0],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.frequency[1],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.frequency[2], /* 2:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.frequency[3], /* 3:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.frequency[4], /* 4:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.frequency[5], /* 5:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.frequency[6], /* 6:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.frequency[7], /* 7:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.frequency[8], /* 8:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.frequency[9]); /* 9:index */
        }
    }
}

static td_void ai_peq_q_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    /* 通道状态--------------------------------------------------------------- */
    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%10s"
                    "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s" "%8s\n",
                    "ai_dev", "ai_chn", "state", "peq_open", "usr_mode", "band_num",
                    "q0", "q1", "q2", "q3", "q4", "q5", "q6", "q7", "q8", "q9");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%10d"
                            "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d" "%8d\n",
                            audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_open),
                            audio_print_vqe_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.usr_mode),
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.band_num,
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.q[0],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.q[1],
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.q[2], /* 2:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.q[3], /* 3:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.q[4], /* 4:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.q[5], /* 5:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.q[6], /* 6:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.q[7], /* 7:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.q[8], /* 8:index */
                            chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_cfg.q[9]); /* 9:index */
        }
    }
}

static td_void ai_peq_proc(struct osal_proc_dir_entry *entry, td_u32 *vqe_index)
{
    /* PEQ Filter Type参数 */
    ai_peq_filter_type_proc(entry, vqe_index);

    /* PEQ Gain参数 */
    ai_peq_gain_proc(entry, vqe_index);

    /* PEQ Frequency参数 */
    ai_peq_frequency_proc(entry, vqe_index);

    /* PEQ Q值参数 */
    ai_peq_q_proc(entry, vqe_index);
}
#endif

static td_void ai_hdr_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%10s" "%10s" "%15s" "%10s" "%10s\n",
                    "ai_dev", "ai_chn", "state", "hdr_open", "usr_mode",
                    "max_gain", "min_gain", "mic_gain_step", "mic_gain", "callback");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%10d" "%10d" "%15d" "%10d" "%10p\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.hdr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.hdr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.hdr_cfg.max_gain_db,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.hdr_cfg.min_gain_db,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.hdr_cfg.mic_gain_step_db,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.hdr_cfg.mic_gain_db,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.hdr_cfg.callback);
        }
    }
}

static td_void ai_talkv2_pnr_base_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%16s" "%17s" "%14s" "%14s" "%10s\n",
                    "ai_dev", "ai_chn", "state", "pnr_open", "usr_mode", "min_gain_limit", "snr_prior_limit",
                    "ht_threshold", "hs_threshold", "alpha_ph");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%16d" "%17d" "%14d" "%14d" "%10d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.min_gain_limit,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.snr_prior_limit,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.ht_threshold,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.hs_threshold,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.alpha_ph);
        }
    }
}

static td_void ai_talkv2_pnr_extern_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%11s" "%17s" "%15s" "%9s\n",
                    "ai_dev", "ai_chn", "state", "pnr_open", "usr_mode", "alpha_psd", "prior_snr_fixed",
                    "cep_threshold", "cep_amp");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%11d" "%17d" "%15d" "%9d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.alpha_psd,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.prior_snr_fixed,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.cep_threshold,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.cep_amp);
        }
    }
}

static td_void ai_talkv2_pnr_other_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%18s" "%26s" "%12s" "%12s\n",
                    "ai_dev", "ai_chn", "state", "pnr_open", "usr_mode", "low_freq_protect",
                    "speech_protect_threshold", "hem_enable", "tcs_enable");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%18d" "%26d" "%12d" "%12d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.low_freq_protect,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.speech_protect_threshold,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.hem_enable,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_cfg.tcs_enable);
        }
    }
}

static td_void ai_talkv2_pnr_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    ai_talkv2_pnr_base_proc(s, vqe_index);
    ai_talkv2_pnr_extern_proc(s, vqe_index);
    ai_talkv2_pnr_other_proc(s, vqe_index);
}

static td_void ai_talkv2_nr_param0_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%9s" "%10s" "%16s" "%17s" "%14s" "%14s" "%11s\n",
                    "ai_dev", "ai_chn", "state", "nr_open", "usr_mode", "min_gain_limit", "snr_prior_limit",
                    "ht_threshold", "hs_threshold", "prior_snr");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%9s" "%10s" "%16d" "%17d" "%14d" "%14d" "%11d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.min_gain_limit,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.snr_prior_limit,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.ht_threshold,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.hs_threshold,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.prior_snr);
        }
    }
}

static td_void ai_talkv2_nr_param1_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%9s" "%10s" "%19s" "%27s" "%25s\n",
                    "ai_dev", "ai_chn", "state", "nr_open", "usr_mode", "snr_smooth_factor",
                    "speech_prob_smooth_factor", "noise_pwr_smooth_factor");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%9s" "%10s" "%19d" "%27d" "%25d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.snr_smooth_factor,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.speech_prob_smooth_factor,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.noise_pwr_smooth_factor);
        }
    }
}

static td_void ai_talkv2_nr_param2_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%9s" "%10s" "%26s" "%24s" "%10s" "%11s\n",
                    "ai_dev", "ai_chn", "state", "nr_open", "usr_mode", "low_freq_suppress_enable",
                    "low_freq_gain_suppress", "env_mode", "cep_alpha");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%9s" "%10s" "%26d" "%24d" "%10d" "%11d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.low_freq_suppress_enable,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.low_freq_gain_suppress,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.env_mode,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.cep_alpha);
        }
    }
}

static td_void ai_talkv2_nr_param3_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%9s" "%10s" "%16s" "%9s" "%14s" "%16s" "%16s\n",
                    "ai_dev", "ai_chn", "state", "nr_open", "usr_mode", "cep_threshold", "cep_amp", "gain_sm_mode",
                    "gain_sm_alpha1", "gain_sm_alpha2");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%9s" "%10s" "%16d" "%9d" "%14d" "%16d" "%16d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.cep_threshold,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.cep_amp,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.gain_sm_mode,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.gain_sm_alpha1,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.gain_sm_alpha2);
        }
    }
}

static td_void ai_talkv2_nr_param4_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%9s" "%10s" "%16s\n",
                    "ai_dev", "ai_chn", "state", "nr_open", "usr_mode", "gain_sm_alpha3");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%9s" "%10s" "%16d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_cfg.gain_sm_alpha3);
        }
    }
}

static td_void ai_talkv2_nr_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    ai_talkv2_nr_param0_proc(s, vqe_index);
    ai_talkv2_nr_param1_proc(s, vqe_index);
    ai_talkv2_nr_param2_proc(s, vqe_index);
    ai_talkv2_nr_param3_proc(s, vqe_index);
    ai_talkv2_nr_param4_proc(s, vqe_index);
}

static td_void ai_talkv2_agc_base_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%13s" "%10s" "%14s" "%10s" "%10s" "%19s\n",
                    "ai_dev", "ai_chn", "state", "agc_v2_open", "usr_mode", "target_level",
                    "max_gain", "min_gain", "up_gradient_ratio");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%13s" "%10s" "%14d" "%10d" "%10d" "%19d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_cfg.target_level,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_cfg.max_gain,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_cfg.min_gain,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_cfg.up_gradient_ratio);
        }
    }
}

static td_void ai_talkv2_agc_extern_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%13s" "%10s" "%21s" "%7s" "%15s" "%10s\n",
                    "ai_dev", "ai_chn", "state", "agc_v2_open", "usr_mode", "down_gradient_ratio",
                    "decay", "vad_threshold", "vad_ctrl");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%13s" "%10s" "%21d" "%7d" "%15d" "%10d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_cfg.down_gradient_ratio,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_cfg.decay,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_cfg.vad_threshold,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_cfg.vad_ctrl);
        }
    }
}

static td_void ai_talkv2_agc_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    ai_talkv2_agc_base_proc(s, vqe_index);
    ai_talkv2_agc_extern_proc(s, vqe_index);
}

static td_void ai_talkv2_eq_band1_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%12s" "%10s"
                    "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s\n",
                    "ai_dev", "ai_chn", "state", "eq_v2_open", "usr_mode",
                    "60", "100", "150", "200", "250", "350", "500", "800", "1200", "1600");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }
            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%12s" "%10s" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[0],
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[1],
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[2], /* 2:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[3], /* 3:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[4], /* 4:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[5], /* 5:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[6], /* 6:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[7], /* 7:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[8], /* 8:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[9]); /* 9:index */
        }
    }
}

static td_void ai_talkv2_eq_band2_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%12s" "%10s"
                    "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s\n",
                    "ai_dev", "ai_chn", "state", "eq_v2_open", "usr_mode",
                    "2000", "2400", "2500", "2800", "3100", "3400", "3600", "3800", "3900", "4000");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }
            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%12s" "%10s" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[10], /* 10:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[11], /* 11:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[12], /* 12:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[13], /* 13:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[14], /* 14:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[15], /* 15:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[16], /* 16:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[17], /* 17:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[18], /* 18:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[19]); /* 19:index */
        }
    }
}

static td_void ai_talkv2_eq_band3_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%12s" "%10s"
                    "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s" "%7s\n",
                    "ai_dev", "ai_chn", "state", "eq_v2_open", "usr_mode",
                    "4500", "5000", "5500", "6000", "6500", "7000", "7300", "7600", "7800", "8000");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }
            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%12s" "%10s" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d" "%7d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[20], /* 20:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[21], /* 21:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[22], /* 22:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[23], /* 23:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[24], /* 24:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[25], /* 25:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[26], /* 26:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[27], /* 27:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[28], /* 28:index */
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_cfg.gain_db[29]); /* 29:index */
        }
    }
}

static td_void ai_talkv2_eq_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    ai_talkv2_eq_band1_proc(s, vqe_index);
    ai_talkv2_eq_band2_proc(s, vqe_index);
    ai_talkv2_eq_band3_proc(s, vqe_index);
}

static td_void ai_talkv2_fmp_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%14s" "%19s\n",
                    "ai_dev", "ai_chn", "state", "fmp_open", "usr_mode", "comfort_flag", "comfort_intensity");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%14d" "%19d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_fmp_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_fmp_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_fmp_cfg.comfort_flag,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_fmp_cfg.comfort_intensity);
        }
    }
}

static td_void ai_talkv2_aec_base_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%13s" "%10s" "%12s" "%12s" "%7s" "%7s" "%7s" "%7s" "%19s\n",
                    "ai_dev", "ai_chn", "state", "aec_v2_open", "usr_mode", "pure_delay",
                    "switch_nlp", "band1", "band2", "band3", "band4", "gain_lower_limit1");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%13s" "%10s" "%12d" "%12d" "%7d" "%7d" "%7d" "%7d" "%19d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.pure_delay,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.switch_nlp,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.band1,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.band2,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.band3,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.band4,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.gain_lower_limit1);
        }
    }
}

static td_void ai_talkv2_aec_extern_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%13s" "%10s" "%19s" "%19s" "%19s" "%19s\n",
                    "ai_dev", "ai_chn", "state", "aec_v2_open", "usr_mode",
                    "gain_lower_limit2", "gain_lower_limit3", "gain_lower_limit4", "gain_lower_limit5");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%13s" "%10s" "%19d" "%19d" "%19d" "%19d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.gain_lower_limit2,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.gain_lower_limit3,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.gain_lower_limit4,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.gain_lower_limit5);
        }
    }
}

static td_void ai_talkv2_aec_other_proc1(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%13s" "%10s" "%8s" "%15s" "%11s" "%13s" "%13s" "%13s\n",
                    "ai_dev", "ai_chn", "state", "aec_v2_open", "usr_mode",
                    "ols_on", "speaker_nl_on", "block_num", "echo_boost1", "echo_boost2", "echo_boost3");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%13s" "%10s" "%8d" "%15d" "%11d" "%13d" "%13d" "%13d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.ols_on,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.speaker_nl_on,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.block_num,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.echo_boost1,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.echo_boost2,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.echo_boost3);
        }
    }
}

static td_void ai_talkv2_aec_other_proc2(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%13s" "%10s" "%13s" "%13s\n",
                    "ai_dev", "ai_chn", "state", "aec_v2_open", "usr_mode", "echo_boost4", "echo_boost5");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%13s" "%10s" "%13d" "%13d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.echo_boost4,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_aec_cfg.echo_boost5);
        }
    }
}

static td_void ai_talkv2_aec_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    ai_talkv2_aec_base_proc(s, vqe_index);
    ai_talkv2_aec_extern_proc(s, vqe_index);
    ai_talkv2_aec_other_proc1(s, vqe_index);
    ai_talkv2_aec_other_proc2(s, vqe_index);
}

static td_void ai_talkv2_hs_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%9s" "%10s" "%11s" "%10s" "%11s" "%13s" "%11s\n",
                    "ai_dev", "ai_chn", "state", "hs_open", "usr_mode", "hold_time",
                    "min_gain", "threshold", "smooth_time", "freq_move");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%9s" "%10s" "%11d" "%10d" "%11d" "%13d" "%11d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_hs_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_hs_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_hs_cfg.hold_time,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_hs_cfg.min_gain,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_hs_cfg.threshold,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_hs_cfg.smooth_time,
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_hs_cfg.freq_move);
        }
    }
}

static td_void ai_talkv2_wnr_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%10s" "%16s\n",
                    "ai_dev", "ai_chn", "state", "wnr_open", "usr_mode", "min_gain_limit");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%10s" "%16d\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_wnr_open),
                            audio_print_vqe_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_wnr_cfg.usr_mode),
                            chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_wnr_cfg.min_gain_limit);
        }
    }
}

static td_void ai_talkv2_basic_proc(struct osal_proc_dir_entry *s, td_u32 *vqe_index)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    call_sys_print_proc_title(s, "ai chn vqe status%d", ++(*vqe_index));
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%14s" "%15s\n",
                    "ai_dev", "ai_chn", "state", "drc_open", "limiter_open", "dereverb_open");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }

        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }
            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%14s" "%15s\n",
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_drc_open),
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_limiter_open),
                            audio_print_state(chn_ctx->ai_vqe_dbg.ai_vqe_cfg.talkv2_dereverb_open));
        }
    }
}

static td_void set_talk_v2_vqe_mod_state(const ai_vqe_info *ai_vqe_dbg_info, ai_proc_vqe_show_state *vqe_mod_show)
{
    /* TalkV2 VQE */
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_pnr_open) {
        vqe_mod_show->talkv2_pnr_show = TD_TRUE;
    }
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_nr_open) {
        vqe_mod_show->talkv2_nr_show = TD_TRUE;
    }
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_agc_open) {
        vqe_mod_show->talkv2_agc_show = TD_TRUE;
    }
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_eq_open) {
        vqe_mod_show->talkv2_eq_show = TD_TRUE;
    }
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_drc_open) {
        vqe_mod_show->talkv2_drc_show = TD_TRUE;
    }
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_limiter_open) {
        vqe_mod_show->talkv2_limiter_show = TD_TRUE;
    }
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_dereverb_open) {
        vqe_mod_show->talkv2_dereverb_show = TD_TRUE;
    }
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_fmp_open) {
        vqe_mod_show->talkv2_fmp_show = TD_TRUE;
    }
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_aec_open) {
        vqe_mod_show->talkv2_aec_show = TD_TRUE;
    }
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_wnr_open) {
        vqe_mod_show->talkv2_wnr_show = TD_TRUE;
    }
    if (ai_vqe_dbg_info->ai_vqe_cfg.talkv2_hs_open) {
        vqe_mod_show->talkv2_hs_show = TD_TRUE;
    }
}

static td_void ai_chn_set_vqe_mod_state(ai_vqe_info *ai_vqe_dbg_info, ai_proc_vqe_show_state *vqe_mod_show)
{
    if (ai_vqe_dbg_info->ai_vqe_cfg.anr_open) {
        vqe_mod_show->anr_show = TD_TRUE;
    }

    if (ai_vqe_dbg_info->ai_vqe_cfg.agc_open) {
        vqe_mod_show->agc_show = TD_TRUE;
    }

    if (ai_vqe_dbg_info->ai_vqe_cfg.aec_open) {
        vqe_mod_show->aec_show = TD_TRUE;
    }

    if (ai_vqe_dbg_info->ai_vqe_cfg.hpf_open) {
        vqe_mod_show->hpf_show = TD_TRUE;
    }

    if (ai_vqe_dbg_info->ai_vqe_cfg.eq_open) {
        vqe_mod_show->eq_show = TD_TRUE;
    }

    if (ai_vqe_dbg_info->ai_vqe_cfg.rnr_open) {
        vqe_mod_show->rnr_show = TD_TRUE;
    }

    if (ai_vqe_dbg_info->ai_vqe_cfg.hdr_open) {
        vqe_mod_show->hdr_show = TD_TRUE;
    }

    if (ai_vqe_dbg_info->ai_vqe_cfg.drc_open) {
        vqe_mod_show->drc_show = TD_TRUE;
    }

    if (ai_vqe_dbg_info->ai_vqe_cfg.peq_open) {
        vqe_mod_show->peq_show = TD_TRUE;
    }

    /* TalkV2 VQE */
    set_talk_v2_vqe_mod_state(ai_vqe_dbg_info, vqe_mod_show);
}

static td_void chn_vqe_talkv2_proc(struct osal_proc_dir_entry *s, const ai_proc_vqe_show_state *vqe_mod_show_info,
    td_u32 *vqe_index)
{
    if (vqe_mod_show_info->talkv2_pnr_show) {
        ai_talkv2_pnr_proc(s, vqe_index);
    }

    if (vqe_mod_show_info->talkv2_nr_show) {
        ai_talkv2_nr_proc(s, vqe_index);
    }

    if (vqe_mod_show_info->talkv2_agc_show) {
        ai_talkv2_agc_proc(s, vqe_index);
    }

    if (vqe_mod_show_info->talkv2_eq_show) {
        ai_talkv2_eq_proc(s, vqe_index);
    }

    if (vqe_mod_show_info->talkv2_fmp_show) {
        ai_talkv2_fmp_proc(s, vqe_index);
    }

    if (vqe_mod_show_info->talkv2_aec_show) {
        ai_talkv2_aec_proc(s, vqe_index);
    }

    if (vqe_mod_show_info->talkv2_hs_show) {
        ai_talkv2_hs_proc(s, vqe_index);
    }

    if (vqe_mod_show_info->talkv2_wnr_show) {
        ai_talkv2_wnr_proc(s, vqe_index);
    }

    if (vqe_mod_show_info->talkv2_drc_show || vqe_mod_show_info->talkv2_limiter_show ||
        vqe_mod_show_info->talkv2_dereverb_show) {
        ai_talkv2_basic_proc(s, vqe_index);
    }
}

static td_void ai_chn_vqe_mod_proc(struct osal_proc_dir_entry *s, const ai_proc_vqe_show_state *vqe_mod_show_info)
{
    td_u32 vqe_index = 1; /* after base status0 & status1 */

    if (vqe_mod_show_info->anr_show) {
        ai_anr_proc(s, &vqe_index);
    }

    if (vqe_mod_show_info->agc_show) {
        ai_agc_proc(s, &vqe_index);
    }

    if (vqe_mod_show_info->aec_show) {
        ai_aec_proc(s, &vqe_index);
    }

    if (vqe_mod_show_info->eq_show) {
        ai_eq_proc(s, &vqe_index);
    }

    if (vqe_mod_show_info->hpf_show) {
        ai_hpf_proc(s, &vqe_index);
    }

    /* Record VQE */
    if (vqe_mod_show_info->rnr_show) {
        ai_rnr_proc(s, &vqe_index);
    }

    if (vqe_mod_show_info->drc_show) {
        ai_drc_proc(s, &vqe_index);
    }

#ifdef CONFIG_OT_HIFIVQE_SUPPORT
    if (vqe_mod_show_info->peq_show) {
        ai_peq_proc(s, &vqe_index);
    }
#endif

    if (vqe_mod_show_info->hdr_show) {
        ai_hdr_proc(s, &vqe_index);
    }

    /* TalkV2 VQE */
    chn_vqe_talkv2_proc(s, vqe_mod_show_info, &vqe_index);
}

static td_void ai_chn_vqe_base_status0_proc(struct osal_proc_dir_entry *s)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    /* 通道状态---------------------------------------------------------------*/
    call_sys_print_proc_title(s, "ai chn vqe status0");
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%10s" "%12s" "%8s" "%11s"
                    "%12s" "%10s" "%5s" "%5s" "%5s" "%5s" "%5s" "%5s" "%5s\n",
                    "ai_dev", "ai_chn", "state", "vqe_open", "work_state", "rate", "point_num",
                    "write_file", "vqe_type", "anr", "agc", "aec", "eq", "hpf", "rnr", "drc");
    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++)  {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%10s" "%12s" "%8s" "%11d" "%12s" "%10s"
                "%5s" "%5s" "%5s" "%5s" "%5s" "%5s" "%5s\n",
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.vqe_enable),
                audio_print_vqe_mode(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.work_state),
                audio_print_sample_rate(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.work_sample_rate),
                chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.frame_sample,
                audio_print_state(chn_ctx_temp->save_file_info.cfg),
                ai_print_vqe_type(chn_ctx_temp->ai_vqe_dbg.vqe_intf),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.anr_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.agc_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.aec_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.eq_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.hpf_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.rnr_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.drc_open));
        }
    }
}

static td_void ai_chn_vqe_base_status1_proc(struct osal_proc_dir_entry *s)
{
    td_u32 i, j, chn;
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    /* 通道状态---------------------------------------------------------------*/
    call_sys_print_proc_title(s, "ai chn vqe status1");
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%5s" "%5s"
                    "%12s" "%11s" "%12s" "%11s\n",
                    "ai_dev", "ai_chn", "state", "peq", "hdr",
                    "talkv2_pnr", "talkv2_nr", "talkv2_agc", "talkv2_eq");
    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++)  {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s", i, j, audio_print_chn_state(chn_ctx_temp->chn_state));
            osal_seq_printf(s->seqfile, "%5s" "%5s" "%12s" "%11s" "%12s" "%11s\n",
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.peq_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.hdr_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.talkv2_pnr_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.talkv2_nr_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.talkv2_agc_open),
                audio_print_state(chn_ctx_temp->ai_vqe_dbg.ai_vqe_cfg.talkv2_eq_open));
        }
    }
}

static td_void ai_chn_vqe_proc(struct osal_proc_dir_entry *s)
{
    td_u32 i, j, chn;
    td_bool vqe_show = TD_FALSE;
    ai_proc_vqe_show_state ai_vqe_mod_show = { 0 };
    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++)  {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            if (chn_ctx_temp->ai_vqe_dbg.vqe_enable) {
                vqe_show = TD_TRUE;
            }

            /* 配置待显示proc信息的vqe模块 */
            ai_chn_set_vqe_mod_state(&(chn_ctx_temp->ai_vqe_dbg), &ai_vqe_mod_show);
        }
    }

    ai_chn_vqe_base_status0_proc(s);
    ai_chn_vqe_base_status1_proc(s);

    if (!vqe_show) {
        return;
    }

    /* 各vqe模块的proc */
    ai_chn_vqe_mod_proc(s, &ai_vqe_mod_show);

    return;
}

static td_void ai_chn_basic_status_proc(struct osal_proc_dir_entry *s)
{
    td_u32 i, j, chn;

    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx_temp = TD_NULL;

    /* 通道基础状态--------------------------------------------------------------- */
    call_sys_print_proc_title(s, "ai chn status0");
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%8s" "%11s" "%7s" "%11s" "%11s" "%11s" "%14s" "%11s" "%13s\n",
                    "ai_dev", "ai_chn", "state", "mode", "buf_full", "depth",
                    "data0", "data1", "user_get", "user_release", "aie_get", "aie_release");
    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        td_s16 *data = TD_NULL;
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx_temp = ai_get_chn_ctx(chn);
            if (chn_ctx_temp->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s" "%8s" "%11u" "%7u",
                            i, j,
                            audio_print_chn_state(chn_ctx_temp->chn_state),
                            audio_print_ai_chn_mode(chn_ctx_temp->chn_attr.mode),
                            chn_ctx_temp->int_lost,
                            chn_ctx_temp->chn_param.usr_frame_depth);
            /* 如果AI没有时钟的话，这个指针会是空指针 */
            data = (td_s16 *)chn_ctx_temp->audio_frm.frm.virt_addr[0];

            if (data != TD_NULL) {
                osal_seq_printf(s->seqfile, "%11u", ot_check_signal_16bit(data));
                data += 1;
                osal_seq_printf(s->seqfile, "%11u", ot_check_signal_16bit(data));
            } else {
                osal_seq_printf(s->seqfile, "          0" "          0");
            }

            osal_seq_printf(s->seqfile, "%11u" "%14u" "%11u" "%13u\n",
                            chn_ctx_temp->user_dbg.user_get_cnt, chn_ctx_temp->user_dbg.user_release_cnt,
                            chn_ctx_temp->user_dbg.aie_get_cnt, chn_ctx_temp->user_dbg.aie_release_cnt);
        }
    }
}

static td_void ai_chn_extend_status_proc(struct osal_proc_dir_entry *s)
{
    td_u32 i, j, chn;
    ai_chn_ctx *chn_ctx = TD_NULL;

    /* 通道扩展状态--------------------------------------------------------------- */
    call_sys_print_proc_title(s, "ai chn status1");
    osal_seq_printf(s->seqfile, "%6s" "%8s" "%8s" "%14s" "%11s" "%11s" "%13s" "%11s" "%10s" "%10s\n",
                    "ai_dev", "ai_chn", "state", "raw_frame_en", "raw_lost", "raw_get", "raw_release",
                    "user_busy", "aie_busy", "raw_busy");
    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev_ctx *dev_ctx = ai_get_dev_ctx(i);
        if (dev_ctx->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < dev_ctx->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }

            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s" "%14s" "%11u" "%11u" "%13u" "%11u" "%10u" "%10u\n",
                            i, j,
                            audio_print_chn_state(chn_ctx->chn_state),
                            audio_print_state(chn_ctx->chn_attr.raw_frame_enable),
                            chn_ctx->raw_lost,
                            chn_ctx->user_dbg.raw_get_cnt,
                            chn_ctx->user_dbg.raw_release_cnt,
                            chn_ctx->user_frm_buf.busy_num,
                            chn_ctx->aie_frm_buf.busy_num,
                            chn_ctx->raw_frm_buf.busy_num);
        }
    }
}

static td_void ai_chn_resample_proc(struct osal_proc_dir_entry *s)
{
    td_u32 i, j, chn;

    aio_dev_ctx *aio_dev = TD_NULL;
    ai_chn_ctx *chn_ctx = TD_NULL;

    /* 通道状态--------------------------------------------------------------- */
    call_sys_print_proc_title(s, "ai chn resample status");
    osal_seq_printf(s->seqfile, "%6s"    "%8s"   "%8s"   "%15s"    "%11s"    "%9s"    "%10s\n",
                    "ai_dev", "ai_chn", "state", "resample_open", "point_num", "in_rate", "out_rate");

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        aio_dev = ai_get_dev_ctx(i);
        if (aio_dev->enable == TD_FALSE) {
            continue;
        }
        /* j is user chn id */
        for (j = 0; j < aio_dev->aio_attr.chn_cnt; j++) {
            chn = ai_get_chn_id(i, j);
            chn_ctx = ai_get_chn_ctx(chn);
            if (chn_ctx->chn_state != AIO_CHN_ENABLE) {
                continue;
            }
            osal_seq_printf(s->seqfile, "%6d" "%8d" "%8s",
                            i, j, audio_print_chn_state(chn_ctx->chn_state));
            osal_seq_printf(s->seqfile, "%15s" "%11d" "%9s" "%10s\n",
                            audio_print_state(chn_ctx->resmp_dbg.resmp_enable),
                            chn_ctx->resmp_dbg.resmp_attr.in_point_num,
                            audio_print_sample_rate(chn_ctx->resmp_dbg.resmp_attr.in_sample_rate),
                            audio_print_sample_rate(chn_ctx->resmp_dbg.resmp_attr.out_sample_rate));
        }
    }
}

td_s32 ai_proc_show(struct osal_proc_dir_entry *s)
{
    if (ckfn_sys_entry() == TD_FALSE) {
        ai_err_trace("sys module not insert!\n");
        return OT_ERR_AI_NOT_READY;
    }

    if (ckfn_sys_print_proc_title() == TD_FALSE) {
        ai_err_trace("print proc title is null!\n");
        return OT_ERR_AI_NOT_READY;
    }

    osal_seq_printf(s->seqfile, "\n[AI] Version: ["OT_MPP_VERSION"], Build Time["__DATE__", "__TIME__"]\n\n");

    /* AI设备状态 */
    ai_drv_proc_show(s);

    /* AI通道状态 */
    ai_chn_basic_status_proc(s);
    ai_chn_extend_status_proc(s);

    /* AI通道的重采样状态 */
    ai_chn_resample_proc(s);

    /* AI通道的VQE状态 */
    ai_chn_vqe_proc(s);

    return TD_SUCCESS;
}
