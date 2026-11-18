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

#ifndef SDK_MODULE_INIT
#define SDK_MODULE_INIT

#include "ot_type.h"
#include "ot_defines.h"
#include "sdk_module_param.h"

#ifdef __cplusplus
extern "C" {
#endif

td_s32 ot_base_mod_init(td_u32 vb_force_exit);
td_void ot_base_mod_exit(td_void);
td_s32 ot_vb_mod_init(td_void);
td_void ot_vb_mod_exit(td_void);
td_s32 ot_vca_mod_init(td_void);
td_void ot_vca_mod_exit(td_void);
td_s32 ot_sys_mod_init(td_u32 sys_profile);
td_void ot_sys_mod_exit(td_void);
td_s32 ot_pm_mod_init(td_void);
td_void ot_pm_mod_exit(td_void);
td_s32 vpp_mod_init(td_void);
td_void vpp_mod_exit(td_void);
td_s32 ot_vi_mod_init(td_void);
td_void ot_vi_mod_exit(td_void);
td_s32 ot_vpss_mod_init(td_void);
td_void ot_vpss_mod_exit(td_void);
td_s32 ot_vgs_mod_init(vgs_module_params_s *mod_params);
td_void ot_vgs_mod_exit(td_void);
td_s32 ot_i2c_module_init(td_void);
td_void ot_i2c_module_exit(td_void);
td_s32 ot_isp_mod_init(td_void);
td_void ot_isp_mod_exit(td_void);
td_s32 ot_aiisp_init(td_void);
td_void ot_aiisp_exit(td_void);

td_s32 ot_chnl_mod_init(td_void);
td_void ot_chnl_mod_exit(td_void);
td_s32 ot_venc_mod_init(td_u32 venc_max_chn_num);
td_void ot_venc_mod_exit(td_void);

td_s32 ot_h265e_mod_init(td_u32 feature_en);
td_void ot_h265e_mod_exit(td_void);
td_s32 ot_svac3e_mod_init(td_u32 feature_en);
td_void ot_svac3e_mod_exit(td_void);

td_s32 ot_h264e_mod_init(td_void);
td_void ot_h264e_mod_exit(td_void);
td_s32 ot_jpege_mod_init(td_void);
td_void ot_jpege_mod_exit(td_void);

td_s32 ot_rc_mod_init(td_void);
td_void ot_rc_mod_exit(td_void);

td_s32 ot_rgn_mod_init(td_void);
td_void ot_rgn_mod_exit(td_void);

td_s32 ot_svp_npu_mod_init(svp_npu_module_params_s *mod_param);
td_void ot_svp_npu_mod_exit(td_void);

td_s32 ot_ive_mod_init(ive_module_params_s *mod_param);
td_void ot_ive_mod_exit(td_void);

td_s32 ot_pwm_module_init(td_void);
td_void ot_pwm_module_exit(td_void);
td_s32 ot_piris_module_init(td_void);
td_void ot_piris_module_exit(td_void);

td_s32 sdk_init(td_void);
td_void sdk_exit(td_void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SDK_MODULE_INIT */
