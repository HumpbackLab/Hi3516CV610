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

#ifndef CRYPTO_MBEDTLS_HARDEN_ADAPT_H
#define CRYPTO_MBEDTLS_HARDEN_ADAPT_H

int mbedtls_adapt_register_func(void);

void mbedtls_adapt_unregister_func(void);

#endif /* CRYPTO_MBEDTLS_HARDEN_ADAPT_H */
