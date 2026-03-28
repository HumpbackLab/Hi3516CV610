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

#ifndef DDR_EXEC_TIME_H
#define DDR_EXEC_TIME_H

#define REG_BASE_TIMER01 0xF8002000
#define REG_TIMER_LOAD 0x0
#define REG_TIMER_VALUE 0x4
#define REG_TIMER_CONTROL 0x8
#define TIMER_EN_VAL   (0x1 << 7) /* [7]timeren */
#define TIMER_MODE_VAL (0x1 << 6) /* [6]timermode */
#define TIMER_PRE_VAL  (0x0 << 2) /* [3:2]timerpre */
#define TIMER_SIZE_VAL (0x1 << 1) /* [1]timersize */

#define INITIAL_COUNT_VAL 0xffffffff
#define CLOCK_FREQ   24 /* 24MHz */

#endif /* DDR_EXEC_TIME_H */
