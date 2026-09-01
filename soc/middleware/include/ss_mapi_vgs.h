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

#ifndef OT_MAPI_VGS_H
#define OT_MAPI_VGS_H

#include "ot_mapi_vgs_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/**
 * @brief start job
 * @param[out] vgsHdl TD_HANDLE *: handle pointer of VGS
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VGS_BeginJob(TD_HANDLE *vgsHdl);

/**
 * @brief add scale task
 * @param[in] vgsHdl TD_HANDLE: handle of VGS
 * @param[in] scaleTaskAttr OT_MAPI_VGS_ScaleTaskAttr *: the attribute pointer of VGS scale task
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VGS_AddScaleTask(TD_HANDLE vgsHdl, const OT_MAPI_VGS_ScaleTaskAttr *scaleTaskAttr);

/**
 * @brief add cover task
 * @param[in] vgsHdl TD_HANDLE: handle of VGS
 * @param[in] coverTaskAttr OT_MAPI_VGS_CoverTaskAttr *: the attribute pointer of VGS cover task
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VGS_AddCoverTask(TD_HANDLE vgsHdl, const OT_MAPI_VGS_CoverTaskAttr *coverTaskAttr);

/**
 * @brief add draw line task
 * @param[in] vgsHdl TD_HANDLE: handle of VGS
 * @param[in] drawLineTaskAttr OT_MAPI_VGS_DrawLineTaskAttr *: the attribute pointer of VGS draw line task
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VGS_AddDrawLineTask(TD_HANDLE vgsHdl, const OT_MAPI_VGS_DrawLineTaskAttr *drawLineTaskAttr);

/**
 * @brief create region
 * @param[in] rgnTaskAttr OT_MAPI_VGS_RgnTaskAttr *: the attribute pointer of VGS create region task
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VGS_CreateRgn(const OT_MAPI_VGS_RgnTaskAttr *rgnTaskAttr);

/**
 * @brief destroy region
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VGS_DestroyRgn(TD_VOID);

/**
 * @brief add draw line task
 * @param[in] vgsHdl TD_HANDLE: handle of VGS
 * @param[in] osdTaskAttr OT_MAPI_VGS_OsdTaskAttr *: the attribute pointer of VGS add osd task
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VGS_AddOsdTask(TD_HANDLE vgsHdl, const OT_MAPI_VGS_OsdTaskAttr *osdTaskAttr);
/**
 * @brief commit job
 * @param[in] vgsHdl TD_HANDLE: handle of VGS
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VGS_EndJob(TD_HANDLE vgsHdl);

/**
 * @brief cabce job
 * @param[in] vgsHdl TD_HANDLE: handle of VGS
 * @return Non 0 indicate failed
 * @return  0 indicate success
 */
TD_S32 SS_MAPI_VGS_CancelJob(TD_HANDLE vgsHdl);


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_VGS_H__ */
