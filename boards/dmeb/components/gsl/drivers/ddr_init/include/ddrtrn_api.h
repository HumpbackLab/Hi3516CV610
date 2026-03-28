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

#ifndef DDR_API_H
#define DDR_API_H

enum ddrtrn_training_item {
	DDR_HW_TRAINING = 0,
	DDR_SW_TRAINING,
	DDR_PCODE_TRAINING,
	DDR_AC_TRAINING,
	DDR_ADJUST_TRAINING,
	DDR_DATAEYE_TRAINING,
	DDR_DCC_TRAINING,
	DDR_GATE_TRAINING,
	DDR_MPR_TRAINING,
	DDR_LPCA_TRAINING,
	DDR_VREF_TRAINING,
	DDR_WL_TRAINING,
	DDR_MAX_TRAINING
};

int bsp_ddrtrn_resume(void);
int bsp_ddrtrn_suspend(void);
int ddrtrn_training(unsigned int hw_item_mask, unsigned int sw_item_mask, int low_freq_flag, unsigned int is_dvfs);
int ddrtrn_start(unsigned int *ddr_size);
void bsp_ddrtrn_enter_lp_mode(void);
void bsp_ddrtrn_exit_lp_mode(void);
#endif
