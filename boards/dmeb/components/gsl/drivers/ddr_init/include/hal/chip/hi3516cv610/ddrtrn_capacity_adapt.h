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

#ifndef DDRTRN_CAPACITY_ADAPT_H
#define DDRTRN_CAPACITY_ADAPT_H

#include "ddrtrn_training.h"

struct ddr_capat_by_phy {
	unsigned int capat_low16bit;
	unsigned int capat_high16bit;
	unsigned int capacity;
};

struct ddr_capat_phy_all {
	struct ddr_capat_by_phy phy_capat[DDR_PHY_NUM];
	unsigned int ddr_capat_sum;
	unsigned int cur_phy_rank_num[DDR_PHY_NUM];
};

void ddrtrn_chsel_remap_func(void);
#endif /* DDRTRN_CAPACITY_ADAPT_H */
