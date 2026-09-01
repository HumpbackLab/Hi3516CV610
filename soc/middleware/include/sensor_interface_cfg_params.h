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

#ifndef __SENSOR_INTERFACE_CFG_PARAMS_H__
#define __SENSOR_INTERFACE_CFG_PARAMS_H__

#include "ot_mipi_rx.h"
#include "ot_mw_type.h"
#include "ot_list.h"
#include "ot_common_vi.h"
#include "ot_common_isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#define MODULE_NAME_SENSOR_ADAPTER      "SENSOR_ADAPTER"

#define OT_MAPI_SENSOR_MAX_MODE_NUM (8)

/* sensor info */
#define UNUSED 0

typedef struct {
    TD_U32 width;
    TD_U32 height;
} OT_MAPI_SENSOR_Size;

typedef struct {
    img_rect_t imgRect;   /* it is related to mipi image_rect */
    OT_MAPI_SENSOR_Size snsSize; /* it is related to sensor SIZE_S */
    union {
        mipi_dev_attr_t mipiAttr;
        lvds_dev_attr_t lvdsAttr;
    };
} OT_MAPI_SENSOR_MipiIntf;

typedef struct {
    lane_divide_mode_t laneIdMode;
    sns_clk_source_t snsClkSource[LANE_DIVIDE_MODE_BUTT][MIPI_RX_MAX_DEV_NUM];
    sns_rst_source_t snsRstSource[LANE_DIVIDE_MODE_BUTT][MIPI_RX_MAX_DEV_NUM];
    TD_S32 busId[LANE_DIVIDE_MODE_BUTT][MIPI_RX_MAX_DEV_NUM];
} OT_MAPI_SENSOR_CommCfg;

typedef enum {
    OT_SENSOR_COMMBUS_TYPE_I2C = 0,
    OT_SENSOR_COMMBUS_TYPE_SPI,
    OT_SENSOR_COMMBUS_TYPE_BUTT
} OT_MAPI_SENSOR_CommBusType;

typedef struct {
    ot_isp_bayer_format bayerFormat;
    OT_MAPI_SENSOR_CommBusType sensorCommBusType;
} OT_MAPI_SENSOR_InputAttr;

typedef struct {
    combo_dev_t devno;
    TD_U32 num;
    TD_U32 extDataBitWidth[MAX_EXT_DATA_TYPE_NUM];
    TD_U32 extDataType[MAX_EXT_DATA_TYPE_NUM];
} OT_MAPI_SENSOR_ExtData;

/* redefine a struct for the need of getSensorAllModes. */
typedef struct {
    TD_S32 width;  /* it is related to mipi width */
    TD_S32 height; /* it is related to mipi height */
    ot_wdr_mode wdrMode;
    TD_U32 snsMode;
    TD_FLOAT snsMaxFrameRate;
    OT_MAPI_SENSOR_ExtData *mipiExtData;
} OT_MAPI_SENSOR_Mode;

typedef struct {
    TD_S32 sensorType;
    TD_S32 sensorModeCnt;
    const OT_MAPI_SENSOR_Mode *sensorMode;
} OT_MAPI_SENSOR_DescribeInfo;

typedef struct {
    TD_S32 sensorModeCnt;
    const OT_MAPI_SENSOR_Mode *sensorMode;
    const OT_MAPI_SENSOR_MipiIntf *mipiIntf;
} OT_MAPI_SENSOR_ModeInfo;

/* sensor interface description */
typedef struct {
    void *sensorObj;
    TD_S32 sensorType;
    input_mode_t inputMode;
    mipi_data_rate_t dataRate;
    unsigned char sensorI2cAddr;
    OT_MAPI_SENSOR_InputAttr sensorInputAttr;
    OT_MAPI_SENSOR_ModeInfo sensorModeInfo;
    short laneId[MIPI_RX_MAX_DEV_NUM][OT_MAPI_SENSOR_MAX_MODE_NUM][MIPI_LANE_NUM];
    TD_VOID *libHandle;
    OtListHead list;
} OT_MAPI_SENSOR_ComboDevAttr;

typedef enum {
    OT_MAPI_SENSOR_UNUSED = 0,
    OT_MAPI_SENSOR_HY_S0603,
    OT_MAPI_SENSOR_HY006_3814_0011,
    OT_MAPI_SENSOR_AHD,
    OT_MAPI_SENSOR_MODULES586,
    OT_MAPI_SENSOR_BUTT
} OT_MAPI_SENSOR_Type;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif /* ARGPARSER_H__ */
