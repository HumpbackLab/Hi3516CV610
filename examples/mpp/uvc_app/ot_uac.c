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

#include "ot_uac.h"
#include "ot_audio.h"

static int uac_init(void)
{
    return 0;
}

static int uac_open(void)
{
    return 0;
}

static int uac_close(void)
{
    ot_audio_shutdown();
    return 0;
}

static int uac_run(void)
{
    ot_audio_init();
    ot_audio_startup();

    return 0;
}

/* ---------------------------------------------------------------------- */

static ot_uac g_ot_uac = {
    .init = uac_init,
    .open = uac_open,
    .close = uac_close,
    .run = uac_run,
};

ot_uac *get_ot_uac(void)
{
    return &g_ot_uac;
}

void release_ot_uac(ot_uac *uvc) {}
