#*******************************************************************************
#The rule of make Linux kernel module
#*******************************************************************************
ifeq ($(PARAM_FILE), )
    PARAM_FILE:=./Makefile.param
    include $(PARAM_FILE)
endif

ifeq ($(wildcard $(KERNEL_ROOT)/Makefile),)
$(error The $(KERNEL_ROOT) is not exist! Please compile it first.)
endif

INIT_ROOT = $(SOURCE_PATH)/init

EXTRA_CFLAGS += $(MPP_CFLAGS)
EXTRA_CFLAGS += $(DRV_CFLAGS)
EXTRA_CFLAGS += -I$(INIT_ROOT)/include
EXTRA_CFLAGS += -I$(OSAL_ROOT)/include
EXTRA_CFLAGS += -I$(COMMON_ROOT)/mem/include
EXTRA_CFLAGS += -I$(SYS_ROOT)/include

prepare = platform osal mem based interdrv irq proc
prepare_clean=$(addsuffix _clean,$(prepare))

cbb_target = sysd isp
cbb_clean=$(addsuffix _clean,$(cbb_target))

.PHONY: all clean $(prepare) $(prepare_clean) $(cbb_target) $(cbb_clean)

all: $(prepare) $(cbb_target)
clean: $(prepare_clean) $(cbb_clean)

platform:
	@echo $(target)
	@cd $(SECUREC_ROOT) && make KBUILD_EXTRA_SYMBOLS=
platform_clean:
	@cd $(SECUREC_ROOT) && make clean

osal: platform
	@cd $(OSAL_ROOT)/src/$(OSTYPE)/kernel && make KBUILD_EXTRA_SYMBOLS=
osal_clean:
	@cd $(OSAL_ROOT)/src/$(OSTYPE)/kernel && make clean

mem: osal
	@cd $(SDK_PATH)/drivers/common/mem && make KBUILD_EXTRA_SYMBOLS=$(OSAL_SYMBOLS)
mem_clean:
	@cd $(SDK_PATH)/drivers/common/mem && make clean

based: mem
	@cd $(SDK_PATH)/drivers/common/based && make KBUILD_EXTRA_SYMBOLS=$(OSAL_SYMBOLS)
based_clean:
	@cd $(SDK_PATH)/drivers/common/based && make clean

interdrv: based
	@cd $(SDK_PATH)/drivers/interdrv && make KBUILD_EXTRA_SYMBOLS="$(BASE_SYMBOLS)"
interdrv_clean:
	@cd $(SDK_PATH)/drivers/interdrv && make clean

irq: osal
	@cd $(SDK_PATH)/drivers/common/irq && make KBUILD_EXTRA_SYMBOLS=$(OSAL_SYMBOLS)
irq_clean:
	@cd $(SDK_PATH)/drivers/common/irq && make clean

proc: osal
	@cd $(SDK_PATH)/drivers/common/proc && make KBUILD_EXTRA_SYMBOLS=$(OSAL_SYMBOLS)
proc_clean:
	@cd $(SDK_PATH)/drivers/common/proc && make clean

sysd:
	@cd $(SDK_PATH)/drivers/mpp/cbb/sysd && make KBUILD_EXTRA_SYMBOLS="$(BASE_SYMBOLS)"
sysd_clean:
	@cd $(SDK_PATH)/drivers/mpp/cbb/sysd && make clean

isp:
	@cd $(SDK_PATH)/drivers/mpp/cbb/isp && make KBUILD_EXTRA_SYMBOLS="$(BASE_SYMBOLS)"
isp_clean:
	@cd $(SDK_PATH)/drivers/mpp/cbb/isp && make clean
