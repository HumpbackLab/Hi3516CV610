/*
 * Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __SCENE_H__
#define __SCENE_H__

#include "scene_loadparam.h"

td_s32 scene_init(const td_char *dir_name, td_u32 route_num);
td_s32 scene_deinit(td_void);
td_s32 scene_resume(td_void);
td_s32 scene_pause(td_void);
td_s32 scene_run_once(td_void);
td_s32 scene_set_scene_mode(td_u32 mode);
#endif
