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

#ifndef __OT_MAPI_VENC_H__
#define __OT_MAPI_VENC_H__

#include "ot_mapi_venc_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/**
 * @brief init video encode instance.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[in] vencAttr OT_MAPI_VENC_Attr *: the attribute of VENC instance.
 * @return 0  init video encode instance success.
 * @return Non 0  init video encode instance fail.
 */
TD_S32 SS_MAPI_VENC_Init(TD_HANDLE vencHdl, const OT_MAPI_VENC_Attr *vencAttr);

/**
 * @brief deinit video encode instance.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @return 0  deinit video encode instance success.
 * @return Non 0  deinit video encode instance fail.
 */
TD_S32 SS_MAPI_VENC_Deinit(TD_HANDLE vencHdl);

/**
 * @brief register callback for video encode instance.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[in] vencCB OT_MAPI_VENC_CallBack *: callback function of VENC.
 * @return 0  register callback for video encode instance success.
 * @return Non 0  register callback for video encode instance fail.
 */
TD_S32 SS_MAPI_VENC_RegisterCallback(TD_HANDLE vencHdl, const OT_MAPI_VENC_CallBack *vencCB);

/**
 * @brief unregister callback for video encode instance.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[in] vencCB OT_MAPI_VENC_CallBack *: callback function of VENC.
 * @return 0  unregister callback for video encode instance success.
 * @return Non 0  unregister callback for video encode instance fail.
 */
TD_S32 SS_MAPI_VENC_UnRegisterCallback(TD_HANDLE vencHdl, const OT_MAPI_VENC_CallBack *vencCB);

/**
 * @brief start video encode instance.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[in] frameCnt TD_S32: the frame count of VENC will to do;
              OT_MAPI_VENC_LIMITLESS_FRAME_COUNT :VENC Will not automatically stop
 *            N( N > 0) :VENC will automatically stop after encode N frame data.
 * @return 0  start video encode instance success.
 * @return Non 0  start video encode instance fail.
 */
TD_S32 SS_MAPI_VENC_Start(TD_HANDLE vencHdl, TD_S32 frameCnt);

/**
 * @brief stop video encode instance.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @return 0  stop video encode instance success.
 * @return Non 0  stop video encode instance fail.
 */
TD_S32 SS_MAPI_VENC_Stop(TD_HANDLE vencHdl);

/**
 * @brief venc bind vcap.
 * @param[in] vcapPipeHdl TD_HANDLE: handle of vcap pipe.
 * @param[in] pipeChnHdl TD_HANDLE: handle of vcap chn.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @return 0  venc bind vcap success.
 * @return Non 0  venc bind vcap fail.
 */
TD_S32 SS_MAPI_VENC_BindVcap(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl, TD_HANDLE vencHdl);

/**
 * @brief venc unbind vcap.
 * @param[in] vcapPipeHdl TD_HANDLE: handle of vcap pipe.
 * @param[in] pipeChnHdl TD_HANDLE: handle of vcap chn.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @return 0  venc unbind vcap success.
 * @return Non 0  venc unbind vcap fail.
 */
TD_S32 SS_MAPI_VENC_UnBindVcap(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl, TD_HANDLE vencHdl);

/**
 * @brief venc bind VProc.
 * @param[in] vprocHdl TD_HANDLE: handle of video processor.
 * @param[in] vportHdl TD_HANDLE: handle of video port.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[in] stitch TD_BOOL: stitch or not.
 * @return 0  venc bind VProc success.
 * @return Non 0  venc bind VProc fail.
 */
TD_S32 SS_MAPI_VENC_BindVproc(TD_HANDLE vprocHdl, TD_HANDLE vportHdl, TD_HANDLE vencHdl, TD_BOOL stitch);

/**
 * @brief venc unbind VProc.
 * @param[in] vprocHdl TD_HANDLE: handle of video processor.
 * @param[in] vportHdl TD_HANDLE: handle of video port.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[in] stitch TD_BOOL: stitch or not.
 * @return 0  venc unbind VProc success.
 * @return Non 0  venc unbind VProc fail.
 */
TD_S32 SS_MAPI_VENC_UnBindVproc(TD_HANDLE vprocHdl, TD_HANDLE vportHdl, TD_HANDLE vencHdl, TD_BOOL stitch);

/**
 * @brief set video encode attribute.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[in] vencAttr OT_MAPI_VENC_Attr *: the attribute of VENC instance.
 * @return 0  set video encode attribute success.
 * @return Non 0  set video encode attribute fail.
 */
TD_S32 SS_MAPI_VENC_SetAttr(TD_HANDLE vencHdl, const OT_MAPI_VENC_Attr *vencAttr);

/**
 * @brief get video encode attribute.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[out] vencAttr OT_MAPI_VENC_Attr *: the attribute of VENC instance.
 * @return 0  get video encode attribute success.
 * @return Non 0  get video encode attribute fail.
 */
TD_S32 SS_MAPI_VENC_GetAttr(TD_HANDLE vencHdl, OT_MAPI_VENC_Attr *vencAttr);

/**
 * @brief request venc IDR.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @return 0  request venc IDR success.
 * @return Non 0  request venc IDR fail.
 */
TD_S32 SS_MAPI_VENC_RequestIDR(TD_HANDLE vencHdl);

/**
 * @brief set video encode extend attribute.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[in] cmd OT_MAPI_VENC_Cmd: command of set VENC extend attribute.
 * @param[in] attr TD_VOID *: the extend attribute of VENC instance.
 * @param[in] attrLen TD_U32: length of the extend attribute.
 * @return 0  set video encode extend attribute success.
 * @return Non 0  set video encode extend attribute fail.
 */
TD_S32 SS_MAPI_VENC_SetAttrEx(TD_HANDLE vencHdl, OT_MAPI_VENC_Cmd cmd, const TD_VOID *attr, TD_U32 attrLen);

/**
 * @brief get video encode extend attribute.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[in] cmd OT_MAPI_VENC_Cmd: command of set VENC extend attribute.
 * @param[out] attr TD_VOID *: the extend attribute of VENC instance.
 * @param[in] attrLen TD_U32: length of the extend attribute.
 * @return 0  get video encode extend attribute success.
 * @return Non 0  get video encode extend attribute fail.
 */
TD_S32 SS_MAPI_VENC_GetAttrEx(TD_HANDLE vencHdl, OT_MAPI_VENC_Cmd cmd, TD_VOID *attr, TD_U32 attrLen);

/**
 * @brief send video frame to venc.
 * @param[in] vencHdl TD_HANDLE: handle of VENC.
 * @param[in] framedata OT_MAPI_FrameData: video frame data attribute.
 * @param[in] timeout TD_S32: timeout of millisecond.
 * @return 0  get video encode extend attribute success.
 * @return Non 0  get video encode extend attribute fail.
 */
TD_S32 SS_MAPI_VENC_SendFrame(TD_HANDLE vencHdl, const OT_MAPI_FrameData *framedata, TD_S32 timeout);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_VENC_H__ */
