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

#ifndef __OT_MAPI_VDEC_H__
#define __OT_MAPI_VDEC_H__

#include "ot_mapi_vdec_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

/**
 * @brief create video decode instance
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[in] vdecAttr OT_MAPI_VDEC_Attr: the attribute of VDEC instance
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_Init(TD_HANDLE vdecHdl, const OT_MAPI_VDEC_Attr *vdecAttr);

/**
 * @brief destroy video decode instance
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_Deinit(TD_HANDLE vdecHdl);

/**
 * @brief start video encode instance
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_Start(TD_HANDLE vdecHdl);

/**
 * @brief stop video encode instance
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_Stop(TD_HANDLE vdecHdl);

/**
 * @brief stop video encode instance
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[out] status OT_MAPI_VDEC_Status: status of VDEC
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_QueryStatus(TD_HANDLE vdecHdl, OT_MAPI_VDEC_Status *status);

/**
 * @brief set video encode attribute
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[in] vdecAttr OT_MAPI_VDEC_Attr: the attribute of VDEC instance
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_SetAttr(TD_HANDLE vdecHdl, const OT_MAPI_VDEC_Attr *vdecAttr);

/**
 * @brief get video encode attribute
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[out] vdecAttr OT_MAPI_VDEC_Attr: the attribute of VDEC instance
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_GetAttr(TD_HANDLE vdecHdl, OT_MAPI_VDEC_Attr *vdecAttr);

/**
 * @brief set video encode expand attribute
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[in] vdecAttrEx OT_MAPI_VDEC_Attr: the attribute of VDEC instance
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_SetAttrEx(TD_HANDLE vdecHdl, const OT_MAPI_VDEC_AttrEx *vdecAttrEx);

/**
 * @brief get video encode expand attribute
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[in] vdecAttr OT_MAPI_VDEC_Attr: the attribute of VDEC instance
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_GetAttrEx(TD_HANDLE vdecHdl, OT_MAPI_VDEC_AttrEx *vdecAttrEx);

/**
 * @brief get video encode expand attribute
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[in] stream OT_MAPI_VDEC_Stream: the info of VDEC stream
 * @param[in] timeout TD_S32: the timeout of VDEC send stream
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_SendStream(TD_HANDLE vdecHdl, const OT_MAPI_VDEC_Stream *stream, TD_S32 timeout);

/**
 * @brief get video encode expand attribute
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[out] frameData OT_MAPI_FRAME_DATA_S: the info of VDEC frame
 * @param[in] timeOut TD_U32: the timeout of VDEC get frame
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_GetFrame(TD_HANDLE vdecHdl, OT_MAPI_FrameData *frameData, TD_U32 timeout);

/**
 * @brief get video encode expand attribute
 * @param[in] vdecHdl TD_HANDLE: handle of VDEC
 * @param[in] frameData OT_MAPI_FRAME_DATA_S: the info of VDEC frame
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VDEC_ReleaseFrame(TD_HANDLE vdecHdl, const OT_MAPI_FrameData *frameData);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif
