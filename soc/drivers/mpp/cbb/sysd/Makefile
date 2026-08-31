#*************************************************************************
ifeq ($(PARAM_FILE), )
    PARAM_FILE:=../../../Makefile.param
    include $(PARAM_FILE)
endif

ifeq ($(CBB_PARAM_FILE), )
    CBB_PARAM_FILE:=../Makefile.param
    include $(CBB_PARAM_FILE)
endif
#*************************************************************************
# local header
MKP_CFLAGS += -I$(PWD)/mkp/include
MKP_CFLAGS += -I$(PWD)/arch/include
MKP_CFLAGS += -I$(PWD)/arch/$(OT_ARCH)/include
MKP_CFLAGS += -I$(DRV_ROOT)/$(OT_ARCH)/sysconfig

#*************************************************************************
# all source file in this module
SRCS:=

# src relative path
CBB_SYS_ROOT=./
CBB_SYS_ARCH=arch/$(OT_ARCH)

# Makefile absolute path
include $(CBB_ROOT)/sysd/mkp/src/Makefile
include $(CBB_ROOT)/sysd/$(CBB_SYS_ARCH)/hal/Makefile

INIT_FILE := ./init/$(SPACE_TYPE_PATH)/src/sysd_init.c
INIT_INC  := ./init/$(SPACE_TYPE_PATH)/include/ot_sysd_mod_init.h
MKP_CFLAGS += -I$(PWD)/init/$(SPACE_TYPE_PATH)/include

SRCS_O := $(SRCS)
SRCS += $(INIT_FILE)

#*************************************************************************
# release header
MKP_CFLAGS := $(subst $(COMMON_ROOT)/base/,$(COMMON_ROOT)/based/,$(MKP_CFLAGS))
MKP_CFLAGS := $(subst $(CBB_ROOT)/sys/,$(CBB_ROOT)/sysd/,$(MKP_CFLAGS))

TARGET   := $(KO_PREFIX)_sys
#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE)
