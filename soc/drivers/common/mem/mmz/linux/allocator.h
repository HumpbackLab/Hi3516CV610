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

#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include "mmz.h"

#define NAME_LEN_MAX 64

struct mmz_allocator {
    int (*init)(char *args);
    ot_mmb_t *(*mmb_alloc)(const ot_mmz_alloc_para_in *para_in);
    void *(*mmb_map2kern)(ot_mmb_t *mmb, int cached);
    int (*mmb_unmap)(ot_mmb_t *mmb);
    void (*mmb_free)(ot_mmb_t *mmb);
    void *(*mmf_map)(phys_addr_t phys, int len, int cache);
    void (*mmf_unmap)(void *virt);
};

int cma_allocator_setopt(struct mmz_allocator *allocator);
int ot_allocator_setopt(struct mmz_allocator *allocator);

int do_mmb_alloc(ot_mmb_t *mmb);
ot_mmb_t *mmb_real_alloc(const ot_mmz_alloc_para_in *alloc_para, ot_mmz_t *fixed_mmz,
    unsigned long fixed_start, unsigned long size);

#endif
