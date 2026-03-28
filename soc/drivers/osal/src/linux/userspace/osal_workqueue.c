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
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include "ot_osal.h"
#include "osal_inner.h"

OSAL_LIST_HEAD(g_wq_list);
struct wq_node {
    struct osal_workqueue_ *osal_work;
    struct osal_list_head node;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
};

static pthread_t g_workqueue_thread;
static int g_init_thread_flag = 0;

static osal_workqueue *osal_get_queue_work(void)
{
    struct osal_list_head *work_this = NULL;

    if (osal_list_empty(&g_wq_list)) {
        return NULL;
    }
    osal_list_for_each(work_this, &g_wq_list)
    {
        struct wq_node *ws = osal_list_entry(work_this, struct wq_node, node);
        if (ws->osal_work != NULL && ws->osal_work->queue_flag == 1) {
            return ws->osal_work;
        }
    }
    return NULL;
}

static int osal_del_work(osal_workqueue *work)
{
    struct osal_list_head *work_this = NULL;
    struct osal_list_head *next = NULL;

    if (osal_list_empty(&g_wq_list)) {
        osal_log("find work failed! g_wq_list is empty!\n");
        return OSAL_FAILURE;
    }
    osal_list_for_each_safe(work_this, next, &g_wq_list)
    {
        struct wq_node *ws = osal_list_entry(work_this, struct wq_node, node);
        if (ws->osal_work == work) {
            osal_list_del(work_this);
            free(ws);
            ws = NULL;
            return OSAL_SUCCESS;
        }
    }
    osal_log("del work failed!\n");
    return OSAL_FAILURE;
}

static struct wq_node *osal_get_queue_node(osal_workqueue *ow)
{
    struct osal_list_head *tmp = NULL;
    struct osal_list_head *work_this = NULL;
    osal_list_for_each_safe(work_this, tmp, &g_wq_list)
    {
        struct wq_node *ws = osal_list_entry(work_this, struct wq_node, node);
        if (ws->osal_work == ow) {
            return ws;
        }
    }
    return NULL;
}

static void *osal_work_func(void *para)
{
    osal_workqueue *ow = NULL;
    struct wq_node *ws = NULL;

    while (1) {
        ow = osal_get_queue_work();
        if ((ow != NULL) && (ow->handler != NULL) && ow->queue_flag == 1) {
            ws = osal_get_queue_node(ow);
            if (ws != NULL) {
                pthread_mutex_lock(&ws->mutex);
                ow->handler(ow);
                ow->queue_flag = 0;
                pthread_mutex_unlock(&ws->mutex);
            }
        } else if (osal_list_empty(&g_wq_list)) {
            g_init_thread_flag = 0;
            return NULL;
        } else {
            usleep(100 * 1000); // sleep 100 * 1000 usec
        }
    }
    return NULL;
}

int osal_workqueue_init(osal_workqueue *work, osal_workqueue_handler handler)
{
    struct wq_node *w_node = NULL;
    if (work == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }
    w_node = malloc(sizeof(struct wq_node));
    if (w_node == NULL) {
        osal_log("osal_init_work kmalloc failed!\n");
        return OSAL_FAILURE;
    }
    work->handler = handler;
    w_node->osal_work = work;
    w_node->osal_work->queue_flag = 0;
    pthread_mutex_init(&w_node->mutex, NULL);
    pthread_cond_init(&w_node->cond, NULL);
    osal_list_add(&(w_node->node), &g_wq_list);

    if (g_init_thread_flag == 0) {
        if (pthread_create(&g_workqueue_thread, NULL, osal_work_func, NULL) == 0) {
            g_init_thread_flag = 1;
        } else {
            osal_list_del(&(w_node->node));
            free(w_node);
            w_node = NULL;
        }
    }

    return OSAL_SUCCESS;
}

int osal_workqueue_schedule(osal_workqueue *work)
{
    struct wq_node *ws = NULL;
    if (work == NULL || work->handler == NULL) {
        return FALSE;
    }

    ws = osal_get_queue_node(work);
    if (ws == NULL) {
        return FALSE;
    }

    pthread_mutex_lock(&ws->mutex);
    if (work->queue_flag == 0) {
        work->queue_flag = 1;
        pthread_mutex_unlock(&ws->mutex);
        return TRUE;
    }
    pthread_mutex_unlock(&ws->mutex);
    return FALSE;
}

void osal_workqueue_destroy(osal_workqueue *work)
{
    if (work != NULL) {
        osal_del_work(work);
        work->handler = NULL;
    }
}

int osal_workqueue_flush(osal_workqueue *work)
{
    struct wq_node *ws = NULL;
    if (work == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    ws = osal_get_queue_node(work);
    if (ws == NULL) {
        return OSAL_FAILURE;
    }

    pthread_mutex_lock(&ws->mutex);
    while (work->queue_flag) {
        pthread_cond_wait(&ws->cond, &ws->mutex);
    }
    pthread_mutex_unlock(&ws->mutex);
    return OSAL_SUCCESS;
}
