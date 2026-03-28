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
#include <linux/semaphore.h>
#include <linux/slab.h>
#include "ot_osal.h"
#include "osal_inner.h"

int osal_sem_init(osal_semaphore *sem, int val)
{
    struct semaphore *p = NULL;

    if (sem == NULL || sem->sem != NULL || val < 0) {
        osal_log("val=%d parameter invalid!\n", val);
        return OSAL_FAILURE;
    }

    p = kmalloc(sizeof(struct semaphore), GFP_KERNEL);
    if (p == NULL) {
        osal_log("kmalloc error!\n");
        return OSAL_FAILURE;
    }

    sema_init(p, val);
    sem->sem = p;

    return OSAL_SUCCESS;
}
EXPORT_SYMBOL(osal_sem_init);

int osal_sem_down(osal_semaphore *sem)
{
    struct semaphore *p = NULL;

    if (sem == NULL || sem->sem == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    p = (struct semaphore *)(sem->sem);
    down(p);

    return OSAL_SUCCESS;
}
EXPORT_SYMBOL(osal_sem_down);

int osal_sem_down_interruptible(osal_semaphore *sem)
{
    int ret;
    struct semaphore *p = NULL;

    if (sem == NULL || sem->sem == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    p = (struct semaphore *)(sem->sem);

    ret = down_interruptible(p);
    if (ret == (-EINTR)) {
        return OSAL_EINTR;
    }
    return (ret == 0) ? OSAL_SUCCESS : OSAL_FAILURE;
}
EXPORT_SYMBOL(osal_sem_down_interruptible);

int osal_sem_trydown(osal_semaphore *sem)
{
    struct semaphore *p = NULL;

    if (sem == NULL || sem->sem == NULL) {
        osal_log("parameter invalid!\n");
        return 1;
    }

    p = (struct semaphore *)(sem->sem);

    return down_trylock(p);
}
EXPORT_SYMBOL(osal_sem_trydown);

void osal_sem_up(osal_semaphore *sem)
{
    struct semaphore *p = NULL;

    if (sem == NULL || sem->sem == NULL) {
        osal_log("parameter invalid!\n");
        return;
    }

    p = (struct semaphore *)(sem->sem);
    up(p);
}
EXPORT_SYMBOL(osal_sem_up);

void osal_sem_destroy(osal_semaphore *sem)
{
    struct semaphore *p = NULL;

    if (sem == NULL || sem->sem == NULL) {
        osal_log("parameter invalid!\n");
        return;
    }

    p = (struct semaphore *)(sem->sem);
    kfree(p);
    sem->sem = NULL;
}
EXPORT_SYMBOL(osal_sem_destroy);
