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
#if !defined( BSP_MESSAGE_H__ )

#if defined(MULTI_TASK_LOGQUEUE)
#ifdef OS_LINUX
#include <pthread.h>
#endif
#endif

#define BSP_MESSAGE_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */


typedef struct log_queue_stru {
	/** Message queue lock */
#if defined(MULTI_TASK_LOGQUEUE)
	pthread_mutex_t mutex_lock;
#endif
	unsigned char uc_min_level;
	unsigned long len_msg;
	char *p_msg;
} log_queue;


log_queue *log_get_global_queue(void);

int bsp_log_create(log_queue *p_log_queue, unsigned char min_level, unsigned long len_msg);

void bsp_log_destroy(log_queue *p_log_queue);


void bsp_log_msg(log_queue *p_log_queue,
		unsigned int uc_log_level,
		char *psz_format, ...);

void bsp_log_msg_va(log_queue  *p_log_queue,
		   unsigned int uc_log_level,
		   const char *psz_format, va_list args);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
