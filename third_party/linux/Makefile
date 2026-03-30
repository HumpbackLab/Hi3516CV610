BUILD_DIR := $(shell pwd)

TOP_DIR:=$(BUILD_DIR)
MODULE_NAME:=linux

include ../scripts/Makefile.opensource

KERNEL_ORIGIN_VER:=linux-$(linux-version)
KERNEL_VER:=linux-5.10.y
KERNEL_TAR:=$(KERNEL_VER).tgz

OSDRV_DIR ?= ../../bsp
PUB_IMAGE ?=$(CHIP)$(MEDIUM_FLAG)image_$(LIB_TYPE)

ifeq ($(FASTBOOT_ENABLE),1)
ITS_FILE=linux_image_quickstart.its
IMAGE_NAME=Image
else
ITS_FILE=linux_image.its
IMAGE_NAME=zImage
endif

LINUX_KERNEL_ITS=$(OSDRV_DIR)/tools/pc/image_tree_source/$(ITS_FILE)
STR_FIRMWARE_DIR=$(OSDRV_DIR)/components/str_firmware
ifeq ($(CHIP_FAMILY),hi3511cv100)
PCIE_FIRMWARE = $(OSDRV_DIR)/components/res/H10CC_XTXR_XUPSD_APL_API_V0.2.2_SRAM_FINAL_V1.2.3.bin
USB_FIRMWARE = $(OSDRV_DIR)/components/res/H10CC_XTXR_XUPSD_SAS_DP_V0.2.3_SRAM_FINAL_DEFAULT_V1.3.0.bin
PCIE_ADAPT_FIRMWARE = $(OSDRV_DIR)/components/res/H10CCV100_XTXR_FW_XUPS_PWRWEQ_VER_PCIE_1.2.3_ADP_2.0.5.bin
USB_ADAPT_FIRMWARE = $(OSDRV_DIR)/components/res/H10CCV100_XTXR_FW_XUPS_PWRWEQ_VER_USB.bin
endif

ifeq ($(STR_FIRMWARE_DIR), $(wildcard $(STR_FIRMWARE_DIR)))
STR_FIRMWARE=$(STR_FIRMWARE_DIR)/pub/str_firmware.bin
else
STR_FIRMWARE=$(OSDRV_DIR)/components/res/str_firmware.bin
endif

MAKE=make
CHIP ?= hi3519dv500

MKIMAGE_DIR := $(BUILD_DIR)/_mkimage

BOOT_MEDIA ?= emmc
ifeq ($(BOOT_MEDIA), spi)
MEDIUM_FLAG = _
ifeq ($(CHIP), hi3516cv610)
DTB_SUFFIX=-flash
endif
endif
ifeq ($(BOOT_MEDIA), nand)
MEDIUM_FLAG = _nand_
endif
ifeq ($(BOOT_MEDIA), emmc)
MEDIUM_FLAG = _emmc_
DTB_SUFFIX=-emmc
endif
ifeq ($(TEE_ENABLE),1)
	TEE_FLAG=tee_
endif

DTB_NAME=$(CHIP)-demb$(DTB_SUFFIX).dtb

CPU_TYPE ?=
ifeq ($(CHIP), hi3519dv500)
LINUX_SUFFIX := _$(CPU_TYPE)
endif

LIB_TYPE ?=musl
ARCH_TYPE ?= arm64
KERNEL_CFG ?=$(CHIP)$(MEDIUM_FLAG)$(TEE_FLAG)defconfig

ifeq ($(CHIP), hi3511cv100)
SLAVE_BOOT ?= 0
SLAVE_BOOT_ARGS  ?= mem=128m earlycon=pl011,0x11040000 console=ttyAMA0,115200 clk_ignore_unused initcall_debug
INITRD_START     ?= 0x42000040
INITRD_END       ?= 0x43000000
endif

ifeq ($(LIB_TYPE), musl)
export OSDRV_CROSS ?= arm-openeuler-linux-musleabi
else ifeq ($(LIB_TYPE), glibc)
export OSDRV_CROSS ?= arm-openeuler-linux-gnueabi
else
$(warning "---------------------------------------------------------------------")
$(warning "   LIB_TYPE Input Is ERR!!       ")
$(warning "---------------------------------------------------------------------")
$(error )
endif

CROSS := CROSS_COMPILE=$(OSDRV_CROSS)-
ifneq ($(LLVM), )
CROSS =
endif

GREEN = "\e[32;1m"
DONE    = "\033[0m"

all:
	@echo -e $(GREEN)"-------- kernel : $(KERNEL_ORIGIN_VER) "  $(DONE)

ifneq ($(BUILD_DIR)/$(KERNEL_VER), $(wildcard $(BUILD_DIR)/$(KERNEL_VER)))
	pushd $(BUILD_DIR);tar xf $(KERNEL_ORIGIN_VER).tar.gz;popd
	@echo -e $(GREEN)"patching kernel..."  $(DONE)
	pushd $(BUILD_DIR);mv $(KERNEL_ORIGIN_VER) $(KERNEL_VER);popd
	pushd $(BUILD_DIR)/$(KERNEL_VER); patch -p1< ../linux-$(linux-version).patch;popd
endif

	rm -f $(BUILD_DIR)/$(KERNEL_VER)/str_firmware.bin
	$(MAKE) -C $(BUILD_DIR)/$(KERNEL_VER) ARCH=$(ARCH_TYPE) LLVM=$(LLVM) LLVM_IAS=$(LLVM) $(CROSS) distclean
	$(MAKE) -C $(BUILD_DIR)/$(KERNEL_VER) ARCH=$(ARCH_TYPE) LLVM=$(LLVM) LLVM_IAS=$(LLVM) $(CROSS) $(KERNEL_CFG)

ifeq ($(CHIP_FAMILY),hi3516cv610)
ifeq ($(TEE_ENABLE),1)
	$(config_support_tee)
endif
ifeq ($(KOL),1)
	cp $(STR_FIRMWARE) $(BUILD_DIR)/$(KERNEL_VER)
endif
ifeq ($(DEBUG),1)
	$(uart0_status_okay)
else
	$(uart0_status_disabled)
endif
	$(build_arm_kernel)
else ifeq ($(CHIP_FAMILY),hi3511cv100)
ifeq ($(TEE_ENABLE),1)
	$(config_support_tee)
endif
ifeq ($(DEBUG),1)
	$(uart0_status_okay)
else
	$(uart0_status_disabled)
endif
ifeq ($(SLAVE_BOOT),1)
	$(config_support_initrd)
	$(slave_boot_args)
endif
	cp $(PCIE_FIRMWARE) $(BUILD_DIR)/$(KERNEL_VER)/firmware_pcie.bin
	cp $(PCIE_ADAPT_FIRMWARE) $(BUILD_DIR)/$(KERNEL_VER)/firmware_pcie_adapt.bin
	cp $(USB_FIRMWARE) $(BUILD_DIR)/$(KERNEL_VER)/firmware_usb.bin
	cp $(USB_ADAPT_FIRMWARE) $(BUILD_DIR)/$(KERNEL_VER)/firmware_usb_adapt.bin
	$(build_arm_kernel)
else
	$(MAKE) -C $(BUILD_DIR)/$(KERNEL_VER) ARCH=$(ARCH_TYPE) LLVM=$(LLVM) LLVM_IAS=$(LLVM) $(CROSS) uImage;
endif

define build_arm_kernel
	rm $(MKIMAGE_DIR) -rf
	$(MAKE) -C $(BUILD_DIR)/$(KERNEL_VER) ARCH=$(ARCH_TYPE) LLVM=$(LLVM) LLVM_IAS=$(LLVM) $(CROSS) zImage;
	$(MAKE) -C $(BUILD_DIR)/$(KERNEL_VER) ARCH=$(ARCH_TYPE) LLVM=$(LLVM) LLVM_IAS=$(LLVM) $(CROSS) dtbs;
	mkdir $(MKIMAGE_DIR)
	cp $(BUILD_DIR)/$(KERNEL_VER)/arch/$(ARCH_TYPE)/boot/$(IMAGE_NAME) $(MKIMAGE_DIR)/
	cp $(BUILD_DIR)/$(KERNEL_VER)/arch/$(ARCH_TYPE)/boot/dts/$(DTB_NAME) $(MKIMAGE_DIR)/devicetree.dtb
	cp  $(LINUX_KERNEL_ITS) $(MKIMAGE_DIR)/
	pushd $(MKIMAGE_DIR);mkimage -f $(ITS_FILE) uImage; popd
	mv $(MKIMAGE_DIR)/uImage $(OSDRV_DIR)/pub/$(PUB_IMAGE)/
	rm $(MKIMAGE_DIR) -r
endef

define config_support_tee
	pushd $(BUILD_DIR)/$(KERNEL_VER); ./scripts/config --file .config -e CONFIG_TEE -E CONFIG_TEE CONFIG_OPTEE --set-val CONFIG_OPTEE_SHM_NUM_PRIV_PAGES 1 -d CONFIG_SYNC_OPTEE_MEMORY_LAYOUT; popd
endef

define config_support_initrd
	pushd $(BUILD_DIR)/$(KERNEL_VER); ./scripts/config --file .config -e CONFIG_BLK_DEV_INITRD; popd
	$(MAKE) -C $(BUILD_DIR)/$(KERNEL_VER) ARCH=$(ARCH_TYPE) LLVM=$(LLVM) LLVM_IAS=$(LLVM) $(CROSS) olddefconfig
endef

define uart0_status_disabled
	pushd $(BUILD_DIR)/$(KERNEL_VER)/arch/arm/boot/dts;sed -i '/&uart0 {/ {n;s/status = "okay"/status = "disabled"/}' $(CHIP)-demb.dts; popd
endef
define uart0_status_okay
	pushd $(BUILD_DIR)/$(KERNEL_VER)/arch/arm/boot/dts;sed -i '/&uart0 {/ {n;s/status = "disabled"/status = "okay"/}' $(CHIP)-demb.dts; popd
endef

define slave_boot_args
	pushd $(BUILD_DIR)/$(KERNEL_VER)/arch/arm/boot/dts; \
	sed -i \
		-e '/^\s*bootargs\s*=/s#".*"#"$(SLAVE_BOOT_ARGS)"#' \
		-e '/^\s*bootargs\s*=/,/^}/ { /^\s*linux,initrd-start\s*=/d; /^\s*linux,initrd-end\s*=/d }' \
		-e '/^\s*bootargs\s*=/a\    linux,initrd-start = <$(INITRD_START)>;\n    linux,initrd-end = <$(INITRD_END)>;' \
		$(CHIP).dtsi; \
	popd
endef

clean:
	@echo "Cleaning linux kernel..."
	if [ -d "$(BUILD_DIR)/$(KERNEL_VER)" ]; then \
		$(MAKE) -C $(BUILD_DIR)/$(KERNEL_VER) ARCH=$(ARCH_TYPE) LLVM=$(LLVM) LLVM_IAS=$(LLVM) $(CROSS) distclean 2>/dev/null || true; \
	fi
	rm -f $(BUILD_DIR)/$(KERNEL_VER)/str_firmware.bin
	rm -f $(BUILD_DIR)/$(KERNEL_VER)/firmware_pcie.bin
	rm -f $(BUILD_DIR)/$(KERNEL_VER)/firmware_pcie_adapt.bin
	rm -f $(BUILD_DIR)/$(KERNEL_VER)/firmware_usb.bin
	rm -f $(BUILD_DIR)/$(KERNEL_VER)/firmware_usb_adapt.bin
	rm -rf $(MKIMAGE_DIR)
