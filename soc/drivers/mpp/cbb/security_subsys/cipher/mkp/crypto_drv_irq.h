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

#ifndef CRYPTO_IRQ_H
#define CRYPTO_IRQ_H

#include "crypto_type.h"

/* IRQ NUM */
extern td_s32 g_spacc_tee_irq_num;
extern td_s32 g_spacc_ree_irq_num;
extern td_s32 g_pke_tee_irq_num;
extern td_s32 g_pke_ree_irq_num;

td_s32 crypto_irq_init(td_void);

td_void crypto_irq_deinit(td_void);

#endif
