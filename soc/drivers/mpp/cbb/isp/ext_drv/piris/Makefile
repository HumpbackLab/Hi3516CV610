ifeq ($(EXTDRV_PARAM_FILE), )
    EXTDRV_PARAM_FILE:=../Makefile.param
    include $(EXTDRV_PARAM_FILE)
endif
INIT_FILE := ../../init/$(SPACE_TYPE_PATH_USER_SPACE)/src/piris_init.c
INIT_INC := ../../init/$(SPACE_TYPE_PATH_USER_SPACE)/include/ot_piris_mod_init.h
MKP_CFLAGS += -I$(CBB_ROOT)/isp/init/$(SPACE_TYPE_PATH_USER_SPACE)/include

SRCS = piris.c
SRCS += $(INIT_FILE)
SRCS += $(ARCH_DIR)/piris_hal.c

MKP_CFLAGS += -I$(ISP_ROOT)/ext_inc
MKP_CFLAGS += -I$(ISP_ROOT)/kernel/mkp/include
MKP_CFLAGS += -I$(ISP_ROOT)/kernel/arch/$(OT_ARCH)/include
MKP_CFLAGS += -I$(ISP_ROOT)/user/firmware/arch/$(OT_ARCH)/include
MKP_CFLAGS += -I$(ISP_ROOT)/user/firmware/include
MKP_CFLAGS += -I$(ISP_ROOT)/ext_drv/piris/$(ARCH_DIR)/
MKP_CFLAGS += -I$(DRV_ROOT)/extdrv/$(EXTDRVVER)/piris/arch/$(ARCH_DIR)/
MKP_CFLAGS += -I$(CBB_ROOT)/init/$(OSTYPE)/include
MKP_CFLAGS += $(COMM_INC)
EXTRA_CFLAGS += $(MKP_CFLAGS)

#*************************************************************************
TARGET := $(KO_PREFIX)_piris
EXTDRV_KO := y

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE_USER_SPACE)
