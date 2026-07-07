include ../Makefile.param
.PHONY: all clean

all:
ifneq ($(CONFIG_USER_SPACE), y)
	make -f Makefile.perf
endif
	make -f Makefile.v4l2

clean:
ifneq ($(CONFIG_USER_SPACE), y)
	make clean -f Makefile.perf
endif
	make clean -f Makefile.v4l2

