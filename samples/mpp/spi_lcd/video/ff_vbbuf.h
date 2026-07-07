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

#ifndef OT_VDEC_FRAME_BUFFER_H
#define OT_VDEC_FRAME_BUFFER_H

#include "ot_type.h"

typedef struct {
    td_void *vir_addr;
    td_u64 phy_addr;
    td_u32 blk_hdl;
    td_u32 pool_id;
} vb_vdec_buffer;

td_s32 ot_vdec_frame_buffer_alloc(td_u32 size, vb_vdec_buffer *buffer);

td_void ot_vdec_frame_buffer_free(const vb_vdec_buffer *buffer);

#endif /* OT_VDEC_FRAME_BUFFER_H */

