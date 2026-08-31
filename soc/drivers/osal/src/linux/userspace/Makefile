ifeq ($(PARAM_FILE), )
    PARAM_FILE:=../../../../Makefile.param
    include $(PARAM_FILE)
endif

ifeq ($(CONFIG_OT_PROC_SUPPORT), y)
src = $(PWD)
EXTRA_CFLAGS := -I$(src)
EXTRA_CFLAGS += -I$(src)/../../../include/
EXTRA_CFLAGS += -Wno-format-nonliteral

ifneq ($(CONFIG_DRIVER_SPACE_TYPE),user_space)
csrcs_omit := osal_platform.c osal_interrupt.c osal_uds_client.c osal_uds_server.c
endif
csrcs = $(wildcard *.c)
ifneq ($(CONFIG_DRIVER_SPACE_TYPE),user_space)
csrcs := $(filter-out $(csrcs_omit), $(csrcs))
endif
OBJS = $(patsubst %.c,%.o,$(csrcs))

LIB_A = $(REL_LIB)/lib$(KO_PREFIX)_osal.a
LIB_S = $(REL_LIB)/lib$(KO_PREFIX)_osal.so

CFLAGS += $(EXTRA_CFLAGS) -fPIC
CFLAGS += $(MPP_CFLAGS)
CFLAGS += $(LIBS_CFLAGS)

ifeq ($(CONFIG_DRIVER_SPACE_TYPE),user_space)
CFLAGS += -D_GNU_SOURCE
ifeq ($(CONFIG_OSAL_UDS_TEST),y)
CFLAGS += -DOSAL_UDS_TEST
endif
endif

.PHONY: all osal_userspace clean

all: $(OBJS) osal_userspace
	@echo -e "\e[0;32;1m--Compiling $(lib$(KO_PREFIX)_osal)...\e[0;36;1m"
	@echo --CC=$(CC)
	@echo --OT_ARCH=$(OT_ARCH), OT_CHIP=$(OT_CHIP)
	@echo -e "\e[0m"
	@mkdir -p $(REL_INC) && cp -r $(src)/../../../include/* $(REL_INC)

$(OBJS): %.o : %.c
	@echo $(CFLAGS)
	@$(CC) $(CFLAGS) -c $< -o $@

osal_userspace: $(OBJS)
	@mkdir -p $(REL_LIB)
	@$(AR) -rsv $(LIB_A) $(OBJS) > /dev/null
	@$(CC) $(LIBS_LD_CFLAGS) -shared -o $(LIB_S) $(OBJS)
	@$(RM) $(OBJS)

clean:
	@echo "$(RM) $(OBJS) $(LIB_A) $(LIB_S)"

else
all:
	@echo "osal userspace not compile"
clean:
	@echo "osal userspace don't need clean"
endif
