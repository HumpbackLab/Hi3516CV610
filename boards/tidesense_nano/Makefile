SHELL := /bin/bash
REFERENCE_BOARD := ../dmeb
BOARD_DTB := hi3516cv610-tidesense-nano.dtb
export DEBUG ?= 1
export KERNEL_CONFIG_FRAGMENT := $(CURDIR)/kernel.config

.PHONY: all clean rootfs uboot_env prepare_assets

all clean rootfs uboot_env:
	+$(MAKE) -f $(REFERENCE_BOARD)/Makefile SHELL=/bin/bash BOOT_MEDIA=spi DTB_FILE=$(BOARD_DTB) $(patsubst rootfs,rootfs_build,$@)

all rootfs: prepare_sshd
clean uboot_env: prepare_assets

# The vendor recipes write intermediates into these directories. Stage only
# tracked reference inputs so the two board directories keep separate outputs.
prepare_assets:
	set -o pipefail; git -C $(REFERENCE_BOARD) ls-files -z -- components rootfs_scripts tools | \
	    rsync -a --from0 --files-from=- $(REFERENCE_BOARD)/ ./
	sed -i 's/^bootargs=mem=32m /bootargs=mem=64m /' tools/pc/uboot_env/env_text/hi3516cv610/nor_env.txt
	install -m 0755 rootfs_overlay/etc/init.d/S89gyro rootfs_overlay/etc/init.d/S90rndis \
	    rootfs_overlay/etc/init.d/S93sdcard rootfs_scripts/rootfs_base/etc/init.d/

include openssh.mk
include preview.mk
