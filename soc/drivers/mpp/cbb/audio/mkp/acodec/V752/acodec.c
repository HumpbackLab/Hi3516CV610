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

#include "ot_acodec.h"
#include "ot_osal.h"
#include "securec.h"
#include "proc_ext.h"
#include "aiao_ext.h"
#include "sys_ext.h"
#include "dev_ext.h"
#include "mkp_aio.h"
#include "valg_plat.h"
#include "acodec_def.h"
#include "acodec_ext.h"
#include "acodec_proc.h"

#define acodec_check_null_ptr_return(ptr) \
    do { \
        if ((td_u8 *)(ptr) == TD_NULL) { \
            return TD_FAILURE; \
        } \
    } while (0)

#define acodec_check_reg_remap_return() \
    do { \
        if (g_acodec_base_inner == TD_NULL || g_acodec_power_flag != ACODEC_POWER_UP) { \
            aio_err_trace("haven't ioremap acodec regs or power up.\n"); \
            return TD_FAILURE; \
        } \
    } while (0)

#define VREF_NORMAL_WAIT_MS 100

#define VREF_FAST_WAIT_MS 10

#define VREF_NICE_WAIT_MS 200
#define POP_RST_NICE_WAIT_MS 10
#define PD_LINEOUT_NICE_WAIT_MS 100

typedef enum {
    ACODEC_I2S_FS_8000 = 0x18, /* 0x18对应mclk/512/2 */
    ACODEC_I2S_FS_11025 = 0x18,
    ACODEC_I2S_FS_12000 = 0x18,
    ACODEC_I2S_FS_16000 = 0x19, /* 0x19对应mclk/256/2 */
    ACODEC_I2S_FS_22050 = 0x19,
    ACODEC_I2S_FS_24000 = 0x19,
    ACODEC_I2S_FS_32000 = 0x1a, /* 0x1a对应mclk/128/2 */
    ACODEC_I2S_FS_44100 = 0x1a,
    ACODEC_I2S_FS_48000 = 0x1a,
    ACODEC_I2S_FS_64000 = 0x1b, /* 0x1b对应mclk/64/2 */
    ACODEC_I2S_FS_96000 = 0x1b,
    ACODEC_I2S_FS_BUTT = 0x1c,
} acodec_i2s_fs;

typedef enum {
    ACODEC_ADC_MODESEL_6144 = 0x0,
    ACODEC_ADC_MODESEL_4096 = 0x1,

    ACODEC_ADC_MODESEL_BUTT = 0xff,
} acodec_adc_modesel;

typedef struct {
    ot_acodec_fs acodec_fs;
    ot_audio_sample_rate sample_rate;
} acodec_fs_info;

static td_void *g_acodec_base_inner = TD_NULL;
static unsigned int g_open_cnt = 0;

static ot_acodec_fs g_i2s1_fs_sel = OT_ACODEC_FS_BUTT;
static ot_audio_sample_rate g_aiao_i2s_rate = 0;
static ot_audio_sample_rate g_acodec_tune_rate = 0; /* clock for rctune */
static acodec_fs_info g_fs_info_list[] = {
    {OT_ACODEC_FS_8000, OT_AUDIO_SAMPLE_RATE_8000},
    {OT_ACODEC_FS_11025, OT_AUDIO_SAMPLE_RATE_11025},
    {OT_ACODEC_FS_12000, OT_AUDIO_SAMPLE_RATE_12000},
    {OT_ACODEC_FS_16000, OT_AUDIO_SAMPLE_RATE_16000},
    {OT_ACODEC_FS_22050, OT_AUDIO_SAMPLE_RATE_22050},
    {OT_ACODEC_FS_24000, OT_AUDIO_SAMPLE_RATE_24000},
    {OT_ACODEC_FS_32000, OT_AUDIO_SAMPLE_RATE_32000},
    {OT_ACODEC_FS_44100, OT_AUDIO_SAMPLE_RATE_44100},
    {OT_ACODEC_FS_48000, OT_AUDIO_SAMPLE_RATE_48000},
    {OT_ACODEC_FS_64000, OT_AUDIO_SAMPLE_RATE_64000},
    {OT_ACODEC_FS_96000, OT_AUDIO_SAMPLE_RATE_96000},
};

static td_bool g_acodec_reg_by_dts = TD_TRUE;

static osal_dev *g_acodec_dev = TD_NULL;

static td_u32 g_acodec_init_mode = ACODEC_INIT_NORMAL;

static volatile acodec_power_state g_acodec_power_flag = ACODEC_POWER_DOWN;
static osal_task *g_power_up_td = TD_NULL;

static void aocdec_set_default_value(void);

static td_void acodec_set_power_state(acodec_power_state state)
{
    g_acodec_power_flag = state;
}

acodec_power_state acodec_get_power_state(td_void)
{
    return g_acodec_power_flag;
}

static td_u32 acodec_get_vref_wait_time(td_void)
{
    if (g_acodec_init_mode == ACODEC_INIT_NICE) {
        return VREF_NICE_WAIT_MS;
    } else if (g_acodec_init_mode == ACODEC_INIT_FAST) {
        return VREF_FAST_WAIT_MS;
    } else {
        return VREF_NORMAL_WAIT_MS;
    }
}

static inline td_u32 acodec_get_pop_rst_wait_time(td_void)
{
    return g_acodec_init_mode == ACODEC_INIT_NICE ? POP_RST_NICE_WAIT_MS : 0;
}

static inline td_u32 acodec_get_pd_lineout_wait_time(td_void)
{
    return g_acodec_init_mode == ACODEC_INIT_NICE ? PD_LINEOUT_NICE_WAIT_MS : 0;
}

td_void acodec_set_init_mode(td_u32 init_mode)
{
    g_acodec_init_mode = init_mode;
}

td_u32 acodec_get_init_mode(td_void)
{
    return g_acodec_init_mode;
}

static inline td_bool acodec_is_init_fast(td_void)
{
    return ((g_acodec_init_mode == ACODEC_INIT_FAST) ? TD_TRUE : TD_FALSE);
}

static inline td_bool acodec_vref_is_fast(td_void)
{
    return ((g_acodec_init_mode == ACODEC_INIT_FAST) ? TD_TRUE : TD_FALSE);
}

ot_audio_sample_rate acodec_get_tune_rate(td_void)
{
    return g_acodec_tune_rate;
}

td_u32 acodec_hal_read_reg(td_u32 offset)
{
    return (*(volatile td_u32*)((td_u8 *)g_acodec_base_inner + offset));
}

td_void acodec_hal_write_reg(td_u32 offset, td_u32 value)
{
    *(volatile td_u32*)((td_u8 *)g_acodec_base_inner + offset) = value;
}

ot_acodec_fs acodec_get_i2s1_fs_sel(td_void)
{
    return g_i2s1_fs_sel;
}

static ot_audio_sample_rate acodec_get_sample_rate(ot_acodec_fs acodec_fs)
{
    td_u32 i;
    for (i = 0; i < sizeof(g_fs_info_list) / sizeof(g_fs_info_list[0]); i++) {
        if (acodec_fs == g_fs_info_list[i].acodec_fs) {
            return g_fs_info_list[i].sample_rate;
        }
    }
    return OT_AUDIO_SAMPLE_RATE_BUTT;
}

static td_s32 acodec_get_i2s_fs(ot_acodec_fs acodec_fs)
{
    switch (acodec_fs) {
        case OT_ACODEC_FS_8000:
        case OT_ACODEC_FS_11025:
        case OT_ACODEC_FS_12000:
            return ACODEC_I2S_FS_8000;
        case OT_ACODEC_FS_16000:
        case OT_ACODEC_FS_22050:
        case OT_ACODEC_FS_24000:
            return ACODEC_I2S_FS_16000;
        case OT_ACODEC_FS_32000:
        case OT_ACODEC_FS_44100:
        case OT_ACODEC_FS_48000:
            return ACODEC_I2S_FS_32000;
        case OT_ACODEC_FS_64000:
        case OT_ACODEC_FS_96000:
            return ACODEC_I2S_FS_64000;
        default:
            aio_err_trace("unsupported samplerate(%d), range is [%d,%d].\n",
                acodec_fs, OT_ACODEC_FS_8000, OT_ACODEC_FS_96000);
            return ACODEC_I2S_FS_BUTT;
    }
}

static td_s32 acodec_get_adc_mode_sel(ot_acodec_fs acodec_fs)
{
    switch (acodec_fs) {
        case OT_ACODEC_FS_8000:
        case OT_ACODEC_FS_16000:
        case OT_ACODEC_FS_32000:
        case OT_ACODEC_FS_64000:
            return ACODEC_ADC_MODESEL_4096;
        case OT_ACODEC_FS_11025:
        case OT_ACODEC_FS_12000:
        case OT_ACODEC_FS_22050:
        case OT_ACODEC_FS_24000:
        case OT_ACODEC_FS_44100:
        case OT_ACODEC_FS_48000:
        case OT_ACODEC_FS_96000:
            return ACODEC_ADC_MODESEL_6144;
        default:
            aio_err_trace("unsupported samplerate(%d)!\n", acodec_fs);
            return ACODEC_I2S_FS_BUTT;
    }
}

static td_void acodec_inner_soft_reset(void)
{
    acodec_dig_ctrl1 acodec_digctrl1;
    acodec_dig_ctrl2 acodec_digctrl2;
    acodec_dig_ctrl3 acodec_digctrl3;
    acodec_dig_ctrl4 acodec_digctrl4;
    acodec_dig_ctrl5 acodec_digctrl5;

    acodec_ana_reg0 acodec_anareg0;
    acodec_ana_reg1 acodec_anareg1;
    acodec_ana_reg2 acodec_anareg2;
    acodec_ana_reg3 acodec_anareg3;
    acodec_ana_reg4 acodec_anareg4;
    acodec_ana_reg5 acodec_anareg5;

    if (g_acodec_base_inner == TD_NULL) {
        aio_err_trace("haven't ioremap acodec regs!\n");
        return;
    }

    acodec_anareg0.ul32 = 0x1A1A2000; /* 默认为IN1 */
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);

    acodec_anareg1.ul32 = 0xDF605E66;
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, acodec_anareg1.ul32);

    acodec_anareg2.ul32 = 0x00255544;
    if (acodec_vref_is_fast()) {
        acodec_anareg2.bits.fs_vref = 0x1; /* VREF快速上电 */
    }
    acodec_hal_write_reg(ACODEC_ANA_REG2_ADDR, acodec_anareg2.ul32);

    acodec_anareg3.ul32 = 0x072D0451;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3.ul32);

    acodec_anareg4.ul32 = 0x00000000;
    acodec_hal_write_reg(ACODEC_ANA_REG4_ADDR, acodec_anareg4.ul32);

    acodec_anareg5.ul32 = 0x00000000;
    acodec_hal_write_reg(ACODEC_ANA_REG5_ADDR, acodec_anareg5.ul32);

    acodec_digctrl1.ul32 = 0xff035a00;
    acodec_hal_write_reg(ACODEC_DIG_CTRL1_ADDR, acodec_digctrl1.ul32);

    acodec_digctrl2.ul32 = 0x08000001;
    acodec_hal_write_reg(ACODEC_DIG_CTRL2_ADDR, acodec_digctrl2.ul32);

    acodec_digctrl3.ul32 = 0x06062424;
    acodec_hal_write_reg(ACODEC_DIG_CTRL3_ADDR, acodec_digctrl3.ul32);

    acodec_digctrl4.ul32 = 0x1e1ec001;
    acodec_hal_write_reg(ACODEC_DIG_CTRL4_ADDR, acodec_digctrl4.ul32);

    acodec_digctrl5.ul32 = 0x24242424;
    acodec_hal_write_reg(ACODEC_DIG_CTRL5_ADDR, acodec_digctrl5.ul32);
}

static td_s32 acodec_soft_reset(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl4 dig_ctrl4;

    ot_unused(cmd);
    ot_unused(arg);
    ot_unused(private_data);

    acodec_inner_soft_reset();

    /* unmute adc. */
    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);
    dig_ctrl4.bits.adcr_mute = 0;
    dig_ctrl4.bits.adcl_mute = 0;
    acodec_hal_write_reg(ACODEC_DIG_CTRL4_ADDR, dig_ctrl4.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_i2s1_fs(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl1 dig_ctrl1;
    acodec_ana_reg1 ana_reg1;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;
    if (reg_val >= OT_ACODEC_FS_BUTT || reg_val < OT_ACODEC_FS_8000) {
        aio_err_trace("invalid fs(%d), range is [%d,%d].\n", reg_val, OT_ACODEC_FS_8000, OT_ACODEC_FS_96000);
        return TD_FAILURE;
    }

    if (g_aiao_i2s_rate != acodec_get_sample_rate(reg_val)) {
        aio_err_trace("invalid fs(%d) when aiao_i2s_rate = %d.\n", reg_val, g_aiao_i2s_rate);
        return TD_FAILURE;
    }

    g_i2s1_fs_sel = reg_val;

    dig_ctrl1.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL1_ADDR);
    dig_ctrl1.bits.i2s1_fs_sel = acodec_get_i2s_fs(g_i2s1_fs_sel);
    acodec_hal_write_reg(ACODEC_DIG_CTRL1_ADDR, dig_ctrl1.ul32);

    ana_reg1.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG1_ADDR);
    ana_reg1.bits.mode_adcr = acodec_get_adc_mode_sel(reg_val);
    ana_reg1.bits.mode_adcl = acodec_get_adc_mode_sel(reg_val);
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, ana_reg1.ul32);

    /* rctune */
    ana_reg1.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG1_ADDR);
    ana_reg1.bits.rctune = 0;
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, ana_reg1.ul32);

    osal_udelay(30); /* wait 30 us. */
    ana_reg1.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG1_ADDR);
    ana_reg1.bits.rctune = 1;
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, ana_reg1.ul32);

    /* 记录rctune时的工作时钟 */
    g_acodec_tune_rate = g_aiao_i2s_rate;

    return TD_SUCCESS;
}

static td_s32 acodec_set_mixer(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;
    if (reg_val >= OT_ACODEC_MIXER_BUTT) {
        aio_err_trace("illegal mixer(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);

    if (reg_val == OT_ACODEC_MIXER_IN0) {
        /* mic in, single */
        ana_reg0.bits.linein_r_sel = 0x1;
        ana_reg0.bits.linein_l_sel = 0x1;
    } else if (reg_val == OT_ACODEC_MIXER_IN1) {
        /* line in, single */
        ana_reg0.bits.linein_r_sel = 0x3;
        ana_reg0.bits.linein_l_sel = 0x3; /* 实际测试LINEIN单端的左右声道与寄存器表单描述相反 4-->3 */
    } else {
        ana_reg0.bits.linein_r_sel = 0x5; /* line in, diff */
        ana_reg0.bits.linein_l_sel = 0x0; /* mic in, diff */
    }

    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, ana_reg0.ul32);

    return TD_SUCCESS;
}

static td_void set_input_vol_inner(td_s32 vol_val, acodec_ana_reg0 *ana_reg0, acodec_ana_reg1 *ana_reg1,
    acodec_dig_ctrl4 *dig_ctrl4)
{
    if ((vol_val >= ACODEC_IN_TOTAL_VOL_MIN) && (vol_val <= 0)) {
        ana_reg1->bits.boost_adcr = 0x0;
        ana_reg1->bits.boost_adcl = 0x0;

        ana_reg0->bits.linein_r_gain = 0x0;
        ana_reg0->bits.linein_l_gain = 0x0;

        dig_ctrl4->bits.adcl_vol = (td_u32)(ACODEC_IN_DIG_VOL_MAX - vol_val);
        dig_ctrl4->bits.adcr_vol = (td_u32)(ACODEC_IN_DIG_VOL_MAX - vol_val);
    } else if ((vol_val > 0) && (vol_val <= ACODEC_IN_ANA_VOL_GAIN)) {
        ana_reg1->bits.boost_adcr = 0x0;
        ana_reg1->bits.boost_adcl = 0x0;

        ana_reg0->bits.linein_r_gain = vol_val / ACODEC_IN_ANA_VOL_GAIN_STEP;
        ana_reg0->bits.linein_l_gain = vol_val / ACODEC_IN_ANA_VOL_GAIN_STEP;

        dig_ctrl4->bits.adcl_vol = ACODEC_IN_DIG_VOL_MAX - (vol_val % ACODEC_IN_ANA_VOL_GAIN_STEP);
        dig_ctrl4->bits.adcr_vol = ACODEC_IN_DIG_VOL_MAX - (vol_val % ACODEC_IN_ANA_VOL_GAIN_STEP);
    } else if ((vol_val > ACODEC_IN_ANA_VOL_GAIN) && (vol_val <= ACODEC_IN_ANA_VOL_MAX)) {
        ana_reg1->bits.boost_adcr = 0x1; /* open 20dB */
        ana_reg1->bits.boost_adcl = 0x1;

        ana_reg0->bits.linein_r_gain = (vol_val - ACODEC_IN_ANA_VOL_BOOST) / ACODEC_IN_ANA_VOL_GAIN_STEP;
        ana_reg0->bits.linein_l_gain = (vol_val - ACODEC_IN_ANA_VOL_BOOST) / ACODEC_IN_ANA_VOL_GAIN_STEP;

        dig_ctrl4->bits.adcl_vol =
            ACODEC_IN_DIG_VOL_MAX - (vol_val - ACODEC_IN_ANA_VOL_BOOST) % ACODEC_IN_ANA_VOL_GAIN_STEP;
        dig_ctrl4->bits.adcr_vol =
            ACODEC_IN_DIG_VOL_MAX - (vol_val - ACODEC_IN_ANA_VOL_BOOST) % ACODEC_IN_ANA_VOL_GAIN_STEP;
    } else if ((vol_val > ACODEC_IN_ANA_VOL_MAX) && (vol_val <= ACODEC_IN_TOTAL_VOL_MAX)) {
        ana_reg1->bits.boost_adcr = 1; /* open 20dB */
        ana_reg1->bits.boost_adcl = 1;

        ana_reg0->bits.linein_r_gain = 0xf;
        ana_reg0->bits.linein_l_gain = 0xf;

        dig_ctrl4->bits.adcl_vol = ACODEC_IN_TOTAL_VOL_MAX - vol_val;
        dig_ctrl4->bits.adcr_vol = ACODEC_IN_TOTAL_VOL_MAX - vol_val;
    }
}

static td_s32 acodec_set_input_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl4 dig_ctrl4;
    acodec_ana_reg0 ana_reg0;
    acodec_ana_reg1 ana_reg1;
    td_s32 vol_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    vol_val = *(td_s32 *)arg;

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg1.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG1_ADDR);
    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);

    if ((vol_val > ACODEC_IN_TOTAL_VOL_MAX) || (vol_val < ACODEC_IN_TOTAL_VOL_MIN)) {
        aio_err_trace("illegal volume(%d), range is [%d,%d].\n", vol_val,
            ACODEC_IN_TOTAL_VOL_MIN, ACODEC_IN_TOTAL_VOL_MAX);
        return TD_FAILURE;
    }

    set_input_vol_inner(vol_val, &ana_reg0, &ana_reg1, &dig_ctrl4);

    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, ana_reg0.ul32);
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, ana_reg1.ul32);
    acodec_hal_write_reg(ACODEC_DIG_CTRL4_ADDR, dig_ctrl4.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_output_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl3 dig_ctrl3;
    td_s32 vol_value;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    vol_value = *(td_s32 *)arg;
    if ((vol_value > ACODEC_OUT_TOTAL_VOL_MAX) || (vol_value < ACODEC_OUT_TOTAL_VOL_MIN)) {
        aio_err_trace("illegal volume(%d), range is [%d,%d].\n", vol_value,
            ACODEC_OUT_TOTAL_VOL_MIN, ACODEC_OUT_TOTAL_VOL_MAX);
        return TD_FAILURE;
    }

    dig_ctrl3.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL3_ADDR);
    dig_ctrl3.bits.dacl_vol = ACODEC_OUT_DIG_VOL_MAX - vol_value;
    dig_ctrl3.bits.dacr_vol = ACODEC_OUT_DIG_VOL_MAX - vol_value;
    acodec_hal_write_reg(ACODEC_DIG_CTRL3_ADDR, dig_ctrl3.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_get_input_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl4 dig_ctrl4;
    acodec_ana_reg0 ana_reg0;
    acodec_ana_reg1 ana_reg1;
    td_s32 vol_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg1.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG1_ADDR);
    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);

    if (ana_reg1.bits.boost_adcl == 0x1) {
        vol_val = ACODEC_IN_ANA_VOL_BOOST;
    } else {
        vol_val = 0;
    }

    if (ana_reg0.bits.linein_l_gain == 0x10) {
        vol_val += -1; /* 实际为-1.5db */
    } else {
        vol_val += ana_reg0.bits.linein_l_gain * ACODEC_IN_ANA_VOL_GAIN_STEP;
    }

    vol_val += ACODEC_IN_DIG_VOL_MAX - dig_ctrl4.bits.adcl_vol;

    *((td_s32 *)arg) = vol_val;

    return TD_SUCCESS;
}

static td_s32 acodec_get_output_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl3 dig_ctrl3;
    td_s32 vol_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    dig_ctrl3.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL3_ADDR);

    vol_val = ACODEC_OUT_DIG_VOL_MAX - dig_ctrl3.bits.dacl_vol;

    *((td_s32 *)arg) = vol_val;

    return TD_SUCCESS;
}

static td_s32 acodec_enable_boost_adcl(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg1 ana_reg1;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    reg_val = *(td_u32 *)arg;
    /* 0: 0dB, 1: 20dB */
    if (reg_val > 0x1) {
        aio_err_trace("illegal boost(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg1.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG1_ADDR);
    ana_reg1.bits.boost_adcl = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, ana_reg1.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_enable_boost_adcr(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg1 ana_reg1;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;
    /* 0: 0dB, 1: 20dB */
    if (reg_val > 0x1) {
        aio_err_trace("illegal boost(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg1.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG1_ADDR);
    ana_reg1.bits.boost_adcr = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, ana_reg1.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_gain_micl(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;
    /* V751范围是 0x0-0xF  0-30dB */
    if (reg_val > ACODEC_ADC_PGA_MAX) {
        aio_err_trace("illegal gain(%d), range is [%d,%d].\n", reg_val, ACODEC_ADC_PGA_MIN, ACODEC_ADC_PGA_MAX);
        return TD_FAILURE;
    }

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg0.bits.linein_l_gain = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, ana_reg0.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_gain_micr(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;
    /* V751范围是 0x0-0xF  0-30dB */
    if (reg_val > ACODEC_ADC_PGA_MAX) {
        aio_err_trace("illegal gain(%d), range is [%d,%d].\n", reg_val, ACODEC_ADC_PGA_MIN, ACODEC_ADC_PGA_MAX);
        return TD_FAILURE;
    }

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg0.bits.linein_r_gain = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, ana_reg0.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_get_gain_micl(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    reg_val = (td_u32)ana_reg0.bits.linein_l_gain;

    *(td_u32 *)arg = reg_val;

    return TD_SUCCESS;
}

static td_s32 acodec_get_gain_micr(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    reg_val = (td_u32)ana_reg0.bits.linein_r_gain;

    *(td_u32 *)arg = reg_val;

    return TD_SUCCESS;
}

static td_s32 acodec_set_dacl_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl3 dig_ctrl3;
    ot_acodec_volume_ctrl vol_ctrl;
    td_s32 ret;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    ret = memcpy_s(&vol_ctrl, sizeof(vol_ctrl), arg, sizeof(ot_acodec_volume_ctrl));
    if (ret != EOK) {
        aio_err_trace("memcpy_s fail with 0x%x.\n", ret);
        return TD_FAILURE;
    }

    if ((vol_ctrl.volume_ctrl > 0x7F) || (vol_ctrl.volume_ctrl_mute > 1)) {
        aio_err_trace("illegal volume, ctrl:%d, mute:%d.\n",
            vol_ctrl.volume_ctrl, vol_ctrl.volume_ctrl_mute);
        return TD_FAILURE;
    }

    dig_ctrl3.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL3_ADDR);
    dig_ctrl3.bits.dacl_mute = vol_ctrl.volume_ctrl_mute;
    dig_ctrl3.bits.dacl_vol = vol_ctrl.volume_ctrl;
    acodec_hal_write_reg(ACODEC_DIG_CTRL3_ADDR, dig_ctrl3.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_dacr_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl3 dig_ctrl3;
    ot_acodec_volume_ctrl vol_ctrl;
    td_s32 ret;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    ret = memcpy_s(&vol_ctrl, sizeof(vol_ctrl), arg, sizeof(ot_acodec_volume_ctrl));
    if (ret != EOK) {
        aio_err_trace("memcpy_s fail with 0x%x.\n", ret);
        return TD_FAILURE;
    }

    if ((vol_ctrl.volume_ctrl > 0x7F) || (vol_ctrl.volume_ctrl_mute > 1)) {
        aio_err_trace("illegal volume, ctrl:%d, mute:%d.\n",
            vol_ctrl.volume_ctrl, vol_ctrl.volume_ctrl_mute);
        return TD_FAILURE;
    }

    dig_ctrl3.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL3_ADDR);
    dig_ctrl3.bits.dacr_mute = vol_ctrl.volume_ctrl_mute;
    dig_ctrl3.bits.dacr_vol = vol_ctrl.volume_ctrl;
    acodec_hal_write_reg(ACODEC_DIG_CTRL3_ADDR, dig_ctrl3.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_adcl_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl4 dig_ctrl4;
    ot_acodec_volume_ctrl vol_ctrl;
    td_s32 ret;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    ret = memcpy_s(&vol_ctrl, sizeof(vol_ctrl), arg, sizeof(ot_acodec_volume_ctrl));
    if (ret != EOK) {
        aio_err_trace("memcpy_s fail with 0x%x.\n", ret);
        return TD_FAILURE;
    }

    if ((vol_ctrl.volume_ctrl > 0x7F) || (vol_ctrl.volume_ctrl_mute > 1)) {
        aio_err_trace("illegal volume, ctrl:%d, mute:%d.\n",
            vol_ctrl.volume_ctrl, vol_ctrl.volume_ctrl_mute);
        return TD_FAILURE;
    }

    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);
    dig_ctrl4.bits.adcl_mute = vol_ctrl.volume_ctrl_mute;
    dig_ctrl4.bits.adcl_vol = vol_ctrl.volume_ctrl;
    acodec_hal_write_reg(ACODEC_DIG_CTRL4_ADDR, dig_ctrl4.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_adcr_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl4 dig_ctrl4;
    ot_acodec_volume_ctrl vol_ctrl;
    td_s32 ret;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    ret = memcpy_s(&vol_ctrl, sizeof(vol_ctrl), arg, sizeof(ot_acodec_volume_ctrl));
    if (ret != EOK) {
        aio_err_trace("memcpy_s fail with 0x%x!\n", ret);
        return TD_FAILURE;
    }

    if ((vol_ctrl.volume_ctrl > 0x7F) || (vol_ctrl.volume_ctrl_mute > 1)) {
        aio_err_trace("illegal volume, ctrl:%d, mute:%d.\n",
            vol_ctrl.volume_ctrl, vol_ctrl.volume_ctrl_mute);
        return TD_FAILURE;
    }

    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);
    dig_ctrl4.bits.adcr_mute = vol_ctrl.volume_ctrl_mute;
    dig_ctrl4.bits.adcr_vol = vol_ctrl.volume_ctrl;
    acodec_hal_write_reg(ACODEC_DIG_CTRL4_ADDR, dig_ctrl4.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_get_dacl_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl3 dig_ctrl3;
    ot_acodec_volume_ctrl vol_ctrl;
    td_s32 ret;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    dig_ctrl3.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL3_ADDR);
    vol_ctrl.volume_ctrl_mute = dig_ctrl3.bits.dacl_mute;
    vol_ctrl.volume_ctrl = dig_ctrl3.bits.dacl_vol;

    ret = memcpy_s(arg, sizeof(ot_acodec_volume_ctrl), &vol_ctrl, sizeof(vol_ctrl));
    if (ret != EOK) {
        aio_err_trace("dacl_vol memcpy_s fail, ret = 0x%x!\n", ret);
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_s32 acodec_get_dacr_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl3 dig_ctrl3;
    ot_acodec_volume_ctrl vol_ctrl;
    td_s32 ret;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    dig_ctrl3.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL3_ADDR);
    vol_ctrl.volume_ctrl_mute = dig_ctrl3.bits.dacr_mute;
    vol_ctrl.volume_ctrl = dig_ctrl3.bits.dacr_vol;

    ret = memcpy_s(arg, sizeof(ot_acodec_volume_ctrl), &vol_ctrl, sizeof(vol_ctrl));
    if (ret != EOK) {
        aio_err_trace("dacr_vol memcpy_s fail, ret = 0x%x!\n", ret);
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_s32 acodec_get_adcl_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl4 dig_ctrl4;
    ot_acodec_volume_ctrl vol_ctrl;
    td_s32 ret;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);
    vol_ctrl.volume_ctrl_mute = dig_ctrl4.bits.adcl_mute;
    vol_ctrl.volume_ctrl = dig_ctrl4.bits.adcl_vol;

    ret = memcpy_s(arg, sizeof(ot_acodec_volume_ctrl), &vol_ctrl, sizeof(vol_ctrl));
    if (ret != EOK) {
        aio_err_trace("adcl_vol memcpy_s fail, ret = 0x%x!\n", ret);
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_s32 acodec_get_adcr_vol(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl4 dig_ctrl4;
    ot_acodec_volume_ctrl vol_ctrl;
    td_s32 ret;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);
    vol_ctrl.volume_ctrl_mute = dig_ctrl4.bits.adcr_mute;
    vol_ctrl.volume_ctrl = dig_ctrl4.bits.adcr_vol;

    ret = memcpy_s(arg, sizeof(ot_acodec_volume_ctrl), &vol_ctrl, sizeof(vol_ctrl));
    if (ret != EOK) {
        aio_err_trace("adcr_vol memcpy_s fail, ret = 0x%x!\n", ret);
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_s32 acodec_set_micl_mute(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    reg_val = *(td_u32 *)arg;
    if (reg_val > 1) {
        return TD_FAILURE;
    }

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg0.bits.mute_linein_l = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, ana_reg0.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_micr_mute(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    reg_val = *(td_u32 *)arg;
    if (reg_val > 1) {
        return TD_FAILURE;
    }

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg0.bits.mute_linein_r = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, ana_reg0.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_dacl_mute(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg3 ana_reg3;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    reg_val = *(td_u32 *)arg;
    if (reg_val > 1) {
        return TD_FAILURE;
    }

    ana_reg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    ana_reg3.bits.mute_dacl = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, ana_reg3.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_dacr_mute(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg3 ana_reg3;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    reg_val = *(td_u32 *)arg;
    if (reg_val > 1) {
        return TD_FAILURE;
    }

    ana_reg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    ana_reg3.bits.mute_dacr = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, ana_reg3.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_dac_soft_mute(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl2 dig_ctrl2;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *((td_u32 *)arg);
    /* 0:disable, 1:enable */
    if (reg_val > 0x1) {
        aio_err_trace("illegal soft_mute(%d).\n", reg_val);
        return TD_FAILURE;
    }

    dig_ctrl2.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL2_ADDR);
    dig_ctrl2.bits.smutel = reg_val;
    dig_ctrl2.bits.smuter = reg_val;
    dig_ctrl2.bits.sunmutel = 0x0;
    dig_ctrl2.bits.sunmuter = 0x0;
    acodec_hal_write_reg(ACODEC_DIG_CTRL2_ADDR, dig_ctrl2.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_dac_soft_unmute(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl2 dig_ctrl2;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *((td_u32 *)arg);
    /* 0:disable, 1:enable */
    if (reg_val > 0x1) {
        aio_err_trace("illegal soft_mute(%d).\n", reg_val);
        return TD_FAILURE;
    }

    dig_ctrl2.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL2_ADDR);
    dig_ctrl2.bits.sunmutel = reg_val;
    dig_ctrl2.bits.sunmuter = reg_val;
    dig_ctrl2.bits.smutel = 0x0;
    dig_ctrl2.bits.smuter = 0x0;
    acodec_hal_write_reg(ACODEC_DIG_CTRL2_ADDR, dig_ctrl2.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_dac_soft_mute_rate(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl2 dig_ctrl2;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *((td_u32 *)arg);
    /* 0:fs/2, 1:fs/8, 2:fs/32, 3:fs/64 */
    if (reg_val > ACODEC_SOFT_MUTE_RATE_FS_DIV64) {
        aio_err_trace("illegal soft_mute_rate(%d), range is [%d,%d].\n", reg_val,
            ACODEC_SOFT_MUTE_RATE_FS_DIV2, ACODEC_SOFT_MUTE_RATE_FS_DIV64);
        return TD_FAILURE;
    }

    dig_ctrl2.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL2_ADDR);
    dig_ctrl2.bits.mutel_rate = reg_val;
    dig_ctrl2.bits.muter_rate = reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL2_ADDR, dig_ctrl2.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_pd_dacl(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg3 ana_reg3;
    acodec_dig_ctrl1 dig_ctrl1;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *((td_u32 *)arg);

    /* 0: power up, 1: power down */
    if (reg_val > 0x1) {
        aio_err_trace("illegal pd(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    ana_reg3.bits.pd_dacl_dff = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, ana_reg3.ul32);

    dig_ctrl1.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL1_ADDR);
    dig_ctrl1.bits.dacl_en = !reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL1_ADDR, dig_ctrl1.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_pd_dacr(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl1 dig_ctrl1;
    acodec_ana_reg3 ana_reg3;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;
    /* 0: power up, 1: power down */
    if (reg_val > 0x1) {
        aio_err_trace("illegal pd(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    ana_reg3.bits.pd_dacr_dff = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, ana_reg3.ul32);

    dig_ctrl1.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL1_ADDR);
    dig_ctrl1.bits.dacr_en = !reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL1_ADDR, dig_ctrl1.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_pd_adcl(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl1 dig_ctrl1;
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    reg_val = *(td_u32 *)arg;
    /* 0: power up, 1: power down */
    if (reg_val > 0x1) {
        aio_err_trace("illegal pd(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg0.bits.pd_adcl = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, ana_reg0.ul32);
    dig_ctrl1.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL1_ADDR);
    dig_ctrl1.bits.adcl_en = !reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL1_ADDR, dig_ctrl1.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_pd_adcr(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl1 dig_ctrl1;
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;

    /* 0: power up, 1: power down */
    if (reg_val > 0x1) {
        aio_err_trace("illegal pd(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg0.bits.pd_adcr = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, ana_reg0.ul32);

    dig_ctrl1.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL1_ADDR);
    dig_ctrl1.bits.adcr_en = !reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL1_ADDR, dig_ctrl1.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_pd_lineinl(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;

    /* 0: power up, 1: power down */
    if (reg_val > 0x1) {
        aio_err_trace("illegal pd(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg0.bits.pd_linein_l = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, ana_reg0.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_pd_lineinr(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg0 ana_reg0;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;

    /* 0: power up, 1: power down */
    if (reg_val > 0x1) {
        aio_err_trace("illegal pd(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    ana_reg0.bits.pd_linein_r = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, ana_reg0.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_sel_dac_clk(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg3 ana_reg3;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;

    /* 0: rising edge, 1: falling edge */
    if (reg_val > 0x1) {
        aio_err_trace("illegal clk_sel(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    ana_reg3.bits.ctrl_clk_dac_ph = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, ana_reg3.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_sel_adc_clk(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg3 ana_reg3;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;

    /* 0: rising edge, 1: falling edge */
    if (reg_val > 0x1) {
        aio_err_trace("illegal clk_sel(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    ana_reg3.bits.ctrl_clk_adc_ph = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, ana_reg3.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_sel_ana_mclk(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_ana_reg3 ana_reg3;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;

    /* 0:falling edge, 1:rising edge */
    if (reg_val > 0x1) {
        aio_err_trace("illegal clk_sel(%d).\n", reg_val);
        return TD_FAILURE;
    }

    ana_reg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    ana_reg3.bits.ctrl_mclk_ph = reg_val;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, ana_reg3.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_sel_dacl_track(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl2 dig_ctrl2;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *((td_u32 *)arg);

    /* 0:left, 1:right */
    if (reg_val > 0x1) {
        aio_err_trace("illegal track(%d).\n", reg_val);
        return TD_FAILURE;
    }

    dig_ctrl2.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL2_ADDR);
    dig_ctrl2.bits.dacl_lrsel = reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL2_ADDR, dig_ctrl2.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_sel_dacr_track(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl2 dig_ctrl2;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *((td_u32 *)arg);

    /* 0:left, 1:right */
    if (reg_val > 0x1) {
        aio_err_trace("illegal track(%d).\n", reg_val);
        return TD_FAILURE;
    }

    dig_ctrl2.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL2_ADDR);
    dig_ctrl2.bits.dacr_lrsel = reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL2_ADDR, dig_ctrl2.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_sel_adcl_track(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl4 dig_ctrl4;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *((td_u32 *)arg);

    /* 0:left, 1:right */
    if (reg_val > 0x1) {
        aio_err_trace("illegal track(%d).\n", reg_val);
        return TD_FAILURE;
    }

    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);
    dig_ctrl4.bits.adcl_lrsel = reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL4_ADDR, dig_ctrl4.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_sel_adcr_track(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl4 dig_ctrl4;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *((td_u32 *)arg);

    /* 0:left, 1:right */
    if (reg_val > 0x1) {
        aio_err_trace("illegal track(%d).\n", reg_val);
        return TD_FAILURE;
    }

    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);
    dig_ctrl4.bits.adcr_lrsel = reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL4_ADDR, dig_ctrl4.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_dac_de_emphasis(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl2 dig_ctrl2;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;

    /* 0:none, 1:32kHz, 2:44kHz, 3:48kHz */
    if (reg_val > ACODEC_DE_EMPHASIS_48K) {
        aio_err_trace("illegal de_emphasis(%d), range is [%d,%d].\n", reg_val,
            ACODEC_DE_EMPHASIS_NONE, ACODEC_DE_EMPHASIS_48K);
        return TD_FAILURE;
    }

    dig_ctrl2.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL2_ADDR);
    dig_ctrl2.bits.dacl_deemph = reg_val;
    dig_ctrl2.bits.dacr_deemph = reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL2_ADDR, dig_ctrl2.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_adc_hp_filter(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl4 dig_ctrl4;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;

    /* 0:disable, 1:enable */
    if (reg_val > 0x1) {
        aio_err_trace("illegal hp_filter(%d).\n", reg_val);
        return TD_FAILURE;
    }

    dig_ctrl4.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL4_ADDR);
    dig_ctrl4.bits.adcr_hpf_en = reg_val;
    dig_ctrl4.bits.adcl_hpf_en = reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL4_ADDR, dig_ctrl4.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_set_i2s1_data_width(td_u32 cmd, td_void *arg, td_void *private_data)
{
    acodec_dig_ctrl1 dig_ctrl1;
    td_u32 reg_val;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    acodec_check_reg_remap_return();

    reg_val = *(td_u32 *)arg;

    /* 0:16bit, 1:18bit, 2:20bit, 3:24bit */
    if (reg_val > ACODEC_DATA_WIDTH_24BIT) {
        aio_err_trace("illegal data_width(%d), range is [%d,%d].\n", reg_val,
            ACODEC_DATA_WIDTH_16BIT, ACODEC_DATA_WIDTH_24BIT);
        return TD_FAILURE;
    }

    dig_ctrl1.ul32 = acodec_hal_read_reg(ACODEC_DIG_CTRL1_ADDR);
    dig_ctrl1.bits.i2s1_data_bits = reg_val;
    acodec_hal_write_reg(ACODEC_DIG_CTRL1_ADDR, dig_ctrl1.ul32);

    return TD_SUCCESS;
}

static td_s32 acodec_query_status(unsigned int cmd, void *arg, void *private_data)
{
    td_u32 *status = TD_NULL;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    status = (td_u32 *)arg;

    *status = (acodec_get_power_state() == ACODEC_POWER_UP) ? 1 : 0;

    return TD_SUCCESS;
}

static td_void acodec_set_aiao_i2s_rate(ot_audio_sample_rate i2s_rate)
{
    g_aiao_i2s_rate = i2s_rate;
}

static acodec_export_func g_export_funcs = {
    .pfn_acodec_set_i2s_rate = acodec_set_aiao_i2s_rate,
};

static td_s32 acodec_umap_init(td_void *p)
{
    ot_unused(p);
    return TD_SUCCESS;
}

static td_void acodec_umap_exit(td_void)
{
    return;
}

static td_void acodec_query_state(mod_state *state)
{
    if (state == TD_NULL) {
        return;
    }

    *state = MOD_STATE_FREE;
    return;
}

static td_void acodec_notify(mod_notice_id notice)
{
    ot_unused(notice);
    return;
}

static td_u32 acodec_get_ver_magic(td_void)
{
    return VERSION_MAGIC;
}

static umap_module g_acodec_module = {
    .mod_id = OT_ID_ACODEC,
    .mod_name = "acodec",

    .pfn_init = acodec_umap_init,
    .pfn_exit = acodec_umap_exit,
    .pfn_query_state = acodec_query_state,
    .pfn_notify = acodec_notify,
    .pfn_ver_checker = acodec_get_ver_magic,

    .export_funcs = &g_export_funcs,
    .data = TD_NULL,
};

/* device open. set counter */
static int acodec_open(void *private_data)
{
    ot_unused(private_data);
    if (g_open_cnt == 0) {
        g_open_cnt++;
        return 0;
    }

    aio_err_trace("acodec is already opened.\n");
    return -1;
}

/* close device, do nothing! */
static int acodec_close(void *private_data)
{
    ot_unused(private_data);
    g_open_cnt--;
    return 0;
}

static td_s32 acodec_resume(unsigned int cmd, void *arg, void *private_data);
static td_s32 acodec_suspend(unsigned int cmd, void *arg, void *private_data);

static osal_ioctl_cmd g_acodec_ioctl_cmd_list[] = {
    /* input/output volume */
    { OT_ACODEC_SET_INPUT_VOLUME, acodec_set_input_vol },
    { OT_ACODEC_SET_OUTPUT_VOLUME, acodec_set_output_vol },
    { OT_ACODEC_GET_INPUT_VOLUME, acodec_get_input_vol },
    { OT_ACODEC_GET_OUTPUT_VOLUME, acodec_get_output_vol },
    /* analog part input gain */
    { OT_ACODEC_ENABLE_BOOSTL, acodec_enable_boost_adcl },
    { OT_ACODEC_ENABLE_BOOSTR, acodec_enable_boost_adcr },
    { OT_ACODEC_SET_GAIN_MICL, acodec_set_gain_micl },
    { OT_ACODEC_SET_GAIN_MICR, acodec_set_gain_micr },
    { OT_ACODEC_GET_GAIN_MICL, acodec_get_gain_micl },
    { OT_ACODEC_GET_GAIN_MICR, acodec_get_gain_micr },
    /* ADC/DAC volume */
    { OT_ACODEC_SET_DACL_VOLUME, acodec_set_dacl_vol },
    { OT_ACODEC_SET_DACR_VOLUME, acodec_set_dacr_vol },
    { OT_ACODEC_SET_ADCL_VOLUME, acodec_set_adcl_vol },
    { OT_ACODEC_SET_ADCR_VOLUME, acodec_set_adcr_vol },
    { OT_ACODEC_GET_DACL_VOLUME, acodec_get_dacl_vol },
    { OT_ACODEC_GET_DACR_VOLUME, acodec_get_dacr_vol },
    { OT_ACODEC_GET_ADCL_VOLUME, acodec_get_adcl_vol },
    { OT_ACODEC_GET_ADCR_VOLUME, acodec_get_adcr_vol },
    /* input/output mute */
    { OT_ACODEC_SET_MICL_MUTE, acodec_set_micl_mute },
    { OT_ACODEC_SET_MICR_MUTE, acodec_set_micr_mute },
    { OT_ACODEC_SET_DACL_MUTE, acodec_set_dacl_mute },
    { OT_ACODEC_SET_DACR_MUTE, acodec_set_dacr_mute },
    /* DAC soft mute */
    { OT_ACODEC_DAC_SOFT_MUTE, acodec_set_dac_soft_mute },
    { OT_ACODEC_DAC_SOFT_UNMUTE, acodec_set_dac_soft_unmute },
    { OT_ACODEC_DAC_SOFT_MUTE_RATE, acodec_set_dac_soft_mute_rate },
    /* ADC/DAC power down */
    { OT_ACODEC_SET_PD_DACL, acodec_set_pd_dacl },
    { OT_ACODEC_SET_PD_DACR, acodec_set_pd_dacr },
    { OT_ACODEC_SET_PD_ADCL, acodec_set_pd_adcl },
    { OT_ACODEC_SET_PD_ADCR, acodec_set_pd_adcr },
    { OT_ACODEC_SET_PD_LINEINL, acodec_set_pd_lineinl },
    { OT_ACODEC_SET_PD_LINEINR, acodec_set_pd_lineinr },
    /* ADC/DAC clk */
    { OT_ACODEC_SELECT_DAC_CLK, acodec_sel_dac_clk },
    { OT_ACODEC_SELECT_ADC_CLK, acodec_sel_adc_clk },
    { OT_ACODEC_SELECT_ANA_MCLK, acodec_sel_ana_mclk },
    /* ADC/DAC track */
    { OT_ACODEC_DACL_SELECT_TRACK, acodec_sel_dacl_track },
    { OT_ACODEC_DACR_SELECT_TRACK, acodec_sel_dacr_track },
    { OT_ACODEC_ADCL_SELECT_TRACK, acodec_sel_adcl_track },
    { OT_ACODEC_ADCR_SELECT_TRACK, acodec_sel_adcr_track },
    /* misc */
    { OT_ACODEC_SOFT_RESET_CTRL, acodec_soft_reset },
    { OT_ACODEC_SET_I2S1_FS, acodec_set_i2s1_fs },
    { OT_ACODEC_SET_MIXER_MIC, acodec_set_mixer },
    { OT_ACODEC_SET_DAC_DE_EMPHASIS, acodec_set_dac_de_emphasis },
    { OT_ACODEC_SET_ADC_HP_FILTER, acodec_set_adc_hp_filter },
    { OT_ACODEC_SET_I2S1_DATA_WIDTH, acodec_set_i2s1_data_width },
    { OT_ACODEC_QUERY_STATUS, acodec_query_status },
    { OT_ACODEC_RESUME, acodec_resume },
    { OT_ACODEC_SUSPEND, acodec_suspend },
};

static td_void adjust_vref_pd_res_sel(td_void)
{
    td_u32 i;
    td_u32 value;
    acodec_ana_reg4 acodec_anareg4;

    value = 0x800;
    for (i = 0; i < 12; i++) { /* 12: VREF_PD_RES_SEL<11>~ VREF_PD_RES_SEL<0> */
        acodec_anareg4.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG4_ADDR);
        acodec_anareg4.bits.vref_pd_res_sel_b0_b11 = acodec_anareg4.bits.vref_pd_res_sel_b0_b11 | value;
        acodec_hal_write_reg(ACODEC_ANA_REG4_ADDR, acodec_anareg4.ul32);

        value = value >> 1;

        if (acodec_is_init_fast() != TD_TRUE) {
            osal_msleep(1);
        }
    }
}

static td_void adjust_pop_res_sel(td_void)
{
    td_u32 i;
    td_u32 value;
    acodec_ana_reg4 acodec_anareg4;

    value = 0x80;
    for (i = 0; i < 8; i++) { /* 8: step num */
        acodec_anareg4.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG4_ADDR);
        acodec_anareg4.bits.pop_res_sel = acodec_anareg4.bits.pop_res_sel | value;
        acodec_hal_write_reg(ACODEC_ANA_REG4_ADDR, acodec_anareg4.ul32);

        value = value >> 1;

        if (acodec_is_init_fast() != TD_TRUE) {
            osal_msleep(1);
        }
    }
}

static td_void acodec_exit_step_1_5(td_void)
{
    acodec_ana_reg0 acodec_anareg0;
    acodec_ana_reg3 acodec_anareg3;

    /* 1.关闭ADC通路；close ADC channel */
    acodec_anareg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0.bits.pd_linein_l = 0x1;
    acodec_anareg0.bits.pd_linein_r = 0x1;
    acodec_anareg0.bits.pd_adcl = 0x1;
    acodec_anareg0.bits.pd_adcr = 0x1;
    acodec_anareg0.bits.mute_linein_l = 0x1;
    acodec_anareg0.bits.mute_linein_r = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);

    /* 2.配置PD_MICBIAS1/2=1，关闭MICBIAS电路 */
    acodec_anareg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0.bits.pd_micbias1 = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);

    /* 3.配置RSTB_DAC=0，复位DAC */
    acodec_anareg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3.bits.rstb_dac = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3.ul32);

    /* 4.配置POP_LINEOUT_PULL_EN=1，打开lineout输出节点拉共模VCM的开关 */
    acodec_anareg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3.bits.pop_lineout_pull_en = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3.ul32);

    /* 5.配置PD_LINEOUTL/R=1，关闭输出级，等待100ms */
    acodec_anareg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0.bits.pd_lineoutl = 0x1;
    acodec_anareg0.bits.pd_lineoutr = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);

    if (acodec_is_init_fast() != TD_TRUE) {
        osal_msleep(100); /* sleep 100 ms. */
    }
}

static td_void acodec_exit_step_6_10(td_void)
{
    acodec_ana_reg0 acodec_anareg0;
    acodec_ana_reg2 acodec_anareg2;
    acodec_ana_reg3 acodec_anareg3;

    /* 6.配置EN_LDO=0，关闭LDO */
    acodec_anareg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0.bits.en_ldo = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);

    /* 7.配置PD_DAC_VREF=1，关闭DAC_VREF */
    acodec_anareg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0.bits.pd_dac_vref = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);

    /*
     * 8.配置PD_VREF=1，关闭VREF，
     * 依次将VREF_PD_RES_SEL<11>~ VREF_PD_RES_SEL<0>、EXTMODE配置为1，
     * 时间间隔100u（以该步奏不产生POP音为准，软件需要根据实际情况调整时间间隔）；
     * 然后配置VREF_PU_PDB=0
     */
    acodec_anareg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0.bits.pd_vref = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);

    if (acodec_is_init_fast() != TD_TRUE) {
        osal_msleep(1);
    }

    adjust_vref_pd_res_sel();

    /* EXTMODE配置为1 */
    acodec_anareg2.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG2_ADDR);
    acodec_anareg2.bits.vref_pu_pdb = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG2_ADDR, acodec_anareg2.ul32);

    /*
     * 9.配置POP_RES_SEL<7>~ POP_RES_SEL<0>=1，时间间隔设为100u
     * （以该步奏不产生POP音为准，软件需要根据实际情况调整时间间隔）
     */
    adjust_pop_res_sel();

    /* 10.最后配置PU_POP_PULLB_REG=0，打开lineout输出节点冷上电防POP下拉开关 */
    acodec_anareg3.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3.bits.pu_pop_pullb_reg = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3.ul32);

    /* 11.配置PD_CTCM_RX=1，PD_CTCM_TX=1，PD_IBIAS=1，关闭CTCM和IBIAS */
    acodec_anareg0.ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0.bits.pd_ctcm_rx = 0x1;
    acodec_anareg0.bits.pd_ctcm_tx = 0x1;
    acodec_anareg0.bits.pd_ibias = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);
}

/* the various file operations we support. */
static int acodec_reboot(struct osal_notifier_block *self, unsigned long data, void *pdata)
{
    acodec_dig_ctrl3 acodec_digctrl3;

    ot_unused(self);
    ot_unused(data);
    ot_unused(pdata);

    acodec_digctrl3.ul32 = 0x7f7f2424; /* 音量最小 */
    acodec_hal_write_reg(ACODEC_DIG_CTRL3_ADDR, acodec_digctrl3.ul32);

    if (acodec_is_init_fast() != TD_TRUE) {
        osal_msleep(50); /* sleep 50 ms. */
    }

    /************* 下电POP音抑制流程 *************/
    acodec_exit_step_1_5();
    acodec_exit_step_6_10();

    acodec_set_power_state(ACODEC_POWER_DOWN);

    /* 11.恢复寄存器初始值 */
#ifdef ACODEC_DEBUG
    aocdec_set_default_value();
#endif

    return TD_SUCCESS;
}

static struct osal_notifier_block g_acodec_reboot_notifier = {
    .notifier_call = acodec_reboot,
};

static void acodec_software_init_step_1_8(acodec_ana_reg0 *acodec_anareg0, acodec_ana_reg2 *acodec_anareg2,
    acodec_ana_reg3 *acodec_anareg3)
{
    td_u32 wait_ms = acodec_get_vref_wait_time();
    /*
     * 1.维持寄存器初始值状态
     * 2.配置RSTN=1，PD_DAC_CLK=0，解除系统复位，正常CLK输入
     */
    acodec_anareg3->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3->bits.rstn = 0x1;
    acodec_anareg3->bits.pd_dac_clk = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3->ul32);

    /* 3.配置POP_LINEOUT_PULL_EN=1,配置LINEOUT输出拉到共模VCM */
    acodec_anareg3->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3->bits.pop_lineout_pull_en = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3->ul32);

    /* 4.配置POP_RST=1，配置POP抑制电路处于复位 */
    acodec_anareg3->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3->bits.pop_rst = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3->ul32);

    /* 5.配置PD_CTCM_RX=0，PD_CTCM_TX=0，PD_DAC_VREF=0，PD_IBIAS=0，开启上下行CTCM、IBIAS、DAC_VREF */
    acodec_anareg0->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0->bits.pd_ctcm_rx = 0x0;
    acodec_anareg0->bits.pd_ctcm_tx = 0x0;
    acodec_anareg0->bits.pd_dac_vref = 0x0;
    acodec_anareg0->bits.pd_ibias = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0->ul32);

    /* 6.配置PD_DACL/R_DFF=0，解除DAC的PD状态，配置MUTE_DACL/R=0，解除DAC的MUTE状态 */
    acodec_anareg3->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3->bits.pd_dacl_dff = 0x0;
    acodec_anareg3->bits.pd_dacr_dff = 0x0;
    acodec_anareg3->bits.mute_dacl = 0x0;
    acodec_anareg3->bits.mute_dacr = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3->ul32);

    /* 7.配置PU_POP_PULLB_REG=1，关闭lineout输出节点冷上电下拉开关 */
    acodec_anareg3->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3->bits.pu_pop_pullb_reg = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3->ul32);

    /* 8.先配置PD_VREF=0，再配置VREF_PU_PDB=1，解除VREF的PD状态，等待200ms */
    acodec_anareg0->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0->bits.pd_vref = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0->ul32);
    acodec_anareg2->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG2_ADDR);
    acodec_anareg2->bits.vref_pu_pdb = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG2_ADDR, acodec_anareg2->ul32);

    osal_msleep(wait_ms);
}

static void acodec_software_init(acodec_ana_reg0 *acodec_anareg0, acodec_ana_reg1 *acodec_anareg1,
    acodec_ana_reg2 *acodec_anareg2, acodec_ana_reg3 *acodec_anareg3)
{
    td_u32 pop_rst_wait_ms = acodec_get_pop_rst_wait_time();
    td_u32 pd_lineout_wait_ms = acodec_get_pd_lineout_wait_time();
    /************* 上电POP音抑制流程 *************/
    acodec_software_init_step_1_8(acodec_anareg0, acodec_anareg2, acodec_anareg3);

    /* 9.配置EN_LDO=1，开启LDO */
    acodec_anareg0->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0->bits.en_ldo = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0->ul32);

    /* 10.配置POP_RST=0，解除POP抑制电路的RESET状态 */
    acodec_anareg3->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3->bits.pop_rst = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3->ul32);

    osal_msleep(pop_rst_wait_ms); /* 临时增加延迟以减小pop音，待软件指南更新. */

    /* 11.配置PD_LINEOUTL/R =0，解除输出级PD状态，等待100ms */
    acodec_anareg0->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0->bits.pd_lineoutl = 0x0;
    acodec_anareg0->bits.pd_lineoutr = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0->ul32);

    osal_msleep(pd_lineout_wait_ms);

    /* 12.配置POP_LINEOUT_PULL_EN=0，关闭lineout输出节点拉共模VCM的开关 */
    acodec_anareg3->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3->bits.pop_lineout_pull_en = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3->ul32);

    /* 13.配置PD_MICBIAS1/2=0，解除MICBIAS的PD状态 */
    acodec_anareg0->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0->bits.pd_micbias1 = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0->ul32);

    /* 14.配置PD_RCTUNE=0，解除RC校正电路的PD状态 */
    acodec_anareg1->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG1_ADDR);
    acodec_anareg1->bits.pd_rctune = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, acodec_anareg1->ul32);

    /* 15.配置EN_RCTUNE=1，启动RC校正，等待30us */
    acodec_anareg1->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG1_ADDR);
    acodec_anareg1->bits.rctune = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, acodec_anareg1->ul32);

    osal_mdelay(1);

    /* 16.配置PD_LINEIN_L/R=0，PD_ADCL/R=0开启ADC通路 */
    acodec_anareg0->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG0_ADDR);
    acodec_anareg0->bits.pd_linein_l = 0x0;
    acodec_anareg0->bits.pd_linein_r = 0x0;
    acodec_anareg0->bits.pd_adcl = 0x0;
    acodec_anareg0->bits.pd_adcr = 0x0;
    acodec_anareg0->bits.mute_linein_l = 0x0;
    acodec_anareg0->bits.mute_linein_r = 0x0;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0->ul32);

    /* 17.配置RSTB_DAC=1，解除DAC复位状态 */
    acodec_anareg3->ul32 = acodec_hal_read_reg(ACODEC_ANA_REG3_ADDR);
    acodec_anareg3->bits.rstb_dac = 0x1;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3->ul32);
}

static void aocdec_set_default_value(void)
{
    acodec_ana_reg0 acodec_anareg0;
    acodec_ana_reg1 acodec_anareg1;
    acodec_ana_reg2 acodec_anareg2;
    acodec_ana_reg3 acodec_anareg3;
    acodec_ana_reg4 acodec_anareg4;
    acodec_ana_reg5 acodec_anareg5;

    acodec_anareg0.ul32 = ACODEC_ANA_REG0_DEFAULT;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);
    acodec_anareg1.ul32 = ACODEC_ANA_REG1_DEFAULT;
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, acodec_anareg1.ul32);
    acodec_anareg2.ul32 = ACODEC_ANA_REG2_DEFAULT;
    acodec_hal_write_reg(ACODEC_ANA_REG2_ADDR, acodec_anareg2.ul32);
    acodec_anareg3.ul32 = ACODEC_ANA_REG3_DEFAULT;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3.ul32);
    acodec_anareg4.ul32 = ACODEC_ANA_REG4_DEFAULT;
    acodec_hal_write_reg(ACODEC_ANA_REG4_ADDR, acodec_anareg4.ul32);
    acodec_anareg5.ul32 = ACODEC_ANA_REG5_DEFAULT;
    acodec_hal_write_reg(ACODEC_ANA_REG5_ADDR, acodec_anareg5.ul32);
}

static void acodec_hardware_init(void)
{
    acodec_ana_reg0 acodec_anareg0;
    acodec_ana_reg1 acodec_anareg1;
    acodec_ana_reg2 acodec_anareg2;
    acodec_ana_reg3 acodec_anareg3;

    acodec_dig_ctrl1 acodec_digctrl1;
    acodec_dig_ctrl2 acodec_digctrl2;
    acodec_dig_ctrl3 acodec_digctrl3;
    acodec_dig_ctrl4 acodec_digctrl4;
    acodec_dig_ctrl5 acodec_digctrl5;

    acodec_pop_cfg0 pop_cfg0;
    acodec_pop_cfg1 pop_cfg1;
    acodec_pop_start pop_start;
    td_u32 wait_ms = acodec_get_vref_wait_time();

    /* acodec数字部分. */
    acodec_digctrl1.ul32 = 0xff035a00;
    acodec_hal_write_reg(ACODEC_DIG_CTRL1_ADDR, acodec_digctrl1.ul32);

    acodec_digctrl2.ul32 = 0x08000001;
    acodec_hal_write_reg(ACODEC_DIG_CTRL2_ADDR, acodec_digctrl2.ul32);

    acodec_digctrl3.ul32 = 0x06062424;
    acodec_hal_write_reg(ACODEC_DIG_CTRL3_ADDR, acodec_digctrl3.ul32);

    acodec_digctrl4.ul32 = 0x1e1ec001;
    acodec_hal_write_reg(ACODEC_DIG_CTRL4_ADDR, acodec_digctrl4.ul32);

    acodec_digctrl5.ul32 = 0x24242424;
    acodec_hal_write_reg(ACODEC_DIG_CTRL5_ADDR, acodec_digctrl5.ul32);

    /* acodec模拟部分 */
    /* Hi3519DV500 为了避免芯片失效，先将bit13 LDO下电，等pop产生后，再将LDO上电，Hi3516CV610延用 */
    acodec_anareg0.ul32 = 0x1C1C0000;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);

    acodec_anareg1.ul32 = 0xDF605E66;
    acodec_hal_write_reg(ACODEC_ANA_REG1_ADDR, acodec_anareg1.ul32);

    acodec_anareg2.ul32 = 0x00255504;
    if (acodec_vref_is_fast()) {
        acodec_anareg2.bits.fs_vref = 0x1; /* VREF快速上电 */
    }
    acodec_hal_write_reg(ACODEC_ANA_REG2_ADDR, acodec_anareg2.ul32);

    acodec_anareg3.ul32 = 0x072D0451;
    acodec_hal_write_reg(ACODEC_ANA_REG3_ADDR, acodec_anareg3.ul32);

    /* depop on. */
    pop_cfg0.ul32 = 0x0;
    acodec_hal_write_reg(ACODEC_POP_CFG0_ADDR, pop_cfg0.ul32);

    pop_cfg1.ul32 = 0x76543210;
    acodec_hal_write_reg(ACODEC_POP_CFG1_ADDR, pop_cfg1.ul32);

    pop_start.ul32 = 0x1;
    acodec_hal_write_reg(ACODEC_POP_START_ADDR, pop_start.ul32);

    osal_msleep(wait_ms); /* 等待VREF上电完成，此时已在内核线程中，需要让出cpu资源进行调度 */

    /* Hi3519DV500 为了避免芯片失效，先将bit13 LDO下电，等pop产生后，再将LDO上电，Hi3516CV610延用 */
    acodec_anareg0.ul32 = 0x1C1C2000;
    acodec_hal_write_reg(ACODEC_ANA_REG0_ADDR, acodec_anareg0.ul32);
}

static int acodec_power_up_thread(void *data)
{
    acodec_ana_reg0 acodec_anareg0;
    acodec_ana_reg1 acodec_anareg1;
    acodec_ana_reg2 acodec_anareg2;
    acodec_ana_reg3 acodec_anareg3;

    ot_unused(data);

    acodec_set_power_state(ACODEC_STARTING);

    aocdec_set_default_value();

    if (acodec_get_init_mode() == ACODEC_INIT_NICE) {
        /* 软件上电POP音抑制流程 */
        acodec_software_init(&acodec_anareg0, &acodec_anareg1, &acodec_anareg2, &acodec_anareg3);
    } else {
        /* 硬件上电POP音抑制流程 */
        acodec_hardware_init();
    }

    /* 模拟通路已经准备好，配置正常工作值 */
    acodec_inner_soft_reset();

    acodec_set_power_state(ACODEC_POWER_UP);

    return OSAL_SUCCESS;
}

static int acodec_device_init(void)
{
    td_void *acodec_base_tmp = TD_NULL;

    g_acodec_reg_by_dts = TD_TRUE;

    acodec_base_tmp = aiao_get_acodec_base();
    if (acodec_base_tmp == TD_NULL) {
        g_acodec_base_inner = osal_ioremap(ACODEC_REGS_BASE, ACODEC_MAX_REG_SIZE);
        if (g_acodec_base_inner == TD_NULL) {
            aio_err_trace("ioremap acodec regs failed.\n");
            return -1;
        }
        g_acodec_reg_by_dts = TD_FALSE;
    } else {
        g_acodec_base_inner = acodec_base_tmp;
    }

    /* 创建内核线程用于上电防POP处理，会自动退出，无须主动停止，但需要调用销毁接口进行内存释放 */
    g_power_up_td = osal_kthread_create(acodec_power_up_thread, TD_NULL, "acodec_power_up", 0);
    if (g_power_up_td == TD_NULL) {
        if (g_acodec_reg_by_dts == TD_FALSE) {
            osal_iounmap(g_acodec_base_inner, ACODEC_MAX_REG_SIZE);
            g_acodec_base_inner = TD_NULL;
        }
        aio_emerg_trace("create power on thread failed!\n");
        return -1;
    }

    return 0;
}

static void acodec_power_down(void)
{
    acodec_inner_soft_reset();

    if (acodec_is_init_fast() != TD_TRUE) {
        osal_msleep(50); /* sleep 50 ms. */
    }

    /* 下电POP音抑制流程 */
    acodec_exit_step_1_5();
    acodec_exit_step_6_10();

    /* 11.恢复寄存器初始值 */
    aocdec_set_default_value();

    acodec_set_power_state(ACODEC_POWER_DOWN);
}

static int acodec_device_exit(void)
{
    td_s32 cnt = acodec_get_vref_wait_time() + acodec_get_pop_rst_wait_time() + acodec_get_pd_lineout_wait_time() + 1;

    osal_unregister_reboot_notifier(&g_acodec_reboot_notifier);

    while (g_acodec_power_flag == ACODEC_STARTING && cnt > 0) {
        /* 在加载ko后快速卸载ko的场景，需要等待内核线程执行完成，另外通过控制循环次数以避免死循环。 */
        cnt--;
        osal_msleep(1);
    }

    if (g_power_up_td != TD_NULL) {
        /* 此时线程已结束，无须主动停止 */
        osal_kthread_destroy(g_power_up_td, 0);
        g_power_up_td = TD_NULL;
    }

    acodec_power_down();

    if (g_acodec_base_inner != TD_NULL) {
        if (g_acodec_reg_by_dts == TD_FALSE) {
            osal_iounmap(g_acodec_base_inner, ACODEC_MAX_REG_SIZE);
            g_acodec_base_inner = TD_NULL;
        }
    }

    return 0;
}

static osal_fileops g_acodec_fops = {
    .open = acodec_open,
    .release = acodec_close,
    .cmd_list = g_acodec_ioctl_cmd_list,
    .cmd_cnt = sizeof(g_acodec_ioctl_cmd_list) / sizeof(g_acodec_ioctl_cmd_list[0]),
};

static td_s32 acodec_register_dev(td_void)
{
    td_s32 ret;
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_proc_entry *sub_proc = TD_NULL;

    /* create proc interface */
    sub_proc = osal_create_proc_entry(PROC_ENTRY_ACODEC, TD_NULL);
    if (sub_proc == TD_NULL) {
        aio_err_trace("create acodec proc failed!\n");
        return TD_FAILURE;
    }

    sub_proc->read = acodec_proc_show;
#endif

    g_acodec_dev = osal_dev_create(UMAP_DEVNAME_ACODEC_BASE);
    if (g_acodec_dev == TD_NULL) {
        aio_err_trace("create dev failed!\n");
        goto proc_exit;
    }

    g_acodec_dev->minor = UMAP_ACODEC_MINOR_BASE;
    g_acodec_dev->fops = &g_acodec_fops;

    ret = osal_dev_register(g_acodec_dev);
    if (ret != TD_SUCCESS) {
        aio_err_trace("register dev failed!\n");
        goto dev_exit;
    }

    if (cmpi_register_module(&g_acodec_module)) {
        aio_err_trace("register mod failed!\n");
        goto dev_unreg;
    }

    return TD_SUCCESS;

dev_unreg:
    osal_dev_unregister(g_acodec_dev);

dev_exit:
    osal_dev_destroy(g_acodec_dev);
    g_acodec_dev = TD_NULL;

proc_exit:
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(PROC_ENTRY_ACODEC, TD_NULL);
#endif

    return TD_FAILURE;
}

static td_void acodec_unregister_dev(td_void)
{
    cmpi_unregister_module(OT_ID_ACODEC);

    if (g_acodec_dev != TD_NULL) {
        osal_dev_unregister(g_acodec_dev);
        osal_dev_destroy(g_acodec_dev);
        g_acodec_dev = TD_NULL;
    }

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(PROC_ENTRY_ACODEC, TD_NULL);
#endif
}

static td_s32 acodec_clk_init(td_void)
{
    ot_mpp_chn mpp_chn = {0};
    td_bool reset_flag = TD_FALSE;
    td_bool clk_en = TD_TRUE;

    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_drv_ioctrl() == TD_FALSE)) {
        aio_err_trace("sys mod may not be loaded!\n");
        return TD_FAILURE;
    }

    call_sys_drv_ioctrl(&mpp_chn, SYS_ACODEC_APB_CLK_EN, &clk_en);
    call_sys_drv_ioctrl(&mpp_chn, SYS_ACODEC_RESET_SEL, &reset_flag);

    return TD_SUCCESS;
}

static td_void acodec_clk_deinit(td_void)
{
    ot_mpp_chn mpp_chn = {0};
    td_bool reset = TD_TRUE;
    td_bool clk_en = TD_FALSE;

    /* 逻辑暂时有bug，不支持复位操作 */
    if ((ckfn_sys_entry() == TD_TRUE) && (ckfn_sys_drv_ioctrl() == TD_TRUE)) {
        call_sys_drv_ioctrl(&mpp_chn, SYS_ACODEC_RESET_SEL, &reset);
        call_sys_drv_ioctrl(&mpp_chn, SYS_ACODEC_APB_CLK_EN, &clk_en);
    }
}

int acodec_init(void)
{
    if (acodec_register_dev() != TD_SUCCESS) {
        return TD_FAILURE;
    }

    if (acodec_clk_init() != TD_SUCCESS) {
        acodec_unregister_dev();
        return TD_FAILURE;
    }

    if (acodec_device_init() < 0) {
        acodec_unregister_dev();
        aio_err_trace("init acodec failed, deregister it!\n");
        return TD_FAILURE;
    }

    /* 注册reboot通知处理 */
    osal_register_reboot_notifier(&g_acodec_reboot_notifier);
    osal_printk("load acodec.ko ....OK!\n");

    return TD_SUCCESS;
}

void acodec_exit(void)
{
    if (acodec_device_exit() < 0) {
        aio_err_trace("deinit acodec failed!\n");
    }

    acodec_clk_deinit();

    acodec_unregister_dev();

    osal_printk("unload acodec.ko ....OK!\n");
}

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
static td_s32 acodec_resume(unsigned int cmd, void *arg, void *private_data)
{
    td_u32 init_mode = TD_NULL;
    acodec_power_state status;

    ot_unused(cmd);
    acodec_check_null_ptr_return(arg);
    ot_unused(private_data);

    status = acodec_get_power_state();
    if (status != ACODEC_POWER_DOWN) {
        aio_err_trace("Current status is %d, not powered off.\n", status);
        return TD_FAILURE;
    }

    if (acodec_clk_init() != TD_SUCCESS) {
        return TD_FAILURE;
    }

    init_mode = *(td_u32 *)arg;
    acodec_set_init_mode(init_mode);
    (td_void)acodec_power_up_thread(TD_NULL);

    return TD_SUCCESS;
}

static td_s32 acodec_suspend(unsigned int cmd, void *arg, void *private_data)
{
    acodec_power_state status;

    ot_unused(cmd);
    ot_unused(arg);
    ot_unused(private_data);

    status = acodec_get_power_state();
    if (status != ACODEC_POWER_UP) {
        aio_err_trace("Current status is %d, not powered on.\n", status);
        return TD_FAILURE;
    }

    acodec_power_down();

    acodec_clk_deinit();

    return TD_SUCCESS;
}
#else
static td_s32 acodec_resume(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    ot_unused(arg);
    ot_unused(private_data);

    aio_err_trace("not support acodec resume!\n");
    return TD_FAILURE;
}

static td_s32 acodec_suspend(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    ot_unused(arg);
    ot_unused(private_data);

    aio_err_trace("not support acodec suspend!\n");
    return TD_FAILURE;
}
#endif
