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

#include "ot_acodec_mod_init.h"
#include "ot_osal.h"

static td_u32 init_mode = 0;
#ifndef MODULE
osal_setup_num_param(init_mode, init_mode);
#else
module_param(init_mode, uint, S_IRUGO);
#endif

static __init int acodec_mod_init(void)
{
    if (init_mode <= 2) { /* 0:normal, 1:fast, 2:nice */
        acodec_set_init_mode(init_mode);
    } else {
        osal_printk("invalid init_mode(%d), range is [0,2].\n", init_mode);
    }

    return acodec_init();
}

static __exit void acodec_mod_exit(void)
{
    acodec_exit();
}

module_init(acodec_mod_init);
module_exit(acodec_mod_exit);

MODULE_LICENSE("Proprietary");
