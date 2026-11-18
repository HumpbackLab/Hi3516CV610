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

#ifndef SAMPLE_AIDETECT_COMMON
#define SAMPLE_AIDETECT_COMMON

#include "ss_mpi_aidetect.h"

typedef struct {
    td_phys_addr_t phys_addr;
    td_void *virt_addr;
} memory_struct;

td_s32 sample_aidetect_init(td_s32 load_mode, td_char *model_path);
td_s32 sample_aidetect_deinit();
td_s32 sample_aidetect_show_model_info();
td_s32 sample_aidetect_get_set_attr();
td_s32 sample_aidetect_get_set_param();
td_void sample_aidetect_deinit_result(ot_aidetect_result_array *result);
td_s32 sample_aidetect_process(ot_size *image_size, td_char *res_path, td_bool save_file);
td_s32 sample_aidetect_sys_init();
td_s32 sample_aidetect_sys_exit();
#endif
