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

#ifndef SYS_HAL_H
#define SYS_HAL_H

#include "ot_type.h"
#include "ot_common.h"
#include "ot_common_sys.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* end of #ifdef __cplusplus */

#define VI_INPUT_MODE_BIT  16

#define VI_RESET_BIT       0
#define VI_PPC_CLK_BIT     4
#define VI_AXI_CLK_BIT     5
#define VI_APB_CLK_BIT     6
#define VI_PORT_CLK_BIT    4
#define VI_CMOS_CLK_BIT    4
#define VI_CMOS_DOUBLE_BIT 12
#define VI_CLK_OFFSET      0x20

#define VI_DLL0_STATUS            0x700
#define VI_DLL0_READY_AND_LOCK    0x300
#define VI_DLL0_CKEN              0
#define VI_DLL0_SRST              1
#define VI_DLL0_MODE              16
#define VI_DLL0_BYPASS            17
#define VI_DLL0_STOP              18
#define VI_DLL0_SLAVE_EN          19
#define VI_DLL0_CKSEL             20

#define VPSS_GET_RST_STATUS_TIMES 10
#define VGS_GET_RST_STATUS_TIMES 10

typedef enum {
    SYS_DRVFUNCID_DDRRST,
    SYS_DRVFUNCID_VIURST,
    SYS_DRVFUNCID_VOURST,
    SYS_DRVFUNCID_BUTT,
} sys_drvfuncid;

/* OTP Register Base Addr. */
#define SEC_SUBSYS_BASE_ADDR    0x10100000

#define CA_MISC_REG_BASE_ADDR   (SEC_SUBSYS_BASE_ADDR + 0xE8000)
#define CA_MISC_REG_SIZE        (0x1000)

#define OTPC_BASE_ADDR          (SEC_SUBSYS_BASE_ADDR + 0xE0000)
#define OTPC_ADDR_SIZE          (0x2000)

/* OTP shadow */
#define OTP_READ_DELAY_TIME_IN_US  1
#define OTP_WRITE_DELAY_TIME_IN_US 1
#define OTP_NON_SPECIAL_VAL        0xA5C36987
#define OTP_TIMEOUT                1000000
#define OTP_RW_CTRL         (0x1000)
#define OTP_ADDR            (0x1004)
#define OTP_WDATA           (0x1008)
#define OTP_RDATA           (0x100C)
#define OTP_STATUS          (0x1010)
#define OTP_UPDATE          (0x1014)
#define OTP_LOCK            (0x1038)
#define OTP_LOCK_STATUS     (0x103C)
#define OTP_AUTO_SB_CTRL    (0x1050)

#define OTP_LOCK_UNLOCK     0x0
#define OTP_LOCK_TIMEOUT    1000000
#define OTP_WR_SEL_OTP_RD   0x1
#define OTP_TEST_MODE_NORMAL        0x0

#define OTP_LOCK_CMD                1
#define OTP_UNLOCK_CMD              0
#define OTP_LOCK_TYPE_LOCK          0
#define OTP_LOCK_TYPE_UNLOCK        1

#define OTP_START_BUSY 0x1
#define OTP_START_IDLE 0x0

#define OTP_CHECK_PASS 0x0
#define OTP_CHECK_FAIL 0x1

#define CPU_ID_STAT                 0x0018

typedef union {
    struct {
        td_u32 otp_lock                : 1;  // [0]
        td_u32 otp_lock_type           : 1;  // [1] 1'b0: lock command; 1'b1: unlock command.
        td_u32 reserved                : 30; // [31:2]
    } bits;
    td_u32 u32;
} otp_lock;

typedef union {
    struct {
        td_u32 start                   : 1;  // [0]
        td_u32 wr_sel                  : 3;  // [3:1]
        td_u32 test_mode               : 3;  // [4:6]
        td_u32 reserved                : 25; // [31:7]
    } bits;
    td_u32 u32;
} otp_rw_ctrl_u;

typedef union {
    struct {
        td_u32 init_rdy                : 1;  // [0]
        td_u32 check_fail              : 1;  // [1] 1'b0: pass; 1'b1: fail.
        td_u32 check_alarm             : 1;  // [2]
        td_u32 reserved                : 29; // [31:3]
    } bits;
    td_u32 u32;
} otp_status;

td_u32 sys_hal_get_profile(td_void);
td_u64 sys_hal_get_local_sys_cnt(td_void);

td_s32 sys_hal_init(td_void);
td_void sys_hal_exit(td_void);

td_s32 sys_hal_set_aio_clk_sel(td_u32 clk_sel);
td_s32 sys_hal_get_aio_clk_sel(td_u32 *clk_sel);
td_s32 sys_hal_aio_reset_sel(td_bool reset);
td_s32 sys_hal_aio_clk_en(td_bool clk_en);
td_s32 sys_hal_acodec_apb_clk_en(td_bool clk_en);
td_s32 sys_hal_acodec_reset_sel(td_bool reset);
td_s32 sys_hal_dmic_reset_sel(td_bool reset);
td_s32 sys_hal_dmic_clk_en(td_bool clk_en);

td_phys_addr_t sys_hal_get_efuse_addr(td_void);
td_phys_addr_t sys_hal_get_sys_base_addr(td_void);

void sys_hal_get_sys(td_u8 *read_crg_32);
void sys_hal_get_sct(td_u64 *sct);

td_void sys_hal_get_unique_id(ot_unique_id *unique_id);
void sys_hal_get_otp_user_lockable(td_u32 *tee_enable);
td_s32 sys_hal_otp_read_word(const td_u32 addr, td_u32 *data);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* end of #ifdef __cplusplus */

#endif /* end of #ifndef SYS_HAL_H */
