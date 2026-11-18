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

#ifndef FF_VDEC_SOURCE_H
#define FF_VDEC_SOURCE_H

#include <pthread.h>
#include "ot_type.h"
#include "mbuf_define_ext.h"

#define SINGLE_FRAME_SLICE 0x5

#define ONE_SLICE 1

#define ANY_PAYLOAD 255

typedef struct {
    td_u64 phy_addr;
    td_void *vir_addr;
}ff_vdec_strem_buf;

typedef struct {
    ff_vdec_strem_buf stream_buf;
    pthread_mutex_t mbuf_lock;
    td_u32 bufsize;
    OT_MW_PTR buf_handle;
    pthread_mutex_t read_write_lock;
}ff_vdec_source;

td_s32 ff_vdec_source_create(ff_vdec_source *source, const td_char srcname[], td_u32 buf_size, td_u8 payload);

td_s32 ff_vdec_source_destory(ff_vdec_source *source);

td_s32 ff_vdec_source_reset(ff_vdec_source *source);

td_s32 ff_vdec_source_acquire_data(ff_vdec_source *source, ot_mbuf_sliceinfo *packet);

td_s32 ff_vdec_source_release_data(ff_vdec_source *source);

td_s32 ff_vdec_source_write_data(ff_vdec_source *source, ot_mbuf_sliceinfo *packet);

#endif /* __OT_NW_AVSOURCE_H__ */
