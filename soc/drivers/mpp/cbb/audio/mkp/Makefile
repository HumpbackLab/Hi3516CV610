#include Makefile.param in source
ifeq ($(PARAM_FILE), )
	PARAM_FILE:=../../../../Makefile.param
	include $(PARAM_FILE)
endif


.PHONY:clean all aio acodec coupler alsa

all: aio acodec coupler alsa

coupler:
	@cd ai && make
	@cd aenc && make
	@cd ao && make
	@cd adec && make
aio:
	@cd aio && make

ifeq ($(CONFIG_OT_ACODEC_SUPPORT), y)
acodec:
	@cd acodec/$(CONFIG_OT_ACODEC_VERSION) && make
else
acodec:
endif

ifeq ($(CONFIG_OT_AUDIO_ALSA_SUPPORT), y)
alsa:
	@cd alsa/i2s && make
	@cd alsa/dma && make
#	@cd alsa/codec && make
#	@cd alsa/card && make
else
alsa:
endif

clean:
	@cd aio && make clean
	@cd ai && make clean
	@cd ao && make clean
	@cd aenc && make clean
	@cd adec && make clean
ifeq ($(CONFIG_OT_ACODEC_SUPPORT), y)
	@cd acodec/$(CONFIG_OT_ACODEC_VERSION) && make clean
endif
ifeq ($(CONFIG_OT_AUDIO_ALSA_SUPPORT), y)
	@cd alsa/i2s && make clean
	@cd alsa/dma && make clean
#	@cd alsa/codec && make clean
#	@cd alsa/card && make clean
endif
