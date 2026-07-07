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

#ifndef AVPLAYER_VDEC_MNG_H
#define AVPLAYER_VDEC_MNG_H

#include "ot_type.h"
#include "ot_common.h"

td_void vdec_mng_init(td_void);

td_void vdec_mng_deinit(td_void);

td_s32 vdec_mng_get_free_handle(ot_vdec_chn *vdec_chn);

td_s32 vdec_mng_free_handle(ot_vdec_chn vdec_chn);

#endif /* AVPLAYER_VDEC_MNG_H */
