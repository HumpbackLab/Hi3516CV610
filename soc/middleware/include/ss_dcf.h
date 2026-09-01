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

#ifndef OT_DCF_H
#define OT_DCF_H
#include "ot_error_def.h"
#include "ot_defs.h"
#include "ss_dcf_scanner.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

typedef enum {
    APP_DCF_ERR_NULL_PTR = 0x40,
    APP_DCF_ERR_ILLEGAL_PARAM = 0x41,
    APP_DCF_ERR_NOT_ENOUGH_SIZE = 0x42,
    APP_DCF_ERR_NOT_ENOUGH_MEMORY = 0x43,
    APP_DCF_ERR_SYSTEM_CALL_FAILURE = 0x44,

    APP_DCF_ERR_REINIT = 0x51,
    APP_DCF_ERR_NOT_INIT = 0x52,
    APP_DCF_ERR_INVALID_INDEX = 0x53,
    APP_DCF_ERR_NOT_ENOUGH_INDEX = 0x54,
    APP_DCF_ERR_INSTANCE_NOT_DESTROY = 0x55,
    APP_DCF_ERR_SCAN_THREAD_CREATE_FAILURE = 0x56,
    APP_DCF_ERR_LAST_DIR_NOT_SCANDONE = 0x57,
    APP_DCF_ERR_FIRST_DIR_NOT_SCANDONE = 0x58,
    APP_DCF_ERR_SCAN_FAILURE = 0x59,

    APP_DCF_ERR_ROOT_ENOTDIR = 0x60,
    APP_DCF_ERR_ROOT_ENOENT = 0x61,
    APP_DCF_ERR_ROOT_ALREADY_OCCUPIED = 0x62,
    APP_DCF_ERR_IMAGEROOT_ENOTDIR = 0x63,
    APP_DCF_ERR_IMAGEROOT_ENOENT = 0x64,

    APP_DCF_ERR_INVALID_DNUM = 0x70,
    APP_DCF_ERR_INVALID_DIRPATH = 0x71,
    APP_DCF_ERR_NO_DIR = 0x72,
    APP_DCF_ERR_DIR_NO_NEXT = 0x73,
    APP_DCF_ERR_DIR_NO_PREV = 0x74,
    APP_DCF_ERR_DIR_ALREADY_EXIST = 0x75,
    APP_DCF_ERR_DIR_NOT_EXIST = 0x76,
    APP_DCF_ERR_DIR_EMPTY = 0x77,
    APP_DCF_ERR_NOT_ENOUGH_DIR = 0x78,
    APP_DCF_ERR_DIR_ENOTDIR = 0x79,
    APP_DCF_ERR_DIR_ENOENT = 0x7a,

    APP_DCF_ERR_NO_OBJ = 0x80,
    APP_DCF_ERR_OBJ_NO_NEXT = 0x81,
    APP_DCF_ERR_OBJ_NO_PREV = 0x82,
    APP_DCF_ERR_OBJ_ALREADY_EXIST = 0x83,
    APP_DCF_ERR_OBJ_NOT_EXIST = 0x84,
    APP_DCF_ERR_OBJ_TYPE_NOT_EXIST = 0x85,
    APP_DCF_ERR_BUSY_OBJ = 0x86,

    APP_DCF_ERR_INVALID_FNUM = 0x90,
    APP_DCF_ERR_INVALID_FILEPATH = 0x91,
    APP_DCF_ERR_INVALID_FILE_PATH_ATTR = 0x93,
    APP_DCF_ERR_FILE_NOT_EXIST = 0x94,
    APP_DCF_ERR_FILE_ALREADY_EXIST = 0x95,

    APP_DCF_ERR_BUTT = 0xFF
} OTAppDcfErrCode;

#define OT_ERR_DCF_NULL_PTR            OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_NULL_PTR)
#define OT_ERR_DCF_ILLEGAL_PARAM       OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_ILLEGAL_PARAM)
#define OT_ERR_DCF_NOT_ENOUGH_SIZE     OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_NOT_ENOUGH_SIZE)
#define OT_ERR_DCF_NOT_ENOUGH_MEMORY   OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_NOT_ENOUGH_MEMORY)
#define OT_ERR_DCF_SYSTEM_CALL_FAILURE \
    OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_SYSTEM_CALL_FAILURE)

#define OT_ERR_DCF_REINIT            OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_REINIT)
#define OT_ERR_DCF_NOT_INIT          OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_NOT_INIT)
#define OT_ERR_DCF_INVALID_INDEX     OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_INVALID_INDEX)
#define OT_ERR_DCF_NOT_ENOUGH_INDEX  OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_NOT_ENOUGH_INDEX)
#define OT_ERR_DCF_INSTANCE_NOT_DESTROY \
    OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_INSTANCE_NOT_DESTROY)
#define OT_ERR_DCF_SCAN_THREAD_CREATE_FAILURE \
    OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_SCAN_THREAD_CREATE_FAILURE)
#define OT_ERR_DCF_LAST_DIR_NOT_SCANDONE \
    OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_LAST_DIR_NOT_SCANDONE)
#define OT_ERR_DCF_FIRST_DIR_NOT_SCANDONE \
    OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_FIRST_DIR_NOT_SCANDONE)
#define OT_ERR_DCF_SCAN_FAILURE OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_SCAN_FAILURE)

#define OT_ERR_DCF_ROOT_ENOTDIR OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_ROOT_ENOTDIR)
#define OT_ERR_DCF_ROOT_ENOENT  OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_ROOT_ENOENT)
#define OT_ERR_DCF_ROOT_ALREADY_OCCUPIED \
    OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_ROOT_ALREADY_OCCUPIED)
#define OT_ERR_DCF_IMAGEROOT_ENOTDIR OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_IMAGEROOT_ENOTDIR)
#define OT_ERR_DCF_IMAGEROOT_ENOENT  OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_IMAGEROOT_ENOENT)

#define OT_ERR_DCF_INVALID_DNUM      OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_INVALID_DNUM)
#define OT_ERR_DCF_INVALID_DIRPATH   OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_INVALID_DIRPATH)
#define OT_ERR_DCF_NO_DIR            OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_NO_DIR)
#define OT_ERR_DCF_DIR_NO_NEXT       OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_DIR_NO_NEXT)
#define OT_ERR_DCF_DIR_NO_PREV       OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_DIR_NO_PREV)
#define OT_ERR_DCF_DIR_ALREADY_EXIST OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_DIR_ALREADY_EXIST)
#define OT_ERR_DCF_DIR_NOT_EXIST     OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_DIR_NOT_EXIST)
#define OT_ERR_DCF_DIR_EMPTY         OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_DIR_EMPTY)
#define OT_ERR_DCF_NOT_ENOUGH_DIR    OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_NOT_ENOUGH_DIR)
#define OT_ERR_DCF_DIR_ENOTDIR       OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_DIR_ENOTDIR)
#define OT_ERR_DCF_DIR_ENOENT        OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_DIR_ENOENT)

#define OT_ERR_DCF_NO_OBJ             OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_NO_OBJ)
#define OT_ERR_DCF_OBJ_NO_NEXT        OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_OBJ_NO_NEXT)
#define OT_ERR_DCF_OBJ_NO_PREV        OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_OBJ_NO_PREV)
#define OT_ERR_DCF_OBJ_ALREADY_EXIST  OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_OBJ_ALREADY_EXIST)
#define OT_ERR_DCF_OBJ_NOT_EXIST      OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_OBJ_NOT_EXIST)
#define OT_ERR_DCF_OBJ_TYPE_NOT_EXIST OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_OBJ_TYPE_NOT_EXIST)
#define OT_ERR_DCF_BUSY_OBJ           OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_BUSY_OBJ)

#define OT_ERR_DCF_INVALID_FNUM       OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_INVALID_FNUM)
#define OT_ERR_DCF_INVALID_FILEPATH   OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_INVALID_FILEPATH)
#define OT_ERR_DCF_INVALID_FILE_PATH_ATTR \
    OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_INVALID_FILE_PATH_ATTR)
#define OT_ERR_DCF_FILE_NOT_EXIST     OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_FILE_NOT_EXIST)
#define OT_ERR_DCF_FILE_ALREADY_EXIST OT_APP_DEF_ERR(OT_APPID_DCF, APP_ERR_LEVEL_ERROR, APP_DCF_ERR_FILE_ALREADY_EXIST)

#define OT_DCF_MAX_INSTANCE 4

typedef struct {
    OtDcfNameRule nameRule;
    OtDcfDbOps dbOps;
    OtDcfScanner scanner;
} OtDcfCfg;

/**
*   Description  init DCF module.
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_Init(TD_VOID);

/**
*   Description  deinit DCF module.
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_DeInit(TD_VOID);

/**
*   Description  create a DCF instance. 4 DCF instances are supported.
*   @param[in] dcfCfg : OtDcfCfg*: DCF instance configure
*   @param[in] dbEventCb : SsDcfDbEventCallback*: DB event callback set
*   @param[in] onScanEvent : SsDcfOnScanEvent: scan event callback func
*   @param[out] outDcf : DcfIndex*: DCF instance index
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_Create(const OtDcfCfg *dcfCfg, const OtDcfDbEventCallback *dbEventCb,
                     const OtDcfOnScanEvent onScanEvent, DcfIndex *outDcf);

/**
*   Description  destroy a DCF instance.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_Destroy(DcfIndex dcfIdx);

/**
*   Description  trigger thread of scanning file in a DCF instance.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_Scan(DcfIndex dcfIdx);

/**
*   Description  get scan state.
*   @param[in] dcfIdx : DcfIndex:  DCF instance index
*   @param[out] state : OtDcfScanState*: scan state
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetScanState(DcfIndex dcfIdx, OtDcfScanState *state);

/**
*   Description  get DCF image root directory.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[out] imageRoot : TD_CHAR*: DCF image root directory path
*   @param[in] bufSize : TD_U32: buffer size of imageRoot
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetImageRoot(DcfIndex dcfIdx, TD_CHAR *imageRoot, TD_U32 bufSize);

/**
*   Description  add DCF directory.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[in] dirPath : TD_CHAR*: DCF directory path
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_AddDir(DcfIndex dcfIdx, const TD_CHAR *dirPath);

/**
*   Description  delete DCF directory from a DCF instance.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[in] dirPath : TD_CHAR*: DCF directory path
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_DelDir(DcfIndex dcfIdx, const TD_CHAR *dirPath);

/**
*   Description  get first DCF directory number.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[out] dnum : TD_U16*: DCF directory number
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetFirstDnum(DcfIndex dcfIdx, TD_U16 *outDnum);

/**
*   Description  get last DCF directory number.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[out] dnum : TD_U16*: DCF directory number
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetLastDnum(DcfIndex dcfIdx, TD_U16 *outDnum);

/**
*   Description  get next DCF directory number from the current DCF directory(No Cycle).
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[out] dnum : TD_U16*: DCF directory number
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetNextDnum(DcfIndex dcfIdx, TD_U16 *outDnum);

/**
*   Description  get prev DCF directory number from the current DCF directory(No Cycle).
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[out] dnum : TD_U16*: DCF directory number
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetPrevDnum(DcfIndex dcfIdx, TD_U16 *outDnum);

/**
*   Description  check if DCF directory exists .
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[in] dnum : TD_U16: DCF directory number
*   @param[out] isExist : TD_BOOL*: if DCF directory exists, on exists, TD_TRUE. on not exists, TD_FALSE
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_IsDirExist(DcfIndex dcfIdx, TD_U16 dnum, TD_BOOL *isExist);

/**
*   Description  check if DCF directory empty .
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[in] dnum : TD_U16: DCF directory number
*   @param[out] isEmpty : TD_BOOL*: if DCF directory empty, empty, TD_TRUE. not empty, TD_FALSE
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_IsDirEmpty(DcfIndex dcfIdx, TD_U16 dnum, TD_BOOL *isEmpty);

/**
*   Description  generate DCF directory path.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[in] dnum : TD_U16: DCF directory number
*   @param[out] dirPathBuf : TD_CHAR*: buffer to store DCF directory path
*   @param[in] bufSize : TD_U32: buffer size of dirPathBuf
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GenerateDirPath(DcfIndex dcfIdx, TD_U16 dnum, TD_CHAR *dirPathBuf, TD_U32 bufSize);

/**
*   Description  generate DCF file path.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[in] attr : OtDcfFilePathAttr*: DCF file path attribute
*   @param[out] filePathBuf : TD_CHAR*: buffer to store DCF file path
*   @param[in] bufSize : TD_U32: buffer size of filePathBuf
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GenerateFilePath(DcfIndex dcfIdx, const OtDcfFilePathAttr *attr,
    TD_CHAR *filePathBuf, TD_U32 bufSize);

/**
*   Description add DCF file.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[in] filePath : TD_CHAR*: DCF file path
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_AddFile(DcfIndex dcfIdx, const TD_CHAR *filePath);

/**
*   Description delete DCF file from a DCF instance.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[in] filePath : TD_CHAR*: DCF file path
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_DelFile(DcfIndex dcfIdx, const TD_CHAR *filePath);

/**
*   Description get first DCF object ID.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[out] objId : OtDcfObjId*: DCF object ID
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetFirstId(DcfIndex dcfIdx, OtDcfObjId *objId);

/**
*   Description get last DCF object ID.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[out] objId : OtDcfObjId*: DCF object ID
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetLastId(DcfIndex dcfIdx, OtDcfObjId *objId);

/**
*   Description get next DCF object ID from current DCF object ID.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[out] objId : OtDcfObjId*: DCF object ID
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetNextId(DcfIndex dcfIdx, OtDcfObjId *objId);

/**
*   Description get prev DCF object ID from current DCF object ID.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[out] objId : OtDcfObjId*: DCF object ID
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetPrevId(DcfIndex dcfIdx, OtDcfObjId *objId);

/**
*   Description set current DCF object ID.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[in] objId : OtDcfObjId*: DCF object ID
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_SetCurId(DcfIndex dcfIdx, const OtDcfObjId *objId);

/**
*   Description get current DCF object ID.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[out] objId : OtDcfObjId*: DCF object ID
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetCurId(DcfIndex dcfIdx, OtDcfObjId *objId);

/**
*   Description get DCF object file path list.
*   @param[in] dcfIdx : DcfIndex: DCF instance index
*   @param[in] objId : OtDcfObjId*: DCF object ID
*   @param[out] fileList : OtDcfFileList*: buffer to store file path list
*   @retval  on success, 0 is returned. On error, error code returned.
*/
TD_S32 SS_DCF_GetObjFileList(DcfIndex dcfIdx, const OtDcfObjId *objId, OtDcfFileList *fileList);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* OT_DCF_H */
