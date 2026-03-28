
ifeq ($(EXTDRV_PARAM_FILE), )
    EXTDRV_PARAM_FILE:=../Makefile.param
    include $(EXTDRV_PARAM_FILE)
endif

INIT_FILE := ../../init/$(SPACE_TYPE_PATH_USER_SPACE)/src/sensor_i2c_init.c
INIT_INC := ../../init/$(SPACE_TYPE_PATH_USER_SPACE)/include/ot_sensor_i2c_mod_init.h
MKP_CFLAGS += -I$(CBB_ROOT)/isp/init/$(SPACE_TYPE_PATH_USER_SPACE)/include

SRCS := sensor_i2c.c

SRCS += $(INIT_FILE)

MKP_CFLAGS += -I$(ISP_ROOT)/ext_inc
MKP_CFLAGS += -I$(ISP_ROOT)/ext_drv/sensor_i2c/$(ARCH_DIR)/
MKP_CFLAGS += -I$(ISP_ROOT)/kernel/mkp/include
MKP_CFLAGS += -I$(ISP_ROOT)/kernel/arch/$(OT_ARCH)/include
MKP_CFLAGS += -I$(ISP_ROOT)/user/firmware/arch/$(OT_ARCH)/include
MKP_CFLAGS += -I$(ISP_ROOT)/user/firmware/include

#*************************************************************************
TARGET := $(KO_PREFIX)_sensor_i2c
EXTDRV_KO := y

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE_USER_SPACE)