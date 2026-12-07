DTS_SOURCE_DIR := $(shell pwd)
DTS_INCLUDE_DIR ?= $(DTS_SOURCE_DIR)
OSDRV_DIR := $(shell cd .. && pwd)
DTC := dtc
CHIP ?= hi3516cv610

ifeq ($(OSDRV_DIR)/../../open_source, $(wildcard $(OSDRV_DIR)/../../open_source))
OPEN_SOURCE=$(OSDRV_DIR)/../../open_source

else
$(error Cannot find open_source directory)
endif

LINUX_INCLUDE := $(OPEN_SOURCE)/linux/linux-5.10.y/include

# Determine dtb to compile based on CHIP and BOOT_MEDIA
ifeq ($(CHIP), hi3516cv610)
    ifeq ($(BOOT_MEDIA), spi)
        DTB_SOURCE ?= hi3516cv610-demb-flash.dts
        DTB_TARGET ?= hi3516cv610-demb-flash.dtb
    else ifeq ($(BOOT_MEDIA), spi_nand)
        DTB_SOURCE := hi3516cv610-demb-flash.dts
        DTB_TARGET := hi3516cv610-demb-flash.dtb
    else ifeq ($(BOOT_MEDIA), emmc)
        DTB_SOURCE := hi3516cv610-demb-emmc.dts
        DTB_TARGET := hi3516cv610-demb-emmc.dtb
    else
        DTB_SOURCE := hi3516cv610-demb.dts
        DTB_TARGET := hi3516cv610-demb.dtb
    endif
    DTSI_FILE := hi3516cv610-open.dtsi
    USB_DTSI_FILE := hi3516cv610_family_usb.dtsi
    DEMB_DTS := hi3516cv610-demb.dts
else ifeq ($(CHIP), hi3516cv608)
    ifeq ($(BOOT_MEDIA), spi)
        DTB_SOURCE := hi3516cv608-demb-flash.dts
        DTB_TARGET := hi3516cv608-demb-flash.dtb
    else ifeq ($(BOOT_MEDIA), spi_nand)
        DTB_SOURCE := hi3516cv608-demb-flash.dts
        DTB_TARGET := hi3516cv608-demb-flash.dtb
    else ifeq ($(BOOT_MEDIA), emmc)
        DTB_SOURCE := hi3516cv608-demb-emmc.dts
        DTB_TARGET := hi3516cv608-demb-emmc.dtb
    else
        DTB_SOURCE := hi3516cv608-demb.dts
        DTB_TARGET := hi3516cv608-demb.dtb
    endif
    DTSI_FILE := hi3516cv608-open.dtsi
    USB_DTSI_FILE := hi3516cv608_family_usb.dtsi
    DEMB_DTS := hi3516cv608-demb.dts
else
    $(error Unsupported CHIP: $(CHIP). Use hi3516cv610 or hi3516cv608)
endif

 all: $(DTB_TARGET)

 $(DTB_TARGET): $(DTB_SOURCE) $(addprefix $(DTS_INCLUDE_DIR)/,$(DTSI_FILE) $(USB_DTSI_FILE) $(DEMB_DTS)) $(DTS_EXTRA_DEPS)
	@echo "Building DTB: $(DTB_TARGET) from $(DTB_SOURCE) for CHIP=$(CHIP)..."
	@gcc -E -nostdinc -I$(DTS_SOURCE_DIR) -I$(DTS_INCLUDE_DIR) -I$(LINUX_INCLUDE) -undef -D__DTS__ -x assembler-with-cpp -o $(DTB_SOURCE).tmp $(DTB_SOURCE)
	@$(DTC) -i $(DTS_SOURCE_DIR) -i $(DTS_INCLUDE_DIR) -i $(LINUX_INCLUDE) -O dtb -o $(DTB_TARGET) $(DTB_SOURCE).tmp
	@rm -f $(DTB_SOURCE).tmp

 clean:
	rm -f $(DTB_TARGET)
	rm -f hi3516cv610-demb.dtb hi3516cv610-demb-flash.dtb hi3516cv610-demb-emmc.dtb
	rm -f hi3516cv608-demb.dtb hi3516cv608-demb-flash.dtb hi3516cv608-demb-emmc.dtb
	rm -f *.tmp

 .PHONY: all clean
