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
#ifndef _MEDIA_BASE_H_
#define _MEDIA_BASE_H_

#include "ot_media.h"

// bus
int media_bus_init(void);
void media_bus_exit(void);

// device
int media_device_register(pm_basedev *pdev);
void media_device_unregister(pm_basedev *pdev);
int media_device_add(pm_basedev *pdev);
void media_device_del(pm_basedev *pdev);
void media_device_put(pm_basedev *pdev);
pm_basedev *media_device_alloc(const char *name, int id);

// driver
int media_driver_register(pm_basedrv *drv);
void media_driver_unregister(pm_basedrv *drv);
void media_driver_release(pm_basedrv *drv);
pm_basedrv *media_driver_alloc(const char *name, struct module *owner, const pm_baseops *ops);

#endif
