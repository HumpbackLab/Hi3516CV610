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

#ifndef DDRTRN_UART_H
#define DDRTRN_UART_H

#define DDR_UART_BASE_REG  0x12090000
#define UART_PL01X_FR      0x18 /* Flag register (Read only). */
#define UART_PL01X_FR_RXFE 0x10
#define UART_PL01X_DR      0x00 /* Data read or written from the interface. */
#define UART_PL01X_ECR     0x04 /* Error clear register (Write). */
#endif /* DDRTRN_UART_H */
