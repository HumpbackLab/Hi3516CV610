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

#ifndef __OT_MAPI_DISP_H__
#define __OT_MAPI_DISP_H__

#include "ot_mapi_disp_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/** \addtogroup     Disp */
/** @{ */ /** <!-- [Disp] */

/**
 * @brief Init disp.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] dispAttr OT_MAPI_DISP_Attr *: disp attribute.
 * @return 0 init disp success.
 * @return Non 0 init disp failed.
 */
TD_S32 SS_MAPI_DISP_Init(TD_HANDLE dispHdl, const OT_MAPI_DISP_Attr *dispAttr);

/**
 * @brief deinit disp.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @return 0 deinit disp success.
 * @return Non 0 deinit disp failed.
 */
TD_S32 SS_MAPI_DISP_Deinit(TD_HANDLE dispHdl);

/**
 * @brief start disp.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] videoLayerAttr OT_MAPI_DISP_VideoLayerAttr *: the attribute of VideoLayer.
 * @return 0 start disp success.
 * @return Non 0 start disp failed.
 */
TD_S32 SS_MAPI_DISP_Start(TD_HANDLE dispHdl, const OT_MAPI_DISP_VideoLayerAttr *videoLayerAttr);

/**
 * @brief stop disp.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @return 0 stop disp success.
 * @return Non 0 stop disp failed.
 */
TD_S32 SS_MAPI_DISP_Stop(TD_HANDLE dispHdl);

/**
 * @brief set disp extend attr.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] cmd OT_MAPI_DISP_Cmd: command of set disp extend attribute.
 * @param[in] attr TD_VOID *: the extend attribute of disp instance.
 * @param[in] attrLen TD_U32: length of the extend attribute.
 * @return 0 set disp extend attr success.
 * @return Non 0 set disp extend attr failed.
 */
TD_S32 SS_MAPI_DISP_SetAttrEx(TD_HANDLE dispHdl, OT_MAPI_DISP_Cmd cmd, const TD_VOID *attr, TD_U32 attrLen);

/**
 * @brief get disp extend attribute.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] cmd OT_MAPI_DISP_Cmd: command of get disp extend attribute.
 * @param[out] attr TD_VOID *: the extend attribute of disp instance.
 * @param[in] attrLen TD_U32: length of the extend attribute.
 * @return 0 get disp extend attr success.
 * @return Non 0 get disp extend attr failed.
 */
TD_S32 SS_MAPI_DISP_GetAttrEx(TD_HANDLE dispHdl, OT_MAPI_DISP_Cmd cmd, TD_VOID *attr, TD_U32 attrLen);

/**
 * @brief set window attribute.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] wndHdl  TD_HANDLE: handle of window.
 * @param[in] wndAttr OT_MAPI_DISP_WindowAttr *: the attribute of window instance.
 * @return 0 set window attribute success.
 * @return Non 0 set window attribute failed.
 */
TD_S32 SS_MAPI_DISP_SetWindowAttr(TD_HANDLE dispHdl, TD_HANDLE wndHdl,
                                  const OT_MAPI_DISP_WindowAttr *wndAttr);

/**
 * @brief get window attribute.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] wndHdl  TD_HANDLE: handle of window.
 * @param[out] wndAttr OT_MAPI_DISP_WindowAttr *: the attribute of window instance.
 * @return 0 get window attribute success.
 * @return Non 0 get window attribute failed.
 */
TD_S32 SS_MAPI_DISP_GetWindowAttr(TD_HANDLE dispHdl, TD_HANDLE wndHdl, OT_MAPI_DISP_WindowAttr *wndAttr);

/**
 * @brief set window extend attribute.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] wndHdl  TD_HANDLE: handle of window.
 * @param[in] cmd OT_MAPI_DISP_WindowCmd: command of get window extend attribute.
 * @param[in] attr TD_VOID *: the extend attribute of window instance.
 * @param[in] attrLen TD_U32: length of the extend attribute.
 * @return 0 set window extend attribute success.
 * @return Non 0 set window extend attribute failed.
 */
TD_S32 SS_MAPI_DISP_SetWindowAttrEx(TD_HANDLE dispHdl, TD_HANDLE wndHdl, OT_MAPI_DISP_WindowCmd cmd,
    const TD_VOID *attr, TD_U32 attrLen);

/**
 * @brief get window extend attribute.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] wndHdl  TD_HANDLE: handle of window.
 * @param[in] cmd OT_MAPI_DISP_WindowCmd: command of get window extend attribute.
 * @param[out] attr TD_VOID *: the extend attribute of window instance.
 * @param[in] attrLen TD_U32: length of the extend attribute.
 * @return 0 get window extend attribute success.
 * @return Non 0 get window extend attribute failed.
 */
TD_S32 SS_MAPI_DISP_GetWindowAttrEx(TD_HANDLE dispHdl, TD_HANDLE wndHdl, OT_MAPI_DISP_WindowCmd cmd,
    TD_VOID *attr, TD_U32 attrLen);

/**
 * @brief start window.
 * @param[in] dispHdl TD_HANDLE: handle of disp
 * @param[in] wndHdl  TD_HANDLE: handle of window
 * @return 0 start window success.
 * @return Non 0 start window failed.
 */
TD_S32 SS_MAPI_DISP_StartWindow(TD_HANDLE dispHdl, TD_HANDLE wndHdl);

/**
 * @brief stop window.
 * @param[in] dispHdl TD_HANDLE: handle of disp
 * @param[in] wndHdl  TD_HANDLE: handle of window
 * @return 0 stop window success.
 * @return Non 0 stop window failed.
 */
TD_S32 SS_MAPI_DISP_StopWindow(TD_HANDLE dispHdl, TD_HANDLE wndHdl);

/**
 * @brief clear window.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] wndHdl  TD_HANDLE: handle of window.
 * @return 0 clear window success.
 * @return Non 0 clear window failed.
 */
TD_S32 SS_MAPI_DISP_ClearWindow(TD_HANDLE dispHdl, TD_HANDLE wndHdl);

/**
 * @brief send video frame to window.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] wndHdl  TD_HANDLE: handle of window.
 * @param[in] framedata OT_MAPI_FrameData: framedata info.
 * @return 0 send video frame to window success.
 * @return Non 0 send video frame to window failed.
 */
TD_S32 SS_MAPI_DISP_SendFrame(TD_HANDLE dispHdl, TD_HANDLE wndHdl, const OT_MAPI_FrameData *framedata);

/**
 * @brief disp bind vproc.
 * @param[in] grpHdl TD_HANDLE: handle of vproc.
 * @param[in] vportHdl  TD_HANDLE: handle of vproc port.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] wndHdl  TD_HANDLE: handle of window.
 * @param[in] isStitch TD_BOOL: vproc stitch flag.
 * @return 0 disp bind vproc success
 * @return Non 0 disp bind vproc failed
 */
TD_S32 SS_MAPI_DISP_BindVproc(TD_HANDLE grpHdl, TD_HANDLE vportHdl, TD_HANDLE dispHdl, TD_HANDLE wndHdl,
    TD_BOOL isStitch);

/**
 * @brief disp unbind vproc.
 * @param[in] grpHdl TD_HANDLE: handle of vproc.
 * @param[in] vportHdl  TD_HANDLE: handle of vproc port.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] wndHdl  TD_HANDLE: handle of window.
 * @param[in] isStitch TD_BOOL: vproc stitch flag.
 * @return 0 disp unbind vproc success
 * @return Non 0 disp unbind vproc failed
 */
TD_S32 SS_MAPI_DISP_UnBindVproc(TD_HANDLE grpHdl, TD_HANDLE vportHdl, TD_HANDLE dispHdl, TD_HANDLE wndHdl,
    TD_BOOL isStitch);

/**
 * @brief disp bind vcap.
 * @param[in] vcapPipeHdl TD_HANDLE: handle of vcap pipe.
 * @param[in] pipeChnHdl  TD_HANDLE: handle of vcap pipe chn.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] wndHdl  TD_HANDLE: handle of window.
 * @return 0 disp bind vcap success.
 * @return Non 0 disp bind vcap failed.
 */
TD_S32 SS_MAPI_DISP_BindVcap(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl, TD_HANDLE dispHdl, TD_HANDLE wndHdl);

/**
 * @brief disp unbind vcap.
 * @param[in] vcapPipeHdl TD_HANDLE: handle of vcap pipe.
 * @param[in] pipeChnHdl  TD_HANDLE: handle of vcap pipe chn.
 * @param[in] dispHdl TD_HANDLE: handle of disp.
 * @param[in] wndHdl  TD_HANDLE: handle of window.
 * @return 0 disp unbind vcap success.
 * @return Non 0 disp unbind vcap failed.
 */
TD_S32 SS_MAPI_DISP_UnBindVcap(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl, TD_HANDLE dispHdl, TD_HANDLE wndHdl);

/**
 * @brief  DISP bind VDEC
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[in] dispHdl TD_HANDLE: handle of DISP
 * @param[in] wndHdl  TD_HANDLE: handle of WINDOW
 * @return 0 indicate get success
 * @return Non 0 indicate get failed
 */
TD_S32 SS_MAPI_DISP_BindVdec(TD_HANDLE vdecHdl, TD_HANDLE dispHdl, TD_HANDLE wndHdl);

/**
 * @brief  DISP unbind VDEC
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[in] dispHdl TD_HANDLE: handle of DISP
 * @param[in] wndHdl  TD_HANDLE: handle of WINDOW
 * @return 0 indicate get success
 * @return Non 0 indicate get failed
 */
TD_S32 SS_MAPI_DISP_UnbindVdec(TD_HANDLE vdecHdl, TD_HANDLE dispHdl, TD_HANDLE wndHdl);

/** @} */ /** <!-- ==== Disp End ==== */
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_DISP_H__ */

