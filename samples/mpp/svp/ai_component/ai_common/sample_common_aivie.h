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

#ifndef SAMPLE_COMMON_AI_VIE
#define SAMPLE_COMMON_AI_VIE

#include "ot_type.h"
#include "sample_comm.h"

#define OT_SAMPLE_AI_CHN_ORIGINAL_STREAM    0
#define OT_SAMPLE_AI_CHN_RESULT_STREAM      1

td_s32 sample_common_aivie_init(sample_vi_cfg *vi_cfg, sample_vpss_cfg *vpss_cfg);
td_s32 sample_common_aivie_deinit(sample_vi_cfg *vi_cfg);
td_void sample_common_aivie_get_vpss_cfg(td_s32 vpss_chn, sample_vpss_cfg *vpss_cfg);

#endif
