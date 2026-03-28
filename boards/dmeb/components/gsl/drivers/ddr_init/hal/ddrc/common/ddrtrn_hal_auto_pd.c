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

#include "ddrtrn_training.h"

void ddrtrn_hal_dmc_auto_pd_by_phy(unsigned int base_phy, unsigned int dmc0, unsigned int dmc1)
{
	unsigned int dmc_pd0;
	unsigned int pd_prd;
	dmc_pd0 = ddrtrn_reg_read(dmc0 + DDR_DMC_CFG_PD);
	pd_prd = (dmc_pd0 >> DMC_CFG_PD_PRD_BIT) & DMC_CFG_PD_PRD_MASK;
	if (pd_prd == 0)
		return;
	if ((ddrtrn_reg_read(base_phy + DDR_PHY_DRAMCFG) &
			PHY_DRAMCFG_TYPE_MASK) == PHY_DRAMCFG_TYPE_LPDDR4) {
		ddrtrn_reg_write(dmc_pd0 | (0x1 << DMC_CFG_PD_EN_BIT), dmc0 + DDR_DMC_CFG_PD);
		ddrtrn_reg_write(ddrtrn_reg_read(dmc1 + DDR_DMC_CFG_PD) | (0x1 << DMC_CFG_PD_EN_BIT), dmc1 + DDR_DMC_CFG_PD);
	} else {
		ddrtrn_reg_write(dmc_pd0 | (0x1 << DMC_CFG_PD_EN_BIT), dmc0 + DDR_DMC_CFG_PD);
	}
}

