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

#ifndef OT_CYCLE_CONVERT_H
#define OT_CYCLE_CONVERT_H
#include "ot_mw_type.h"
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */
/* data Information */
typedef struct {
    TD_U8 *data;
    TD_U32 dataLen;
} OT_CYCLE_DataCfg;

/* data Information */
typedef struct {
    OT_CYCLE_DataCfg inData;  /* Raw data */
    OT_CYCLE_DataCfg outData; /* target data */
    TD_U32 pageSize;          /* flash page size */
    TD_U32 compress;          /* [0,1] */
} OT_CYCLE_ConvertCfg;

/*
 * @brief    convert initialization data readable data.
 * @param[in] converCfg:configuration parameter .
 * if pageSize > 16, Target data is at least 4*pageSize bytes longer than raw data.
 * otherwise, Target data is at least 64 bytes longer than raw data.
 * if compress, raw data must be greater than 128 bytes .
 * @return 0 success,non-zero error code.
 * @exception    None
 * @author    IP Camera Reference Develop Team
 * @date      2019/11/11
 */
TD_S32 SS_CYCLE_ConvertDefData(OT_CYCLE_ConvertCfg *converCfg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* OT_CYCLE_CONVERT_H */
