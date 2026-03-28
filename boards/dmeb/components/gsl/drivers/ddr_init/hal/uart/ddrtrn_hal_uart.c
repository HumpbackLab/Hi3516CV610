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
#include "hal/uart/ddrtrn_uart.h"

/* DDR console get char */
int ddrtrn_hal_console_getc(void)
{
	unsigned int count;
	unsigned int data;
	/* Wait until there is data in the FIFO */
	count = DDR_HWR_WAIT_TIMEOUT;
	while (count--) {
		if ((ddrtrn_reg_read(DDR_UART_BASE_REG + UART_PL01X_FR) & UART_PL01X_FR_RXFE) == 0)
			break;
	}
	if (count == DDR_HWR_WAIT_TIMEOUT) {
		ddrtrn_error("ddr console get char error");
		return -1;
	}
	data = ddrtrn_reg_read(DDR_UART_BASE_REG + UART_PL01X_DR);
	/* Check for an error flag */
	if (data & 0xFFFFFF00) {
		/* Clear the error */
		ddrtrn_reg_write(0xFFFFFFFF, DDR_UART_BASE_REG + UART_PL01X_ECR);
		return -1;
	}
	return (int)data;
}
