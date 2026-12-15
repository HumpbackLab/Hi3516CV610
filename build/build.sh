#!/bin/bash
# Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#
# Hi3516CV610 SDK Build Script
#
# Usage:
#   ./build.sh <board> <command> [options]
#
# Commands:
#   boot       编译 uboot/kernel/文件系统
#   sample     编译 sample
#   ko         编译 ko (MPP 驱动)
#   preview    编译并打包 TideSense Nano 单目预览程序
#   all        全量编译 (boot + sample + ko)
#   clean      清理编译产物
#
# Options:
#   debug      启用 debug 模式 (TideSense Nano 默认)
#   release    启用 release 模式
#   pack       全量编译时将 sample/ko/lib 打包到文件系统镜像中
#
# Examples:
#   ./build.sh dmeb boot              # 编译 uboot/kernel/文件系统
#   ./build.sh dmeb sample            # 编译 sample
#   ./build.sh dmeb ko                # 编译 ko
#   ./build.sh dmeb all               # 全量编译 (不打包到文件系统)
#   ./build.sh dmeb all pack          # 全量编译并打包到文件系统
#   ./build.sh dmeb all debug pack    # 全量编译 (debug) 并打包到文件系统
#   ./build.sh dmeb clean             # 清理全部编译产物
#

set -e

# Project root (parent of build/)
PROJECT_ROOT="$(cd "$(dirname "$0")/.."; pwd)"

# Default parameters
LIB_TYPE=musl
CHIP=hi3516cv610

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
NC='\033[0m'

usage() {
    echo "Usage: $0 <board> <command> [options]"
    echo ""
    echo "Commands:"
    echo "  boot       编译 uboot/kernel/文件系统"
    echo "  sample     编译 sample"
    echo "  ko         编译 ko (MPP 驱动)"
    echo "  preview    编译并打包 TideSense Nano 单目预览程序"
    echo "  all        全量编译 (boot + sample + ko)"
    echo "  clean      清理编译产物"
    echo ""
    echo "Options:"
    echo "  debug      启用 debug 模式 (TideSense Nano 默认)"
    echo "  release    启用 release 模式"
    echo "  pack       全量编译时将 sample/ko/lib 打包到文件系统镜像中"
    echo ""
    echo "Examples:"
    echo "  $0 dmeb boot              # 编译 uboot/kernel/文件系统"
    echo "  $0 dmeb sample            # 编译 sample"
    echo "  $0 dmeb ko                # 编译 ko"
    echo "  $0 dmeb all               # 全量编译 (不打包到文件系统)"
    echo "  $0 dmeb all pack          # 全量编译并打包到文件系统"
    echo "  $0 dmeb all debug pack    # 全量编译 (debug) 并打包到文件系统"
    echo "  $0 dmeb clean             # 清理全部编译产物"
    exit 1
}

log_info() {
    echo -e "${GREEN}[INFO] $1${NC}"
}

log_warn() {
    echo -e "${YELLOW}[WARN] $1${NC}"
}

log_error() {
    echo -e "${RED}[ERROR] $1${NC}"
}

# Parse arguments
if [ $# -lt 2 ]; then
    usage
fi

BOARD=$1
COMMAND=$2
shift 2

DEBUG=0
if [ "$BOARD" = tidesense_nano ]; then
    DEBUG=1
fi
PACK_ROOTFS=0

while [ $# -gt 0 ]; do
    case "$1" in
        debug)
            DEBUG=1
            ;;
        release)
            DEBUG=0
            ;;
        pack)
            PACK_ROOTFS=1
            ;;
        *)
            log_error "Unknown option: $1"
            usage
            ;;
    esac
    shift
done

# Validate command
case "${COMMAND}" in
    boot|sample|ko|all|clean) ;;
    preview)
        if [ "$BOARD" != tidesense_nano ]; then
            log_error "The preview target requires the tidesense_nano board."
            exit 1
        fi
        ;;
    *)
        log_error "Unknown command: ${COMMAND}"
        usage
        ;;
esac

# Validate board
BOARD_DIR="${PROJECT_ROOT}/boards/${BOARD}"
if [ ! -d "${BOARD_DIR}" ]; then
    log_error "Board '${BOARD}' not found in boards/ directory"
    echo "Available boards:"
    ls "${PROJECT_ROOT}/boards/" | grep -v README.md
    exit 1
fi

log_info "========================================="
log_info "Board:      ${BOARD}"
log_info "Command:    ${COMMAND}"
log_info "Chip:       ${CHIP}"
log_info "LIB_TYPE:   ${LIB_TYPE}"
log_info "Debug:      ${DEBUG}"
[ "${COMMAND}" = "all" ] && log_info "Pack rootfs: ${PACK_ROOTFS}"
log_info "========================================="

# Output directories
OUTPUT_DIR="${PROJECT_ROOT}/output/${BOARD}"
OUTPUT_IMAGE="${OUTPUT_DIR}/image"
OUTPUT_SAMPLE="${OUTPUT_DIR}/sample"
OUTPUT_KO="${OUTPUT_DIR}/ko"

# Board pub directory (where board Makefile outputs its build results)
BOARD_PUB_DIR="${BOARD_DIR}/pub"
DEBUG_SUFFIX=""
if [ "${DEBUG}" -eq 1 ]; then
    DEBUG_SUFFIX="debug_"
fi

PUB_IMAGE_DIR="${BOARD_PUB_DIR}/${CHIP}_image_${DEBUG_SUFFIX}${LIB_TYPE}"
ROOTFS_DIR="${BOARD_PUB_DIR}/rootfs_${DEBUG_SUFFIX}${LIB_TYPE}_arm"

#################################################################################
# Clean functions
#################################################################################

clean_board() {
    log_info "Cleaning board ${BOARD}..."
    pushd "${BOARD_DIR}" > /dev/null
    make LIB_TYPE=${LIB_TYPE} CHIP=${CHIP} DEBUG=${DEBUG} clean
    popd > /dev/null
    log_info "Board clean done."
}

clean_mpp() {
    log_info "Cleaning MPP drivers..."
    pushd "${PROJECT_ROOT}/soc/drivers" > /dev/null
    make clean
    popd > /dev/null
    log_info "MPP drivers clean done."
}

clean_sample() {
    log_info "Cleaning samples..."
    pushd "${PROJECT_ROOT}/examples/mpp" > /dev/null
    make clean
    popd > /dev/null
    log_info "Samples clean done."
}

do_clean() {
    clean_board
    clean_mpp
    clean_sample

    log_info "Removing output directory: ${OUTPUT_DIR}"
    rm -rf "${OUTPUT_DIR}"
    log_info "Clean completed."
}

#################################################################################
# Build functions
#################################################################################

build_board() {
    log_info "Building uboot/kernel/rootfs for ${BOARD}..."
    pushd "${BOARD_DIR}" > /dev/null
    make LIB_TYPE=${LIB_TYPE} CHIP=${CHIP} DEBUG=${DEBUG} all -j$(nproc)
    popd > /dev/null
    log_info "Board build completed."
}

build_mpp() {
    log_info "Building MPP drivers (ko)..."
    pushd "${PROJECT_ROOT}/soc/drivers" > /dev/null
    make -j
    popd > /dev/null
    log_info "MPP drivers build completed."
}

build_sample() {
    log_info "Building samples..."
    pushd "${PROJECT_ROOT}/examples/mpp" > /dev/null
    make -j
    popd > /dev/null
    log_info "Samples build completed."
}

#################################################################################
# Populate rootfs: inject libs/binaries/ko and regenerate images
#################################################################################

populate_rootfs() {
    log_info "Populating rootfs with libs/binaries/ko..."

    if [ ! -d "${ROOTFS_DIR}" ]; then
        log_error "Rootfs directory not found: ${ROOTFS_DIR}"
        log_error "Please run 'boot' or 'all' command first."
        exit 1
    fi

    # --- Copy .so libs to rootfs/usr/lib ---
    local SOC_LIBS_DIR="${PROJECT_ROOT}/soc/libs/${LIB_TYPE}"
    if [ -d "${SOC_LIBS_DIR}" ]; then
        mkdir -p "${ROOTFS_DIR}/usr/lib"
        cp -v "${SOC_LIBS_DIR}"/*.so "${ROOTFS_DIR}/usr/lib/"
        find "${SOC_LIBS_DIR}" -name "*.so.*" -type f -exec cp -v {} "${ROOTFS_DIR}/usr/lib/" \;
        log_info "Copied .so libraries to rootfs/usr/lib/"
    else
        log_warn "soc/libs/${LIB_TYPE} not found"
    fi

    # --- Copy sdk_server and sample_vie to rootfs/usr/bin ---
    mkdir -p "${ROOTFS_DIR}/usr/bin"

    local SDK_SERVER="${PROJECT_ROOT}/examples/mpp/sdk_server/sdk_server"
    if [ -f "${SDK_SERVER}" ]; then
        cp -v "${SDK_SERVER}" "${ROOTFS_DIR}/usr/bin/"
        chmod +x "${ROOTFS_DIR}/usr/bin/sdk_server"
        log_info "Copied sdk_server to rootfs/usr/bin/"
    else
        log_warn "sdk_server binary not found"
    fi

    local SAMPLE_VIE="${PROJECT_ROOT}/examples/mpp/vie/sample_vie"
    if [ -f "${SAMPLE_VIE}" ]; then
        cp -v "${SAMPLE_VIE}" "${ROOTFS_DIR}/usr/bin/"
        chmod +x "${ROOTFS_DIR}/usr/bin/sample_vie"
        log_info "Copied sample_vie to rootfs/usr/bin/"
    else
        log_warn "sample_vie binary not found"
    fi

    # --- Copy ko modules and load scripts to rootfs/ko ---
    local MPP_KO_DIR="${PROJECT_ROOT}/output/mpp/ko"
    if [ -d "${MPP_KO_DIR}" ]; then
        mkdir -p "${ROOTFS_DIR}/ko"
        cp -rv "${MPP_KO_DIR}/"* "${ROOTFS_DIR}/ko/"
        log_info "Copied ko modules to rootfs/ko/"
    else
        log_warn "MPP ko directory not found at ${MPP_KO_DIR}"
    fi

    # --- Add init script for ko loading and sdk_server startup ---
    mkdir -p "${ROOTFS_DIR}/etc/init.d"
    cat > "${ROOTFS_DIR}/etc/init.d/S97mpp" << 'INITEOF'
#!/bin/sh

# Load MPP kernel modules
if [ -d /ko/load_ko ]; then
    LOAD_SCRIPT_DIR="/ko/load_ko"
    LOAD_SCRIPT_NAME="load3516cv610_20s_debug"
    LOAD_SCRIPT="${LOAD_SCRIPT_DIR}/${LOAD_SCRIPT_NAME}"
    if [ -f "${LOAD_SCRIPT}" ]; then
        chmod +x "${LOAD_SCRIPT}"
        echo "[MPP] Loading kernel modules via ${LOAD_SCRIPT}..."
        cd "${LOAD_SCRIPT_DIR}"
        ./${LOAD_SCRIPT_NAME} -i
        cd -
    else
        echo "[MPP] WARNING: ${LOAD_SCRIPT} not found"
    fi
else
    echo "[MPP] WARNING: /ko/load_ko not found, skip ko loading"
fi

# Start sdk_server
if [ -x /usr/bin/sdk_server ]; then
    echo "[MPP] Starting sdk_server..."
    /usr/bin/sdk_server &
fi
INITEOF
    chmod +x "${ROOTFS_DIR}/etc/init.d/S97mpp"
    log_info "Created init script /etc/init.d/S97mpp"

    # --- Regenerate rootfs images ---
    regenerate_rootfs_images
}

regenerate_rootfs_images() {
    log_info "Regenerating rootfs images..."

    local JFFS2_IMAGE_BIN_64K="rootfs_${CHIP}_64k.jffs2"
    local JFFS2_IMAGE_BIN_128K="rootfs_${CHIP}_128k.jffs2"
    local JFFS2_IMAGE_BIN_256K="rootfs_${CHIP}_256k.jffs2"
    local EMMC_ROOTFS_SIZE=96
    local EXT4_IMAGE_BIN="rootfs_${CHIP}_${EMMC_ROOTFS_SIZE}M.ext4"
    local COUNT_SIZE=$((EMMC_ROOTFS_SIZE * 1024 * 2))

    local OSDRV_CROSS
    if [ "${LIB_TYPE}" = "musl" ]; then
        OSDRV_CROSS="arm-openeuler-linux-musleabi"
    else
        OSDRV_CROSS="arm-openeuler-linux-gnueabi"
    fi

    # strip shared libs in rootfs
    pushd "${ROOTFS_DIR}" > /dev/null
    ${OSDRV_CROSS}-strip ./lib/* 2>/dev/null || true
    ${OSDRV_CROSS}-strip ./usr/lib/* 2>/dev/null || true
    popd > /dev/null

    # Ensure init.d scripts have correct permissions (matching board Makefile behavior)
    chmod 750 "${ROOTFS_DIR}/etc/init.d"
    chmod 755 "${ROOTFS_DIR}/etc/init.d"/*

    # Wrap all image generation in fakeroot to preserve root-owned file permissions
    fakeroot sh -c "
        # jffs2 images
        mkfs.jffs2 -d ${ROOTFS_DIR} -l -e 0x40000 -o ${PUB_IMAGE_DIR}/${JFFS2_IMAGE_BIN_256K}
        mkfs.jffs2 -d ${ROOTFS_DIR} -l -e 0x20000 -o ${PUB_IMAGE_DIR}/${JFFS2_IMAGE_BIN_128K}
        mkfs.jffs2 -d ${ROOTFS_DIR} -l -e 0x10000 -o ${PUB_IMAGE_DIR}/${JFFS2_IMAGE_BIN_64K}

        # ubi images
        cp ${BOARD_DIR}/tools/pc/ubi_sh/mkubiimg.sh ${PUB_IMAGE_DIR}/
        chmod +x ${PUB_IMAGE_DIR}/mkubiimg.sh
        cd ${PUB_IMAGE_DIR}
        ./mkubiimg.sh ${CHIP} 2k 128k ${ROOTFS_DIR} 32M
        ./mkubiimg.sh ${CHIP} 4k 256k ${ROOTFS_DIR} 50M
        rm -f mkubiimg.sh
        cd -

        # ext4 image
        dd if=/dev/zero of=${PUB_IMAGE_DIR}/${EXT4_IMAGE_BIN} bs=512 count=${COUNT_SIZE}
        mkfs.ext4 -d ${ROOTFS_DIR} ${PUB_IMAGE_DIR}/${EXT4_IMAGE_BIN}
    "

    # rootfs tarball
    pushd "${BOARD_PUB_DIR}" > /dev/null
    tar czf "rootfs_${DEBUG_SUFFIX}${LIB_TYPE}_arm.tgz" "rootfs_${DEBUG_SUFFIX}${LIB_TYPE}_arm"
    popd > /dev/null

    log_info "Rootfs images regenerated."
}

#################################################################################
# Collect output artifacts
#################################################################################

collect_output() {
    log_info "Collecting build artifacts to output/${BOARD}/..."

    # Create output directories
    mkdir -p "${OUTPUT_IMAGE}"
    mkdir -p "${OUTPUT_SAMPLE}"
    mkdir -p "${OUTPUT_KO}"

    # --- Collect uboot ---
    if [ -f "${PUB_IMAGE_DIR}/boot_image.bin" ]; then
        cp -v "${PUB_IMAGE_DIR}/boot_image.bin" "${OUTPUT_IMAGE}/"
        log_info "Collected uboot: boot_image.bin"
    else
        log_warn "boot_image.bin not found in ${PUB_IMAGE_DIR}"
    fi

    for env_file in nand_env.bin nor_env.bin emmc_env.bin nand_burn_table.xml nor_burn_table.xml emmc_burn_table.xml; do
        if [ -f "${PUB_IMAGE_DIR}/${env_file}" ]; then
            cp -v "${PUB_IMAGE_DIR}/${env_file}" "${OUTPUT_IMAGE}/"
        fi
    done

    # --- Collect kernel ---
    if [ -f "${PUB_IMAGE_DIR}/uImage" ]; then
        cp -v "${PUB_IMAGE_DIR}/uImage" "${OUTPUT_IMAGE}/"
        log_info "Collected kernel: uImage"
    else
        log_warn "uImage not found in ${PUB_IMAGE_DIR}"
    fi

    # --- Collect rootfs ---
    for rootfs_img in "${PUB_IMAGE_DIR}"/rootfs_*.jffs2 "${PUB_IMAGE_DIR}"/rootfs_*.ubifs "${PUB_IMAGE_DIR}"/rootfs_*.ext4; do
        if [ -f "${rootfs_img}" ]; then
            cp -v "${rootfs_img}" "${OUTPUT_IMAGE}/"
        fi
    done
    if [ -f "${BOARD_PUB_DIR}/rootfs_${DEBUG_SUFFIX}${LIB_TYPE}_arm.tgz" ]; then
        cp -v "${BOARD_PUB_DIR}/rootfs_${DEBUG_SUFFIX}${LIB_TYPE}_arm.tgz" "${OUTPUT_IMAGE}/"
    fi
    log_info "Collected rootfs images"

    # --- Collect ko ---
    local MPP_KO_DIR="${PROJECT_ROOT}/output/mpp/ko"
    if [ -d "${MPP_KO_DIR}" ]; then
        cp -rv "${MPP_KO_DIR}/"* "${OUTPUT_KO}/"
        log_info "Collected ko modules"
    else
        log_warn "MPP ko directory not found at ${MPP_KO_DIR}"
    fi

    # --- Collect sample ---
    local SAMPLE_FOUND=0
    for sample_dir in "${PROJECT_ROOT}/examples/mpp/"*/; do
        local dir_name=$(basename "${sample_dir}")
        [ "${dir_name}" = "common" ] && continue
        if [ -f "${sample_dir}/sample_${dir_name}" ]; then
            cp -v "${sample_dir}/sample_${dir_name}" "${OUTPUT_SAMPLE}/"
            SAMPLE_FOUND=1
        fi
    done
    if [ -f "${PROJECT_ROOT}/examples/mpp/sdk_server/sdk_server" ]; then
        cp -v "${PROJECT_ROOT}/examples/mpp/sdk_server/sdk_server" "${OUTPUT_SAMPLE}/"
        SAMPLE_FOUND=1
    fi
    if [ ${SAMPLE_FOUND} -eq 1 ]; then
        log_info "Collected sample binaries"
    else
        log_warn "No sample binaries found"
    fi

    log_info "========================================="
    log_info "Output structure:"
    log_info "  output/${BOARD}/"
    log_info "    image/    - U-Boot, kernel, rootfs images"
    log_info "    sample/   - Sample binaries"
    log_info "    ko/       - Kernel modules (MPP drivers)"
    log_info "========================================="
}

#################################################################################
# Main dispatch
#################################################################################

case "${COMMAND}" in
    clean)
        do_clean
        ;;
    boot)
        build_board
        collect_output
        log_info "Boot build completed successfully!"
        ;;
    sample)
        build_sample
        # Collect sample binaries to output
        mkdir -p "${OUTPUT_SAMPLE}"
        SAMPLE_FOUND=0
        for sample_dir in "${PROJECT_ROOT}/examples/mpp/"*/; do
            dir_name=$(basename "${sample_dir}")
            [ "${dir_name}" = "common" ] && continue
            if [ -f "${sample_dir}/sample_${dir_name}" ]; then
                cp -v "${sample_dir}/sample_${dir_name}" "${OUTPUT_SAMPLE}/"
            fi
        done
        if [ -f "${PROJECT_ROOT}/examples/mpp/sdk_server/sdk_server" ]; then
            cp -v "${PROJECT_ROOT}/examples/mpp/sdk_server/sdk_server" "${OUTPUT_SAMPLE}/"
        fi
        log_info "Sample build completed successfully!"
        ;;
    ko)
        build_mpp
        # Collect ko to output
        mkdir -p "${OUTPUT_KO}"
        MPP_KO_DIR="${PROJECT_ROOT}/output/mpp/ko"
        if [ -d "${MPP_KO_DIR}" ]; then
            cp -rv "${MPP_KO_DIR}/"* "${OUTPUT_KO}/"
        fi
        log_info "KO build completed successfully!"
        ;;
    preview)
        build_mpp
        make -C "$BOARD_DIR" -j"$(nproc)" preview
        log_info "Nano preview package: ${OUTPUT_DIR}/preview"
        ;;
    all)
        build_board
        build_mpp
        build_sample

        if [ ${PACK_ROOTFS} -eq 1 ]; then
            log_info "Pack mode: injecting sample/ko/lib into rootfs..."
            populate_rootfs
        fi

        collect_output
        log_info "Full build completed successfully! (pack=${PACK_ROOTFS})"
        ;;
esac
