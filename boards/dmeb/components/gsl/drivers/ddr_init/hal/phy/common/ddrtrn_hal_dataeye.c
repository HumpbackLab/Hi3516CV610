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
#include "hal/ddrtrn_hal_context.h"

#ifdef DDR_DATAEYE_TRAINING_CONFIG
unsigned int ddrtrn_hal_dataeye_get_dm(void)
{
	unsigned int byte_index = ddrtrn_hal_get_cur_byte();
	return (ddrtrn_reg_read(ddrtrn_hal_get_cur_phy() +
		ddrtrn_hal_phy_dxnwdqnbdl2(ddrtrn_hal_get_rank_id(), byte_index)) >>
		PHY_WDM_BDL_BIT) & PHY_BDL_MASK;
}

void ddrtrn_hal_dataeye_set_dq_sum(unsigned int dq_sum)
{
	unsigned int byte_index = ddrtrn_hal_get_cur_byte();
	ddrtrn_reg_write((dq_sum & PHY_BDL_MASK) << PHY_WDM_BDL_BIT,
					 ddrtrn_hal_get_cur_phy() + ddrtrn_hal_phy_dxnwdqnbdl2(ddrtrn_hal_get_rank_id(), byte_index));
}

unsigned int ddrtrn_hal_get_dq_type(void)
{
	return ddrtrn_reg_read(DDR_REG_BASE_SYSCTRL + SYSCTRL_DDR_TRAINING_DQ_TYPE);
}

void ddrtrn_hal_set_dq_type(unsigned int dq_check_type)
{
	ddrtrn_reg_write(dq_check_type, DDR_REG_BASE_SYSCTRL + SYSCTRL_DDR_TRAINING_DQ_TYPE);
}
#endif /* DDR_DATAEYE_TRAINING_CONFIG */
