#*************************************************************************

ifeq ($(AUDIO_MKP_PARAM_FILE), )
	export AUDIO_MKP_PARAM_FILE:=../Makefile.param
	include $(AUDIO_MKP_PARAM_FILE)
endif

#*************************************************************************
# all source file in this module
SRCS := aenc.c\
	../comm/audio_fb.c\
	../comm/audio_codec_pub.c\
	../../arch/common/aenc_drv.c

ifeq ($(CONFIG_OT_PROC_SHOW_SUPPORT), y)
    SRCS += aenc_proc.c
endif

INIT_FILE := ../../init/$(SPACE_TYPE_PATH)/src/aenc_init.c
INIT_INC := ../../init/$(SPACE_TYPE_PATH)/include/ot_aenc_mod_init.h

MOD_NAME := mod_aenc

SRCS_O := $(SRCS)
SRCS += $(INIT_FILE)

#*************************************************************************
TARGET := $(KO_PREFIX)_aenc

INC_FILE :=

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE)
