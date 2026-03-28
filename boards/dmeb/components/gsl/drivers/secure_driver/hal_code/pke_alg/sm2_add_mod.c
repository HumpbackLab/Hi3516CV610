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
#if defined(CONFIG_PKE_SUPPORT_SM2)
#include "hal_pke_alg.h"

#include "crypto_drv_common.h"
#include "hal_pke_v5.h"
#include "pke_alg_inner.h"

int hal_pke_alg_sm2_add_mod(const drv_pke_data *a, const drv_pke_data *b, const drv_pke_data *c)
{
    int ret = CRYPTO_FAILURE;
    unsigned int klen;
    unsigned int work_len;
    const drv_pke_ecc_curve *ecc_curve = NULL;
    hal_pke_alg_ecc_init_check();

    ecc_curve = hal_pke_alg_ecc_get_curve();

    klen = ecc_curve->ksize;
    work_len = klen / ALIGNED_TO_WORK_LEN_IN_BYTE;

    /* Step 1: set data into DRAM. */
    hal_pke_set_ram(sec_arg_add_cs(ecc_addr_r, a->data, a->length, klen));
    hal_pke_set_ram(sec_arg_add_cs(ecc_addr_s, b->data, b->length, klen));
    hal_pke_set_ram(sec_arg_add_cs(ecc_addr_m, ecc_curve->n, klen, klen));

    /* Step 2: start calculate. */
    ret = inner_batch_instr_process(&instr_sm2_verify_t_3, work_len);
    crypto_chk_return(ret != CRYPTO_SUCCESS, ret, "inner_batch_instr_process failed\n");

    /* Step 3: get data out of DRAM. */
    hal_pke_get_ram(sec_arg_add_cs(ecc_addr_t, c->data, c->length));

    return CRYPTO_SUCCESS;
}
#endif
