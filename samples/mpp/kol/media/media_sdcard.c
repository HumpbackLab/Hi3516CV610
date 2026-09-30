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

#include <unistd.h>
#include <sys/mount.h>
#include <sys/statfs.h>
#include <pthread.h>

#include "media_sdcard.h"

#define MOUNT_PATH "/dev/mmcblk0p1"


static td_bool g_is_first_mount = TD_TRUE;
static td_bool g_is_sd_mount = TD_FALSE;

pthread_mutex_t g_handlerMutex = PTHREAD_MUTEX_INITIALIZER;

td_bool sd_is_card_mount(td_void)
{
    return g_is_sd_mount;
}

td_void sd_ensure_umount_success(td_void)
{
    td_s32 i;
    td_s32 ret;

    for (i = 0; i < 5; i++) { /* 5: max umount num */
        ret = umount(SD_CARD_PATH);
        if (ret == 0) {
            return;
        }
        if (errno != EBUSY) {
            break;
        }
        sample_print("umount failed %d times\n", i + 1);
        usleep(10000); /* 10000: wiat 10ms */
    }
    umount2(SD_CARD_PATH, MNT_FORCE);
    sample_print("umount force\n");
}

td_s32 sd_mount(td_void)
{
    td_s32 ret;

    if (g_is_first_mount) {
        struct statfs st;

        ret = access(SD_CARD_PATH, F_OK);
        if (ret != TD_SUCCESS) {
            sample_print("SD_CARD_PATH %s is not exit .\n", SD_CARD_PATH);
            return ret;
        }
        if (statfs(SD_CARD_PATH, &st) == 0) {
            if (st.f_type == 0x4d44 /* 0x4d44: vfat */) {
                g_is_sd_mount = TD_TRUE;
                sample_print("%s is mount already\n", SD_CARD_PATH);
                sd_ensure_umount_success();
            }
        }
        g_is_first_mount = TD_FALSE;
    }

    ret = mount(MOUNT_PATH, SD_CARD_PATH, "vfat", 0, NULL);
    if (ret != TD_SUCCESS) {
        sample_print("faile to mount SD card %d.\n", ret);
        perror("Unable to mount sd card\n");
        return ret;
    }
    return TD_SUCCESS;
}

td_void lock_handler(td_void)
{
    pthread_mutex_lock(&g_handlerMutex);
}

td_void unlock_handler(td_void)
{
    pthread_mutex_unlock(&g_handlerMutex);
}

