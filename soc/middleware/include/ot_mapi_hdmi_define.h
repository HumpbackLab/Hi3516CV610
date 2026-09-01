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

#ifndef __OT_MAPI_HDMI_DEFINE_H__
#define __OT_MAPI_HDMI_DEFINE_H__

#include "ot_mapi_errno.h"
#include "ot_mapi_hdmi_adapt_define.h"
#include "ot_mapi_disp_adapt_define.h"
#include "ot_mapi_audio_adapt_define.h"
#include "ot_mapi_comm_define.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

/** \addtogroup     HDMI */
/** @{ */ /** <!-- [HDMI] */

#define OT_MAPI_HDMI_ENULL_PTR      OT_MAPI_DEF_ERR(OT_MAPI_MOD_HDMI, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NULL_PTR)
#define OT_MAPI_HDMI_ENOTREADY      OT_MAPI_DEF_ERR(OT_MAPI_MOD_HDMI, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_SYS_NOTREADY)
#define OT_MAPI_HDMI_EINVALID_DEVID \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_HDMI, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_INVALID_DEVID)
#define OT_MAPI_HDMI_EINVALID_CHNID \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_HDMI, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_INVALID_CHNID)
#define OT_MAPI_HDMI_ENOT_SUPPORT   OT_MAPI_DEF_ERR(OT_MAPI_MOD_HDMI, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_SUPPORT)
#define OT_MAPI_HDMI_ENOT_PERM      OT_MAPI_DEF_ERR(OT_MAPI_MOD_HDMI, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_PERM)
#define OT_MAPI_HDMI_ENOMEM         OT_MAPI_DEF_ERR(OT_MAPI_MOD_HDMI, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOMEM)
#define OT_MAPI_HDMI_EILLEGAL_PARAM \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_HDMI, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_ILLEGAL_PARAM)
#define OT_MAPI_HDMI_EBUSY          OT_MAPI_DEF_ERR(OT_MAPI_MOD_HDMI, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_BUSY)

typedef struct {
    TD_BOOL connected;     /* < Whether the devices are connected. */
    TD_BOOL supportHdmi;   /* < Whether the HDMI is supported by the device. If the HDMI
                                 is not supported by the device, the device is DVI. */
    TD_BOOL isSinkPowerOn; /* < Whether the sink device is powered on. */

    OT_MAPI_DISP_IntfSync nativeIntfSync;       /* < Physical resolution of the display device. */
    TD_BOOL intfSync[OT_MAPI_DISP_OUTPUT_BUTT];    /* < Video capability set.TD_TRUE: This display sync is supported.
                                                TD_FALSE: This display format is not supported. */
    OT_MAPI_AUDIO_SampleRate supportSampleRate[OT_MAPI_AO_MAX_SUPPORT_SAMPLERATE_NUM]; /* <Audio sample rate */
    TD_BOOL supportHdmi_2_0; /* < Whether to support HDMI2.0. */
} OT_MAPI_HDMI_SinkCapability;

typedef struct {
    TD_BOOL enableHdmi;       /* < Whether to forcibly output the video over the HDMI.  */
    TD_BOOL enableVideo;      /* < Whether to output video.The value must be TD_TRUE.
                                    If the value is TD_FALSE, the HDMI is forcibly set to TD_TRUE. */
    OT_MAPI_DISP_IntfSync hdmiSync; /* < Video norm. This value of the video norm
                                    must be consistent with the norm of the video output. */
    TD_BOOL enableAudio;      /* < Whether to enable the audio. */
    OT_MAPI_AUDIO_SampleRate
        sampleRate;          /* < Audio sampling rate. This parameter needs to be consistent with that of the AO. */
    TD_U32 pixClk;          /* < Pixclk of enVideoFmt(unit is kHz).(This param is valid only when
                                    enVideoFmt is HDMI_VIDEO_FMT_VESA_CUSTOMER_DEFINE) */
} OT_MAPI_HDMI_Attr;

/** @} */ /** <!-- ==== HDMI End ==== */
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_HDMI_DEFINE_H__ */
