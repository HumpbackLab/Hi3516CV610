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

#ifndef ADEC_H
#define ADEC_H
#include "securec.h"
#include "mkp_adec.h"

#ifdef __cplusplus
extern "C" {
#endif /* end of #ifdef __cplusplus */

typedef struct {
    td_u32 buf_size;
    td_bool created;
    ot_adec_chn_attr chn_attr;
    adec_dbg_info dbg_info;
} adec_chn_ctx;

adec_chn_ctx *adec_get_chn_ctx(td_s32 chn_id);

#ifdef __cplusplus
}
#endif /* end of #ifdef __cplusplus */

#endif /* end of #ifndef ADEC_H */
