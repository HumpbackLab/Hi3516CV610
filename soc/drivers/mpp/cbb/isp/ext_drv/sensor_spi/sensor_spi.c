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

#include "sensor_spi.h"
#include "securec.h"
#include "sensor_spi_hal.h"

static td_s32 g_fd = -1;

td_s32 ssp_write_alt(td_u32 spi_bus, td_u32 spi_csn, td_u32 dev_addr, td_u32 dev_addr_byte_num,
                     td_u32 reg_addr, td_u32 reg_addr_byte_num, td_u32 data, td_u32 data_byte_num)
{
    int ret;
    ot_spi_data spi_data = {0};
    (void)(spi_csn);

    spi_data.spi_no = spi_bus;
    spi_data.reg_addr = reg_addr;
    spi_data.data = data;

    spi_data.addr_byte_num = reg_addr_byte_num;
    spi_data.data_byte_num = data_byte_num;
    spi_data.dev_addr = dev_addr;
    spi_data.dev_byte_num = dev_addr_byte_num;

    ret = ioctl(g_fd, OT_SSP_WRITE_ALT, &spi_data);
    if (ret) {
        printf("SSP_WRITE_ALT Error!\n");
        return -1;
    }
    return 0;
}

td_s32 ssp_read_alt(td_u32 spi_bus, td_u32 spi_csn, td_u8 devaddr, td_u8 addr, td_u8 *data)
{
    return 0;
}

td_s32 ot_ssp_write(td_u32 spi_bus, td_u32 spi_csn,
                    td_u32 addr1, td_u32 addr1bytenum,
                    td_u32 addr2, td_u32 addr2bytenum,
                    td_u32 data, td_u32 databytenum)
{
    if ((addr1bytenum > 1) || (addr2bytenum > 2) || (databytenum > 2)) { /* case 2 and case 3 */
        osal_printk("addr1_num: %d, addr2_num: %d, data_num: %d, bit_width not support now.\n",
            addr1bytenum, addr2bytenum, databytenum);
        return -1;
    }

    if (spi_bus >= SPI_MAX_NUM) {
        osal_printk("spi_bus: %d,spi bus num can't be larger than %d\n",
            spi_bus, SPI_MAX_NUM);
        return -1;
    }
    if ((spi_bus == 0) && (spi_csn != 0)) {
        osal_printk("spi_bus: %d,spi_csn must be 0\n", spi_bus);
        return -1;
    }

    if (spi_csn >= SPI_MAX_CSN) {
        osal_printk("spi_csn:%u spi_bus:%u error \n", spi_csn, spi_bus);
        return -1;
    }

    return ssp_write_alt(spi_bus, spi_csn, addr1, addr1bytenum, addr2, addr2bytenum, data, databytenum);
}

static td_s32 ot_dev_isp_spi_unregister(td_void)
{
    td_s32 i;
    isp_bus_callback bus_cb = {0};
    bus_cb.pfn_isp_write_ssp_data = TD_NULL;
    if (ckfn_isp() && (ckfn_isp_register_bus_callback())) {
        for (i = 0; i < ISP_MAX_DEV; i++) {
            call_isp_register_bus_callback(i, ISP_BUS_TYPE_SSP, &bus_cb);
        }
    } else {
        osal_printk("unregister ssp_write_callback to isp failed, ssp exit is failed!\n");
        return -1;
    }

    return 0;
}

static td_s32 ot_dev_isp_spi_register(td_void)
{
    td_s32 i, ret;
    isp_bus_callback bus_cb = {0};

    bus_cb.pfn_isp_write_ssp_data = ot_ssp_write;
    if (ckfn_isp() && (ckfn_isp_register_bus_callback())) {
        for (i = 0; i < ISP_MAX_DEV; i++) {
            ret = call_isp_register_bus_callback(i, ISP_BUS_TYPE_SSP, &bus_cb);
            if (ret != TD_SUCCESS) {
                osal_printk("register ssp_write_callback to isp[%d] failed!\n", i);
            }
        }
    } else {
        osal_printk("register ssp_write_callback to isp failed, ssp init is failed!\n");
        return -1;
    }

    return 0;
}

td_s32 spi_mod_init(td_void)
{
    td_s32 status = 0;

    g_fd = open("/dev/ssp", O_RDWR, S_IRUSR | S_IWUSR);
    if (g_fd < 0) {
        osal_printk("Open %s error!\n", "/dev/ssp");
        return -1;
    }

    status = ot_dev_isp_spi_register();
    if (status == 0) {
        osal_printk("load sensor_spi ....OK!\n");
    } else {
        if (g_fd >= 0) {
            close(g_fd);
            g_fd = -1;
        }
    }
    return status;
}

td_void spi_mod_exit(td_void)
{
    td_s32 ret;

    if (g_fd >= 0) {
        close(g_fd);
        g_fd = -1;
    }
    
    ret = ot_dev_isp_spi_unregister();
    if (ret != 0) {
        return;
    }

    osal_printk("unload sensor_spi ....OK!\n");
}
