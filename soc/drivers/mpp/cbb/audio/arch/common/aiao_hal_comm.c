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

#include "ot_osal.h"
#include "securec.h"

#include "ot_common.h"
#include "ot_common_aio.h"
#include "ot_debug.h"
#include "ot_board.h"
#include "dev_ext.h"
#include "mod_ext.h"
#include "sys_ext.h"
#include "proc_ext.h"
#include "ai_ext.h"
#include "mkp_aio.h"


#include "aiao_hal.h"
#include "aiao_reg.h"
#include "aiao_ext.h"
#include "ab_ext.h"
#include "acodec_ext.h"
#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
#include "dmic_hal.h"
#endif
#include "aiao_hal_comm.h"

#define AIO_STATE_STARTED 0
#define AIO_STATE_STOPING 1
#define AIO_STATE_STOPED  2
#define AOP_MAX_VOLUME    6
#define AOP_MIN_VOLUME    (-121)

static void *g_reg_acodec_base = TD_NULL;
static void *g_acodec_base = TD_NULL;

static td_bool g_soft_differential = TD_FALSE;

static osal_semaphore g_sem_for_aio_ctx;

static aio_ctx g_aio_ctx;
static aio_state g_aio_state[OT_AIO_MAX_NUM];

/*
 * 对于AI与AO共时钟的场景:
 * 1.AI中配置AO时钟，解决重复只起ai--aenc通路的时候，没有声音的问题。
 * 2.需要起AO clk，因acodec共用ao时钟。
 * 3.AI与AO通道数不一样时需要更新AO的时钟配置。
 */
static aio_crg_state g_i2s_crg_state[AIO_CRG_NUM] = {0};

static td_u32 g_aio_cur_state = AIO_STATE_STOPED;
static osal_atomic g_aio_user_ref = { 0 };

static td_void *g_aio_base = TD_NULL;
static td_u32 g_aiao_irq = AIO_IRQ_NR;

#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
td_void *g_dmic_base = TD_NULL;
static td_bool g_dmic_reg_by_dts = TD_TRUE;
#endif

static td_bool g_aiao_reg_by_dts = TD_TRUE;
static td_bool g_acodec_reg_by_dts = TD_TRUE;

static td_u32 g_ai_interrupt_raw[OT_AI_DEV_MAX_NUM] = { 0 };
static td_u32 g_ao_interrupt_raw[OT_AO_DEV_MAX_NUM] = { 0 };
static td_u32 g_ai_enable_status[OT_AI_DEV_MAX_NUM] = { 0 };  /* 0:disable; 1:enable */
static td_u32 g_ao_enable_status[OT_AO_DEV_MAX_NUM] = { 0 };

/*
 * FPGA版本不支持配置mclk分频系数，一般固定接死mclk=12.288MHz。
 * 为了保证代码架构一致，FPGA版本也按786.432MHz进行配置。
 */
static aiao_clk_info g_aio_clk_info = {
    .clk_select = OT_AUDIO_CLK_SELECT_BASE,

    .mclk_div_48k_256fs = AIO_MCLK_48K_256FS_786M,
    .mclk_div_44p1k_256fs = AIO_MCLK_44P1K_256FS_786M,
    .mclk_div_32k_256fs = AIO_MCLK_32K_256FS_786M,

    .mclk_div_48k_320fs = AIO_MCLK_48K_320FS_786M,
    .mclk_div_44p1k_320fs = AIO_MCLK_44P1K_320FS_786M,
    .mclk_div_32k_320fs = AIO_MCLK_32K_320FS_786M,

    .mclk_div_96k_256fs = AIO_MCLK_96K_256FS_786M,
    .mclk_div_88p2k_256fs = AIO_MCLK_88P2K_256FS_786M,
    .mclk_div_64k_256fs = AIO_MCLK_64K_256FS_786M,

    .mclk_div_192k_256fs = AIO_MCLK_192K_256FS_786M,
    .mclk_div_176p4k_256fs = AIO_MCLK_176P4K_256FS_786M,
    .mclk_div_128k_256fs = AIO_MCLK_128K_256FS_786M,
};

#define AI_CHN_CNT_20 20

#ifndef SYS_AIO_SAMPLE_CLK320
#define SYS_AIO_SAMPLE_CLK320 0x06
#endif

#ifndef SYS_AIO_SAMPLE_CLK384
#define SYS_AIO_SAMPLE_CLK384 0x07
#endif

td_void aiao_set_aio_base(td_void *aio_base)
{
    if (aio_base == TD_NULL) {
        aio_err_trace("aio_base is null.\n");
        return;
    }
    g_aio_base = aio_base;
}

td_void *aiao_get_aio_base(td_void)
{
    return g_aio_base;
}

#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
td_void aiao_set_dmic_base(td_void *dmic_base)
{
    if (dmic_base == TD_NULL) {
        aio_err_trace("dmic_base is null.\n");
        return;
    }
    g_dmic_base = dmic_base;
}

td_void *aiao_get_dmic_base(td_void)
{
    return g_dmic_base;
}
#endif

td_void aiao_set_acodec_base(td_void *acodec_base)
{
    if (acodec_base == TD_NULL) {
        aio_err_trace("acodec_base is null.\n");
        return;
    }
    g_acodec_base = acodec_base;
}

td_void *aiao_get_acodec_base(td_void)
{
    return g_acodec_base;
}

td_void aiao_set_reg_acodec_base(td_void *reg_acodec_base)
{
    if (reg_acodec_base == TD_NULL) {
        aio_err_trace("acodec_base is null.\n");
        return;
    }
    g_reg_acodec_base = reg_acodec_base;
}

td_void aiao_set_aiao_irq(td_u32 aiao_irq)
{
    g_aiao_irq = aiao_irq;
}

static td_s32 aiao_reg_addr_init(td_void)
{
    g_aiao_reg_by_dts = TD_TRUE;
    if (g_aio_base == TD_NULL) {
        g_aio_base = osal_ioremap(AIAO_REG_ADDR, AIAO_REG_SIZE);
        if (g_aio_base == TD_NULL) {
            aio_err_trace("aiao ioremap failed.\n");
            return TD_FAILURE;
        }
        g_aiao_reg_by_dts = TD_FALSE;
    }

#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
    g_dmic_reg_by_dts = TD_TRUE;
    if (g_dmic_base == TD_NULL) {
        g_dmic_base = osal_ioremap(DMIC_REG_ADDR, DMIC_REG_SIZE);
        if (g_dmic_base == TD_NULL) {
            aio_err_trace("dmic ioremap failed.\n");
            return TD_FAILURE;
        }
        g_dmic_reg_by_dts = TD_FALSE;
    }
#endif

    g_acodec_reg_by_dts = TD_TRUE;
    if (g_reg_acodec_base == TD_NULL) {
        g_reg_acodec_base = osal_ioremap(ACODEC_REG_ADDR, ACODEC_REG_SIZE);
        if (g_reg_acodec_base == TD_NULL) {
            aio_err_trace("acodec ioremap failed.\n");
            return TD_FAILURE;
        }
        g_acodec_reg_by_dts = TD_FALSE;
    }
    return TD_SUCCESS;
}

static td_void aiao_reg_addr_deinit(td_void)
{
    if (g_aio_base != TD_NULL) {
        if (g_aiao_reg_by_dts == TD_FALSE) {
            osal_iounmap(g_aio_base, AIAO_REG_SIZE);
            g_aio_base = TD_NULL;
        }
    }

#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
    if (g_dmic_base != TD_NULL) {
        if (g_dmic_reg_by_dts == TD_FALSE) {
            osal_iounmap(g_dmic_base, DMIC_REG_SIZE);
            g_dmic_base = TD_NULL;
        }
    }
#endif

    if (g_reg_acodec_base != TD_NULL) {
        if (g_acodec_reg_by_dts == TD_FALSE) {
            osal_iounmap(g_reg_acodec_base, ACODEC_REG_SIZE);
            g_reg_acodec_base = TD_NULL;
        }
    }
}

static inline td_u8 *aiao_hal_get_i2s_mux_reg(i2s_mux_type type)
{
    if (type == I2S_MUX_ACODEC) {
        return (td_u8 *)g_reg_acodec_base;
    } else if (type == I2S_MUX_AIAO) {
        return (td_u8 *)g_aio_base;
    } else {
        return TD_NULL;
    }
}

td_u32 aiao_hal_read_reg(td_u32 offset)
{
    if (g_aio_base == TD_NULL) {
        aio_err_trace("g_aio_base is null.\n");
        return 0x0;
    }
    return (*(volatile td_u32 *)((td_u8 *)g_aio_base + (td_u32)offset));
}

static td_void aiao_hal_write_reg(td_u32 offset, td_u32 value)
{
    if (g_aio_base == TD_NULL) {
        aio_err_trace("g_aio_base is null.\n");
        return;
    }
    *(volatile td_u32 *)((td_u8 *)(g_aio_base) + (td_u32)(offset)) = value;
}

/* 将物理基址映射为虚拟基址 */
static td_s32 aiao_hal_sys_init(td_void)
{
    return aiao_reg_addr_init();
}

static td_u32 aiao_hal_get_int_status(td_void)
{
    return aiao_hal_read_reg(AIAO_INT_STATUS_REG);
}

/* 解映射 */
static td_void aiao_hal_sys_deinit(td_void)
{
    aiao_reg_addr_deinit();
}

static td_void nodify_acodec_i2s_rate(ot_audio_sample_rate sample_rate)
{
#ifdef CONFIG_OT_ACODEC_SUPPORT
    if ((ckfn_acodec_entry() == TD_TRUE) && (ckfn_acodec_set_i2s_rate() == TD_TRUE)) {
        call_acodec_set_i2s_rate(sample_rate);
    }
#endif
}

static td_s32 aiao_crg_set(td_s32 crg_id, const ot_aio_attr *attr, td_u32 mclk_sel,
    td_u32 bclk_sel, td_u32 lr_clk_sel)
{
    u_i2s_crg_cfg0 i2s_crg_cfg0;
    u_i2s_crg_cfg1 i2s_crg_cfg1;

    aio_check_crg_return(crg_id);

    i2s_crg_cfg0.bits.aiao_mclk_div = mclk_sel;
    i2s_crg_cfg0.bits.reserved_0 = 0;
    aiao_hal_write_reg(aio_i2s_reg_cfg0(crg_id), i2s_crg_cfg0.u32);

    i2s_crg_cfg1.u32 = aiao_hal_read_reg(aio_i2s_reg_cfg1(crg_id));
    i2s_crg_cfg1.bits.aiao_bclk_div = bclk_sel;
    i2s_crg_cfg1.bits.aiao_fsclk_div = lr_clk_sel;

    if (aio_is_master_mode(attr->work_mode)) {
        i2s_crg_cfg1.bits.aiao_bclk_oen = 0; /* 输出 */
        i2s_crg_cfg1.bits.aiao_bclk_sel = 0; /* 内部产生,主模式 */
    } else if (aio_is_slave_mode(attr->work_mode)) {
        i2s_crg_cfg1.bits.aiao_bclk_oen = 1; /* 输入 */
        i2s_crg_cfg1.bits.aiao_bclk_sel = 1; /* 外部产生,从模式 */
    } else {
        aio_err_trace("invalid aio work_mode:%d\n", attr->work_mode);
        return OT_ERR_AIO_ILLEGAL_PARAM;
    }

    /* 如果CRG已使能，只需更新BCLK/WSCLK分频系数配置即可，否则会导致共用CRG的通道时钟门控被关闭 */
    if (g_i2s_crg_state[crg_id].enable != TD_TRUE) {
        i2s_crg_cfg1.bits.aiao_cken = 1;
        i2s_crg_cfg1.bits.aiao_srst_req = 0;
        i2s_crg_cfg1.bits.aiao_bclkin_pctrl = 0;
        i2s_crg_cfg1.bits.aiao_bclkout_pctrl = 0;
    }

    aiao_hal_write_reg(aio_i2s_reg_cfg1(crg_id), i2s_crg_cfg1.u32);

    return TD_SUCCESS;
}

static td_void aiao_crg_enable(td_s32 crg_id, const ot_aio_attr *attr)
{
    u_i2s_crg_cfg1 i2s_crg_cfg1;

    if (crg_id >= AIO_CRG_NUM || crg_id < 0) {
        aio_err_trace("crg_id %d is invalid!\n", crg_id);
        return;
    }

    /* 通知采样率时钟至acodec驱动，用于判断rctune是否正常 */
    if (attr->i2s_type == OT_AIO_I2STYPE_INNERCODEC) {
        nodify_acodec_i2s_rate(attr->sample_rate);
    }

    if (g_i2s_crg_state[crg_id].use_cnt > 0) {
        g_i2s_crg_state[crg_id].use_cnt++;
        return;
    }

    i2s_crg_cfg1.u32 = aiao_hal_read_reg(aio_i2s_reg_cfg1(crg_id));
    i2s_crg_cfg1.bits.aiao_srst_req = 0;
    i2s_crg_cfg1.bits.aiao_bclk_en = 1;
    i2s_crg_cfg1.bits.aiao_ws_en = 1;
    i2s_crg_cfg1.bits.aiao_cken = 1;
    aiao_hal_write_reg(aio_i2s_reg_cfg1(crg_id), i2s_crg_cfg1.u32);

    g_i2s_crg_state[crg_id].enable = TD_TRUE;
    g_i2s_crg_state[crg_id].use_cnt++;
}

static td_void aiao_crg_disable(td_s32 crg_id, const ot_aio_attr *attr)
{
    u_i2s_crg_cfg1 i2s_crg_cfg1;

    if (crg_id >= AIO_CRG_NUM || crg_id < 0) {
        aio_err_trace("crg_id %d is invalid!\n", crg_id);
        return;
    }

    g_i2s_crg_state[crg_id].use_cnt--;

    if (g_i2s_crg_state[crg_id].use_cnt > 0) {
        return;
    }

    /* 采样率时钟恢复至默认值0，通知到acodec驱动 */
    if (attr->i2s_type == OT_AIO_I2STYPE_INNERCODEC) {
        nodify_acodec_i2s_rate(0);
    }

    g_i2s_crg_state[crg_id].enable = TD_FALSE;
    g_i2s_crg_state[crg_id].use_cnt = 0;

    i2s_crg_cfg1.u32 = aiao_hal_read_reg(aio_i2s_reg_cfg1(crg_id));
    i2s_crg_cfg1.bits.aiao_bclk_en = 0;
    i2s_crg_cfg1.bits.aiao_ws_en = 0;
    i2s_crg_cfg1.bits.aiao_srst_req = 1;
    aiao_hal_write_reg(aio_i2s_reg_cfg1(crg_id), i2s_crg_cfg1.u32);
}

static td_void aiao_crg_reset(td_s32 crg_id)
{
    u_i2s_crg_cfg1 i2s_crg_cfg1;

    i2s_crg_cfg1.u32 = aiao_hal_read_reg(aio_i2s_reg_cfg1(crg_id));
    i2s_crg_cfg1.bits.aiao_srst_req = 1;
    i2s_crg_cfg1.bits.aiao_cken = 0;
    aiao_hal_write_reg(aio_i2s_reg_cfg1(crg_id), i2s_crg_cfg1.u32);

    osal_msleep(10); /* 10: 延时时间 */

    i2s_crg_cfg1.u32 = aiao_hal_read_reg(aio_i2s_reg_cfg1(crg_id));
    i2s_crg_cfg1.bits.aiao_cken = 1;
    i2s_crg_cfg1.bits.aiao_srst_req = 0;
    aiao_hal_write_reg(aio_i2s_reg_cfg1(crg_id), i2s_crg_cfg1.u32);
}

/* chip code. different chip has different clksel. */
static td_s32 aiao_hal_set_clk_sel(ot_audio_clk_select clk_select)
{
#ifndef OT_FPGA
    return aiao_hal_set_clk_sel_private(clk_select, &g_aio_clk_info);
#else
    return TD_SUCCESS;
#endif
}

static td_s32 aiao_hal_get_clk_sel(ot_audio_clk_select *clk_select)
{
    if (clk_select == TD_NULL) {
        aio_err_trace("clk_sel is null.\n");
        return OT_ERR_AIO_NULL_PTR;
    }

    *clk_select = g_aio_clk_info.clk_select;

    return TD_SUCCESS;
}

static td_s32 aiao_hal_set_mod_param(const ot_audio_mod_param *mod_param)
{
    td_s32 ret;
    if (mod_param == TD_NULL) {
        return OT_ERR_AIO_NULL_PTR;
    }

    ret = aiao_hal_set_mod_param_private(mod_param);
    if (ret == TD_SUCCESS) {
        ret = aiao_hal_set_clk_sel(mod_param->clk_select);
    }

    return ret;
}

static td_s32 aiao_hal_get_mod_param(ot_audio_mod_param *mod_param)
{
    if (mod_param == TD_NULL) {
        return OT_ERR_AIO_NULL_PTR;
    }

    return aiao_hal_get_clk_sel(&mod_param->clk_select);
}

static td_s32 aiao_hal_get_vendor_id(td_u32 *vendor_id)
{
    aio_check_null_ptr_return(vendor_id);

    return aiao_hal_get_vendor_id_private(vendor_id);
}

static td_bool check_attr_sample_rate(ot_audio_sample_rate sample_rate)
{
    if ((sample_rate != OT_AUDIO_SAMPLE_RATE_8000) && (sample_rate != OT_AUDIO_SAMPLE_RATE_12000) &&
        (sample_rate != OT_AUDIO_SAMPLE_RATE_11025) && (sample_rate != OT_AUDIO_SAMPLE_RATE_16000) &&
        (sample_rate != OT_AUDIO_SAMPLE_RATE_22050) && (sample_rate != OT_AUDIO_SAMPLE_RATE_24000) &&
        (sample_rate != OT_AUDIO_SAMPLE_RATE_32000) && (sample_rate != OT_AUDIO_SAMPLE_RATE_44100) &&
        (sample_rate != OT_AUDIO_SAMPLE_RATE_48000) && (sample_rate != OT_AUDIO_SAMPLE_RATE_64000) &&
        (sample_rate != OT_AUDIO_SAMPLE_RATE_96000)) {
        return TD_FALSE;
    }
    return TD_TRUE;
}

static td_s32 aiao_hal_check_aiao_clk(const ot_aio_attr *attr_ai, const ot_aio_attr *attr_ao)
{
    if (attr_ai->work_mode != attr_ao->work_mode) {
        aio_err_trace("work_mode of ai and ao should be same when clk_share=1.\n");
        return OT_ERR_AIO_ILLEGAL_PARAM;
    }

    if (attr_ai->sample_rate != attr_ao->sample_rate) {
        aio_err_trace("sample_rate of ai and ao should be same when clk_share=1.\n");
        return OT_ERR_AIO_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static const ot_aio_attr *aiao_hal_get_aiao_clk_share_attr(const ot_aio_attr *attr_ai, const ot_aio_attr *attr_ao)
{
    td_u32 ai_chn_cnt, ao_chn_cnt;
    td_u32 ai_bclk_cnt, ao_bclk_cnt;

    /* chn_cnt=1时,实际bclk是按2chn来计算 */
    if (attr_ai->chn_cnt == 1) {
        ai_chn_cnt = 2; /* 2: 2chn */
    } else {
        ai_chn_cnt = attr_ai->chn_cnt;
    }

    /* chn_cnt=1时, 实际bclk是按2chn来计算;chn_cnt=8时也按2chn计算, 因为采用了多根数据线. */
    if (attr_ao->chn_cnt == 1) {
        ao_chn_cnt = 2; /* 2: 2chn */
    } else if (attr_ao->chn_cnt == 8) { /* 8: 2chn*4sd */
        if (AOP_SUPPORT_MULTI_SLOT == TD_TRUE) {
            ao_chn_cnt = 8; /* 8: 8chn, TDM */
        } else {
            ao_chn_cnt = 2; /* 2: 2chn, Normal */
        }
    } else {
        ao_chn_cnt = attr_ao->chn_cnt;
    }

    ai_bclk_cnt = ai_chn_cnt * aio_get_bit_cnt(attr_ai->bit_width);
    ao_bclk_cnt = ao_chn_cnt * aio_get_bit_cnt(attr_ao->bit_width);
    if (ai_bclk_cnt > ao_bclk_cnt) {
        return attr_ai;
    } else {
        return attr_ao;
    }
}

static const ot_aio_attr *aip_get_i2s_clk_attr(ot_audio_dev ai_dev_id, const ot_aio_attr *ai_attr)
{
    if ((g_aio_state[ai_dev_id].ao_config == TD_TRUE) &&
        ((ai_attr->clk_share == AIO_CLK_SEL_INSEPARATE) ||
        (check_aip_share_aop_clk_private(ai_dev_id) == TD_TRUE))) {
        /* AO已配置且AI与AO时钟共享时需要比较AOP的ATTR */
        return aiao_hal_get_aiao_clk_share_attr(ai_attr, &(g_aio_state[ai_dev_id].ao_attr));
    } else {
        return ai_attr;
    }
}

static const ot_aio_attr *aop_get_i2s_clk_attr(ot_audio_dev ao_dev_id, const ot_aio_attr *ao_attr)
{
    if ((g_aio_state[ao_dev_id].ai_config == TD_TRUE) &&
        ((g_aio_state[ao_dev_id].ai_attr.clk_share == AIO_CLK_SEL_INSEPARATE) ||
        (check_aip_share_aop_clk_private(ao_dev_id) == TD_TRUE))) {
        /* AI已配置且AI与AO时钟共享时需要比较AIP的ATTR */
        return aiao_hal_get_aiao_clk_share_attr(&(g_aio_state[ao_dev_id].ai_attr), ao_attr);
    } else {
        return ao_attr;
    }
}

static aio_type aip_get_i2s_dev_type(ot_audio_dev ai_dev_id, const ot_aio_attr *ai_attr)
{
    if (aip_get_i2s_clk_attr(ai_dev_id, ai_attr) == ai_attr) {
        return AIO_TYPE_AI;
    } else {
        return AIO_TYPE_AO;
    }
}

static aio_type aop_get_i2s_dev_type(ot_audio_dev ao_dev_id, const ot_aio_attr *ao_attr)
{
    if (aop_get_i2s_clk_attr(ao_dev_id, ao_attr) == ao_attr) {
        return AIO_TYPE_AO;
    } else {
        return AIO_TYPE_AI;
    }
}

static td_s32 aiao_get_mclk_cfg(const ot_aio_attr *attr, td_u32 *mclk_sel, td_u32 *mclk_rate_num)
{
    switch (attr->sample_rate) {
        case OT_AUDIO_SAMPLE_RATE_8000:
        case OT_AUDIO_SAMPLE_RATE_16000:
        case OT_AUDIO_SAMPLE_RATE_32000:
            *mclk_sel = (attr->chn_cnt == AI_CHN_CNT_20) ?
                g_aio_clk_info.mclk_div_32k_320fs : g_aio_clk_info.mclk_div_32k_256fs;
            *mclk_rate_num = (attr->chn_cnt == AI_CHN_CNT_20) ?
                OT_AUDIO_SAMPLE_RATE_32000 * AIO_FIFO_BIT_WIDTH_320 :
                OT_AUDIO_SAMPLE_RATE_32000 * AIO_FIFO_BIT_WIDTH_256;
            break;

        case OT_AUDIO_SAMPLE_RATE_12000:
        case OT_AUDIO_SAMPLE_RATE_24000:
        case OT_AUDIO_SAMPLE_RATE_48000:
            *mclk_sel = (attr->chn_cnt == AI_CHN_CNT_20) ?
                g_aio_clk_info.mclk_div_48k_320fs : g_aio_clk_info.mclk_div_48k_256fs;
            *mclk_rate_num = (attr->chn_cnt == AI_CHN_CNT_20) ?
                OT_AUDIO_SAMPLE_RATE_48000 * AIO_FIFO_BIT_WIDTH_320 :
                OT_AUDIO_SAMPLE_RATE_48000 * AIO_FIFO_BIT_WIDTH_256;
            break;

        case OT_AUDIO_SAMPLE_RATE_11025:
        case OT_AUDIO_SAMPLE_RATE_22050:
        case OT_AUDIO_SAMPLE_RATE_44100:
            *mclk_sel = (attr->chn_cnt == AI_CHN_CNT_20) ?
                g_aio_clk_info.mclk_div_44p1k_320fs : g_aio_clk_info.mclk_div_44p1k_256fs;
            *mclk_rate_num = (attr->chn_cnt == AI_CHN_CNT_20) ?
                OT_AUDIO_SAMPLE_RATE_44100 * AIO_FIFO_BIT_WIDTH_320 :
                OT_AUDIO_SAMPLE_RATE_44100 * AIO_FIFO_BIT_WIDTH_256;
            break;

        case OT_AUDIO_SAMPLE_RATE_64000:
            *mclk_sel = (attr->chn_cnt > AIO_CHN_CNT_2) ?
                g_aio_clk_info.mclk_div_64k_256fs : g_aio_clk_info.mclk_div_32k_256fs;
            *mclk_rate_num = (attr->chn_cnt > AIO_CHN_CNT_2) ?
                OT_AUDIO_SAMPLE_RATE_64000 * AIO_FIFO_BIT_WIDTH_256 :
                OT_AUDIO_SAMPLE_RATE_32000 * AIO_FIFO_BIT_WIDTH_256;
            break;

        case OT_AUDIO_SAMPLE_RATE_96000:
            *mclk_sel = (attr->chn_cnt > AIO_CHN_CNT_2) ?
                g_aio_clk_info.mclk_div_96k_256fs : g_aio_clk_info.mclk_div_48k_256fs;
            *mclk_rate_num = (attr->chn_cnt > AIO_CHN_CNT_2) ?
                OT_AUDIO_SAMPLE_RATE_96000 * AIO_FIFO_BIT_WIDTH_256 :
                OT_AUDIO_SAMPLE_RATE_48000 * AIO_FIFO_BIT_WIDTH_256;
            break;

        default:
            aio_err_trace("invalid sample_rate(%d).\n", attr->sample_rate);
            return OT_ERR_AIO_NOT_PERM;
    }

    return TD_SUCCESS;
}

/*
 * 分频方法
 * 1、按三个系列来配置AIO的MCLK值：
 *    （1）对于1~16chn且fs<=48kHz
 *    A）、采样率为48kHz系列的MCLK设为48k * 256
 *    B）、采样率为32kHz系列的MCLK设为32k * 256
 *    C）、采样率为44.1kHz系列的MCLK设为44.1k * 256；
 *
 *    （2）对于20chn且fs<=48kHz
 *    A）、采样率为48kHz系列的MCLK设为48k * 320
 *    B）、采样率为32kHz系列的MCLK设为32k * 320
 *    C）、采样率为44.1kHz系列的MCLK设为44.1k * 320；
 *
 *    （3）对于2chn且48kHz<fs<=192kHz
 *    A）、采样率为48kHz倍数的MCLK设为48k * 256
 *    B）、采样率为32kHz倍数的MCLK设为32k * 256
 *    C）、采样率为44.1kHz倍数的MCLK设为44.1k * 256；
 *
 *    （4）对于4~16chn且48kHz<fs<=96kHz
 *    A）、采样率为96kHz的MCLK设为96k * 256
 *    B）、采样率为64kHz的MCLK设为64k * 256
 *    C）、采样率为88.2kHz倍数的MCLK设为88.2k * 256；
 *
 *    （5）对于4~16chn且96kHz<fs<=192kHz
 *    A）、采样率为192kHz的MCLK设为192k * 256
 *    B）、采样率为128kHz的MCLK设为128k * 256
 *    C）、采样率为176.4kHz倍数的MCLK设为176.4k * 256；
 * 2、最后由位流时钟分频出帧同步时钟
 */
static td_s32 aiao_get_bclk_sel(td_u32 bclk_div, td_u32 *bclk_sel)
{
    switch (bclk_div) {
        case AIO_MCLK_TO_BCLK_RATIO_1:
            *bclk_sel = SYS_AIO_BS_CLK1;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_2:
            *bclk_sel = SYS_AIO_BS_CLK2;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_3:
            *bclk_sel = SYS_AIO_BS_CLK3;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_4:
            *bclk_sel = SYS_AIO_BS_CLK4;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_6:
            *bclk_sel = SYS_AIO_BS_CLK6;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_8:
            *bclk_sel = SYS_AIO_BS_CLK8;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_12:
            *bclk_sel = SYS_AIO_BS_CLK12;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_16:
            *bclk_sel = SYS_AIO_BS_CLK16;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_24:
            *bclk_sel = SYS_AIO_BS_CLK24;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_32:
            *bclk_sel = SYS_AIO_BS_CLK32;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_48:
            *bclk_sel = SYS_AIO_BS_CLK48;
            break;
        case AIO_MCLK_TO_BCLK_RATIO_64:
            *bclk_sel = SYS_AIO_BS_CLK64;
            break;
        default:
            aio_err_trace("invalid bclk_div(%d).\n", bclk_div);
            return OT_ERR_AIO_NOT_PERM;
    }

    return TD_SUCCESS;
}

td_u32 aiao_hal_get_bclk_div(td_u32 div_idx)
{
    const td_u32 bclk_div[] = {
        AIO_MCLK_TO_BCLK_RATIO_1,
        AIO_MCLK_TO_BCLK_RATIO_3,
        AIO_MCLK_TO_BCLK_RATIO_2,
        AIO_MCLK_TO_BCLK_RATIO_4,
        AIO_MCLK_TO_BCLK_RATIO_6,
        AIO_MCLK_TO_BCLK_RATIO_8,
        AIO_MCLK_TO_BCLK_RATIO_12,
        AIO_MCLK_TO_BCLK_RATIO_16,
        AIO_MCLK_TO_BCLK_RATIO_24,
        AIO_MCLK_TO_BCLK_RATIO_32,
        AIO_MCLK_TO_BCLK_RATIO_48,
        AIO_MCLK_TO_BCLK_RATIO_64
    };

    if (div_idx < sizeof(bclk_div) / sizeof(td_u32)) {
        return bclk_div[div_idx];
    }

    /* 其余配置值时BCLK是MCLK的8分频 */
    return AIO_MCLK_TO_BCLK_RATIO_8;
}

td_u32 aiao_hal_get_fsclk_div(td_u32 div_idx)
{
    const td_u32 fsclk_div[] = {
        AIO_BCLK_TO_FSCLK_RATIO_16,
        AIO_BCLK_TO_FSCLK_RATIO_32,
        AIO_BCLK_TO_FSCLK_RATIO_48,
        AIO_BCLK_TO_FSCLK_RATIO_64,
        AIO_BCLK_TO_FSCLK_RATIO_128,
        AIO_BCLK_TO_FSCLK_RATIO_256,
        AIO_BCLK_TO_FSCLK_RATIO_320,
        AIO_BCLK_TO_FSCLK_RATIO_384,
    };

    if (div_idx < sizeof(fsclk_div) / sizeof(td_u32)) {
        return fsclk_div[div_idx];
    }

    /* 其余配置值时FSCLK是BCLK的8分频 */
    return AIO_BCLK_TO_FSCLK_RATIO_8;
}

static td_s32 aiao_get_lrclk_sel(td_u32 lrclk_div, td_u32 *lrclk_sel)
{
    switch (lrclk_div) {
        case AIO_BCLK_TO_FSCLK_RATIO_384: {
            *lrclk_sel = SYS_AIO_SAMPLE_CLK384;
            break;
        }

        case AIO_BCLK_TO_FSCLK_RATIO_320: {
            *lrclk_sel = SYS_AIO_SAMPLE_CLK320;
            break;
        }

        case AIO_BCLK_TO_FSCLK_RATIO_256: {
            *lrclk_sel = SYS_AIO_SAMPLE_CLK256;
            break;
        }
        case AIO_BCLK_TO_FSCLK_RATIO_128: {
            *lrclk_sel = SYS_AIO_SAMPLE_CLK128;
            break;
        }
        case AIO_BCLK_TO_FSCLK_RATIO_64: {
            *lrclk_sel = SYS_AIO_SAMPLE_CLK64;
            break;
        }
        case AIO_BCLK_TO_FSCLK_RATIO_32: {
            *lrclk_sel = SYS_AIO_SAMPLE_CLK32;
            break;
        }
        case AIO_BCLK_TO_FSCLK_RATIO_16: {
            *lrclk_sel = SYS_AIO_SAMPLE_CLK16;
            break;
        }
        default: {
            aio_err_trace("invalid lrclk_div(%d).\n", lrclk_div);
            return OT_ERR_AIO_NOT_PERM;
        }
    }

    return TD_SUCCESS;
}

static td_void aiao_get_fs_bit(aio_type dev_type, const ot_aio_attr *attr, td_u32 *fs_bit)
{
    /* 采样位宽 */
    if (attr->chn_cnt == 1) {
        if ((attr->bit_width == OT_AUDIO_BIT_WIDTH_16) && (attr->expand_flag == OT_AI_CUT)) {
            *fs_bit = 2 * aio_get_bit_cnt(OT_AUDIO_BIT_WIDTH_24); /* 2: 2chn */
        } else {
            *fs_bit = 2 * aio_get_bit_cnt(attr->bit_width); /* 2: 2chn */
        }
    } else {
        if ((attr->bit_width == OT_AUDIO_BIT_WIDTH_16) && (attr->expand_flag == OT_AI_CUT)) {
            if ((dev_type == AIO_TYPE_AO) && (attr->chn_cnt > AIO_CHN_CNT_2) &&
                (AOP_SUPPORT_MULTI_SLOT == TD_FALSE)) {
                /* AO Normal多通道实现采用多根I2S数据线，非时分复用 */
                *fs_bit = 2 * aio_get_bit_cnt(OT_AUDIO_BIT_WIDTH_24); /* 2: 2chn */
            } else {
                *fs_bit = attr->chn_cnt * aio_get_bit_cnt(OT_AUDIO_BIT_WIDTH_24); /* 2: 2chn */
            }
        } else {
            if ((dev_type == AIO_TYPE_AO) && (attr->chn_cnt > AIO_CHN_CNT_2) &&
                (AOP_SUPPORT_MULTI_SLOT == TD_FALSE)) {
                /* AO Normal多通道实现采用多根I2S数据线，非时分复用 */
                *fs_bit = 2 * aio_get_bit_cnt(OT_AUDIO_BIT_WIDTH_24); /* 2: 2chn */
            } else {
                *fs_bit = attr->chn_cnt * aio_get_bit_cnt(attr->bit_width);
            }
        }
    }
}

/* 根据工作主时钟、采样频率与通道数确定位时钟分频与采样频率时钟分频系数 */
static td_s32 aiao_get_bclk_fsclk_div_cfg(aio_type dev_type, const ot_aio_attr *attr,
    td_u32 mclk_rate_num, td_u32 *bclk_sel, td_u32 *lr_clk_sel)
{
    td_u32 fs_bit;
    td_s32 ret;

    /* 采样位宽 */
    aiao_get_fs_bit(dev_type, attr, &fs_bit);

    /* 如果无法分频则出错 */
    if ((mclk_rate_num % (fs_bit * attr->sample_rate)) != 0) {
        aio_err_trace("can't get bclk_sel!\n");
        return OT_ERR_AIO_NOT_PERM;
    }

    /* 获取bclk分频比寄存器设置值 */
    ret = aiao_get_bclk_sel(mclk_rate_num / (fs_bit * attr->sample_rate), bclk_sel);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 获取lrclk分频比寄存器设置值 */
    ret = aiao_get_lrclk_sel(fs_bit, lr_clk_sel);

    return ret;
}

/*
 * 根据DMIC采样频率，确定MCLK、BCLK、FSCLK分频系数。
 * 1、DMIC要求MCLK必须为12.288MHz，与采样频率无关；
 * 2、FSCLK必须与AIO采样频率一致；
 * 3、为了简化设计，同时为了兼容16bit/24bit两种位宽，统一规定BCLK是FSCLK的64倍频；
 */
static td_s32 aiao_get_dmic_clk_div_cfg(const ot_aio_attr *attr, td_u32 *mclk_sel,
    td_u32 *bclk_sel, td_u32 *fs_clk_sel)
{
    *mclk_sel = g_aio_clk_info.mclk_div_48k_256fs;
    *fs_clk_sel = SYS_AIO_SAMPLE_CLK64;

    switch (attr->sample_rate) {
        case OT_AUDIO_SAMPLE_RATE_8000:
            *bclk_sel = SYS_AIO_BS_CLK24;
            break;
        case OT_AUDIO_SAMPLE_RATE_16000:
            *bclk_sel = SYS_AIO_BS_CLK12;
            break;
        case OT_AUDIO_SAMPLE_RATE_32000:
            *bclk_sel = SYS_AIO_BS_CLK6;
            break;
        case OT_AUDIO_SAMPLE_RATE_64000:
            *bclk_sel = SYS_AIO_BS_CLK3;
            break;
        case OT_AUDIO_SAMPLE_RATE_12000:
            *bclk_sel = SYS_AIO_BS_CLK16;
            break;
        case OT_AUDIO_SAMPLE_RATE_24000:
            *bclk_sel = SYS_AIO_BS_CLK8;
            break;
        case OT_AUDIO_SAMPLE_RATE_48000:
            *bclk_sel = SYS_AIO_BS_CLK4;
            break;
        default:
            aio_err_trace("dmic not support sample_rate = %d.\n", attr->sample_rate);
            return OT_ERR_AI_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

td_void aip_hal_int_en(ot_audio_dev dev_id, td_bool en)
{
    u_aiao_int_ena un_tmp;

    if (dev_id >= OT_AI_DEV_MAX_NUM || dev_id < 0) {
        aio_err_trace("invalid ai_dev(%d)!\n", dev_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(AIAO_INT_ENA_REG);

    switch (dev_id) {
        case AIO_CHN_ID_0:
            un_tmp.bits.rx_ch0_int_ena = en;
            break;
        case AIO_CHN_ID_1:
            un_tmp.bits.rx_ch1_int_ena = en;
            break;
        case AIO_CHN_ID_2:
            un_tmp.bits.rx_ch2_int_ena = en;
            break;
        default:
            break;
    }

    aiao_hal_write_reg(AIAO_INT_ENA_REG, un_tmp.u32);
}

td_void aip_hal_set_buffer_addr(ot_ai_chn chn_id, td_u64 value)
{
    td_u32 temp;
    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return;
    }

    temp = (td_u32)(value & 0xffffffff);
    aiao_hal_write_reg(aip_buff_saddr_reg(chn_id), temp);

    temp = (td_u32)((value >> 32) & 0xffffffff); /* 32: 要求rx_buff_size是32字节的整数倍. */
    aiao_hal_write_reg(aip_buff_saddr_reg_h(chn_id), temp);
}

td_void aip_hal_set_buffer_size(ot_ai_chn chn_id, td_u32 value)
{
    u_rx_buff_size un_tmp;

    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_buff_size_reg(chn_id));

    un_tmp.bits.rx_buff_size = value;

    aiao_hal_write_reg(aip_buff_size_reg(chn_id), un_tmp.u32);
}

td_void aip_hal_set_buff_wptr(ot_ai_chn chn_id, td_u32 value)
{
    u_rx_buff_wptr un_tmp;

    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_buff_wptr_reg(chn_id));

    un_tmp.bits.rx_buff_wptr = value;

    aiao_hal_write_reg(aip_buff_wptr_reg(chn_id), un_tmp.u32);
}

#ifdef AIAO_BAK_FUNC
td_u32 aip_hal_get_buff_wptr(ot_ai_chn chn_id)
{
    td_u32 status;

    u_rx_buff_wptr un_tmp;

    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return 0;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_buff_wptr_reg(chn_id));

    status = un_tmp.bits.rx_buff_wptr;

    return status;
}
#endif

td_void aip_hal_set_buff_rptr(ot_ai_chn chn_id, td_u32 value)
{
    u_rx_buff_rptr un_tmp;

    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_buff_rptr_reg(chn_id));

    un_tmp.bits.rx_buff_rptr = value;

    aiao_hal_write_reg(aip_buff_rptr_reg(chn_id), un_tmp.u32);
}

td_u32 aip_hal_get_buff_rptr(ot_ai_chn chn_id)
{
    td_u32 status;

    u_rx_buff_rptr un_tmp;

    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return 0;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_buff_rptr_reg(chn_id));

    status = un_tmp.bits.rx_buff_rptr;

    return status;
}

td_void aip_hal_set_trans_size(ot_ai_chn chn_id, td_u32 value)
{
    u_rx_trans_size un_tmp;

    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_trans_size_reg(chn_id));

    un_tmp.bits.rx_trans_size = value;

    aiao_hal_write_reg(aip_trans_size_reg(chn_id), un_tmp.u32);
}

td_void aip_hal_set_child_int_mask(ot_audio_dev dev_id)
{
    u_rx_int_ena un_tmp;

    if (dev_id >= OT_AI_DEV_MAX_NUM || dev_id < 0) {
        aio_err_trace("invalid ai_dev(%d)!\n", dev_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_int_ena_reg(dev_id));
    /* 使能传输完成中断，关闭buf满中断、fifo上溢中断以防止中断风暴 */
    un_tmp.bits.rx_trans_int_ena = 1;
    un_tmp.bits.rx_full_int_ena = 1;
    un_tmp.bits.rx_alfull_int_ena = 0;
    un_tmp.bits.rx_bfifo_full_int_ena = 1;
    un_tmp.bits.rx_ififo_full_int_ena = 1;
    un_tmp.bits.rx_stop_int_ena = 0;
    un_tmp.bits.reserved_0 = 0;
    aiao_hal_write_reg(aip_int_ena_reg(dev_id), un_tmp.u32);
}

td_u32 aip_hal_get_child_int_all_status(ot_ai_chn chn_id)
{
    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return 0;
    }

    /* 使用int_raw作为中断状态，防止没有获取到除传输完成中断之外的异常中断状态。 */
    return aiao_hal_read_reg(aip_int_raw_reg(chn_id));
}

td_void aip_hal_clr_child_int_all_status(ot_ai_chn chn_id)
{
    u_rx_int_clr int_mask;

    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return;
    }

    /* 清除使能的所有中断 */
    int_mask.bits.rx_trans_int_clear = 1;
    int_mask.bits.rx_full_int_clear = 1;
    int_mask.bits.rx_alfull_int_clear = 1;
    int_mask.bits.rx_bfifo_full_int_clear = 1;
    int_mask.bits.rx_ififo_full_int_clear = 1;
    int_mask.bits.rx_stop_int_clear = 1;

    aiao_hal_write_reg(aip_int_clr_reg(chn_id), int_mask.u32);
}

td_void aip_hal_set_child_int_clr(ot_ai_chn chn_id)
{
    u_rx_int_clr int_mask;

    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return;
    }

    /* 使用int_raw作为中断状态，防止没有清除到除传输完成中断之外的异常中断状态。 */
    int_mask.u32 = aiao_hal_read_reg(aip_int_raw_reg(chn_id));

    aiao_hal_write_reg(aip_int_clr_reg(chn_id), int_mask.u32);
}

td_s32 aip_hal_clr_int_status(ot_ai_chn chn_id)
{
    aip_hal_set_child_int_clr(chn_id);
    return TD_SUCCESS;
}

td_void aip_hal_set_rx_start(ot_audio_dev dev_id, td_bool en)
{
    u_rx_dsp_ctrl un_tmp;

    if (dev_id >= OT_AI_DEV_MAX_NUM || dev_id < 0) {
        aio_err_trace("invalid ai_dev(%d)!\n", dev_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_ctrl_reg(dev_id));

    un_tmp.bits.rx_enable = en;

    aiao_hal_write_reg(aip_ctrl_reg(dev_id), un_tmp.u32);
}

td_u32 aip_hal_get_dis_done(ot_audio_dev dev_id)
{
    u_rx_dsp_ctrl un_tmp;

    td_u32 status;

    if (dev_id >= OT_AI_DEV_MAX_NUM || dev_id < 0) {
        aio_err_trace("invalid ai_dev(%d)!\n", dev_id);
        return 0;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_ctrl_reg(dev_id));

    status = un_tmp.bits.rx_disable_done;

    return status;
}

td_s32 aip_hal_get_int_status(ot_ai_chn chn_id, td_u32 *int_status)
{
    ai_check_null_ptr_return(int_status);

    *int_status = aip_hal_get_child_int_all_status(chn_id);
    g_ai_interrupt_raw[chn_id] = *int_status;

    return TD_SUCCESS;
}

td_s32 aip_hal_set_track_mode(ot_ai_chn chn_id, ot_audio_track_mode track_mode)
{
    u_rx_if_attri un_tmp;

    if (chn_id >= OT_AI_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (track_mode >= OT_AUDIO_TRACK_BUTT) {
        aio_err_trace("invalid track_mode(%d) in ai_dev(%d).\n", track_mode, chn_id);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_inf_attri_reg(chn_id));

    un_tmp.bits.rx_trackmode = track_mode;

    aiao_hal_write_reg(aip_inf_attri_reg(chn_id), un_tmp.u32);

    return TD_SUCCESS;
}

td_s32 aip_hal_get_track_mode(ot_ai_chn chn_id, ot_audio_track_mode *track_mode)
{
    u_rx_if_attri un_tmp;

    if (chn_id >= OT_AI_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (track_mode == TD_NULL) {
        aio_err_trace("ai_dev(%d) track_mode is null!\n", chn_id);
        return OT_ERR_AI_NULL_PTR;
    }

    un_tmp.u32 = aiao_hal_read_reg(aip_inf_attri_reg(chn_id));

    *track_mode = un_tmp.bits.rx_trackmode;

    return TD_SUCCESS;
}

td_s32 aip_hal_set_clk_dir(ot_ai_chn chn_id, audio_clkdir clk_dir)
{
    u_i2s_crg_cfg1 i2s_crg_cfg1;
    td_s32 crg_id = g_aio_state[chn_id].ai_crg_id;

    if (chn_id >= OT_AI_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (clk_dir >= AUDIO_CLKDIR_BUTT) {
        aio_err_trace("invalid clk_dir(%d) in ai_dev(%d).\n", clk_dir, chn_id);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (osal_sem_down(&g_sem_for_aio_ctx)) {
        return -ERESTARTSYS;
    }

    if (g_aio_state[chn_id].ai_config == TD_FALSE) {
        aio_err_trace("ai_dev(%d) should be configured before clk_dir set.\n", chn_id);
        osal_sem_up(&g_sem_for_aio_ctx);
        return OT_ERR_AI_NOT_PERM;
    }

    i2s_crg_cfg1.u32 = aiao_hal_read_reg(aio_i2s_reg_cfg1(crg_id));
    i2s_crg_cfg1.bits.aiao_bclkin_pctrl = clk_dir;
    i2s_crg_cfg1.bits.aiao_bclkout_pctrl = clk_dir;
    aiao_hal_write_reg(aio_i2s_reg_cfg1(crg_id), i2s_crg_cfg1.u32);

    osal_sem_up(&g_sem_for_aio_ctx);
    return TD_SUCCESS;
}

td_s32 aip_hal_get_clk_dir(ot_ai_chn chn_id, audio_clkdir *clk_dir)
{
    u_i2s_crg_cfg1 i2s_crg_cfg1;
    td_s32 crg_id = g_aio_state[chn_id].ai_crg_id;

    ai_check_null_ptr_return(clk_dir);

    if (chn_id >= OT_AI_DEV_MAX_NUM) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    i2s_crg_cfg1.u32 = aiao_hal_read_reg(aio_i2s_reg_cfg1(crg_id));

    *clk_dir = i2s_crg_cfg1.bits.aiao_bclkout_pctrl;

    return TD_SUCCESS;
}

static td_s32 aip_get_all_clk_div(ot_audio_dev dev_id, const ot_aio_attr *attr,
    td_u32 *mclk_sel, td_u32 *bclk_sel, td_u32 *lrclk_sel)
{
    aio_type dev_type;
    td_s32 ret;
    td_u32 mclk_rate_num;

    if (attr->i2s_type == OT_AIO_I2STYPE_DMIC) {
        ret = aiao_get_dmic_clk_div_cfg(attr, mclk_sel, bclk_sel, lrclk_sel);
        if (ret != TD_SUCCESS) {
            return ret;
        }
    } else {
        ret = aiao_get_mclk_cfg(aip_get_i2s_clk_attr(dev_id, attr), mclk_sel, &mclk_rate_num);
        if (ret != TD_SUCCESS) {
            return OT_ERR_AI_ILLEGAL_PARAM;
        }
        /* 根据选用的ATTR刷新dev_type，防止获取fs_bit错误 */
        dev_type = aip_get_i2s_dev_type(dev_id, attr);
        ret = aiao_get_bclk_fsclk_div_cfg(dev_type, aip_get_i2s_clk_attr(dev_id, attr),
            mclk_rate_num, bclk_sel, lrclk_sel);
        if (ret != TD_SUCCESS) {
            return OT_ERR_AI_ILLEGAL_PARAM;
        }
    }

    return TD_SUCCESS;
}

static td_s32 aip_set_switch_rx_bclk(ot_audio_dev dev_id, td_s32 crg_id)
{
    u_aiao_switch_rx_bclk switch_rx_bclk;

    /* 内部bclk选择 */
    switch_rx_bclk.u32 = aiao_hal_read_reg(AIP_SWITCH_RX_BCLK);
    switch (dev_id) {
        case AIO_CHN_ID_0: {
            switch_rx_bclk.bits.inner_bclk_ws_sel_rx_00 = crg_id;
            break;
        }
        case AIO_CHN_ID_1: {
            switch_rx_bclk.bits.inner_bclk_ws_sel_rx_01 = crg_id;
            break;
        }
        case AIO_CHN_ID_2: {
            switch_rx_bclk.bits.inner_bclk_ws_sel_rx_02 = crg_id;
            break;
        }
        default: {
            aio_err_trace("invalid ai dev:%d\n", dev_id);
            return OT_ERR_AI_INVALID_DEV_ID;
        }
    }
    aiao_hal_write_reg(AIP_SWITCH_RX_BCLK, switch_rx_bclk.u32);
    return TD_SUCCESS;
}

/* 时钟分频在aiao内完成 */
static td_s32 aip_set_sys_ctl(ot_audio_dev audio_dev_id, const ot_aio_attr *attr)
{
    td_u32 mclk_sel = 0;
    td_u32 lrclk_sel = 0;
    td_u32 bclk_sel = 0;
    td_s32 ret;
    td_s32 crg_id = g_aio_state[audio_dev_id].ai_crg_id;

    ret = aip_get_all_clk_div(audio_dev_id, attr, &mclk_sel, &bclk_sel, &lrclk_sel);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 配置clock */
    ret = aiao_crg_set(crg_id, attr, mclk_sel, bclk_sel, lrclk_sel);
    if (ret != TD_SUCCESS) {
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    ret = aip_set_switch_rx_bclk(audio_dev_id, crg_id);

    return ret;
}

static td_s32 aip_set_mask(ot_audio_dev audio_dev_id, const ot_aio_attr *attr)
{
    return aip_set_mask_private(audio_dev_id, attr, aiao_hal_get_i2s_mux_reg(AIO_I2S_MUX_TYPE));
}

static td_s32 check_ai_attr_basic(const ot_aio_attr *ai_attr)
{
    /* 主模式下检查采样率 */
    if (aio_is_master_mode(ai_attr->work_mode)) {
        if (check_attr_sample_rate(ai_attr->sample_rate) == TD_FALSE) {
            aio_err_trace("invalid sample_rate(%d).\n", ai_attr->work_mode);
            return OT_ERR_AI_ILLEGAL_PARAM;
        }
    }

    if ((ai_attr->chn_cnt != AIO_CHN_CNT_1) && (ai_attr->chn_cnt != AIO_CHN_CNT_2) &&
        (ai_attr->chn_cnt != AIO_CHN_CNT_4) && (ai_attr->chn_cnt != AIO_CHN_CNT_8) &&
        (ai_attr->chn_cnt != AIO_CHN_CNT_16) && (ai_attr->chn_cnt != AIO_CHN_CNT_20)) {
        aio_err_trace("invalid chn_cnt(%d).\n", ai_attr->chn_cnt);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (ai_attr->chn_cnt > OT_AI_MAX_CHN_NUM) {
        aio_err_trace("invalid chn_cnt(%d).\n", ai_attr->chn_cnt);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if ((ai_attr->chn_cnt == 1) && (ai_attr->snd_mode == OT_AUDIO_SOUND_MODE_STEREO)) {
        aio_err_trace("when chn_cnt=1, can't use stereo mode.\n");
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    /* 只支持16bit/24bit */
    if ((ai_attr->bit_width != OT_AUDIO_BIT_WIDTH_16) && (ai_attr->bit_width != OT_AUDIO_BIT_WIDTH_24)) {
        aio_err_trace("invalid bit_width(%d).\n", ai_attr->bit_width);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    /* 内置codec最大支持2通道输入 */
    if (ai_attr->i2s_type == OT_AIO_I2STYPE_INNERCODEC) {
        if (ai_attr->chn_cnt > AIO_CHN_CNT_2) {
            aio_err_trace("invalid chn_cnt(%d) for inner codec.\n", ai_attr->chn_cnt);
            return OT_ERR_AI_ILLEGAL_PARAM;
        }

        if (ai_attr->work_mode != OT_AIO_MODE_I2S_MASTER) {
            aio_err_trace("inner codec only support i2s master.\n");
            return OT_ERR_AI_ILLEGAL_PARAM;
        }

        if (ai_attr->clk_share != AIO_CLK_SEL_INSEPARATE) {
            aio_err_trace("inner codec only support clk_share=1.\n");
            return OT_ERR_AI_ILLEGAL_PARAM;
        }
    }

    if ((ai_attr->i2s_type == OT_AIO_I2STYPE_DMIC) && (ai_attr->chn_cnt > AIO_CHN_CNT_8)) {
        aio_err_trace("invalid chn_cnt(%d) for DMIC.\n", ai_attr->chn_cnt);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 check_ai_attr_other(const ot_aio_attr *attr)
{
    /* I2S模式时，音频输出最大支持左右声道共256bit */
    if (aio_is_i2s_mode(attr->work_mode)) {
        if (attr->chn_cnt * aio_get_bit_cnt(attr->bit_width) > AIO_FIFO_BITWIDTH_MAX) {
            aio_err_trace("not support chn_cnt(%d)*bit_width(%dbit) for i2s.\n",
                          attr->chn_cnt, aio_get_bit_cnt(attr->bit_width));
            return OT_ERR_AI_ILLEGAL_PARAM;
        }
    } else if (aio_is_pcm_mode(attr->work_mode)) {
        /* PCM模式时，只支持单声道的总共256bit */
        if (attr->chn_cnt * aio_get_bit_cnt(attr->bit_width) > AIO_FIFO_BITWIDTH_MAX) {
            aio_err_trace("not support chn_cnt(%d)*bit_width(%dbit) for pcm.\n",
                          attr->chn_cnt, aio_get_bit_cnt(attr->bit_width));
            return OT_ERR_AI_ILLEGAL_PARAM;
        }
    }

    if (attr->work_mode >= OT_AIO_MODE_BUTT) {
        aio_err_trace("invalid work_mode(%d).\n", attr->work_mode);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (attr->snd_mode >= OT_AUDIO_SOUND_MODE_BUTT) {
        aio_err_trace("invalid snd_mode(%d).\n", attr->snd_mode);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }
    if ((attr->frame_num > OT_MAX_AUDIO_FRAME_NUM) || (attr->frame_num < 2)) { /* 2: 最小frame */
        aio_err_trace("invalid frame_num(%d).\n", attr->frame_num);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }
    if ((attr->point_num_per_frame > OT_MAX_AI_POINT_NUM) || (attr->point_num_per_frame < OT_MIN_AUDIO_POINT_NUM)) {
        aio_err_trace("invalid points(%d).\n", attr->point_num_per_frame);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }
    if ((attr->expand_flag != 0) && (attr->expand_flag != OT_AI_EXPAND) && (attr->expand_flag != OT_AI_CUT)) {
        aio_err_trace("invalid expand_flag(%d).\n", attr->expand_flag);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }
    if ((attr->clk_share != AIO_CLK_SEL_SEPARATE) && (attr->clk_share != AIO_CLK_SEL_INSEPARATE)) {
        aio_err_trace("invalid clk_share(%d).\n", attr->clk_share);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }
    if ((attr->i2s_type != OT_AIO_I2STYPE_INNERCODEC) && (attr->i2s_type != OT_AIO_I2STYPE_INNERHDMI) &&
        (attr->i2s_type != OT_AIO_I2STYPE_EXTERN) && (attr->i2s_type != OT_AIO_I2STYPE_DMIC)) {
        aio_err_trace("invalid i2s_type(%d).\n", attr->i2s_type);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 check_ai_attr_dmic(const ot_aio_attr *ai_attr)
{
    /* 非DMIC，无须检验 */
    if (ai_attr->i2s_type != OT_AIO_I2STYPE_DMIC) {
        return TD_SUCCESS;
    }

#ifndef CONFIG_OT_AUDIO_DMIC_SUPPORT
    aio_err_trace("this chip not support dmic.\n");
    return OT_ERR_AI_NOT_SUPPORT;
#endif

    /* DMIC只支持I2S主模式 */
    if (ai_attr->work_mode != OT_AIO_MODE_I2S_MASTER) {
        aio_err_trace("invalid work_mode:%d, dmic only support i2s_master.\n", ai_attr->work_mode);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    /* DMIC只支持48kHz、32kHz系列时钟，不支持44.1kHz系列时钟 */
    if (ai_attr->sample_rate != OT_AUDIO_SAMPLE_RATE_8000 && ai_attr->sample_rate != OT_AUDIO_SAMPLE_RATE_16000 &&
        ai_attr->sample_rate != OT_AUDIO_SAMPLE_RATE_32000 && ai_attr->sample_rate != OT_AUDIO_SAMPLE_RATE_64000 &&
        ai_attr->sample_rate != OT_AUDIO_SAMPLE_RATE_12000 && ai_attr->sample_rate != OT_AUDIO_SAMPLE_RATE_24000 &&
        ai_attr->sample_rate != OT_AUDIO_SAMPLE_RATE_48000) {
        aio_err_trace("invalid sample_rate:%d for dmic.\n", ai_attr->sample_rate);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 check_ai_attr(ot_audio_dev dev_id, const ot_aio_attr *attr)
{
    td_s32 ret;

    ai_check_null_ptr_return(attr);
    ai_check_dev_return(dev_id);

    /* 检测attr基础参数 */
    ret = check_ai_attr_basic(attr);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 检测attr其它参数 */
    ret = check_ai_attr_other(attr);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 检测attr的dmic参数 */
    ret = check_ai_attr_dmic(attr);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 检测芯片的私有参数 */
    ret = check_ai_attr_private(dev_id, attr);

    return ret;
}

static td_s32 aip_set_attr_reg_rx_mode(const ot_aio_attr *attr, u_rx_if_attri *aip_attr_reg)
{
    /* 设置工作模式 */
    if ((attr->work_mode == OT_AIO_MODE_I2S_SLAVE) ||
        (attr->work_mode == OT_AIO_MODE_I2S_MASTER)) {
        aip_attr_reg->bits.rx_mode = 0; /* I2S mode */
        aip_attr_reg->bits.rx_sd_offset = 0;
    } else if ((attr->work_mode == OT_AIO_MODE_PCM_SLAVE_STD) ||
               (attr->work_mode == OT_AIO_MODE_PCM_MASTER_STD)) {
        aip_attr_reg->bits.rx_mode = 1;      /* PCM standard mode */
        aip_attr_reg->bits.rx_sd_offset = 1;
    } else if ((attr->work_mode == OT_AIO_MODE_PCM_SLAVE_NON_STD) ||
               (attr->work_mode == OT_AIO_MODE_PCM_MASTER_NON_STD)) {
        aip_attr_reg->bits.rx_mode = 1;      /* PCM non standard mode */
        aip_attr_reg->bits.rx_sd_offset = 0;
    } else {
        return OT_ERR_AI_NOT_SUPPORT;
    }

    return TD_SUCCESS;
}

static td_s32 rx_set_normal_chn_num(const ot_aio_attr *attr, u_rx_if_attri *aip_attr_reg)
{
    /* DMIC接收通道数量设置，均为Normal模式，不涉及时分复用 */
    aip_attr_reg->bits.rx_multislot_en = 0;
    if (attr->chn_cnt == AIO_CHN_CNT_1) {
        aip_attr_reg->bits.rx_ch_num = 0;
    } else if (attr->chn_cnt == AIO_CHN_CNT_2) {
        aip_attr_reg->bits.rx_ch_num = 1;
    } else if (attr->chn_cnt == AIO_CHN_CNT_8) {
        aip_attr_reg->bits.rx_ch_num = 3; /* 3: 多线模式8chn */
    } else {
        ai_err_trace("invalid chn_cnt(%d).\n", attr->chn_cnt);
        return OT_ERR_AI_NOT_SUPPORT;
    }

    return TD_SUCCESS;
}

static td_s32 rx_set_tdm_chn_num(const ot_aio_attr *attr, u_rx_if_attri *aip_attr_reg)
{
    if (attr->chn_cnt == AIO_CHN_CNT_1) {
        /* 时分复用无效 */
        aip_attr_reg->bits.rx_multislot_en = 0;
        aip_attr_reg->bits.rx_ch_num = 0;
    } else {
        /*
         * 时分复用有效:rx_ch_num： 0->2路,1->4路，2->8路，3->路
         * 时分复用无效:rx_ch_num： 0->1路,1->2路，2->-路，3->8路
         */
        if (attr->chn_cnt == AIO_CHN_CNT_2) {
            if (aio_is_i2s_mode(attr->work_mode)) {
                /* track mode 在时分复用无效时才能使用 */
                aip_attr_reg->bits.rx_multislot_en = 0;
                aip_attr_reg->bits.rx_ch_num = 1;
            } else {
                aip_attr_reg->bits.rx_multislot_en = 1;
                aip_attr_reg->bits.rx_ch_num = 0;
            }
        } else if (attr->chn_cnt == AIO_CHN_CNT_4) {
            /* 时分复用有效 */
            aip_attr_reg->bits.rx_multislot_en = 1;
            aip_attr_reg->bits.rx_ch_num = 1;
        } else if (attr->chn_cnt == AIO_CHN_CNT_8) {
            /* 时分复用有效 */
            aip_attr_reg->bits.rx_multislot_en = 1;
            aip_attr_reg->bits.rx_ch_num = 2; /* 2: 时分复用8chn */
        } else if (attr->chn_cnt == AIO_CHN_CNT_16) {
            /* 时分复用有效 */
            aip_attr_reg->bits.rx_multislot_en = 1;
            aip_attr_reg->bits.rx_ch_num = 3; /* 3: 时分复用16chn */
        } else if (attr->chn_cnt == AIO_CHN_CNT_20) {
            /* 时分复用有效 */
            aip_attr_reg->bits.rx_multislot_en = 1;
            aip_attr_reg->bits.rx_ch_num = 4; /* 4: 时分复用20chn */
        } else {
            return OT_ERR_AI_NOT_SUPPORT;
        }
    }

    return TD_SUCCESS;
}

static td_s32 aip_set_attr_reg_rx_chn_num(const ot_aio_attr *attr, u_rx_if_attri *aip_attr_reg)
{
    td_s32 ret;

    /* 接收通道数量设置 */
    switch (attr->i2s_type) {
        case OT_AIO_I2STYPE_DMIC:
            ret = rx_set_normal_chn_num(attr, aip_attr_reg);
            break;

        default:
            ret = rx_set_tdm_chn_num(attr, aip_attr_reg);
            break;
    }

    return ret;
}

static td_s32 aip_set_attr_reg(ot_ai_chn chn_id, const ot_aio_attr *attr)
{
    td_s32 ret;
    u_rx_if_attri aip_attr_reg;
    td_u8 rx_sd;

    aip_attr_reg.u32 = aiao_hal_read_reg(aip_inf_attri_reg(chn_id));
    aip_attr_reg.bits.reserved_0 = 0;

    /* 设置工作模式 */
    ret = aip_set_attr_reg_rx_mode(attr, &aip_attr_reg);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 接收通道数量设置 */
    ret = aip_set_attr_reg_rx_chn_num(attr, &aip_attr_reg);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 采样精度设置 */
    if (attr->bit_width == OT_AUDIO_BIT_WIDTH_8) {
        aip_attr_reg.bits.rx_i2s_precision = 0;
    } else if (attr->bit_width == OT_AUDIO_BIT_WIDTH_16) {
        aip_attr_reg.bits.rx_i2s_precision = 1;
    } else if (attr->bit_width == OT_AUDIO_BIT_WIDTH_24) {
        aip_attr_reg.bits.rx_i2s_precision = 2; /* 2: 24bit */
    } else {
        return OT_ERR_AI_NOT_SUPPORT;
    }

    /* 数据源选择 */
    rx_sd = aip_get_rx_sd_private(chn_id, attr);
    aip_attr_reg.bits.rx_sd_source_sel = rx_sd; /* RX PORT */

    /* sd0-sd3 输入数据线 */
    aip_attr_reg.bits.rx_sd0_sel = 0;
    aip_attr_reg.bits.rx_sd1_sel = 1;
    aip_attr_reg.bits.rx_sd2_sel = 2; /* 2: sd2 */
    aip_attr_reg.bits.rx_sd3_sel = 3; /* 3: sd3 */

    aip_attr_reg.bits.rx_trackmode = 0; /* I2S模式下，左右声道模式控制,默认不处理 */
    aiao_hal_write_reg(aip_inf_attri_reg(chn_id), aip_attr_reg.u32);

    return TD_SUCCESS;
}

static td_void aip_set_ctrl_reg(ot_audio_dev dev_id)
{
    u_rx_dsp_ctrl aip_ctrl_reg;

    aip_ctrl_reg.u32 = aiao_hal_read_reg(aip_ctrl_reg(dev_id));

    /* 接收通道控制寄存器 */
    aip_ctrl_reg.bits.mute_en = 0;
    aip_ctrl_reg.bits.mute_fade_en = 0;
    aip_ctrl_reg.bits.pause_en = 0;
    aip_ctrl_reg.bits.pause_fade_en = 0;
    aip_ctrl_reg.bits.reserved_3 = 0;
    aip_ctrl_reg.bits.volume = 0;
    aip_ctrl_reg.bits.reserved_2 = 0;
    aip_ctrl_reg.bits.fade_in_rate = 0;
    aip_ctrl_reg.bits.fade_out_rate = 0;
    aip_ctrl_reg.bits.reserved_1 = 0;
    aip_ctrl_reg.bits.bypass_en = 0;
    aip_ctrl_reg.bits.rx_enable = 0;
    aip_ctrl_reg.bits.rx_disable_done = 0;
    aip_ctrl_reg.bits.reserved_0 = 0;

    aiao_hal_write_reg(aip_ctrl_reg(dev_id), aip_ctrl_reg.u32);
}

/* 设置AIP属性 */
td_s32 aip_hal_set_dev_attr(ot_audio_dev dev_id, const ot_aio_attr *attr)
{
    td_s32 ret;

    /* check AI attr */
    ret = check_ai_attr(dev_id, attr);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    if (osal_sem_down(&g_sem_for_aio_ctx)) {
        return -ERESTARTSYS;
    }

    /* 配置MUX复用关系 */
    ret = aip_set_mask(dev_id, attr);
    if (ret != TD_SUCCESS) {
        goto fail;
    }

    /* 时钟共用时检查ao的时钟 */
    if ((g_aio_state[dev_id].ao_config == TD_TRUE) && ((attr->clk_share == AIO_CLK_SEL_INSEPARATE) ||
        (check_aip_share_aop_clk_private(dev_id) == TD_TRUE))) {
        ret = aiao_hal_check_aiao_clk(attr, &g_aio_state[dev_id].ao_attr);
        if (ret != TD_SUCCESS) {
            goto fail;
        }
    }

    g_aio_state[dev_id].ai_crg_id = aip_get_bclk_id_private(dev_id, attr);

    /* 配置时钟 */
    ret = aip_set_sys_ctl(dev_id, attr);
    if (ret != TD_SUCCESS) {
        goto fail;
    }

    /* 配置AIP attr寄存器 */
    ret = aip_set_attr_reg(dev_id, attr);
    if (ret != TD_SUCCESS) {
        goto fail;
    }

    /* 配置AIP ctrl寄存器 */
    aip_set_ctrl_reg(dev_id);

    /* 配置DMIC寄存器 */
#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
    if (attr->i2s_type == OT_AIO_I2STYPE_DMIC) {
        ret = aip_hal_set_dmic_attr_private(dev_id, (td_u8 *)g_dmic_base, attr);
        if (ret != TD_SUCCESS) {
            goto fail;
        }
    }
#endif

    ret = memcpy_s(&g_aio_state[dev_id].ai_attr, sizeof(g_aio_state[dev_id].ai_attr), attr, sizeof(*attr));
    if (ret != EOK) {
        ai_err_trace("ai_dev(%d) attr memcpy_s failed with 0x%x.\n", dev_id, ret);
        ret = OT_ERR_AI_ILLEGAL_PARAM;
        goto fail;
    }

    g_aio_state[dev_id].ai_config = TD_TRUE;
    ret = TD_SUCCESS;

fail:
    osal_sem_up(&g_sem_for_aio_ctx);
    return ret;
}

td_s32 aip_hal_clr_ai_attr(ot_ai_chn chn_id)
{
    if (chn_id >= OT_AI_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ai_dev(%d)!\n", chn_id);
        return OT_ERR_AI_ILLEGAL_PARAM;
    }

    if (osal_sem_down(&g_sem_for_aio_ctx)) {
        return -ERESTARTSYS;
    }

    g_aio_state[chn_id].ai_config = TD_FALSE;

    osal_sem_up(&g_sem_for_aio_ctx);

    return TD_SUCCESS;
}

/* 使能中断，清除原始中断，启动设备 */
td_s32 aip_hal_dev_enable(ot_audio_dev dev_id)
{
    td_s32 crg_id = g_aio_state[dev_id].ai_crg_id;

    ai_check_dev_return(dev_id);

    /* 开通子中断使能 */
    aip_hal_set_child_int_mask(dev_id);

    /* 开通顶层中断使能 */
    aip_hal_int_en(dev_id, TD_TRUE);

    /* open blck and ws */
    aiao_crg_enable(crg_id, &(g_aio_state[dev_id].ai_attr));

    g_ai_enable_status[dev_id] = TD_TRUE;

    /* 启动DMA及设备 */
    aip_hal_set_rx_start(dev_id, TD_TRUE);

    return TD_SUCCESS;
}

td_void aip_hal_dev_disable(ot_audio_dev dev_id)
{
    td_u32 cnt = 0;
    td_s32 crg_id = g_aio_state[dev_id].ai_crg_id;

    if (dev_id >= OT_AI_DEV_MAX_NUM || dev_id < 0) {
        aio_err_trace("ai_dev%d is invalid!\n", dev_id);
        return;
    }

    /* 停止DMA及设备 */
    aip_hal_set_rx_start(dev_id, TD_FALSE);

    /* 关闭顶层中断 */
    aip_hal_int_en(dev_id, TD_FALSE);

    /* 清除所有子中断 */
    aip_hal_clr_child_int_all_status(dev_id);

    /* 获取停止完成状态 */
    while (!aip_hal_get_dis_done(dev_id)) {
        if (cnt++ > 100) { /* 100: 循环次数 */
            /* 对逻辑进行复位，再撤销复位 */
            aiao_crg_reset(crg_id);
            aio_err_trace("can't get ai stop flag. ai clock is disable, please check clock!\n");
            break;
        }
        osal_msleep(10); /* 10: 延时时间 */
    }

    aiao_crg_disable(crg_id, &(g_aio_state[dev_id].ai_attr));

    g_ai_enable_status[dev_id] = TD_FALSE;
}

td_void aop_hal_int_en(ot_ao_chn chn_id, td_bool en)
{
    u_aiao_int_ena un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(AIAO_INT_ENA_REG);

    switch (chn_id) {
        case AIO_CHN_ID_0:
            un_tmp.bits.tx_ch0_int_ena = en;
            break;
        case AIO_CHN_ID_1:
            un_tmp.bits.tx_ch1_int_ena = en;
            break;
        case AIO_CHN_ID_2:
            un_tmp.bits.tx_ch2_int_ena = en;
            break;
        default:
            break;
    }

    aiao_hal_write_reg(AIAO_INT_ENA_REG, un_tmp.u32);
}

td_void aop_hal_set_buffer_addr(ot_ao_chn chn_id, td_u64 value)
{
    td_u32 temp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return;
    }

    temp = (td_u32)(value & 0xffffffff);
    aiao_hal_write_reg(aop_buff_saddr_reg(chn_id), temp);

    temp = (td_u32)((value >> 32) & 0xffffffff); /* 32: 要求tx_buff_size是32字节的整数倍. */
    aiao_hal_write_reg(aop_buff_saddr_reg_h(chn_id), temp);
}

td_void aop_hal_set_buffer_size(ot_ao_chn chn_id, td_u32 value)
{
    u_tx_buff_size un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_buff_size_reg(chn_id));

    un_tmp.bits.tx_buff_size = value;

    aiao_hal_write_reg(aop_buff_size_reg(chn_id), un_tmp.u32);
}

td_u32 aop_hal_get_buff_wptr(ot_ao_chn chn_id)
{
    td_u32 status;

    u_tx_buff_wptr un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return 0;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_buff_wptr_reg(chn_id));

    status = un_tmp.bits.tx_buff_wptr;

    return status;
}

td_u32 aop_hal_get_buff_rptr(ot_ao_chn chn_id)
{
    td_u32 status;

    u_tx_buff_rptr un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return 0;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_buff_rptr_reg(chn_id));

    status = un_tmp.bits.tx_buff_rptr;

    return status;
}

td_void aop_hal_set_buff_wptr(ot_ao_chn chn_id, td_u32 value)
{
    u_tx_buff_wptr un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_buff_wptr_reg(chn_id));

    un_tmp.bits.tx_buff_wptr = value;

    aiao_hal_write_reg(aop_buff_wptr_reg(chn_id), un_tmp.u32);
}

td_void aop_hal_set_buff_rptr(ot_ao_chn chn_id, td_u32 value)
{
    u_tx_buff_rptr un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_buff_rptr_reg(chn_id));

    un_tmp.bits.tx_buff_rptr = value;

    aiao_hal_write_reg(aop_buff_rptr_reg(chn_id), un_tmp.u32);
}

td_void aop_hal_set_trans_size(ot_ao_chn chn_id, td_u32 value)
{
    u_tx_trans_size un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_trans_size_reg(chn_id));

    un_tmp.bits.tx_trans_size = value;

    aiao_hal_write_reg(aop_trans_size_reg(chn_id), un_tmp.u32);
}

td_void aop_hal_set_tx_start(ot_ao_chn chn_id, td_bool en)
{
    u_tx_dsp_ctrl un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_ctrl_reg(chn_id));

    un_tmp.bits.tx_enable = en;

    aiao_hal_write_reg(aop_ctrl_reg(chn_id), un_tmp.u32);
}

td_u32 aop_hal_get_dis_done(ot_ao_chn chn_id)
{
    u_tx_dsp_ctrl un_tmp;

    td_u32 status;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return 0;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_ctrl_reg(chn_id));

    status = un_tmp.bits.tx_disable_done;

    return status;
}

td_void aop_hal_set_child_int_mask(ot_ao_chn chn_id)
{
    u_tx_int_ena un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_int_ena_reg(chn_id));
    /* 使能传输完成中断，关闭buf空中断、fifo下溢中断以防止中断风暴 */
    un_tmp.bits.tx_trans_int_ena = 1;
    un_tmp.bits.tx_empty_int_ena = 1;
    un_tmp.bits.tx_alempty_int_ena = 0;
    un_tmp.bits.tx_bfifo_empty_int_ena = 1;
    un_tmp.bits.tx_ififo_empty_int_ena = 1;
    un_tmp.bits.tx_stop_int_ena = 0;
    un_tmp.bits.tx_mfade_int_ena = 0;
    un_tmp.bits.tx_dat_break_int_ena = 0;
    un_tmp.bits.reserved_0 = 0;
    aiao_hal_write_reg(aop_int_ena_reg(chn_id), un_tmp.u32);
}

td_void aop_hal_set_child_int_clr(ot_ao_chn chn_id)
{
    u_tx_int_clr int_mask;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return;
    }

    /* 使用int_raw作为中断状态，防止没有清除到除传输完成中断之外的异常中断状态。 */
    int_mask.u32 = aiao_hal_read_reg(aop_int_raw_reg(chn_id));

    aiao_hal_write_reg(aop_int_clr_reg(chn_id), int_mask.u32);
}

td_u32 aop_hal_get_child_int_all_status(ot_ao_chn chn_id)
{
    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return 0;
    }

    /* 使用int_raw作为中断状态，防止没有获取到除传输完成中断之外的异常中断状态。 */
    return aiao_hal_read_reg(aop_int_raw_reg(chn_id));
}

td_void aop_hal_clr_child_int_all_status(ot_ao_chn chn_id)
{
    u_tx_int_clr int_mask;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return;
    }

    /* 清除使能的所有中断 */
    int_mask.bits.tx_trans_int_clear = 1;
    int_mask.bits.tx_empty_int_clear = 1;
    int_mask.bits.tx_alempty_int_clear = 1;
    int_mask.bits.tx_bfifo_empty_int_clear = 1;
    int_mask.bits.tx_ififo_empty_int_clear = 1;
    int_mask.bits.tx_stop_int_clear = 1;
    int_mask.bits.tx_mfade_int_clear = 1;
    int_mask.bits.tx_dat_break_int_clear = 1;

    aiao_hal_write_reg(aop_int_clr_reg(chn_id), int_mask.u32);
}

/* 清除中断状态位 */
td_s32 aop_hal_clr_int_status(ot_ao_chn chn_id)
{
    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    aop_hal_set_child_int_clr(chn_id);

    return TD_SUCCESS;
}

td_s32 aop_hal_set_track_mode(ot_ao_chn chn_id, ot_audio_track_mode track_mode)
{
    u_tx_if_attri un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (track_mode >= OT_AUDIO_TRACK_BUTT) {
        aio_err_trace("invalid track_mode(%d) in ao_dev(%d).\n", track_mode, chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_inf_attri_reg(chn_id));

    un_tmp.bits.tx_trackmode = track_mode;

    aiao_hal_write_reg(aop_inf_attri_reg(chn_id), un_tmp.u32);

    return TD_SUCCESS;
}

td_s32 aop_hal_get_track_mode(ot_ao_chn chn_id, ot_audio_track_mode *track_mode)
{
    u_tx_if_attri un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (track_mode == TD_NULL) {
        aio_err_trace("ao_dev(%d) track_mode is null!\n", chn_id);
        return OT_ERR_AO_NULL_PTR;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_inf_attri_reg(chn_id));

    *track_mode = un_tmp.bits.tx_trackmode;

    return TD_SUCCESS;
}

td_s32 aop_hal_set_clk_dir(ot_ao_chn chn_id, audio_clkdir clk_dir)
{
    u_i2s_crg_cfg1 i2s_crg_cfg1;
    td_s32 crg_id = g_aio_state[chn_id].ao_crg_id;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (clk_dir >= AUDIO_CLKDIR_BUTT) {
        aio_err_trace("invalid clk_dir(%d) in ao_dev(%d).\n", clk_dir, chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (osal_sem_down(&g_sem_for_aio_ctx)) {
        return -ERESTARTSYS;
    }

    if (g_aio_state[chn_id].ao_config == TD_FALSE) {
        aio_err_trace("ao_dev(%d) should be configured before clk_dir set.\n", chn_id);
        osal_sem_up(&g_sem_for_aio_ctx);
        return OT_ERR_AO_NOT_PERM;
    }

    i2s_crg_cfg1.u32 = aiao_hal_read_reg(aio_i2s_reg_cfg1(crg_id));
    i2s_crg_cfg1.bits.aiao_bclkin_pctrl = clk_dir;
    i2s_crg_cfg1.bits.aiao_bclkout_pctrl = clk_dir;
    aiao_hal_write_reg(aio_i2s_reg_cfg1(crg_id), i2s_crg_cfg1.u32);

    osal_sem_up(&g_sem_for_aio_ctx);
    return TD_SUCCESS;
}

td_s32 aop_hal_get_clk_dir(ot_ao_chn chn_id, audio_clkdir *clk_dir)
{
    u_i2s_crg_cfg1 i2s_crg_cfg1;
    td_s32 crg_id = g_aio_state[chn_id].ao_crg_id;

    ao_check_null_ptr_return(clk_dir);

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    i2s_crg_cfg1.u32 = aiao_hal_read_reg(aio_i2s_reg_cfg1(crg_id));

    *clk_dir = i2s_crg_cfg1.bits.aiao_bclkout_pctrl;

    return TD_SUCCESS;
}

td_s32 aop_hal_set_volume(ot_ao_chn chn_id, td_s32 volume_db)
{
    u_tx_dsp_ctrl un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* 0x7F->6db 0x7E->5db 0x29->-80db 0~0x28静音 */
    if ((volume_db < AOP_MIN_VOLUME) || (volume_db > AOP_MAX_VOLUME)) {
        aio_err_trace("invalid volume(%d) in ao_dev(%d).\n", volume_db, chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_ctrl_reg(chn_id));

    un_tmp.bits.volume = volume_db - AOP_MIN_VOLUME;

    aiao_hal_write_reg(aop_ctrl_reg(chn_id), un_tmp.u32);

    return TD_SUCCESS;
}

td_s32 aop_hal_get_volume(ot_ao_chn chn_id, td_s32 *volume_db)
{
    u_tx_dsp_ctrl un_tmp;

    ao_check_null_ptr_return(volume_db);

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* 0x7F->6db 0x7E->5db 0x29->-80db 0~0x28静音 */
    un_tmp.u32 = aiao_hal_read_reg(aop_ctrl_reg(chn_id));

    *volume_db = (td_s32)un_tmp.bits.volume + AOP_MIN_VOLUME;

    return TD_SUCCESS;
}

td_s32 aop_hal_set_mute(ot_ao_chn chn_id, td_bool mute, const ot_audio_fade *fade)
{
    u_tx_dsp_ctrl un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if ((mute != TD_TRUE) && (mute != TD_FALSE)) {
        aio_err_trace("invalid mute(%d) in ao_dev(%d).\n", mute, chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (fade != TD_NULL) {
        if ((fade->fade != TD_TRUE) && (fade->fade != TD_FALSE)) {
            aio_err_trace("invalid fade(%d) in ao_dev(%d).\n", fade->fade, chn_id);
            return OT_ERR_AO_ILLEGAL_PARAM;
        }

        if ((fade->fade_in_rate >= OT_AUDIO_FADE_RATE_BUTT) || (fade->fade_out_rate >= OT_AUDIO_FADE_RATE_BUTT)) {
            aio_err_trace("invalid fade_in_rate(%d) or fade_out_rate(%d) in ao_dev(%d).\n",
                fade->fade_in_rate, fade->fade_out_rate, chn_id);
            return OT_ERR_AO_ILLEGAL_PARAM;
        }
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_ctrl_reg(chn_id));

    un_tmp.bits.mute_en = mute;

    if (fade != TD_NULL) {
        un_tmp.bits.mute_fade_en = fade->fade;
        un_tmp.bits.fade_in_rate = fade->fade_in_rate;
        un_tmp.bits.fade_out_rate = fade->fade_out_rate;
    }

    aiao_hal_write_reg(aop_ctrl_reg(chn_id), un_tmp.u32);

    return TD_SUCCESS;
}

td_s32 aop_hal_get_mute(ot_ao_chn chn_id, td_bool *mute, ot_audio_fade *fade)
{
    u_tx_dsp_ctrl un_tmp;

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (mute == TD_NULL) {
        aio_err_trace("ao_dev(%d) mute is null!\n", chn_id);
        return OT_ERR_AO_NULL_PTR;
    }

    if (fade == TD_NULL) {
        aio_err_trace("ao_dev(%d) fade is null!\n", chn_id);
        return OT_ERR_AO_NULL_PTR;
    }

    un_tmp.u32 = aiao_hal_read_reg(aop_ctrl_reg(chn_id));

    *mute = un_tmp.bits.mute_en;

    fade->fade = un_tmp.bits.mute_fade_en;
    fade->fade_in_rate = un_tmp.bits.fade_in_rate;
    fade->fade_out_rate = un_tmp.bits.fade_out_rate;

    return TD_SUCCESS;
}

static td_s32 aop_set_switch_tx_bclk(ot_audio_dev dev_id, td_s32 crg_id)
{
    u_aiao_switch_tx_bclk switch_tx_bclk;

    /* 内部bclk选择 */
    switch_tx_bclk.u32 = aiao_hal_read_reg(AOP_SWITCH_TX_BCLK);
    switch (dev_id) {
        case AIO_CHN_ID_0: {
            switch_tx_bclk.bits.inner_bclk_ws_sel_tx_00 = crg_id;
            break;
        }
        case AIO_CHN_ID_1: {
            switch_tx_bclk.bits.inner_bclk_ws_sel_tx_01 = crg_id;
            break;
        }
        case AIO_CHN_ID_2: {
            switch_tx_bclk.bits.inner_bclk_ws_sel_tx_02 = crg_id;
            break;
        }
        default: {
            aio_err_trace("invalid ao_dev(%d).\n", dev_id);
            return OT_ERR_AO_INVALID_DEV_ID;
        }
    }
    aiao_hal_write_reg(AOP_SWITCH_TX_BCLK, switch_tx_bclk.u32);
    return TD_SUCCESS;
}

static td_s32 aop_set_sys_ctl(ot_audio_dev audio_dev_id, const ot_aio_attr *attr)
{
    td_u32 mclk_sel = 0;
    td_u32 lr_clk_sel = 0;
    td_u32 bclk_sel = 0;
    td_u32 mclk_rate_num = 0;
    td_s32 ret;
    aio_type dev_type;
    td_s32 crg_id = g_aio_state[audio_dev_id].ao_crg_id;

    /* get clock value */
    ret = aiao_get_mclk_cfg(aop_get_i2s_clk_attr(audio_dev_id, attr), &mclk_sel, &mclk_rate_num);
    if (ret != TD_SUCCESS) {
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* 根据选用的ATTR刷新dev_type，防止获取fs_bit错误 */
    dev_type = aop_get_i2s_dev_type(audio_dev_id, attr);
    ret = aiao_get_bclk_fsclk_div_cfg(dev_type, aop_get_i2s_clk_attr(audio_dev_id, attr),
        mclk_rate_num, &bclk_sel, &lr_clk_sel);
    if (ret != TD_SUCCESS) {
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* 配置clock */
    ret = aiao_crg_set(crg_id, attr, mclk_sel, bclk_sel, lr_clk_sel);
    if (ret != TD_SUCCESS) {
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* 内部bclk选择,时钟共用的情况 */
    ret = aop_set_switch_tx_bclk(audio_dev_id, crg_id);

    return ret;
}

static td_s32 aop_set_mask(ot_audio_dev audio_dev_id, const ot_aio_attr *attr)
{
    return aop_set_mask_private(audio_dev_id, attr, aiao_hal_get_i2s_mux_reg(AIO_I2S_MUX_TYPE));
}

static td_s32 check_ao_attr_basic(const ot_aio_attr *attr)
{
    /* 主模式下检查采样率 */
    if (aio_is_master_mode(attr->work_mode)) {
        if (check_attr_sample_rate(attr->sample_rate) == TD_FALSE) {
            aio_err_trace("invalid sample_rate(%d).\n", attr->sample_rate);
            return OT_ERR_AO_ILLEGAL_PARAM;
        }
    }

    if ((attr->chn_cnt != AIO_CHN_CNT_1) && (attr->chn_cnt != AIO_CHN_CNT_2) && (attr->chn_cnt != AIO_CHN_CNT_8)) {
        aio_err_trace("invalid chn_cnt(%d).\n", attr->chn_cnt);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (attr->chn_cnt > OT_AO_MAX_CHN_NUM) {
        aio_err_trace("invalid chn_cnt(%d).\n", attr->chn_cnt);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if ((attr->chn_cnt == 1) && (attr->snd_mode == OT_AUDIO_SOUND_MODE_STEREO)) {
        aio_err_trace("when chn_cnt=1, can't use stereo mode.\n");
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* 在pcm模式下，不支持通道数大于等于2的情况 */
    if ((attr->chn_cnt >= AIO_CHN_CNT_2) && aio_is_pcm_mode(attr->work_mode)) {
        aio_err_trace("not support chn_cnt>=2 in pcm.\n");
        return OT_ERR_AO_NOT_SUPPORT;
    }

    /* pcm模式不支持24bit位宽 */
    if ((attr->bit_width == OT_AUDIO_BIT_WIDTH_24) && aio_is_pcm_mode(attr->work_mode)) {
        aio_err_trace("invalid bit_width(%d) in pcm.\n", attr->bit_width);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* 内置codec最大支持2通道输出 */
    if ((attr->i2s_type == OT_AIO_I2STYPE_INNERCODEC) && (attr->chn_cnt > AIO_CHN_CNT_2)) {
        aio_err_trace("invalid chn_cnt(%d) for inner codec.\n", attr->chn_cnt);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if ((attr->i2s_type == OT_AIO_I2STYPE_INNERCODEC) && (attr->work_mode != OT_AIO_MODE_I2S_MASTER)) {
        aio_err_trace("inner codec only support i2s master.\n");
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* 音频输出，I2S模式支持16/24/32bit，PCM模式支持8/16bit */
    if ((attr->bit_width != OT_AUDIO_BIT_WIDTH_16) && (attr->bit_width != OT_AUDIO_BIT_WIDTH_24)) {
        aio_err_trace("invalid bit_width(%d).\n", attr->bit_width);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

static td_s32 check_ao_attr_other(const ot_aio_attr *attr)
{
    /* I2S模式时，音频输出最大支持左右声道共256/384bit */
    if (aio_is_i2s_mode(attr->work_mode)) {
        if (attr->chn_cnt * aio_get_bit_cnt(attr->bit_width) > AIO_FIFO_BITWIDTH_MAX) {
            aio_err_trace("not support chn_cnt(%d)*bit_width(%dbit) in i2s.\n",
                          attr->chn_cnt, aio_get_bit_cnt(attr->bit_width));
            return OT_ERR_AO_ILLEGAL_PARAM;
        }
    } else if (aio_is_pcm_mode(attr->work_mode)) {
        /* PCM模式时，只支持单声道的总共256/384bit */
        if (attr->chn_cnt * aio_get_bit_cnt(attr->bit_width) > AIO_FIFO_BITWIDTH_MAX) {
            aio_err_trace("not support chn_cnt(%d)*bit_width(%dbit) in pcm.\n",
                          attr->chn_cnt, aio_get_bit_cnt(attr->bit_width));
            return OT_ERR_AO_ILLEGAL_PARAM;
        }
    }

    if (attr->work_mode >= OT_AIO_MODE_BUTT) {
        aio_err_trace("invalid work_mode(%d).\n", attr->work_mode);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }
    if (attr->snd_mode >= OT_AUDIO_SOUND_MODE_BUTT) {
        aio_err_trace("invalid snd_mode(%d).\n", attr->snd_mode);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }
    if ((attr->frame_num > OT_MAX_AUDIO_FRAME_NUM) || (attr->frame_num < 2)) { /* 2: 最小frame */
        aio_err_trace("invalid frame_num(%d).\n", attr->frame_num);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }
    if ((attr->point_num_per_frame > OT_MAX_AO_POINT_NUM) || (attr->point_num_per_frame < OT_MIN_AUDIO_POINT_NUM)) {
        aio_err_trace("invalid points(%d).\n", attr->point_num_per_frame);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }
    if ((attr->expand_flag != 0) && (attr->expand_flag != OT_AI_EXPAND) && (attr->expand_flag != OT_AI_CUT)) {
        aio_err_trace("invalid expand_flag(%d).\n", attr->expand_flag);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }
    if ((attr->clk_share != AIO_CLK_SEL_SEPARATE) && (attr->clk_share != AIO_CLK_SEL_INSEPARATE)) {
        aio_err_trace("invalid clk_share(%d).\n", attr->clk_share);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if ((attr->i2s_type != OT_AIO_I2STYPE_INNERCODEC) && (attr->i2s_type != OT_AIO_I2STYPE_INNERHDMI) &&
        (attr->i2s_type != OT_AIO_I2STYPE_EXTERN)) {
        aio_err_trace("invalid i2s_type(%d).\n", attr->i2s_type);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    return TD_SUCCESS;
}

td_s32 check_ao_attr(ot_ao_chn chn_id, const ot_aio_attr *attr)
{
    td_s32 ret;

    /* 检测attr基础参数 */
    ret = check_ao_attr_basic(attr);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 检测attr其它参数 */
    ret = check_ao_attr_other(attr);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 检测芯片的私有参数 */
    ret = check_ao_attr_private(chn_id, attr);

    return ret;
}

static td_s32 aop_set_attr_reg_tx_mode(const ot_aio_attr *attr, u_tx_if_attri *aop_attr_reg)
{
    /* 设置工作模式 */
    if ((attr->work_mode == OT_AIO_MODE_I2S_SLAVE) ||
        (attr->work_mode == OT_AIO_MODE_I2S_MASTER)) {
        aop_attr_reg->bits.tx_mode = 0; /* I2S mode */
        aop_attr_reg->bits.tx_sd_offset = 0;
    } else if ((attr->work_mode == OT_AIO_MODE_PCM_SLAVE_STD) ||
               (attr->work_mode == OT_AIO_MODE_PCM_MASTER_STD)) {
        aop_attr_reg->bits.tx_mode = 1; /* PCM standard mode */
        aop_attr_reg->bits.tx_sd_offset = 1;
    } else if ((attr->work_mode == OT_AIO_MODE_PCM_SLAVE_NON_STD) ||
               (attr->work_mode == OT_AIO_MODE_PCM_MASTER_NON_STD)) {
        aop_attr_reg->bits.tx_mode = 1; /* PCM non standard mode */
        aop_attr_reg->bits.tx_sd_offset = 0;
    } else {
        return OT_ERR_AO_NOT_SUPPORT;
    }

    return TD_SUCCESS;
}

static td_s32 aop_set_attr_reg_tx_i2s_precision(const ot_aio_attr *attr, u_tx_if_attri *aop_attr_reg)
{
    /* 采样精度设置 */
    if (attr->bit_width == OT_AUDIO_BIT_WIDTH_8) {
        aop_attr_reg->bits.tx_i2s_precision = 0x0;
    } else if (attr->bit_width == OT_AUDIO_BIT_WIDTH_16) {
        aop_attr_reg->bits.tx_i2s_precision = 0x1;
    } else if (attr->bit_width == OT_AUDIO_BIT_WIDTH_24) {
        aop_attr_reg->bits.tx_i2s_precision = 0x2; /* 2: 24bit */
    } else {
        return OT_ERR_AO_NOT_SUPPORT;
    }

    return TD_SUCCESS;
}

static td_s32 aop_set_attr_reg(ot_ao_chn chn_id, const ot_aio_attr *attr)
{
    td_s32 ret;
    u_tx_if_attri aop_attr_reg;
    td_u8 tx_sd;

    aop_attr_reg.u32 = aiao_hal_read_reg(aop_inf_attri_reg(chn_id));

    aop_attr_reg.bits.tx_underflow_ctrl = 1; /* 没有数据时默认发送最后一个采样点 */
    aop_attr_reg.bits.reserved_0 = 0;

    /* 设置工作模式 */
    if (aop_set_attr_reg_tx_mode(attr, &aop_attr_reg) != TD_SUCCESS) {
        return OT_ERR_AO_NOT_SUPPORT;
    }

    /* 设置通道数目, 发送通道时分复用无效 */
    aop_attr_reg.bits.tx_multislot_en = 0;
    if (attr->chn_cnt == AIO_CHN_CNT_1) {
        aop_attr_reg.bits.tx_ch_num = 0x0;
    } else if (attr->chn_cnt == AIO_CHN_CNT_2) {
        aop_attr_reg.bits.tx_ch_num = 0x1;
    } else if (attr->chn_cnt == AIO_CHN_CNT_8) {
        /* 时分复用有效 */
        if (AOP_SUPPORT_MULTI_SLOT == TD_TRUE) {
            aop_attr_reg.bits.tx_multislot_en = 1;
        }
        aop_attr_reg.bits.tx_ch_num = 0x3; /* 3: Normal模式多根sd线的8chn，TDM模式8chn */
    } else {
        return OT_ERR_AO_NOT_SUPPORT;
    }

    /* 采样精度设置 */
    ret = aop_set_attr_reg_tx_i2s_precision(attr, &aop_attr_reg);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    /* 数据源选择 */
    tx_sd = aop_get_tx_sd_private(chn_id, attr);
    aop_attr_reg.bits.tx_sd_source_sel = tx_sd; /* TX PORT */

    /* sd0-sd3 输入数据线 */
    aop_attr_reg.bits.tx_sd0_sel = 0;
    aop_attr_reg.bits.tx_sd1_sel = 1;
    aop_attr_reg.bits.tx_sd2_sel = 2; /* 2: sd2 */
    aop_attr_reg.bits.tx_sd3_sel = 3; /* 3: sd3 */

    aop_attr_reg.bits.tx_trackmode = 0; /* I2S模式下，左右声道模式控制,默认不处理 */
    aiao_hal_write_reg(aop_inf_attri_reg(chn_id), aop_attr_reg.u32);

    return TD_SUCCESS;
}

static td_void aop_set_ctrl_reg(ot_ao_chn chn_id)
{
    u_tx_dsp_ctrl aop_ctrl_reg;
    aop_ctrl_reg.u32 = aiao_hal_read_reg(aop_ctrl_reg(chn_id));

    /* 发送控制寄存器 */
    aop_ctrl_reg.bits.mute_en = 0;
    aop_ctrl_reg.bits.mute_fade_en = 0;
    aop_ctrl_reg.bits.reserved_3 = 0;
    aop_ctrl_reg.bits.volume = 0x79; /* 0db */
    aop_ctrl_reg.bits.reserved_2 = 0;
    aop_ctrl_reg.bits.fade_in_rate = 0;
    aop_ctrl_reg.bits.fade_out_rate = 0;
    aop_ctrl_reg.bits.reserved_1 = 0;
    aop_ctrl_reg.bits.bypass_en = 0;
    aop_ctrl_reg.bits.tx_enable = 0;
    aop_ctrl_reg.bits.reserved_0 = 0;

    aiao_hal_write_reg(aop_ctrl_reg(chn_id), aop_ctrl_reg.u32);
}

td_s32 aop_hal_set_dev_attr(ot_ao_chn chn_id, const ot_aio_attr *attr)
{
    td_s32 ret;
    ot_aio_attr *ai_attr = TD_NULL;

    ao_check_null_ptr_return(attr);

    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    /* check AO attr */
    ret = check_ao_attr(chn_id, attr);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    if (osal_sem_down(&g_sem_for_aio_ctx)) {
        return -ERESTARTSYS;
    }

    /* 配置MUX复用关系 */
    ret = aop_set_mask(chn_id, attr);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&g_sem_for_aio_ctx);
        return ret;
    }

    /* 时钟共用时检查ai的时钟 */
    if ((attr->clk_share == AIO_CLK_SEL_INSEPARATE) && (g_aio_state[chn_id].ai_config == TD_TRUE)) {
        ai_attr = &g_aio_state[chn_id].ai_attr;
        ret = aiao_hal_check_aiao_clk(ai_attr, attr);
        if (ret != TD_SUCCESS) {
            osal_sem_up(&g_sem_for_aio_ctx);
            return OT_ERR_AO_ILLEGAL_PARAM;
        }
    }

    g_aio_state[chn_id].ao_crg_id = aop_get_bclk_id_private(chn_id, attr);

    /* 配置时钟 */
    ret = aop_set_sys_ctl(chn_id, attr);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&g_sem_for_aio_ctx);
        return ret;
    }

    /* 配置AOP attr寄存器 */
    ret = aop_set_attr_reg(chn_id, attr);
    if (ret != TD_SUCCESS) {
        osal_sem_up(&g_sem_for_aio_ctx);
        return ret;
    }

    /* 配置AOP ctrl寄存器 */
    aop_set_ctrl_reg(chn_id);

    ret = memcpy_s(&g_aio_state[chn_id].ao_attr, sizeof(g_aio_state[chn_id].ao_attr), attr, sizeof(*attr));
    if (ret != EOK) {
        ao_err_trace("ao_dev(%d) attr memcpy_s failed with 0x%x.\n", chn_id, ret);
        osal_sem_up(&g_sem_for_aio_ctx);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    g_aio_state[chn_id].ao_config = TD_TRUE;

    osal_sem_up(&g_sem_for_aio_ctx);

    return TD_SUCCESS;
}

td_s32 aop_hal_clr_ao_attr(ot_ao_chn chn_id)
{
    if (chn_id >= OT_AO_DEV_MAX_NUM || chn_id < 0) {
        aio_err_trace("invalid ao_dev(%d)!\n", chn_id);
        return OT_ERR_AO_ILLEGAL_PARAM;
    }

    if (osal_sem_down(&g_sem_for_aio_ctx)) {
        return -ERESTARTSYS;
    }

    g_aio_state[chn_id].ao_config = TD_FALSE;

    osal_sem_up(&g_sem_for_aio_ctx);

    return TD_SUCCESS;
}

/* 使能中断，清除原始中断，启动设备 */
td_s32 aop_hal_dev_enable(ot_ao_chn chn_id)
{
    td_s32 crg_id = g_aio_state[chn_id].ao_crg_id;

    /* 开通子中断使能 */
    aop_hal_set_child_int_mask(chn_id);

    /* 开通顶层中断使能 */
    aop_hal_int_en(chn_id, TD_TRUE);

    /* open blck and ws */
    aiao_crg_enable(crg_id, &(g_aio_state[chn_id].ao_attr));

    /* 启动DMA及设备 */
    aop_hal_set_tx_start(chn_id, TD_TRUE);

    g_ao_enable_status[chn_id] = TD_TRUE;

    return TD_SUCCESS;
}

td_void aop_hal_dev_disable(ot_ao_chn chn_id)
{
    td_u32 cnt = 0;
    td_s32 crg_id = g_aio_state[chn_id].ao_crg_id;

    /* 停止DMA及设备 */
    aop_hal_set_tx_start(chn_id, TD_FALSE);

    /* 关闭顶层中断 */
    aop_hal_int_en(chn_id, TD_FALSE);

    /* 清除所有子中断状态 */
    aop_hal_clr_child_int_all_status(chn_id);

    /* 获取停止完成状态 */
    while (!aop_hal_get_dis_done(chn_id)) {
        if (cnt++ > 100) { /* 100: 循环次数 */
            /* 对逻辑进行复位关闭时钟，再打开时钟并撤销复位 */
            aiao_crg_reset(crg_id);
            aio_err_trace("can't get ao stop flag. ao clock is disable, please check clock!\n");
            break;
        }
        osal_msleep(10); /* 10: 延时时间 */
    }

    aiao_crg_disable(crg_id, &(g_aio_state[chn_id].ao_attr));

    g_ao_enable_status[chn_id] = TD_FALSE;
}

td_s32 aop_hal_get_int_status(ot_ao_chn chn_id, td_u32 *int_status)
{
    ao_check_null_ptr_return(int_status);

    *int_status = aop_hal_get_child_int_all_status(chn_id);
    g_ao_interrupt_raw[chn_id] = *int_status;

    return TD_SUCCESS;
}

static td_s32 aop_hal_get_tx_multislot(td_bool *multislot_enable)
{
    if (multislot_enable == TD_NULL) {
        aio_err_trace("enable is null!\n");
        return OT_ERR_AIO_NULL_PTR;
    }

    *multislot_enable = AOP_SUPPORT_MULTI_SLOT;
    return TD_SUCCESS;
}

td_s32 aiao_init(void *p)
{
    td_u32 id;
    td_s32 ret;

    ot_unused(p);

    if (g_aio_cur_state == AIO_STATE_STARTED) {
        aio_info_trace("init aio again!\n");
        return TD_SUCCESS;
    }
    if (g_aio_cur_state == AIO_STATE_STOPING) {
        aio_err_trace("aio is busy now!\n");
        return OT_ERR_AIO_BUSY;
    }

    ret = aiao_hal_sys_init();
    if (ret != TD_SUCCESS) {
        aio_err_trace("init aio hal failed!\n");
        return OT_ERR_AIO_NOT_READY;
    }

    for (id = 0; id < OT_AIO_MAX_NUM; id++) {
        g_aio_state[id].ai_config = TD_FALSE;
        g_aio_state[id].ao_config = TD_FALSE;
        g_aio_state[id].initialized = TD_TRUE;
        g_aio_state[id].ai_crg_id = AIO_CRG_ID_INVALID;
        g_aio_state[id].ao_crg_id = AIO_CRG_ID_INVALID;
    }

    for (id = 0; id < AIO_CRG_NUM; id++) {
        g_i2s_crg_state[id].enable = TD_FALSE;
        g_i2s_crg_state[id].use_cnt = 0;
    }

    g_aio_cur_state = AIO_STATE_STARTED;

    return TD_SUCCESS;
}

td_void aiao_exit(void)
{
    td_u32 id;

    if (g_aio_cur_state == AIO_STATE_STOPED) {
        return;
    }

    aiao_hal_sys_deinit();

    for (id = 0; id < AIO_CRG_NUM; id++) {
        g_i2s_crg_state[id].enable = TD_FALSE;
        g_i2s_crg_state[id].use_cnt = 0;
    }

    for (id = 0; id < OT_AIO_MAX_NUM; id++) {
        g_aio_state[id].ai_config = TD_FALSE;
        g_aio_state[id].ao_config = TD_FALSE;
        g_aio_state[id].initialized = TD_FALSE;
        g_aio_state[id].ai_crg_id = AIO_CRG_ID_INVALID;
        g_aio_state[id].ao_crg_id = AIO_CRG_ID_INVALID;
    }

    g_aio_cur_state = AIO_STATE_STOPED;
}

static td_void aiao_notify(mod_notice_id notice)
{
    ot_unused(notice);
    g_aio_cur_state = AIO_STATE_STOPING;

    return;
}

static td_void aiao_query_state(mod_state *state)
{
    if (osal_atomic_read(&g_aio_user_ref) == 0) {
        *state = MOD_STATE_FREE;
    } else {
        *state = MOD_STATE_BUSY;
    }

    return;
}

static td_u32 aiao_get_ver_magic(td_void)
{
    return VERSION_MAGIC;
}

td_void aip_hal_set_ai_isr(fn_aio_callback pf_callback)
{
    g_aio_ctx.pfn_ai_isr_callback = pf_callback;
}

td_void aop_hal_set_ao_isr(fn_aio_callback pf_callback)
{
    g_aio_ctx.pfn_ao_isr_callback = pf_callback;
}

td_s32 aip_hal_set_acodec_gain(td_s32 gain)
{
    return aip_hal_set_acodec_gain_private(gain, (td_u8 *)g_reg_acodec_base);
}

td_s32 aip_hal_get_acodec_gain(td_s32 *gain)
{
    return aip_hal_get_acodec_gain_private(gain, (td_u8 *)g_reg_acodec_base);
}

/* 设置软件差分方案使能状态 */
td_s32 aip_hal_set_acodec_soft_diff(td_bool enable)
{
    if (enable != TD_TRUE && enable != TD_FALSE) {
        aio_err_trace("invalid enable(%d)!\n", enable);
        return OT_ERR_AIO_ILLEGAL_PARAM;
    }
    g_soft_differential = enable;
    return TD_SUCCESS;
}

/* 获取软件差分方案使能状态 */
td_s32 aip_hal_get_acodec_soft_diff(td_bool *enable)
{
    if (enable == TD_NULL) {
        aio_err_trace("enable is null!\n");
        return OT_ERR_AIO_NULL_PTR;
    }
    *enable = g_soft_differential;
    return TD_SUCCESS;
}

/* 获取acodec输入选择是否为IN_D模式 */
td_s32 aip_hal_get_acodec_mixer_in_diff(td_bool *in_diff)
{
#ifdef CONFIG_OT_ACODEC_DIFF_SOFT_INVERT
    if (in_diff == TD_NULL) {
        aio_err_trace("in_diff is null!\n");
        return OT_ERR_AIO_NULL_PTR;
    }

    aip_hal_get_acodec_mixer_in_diff_private(in_diff, (td_u8 *)g_reg_acodec_base);

    return TD_SUCCESS;
#else
    aio_err_trace("not support get acodec mixer in_diff!\n");
    return OT_ERR_AI_NOT_PERM;
#endif
}

td_s32 aip_hal_set_dmic_gain(ot_audio_dev ai_dev, td_s32 gain)
{
#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
    return aip_hal_set_dmic_gain_private(ai_dev, gain, (td_u8 *)g_dmic_base);
#else
    aio_err_trace("not support set dmic gain!\n");
    return OT_ERR_AI_NOT_SUPPORT;
#endif
}

td_s32 aip_hal_get_dmic_gain(ot_audio_dev ai_dev, td_s32 *gain)
{
#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
    return aip_hal_get_dmic_gain_private(ai_dev, gain, (td_u8 *)g_dmic_base);
#else
    aio_err_trace("not support get dmic gain!\n");
    return OT_ERR_AI_NOT_SUPPORT;
#endif
}

static aio_export_func g_export_funcs = {
    .pfn_set_ai_attr = aip_hal_set_dev_attr,
    .pfn_enable_ai_dev = aip_hal_dev_enable,
    .pfn_disable_ai_dev = aip_hal_dev_disable,
    .pfn_set_ai_dev_buf_rptr = aip_hal_set_buff_rptr,
    .pfn_get_ai_dev_buf_rptr = aip_hal_get_buff_rptr,
    .pfn_set_ai_dev_buf_wptr = aip_hal_set_buff_wptr,
    .pfn_get_ai_dev_buf_wptr = TD_NULL,
    .pfn_set_ai_dev_buf_addr = aip_hal_set_buffer_addr,
    .pfn_set_ai_dev_buf_size = aip_hal_set_buffer_size,
    .pfn_set_ai_dev_trans_size = aip_hal_set_trans_size,
    .pfn_get_ai_int_status = aip_hal_get_int_status,
    .pfn_clr_ai_int_status = aip_hal_clr_int_status,
    .pfn_set_ai_isr = aip_hal_set_ai_isr,
    .pfn_clr_ai_attr = aip_hal_clr_ai_attr,
    .pfn_set_ai_track_mode = aip_hal_set_track_mode,
    .pfn_get_ai_track_mode = aip_hal_get_track_mode,
    .pfn_set_ai_clk_dir = aip_hal_set_clk_dir,
    .pfn_get_ai_clk_dir = aip_hal_get_clk_dir,

    .pfn_set_acodec_gain = aip_hal_set_acodec_gain,
    .pfn_get_acodec_gain = aip_hal_get_acodec_gain,
    .pfn_set_acodec_soft_diff = aip_hal_set_acodec_soft_diff,
    .pfn_get_acodec_soft_diff = aip_hal_get_acodec_soft_diff,
    .pfn_get_acodec_mixer_in_diff = aip_hal_get_acodec_mixer_in_diff,
    .pfn_set_ai_dmic_gain = aip_hal_set_dmic_gain,
    .pfn_get_ai_dmic_gain = aip_hal_get_dmic_gain,

    .pfn_set_ao_attr = aop_hal_set_dev_attr,
    .pfn_enable_ao_dev = aop_hal_dev_enable,
    .pfn_disable_ao_dev = aop_hal_dev_disable,
    .pfn_set_ao_dev_buf_wptr = aop_hal_set_buff_wptr,
    .pfn_get_ao_dev_buf_wptr = aop_hal_get_buff_wptr,
    .pfn_set_ao_dev_buf_rptr = aop_hal_set_buff_rptr,
    .pfn_get_ao_dev_buf_rptr = aop_hal_get_buff_rptr,
    .pfn_set_ao_dev_buf_addr = aop_hal_set_buffer_addr,
    .pfn_set_ao_dev_buf_size = aop_hal_set_buffer_size,
    .pfn_set_ao_dev_trans_size = aop_hal_set_trans_size,
    .pfn_get_ao_int_status = aop_hal_get_int_status,
    .pfn_clr_ao_int_status = aop_hal_clr_int_status,
    .pfn_set_ao_isr = aop_hal_set_ao_isr,
    .pfn_clr_ao_attr = aop_hal_clr_ao_attr,
    .pfn_set_ao_track_mode = aop_hal_set_track_mode,
    .pfn_get_ao_track_mode = aop_hal_get_track_mode,
    .pfn_set_ao_clk_dir = aop_hal_set_clk_dir,
    .pfn_get_ao_clk_dir = aop_hal_get_clk_dir,
    .pfn_set_ao_mute = aop_hal_set_mute,
    .pfn_get_ao_mute = aop_hal_get_mute,
    .pfn_set_ao_volume = aop_hal_set_volume,
    .pfn_get_ao_volume = aop_hal_get_volume,
    .pfn_get_ao_tx_multislot = aop_hal_get_tx_multislot,
};

static umap_module g_aio_module = {
    .mod_id = OT_ID_AIO,
    .mod_name = "aio",

    .pfn_init = aiao_init,
    .pfn_exit = aiao_exit,
    .pfn_query_state = aiao_query_state,
    .pfn_notify = aiao_notify,
    .pfn_ver_checker = aiao_get_ver_magic,

    .export_funcs = &g_export_funcs,
    .data = TD_NULL,
};

static inline int aio_interrupt_route(td_s32 irq, td_void *dev_id)
{
    td_u32 top_int_status = aiao_hal_get_int_status();
    ot_unused(irq);
    ot_unused(dev_id);

    if (g_aio_ctx.pfn_ai_isr_callback != TD_NULL) {
        if (top_int_status & AIAO_INT_AIP0_MASK) {
            g_aio_ctx.pfn_ai_isr_callback(0); /* AIP通道0 */
        }

        if (top_int_status & AIAO_INT_AIP1_MASK) {
            g_aio_ctx.pfn_ai_isr_callback(1); /* AIP通道1 */
        }

        if (top_int_status & AIAO_INT_AIP2_MASK) {
            g_aio_ctx.pfn_ai_isr_callback(2); /* AIP通道2 */
        }
    }

    if (g_aio_ctx.pfn_ao_isr_callback != TD_NULL) {
        if (top_int_status & AIAO_INT_AOP0_MASK) {
            g_aio_ctx.pfn_ao_isr_callback(0); /* AOP通道0 */
        }

        if (top_int_status & AIAO_INT_AOP1_MASK) {
            g_aio_ctx.pfn_ao_isr_callback(1); /* AOP通道1 */
        }

        if (top_int_status & AIAO_INT_AOP2_MASK) {
            g_aio_ctx.pfn_ao_isr_callback(2); /* AOP通道2 */
        }
    }

    return OSAL_IRQ_HANDLED;
}

static osal_dev *g_aiao_umap_dev = TD_NULL;

static unsigned int aiao_poll(osal_poll *poll, void *data)
{
    ot_unused(poll);
    ot_unused(data);
    return TD_SUCCESS;
}

static int aiao_ioctl_set_mod_param(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    aio_check_null_ptr_return(arg);
    ot_unused(private_data);

    return aiao_hal_set_mod_param((ot_audio_mod_param *)arg);
}

static int aiao_ioctl_get_mod_param(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    aio_check_null_ptr_return(arg);
    ot_unused(private_data);

    return aiao_hal_get_mod_param((ot_audio_mod_param *)arg);
}

static int aiao_ioctl_get_vendor_id(unsigned int cmd, void *arg, void *private_data)
{
    ot_unused(cmd);
    aio_check_null_ptr_return(arg);
    ot_unused(private_data);

    return aiao_hal_get_vendor_id((td_u32 *)arg);
}

static osal_ioctl_cmd g_aiao_ioctl_cmd_list[] = {
    { AIAO_SETMODPARAM, aiao_ioctl_set_mod_param },
    { AIAO_GETMODPARAM, aiao_ioctl_get_mod_param },
    { AIAO_GET_VENDOR_ID, aiao_ioctl_get_vendor_id },
};

static int aiao_open(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static int aiao_close(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static osal_fileops g_aiao_fops = {
    .open = aiao_open,
    .release = aiao_close,
    .poll = aiao_poll,
    .cmd_list = g_aiao_ioctl_cmd_list,
    .cmd_cnt = sizeof(g_aiao_ioctl_cmd_list) / sizeof(g_aiao_ioctl_cmd_list[0]),
};

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
td_s32 aiao_proc_show(struct osal_proc_dir_entry *s)
{
    ot_unused(s);
    return TD_SUCCESS;
}
#endif

static td_void aiao_init_tx_sd(td_void)
{
    td_u32 tx_port;
    u_tx_if_attri aop_attr_reg;

    /* 规避TX默认数据源全部为TX0的逻辑缺陷，否则TX1、TX2等PORT会默认出TX0的数据 */
    for (tx_port = 0; tx_port < OT_AO_DEV_MAX_NUM; tx_port++) {
        aop_attr_reg.u32 = aiao_hal_read_reg(aop_inf_attri_reg(tx_port));
        aop_attr_reg.bits.tx_sd_source_sel = tx_port & 0xff;
        aiao_hal_write_reg(aop_inf_attri_reg(tx_port), aop_attr_reg.u32);
    }
}

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
static td_s32 aiao_suspend(void *private_data)
{
    ot_unused(private_data);
    return TD_SUCCESS;
}

static td_s32 aiao_resume(void *private_data)
{
    ot_unused(private_data);
    if (g_aio_base == TD_NULL) {
        aio_err_trace("aiao resume : io not remap yet.\n");
        return TD_FAILURE;
    }
    aiao_module_init_private((td_u8 *)g_aio_base);
    return TD_SUCCESS;
}

static osal_pmops g_aiao_pmops = {
    .pm_suspend = aiao_suspend,
    .pm_resume = aiao_resume,
};
#endif

static td_s32 aiao_module_register_process(td_void)
{
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_proc_entry *sub_proc = TD_NULL;

    /* create proc interface */
    sub_proc = osal_create_proc_entry(PROC_ENTRY_AIO, TD_NULL);
    if (sub_proc == TD_NULL) {
        aio_err_trace("aio create proc failed\n");
        return TD_FAILURE;
    }
    sub_proc->read = aiao_proc_show;
#endif

    g_aiao_umap_dev = osal_dev_create(UMAP_DEVNAME_AIO_BASE);
    if (g_aiao_umap_dev == TD_NULL) {
        aio_err_trace("aio create dev failed!\n");
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_AIO, TD_NULL);
#endif
        return TD_FAILURE;
    }
#ifdef CONFIG_OT_SYS_KOL_SUPPORT
    g_aiao_umap_dev->pmops = &g_aiao_pmops;
#endif
    g_aiao_umap_dev->fops = &g_aiao_fops;
    g_aiao_umap_dev->minor = UMAP_AIO_MINOR_BASE;
    if (osal_dev_register(g_aiao_umap_dev) != TD_SUCCESS) {
        aio_err_trace("aio register dev failed!\n");
        osal_dev_destroy(g_aiao_umap_dev);
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_AIO, TD_NULL);
#endif
        g_aiao_umap_dev = TD_NULL;
        return TD_FAILURE;
    }

    if (cmpi_register_module(&g_aio_module)) {
        aio_err_trace("aio register mod failed!\n");
        osal_dev_unregister(g_aiao_umap_dev);
        osal_dev_destroy(g_aiao_umap_dev);
#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
        osal_remove_proc_entry(PROC_ENTRY_AIO, TD_NULL);
#endif
        g_aiao_umap_dev = TD_NULL;
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_void aiao_module_unregister_process(td_void)
{
    cmpi_unregister_module(OT_ID_AIO);

    if (g_aiao_umap_dev != TD_NULL) {
        osal_dev_unregister(g_aiao_umap_dev);
        osal_dev_destroy(g_aiao_umap_dev);
        g_aiao_umap_dev = TD_NULL;
    }

#ifdef CONFIG_OT_PROC_SHOW_SUPPORT
    osal_remove_proc_entry(PROC_ENTRY_AIO, TD_NULL);
#endif
}

static td_s32 aiao_module_init_clk(td_void)
{
    ot_mpp_chn mpp_chn = {0};
    td_bool reset = TD_FALSE;
    td_bool clk_en = TD_TRUE;

    /* AIAO源头时钟选择 */
    if (aiao_hal_set_clk_sel(AIO_DEFAULT_CLK_SEL) != TD_SUCCESS) {
        aio_err_trace("select clk failed.\n");
        return TD_FAILURE;
    }

    /* AIAO解除复位 */
    if ((ckfn_sys_entry() == TD_FALSE) || (ckfn_sys_drv_ioctrl() == TD_FALSE)) {
        aio_err_trace("sys mod may not be loaded!\n");
        return TD_FAILURE;
    }

    mpp_chn.mod_id = OT_ID_AIO;
    mpp_chn.dev_id = 0;
    call_sys_drv_ioctrl(&mpp_chn, SYS_AIO_CLK_EN, &clk_en);
    call_sys_drv_ioctrl(&mpp_chn, SYS_AIO_RESET_SEL, &reset);

#ifdef CONFIG_OT_ACODEC_SUPPORT
    call_sys_drv_ioctrl(&mpp_chn, SYS_ACODEC_APB_CLK_EN, &clk_en);
    call_sys_drv_ioctrl(&mpp_chn, SYS_ACODEC_RESET_SEL, &reset);
#endif

#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
    call_sys_drv_ioctrl(&mpp_chn, SYS_DMIC_CLK_EN, &clk_en);
    call_sys_drv_ioctrl(&mpp_chn, SYS_DMIC_RESET_SEL, &reset);
#endif

    return TD_SUCCESS;
}

int aiao_module_init(void)
{
    u_aiao_int_ena un_tmp;

    if (aiao_reg_addr_init() != TD_SUCCESS) {
        return TD_FAILURE;
    }

    if (ab_module_init() != TD_SUCCESS) {
        return TD_FAILURE;
    }

    /* 注册proc,device,module */
    if (aiao_module_register_process() != TD_SUCCESS) {
        (td_void)ab_module_exit();
        return TD_FAILURE;
    }

    /* 关闭顶层中断。如果开启开机声音，此处需要关闭AO中断，否则加载会挂死 */
    un_tmp.u32 = 0x0;
    aiao_hal_write_reg(AIAO_INT_ENA_REG, un_tmp.u32);

    if (aiao_module_init_clk() != TD_SUCCESS) {
        aiao_module_unregister_process();
        (td_void)ab_module_exit();
        return TD_FAILURE;
    }

    /* 初始化TX PORT的数据源 */
    aiao_init_tx_sd();

    /* 配置AIAO Outstanding能力及低功耗等操作 */
    aiao_module_init_private((td_u8 *)g_aio_base);

#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
    /* 配置DMIC */
    aiao_module_init_dmic_private((td_u8 *)g_dmic_base);
#endif

    /* 注册中断调用 */
    if (osal_irq_request(g_aiao_irq, aio_interrupt_route, TD_NULL, "AIO interrupt", aio_interrupt_route)) {
        aio_err_trace("request aio_irq(%d) failed!\n", g_aiao_irq);
        aiao_module_unregister_process();
        (td_void)ab_module_exit();
        return TD_FAILURE;
    }

    osal_sem_init(&g_sem_for_aio_ctx, 1);
    osal_atomic_set(&g_aio_user_ref, 0);
    osal_printk("load aio.ko ....OK!\n");

    return TD_SUCCESS;
}

void aiao_module_exit(void)
{
    ot_mpp_chn mpp_chn = {0};
    td_bool reset = TD_TRUE;
    td_bool clk_en = TD_FALSE;

    /* 低功耗策略，模块卸载时复位所有AIO */
    mpp_chn.mod_id = OT_ID_AIO;
    mpp_chn.dev_id = 0;
    if ((ckfn_sys_entry() == TD_TRUE) && (ckfn_sys_drv_ioctrl() == TD_TRUE)) {
        call_sys_drv_ioctrl(&mpp_chn, SYS_AIO_RESET_SEL, &reset);
        call_sys_drv_ioctrl(&mpp_chn, SYS_AIO_CLK_EN, &clk_en);
    }

    osal_irq_free(g_aiao_irq, aio_interrupt_route);

    osal_sem_destroy(&g_sem_for_aio_ctx);

    aiao_module_unregister_process();

    (td_void)ab_module_exit();

    aiao_reg_addr_deinit();
    osal_printk("unload aio.ko ....OK!\n");

    return;
}
