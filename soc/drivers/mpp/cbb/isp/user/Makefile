#Create by 2016/10/20

#include Makefile.param in mpp
ifeq ($(PARAM_FILE), )
	PARAM_FILE:=../../../../Makefile.param
	include $(PARAM_FILE)
endif


.PHONY:clean all sensor

all: sensor

sensor:
	@cd sensor/$(OT_ARCH) && make
	
clean:
	@cd sensor/$(OT_ARCH) && make clean