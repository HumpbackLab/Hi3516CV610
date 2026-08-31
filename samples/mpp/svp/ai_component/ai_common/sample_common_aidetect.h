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

#ifndef SAMPLE_COMMON_AIDETECT
#define SAMPLE_COMMON_AIDETECT

#include "ss_mpi_aidetect.h"

#define OT_SAMPLE_AIDETECT_MAX_OUTPUT_RECT_NUM 10

td_s32 sample_common_aidetect_create(ot_aidetect_chn chn, td_char *model_path);
td_s32 sample_common_aidetect_destroy(ot_aidetect_chn chn);
td_s32 sample_common_aidetect_init_result(ot_aidetect_chn chn, ot_aidetect_result_array *result);
td_s32 sample_common_aidetect_deinit_result(ot_aidetect_result_array *result);
td_s32 sample_common_aidetect_process(ot_aidetect_chn chn, const ot_video_frame *frame,
    ot_aidetect_result_array *result);
#endif
