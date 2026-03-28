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
#include "ot_osal.h"
#include "mmz_init.h"

static int __init mmz_init(void)
{
    if (mem_check_module_param() == -1) {
        return -1;
    }
    if (media_mem_init() != 0) {
        goto failed;
    }
    osal_printk("load mmz ....OK!\n");
    return 0;
failed:
    osal_printk("load mmz failed!\n");
    return -1;
}

static void __exit mmz_exit(void)
{
    media_mem_exit();
    osal_printk("unload mmz ....OK!\n");
}

module_init(mmz_init);
module_exit(mmz_exit);

MODULE_LICENSE("GPL");
MODULE_VERSION("1.0");
