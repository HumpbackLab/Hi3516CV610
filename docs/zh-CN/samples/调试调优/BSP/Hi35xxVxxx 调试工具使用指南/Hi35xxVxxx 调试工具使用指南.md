---
docs-build.title: Hi35xxVxxx 调试工具使用指南
---

# 前言<a name="ZH-CN_TOPIC_0000001624254878"></a>

**概述<a name="section4537382116410"></a>**

本文档为使用linux perf工具进行性能分析的使用指导。

**读者对象<a name="section4378592816410"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师


>![](public_sys-resources/icon-note.gif) **说明：** 
>Hi3516CV610的工具链为arm-v01c02-linux-musleabi-。

**符号约定<a name="section133020216410"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table2622507016410"></a>
<table><thead align="left"><tr id="row1530720816410"><th class="cellrowborder" valign="top" width="20.580000000000002%" id="mcps1.1.3.1.1"><p id="p6450074116410"><a name="p6450074116410"></a><a name="p6450074116410"></a><strong id="b2136615816410"><a name="b2136615816410"></a><a name="b2136615816410"></a>符号</strong></p>
</th>
<th class="cellrowborder" valign="top" width="79.42%" id="mcps1.1.3.1.2"><p id="p5435366816410"><a name="p5435366816410"></a><a name="p5435366816410"></a><strong id="b5941558116410"><a name="b5941558116410"></a><a name="b5941558116410"></a>说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1372280416410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p3734547016410"><a name="p3734547016410"></a><a name="p3734547016410"></a><a name="image2670064316410"></a><a name="image2670064316410"></a><span><img class="" id="image2670064316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001672494837.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p1757432116410"><a name="p1757432116410"></a><a name="p1757432116410"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row466863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1432579516410"><a name="p1432579516410"></a><a name="p1432579516410"></a><a name="image4895582316410"></a><a name="image4895582316410"></a><span><img class="" id="image4895582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001623935158.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p959197916410"><a name="p959197916410"></a><a name="p959197916410"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row123863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1232579516410"><a name="p1232579516410"></a><a name="p1232579516410"></a><a name="image1235582316410"></a><a name="image1235582316410"></a><span><img class="" id="image1235582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001624094974.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p123197916410"><a name="p123197916410"></a><a name="p123197916410"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row5786682116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p2204984716410"><a name="p2204984716410"></a><a name="p2204984716410"></a><a name="image4504446716410"></a><a name="image4504446716410"></a><span><img class="" id="image4504446716410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001672294733.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4388861916410"><a name="p4388861916410"></a><a name="p4388861916410"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p1238861916410"><a name="p1238861916410"></a><a name="p1238861916410"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row2856923116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p5555360116410"><a name="p5555360116410"></a><a name="p5555360116410"></a><a name="image799324016410"></a><a name="image799324016410"></a><span><img class="" id="image799324016410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001624414862.png"></span></p>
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
<tbody><tr id="row4159732133819"><td class="cellrowborder" valign="top" width="20.72%" headers="mcps1.1.4.1.1 "><p id="p1915933243818"><a name="p1915933243818"></a><a name="p1915933243818"></a>01</p>
</td>
<td class="cellrowborder" valign="top" width="26.119999999999997%" headers="mcps1.1.4.1.2 "><p id="p61591032103819"><a name="p61591032103819"></a><a name="p61591032103819"></a>2026-07-30</p>
</td>
<td class="cellrowborder" valign="top" width="53.16%" headers="mcps1.1.4.1.3 "><p id="p72261552113813"><a name="p72261552113813"></a><a name="p72261552113813"></a>第1次正式版本发布。</p>
<p id="p1489295633817"><a name="p1489295633817"></a><a name="p1489295633817"></a>1.2.2、1.2.3小节涉及修改</p>
</td>
</tr>
<tr id="row12339133115319"><td class="cellrowborder" valign="top" width="20.72%" headers="mcps1.1.4.1.1 "><p id="p1233914311133"><a name="p1233914311133"></a><a name="p1233914311133"></a>00B02</p>
</td>
<td class="cellrowborder" valign="top" width="26.119999999999997%" headers="mcps1.1.4.1.2 "><p id="p4339123117314"><a name="p4339123117314"></a><a name="p4339123117314"></a>2024-04-10</p>
</td>
<td class="cellrowborder" valign="top" width="53.16%" headers="mcps1.1.4.1.3 "><p id="p183393311832"><a name="p183393311832"></a><a name="p183393311832"></a>第2次临时发布。</p>
<p id="p44022474318"><a name="p44022474318"></a><a name="p44022474318"></a>添加Hi3516CV610的相关描述</p>
</td>
</tr>
<tr id="row5947359616410"><td class="cellrowborder" valign="top" width="20.72%" headers="mcps1.1.4.1.1 "><p id="p2149706016410"><a name="p2149706016410"></a><a name="p2149706016410"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="26.119999999999997%" headers="mcps1.1.4.1.2 "><p id="p648803616410"><a name="p648803616410"></a><a name="p648803616410"></a>2023-09-15</p>
</td>
<td class="cellrowborder" valign="top" width="53.16%" headers="mcps1.1.4.1.3 "><p id="p1946537916410"><a name="p1946537916410"></a><a name="p1946537916410"></a>第1次临时发布。</p>
</td>
</tr>
</tbody>
</table>

# perf工具<a name="ZH-CN_TOPIC_0000001707331297"></a>

-   **[perf介绍](#ZH-CN_TOPIC_0000001672293733)**  

-   **[perf编译使用说明](#ZH-CN_TOPIC_0000001623934146)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001624413866)**  

## perf介绍<a name="ZH-CN_TOPIC_0000001672293733"></a>

-   **[概述](#ZH-CN_TOPIC_0000001624093982)**  

-   **[perf依赖介绍](#ZH-CN_TOPIC_0000001624413858)**  

### 概述<a name="ZH-CN_TOPIC_0000001624093982"></a>

perf是linux下的一款性能分析工具，能够进行函数级与指令级的热点查找。它由一个叫“performance counters”的内核子系统实现，基于事件采样原理，以性能事件为基础，支持针对处理器相关性能指标与操作系统相关性能指标的性能剖析，可用于性能瓶颈的查找与热点代码的定位。

perf不但可以分析特定应用程序的性能问题，还可以分析内核的性能问题，当然也可以同时分析应用程序和内核，从而全面理解应用程序中的性能瓶颈。

综合来看，perf工具有以下优势：

-   perf是linux kernel自带的系统性能优化工具，与linux kernel的紧密结合；
-   工具能够对应用、内核、整个系统进行性能分析，查找性能瓶颈，发现性能问题的原因及热点代码；
-   是一款综合性能分析工具，大到系统全局性能，小到进程、线程，甚至函数、汇编级别。

更多perf的信息参考：[https://perf.wiki.kernel.org/index.php/Tutorial](https://perf.wiki.kernel.org/index.php/Tutorial)

### perf依赖介绍<a name="ZH-CN_TOPIC_0000001624413858"></a>

-   **[zlib](#ZH-CN_TOPIC_0000001672413729)**  

-   **[elfutils](#ZH-CN_TOPIC_0000001624253890)**  

-   **[binutils](#ZH-CN_TOPIC_0000001672493841)**  

#### zlib<a name="ZH-CN_TOPIC_0000001672413729"></a>

zlib是一个广泛使用的压缩库，它提供了一种高效的压缩和解压缩数据的方法。

#### elfutils<a name="ZH-CN_TOPIC_0000001624253890"></a>

elfutils是一个用于操作ELF（Executable and Linkable Format）二进制文件的开源工具集，包括查找和处理GNU Linux上进程和核心文件的DWARF调试数据、符号、线程状态和堆栈跟踪。

#### binutils<a name="ZH-CN_TOPIC_0000001672493841"></a>

binutils是一组用于创建、操作和转换二进制文件的工具集。它包括了一些常用的工具，如汇编器、链接器、反汇编器、目标文件复制器等等。

## perf编译使用说明<a name="ZH-CN_TOPIC_0000001623934146"></a>

本文档以Hi3519DV500芯片为例。

-   **[编译perf glibc版本及其依赖库](#ZH-CN_TOPIC_0000001672653741)**  

-   **[编译perf musl版本](#ZH-CN_TOPIC_0000001648936444)**  

-   **[打开perf配置选项，重编linux内核](#ZH-CN_TOPIC_0000001672413733)**  

-   **[perf使用说明](#ZH-CN_TOPIC_0000001624253894)**  

### 编译perf glibc版本及其依赖库<a name="ZH-CN_TOPIC_0000001672653741"></a>

因直接在Linux内核tools/perf路径下编译出的perf会缺少依赖库，进而导致perf在使用时，无法解析得到函数名，只能得到地址；通过预先编译好perf的依赖库，然后在perf编译时设置好所编译好的依赖库的路径，即可解决该问题。

-   **[perf依赖源码下载](#ZH-CN_TOPIC_0000001672293737)**  

-   **[编译环境准备](#ZH-CN_TOPIC_0000001624093986)**  

-   **[源码编译](#ZH-CN_TOPIC_0000001624413862)**  

#### perf依赖源码下载<a name="ZH-CN_TOPIC_0000001672293737"></a>

-   下载zlib-1.2.13.tar.gz

    链接：https://zlib.net/fossils/zlib-1.2.13.tar.gz

-   下载elfutils-0.188.tar.bz2

    链接：https://sourceware.org/elfutils/ftp/0.188/elfutils-0.188.tar.bz2

-   下载binutils-2.38.tar.gz

    链接：[https://ftp.gnu.org/gnu/binutils/binutils-2.38.tar.gz](https://ftp.gnu.org/gnu/binutils/binutils-2.38.tar.gz)

#### 编译环境准备<a name="ZH-CN_TOPIC_0000001624093986"></a>

1.  新建如[图1](#fig120445001410)所示目录结构，并且新建一个build\_perf.sh放到perf\_tool/build目录下，将下面的“脚本内容”拷贝到build\_perf.sh脚本中，可复制执行以下命令。

    **命令**如下：

    ```
    mkdir perf_tool
    cd perf_tool
    mkdir build open_source
    cd build
    touch build_perf.sh
    cd ..
    cd open_source
    mkdir binutils elfutils zlib
    ```

    **图 1**  目录<a name="fig120445001410"></a>  
    ![](figures/目录.png "目录")

    脚本内容如下：

    ```
    #!/bin/bash
     
    # user modify compile parameter
    # cross compiler
    CROSS_PERF=aarch64-v01c01-linux-gnu
    # linux-5.10 kernel root directory
    KERNEL_DIR=xxx/open_source/linux/linux-5.10
     
    # color define
    BLACK="\e[30;1m"
    RED="\e[31;1m"
    GREEN="\e[32;1m"
    YELLOW="\e[33;1m"
    BLUE="\e[34;1m"
    PURPLE="\e[35;1m"
    CYAN="\e[36;1m"
    WHITE="\e[37;1m"
    DONE="\033[0m"
     
    # compile variable
    set -e
    test -d $KERNEL_DIR || { echo -e "$YELLOW invalid kernel dir $DONE"; exit 1; }
     
    CUR_DIR=`pwd`
    BUILD_DIR=${CUR_DIR}
    ROOT_DIR=${CUR_DIR}/..
    OUPUT_DIR=${BUILD_DIR}/output
    OUPUT_TEMP=${OUPUT_DIR}/temp_file
    OUPUT_INSTALL=${OUPUT_DIR}/board_install
    OPEN_SOURCE_DIR=${ROOT_DIR}/open_source
    BINUTILS_DIR=${OPEN_SOURCE_DIR}/binutils
    ELFUTILS_DIR=${OPEN_SOURCE_DIR}/elfutils
    ZLIB_DIR=${OPEN_SOURCE_DIR}/zlib
    PERF_DIR=${KERNEL_DIR}/tools/perf
     
    # compile function
    function perf_clean()
    {
        cd $OPEN_SOURCE_DIR/"$1"
        rm -rf out
        if [ -d "$2" ]; then
            cd "$2"
            make clean
        fi
        echo "clean $2"
    }
     
    function perf_distclean()
    {
        cd $OPEN_SOURCE_DIR/"$1"
        rm -rf out
        rm -rf $2
        echo "distclean $2"
    }
     
    function build_zlib(){
        echo -e "$YELLOW building zlib $DONE";
        cd ${ZLIB_DIR}
     
        if [ ! -e "zlib-1.2.13.tar.gz" ]; then
            echo -e "$YELLOW can not find zlib-1.2.13.tar.gz, exit 1$DONE";
            exit 1
        fi
     
        if [ -d "out" ]; then
            echo -e "$YELLOW out is already exist, delete$DONE";
            rm -rf out
        fi
        mkdir -p out
        ZLIB_OUTDIR=${ZLIB_DIR}/out
     
        if [ ! -d "zlib-1.2.13" ]; then
            tar xf zlib-1.2.13.tar.gz
        fi
     
        cd zlib-1.2.13
        ZLIB_CROSS_CFLAGS="-fstack-protector-strong -fPIC";
        ZLIB_CROSS_LDFLAGS="-Wl,-z,relro -Wl,-z,now -Wl,-z,noexecstack";
     
        CC=${CROSS_PERF}-gcc CFLAGS=${ZLIB_CROSS_CFLAGS} \
      LDFLAGS=${ZLIB_CROSS_LDFLAGS} \
        ./configure --prefix=${ZLIB_OUTDIR};
        make -j;
        make install;
     
        mkdir -p ${OUPUT_TEMP}
        cp -rf ${ZLIB_OUTDIR}/* ${OUPUT_TEMP}/
    }
     
    function build_binutils(){
        echo -e "$YELLOW building binutils $DONE";
        cd ${BINUTILS_DIR}
     
        if [ ! -e "binutils-2.38.tar.gz" ]; then
            echo -e "$YELLOW can not find binutils-2.38.tar.gz, exit 1$DONE";
            exit 1
        fi
     
        if [ -d "out" ]; then
            echo -e "$YELLOW out is already exist, delete$DONE";
            rm -rf out
        fi
        mkdir -p out
        BINUTILS_OUTDIR=${BINUTILS_DIR}/out
     
        if [ ! -d "binutils-2.38" ]; then
            tar xf binutils-2.38.tar.gz
        fi
     
        cd binutils-2.38
     
        CFLAGS="-fstack-protector-strong -fPIC" \
        ./configure --host=${CROSS_PERF} --disable-gdb --disable-gdbserver \
        --disable-libdecnumber --disable-readline --disable-sim \
      --enable-install-libbfd --enable-install-libiberty --enable-shared
        make -j;
        make DESTDIR=${BINUTILS_OUTDIR} install;
     
        cp -rf ${BINUTILS_OUTDIR}/usr/local/* ${OUPUT_TEMP}/
     
    }
     
    function build_elfutils(){
        echo -e "$YELLOW building elfutils $DONE";
        cd ${ELFUTILS_DIR}
     
        if [ ! -e "elfutils-0.188.tar.bz2" ]; then
            echo -e "$YELLOW can not find elfutils-0.188.tar.bz2, exit 1$DONE";
            exit 1
        fi
     
        if [ -d "out" ]; then
            echo -e "$YELLOW out is already exist, delete$DONE";
            rm -rf out
        fi
        mkdir -p out
        ELFUTILS_OUTDIR=${ELFUTILS_DIR}/out
     
        if [ ! -d "elfutils-0.188" ]; then
            tar xjf elfutils-0.188.tar.bz2
        fi
     
        cd elfutils-0.188
     
        ELFUTILS_CROSS=${CROSS_PERF};
        ELFUTILS_CROSS_CFLAGS="-fstack-protector-strong \
      -fPIC -I${OUPUT_TEMP}/include";
        ELFUTILS_CROSS_LDFLAGS="-Wl,-z,relro -Wl,-z,now \
      -Wl,-z,noexecstack -L${OUPUT_TEMP}/lib -lz";
     
        CFLAGS="${ELFUTILS_CROSS_CFLAGS}" LDFLAGS="${ELFUTILS_CROSS_LDFLAGS}" \
        ./configure --host=${ELFUTILS_CROSS} --prefix=${ELFUTILS_OUTDIR} \
      --with-zlib --without-bzlib --without-lzma \
        --disable-silent-rules --disable-dependency-tracking \
      --disable-debuginfod --disable-libdebuginfod --enable-nls;
        make -j;
        make install;
     
        cp -rf ${ELFUTILS_OUTDIR}/* ${OUPUT_TEMP}/
    }
     
    function build_perf(){
        cd ${PERF_DIR}
        sed -i "s/CORE_CFLAGS += -Wall/CORE_CFLAGS += -w/g" Makefile.config
        make ARCH=arm64 CROSS_COMPILE=${CROSS_PERF}- clean
        make ARCH=arm64 CROSS_COMPILE=${CROSS_PERF}- \
        EXTRA_CFLAGS="-Wno-deprecated-declarations -I${OUPUT_TEMP}/include \
      -I${OUPUT_TEMP}/include/elfutils" \
        LDFLAGS+="-L${OUPUT_TEMP}/lib -lz -lelf -lbfd"
    }
     
    function generate_install(){
        rm -rf ${OUPUT_INSTALL}
        mkdir -p ${OUPUT_INSTALL}/bin/
        mkdir -p ${OUPUT_INSTALL}/lib/
        cp -f ${OUPUT_TEMP}/bin/objdump ${OUPUT_INSTALL}/bin
        cp -f ${PERF_DIR}/perf ${OUPUT_INSTALL}/bin
        cp -f ${OUPUT_TEMP}/lib/libz.so* ${OUPUT_INSTALL}/lib
        cp -f ${OUPUT_TEMP}/lib/libelf*so* ${OUPUT_INSTALL}/lib
        cp -f ${OUPUT_TEMP}/lib/libdw*so* ${OUPUT_INSTALL}/lib
        cp -f ${OUPUT_TEMP}/lib/libbfd*.so ${OUPUT_INSTALL}/lib
        cp -f ${OUPUT_TEMP}/lib/libopcodes*.so ${OUPUT_INSTALL}/lib
        cp -f ${OUPUT_TEMP}/lib/libctf.so* ${OUPUT_INSTALL}/lib
        tree ${OUPUT_INSTALL}
    }
     
    # compile paremeter
    if [ ! -n "$1" ] || [ "$1" == "-h" ] || [ "$#" -gt "1" ]; then
        echo -e "${YELLOW}./build_perf.sh all       :build perf for linux-5.10${DONE}";
        echo -e "${YELLOW}./build_perf.sh clean     :build clean${DONE}";
        echo -e "${YELLOW}./build_perf.sh distclean :build distclean${DONE}";
        exit 0
    fi
     
    if [ "$1" == "clean" ]; then
        # clean perf dependence
        perf_clean "binutils" "binutils-2.38"
        perf_clean "elfutils" "elfutils-0.188"
        perf_clean "zlib" "zlib-1.2.13"
        # clean output
        rm -rf ${OUPUT_DIR}
        # clean sdk
        cd ${PERF_DIR}
        make clean;
    fi
     
    if [ "$1" == "distclean" ]; then
        # distclean perf dependence
        perf_distclean "binutils" "binutils-2.38"
        perf_distclean "elfutils" "elfutils-0.188"
        perf_distclean "zlib" "zlib-1.2.13"
        # clean output
        rm -rf ${OUPUT_DIR}
        # distclean sdk
        cd ${PERF_DIR}
        make clean;
    fi
     
    if [ "$1" == "all" ]; then
        build_zlib;
        build_binutils;
        build_elfutils;
        build_perf;
        generate_install;
    fi
    ```

1.  将[perf依赖源码下载](#ZH-CN_TOPIC_0000001672293737)下载的perf依赖源码，放入[图1](#fig120445001410)的perf\_tool目录下。

    **图 2**  目录<a name="fig188241573395"></a>  
    ![](figures/目录-0.png "目录-0")

#### 源码编译<a name="ZH-CN_TOPIC_0000001624413862"></a>

1.  进入perf\_tool/build/的目录：修改脚本build\_perf.sh中两个参数为当前环境对应值，如[图1](#fig8397185014214)所示。

    **图 1**  脚本<a name="fig8397185014214"></a>  
    ![](figures/脚本.png "脚本")

1.  然后给脚本添加执行权限：chmod +x build\_perf.sh
2.  参考以下步骤进行编译，查看帮助：./build\_perf.sh -h。

1.  每次编译前建议先清理文件
    -   清理文件：./build\_perf.sh clean
    -   深度清理文件：./build\_perf.sh distclean

2.  整体编译：./build\_perf.sh all

    执行整体编译后，会在perf\_tool/build/output/board\_install下生成perf工具及其依赖库，如下图。

    ![](figures/zh-cn_image_0000001649110112.png)

### 编译perf musl版本<a name="ZH-CN_TOPIC_0000001648936444"></a>

-   **[编译环境准备](#ZH-CN_TOPIC_0000001697176077)**  

-   **[源码编译](#ZH-CN_TOPIC_0000001697295365)**  

#### 编译环境准备<a name="ZH-CN_TOPIC_0000001697176077"></a>

1.  将[perf依赖源码下载](#ZH-CN_TOPIC_0000001672293737)下载的perf依赖源码，放在新建perf目录下。
2.  新建一个build\_musl\_perf.sh放到perf\_tool/build目录下，将下面的“脚本内容”拷贝到build\_musl\_perf.sh脚本中。

    ```
    #!/bin/bash
    # user modify compile parameter
    # cross compiler
    CROSS_PERF=aarch64-v01c01-linux-musl
    # linux-5.10 kernel root directory
    KERNEL_DIR=XXX/open_source/linux/linux-5.10.y
    # perf dependency source directory
    DEPS_DIR=XXX/open_source/linux/perf
    # color define
    YELLOW="\e[33;1m"
    GREEN="\e[32;1m"
    DONE="\033[0m"
    # compile variable
    set -e
    test -d $KERNEL_DIR || { echo -e "$YELLOW invalid kernel dir $DONE"; exit 1; }
    CUR_DIR=`pwd`
    OUPUT_DIR=${CUR_DIR}/output
    TOOLCHAIN_BASE=XXX/aarch64-v01c01-linux-musl-gcc
    CROSS=${TOOLCHAIN_BASE}/bin/${CROSS_PERF}-
    SYSROOT=${TOOLCHAIN_BASE}/target
    BUILD_DIR=${CUR_DIR}/build_deps
    PREFIX=${CUR_DIR}/deps_install
    PERF_DIR=${KERNEL_DIR}/tools/perf
    
    export PATH=${TOOLCHAIN_BASE}/bin:$PATH
    
    function build_zlib(){
    echo -e "$GREEN ====== [1/3] building zlib ====== $DONE";
    mkdir -p $BUILD_DIR $PREFIX
    if [ ! -d "$BUILD_DIR/zlib-1.2.13" ]; then
    tar xzf $DEPS_DIR/zlib-1.2.13.tar.gz -C $BUILD_DIR
    fi
    cd $BUILD_DIR/zlib-1.2.13
    CC="${CROSS}gcc -Wno-error" AR=${CROSS}ar RANLIB=${CROSS}ranlib \
    CFLAGS="--sysroot=$SYSROOT -fPIC " \
    ./configure --prefix=$PREFIX --static
    make -j$(nproc) CC=${CROSS}gcc AR=${CROSS}ar RANLIB=${CROSS}ranlib \
    CFLAGS="--sysroot=$SYSROOT -fPIC  -Wno-error"
    make install
    echo -e "$GREEN ====== zlib done ====== $DONE"
    }
    
    function build_elfutils(){
    echo -e "$GREEN ====== [2/3] building elfutils ====== $DONE";
    if [ ! -d "$BUILD_DIR/elfutils-0.188" ]; then
    tar xjf $DEPS_DIR/elfutils-0.188.tar.bz2 -C $BUILD_DIR
    fi
    cd $BUILD_DIR/elfutils-0.188
    CC=${CROSS}gcc CXX=${CROSS}g++ AR=${CROSS}ar RANLIB=${CROSS}ranlib \
    CFLAGS="--sysroot=$SYSROOT -I$PREFIX/include -fPIC  -Wno-error" \
    LDFLAGS="--sysroot=$SYSROOT -L$PREFIX/lib -L$SYSROOT/usr/lib" \
    LIBS="-lobstack -largp -lfts" \
    ac_cv_search__obstack_free="-lobstack" \
    ac_cv_search_fts_close="-lfts" \
    ac_cv_search_argp_parse="-largp" \
    ./configure --prefix=$PREFIX --host=$CROSS_PERF \
    --disable-nls --disable-debuginfod --disable-libdebuginfod \
    --with-zlib --without-bzlib --without-lzma --without-zstd
    make -j$(nproc) CC=${CROSS}gcc CXX=${CROSS}g++ AR=${CROSS}ar RANLIB=${CROSS}ranlib \
    CFLAGS="--sysroot=$SYSROOT -I$PREFIX/include -fPIC  -Wno-error" \
    LDFLAGS="--sysroot=$SYSROOT -L$PREFIX/lib -L$SYSROOT/usr/lib" \
    LIBS="-lobstack -largp -lfts" || true
    
    mkdir -p $PREFIX/include/elfutils $PREFIX/lib
    cp libelf/libelf.a libdw/libdw.a libdwfl/libdwfl.a libdwelf/libdwelf.a \
    libebl/libebl.a backends/libebl_backends.a $PREFIX/lib/
    cp libelf/elf.h libelf/gelf.h libelf/libelf.h libelf/nlist.h $PREFIX/include/
    cp libdw/dwarf.h libdw/libdw.h libdw/known-dwarf.h $PREFIX/include/
    cp libdwfl/libdwfl.h libdwelf/libdwelf.h libebl/libebl.h $PREFIX/include/
    echo -e "$GREEN ====== elfutils done ====== $DONE"
    }
    
    function build_perf(){
    echo -e "$GREEN ====== [3/3] building perf ====== $DONE";
    cd ${KERNEL_DIR}
    make -C tools/perf \
    ARCH=arm64 CROSS_COMPILE=${CROSS_PERF}- \
    CC=${CROSS_PERF}-gcc CXX=${CROSS_PERF}-g++ \
    EXTRA_CFLAGS="--sysroot=$SYSROOT -I$PREFIX/include -I$SYSROOT/usr/include -L$PREFIX/lib -L$SYSROOT/usr/lib" \
    EXTRA_LDFLAGS="--sysroot=$SYSROOT -L$PREFIX/lib -L$SYSROOT/usr/lib" \
    LIBDW_DIR=$PREFIX WERROR=0 \
    NO_LIBUNWIND=1 NO_LIBPYTHON=1 NO_LIBPERL=1 NO_SLANG=1 NO_GTK2=1 \
    NO_LIBNUMA=1 NO_LIBAUDIT=1 NO_LIBBPF=1 NO_JVMTI=1 NO_LIBCRYPTO=1 \
    NO_LIBBABELTRACE=1 NO_LIBCAP=1 NO_CORESIGHT=1
    echo -e "$GREEN ====== perf done ====== $DONE"
    }
    
    function generate_install(){
    rm -rf ${OUPUT_DIR}
    mkdir -p ${OUPUT_DIR}/bin
    cp -f ${PERF_DIR}/perf ${OUPUT_DIR}/bin
    ${CROSS_PERF}-strip -s ${OUPUT_DIR}/bin/perf
    echo -e "$GREEN ====== output ====== $DONE"
    tree ${OUPUT_DIR} || ls -lR ${OUPUT_DIR}
    }
    
    # compile parameter
    if [ ! -n "$1" ] || [ "$1" == "-h" ] || [ "$#" -gt "1" ]; then
    echo -e "${YELLOW}./build_musl_perf.sh all       : build perf for linux-5.10 (musl)${DONE}";
    echo -e "${YELLOW}./build_musl_perf.sh clean     : build clean${DONE}";
    echo -e "${YELLOW}./build_musl_perf.sh distclean : build distclean${DONE}";
    exit 0
    fi
    
    if [ "$1" == "clean" ]; then
    rm -rf $BUILD_DIR $PREFIX
    rm -rf ${OUPUT_DIR}
    cd ${PERF_DIR}
    make clean;
    fi
    
    if [ "$1" == "distclean" ]; then
    rm -rf $BUILD_DIR $PREFIX
    rm -rf ${OUPUT_DIR}
    cd ${PERF_DIR}
    make clean;
    fi
    
    if [ "$1" == "all" ]; then
    build_zlib;
    build_elfutils;
    build_perf;
    generate_install;
    fi
    ```

3.  进入perf\_tool/build/的目录：修改脚本build\_musl\_perf.sh中四个参数为当前环境对应值

    **CROSS\_PERF=arm-v01c02-linux-musleabi**

    **KERNEL\_DIR=xxx/open\_source/linux/linux-5.10.y**

    **DEPS\_DIR=xxx/open\_source/linux/perf**

    **TOOLCHAIN\_BASE=xxx/arm-v01c02-linux-musleabi-gcc**

#### 源码编译<a name="ZH-CN_TOPIC_0000001697295365"></a>

1.  给脚本添加执行权限

    chmod +x build\_musl\_perf.sh

2.  查看帮助

    ./build\_musl\_perf.sh -h

3.  清理（建议每次编译前执行）

    ./build\_musl\_perf.sh clean

4.  一键编译

    ./build\_musl\_perf.sh all

5.  执行整体编译后，会在perf\_tool/output/bin下生成perf工具

### 打开perf配置选项，重编linux内核<a name="ZH-CN_TOPIC_0000001672413733"></a>

使用perf工具时需要打开linux内核相关的perf配置选项。其步骤如下：

1.  进入linux-5.10内核源码目录后，执行：

    make ARCH=arm64 CROSS\_COMPILE=aarch64-v01c01-linux-musl- menuconfig

    注：当使用gnu工具链时，需将musl替换成gnu。

2.  开启以下四个内核配置选项

    ![](figures/zh-cn_image_0000001624093994.png)

3.  参考SDK版本包中bsp/readme\_cn.txt 内核编译步骤进行编译；
4.  生成的内核镜像即为支持perf的linux内核镜像，烧写到单板，然后配合[编译perf glibc版本及其依赖库](#ZH-CN_TOPIC_0000001672653741)章节编译的perf工具及其依赖库，即可使用。

    注：内核配置进行更改后，若业务代码存在ko，则需要根据打开了perf配置的内核对其进行重编ko。

### perf使用说明<a name="ZH-CN_TOPIC_0000001624253894"></a>

-   **[perf使用准备](#ZH-CN_TOPIC_0000001672493845)**  

-   **[perf使用方式](#ZH-CN_TOPIC_0000001623934150)**  

#### perf使用准备<a name="ZH-CN_TOPIC_0000001672493845"></a>

1.  将[打开perf配置选项，重编linux内核](#ZH-CN_TOPIC_0000001672413733)编译生成的内核镜像烧写到单板。参考SDK版本包镜像烧写方式。

    注：由于开了perf后，内核镜像会变大，uboot可能无法正常启动内核，因此，需要根据当前大小情况修改uboot的bootargs和bootcmd，以确保内核能正常起来。

2.  重启单板，mount当前perf\_tool/output/bin文件夹所在服务器。
3.  mount完成后，将perf\_tool/output/bin导出到单板的PATH，lib导出到单板的LD\_LIBRARY\_PATH环境变量中，即可执行perf命令，参考[perf使用方式](#ZH-CN_TOPIC_0000001623934150)章节。

    **export PATH="xxx/bin:$PATH"**

    注意：

    -   替换xxx路径，为当前实际路径
    -   xxx/bin目录下的可执行文件，需要添加执行权限：chmod +x -R xxx/bin/\*

#### perf使用方式<a name="ZH-CN_TOPIC_0000001623934150"></a>

-   **[常用命令](#ZH-CN_TOPIC_0000001672653745)**  

-   **[生成火焰图](#ZH-CN_TOPIC_0000001672293741)**  

-   **[采集热点汇编指令](#ZH-CN_TOPIC_0000001624093990)**  

##### 常用命令<a name="ZH-CN_TOPIC_0000001672653745"></a>

-   perf top

    实时显示系统/进程的性能统计信息

-   perf list

    查看支持的性能事件

-   perf --help

    查看帮助

##### 生成火焰图<a name="ZH-CN_TOPIC_0000001672293741"></a>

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

    ![](figures/zh-cn_image_0000001624413870.png)

5.  在服务器上执行折叠符号：

    ./stackcollapse-perf.pl out.unfold | ./flamegraph.pl \> out.svg

##### 采集热点汇编指令<a name="ZH-CN_TOPIC_0000001624093990"></a>

-   采集数据：

    perf record -e cache-misses -t tid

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

            aarch64-v01c01-linux-gnu-objdump -d  -l  xxx/xxx.o \> test1

        注：当使用musl工具链时，需将gnu替换成musl。

## 注意事项<a name="ZH-CN_TOPIC_0000001624413866"></a>

-   **[perf注意事项](#ZH-CN_TOPIC_0000001672413737)**  

### perf注意事项<a name="ZH-CN_TOPIC_0000001672413737"></a>

-   编译perf相关依赖时，需要保证编译环境能正常编译出linux-5.10内核；
-   本文档仅支持linux-5.10内核版本。

# FIQ工具<a name="ZH-CN_TOPIC_0000001707292053"></a>

>![](public_sys-resources/icon-caution.gif) **注意：** 
>Hi3516CV610 不支持 FIQ 调试工具。

FIQ是一个调试工具，可以在操作系统卡死的时候触发一个FIQ，在操作系统异常发生时，将异常现场的寄存器信息，以及操作系统的调用堆栈打印出来；具体使用方法和注意事项详见SDK版本包smp/a55\_linux/source/bsp/components/nmi\_glue/readme\_cn.txt。

