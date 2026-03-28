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
#include "cipher_romable.h"

#include "drv_pke.h"

#define CRYPTO_PKE_MSG_MAX_SIZE (2 * 1024 * 1024) // max length: 2 MB

int32_t gsl_drv_cipher_pke_sm2_dsa_hash(const ext_pke_data *sm2_id, const ext_pke_ecc_point *pub_key,
    const ext_pke_data *msg, ext_pke_data *hash)
{
    drv_pke_msg sm2_msg = {0};
    if (msg == NULL || msg->data == NULL || msg->length > CRYPTO_PKE_MSG_MAX_SIZE) {
        return ERROR_INVALID_PARAM;
    }
    sm2_msg.data = msg->data;
    sm2_msg.length = msg->length;
    
    return drv_cipher_pke_sm2_dsa_hash(
        (const drv_pke_data *)sm2_id,
        (const drv_pke_ecc_point *)pub_key,
        (const drv_pke_msg *)&sm2_msg,
        (drv_pke_data *)hash
    );
}

int32_t gsl_drv_cipher_pke_sm2_verify(const ext_pke_ecc_point *pub_key, const ext_pke_data *hash,
    const ext_pke_ecc_sig *sig)
{
    return drv_cipher_pke_sm2_verify(
        (const drv_pke_ecc_point *)pub_key,
        (const drv_pke_data *)hash,
        (const drv_pke_ecc_sig *)sig
    );
}
