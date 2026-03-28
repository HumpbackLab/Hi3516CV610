ifeq ($(PARAM_FILE), )
    PARAM_FILE:=../../../Makefile.param
    include $(PARAM_FILE)
endif

src = $(PWD)
EXTRA_CFLAGS := -I$(src)
EXTRA_CFLAGS += -I$(src)/../include

csrcs = $(wildcard *.c)
OBJS = $(patsubst %.c,%.o,$(csrcs))

LIBS = lib$(KO_PREFIX)_irq.so
LIB_A = lib$(KO_PREFIX)_irq.a

CFLAGS += $(EXTRA_CFLAGS)
CFLAGS += $(MPP_CFLAGS)
CFLAGS += $(LIBS_CFLAGS)

all: $(OBJS) $(LIBS)
	@echo -e "\e[0;32;1m--Compiling $(LIBS)...\e[0;36;1m"
	@echo --CC=$(CC)
	@echo --HIARCH=$(HIARCH), HICHIP=$(HICHIP)
	@echo -e "\e[0m"
	@mkdir -p $(REL_LIB) && cp $(LIBS) $(REL_LIB)
	@mkdir -p $(REL_LIB) && cp $(LIB_A) $(REL_LIB)

$(OBJS): %.o : %.c
	@echo $(CFLAGS)
	@$(CC) $(CFLAGS) -c $< -o $@

$(LIBS): $(OBJS)
	@mkdir -p $(REL_LIB)
	@$(AR) -rsv $(LIB_A) $(OBJS) > /dev/null
	@$(CC) $(LIBS_LD_CFLAGS) -shared -o $(LIBS) $(OBJS)
	@$(RM) $(OBJS)

clean:
	@$(RM) $(OBJS) $(LIBS) $(LIB_A)
