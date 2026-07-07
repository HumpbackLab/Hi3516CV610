
ifeq ($(EXTDRV_PARAM_FILE), )
    EXTDRV_PARAM_FILE:=../Makefile.param
    include $(EXTDRV_PARAM_FILE)
endif

INIT_FILE := ../../init/$(SPACE_TYPE_PATH_USER_SPACE)/src/pwm_init.c
INIT_INC := ../../init/$(SPACE_TYPE_PATH_USER_SPACE)/include/ot_pwm_mod_init.h
MKP_CFLAGS += -I$(CBB_ROOT)/isp/init/$(SPACE_TYPE_PATH_USER_SPACE)/include
SRCS = pwm.c
SRCS += $(INIT_FILE)

MKP_CFLAGS += -I$(ISP_ROOT)/ext_drv/pwm/$(ARCH_DIR)/
MKP_CFLAGS += -I$(DRV_ROOT)/extdrv/$(EXTDRVVER)/pwm/arch/$(ARCH_DIR)/
MKP_CFLAGS += -I$(CBB_ROOT)/init/$(OSTYPE)/include
MKP_CFLAGS += $(COMM_INC)
EXTRA_CFLAGS += $(MKP_CFLAGS)

#*************************************************************************
TARGET := $(KO_PREFIX)_pwm
EXTDRV_KO := y

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE_USER_SPACE)
