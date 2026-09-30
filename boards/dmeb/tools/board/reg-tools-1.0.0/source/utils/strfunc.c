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

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bsp_type.h"
#include "strfunc.h"

#define HEX_HEAD_LEN 2
#define DECIMAL 10
#define HEXADECIMAL 16

int str2number(const char *str, unsigned long *number)
{
	const char *start_ptr = NULL;
	char *end_ptr = NULL;
	int radix;

	if (str == NULL || number == NULL)
		return TD_FAILURE;

	errno = 0;
	if (*str == '0' && (*(str + 1) == 'x' || *(str + 1) == 'X')) {
		if (*(str + HEX_HEAD_LEN) == '\0')
			return TD_FAILURE;
		start_ptr = str + HEX_HEAD_LEN;
		radix = HEXADECIMAL;
	} else {
		start_ptr = str;
		radix = DECIMAL;
	}
	unsigned long val = strtoul(start_ptr, &end_ptr, radix);
	if ((errno == ERANGE && val == ULONG_MAX) || (start_ptr + strlen(start_ptr)) != end_ptr) {
		printf("failed: please check input value %s\n", str);
		return TD_FAILURE;
	}
	*number = val;

	return TD_SUCCESS;
}
