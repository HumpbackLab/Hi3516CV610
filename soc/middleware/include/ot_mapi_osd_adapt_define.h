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

#ifndef __OT_MAPI_OSD_ADAPT_DEFINE_H__
#define __OT_MAPI_OSD_ADAPT_DEFINE_H__

#include "ot_mapi_comm_adapt_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */


typedef enum {
    OT_MAPI_ATTACH_JPEG_MAIN = 0,
    OT_MAPI_ATTACH_JPEG_MPF0,
    OT_MAPI_ATTACH_JPEG_MPF1,
    OT_MAPI_ATTACH_JPEG_BUTT
} OT_MAPI_OSD_AttachDest;

typedef struct {
    OT_MAPI_PixelFormat pixelFormat;      /* Bitmap's pixel format */
    TD_U32 width;                         /* Bitmap's width */
    TD_U32 height;                        /* Bitmap's height */
    TD_VOID* MAPI_ALIGN_ATTRIBUTE data;   /* Address of Bitmap's data */
} OT_MAPI_OSD_Bitmap;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_OSD_ADAPT_DEFINE_H__ */
