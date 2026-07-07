/*
 * Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include "drv_pke_cal.h"
#include "hal_pke_alg.h"
#include "drv_pke_inner.h"

#include "crypto_drv_common.h"

td_s32 drv_cipher_pke_exp_mod(const drv_pke_data *n, const drv_pke_data *k, const drv_pke_data *in,
    const drv_pke_data *out)
{
    int ret;
    pke_null_ptr_chk(n);
    pke_null_ptr_chk(n->data);
    pke_null_ptr_chk(k);
    pke_null_ptr_chk(k->data);
    pke_null_ptr_chk(in);
    pke_null_ptr_chk(in->data);
    pke_null_ptr_chk(out);
    pke_null_ptr_chk(out->data);

#if defined(CONFIG_PKE_TRACE_ENABLE)
    crypto_dump_data("n", n->data, n->length);
    crypto_dump_data("k", k->data, k->length);
    crypto_dump_data("in", in->data, in->length);
#endif
    ret = hal_pke_alg_rsa_exp_mod(n, k, in, out);

#if defined(CONFIG_PKE_TRACE_ENABLE)
    crypto_dump_data("out = in^k mod n", out->data, out->length);
#endif
    return ret;
}
