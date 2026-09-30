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

#ifndef __MEDIA_VENC_H__
#define __MEDIA_VENC_H__
#include "ot_type.h"
#include "ot_common.h"

#define START_YEAR 1900

typedef td_void (*pfn_notify_stream_finish)(ot_venc_chn venc_chn, td_u64 pts);
td_s32 media_venc_start_get_stream(ot_venc_chn *venc_chn, td_s32 cnt);
td_void media_venc_register_notify(pfn_notify_stream_finish notify_stream_finish);
td_void media_venc_unregister_notify(td_void);
td_void media_stop_venc(ot_venc_chn *venc_chn, td_s32 cnt);
td_void media_venc_enter_normal_notify(td_u32 rout_num);

#endif
