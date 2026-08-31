#*************************************************************************
ifeq ($(PARAM_FILE), )
    PARAM_FILE:=../../Makefile.param
    include $(PARAM_FILE)
endif

CBB_ROOT=$(MPP_PATH)/cbb
ifeq ($(CBB_PARAM_FILE), )
    CBB_PARAM_FILE:=$(CBB_ROOT)/Makefile.param
    include $(CBB_PARAM_FILE)
endif

#*************************************************************************
# local header include
MKP_CFLAGS += -I$(PWD)/mkp/include
MKP_CFLAGS += -I$(PWD)/arch/$(OT_ARCH)/include
MKP_CFLAGS += -I$(PWD)/arch/$(OT_ARCH)/include/$(OT_SUBARCH)
#*************************************************************************
# all source file in this module
SRCS:=

# src relative path
BASE_ROOT=./
BASE_ARCH=./arch/$(OT_ARCH)

# Makefile absolute path
include $(PWD)/mkp/src/Makefile

INIT_FILE := $(BASE_ROOT)/init/$(OT_ARCH)/$(SPACE_TYPE_PATH)/src/base_init.c
INIT_INC  := $(BASE_ROOT)/init/$(OT_ARCH)/$(SPACE_TYPE_PATH)/include/ot_base_mod_init.h
MKP_CFLAGS += -I$(PWD)/init/$(OT_ARCH)/$(SPACE_TYPE_PATH)/include
MKP_CFLAGS += -I$(PWD)/ext_inc

SRCS_O := $(SRCS)
SRCS   += $(INIT_FILE)

MKP_CFLAGS := $(subst $(COMMON_ROOT)/base/,$(COMMON_ROOT)/based/,$(MKP_CFLAGS))
MKP_CFLAGS := $(subst $(CBB_ROOT)/sys/,$(CBB_ROOT)/sysd/,$(MKP_CFLAGS))

#*************************************************************************
TARGET := $(KO_PREFIX)_base

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE)
