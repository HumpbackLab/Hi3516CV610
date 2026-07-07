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

#include "ot_mpi_cipher.h"
#include "ot_mpi_utils.h"

td_s32 ot_mpi_cipher_symc_init(td_void)
{
    return UNIFY_MPI_SYMC_INIT();
}

td_s32 ot_mpi_cipher_symc_deinit(td_void)
{
    return UNIFY_MPI_SYMC_DEINIT();
}

td_s32 ot_mpi_cipher_symc_create(td_handle *symc_handle, const crypto_symc_attr *symc_attr)
{
    return UNIFY_MPI_SYMC_CREATE(symc_handle, symc_attr);
}

td_s32 ot_mpi_cipher_symc_destroy(td_handle symc_handle)
{
    return UNIFY_MPI_SYMC_DESTROY(symc_handle);
}

td_s32 ot_mpi_cipher_symc_set_config(td_handle symc_handle, const crypto_symc_ctrl_t *symc_ctrl)
{
    return UNIFY_MPI_SYMC_SET_CONFIG(symc_handle, symc_ctrl);
}

td_s32 ot_mpi_cipher_symc_attach(td_handle symc_handle, td_handle keyslot_handle)
{
    return UNIFY_MPI_SYMC_ATTACH(symc_handle, keyslot_handle);
}

td_s32 ot_mpi_cipher_symc_encrypt(td_handle symc_handle, const crypto_buf_attr *src_buf,
    const crypto_buf_attr *dst_buf, td_u32 length)
{
    return UNIFY_MPI_SYMC_ENCRYPT(symc_handle, src_buf, dst_buf, length);
}

td_s32 ot_mpi_cipher_symc_decrypt(td_handle symc_handle, const crypto_buf_attr *src_buf,
    const crypto_buf_attr *dst_buf, td_u32 length)
{
    return UNIFY_MPI_SYMC_DECRYPT(symc_handle, src_buf, dst_buf, length);
}

td_s32 ot_mpi_cipher_symc_get_tag(td_handle symc_handle, td_u8 *tag, td_u32 tag_length)
{
    return UNIFY_MPI_SYMC_GET_TAG(symc_handle, tag, tag_length);
}

td_s32 ot_mpi_cipher_mac_start(td_handle *symc_handle, const crypto_symc_mac_attr *mac_attr)
{
    return UNIFY_MPI_MAC_START(symc_handle, mac_attr);
}

td_s32 ot_mpi_cipher_mac_update(td_handle symc_handle, const crypto_buf_attr *src_buf, td_u32 length)
{
    return UNIFY_MPI_MAC_UPDATE(symc_handle, src_buf, length);
}

td_s32 ot_mpi_cipher_mac_finish(td_handle symc_handle, td_u8 *mac, td_u32 *mac_length)
{
    return UNIFY_MPI_MAC_FINISH(symc_handle, mac, mac_length);
}
