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
#ifndef __OT_COMM_IRQ_H__
#define __OT_COMM_IRQ_H__
#include "ot_defines.h"

/* For IRQ */
#define MAX_STATE_NUM               4
#define VIPROC_MAX_STATE_NUM        4

typedef enum {
    OT_INT_NORMAL = 0,
    OT_INT_VICAP  = 1,
    OT_INT_SCD    = 2,
    OT_INT_VDH    = 3,
    OT_INT_NNIE   = 4,
    OT_INT_AIO    = 5,
    OT_INT_VIPROC = 6,
    OT_INT_BUTT,
} td_int_type;

typedef struct {
    volatile unsigned int state_num;                    /* Number of interrupt states */
    volatile unsigned int raw_state[MAX_STATE_NUM];  /* raw interrupt states */
    volatile unsigned int mask_state[MAX_STATE_NUM]; /* interrupt states after mask */
} td_normal_int_state;

typedef struct {
    volatile unsigned int state_num;
    volatile unsigned int int_state[VIPROC_MAX_STATE_NUM];
    volatile unsigned int raw_state[VIPROC_MAX_STATE_NUM];
    volatile unsigned int mask_state[VIPROC_MAX_STATE_NUM];
} td_viproc_int_state;

typedef struct {
    volatile unsigned int cap_state;
    volatile unsigned int src_state;
    volatile unsigned int pt_state[OT_VI_MAX_DEV_NUM];
    volatile unsigned int ch_state[OT_VI_MAX_PHYS_PIPE_NUM];
    volatile unsigned int isp_fe_state[OT_VI_MAX_PHYS_PIPE_NUM];
} td_vicap_int_state;

typedef struct {
    unsigned int aio_int_status_state;
    unsigned int aio_int_raw_state;
    unsigned int tx_raw_state[OT_AO_DEV_MAX_NUM];
    unsigned int tx_stat_state[OT_AO_DEV_MAX_NUM];
    unsigned int rx_raw_state[OT_AI_DEV_MAX_NUM];
    unsigned int rx_stat_state[OT_AI_DEV_MAX_NUM];
} td_aio_int_state;

typedef struct {
    td_int_type type;
    union {
        td_normal_int_state normal;
        td_vicap_int_state  vicap;
        td_aio_int_state    aio;
        td_viproc_int_state viproc;
    };
} td_int_state_info;

typedef struct {
    void *dev;
    td_int_state_info int_info;
} td_irq_arg;


typedef struct {
    unsigned int cap_reg;
    unsigned int src_reg;
    unsigned int pt_reg[OT_VI_MAX_DEV_NUM];
    unsigned int ch_reg[OT_VI_MAX_PHYS_PIPE_NUM];
    unsigned int isp_fe_reg[OT_VI_MAX_PHYS_PIPE_NUM];
} td_vicap_int_reg;

typedef struct {
    unsigned int aio_int_status_reg;
    unsigned int aio_int_raw_reg;
    unsigned int tx_clr_reg[OT_AO_DEV_MAX_NUM];
    unsigned int tx_raw_reg[OT_AO_DEV_MAX_NUM];
    unsigned int tx_stat_reg[OT_AO_DEV_MAX_NUM];
    unsigned int rx_clr_reg[OT_AI_DEV_MAX_NUM];
    unsigned int rx_raw_reg[OT_AI_DEV_MAX_NUM];
    unsigned int rx_stat_reg[OT_AI_DEV_MAX_NUM];
} td_aio_int_reg;

typedef struct {
    unsigned int reg_num;
    unsigned int raw_int_reg[MAX_STATE_NUM];   /* raw int state */
    unsigned int mask_int_reg[MAX_STATE_NUM];  /* int state after mask */
    unsigned int clr_int_reg[MAX_STATE_NUM];
} td_normal_int_reg;

typedef struct {
    unsigned int reg_num;
    unsigned int int_reg[VIPROC_MAX_STATE_NUM];
    unsigned int raw_int_reg[VIPROC_MAX_STATE_NUM];
    unsigned int mask_int_reg[VIPROC_MAX_STATE_NUM];
    unsigned int clr_int_reg[VIPROC_MAX_STATE_NUM];
} td_viproc_int_reg;

typedef struct {
    td_int_type type;
    union {
        td_normal_int_reg normal;
        td_vicap_int_reg  vicap;
        td_aio_int_reg    aio;
        td_viproc_int_reg viproc;
    };
} td_int_reg_info;

#endif /* end of #ifndef __OT_COMM_IRQ_H__ */

