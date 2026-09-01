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

#ifndef __OT_MAPI_HDMI_H__
#define __OT_MAPI_HDMI_H__

#include "ot_mapi_hdmi_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/** \addtogroup     HDMI */
/** @{ */ /** <!-- [HDMI] */

#ifdef SUPPORT_HDMI
/**
 * @brief init hdmi.
 * @param[in] hdmiId OT_MAPI_HDMI_Id: handle of hdmi.
 * @param[in] hdmiCallBackFunc OT_MAPI_HDMI_CallBackFunc: hdmi event Callback info.
 * @return 0 init hdmi success.
 * @return Non 0 init hdmi failed.
 */
TD_S32 SS_MAPI_HDMI_Init(OT_MAPI_HDMI_Id hdmiId, const OT_MAPI_HDMI_CallBackFunc *hdmiCallBackFunc);

/**
 * @brief deinit hdmi.
 * @param[in] hdmiId OT_MAPI_HDMI_Id: handle of hdmi.
 * @return 0 deinit hdmi success.
 * @return Non 0 deinit hdmi failed.
 */
TD_S32 SS_MAPI_HDMI_Deinit(OT_MAPI_HDMI_Id hdmiId);

/**
 * @brief get sink capability.
 * @param[in] hdmiId OT_MAPI_HDMI_Id: handle of hdmi.
 * @param[out] sinkCapability OT_MAPI_HDMI_SinkCapability: the capability of sink.
 * @return 0 get sink capability success.
 * @return Non 0 get sink capability failed.
 */
TD_S32 SS_MAPI_HDMI_GetSinkCapability(OT_MAPI_HDMI_Id hdmiId, OT_MAPI_HDMI_SinkCapability *sinkCapability);

/**
 * @brief get hdmi attr.
 * @param[in] hdmiId OT_MAPI_HDMI_Id: handle of hdmi.
 * @param[out] hdmiAttr OT_MAPI_HDMI_Attr: the attr of hdmi.
 * @return 0 get hdmi attr success.
 * @return Non 0 get hdmi attr failed.
 */
TD_S32 SS_MAPI_HDMI_GetAttr(OT_MAPI_HDMI_Id hdmiId, OT_MAPI_HDMI_Attr *hdmiAttr);

/**
 * @brief set hdmi attr.
 * @param[in] hdmiId OT_MAPI_HDMI_Id: handle of hdmi.
 * @param[in] hdmiAttr OT_MAPI_HDMI_Attr: the attr of hdmi.
 * @return 0 set hdmi attr success.
 * @return Non 0 set hdmi attr failed.
 */
TD_S32 SS_MAPI_HDMI_SetAttr(OT_MAPI_HDMI_Id hdmiId, const OT_MAPI_HDMI_Attr *hdmiAttr);

/**
 * @brief start hdmi.
 * @param[in] hdmiId OT_MAPI_HDMI_Id: handle of hdmi.
 * @return 0 start hdmi success.
 * @return Non 0 start hdmi failed.
 */
TD_S32 SS_MAPI_HDMI_Start(OT_MAPI_HDMI_Id hdmiId);

/**
 * @brief stop hdmi.
 * @param[in] hdmiId OT_MAPI_HDMI_Id: handle of hdmi.
 * @return 0 stop hdmi success.
 * @return Non 0 stop hdmi failed.
 */
TD_S32 SS_MAPI_HDMI_Stop(OT_MAPI_HDMI_Id hdmiId);
#endif

/** @} */ /** <!-- ==== HDMI End ==== */
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_HDMI_H__ */

