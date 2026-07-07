#*************************************************************************

ifeq ($(AUDIO_MKP_PARAM_FILE), )
	export AUDIO_MKP_PARAM_FILE:=../../Makefile.param
	include $(AUDIO_MKP_PARAM_FILE)
endif

#*************************************************************************
# all source file in this module
SRCS := acodec.c

ifeq ($(CONFIG_OT_PROC_SHOW_SUPPORT), y)
    SRCS += acodec_proc.c
endif

INIT_FILE := ../../../init/$(OSTYPE)/src/acodec_init.c
INIT_INC := ../../../init/$(SPACE_TYPE_PATH)/include/ot_acodec_mod_init.h

MOD_NAME := mod_acodec

SRCS_O := $(SRCS)
SRCS += $(INIT_FILE)

#*************************************************************************
TARGET := $(KO_PREFIX)_acodec

INC_FILE := ./ot_acodec.h

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE)
