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

#include "kapi_otp.h"

#include "drv_otp.h"
#include "crypto_drv_common.h"
#include "crypto_common_macro.h"

crypto_mutex g_otp_mutex;

#define kapi_otp_mutex_lock() do {          \
    crypto_mutex_lock(&g_otp_mutex);            \
} while (0)

#define kapi_otp_mutex_unlock() do {        \
    crypto_mutex_unlock(&g_otp_mutex);          \
} while (0)

td_s32 kapi_otp_init(td_void)
{
    td_s32 ret = TD_SUCCESS;
    crypto_kapi_func_enter();

    ret = crypto_mutex_init(&g_otp_mutex);
    crypto_chk_print(ret != TD_SUCCESS, "crypto_mutex_init failed, ret is 0x%x\n", ret);
    crypto_kapi_func_exit();

    return ret;
}

td_s32 kapi_otp_deinit(td_void)
{
    crypto_kapi_func_enter();
    crypto_mutex_destroy(&g_otp_mutex);
    crypto_kapi_func_exit();
    return TD_SUCCESS;
}

td_s32 kapi_otp_read_word(td_u32 offset, td_u32 *data)
{
    td_s32 ret = TD_SUCCESS;
    crypto_chk_return(crypto_is_otp_drv_init() != TD_TRUE, ERROR_NOT_INIT, "crypto otp driver not initialized\n");
    crypto_kapi_func_enter();

    kapi_otp_mutex_lock();
    ret = drv_otp_read_word(offset, data);
    crypto_chk_print(ret != TD_SUCCESS, "drv_otp_read_word failed, ret is 0x%x\n", ret);
    kapi_otp_mutex_unlock();

    crypto_kapi_func_exit();
    return ret;
}
CRYPTO_EXPORT_SYMBOL(kapi_otp_read_word);

#if defined(CONFIG_OTP_READ_BYTE_SUPPORT)
td_s32 kapi_otp_read_byte(td_u32 offset, td_u8 *data)
{
    td_s32 ret = TD_SUCCESS;
    crypto_kapi_func_enter();

    kapi_otp_mutex_lock();
    ret = drv_otp_read_byte(offset, data);
    crypto_chk_print(ret != TD_SUCCESS, "drv_otp_read_byte failed, ret is 0x%x\n", ret);
    kapi_otp_mutex_unlock();

    crypto_kapi_func_exit();
    return ret;
}
#else
td_s32 kapi_otp_read_byte(td_u32 offset, td_u8 *data)
{
    crypto_chk_return(crypto_is_otp_drv_init() != TD_TRUE, ERROR_NOT_INIT, "crypto otp driver not initialized\n");
    crypto_unused(offset);
    crypto_unused(data);

    crypto_log_err("otp read byte unsupport\n");
    return ERROR_UNSUPPORT;
}
#endif
CRYPTO_EXPORT_SYMBOL(kapi_otp_read_byte);

#if defined(CONFIG_OTP_WRITE_BYTE_SUPPORT)
td_s32 kapi_otp_write_byte(td_u32 offset, td_u8 data)
{
    td_s32 ret = TD_SUCCESS;
    crypto_kapi_func_enter();

    kapi_otp_mutex_lock();
    ret = drv_otp_write_byte(offset, data);
    crypto_chk_print(ret != TD_SUCCESS, "drv_otp_write_byte failed, ret is 0x%x\n", ret);
    kapi_otp_mutex_unlock();

    crypto_kapi_func_exit();
    return ret;
}
#else
td_s32 kapi_otp_write_byte(td_u32 offset, td_u8 data)
{
    crypto_chk_return(crypto_is_otp_drv_init() != TD_TRUE, ERROR_NOT_INIT, "crypto otp driver not initialized\n");
    crypto_unused(offset);
    crypto_unused(data);

    crypto_log_err("otp write byte unsupport\n");
    return ERROR_UNSUPPORT;
}
#endif
CRYPTO_EXPORT_SYMBOL(kapi_otp_write_byte);
