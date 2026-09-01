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

#ifndef OT_MAPI_VENC_ARCH_DEFINE_H
#define OT_MAPI_VENC_ARCH_DEFINE_H

#include "ot_mw_type.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

/* the nalu type of H265E */
typedef enum {
    OT_MAPI_VENC_H265E_NALU_BSLICE = 0,                          /* B SLICE types */
    OT_MAPI_VENC_H265E_NALU_PSLICE = 1,                          /* P SLICE types */
    OT_MAPI_VENC_H265E_NALU_ISLICE = 2,                          /* I SLICE types */
    OT_MAPI_VENC_H265E_NALU_IDRSLICE = 19,                       /* IDR SLICE types */
    OT_MAPI_VENC_H265E_NALU_VPS    = 32,                         /* VPS types */
    OT_MAPI_VENC_H265E_NALU_SPS    = 33,                         /* SPS types */
    OT_MAPI_VENC_H265E_NALU_PPS    = 34,                         /* PPS types */
    OT_MAPI_VENC_H265E_NALU_SEI    = 39,                         /* SEI types */
    OT_MAPI_VENC_H265E_NALU_ENHANCE  = 64,

    OT_MAPI_VENC_H265E_NALU_BUTT
} OT_MAPI_VENC_H265ENaluType;

typedef enum {
    OT_MAPI_VENC_SVAC3_NALU_FORBIDDEN = 0,
    OT_MAPI_VENC_SVAC3_NALU_NRAP_PATCH = 1,
    OT_MAPI_VENC_SVAC3_NALU_RAPI_PATCH = 2,
    OT_MAPI_VENC_SVAC3_NALU_PIC_HEAD = 3,
    OT_MAPI_VENC_SVAC3_NALU_IDR_PATCH = 4,
    OT_MAPI_VENC_SVAC3_NALU_EXTENSION = 5,
    OT_MAPI_VENC_SVAC3_NALU_SEI = 6,
    OT_MAPI_VENC_SVAC3_NALU_SPS = 7,
    OT_MAPI_VENC_SVAC3_NALU_PPS = 8,
    OT_MAPI_VENC_SVAC3_NALU_SEC_PS = 9,
    OT_MAPI_VENC_SVAC3_NALU_AUTH_DATA = 10,
    OT_MAPI_VENC_SVAC3_NALU_EOS = 11,
    OT_MAPI_VENC_SVAC3_NALU_CRR_NDP_PATCH = 12,
    OT_MAPI_VENC_SVAC3_NALU_RL_PATCH = 14,
    OT_MAPI_VENC_SVAC3_NALU_PIC_DL = 15,
    OT_MAPI_VENC_SVAC3_NALU_EOCVS = 16,
    OT_MAPI_VENC_SVAC3_NALU_CRR_DP_PATCH = 17,
    OT_MAPI_VENC_SVAC3_NALU_CRR_DL_PATCH = 18,
    OT_MAPI_VENC_SVAC3_NALU_CRR_PRIVACY = 19,
    OT_MAPI_VENC_SVAC3_NALU_BUTT
} OT_MAPI_VENC_SVAC3ENaluType;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef OT_MAPI_VENC_ARCH_DEFINE_H */
