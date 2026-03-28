# 前言<a name="ZH-CN_TOPIC_0000002557119019"></a>

**概述<a name="section143mcpsimp"></a>**

本文档主要介绍在Hi3516CV610单板上如何移植和烧写U-boot（Hi3516CV610单板的Bootloader）的相关操作及如何使用ARM调试工具。

>![](public_sys-resources/icon-note.gif) **说明：** 
>本文仅支持musl库工具链arm-openeuler-linux-gnueabi-gcc
>本文描述以Hi3516CV610为例，无特殊说明，Hi3516CV608的描述与Hi3516CV610一致。

**产品版本<a name="section146mcpsimp"></a>**

与本文档相对应的产品版本如下。

<a name="table149mcpsimp"></a>
<table><thead align="left"><tr id="row154mcpsimp"><th class="cellrowborder" valign="top" width="32%" id="mcps1.1.3.1.1"><p id="p156mcpsimp"><a name="p156mcpsimp"></a><a name="p156mcpsimp"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68%" id="mcps1.1.3.1.2"><p id="p158mcpsimp"><a name="p158mcpsimp"></a><a name="p158mcpsimp"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row14518172164117"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row11858756132710"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p10858185642717"><a name="p10858185642717"></a><a name="p10858185642717"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p15859165616276"><a name="p15859165616276"></a><a name="p15859165616276"></a>V610</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section165mcpsimp"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师

**修订记录<a name="section171mcpsimp"></a>**

修订记录累积了每次文档更新的说明。最新版本的文档包含以前所有文档版本的更新内容。

<a name="table1557726816410"></a>
<table><thead align="left"><tr id="row2942532716410"><th class="cellrowborder" valign="top" width="20.72%" id="mcps1.1.4.1.1"><p id="p3778275416410"><a name="p3778275416410"></a><a name="p3778275416410"></a><strong id="b5687322716410"><a name="b5687322716410"></a><a name="b5687322716410"></a>文档版本</strong></p>
</th>
<th class="cellrowborder" valign="top" width="23.77%" id="mcps1.1.4.1.2"><p id="p5627845516410"><a name="p5627845516410"></a><a name="p5627845516410"></a><strong id="b5800814916410"><a name="b5800814916410"></a><a name="b5800814916410"></a>发布日期</strong></p>
</th>
<th class="cellrowborder" valign="top" width="55.510000000000005%" id="mcps1.1.4.1.3"><p id="p2382284816410"><a name="p2382284816410"></a><a name="p2382284816410"></a><strong id="b3316380216410"><a name="b3316380216410"></a><a name="b3316380216410"></a>修改说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row7388166201812"><td class="cellrowborder" valign="top" width="20.72%" headers="mcps1.1.4.1.1 "><p id="p33881562188"><a name="p33881562188"></a><a name="p33881562188"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="23.77%" headers="mcps1.1.4.1.2 "><p id="p45591891812"><a name="p45591891812"></a><a name="p45591891812"></a>2026-03-20</p>
</td>
<td class="cellrowborder" valign="top" width="55.510000000000005%" headers="mcps1.1.4.1.3 "><p id="p12395107189"><a name="p12395107189"></a><a name="p12395107189"></a>第1次临时版本发布</p>
</td>
</tr>
</tbody>
</table>

# 概述<a name="ZH-CN_TOPIC_0000002525999154"></a>



## 概述<a name="ZH-CN_TOPIC_0000002557238985"></a>

Hi3516CV610单板的Bootloader采用gsl进行ddr初始化后启动U-boot方式。当选用的外围芯片的型号与单板上外围芯片的型号不同时，需要修改gsl使用的寄存器表格配置文件，主要包括存储器配置、管脚复用。

## U-boot目录结构<a name="ZH-CN_TOPIC_0000002557119021"></a>

U-boot的主要目录结构如[表1](#_Ref138244663)所示，详细目录说明请阅读U-boot目录下的README文档。

**表 1**  U-boot的主要目录结构

<a name="_Ref138244663"></a>
<table><thead align="left"><tr id="row206mcpsimp"><th class="cellrowborder" valign="top" width="41%" id="mcps1.2.3.1.1"><p id="p208mcpsimp"><a name="p208mcpsimp"></a><a name="p208mcpsimp"></a>目录名</p>
</th>
<th class="cellrowborder" valign="top" width="59%" id="mcps1.2.3.1.2"><p id="p210mcpsimp"><a name="p210mcpsimp"></a><a name="p210mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row212mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p214mcpsimp"><a name="p214mcpsimp"></a><a name="p214mcpsimp"></a>arch</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p216mcpsimp"><a name="p216mcpsimp"></a><a name="p216mcpsimp"></a>各种芯片架构的相关代码、U-boot入口代码。</p>
</td>
</tr>
<tr id="row217mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p219mcpsimp"><a name="p219mcpsimp"></a><a name="p219mcpsimp"></a>board</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p221mcpsimp"><a name="p221mcpsimp"></a><a name="p221mcpsimp"></a>各种单板的相关代码，主要包括存储器驱动等。</p>
</td>
</tr>
<tr id="row222mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p224mcpsimp"><a name="p224mcpsimp"></a><a name="p224mcpsimp"></a>board/vendor/hi3516cv610</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p226mcpsimp"><a name="p226mcpsimp"></a><a name="p226mcpsimp"></a>Hi3516CV610单板相关代码。</p>
</td>
</tr>
<tr id="row227mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p229mcpsimp"><a name="p229mcpsimp"></a><a name="p229mcpsimp"></a>arch/xxx/lib</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p231mcpsimp"><a name="p231mcpsimp"></a><a name="p231mcpsimp"></a>各种体系结构的相关代码，如ARM、MIPS的通用代码。</p>
</td>
</tr>
<tr id="row232mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p234mcpsimp"><a name="p234mcpsimp"></a><a name="p234mcpsimp"></a>include</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p236mcpsimp"><a name="p236mcpsimp"></a><a name="p236mcpsimp"></a>头文件。</p>
</td>
</tr>
<tr id="row237mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p239mcpsimp"><a name="p239mcpsimp"></a><a name="p239mcpsimp"></a>include/configs</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p241mcpsimp"><a name="p241mcpsimp"></a><a name="p241mcpsimp"></a>各种单板的配置文件。</p>
</td>
</tr>
<tr id="row242mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p244mcpsimp"><a name="p244mcpsimp"></a><a name="p244mcpsimp"></a>common</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p246mcpsimp"><a name="p246mcpsimp"></a><a name="p246mcpsimp"></a>各种功能（命令）实现文件。</p>
</td>
</tr>
<tr id="row247mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p249mcpsimp"><a name="p249mcpsimp"></a><a name="p249mcpsimp"></a>drivers</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p251mcpsimp"><a name="p251mcpsimp"></a><a name="p251mcpsimp"></a>网口、Flash、串口等的驱动代码。</p>
</td>
</tr>
<tr id="row252mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p254mcpsimp"><a name="p254mcpsimp"></a><a name="p254mcpsimp"></a>net</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p256mcpsimp"><a name="p256mcpsimp"></a><a name="p256mcpsimp"></a>网络协议实现文件。</p>
</td>
</tr>
<tr id="row257mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p259mcpsimp"><a name="p259mcpsimp"></a><a name="p259mcpsimp"></a>fs</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p261mcpsimp"><a name="p261mcpsimp"></a><a name="p261mcpsimp"></a>文件系统实现文件。</p>
</td>
</tr>
<tr id="row262mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p264mcpsimp"><a name="p264mcpsimp"></a><a name="p264mcpsimp"></a>product/update</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p266mcpsimp"><a name="p266mcpsimp"></a><a name="p266mcpsimp"></a>SD卡升级、USB升级功能实现</p>
</td>
</tr>
<tr id="row267mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p269mcpsimp"><a name="p269mcpsimp"></a><a name="p269mcpsimp"></a>product/ot_osd</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p271mcpsimp"><a name="p271mcpsimp"></a><a name="p271mcpsimp"></a>dec、hdmi接口、vo、mipi功能实现</p>
</td>
</tr>
<tr id="row272mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p274mcpsimp"><a name="p274mcpsimp"></a><a name="p274mcpsimp"></a>product/i2c</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p276mcpsimp"><a name="p276mcpsimp"></a><a name="p276mcpsimp"></a>i2c功能实现文件</p>
</td>
</tr>
<tr id="row277mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p279mcpsimp"><a name="p279mcpsimp"></a><a name="p279mcpsimp"></a>product/security_subsys</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p281mcpsimp"><a name="p281mcpsimp"></a><a name="p281mcpsimp"></a>安全模块功能实现文件</p>
</td>
</tr>
<tr id="row282mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.3.1.1 "><p id="p284mcpsimp"><a name="p284mcpsimp"></a><a name="p284mcpsimp"></a>product/tzasc</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.2.3.1.2 "><p id="p286mcpsimp"><a name="p286mcpsimp"></a><a name="p286mcpsimp"></a>tzasc 接口</p>
</td>
</tr>
</tbody>
</table>

# 移植U-boot<a name="ZH-CN_TOPIC_0000002557238983"></a>






## U-boot硬件环境<a name="ZH-CN_TOPIC_0000002557238981"></a>

Hi3516CV610 DMEB板上的外围设备包括DDR SDRAM、eMMC、SPI Nor Flash和SPI-NAND Flash。

## 编译U-boot<a name="ZH-CN_TOPIC_0000002526159100"></a>

当所有移植步骤完成后，就可以编译U-boot，进入u-boot源码目录，操作如下：

1.  拷贝配置文件

    ```
    cp configs/hi3516cv610_defconfig .config
    ```

2.  配置编译环境

    ```
    make ARCH=arm CROSS_COMPILE=arm-openeuler-linux-gnueabi- menuconfig
    ```

3.  编译U-boot

    ```
    make ARCH=arm CROSS_COMPILE=arm-openeuler-linux-gnueabi- -j 20
    ```

    编译成功后，将在U-boot目录下生成u-boot.bin。

4.  生成本地gzip工具

    进入open\_source/gzip目录，执行：

    make

5.  进入u-boot源码目录，拷贝gzip工具至uboot目录，权限修改为可执行

    ```
    cp ../../gzip/bin/gzip arch/arm/cpu/armv7/hi3516cv610/hw_compressed/ -rf
    chmod +x arch/arm/cpu/armv7/hi3516cv610/hw_compressed/gzip
    ```

6.  编译生成u-boot-hi3516cv610.bin

    ```
    make ARCH=arm CROSS_COMPILE=arm-openeuler-linux-gnueabi- u-boot-z.bin
    ```

    编译成功后，将在U-boot目录下生成u-boot-hi3516cv610.bin

    >![](public_sys-resources/icon-notice.gif) **须知：** 
    >这一步生成的u-boot-hi3516cv610.bin不包含DDR初始化表格，无法直接烧写至DDR运行，并不是最终在单板上执行的U-boot镜像。

## 配置DDR存储器<a name="ZH-CN_TOPIC_0000002526159098"></a>

在Windows下打开SDK中的“bsp/tools/pc/boot\_tools/”目录下的配置表格。当选用不同的DDR SDRAM时，需要针对不同器件的特性，对配置工作表中的DDR相关标签页进行修改。

## 配置管脚复用<a name="ZH-CN_TOPIC_0000002525999152"></a>

如果管脚复用有变化，还需要对配置表格中的管脚复用相关标签页进行修改。

## 生成最终使用的U-boot镜像<a name="ZH-CN_TOPIC_0000002557119023"></a>

U-boot镜像生成步骤如下：

1.  完成配置表格的修改后，保存表格。
2.  单击表格第一个标签页上的按钮【Generate reg bin file】或者使用regbin工具（详细使用方法请先解压RegBin-X.X.X.tgz, 参考解压后的readme：bsp/tools/pc/boot\_tools/regbin/readme\_xxx.txt），**生成临时文件reg\_info.bin**。
3.  进入bsp/目录，执行以下操作来制作非安全镜像：

    ```
    cd components/
    cd gsl
    make clean
    make CHIP=hi3516cv610
    cd ../../
    cp components/gsl/pub/gsl.bin ./tools/pc/image_tool/input
    cp ../../../../open_source/u-boot/u-boot-2022.07/u-boot-hi3516cv610.bin ./tools/pc/image_tool/input/u-boot-original.bin
    cp tools/pc/boot_tools/reg_info.bin ./tools/pc/image_tool/input
    cd tools/pc/image_tool
    python oem/oem_quick_build.py
    （执行该步骤前需要先确认image_tool/oem/quick_build_config.json中默认适配项与input目录中文件名是否一致，不一致请适配一致后再执行该步骤，否则会因找不到文件报错）
    ```

    tools/pc/image\_tool/image/oem/下生成的boot\_image.bin即为“非安全启动”能在单板上运行的uboot 镜像。

# 烧写U-boot<a name="ZH-CN_TOPIC_0000002557119015"></a>





## 概述<a name="ZH-CN_TOPIC_0000002525999144"></a>

如果待移植单板中已有U-boot运行，则可以通过串口或网口与服务器连接，直接更新U-boot。

如果是第一次烧写，则需要使用ToolPlatform或者DS-5工具进行烧写。由于芯片特性，在使用DS-5时必须要对存储器和芯片进行初始化。在Hi3516CV610 SDK中提供了相应的初始化脚本，当选用了不同的外围芯片，则需要重新配置初始化脚本才能使用。

## 通过bootrom工具烧写U-boot<a name="ZH-CN_TOPIC_0000002526159088"></a>

具体操作方式请参考《BurnTool工具使用指南》。

## Flash的U-boot烧写方法<a name="ZH-CN_TOPIC_0000002525999148"></a>



### SPI -Nor Flash烧写方法<a name="ZH-CN_TOPIC_0000002526159096"></a>

SPI-Nor Flash烧写方法如下：

1.  在内存中运行起来之后在超级终端中输入：

    ```
    # mw.b <ddr_addr> 0xff 0x80000      /* 对内存初始化*/
    # tftp <ddr_addr> boot_image.bin     /*U-boot下载到内存*/
    # sf probe 0                      /*探测并初始化SPI-Nor flash*/
    # sf erase 0x0 0x80000              /*擦除 512k大小*/
    # sf write <ddr_addr> 0x0 0x80000  /*从内存写入SPI-Nor Flash*/
    ```

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >Hi3516CV610平台的<ddr\_addr\>可用地址0x41000000。

2.  上述步骤操作完成后，重启系统可以看到U-boot烧写成功。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>在当前版本，使用sf lock 可以对SPI Nor Flash进行块保护（Blocks Protect）。如果对SPI Nor Flash的某个块进行了块保护，这个块就变成只读，运行擦除和写命令都不会生效，而且掉电并不能失效块保护。在这种情况下，只有在执行sf lock 0命令，解除块保护之后，SPI Nor Flash擦除和写操作才会起作用。详见[SPI-Nor块保护命令](SPI-Nor块保护命令.md)章节。

### SPI-Nand Flash烧写方法<a name="ZH-CN_TOPIC_0000002526159090"></a>

SPI-Nand Flash烧写方法如下：

1.  在内存中运行起来之后在超级终端中输入：

    ```
    # nand erase 0 0x80000              /*擦除512k大小*/
    # mw.b <ddr_addr> 0xff 0x80000         /* 对内存初始化*/
    # tftp <ddr_addr> boot_image.bin     /*U-boot下载到内存*/
    # nand write <ddr_addr> 0 0x80000 /*从内存写入NAND Flash*/
    ```

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >Hi3516CV610平台的<ddr\_addr\>可用地址0x41000000。

2.  重启系统可以看到U-boot烧写成功。

## eMMC的U-boot烧写方法<a name="ZH-CN_TOPIC_0000002526159094"></a>

eMMC烧写方法如下：

1.  在内存中运行起来之后在超级终端中输入：

    ```
    # mw.b <ddr_addr> 0xff 0x80000               /* 对内存初始化*/
    # tftp <ddr_addr> boot_image.bin    /*U-boot下载到内存*/
    # mmc write 0 <ddr_addr> 0 0x400   /*从内存写入eMMC*/
    ```

    >![](public_sys-resources/icon-note.gif) **说明：** 
    ><ddr\_addr\>可用地址0x41000000。
    >mmc write命令说明：
    >格式：mmc write  <device num\>  addr  blk\#  cnt
    >参数：
    >-   <device num\>：设备号
    >-   addr：源地址
    >-   blk\#：目的地址的块序号
    >-   cnt：块的数目，块大小为512字节

2.  重启系统可以看到U-boot烧写成功。

# 附录<a name="ZH-CN_TOPIC_0000002557119017"></a>



## u-boot命令说明<a name="ZH-CN_TOPIC_0000002557238977"></a>




### 开启SPI-Nor块保护功能<a name="ZH-CN_TOPIC_0000002557238975"></a>

u-boot默认是不支持SPI-Nor块保护功能，若需要开启SPI-Nor块保护功能，需要进入menuconfig下进行配置，配置方法如下。

1.  menuconfig下先进入Device Drivers标签，然后再进入MTD Support 标签。
2.  再进入SPI Flash Support标签，把块保护选项选中并保存。

    ```
    Device Drivers  --->
       MTD Support  ---> 
           SPI Flash Support  --->
               [*]   Spi Nor Device BP(Block Protect) Support
    ```

### SPI-Nor块保护命令<a name="ZH-CN_TOPIC_0000002525999142"></a>

常用的SPI Nor Flash上都提供了块保护位（Block Protect：以下简称BP）来保护数据安全。

通过设置状态寄存器（Status Register：以下简称SR）中的BP0、BP1、BP2、BP3（某些厂家的芯片没有BP3或者存在BP4）几个Bit为1\(使能状态\)，使器件中某些对应的块进入写保护状态，这些BP位为非易失性位（Non-volatile Bit），设置之后可以掉电保持之前状态。

有的厂商还提供了对块保护锁定方向的设置，可以设置保护的块从器件顶部Top开始还是从器件底部Bottom开始。通过设置配置寄存器（Config Register: 以下简称CR）中的TBPROT位（某些厂家的芯片TBPROT位位于SR）设置写保护锁定起始地址是从低地址（Bottom）还是从高地址（Top）开始。通常这个设置位属于OTP（One-Time Programmable）类型，默认状态为0：BP开始于Top部（高地址），一旦状态被设置为1： BP开始于Bottom（低地址），且将无法更改。

根据实际应用，我们控制器从初始化开始就将TBPROT位置为1，即从Bottom低地址开始保护。

SPI-Nor器件状态寄存器SR的默认初始值中，所有BP位都为0（去使能状态），此时器件上所有的块都处于未保护状态，可以任意进行擦写操作。

设置所有BP位都为1（使能状态），将使器件上所有的块都处于写保护状态，任何擦写操作都将无效。

块保护以块（Block）为基本单位，根据BP位的使能状态，转换为十进制level值来设置锁定的块保护的范围。对于3个BP位的器件，在BP\[0:0:0\]到BP\[1:1:1\]之间，level的取值范围为0\~7；对于4个BP位的器件，在BP\[0:0:0:0\]到BP\[1:1:1:1\]之间，level的取值范围0\~10（或者0\~9，这是因为最小的锁定区域不能小于1 Block）。

根据SPI-Nor Flash上的块保护机制，u-boot下新增SPI-Nor的块保护命令lock。命令格式如下：

```
sf probe 0
sf lock
```

可以查看当前设置的BP level值和level的取值范围以及当前锁定的区域范围，同时打印命令说明信息。如[图1](#_Toc498536356)所示。

**图 1**  查看当前块保护信息<a name="_Toc498536356"></a>  
![](figures/查看当前块保护信息.png "查看当前块保护信息")

-   sf lock all

    锁定所有的块（整个器件），等同于设置等级 level为最大值，如[图2](#_Toc498536357)所示。

    **图 2**  锁定整个器件<a name="_Toc498536357"></a>  
    ![](figures/锁定整个器件.png "锁定整个器件")

-   sf lock 0

    解除当前块保护锁定状态，此时器件上所有的块都处于未保护状态，可以任意进行擦写操作。如[图3](#_Toc498536358)所示。

    **图 3**  解除当前锁定状态<a name="_Toc498536358"></a>  
    ![](figures/解除当前锁定状态.png "解除当前锁定状态")

-   sf lock <level\>

    设置BP level值，根据level值来保护对应的区域，这样处于块保护区域的块不可以进行正常擦写，如[图4](#_Toc498536359)所示。

    **图 4**  通过设置 level值锁定指定区域<a name="_Toc498536359"></a>  
    ![](figures/通过设置-level值锁定指定区域.png "通过设置-level值锁定指定区域")

### tftp命令的使用限制<a name="ZH-CN_TOPIC_0000002557119011"></a>

uboot下include/configs/Hi3516CV610.h文件中PHYS\_SDRAM\_1\_SIZE宏的大小定义限制了tftp命令的地址范围。默认发布包中，PHYS\_SDRAM\_1\_SIZE宏定义为0x4000000，即通过tftp命令只能把文件下载到ddr前64M的地址空间。

tftp命令使用示例如下所示:

![](figures/6.png)

tftp命令中第一个参数只能是ddr前64M地址空间，即0x40000000至0x43ffffff。

备注：如果需要把文件下载到64M以上的地址空间，则可以先通过tftp命令把文件下载到64M以内的地址空间，再通过cp.b命令把文件从64M以内的地址空间拷贝到64M以上的地址空间。cp.b 命令使用示例如下：

![](figures/1.png)

上述cp.b命令中，第一个参数为源地址，第二个参数为目的地址，第三个参数为长度。

## u-boot环境变量使用说明<a name="ZH-CN_TOPIC_0000002526159092"></a>





### 通过u-boot命令行配置bootargs/bootcmd到介质分区<a name="ZH-CN_TOPIC_0000002525999146"></a>

bootargs有多组配置项时，不同配置项之间需要以空格间隔，如mem与console之间；同一个配置项的多个内容之间需要以逗号间隔，如分区信息参数blkdevparts、mtdparts。

bootcmd有多组命令操作时，不同命令操作需要以分号间隔，命令操作格式取决于具体命令要求，一般以空格间隔。其中介质偏移地址与长度需要根据实际需求适配修改；spi nor与spi nand器件的地址偏移与长度以byte为单位计算，按byte填写读取介质偏移与长度既可；emmc介质的地址偏移与长度以扇区为单位，需要按扇区计算偏移与长度，例如读取emmc器件偏移为0x100000，长度为0x80000数据时，mmc read命令的介质偏移与长度需要分别除以512，即偏移为0x800，长度为0x400（mmc read 0 0x40010000 0x800 0x400）；具体如下所示：

-   emmc介质配置示例

    ```
    setenv bootargs 'mem=96m console=ttyAMA0,115200 clk_ignore_unused root=/dev/mmcblk0p4 rootfstype=ext4 rw rootwait blkdevparts=mmcblk0:512K(boot),512K(env),4M(kernel),96M(rootfs)';
    setenv bootcmd 'mmc read 0 0x47000000 0x800 0x2000; bootm 0x47000000'; sa
    ```

-   nand介质配置示例

    ```
    setenv bootargs 'mem=96m console=ttyAMA0,115200 clk_ignore_unused root=ubi0:ubifs rootfstype=ubifs rw ubi.mtd=3 mtdparts=nand:512K(boot),512K(env),4M(kernel),32M(rootfs)'; save
    setenv bootcmd 'nand read 0x47000000 0x100000 0x400000; bootm 0x47000000'; save
    ```

-   nor介质配置示例

    ```
    setenv bootargs 'mem=96M console=ttyAMA0,115200 clk_ignore_unused root=/dev/mtdblock3 rootfstype=jffs2 rw mtdparts=sfc:512K(boot),512K(env),4M(kernel),10M(rootfs)'; save
    setenv bootcmd 'sf probe 0; sf read 0x47000000 0x100000 0x400000; bootm 0x47000000'; save
    ```

### 通过u-boot config配置环境bootargs/bootcmd到介质分区<a name="ZH-CN_TOPIC_0000002557238973"></a>

u-boot 支持在配置文件中配置bootargs与bootcmd，配置后编译到u-boot，无需再次通过命令行方式配置，配置方法如下：

1.  按  [1](编译U-boot.md#li1913305574215)、[2](编译U-boot.md#li1013312556423)执行，进入menuconfig配置页面。
2.  填充需要的bootargs与bootcmd字符, 以emmc介质为例：

    ```
    Boot options  --->
    [*] Enable boot arguments
    (mem=96M console=ttyAMA0,115200 clk_ignore_unused root=/dev/mmcblk0p4 rootfstype=ext4 rw rootwait blkdevparts=mmcblk0:512K(boot),512K(env),4M(kernel),96M(rootfs))
    [*] Enable a default value for bootcmd
    (mmc read 0 0x47000000 0x800 0x2000; bootm 0x47000000)
    ```

    注意：删除原有默认字符可能需要“Shift+Backspace”

3.  继续按[3](编译U-boot.md#li4133145504218)至[6](编译U-boot.md#li167891642192817)执行，生成u-boot镜像。

### mount一个空文件系统方法<a name="ZH-CN_TOPIC_0000002525999150"></a>

1.  emmc介质bootargs新增一个大小为200M的ext4文件系统分区/dev/mmcblk0p5，分区名为ext4\_partion\_test
    1.  查看当前系统分区信息，确认新添加分区dev节点：/dev/mmcblk0p5

        ```
        ls /dev/mmcblk0p*
        /dev/mmcblk0p1  /dev/mmcblk0p3  
        /dev/mmcblk0p2  /dev/mmcblk0p4
        ```

    2.  u-boot bootargs添加分区/dev/mmcblk0p5，分区名ext4\_partion\_test

        ```
        setenv bootargs 'mem=96M console=ttyAMA0,115200 clk_ignore_unused root=/dev/mmcblk0p4 rootfstype=ext4 rw rootwait blkdevparts=mmcblk0:512K(boot),512K(env),4M(kernel),96M(rootfs),200M(ext4_partion_test)';save
        ```

    1.  启动至内核，格式化新增分区/dev/mmcblk0p5为ext4文件系统

        ```
        mkfs.ext4 /dev/mmcblk0p5
        ```

    2.  mount至mnt目录后，即可按实际需求使用该格式化后分区

        ```
        mount -t ext4 /dev/mmcblk0p5 /mnt/
        ```

1.  nand介质bootargs新增一个大小为32M的ubifs文件系统分区/dev/mtd4，分区名为ubifs\_partion\_test

    ```
    setenv bootargs 'mem=96M console=ttyAMA0,115200 clk_ignore_unused root=ubi0:ubifs rootfstype=ubifs rw ubi.mtd=3 mtdparts=nand:512K(boot),512K(env),4M(kernel),32M(rootfs),32M(ubifs_partion_test)';save
    ```

    按《UBI 文件系统使用指南》中“mount 一个空 UBIFS 文件系统”操作流程，挂载一个ubifs\_partion\_test分区至内核后，即可按实际需求使用该格式化后分区

1.  nor介质bootargs新增一个10M jffs2文件系统分区 /dev/mtdblock4, 分区名为jffs2\_partion\_test
    1.  u-boot bootargs添加分区/dev/mtdblock4，分区名jffs2\_partion\_test

        ```
        setenv bootargs 'mem=132928K console=ttyAMA0,115200 clk_ignore_unused root=/dev/mtdblock3 rootfstype=jffs2 rw mtdparts=sfc:512K(boot),512K(env),4M(kernel),10M(rootfs),10M(jffs2_partion_test)';save
        ```

    2.  启动至内核，格式化新增分区/dev/mtdblock4为jffs2文件系统

        ```
        flash_erase /dev/mtd4 0 0 
        ```

    3.  mount至mnt目录后，即可按实际需求使用该格式化后分区

        mount -t jffs2 /dev/mtdblock4 /mnt/

### mount一个已制作完成文件系统<a name="ZH-CN_TOPIC_0000002557238979"></a>

1.  bootargs新增一个文件系统分区，参考"mount一个新增空文件系统"中设置bootargs方式；
2.  制作新增分区文件系统镜像，具体可参考SDK版本包bsp/readme\_cn.txt“制作文件系统镜像”章节；
3.  烧写新增分区文件系统镜像，烧写方法请参考《BurnTool 工具使用指南》中“按分区烧写”章节；
4.  启动至内核环境，直接mount新增分区到mnt目录，参考"mount一个新增空文件系统"中mount方式。

    >![](public_sys-resources/icon-notice.gif) **须知：** 
    >-   以上bootargs/bootcmd参数、分区大小仅为示例参数，具体参数、分区大小需要根据实际使用场景配置；
    >-   以上所用文件系统工具放在SDK版本包编译后目录：bsp/pub/bin/board\_xxx，board\_xxx路径的命名与编译时选择的工具链以及产品相关，请按需取用。

