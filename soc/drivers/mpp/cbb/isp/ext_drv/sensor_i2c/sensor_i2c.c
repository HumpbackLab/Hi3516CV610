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
#include <linux/i2c.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include "ot_i2c.h"
#include "isp_ext.h"
#include "securec.h"
#include "sensor_i2c_hal.h"
#include "ot_debug.h"

#define I2C_DEV_FILE_NUM 16
static int g_fd[I2C_MAX_NUM] = { [0 ... I2C_MAX_NUM - 1] = -1 };

#define i2c_err_trace(fmt, ...) \
    OT_ERR_TRACE(OT_ID_ISP, "[Func]:%s [Line]:%d [Info]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)


#ifndef ISP_WRITE_I2C_THROUGH_MUL_REG

static td_s32 sensor_i2c_write_user(td_u8 i2c_dev, td_u8 dev_addr, td_u32 reg_addr,
    td_u32 reg_addr_num, td_u32 data, td_u32 data_byte_num)
{
    unsigned char tmp_buf[8]; /* tmp buf size 8 */
    int ret;
    int idx = 0;

    if (i2c_dev >= I2C_MAX_NUM) {
        return TD_FAILURE;
    }

    /* reg_addr config */
    if (reg_addr_num == 1) {
        tmp_buf[idx++] = reg_addr & 0xff;
    } else {
        tmp_buf[idx++] = (reg_addr >> 8) & 0xff; /* reg_addr shift by 8 */
        tmp_buf[idx++] = reg_addr & 0xff;
    }

    /* data config */
    if (data_byte_num == 1) {
        tmp_buf[idx++] = data & 0xff;
    } else {
        tmp_buf[idx++] = (data >> 8) & 0xff; /* reg_addr shift by 8 */
        tmp_buf[idx++] = data & 0xff;
    }

    ret = ioctl(g_fd[i2c_dev], OT_I2C_SLAVE_FORCE, (dev_addr >> 1));
    if (ret < 0) {
        printf("[%s:%d] OT_I2C_SLAVE_FORCE error! dev: %d, fd: %d.\n", __FUNCTION__, __LINE__, i2c_dev, g_fd[i2c_dev]);
        return -1;
    }

    ret = write(g_fd[i2c_dev], tmp_buf, idx);
    if (ret < 0) {
        printf("[%s:%d] I2C_WRITE error! dev: %d, fd: %d.\n", __FUNCTION__, __LINE__, i2c_dev, g_fd[i2c_dev]);
        return -1;
    }

    return 0;
}

static td_s32 ot_sensor_i2c_write(td_u8 i2c_dev, td_u8 dev_addr, td_u32 reg_addr,
    td_u32 reg_addr_num, td_u32 data, td_u32 data_byte_num)
{
    return sensor_i2c_write_user(i2c_dev, dev_addr, reg_addr, reg_addr_num, data, data_byte_num);
}
#else
static int sensor_i2c_write_user(unsigned char i2c_dev, unsigned char dev_addr, signed char* data_buf,
    unsigned char data_buf_len, unsigned char data_len, unsigned int reg_addr_num, unsigned int data_byte_num)
{
    td_s32 ret;
    struct i2c_msg i2c_msg_send;
    td_u32 arg = 0;
    if (data_buf == TD_NULL) {
        return TD_FAILURE;
    }
    if (data_len >= data_buf_len) {
        return TD_FAILURE;
    }
    if (i2c_dev >= I2C_MAX_NUM) {
        return TD_FAILURE;
    }
    ret = ioctl(g_fd[i2c_dev], OT_I2C_SLAVE_FORCE, (dev_addr >> 1));
    if (ret != 0) {
        printf("[%s:%d] OT_I2C_SLAVE_FORCE error:0x%x! dev: %d, fd: %d.\n", __FUNCTION__, __LINE__, ret, i2c_dev,
            g_fd[i2c_dev]);
        return TD_FAILURE;
    }

    if (reg_addr_num == 4 && data_byte_num == 4) {
        unsigned int pair_len = reg_addr_num + data_byte_num;
        unsigned int off = 0;
        while (off + pair_len <= data_len) {
            ret = write(g_fd[i2c_dev], data_buf + off, pair_len);
            ret = write(g_fd[i2c_dev], data_buf + off, pair_len);
            if (ret != (int)pair_len) {
                printf("[%s:%d] I2C_WRITE(4byte) error! ret:%d, dev: %d, fd: %d.\n",
                    __FUNCTION__, __LINE__, ret, i2c_dev, g_fd[i2c_dev]);
                return TD_FAILURE;
            }
                printf("[%s:%d] I2C_WRITE(4byte) error! dev: %d, fd: %d.\n",
                    __FUNCTION__, __LINE__, i2c_dev, g_fd[i2c_dev]);
                return TD_FAILURE;
            }
            off += pair_len;
        }
        return TD_SUCCESS;
    }

    if (data_byte_num == 2) { /* 2 byte */
        arg |= OT_I2C_16BIT_DATA;
    }
    if (reg_addr_num == 2) { /* 2 byte */
        arg |= OT_I2C_16BIT_REG;
    }
    ret = ioctl(g_fd[i2c_dev], OT_I2C_CONFIG_FLAGS, arg);
    if (ret != 0) {
        printf("set client flags failed, ret:0x%x\n", ret);
        return TD_FAILURE;
    }

    i2c_msg_send.addr = dev_addr;
    i2c_msg_send.flags = 0;
    i2c_msg_send.len = data_len;
    i2c_msg_send.buf = (td_u8 *)data_buf;
    ret = ioctl(g_fd[i2c_dev], OT_I2C_CONFIG_MUL_REG, &i2c_msg_send);
    if (ret < 0) {
        printf("[%s:%d] I2C_WRITE error:0x%x! dev: %d, fd: %d.\n", __FUNCTION__, __LINE__, ret, i2c_dev, g_fd[i2c_dev]);
        return TD_FAILURE;
    }
    return TD_SUCCESS;
}

static td_s32 ot_sensor_i2c_write(td_u8 i2c_dev, td_u8 dev_addr, td_s8* data_buf,
    td_u8 data_buf_len, td_u8 data_len, td_u32 reg_addr_num, td_u32 data_byte_num)
{
return sensor_i2c_write_user(i2c_dev, dev_addr, data_buf, data_buf_len, data_len, reg_addr_num, data_byte_num);

}
#endif

static td_s32 ot_dev_isp_unregister(td_void)
{
    td_s32 i;
    isp_bus_callback bus_cb = {0};

    bus_cb.pfn_isp_write_i2c_data = TD_NULL;
    if (ckfn_isp() && (ckfn_isp_register_bus_callback())) {
        for (i = 0; i < ISP_MAX_DEV; i++) {
            call_isp_register_bus_callback(i, ISP_BUS_TYPE_I2C, &bus_cb);
        }
    } else {
        i2c_err_trace("unregister i2c_write_callback to isp failed, ot_i2c exit is failed!\n");
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_s32 ot_dev_isp_register(td_void)
{
    td_s32 i, ret;
    isp_bus_callback bus_cb = {0};

    bus_cb.pfn_isp_write_i2c_data = ot_sensor_i2c_write;
    if (ckfn_isp() && (ckfn_isp_register_bus_callback())) {
        for (i = 0; i < ISP_MAX_DEV; i++) {
            ret = call_isp_register_bus_callback(i, ISP_BUS_TYPE_I2C, &bus_cb);
            if (ret != TD_SUCCESS) {
                i2c_err_trace("register i2c_write_callback to isp[%d] failed!\n", i);
            }
        }
    } else {
        i2c_err_trace("register i2c_write_callback to isp failed, ot_i2c init is failed!\n");
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

static td_void i2c_mod_close_fd(int index)
{
    int i, ret;
    for (i = 0; i < index; i++) {
        if (g_fd[i] >= 0) {
            ret = close(g_fd[i]);
            if (ret != 0) {
                printf("[%s: %d] close /dev/i2c-%u error!\n", __FUNCTION__, __LINE__, i);
            }
        }
        g_fd[i] = -1;
    }
}

static td_s32 i2c_mod_init_user(td_void)
{
    int i, ret;
    char acDevFile[I2C_DEV_FILE_NUM] = {0};

    for (i = 0; i < I2C_MAX_NUM; i++) {
        ret = snprintf_s(acDevFile, sizeof(acDevFile), sizeof(acDevFile) - 1, "/dev/i2c-%d", i);
        if (ret < 0) {
            return -1;
        }
        g_fd[i] = open(acDevFile, O_RDWR, S_IRUSR | S_IWUSR);
        if (g_fd[i] < 0) {
            i2c_mod_close_fd(i);
            printf("[%s: %d] Open /dev/hi_i2c_drv-%d error!\n", __FUNCTION__, __LINE__, i);
            return -1;
        }
    }
    ret = ot_dev_isp_register();
    if (ret != TD_SUCCESS) {
        osal_printk("i2c_mod_init failed !\n");
        return -1;
    }
    osal_printk("load sensor_i2c ....OK!\n");
    return 0;
}

static td_void i2c_mod_exit_user(td_void)
{
    i2c_mod_close_fd(I2C_MAX_NUM);
    ot_dev_isp_unregister();
    osal_printk("unload sensor_i2c ....OK!\n");
}

td_s32 i2c_mod_init(td_void)
{
    return i2c_mod_init_user();
}

td_void i2c_mod_exit(td_void)
{
    return i2c_mod_exit_user();
}
