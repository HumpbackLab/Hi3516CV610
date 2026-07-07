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

#ifndef OT_AUDIO_DL_ADP_H
#define OT_AUDIO_DL_ADP_H

#include "ot_type.h"

td_s32 ot_audio_dlpath(td_char *lib_path);

td_s32 ot_audio_dlopen(td_void **lib_handle, td_char *lib_name);

td_s32 ot_audio_dlsym(td_void **func_handle, td_void *lib_handle, td_char *func_name);

td_s32 ot_audio_dlclose(td_void *lib_handle);

#endif
