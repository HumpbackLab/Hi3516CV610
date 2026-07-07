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

#ifndef CRYPTO_KM_INIT_H
#define CRYPTO_KM_INIT_H

#include "ot_type.h"

#define UMAP_KM_MINOR_BASE          54
/* KM INIT */
td_s32 crypto_km_init(td_void);
td_void crypto_km_deinit(td_void);

/* IRQ NUM */
extern td_s32 g_rkp_tee_irq_num;
extern td_s32 g_rkp_ree_irq_num;
extern td_s32 g_klad_tee_irq_num;
extern td_s32 g_klad_ree_irq_num;

#endif
