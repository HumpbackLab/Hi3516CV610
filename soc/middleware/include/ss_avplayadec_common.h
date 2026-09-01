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

#ifndef SS_AVPLAYADEC_COMMON_H
#define SS_AVPLAYADEC_COMMON_H

#include "ot_common.h"
#include "ot_mw_type.h"
#include "ot_common_adec.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#define ADEC_ERR_BASE 0x1000

#define ADEC_ERR_ILLEGAL_PARA    (ADEC_ERR_BASE + 1)
#define ADEC_ERR_STREAM_BUF_FULL (ADEC_ERR_BASE + 2)
#define ADEC_ERR_FRAME_BUF_EMPTY (ADEC_ERR_BASE + 3)
#define ADEC_ERR_DLOPEN          (ADEC_ERR_BASE + 4)
#define ADEC_ERR_REGED           (ADEC_ERR_BASE + 5)
#define ADEC_ERR_NOTREG          (ADEC_ERR_BASE + 6)
#define ADEC_ERR_DLSYM           (ADEC_ERR_BASE + 7)
#define ADEC_RECEIVE_EOS         (ADEC_ERR_BASE + 10)

#define MAX_FF_LIB_NAME_LEN  1024

#define MAX_PLUGIN_NAME_LEN  256

#define MAX_ADEC_CAPBILITY_NUM  20

#define OT_PT_PCM 200


typedef struct {
    ot_audio_frame_info *audioFrameInfo;
} OT_AVPLAYADEC_AudioOutInfo;


typedef struct {
    ot_payload_type decType;
    ot_adec_chn adecChn;
    TD_U32 bufSize;
    TD_U32 channelCnt;
    TD_U32 bitRate;
    TD_U32 cacheFrameNum;
} OT_AVPLAYADEC_NativeContext;

typedef struct {
    TD_S32 (*pfnCreate)(void **pluginHandle, OT_AVPLAYADEC_NativeContext *attr);
    TD_S32 (*pfnDestroy)(void *pluginHandle);
    TD_S32 (*pfnStart)(void *pluginHandle);
    TD_S32 (*pfnStop)(void *pluginHandle);
    TD_S32 (*pfnReset)(void *pluginHandle);
    TD_S32 (*pfnSendStream)(void *adecHdl, ot_audio_stream *adecStream, TD_BOOL block);
    TD_S32 (*pfnGetFrame)(void *adecHdl, OT_AVPLAYADEC_AudioOutInfo *outInfo, TD_BOOL block);
    TD_S32 (*pfnReleaseFrame)(void *adecHdl, OT_AVPLAYADEC_AudioOutInfo *outInfo);
    TD_S32 (*pfnInvoke)(void *pluginHandle, TD_U32 cmd, void *arg1, void *arg2);
} OT_AVPLAYADEC_AudioDecoder;

void *SS_AVPLAYADEC_ImplRegister(void);

TD_S32 SS_AVPLAYADEC_ImplUnRegister(void);

TD_S32 SS_AVPLAYADEC_RegisterDecoder(const char *filePath, TD_U32 nameLen);

TD_S32 SS_AVPLAYADEC_UnRegisterDecoder(const TD_CHAR decoderFile[], TD_U32 nameLen);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* SS_AVPLAYADEC_COMMON_H */

