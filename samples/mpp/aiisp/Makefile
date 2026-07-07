include ../Makefile.param

########### SRCS & INC ############
SMP_SRCS := $(wildcard $(PWD)/*.c) $(wildcard $(PWD)/aibnr/*.c) $(wildcard $(PWD)/aidrc/*.c) $(wildcard $(PWD)/ai3dnr/*.c) $(wildcard $(PWD)/common/*.c)
ifeq ($(CONFIG_DRIVER_SPACE_TYPE),user_space)
SMP_SRCS += $(wildcard $(PWD)/common/sdk_init/*.c)
endif

CFLAGS += -I$(PWD)/aibnr/
CFLAGS += -I$(PWD)/aidrc/
CFLAGS += -I$(PWD)/ai3dnr/
CFLAGS += -I$(PWD)/common/

TARGET := sample_aiisp

TARGET_PATH := $(PWD)

# compile linux or LITEOS
include $(PWD)/../$(ARM_ARCH)_$(OSTYPE).mak