ifeq ($(PARAM_FILE), )
        PARAM_FILE:=../../Makefile.param
        include $(PARAM_FILE)
endif
ifeq ($(CONFIG_OT_IRQ_SUPPORT), y)
local_dir := kernel
local_dir += user
local_dir += mmapdev

.PHONY: all clean $(local_dir) $(clean_dir)

all: $(local_dir)

$(local_dir):
	cd $@; make || exit1;

clean_dir:= $(foreach dir, $(local_dir), $(patsubst %, %_clean, $(dir)))

clean: $(clean_dir)

$(clean_dir):
	@cd $(patsubst %_clean, %, $@) ; make clean;
#user_space endif
else
all:
	@echo "irq module not compile"
clean:
	@echo "irq module don't need clean"
endif
