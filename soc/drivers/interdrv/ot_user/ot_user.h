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

#ifndef OT_USER_H
#define OT_USER_H

#include <linux/module.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/interrupt.h>
#include <linux/pagemap.h>
#include <linux/mm.h>
#include <linux/delay.h>
#include <linux/poll.h>
#include <asm/uaccess.h>
#include<linux/gpio.h>
#include <asm/io.h>
#include <uapi/linux/sched/types.h>

#include "ot_ao_export.h"
#include "ot_venc_export.h"
#include "ot_vi_export.h"

#include "ot_osal.h"

#ifdef __cplusplus
extern "C" {
#endif

#define AO_NOTIFY     0
#define VENC_EX_RC    0
#define VI_EX_SWITCH_SENSOR 1

#ifdef __cplusplus
}
#endif

#endif
