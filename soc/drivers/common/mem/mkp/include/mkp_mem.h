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

#ifndef MKP_MEM_H
#define MKP_MEM_H

#include "ot_common.h"
#include "ot_debug.h"

#define mem_emerg_trace(fmt, ...)   \
    OT_EMERG_TRACE(OT_ID_MEM, "[Func]:%s [Line]:%d [Info]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

#define mem_alert_trace(fmt, ...)   \
    OT_ALERT_TRACE(OT_ID_MEM, "[Func]:%s [Line]:%d [Info]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

#define mem_crit_trace(fmt, ...)    \
    OT_CRIT_TRACE(OT_ID_MEM, "[Func]:%s [Line]:%d [Info]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

#define mem_err_trace(fmt, ...)     \
    OT_ERR_TRACE(OT_ID_MEM, "[Func]:%s [Line]:%d [Info]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

#define mem_warn_trace(fmt, ...)    \
    OT_WARN_TRACE(OT_ID_MEM, "[Func]:%s [Line]:%d [Info]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

#define mem_notice_trace(fmt, ...)  \
    OT_NOTICE_TRACE(OT_ID_MEM, "[Func]:%s [Line]:%d [Info]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

#define mem_info_trace(fmt, ...)    \
    OT_INFO_TRACE(OT_ID_MEM, "[Func]:%s [Line]:%d [Info]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

#define mem_debug_trace(fmt, ...)   \
    OT_DEBUG_TRACE(OT_ID_MEM, "[Func]:%s [Line]:%d [Info]:" fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

#endif /* MKP_MEM_H */
