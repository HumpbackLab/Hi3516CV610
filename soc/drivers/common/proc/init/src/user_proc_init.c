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
#include "ot_type.h"
#include "ot_common.h"
#include "ot_user_proc_mod_init.h"

static int __init user_proc_module_init(td_void)
{
    return user_proc_init();
}

static void __exit user_proc_module_exit(td_void)
{
    user_proc_exit();
    return;
}

module_init(user_proc_module_init);
module_exit(user_proc_module_exit);

MODULE_LICENSE("Proprietary");
