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

#ifndef OT_MAPI_VGS_ADAPT_DEFINE_H
#define OT_MAPI_VGS_ADAPT_DEFINE_H

#include "ot_mapi_comm_adapt_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

#define OT_MAPI_VGS_QUADRANGLE_POINT_NUM 4

typedef enum {
    OT_MAPI_VGS_SCLCOEF_NORMAL  = 0,    /* normal scale coefficient */
    OT_MAPI_VGS_SCLCOEF_TAP2    = 1,    /* scale coefficient of 2 tap */
    OT_MAPI_VGS_SCLCOEF_TAP4    = 2,    /* scale coefficient of 4 tap */
    OT_MAPI_VGS_SCLCOEF_TAP6    = 3,    /* scale coefficient of 6 tap */
    OT_MAPI_VGS_SCLCOEF_TAP8    = 4,    /* scale coefficient of 8 tap */
    OT_MAPI_VGS_SCLCOEF_BUTT
} OT_MAPI_VGS_ScaleCoefMode;

typedef struct {
    OT_MAPI_Point startPoint; /* Line start point */
    OT_MAPI_Point endPoint;   /* Line end point */
    TD_U32 thick;             /* Width of line */
    TD_U32 color;             /* Range: [0,0xFFFFFF]; Color of line */
} OT_MAPI_VGS_DrawLine;

typedef struct {
    TD_BOOL isSolid;        /* Solid or hollow cover */
    TD_U32 thick;           /* Range: [2,8]; Thick of the hollow quadrangle */
    OT_MAPI_Point point[OT_MAPI_VGS_QUADRANGLE_POINT_NUM]; /* Four points of the quadrangle */
} OT_MAPI_VGS_QuadrangleCover;


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_VGS_ADAPT_DEFINE_H__ */
