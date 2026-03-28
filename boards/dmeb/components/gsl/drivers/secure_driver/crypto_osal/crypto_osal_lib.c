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
#include "crypto_drv_common.h"
#include "soc_drv_common.h"
#include "lib.h"

static crypto_romable_drv_func g_drv_func = {0};

void *crypto_malloc(unsigned int size)
{
    if (g_drv_func.malloc != NULL) {
        return g_drv_func.malloc(size);
    }
    return malloc(size);
}

void crypto_free(const void *ptr)
{
    if (g_drv_func.free != NULL) {
        g_drv_func.free(ptr);
    }
    return free((void *)ptr);
}

void crypto_udelay(unsigned int us)
{
    if (g_drv_func.udelay != NULL) {
        return g_drv_func.udelay(us);
    }
    udelay(us);
}

int crypto_drv_func_register(const crypto_romable_drv_func *drv_func)
{
    if (drv_func == NULL) {
        return CRYPTO_FAILURE;
    }
    g_drv_func.malloc = drv_func->malloc;
    g_drv_func.free = drv_func->free;
    g_drv_func.udelay = drv_func->udelay;
    return CRYPTO_SUCCESS;
}
