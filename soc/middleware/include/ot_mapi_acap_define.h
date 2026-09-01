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

#ifndef __OT_MAPI_ACAP_DEFINE_H__
#define __OT_MAPI_ACAP_DEFINE_H__

#include "ot_mapi_audio_adapt_define.h"
#include "ot_mapi_comm_define.h"
#include "ot_mapi_errno.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

/** \addtogroup     ACAP */
/** @{ */ /** <!-- [ACAP] */

/* Error code
    Invalid handle error for acap */
#define OT_MAPI_ACAP_EINVALIDHDL OT_MAPI_DEF_ERR(OT_MAPI_MOD_ACAP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_INVALID_DEVID)
/** Null pointer error for acap */
#define OT_MAPI_ACAP_ENULLPTR    OT_MAPI_DEF_ERR(OT_MAPI_MOD_ACAP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NULL_PTR)
/** media sys not inited error for acap */
#define OT_MAPI_ACAP_ENOINITED   OT_MAPI_DEF_ERR(OT_MAPI_MOD_ACAP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_SYS_NOTREADY)
/** current state error for acap */
#define OT_MAPI_ACAP_ESTATEERR   OT_MAPI_DEF_ERR(OT_MAPI_MOD_ACAP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_PERM)
/** illegal parameter error for acap */
#define OT_MAPI_ACAP_EILLPARAM   OT_MAPI_DEF_ERR(OT_MAPI_MOD_ACAP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_ILLEGAL_PARAM)
/** invalid fd error for acap */
#define OT_MAPI_ACAP_EINVALIDFD  OT_MAPI_DEF_ERR(OT_MAPI_MOD_ACAP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_UNEXIST)
/** operate failed  for acap */
#define OT_MAPI_ACAP_EOPERATE    OT_MAPI_DEF_ERR(OT_MAPI_MOD_ACAP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_OPERATE_FAIL)
/* stop not all */
#define OT_MAPI_ACAP_ENOTALL     OT_MAPI_DEF_ERR(OT_MAPI_MOD_ACAP, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_ALL)

/* Structure */
/** Acap init attr */
typedef struct {
    OT_MAPI_AUDIO_SampleRate sampleRate;    /* Audio sampling rate, in Hz */
    OT_MAPI_AUDIO_BitWidth   bitWidth;      /* Audio bit width */
    OT_MAPI_AUDIO_SoundMode  soundMode;     /* momo or steror */
    OT_MAPI_AUDIO_TrackMode  trackMode;     /* audio track mode */
    OT_MAPI_AIO_WorkMode     workMode;      /* Audio workmode , eg I2S master or slave */
    TD_U32                   ptNumPerFrm;   /* sampling points every frame */
    OT_MAPI_AIO_AcodecMixer  mixerMicMode;  /* mixer mic input mode for acodec */
    OT_MAPI_AUDIO_SampleRate resampleRate;  /* for resampler frame */
    OT_MAPI_AIO_I2sType      i2sType;       /* i2s type */
} OT_MAPI_ACAP_Attr;

/** @} */ /** <!-- ==== ACAP End ==== */

#define OT_MAPI_ACAP_DEV_MAX_NUM 1

#define OT_MAPI_ACAP_MIN_GAIN (-78)
#define OT_MAPI_ACAP_MAX_GAIN 80

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_MAPI_ACAP_H_ */
