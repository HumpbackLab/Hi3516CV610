# SPDX-License-Identifier: Apache-2.0
PREVIEW_WORK := .build/preview
PREVIEW_STAGE ?= $(abspath ../../output/tidesense_nano/preview)
PREVIEW_KO_DIR := ../../output/mpp/ko
PREVIEW_SDK := $(abspath ../..)
ifneq ($(filter preview,$(MAKECMDGOALS)),)
ifndef TIDESENSE_SDK
$(error Source scripts/nano/env.sh in the TideSense workspace first)
endif
endif
TIDE_CAM_DIR ?= $(TIDESENSE_SDK)/tide_cam
PREVIEW_CAMERA := $(TIDE_CAM_DIR)/src/cv610
PREVIEW_SDK_LIB := $(PREVIEW_SDK)/soc/libs/musl
PREVIEW_MPI := $(addprefix $(PREVIEW_SDK_LIB)/lib,$(addsuffix .a,ss_mpi ss_mpi_sysbind ss_mpi_sysmem))
PREVIEW_LIBS := ot_osal ot_base ot_sys ot_vb ot_pm ot_vca ot_irq ot_vi ot_vpss ot_vgs ot_vpp ot_isp ot_sensor_i2c securec ss_mpi_ive
PREVIEW_MODULES := sys_config ot_osal ot_mmz ot_base ot_user_irq ot_user_proc ot_sys ot_mipi_rx ot_user_irq_mmap
PREVIEW_JPEG_VERSION := 3.1.2
PREVIEW_JPEG_NAME := libjpeg-turbo-$(PREVIEW_JPEG_VERSION)
PREVIEW_JPEG_SHA256 := 8f0012234b464ce50890c490f18194f913a7b1f4e6a03d6644179fa0f867d0cf
PREVIEW_JPEG_URL := https://github.com/libjpeg-turbo/libjpeg-turbo/releases/download/$(PREVIEW_JPEG_VERSION)/$(PREVIEW_JPEG_NAME).tar.gz
PREVIEW_JPEG_SOURCE := $(PREVIEW_WORK)/$(PREVIEW_JPEG_NAME)
PREVIEW_JPEG_BUILD := $(PREVIEW_WORK)/jpeg
PREVIEW_ARCHIVE := $(PREVIEW_WORK)/$(PREVIEW_JPEG_NAME).tar.gz
PREVIEW_CC := $(OSDRV_CROSS)-gcc

.PHONY: preview

$(PREVIEW_ARCHIVE):
	mkdir -p "$(@D)"
	curl --fail --silent --show-error --location --retry 3 --output "$@.tmp" "$(PREVIEW_JPEG_URL)"
	printf '%s  %s\n' "$(PREVIEW_JPEG_SHA256)" "$@.tmp" | sha256sum --check
	mv "$@.tmp" "$@"

$(PREVIEW_JPEG_SOURCE)/CMakeLists.txt: $(PREVIEW_ARCHIVE)
	printf '%s  %s\n' "$(PREVIEW_JPEG_SHA256)" "$<" | sha256sum --check
	tar -xzf "$<" -C "$(PREVIEW_WORK)"
	touch "$@"

$(PREVIEW_JPEG_BUILD)/libjpeg.a: $(PREVIEW_JPEG_SOURCE)/CMakeLists.txt preview.mk
	cmake -S "$(PREVIEW_JPEG_SOURCE)" -B "$(PREVIEW_JPEG_BUILD)" \
	    -DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=arm \
	    -DCMAKE_C_COMPILER="$(PREVIEW_CC)" -DCMAKE_BUILD_TYPE=Release \
	    -DENABLE_SHARED=OFF -DENABLE_STATIC=ON -DWITH_TOOLS=OFF -DWITH_TESTS=OFF \
	    -DWITH_TURBOJPEG=OFF -DWITH_SIMD=ON
	+cmake --build "$(PREVIEW_JPEG_BUILD)" --target jpeg-static

$(PREVIEW_WORK)/tidesense_record: preview/recorder.c $(PREVIEW_CAMERA)/camera.c $(PREVIEW_CAMERA)/camera.h \
    $(PREVIEW_JPEG_BUILD)/libjpeg.a $(PREVIEW_MPI) $(foreach lib,$(PREVIEW_LIBS),$(PREVIEW_SDK_LIB)/lib$(lib).so) preview.mk
	$(PREVIEW_CC) -Os -std=c11 -Wall -Wextra -Werror -isystem "$(PREVIEW_SDK)/soc/include" \
	    -isystem "$(PREVIEW_SDK)/soc/config/gcc" \
	    -isystem "$(PREVIEW_SDK)/examples/mpp/common/sdk_init" \
	    -I"$(PREVIEW_CAMERA)" -I"$(PREVIEW_JPEG_SOURCE)/src" -I"$(PREVIEW_JPEG_BUILD)" \
	    preview/recorder.c $(PREVIEW_CAMERA)/camera.c "$(PREVIEW_JPEG_BUILD)/libjpeg.a" \
	    -L"$(PREVIEW_SDK_LIB)" -Wl,-rpath-link,"$(PREVIEW_SDK_LIB)" \
	    -Wl,-rpath,'$$ORIGIN/../lib/tidesense-nano' -Wl,--start-group \
	    $(PREVIEW_MPI) $(addprefix -l,$(PREVIEW_LIBS)) -Wl,--end-group -lstdc++ -lm -pthread -o "$@"

preview: $(PREVIEW_WORK)/tidesense_record
	test "$(LIB_TYPE)" = musl
	install -d "$(PREVIEW_STAGE)/usr/lib/tidesense-nano/modules" "$(PREVIEW_STAGE)/usr/share/licenses/libjpeg-turbo"
	install -m 0644 $(foreach lib,$(PREVIEW_LIBS),$(PREVIEW_SDK_LIB)/lib$(lib).so) "$(PREVIEW_STAGE)/usr/lib/tidesense-nano/"
	install -m 0644 $(addprefix $(PREVIEW_KO_DIR)/,$(addsuffix .ko,$(PREVIEW_MODULES))) \
	    "$(PREVIEW_STAGE)/usr/lib/tidesense-nano/modules/"
	install -Dm0755 $(PREVIEW_CAMERA)/load-mpp "$(PREVIEW_STAGE)/usr/libexec/tidesense-nano/load-mpp"
	install -Dm0644 $(PREVIEW_CAMERA)/ov9281-1280x800.regs "$(PREVIEW_STAGE)/usr/share/tidesense-nano/ov9281-1280x800.regs"
	install -m 0644 "$(PREVIEW_JPEG_SOURCE)/LICENSE.md" "$(PREVIEW_JPEG_SOURCE)/README.ijg" \
	    "$(PREVIEW_STAGE)/usr/share/licenses/libjpeg-turbo/"
	install -s --strip-program="$(OSDRV_CROSS)-strip" -Dm0755 "$<" "$(PREVIEW_STAGE)/usr/bin/tidesense_record"
