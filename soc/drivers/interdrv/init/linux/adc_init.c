/*
 * Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/printk.h>
#include <linux/version.h>
#include <linux/of_platform.h>

#include "ot_type.h"
#include "ot_adc.h"

#define OSDRV_MODULE_VERSION_STRING "OT_LSADC @OTMPP"

static int ot_adc_probe(struct platform_device *pdev)
{
    struct resource *mem = NULL;
    uintptr_t *ot_adc_irq = get_adc_irq();
    int irq_index;
    volatile void **ot_adc_reg_base = get_adc_reg_base();

    irq_index = platform_get_irq(pdev, 0);
    if (irq_index <= 0) {
        dev_err(&pdev->dev, "cannot find lsadc IRQ%lu. \n", *ot_adc_irq);
        return -1;
    } else {
        *ot_adc_irq = (uintptr_t)irq_index;
    }

    mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!mem) {
        dev_err(&pdev->dev, "ot_adc_probe mem is NULL\n");
        return -1;
    }
    *ot_adc_reg_base = (volatile void *)devm_ioremap_resource(&pdev->dev, mem);
    if (IS_ERR((void*)*ot_adc_reg_base)) {
        dev_err(&pdev->dev, "lsadc reg map failed. \n");
        return -1;
    }

    return lsadc_init();
}

static int ot_adc_remove(struct platform_device *pdev)
{
    ot_adc_unused(pdev);

    lsadc_exit();
    return 0;
}

static const struct of_device_id g_ot_adc_match[] = {
    { .compatible = "vendor,lsadc" },
    {},
};

static struct platform_driver g_ot_adc_driver = {
    .probe  = ot_adc_probe,
    .remove = ot_adc_remove,
    .driver =  { .name = "lsadc",
                 .of_match_table = g_ot_adc_match,
               },
};

module_platform_driver(g_ot_adc_driver);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("ADC Driver");
MODULE_VERSION("OT_VERSION=" OSDRV_MODULE_VERSION_STRING);
