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

#ifndef OT_FLASH_H
#define OT_FLASH_H
#include "ot_mw_type.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#define OT_FLASH_NAME_LEN 32 /* Flash Name max length */

#define INVALID_FD (-1)
#define OT_FLASH_RW_FLAG_RAW 0x0         /* read and write without OOB,for example: kernel/uboot/ubi/cramfs.. */
#define OT_FLASH_RW_FLAG_WITH_OOB 0x1    /* read and write with OOB, example: yaffs2 filesystem image */
#define OT_FLASH_RW_FLAG_ERASE_FIRST 0x2 /* erase before write */

/*
 * this macro for return value when nand flash have bad block or valid length less partition length
 * comment:When nand have bad block.
 * Do write/read/erase action may let effective length smaller than partition size or open length.
 * So after read/write/erase effective length, return the value
 */
#define OT_FLASH_END_DUETO_BADBLOCK (-10)

/* flash type */
typedef enum {
    OT_FLASH_TYPE_SPINOR, /* SPINOR flash type */
    OT_FLASH_TYPE_NAND,   /* NAND flash type */
    OT_FLASH_TYPE_EMMC,   /* EMMC flash type */
    OT_FLASH_TYPE_BUTT    /* Invalid flash type */
} OT_FLASH_Type;

/* Flash partition access permission type */
typedef enum {
    ACCESS_NONE = 0,
    ACCESS_RD = (1 << 1), /* Offset leftwards by 1 bits */
    ACCESS_WR = (1 << 2), /* Offset leftwards by 2 bits */
    ACCESS_RDWR = (ACCESS_RD | ACCESS_WR),
    ACCESS_BUTT
} OT_FLASH_AccessPerm;

/* Flash partition descriptions */
typedef struct {
    TD_U64 startAddr;                    /* Partiton start address */
    TD_U64 partSize;                     /* Partition size */
    TD_U32 blockSize;                    /* The Block size of the flash where this partition at */
    OT_FLASH_Type flashType;             /* The flash type where this partition at */
    TD_CHAR devName[OT_FLASH_NAME_LEN];  /* The device node name where this partition relate to */
    TD_CHAR partName[OT_FLASH_NAME_LEN]; /* The partition name of this partition */
    OT_FLASH_AccessPerm perm;            /* The partition access permission type */
} OT_FLASH_PartInfo;

/* Flash Information */
typedef struct {
    TD_U64 totalSize;            /* flash total size */
    TD_U64 partSize;             /* flash partition size */
    TD_U32 blockSize;            /* flash block size */
    TD_U32 pageSize;             /* flash page size */
    TD_U32 oobSize;              /* flash OOB size */
    TD_U64 openAddr;             /* flash open address */
    TD_U64 openLeng;             /* flash open length */
    OT_FLASH_Type flashType;     /* flash type */
    OT_FLASH_PartInfo *partInfo; /* parition descriptions on this flash */
} OT_FLASH_Info;

TD_HANDLE SS_FLASH_Open(OT_FLASH_Type flashType, const TD_CHAR *partitionName, TD_U64 address, TD_U64 len);

TD_S32 SS_FLASH_Close(TD_HANDLE flashHdl);

TD_S32 SS_FLASH_GetInfo(TD_HANDLE flashHdl, OT_FLASH_Info *flashInfo);

TD_S32 SS_FLASH_Read(TD_HANDLE flashHdl, TD_U64 offset, TD_U8 *buf, TD_U32 len);

TD_S32 SS_FLASH_Write(TD_HANDLE flashHdl, TD_U64 offset, const TD_U8 *buf, TD_U32 len);

TD_S32 SS_FLASH_Erase(TD_HANDLE flashHdl, TD_U64 offset, TD_U32 len);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* OT_FLASH_H */
