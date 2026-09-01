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

#ifndef OT_DNG_H
#define OT_DNG_H

#include <unistd.h>
#include <string.h>
#include "ot_mw_type.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#define DNG_MAX_FILE_NAME                    (128) /* file name path max */
#define DNG_MUXER_LENINFO_LEN                (4)
#define DNG_MUXER_REF_BW                     (6)
#define DNG_MUXER_CROP_LEN                   (2)
#define DNG_MUXER_SCALE_LEN                  (2)
#define DNG_MUXER_REPEAT_LEN                 (2)
#define DNG_MUXER_GPSVER_LEN                 (4)
#define DNG_MUXER_TUDE_LEN                   (3)
#define DNG_MUXER_XPCOMMENT_LEN              (128)
#define DNG_MUXER_XPKEYWORDS_LEN             (16)
#define DNG_MUXER_CFACOLORPLANE              (3)
#define DNG_MUXER_MATRIX_SIZE                (9)
#define DNG_MUXER_NP_SIZE                    (6)
#define DNG_MUXER_ISP_BAYER_CHN              (4)
#define DNG_MUXER_DCF_DESCRIPTION_LENGTH     (32)
#define DNG_MUXER_DATETIME_LENGTH            (20)
/* HueDivisions * SaturationDivisions * ValueDivisions * 3 default: 6*6*3*3 */
#define DNG_MUXER_PROFILEHUESATMAPDATA_LENGTH (324)
#define DNG_MUXER_PROFILEHUESATMAPDIM_LENGTH  (3)
#define DNG_DATETIME_LEN                     (32)
#define TIFFTAG_ORIGINALBESTQUALITYSIZE      (51090)
#define TIFFTAG_XPCOMMENT                    (40092)
#define TIFFTAG_XPKEYWORDS                   (40094)

typedef enum DNG_MUXER_IMAGE_TYPE_E {
    OT_DNG_MUXER_IMAGE_IFD0 = 1,  // it may have subifds when it's thm data;if no subifds,it's raw data
    OT_DNG_MUXER_IMAGE_SCREEN,    // sub ifd of ifd0,must have ifd0 already
    OT_DNG_MUXER_IMAGE_RAW,       // subifd of ifd0,must have ifd0 already
} OT_DNG_MUXER_IMAGE_TYPE_E;

typedef enum DNG_MUXER_CFALAYOUT_TYPE_E {
    DNG_MUXER_CFALAYOUT_TYPE_RECTANGULAR = 1,
    DNG_MUXER_CFALAYOUT_TYPE_A, /* a,b,c... not support */
    DNG_MUXER_CFALAYOUT_TYPE_B,
    DNG_MUXER_CFALAYOUT_TYPE_C,
    DNG_MUXER_CFALAYOUT_TYPE_D,
    DNG_MUXER_CFALAYOUT_TYPE_E,
    DNG_MUXER_CFALAYOUT_TYPE_F,
    DNG_MUXER_CFALAYOUT_TYPE_G,
    DNG_MUXER_CFALAYOUT_TYPE_H,
    DNG_MUXER_CFALAYOUT_TYPE_BUTT
} OT_DNG_MUXER_CFALAYOUT_TYPE_E;

typedef struct DNG_MUXER_SRATIONAL_S {
    TD_S32 s32Numerator;   /* represents the numerator of a fraction, */
    TD_S32 s32Denominator; /* the denominator. */
} OT_DNG_MUXER_SRATIONAL_S;

typedef struct DNG_MUXER_RATIONAL_S {
    TD_U32 u32Numerator;   /* represents the numerator of a fraction, */
    TD_U32 u32Denominator; /* the denominator. */
} OT_DNG_MUXER_RATIONAL_S;

typedef struct DNG_MUXER_EXIF_INFO_S {
    TD_CHAR aszDateTimeOriginal[DNG_MUXER_DATETIME_LENGTH];  // 0x9003 DateTimeOriginal
    TD_CHAR aszCaptureTime[DNG_MUXER_DATETIME_LENGTH];       // 0x9004 DateTimeDigitized
    TD_FLOAT fExposureTime;                                  /* Exposure time (reciprocal of shutter speed). */
    /* Indicates the exposure mode set when the image was shot.
     * 0 = Auto exposure,1 = Manual exposure, 2 = Auto bracket */
    TD_U16 u16ExposureMode;
    /* Exposure program that the camera used when image was taken. '1' means manual control, '2'
     * program normal, '3' aperture priority, '4' shutter priority, '5' program creative (slow program),
     * '6' program action(high-speed program), '7' portrait mode, '8' landscape mode */
    TD_U16 u16ExposureProgram;
    /* Light source, actually this means white balance setting. '0' means unknown, '1' daylight, '2'
     * fluorescent, '3' tungsten, '10' flash, '17' standard light A, '18' standard light B, '19' standard light
     * C, '20' D55, '21' D65, '22' D75, '255' other */
    TD_U16 u16LightSource;
    /* The actual F-number (F-stop) of lens when the image was taken */
    TD_FLOAT fFNumber;
    TD_U16 u16ISOSpeedRatings;                               /* CCD sensitivity equivalent to Ag-Hr film speedrate */
    TD_FLOAT fExposureBiasValue;                             /* Exposure bias (compensation) value of taking picture */
    /* Exposure metering method. '0' means unknown, '1' average, '2' center weighted average, '3'
     * spot, '4' multi-spot, '5' multi-segment, '6' partial, '255' other */
    TD_U16 u16MeteringMode;
    /* Focal length of lens used to take image. Unit is millimeter */
    TD_FLOAT fFocalLength;
    /* Indicates the white balance mode set when the image was shot. */
    TD_U16 u16WhiteBalance;
    /* Indicates the direction of saturation processing applied by the camera when the image was shot.
     * 0 = Normal,1 = Low saturation,2 = High saturation */
    TD_U16 u16Saturation;
    /* Indicates the direction of sharpness processing applied by the camera when the image was shot.
     * 0 = Normal,1 = Soft,2 = Hard . */
    TD_U16 u16Sharpness;
    TD_FLOAT fMaxApertureValue;                              /* Maximum aperture value of lens. */
    /* Indicates the type of scene. Value '0x01' means that the image was directly photographed. */
    TD_U8 u8SceneType;
    /* Indicates the use of special processing on image data, such as rendering geared to output.
     * 0 = Normal process  1 = Custom process   */
    TD_U16 u16CustomRendered;
    /* Indicates the equivalent focal length assuming a 35mm film camera, in mm */
    TD_U16 u16FocalLengthIn35mmFilm;
    /* Indicates the type of scene that was shot. 0 = Standard,1 = Landscape,2 = Portrait,3 = Night scene. */
    TD_U16 u16SceneCaptureType;
    /* Indicates the degree of overall image gain adjustment. 0 = None,
     * 1 = Low gain up,2 = High gain up,3 = Low gain down,4 = High gain down. */
    TD_U16 u16GainControl;
    /* Indicates the direction of contrast processing applied by the camera when the image was shot. */
    TD_U16 u16Contrast;
    /* whether the picture is captured when a flash lamp is on */
    TD_U16 u16Flash;
    /* Indicates the digital zoom ratio when the image was shot.
     * If the numerator of the recorded value is 0, this indicates that digital zoom was not used. */
    TD_FLOAT fDigitalZoomRatio;
} OT_DNG_MUXER_EXIF_INFO_S;

typedef struct DNG_MUXER_IMAGE_GPS_INFO_S {
    TD_U8 au8GpsVersion[DNG_MUXER_GPSVER_LEN];
    /* GPS LatitudeRef Indicates whether the latitude is north or south latitude,
     * 'N'/'S', default 'N' */
    TD_CHAR chGPSLatitudeRef;
    /* GPS Latitude is expressed as degrees, minutes and seconds,a typical format like "dd/1,mm/1,ss/1",
     * default 0/1, 0/1, 0/1 */
    TD_FLOAT afGPSLatitude[DNG_MUXER_TUDE_LEN];
    /* GPS LongitudeRef Indicates whether the longitude is east or west longitude,
     * 'E'/'W', default 'E' */
    TD_CHAR chGPSLongitudeRef;
    /* GPS Longitude is expressed as degrees, minutes and seconds,a typical format like "dd/1,mm/1,ss/1",
     *  default 0/1, 0/1, 0/1 */
    TD_FLOAT afGPSLongitude[DNG_MUXER_TUDE_LEN];
    /* GPS AltitudeRef Indicates the reference altitude used, 0 - above sea level, 1 - below sea level
     * default 0 */
    TD_U8 u8GPSAltitudeRef;
    /* GPS AltitudeRef Indicates the altitude based on the reference u8GPSAltitudeRef, the reference unit is meters,
     * default 0/1 */
    TD_FLOAT fGPSAltitude;
} OT_DNG_MUXER_GPS_INFO_S;

typedef struct DNG_MUXER_RAW_FORMAT_S {
    TD_FLOAT af32BlackLevel[DNG_MUXER_ISP_BAYER_CHN];
    TD_U8 au8CfaPattern[DNG_MUXER_ISP_BAYER_CHN];    /* 0:red 1:green 2: blue */
    TD_U8 au8CfaPlaneColor[DNG_MUXER_CFACOLORPLANE]; /* 0:red 1:green 2: blue */
    OT_DNG_MUXER_CFALAYOUT_TYPE_E enCfaLayout;
    TD_U16 au16BlcRepeatDim[DNG_MUXER_REPEAT_LEN];
    TD_U32 u32WhiteLevel;
    TD_FLOAT afDefaultScale[DNG_MUXER_SCALE_LEN];
    TD_U16 au16CfaRepeatPatternDim[DNG_MUXER_REPEAT_LEN];
} OT_DNG_MUXER_RAW_FORMAT_S;

typedef struct DNG_MUXER_IMAGE_STATIC_INFO_S {
    TD_FLOAT afColorMatrix1[DNG_MUXER_MATRIX_SIZE];
    TD_FLOAT afColorMatrix2[DNG_MUXER_MATRIX_SIZE];
    TD_FLOAT afCameraCalibration1[DNG_MUXER_MATRIX_SIZE];
    TD_FLOAT afCameraCalibration2[DNG_MUXER_MATRIX_SIZE];
    /* Light source, actually this means white balance setting. '0' means unknown, '1' daylight, '2'
     * fluorescent, '3' tungsten, '10' flash, '17' standard light A, '18' standard light B, '19' standard light
     * C, '20' D55, '21' D65, '22' D75, '255' other */
    TD_U8 u8CalibrationIlluminant1;
    TD_U8 u8CalibrationIlluminant2;
    TD_FLOAT afForwadMatrix1[DNG_MUXER_MATRIX_SIZE];
    TD_FLOAT afForwadMatrix2[DNG_MUXER_MATRIX_SIZE];
} OT_DNG_MUXER_IMAGE_STATIC_INFO_S;  // For raw

typedef struct DNG_MUXER_IMAGE_DYNAMIC_INFO_S {
    TD_FLOAT afAsShotNeutral[DNG_MUXER_CFACOLORPLANE];
    TD_DOUBLE adNoiseProfile[DNG_MUXER_NP_SIZE];
} OT_DNG_MUXER_IMAGE_DYNAMIC_INFO_S;  // for every image

typedef struct DNG_MUXER_IFD0_INFO_S {
    TD_U32 u32SubIFDs;  // count of subifd
    TD_CHAR aszUniqueCameraModel[DNG_MUXER_DCF_DESCRIPTION_LENGTH];
    TD_CHAR aszCameraSerialNumber[DNG_MUXER_DCF_DESCRIPTION_LENGTH];
    TD_CHAR aszMake[DNG_MUXER_DCF_DESCRIPTION_LENGTH];
    TD_CHAR aszModel[DNG_MUXER_DCF_DESCRIPTION_LENGTH];
    TD_CHAR aszSoftware[DNG_MUXER_DCF_DESCRIPTION_LENGTH];
    TD_CHAR aszDateTime[DNG_MUXER_DATETIME_LENGTH];
    TD_U8 u8Orientation;
    TD_U32 au32ProfileHueSatMapDim[DNG_MUXER_PROFILEHUESATMAPDIM_LENGTH];
    TD_FLOAT *pfProfileHueSatMapData1;
    TD_U32 u32Map1Len;
    TD_FLOAT *pfProfileHueSatMapData2;
    TD_U32 u32Map2Len;
    TD_FLOAT afLensInfo[DNG_MUXER_LENINFO_LEN];
    TD_U8 *pu8XmpBuf;  // optional ApplicationNotes TIFFTAG_XMLPACKET
    TD_U32 u32XmpDataLen;
    TD_U8 *pu8XPComment;  // optional
    TD_U32 u32XPCommentLen;
    TD_U8 *pu8XPKeywords;  // optional
    TD_U32 u32XPKeywordsLen;
    TD_U8 *pu8DNGPrivData;  // optional
    TD_U32 u32DNGPrivDataLen;
    TD_BOOL bHasExifIFD;
    TD_BOOL bHasGpsIFD;
    OT_DNG_MUXER_EXIF_INFO_S stExifInfo;
    OT_DNG_MUXER_GPS_INFO_S stGpsInfo;
    OT_DNG_MUXER_IMAGE_DYNAMIC_INFO_S stDynamicInfo;
    OT_DNG_MUXER_IMAGE_STATIC_INFO_S stStaticInfo;
    OT_DNG_MUXER_RAW_FORMAT_S stRawFormat;  // if have no raw subifd,should muxer rawformat param in ifd0
} OT_DNG_MUXER_IFD0_INFO_S;

// screennail subifd
typedef struct DNG_MUXER_SCREENIFD_INFO_S {
    TD_FLOAT fReferenceBlackWhite[DNG_MUXER_REF_BW];
} OT_DNG_MUXER_SCREENIFD_INFO_S;

// raw subifd
typedef struct DNG_MUXER_RAWIFD_INFO_S {
    TD_FLOAT afDefaultCropOrigin[DNG_MUXER_CROP_LEN];
    TD_FLOAT afDefaultCropSize[DNG_MUXER_CROP_LEN];
    TD_VOID *pu8OpcodeList1;  // optional
    TD_U32 u32OpcodeList1DataLen;
    OT_DNG_MUXER_RAW_FORMAT_S stRawFormat;
} OT_DNG_MUXER_RAWIFD_INFO_S;

typedef struct DNG_MUXER_IMAGE_DATA_S {
    TD_U32 u32DataLen;
    TD_U8 *pu8DataBuf;
    TD_U32 u32Stride;  // used for raw data,less or equal to u32width
} OT_DNG_MUXER_IMAGE_DATA_S;

typedef struct DNG_MUXER_IFD_INFO_S {
    TD_U16 u16Photometric;  // photometric interpretation
    TD_U32 u32Width;
    TD_U32 u32Height;
    TD_U16 u16BitPerSample;
    TD_U16 u16SamplePerPixel;
    TD_U16 u16Compression;                  // such as jpeg
    TD_U16 u16PlanarConfig;                 // storage organization
    TD_U32 u32SubfileType;                  // 0 for raw file,newsubfiletype 254
    OT_DNG_MUXER_IMAGE_TYPE_E enImageType;  // thm or screamnail or raw
    union {
        OT_DNG_MUXER_IFD0_INFO_S stIFD0Info;           /* IFD0 info */
        OT_DNG_MUXER_RAWIFD_INFO_S stRawIFDInfo;       /* IFDO subifd: raw IFD info */
        OT_DNG_MUXER_SCREENIFD_INFO_S stScreenIFDInfo; /* IFDO subifd: screennail IFD info */
    };
    OT_DNG_MUXER_IMAGE_DATA_S stImageData;
} OT_DNG_MUXER_IFD_INFO_S;

typedef enum DNG_DEMUXER_IMAGE_TYPE_E {
    OT_DNG_DEMUXER_IMAGE_IFD0 = 1,  // usually thm or raw
    OT_DNG_DEMUXER_IMAGE_SUBSCREEN,
    OT_DNG_DEMUXER_IMAGE_SUBRAW,
} OT_DNG_DEMUXER_IMAGE_TYPE_E;

typedef struct DNG_DEMUXER_IMAGE_INFO_S {
    TD_U32 u32Width;
    TD_U32 u32Height;
    TD_U32 u32DataLen;
    TD_U32 u32SubfileType;
} OT_DNG_DEMUXER_IMAGE_INFO_S;

typedef enum DNG_CONFIG_TYPE_E {
    OT_DNG_CONFIG_TYPE_MUXER = 1,  // usually thm or raw
    OT_DNG_CONFIG_TYPE_DEMUXER,
    OT_DNG_CONFIG_TYPE_BUTT,
} OT_DNG_CONFIG_TYPE_E;

typedef struct DNG_CONFIG_S {
    OT_DNG_CONFIG_TYPE_E enConfigType;
    TD_CHAR aszFileName[DNG_MAX_FILE_NAME]; /* file path and file name */
} OT_DNG_CONFIG_S;

/**
 * @brief create dng.
 * @param[out] ppDng TD_MW_PTR* : return dng  handle
 * @param[in] pstDngCfg OT_DNG_CONFIG_S * : dng config parameter
 * @return   0 success
 * @return  err num  failure
 */
TD_S32 SS_DNG_Create(TD_MW_PTR *ppDng, const OT_DNG_CONFIG_S *pstDngCfg);

/**
 * @brief destroy dng .
 * @param[in] pDng TD_MW_PTR :  dng handle
 * @return   0 success
 * @return  err num  failure
 */

TD_S32 SS_DNG_Destroy(TD_MW_PTR pDng);

/**
 * @brief add dng IFD.
 * @param[in] pDng TD_MW_PTR : dng handle
 * @param[in] pstIFDInfo OT_DNG_MUXER_IFD_INFO_S : dng IFD info
 * @return   0 success
 * @return  err num  failure
 */

TD_S32 SS_DNG_AddIFD(TD_MW_PTR pDng, const OT_DNG_MUXER_IFD_INFO_S *pstIFDInfo);

/**
 * @brief get dng IFD image info.
 * @param[in] pDng TD_MW_PTR : dng handle
 * @param[in] u32IfdIndex TD_U32 : ifd index
 * @param[out] pstImageInfo OT_DNG_DEMUXER_IMAGE_INFO_S* : image info
 * @return   0 success
 * @return  err num  failure
 */

TD_S32 SS_DNG_GetImageInfo(TD_MW_PTR pDng, TD_U32 u32IfdIndex, OT_DNG_DEMUXER_IMAGE_INFO_S *pstImageInfo);

/**
 * @brief get dng IFD image data,please call it after SS_DNG_GetImageInfo.
 * @param[in] pDng TD_MW_PTR : dng handle
 * @param[in] u32DataLen TD_U32 : image data length
 * @param[out] pu8Buffer TD_U8* : image data buffer
 * @return   0 success
 * @return  err num  failure
 */
TD_S32 SS_DNG_GetImageData(TD_MW_PTR pDng, TD_U8 *pu8Buffer, TD_U32 u32DataLen);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif
