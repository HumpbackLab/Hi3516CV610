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

#ifndef TRANSFER_DATA_H
#define TRANSFER_DATA_H
#include "hal_spi.h"

int transfer_data_init(td_s32 irq_num, td_s32 irq_gpio_num);

void transfer_data_exit(td_u32 irq_num, td_s32 irq_gpio_num);

int transfer_data_send(unsigned long long memaddr, unsigned int length, int timeout);

#endif
