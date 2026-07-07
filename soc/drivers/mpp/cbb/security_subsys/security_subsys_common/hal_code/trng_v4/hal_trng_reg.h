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
#ifndef HAL_TRNG_REG_H
#define HAL_TRNG_REG_H

#include "crypto_type.h"

/*! \Define the offset of TRNG reg */
#define HISC_COM_TRNG_CTRL                  (0x000)
#define HISC_COM_TRNG_FIFO_DATA             (0x100)
#define HISC_COM_TRNG_FIFO_READY            (0x104)
#define HISC_COM_TRNG_DATA_ST               (0x108)
#define HISC_COM_TRNG_FRO_SAMPLE_CLK_SEL    (0x174)
#define HISC_COM_TRNG_FRO_DIV_CNT           (0x178)
#define TRNG_SEC_CFB                        (0x52001600)

#define TRNG_DONE                           1
#define TRNG_DATA_READY                     1
#define TRNG_INNER_FRO_CLK                  0x1
#define TRNG_INNER_FRO_DIV_CNT              0x1b
#define TRNG_RING_ENABLE                    1
#define TRNG_RING_DISABLE                   0

/* Define the union hisc_com_trng_ctrl */
typedef union {
    /* Define the struct bits */
    struct {
        td_u32    health_test_en             :  1;  /* [0]  */
        td_u32    online_test_en             :  1;  /* [1]  */
        td_u32    post_proc_en               :  1;  /* [2]  */
        td_u32    rnd_chk_en                 :  1;  /* [3]  */
        td_u32    lfsr_reseed_en             :  1;  /* [4]  */
        td_u32    private_en                 :  1;  /* [5]  */
        td_u32    reserved                   :  26; /* [31..6]  */
    } bits;
 
    /* Define an unsigned member */
    td_u32    u32;
} hisc_com_trng_ctrl;

/* Define the union hisc_com_trng_fifo_ready */
typedef union {
    /* Define the struct bits */
    struct {
        td_u32    trng_data_ready             :  1;  /* [0]  */
        td_u32    trng_done                   :  1;  /* [1]  */
        td_u32    reserved_0                  :  30; /* [31..2]  */
    } bits;

    /* Define an unsigned member */
    td_u32    u32;
} hisc_com_trng_fifo_ready;

/* Define the union U_HISC_COM_TRNG_FRO_SAMPLE_CLK_SEL */
typedef union {
    /* Define the struct bits */
    struct {
        td_u32  fro_sample_clk_sel  : 1;    /* [0] */
        td_u32  reserved_0          : 31;    /* [31..1] */
    } bits;

    /* Define an unsigned member */
    td_u32  u32;
} hisc_com_trng_fro_sample_clk_sel;


/* Define the union U_HISC_COM_TRNG_FRO_DIV_CNT */
typedef union {
    /* Define the struct bits */
    struct {
        td_u32  fro_div_cnt     : 8; /* [7..0] */
        td_u32  reserved_0      : 24;   /* [31..8] */
    } bits;

    /* Define an unsigned member */
    td_u32  u32;
} hisc_com_trng_fro_div_cnt;

/* Define the union TRNG_SEC_CFG */
typedef union {
    /* Define the struct bits */
    struct {
        td_u16  trng_ring_en     : 1;   /* [0] */
        td_u16  reserved_0       : 15;  /* [15..1] */
    } bits;

    /* Define an unsigned member */
    td_u16  u16;
} trng_sec_cfg;
#endif
