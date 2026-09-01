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

#ifndef OT_DCF_SCANNER_H
#define OT_DCF_SCANNER_H

#include "ss_dcf_dbops.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

typedef enum {
    OT_DCF_SCAN_STATE_LAST_DIR_DONE = 0x01,
    OT_DCF_SCAN_STATE_FIRST_DIR_DONE = 0x02,
    OT_DCF_SCAN_STATE_ALL_DIR_DONE = 0x03,
    OT_DCF_SCAN_STATE_FAILURE = 0x04,
    OT_DCF_SCAN_STATE_BUTT
} OtDcfScanState;

/**
*  Description  DCF scan event callback, scanErrCode is error code of scan failure,
*  and only valid when state is OT_DCF_SCAN_STATE_FAILURE
*/
typedef TD_VOID (*OtDcfOnScanEvent)(DcfIndex dcfIdx, OtDcfScanState state,
    TD_S32 scanErrCode);

/**
*  Description  DCF scaner, every error code returned form these func must has been defined in ss_dcf.h
*/
typedef struct {
    /**
      *   Description  scan DCF image root directory, and add DCF directory to the database specified with dcfIdx.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] doDbEvent : TD_BOOL: wheather to execute database event callback
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*scanImageRoot)(DcfIndex dcfIdx, TD_BOOL doDbEvent);

    /**
      *   Description  scan DCF directory, and add DCF file to the database specified with dcfIdx.
      *   @param[in] dcfIdx : DcfIndex: DCF instance index
      *   @param[in] dnum : TD_U16: DCF directory number
      *   @param[in] cpuRate : TD_U8: CPU utilization rate of scanning DCF directoy
      *   @param[in] buildDbTbl : TD_BOOL: wheather to build datbase table to store files in the scanning directory
      *   @param[in] doDbEvent : TD_BOOL: wheather to execute database event callback
      *   @retval  on success, 0 is returned. On error, error code returned.
      */
    TD_S32 (*scanDcfDir)(DcfIndex dcfIdx, TD_U16 dnum, TD_U8 cpuRate, TD_BOOL buildDbTbl,
        TD_BOOL doDbEvent);
} OtDcfScanner;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* OT_DCF_SCANNER_H */
