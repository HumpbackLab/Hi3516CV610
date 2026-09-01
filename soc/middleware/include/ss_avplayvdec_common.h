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

#ifndef SS_AVPLAYVDEC_COMMON_H
#define SS_AVPLAYVDEC_COMMON_H

#include "ot_mw_type.h"
#include "ot_common.h"
#include "ot_common_video.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#define MAX_FF_LIB_NAME_LEN  1024

typedef struct {
    TD_U32 len;          /* W; stream len */
    TD_S64 pts;          /* W; time stamp */
    TD_BOOL endOfFrame;  /* W; is the end of a frame */
    TD_BOOL endOfStream; /* W; is the end of all stream */
    TD_BOOL display;     /* W; is the current frame displayed. only valid by OT_VDEC_SEND_MODE_FRAME */
    TD_U8 *addr;         /* W; stream address */
} OT_AVPLAYVDEC_Stream;

typedef struct {
    TD_U32 maxWidth;
    TD_U32 maxHeight;
    TD_U32 errRecover;
    TD_U32 bufSize;
    TD_U32 frameBufCnt;
    TD_VOID *priv;
    TD_BOOL useMmz;
    TD_U32 refFrameNum;
} OT_AVPLAYVDEC_Attr;

typedef struct {
    ot_video_frame_info *videoFrameInfo;
} OT_AVPLAYVDEC_VideoOutInfo;

#define VDEC_ERR_BASE  0x1000

#define VDEC_ERR_STREAM_BUF_FULL (VDEC_ERR_BASE + 1)

#define VDEC_ERR_FRAME_BUF_EMPTY (VDEC_ERR_BASE + 2)
#define VDEC_FRAME_BUF_EOS (VDEC_ERR_BASE + 3)

typedef struct {
    ot_payload_type type;        /* R, video type to be decoded */
    TD_U32 streamBufsizes;     /* R; stream buf size */
    TD_U32 leftStreamBytes;    /* R; left stream bytes waiting for decode */
    TD_U32 leftStreamFrames;   /* R; left frames waiting for decode,only valid for H264D_MODE_FRAME */
    TD_U32 leftPics;           /* R; pics waiting for output */
    TD_BOOL startRecvStream;   /* R; had started recv stream? */
    TD_U32 recvStreamFrames;   /* R; how many frames of stream has been received. valid when send by frame. */
    TD_U32 decodeStreamFrames; /* R; how many frames of stream has been decoded. valid when send by frame. */
} OT_AVPLAYVDEC_StatusInfo;

typedef struct {
    TD_S32 (*pfnCreate)(TD_VOID **vdecHdl, ot_payload_type vdecType, const OT_AVPLAYVDEC_Attr *vdecAttr);
    TD_S32 (*pfnDestroy)(const TD_VOID *vdecHdl);
    TD_S32 (*pfnStart)(const TD_VOID *vdecHdl);
    TD_S32 (*pfnStop)(const TD_VOID *vdecHdl);
    TD_S32 (*pfnSendStream)(const TD_VOID *vdecHdl, const OT_AVPLAYVDEC_Stream *vdecStream, TD_U32 timeout);
    TD_S32 (*pfnGetFrame)(const TD_VOID *vdecHdl, OT_AVPLAYVDEC_VideoOutInfo *outInfo,
        ot_video_frame_info *videoFrameInfo, td_u32 timeout);
    TD_S32 (*pfnReleaseFrame)(const TD_VOID *vdecHdl, OT_AVPLAYVDEC_VideoOutInfo *outInfo,
        const ot_video_frame_info *videoFrameInfo, td_u32 timeout);
    TD_S32 (*pfnReset)(const TD_VOID *vdecHdl);
    TD_S32 (*pfnGetStatus)(const TD_VOID *vdecHdl, OT_AVPLAYVDEC_StatusInfo *vdecStatus);
    TD_S32 (*pfnInvoke)(const TD_VOID *vdecHdl, TD_U32 cmd, const TD_VOID *arg1, const TD_VOID *arg2);
    TD_S32 (*pfnSetParameter)(const void *pluginHandle, TD_U32 deviceId);
    TD_VOID (*pfnDeinit)(TD_VOID);
} OT_AVPLAYVDEC_VideoDecoder;

void* SS_AVPLAYVDEC_DecoderImpl(void);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* SS_AVPLAYVDEC_COMMON_H */
