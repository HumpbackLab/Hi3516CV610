#*************************************************************************

ifeq ($(AUDIO_MKP_PARAM_FILE), )
	export AUDIO_MKP_PARAM_FILE:=../Makefile.param
	include $(AUDIO_MKP_PARAM_FILE)
endif

#*************************************************************************
# all source file in this module
SRCS := audio_buf.c
SRCS += ../../arch/$(ARCH_DIR)/hal/aiao_hal.c
SRCS += ../../arch/common/aiao_hal_comm.c
ifeq ($(CONFIG_OT_AUDIO_DMIC_SUPPORT), y)
SRCS += ../../arch/$(ARCH_DIR)/hal/dmic_hal.c
endif

INIT_FILE := ../../init/$(SPACE_TYPE_PATH)/src/aio_init.c
INIT_INC := ../../init/$(SPACE_TYPE_PATH)/include/ot_aio_mod_init.h

MOD_NAME := mod_aio

SRCS_O := $(SRCS)
SRCS += $(INIT_FILE)

#*************************************************************************
TARGET := $(KO_PREFIX)_aio

INC_FILE :=

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE)
