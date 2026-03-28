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
#ifndef CRYPTO_PLATFORM_H
#define CRYPTO_PLATFORM_H

#include "crypto_features.h"

/* Register Base Addr. */
#define SEC_SUBSYS_BASE_ADDR    0x10100000

#define SPACC_REG_BASE_ADDR     (SEC_SUBSYS_BASE_ADDR + 0xF0000)
#define SPACC_REG_SIZE          (0x10000)

#define TRNG_REG_BASE_ADDR      (SEC_SUBSYS_BASE_ADDR + 0xEE000)
#define TRNG_REG_SIZE           (0x1000)

#define PKE_REG_BASE_ADDR       (SEC_SUBSYS_BASE_ADDR + 0xEC000)
#define PKE_REG_SIZE            (0x2000)

#define CA_MISC_REG_BASE_ADDR   (SEC_SUBSYS_BASE_ADDR + 0xE8000)
#define CA_MISC_REG_SIZE        (0x1000)

#define KM_REG_BASE_ADDR        (SEC_SUBSYS_BASE_ADDR + 0xEA000)
#define KM_REG_SIZE             (0x2000)

#define OTPC_BASE_ADDR          (SEC_SUBSYS_BASE_ADDR + 0xE0000)
#define OTPC_ADDR_SIZE          (0x2000)
#endif
