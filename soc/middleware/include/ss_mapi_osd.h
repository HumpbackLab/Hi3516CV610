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

#ifndef OT_MAPI_OSD_H
#define OT_MAPI_OSD_H

#include "ot_mapi_osd_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

/** \addtogroup     OSD */
/** @{ */  /** <!-- [OSD] */

/** function interface */
/**
 * @brief init osd.
 * @return 0 init osd success.
 * @return Non 0 init osd failed.
 */
TD_S32 SS_MAPI_OSD_Init(TD_VOID);

/**
 * @brief deinit osd.
 * @return 0 deinit osd success.
 * @return Non 0 deinit osd failed.
 */
TD_S32 SS_MAPI_OSD_Deinit(TD_VOID);

/**
 * @brief set osd attr.
 * @param[in] osdIdx TD_U32: osd index.
 * @param[in] osdAttr OT_MAPI_OSD_Attr *: osd attr.
 * @return 0 set osd attr success.
 * @return Non 0 set osd attr failed.
 */
TD_S32 SS_MAPI_OSD_SetAttr(TD_U32 osdIdx, const OT_MAPI_OSD_Attr *osdAttr);

/**
 * @brief get osd attr.
 * @param[in] osdIdx TD_U32: osd index.
 * @param[out] osdAttr OT_MAPI_OSD_Attr *: osd attr.
 * @return 0 get osd attr success.
 * @return Non 0 get osd attr failed.
 */
TD_S32 SS_MAPI_OSD_GetAttr(TD_U32 osdIdx, OT_MAPI_OSD_Attr *osdAttr);

/**
 * @brief start osd.
 * @param[in] osdIdx TD_U32: osd index.
 * @return 0 start osd success.
 * @return Non 0 start osd failed.
 */
TD_S32 SS_MAPI_OSD_Start(TD_U32 osdIdx);

/**
 * @brief stop osd.
 * @param[in] osdIdx TD_U32: osd index.
 * @return 0 stop osd success.
 * @return Non 0 stop osd failed.
 */
TD_S32 SS_MAPI_OSD_Stop(TD_U32 osdIdx);

/**
 * @brief osd batch.
 * @param[in] batchId TD_U32: osd batch index.
 * @param[in] show TD_BOOL: show flag.
 * @return 0 osd batch success.
 * @return Non 0 osd batch failed.
 */
TD_S32 SS_MAPI_OSD_Batch(TD_U32 batchId, TD_BOOL show);

/** @} */  /** <!-- ==== OSD End ==== */
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
#endif
