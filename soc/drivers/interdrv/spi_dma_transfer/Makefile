
ifeq ($(PARAM_FILE), )
    PARAM_FILE:=../../Makefile.param
    include $(PARAM_FILE)
endif

TARGET := $(KO_PREFIX)_spi_dma_transfer
#*************************************************************************
# all source file in this module
SRCS := transfer_dev.c \
        transfer_data.c \
        hal_spi.c \
        hal_dma.c
#*************************************************************************
ifeq ($(MPP_BUILD), y)
EXTRA_CFLAGS += -I$(SYS_ROOT)/ext_inc/
EXTRA_CFLAGS += -I$(BASE_ROOT)/ext_inc/
else
EXTRA_CFLAGS += -I$(EXP_INC)
endif
EXTRA_CFLAGS += -I./

include $(MAKE_DRV_FILE)
