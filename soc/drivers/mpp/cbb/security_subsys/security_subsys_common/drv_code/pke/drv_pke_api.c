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

#include "drv_pke.h"
#include "hal_pke_v5.h"
#include "crypto_drv_common.h"

td_s32 drv_cipher_pke_init(void)
{
    int ret;
    crypto_drv_func_enter();
    ret = hal_pke_init();
    crypto_drv_func_exit();
    return ret;
}

td_s32 drv_cipher_pke_deinit(void)
{
    int ret;
    crypto_drv_func_enter();
    ret = hal_pke_deinit();
    crypto_drv_func_exit();
    return ret;
}
