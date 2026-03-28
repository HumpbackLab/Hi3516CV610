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

#ifndef DDRTRN_GET_DDR_SIZE_H
#define DDRTRN_GET_DDR_SIZE_H

#define WINDING_STEP                 0x4000 /* unit:KB, equal to 16MB */
#define DDR_MAX_CAPAT                0x80000 /* unit: KB, equal to 512MB */

#define DDR_STORE_NUM  4 /* 1:4Byte */

#define DDR_WINDING_NUM1  0x12345678
#define DDR_WINDING_NUM2  0xedcba987

struct ddr_data {
	unsigned int reg_val[DDR_STORE_NUM];
};
#endif /* DDRTRN_GET_DDR_SIZE_H */
