
ifeq ($(EXTDRV_PARAM_FILE), )
    EXTDRV_PARAM_FILE:=../Makefile.param
    include $(EXTDRV_PARAM_FILE)
endif
INIT_FILE := ../../init/$(SPACE_TYPE_PATH_USER_SPACE)/src/sample_ist_init.c
INIT_INC := ../../init/$(SPACE_TYPE_PATH_USER_SPACE)/include/ot_sample_ist_mod_init.h
MKP_CFLAGS += -I$(CBB_ROOT)/isp/init/$(SPACE_TYPE_PATH_USER_SPACE)/include
SRCS := sample_ist.c
SRCS += $(INIT_FILE)
MKP_CFLAGS += -I$(ISP_ROOT)/ext_inc
MKP_CFLAGS += -I$(ISP_ROOT)/kernel/mkp/include
MKP_CFLAGS += -I$(ISP_ROOT)/kernel/arch/$(OT_ARCH)/include
MKP_CFLAGS += -I$(ISP_ROOT)/user/firmware/arch/$(OT_ARCH)/include
MKP_CFLAGS += -I$(ISP_ROOT)/user/firmware/include
MKP_CFLAGS += -I$(CBB_ROOT)/init/$(OSTYPE)/include
MKP_CFLAGS += $(COMM_INC)
EXTRA_CFLAGS += $(MKP_CFLAGS)

#*************************************************************************
TARGET := $(KO_PREFIX)_sample_ist
EXTDRV_KO := y

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE_USER_SPACE)
