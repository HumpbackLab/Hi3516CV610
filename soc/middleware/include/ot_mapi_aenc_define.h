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

#ifndef __OT_MAPI_AENC_DEFINE_H__
#define __OT_MAPI_AENC_DEFINE_H__

#include "ot_mapi_comm_define.h"
#include "ot_mapi_errno.h"
#include "ot_mapi_audio_adapt_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/** \addtogroup     AENC */
/** @{ */ /** <!-- [AENC] */

/* Error code
    invalid handle error for aenc */
#define OT_MAPI_AENC_EINVALIDHDL OT_MAPI_DEF_ERR(OT_MAPI_MOD_AENC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_INVALID_CHNID)

/** null pointer error for aenc */
#define OT_MAPI_AENC_ENULLPTR    OT_MAPI_DEF_ERR(OT_MAPI_MOD_AENC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NULL_PTR)

/** not inited error for aenc */
#define OT_MAPI_AENC_ENOTINITED  OT_MAPI_DEF_ERR(OT_MAPI_MOD_AENC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_SYS_NOTREADY)

/** state error for aenc */
#define OT_MAPI_AENC_ESTATEERR   OT_MAPI_DEF_ERR(OT_MAPI_MOD_AENC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_PERM)

/** illegal parameter error for aenc */
#define OT_MAPI_AENC_EILLPARAM   OT_MAPI_DEF_ERR(OT_MAPI_MOD_AENC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_ILLEGAL_PARAM)

/** resource full error for aenc */
#define OT_MAPI_AENC_ERESFULL    OT_MAPI_DEF_ERR(OT_MAPI_MOD_AENC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_EXIST)

/** resource not exist error for aenc */
#define OT_MAPI_AENC_EUNEXIST    OT_MAPI_DEF_ERR(OT_MAPI_MOD_AENC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_UNEXIST)

/** memory error for aenc */
#define OT_MAPI_AENC_EMEMERR     OT_MAPI_DEF_ERR(OT_MAPI_MOD_AENC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOMEM)

/** busy error for aenc */
#define OT_MAPI_AENC_EBUSY       OT_MAPI_DEF_ERR(OT_MAPI_MOD_AENC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_BUSY)

/** no data in buffer  for aenc */
#define OT_MAPI_AENC_BUF_EMPTY   OT_MAPI_DEF_ERR(OT_MAPI_MOD_AENC, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_BUF_EMPTY)


/* Structure */
/** aenc init attr */
typedef struct {
    OT_MAPI_AUDIO_Format aencFormat; /* audio encode format type */
    TD_U32 ptNumPerFrm;              /* sampling point number per frame */
    TD_VOID *value;                  /* pointer of Aenc attr */
    TD_U32 valueLen;                 /* Aenc attr struct len */
} OT_MAPI_AENC_Attr;

/** data proc callback function pointer */
typedef TD_S32 (*OT_MAPI_AENC_ProcDataCB)(TD_HANDLE aencHdl, const OT_MAPI_AUDIO_Stream *audioStreamData,
    TD_VOID *privateData);

/** aenc callback struct */
typedef struct {
    OT_MAPI_AENC_ProcDataCB procDataCB;
    TD_VOID *privateData; /** private data */
} OT_MAPI_AENC_CallBack;

/** @} */ /** <!-- ==== AENC End ==== */

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_AENC_H__ */
