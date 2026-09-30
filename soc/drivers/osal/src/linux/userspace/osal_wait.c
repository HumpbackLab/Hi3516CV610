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
#include <limits.h>
#include <errno.h>
#include "ot_osal.h"
#include "osal_inner.h"

unsigned long osal_msecs_to_jiffies(const unsigned int m)
{
    return m;
}

typedef struct {
    volatile int event_count;
    pthread_mutex_t mutex;
    pthread_cond_t condition;
} osal_userspace_wait;

int osal_wait_init(osal_wait *wait)
{
    osal_userspace_wait *uw = NULL;

    if (wait == NULL || wait->wait != NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    uw = malloc(sizeof(osal_userspace_wait));
    if (uw == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    uw->event_count = 0;

    if (pthread_mutex_init(&uw->mutex, NULL) != 0) {
        osal_log("init pEvent->mutex failed!\n");
        free(uw);
        return OSAL_FAILURE;
    }

    if (pthread_cond_init(&uw->condition, NULL) != 0) {
        osal_log("init pEvent->condition failed!\n");
        pthread_mutex_destroy(&uw->mutex);
        free(uw);
        return OSAL_FAILURE;
    }
    wait->wait = uw;
    return OSAL_SUCCESS;
}

#define WAIT_FOREVER ULONG_MAX

static int osal_wait_timeout_handle(osal_userspace_wait *uw, const struct timespec *timeout, unsigned long ms,
    bool *flag, int saved_count)
{
    if (uw == NULL || timeout == NULL || flag == NULL) {
        return OSAL_FAILURE;
    }

    if (ms == 0) {
        if (uw->event_count == saved_count) {
            *flag = TRUE;
        }
    } else if (ms == WAIT_FOREVER) {
        while (uw->event_count == saved_count) {
            pthread_cond_wait(&uw->condition, &uw->mutex);
        }
        return OSAL_SUCCESS;
    } else {
        while (uw->event_count == saved_count) {
            int ret = pthread_cond_timedwait(&uw->condition, &uw->mutex, timeout);
            if (ret == ETIMEDOUT) {
                *flag = TRUE;
                break;
            }
        }
    }

    return OSAL_FAILURE;
}

static int osal_wait_timeout_interruptible_impl(osal_wait *wait, osal_wait_condition_func func,
    const void *param, unsigned long ms)
{
    osal_userspace_wait *uw = NULL;
    unsigned long timeout_us;
    struct timespec timeout;
    struct timeval last, curr;
    long remain_ms;
    int saved_count;
    int condition = 0;
    bool timeoutflag = FALSE;

    if (wait == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }
    uw = (osal_userspace_wait *)(wait->wait);
    if (uw == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    gettimeofday(&last, NULL);
    saved_count = uw->event_count;
    timeout_us = (unsigned long)last.tv_usec + ms * 1000; // 1000
    timeout.tv_sec = last.tv_sec + timeout_us / 1000000; // 1000000
    timeout.tv_nsec = (timeout_us % 1000000) * 1000; // 1000

    if (func != NULL) {
        condition = func(param);
    }
    if (condition == 0) {
        if (pthread_mutex_lock(&uw->mutex) != 0) {
            return OSAL_FAILURE;
        }
        int ret = osal_wait_timeout_handle(uw, &timeout, ms, &timeoutflag, saved_count);
        pthread_mutex_unlock(&uw->mutex);
        if (ret == OSAL_SUCCESS) {
            return ret;
        }
    }
    if (timeoutflag) {
        return OSAL_SUCCESS;
    }

    gettimeofday(&curr, NULL);
    remain_ms = (long)ms + (last.tv_usec - curr.tv_usec) / 1000 - (curr.tv_sec - last.tv_sec) * 1000; // 1000
    if (remain_ms <= 0) {
        return OSAL_SUCCESS;
    }
    return (int)remain_ms;
}

int osal_wait_interruptible(osal_wait *wait, osal_wait_condition_func func, const void *param)
{
    int ret = 0;
    for (; ;) {
        if (func(param) != 0) {
            ret = 0;
            break;
        }
        ret = osal_wait_timeout_interruptible_impl(wait, func, param, 100); /* 100 for default timeout */
        if (ret < 0) {
            break;
        }
    }
    return ret;
}

int osal_wait_timeout_interruptible(osal_wait *wait, osal_wait_condition_func func,
    const void *param, unsigned long timeout)
{
    int ret = (int)timeout;
    if ((func(param) != 0) && (timeout == 0)) {
        ret = 1;
    }

    for (; ;) {
        if (func(param) != 0) {
            ret = (int)osal_msecs_to_jiffies((unsigned long)ret);
            break;
        }
        ret = osal_wait_timeout_interruptible_impl(wait, func, param, (unsigned long)ret);
        if ((ret == 0) || (ret == -ERESTARTSYS)) {
            break;
        }
    }
    return ret;
}

static int osal_wait_uninterruptible_impl(osal_wait *wait, osal_wait_condition_func func, const void *param)
{
    return osal_wait_timeout_interruptible_impl(wait, func, param, WAIT_FOREVER);
}

int osal_wait_uninterruptible(osal_wait *wait, osal_wait_condition_func func, const void *param)
{
    int ret = 0;
    for (; ;) {
        if (func(param) != 0) {
            ret = 0;
            break;
        }
        ret = osal_wait_uninterruptible_impl(wait, func, param);
        if (ret < 0) {
            break;
        }
    }
    return ret;
}

static int osal_wait_timeout_uninterruptible_impl(osal_wait *wait, osal_wait_condition_func func, const void *param,
    unsigned long ms)
{
    return osal_wait_timeout_interruptible_impl(wait, func, param, ms);
}

int osal_wait_timeout_uninterruptible(osal_wait *wait, osal_wait_condition_func func,
    const void *param, unsigned long timeout)
{
    int ret = (int)timeout;

    if ((func(param) != 0) && (timeout == 0)) {
        ret = 1;
    }

    for (; ;) {
        if (func(param) != 0) {
            ret = (int)osal_msecs_to_jiffies((unsigned long)ret);
            break;
        }
        ret = osal_wait_timeout_uninterruptible_impl(wait, func, param, (unsigned long)ret);
        if ((ret == 0) || (ret == -ERESTARTSYS)) {
            break;
        }
    }
    return ret;
}

void osal_wait_wakeup(osal_wait *wait)
{
    osal_userspace_wait *uw = NULL;

    if ((wait == NULL) || (wait->wait == NULL)) {
        osal_log("parameter invalid!\n");
        return;
    }

    uw = (osal_userspace_wait *)(wait->wait);
    if (pthread_mutex_lock(&uw->mutex) != 0) {
        osal_log("lock pEvent->mutex failed!\n");
        return;
    }

    uw->event_count++;
    pthread_cond_broadcast(&uw->condition);
    pthread_mutex_unlock(&uw->mutex);

    return;
}

void osal_wait_destroy(osal_wait *wait)
{
    osal_userspace_wait *uw = NULL;

    if ((wait == NULL) || (wait->wait == NULL)) {
        osal_log("parameter invalid!\n");
        return;
    }

    uw = (osal_userspace_wait *)(wait->wait);
    if (pthread_mutex_lock(&uw->mutex) != 0) {
        osal_log("lock pEvent->mutex failed!\n");
        return;
    }

    pthread_cond_destroy(&uw->condition);
    pthread_mutex_unlock(&uw->mutex);
    pthread_mutex_destroy(&uw->mutex);

    free(uw);
    wait->wait = NULL;
    return;
}
