ifeq ($(PARAM_FILE), )
	PARAM_FILE:=../Makefile.param
	include $(PARAM_FILE)
endif

target_list=$(shell ls -d */ | sed "s;/;;g")

target = $(filter-out init, $(target_list))
target_clean=$(addsuffix _clean,$(target))

.PHONY: all clean $(target) $(target_clean)

all: $(target)
clean: $(target_clean)

$(target):
	@cd $@ && make

$(target_clean):
	@cd $(patsubst %_clean, %, $@) && make clean
