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

#include "sys_hal.h"

#include "ot_osal.h"
#include "ot_type.h"
#include "ot_board.h"
#include "ot_math.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* end of #ifdef __cplusplus */

void *g_reg_crg_base_addr = NULL;
void *g_reg_sys_base_addr = NULL;
void *g_reg_ddr0_base_addr = NULL;
void *g_reg_misc_base_addr = NULL;
void *g_reg_crg_pll_addr = NULL; /* PLL地址需单独使用iomap，dts分段不包含 */
void *g_reg_vi_anr_misc_va = NULL;
void *g_reg_ca_misc_base_addr = NULL;
void *g_reg_otpc_base_addr = NULL;

td_bool g_sys_reg_by_dts = TD_FALSE; /* 如果使用了DTS, 会在sys_init.c里面赋值为TRUE */
td_phys_addr_t g_otp_base_addr = 0;

static osal_spinlock g_crg_spin_lock = {0};
#define sys_crg_spin_lock(flags) osal_spin_lock_irqsave(&g_crg_spin_lock, &(flags))
#define sys_crg_spin_unlock(flags) osal_spin_unlock_irqrestore(&g_crg_spin_lock, &(flags))

/* io_crg_address仅支持0x11015000之后地址访问,如需访问0x11010000 ~0x11015000需使用io_crg_pll_address */
#define io_crg_address(x) ((td_uintptr_t)g_reg_crg_base_addr + ((x) - (CRG_REGS_ADDR) - (CRG_REGS_ADDR_OFFSET)))
#define io_sys_address(x) ((td_uintptr_t)g_reg_sys_base_addr + ((x) - (SYS_REGS_ADDR)))
#define io_ddr0_address(x) ((td_uintptr_t)g_reg_ddr0_base_addr + ((x) - (DDRC0_REG_ADDR)))
#define io_misc_address(x) ((td_uintptr_t)g_reg_misc_base_addr + ((x) - (MISC_REGS_ADDR)))
#define io_crg_pll_address(x) ((td_uintptr_t)g_reg_crg_pll_addr + ((x) - (CRG_REGS_ADDR)))
#define io_vi_anr_misc_address(x) ((td_uintptr_t)g_reg_vi_anr_misc_va + ((x) - (VI_ANR_MISC_REGS_ADDR)))

#define sys_readl(x)        (*(const volatile unsigned int *)(x))
#define sys_writel(v, x)    (*(volatile unsigned int *)(x) = (v))

#define sys_hal_remap_reg_return(base_addr, reg_base, reg_size, name) \
do { \
    if (sys_hal_remap_reg(&(base_addr), (reg_base), (reg_size)) != TD_SUCCESS) { \
        osal_printk("remap %s reg fail, line: %d.\n", name, __LINE__); \
        sys_hal_exit(); \
        return -1; \
    } \
} while (0)

td_u32 sys_hal_get_profile(td_void)
{
    return 0;
}

td_void sys_set_reg_by_dts(td_bool is_reg_by_dts)
{
    g_sys_reg_by_dts = is_reg_by_dts;
}

td_void sys_set_crg_base_addr(td_void *crg_base_addr)
{
    g_reg_crg_base_addr = crg_base_addr;
}

td_void sys_set_sys_base_addr(td_void *sys_base_addr)
{
    g_reg_sys_base_addr = sys_base_addr;
}

td_void sys_set_ddr0_base_addr(td_void *ddr0_base_addr)
{
    g_reg_ddr0_base_addr = ddr0_base_addr;
}

td_void sys_set_misc_base_addr(td_void *misc_base_addr)
{
    g_reg_misc_base_addr = misc_base_addr;
}

static void ot_reg_set_bit(unsigned long value, unsigned long offset, unsigned long addr)
{
    unsigned long t, mask;
    unsigned long ul_flags;

    sys_crg_spin_lock(ul_flags);
    mask = 1 << offset;
    t = sys_readl((const volatile void *)(td_uintptr_t)addr);
    t &= ~mask;
    t |= (value << offset) & mask;
    sys_writel(t, (volatile void *)(td_uintptr_t)addr);
    sys_crg_spin_unlock(ul_flags);
}

static void ot_reg_write32(unsigned long value, unsigned long mask, unsigned long addr)
{
    unsigned long t;
    unsigned long ul_flags;

    sys_crg_spin_lock(ul_flags);
    t = sys_readl((const volatile void *)(td_uintptr_t)addr);
    t &= ~mask;
    t |= value & mask;
    sys_writel(t, (volatile void *)(td_uintptr_t)addr);
    sys_crg_spin_unlock(ul_flags);
}

static inline void ot_reg_read(unsigned int *pvalue, unsigned long addr)
{
    *pvalue = sys_readl((const volatile void *)(td_uintptr_t)addr);
}

#define SYS_CHIPID_ADDR SYS_PERCTL15_ADDR

void sys_hal_get_sys(td_u8 *read_crg_32)
{
    *read_crg_32 = 24; /* 24M: 时钟固定为24M */
    return;
}

void sys_hal_get_sct(td_u64 *sct)
{
    *sct = sys_hal_get_local_sys_cnt();
}

td_u64 sys_hal_get_local_sys_cnt(td_void)
{
    td_u64 tmp_sys_cnt;
    td_ulong update_reg_addr;
    td_u32 syscnt_reg0, syscnt_reg1;
    td_ulong syscnt_reg_addr;

    update_reg_addr = io_sys_address(SYS_REGS_ADDR + 0x104C);
    ot_reg_write32(0xc3, 0xff, update_reg_addr); /* 写入任意值 */

    syscnt_reg_addr = io_sys_address(SYS_REGS_ADDR + 0x1050);
    ot_reg_read(&syscnt_reg0, syscnt_reg_addr);
    ot_reg_read(&syscnt_reg1, syscnt_reg_addr + 0x4);

    tmp_sys_cnt = syscnt_reg1;
    tmp_sys_cnt <<= 32; /* 32: 左移32 */
    tmp_sys_cnt |= syscnt_reg0;

    return tmp_sys_cnt;
}

td_phys_addr_t sys_hal_get_efuse_addr(td_void)
{
    return g_otp_base_addr;
}

td_phys_addr_t sys_hal_get_sys_base_addr(td_void)
{
    return (td_phys_addr_t)(td_uintptr_t)g_reg_sys_base_addr;
}

td_s32 sys_hal_set_aio_clk_sel(td_u32 clk_sel)
{
    ot_reg_set_bit(clk_sel, 12, io_crg_address(CRG_PERCTL10784_ADDR)); /* 12: AIAO 时钟选择配置 */

    return 0;
}

td_s32 sys_hal_get_aio_clk_sel(td_u32 *clk_sel)
{
    td_u32 value;

    if (clk_sel == TD_NULL) {
        return TD_FAILURE;
    }
    ot_reg_read(&value, io_crg_address(CRG_PERCTL10784_ADDR));
    *clk_sel = (value >> 12) & 0x1; /* 12: offset, 0x1: mask */
    return TD_SUCCESS;
}

td_s32 sys_hal_aio_reset_sel(td_bool reset)
{
    const td_u32 tmp = (reset == TD_TRUE) ? 1 : 0;

    ot_reg_set_bit(tmp, 0, io_crg_address(CRG_PERCTL10784_ADDR));

    return 0;
}

td_s32 sys_hal_aio_clk_en(td_bool clk_en)
{
    const td_u32 tmp = (clk_en == TD_TRUE) ? 1 : 0;

    ot_reg_set_bit(tmp, 4, io_crg_address(CRG_PERCTL10784_ADDR)); /* 4: AIAO PLL时钟门控 */
    ot_reg_set_bit(tmp, 5, io_crg_address(CRG_PERCTL10784_ADDR)); /* 5: AIAO 时钟门控配置 */

    return 0;
}

td_s32 sys_hal_acodec_apb_clk_en(td_bool clk_en)
{
    const td_u32 tmp = (clk_en == TD_TRUE) ? 1 : 0;

    ot_reg_set_bit(tmp, 4, io_crg_address(CRG_PERCTL10912_ADDR)); /* 4: ACOEDC APB 时钟门控 */

    return 0;
}

td_s32 sys_hal_acodec_reset_sel(td_bool reset)
{
    const td_u32 tmp = (reset == TD_TRUE) ? 1 : 0;

    ot_reg_set_bit(tmp, 0, io_crg_address(CRG_PERCTL10912_ADDR));
    ot_reg_set_bit(tmp, 1, io_crg_address(CRG_PERCTL10912_ADDR));

    return 0;
}

#ifdef CONFIG_OT_AUDIO_DMIC_SUPPORT
td_s32 sys_hal_dmic_reset_sel(td_bool reset)
{
    const td_u32 tmp = (reset == TD_TRUE) ? 1 : 0;

    ot_reg_set_bit(tmp, 0, io_crg_address(CRG_PERCTL10785_ADDR));

    return 0;
}

td_s32 sys_hal_dmic_clk_en(td_bool clk_en)
{
    const td_u32 tmp = (clk_en == TD_TRUE) ? 1 : 0;

    ot_reg_set_bit(tmp, 4, io_crg_address(CRG_PERCTL10785_ADDR)); /* 4: AIAO DMIC时钟门控 */

    return 0;
}
#endif

static inline td_s32 sys_hal_remap_reg(td_void **reg_ptr, td_phys_addr_t phys_addr, td_ulong size)
{
    if (*reg_ptr == NULL) {
        *reg_ptr = (void *)osal_ioremap((td_ulong)phys_addr, size);
        if (*reg_ptr == NULL) {
            return TD_FAILURE;
        }
    }

    return TD_SUCCESS;
}

static td_s32 sys_hal_otp_mmap(td_void)
{
    sys_hal_remap_reg_return(g_reg_ca_misc_base_addr, CA_MISC_REG_BASE_ADDR, CA_MISC_REG_SIZE, "ca_misc");
    sys_hal_remap_reg_return(g_reg_otpc_base_addr, OTPC_BASE_ADDR, OTPC_ADDR_SIZE, "otpc");
    return TD_SUCCESS;
}

static td_void sys_hal_otp_umap(td_void)
{
    if (g_reg_ca_misc_base_addr != NULL) {
        osal_iounmap(g_reg_ca_misc_base_addr, CA_MISC_REG_SIZE);
        g_reg_ca_misc_base_addr = NULL;
    }

    if (g_reg_otpc_base_addr != NULL) {
        osal_iounmap(g_reg_otpc_base_addr, OTPC_ADDR_SIZE);
        g_reg_otpc_base_addr = NULL;
    }
}

td_s32 sys_hal_init(td_void)
{
    if (osal_spin_lock_init(&g_crg_spin_lock) < 0) {
        osal_printk("spinlock init fail, line: %d. \n", __LINE__);
        return -1;
    }

    sys_hal_remap_reg_return(g_reg_crg_base_addr, CRG_REGS_ADDR + CRG_REGS_ADDR_OFFSET, CRG_REGS_SIZE, "crg");
    sys_hal_remap_reg_return(g_reg_crg_pll_addr, CRG_REGS_ADDR, CRG_REGS_ADDR_OFFSET, "crg pll");
    sys_hal_remap_reg_return(g_reg_sys_base_addr, SYS_REGS_ADDR, SYS_REGS_SIZE, "sys");
    sys_hal_remap_reg_return(g_reg_ddr0_base_addr, DDRC0_REG_ADDR, DDRC_REGS_SIZE, "ddr0");
    sys_hal_remap_reg_return(g_reg_misc_base_addr, MISC_REGS_ADDR, MISC_REGS_SIZE, "misc");

    sys_hal_remap_reg_return(g_reg_vi_anr_misc_va, VI_ANR_MISC_REGS_ADDR, VI_ANR_MISC_REGS_SIZE, "vi anr misc");

    if (sys_hal_otp_mmap() != TD_SUCCESS) {
        return -1;
    }

    return 0;
}

td_void sys_hal_exit(td_void)
{
    if (g_sys_reg_by_dts == TD_FALSE) {
        if (g_reg_crg_base_addr != NULL) {
            osal_iounmap(g_reg_crg_base_addr, CRG_REGS_SIZE);
            g_reg_crg_base_addr = NULL;
        }
        if (g_reg_sys_base_addr != NULL) {
            osal_iounmap(g_reg_sys_base_addr, SYS_REGS_SIZE);
            g_reg_sys_base_addr = NULL;
        }
        if (g_reg_ddr0_base_addr != NULL) {
            osal_iounmap(g_reg_ddr0_base_addr, DDRC_REGS_SIZE);
            g_reg_ddr0_base_addr = NULL;
        }

        if (g_reg_misc_base_addr != NULL) {
            osal_iounmap(g_reg_misc_base_addr, MISC_REGS_SIZE);
            g_reg_misc_base_addr = NULL;
        }
    }

    if (g_reg_crg_pll_addr != NULL) {
        osal_iounmap((void *)g_reg_crg_pll_addr, CRG_REGS_ADDR_OFFSET);
        g_reg_crg_pll_addr = NULL;
    }

    if (g_reg_vi_anr_misc_va != NULL) {
        osal_iounmap(g_reg_vi_anr_misc_va, VI_ANR_MISC_REGS_SIZE);
        g_reg_vi_anr_misc_va = NULL;
    }

    sys_hal_otp_umap();

    osal_spin_lock_destroy(&g_crg_spin_lock);

    return;
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* end of #ifdef __cplusplus */
