include $(PWD)/../Makefile.param

CFLAGS += -I$(PWD)/include
CFLAGS += -O3

SMP_SRCS := $(wildcard ./*.c)
SMP_SRCS += $(wildcard ./sample_svp_npu/*.c)
SMP_SRCS += $(wildcard $(PWD)/../../common/*.c)
SMP_SRCS += $(wildcard $(PWD)/../../common/svp/*.c)
ifeq ($(CONFIG_DRIVER_SPACE_TYPE),user_space)
CFLAGS += -I$(PWD)/../../common/sdk_init/
SMP_SRCS += $(wildcard $(PWD)/../../common/sdk_init/*.c)
endif
TARGET := sample_svp_npu_main
TARGET_PATH := $(PWD)

# compile linux or LITEOS
include $(PWD)/../../$(ARM_ARCH)_$(OSTYPE).mak
