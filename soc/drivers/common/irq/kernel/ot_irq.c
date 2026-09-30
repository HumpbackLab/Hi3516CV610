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
#include <linux/platform_device.h>
#include "ot_irq.h"
#include "ot_osal.h"
#include "securec.h"
#include "osal_ioctl.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

#define SINGLE_REG_SIZE   4
#define MAX_NODE_LIMIT    64
#define OT_IRQ_PAGE_SHIFT  12
#define MAX_INT_INFO_LIST 8  /* max cached interrupt info count */

#define VEDU_MAX_FRAME_CNT_ABS_DIFF 252

static atomic_t g_irq_open_count = ATOMIC_INIT(0);

typedef struct {
    td_int_state_info           int_info;
    int                         used;
} td_int_info_node;

static int node_cnt = 0;
static osal_spinlock g_irq_spin_lock = { 0 };
#define irq_spin_lock(flags) osal_spin_lock_irqsave(&g_irq_spin_lock, &(flags))
#define irq_spin_unlock(flags) osal_spin_unlock_irqrestore(&g_irq_spin_lock, &(flags))

#define OT_IRQ_PFX "ot_irq: "

typedef struct {
    volatile unsigned int reg_num;
    volatile unsigned int *raw_int_reg[MAX_STATE_NUM];
    volatile unsigned int *mask_int_reg[MAX_STATE_NUM];
    volatile unsigned int *clr_int_reg[MAX_STATE_NUM];
} td_irq_normal_reg_map;

typedef struct {
    volatile unsigned int *cap_int_reg;
    volatile unsigned int *src_int_reg;
    volatile unsigned int *pt_int_reg[OT_VI_MAX_DEV_NUM];
    volatile unsigned int *ch_int_reg[OT_VI_MAX_PHYS_PIPE_NUM];
    volatile unsigned int *isp_fe_int_reg[OT_VI_MAX_PHYS_PIPE_NUM];
} td_irq_vicap_reg_map;

typedef struct {
    volatile unsigned int *aio_int_status_reg;
    volatile unsigned int *aio_int_raw_reg;
    volatile unsigned int *tx_clr_reg[OT_AO_DEV_MAX_NUM];
    volatile unsigned int *tx_raw_reg[OT_AO_DEV_MAX_NUM];
    volatile unsigned int *tx_stat_reg[OT_AO_DEV_MAX_NUM];
    volatile unsigned int *rx_clr_reg[OT_AI_DEV_MAX_NUM];
    volatile unsigned int *rx_raw_reg[OT_AI_DEV_MAX_NUM];
    volatile unsigned int *rx_stat_reg[OT_AI_DEV_MAX_NUM];
} td_irq_aio_reg_map;

typedef struct {
    volatile unsigned int reg_num;
    volatile unsigned int *int_reg[VIPROC_MAX_STATE_NUM];
    volatile unsigned int *raw_int_reg[VIPROC_MAX_STATE_NUM];
    volatile unsigned int *mask_int_reg[VIPROC_MAX_STATE_NUM];
    volatile unsigned int *clr_int_reg[VIPROC_MAX_STATE_NUM];
} td_irq_viproc_reg_map;

typedef struct {
    volatile unsigned int reg_num;
    volatile unsigned int *raw_int_reg[MAX_STATE_NUM];
    volatile unsigned int *mask_int_reg[MAX_STATE_NUM];
    volatile unsigned int *clr_int_reg[MAX_STATE_NUM];
    volatile unsigned int *stream_sta[MAX_STATE_NUM];
    volatile unsigned int *stream_clr[SVP_STREAM_NUM];
    volatile unsigned int *aicpu_start_status[MAX_STATE_NUM];
    volatile unsigned int *aicpu_clr[MAX_STATE_NUM];
    volatile unsigned int *aic_int0_sta[MAX_STATE_NUM];
    volatile unsigned int *aic_int0_clr[MAX_STATE_NUM];
} td_svp_int_reg_map;

typedef struct {
    volatile unsigned int reg_num;
    volatile unsigned int reg_id;
    volatile unsigned int *int_reg[VEDU_MAX_STATE_NUM];
    volatile unsigned int *raw_int_reg[VEDU_MAX_STATE_NUM];
    volatile unsigned int *frame_cnt_reg[VEDU_MAX_STATE_NUM];
    volatile unsigned int *clr_int_reg[VEDU_MAX_STATE_NUM];
} td_irq_vedu_reg_map;

typedef struct {
    td_int_type type;
    union {
        td_irq_normal_reg_map normal;
        td_irq_vicap_reg_map vicap;
        td_irq_aio_reg_map aio;
        td_irq_viproc_reg_map viproc;
        td_svp_int_reg_map svp;
        td_irq_vedu_reg_map vedu;
    };
} td_irq_reg_map_info;

typedef struct irq_strct {
    int                  irq_cnt;
    td_irq_attr          irq_attr;
    osal_wait            irq_wait;
    td_irq_reg_map_info  map_info;
    td_int_info_node     int_info_array[MAX_INT_INFO_LIST];
    td_int_info_node     *int_info_array_dyn;
    int                  array_size;
    int                  ring_write_idx;
    int                  ring_read_idx;
    int                  ring_count;
    int                  drop_warned;
    struct irq_strct     *next;
} td_irq_list;

static td_irq_list *head = NULL;

static td_irq_list *add_list(td_irq_attr *irqattr)
{
    td_irq_list *tmp;
    int i;
    int max_node_num;

    tmp = (td_irq_list *)osal_vmalloc(sizeof(td_irq_list));
    if (tmp == NULL) {
        return NULL;
    }
    (void)memset_s(tmp, sizeof(td_irq_list), 0, sizeof(td_irq_list));
    (void)memcpy_s(&(tmp->irq_attr), sizeof(td_irq_attr), irqattr, sizeof(td_irq_attr));
    tmp->irq_attr.enable_flag = 0;
    tmp->irq_cnt = 0;
    tmp->ring_write_idx = 0;
    tmp->ring_read_idx = 0;
    tmp->ring_count = 0;
    tmp->array_size = MAX_INT_INFO_LIST;
    tmp->int_info_array_dyn = &(tmp->int_info_array[0]);
    if (irqattr->dev->int_info.type == OT_INT_SVP) {
        max_node_num = irqattr->dev->int_info.svp.max_node_num;
        tmp->int_info_array_dyn = (td_int_info_node *)osal_vmalloc(sizeof(td_int_info_node) * max_node_num);
        if (tmp->int_info_array_dyn) {
            tmp->array_size = max_node_num;
            (void)memset_s(tmp->int_info_array_dyn, sizeof(td_int_info_node) * max_node_num, 0,
                sizeof(td_int_info_node) * max_node_num);
        } else {
            tmp->int_info_array_dyn = &(tmp->int_info_array[0]);
            osal_printk("Warning: irq[%u] alloc memory failed, use default irq array.\n", irqattr->irq_num);
        }
    }
    tmp->irq_attr.dev = NULL;
    for (i = 0; i < tmp->array_size; i++) {
        tmp->int_info_array_dyn[i].used = 0;
    }
    osal_wait_init(&(tmp->irq_wait));
    tmp->next = head;
    head = tmp;
    return tmp;
}

static td_irq_list *get_list_node(int irq, void *dev_id)
{
    td_irq_list *tmp = head;

    node_cnt = 0;
    while (tmp != NULL) {
        if (tmp->irq_attr.irq_num == irq && ((tmp->irq_attr.dev == dev_id) || (tmp->irq_attr.dev == NULL))) {
            if (tmp->irq_attr.dev == NULL) {
                tmp->irq_attr.dev = dev_id;
            }
            return tmp;
        }
        node_cnt++;
        tmp = tmp->next;
    }
    return NULL;
}

static void unmap_int_reg_for_aio(td_irq_aio_reg_map *map)
{
    int i;

    if (map->aio_int_status_reg != NULL) {
        osal_iounmap((void *)map->aio_int_status_reg, SINGLE_REG_SIZE);
        map->aio_int_status_reg = NULL;
    }
    if (map->aio_int_raw_reg != NULL) {
        osal_iounmap((void *)map->aio_int_raw_reg, SINGLE_REG_SIZE);
        map->aio_int_raw_reg = NULL;
    }

    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        if (map->tx_clr_reg[i] != NULL) {
            osal_iounmap((void *)map->tx_clr_reg[i], SINGLE_REG_SIZE);
            map->tx_clr_reg[i] = NULL;
        }
        if (map->tx_raw_reg[i] != NULL) {
            osal_iounmap((void *)map->tx_raw_reg[i], SINGLE_REG_SIZE);
            map->tx_raw_reg[i] = NULL;
        }
        if (map->tx_stat_reg[i] != NULL) {
            osal_iounmap((void *)map->tx_stat_reg[i], SINGLE_REG_SIZE);
            map->tx_stat_reg[i] = NULL;
        }
    }

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        if (map->rx_clr_reg[i] != NULL) {
            osal_iounmap((void *)map->rx_clr_reg[i], SINGLE_REG_SIZE);
            map->rx_clr_reg[i] = NULL;
        }
        if (map->rx_raw_reg[i] != NULL) {
            osal_iounmap((void *)map->rx_raw_reg[i], SINGLE_REG_SIZE);
            map->rx_raw_reg[i] = NULL;
        }
        if (map->rx_stat_reg[i] != NULL) {
            osal_iounmap((void *)map->rx_stat_reg[i], SINGLE_REG_SIZE);
            map->rx_stat_reg[i] = NULL;
        }
    }

    return;
}

static void unmap_int_reg_for_vicap(td_irq_vicap_reg_map *map)
{
    int i;

    if (map->cap_int_reg != NULL) {
        osal_iounmap((void *)map->cap_int_reg, SINGLE_REG_SIZE);
        map->cap_int_reg = NULL;
    }

    if (map->src_int_reg != NULL) {
        osal_iounmap((void *)map->src_int_reg, SINGLE_REG_SIZE);
        map->src_int_reg = NULL;
    }

    for (i = 0; i < OT_VI_MAX_DEV_NUM; i++) {
        if (map->pt_int_reg[i] != NULL) {
            osal_iounmap((void *)map->pt_int_reg[i], SINGLE_REG_SIZE);
            map->pt_int_reg[i] = NULL;
        }
    }

    for (i = 0; i < OT_VI_MAX_PHYS_PIPE_NUM; i++) {
        if (map->ch_int_reg[i] != NULL) {
            osal_iounmap((void *)map->ch_int_reg[i], SINGLE_REG_SIZE);
            map->ch_int_reg[i] = NULL;
        }
    }

    for (i = 0; i < OT_VI_MAX_PHYS_PIPE_NUM; i++) {
        if (map->isp_fe_int_reg[i] != NULL) {
            osal_iounmap((void *)map->isp_fe_int_reg[i], SINGLE_REG_SIZE);
            map->isp_fe_int_reg[i] = NULL;
        }
    }

    return;
}

static void unmap_int_reg_for_vedu(td_irq_vedu_reg_map *map)
{
    int i;

    for (i = 0; i < VEDU_MAX_STATE_NUM ; i++) {
        if (map->raw_int_reg[i] != NULL) {
            osal_iounmap((void *)map->raw_int_reg[i], SINGLE_REG_SIZE);
            map->raw_int_reg[i] = NULL;
        }
    }

    for (i = 0; i < VEDU_MAX_STATE_NUM; i++) {
        if (map->int_reg[i] != NULL) {
            osal_iounmap((void *)map->int_reg[i], SINGLE_REG_SIZE);
            map->int_reg[i] = NULL;
        }
    }

    for (i = 0; i < VEDU_MAX_STATE_NUM; i++) {
        if (map->frame_cnt_reg[i] != NULL) {
            osal_iounmap((void *)map->frame_cnt_reg[i], SINGLE_REG_SIZE);
            map->frame_cnt_reg[i] = NULL;
        }
    }

    for (i = 0; i < VEDU_MAX_STATE_NUM; i++) {
        if (map->clr_int_reg[i] != NULL) {
            osal_iounmap((void *)map->clr_int_reg[i], SINGLE_REG_SIZE);
            map->clr_int_reg[i] = NULL;
        }
    }
    return;
}

static void unmap_int_reg_for_normal(td_irq_normal_reg_map *map)
{
    int i;

    for (i = 0; i < map->reg_num; i++) {
        if (map->raw_int_reg[i] != NULL) {
            osal_iounmap((void *)map->raw_int_reg[i], SINGLE_REG_SIZE);
            map->raw_int_reg[i] = NULL;
        }
        if (map->mask_int_reg[i] != NULL) {
            osal_iounmap((void *)map->mask_int_reg[i], SINGLE_REG_SIZE);
            map->mask_int_reg[i] = NULL;
        }
        if (map->clr_int_reg[i] != NULL) {
            osal_iounmap((void *)map->clr_int_reg[i], SINGLE_REG_SIZE);
            map->clr_int_reg[i] = NULL;
        }
    }
    map->reg_num = 0;

    return;
}

static void unmap_int_reg_for_svp(td_svp_int_reg_map *map)
{
    int i;

    for (i = 0; i < map->reg_num; i++) {
        if (map->raw_int_reg[i] != NULL) {
            osal_iounmap((void *)map->raw_int_reg[i], SINGLE_REG_SIZE);
            map->raw_int_reg[i] = NULL;
        }
        if (map->mask_int_reg[i] != NULL) {
            osal_iounmap((void *)map->mask_int_reg[i], SINGLE_REG_SIZE);
            map->mask_int_reg[i] = NULL;
        }
        if (map->clr_int_reg[i] != NULL) {
            osal_iounmap((void *)map->clr_int_reg[i], SINGLE_REG_SIZE);
            map->clr_int_reg[i] = NULL;
        }
        if (map->stream_sta[i] != NULL) {
            osal_iounmap((void *)map->stream_sta[i], SINGLE_REG_SIZE);
            map->stream_sta[i] = NULL;
        }
        if (map->aicpu_start_status[i] != NULL) {
            osal_iounmap((void *)map->aicpu_start_status[i], SINGLE_REG_SIZE);
            map->aicpu_start_status[i] = NULL;
        }
        if (map->aicpu_clr[i] != NULL) {
            osal_iounmap((void *)map->aicpu_clr[i], SINGLE_REG_SIZE);
            map->aicpu_clr[i] = NULL;
        }
        if (map->aic_int0_sta[i] != NULL) {
            osal_iounmap((void *)map->aic_int0_sta[i], SINGLE_REG_SIZE);
            map->aic_int0_sta[i] = NULL;
        }
        if (map->aic_int0_clr[i] != NULL) {
            osal_iounmap((void *)map->aic_int0_clr[i], SINGLE_REG_SIZE);
            map->aic_int0_clr[i] = NULL;
        }
    }

    for (i = 0; i < SVP_STREAM_NUM; i++) {
        if (map->stream_clr[i] != NULL) {
            osal_iounmap((void *)map->stream_clr[i], SINGLE_REG_SIZE);
            map->stream_clr[i] = NULL;
        }
    }

    map->reg_num = 0;

    return;
}

static void unmap_int_reg_for_viproc(td_irq_viproc_reg_map *map)
{
    int i;

    for (i = 0; i < map->reg_num; i++) {
        if (map->int_reg[i] != NULL) {
            osal_iounmap((void *)map->int_reg[i], SINGLE_REG_SIZE);
            map->int_reg[i] = NULL;
        }
        if (map->raw_int_reg[i] != NULL) {
            osal_iounmap((void *)map->raw_int_reg[i], SINGLE_REG_SIZE);
            map->raw_int_reg[i] = NULL;
        }
        if (map->mask_int_reg[i] != NULL) {
            osal_iounmap((void *)map->mask_int_reg[i], SINGLE_REG_SIZE);
            map->mask_int_reg[i] = NULL;
        }
        if (map->clr_int_reg[i] != NULL) {
            osal_iounmap((void *)map->clr_int_reg[i], SINGLE_REG_SIZE);
            map->clr_int_reg[i] = NULL;
        }
    }
    map->reg_num = 0;

    return;
}

static void unmap_int_reg(td_irq_reg_map_info *map_info)
{
    if (map_info->type == OT_INT_VICAP) {
        unmap_int_reg_for_vicap(&map_info->vicap);
    } else if (map_info->type == OT_INT_AIO) {
        unmap_int_reg_for_aio(&map_info->aio);
    } else if (map_info->type == OT_INT_VIPROC) {
        unmap_int_reg_for_viproc(&map_info->viproc);
    } else if (map_info->type == OT_INT_SVP) {
        unmap_int_reg_for_svp(&map_info->svp);
    } else if (map_info->type == OT_INT_VEDU) {
        unmap_int_reg_for_vedu(&map_info->vedu);
    } else {
        unmap_int_reg_for_normal(&map_info->normal);
    }
    return;
}

static void free_list(void)
{
    void *dev;
    td_irq_list *node = NULL;
    int i, was_enabled, irq_num;
    unsigned long flags;

    for (;;) {
        irq_spin_lock(flags);
        if (head == NULL) {
            irq_spin_unlock(flags);
            break;
        }
        node = head;
        was_enabled = node->irq_attr.enable_flag;
        node->irq_cnt = -1;
        irq_spin_unlock(flags);

        if (was_enabled) {
            irq_num = node->irq_attr.irq_num;
            dev = node->irq_attr.dev;
            osal_printk("[%s,line:%d]unreg irq:%d, %s\n", OT_IRQ_PFX, __LINE__, irq_num, node->irq_attr.irq_name);

            osal_irq_free(irq_num, dev);
        }

        irq_spin_lock(flags);
        head = node->next;
        node->next = NULL;
        node->irq_attr.enable_flag = 0;
        osal_wait_wakeup(&(node->irq_wait));
        irq_spin_unlock(flags);

        osal_wait_destroy(&(node->irq_wait));
        unmap_int_reg(&(node->map_info));

        for (i = 0; i < node->array_size; i++) {
            node->int_info_array_dyn[i].used = 0;
        }

        if (node->int_info_array_dyn != &(node->int_info_array[0])) { /* osal_vmalloc */
            osal_vfree(node->int_info_array_dyn);
            node->int_info_array_dyn = NULL;
        }

        node->ring_write_idx = 0;
        node->ring_read_idx  = 0;
        node->ring_count     = 0;

        osal_vfree(node);
    }
}

static void read_int_status_for_aio(td_irq_aio_reg_map *map, td_aio_int_state *state)
{
    int i;

    state->aio_int_status_state = *map->aio_int_status_reg;
    state->aio_int_raw_state = *map->aio_int_raw_reg;

    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        state->tx_raw_state[i] = *map->tx_raw_reg[i];
        state->tx_stat_state[i] = *map->tx_stat_reg[i];
    }
    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        state->rx_raw_state[i] = *map->rx_raw_reg[i];
        state->rx_stat_state[i] = *map->rx_stat_reg[i];
    }
    return;
}

#define VI_VICAP_INT_CHN0 (0x1 << 8)
static int vi_is_chn_int(unsigned int chn_id, unsigned int int_status)
{
    if (((int_status) & (VI_VICAP_INT_CHN0 << (chn_id))) != 0) {
        return 1;
    }
    return 0;
}

static void read_int_status_for_vicap(td_irq_vicap_reg_map *map, td_vicap_int_state *state)
{
    int i;

    state->cap_state = *map->cap_int_reg;
    state->src_state = *map->src_int_reg;
    for (i = 0; i < OT_VI_MAX_DEV_NUM; i++) {
        state->pt_state[i] = *map->pt_int_reg[i];
    }
    for (i = 0; i < OT_VI_MAX_PHYS_PIPE_NUM; i++) {
        if (vi_is_chn_int(i, state->cap_state)) {
            state->ch_state[i] = *map->ch_int_reg[i];
        }
    }
    for (i = 0; i < OT_VI_MAX_PHYS_PIPE_NUM; i++) {
        state->isp_fe_state[i] = *map->isp_fe_int_reg[i];
    }
    return;
}

static void read_int_status_for_normal(td_irq_normal_reg_map *map, td_normal_int_state *state)
{
    int i;

    state->state_num = map->reg_num;
    for (i = 0; i < map->reg_num; i++) {
        state->raw_state[i] = *(map->raw_int_reg[i]);
        state->mask_state[i] = *(map->mask_int_reg[i]);
    }

    return;
}

static void read_int_status_for_svp(td_svp_int_reg_map *map, td_svp_int_state *state)
{
    int i;

    state->state_num = map->reg_num;
    for (i = 0; i < map->reg_num; i++) {
        state->raw_state[i] = *(map->raw_int_reg[i]);
        state->mask_state[i] = *(map->mask_int_reg[i]);
        state->stream_sta[i] = *(map->stream_sta[i]);
        state->aicpu_start_status[i] = *(map->aicpu_start_status[i]);
        state->aicpu_clr[i] = *(map->aicpu_clr[i]);
        state->aic_int0_sta[i] = *(map->aic_int0_sta[i]);
        state->aic_int0_clr[i] = *(map->aic_int0_clr[i]);
    }
    for (i = 0; i < SVP_STREAM_NUM; i++) {
        state->stream_clr[i] = *(map->stream_clr[i]);
    }

    return;
}

static void read_int_status_for_viproc(td_irq_viproc_reg_map *map, td_viproc_int_state *state)
{
    int i;

    state->state_num = map->reg_num;
    for (i = 0; i < map->reg_num; i++) {
        state->int_state[i] = *(map->int_reg[i]);
        state->raw_state[i] = *(map->raw_int_reg[i]);
        state->mask_state[i] = *(map->mask_int_reg[i]);
    }

    return;
}

static void read_int_status_for_vedu(td_irq_vedu_reg_map *map, td_vedu_int_state *state)
{
    int diff_abs, diff;
    unsigned int reg_id, raw_int0, raw_int1;
    unsigned char frame_cnt0, frame_cnt1;

    frame_cnt0 = *(map->frame_cnt_reg[0]); /* 当一次中断，两次中断状态寄存器都有值时候，需要拆分为两个中断 */
    frame_cnt1 = *(map->frame_cnt_reg[1]);
    raw_int0 = *(map->raw_int_reg[0]);
    raw_int1 = *(map->raw_int_reg[1]);

    if (raw_int0 != 0 && raw_int1 != 0) {
        diff = frame_cnt0 - frame_cnt1;
        diff_abs = abs(diff);
        if (diff_abs > VEDU_MAX_FRAME_CNT_ABS_DIFF) {
            reg_id = diff > 0 ? 0 : 1; /* 回绕时cnt大的先完成 */
        } else {
            reg_id = diff > 0 ? 1 : 0; /* 不回绕时cnt小的先完成 */
        }
    } else if (raw_int0 != 0) {
        reg_id = 0;
    } else {
        reg_id = 1;
    }
    map->reg_id = reg_id;

    state->mask_state[reg_id] = *(map->int_reg[reg_id]);
    state->raw_state[reg_id] = *(map->raw_int_reg[reg_id]);
    state->state_num = map->reg_num;

    return;
}

static void read_int_status(td_irq_list *irq_node, td_int_state_info *int_info)
{
    int_info->type = irq_node->map_info.type;
    if (irq_node->map_info.type == OT_INT_VICAP) {
        read_int_status_for_vicap(&irq_node->map_info.vicap, &int_info->vicap);
    } else if (irq_node->map_info.type == OT_INT_AIO) {
        read_int_status_for_aio(&irq_node->map_info.aio, &int_info->aio);
    } else if (irq_node->map_info.type == OT_INT_VIPROC) {
        read_int_status_for_viproc(&irq_node->map_info.viproc, &int_info->viproc);
    } else if (irq_node->map_info.type == OT_INT_SVP) {
        read_int_status_for_svp(&irq_node->map_info.svp, &int_info->svp);
    } else if (irq_node->map_info.type == OT_INT_VEDU) {
        read_int_status_for_vedu(&irq_node->map_info.vedu, &int_info->vedu);
    } else {
        read_int_status_for_normal(&irq_node->map_info.normal, &int_info->normal);
    }
    return;
}

static void clear_int_for_aio(td_irq_aio_reg_map *map, td_aio_int_state *state)
{
    int i;

    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        *map->rx_clr_reg[i] = state->rx_raw_state[i];
    }

    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        *map->tx_clr_reg[i] = state->tx_raw_state[i];
    }

    return;
}

static void clear_int_for_vicap(td_irq_vicap_reg_map *map, td_vicap_int_state *state)
{
    int i;

    *map->cap_int_reg = state->cap_state;
    *map->src_int_reg = state->src_state;
    for (i = 0; i < OT_VI_MAX_DEV_NUM; i++) {
        *map->pt_int_reg[i] = state->pt_state[i];
    }
    for (i = 0; i < OT_VI_MAX_PHYS_PIPE_NUM; i++) {
        if (vi_is_chn_int(i, state->cap_state)) {
            *map->ch_int_reg[i] = state->ch_state[i];
        }
    }
    for (i = 0; i < OT_VI_MAX_PHYS_PIPE_NUM; i++) {
        *map->isp_fe_int_reg[i] = state->isp_fe_state[i];
    }
    return;
}

static void clear_int_for_scd(td_irq_normal_reg_map *map)
{
    int i;
    for (i = 0; i < map->reg_num; i++) {
        *map->clr_int_reg[i] = 1;
    }
    return;
}

static void clear_int_for_vdh(td_irq_normal_reg_map *map, td_normal_int_state *state)
{
    int i;
    for (i = 0; i < map->reg_num; i++) {
        *map->clr_int_reg[i] = state->mask_state[i];
    }
    return;
}

static void clear_int_for_nnie(td_irq_normal_reg_map *map, td_normal_int_state *state)
{
    int i;
    for (i = 0; i < map->reg_num; i++) {
        *map->clr_int_reg[i] = state->mask_state[i];
    }
    return;
}

static void clear_int_for_normal(td_irq_normal_reg_map *map, td_normal_int_state *state)
{
    int i;
    for (i = 0; i < map->reg_num; i++) {
        *map->clr_int_reg[i] = state->raw_state[i];
    }
    return;
}

static void clear_int_for_svp(td_svp_int_reg_map *map, td_svp_int_state *state)
{
    int i, j;
    int sq_status = 0;
    int aicpu_status = 0;
    for (i = 0; i < map->reg_num; i++) {
        sq_status = *(map->stream_sta[i]);
        aicpu_status = *(map->aicpu_start_status[i]);
        *map->clr_int_reg[i] = state->raw_state[i];
        *map->stream_sta[i] = 0;
        if (aicpu_status != 0) {
            *map->aicpu_clr[i] = aicpu_status;
        }
        *map->aic_int0_clr[i] = 0xFFFFFF;
        for (j = 0; j < SVP_STREAM_NUM; j++) {
            if ((sq_status & (0x1 << j)) != 0x0) {
                *map->stream_clr[j] = 0x1F;
            }
        }
    }
    return;
}

static void clear_int_for_viproc(td_irq_viproc_reg_map *map, td_viproc_int_state *state)
{
    int i;
    for (i = 0; i < map->reg_num; i++) {
        *map->clr_int_reg[i] = state->raw_state[i];
    }
    return;
}

static void clear_int_for_vedu(td_irq_vedu_reg_map *map, td_vedu_int_state *state)
{
    unsigned int reg_id = map->reg_id;
    if (reg_id >= map->reg_num) {
        osal_printk("[%s line:%u] reg id invalid, reg_id %u, num %u\n", OT_IRQ_PFX, __LINE__, reg_id, map->reg_num);
        return;
    }
    *map->clr_int_reg[reg_id] = state->raw_state[reg_id];
    return;
}


static void clear_int(td_irq_list *irq_node, td_int_state_info *int_info)
{
    if (irq_node->map_info.type == OT_INT_VICAP) {
        clear_int_for_vicap(&irq_node->map_info.vicap, &int_info->vicap);
    } else if (irq_node->map_info.type == OT_INT_AIO) {
        clear_int_for_aio(&irq_node->map_info.aio, &int_info->aio);
    } else if (irq_node->map_info.type == OT_INT_SCD) {
        clear_int_for_scd(&irq_node->map_info.normal);
    } else if (irq_node->map_info.type == OT_INT_VDH) {
        clear_int_for_vdh(&irq_node->map_info.normal, &int_info->normal);
    } else if (irq_node->map_info.type == OT_INT_NNIE) {
        clear_int_for_nnie(&irq_node->map_info.normal, &int_info->normal);
    } else if (irq_node->map_info.type == OT_INT_VIPROC) {
        clear_int_for_viproc(&irq_node->map_info.viproc, &int_info->viproc);
    } else if (irq_node->map_info.type == OT_INT_SVP) {
        clear_int_for_svp(&irq_node->map_info.svp, &int_info->svp);
    } else if (irq_node->map_info.type == OT_INT_VEDU) {
        clear_int_for_vedu(&irq_node->map_info.vedu, &int_info->vedu);
    } else {
        clear_int_for_normal(&irq_node->map_info.normal, &int_info->normal);
    }
    return;
}

static void save_int_status_for_aio(td_aio_int_state *save, td_aio_int_state *state)
{
    int i;

    save->aio_int_status_state |= state->aio_int_status_state;
    save->aio_int_raw_state |= state->aio_int_raw_state;
    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        save->tx_raw_state[i] |= state->tx_raw_state[i];
        save->tx_stat_state[i] |= state->tx_stat_state[i];
    }
    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        save->rx_raw_state[i] |= state->rx_raw_state[i];
        save->rx_stat_state[i] |= state->rx_stat_state[i];
    }
    return;
}

static void save_int_status_for_vicap(td_vicap_int_state *save, td_vicap_int_state *state)
{
    int i;

    save->cap_state |= state->cap_state;
    save->src_state |= state->src_state;
    for (i = 0; i < OT_VI_MAX_DEV_NUM; i++) {
        save->pt_state[i] |= state->pt_state[i];
    }
    for (i = 0; i < OT_VI_MAX_PHYS_PIPE_NUM; i++) {
        save->ch_state[i] |= state->ch_state[i];
    }
    for (i = 0; i < OT_VI_MAX_PHYS_PIPE_NUM; i++) {
        save->isp_fe_state[i] |= state->isp_fe_state[i];
    }
    return;
}

static void save_int_status_for_normal(td_normal_int_state *save, td_normal_int_state *state)
{
    int i;

    save->state_num = state->state_num;
    for (i = 0; i < state->state_num; i++) {
        save->raw_state[i] |= state->raw_state[i];
        save->mask_state[i] |= state->mask_state[i];
    }
    return;
}

static void save_int_status_for_viproc(td_viproc_int_state *save, td_viproc_int_state *state)
{
    int i;

    save->state_num = state->state_num;
    for (i = 0; i < state->state_num; i++) {
        save->int_state[i] |= state->int_state[i];
        save->raw_state[i] |= state->raw_state[i];
        save->mask_state[i] |= state->mask_state[i];
    }
    return;
}

static void save_int_status_for_svp(td_svp_int_state *save, td_svp_int_state *state)
{
    int i;

    save->state_num = state->state_num;
    for (i = 0; i < state->state_num; i++) {
        save->raw_state[i] |= state->raw_state[i];
        save->mask_state[i] |= state->mask_state[i];
        save->stream_sta[i] |= state->stream_sta[i];
        save->aicpu_clr[i] |= state->aicpu_clr[i];
        save->aicpu_start_status[i] |= state->aicpu_start_status[i];
        save->aic_int0_sta[i] |= state->aic_int0_sta[i];
        save->aic_int0_clr[i] |= state->aic_int0_clr[i];
    }
    for (i = 0; i < SVP_STREAM_NUM; i++) {
        save->stream_clr[i] |= state->stream_clr[i];
    }
    return;
}

static void save_int_status_for_vedu(td_vedu_int_state *save, td_vedu_int_state *state)
{
    int i;

    save->state_num = state->state_num;
    for (i = 0; i < state->state_num; i++) {
        save->mask_state[i] |= state->mask_state[i];
        save->raw_state[i] |= state->raw_state[i];
        save->frame_cnt[i] |= state->frame_cnt[i];
    }
    return;
}

static void save_int_status(td_int_state_info *dest, td_int_state_info *src)
{
    dest->type = src->type;
    if (src->type == OT_INT_VICAP) {
        save_int_status_for_vicap(&dest->vicap, &src->vicap);
    } else if (src->type == OT_INT_AIO) {
        save_int_status_for_aio(&dest->aio, &src->aio);
    } else if (src->type == OT_INT_VIPROC) {
        save_int_status_for_viproc(&dest->viproc, &src->viproc);
    } else if (src->type == OT_INT_SVP) {
        save_int_status_for_svp(&dest->svp, &src->svp);
    } else if (src->type == OT_INT_VEDU) {
        save_int_status_for_vedu(&dest->vedu, &src->vedu);
    } else {
        save_int_status_for_normal(&dest->normal, &src->normal);
    }
}

static void irq_int_info_node_free_judge(td_irq_list *irq_node, int remain_cnt)
{
    while (irq_node->ring_count > remain_cnt) {
        irq_node->int_info_array_dyn[irq_node->ring_read_idx].used = 0;
        irq_node->ring_read_idx = (irq_node->ring_read_idx + 1) % irq_node->array_size;
        irq_node->ring_count--;
        irq_node->irq_cnt--;
        osal_dsb();
    }
}

static int irq_interrupt(int irq, void *dev_id)
{
    td_irq_list *irq_node = NULL;
    td_int_info_node *info_node = NULL;
    td_int_state_info int_info = { 0 };
    unsigned long flags;

    irq_spin_lock(flags);
    irq_node = get_list_node(irq, dev_id);
    if (irq_node == NULL || irq_node->irq_attr.enable_flag != 1) {
        irq_spin_unlock(flags);
        return 0; /* IRQ_NONE */
    }

    irq_node->irq_cnt++;
    read_int_status(irq_node, &int_info);
    clear_int(irq_node, &int_info);

    if (irq_node->ring_count >= irq_node->array_size) {
        irq_node->int_info_array_dyn[irq_node->ring_read_idx].used = 0;
        irq_node->ring_read_idx = (irq_node->ring_read_idx + 1) % irq_node->array_size;
        irq_node->irq_cnt--;
        irq_node->ring_count--;
        if (!irq_node->drop_warned) {
            irq_node->drop_warned = 1;
            osal_printk("[%s,line:%d] irq(%d) %s dropping old int!\n",
                OT_IRQ_PFX, __LINE__, irq, irq_node->irq_attr.irq_name);
        }
    }
    info_node = &irq_node->int_info_array_dyn[irq_node->ring_write_idx];
    (void)memset_s(info_node, sizeof(td_int_info_node), 0, sizeof(td_int_info_node));
    save_int_status(&info_node->int_info, &int_info);
    info_node->used = 1;
    irq_node->ring_write_idx = (irq_node->ring_write_idx + 1) % irq_node->array_size;
    irq_node->ring_count++;

    irq_spin_unlock(flags);

    osal_wait_wakeup(&(irq_node->irq_wait));
    return 1;
}

static int irq_wait_condition_callback(const void *param)
{
    td_irq_list *irq = (td_irq_list *)param;
    unsigned int irq_cnt;
    unsigned long flags;

    irq_spin_lock(flags);
    irq_cnt = irq->irq_cnt;
    irq_spin_unlock(flags);

    return irq_cnt != 0;
}

static void irq_set_irq_attr(td_irq_list *irq_node, unsigned int enable_flag, td_irq_trig_mode irq_mod,
    td_irq_wait_mode wait_mode, td_irq_arg *dev, int irq_cnt)
{
    irq_node->irq_attr.enable_flag  = enable_flag;
    irq_node->irq_attr.irq_mod      = irq_mod;
    irq_node->irq_attr.wait_mode    = wait_mode;
    irq_node->irq_attr.dev          = dev;
    irq_node->irq_cnt               = irq_cnt;
}

int ot_irq_request_or_free_irq(uintptr_t arg, void *private_data)
{
    td_irq_attr *p = (td_irq_attr *)arg;
    td_irq_list *irq_node = NULL;
    int ret;
    unsigned long flags;

    if (p == NULL) {
        osal_printk("[%s,line:%d]irq_set_irq_param arg is null\n", OT_IRQ_PFX, __LINE__);
        return -1;
    }

    irq_spin_lock(flags);

    irq_node = get_list_node(p->irq_num, p->dev);
    if (irq_node == NULL) {
        osal_printk("[%s,line:%d] %d not find irq_node.\n", OT_IRQ_PFX, __LINE__, p->irq_num);
        irq_spin_unlock(flags);
        return -1;
    }

    if (p->enable_flag == irq_node->irq_attr.enable_flag) {
        irq_spin_unlock(flags);
        return -1;
    }

    if (p->enable_flag) { // add irq
        (void)memcpy_s(irq_node->irq_attr.irq_name, MAX_IRQ_NAME_LEN, p->irq_name, MAX_IRQ_NAME_LEN);
        irq_set_irq_attr(irq_node, p->enable_flag, p->irq_mod, p->wait_mode, p->dev, 0);
        irq_spin_unlock(flags);

        ret = osal_irq_request(p->irq_num, irq_interrupt, NULL, p->irq_name, p->dev);
        if (ret != 0) {
            osal_printk("[%s,line:%d]irq: failed to register (%s),irq_num:%d\n", OT_IRQ_PFX, __LINE__, p->irq_name,
                p->irq_num);
            irq_spin_lock(flags);
            irq_node->irq_attr.enable_flag = 0;
            irq_spin_unlock(flags);
            return -1;
        }
    } else { // free irq
        irq_node->irq_cnt = -1; /* signal wait thread to return -1; ISR still alive, could bump irq_cnt back to 0 */
        irq_spin_unlock(flags);

        osal_printk("[%s,line:%d]irq:disable irq_num:%d\n", OT_IRQ_PFX, __LINE__, p->irq_num);
        osal_irq_free(p->irq_num, p->dev);

        irq_spin_lock(flags);
        irq_set_irq_attr(irq_node, p->enable_flag, p->irq_mod, p->wait_mode, p->dev, -1);
        osal_wait_wakeup(&(irq_node->irq_wait));
        irq_spin_unlock(flags);
    }

    return OSAL_SUCCESS;
}

static void get_int_info_from_irq_node(td_irq_list *irq_node, td_int_state_info *user_int_info)
{
    td_int_info_node *info_node = NULL;
    if (!irq_node || !user_int_info) {
        return;
    }

    if (irq_node->ring_count <= 0) {
        (void)memset_s(user_int_info, sizeof(td_int_state_info), 0, sizeof(td_int_state_info));
    } else {
        irq_node->irq_cnt--;
        info_node = &irq_node->int_info_array_dyn[irq_node->ring_read_idx];
        (void)memcpy_s(user_int_info, sizeof(td_int_state_info), &info_node->int_info, sizeof(td_int_state_info));
        info_node->used = 0;
        irq_node->ring_read_idx = (irq_node->ring_read_idx + 1) % irq_node->array_size;
        irq_node->ring_count--;
    }
}

static void get_one_int_info_and_discard(td_irq_list *irq_node, td_int_state_info *user_int_info)
{
    td_int_info_node *info_node = NULL;
    if (!irq_node || !user_int_info) {
        return;
    }
    
    if (irq_node->ring_count > 0) {
        info_node = &irq_node->int_info_array_dyn[irq_node->ring_read_idx];
        (void)memcpy_s(user_int_info, sizeof(td_int_state_info), &info_node->int_info,
            sizeof(td_int_state_info));
        irq_int_info_node_free_judge(irq_node, 0);
    } else {
        (void)memset_s(user_int_info, sizeof(td_int_state_info), 0, sizeof(td_int_state_info));
    }
}

int ot_irq_wait_irq(uintptr_t arg, void *private_data)
{
    td_irq_attr *para = (td_irq_attr *)arg;
    td_irq_list *irq_node = NULL;
    td_irq_arg user_dev = { 0 };
    unsigned long flags;
    int ret;

    if (para == NULL) {
        osal_printk("[%s,line:%d] error invalid arg\n", OT_IRQ_PFX, __LINE__);
        return -1;
    }
    osal_copy_from_user(&user_dev, para->dev, sizeof(td_irq_arg));
    irq_node = get_list_node(para->irq_num, para->dev);
    if (irq_node == NULL || irq_node->irq_attr.enable_flag == 0) {
        osal_printk("[%s,line:%d]irq_num:%d not enable\n", OT_IRQ_PFX, __LINE__, para->irq_num);
        return OT_ERR_IRQ_UNEXIST;
    }
retry:
    if (irq_node->irq_cnt == 0) {
        ret = osal_wait_interruptible(&(irq_node->irq_wait), irq_wait_condition_callback, irq_node);
        if (ret != 0) {
            osal_printk("[%s,line:%d]osal_wait_interruptible return error:%d, irq: %d, ret = %d\n",
                OT_IRQ_PFX, __LINE__, ret, para->irq_num, ret);
            return ret;
        }
        if (irq_node->irq_cnt < 0) {
            return -1;
        }
        if (irq_node->irq_attr.wait_mode == IRQ_WAIT_FOREVER) { // wait forever
            goto retry;
        }
    } else {
        if (irq_node->irq_cnt < 0) {
            return -1;
        }
    }
	
    irq_spin_lock(flags);
    if (irq_node->irq_attr.irq_mod == IRQ_TRIG_ONECE) { // clear irqcnt for trigger mode 0
        get_one_int_info_and_discard(irq_node, &user_dev.int_info);
    } else {
        get_int_info_from_irq_node(irq_node, &user_dev.int_info);
    }
    irq_spin_unlock(flags);

    osal_copy_to_user(para->dev, &user_dev, sizeof(td_irq_arg));

    return OSAL_SUCCESS;
}

static osal_dev *g_irq_dev = NULL;
static struct platform_device *g_irq_pdev = NULL;
int ot_irq_get_irq_num(uintptr_t arg, void *private_data)
{
    td_irq_attr *para = (td_irq_attr *)arg;

    if (para == NULL) {
        osal_printk("[%s,line:%d] error invalid arg\n", OT_IRQ_PFX, __LINE__);
        return -1;
    }
    if (para->irq_name[0] != 0) {
        return platform_get_irq_byname(g_irq_pdev, para->irq_name);
    }
    return platform_get_irq(g_irq_pdev, para->irq_num);
}

static int irq_map_irq_reg_for_aio(td_irq_aio_reg_map *map, td_aio_int_reg *reg)
{
    int i;

    map->aio_int_status_reg = osal_ioremap(reg->aio_int_status_reg, SINGLE_REG_SIZE);
    map->aio_int_raw_reg = osal_ioremap(reg->aio_int_raw_reg, SINGLE_REG_SIZE);
    if ((map->aio_int_status_reg == NULL) || (map->aio_int_raw_reg == NULL)) {
        osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
        goto fail;
    }

    for (i = 0; i < OT_AO_DEV_MAX_NUM; i++) {
        map->tx_clr_reg[i] = osal_ioremap(reg->tx_clr_reg[i], SINGLE_REG_SIZE);
        map->tx_raw_reg[i] = osal_ioremap(reg->tx_raw_reg[i], SINGLE_REG_SIZE);
        map->tx_stat_reg[i] = osal_ioremap(reg->tx_stat_reg[i], SINGLE_REG_SIZE);
        if ((map->tx_clr_reg[i] == NULL) || (map->tx_raw_reg[i] == NULL) || (map->tx_stat_reg[i] == NULL)) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }
    for (i = 0; i < OT_AI_DEV_MAX_NUM; i++) {
        map->rx_clr_reg[i] = osal_ioremap(reg->rx_clr_reg[i], SINGLE_REG_SIZE);
        map->rx_raw_reg[i] = osal_ioremap(reg->rx_raw_reg[i], SINGLE_REG_SIZE);
        map->rx_stat_reg[i] = osal_ioremap(reg->rx_stat_reg[i], SINGLE_REG_SIZE);
        if ((map->rx_clr_reg[i] == NULL) || (map->rx_raw_reg[i] == NULL) || (map->rx_stat_reg[i] == NULL)) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }
    return OSAL_SUCCESS;

fail:
    unmap_int_reg_for_aio(map);
    return -1;
}


static int irq_map_irq_reg_for_vicap(td_irq_vicap_reg_map *map, td_vicap_int_reg *reg)
{
    int i;

    map->cap_int_reg = osal_ioremap(reg->cap_reg, SINGLE_REG_SIZE);
    map->src_int_reg = osal_ioremap(reg->src_reg, SINGLE_REG_SIZE);
    for (i = 0; i < OT_VI_MAX_DEV_NUM; i++) {
        map->pt_int_reg[i] = osal_ioremap(reg->pt_reg[i], SINGLE_REG_SIZE);
        if (map->pt_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }
    for (i = 0; i < OT_VI_MAX_PHYS_PIPE_NUM; i++) {
        map->ch_int_reg[i] = osal_ioremap(reg->ch_reg[i], SINGLE_REG_SIZE);
        if (map->ch_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }
    for (i = 0; i < OT_VI_MAX_PHYS_PIPE_NUM; i++) {
        map->isp_fe_int_reg[i] = osal_ioremap(reg->isp_fe_reg[i], SINGLE_REG_SIZE);
        if (map->isp_fe_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }
    return OSAL_SUCCESS;

fail:
    unmap_int_reg_for_vicap(map);
    return -1;
}

static int irq_map_irq_reg_for_vedu(td_irq_vedu_reg_map *map, td_vedu_int_reg *reg)
{
    int i;

    for (i = 0; i < VEDU_MAX_STATE_NUM; i++) {
        map->int_reg[i] = osal_ioremap(reg->int_reg[i], SINGLE_REG_SIZE);
        if (map->int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }
    for (i = 0; i < VEDU_MAX_STATE_NUM; i++) {
        map->raw_int_reg[i] = osal_ioremap(reg->raw_int_reg[i], SINGLE_REG_SIZE);
        if (map->raw_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }
    for (i = 0; i < VEDU_MAX_STATE_NUM; i++) {
        map->frame_cnt_reg[i] = osal_ioremap(reg->frame_cnt_reg[i], SINGLE_REG_SIZE);
        if (map->frame_cnt_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }
    for (i = 0; i < VEDU_MAX_STATE_NUM; i++) {
        map->clr_int_reg[i] = osal_ioremap(reg->clr_int_reg[i], SINGLE_REG_SIZE);
        if (map->clr_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }
    map->reg_num = reg->reg_num;
    return OSAL_SUCCESS;

fail:
    unmap_int_reg_for_vedu(map);
    return -1;
}

static int irq_map_irq_reg_for_normal(td_irq_normal_reg_map *map, td_normal_int_reg *reg)
{
    int i;

    if (reg->reg_num > MAX_STATE_NUM) {
        osal_printk("[%s,line:%d] error invalid reg_num:%d\n", OT_IRQ_PFX, __LINE__, reg->reg_num);
        return -1;
    }

    map->reg_num = reg->reg_num;
    for (i = 0; i < reg->reg_num; i++) {
        map->raw_int_reg[i] = osal_ioremap(reg->raw_int_reg[i], SINGLE_REG_SIZE);
        if (map->raw_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }

        map->mask_int_reg[i] = osal_ioremap(reg->mask_int_reg[i], SINGLE_REG_SIZE);
        if (map->mask_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }

        map->clr_int_reg[i] = osal_ioremap(reg->clr_int_reg[i], SINGLE_REG_SIZE);
        if (map->clr_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }

    return OSAL_SUCCESS;

fail:
    unmap_int_reg_for_normal(map);
    return -1;
}

static int svp_map_irq_reg(td_svp_int_reg_map *map, td_svp_int_reg *reg)
{
    int i;
    for (i = 0; i < reg->reg_num; i++) {
        map->stream_sta[i] = osal_ioremap(reg->stream_sta[i], SINGLE_REG_SIZE);
        if (map->stream_sta[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            return -1;
        }

        map->aicpu_clr[i] = osal_ioremap(reg->aicpu_clr[i], SINGLE_REG_SIZE);
        if (map->aicpu_clr[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            return -1;
        }

        map->aicpu_start_status[i] = osal_ioremap(reg->aicpu_start_status[i], SINGLE_REG_SIZE);
        if (map->aicpu_start_status[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            return -1;
        }

        map->aic_int0_sta[i] = osal_ioremap(reg->aic_int0_sta[i], SINGLE_REG_SIZE);
        if (map->aic_int0_sta[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            return -1;
        }

        map->aic_int0_clr[i] = osal_ioremap(reg->aic_int0_clr[i], SINGLE_REG_SIZE);
        if (map->aic_int0_clr[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            return -1;
        }
    }
    for (i = 0; i < SVP_STREAM_NUM; i++) {
        map->stream_clr[i] = osal_ioremap(reg->stream_clr[i], SINGLE_REG_SIZE);
        if (map->stream_clr[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            return -1;
        }
    }
    return OSAL_SUCCESS;
}

static int irq_map_irq_reg_for_svp(td_svp_int_reg_map *map, td_svp_int_reg *reg)
{
    int i;
    int ret;

    if (reg->reg_num > MAX_STATE_NUM) {
        osal_printk("[%s,line:%d] error invalid reg_num:%d\n", OT_IRQ_PFX, __LINE__, reg->reg_num);
        return -1;
    }

    for (i = 0; i < reg->reg_num; i++) {
        map->raw_int_reg[i] = osal_ioremap(reg->raw_int_reg[i], SINGLE_REG_SIZE);
        if (map->raw_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }

        map->mask_int_reg[i] = osal_ioremap(reg->mask_int_reg[i], SINGLE_REG_SIZE);
        if (map->mask_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }

        map->clr_int_reg[i] = osal_ioremap(reg->clr_int_reg[i], SINGLE_REG_SIZE);
        if (map->clr_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }

    ret = svp_map_irq_reg(map, reg);
    if (ret != OSAL_SUCCESS) {
        goto fail;
    }

    map->reg_num = reg->reg_num;
    return OSAL_SUCCESS;

fail:
    unmap_int_reg_for_svp(map);
    return -1;
}


static int irq_map_irq_reg_for_viproc(td_irq_viproc_reg_map *map, td_viproc_int_reg *reg)
{
    int i;

    if (reg->reg_num > VIPROC_MAX_STATE_NUM) {
        osal_printk("[%s,line:%d] error invalid reg_num:%d\n", OT_IRQ_PFX, __LINE__, reg->reg_num);
        return -1;
    }

    map->reg_num = reg->reg_num;
    for (i = 0; i < reg->reg_num; i++) {
        map->int_reg[i] = osal_ioremap(reg->int_reg[i], SINGLE_REG_SIZE);
        if (map->int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
        
        map->raw_int_reg[i] = osal_ioremap(reg->raw_int_reg[i], SINGLE_REG_SIZE);
        if (map->raw_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }

        map->mask_int_reg[i] = osal_ioremap(reg->mask_int_reg[i], SINGLE_REG_SIZE);
        if (map->mask_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }

        map->clr_int_reg[i] = osal_ioremap(reg->clr_int_reg[i], SINGLE_REG_SIZE);
        if (map->clr_int_reg[i] == NULL) {
            osal_printk("[%s,line:%d] osal_ioremap failed\n", OT_IRQ_PFX, __LINE__);
            goto fail;
        }
    }

    return OSAL_SUCCESS;

fail:
    unmap_int_reg_for_viproc(map);
    return -1;
}

int ot_irq_set_irq_reg(uintptr_t arg, void *private_data)
{
    td_irq_set_reg_info *para = (td_irq_set_reg_info *)arg;
    td_irq_list *irq_node = NULL;
    td_irq_attr irqattr = { 0 };
    td_irq_arg irq_arg = { 0 };
    td_int_state_info info = { 0 };
    int ret;

    if (para == NULL) {
        osal_printk("[%s,line:%d] error invalid arg\n", OT_IRQ_PFX, __LINE__);
        return -1;
    }

    irq_node = get_list_node(para->irq_num, 0);
    if (irq_node == NULL) {
        if (node_cnt >= MAX_NODE_LIMIT) {
            osal_printk("irq: node_cnt out of limit!\n");
            return -1;
        }
        irqattr.irq_num = para->irq_num;
        info.type = para->reg_info.type;
        if (para->reg_info.type == OT_INT_SVP) {
            info.svp.max_node_num = para->reg_info.svp.max_node_num;
        }
        irq_arg.int_info = info;
        irqattr.dev = &irq_arg;
        irq_node = add_list(&irqattr);
        if (irq_node == NULL) {
            osal_printk("irq: add irq node failed!\n");
            return -1;
        }
    }

    irq_node->map_info.type = para->reg_info.type;
    if (para->reg_info.type == OT_INT_VICAP) {
        ret = irq_map_irq_reg_for_vicap(&irq_node->map_info.vicap, &para->reg_info.vicap);
    } else if (para->reg_info.type == OT_INT_AIO) {
        ret = irq_map_irq_reg_for_aio(&irq_node->map_info.aio, &para->reg_info.aio);
    } else if (para->reg_info.type == OT_INT_VIPROC) {
        ret = irq_map_irq_reg_for_viproc(&irq_node->map_info.viproc, &para->reg_info.viproc);
    } else if (para->reg_info.type == OT_INT_SVP) {
        ret = irq_map_irq_reg_for_svp(&irq_node->map_info.svp, &para->reg_info.svp);
    } else if (para->reg_info.type == OT_INT_VEDU) {
        ret = irq_map_irq_reg_for_vedu(&irq_node->map_info.vedu, &para->reg_info.vedu);
    } else {
        ret = irq_map_irq_reg_for_normal(&irq_node->map_info.normal, &para->reg_info.normal);
    }

    return ret;
}

static int irq_ioctl(unsigned int cmd, void *para, void *private_data)
{
    uintptr_t arg = (uintptr_t)para;
    switch (cmd) {
        case IRQ_REQUEST_OR_FREE_IRQ_CTRL:
            return ot_irq_request_or_free_irq(arg, private_data);

        case IRQ_WAIT_IRQ_CTRL:
            return ot_irq_wait_irq(arg, private_data);

        case IRQ_IOC_GET_IRQ_NUM_CTRL:
            return ot_irq_get_irq_num(arg, private_data);

        case IRQ_IOC_SET_IRQ_REG_CTRL:
            return ot_irq_set_irq_reg(arg, private_data);

        default:
            osal_printk("[%s,line:%d]Error: Inappropriate ioctl for device. cmd=%u\n", OT_IRQ_PFX, __LINE__, cmd);
            return -1;
    }
    return OSAL_SUCCESS;
}

static int irq_open(void *private_data)
{
    atomic_inc(&g_irq_open_count);
    return OSAL_SUCCESS;
}

static int irq_release(void *private_data)
{
    if (atomic_dec_and_test(&g_irq_open_count)) {
        free_list();
    }
    return OSAL_SUCCESS;
}

static osal_ioctl_cmd g_osal_ioctl_cmd[] = {
    {
        .handler = irq_ioctl,
        .cmd = IRQ_REQUEST_OR_FREE_IRQ_CTRL
    },
    {
        .handler = irq_ioctl,
        .cmd = IRQ_WAIT_IRQ_CTRL
    },
    {
        .handler = irq_ioctl,
        .cmd = IRQ_IOC_GET_IRQ_NUM_CTRL
    },
    {
        .handler = irq_ioctl,
        .cmd = IRQ_IOC_SET_IRQ_REG_CTRL
    }
};

static osal_fileops g_irq_fops = {
    open : irq_open,
    cmd_list : g_osal_ioctl_cmd,
    mmap : NULL,
    release : irq_release,
    cmd_cnt : sizeof(g_osal_ioctl_cmd)/sizeof(g_osal_ioctl_cmd[0]),
};

int ot_irq_init(struct platform_device *pdev)
{
    if (osal_spin_lock_init(&g_irq_spin_lock) != OSAL_SUCCESS) {
        osal_printk("[%s,line:%d]Error: spin create failed\n", OT_IRQ_PFX, __LINE__);
        return -1;
    }

    g_irq_dev = osal_dev_create(OT_IRQ_DEVICE_NAME);
    if (g_irq_dev == NULL) {
        osal_printk("[%s,line:%d]Error: can't create dev\n", OT_IRQ_PFX, __LINE__);
        osal_spin_lock_destroy(&g_irq_spin_lock);
        return -1;
    }

    g_irq_dev->minor = 255; /* define a macro to substitute 255 */
    g_irq_dev->fops = &g_irq_fops;
    if (osal_dev_register(g_irq_dev) != 0) {
        osal_printk("[%s,line:%d]Error: can't register\n", OT_IRQ_PFX, __LINE__);
        osal_dev_destroy(g_irq_dev);
        osal_spin_lock_destroy(&g_irq_spin_lock);
        return -1;
    }
    g_irq_pdev = pdev;

    return OSAL_SUCCESS;
}

void ot_irq_exit(void)
{
    if (atomic_read(&g_irq_open_count) != 0) {
        osal_printk("[%s,line:%d]Warning: exit with open_count=%d, force cleanup\n",
            OT_IRQ_PFX, __LINE__, atomic_read(&g_irq_open_count));
    }
    free_list();
    osal_dev_unregister(g_irq_dev);
    osal_dev_destroy(g_irq_dev);
    g_irq_pdev = NULL;
    osal_spin_lock_destroy(&g_irq_spin_lock);

    osal_printk("ot_irq exit ok.\n");
}
