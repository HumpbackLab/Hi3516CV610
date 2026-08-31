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

#ifndef SAMPLE_AIVSR_COMMON
#define SAMPLE_AIVSR_COMMON

#include <limits.h>
#include "ss_mpi_aidetect.h"
#include "ss_mpi_aivsr.h"

#define OT_MODEL_LOAD_FROM_MEMORY       0
#define OT_MODEL_LOAD_FROM_PATH         1
#define BASE_FEATURE_NAME_LEN           256
#define BASE_FEATURE_FILE_PATH_LEN      PATH_MAX

enum case_index {
    CASE_FACE_CAPTURE = 0,
    CASE_VEHICLE_LICENSE_PLATE_RECOGNIZE,
    CASE_FACE_BASE_DATA,
    CASE_FACE_RECOGNIZE,
    CASE_BUTT
};

typedef struct {
    td_s32 sample_index;
    td_char fr_db_name[BASE_FEATURE_NAME_LEN];
    td_char fr_db_save_path[BASE_FEATURE_FILE_PATH_LEN];
    td_char fr_db_dir_path[BASE_FEATURE_FILE_PATH_LEN];
} fr_db_struct;

td_s32 sample_aivsr_run_face_capture(td_s32 load_mode, ot_size *image_size, td_char *image_path);
td_s32 sample_aivsr_run_vlpr(td_s32 load_mode, ot_size *image_size, td_char *image_path);
td_s32 sample_aivsr_run_fr(td_s32 load_mode, ot_size *image_size, td_char *image_path, fr_db_struct *fr_db_path);
td_s32 sample_aivsr_sys_init();
td_s32 sample_aivsr_sys_exit();

#endif
