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

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include "securec.h"
#include "ot_osal.h"
#include "osal_inner.h"
#define COUNT_USEC 1000
typedef struct osal_userspace_task {
    pthread_t th;
    pthread_attr_t attr;
} osal_userspace_task_t;

osal_task *osal_kthread_create(osal_kthread_handler handler, void *data, const char *name, unsigned int stack_size)
{
    osal_unused(name);
    int ret;
    osal_userspace_task_t *utask = NULL;
    if (handler == NULL) {
        osal_log("parameter invalid!\n");
        return NULL;
    }
    utask = malloc(sizeof(osal_userspace_task_t));
    if (utask == NULL) {
        osal_log("malloc error!\n");
        return NULL;
    }

    osal_task *p = malloc(sizeof(osal_task));
    if (p == NULL) {
        osal_log("malloc error!\n");
        free(utask);
        return NULL;
    }
    memset_s(p, sizeof(osal_task), 0, sizeof(osal_task));

    ret = pthread_create(&utask->th, NULL, (void *)handler, data);
    if (ret != 0) {
        osal_log("pthread_create error! ret:%d \n", ret);
        free(utask);
        free(p);
        return NULL;
    }
    p->task = utask;
    return p;
}

void osal_kthread_destroy(osal_task *task, unsigned int stop_flag)
{
    osal_userspace_task_t *utask = NULL;

    if (task == NULL || task->task == NULL) {
        osal_log("parameter invalid!\n");
        return;
    }

    utask = (osal_userspace_task_t *)task->task;

    if (stop_flag != 0) {
        if (pthread_cancel(utask->th) != 0) {
            osal_log("pthread_cancel failed\n");
        }
    } else {
        if (pthread_detach(utask->th) != 0) {
            osal_log("pthread_detach failed!\n");
        }
    }
    free(utask);
    task->task = NULL;
    free(task);
}

unsigned long osal_msleep(unsigned int msecs)
{
    if (msecs > (UINT32_MAX / COUNT_USEC)) {
        osal_log("parameter invalid!\n");
    }
    return (unsigned long)usleep(msecs * COUNT_USEC); // 1000 for count usec
}

void osal_udelay(unsigned int usecs)
{
    usleep(usecs);
}

void osal_mdelay(unsigned int msecs)
{
    if (msecs > (UINT32_MAX / COUNT_USEC)) {
        osal_log("parameter invalid!\n");
    }
    usleep(msecs * COUNT_USEC); // 1000 for count usec
}

int osal_get_current_tgid(void)
{
    return getpgid(getpid());
}

long osal_get_current_pid(void)
{
    return getpid();
}

long osal_get_current_tid(void)
{
    return getpid();
}
