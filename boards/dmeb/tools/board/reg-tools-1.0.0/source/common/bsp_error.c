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

#include <stdio.h>
#include <stdlib.h>
#include "bsp_config.h"
#include "bsp_dbg.h"
#include "bsp_error.h"

#ifdef LOGQUEUE
#include "bsp_message.h"
#endif

#define STRFMT_ERRCODE "%#010lX"

#ifdef DEBUG
void err_exit(const char *msg, int err_code)
{
	if (msg == NULL) {
		printf("msg is null!\n");
		return;
	}

	write_log_error("%s exit:"STRFMT_ERRCODE".{%s:%d}\n", msg, err_code, __FILE__, __LINE__);
	printf("[END]\n");
	exit(err_code);
}
#else
void err_exit(const char *msg, int err_code)
{
	if (msg == NULL) {
		printf("msg is null!\n");
		return;
	}

	printf("[END]\n");
	(exit(err_code));
}
#endif
