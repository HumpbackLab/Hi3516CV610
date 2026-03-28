ifeq ($(PARAM_FILE), )
        PARAM_FILE:=../../Makefile.param
        include $(PARAM_FILE)
endif

ifeq ($(CONFIG_OT_PROC_SUPPORT), y)

TARGET := $(KO_PREFIX)_user_proc
MOD_NAME := mod_user_proc

#OT_ARCH
#*************************************************************************
# all source file in this module
SRCS := kernel/ot_proc.c
#*************************************************************************
EXTRA_CFLAGS += -I$(PWD)/include/
EXTRA_CFLAGS += -I$(PWD)/init/include
EXTRA_CFLAGS += -I$(OSAL_ROOT)/include
ifeq ($(OSTYPE),liteos)
EXTRA_CFLAGS += $(CFLAGS)
endif

INIT_FILE := init/src/user_proc_init.c
INIT_INC  := init/include/ot_user_proc_mod_init.h

SRCS_O := $(SRCS)
SRCS   += $(INIT_FILE)

include $(MAKE_DRV_FILE)
else
all:
	@echo "proc module don't need compile"
clean:
	@echo "proc module don't need clean"
endif
