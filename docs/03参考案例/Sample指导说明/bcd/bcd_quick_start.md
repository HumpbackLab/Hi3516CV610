# BCD 快速入门

## 1. 概述与作用

本样例演示 Hi3516CV610 上 BCD（Baby Crying Detection）算法库的调用流程，隶属于音频智能算法域，解决 IPC/育儿机场景下对婴儿哭声的实时检测需求，按 10ms 一帧读取 PCM，调用 `ss_baby_crying_detection_process` 输出告警回调。

专业名词与缩写：

> - BCD — Baby Crying Detection，婴儿哭声检测算法
> - Alarm Sensitivity — 报警灵敏度，0–100，默认 80
> - Alarm Period — 报警周期，默认 3000ms
> - Alarm Count Threshold — 周期内至少检测到几次哭声才报警，默认 1
> - Alarm Interval — 检测间隔，默认 0ms
> - Detect Mode — 检测模式，OT_BCD_MODE_NORMAL
> - Callback — 检测到哭声时的回调函数 `fn_bcd_callback`



## 2. 执行准备

### 2.1 编译

进入样例目录执行 make 即可完成编译：

```shell
cd samples/mpp/bcd && make
```

编译成功之后，在当前目录下会生成一个`sample_bcd`的可执行文件，可以放社区支持的开发板上运行。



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

  用户提供 16kHz/16bit/mono PCM 音频文件（如 `crying.pcm`），作为 argv[1] 传入。规格不符会在初始化或 process 阶段报错；缺失文件直接报文件打开失败。



## 3. 支持的 Case 列表

调用语法：`./sample_bcd <file_path>` 。

| 序号 | 调用示例 | 简述 | 备注 |
|------|----------|------|------|
| 1 | `./sample_bcd crying.pcm` | 按 10ms 一帧（160 样本）读取 PCM 调用 BCD |  |

> 说明：
>
> 1. 硬编码参数 sensitivity=80、alarm_period=3000ms、alarm_count_threshold=1、alarm_interval=0、mode=OT_BCD_MODE_NORMAL；检测到哭声触发回调 `fn_bcd_callback`；
> 2. 无交互菜单，处理完整个文件后自动退出。

#### 调用命令

```shell
./sample_bcd crying.pcm
```



#### 软件配置流程

1.  初始化哭声检测模块，配置算法参数，参考ss\_baby\_crying\_detection\_init接口。
2.  从哭声码流文件循环读取数据送算法处理接口进行检测，算法检测到哭声后会调用配置的回调函数，参考ss\_baby\_crying\_detection\_process接口。
3.  去初始化哭声检测模块，参考ss\_baby\_crying\_detection\_deinit接口。



## 4. 执行结果验证

### 4.1 输出文件

无文件输出，结果仅打印到控制台。



### 4.2 控制台日志

启动时打印：
```
Notes: The BCD only supports processing mono audio data with sampling rate of 16kHz.
```
每次检测到哭声：
```
[H:MM:SS:ms]sample_bcd_callback now, id = N.
```
结束时：
```
[H:MM:SS:ms]## result ## bcd detect over, total_count = N.
```
错误码形如 `init bcd failed with 0x...` 或 `bcd process fail with 0x...`。



### 4.3 正确性判断

1. 若输入文件含哭声，则 `total_count > 0`，并出现至少一次 `sample_bcd_callback now` 回调。
2. 时间戳应递进覆盖整个文件时长（`file_size / 32000` 秒）；若时间戳未完整覆盖，说明中途 process 失败，检查 `bcd process fail with 0x...`。
3. PCM 规格（16kHz/16bit/mono）不符时 init 阶段报错；用 `ffprobe` 或 `soxi` 验证输入文件格式。
4. 控制台无 `0x...` 错误码，正常打印 `bcd detect over`。
