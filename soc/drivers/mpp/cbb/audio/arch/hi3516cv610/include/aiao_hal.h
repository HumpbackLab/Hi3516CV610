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

#ifndef AIAO_HAL_H
#define AIAO_HAL_H

#include "aiao_hal_comm.h"

#define AUDIO_CODEC_PGA_REG   0x00
#define AUDIO_CODEC_BOOST_REG 0x04
#define AUDIO_CODEC_PGA_STEP 2
#define AUDIO_CODEC_PGA_MAX 30
#define AUDIO_CODEC_BOOST_STEP 20
#define AUDIO_CODEC_MIXER_REG 0x00

#define AUDIO_AIO_I2S_MUX_REG 0x6c

#define AIO_FIFO_BITWIDTH_MAX 64

#define AIO_I2S_MUX_TYPE I2S_MUX_AIAO

#define SYS_CTRL_VENDOR_ID_REG 0x0EEC

/* DDR缓存 高32位地址 */
#define aip_buff_saddr_reg_h(n)   (0x107C + 0x100 * (n)) /* 接收通道的DDR缓存起始地址寄存器(高32位) */
#define aop_buff_saddr_reg_h(m)   (0x207C + 0x100 * (m)) /* 发送通道的DDR缓存起始地址寄存器(高32位) */

/* HI3516CV610默认使用整数分频的786.432MHz PLL */
#define AIO_DEFAULT_CLK_SEL     OT_AUDIO_CLK_SELECT_BASE

/* HI3516CV610不支持TX时分复用 */
#define AOP_SUPPORT_MULTI_SLOT  TD_FALSE

td_s32 aiao_hal_set_clk_sel_private(ot_audio_clk_select clk_sel, aiao_clk_info *audio_clk_info);
td_u32 aiao_hal_get_pll_freq_private(ot_audio_clk_select clk_select);

td_s32 aiao_hal_set_mod_param_private(const ot_audio_mod_param *aio_mod_param);

td_bool aiao_hal_check_crg_support_private(td_u32 crg_id);

td_s32 aip_get_bclk_id_private(ot_audio_dev dev_id, const ot_aio_attr *attr);
td_s32 aop_get_bclk_id_private(ot_audio_dev dev_id, const ot_aio_attr *attr);

td_bool check_aip_share_aop_clk_private(ot_audio_dev dev_id);

td_s32 aip_set_mask_private(ot_audio_dev dev_id, const ot_aio_attr *attr, td_u8 *reg_base);
td_s32 aop_set_mask_private(ot_audio_dev dev_id, const ot_aio_attr *attr, td_u8 *reg_base);

td_s32 check_ai_attr_private(td_u32 dev_id, const ot_aio_attr *attr);
td_s32 check_ao_attr_private(td_u32 dev_id, const ot_aio_attr *attr);

td_u8 aip_get_rx_sd_private(ot_audio_dev dev_id, const ot_aio_attr *attr);
td_u8 aop_get_tx_sd_private(ot_audio_dev dev_id, const ot_aio_attr *attr);

td_s32 aip_hal_set_acodec_gain_private(td_s32 acodec_gain, td_u8 *acodec_reg_base);
td_s32 aip_hal_get_acodec_gain_private(td_s32 *acodec_gain, const td_u8 *acodec_reg_base);

td_void aiao_module_init_private(td_u8 *aio_reg_base);

td_s32 aiao_hal_get_vendor_id_private(td_u32 *vendor_id);
#endif  /* AIAO_HAL_H */
