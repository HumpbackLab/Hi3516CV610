# 前言<a name="ZH-CN_TOPIC_0000002662863963"></a>

**概述<a name="section4537382116410"></a>**

本文档为使用linux perf工具进行性能分析的使用指导。

**读者对象<a name="section4378592816410"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师

**产品版本<a name="section2604mcpsimp"></a>**

与本文档相对应的产品版本如下。

<a name="table2607mcpsimp"></a>
<table><thead align="left"><tr id="row2612mcpsimp"><th class="cellrowborder" valign="top" width="32%" id="mcps1.1.3.1.1"><p id="p2614mcpsimp"><a name="p2614mcpsimp"></a><a name="p2614mcpsimp"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68%" id="mcps1.1.3.1.2"><p id="p2616mcpsimp"><a name="p2616mcpsimp"></a><a name="p2616mcpsimp"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row44621647115214"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row05066551089"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p1050625515811"><a name="p1050625515811"></a><a name="p1050625515811"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p155066551389"><a name="p155066551389"></a><a name="p155066551389"></a>V610</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-note.gif) **说明：** 
>本文以Hi3516CV610描述为例，未有特殊说明，其他芯片与Hi3516CV610内容一致。

**符号约定<a name="section133020216410"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table2622507016410"></a>
<table><thead align="left"><tr id="row1530720816410"><th class="cellrowborder" valign="top" width="20.580000000000002%" id="mcps1.1.3.1.1"><p id="p6450074116410"><a name="p6450074116410"></a><a name="p6450074116410"></a><strong id="b2136615816410"><a name="b2136615816410"></a><a name="b2136615816410"></a>符号</strong></p>
</th>
<th class="cellrowborder" valign="top" width="79.42%" id="mcps1.1.3.1.2"><p id="p5435366816410"><a name="p5435366816410"></a><a name="p5435366816410"></a><strong id="b5941558116410"><a name="b5941558116410"></a><a name="b5941558116410"></a>说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1372280416410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p3734547016410"><a name="p3734547016410"></a><a name="p3734547016410"></a><a name="image2670064316410"></a><a name="image2670064316410"></a><span><img class="" id="image2670064316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000002663023931.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p1757432116410"><a name="p1757432116410"></a><a name="p1757432116410"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row466863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1432579516410"><a name="p1432579516410"></a><a name="p1432579516410"></a><a name="image4895582316410"></a><a name="image4895582316410"></a><span><img class="" id="image4895582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000002632544820.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p959197916410"><a name="p959197916410"></a><a name="p959197916410"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row123863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1232579516410"><a name="p1232579516410"></a><a name="p1232579516410"></a><a name="image1235582316410"></a><a name="image1235582316410"></a><span><img class="" id="image1235582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000002662863973.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p123197916410"><a name="p123197916410"></a><a name="p123197916410"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row5786682116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p2204984716410"><a name="p2204984716410"></a><a name="p2204984716410"></a><a name="image4504446716410"></a><a name="image4504446716410"></a><span><img class="" id="image4504446716410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000002632704730.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4388861916410"><a name="p4388861916410"></a><a name="p4388861916410"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p1238861916410"><a name="p1238861916410"></a><a name="p1238861916410"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row2856923116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p5555360116410"><a name="p5555360116410"></a><a name="p5555360116410"></a><a name="image799324016410"></a><a name="image799324016410"></a><span><img class="" id="image799324016410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000002632704732.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4612588116410"><a name="p4612588116410"></a><a name="p4612588116410"></a>对正文中重点信息的补充说明。</p>
<p id="p1232588116410"><a name="p1232588116410"></a><a name="p1232588116410"></a>“说明”不是安全警示信息，不涉及人身、设备及环境伤害信息。</p>
</td>
</tr>
</tbody>
</table>

**修改记录<a name="section2467512116410"></a>**

<a name="table1557726816410"></a>
<table><thead align="left"><tr id="row2942532716410"><th class="cellrowborder" valign="top" width="20.72%" id="mcps1.1.4.1.1"><p id="p3778275416410"><a name="p3778275416410"></a><a name="p3778275416410"></a><strong id="b5687322716410"><a name="b5687322716410"></a><a name="b5687322716410"></a>文档版本</strong></p>
</th>
<th class="cellrowborder" valign="top" width="26.119999999999997%" id="mcps1.1.4.1.2"><p id="p5627845516410"><a name="p5627845516410"></a><a name="p5627845516410"></a><strong id="b5800814916410"><a name="b5800814916410"></a><a name="b5800814916410"></a>发布日期</strong></p>
</th>
<th class="cellrowborder" valign="top" width="53.16%" id="mcps1.1.4.1.3"><p id="p2382284816410"><a name="p2382284816410"></a><a name="p2382284816410"></a><strong id="b3316380216410"><a name="b3316380216410"></a><a name="b3316380216410"></a>修改说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row5947359616410"><td class="cellrowborder" valign="top" width="20.72%" headers="mcps1.1.4.1.1 "><p id="p2149706016410"><a name="p2149706016410"></a><a name="p2149706016410"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="26.119999999999997%" headers="mcps1.1.4.1.2 "><p id="p648803616410"><a name="p648803616410"></a><a name="p648803616410"></a>2026-06-30</p>
</td>
<td class="cellrowborder" valign="top" width="53.16%" headers="mcps1.1.4.1.3 "><p id="p1946537916410"><a name="p1946537916410"></a><a name="p1946537916410"></a>第1次临时发布。</p>
</td>
</tr>
</tbody>
</table>

# perf介绍<a name="ZH-CN_TOPIC_0000002632544802"></a>

-   **[概述](#ZH-CN_TOPIC_0000002662863961)**  

-   **[perf依赖](#ZH-CN_TOPIC_0000002663023915)**  

## 概述<a name="ZH-CN_TOPIC_0000002662863961"></a>

perf是linux下的一款性能分析工具，能够进行函数级与指令级的热点查找。它由一个叫“performance counters”的内核子系统实现，基于事件采样原理，以性能事件为基础，支持针对处理器相关性能指标与操作系统相关性能指标的性能剖析，可用于性能瓶颈的查找与热点代码的定位。

perf不但可以分析特定应用程序的性能问题，还可以分析内核的性能问题，当然也可以同时分析应用程序和内核，从而全面理解应用程序中的性能瓶颈。

综合来看，perf工具有以下优势：

-   perf是linux kernel自带的系统性能优化工具，与linux kernel的紧密结合；
-   工具能够对应用、内核、整个系统进行性能分析，查找性能瓶颈，发现性能问题的原因及热点代码；
-   是一款综合性能分析工具，大到系统全局性能，小到进程、线程，甚至函数、汇编级别。

更多perf的信息参考：[https://perf.wiki.kernel.org/index.php/Tutorial](https://perf.wiki.kernel.org/index.php/Tutorial)

## perf依赖<a name="ZH-CN_TOPIC_0000002663023915"></a>

-   **[zlib](#ZH-CN_TOPIC_0000002632544810)**  

-   **[elfutils](#ZH-CN_TOPIC_0000002632704720)**  

-   **[binutils](#ZH-CN_TOPIC_0000002663023921)**  

### zlib<a name="ZH-CN_TOPIC_0000002632544810"></a>

zlib是一个广泛使用的压缩库，它提供了一种高效的压缩和解压缩数据的方法。

### elfutils<a name="ZH-CN_TOPIC_0000002632704720"></a>

elfutils是一个用于操作ELF（Executable and Linkable Format）二进制文件的开源工具集，包括查找和处理GNU Linux上进程和核心文件的DWARF调试数据、符号、线程状态和堆栈跟踪。

### binutils<a name="ZH-CN_TOPIC_0000002663023921"></a>

binutils是一组用于创建、操作和转换二进制文件的工具集。它包括了一些常用的工具，如汇编器、链接器、反汇编器、目标文件复制器等等。

# perf编译<a name="ZH-CN_TOPIC_0000002663023923"></a>

本文档以Hi3516CV610芯片为例。

-   **[perf依赖库](#ZH-CN_TOPIC_0000002632544806)**  

-   **[编译perf musl版本](#ZH-CN_TOPIC_0000002632544812)**  

-   **[打开perf配置选项，重编linux内核](#ZH-CN_TOPIC_0000002663023919)**  

-   **[perf使用说明](#ZH-CN_TOPIC_0000002662863959)**  

## perf依赖库<a name="ZH-CN_TOPIC_0000002632544806"></a>

因直接在Linux内核tool/perf路径下编译出的perf会缺少依赖库，进而导致perf在使用时，无法解析得到函数名，只能得到地址；通过预先编译好perf的依赖库，然后在perf编译时设置好所编译好的依赖库的路径，即可解决该问题。

-   **[perf依赖源码下载](#ZH-CN_TOPIC_0000002632544804)**  

### perf依赖源码下载<a name="ZH-CN_TOPIC_0000002632544804"></a>

-   下载zlib-1.2.13.tar.gz

    链接：https://zlib.net/fossils/zlib-1.2.13.tar.gz

-   下载elfutils-0.188.tar.bz2

    链接：https://sourceware.org/elfutils/ftp/0.188/elfutils-0.188.tar.bz2

-   下载binutils-2.38.tar.gz

    链接：[https://ftp.gnu.org/gnu/binutils/binutils-2.38.tar.gz](https://ftp.gnu.org/gnu/binutils/binutils-2.38.tar.gz)

## 编译perf musl版本<a name="ZH-CN_TOPIC_0000002632544812"></a>

-   **[编译环境准备](#ZH-CN_TOPIC_0000002663023917)**  

-   **[源码编译](#ZH-CN_TOPIC_0000002663023927)**  

### 编译环境准备<a name="ZH-CN_TOPIC_0000002663023917"></a>

1.  将[perf依赖源码下载](#ZH-CN_TOPIC_0000002632544804)的perf依赖源码，放在步骤2中新建perf目录结构下
2.  创建目录结构如下：

    ```
    perf/                           # 存放 perf 依赖开源软件
    ├── zlib-1.2.13/
    ├── elfutils-0.188/
    └── binutils-2.38/
    
    perf_tool_openeuler/
    ├── build_musl_perf.sh          # 编译脚本
    ├── FEATURE-DUMP                # feature 检测绕过文件
    └── output/                     # 编译输出目录
        └── bin/
            └── perf                # 编译生成的 perf 可执行文件
    ```

3.  创建FEATURE-DUMP文件

    由于交叉编译环境下 feature detection 无法正常工作，需提供预生成的 FEATURE-DUMP

    文件声明可用的系统特性：

    ```
    feature-backtrace := 0
    feature-dwarf := 0
    feature-dwarf_getlocations := 0
    feature-eventfd := 1
    feature-fortify-source := 1
    feature-sync-compare-and-swap := 1
    feature-get_current_dir_name := 1
    feature-gettid := 1
    feature-glibc := 0
    feature-libbfd := 0
    feature-libbfd-buildid := 0
    feature-libcap := 0
    feature-libelf := 0
    feature-libelf-getphdrnum := 0
    feature-libelf-gelf_getnote := 0
    feature-libelf-getshdrstrndx := 0
    feature-libnuma := 0
    feature-numa_num_possible_cpus := 0
    feature-libperl := 0
    feature-libpython := 0
    feature-libslang := 0
    feature-libslang-include-subdir := 0
    feature-libcrypto := 0
    feature-libunwind := 0
    feature-pthread-attr-setaffinity-np := 0
    feature-pthread-barrier := 1
    feature-reallocarray := 1
    feature-stackprotector-all := 1
    feature-timerfd := 1
    feature-libdw-dwarf-unwind := 0
    feature-zlib := 0
    feature-lzma := 0
    feature-get_cpuid := 0
    feature-bpf := 0
    feature-sched_getcpu := 1
    feature-sdt := 0
    feature-setns := 1
    feature-libaio := 1
    feature-libzstd := 0
    feature-disassembler-four-args := 0
    feature-file-handle := 1
    ```

4.  新建一个build\_musl\_perf.sh放到perf\_tool\_openeuler/build目录下，将下面的“脚本内容”拷贝到build\_musl\_perf.sh脚本中。

    ```
    #!/bin/bash
    # user modify compile parameter
    # cross compiler
    CROSS_PERF=arm-openeuler-linux-musleabi
    # linux-5.10 kernel root directory
    KERNEL_DIR=xxx/open_source/linux/linux-5.10.y
    # pre-built dependency libraries directory
    DEPS_DIR=xxx/open_source/linux/perf
    # color define
    YELLOW="\e[33;1m"
    GREEN="\e[32;1m"
    DONE="\033[0m"
    # compile variable
    set -e
    test -d $KERNEL_DIR || { echo -e "$YELLOW invalid kernel dir $DONE"; exit 1; }
    CUR_DIR=`pwd`
    BUILD_DIR=${CUR_DIR}
    OUPUT_DIR=${BUILD_DIR}/output
    PERF_DIR=${KERNEL_DIR}/tools/perf
    FEATURES_DUMP=/tmp/perf_tool_openeuler_openeuler/FEATURE-DUMP
    
    function build_perf(){
    cd ${PERF_DIR}
    make ARCH=arm CROSS_COMPILE=${CROSS_PERF}- clean
    
    sed -i "s/CORE_CFLAGS += -Wall/CORE_CFLAGS += -w/g" Makefile.config
    
    # 第一步：动态编译，确定配置（NO_LIBELF=1 简化配置）
    make ARCH=arm CROSS_COMPILE=${CROSS_PERF}- WERROR=0 \
        FEATURES_DUMP=${FEATURES_DUMP} \
        NO_LIBELF=1 \
        V=1 perf
    
    # 第二步：静态编译，生成独立可执行文件
    LDFLAGS=-static make ARCH=arm CROSS_COMPILE=${CROSS_PERF}- WERROR=0 \
        FEATURES_DUMP=${FEATURES_DUMP} \
        NO_LIBELF=1 \
        V=1 perf
    }
    
    function generate_install(){
    rm -rf ${OUPUT_DIR}
    mkdir -p ${OUPUT_DIR}/bin/
    cp -f ${PERF_DIR}/perf ${OUPUT_DIR}/bin
    tree ${OUPUT_DIR}
    }
    
    if [ ! -n "$1" ] || [ "$1" == "-h" ] || [ "$#" -gt "1" ]; then
    echo -e "${YELLOW} infor: ./build_musl_perf.sh all :build perf for linux-5.10.221${DONE}";
    echo -e "${YELLOW} infor: ./build_musl_perf.sh clean :build clean${DONE}";
    echo -e "${YELLOW} infor: ./build_musl_perf.sh distclean :build distclean${DONE}";
    exit 0
    fi
    if [ "$1" == "clean" ]; then
    rm -rf ${OUPUT_DIR}
    cd ${PERF_DIR}
    make ARCH=arm CROSS_COMPILE=${CROSS_PERF}- clean;
    fi
    if [ "$1" == "distclean" ]; then
    rm -rf ${OUPUT_DIR}
    cd ${PERF_DIR}
    make ARCH=arm CROSS_COMPILE=${CROSS_PERF}- clean;
    fi
    if [ "$1" == "all" ]; then
    build_perf;
    generate_install;
    fi
    ```

5.  进入perf\_tool\_openeuler/build/的目录：修改脚本build\_musl\_perf.sh中四个参数为当前环境对应值

    **CROSS\_PERF=arm-openeuler-linux-musleabi**

    **KERNEL\_DIR=xxx/open\_source/linux/linux-5.10.y**

    **DEPS\_DIR=xxx/open\_source/linux/perf**

### 源码编译<a name="ZH-CN_TOPIC_0000002663023927"></a>

1.  给脚本添加执行权限

    chmod +x build\_musl\_perf.sh

2.  查看帮助

    ./build\_musl\_perf.sh -h

3.  清理（建议每次编译前执行）

    ./build\_musl\_perf.sh clean

4.  一键编译

    ./build\_musl\_perf.sh all

5.  执行整体编译后，会在perf\_tool\_openeuler/output/bin下生成perf工具

## 打开perf配置选项，重编linux内核<a name="ZH-CN_TOPIC_0000002663023919"></a>

使用perf工具时需要打开linux内核相关的perf配置选项。其步骤如下：

1.  进入linux-5.10内核源码目录后，执行：

    make ARCH=arm CROSS\_COMPILE=arm-openeuler-linux-musleabi menuconfig

    注：当使用gnu工具链时，需将musl替换成gnu。

2.  开启以下四个内核配置选项

    ![](figures/zh-cn_image_0000002632704728.png)

3.  参考SDK版本包中boards/dmeb/readme\_cn.txt 内核编译步骤进行编译；
4.  生成的内核镜像即为支持perf的linux内核镜像，烧写到单板，然后配合[perf依赖库](#ZH-CN_TOPIC_0000002632544806)章节编译的perf工具及其依赖库，即可使用。

    注：内核配置进行更改后，若业务代码存在ko，则需要根据打开了perf配置的内核对其进行重编ko。

## perf使用说明<a name="ZH-CN_TOPIC_0000002662863959"></a>

-   **[perf使用准备](#ZH-CN_TOPIC_0000002662863957)**  

-   **[perf使用方式](#ZH-CN_TOPIC_0000002632704724)**  

### perf使用准备<a name="ZH-CN_TOPIC_0000002662863957"></a>

1.  将[打开perf配置选项，重编linux内核](#ZH-CN_TOPIC_0000002663023919)编译生成的内核镜像烧写到单板。参考SDK版本包镜像烧写方式。

    注：由于开了perf后，内核镜像会变大，uboot可能无法正常启动内核，因此，需要根据当前大小情况修改uboot的bootargs和bootcmd，以确保内核能正常起来。

2.  重启单板，mount当前perf\_tool\_openeuler/output/bin文件夹所在服务器。
3.  mount完成后，将perf\_tool\_openeuler/output/bin导出到单板的PATH，lib导出到单板的LD\_LIBRARY\_PATH环境变量中，即可执行perf命令，参考[perf使用方式](#ZH-CN_TOPIC_0000002632704724)章节。

    **export PATH="xxx/bin:$PATH"**

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >-   替换xxx路径，为当前实际路径
    >-   xxx/bin目录下的可执行文件，需要添加执行权限：chmod +x -R xxx/bin/\*

### perf使用方式<a name="ZH-CN_TOPIC_0000002632704724"></a>

-   **[常用命令](#ZH-CN_TOPIC_0000002662863955)**  

-   **[生成火焰图](#ZH-CN_TOPIC_0000002662863965)**  

-   **[采集热点汇编指令](#ZH-CN_TOPIC_0000002662863967)**  

#### 常用命令<a name="ZH-CN_TOPIC_0000002662863955"></a>

-   perf top

    实时显示系统/进程的性能统计信息

-   perf list

    查看支持的性能事件

-   perf --help

    查看帮助

#### 生成火焰图<a name="ZH-CN_TOPIC_0000002662863965"></a>

1.  采集数据：

    perf record -a -F 99 -g sleep 20

    参数解释：

    -   -a：采集所有cpu信息
    -   -F 99 ：1秒钟进行采集99次
    -   -g：收集调用栈
    -   sleep 20:采集时间为20秒

2.  解析数据：

    perf script -i perf.data \> out.unfold

3.  服务器下载FlameGraph：

    git clone  [https://github.com/brendangregg/FlameGraph.git](https://github.com/brendangregg/FlameGraph.git)

4.  将out.unfold拷贝到服务器下载的FlameGraph目录下

    ![](figures/zh-cn_image_0000002662863971.png)

5.  在服务器上执行折叠符号：

    ./stackcollapse-perf.pl out.unfold | ./flamegraph.pl \> out.svg

#### 采集热点汇编指令<a name="ZH-CN_TOPIC_0000002662863967"></a>

-   采集数据：

    perf record –e cache-misses -t tid

    参数解释：

    -e cache-misses：指定cache-misses事件

    -t tid：指定采集线程的tid

-   得到函数热点：

    perf report \> out\_fun.txt

-   得到汇编指令热点：

    perf annotate xxxFunc \> out\_annotate.txt

    注：

    1.  xxxFunc：需要分析的函数符号
    2.  汇编指令无对应C语言函数符号时，可以通过以下方式解决：

        1.  编译选项加-g
        2.  使用相应工具链的objdump，查看相应.o文件的函数汇编对应关系，如：

            arm-openeuler-linux-musleabi-objdump -d -l xxx/xxx.o \> test1

        注：当使用musl工具链时，需将gnu替换成musl。

# 注意事项<a name="ZH-CN_TOPIC_0000002632704716"></a>

-   编译perf相关依赖时，需要保证编译环境能编过linux-5.10内核；
-   本文档仅支持linux-5.10内核版本。

