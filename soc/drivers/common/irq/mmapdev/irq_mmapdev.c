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
#include "ot_irq.h"
#include "ot_osal.h"

#define OT_IRQ_MMAPDEV_PFX "ot_irq_mmapdev: "
#define OSDRV_MODULE_VERSION_STRING "HISI_irqdev @HiMPP"

static struct platform_device *pdev = NULL;
static osal_dev *g_irq_mmapdev = NULL;
static struct platform_device *g_irq_mmap_pdev = NULL;
static osal_spinlock g_irq_spin_lock = { 0 };

static int irq_mmap(osal_vm *vm, unsigned long start, unsigned long end, unsigned long vm_pgoff, void *private_data)
{
    int size;

    if (start > end) {
        return -1;
    }

    size = (end - start) / 2; /* 2 for calc size */

    /* it's necessary for the variable "size" to align 4k(page_size). */
#define PAGE_SIZE_MASK 0xfffff000
    if ((unsigned int)size & (~PAGE_SIZE_MASK)) {
        return -1;
    }
#undef PAGE_SIZE_MASK

    osal_pgprot_writecombine(vm);

    if (osal_remap_pfn_range(vm, start, vm_pgoff, size)) {
        return -1;
    }
    if (osal_remap_pfn_range(vm, start + size, vm_pgoff, size)) {
        return -1;
    }

    return OSAL_SUCCESS;
}

static int irq_mmapdev_open(void *private_data)
{
    return OSAL_SUCCESS;
}

static int irq_mmapdev_release(void *private_data)
{
    return OSAL_SUCCESS;
}

static osal_fileops g_irq_mmapdev_fops = {
    open : irq_mmapdev_open,
    cmd_list : NULL,
    mmap : irq_mmap,
    release : irq_mmapdev_release,
    cmd_cnt : 0,
};

static int ot_irq_mmapdev_init(struct platform_device *pdev)
{
    osal_spin_lock_init(&g_irq_spin_lock);
    g_irq_mmapdev = osal_dev_create(OT_IRQ_MMAPDEVNAME);
    if (g_irq_mmapdev == NULL) {
        osal_printk("[%s,line:%d]Error: can't create dev\n", OT_IRQ_MMAPDEV_PFX, __LINE__);
        return -1;
    }

    g_irq_mmapdev->minor = 255; /* define a macro to substitute 255 */
    g_irq_mmapdev->fops = &g_irq_mmapdev_fops;
    if (osal_dev_register(g_irq_mmapdev) != 0) {
        osal_printk("[%s,line:%d]Error: can't register\n", OT_IRQ_MMAPDEV_PFX, __LINE__);
        osal_dev_destroy(g_irq_mmapdev);
        return -1;
    }
    g_irq_mmap_pdev = pdev;
    printk("ot_irq_mmapdev_init ok\n");
    return OSAL_SUCCESS;
}

static void ot_irq_mmapdev_exit(void)
{
    osal_dev_unregister(g_irq_mmapdev);
    osal_dev_destroy(g_irq_mmapdev);
    g_irq_mmap_pdev = NULL;
    osal_spin_lock_destroy(&g_irq_spin_lock);
    osal_printk("ot_irq_mmapdev exit ok.\n");
}

static int __init ot_irq_mmapdev_module_init(void) {
    pdev = platform_device_alloc(OT_IRQ_MMAPDEVNAME, -1);
    if (!pdev) {
        printk(KERN_ERR "Failed to allocate platform device\n");
        return -ENOMEM;
    }

    platform_device_add(pdev);
    return ot_irq_mmapdev_init(pdev);
}

static void __exit ot_irq_mmapdev_module_exit(void) {
    ot_irq_mmapdev_exit();

    platform_device_del(pdev);
    pdev = NULL;
}

module_init(ot_irq_mmapdev_module_init);
module_exit(ot_irq_mmapdev_module_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Hisilicon");
MODULE_DESCRIPTION("Hisilicon Infrared remoter(HIIR11) Device Driver");
MODULE_VERSION("HI_VERSION=" OSDRV_MODULE_VERSION_STRING);
