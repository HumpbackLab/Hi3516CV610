# TideSense Nano OpenVINS

Start in the TideSense checkout containing `scripts/nano.xml`.

```bash
source scripts/nano/env.sh
bash "$TIDESENSE_SDK/scripts/nano/build.sh" all
```

The workspace builds the Nano kernel and MPP modules first. It reads the
camera sources directly from `$TIDESENSE_SDK/tide_cam` and delegates VIO to
`$TIDESENSE_SDK/openvins`. The combined build writes to
`$TIDESENSE_SDK/install/nano`. When invoked separately after setup, the SDK
wrappers default to `output/tidesense_nano/openvins` under Hi3516CV610.

- `build.sh [output]` builds the mixed/FP32 binaries. Use `OPENVINS_PRECISION=fp64`
  for FP64. The old `build.sh RV1103_DIR [output]` invocation still selects
  precision by name and ignores the old build cache.
- `build-ros2.sh [TideSense directory] [output]` builds the ROS 2 publisher.
  It requires the pinned native DDS sources or an ARMv7 ROS 2 prefix.

See `$TIDESENSE_SDK/openvins/TIDESENSE.md` for prerequisites, optional NPU
support and Configurator packaging. Live VIO requires calibration for the
specific camera and IMU.
