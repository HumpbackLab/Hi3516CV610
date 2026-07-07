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

#ifndef OT_UAC_H
#define OT_UAC_H

typedef struct ot_uac {
    int (*init)(void);
    int (*open)(void);
    int (*close)(void);
    int (*run)(void);
} ot_uac;

ot_uac *get_ot_uac(void);
void release_ot_uac(ot_uac *uvc);

#endif
