include ../Makefile.param


########### SRCS & INC ############
SMP_SRCS := $(wildcard $(PWD)/*.c)

CFLAGS += -I$(REL_INC)
MPI_LIBS += -lss_mpi_otp
MPI_LIBS += -lss_mpi_km
MPI_LIBS += -lss_mpi_cipher

TARGET := sample_cipher

TARGET_PATH := $(PWD)

ifeq ($(CONFIG_LLVM), y)
	CFLAGS += -fsanitize=address
else
	CFLAGS += -fstack-protector-strong
endif

# compile linux or LITEOS
include $(PWD)/../$(ARM_ARCH)_$(OSTYPE).mak
