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

#ifndef __OT_MAPI_VCAP_AHD_H__
#define __OT_MAPI_VCAP_AHD_H__

#include "ot_mapi_vcap_ahd_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

#ifdef SENSOR_AHD
/** \addtogroup     AHD */
/** @{ */ /** <!-- [AHD] */

/* Interface */
/**
 * @brief reg ahd module.
 * @param[in] vcapHandle TD_HANDLE:handle of video capture device.
 * @param[in] ahdDev OT_MAPI_VCAP_AhdDevInfo *:ahd device info.
 * @return 0  reg ahd module success.
 * @return Non 0  reg ahd module fail.
 */
TD_S32 SS_MAPI_VCAP_RegAhdModule(TD_HANDLE vcapHandle, const OT_MAPI_VCAP_AhdDevInfo *ahdDev);

/**
 * @brief change ahd module chn.
 * @param[in] vcapHandle TD_HANDLE:handle of video capture device.
 * @param[in] ahdChn[] TD_BOOL:each chn use flag
 * @param[in] count TD_U32:chn number
 * @return 0  change ahd module chn success.
 * @return Non 0  change ahd module chn fail.
 */
TD_S32 SS_MAPI_VCAP_AhdChangeChn(TD_HANDLE vcapHandle, const TD_BOOL ahdChn[], TD_U32 count);

/**
 * @brief get ahd module status.
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @param[out] ahdStatus[] OT_MAPI_VCAP_AhdStatus:ahd status
 * @param[in] count TD_U32:chn number
 * @return 0  get ahd module status success.
 * @return Non 0  get ahd module status fail.
 */
TD_S32 SS_MAPI_VCAP_AhdGetStatus(TD_HANDLE vcapDevHdl, OT_MAPI_VCAP_AhdStatus ahdStatus[], TD_U32 count);

/**
 * @brief UnReg Ahd Module.
 * @param[in] vcapHandle TD_HANDLE:handle of video capture device.
 * @return 0  UnReg Ahd Module success.
 * @return Non 0  UnReg Ahd Module fail.
 */
TD_S32 SS_MAPI_VCAP_UnRegAhdModule(TD_HANDLE vcapHandle);

/** @} */ /** <!-- ==== AHD End ==== */
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_VCAP_AHD_H__ */
