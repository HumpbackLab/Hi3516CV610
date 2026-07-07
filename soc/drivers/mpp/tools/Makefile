ifeq ($(PARAM_FILE), )
     PARAM_FILE := ../../Makefile.param
     include $(PARAM_FILE)
endif

LIBS += -L$(REL_LIB)

ifeq ($(CONFIG_OT_GDC_FISHEYE_SUPPORT), y)
     LIBS += -lss_mpi_fisheye_calibrate
     SRC += fisheye_calibration.c
endif

ifeq ($(CONFIG_OT_AVS_SUPPORT), y)
     SRC += avs_chn_dump.c avs_src_dump.c
endif

ifeq ($(CONFIG_OT_VI_ALL_SUPPORT), y)
     SRC += vi_pipe_dump.c vi_chn_dump.c
else ifeq ($(CONFIG_OT_VI_XVR_SUPPORT), y)
     SRC += vi_dump.c
endif

ifeq ($(CONFIG_OT_AUDIO_SUPPORT), y)
    SRC += ai_dump.c ao_dump.c
	LIBS += -lss_mpi_audio
	LIBS += -lvoice_engine
	LIBS += -lupvqe
	LIBS += -ldnvqe
endif

ifeq ($(CONFIG_OT_MCF_SUPPORT), y)
	SRC += mcf_chn_dump.c mcf_grp_dump.c
	LIBS += -lss_mpi_mcf
endif

ifeq ($(CONFIG_OT_AIISP_SUPPORT), y)
	SRC += aiisp_dump.c
	CFLAGS += -I$(SDK_PATH)/source/mpp/cbb/vb/include/inner
ifeq ($(CONFIG_OT_AIBNR_SUPPORT), y)
	CFLAGS += -DOT_AIBNR_SUPPORT
	LIBS += -lss_mpi_aibnr
endif
ifeq ($(CONFIG_OT_AI3DNR_SUPPORT), y)
	CFLAGS += -DOT_AI3DNR_SUPPORT
	LIBS += -lss_mpi_ai3dnr
endif
ifeq ($(CONFIG_OT_SVP_SUPPORT), y)
	LIBS += -lsvp_acl
	LIBS += -lss_mpi_km
	LIBS += -lprotobuf-c
endif
endif

ifeq ($(CONFIG_OT_DIS_SUPPORT), y)
	SRC += dis_dump.c dis_send.c
	LIBS += -lss_mpi_motionfusion
endif

ifeq ($(CONFIG_OT_VPSS_SUPPORT), y)
	SRC += vpss_src_dump.c vpss_chn_dump.c
ifeq ($(CONFIG_OT_XVR_SUPPORT), y)
	SRC += vpss_attr.c
endif
endif

ifeq ($(CONFIG_OT_VO_SUPPORT), y)
	SRC += vo_chn_dump.c vo_config.c vo_screen_dump.c
endif

ifeq ($(CONFIG_MIPI_TX), y)
	SRC += mipitx_read.c mipitx_write.c
endif

ifeq ($(CONFIG_OT_SVP_DPU_MATCH), y)
	SRC += dpu_match_dump.c
	LIBS += -lss_mpi_dpu_match
endif

ifeq ($(CONFIG_OT_UVC_HOST_SUPPORT), y)
	SRC += uvc_host_chn_dump.c
	LIBS += -lss_mpi_uvc_host
endif

ifeq ($(CONFIG_OT_PCIV_SUPPORT), y)
	SRC += pciv_dump.c
	LIBS += -lss_mpi_pciv
endif

OBJ := $(SRC:%.c=%.o)

INC_FLAGS := -I$(REL_INC)
INC_FLAGS += -I$(REL_INC)
CFLAGS += -Wall -g $(INC_FLAGS)
CFLAGS += $(LIBS_CFLAGS)
CFLAGS += $(LIBS_EXEC_CFLAGS)

LIBS += -lss_mpi
LIBS += -lss_mpi_sysbind
LIBS += -lss_mpi_sysmem
LIBS += -lsecurec

ifeq ($(CONFIG_OT_ISP_SUPPORT), y)
LIBS += -lss_mpi_ae
LIBS += -lss_mpi_isp
LIBS += -lot_mpi_isp
LIBS += -lss_mpi_awb
LIBS += -ldehaze
LIBS += -lextend_stats
LIBS += -ldrc
LIBS += -lldci
LIBS += -lbnr
LIBS += -lcalcflicker
LIBS += -lir_auto
LIBS += -lacs
ifeq ($(CONFIG_OT_ISP_DUMP_DEBUG_SUPPORT), y)
LIBS += -ldump_dbg
endif
endif

ifeq ($(CONFIG_DRIVER_SPACE_TYPE),user_space)
LIBS += -lot_osal
LIBS += -lot_irq
LIBS += -lot_sys
LIBS += -lot_base
endif

LIBS += $(LIBS_LD_CFLAGS)
CFLAGS += $(LIBS_CFLAGS)
ifneq ($(CONFIG_LLVM), y)
CFLAGS += -lpthread -ldl -lstdc++ -lm
endif

include $(PWD)/Make.$(OSTYPE)
