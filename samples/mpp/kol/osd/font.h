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

#ifndef __FONT_H__
#define __FONT_H__

#include "ot_type.h"

#define FONT_WIDTH 8
#define FONT_HEIGHT 16
#define FONT_ENCODE_SIZE 16
#define MAX_FONT_STR_LEN 128
#define RESIZE_H 3
#define RESIZE_W 3

td_s32 font_disp_bmp(const td_char *str_content, td_u8 *bmp_data);
#endif
