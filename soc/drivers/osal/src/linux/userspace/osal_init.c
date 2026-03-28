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

#include "osal_inner.h"
#include "ot_osal.h"
#include "autoconf.h"

int osal_init(void)
{
    osal_user_device_init();
#ifdef CONFIG_OT_PROC_SUPPORT
    if (osal_user_proc_init() != OSAL_SUCCESS) {
        osal_user_device_exit();
        osal_log("osal_user_proc_init fail!\n");
        return OSAL_FAILURE;
    }
#endif
    return OSAL_SUCCESS;
}

void osal_exit(void)
{
#ifdef CONFIG_OT_PROC_SUPPORT
    osal_user_proc_exit();
#endif
    osal_user_device_exit();
}
