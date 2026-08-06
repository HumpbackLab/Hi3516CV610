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

#ifndef OT_DRV_VREG_H
#define OT_DRV_VREG_H

#include "ot_common_3a.h"
#include "mkp_isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

typedef struct {
    td_bool used;
    td_u64  size;
    td_phys_addr_t  base_addr;
    td_phys_addr_t  phy_addr;
    td_void *virt_addr;
} drv_vreg_args;

td_s32 isp_ioctl_set_vreg_fd(unsigned int cmd, void *arg, void *private_data);
td_s32 isp_ioctl_init_vreg(unsigned int cmd, void *arg, void *private_data);
td_s32 isp_ioctl_vreg_exit(unsigned int cmd, void *arg, void *private_data);
td_s32 isp_ioctl_release_vreg(unsigned int cmd, void *arg, void *private_data);
td_s32 isp_ioctl_get_vreg_addr(unsigned int cmd, void *arg, void *private_data);
td_s32 isp_ioctl_check_permission(unsigned int cmd, void *arg, void *private_data);
td_s32 isp_drv_vreg_sem_init(ot_vi_pipe pipe);
td_void isp_drv_vreg_sem_destroy(ot_vi_pipe pipe);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef ISP_VREG_H */
