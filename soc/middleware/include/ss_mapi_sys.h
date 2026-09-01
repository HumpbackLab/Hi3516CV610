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

#ifndef __OT_MAPI_SYS_H__
#define __OT_MAPI_SYS_H__

#include "ot_mapi_errno.h"
#include "ot_mapi_comm_define.h"

#define OT_MAPI_SYS_EILLEGAL_PARAM OT_MAPI_DEF_ERR(OT_MAPI_MOD_SYS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_ILLEGAL_PARAM)
#define OT_MAPI_SYS_ENULL_PTR      OT_MAPI_DEF_ERR(OT_MAPI_MOD_SYS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NULL_PTR)
#define OT_MAPI_SYS_ENOT_PERM      OT_MAPI_DEF_ERR(OT_MAPI_MOD_SYS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOT_PERM)
#define OT_MAPI_SYS_ENOTREADY      OT_MAPI_DEF_ERR(OT_MAPI_MOD_SYS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_SYS_NOTREADY)
#define OT_MAPI_SYS_EBUSY          OT_MAPI_DEF_ERR(OT_MAPI_MOD_SYS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_BUSY)
#define OT_MAPI_SYS_ENOMEM         OT_MAPI_DEF_ERR(OT_MAPI_MOD_SYS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NOMEM)
#define OT_MAPI_SYS_ENO_REG_MSG \
    OT_MAPI_DEF_ERR(OT_MAPI_MOD_SYS, MAPI_EN_ERR_LEVEL_ERROR, MAPI_EN_ERR_NO_REGISTER_MSG)

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/** \addtogroup     COMM */
/** @{ */ /** <!-- [COMM] */

/**
 * @brief register vqe module.
 * @param[in] audioVqeCfg OT_MAPI_AUDIO_VqeAttr*:pointer of register vqe module attribute.
 * @return 0  register vqe module success.
 * @return non 0  register vqe module fail.
 */
TD_S32 SS_MAPI_SYS_RegisterVqeModule(const OT_MAPI_AUDIO_VqeAttr *audioVqeAttr);

/**
 * @brief init media.
 *        It must be called before other media MAPI,
 *        such as OT_MAPI_VCap_XXX,OT_MAPI_VProc_XXX,OT_MAPI_VEnc_XXX,OT_MAPI_Vo_XXX.etc.
 * @param[in] mediaAttr OT_MAPI_SYS_MediaAttr *:pointer of Media init attr.
 * @return 0  init media success.
 * @return non 0  init media fail.
 */
TD_S32 SS_MAPI_SYS_InitMedia(const OT_MAPI_SYS_MediaAttr *mediaAttr);

/**
 * @brief deinit media.
 * @return 0  deinit media success.
 * @return non 0  deinit media fail.
 */
TD_S32 SS_MAPI_SYS_DeinitMedia(TD_VOID);

/**
 * @brief allocate buffer from MMZ.
 * @param[out] phyAddr TD_U64*:The physical address of buffer.
 * @param[out] virtAddr TD_VOID **:The virtual address of buffer.
 * @param[in] bufLen TD_U32:The length of buffer.
 * @param[in] bufName TD_CHAR*:The name of buffer.
 * @param[in] isCache TD_BOOL:Whether the cache buffer is allocated.
 * @return 0  allocate buffer from MMZ successful.
 * @return non 0  allocate buffer from MMZ fail.
 */
TD_S32 SS_MAPI_SYS_AllocBuffer(TD_U64 *phyAddr, TD_VOID **virtAddr, TD_U32 bufLen, const TD_CHAR *bufName,
    TD_BOOL isCache);

/**
 * @brief free buffer from MMZ.
 * @param[in] phyAddr TD_U64:The physical address of buffer.
 * @param[in] virtAddr TD_VOID *:The virtual address of buffer.
 * @param[in] bufLen TD_U32:The length of buffer.
 * @return 0  free buffer from MMZ. successful.
 * @return non 0  free buffer from MMZ. fail.
 */
TD_S32 SS_MAPI_SYS_FreeBuffer(TD_U64 phyAddr, TD_VOID *virtAddr, TD_U32 bufLen);

/**
 * @brief Flush cache buffer.
 * @param[in] phyAddr TD_U64:The physical address of buffer.
 * @param[out] virtAddr TD_VOID *:The virtual address of buffer.
 * @param[in] bufLen TD_U32:The length of buffer.
 * @return 0  Flush buffer successful.
 * @return non 0  Flush buffer fail.
 */
TD_S32 SS_MAPI_SYS_FlushCache(TD_U64 phyAddr, TD_VOID *virtAddr, TD_U32 bufLen);

/**
 * @brief get vb block from vb.
 * @param[in] poolHdl TD_HANDLE *:The block from vb's handle.
 * @param[out] phyAddr TD_U64*:The physical address of block.
 * @param[out] virtAddr TD_VOID *:The virtual address of block.
 * @param[in] blkSize TD_U64:The length of block.
 * @param[in] mmzName const TD_CHAR *:The name of the DDR where the pool is located
 * @return 0  get buffer successful.
 * @return non 0  get buffer fail.
 */
TD_S32 SS_MAPI_SYS_GetVideoBlock(TD_HANDLE *poolHdl, TD_U64 *phyAddr, TD_VOID **virAddr, TD_U64 blkSize,
    const TD_CHAR *mmzName);

/**
 * @brief Free buffer from MMZ.
 * @param[in] phyAddr TD_U64:The physical address of block.
 * @param[in] virtAddr TD_VOID *:The virtual address of block.
 * @param[in] blkSize TD_U64:The length of block.
 * @return 0  release buffer successful.
 * @return non 0  release buffer fail.
 */
TD_S32 SS_MAPI_SYS_ReleaseVideoBlock(TD_U64 phyAddr, TD_VOID *virAddr, TD_U64 blkSize);

/**
 * @brief Register font mod callback.
 * @param[in] fontAttr OT_MAPI_SYS_FontAttr:The font mod attribute.
 * @return 0  release buffer successful.
 * @return non 0  release buffer fail.
 */
TD_S32 SS_MAPI_SYS_RegisterFontAttr(const OT_MAPI_SYS_FontAttr* fontAttr);

/**
 * @brief Set common config.
 * @param[in] cmd:OT_MAPI_SYS_CMD :type of config.
 * @param[in] flag:TD_BOOL: TD_TRUE use; TD_FALSE not use.
 * @return 0  release buffer successful.
 * @return non 0  release buffer fail.
 */
TD_S32 SS_MAPI_SYS_CommonConfig(OT_MAPI_SYS_CMD cmd, TD_BOOL flag);

/** @} */ /** <!-- ==== COMM End ==== */
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __OT_MAPI_SYS_H__ */
