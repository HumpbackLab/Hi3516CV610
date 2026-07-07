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
#include <sys/time.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdlib.h>
#include <errno.h>
#include "ot_osal.h"
#include "module/osal_completion.h"

typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    int done;
    int waiters;
} osal_userspace_completion;

int osal_completion_init(osal_completion *com)
{
    osal_userspace_completion *uc = NULL;
 
    if (com == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return OSAL_FAILURE;
    }
 
    uc = malloc(sizeof(osal_userspace_completion));
    if (uc == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return OSAL_FAILURE;
    }
 
    pthread_mutex_init(&uc->mutex, NULL);
    pthread_cond_init(&uc->cond, NULL);
    uc->done = 0;
    uc->waiters = 0;
 
    com->completion = uc;
    return OSAL_SUCCESS;
}

void osal_completion_reinit(osal_completion *com)
{
    osal_userspace_completion *uc = NULL;
 
    if (com == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return;
    }
 
    uc = (osal_userspace_completion *)(com->completion);
    if (uc == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return;
    }
    pthread_mutex_lock(&uc->mutex);
    uc->done = 0;
    pthread_mutex_unlock(&uc->mutex);
}

void osal_complete(osal_completion *com)
{
    osal_userspace_completion *uc = NULL;
 
    if (com == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return;
    }
 
    uc = (osal_userspace_completion *)(com->completion);
    if (uc == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return;
    }
    pthread_mutex_lock(&uc->mutex);
    uc->done = 1;
    pthread_cond_signal(&uc->cond);
    pthread_mutex_unlock(&uc->mutex);
}

void osal_wait_for_completion(osal_completion *com)
{
    osal_userspace_completion *uc = NULL;
 
    if (com == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return;
    }
 
    uc = (osal_userspace_completion *)(com->completion);
    if (uc == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return;
    }

    pthread_mutex_lock(&uc->mutex);
    uc->waiters++;
    while (!uc->done) {
        pthread_cond_wait(&uc->cond, &uc->mutex);
    }
    uc->waiters--;
    pthread_mutex_unlock(&uc->mutex);
}

/*
 * Return: 0 if timed out, and positive (at least 1, or number of jiffies left
 * till timeout) if completed.
 */
unsigned long osal_wait_for_completion_timeout(osal_completion *com, unsigned long timeout)
{
    osal_userspace_completion *uc = NULL;
 
    if (com == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return -1;
    }
 
    uc = (osal_userspace_completion *)(com->completion);
    if (uc == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return -1;
    }
 
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += timeout / 1000; // 1000 : ms->s
    ts.tv_nsec += (timeout % 1000) * 1000000;  // 1000 1000000 : ms->ns
    
    pthread_mutex_lock(&uc->mutex);
    uc->waiters++;
    int ret = 0;
    while (!uc->done && ret == 0) {
        ret = pthread_cond_timedwait(&uc->cond, &uc->mutex, &ts);
    }
    uc->waiters--;
    pthread_mutex_unlock(&uc->mutex);
    return (uc->done) ? 0 : -1;
}

void osal_complete_all(osal_completion *com)
{
    osal_userspace_completion *uc = NULL;
 
    if (com == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return;
    }
 
    uc = (osal_userspace_completion *)(com->completion);
    if (uc == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return;
    }
    pthread_mutex_lock(&uc->mutex);
    uc->done = 1;
    pthread_cond_broadcast(&uc->cond);
    pthread_mutex_unlock(&uc->mutex);
}

void osal_complete_destory(osal_completion *com)
{
    osal_userspace_completion *uc = NULL;
 
    if (com == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return;
    }
 
    uc = (osal_userspace_completion *)(com->completion);
    if (uc == NULL) {
        osal_printk("%s - parameter invalid!\n", __FUNCTION__);
        return;
    }
    pthread_mutex_destroy(&uc->mutex);
    pthread_cond_destroy(&uc->cond);
    free(com->completion);
    com->completion = NULL;
}
