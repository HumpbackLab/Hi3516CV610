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
#ifndef TRANSFER_DEV_H
#define TRANSFER_DEV_H

struct transfer_frame_info {
    unsigned int size;
    unsigned long long frame_phys_addr;
    int timeout;
    unsigned long long frame_virt_addr;
};

#define TRANSFER_IOC_MAGIC 'S'
#define TRANSFER_SEND_FRAME _IOW(TRANSFER_IOC_MAGIC, 1, struct transfer_frame_info)

#endif
