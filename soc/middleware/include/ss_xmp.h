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

#ifndef OT_XMP_H
#define OT_XMP_H

#include "ot_mw_type.h"
#include "ot_error_def.h"
#include "ot_defs.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define OT_XMP_MAX_NAMESPACE_PATH (128)
#define OT_XMP_MAX_KEY_PATH       (64)
#define OT_XMP_MAX_HANDLE_NUM     (10)
#define OT_XMP_MAX_NAMESPACE_NUM  (10)
#define XMP_MODULE_NAME        "XMP"

typedef enum OT_APP_XMP_ERR_CODE_E {
    /* general error code */
    OT_APP_XMP_ERR_EINVAL_PAEAMETER = 0x61,
    OT_APP_XMP_ERR_NULL_PTR = 0x62,
    OT_APP_XMP_ERR_NOMEM = 0x63,
    OT_APP_XMP_ERR_GET_PAEAMETER = 0x64,
    OT_APP_XMP_ERR_INIT = 0x65,
    OT_APP_XMP_ERR_INSTANTE = 0x66,
    OT_APP_XMP_ERR_DEINIT = 0x67,
    OT_APP_XMP_ERR_TYPE = 0x68,
    OT_APP_XMP_BUTT = 0xFF
} OT_APP_XMP_ERR_CODE_E;

/* general error code */
#define OT_ERR_XMP_EINVAL_PAEAMETER OT_APP_DEF_ERR(OT_APPID_XMP, APP_ERR_LEVEL_ERROR, OT_APP_XMP_ERR_EINVAL_PAEAMETER)
#define OT_ERR_XMP_NULL_PTR         OT_APP_DEF_ERR(OT_APPID_XMP, APP_ERR_LEVEL_ERROR, OT_APP_XMP_ERR_NULL_PTR)
#define OT_ERR_XMP_NOMEM            OT_APP_DEF_ERR(OT_APPID_XMP, APP_ERR_LEVEL_ERROR, OT_APP_XMP_ERR_NOMEM)
#define OT_ERR_XMP_GET_PAEAMETER    OT_APP_DEF_ERR(OT_APPID_XMP, APP_ERR_LEVEL_ERROR, OT_APP_XMP_ERR_GET_PAEAMETER)
#define OT_ERR_XMP_INIT             OT_APP_DEF_ERR(OT_APPID_XMP, APP_ERR_LEVEL_ERROR, OT_APP_XMP_ERR_INIT)
#define OT_ERR_XMP_INSTANTE         OT_APP_DEF_ERR(OT_APPID_XMP, APP_ERR_LEVEL_ERROR, OT_APP_XMP_ERR_INSTANTE)
#define OT_ERR_XMP_DEINIT           OT_APP_DEF_ERR(OT_APPID_XMP, APP_ERR_LEVEL_ERROR, OT_APP_XMP_ERR_DEINIT)
#define OT_ERR_XMP_TYPE             OT_APP_DEF_ERR(OT_APPID_XMP, APP_ERR_LEVEL_ERROR, OT_APP_XMP_ERR_TYPE)

typedef struct XMP_NS_S {
    TD_CHAR aszPrefix[OT_XMP_MAX_KEY_PATH];
    TD_CHAR aszURI[OT_XMP_MAX_NAMESPACE_PATH];
} OT_XMP_NS_S;

typedef struct XMP_WRITER_ATTS_S {
    TD_S32 s32NSCnt;
    OT_XMP_NS_S *pstNameSpaces[OT_XMP_MAX_NAMESPACE_NUM];
} OT_XMP_WRITER_ATTS_S;

typedef struct XMP_READER_ATTRS_S {
    TD_S32 s32InputBufLen;
    TD_CHAR *pszInputBuf;
} OT_XMP_READER_ATTRS_S;

typedef enum XMP_ATTR_TYPE_E {
    OT_XMP_ATTR_READER = 0,
    OT_XMP_ATTR_WRITER,
    OT_XMP_ATTR_BUTT
} OT_XMP_ATTR_TYPE_E;

typedef struct XMP_ATTR_S {
    OT_XMP_ATTR_TYPE_E enXMPAttrType;
    union {
        OT_XMP_READER_ATTRS_S stReaderAttr;
        OT_XMP_WRITER_ATTS_S stWriterAttr;
    };
} OT_XMP_ATTR_S;

/**
 * @brief key value callback
 * @param[in] pszkey TD_CHAR* :  key
 * @param[in] pszValue TD_CHAR*  : value
 * @return   0 success
 * @return  err num  failure
 */
typedef TD_S32 (*OT_XMP_HANDLE_KEYVALUE_FN)(const TD_CHAR *pszkey, const TD_CHAR *pszValue);

/**
 * @brief The XMP module is initialized
 * @param   void
 * @return   0 success
 * @return  err num  failure
 */
TD_S32 SS_XMP_Init(TD_VOID);

/**
 * @brief XMP module to deinit
 * @param   void
 * @return   0 success
 * @return  err num  failure
 */
TD_S32 SS_XMP_DeInit(TD_VOID);

/**
 * @brief Create xmp instance object
 * @param[in] attr OT_XMP_ATTR_S :  xmp attr
 * @param[out] pHandle OT_XMP_HANDLE* : return xmp handle
 * @return   0 success
 * @return  err num  failure
 */
TD_S32 SS_XMP_Create(const OT_XMP_ATTR_S *attr, TD_MW_PTR *ppXMP);

/**
 * @brief Destroy XMP instance object
 * @param[in] pHandle OT_XMP_HANDLE : xmp handle
 * @return   0 success
 * @return  err num  failure
 */
TD_S32 SS_XMP_Destroy(TD_MW_PTR pXMP);

/**
 * @brief Gets the XMP data attribute value after parsing
 * @param[in] hXMPhandle OT_XMP_HANDLE :xmp handle
 * @param[in] nameSpace TD_CHAR* : NameSpace
 * @param[in] key TD_CHAR* : key
 * @param[out] value TD_CHAR* : return Value
 * @param[in/out] ps32ValueBuflen TD_S32* : Value malloc Buflen
 * @return   0 success
 * @return  err num  failure
 */
TD_S32 SS_XMP_GetProperty(TD_MW_PTR pXMP, const TD_CHAR *nameSpace, const TD_CHAR *key, TD_CHAR *value,
                          TD_S32 *valueBuflen);

/**
 * @brief  Add XMP properties and attribute values
 * @param[in] hXMPhandle OT_XMP_HANDLE :xmp handle
 * @param[in] nameSpace TD_CHAR* : NameSpace
 * @param[in] key TD_CHAR* : key
 * @param[out] value TD_CHAR* :  Value
 * @return   0 success
 * @return  err num  failure
 */
TD_S32 SS_XMP_AddProperty(TD_MW_PTR pXMP, const TD_CHAR *nameSpace, const TD_CHAR *key,
                          const TD_CHAR *value);

/**
 * @brief Get the string after the XMP data is generated
 * @param[in] hXMPhandle OT_XMP_HANDLE :xmp handle
 * @param[out] pszBuf TD_CHAR* : return string value
 * @param[in/out] ps32Buflen TD_S32* : malloc buf/buf len
 * @return   0 success
 * @return  err num  failure
 */
TD_S32 SS_XMP_ToString(TD_MW_PTR pXMP, TD_CHAR *pszBuf, TD_S32 *ps32Buflen);

/**
 * @brief  Gets the Parsed list of XMP data attributes and attribute values
 * @param[in] hXMPhandle OT_XMP_HANDLE :xmp handle
 * @param[in] nameSpace TD_CHAR* : NameSpace
 * @param[in] fnKeyValue OT_XMP_HANDLE_KEYVALUE_FN* : func  key value callback
 * @return   0 success
 * @return  err num  failure
 */
TD_S32 SS_XMP_ForeachKeyValue(TD_MW_PTR pXMP, const TD_CHAR *nameSpace, OT_XMP_HANDLE_KEYVALUE_FN fnKeyValue);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __OT_XMP_H__ */
