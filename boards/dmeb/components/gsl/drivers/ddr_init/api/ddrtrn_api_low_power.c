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

#include "ddrtrn_api.h"
#include "ddrtrn_training.h"
#include "hal/ddrtrn_hal_context.h"
#ifdef DDR_LOW_POWER_CONFIG
void bsp_ddrtrn_enter_lp_mode(void)
{
	struct ddrtrn_hal_context ctx;
	struct ddrtrn_hal_phy_all phy_all;
	ddrtrn_hal_set_cfg_addr((uintptr_t)&ctx, (uintptr_t)&phy_all);
	ddrtrn_hal_cfg_init();
	ddrtrn_enter_lp_mode();
}

void bsp_ddrtrn_exit_lp_mode(void)
{
	struct ddrtrn_hal_context ctx;
	struct ddrtrn_hal_phy_all phy_all;
	ddrtrn_hal_set_cfg_addr((uintptr_t)&ctx, (uintptr_t)&phy_all);
	ddrtrn_hal_cfg_init();
	ddrtrn_exit_lp_mode();
}
#else
void bsp_ddrtrn_enter_lp_mode(void)
{
	return;
}

void bsp_ddrtrn_exit_lp_mode(void)
{
	return;
}
#endif
