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

#ifndef SS_HIERARCHICAL_STATE_MACHINE_H
#define SS_HIERARCHICAL_STATE_MACHINE_H

#include "ot_mw_type.h"
#include "ot_defs.h"
#include "ot_message.h"
#include "ot_mw_type.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

typedef enum OtAphfsmErrCode {
    /* general error code */
    APP_HFSM_ERR_HANDLE_INVALID = 0x40,   /* HFSM handle invalid */
    APP_HFSM_ERR_INVALID_ARG = 0x41,      /* param is null or invalid */
    APP_HFSM_ERR_MALLOC_FAIL = 0x42,      /* malloc memory fail */
    APP_HFSM_ERR_CREATE = 0x43,           /* create HFSM fail */
    APP_HFSM_ERR_DESTROY = 0x44,          /* destory HFSM  fail */
    APP_HFSM_ERR_NOT_CREATE = 0x45,       /* HFSM not created */
    APP_HFSM_ERR_STATE_NO_EXIST = 0x46,   /* state not exist */
    APP_HFSM_ERR_ROOT_STATE_EXIST = 0x47, /* root state exist */
    APP_HFSM_ERR_STATE_EXIST = 0x48,      /* state has exist */
    APP_HFSM_ERR_STATE_ERROR = 0x49,      /* state error */
    APP_HFSM_ERR_STATE_EXCEED_MAX_CNT = 0x50,      /* state error */
    APP_HFSM_ERR_NOT_START = 0x51,                 /* HFSM not start */
    APP_HFSM_ERR_MSGHDL_SEND = 0x52,               /* HFSM send msg error */
    APP_HFSM_ERR_MSGHDL_START = 0x53,              /* msg hander start error */
    APP_HFSM_ERR_MSGHDL_STOP = 0x54,               /* msg hander stop error */
    APP_HFSM_ERR_BUTT = 0xFF
} OT_APP_HFSM_ERR_CODE_E;

/* general error code */
#define OT_ERR_HFSM_NULL_PTR         OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_ERR_NULL_PTR)
#define OT_ERR_HFSM_HANDLE_INVALID   OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_HANDLE_INVALID)
#define OT_ERR_HFSM_INVALIDARG       OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_INVALID_ARG)
#define OT_ERR_HFSM_MALLOC           OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_MALLOC_FAIL)
#define OT_ERR_HFSM_CREATE           OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_CREATE)
#define OT_ERR_HFSM_DESTROY          OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_DESTROY)
#define OT_ERR_HFSM_NOT_CREATE       OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_NOT_CREATE)
#define OT_ERR_HFSM_STATE_NO_EXIST   OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_STATE_NO_EXIST)
#define OT_ERR_HFSM_ROOT_STATE_EXIST OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, \
    APP_HFSM_ERR_ROOT_STATE_EXIST)
#define OT_ERR_HFSM_STATE_EXIST          OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_STATE_EXIST)
#define OT_ERR_HFSM_STATE_ERROR          OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_STATE_ERROR)
#define OT_ERR_HFSM_STATE_EXCEED_MAX_CNT OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, \
    APP_HFSM_ERR_STATE_EXCEED_MAX_CNT)
#define OT_ERR_HFSM_NOT_START    OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_NOT_START)
#define OT_ERR_HFSM_MSGHDL_SEND  OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_MSGHDL_SEND)
#define OT_ERR_HFSM_MSGHDL_START OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_MSGHDL_START)
#define OT_ERR_HFSM_MSGHDL_STOP  OT_APP_DEF_ERR(OT_APPID_HFSM, APP_ERR_LEVEL_ERROR, APP_HFSM_ERR_MSGHDL_STOP)

#define MODULE_NAME_HFSM  "HFSM"

#define OT_STATE_NAME_LEN                64
#define OT_STATE_MAX_AMOUNT              32
#define OT_PROCESS_MSG_RESULT_OK        TD_SUCCESS
#define OT_PROCESS_MSG_UNHANDLER         (-1)


typedef TD_U32 OT_STATE_ID;

typedef struct StateInfo {
    OT_STATE_ID stateID;                        /* state id */
    TD_CHAR name[OT_STATE_NAME_LEN];            /* state name */
    TD_S32 (*enter)(TD_MW_PTR argv);            /* call when state enter */
    TD_S32 (*exit)(TD_MW_PTR argv);             /* call when state exit */
    /* call when process a message */
    TD_S32 (*processMessage)(const OT_MESSAGE_S *msg, const TD_MW_PTR argv, OT_STATE_ID *stateID);
    TD_MW_PTR argv;                             /* User private, used by processMessage */
}OT_STATE_S;

/* hfsm event enum */
typedef enum HfsmEventE {
    OT_HFSM_EVENT_UNHANDLE_MSG = 0,     /* unhandler message */
    OT_HFSM_EVENT_TRANSTION_ERROR,      /* transtion error */
    OT_HFSM_EVENT_BUTT
} OT_HFSM_EVENT_E;

/* HFSM unhandled message event information */
typedef struct HfsmMsgEventInfo {
    OT_MESSAGE_S *pstunHandlerMsg;
} OT_HFSM_UNHANDLED_MSG_INFO_S;

/* HFSM event information */
typedef struct HfsmTransitionInfo {
    const OT_STATE_S *pstOrgState;
    const OT_STATE_S *pstCurrentState;
    const OT_STATE_S *pstDestState;
    TD_S32 s32ErrorNo;
} OT_HFSM_TRANSITION_INFO_S;

/* HFSM event information */
typedef struct HfsmEventInfo {
    OT_HFSM_EVENT_E enEventCode;
    union {
        OT_HFSM_UNHANDLED_MSG_INFO_S stunHandlerMsgInfo;  /* unhandled message event info */
        OT_HFSM_TRANSITION_INFO_S  stTransitionInfo;        /* file event info */
    } unEventInfo;
} OT_HFSM_EVENT_INFO_S;

typedef TD_S32 (*OT_HFSM_EVENT_CALLBACK_FN)(TD_MW_PTR hfsmHandle, const OT_HFSM_EVENT_INFO_S *eventInfo);

typedef struct HfsmAttr {
    OT_HFSM_EVENT_CALLBACK_FN fnHfsmEventCallback;
    TD_U32 u32StateMaxAmount;
    TD_U32 u32MessageQueueSize;
} OT_HFSM_ATTR_S;

/**
  *    @brief create HFSM
  *
  *    create HFSM
  *    @param[in]  hfsmAttr: attribute of HFSM
  *    @param[out]  hfsm: point of FHSM handle
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_HFSM_Create(const OT_HFSM_ATTR_S *hfsmAttr, TD_MW_PTR *hfsm);

/**
  *    @brief destroy HFSM
  *
  *    destroy HFSM
  *    @param[in]  hfsm handle
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_HFSM_Destroy(TD_MW_PTR hfsm);

/**
  *    @brief add state
  *
  *    add state for HFSM
  *    @param[in]  hfsm: point of FHSM handle
  *    @param[in]  state: state to add
  *    @param[in]  parent: parent of state to add
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_HFSM_AddState(TD_MW_PTR hfsm, OT_STATE_S *state, OT_STATE_S *parent);

/**
  *    @brief set initial state
  *
  *    set initial state for HFSM
  *    @param[in]  hfsm: point of FHSM handle
  *    @param[in]  stateName: the name of initial state
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_HFSM_SetInitialState(TD_MW_PTR hfsm, const TD_CHAR *stateName);

/**
  *    @brief get current state
  *
  *    get current state
  *    @param[in]  hfsm: point of FHSM handle
  *    @param[out]  state: current state point
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_HFSM_GetCurrentState(TD_MW_PTR hfsm, OT_STATE_S *state);

/**
  *    @brief start
  *
  *    start
  *    @param[in]  hfsm: point of FHSM handle
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_HFSM_Start(TD_MW_PTR hfsm);

/**
  *    @brief stop
  *
  *    stop
  *    @param[in]  hfsm: point of FHSM handle
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_HFSM_Stop(TD_MW_PTR hfsm);

/**
  *    @brief send an asynchronous message
  *
  *    send an asynchronous message to HFSM
  *    @param[in]  hfsm: point of FHSM handle
  *    @param[in]  msg: message point to send
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_HFSM_SendAsyncMessage(TD_MW_PTR hfsm, const OT_MESSAGE_S *msg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif
