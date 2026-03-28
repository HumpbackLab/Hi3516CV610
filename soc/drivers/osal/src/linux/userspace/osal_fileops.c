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

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>
#include "ot_osal.h" /* because of ioctl redefine, ot_osal.h should not be the first included file */
#include "osal_inner.h"

static FILE *klib_fopen(const char *filename, int flags, int mode)
{
    FILE *filp = NULL;
    if (flags == OSAL_O_RDONLY) {
        filp = fopen(filename, "rb");
    } else if (flags == (OSAL_O_CREAT | OSAL_O_WRONLY)) {
        filp = fopen(filename, "wb");
    } else if (flags == (OSAL_O_CREAT | OSAL_O_RDWR)) {
        filp = fopen(filename, "wb+");
    } else if (flags == OSAL_O_RDWR) {
        filp = fopen(filename, "rb+");
    } else {
        osal_log("invalidate file flags.");
    }
    return filp;
}

static void klib_fclose(FILE *filp)
{
    if (filp != NULL) {
        fclose(filp);
    }
    return;
}

static int klib_fwrite(const char *buf, unsigned long len, FILE *filp)
{
    size_t writelen;

    if (filp == NULL || buf == NULL) {
        return -ENOENT;
    }

    writelen = fwrite(buf, (size_t)len, 1, filp);
    if (writelen > INT32_MAX) {
        osal_log("wrutelen is too long.");
        return -ENOENT;
    }
    return (int)writelen;
}

static int klib_fread(char *buf, unsigned int len, FILE *filp)
{
    size_t readlen;

    if (filp == NULL || buf == NULL) {
        return -ENOENT;
    }

    readlen = fread(buf, len, 1, filp);
    if (readlen > INT32_MAX) {
        osal_log("readlen is too long.");
        return -ENOENT;
    }
    return (int)readlen;
}

void *osal_klib_fopen(const char *filename, int flags, int mode)
{
    return (void *)klib_fopen(filename, flags, mode);
}

void osal_klib_fclose(void *filp)
{
    klib_fclose((FILE *)filp);
}

int osal_klib_fwrite(const char *buf, unsigned long size, void *filp)
{
    return klib_fwrite(buf, size, (FILE *)filp);
}

int osal_klib_fread(char *buf, unsigned long size, void *filp)
{
    return klib_fread(buf, (unsigned int)size, (FILE *)filp);
}
