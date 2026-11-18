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

#ifndef AV_LIST_H
#define AV_LIST_H

#include <pthread.h>
#include "mw_type.h"
#include "list.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define AV_COMPARE_EQUAL     0
#define AV_COMPARE_NO_EQUAL  1

typedef struct {
    struct list_head header;
    pthread_mutex_t list_lock;
    td_u32 max_node_num;
} av_list_instance;

typedef td_s32 (*av_list_compare_callback)(const td_void *priv, const td_void *condition);

td_s32 av_list_create(av_list_instance **list_hdr, td_u32 max_list_node);

td_s32 av_list_destroy(av_list_instance *list_instance);

td_s32 av_list_add_node(av_list_instance *list_instance, const td_void *priv);

td_s32 av_list_del_node(av_list_instance *list_instance, const td_void *priv);

td_bool av_list_check_exist(av_list_instance *list_instance, const td_void *priv);

td_void *av_list_find_node_with_compare(av_list_instance *list_instance,
    av_list_compare_callback compare_cbk, const td_void *condition);

td_void *av_list_get_next(av_list_instance *list_instance, const td_void *priv);

td_s32 av_list_count(av_list_instance *list_instance, td_u32 *count);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif /* AV_LIST_H */
