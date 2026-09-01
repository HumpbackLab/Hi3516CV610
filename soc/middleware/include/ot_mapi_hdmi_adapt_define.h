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

#ifndef __OT_MAPI_HDMI_ADAPT_DEFINE_H__
#define __OT_MAPI_HDMI_ADAPT_DEFINE_H__

#include "ot_mw_type.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

typedef enum {
    OT_MAPI_HDMI_ID_0         = 0,               /* HDMI 0 */
    OT_MAPI_HDMI_ID_BUTT
} OT_MAPI_HDMI_Id;

/* HDMI EVENT TYPE */
typedef enum {
    OT_MAPI_HDMI_EVENT_HOTPLUG = 0x10,           /* HDMI hot-plug event */
    OT_MAPI_HDMI_EVENT_NO_PLUG,                  /* HDMI cable disconnection event */
    OT_MAPI_HDMI_EVENT_EDID_FAIL,                /* HDMI EDID read failure event */
    OT_MAPI_HDMI_EVENT_BUTT
} OT_MAPI_HDMI_EventType;

/* hdmi event handling callback function */
typedef void (*OT_MAPI_HDMI_CallBack)(OT_MAPI_HDMI_EventType event, TD_VOID *privateData);

typedef struct {
    OT_MAPI_HDMI_CallBack hdmiEventCallback;    /* Event handling callback function */
    TD_VOID               *privateData;         /* Private data of the callback functions and parameters */
} OT_MAPI_HDMI_CallBackFunc;


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_HDMI_ADAPT_DEFINE_H_ */
