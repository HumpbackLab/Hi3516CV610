#*************************************************************************

ifeq ($(AUDIO_MKP_PARAM_FILE), )
	export AUDIO_MKP_PARAM_FILE:=../Makefile.param
	include $(AUDIO_MKP_PARAM_FILE)
endif

#*************************************************************************
# all source file in this module
SRCS := adec.c \
	../comm/audio_codec_pub.c

ifeq ($(CONFIG_OT_PROC_SHOW_SUPPORT), y)
    SRCS += adec_proc.c
endif

INIT_FILE := ../../init/$(SPACE_TYPE_PATH)/src/adec_init.c
INIT_INC := ../../init/$(SPACE_TYPE_PATH)/include/ot_adec_mod_init.h

MOD_NAME := mod_adec

SRCS_O := $(SRCS)
SRCS += $(INIT_FILE)

#*************************************************************************
TARGET := $(KO_PREFIX)_adec

INC_FILE :=

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE)
