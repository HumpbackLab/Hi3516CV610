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

#ifndef OT_FINITE_STATEMACHINE_H
#define OT_FINITE_STATEMACHINE_H

#include "ot_mw_type.h"
#include "Message.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

#define MAX_STATE_NAME_LEN                64

typedef TD_S32 (*OT_FSM_StateHandleEvent)(TD_VOID *priv, const MsgInfo *msg);

typedef TD_S32 (*OT_FSM_StateEnter)(const TD_VOID *priv, const TD_CHAR *stateName);

typedef TD_S32 (*OT_FSM_StateExit)(const TD_VOID *priv, const TD_CHAR *stateName);

typedef TD_S32 (*OT_FSM_EventCallback)(const TD_VOID *stateMachine, const TD_VOID *priv, TD_S32 event, TD_S32 retVal);

typedef struct OT_FSM_STATE {
    TD_CHAR stateName[MAX_STATE_NAME_LEN];
    OT_FSM_StateHandleEvent handlerCallback;
    OT_FSM_StateEnter enterCallback;
    OT_FSM_StateExit exitCallback;
    TD_VOID *priv;
} OT_FSM_STATE;

typedef struct OT_FSM_STATE_TRANS {
    TD_S32 msgType;
    OT_FSM_STATE *srcState;
    OT_FSM_STATE *destState;
} OT_FSM_STATE_TRANS;

TD_S32 SS_FSM_Create(TD_MW_PTR *stateMachine, TD_U32 maxQueueSize, TD_U32 msgPayloadLen,
                     const TD_CHAR *fsmName);

TD_S32 SS_FSM_Destroy(TD_MW_PTR stateMachine);

TD_S32 SS_FSM_AddState(TD_MW_PTR stateMachine, const OT_FSM_STATE *state);

TD_S32 SS_FSM_AddTransition(TD_MW_PTR stateMachine, const OT_FSM_STATE_TRANS *stateTrans);

TD_S32 SS_FSM_RegMsgCallback(TD_MW_PTR stateMachine, OT_FSM_EventCallback eventCallback, TD_VOID *priv);

TD_S32 SS_FSM_SetInitState(TD_MW_PTR stateMachine, const OT_FSM_STATE *state);

TD_S32 SS_FSM_Start(TD_MW_PTR stateMachine);

TD_S32 SS_FSM_Stop(TD_MW_PTR stateMachine);

TD_S32 SS_FSM_GetCurrentState(TD_MW_PTR stateMachine, TD_CHAR stateName[MAX_STATE_NAME_LEN]);

TD_S32 SS_FSM_SendAsync(TD_MW_PTR stateMachine, const MsgInfo *msg, TD_U64 delayUs);

TD_S32 SS_FSM_SendSync(TD_MW_PTR stateMachine, const MsgInfo *msg, const MsgInfo *replyMsg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif  // OT_FINITE_STATEMACHINE_H
