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

#ifndef SCENE_LOADPARAM_H
#define SCENE_LOADPARAM_H

#include "ot_scene.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


#define SCENE_MAX_VIDEOMODE 7

typedef struct {
    ot_scene_mode video_mode[SCENE_MAX_VIDEOMODE];
} ot_scene_video_mode;


/* *
 * @brief Get IniParam
 * @param[in]  dir_name : sensor ini dir
 * @param[in]  scene_param : SceneParam
 * @param[in]  video_mode : VideoMode Param
 * @return   0 success, non-zero error code.
 * @exception    None
 * @author    MobileCam Reference Develop Team
 * @date      2017/12/11
 */
td_s32 ot_scene_create_param(const td_char *dir_name, ot_scene_param *scene_param, ot_scene_video_mode *video_mode);


#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* End of #ifndef OT_SCENE_LOADPARAM_H */
