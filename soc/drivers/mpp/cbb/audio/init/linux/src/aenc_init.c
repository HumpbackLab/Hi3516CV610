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

#include "ot_aenc_mod_init.h"

static int __init aenc_mod_init(void)
{
    return aenc_module_init();
}

static void __exit aenc_mod_exit(void)
{
    aenc_module_exit();
}

module_init(aenc_mod_init);
module_exit(aenc_mod_exit);

MODULE_LICENSE("Proprietary");
