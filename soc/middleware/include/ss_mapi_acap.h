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

#ifndef __OT_MAPI_ACAP_H__
#define __OT_MAPI_ACAP_H__

#include "ot_mapi_acap_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

/** \addtogroup     ACAP */
/** @{ */ /** <!-- [ACAP] */

/* Interface */
/**
 * @brief initialize acap attribute.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @param[in] acapAttr OT_MAPI_ACAP_Attr*:acap attr
 * @return 0  initialize acap attribute success.
 * @return Non 0  initialize acap attribute fail.
 */
TD_S32 SS_MAPI_ACAP_Init(TD_HANDLE acapHdl, const OT_MAPI_ACAP_Attr *acapAttr);

/**
 * @brief deinit acap attribute.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @return 0  deinit acap attribute success.
 * @return Non 0  deinit acap attribute fail.
 */
TD_S32 SS_MAPI_ACAP_Deinit(TD_HANDLE acapHdl);

/**
 * @brief start acap device.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @param[in] acapChnHdl TD_HANDLE:handle of audio capture device chn.
 * @return 0  start acap attribute success.
 * @return Non 0  start acap attribute fail.
 */
TD_S32 SS_MAPI_ACAP_Start(TD_HANDLE acapHdl, TD_HANDLE acapChnHdl);

/**
 * @brief stop acap device.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @param[in] acapChnHdl TD_HANDLE:handle of audio capture device chn.
 * @return 0  stop acap device success.
 * @return Non 0  stop acap device fail.
 */
TD_S32 SS_MAPI_ACAP_Stop(TD_HANDLE acapHdl, TD_HANDLE acapChnHdl);

/**
 * @brief enable acap record audio quality enhance.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @param[in] acapChnHdl TD_HANDLE:handle of audio capture device chn.
 * @return 0  enable acap record audio quality enhance success.
 * @return Non 0  enable acap record audio quality enhance fail.
 */
TD_S32 SS_MAPI_ACAP_EnableRecordVqe(TD_HANDLE acapHdl, TD_HANDLE acapChnHdl);

/**
 * @brief enable acap talk audio quality enhance.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @param[in] acapChnHdl TD_HANDLE:handle of audio capture device chn.
 * @param[in] aoHdl TD_HANDLE:handle of audio out device.
 * @return 0  enable acap talk audio quality enhance success.
 * @return Non 0  enable acap talk audio quality enhance fail.
 */
TD_S32 SS_MAPI_ACAP_EnableTalkVqe(TD_HANDLE acapHdl, TD_HANDLE acapChnHdl, TD_HANDLE aoHdl);

/**
 * @brief disable acap audio quality enhance.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @param[in] acapChnHdl TD_HANDLE:handle of audio capture device chn.
 * @return 0  disable acap audio quality enhance success.
 * @return Non 0  disable acap audio quality enhance fail.
 */
TD_S32 SS_MAPI_ACAP_DisableVqe(TD_HANDLE acapHdl, TD_HANDLE acapChnHdl);

/**
 * @brief set acap volume.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @param[in] audioGain TD_S32:the value of audio gain.
 * @return 0  set acap volume success.
 * @return Non 0  set acap volume fail.
 */
TD_S32 SS_MAPI_ACAP_SetVolume(TD_HANDLE acapHdl, TD_S32 audioGain);

/**
 * @brief get acap volume.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @param[out] audioGain TD_S32 *:the value of audio gain.
 * @return 0  get acap volume success.
 * @return Non 0  get acap volume fail.
 */
TD_S32 SS_MAPI_ACAP_GetVolume(TD_HANDLE acapHdl, TD_S32 *audioGain);

/**
 * @brief acap mute.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @return 0  acap mute success.
 * @return Non 0  acap mute fail.
 */
TD_S32 SS_MAPI_ACAP_Mute(TD_HANDLE acapHdl);

/**
 * @brief acap unmute.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @return 0  acap unmute success.
 * @return Non 0  acap unmute fail.
 */
TD_S32 SS_MAPI_ACAP_Unmute(TD_HANDLE acapHdl);

/**
 * @brief get acap frame.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @param[in] acapChnHdl TD_HANDLE:handle of audio capture device chn.
 * @param[out] audioFrm OT_MAPI_AUDIO_Frame *:audio frame info.
 * @param[out] aecFrm OT_MAPI_AEC_Frame *:aec frame info
 * @return 0  get acap frame success.
 * @return Non 0  get acap frame fail.
 */
TD_S32 SS_MAPI_ACAP_GetFrame(TD_HANDLE acapHdl, TD_HANDLE acapChnHdl, OT_MAPI_AUDIO_Frame *audioFrm,
                             OT_MAPI_AEC_Frame *aecFrm);

/**
 * @brief release acap frame.
 * @param[in] acapHdl TD_HANDLE:handle of audio capture device.
 * @param[in] acapChnHdl TD_HANDLE:handle of audio capture device chn.
 * @param[in] audioFrm OT_MAPI_AUDIO_Frame *:audio frame info.
 * @param[in] aecFrm OT_MAPI_AEC_Frame *:aec frame info
 * @return 0  release acap frame success.
 * @return Non 0  release acap frame fail.
 */
TD_S32 SS_MAPI_ACAP_ReleaseFrame(TD_HANDLE acapHdl, TD_HANDLE acapChnHdl, const OT_MAPI_AUDIO_Frame *audioFrm,
                                 const OT_MAPI_AEC_Frame *aecFrm);

/** @} */ /** <!-- ==== ACAP End ==== */

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_ACAP_H_ */
