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

#include <linux/slab.h>
#include <linux/rwlock.h>
#include "ot_osal.h"

int osal_rwlock_init(osal_rwlock *rw_lock)
{
    if (rw_lock == NULL || rw_lock->rwlock != NULL) {
        return OSAL_FAILURE;
    }
    rw_lock->rwlock = kmalloc(sizeof(rwlock_t), GFP_KERNEL);
    if (rw_lock->rwlock == NULL) {
        return OSAL_FAILURE;
    }
    rwlock_init(((rwlock_t *)(rw_lock->rwlock)));
    return OSAL_SUCCESS;
}
EXPORT_SYMBOL(osal_rwlock_init);

void osal_rwlock_read_lock(osal_rwlock *rw_lock)
{
    if (rw_lock == NULL || rw_lock->rwlock == NULL) {
        return;
    }
    read_lock(rw_lock->rwlock);
}
EXPORT_SYMBOL(osal_rwlock_read_lock);

void osal_rwlock_read_unlock(osal_rwlock *rw_lock)
{
    if (rw_lock == NULL || rw_lock->rwlock == NULL) {
        return;
    }
    read_unlock(rw_lock->rwlock);
}
EXPORT_SYMBOL(osal_rwlock_read_unlock);

void osal_rwlock_write_lock(osal_rwlock *rw_lock)
{
    if (rw_lock == NULL || rw_lock->rwlock == NULL) {
        return;
    }
    write_lock(rw_lock->rwlock);
}
EXPORT_SYMBOL(osal_rwlock_write_lock);

void osal_rwlock_write_unlock(osal_rwlock *rw_lock)
{
    if (rw_lock == NULL || rw_lock->rwlock == NULL) {
        return;
    }
    write_unlock(rw_lock->rwlock);
}
EXPORT_SYMBOL(osal_rwlock_write_unlock);

void osal_rwlock_read_lock_irqsave(osal_rwlock *rw_lock, unsigned long *flags)
{
    unsigned long f;
    if (rw_lock == NULL || rw_lock->rwlock == NULL || (flags == NULL)) {
        return;
    }
    read_lock_irqsave(rw_lock->rwlock, f);
    *flags = f;
}
EXPORT_SYMBOL(osal_rwlock_read_lock_irqsave);

void osal_rwlock_read_unlock_irqrestore(osal_rwlock *rw_lock, unsigned long *flags)
{
    if (rw_lock == NULL || rw_lock->rwlock == NULL || (flags == NULL)) {
        return;
    }
    read_unlock_irqrestore(rw_lock->rwlock, *flags);
}
EXPORT_SYMBOL(osal_rwlock_read_unlock_irqrestore);

void osal_rwlock_write_lock_irqsave(osal_rwlock *rw_lock, unsigned long *flags)
{
    unsigned long f;
    if (rw_lock == NULL || rw_lock->rwlock == NULL || (flags == NULL)) {
        return;
    }
    write_lock_irqsave(rw_lock->rwlock, f);
    *flags = f;
}
EXPORT_SYMBOL(osal_rwlock_write_lock_irqsave);

void osal_rwlock_write_unlock_irqrestore(osal_rwlock *rw_lock, unsigned long *flags)
{
    if (rw_lock == NULL || rw_lock->rwlock == NULL || (flags == NULL)) {
        return;
    }
    write_unlock_irqrestore(rw_lock->rwlock, *flags);
}
EXPORT_SYMBOL(osal_rwlock_write_unlock_irqrestore);

void osal_rwlock_destory(osal_rwlock *rw)
{
    if (rw == NULL || rw->rwlock == NULL) {
        return;
    }
    kfree(rw->rwlock);
    rw->rwlock = NULL;
    return;
}
EXPORT_SYMBOL(osal_rwlock_destory);
