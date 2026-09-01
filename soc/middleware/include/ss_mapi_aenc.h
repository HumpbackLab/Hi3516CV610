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

#ifndef __OT_MAPI_AENC_H__
#define __OT_MAPI_AENC_H__

#include "ot_mapi_aenc_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/** \addtogroup     AENC */
/** @{ */ /** <!-- [AENC] */

/* Interface */
/**
 * @brief init audio encoder.
 * @param[in] aencHdl TD_HANDLE:handle of audio encoder.
 * @param[in] adecAttr OT_MAPI_AENC_Attr *:audio encoder attr.
 * @return 0  init adec success.
 * @return Non 0  init adec fail.
 */
TD_S32 SS_MAPI_AENC_Init(TD_HANDLE aencHdl, const OT_MAPI_AENC_Attr *aencAttr);

/**
 * @brief deinit audio encoder.
 * @param[in] aencHdl TD_HANDLE:handle of audio encoder.
 * @return 0  deinit adec success.
 * @return Non 0  deinit adec fail.
 */
TD_S32 SS_MAPI_AENC_Deinit(TD_HANDLE aencHdl);

/**
 * @brief start audio encoder.
 * @param[in] aencHdl TD_HANDLE:handle of audio encoder.
 * @return 0  start adec success.
 * @return Non 0  start adec fail.
 */
TD_S32 SS_MAPI_AENC_Start(TD_HANDLE aencHdl);

/**
 * @brief stop audio encoder.
 * @param[in] aencHdl TD_HANDLE:handle of audio encoder.
 * @return 0  stop adec success.
 * @return Non 0  stop adec fail.
 */
TD_S32 SS_MAPI_AENC_Stop(TD_HANDLE aencHdl);

/**
 * @brief set audio encoder mute.
 * @param[in] aencHdl TD_HANDLE:handle of audio encoder.
 * @param[in] enable TD_BOOL:enable audio encoder mute.
 * @return 0  set audio encoder mute success.
 * @return Non 0  set audio encoder mute fail.
 */
TD_S32 SS_MAPI_AENC_SetMute(TD_HANDLE aencHdl, TD_BOOL enable);

/**
 * @brief get audio encoder mute.
 * @param[in] aencHdl TD_HANDLE:handle of audio encode.
 * @param[out] enable TD_BOOL *:enable audio encoder mute.
 * @return 0  get audio encoder mute success.
 * @return Non 0  get audio encoder mute fail.
 */
TD_S32 SS_MAPI_AENC_GetMute(TD_HANDLE aencHdl, TD_BOOL *enable);

/**
 * @brief register audio encoder callback.
 * @param[in] aencHdl TD_HANDLE:handle of audio encoder.
 * @param[in] aencCB OT_MAPI_AENC_CallBack *:aenc callback info.
 * @return 0  register audio encoder callback success.
 * @return Non 0  register audio encoder callback fail.
 */
TD_S32 SS_MAPI_AENC_RegisterCallback(TD_HANDLE aencHdl, const OT_MAPI_AENC_CallBack *aencCB);

/**
 * @brief unregister audio encoder callback.
 * @param[in] aencHdl TD_HANDLE:handle of audio encoder.
 * @param[in] aencCB OT_MAPI_AENC_CallBack *:aenc callback info.
 * @return 0  unregister audio encoder callback success.
 * @return Non 0  unregister audio encoder callback fail.
 */
TD_S32 SS_MAPI_AENC_UnregisterCallback(TD_HANDLE aencHdl, const OT_MAPI_AENC_CallBack *aencCB);

/**
 * @brief bind audio encoder to acap device.
 * @param[in] acapHdl TD_HANDLE:handle of audio device.
 * @param[in] acapChnHdl TD_HANDLE:handle of audio device chn.
 * @param[in] aencHdl TD_HANDLE:handle of audio encoder.
 * @return 0  bind audio encoder to acap device success.
 * @return Non 0  bind audio encoder to acap device fail.
 */
TD_S32 SS_MAPI_AENC_BindACap(TD_HANDLE acapHdl, TD_HANDLE acapChnHdl, TD_HANDLE aencHdl);

/**
 * @brief unbind audio encode to acap device.
 * @param[in] acapHdl TD_HANDLE:handle of audio device.
 * @param[in] acapChnHdl TD_HANDLE:handle of audio device chn.
 * @param[in] aencHdl TD_HANDLE:handle of audio encoder.
 * @return 0  unbind audio encode from acap device success.
 * @return Non 0  unbind audio encoder from acap device fail.
 */
TD_S32 SS_MAPI_AENC_UnbindACap(TD_HANDLE acapHdl, TD_HANDLE acapChnHdl, TD_HANDLE aencHdl);

/**
 * @brief register audio encoder to audio encoder.
 * @param[in] audioFormat audio encoder format.
 * @return 0  register audio encoder to audio encoder success.
 * @return Non 0  register audio encoder to audio encoder fail.
 */
TD_S32 SS_MAPI_AENC_RegisterAudioEncoder(OT_MAPI_AUDIO_Format audioFormat);

/**
 * @brief unregister audio encoder to audio encode.
 * @param[in] audioFormat audio encoder format.
 * @return 0  unbind audio encode from acap device success.
 * @return Non 0  unbind audio encode from acap device fail.
 */
TD_S32 SS_MAPI_AENC_UnregisterAudioEncoder(OT_MAPI_AUDIO_Format audioFormat);

/**
 * @brief unregister audio encoder to audio encode.
 * @param[in] aencHdl TD_HANDLE:handle of audio encode.
 * @param[in] audioFrm OT_MAPI_AUDIO_Frame *:audio frame info.
 * @return 0  unregister audio encoder to audio encode success.
 * @return Non 0  unregister audio encoder to audio encode fail.
 */
TD_S32 SS_MAPI_AENC_SendFrame(TD_HANDLE aencHdl, const OT_MAPI_AUDIO_Frame *audioFrm);

/** @} */ /** <!-- ==== AENC End ==== */

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_AENC_H__ */
