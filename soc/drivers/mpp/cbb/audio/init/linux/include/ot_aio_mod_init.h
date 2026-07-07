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

#ifndef OT_AIO_MOD_INIT_H
#define OT_AIO_MOD_INIT_H

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/printk.h>
#include <linux/of_platform.h>
#include "ot_type.h"
#include "ot_osal.h"

#ifdef __cplusplus
extern "C" {
#endif /* end of #ifdef __cplusplus */

/* variable init */
td_void aiao_set_aio_base(td_void *aio_base);
td_void aiao_set_acodec_base(td_void *acodec_base);
td_void aiao_set_reg_acodec_base(td_void *reg_acodec_base);
td_void aiao_set_aiao_irq(td_u32 aiao_irq);

/* export symbol */
td_void *aiao_get_acodec_base(td_void);

int aiao_module_init(void);
void aiao_module_exit(void);

#ifdef __cplusplus
}
#endif /* end of #ifdef __cplusplus */

#endif /* end of #ifndef OT_AIO_MOD_INIT_H */
