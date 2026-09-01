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

#ifndef MESSAGE_HANDLER_H
#define MESSAGE_HANDLER_H
#include "ot_mw_type.h"
#include "ot_error_def.h"
#include "ot_defs.h"
#include "ot_message.h"

/** \addtogroup     MSGHDL */
/** @{ */ /** <!-- [MSGHDL] */

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

typedef enum {
    /* general error code */
    APP_MSGHDL_ERR_HANDLE_INVALID = 0x40,   /* MSGHDL handle invalid */
    APP_MSGHDL_ERR_INVALID_ARG = 0x41,      /* param is null or invalid */
    APP_MSGHDL_ERR_MALLOC_FAIL = 0x42,      /* malloc memory fail */
    APP_MSGHDL_ERR_CREATE = 0x43,           /* create MSGHDL fail */
    APP_MSGHDL_ERR_DESTROY = 0x44,          /* destory MSGHDL  fail */
    APP_MSGHDL_ERR_NOT_CREATE = 0x45,       /* MSGHDL not created */
    APP_MSGHDL_ERR_NO_MSG = 0x46,           /* messagequeue empty */
    APP_MSGHDL_ERR_MSGQUEUE_FULL = 0x47,    /* messagequeue full */
    APP_MSGHDL_ERR_NO_MSG_REPLY = 0x48,     /* no message reply */
    APP_MSGHDL_ERR_STATE = 0x49,            /* state error */
    APP_MSGHDL_ERR_SYS = 0x4A,              /* system error */

    APP_MSGHDL_ERR_BUTT = 0xFF
} OT_APP_MSGHDL_ERR_CODE_E;

/* general error code */
#define OT_ERR_MSGHDL_NULL_PTR       OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_ERR_NULL_PTR)
#define OT_ERR_MSGHDL_NOT_INIT       OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_ERR_SYS_NOTREADY)
#define OT_ERR_MSGHDL_HANDLE_INVALID OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_HANDLE_INVALID)
#define OT_ERR_MSGHDL_INVALIDARG     OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_INVALID_ARG)
#define OT_ERR_MSGHDL_MALLOC         OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_MALLOC_FAIL)
#define OT_ERR_MSGHDL_CREATE         OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_CREATE)
#define OT_ERR_MSGHDL_DESTROY        OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_DESTROY)
#define OT_ERR_MSGHDL_NOT_CREATE     OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_NOT_CREATE)
#define OT_ERR_MSGHDL_NO_MSG         OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_NO_MSG)
#define OT_ERR_MSGHDL_MSGQUEUE_FULL  OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_MSGQUEUE_FULL)
#define OT_ERR_MSGHDL_NO_MSG_REPLY   OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_NO_MSG_REPLY)
#define OT_ERR_MSGHDL_STATE          OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_STATE)
#define OT_ERR_MSGHDL_SYS            OT_APP_DEF_ERR(OT_APPID_MSGHDL, APP_ERR_LEVEL_ERROR, APP_MSGHDL_ERR_SYS)

#define MODULE_NAME_MSGHDL  "MSGHDL"
#define OT_MSGHDL_NAME_LEN   (16)

typedef struct {
    TD_U32 u32MsgQueueMaxLen;
} OT_MSGQUEUE_ATTR_S;

typedef struct {
    TD_CHAR azName[OT_MSGHDL_NAME_LEN];
    TD_S32 (*handleMessage)(OT_MESSAGE_S *pMsg, TD_MW_PTR argv);
    TD_MW_PTR argv;
    OT_MSGQUEUE_ATTR_S stMsgQueueAttr;
} OT_MSGHDL_ATTR_S;

/**
  *    @brief create MSGHDL
  *
  *    create MSGHDL
  *    @param[out]  ppMSGHDL: the handle of MSGHDL
  *    @param[in]  pstAttr: point of MSGHDL attribute
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_MSGHDL_Create(TD_MW_PTR *ppMSGHDL, const OT_MSGHDL_ATTR_S *pstAttr);

/**
  *    @brief start MSGHDL
  *
  *    start MSGHDL
  *    @param[in]  pMSGHDL: handle of MSGHDL
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_MSGHDL_Start(TD_MW_PTR pMSGHDL);

/**
  *    @brief stop MSGHDL
  *
  *    stop MSGHDL
  *    @param[in]  pMSGHDL: handle of MSGHDL
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_MSGHDL_Stop(TD_MW_PTR pMSGHDL);

/**
  *    @brief destroy subscriber
  *
  *    destroy subscriber
  *    @param[in]  pMSGHDL: point of MSGHDL
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_MSGHDL_Destroy(TD_MW_PTR pMSGHDL);

/**
  *    @brief send  asynchronous message
  *
  *    send  asynchronous message
  *    @param[in]  pMSGHDL: handle of MSGHDL
  *    @param[out]  pMsg: the point of message
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_MSGHDL_SendAsyncMessage(TD_MW_PTR pMSGHDL, const OT_MESSAGE_S *pMsg);

/**
  *    @brief send synchronous message
  *
  *    send synchronous message
  *    @param[in]  pMSGHDL: handle of MSGHDL
  *    @param[in]  pMsg: the point of message to send
  *    @param[in]  pResponseMsg: the point of response message
  *    @param[in]  u32WaitTimeMs: wait time , unit: Millisecond
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_MSGHDL_SendSyncMessage(TD_MW_PTR pMSGHDL, const OT_MESSAGE_S *pMsg, OT_MESSAGE_S *pResponseMsg,
                                 TD_U32 u32WaitTimeMs);

/**
  *    @brief create subscriber
  *
  *    create subscriber
  *    @param[in]  pMSGHDL: handle of MSGHDL
  *    @param[int]  pReplyMsg: the point of reply message
  *    @return     0 success, non-zero error code
 */
TD_S32 SS_MSGHDL_SendReplyMessage(TD_MW_PTR pMSGHDL, const OT_MESSAGE_S *pReplyMsg);

/** @} */ /** <!-- ==== MSGHDL End ==== */
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
