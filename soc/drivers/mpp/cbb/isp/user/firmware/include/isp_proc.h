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

#ifndef ISP_PROC_H
#define ISP_PROC_H

#include "ot_common.h"
#include "isp_main.h"
#include "securec.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

td_s32 isp_proc_init(ot_vi_pipe vi_pipe);
td_s32 isp_proc_write(const isp_alg_node *algs, ot_vi_pipe vi_pipe);
td_void isp_proc_exit(ot_vi_pipe vi_pipe);
td_s32 isp_proc_print_title(ot_isp_ctrl_proc_write *proc_tmp, size_t *write_len, const td_char *format, ...);
#define isp_proc_printf(proc, len, fmt...)                                              \
    do {                                                                                \
        if (snprintf_s((proc)->proc_buff, (proc)->buff_len, (proc)->buff_len - 1, ##fmt) < 0) { \
            isp_err_trace("snprintf_s failed!\n"); \
        } \
        (proc)->write_len = strlen((proc)->proc_buff);                               \
        (proc)->proc_buff = &((proc)->proc_buff[(proc)->write_len]);                \
        (proc)->buff_len -= (proc)->write_len;                                      \
        len += (proc)->write_len;                                                     \
    } while (0)

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif
