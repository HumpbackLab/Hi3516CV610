# spi_lcd 快速入门

## 1. 概述与作用

本样例演示 Hi3516CV610 通过 SPI 接口把视频流送到外接 SPI LCD 屏上显示的完整流程，覆盖两条典型数据通路：

> case 0 ：sensor输入，走 sensor→VI→VPSS→IVE→SPI LCD 的实时采集链路
>
> case 1 ：灌码流输入，走 H.265 文件→FFmpeg→VDEC→SPI LCD 的解码回放链路

两条链路最终都通过 `ot_spi_dma_transfer.ko` 提供的 SPI DMA 通道把 RGB565 像素送到 LCD 屏，并通过 TE（Tear-Effect）信号做帧同步，避免撕裂。



此样例需要参考[《Hi3516CV610 硬件设计用户指南（QFN）》](https://gitcode.com/HiSpark/Hi3516CV610/blob/main/docs/zh-CN/hardware-guide/%E5%8D%95%E6%9D%BF/Hi3516CV610%20%E7%A1%AC%E4%BB%B6%E8%AE%BE%E8%AE%A1%E7%94%A8%E6%88%B7%E6%8C%87%E5%8D%97%EF%BC%88QFN%EF%BC%89/Hi3516CV610%20%E7%A1%AC%E4%BB%B6%E8%AE%BE%E8%AE%A1%E7%94%A8%E6%88%B7%E6%8C%87%E5%8D%97%EF%BC%88QFN%EF%BC%89.md)搭建硬件环境，lcd屏幕管脚与单板连接管脚对应关系如[表1](#table7551151173711)所示：

**表 1**  硬件环境搭建适配

<a name="table7551151173711"></a>

<table><thead align="left"><tr id="row1855121153710"><th class="cellrowborder" valign="top" width="30.103010301030103%" id="mcps1.2.4.1.1"><p id="p161341422103717"><a name="p161341422103717"></a><a name="p161341422103717"></a>PIN</p>
</th>
<th class="cellrowborder" valign="top" width="26.042604260426046%" id="mcps1.2.4.1.2"><p id="p181341822163713"><a name="p181341822163713"></a><a name="p181341822163713"></a>LCD模组端</p>
</th>
<th class="cellrowborder" valign="top" width="43.85438543854385%" id="mcps1.2.4.1.3"><p id="p181344229377"><a name="p181344229377"></a><a name="p181344229377"></a>接主板</p>
</th>
</tr>
</thead>
<tbody><tr id="row175521211183710"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p15135112211372"><a name="p15135112211372"></a><a name="p15135112211372"></a>1</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p181351522103713"><a name="p181351522103713"></a><a name="p181351522103713"></a>VDD-2.8V</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p20135622143718"><a name="p20135622143718"></a><a name="p20135622143718"></a>主板连接Sensor板后，接到Sensor板2.8V</p>
</td>
</tr>
<tr id="row145521611143713"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p313532203716"><a name="p313532203716"></a><a name="p313532203716"></a>2</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p6135132243716"><a name="p6135132243716"></a><a name="p6135132243716"></a>GND</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p1135422183715"><a name="p1135422183715"></a><a name="p1135422183715"></a>GND</p>
</td>
</tr>
<tr id="row655241116374"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p1513518226377"><a name="p1513518226377"></a><a name="p1513518226377"></a>3</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p21355228370"><a name="p21355228370"></a><a name="p21355228370"></a>RST</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p61351922173719"><a name="p61351922173719"></a><a name="p61351922173719"></a>GPIO6_5，复用为GPIO，RST信号接到R814</p>
</td>
</tr>
<tr id="row17552161193714"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p14135132233715"><a name="p14135132233715"></a><a name="p14135132233715"></a>4</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p1013517221377"><a name="p1013517221377"></a><a name="p1013517221377"></a>CS</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p1113502283720"><a name="p1113502283720"></a><a name="p1113502283720"></a>GPIO7_0，复用为SPI0_CSN，下件R802和R803、R848</p>
</td>
</tr>
<tr id="row2552161193718"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p1135132263720"><a name="p1135132263720"></a><a name="p1135132263720"></a>5</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p1013511229372"><a name="p1013511229372"></a><a name="p1013511229372"></a>GND</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p213552215376"><a name="p213552215376"></a><a name="p213552215376"></a>GND</p>
</td>
</tr>
<tr id="row195531211133710"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p9135422113714"><a name="p9135422113714"></a><a name="p9135422113714"></a>6</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p8135172220375"><a name="p8135172220375"></a><a name="p8135172220375"></a>SCL</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p51351922183718"><a name="p51351922183718"></a><a name="p51351922183718"></a>GPIO6_7，复用为SPI0_SCLK，下件R845和R803、R807</p>
</td>
</tr>
<tr id="row1655381113372"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p1513542293710"><a name="p1513542293710"></a><a name="p1513542293710"></a>7</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p9135202214374"><a name="p9135202214374"></a><a name="p9135202214374"></a>GND</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p12135152293713"><a name="p12135152293713"></a><a name="p12135152293713"></a>GND</p>
</td>
</tr>
<tr id="row145532112372"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p10135182219377"><a name="p10135182219377"></a><a name="p10135182219377"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p71351222153710"><a name="p71351222153710"></a><a name="p71351222153710"></a>SDA</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p11135152212373"><a name="p11135152212373"></a><a name="p11135152212373"></a>GPIO6_6，复用为SPI0_SDO，下件R805和R806</p>
</td>
</tr>
<tr id="row855331116371"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p1213520224379"><a name="p1213520224379"></a><a name="p1213520224379"></a>9</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p1213552203712"><a name="p1213552203712"></a><a name="p1213552203712"></a>GND</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p11135142217379"><a name="p11135142217379"></a><a name="p11135142217379"></a>GND</p>
</td>
</tr>
<tr id="row4553101115376"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p413516229371"><a name="p413516229371"></a><a name="p413516229371"></a>10</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p171351822173710"><a name="p171351822173710"></a><a name="p171351822173710"></a>TE</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p1913542243714"><a name="p1913542243714"></a><a name="p1913542243714"></a>GPIO7_1，复用为GPIO，下件R846和R847</p>
</td>
</tr>
<tr id="row2055471153712"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p913511221375"><a name="p913511221375"></a><a name="p913511221375"></a>11</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p113517226372"><a name="p113517226372"></a><a name="p113517226372"></a>RS</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p111351822193718"><a name="p111351822193718"></a><a name="p111351822193718"></a>GPIO7_3，复用为GPIO，下件R3和R4</p>
</td>
</tr>
<tr id="row195541115371"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p613582263712"><a name="p613582263712"></a><a name="p613582263712"></a>12</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p131361122103717"><a name="p131361122103717"></a><a name="p131361122103717"></a>K</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p413642263710"><a name="p413642263710"></a><a name="p413642263710"></a>接4.3Ω电阻到地</p>
</td>
</tr>
<tr id="row105541711103710"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p13136132203711"><a name="p13136132203711"></a><a name="p13136132203711"></a>13</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p3136182210376"><a name="p3136182210376"></a><a name="p3136182210376"></a>A</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p01365225376"><a name="p01365225376"></a><a name="p01365225376"></a>接到主板3.3V</p>
</td>
</tr>
<tr id="row8554141163720"><td class="cellrowborder" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p11136172223718"><a name="p11136172223718"></a><a name="p11136172223718"></a>14</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p71361122123717"><a name="p71361122123717"></a><a name="p71361122123717"></a>IOVCC</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p1513662263711"><a name="p1513662263711"></a><a name="p1513662263711"></a>接到主板1.8V</p>
</td>
</tr>
<tr id="row115542110374"><td class="cellrowborder" rowspan="5" valign="top" width="30.103010301030103%" headers="mcps1.2.4.1.1 "><p id="p131361422183720"><a name="p131361422183720"></a><a name="p131361422183720"></a>Sensor配置</p>
</td>
<td class="cellrowborder" valign="top" width="26.042604260426046%" headers="mcps1.2.4.1.2 "><p id="p713616228372"><a name="p713616228372"></a><a name="p713616228372"></a>GPIO7_2</p>
</td>
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p713632213716"><a name="p713632213716"></a><a name="p713632213716"></a>复用为Sensor0_rstn,上件R801</p>
</td>
</tr>
<tr id="row18555151123716"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p19136822103718"><a name="p19136822103718"></a><a name="p19136822103718"></a>GPIO6_4</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p413672216376"><a name="p413672216376"></a><a name="p413672216376"></a>复用为Sensor0_clk</p>
</td>
</tr>
<tr id="row1555531115377"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p11136622133718"><a name="p11136622133718"></a><a name="p11136622133718"></a>GPIO0_7</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p113615228377"><a name="p113615228377"></a><a name="p113615228377"></a>复用为I2C0_SDA，用于配置Sensor，上件R1106，下件R1119</p>
</td>
</tr>
<tr id="row75554116375"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p161361122113713"><a name="p161361122113713"></a><a name="p161361122113713"></a>GPIO0_6</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p613614227374"><a name="p613614227374"></a><a name="p613614227374"></a>复用为I2C0_SCL，用于配置Sensor，上件R1105，下件R1120</p>
</td>
</tr>
<tr id="row19555141183717"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p6136142219374"><a name="p6136142219374"></a><a name="p6136142219374"></a>跳线帽</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p2136162203715"><a name="p2136162203715"></a><a name="p2136162203715"></a>J1302接跳线帽</p>
</td>
</tr>
</tbody>
</table>




专业名词与缩写：

> - SPI — Serial Peripheral Interface，串行外设接口，用于把像素数据发送到 LCD
> - LCD — Liquid Crystal Display，液晶显示屏
> - DC — Data/Command，LCD 数据/命令切换引脚（表中RS即DC引脚）
> - TE — Tear-Effect，LCD tear-effect GPIO 信号，用于帧同步
> - IVE — Intelligent Video Engine，海思硬件 CV 加速器，本样例用于 YUV→RGB CSC
> - CSC — Color Space Conversion，NV12→RGB888 通过 `hi_mpi_ive_csc` 完成
> - NEON — ARM SIMD 指令集，软件 BGR888→RGB565 转换
> - VDEC — Video DECoder，H.265 解码
> - H.265/HEVC — 输入流编码格式
> - VB — Video Buffer pool，视频缓存池
> - VPSS — Video Process Sub-System，sensor 帧旋转/缩放
> - VENC — Video ENCoder
> - VI — Video Input，sensor→ISP→VPSS
> - DMA — Direct Memory Access，SPI 上的 `ot_spi_dma_transfer.ko`



## 2. 执行准备

在编译本样例之前，请参照[Hi3516CV610环境搭建指南](https://gitcode.com/HiSpark/Hi3516CV610/blob/main/docs/zh-CN/get-started/%E7%8E%AF%E5%A2%83%E6%90%AD%E5%BB%BA/%E7%8E%AF%E5%A2%83%E6%90%AD%E5%BB%BA%E6%8C%87%E5%8D%97.md)和[快速上手指南](https://gitcode.com/HiSpark/Hi3516CV610/blob/main/docs/zh-CN/get-started/%E5%BF%AB%E9%80%9F%E5%90%AF%E5%8A%A8/%E5%BF%AB%E9%80%9F%E4%B8%8A%E6%89%8B%E6%8C%87%E5%8D%97.md)完成编译环境的搭建。

### 2.1 编译

1、在FFmpeg官网下载ffmpeg-7.1.tar.gz软件包, 存到目录 open_source/ffmpeg/ffmpeg-7.1.tar.gz。

2、进入样例目录执行 make 即可完成编译：

```shell
cd examples/mpp/spi_lcd && make
```

编译成功之后，在当前目录下会生成一个`sample_spi_lcd`的可执行文件，可以放社区支持的开发板上运行。



### 2.2 加载公共驱动

ko加载脚本位于 `output/mpp/ko/load_ko`，有两个脚本，`load3516cv610_20s`和`load3516cv610_20s_debug`。区别为`load3516cv610_20s_debug`脚本会打开 `logmpp_show=1`（日志记录）、`proc_show=1`（proc信息打印），并将 `mem_process_isolation` 置为 0（不启用进程间mmz隔离）。

由于当前版本不支持进程间mmz隔离，因此需要在`load3516cv610_20s`脚本中将 `mem_process_isolation` 置为 0或者使用`load3516cv610_20s_debug`脚本，此处以`load3516cv610_20s_debug`脚本为例，20s内存大小为128MB，默认分配为 32MB OS、96MB MMZ，加载命令为：

```
./load3516cv610_20s_debug -i
```

如果需要调整os和mmz的大小，需要参考[《内存布局调整指南》](https://gitcode.com/HiSpark/Hi3516CV610/blob/main/docs/zh-CN/samples/%E8%B0%83%E8%AF%95%E8%B0%83%E4%BC%98/BSP/%E5%86%85%E5%AD%98%E5%B8%83%E5%B1%80%E8%B0%83%E6%95%B4%E6%8C%87%E5%8D%97/%E5%86%85%E5%AD%98%E5%B8%83%E5%B1%80%E8%B0%83%E6%95%B4%E6%8C%87%E5%8D%97.md)对内存大小进行调整。

> 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，这些ko已经打包到文件系统中，烧录到单板上后位于`/ko`目录下，在系统启动后会自动加载这些ko。



### 2.3 配置管脚复用

加载完公共驱动后，接下来需要配置管脚复用，使 sensor 能够正常工作：

```bash
bspmm 0x11130034 0x1233
bspmm 0x11130030 0x1233
```



### 2.4 加载LCD屏相关驱动

配置完管脚复用后，最后还需要加载LCD屏相关的ko，主要有：

1. LCD 屏 peripheral 驱动 `spi_xxx.ko` ： 具体 ko 名因屏型号而异，由屏厂提供，[这里](https://gitcode.com/HiSpark/hi_aiot_solution_adapter/tree/master/drivers/lcd)已经提供了一部分LCD屏幕驱动源码。
2. DMA驱动`ot_spi_dma_transfer.ko`： 位于 `out/ko/`下，使用insmod加载即可。
2. 按顺序先加载 `spi_xxx.ko`, 然后加载 `ot_spi_dma_transfer.ko`。



### 2.5 运行时依赖

在运行样例前，需要提前准备：

- 硬件：参考[《Hi3516CV610 硬件设计用户指南（QFN）》](https://gitcode.com/HiSpark/Hi3516CV610/blob/main/docs/zh-CN/hardware-guide/%E5%8D%95%E6%9D%BF/Hi3516CV610%20%E7%A1%AC%E4%BB%B6%E8%AE%BE%E8%AE%A1%E7%94%A8%E6%88%B7%E6%8C%87%E5%8D%97%EF%BC%88QFN%EF%BC%89/Hi3516CV610%20%E7%A1%AC%E4%BB%B6%E8%AE%BE%E8%AE%A1%E7%94%A8%E6%88%B7%E6%8C%87%E5%8D%97%EF%BC%88QFN%EF%BC%89.md)，保证lcd屏幕管脚与单板连接管脚对应。同时保证引脚复用配置正确：在 `sysconfig` 中配置 SPI_SCL/SPI_MISO/SPI_CSN/DC/TE 引脚到 LCD 屏对应的 GPIO 功能，否则 SPI 时钟与数据/命令切换、TE 帧同步无法工作。

- 指定运行时依赖的so库路径

  MPP样例依赖的so库位于`soc/libs/musl`下，需要将该目录下的so库拷贝到开发板上（或将这些so库所在的目录挂载到开发板上），并指定运行时依赖库的环境变量，假设这些so库位于`/mnt/libs/`，执行如下命令：

  ```shell
  export LD_LIBRARY_PATH=/mnt/libs/:$LD_LIBRARY_PATH
  ```

  > 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，这些so库已经打包到文件系统中，烧录到单板上后位于`/usr/lib`目录下，该目录是系统默认搜索目录，不需要执行`export LD_LIBRARY_PATH`命令去指定。

- 启动MPP服务

  当前MPP媒体模块处于用户态，通过一个独立进程提供相关接口的调用服务，该进程位于`examples/mpp/sdk_server`下，执行如下命令即可生成`sdk_server`可执行文件：

  ```shell
  cd examples/mpp/sdk_server && make
  ```

  在单板上执行`./sdk_server &`即可启动MPP服务。

  > 1. sdk_server同样依赖`soc/libs/musl`下的so库，因此也需要参照上述`export LD_LIBRARY_PATH`指定路径；
  > 2. 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，sdk_server进程已经打包到文件系统中，烧录到单板上后位于`/usr/bin`目录下，并在系统启动时会自动启动sdk_server。

- 样例运行时候需要的资源文件

  case 1（H.265 解码）依赖 `examples/mpp/spi_lcd/input.h265`（248KB H.265 样例流），缺失时 FFmpeg/VDEC 打开失败，程序异常退出。



### 2.6 运行样例

调用语法：`./sample_spi_lcd <index>`。启动后程序交互式提示用户选择 VI/VPSS 模式（0=ONLINE/ONLINE，1=ONLINE/OFFLINE，2=OFFLINE/ONLINE，3=OFFLINE/OFFLINE）。可以执行`./sample_spi_lcd -h`查看用法。



## 3. 支持的 Case 列表

对完整 2 个 case 说明如下：

### 3.1 case 0 sensor in  -> spi lcd

对接 SENSOR，启动 VI→VPSS→IVE CSC→NEON RGB565→SPI DMA 数据流通路。

#### 调用命令

```shell
./sample_spi_lcd 0
```

会出现VI/VPSS在线/离线模式选择，如下提示，根据实际需要进行选择即可。

```shell
vi vpss mode list: 
    (0) VI_ONLINE_VPSS_ONLINE
    (1) VI_ONLINE_VPSS_OFFLINE
    (2) VI_OFFLINE_VPSS_ONLINE
    (3) VI_OFFLINE_VPSS_OFFLINE
please select mode:
```

实时 sensor 采集，旋转 270° 显示，按回车停止。

##### 输出文件

- LCD 屏显示 sensor 实时画面（旋转 270°）

- 首帧额外 dump：`rgb565`（大小 = width*height*2 字节，RGB565 原始像素），文件位于样例的运行目录。

##### 控制台日志

正常序列：

```
Saving video stream .....
sum cost X, spi_send_cnt:Y, every frame cost Z, average frame rate Nfps   # 每 50 帧打印一次
program exit normally!   # 绿色
```

异常时显示红色 `program exit abnormally!`。

##### 正确性判断

1. LCD 屏有画面（sensor 画面），无明显撕裂（TE 同步生效）。
2. `rgb565` 文件存在且大小 = width*height*2 字节。
3. 每 50 帧日志中 `average frame rate` 接近屏 TE 帧率（一般 30~60fps），`spi_send_cnt` 持续递增。
4. 按回车后程序正常退出，日志显示绿色 `program exit normally!`。

#### 数据流

**图 1** **数据流程**<a name="fig142018488147"></a>  
![](figures/数据流程.png "数据流程")



### 3.2 case 1 stream in  -> spi lcd

启动 input.h265→FFmpeg/H.265 VDEC→SPI LCD 数据流通路。

#### 调用命令

```shell
./sample_spi_lcd 1
```

解码本地 H.265 文件后推送 LCD，按回车停止。

##### 输出文件

- LCD 屏显示 H.265 解码视频。

- 首帧额外 dump：`rgb565`（大小 = width*height*2 字节，RGB565 原始像素），文件位于样例的运行目录。

##### 控制台日志

正常序列：

```
Saving video stream .....
sum cost X, spi_send_cnt:Y, every frame cost Z, average frame rate Nfps   # 每 50 帧打印一次
program exit normally!   # 绿色
```

异常时显示红色 `program exit abnormally!`。

##### 正确性判断

1. LCD 屏有画面（H.265 解码画面），无明显撕裂（TE 同步生效）。
2. `rgb565` 文件存在且大小 = width*height*2 字节。
3. 每 50 帧日志中 `average frame rate` 接近屏 TE 帧率（一般 30~60fps），`spi_send_cnt` 持续递增。
4. 按回车后程序正常退出，日志显示绿色 `program exit normally!`。

#### 数据流

**图 2** **数据流程**<a name="fig142018488147"></a>  
![](figures/数据流程.png "数据流程")

