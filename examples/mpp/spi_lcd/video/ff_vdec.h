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

#ifndef AVPLAYER_FF_VDEC_H
#define AVPLAYER_FF_VDEC_H

#include "vdec_common.h"

td_s32 v_decoder_get_h264(av_video_decoder *decoder);
td_s32 v_decoder_get_jpeg(av_video_decoder *decoder);
td_s32 v_decoder_get_mjpeg(av_video_decoder *decoder);
td_s32 v_decoder_get_h265(av_video_decoder *decoder);
#endif
