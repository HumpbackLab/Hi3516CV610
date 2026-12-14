#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail

here=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
sdk=$(cd "$here/../../.." && pwd)
: "${TIDESENSE_SDK:?Source scripts/nano/env.sh in the TideSense workspace first}"
repo=${OPENVINS_ROOT:-$TIDESENSE_SDK/openvins}
if [[ ! -f "$repo/nano/build-ros2.sh" ]]; then
    echo "Set OPENVINS_ROOT to a checkout of HumpbackLab/OpenVINS. See $here/README.md" >&2
    exit 1
fi
exec bash "$repo/nano/build-ros2.sh" "${1:-$TIDESENSE_SDK}" \
    "${2:-$sdk/output/tidesense_nano/openvins/ros2}"
