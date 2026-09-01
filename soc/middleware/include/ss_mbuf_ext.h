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

#ifndef __MBUF_EXT_H__
#define __MBUF_EXT_H__

#include "ot_mbuf_define_ext.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/* \addtogroup     COMMON */
/* @{ */ /** <!-- [COMMON] */

/**
 * @brief allocate of MBUF.
 * @param[in] TD_VOID   *argv   :passing param
 * @param[in,out] OT_MBUF_CFG_S   *pstMbufCfg : property of Buffer
 * @param[out,in]  TD_MW_PTR*         pHandle:      MbufHandle
 * @return  TD_SUCCESS success
 * @return OT_ERR_MBUF_ILLEGALPARAM  illegal params
 * @return OT_ERR_MBUF_UNINITIALIZED  uninit of MBUF
 */
TD_S32 SS_MBUF_GetBuffer(const TD_VOID *argv, OT_MBUF_CFG_S *pstMbufCfg, TD_MW_PTR *pHandle);

/**
 * @brief realse MBUF.
 * @param[in] TD_VOID   *argv   :passing param
 * @param[out,in]  TD_MW_PTR         hHandle:      MbufHandle
 * @return  TD_SUCCESS success
 * @return OT_ERR_MBUF_ILLEGALPARAM  illegal params
 * @return OT_ERR_MBUF_UNINITIALIZED  uninit of MBUF
 */
TD_S32 SS_MBUF_ReleaseBuffer(const TD_VOID *argv, TD_MW_PTR hHandle);

/**
 * @brief register MBUF payload type, for example 0 for video 1 for audio.
 * @param[in] TD_MW_PTR hHandle : MbufHandle
 * @param[in]  TD_U8   u8PayloadType:      payload type 0~254
 * @return  TD_SUCCESS success
 * @return OT_ERR_MBUF_ILLEGALPARAM  illegal params
 * @return OT_ERR_MBUF_UNINITIALIZED  uninit of MBUF
 */
TD_S32 SS_MBUF_RegisterPayload(TD_MW_PTR hHandle, TD_U8 u8PayloadType);

/**
 * @brief unregister MBUF payload type.
 * @param[in] TD_MW_PTR hHandle  : MbufHandle
 * @param[in]  TD_U8   u8PayloadType:      payload type 0~254
 * @return  TD_SUCCESS success
 * @return OT_ERR_MBUF_ILLEGALPARAM  illegal params
 * @return OT_ERR_MBUF_UNINITIALIZED  uninit of MBUF
 */
TD_S32 SS_MBUF_UnregisterPayload(TD_MW_PTR hHandle, TD_U8 u8PayloadType);

/**
* @brief enable read/write ptr for MBUF according to the payload type.
* @param[in] TD_MW_PTR hHandle  : MbufHandle
* @param[in]  TD_U8   u8PayloadType:      payload type 0~254
* @param[in]  TD_BOOL bEnableRead :      enable read ptr or not
* @param[in]  TD_BOOL bEnableWrite:      enable write ptr or not
* @return  TD_SUCCESS success
* @return OT_ERR_MBUF_ILLEGALPARAM  illegal params
* @return OT_ERR_MBUF_UNINITIALIZED  uninit of MBUF
 */
TD_S32 SS_MBUF_SetRWEnable(TD_MW_PTR hHandle, TD_U8 u8PayloadType, TD_BOOL bEnableRead, TD_BOOL bEnableWrite);

/**
* @brief get the  read/write enable prt for MBUF according to the payload type.
* @param[in] TD_MW_PTR hHandle  : MbufHandle
* @param[in]  TD_U8   u8PayloadType:      payload type 0~254
* @param[in]  TD_BOOL *bEnableRead :      enable read ptr or not
* @param[in]  TD_BOOL *bEnableWrite:      enable write ptr or not
* @return  TD_SUCCESS success
* @return OT_ERR_MBUF_ILLEGALPARAM  illegal params
* @return OT_ERR_MBUF_UNINITIALIZED  uninit of MBUF
 */
TD_S32 SS_MBUF_GetRWEnable(TD_MW_PTR hHandle, TD_U8 u8PayloadType, TD_BOOL *pbEnableRead, TD_BOOL *pbEnableWrite);

/**
* @brief write slice into MBUF
* @param[in] TD_MW_PTR hHandle : MbufHandle
* @param[in]   OT_MBUF_SLICEINFO_S *pstSliceInfo     slice info data
* @return  TD_SUCCESS success
* @return OT_ERR_MBUF_ILLEGALPARAM  illegal params
* @return OT_ERR_MBUF_UNINITIALIZED  uninit of MBUF
* @return OT_ERR_MBUF_FULL  full of MBUF
 */
TD_S32 SS_MBUF_WriteSlice(TD_MW_PTR hHandle, const OT_MBUF_SLICEINFO_S *pstSliceInfo);

/**
* @brief read data from MBUF
* @param[in] TD_MW_PTR hHandle  : MbufHandle
* @param[in]  TD_U8   u8PayloadType    payload type
* @param[out] OT_MBUF_SLICEINFO_S *pstSliceInfo  read out slice info
* @return  TD_SUCCESS success
* @return OT_ERR_MBUF_ILLEGALPARAM  illegal params
* @return OT_ERR_MBUF_UNINITIALIZED  uninit of MBUF
* @return OT_ERR_MBUF_NODATA  no such data of the giving payload type
 */
TD_S32 SS_MBUF_ReadSlice(TD_MW_PTR hHandle, TD_U8 u8PayloadType, OT_MBUF_SLICEINFO_S *pstSliceInfo);

/**
* @brief  forward the read ptr for the payload type data
* @param[in] TD_MW_PTR hHandle  : MbufHandle
* @param[in]  TD_U8   u8PayloadType:    payload type
* @param[out] TD_U32  u32Step:  moving steps for the read ptr,1 for move one slice after
* @return  TD_SUCCESS success
* @return OT_ERR_MBUF_ILLEGALPARAM  illegal params
* @return OT_ERR_MBUF_UNINITIALIZED  uninit of MBUF
 */
TD_S32 SS_MBUF_Forward(TD_MW_PTR hHandle, TD_U8 u8PayloadType, TD_U32 u32Step);

/**
* @brief  print the debug info og MBUF
* @param[in] TD_MW_PTR hHandle  : MbufHandle
* @param[in]  TD_U8   u8PayloadType :   payload type
 */
TD_VOID SS_MBUF_Debug(TD_MW_PTR hHandle, TD_U8 u8PayloadType);

/**
* @brief  get slice data offset
* @param[in] TD_MW_PTR hHandle  : MbufHandle
* @param[in]  OT_MBUF_SLICEINFO_S* pstSliceInfo:   mbuffer slice info
* @param[out] TD_U32* pu32Offset: slice info offset
* @return  TD_SUCCESS success
* @return OT_ERR_MBUF_ILLEGALPARAM  illegal params
* @return OT_ERR_MBUF_UNINITIALIZED  uninit of MBUF
* @return OT_ERR_MBUF_FULL   MBUF is full
 */
TD_S32 SS_MBUF_GetSliceDataOffset(TD_MW_PTR hHandle, const OT_MBUF_SLICEINFO_S *pstSliceInfo, TD_U32 *pu32Offset);

/** @} */ /** <!-- ==== COMMON End ==== */
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __MBUF_EXT_H__ */
