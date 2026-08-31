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

#ifndef AIAO_HAL_COMM_H
#define AIAO_HAL_COMM_H

#include "ot_common.h"
#include "ot_common_aio.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define AIO_DATA_WIDTH_8BIT  0x0
#define AIO_DATA_WIDTH_16BIT 0x1
#define AIO_DATA_WIDTH_18BIT 0x2
#define AIO_DATA_WIDTH_20BIT 0x3
#define AIO_DATA_WIDTH_24BIT 0x4
#define AIO_DATA_WIDTH_32BIT 0x5

#define AIO_PCM_DATA_WIDTH_8BIT   0x0
#define AIO_PCM_DATA_WIDTH_16BIT  0x1
#define AIO_PCM_DATA_WIDTH_32BIT  0x2
#define AIO_PCM_DATA_WIDTH_64BIT  0x3
#define AIO_PCM_DATA_WIDTH_128BIT 0x4

#define AIO_CHN_NUM_2CHN  0x0
#define AIO_CHN_NUM_4CHN  0x1
#define AIO_CHN_NUM_8CHN  0x2
#define AIO_CHN_NUM_16CHN 0x3

#define AIO_CLK_SEL_SEPARATE    0x0
#define AIO_CLK_SEL_INSEPARATE  0x1

#define AIO_BCLK_TO_FSCLK_RATIO_8   8
#define AIO_BCLK_TO_FSCLK_RATIO_16  16
#define AIO_BCLK_TO_FSCLK_RATIO_32  32
#define AIO_BCLK_TO_FSCLK_RATIO_48  48
#define AIO_BCLK_TO_FSCLK_RATIO_64  64
#define AIO_BCLK_TO_FSCLK_RATIO_128 128
#define AIO_BCLK_TO_FSCLK_RATIO_256 256
#define AIO_BCLK_TO_FSCLK_RATIO_320 320
#define AIO_BCLK_TO_FSCLK_RATIO_384 384

#define AIO_MCLK_TO_BCLK_RATIO_1    1
#define AIO_MCLK_TO_BCLK_RATIO_2    2
#define AIO_MCLK_TO_BCLK_RATIO_3    3
#define AIO_MCLK_TO_BCLK_RATIO_4    4
#define AIO_MCLK_TO_BCLK_RATIO_6    6
#define AIO_MCLK_TO_BCLK_RATIO_8    8
#define AIO_MCLK_TO_BCLK_RATIO_12   12
#define AIO_MCLK_TO_BCLK_RATIO_16   16
#define AIO_MCLK_TO_BCLK_RATIO_24   24
#define AIO_MCLK_TO_BCLK_RATIO_32   32
#define AIO_MCLK_TO_BCLK_RATIO_48   48
#define AIO_MCLK_TO_BCLK_RATIO_64   64

#define AIO_CHN_CNT_1   1
#define AIO_CHN_CNT_2   2
#define AIO_CHN_CNT_4   4
#define AIO_CHN_CNT_8   8
#define AIO_CHN_CNT_16  16
#define AIO_CHN_CNT_20  20

#define AIO_CHN_ID_0    0
#define AIO_CHN_ID_1    1
#define AIO_CHN_ID_2    2

/* TX SD */
#define TX_SD_ID_0  0x0
#define TX_SD_ID_1  0x1
#define TX_SD_ID_2  0x2
/* RX SD */
#define RX_SD_ID_0  0x8
#define RX_SD_ID_1  0x9
#define RX_SD_ID_2  0xa

#define AIO_FIFO_BIT_WIDTH_256  256
#define AIO_FIFO_BIT_WIDTH_320  320
#define AIO_FIFO_BIT_WIDTH_384  384

#define AIO_ONE_FIFO_BITWIDTH      128

#define aio_time_diff_us(a, b)     ((((a).tv_sec) - ((b).tv_sec)) * 1000000 + (((a).tv_usec) - ((b).tv_usec)))

#define aio_is_pcm_mode(mode) \
    (((mode) == OT_AIO_MODE_PCM_SLAVE_STD) || (((mode) == OT_AIO_MODE_PCM_SLAVE_NON_STD)) || \
     ((mode) == OT_AIO_MODE_PCM_MASTER_STD) || ((mode) == OT_AIO_MODE_PCM_MASTER_NON_STD))
#define aio_is_i2s_mode(mode) \
    (((mode) == OT_AIO_MODE_I2S_MASTER) || ((mode) == OT_AIO_MODE_I2S_SLAVE))
#define aio_is_master_mode(mode) \
    (((mode) == OT_AIO_MODE_I2S_MASTER) || ((mode) == OT_AIO_MODE_PCM_MASTER_STD) || \
     ((mode) == OT_AIO_MODE_PCM_MASTER_NON_STD))
#define aio_is_slave_mode(mode) \
    (((mode) == OT_AIO_MODE_I2S_SLAVE) || ((mode) == OT_AIO_MODE_PCM_SLAVE_STD) || \
     ((mode) == OT_AIO_MODE_PCM_SLAVE_NON_STD))

#define ai_check_dev_return(dev)                                           \
    do {                                                            \
        if (((dev) >= OT_AI_DEV_MAX_NUM) || ((dev) < 0)) {          \
            ai_err_trace("ai dev %d is invalid\n", dev);            \
            return OT_ERR_AI_INVALID_DEV_ID;                        \
        }                                                           \
    } while (0)

#define ao_check_dev_return(dev)                                           \
    do {                                                            \
        if (((dev) >= OT_AO_DEV_MAX_NUM) || ((dev) < OT_AO_DEV_MIN_NUM)) { \
            ao_err_trace("ao dev %d is invalid\n", dev);            \
            return OT_ERR_AO_INVALID_DEV_ID;                        \
        }                                                           \
    } while (0)

#define AIP0_INTMASK 1
#define AOP0_INTMASK 1
#define AOP1_INTMASK 1

#define MCLK_DIV_SCALE 27

/* 2376M */
#define AIO_PLL_2376M 2376000000U
/* (MCLK0/AIO 时钟源头频率) x 2^27 */
#define AIO_MCLK_48K_256FS_2376M    0x000A9778 /* 48k * 256 */
#define AIO_MCLK_44P1K_256FS_2376M  0x0009BB2A /* 44.1k * 256 */
#define AIO_MCLK_32K_256FS_2376M    0x00070FA5 /* 32k * 256 */

#define AIO_MCLK_48K_320FS_2376M    0x000D3D56 /* 48k * 320 */
#define AIO_MCLK_44P1K_320FS_2376M  0x000C29F4 /* 44.1k * 320 */
#define AIO_MCLK_32K_320FS_2376M    0x0008D38F /* 32k * 320 */

#define AIO_MCLK_96K_256FS_2376M    0x00152EF0 /* 96k * 256 */
#define AIO_MCLK_88P2K_256FS_2376M  0x00137653 /* 88.2k * 256 */
#define AIO_MCLK_64K_256FS_2376M    0x000E1F4B /* 64k * 256 */

#define AIO_MCLK_192K_256FS_2376M   0x002A5DE1 /* 192k * 256 */
#define AIO_MCLK_176P4K_256FS_2376M 0x0026ECA6 /* 176.4k * 256 */
#define AIO_MCLK_128K_256FS_2376M   0x001C3E96 /* 128k * 256 */

/* 1900M */
#define AIO_PLL_1900M 1900000000U
/* (MCLK0/AIO 时钟源头频率) x 2^27 */
#define AIO_MCLK_48K_256FS_1900M     0x000D3EC3 /* 48k * 256 */
#define AIO_MCLK_44P1K_256FS_1900M   0x000C2B44 /* 44.1k * 256 */
#define AIO_MCLK_32K_256FS_1900M     0x0008D482 /* 32k * 256 */

#define AIO_MCLK_48K_320FS_1900M     0x00108E74 /* 48k * 320 */
#define AIO_MCLK_44P1K_320FS_1900M   0x000F3615 /* 44.1k * 320 */
#define AIO_MCLK_32K_320FS_1900M     0x000B09A3 /* 32k * 320 */

#define AIO_MCLK_96K_256FS_1900M     0x001A7D87 /* 96k * 256 */
#define AIO_MCLK_88P2K_256FS_1900M   0x00185687 /* 88.2k * 256 */
#define AIO_MCLK_64K_256FS_1900M     0x0011A905 /* 64k * 256 */

#define AIO_MCLK_192K_256FS_1900M    0x0034FB0E /* 192k * 256 */
#define AIO_MCLK_176P4K_256FS_1900M  0x0030AD0E /* 176.4k * 256 */
#define AIO_MCLK_128K_256FS_1900M    0x00235209 /* 128k * 256 */

/* 1800M */
#define AIO_PLL_1800M 1800000000U
/* (MCLK0/AIO 时钟源头频率) x 2^27 */
#define AIO_MCLK_48K_256FS_1800M    0x000DFB24 /* 48k * 256 */
#define AIO_MCLK_44P1K_256FS_1800M  0x000CD856 /* 44.1k * 256 */
#define AIO_MCLK_32K_256FS_1800M    0x00095218 /* 32k * 256 */

#define AIO_MCLK_48K_320FS_1800M    0x001179ED /* 48k * 320 */
#define AIO_MCLK_44P1K_320FS_1800M  0x00100E6B /* 44.1k * 320 */
#define AIO_MCLK_32K_320FS_1800M    0x000BA69E /* 32k * 320 */

#define AIO_MCLK_96K_256FS_1800M    0x001BF647 /* 96k * 256 */
#define AIO_MCLK_88P2K_256FS_1800M  0x0019B0AB /* 88.2k * 256 */
#define AIO_MCLK_64K_256FS_1800M    0x0012A430 /* 64k * 256 */

#define AIO_MCLK_192K_256FS_1800M   0x0037EC8F /* 192k * 256 */
#define AIO_MCLK_176P4K_256FS_1800M 0x00336156 /* 176.4k * 256 */
#define AIO_MCLK_128K_256FS_1800M   0x0025485F /* 128k * 256 */

/* 1400M */
#define AIO_PLL_1400M 1400000000U
/* (MCLK0/AIO 时钟源头频率) x 2^27 */
#define AIO_MCLK_48K_256FS_1400M    0x0011F9C0 /* 48k * 256 */
#define AIO_MCLK_44P1K_256FS_1400M  0x001083DC /* 44.1k * 256 */
#define AIO_MCLK_32K_256FS_1400M    0x000BFBD5 /* 32k * 256 */

#define AIO_MCLK_48K_320FS_1400M    0x00167830 /* 48k * 320 */
#define AIO_MCLK_44P1K_320FS_1400M  0x0014A4D3 /* 44.1k * 320 */
#define AIO_MCLK_32K_320FS_1400M    0x000EFACB /* 32k * 320 */

#define AIO_MCLK_96K_256FS_1400M    0x0023F380 /* 96k * 256 */
#define AIO_MCLK_88P2K_256FS_1400M  0x002107B8 /* 88.2k * 256 */
#define AIO_MCLK_64K_256FS_1400M    0x0017F7AB /* 64k * 256 */

#define AIO_MCLK_192K_256FS_1400M   0x0047E701 /* 192k * 256 */
#define AIO_MCLK_176P4K_256FS_1400M 0x00420F6F /* 176.4k * 256 */
#define AIO_MCLK_128K_256FS_1400M   0x002FEF56 /* 128k * 256 */

/* 1188M */
#define AIO_PLL_1188M 1188000000U
/* (MCLK0/AIO 时钟源头频率) x 2^27 */
#define AIO_MCLK_48K_256FS_1188M    0x00152EF0 /* 48k * 256 */
#define AIO_MCLK_44P1K_256FS_1188M  0x00137653 /* 44.1k * 256 */
#define AIO_MCLK_32K_256FS_1188M    0x000E1F4B /* 32k * 256 */

#define AIO_MCLK_48K_320FS_1188M    0x001A7AAC /* 48k * 320 */
#define AIO_MCLK_44P1K_320FS_1188M  0x001853E8 /* 44.1k * 320 */
#define AIO_MCLK_32K_320FS_1188M    0x0011A71E /* 32k * 320 */

#define AIO_MCLK_96K_256FS_1188M    0x002A5DE1 /* 96k * 256 */
#define AIO_MCLK_88P2K_256FS_1188M  0x0026ECA6 /* 88.2k * 256 */
#define AIO_MCLK_64K_256FS_1188M    0x001C3E96 /* 64k * 256 */

#define AIO_MCLK_192K_256FS_1188M   0x0054BBC1 /* 192k * 256 */
#define AIO_MCLK_176P4K_256FS_1188M 0x004DD94D /* 176.4k * 256 */
#define AIO_MCLK_128K_256FS_1188M   0x00387D2B /* 128k * 256 */

/* 786.432M */
#define AIO_PLL_786M 786432000U
/* (MCLK0/AIO 时钟源头频率) x 2^27 */
#define AIO_MCLK_48K_256FS_786M     0x00200000 /* 48k * 256 */
#define AIO_MCLK_44P1K_256FS_786M   0x001D6666 /* 44.1k * 256 */
#define AIO_MCLK_32K_256FS_786M     0x00155555 /* 32k * 256 */

#define AIO_MCLK_48K_320FS_786M     0x00280000 /* 48k * 320 */
#define AIO_MCLK_44P1K_320FS_786M   0x0024C000 /* 44.1k * 320 */
#define AIO_MCLK_32K_320FS_786M     0x001AAAAB /* 32k * 320 */

#define AIO_MCLK_96K_256FS_786M     0x00400000 /* 96k * 256 */
#define AIO_MCLK_88P2K_256FS_786M   0x003ACCCD /* 88.2k * 256 */
#define AIO_MCLK_64K_256FS_786M     0x002AAAAB /* 64k * 256 */

#define AIO_MCLK_192K_256FS_786M    0x00800000 /* 192k * 256 */
#define AIO_MCLK_176P4K_256FS_786M  0x0075999A /* 176.4k * 256 */
#define AIO_MCLK_128K_256FS_786M    0x00555556 /* 128k * 256 */

#define AIAO_INT_AIP0_MASK 0x1
#define AIAO_INT_AIP1_MASK (0x1 << 1)
#define AIAO_INT_AIP2_MASK (0x1 << 2)

#define AIAO_INT_AOP0_MASK (0x1 << 16)
#define AIAO_INT_AOP1_MASK (0x1 << 17)
#define AIAO_INT_AOP2_MASK (0x1 << 18)

#define AIO_CRG_NUM 16
#define AIO_CRG_ID_INVALID (-1)
/* RX */
#define AIO_CRG_ID_0    0
#define AIO_CRG_ID_1    1
#define AIO_CRG_ID_2    2
/* TX */
#define AIO_CRG_ID_8    8
#define AIO_CRG_ID_9    9
#define AIO_CRG_ID_10   10

#define aio_check_crg_return(crg_id)                        \
    do {                                                    \
        if (((crg_id) >= AIO_CRG_NUM) || ((crg_id) < 0)) {  \
            aio_err_trace("crg = %d is invalid\n", crg_id); \
            return OT_ERR_AIO_ILLEGAL_PARAM;                \
        }                                                   \
    } while (0)

typedef enum {
    AIO_TYPE_AI = 0,
    AIO_TYPE_AO,
    AIO_TYPE_BUTT
} aio_type;

typedef enum {
    I2S_MUX_ACODEC = 0,
    I2S_MUX_AIAO,
    I2S_MUX_MISC,
    I2S_MUX_BUTT,
} i2s_mux_type;

typedef struct {
    td_bool initialized; /* initialed flag */
    td_bool ai_config;
    td_bool ao_config;
    ot_aio_attr ai_attr;
    ot_aio_attr ao_attr;
    td_s32 ai_crg_id;
    td_s32 ao_crg_id;
} aio_state;

typedef td_void (*fn_aio_callback)(ot_audio_dev audio_dev_id);

typedef struct {
    fn_aio_callback pfn_ai_isr_callback;
    fn_aio_callback pfn_ao_isr_callback;
} aio_ctx;

typedef struct {
    ot_audio_clk_select clk_select;

    /* 256fs for 48kHz */
    td_u32 mclk_div_48k_256fs;
    td_u32 mclk_div_44p1k_256fs;
    td_u32 mclk_div_32k_256fs;

    /* 320fs for 48kHz */
    td_u32 mclk_div_48k_320fs;
    td_u32 mclk_div_44p1k_320fs;
    td_u32 mclk_div_32k_320fs;

    /* 256fs for 96kHz */
    td_u32 mclk_div_96k_256fs;
    td_u32 mclk_div_88p2k_256fs;
    td_u32 mclk_div_64k_256fs;

    /* 256fs for 192kHz */
    td_u32 mclk_div_192k_256fs;
    td_u32 mclk_div_176p4k_256fs;
    td_u32 mclk_div_128k_256fs;
} aiao_clk_info;

typedef struct {
    td_bool enable;
    td_s32 use_cnt;
} aio_crg_state;

/* 寄存器读写，对外接口，对内使用aio_hal.c中定义的宏 */
td_u32 aiao_hal_read_reg(td_u32 offset);

td_u32 aiao_hal_get_bclk_div(td_u32 div_idx);
td_u32 aiao_hal_get_fsclk_div(td_u32 div_idx);

/* 接收通道使能操作 */
td_void aip_hal_int_en(ot_audio_dev dev_id, td_bool en);
/* 发送通道使能操作 */
td_void aop_hal_int_en(ot_ao_chn chn_id, td_bool en);
/* 设置缓存基址寄存器 */
td_void aip_hal_set_buffer_addr(ot_ai_chn chn_id, td_u64 value);
/* 设置缓存大小 */
td_void aip_hal_set_buffer_size(ot_ai_chn chn_id, td_u32 value);
/* 缓存写指针寄存器 */
td_void aip_hal_set_buff_wptr(ot_ai_chn chn_id, td_u32 value);
td_u32 aip_hal_get_buff_wptr(ot_ai_chn chn_id);
/* 更新缓存读指针 */
td_void aip_hal_set_buff_rptr(ot_ai_chn chn_id, td_u32 value);
td_u32 aip_hal_get_buff_rptr(ot_ai_chn chn_id);
/* 设置传输长度寄存器 */
td_void aip_hal_set_trans_size(ot_ai_chn chn_id, td_u32 value);

td_void aip_hal_set_child_int_mask(ot_audio_dev dev_id);
/* 获得某中断状态寄存器状态 */
td_void aip_hal_set_child_int_status(ot_ai_chn chn_id, td_u32 value);
td_u32 aip_hal_get_child_int_all_status(ot_ai_chn chn_id);
td_void aip_hal_clr_child_int_all_status(ot_ai_chn chn_id);

/* 设置清除原始中断寄存器 */
td_void aip_hal_set_child_int_clr(ot_ai_chn chn_id);
td_s32 aip_hal_clr_int_status(ot_ai_chn chn_id);

/* 设置通道使能 */
td_void aip_hal_set_rx_start(ot_audio_dev dev_id, td_bool en);
/* 查询disable done状态 */
td_u32 aip_hal_get_dis_done(ot_audio_dev dev_id);

/* 通道缓存可读数据读 */
td_s32 aip_hal_set_dev_attr(ot_audio_dev dev_id, const ot_aio_attr *attr);
/* 使能中断，清除原始中断，启动设备 */
td_s32 aip_hal_dev_enable(ot_audio_dev dev_id);
td_void aip_hal_dev_disable(ot_audio_dev dev_id);
td_s32 aip_hal_get_int_status(ot_ai_chn chn_id, td_u32 *int_status);

/* AOP驱动 */
td_void aop_hal_set_buffer_addr(ot_ao_chn chn_id, td_u64 value);
td_void aop_hal_set_buffer_size(ot_ao_chn chn_id, td_u32 value);
td_u32 aop_hal_get_buff_wptr(ot_ao_chn chn_id);
td_u32 aop_hal_get_buff_rptr(ot_ao_chn chn_id);
td_void aop_hal_set_buff_wptr(ot_ao_chn chn_id, td_u32 value);
td_void aop_hal_set_buff_rptr(ot_ao_chn chn_id, td_u32 value);
td_void aop_hal_set_trans_size(ot_ao_chn chn_id, td_u32 value);
td_void aop_hal_set_tx_start(ot_ao_chn chn_id, td_bool en);
td_u32 aop_hal_get_dis_done(ot_ao_chn chn_id);
td_void aop_hal_set_child_int_clr(ot_ao_chn chn_id);
td_u32 aop_hal_get_child_int_all_status(ot_ao_chn chn_id);
td_void aop_hal_clr_child_int_all_status(ot_ao_chn chn_id);
td_void aop_hal_set_child_int_mask(ot_ao_chn chn_id);
td_s32 aop_hal_clr_int_status(ot_ao_chn chn_id);
td_s32 aop_hal_set_attr(ot_ao_chn chn_id, ot_aio_attr *attr);
td_s32 aop_hal_dev_enable(ot_ao_chn chn_id);
td_void aop_hal_dev_disable(ot_ao_chn chn_id);
td_s32 aop_hal_get_int_status(ot_ao_chn chn_id, td_u32 *int_status);

static inline td_u32 aio_get_bit_cnt(ot_audio_bit_width bit_width)
{
    if (bit_width == OT_AUDIO_BIT_WIDTH_8) {
        return 8; /* 8:8bit */
    } else if (bit_width == OT_AUDIO_BIT_WIDTH_16) {
        return 16; /* 16:16bit */
    } else {
        /* 24bit/32bit位宽均采用32bit进行储存 */
        return 32; /* 32:32bit */
    }
}

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
