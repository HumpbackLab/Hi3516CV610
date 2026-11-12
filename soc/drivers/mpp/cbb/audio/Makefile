ifeq ($(PARAM_FILE), )
    PARAM_FILE:=../../../Makefile.param
    include $(PARAM_FILE)
endif

ifeq ($(CBB_PARAM_FILE), )
    CBB_PARAM_FILE:=../Makefile.param
    include $(CBB_PARAM_FILE)
endif

ifeq ($(AUDIO_PARAM_FILE), )
    AUDIO_PARAM_FILE := $(CBB_ROOT)/audio/Makefile.param
    include $(AUDIO_PARAM_FILE)
endif
    AUDIO_LIB := $(AUDIO_LIBS)
    AUDIO_LIB += $(AUDIO_LIBA)
    AUDIO_LIB += $(VQE_LIB)

ifeq ($(CONFIG_OT_AENC_MP3_SUPPORT),y)
	MP3ENC_OBJ := $(AUDIO_PATH)/mp3enc/obj
endif

ifeq ($(CONFIG_OT_AUDIO_SUPPORT), y)
MAKE_MACO_FILE ?=  $(SDK_PATH)/../build/scripts/mpp/Makefile.maco
include $(MAKE_MACO_FILE)

ifneq ($(MPP_BUILD), y)
MKP_CFLAGS += -I$(PWD)/../../../common/based/arch/$(OT_ARCH)/include/
MKP_CFLAGS += -I$(PWD)/../../../common/based/ext_inc
MKP_CFLAGS += -I$(PWD)/../sysd/mkp/include
MKP_CFLAGS += -I$(PWD)/include/inner
MKP_CFLAGS += -I$(PWD)/init/linux/include
endif

#mpi头文件路径
INC_FILE  += $(wildcard include/*.h)

#aac的头文件
INC_FILE  += $(AUDIO_PATH)/aacenc/include/ot_aacenc.h $(AUDIO_PATH)/aacdec/include/ot_aacdec.h

#mp3的头文件
ifeq ($(CONFIG_OT_AENC_MP3_SUPPORT),y)
INC_FILE  += $(AUDIO_PATH)/mp3enc/include/ot_mp3enc.h
endif
ifeq ($(CONFIG_OT_ADEC_MP3_SUPPORT),y)
INC_FILE  += $(AUDIO_PATH)/mp3dec/include/ot_mp3dec.h
endif

#opus的头文件
ifeq ($(CONFIG_OT_AENC_OPUS_SUPPORT),y)
INC_FILE  += $(AUDIO_PATH)/opus/include/ot_opusenc.h
endif
ifeq ($(CONFIG_OT_ADEC_OPUS_SUPPORT),y)
INC_FILE  += $(AUDIO_PATH)/opus/include/ot_opusdec.h
endif

#重采样接口的头文件
INC_FILE  += $(AUDIO_PATH)/vqe/include/ot_resample.h

#静态注册接口的头文件
ifeq ($(CONFIG_OT_AUDIO_STATIC_REGISTER_SUPPORT), y)
INC_FILE  += $(AUDIO_PATH)/vqe/include/ot_vqe_register.h
endif

ifeq ($(CONFIG_OT_AUDIO_BCD_SUPPORT), y)
INC_FILE  += $(AUDIO_PATH)/vqe/include/ot_audio_bcd.h
endif

ifeq ($(OT_GDB), y)
export AUDIO_DEBUG_MODE = y
else
export AUDIO_DEBUG_MODE = n
endif

.PHONY: all mkp_build audio_bin_build clean mkp_clean audio_bin_clean

all: mkp_build

mkp_build:
	@cd mkp && make

audio_bin_build: vqe_make voice_make aacenc_make aacdec_make mp3enc_make mp3dec_make opus_make
	@$(call maco_cp,$(AUDIO_LIB),$(REL_LIB))
	@mkdir -p $(REL_INC) && $(call maco_cp_file,$(INC_FILE),$(REL_INC))

vqe_make:
	@cd component/source && make vqe_build -j 1

voice_make:
	@cd component/source && make voice_build -j 1

aacenc_make:
	@cd component/source && make aacenc_build

aacdec_make:
	@cd component/source && make aacdec_build

mp3dec_make:
ifeq ($(CONFIG_OT_ADEC_MP3_SUPPORT),y)
	@cd component/source && make mp3dec_build
endif

mp3enc_make:
ifeq ($(CONFIG_OT_AENC_MP3_SUPPORT),y)
	@mkdir -p $(REL_LIB)/../obj/mp3enc
	@cd component/source && make mp3enc_build
	@cp -rf $(MP3ENC_OBJ)/*.o $(REL_LIB)/../obj/mp3enc;
endif

opus_make:
ifneq ($(findstring y, $(CONFIG_OT_AENC_OPUS_SUPPORT) $(CONFIG_OT_ADEC_OPUS_SUPPORT)), )
	@cd component/source && make opus_build
endif

clean: mkp_clean

mkp_clean:
	@cd mkp && make clean

audio_bin_clean: vqe_clean voice_clean aacenc_clean aacdec_clean mp3enc_clean mp3dec_clean opus_clean
	@$(call maco_rm,$(AUDIO_LIB),$(REL_LIB))
	@$(call maco_rm,$(INC_FILE),$(REL_INC))
	-@rm -rf $(REL_LIB)/../obj/mp3enc;
#V8平台的buildmc整改，需要手动删除音频component子模块编译时创建的临时目录
	-@rm -rf $(TEMP_PATH)/mpp/cbb/audio/component;

vqe_clean:
	@cd component/source && make vqe_clr

voice_clean:
	@cd component/source && make voice_clr

aacenc_clean:
	@cd component/source && make aacenc_clr

aacdec_clean:
	@cd component/source && make aacdec_clr

mp3enc_clean:
	@cd component/source && make mp3enc_clr

mp3dec_clean:
	@cd component/source && make mp3dec_clr

opus_clean:
	@cd component/source && make opus_clr

#CONFIG_OT_AUDIO_SUPPORT endif
else
all:
	@echo "audio module not compile"
audio_bin_build:
	@echo "audio bin not compile"
clean:
	@echo "audio module don't need clean"
audio_bin_clean:
	@echo "audio bin don't need clean"
endif
