# quick_start_demo 快速入门

## 1. 概述与作用

`quick_start_demo` 是 Hi3516CV610 SDK 提供的最小化 VI+VPSS 链路快速启动示例，用于在 Hi3516CV610_20s（DDR 充足）平台上验证从 sensor 上电到首帧到达再到 VPSS 取帧的端到端时延与通路连通性。该 sample 不做 H.265 编码（默认 `ENABLE_VENC=0`），仅 spawn 一个取帧线程在 VI chn 与 VPSS chn 上分别调用 `ss_mpi_vi_get_chn_frame` 与 `ss_mpi_vpss_get_chn_frame`，并在每个关键阶段通过 `print_timestamp()` 写入 PTS 与阶段标签，最终通过 `popen("echo ... > /dev/kmsg")` 把时间戳缓冲 flush 到内核 dmesg，方便用 `dmesg` 读取以度量 VI/VPSS 首帧时延与帧间 gap。



## 2. 执行准备

### 2.1 编译

进入样例目录执行 make 即可完成编译：

```shell
cd samples/mpp/quick_start_demo && make
```

编译成功之后，在当前目录下会生成一个`sample_quick_start`的可执行文件，可以放社区支持的开发板上运行。



### 2.2 加载 KO 

ko加载脚本位于 `output/mpp/ko/load_ko`，有两个脚本，`load3516cv610_20s`和`load3516cv610_20s_debug`。区别为`load3516cv610_20s_debug`脚本会打开 `logmpp_show=1`（日志记录）、`proc_show=1`（proc信息打印），并将 `mem_process_isolation` 置为 0（不启用进程间mmz隔离）。

由于当前版本不支持进程间mmz隔离，因此需要在`load3516cv610_20s`脚本中将 `mem_process_isolation` 置为 0或者使用`load3516cv610_20s_debug`脚本，此处以`load3516cv610_20s_debug`脚本为例，20s内存大小为128M，默认分配为 32M os、96M mmz，加载命令为：

```
./load3516cv610_20s_debug -i
```

如果需要调整os和mmz的大小，需要参考`docs/04参考案例/调试调优/BSP/内存布局调整指南`对内存大小进行调整。

> 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，这些ko已经打包到文件系统中，烧录到单板上后位于`/ko`目录下，在系统启动后会自动加载这些ko。



### 2.3 运行时依赖

在运行样例前，需要提前准备：

- 指定运行时依赖的so库路径

  MPP样例依赖的so库位于`soc/libs/musl`下，需要将该目录下的so库拷贝到开发板上（或将这些so库所在的目录挂载到开发板上），并指定运行时依赖库的环境变量，假设这些so库位于`/mnt/libs/`，执行如下命令：

  ```shell
  export LD_LIBRARY_PATH=/mnt/libs/:$LD_LIBRARY_PATH
  ```

  > 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，这些so库已经打包到文件系统中，烧录到单板上后位于`/usr/lib`目录下，该目录是系统默认搜索目录，不需要执行`export LD_LIBRARY_PATH`命令去指定。

- 启动MPP服务

  当前MPP媒体模块处于用户态，通过一个独立进程提供相关接口的调用服务，该进程位于`samples/mpp/sdk_server`下，执行如下命令即可生成`sdk_server`可执行文件：

  ```shell
  cd samples/mpp/sdk_server && make
  ```

  在单板上执行`./sdk_server &`即可启动MPP服务。

  > 1. sdk_server同样依赖`soc/libs/musl`下的so库，因此也需要参照上述`export LD_LIBRARY_PATH`指定路径；
  > 2. 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，sdk_server进程已经打包到文件系统中，烧录到单板上后位于`/usr/bin`目录下，并在系统启动时会自动启动sdk_server。

- 样例运行时候需要的资源文件

  无。



## 3. 支持的 Case 列表

仅 1 个 case（`sample_quick_start_execute_case(0)` → `sample_quick_start_all_mode()`）。

调用语法：
```bash
./sample_quick_start
```

详细请参考《Hi35xxVxxx 快速启动优化指南》的“快启sample说明”小节。



## 4. 执行结果验证

### 4.1 输出文件

无文件输出。时间戳缓存到 `timestamp_buf[64][512]`，结尾通过 `popen("echo ... > /dev/kmsg")` flush 到 dmesg。



### 4.2 控制台日志

每阶段 `print_timestamp` 标记以下事件：`sample_main_enter`、`sample_main_sighandle_end`、`route_sys_start_end`、`route_vi_start_end`、`route_vpss_start_end`、`sample_vio_start_route_done`、`ss_mpi_vi_get_chn_frame_start`、`ss_mpi_vi_get_chn_frame_done_<pts>`、`ss_mpi_vpss_get_chn_frame_start`、`ss_mpi_vpss_get_chn_frame_done_<pts>`、`sample_main_exit`。

取帧线程打印 `--------------- g_quick_start_sys_cfg.mode_type: %d`。

结尾绿色 `program exit normally!` 表示成功，或红色 `program exit abnormally!`表示异常。



### 4.3 正确性判断

满足以下两点视为通过：
1. 控制台结尾打印绿色 `program exit normally!`。
2. `dmesg` 含时间戳行、PTS 与 gap 值，且 `vi_get_chn_frame_done` 与 `vpss_get_chn_frame_done` 之间的 gap 在合理范围（首帧数十 ms 量级，后续帧接近帧周期）。

如出现红色 `program exit abnormally!`，结合 `dmesg` 中缺失的阶段标签定位卡在哪一段（sys / vi / vpss / get_chn_frame），常见原因为 sensor 未在 uboot 完成初始化、wrap buffer 行数不足、DDR 不达 20s 规格。
