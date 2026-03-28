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
