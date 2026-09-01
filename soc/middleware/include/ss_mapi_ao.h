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

#ifndef __OT_MAPI_AO_H__
#define __OT_MAPI_AO_H__

#include "ot_mapi_ao_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/** \addtogroup     AO */
/** @{ */ /** <!-- [AO] */

/* Interface */
/**
 * @brief init ao device.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[in] aoAttr OT_MAPI_AO_Attr *:ao attr.
 * @return 0  init ao device success.
 * @return Non 0  init ao device fail.
 */
TD_S32 SS_MAPI_AO_Init(TD_HANDLE aoHdl, const OT_MAPI_AO_Attr *aoAttr);

/**
 * @brief deinit ao device.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @return 0  deinit ao device success.
 * @return Non 0  deinit ao device fail.
 */
TD_S32 SS_MAPI_AO_Deinit(TD_HANDLE aoHdl);

/**
 * @brief start ao device.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[in] aoChnHdl TD_HANDLE:handle of ao device chn.
 * @return 0  start ao device success.
 * @return Non 0  start ao device fail.
 */
TD_S32 SS_MAPI_AO_Start(TD_HANDLE aoHdl, TD_HANDLE aoChnHdl);

/**
 * @brief stop ao device.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[in] aoChnHdl TD_HANDLE:handle of ao device chn.
 * @return 0  stop ao device success.
 * @return Non 0  stop ao device fail.
 */
TD_S32 SS_MAPI_AO_Stop(TD_HANDLE aoHdl, TD_HANDLE aoChnHdl);

/**
 * @brief enable ao device vqe.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[in] aoChnHdl TD_HANDLE:handle of ao device chn.
 * @param[in] aoVqeAttr OT_MAPI_AO_VqeAttr *:vqe attr.
 * @return 0  enable ao device vqe success.
 * @return Non 0  enable ao device vqe fail.
 */
TD_S32 SS_MAPI_AO_EnableVqe(TD_HANDLE aoHdl, TD_HANDLE aoChnHdl, const OT_MAPI_AO_VqeAttr *aoVqeAttr);

/**
 * @brief disable ao device vqe.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[in] aoChnHdl TD_HANDLE:handle of ao device chn.
 * @return 0  disable ao device vqe success.
 * @return Non 0  disable ao device vqe fail.
 */
TD_S32 SS_MAPI_AO_DisableVqe(TD_HANDLE aoHdl, TD_HANDLE aoChnHdl);

/**
 * @brief bind ao device to adec.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[in] aoChnHdl TD_HANDLE:handle of ao device chn.
 * @param[in] adecHdl TD_HANDLE:handle of adec device.
 * @return 0  bind ao device to adec success.
 * @return Non 0  bind ao device to adec fail.
 */
TD_S32 SS_MAPI_AO_BindAdec(TD_HANDLE aoHdl, TD_HANDLE aoChnHdl, TD_HANDLE adecHdl);

/**
 * @brief unbind ao device to adec.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[in] aoChnHdl TD_HANDLE:handle of ao device chn.
 * @param[in] adecHdl TD_HANDLE:handle of adec device.
 * @return 0  unbind ao device to adec success.
 * @return Non 0  unbind ao device to adec fail.
 */
TD_S32 SS_MAPI_AO_UnbindAdec(TD_HANDLE aoHdl, TD_HANDLE aoChnHdl, TD_HANDLE adecHdl);

/**
 * @brief set ao volume.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[in] audioGain TD_S32:the value of ao gain.
 * @return 0  set ao volume success.
 * @return Non 0  set ao volume fail.
 */
TD_S32 SS_MAPI_AO_SetVolume(TD_HANDLE aoHdl, TD_S32 audioGain);

/**
 * @brief get ao volume.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[out] audioGain TD_S32 *:the value of ao gain.
 * @return 0  get ao volume success.
 * @return Non 0  get ao volume fail.
 */
TD_S32 SS_MAPI_AO_GetVolume(TD_HANDLE aoHdl, TD_S32 *audioGain);

/**
 * @brief set ao mute.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @return 0  set ao mute success.
 * @return Non 0  set ao mute fail.
 */
TD_S32 SS_MAPI_AO_Mute(TD_HANDLE aoHdl);

/**
 * @brief set ao unmute.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @return 0  set ao unmute success.
 * @return Non 0  set ao unmute fail.
 */
TD_S32 SS_MAPI_AO_Unmute(TD_HANDLE aoHdl);

/**
 * @brief send pcm raw audio frame to output.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[in] aoChnHdl TD_HANDLE:handle of ao device chn.
 * @param[in] audioFrame OT_MAPI_AUDIO_Frame *:audio frame info.
 * @param[in] timeout TD_U32:send frame time out.
 * @return 0  send pcm raw audio frame to output success.
 * @return Non 0  send pcm raw audio frame to output fail.
 */
TD_S32 SS_MAPI_AO_SendFrame(TD_HANDLE aoHdl, TD_HANDLE aoChnHdl, const OT_MAPI_AUDIO_Frame *audioFrame,
    TD_U32 timeout);

/**
 * @brief send sys frame.
 * @param[in] aoHdl TD_HANDLE:handle of ao device.
 * @param[in] audioFrame OT_MAPI_AUDIO_Frame *:audio frame info.
 * @param[in] timeout TD_U32:send frame time out.
 * @return 0  send sys frame success.
 * @return Non 0  send sys frame fail.
 */
TD_S32 SS_MAPI_AO_SendSysFrame(TD_HANDLE aoHdl, const OT_MAPI_AUDIO_Frame *audioFrame, TD_U32 timeout);

/** @} */ /** <!-- ==== AO ==== */

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_AO_H__ */
