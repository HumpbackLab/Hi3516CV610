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

#ifndef FSM_MESSAGE_H
#define FSM_MESSAGE_H

#include "ot_mw_type.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

typedef TD_VOID (*MsgCallback)(TD_VOID *privDate);

typedef struct MsgInfo {
    TD_S32 what;
    TD_U32 arg1;
    TD_U32 arg2;
    TD_VOID *msgData;
    TD_U32 msgDataLen;

    // below is private info,do not change outside
    TD_BOOL isNeedReply;
    MsgCallback msgCallback;
    TD_VOID *privDate;
} MsgInfo;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif  // __FSM_MESSAGE_H__