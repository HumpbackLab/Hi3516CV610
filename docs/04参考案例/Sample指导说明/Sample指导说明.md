# 前言<a name="ZH-CN_TOPIC_0000001942665126"></a>

**概述<a name="section210mcpsimp"></a>**

本文描述了各个sample要展示的场景/数据流，应用场景、功能特性等以及相关注意事项，供开发者参考，方便客户快速适配修改和运行sample。

**产品版本<a name="section213mcpsimp"></a>**

与本文档相对应的产品版本如下。

<a name="table216mcpsimp"></a>
<table><thead align="left"><tr id="row221mcpsimp"><th class="cellrowborder" valign="top" width="32%" id="mcps1.1.3.1.1"><p id="p223mcpsimp"><a name="p223mcpsimp"></a><a name="p223mcpsimp"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68%" id="mcps1.1.3.1.2"><p id="p225mcpsimp"><a name="p225mcpsimp"></a><a name="p225mcpsimp"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row227mcpsimp"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row232mcpsimp"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p234mcpsimp"><a name="p234mcpsimp"></a><a name="p234mcpsimp"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p236mcpsimp"><a name="p236mcpsimp"></a><a name="p236mcpsimp"></a>V610</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section237mcpsimp"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   软硬件开发工程师

**符号约定<a name="section243mcpsimp"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table246mcpsimp"></a>
<table><thead align="left"><tr id="row251mcpsimp"><th class="cellrowborder" valign="top" width="21%" id="mcps1.1.3.1.1"><p id="p253mcpsimp"><a name="p253mcpsimp"></a><a name="p253mcpsimp"></a><strong id="b254mcpsimp"><a name="b254mcpsimp"></a><a name="b254mcpsimp"></a>符号</strong></p>
</th>
<th class="cellrowborder" valign="top" width="79%" id="mcps1.1.3.1.2"><p id="p256mcpsimp"><a name="p256mcpsimp"></a><a name="p256mcpsimp"></a><strong id="b257mcpsimp"><a name="b257mcpsimp"></a><a name="b257mcpsimp"></a>说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row259mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p261mcpsimp"><a name="p261mcpsimp"></a><a name="p261mcpsimp"></a><a name="image106"></a><a name="image106"></a><span><img id="image106" src="figures/zh-cn_image_0000001969743629.png" height="23.94" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p263mcpsimp"><a name="p263mcpsimp"></a><a name="p263mcpsimp"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row264mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p266mcpsimp"><a name="p266mcpsimp"></a><a name="p266mcpsimp"></a><a name="image107"></a><a name="image107"></a><span><img id="image107" src="figures/zh-cn_image_0000001942665150.png" height="23.94" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p268mcpsimp"><a name="p268mcpsimp"></a><a name="p268mcpsimp"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row269mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p271mcpsimp"><a name="p271mcpsimp"></a><a name="p271mcpsimp"></a><a name="image108"></a><a name="image108"></a><span><img id="image108" src="figures/zh-cn_image_0000001969863397.png" height="23.94" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p273mcpsimp"><a name="p273mcpsimp"></a><a name="p273mcpsimp"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row274mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p276mcpsimp"><a name="p276mcpsimp"></a><a name="p276mcpsimp"></a><a name="image109"></a><a name="image109"></a><span><img id="image109" src="figures/zh-cn_image_0000001969743633.png" height="23.94" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p278mcpsimp"><a name="p278mcpsimp"></a><a name="p278mcpsimp"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p279mcpsimp"><a name="p279mcpsimp"></a><a name="p279mcpsimp"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row280mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p282mcpsimp"><a name="p282mcpsimp"></a><a name="p282mcpsimp"></a><a name="image110"></a><a name="image110"></a><span><img id="image110" src="figures/zh-cn_image_0000001942665146.png" height="23.94" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p284mcpsimp"><a name="p284mcpsimp"></a><a name="p284mcpsimp"></a>对正文中重点信息的补充说明。</p>
<p id="p285mcpsimp"><a name="p285mcpsimp"></a><a name="p285mcpsimp"></a>“说明”不是安全警示信息，不涉及人身、设备及环境伤害信息。</p>
</td>
</tr>
</tbody>
</table>

**修订记录<a name="section286mcpsimp"></a>**

修订记录累积了每次文档更新的说明。最新版本的文档包含以前所有文档版本的更新内容。

<a name="table1581764818129"></a>
<table><thead align="left"><tr id="row1381884812127"><th class="cellrowborder" valign="top" width="11.18%" id="mcps1.1.4.1.1"><p id="p1781884871215"><a name="p1781884871215"></a><a name="p1781884871215"></a>版本</p>
</th>
<th class="cellrowborder" valign="top" width="19.89%" id="mcps1.1.4.1.2"><p id="p88189482122"><a name="p88189482122"></a><a name="p88189482122"></a>修订日期</p>
</th>
<th class="cellrowborder" valign="top" width="68.93%" id="mcps1.1.4.1.3"><p id="p681884810121"><a name="p681884810121"></a><a name="p681884810121"></a>修订说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row1881894851213"><td class="cellrowborder" valign="top" width="11.18%" headers="mcps1.1.4.1.1 "><p id="p88181248151211"><a name="p88181248151211"></a><a name="p88181248151211"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="19.89%" headers="mcps1.1.4.1.2 "><p id="p781811487127"><a name="p781811487127"></a><a name="p781811487127"></a>2026-06-30</p>
</td>
<td class="cellrowborder" valign="top" width="68.93%" headers="mcps1.1.4.1.3 "><p id="p1881834810121"><a name="p1881834810121"></a><a name="p1881834810121"></a>第一次临时版本发布</p>
</td>
</tr>
</tbody>
</table>

# Sample使用注意事项<a name="ZH-CN_TOPIC_0000001942665134"></a>

-   **[MMZ buffer进程隔离](#ZH-CN_TOPIC_0000001969743609)**  

-   **[Sensor适配说明](#ZH-CN_TOPIC_0000001942824450)**  

## MMZ buffer进程隔离<a name="ZH-CN_TOPIC_0000001969743609"></a>

mmz buffer进程隔离特性介绍参见《MPP 媒体处理软件 V6.0 开发参考》的“1.4 mmz buffer进程隔离”章节。

<a name="table313mcpsimp"></a>
<table><thead align="left"><tr id="row320mcpsimp"><th class="cellrowborder" valign="top" width="8.91%" id="mcps1.1.5.1.1"><p xml:lang="zh-CN" id="p322mcpsimp"><a name="p322mcpsimp"></a><a name="p322mcpsimp"></a>序号</p>
</th>
<th class="cellrowborder" valign="top" width="25.480000000000004%" id="mcps1.1.5.1.2"><p xml:lang="zh-CN" id="p324mcpsimp"><a name="p324mcpsimp"></a><a name="p324mcpsimp"></a>简要描述</p>
</th>
<th class="cellrowborder" valign="top" width="52.739999999999995%" id="mcps1.1.5.1.3"><p xml:lang="zh-CN" id="p326mcpsimp"><a name="p326mcpsimp"></a><a name="p326mcpsimp"></a>详细描述</p>
</th>
<th class="cellrowborder" valign="top" width="12.870000000000001%" id="mcps1.1.5.1.4"><p xml:lang="zh-CN" id="p328mcpsimp"><a name="p328mcpsimp"></a><a name="p328mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row330mcpsimp"><td class="cellrowborder" valign="top" width="8.91%" headers="mcps1.1.5.1.1 "><p id="entry331mcpsimpp0"><a name="entry331mcpsimpp0"></a><a name="entry331mcpsimpp0"></a>1</p>
</td>
<td class="cellrowborder" valign="top" width="25.480000000000004%" headers="mcps1.1.5.1.2 "><p xml:lang="zh-CN" id="p333mcpsimp"><a name="p333mcpsimp"></a><a name="p333mcpsimp"></a>PQ工具使用前需关闭进程隔离</p>
</td>
<td class="cellrowborder" valign="top" width="52.739999999999995%" headers="mcps1.1.5.1.3 "><p xml:lang="zh-CN" id="p335mcpsimp"><a name="p335mcpsimp"></a><a name="p335mcpsimp"></a>PQ工具作为调试工具，使用前需通过加载ot_mmz.ko时设置模块参数mem_process_isolation=0关闭mmz buffer的进程隔离属性。</p>
</td>
<td class="cellrowborder" valign="top" width="12.870000000000001%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row337mcpsimp"><td class="cellrowborder" valign="top" width="8.91%" headers="mcps1.1.5.1.1 "><p id="entry338mcpsimpp0"><a name="entry338mcpsimpp0"></a><a name="entry338mcpsimpp0"></a>2</p>
</td>
<td class="cellrowborder" valign="top" width="25.480000000000004%" headers="mcps1.1.5.1.2 "><p xml:lang="zh-CN" id="p340mcpsimp"><a name="p340mcpsimp"></a><a name="p340mcpsimp"></a>mpp/tools使用注意事项</p>
</td>
<td class="cellrowborder" valign="top" width="52.739999999999995%" headers="mcps1.1.5.1.3 "><p xml:lang="zh-CN" id="p342mcpsimp"><a name="p342mcpsimp"></a><a name="p342mcpsimp"></a>mpp/tools是单独的进程，dump图像数据时会受制于mmz buffer进程隔离机制。</p>
<a name="ul163233722513"></a><a name="ul163233722513"></a><ul id="ul163233722513"><li>dump sample进程或者其它业务进程的图像数据时，需要按《MPP 媒体处理软件 V6.0 开发参考》的“mmz buffer进程隔离”章节里描述的三种方式之一操作。</li><li>对于dump sample进程图像数据，已经写好了部分示例，可按sample目录的《readme》操作。</li></ul>
</td>
<td class="cellrowborder" valign="top" width="12.870000000000001%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## Sensor适配说明<a name="ZH-CN_TOPIC_0000001942824450"></a>

由于版本默认sensor为HY006-3814-0011，如需适配新sensor，主要涉及以下适配改动：

1.  修改sensor时钟，相关寄存器配置说明参考《Hi3516CV610 超高清智慧视觉 SoC 用户指南》的“3.2.4 CRG寄存器概览”小节（基址是 0x1101\_0000）。

    <a name="table20273135818548"></a>
    <table><thead align="left"><tr id="row1129035818547"><th class="cellrowborder" valign="top" width="15.310000000000002%" id="mcps1.1.4.1.1"><p id="p82901589543"><a name="p82901589543"></a><a name="p82901589543"></a>偏移地址</p>
    </th>
    <th class="cellrowborder" valign="top" width="29.59%" id="mcps1.1.4.1.2"><p id="p9290958125419"><a name="p9290958125419"></a><a name="p9290958125419"></a>名称</p>
    </th>
    <th class="cellrowborder" valign="top" width="55.1%" id="mcps1.1.4.1.3"><p id="p1229035811544"><a name="p1229035811544"></a><a name="p1229035811544"></a>描述</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row42909582547"><td class="cellrowborder" valign="top" width="15.310000000000002%" headers="mcps1.1.4.1.1 "><p id="p1829018583543"><a name="p1829018583543"></a><a name="p1829018583543"></a>0x8440</p>
    </td>
    <td class="cellrowborder" valign="top" width="29.59%" headers="mcps1.1.4.1.2 "><p id="p1729075818546"><a name="p1729075818546"></a><a name="p1729075818546"></a>PERI_CRG8464</p>
    </td>
    <td class="cellrowborder" valign="top" width="55.1%" headers="mcps1.1.4.1.3 "><p id="p16290115820549"><a name="p16290115820549"></a><a name="p16290115820549"></a>SENSOR0时钟复位配置寄存器</p>
    </td>
    </tr>
    <tr id="row729145817544"><td class="cellrowborder" valign="top" width="15.310000000000002%" headers="mcps1.1.4.1.1 "><p id="p1529185812546"><a name="p1529185812546"></a><a name="p1529185812546"></a>0x8460</p>
    </td>
    <td class="cellrowborder" valign="top" width="29.59%" headers="mcps1.1.4.1.2 "><p id="p229115835416"><a name="p229115835416"></a><a name="p229115835416"></a>PERI_CRG8472</p>
    </td>
    <td class="cellrowborder" valign="top" width="55.1%" headers="mcps1.1.4.1.3 "><p id="p5291558195413"><a name="p5291558195413"></a><a name="p5291558195413"></a>SENSOR1时钟复位配置寄存器</p>
    </td>
    </tr>
    </tbody>
    </table>

    适配sys\_config，参考SENSOR\_NAME\_HY006\_3814\_0011宏定义适配新增新sensor宏定义SENSOR\_NAME\_xxx和对应代码流程，以下以sensor时钟24M为例：

    1.  sys\_config修改

        位置：SDK包/smp/a7\_linux/source/interdrv/sysconfig/

        修改点：

        ![](figures/zh-cn_image_0000002232412844.png)

    1.  load3516cv610\_xx适配传参

        位置：SDK包/smp/a7\_linux\_source/out/ko/load3516cv610

        修改点：

        ![](figures/zh-cn_image_0000002267290785.png)

2.  适配sample

    编译sample前，需要确定使用哪种sensor，默认为HY006\_3814\_0011\_MIPI\_4M\_30FPS\_10BIT，如新增sensor，可搜索参考HY006\_3814\_0011\_MIPI\_4M\_30FPS\_10BIT宏定义相关修改适配，确定下来后才能对sample进行编译，并在加载ko前修改load脚本或通过传入命令参数的方式进行加载。

    修改的文件：Makefile.param

    位置：SDK包/soc/drivers/mpp/sample/

    修改点：

    ![](figures/zh-cn_image_0000002267295221.png)

# 快速入门指导<a name="ZH-CN_TOPIC_0000001969863373"></a>

-   **[aiisp](#ZH-CN_TOPIC_0000002201038664)**  

-   **[audio](#ZH-CN_TOPIC_0000002200878876)**  

-   **[awb\_online\_calibration](#ZH-CN_TOPIC_0000002235745161)**  

-   **[bcd](#ZH-CN_TOPIC_0000002235919101)**  

-   **[calcflicker](#ZH-CN_TOPIC_0000002235785329)**  

-   **[fast\_ae](#ZH-CN_TOPIC_0000002200745070)**  

-   **[ir\_auto](#ZH-CN_TOPIC_0000002235745165)**  

-   **[lsc\_online\_cali](#ZH-CN_TOPIC_0000002200904886)**  

-   **[kol](#ZH-CN_TOPIC_0000002236038945)**  

-   **[quick\_start\_demo](#ZH-CN_TOPIC_0000002200878880)**  

-   **[region](#ZH-CN_TOPIC_0000002222119801)**  

-   **[scene\_auto](#ZH-CN_TOPIC_0000002235919105)**  

-   **[security\_subsys](#ZH-CN_TOPIC_0000002236038949)**  

-   **[smart\_ae](#ZH-CN_TOPIC_0000002235785333)**  

-   **[spi\_lcd](#ZH-CN_TOPIC_0000002201038672)**  

-   **[svp](#ZH-CN_TOPIC_0000002200878884)**  

-   **[svc\_venc](#ZH-CN_TOPIC_0000002235919109)**  

-   **[uvc](#ZH-CN_TOPIC_0000002236038953)**  

-   **[venc](#ZH-CN_TOPIC_0000002235919113)**  

-   **[vgs](#ZH-CN_TOPIC_0000002200803672)**  

-   **[vie](#ZH-CN_TOPIC_0000001969863381)**  

## aiisp<a name="ZH-CN_TOPIC_0000002201038664"></a>

本章介绍如何使用aibnr模型，实现低照度降噪的效果。

-   **[代码流程](#ZH-CN_TOPIC_0000002238282873)**  

-   **[sample用例介绍](#ZH-CN_TOPIC_0000002238203033)**  

### 代码流程<a name="ZH-CN_TOPIC_0000002238282873"></a>

1.  启动数据流通路，从前往后分别启动各媒体模块（VI、VPSS、VENC......）。
2.  初始化aibnr模块，详细使用参考接口ss\_mpi\_aibnr\_init。
3.  加载aibnr的模型文件，详细使用参考接口ss\_mpi\_aibnr\_load\_model。
4.  设置aibnr的算法相关配置参数，详细使用请参考接口ss\_mpi\_aibnr\_set\_cfg。
5.  使能aibnr的数据流开关，详细使用请参考接口ss\_mpi\_aibnr\_enable。
6.  设置aibnr的属性，详细使用请参考接口ss\_mpi\_aibnr\_set\_attr。
7.  停止业务时，需要先关闭aibnr数据流开关，再卸载aibnr的模型文件，最后去初始化aibnr模块，详细使用请参考接口ss\_mpi\_aibnr\_disable、ss\_mpi\_aibnr\_unload\_model、ss\_mpi\_aibnr\_exit。

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >本章节涉及的相关接口均参考《AIISP 开发参考》“AIBNR API参考”章节。
    >加载ko脚本时需要指定模块参数-profile 0或者-profile 2。
    >线性普通模型推荐在12帧场景下应用，线性时域pro模型推荐在5帧场景下应用。

具体操作流程如[图1](#fig2341207137)所示。

**图 1**  代码操作流程图<a name="fig2341207137"></a>  
![](figures/代码操作流程图.png "代码操作流程图")

### sample用例介绍<a name="ZH-CN_TOPIC_0000002238203033"></a>

-   **[AIBNR线性普通模式](#ZH-CN_TOPIC_0000002203282640)**  

-   **[AIBNR线性时域模式](#ZH-CN_TOPIC_0000002203122860)**  

#### AIBNR线性普通模式<a name="ZH-CN_TOPIC_0000002203282640"></a>

1.  应用场景：AIBNR线性普通场景。
2.  用例功能：线性普通模式下，通过高ISO模型和低ISO模型的切换，实现不同照度下的图像清晰度提升。
3.  操作流程

    可参考[代码流程](#ZH-CN_TOPIC_0000002238282873)章节，其中加载的aibnr模型包含高ISO和低ISO两种模型，既可以手动指定使用高ISO模型或低ISO模型，又可以根据配置的ISO段自动选择模型，参考接口ss\_mpi\_aibnr\_set\_model\_attr。

1.  数据流图如[图1](#fig122011362354)所示。

**图 1**  数据流图<a name="fig122011362354"></a>  
![](figures/数据流图.png "数据流图")

#### AIBNR线性时域模式<a name="ZH-CN_TOPIC_0000002203122860"></a>

1.  应用场景：时域降噪场景。
2.  用例功能：时域模型细节表现更好，可以优化普通模型细节粗的问题。
3.  操作流程

    可参考[代码流程](#ZH-CN_TOPIC_0000002238282873)章节，其中加载的aibnr模型是pro时域模型。

1.  数据流图如[图1](#fig3821184993512)所示。

**图 1**  数据流图<a name="fig3821184993512"></a>  
![](figures/数据流图-0.png "数据流图-0")

## audio<a name="ZH-CN_TOPIC_0000002200878876"></a>

audio总共提供了6个sample用例，主要包括AI、AENC、ADEC、AO四大模块的接口调用流程，以下对各个用例分别进行介绍。

>![](public_sys-resources/icon-note.gif) **说明：** 
>本节涉及的相关接口参考《MPP 媒体处理软件 V6.0 开发参考》的“音频”章节。

-   **[sample\_audio\_ai\_ao](#ZH-CN_TOPIC_0000002250550597)**  

-   **[sample\_audio\_ai\_aenc](#ZH-CN_TOPIC_0000002250470509)**  

-   **[sample\_audio\_adec\_ao](#ZH-CN_TOPIC_0000002215630610)**  

-   **[sample\_audio\_ai\_vqe\_process\_ao](#ZH-CN_TOPIC_0000002215470810)**  

-   **[sample\_audio\_ai\_to\_ao\_sys\_chn](#ZH-CN_TOPIC_0000002250550601)**  

-   **[sample\_audio\_ai\_to\_ext\_resample](#ZH-CN_TOPIC_0000002250470513)**  

### sample\_audio\_ai\_ao<a name="ZH-CN_TOPIC_0000002250550597"></a>

1.  用例功能：主要演示AI录音，AO播放相关接口调用流程。一般没有AI录音送AO播放的实际应用场景。
2.  代码流程

1.  音频模块初始化，参考ss\_mpi\_audio\_init接口。
2.  设置AI设备属性，使能AI设备和通道，参考ss\_mpi\_ai\_set\_pub\_attr、ss\_mpi\_ai\_enable、ss\_mpi\_ai\_enable\_chn等接口。
3.  设置AO设备属性，使能AO设备和通道，参考ss\_mpi\_ao\_set\_pub\_attr、ss\_mpi\_ao\_enable、ss\_mpi\_ao\_enable\_chn等接口。
4.  配置内置ACODEC的采样率、输入方式、输入输出音量，参考OT\_ACODEC\_SET\_I2S1\_FS、OT\_ACODEC\_SET\_MIXER\_MIC、OT\_ACODEC\_SET\_INPUT\_VOLUME、OT\_ACODEC\_SET\_OUTPUT\_VOLUME等ioctl接口。
5.  绑定AO通道到AI通道，或者创建线程从AI获取音频帧送往AO进行播放，参考ss\_mpi\_sys\_bind、ss\_mpi\_ai\_get\_frame、ss\_mpi\_ao\_send\_frame等接口。

1.  数据流图

![](figures/zh-cn_image_0000002250477057.png)

### sample\_audio\_ai\_aenc<a name="ZH-CN_TOPIC_0000002250470509"></a>

1.  用例功能：主要演示AI录音，AENC编码相关接口调用流程。
2.  代码流程

1.  音频模块初始化，参考ss\_mpi\_audio\_init接口。
2.  设置AI设备属性，使能AI设备和通道，参考ss\_mpi\_ai\_set\_pub\_attr、ss\_mpi\_ai\_enable、ss\_mpi\_ai\_enable\_chn等接口。
3.  配置内置ACODEC的采样率、输入方式、输入输出音量，参考OT\_ACODEC\_SET\_I2S1\_FS、OT\_ACODEC\_SET\_MIXER\_MIC、OT\_ACODEC\_SET\_INPUT\_VOLUME、OT\_ACODEC\_SET\_OUTPUT\_VOLUME等ioctl接口。
4.  创建编码通道，参考ss\_mpi\_aenc\_create\_chn接口。
5.  绑定AI通道到AENC通道，或者创建线程从AI获取音频帧送往AENC进行编码，参考ss\_mpi\_sys\_bind、ss\_mpi\_ai\_get\_frame、ss\_mpi\_aenc\_send\_frame等接口。

1.  数据流图

![](figures/zh-cn_image_0000002215477370.png)

### sample\_audio\_adec\_ao<a name="ZH-CN_TOPIC_0000002215630610"></a>

1.  用例功能：主要演示ADEC解码，AO播放相关接口调用流程。
2.  代码流程

1.  音频模块初始化，参考ss\_mpi\_audio\_init接口。
2.  创建解码通道，参考ss\_mpi\_adec\_create\_chn接口。
3.  设置AO设备属性，使能AO设备和通道，参考ss\_mpi\_ao\_set\_pub\_attr、ss\_mpi\_ao\_enable、ss\_mpi\_ao\_enable\_chn等接口。
4.  配置内置ACODEC的采样率、输入方式、输入输出音量，参考OT\_ACODEC\_SET\_I2S1\_FS、OT\_ACODEC\_SET\_MIXER\_MIC、OT\_ACODEC\_SET\_INPUT\_VOLUME、OT\_ACODEC\_SET\_OUTPUT\_VOLUME等ioctl接口。
5.  绑定ADEC通道到AO通道，参考ss\_mpi\_sys\_bind接口。
6.  创建线程从码流文件中读取数据送往解码通道进行解码，参考ss\_mpi\_adec\_send\_end\_of\_stream接口。

1.  数据流图

![](figures/zh-cn_image_0000002215637178.png)

### sample\_audio\_ai\_vqe\_process\_ao<a name="ZH-CN_TOPIC_0000002215470810"></a>

1.  用例功能：主要演示AI录音并开启声音质量增强（VQE）功能，AO播放相关接口调用流程。
2.  代码流程

1.  音频模块初始化，参考ss\_mpi\_audio\_init接口。
2.  设置AI设备属性，使能AI设备和通道，参考ss\_mpi\_ai\_set\_pub\_attr、ss\_mpi\_ai\_enable、ss\_mpi\_ai\_enable\_chn等接口。
3.  设置AI通道VQE属性，使能通道VQE，参考ss\_mpi\_ai\_set\_record\_vqe\_attr、ss\_mpi\_ai\_set\_talk\_vqe\_attr、ss\_mpi\_ai\_set\_talk\_vqe\_v2\_attr、ss\_mpi\_ai\_enable\_vqe等接口。
4.  设置AO设备属性，使能AO设备和通道，参考ss\_mpi\_ao\_set\_pub\_attr、ss\_mpi\_ao\_enable、ss\_mpi\_ao\_enable\_chn等接口。
5.  配置内置ACODEC的采样率、输入方式、输入输出音量，参考OT\_ACODEC\_SET\_I2S1\_FS、OT\_ACODEC\_SET\_MIXER\_MIC、OT\_ACODEC\_SET\_INPUT\_VOLUME、OT\_ACODEC\_SET\_OUTPUT\_VOLUME等ioctl接口。
6.  绑定AO通道到AI通道，或者创建线程从AI获取音频帧送往AO进行播放，参考ss\_mpi\_sys\_bind、ss\_mpi\_ai\_get\_frame、ss\_mpi\_ao\_send\_frame等接口。

1.  数据流图

![](figures/zh-cn_image_0000002250557181.png)

### sample\_audio\_ai\_to\_ao\_sys\_chn<a name="ZH-CN_TOPIC_0000002250550601"></a>

1.  用例功能：主要演示AI录音，AO系统音通道播放相关接口调用流程。
2.  代码流程

1.  音频模块初始化，参考ss\_mpi\_audio\_init接口。
2.  设置AI设备属性，使能AI设备和通道，参考ss\_mpi\_ai\_set\_pub\_attr、ss\_mpi\_ai\_enable、ss\_mpi\_ai\_enable\_chn等接口。
3.  设置AO设备属性，使能AO设备和通道，参考ss\_mpi\_ao\_set\_pub\_attr、ss\_mpi\_ao\_enable、ss\_mpi\_ao\_enable\_chn等接口。
4.  使能AO系统音通道，系统音通道号为OT\_AO\_SYS\_CHN\_ID，参考ss\_mpi\_ao\_enable\_chn接口。
5.  配置内置ACODEC的采样率、输入方式、输入输出音量，参考OT\_ACODEC\_SET\_I2S1\_FS、OT\_ACODEC\_SET\_MIXER\_MIC、OT\_ACODEC\_SET\_INPUT\_VOLUME、OT\_ACODEC\_SET\_OUTPUT\_VOLUME等ioctl接口。
6.  绑定AO通道到AI通道，或者创建线程从AI获取音频帧送往AO进行播放，参考ss\_mpi\_sys\_bind、ss\_mpi\_ai\_get\_frame、ss\_mpi\_ao\_send\_frame等接口。

1.  数据流图

![](figures/zh-cn_image_0000002250477061.png)

### sample\_audio\_ai\_to\_ext\_resample<a name="ZH-CN_TOPIC_0000002250470513"></a>

1.  用例功能：主要演示AI录音，使用vqe\_res重采样功能库进行重采样相关接口调用流程。
2.  代码流程

1.  音频模块初始化，参考ss\_mpi\_audio\_init接口。
2.  设置AI设备属性，使能AI设备和通道，参考ss\_mpi\_ai\_set\_pub\_attr、ss\_mpi\_ai\_enable、ss\_mpi\_ai\_enable\_chn等接口。
3.  配置内置ACODEC的采样率、输入方式、输入输出音量，参考OT\_ACODEC\_SET\_I2S1\_FS、OT\_ACODEC\_SET\_MIXER\_MIC、OT\_ACODEC\_SET\_INPUT\_VOLUME、OT\_ACODEC\_SET\_OUTPUT\_VOLUME等ioctl接口。
4.  获取vqe\_res库对外接口符号，可以使用静态注册方式，也可以使用动态加载的方式，参考OT\_VQE\_USE\_STATIC\_MODULE\_REGISTER功能宏的使用。
5.  创建线程从AI获取帧，送vqe\_res库处理接口进行重采样，将重采样后的数据存为文件，参考ss\_mpi\_ai\_get\_frame、ss\_resample\_process接口。

1.  数据流图

![](figures/zh-cn_image_0000002215477374.png)

## awb\_online\_calibration<a name="ZH-CN_TOPIC_0000002235745161"></a>

1.  应用场景：量产标定AWB静态系数。
2.  用例功能：通过修正AWB的静态白平衡系数实现个体差异校正。
3.  操作流程

1.  初始化vio模块，参考函数sample\_vio\_sys\_init。
2.  启动vi模块，参考函数sample\_vio\_start\_vi。
3.  vi绑定venc，参考函数sample\_comm\_vi\_bind\_venc。
4.  等待ae状态稳定，参考函数awb\_calib\_check\_ae\_status。
5.  标定AWB静态系数，参考函数awb\_calib\_get\_corr\_gain，参考接口ss\_mpi\_isp\_get\_lightbox\_gain。
6.  获取标定结果，参考接口ot\_isp\_awb\_calibration\_gain。
7.  去初始化vi模块，参考函数sample\_awb\_cali\_stop\_prev。

>![](public_sys-resources/icon-note.gif) **说明：** 
>以上操作流程的接口均参考《ISP开发参考》文档。

1.  数据流图

    详细数据流图请参考《ISP开发参考》“AWB量产标定工具”章节。

## bcd<a name="ZH-CN_TOPIC_0000002235919101"></a>

bcd sample用于演示婴儿哭声检测算法BCD相关接口调用流程。

-   **[代码流程](#ZH-CN_TOPIC_0000002215643210)**  

### 代码流程<a name="ZH-CN_TOPIC_0000002215643210"></a>

1.  初始化哭声检测模块，配置算法参数，参考ss\_baby\_crying\_detection\_init接口。
2.  从哭声码流文件循环读取数据送算法处理接口进行检测，算法检测到哭声后会调用配置的回调函数，参考ss\_baby\_crying\_detection\_process接口。
3.  去初始化哭声检测模块，参考ss\_baby\_crying\_detection\_deinit接口。

>![](public_sys-resources/icon-note.gif) **说明：** 
>本节涉及的相关接口参考《哭声检测 API参考》。

## calcflicker<a name="ZH-CN_TOPIC_0000002235785329"></a>

应用场景：本用例针对如电视机，电脑显示屏等有固定频率频闪的显示设备设计的频闪检测算法。对这种大屏幕进行频闪检测，并设置对应的曝光时间，进行自动抗闪。

说明：

详细功能描述及相关接口请参考《ISP开发参考》“Auto Flicker Type Detection”章节。

本章节介绍如果使用频闪检测sample检测画面中出现的工频闪。具体请参考《ISP开发参考》“工频闪类型自适应Sample用例处理流程”章节。

## fast\_ae<a name="ZH-CN_TOPIC_0000002200745070"></a>

本章节介绍如何使用fast\_ae做通路快启，快速收敛曝光。

-   **[代码流程](#ZH-CN_TOPIC_0000002210369450)**  

-   **[sample使用指南](#ZH-CN_TOPIC_0000002245449317)**  

### 代码流程<a name="ZH-CN_TOPIC_0000002210369450"></a>

1.  使用sample\_comm\_vi\_start\_sensor启动mipi\_rx和时钟。
2.  调用sensor接口pfn\_set\_init配置sensor初始化序列和曝光，以及ae快速收敛使能。
3.  通路初始化\(不包含sensor\)。
4.  待通路收敛后，调用hi\_mpi\_isp\_query\_exposure\_info，获取并打印收敛后曝光参数。
5.  保存码流，退出通路。

### sample使用指南<a name="ZH-CN_TOPIC_0000002245449317"></a>

快速收敛曝光需区分有光敏快速收敛和无光敏快速收敛。

-   有光敏快速收敛包含曝光初始值的查询和AE快速收敛算法。
-   无光敏快速收敛只包含AE快速收敛算法。

-   **[有光敏快速收敛](#ZH-CN_TOPIC_0000002210529262)**  

-   **[无光敏快速收敛](#ZH-CN_TOPIC_0000002245369465)**  

#### 有光敏快速收敛<a name="ZH-CN_TOPIC_0000002210529262"></a>

1.  不同照度下，执行fast\_ae获取收敛后状态，将光敏输出与fast\_ae结果绑定，绘制成曝光表。
2.  使用快启时，通过光敏值输出，查询曝光表中对应的曝光结果。
3.  将曝光结果作为初始值用于fast\_ae的输入实现快速收敛。

#### 无光敏快速收敛<a name="ZH-CN_TOPIC_0000002245369465"></a>

在最常用的场景下，执行fast\_ae获取收敛后状态，将该结果作为fast\_ae初始值。

## ir\_auto<a name="ZH-CN_TOPIC_0000002235745165"></a>

在光照条件不好（如夜晚）的场景，白天使用的滤光片成像效果不好，需要切换到红外滤光片，提升成像效果。本章节介绍如何实现自动切换滤光片的功能。

-   **[代码流程](#ZH-CN_TOPIC_0000002203965674)**  

-   **[sample用例介绍](#ZH-CN_TOPIC_0000002204125510)**  

### 代码流程<a name="ZH-CN_TOPIC_0000002203965674"></a>

1.  配置ir\_auto管脚复用，参考《SYS\_CONFIG 配置指南》"IR\_AUTO管脚复用”章节。
2.  启动数据通路，从前往后分别启动各媒体模型（VI、VPSS、VENC）。
3.  启动切换滤光片的线程。
4.  获取切换状态（ir\_switch），详细使用请参考ss\_mpi\_isp\_ir\_auto接口（具体参考《ISP开发参考》文档）。
5.  根据切换状态（ir\_switch），切换滤光片并调整颜色参数（饱和度、WB和CCM的参数，红外场景为黑白场景，不需要调整颜色）。

代码流程如[图1](#fig14257199569)所示。

**图 1**  ir\_auto代码流程<a name="fig14257199569"></a>  
![](figures/ir_auto代码流程.png "ir_auto代码流程")

### sample用例介绍<a name="ZH-CN_TOPIC_0000002204125510"></a>

>![](public_sys-resources/icon-notice.gif) **须知：** 
>请将ir calibaration中获取到的Rgain和Bgain范围值作为ir auto的参数输入。

-   **[ir calibration](#ZH-CN_TOPIC_0000002238885873)**  

-   **[ir auto](#ZH-CN_TOPIC_0000002239045713)**  

#### ir calibration<a name="ZH-CN_TOPIC_0000002238885873"></a>

1.  应用场景：ss\_mpi\_isp\_ir\_auto参数标定：获取红外场景下的WB的Rgain和Bgain范围，此范围为自动切换滤光片的判断标准。
2.  用例功能：红外滤光片下，输出ss\_mpi\_isp\_ir\_auto参数中WB的Rgain和Bgain范围：rg\_max、rg\_min、bg\_max、bg\_min。
3.  操作流程

1.  启动切换滤光片的线程
2.  滤光片切换到红外滤光片
3.  获取WB统计信息，计算出相关阈值并输出

#### ir auto<a name="ZH-CN_TOPIC_0000002239045713"></a>

1.  应用场景：根据当前场景以及对应的参数范围，自动切换滤光片。
2.  用例功能：传入对应的ISO阈值、WB参数范围，获取到当前是否需要进行切换的状态。如果需要切换，则调度GPIO的接口，控制对应的管脚，从而控制滤光片开关。
3.  操作流程

1.  启动切换滤光片的线程
2.  传入对应的ISO阈值、WB参数范围，获取切换状态\(ir\_switch\)，详细使用参考ss\_mpi\_isp\_ir\_auto接口（具体请参考《ISP开发参考》文档）
3.  切换状态为OT\_ISP\_IR\_SWITCH\_TO\_IR时，切换到ir\(红外\)状态
    1.  调节饱和度为0、不做WB增益、调节CCM为线性
    2.  通过GPIO控制滤光片，切换到ir\(红外\)状态

4.  切换状态为OT\_ISP\_IR\_SWITCH\_TO\_NORMAL时，切换到normal\(自然光\)状态
    1.  通过GPIO控制滤光片，切换到normal\(自然光\)状态
    2.  调节饱和度、WB、CCM为自动模式

## lsc\_online\_cali<a name="ZH-CN_TOPIC_0000002200904886"></a>

lsc标定旨在减少由于镜头光学特性导致的图像边缘暗角现象。lsc可通过Mesh网格或Radial同心圆的方式统计图像亮度分布，计算校正增益，并对其进行补偿，进而提升图像质量。

当前提供离线工具与在线sample两种标定方式，本章节将介绍对单一光源的在线sample Mesh LSC标定功能，运行sample程序后即可得到标定参数及校正后数据。离线工具部分可参考《图像质量调试工具使用指南》“MLSC标定”章节。

**实现流程<a name="section1222571620473"></a>**

在lsc\_online\_cali目录下编译完成后即可得到可执行文件，执行./sample\_lsc\_online\_cali -h可查看各sample执行指令，如./sample\_lsc\_online\_cali 0 6，6表示标定精度。sample执行完成后即可得到标定参数及校正后数据。

1.  见lsc\_online\_cali.c文件，sample\_lsc\_usage函数查看sample执行指令格式。
2.  sample\_lsc\_cali\_start\_prev函数表示起整个通路，包括会获取sensor的一些配置，初始化vi及vpss等相关的一些配置。
3.  sample\_lsc\_run函数即做一些vi相关的配置，在线抓取一帧raw数据，准备进行标定。
4.  mesh\_calibration\_proc函数表示开始执行lsc标定算法，保存校正后的raw数据。
5.  最终调用mpi接口ss\_mpi\_isp\_mesh\_shading\_calibration完成标定，涉及算法的描述可参考《ISP开发参考》“Mesh Shading”章节和《ISP图像调优指南》“Mesh Lens Shading”章节。
6.  sample\_lsc\_cali\_stop\_prev函数表示退出整个通路。

>![](public_sys-resources/icon-note.gif) **说明：** 
>详细功能描述及相关接口请参考《ISP开发参考》“MeshShading量产标定工具”章节。
>MLSC标定原理、标定序列采集要求、PQTools标定工具使用说明请参考《图像质量调试工具使用指南》“MLSC标定”章节。

## kol<a name="ZH-CN_TOPIC_0000002236038945"></a>

kol sample的使用，详细请参考文档《KOL模式使用指南》。

## quick\_start\_demo<a name="ZH-CN_TOPIC_0000002200878880"></a>

请参考《Hi35xxVxxx 快速启动优化指南》的“快启sample说明”小节。

## region<a name="ZH-CN_TOPIC_0000002222119801"></a>

本章节将介绍如何在VI（chn）、VPSS（grp、chn）、VENC（chn）上叠加不同类型的区域，达到显示位图、色块、线框、线条的效果。

-   **[代码流程](#ZH-CN_TOPIC_0000002195725970)**  

-   **[sample用例介绍](#ZH-CN_TOPIC_0000002231170957)**  

### 代码流程<a name="ZH-CN_TOPIC_0000002195725970"></a>

1.  启动数据流通路，从前往后分别启动各媒体模块（VI、VPSS、VENC......）
2.  创建所需的区域（overlay、cover、line......），详细使用参考接口ss\_mpi\_rgn\_create
3.  设置区域的相关属性，并将其绑定到媒体模块上（VI的chn、VPSS的grp、chn、VENC的chn......），详细使用请参考接口 ss\_mpi\_rgn\_attach\_to\_chn/ss\_mpi\_rgn\_attach\_to\_dev。

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >本文涉及的相关接口均参考《MPP 媒体处理软件 V6.0 开发参考》“区域管理”章节。

4.  停止业务时，需要先对绑定在媒体模块上的所有区域解绑 \(Detach region\)，才能开始对媒体模块进行后续的销毁操作 \(Destroy region\)。

具体操作流程如[图1](#fig14475102220596)所示。

**图 1**  代码流程图<a name="fig14475102220596"></a>  
![](figures/代码流程图.png "代码流程图")

### sample用例介绍<a name="ZH-CN_TOPIC_0000002231170957"></a>

-   **[VI COVEREX](#ZH-CN_TOPIC_0000002195765644)**  

-   **[VENC OVERLAY](#ZH-CN_TOPIC_0000002195925244)**  

-   **[VPSS GRP COVER](#ZH-CN_TOPIC_0000002231285461)**  

-   **[VPSS CHN COVER](#ZH-CN_TOPIC_0000002231170961)**  

-   **[VPSS CHN CORNER\_RECT](#ZH-CN_TOPIC_0000002195765648)**  

-   **[VPSS CHN CORNER\_RECTEX](#ZH-CN_TOPIC_0000002195925248)**  

-   **[VPSS CHN LINEEX](#ZH-CN_TOPIC_0000002231285465)**  

-   **[VENC OVERLAY DRAW LINE](#ZH-CN_TOPIC_0000002231170965)**  

#### VI COVEREX<a name="ZH-CN_TOPIC_0000002195765644"></a>

1.  应用场景：在VI的输出码流上操作。
    -   对画面的某块区域进行遮挡时，可以对指定区域叠加纯色块。
    -   重点突出画面的某块区域或某个目标，可以使用空心框圈出来。例如人脸识别时，有一线框框住人脸。

1.  用例功能：在VI的码流上显示1个实心矩形，1个空心矩形，1个空心四边形，如[图1](#fig14287350152813)所示。

**图 1**  效果示例图<a name="fig14287350152813"></a>  
![](figures/效果示例图.png "效果示例图")

1.  操作流程

1.  创建 COVEREX 区域，参考接口 ss\_mpi\_rgn\_create
2.  设置 COVEREX 相关属性（坐标、大小、形状），参考接口 ss\_mpi\_rgn\_attach\_to\_chn 中的属性 ss\_rgn\_chn\_attr
3.  将 COVEREX 绑定到 VI chn上，参考接口 ss\_mpi\_rgn\_attach\_to\_chn
4.  将 COVEREX 从 VI chn 上解绑，参考接口 ss\_mpi\_rgn\_detach\_from\_chn
5.  销毁 COVEREX，参考接口 ss\_mpi\_rgn\_destroy

1.  COVEREX的数据流图如[图2](#fig64931037182510)所示。

    **图 2**  COVEREX的数据流图<a name="fig64931037182510"></a>  
    ![](figures/COVEREX的数据流图.png "COVEREX的数据流图")

#### VENC OVERLAY<a name="ZH-CN_TOPIC_0000002195925244"></a>

1.  应用场景：在VENC的码流上操作。
    -   可以在画面上显示中文、英文、数字，例如在每一帧画面显示时间戳，1秒或10秒更新一次。
    -   可以对叠加在画面上的图片进行整体或局部更新，对于特定像素格式的图片，还可以分别设置图片的前景和后景的透明度，以达到需要的显示效果。

2.  用例功能：在VENC的码流上显示8个位图。这8个位图的原图是同一个，通过转换为不同像素格式进行呈现。像素格式分别为 ARGB1555、ARGB4444、CLUT2、CLUT4、CLUT2\_2X2、CLUT4\_2X2、CLUT2\_4X4、CLUT4\_4X4
3.  位图使用
    -   SDK包提供了根据不同像素格式将BMP图转化为相应内存形式的方法，具体可参考如下文件：SDK包/soc/drivers/mpp/sample/common/loadbmp.c
    -   只有将位图转化为内存形式后，才能对位图进行叠加、更新等相应的操作
    -   位图更新的方法有两种，通过调用相应接口来实现：set\_bmp 或 get\_canvas + update\_canvas。其中要实现局部更新，只能使用接口 get\_canvas + update\_canvas

4.  效果呈现

    ![](figures/zh-cn_image_0000002195935602.png)

5.  操作流程

1.  创建 OVERLAY 区域，参考接口 ss\_mpi\_rgn\_create（overlay的像素格式、背景色、大小等属性也在此接口设置）
2.  设置 OVERLAY 属性，参考接口 ss\_mpi\_rgn\_attach\_to\_chn 中的属性 ss\_rgn\_chn\_attr
3.  将 OVERLAY 绑定到 VENC chn 上，参考接口 ss\_mpi\_rgn\_attach\_to\_chn
4.  将位图读入内存，参考 sample 中的 region\_mst\_load\_bmp
5.  将位图载入 OVERLAY，参考接口ss\_mpi\_rgn\_set\_bmp/ss\_mpi\_rgn\_get\_canvas\_info + ss\_mpi\_rgn\_update\_canvas
6.  将 OVERLAY 从 VENC chn 上解绑，参考接口 ss\_mpi\_rgn\_detach\_from\_chn
7.  销毁 OVERLAY，参考接口 ss\_mpi\_rgn\_destroy

1.  OVERLAY的数据流图如[图1](#fig5738018204616)所示。

**图 1**  OVERLAY的数据流图<a name="fig5738018204616"></a>  
![](figures/OVERLAY的数据流图.png "OVERLAY的数据流图")

#### VPSS GRP COVER<a name="ZH-CN_TOPIC_0000002231285461"></a>

1.  应用场景：在VPSS GRP的码流上操作，VPSS的一个GRP能够对接多个chn，也就是多个chn能同时出一样的码流，这就是VPSS GRP的一出多。如果希望多个chn上的码流在相同位置增加遮挡效果，可直接在 GRP上叠加 COVER。而无需对每一个chn进行同样的操作。
2.  用例功能：在VPSS GRP的码流上叠加一个COVER，实现遮挡效果，如[图1](#fig14672832109)所示。

**图 1**  GRP COVER效果图<a name="fig14672832109"></a>  
![](figures/GRP-COVER效果图.png "GRP-COVER效果图")

1.  操作流程

1.  创建 COVER 区域，参考接口 ss\_mpi\_rgn\_create
2.  设置 COVER 相关属性（坐标、大小、形状），参考接口 ss\_mpi\_rgn\_attach\_to\_dev 中的属性 ss\_rgn\_chn\_attr
3.  将 COVER 绑定到 VPSS grp 上，参考接口 ss\_mpi\_rgn\_attach\_to\_dev
4.  将 COVER 从 VPSS grp 上解绑，参考接口 ss\_mpi\_rgn\_detach\_from\_dev
5.  销毁 COVER，参考接口 ss\_mpi\_rgn\_destroy

1.  GRP COVER数据流图如[图2](#fig51974541487)所示。

**图 2**  GRP COVER数据流图<a name="fig51974541487"></a>  
![](figures/GRP-COVER数据流图.png "GRP-COVER数据流图")

#### VPSS CHN COVER<a name="ZH-CN_TOPIC_0000002231170961"></a>

1.  应用场景：在VPSS chn的码流上操作，如果VPSS的一个grp只对接一个chn，那么无论在grp上还是在chn的码流上实现遮挡功能，都一样。但是如果是一个grp对接多个chn，而且想分别在每个chn的码流上实现位置、大小不同的遮挡效果，那么只能分别对每个chn进行叠加自定义的COVER。
2.  用例功能：在VPSS chn的码流上叠加一个实心COVER，一个空心COVER，效果如[图1](#fig1163011395338)所示。

**图 1**  效果图<a name="fig1163011395338"></a>  
![](figures/效果图.png "效果图")

1.  操作流程

1.  创建 COVER 区域，参考接口 ss\_mpi\_rgn\_create
2.  设置 COVER 相关属性（坐标、大小、形状），参考接口 ss\_mpi\_rgn\_attach\_to\_chn 中的属性 ss\_rgn\_chn\_attr
3.  将 COVER 绑定到 VPSS chn 上，参考接口 ss\_mpi\_rgn\_attach\_to\_chn
4.  将 COVER 从 VPSS chn 上解绑，参考接口 ss\_mpi\_rgn\_detach\_from\_chn
5.  销毁 COVER，参考接口 ss\_mpi\_rgn\_destroy

1.  COVER数据流图如[图2](#fig162711635164419)所示。

**图 2**  COVER数据流图<a name="fig162711635164419"></a>  
![](figures/COVER数据流图.png "COVER数据流图")

#### VPSS CHN CORNER\_RECT<a name="ZH-CN_TOPIC_0000002195765648"></a>

1.  应用场景：在VPSS chn的码流上操作，如果需要在码流上需要专门突出某个目标或某块区域，可以使用角框或线框对其进行标记。例如人脸识别。
2.  用例功能：在VPSS chn的码流上叠加一个CORNER\_RECT，实现使用角框对画面中某个区域进行标记的效果。如[图1](#fig19682134518147)所示。

**图 1**  CORNER\_RECT效果图<a name="fig19682134518147"></a>  
![](figures/CORNER_RECT效果图.png "CORNER_RECT效果图")

1.  操作流程

1.  创建 CORNER\_RECT 区域，参考接口 ss\_mpi\_rgn\_create
2.  设置 CORNER\_RECT 相关属性（坐标、大小、形状），参考接口 ss\_mpi\_rgn\_attach\_to\_chn 中的属性 ss\_rgn\_chn\_attr
3.  将 CORNER\_RECT 绑定到 VPSS chn 上，参考接口 ss\_mpi\_rgn\_attach\_to\_chn
4.  将 CORNER\_RECT 从 VPSS chn 上解绑，参考接口 ss\_mpi\_rgn\_detach\_from\_chn
5.  销毁 CORNER\_RECT ，参考接口 ss\_mpi\_rgn\_destroy

1.  CORNER\_RECT数据流图如[图2](#fig619413211462)所示。

**图 2**  CORNER\_RECT数据流图<a name="fig619413211462"></a>  
![](figures/CORNER_RECT数据流图.png "CORNER_RECT数据流图")

#### VPSS CHN CORNER\_RECTEX<a name="ZH-CN_TOPIC_0000002195925248"></a>

1.  应用场景：在VPSS chn的码流上操作，如果需要在码流上需要专门突出某个目标或某块区域，可以使用角框或线框对其进行标记，例如人脸识别。
2.  用例功能：在VPSS chn的码流上叠加一个CORNER\_RECTEX，实现使用角框对画面中某个区域进行标记的效果。如[图1](#fig48714142915)所示。

**图 1**  CORNER\_RECTEX效果图<a name="fig48714142915"></a>  
![](figures/CORNER_RECTEX效果图.png "CORNER_RECTEX效果图")

1.  操作流程

1.  创建 CORNER\_RECTEX 区域，参考接口 ss\_mpi\_rgn\_create
2.  设置 CORNER\_RECTEX 相关属性（坐标、大小、形状），参考接口 ss\_mpi\_rgn\_attach\_to\_chn 中的属性 ss\_rgn\_chn\_attr
3.  将 CORNER\_RECTEX 绑定到 VPSS chn 上，参考接口 ss\_mpi\_rgn\_attach\_to\_chn
4.  将 CORNER\_RECTEX 从 VPSS chn 上解绑，参考接口 ss\_mpi\_rgn\_detach\_from\_chn
5.  销毁 CORNER\_RECTEX ，参考接口 ss\_mpi\_rgn\_destroy

1.  CORNER\_RECTEX数据流图如[图2](#fig92119547344)所示。

**图 2**  CORNER\_RECTEX数据流图<a name="fig92119547344"></a>  
![](figures/CORNER_RECTEX数据流图.png "CORNER_RECTEX数据流图")

#### VPSS CHN LINEEX<a name="ZH-CN_TOPIC_0000002231285465"></a>

1.  应用场景：VPSS chn的码流上操作，在码流上实现画直线段的功能。根据自身需求，能够通过多次画线来实现任意多边形的效果。但线段数量有限制，具体可查看《MPP 媒体处理软件 V6.0 开发参考》“区域管理”章节。
2.  用例功能：在VPSS chn的码流上叠加4条长度不同的直线段。效果如[图1](#fig123101903817)所示。

**图 1**  LINEEX效果图<a name="fig123101903817"></a>  
![](figures/LINEEX效果图.png "LINEEX效果图")

1.  操作流程

1.  创建 LINEEX 区域，参考接口 ss\_mpi\_rgn\_create
2.  设置 LINEEX 相关属性（坐标、大小、形状），参考接口 ss\_mpi\_rgn\_attach\_to\_chn 中的属性 ss\_rgn\_chn\_attr
3.  将 LINEEX 绑定到 VPSS chn 上，参考接口 ss\_mpi\_rgn\_attach\_to\_chn
4.  将 LINEEX 从 VPSS chn 上解绑，参考接口 ss\_mpi\_rgn\_detach\_from\_chn
5.  销毁 LINEEX ，参考接口 ss\_mpi\_rgn\_destroy

1.  LINEEX数据流图如[图2](#fig857934755112)所示。

**图 2**  LINEEX数据流图<a name="fig857934755112"></a>  
![](figures/LINEEX数据流图.png "LINEEX数据流图")

#### VENC OVERLAY DRAW LINE<a name="ZH-CN_TOPIC_0000002231170965"></a>

1.  应用场景：在VENC的码流上操作，并实现画直线段的功能，而且没有数量的限制。可用在人脸识别数量较多的场景，弥补COVER、CORNER\_RECT数量不够用的情况。
2.  用例功能：分别创建像素格式为 ARGB1555、ARGB4444、CLUT2、CLUT4、CLUT2\_2X2、CLUT4\_2X2、CLUT2\_4X4、CLUT4\_4X4，背景色透明的 OVERLAY 区域，叠加到码流上，在各个 OVERLAY 上画多条直线段。效果如[图1](#fig882718389544)所示。

**图 1**  OVERLAY DRAW LINE效果图<a name="fig882718389544"></a>  
![](figures/OVERLAY-DRAW-LINE效果图.png "OVERLAY-DRAW-LINE效果图")

1.  操作流程

1.  创建 OVERLAY 区域，参考接口 ss\_mpi\_rgn\_create（overlay的像素格式、背景色、大小等属性也在此接口设置）
2.  设置 OVERLAY 属性，参考接口 ss\_mpi\_rgn\_attach\_to\_chn 中的属性 ss\_rgn\_chn\_attr
3.  将 OVERLAY 绑定到 VENC chn 上，参考接口 ss\_mpi\_rgn\_attach\_to\_chn
4.  将位图读入内存，参考 sample 中的 region\_mst\_load\_bmp
5.  将位图载入 OVERLAY，参考接口 ss\_mpi\_rgn\_set\_bmp/ss\_mpi\_rgn\_get\_canvas\_info + ss\_mpi\_rgn\_update\_canvas
6.  分别在各个 OVERLAY 上画直线段，参考 sample 中的 sample\_region\_do\_osd\_drawline
7.  将 OVERLAY 从 VENC  chn 上解绑，参考接口 ss\_mpi\_rgn\_detach\_from\_chn
8.  销毁 OVERLAY，参考接口 ss\_mpi\_rgn\_destroy

1.  OVERLAY DRAW LINE数据流图[图2](#fig147313118113)所示。

**图 2**  OVERLAY DRAW LINE数据流图<a name="fig147313118113"></a>  
![](figures/OVERLAY-DRAW-LINE数据流图.png "OVERLAY-DRAW-LINE数据流图")

## scene\_auto<a name="ZH-CN_TOPIC_0000002235919105"></a>

详细内容请参考《图像自适应 使用说明》文档。

scene\_auto的运行依赖业务进程先创建的媒体通路，所以先运行业务进程。默认与scene\_auto搭配运行的sample是vie，在运行之前将vie和scene\_auto进行编译，sample\_vie，sample\_scene，param/sensor\_xxx一起放在板上。

1.  先运行sample\_vie 0并选择一个mode，选择0后如图所示。

    ![](figures/zh-cn_image_0000002238920417.png)

1.  用telnet再打开一个命令窗口，运行scene\_auto，根据提示先选择1进行初始化并加载ini参数，然后选择videomode index 0或1即可运行，按4可退出。运行过程中可以输入2暂停，输入3重新选择videomode index 0或1后继续运行。

    ![](figures/zh-cn_image_0000002210470384.png)

    >![](public_sys-resources/icon-notice.gif) **须知：** 
    >前面所选择的videomode index 0/1，代表了不同的图像参数，对应于config\_cfgaccess\_hd.ini中的scene\_param\_N。

## security\_subsys<a name="ZH-CN_TOPIC_0000002236038949"></a>

本章节介绍在linux平台中，sample对多个安全模块中的用例演示。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>index为1-11，index为7时会失败，需要在sample\_rsa.c文件中，添加公私钥priv\_key与pub\_key。

1.  sample编译

    ```
    cd source/mpp/sample/security_subsys
    make -j
    ```

    sample\_cipher目录 source/mpp/sample/security\_subsys/

    ko文件夹目录source/out/ko/

2.  sample运行描述

1.  加载ko示例

    ```
    cd ko/load3516cv610/
    ./load3516cv610_20g_debug -mmz_start 0x44000000 -i
    cd ..
    insmod ot_otp.ko
    ```

2.  执行用例

    ./sample\_cipher <index\>

    ![](figures/zh-cn_image_0000002217976044.png)

1.  用例描述

    REE侧与TEE侧都支持，执行用例相关接口详见《安全子系统 API 参考》。

    **表 1**  算法对应列表

    <a name="table789455003311"></a>
    <table><thead align="left"><tr id="row589417505339"><th class="cellrowborder" valign="top" width="22.99%" id="mcps1.2.3.1.1"><p id="p589475053312"><a name="p589475053312"></a><a name="p589475053312"></a>算法名称</p>
    </th>
    <th class="cellrowborder" valign="top" width="77.01%" id="mcps1.2.3.1.2"><p id="p1389418508332"><a name="p1389418508332"></a><a name="p1389418508332"></a>算法描述</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row1489495003315"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p14894250203312"><a name="p14894250203312"></a><a name="p14894250203312"></a>sample_symc_clearkey</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p118947503338"><a name="p118947503338"></a><a name="p118947503338"></a>aes算法cbc,ofb,cfb,ctr,ccm和gcm模式使用明文key进行加解密运算</p>
    </td>
    </tr>
    <tr id="row1689415011338"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p9274191823615"><a name="p9274191823615"></a><a name="p9274191823615"></a>sample_symc_rootkey</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p158940501337"><a name="p158940501337"></a><a name="p158940501337"></a>aes算法cbc,ofb,cfb,ctr模式使用roottkey进行加解密运算</p>
    </td>
    </tr>
    <tr id="row118943503331"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p02731418183619"><a name="p02731418183619"></a><a name="p02731418183619"></a>sample_symc_mac</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p1689416502336"><a name="p1689416502336"></a><a name="p1689416502336"></a>基于对称秘钥分组加密算法的消息认证码</p>
    </td>
    </tr>
    <tr id="row158940508331"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p227301812369"><a name="p227301812369"></a><a name="p227301812369"></a>sample_hash</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p58941950173319"><a name="p58941950173319"></a><a name="p58941950173319"></a>hash克隆，单包数据计算，多次update，hmac计算</p>
    </td>
    </tr>
    <tr id="row108941850173310"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p427341843618"><a name="p427341843618"></a><a name="p427341843618"></a>sample_pbkdf2</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p38942505333"><a name="p38942505333"></a><a name="p38942505333"></a>使用sha224，sha256，sm3派生密钥</p>
    </td>
    </tr>
    <tr id="row1489435023317"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p22731518183615"><a name="p22731518183615"></a><a name="p22731518183615"></a>sample_trng</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p108945507339"><a name="p108945507339"></a><a name="p108945507339"></a>生成随机数</p>
    </td>
    </tr>
    <tr id="row4894155063311"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p16272818103611"><a name="p16272818103611"></a><a name="p16272818103611"></a>sample_rsa</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p6894115083312"><a name="p6894115083312"></a><a name="p6894115083312"></a>rsa公钥加密、私钥解密，私钥签名、公钥验证</p>
    </td>
    </tr>
    <tr id="row15894185073313"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p1327291853616"><a name="p1327291853616"></a><a name="p1327291853616"></a>sample_ecc</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p689475063316"><a name="p689475063316"></a><a name="p689475063316"></a>ECC公私钥对生成，检查点在ECC曲线上，ECDH密钥交换，私钥签名、公钥验证</p>
    </td>
    </tr>
    <tr id="row189418504334"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p2272818133617"><a name="p2272818133617"></a><a name="p2272818133617"></a>sample_sm4</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p8894115017331"><a name="p8894115017331"></a><a name="p8894115017331"></a>sm4算法使用clearkey和rootkey进行加解密</p>
    </td>
    </tr>
    <tr id="row158941350103312"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p425611853618"><a name="p425611853618"></a><a name="p425611853618"></a>sample_sm3</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p3894135093315"><a name="p3894135093315"></a><a name="p3894135093315"></a>hash克隆，单包数据计算，多次update，hmac-sm3计算</p>
    </td>
    </tr>
    <tr id="row9894185083313"><td class="cellrowborder" valign="top" width="22.99%" headers="mcps1.2.3.1.1 "><p id="p6894350123319"><a name="p6894350123319"></a><a name="p6894350123319"></a>sample_sm2</p>
    </td>
    <td class="cellrowborder" valign="top" width="77.01%" headers="mcps1.2.3.1.2 "><p id="p9894175011331"><a name="p9894175011331"></a><a name="p9894175011331"></a>SM2公钥加密、私钥解密，签名验证、检查点在ECC曲线上</p>
    </td>
    </tr>
    </tbody>
    </table>

## smart\_ae<a name="ZH-CN_TOPIC_0000002235785333"></a>

本章节介绍如何使用目标检测算法，实现智能ae功能。接口文档参考《智能PQ 使用指导》

**图 1**  智能AE的作用流程<a name="fig10317154445417"></a>  
![](figures/智能AE的作用流程.png "智能AE的作用流程")

-   **[代码流程](#ZH-CN_TOPIC_0000002245671073)**  

-   **[数据流图](#ZH-CN_TOPIC_0000002210631016)**  

### 代码流程<a name="ZH-CN_TOPIC_0000002245671073"></a>

1.  启动数据通路
2.  启动目标检测算法线程
3.  调用hi\_mpi\_smartae\_update\_roi\_info将检测结果配置到isp中，收敛ae曝光
4.  将检测结果配置到region，在最终画面绘制人脸/人形框

### 数据流图<a name="ZH-CN_TOPIC_0000002210631016"></a>

![](figures/zh-cn_image_0000002245807357.png)

## spi\_lcd<a name="ZH-CN_TOPIC_0000002201038672"></a>

硬件环境搭建适配参考：

以Hi3516CV610-20S单板为例，lcd屏幕管脚与单板连接管脚对应关系如[表1](#table7551151173711)所示。详细的硬件设计指导，请参考《Hi3516CV610 硬件设计用户指南（QFN）》。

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
<td class="cellrowborder" valign="top" width="43.85438543854385%" headers="mcps1.2.4.1.3 "><p id="p413642263710"><a name="p413642263710"></a><a name="p413642263710"></a>接4.3欧姆电阻到地</p>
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

1.  注意事项
    1.  sample spi\_lcd的功能是用spi\_lcd屏幕显示输出图像。
    2.  首先准备好一块spi\_lcd屏幕，spi\_lcd屏幕按照[表1](#table7551151173711)连接。spi\_lcd sample不能直接运行，需要手动去编译相应的spi\_lcd屏幕驱动，加载屏幕驱动和ot\_spi\_dma\_transfer.ko之后才可验证。
    3.  灌码流作为输入源时，需要适配软解码ffmpeg，详见sample中readme.txt文件。

1.  执行选项

    sample使用包含两个选项，一个是sensor输入，一个是灌码流输入。通路获取数据帧后送spi\_lcd屏幕显示。

1.  数据流程

    **图 1** **数据流程**<a name="fig142018488147"></a>  
    ![](figures/数据流程.png "数据流程")

## svp<a name="ZH-CN_TOPIC_0000002200878884"></a>

本章主要介绍SVP的相关Sample，主要包括IVE和SVP\_NPU两个模块的示例代码。

-   **[IVE](#ZH-CN_TOPIC_0000002247861805)**  

-   **[SVP\_NPU](#ZH-CN_TOPIC_0000002212861732)**  

-   **[AIComponent](#ZH-CN_TOPIC_0000002247781761)**  

### IVE<a name="ZH-CN_TOPIC_0000002247861805"></a>

IVE总共提供了9个Sample，主要包含了

1.  Canny,<complete\>:0, part canny;1,complete canny. \(FILE-\>IVE-\>FILE\)

    Canny 操作是一种经典的边缘检测算法，Sample中共提供了两种不同的实现方式，主要区别在于是否包含了完整的Canny步骤。Sample中读取灰度图进行边缘检测，得到运算后的检测结果图并保存为文件，两种Canny边缘提取流程如[图1](#fig429714182919)所示。

    **图 1**  Canny边缘提取<a name="fig429714182919"></a>  
    ![](figures/Canny边缘提取.png "Canny边缘提取")

    -   part canny 仅实现了Canny算法的部分步骤，只进行了滤波和梯度计算，省略了极大值抑制和双阈值检测。特点是实现简单，计算速度快，边缘检测效果较差，容易出现噪声或断裂的边缘，适用于对实时性要求高，但对边缘精度要求不高的场景。

        核心步骤：

        ①梯度计算 ss\_mpi\_ive\_mag\_and\_ang；

        ②阈值化处理 ss\_mpi\_ive\_threshold\_u16。

        part canny边缘检测效果如[图2](#fig1566154516577)所示。

        **图 2**  part canny<a name="fig1566154516577"></a>  
        ![](figures/part-canny.png "part-canny")

    -   complete canny 严格遵循了Canny算法的所有步骤，包括高斯滤波、梯度计算、非极大值抑制、双阈值检测和边缘连接。特点是实现复杂，计算量较大，边缘检测效果较好，能够提取出连续、清晰的边缘。

        核心步骤：

        ① ss\_mpi\_ive\_canny\_hys\_edge 灰度图的Canny边缘提取的前半部：求梯度、计算梯度幅值幅角、磁滞阈值化及非极大抑制。

        ② ss\_mpi\_ive\_canny\_edge 灰度图的Canny边缘提取的后半部：连接边缘点，形成Canny边缘图。

        complete canny边缘检测效果如[图3](#fig14934831175910)所示。

        **图 3**  complete canny<a name="fig14934831175910"></a>  
        ![](figures/complete-canny.png "complete-canny")

2.  Gmm2. \(FILE-\>IVE-\>FILE\)

    Gmm2背景建模示例。主要演示了如何利用Gmm2实现建模，提取前景。Gmm2建模提取前景流程如[图4](#fig773824413816)所示。

    **图 4**  Gmm2建模提取前景流程<a name="fig773824413816"></a>  
    ![](figures/Gmm2建模提取前景流程.png "Gmm2建模提取前景流程")

    Gmm2效果如[图5](#fig10612153665612)和[图6](#fig1929845805619)所示。

    **图 5**  Gmm2示例输入的视频帧<a name="fig10612153665612"></a>  
    ![](figures/Gmm2示例输入的视频帧.png "Gmm2示例输入的视频帧")

    **图 6**  识别到的背景和前景<a name="fig1929845805619"></a>  
    ![](figures/识别到的背景和前景.png "识别到的背景和前景")

3.  MemoryTest. \(FILE-\>IVE-\>FILE\)

    DMA操作示例。主要演示了如何创建直接内存访问任务。sample流程示例如[图7](#fig1424454192014)所示。

    **图 7**  MemoryTest流程<a name="fig1424454192014"></a>  
    ![](figures/MemoryTest流程.png "MemoryTest流程")

4.  Sobel. \(FILE-\>IVE-\>FILE\)

    Sobel示例，主要演示了Sobel的用法，同时演示了mmz\_alloc\_cache、flush\_cache的正确用法。主要流程如[图8](#fig1677182372815)所示。

    **图 8**  Sobel流程<a name="fig1677182372815"></a>  
    ![](figures/Sobel流程.png "Sobel流程")

5.  St Lk. \(FILE-\>IVE-\>FILE\)

    ShiTomasi + LK 示例。主要演示了如何利用角点提取及LK跟踪，具体实现流程如[图9](#fig129705500430)所示。

    **图 9**  ShiTomasi + LK 流程<a name="fig129705500430"></a>  
    ![](figures/ShiTomasi-+-LK-流程.png "ShiTomasi-+-LK-流程")

6.  PerspTrans. \(FILE-\>IVE-\>FILE\)

    透视变换示例。主要演示了如何根据输入源图的区域位置和点对信息做相应的透视变换，透视变换流程如下[图10](#fig157141320183016)所示。

    核心API：ss\_mpi\_ive\_persp\_trans，详细API接口描述及配置参数可参考《IVE API 参考》。

    **图 10**  透视变换流程<a name="fig157141320183016"></a>  
    ![](figures/透视变换流程.png "透视变换流程")

7.  Occlusion detected. \(VI-\>VPSS-\>IVE-\>VENC\)

    检测摄像头是否被遮挡的示例实现，通过检测VI传入的视频帧，识别摄像头是否有遮挡，当检测到遮挡时在控制台打印告警信息，检测流程如[图11](#fig193781186114)所示。

    核心代码：sample\_ive\_od\_proc，演示了实现遮挡检测的接口调用。

    **图 11**  遮挡检测流程<a name="fig193781186114"></a>  
    ![](figures/遮挡检测流程.png "遮挡检测流程")

8.  Motion detected. \(VI-\>VPSS-\>IVE-\>VGS-\>VENC\)

    移动侦测示例，移动侦测是通过分析图像或视频序列来检测场景中的运动目标。sample演示了如何利用md实现移动侦测，通过检测VI传入的视频帧，对运动物体进行画框，并编码保存成文件。移动侦测流程如下[图12](#fig192801216269)所示。

    **图 12**  移动侦测流程<a name="fig192801216269"></a>  
    ![](figures/移动侦测流程.png "移动侦测流程")

9.  Resize. \(FILE-\>IVE-\>FILE\)

    图像大小缩放示例，示例演示了对YUV420SP格式的图像大小镜像缩小并保存输出图像。

    核心API：ss\_mpi\_ive\_resize，详细API接口描述及配置参数可参考《IVE API 参考》。

    Sample Resize效果如[图13](#fig14822205175012)所示。

    **图 13**  Resize效果<a name="fig14822205175012"></a>  
    ![](figures/Resize效果.png "Resize效果")

如需根据业务调整以上Sample对应配置的接口参数，请参考《IVE API 参考》进行配置。

### SVP\_NPU<a name="ZH-CN_TOPIC_0000002212861732"></a>

SVP\_NPU共提供了6个sample，主要包括代表性智能模型的示例代码，以及一些NPU主要功能的接口调用流程。

Sample代码中提供了NPU通用智能模型接口的调用流程，接口调用如[图1](#fig73121905010)所示。

**图 1**  通用模型推理流程<a name="fig73121905010"></a>  
![](figures/通用模型推理流程.png "通用模型推理流程")

SVP\_NPU Sample的基本调用流程都是一致的，主要包括ACL初始化、模型加载推理和资源释放三个方面。下面对各个Sample的特点进行介绍：

1.  **svp\_acl\_resnet50**

    resnet50模型示例代码，主要演示了NPU加载resnet50模型，并推理单张图片的过程。

    应用场景：NPU 分类网模型的加载推理，以及如何处理分类网模型的推理结果。

    核心代码：sample\_common\_svp\_npu\_output\_classification\_result，通过获取分类网输出结果，对每种类的分值进行排序，并输出分值最高的前五个分类。

2.  **svp\_acl\_resnet50\_multi\_thread**

    NPU推理多线程示例代码，在svp\_acl\_resnet50的基础上，加入了多线程的实现。

    核心代码：sample\_svp\_npu\_acl\_model\_execute\_multithread，通过创建多个NPU task, 将任务分发给不同线程，从而达到多线程调用NPU任务的效果。

3.  **svp\_acl\_resnet50\_dynamic\_batch\_with\_mem\_cached**

    动态batch示例代码，主要演示了如何调用接口动态配置batch，并完成多batch推理。svp\_acl\_resnet50输入数据为一张单batch图片，该用例在svp\_acl\_resnet50基础上，通过配置模型batch\_size，使模型每次处理图片的数量达到8张。同时，该sample演示了如何配置NPU task是否带cache调用。

    核心参数配置：

    ```
    g_svp_npu_task[0].cfg.max_batch_num = 8;
    g_svp_npu_task[0].cfg.is_cached = TD_TRUE;
    ```

    核心代码：sample\_common\_svp\_npu\_set\_dynamic\_batch， 通过调用svp\_acl\_mdl\_set\_dynamic\_batch\_size接口，配置模型batch\_num。batch\_num值约束请查看《ATC工具使用指南》中batch\_num参数说明。

4.  **svp\_acl\_lstm**

    lstm模型实例代码，主要演示了如何配置lstm模型推理所需的参数。lstm具有两路输入，且lstm模型推理需要额外配置total\_t参数\(Recurrent网络包含LSTM/RNN/GRU层每一句话的最大帧数\)，该sample演示了lstm模型推理的参数配置。

    特殊参数配置：

    ```
    g_svp_npu_task[0].cfg.total_t = 3;
    ```

    核心代码：svp\_acl\_mdl\_set\_total\_t，调用ACL接口配置模型所需的total\_t参数。

5.  **svp\_acl\_preemption**

    模型抢占示例代码，主要演示了当开启模型抢占时，高优先级的模型推理任务可以打断低优先级的推理任务，从而抢占NPU资源优先执行。该sample中加载的模型为可抢占模型（模型是否可被抢占参考《ATC工具使用指南》“--hwts\_preemption\_enable”章节）, NPU通过两次加载该模型，并配置其中一个模型的抢占级别更高，进而使高优先级的模型可以抢占低优先级的模型，获取对应NPU资源优先执行。

    核心代码：sample\_svp\_npu\_set\_model\_prior\_info，通过配置抢占参数，使分别加载进来的模型拥有不同的抢占优先级，进而在推理任务开始时，优先执行抢占优先级高的模型推理任务

    核心参数示例：

    ```
    g_svp_npu_model.prior_cfg.priority = 2; // 模型优先级值
    g_svp_npu_model.prior_cfg.prior_preemp_en = 1; // 是否开启优先级抢占
    g_svp_npu_model.prior_cfg.prior_up_step_timeout = 1200; // 优先级提升超时值
    ```

6.  **yolov8 \(VI-\>VPSS-\>SVP\_NPU-\>VGS-\>VENC\)**

    yolov8模型示例代码，主要演示了如何全流程跑通VI、VPSS、NPU推理、VGS、VENC，为实际应用场景提供了接口调用的流程示例。整个流程涉及到VI, VPSS, VB, NPU, VGS, VENC, VO多个模块的协同工作，各个模块调用流程如[图2](#fig1197011920562)所示。

    **图 2**  yolov8 sample流程图<a name="fig1197011920562"></a>  
    ![](figures/yolov8-sample流程图.png "yolov8-sample流程图")

    主要流程：

    -   VI模块进行摄像头传感器流输入。
    -   视频流会送入VPSS模块进行图像处理，这里将原始流截取出yuv420P图像，并resize成模型需要用到的图像大小。
    -   VB模块负责管理缓冲池，接受来自VPSS输出信号。
    -   NPU不断从VB缓冲池中获取对应帧，创建任务并进行推理。
    -   VGS模块根据推理结果，在展示帧上进行画框。
    -   VENC模块将展示帧进行编码。

    核心代码：sample\_common\_svp\_npu\_start\_vi\_vpss\_venc，示例代码中描述了如何配置vi参数、创建vb、启动vi、绑定vpss、启动vpss、vpss连接vb、启动venc等。

### AIComponent<a name="ZH-CN_TOPIC_0000002247781761"></a>

AIComponent总共提供了4个sample，主要包括aidetect和aivsr两大模块的接口调用流程。

>![](public_sys-resources/icon-note.gif) **说明：** 
>本节涉及的相关接口参考《智能视频处理软件 V1.0 开发参考》文档。

-   **[aidetect](#ZH-CN_TOPIC_0000002212701972)**  

-   **[aidetect\_vie](#ZH-CN_TOPIC_0000002247861845)**  

-   **[aivsr](#ZH-CN_TOPIC_0000002212861788)**  

-   **[aivsr\_vie](#ZH-CN_TOPIC_0000002247781821)**  

#### aidetect<a name="ZH-CN_TOPIC_0000002212701972"></a>

1.  应用场景：主要演示图片输入的aidetect检测模块接口调用流程。
2.  代码流程

1.  系统初始化，并创建aidetect 通道，详细使用参考接口ss\_mpi\_aidetect\_create\_chn
2.  设置通道参数和属性，详细使用参考接口ss\_mpi\_aidetect\_get\_chn\_param，ss\_mpi\_aidetect\_set\_chn\_param，ss\_mpi\_aidetect\_get\_chn\_attr，ss\_mpi\_aidetect\_set\_chn\_attr，参数设置接口按需调用，如果不调用则使用默认配置。
3.  读取nv21图片数据，并处理该图片得到对应的检测结果，详细使用参考接口ss\_mpi\_aidetect\_process
4.  销毁通道并去初始化系统。

具体操作流程如[图1](#fig15211912102215)所示。

**图 1**  代码流程图<a name="fig15211912102215"></a>  
![](figures/代码流程图-1.png "代码流程图-1")

1.  使用说明

1.  板端加载对应的ko
2.  设置环境变量LD\_LIBRARY\_PATH

    ```
    export LD_LIBRARY_PATH=<SDK_PATH>/smp/a7_linux/source/out/lib:$LD_LIBRARY_PATH
    注：<SDK_PATH> 是sdk目录在板端的绝对路径
    ```

3.  运行sample

    ```
    cd mpp/sample/svp/ai_component/aidetect
    ./sample_aidetect -i <nv21图片> -m <模型bin文件> -s <width x height> -v (不加-v表示从内存加载模型，加上-v表示从路径加载模型)
    例如：
     ./sample_aidetect -i ./data/hvf_image_hor_1920x1080.yuv -m ../../../../../out/model/aidetect/det_hvf_hor.bin -s 1920x1080
    ./sample_aidetect -i ./data/hvf_image_ver_1080x1920.yuv -m ../../../../../out/model/aidetect/det_hvf_ver.bin -s 1080x1920 -v
    ```

    运行截图如下图所示（以det\_hvf\_hor.bin作为输入模型为例）

    ![](figures/zh-cn_image_0000002655192123.png)

>![](public_sys-resources/icon-note.gif) **说明：** 
>模型文件在<SDK\_PATH\>/smp/a7\_linux/source/out/model/aidetect目录下，测试的输入图片在sample/svp/ai\_component/aidetect/data目录下，内存资源紧张时，推荐使用路径传入的方式。
>运行sample命令参数说明：
>-i: 指定测试图片路径
>-s: 指定测试图片的分辨率，用x分割，比如1920x1080
>-m: 指定测试的模型文件路径
>-v: 指定创建通道时的模型加载方式是路径传入还是内存传入，默认为内存传入
>-h: 显示帮助信息

#### aidetect\_vie<a name="ZH-CN_TOPIC_0000002247861845"></a>

1.  应用场景：主要演示媒体通路下的aidetect检测模块接口调用流程。
2.  代码流程

1.  启动数据流通路，从前向后分别启动各媒体模块VI，VPSS，VENC
2.  创建aidetect通道并创建一个线程，参考接口ss\_mpi\_aidetect\_create\_chn
3.  线程中从vpss获取数据帧，然后送给aidetect处理，将aidetect输出的检测框画在当前帧上，然后将画框后的帧送给venc，最后释放该帧，参考接口ss\_mpi\_vpss\_get\_chn\_frame、ss\_mpi\_aidetect\_process、ss\_mpi\_venc\_send\_frame、ss\_mpi\_vpss\_release\_chn\_frame。
4.  停止业务时，先结束线程并销毁创建的通道，然后销毁各媒体模块，参考接口ss\_mpi\_aidetect\_destroy\_chn。

具体操作流程如[图1](#fig1882115410186)所示。

**图 1**  代码流程图<a name="fig1882115410186"></a>  
![](figures/代码流程图-2.png "代码流程图-2")

1.  使用说明

1.  板端加载对应的ko
2.  设置环境变量LD\_LIBRARY\_PATH

    ```
    export LD_LIBRARY_PATH=<SDK_PATH>/smp/a7_linux/source/out/lib:$LD_LIBRARY_PATH
    注：<SDK_PATH> 是sdk目录在板端的绝对路径
    ```

3.  运行sample

    ```
    cd mpp/sample/svp/ai_component/aidetect_vie
    ./sample_aidetect_vie <模型bin文件>
    例如：
     ./sample_aidetect_vie det_hvf_hor.bin
    ```

    运行截图如下图所示（以det\_hvf\_hor.bin作为输入模型为例），运行后在mpp/sample/svp/ai\_component/aidetect\_vie目录会生成stream\_chn0.h265和stream\_chn1.h265视频文件![](figures/zh-cn_image_0000002624444487.png)

>![](public_sys-resources/icon-note.gif) **说明：** 
>模型文件在<SDK\_PATH\>/smp/a7\_linux/source/out/model/aidetect目录下
>运行sample命令参数说明：
>-h: 显示帮助信息

#### aivsr<a name="ZH-CN_TOPIC_0000002212861788"></a>

1.  应用场景：主要演示aivsr三种识别（车牌识别，人脸抓拍，人脸识别）任务的接口调用流程。
2.  代码流程

1.  创建aidetect通道，参考接口ss\_mpi\_aidetect\_create\_chn
2.  创建aivsr通道，参考接口ss\_mpi\_aivsr\_create\_chn
3.  设置通道参数，参考接口ss\_mpi\_aivsr\_set\_chn\_param，参数设置接口按需调用，如果不调用则使用默认配置
4.  读取NV21图片，使用aidetect检测图片中的目标，然后将检测结果输入aivsr处理，参考接口ss\_mpi\_aidetect\_process和ss\_mpi\_aivsr\_process
5.  销毁aivsr通道和aidetect通道，参考接口ss\_mpi\_aidetect\_destroy\_chn和ss\_mpi\_aivsr\_destroy\_chn

具体操作流程如[图1](#fig197071858172717)所示。

**图 1**  代码流程图<a name="fig197071858172717"></a>  
![](figures/代码流程图-3.png "代码流程图-3")

1.  sample用例介绍

-   车牌识别

    应用场景：用于识别车辆上的车牌号码

    操作流程：如[图1](#fig197071858172717)，任务类型设置为OT\_AIVSR\_TASK\_VLPR，相关的数据结构为ot\_vlpr\_attr，ot\_vlpr\_param和ot\_vlpr\_result\_array。

-   人脸抓拍

    应用场景：用于抓拍满足一定要求的人脸

    操作流程：如[图1](#fig197071858172717)，任务类型设置为OT\_AIVSR\_TASK\_FACE\_CAPTURE，相关的数据结构为ot\_face\_capture\_attr，ot\_face\_capture\_param和ot\_face\_capture\_result\_array

-   人脸底库特征提取

    应用场景：用于提取底库人脸的特征

    操作流程：如[图1](#fig197071858172717)，任务类型设置为OT\_AIVSR\_TASK\_FR, 相关的数据类型为ot\_fr\_result\_array

-   人脸特征比对

    应用场景：用于人脸特征与底库对比

    操作流程：如[图1](#fig197071858172717)，任务类型设置为OT\_AIVSR\_TASK\_FR, 相关的数据类型为ot\_fr\_result\_array

1.  使用说明

1.  板端加载对应的ko
2.  设置环境变量LD\_LIBRARY\_PATH

    ```
    export LD_LIBRARY_PATH=<SDK_PATH>/smp/a7_linux/source/out/lib:$LD_LIBRARY_PATH
    注：<SDK_PATH> 是sdk目录在板端的绝对路径
    ```

3.  运行sample

    ```
    cd mpp/sample/svp/ai_component/aivsr
    ./sample_aivsr -c <用例index> -p <NV21图片路径> -s <宽x高> -v(不加-v表示从内存加载模型，加上-v表示从路径加载模型)
    例如：
     ./sample_aivsr -c 0 -p /xxx/xxx.yuv -s 1920x1080
     ./sample_aivsr -c 1 -p /xxx/xxx.yuv -s 1920x1080
     ./sample_aivsr -c 2 -p /xxx/xxx.yuv -s 1920x1080 -n name -o ./name.txt
     ./sample_aivsr -c 3 -p /xxx/xxx.yuv -s 1920x1080 -d ./database
    ```

    运行成功截图如下图所示（以用例0为例）

    ![](figures/zh-cn_image_0000002655272315.png)

>![](public_sys-resources/icon-note.gif) **说明：** 
>模型文件在<SDK\_PATH\>/smp/a7\_linux/source/out/model/aivsr目录下；内存资源紧张时，推荐使用路径传入的方式；人脸识别场景需要将生成的底库文件放在同一个目录下再执行人脸特征与底库比对。
>运行sample命令参数说明：
>-c：指定运行的sample用例
>0：人脸抓拍\(face\_capture\)
>1：车牌识别\(vlpr\)，
>2：人脸底库特征提取\(fr\)
>3：人脸特征与底库比对\(fr\)
>-v：指定创建通道是通过传入路径还是内存，默认为内存传入
>-p：输入图片路径，输入图片需为nv21格式的yuv图片
>-s：输入图片分辨率，宽x高
>-n：输入底库图片名称或id
>-o：底库图片特征信息的输出文件路径
>-d：输入底库特征信息文件的文件夹路径，支持路径下有多个底库特征文件
>-h：显示帮助信息

#### aivsr\_vie<a name="ZH-CN_TOPIC_0000002247781821"></a>

1.  应用场景：主要演示车牌识别任务的异步调用流程。
2.  代码流程

1.  启动数据流通路，从前向后分别启动各媒体模块VI，VPSS，VENC
2.  创建aidetect通道，创建aivsr通道，并注册结果回调函数，参考接口ss\_mpi\_aidetect\_create\_chn，ss\_mpi\_aivsr\_create\_chn，ss\_mpi\_aivsr\_register\_result\_callback
3.  创建一个线程用于处理帧数据
4.  线程中从vpss获取数据帧，送给aidetect处理，再送给aivsr异步接口处理，最后释放该帧，参考接口ss\_mpi\_vpss\_get\_chn\_frame、ss\_mpi\_aidetect\_process、ss\_mpi\_aivsr\_async\_process、ss\_mpi\_vpss\_release\_chn\_frame
5.  停止业务时，先结束线程，然后注销回调函数，销毁aivsr通道，销毁aidetect通道，然后销毁各媒体模块，参考接口ss\_mpi\_aidetect\_destroy\_chn、ss\_mpi\_aivsr\_unregister\_result\_callback、ss\_mpi\_aivsr\_destroy\_chn

具体操作流程如[图1](#fig36611655144816)所示。

**图 1**  代码流程图<a name="fig36611655144816"></a>  
![](figures/代码流程图-4.png "代码流程图-4")

1.  使用说明

1.  板端加载对应的ko
2.  设置环境变量LD\_LIBRARY\_PATH

    ```
    export LD_LIBRARY_PATH=<SDK_PATH>/smp/a7_linux/source/out/lib:$LD_LIBRARY_PATH
    注：<SDK_PATH> 是sdk目录在板端的绝对路径
    ```

3.  运行sample

    ```
    cd mpp/sample/svp/ai_component/aivsr_vie
    ./sample_aivsr_vie <aidetect模型bin文件> <车牌识别模型bin文件>
    例如：
    ./sample_aivsr_vie det_hvf_hor.bin vsr_vlpr_lite.bin
    ```

    运行截图如下图所示（以det\_hvf\_hor.bin和vsr\_vlpr\_lite.bin作为输入模型为例），运行后在mpp/sample/svp/ai\_component/aivsr\_vie目录会生成stream\_chn0.h265和stream\_chn1.h265视频文件

    ![](figures/zh-cn_image_0000002623706839.png)

>![](public_sys-resources/icon-note.gif) **说明：** 
>模型文件在<SDK\_PATH\>/smp/a7\_linux/source/out/model/aivsr目录下；vsr\_vlpr.bin在256MB以上平台上运行，vsr\_vlpr\_lite.bin在128MB以上平台上运行。
>运行sample命令参数说明：
>-h：显示帮助信息

## svc\_venc<a name="ZH-CN_TOPIC_0000002235919109"></a>

本章节主要介绍智能编码sample，包含两种送框形式。

1.  智能检测Mask 分割图
2.  智能检测矩形窗

智能编码sample的智能分析部分使用了svp模块中的yolov8推理模型。

****代码流程及介绍**<a name="section1982020161018"></a>**

**图 1**  代码流程<a name="fig1782117462228"></a>  
![](figures/代码流程.png "代码流程")

1.  sample\_svp\_npu\_acl\_e2e\_yolo：配置vi参数、创建vb、启动vi、绑定vpss、启动vpss、vpss连接vb、启动svp智能分析、启动venc。
2.  sample\_svp\_npu\_acl\_to\_venc：将智能检测的mask或者rect送入编码，可参考《MPP 媒体处理软件 V6.0 开发参考》中关于ss\_mpi\_venc\_send\_svc\_region、ss\_mpi\_venc\_send\_svc\_mask、ss\_mpi\_venc\_set\_svc\_param\_ex 的接口描述。

****运行示例**<a name="section9468162291914"></a>**

1.  compile sample code
2.  设置环境变量LD\_LIBRARY\_PATH

    ```
    export LD_LIBRARY_PATH=/home/xxx/mpp/out/lib:$LD_LIBRARY_PATH
    xxx is sdk package path.
    ```

3.  run sample

    ```
    ./sample_svp_svc_main (a) [8]
    input char
    (0): Rect mode
    (1): Mask mode
    ```

## uvc<a name="ZH-CN_TOPIC_0000002236038953"></a>

uvc有两个sample，分别为host\_uvc和uvc\_app。

1.  板端做USB HOST的host\_uvc，不使用图像sensor，从外接的UVC摄像头中拉取视频流；
2.  板端做外设的uvc\_app，从sensor采集图像，经过VI、VPSS、\(VENC\)、UVC、内核驱动的处理向HOST发送视频流。

-   **[host\_uvc](#ZH-CN_TOPIC_0000002201038680)**  

-   **[uvc\_app](#ZH-CN_TOPIC_0000002200878888)**  

### host\_uvc<a name="ZH-CN_TOPIC_0000002201038680"></a>

host\_uvc在板端做USB HOST时，从外接UVC摄像头中读取YUV/编码数据流，并保存为文件，其中不涉及MPP媒体接口。

****代码简介**<a name="section1738414593463"></a>**

-   host\_uvc代码按V4L2标准打开/dev/videoX设备后，通过ioctl方式查询设备能力、添加buffer、设置媒体格式和分辨率等操作，循环读取视频流数据后存为文件。由于不依赖第三方库，用户也可以移植开源代码来实现同样功能。
-   host\_uvc.c中sample\_uvc\_video\_save\_image\(\)拿到内核返回的帧缓冲buffer后，立即进行保存文件操作，可在此处进行修改，禁用存文件功能，对接其他业务。

****运行示例**<a name="section14321171044713"></a>**

1.  先将USB子系统切换为HOST主机模式：

    ```
    echo host     > /proc/wing-usb/10300000.usb20drd/mode
    ```

2.  接上外部UVC摄像头，用下面命令查看其支持的格式和分辨率：

    ```
    ./sample_host_uvc /dev/video0 --enum-formats
    ```

3.  根据支持的格式和分辨率，拉取视频流并保存文件，参考下列命令：

    ```
    ./sample_host_uvc /dev/video0 -fMJPEG -s1920x1080 -Fstream_1920x1080.mjpg
    ./sample_host_uvc /dev/video0 -fH264  -s1920x1080 -Fstream_1920x1080.h264
    ./sample_host_uvc /dev/video0 -fH265  -s1920x1080 -Fstream_1920x1080.h265
    ./sample_host_uvc /dev/video0 -fYUYV  -s1920x1080 -Fraw_1920x1080.yuyv
    ./sample_host_uvc /dev/video0 -fNV21  -s1920x1080 -Fraw_1920x1080.nv21
    ./sample_host_uvc /dev/video0 -fNV12  -s1920x1080 -Fraw_1920x1080.nv12
    ```

    注意：保证当前目录的可用空间足够大。

4.  将上述操作生成的YUV或码流文件权限改为0666，然后复制到电脑上，用PotPlayer、VLC、YUV Player等工具查看图像是否正常。

****常见问题**<a name="section595820414529"></a>**

下面常见问题的处理方法详细参考代码目录sample/host\_uvc/readme.txt.

1.  sample可能会因系统内存不足被杀掉，可以通过增大OS内存和减小MMZ内存来解决；
2.  板子内核默认不支持NV21，需要修改两处地方，并重新编译烧写内核；
3.  拉取YUV数据流时，如果CPU占用率较高，可以在third\_party/linux/linux-5.10.y/drivers/media/usb/uvc/uvc\_video.c文件的前面添加如下一行，确保USB驱动分配使用的内存带Cache属性，然后编译烧写内核。

    ```
    #define CONFIG_DMA_NONCOHERENT
    ```

### uvc\_app<a name="ZH-CN_TOPIC_0000002200878888"></a>

uvc\_app用于将板端做为USB摄像头设备，实现UVC gadget功能，通过编译开关兼包含UAC功能。目前UVC支持YUYV、NV12、NV21、MJPEG、H264、H265格式。在接有两个图像sensor的情况下，也可以支持双路UVC设备。

-   **[代码简介](#ZH-CN_TOPIC_0000002239315513)**  

-   **[Sample用例介绍](#ZH-CN_TOPIC_0000002204435298)**  

-   **[Sample高级用例](#ZH-CN_TOPIC_0000002204769374)**  

#### 代码简介<a name="ZH-CN_TOPIC_0000002239315513"></a>

基于V4L2框架，uvc\_app可以编译出两个sample程序。

-   sampel\_uvc\_v4l2支持传统的纯V4L2方案，即通过VIDEO\_IOCTL\_DQUEUE\_BUF/VIDEO\_IOCTL\_QUEUE\_BUF两个ioctl系统调用将视频流数据复制给内核并发送给USB HOST，此种方式需要复制一次，效率不高。
-   sample\_uvc对视频流的发送方式进行了定制优化，基于新增的ot\_uvc.ko和mpi\_uvc\_xxx接口支持三类送视频数据输入模式：零拷贝绑定、用户态零拷贝送stream/frame、用户态拷贝自有数据流。

两个程序在V4L2控制方面的实现是相同的，主要差异在于发送视频数据的方式。另外V4L2程序单路场景可支持still image抓图功能。

#### Sample用例介绍<a name="ZH-CN_TOPIC_0000002204435298"></a>

由于芯片有多种型号，对应不同的loadko脚本，以Hi3516CV610-20S debug为例，对应使用的脚本为ko/load3516cv610/load3516cv610\_20s\_debug，其他型号视具体情况调整。

1.  准备脚本

    UVC sample运行前需要先跑Config脚本，将格式分辨率等信息通过configfs传给内核驱动层。

    1.  先从《外围设备驱动 操作指南》的“录像机”小节中复制脚本保存为ConfigUVC.sh
    2.  然后从“内核下录像机操作示例”小节步骤2中复制环境变量配置脚本，保存为runUVC.sh，并按要求修改VID、PID、MANUFACTURER、PRODUCT，默认配置为单路、ISOC、零拷贝sample\_uvc。

1.  配置运行环境

    将ConfigUVC.sh, runUVC.sh，编译好的sample\_uvc, sample\_uvc\_v4l2，ko目录一起放在板端。对于128MB内存的板子，建议配置OS和MMZ各占64MB。其他内存大小根据情况调整两者占比，如果内存不足，可以在runUVC.sh裁剪大分辨率，并在uvc\_media\*.c中修改vb\_cfg，减少MMZ内存占用，然后重新编译sample。

    1.  关于配置OS和MMZ内存。修改OS内存要进入uboot命令行，修改bootargs mem变量后用sa保存

        ```
        setenv bootargs 'mem=64m ...'
        sa
        ```

    1.  然后编辑ko/load3516cv610/load3516cv610\_20s\_debug，修改mmz\_start和mmz\_size

        ```
        mmz_start=0x44000000;
        mmz_size=64M;
        ```

    2.  打开UVC KO（纯V4L2 sample不用），编辑ko/load3516cv610/load3516cv610\_20s\_debug，去掉insmod ot\_uvc.ko和rmmod ot\_uvc前面的\#号。

2.  运行sample

    1.  板子启动后USB默认为device模式，如果之前跑过sample\_host\_uvc host模式，需要显式切换USB device模式：

        ```
        echo device > /proc/wing-usb/10300000.usb20drd/mode
        ```

    2.  然后运行runUVC.sh即可跑起来，runUVC.sh中已经调用了ConfigUVC.sh和loadko脚本及sample。

    用USB线连接电脑，打开PotPlayer，通过F5打开配置界面，选择设备、格式分辨率，确定后按Ctrl+J可播放摄像头画面。

    播放过程中按TAB键可以显示当前格式分辨率及解码信息，再按TAB则隐藏。播放H264/H265格式时可以点PotPlayer下边栏的S/W或H/W来切换软硬解码器。

**图 1**  sample\_uvc 单路绑定模式NV12/NV21<a name="fig5405153843611"></a>  
![](figures/sample_uvc-单路绑定模式NV12-NV21.png "sample_uvc-单路绑定模式NV12-NV21")

**图 2**  sample\_uvc 单路绑定模式YUYV<a name="fig1173212483719"></a>  
![](figures/sample_uvc-单路绑定模式YUYV.png "sample_uvc-单路绑定模式YUYV")

**图 3**  sample\_uvc 单路绑定模式MJPEG/H264/H265<a name="fig15659122773716"></a>  
![](figures/sample_uvc-单路绑定模式MJPEG-H264-H265.png "sample_uvc-单路绑定模式MJPEG-H264-H265")

#### Sample高级用例<a name="ZH-CN_TOPIC_0000002204769374"></a>

[Sample用例介绍](#ZH-CN_TOPIC_0000002204435298)章节介绍了默认的sample运行步骤，通过修改脚本、内核或特定的操作步骤，可以打开高级功能，以下为高级功能场景的操作方法。

1.  UVC协议版本1.1/1.5

    编辑runUVC.sh，找到export BCDUVC一行，将内容修改为0x0150即为UVC1.5, 修改为0x0110即为UVC1.1。重启运行runUVC.sh。

2.  USB传输模式

    编辑runUVC.sh，找到export TransferMode一行，将内容修改为bulk即USB bulk传输模式，修改为isoc即为USB isoc传输模式。重启运行runUVC.sh。

3.  选择零拷贝或纯V4L2 sample

    编辑runUVC.sh，找到 export PerfMode一行，修改内容为v4l2，去掉前面的\#注释符，将会运行sample\_uvc\_v4l2，如果用\#注释掉这一行，将会运行sample\_uvc。重启运行runUVC.sh。

    **图 1**  sample\_uvc\_v4l2 单路NV12/NV21<a name="fig38574010397"></a>  
    ![](figures/sample_uvc_v4l2-单路NV12-NV21.png "sample_uvc_v4l2-单路NV12-NV21")

    **图 2**  sample\_uvc\_v4l2 单路YUYV<a name="fig206121127143915"></a>  
    ![](figures/sample_uvc_v4l2-单路YUYV.png "sample_uvc_v4l2-单路YUYV")

    **图 3**  sample\_uvc\_v4l2 单路MJPEG/H264/H265<a name="fig590684323911"></a>  
    ![](figures/sample_uvc_v4l2-单路MJPEG-H264-H265.png "sample_uvc_v4l2-单路MJPEG-H264-H265")

4.  双路UVC设备

    双路UVC需要用MIPI一拖二排线接入两个图像sensor。

    内核默认只支持单路，双路场景需要重新配置内核，参考《外围设备驱动 操作指南》“内核下录像机操作示例”章节，关闭UVC Still Image并使能USB Gadget Webcam without status interrupt endpoint，然后重新编译烧写内核。

    编辑runUVC.sh，找到 export UVC\_DEVICE\_CNT一行，将其值修改为2，最后检查load3516cv6\*\*\_XXX脚本里-sensor0 -sensor1都指定了正确的sensor类型。重启运行runUVC.sh，可以看到两个UVC摄像头"UVC Camrea 1"和"UVC Camera 2"，用两个播放器实例分别打开UVC Camera N进行播放。

    sample\_uvc和sample\_uvc\_v4l2都支持双路设备。

    **图 4**  sample\_uvc双路 YUYV+编码<a name="fig16302113814404"></a>  
    ![](figures/sample_uvc双路-YUYV+编码.png "sample_uvc双路-YUYV+编码")

    **图 5**  sample\_uvc双路 编码+编码<a name="fig17215552402"></a>  
    ![](figures/sample_uvc双路-编码+编码.png "sample_uvc双路-编码+编码")

    **图 6**  sample\_uvc双路  NV12+NV12<a name="fig11392615124111"></a>  
    ![](figures/sample_uvc双路-NV12+NV12.png "sample_uvc双路-NV12+NV12")

5.  零拷贝sample数据输入模式

    不同于sample\_uvc\_v4l2使用ioctl系统调用将缓冲区从用户态送进内核驱动，零拷贝的sample\_uvc通过ot\_uvc.ko和UVC mpi接口，使用了定制的视频流传输通道，目前支持三类方式，可以通过命令行参数进行修改。

    ```
    ./sample_uvc [DEVICE_COUNT] [DATA_MODE]
    ```

    -   DEVICE\_COUNT：UVC设备数量（设备号对应UVC通道号），跟ConfigUVC.sh用到的$\{UVC\_DEVICE\_CNT\}要保持一致。
    -   DATA\_MODE：UVC视频流数据输入模式，现在支持0-2三种选择：

        -   0：UVC\_MPP\_BIND\_UVC 绑定模式，VPSS或VENC可以与UVC绑定，内核态零拷贝绑定直传视频数据；
        -   1：UVC\_SEND\_YUV\_FRAME/UVC\_SEND\_VENC\_STREAM，用户态从VPSS/VENC拿到的frame/stream以零拷贝方式用mpi\_uvc\_send\_frame/mpi\_uvc\_send\_stream接口中送UVC驱动；该模式可以在把视频数据发送给UVC接口之前，将视频数据进行网络传输或存储；
        -   2：UVC\_SEND\_USER\_STREAM对于编码码流，可以从用户指定的任意有效地址上拷贝码流，便于定制添加私有数据。在sample里YUV格式仍采用绑定方式，虽然可以用mpi\_uvc\_send\_user\_stream传送YUV数据，由于拷贝方式效率较低所以不推荐。

        如果要修改数据输入模式，需要修改sample\_uvc的第2个命令行参数为0、1、2之一即可，然后重启运行runUVC.sh。

    **图 7**  sample\_uvc 单路SEND\_YUV\_FRAME模式 NV12/NV21<a name="fig1513821174211"></a>  
    ![](figures/sample_uvc-单路SEND_YUV_FRAME模式-NV12-NV21.png "sample_uvc-单路SEND_YUV_FRAME模式-NV12-NV21")

    **图 8**  sample\_uvc 单路SEND\_YUV\_FRAME模式 YUYV<a name="fig731917357428"></a>  
    ![](figures/sample_uvc-单路SEND_YUV_FRAME模式-YUYV.png "sample_uvc-单路SEND_YUV_FRAME模式-YUYV")

    **图 9**  sample\_uvc 单路SEND\_VENC\_STREAM模式MJPEG/H264/H265<a name="fig4505125284210"></a>  
    ![](figures/sample_uvc-单路SEND_VENC_STREAM模式MJPEG-H264-H265.png "sample_uvc-单路SEND_VENC_STREAM模式MJPEG-H264-H265")

    **图 10**  sample\_uvc 单路SEND\_USER\_STREAM模式MJPEG/H264/H265<a name="fig959118813434"></a>  
    ![](figures/sample_uvc-单路SEND_USER_STREAM模式MJPEG-H264-H265.png "sample_uvc-单路SEND_USER_STREAM模式MJPEG-H264-H265")

6.  Still Image抓图

    目前仅V4L2 sample的单路场景支持抓图。

    内核默认不支持Still Image，需要重新配置内核，参考《外围设备驱动 操作指南》“内核下录像机操作示例”章节，打开UVC Still Image并禁用USB Gadget Webcam without status interrupt endpoint，然后重新编译烧写内核。

    1.  编辑runUVC.sh,  配置export UVC\_DEVICE\_CNT=1,  打开（去掉\#号）并配置export PerfMode="v4l2"，export StillCaptureMethod=2。然后重启运行runUVC.sh。

        使用最新的amcap播放器，选择UVC Camera 1设备，打开预览画面。

    2.  点击amcap菜单栏Photo，Set Photo Format， 在Type Setting子窗口中选择MJPG或YUYV, 在Size Setting中选择一个分辨率，点击“Apply”后，再点击右下角“Photo”按钮，会弹出一个新窗口显示所抓图片。

    **图 11**  sample\_uvc\_v4l2 单路Still Image，预览YUYV 抓YUYV<a name="fig0991185014313"></a>  
    ![](figures/sample_uvc_v4l2-单路Still-Image-预览YUYV-抓YUYV.png "sample_uvc_v4l2-单路Still-Image-预览YUYV-抓YUYV")

    **图 12**  sample\_uvc\_v4l2 单路Still Image，预览YUYV 抓MJPEG<a name="fig99814713444"></a>  
    ![](figures/sample_uvc_v4l2-单路Still-Image-预览YUYV-抓MJPEG.png "sample_uvc_v4l2-单路Still-Image-预览YUYV-抓MJPEG")

    **图 13**  sample\_uvc\_v4l2 单路Still Image，预览MJPEG 抓JPEG<a name="fig16811822174414"></a>  
    ![](figures/sample_uvc_v4l2-单路Still-Image-预览MJPEG-抓JPEG.png "sample_uvc_v4l2-单路Still-Image-预览MJPEG-抓JPEG")

    **图 14**  sample\_uvc\_v4l2 单路Still Image，预览MJPEG 抓YUYV<a name="fig27915477442"></a>  
    ![](figures/sample_uvc_v4l2-单路Still-Image-预览MJPEG-抓YUYV.png "sample_uvc_v4l2-单路Still-Image-预览MJPEG-抓YUYV")

1.  PU/CT控制

    PotPlayer播放过程中按F5打开参数选项窗口，选择设备-\>摄像头，在视频录制设备里选择UVC Camera N，点击右边"..."按钮，弹出PU/CT控制窗口，此处可对亮度等属性进行调整，详细参考《UVC+UAC解决方案应用指导》。

1.  UAC设备

    ConfigUVC.sh中UAC默认是关闭的，若要启用，将脚本中uac有关的三行命令开头\#号注释去掉。

    假如同时使用Still Image抓图功能，注意runUVC.sh中StillCaptureMethod只能为2。

    uvc\_app编译时默认关闭UAC，要打开UAC功能，将Makefile.perf和Makefile.v4l2中的UAC\_COMPILE都打开设置为y，按照代码目录的sample/uvc\_app/alsa\_readme.txt先编译ALSA库，再重新make clean; make编译sample，最后将sample程序、ALSA库，ALSA配置文件按ALSA要求复制到板子上。

    一切准备就绪后，跑runUVC.sh，即可在电脑上看到UAC设备，详细参考《UVC+UAC解决方案应用指导》。

## venc<a name="ZH-CN_TOPIC_0000002235919113"></a>

受限于不同单板的内存或者规格差异，部分用例在Hi3516CV610-10B或Hi3516CV608不能运行（如 sample\_venc 6/7/8/9/10），需要裁剪VB个数或者使用其他手段降低内存占用才可正常运行。

-   **[sample\_venc\_normal](#ZH-CN_TOPIC_0000002204708208)**  

-   **[sample\_venc\_intra\_refresh](#ZH-CN_TOPIC_0000002204868008)**  

-   **[sample\_venc\_roi\_bg](#ZH-CN_TOPIC_0000002239948189)**  

-   **[sample\_venc\_qpmap](#ZH-CN_TOPIC_0000002239828353)**  

-   **[sample\_venc\_debreath\_effect](#ZH-CN_TOPIC_0000002204708212)**  

-   **[sample\_venc\_mosaic\_map](#ZH-CN_TOPIC_0000002204868012)**  

-   **[sample\_venc\_single\_sp](#ZH-CN_TOPIC_0000002239948193)**  

-   **[sample\_venc\_mjpeg\_roi\_set](#ZH-CN_TOPIC_0000002239828357)**  

-   **[sample\_venc\_svac3](#ZH-CN_TOPIC_0000002204708216)**  

-   **[sample\_venc\_inner\_scale](#ZH-CN_TOPIC_0000002204868016)**  

-   **[sample\_venc\_mjpeg\_roimap](#ZH-CN_TOPIC_0000002204883400)**  

-   **[sample\_venc\_composite](#ZH-CN_TOPIC_0000002239843781)**  

### sample\_venc\_normal<a name="ZH-CN_TOPIC_0000002204708208"></a>

-   场景介绍

    演示从VI-VPSS-VENC通路的一般配置流程。

-   数据流

![](figures/zh-cn_image_0000002239962973.png)

-   代码流程

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（GOP结构、RC模式）
3.  创建编码器，和VPSS进行绑定
4.  启动收流。

### sample\_venc\_intra\_refresh<a name="ZH-CN_TOPIC_0000002204868008"></a>

-   场景介绍

    演示P帧内刷新的使用方法。P帧帧内刷新，可以为客户提供码率非常平滑的编码方式，每个I帧和P帧的大小可以非常接近。在网络带宽有限（如无线网络）的情况下，降低I帧过大带来的网络冲击，降低网传延时。

    P帧帧内刷新的的介绍和接口使用请参考《MPP 媒体处理软件 V6.0 开发参考》第6章“P帧帧内刷新”小节。

-   数据流

    同sample\_venc\_normal

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（GOP结构、帧内刷新模式、RC模式）
3.  创建编码器，和VPSS进行绑定，设置帧内刷新模式。
4.  启动收流。

### sample\_venc\_roi\_bg<a name="ZH-CN_TOPIC_0000002239948189"></a>

-   场景介绍

    演示背景帧低帧率的配置方法。背景帧低帧率适用于背景区域相对固定的场景，该功能与ROI接口配合，通过降低背景区域的刷新率，降低编码码率。

    背景帧低帧率的配置方法和注意事项请参考《MPP 媒体处理软件 V6.0 开发参考》第6章“非ROI区域的低帧率编码”小节。

-   数据流

同sample\_venc\_normal

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（GOP结构、RC模式）
3.  创建编码器，和VPSS进行绑定，设置ROI属性、背景帧低帧率属性。
4.  启动收流。

### sample\_venc\_qpmap<a name="ZH-CN_TOPIC_0000002239828353"></a>

-   场景介绍

    演示QPMAP功能的使用。QPMAP 模式下允许用户自由决定码控的策略。

    QPMAP的功能介绍以及使用注意事项请参考《MPP 媒体处理软件 V6.0 开发参考》第6章“码率控制”小节。

-   数据流

![](figures/zh-cn_image_0000002244778369.png)

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（GOP结构）
3.  创建编码器。
4.  从vpss通道获取视频帧，填充qpmap信息后送给编码通道编码。
    -   带有QPMAP信息送帧，需要使用ss\_mpi\_venc\_send\_frame\_ex接口。
    -   QPMAP内存信息填充示例参考函数sample\_comm\_venc\_vir\_addr\_temp。

5.  启动收流。

### sample\_venc\_debreath\_effect<a name="ZH-CN_TOPIC_0000002204708212"></a>

-   场景介绍

    演示去呼吸功能的配置。去呼吸功能可以减少编码后码流的呼吸效应。

    去呼吸功能的配置以及使用注意事项请参考《MPP 媒体处理软件 V6.0 开发参考》第6章 ss\_mpi\_venc\_set\_debreath\_effect接口。

-   数据流

![](figures/zh-cn_image_0000002209749340.png)

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（GOP结构、RC模式）
3.  创建编码器，和VPSS进行绑定，设置通道0去呼吸。
4.  启动收流。

### sample\_venc\_mosaic\_map<a name="ZH-CN_TOPIC_0000002204868012"></a>

-   场景介绍

    演示马赛克功能使用。逻辑根据马赛克表和马赛克配置将原始yuv直接改写，再进行编码，那么输出的码流就会带有马赛克的效果。

-   数据流

同sample\_venc\_qpmap

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（GOP结构，RC模式）
3.  创建编码器。
4.  从vpss通道获取视频帧，填充mosaic信息后送给编码通道编码。
    -   带有QPMAP信息送帧，需要使用ss\_mpi\_venc\_send\_frame\_ex接口。
    -   马赛克信息填充示例参考函数sample\_comm\_venc\_mosaic\_map\_send\_frame\_proc。

5.  启动收流。

### sample\_venc\_single\_sp<a name="ZH-CN_TOPIC_0000002239948193"></a>

-   场景介绍

    延时GOP结构SINGLE\_SP的配置方式。

    SINGLE\_SP的功能介绍和注意事项请参考《MPP 媒体处理软件 V6.0 开发参考》第6章“GOP 结构”小节。

-   数据流

![](figures/zh-cn_image_0000002244925277.png)

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（RC模式）
3.  创建编码器（GOP模式为singlesp，设置跳帧参考参数（base, enhance, pred\_en）=（1, 3, TRUE）），和VPSS进行绑定。
4.  启动收流。

### sample\_venc\_mjpeg\_roi\_set<a name="ZH-CN_TOPIC_0000002239828357"></a>

-   场景介绍

    演示mjpeg ROI 的配置方法。

    功能介绍和使用注意事项参考《MPP 媒体处理软件 V6.0 开发参考》第6章 ss\_mpi\_venc\_set\_jpeg\_roi\_attr接口。

-   数据流

![](figures/zh-cn_image_0000002204882780.png)

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（RC模式）
3.  创建编码器，设置mjpeg roi属性，和VPSS进行绑定。
4.  启动收流。

### sample\_venc\_svac3<a name="ZH-CN_TOPIC_0000002204708216"></a>

-   场景介绍

    演示SVAC3.0的配置方法。配置方式和H.264、H.265协议基本相同。

-   数据流

![](figures/zh-cn_image_0000002239843137.png)

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（GOP结构、RC模式）
3.  创建编码器\(SVAC3协议\)，和VPSS进行绑定
4.  启动收流。

### sample\_venc\_inner\_scale<a name="ZH-CN_TOPIC_0000002204868016"></a>

-   场景介绍

    演示VENC内部缩放功能的配置和使用。内部缩放功能在编码大码流时缩放输出小yuv给小码流进行编码，由于大小码流之间只有一个VB交互，因此相比小码流前级送帧，可以节省VB个数。

    功能介绍和使用注意事项请参考《MPP 媒体处理软件 V6.0 开发参考》第6章“内部缩放”小节。

-   数据流

![](figures/zh-cn_image_0000002204722988.png)

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（协议、GOP结构、RC模式）
3.  创建编码器，VPSS chn0\(发送方\)绑定给VENC chn0\(接收方\)， VENC chn0（发送方）绑定给VENC chn1（接收方）
4.  启动收流。

### sample\_venc\_mjpeg\_roimap<a name="ZH-CN_TOPIC_0000002204883400"></a>

-   场景介绍

    演示JPEG ROI map的配置方式。

    ROI表的配置说明请参考《MPP 媒体处理软件 V6.0 开发参考》第6章 ot\_venc\_user\_roimap。

-   数据流

![](figures/zh-cn_image_0000002213267156.png)

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（RC模式）
3.  创建编码器。
4.  从vpss通道获取视频帧，填充ROI map信息后送给编码通道编码。

    带有ROI map信息送帧，需要使用ss\_mpi\_venc\_send\_frame\_ex接口。

5.  启动收流。

### sample\_venc\_composite<a name="ZH-CN_TOPIC_0000002239843781"></a>

-   场景介绍

    演示复合编码的配置方法。

    复合编码功能介绍和具体使用方法参考《MPP 媒体处理软件 V6.0 开发参考》第6章“复合编码”小节。

-   数据流

![](figures/zh-cn_image_0000002239849137.png)

1.  初始化VENC前级模块（VI-VPSS）并进行绑定
2.  获取用户配置（GOP结构，RC模式）
3.  设置通道config（composite\_enc\_en，mosaic\_en，quality\_level），创建编码器。

    通道配置请参考《MPP 媒体处理软件 V6.0 开发参考》第6章 ss\_mpi\_venc\_set\_chn\_config接口。

4.  从vpss通道获取视频帧，填充mosaic信息后调用ss\_mpi\_venc\_send\_multi\_frame接口送编码通道编码。

    复合编码送帧需要使用接口ss\_mpi\_venc\_send\_multi\_frame

5.  启动收流。

## vgs<a name="ZH-CN_TOPIC_0000002200803672"></a>

本章节介绍如何使用VGS模块在帧上进行缩放、COVER、CORNER\_RECT、LINE、ROTATE、LUMA\_SUM功能。

-   **[代码流程](#ZH-CN_TOPIC_0000002218383324)**  

-   **[sample用例介绍](#ZH-CN_TOPIC_0000002253382937)**  

### 代码流程<a name="ZH-CN_TOPIC_0000002218383324"></a>

1.  初始化sys和common vb，打开文件
2.  读取文件内容，获取buffer配置和VB块
3.  ss\_mpi\_vgs\_begin\_job 启动（创建）job
4.  ss\_mpi\_vgs\_add\_xx\_task 添加1个或多个任务
5.  ss\_mpi\_vgs\_end\_job 提交job
6.  sample\_vgs\_save\_sp42\_x\_to\_planar 保存帧到文件
7.  释放sys和vb资源退出

**图 1**  代码流程图<a name="fig7575528193713"></a>  
![](figures/代码流程图-5.png "代码流程图-5")

### sample用例介绍<a name="ZH-CN_TOPIC_0000002253382937"></a>

-   **[SCALE](#ZH-CN_TOPIC_0000002218543148)**  

-   **[COVER & CORNER\_RECT](#ZH-CN_TOPIC_0000002253503029)**  

-   **[LINE](#ZH-CN_TOPIC_0000002218383328)**  

-   **[ROTATE](#ZH-CN_TOPIC_0000002253382945)**  

-   **[LUMA\_SUM](#ZH-CN_TOPIC_0000002218543152)**  

#### SCALE<a name="ZH-CN_TOPIC_0000002218543148"></a>

1.  应用场景：对图像进行缩放操作。
    -   对图像进行缩小，作为画中画的小图。
    -   降低图像分辨率减少内存占用。

2.  用例功能：将1920x1080分辨率图像缩小到1280x720分辨率，如下方效果示例图所示

    ![](figures/zh-cn_image_0000002218394704.png)

3.  操作流程：
    -   参考[代码流程](#ZH-CN_TOPIC_0000002218383324)，在步骤4中添加任务时用ss\_mpi\_vgs\_add\_scale\_task，重点是在ot\_vgs\_task\_attr vgs任务属性结构体中对输入图像img\_in和输出图像img\_out的分辨率进行配置，img\_in和img\_out是缩放时的关键参数。
    -   需要注意：输入输出帧是否在同一buffer需由使用者判断，本scale sample中默认输入输出不在同一buffer。

#### COVER & CORNER\_RECT<a name="ZH-CN_TOPIC_0000002253503029"></a>

1.  应用场景：在图像中打COVER 或 CORNER\_RECT。
    -   对图像的某块区域进行遮挡时，向该区域叠加纯色块。
    -   重点突出画面中的区域和某个目标（例如人脸，宠物等）时，可以使用空心矩形框（实线框）或角框圈出来。

2.  用例功能：在图像上叠加显示1个绿色实心矩形，5个粉色角框，如下图所示

    ![](figures/zh-cn_image_0000002218554476.png)

3.  操作流程
    -   参考[代码流程](#ZH-CN_TOPIC_0000002218383324)，在步骤4中使用sample\_vgs\_add\_case2\_task添加ss\_mpi\_vgs\_add\_cover\_task和ss\_mpi\_vgs\_add\_corner\_rect\_task。
    -   在ss\_mpi\_vgs\_add\_cover\_task任务中，重点是对第3个参数ot\_cover结构体数组指针和第4个参数array\_size进行配置，ot\_cover中包括cover type\(矩形/任意四边形\)和对应属性、颜色，array\_size为cover数目。
    -   在ss\_mpi\_vgs\_add\_corner\_rect\_task任务中，重点是第3个参数ot\_corner\_rect、第4个参数ot\_corner\_rect\_attr、第5个参数array\_size同样为corner\_rect数目。ot\_corner\_rect包括区域和水平/垂直线长以及线宽，ot\_corner\_rect\_attr包括角框类型\(角框/实线框\)和颜色。
    -   在非压缩场景中，输入输出图像必须在同一buffer内。

#### LINE<a name="ZH-CN_TOPIC_0000002218383328"></a>

1.  应用场景：在图像上叠加显示多条宽度/颜色不同的直线，根据自身需求，能够通过多次画线实现任意多边形、虚线的效果。
2.  用例功能：在图像上叠加显示1条蓝色倾斜直线，效果如图所示

    ![](figures/zh-cn_image_0000002253394305.png)

3.  操作流程
    -   参考[代码流程](#ZH-CN_TOPIC_0000002218383324)，在步骤4中添加任务时使用ss\_mpi\_vgs\_add\_draw\_line\_task。
    -   在ss\_mpi\_vgs\_add\_draw\_line\_task任务中，重点是对第3个参数ot\_vgs\_line和第4个参数array\_size线条个数，其中ot\_vgs\_line中包括线段起始点和终点，以及它们的厚度和颜色。
    -   在非压缩场景中，输入输出图像必须在同一buffer内。

#### ROTATE<a name="ZH-CN_TOPIC_0000002253382945"></a>

1.  应用场景：对图像进行旋转操作，用于用户对操作界面进行旋转或设备旋转安装时的场景。
2.  用例功能：对图像旋转90度，效果如图所示。

    ![](figures/zh-cn_image_0000002220139908.png)

3.  操作流程
    -   参考[代码流程](#ZH-CN_TOPIC_0000002218383324)，在步骤4中添加任务时使用ss\_mpi\_vgs\_add\_rotation\_task。
    -   在ss\_mpi\_vgs\_add\_rotation\_task任务中，重点是第3个参数旋转角度，配置需要的旋转角度即可。
    -   当旋转90度或270度时，输入输出必须为不同buffer。

#### LUMA\_SUM<a name="ZH-CN_TOPIC_0000002218543152"></a>

1.  应用场景：计算图像指定区域亮度和，用于osd反色控制
2.  用例功能：计算图像指定4个40x40区域亮度和，输入图像和区域参数，得到结果如下

    ![](figures/zh-cn_image_0000002218554480.png)

3.  操作流程
    -   参考[代码流程](#ZH-CN_TOPIC_0000002218383324)，在步骤4中添加任务时使用ss\_mpi\_vgs\_add\_luma\_task。
    -   在ss\_mpi\_vgs\_add\_luma\_task任务中，第3个参数配置需要计算亮度和的区域数组指针，第4个参数是亮度和区域数目，第5个参数是存储亮度和的数组指针
    -   亮度和任务仅检查输入帧的合法性。

## vie<a name="ZH-CN_TOPIC_0000001969863381"></a>

VIE sample主要展示VI-VPSS-VENC各种模式通路，主要功能是对接sensor，并对sensor的数据进行isp降噪等效果处理，处理后的数据传递给VPSS和VENC模块。除了场景通路，其他sample还穿插了WDR、FPN、ROTATION/LDC，低延时，用户图片，多路接入以及模式切换，以下介绍sample方式。

-   **[sample\_vie\_all\_mode](#ZH-CN_TOPIC_0000001969863377)**  

-   **[sample\_vie\_wdr](#ZH-CN_TOPIC_0000001969743605)**  

-   **[sample\_vie\_fpn](#ZH-CN_TOPIC_0000001942665130)**  

-   **[sample\_vie\_ldc\_rotation](#ZH-CN_TOPIC_0000001942824442)**  

-   **[sample\_vie\_low\_delay](#ZH-CN_TOPIC_0000001969743621)**  

-   **[sample\_vie\_user\_pic](#ZH-CN_TOPIC_0000001942665142)**  

-   **[sample\_vie\_two\_sensor](#ZH-CN_TOPIC_0000001942665138)**  

-   **[sample\_vie\_switch\_mode](#ZH-CN_TOPIC_0000002218445022)**  

-   **[sample\_vie\_switch\_resolution](#ZH-CN_TOPIC_0000002253444657)**  

-   **[sample\_vie\_run\_be\_switch\_mode](#ZH-CN_TOPIC_0000002218604854)**  

### sample\_vie\_all\_mode<a name="ZH-CN_TOPIC_0000001969863377"></a>

1.  使用场景

    对接SENSOR，启动VI-VPSS-VENC数据流通路。

1.  数据流

**图 1**  VI在线VPSS在线<a name="fig394416221369"></a>  

![](figures/zh-cn_image_0000002247214617.png)

**图 2**  VI在线VPSS离线<a name="fig237819123710"></a>  
![](figures/VI在线VPSS离线.png "VI在线VPSS离线")

**图 3**  VI离线VPSS在线<a name="fig155141424143712"></a>  
![](figures/VI离线VPSS在线.png "VI离线VPSS在线")

**图 4**  VI离线VPSS离线<a name="fig82475316382"></a>  
![](figures/VI离线VPSS离线.png "VI离线VPSS离线")

1.  软件配置流程

1.  配置SYS和VB，包含VI-VPSS工作模式，AIISP模式以及VB大小及个数等;
2.  配置MIPIRX，配置LANE属性及分配模式;
3.  配置VI，包含DEV、BIND、GROUP、PIPE和CHN的配置;
4.  配置ISP;
5.  配置VPSS;
6.  配置VENC。

注意：以下章节无特殊说明起通路流程与此次保持一致，不再重复描写。

### sample\_vie\_wdr<a name="ZH-CN_TOPIC_0000001969743605"></a>

1.  使用场景

    WDR（Wide Dynamic Range，宽动态范围）是一种图像处理技术，主要用于改善在高对比度光照环境下拍摄的图像质量。在一些场景下，比如室内室外光线差异极大的地方，或者强光源直射的地方，普通的摄像头可能会因为过曝或欠曝而无法清晰地捕捉到所有细节。WDR技术通过结合不同曝光时间的多张图像来生成一张最终的图像，在这张图像中，亮部和暗部的细节都能得到较好的保留。这样就能使得在极端光照条件下也能获得更加自然、清晰的图像效果。

    线性模式与WDR模式效果对比：

    ![](figures/zh-cn_image_0000002247940013.png)

1.  使用说明
    -   load脚本时需要使用参数profile=1，以20s为例，ko加载命令为 ./load3516cv610\_20s\_debug -a -profile 1;
    -   Hi3516CV610-10B默认的VICAP及ISP0频点较低，若需要接入WDR时序，需要更改SYS\_CFG模块的HI3516CV610\_10B\_WDR宏值以接入WDR时序，详见《SYS\_CFG 配置指南》。
    -   默认SENSOR HY006\_3814\_0011\_MIPI\_4M\_30FPS\_10BIT不支持WDR模式，但是sample中预留HY006\_3814\_0011\_MIPI\_4M\_30FPS\_10BIT\_WDR2TO1配置，若用户接入一个可支持WDR时序的SENSOR，可根据预留配置做适配。主要适配点包括（搜索关键字HY006\_3814\_0011\_MIPI\_4M\_30FPS\_10BIT\_WDR2TO1适配即可）：
        -   在Makefile中链接SENSOR库；
        -   适配MIPI\_RX属性；
        -   适配ISP\_PUB\_ATTR属性；
        -   适配VI、ISP宽高；
        -   适配VI的PIPE路数；
        -   适配WDR模式。

1.  场景数据流

    **图 1**  VI在线VPSS在线<a name="fig197117571465"></a>  
    ![](figures/VI在线VPSS在线.png "VI在线VPSS在线")

    **图 2**  VI在线VPSS离线<a name="fig10711155714464"></a>  
    ![](figures/VI在线VPSS离线-6.png "VI在线VPSS离线-6")

    **图 3**  VI离线VPSS在线<a name="fig20711135710468"></a>  
    ![](figures/VI离线VPSS在线-7.png "VI离线VPSS在线-7")

    **图 4**  VI离线VPSS离线<a name="fig9711557174614"></a>  
    ![](figures/VI离线VPSS离线-8.png "VI离线VPSS离线-8")

2.  接口配置

1.  根据SENSOR型号及序列确认WDR模式，例如帧WDR、行WDR;
2.  根据数据场景选择VI是否在线；
3.  若VI在线且处于行WDR模式，根据指导配置数据缓存卷绕行cache\_line，可节省内存；
4.  根据用户需求配置其他参数；
5.  VI绑定之后创建PIPE之前，调用ss\_mpi\_vi\_set\_wdr\_fusion\_grp\_attr设置WDR组属性。

### sample\_vie\_fpn<a name="ZH-CN_TOPIC_0000001942665130"></a>

1.  使用场景

    固定模式噪声（Fixed Pattern Noise，FPN）是一种常见的图像传感器噪声类型，这种噪声通常是由于传感器内部的物理缺陷或不均匀性造成的。FPN可能导致图像中出现明显的条纹或斑点，影响图像的清晰度和对比度。Hi3516CV610提供去FPN功能，去除SENSOR产生的固定噪声，图像效果更佳。

    **图 1**  未去FPN<a name="fig499115945015"></a>  
    ![](figures/未去FPN.jpg "未去FPN")

    **图 2**  去FPN效果<a name="fig3992059145019"></a>  
    ![](figures/去FPN效果.png "去FPN效果")

1.  场景数据流

    ![](figures/zh-cn_image_0000002212092808.png)

1.  流程配置

1.  正常起VI-VPSS-VENC通路；
2.  调用ss\_mpi\_vb\_create\_pool接口创建池子，并调用ss\_mpi\_vb\_get\_blk接口准备黑帧VB;
3.  调用ss\_mpi\_vi\_disable\_chn接口关闭通道；
4.  调用ss\_mpi\_isp\_fpn\_calibrate接口启动标定；
5.  标定结束后会输出一张黑帧，并保存到sample的同级目录下，再调用ss\_mpi\_vi\_enable\_chn接口使能通道；
6.  读取保存的黑帧，并调用ss\_mpi\_isp\_set\_fpn\_attr启动校正。

1.  注意事项

-   写黑帧信息时会调用fwrite函数往DDR写数据，若同时写出多张黑帧可能会造成系统OOM。
-   如果标定时未遮住镜头，会把采集到的图像当成噪点处理，标定后图像呈现粉色。

### sample\_vie\_ldc\_rotation<a name="ZH-CN_TOPIC_0000001942824442"></a>

1.  使用场景

    对SENSOR采集的数据或者用户送的数据进行固定角度旋转和LDC校正处理。

    **图 1**  原始图<a name="fig1212105111514"></a>  
    ![](figures/原始图.png "原始图")

    **图 2**  旋转+LDC校正效果图<a name="fig112131551165110"></a>  
    ![](figures/旋转+LDC校正效果图.png "旋转+LDC校正效果图")

1.  场景数据流图

    ![](figures/zh-cn_image_0000002212435530.png)

1.  流程配置

1.  正常起VI-VPSS-VENC通路；
2.  选择所需的LDC类型，调用ss\_mpi\_vi\_set\_chn\_ldc\_attr启动LDC校正功能；
3.  选择所需的旋转角度，调用ss\_mpi\_vi\_set\_chn\_rotation启动旋转功能。

1.  注意事项

-   仅支持VI-VPSS离线模式下使用；
-   仅支持固定角度旋转。

### sample\_vie\_low\_delay<a name="ZH-CN_TOPIC_0000001969743621"></a>

1.  使用场景

    离线模式下，low\_delay功能可降低数据接收到发送至后端模块之间的延时，即降低端到端延时。

    关闭低延时效果：

    ![](figures/zh-cn_image_0000002212500666.png)

    ![](figures/zh-cn_image_0000002212354618.png)

    开启低延时效果：

    ![](figures/zh-cn_image_0000002212501618.png)

    ![](figures/zh-cn_image_0000002212353606.png)

1.  场景数据流

    关闭低延时：

    ![](figures/zh-cn_image_0000002247497809.png)

    开启低延时：

    ![](figures/zh-cn_image_0000002247503261.png)

1.  流程配置

1.  正常起VI-VPSS-VENC通路；
2.  调用ss\_mpi\_vi\_set\_pipe\_low\_delay接口使能vi\_pipe低延时功能；
3.  调用ss\_mpi\_vpss\_set\_chn\_low\_delay接口使能vpss\_chn低延时功能。

1.  注意事项

    vi\_chn支持输入输出低延时，但是vpss仅支持输出低延时，因此VI绑定VPSS时不能使能vi\_chn低延时。

### sample\_vie\_user\_pic<a name="ZH-CN_TOPIC_0000001942665142"></a>

1.  使用场景

    当用户数据流不稳定或者sensor断流时，使能用户图片功能显示自定义的图片，可以是logo等。

1.  场景数据流

    ![](figures/zh-cn_image_0000002212378620.png)

1.  流程配置

1.  正常起VI-VPSS-VENC通路；
2.  调用ss\_mpi\_vi\_set\_pipe\_user\_pic接口设置需要显示的图片；
3.  调用ss\_mpi\_vi\_set\_pipe\_3dnr\_attr接口关闭3DNR功能；
4.  调用ss\_mpi\_vi\_enable\_pipe\_user\_pic接口使能用户图片功能。

1.  注意事项

sample默认开启3DNR功能，使能用户图片前需要确保关闭3DNR，否则会因为有参考导致残影。

### sample\_vie\_two\_sensor<a name="ZH-CN_TOPIC_0000001942665138"></a>

1.  使用场景

    VI有两个设备，可支持接入两路SENSOR。

1.  场景数据流

    ![](figures/zh-cn_image_0000002247473417.png)、

1.  流程配置

1.  确认两路SENSOR的I2C号，SENSOR0使用I2C0，默认SENSOR1使用I2C1；
2.  确认MIPI LANE分配模式为LANE\_DIVIDE\_MODE\_1， 并且确认两路的LANE\_ID，使用ioctl\(fd, OT\_MIPI\_SET\_DEV\_ATTR, combo\_dev\_attr\)接口配置MIPI属性；
3.  VI和ISP需要开启两路DEV和两路PIPE，DEV分别绑定PIPE，其他流程和单路基本一致。

1.  注意事项

无

### sample\_vie\_switch\_mode<a name="ZH-CN_TOPIC_0000002218445022"></a>

1.  使用场景

    该sample的主要展现线性模式和WDR模式的切换过程，用户应用于实际环境的ISO值切换工作模式。

2.  场景数据流

    **图 1**  线性数据流<a name="fig202491540310"></a>  
    ![](figures/线性数据流.png "线性数据流")

    **图 2**  切换WDR模式的数据流<a name="fig224924139"></a>  
    ![](figures/切换WDR模式的数据流.png "切换WDR模式的数据流")

>![](public_sys-resources/icon-note.gif) **说明：** 
>VI在线VPSS离线、VI离线VPSS在线、VI离线VPSS离线和VI在线VPSS在线流程和数据流基本一致，这里不一一描述。

1.  流程步骤

1.  正常启动VI和ISP线性通路；
2.  正常退出VI通路，不退出ISP通路；
3.  设置为WDR模式；
4.  启动VI DEV、BIND、GROUP相关通路；
5.  确认WDR切换是否完成\(wdr\_switch\_finish\)，参考ss\_mpi\_isp\_query\_inner\_state\_info接口；
6.  切换成功后启动VI PIPE及CHN相关通路。

1.  注意事项

无

### sample\_vie\_switch\_resolution<a name="ZH-CN_TOPIC_0000002253444657"></a>

1.  使用场景

    该sample的主要展现前端模块MIPIRX和ISP动态裁剪分辨率的过程。从源数据进行裁剪，降低后端模块的带宽。

2.  场景数据流

    **图 1**  裁剪前分辨率为SNESOR输入分辨率<a name="fig1175210247518"></a>  
    ![](figures/裁剪前分辨率为SNESOR输入分辨率.png "裁剪前分辨率为SNESOR输入分辨率")

    **图 2**  裁剪后分辨率为1920\*1080<a name="fig10752102416510"></a>  
    ![](figures/裁剪后分辨率为1920-1080.png "裁剪后分辨率为1920-1080")

>![](public_sys-resources/icon-note.gif) **说明：** 
>VI在线VPSS离线、VI离线VPSS在线、VI离线VPSS离线和VI在线VPSS在线流程和数据流基本一致，这里不一一描述。

1.  流程步骤

1.  正常启动VI-VPSS-VENC通路；
2.  正常退出VI-VPSS-VENC通路，但不退出ISP；
3.  更改MIPI\_RX, ISP, VI, ISP, VENC模块的通路分辨率；
4.  启动VI部分通路: DEV、BIND、GROUP；
5.  确认分辨率切换是否完成（res\_switch\_finish），参考ss\_mpi\_isp\_query\_inner\_state\_info接口；
6.  切换成功后启动VI完整通路（PIPE、CHN）；
7.  启动VPSS-VENC通路。

1.  注意事项

无

### sample\_vie\_run\_be\_switch\_mode<a name="ZH-CN_TOPIC_0000002218604854"></a>

1.  使用场景

    在抓raw之后，离线调用BE处理的场景，ISP推荐使用run\_be模式。

2.  流程步骤

1.  配置VI后，初始化ISP外部寄存器前，设置ISP控制参数中isp\_run\_wakeup\_select为1（BE帧结束中断），参考ss\_mpi\_isp\_set\_ctrl\_param接口。
2.  从前往后启动ISP、VPSS、VENC模块。
3.  从VI PIPE抓raw处理后并送回，参考ss\_mpi\_vi\_get\_pipe\_frame、ss\_mpi\_vi\_send\_pipe\_frame接口。
4.  参考[sample\_vie\_switch\_mode](#ZH-CN_TOPIC_0000002218445022)切换WDR模式。

# 加载KO卡住<a name="ZH-CN_TOPIC_0000001969743617"></a>

加载卡住原因：

-   uboot烧写错误：使用Hi3516CV610-20S芯片，但烧写了Hi3516CV610-00S表格。
-   pm.ko没有加载。

# 工具链问题<a name="ZH-CN_TOPIC_0000001969743613"></a>

查看工具链安装路径：查看服务器环境变量 /etc/profile。

**图 1**  对应工具链路径<a name="fig455mcpsimp"></a>  

![](figures/zh-cn_image_0000002250837321.png)

>![](public_sys-resources/icon-notice.gif) **须知：** 
>工具链安装后需要执行source /etc/profile生效。

