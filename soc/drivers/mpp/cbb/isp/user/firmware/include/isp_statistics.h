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

#ifndef ISP_STATISTICS_H
#define ISP_STATISTICS_H

#include "ot_common_isp.h"
#include "mkp_isp.h"
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

/* init the statistics buf */
td_s32 isp_statistics_init(ot_vi_pipe vi_pipe);
/* exit the statistics buf */
td_void isp_statistics_exit(ot_vi_pipe vi_pipe);
/* get a statistics buf from kernel */
td_s32 isp_statistics_get_buf(ot_vi_pipe vi_pipe, td_void **stat);
/* release a statistics buf to kernel */
td_s32 isp_statistics_put_buf(ot_vi_pipe vi_pipe);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif
