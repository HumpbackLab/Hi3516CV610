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

#ifndef __OT_MAPI_VPROC_ADAPT_DEFINE_H__
#define __OT_MAPI_VPROC_ADAPT_DEFINE_H__

#include "ot_mapi_comm_adapt_define.h"
#include "ot_mapi_comm_define.h"
#include "ot_mapi_errno.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

#define OT_MAPI_VPROC_PHOTO_HDR_ISO_LEVEL_CNT       10
#define OT_MAPI_VPROC_PHOTO_SFNR_ISO_LEVEL_CNT      8
#define OT_MAPI_VPROC_PHOTO_MFNR_ISO_LEVEL_CNT      8
#define OT_MAPI_VPROC_PHOTO_DE_ISO_LEVEL_CNT        8

typedef enum {
    OT_MAPI_VPROC_VPSS_NR_TYPE_VIDEO         = 0,
    OT_MAPI_VPROC_VPSS_NR_TYPE_SNAP          = 1,
    OT_MAPI_VPROC_VPSS_NR_TYPE_VIDEO_SPATIAL = 2,
    OT_MAPI_VPROC_VPSS_NR_TYPE_VIDEO_ENHANCE = 3,

    OT_MAPI_VPROC_VPSS_NR_TYPE_BUTT
} OT_MAPI_VPROC_VpssNrType;

typedef enum {
    OT_MAPI_VPROC_NR_MOTION_MODE_NORMAL          = 0,        /* normal */
    OT_MAPI_VPROC_NR_MOTION_MODE_COMPENSATE      = 1,        /* motion compensate */

    OT_MAPI_VPROC_NR_MOTION_MODE_BUTT
} OT_MAPI_VPROC_VpssNrMotionMode;

typedef struct {
    OT_MAPI_VPROC_VpssNrType nrType;
    OT_MAPI_CompressMode compressMode;              /* Reference frame compress mode */
    OT_MAPI_VPROC_VpssNrMotionMode nrMotionMode;    /* NR motion compensate mode. */
} OT_MAPI_VPROC_VpssNrAttr;

typedef struct {
    TD_BOOL enable;          /* low delay enable. */
    TD_U32  lineCnt;         /* range: [16, 16384]; Low delay shoreline. */
} OT_MAPI_VPROC_LowDelayInfo;

typedef enum {
    OT_MAPI_VPROC_CROP_ABS_COOR = 0,         /* Absolute coordinate. */
    OT_MAPI_VPROC_CROP_RATIO_COOR,   /* Ratio coordinate. */
    OT_MAPI_VPROC_CROP_BUTT
} OT_MAPI_VPROC_CropCoordonate;

typedef struct {
    TD_BOOL enable;            /* Range: [0, 1];  CROP enable. */
    OT_MAPI_VPROC_CropCoordonate cropCoordinate;   /* Range: [0, 1]; Coordinate mode of the crop start point. */
    OT_MAPI_Rect cropRect;         /* CROP rectangular. */
} OT_MAPI_VPROC_CropInfo;

typedef enum {
    OT_MAPI_VPROC_PHOTO_ALG_TYPE_HDR = 0x0,
    OT_MAPI_VPROC_PHOTO_ALG_TYPE_SFNR = 0x1,
    OT_MAPI_VPROC_PHOTO_ALG_TYPE_MFNR = 0x2,
    OT_MAPI_VPROC_PHOTO_ALG_TYPE_DE = 0x3,

    OT_MAPI_VPROC_PHOTO_ALG_TYPE_BUTT
} OT_MAPI_VPROC_PhotoAlgType;

typedef struct {
    TD_S32 isoSpeed;
    TD_S32 motionLowGray;
    TD_S32 motionHighGray;
    TD_FLOAT motionRatio;
    TD_S32 nightAverageLuma;
} OT_MAPI_VPROC_PhotoDarkMotionDetectionParam;

typedef struct {
    TD_S32 isoSpeed;
    TD_S32 pyramidTopSize;
    TD_S32 weightCurveMethod;
    TD_S32 weightCalcMethod;
    TD_S32 blendUvGain;
    TD_S32 detailEnhanceRatioL0;
    TD_S32 detailEnhanceRatioL1;
    TD_FLOAT blendSigma;
}OT_MAPI_VPROC_PhotoImageFusionParam;

typedef struct {
    TD_S32 ajustRatio;
    TD_S32 imageScaleMethod;
    OT_MAPI_VPROC_PhotoDarkMotionDetectionParam
    motionDetectionParam[OT_MAPI_VPROC_PHOTO_HDR_ISO_LEVEL_CNT];
    OT_MAPI_VPROC_PhotoImageFusionParam
    imageFusionParam[OT_MAPI_VPROC_PHOTO_HDR_ISO_LEVEL_CNT];
} OT_MAPI_VPROC_PhotoHdrCoef;

typedef struct {
    TD_S32 isoValue;
    TD_S32 luma;
    TD_S32 chroma;
    TD_S32 lumaHf;
    TD_S32 chromaHf;
} OT_MAPI_VPROC_PhotoSfnrIsoStrategy;

typedef struct {
    OT_MAPI_VPROC_PhotoSfnrIsoStrategy isoStrat[OT_MAPI_VPROC_PHOTO_SFNR_ISO_LEVEL_CNT];
} OT_MAPI_VPROC_PhotoSfnrCoef;

typedef struct {
    TD_S32 isoValue;
    TD_S32 stnr;
    TD_S32 tnrFrmNum;
    TD_S32 stnrDarkLess;
    TD_S32 stnrGhostLess;
    TD_S32 lumaAlpha;
    TD_S32 lumaDelta;
    TD_S32 chromaAlpha;
    TD_S32 chromaDelta;
} OT_MAPI_VPROC_PhotoMfnr3dNrIsoStrategy;

typedef struct {
    OT_MAPI_VPROC_PhotoMfnr3dNrIsoStrategy mfnr3dNrIsoStrat[OT_MAPI_VPROC_PHOTO_MFNR_ISO_LEVEL_CNT];
} OT_MAPI_VPROC_PhotoMfnr3dNrParam;

typedef struct {
    TD_S32 isoValue;
    TD_S32 luma;
    TD_S32 chroma;
    TD_S32 lumaHf2;
    TD_S32 detailMin;
} OT_MAPI_VPROC_PhotoMfnr2dNrIsoStrategy;

typedef struct {
    OT_MAPI_VPROC_PhotoMfnr2dNrIsoStrategy mfnr2dNrIsoStrat[OT_MAPI_VPROC_PHOTO_MFNR_ISO_LEVEL_CNT];
} OT_MAPI_VPROC_PhotoMfnr2dNrParam;

typedef struct {
    TD_S32 isoValue;
    TD_S32 globalGain;
    TD_S32 gainLF;
    TD_S32 gainHFPos;
    TD_S32 gainHFNeg;
    TD_S32 lumaScaleX0;
    TD_S32 lumaScaleX1;
    TD_S32 lumaScaleY1;
    TD_S32 satuGainX0;
    TD_S32 satuGainX1;
    TD_S32 satuGainY1;
} OT_MAPI_VPROC_PhotoDeIsoStrategy;

typedef struct {
    OT_MAPI_VPROC_PhotoDeIsoStrategy deIsoStrat[OT_MAPI_VPROC_PHOTO_DE_ISO_LEVEL_CNT];
} OT_MAPI_VPROC_PhotoDeCoef;

typedef struct {
    TD_BOOL imageScale;
    OT_MAPI_VPROC_PhotoMfnr3dNrParam mfnr3dNrParam;
    OT_MAPI_VPROC_PhotoMfnr2dNrParam mfnr2dNrParam;
    TD_BOOL deEnable;
    OT_MAPI_VPROC_PhotoDeCoef photoDeCoef;
} OT_MAPI_VPROC_PhotoMfnrCoef;

typedef struct {
    union {
        OT_MAPI_VPROC_PhotoHdrCoef photoHdrCoef;
        OT_MAPI_VPROC_PhotoSfnrCoef photoSfnrCoef;
        OT_MAPI_VPROC_PhotoMfnrCoef photoMfnrCoef;
        OT_MAPI_VPROC_PhotoDeCoef photoDeCoef;
    };
} OT_MAPI_VPROC_PhotoAlgCoef;

typedef struct {
    TD_BOOL enable;
    OT_MAPI_LdcAttr ldcAttr;
} OT_MAPI_VPROC_LdcAttr;

typedef struct {
    TD_BOOL enable;                     /* Whether LDCv2 is enbale */
    OT_MAPI_LdcV2Attr attr;
} OT_MAPI_VPROC_LdcV2Attr;

typedef struct {
    TD_BOOL enable; /* RW;Whether LDC is enbale */
    OT_MAPI_LdcV3Attr attr;
} OT_MAPI_VPROC_LdcV3Attr;

typedef struct {
    TD_BOOL enable; /* RW;Whether LDC is enbale */
    OT_MAPI_LdcV4Attr attr;
} OT_MAPI_VPROC_LdcV4Attr;

/** @} */ /** <!-- ==== VPROC End ==== */
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_VPROC_ADAPT_DEFINE_H__ */
