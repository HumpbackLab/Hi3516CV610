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

#include <crypto/sha.h>
#include <linux/module.h>
#include <linux/crypto.h>
#include "linux/scatterlist.h"
#include "ot_reg.h"

osal_mutex hash_channel_lock;

#define HASH_CHUNK_SIZE (256 * 1024)

static int hash_set_digest_len(crypto_hash_type hash_type, unsigned int *digest_lenth)
{
    switch (hash_type) {
        case CRYPTO_HASH_TYPE_SHA224:
            *digest_lenth = SHA224_DIGEST_SIZE;
            break;
        case CRYPTO_HASH_TYPE_SHA256:
            *digest_lenth = SHA256_DIGEST_SIZE;
            break;
        case CRYPTO_HASH_TYPE_SHA384:
            *digest_lenth = SHA384_DIGEST_SIZE;
            break;
        case CRYPTO_HASH_TYPE_SHA512:
            *digest_lenth = SHA512_DIGEST_SIZE;
            break;
        default:
            return -EINVAL;
    }
    return TD_SUCCESS;
}

static int get_hash_type(struct hash_ctx *ctx, const char *alg_name)
{
    crypto_hash_type hash_type;

    if (!strcmp(alg_name, "sha224")) {
        hash_type = CRYPTO_HASH_TYPE_SHA224;
    } else if (!strcmp(alg_name, "sha256")) {
        hash_type = CRYPTO_HASH_TYPE_SHA256;
    } else if (!strcmp(alg_name, "sha384")) {
        hash_type = CRYPTO_HASH_TYPE_SHA384;
    } else if (!strcmp(alg_name, "sha512")) {
        hash_type = CRYPTO_HASH_TYPE_SHA512;
    } else {
        cprint("input hash type is %s, not support yet\r\n", alg_name);
        return -EINVAL;
    }

    ctx->hash_attr.hash_type = hash_type;
    ctx->hash_attr.is_long_term = TD_FALSE;
    return hash_set_digest_len(hash_type, &ctx->digest_lenth);
}

static int crypto_hash_ctx_get(td_handle handle, hardware_hash_clone_ctx *hard_ctx)
{
    int ret;
    crypto_hash_clone_ctx crypto_ctx;

    ret = kapi_cipher_hash_get(handle, &crypto_ctx);
    cryptodev_chk_return(ret != TD_SUCCESS, -EINVAL, "drv get ctx failed\r\n");

    hard_ctx->tail_len = crypto_ctx.tail_len;
    hard_ctx->hash_type = crypto_ctx.hash_type;
    ret = memcpy_s(hard_ctx->length, sizeof(hard_ctx->length), crypto_ctx.length, sizeof(crypto_ctx.length));
    cryptodev_chk_return(ret != TD_SUCCESS, -EINVAL, "memcpy_s failed\r\n");
    ret = memcpy_s(hard_ctx->state, sizeof(hard_ctx->state), crypto_ctx.state, sizeof(crypto_ctx.state));
    cryptodev_chk_return(ret != TD_SUCCESS, -EINVAL, "memcpy_s failed\r\n");
    ret = memcpy_s(hard_ctx->tail, sizeof(hard_ctx->tail), crypto_ctx.tail, sizeof(crypto_ctx.tail));
    cryptodev_chk_return(ret != TD_SUCCESS, -EINVAL, "memcpy_s failed\r\n");

    return TD_SUCCESS;
}

static int crypto_hash_ctx_set(td_handle handle, hardware_hash_clone_ctx *hard_ctx)
{
    int ret;
    crypto_hash_clone_ctx crypto_ctx;

    crypto_ctx.tail_len = hard_ctx->tail_len;
    crypto_ctx.hash_type = hard_ctx->hash_type;
    ret = memcpy_s(crypto_ctx.length, sizeof(crypto_ctx.length), hard_ctx->length, sizeof(hard_ctx->length));
    cryptodev_chk_return(ret != TD_SUCCESS, -EINVAL, "memcpy_s failed\r\n");
    ret = memcpy_s(crypto_ctx.state, sizeof(crypto_ctx.state), hard_ctx->state, sizeof(hard_ctx->state));
    cryptodev_chk_return(ret != TD_SUCCESS, -EINVAL, "memcpy_s failed\r\n");
    ret = memcpy_s(crypto_ctx.tail, sizeof(crypto_ctx.tail), hard_ctx->tail, sizeof(hard_ctx->tail));
    cryptodev_chk_return(ret != TD_SUCCESS, -EINVAL, "memcpy_s failed\r\n");

    ret = kapi_cipher_hash_set(handle, &crypto_ctx);
    cryptodev_chk_return(ret != TD_SUCCESS, -EINVAL, "drv get ctx failed\r\n");

    return TD_SUCCESS;
}

static int hash_channel_tx(struct ahash_request *req, enum hash_tx_op op, const u8 *data,
    unsigned int len)
{
    int ret = TD_FAILURE;
    struct hash_ctx *ctx = NULL;
    const crypto_buf_attr src_buf = {
        .virt_addr = (u8 *)data
    };
    bool restore;
    bool finish;

    ctx = crypto_ahash_ctx(crypto_ahash_reqtfm(req));
    cryptodev_chk_return(ctx == TD_NULL, ERROR_PARAM_IS_NULL, "ctx is NULL\n");

    if (op != HASH_OP_INIT && op != HASH_OP_DIGEST) {
        cryptodev_chk_return(ctx->is_init != TD_TRUE, -EINVAL, "hash channel not init\r\n");
    }

    restore = (op == HASH_OP_UPDATE || op == HASH_OP_FINAL || op == HASH_OP_FINUP);
    finish = (op == HASH_OP_FINAL || op == HASH_OP_FINUP || op == HASH_OP_DIGEST);

    ret = kapi_cipher_hash_init();
    cryptodev_chk_goto_with_ret(ret != TD_SUCCESS, tx_exit, -EINVAL, "kapi_cipher_hash_init failed\r\n");

    ret = kapi_cipher_hash_start(&ctx->hash_handle, &ctx->hash_attr);
    cryptodev_chk_goto_with_ret(ret != TD_SUCCESS, tx_deinit, -EINVAL, "kapi_cipher_hash_start failed\r\n");

    if (restore) {
        ret = crypto_hash_ctx_set(ctx->hash_handle, &ctx->clone_ctx);
        cryptodev_chk_goto_with_ret(ret != TD_SUCCESS, tx_destroy, -EINVAL, "kapi_cipher_hash_set failed\r\n");
    }

    if (op == HASH_OP_INIT) {
        ret = crypto_hash_ctx_get(ctx->hash_handle, &ctx->clone_ctx);
        cryptodev_chk_goto_with_ret(ret != TD_SUCCESS, tx_destroy, -EINVAL, "kapi_cipher_hash_get failed\r\n");
        ctx->is_init = TD_TRUE;
        goto tx_destroy;
    }

    if (op != HASH_OP_FINAL && len != 0) {
        ret = kapi_cipher_hash_update(ctx->hash_handle, &src_buf, len);
        cryptodev_chk_goto_with_ret(ret != TD_SUCCESS, tx_destroy, -EINVAL, "kapi_cipher_hash_update failed\r\n");
    }

    if (op == HASH_OP_UPDATE) {
        ret = crypto_hash_ctx_get(ctx->hash_handle, &ctx->clone_ctx);
        cryptodev_chk_goto_with_ret(ret != TD_SUCCESS, tx_destroy, -EINVAL, "kapi_cipher_hash_get failed\r\n");
    }

    if (finish) {
        ret = kapi_cipher_hash_finish(ctx->hash_handle, req->result, &ctx->digest_lenth);
        if (ret == TD_SUCCESS) {
            goto tx_deinit;
        }
    }
tx_destroy:
    (void)kapi_cipher_hash_destroy(ctx->hash_handle);
tx_deinit:
    (void)kapi_cipher_hash_deinit();
tx_exit:
    if (ret != TD_SUCCESS || (op != HASH_OP_INIT && op != HASH_OP_UPDATE)) {
        ctx->is_init = TD_FALSE;
    }
    return ret;
}

static int hash_update_sg(struct ahash_request *req)
{
    int ret = TD_SUCCESS;
    u8 *buf = NULL;
    unsigned int done = 0;
    unsigned int chunk = 0;
    unsigned int buf_size = 0;
    unsigned int total = req->nbytes;
    struct hash_ctx *ctx = crypto_ahash_ctx(crypto_ahash_reqtfm(req));

    buf_size = min(total, (unsigned int)HASH_CHUNK_SIZE);
    buf = osal_kmalloc(buf_size, GFP_KERNEL);
    if (buf == NULL) {
        return -ENOMEM;
    }

    while (done < total) {
        chunk = min(total - done, (unsigned int)HASH_CHUNK_SIZE);
        if (sg_copy_buffer(req->src, sg_nents(req->src), buf, chunk, done, true) != chunk) {
            ret = -EINVAL;
            break;
        }

        ret = hash_channel_tx(req, HASH_OP_UPDATE, buf, chunk);
        if (ret != TD_SUCCESS) {
            break;
        }
        done += chunk;
    }

    memzero_explicit(buf, buf_size);
    osal_kfree(buf);

    if (ret != TD_SUCCESS) {
        ctx->is_init = TD_FALSE;
    }

    return ret;
}

static int lock_hash_init(struct ahash_request *req)
{
    int ret;

    enter_func();
    osal_mutex_lock(&hash_channel_lock);
    ret = hash_channel_tx(req, HASH_OP_INIT, NULL, 0);
    osal_mutex_unlock(&hash_channel_lock);
    exit_func();
    return ret;
}

static int lock_hash_update(struct ahash_request *req)
{
    int ret;

    enter_func();
    osal_mutex_lock(&hash_channel_lock);
    ret = hash_update_sg(req);
    osal_mutex_unlock(&hash_channel_lock);
    exit_func();
    return ret;
}

static int lock_hash_final(struct ahash_request *req)
{
    int ret;

    enter_func();
    osal_mutex_lock(&hash_channel_lock);
    ret = hash_channel_tx(req, HASH_OP_FINAL, NULL, 0);
    osal_mutex_unlock(&hash_channel_lock);
    exit_func();
    return ret;
}

static int lock_hash_finup(struct ahash_request *req)
{
    int ret;

    enter_func();
    osal_mutex_lock(&hash_channel_lock);

    ret = hash_update_sg(req);
    if (ret == TD_SUCCESS) {
        ret = hash_channel_tx(req, HASH_OP_FINAL, NULL, 0);
    }
    
    osal_mutex_unlock(&hash_channel_lock);
    exit_func();
    return ret;
}

static int lock_hash_digest(struct ahash_request *req)
{
    int ret;

    enter_func();
    osal_mutex_lock(&hash_channel_lock);

    ret = hash_channel_tx(req, HASH_OP_INIT, NULL, 0);
    if (ret == TD_SUCCESS) {
        ret = hash_update_sg(req);
    }
    if (ret == TD_SUCCESS) {
        ret = hash_channel_tx(req, HASH_OP_FINAL, NULL, 0);
    }

    osal_mutex_unlock(&hash_channel_lock);
    exit_func();
    return ret;
}

static int hash_export(struct ahash_request *req, void *out)
{
    struct hash_ctx *ctx = crypto_ahash_ctx(crypto_ahash_reqtfm(req));

    return memcpy_s(out, crypto_ahash_statesize(crypto_ahash_reqtfm(req)),
        &ctx->clone_ctx, sizeof(ctx->clone_ctx));
}

static int hash_import(struct ahash_request *req, const void *in)
{
    struct hash_ctx *ctx = crypto_ahash_ctx(crypto_ahash_reqtfm(req));
    int ret;

    ret = memcpy_s(&ctx->clone_ctx, sizeof(ctx->clone_ctx), in, sizeof(ctx->clone_ctx));
    cryptodev_chk_return(ret != EOK, -EINVAL, "memcpy_s failed\r\n");

    ret = hash_set_digest_len(ctx->clone_ctx.hash_type, &ctx->digest_lenth);
    cryptodev_chk_return(ret != EOK, -EINVAL, "import hash type is invalid\r\n");

    ctx->hash_attr.hash_type = ctx->clone_ctx.hash_type;
    ctx->hash_attr.is_long_term = TD_FALSE;
    ctx->is_init = TD_TRUE;
    return TD_SUCCESS;
}

static int hash_init_tfm(struct crypto_ahash *tfm)
{
    struct hash_ctx *ctx = crypto_ahash_ctx(tfm);
    int ret;

    ret = memset_s(ctx, sizeof(struct hash_ctx), 0, sizeof(struct hash_ctx));
    cryptodev_chk_return(ret != EOK, -EINVAL, "memset_s failed\r\n");

    ret = get_hash_type(ctx, crypto_tfm_alg_name(crypto_ahash_tfm(tfm)));
    cryptodev_chk_return(ret != EOK, -EINVAL, "get_hash_type failed\r\n");

    ctx->hash_handle = INVALID_HANDLE;
    ctx->is_init = TD_FALSE;
    return TD_SUCCESS;
}

static void hash_exit_tfm(struct crypto_ahash *tfm)
{
    struct hash_ctx *ctx = crypto_ahash_ctx(tfm);

    ctx->is_init = TD_FALSE;
    ctx->hash_handle = INVALID_HANDLE;
}

struct ahash_alg ahash_algs[4] = {
    {
        .init = lock_hash_init,
        .update = lock_hash_update,
        .final = lock_hash_final,
        .finup = lock_hash_finup,
        .digest = lock_hash_digest,
        .export = hash_export,
        .import = hash_import,
        .init_tfm = hash_init_tfm,
        .exit_tfm = hash_exit_tfm,
        .halg = {
            .digestsize = SHA224_DIGEST_SIZE,
            .statesize = sizeof(hardware_hash_clone_ctx),
            .base = {
                .cra_name = "sha224",
                .cra_driver_name = "ot_drv_sha224",
                .cra_priority = 2000,
                .cra_blocksize = SHA256_BLOCK_SIZE,
                .cra_ctxsize = sizeof(struct hash_ctx),
                .cra_module = THIS_MODULE,
            }
        }
    },
    {
        .init = lock_hash_init,
        .update = lock_hash_update,
        .final = lock_hash_final,
        .finup = lock_hash_finup,
        .digest = lock_hash_digest,
        .export = hash_export,
        .import = hash_import,
        .init_tfm = hash_init_tfm,
        .exit_tfm = hash_exit_tfm,
        .halg = {
            .digestsize = SHA256_DIGEST_SIZE,
            .statesize = sizeof(hardware_hash_clone_ctx),
            .base = {
                .cra_name = "sha256",
                .cra_driver_name = "ot_drv_sha256",
                .cra_priority = 2000,
                .cra_blocksize = SHA256_BLOCK_SIZE,
                .cra_ctxsize = sizeof(struct hash_ctx),
                .cra_module = THIS_MODULE,
            }
        }
    },
    {
        .init = lock_hash_init,
        .update = lock_hash_update,
        .final = lock_hash_final,
        .finup = lock_hash_finup,
        .digest = lock_hash_digest,
        .export = hash_export,
        .import = hash_import,
        .init_tfm = hash_init_tfm,
        .exit_tfm = hash_exit_tfm,
        .halg = {
            .digestsize = SHA384_DIGEST_SIZE,
            .statesize = sizeof(hardware_hash_clone_ctx),
            .base = {
                .cra_name = "sha384",
                .cra_driver_name = "ot_drv_sha384",
                .cra_priority = 2000,
                .cra_blocksize = SHA512_BLOCK_SIZE,
                .cra_ctxsize = sizeof(struct hash_ctx),
                .cra_module = THIS_MODULE,
            }
        }
    },
    {
        .init = lock_hash_init,
        .update = lock_hash_update,
        .final = lock_hash_final,
        .finup = lock_hash_finup,
        .digest = lock_hash_digest,
        .export = hash_export,
        .import = hash_import,
        .init_tfm = hash_init_tfm,
        .exit_tfm = hash_exit_tfm,
        .halg = {
            .digestsize = SHA512_DIGEST_SIZE,
            .statesize = sizeof(hardware_hash_clone_ctx),
            .base = {
                .cra_name = "sha512",
                .cra_driver_name = "ot_drv_sha512",
                .cra_priority = 2000,
                .cra_blocksize = SHA512_BLOCK_SIZE,
                .cra_ctxsize = sizeof(struct hash_ctx),
                .cra_module = THIS_MODULE,
            }
        }
    }
};
