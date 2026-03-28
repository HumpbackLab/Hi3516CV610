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

#include "ot_osal.h"

#define isb(option) __asm__ __volatile__ ("isb " #option : : : "memory")
#define dsb(option) __asm__ __volatile__ ("dsb " #option : : : "memory")
#define dmb(option) __asm__ __volatile__ ("dmb " #option : : : "memory")

void osal_mb(void)
{
#ifdef USER_BIT_64
    dsb(sy);
#else
    dsb();
#endif
}

void osal_rmb(void)
{
#ifdef USER_BIT_64
    dsb(ld);
#else
    dsb();
#endif
}

void osal_wmb(void)
{
    dsb(st);
}

void osal_smp_mb(void)
{
    dmb(ish);
}

void osal_smp_rmb(void)
{
#ifdef USER_BIT_64
    dmb(ishld);
#else
    dmb(ish);
#endif
}

void osal_smp_wmb(void)
{
    dmb(ishst);
}

void osal_isb(void)
{
    isb();
}

void osal_dsb(void)
{
#ifdef USER_BIT_64
    dsb(sy);
#else
    dsb();
#endif
}

void osal_dmb(void)
{
#ifdef USER_BIT_64
    dmb(sy);
#else
    dmb();
#endif
}
