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

#ifndef OT_DCF_NAMERULE_H
#define OT_DCF_NAMERULE_H

#include "ot_mw_type.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#define OT_DCF_MAX_FILE_PATH_LENGTH  256
#define OT_DCF_DIR_FREE_CHAR_LENGTH  6
#define OT_DCF_FILE_FREE_CHAR_LENGTH 5
#define OT_DCF_FNUM_LENGTH           5
#define OT_DCF_FILE_EXTENSION_LENGTH 4
#define OT_DCF_MAX_DNUM              999
#define OT_DCF_MIN_DNUM              100

typedef TD_U8 DcfIndex;

/**
* brief this struct is used to identify the unique object in DCF image root directory.
*/
typedef struct {
    // identify the unique directory,such as the Dnum of "100HSCAM" is 100,
    // dnum should be in [100,999] and not be duplicated
    TD_U16 dnum;
    // identify the unique object in one directory specified with a Dnum,
    // such as the Fnum of object(NORM0001.MP4/NORM0001.LRV/NORM0001.THM)is 1
    TD_U16 fnum;
} OtDcfObjId;

typedef struct {
    TD_U8 fileCnt;
    TD_CHAR (*filePath)[OT_DCF_MAX_FILE_PATH_LENGTH];
} OtDcfFileList;

typedef struct {
    TD_U16 dnum;
    TD_U16 fnum;
    TD_BOOL isMain;  // idenfify if the file is main file in DCF object
    TD_CHAR freeChar[OT_DCF_FILE_FREE_CHAR_LENGTH];
    TD_CHAR extension[OT_DCF_FILE_EXTENSION_LENGTH];
} OtDcfFilePathAttr;

/**
*  Description  DCF name rule, every error code returned form these func must has been defined in ss_dcf.h
*/
typedef struct {
    /**
      *   Description  create name rule, every DCF instance has a independent set of name rule.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index, the index also identify the unique name rule
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*create)(DcfIndex dcfIdx);

    /**
      *   Description  destroy name rule.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @retval  no retval.
      */
    TD_VOID (*destroy)(DcfIndex dcfIdx);

    /**
      *   Description  get DCF image root directory.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[out] imageRoot : TD_CHAR*: buffer to store DCF image root directory path
      *   @param[in] bufSize : TD_U32: buffer size of imageRoot
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getImageRoot)(DcfIndex dcfIdx, TD_CHAR *imageRoot, TD_U32 bufSize);

    /**
      *   Description  check if the directory number is conform to the name rule.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @retval  on valid, TD_TRUE is returned. On invalid, TD_FALSE returned.
      */
    TD_BOOL (*isValidDnum)(DcfIndex dcfIdx, TD_U16 dnum);

    /**
      *   Description  parase DCF directory path.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dirPath : TD_CHAR*: DCF directory path
      *   @param[out] dnum : TD_U16*: DCF directory number
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*parseDirPath)(DcfIndex dcfIdx, const TD_CHAR *dirPath, TD_U16 *outDnum);

    /**
      *   Description  get DCF directory path specified with a unique directory number.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @param[out] dirPath : TD_CHAR*: buffer to store DCF directory path
      *   @param[in] bufSize : TD_U32: buffer size of dirPath
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getDirPath)(DcfIndex dcfIdx, TD_U16 dnum, TD_CHAR *dirPath, TD_U32 bufSize);

    /**
      *   Description  check if the file number is conform to the name rule.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] fnum : TD_U16: DCF file number
      *   @retval  on valid, TD_TRUE is returned. On invalid, TD_FALSE returned.
      */
    TD_BOOL (*isValidFnum)(DcfIndex dcfIdx, TD_U16 fnum);

    /**
      *   Description  parase DCF file path.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] filePath : TD_CHAR*: DCF file path
      *   @param[out] attr : OtDcfFilePathAttr*: DCF file path attribute
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*parseFilePath)(DcfIndex dcfIdx, const TD_CHAR *filePath, OtDcfFilePathAttr *attr);

    /**
      *   Description  get DCF file path.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] attr : OtDcfFilePathAttr*: DCF file path attribute
      *   @param[out] filePath : TD_CHAR*: buffer to store DCF file path
      *   @param[in] bufSize : TD_U32: buffer size of filePath
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getFilePath)(DcfIndex dcfIdx, const OtDcfFilePathAttr *attr, TD_CHAR *filePath, TD_U32 bufSize);
} OtDcfNameRule;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* OT_DCF_NAMERULE_H */
