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
#include "crc.h"

const unsigned short g_crc_ta[16]__attribute__((aligned(8))) = { \
						0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7, \
						0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef \
						};
unsigned short cal_crc_perbyte(unsigned char byte, unsigned short crc)
{
	unsigned char  da;
	da = ((unsigned char)(crc >> BIT_CNT_8)) >> BIT_CNT_4;
	crc <<= BIT_CNT_4;
	crc ^= (unsigned short)g_crc_ta[da ^ (byte >> BIT_CNT_4)];
	da = ((unsigned char)(crc >> BIT_CNT_8)) >> BIT_CNT_4;
	crc <<= BIT_CNT_4;
	crc ^= (unsigned short)g_crc_ta[da ^ (byte & 0x0f)];
	return (crc);
}

