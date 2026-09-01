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

#ifndef __MBUF_DEFINE_EXT_H__
#define __MBUF_DEFINE_EXT_H__

#define OT_MBUF_FRAME_MAX_BLOCK (8)

#define OT_MBUF_MAX_PAYLOAD_TYPE_CNT (8)

#include "ot_mw_type.h"
/* \addtogroup     COMMON */
/* @{ */ /** <!-- [COMMON] */

/* error number */
#define OT_ERR_MBUF_BASE         TD_FAILURE
#define OT_ERR_MBUF_ILLEGALPARAM (OT_ERR_MBUF_BASE - 1)  /* illegal params */
#define OT_ERR_MBUF_REINITIALIZE  (OT_ERR_MBUF_BASE - 2)  /* re init of mbuffer */
#define OT_ERR_MBUF_UNINITIALIZED  (OT_ERR_MBUF_BASE - 3)  /* used with out init */
#define OT_ERR_MBUF_FULL         (OT_ERR_MBUF_BASE - 4)  /* mbuffer is full */
#define OT_ERR_MBUF_NODATA       (OT_ERR_MBUF_BASE - 5)  /*  cannot find the dada of the payload type */
#define OT_ERR_MBUF_REACHLIMIT   (OT_ERR_MBUF_BASE - 6)  /*  PayloadType reach the max num definition */
#define OT_ERR_MBUF_DISABLED     (OT_ERR_MBUF_BASE - 7)  /* read or write is not able to access */
#define OT_ERR_MBUF_DISLOCATED   (OT_ERR_MBUF_BASE - 8)  /*  err with the pos ,only can read in slice */
#define OT_ERR_MBUF_UNCOMPLETED  (OT_ERR_MBUF_BASE - 9)  /* do not write the frame compelety */
/* frame which is first or whose prev frame is not key framef */
#define OT_ERR_MBUF_NOTKEYFRAME  (OT_ERR_MBUF_BASE - 10)

#define CHECK_START_SLICE(x)  ((x) & (0x01)) /* check start slice of a frame */
#define CHECK_NORMAL_SLICE(x) ((x) & (0x02)) /* check middle slice of a frame */
#define CHECK_END_SLICE(x)    ((x) & (0x04)) /* check end slice of a frame */

#define SET_START_SLICE(x)  ((x) |= (0x01)) /* set the start slice of a frame */
#define SET_NORMAL_SLICE(x) ((x) |= (0x02)) /* set the middle slice of a frame */
#define SET_END_SLICE(x)    ((x) |= (0x04)) /* set the end slice of a frame */
#define CLEAR_SLICE(x)      ((x) = 0)       /* clear the slice of a frame */

/* call back funs of mbuffer */
typedef TD_S32 (*MbufAllocFunc)(const TD_VOID *argv, TD_U32 u32BufSize, TD_VOID **ppVmAddr);

typedef TD_S32 (*MbufFreeFunc)(const TD_VOID *argv, TD_VOID *pVmAddr);

typedef TD_S32 (*MbufMcopyFunc)(const TD_VOID *argv, TD_VOID *pDest, const TD_VOID *pSrc, TD_U32 u32Size);

typedef TD_S32 (*MbufCreateLockFunc)(const TD_VOID *argv);

typedef TD_S32 (*MbufDestroyLockFunc)(const TD_VOID *argv);

typedef TD_S32 (*MbufLockFunc)(const TD_VOID *argv);

typedef TD_S32 (*MbufUnLockFunc)(const TD_VOID *argv);

/* funcs of mbuffer abstract */
typedef struct {
    MbufAllocFunc pfnAlloc;             /* get the memory addr of the mbuffer */
    MbufFreeFunc pfnFree;               /* release memory space of the mbuffer func */
    MbufMcopyFunc pfnMemcpy;            /* mbuffer memory copy func */
    MbufCreateLockFunc pfnCreateLock;   /* mbuffer func of create lock */
    MbufDestroyLockFunc pfnDestroyLock; /* mbuffer func of destroy lock */
    MbufLockFunc pfnLock;               /* lock of mbuffer */
    MbufUnLockFunc pfnUnLock;           /* unlock of mbuffer */
} OT_MBUF_ABSTRACTFUNC_S;

/* mbuffer config */
typedef struct {
    TD_U32 u32BufSize;                 /* memory size of mbuffer */
    TD_S32 s32MaxPayload;              /* max patload type num in mbuffer */
    OT_MBUF_ABSTRACTFUNC_S stMBufFunc; /* register mbuf func structs */
} OT_MBUF_CFG_S;

/* mbuffer slice info */
typedef struct {
    TD_U64 u64Pts;                                /* timestamp if the frame */
    TD_U32 u32Seq;                                /* sequence num of the frame */
    TD_U32 u32FrameLen;                           /* length of the frame data */
    TD_U32 u32SliceLen;                           /* length of the slice data */
    TD_U32 u32HeadLen;                            /* length of slice data head space  */
    TD_U32 u32TailLen;                            /* length of slilce data tail space */
    TD_U32 u32SliceNum;                           /* slice sequence number */
    TD_U32 u32SliceCnt;                           /* slice count of the frame data */
    TD_BOOL bIsKeyFrame;                          /* whether keyframe or not */
    TD_U8 u8PayloadType;                          /* mbuffer data payload type 0~254 */
    TD_U8 u8SliceType;                            /* slice type 0x01-start 0x02-middle 0x04-end 0x05-single frame */
    TD_U8 *pAddr[OT_MBUF_FRAME_MAX_BLOCK];        /* start address of the data block */
    TD_U32 au32BlockLen[OT_MBUF_FRAME_MAX_BLOCK]; /* len of the block data agree with pAdder */
    TD_U32 u32BlockCount;
} OT_MBUF_SLICEINFO_S;

/* mbuffer frame data info */
typedef struct {
    TD_U32 u32SliceCnt;                /* mbuffer slice data count */
    OT_MBUF_SLICEINFO_S *pstSliceInfo; /* mbuffer slice data  info */
} OT_MBUF_FRAMEINFO_S;

/** @} */ /** <!-- ==== COMMON End ==== */

#endif /* __MBUF_DEFINE_EXT_H__ */
