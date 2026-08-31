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

#include "aiao_hal.h"

#include "sys_ext.h"
#include "mkp_aio.h"

#include "aiao_reg.h"

/*
 * (1) CRG分配
 * 对于I2S，RX0和TX0复用CRG8；
 * 对于内置ACODEC，RX0和TX0复用CRG9；
 * (2) sd分配
 * 对于I2S，RX0使用rx0_sd，TX0使用tx0_sd；
 * 对于内置ACODEC，RX0使用rx0_sd，TX0使用tx1_sd；
 */
typedef union {
    struct {
        unsigned int pad_tx_en : 1;          /* [0] */
        unsigned int audio_rx_bclk_sel : 1;  /* [1] */
        unsigned int rx_sd_sel : 1;          /* [2] */
        unsigned int audio_mclk_sel : 1;     /* [3] */
        unsigned int codec_tx_sel : 1;       /* [4] */
        unsigned int reserved0 : 5;          /* [9..5] */
        unsigned int i2s1_tx_sd0_sel : 2;    /* [11..10] */
        unsigned int i2s1_tx_sd1_sel : 2;    /* [13..12] */
        unsigned int i2s1_tx_sd2_sel : 2;    /* [15..14] */
        unsigned int i2s1_tx_sd3_sel : 2;    /* [17..16] */
        unsigned int i2s1_tx_sd_src_sel : 4; /* [21..18] */
        unsigned int crg9_mode_sel : 1;      /* [22] */
        unsigned int reserved1 : 9;          /* [31..23] */
    } bits;
    unsigned int ul32;
} u_aiao_mux_sel;

#ifndef OT_FPGA
static td_void clk_select_base(aiao_clk_info *audio_clk_info)
{
    audio_clk_info->mclk_div_48k_256fs = AIO_MCLK_48K_256FS_2376M;
    audio_clk_info->mclk_div_44p1k_256fs = AIO_MCLK_44P1K_256FS_2376M;
    audio_clk_info->mclk_div_32k_256fs = AIO_MCLK_32K_256FS_2376M;

    audio_clk_info->mclk_div_48k_320fs = AIO_MCLK_48K_320FS_2376M;
    audio_clk_info->mclk_div_44p1k_320fs = AIO_MCLK_44P1K_320FS_2376M;
    audio_clk_info->mclk_div_32k_320fs = AIO_MCLK_32K_320FS_2376M;

    audio_clk_info->mclk_div_96k_256fs = AIO_MCLK_96K_256FS_2376M;
    audio_clk_info->mclk_div_88p2k_256fs = AIO_MCLK_88P2K_256FS_2376M;
    audio_clk_info->mclk_div_64k_256fs = AIO_MCLK_64K_256FS_2376M;

    audio_clk_info->mclk_div_192k_256fs = AIO_MCLK_192K_256FS_2376M;
    audio_clk_info->mclk_div_176p4k_256fs = AIO_MCLK_176P4K_256FS_2376M;
    audio_clk_info->mclk_div_128k_256fs = AIO_MCLK_128K_256FS_2376M;
}

static td_void clk_select_spare(aiao_clk_info *audio_clk_info)
{
    audio_clk_info->mclk_div_48k_256fs = AIO_MCLK_48K_256FS_1900M;
    audio_clk_info->mclk_div_44p1k_256fs = AIO_MCLK_44P1K_256FS_1900M;
    audio_clk_info->mclk_div_32k_256fs = AIO_MCLK_32K_256FS_1900M;

    audio_clk_info->mclk_div_48k_320fs = AIO_MCLK_48K_320FS_1900M;
    audio_clk_info->mclk_div_44p1k_320fs = AIO_MCLK_44P1K_320FS_1900M;
    audio_clk_info->mclk_div_32k_320fs = AIO_MCLK_32K_320FS_1900M;

    audio_clk_info->mclk_div_96k_256fs = AIO_MCLK_96K_256FS_1900M;
    audio_clk_info->mclk_div_88p2k_256fs = AIO_MCLK_88P2K_256FS_1900M;
    audio_clk_info->mclk_div_64k_256fs = AIO_MCLK_64K_256FS_1900M;

    audio_clk_info->mclk_div_192k_256fs = AIO_MCLK_192K_256FS_1900M;
    audio_clk_info->mclk_div_176p4k_256fs = AIO_MCLK_176P4K_256FS_1900M;
    audio_clk_info->mclk_div_128k_256fs = AIO_MCLK_128K_256FS_1900M;
}
#endif

td_s32 aiao_hal_set_clk_sel_private(ot_audio_clk_select clk_sel, aiao_clk_info *audio_clk_info)
{
#ifndef OT_FPGA
    td_u32 pll_sel = 0;
    ot_mpp_chn mpp_chn = {0};
    mpp_chn.mod_id = OT_ID_AIO;
    mpp_chn.dev_id = 0;

    switch (clk_sel) {
        case OT_AUDIO_CLK_SELECT_BASE:
            /* crg 时钟频率选择(选择2376M) */
            clk_select_base(audio_clk_info);
            pll_sel = 0x0;
            break;
        case OT_AUDIO_CLK_SELECT_SPARE:
            /* crg 时钟频率选择(选择1900M) */
            clk_select_spare(audio_clk_info);
            pll_sel = 0x1;
            break;
        default:
            return OT_ERR_AIO_ILLEGAL_PARAM;
    }

    audio_clk_info->clk_select = clk_sel;

    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_drv_ioctrl() == TD_FALSE)) {
        aio_err_trace("sys mod may not be loaded!\n");
        return OT_ERR_AIO_NOT_READY;
    }

    if (call_sys_drv_ioctrl(&mpp_chn, SYS_SET_AIO_CLK_SEL, &pll_sel) != TD_SUCCESS) {
        aio_err_trace("set aio clk failed.\n");
        return OT_ERR_AIO_NOT_PERM;
    }
#else
    ot_unused(clk_sel);
    ot_unused(audio_clk_info);
#endif

    return TD_SUCCESS;
}

td_u32 aiao_hal_get_pll_freq_private(ot_audio_clk_select clk_select)
{
    if (clk_select == OT_AUDIO_CLK_SELECT_BASE) {
        return AIO_PLL_2376M;
    } else {
        return AIO_PLL_1900M;
    }
}

td_s32 aiao_hal_set_mod_param_private(const ot_audio_mod_param *aio_mod_param)
{
    /* HI3516CV610音频源头时钟有2个PLL */
    ot_unused(aio_mod_param);
    return TD_SUCCESS;
}

td_bool aiao_hal_check_crg_support_private(td_u32 crg_id)
{
    td_u32 i;
    const td_u32 crg_support[] = {AIO_CRG_ID_0, AIO_CRG_ID_8, AIO_CRG_ID_9};

    for (i = 0; i < sizeof(crg_support) / sizeof(td_u32); i++) {
        if (crg_id == crg_support[i]) {
            return TD_TRUE;
        }
    }

    return TD_FALSE;
}

td_s32 aip_get_bclk_id_private(ot_audio_dev dev_id, const ot_aio_attr *attr)
{
    ot_unused(dev_id);

    /* 只有AIP0，因此只考虑一种情况。 */
    if (attr->i2s_type == OT_AIO_I2STYPE_EXTERN) {
        return AIO_CRG_ID_8; /* I2S的RX和TX共用crg8 */
    } else {
        return AIO_CRG_ID_9; /* ADC和DAC共用crg9 */
    }
}

td_s32 aop_get_bclk_id_private(ot_audio_dev dev_id, const ot_aio_attr *attr)
{
    ot_unused(dev_id);

    /* 只有AOP0，因此只考虑一种情况。 */
    if (attr->i2s_type == OT_AIO_I2STYPE_EXTERN) {
        return AIO_CRG_ID_8; /* I2S的RX和TX共用crg8 */
    } else {
        return AIO_CRG_ID_9; /* ADC和DAC共用crg9 */
    }
}

td_bool check_aip_share_aop_clk_private(ot_audio_dev dev_id)
{
    /* HI3516CV610的AIP0不需要AI与AO默认共时钟 */
    ot_unused(dev_id);
    return TD_FALSE;
}

td_s32 aip_set_mask_private(ot_audio_dev dev_id, const ot_aio_attr *attr, td_u8 *reg_base)
{
    /* i2s_mux放在AIAO寄存器中 */
    u_aiao_mux_sel i2s_mux;
    i2s_mux.ul32 = *(volatile td_u32 *)(reg_base + (td_u32)(AUDIO_AIO_I2S_MUX_REG));

    if (dev_id == AIO_CHN_ID_0) {
        if (attr->i2s_type == OT_AIO_I2STYPE_EXTERN) {
            i2s_mux.bits.rx_sd_sel = 0x0; /* RX数据来源于I2S管脚 */
            i2s_mux.bits.pad_tx_en = 0x1; /* 数据选择tx0_sd，时钟选择crg8 */
        } else if (attr->i2s_type == OT_AIO_I2STYPE_INNERCODEC) {
            i2s_mux.bits.rx_sd_sel = 0x1; /* RX数据来源于内置codec */
            i2s_mux.bits.audio_rx_bclk_sel = 0x1; /* RX选择CRG8/CRG9 */
            i2s_mux.bits.codec_tx_sel = 0x1; /* DAC数据选择tx1_sd，时钟选择crg9 */
            i2s_mux.bits.audio_mclk_sel = 0x1; /* MCLK选择TX时钟 */
            i2s_mux.bits.crg9_mode_sel = 0x0; /* FSCLK选择I2S模式 */
        }
    }

    *(volatile td_u32 *)(reg_base + (td_u32)(AUDIO_AIO_I2S_MUX_REG)) = i2s_mux.ul32;

    return TD_SUCCESS;
}

td_s32 check_ai_attr_private(td_u32 dev_id, const ot_aio_attr *attr)
{
    /* 检查I2STYPE. */
    switch (dev_id) {
        case AIO_CHN_ID_0:
            if ((attr->i2s_type != OT_AIO_I2STYPE_INNERCODEC) &&
                (attr->i2s_type != OT_AIO_I2STYPE_EXTERN)) {
                aio_err_trace("ai_dev(0) only support i2s_type: INNERCODEC & EXTERN !\n");
                return OT_ERR_AI_ILLEGAL_PARAM;
            }
            break;
        default:
            aio_err_trace("unsupported ai_dev(%d)!\n", dev_id);
            return OT_ERR_AI_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

td_s32 aop_set_mask_private(ot_audio_dev dev_id, const ot_aio_attr *attr, td_u8 *reg_base)
{
    /* i2s_mux放在AIAO寄存器中 */
    u_aiao_mux_sel i2s_mux;
    i2s_mux.ul32 = *(volatile td_u32 *)(reg_base + (td_u32)(AUDIO_AIO_I2S_MUX_REG));

    if (dev_id == AIO_CHN_ID_0) {
        if (attr->i2s_type == OT_AIO_I2STYPE_EXTERN) {
            i2s_mux.bits.pad_tx_en = 0x1; /* 数据选择tx0_sd，时钟选择crg8 */
        } else if (attr->i2s_type == OT_AIO_I2STYPE_INNERCODEC) {
            i2s_mux.bits.codec_tx_sel = 0x1; /* DAC数据选择tx1_sd，时钟选择crg9 */
            i2s_mux.bits.audio_mclk_sel = 0x1; /* MCLK选择TX时钟 */
            i2s_mux.bits.crg9_mode_sel = 0x0; /* FSCLK选择I2S模式 */

            i2s_mux.bits.i2s1_tx_sd_src_sel = 0x0; /* tx1_sd的数据源是TX0 */
            i2s_mux.bits.i2s1_tx_sd0_sel = 0x0;
            i2s_mux.bits.i2s1_tx_sd1_sel = 0x1;
            i2s_mux.bits.i2s1_tx_sd2_sel = 0x2;
            i2s_mux.bits.i2s1_tx_sd3_sel = 0x3;
        }
    }

    *(volatile td_u32 *)(reg_base + (td_u32)(AUDIO_AIO_I2S_MUX_REG)) = i2s_mux.ul32;

    return TD_SUCCESS;
}

td_s32 check_ao_attr_private(td_u32 dev_id, const ot_aio_attr *attr)
{
    /* 检查I2STYPE. */
    switch (dev_id) {
        case AIO_CHN_ID_0:
            if ((attr->i2s_type != OT_AIO_I2STYPE_INNERCODEC) &&
                (attr->i2s_type != OT_AIO_I2STYPE_EXTERN)) {
                aio_err_trace("ao_dev(0) only support i2s_type: EXTERN & INNERCODEC!\n");
                return OT_ERR_AO_ILLEGAL_PARAM;
            }
            break;
        default:
            return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* 音频输出，I2S模式支持16/24/32bit，PCM模式支持8/16bit，但SD3403V100限制只支持16/24bit */
    if ((attr->bit_width != OT_AUDIO_BIT_WIDTH_16) && (attr->bit_width != OT_AUDIO_BIT_WIDTH_24)) {
        aio_err_trace("invalid bit_width(%d).\n", attr->bit_width);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

td_u8 aip_get_rx_sd_private(ot_audio_dev dev_id, const ot_aio_attr *attr)
{
    ot_unused(dev_id);
    /* 只有AIP0，因此只考虑一个PORT通道。 */
    return RX_SD_ID_0;
}

td_u8 aop_get_tx_sd_private(ot_audio_dev dev_id, const ot_aio_attr *attr)
{
    ot_unused(dev_id);
    /* 只有AOP0，因此只考虑一个PORT通道。 */
    if (attr->i2s_type == OT_AIO_I2STYPE_INNERCODEC) {
        return TX_SD_ID_1;
    } else {
        return TX_SD_ID_0;
    }
}

/* ACODEC增益相关寄存器为0x17c40000，bit[21]、[29]分别为ADC左、右BOOST，bit[20:16]、[28:24]分别为ADC左、右GAIN，步长为3 */
td_s32 aip_hal_set_acodec_gain_private(td_s32 acodec_gain, td_u8 *acodec_reg_base)
{
    td_u32 pga, boost;
    td_u32 reg_value;
    volatile td_u32 *pga_reg = (volatile td_u32 *)(acodec_reg_base + AUDIO_CODEC_PGA_REG);
    volatile td_u32 *boost_reg = (volatile td_u32 *)(acodec_reg_base + AUDIO_CODEC_BOOST_REG);

    /* 分配pga, boost寄存器对应的值，优先使用PGA，因为底噪更低 */
    if ((acodec_gain >= 0) && (acodec_gain <= AUDIO_CODEC_PGA_MAX)) {
        pga = acodec_gain / AUDIO_CODEC_PGA_STEP;
        boost = 0x0;
    } else if ((acodec_gain > AUDIO_CODEC_PGA_MAX) && (acodec_gain <= (AUDIO_CODEC_PGA_MAX + AUDIO_CODEC_BOOST_STEP))) {
        pga = (acodec_gain - AUDIO_CODEC_BOOST_STEP) / AUDIO_CODEC_PGA_STEP;
        boost = 0x1;
    } else {
        aio_err_trace("invalid input gain(%d), range is [0,%d]!\n", acodec_gain,
            AUDIO_CODEC_PGA_MAX + AUDIO_CODEC_BOOST_STEP);
        return OT_ERR_AIO_ILLEGAL_PARAM;
    }

    /* 更新pga的寄存器值，其余bit不变 */
    reg_value = (*pga_reg) & 0x0707ffff;
    *pga_reg = reg_value | (pga << 19) | (pga << 27); /* 19,27: pga offset */

    /* 更新boost的寄存器值，其余bit不变 */
    reg_value = (*boost_reg) & 0xfffcffff;
    *boost_reg = reg_value | (boost << 16) | (boost << 17); /* 16,17: boost offset */

    return TD_SUCCESS;
}

td_s32 aip_hal_get_acodec_gain_private(td_s32 *acodec_gain, const td_u8 *acodec_reg_base)
{
    td_u32 reg_value;
    volatile td_u32 *pga_reg = (volatile td_u32 *)(acodec_reg_base + AUDIO_CODEC_PGA_REG);
    volatile td_u32 *boost_reg = (volatile td_u32 *)(acodec_reg_base + AUDIO_CODEC_BOOST_REG);
    td_u32 cur_gain = 0;

    osal_udelay(100); /* 100: delay */

    /* boost */
    reg_value = *boost_reg;
    if (reg_value & 0x00020000) {
        cur_gain += AUDIO_CODEC_BOOST_STEP;
    }

    /* pga */
    reg_value = *pga_reg;
    cur_gain += ((reg_value & 0x00f80000) >> 19) * AUDIO_CODEC_PGA_STEP; /* 19: left gain offset */

    *acodec_gain = cur_gain;

    return TD_SUCCESS;
}

td_void aiao_module_init_private(td_u8 *aio_reg_base)
{
#ifndef OT_FPGA
    u_vhb_outstanding outstanding;
    u_i2s_crg_cfg0 i2s_crg_cfg0;
#endif

#ifndef OT_FPGA
    outstanding.u32 = *(volatile td_u32 *)(aio_reg_base + (td_u32)AIAO_OUTSTANDING_REG);
    outstanding.bits.vhb_outst_num = 0x7; /* 逻辑同事确认读写outstanding为8，配置值为0x7 */
    *(volatile td_u32 *)(aio_reg_base + (td_u32)(AIAO_OUTSTANDING_REG)) = outstanding.u32;

    /* 配置默认mclk为48k，低功耗需要，同时防止输出高频MCLK */
    i2s_crg_cfg0.bits.aiao_mclk_div = AIO_MCLK_48K_256FS_2376M;
    i2s_crg_cfg0.bits.reserved_0 = 0;
    *(volatile td_u32 *)(aio_reg_base + (td_u32)(aio_i2s_reg_cfg0(AIO_CRG_ID_0))) = i2s_crg_cfg0.u32;
    *(volatile td_u32 *)(aio_reg_base + (td_u32)(aio_i2s_reg_cfg0(AIO_CRG_ID_1))) = i2s_crg_cfg0.u32;
    *(volatile td_u32 *)(aio_reg_base + (td_u32)(aio_i2s_reg_cfg0(AIO_CRG_ID_8))) = i2s_crg_cfg0.u32;
    *(volatile td_u32 *)(aio_reg_base + (td_u32)(aio_i2s_reg_cfg0(AIO_CRG_ID_9))) = i2s_crg_cfg0.u32;
#endif
}

td_s32 aiao_hal_get_vendor_id_private(td_u32 *vendor_id)
{
    td_phys_addr_t reg_sys_base_addr;

    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_get_sys_base_addr() == TD_FALSE)) {
        aio_err_trace("sys mod may not be loaded!\n");
        return OT_ERR_AIO_NOT_READY;
    }

    reg_sys_base_addr = call_sys_get_sys_base_addr();

    *vendor_id = (td_u32)(*(volatile td_u32 *)((td_uintptr_t)reg_sys_base_addr + SYS_CTRL_VENDOR_ID_REG));

    return TD_SUCCESS;
}
