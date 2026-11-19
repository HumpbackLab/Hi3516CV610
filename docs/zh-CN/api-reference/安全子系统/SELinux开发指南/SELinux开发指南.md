---
docs-build.title: SELinux开发指南
---

# 前言<a name="ZH-CN_TOPIC_0000001631236237"></a>

**概述<a name="section184mcpsimp"></a>**

本文档主要介绍如何在产品版本上集成SELinux，及SELinux相关功能开发。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>本文档以Hi3519DV500为例，未有特殊说明，其余产品版本与Hi3519DV500内容完全一致。

**产品版本<a name="section187mcpsimp"></a>**

与本文档相对应的产品版本如下。

<a name="table190mcpsimp"></a>
<table><thead align="left"><tr id="row195mcpsimp"><th class="cellrowborder" valign="top" width="32%" id="mcps1.1.3.1.1"><p id="p197mcpsimp"><a name="p197mcpsimp"></a><a name="p197mcpsimp"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68%" id="mcps1.1.3.1.2"><p id="p199mcpsimp"><a name="p199mcpsimp"></a><a name="p199mcpsimp"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row11632185241913"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p15312149122013"><a name="p15312149122013"></a><a name="p15312149122013"></a>Hi3516D</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p1531210915205"><a name="p1531210915205"></a><a name="p1531210915205"></a>V500</p>
</td>
</tr>
<tr id="row201mcpsimp"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p203mcpsimp"><a name="p203mcpsimp"></a><a name="p203mcpsimp"></a>Hi3519D</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p205mcpsimp"><a name="p205mcpsimp"></a><a name="p205mcpsimp"></a>V500</p>
</td>
</tr>
<tr id="row15564493910"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row2144318365"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p47921410203711"><a name="p47921410203711"></a><a name="p47921410203711"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p16792101014379"><a name="p16792101014379"></a><a name="p16792101014379"></a>V610</p>
</td>
</tr>
<tr id="row128616553483"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p10460584365"><a name="p10460584365"></a><a name="p10460584365"></a>Hi3511C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p14460982363"><a name="p14460982363"></a><a name="p14460982363"></a>V100</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section206mcpsimp"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师

**修订记录<a name="section211mcpsimp"></a>**

修订记录累积了每次文档更新的说明。最新版本的文档包含以前所有文档版本的更新内容。

<a name="table1557726816410"></a>
<table><thead align="left"><tr id="row2942532716410"><th class="cellrowborder" valign="top" width="20.72%" id="mcps1.1.4.1.1"><p id="p3778275416410"><a name="p3778275416410"></a><a name="p3778275416410"></a><strong id="b5687322716410"><a name="b5687322716410"></a><a name="b5687322716410"></a>文档版本</strong></p>
</th>
<th class="cellrowborder" valign="top" width="26.119999999999997%" id="mcps1.1.4.1.2"><p id="p5627845516410"><a name="p5627845516410"></a><a name="p5627845516410"></a><strong id="b5800814916410"><a name="b5800814916410"></a><a name="b5800814916410"></a>发布日期</strong></p>
</th>
<th class="cellrowborder" valign="top" width="53.16%" id="mcps1.1.4.1.3"><p id="p2382284816410"><a name="p2382284816410"></a><a name="p2382284816410"></a><strong id="b3316380216410"><a name="b3316380216410"></a><a name="b3316380216410"></a>修改说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row5106435797"><td class="cellrowborder" valign="top" width="20.72%" headers="mcps1.1.4.1.1 "><p id="p155221742896"><a name="p155221742896"></a><a name="p155221742896"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="26.119999999999997%" headers="mcps1.1.4.1.2 "><p id="p1152254213917"><a name="p1152254213917"></a><a name="p1152254213917"></a><span id="ph17791105814542"><a name="ph17791105814542"></a><a name="ph17791105814542"></a>2026-06-30</span></p>
</td>
<td class="cellrowborder" valign="top" width="53.16%" headers="mcps1.1.4.1.3 "><p id="p95228426917"><a name="p95228426917"></a><a name="p95228426917"></a>第1次临时版本发布。</p>
</td>
</tr>
</tbody>
</table>

# SELinux介绍<a name="ZH-CN_TOPIC_0000001581035776"></a>

-   **[SELinux介绍](#ZH-CN_TOPIC_0000001630996401)**  

-   **[SELinux依赖介绍](#ZH-CN_TOPIC_0000001631115825)**  

## SELinux介绍<a name="ZH-CN_TOPIC_0000001630996401"></a>

SELinux（Security-Enhanced Linux）是一种安全增强的Linux操作系统，旨在提供更高级别的安全保护。

-   SELinux通过强制访问控制（MAC，Mandatory Access Control）机制来限制进程的访问权限，从而提高系统的安全性。
-   与传统的Linux访问控制（DAC, Discretionary Access Control）机制不同，SELinux使用了一种基于策略的访问控制模型，它将每个进程和文件都分配了一个安全上下文（Security Context），并根据预定义的策略来限制进程和文件之间的交互。这种策略是由系统管理员定义的，可以根据实际需求进行修改和调整。

更多SELinux的信息参考：[http://selinuxproject.org/page/Main_Page](http://selinuxproject.org/page/Main_Page)

## SELinux依赖介绍<a name="ZH-CN_TOPIC_0000001631115825"></a>

-   **[pcre2](#ZH-CN_TOPIC_0000001580716432)**  

-   **[libsepol](#ZH-CN_TOPIC_0000001630916365)**  

-   **[libselinux](#ZH-CN_TOPIC_0000001631235745)**  

-   **[checkpolicy](#ZH-CN_TOPIC_0000001580556628)**  

-   **[policycoreutils](#ZH-CN_TOPIC_0000001580875848)**  

-   **[refpolicy](#ZH-CN_TOPIC_0000001581035780)**  

-   **[musl-fts](#ZH-CN_TOPIC_0000001630996405)**  

### pcre2<a name="ZH-CN_TOPIC_0000001580716432"></a>

pcre2（Perl Compatible Regular Expressions 2）是一个正则表达式库，它提供了一种强大的方式来处理文本匹配和替换。PCRE2支持UTF-8、UTF-16和UTF-32编码，并提供了许多高级功能，如反向引用、零宽度断言、递归模式等。此处主要用来处理策略规则。

### libsepol<a name="ZH-CN_TOPIC_0000001630916365"></a>

libsepol是一个用于SELinux策略管理的库，它提供了一组API，用于读取、解析和操作SELinux策略。它是SELinux策略管理工具中的一个重要组成部分，可以帮助用户管理和维护SELinux策略。其主要作用包括：

-   解析和加载SELinux策略文件：libsepol可以读取和解析SELinux策略文件，将其转换为内存中的数据结构，以便后续的操作。
-   操作SELinux策略：libsepol提供了一组API，可以用于操作SELinux策略，例如添加、删除和修改SELinux策略规则等。
-   验证SELinux策略：libsepol可以验证SELinux策略的正确性，以确保其符合SELinux的安全要求。
-   支持多种策略格式：libsepol支持多种SELinux策略格式，包括二进制格式和文本格式，可以方便地进行转换和管理。

### libselinux<a name="ZH-CN_TOPIC_0000001631235745"></a>

libselinux是一个用于实现SELinux安全策略的库文件。SELinux是一种强制访问控制（MAC）机制，它可以限制进程对系统资源的访问，从而提高系统的安全性。libselinux提供了一组API，可以让开发者在应用程序中使用SELinux策略。其主要作用包括：

1.  实现SELinux安全策略：libselinux提供了一组API，可以让开发者在应用程序中使用SELinux策略。这些API包括获取和设置进程的安全上下文、检查文件或进程的安全上下文等。
2.  提高系统安全性：SELinux可以限制进程对系统资源的访问，从而提高系统的安全性。通过使用libselinux，开发者可以在应用程序中使用SELinux策略，从而进一步提高系统的安全性。
3.  支持多种安全策略：libselinux支持多种安全策略，包括MLS（Multi-Level Security）、MCS（Multi-Category Security）和RBAC（Role-Based Access Control）等。这些安全策略可以根据不同的应用场景进行选择和配置。

### checkpolicy<a name="ZH-CN_TOPIC_0000001580556628"></a>

checkpolicy是SELinux中的一个工具，用于检查SELinux策略文件的语法和语义错误。它可以帮助用户在安装或修改SELinux策略时发现错误，从而提高系统的安全性和稳定性。其主要有以下几个方面：检查策略文件的语法错误，检查策略文件的语义错误，生成策略文件。此处其作用是作为编译refpolicy的依赖工具。

### policycoreutils<a name="ZH-CN_TOPIC_0000001580875848"></a>

policycoreutils是一个用于管理SELinux策略的工具集。它包含了一系列的命令行工具，可以用于创建、修改、删除和查询SELinux策略。其作用是编译refpolicy的依赖工具。

### refpolicy<a name="ZH-CN_TOPIC_0000001581035780"></a>

refpolicy是一个基于SELinux的安全策略，用于控制进程和用户在系统中的访问权限。它定义了一系列规则和限制，以确保系统资源只能被授权的进程和用户访问，从而提高系统的安全性。其作用包括：

-   控制进程和用户的访问权限：refpolicy定义了一系列规则和限制，以确保只有授权的进程和用户才能访问系统资源。
-   防止未授权的访问：refpolicy可以防止未授权的进程和用户访问系统资源，从而提高系统的安全性。
-   简化安全管理：refpolicy提供了一种简单的方法来管理系统的安全性，可以减少管理员的工作量。
-   支持定制化：refpolicy可以根据不同的需求进行定制化，以满足不同系统的安全需求。

### musl-fts<a name="ZH-CN_TOPIC_0000001630996405"></a>

编译musl版本SELinux的依赖库（编译glibc版本的SELinux是不需要该开源软件的）。musl-fts是一个用于文件树遍历的库，它提供了一组函数，可以在文件系统中遍历目录树，并对每个文件或目录执行指定的操作。musl-fts库的主要作用是提供一种方便的方式来遍历文件系统中的目录树，以便于实现文件操作、备份、搜索等功能。它可以递归地遍历目录树，同时提供了一些过滤器，可以根据文件类型、名称、大小等条件来过滤文件。

# SELinux编译使用说明<a name="ZH-CN_TOPIC_0000001631115829"></a>

-   **[SELinux编译指导](#ZH-CN_TOPIC_0000001580716436)**  

-   **[SELinux使用说明](#ZH-CN_TOPIC_0000001581035784)**  

## SELinux编译指导<a name="ZH-CN_TOPIC_0000001580716436"></a>

>![](public_sys-resources/icon-caution.gif) **注意：** 
>在编译 SELinux 前请参考 《Hi35xxVxxx 开发环境用户指南》 搭建基础 编译环境。

本文档以Hi3519DV500芯片为例。

-   **[SELinux依赖源码下载](#ZH-CN_TOPIC_0000001630916369)**  

-   **[SDK下载](#ZH-CN_TOPIC_0000001631235749)**  

-   **[编译环境准备](#ZH-CN_TOPIC_0000001580556632)**  

-   **[源码编译](#ZH-CN_TOPIC_0000001580875852)**  

### SELinux依赖源码下载<a name="ZH-CN_TOPIC_0000001630916369"></a>

-   下载pcre2-10.40.tar.gz

    链接：[https://github.com/PCRE2Project/pcre2/releases/tag/pcre2-10.40](https://github.com/PCRE2Project/pcre2/releases/tag/pcre2-10.40)

-   下载libsepol-3.3.tar.gz

    链接：[https://github.com/SELinuxProject/selinux/releases/tag/3.3](https://github.com/SELinuxProject/selinux/releases/tag/3.3)

-   下载libselinux-3.3.tar.gz

    链接：[https://github.com/SELinuxProject/selinux/releases/tag/3.3](https://github.com/SELinuxProject/selinux/releases/tag/3.3)

-   下载checkpolicy-3.3.tar.gz

    链接：[https://github.com/SELinuxProject/selinux/releases/tag/3.3](https://github.com/SELinuxProject/selinux/releases/tag/3.3)

-   下载policycoreutils-3.3.tar.gz

    链接：[https://github.com/SELinuxProject/selinux/releases/tag/3.3](https://github.com/SELinuxProject/selinux/releases/tag/3.3)

-   下载refpolicy-2.20220520.tar.bz2

    链接：[https://github.com/SELinuxProject/refpolicy/releases/tag/RELEASE_2_20220520](https://github.com/SELinuxProject/refpolicy/releases/tag/RELEASE_2_20220520)

-   下载musl-fts-1.2.7.tar.gz

    链接：[https://github.com/void-linux/musl-fts/releases/tag/v1.2.7](https://github.com/void-linux/musl-fts/releases/tag/v1.2.7)

### SDK下载<a name="ZH-CN_TOPIC_0000001631235749"></a>

SDK版本包下载，参考版本包名，如：Hi35xxx\_SDK\_Vx.x.x.tgz

### 编译环境准备<a name="ZH-CN_TOPIC_0000001580556632"></a>

1.  新建一个空目录，将从版本包下载的“SDK压缩包（Hi35xxx\_SDK\_Vx.x.x.tgz）和SELinux目录”放于该空目录下：

    ![](figures/zh-cn_image_0000002579813616.png)

2.  将[SELinux依赖源码下载](#ZH-CN_TOPIC_0000001630916369)章节下载的SELinux相关源码，放入步骤1所示的SELinux目录下。

    ![](figures/zh-cn_image_0000002610093497.png)

### 源码编译<a name="ZH-CN_TOPIC_0000001580875852"></a>

进入[编译环境准备](#ZH-CN_TOPIC_0000001580556632)中[2](#li54961447125219)的SELinux/build/目录：修改脚本build\_selinux\_hi3516cv610.sh中，下图所示的五个参数为当前环境对应值：

![](figures/zh-cn_image_0000002579653714.png)

此外，release版本需要将环境变量编译进uboot，即修改bsp/tools/pc/uboot\_env/env\_text/hi3516cv610/nand\_env.txt文件内容为：

在bootargs末尾添加上security=selinux selinux=1

若使用release版本的SPI NOR介质，需要将BOOT\_MEDIA\_SELINUX="spi\_nand"修改为BOOT\_MEDIA\_SELINUX="spi"。

>![](public_sys-resources/icon-note.gif) **说明：** 
>SELinux默认是在release版本上支持的。
>此处以Hi3519DV500为例，执行的脚本名为：build\_selinux\_hi3519dv500.sh；其余芯片版本需将脚本名上的芯片名替换为对应芯片名字，如Hi3516CV610执行的脚本名为：build\_selinux\_hi3516cv610.sh。

参考以下步骤进行编译。

1.  整体编译：

    ./build\_selinux\_hi3519dv500.sh all

    执行完整体编译后会在SDK版本包的Hi35xxx\_SDK\_Vx.x.x /smp/a55\_linux/source/bsp/pub/hi35xxx\_xxx\_image\_xxx下生成包含SELinux功能的镜像文件：

    例如：

    ![](figures/zh-cn_image_0000001631115841.png)

2.  部分编译：
    1.  单编策略：./build\_selinux\_hi3519dv500.sh policy

        执行完单编策略后，会在SELinux/open\_source/refpolicy/out下生成策略二进制文件，将out下的内容拷贝到单板linux的文件系统中对应目录下，然后重启单板，即可完成策略的更新；

    2.  单编文件系统：./build\_selinux\_hi3519dv500.sh fs

        执行完单编文件系统后，会更新SDK版本包的Hi35xxx\_SDK\_Vx.x.x /smp/a55\_linux/source/bsp/pub/hi35xxx\_xxx\_image\_xxx目录下，文件系统对应的二进制文件；

3.  清理：
    1.  清理文件：./build\_selinux\_hi3519dv500.sh clean
    2.  深度清理文件：./build\_selinux\_hi3519dv500.sh distclean

4.  查看帮助：

    ./build\_selinux\_hi3519dv500.sh -h

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >1.  musl和glibc是两个不同的版本包
    >2.  整体编译会重编所有SDK相关驱动的ko文件
    >3.  每次编译前建议先执行：./build\_selinux\_hi3519dv500.sh clean

## SELinux使用说明<a name="ZH-CN_TOPIC_0000001581035784"></a>

-   **[烧写镜像](#ZH-CN_TOPIC_0000001630996409)**  

-   **[uboot启动参数设置](#ZH-CN_TOPIC_0000001631115833)**  

-   **[SELinux常用命令](#ZH-CN_TOPIC_0000001580716440)**  

### 烧写镜像<a name="ZH-CN_TOPIC_0000001630996409"></a>

将[源码编译](#ZH-CN_TOPIC_0000001580875852)中[1](#li969165485012)生成的镜像文件，烧写到单板上，烧写镜像：参考SDK版本包镜像烧写方式。

### uboot启动参数设置<a name="ZH-CN_TOPIC_0000001631115833"></a>

1.  烧写完后，重启单板，进入uboot命令行，设置uboot启动参数：

    ```
    setenv bootargs ‘xxx security=selinux selinux=1’
    sa;
    ```

    注：xxx代表uboot的bootargs的原始参数，release版本不需要设置该参数。

2.  重启单板，进入的即为包含SELinux功能的Linux系统，执行命令：

    ```
    cd /
    ls -Z
    ```

    预期正常结果为：

    ![](figures/zh-cn_image_0000001580716448.png)

### SELinux常用命令<a name="ZH-CN_TOPIC_0000001580716440"></a>

-   SELinux模式介绍：
    1.  enforcing: 强制模式，违反SELinux规则的行为将被阻止并记录到日志中。
    2.  permissive: 宽容模式，当违反SELinux的行为规则时，会发出警告并记录到日志中，但是不会被阻止，一般都是调试用。
    3.  disabled: 关闭SELinux，不使用SELinux。

-   SELinux命令介绍：
    1.  使能SELinux强制模式：
        1.  临时使能（主要用于调试，重启后失效），需执行命令：setenforce 1
        2.  永久使能：更改单板/etc/selinux/config中的SELINUX变量为：SELINUX=enforcing

    2.  使能SELinux宽容模式：
        1.  临时使能（主要用于调试，重启后失效），需执行命令：setenforce 0
        2.  永久使能：更改单板/etc/selinux/config中的SELINUX变量为：SELINUX=permissive

    3.  关闭SELinux：

        更改单板/etc/selinux/config中的SELINUX变量为：SELINUX=disabled

    4.  从策略二进制中，更新/mpp下的文件的上下文：restorecon -R /mpp/
    5.  查看当前目录文件的安全上下文：ls -Z

>![](public_sys-resources/icon-note.gif) **说明：** 
>通过该指南构建出来的含有SELinux功能的镜像，烧写到单板后，系统默认处于permissive状态，宽容模式，即单板系统中的/etc/selinux/config中的SELINUX变量为：SELINUX=permissive。

# 权限访问控制sample样例<a name="ZH-CN_TOPIC_0000001630916373"></a>

-   **[样例目标](#ZH-CN_TOPIC_0000001631235753)**  

-   **[sample\_vio编译及运行](#ZH-CN_TOPIC_0000001580556636)**  

-   **[sample\_vio访问控制策略实现说明](#ZH-CN_TOPIC_0000001630996413)**  

## 样例目标<a name="ZH-CN_TOPIC_0000001631235753"></a>

该权限访问控制sample以sample\_vio为例，具体为了实现：sample\_vio的进程在配置了访问控制策略后能正常访问mpp video相关的设备节点，进而其能正常运行，而其它进程因未配置相关允许访问策略，则无法访问mpp video相关的设备节点，因此其它任何进程都无法影响sample\_vio的正常运行，从而增加业务进程稳定性。

## sample\_vio编译及运行<a name="ZH-CN_TOPIC_0000001580556636"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>Hi3519DV500/Hi3516DV500的sample名为：sample\_vio；Hi3516CV610名为：sample\_vie，操作方法与Hi3519DV500/Hi3516DV500一致。

-   **[sample\_vio编译](#ZH-CN_TOPIC_0000001580875856)**  

-   **[sample\_vio运行](#ZH-CN_TOPIC_0000001581035788)**  

### sample\_vio编译<a name="ZH-CN_TOPIC_0000001580875856"></a>

参考SDK的sample编译方式，此处用到的是：sample\_vio。

### sample\_vio运行<a name="ZH-CN_TOPIC_0000001581035788"></a>

1.  当前环境参考：sdk版本包内：“Hi35xxVxxx 开发环境用户指南.pdf”，单板启动进入linux后，mount ko所在服务器到单板share目录，然后插入重编后的ko（参考SDK的ko插入方式）;
2.  将sample\_vio拷贝到单板的“/mpp/”目录下;

1.  步骤1、步骤2完成后，在单板linux下，执行以下命令：

    restorecon -R /dev/ （更新/dev/目录下设备节点的上下文）

    restorecon -R /mpp/ （更新mpp/目录下的文件的上下文）

    cd /mpp

    chmod +x sample\_vio

    setenforce 1 （使能SELinux强制模式）

2.  执行sample\_vio（参考SDK的sample\_vio的执行方式）。

## sample\_vio访问控制策略实现说明<a name="ZH-CN_TOPIC_0000001630996413"></a>

-   **[策略基本介绍](#ZH-CN_TOPIC_0000001631115837)**  

-   **[策略文件组成](#ZH-CN_TOPIC_0000001580716444)**  

-   **[策略访问控制实现](#ZH-CN_TOPIC_0000001630916377)**  

### 策略基本介绍<a name="ZH-CN_TOPIC_0000001631115837"></a>

sample\_vio访问控制策略主要提供了一系列针对mpp video相关设备节点访问的SELinux策略规则，进而让sample\_vio的进程能在打开了SELinux的Linux系统中具有访问mpp video相关设备节点的权限，进而能正常运行，而其它进程则限制了其访问mpp video相关设备节点的权限，进而无法影响sample\_vio的正常运行。

### 策略文件组成<a name="ZH-CN_TOPIC_0000001580716444"></a>

SELinux一个策略源模块一般由三个文件组成，下图为sample的策略文件组成:

![](figures/zh-cn_image_0000001630916381.png)

-   标记策略文件\(.fc\)：这个文件包括与这个模块有关的文件上下文标记语句；
-   外部接口文件\(.if\)：这个文件包括模块接口，这些接口是其它模块访问这个模块的类型和属性，一般不使用；
-   私有策略文件\(.te\)：这个文件包括了模块专用的声明和规则，通常，所有模块类型和属性声明都包括在.te文件中，以及授予这些类型和属性核心访问权的规则（allow语句）；

### 策略访问控制实现<a name="ZH-CN_TOPIC_0000001630916377"></a>

SELinux的访问控制主要是基于类型（type）进行的，对于linux中的每个对象，都设定有一个类型，因此便可通过一系列权限控制语句对进程、文件、设备节点等进行访问控制。

策略语句样例：

```
allow mpp_video_process_t mpp_video_t:chr_file { ioctl map open read write };
```

即：允许拥有mpp\_video\_process\_t类型的对象，对拥有mpp\_video\_t类型的对象，具有ioctl、map、open、read、write操作的权限。

sample\_vio策略访问控制的核心实现逻辑如[图1](#fig89221231103810)所示。

**图 1**  策略访问控制核心实现逻辑图<a name="fig89221231103810"></a>  
![](figures/策略访问控制核心实现逻辑图.png "策略访问控制核心实现逻辑图")

此外，其详细实现步骤为：

1.  类型定义：在mpp\_video.te文件中定义类型

    type mpp\_video\_process\_t; \# mpp下所有video相关进程都为该类型

    type mpp\_video\_exec\_t; \# mpp下所有video相关可执行程序都为该类型

    type mpp\_video\_t; \# mpp下所有video相关设备节点都为该类型

    type mpp\_others\_t; \# mpp下所有非video相关设备节点都为该类型

2.  mpp相关对象上下文定义：在mpp\_video.fc文件中定义mpp设备节点和sample\_vio的上下文： 即将sample\_vio设为mpp\_video\_exec\_t,将/dev目录下的video相关节点设为：mpp\_video\_t,将/dev目录下mpp相关的非video相关节点设为：mpp\_others\_t；
3.  mpp全局访问控制：在mpp\_video.te文件中定义全局访问控制，不允许非mpp\_video\_process\_t类型的对象对"mpp\_video\_t"的chr\_file文件进行任何操作：

    ```
    neverallow ~mpp_video_process_t { mpp_video_t } : chr_file { ioctl read write create setattr lock
    relabelfrom append map unlink link rename execute quotaon mounton audit_access open execmod watch
    watch_mount watch_sb watch_with_perm watch_reads };
    ```

4.  角色关联：在mpp\_video.te文件中定义角色关联语句，将用户角色sysadm\_r与mpp\_video\_process\_t、mpp\_video\_exec\_t、mpp\_others\_t、mpp\_video\_t类型关联，进而能让上述类型在访问控制中能生成有效的上下文；
5.  mpp video相关进程类型转换：在mpp\_video.te文件中定义进程类型转换语句，让user能通过运行mpp\_video\_exec\_t类型的可执行程序进而将该进程转换成mpp\_video\_process\_t类型；
6.  基础策略确定后，通过"[源码编译](#ZH-CN_TOPIC_0000001580875852)"的单编策略步骤，将生成的策略文件拷贝到单板文件系统中，然后设定SELinux为permissive模式（即让单板中的/etc/selinux/config中的SELINUX变量设置为permissive，即SELINUX=permissive），然后运行sample\_vio，查看当前控制台输出的权限拒绝提示：

    例如：audit: type=1400 audit\(8430820.660:3\): avc:  denied  \{ map \} for  pid=1592 comm="sample\_vo" path="/dev/mmz\_userdev" dev="devtmpfs" ino=318 scontext=root:sysadm\_r:sysadm\_t tcontext=system\_u:object\_r:device\_t tclass=chr\_file permissive=1

    分析拒绝原因为：sysadm\_t想要对device\_t类型的对象进行map操作被拒绝:

    -   源类型：sysadm\_t
    -   目标类型：device\_t
    -   目标对象：chr\_file
    -   拒绝访问操作：map

    因此，编写策略：allow sysadm\_t device\_t:chr\_file \{ map \}，即可解决该权限拒绝问题，重复步骤5和6，直到在SELinux的permissive模式下，不出现mpp相关类型的权限拒绝信息；

7.  将SELinux设为强制模式：参考“ 2.2.3 SELinux常用命令” ，然后运行sample\_vio，即可实现，非mpp\_video\_process\_t类型的进程无法访问mpp video设备相关节点，进而无法干扰sample\_vio正常运行的目的。

# 注意事项<a name="ZH-CN_TOPIC_0000001631235757"></a>

-   **[SELinux注意事项](#ZH-CN_TOPIC_0000001580556640)**  

## SELinux注意事项<a name="ZH-CN_TOPIC_0000001580556640"></a>

-   编译SELinux相关依赖时，需要保证编译环境能编过SDK版本包；
-   本指导文档提供的SELinux的权限控制sample，仅供参考使用，完整的策略规则，需要用户自行去完善；
-   要使SELinux的访问控制功能生效，需用户编写策略集，该版本不交付商用策略，SELinux策略参考：refpolicy

    链接：[https://github.com/SELinuxProject/refpolicy](https://github.com/SELinuxProject/refpolicy)

