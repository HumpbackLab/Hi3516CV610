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

#ifndef OT_DCF_DBOPS_H
#define OT_DCF_DBOPS_H

#include "ss_dcf_namerule.h"
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

typedef enum {
    OT_DCF_DB_DIR_EVENT_ADD = 0x01,
    OT_DCF_DB_DIR_EVENT_DEL = 0x02,
    OT_DCF_DB_DIR_EVENT_BUTT
} OtDcfDbDirEvent;

typedef enum {
    OT_DCF_DB_FILE_EVENT_ADD = 0x01,
    OT_DCF_DB_FILE_EVENT_DEL = 0x02,
    OT_DCF_DB_FILE_EVENT_BUTT
} OtDcfDbFileEvent;

typedef struct {
    // callback func  to deal with DB directory operation event,such as counting the DCF directory
    TD_VOID (*onDirEvent)(DcfIndex dcfIdx, const TD_CHAR *dirPath, OtDcfDbDirEvent event);
    // callback func  to deal with DB file operation event,such as counting the file of different types
    TD_VOID (*onFileEvent)(DcfIndex dcfIdx, const TD_CHAR *filePath, OtDcfDbFileEvent event);
} OtDcfDbEventCallback;

/**
*  Description  DCF database operation set, every error code returned form these func must has been defined
*  in ss_dcf.h
*/
typedef struct {
    /**
      *   Description  create a database to store DCF directory and file info, every DCF instance
      *   has independent database.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index, the index also identify the unique database
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*create)(DcfIndex dcfIdx);

    /**
      *   Description  destroy a database.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @retval  no retval.
      */
    TD_VOID (*destroy)(DcfIndex dcfIdx);

    /**
      *   Description  add DCF directory to  a database.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @retval  no retval.
      */
    TD_VOID (*addDir)(DcfIndex dcfIdx, TD_U16 dnum);

    /**
      *   Description  delete DCF directory from a database.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @retval  no retval.
      */
    TD_VOID (*delDir)(DcfIndex dcfIdx, TD_U16 dnum);

    /**
      *   Description  release the memory source which used to save file info of a DCF directory,
      *   @but not remove directory or any file in it.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @retval  no retval.
      */
    TD_VOID (*releaseDir)(DcfIndex dcfIdx, TD_U16 dnum);

    /**
      *   Description  get first DCF directory number.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[out] dnum : TD_U16*: DCF directory number
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getFirstDnum)(DcfIndex dcfIdx, TD_U16 *outDnum);

    /**
      *   Description  get last DCF directory number.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[out] dnum : TD_U16*: DCF directory number
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getLastDnum)(DcfIndex dcfIdx, TD_U16 *outDnum);

    /**
      *   Description  get next DCF directory number from the given Dnum.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: the given DCF directory number
      *   @param[out] dnum : TD_U16*: next DCF directory number
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getNextDnum)(DcfIndex dcfIdx, TD_U16 dnum, TD_U16 *outDnum);

    /**
      *   Description  get prev DCF directory number from the given Dnum.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: the given DCF directory number
      *   @param[out] dnum : TD_U16*: prev DCF directory number
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getPrevDnum)(DcfIndex dcfIdx, TD_U16 dnum, TD_U16 *outDnum);

    /**
      *   Description  check if the directory exists.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @retval  on exist, TD_TRUE is returned. On not exist, TD_FALSE returned.
      */
    TD_BOOL (*isDirExist)(DcfIndex dcfIdx, TD_U16 dnum);

    /**
      *   Description  check if the directory is empty.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @retval  on empty, TD_TRUE is returned. On not empty, TD_FALSE returned.
      */
    TD_BOOL (*isDirEmpty)(DcfIndex dcfIdx, TD_U16 dnum);

    /**
      *   Description  add DCF file.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @param[in] fnum : TD_U16: DCF file number
      *   @param[in] fnum : TD_CHAR*: DCF file path
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*addFile)(DcfIndex dcfIdx, TD_U16 dnum, TD_U16 fnum, const TD_CHAR *filePath);

    /**
      *   Description  delete DCF file.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @param[in] fnum : TD_U16: DCF file number
      *   @param[in] fnum : TD_CHAR*: DCF file path
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*delFile)(DcfIndex dcfIdx, TD_U16 dnum, TD_U16 fnum, const TD_CHAR *filePath);

    /**
      *   Description  get first DCF file number in the give directory.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @param[out] outFnum : TD_U16: DCF file number
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getFirstFnum)(DcfIndex dcfIdx, TD_U16 dnum, TD_U16 *outFnum);

    /**
      *   Description  get last DCF file number in the give directory.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @param[out] outFnum : TD_U16: DCF file number
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getLastFnum)(DcfIndex dcfIdx, TD_U16 dnum, TD_U16 *outFnum);

    /**
      *   Description  get next DCF file number from the given file in the given directory.
      *   @The returned file is in the same directory with the given file.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @param[in] fnum : TD_U16: the given DCF file number
      *   @param[out] outFnum : TD_U16: next DCF file number
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getNextFnum)(DcfIndex dcfIdx, TD_U16 dnum, TD_U16 fnum, TD_U16 *outFnum);

    /**
      *   Description  get prev DCF file number from the given file in the given directory.
      *   @The returned file is in the same directory with the given file.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @param[in] fnum : TD_U16: the given DCF file number
      *   @param[out] outFnum : TD_U16: the prev DCF file number
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getPrevFnum)(DcfIndex dcfIdx, TD_U16 dnum, TD_U16 fnum, TD_U16 *outFnum);

    /**
      *   Description  get DCF file list specified with the same file number in the given directory.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @param[in] fnum : TD_U16: the given DCF file number
      *   @param[out] outFileList : OtDcfFileList*: DCF file list
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*getFileList)(DcfIndex dcfIdx, TD_U16 dnum, TD_U16 fnum, OtDcfFileList *outFileList);
} OtDcfDbOps;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* OT_DCF_DBOPS_H */
