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

#ifndef __OT_MAPI_VPROC_H__
#define __OT_MAPI_VPROC_H__

#include "ot_mapi_vproc_define.h"


#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/* *******Vpss******* */
/**
 * @brief init vpss group attr.
 * @param[in] vpssHdl TD_HANDLE:handle of vpss. It's integer from 0 to 31.
 * @param[in] vpssAttr OT_MAPI_VPROC_VpssAttr *:pointer of vpss attribute.Static attribute.
 * @return 0  init vpss group attr successful.
 * @return non 0  init vpss group attr fail.
 */
TD_S32 SS_MAPI_VPROC_InitVpss(TD_HANDLE vpssHdl, const OT_MAPI_VPROC_VpssAttr *vpssAttr);

/**
 * @brief deinit vpss group attr.
 * @param[in] vpssHdl TD_HANDLE:handle of vpss. It's integer from 0 to 31.
 * @return 0  deinit vpss group attr successful.
 * @return non 0  deinit vpss group attr fail.
 */
TD_S32 SS_MAPI_VPROC_DeinitVpss(TD_HANDLE vpssHdl);

/**
 * @brief bind vcap to vproc.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[in] vpssHdl TD_HANDLE:handle of vpss.
 * @return 0  bind vcap to vproc successful.
 * @return non 0  bind vcap to vproc fail.
 */
TD_S32 SS_MAPI_VPROC_BindVcap(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl, TD_HANDLE vpssHdl);

/**
 * @brief unbind vcap to vproc.
 * @param[in] vcapPipeHdl TD_HANDLE:handle of video capture PIPE.
 * @param[in] pipeChnHdl TD_HANDLE:handle of video capture PIPE's channel.
 * @param[in] vpssHdl TD_HANDLE:handle of vpss.
 * @return 0  unbind vcap to vproc successful.
 * @return non 0  unbind vcap to vproc fail.
 */
TD_S32 SS_MAPI_VPROC_UnBindVcap(TD_HANDLE vcapPipeHdl, TD_HANDLE pipeChnHdl, TD_HANDLE vpssHdl);

/**
 * @brief Bind vdec to vproc.
 * @param[in] vdecHdl TD_HANDLE:handle of video decode.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @return 0  successful.
 * @return non 0  fail.
 */
TD_S32 SS_MAPI_VPROC_BindVdec(TD_HANDLE vdecHdl, TD_HANDLE vpssHdl);

/**
 * @brief Unbind vdec from vproc.
 * @param[in] vdecHdl TD_HANDLE:handle of video decode.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @return 0  successful.
 * @return non 0  fail.
 */
TD_S32 SS_MAPI_VPROC_UnBindVdec(TD_HANDLE vdecdl, TD_HANDLE vpssHdl);

/* *******VPort******* */
/**
 * @brief set attribute of vport in vpss.
 * @param[in] vpssHdl TD_HANDLE:handle of vpss.
 * @param[in] vportHdl TD_HANDLE:handle of vport.
 * @param[in] vportAttr OT_MAPI_VPROC_VportAttr *:pointer of vport attribute. Dynamic attribute.
 * @return 0  set attribute of vport in vpss successful.
 * @return non 0  set attribute of vport in vpss fail.
 */
TD_S32 SS_MAPI_VPROC_SetPortAttr(TD_HANDLE vpssHdl, TD_HANDLE vportHdl, const OT_MAPI_VPROC_VportAttr *vportAttr);

/**
 * @brief get attribute of vport in vpss.
 * @param[in] vpssHdl TD_HANDLE:handle of vpss.
 * @param[in] vportHdl TD_HANDLE:handle of vport.
 * @param[out] vportAttr OT_VPORT_ATTR_S *:pointer of vport attribute.
 * @return 0  get attribute of vport in vpss successful.
 * @return non 0  get attribute of vport in vpss fail.
 */
TD_S32 SS_MAPI_VPROC_GetPortAttr(TD_HANDLE vpssHdl, TD_HANDLE vportHdl, OT_MAPI_VPROC_VportAttr *vportAttr);

/**
 * @brief set attribute of extern port in vpss.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of extern vport.
 * @param[in] extVportAttr OT_MAPI_VPROC_ExtVportAttr *: pointer of extern vport attribute. Dynamic attribute.
 * @return 0  set attribute of extern port in vpsssuccessful.
 * @return non 0  set attribute of extern port in vpss fail.
 */
TD_S32 SS_MAPI_VPROC_SetExtPortAttr(TD_HANDLE vpssHdl, TD_HANDLE vportHdl,
    const OT_MAPI_VPROC_ExtVportAttr *extVportAttr);

/**
 * @brief get attribute of extern port in vpss.
 * @param[in] vpssHdl TD_HANDLE:handle of vpss.
 * @param[in] vportHdl TD_HANDLE:handle of extern vport.
 * @param[out] extVportAttr OT_MAPI_VPROC_ExtVportAttr *:pointer of extern vport attribute.
 * @return 0  get attribute of extern port in vpss successful.
 * @return non 0  get attribute of extern port in vpss fail.
 */
TD_S32 SS_MAPI_VPROC_GetExtPortAttr(TD_HANDLE vpssHdl, TD_HANDLE vportHdl,
    OT_MAPI_VPROC_ExtVportAttr *extVportAttr);

/**
 * @brief start vport in vpss.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @return 0  start vport successful.
 * @return non 0  start vport fail.
 */
TD_S32 SS_MAPI_VPROC_StartPort(TD_HANDLE vpssHdl, TD_HANDLE vportHdl);

/**
 * @brief stop vport in vpss.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @return 0  stop vport successful.
 * @return non 0  stop vport fail.
 */
TD_S32 SS_MAPI_VPROC_StopPort(TD_HANDLE vpssHdl, TD_HANDLE vportHdl);

/**
 * @brief set corresponding attributes of a vpss,including mirror, flip, rotate etc.
 * @param[in] vpssHdl TD_HANDLE :handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @param[in] command OT_MAPI_VPROC_Cmd : Setting command.
 * @param[in] cmdAttr TD_VOID:The struct of corresponding attributes.Dynamic attribute.
 * @param[in] len TD_U32: length of the extend attribute
 * @return 0  set corresponding attributes successful.
 * @return non 0 set corresponding attributes fail.
 */
TD_S32 SS_MAPI_VPROC_SetPortAttrEx(TD_HANDLE vpssHdl, TD_HANDLE vportHdl, OT_MAPI_VPROC_Cmd command,
    const TD_VOID *cmdAttr, TD_U32 len);

/**
 * @brief get corresponding attributes of a vproc,including mirror, flip, rotate etc.
 * @param[in] vpssHdl TD_HANDLE :handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @param[in] command OT_MAPI_VPROC_Cmd : Getting command.
 * @param[out] cmdAttr TD_VOID:The struct of corresponding attributes.
 * @param[in] len TD_U32: length of the extend attribute
 * @return 0  get corresponding attributes successful.
 * @return non 0  get corresponding attributes fail.
 */
TD_S32 SS_MAPI_VPROC_GetPortAttrEx(TD_HANDLE vpssHdl, TD_HANDLE vportHdl, OT_MAPI_VPROC_Cmd command,
    TD_VOID *cmdAttr, TD_U32 len);

/**
 * @brief set vproc crop info.
 * @param[in] vpssHdl TD_HANDLE :handle of vpss.
 * @param[in] cropInfo OT_MAPI_VPROC_CropInfo *: Crop info pointer.
 * @return 0  set vproc crop info successful.
 * @return non 0 set vproc crop info fail.
 */
TD_S32 SS_MAPI_VPROC_SetGrpCrop(TD_HANDLE vpssHdl, const OT_MAPI_VPROC_CropInfo *cropInfo);

/**
 * @brief set vproc crop info.
 * @param[in] vpssHdl TD_HANDLE :handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @param[in] cropInfo OT_MAPI_VPROC_CropInfo *: Crop info pointer.
 * @return 0  set vproc crop info successful.
 * @return non 0 set vproc crop info fail.
 */
TD_S32 SS_MAPI_VPROC_SetPortCrop(TD_HANDLE vpssHdl, TD_HANDLE vportHdl, const OT_MAPI_VPROC_CropInfo *cropInfo);

/**
 * @brief get vproc crop info.
 * @param[in] vpssHdl TD_HANDLE:handle of vpss.
 * @param[in] vportHdl TD_HANDLE:handle of vport.
 * @param[out] cropInfo OT_MAPI_VPROC_CropInfo *: Crop info pointer.
 * @return 0  get vproc crop info successful.
 * @return non 0  get vproc crop info fail.
 */
TD_S32 SS_MAPI_VPROC_GetPortCrop(TD_HANDLE vpssHdl, TD_HANDLE vportHdl, OT_MAPI_VPROC_CropInfo *cropInfo);

/* *******DumpYUV******* */
/**
 * @brief get frame from vport of vpss.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @param[in] isStitch TD_BOOL: flag of stitch.
 * @param[out] yuvFrameData OT_MAPI_FrameData *: pointer of framedata.
 * @return 0  get frame from vport of vpss successful.
 * @return non 0  get frame from vport of vpss fail.
 */
TD_S32 SS_MAPI_VPROC_GetPortFrame(TD_HANDLE grpHdl, TD_HANDLE portHdl, TD_BOOL isStitch,
    OT_MAPI_FrameData *yuvFrameData);

/**
 * @brief release frame from vport of vpss.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @param[in] isStitch TD_BOOL: flag of stitch.
 * @param[out] yuvFrameData OT_MAPI_FrameData* : pointer of framedata.
 * @return 0  release frame from vport successful.
 * @return non 0  release frame from vport fail.
 */
TD_S32 SS_MAPI_VPROC_ReleasePortFrame(TD_HANDLE grpHdl, TD_HANDLE portHdl, TD_BOOL isStitch,
    const OT_MAPI_FrameData *yuvFrameData);

/**
 * @brief set dump YUV attribute form vport of vpss.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @param[in] dumpYUVAttr OT_MAPI_VPROC_DumpYuvAttr* : pointer of DumpYUV attribute.
 * @return 0  set dump YUV attribute form vport successful.
 * @return non 0  set dump YUV attribute form vport fail.
 */
TD_S32 SS_MAPI_VPROC_SetVpssDumpYuvAttr(TD_HANDLE vpssHdl, TD_HANDLE vportHdl,
    const OT_MAPI_VPROC_DumpYuvAttr *dumpYuvAttr);

/**
 * @brief get dump Yuv attribute form vport of vpss.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @param[out] dumpYuvAttr OT_MAPI_VPROC_DumpYuvAttr* : pointer of DumpYuv attribute.
 * @return 0  get dump Yuv attribute form vport successful.
 * @return non 0  get dump Yuv attribute form vport fail.
 */
TD_S32 SS_MAPI_VPROC_GetVpssDumpYuvAttr(TD_HANDLE vpssHdl, TD_HANDLE vportHdl,
    OT_MAPI_VPROC_DumpYuvAttr *dumpYuvAttr);

/**
 * @brief start dump Yuv data form port of vproc.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @param[in] count TD_S32: the number of dump Yuv data.
 * @param[in] dumpYuvCBInfo OT_MAPI_VPROC_DumpYuvCBInfo *: The pointer of callback function of dump Yuv data.
 * @return 0  start dump Yuv data form port successful.
 * @return non 0  start dump Yuv data form port fail.
 */
TD_S32 SS_MAPI_VPROC_StartVpssDumpYuv(TD_HANDLE vpssHdl, TD_HANDLE vportHdl, TD_S32 count,
    const OT_MAPI_VPROC_DumpYuvCBInfo *dumpYuvCBInfo);

/**
 * @brief stop dump Yuv data form vport of vpss.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @param[in] vportHdl TD_HANDLE : handle of vport.
 * @return 0  stop dump Yuv data form vport successful.
 * @return non 0  stop dump Yuv data form vport fail.
 */
TD_S32 SS_MAPI_VPROC_StopVpssDumpYuv(TD_HANDLE vpssHdl, TD_HANDLE vportHdl);

/**
 * @brief send frame data to vpss.
 * @param[in] vpssHdl TD_HANDLE : handle of vpss.
 * @param[in] framedata OT_MAPI_FrameData *: frame data info.
 * @return 0  successful.
 * @return non 0  fail.
 */
TD_S32 SS_MAPI_VPROC_SendFrame(TD_HANDLE vpssHdl, const OT_MAPI_FrameData *framedata);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_VPROC_H__ */
