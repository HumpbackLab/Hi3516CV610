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

#include "acodec_proc.h"
#include "ot_common.h"
#include "proc_ext.h"
#include "sys_ext.h"
#include "acodec.h"
#include "acodec_def.h"

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
static td_char *acodec_print_i2s_fs(td_u32 fs)
{
    if (fs == OT_ACODEC_FS_8000) {
        return "8kHz";
    } else if (fs == OT_ACODEC_FS_11025) {
        return "11kHz";
    } else if (fs == OT_ACODEC_FS_12000) {
        return "12kHz";
    } else if (fs == OT_ACODEC_FS_16000) {
        return "16kHz";
    } else if (fs == OT_ACODEC_FS_22050) {
        return "22kHz";
    } else if (fs == OT_ACODEC_FS_24000) {
        return "24kHz";
    } else if (fs == OT_ACODEC_FS_32000) {
        return "32kHz";
    } else if (fs == OT_ACODEC_FS_44100) {
        return "44.1kHz";
    } else if (fs == OT_ACODEC_FS_48000) {
        return "48kHz";
    } else if (fs == OT_ACODEC_FS_64000) {
        return "64kHz";
    } else if (fs == OT_ACODEC_FS_96000) {
        return "96kHz";
    } else {
        return TD_NULL;
    }
}

static td_char *acodec_print_i2s_data_width(td_u32 width)
{
    if (width == 0x00) {
        return "16bit";
    } else if (width == 0x01) {
        return "18bit";
    } else if (width == 0x02) {
        return "20bit";
    } else if (width == 0x03) {
        return "24bit";
    } else {
        return "null";
    }
}

static td_char *acodec_print_lineinl_sel(td_u32 sel)
{
    if (sel == 0x00) {
        return "in0_diff";
    } else if (sel == 0x01) {
        return "in0_left";
    } else if (sel == 0x02) {
        return "in0_right";
    } else if (sel == 0x03) {
        return "in1_left";
    } else if (sel == 0x04) {
        return "in1_right";
    } else if (sel == 0x05) {
        return "in1_diff";
    } else {
        return TD_NULL;
    }
}

static td_char *acodec_print_lineinr_sel(td_u32 sel)
{
    if (sel == 0x00) {
        return "in0_diff";
    } else if (sel == 0x01) {
        return "in0_right";
    } else if (sel == 0x02) {
        return "in0_left";
    } else if (sel == 0x03) {
        return "in1_right";
    } else if (sel == 0x04) {
        return "in1_left";
    } else if (sel == 0x05) {
        return "in1_diff";
    } else {
        return TD_NULL;
    }
}

static inline td_char *acodec_print_clk_dir(td_u32 clk_dir)
{
    return (clk_dir) ? "rise" : "fall";
}

static inline td_char *acodec_print_boolean(td_u32 enable)
{
    return (enable) ? "y" : "n";
}

static td_char *acodec_print_de_emphasis(td_u32 de_emphasis)
{
    if (de_emphasis == 0x01) {
        return "32kHz";
    } else if (de_emphasis == 0x02) {
        return "44kHz";
    } else if (de_emphasis == 0x03) {
        return "48kHz";
    } else {
        return "none";
    }
}

static inline td_char *acodec_print_track_sel(td_u32 track_sel)
{
    if (track_sel == 0x00) {
        return "left";
    } else if (track_sel == 0x01) {
        return "right";
    } else {
        return TD_NULL;
    }
}

static inline td_char *acodec_print_init_mode(td_u32 init_mode)
{
    return (init_mode == ACODEC_INIT_FAST) ? "fast" : "normal";
}

static inline td_char *acodec_print_power_state(acodec_power_state state)
{
    if (state == ACODEC_POWER_DOWN) {
        return "down";
    } else if (state == ACODEC_POWER_UP) {
        return "up";
    } else if (state == ACODEC_STARTING) {
        return "starting";
    } else {
        return "closing";
    }
}

static td_void acodec_total_status_show(struct osal_proc_dir_entry *s)
{
    acodec_ana_reg0 ana_reg0;
    acodec_ana_reg3 ana_reg3;
    acodec_dig_ctrl1 dig_ctrl1;
    acodec_dig_ctrl2 dig_ctrl2;
    acodec_dig_ctrl4 dig_ctrl4;

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    dig_ctrl1.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL1_ADDR);
    dig_ctrl2.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL2_ADDR);
    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);

    call_sys_print_proc_title(s, "acodec total status");
    osal_seq_printf(s->seqfile, "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "\n",
                    "i2s1_fs", acodec_print_i2s_fs(acodec_get_i2s1_fs_sel()),
                    "i2s1_width", acodec_print_i2s_data_width(dig_ctrl1.bits.i2s1_data_bits),
                    "mixer_left", acodec_print_lineinl_sel(ana_reg0.bits.linein_l_sel),
                    "mixer_right", acodec_print_lineinr_sel(ana_reg0.bits.linein_r_sel));

    osal_seq_printf(s->seqfile, "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "\n",
                    "adc_clk", acodec_print_clk_dir(ana_reg3.bits.ctrl_clk_adc_ph),
                    "dac_clk", acodec_print_clk_dir(ana_reg3.bits.ctrl_clk_dac_ph),
                    "ana_mclk", acodec_print_clk_dir(ana_reg3.bits.ctrl_mclk_ph),
                    "adc_hpf", acodec_print_boolean(dig_ctrl4.bits.adcl_hpf_en));

    osal_seq_printf(s->seqfile, "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10d |" "\n",
                    "dac_deemph", acodec_print_de_emphasis(dig_ctrl2.bits.dacl_deemph),
                    "init_mode", acodec_print_init_mode(acodec_get_init_mode()),
                    "power_state", acodec_print_power_state(acodec_get_power_state()),
                    "tune_rate", acodec_get_tune_rate());
}

static td_void acodec_volume_status_show(struct osal_proc_dir_entry *s)
{
    int gain_micl;
    int gain_micr;
    acodec_ana_reg0 ana_reg0;
    acodec_ana_reg1 ana_reg1;
    acodec_ana_reg3 ana_reg3;
    acodec_dig_ctrl3 dig_ctrl3;
    acodec_dig_ctrl4 dig_ctrl4;

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg1.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG1_ADDR);
    ana_reg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    dig_ctrl3.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL3_ADDR);
    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);

    gain_micl = ana_reg0.bits.linein_l_gain * ACODEC_IN_ANA_VOL_GAIN_STEP;
    gain_micr = ana_reg0.bits.linein_r_gain * ACODEC_IN_ANA_VOL_GAIN_STEP;

    call_sys_print_proc_title(s, "acodec volume status");
    osal_seq_printf(s->seqfile, "%-16s :%-10d |" "%-16s :%-10d |" "%-16s :%-10d |" "%-16s :%-10d |" "\n",
                    "gain_left", gain_micl,
                    "gain_right", gain_micr,
                    "boost_left", (ana_reg1.bits.boost_adcl == 0) ? 0 : 20, /* 20: dB */
                    "boost_right", (ana_reg1.bits.boost_adcr == 0) ? 0 : 20); /* 20: dB */

    osal_seq_printf(s->seqfile, "%-16s :%-10d |" "%-16s :%-10d |" "%-16s :%-10d |" "%-16s :%-10d |" "\n",
                    "adc_left_volume", (ACODEC_IN_DIG_VOL_MAX - dig_ctrl4.bits.adcl_vol),
                    "adc_right_volume", (ACODEC_IN_DIG_VOL_MAX - dig_ctrl4.bits.adcr_vol),
                    "dac_left_volume", (ACODEC_OUT_DIG_VOL_MAX - dig_ctrl3.bits.dacl_vol),
                    "dac_right_volume", (ACODEC_OUT_DIG_VOL_MAX - dig_ctrl3.bits.dacr_vol));

    osal_seq_printf(s->seqfile, "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "\n",
                    "mic_left_mute", acodec_print_boolean(ana_reg0.bits.mute_linein_l),
                    "mic_right_mute", acodec_print_boolean(ana_reg0.bits.mute_linein_r),
                    "dac_left_mute", acodec_print_boolean(ana_reg3.bits.mute_dacl),
                    "dac_right_mute", acodec_print_boolean(ana_reg3.bits.mute_dacr));
}

static td_void acodec_pd_status_show(struct osal_proc_dir_entry *s)
{
    acodec_ana_reg0 ana_reg0;
    acodec_ana_reg3 ana_reg3;

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);

    call_sys_print_proc_title(s, "acodec power status");
    osal_seq_printf(s->seqfile, "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "\n",
        "pd_linein_left", acodec_print_boolean(ana_reg0.bits.pd_linein_l),
        "pd_linein_right", acodec_print_boolean(ana_reg0.bits.pd_linein_r),
        "pd_adc_left", acodec_print_boolean(ana_reg0.bits.pd_adcl),
        "pd_adc_right", acodec_print_boolean(ana_reg0.bits.pd_adcr));

    osal_seq_printf(s->seqfile, "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "\n",
        "pd_dac_left", acodec_print_boolean(ana_reg3.bits.pd_dacl_dff),
        "pd_dac_right", acodec_print_boolean(ana_reg3.bits.pd_dacr_dff),
        " ", " ",
        " ", " ");
}

static td_void acodec_track_status_show(struct osal_proc_dir_entry *s)
{
    acodec_dig_ctrl2 dig_ctrl2;
    acodec_dig_ctrl4 dig_ctrl4;

    dig_ctrl2.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL2_ADDR);
    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);

    call_sys_print_proc_title(s, "acodec track status");
    osal_seq_printf(s->seqfile, "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "%-16s :%-10s |" "\n",
        "adc_left_sel", acodec_print_track_sel(dig_ctrl4.bits.adcl_lrsel),
        "adc_right_sel", acodec_print_track_sel(dig_ctrl4.bits.adcr_lrsel),
        "dac_left_sel", acodec_print_track_sel(dig_ctrl2.bits.dacl_lrsel),
        "dac_right_sel", acodec_print_track_sel(dig_ctrl2.bits.dacr_lrsel));
}

td_s32 acodec_proc_show(struct osal_proc_dir_entry *s)
{
    if (ckfn_sys_entry() == TD_FALSE) {
        return TD_FAILURE;
    }

    if (ckfn_sys_print_proc_title() == TD_FALSE) {
        return TD_FAILURE;
    }

    osal_seq_printf(s->seqfile, "\n[ACODEC] Version: [" OT_MPP_VERSION "], Build Time["__DATE__", "__TIME__"]\n\n");

    acodec_total_status_show(s);
    acodec_volume_status_show(s);
    acodec_pd_status_show(s);
    acodec_track_status_show(s);

    return TD_SUCCESS;
}
#endif
