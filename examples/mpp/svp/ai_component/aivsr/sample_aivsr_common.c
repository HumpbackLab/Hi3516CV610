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

#include "sample_aivsr_common.h"
#include <dirent.h>
#include <limits.h>
#include <sys/stat.h>
#include "securec.h"
#include "ss_mpi_vb.h"
#include "ss_mpi_sys.h"
#include "ot_math.h"
#include "sample_common_aivsr.h"
#include "sample_common_aidetect.h"
#include "sample_common_ai.h"
#include "sample_common.h"

#define OT_SAMPLE_AIDETECT_CHN_0        0
#define OT_SAMPLE_AIVSR_CHN_0           0
#define MAX_FR_DATABASE_NUM             10
#define BASE_FEATURE_NAME_LEN           256
#define EXPAND_COEF                     1.2
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    td_phys_addr_t phys_addr;
    td_void *virt_addr;
} memory_struct;

typedef struct {
    td_char base_feature_file[BASE_FEATURE_FILE_PATH_LEN * 2];
} fr_base_feature_file;

typedef struct {
    td_char name[BASE_FEATURE_NAME_LEN];
    td_float feature[OT_FR_FACE_FEATURE_LEN];
} fr_base_feature;

static fr_base_feature_file g_fr_database_files[MAX_FR_DATABASE_NUM] = { 0 };
static fr_base_feature g_base_feature_lib[MAX_FR_DATABASE_NUM] = { 0 };
static memory_struct g_aivsr_model_mem = { 0 };

static td_s32 sample_aivsr_read_frame(ot_size *image_size, td_char *image_path, ot_video_frame *frame)
{
    td_s32 ret = sample_common_ai_create_nv21_frame(image_size, frame);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "sample_common_ai_create_nv21_frame fail!!");

    ret = sample_common_ai_read_nv21_frame(image_path, frame);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE,
        "sample_common_ai_read_nv21_frame error,yuv file is %s", image_path);
    return ret;
}

static td_s32 sample_aivsr_init_input_model(td_s32 load_mode, td_char *model_path, ot_aivsr_input_model *input_model)
{
    if (load_mode == OT_MODEL_LOAD_FROM_PATH) {
        input_model->model_load_mode = OT_AIVSR_MODEL_LOAD_FROM_PATH;
        input_model->model = (td_void *)model_path;
        input_model->size = (td_u32)strlen(model_path);
    } else {
        input_model->model_load_mode = OT_AIVSR_MODEL_LOAD_FROM_MEMORY;
        td_u32 file_size = 0;
        td_s32 ret = sample_common_ai_get_file_size(model_path, &file_size);
        sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "read model[%s] data error.", model_path);

        ret = ss_mpi_sys_mmz_alloc(&g_aivsr_model_mem.phys_addr, &g_aivsr_model_mem.virt_addr,
            TD_NULL, TD_NULL, file_size);
        sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_sys_mmz_alloc.");

        ret = sample_common_ai_read_file(model_path, file_size, g_aivsr_model_mem.virt_addr);
        sample_common_ai_log_check_goto(ret != TD_SUCCESS, free_model, "sample_aivsr_read_file failed");

        input_model->model = g_aivsr_model_mem.virt_addr;
        input_model->size = file_size;
    }

    return TD_SUCCESS;
free_model:
    (td_void)ss_mpi_sys_mmz_free(g_aivsr_model_mem.phys_addr, g_aivsr_model_mem.virt_addr);
    g_aivsr_model_mem.phys_addr = 0;
    g_aivsr_model_mem.virt_addr = TD_NULL;
    return TD_FAILURE;
}

static td_s32 sample_aivsr_deinit_input_model()
{
    if (g_aivsr_model_mem.phys_addr != 0 || g_aivsr_model_mem.virt_addr != TD_NULL) {
        (td_void)ss_mpi_sys_mmz_free(g_aivsr_model_mem.phys_addr, g_aivsr_model_mem.virt_addr);
        g_aivsr_model_mem.phys_addr = 0;
        g_aivsr_model_mem.virt_addr = TD_NULL;
    }
    return TD_SUCCESS;
}

static td_s32 sample_aivsr_facecap_init(td_s32 load_mode, td_char *model_path)
{
    // create input model
    ot_aivsr_input_model facecap_input_model;
    (td_void)memset_s(&facecap_input_model, sizeof(ot_aivsr_input_model), 0, sizeof(ot_aivsr_input_model));
    td_s32 ret = sample_aivsr_init_input_model(load_mode, model_path, &facecap_input_model);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "sample init facecap model error!!");

    // create chn_attr
    ot_aivsr_chn_attr face_cap_chn_attr;
    (td_void)memset_s(&face_cap_chn_attr, sizeof(ot_aivsr_chn_attr), 0, sizeof(ot_aivsr_chn_attr));
    face_cap_chn_attr.task_type = OT_AIVSR_TASK_FACE_CAPTURE;
    face_cap_chn_attr.face_attr.face_quality_en = TD_TRUE;
    face_cap_chn_attr.face_attr.face_pose_en = TD_TRUE;
    face_cap_chn_attr.face_attr.face_mask_en = TD_TRUE;

    // create channel
    ret = ss_mpi_aivsr_create_chn(OT_SAMPLE_AIVSR_CHN_0, &facecap_input_model, &face_cap_chn_attr);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit, "ss_mpi_aivsr_create_chn error: %#x!!", ret);

deinit:
    (td_void)sample_aivsr_deinit_input_model();
    return ret;
}

static td_s32 sample_aivsr_facecap_get_set_param()
{
    ot_aivsr_chn_param get_chn_param;
    (td_void)memset_s(&get_chn_param, sizeof(ot_aivsr_chn_param), 0, sizeof(ot_aivsr_chn_param));

    td_s32 ret = ss_mpi_aivsr_get_chn_param(OT_SAMPLE_AIVSR_CHN_0, &get_chn_param);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aivsr_get_chn_param error: %#x!!", ret);

    (td_void)printf("==================== Default Chn Param ====================\n");
    (td_void)printf("task_type is %d\n", get_chn_param.task_type);
    (td_void)printf("preemp_en: %d, priority: %u, priority_up_step_timeout: %u, priority_up_top_timeout: %u\n",
        get_chn_param.model_priority.preemp_en, get_chn_param.model_priority.priority,
        get_chn_param.model_priority.priority_up_step_timeout, get_chn_param.model_priority.priority_up_top_timeout);
    (td_void)printf("face_param min_face_quality: %u, max_face_pose.roll: %d, max_face_pose.yaw: %d, "
                    "max_face_pose.pitch: %d, min_pupil_pixel_dist is %u\n",
        get_chn_param.face_param.min_face_quality, get_chn_param.face_param.max_face_pose.roll,
        get_chn_param.face_param.max_face_pose.yaw, get_chn_param.face_param.max_face_pose.pitch,
        get_chn_param.face_param.min_pupil_pixel_dist);

    ot_aivsr_chn_param set_chn_param;
    (td_void)memset_s(&set_chn_param, sizeof(ot_aivsr_chn_param), 0, sizeof(ot_aivsr_chn_param));
    set_chn_param.task_type = get_chn_param.task_type;
    set_chn_param.model_priority.preemp_en = get_chn_param.model_priority.preemp_en;
    set_chn_param.model_priority.priority = get_chn_param.model_priority.priority;
    set_chn_param.model_priority.priority_up_top_timeout = get_chn_param.model_priority.priority_up_top_timeout;
    set_chn_param.model_priority.priority_up_step_timeout = get_chn_param.model_priority.priority_up_step_timeout;
    set_chn_param.face_param.min_face_quality = get_chn_param.face_param.min_face_quality;
    set_chn_param.face_param.min_pupil_pixel_dist = get_chn_param.face_param.min_pupil_pixel_dist;
    set_chn_param.face_param.max_face_pose = get_chn_param.face_param.max_face_pose;
    ret = ss_mpi_aivsr_set_chn_param(OT_SAMPLE_AIVSR_CHN_0, &set_chn_param);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aivsr_set_chn_param error: %#x!!", ret);

    return TD_SUCCESS;
}

static td_s32 sample_aivsr_process_face_capture(ot_video_frame *frame, ot_aidetect_result_array *result)
{
    ot_aivsr_result_array faceCapResult = { 0 };
    (td_void)printf("==================== Face Capture ====================\n");
    for (td_u32 i = 0; i < (*result).class_num; ++i) {
        if ((*result).object_class[i].class_type != OT_AIDETECT_CLASS_FACE) {
            continue;
        }
        if ((*result).object_class[i].object_num == 0) {
            (td_void)printf("WARNING:the detect number is 0!\n");
            continue;
        }
        if (MAX((*result).object_class[i].objects->detect_rect.width,
            (*result).object_class[i].objects->detect_rect.height) * EXPAND_COEF < MIN_SIZE) {
            continue;
        }
        td_s32 ret = ss_mpi_aivsr_process(OT_SAMPLE_AIVSR_CHN_0, frame, &(*result).object_class[i],
            &faceCapResult);
        sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aivsr_process error: %#x!!", ret);
        (td_void)printf("ss_mpi_aivsr_process the task_type is %d, the face capture num is %u\n",
            faceCapResult.task_type, faceCapResult.face_result.object_num);
        for (td_u32 j = 0; j < faceCapResult.face_result.object_num; ++j) {
            (td_void)printf("face capture id:%-2u [x:%4d, y:%4d, width:%4u, height:%4u], [quality is %u, "
                            "face_mask is %d, face_pose.roll is %d, face_pose.yaw is %d, face_pose.pitch is %d]\n",
                faceCapResult.face_result.face_quality_result[j].detect_object.track_id,
                faceCapResult.face_result.face_quality_result[j].detect_object.detect_rect.x,
                faceCapResult.face_result.face_quality_result[j].detect_object.detect_rect.y,
                faceCapResult.face_result.face_quality_result[j].detect_object.detect_rect.width,
                faceCapResult.face_result.face_quality_result[j].detect_object.detect_rect.height,
                faceCapResult.face_result.face_quality_result[j].quality,
                faceCapResult.face_result.face_quality_result[j].mask,
                faceCapResult.face_result.face_quality_result[j].pose.roll,
                faceCapResult.face_result.face_quality_result[j].pose.yaw,
                faceCapResult.face_result.face_quality_result[j].pose.pitch);
        }
    }
    return TD_SUCCESS;
}

static td_s32 sample_aidetect_result_filter(ot_aidetect_result_array *result)
{
    if (result->class_num > OT_AIDETECT_CLASS_BUTT) {
        return TD_FAILURE;
    }
    for (td_u32 i = 0; i < result->class_num; i++) {
        ot_aidetect_object_of_one_class *class = &result->object_class[i];
        td_u32 k = 0; // actual length index
        if (class->object_num > OT_SAMPLE_AIDETECT_MAX_OUTPUT_RECT_NUM) {
            return TD_FAILURE;
        }
        for (td_u32 j = 0; j <  class->object_num; j++) {
            ot_aidetect_object *obj = &class->objects[j];
            if (obj->detect_rect.width == 0 || obj->detect_rect.height == 0) {
                continue;
            }
            if (k != j) {
                class->objects[k] = class->objects[j];
            }
            k++;
        }
        class->object_num = k;
    }
    return TD_SUCCESS;
}

static td_s32 sample_aivsr_facecap_process(ot_video_frame *frame)
{
    ot_aidetect_result_array result;
    td_s32 ret = sample_common_aidetect_init_result(OT_SAMPLE_AIDETECT_CHN_0, &result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame,
        "facecap sample_common_aidetect_init_result error: %#x!!", ret);
    ret = sample_common_aidetect_process(OT_SAMPLE_AIDETECT_CHN_0, frame, &result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_result,
        "facecap sample_common_aidetect_process error: %#x!!", ret);
    ret = sample_aidetect_result_filter(&result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_result,
        "facecap sample_aidetect_result_filter error: %#x!!", ret);
    ret = sample_aivsr_process_face_capture(frame, &result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_result,
        "facecap sample_process_face_capture error: %#x!!", ret);

deinit_result:
    (td_void)sample_common_aidetect_deinit_result(&result);
destroy_frame:
    (td_void)sample_common_ai_destroy_frame(frame);
    return ret;
}

static td_s32 sample_aivsr_deinit()
{
    td_s32 ret = ss_mpi_aivsr_destroy_chn(OT_SAMPLE_AIVSR_CHN_0);
    sample_common_ai_log_check(ret != TD_SUCCESS, "ss_mpi_aivsr_destroy_chn failed!");
    return ret;
}

td_s32 sample_aivsr_run_face_capture(td_s32 load_mode, ot_size *image_size, td_char *image_path)
{
    td_s32 ret = sample_common_aidetect_create(OT_SAMPLE_AIDETECT_CHN_0, AIDETECT_MODEL_PATH);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "sample_common_aidetect_create failed");

    ret = sample_aivsr_facecap_init(load_mode, FACE_CAPTURE_MODEL_PATH);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_aidetect, "sample_aivsr_facecap_init failed");

    // set & get facecapture param
    ret = sample_aivsr_facecap_get_set_param();
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_facecap, "sample_aivsr_facecap_get_set_param error !!");

    ot_video_frame frame = {0};
    ret = sample_aivsr_read_frame(image_size, image_path, &frame);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame, "sample_aivsr_read_frame error !!");

    // process
    ret = sample_aivsr_facecap_process(&frame);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame, "sample_aivsr_facecap_process error !!");

    ret = sample_aivsr_deinit();
    sample_common_ai_log_check(ret != TD_SUCCESS, "sample_aivsr_facecap_deinit error: %#x!!", ret);

    ret = sample_common_aidetect_destroy(OT_SAMPLE_AIDETECT_CHN_0);
    sample_common_ai_log_check(ret != TD_SUCCESS, "sample_common_aidetect_destroy error: %#x!!", ret);

    return TD_SUCCESS;

destroy_frame:
    (td_void)sample_common_ai_destroy_frame(&frame);
deinit_facecap:
    (td_void)sample_aivsr_deinit();
deinit_aidetect:
    (td_void)sample_common_aidetect_destroy(OT_SAMPLE_AIDETECT_CHN_0);
    return TD_FAILURE;
}

static td_s32 sample_aivsr_vlpr_init(td_s32 load_mode, td_char *model_path)
{
    // create input model
    ot_aivsr_input_model vlpr_model;
    (td_void)memset_s(&vlpr_model, sizeof(ot_aivsr_input_model), 0, sizeof(ot_aivsr_input_model));
    td_s32 ret = sample_aivsr_init_input_model(load_mode, model_path, &vlpr_model);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "sample_aivsr_init_input_model error!!");

    // create chn_attr
    ot_aivsr_chn_attr vlpr_chn_attr;
    (td_void)memset_s(&vlpr_chn_attr, sizeof(ot_aivsr_chn_attr), 0, sizeof(ot_aivsr_chn_attr));
    vlpr_chn_attr.task_type = OT_AIVSR_TASK_VLPR;
    vlpr_chn_attr.vlpr_attr.vehicle_property_en = TD_TRUE;
    vlpr_chn_attr.vlpr_attr.license_plate_detect_en = TD_TRUE;
    vlpr_chn_attr.vlpr_attr.license_plate_property_en = TD_TRUE;
    vlpr_chn_attr.vlpr_attr.license_plate_recognize_en = TD_TRUE;

    // create channel
    ret = ss_mpi_aivsr_create_chn(OT_SAMPLE_AIVSR_CHN_0, &vlpr_model, &vlpr_chn_attr);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit, "ss_mpi_aivsr_create_chn error: %#x!!", ret);

deinit:
    (td_void)sample_aivsr_deinit_input_model();
    return ret;
}

static td_s32 sample_aivsr_vlpr_get_set_param()
{
    ot_aivsr_chn_param get_param;
    (td_void)memset_s(&get_param, sizeof(ot_aivsr_chn_param), 0, sizeof(ot_aivsr_chn_param));

    td_s32 ret = ss_mpi_aivsr_get_chn_param(OT_SAMPLE_AIVSR_CHN_0, &get_param);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aivsr_get_chn_param error: %#x!!", ret);

    (td_void)printf("==================== Default Chn Param ====================\n");
    (td_void)printf("task_type is %d\n", get_param.task_type);
    (td_void)printf("model_priority\n"
                    "  preemp_en: %d\n"
                    "  priority: %u\n"
                    "  priority_up_step_timeout: %u\n"
                    "  priority_up_top_timeout: %u\n",
        get_param.model_priority.preemp_en, get_param.model_priority.priority,
        get_param.model_priority.priority_up_step_timeout, get_param.model_priority.priority_up_top_timeout);
    (td_void)printf("vlp_param \n"
                    "  vehicle_min_width: %u\n"
                    "  license_plate_min_width: %u\n"
                    "  license_plate_detect_threshold: %f\n"
                    "  license_plate_recognize_threshold: %f\n",
        get_param.vlpr_param.vehicle_min_width, get_param.vlpr_param.license_plate_min_width,
        get_param.vlpr_param.license_plate_detect_threshold,
        get_param.vlpr_param.license_plate_recognize_threshold);

    ot_aivsr_chn_param set_param;
    (td_void)memset_s(&set_param, sizeof(ot_aivsr_chn_param), 0, sizeof(ot_aivsr_chn_param));
    set_param.task_type = get_param.task_type;
    set_param.model_priority.preemp_en = get_param.model_priority.preemp_en;
    set_param.model_priority.priority = get_param.model_priority.priority;
    set_param.model_priority.priority_up_top_timeout = get_param.model_priority.priority_up_top_timeout;
    set_param.model_priority.priority_up_step_timeout = get_param.model_priority.priority_up_step_timeout;
    set_param.vlpr_param.vehicle_min_width = get_param.vlpr_param.vehicle_min_width;
    set_param.vlpr_param.license_plate_min_width = get_param.vlpr_param.license_plate_min_width;
    set_param.vlpr_param.license_plate_detect_threshold = get_param.vlpr_param.license_plate_detect_threshold;
    set_param.vlpr_param.license_plate_recognize_threshold = get_param.vlpr_param.license_plate_recognize_threshold;
    ret = ss_mpi_aivsr_set_chn_param(OT_SAMPLE_AIVSR_CHN_0, &set_param);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aivsr_set_chn_param error: %#x!!", ret);

    return TD_SUCCESS;
}

static td_s32 sample_aivsr_process_vlpr(ot_video_frame *frame, ot_aidetect_result_array *result)
{
    ot_aivsr_result_array plateRecResult;
    (td_void)printf("==================== VLPR ====================\n");
    for (td_u32 i = 0; i < (*result).class_num; ++i) {
        if ((*result).object_class[i].class_type != OT_AIDETECT_CLASS_VEHICLE) {
            continue;
        }

        if ((*result).object_class[i].object_num == 0) {
            (td_void)printf("WARNING:the detect result is 0!\n");
            continue;
        }
        td_s32 ret = ss_mpi_aivsr_process(OT_SAMPLE_AIVSR_CHN_0, frame, &(*result).object_class[i], &plateRecResult);
        sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aivsr_process error: %#x!!", ret);
        (td_void)printf("ss_mpi_aivsr_process the task_type is %d, the plate recognized num is %u\n",
            plateRecResult.task_type, plateRecResult.vlpr_result.object_num);
        for (td_u32 j = 0; j < plateRecResult.vlpr_result.object_num; ++j) {
            sample_common_aivsr_print_vehicle_info(plateRecResult.vlpr_result.result_info[j].vehicle_info);
            for (td_u32 k = 0; k < plateRecResult.vlpr_result.result_info[j].license_plate_num; ++k) {
                sample_common_aivsr_print_plate_info(plateRecResult.vlpr_result.result_info[j].license_plate_info[k]);
            }
        }
    }
    return TD_SUCCESS;
}

static td_s32 sample_aivsr_vlpr_process(ot_video_frame *frame)
{
    // result
    ot_aidetect_result_array result;
    td_s32 ret = sample_common_aidetect_init_result(OT_SAMPLE_AIDETECT_CHN_0, &result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame,
        "vlpr sample_common_aidetect_init_result error: %#x!!", ret);

    ret = sample_common_aidetect_process(OT_SAMPLE_AIDETECT_CHN_0, frame, &result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_result,
        "vlpr sample_common_aidetect_process error: %#x!!", ret);
    ret = sample_aidetect_result_filter(&result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_result,
        "vlpr sample_aidetect_result_filter error: %#x!!", ret);
    // vlpr process
    ret = sample_aivsr_process_vlpr(frame, &result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_result, "vlpr sample_aivsr_process_vlpr error: %#x!!",
        ret);

deinit_result:
    (td_void)sample_common_aidetect_deinit_result(&result);
destroy_frame:
    (td_void)sample_common_ai_destroy_frame(frame);
    return ret;
}

td_s32 sample_aivsr_run_vlpr(td_s32 load_mode, ot_size *image_size, td_char *image_path)
{
    td_s32 ret = sample_common_aidetect_create(OT_SAMPLE_AIDETECT_CHN_0, AIDETECT_MODEL_PATH);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "sample_common_aidetect_create failed");

    ret = sample_aivsr_vlpr_init(load_mode, VLPR_MODEL_PATH);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, DEINIT_AIDETECT, "sample_aivsr_vlpr_init failed");

    // set & get vlpr param
    ret = sample_aivsr_vlpr_get_set_param();
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, DEINIT_VLPR, "sample_aivsr_vlpr_get_set_param error !!");

    ot_video_frame frame = {0};
    ret = sample_aivsr_read_frame(image_size, image_path, &frame);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame, "sample_aivsr_read_frame error !!");
    // process
    ret = sample_aivsr_vlpr_process(&frame);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame, "sample_aivsr_vlpr_process error !!");

    ret = sample_aivsr_deinit();
    sample_common_ai_log_check(ret != TD_SUCCESS, "sample_aivsr_deinit error: %#x!!", ret);

    ret = sample_common_aidetect_destroy(OT_SAMPLE_AIDETECT_CHN_0);
    sample_common_ai_log_check(ret != TD_SUCCESS, "sample_common_aidetect_destroy error: %#x!!", ret);

    return TD_SUCCESS;

destroy_frame:
    (td_void)sample_common_ai_destroy_frame(&frame);
DEINIT_VLPR:
    (td_void)sample_aivsr_deinit();
DEINIT_AIDETECT:
    (td_void)sample_common_aidetect_destroy(OT_SAMPLE_AIDETECT_CHN_0);
    return TD_FAILURE;
}

static td_s32 sample_aivsr_fr_init(td_s32 load_mode, td_char *model_path)
{
    // create input model
    ot_aivsr_input_model fr_model;
    (td_void)memset_s(&fr_model, sizeof(ot_aivsr_input_model), 0, sizeof(ot_aivsr_input_model));
    td_s32 ret = sample_aivsr_init_input_model(load_mode, model_path, &fr_model);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "sample_aivsr_init_input_model error!!");

    // create chn_attr
    ot_aivsr_chn_attr fr_chn_attr;
    (td_void)memset_s(&fr_chn_attr, sizeof(ot_aivsr_chn_attr), 0, sizeof(ot_aivsr_chn_attr));
    fr_chn_attr.task_type = OT_AIVSR_TASK_FR;

    // create channel
    ret = ss_mpi_aivsr_create_chn(OT_SAMPLE_AIVSR_CHN_0, &fr_model, &fr_chn_attr);
    sample_common_ai_log_check(ret != TD_SUCCESS, "ss_mpi_aivsr_create_chn error: %#x!!", ret);

    (td_void)sample_aivsr_deinit_input_model();
    return ret;
}

static td_s32 sample_aivsr_read_feature(FILE *feature_file, td_float *feature, td_s32 feature_size, td_char *name)
{
    td_s32 index = 0;
    td_char line[BASE_FEATURE_NAME_LEN];
    td_s32 ret;
    while (fgets(line, sizeof(line), feature_file) != TD_NULL) {
        if (index > feature_size) {
            return TD_FAILURE;
        }
        if (index == 0) {
            ret = strncpy_s(name, BASE_FEATURE_NAME_LEN, line, BASE_FEATURE_NAME_LEN - 1);
            sample_common_ai_log_check_return(ret == TD_FAILURE, TD_FAILURE, "strncpy_s base name failed!!");
        } else {
            feature[index - 1] = strtof(line, NULL);
        }
        index++;
    }
    return TD_SUCCESS;
}

static td_float sample_aivsr_get_similarity(const td_float *detect_feature, td_s32 detect_feature_size,
    const td_float *base_feature, td_s32 base_feature_size)
{
    td_float similarity = 0.0f;
    if (detect_feature_size != base_feature_size) {
        return similarity;
    }
    for (td_s32 i = 0; i < detect_feature_size; i++) {
        similarity += detect_feature[i] * base_feature[i];
    }
    return similarity;
}

static td_s32 split_path(const char *full_path, char *folder, size_t folder_len, char *filename, size_t filename_len)
{
    sample_common_ai_log_check_return((full_path == TD_NULL || folder == TD_NULL || filename == TD_NULL), TD_FAILURE,
        "Invalid input parameters.");
    const char *last_separator = strrchr(full_path, '/');
    if (last_separator != NULL) {
        size_t folder_part_len = last_separator - full_path;
        sample_common_ai_log_check_return((folder_part_len + 1) > folder_len, TD_FAILURE,
            "Folder buffer too small");
        sample_common_ai_log_check_return(strncpy_s(folder, folder_len, full_path, folder_part_len) != EOK, TD_FAILURE,
            "strncpy_s failed!");
        folder[folder_part_len] = '\0';
        sample_common_ai_log_check_return(strcpy_s(filename, filename_len, last_separator + 1) != EOK, TD_FAILURE,
            "strcpy_s failed!");
    } else {
        sample_common_ai_log_check_return(strcpy_s(folder, folder_len, ".") != EOK, TD_FAILURE, "strcpy_s failed!");
        sample_common_ai_log_check_return(strcpy_s(filename, filename_len, full_path) != EOK, TD_FAILURE,
            "strcpy_s failed!");
    }
    return TD_SUCCESS;
}

static td_s32 get_database_save_realpath(char *fr_db_save_path, char *real_path, int path_len)
{
    td_char database_save_dir[BASE_FEATURE_NAME_LEN] = { 0 };
    td_char database_save_file[BASE_FEATURE_NAME_LEN] = { 0 };
    sample_common_ai_log_check_return(
        split_path(fr_db_save_path, database_save_dir, sizeof(database_save_dir), database_save_file,
            sizeof(database_save_file)) != TD_SUCCESS, TD_FAILURE, "split_path failed!");
    td_char real_dir_path[PATH_MAX] = { 0 };
    sample_common_ai_log_check_return(realpath(database_save_dir, real_dir_path) == TD_NULL, TD_FAILURE,
        "%s database save path convert real path failed !!", fr_db_save_path);
    sample_common_ai_log_check_return(
        snprintf_s(real_path, path_len, path_len - 1, "%s/%s", real_dir_path, database_save_file) == TD_FAILURE,
        TD_FAILURE, "snprintf_s save path failed!!");
    return TD_SUCCESS;
}

static td_s32 sample_aivsr_fr_process_save_database(char *fr_db_save_path, size_t db_path_len,
    char *fr_db_name, size_t db_name_len, ot_aivsr_result_array *frRecResult)
{
    (td_void)printf("==================== save face database====================\n");
    sample_common_ai_log_check_return(db_path_len == 0, TD_FAILURE, "database path is invalid");
    sample_common_ai_log_check_return(db_name_len == 0, TD_FAILURE, "database name is invalid");
    sample_common_ai_log_check_return(frRecResult->fr_result.object_num != 1, TD_FAILURE,
        "only one face is supported when save fr database!!");
    td_char real_path[PATH_MAX] = { 0 };
    sample_common_ai_log_check_return(get_database_save_realpath(fr_db_save_path, real_path, PATH_MAX) != TD_SUCCESS,
        TD_FAILURE, "get_database_save_realpath failed!");
    FILE *file = fopen(real_path, "w");
    sample_common_ai_log_check_return(file == NULL, TD_FAILURE, "Unable to open input fr database save path!! %s",
        real_path);
    td_s32 write_len = fprintf(file, "%s\n", fr_db_name);
    td_s32 ret = (write_len < 0) ? TD_FAILURE : TD_SUCCESS;
    sample_common_ai_log_check_goto(ret == TD_FAILURE, CLOSE_FILE, "fprintf Error! data base name is %s",
        fr_db_name);
    for (td_s32 i = 0; i < OT_FR_FACE_FEATURE_LEN; ++i) {
        write_len = fprintf(file, "%f\n", frRecResult->fr_result.fr_info_result[0].face_feature.feature[i]);
        ret = (write_len < 0) ? TD_FAILURE : TD_SUCCESS;
        sample_common_ai_log_check_goto(ret == TD_FAILURE, CLOSE_FILE, "fprintf Error! feature is %f",
            frRecResult->fr_result.fr_info_result[0].face_feature.feature[i]);
    }
    printf("save the fr database name(%s) and feature into file(%s) success!\n", fr_db_name, real_path);
CLOSE_FILE:
    (td_void)fclose(file);
    file = TD_NULL;
    return ret;
}

static td_s32 sample_aivsr_process_print_match_result(ot_aivsr_result_array *frRecResult,
    fr_base_feature *base_feature_lib, td_s32 file_count)
{
    td_s32 ret;
    for (td_u32 i = 0; i < frRecResult->fr_result.object_num; ++i) {
        td_float score = 0.0f;
        td_char match_name[BASE_FEATURE_NAME_LEN] = { 0 };
        for (td_s32 j = 0; j < file_count; ++j) {
            td_float similarity = sample_aivsr_get_similarity(
                frRecResult->fr_result.fr_info_result[i].face_feature.feature,
                OT_FR_FACE_FEATURE_LEN, base_feature_lib[j].feature, OT_FR_FACE_FEATURE_LEN);
            (td_void)printf("basedata name is %s, similarity is %f\n", base_feature_lib[j].name, similarity);
            if (similarity > score && similarity >= 0.3) { // 0.3 : the threshold of similarity
                ret = strcpy_s(match_name, BASE_FEATURE_NAME_LEN - 1, base_feature_lib[j].name);
                sample_common_ai_log_check_return(ret == TD_FAILURE, TD_FAILURE, "strcpy_s match name failed!!");
                score = similarity;
            }
        }
        (td_void)printf("FR match name is: %s, [x:%4d, y:%4d, width:%4u, height:%4u]\n",
            match_name,
            frRecResult->fr_result.fr_info_result[i].detect_object.detect_rect.x,
            frRecResult->fr_result.fr_info_result[i].detect_object.detect_rect.y,
            frRecResult->fr_result.fr_info_result[i].detect_object.detect_rect.width,
            frRecResult->fr_result.fr_info_result[i].detect_object.detect_rect.height);
    }
    return TD_SUCCESS;
}

static td_s32 sample_aivsr_process_match_base_feature(char *fr_db_dir_path, size_t db_dir_len,
    ot_aivsr_result_array *frRecResult)
{
    (td_void)printf("==================== start match fr database similarity ====================\n");
    sample_common_ai_log_check_return(db_dir_len == 0, TD_FAILURE, "database dir path is invalid");
    sample_common_ai_log_check_return(db_dir_len > PATH_MAX, TD_FAILURE, "database dir path is invalid");
    td_char real_path[PATH_MAX] = { 0 };
    sample_common_ai_log_check_return(realpath(fr_db_dir_path, real_path) == TD_NULL, TD_FAILURE,
        "%s database dir path convert real path failed !!", fr_db_dir_path);
    DIR *dir = opendir(real_path);
    sample_common_ai_log_check_return(dir == NULL, TD_FAILURE, "Unable to open input fr database dir path %s!!",
        real_path);
    struct dirent *entry;
    td_s32 ret = TD_FAILURE;
    td_s32 file_count = 0;
    (td_void)memset_s(g_fr_database_files, sizeof(fr_base_feature_file) * MAX_FR_DATABASE_NUM, 0,
        sizeof(fr_base_feature_file) * MAX_FR_DATABASE_NUM);
    while ((entry = readdir(dir)) != NULL && file_count < MAX_FR_DATABASE_NUM) {
        if (strstr(entry->d_name, ".txt") != NULL) {
            ret = snprintf_s(g_fr_database_files[file_count].base_feature_file,
                sizeof(g_fr_database_files[file_count].base_feature_file) - 1,
                sizeof(g_fr_database_files[file_count].base_feature_file) - 1, "%s/%s", real_path, entry->d_name);
            sample_common_ai_log_check_goto(ret == TD_FAILURE, CLOSE_DIR, "snprintf_s feature file path failed!!");
            file_count++;
        }
    }
    (void)memset_s(g_base_feature_lib, sizeof(fr_base_feature) * MAX_FR_DATABASE_NUM, 0,
        sizeof(fr_base_feature) * MAX_FR_DATABASE_NUM);
    for (td_s32 i = 0; i < file_count; ++i) {
        if (strlen(g_fr_database_files[i].base_feature_file) > PATH_MAX) {
            (td_void)printf("db file path %s is too long.\n", g_fr_database_files[i].base_feature_file);
            continue;
        }
        td_char db_real_path[PATH_MAX] = { 0 };
        sample_common_ai_log_check_goto(realpath(g_fr_database_files[i].base_feature_file, db_real_path) == TD_NULL,
            CLOSE_DIR, "%s database dir path convert real path failed !!", g_fr_database_files[i].base_feature_file);
        FILE *feature_library = fopen(db_real_path, "rb");
        if (feature_library == TD_NULL) {
            (td_void)printf("base_feature_file file:%s read fail!!\n", db_real_path);
            continue;
        }
        ret = sample_aivsr_read_feature(feature_library, g_base_feature_lib[i].feature, OT_FR_FACE_FEATURE_LEN,
            g_base_feature_lib[i].name);
        (td_void)fclose(feature_library);
        sample_common_ai_log_check_goto(ret != TD_SUCCESS, CLOSE_DIR, "sample_aivsr_read_feature error!!");
    }
    ret = sample_aivsr_process_print_match_result(frRecResult, g_base_feature_lib, file_count);
    sample_common_ai_log_check(ret != TD_SUCCESS, "sample_aivsr_process_print_match_result failed!");
CLOSE_DIR:
    closedir(dir);
    return ret;
}

static td_s32 sample_aivsr_process_fr(ot_video_frame *frame, ot_aidetect_result_array *result,
    ot_aivsr_result_array *frRecResult)
{
    (td_void)printf("==================== FR ====================\n");
    for (td_u32 i = 0; i < (*result).class_num; ++i) {
        if ((*result).object_class[i].class_type != OT_AIDETECT_CLASS_FACE) {
            continue;
        }

        if ((*result).object_class[i].object_num == 0) {
            (td_void)printf("WARNING:the detect result is 0!\n");
            continue;
        }
        if (MAX((*result).object_class[i].objects->detect_rect.width, (*result).object_class[i].objects->detect_rect.height) * EXPAND_COEF < MIN_SIZE) {
            continue;
        }
        td_s32 ret = ss_mpi_aivsr_process(OT_SAMPLE_AIVSR_CHN_0, frame, &(*result).object_class[i],
            frRecResult);
        sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_aivsr_process error: %#x!!", ret);
        (td_void)printf("ss_mpi_aivsr_process the task_type is %d, the face recognized num is %u\n",
            frRecResult->task_type, frRecResult->fr_result.object_num);
        for (td_u32 j = 0; j < frRecResult->fr_result.object_num; ++j) {
            (td_void)printf("FR [x:%4d, y:%4d, width:%4u, height:%4u], feature is:\n",
                frRecResult->fr_result.fr_info_result[j].detect_object.detect_rect.x,
                frRecResult->fr_result.fr_info_result[j].detect_object.detect_rect.y,
                frRecResult->fr_result.fr_info_result[j].detect_object.detect_rect.width,
                frRecResult->fr_result.fr_info_result[j].detect_object.detect_rect.height);
            for (int k = 0; k < OT_FR_FACE_FEATURE_LEN; ++k) {
                (td_void)printf("%f ", frRecResult->fr_result.fr_info_result[j].face_feature.feature[k]);
            }
            (td_void)printf("\n");
        }
    }
    return TD_SUCCESS;
}

static td_s32 sample_aivsr_fr_process(ot_video_frame *frame, fr_db_struct *fr_db_path)
{
    // result
    ot_aidetect_result_array result;
    td_s32 ret = sample_common_aidetect_init_result(OT_SAMPLE_AIDETECT_CHN_0, &result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame,
        "fr sample_common_aidetect_init_result error: %#x!!", ret);

    ret = sample_common_aidetect_process(OT_SAMPLE_AIDETECT_CHN_0, frame, &result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_result,
        "fr sample_common_aidetect_process error: %#x!!", ret);
    ret = sample_aidetect_result_filter(&result);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_result,
        "fr sample_aidetect_result_filter error: %#x!!", ret);
    // fr process
    ot_aivsr_result_array frRecResult = { 0 };
    frRecResult.fr_result.object_capacity = OT_FR_MAX_OUTPUT_NUM;
    frRecResult.fr_result.fr_info_result = (ot_fr_result *)malloc(
        sizeof(ot_fr_result) * frRecResult.fr_result.object_capacity);
    if (frRecResult.fr_result.fr_info_result == NULL) {
        ret = TD_FAILURE;
    }
    sample_common_ai_log_check_goto(frRecResult.fr_result.fr_info_result == NULL, deinit_result, "malloc failed!!");
    ret = sample_aivsr_process_fr(frame, &result, &frRecResult);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_fr_result, "fr sample_aivsr_process_fr error: %#x!!",
        ret);

    switch (fr_db_path->sample_index) {
        case CASE_FACE_BASE_DATA:
            ret = sample_aivsr_fr_process_save_database(fr_db_path->fr_db_save_path,
                strlen(fr_db_path->fr_db_save_path), fr_db_path->fr_db_name,
                strlen(fr_db_path->fr_db_name), &frRecResult);
            sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_fr_result,
                "sample_aivsr_fr_process_save_database error: %#x!!", ret);
            break;
        case CASE_FACE_RECOGNIZE:
            ret = sample_aivsr_process_match_base_feature(fr_db_path->fr_db_dir_path,
                strlen(fr_db_path->fr_db_dir_path), &frRecResult);
            sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_fr_result,
                "sample_aivsr_process_match_base_feature error: %#x!!", ret);
            break;
        default:
            (td_void)printf("case index is invalid!\n");
            break;
    }

deinit_fr_result:
    free(frRecResult.fr_result.fr_info_result);
deinit_result:
    (td_void)sample_common_aidetect_deinit_result(&result);
destroy_frame:
    (td_void)sample_common_ai_destroy_frame(frame);
    return ret;
}

td_s32 sample_aivsr_run_fr(td_s32 load_mode, ot_size *image_size, td_char *image_path, fr_db_struct *fr_db_path)
{
    td_s32 ret = sample_common_aidetect_create(OT_SAMPLE_AIDETECT_CHN_0, AIDETECT_MODEL_PATH);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "sample_common_aidetect_create failed");

    ret = sample_aivsr_fr_init(load_mode, FR_MODEL_PATH);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, deinit_aidetect, "sample_aivsr_fr_init failed");

    ot_video_frame frame = {0};
    ret = sample_aivsr_read_frame(image_size, image_path, &frame);
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, destroy_frame, "sample_aivsr_read_frame error !!");
    // process
    ret = sample_aivsr_fr_process(&frame, fr_db_path);
    sample_common_ai_log_check(ret != TD_SUCCESS, "sample_aivsr_fr_process error !!");

    ret = sample_aivsr_deinit();
    sample_common_ai_log_check(ret != TD_SUCCESS, "sample_aivsr_deinit error: %#x!!", ret);

    ret = sample_common_aidetect_destroy(OT_SAMPLE_AIDETECT_CHN_0);
    sample_common_ai_log_check(ret != TD_SUCCESS, "sample_common_aidetect_destroy error: %#x!!", ret);

    return TD_SUCCESS;

destroy_frame:
    (td_void)sample_common_ai_destroy_frame(&frame);
    (td_void)sample_aivsr_deinit();
deinit_aidetect:
    (td_void)sample_common_aidetect_destroy(OT_SAMPLE_AIDETECT_CHN_0);
    return ret;
}

td_s32 sample_aivsr_sys_init()
{
    // exit before init, to make sure the success of init
    (td_void)ss_mpi_sys_exit();
    (td_void)ss_mpi_vb_exit();

    // aivsr do not use vb, so an empty config is sufficient for system init
    ot_vb_cfg vb_cfg;
    (td_void)memset_s(&vb_cfg, sizeof(vb_cfg), 0, sizeof(vb_cfg));

    td_s32 ret = ss_mpi_vb_set_cfg(&vb_cfg);
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_vb_set_cfg failed, please check system");
    ret = ss_mpi_vb_init();
    sample_common_ai_log_check_return(ret != TD_SUCCESS, TD_FAILURE, "ss_mpi_vb_init failed, please check system");
    ret = ss_mpi_sys_init();
    sample_common_ai_log_check_goto(ret != TD_SUCCESS, vb_deinit, "ss_mpi_sys_init failed!");

    return TD_SUCCESS;
vb_deinit:
    (td_void)ss_mpi_vb_exit();
    return ret;
}

td_s32 sample_aivsr_sys_exit()
{
    td_s32 ret = ss_mpi_sys_exit();
    sample_common_ai_log_check(ret != TD_SUCCESS, "ss_mpi_sys_exit error, please check system");
    ret = ss_mpi_vb_exit();
    sample_common_ai_log_check(ret != TD_SUCCESS, "ss_mpi_vb_exit error, please check system");
    return TD_SUCCESS;
}

