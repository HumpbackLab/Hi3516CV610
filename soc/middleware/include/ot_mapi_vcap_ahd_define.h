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

#ifndef __OT_MAPI_VCAP_AHD_DEFINE_H__
#define __OT_MAPI_VCAP_AHD_DEFINE_H__

#include "ot_mapi_comm_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

/** \addtogroup     AHD */
/** @{ */ /** <!-- [AHD] */

#define OT_MAPI_VCAP_AHD_CHN_MAX      4

typedef enum {
    OT_MAPI_VCAP_AHD_RES_720P = 0,
    OT_MAPI_VCAP_AHD_RES_1080P,
    OT_MAPI_VCAP_AHD_RES_BUTT
} OT_MAPI_VCAP_AhdRes;

typedef enum {
    OT_MAPI_VCAP_AHD_FPS_25 = 0,
    OT_MAPI_VCAP_AHD_FPS_30,
    OT_MAPI_VCAP_AHD_FPS_BUTT
} OT_MAPI_VCAP_AhdFps;

typedef struct {
    OT_MAPI_VCAP_AhdRes ahdRes;
    OT_MAPI_VCAP_AhdFps ahdFps;
} OT_MAPI_VCAP_AhdCfg;

typedef enum {
    OT_MAPI_VCAP_AHD_STATUS_CONNECT = 0,
    OT_MAPI_VCAP_AHD_STATUS_DISCONNECT,
    OT_MAPI_VCAP_AHD_STATUS_BUTT
} OT_MAPI_VCAP_AhdStatus;

typedef struct {
    TD_U32 i2cNum;
    TD_U32 mipiLaneNum; /* only valid when video transmission at mipi interface */
    TD_U32 chnMax;
    /* TD_TRUE means used the chn, and only change chn will update it's value */
    TD_BOOL usedChn[OT_MAPI_VCAP_AHD_CHN_MAX];
} OT_MAPI_VCAP_AhdData;

typedef struct {
    TD_S32 (*ahdInit)(const OT_MAPI_VCAP_AhdData *data);
    TD_S32 (*ahdDeinit)(TD_VOID);
    TD_S32 (*ahdStart)(TD_VOID);
    TD_S32 (*ahdStop)(TD_VOID);
    TD_S32 (*ahdStartChn)(TD_U32 chn);
    TD_S32 (*ahdStopChn)(TD_U32 chn);
    TD_S32 (*ahdSetAttr)(const OT_MAPI_VCAP_AhdCfg *ahdCfg);
    TD_S32 (*ahdGetAttr)(OT_MAPI_VCAP_AhdCfg *ahdCfg);
    TD_S32 (*ahdGetStatus)(OT_MAPI_VCAP_AhdStatus ahdStatus[], TD_U32 cnt);
} OT_MAPI_VCAP_AhdOps;

typedef struct {
    OT_MAPI_VCAP_AhdOps ops;
    OT_MAPI_VCAP_AhdData data;
} OT_MAPI_VCAP_AhdDevInfo;

/** @} */ /** <!-- ==== AHD End ==== */

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_VCAP_AHD_DEFINE_H__ */
