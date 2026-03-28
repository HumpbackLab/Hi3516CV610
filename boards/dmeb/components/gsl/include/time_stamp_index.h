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
#ifndef __TIME_STAMP_INDEX__
#define __TIME_STAMP_INDEX__

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

enum {
	/* ------ BOOTROM ------ */
	BOOTROM_START_TIME = 0x0,
	ENTER_SECURE_BOOT_TIME,
	EMMC_INIT_END_TIME,
	USB_TIMEOUT_END_TIME,
	SDIO_TIMEOUT_END_TIME,
	GET_DATA_CHANNEL_TYPE_END_TIME,
	LOAD_SEC_IMAGE_END_TIME,
	HANDLE_ROOT_PUBLIC_KEY_END_TIME,
	HANDLE_GSL_AREA_END_TIME,
	ENTRY_GSL_TIME,
	/* ------ GSL ------ */
	GSL_START_TIME,
	ENTRY_UBOOT_TIME,
};

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __TIME_STAMP_INDEX__ */
