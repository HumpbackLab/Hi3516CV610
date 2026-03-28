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
#include <string.h>
#include "ot_osal.h"
#include "osal_inner.h"

int osal_strcmp(const char *s1, const char *s2)
{
    return strcmp(s1, s2);
}
int osal_strncmp(const char *s1, const char *s2, unsigned long size)
{
    return strncmp(s1, s2, size);
}

int osal_strcasecmp(const char *s1, const char *s2)
{
    return strcasecmp(s1, s2);
}

int osal_strncasecmp(const char *s1, const char *s2, unsigned long size)
{
    return strncasecmp(s1, s2, size);
}

char *osal_strchr(const char *s, int n)
{
    return strchr(s, n);
}

char *osal_strnchr(const char *s, int count, int c)
{
    int count_tmp = count;

    if (s == NULL) {
        osal_log("parameter invalid!\n");
        return NULL;
    }
    for (; (count_tmp--) != 0 && *s != '\0'; ++s) {
        if (*s == (char)c) {
            return (char *)s;
        }
    }
    return NULL;
}

char *osal_strrchr(const char *s, int c)
{
    return strrchr(s, c);
}

char *osal_strstr(const char *s1, const char *s2)
{
    return strstr(s1, s2);
}

unsigned int osal_strlen(const char *s)
{
    return strlen(s);
}

unsigned int osal_strnlen(const char *s, unsigned int size)
{
    return strnlen(s, size);
}

char *osal_strpbrk(const char *s1, const char *s2)
{
    return strpbrk(s1, s2);
}

char *osal_strsep(char **s, const char *ct)
{
    return strsep(s, ct);
}

unsigned int osal_strspn(const char *s, const char *accept)
{
    return strspn(s, accept);
}

unsigned int osal_strcspn(const char *s, const char *reject)
{
    return strcspn(s, reject);
}

int osal_memcmp(const void *cs, const void *ct, int count)
{
    return memcmp(cs, ct, count);
}

void *osal_memchr(const void *s, int c, int n)
{
    return memchr(s, c, n);
}

void *osal_memchr_inv(const void *start, int c, int bytes)
{
    int bytes_tm = bytes;

    if (start == NULL || bytes <= 0) {
        osal_log("error param.\n");
        return NULL;
    }

    const unsigned char *p = start;
    while (bytes_tm-- != 0) {
            if ((unsigned char)c != *p++) {
            return (void *)(p - 1);
        }
    }

    return NULL;
}

unsigned long long osal_strtoull(const char *cp, char **endp, unsigned int base)
{
    return strtoull(cp, endp, (int)base);
}

unsigned long osal_strtoul(const char *cp, char **endp, unsigned int base)
{
    return strtoul(cp, endp, (int)base);
}

long osal_strtol(const char *cp, char **endp, unsigned int base)
{
    return strtol(cp, endp, (int)base);
}

long long osal_strtoll(const char *cp, char **endp, unsigned int base)
{
    return strtoll(cp, endp, (int)base);
}
