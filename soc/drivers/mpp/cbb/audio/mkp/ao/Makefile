#*************************************************************************

ifeq ($(AUDIO_MKP_PARAM_FILE), )
	export AUDIO_MKP_PARAM_FILE:=../Makefile.param
	include $(AUDIO_MKP_PARAM_FILE)
endif

#*************************************************************************
# all source file in this module
SRCS := ao.c\
	ao_trans.c\
	../comm/aio_pub.c\
	../../arch/common/ao_drv.c

ifeq ($(CONFIG_OT_PROC_SHOW_SUPPORT), y)
    SRCS += ao_proc.c
    SRCS += ../../arch/common/ao_drv_proc.c
endif

INIT_FILE := ../../init/$(SPACE_TYPE_PATH)/src/ao_init.c
INIT_INC := ../../init/$(SPACE_TYPE_PATH)/include/ot_ao_mod_init.h

MOD_NAME := mod_ao

SRCS_O := $(SRCS)
SRCS += $(INIT_FILE)

#*************************************************************************
TARGET := $(KO_PREFIX)_ao

INC_FILE :=

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE)
