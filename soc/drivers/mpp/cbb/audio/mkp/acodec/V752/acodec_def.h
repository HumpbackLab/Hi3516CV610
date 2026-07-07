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

#ifndef ACODEC_DEF_H
#define ACODEC_DEF_H

#define AIAO_REGS_BASE   0x17C00000
#define ACODEC_REGS_BASE 0x17C40000

#define ACODEC_MAX_REG_SIZE 0x1000

/* acodec analog register */
#define ACODEC_ANA_REG0_ADDR 0x00
#define ACODEC_ANA_REG1_ADDR 0x04
#define ACODEC_ANA_REG2_ADDR 0x08
#define ACODEC_ANA_REG3_ADDR 0x0C
#define ACODEC_ANA_REG4_ADDR 0x10
#define ACODEC_ANA_REG5_ADDR 0x14

/* acodec dig control register */
#define ACODEC_DIG_CTRL1_ADDR 0xCC
#define ACODEC_DIG_CTRL2_ADDR 0xD0
#define ACODEC_DIG_CTRL3_ADDR 0xD4
#define ACODEC_DIG_CTRL4_ADDR 0xD8
#define ACODEC_DIG_CTRL5_ADDR 0xDC

/* depop */
#define ACODEC_POP_CFG0_ADDR    0xEC
#define ACODEC_POP_CFG1_ADDR    0xF0
#define ACODEC_POP_START_ADDR   0xF4
#define ACODEC_POP_STAT_ADDR    0xF8

/* default value of acodec analog register */
#define ACODEC_ANA_REG0_DEFAULT 0x3434DFFF
#define ACODEC_ANA_REG1_DEFAULT 0xDF605E65
#define ACODEC_ANA_REG2_DEFAULT 0x00255548
#define ACODEC_ANA_REG3_DEFAULT 0x04293B50
#define ACODEC_ANA_REG4_DEFAULT 0x00000000
#define ACODEC_ANA_REG5_DEFAULT 0x00000000

/* 输入音量 */
#define ACODEC_IN_ANA_VOL_BOOST     20
#define ACODEC_IN_ANA_VOL_GAIN      30
#define ACODEC_IN_ANA_VOL_GAIN_STEP 2
#define ACODEC_IN_ANA_VOL_MAX       (ACODEC_IN_ANA_VOL_BOOST + ACODEC_IN_ANA_VOL_GAIN)
#define ACODEC_IN_ANA_VOL_MIN       0
#define ACODEC_IN_DIG_VOL_MAX       30
#define ACODEC_IN_TOTAL_VOL_MAX     (ACODEC_IN_ANA_VOL_MAX + ACODEC_IN_DIG_VOL_MAX)
#define ACODEC_IN_TOTAL_VOL_MIN     (-78)

#define ACODEC_ADC_PGA_MIN   0x0
#define ACODEC_ADC_PGA_MAX   0xF

/* 输出音量 */
#define ACODEC_OUT_DIG_VOL_MAX      6
#define ACODEC_OUT_DIG_VOL_MIN      (-121)
#define ACODEC_OUT_TOTAL_VOL_MAX    ACODEC_OUT_DIG_VOL_MAX
#define ACODEC_OUT_TOTAL_VOL_MIN    ACODEC_OUT_DIG_VOL_MIN

/* 软mute速率 */
typedef enum {
    ACODEC_SOFT_MUTE_RATE_FS_DIV2 = 0x0,
    ACODEC_SOFT_MUTE_RATE_FS_DIV8 = 0x1,
    ACODEC_SOFT_MUTE_RATE_FS_DIV32 = 0x2,
    ACODEC_SOFT_MUTE_RATE_FS_DIV64 = 0x3,
} acodec_soft_mute_rate;

/* 去加重 */
typedef enum {
    ACODEC_DE_EMPHASIS_NONE = 0x0,
    ACODEC_DE_EMPHASIS_32K = 0x1,
    ACODEC_DE_EMPHASIS_44K = 0x2,
    ACODEC_DE_EMPHASIS_48K = 0x3,
} acodec_de_emphasis;

/* 数据位宽 */
typedef enum {
    ACODEC_DATA_WIDTH_16BIT = 0x0,
    ACODEC_DATA_WIDTH_18BIT = 0x1,
    ACODEC_DATA_WIDTH_20BIT = 0x2,
    ACODEC_DATA_WIDTH_24BIT = 0x3,
} acodec_data_width;

typedef enum {
    ACODEC_INIT_NORMAL = 0,
    ACODEC_INIT_FAST,
    ACODEC_INIT_NICE
} acodec_init_mode;

typedef enum {
    ACODEC_POWER_DOWN = 0,
    ACODEC_POWER_UP,
    ACODEC_STARTING,
    ACODEC_CLOSING
} acodec_power_state;

typedef union {
    struct {
        unsigned int    mute_linein_r         : 1; /* [0]  */
        unsigned int    mute_linein_l         : 1; /* [1]  */
        unsigned int    pd_linein_r           : 1; /* [2]  */
        unsigned int    pd_linein_l           : 1; /* [3]  */
        unsigned int    pd_adcr               : 1; /* [4]  */
        unsigned int    pd_adcl               : 1; /* [5]  */
        unsigned int    pd_lineoutr           : 1; /* [6]  */
        unsigned int    pd_lineoutl           : 1; /* [7]  */
        unsigned int    pd_vref               : 1; /* [8]  */
        unsigned int    pd_ibias              : 1; /* [9]  */
        unsigned int    pd_ctcm_rx            : 1; /* [10]  */
        unsigned int    pd_ctcm_tx            : 1; /* [11]  */
        unsigned int    pd_dac_vref           : 1; /* [12]  */
        unsigned int    en_ldo                : 1; /* [13]  */
        unsigned int    reserved              : 1; /* [14]  */
        unsigned int    pd_micbias1           : 1; /* [15]  */
        unsigned int    linein_l_sel          : 3; /* [18..16]  */
        unsigned int    linein_l_gain         : 5; /* [23..19]  */
        unsigned int    linein_r_sel          : 3; /* [26..24]  */
        unsigned int    linein_r_gain         : 5; /* [31..27]  */
    } bits;
    unsigned int ul32;
} acodec_ana_reg0;

typedef union {
    struct {
        unsigned int    pd_rctune             : 1; /* [0]  */
        unsigned int    rctune                : 1; /* [1]  */
        unsigned int    adc_tune_sel          : 1; /* [2]  */
        unsigned int    adc_tune_code         : 5; /* [7..3]  */
        unsigned int    byp_adc_dwa           : 1; /* [8]  */
        unsigned int    adc_the_clk_phsel     : 1; /* [9]  */
        unsigned int    adc_bin_clk_phsel     : 1; /* [10]  */
        unsigned int    adc_chop_clk_phsel    : 1; /* [11]  */
        unsigned int    linein_chop_clk_sel   : 2; /* [13..12]  */
        unsigned int    adc_chop_clk_sel      : 2; /* [15..14]  */
        unsigned int    boost_adcr            : 1; /* [16]  */
        unsigned int    boost_adcl            : 1; /* [17]  */
        unsigned int    mode_adcr             : 1; /* [18]  */
        unsigned int    mode_adcl             : 1; /* [19]  */
        unsigned int    adc_dac_ib_sel        : 2; /* [21..20]  */
        unsigned int    adc_fls_vref          : 2; /* [23..22]  */
        unsigned int    adc_mis_selp          : 4; /* [27..24]  */
        unsigned int    adc_mis_seln          : 4; /* [31..28]  */
    } bits;
    unsigned int ul32;
} acodec_ana_reg1;

typedef union {
    struct {
        unsigned int    ana_loop              : 1; /* [0]  */
        unsigned int    fs_vref               : 1; /* [1]  */
        unsigned int    vref_pu_pdb           : 1; /* [2]  */
        unsigned int    ldo_bk_en             : 1; /* [3]  */
        unsigned int    ss_sel_vref_b1_b4     : 4; /* [7..4]  */
        unsigned int    ibadj_linein          : 2; /* [9..8]  */
        unsigned int    ibadj_adc             : 2; /* [11..10]  */
        unsigned int    reserved_0            : 1; /* [12]  */
        unsigned int    ss_sel_vref_b0        : 1; /* [13]  */
        unsigned int    ibadj_micbias         : 2; /* [15..14]  */
        unsigned int    ibadj_hp              : 2; /* [17..16]  */
        unsigned int    ibadj_lineout         : 2; /* [19..18]  */
        unsigned int    ldo_sel               : 2; /* [21..20]  */
        unsigned int    byp_chop_linein       : 1; /* [22]  */
        unsigned int    byp_chop_adc          : 1; /* [23]  */
        unsigned int    byp_chop_dac_vref     : 1; /* [24]  */
        unsigned int    byp_chop_ctcm_tx      : 1; /* [25]  */
        unsigned int    byp_chop_ctcm_rx      : 1; /* [26]  */
        unsigned int    micbias_adj           : 3; /* [29..27]  */
        unsigned int    reserved_1            : 2; /* [31..30]  */
    } bits;
    unsigned int ul32;
} acodec_ana_reg2;

typedef union {
    struct {
        unsigned int    rstn                  : 1; /* [0]  */
        unsigned int    ctrl_mclk_ph          : 1; /* [1]  */
        unsigned int    ctrl_clk_dac_ph       : 1; /* [2]  */
        unsigned int    ctrl_clk_adc_ph       : 1; /* [3]  */
        unsigned int    sel_clk_chop_dac_vref : 2; /* [5..4]  */
        unsigned int    sel_clk_chop_ctcm     : 2; /* [7..6]  */
        unsigned int    mute_dacr             : 1; /* [8]  */
        unsigned int    mute_dacl             : 1; /* [9]  */
        unsigned int    rstb_dac              : 1; /* [10]  */
        unsigned int    pd_dacr_dff           : 1; /* [11]  */
        unsigned int    pd_dacl_dff           : 1; /* [12]  */
        unsigned int    pd_dac_clk            : 1; /* [13]  */
        unsigned int    reserved_0            : 2; /* [15..14]  */
        unsigned int    pop_sel_0h1s          : 1; /* [16]  */
        unsigned int    pop_lineout_pull_en   : 1; /* [17]  */
        unsigned int    pu_pop_pullb_reg      : 1; /* [18]  */
        unsigned int    pop_r_track_l_en      : 1; /* [19]  */
        unsigned int    pullout_weak          : 1; /* [20]  */
        unsigned int    pop_spd_cfg           : 2; /* [22..21]  */
        unsigned int    reserved_1            : 1; /* [23]  */
        unsigned int    pop_dis               : 1; /* [24]  */
        unsigned int    pop_rst               : 1; /* [25]  */
        unsigned int    pop_pdm_dly_cfg       : 2; /* [27..26]  */
        unsigned int    reserved_2            : 4; /* [31..28]  */
    } bits;
    unsigned int ul32;
} acodec_ana_reg3;

typedef union {
    struct {
        unsigned int    reserved_0             : 8;  /* [7..0]  */
        unsigned int    vref_pd_res_sel_b0_b11 : 12; /* [19..8]  */
        unsigned int    line_out_ch            : 1;  /* [20]  */
        unsigned int    reserved_1             : 3;  /* [23..21]  */
        unsigned int    pop_res_sel            : 8;  /* [31..24]  */
    } bits;
    unsigned int ul32;
} acodec_ana_reg4;

typedef union {
    struct {
        unsigned int    reserved              : 8; /* [7..0]  */
    } bits;
    unsigned int ul32;
} acodec_ana_reg5;

#ifdef ACODEC_DEBUG
typedef union {
    struct {
        unsigned int    reserved              : 32;  /* [31:0]  */
    } bits;
    unsigned int ul32;
} acodec_dig_ctrl0;
#endif

typedef union {
    struct {
        unsigned int    reserved_0            : 8; /* [7..0]  */
        unsigned int    i2s2_fs_sel           : 5; /* [12..8]  */
        unsigned int    i2s1_fs_sel           : 5; /* [17..13]  */
        unsigned int    dig_loop              : 1; /* [18]  */
        unsigned int    dig_bypass            : 1; /* [19]  */
        unsigned int    i2s2_data_bits        : 2; /* [21..20]  */
        unsigned int    i2s1_data_bits        : 2; /* [23..22]  */
        unsigned int    adcr_en               : 1; /* [24]  */
        unsigned int    adcl_en               : 1; /* [25]  */
        unsigned int    dacr_en               : 1; /* [26]  */
        unsigned int    dacl_en               : 1; /* [27]  */
        unsigned int    adcr_rst_n            : 1; /* [28]  */
        unsigned int    adcl_rst_n            : 1; /* [29]  */
        unsigned int    dacr_rst_n            : 1; /* [30]  */
        unsigned int    dacl_rst_n            : 1; /* [31]  */
    } bits;
    unsigned int ul32;
} acodec_dig_ctrl1;

typedef union {
    struct {
        unsigned int    dacr_lrsel            : 1; /* [0]  */
        unsigned int    dacr_i2ssel           : 1; /* [1]  */
        unsigned int    dacl_lrsel            : 1; /* [2]  */
        unsigned int    dal_i2ssel            : 1; /* [3]  */
        unsigned int    reserved_0            : 15; /* [18..4]  */
        unsigned int    dacr_deemph           : 2; /* [20..19]  */
        unsigned int    dacl_deemph           : 2; /* [22..21]  */
        unsigned int    muter_rate            : 2; /* [24..23]  */
        unsigned int    mutel_rate            : 2; /* [26..25]  */
        unsigned int    dacvu                 : 1; /* [27]  */
        unsigned int    sunmuter              : 1; /* [28]  */
        unsigned int    sunmutel              : 1; /* [29]  */
        unsigned int    smuter                : 1; /* [30]  */
        unsigned int    smutel                : 1; /* [31]  */
    } bits;
    unsigned int ul32;
} acodec_dig_ctrl2;

typedef union {
    struct {
        unsigned int    dacl2dacr_vol         : 7; /* [6..0]  */
        unsigned int    dacl2dacr_en          : 1; /* [7]  */
        unsigned int    dacr2dacl_vol         : 7; /* [14..8]  */
        unsigned int    dacr2dacl_en          : 1; /* [15]  */
        unsigned int    dacr_vol              : 7; /* [22..16]  */
        unsigned int    dacr_mute             : 1; /* [23]  */
        unsigned int    dacl_vol              : 7; /* [30..24]  */
        unsigned int    dacl_mute             : 1; /* [31]  */
    } bits;
    unsigned int ul32;
} acodec_dig_ctrl3;

typedef union {
    struct {
        unsigned int    adcr_lrsel            : 1; /* [0]  */
        unsigned int    adcr_i2ssel           : 1; /* [1]  */
        unsigned int    adcl_lrsel            : 1; /* [2]  */
        unsigned int    adcl_i2ssel           : 1; /* [3]  */
        unsigned int    reserved_0            : 10; /* [13..4]  */
        unsigned int    adcr_hpf_en           : 1; /* [14]  */
        unsigned int    adcl_hpf_en           : 1; /* [15]  */
        unsigned int    adcr_vol              : 7; /* [22..16]  */
        unsigned int    adcr_mute             : 1; /* [23]  */
        unsigned int    adcl_vol              : 7; /* [30..24]  */
        unsigned int    adcl_mute             : 1; /* [31]  */
    } bits;
    unsigned int ul32;
} acodec_dig_ctrl4;

typedef union {
    struct {
        unsigned int    adcr2dacr_vol         : 7; /* [6..0]  */
        unsigned int    adcr2dacr_en          : 1; /* [7]  */
        unsigned int    adcl2dacr_vol         : 7; /* [14..8]  */
        unsigned int    adcl2dacr_en          : 1; /* [15]  */
        unsigned int    adcr2dacl_vol         : 7; /* [22..16]  */
        unsigned int    adcr2dacl_en          : 1; /* [23]  */
        unsigned int    adcl2dacl_vol         : 7; /* [30..24]  */
        unsigned int    adcl2dacl_en          : 1; /* [31]  */
    } bits;
    unsigned int ul32;
} acodec_dig_ctrl5;

typedef struct {
    volatile acodec_dig_ctrl1   acodec_digctrl1;
    volatile acodec_dig_ctrl2   acodec_digctrl2;
    volatile acodec_dig_ctrl3   acodec_digctrl3;
} acodec_regs;

typedef union {
    struct {
        unsigned int    pop_dly_step0         : 3; /* [2..0] */
        unsigned int    reserved0             : 1; /* [3] */
        unsigned int    pop_dly_step1         : 3; /* [6..4] */
        unsigned int    reserved1             : 1; /* [7] */
        unsigned int    pop_dly_step2         : 3; /* [10..8] */
        unsigned int    reserved2             : 1; /* [11] */
        unsigned int    pop_dly_step3         : 3; /* [14..12] */
        unsigned int    reserved3             : 1; /* [15] */
        unsigned int    pop_dly_step4         : 3; /* [18..16] */
        unsigned int    reserved4             : 1; /* [19] */
        unsigned int    pop_dly_step5         : 3; /* [22..20] */
        unsigned int    reserved5             : 1; /* [23] */
        unsigned int    pop_dly_step6         : 3; /* [26..24] */
        unsigned int    reserved6             : 1; /* [27] */
        unsigned int    pop_dly_step7         : 3; /* [30..28] */
        unsigned int    reserved7             : 1; /* [31] */
    } bits;
    unsigned int ul32;
} acodec_pop_cfg0;

typedef union {
    struct {
        unsigned int    pop_sel_step0         : 3; /* [2..0] */
        unsigned int    reserved0             : 1; /* [3] */
        unsigned int    pop_sel_step1         : 3; /* [6..4] */
        unsigned int    reserved1             : 1; /* [7] */
        unsigned int    pop_sel_step2         : 3; /* [10..8] */
        unsigned int    reserved2             : 1; /* [11] */
        unsigned int    pop_sel_step3         : 3; /* [14..12] */
        unsigned int    reserved3             : 1; /* [15] */
        unsigned int    pop_sel_step4         : 3; /* [18..16] */
        unsigned int    reserved4             : 1; /* [19] */
        unsigned int    pop_sel_step5         : 3; /* [22..20] */
        unsigned int    reserved5             : 1; /* [23] */
        unsigned int    pop_sel_step6         : 3; /* [26..24] */
        unsigned int    reserved6             : 1; /* [27] */
        unsigned int    pop_sel_step7         : 3; /* [30..28] */
        unsigned int    reserved7             : 1; /* [31] */
    } bits;
    unsigned int ul32;
} acodec_pop_cfg1;

typedef union {
    struct {
        unsigned int pop_start                : 1;  /* [0] */
        unsigned int pop_sel                  : 1;  /* [1] */
        unsigned int reserved                 : 30; /* [31..2] */
    } bits;
    unsigned int ul32;
} acodec_pop_start;

typedef union {
    struct {
        unsigned int pop_stat                 : 1;  /* [0] */
        unsigned int reserved                 : 31; /* [31..1] */
    } bits;
    unsigned int ul32;
} acodec_pop_stat;

#endif /* End of #ifndef ACODEC_DEF_H */
