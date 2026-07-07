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

#ifndef SAMPLE_FUNC_H
#define SAMPLE_FUNC_H

#include "ot_type.h"

td_s32 sample_symc_clearkey(td_void);
td_s32 sample_symc_rootkey(td_void);
td_s32 sample_symc_mac(td_void);
td_s32 sample_hash(td_void);
td_s32 sample_pbkdf2(td_void);
td_s32 sample_trng(td_void);
td_s32 sample_rsa(td_void);
td_s32 sample_ecc(td_void);
td_s32 sample_sm4(td_void);
td_s32 sample_sm3(td_void);
td_s32 sample_sm2(td_void);


#endif
