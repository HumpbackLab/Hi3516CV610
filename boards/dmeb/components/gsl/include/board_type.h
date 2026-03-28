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
#ifndef __BOARD_TYPE_H_
#define __BOARD_TYPE_H_

#define FRAME_LEN    4

#define OFFSET_8_BITS    8
#define OFFSET_16_BITS   16
#define OFFSET_24_BITS   24
#define OFFSET_27_BITS   27

#define BOARD_TYPE_FRAME_LEN   11
#define BOARD_TYPE_PAYLOAD_LEN  8
#define BOOT_TABLE_MAGIC 0x2b8c6e1a1a6e8c2b
#define BOOT_TABLE_VERSION_LEN 16
#define BOOT_TABLE_TIME_LEN 32
#define BOOT_TABLE_NAME_LEN 128
#define HEADINFO_LENTH  0xB8 /* magic(8bytes) + ver(16bytes) + time(32bytes) + table name(128bytes) */

typedef struct {
	unsigned long long magic;
	char ddr_table_version[BOOT_TABLE_VERSION_LEN];
	char ddr_table_gen_time[BOOT_TABLE_TIME_LEN];
	char ddr_table_name[BOOT_TABLE_NAME_LEN];
} ddr_table_info;

int build_board_type_frame(unsigned int type, unsigned char *frame, unsigned int frame_len);
unsigned int get_board_param_index(void);

#endif /* __BOARD_TYPE_H_ */
