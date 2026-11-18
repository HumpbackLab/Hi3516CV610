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

#include "ot_type.h"
#include "securec.h"
#include "sample_comm.h"
#include "ot_osal_user.h"
#include "sdk_module_param.h"
#include "sdk_module_init.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

typedef td_s32 (*init_func_t)(void);
typedef td_void (*exit_func_t)(void);

typedef struct mod_init_entry {
    init_func_t init_func;
    exit_func_t exit_func;
    const char* name;
} mod_init_entry_t;

static td_s32 base_init(td_void)
{
    td_bool logmpp_show = TD_FALSE;
    return ot_base_mod_init(logmpp_show);
}

static td_void base_exit(td_void)
{
    ot_base_mod_exit();
}

static td_s32 vb_init(td_void)
{
    return ot_vb_mod_init();
}

static td_void vb_exit(td_void)
{
    ot_vb_mod_exit();
}

static td_s32 vca_init(td_void)
{
    return ot_vca_mod_init();
}

static td_void vca_exit(td_void)
{
    ot_vca_mod_exit();
}

static td_s32 sys_init(td_void)
{
    td_u32 sys_profile = 0;
    return ot_sys_mod_init(sys_profile);
}

static td_void sys_exit(td_void)
{
    ot_sys_mod_exit();
}

static td_s32 pm_init(td_void)
{
    return ot_pm_mod_init();
}

static td_void pm_exit(td_void)
{
    ot_pm_mod_exit();
}

static td_s32 vpp_init(td_void)
{
    return vpp_mod_init();
}

static td_void vpp_exit(td_void)
{
    return vpp_mod_exit();
}

static td_s32 vi_init(td_void)
{
    return ot_vi_mod_init();
}

static td_s32 svp_npu_init(td_void)
{
    svp_npu_module_params_s mod_param;
    mod_param.power_save_en = 1;
    mod_param.max_stream_num = OT_SVP_NPU_DEF_STREAM_NUM;
    mod_param.max_task_node_num = OT_SVP_NPU_DEF_TASK_NODE_NUM;
    mod_param.max_event_num = OT_SVP_NPU_DEF_EVENT_NUM;
    mod_param.prof_buf_size = OT_SVP_NPU_DEF_PROF_MEM_KB;
    mod_param.ops_sel = OT_SVP_NPU_DEF_OPS_SEL;
    return ot_svp_npu_mod_init(&mod_param);
}

static td_s32 ive_init(td_void)
{
    ive_module_params_s mod_param;
    mod_param.power_save_en = 1;
    mod_param.mod_node_num = OT_IVE_DEFAULT_NODE_NUM;
    return ot_ive_mod_init(&mod_param);
}

static td_s32 isp_init(td_void)
{
    return ot_isp_mod_init();
}

static td_void isp_exit(td_void)
{
    return ot_isp_mod_exit();
}

static td_s32 aiisp_init(td_void)
{
    return ot_aiisp_init();
}

static td_s32 pwm_init(td_void)
{
    return ot_pwm_module_init();
}

static td_s32 piris_init(td_void)
{
    return ot_piris_module_init();
}

static td_void piris_exit(td_void)
{
    return ot_piris_module_exit();
}

static td_void pwm_exit(td_void)
{
    return ot_pwm_module_exit();
}

static td_void aiisp_exit(td_void)
{
    return ot_aiisp_exit();
}

static td_void vi_exit(td_void)
{
    return ot_vi_mod_exit();
}

static td_void svp_npu_exit(td_void)
{
    return ot_svp_npu_mod_exit();
}

static td_void ive_exit(td_void)
{
    return ot_ive_mod_exit();
}

static td_s32 vpss_init(td_void)
{
    return ot_vpss_mod_init();
}

static td_void vpss_exit(td_void)
{
    return ot_vpss_mod_exit();
}

static td_s32 vgs_init(td_void)
{
    vgs_module_params_s st_vgs_module_param;
    st_vgs_module_param.max_vgs_job  = 64;  /* 64 -- max job num */
    st_vgs_module_param.max_vgs_task = 200; /* 200 -- max task num */
    st_vgs_module_param.max_vgs_node = 200; /* 200 -- max node num */
    st_vgs_module_param.max_vgs_ver_split_handle = 5; /* 5 -- max vertical split handle num */
    return ot_vgs_mod_init(&st_vgs_module_param);
}

static td_void vgs_exit(td_void)
{
    return ot_vgs_mod_exit();
}

static td_s32 sensor_i2c_init()
{
    return ot_i2c_module_init();
}

static td_void sensor_i2c_exit()
{
    return ot_i2c_module_exit();
}

static td_s32 chnl_init(td_void)
{
    return ot_chnl_mod_init();
}

static td_void chnl_exit(td_void)
{
    return ot_chnl_mod_exit();
}

static td_s32 venc_init(td_void)
{
    td_u32 venc_max_chn_num = 16;
    return ot_venc_mod_init(venc_max_chn_num);
}

static td_void venc_exit(td_void)
{
    ot_venc_mod_exit();
}

static td_s32 h265e_init(td_void)
{
    td_u32 feature_en = 1;
    return ot_h265e_mod_init(feature_en);
}

static td_void h265e_exit(td_void)
{
    ot_h265e_mod_exit();
}

static td_s32 svac3e_init(td_void)
{
    td_u32 feature_en = 1;
    return ot_svac3e_mod_init(feature_en);
}

static td_void svac3e_exit(td_void)
{
    ot_svac3e_mod_exit();
}

static td_s32 H264E_init(td_void)
{
    return ot_h264e_mod_init();
}

static td_void h264e_exit(td_void)
{
    ot_h264e_mod_exit();
}

static td_s32 jpege_init(td_void)
{
    return ot_jpege_mod_init();
}

static td_void jpege_exit(td_void)
{
    ot_jpege_mod_exit();
}

static td_s32 rc_init(td_void)
{
    return ot_rc_mod_init();
}

static td_void rc_exit(td_void)
{
    ot_rc_mod_exit();
}

static td_s32 rgn_init(td_void)
{
    return ot_rgn_mod_init();
}

static td_void rgn_exit(td_void)
{
    ot_rgn_mod_exit();
}

static td_s32 basic_mod_init01(td_void)
{
    td_s32 ret;
    ret = osal_init();
    if (ret != 0) {
        sample_print("osal_init init error.\n");
        goto osal_init_fail;
    }

    ret = base_init();
    if (ret != 0) {
        sample_print("base init error.\n");
        goto base_init_fail;
    }

    ret = vb_init();
    if (ret != 0) {
        sample_print("base init error.\n");
        goto vb_init_fail;
    }

    ret = vca_init();
    if (ret != 0) {
        sample_print("vca init error.\n");
        goto vca_init_fail;
    }
    return 0;

vca_init_fail:
    vb_exit();
vb_init_fail:
    base_exit();
base_init_fail:
    osal_exit();
osal_init_fail:
    return ret;
}

static td_void basic_mod_exit01(td_void)
{
    vca_exit();
    vb_exit();
    base_exit();
    osal_exit();
}

static td_s32 basic_mod_init02(td_void)
{
    td_s32 ret;
    ret = sys_init();
    if (ret != 0) {
        sample_print("sys init error.\n");
        goto sys_init_fail;
    }

    ret = pm_init();
    if (ret != 0) {
        sample_print("pm init error.\n");
        goto pm_init_fail;
    }
    ret = chnl_init();
    if (ret != 0) {
        sample_print("chnl init error.\n");
        goto chnl_init_fail;
    }
    return 0;
chnl_init_fail:
    pm_exit();
pm_init_fail:
    sys_exit();
sys_init_fail:
    return ret;
}

static td_s32 basic_mod_init()
{
    td_s32 ret;
    if ((ret = basic_mod_init01()) != 0) {
        return ret;
    }
    if ((ret = basic_mod_init02()) != 0) {
        goto basic_mod_init_fail01;
    }
    return 0;

basic_mod_init_fail01:
    basic_mod_exit01();
    return ret;
}

static td_void basic_mod_exit()
{
    chnl_exit();
    pm_exit();
    sys_exit();
    vca_exit();
    vb_exit();
    base_exit();
    osal_exit();
}

static td_s32 business_mod_encode_init(td_void)
{
    td_s32 ret;
    ret = venc_init();
    if (ret != 0) {
        sample_print("venc init error.\n");
        goto venc_init_fail;
    }
    ret = h265e_init();
    if (ret != 0) {
        sample_print("h265e init error.\n");
        goto h265e_init_fail;
    }
    ret = svac3e_init();
    if (ret != 0) {
        sample_print("svac3e init error.\n");
        goto svac3e_init_fail;
    }
    ret = H264E_init();
    if (ret != 0) {
        sample_print("h264e init error.\n");
        goto h264e_init_fail;
    }
    ret = jpege_init();
    if (ret != 0) {
        sample_print("jpege init error.\n");
        goto jpege_init_fail;
    }
    ret = rc_init();
    if (ret != 0) {
        sample_print("rc init error.\n");
        goto rc_init_fail;
    }
    return 0;

rc_init_fail:
    jpege_exit();
jpege_init_fail:
    h264e_exit();
h264e_init_fail:
    svac3e_exit();
svac3e_init_fail:
    h265e_exit();
h265e_init_fail:
    venc_exit();
venc_init_fail:
    return ret;
}

static td_s32 business_mod_init()
{
    td_s32 ret;
    td_s32 init_count, i, j;
    static const mod_init_entry_t init_list[] = {
        {rgn_init, rgn_exit, "region"},
        {vgs_init, vgs_exit, "vgs"},
        {vpp_init, vpp_exit, "vpp"},
        {vpss_init, vpss_exit, "vpss"},
        {vi_init, vi_exit, "vi"},
        {isp_init, isp_exit, "isp"},
        {svp_npu_init, svp_npu_exit, "svp_npu"},
        {ive_init, ive_exit, "ive"},
        {aiisp_init, aiisp_exit, "aiisp"},
        {pwm_init, pwm_exit, "pwm"},
        {piris_init, piris_exit, "piris"},
    };

    init_count = sizeof(init_list) / sizeof(init_list[0]);
    for (i = 0; i < init_count; i++) {
        ret = init_list[i].init_func();
        if (ret != 0) {
            sample_print("%s init error: %d\n", init_list[i].name, ret);

            /* roll back */
            for (j = i - 1; j >= 0; j--) {
                init_list[j].exit_func();
            }
            return ret;
        }
    }

    ret = business_mod_encode_init();
    if (ret != 0) {
        sample_print("encode init error: %d\n", ret);

        /* roll back all */
        for (int j = init_count - 1; j >= 0; j--) {
            init_list[j].exit_func();
        }
        return ret;
    }

    return 0;
}

static td_void business_mod_exit()
{
    piris_exit();
    pwm_exit();
    aiisp_exit();
    ive_exit();
    svp_npu_exit();
    rc_exit();
    jpege_exit();
    h264e_exit();
    h265e_exit();
    svac3e_exit();
    venc_exit();
    isp_exit();
    vi_exit();
    vpss_exit();
    vpp_exit();
    vgs_exit();
    rgn_exit();
}

static td_s32 ext_drv_init()
{
    td_s32 ret;

    ret = sensor_i2c_init();
    if (ret != 0) {
        sample_print("sensor i2c init error.\n");
        goto sensor_i2c_init_fail;
    }
    return 0;

sensor_i2c_init_fail:
    return ret;
}

static td_void ext_drv_exit()
{
    sensor_i2c_exit();
}

td_s32 sdk_init(td_void)
{
    td_s32 ret;

    ret = basic_mod_init();
    if (ret != 0) {
        sample_print("basic_mod_init error.\n");
        return ret;
    }

    ret = business_mod_init();
    if (ret != 0) {
        sample_print("business_mod_init error.\n");
        return ret;
    }

    ret = ext_drv_init();
    if (ret != 0) {
        sample_print("ext_drv_init error.\n");
        return ret;
    }

    sample_print("sdk init ok.\n");
    return 0;
}

td_void sdk_exit(td_void)
{
    ext_drv_exit();
    business_mod_exit();
    basic_mod_exit();
    printf("sdk exit ok.\n");
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */
