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

#include <fcntl.h>
#include "ot_osal.h"
#include "ot_irq_user.h"

void *osal_irq_get_private_dev(void *param_dev)
{
    return param_dev;
}

int osal_irq_request(unsigned int irq, osal_irq_handler handler, osal_irq_handler thread_fn,
    const char *name, void *dev)
{
    return ot_irq_request_irq(irq, handler, thread_fn, name, dev);
}

void osal_irq_free(unsigned int irq, void *dev)
{
    ot_irq_free_irq(irq, dev);
}

int osal_in_interrupt(void)
{
    return ot_irq_in_interrupt();
}
