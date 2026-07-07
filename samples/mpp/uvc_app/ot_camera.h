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

#ifndef OT_CAMERA_H
#define OT_CAMERA_H

typedef enum ot_stream_type_e {
    OT_FORMAT_H264 = 0x1,
    OT_FORMAT_MJPEG = 0x2,
    OT_FORMAT_MJPG = 0x2,
    OT_FORMAT_YUV = 0x3,
    OT_FORMAT_YUV420 = 0x3
} ot_stream_type_e;

typedef enum ot_stream_resolution_e {
    OT_RESOLUTION_1080 = 0x1,
    OT_RESOLUTION_720 = 0x2,
    OT_RESOLUTION_360 = 0x3
} ot_stream_resolution_e;

typedef struct encoder_property {
    unsigned int format;
    unsigned int width;
    unsigned int height;
    unsigned int fps;
    unsigned char compsite;
} encoder_property;

typedef struct {
    unsigned short window_top;
    unsigned short window_left;
    unsigned short window_bottom;
    unsigned short window_right;
    unsigned short num_steps;
    unsigned short num_step_units;
} ct_window_params;

typedef struct {
    unsigned short roi_top;
    unsigned short roi_left;
    unsigned short roi_bottom;
    unsigned short roi_right;
    unsigned short auto_controls;
} region_of_interest_params;

#endif
