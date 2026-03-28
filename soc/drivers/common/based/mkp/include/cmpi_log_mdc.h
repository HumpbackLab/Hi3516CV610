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

#ifndef CMPI_LOG_MDC_H
#define CMPI_LOG_MDC_H

#include "ot_osal.h"
#include "securec.h"
#include "ot_common.h"
#include "ot_debug.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

typedef struct {
    td_u64 phy_addr;
    td_u32 max_len;       /* the max lenght of ring buffer    */
    td_char *addr;        /* the address of ring buffer       */
    td_u32  *read_pos;    /* the read pointer of ring buffer  */
    td_u32  *write_pos;   /* the write pointer of ring buffer */
    td_u32  *butt_pos;    /* leave a blank for circle round   */
    osal_spinlock lock;   /* the lock                         */
    osal_wait block_wait; /* wait for read                    */
} mdc_log_buffer;

typedef struct {
    td_u32 max_len;   /* the max lenght of ring buffer    */
    td_u32 read_pos;  /* the read pointer of ring buffer  */
    td_u32 write_pos; /* the write pointer of ring buffer */
    td_u32 butt_pos;  /* leave a blank for circle round   */
    td_u64 phy_addr;
} mdc_log_addr_info;

typedef struct {
    td_u32 len;
    td_u64 phy_addr;
} mdc_log_addr_ipcm;

typedef enum {
    EVENT_LOG_SYS_INIT = 1,
    EVENT_LOG_SYS_DEINIT,
    EVENT_LOG_UPDATE_READ,
    EVENT_LOG_UPDATE_LEVEL,
    EVENT_LOG_WAKEUP,
    EVENT_LOG_BUTT,
} log_event_type;

typedef struct {
    ot_mod_id mod_id;
    log_event_type event;
    td_void *buf;
    td_s32 len;
} log_event_info;

td_s32 cmpi_log_arm_set_mdc_level_cfg(ot_log_level_cfg *level_cfg);
td_s32 cmpi_log_mdc_init(td_void);
td_s32 cmpi_log_mdc_sys_init(td_void);
td_s32 cmpi_log_alloc_mdc_log_buf(td_u32 log_buf_len);
td_void cmpi_log_free_mdc_log_buf(td_void);
td_s32 mdc_log_write(td_s32 level, ot_mod_id mod_id, const char *fmt, va_list args);
td_s32 cmpi_mdc_log_registerdevice(td_void);
td_void cmpi_mdc_log_unregisterdevice(td_void);
td_s32 cmpi_log_mdc_sys_deinit(td_void);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* MKP_LOG_H */
