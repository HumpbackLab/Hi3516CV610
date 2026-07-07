#*************************************************************************

ifeq ($(AUDIO_MKP_PARAM_FILE), )
	export AUDIO_MKP_PARAM_FILE:=../Makefile.param
	include $(AUDIO_MKP_PARAM_FILE)
endif

#*************************************************************************
# all source file in this module
SRCS := ai.c\
	ai_trans.c\
	../comm/audio_fb.c\
	../comm/aio_pub.c\
	../../arch/common/ai_drv.c

ifeq ($(CONFIG_OT_PROC_SHOW_SUPPORT), y)
    SRCS += ai_proc.c
    SRCS += ../../arch/common/ai_drv_proc.c
endif

INIT_FILE := ../../init/$(SPACE_TYPE_PATH)/src/ai_init.c
INIT_INC := ../../init/$(SPACE_TYPE_PATH)/include/ot_ai_mod_init.h

MOD_NAME := mod_ai

SRCS_O := $(SRCS)
SRCS += $(INIT_FILE)

#*************************************************************************
TARGET := $(KO_PREFIX)_ai

INC_FILE :=

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE)
