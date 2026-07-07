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

#ifndef OT_AO_EXPORT_H
#define OT_AO_EXPORT_H

#include "ot_common.h"

typedef struct {
    void (*ao_notify) (int ao_dev);
} ot_ao_export_callback;

typedef td_s32 ot_ao_register_export_callback(ot_ao_export_callback *export_callback);

typedef struct {
    ot_ao_register_export_callback *register_export_callback;
} ot_ao_export_symbol;

ot_ao_export_symbol *ot_ao_get_export_symbol(td_void);

#endif  /* OT_AO_EXPORT_H */

