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
#include <stdio.h>
#include "ot_osal.h"
#include "ot_irq_user.h"


int osal_platform_get_irq(void *dev, unsigned int num)
{
    return ot_irq_platform_get_irq(dev, num);
}

int osal_platform_get_irq_byname(void *dev, const char *name)
{
    return ot_irq_platform_get_irq_byname(dev, name);
}

void *osal_mmapdev(void *addr, unsigned long length, int prot, int flags, int fd, unsigned long offset)
{
    return ot_irq_mmapdev(addr, length, prot, flags, fd, offset);
}
