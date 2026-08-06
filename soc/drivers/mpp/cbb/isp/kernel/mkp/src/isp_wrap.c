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

#include "isp_wrap.h"
#include "isp.h"
#include "isp_drv.h"

td_bool g_isp_wrap_need_restart = TD_FALSE;


#if defined(CONFIG_OT_SYS_VI_WRAP_SUPPORT) || defined(CONFIG_OT_VI_DISTRIBUTE_GRP)
#define CONFIG_OT_VI_ISP_SLAVE_SUPPORT
#endif

#if defined(CONFIG_OT_VI_ISP_SLAVE_SUPPORT) || defined(CONFIG_OT_SYS_KOL_SUPPORT)
typedef enum {
    ISP_WRAP_FPS_START = 0,
    ISP_WRAP_FPS_STANDBY,
    ISP_WRAP_FPS_END,
    ISP_WRAP_FPS_BUTT,
} isp_wrap_fps_status;

isp_wrap_fps_status g_isp_wrap_fps_status = ISP_WRAP_FPS_END;
#endif

#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
#define DIST_FPS_WAIT_CNT  20
#endif

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
td_void isp_drv_get_single_mode(ot_vi_pipe vi_pipe, td_bool *single_mode)
{
    ot_syskol_param kol_param;

    if (ckfn_sys_query_kol_param()) {
        call_sys_query_kol_param(&kol_param);
    } else {
        *single_mode = TD_FALSE;
        return;
    }

    if (kol_param.capture_mode == OT_SYSKOL_CAPTURE_MODE_SINGLE) {
        *single_mode = TD_TRUE;
    } else {
        *single_mode = TD_FALSE;
    }
    return;
}

td_void isp_drv_kol_get_delay_max(ot_vi_pipe vi_pipe, td_u8 *delay_max)
{
    td_bool single_mode = TD_FALSE;
    isp_drv_get_single_mode(TD_FALSE, &single_mode);
    if (single_mode == TD_TRUE) {
        *delay_max = 1;
    }
    return;
}
#endif

#if defined(CONFIG_OT_SYS_KOL_SUPPORT) || defined(CONFIG_OT_VI_ISP_SLAVE_SUPPORT)
td_s32 isp_drv_dist_switch_sns_config_sensor(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx, td_u8 cfg_node_idx,
    td_u32 update_pos, isp_sync_cfg_buf_node *cur_node, td_u8 stay_cnt)
{
    td_s32 ret = TD_FAILURE;
    td_u32 i;
    td_bool switch_sensor_en = TD_FALSE;
    td_s8 i2c_dev;

    if (drv_ctx->dist_attr.distribute_en == TD_TRUE && ckfn_vi_get_pipe_switch_sensor_en() &&
        call_vi_get_pipe_switch_sensor_en(vi_pipe, &switch_sensor_en) == TD_SUCCESS) {
        if (switch_sensor_en == TD_TRUE) {
            ret = TD_SUCCESS;
            if (cur_node->sns_regs_info.sns_multi_num <= 1) {
            /* switch sensor is enable, sns_multi_num must be greater than 1! */
                isp_err_trace("switch sensor is enable, sns_multi_num must be greater than 1!\n");
                return TD_FAILURE;
            }
            for (i = 0; i < cur_node->sns_regs_info.sns_multi_num; i++) {
                i2c_dev = cur_node->sns_regs_info.com_bus_multi[i].i2c_dev;
                ret += isp_drv_write_i2c_data(drv_ctx, cfg_node_idx, update_pos, i, i2c_dev, stay_cnt);
            }
            return ret;
        } else {
            if (cur_node->sns_regs_info.sns_multi_num == 1) { /* if sns_multi_num is 1, need to use the com_bus_multi */
                i2c_dev = cur_node->sns_regs_info.com_bus_multi[0].i2c_dev;
                ret = isp_drv_write_i2c_data(drv_ctx, cfg_node_idx, update_pos, 0, i2c_dev, stay_cnt);
                return ret;
            }
        }
    }
    return ret;
}
#ifndef ISP_WRITE_I2C_THROUGH_MUL_REG
static td_void isp_drv_standby_sns_i2c_one_reg(isp_drv_ctx *drv_ctx, ot_isp_sns_regs_info *standby_cfg,
    td_s8 i2c_dev, td_s32 sns_index)
{
    td_u32 i;
    td_u8 dev_addr;
    ot_isp_i2c_data *i2c_data = TD_NULL;

    if (sns_index >= 0 && sns_index < OT_ISP_PIPE_SENSOR_MAX_NUM) {
        dev_addr = standby_cfg->dev_addr_multi[sns_index];
    }

    for (i = 0; i < standby_cfg->reg_num; i++) {
        i2c_data = &standby_cfg->i2c_data[i];
        if (sns_index == -1) {
            dev_addr = i2c_data->dev_addr;
        }
        drv_ctx->bus_cb.pfn_isp_write_i2c_data(i2c_dev, dev_addr, i2c_data->reg_addr,
            i2c_data->addr_byte_num, i2c_data->data, i2c_data->data_byte_num);
    }

    return;
}

td_s32 isp_drv_dist_switch_sns_config_one_standby(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx,
    ot_isp_sns_regs_info *sns_cfg)
{
    td_s8 i, i2c_dev;
    td_bool switch_sensor_en = TD_FALSE;
    if (drv_ctx->dist_attr.distribute_en == TD_TRUE && ckfn_vi_get_pipe_switch_sensor_en() &&
        call_vi_get_pipe_switch_sensor_en(vi_pipe, &switch_sensor_en) == TD_SUCCESS) {
        if (switch_sensor_en == TD_TRUE) {
            if (sns_cfg->sns_multi_num <= 1) { /* switch sensor is enable, sns_multi_num must be greater than 1! */
                isp_err_trace("switch sensor is enable, sns_multi_num must be greater than 1!\n");
                return TD_FAILURE;
            }
            for (i = 0; i < sns_cfg->sns_multi_num; i++) {
                i2c_dev = sns_cfg->com_bus_multi[i].i2c_dev;
                isp_drv_standby_sns_i2c_one_reg(drv_ctx, sns_cfg, i2c_dev, i);
            }
            return TD_SUCCESS;
        } else {
            if (sns_cfg->sns_multi_num == 1) { /* if sns_multi_num is 1, need to use the com_bus_multi */
                i2c_dev = sns_cfg->com_bus_multi[0].i2c_dev;
                isp_drv_standby_sns_i2c_one_reg(drv_ctx, sns_cfg, i2c_dev, 0);
                return TD_SUCCESS;
            }
        }
    }
    return TD_FAILURE;
}

static td_void isp_drv_standby_i2c_one_reg(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx, ot_isp_sns_regs_info *standby_cfg)
{
    td_s8 i2c_dev;
    td_s32 ret;
    isp_check_pointer_void_return(standby_cfg);

#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    ret = isp_drv_dist_switch_sns_config_one_standby(vi_pipe, drv_ctx, standby_cfg);
    if (ret == TD_SUCCESS) {
        return;
    }
#else
    unused(ret);
#endif

    i2c_dev = standby_cfg->com_bus.i2c_dev;
    isp_drv_standby_sns_i2c_one_reg(drv_ctx, standby_cfg, i2c_dev, -1);

    return;
}
#else
static td_void isp_drv_standby_sns_i2c_mul_reg(isp_drv_ctx *drv_ctx, ot_isp_sns_regs_info *standby_cfg,
    td_s8 i2c_dev, td_s32 sns_index)
{
    td_u32 i;
    td_s8 tmp_buf[ISP_WRITE_I2C_MAX_REG_NUM];
    td_u8 idx = 0;
    td_u8 dev_addr = 0;
    td_u8 addr_byte_num = 0;
    td_u8 data_byte_num = 0;
    ot_isp_i2c_data *i2c_data = TD_NULL;

    if (sns_index >= 0 && sns_index < OT_ISP_PIPE_SENSOR_MAX_NUM) {
        dev_addr = standby_cfg->dev_addr_multi[sns_index];
    }

    for (i = 0; i < standby_cfg->reg_num; i++) {
        i2c_data = &standby_cfg->i2c_data[i];
        if (sns_index == -1) {
            dev_addr = i2c_data->dev_addr;
        }
        addr_byte_num = i2c_data->addr_byte_num;
        data_byte_num = i2c_data->data_byte_num;
        if ((idx + addr_byte_num + data_byte_num) >= ISP_WRITE_I2C_MAX_REG_NUM) {
            drv_ctx->bus_cb.pfn_isp_write_i2c_data(i2c_dev, dev_addr,
                tmp_buf, sizeof(tmp_buf), idx, addr_byte_num, data_byte_num);
            idx = 0;
        }
        isp_drv_write_i2c_data_buf(i2c_data, tmp_buf, ISP_WRITE_I2C_MAX_REG_NUM, &idx);
    }
    if (idx != 0) {
        drv_ctx->bus_cb.pfn_isp_write_i2c_data(i2c_dev, dev_addr,
            tmp_buf, sizeof(tmp_buf), idx, addr_byte_num, data_byte_num);
    }

    return;
}

td_s32 isp_drv_dist_switch_sns_config_mul_standby(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx,
    ot_isp_sns_regs_info *sns_cfg)
{
    td_s8 i, i2c_dev;
    td_bool switch_sensor_en = TD_FALSE;
    if (drv_ctx->dist_attr.distribute_en == TD_TRUE && ckfn_vi_get_pipe_switch_sensor_en() &&
        call_vi_get_pipe_switch_sensor_en(vi_pipe, &switch_sensor_en) == TD_SUCCESS) {
        if (switch_sensor_en == TD_TRUE) {
            if (sns_cfg->sns_multi_num <= 1) { /* switch sensor is enable, sns_multi_num must be greater than 1! */
                isp_err_trace("switch sensor is enable, sns_multi_num must be greater than 1!\n");
                return TD_FAILURE;
            }
            for (i = 0; i < sns_cfg->sns_multi_num; i++) {
                i2c_dev = sns_cfg->com_bus_multi[i].i2c_dev;
                isp_drv_standby_sns_i2c_mul_reg(drv_ctx, sns_cfg, i2c_dev, i);
            }
            return TD_SUCCESS;
        } else {
            if (sns_cfg->sns_multi_num == 1) { /* if sns_multi_num is 1, need to use the com_bus_multi */
                i2c_dev = sns_cfg->com_bus_multi[0].i2c_dev;
                isp_drv_standby_sns_i2c_mul_reg(drv_ctx, sns_cfg, i2c_dev, 0);
                return TD_SUCCESS;
            }
        }
    }
    return TD_FAILURE;
}

static td_void isp_drv_standby_i2c_mul_reg(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx, ot_isp_sns_regs_info *standby_cfg)
{
    td_s8 i2c_dev;
    td_s32 ret;
    isp_check_pointer_void_return(standby_cfg);

#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    /* 4 pipe 5 sns config sensor by sns_multi_num */
    ret = isp_drv_dist_switch_sns_config_mul_standby(vi_pipe, drv_ctx, standby_cfg);
    if (ret == TD_SUCCESS) {
        return;
    }
#else
    unused(ret);
#endif

    i2c_dev = standby_cfg->com_bus.i2c_dev;
    isp_drv_standby_sns_i2c_mul_reg(drv_ctx, standby_cfg, i2c_dev, -1);

    return;
}
#endif

static td_s32 isp_drv_standby_check_i2c_dev_is_invalid(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx,
    ot_isp_sns_regs_info *standby_cfg)
{
    td_s32 ret = TD_FAILURE;
#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    td_u32 i;
    td_bool switch_sensor_en = TD_FALSE;

    if (drv_ctx->dist_attr.distribute_en != TD_TRUE || !ckfn_vi_get_pipe_switch_sensor_en() ||
        call_vi_get_pipe_switch_sensor_en(vi_pipe, &switch_sensor_en) != TD_SUCCESS) {
        goto check_i2c_dev;
    }

    if (standby_cfg->sns_multi_num <= 0) {
        goto check_i2c_dev;
    }

    if (switch_sensor_en == TD_TRUE) {
        for (i = 0; i < standby_cfg->sns_multi_num; i++) {
            if (standby_cfg->com_bus_multi[i].i2c_dev == -1) {
                return TD_SUCCESS;
            }
        }
        return ret;
    } else {
        return (standby_cfg->com_bus_multi[0].i2c_dev == -1) ? TD_SUCCESS : TD_FAILURE;
    }
#endif

check_i2c_dev:
    return (standby_cfg->com_bus.i2c_dev == -1) ? TD_SUCCESS : TD_FAILURE;
}

td_s32 isp_drv_standby_i2c_data(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx, ot_isp_sns_regs_info *standby_cfg)
{
    if (isp_drv_standby_check_i2c_dev_is_invalid(vi_pipe, drv_ctx, standby_cfg) == TD_SUCCESS) {
        return TD_SUCCESS;
    }
    if (drv_ctx->bus_cb.pfn_isp_write_i2c_data == TD_NULL) {
        isp_warn_trace("pfn_isp_write_i2c_data is TD_NULL point!\n");
        return TD_FAILURE;
    }

#ifndef ISP_WRITE_I2C_THROUGH_MUL_REG
    isp_drv_standby_i2c_one_reg(vi_pipe, drv_ctx, standby_cfg);
#else
    isp_drv_standby_i2c_mul_reg(vi_pipe, drv_ctx, standby_cfg);
#endif

    return TD_SUCCESS;
}

static td_s32 isp_drv_standby_ssp_data(isp_drv_ctx *drv_ctx, ot_isp_sns_regs_info *standby_cfg)
{
    td_u32 i;
    td_s8 ssp_dev, ssp_cs;
    ot_isp_ssp_data *ssp_data = TD_NULL;

    ssp_dev = standby_cfg->com_bus.ssp_dev.bit4_ssp_dev;
    ssp_cs = standby_cfg->com_bus.ssp_dev.bit4_ssp_cs;
    if (ssp_dev == -1) {
        return TD_SUCCESS;
    }

    if (drv_ctx->bus_cb.pfn_isp_write_ssp_data == TD_NULL) {
        isp_warn_trace("pfn_isp_write_ssp_data is TD_NULL point!\n");
        return TD_FAILURE;
    }

    for (i = 0; i < standby_cfg->reg_num; i++) {
        ssp_data = &standby_cfg->ssp_data[i];
        drv_ctx->bus_cb.pfn_isp_write_ssp_data(ssp_dev, ssp_cs, ssp_data->dev_addr, ssp_data->dev_addr_byte_num,
            ssp_data->reg_addr, ssp_data->reg_addr_byte_num, ssp_data->data, ssp_data->data_byte_num);
    }

    return TD_SUCCESS;
}
#endif

#if (defined CONFIG_OT_SYS_KOL_SUPPORT) || (defined CONFIG_OT_VI_ISP_SLAVE_SUPPORT)
td_s32 isp_drv_reg_config_sensor_standby(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx)
{
    td_s32 ret;
    ot_isp_sns_regs_info *standby_cfg;
    isp_check_pipe_return(vi_pipe);
    isp_check_pointer_return(drv_ctx);

    standby_cfg = &drv_ctx->standby_cfg;
    if (standby_cfg->sns_type == OT_ISP_SNS_TYPE_I2C) {
        ret = isp_drv_standby_i2c_data(vi_pipe, drv_ctx, standby_cfg);
        isp_check_return(vi_pipe, ret, "isp_drv_standby_i2c_data");
    } else if (standby_cfg->sns_type == OT_ISP_SNS_TYPE_SSP) {
        ret = isp_drv_standby_ssp_data(drv_ctx, standby_cfg);
        isp_check_return(vi_pipe, ret, "isp_drv_standby_ssp_data");
    }
    return TD_SUCCESS;
}
#endif

#ifdef CONFIG_OT_VI_ISP_SLAVE_SUPPORT
static td_void isp_update_fps_status(isp_drv_ctx *drv_ctx, ot_vi_pipe stat_pipe);

td_s32 isp_drv_reg_config_sensor_restart(ot_vi_pipe vi_pipe)
{
    td_s32 ret;
    isp_drv_ctx *drv_ctx = TD_NULL;
    ot_isp_sns_regs_info *restart_cfg;

    isp_check_pipe_return(vi_pipe);
    drv_ctx = isp_drv_get_ctx(vi_pipe);
    isp_check_pointer_return(drv_ctx);

    restart_cfg = &drv_ctx->restart_cfg;
    if (restart_cfg->sns_type == OT_ISP_SNS_TYPE_I2C) {
        ret = isp_drv_standby_i2c_data(vi_pipe, drv_ctx, restart_cfg);
        isp_check_return(vi_pipe, ret, "isp_drv_standby_i2c_data");
    } else if (restart_cfg->sns_type == OT_ISP_SNS_TYPE_SSP) {
        ret = isp_drv_standby_ssp_data(drv_ctx, restart_cfg);
        isp_check_return(vi_pipe, ret, "isp_drv_standby_ssp_data");
    }
    return TD_SUCCESS;
}

td_void isp_drv_reset_wrap_dist_ctx(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx)
{
    drv_ctx->is_chg_fps_cfg = TD_FALSE;
    drv_ctx->is_chg_fps_done = TD_TRUE;
    drv_ctx->chg_fps_cnt = 0;
    if (vi_pipe == 0) {
        drv_ctx->wrap_first_frame_pipe = TD_TRUE;
    } else {
        drv_ctx->wrap_first_frame_pipe = TD_FALSE;
    }
    g_isp_wrap_need_restart = TD_FALSE;
    g_isp_wrap_fps_status = ISP_WRAP_FPS_END;
}
#endif

#ifdef CONFIG_OT_SYS_VI_WRAP_SUPPORT
static td_bool isp_drv_wrap_need_standby(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx)
{
    if (g_isp_wrap_fps_status == ISP_WRAP_FPS_START && drv_ctx->wrap_attr.slave_en == TD_TRUE &&
        drv_ctx->wrap_first_frame_pipe == TD_FALSE) {
        return TD_TRUE;
    } else {
        return TD_FALSE;
    }
    return TD_FALSE;
}

static td_bool isp_drv_wrap_need_restart(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx, td_u32 isp_int_status)
{
    if ((isp_int_status & FE_INT_FSTART) && g_isp_wrap_need_restart == TD_TRUE &&
        drv_ctx->wrap_first_frame_pipe == TD_TRUE && g_isp_wrap_fps_status == ISP_WRAP_FPS_STANDBY) {
        return TD_TRUE;
    } else {
        return TD_FALSE;
    }
    return TD_FALSE;
}

td_void isp_slave_wrap_reset_all_pipe_cfg(ot_vi_pipe vi_pipe)
{
    td_u8 i;
    isp_drv_ctx *drv_ctx;
    unsigned long flags = 0;
    osal_spinlock *isp_lock;

    drv_ctx = isp_drv_get_ctx(vi_pipe);
    if (drv_ctx->wrap_attr.slave_en == TD_FALSE) {
        return;
    }

    for (i = 0; i < OT_ISP_MAX_PHY_PIPE_NUM; ++i) {
        drv_ctx = isp_drv_get_ctx(i);
        isp_lock = isp_drv_get_lock(vi_pipe);
        osal_spin_lock_irqsave(isp_lock, &flags);
        drv_ctx->is_chg_fps_cfg = TD_FALSE;
        drv_ctx->is_chg_fps_done = TD_TRUE;
        drv_ctx->chg_fps_cnt = 0;
        osal_spin_unlock_irqrestore(isp_lock, &flags);
    }

    return;
}

static td_bool wrap_slave_is_time_cfg_slave(ot_vi_pipe vi_pipe)
{
    td_u8 i;
    isp_drv_ctx *drv_ctx;

    if (is_virt_pipe(vi_pipe)) {
        return TD_TRUE;
    }

    drv_ctx = isp_drv_get_ctx(vi_pipe);
    if (drv_ctx->wrap_attr.slave_en == TD_FALSE) {
        return TD_TRUE;
    }

    for (i = 0; i < OT_ISP_MAX_PHY_PIPE_NUM; ++i) {
        drv_ctx = isp_drv_get_ctx(i);
        if (drv_ctx->is_chg_fps_cfg == TD_FALSE) {
            return TD_FALSE;
        }
    }

    return TD_TRUE;
}

static td_void isp_drv_wrap_restart_all_pipe(ot_vi_pipe vi_pipe)
{
    td_u8 i;
    isp_drv_ctx *drv_ctx, *drv_ctx_tmp;

    drv_ctx = isp_drv_get_ctx(vi_pipe);
    isp_check_pointer_void_return(drv_ctx);
    if (drv_ctx->wrap_attr.slave_en == TD_FALSE) {
        return;
    }
    for (i = 0; i < OT_ISP_MAX_PHY_PIPE_NUM; ++i) {
        drv_ctx_tmp = isp_drv_get_ctx(i);
        isp_check_pointer_void_return(drv_ctx_tmp);
        if (drv_ctx_tmp->wrap_first_frame_pipe == TD_FALSE) {
            isp_drv_reg_config_sensor_restart(i);
        }
    }

    return;
}

td_void isp_drv_cfg_wrap_slave(ot_vi_pipe vi_pipe, td_u32 slave_dev, isp_sync_cfg_buf_node *cfg_node)
{
    isp_drv_ctx *drv_ctx;

    isp_check_no_phy_pipe_void_return(vi_pipe);
    drv_ctx = isp_drv_get_ctx(vi_pipe);
    if (drv_ctx->wrap_attr.slave_en == TD_FALSE) {
        return;
    }

    if (drv_ctx->wrap_first_frame_pipe == TD_FALSE) {
        g_isp_wrap_fps_status = ISP_WRAP_FPS_START;

        if (!ckfn_vi_set_pipe_wrap_slave_discard_flag()) {
            isp_err_trace("pipe %d check set slave wrap restore error \n", vi_pipe);
            return;
        }
        /* frame will be abnormal and need to discard */
        if (call_vi_set_pipe_wrap_slave_discard_flag(vi_pipe) != TD_SUCCESS) {
            isp_err_trace("pipe %d set slave wrap stop error \n", vi_pipe);
        }
    }

    if (wrap_slave_is_time_cfg_slave(vi_pipe) == TD_TRUE) {
        io_rw_pt_address(vicap_slave_hstime(slave_dev)) = cfg_node->sns_regs_info.slv_sync.slave_hs_time;
        io_rw_pt_address(vicap_slave_vscycle(slave_dev)) = cfg_node->sns_regs_info.slv_sync.slave_vs_cycle;
        io_rw_pt_address(vicap_slave_hscycle(slave_dev)) = cfg_node->sns_regs_info.slv_sync.slave_hs_cycle;
        io_rw_pt_address(vicap_slave_hsdlycle(slave_dev)) = cfg_node->sns_regs_info.slv_sync.slave_hs_dly_cyc;
        isp_info_trace("pipe %d hs time %u, vs cycle %u, hs cycle %u, hs dly cyc %u\n ",
            vi_pipe, cfg_node->sns_regs_info.slv_sync.slave_vs_time, cfg_node->sns_regs_info.slv_sync.slave_vs_cycle,
            cfg_node->sns_regs_info.slv_sync.slave_hs_cycle, cfg_node->sns_regs_info.slv_sync.slave_hs_dly_cyc);

        isp_slave_wrap_reset_all_pipe_cfg(vi_pipe);
        g_isp_wrap_need_restart = TD_TRUE;
    }
    cfg_node->sns_regs_info.slv_sync.update = TD_FALSE;
}

static td_void wrap_slave_set_pipe_cfg_status(ot_vi_pipe vi_pipe)
{
    unsigned long flags = 0;
    isp_drv_ctx *drv_ctx;
    osal_spinlock *isp_lock;

    drv_ctx = isp_drv_get_ctx(vi_pipe);
    isp_check_pointer_void_return(drv_ctx);

    isp_lock = isp_drv_get_lock(vi_pipe);
    osal_spin_lock_irqsave(isp_lock, &flags);
    if (drv_ctx->wrap_attr.slave_en == TD_TRUE) {
        drv_ctx->is_chg_fps_cfg = TD_TRUE;
    }

    osal_spin_unlock_irqrestore(isp_lock, &flags);
}
#endif

td_void isp_drv_dist_trans_pipe(ot_vi_pipe *pipe)
{
#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    isp_drv_ctx *ctx = TD_NULL;
    isp_check_pointer_void_return(pipe);

    ctx = isp_drv_get_ctx(*pipe);
    if (ctx->dist_attr.distribute_en == TD_TRUE) {
        *pipe = ctx->dist_attr.pipe_id[0];
    }
#endif
}

#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
static td_void isp_drv_dist_restart_all_pipe(ot_vi_pipe vi_pipe)
{
    td_u8 i, j;
    isp_drv_ctx *drv_ctx;
    vi_distribute_attr dist_attr = {0};
    td_bool single_mode = TD_FALSE;
    drv_ctx = isp_drv_get_ctx(vi_pipe);
    isp_check_pointer_void_return(drv_ctx);
    if (drv_ctx->dist_attr.distribute_en == TD_FALSE) {
        return;
    }
    if (!ckfn_vi_get_distribute_attr() || call_vi_get_distribute_attr(vi_pipe, &dist_attr) != TD_SUCCESS) {
        isp_err_trace("pipe %d get vi distribute attr error\n", vi_pipe);
        return;
    }

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
    isp_drv_get_single_mode(vi_pipe, &single_mode);
#endif
    if (single_mode == TD_TRUE) {
        return;
    }

    if (dist_attr.grp_share_vs == TD_FALSE) {
        for (j = 0; j < OT_VI_MAX_DISTRIBUTE_PIPE_NUM; ++j) {
            isp_drv_reg_config_sensor_restart(drv_ctx->dist_attr.pipe_id[j]);
        }

        return;
    }

    for (i = 0; i < OT_ISP_MAX_PHY_PIPE_NUM; ++i) {
        drv_ctx = isp_drv_get_ctx(i);
        isp_check_pointer_void_return(drv_ctx);
        for (j = 0; j < OT_VI_MAX_DISTRIBUTE_PIPE_NUM; ++j) {
            isp_drv_reg_config_sensor_restart(drv_ctx->dist_attr.pipe_id[j]);
        }
    }
    return;
}

static td_bool dist_is_time_cfg_slave(ot_vi_pipe vi_pipe)
{
    td_u8 i, j;
    isp_drv_ctx *drv_ctx;
    isp_drv_ctx *tmp_drv_ctx;
    vi_distribute_attr dist_attr = {0};

    tmp_drv_ctx = isp_drv_get_ctx(vi_pipe);
    if (tmp_drv_ctx->dist_attr.distribute_en == TD_FALSE) {
        return TD_TRUE;
    }

    if (!ckfn_vi_get_distribute_attr() || call_vi_get_distribute_attr(vi_pipe, &dist_attr) != TD_SUCCESS) {
        isp_err_trace("pipe %d get vi distribute attr error\n", vi_pipe);
        return TD_FALSE;
    }

    if (dist_attr.grp_share_vs == TD_FALSE) {
        for (j = 0; j < OT_VI_MAX_DISTRIBUTE_PIPE_NUM; ++j) {
            drv_ctx = isp_drv_get_ctx(tmp_drv_ctx->dist_attr.pipe_id[j]);
            if (drv_ctx->is_chg_fps_cfg == TD_FALSE) {
                return TD_FALSE;
            }
        }

        return TD_TRUE;
    }

    for (i = 0; i < OT_ISP_MAX_PHY_PIPE_NUM; ++i) {
        tmp_drv_ctx = isp_drv_get_ctx(i);
        for (j = 0; j < OT_VI_MAX_DISTRIBUTE_PIPE_NUM; ++j) {
            drv_ctx = isp_drv_get_ctx(tmp_drv_ctx->dist_attr.pipe_id[j]);
            if (drv_ctx->is_chg_fps_cfg == TD_FALSE) {
                return TD_FALSE;
            }
        }
    }

    return TD_TRUE;
}

td_void isp_dist_reset_all_pipe_cfg(ot_vi_pipe vi_pipe)
{
    td_u8 i, j;
    isp_drv_ctx *drv_ctx;
    isp_drv_ctx *tmp_drv_ctx;
    vi_distribute_attr dist_attr = {0};
    unsigned long flags = 0;
    ot_vi_pipe tmp_pipe;
    osal_spinlock *isp_lock;

    tmp_drv_ctx = isp_drv_get_ctx(vi_pipe);
    if (tmp_drv_ctx->dist_attr.distribute_en == TD_FALSE) {
        return;
    }

    if (!ckfn_vi_get_distribute_attr() || call_vi_get_distribute_attr(vi_pipe, &dist_attr) != TD_SUCCESS) {
        isp_err_trace("pipe %d get vi distribute attr error\n", vi_pipe);
        return;
    }

    if (dist_attr.grp_share_vs == TD_FALSE) {
        for (j = 0; j < OT_VI_MAX_DISTRIBUTE_PIPE_NUM; ++j) {
            tmp_pipe = tmp_drv_ctx->dist_attr.pipe_id[j];
            drv_ctx = isp_drv_get_ctx(tmp_pipe);
            isp_lock = isp_drv_get_lock(tmp_pipe);
            osal_spin_lock_irqsave(isp_lock, &flags);
            drv_ctx->is_chg_fps_cfg = TD_FALSE;
            drv_ctx->is_chg_fps_done = TD_TRUE;
            drv_ctx->chg_fps_cnt = 0;
            osal_spin_unlock_irqrestore(isp_lock, &flags);
        }
    } else {
        for (i = 0; i < OT_ISP_MAX_PHY_PIPE_NUM; ++i) {
            tmp_drv_ctx = isp_drv_get_ctx(i);
            for (j = 0; j < OT_VI_MAX_DISTRIBUTE_PIPE_NUM; ++j) {
                tmp_pipe = tmp_drv_ctx->dist_attr.pipe_id[j];
                drv_ctx = isp_drv_get_ctx(tmp_pipe);
                isp_lock = isp_drv_get_lock(tmp_pipe);
                osal_spin_lock_irqsave(isp_lock, &flags);
                drv_ctx->is_chg_fps_cfg = TD_FALSE;
                drv_ctx->is_chg_fps_done = TD_TRUE;
                drv_ctx->chg_fps_cnt = 0;
                osal_spin_unlock_irqrestore(isp_lock, &flags);
            }
        }
    }

    return;
}

static td_void dist_sync_slave(ot_vi_pipe vi_pipe)
{
    vi_distribute_attr dist_attr = {0};

    if (!ckfn_vi_get_distribute_attr() || call_vi_get_distribute_attr(vi_pipe, &dist_attr) != TD_SUCCESS) {
        isp_err_trace("pipe %d get vi distribute attr error\n", vi_pipe);
        return ;
    }
    // sync slave
    io_rw_pt_address(vicap_slave_sync) = (1 << dist_attr.slave_mode_time);
    io_rw_pt_address(vicap_slave_sync) = 0;
}

static td_void dist_set_pipe_cfg_status(ot_vi_pipe vi_pipe)
{
    unsigned long flags = 0;
    isp_drv_ctx *drv_ctx;
    osal_spinlock *isp_lock;
    drv_ctx = isp_drv_get_ctx(vi_pipe);

    isp_lock = isp_drv_get_lock(vi_pipe);
    osal_spin_lock_irqsave(isp_lock, &flags);
    if (drv_ctx->dist_attr.distribute_en == TD_TRUE) {
        drv_ctx->is_chg_fps_cfg = TD_TRUE;
    }

    osal_spin_unlock_irqrestore(isp_lock, &flags);
}

td_void isp_drv_cfg_dist_slave(ot_vi_pipe vi_pipe, td_u32 slave_dev, isp_sync_cfg_buf_node *cfg_node)
{
    isp_drv_ctx *drv_ctx;

    drv_ctx = isp_drv_get_ctx(vi_pipe);
    if (drv_ctx->dist_attr.distribute_en == TD_FALSE) {
        return;
    }

    if (!ckfn_vi_set_distribute_stop_send()) {
        isp_err_trace("pipe %d set distribute error\n", vi_pipe);
        return;
    }

    if (call_vi_set_distribute_stop_send(vi_pipe) != TD_SUCCESS) {
        isp_err_trace("pipe %d set distribute stop error\n", vi_pipe);
        return;
    }
    isp_drv_reg_config_sensor_standby(vi_pipe, drv_ctx);
    if (dist_is_time_cfg_slave(vi_pipe) == TD_TRUE) {
        io_rw_pt_address(vicap_slave_hstime(slave_dev)) = cfg_node->sns_regs_info.slv_sync.slave_hs_time;
        io_rw_pt_address(vicap_slave_vscycle(slave_dev)) = cfg_node->sns_regs_info.slv_sync.slave_vs_cycle;
        io_rw_pt_address(vicap_slave_hscycle(slave_dev)) = cfg_node->sns_regs_info.slv_sync.slave_hs_cycle;
        io_rw_pt_address(vicap_slave_hsdlycle(slave_dev)) = cfg_node->sns_regs_info.slv_sync.slave_hs_dly_cyc;

        isp_info_trace("pipe %d vs cycle %u  slave_hs_time %u  cycle %u \n ",
            vi_pipe, cfg_node->sns_regs_info.slv_sync.slave_vs_cycle,
            cfg_node->sns_regs_info.slv_sync.slave_hs_time, cfg_node->sns_regs_info.slv_sync.slave_hs_cycle);

        dist_sync_slave(vi_pipe);

        if (!ckfn_vi_set_distribute_restore_send()) {
            isp_err_trace("pipe %d set distribute stop restore error\n", vi_pipe);
            return;
        }
        if (call_vi_set_distribute_restore_send(vi_pipe) != TD_SUCCESS) {
            isp_err_trace("pipe %d set distribute stop restore error\n", vi_pipe);
            return;
        }

        isp_dist_reset_all_pipe_cfg(vi_pipe);
        isp_drv_dist_restart_all_pipe(vi_pipe);
    }
    cfg_node->sns_regs_info.slv_sync.update = TD_FALSE;
}

/* run + dist calculate sync index */
td_void isp_drv_dist_get_sync_index(const isp_drv_ctx *drv_ctx, td_u8 *index)
{
    if (*index == 0) {
        return;
    }

    if (drv_ctx->dist_attr.distribute_en == TD_TRUE) {
        *index = *index - 1;
    }
    return;
}

/* runbe + dist calculate sync index */
td_void isp_drv_dist_get_target_cfg_num(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx, td_u32 *target_cfg_num)
{
    td_s32 ret;
    td_bool distribute_en = TD_FALSE;
    td_bool low_delay_en = TD_FALSE;
    distribute_en = drv_ctx->dist_attr.distribute_en;

    if (*target_cfg_num == 0) {
        return;
    }

    ret = isp_drv_get_pipe_low_delay_en(vi_pipe, &low_delay_en);
    if (ret != TD_SUCCESS) {
        isp_warn_trace("ISP[%d] Get pipe_low_delay_en_attr failed !!!", vi_pipe);
        return;
    }

    if (distribute_en == TD_TRUE &&
        (low_delay_en == TD_FALSE || drv_ctx->frame_int_attr.interrupt_type == OT_FRAME_INTERRUPT_START)) {
        *target_cfg_num = *target_cfg_num - 1;
    }
    return;
}
#endif

td_void isp_dist_trans_ctx(ot_vi_pipe phy_pipe, td_u32 vicap_int_status, isp_drv_ctx **drv_ctx)
{
#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    td_u32 raw_int = 0;
    ot_vi_pipe stat_pipe;
    isp_drv_ctx *phy_drv_ctx = TD_NULL;
    vi_distribute_attr dist_attr = {0};
    ot_vi_pipe working_pipe;

    phy_drv_ctx = isp_drv_get_ctx(phy_pipe);
    if (phy_drv_ctx->dist_attr.distribute_en == TD_FALSE) {
        return;
    }

    if ((isp_get_mask_is_open(phy_pipe) == TD_TRUE) && isp_is_chn_int(phy_pipe, vicap_int_status)) {
        raw_int = isp_drv_get_ch_int_status(phy_pipe);
    }

    if ((raw_int & ISP_INT_FE_FSTART) != 0) {
        if (!ckfn_vi_get_distribute_working_id()) {
            isp_err_trace("get vi distribute attr error\n");
            return;
        }

        if (!ckfn_vi_get_distribute_attr()) {
            isp_err_trace("get vi distribute attr error\n");
            return;
        }

        working_pipe = call_vi_get_distribute_working_id(phy_pipe, TD_FALSE);
        if (call_vi_get_distribute_attr(phy_pipe, &dist_attr) != TD_SUCCESS) {
            isp_err_trace("pipe %d get vi distribute attr error\n", phy_pipe);
            return;
        }

        if (is_virt_pipe(dist_attr.pipe_id[0]) || !is_virt_pipe(dist_attr.pipe_id[1]) ||
            (working_pipe != dist_attr.pipe_id[0] && working_pipe != dist_attr.pipe_id[1])) {
            isp_err_trace("pipe[%d] dist pipe_id[%d, %d] work pipe %d error\n", phy_pipe,
                dist_attr.pipe_id[0], dist_attr.pipe_id[1], working_pipe);
            return;
        }

        stat_pipe = (working_pipe == dist_attr.pipe_id[0] ? dist_attr.pipe_id[0] : dist_attr.pipe_id[1]);

        phy_drv_ctx->dist_proc_pipe = stat_pipe ;
        *drv_ctx = isp_drv_get_ctx(phy_drv_ctx->dist_proc_pipe);
        (*drv_ctx)->dist_proc_pipe = stat_pipe;

        isp_update_fps_status((*drv_ctx), stat_pipe);
    }

    *drv_ctx = isp_drv_get_ctx(phy_drv_ctx->dist_proc_pipe);
#endif
}

td_void isp_dist_clear_int(ot_vi_pipe phy_pipe, td_u32 vicap_int_status)
{
#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    td_u32 raw_int = 0;
    td_u32 port_int = 0;
    isp_drv_ctx *phy_drv_ctx = TD_NULL;
    phy_drv_ctx = isp_drv_get_ctx(phy_pipe);
    if (phy_drv_ctx->dist_attr.distribute_en == TD_FALSE) {
        return;
    }

    if (isp_is_fe_int_valid(phy_pipe, vicap_int_status)) {
        raw_int = isp_drv_get_isp_fe_int_status(phy_pipe);
    }

    if (raw_int) {
        io_rw_fe_address(phy_pipe, ISP_INT_FE) = raw_int;
    }

    if (isp_is_port_int_valid(phy_drv_ctx->wdr_attr.vi_dev, vicap_int_status)) {
        port_int = isp_drv_get_pt_int_status(phy_drv_ctx->wdr_attr.vi_dev);
    }

    if (port_int) {
        io_rw_pt_address(vi_pt_base(phy_drv_ctx->wdr_attr.vi_dev) + VI_PT_INT) = port_int;
    }
#endif
    return;
}


#ifdef CONFIG_OT_VI_ISP_SLAVE_SUPPORT
static td_void isp_update_fps_status(isp_drv_ctx *drv_ctx, ot_vi_pipe stat_pipe)
{
    unsigned long flags = 0;

    osal_spin_lock_irqsave(isp_drv_get_lock(stat_pipe), &flags);
    if (drv_ctx->is_chg_fps_done == TD_FALSE) {
        drv_ctx->chg_fps_cnt++;
    }
    osal_spin_unlock_irqrestore(isp_drv_get_lock(stat_pipe), &flags);

    if (drv_ctx->chg_fps_cnt > DIST_FPS_WAIT_CNT) {
        isp_dist_reset_all_pipe_cfg(stat_pipe);
        isp_slave_wrap_reset_all_pipe_cfg(stat_pipe);
    }
}
#endif

td_void isp_slave_wrap_update_fps_status(ot_vi_pipe phy_pipe, td_u32 vicap_int_status)
{
#ifdef CONFIG_OT_SYS_VI_WRAP_SUPPORT
    td_u32 raw_int = 0;
    isp_drv_ctx *phy_drv_ctx = TD_NULL;

    phy_drv_ctx = isp_drv_get_ctx(phy_pipe);
    isp_check_pointer_void_return(phy_drv_ctx);
    if (phy_drv_ctx->wrap_attr.slave_en == TD_FALSE) {
        return;
    }

    if ((isp_get_mask_is_open(phy_pipe) == TD_TRUE) && isp_is_chn_int(phy_pipe, vicap_int_status)) {
        raw_int = isp_drv_get_ch_int_status(phy_pipe);
    }

    if ((raw_int & ISP_INT_FE_FSTART) != 0) {
        isp_update_fps_status(phy_drv_ctx, phy_pipe);
    }
#endif
}

td_void isp_drv_dist_trans_int_process(ot_vi_pipe phy_pipe, ot_vi_pipe *vi_pipe, isp_drv_ctx **drv_ctx)
{
#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    isp_drv_ctx *phy_drv_ctx = TD_NULL;

    phy_drv_ctx = isp_drv_get_ctx(phy_pipe);
    if (phy_drv_ctx->dist_attr.distribute_en == TD_FALSE) {
        return;
    }

    *drv_ctx = isp_drv_get_ctx(phy_drv_ctx->dist_proc_pipe);
    *vi_pipe = phy_drv_ctx->dist_proc_pipe;
#else
    ot_unused(phy_pipe);
    ot_unused(vi_pipe);
    ot_unused(drv_ctx);

#endif
}

#ifdef CONFIG_OT_SYS_KOL_SUPPORT
isp_fe_reg_type g_fe_reg_mem[OT_ISP_MAX_FE_PIPE_NUM];
td_u32 g_fe_ae_weight[ISP_FE_WEIGHT_NUM];

#define RECORD_REG_PARTS  8
td_u32 g_need_record_reg[RECORD_REG_PARTS][2] = {{0x100, 0x1F0}, {0x820, 0x8A4}, /* 8 parts reg addr */
    {0x110C, 0x1114}, {0x1d04, 0x1d20}, {0x1f04, 0x1f20}, {0x280c, 0x2814}, {0x2840, 0x2878}, {0xb10c, 0xb114}};

#define SALVE_MODE_REG_NUM  8
static td_u32 g_slave_mode_reg[SALVE_MODE_REG_NUM] = {0x0, 0x4, 0x8, 0xc, 0x18, 0x1c, 0x20, 0x2c};
static td_u32 g_slave_mode_reg_mem[CAP_SLAVE_MAX_NUM][SALVE_MODE_REG_NUM];
static td_u32 g_slave_mode_time_sel;

td_void isp_clear_kol_int_num(ot_vi_pipe vi_pipe)
{
    td_s32 ret;
#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    vi_distribute_attr attr_tmp = { 0 };
    ot_vi_pipe slave_pipe;
#endif
    isp_drv_ctx *drv_ctx = TD_NULL;
    isp_check_pipe_void_return(vi_pipe);
    drv_ctx = isp_drv_get_ctx(vi_pipe);
    ret = memset_s(drv_ctx->kol_int_info.kol_int_num, sizeof(drv_ctx->kol_int_info.kol_int_num), 0,
        sizeof(drv_ctx->kol_int_info.kol_int_num));
    isp_check_eok_void(ret);
    drv_ctx->kol_int_info.kol_frame_num = 0;
#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    if (ckfn_vi_get_distribute_attr()) {
        ret = call_vi_get_distribute_attr(vi_pipe, &attr_tmp);
        if (ret != TD_SUCCESS) {
            isp_err_trace("pipe[%d] vi_get_dist_attr error\n", vi_pipe);
            return;
        }
        if (attr_tmp.distribute_en) {
            slave_pipe = attr_tmp.pipe_id[1];
            isp_check_pipe_void_return(slave_pipe);
            drv_ctx = isp_drv_get_ctx(slave_pipe);
            ret = memset_s(drv_ctx->kol_int_info.kol_int_num, sizeof(drv_ctx->kol_int_info.kol_int_num), 0,
                sizeof(drv_ctx->kol_int_info.kol_int_num));
            isp_check_eok_void(ret);
            drv_ctx->kol_int_info.kol_frame_num = 0;
        }
    }
#endif
}

td_s32 isp_suspend(void *private_data)
{
    td_s32 vi_pipe, slave_id, j;
    td_u32 i;
    isp_drv_ctx *drv_ctx = TD_NULL;
    td_u8 *src_reg_addr = TD_NULL;
    td_u8 *dst_reg_addr = TD_NULL;
    td_u8 *slv_reg_addr = TD_NULL;
    ot_unused(private_data);

    for (vi_pipe = 0; vi_pipe < OT_ISP_MAX_FE_PIPE_NUM; vi_pipe++) {
        drv_ctx = isp_drv_get_ctx(vi_pipe);
        if (drv_ctx->mem_init != TD_TRUE) {
            continue;
        }
        dst_reg_addr = (td_u8 *)&g_fe_reg_mem[vi_pipe];
        src_reg_addr = (td_u8 *)isp_drv_get_ispfe_base_va(vi_pipe);
        isp_check_pointer_return(src_reg_addr);
        for (j = 0; j < RECORD_REG_PARTS; j++) {
            for (i = g_need_record_reg[j][0]; i <= g_need_record_reg[j][1]; i += 4) { /* 4 byte */
                *(td_u32 *)(dst_reg_addr + i) = *(td_u32 *)(src_reg_addr + i);
            }
        }

        isp_drv_get_fe_ae_weight(vi_pipe, g_fe_ae_weight, ISP_FE_WEIGHT_NUM);
        isp_drv_set_int_enable(vi_pipe, TD_FALSE);
    }

    src_reg_addr = (td_u8 *)isp_drv_get_reg_vicap_base_va();
    isp_check_pointer_return(src_reg_addr);
    g_slave_mode_time_sel = *(td_u32 *)(src_reg_addr + (SLAVE_MODE_REG_BASE - CAP_REG_BASE));
    for (slave_id = 0; slave_id < CAP_SLAVE_MAX_NUM; slave_id++) {
        slv_reg_addr = src_reg_addr + (cap_slave_reg_base(slave_id) - CAP_REG_BASE);
        for (i = 0; i < SALVE_MODE_REG_NUM; i++) {
            g_slave_mode_reg_mem[slave_id][i] = *(td_u32 *)(slv_reg_addr + g_slave_mode_reg[i]);
        }
    }
    return TD_SUCCESS;
}

td_s32 isp_resume(void *private_data)
{
    td_s32 vi_pipe, slave_id, j;
    td_u32 i;
    isp_drv_ctx *drv_ctx = TD_NULL;
    volatile td_u8 *src_reg_addr = TD_NULL;
    volatile td_u8 *dst_reg_addr = TD_NULL;
    volatile td_u8 *slv_reg_addr = TD_NULL;

    ot_unused(private_data);

    dst_reg_addr = (td_u8 *)isp_drv_get_reg_vicap_base_va();
    isp_check_pointer_return(dst_reg_addr);
    for (slave_id = 0; slave_id < CAP_SLAVE_MAX_NUM; slave_id++) {
        slv_reg_addr = dst_reg_addr + (cap_slave_reg_base(slave_id) - CAP_REG_BASE);
        for (i = 0; i < SALVE_MODE_REG_NUM; i++) {
            *(td_u32 *)(slv_reg_addr + g_slave_mode_reg[i]) = g_slave_mode_reg_mem[slave_id][i];
        }
    }
    *(td_u32 *)(dst_reg_addr + (SLAVE_MODE_REG_BASE - CAP_REG_BASE)) = g_slave_mode_time_sel;
    *(td_u32 *)(dst_reg_addr + (SLAVE_MODE_REG_SYNC - CAP_REG_BASE)) = (0x1 << CAP_SLAVE_MAX_NUM) - 1;
    *(td_u32 *)(dst_reg_addr + (SLAVE_MODE_REG_SYNC - CAP_REG_BASE)) = 0x0;

    for (vi_pipe = 0; vi_pipe < OT_ISP_MAX_FE_PIPE_NUM; vi_pipe++) {
        drv_ctx = isp_drv_get_ctx(vi_pipe);
        if (drv_ctx->mem_init != TD_TRUE) {
            continue;
        }
        src_reg_addr = (td_u8 *)&g_fe_reg_mem[vi_pipe];
        dst_reg_addr = (td_u8 *)isp_drv_get_ispfe_base_va(vi_pipe);
        isp_check_pointer_return(dst_reg_addr);
        for (j = 0; j < RECORD_REG_PARTS; j++) {
            for (i = g_need_record_reg[j][0]; i <= g_need_record_reg[j][1]; i += 4) { /* 4 byte */
                *(td_u32 *)(dst_reg_addr + i) = *(td_u32 *)(src_reg_addr + i);
            }
        }
        isp_drv_set_fe_ae_weight(vi_pipe, g_fe_ae_weight, ISP_FE_WEIGHT_NUM);
        isp_clear_kol_int_num(vi_pipe);
        isp_drv_set_int_enable(vi_pipe, TD_TRUE);
    }
    return TD_SUCCESS;
}

osal_pmops g_isp_pm_ops = {
    .pm_suspend = isp_suspend,
    .pm_resume = isp_resume,
};

osal_pmops* isp_drv_get_pm_ops(td_void)
{
    return &g_isp_pm_ops;
}
#endif


td_void isp_drv_slave_standby_sensor(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx)
{
    ot_vi_pipe vi_pipe_dist = vi_pipe;
    td_bool single_mode = TD_FALSE;
    isp_drv_ctx *drv_ctx_dist;
    td_s32 ret;

    drv_ctx_dist = drv_ctx;
#ifdef CONFIG_OT_VI_DISTRIBUTE_GRP
    if (drv_ctx->dist_attr.distribute_en == TD_TRUE && ckfn_vi_get_distribute_working_id()) {
        vi_pipe_dist = call_vi_get_distribute_working_id(vi_pipe, TD_TRUE);
        isp_check_pipe_void_return(vi_pipe_dist);
        drv_ctx_dist = isp_drv_get_ctx(vi_pipe_dist);
    }
#else
    ot_unused(drv_ctx_dist);
    ot_unused(vi_pipe_dist);
#endif

#if defined(CONFIG_OT_SYS_KOL_SUPPORT) || defined(CONFIG_OT_SYS_VI_WRAP_SUPPORT)
    isp_drv_get_single_mode(vi_pipe_dist, &single_mode);
    if (single_mode || drv_ctx_dist->vd_standby_end == TD_FALSE) {
        ret = isp_drv_reg_config_sensor_standby(vi_pipe_dist, drv_ctx_dist);
        isp_check_ret_continue(vi_pipe_dist, ret, "isp_drv_reg_config_sensor_standby");
    } else if (isp_drv_wrap_need_standby(vi_pipe, drv_ctx) == TD_TRUE) {
        g_isp_wrap_fps_status = ISP_WRAP_FPS_STANDBY;
        ret = isp_drv_reg_config_sensor_standby(vi_pipe, drv_ctx);
        isp_check_ret_continue(vi_pipe, ret, "isp_drv_reg_config_sensor_standby");
    }
#else
    ot_unused(ret);
    ot_unused(single_mode);
#endif
}

td_void isp_drv_slave_restart_sensor(ot_vi_pipe vi_pipe, isp_drv_ctx *drv_ctx, td_u32 isp_int_status)
{
#ifdef  CONFIG_OT_VI_ISP_SLAVE_SUPPORT
    if (isp_drv_wrap_need_restart(vi_pipe, drv_ctx, isp_int_status) == TD_TRUE) {
        isp_drv_wrap_restart_all_pipe(vi_pipe);
        g_isp_wrap_need_restart = TD_FALSE;
        g_isp_wrap_fps_status = ISP_WRAP_FPS_END;
    }
#endif
}

td_void isp_drv_cfg_vs_slave(ot_vi_pipe vi_pipe, td_u32 slave_dev, isp_sync_cfg_buf_node *cfg_node)
{
#ifdef CONFIG_OT_VI_ISP_SLAVE_SUPPORT
    dist_set_pipe_cfg_status(vi_pipe);
    wrap_slave_set_pipe_cfg_status(vi_pipe);

    if (dist_is_time_cfg_slave(vi_pipe) == TD_TRUE && wrap_slave_is_time_cfg_slave(vi_pipe) == TD_TRUE) {
        io_rw_pt_address(vicap_slave_vstime(slave_dev)) = cfg_node->sns_regs_info.slv_sync.slave_vs_time;
        isp_info_trace("pipe %d vs time %u \n ", vi_pipe, cfg_node->sns_regs_info.slv_sync.slave_vs_time);
    }
    isp_drv_cfg_dist_slave(vi_pipe, slave_dev, cfg_node);
    isp_drv_cfg_wrap_slave(vi_pipe, slave_dev, cfg_node);
#endif
}
