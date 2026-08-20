# sample_venc 快速入门

## 1. 概述与作用

`sample_venc` 是 Hi3516CV610 MPP 套件中用于演示 Video ENCoder（VENC）模块完整能力的样例程序，覆盖 H.264、H.265、MJPEG 与 SVAC3 四种码流负载在常见监控与安防业务场景下的调用方法。整个样例从 VI 实时采集 sensor 数据，经 VPSS 完成去噪、缩放与格式转换后送入 VENC 编码，最终落盘为可直接用 `ffplay`/`ffprobe` 播放或分析的原始码流文件，便于开发者快速验证不同码率控制（RC，Rate Control）、图像组（GOP，Group Of Pictures）、感兴趣区域（ROI，Region Of Interest）、帧内刷新（intra_refresh）、逐宏块 QP 映射（qpmap）、逐区域质量控制（roimap）、区域马赛克（mosaic map）、debreath 滤波、多流合成（composite）、无 VPSS 内部缩放（inner scale）以及单 semi-planar 输入（single_sp）等高级特性的实际效果。该样例同时通过 `sample_ipc_server_init` 提供 VB pool 共享请求通道，便于与其它进程协作使用 Video Buffer。对于需要在 Hi3516CV610 上快速评估编码质量、调参或对照不同 RC/GOP 模式效果的开发者而言，本样例是最直接的入门途径，也是验证 Hi3516CV610 编码器在不同负载与码率约束下表现的标准参考实现。

样例覆盖的四种码流负载各有侧重：H.264（AVC）兼容性最好，适合传统监控后端；H.265（HEVC）压缩比更高，适合带宽受限场景；MJPEG 逐帧 JPEG 编码适合抓拍与快照；SVAC3 是中国安防监控标准，在公安与交警项目中常被要求。样例通过交互式按键让用户在运行时选择 RC 与 GOP 模式，避免了重新编译的繁琐流程，方便快速对照不同配置下的码率曲线与画质差异。

RC 模式决定编码器如何在码率约束与画质之间权衡：CBR（恒定码率）输出码率稳定但复杂场景画质下降明显；VBR（可变码率）画质稳定但码率波动大；ABR（平均码率）在 CBR 与 VBR 之间折中；AVBR 在 VBR 基础上加入自适应窗口约束；CVBR 在 CBR 基础上允许小幅波动；QVBR 以质量为目标反向约束码率；FIXQP 固定 QP 完全不受码率约束，适合画质对照测试。GOP 模式决定 I/P/B 帧的排列方式：NormalP 是传统 I/P 交替；DualP 增加双参考帧提升压缩比；SmartP 智能插入 I 帧应对场景切换；SmartCRR 是 SVAC3 专属的智能码率分配模式。开发者应结合实际业务场景选择合适的 RC 与 GOP 组合，例如实时监控推荐 AVBR+SmartP，存储回放推荐 CBR+NormalP，画质测试推荐 FIXQP+NormalP。

> <font color='red'>本文默认`sensor`为`HY006-3814-0011`，如需适配新`sensor`，请参考《Sensor适配说明》。</font>



## 2. 执行准备

### 2.1 编译

进入样例目录执行 make 即可完成编译：

```shell
cd samples/mpp/venc && make
```

编译成功之后，在当前目录下会生成一个`sample_venc`的可执行文件，可以放社区支持的开发板上运行。



### 2.2 加载 KO 与依赖环境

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

调用语法：`./sample_venc [index]`选择case执行，index范围是0-11，运行中按Ctrl+C退出，执行`./sample_venc`或`./sample_venc -h`查看帮助。

![image-20260810153421466](figures/image-20260810153421466.png)

case0-case11的说明如下：

> - case 0 `normal` — H.265e@2560x1440@30fps 加 H.264e@1280x720@30fps 基础双流，最常用的入门组合，适合验证编码链路是否正常。
> - case 1 `intra_refresh` — H.265e 行刷新加 H.264e 列刷新，演示周期内帧内刷新以应对网络丢包恢复场景。
> - case 2 `roi_bg_frame_rate` — H.265e + H.264e 带 ROI 与背景帧率控制，前景高质量、背景降帧以节省码率。
> - case 3 `roi_set` — MJPEG + MJPEG 通过用户 API 设置 ROI，演示 JPEG 编码下的区域优先。
> - case 4 `svac3 encode` — SVAC3（Surveillance Video And Coding v3，中国监控标准）编码。
> - case 5 `inner scale` — H.264/H.265/SVAC3（由用户选择 payload），VENC 内部缩放，跳过 VPSS 通路，适合资源紧张场景。
> - case 6 `qpmap` — H.265e + H.264e 每 MB QP map 控制。
> - case 7 `debreath_effect` — H.265e + H.264e debreath 滤波，减少脉冲噪声。
> - case 8 `roimap` — MJPEG + MJPEG per-region 自定义质量控制。
> - case 9 `mosaic_map` — H.265e + H.264e 用户发帧加马赛克区域遮挡。
> - case 10 `composite` — H.265 composite 多流合成。
> - case 11 `single_sp` — H.265e + H.264e 单 semi-planar 输入格式，验证 NV12/NV21 直送编码器的能力。



多数case启动时会交互式提示用户选择RC模式与GOP模式，gop mode选择交互式菜单：

```shell
please input choose gop mode!

    0) normal p. （常规 I/P 帧）
    1) dual p. （双参考帧）
    2) smart p. （智能 I/P 帧）
    3) smart crr. （智能码率分配，仅 SVAC3）
```



rc mode选择交互式菜单：

```shell
please input choose rc mode!

    c) cbr.（恒定码率）
    v) vbr. (可变码率）
    b) abr.（平均码率）
    a) avbr.（自适应可变码率）
    x) cvbr.（约束可变码率）
    q) qvbr.（质量约束可变码率）
    f) fix_qp.（固定 QP）
```



>注意，各case的复杂度从基础到高级递增：
>
>- case 0/11 是入门级，验证编码链路是否正常；
>- case 1/2/3 演示常见监控特性；
>- case 4/5 演示特殊编码标准与无 VPSS 通路；
>- case 6/7/8/9/10 是高级特性。
>
>建议开发者按顺序从 case 0 开始验证，逐步过渡到高级 case，以便在出现问题时快速定位是链路基础问题还是高级特性问题。case 4（SVAC3）需要单独的 SVAC3 编码器 KO，若 `ot_svac3e.ko` 未加载会直接失败。case 5（inner scale）跳过 VPSS 直接将 VI 帧送入 VENC 内部缩放，适合 VPSS 资源紧张的场景，但缩放质量略低于 VPSS。



### 3.1 normalp

```shell
./sample_venc 0
```

+ 场景介绍：
演示基础编码通路VI-VPSS-VENC，VPSS一出2对接VENC，一路低延时，一路在线卷绕，VENC编码使用normalp单参考帧模式。

+ 数据流：
![图片说明](figures/198c1b6c5a45f2e3a647b20cbcf39e75_1430x442.png)

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（GOP结构、RC模式）
    3. 创建编码器，和VPSS进行绑定
    4. 启动收流。

### 3.2 intra refresh

```shell
./sample_venc 1
```

+ 场景介绍：
演示P帧内刷新的使用方法。P帧帧内刷新，可以为客户提供码率非常平滑的编码方式，每个I帧和P帧的大小可以非常接近。在网络带宽有限（如无线网络）的情况下，降低I帧过大带来的网络冲击，降低网传延时。
P帧帧内刷新的介绍和接口使用请参考《MPP 媒体处理软件 V6.0 开发参考》第6章“P帧帧内刷新”小节。

+ 数据流：
同sample_venc_normal

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（GOP结构、帧内刷新模式、RC模式）
    3. 创建编码器，和VPSS进行绑定，设置帧内刷新模式。
    4. 启动收流。

### 3.3 roi bg

```shell
./sample_venc 2
```

+ 场景介绍：
演示背景帧低帧率的配置方法。背景帧低帧率适用于背景区域相对固定的场景，该功能与ROI接口配合，通过降低背景区域的刷新率，降低编码码率。
背景帧低帧率的配置方法和注意事项请参考《MPP 媒体处理软件 V6.0 开发参考》第6章“非ROI区域的低帧率编码”小节。

+ 数据流：
同sample_venc_normal

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（GOP结构、RC模式）
    3. 创建编码器，和VPSS进行绑定，设置ROI属性、背景帧低帧率属性。
    4. 启动收流。

### 3.4 qpmap

```shell
./sample_venc 6
```

+ 场景介绍：
演示QPMAP功能的使用。与normalp的通路差异就是用户调用vpss接口捞帧，送帧到VENC，在此模式下允许用户自由决定码控的策略。
QPMAP的功能介绍以及使用注意事项请参考《MPP 媒体处理软件 V6.0 开发参考》第6章“码率控制”小节。

+ 数据流：
![图片说明](figures/ed6b2fc5594c7936cb370f4cd310a968_1432x437.png)

+ 流程：
1. 初始化VENC前级模块（VI-VPSS）并进行绑定
2. 获取用户配置（GOP结构）
3. 创建编码器。
4. 从vpss通道获取视频帧，填充qpmap信息后送给编码通道编码。
   - 带有QPMAP信息送帧，需要使用ss_mpi_venc_send_frame_ex接口。
   - QPMAP内存信息填充示例参考函数sample_comm_venc_vir_addr_temp。
5. 启动收流。

### 3.5 debreath effect

```shell
./sample_venc 7
```

+ 场景介绍：
演示去呼吸功能的配置。去呼吸功能可以减少编码后码流的呼吸效应。
去呼吸功能的配置以及使用注意事项请参考《MPP 媒体处理软件 V6.0 开发参考》第6章 ss_mpi_venc_set_debreath_effect接口。

+ 数据流：
![图片说明](figures/1bbfe297f72a9fdc34d0d79ada84ef10_1650x576.png)

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（GOP结构、RC模式）
    3. 创建编码器，和VPSS进行绑定，设置通道0去呼吸。
    4. 启动收流。

### 3.6 mosaic map

```shell
./sample_venc 9
```

+ 场景介绍：
演示马赛克功能使用。逻辑根据马赛克表和马赛克配置将原始yuv直接改写，再进行编码，那么输出的码流就会带有马赛克的效果。

+ 数据流：
同sample_venc_qpmap

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（GOP结构，RC模式）
    3. 创建编码器。
    4. 从vpss通道获取视频帧，填充mosaic信息后送给编码通道编码。
        - 带有QPMAP信息送帧，需要使用ss_mpi_venc_send_frame_ex接口。
        - 马赛克信息填充示例参考函数sample_comm_venc_mosaic_map_send_frame_proc。
    5. 启动收流。

### 3.7 single sp

```shell
./sample_venc 11
```

+ 场景介绍：
延时GOP结构SINGLE_SP的配置方式。
SINGLE_SP的功能介绍和注意事项请参考《MPP 媒体处理软件 V6.0 开发参考》第6章“GOP 结构”小节。

+ 数据流：
![图片说明](figures/ae24fb33cebcefe64619d81c5e9f1806_1432x443.png)

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（RC模式）
    3. 创建编码器（GOP模式为SINGLE_SP，设置跳帧参考参数（base, enhance, pred_en）=（1, 3, TRUE）），和VPSS进行绑定。
    4. 启动收流。

### 3.8 mjpeg roi set

```shell
./sample_venc 3
```

+ 场景介绍：
演示mjpeg ROI 的配置方法。
功能介绍和使用注意事项参考《MPP 媒体处理软件 V6.0 开发参考》第6章 ss_mpi_venc_set_jpeg_roi_attr接口。

+ 数据流：
![图片说明](figures/9a9819c4066f07916591119a2300af46_1432x435.png)

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（RC模式）
    3. 创建编码器，设置mjpeg roi属性，和VPSS进行绑定。
    4. 启动收流。

### 3.9 svac3

```shell
./sample_venc 4
```

+ 场景介绍：
演示SVAC3.0的配置方法。配置方式和H.264、H.265协议基本相同

+ 数据流：
![图片说明](figures/b46f7b36a63c6354a7ab12390482abd3_1442x289.png)

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（GOP结构、RC模式）
    3. 创建编码器(SVAC3协议)，和VPSS进行绑定
    4. 启动收流。

### 3.10 inner scale

```shell
./sample_venc 5
```

+ 场景介绍：
演示VENC内部缩放功能的配置和使用。内部缩放功能在编码大码流时缩放输出小yuv给小码流进行编码，由于大小码流之间只有一个VB交互，因此相比小码流前级送帧，可以节省VB个数。
功能介绍和使用注意事项请参考《MPP 媒体处理软件 V6.0 开发参考》第6章“内部缩放”小节。

+ 数据流：
![图片说明](figures/e6dc075fb83369a0cf914b8ee6aeaa40_1430x556.png)

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（协议、GOP结构、RC模式）
    3. 创建编码器，VPSS chn0(发送方)绑定给VENC chn0(接收方)， VENC chn0（发送方）绑定给VENC chn1（接收方）
    4. 启动收流。

### 3.11 mjpeg roimap

```shell
./sample_venc 8
```

+ 场景介绍：
演示JPEG ROI map的配置方式。
ROI表的配置说明请参考《MPP 媒体处理软件 V6.0 开发参考》第6章 ot_venc_user_roimap。

+ 数据流：
![图片说明](figures/5dd0a690643e3b9461d9e691248f5e50_1461x423.png)

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（RC模式）
    3. 创建编码器。
    4. 从vpss通道获取视频帧，填充ROI map信息后送给编码通道编码。带有ROI map信息送帧，需要使用ss_mpi_venc_send_frame_ex接口。
    5. 启动收流。

### 3.12 composite

```shell
./sample_venc 10
```

+ 场景介绍：
演示复合编码的配置方法。
复合编码功能介绍和具体使用方法参考《MPP 媒体处理软件 V6.0 开发参考》第6章“复合编码”小节。

+ 数据流：
![图片说明](figures/91d9e821fab6095f0b9bc0c67faaaeef_1372x281.png)

+ 流程：
    1. 初始化VENC前级模块（VI-VPSS）并进行绑定
    2. 获取用户配置（GOP结构，RC模式）
    3. 设置通道config（composite_enc_en，mosaic_en，quality_level），创建编码器。通道配置请参考《MPP 媒体处理软件 V6.0 开发参考》第6章 ss_mpi_venc_set_chn_config接口。
    4. 从vpss通道获取视频帧，填充mosaic信息后调用ss_mpi_venc_send_multi_frame接口送编码通道编码。复合编码送帧需要使用接口ss_mpi_venc_send_multi_frame
    5. 启动收流。



## 4. 执行结果验证

### 4.1 输出文件

编码码流落盘到 `<cwd>/stream_chn<N>.<ext>`，扩展名由 payload 决定：H.265 为 `.h265`、H.264 为 `.h264`、MJPEG 为 `.jpg`、SVAC3 为 `.svac3`。SVC-T case 输出多层流，文件中会按时间顺序交织多层 NAL 单元。Snap 模式（若触发）额外生成 `snap_<N>.jpg` 与缩略图 `snap_thm_<N>.jpg`。落盘逻辑实现位于 `common/sample_comm_venc.c:2497-2509`，开发者可参考该实现自定义命名规则或添加时间戳。



### 4.2 控制台日志

启动时若该 case 涉及 RC/GOP 选择，会交互式打印 `please input choose rc mode!` 与 `please input choose gop mode!`，等待用户按键。运行结束成功时打印 `program exit normally!`，失败时打印 `program exit abnormally!`。运行过程中按下回车键可触发样例的优雅退出流程，确保 VENC 通道与 VB pool 被正确释放，避免资源泄漏影响下次运行。



### 4.3 正确性判断

- 用 `ls -l ./stream_chn0.h265` 确认文件大小随运行时间持续增长，若大小停滞则说明编码链路已断。
- 用 `ffprobe stream_chn0.h265` 查询编码参数（分辨率、帧率、profile、码率），核对其是否符合所选 case 与 RC/GOP 配置；例如 case 0 主流应为 2560x1440@30fps，副流应为 1280x720@30fps。
- 用 `ffplay stream_chn0.h265` 播放，目视检查 ROI/qpmap/mosaic/intra_refresh 等高级特性的效果是否生效：ROI 区域应明显比背景清晰，mosaic 区域应被马赛克化，intra_refresh 模式下码流应在丢包后快速恢复。
- 对照顶层 `readme.txt` 的 DDR 限制清单，确认 case 6/7/8/9/10 在 Hi3516CV610_10B 与 Hi3516CV608 上不应运行；若误运行应直接报错退出而非产生错误码流。
- 切换 RC 模式后可用 `ffprobe` 观察码率曲线：CBR 应保持恒定，VBR 应随场景波动，FIXQP 应保持 QP 恒定；ABR/AVBR/CVBR/QVBR 各有侧重，可对照官方 RC 文档进一步分析。
- 双流 case（如 case 0）应同时生成 `stream_chn0.h265` 与 `stream_chn1.h264`，两路时间戳应同步，副流分辨率应为主线的一半左右。
- case 4 SVAC3 输出的 `.svac3` 文件需要专用播放器（如海思 SVAC3 解码工具）才能播放，`ffplay` 默认不支持该格式，但可用 `ffprobe` 查看 NAL 头信息确认文件有效。
- case 5 inner scale 应确认 VENC 内部缩放后分辨率与预期一致，且帧率不因跳过 VPSS 而异常提升。
- 高级 case（6/7/8/9/10）在支持 DDR 上运行后，应通过 `cat /proc/umap/venc` 观察编码器内部状态，确认 qpmap/roimap/mosaic 等特性确实生效，而非仅落盘了码流但特性未启用。
