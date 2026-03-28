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

#ifndef OT_COMMON_SYSKOL_H
#define OT_COMMON_SYSKOL_H

#include "ot_type.h"

#ifdef __cplusplus
extern "C" {
#endif /* End of #ifdef __cplusplus */

typedef enum {
    OT_SYSKOL_CAPTURE_MODE_NORMAL = 0, /* capture frame continuously */
    OT_SYSKOL_CAPTURE_MODE_SINGLE,     /* capture one frame after syskol_suspend or syskol_sleep done */
    OT_SYSKOL_CAPTURE_MODE_BUTT
} ot_syskol_capture_mode;

typedef enum {
    OT_SYSKOL_SLEEP_MODE_NONE,    /* next sleep with nothing */
    OT_SYSKOL_SLEEP_MODE_LIGHT,   /* next sleep light, only cpu run with slow freq */
    OT_SYSKOL_SLEEP_MODE_DEEP,    /* next sleep deep, all ip need stop working, sensor run with standby */
    OT_SYSKOL_SLEEP_MODE_USER,    /* next sleep with user config, some ip could work commpared with deep mode */
    OT_SYSKOL_SLEEP_MODE_BUTT
} ot_syskol_sleep_mode;

typedef union {
    struct {
        td_u32 audio_cken : 1;
    } bits;
    td_u32 cken_mask;
} ot_syskol_sleep_user_param;

typedef struct {
    ot_syskol_capture_mode capture_mode; /* kol capture frame mode */
    ot_syskol_sleep_mode   sleep_mode;   /* kol sleep mode */
    ot_syskol_sleep_user_param user_param; /* kol user param */
} ot_syskol_param;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* OT_COMMON_SYSKOL_H */
