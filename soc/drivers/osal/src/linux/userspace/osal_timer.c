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
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/timerfd.h>
#include <stdint.h>
#include <pthread.h>
#include <string.h>

#include "ot_osal.h"
#include "securec.h"
#include "osal_inner.h"

typedef struct {
    int t_fd;
    unsigned int th_init_flag;
    unsigned int th_create_flag;
    pthread_t th;
    osal_mutex mutex_timer;
} osal_userspace_timer;

unsigned long osal_timer_get_private_data(const void *sys_data)
{
    return (unsigned long)((uintptr_t)sys_data);
}

static void *timed_action_watcher(void *ptr)
{
    osal_timer *t = (osal_timer*)ptr;
    osal_userspace_timer *u_timer = (osal_userspace_timer*)t->timer;
    while (u_timer && u_timer->th_init_flag != 0 && u_timer->th_create_flag == 1) {
        uint64_t exp;
        ssize_t s = read(u_timer->t_fd, &exp, sizeof(uint64_t));
        if (s != sizeof(uint64_t)) {
            usleep(100); // read timefd every 100 usec
            continue;
        }
        t->handler(t->data);
    }
    return NULL;
}

int osal_timer_init(osal_timer *timer)
{
    osal_userspace_timer *u_timer = NULL;
    if (timer == NULL || timer->timer != NULL || timer->handler == NULL || timer->interval == 0) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    u_timer = malloc(sizeof(osal_userspace_timer));
    if (u_timer == NULL) {
        osal_log("malloc error!\n");
        return OSAL_FAILURE;
    }
    memset_s(u_timer, sizeof(osal_userspace_timer), 0, sizeof(osal_userspace_timer));
    int ret = osal_mutex_init(&u_timer->mutex_timer);
    if (ret != OSAL_SUCCESS) {
        osal_log("mutex_timer error!\n");
        free(u_timer);
        return OSAL_FAILURE;
    }
    osal_mutex_lock(&u_timer->mutex_timer);
    u_timer->t_fd = timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK);
    if (u_timer->t_fd < 0) {
        osal_log("timerfd create error!\n");
        osal_mutex_unlock(&u_timer->mutex_timer);
        free(u_timer);
        return OSAL_FAILURE;
    }
    u_timer->th_init_flag = 1;
    u_timer->th_create_flag = 0;
    osal_mutex_unlock(&u_timer->mutex_timer);
    timer->timer = u_timer;
    return OSAL_SUCCESS;
}


static int timer_set_expiry(int timefd, time_t sec, unsigned long nsec)
{
    struct itimerspec value;

    value.it_value.tv_sec = sec;
    value.it_value.tv_nsec = (long)nsec;
    value.it_interval.tv_sec = 0;
    value.it_interval.tv_nsec = 0;

    if ((timerfd_settime(timefd, 0, &value, NULL)) < 0) {
        return OSAL_FAILURE;
    }
    return OSAL_SUCCESS;
}

int osal_timer_start(osal_timer *timer)
{
    time_t interval_sec;
    unsigned long interval_msec;
    osal_userspace_timer *u_timer = NULL;

    if ((timer == NULL) || (timer->timer == NULL) || (timer->interval == 0) || (timer->handler == NULL)) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }
    u_timer = (osal_userspace_timer*)timer->timer;
    osal_mutex_lock(&u_timer->mutex_timer);
    if (u_timer->th_create_flag == 0) {
        u_timer->th_create_flag = 1;
        if (pthread_create(&u_timer->th, NULL, timed_action_watcher, timer)) {
            osal_log("pthread_create error \n");
            u_timer->th_create_flag = 0;
            osal_mutex_unlock(&u_timer->mutex_timer);
            return OSAL_FAILURE;
        }
    }

    interval_sec = timer->interval / 1000; // 1000 for count sec
    interval_msec = timer->interval % 1000; // 1000 for count sec

    if (u_timer->th_init_flag != 0) {
        if (timer_set_expiry(u_timer->t_fd, interval_sec, interval_msec * 1000000) != 0) { // 1000000 for count nsec
            osal_log("timer_set_expiry error \n");
            osal_mutex_unlock(&u_timer->mutex_timer);
            return OSAL_FAILURE;
        }
    }
    osal_mutex_unlock(&u_timer->mutex_timer);
    return OSAL_SUCCESS;
}

int osal_timer_mod(osal_timer *timer, unsigned int interval)
{
    time_t interval_sec;
    unsigned long interval_msec;
    osal_userspace_timer *u_timer = NULL;

    if ((timer == NULL) || (timer->timer == NULL) || (interval == 0) || (timer->handler == NULL)) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }
    u_timer = (osal_userspace_timer*)timer->timer;
    osal_mutex_lock(&u_timer->mutex_timer);
    if (u_timer->th_create_flag == 0) {
        u_timer->th_create_flag = 1;
        if (pthread_create(&u_timer->th, NULL, timed_action_watcher, timer)) {
            osal_log("pthread_create error \n");
            u_timer->th_create_flag = 0;
            osal_mutex_unlock(&u_timer->mutex_timer);
            return OSAL_FAILURE;
        }
    }

    interval_sec = interval / 1000; // 1000 for count sec
    interval_msec = interval % 1000; // 1000 for count sec

    if (u_timer->th_init_flag != 0) {
        if (timer_set_expiry(u_timer->t_fd, interval_sec, interval_msec * 1000000) != 0) { // 1000000 for count nsec
            osal_log("timer_set_expiry error!\n");
            osal_mutex_unlock(&u_timer->mutex_timer);
            return OSAL_FAILURE;
        }
    }
    timer->interval = interval;
    osal_mutex_unlock(&u_timer->mutex_timer);
    return OSAL_SUCCESS;
}

int osal_timer_stop(osal_timer *timer)
{
    osal_userspace_timer *u_timer = NULL;

    if ((timer == NULL) || (timer->timer == NULL)) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }
    u_timer = timer->timer;
    osal_mutex_lock(&u_timer->mutex_timer);
    if (u_timer->th_create_flag != 0) {
        u_timer->th_create_flag = 0;
        if (pthread_join(u_timer->th, NULL) != 0) {
            osal_log("pthread join failed\n");
            osal_mutex_unlock(&u_timer->mutex_timer);
            return OSAL_FAILURE;
        }
    }
    osal_mutex_unlock(&u_timer->mutex_timer);
    return OSAL_SUCCESS;
}

int osal_timer_destroy(osal_timer *timer)
{
    osal_userspace_timer *u_timer = NULL;
    if ((timer == NULL) || (timer->timer == NULL)) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }
    u_timer = timer->timer;
    if (u_timer->th_create_flag != 0) {
        osal_timer_stop(timer);
    }
    u_timer->th_init_flag = 0;
    close(u_timer->t_fd);
    osal_mutex_destroy(&u_timer->mutex_timer);
    free(u_timer);
    timer->timer = NULL;
    return OSAL_SUCCESS;
}

unsigned long long osal_sched_clock(void)
{
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC, &time);
    return (unsigned long long)(time.tv_sec * 1000000000ULL + time.tv_nsec); // 1000000000: for count nsec
}

void osal_gettimeofday(osal_timeval *tv)
{
    struct timeval t;

    if (tv == NULL) {
        osal_log("parameter invalid!\n");
        return;
    }
    gettimeofday(&t, NULL);

    tv->tv_sec = t.tv_sec;
    tv->tv_usec = t.tv_usec;
}

unsigned long long osal_get_jiffies(void)
{
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC, &time);
    return (unsigned long long)time.tv_sec * 1000ULL + (unsigned long long)time.tv_nsec / 1000000ULL; // 1000,1000000
}
