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

#ifndef OT_MAPI_VGS_DEFINE_H
#define OT_MAPI_VGS_DEFINE_H

#include "ot_mapi_vgs_adapt_define.h"
#include "ot_mapi_comm_define.h"
#include "ot_mapi_errno.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */


/* error code for osd */
#define OT_MAPI_VGS_EHANDLE_ILLEGAL \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_VGS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_INVALID_CHNID)
#define OT_MAPI_VGS_EILLEGAL_PARAM \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_VGS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_ILLEGAL_PARAM)
#define OT_MAPI_VGS_ENULL_PTR   OT_MAPI_DEF_ERR(OT_MAPI_MOD_VGS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NULL_PTR)
#define OT_MAPI_VGS_EOPERATE_FAIL   OT_MAPI_DEF_ERR(OT_MAPI_MOD_VGS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_OPERATE_FAIL)
#define OT_MAPI_VGS_ENOFONT OT_MAPI_DEF_ERR(OT_MAPI_MOD_VGS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NO_FONT)
#define OT_MAPI_VGS_ENOINITED OT_MAPI_DEF_ERR(OT_MAPI_MOD_VGS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_INITED)

#define OT_MAPI_VGS_TASK_MAX_CNT 20

typedef struct {
    OT_MAPI_FrameData frameDataIn;   /* Input Vedio frame */
    OT_MAPI_FrameData frameDataOut;  /* Output Vedio frame */
} OT_MAPI_VGS_TaskAttr;

typedef struct {
    OT_MAPI_VGS_TaskAttr   vgsTaskAttr;
    OT_MAPI_VGS_ScaleCoefMode scaleCoefMode;
} OT_MAPI_VGS_ScaleTaskAttr;

typedef struct {
    OT_MAPI_VGS_TaskAttr vgsTaskAttr;
    OT_MAPI_VGS_DrawLine *vgsDrawLine;
    TD_U32 num;
} OT_MAPI_VGS_DrawLineTaskAttr;

typedef struct {
    OT_MAPI_VGS_QuadrangleCover quadRangle; /* The quadrangle area */
    TD_U32 color;                           /* Range: [0,0xFFFFFF]; Color of cover */
} OT_MAPI_VGS_AddCover;

typedef struct {
    OT_MAPI_VGS_TaskAttr vgsTaskAttr;
    OT_MAPI_VGS_AddCover *vgsAddCover;
    TD_U32 num;
} OT_MAPI_VGS_CoverTaskAttr;

typedef struct {
    TD_U32 bgColor;
    /* region size,W:[2,RGN_OVERLAY_MAX_WIDTH],align:2,H:[2,RGN_OVERLAY_MAX_HEIGHT],align:2 */
    OT_MAPI_Size size;
} OT_MAPI_VGS_RgnAttr;

typedef struct {
    OT_MAPI_VGS_RgnAttr rgnAttr[OT_MAPI_VGS_TASK_MAX_CNT]; /* array index amount to rgn handle */
    TD_U32 num;
} OT_MAPI_VGS_RgnTaskAttr;

typedef struct {
    TD_U32 rgnHdl;             /* rgn handle */
    OT_MAPI_Point startPoint;  /* Osd start point */
    TD_U32 bgAlpha;            /* Range: [0,255]; Background alpha of osd */
    TD_U32 fgAlpha;            /* Range: [0,255]; Foreground alpha of osd */
    OT_MAPI_StrContent strContent;
    TD_U32 color;
} OT_MAPI_VGS_AddOsd;

typedef struct {
    OT_MAPI_VGS_TaskAttr vgsTaskAttr;
    OT_MAPI_VGS_AddOsd *vgsAddOsd;
    TD_U32 num;
} OT_MAPI_VGS_OsdTaskAttr;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_VGS_DEFINE_H__ */
