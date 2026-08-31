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

#include <limits.h>
#include "securec.h"
#include "sample_common_ai.h"
#include "sample_aivsr_common.h"

#define OT_SAMPLE_STR_LEN               PATH_MAX

static td_s32 g_sample_index = -1;
static td_bool g_show_help = TD_FALSE;
static td_s32 g_path_or_mem = OT_MODEL_LOAD_FROM_MEMORY;
static td_char g_image_path[BASE_FEATURE_FILE_PATH_LEN] = { 0 };
static ot_size g_image_size = { 0 };
static fr_db_struct g_fr_db_path = { 0 };

static td_void sample_aivsr_usage(td_char **argv)
{
    (td_void)printf("usage: %s [c:m:f:i:vhn:p:o:d:]\n", argv[0]);
    (td_void)printf("\t  -c:   sample case\n");
    (td_void)printf("\t\t  0) face_capture\n");
    (td_void)printf("\t\t  1) vehicle_plate_recognize\n");
    (td_void)printf("\t\t  2) face_data_base_create\n");
    (td_void)printf("\t\t  3) face_recognize\n");
    (td_void)printf("\t  -h:   show this info\n");
    (td_void)printf("\t  -p:   input nv21 image file path\n");
    (td_void)printf("\t  -s:   input size of image, width x height\n");
    (td_void)printf("\t  -v:   input model file or memory. Reading from memory by default. Add to read from path\n");
    (td_void)printf("\t  -n:   input fr database name.\n");
    (td_void)printf("\t  -o:   input save the fr database file name\n");
    (td_void)printf("\t  -d:   input databases dir path\n");
    (td_void)printf("example:\n");
    (td_void)printf("\t  %s -h\n", argv[0]);
    (td_void)printf("\t  %s -c 0 -p /xxx/xxx/xxx.yuv -s 1920x1080\n", argv[0]);
    (td_void)printf("\t  %s -c 1 -p /xxx/xxxx/xxx.yuv -s 1920x1080 -v\n", argv[0]);
    (td_void)printf("\t  %s -c 2 -n xxx -p /xxxx/xxxx/xxx.yuv -s 1920x1080 -o /xxxx/xxxx/xxx.txt \n", argv[0]);
    (td_void)printf("\t  %s -c 3 -p /xxxx/xxxx/xxx.yuv -s 1920x1080 -d /xxxx/xxxx/database \n", argv[0]);
}

static td_s32 sample_aivsr_parse_argv(td_s32 argc, td_char *argv[])
{
    td_s32 c;
    td_char *endptr = NULL;
    td_s32 base = 10;
    td_char tmp_str[OT_SAMPLE_STR_LEN] = { 0 };
    while ((c = getopt(argc, argv, "c:vhn:p:s:o:d:")) != EOF) {
        switch (c) {
            case 'c':
                g_sample_index = strtol(optarg, &endptr, base);
                break;
            case 'h':
                g_show_help = TD_TRUE;
                return TD_SUCCESS;
            case 'v':
                g_path_or_mem = OT_MODEL_LOAD_FROM_PATH;
                break;
            case 'n':
                sample_common_ai_log_check_return(
                    strncpy_s(g_fr_db_path.fr_db_name, sizeof(g_fr_db_path.fr_db_name) - 1, optarg, strlen(optarg)) != EOK,
                    TD_FAILURE, "strncpy_s face database_name failed!");
                break;
            case 'p':
                sample_common_ai_log_check_return(
                    strncpy_s(g_image_path, BASE_FEATURE_FILE_PATH_LEN - 1, optarg, strlen(optarg)) != EOK, TD_FAILURE,
                    "strncpy_s failed!");
                break;
            case 's':
                sample_common_ai_log_check_return(
                    strncpy_s(tmp_str, OT_SAMPLE_STR_LEN - 1, optarg, strlen(optarg)) != EOK, TD_FAILURE,
                    "strncpy_s face image size failed!");
                sample_common_ai_log_check_return(sample_common_ai_get_image_size(&g_image_size, tmp_str, strlen(tmp_str)) != TD_SUCCESS, TD_FAILURE,
                    "sample_get_size failed");
                break;
            case 'o':
                sample_common_ai_log_check_return(
                    strncpy_s(g_fr_db_path.fr_db_save_path, BASE_FEATURE_FILE_PATH_LEN - 1, optarg, strlen(optarg)) != EOK,
                    TD_FAILURE, "strncpy_s database feature file path failed!");
                break;
            case 'd':
                sample_common_ai_log_check_return(
                    strncpy_s(g_fr_db_path.fr_db_dir_path, BASE_FEATURE_FILE_PATH_LEN - 1, optarg, strlen(optarg)) != EOK,
                    TD_FAILURE, "strncpy_s database direstory path failed!");
                break;
            default:
                sample_aivsr_usage(argv);
                return TD_FAILURE;
        }
    }

    return TD_SUCCESS;
}

static td_s32 sample_aivsr_check_argv()
{
    if (g_sample_index < 0 || g_sample_index >= CASE_BUTT) {
        (td_void)printf("index should be between 0 ~ %d\n", CASE_BUTT - 1);
        return TD_FAILURE;
    }
    if ((access(g_image_path, F_OK) != 0)) {
        (td_void)printf("image file path[%s] not exist.\n", g_image_path);
        return TD_FAILURE;
    }
    if (g_image_size.width == 0 || g_image_size.height == 0) {
        (td_void)printf("image width(%u) or height(%u) is 0\n", g_image_size.width, g_image_size.height);
        return TD_FAILURE;
    }
    return TD_SUCCESS;
}

static td_void sample_aivsr_print_argv()
{
    (td_void)printf("==================== Input Param ====================\n");
    if (g_path_or_mem == OT_MODEL_LOAD_FROM_MEMORY) {
        (td_void)printf("Read model from memory\n");
    } else {
        (td_void)printf("Read model from path\n");
    }
    td_char case_name[CASE_BUTT][32] = {        // 32: string length
        "FACE_CAPTURE",
        "VEHICLE_LICENSE_PLATE_RECOGNIZE",
        "FACE_BASE_DATA",
        "FACE_RECOGNIZE"
    };
    (td_void)printf("Case: %s\n", case_name[g_sample_index]);
    (td_void)printf("Image: %s\n", g_image_path);
    (td_void)printf("Image Resolution: %ux%u\n", g_image_size.width, g_image_size.height);

    if (g_sample_index == CASE_FACE_BASE_DATA) {
        (td_void)printf("Database save name: %s\n", g_fr_db_path.fr_db_name);
        (td_void)printf("Database save path: %s\n", g_fr_db_path.fr_db_save_path);
    }
    if (g_sample_index == CASE_FACE_RECOGNIZE) {
        (td_void)printf("Database dir path name: %s\n", g_fr_db_path.fr_db_dir_path);
    }
}

static td_s32 sample_aivsr_run_case()
{
    switch (g_sample_index) {
        case CASE_FACE_CAPTURE:
            return sample_aivsr_run_face_capture(g_path_or_mem, &g_image_size, g_image_path);
        case CASE_VEHICLE_LICENSE_PLATE_RECOGNIZE:
            return sample_aivsr_run_vlpr(g_path_or_mem, &g_image_size, g_image_path);
        case CASE_FACE_BASE_DATA:
        case CASE_FACE_RECOGNIZE:
            g_fr_db_path.sample_index = g_sample_index;
            return sample_aivsr_run_fr(g_path_or_mem, &g_image_size, g_image_path, &g_fr_db_path);
        default:
            (td_void)printf("case index is invalid!\n");
            return TD_FAILURE;
    }
}

int main(td_s32 argc, td_char *argv[])
{
    td_s32 ret = sample_aivsr_parse_argv(argc, argv);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "sample_aivsr_parse_argv failed!");
    if (g_show_help == TD_TRUE) {
        sample_aivsr_usage(argv);
        return TD_SUCCESS;
    }

    ret = sample_aivsr_check_argv();
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, show_help, "aivsr check arguments failed!");

    sample_aivsr_print_argv();

    ret = sample_aivsr_sys_init();
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_vb_init failed!");

    ret = sample_aivsr_run_case();
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, sys_deinit, "sample sample_aivsr_run_case error!!");

sys_deinit:
    (td_void)sample_aivsr_sys_exit();
    return ret;
show_help:
    sample_aivsr_usage(argv);
    return TD_FAILURE;
}
