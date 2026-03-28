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
#include "types.h"
#include "platform.h"
#include "lib.h"
#include "checkup.h"
#include "common.h"
#include "cipher.h"

void clean_boot_img_addr_size(void)
{
	reg_set(BOOT_IMG_ADDR_REG_ADDR, 0);
	reg_set(BOOT_IMG_SIZE_REG_ADDR, 0);
}

void add_boot_img_size(u32 size)
{
	u32 val;
	val = reg_get(BOOT_IMG_SIZE_REG_ADDR);
	val += size;
	reg_set(BOOT_IMG_SIZE_REG_ADDR, val);
}

void set_verify_backup_img_reg(unsigned int type)
{
	/* Set verify_backup_img flag to type */
	reg_setbits(VERIFY_BACKUP_IMAGE_REG_ADDR, BACKUP_IMG_FLAG_OFFSET, BACKUP_IMG_FLAG_WIDTH, type);
}

u32 get_verify_backup_img_reg(void)
{
	return reg_getbits(VERIFY_BACKUP_IMAGE_REG_ADDR, BACKUP_IMG_FLAG_OFFSET, BACKUP_IMG_FLAG_WIDTH);
}
