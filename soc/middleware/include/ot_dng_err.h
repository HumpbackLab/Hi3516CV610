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

#ifndef OT_DNG_ERR_H
#define OT_DNG_ERR_H

#include "ot_error_def.h"
#include "ot_defs.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

typedef enum OT_APP_DNGMUXER_ERR_CODE_E {
    /* general error code */

    OT_APP_DNG_ERR_HANDLE_INVALID = 0x40, /** <dng handle invalid */
    OT_APP_DNG_ERR_INVALID_ARG = 0x41,    /** <param is null or invalid */
    OT_APP_DNG_ERR_MALLOC_FAIL = 0x42,    /** <malloc memory fail */
    OT_APP_DNG_ERR_CREATE_MUXER = 0x43,   /** <create dngmuxer fail */
    OT_APP_DNG_ERR_DESTORY_MUXER = 0x44,  /** <destory dngmuxer  fail */
    OT_APP_DNG_ERR_WRITE = 0x45,          /** <write fail */
    OT_APP_DNG_ERR_READ = 0x46,           /** <read  fail */
    OT_APP_DNG_ERR_CREATE_AGAIN = 0x47,   /** <create error */
    OT_APP_DNG_ERR_NOT_CREATE = 0x48,     /** <not create error */
    OT_APP_DNG_ERR_ADD_IFD = 0x49,        /** <add ifd fail */
    OT_APP_DNG_ERR_GET_INFO = 0x50,       /** <get info fail */
    OT_APP_DNG_ERR_GET_IMAGE = 0X51,
    OT_APP_DNG_ERR_CREATE_DEMUXER = 0x52,  /** <create  dng demuxer fail */
    OT_APP_DNG_ERR_DESTORY_DEMUXER = 0x53, /** <destory dng demuxer fail */
    OT_APP_DNG_ERR_REACH_MAX = 0x54,       /** <reach instance max */
    OT_APP_DNG_BUTT = 0xFF
} OT_APP_DNGMUXER_ERR_CODE_E;

/* general error code */
#define OT_ERR_DNG_NULL_PTR        OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, APP_ERR_NULL_PTR)
#define OT_ERR_DNG_HANDLE_INVALID  OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_HANDLE_INVALID)
#define OT_ERR_DNG_INVALIDARG      OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_INVALID_ARG)
#define OT_ERR_DNG_MALLOC          OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_MALLOC_FAIL)
#define OT_ERR_DNG_CREATE_MUXER    OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_CREATE_MUXER)
#define OT_ERR_DNG_DESTROY_MUXER   OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_DESTORY_MUXER)
#define OT_ERR_DNG_WRITE           OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_WRITE)
#define OT_ERR_DNG_READ            OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_READ)
#define OT_ERR_DNG_CREATE_AGAIN    OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_CREATE_AGAIN)
#define OT_ERR_DNG_NOT_CREATE      OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_NOT_CREATE)
#define OT_ERR_DNG_ADD_IFD         OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_ADD_IFD)
#define OT_ERR_DNG_GET_INFO        OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_GET_INFO)
#define OT_ERR_DNG_GET_IMAGE       OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_GET_IMAGE)
#define OT_ERR_DNG_CREATE_DEMUXER  OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_CREATE_DEMUXER)
#define OT_ERR_DNG_DESTROY_DEMUXER OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_DESTORY_DEMUXER)
#define OT_ERR_DNG_REACH_MAX       OT_APP_DEF_ERR(OT_APPID_DNG, APP_ERR_LEVEL_ERROR, OT_APP_DNG_ERR_REACH_MAX)

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif
