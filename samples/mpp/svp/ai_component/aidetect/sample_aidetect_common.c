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

#include "sample_aidetect_common.h"
#include <dirent.h>
#include <ctype.h>
#include <sys/stat.h>
#include "securec.h"
#include "ss_mpi_vb.h"
#include "ss_mpi_sys.h"
#include "ot_math.h"
#include "sample_common_aidetect.h"
#include "sample_common_ai.h"
#include "sample_common.h"

#define OT_SAMPLE_AIDETECT_CHN_0        0
#define OT_SAMPLE_PATH_LEN              1024
#define OT_SAMPLE_FILE_ARRAY_LENGTH     10
#define OT_SAMPLE_DOUBLE                2

static memory_struct g_aidetect_model_mem = { 0 };
static ot_aidetect_model_info g_model_info = { 0 };

typedef struct {
    td_char **files;
    size_t capacity;
    size_t size;
} file_array;

static td_s32 sample_aidetect_init_input_model(td_s32 load_mode, td_char *model_path, ot_aidetect_input_model *input_model)
{
    if (load_mode == OT_AIDETECT_MODEL_LOAD_FROM_PATH) {
        input_model->model_load_mode = OT_AIDETECT_MODEL_LOAD_FROM_PATH;
        input_model->model = (td_void *)model_path;
        input_model->size = (td_u32)strlen(model_path);
    } else {
        input_model->model_load_mode = OT_AIDETECT_MODEL_LOAD_FROM_MEMORY;
        td_u32 file_size = 0;
        td_s32 ret = sample_common_ai_get_file_size(model_path, &file_size);
        sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "read model[%s] data error.", model_path);

        ret = ss_mpi_sys_mmz_alloc(&g_aidetect_model_mem.phys_addr, &g_aidetect_model_mem.virt_addr,
            TD_NULL, TD_NULL, file_size);
        sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_sys_mmz_alloc failed");

        ret = sample_common_ai_read_file(model_path, file_size, g_aidetect_model_mem.virt_addr);
        sample_common_ai_log_check_goto(ret != TD_SUCCESS, free_model, "sample_aidetect_read_file failed");

        input_model->model = g_aidetect_model_mem.virt_addr;
        input_model->size = file_size;
    }

    return TD_SUCCESS;
free_model:
    (td_void)ss_mpi_sys_mmz_free(g_aidetect_model_mem.phys_addr, g_aidetect_model_mem.virt_addr);
    g_aidetect_model_mem.phys_addr = 0;
    g_aidetect_model_mem.virt_addr = NULL;
    return TD_FAILURE;
}

static td_s32 sample_aidetect_deinit_input_model()
{
    if (g_aidetect_model_mem.phys_addr != 0 || g_aidetect_model_mem.virt_addr != NULL) {
        (td_void)ss_mpi_sys_mmz_free(g_aidetect_model_mem.phys_addr, g_aidetect_model_mem.virt_addr);
        g_aidetect_model_mem.phys_addr = 0;
        g_aidetect_model_mem.virt_addr = NULL;
    }
    return TD_SUCCESS;
}

td_s32 sample_aidetect_init(td_s32 load_mode, td_char *model_path)
{
    // create ot_aidetect_input_model
    ot_aidetect_input_model input_model;
    (td_void)memset_s(&input_model, sizeof(ot_aidetect_input_model), 0, sizeof(ot_aidetect_input_model));
    td_s32 ret = sample_aidetect_init_input_model(load_mode, model_path, &input_model);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "sample init aidetect input model error!!");

    // crate chn_attr
    ot_aidetect_chn_attr chn_attr;
    (td_void)memset_s(&chn_attr, sizeof(ot_aidetect_chn_attr), 0, sizeof(ot_aidetect_chn_attr));

    // create channel
    ret = ss_mpi_aidetect_create_chn(OT_SAMPLE_AIDETECT_CHN_0, &input_model, &chn_attr);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit, "ss_mpi_aidetect_create_chn error: %#x!!", ret);

deinit:
    (td_void)sample_aidetect_deinit_input_model();
    return ret;
}

td_s32 sample_aidetect_deinit()
{
    td_s32 ret = ss_mpi_aidetect_destroy_chn(OT_SAMPLE_AIDETECT_CHN_0);
    sample_common_ai_log_check(ret != TD_SUCCESS, "ss_mpi_aidetect_destroy_chn error: %#x!!", ret);
    return ret;
}

td_s32 sample_aidetect_show_model_info()
{
    (td_void)memset_s(&g_model_info, sizeof(ot_aidetect_model_info), 0, sizeof(ot_aidetect_model_info));
    td_s32 ret = ss_mpi_aidetect_get_model_info(OT_SAMPLE_AIDETECT_CHN_0, &g_model_info);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aidetect_get_model_info error: %#x!!",
        ret);

    (td_void)printf("==================== Model Info ====================\n");
    (td_void)printf("model support frame width: %u, model support frame height: %u\n",
        g_model_info.size.width, g_model_info.size.height);
    (td_void)printf("model support class num: %u\n", g_model_info.class_num);
    (td_void)printf("model support class type:|");
    for (td_u32 i = 0; i < g_model_info.class_num; ++i) {
        (td_void)printf(" %d |", g_model_info.classes[i]);
    }
    (td_void)printf("\n");
    return TD_SUCCESS;
}

static td_void sample_aidetect_print_chn_attr(const ot_aidetect_chn_attr *chn_attr)
{
    (td_void)printf("track num: %u\n", chn_attr->track_class_num);
    for (td_u32 i = 0; i < chn_attr->track_class_num; ++i) {
        printf("track type:%d, is_tracking: %d\n",
            chn_attr->track_class_attr[i].class_type, chn_attr->track_class_attr[i].track_en);
    }
    (td_void)printf("motion detect num: %u\n", chn_attr->motion_detect_class_num);
    for (td_u32 i = 0; i < chn_attr->motion_detect_class_num; ++i) {
        printf("motion type:%d, md_en: %d, motion2Still: %.2f, still2Motion: %.2f\n",
            chn_attr->motion_class_attr[i].class_type,
            chn_attr->motion_class_attr[i].md_en,
            chn_attr->motion_class_attr[i].md_motion2StillThresh,
            chn_attr->motion_class_attr[i].md_still2MotionThresh);
    }
}

td_s32 sample_aidetect_get_set_attr()
{
    ot_aidetect_chn_attr get_chn_attr;
    (td_void)memset_s(&get_chn_attr, sizeof(ot_aidetect_chn_attr), 0, sizeof(ot_aidetect_chn_attr));
    td_s32 ret = ss_mpi_aidetect_get_chn_attr(OT_SAMPLE_AIDETECT_CHN_0, &get_chn_attr);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aidetect_get_chn_attr error: %#x!!", ret);
    (td_void)printf("==================== Default Chn Attr ====================\n");
    sample_aidetect_print_chn_attr(&get_chn_attr);

    ot_aidetect_chn_attr set_chn_attr;
    (td_void)memset_s(&set_chn_attr, sizeof(ot_aidetect_chn_attr), 0, sizeof(ot_aidetect_chn_attr));

    set_chn_attr.track_class_num = get_chn_attr.track_class_num;
    for (td_u32 i = 0; i < get_chn_attr.track_class_num; ++i) {
        set_chn_attr.track_class_attr[i].class_type = get_chn_attr.track_class_attr[i].class_type;
        set_chn_attr.track_class_attr[i].track_en = get_chn_attr.track_class_attr[i].track_en;
        if (set_chn_attr.track_class_attr[i].class_type == OT_AIDETECT_CLASS_HUMAN ||
            set_chn_attr.track_class_attr[i].class_type == OT_AIDETECT_CLASS_VEHICLE) {
            set_chn_attr.track_class_attr[i].track_en = TD_TRUE;
        } else {
            set_chn_attr.track_class_attr[i].track_en = TD_FALSE;
        }
    }

    set_chn_attr.motion_detect_class_num = get_chn_attr.motion_detect_class_num;
    for (td_u32 i = 0; i < get_chn_attr.motion_detect_class_num; ++i) {
        set_chn_attr.motion_class_attr[i].class_type = get_chn_attr.motion_class_attr[i].class_type;
        set_chn_attr.motion_class_attr[i].md_en = get_chn_attr.motion_class_attr[i].md_en;
        if (set_chn_attr.motion_class_attr[i].class_type == OT_AIDETECT_CLASS_HUMAN ||
            set_chn_attr.motion_class_attr[i].class_type == OT_AIDETECT_CLASS_VEHICLE) {
            set_chn_attr.motion_class_attr[i].md_en = TD_TRUE;
            set_chn_attr.motion_class_attr[i].md_motion2StillThresh = 0.97; // 0.97: experience, the lower, the more likely to turn in still
            set_chn_attr.motion_class_attr[i].md_still2MotionThresh = 0.95; // 0.95: experience, the higher, the more likely to turn in motion
        } else {
            set_chn_attr.motion_class_attr[i].md_en = TD_FALSE;
        }
    }
    ret = ss_mpi_aidetect_set_chn_attr(OT_SAMPLE_AIDETECT_CHN_0, &set_chn_attr);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aidetect_set_chn_attr error: %#x!!", ret);

    (td_void)memset_s(&get_chn_attr, sizeof(ot_aidetect_chn_attr), 0, sizeof(ot_aidetect_chn_attr));
    ret = ss_mpi_aidetect_get_chn_attr(OT_SAMPLE_AIDETECT_CHN_0, &get_chn_attr);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aidetect_get_chn_attr error: %#x!!", ret);
    (td_void)printf("==================== new Chn Attr ====================\n");
    sample_aidetect_print_chn_attr(&get_chn_attr);

    return TD_SUCCESS;
}

td_s32 sample_aidetect_get_set_param()
{
    ot_aidetect_chn_param get_chn_param;
    (td_void)memset_s(&get_chn_param, sizeof(ot_aidetect_chn_param), 0, sizeof(ot_aidetect_chn_param));

    td_s32 ret = ss_mpi_aidetect_get_chn_param(OT_SAMPLE_AIDETECT_CHN_0, &get_chn_param);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aidetect_get_chn_param error: %#x!!", ret);

    (td_void)printf("==================== Default Chn Param ====================\n");
    (td_void)printf("preemp_en: %d, priority: %u, priority_up_step_timeout: %u, priority_up_top_timeout: %u\n",
        get_chn_param.model_priority.preemp_en, get_chn_param.model_priority.priority,
        get_chn_param.model_priority.priority_up_step_timeout, get_chn_param.model_priority.priority_up_top_timeout);
    (td_void)printf("detect num: %u\n", get_chn_param.detect_threshold_num);
    for (td_u32 i = 0; i < get_chn_param.detect_threshold_num; ++i) {
        printf("detect type:%d, threshold: %f, track_missing_frame_num: %u\n",
            get_chn_param.detect_threshold[i].class_type, get_chn_param.detect_threshold[i].detect_threshold,
            get_chn_param.detect_threshold[i].track_miss_frame_num);
    }

    ot_aidetect_chn_param set_chn_param;
    (td_void)memset_s(&set_chn_param, sizeof(ot_aidetect_chn_param), 0, sizeof(ot_aidetect_chn_param));
    set_chn_param.model_priority.preemp_en = get_chn_param.model_priority.preemp_en;
    set_chn_param.model_priority.priority = get_chn_param.model_priority.priority;
    set_chn_param.model_priority.priority_up_top_timeout = get_chn_param.model_priority.priority_up_top_timeout;
    set_chn_param.model_priority.priority_up_step_timeout = get_chn_param.model_priority.priority_up_step_timeout;
    set_chn_param.detect_threshold_num = get_chn_param.detect_threshold_num;
    for (td_u32 i = 0; i < get_chn_param.detect_threshold_num; ++i) {
        set_chn_param.detect_threshold[i].class_type = get_chn_param.detect_threshold[i].class_type;
        set_chn_param.detect_threshold[i].track_miss_frame_num = get_chn_param.detect_threshold[i].track_miss_frame_num;
        set_chn_param.detect_threshold[i].detect_threshold = get_chn_param.detect_threshold[i].detect_threshold;
    }
    ret = ss_mpi_aidetect_set_chn_param(OT_SAMPLE_AIDETECT_CHN_0, &set_chn_param);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aidetect_set_chn_param error: %#x!!", ret);

    return TD_SUCCESS;
}

static td_s32 sample_aidetect_init_result(ot_aidetect_result_array *result)
{
    (td_void)memset_s(result, sizeof(ot_aidetect_result_array), 0, sizeof(ot_aidetect_result_array));
    result->class_num = g_model_info.class_num;

    td_u32 i = 0;
    for (i = 0; i < result->class_num; ++i) {
        result->object_class[i].class_type = g_model_info.classes[i];
        result->object_class[i].object_capacity = OT_SAMPLE_AIDETECT_MAX_OUTPUT_RECT_NUM;
        result->object_class[i].objects = (ot_aidetect_object *)malloc(sizeof(ot_aidetect_object) *
            result->object_class[i].object_capacity);
        sample_common_ai_log_check_goto(result->object_class[i].objects == NULL, free_obj, "malloc result failed\n");
        (td_void)memset_s(result->object_class[i].objects,
            sizeof(ot_aidetect_object) * result->object_class[i].object_capacity, 0,
            sizeof(ot_aidetect_object) * result->object_class[i].object_capacity);
    }
    return TD_SUCCESS;
free_obj:
    for (td_u32 j = 0; j < i; ++j) {
        free(result->object_class[j].objects);
        result->object_class[j].objects = NULL;
    }
    return TD_FAILURE;
}

td_void sample_aidetect_deinit_result(ot_aidetect_result_array *result)
{
    if (result == TD_NULL) {
        return;
    }

    for (td_u32 i = 0; i < result->class_num; ++i) {
        if (result->object_class[i].objects != TD_NULL) {
            free(result->object_class[i].objects);
            result->object_class[i].objects = TD_NULL;
        }
    }
}

static td_s32 sample_aidetect_process_frame(ot_size *image_size, td_char *res_path, ot_aidetect_result_array *result)
{
    // prepare frame
    ot_video_frame frame;
    td_s32 ret = sample_common_ai_create_nv21_frame(image_size, &frame);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "sample_common_ai_create_nv21_frame fail!!");

    ret = sample_common_ai_read_nv21_frame(res_path, &frame);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame, "sample_aidetect_read_frame error");

    ret = sample_aidetect_init_result(result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame, "sample_aidetect_init_result error");

    ret = ss_mpi_aidetect_process(OT_SAMPLE_AIDETECT_CHN_0, &frame, result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame, "ss_mpi_aidetect_process error: %#x!!", ret);

destroy_frame:
    (td_void)sample_common_ai_destroy_frame(&frame);
    return ret;
}

static td_void sample_aidetect_print_res(ot_aidetect_result_array *result, FILE *fp)
{
    (td_void)printf("==================== Frame ====================\n");
    for (td_u32 i = 0; i < result->class_num; ++i) {
        for (td_u32 j = 0; j < result->object_class[i].object_num; ++j) {
            (td_void)printf("type:%-2d id:%-2u conf:%-2f [x:%4d, y:%4d, width:%4u, height:%4u] [track_status %d, motion_status %d] \n",
                result->object_class[i].class_type,
                result->object_class[i].objects[j].track_id,
                result->object_class[i].objects[j].detect_confidence,
                result->object_class[i].objects[j].detect_rect.x, result->object_class[i].objects[j].detect_rect.y,
                result->object_class[i].objects[j].detect_rect.width,
                result->object_class[i].objects[j].detect_rect.height,
                (int)result->object_class[i].objects[j].track_status,
                (int)result->object_class[i].objects[j].motion_status);
            if (fp != TD_NULL) {
                (td_void)fprintf(fp, "type:%d id:%-2u conf:%-2f [x:%4d, y:%4d, width:%4u, height:%4u] [track_status %d, motion_status %d] ",
                    result->object_class[i].class_type,
                    result->object_class[i].objects[j].track_id,
                    result->object_class[i].objects[j].detect_confidence,
                    result->object_class[i].objects[j].detect_rect.x, result->object_class[i].objects[j].detect_rect.y,
                    result->object_class[i].objects[j].detect_rect.width,
                    result->object_class[i].objects[j].detect_rect.height,
                    (int)result->object_class[i].objects[j].track_status,
                    (int)result->object_class[i].objects[j].motion_status);
            }
        }
    }
    if (fp != TD_NULL) {
        fprintf(fp, "\n");
        fflush(fp);
    }
}

static td_bool is_yuv_file(const char *file_name)
{
    const char *ext = strrchr(file_name, '.');
    if (!ext) return TD_FALSE;
    
    char lower_ext[8] = {0};
    for (size_t i = 0; ext[i] && i < sizeof(lower_ext) - 1; i++) {
        lower_ext[i] = tolower(ext[i]);
    }
    
    const char *yuv_extensions[] = {".yuv", ".nv12", ".nv21", ".yv12", ".iyuv"};
    for (size_t i = 0; i < sizeof(yuv_extensions) / sizeof(yuv_extensions[0]); i++) {
        if (strcmp(lower_ext, yuv_extensions[i]) == 0) {
            return TD_TRUE;
        }
    }
    return TD_FALSE;
}

static td_void init_array(file_array *array, size_t initial_capacity)
{
    if (array == NULL || initial_capacity == 0) {
        fprintf(stderr, "Error: NULL pointer or 0 capacity passed to init_array\n");
        return;
    }

    array->files = (char **)malloc(initial_capacity * sizeof(char *));
    if (array->files == NULL) {
        fprintf(stderr, "malloc failed");
        array->capacity = 0;
        array->size = 0;
        return;
    }
    array->capacity = initial_capacity;
    array->size = 0;
}

static td_void add_to_array(file_array *array, const td_char *str)
{
    if (array == NULL || str == NULL) {
        fprintf(stderr, "Invalid arguments\n");
        return;
    }
    if (array->size >= array->capacity) {
        size_t new_capacity = array->capacity * OT_SAMPLE_DOUBLE;
        td_char **new_files = (td_char **)malloc(new_capacity * sizeof(td_char *));
        if (!new_files) {
            fprintf(stderr, "malloc failed!!");
            return;
        }
        for (size_t i = 0; i < array->size; i++) {
            new_files[i] = array->files[i];
        }

        free(array->files);

        array->files = new_files;
        array->capacity = new_capacity;
    }

    array->files[array->size] = strdup(str);
    if (array->files[array->size] == NULL) {
        fprintf(stderr, "Failed to duplicate string\n");
        return;
    }
    array->size++;
}

static td_void free_array(file_array *array)
{
    for (size_t i = 0; i < array->size; i++) {
        free(array->files[i]);
    }
    free(array->files);
    array->files = NULL;
    array->size = 0;
    array->capacity = 0;
}

static td_s32 compare_strings(const void *a, const void *b)
{
    return strcmp(*(const td_char * const *)a, *(const td_char * const *)b);
}

static td_s32 get_yuv_files(const td_char *dir_path, td_char ***file_list, td_s32 *count)
{
    DIR *dir = opendir(dir_path);
    if (dir == NULL) {
        printf("opendir failed %d", errno);
        return TD_FAILURE;
    }

    int dirfd_val = dirfd(dir);
    if (dirfd_val == -1) {
        fprintf(stderr, "dirfd failed: %d", errno);
        closedir(dir);
        return TD_FAILURE;
    }

    file_array array;
    init_array(&array, OT_SAMPLE_FILE_ARRAY_LENGTH);
    if (array.files == NULL) {
        return TD_FAILURE;
    }
    
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_REG && is_yuv_file(entry->d_name)) {
            add_to_array(&array, entry->d_name);
        } else if (entry->d_type == DT_UNKNOWN) {
            struct stat st;
            if (fstatat(dirfd_val, entry->d_name, &st, 0) == 0 && S_ISREG(st.st_mode) && is_yuv_file(entry->d_name)) {
                add_to_array(&array, entry->d_name);
            }
        }
    }
    closedir(dir);
    
    if (array.size == 0) {
        *file_list = NULL;
        *count = 0;
        free_array(&array);
        return TD_SUCCESS;
    }
    
    qsort(array.files, array.size, sizeof(char *), compare_strings);
    
    *file_list = array.files;
    *count = array.size;
    
    return TD_SUCCESS;
}

td_s32 sample_aidetect_process(ot_size *image_size, td_char *res_path, td_bool save_file)
{
    struct stat statbuf;
    ot_aidetect_result_array result = {0};
    FILE *fp = TD_NULL;
    td_s32 ret = TD_SUCCESS;
    if (save_file == TD_TRUE) {
        fp = fopen("result.txt", "a+");
        sample_common_ai_log_check_return(fp == TD_NULL, TD_FAILURE, "fopen fail!!");
    }
    ret = stat(res_path, &statbuf);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_result, "stat failed for res_path");
    if (S_ISDIR(statbuf.st_mode)) {
        td_char **file_list = NULL;
        td_s32 count = 0;
        ret = get_yuv_files(res_path, &file_list, &count);
        sample_common_ai_log_check_goto(ret != TD_SUCCESS, free_list, "get yuv file failed !!");
        for (td_s32 i = 0; i < count; i++) {
            td_char framePath[OT_SAMPLE_PATH_LEN] = {0};
            ret = sprintf_s(framePath, OT_SAMPLE_PATH_LEN - 1, "%s%s%s", res_path, "/", file_list[i]);
            sample_common_ai_log_check_goto(ret < 0, free_list, "sprintf_s error");
            printf("framePath %s\n", framePath);
            ret = sample_aidetect_process_frame(image_size, framePath, &result);
            sample_common_ai_log_check_goto(ret != TD_SUCCESS, free_list, "sample_aidetect_process error !!");
            if (save_file == TD_TRUE) {
                (td_void)fprintf(fp, "file path: %s ", file_list[i]);
            }
            (td_void)sample_aidetect_print_res(&result, fp);
            (td_void)sample_aidetect_deinit_result(&result);
        }
    free_list:
        for (td_s32 i = 0; i < count; i++) {
            free(file_list[i]);
        }
        free(file_list);
    } else {
        ret = sample_aidetect_process_frame(image_size, res_path, &result);
        sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_result, "sample_aidetect_process error !!");
        if (save_file == TD_TRUE) {
            (td_void)fprintf(fp, "file path: %s ", res_path);
        }
        (td_void)sample_aidetect_print_res(&result, fp);
    }
deinit_result:
    (td_void)sample_aidetect_deinit_result(&result);
    if (fp != TD_NULL) {
        (td_void)fclose(fp);
    }
    return ret;
}

td_s32 sample_aidetect_sys_init()
{
    // exit before init, to make sure the success of init
    (td_void)ss_mpi_sys_exit();
    (td_void)ss_mpi_vb_exit();

    // aidetect do not use vb, so an empty config is sufficient for system init
    ot_vb_cfg vb_cfg;
    (td_void)memset_s(&vb_cfg, sizeof(vb_cfg), 0, sizeof(vb_cfg));

    td_s32 ret = ss_mpi_vb_set_cfg(&vb_cfg);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_vb_set_cfg error, please check system");
    ret = ss_mpi_vb_init();
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_vb_init error, please check system");
    ret = ss_mpi_sys_init();
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, vb_deinit, "ss_mpi_sys_init failed!");

    return TD_SUCCESS;
vb_deinit:
    (td_void)ss_mpi_vb_exit();
    return TD_FAILURE;
}

td_s32 sample_aidetect_sys_exit()
{
    td_s32 ret = ss_mpi_sys_exit();
    sample_common_ai_log_check(ret != TD_SUCCESS, "ss_mpi_sys_exit error, please check system");
    ret = ss_mpi_vb_exit();
    sample_common_ai_log_check(ret != TD_SUCCESS, "ss_mpi_vb_exit error, please check system");
    return TD_SUCCESS;
}
