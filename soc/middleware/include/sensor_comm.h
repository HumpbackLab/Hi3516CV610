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

#ifndef SENSOR_COMM_H
#define SENSOR_COMM_H

#include "sensor_interface_cfg_params.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

TD_S32 MAPI_SENSOR_Register(OT_MAPI_SENSOR_ComboDevAttr *sensorCfg);
TD_S32 MAPI_SENSOR_Load(const TD_CHAR *libPath);
TD_VOID MAPI_SENSOR_Unload(TD_VOID);
TD_S32 MAPI_SENSOR_GetConfig(TD_S32 sensorType, OT_MAPI_SENSOR_ComboDevAttr *sensorCfg);
TD_S32 MAPI_SENSOR_GetCount(TD_VOID);
TD_S32 MAPI_SENSOR_GetSensorInfo(OT_MAPI_SENSOR_DescribeInfo *infoArray, TD_U32 sensorCnt);

TD_VOID MAPI_SENSOR_LoadCommCfg(OT_MAPI_SENSOR_CommCfg *sensorCommCfg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of REGISTER_ALL_SENSOR_H */

