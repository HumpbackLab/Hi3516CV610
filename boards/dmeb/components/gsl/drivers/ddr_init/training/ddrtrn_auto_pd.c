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

#ifdef DDR_AUTO_PD_CONFIG
/* ddr DMC auto power down config
 * the value should config after trainning, or it will cause chip compatibility problems
 */
void ddrtrn_dmc_auto_power_down_cfg(void)
{
	ddrtrn_hal_dmc_auto_pd_by_phy(DDR_REG_BASE_PHY0, DDR_REG_BASE_DMC0, DDR_REG_BASE_DMC1);
#ifdef DDR_REG_BASE_PHY1
	ddrtrn_hal_dmc_auto_pd_by_phy(DDR_REG_BASE_PHY1, DDR_REG_BASE_DMC2, DDR_REG_BASE_DMC3);
#endif
#ifdef DDR_REG_BASE_PHY2
	ddrtrn_hal_dmc_auto_pd_by_phy(DDR_REG_BASE_PHY2, DDR_REG_BASE_DMC4, DDR_REG_BASE_DMC5);
#endif
}
#endif /* DDR_AUTO_PD_CONFIG */
