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

#ifndef __OT_MAPI_VCAP_H__
#define __OT_MAPI_VCAP_H__

#include "ot_mapi_vcap_define.h"


#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */


/** \addtogroup     VCAP */
/** @{ */ /** <!-- [VCAP] */

/**
 * @brief init sensor info.
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @param[in] sensorInfo OT_MAPI_VCAP_SensorInfo *:sensor info
 * @param[in] resetSensor TD_BOOL:sensor clock reset flag.
 * @return 0  init sensor info success.
 * @return Non 0  init sensor info fail.
 */
TD_S32 SS_MAPI_VCAP_InitSensor(TD_HANDLE vcapDevHdl, const OT_MAPI_VCAP_SensorInfo *sensorInfo, TD_BOOL resetSensor);

/**
 * @brief deinit sensor,close mipi and sensor clock.
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @return 0  deinit sensor success.
 * @return Non 0  deinit sensor.
 */
TD_S32 SS_MAPI_VCAP_DeinitSensor(TD_HANDLE vcapDevHdl);

/**
 * @brief Get sensor attr count
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @param[out] snsCnt TD_U32 *:sensor attr counts
 * @return 0  Get sensor attribute success.
 * @return Non 0 Get sensor attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetSensorCnt(TD_HANDLE vcapDevHdl, TD_U32 *snsCnt);

/**
 * @brief Get sensor attribute.
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @param[in] snsIndex TD_U32:index of sensor linked to the same video capture device.
 * @param[out] vcapSensorAttr :OT_MAPI_VCAP_SensorAttr *:sensor attribute
 * @return 0  Get sensor attribute success.
 * @return Non 0  Get sensor attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetSensorAttr(TD_HANDLE vcapDevHdl, TD_U32 snsIndex, OT_MAPI_VCAP_SensorAttr *vcapSensorAttr);

/**
 * @brief Set sensor framerate,Called after isp start
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @param[in] snsIndex TD_U32:index of sensor linked to the same video capture device.
 * @param[in] framerate TD_FLOAT:sensor framerate
 * @return 0  Set sensor attribute success.
 * @return Non 0 Set sensor attribute fail.
 */
TD_S32 SS_MAPI_VCAP_SetSensorFrameRate(TD_HANDLE vcapDevHdl, TD_U32 snsIndex, TD_FLOAT framerate);

/**
 * @brief Get sensor framerate
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @param[in] snsIndex TD_U32:index of sensor linked to the same video capture device.
 * @param[out] framerate TD_FLOAT *:sensor framerate
 * @return 0  Get sensor attribute success.
 * @return Non 0 Get sensor attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetSensorFrameRate(TD_HANDLE vcapDevHdl, TD_U32 snsIndex, TD_FLOAT *framerate);

/**
 * @brief Get sensor modes count
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @param[in] snsIndex TD_U32:index of sensor linked to the same video capture device.
 * @param[out] modesCnt TD_S32 *:sensor mode counts
 * @return 0  Get sensor attribute success.
 * @return Non 0 Get sensor attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetSensorModesCnt(TD_HANDLE vcapDevHdl, OT_MAPI_SENSOR_Type snsType, TD_S32 *modesCnt);

/**
 * @brief Get sensor All modes
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @param[in] snsIndex TD_U32:index of sensor linked to the same video capture device.
 * @param[in] modesCnt TD_S32:sensor mode counts
 * @param[out] sensorModes OT_MAPI_SENSOR_Mode *:sensor modes
 * @return 0  Get sensor attribute success.
 * @return Non 0 Get sensor attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetSensorAllModes(TD_HANDLE vcapDevHdl, OT_MAPI_SENSOR_Type snsType, TD_S32 modesCnt,
                                      OT_MAPI_SENSOR_Mode *sensorModes);

/**
 * @brief Start VCAP Device
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @return 0  Start VCAP Device success.
 * @return Non 0 Start VCAP Device fail.
 */
TD_S32 SS_MAPI_VCAP_StartDev(TD_HANDLE vcapDevHdl);

/**
 * @brief Stop VCAP Device
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @return 0  Stop VCAP Device success.
 * @return Non 0 Stop VCAP Device fail.
 */
TD_S32 SS_MAPI_VCAP_StopDev(TD_HANDLE vcapDevHdl);

/**
 * @brief Set front sensor or AD VCNumber which is connected to front sensor or AD
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] vcNumber TD_U32:VC Number.
 * @return 0  Set Pipe VCNumber success.
 * @return Non 0 Set Pipe VCNumber fail.
 */
TD_S32 SS_MAPI_VCAP_SetPipeVCNumber(TD_HANDLE vcapPipeHdl, TD_U32 vcNumber);

/**
 * @brief Get front sensor or AD VCNumber which is connected to front sensor or AD
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[out] vcNumber TD_U32 *:VC Number pointer.
 * @return 0  Get Pipe VCNumber success.
 * @return Non 0 Get Pipe VCNumber fail.
 */
TD_S32 SS_MAPI_VCAP_GetPipeVCNumber(TD_HANDLE vcapPipeHdl, TD_U32 *vcNumber);

/**
 * @brief Start VCAP Pipe
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @return 0  Start VCAP Pipe success.
 * @return Non 0 Start VCAP Pipe fail.
 */
TD_S32 SS_MAPI_VCAP_StartPipe(TD_HANDLE vcapPipeHdl);

/**
 * @brief Stop VCAP Pipe
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @return 0  Stop VCAP Pipe success.
 * @return Non 0 Stop VCAP Pipe fail.
 */
TD_S32 SS_MAPI_VCAP_StopPipe(TD_HANDLE vcapPipeHdl);

/**
 * @brief Init VCAP ISP
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @return 0  Init VCAP ISP success.
 * @return Non 0 Init VCAP ISP fail.
 */
TD_S32 SS_MAPI_VCAP_InitISP(TD_HANDLE vcapPipeHdl);

/**
 * @brief deinit VCAP ISP
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @return 0  deinit VCAP ISP success.
 * @return Non 0 deinit VCAP ISP fail.
 */
TD_S32 SS_MAPI_VCAP_DeinitISP(TD_HANDLE vcapPipeHdl);

/**
 * @brief Start VCAP ISP
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @return 0  Start VCAP ISP success.
 * @return Non 0 Start VCAP ISP fail.
 */
TD_S32 SS_MAPI_VCAP_StartISP(TD_HANDLE vcapPipeHdl);

/**
 * @brief Stop VCAP ISP
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @return 0  Stop VCAP ISP success.
 * @return Non 0 Stop VCAP ISP fail.
 */
TD_S32 SS_MAPI_VCAP_StopISP(TD_HANDLE vcapPipeHdl);

/**
 * @brief Set VCAP attribute
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @param[in] vcapAttr OT_MAPI_VCAP_Attr *:video capture attribute
 * @return 0  Set VCAP attribute success.
 * @return Non 0 Set VCAP attribute fail.
 */
TD_S32 SS_MAPI_VCAP_SetAttr(TD_HANDLE vcapDevHdl, const OT_MAPI_VCAP_Attr *vcapAttr);

/**
 * @brief Get VCAP attribute
 * @param[in] vcapDevHdl TD_HANDLE:handle of video capture device.
 * @param[in] vcapAttr OT_MAPI_VCAP_Attr *:video capture attribute
 * @return 0  Get VCAP attribute success.
 * @return Non 0 Get VCAP attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetAttr(TD_HANDLE vcapDevHdl, OT_MAPI_VCAP_Attr *vcapAttr);

/**
 * @brief set VCAP expand attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's CHN.
 * @param[in] command OT_MAPI_VCAP_Cmd:control CMD.
 * @param[in] cmdAttr TD_VOID*:expand attribute struct.
 * @param[in] len TD_U32:expand attribute struct length.
 * @return 0  set VCAP expand attribute success.
 * @return Non 0  set VCAP expand attribute fail.
 */
TD_S32 SS_MAPI_VCAP_SetAttrEx(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl, OT_MAPI_VCAP_Cmd command,
                              const TD_VOID *cmdAttr, TD_U32 len);

/**
 * @brief get VCAP expand attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[in] command OT_MAPI_VCAP_Cmd:control CMD.
 * @param[out] cmdAttr TD_VOID*:expand attribute struct.
 * @param[in] len TD_U32:expand attribute struct length.
 * @return 0  get VCAP expand attribute success.
 * @return Non 0  get VCAP expand attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetAttrEx(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl, OT_MAPI_VCAP_Cmd command,
                              TD_VOID *cmdAttr, TD_U32 len);

/**
 * @brief Start VCAP channel
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[in] cmdAttr TD_VOID*:expand attribute struct.
 * @param[in] len TD_U32:expand attribute struct length.
 * @return 0  Start VCAP CHN success.
 * @return Non 0 Start VCAP CHN fail.
 */
TD_S32 SS_MAPI_VCAP_StartChn(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl);

/**
 * @brief Stop VCAP channel
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @return 0  Stop VCAP CHN success.
 * @return Non 0 Stop VCAP CHN fail.
 */
TD_S32 SS_MAPI_VCAP_StopChn(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl);

/**
 * @brief set channel crop attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[in] vcapCropInfo OT_MAPI_VCAP_CropInfo*:channel crop attribute.
 * @return 0  set channel crop attribute success.
 * @return Non 0  set channel crop attribute fail.
 */
TD_S32 SS_MAPI_VCAP_SetChnCropAttr(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl,
    const OT_MAPI_VCAP_CropInfo *vcapCropInfo);

/**
 * @brief get channel crop attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[out] vcapCropInfo OT_MAPI_VCAP_CropInfo*:channel crop attribute.
 * @return 0  get channel crop attribute success.
 * @return Non 0  get channel crop attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetChnCropAttr(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl,
    OT_MAPI_VCAP_CropInfo *vcapCropInfo);

#ifdef SUPPORT_DIS
/**
 * @brief set DIS chnl attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[in] vcapDisAttr OT_MAPI_VCAP_DisAttr*:DIS attribute.
 * @return 0  set DIS attribute success.
 * @return Non 0  set DIS attribute DIS fail.
 */
TD_S32 SS_MAPI_VCAP_SetChnDisAttr(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl,
                                  const OT_MAPI_VCAP_DisAttr *vcapDisAttr);

/**
 * @brief get DIS chnl attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[out] vcapDisAttr OT_MAPI_VCAP_DisAttr*:DIS attribute.
 * @return 0  get DIS attribute success.
 * @return Non 0  get DIS attribute DIS fail.
 */
TD_S32 SS_MAPI_VCAP_GetChnDisAttr(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl,
                                  OT_MAPI_VCAP_DisAttr *vcapDisAttr);

/**
 * @brief set DIS alg attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[in] disAlgAttr OT_MAPI_VCAP_DisAttr*:DIS attribute.
 * @return 0  set DIS attribute success.
 * @return Non 0  set DIS attribute DIS fail.
 */
TD_S32 SS_MAPI_VCAP_SetDisAlgAttr(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl,
    const OT_MAPI_VCAP_DisAlgAttr *disAlgAttr);

/**
 * @brief get DIS alg attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[out] disAlgAttr OT_MAPI_VCAP_DisAttr*:DIS attribute.
 * @return 0  get DIS attribute success.
 * @return Non 0  get DIS attribute DIS fail.
 */
TD_S32 SS_MAPI_VCAP_GetDisAlgAttr(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl, OT_MAPI_VCAP_DisAlgAttr *disAlgAttr);
#endif

#ifdef SUPPORT_MOTION_DENOISE
/**
 * @brief set motiondenoise.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[in] vcapDisAttr OT_MAPI_VCAP_DisAttr:dis attr.
 * @return 0  set motiondenoise success.
 * @return Non 0  set motiondenoise fail.
 */
TD_S32 SS_MAPI_VCAP_SetMotionDenoise(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl,
    const OT_MAPI_VCAP_DisAttr *vcapDisAttr);
#endif
/**
 * @brief Set snap attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] vcapSnapAttr OT_MAPI_VCAP_SnapAttr*:vcapSnapAttr
 * @return 0  Set snap attribute success.
 * @return Non 0  Set snap attribute fail.
 */
TD_S32 SS_MAPI_VCAP_SetSnapAttr(TD_HANDLE vcapPipeHdl, const OT_MAPI_VCAP_SnapAttr *vcapSnapAttr);

/**
 * @brief Get snap attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] vcapSnapAttr OT_MAPI_VCAP_SnapAttr*:vcapSnapAttr
 * @return 0  Get snap attribute success.
 * @return Non 0  Get snap attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetSnapAttr(TD_HANDLE vcapPipeHdl, OT_MAPI_VCAP_SnapAttr *vcapSnapAttr);

/**
 * @brief snap Start Trigger.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @return 0  snap Start Trigger success.
 * @return Non 0  snap Start Trigger fail.
 */
TD_S32 SS_MAPI_VCAP_StartTrigger(TD_HANDLE vcapPipeHdl);

/**
 * @brief snap Stop Trigger.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @return 0  snap Stop Trigger success.
 * @return Non 0  snap Stop Trigger fail.
 */
TD_S32 SS_MAPI_VCAP_StopTrigger(TD_HANDLE vcapPipeHdl);

/**
 * @brief set VCAP exif attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] vcapExifInfo OT_MAPI_VCAP_SnapExifInfo*:exif attribute.
 * @return 0  set VCAP exif attribute success.
 * @return Non 0  set VCAP exif attribute fail.
 */
TD_S32 SS_MAPI_VCAP_SetExifInfo(TD_HANDLE vcapPipeHdl, const OT_MAPI_VCAP_SnapExifInfo *vcapExifInfo);

/**
 * @brief get VCAP exif attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[out] vcapExifInfo OT_MAPI_VCAP_SnapExifInfo*:exif attribute.
 * @return 0  get VCAP exif attribute success.
 * @return Non 0  get VCAP exif attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetExifInfo(TD_HANDLE vcapPipeHdl, OT_MAPI_VCAP_SnapExifInfo *vcapExifInfo);

/**
 * @brief set dump normal and BNR raw attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] vcapDumpAttr VI_DUMP_ATTR_S*:dump raw attribute .
 * @return 0  set dump normal and BNR raw attribute success.
 * @return Non 0  set dump normal raw attribute fail.
 */
TD_S32 SS_MAPI_VCAP_SetDumpRawAttr(TD_HANDLE vcapPipeHdl, const OT_MAPI_VCAP_DumpAttr *vcapDumpAttr);

/**
 * @brief get dump normal and BNR raw attribute.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[out] vcapDumpAttr VI_DUMP_ATTR_S*:dump raw attribute .
 * @return 0  get dump normal and BNR raw attribute success.
 * @return Non 0  get dump normal and BNR raw attribute fail.
 */
TD_S32 SS_MAPI_VCAP_GetDumpRawAttr(TD_HANDLE vcapPipeHdl, OT_MAPI_VCAP_DumpAttr *vcapDumpAttr);

/**
 * @brief start dump normal raw .
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] count TD_U32:dump frame count .
 * @param[out] procRawDataInfo:struct of write normal raw .
 * @return 0  start dump normal raw success.
 * @return Non 0  start dump normal raw fail.
 */
TD_S32 SS_MAPI_VCAP_StartDumpRaw(TD_HANDLE vcapPipeHdl, TD_U32 count,
    const OT_MAPI_VCAP_RawDataProcCBInfo *procRawDataInfo);

/**
 * @brief stop dump normal raw .
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @return 0  stop dump normal raw success.
 * @return Non 0  stop dump normal raw fail.
 */
TD_S32 SS_MAPI_VCAP_StopDumpRaw(TD_HANDLE vcapPipeHdl);

/**
 * @brief init Motion Sensor .
 * @param[in] motionSensorInfo OT_MAPI_VCAP_MotionSensorInfo:info of Motionsensor.
 * @return 0  init Motion Sensor success.
 * @return Non 0  init Motion Sensor fail.
 */
TD_S32 SS_MAPI_VCAP_InitMotionSensor(const OT_MAPI_VCAP_MotionSensorInfo *motionSensorInfo);

/**
 * @brief deinit Motion Sensor .
 * @param[out] motionSensorInfo OT_MAPI_VCAP_MotionSensorInfo:info of Motionsensor.
 * @return 0  deinit Motion Sensor success.
 * @return Non 0  deinit Motion Sensor fail.
 */
TD_S32 SS_MAPI_VCAP_DeinitMotionSensor(OT_MAPI_VCAP_MotionSensorInfo *motionSensorInfo);

/**
 * @brief Set the sensor library path and register all the sensors.
 * @param[in] libPath TD_CHAR *:sensor lib path.
 * @return 0  register sensors successful.
 * @return non 0  register sensors fail.
 */
TD_S32 SS_MAPI_VCAP_SetSensorLibPath(const TD_CHAR *libPath);

/**
 * @brief get sensor count.
 * @param[out] sensorCnt TD_U32 *:count of sensor.
 * @return 0  get sensor success.
 * @return Non 0  get sensor fail.
 */
TD_S32 SS_MAPI_VCAP_GetSensorCount(TD_U32 *sensorCnt);

/**
 * @brief get all sensors describe info.
 * @param[out] infoArray SensorDescribeInfo *: all describe info.
 * @param[in] sensorCnt TD_U32:count of sensor.
 * @return 0  get all sensors success.
 * @return Non 0  get all sensors fail.
 */
TD_S32 SS_MAPI_VCAP_GetSensor(OT_MAPI_SENSOR_DescribeInfo *infoArray, TD_U32 sensorCnt);

/**
 * @brief Start Rotation Compensation .
 * @param[in] rotationCompCBInfo rotationCompCBInfo:Rotation Compensation Process Callback Func.
 * @return 0  Start Rotation Compensation success.
 * @return Non 0  Start Rotation Compensation fail.
 */
TD_S32 SS_MAPI_VCAP_StartRotationCompensation(
    const OT_MAPI_VCAP_RotationCompCBInfo *rotationCompCBInfo);

/**
 * @brief Stop Rotation Compensation .
 * @return 0  Stop Rotation Compensation success.
 * @return Non 0  Stop Rotation Compensation fail.
 */
TD_S32 SS_MAPI_VCAP_StopRotationCompensation(TD_VOID);

/** @} */ /** <!-- ==== VCAP End ==== */

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_VCAP_H__ */
