ifeq ($(PARAM_FILE), )
    PARAM_FILE:=../../../Makefile.param
    include $(PARAM_FILE)
endif
TARGET := $(KO_PREFIX)_user_irq
# all source file in this module
SRCS := ot_irq.c irq_init.c

EXTRA_CFLAGS += -I$(PWD)/../include/
EXTRA_CFLAGS += -I$(OSAL_ROOT)/include
EXTRA_CFLAGS += -I./arch/$(HIARCH)
ifeq ($(OSTYPE),liteos)
EXTRA_CFLAGS += $(CFLAGS)
endif

include $(MAKE_DRV_FILE)
