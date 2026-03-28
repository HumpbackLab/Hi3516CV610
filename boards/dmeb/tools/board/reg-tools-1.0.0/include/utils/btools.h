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

#ifndef BTOOLS_H
#define BTOOLS_H

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

int bspmd_l(int argc, char *argv[]);

int bspmd(int argc, char *argv[]);

int bspmm(int argc, char *argv[]);

int bspddrs(int argc, char *argv[]);

int i2c_read(int argc, char *argv[]);

int i2c_write(int argc, char *argv[]);

int ssp_read(int argc, char *argv[]);

int ssp_write(int argc, char *argv[]);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* BTOOLS_H */
