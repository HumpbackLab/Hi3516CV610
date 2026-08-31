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
#include "sample_aidetect_common.h"
#include "sample_common_ai.h"

#define OT_SAMPLE_STR_LEN               PATH_MAX
#define OT_SAMPLE_AIDETECT_PATH_LEN     PATH_MAX

static td_bool g_show_help = TD_FALSE;
static td_bool g_save_file = TD_FALSE;
static td_s32 g_path_or_mem = OT_AIDETECT_MODEL_LOAD_FROM_MEMORY; // 0: load model from memory, 1: load model from path
static td_char g_res_path[OT_SAMPLE_AIDETECT_PATH_LEN] = "";
static td_char g_model_path[OT_SAMPLE_AIDETECT_PATH_LEN] = "";
static ot_size g_image_size = { 0 };

static td_void sample_aidetect_usage(td_char **argv)
{
    (td_void)printf("usage: %s [i:m:s:hv]\n", argv[0]);
    (td_void)printf("\t  -h   show this info\n");
    (td_void)printf("\t  -i   input file path, yuv name or directory of yuv\n");
    (td_void)printf("\t  -m   model path\n");
    (td_void)printf("\t  -s   size of image, width x height\n");
    (td_void)printf("\t  -v   input model file or memory. Reading from memory by default. Add to read from path\n");
    (td_void)printf("\t  -o   save the results\n");
    (td_void)printf("example:\n");
    (td_void)printf("\t  %s -h\n", argv[0]);
    (td_void)printf("\t  %s -m ./model.bin -i ./image.yuv -s 1920x1080 -v\n", argv[0]);
    (td_void)printf("\t  %s -m ./model.bin -i ./dir -s 1920x1080 -v\n", argv[0]);
}

static td_s32 sample_aidetect_parse_param(td_s32 argc, td_char *argv[])
{
    td_s32 c;
    td_char tmp_str[OT_SAMPLE_STR_LEN] = { 0 };

    while ((c = getopt(argc, argv, "i:m:s:hvo")) != EOF) {
        switch (c) {
            case 'i':
                sample_common_ai_log_check_return(
                    strncpy_s(tmp_str, OT_SAMPLE_STR_LEN - 1, optarg, strlen(optarg)) != EOK, TD_FAILURE,
                    "get image path failed!");
                sample_common_ai_log_check_return(realpath(tmp_str, g_res_path) == TD_NULL, TD_FAILURE,
                    "%s image path convert real path failed !!", tmp_str);
                break;
            case 'v':
                g_path_or_mem = OT_AIDETECT_MODEL_LOAD_FROM_PATH;
                break;
            case 'm':
                sample_common_ai_log_check_return(
                    strncpy_s(tmp_str, OT_SAMPLE_STR_LEN - 1, optarg, strlen(optarg)) != EOK, TD_FAILURE,
                    "get model path failed!");
                sample_common_ai_log_check_return(realpath(tmp_str, g_model_path) == TD_NULL, TD_FAILURE,
                    "%s model path convert real path failed !!", tmp_str);
                break;
            case 'h':
                g_show_help = TD_TRUE;
                break;
            case 's':
                sample_common_ai_log_check_return(
                    strncpy_s(tmp_str, OT_SAMPLE_STR_LEN - 1, optarg, strlen(optarg)) != EOK, TD_FAILURE,
                    "get image size failed!");
                sample_common_ai_log_check_return(sample_common_ai_get_image_size(&g_image_size, tmp_str, strlen(tmp_str)) != TD_SUCCESS, TD_FAILURE,
                    "sample_common_get_image_size failed");
                break;
            case 'o':
                g_save_file = TD_TRUE;
                break;
            default:
                sample_aidetect_usage(argv);
                return TD_FAILURE;
        }
    }
    return TD_SUCCESS;
}

static td_s32 sample_aidetect_check_param()
{
    if ((access(g_model_path, F_OK) != 0) || (access(g_res_path, F_OK) != 0)) {
        (td_void)printf("model file path[%s] or res file path[%s] not exist.\n", g_model_path, g_res_path);
        return TD_FAILURE;
    }

    if (g_image_size.width == 0 || g_image_size.height == 0) {
        (td_void)printf("image width(%u) or height(%u) is 0\n", g_image_size.width, g_image_size.height);
        return TD_FAILURE;
    }
    return TD_SUCCESS;
}

static td_void sample_aidetect_print_param()
{
    (td_void)printf("==================== Input Param ====================\n");
    if (g_path_or_mem == OT_AIDETECT_MODEL_LOAD_FROM_MEMORY) {
        (td_void)printf("Read model from memory\n");
    } else {
        (td_void)printf("Read model from path\n");
    }
    (td_void)printf("Model path: %s\n", g_model_path);
    (td_void)printf("Image path: %s\n", g_res_path);
    (td_void)printf("Image size: %ux%u\n", g_image_size.width, g_image_size.height);
}

int main(int argc, char *argv[])
{
    td_s32 ret = sample_aidetect_parse_param(argc, argv);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE,
        "sample_aidetect_parse_param error, please check your param!");

    if (g_show_help == TD_TRUE) {
        sample_aidetect_usage(argv);
        return TD_SUCCESS;
    }

    ret = sample_aidetect_check_param();
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, show_help, "aidetect check arguments failed!");

    sample_aidetect_print_param();

    ret = sample_aidetect_sys_init();
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_vb_init failed!");

    ret = sample_aidetect_init(g_path_or_mem, g_model_path);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, sys_exit, "sample_aidetect_init error!!");

    // show model info
    ret = sample_aidetect_show_model_info();
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, aidetect_deinit, "sample_aidetect_show_model_info error !!");

    // set & get param
    ret = sample_aidetect_get_set_param();
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, aidetect_deinit, "sample_aidetect_get_param_attr error !!");
    ret = sample_aidetect_get_set_attr();
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, aidetect_deinit, "sample_aidetect_set_param_attr error !!");

   // process
    ret = sample_aidetect_process(&g_image_size, g_res_path, g_save_file);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, aidetect_deinit, "sample_aidetect_process error !!");

aidetect_deinit:
    (td_void)sample_aidetect_deinit();
sys_exit:
    (td_void)sample_aidetect_sys_exit();
    return ret;
show_help:
    sample_aidetect_usage(argv);
    return TD_FAILURE;
}
