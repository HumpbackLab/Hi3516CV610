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
#ifndef OT_MPI_THERMO_H
#define OT_MPI_THERMO_H

#include <string.h>
#include <stdio.h>

#include "ot_common_isp.h"
#include "ot_common_3a.h"
#include "ot_common_ae.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

td_s32 ot_mpi_thermo_register(ot_vi_pipe vi_pipe, const ot_isp_3a_alg_lib *thermo_lib);
td_s32 ot_mpi_thermo_unregister(ot_vi_pipe vi_pipe, const ot_isp_3a_alg_lib *thermo_lib);

/* The callback function of sensor register to ae lib. */
td_s32 ot_mpi_thermo_sensor_reg_callback(ot_vi_pipe vi_pipe, ot_isp_3a_alg_lib *thermo_lib,
    const ot_isp_sns_attr_info *sns_attr_info, ot_isp_ae_sensor_register *s_register);
td_s32 ot_mpi_thermo_sensor_unreg_callback(ot_vi_pipe vi_pipe, const ot_isp_3a_alg_lib *thermo_lib,
    ot_sensor_id sns_id);
td_s32 ot_mpi_isp_set_thermo_attr(ot_vi_pipe vi_pipe, const ot_isp_thermo_attr *thermo_attr);
td_s32 ot_mpi_isp_get_thermo_attr(ot_vi_pipe vi_pipe, ot_isp_thermo_attr *thermo_attr);
td_s32 ot_mpi_thermo_query_exposure_info(ot_vi_pipe vi_pipe, ot_isp_thermo_info *thermo_info);
td_s32 ot_mpi_isp_set_thermo_curve_attr(ot_vi_pipe vi_pipe, const ot_isp_thermo_curve_attr *curve_attr);
td_s32 ot_mpi_isp_get_thermo_curve_attr(ot_vi_pipe vi_pipe, ot_isp_thermo_curve_attr *curve_attr);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif
