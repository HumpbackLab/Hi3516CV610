#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail

here=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
sdk=$(cd "$here/../../.." && pwd)
: "${TIDESENSE_SDK:?Source scripts/nano/env.sh in the TideSense workspace first}"
repo=${OPENVINS_ROOT:-$TIDESENSE_SDK/openvins}
if [[ ! -f "$repo/nano/build.sh" ]]; then
    echo "Set OPENVINS_ROOT to a checkout of HumpbackLab/OpenVINS. See $here/README.md" >&2
    exit 1
fi
export CV610_SDK_DIR=$sdk
export TIDE_CAM_DIR=${TIDE_CAM_DIR:-$TIDESENSE_SDK/tide_cam}
out=$sdk/output/tidesense_nano/openvins
# Legacy calls passed a prepared RV1103 build as argument one. Only its
# precision and the optional second (output) argument are still relevant.
case "${1:-}" in
    *rv1103-openvins-*) export OPENVINS_PRECISION=${OPENVINS_PRECISION:-fp64} ;;
    *rv1103-backend-*|''|-) ;;
    *) if (( $# == 1 )); then out=$1; fi ;;
esac
exec bash "$repo/nano/build.sh" "${2:-$out}"
