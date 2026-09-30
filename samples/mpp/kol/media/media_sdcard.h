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

#ifndef __MEDIA_SDCARD_H__
#define __MEDIA_SDCARD_H__
#include "sample_comm.h"

#define SD_CARD_PATH "/home/sd/"

td_void sd_ensure_umount_success(td_void);
td_s32 sd_mount(td_void);
td_bool sd_is_card_mount(td_void);
td_void lock_handler(td_void);
td_void unlock_handler(td_void);

#endif
