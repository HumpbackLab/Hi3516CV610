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

#ifndef __OT_MAPI_VDEC_DEFINE_H__
#define __OT_MAPI_VDEC_DEFINE_H__

#include "ot_mapi_errno.h"
#include "ot_mapi_comm_define.h"
#include "ot_mapi_vdec_adapt_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

/* error code for venc */
#define OT_MAPI_VDEC_EHANDLE_ILLEGAL \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_INVALID_CHNID)
#define OT_MAPI_VDEC_EILLEGAL_PARAM \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_ILLEGAL_PARAM)
#define OT_MAPI_VDEC_EEXIST        OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_EXIST)
#define OT_MAPI_VDEC_EUNEXIST      OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_UNEXIST)
#define OT_MAPI_VDEC_ENULL_PTR     OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NULL_PTR)
#define OT_MAPI_VDEC_ENOT_PERM     OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_PERM)
#define OT_MAPI_VDEC_ENOMEM        OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOMEM)
#define OT_MAPI_VDEC_ENOT_INITED   OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_SYS_NOTREADY)
#define OT_MAPI_VDEC_EBUF_EMPTY    OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_BUF_EMPTY)
#define OT_MAPI_VDEC_EBUSY         OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_BUSY)
#define OT_MAPI_VDEC_EOPERATE_FAIL OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_OPERATE_FAIL)
/* deinit not all */
#define OT_MAPI_VDEC_ENOTALL     OT_MAPI_DEF_ERR(OT_MAPI_MOD_VDEC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_ALL)


typedef enum {
    OT_MAPI_VDEC_MODE_COMMON = 0, /* get frame by massage */
    OT_MAPI_VDEC_MODE_FAST,       /* get frame by datafifo  */
    OT_MAPI_VDEC_MODE_BUTT
} SS_MAPI_VDEC_GetFrameMode;

typedef struct {
    OT_MAPI_PayloadType type;       /* video type to be decoded   */
    OT_MAPI_VDEC_VideoMode mode;    /* send by stream or by frame */
    SS_MAPI_VDEC_GetFrameMode getFrameMode;
    TD_U32 picWidth;                /* max pic width */
    TD_U32 picHeight;               /* max pic height */
    TD_U32 streamBufSize;           /* stream buffer size(Byte) */
    TD_U32 frameBufSize;            /* frame buffer size(Byte) */
    TD_U32 frameBufCnt;
    TD_BOOL userVbFlag;
    union {
        OT_MAPI_VDEC_VideoAttr vdecVideoAttr; /* structure with video ( h264/h265) */
    };
} OT_MAPI_VDEC_Attr;

typedef struct {
    OT_MAPI_PayloadType type; /* video type to be decoded */
    TD_U32 leftStreamBytes; /* left stream bytes waiting for decode */
    TD_U32 leftStreamFrames; /* left frames waiting for decode,only valid for VIDEO_MODE_FRAME */
    TD_U32 leftPics; /* pics waiting for output */
    TD_BOOL startRecvStream; /* had started recv stream? */
    TD_U32 recvStreamFrames; /* how many frames of stream has been received. valid when send by frame. */
    TD_U32 decodeStreamFrames; /* how many frames of stream has been decoded. valid when send by frame. */
    TD_U32 width; /* the width of the currently decoded stream */
    TD_U32 height; /* the height of the currently decoded stream */
} OT_MAPI_VDEC_Status;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif
