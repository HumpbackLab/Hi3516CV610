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

#ifndef OT_CYCLE_H
#define OT_CYCLE_H

#include "ot_mw_type.h"
#include "ss_flash.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/* Init Information */
typedef struct {
    OT_FLASH_Type flashType;
} OT_CYCLE_InitCfg;

/* Open Information */
typedef struct {
    TD_U32 cycleFlashSize; /* Flash partition size */
    TD_CHAR *partition;       /* Flash partition name */
    TD_CHAR *partitionBackup; /* Flash partition name */
    TD_U32 compress; /* [0,1] */
    TD_U32 alignSize; /*  >=16, power of 2; SET to flash page size if NAND */
} OT_CYCLE_FlashCfg;

/*
 * @brief    init ot_cycle. It must be call first.
 * @param[in] cfg:pointer of init cfg.
 * @return 0 success,non-zero error code.
 * @exception    None
 * @author    MobileCam Reference Develop Team
 * @date      2017/12/28
 */
TD_S32 SS_CYCLE_Init(const OT_CYCLE_InitCfg *cfg);

/*
 * @brief    deinit ot_cycle.
 * @return 0 success,non-zero error code.
 * @exception    None
 * @author    MobileCam Reference Develop Team
 * @date      2017/12/28
 */
TD_S32 SS_CYCLE_Deinit(TD_VOID);

/*
 * @brief    start ot_cycle. It must be opened first and only once
 * @param[out] handle:ss_cycle.handle.non-zero value if successful, 0 value otherwise .
 * @param[in] cfg:pointer of OT_CYCLE_FlashCfg.
 * @return 0 success,non-zero error code.
 * @exception    None
 * @author    MobileCam Reference Develop Team
 * @date      2017/12/28
 */
TD_S32 SS_CYCLE_Open(TD_HANDLE *handle, const OT_CYCLE_FlashCfg *cfg);

/*
 * @brief    close ot_cycle.
 * @param[in] handle:ss_cycle.handle.
 * @return 0 success,non-zero error code.
 * @exception    None
 * @author    MobileCam Reference Develop Team
 * @date      2017/12/28
 */
TD_S32 SS_CYCLE_Close(TD_HANDLE handle);

/*
 * @brief    write ot_cycle.
 * @param[in] handle:ss_cycle.handle.
 * @param[in] data:pointer of item data.
 * @param[in] len:len of item data.
 * @return 0 success,non-zero error code.
 * @exception    None
 * @author    MobileCam Reference Develop Team
 * @date      2017/12/28
 */
TD_S32 SS_CYCLE_Write(TD_HANDLE handle, const TD_U8 *data, TD_U32 len);

/*
 * @brief    read ot_cycle.
 * @param[in] handle:ss_cycle.handle.
 * @param[in] data:pointer of item data.
 * @param[in] len:len of item data.
 * @return 0 success,non-zero error code.
 * @exception    None
 * @author    MobileCam Reference Develop Team
 * @date      2017/12/28
 */
TD_S32 SS_CYCLE_Read(TD_HANDLE handle, TD_U8 *data, TD_U32 len);

/*
 * @brief    clear all data in partition.
 * @param[in] handle:ss_cycle.handle.
 * @return 0 success,non-zero error code.
 * @exception    None
 * @author    MobileCam Reference Develop Team
 * @date      2017/12/28
 */
TD_S32 SS_CYCLE_Clear(TD_HANDLE handle);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* OT_CYCLE_H */
