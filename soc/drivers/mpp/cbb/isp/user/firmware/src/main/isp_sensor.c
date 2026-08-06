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

#include "isp_sensor.h"
#include "ot_common_sns.h"
#include "isp_math_utils.h"
#include "ot_debug.h"
#include "isp_main.h"
#include "securec.h"
#include "ot_osal_user.h"

typedef struct {
    ot_isp_sns_attr_info    sns_attr_info;
    ot_isp_sns_register  sns_register;
    ot_isp_cmos_default     sns_dft;
    ot_isp_cmos_black_level sns_black_level;    /* some sensors's black level will be changed with iso */
    ot_isp_sns_regs_info    sns_reg_info;
    ot_isp_cmos_sns_image_mode sns_image_mode;
} isp_sensor_ctx;

isp_sensor_ctx *g_sensor_ctx[OT_ISP_MAX_PIPE_NUM] = { TD_NULL };

#define sensor_get_ctx(pipe, ctx) ((ctx) = g_sensor_ctx[pipe])
#define sensor_set_ctx(pipe, ctx) (g_sensor_ctx[pipe] = (ctx))
#define sensor_reset_ctx(pipe)    (g_sensor_ctx[pipe] = TD_NULL)

td_s32 isp_sensor_ctx_init(ot_vi_pipe vi_pipe)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);

    if (sensor_ctx == TD_NULL) {
        sensor_ctx = (isp_sensor_ctx *)isp_malloc(sizeof(isp_sensor_ctx));
        if (sensor_ctx == TD_NULL) {
            isp_err_trace("Isp[%d] sensor_ctx malloc memory failed!\n", vi_pipe);
            return OT_ERR_ISP_NOMEM;
        }
    }

    (td_void)memset_s(sensor_ctx, sizeof(isp_sensor_ctx), 0, sizeof(isp_sensor_ctx));

    sensor_set_ctx(vi_pipe, sensor_ctx);

    return TD_SUCCESS;
}

td_s32 isp_sensor_reg_callback(ot_vi_pipe vi_pipe, ot_isp_sns_attr_info *sns_attr_info,
                               const ot_isp_sns_register *sns_register)
{
    td_s32 ret;
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    ret = isp_sensor_ctx_init(vi_pipe);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    (td_void)memcpy_s(&sensor_ctx->sns_attr_info, sizeof(ot_isp_sns_attr_info),
                      sns_attr_info, sizeof(ot_isp_sns_attr_info));
    (td_void)memcpy_s(&sensor_ctx->sns_register, sizeof(ot_isp_sns_register),
                      sns_register, sizeof(ot_isp_sns_register));

    if (sensor_ctx->sns_register.sns_exp.pfn_cmos_sns_global_init != TD_NULL) {
        sensor_ctx->sns_register.sns_exp.pfn_cmos_sns_global_init(vi_pipe);
    }

    return TD_SUCCESS;
}

td_s32 isp_sensor_unreg_callback(ot_vi_pipe vi_pipe)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_free(sensor_ctx);
    sensor_reset_ctx(vi_pipe);

    return TD_SUCCESS;
}

td_s32 isp_sensor_update_all(ot_vi_pipe vi_pipe)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;
    ot_isp_sns_exp_func *sns_exp = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);
    sns_exp = &sensor_ctx->sns_register.sns_exp;
    if (sns_exp->pfn_cmos_get_isp_default != TD_NULL) {
        sns_exp->pfn_cmos_get_isp_default(vi_pipe, &sensor_ctx->sns_dft);
    } else {
        isp_err_trace("Get isp[%d] default value error!\n", vi_pipe);
        return TD_FAILURE;
    }

    if (sns_exp->pfn_cmos_get_isp_black_level != TD_NULL) {
        sns_exp->pfn_cmos_get_isp_black_level(vi_pipe, &sensor_ctx->sns_black_level);
    }

    return TD_SUCCESS;
}

td_s32 isp_sensor_update_all_yuv(ot_vi_pipe vi_pipe)
{
    td_s32 ret;
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    ret = isp_get_yuv_default(&sensor_ctx->sns_dft);

    sensor_ctx->sns_black_level.auto_attr.black_level[0][OT_ISP_CHN_R]  = 0x101;
    sensor_ctx->sns_black_level.auto_attr.black_level[0][OT_ISP_CHN_GR] = 0x101;
    sensor_ctx->sns_black_level.auto_attr.black_level[0][OT_ISP_CHN_GB] = 0x101;
    sensor_ctx->sns_black_level.auto_attr.black_level[0][OT_ISP_CHN_B]  = 0x101;
    sensor_ctx->sns_black_level.auto_attr.update = TD_TRUE;

    return ret;
}

td_s32 isp_sensor_get_id(ot_vi_pipe vi_pipe, ot_sensor_id *sns_id)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    *sns_id = sensor_ctx->sns_attr_info.sns_id;

    return TD_SUCCESS;
}

td_s32 isp_sensor_get_blc(ot_vi_pipe vi_pipe, ot_isp_cmos_black_level **sns_black_level)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    isp_check_pipe_return(vi_pipe);
    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    *sns_black_level = &sensor_ctx->sns_black_level;

    return TD_SUCCESS;
}

td_s32 isp_sensor_init_standby_cfg(ot_vi_pipe vi_pipe)
{
#if (defined CONFIG_OT_SYS_KOL_SUPPORT) || (defined CONFIG_OT_SYS_VI_WRAP_SUPPORT)
    td_s32 ret;
    ot_isp_sns_regs_info standby_cfg = {0};
    isp_sensor_ctx *sensor_ctx = TD_NULL;
    ot_isp_sns_exp_func *sns_exp = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    sns_exp = &sensor_ctx->sns_register.sns_exp;

    if (sns_exp->pfn_cmos_get_standby_cfg != TD_NULL) {
        ret = sns_exp->pfn_cmos_get_standby_cfg(vi_pipe, &standby_cfg);
        if (ret != TD_SUCCESS) {
            isp_err_trace("cmos get standby cfg failed, ret = 0x%x\n", ret);
            return ret;
        }
    } else {
        return TD_SUCCESS;
    }

    ret = OSAL_IOCTL(isp_get_fd(vi_pipe), ISP_STANDBY_CFG_INIT, &standby_cfg);
    if (ret != TD_SUCCESS) {
        return ret;
    }

    return ret;
#else
    return TD_SUCCESS;
#endif
}

td_s32 isp_sensor_init_restart_cfg(ot_vi_pipe vi_pipe)
{
#ifdef CONFIG_OT_SYS_VI_WRAP_SUPPORT
    td_s32 ret;
    ot_isp_sns_regs_info restart_cfg = {0};
    isp_sensor_ctx *sensor_ctx = TD_NULL;
    ot_isp_sns_exp_func *sns_exp = TD_NULL;
 
    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);
 
    sns_exp = &sensor_ctx->sns_register.sns_exp;
 
    if (sns_exp->pfn_cmos_get_restart_cfg != TD_NULL) {
        ret = sns_exp->pfn_cmos_get_restart_cfg(vi_pipe, &restart_cfg);
        if (ret != TD_SUCCESS) {
            isp_err_trace("cmos get restart cfg failed, ret = 0x%x\n", ret);
            return ret;
        }
    } else {
        return TD_SUCCESS;
    }
 
    ret = OSAL_IOCTL(isp_get_fd(vi_pipe), ISP_RESTART_CFG_INIT, &restart_cfg);
    if (ret != TD_SUCCESS) {
        isp_err_trace("isp init restart cfg failed, ret = 0x%x\n", ret);
        return ret;
    }
 
    return ret;
#else
    return TD_SUCCESS;
#endif
}

td_s32 isp_sensor_init_wrap_first_frame(ot_vi_pipe vi_pipe)
{
#ifdef CONFIG_OT_SYS_VI_WRAP_SUPPORT
    td_s32 ret;
    td_bool first_frame = TD_FALSE;
    isp_sensor_ctx *sensor_ctx = TD_NULL;
    ot_isp_sns_exp_func *sns_exp = TD_NULL;
 
    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);
 
    sns_exp = &sensor_ctx->sns_register.sns_exp;
 
    if (sns_exp->pfn_cmos_get_wrap_first_frame != TD_NULL) {
        ret = sns_exp->pfn_cmos_get_wrap_first_frame(vi_pipe, &first_frame);
        if (ret != TD_SUCCESS) {
            isp_err_trace("cmos get wrap first frame failed, ret = 0x%x\n", ret);
            return ret;
        }
    } else {
        return TD_SUCCESS;
    }

    ret = OSAL_IOCTL(isp_get_fd(vi_pipe), ISP_WRAP_MASTER_PIPE_INIT, &first_frame);
    if (ret != TD_SUCCESS) {
        return ret;
    }
 
    return ret;
#else
    return TD_SUCCESS;
#endif
}
td_s32 isp_sensor_get_default(ot_vi_pipe vi_pipe, ot_isp_cmos_default **sns_dft)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    isp_check_pipe_return(vi_pipe);
    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    *sns_dft = &sensor_ctx->sns_dft;

    return TD_SUCCESS;
}

td_s32 isp_sensor_get_max_resolution(ot_vi_pipe vi_pipe, ot_isp_cmos_sns_max_resolution **sns_max_resolution)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    *sns_max_resolution = &sensor_ctx->sns_dft.sns_max_resolution;

    return TD_SUCCESS;
}

td_s32 isp_sensor_get_sns_reg(ot_vi_pipe vi_pipe, ot_isp_sns_regs_info **sns_reg_info)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    *sns_reg_info = &sensor_ctx->sns_reg_info;

    return TD_SUCCESS;
}

#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
static td_s32 isp_sensor_check_sns_multi_num(ot_vi_pipe vi_pipe, ot_isp_sns_regs_info *sns_reg_info)
{
    td_s32 ret = TD_SUCCESS;
    td_bool switch_sensor_en = TD_FALSE;
    vi_distribute_attr dist_attr = {0};

    ret = OSAL_IOCTL(isp_get_fd(vi_pipe), ISP_GET_DIST_ATTR, &dist_attr);
    if (ret != TD_SUCCESS) {
        isp_err_trace("ioctl ISP_GET_DIST_ATTR err!\n");
        return ret;
    }

    if (dist_attr.distribute_en == TD_TRUE) {
        ret = OSAL_IOCTL(isp_get_fd(vi_pipe), ISP_GET_DIST_SWITCH_SENSOR_EN, &switch_sensor_en);
        if (ret != TD_SUCCESS) {
            isp_err_trace("ioctl ISP_GET_DIST_SWITCH_SENSOR_EN err!\n");
            return ret;
        }

        if (switch_sensor_en == TD_TRUE) {
            if (sns_reg_info->sns_multi_num <= 1) {
            /* switch sensor is enable, sns_multi_num must be greater than 1! */
                isp_err_trace("err: switch sensor is enable, sns_multi_num must be greater than 1!\n");
                return TD_FAILURE;
            }
        } else {
            if (sns_reg_info->sns_multi_num > 1) {
            /* switch sensor is disable, sns_multi_num must be not greater than 1! */
                isp_err_trace("err: switch sensor is disable, sns_multi_num must be not greater than 1!\n");
                return TD_FAILURE;
            }
        }
    }

    return ret;
}
#endif

static td_s32 isp_sensor_i2c_dev_is_invalid(ot_vi_pipe vi_pipe, ot_isp_sns_regs_info *sns_regs_info)
{
    td_s8  i2c_dev;
#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    td_u32 i;
    if (sns_regs_info->sns_multi_num > 0 && sns_regs_info->sns_multi_num <= OT_ISP_PIPE_SENSOR_MAX_NUM) {
        for (i = 0; i < sns_regs_info->sns_multi_num; i++) {
            i2c_dev = sns_regs_info->com_bus_multi[i].i2c_dev;
            if (i2c_dev == -1) {
                return TD_SUCCESS;
            }
        }
    }
#endif

    i2c_dev = sns_regs_info->com_bus.i2c_dev;
    if (i2c_dev == -1) {
        return TD_SUCCESS;
    }

    return TD_FAILURE;
}

td_s32 isp_sensor_init(ot_vi_pipe vi_pipe)
{
    td_s8 ssp_dev;
    td_s32 ret;
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    /* if I2C or SSP Dev is -1, don't init sensor */
    {
        ot_isp_sns_regs_info *sns_regs_info = TD_NULL;

        ret = isp_sensor_update_sns_reg(vi_pipe);
        if (ret != TD_SUCCESS) {
            isp_err_trace("vi_pipe[%d], isp_sensor_update_sns_reg fail, ret = %d\n", vi_pipe, ret);
            return ret;
        }
        ret = isp_sensor_get_sns_reg(vi_pipe, &sns_regs_info);
        if (ret != TD_SUCCESS) {
            return ret;
        }
        ssp_dev = sns_regs_info->com_bus.ssp_dev.bit4_ssp_dev;

#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
        if ((sns_regs_info->sns_type == OT_ISP_SNS_TYPE_I2C) &&
            (isp_sensor_check_sns_multi_num(vi_pipe, sns_regs_info) != TD_SUCCESS)) {
            return TD_FAILURE;
        }
#endif
        if ((sns_regs_info->sns_type == OT_ISP_SNS_TYPE_I2C) &&
            (isp_sensor_i2c_dev_is_invalid(vi_pipe, sns_regs_info) == TD_SUCCESS)) {
            return TD_SUCCESS;
        }

        if ((sns_regs_info->sns_type == OT_ISP_SNS_TYPE_SSP) &&
            (ssp_dev == -1)) {
            return TD_SUCCESS;
        }
    }

    if (sensor_ctx->sns_register.sns_exp.pfn_cmos_sns_init != TD_NULL) {
        sensor_ctx->sns_register.sns_exp.pfn_cmos_sns_init(vi_pipe);
    } else {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

td_s32 isp_sensor_switch(ot_vi_pipe vi_pipe)
{
    td_s8  ssp_dev;
    td_s32 ret;
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    /* if I2C or SSP Dev is -1, don't init sensor */
    {
        ot_isp_sns_regs_info *sns_regs_info = TD_NULL;

        ret = isp_sensor_update_sns_reg(vi_pipe);
        if (ret != TD_SUCCESS) {
            return ret;
        }
        ret = isp_sensor_get_sns_reg(vi_pipe, &sns_regs_info);
        if (ret != TD_SUCCESS) {
            return ret;
        }
        ssp_dev = sns_regs_info->com_bus.ssp_dev.bit4_ssp_dev;

        if ((sns_regs_info->sns_type == OT_ISP_SNS_TYPE_I2C) &&
            (isp_sensor_i2c_dev_is_invalid(vi_pipe, sns_regs_info) == TD_SUCCESS)) {
            return TD_SUCCESS;
        }

        if ((sns_regs_info->sns_type == OT_ISP_SNS_TYPE_SSP) &&
            (ssp_dev == -1)) {
            return TD_SUCCESS;
        }
    }

    if (sensor_ctx->sns_register.sns_exp.pfn_cmos_sns_init != TD_NULL) {
        sensor_ctx->sns_register.sns_exp.pfn_cmos_sns_init(vi_pipe);
    } else {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

td_void isp_sensor_exit(ot_vi_pipe vi_pipe)
{
    td_s8  ssp_dev;
    td_s32 ret;
    isp_sensor_ctx       *sensor_ctx    = TD_NULL;
    ot_isp_sns_regs_info *sns_regs_info = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_void_return(sensor_ctx);

    ret = isp_sensor_update_sns_reg(vi_pipe);
    if (ret != TD_SUCCESS) {
        return;
    }
    ret = isp_sensor_get_sns_reg(vi_pipe, &sns_regs_info);
    if (ret != TD_SUCCESS) {
        return;
    }
    ssp_dev = sns_regs_info->com_bus.ssp_dev.bit4_ssp_dev;

    if ((sns_regs_info->sns_type == OT_ISP_SNS_TYPE_I2C) &&
        (isp_sensor_i2c_dev_is_invalid(vi_pipe, sns_regs_info) == TD_SUCCESS)) {
        return;
    }

    if ((sns_regs_info->sns_type == OT_ISP_SNS_TYPE_SSP) &&
        (ssp_dev == -1)) {
        return;
    }

    if (sensor_ctx->sns_register.sns_exp.pfn_cmos_sns_exit != TD_NULL) {
        sensor_ctx->sns_register.sns_exp.pfn_cmos_sns_exit(vi_pipe);
    } else {
        isp_err_trace("pfn_cmos_sns_exit is null!\n");
    }
}

td_s32 isp_sensor_update_blc(ot_vi_pipe vi_pipe)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;
    ot_isp_sns_exp_func *sns_exp = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);
    sns_exp = &sensor_ctx->sns_register.sns_exp;

    if (sns_exp->pfn_cmos_get_isp_black_level != TD_NULL) {
        /* sensor should record the present iso, and calculate new black level. */
        sns_exp->pfn_cmos_get_isp_black_level(vi_pipe, &sensor_ctx->sns_black_level);
    } else {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

td_s32 isp_sensor_update_default(ot_vi_pipe vi_pipe)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;
    ot_isp_sns_exp_func *sns_exp = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    sns_exp = &sensor_ctx->sns_register.sns_exp;

    if (sns_exp->pfn_cmos_get_isp_default != TD_NULL) {
        sns_exp->pfn_cmos_get_isp_default(vi_pipe, &sensor_ctx->sns_dft);
    } else {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

td_s32 isp_sensor_set_wdr_mode(ot_vi_pipe vi_pipe, td_u8 mode)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    if (sensor_ctx->sns_register.sns_exp.pfn_cmos_set_wdr_mode != TD_NULL) {
        if (sensor_ctx->sns_register.sns_exp.pfn_cmos_set_wdr_mode(vi_pipe, mode) != TD_SUCCESS) {
            return TD_FAILURE;
        }
    }

    return TD_SUCCESS;
}

td_s32 isp_sensor_set_image_mode(ot_vi_pipe vi_pipe, ot_isp_cmos_sns_image_mode *sns_image_mode)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;
    ot_isp_sns_exp_func *sns_exp = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    sns_exp = &sensor_ctx->sns_register.sns_exp;

    if (sns_exp->pfn_cmos_set_image_mode != TD_NULL) {
        return sns_exp->pfn_cmos_set_image_mode(vi_pipe, sns_image_mode);
    }

    return TD_SUCCESS;
}

td_s32 isp_sensor_set_pixel_detect(ot_vi_pipe vi_pipe, td_bool enable)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    if (sensor_ctx->sns_register.sns_exp.pfn_cmos_set_pixel_detect != TD_NULL) {
        sensor_ctx->sns_register.sns_exp.pfn_cmos_set_pixel_detect(vi_pipe, enable);
    } else {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

td_s32 isp_sensor_get_awb_gain(ot_vi_pipe vi_pipe, td_u32 *sns_awb_gain)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    if (sensor_ctx->sns_register.sns_exp.pfn_cmos_get_awb_gains != TD_NULL) {
        sensor_ctx->sns_register.sns_exp.pfn_cmos_get_awb_gains(vi_pipe, sns_awb_gain);
    } else {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

td_s32 isp_sensor_update_blc_clamp_info(ot_vi_pipe vi_pipe, td_bool *clamp_en)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    if (sensor_ctx->sns_register.sns_exp.pfn_cmos_get_blc_clamp_info != TD_NULL) {
        sensor_ctx->sns_register.sns_exp.pfn_cmos_get_blc_clamp_info(vi_pipe, clamp_en);
    } else {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

td_s32 isp_sensor_update_sns_reg(ot_vi_pipe vi_pipe)
{
    isp_sensor_ctx *sensor_ctx = TD_NULL;
    ot_isp_sns_exp_func *sns_exp = TD_NULL;

    sensor_get_ctx(vi_pipe, sensor_ctx);
    isp_check_pointer_return(sensor_ctx);

    sns_exp = &sensor_ctx->sns_register.sns_exp;

    if (sns_exp->pfn_cmos_get_sns_reg_info != TD_NULL) {
        sns_exp->pfn_cmos_get_sns_reg_info(vi_pipe, &sensor_ctx->sns_reg_info);
    } else {
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}
