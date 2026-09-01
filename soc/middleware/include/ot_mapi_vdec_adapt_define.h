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

#ifndef __OT_MAPI_VDEC_ADAPT_DEFINE_H__
#define __OT_MAPI_VDEC_ADAPT_DEFINE_H__

#include "ot_mapi_comm_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

typedef struct {
    TD_U32 streamLen; /* stream len */
    TD_U64 timeStamp; /* time stamp */
    TD_U64 privateData; /* only valid by OT_MAPI_VDEC_VIDEO_MODE_FRAME or OT_MAPI_VDEC_VIDEO_MODE_COMPAT. */
    TD_BOOL endOfFrame; /* is the end of a frame */
    TD_BOOL endOfStream; /* is the end of all stream */
    TD_BOOL display; /* is the current frame displayed. only valid by OT_MAPI_VDEC_VIDEO_MODE_FRAME */
    TD_U8 *MAPI_ALIGN_ATTRIBUTE streamAddr; /* stream address */
} OT_MAPI_VDEC_Stream;

typedef enum {
    OT_MAPI_VDEC_VIDEO_DEC_MODE_IPB = 0,
    OT_MAPI_VDEC_VIDEO_DEC_MODE_IP,
    OT_MAPI_VDEC_VIDEO_DEC_MODE_I,
    OT_MAPI_VDEC_VIDEO_DEC_MODE_BUTT
} OT_MAPI_VDEC_VideoDecMode;

typedef enum {
    OT_MAPI_VDEC_VIDEO_OUTPUT_ORDER_DISP = 0,
    OT_MAPI_VDEC_VIDEO_OUTPUT_ORDER_DEC,
    OT_MAPI_VDEC_VIDEO_OUTPUT_ORDER_BUTT
} OT_MAPI_VDEC_VideoOutputOrder;

typedef enum {
    OT_MAPI_VDEC_QUICK_MARK_ADAPT = 0,
    OT_MAPI_VDEC_QUICK_MARK_FORCE,
    OT_MAPI_VDEC_QUICK_MARK_NONE,
    OT_MAPI_VDEC_QUICK_MARK_BUTT
} OT_MAPI_VDEC_QuickMarkMode;

typedef struct {
    /* TD_FALSE: output base layer; TD_TRUE: output enhance layer; default: TD_FALSE */
    TD_BOOL enableCompositeDec;
    /* TD_FALSE: don't support slice low latency; TD_TRUE: support slice low latency; default: TD_FALSE */
    TD_BOOL enableSliceInput;
    TD_S32 errThreshold; /* Range: [0, 100];
                 threshold for stream error process, 0: discard with any error, 100 : keep data with any error */
    OT_MAPI_VDEC_VideoDecMode decMode; /* decode mode,
                 0: deocde IPB frames, 1: only decode I frame & P frame , 2: only decode I frame */
    OT_MAPI_VDEC_VideoOutputOrder outputOrder; /* frames output order,
                 0: the same with display order , 1: the same width decoder order */
    OT_MAPI_CompressMode compressMode; /* compress mode */
    OT_MAPI_VideoFormat  videoFormat;   /* video format */
    OT_MAPI_VDEC_QuickMarkMode quickMarkMode;
} OT_MAPI_VDEC_VideoParam;

typedef enum {
    OT_MAPI_VDEC_VIDEO_MODE_STREAM = 0, /* send by stream */
    OT_MAPI_VDEC_VIDEO_MODE_FRAME,      /* send by frame  */
    OT_MAPI_VDEC_VIDEO_MODE_COMPAT,     /* One frame supports multiple packets sending. */
           /* The current frame is considered to end when bEndOfFrame is equal to TD_TRUE */
    OT_MAPI_VDEC_VIDEO_MODE_BUTT
} OT_MAPI_VDEC_VideoMode;

typedef struct {
    TD_U32 refFrameNum;        /* Range: [0, 16]; reference frame num. */
    TD_BOOL temporalMvpEnable; /* specifies whether temporal motion vector predictors
                                                     can be used for inter prediction */
    TD_U32 tmvBufSize;         /* tmv buffer size(Byte) */
} OT_MAPI_VDEC_VideoAttr;

typedef struct {
    OT_MAPI_PixelFormat pxelFormat; /* out put pixel format */
    TD_U32 alpha; /* Range: [0, 255]; value 0 is transparent. */
    /* [0 ,127]   is deemed to transparent when enPixelFormat is ARGB1555 or ABGR1555
     * [128 ,256] is deemed to non-transparent when enPixelFormat is ARGB1555 or ABGR1555
     */
} OT_MAPI_VDEC_PictureParam;

typedef struct {
    OT_MAPI_PayloadType type; /* video type to be decoded   */
    TD_U32 displayFrameNum;      /* Range: [0, 16]; display frame num */
    union {
        OT_MAPI_VDEC_VideoParam vdecVideoParam;     /* structure with video ( h265/h264) */
        OT_MAPI_VDEC_PictureParam vdecPictureParam; /* structure with picture (jpeg/mjpeg ) */
    };
} OT_MAPI_VDEC_AttrEx;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_COMM_ADAPT_DEFINE_H_ */
