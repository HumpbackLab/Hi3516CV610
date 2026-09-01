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

#ifndef __OT_MAPI_ADEC_H__
#define __OT_MAPI_ADEC_H__

#include "ot_mapi_adec_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/** \addtogroup     ADEC */
/** @{ */  /** <!-- [ADEC] */

/**
 * @brief init audio Decode.
 * @param[in] adecHdl TD_HANDLE:handle of audio Decode.
 * @param[in] adecAttr OT_MAPI_ADEC_Attr *:adec attr.
 * @return 0  init adec success.
 * @return Non 0  init adec fail.
 */
TD_S32 SS_MAPI_ADEC_Init(TD_HANDLE adecHdl, const OT_MAPI_ADEC_Attr *adecAttr);

/**
 * @brief deinit audio Decode.
 * @param[in] adecHdl TD_HANDLE:handle of audio Decode.
 * @return 0  deinit adec success.
 * @return Non 0  deinit adec fail.
 */
TD_S32 SS_MAPI_ADEC_Deinit(TD_HANDLE adecHdl);

/**
 * @brief send audio frame to audio Decode.
 * @param[in] adecHdl TD_HANDLE:handle of audio Decode module.
 * @param[in] adecStream OT_MAPI_AUDIO_Stream *: audio frame data info
 * @param[in] block TD_BOOL: block sign
 * @return 0  send audio frame to adec success.
 * @return Non 0  send audio frame to adec fail.
 */
TD_S32 SS_MAPI_ADEC_SendStream(TD_HANDLE adecHdl, const OT_MAPI_AUDIO_Stream *adecStream, TD_BOOL block);

/**
 * @brief get pcm raw audio frame.
 * @param[in] adecHdl TD_HANDLE:handle of audio Decode module.
 * @param[out] audioFrameInfo OT_MAPI_AUDIO_FrameInfo *: audio frame info.
 * @param[in] block TD_BOOL: block sign.
 * @return 0  get pcm raw audio frame success.
 * @return Non 0  get pcm raw audio frame fail.
 */
TD_S32 SS_MAPI_ADEC_GetFrame(TD_HANDLE adecHdl, OT_MAPI_AUDIO_FrameInfo *audioFrameInfo, TD_BOOL block);

/**
 * @brief release pcm raw audio frame.
 * @param[in] adecHdl TD_HANDLE:handle of audio Decode module.
 * @param[in] audioFrameInfo OT_MAPI_AUDIO_FrameInfo *: audio frame info.
 * @return 0  release pcm raw audio frame success.
 * @return Non 0  release pcm raw audio frame fail.
 */
TD_S32 SS_MAPI_ADEC_ReleaseFrame(TD_HANDLE adecHdl, const OT_MAPI_AUDIO_FrameInfo *audioFrameInfo);

/**
 * @brief clean audio frame buf.
 * @param[in] adecHdl TD_HANDLE:handle of audio Decode module.
 * @return 0  clean audio frame buf success.
 * @return Non 0  clean audio frame buf fail.
 */
TD_S32 SS_MAPI_ADEC_SendEndOfStream(TD_HANDLE adecHdl);


/** @} */  /** <!-- ==== ADEC End ==== */

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_ADEC_H__ */
