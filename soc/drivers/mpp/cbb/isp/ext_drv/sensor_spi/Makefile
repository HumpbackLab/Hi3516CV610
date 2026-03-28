
ifeq ($(EXTDRV_PARAM_FILE), )
    EXTDRV_PARAM_FILE:=../Makefile.param
    include $(EXTDRV_PARAM_FILE)
endif

NIT_FILE := ../../init/$(SPACE_TYPE_PATH_USER_SPACE)/src/sensor_spi_init.c
INIT_INC := ../../init/$(SPACE_TYPE_PATH_USER_SPACE)/include/ot_sensor_spi_mod_init.h
MKP_CFLAGS += -I$(CBB_ROOT)/isp/init/$(SPACE_TYPE_PATH_USER_SPACE)/include

SRCS := sensor_spi.c
SRCS   += $(INIT_FILE)

MKP_CFLAGS += -I$(ISP_ROOT)/ext_inc
MKP_CFLAGS += -I$(ISP_ROOT)/ext_drv/sensor_spi/$(ARCH_DIR)/
MKP_CFLAGS += -I$(ISP_ROOT)/kernel/mkp/include
MKP_CFLAGS += -I$(ISP_ROOT)/kernel/arch/$(OT_ARCH)/include
MKP_CFLAGS += -I$(ISP_ROOT)/user/firmware/arch/$(OT_ARCH)/include
MKP_CFLAGS += -I$(ISP_ROOT)/user/firmware/include

#*************************************************************************
TARGET := $(KO_PREFIX)_sensor_spi
EXTDRV_KO := y

#*************************************************************************
# compile linux or liteos
include $(MAKE_DRV_FILE_USER_SPACE)
