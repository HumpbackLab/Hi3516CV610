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
#ifndef OT_COMMON_BLA_H
#define OT_COMMON_BLA_H

#include "ot_common_video.h"
#include "ot_type.h"
#include "ot_errno.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    td_float x;
    td_float y;
} ot_point_f;

typedef struct {
    ot_point_f *master_coords;
    ot_point_f *slave_coords;
} ot_bla_calibration_info;

#define OT_ERR_BLA_NULL_PTR         OT_DEFINE_ERR(OT_ID_BLA, OT_ERR_LEVEL_ERROR, OT_ERR_NULL_PTR)
#define OT_ERR_BLA_ILLEGAL_PARAM    OT_DEFINE_ERR(OT_ID_BLA, OT_ERR_LEVEL_ERROR, OT_ERR_ILLEGAL_PARAM)
#define OT_ERR_BLA_NOT_SUPPORT      OT_DEFINE_ERR(OT_ID_BLA, OT_ERR_LEVEL_ERROR, OT_ERR_NOT_SUPPORT)

#ifdef __cplusplus
}
#endif
#endif /* OT_COMMON_BLA_H */
