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

#ifndef __OT_TS_DEMUXER_H__
#define __OT_TS_DEMUXER_H__

#include "ot_mw_type.h"
#include "ot_error_def.h"
#include "ot_defs.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

#define TSDEMUXER_MAX_FILE_PATH_LEN                    (256) /* file path max */

TD_S32 SS_TS_DemuxerGetTsDuration(const TD_CHAR *filePath, TD_S64 *duration);
TD_S32 SS_TS_DemuxerGetTsThumb(const TD_CHAR *filePath, TD_U8 *data, TD_U32 *dataLen);
TD_S32 SS_TS_Repair(const TD_CHAR *filePath);
TD_S32 SS_TS_Demuxer_Init(const TD_CHAR* path);
TD_S32 SS_TS_Demuxer_Deinit(TD_VOID);

typedef enum {
    OT_APP_TSDEMUXER_ERR_OPENFILE = 0x40, /* open file error */
    OT_APP_TSDEMUXER_ERR_GETINFO = 0x41, /* ts demuxer get info error */
    OT_APP_TSDEMUXER_ERR_SETATTR = 0x42, /* ts demuxer set attr error */
    OT_APP_TSDEMUXER_ERR_PROBE = 0x43, /* ts demuxer probe error */
    OT_APP_TSDEMUXER_ERR_CLOSEFILE = 0x44, /* ts demuxer close file error */
    OT_APP_TSDEMUXER_ERR_FREEPACKAGE = 0x45, /* ts demuxer free package error */
    OT_APP_TSDEMUXER_ERR_INVALIDARG = 0x46, /* ts demuxer invalid arg error */
    OT_APP_TSDEMUXER_ERR_NOTINIT = 0x47, /* ts demuxer not init error */

    OT_APP_TSDEMUXER_ERR_BUTT = 0xFF
} OT_APP_TSDEMUXER_ERR_CODE_E;

#define OT_ERR_TSDEMUXER_NULL_PTR OT_APP_DEF_ERR(OT_APPID_TSDEMUXER, APP_ERR_LEVEL_ERROR, APP_ERR_NULL_PTR)
#define OT_ERR_TSDEMUXER_OPENFILE OT_APP_DEF_ERR(OT_APPID_TSDEMUXER, APP_ERR_LEVEL_ERROR, OT_APP_TSDEMUXER_ERR_OPENFILE)
#define OT_ERR_TSDEMUXER_GETINFO OT_APP_DEF_ERR(OT_APPID_TSDEMUXER, APP_ERR_LEVEL_ERROR, OT_APP_TSDEMUXER_ERR_GETINFO)
#define OT_ERR_TSDEMUXER_SETATTR OT_APP_DEF_ERR(OT_APPID_TSDEMUXER, APP_ERR_LEVEL_ERROR, OT_APP_TSDEMUXER_ERR_SETATTR)
#define OT_ERR_TSDEMUXER_PROBE OT_APP_DEF_ERR(OT_APPID_TSDEMUXER, APP_ERR_LEVEL_ERROR, OT_APP_TSDEMUXER_ERR_PROBE)
#define OT_ERR_TSDEMUXER_CLOSEFILE \
    OT_APP_DEF_ERR(OT_APPID_TSDEMUXER, APP_ERR_LEVEL_ERROR, OT_APP_TSDEMUXER_ERR_CLOSEFILE)
#define OT_ERR_TSDEMUXER_FREEPACKAGE \
    OT_APP_DEF_ERR(OT_APPID_TSDEMUXER, APP_ERR_LEVEL_ERROR, OT_APP_TSDEMUXER_ERR_FREEPACKAGE)
#define OT_ERR_TSDEMUXER_INVALIDARG \
    OT_APP_DEF_ERR(OT_APPID_TSDEMUXER, APP_ERR_LEVEL_ERROR, OT_APP_TSDEMUXER_ERR_INVALIDARG)
#define OT_ERR_TSDEMUXER_NOTINIT OT_APP_DEF_ERR(OT_APPID_TSDEMUXER, APP_ERR_LEVEL_ERROR, OT_APP_TSDEMUXER_ERR_NOTINIT)

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* __OT_TS_DEMUXER_H__ */
