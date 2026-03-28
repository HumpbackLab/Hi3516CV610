/*
 * Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/printk.h>
#include <linux/wait.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include "ot_osal.h"
#include "osal_inner.h"

int osal_wait_init(osal_wait *wait)
{
    wait_queue_head_t *wq = NULL;
    if (wait == NULL || wait->wait != NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }
    wq = (wait_queue_head_t *)kmalloc(sizeof(wait_queue_head_t), GFP_ATOMIC);
    if (wq == NULL) {
        osal_log("kmalloc error!\n");
        return OSAL_FAILURE;
    }
    init_waitqueue_head(wq);
    wait->wait = wq;
    return OSAL_SUCCESS;
}
EXPORT_SYMBOL(osal_wait_init);

int osal_wait_interruptible(osal_wait *wait, osal_wait_condition_func func, const void *param)
{
    int ret;
    wait_queue_head_t *wq = NULL;
    if (wait == NULL || wait->wait == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }
    wq = (wait_queue_head_t *)(wait->wait);
    if (func == NULL) {
        return wait_event_interruptible((*wq), OSAL_WAIT_CONDITION_TRUE);
    }
    ret = wait_event_interruptible((*wq), func(param));
    if (ret == -ERESTARTSYS) {
        return -OSAL_ERESTARTSYS;
    }
    return OSAL_SUCCESS;
}
EXPORT_SYMBOL(osal_wait_interruptible);

int osal_wait_uninterruptible(osal_wait *wait, osal_wait_condition_func func, const void *param)
{
    wait_queue_head_t *wq = NULL;

    if (wait == NULL || wait->wait == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    wq = (wait_queue_head_t *)(wait->wait);

    if (func == NULL) {
        wait_event((*wq), OSAL_WAIT_CONDITION_TRUE);
    } else {
        wait_event((*wq), func(param));
    }

    return OSAL_SUCCESS;
}
EXPORT_SYMBOL(osal_wait_uninterruptible);

int osal_wait_timeout_interruptible(osal_wait *wait, osal_wait_condition_func func, const void *param, unsigned long ms)
{
    wait_queue_head_t *wq = NULL;

    if (wait == NULL || wait->wait == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    wq = (wait_queue_head_t *)(wait->wait);

    if (func == NULL) {
        return wait_event_interruptible_timeout((*wq), OSAL_WAIT_CONDITION_TRUE, (long)msecs_to_jiffies(ms));
    }

    return wait_event_interruptible_timeout((*wq), func(param), (long)msecs_to_jiffies(ms));
}

EXPORT_SYMBOL(osal_wait_timeout_interruptible);

int osal_wait_timeout_uninterruptible(osal_wait *wait, osal_wait_condition_func func,
    const void *param, unsigned long ms)
{
    int timeout;
    wait_queue_head_t *wq = NULL;

    if (wait == NULL || wait->wait == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    wq = (wait_queue_head_t *)(wait->wait);

    if (func == NULL) {
        timeout = (int)wait_event_timeout((*wq), OSAL_WAIT_CONDITION_TRUE, (long)msecs_to_jiffies(ms));
    } else {
        timeout = (int)wait_event_timeout((*wq), func(param), (long)msecs_to_jiffies(ms));
    }

    return timeout;
}

EXPORT_SYMBOL(osal_wait_timeout_uninterruptible);

void osal_wait_wakeup(osal_wait *wait)
{
    wait_queue_head_t *wq = NULL;

    if (wait == NULL || wait->wait == NULL) {
        osal_log("wait is NULL!\n");
        return;
    }

    wq = (wait_queue_head_t *)(wait->wait);

    wake_up_all(wq);
}
EXPORT_SYMBOL(osal_wait_wakeup);

void osal_wait_wakeup_interruptible(osal_wait *wait)
{
    wait_queue_head_t *wq = NULL;

    if (wait == NULL || wait->wait == NULL) {
        osal_log("wait is NULL!\n");
        return;
    }

    wq = (wait_queue_head_t *)(wait->wait);

    wake_up_interruptible(wq);
}
EXPORT_SYMBOL(osal_wait_wakeup_interruptible);

void osal_wait_destroy(osal_wait *wait)
{
    wait_queue_head_t *wq = NULL;

    if (wait == NULL || wait->wait == NULL) {
        osal_log("wait is NULL!\n");
        return;
    }

    wq = (wait_queue_head_t *)(wait->wait);
    kfree(wq);
    wait->wait = NULL;
}
EXPORT_SYMBOL(osal_wait_destroy);
