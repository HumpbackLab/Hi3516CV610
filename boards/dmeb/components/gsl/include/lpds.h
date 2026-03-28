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
#ifndef __LPDS_H_
#define __LPDS_H_
#include "types.h"
void clear_lpds(void);
int get_low_power_mode(void);
void set_low_power_mode(void);
void enable_lpds_lock(void);
int calculate_all_lpds_data(void);
int verify_all_lpds_data(void);
int lpds_hash_get(u8 *lpds_hash, u32 lpds_hash_addr, u32 hash_len);

#endif /* __LPDS_H_ */
