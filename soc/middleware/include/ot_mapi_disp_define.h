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

#ifndef __OT_MAPI_DISP_DEFINE_H__
#define __OT_MAPI_DISP_DEFINE_H__

#include "ot_mapi_comm_define.h"
#include "ot_mapi_disp_adapt_define.h"
#include "ot_mapi_errno.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

#define OT_MAPI_DISP_MAX_NUM 1

#define OT_MAPI_DISP_WND_MAX_NUM 4

/** \addtogroup     DISP */
/** @{ */ /** <!-- [DISP] */
#define OT_MAPI_DISP_ENULL_PTR      OT_MAPI_DEF_ERR(OT_MAPI_MOD_DISP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NULL_PTR)
#define OT_MAPI_DISP_ENOTREADY      OT_MAPI_DEF_ERR(OT_MAPI_MOD_DISP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_SYS_NOTREADY)
#define OT_MAPI_DISP_EINVALID_DEVID \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_DISP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_INVALID_DEVID)
#define OT_MAPI_DISP_EINVALID_CHNID \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_DISP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_INVALID_CHNID)
#define OT_MAPI_DISP_ENOT_SUPPORT   OT_MAPI_DEF_ERR(OT_MAPI_MOD_DISP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_SUPPORT)
#define OT_MAPI_DISP_ENOT_PERM      OT_MAPI_DEF_ERR(OT_MAPI_MOD_DISP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_PERM)
#define OT_MAPI_DISP_ENOMEM         OT_MAPI_DEF_ERR(OT_MAPI_MOD_DISP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOMEM)
#define OT_MAPI_DISP_EILLEGAL_PARAM \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_DISP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_ILLEGAL_PARAM)
#define OT_MAPI_DISP_EBUSY          OT_MAPI_DEF_ERR(OT_MAPI_MOD_DISP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_BUSY)

typedef struct {
    OT_MAPI_DISP_UserIntfSyncAttr userIntfSyncAttr; /* RW; user synchronization timing attribute */
    td_u32 preDiv;                      /* RW, range: [1, 32]; device previous division */
    td_u32 devDiv;                      /* RW, range: [1, 4]; device clock division */
} OT_MAPI_DISP_UserIntfManualSyncAttr;

typedef struct {
    td_u32 pixelClk; /* RW, pixel clock(Hz) */
} OT_MAPI_DISP_UserIntfAutoSyncAttr;

typedef enum  {
    OT_MAPI_DISP_OP_MODE_AUTO   = 0,
    OT_MAPI_DISP_OP_MODE_MANUAL = 1,
    OT_MAPI_DISP_OP_MODE_BUTT
} OT_MAPI_DISP_OpMode;

typedef struct {
    OT_MAPI_DISP_OpMode mode;
    TD_BOOL clkReverse;
    union {
        OT_MAPI_DISP_UserIntfAutoSyncAttr  autoSyncAttr;
        OT_MAPI_DISP_UserIntfManualSyncAttr manualSyncAttr;
    };
} OT_MAPI_DISP_UserIntfSyncInfo;

typedef struct {
    OT_MAPI_DISP_UserIntfSyncInfo userInfo;
    TD_U32 devFrameRate;
} OT_MAPI_DISP_UserInfoAttr;

typedef struct {
    OT_MAPI_DISP_PubAttr pubAttr;
    OT_MAPI_DISP_UserInfoAttr userInfoAttr;
} OT_MAPI_DISP_Attr;

typedef struct {
    OT_MAPI_Size imageSize;
    TD_U32 frameRate;
    TD_U32 bufLen;
} OT_MAPI_DISP_VideoLayerAttr;

typedef struct {
    OT_MAPI_Rect rect;
    TD_U32 priority;
} OT_MAPI_DISP_WindowAttr;

typedef struct {
    OT_MAPI_DISP_CscAttr voCsc;
} OT_MAPI_DISP_CscAttrEx;

typedef struct {
    OT_MAPI_Rotation rorate;
} OT_MAPI_DISP_WindowRotate;

typedef struct {
#if defined (__HI3516DV500__) || defined(__HI3519DV500__) || defined(__HI3516CV610__)
    TD_BOOL horSplitEn;
#endif
    OT_MAPI_AspectRatioAttr aspectRatio;
} OT_MAPI_DISP_WindowAspectRatio;

typedef enum {
    OT_MAPI_DISP_CMD_VIDEO_CSC,
    OT_MAPI_DISP_CMD_GRAPHIC_CSC,
    OT_MAPI_DISP_CMD_BUTT
} OT_MAPI_DISP_Cmd;

typedef enum {
    OT_MAPI_DISP_WINDOW_CMD_ROTATE,
    OT_MAPI_DISP_WINDOW_CMD_ASPECTRATIO,
    OT_MAPI_DISP_WINDOW_CMD_BUTT
} OT_MAPI_DISP_WindowCmd;

/** @} */ /** <!-- ==== DISP End ==== */
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_DISP_DEFINE_H__ */
