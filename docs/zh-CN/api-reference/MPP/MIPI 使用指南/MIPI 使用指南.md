---
docs-build.title: MIPI 使用指南
---

# 前言<a name="ZH-CN_TOPIC_0000001388876777"></a>

**产品版本<a name="section178mcpsimp"></a>**

与本文档相对应的产品版本如下。

<a name="table181mcpsimp"></a>
<table><thead align="left"><tr id="row186mcpsimp"><th class="cellrowborder" valign="top" width="32%" id="mcps1.1.3.1.1"><p id="p188mcpsimp"><a name="p188mcpsimp"></a><a name="p188mcpsimp"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68%" id="mcps1.1.3.1.2"><p id="p190mcpsimp"><a name="p190mcpsimp"></a><a name="p190mcpsimp"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row192mcpsimp"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p194mcpsimp"><a name="p194mcpsimp"></a><a name="p194mcpsimp"></a>Hi3519D</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p196mcpsimp"><a name="p196mcpsimp"></a><a name="p196mcpsimp"></a>V500</p>
</td>
</tr>
<tr id="row18400706286"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p7849122410221"><a name="p7849122410221"></a><a name="p7849122410221"></a>Hi3516D</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p7849924132212"><a name="p7849924132212"></a><a name="p7849924132212"></a>V500</p>
</td>
</tr>
<tr id="row1375618888"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row192693481515"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p1839145765110"><a name="p1839145765110"></a><a name="p1839145765110"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p239357175116"><a name="p239357175116"></a><a name="p239357175116"></a>V610</p>
</td>
</tr>
<tr id="row15477526561"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p5807205821419"><a name="p5807205821419"></a><a name="p5807205821419"></a>Hi3511C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p780755812141"><a name="p780755812141"></a><a name="p780755812141"></a>V100</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-note.gif) **说明：** 
>-   未有特殊说明，Hi3516DV500与Hi3519DV500、Hi3516CV608与Hi3516CV610内容完全一致。
>-   Hi3516CV610、Hi3511CV100不支持MIPI\_TX。

**读者对象<a name="section197mcpsimp"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师

**符号约定<a name="section203mcpsimp"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table206mcpsimp"></a>
<table><thead align="left"><tr id="row211mcpsimp"><th class="cellrowborder" valign="top" width="18%" id="mcps1.1.3.1.1"><p id="p213mcpsimp"><a name="p213mcpsimp"></a><a name="p213mcpsimp"></a>符号</p>
</th>
<th class="cellrowborder" valign="top" width="82%" id="mcps1.1.3.1.2"><p id="p215mcpsimp"><a name="p215mcpsimp"></a><a name="p215mcpsimp"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row217mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p219mcpsimp"><a name="p219mcpsimp"></a><a name="p219mcpsimp"></a><a name="image105"></a><a name="image105"></a><span><img id="image105" src="figures/zh-cn_image_0000001388876797.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.1.3.1.2 "><p id="p221mcpsimp"><a name="p221mcpsimp"></a><a name="p221mcpsimp"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row222mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p224mcpsimp"><a name="p224mcpsimp"></a><a name="p224mcpsimp"></a><a name="image106"></a><a name="image106"></a><span><img id="image106" src="figures/zh-cn_image_0000001338836418.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.1.3.1.2 "><p id="p226mcpsimp"><a name="p226mcpsimp"></a><a name="p226mcpsimp"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row227mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p229mcpsimp"><a name="p229mcpsimp"></a><a name="p229mcpsimp"></a><a name="image107"></a><a name="image107"></a><span><img id="image107" src="figures/zh-cn_image_0000001338676498.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.1.3.1.2 "><p id="p231mcpsimp"><a name="p231mcpsimp"></a><a name="p231mcpsimp"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row232mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p234mcpsimp"><a name="p234mcpsimp"></a><a name="p234mcpsimp"></a><a name="image108"></a><a name="image108"></a><span><img id="image108" src="figures/zh-cn_image_0000001389156449.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.1.3.1.2 "><p id="p236mcpsimp"><a name="p236mcpsimp"></a><a name="p236mcpsimp"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p237mcpsimp"><a name="p237mcpsimp"></a><a name="p237mcpsimp"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row238mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p240mcpsimp"><a name="p240mcpsimp"></a><a name="p240mcpsimp"></a><a name="image109"></a><a name="image109"></a><span><img id="image109" src="figures/zh-cn_image_0000001389076321.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.1.3.1.2 "><p id="p242mcpsimp"><a name="p242mcpsimp"></a><a name="p242mcpsimp"></a>对正文中重点信息的补充说明。</p>
<p id="p243mcpsimp"><a name="p243mcpsimp"></a><a name="p243mcpsimp"></a>“说明”不是安全警示信息，不涉及人身、设备及环境伤害信息。</p>
</td>
</tr>
</tbody>
</table>

**修订记录<a name="section244mcpsimp"></a>**

修订记录累积了每次文档更新的说明。最新版本的文档包含以前所有文档版本的更新内容。

<a name="table2674mcpsimp"></a>
<table><thead align="left"><tr id="row2680mcpsimp"><th class="cellrowborder" valign="top" width="12.64%" id="mcps1.1.4.1.1"><p id="p2682mcpsimp"><a name="p2682mcpsimp"></a><a name="p2682mcpsimp"></a><strong id="b2683mcpsimp"><a name="b2683mcpsimp"></a><a name="b2683mcpsimp"></a>文档版本</strong></p>
</th>
<th class="cellrowborder" valign="top" width="21.029999999999998%" id="mcps1.1.4.1.2"><p id="p2685mcpsimp"><a name="p2685mcpsimp"></a><a name="p2685mcpsimp"></a><strong id="b2686mcpsimp"><a name="b2686mcpsimp"></a><a name="b2686mcpsimp"></a>发布日期</strong></p>
</th>
<th class="cellrowborder" valign="top" width="66.33%" id="mcps1.1.4.1.3"><p id="p2688mcpsimp"><a name="p2688mcpsimp"></a><a name="p2688mcpsimp"></a><strong id="b2689mcpsimp"><a name="b2689mcpsimp"></a><a name="b2689mcpsimp"></a>修改说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row2699mcpsimp"><td class="cellrowborder" valign="top" width="12.64%" headers="mcps1.1.4.1.1 "><p id="p2701mcpsimp"><a name="p2701mcpsimp"></a><a name="p2701mcpsimp"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="21.029999999999998%" headers="mcps1.1.4.1.2 "><p id="p2703mcpsimp"><a name="p2703mcpsimp"></a><a name="p2703mcpsimp"></a>2026-06-30</p>
</td>
<td class="cellrowborder" valign="top" width="66.33%" headers="mcps1.1.4.1.3 "><p id="p2705mcpsimp"><a name="p2705mcpsimp"></a><a name="p2705mcpsimp"></a>第1次临时版本发布。</p>
</td>
</tr>
</tbody>
</table>

# MIPI使用指南<a name="ZH-CN_TOPIC_0000001338996378"></a>

-   **[概述](#ZH-CN_TOPIC_0000001389076285)**  

-   **[重要概念](#ZH-CN_TOPIC_0000001389156425)**  

-   **[功能描述](#ZH-CN_TOPIC_0000001338836406)**  

-   **[功能宏配置指南](#ZH-CN_TOPIC_0000002158589321)**  

-   **[API参考](#ZH-CN_TOPIC_0000001388956357)**  

-   **[数据类型](#ZH-CN_TOPIC_0000001388956365)**  

-   **[MIPI TX模块参数](#ZH-CN_TOPIC_0000001338836402)**  

-   **[Proc信息](#ZH-CN_TOPIC_0000001389076297)**  

-   **[FAQ](#ZH-CN_TOPIC_0000001338676466)**  

-   **[错误码](#ZH-CN_TOPIC_0000001796775124)**  

## 概述<a name="ZH-CN_TOPIC_0000001389076285"></a>

MIPI\_RX通过低电压差分信号接收原始视频数据，将接收到的串行差分信号（serial differential signal）转化为DC（Digital Camera）时序后传递给下一级模块VICAP（Video Capture）

MIPI\_RX支持MIPI D-PHY、LVDS（Low-Voltage Differential Signal）、HiSPI（High-Speed Serial Pixel Interface）等串行视频信号输入，同时兼容DC视频接口。

MIPI\_TX 接口的应用层支持MIPI DSI、MIPI CSI-2协议的发送，物理层支持MIPI D-PHY-V1.2串行输出。

The Display Serial Interface（DSI）接口是移动行业处理器接口联盟（Mobile Industry Processor Interface alliance, MIPI联盟）定义的一种高速串行接口，主要用于处理器和显示模块之间的连接。Camera Serial Interface 2（CSI-2）是MIPI联盟定义的另一种高速接口，主要用于图像采集模块和处理器之间的连接。

>![](public_sys-resources/icon-note.gif) **说明：** 
>Hi3516CV610、Hi3511CV100不支持MIPI\_TX。

## 重要概念<a name="ZH-CN_TOPIC_0000001389156425"></a>

-   MIPI

    MIPI的全称是Mobile Industry Processor Interface\(移动行业处理器接口\)，本文描述的MIPI接口特指物理层使用D-PHY传输规范，协议层使用CSI-2的通信接口。

-   LVDS

    LVDS的全称是Low Voltage differential Signaling\(低压差分信号\)，通过同步码区分消隐区和有效数据。

-   Lane

    用于连接发送端和接收端的一对高速差分线，即可以是时钟Lane，也可以是数据Lane。

-   同步码

    MIPI接口使用CSI-2里面的短包进行同步，LVDS使用同步码区分有效数据和消隐区。LVDS有两种同步方式：

    -   使用SOF/EOF表示帧起始和结束，使用SOL/EOL表示行的起始和结束。同步方式如[图1](#fig9405124663417)所示。

        **图 1**  SOF/EOF/SOL/EOL同步方式<a name="fig9405124663417"></a>  
        ![](figures/SOF-EOF-SOL-EOL同步方式.png "SOF-EOF-SOL-EOL同步方式")

    -   使用SAV\(invalid\) EAV\(invalid\)表示消隐区的无效数据开始和结束，使用SAV\(valid\) EAV\(valid\)表示有效像素数据的开始和结束。

        每个同步码由4个字段组成，每个字段的位宽与像素数据位宽保持一致。前3个字段为固定基准码字，第4个字段由sensor厂家确定。

        由于不同的sensor可能会有不同的同步码，所以需要根据sensor配置同步码。同步方式如[图2](#fig1737184853619)所示。

        **图 2**  SAV/EAV同步方式<a name="fig1737184853619"></a>  
        ![](figures/SAV-EAV同步方式.png "SAV-EAV同步方式")

-   DOL

    DOL的全称是Digital Overlap，指SONY的WDR功能。

## 功能描述<a name="ZH-CN_TOPIC_0000001338836406"></a>

MIPI\_RX是一个支持多种差分视频输入接口的采集单元，通过combo-PHY接收MIPI/LVDS/sub-LVDS/HiSPI/DC接口的数据，通过不同的功能模式配置，MIPI\_RX可以支持多种速度和分辨率的数据传输需求，支持多种外部输入设备。最大支持Lane个数如[表1](#_Ref484179711)所示。

**表 1**  最大支持Lane的个数

<a name="_Ref484179711"></a>
<table><thead align="left"><tr id="row472mcpsimp"><th class="cellrowborder" valign="top" width="28.999999999999996%" id="mcps1.2.3.1.1"><p id="p474mcpsimp"><a name="p474mcpsimp"></a><a name="p474mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="71%" id="mcps1.2.3.1.2"><p id="p476mcpsimp"><a name="p476mcpsimp"></a><a name="p476mcpsimp"></a>最大支持lane数</p>
</th>
</tr>
</thead>
<tbody><tr id="row477mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.2.3.1.1 "><p id="p479mcpsimp"><a name="p479mcpsimp"></a><a name="p479mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.2.3.1.2 "><p id="p481mcpsimp"><a name="p481mcpsimp"></a><a name="p481mcpsimp"></a>MIPI_RX最大支持8Lane MIPI输入或8Lane LVDS输入。</p>
</td>
</tr>
<tr id="row1697014451608"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.2.3.1.1 "><p id="p169719451401"><a name="p169719451401"></a><a name="p169719451401"></a>Hi3516DV500</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.2.3.1.2 "><p id="p79714450011"><a name="p79714450011"></a><a name="p79714450011"></a>MIPI_RX最大支持4Lane MIPI输入或4Lane LVDS输入。</p>
</td>
</tr>
<tr id="row1035110375574"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.2.3.1.1 "><p id="p15957153662110"><a name="p15957153662110"></a><a name="p15957153662110"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.2.3.1.2 "><p id="p4957636112110"><a name="p4957636112110"></a><a name="p4957636112110"></a>MIPI_RX最大支持4Lane MIPI输入或4Lane LVDS输入。</p>
</td>
</tr>
<tr id="row96989101117"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.2.3.1.1 "><p id="p2922112701714"><a name="p2922112701714"></a><a name="p2922112701714"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.2.3.1.2 "><p id="p189221827141720"><a name="p189221827141720"></a><a name="p189221827141720"></a>MIPI_RX最大支持4Lane MIPI输入。</p>
</td>
</tr>
</tbody>
</table>

MIPI\_RX能同时对接多个sensor，最多对接sensor的数目如[表2](#_Ref502909111)所示。

**表 2**  最大对接sensor或mipi csi发送器数目

<a name="_Ref502909111"></a>
<table><thead align="left"><tr id="row489mcpsimp"><th class="cellrowborder" valign="top" width="28.999999999999996%" id="mcps1.2.3.1.1"><p id="p491mcpsimp"><a name="p491mcpsimp"></a><a name="p491mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="71%" id="mcps1.2.3.1.2"><p id="p493mcpsimp"><a name="p493mcpsimp"></a><a name="p493mcpsimp"></a>对接sensor或mipi csi发送器数目</p>
</th>
</tr>
</thead>
<tbody><tr id="row495mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.2.3.1.1 "><p id="p497mcpsimp"><a name="p497mcpsimp"></a><a name="p497mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.2.3.1.2 "><p id="p499mcpsimp"><a name="p499mcpsimp"></a><a name="p499mcpsimp"></a>4</p>
</td>
</tr>
<tr id="row189113293111"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.2.3.1.1 "><p id="p1291111291416"><a name="p1291111291416"></a><a name="p1291111291416"></a>Hi3516DV500</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.2.3.1.2 "><p id="p791115291215"><a name="p791115291215"></a><a name="p791115291215"></a>2</p>
</td>
</tr>
<tr id="row4404111318584"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.2.3.1.1 "><p id="p831525512211"><a name="p831525512211"></a><a name="p831525512211"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.2.3.1.2 "><p id="p194042136588"><a name="p194042136588"></a><a name="p194042136588"></a>2</p>
</td>
</tr>
<tr id="row113622155211"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.2.3.1.1 "><p id="p16362715422"><a name="p16362715422"></a><a name="p16362715422"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.2.3.1.2 "><p id="p133622156213"><a name="p133622156213"></a><a name="p133622156213"></a>1</p>
</td>
</tr>
</tbody>
</table>

MIPI\_RX最大能同时对接不同数量的sensor或mipi csi发送器，每个sensor或mipi csi发送器需要的Lane也不尽相同。因此用户需要确定MIPI\_RX的LANE分布模式。具体的Lane分布模式请参见[表3](#_Toc468799631)。

**表 3**  MIPI\_RX Lane分布模式

<a name="_Toc468799631"></a>
<table><thead align="left"><tr id="row511mcpsimp"><th class="cellrowborder" valign="top" width="26.732673267326735%" id="mcps1.2.7.1.1"><p id="p513mcpsimp"><a name="p513mcpsimp"></a><a name="p513mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="11.881188118811883%" id="mcps1.2.7.1.2"><p id="p515mcpsimp"><a name="p515mcpsimp"></a><a name="p515mcpsimp"></a>Mode</p>
</th>
<th class="cellrowborder" valign="top" width="14.851485148514854%" id="mcps1.2.7.1.3"><p id="p517mcpsimp"><a name="p517mcpsimp"></a><a name="p517mcpsimp"></a>DEV0</p>
</th>
<th class="cellrowborder" valign="top" width="14.851485148514854%" id="mcps1.2.7.1.4"><p id="p519mcpsimp"><a name="p519mcpsimp"></a><a name="p519mcpsimp"></a>DEV1</p>
</th>
<th class="cellrowborder" valign="top" width="15.841584158415845%" id="mcps1.2.7.1.5"><p id="p521mcpsimp"><a name="p521mcpsimp"></a><a name="p521mcpsimp"></a>DEV2</p>
</th>
<th class="cellrowborder" valign="top" width="15.841584158415845%" id="mcps1.2.7.1.6"><p id="p523mcpsimp"><a name="p523mcpsimp"></a><a name="p523mcpsimp"></a>DEV3</p>
</th>
</tr>
</thead>
<tbody><tr id="row525mcpsimp"><td class="cellrowborder" rowspan="5" valign="top" width="26.732673267326735%" headers="mcps1.2.7.1.1 "><p id="p527mcpsimp"><a name="p527mcpsimp"></a><a name="p527mcpsimp"></a>Hi3519DV500</p>
<p id="p382881313214"><a name="p382881313214"></a><a name="p382881313214"></a></p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.7.1.2 "><p id="p529mcpsimp"><a name="p529mcpsimp"></a><a name="p529mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.3 "><p id="p531mcpsimp"><a name="p531mcpsimp"></a><a name="p531mcpsimp"></a>L0~L7</p>
</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.4 "><p id="p533mcpsimp"><a name="p533mcpsimp"></a><a name="p533mcpsimp"></a>N</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.5 "><p id="p535mcpsimp"><a name="p535mcpsimp"></a><a name="p535mcpsimp"></a>N</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.6 "><p id="p537mcpsimp"><a name="p537mcpsimp"></a><a name="p537mcpsimp"></a>N</p>
</td>
</tr>
<tr id="row538mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p540mcpsimp"><a name="p540mcpsimp"></a><a name="p540mcpsimp"></a>1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p542mcpsimp"><a name="p542mcpsimp"></a><a name="p542mcpsimp"></a>L0~L3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p544mcpsimp"><a name="p544mcpsimp"></a><a name="p544mcpsimp"></a>N</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p546mcpsimp"><a name="p546mcpsimp"></a><a name="p546mcpsimp"></a>L4~L7</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 "><p id="p548mcpsimp"><a name="p548mcpsimp"></a><a name="p548mcpsimp"></a>N</p>
</td>
</tr>
<tr id="row549mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p551mcpsimp"><a name="p551mcpsimp"></a><a name="p551mcpsimp"></a>2</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p553mcpsimp"><a name="p553mcpsimp"></a><a name="p553mcpsimp"></a>L0~L3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p555mcpsimp"><a name="p555mcpsimp"></a><a name="p555mcpsimp"></a>N</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p557mcpsimp"><a name="p557mcpsimp"></a><a name="p557mcpsimp"></a>L4，L6</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 "><p id="p559mcpsimp"><a name="p559mcpsimp"></a><a name="p559mcpsimp"></a>L5，L7</p>
</td>
</tr>
<tr id="row560mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p562mcpsimp"><a name="p562mcpsimp"></a><a name="p562mcpsimp"></a>3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p564mcpsimp"><a name="p564mcpsimp"></a><a name="p564mcpsimp"></a>L0，L2</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p566mcpsimp"><a name="p566mcpsimp"></a><a name="p566mcpsimp"></a>L1，L3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p568mcpsimp"><a name="p568mcpsimp"></a><a name="p568mcpsimp"></a>L4，L6</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 "><p id="p570mcpsimp"><a name="p570mcpsimp"></a><a name="p570mcpsimp"></a>L5，L7</p>
</td>
</tr>
<tr id="row6828713123216"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p382881353219"><a name="p382881353219"></a><a name="p382881353219"></a>4</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p1082814139325"><a name="p1082814139325"></a><a name="p1082814139325"></a>L0，L2</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p8828101317327"><a name="p8828101317327"></a><a name="p8828101317327"></a>L1，L3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p138281313203214"><a name="p138281313203214"></a><a name="p138281313203214"></a>L4~L7</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 "><p id="p20828171310322"><a name="p20828171310322"></a><a name="p20828171310322"></a>N</p>
</td>
</tr>
<tr id="row22845551911"><td class="cellrowborder" rowspan="2" valign="top" width="26.732673267326735%" headers="mcps1.2.7.1.1 "><p id="p022381017220"><a name="p022381017220"></a><a name="p022381017220"></a>Hi3516DV500</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.7.1.2 "><p id="p1428514552118"><a name="p1428514552118"></a><a name="p1428514552118"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.3 "><p id="p328535513110"><a name="p328535513110"></a><a name="p328535513110"></a>L0-L3</p>
</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.4 "><p id="p1228520557112"><a name="p1228520557112"></a><a name="p1228520557112"></a>N</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.5 "><p id="p102857559119"><a name="p102857559119"></a><a name="p102857559119"></a>N</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.6 "><p id="p02851955717"><a name="p02851955717"></a><a name="p02851955717"></a>N</p>
</td>
</tr>
<tr id="row61015114214"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p11011311224"><a name="p11011311224"></a><a name="p11011311224"></a>1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p16101191024"><a name="p16101191024"></a><a name="p16101191024"></a>L0, L2</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p10101131622"><a name="p10101131622"></a><a name="p10101131622"></a>L1, L3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p0101611423"><a name="p0101611423"></a><a name="p0101611423"></a>N</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 "><p id="p13101111722"><a name="p13101111722"></a><a name="p13101111722"></a>N</p>
</td>
</tr>
<tr id="row1473412555585"><td class="cellrowborder" rowspan="2" valign="top" width="26.732673267326735%" headers="mcps1.2.7.1.1 "><p id="p19322113719312"><a name="p19322113719312"></a><a name="p19322113719312"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.7.1.2 "><p id="p152724711309"><a name="p152724711309"></a><a name="p152724711309"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.3 "><p id="p452714753016"><a name="p452714753016"></a><a name="p452714753016"></a>L0-L3</p>
</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.4 "><p id="p65271847173015"><a name="p65271847173015"></a><a name="p65271847173015"></a>N</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.5 "><p id="p85274479309"><a name="p85274479309"></a><a name="p85274479309"></a>N</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.6 "><p id="p1052724714308"><a name="p1052724714308"></a><a name="p1052724714308"></a>N</p>
</td>
</tr>
<tr id="row1499010016592"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p67231653133020"><a name="p67231653133020"></a><a name="p67231653133020"></a>1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p137231053163020"><a name="p137231053163020"></a><a name="p137231053163020"></a>L0, L2</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p87235533308"><a name="p87235533308"></a><a name="p87235533308"></a>L1, L3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p177237533302"><a name="p177237533302"></a><a name="p177237533302"></a>N</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 "><p id="p8723185319300"><a name="p8723185319300"></a><a name="p8723185319300"></a>N</p>
</td>
</tr>
<tr id="row26753411237"><td class="cellrowborder" valign="top" width="26.732673267326735%" headers="mcps1.2.7.1.1 "><p id="p1525426122019"><a name="p1525426122019"></a><a name="p1525426122019"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.7.1.2 "><p id="p10525426152017"><a name="p10525426152017"></a><a name="p10525426152017"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.3 "><p id="p252532642013"><a name="p252532642013"></a><a name="p252532642013"></a>L0~L3</p>
</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.4 "><p id="p1525202622013"><a name="p1525202622013"></a><a name="p1525202622013"></a>N</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.5 "><p id="p1252512617208"><a name="p1252512617208"></a><a name="p1252512617208"></a>N</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.6 "><p id="p125258263208"><a name="p125258263208"></a><a name="p125258263208"></a>N</p>
</td>
</tr>
</tbody>
</table>

MIPI\_RX具体的Lane管脚连接请参见[表4](#_Ref484014656)。

**表 4**  MIPI\_RX Lane管脚关系图

<a name="_Ref484014656"></a>
<table><thead align="left"><tr id="row582mcpsimp"><th class="cellrowborder" valign="top" width="18.81188118811881%" id="mcps1.2.7.1.1"><p id="p584mcpsimp"><a name="p584mcpsimp"></a><a name="p584mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="18.81188118811881%" id="mcps1.2.7.1.2"><p id="p586mcpsimp"><a name="p586mcpsimp"></a><a name="p586mcpsimp"></a>LANE</p>
</th>
<th class="cellrowborder" valign="top" width="15.841584158415845%" id="mcps1.2.7.1.3"><p id="p588mcpsimp"><a name="p588mcpsimp"></a><a name="p588mcpsimp"></a>MIPI0</p>
</th>
<th class="cellrowborder" valign="top" width="15.841584158415845%" id="mcps1.2.7.1.4"><p id="p590mcpsimp"><a name="p590mcpsimp"></a><a name="p590mcpsimp"></a>MIPI1</p>
</th>
<th class="cellrowborder" valign="top" width="15.841584158415845%" id="mcps1.2.7.1.5"><p id="p592mcpsimp"><a name="p592mcpsimp"></a><a name="p592mcpsimp"></a>MIPI2</p>
</th>
<th class="cellrowborder" valign="top" width="14.851485148514854%" id="mcps1.2.7.1.6"><p id="p594mcpsimp"><a name="p594mcpsimp"></a><a name="p594mcpsimp"></a>MIPI3</p>
</th>
</tr>
</thead>
<tbody><tr id="row596mcpsimp"><td class="cellrowborder" rowspan="8" valign="top" width="18.81188118811881%" headers="mcps1.2.7.1.1 "><p id="p598mcpsimp"><a name="p598mcpsimp"></a><a name="p598mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="18.81188118811881%" headers="mcps1.2.7.1.2 "><p id="p600mcpsimp"><a name="p600mcpsimp"></a><a name="p600mcpsimp"></a>Lane0</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.3 "><p id="p602mcpsimp"><a name="p602mcpsimp"></a><a name="p602mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.6 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row606mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p608mcpsimp"><a name="p608mcpsimp"></a><a name="p608mcpsimp"></a>Lane1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p610mcpsimp"><a name="p610mcpsimp"></a><a name="p610mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p612mcpsimp"><a name="p612mcpsimp"></a><a name="p612mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row615mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p617mcpsimp"><a name="p617mcpsimp"></a><a name="p617mcpsimp"></a>Lane2</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p619mcpsimp"><a name="p619mcpsimp"></a><a name="p619mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row623mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p625mcpsimp"><a name="p625mcpsimp"></a><a name="p625mcpsimp"></a>Lane3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p627mcpsimp"><a name="p627mcpsimp"></a><a name="p627mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p629mcpsimp"><a name="p629mcpsimp"></a><a name="p629mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row632mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p634mcpsimp"><a name="p634mcpsimp"></a><a name="p634mcpsimp"></a>Lane4</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p636mcpsimp"><a name="p636mcpsimp"></a><a name="p636mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p639mcpsimp"><a name="p639mcpsimp"></a><a name="p639mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row641mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p643mcpsimp"><a name="p643mcpsimp"></a><a name="p643mcpsimp"></a>Lane5</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p645mcpsimp"><a name="p645mcpsimp"></a><a name="p645mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p648mcpsimp"><a name="p648mcpsimp"></a><a name="p648mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 "><p id="p650mcpsimp"><a name="p650mcpsimp"></a><a name="p650mcpsimp"></a>√</p>
</td>
</tr>
<tr id="row651mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p653mcpsimp"><a name="p653mcpsimp"></a><a name="p653mcpsimp"></a>Lane6</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p655mcpsimp"><a name="p655mcpsimp"></a><a name="p655mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p658mcpsimp"><a name="p658mcpsimp"></a><a name="p658mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row660mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p662mcpsimp"><a name="p662mcpsimp"></a><a name="p662mcpsimp"></a>Lane7</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p664mcpsimp"><a name="p664mcpsimp"></a><a name="p664mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p667mcpsimp"><a name="p667mcpsimp"></a><a name="p667mcpsimp"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 "><p id="p669mcpsimp"><a name="p669mcpsimp"></a><a name="p669mcpsimp"></a>√</p>
</td>
</tr>
<tr id="row191838381311"><td class="cellrowborder" rowspan="4" valign="top" width="18.81188118811881%" headers="mcps1.2.7.1.1 "><p id="p157101856534"><a name="p157101856534"></a><a name="p157101856534"></a>Hi3516DV500/Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="18.81188118811881%" headers="mcps1.2.7.1.2 "><p id="p1218414381436"><a name="p1218414381436"></a><a name="p1218414381436"></a>Lane0</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.3 "><p id="p718423816319"><a name="p718423816319"></a><a name="p718423816319"></a>√</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.6 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row15419124211316"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p741916421236"><a name="p741916421236"></a><a name="p741916421236"></a>Lane1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p194191421038"><a name="p194191421038"></a><a name="p194191421038"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p241916421234"><a name="p241916421234"></a><a name="p241916421234"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row1641904615319"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p44191346639"><a name="p44191346639"></a><a name="p44191346639"></a>Lane2</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p104193464314"><a name="p104193464314"></a><a name="p104193464314"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row132601050335"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p172601350531"><a name="p172601350531"></a><a name="p172601350531"></a>Lane3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p626013501430"><a name="p626013501430"></a><a name="p626013501430"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p162608501937"><a name="p162608501937"></a><a name="p162608501937"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row59461158631"><td class="cellrowborder" rowspan="4" valign="top" width="18.81188118811881%" headers="mcps1.2.7.1.1 "><p id="p1244085111222"><a name="p1244085111222"></a><a name="p1244085111222"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="18.81188118811881%" headers="mcps1.2.7.1.2 "><p id="p542361462217"><a name="p542361462217"></a><a name="p542361462217"></a>Lane0</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.3 "><p id="p84231914102210"><a name="p84231914102210"></a><a name="p84231914102210"></a>√</p>
</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="15.841584158415845%" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="14.851485148514854%" headers="mcps1.2.7.1.6 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row18946358839"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p6744141142218"><a name="p6744141142218"></a><a name="p6744141142218"></a>Lane1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p9744124119226"><a name="p9744124119226"></a><a name="p9744124119226"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row129465588319"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p139271469226"><a name="p139271469226"></a><a name="p139271469226"></a>Lane2</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p1392764616222"><a name="p1392764616222"></a><a name="p1392764616222"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row139465581631"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 "><p id="p1926394419227"><a name="p1926394419227"></a><a name="p1926394419227"></a>Lane3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 "><p id="p1726334482215"><a name="p1726334482215"></a><a name="p1726334482215"></a>√</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.5 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## 功能宏配置指南<a name="ZH-CN_TOPIC_0000002158589321"></a>

MIPI\_RX提供功能宏。配置方式如下：

-   配置路径：smp/a7\_linux/source、smp/a7\_linux/source/out/include
-   配置文件：cfg.mak、autoconf.h

例如：

LVDS默认配置：

-   cfg.mak: export CONFIG\_OT\_MIPIRX\_LVDS\_SUPPORT=y
-   autoconf.h: \#define CONFIG\_OT\_MIPIRX\_LVDS\_SUPPORT 1

若想关掉LVDS功能：

-   把cfg.mak里改为\# CONFIG\_OT\_MIPIRX\_LVDS\_SUPPORT is not set\(注意前面加\#\)
-   把autoconf.h里\#define CONFIG\_OT\_MIPIRX\_LVDS\_SUPPORT 1整行删除。

-   **[CONFIG\_OT\_MIPIRX\_LVDS\_SUPPORT](#ZH-CN_TOPIC_0000002123229310)**  

### CONFIG\_OT\_MIPIRX\_LVDS\_SUPPORT<a name="ZH-CN_TOPIC_0000002123229310"></a>

【描述】

配置LVDS功能宏。

【解决方案差异】

<a name="table4073mcpsimp"></a>
<table><thead align="left"><tr id="row4078mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p4080mcpsimp"><a name="p4080mcpsimp"></a><a name="p4080mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p id="p4082mcpsimp"><a name="p4082mcpsimp"></a><a name="p4082mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4084mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p4086mcpsimp"><a name="p4086mcpsimp"></a><a name="p4086mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p4088mcpsimp"><a name="p4088mcpsimp"></a><a name="p4088mcpsimp"></a>不支持</p>
</td>
</tr>
<tr id="row690319311710"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row1136714456244"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p1244085111222"><a name="p1244085111222"></a><a name="p1244085111222"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p816464414245"><a name="p816464414245"></a><a name="p816464414245"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【注意】

确认不需要支持LVDS场景时，可将此功能宏去使能，可以带来code size优化，如果不需要优化，可忽略。

## API参考<a name="ZH-CN_TOPIC_0000001388956357"></a>

MIPI\_RX提供对接sensor时序的功能。提供ioctl接口，可用的命令如下：

-   [OT\_MIPI\_SET\_DEV\_ATTR](#ZH-CN_TOPIC_0000001338516814)：设置MIPI设备属性。
-   [OT\_MIPI\_SET\_HS\_MODE](#ZH-CN_TOPIC_0000001338516834)：设置MIPI\_RX的Lane分布。
-   [OT\_MIPI\_SET\_PHY\_CMVMODE](#ZH-CN_TOPIC_0000001389076281)：设置共模电压模式。
-   [OT\_MIPI\_RESET\_SENSOR](#ZH-CN_TOPIC_0000001389156433)：复位sensor。
-   [OT\_MIPI\_UNRESET\_SENSOR](#ZH-CN_TOPIC_0000001338996362)：撤销复位sensor。
-   [OT\_MIPI\_RESET\_MIPI](#ZH-CN_TOPIC_0000001338516826)：复位MIPI\_RX。
-   [OT\_MIPI\_UNRESET\_MIPI](#ZH-CN_TOPIC_0000001338836414)：撤销复位MIPI\_RX。
-   [OT\_MIPI\_ENABLE\_MIPI\_CLOCK](#ZH-CN_TOPIC_0000001389156409)：打开MIPI设备的时钟。
-   [OT\_MIPI\_DISABLE\_MIPI\_CLOCK](#ZH-CN_TOPIC_0000001388876765)：关闭MIPI设备的时钟。
-   [OT\_MIPI\_ENABLE\_SENSOR\_CLOCK](#ZH-CN_TOPIC_0000001338996374)：打开sensor的时钟。
-   [OT\_MIPI\_DISABLE\_SENSOR\_CLOCK](#ZH-CN_TOPIC_0000001338996358)：关闭sensor的时钟。
-   [OT\_MIPI\_SET\_EXT\_DATA\_TYPE](#ZH-CN_TOPIC_0000001338516838)：设置MIPI扩展DATA TYPE的属性。
-   [OT\_MIPI\_SET\_PHY\_SPEED\_MODE](#ZH-CN_TOPIC_0000001583871205)：设置设备PHY速率模式。

MIPI Tx提供对接显示屏、级联的功能。提供ioctl接口，可用的命令如下：

-   [OT\_MIPI\_TX\_SET\_DEV\_CFG](#ZH-CN_TOPIC_0000001389156413)：设置MIPI\_TX设备的属性。
-   [OT\_MIPI\_TX\_SET\_CMD](#ZH-CN_TOPIC_0000001338836390)：设置发送给MIPI\_TX设备的命令数据。
-   [OT\_MIPI\_TX\_GET\_CMD](#ZH-CN_TOPIC_0000001338516850)：用于从外围设备读取信息。
-   [OT\_MIPI\_TX\_ENABLE](#ZH-CN_TOPIC_0000001388876761)：使能MIPI\_TX设备。
-   [OT\_MIPI\_TX\_DISABLE](#ZH-CN_TOPIC_0000001338516842)：禁用MIPI\_TX设备。
-   [OT\_MIPI\_TX\_SET\_PN\_SWAP](#ZH-CN_TOPIC_0000001533631238)：配置MIPI\_TX配置PN互换。

-   **[OT\_MIPI\_SET\_DEV\_ATTR](#ZH-CN_TOPIC_0000001338516814)**  

-   **[OT\_MIPI\_SET\_HS\_MODE](#ZH-CN_TOPIC_0000001338516834)**  

-   **[OT\_MIPI\_SET\_PHY\_CMVMODE](#ZH-CN_TOPIC_0000001389076281)**  

-   **[OT\_MIPI\_RESET\_SENSOR](#ZH-CN_TOPIC_0000001389156433)**  

-   **[OT\_MIPI\_UNRESET\_SENSOR](#ZH-CN_TOPIC_0000001338996362)**  

-   **[OT\_MIPI\_RESET\_MIPI](#ZH-CN_TOPIC_0000001338516826)**  

-   **[OT\_MIPI\_UNRESET\_MIPI](#ZH-CN_TOPIC_0000001338836414)**  

-   **[OT\_MIPI\_ENABLE\_MIPI\_CLOCK](#ZH-CN_TOPIC_0000001389156409)**  

-   **[OT\_MIPI\_DISABLE\_MIPI\_CLOCK](#ZH-CN_TOPIC_0000001388876765)**  

-   **[OT\_MIPI\_ENABLE\_SENSOR\_CLOCK](#ZH-CN_TOPIC_0000001338996374)**  

-   **[OT\_MIPI\_DISABLE\_SENSOR\_CLOCK](#ZH-CN_TOPIC_0000001338996358)**  

-   **[OT\_MIPI\_SET\_EXT\_DATA\_TYPE](#ZH-CN_TOPIC_0000001338516838)**  

-   **[OT\_MIPI\_SET\_PHY\_SPEED\_MODE](#ZH-CN_TOPIC_0000001583871205)**  

-   **[OT\_MIPI\_TX\_SET\_DEV\_CFG](#ZH-CN_TOPIC_0000001389156413)**  

-   **[OT\_MIPI\_TX\_SET\_CMD](#ZH-CN_TOPIC_0000001338836390)**  

-   **[OT\_MIPI\_TX\_GET\_CMD](#ZH-CN_TOPIC_0000001338516850)**  

-   **[OT\_MIPI\_TX\_ENABLE](#ZH-CN_TOPIC_0000001388876761)**  

-   **[OT\_MIPI\_TX\_DISABLE](#ZH-CN_TOPIC_0000001338516842)**  

-   **[OT\_MIPI\_TX\_SET\_PN\_SWAP](#ZH-CN_TOPIC_0000001533631238)**  

### OT\_MIPI\_SET\_DEV\_ATTR<a name="ZH-CN_TOPIC_0000001338516814"></a>

【描述】

设置MIPI\_RX设备属性。

【语法】

```
int ioctl (fd, OT_MIPI_SET_DEV_ATTR, combo_dev_attr);
```

【参数】

[combo\_dev\_attr\_t](#ZH-CN_TOPIC_0000001388956373)类型的指针。

【返回值】

<a name="table2362mcpsimp"></a>
<table><thead align="left"><tr id="row2367mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p2369mcpsimp"><a name="p2369mcpsimp"></a><a name="p2369mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p2371mcpsimp"><a name="p2371mcpsimp"></a><a name="p2371mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2373mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p2375mcpsimp"><a name="p2375mcpsimp"></a><a name="p2375mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p2377mcpsimp"><a name="p2377mcpsimp"></a><a name="p2377mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row2378mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p2380mcpsimp"><a name="p2380mcpsimp"></a><a name="p2380mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p2382mcpsimp"><a name="p2382mcpsimp"></a><a name="p2382mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4214mcpsimp"></a>
<table><thead align="left"><tr id="row4219mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4221mcpsimp"><a name="p4221mcpsimp"></a><a name="p4221mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4225mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row15171819631"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row1571212541327"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p17260420112415"><a name="p17260420112415"></a><a name="p17260420112415"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p14260820182418"><a name="p14260820182418"></a><a name="p14260820182418"></a>支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

-   除了配置OT\_MIPI\_SET\_DEV\_ATTR之外，还需要配置以下接口。
-   设置模式：接口为[OT\_MIPI\_SET\_HS\_MODE](#ZH-CN_TOPIC_0000001338516834)。
-   打开MIPI时钟：接口为[OT\_MIPI\_ENABLE\_MIPI\_CLOCK](#ZH-CN_TOPIC_0000001389156409)。
-   复位MIPI：接口为[OT\_MIPI\_RESET\_MIPI](#ZH-CN_TOPIC_0000001338516826)。
-   打开sensor的时钟：接口为[OT\_MIPI\_ENABLE\_SENSOR\_CLOCK](#ZH-CN_TOPIC_0000001338996374)。
-   复位sensor：接口为[OT\_MIPI\_RESET\_SENSOR](#ZH-CN_TOPIC_0000001389156433)。
-   撤销复位MIPI：接口为[OT\_MIPI\_UNRESET\_MIPI](#ZH-CN_TOPIC_0000001338836414)。
-   撤销复位sensor：接口为[OT\_MIPI\_UNRESET\_SENSOR](#ZH-CN_TOPIC_0000001338996362)。
-   推荐的配置流程如下：
    1.  设置模式。
    2.  打开多路MIPI时钟。
    3.  复位多路sensor所对接的MIPI\_RX。
    4.  打开多路sensor所连接的时钟。
    5.  复位对接的所有sensor。
    6.  配置MIPI\_RX设备属性。
    7.  撤销复位多路sensor所对接的MIPI\_RX。
    8.  撤销复位对接的所有sensor。

-   推荐的退出流程如下：
    1.  复位多路对接的sensor。
    2.  关闭多路sensor所连接的时钟。
    3.  复位多路sensor所对接的MIPI\_RX。
    4.  清除多路sensor所对接的MIPI\_RX设备的配置。
    5.  关闭多路MIPI时钟。

-   操作SENSOR复位信号线和时钟信号线会对所连接到该信号线的所有sensor都产生效果。

【相关数据类型及接口】

-   [OT\_MIPI\_SET\_HS\_MODE](#ZH-CN_TOPIC_0000001338516834)
-   [OT\_MIPI\_RESET\_SENSOR](#ZH-CN_TOPIC_0000001389156433)
-   [OT\_MIPI\_UNRESET\_SENSOR](#ZH-CN_TOPIC_0000001338996362)
-   [OT\_MIPI\_RESET\_MIPI](#ZH-CN_TOPIC_0000001338516826)
-   [OT\_MIPI\_UNRESET\_MIPI](#ZH-CN_TOPIC_0000001338836414)

### OT\_MIPI\_SET\_HS\_MODE<a name="ZH-CN_TOPIC_0000001338516834"></a>

【描述】

设置MIPI\_RX的Lane分布模式。

【语法】

```
int ioctl(fd, OT_MIPI_SET_HS_MODE, hs_mode);
```

【参数】

[lane\_divide\_mode\_t](#ZH-CN_TOPIC_0000001388956381)类型的指针。

【返回值】

<a name="table4051mcpsimp"></a>
<table><thead align="left"><tr id="row4056mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4058mcpsimp"><a name="p4058mcpsimp"></a><a name="p4058mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4060mcpsimp"><a name="p4060mcpsimp"></a><a name="p4060mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row4062mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4064mcpsimp"><a name="p4064mcpsimp"></a><a name="p4064mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4066mcpsimp"><a name="p4066mcpsimp"></a><a name="p4066mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row4067mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4069mcpsimp"><a name="p4069mcpsimp"></a><a name="p4069mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4071mcpsimp"><a name="p4071mcpsimp"></a><a name="p4071mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4073mcpsimp"></a>
<table><thead align="left"><tr id="row4078mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p4080mcpsimp"><a name="p4080mcpsimp"></a><a name="p4080mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p id="p4082mcpsimp"><a name="p4082mcpsimp"></a><a name="p4082mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4084mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p4086mcpsimp"><a name="p4086mcpsimp"></a><a name="p4086mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p4088mcpsimp"><a name="p4088mcpsimp"></a><a name="p4088mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row690319311710"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row43711015348"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p17260420112415"><a name="p17260420112415"></a><a name="p17260420112415"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p14260820182418"><a name="p14260820182418"></a><a name="p14260820182418"></a>支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

在接多路sensor输入时，建议在初始时根据硬件连接对整个lane分布进行全局的lane分布模式的设定，在之后的多路sensor采集过程中不能再调用此接口，否则可能对其他sensor采集有影响。

### OT\_MIPI\_SET\_PHY\_CMVMODE<a name="ZH-CN_TOPIC_0000001389076281"></a>

【描述】

设置共模电压模式。

【语法】

```
int ioctl(fd, OT_MIPI_SET_PHY_CMVMODE, phy_cmv);
```

【参数】

[phy\_cmv\_t](#ZH-CN_TOPIC_0000001388876785)类型的指针。

【返回值】

<a name="table3253mcpsimp"></a>
<table><thead align="left"><tr id="row3258mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p3260mcpsimp"><a name="p3260mcpsimp"></a><a name="p3260mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p3262mcpsimp"><a name="p3262mcpsimp"></a><a name="p3262mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3264mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p3266mcpsimp"><a name="p3266mcpsimp"></a><a name="p3266mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p3268mcpsimp"><a name="p3268mcpsimp"></a><a name="p3268mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row3269mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p3271mcpsimp"><a name="p3271mcpsimp"></a><a name="p3271mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p3273mcpsimp"><a name="p3273mcpsimp"></a><a name="p3273mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table3275mcpsimp"></a>
<table><thead align="left"><tr id="row3280mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p3282mcpsimp"><a name="p3282mcpsimp"></a><a name="p3282mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p id="p3284mcpsimp"><a name="p3284mcpsimp"></a><a name="p3284mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row3285mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p3287mcpsimp"><a name="p3287mcpsimp"></a><a name="p3287mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p3289mcpsimp"><a name="p3289mcpsimp"></a><a name="p3289mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row1894885613111"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row5255153016418"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p17260420112415"><a name="p17260420112415"></a><a name="p17260420112415"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p14260820182418"><a name="p14260820182418"></a><a name="p14260820182418"></a>不需调用，内部实现为空；如果调用会打印no effect，返回成功。</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

无。

### OT\_MIPI\_RESET\_SENSOR<a name="ZH-CN_TOPIC_0000001389156433"></a>

【描述】

复位sensor。

【语法】

```
int ioctl(fd, OT_MIPI_RESET_SENSOR, sensor);
```

【参数】

[sns\_rst\_source\_t](#ZH-CN_TOPIC_0000001338516846)  SENSOR复位信号线编号。

【返回值】

<a name="table136mcpsimp"></a>
<table><thead align="left"><tr id="row141mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p143mcpsimp"><a name="p143mcpsimp"></a><a name="p143mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p145mcpsimp"><a name="p145mcpsimp"></a><a name="p145mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row147mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p149mcpsimp"><a name="p149mcpsimp"></a><a name="p149mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p151mcpsimp"><a name="p151mcpsimp"></a><a name="p151mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row152mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p154mcpsimp"><a name="p154mcpsimp"></a><a name="p154mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p156mcpsimp"><a name="p156mcpsimp"></a><a name="p156mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table158mcpsimp"></a>
<table><thead align="left"><tr id="row163mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p165mcpsimp"><a name="p165mcpsimp"></a><a name="p165mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p167mcpsimp"><a name="p167mcpsimp"></a><a name="p167mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row168mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p170mcpsimp"><a name="p170mcpsimp"></a><a name="p170mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p172mcpsimp"><a name="p172mcpsimp"></a><a name="p172mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row10281469213"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row7191268519"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p688091771710"><a name="p688091771710"></a><a name="p688091771710"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p19880171714173"><a name="p19880171714173"></a><a name="p19880171714173"></a>不需调用，内部实现为空；如果调用会打印no effect，返回成功。</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

无。

### OT\_MIPI\_UNRESET\_SENSOR<a name="ZH-CN_TOPIC_0000001338996362"></a>

【描述】

撤销复位sensor。

【语法】

```
int ioctl(fd, OT_MIPI_UNRESET_SENSOR, sensor);
```

【参数】

[sns\_rst\_source\_t](#ZH-CN_TOPIC_0000001338516846)  SENSOR复位信号线编号。

【返回值】

<a name="table271mcpsimp"></a>
<table><thead align="left"><tr id="row276mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p278mcpsimp"><a name="p278mcpsimp"></a><a name="p278mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p280mcpsimp"><a name="p280mcpsimp"></a><a name="p280mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row282mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p284mcpsimp"><a name="p284mcpsimp"></a><a name="p284mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p286mcpsimp"><a name="p286mcpsimp"></a><a name="p286mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row287mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p289mcpsimp"><a name="p289mcpsimp"></a><a name="p289mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p291mcpsimp"><a name="p291mcpsimp"></a><a name="p291mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table293mcpsimp"></a>
<table><thead align="left"><tr id="row298mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p300mcpsimp"><a name="p300mcpsimp"></a><a name="p300mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p302mcpsimp"><a name="p302mcpsimp"></a><a name="p302mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row303mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p305mcpsimp"><a name="p305mcpsimp"></a><a name="p305mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p307mcpsimp"><a name="p307mcpsimp"></a><a name="p307mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row493410148214"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row67641119951"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p416230161710"><a name="p416230161710"></a><a name="p416230161710"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p141616305179"><a name="p141616305179"></a><a name="p141616305179"></a>不需调用，内部实现为空；如果调用会打印no effect，返回成功。</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

无。

### OT\_MIPI\_RESET\_MIPI<a name="ZH-CN_TOPIC_0000001338516826"></a>

【描述】

复位MIPI\_Rx。

【语法】

```
int ioctl(fd, OT_MIPI_RESET_MIPI, mipi);
```

【参数】

[combo\_dev\_t](#ZH-CN_TOPIC_0000001338676490)设备号。

【返回值】

<a name="table4104mcpsimp"></a>
<table><thead align="left"><tr id="row4109mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4111mcpsimp"><a name="p4111mcpsimp"></a><a name="p4111mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4113mcpsimp"><a name="p4113mcpsimp"></a><a name="p4113mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row4115mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4117mcpsimp"><a name="p4117mcpsimp"></a><a name="p4117mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4119mcpsimp"><a name="p4119mcpsimp"></a><a name="p4119mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row4120mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4122mcpsimp"><a name="p4122mcpsimp"></a><a name="p4122mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4124mcpsimp"><a name="p4124mcpsimp"></a><a name="p4124mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4126mcpsimp"></a>
<table><thead align="left"><tr id="row4131mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4133mcpsimp"><a name="p4133mcpsimp"></a><a name="p4133mcpsimp"></a>解决方案类型</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4135mcpsimp"><a name="p4135mcpsimp"></a><a name="p4135mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4136mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4138mcpsimp"><a name="p4138mcpsimp"></a><a name="p4138mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4140mcpsimp"><a name="p4140mcpsimp"></a><a name="p4140mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row11261523924"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row23924332514"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p325741121719"><a name="p325741121719"></a><a name="p325741121719"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1725541111710"><a name="p1725541111710"></a><a name="p1725541111710"></a>支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

无。

### OT\_MIPI\_UNRESET\_MIPI<a name="ZH-CN_TOPIC_0000001338836414"></a>

【描述】

撤销复位MIPI\_Rx。

【语法】

```
int ioctl(fd, OT_MIPI_UNRESET_MIPI, mipi);
```

【参数】

[combo\_dev\_t](#ZH-CN_TOPIC_0000001338676490)设备号。

【返回值】

<a name="table421mcpsimp"></a>
<table><thead align="left"><tr id="row426mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p428mcpsimp"><a name="p428mcpsimp"></a><a name="p428mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p430mcpsimp"><a name="p430mcpsimp"></a><a name="p430mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row432mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p434mcpsimp"><a name="p434mcpsimp"></a><a name="p434mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p436mcpsimp"><a name="p436mcpsimp"></a><a name="p436mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row437mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p439mcpsimp"><a name="p439mcpsimp"></a><a name="p439mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p441mcpsimp"><a name="p441mcpsimp"></a><a name="p441mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table443mcpsimp"></a>
<table><thead align="left"><tr id="row448mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p450mcpsimp"><a name="p450mcpsimp"></a><a name="p450mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p452mcpsimp"><a name="p452mcpsimp"></a><a name="p452mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row453mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p455mcpsimp"><a name="p455mcpsimp"></a><a name="p455mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p457mcpsimp"><a name="p457mcpsimp"></a><a name="p457mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row696610307212"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row124710421852"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p325741121719"><a name="p325741121719"></a><a name="p325741121719"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1725541111710"><a name="p1725541111710"></a><a name="p1725541111710"></a>支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

无。

### OT\_MIPI\_ENABLE\_MIPI\_CLOCK<a name="ZH-CN_TOPIC_0000001389156409"></a>

【描述】

打开MIPI设备的时钟。

【语法】

```
int ioctl(fd, OT_MIPI_ENABLE_MIPI_CLOCK, clock);
```

【参数】

[combo\_dev\_t](#ZH-CN_TOPIC_0000001338676490)  设备号。

【返回值】

<a name="table720mcpsimp"></a>
<table><thead align="left"><tr id="row725mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p727mcpsimp"><a name="p727mcpsimp"></a><a name="p727mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p729mcpsimp"><a name="p729mcpsimp"></a><a name="p729mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row731mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p733mcpsimp"><a name="p733mcpsimp"></a><a name="p733mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p735mcpsimp"><a name="p735mcpsimp"></a><a name="p735mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row736mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p738mcpsimp"><a name="p738mcpsimp"></a><a name="p738mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p740mcpsimp"><a name="p740mcpsimp"></a><a name="p740mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table742mcpsimp"></a>
<table><thead align="left"><tr id="row747mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p749mcpsimp"><a name="p749mcpsimp"></a><a name="p749mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p751mcpsimp"><a name="p751mcpsimp"></a><a name="p751mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row752mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p754mcpsimp"><a name="p754mcpsimp"></a><a name="p754mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p756mcpsimp"><a name="p756mcpsimp"></a><a name="p756mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row23210401028"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row12715551453"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p325741121719"><a name="p325741121719"></a><a name="p325741121719"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1725541111710"><a name="p1725541111710"></a><a name="p1725541111710"></a>支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

无。

### OT\_MIPI\_DISABLE\_MIPI\_CLOCK<a name="ZH-CN_TOPIC_0000001388876765"></a>

【描述】

关闭MIPI设备的时钟。

【语法】

```
int ioctl(fd, OT_MIPI_DISABLE_MIPI_CLOCK, mipi);
```

【参数】

[combo\_dev\_t](#ZH-CN_TOPIC_0000001338676490)  设备号。

【返回值】

<a name="table835mcpsimp"></a>
<table><thead align="left"><tr id="row840mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p842mcpsimp"><a name="p842mcpsimp"></a><a name="p842mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p844mcpsimp"><a name="p844mcpsimp"></a><a name="p844mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row846mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p848mcpsimp"><a name="p848mcpsimp"></a><a name="p848mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p850mcpsimp"><a name="p850mcpsimp"></a><a name="p850mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row851mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p853mcpsimp"><a name="p853mcpsimp"></a><a name="p853mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p855mcpsimp"><a name="p855mcpsimp"></a><a name="p855mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table857mcpsimp"></a>
<table><thead align="left"><tr id="row862mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p864mcpsimp"><a name="p864mcpsimp"></a><a name="p864mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p866mcpsimp"><a name="p866mcpsimp"></a><a name="p866mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row867mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p869mcpsimp"><a name="p869mcpsimp"></a><a name="p869mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p871mcpsimp"><a name="p871mcpsimp"></a><a name="p871mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row142669481824"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row13322858615"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p325741121719"><a name="p325741121719"></a><a name="p325741121719"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1725541111710"><a name="p1725541111710"></a><a name="p1725541111710"></a>支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

无。

### OT\_MIPI\_ENABLE\_SENSOR\_CLOCK<a name="ZH-CN_TOPIC_0000001338996374"></a>

【描述】

打开sensor的时钟。

【语法】

```
int ioctl(fd, OT_MIPI_ENABLE_SENSOR_CLOCK, clock);
```

【参数】

sensor的时钟设备源编号。

【返回值】

<a name="table2114mcpsimp"></a>
<table><thead align="left"><tr id="row2119mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p2121mcpsimp"><a name="p2121mcpsimp"></a><a name="p2121mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p2123mcpsimp"><a name="p2123mcpsimp"></a><a name="p2123mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2125mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p2127mcpsimp"><a name="p2127mcpsimp"></a><a name="p2127mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p2129mcpsimp"><a name="p2129mcpsimp"></a><a name="p2129mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row2130mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p2132mcpsimp"><a name="p2132mcpsimp"></a><a name="p2132mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p2134mcpsimp"><a name="p2134mcpsimp"></a><a name="p2134mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table2136mcpsimp"></a>
<table><thead align="left"><tr id="row2141mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p2143mcpsimp"><a name="p2143mcpsimp"></a><a name="p2143mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p2145mcpsimp"><a name="p2145mcpsimp"></a><a name="p2145mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row2146mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p2148mcpsimp"><a name="p2148mcpsimp"></a><a name="p2148mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p2150mcpsimp"><a name="p2150mcpsimp"></a><a name="p2150mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row12694164832"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row1873717291667"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p325741121719"><a name="p325741121719"></a><a name="p325741121719"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1725541111710"><a name="p1725541111710"></a><a name="p1725541111710"></a>不需调用，内部实现为空；如果调用会打印no effect，返回成功。</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

无。

### OT\_MIPI\_DISABLE\_SENSOR\_CLOCK<a name="ZH-CN_TOPIC_0000001338996358"></a>

【描述】

关闭sensor的时钟。

【语法】

```
int ioctl(fd, OT_MIPI_DISABLE_SENSOR_CLOCK, sensor);
```

【参数】

sensor的时钟设备源编号。

【返回值】

<a name="table4192mcpsimp"></a>
<table><thead align="left"><tr id="row4197mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4199mcpsimp"><a name="p4199mcpsimp"></a><a name="p4199mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4201mcpsimp"><a name="p4201mcpsimp"></a><a name="p4201mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row4203mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4205mcpsimp"><a name="p4205mcpsimp"></a><a name="p4205mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4207mcpsimp"><a name="p4207mcpsimp"></a><a name="p4207mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row4208mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4210mcpsimp"><a name="p4210mcpsimp"></a><a name="p4210mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4212mcpsimp"><a name="p4212mcpsimp"></a><a name="p4212mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4214mcpsimp"></a>
<table><thead align="left"><tr id="row4219mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4221mcpsimp"><a name="p4221mcpsimp"></a><a name="p4221mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4225mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row15171819631"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row114860616712"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p12512151201917"><a name="p12512151201917"></a><a name="p12512151201917"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1751271111913"><a name="p1751271111913"></a><a name="p1751271111913"></a>不需调用，内部实现为空；如果调用会打印no effect，返回成功。</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

无。

### OT\_MIPI\_SET\_EXT\_DATA\_TYPE<a name="ZH-CN_TOPIC_0000001338516838"></a>

【描述】

设置MIPI扩展DATA TYPE的属性。

【语法】

```
int ioctl(fd, OT_MIPI_SET_EXT_DATA_TYPE, hal_type);
```

【参数】

[ext\_data\_type\_t](#ZH-CN_TOPIC_0000001338676458)类型的指针。

【返回值】

<a name="table782mcpsimp"></a>
<table><thead align="left"><tr id="row787mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p789mcpsimp"><a name="p789mcpsimp"></a><a name="p789mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p791mcpsimp"><a name="p791mcpsimp"></a><a name="p791mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row793mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p795mcpsimp"><a name="p795mcpsimp"></a><a name="p795mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p797mcpsimp"><a name="p797mcpsimp"></a><a name="p797mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row798mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p800mcpsimp"><a name="p800mcpsimp"></a><a name="p800mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p802mcpsimp"><a name="p802mcpsimp"></a><a name="p802mcpsimp"></a>失败，其值参见<a href="#ZH-CN_TOPIC_0000001796775124">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4214mcpsimp"></a>
<table><thead align="left"><tr id="row4219mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4221mcpsimp"><a name="p4221mcpsimp"></a><a name="p4221mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4225mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row15171819631"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>支持</p>
</td>
</tr>
<tr id="row12871172919712"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p1531221181912"><a name="p1531221181912"></a><a name="p1531221181912"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1751271111913"><a name="p1751271111913"></a><a name="p1751271111913"></a>不需调用，内部实现为空；如果调用会打印no effect，返回成功。</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

-   该接口主要用于接收sensor内嵌数据，请注意设备属性中的宽高需要加上内嵌数据的宽高\(有效像素宽高+内嵌数据宽高\)。
-   该接口只适用于MIPI接入；LVDS输入配置本接口可能导致异常。
-   需要先配置设备属性（详见[OT\_MIPI\_SET\_DEV\_ATTR](#ZH-CN_TOPIC_0000001338516814)）后再配置该接口。

### OT\_MIPI\_SET\_PHY\_SPEED\_MODE<a name="ZH-CN_TOPIC_0000001583871205"></a>

【描述】

设置设备PHY速率模式。

【语法】

```
int ioctl(fd, OT_MIPI_SET_PHY_SPEED_MODE, speed_mode);
```

【参数】

[phy\_speed\_t](#ZH-CN_TOPIC_0000001533919160)  类型的指针。

【返回值】

<a name="table3253mcpsimp"></a>
<table><thead align="left"><tr id="row3258mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p3260mcpsimp"><a name="p3260mcpsimp"></a><a name="p3260mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p3262mcpsimp"><a name="p3262mcpsimp"></a><a name="p3262mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3264mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p3266mcpsimp"><a name="p3266mcpsimp"></a><a name="p3266mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p3268mcpsimp"><a name="p3268mcpsimp"></a><a name="p3268mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row3269mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p3271mcpsimp"><a name="p3271mcpsimp"></a><a name="p3271mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p3273mcpsimp"><a name="p3273mcpsimp"></a><a name="p3273mcpsimp"></a>失败，并设置errno</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4214mcpsimp"></a>
<table><thead align="left"><tr id="row4219mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4221mcpsimp"><a name="p4221mcpsimp"></a><a name="p4221mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4225mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row15171819631"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>不支持</p>
</td>
</tr>
<tr id="row11539133412818"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p513616235191"><a name="p513616235191"></a><a name="p513616235191"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1313612312192"><a name="p1313612312192"></a><a name="p1313612312192"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_rx.h

【注意】

-   此接口用于单lane速率大于1.5Gbps时使用，默认小于等于1.5Gbps无需配置。
-   该接口需要在[OT\_MIPI\_SET\_DEV\_ATTR](#ZH-CN_TOPIC_0000001338516814)设置设备属性后调用。

### OT\_MIPI\_TX\_SET\_DEV\_CFG<a name="ZH-CN_TOPIC_0000001389156413"></a>

【描述】

设置MIPI\_TX设备的属性。

【语法】

```
int ioctl(fd, OT_MIPI_TX_SET_DEV_CFG, dev_cfg);
```

【参数】

MIPI Tx设备属性。

【返回值】

<a name="table681mcpsimp"></a>
<table><thead align="left"><tr id="row686mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p688mcpsimp"><a name="p688mcpsimp"></a><a name="p688mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p690mcpsimp"><a name="p690mcpsimp"></a><a name="p690mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row692mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p694mcpsimp"><a name="p694mcpsimp"></a><a name="p694mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p696mcpsimp"><a name="p696mcpsimp"></a><a name="p696mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row697mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p699mcpsimp"><a name="p699mcpsimp"></a><a name="p699mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p701mcpsimp"><a name="p701mcpsimp"></a><a name="p701mcpsimp"></a>失败，并设置errno。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4214mcpsimp"></a>
<table><thead align="left"><tr id="row4219mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4221mcpsimp"><a name="p4221mcpsimp"></a><a name="p4221mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4225mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row15171819631"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>不支持</p>
</td>
</tr>
<tr id="row15415131996"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p197361646101920"><a name="p197361646101920"></a><a name="p197361646101920"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1873634610196"><a name="p1873634610196"></a><a name="p1873634610196"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_tx.h

【注意】

-   必须在执行[OT\_MIPI\_TX\_ENABLE](#ZH-CN_TOPIC_0000001388876761)前调用此接口。
-   非连续时钟相比于连续时钟带宽要求会略高，因此Hi3519DV500上，配置非连续时钟可能达不到4K30时序。
-   执行该接口后，MIPI\_TX将默认设置为LP（Lower Power）模式，LP时钟设置为：关闭。

### OT\_MIPI\_TX\_SET\_CMD<a name="ZH-CN_TOPIC_0000001338836390"></a>

【描述】

设置发送给MIPI\_TX设备的命令数据。

【语法】

```
int ioctl(fd, OT_MIPI_TX_SET_CMD, cmd_info);
```

【参数】

发送给MIPI Tx设备的命令信息。

【返回值】

<a name="table1642mcpsimp"></a>
<table><thead align="left"><tr id="row1647mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p1649mcpsimp"><a name="p1649mcpsimp"></a><a name="p1649mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p1651mcpsimp"><a name="p1651mcpsimp"></a><a name="p1651mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1653mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p1655mcpsimp"><a name="p1655mcpsimp"></a><a name="p1655mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1657mcpsimp"><a name="p1657mcpsimp"></a><a name="p1657mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row1658mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p1660mcpsimp"><a name="p1660mcpsimp"></a><a name="p1660mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1662mcpsimp"><a name="p1662mcpsimp"></a><a name="p1662mcpsimp"></a>失败，并设置errno。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4214mcpsimp"></a>
<table><thead align="left"><tr id="row4219mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4221mcpsimp"><a name="p4221mcpsimp"></a><a name="p4221mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4225mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row15171819631"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>不支持</p>
</td>
</tr>
<tr id="row13894800105"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p14776125617194"><a name="p14776125617194"></a><a name="p14776125617194"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p677645615198"><a name="p677645615198"></a><a name="p677645615198"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_tx.h

【注意】

-   在执行[OT\_MIPI\_TX\_ENABLE](#ZH-CN_TOPIC_0000001388876761)后，调用此接口，存在概率写失败的情况。
-   必须在执行[OT\_MIPI\_TX\_SET\_DEV\_CFG](#ZH-CN_TOPIC_0000001389156413)后，即配置设备后调用此接口。
-   此接口执行成功与否依赖硬件或lane链路的连通性，连通性异常，则返回失败。

### OT\_MIPI\_TX\_GET\_CMD<a name="ZH-CN_TOPIC_0000001338516850"></a>

【描述】

用于从外围设备读取信息。

【语法】

```
int ioctl(fd, OT_MIPI_TX_GET_CMD, get_cmd_info);
```

【参数】

详见[get\_cmd\_info\_t](#ZH-CN_TOPIC_0000001389076293)结构体说明。

【返回值】

<a name="table1962mcpsimp"></a>
<table><thead align="left"><tr id="row1967mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p1969mcpsimp"><a name="p1969mcpsimp"></a><a name="p1969mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p1971mcpsimp"><a name="p1971mcpsimp"></a><a name="p1971mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1973mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p1975mcpsimp"><a name="p1975mcpsimp"></a><a name="p1975mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1977mcpsimp"><a name="p1977mcpsimp"></a><a name="p1977mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row1978mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p1980mcpsimp"><a name="p1980mcpsimp"></a><a name="p1980mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1982mcpsimp"><a name="p1982mcpsimp"></a><a name="p1982mcpsimp"></a>失败，并设置errno。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4214mcpsimp"></a>
<table><thead align="left"><tr id="row4219mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4221mcpsimp"><a name="p4221mcpsimp"></a><a name="p4221mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4225mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row15171819631"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>不支持</p>
</td>
</tr>
<tr id="row12316202981017"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p48386202015"><a name="p48386202015"></a><a name="p48386202015"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p68318615205"><a name="p68318615205"></a><a name="p68318615205"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_tx.h

【注意】

-   在执行[OT\_MIPI\_TX\_ENABLE](#ZH-CN_TOPIC_0000001388876761)后，调用此接口，存在概率读失败的情况。
-   必须在执行[OT\_MIPI\_TX\_SET\_DEV\_CFG](#ZH-CN_TOPIC_0000001389156413)后，即配置设备后调用此接口。
-   此接口执行成功与否依赖硬件或lane链路的连通性，连通性异常，则返回失败。

### OT\_MIPI\_TX\_ENABLE<a name="ZH-CN_TOPIC_0000001388876761"></a>

【描述】

使能MIPI\_TX设备。

【语法】

```
int ioctl(fd, OT_MIPI_TX_ENABLE, NULL);
```

【参数】

无。

【返回值】

<a name="table1859mcpsimp"></a>
<table><thead align="left"><tr id="row1864mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p1866mcpsimp"><a name="p1866mcpsimp"></a><a name="p1866mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p1868mcpsimp"><a name="p1868mcpsimp"></a><a name="p1868mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1870mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p1872mcpsimp"><a name="p1872mcpsimp"></a><a name="p1872mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1874mcpsimp"><a name="p1874mcpsimp"></a><a name="p1874mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row1875mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p1877mcpsimp"><a name="p1877mcpsimp"></a><a name="p1877mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1879mcpsimp"><a name="p1879mcpsimp"></a><a name="p1879mcpsimp"></a>失败，并设置errno。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4214mcpsimp"></a>
<table><thead align="left"><tr id="row4219mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4221mcpsimp"><a name="p4221mcpsimp"></a><a name="p4221mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4225mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row15171819631"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>不支持</p>
</td>
</tr>
<tr id="row56315492104"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p13785191562010"><a name="p13785191562010"></a><a name="p13785191562010"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p7785191552011"><a name="p7785191552011"></a><a name="p7785191552011"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_tx.h

【注意】

-   使能前，必须调用[OT\_MIPI\_TX\_SET\_DEV\_CFG](#ZH-CN_TOPIC_0000001389156413)对设备进行配置。
-   此接口调用后MIPI\_TX将工作于HS模式（High Speed），LP时钟设置为：打开。

### OT\_MIPI\_TX\_DISABLE<a name="ZH-CN_TOPIC_0000001338516842"></a>

【描述】

禁用MIPI\_TX设备。

【语法】

```
int ioctl(fd, OT_MIPI_TX_DISABLE, NULL);
```

【参数】

无。

【返回值】

<a name="table2176mcpsimp"></a>
<table><thead align="left"><tr id="row2181mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p2183mcpsimp"><a name="p2183mcpsimp"></a><a name="p2183mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p2185mcpsimp"><a name="p2185mcpsimp"></a><a name="p2185mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2187mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p2189mcpsimp"><a name="p2189mcpsimp"></a><a name="p2189mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p2191mcpsimp"><a name="p2191mcpsimp"></a><a name="p2191mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row2192mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p2194mcpsimp"><a name="p2194mcpsimp"></a><a name="p2194mcpsimp"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p2196mcpsimp"><a name="p2196mcpsimp"></a><a name="p2196mcpsimp"></a>失败，并设置errno。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4214mcpsimp"></a>
<table><thead align="left"><tr id="row4219mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4221mcpsimp"><a name="p4221mcpsimp"></a><a name="p4221mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4225mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row15171819631"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>不支持</p>
</td>
</tr>
<tr id="row19307616161111"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p13785191562010"><a name="p13785191562010"></a><a name="p13785191562010"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p7785191552011"><a name="p7785191552011"></a><a name="p7785191552011"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_tx.h

【注意】

-   此接口调用后MIPI\_TX将工作于LP模式（Lower Power），LP时钟设置为：关闭。
-   设备禁用后需要使用[OT\_MIPI\_TX\_SET\_DEV\_CFG](#ZH-CN_TOPIC_0000001389156413)重新设置设备属性，才可使能设备。

### OT\_MIPI\_TX\_SET\_PN\_SWAP<a name="ZH-CN_TOPIC_0000001533631238"></a>

【描述】

配置MIPI\_TX配置PN互换。

【语法】

```
int ioctl(fd, OT_MIPI_TX_SET_PN_SWAP, pn_swap);
```

【参数】

详见[combo\_dev\_pn\_swap\_t](#ZH-CN_TOPIC_0000001584239085)结构体说明。

【返回值】

<a name="table15373184516177"></a>
<table><thead align="left"><tr id="row837324531717"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4373204516170"><a name="p4373204516170"></a><a name="p4373204516170"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p133734450173"><a name="p133734450173"></a><a name="p133734450173"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3374124515177"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p537424519176"><a name="p537424519176"></a><a name="p537424519176"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p53749459175"><a name="p53749459175"></a><a name="p53749459175"></a>成功。</p>
</td>
</tr>
<tr id="row037464511176"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p17374645181720"><a name="p17374645181720"></a><a name="p17374645181720"></a>-1</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p12374845131717"><a name="p12374845131717"></a><a name="p12374845131717"></a>失败，并设置errno。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table4214mcpsimp"></a>
<table><thead align="left"><tr id="row4219mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4221mcpsimp"><a name="p4221mcpsimp"></a><a name="p4221mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>是否支持</p>
</th>
</tr>
</thead>
<tbody><tr id="row4225mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row15171819631"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p97316591290"><a name="p97316591290"></a><a name="p97316591290"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1773125914295"><a name="p1773125914295"></a><a name="p1773125914295"></a>不支持</p>
</td>
</tr>
<tr id="row09801937161118"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p13785191562010"><a name="p13785191562010"></a><a name="p13785191562010"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p7785191552011"><a name="p7785191552011"></a><a name="p7785191552011"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【需求】

头文件：ot\_mipi\_tx.h

【注意】

-   此接口在[OT\_MIPI\_TX\_SET\_DEV\_CFG](#ZH-CN_TOPIC_0000001389156413)配置之后，使用[OT\_MIPI\_TX\_ENABLE](#ZH-CN_TOPIC_0000001388876761)使能之前调用。
-   PN互换状态在MIPI\_TX去使能后PN状态恢复为默认。

## 数据类型<a name="ZH-CN_TOPIC_0000001388956365"></a>

MIPI\_RX相关数据类型定义如下：

-   [OT\_MIPI\_IOC\_MAGIC](#ZH-CN_TOPIC_0000001338516818)：MIPI\_RX ioctl命令的幻数。
-   [combo\_dev\_t](#ZH-CN_TOPIC_0000001338676490)：MIPI\_RX设备号。
-   [SNS\_MAX\_RST\_SOURCE\_NUM](#ZH-CN_TOPIC_0000001388956361)：sensor的复位信号线个数。
-   [SNS\_MAX\_CLK\_SOURCE\_NUM](#ZH-CN_TOPIC_0000001388876769)：sensor的时钟信号线个数。
-   [sns\_rst\_source\_t](#ZH-CN_TOPIC_0000001338516846)：sensor的复位信号线编号，软件上称为sensor的复位源。
-   [sns\_clk\_source\_t](#ZH-CN_TOPIC_0000001338516810)：sensor的时钟信号线编号，软件上称为sensor的时钟源。
-   [MIPI\_RX\_MAX\_DEV\_NUM](#ZH-CN_TOPIC_0000001389156437)：MIPI\_RX支持的设备数。
-   [COMBO\_MAX\_LANE\_NUM](#ZH-CN_TOPIC_0000001338996366)：设备最大支持的Lane数量。
-   [MAX\_LANE\_NUM\_PER\_LINK](#ZH-CN_TOPIC_0000001388956369)：MIPI\_RX一个link的Lane数。
-   [MIPI\_LANE\_NUM](#ZH-CN_TOPIC_0000001388956385)：MIPI\_RX的MIPI设备支持的最大Lane数。
-   [LVDS\_LANE\_NUM](#ZH-CN_TOPIC_0000001338676454)：LVDS/HiSPI接口支持的Lane数量。
-   [WDR\_VC\_NUM](#ZH-CN_TOPIC_0000001338676470)：定义最多支持的Virtual Channel数量。
-   [SYNC\_CODE\_NUM](#ZH-CN_TOPIC_0000001389076309)：定义LVDS每个Virtual Channel的同步码数量。
-   [MAX\_EXT\_DATA\_TYPE\_NUM](#ZH-CN_TOPIC_0000001338996354)：定义扩展DATA  TYPE的数量。
-   [lane\_divide\_mode\_t](#ZH-CN_TOPIC_0000001388956381)：MIPI\_RX的Lane分布。
-   [input\_mode\_t](#ZH-CN_TOPIC_0000001389076289)：MIPI\_RX输入接口类型。
-   [mipi\_data\_rate\_t](#ZH-CN_TOPIC_0000001388876773)：MIPI\_RX输入速率。
-   [img\_rect\_t](#ZH-CN_TOPIC_0000001338836410)：Mipi crop属性。
-   [data\_type\_t](#ZH-CN_TOPIC_0000001388956353)：传输的数据类型。
-   [ext\_data\_type\_t](#ZH-CN_TOPIC_0000001338676458)：MIPI 扩展DATA TYPE属性。
-   [mipi\_wdr\_mode\_t](#ZH-CN_TOPIC_0000001338996350)：MIPI WDR模式。
-   [mipi\_dev\_attr\_t](#ZH-CN_TOPIC_0000001338676474)：MIPI设备属性。
-   [lvds\_wdr\_mode\_t](#ZH-CN_TOPIC_0000001389156441)：LVDS WDR模式。
-   [lvds\_sync\_mode\_t](#ZH-CN_TOPIC_0000001389076301)：LVDS同步方式。
-   [lvds\_bit\_endian\_t](#ZH-CN_TOPIC_0000001338836398)：比特位大小端模式。
-   [lvds\_vsync\_type\_t](#ZH-CN_TOPIC_0000001388876789)：LVDS vsync类型。
-   [lvds\_vsync\_attr\_t](#ZH-CN_TOPIC_0000001338996390)：LVDS vsync参数。
-   [lvds\_fid\_type\_t](#ZH-CN_TOPIC_0000001389076277)：Frame identification ID类型。
-   [lvds\_fid\_attr\_t](#ZH-CN_TOPIC_0000001389076273)：Frame identification ID配置信息。
-   [lvds\_dev\_attr\_t](#ZH-CN_TOPIC_0000001338516822)：LVDS/SubLVDS/HiSPI设备属性。
-   [phy\_cmv\_mode\_t](#ZH-CN_TOPIC_0000001388956389)：PHY共模电压模式。
-   [phy\_cmv\_t](#ZH-CN_TOPIC_0000001388876785)：PHY共模电压配置信息。
-   [combo\_dev\_attr\_t](#ZH-CN_TOPIC_0000001388956373)：combo设备属性。
-   [OT\_MIPI\_TX\_IOC\_MAGIC](#ZH-CN_TOPIC_0000001338676486)：MIPI\_TX ioctl命令的幻数。
-   [LANE\_MAX\_NUM](#ZH-CN_TOPIC_0000001338996386)：定义MIPI\_TX支持的最大Lane数。
-   [MIPI\_TX\_SET\_DATA\_SIZE](#ZH-CN_TOPIC_0000001388876757)：定义MIPI\_TX长指令支持的最大数据长度。
-   [MIPI\_TX\_GET\_DATA\_SIZE](#ZH-CN_TOPIC_0000001338836386)：定义MIPI\_TX读指令支持的最大数据长度。
-   [ATTRIBUTE](#ZH-CN_TOPIC_0000001338996370)：定义编译时对齐字节数。
-   [out\_mode\_t](#ZH-CN_TOPIC_0000001388956377)：MIPI\_TX输出或外设操作模式。
-   [mipi\_tx\_work\_mode\_t](#ZH-CN_TOPIC_0000001338676482)：MIPI\_TX 工作模式。
-   [video\_mode\_t](#ZH-CN_TOPIC_0000001389156429)：MIPI\_TX视频模式或视频格式，或包序列格式。
-   [out\_format\_t](#ZH-CN_TOPIC_0000001338676462)：MIPI\_TX输出数据格式。
-   [sync\_info\_t](#ZH-CN_TOPIC_0000001388876793)：MIPI\_TX设备同步信息。
-   [continue\_mode\_t](#ZH-CN_TOPIC_0000001390052006)：MIPI\_TX连续时钟模式。
-   [combo\_dev\_cfg\_t](#ZH-CN_TOPIC_0000001389156405)：MIPI\_TX设备属性。
-   [cmd\_info\_t](#ZH-CN_TOPIC_0000001389156417)：发送给MIPI\_TX设备的命令信息。
-   [get\_cmd\_info\_t](#ZH-CN_TOPIC_0000001389076293)：MIPI\_TX发送给接收端设备的命令信息以及回读的数据信息。
-   [MIPI\_LANE\_NUM\_PER\_DEV](#ZH-CN_TOPIC_0000001584638785)：定义MIPI\_TX 支持的Lane长度。
-   [combo\_dev\_pn\_swap\_t](#ZH-CN_TOPIC_0000001584239085)：MIPI\_TX数据lane PN互换属性信息。
-   [phy\_speed\_mode\_t](#ZH-CN_TOPIC_0000001584519017)：PHY速率模式。
-   [phy\_speed\_t](#ZH-CN_TOPIC_0000001533919160)：PHY速率配置信息。
-   [mipirx\_phy\_speed\_mode\_t](#ZH-CN_TOPIC_0000002504044008)：PHY速率模式（仅Hi3511CV100支持）。
-   [phy\_speed\_t](#ZH-CN_TOPIC_0000002535763961)：PHY速率配置信息（仅Hi3511CV100支持）。

-   **[OT\_MIPI\_IOC\_MAGIC](#ZH-CN_TOPIC_0000001338516818)**  

-   **[combo\_dev\_t](#ZH-CN_TOPIC_0000001338676490)**  

-   **[SNS\_MAX\_RST\_SOURCE\_NUM](#ZH-CN_TOPIC_0000001388956361)**  

-   **[SNS\_MAX\_CLK\_SOURCE\_NUM](#ZH-CN_TOPIC_0000001388876769)**  

-   **[sns\_rst\_source\_t](#ZH-CN_TOPIC_0000001338516846)**  

-   **[sns\_clk\_source\_t](#ZH-CN_TOPIC_0000001338516810)**  

-   **[MIPI\_RX\_MAX\_DEV\_NUM](#ZH-CN_TOPIC_0000001389156437)**  

-   **[COMBO\_MAX\_LANE\_NUM](#ZH-CN_TOPIC_0000001338996366)**  

-   **[MAX\_LANE\_NUM\_PER\_LINK](#ZH-CN_TOPIC_0000001388956369)**  

-   **[MIPI\_LANE\_NUM](#ZH-CN_TOPIC_0000001388956385)**  

-   **[LVDS\_LANE\_NUM](#ZH-CN_TOPIC_0000001338676454)**  

-   **[WDR\_VC\_NUM](#ZH-CN_TOPIC_0000001338676470)**  

-   **[SYNC\_CODE\_NUM](#ZH-CN_TOPIC_0000001389076309)**  

-   **[MAX\_EXT\_DATA\_TYPE\_NUM](#ZH-CN_TOPIC_0000001338996354)**  

-   **[lane\_divide\_mode\_t](#ZH-CN_TOPIC_0000001388956381)**  

-   **[input\_mode\_t](#ZH-CN_TOPIC_0000001389076289)**  

-   **[mipi\_data\_rate\_t](#ZH-CN_TOPIC_0000001388876773)**  

-   **[img\_rect\_t](#ZH-CN_TOPIC_0000001338836410)**  

-   **[data\_type\_t](#ZH-CN_TOPIC_0000001388956353)**  

-   **[ext\_data\_type\_t](#ZH-CN_TOPIC_0000001338676458)**  

-   **[mipi\_wdr\_mode\_t](#ZH-CN_TOPIC_0000001338996350)**  

-   **[mipi\_dev\_attr\_t](#ZH-CN_TOPIC_0000001338676474)**  

-   **[lvds\_wdr\_mode\_t](#ZH-CN_TOPIC_0000001389156441)**  

-   **[lvds\_sync\_mode\_t](#ZH-CN_TOPIC_0000001389076301)**  

-   **[lvds\_bit\_endian\_t](#ZH-CN_TOPIC_0000001338836398)**  

-   **[lvds\_vsync\_type\_t](#ZH-CN_TOPIC_0000001388876789)**  

-   **[lvds\_vsync\_attr\_t](#ZH-CN_TOPIC_0000001338996390)**  

-   **[lvds\_fid\_type\_t](#ZH-CN_TOPIC_0000001389076277)**  

-   **[lvds\_fid\_attr\_t](#ZH-CN_TOPIC_0000001389076273)**  

-   **[lvds\_dev\_attr\_t](#ZH-CN_TOPIC_0000001338516822)**  

-   **[phy\_cmv\_mode\_t](#ZH-CN_TOPIC_0000001388956389)**  

-   **[phy\_cmv\_t](#ZH-CN_TOPIC_0000001388876785)**  

-   **[combo\_dev\_attr\_t](#ZH-CN_TOPIC_0000001388956373)**  

-   **[OT\_MIPI\_TX\_IOC\_MAGIC](#ZH-CN_TOPIC_0000001338676486)**  

-   **[LANE\_MAX\_NUM](#ZH-CN_TOPIC_0000001338996386)**  

-   **[MIPI\_TX\_SET\_DATA\_SIZE](#ZH-CN_TOPIC_0000001388876757)**  

-   **[MIPI\_TX\_GET\_DATA\_SIZE](#ZH-CN_TOPIC_0000001338836386)**  

-   **[ATTRIBUTE](#ZH-CN_TOPIC_0000001338996370)**  

-   **[out\_mode\_t](#ZH-CN_TOPIC_0000001388956377)**  

-   **[mipi\_tx\_work\_mode\_t](#ZH-CN_TOPIC_0000001338676482)**  

-   **[video\_mode\_t](#ZH-CN_TOPIC_0000001389156429)**  

-   **[out\_format\_t](#ZH-CN_TOPIC_0000001338676462)**  

-   **[sync\_info\_t](#ZH-CN_TOPIC_0000001388876793)**  

-   **[continue\_mode\_t](#ZH-CN_TOPIC_0000001390052006)**  

-   **[combo\_dev\_cfg\_t](#ZH-CN_TOPIC_0000001389156405)**  

-   **[cmd\_info\_t](#ZH-CN_TOPIC_0000001389156417)**  

-   **[get\_cmd\_info\_t](#ZH-CN_TOPIC_0000001389076293)**  

-   **[MIPI\_LANE\_NUM\_PER\_DEV](#ZH-CN_TOPIC_0000001584638785)**  

-   **[combo\_dev\_pn\_swap\_t](#ZH-CN_TOPIC_0000001584239085)**  

-   **[phy\_speed\_mode\_t](#ZH-CN_TOPIC_0000001584519017)**  

-   **[phy\_speed\_t](#ZH-CN_TOPIC_0000001533919160)**  

-   **[mipirx\_phy\_speed\_mode\_t](#ZH-CN_TOPIC_0000002504044008)**  

-   **[phy\_speed\_t](#ZH-CN_TOPIC_0000002535763961)**  

### OT\_MIPI\_IOC\_MAGIC<a name="ZH-CN_TOPIC_0000001338516818"></a>

【说明】

MIPI\_RX ioctl命令的幻数。

【定义】

```
#define OT_MIPI_IOC_MAGIC   'm'
```

【成员】

无

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

无

### combo\_dev\_t<a name="ZH-CN_TOPIC_0000001338676490"></a>

【说明】

MIPI\_RX设备号。

【定义】

```
typedef unsigned int combo_dev_t;
```

【解决方案差异】

<a name="table3436mcpsimp"></a>
<table><thead align="left"><tr id="row3441mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p3443mcpsimp"><a name="p3443mcpsimp"></a><a name="p3443mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p id="p3445mcpsimp"><a name="p3445mcpsimp"></a><a name="p3445mcpsimp"></a>MIPI设备范围</p>
</th>
</tr>
</thead>
<tbody><tr id="row3447mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p3449mcpsimp"><a name="p3449mcpsimp"></a><a name="p3449mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p3451mcpsimp"><a name="p3451mcpsimp"></a><a name="p3451mcpsimp"></a>[0, <a href="#ZH-CN_TOPIC_0000001389156437">MIPI_RX_MAX_DEV_NUM</a>)</p>
</td>
</tr>
<tr id="row1483714241243"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p20671444127"><a name="p20671444127"></a><a name="p20671444127"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p146717446219"><a name="p146717446219"></a><a name="p146717446219"></a>[0, <a href="#ZH-CN_TOPIC_0000001389156437">MIPI_RX_MAX_DEV_NUM</a>)</p>
</td>
</tr>
<tr id="row42501152192611"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p196471169291"><a name="p196471169291"></a><a name="p196471169291"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p31503612719"><a name="p31503612719"></a><a name="p31503612719"></a>[0, <a href="#ZH-CN_TOPIC_0000001389156437">MIPI_RX_MAX_DEV_NUM</a>)</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

-   [combo\_dev\_attr\_t](#ZH-CN_TOPIC_0000001388956373)
-   [OT\_MIPI\_SET\_DEV\_ATTR](#ZH-CN_TOPIC_0000001338516814)
-   [OT\_MIPI\_RESET\_MIPI](#ZH-CN_TOPIC_0000001338516826)
-   [OT\_MIPI\_UNRESET\_MIPI](#ZH-CN_TOPIC_0000001338836414)

### SNS\_MAX\_RST\_SOURCE\_NUM<a name="ZH-CN_TOPIC_0000001388956361"></a>

【说明】

sensor的复位信号线个数。

【定义】

```
#define SNS_MAX_RST_SOURCE_NUM    4
```

【解决方案差异】

<a name="table4151mcpsimp"></a>
<table><thead align="left"><tr id="row4156mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p4158mcpsimp"><a name="p4158mcpsimp"></a><a name="p4158mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p xml:lang="sv-SE" id="p4160mcpsimp"><a name="p4160mcpsimp"></a><a name="p4160mcpsimp"></a>SENSOR复位信号线数目</p>
</th>
</tr>
</thead>
<tbody><tr id="row4161mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p4163mcpsimp"><a name="p4163mcpsimp"></a><a name="p4163mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p4165mcpsimp"><a name="p4165mcpsimp"></a><a name="p4165mcpsimp"></a>4</p>
</td>
</tr>
<tr id="row9158239254"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p1015814391552"><a name="p1015814391552"></a><a name="p1015814391552"></a>Hi3516DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p12158193913514"><a name="p12158193913514"></a><a name="p12158193913514"></a>2</p>
</td>
</tr>
<tr id="row84411530352"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p99531231001"><a name="p99531231001"></a><a name="p99531231001"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p9953739019"><a name="p9953739019"></a><a name="p9953739019"></a>2</p>
</td>
</tr>
<tr id="row11661017125817"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p151284254305"><a name="p151284254305"></a><a name="p151284254305"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p512842520302"><a name="p512842520302"></a><a name="p512842520302"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

无

### SNS\_MAX\_CLK\_SOURCE\_NUM<a name="ZH-CN_TOPIC_0000001388876769"></a>

【说明】

sensor的时钟信号线个数。

【定义】

```
#define SNS_MAX_CLK_SOURCE_NUM    4
```

【解决方案差异】

<a name="table1932mcpsimp"></a>
<table><thead align="left"><tr id="row1937mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p1939mcpsimp"><a name="p1939mcpsimp"></a><a name="p1939mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p xml:lang="sv-SE" id="p1941mcpsimp"><a name="p1941mcpsimp"></a><a name="p1941mcpsimp"></a>SENSOR时钟信号线数目</p>
</th>
</tr>
</thead>
<tbody><tr id="row1942mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p1944mcpsimp"><a name="p1944mcpsimp"></a><a name="p1944mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1946mcpsimp"><a name="p1946mcpsimp"></a><a name="p1946mcpsimp"></a>4</p>
</td>
</tr>
<tr id="row108122589519"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p1081218581451"><a name="p1081218581451"></a><a name="p1081218581451"></a>Hi3516DV500</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p2081255817514"><a name="p2081255817514"></a><a name="p2081255817514"></a>2</p>
</td>
</tr>
<tr id="row1183513399512"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p99531231001"><a name="p99531231001"></a><a name="p99531231001"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p9953739019"><a name="p9953739019"></a><a name="p9953739019"></a>2</p>
</td>
</tr>
<tr id="row1985183915813"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p151284254305"><a name="p151284254305"></a><a name="p151284254305"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p112412171701"><a name="p112412171701"></a><a name="p112412171701"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无

【相关数据类型及接口】

无

### sns\_rst\_source\_t<a name="ZH-CN_TOPIC_0000001338516846"></a>

【说明】

sensor的复位信号线编号，软件上称为sensor的复位源。

【定义】

```
typedef unsigned int sns_rst_source_t;
```

【解决方案差异】

<a name="table1128mcpsimp"></a>
<table><thead align="left"><tr id="row1133mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p1135mcpsimp"><a name="p1135mcpsimp"></a><a name="p1135mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p id="p1137mcpsimp"><a name="p1137mcpsimp"></a><a name="p1137mcpsimp"></a>SENSOR复位设备范围</p>
</th>
</tr>
</thead>
<tbody><tr id="row1138mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p1140mcpsimp"><a name="p1140mcpsimp"></a><a name="p1140mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1142mcpsimp"><a name="p1142mcpsimp"></a><a name="p1142mcpsimp"></a>[0, <a href="#ZH-CN_TOPIC_0000001388956361">SNS_MAX_RST_SOURCE_NUM</a>)</p>
</td>
</tr>
<tr id="row20532701464"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p65081101442"><a name="p65081101442"></a><a name="p65081101442"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1250871019414"><a name="p1250871019414"></a><a name="p1250871019414"></a>[0, <a href="#ZH-CN_TOPIC_0000001388956361">SNS_MAX_RST_SOURCE_NUM</a>)</p>
</td>
</tr>
<tr id="row5252120175917"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p151284254305"><a name="p151284254305"></a><a name="p151284254305"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p512842520302"><a name="p512842520302"></a><a name="p512842520302"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

每条sensor复位信号线可以接两个sensor，用户需要根据板子的连线确认sensor复位信号线编号。不同的芯片的sensor复位信号线数目请参考取值范围。

【相关数据类型及接口】

无。

### sns\_clk\_source\_t<a name="ZH-CN_TOPIC_0000001338516810"></a>

【说明】

sensor的时钟信号线编号，软件上称为SENSOR的时钟源。

【定义】

```
typedef unsigned int sns_clk_source_t;
```

【解决方案差异】

<a name="table1537mcpsimp"></a>
<table><thead align="left"><tr id="row1542mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p1544mcpsimp"><a name="p1544mcpsimp"></a><a name="p1544mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p id="p1546mcpsimp"><a name="p1546mcpsimp"></a><a name="p1546mcpsimp"></a>SENSOR时钟设备范围</p>
</th>
</tr>
</thead>
<tbody><tr id="row1548mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p1550mcpsimp"><a name="p1550mcpsimp"></a><a name="p1550mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1552mcpsimp"><a name="p1552mcpsimp"></a><a name="p1552mcpsimp"></a>[0, <a href="#ZH-CN_TOPIC_0000001388876769">SNS_MAX_CLK_SOURCE_NUM</a>)</p>
</td>
</tr>
<tr id="row156931129962"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p225010280410"><a name="p225010280410"></a><a name="p225010280410"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p12501281643"><a name="p12501281643"></a><a name="p12501281643"></a>[0, <a href="#ZH-CN_TOPIC_0000001388876769">SNS_MAX_CLK_SOURCE_NUM</a>)</p>
</td>
</tr>
<tr id="row964583625911"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p151284254305"><a name="p151284254305"></a><a name="p151284254305"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p512842520302"><a name="p512842520302"></a><a name="p512842520302"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

每条sensor时钟信号线可以接两个sensor，用户需要根据板子的连线确认sensor时钟信号线编号。不同的芯片的sensor复位信号线数目请参考取值范围。

【相关数据类型及接口】

-   [OT\_MIPI\_ENABLE\_SENSOR\_CLOCK](#ZH-CN_TOPIC_0000001338996374)
-   [OT\_MIPI\_DISABLE\_SENSOR\_CLOCK](#ZH-CN_TOPIC_0000001338996358)

### MIPI\_RX\_MAX\_DEV\_NUM<a name="ZH-CN_TOPIC_0000001389156437"></a>

【说明】

MIPI\_RX支持的设备数。

【定义】

```
#define MIPI_RX_MAX_DEV_NUM        4
```

【解决方案差异】

<a name="table3818mcpsimp"></a>
<table><thead align="left"><tr id="row3823mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p3825mcpsimp"><a name="p3825mcpsimp"></a><a name="p3825mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p xml:lang="sv-SE" id="p3827mcpsimp"><a name="p3827mcpsimp"></a><a name="p3827mcpsimp"></a>MIPI_RX支持的设备数</p>
</th>
</tr>
</thead>
<tbody><tr id="row3828mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p3830mcpsimp"><a name="p3830mcpsimp"></a><a name="p3830mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p3832mcpsimp"><a name="p3832mcpsimp"></a><a name="p3832mcpsimp"></a>4</p>
</td>
</tr>
<tr id="row8566171620614"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p13566121619618"><a name="p13566121619618"></a><a name="p13566121619618"></a>Hi3516DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1356613162615"><a name="p1356613162615"></a><a name="p1356613162615"></a>2</p>
</td>
</tr>
<tr id="row18609850663"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p9941185717519"><a name="p9941185717519"></a><a name="p9941185717519"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1794120571452"><a name="p1794120571452"></a><a name="p1794120571452"></a>2</p>
</td>
</tr>
<tr id="row1283820231"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p137421825192817"><a name="p137421825192817"></a><a name="p137421825192817"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1474215258281"><a name="p1474215258281"></a><a name="p1474215258281"></a>1</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

Hi3519DV500支持多个MIPI\_RX设备同时使用。

【相关数据类型及接口】

无

### COMBO\_MAX\_LANE\_NUM<a name="ZH-CN_TOPIC_0000001338996366"></a>

【说明】

MIPI\_RX的Lane总数目。

【定义】

```
#define COMBO_MAX_LANE_NUM      8
```

【解决方案差异】

<a name="table3818mcpsimp"></a>
<table><thead align="left"><tr id="row3823mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p3825mcpsimp"><a name="p3825mcpsimp"></a><a name="p3825mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p xml:lang="sv-SE" id="p3827mcpsimp"><a name="p3827mcpsimp"></a><a name="p3827mcpsimp"></a>MIPI_RX的Lane总数目</p>
</th>
</tr>
</thead>
<tbody><tr id="row3828mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p3830mcpsimp"><a name="p3830mcpsimp"></a><a name="p3830mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p3832mcpsimp"><a name="p3832mcpsimp"></a><a name="p3832mcpsimp"></a>8</p>
</td>
</tr>
<tr id="row8566171620614"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p13566121619618"><a name="p13566121619618"></a><a name="p13566121619618"></a>Hi3516DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1356613162615"><a name="p1356613162615"></a><a name="p1356613162615"></a>4</p>
</td>
</tr>
<tr id="row74561392712"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p9941185717519"><a name="p9941185717519"></a><a name="p9941185717519"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1794120571452"><a name="p1794120571452"></a><a name="p1794120571452"></a>4</p>
</td>
</tr>
<tr id="row1565434233"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p137421825192817"><a name="p137421825192817"></a><a name="p137421825192817"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1474215258281"><a name="p1474215258281"></a><a name="p1474215258281"></a>4</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无

【相关数据类型及接口】

无

### MAX\_LANE\_NUM\_PER\_LINK<a name="ZH-CN_TOPIC_0000001388956369"></a>

【说明】

MIPI\_RX一个link的Lane数。

【定义】

```
#define MAX_LANE_NUM_PER_LINK   2
```

【解决方案差异】

无

【注意事项】

这里的link是软件概念，软件上把一个逻辑的link拆分成了2个软件的link。

【相关数据类型及接口】

无

### MIPI\_LANE\_NUM<a name="ZH-CN_TOPIC_0000001388956385"></a>

【说明】

MIPI\_RX的MIPI设备支持的最大Lane数。

【定义】

```
#define MIPI_LANE_NUM           8
```

【解决方案差异】

<a name="table3818mcpsimp"></a>
<table><thead align="left"><tr id="row3823mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p3825mcpsimp"><a name="p3825mcpsimp"></a><a name="p3825mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p xml:lang="sv-SE" id="p3827mcpsimp"><a name="p3827mcpsimp"></a><a name="p3827mcpsimp"></a>MIPI_RX的MIPI设备支持的最大Lane数</p>
</th>
</tr>
</thead>
<tbody><tr id="row3828mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p3830mcpsimp"><a name="p3830mcpsimp"></a><a name="p3830mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p3832mcpsimp"><a name="p3832mcpsimp"></a><a name="p3832mcpsimp"></a>8</p>
</td>
</tr>
<tr id="row8566171620614"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p13566121619618"><a name="p13566121619618"></a><a name="p13566121619618"></a>Hi3516DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1356613162615"><a name="p1356613162615"></a><a name="p1356613162615"></a>4</p>
</td>
</tr>
<tr id="row164748284713"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p9941185717519"><a name="p9941185717519"></a><a name="p9941185717519"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1794120571452"><a name="p1794120571452"></a><a name="p1794120571452"></a>4</p>
</td>
</tr>
<tr id="row106931891745"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p137421825192817"><a name="p137421825192817"></a><a name="p137421825192817"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1474215258281"><a name="p1474215258281"></a><a name="p1474215258281"></a>4</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无

【相关数据类型及接口】

无

### LVDS\_LANE\_NUM<a name="ZH-CN_TOPIC_0000001338676454"></a>

【说明】

MIPI\_RX的LVDS设备支持的最大Lane数。

【定义】

```
#define LVDS_LANE_NUM           8
```

【解决方案差异】

<a name="table3818mcpsimp"></a>
<table><thead align="left"><tr id="row3823mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p3825mcpsimp"><a name="p3825mcpsimp"></a><a name="p3825mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p xml:lang="sv-SE" id="p3827mcpsimp"><a name="p3827mcpsimp"></a><a name="p3827mcpsimp"></a>MIPI_RX的LVDS设备支持的最大Lane数</p>
</th>
</tr>
</thead>
<tbody><tr id="row3828mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p3830mcpsimp"><a name="p3830mcpsimp"></a><a name="p3830mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p3832mcpsimp"><a name="p3832mcpsimp"></a><a name="p3832mcpsimp"></a>8</p>
</td>
</tr>
<tr id="row8566171620614"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p13566121619618"><a name="p13566121619618"></a><a name="p13566121619618"></a>Hi3516DV500</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1356613162615"><a name="p1356613162615"></a><a name="p1356613162615"></a>4</p>
</td>
</tr>
<tr id="row1844111380716"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p9941185717519"><a name="p9941185717519"></a><a name="p9941185717519"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1794120571452"><a name="p1794120571452"></a><a name="p1794120571452"></a>4</p>
</td>
</tr>
<tr id="row798812594719"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p13920115714215"><a name="p13920115714215"></a><a name="p13920115714215"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1792085714214"><a name="p1792085714214"></a><a name="p1792085714214"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

无。

### WDR\_VC\_NUM<a name="ZH-CN_TOPIC_0000001338676470"></a>

【说明】

定义最多支持的Virtual Channel数量。

【定义】

```
#define WDR_VC_NUM          4
```

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

无。

### SYNC\_CODE\_NUM<a name="ZH-CN_TOPIC_0000001389076309"></a>

【说明】

定义LVDS每个Virtual Channel的同步码数量

【定义】

```
#define SYNC_CODE_NUM           4
```

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

无。

### MAX\_EXT\_DATA\_TYPE\_NUM<a name="ZH-CN_TOPIC_0000001338996354"></a>

【说明】

定义扩展DATA TYPE的数量。

【定义】

```
#define MAX_EXT_DATA_TYPE_NUM   3
```

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

[ext\_data\_type\_t](#ZH-CN_TOPIC_0000001338676458)

### lane\_divide\_mode\_t<a name="ZH-CN_TOPIC_0000001388956381"></a>

【说明】

MIPI\_RX的Lane分布。

【定义】

```
typedef enum {
    LANE_DIVIDE_MODE_0 = 0,  /* 8lane */
    LANE_DIVIDE_MODE_1 = 1,  /* 4lane + 4lane */
    LANE_DIVIDE_MODE_2 = 2,  /* 4lane + 2lane +2lane */
    LANE_DIVIDE_MODE_3 = 3,  /* 2lane + 2lane + 2lane + 2lane */
    LANE_DIVIDE_MODE_4 = 4,  /* 2lane + 2lane + 4lane */
    LANE_DIVIDE_MODE_BUTT
} lane_divide_mode_t;
```

【解决方案差异】

<a name="table3791mcpsimp"></a>
<table><thead align="left"><tr id="row3796mcpsimp"><th class="cellrowborder" valign="top" width="32%" id="mcps1.1.3.1.1"><p id="p3798mcpsimp"><a name="p3798mcpsimp"></a><a name="p3798mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="68%" id="mcps1.1.3.1.2"><p xml:lang="sv-SE" id="p3800mcpsimp"><a name="p3800mcpsimp"></a><a name="p3800mcpsimp"></a>MIPI_RX的Lane分布</p>
</th>
</tr>
</thead>
<tbody><tr id="row3802mcpsimp"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p3804mcpsimp"><a name="p3804mcpsimp"></a><a name="p3804mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3806mcpsimp"><a name="p3806mcpsimp"></a><a name="p3806mcpsimp"></a>[LANE_DIVIDE_MODE_0, LANE_DIVIDE_MODE_4]</p>
</td>
</tr>
<tr id="row1583012521789"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p18305525811"><a name="p18305525811"></a><a name="p18305525811"></a>Hi3516DV500</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p183014521689"><a name="p183014521689"></a><a name="p183014521689"></a>[LANE_DIVIDE_MODE_0, LANE_DIVIDE_MODE_1]</p>
</td>
</tr>
<tr id="row127391558976"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p187911816224"><a name="p187911816224"></a><a name="p187911816224"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p108791618132210"><a name="p108791618132210"></a><a name="p108791618132210"></a>[LANE_DIVIDE_MODE_0, LANE_DIVIDE_MODE_1]</p>
</td>
</tr>
<tr id="row158057231297"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p3137515162214"><a name="p3137515162214"></a><a name="p3137515162214"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p013731516229"><a name="p013731516229"></a><a name="p013731516229"></a>[LANE_DIVIDE_MODE_0, LANE_DIVIDE_MODE_0]</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

-   只有MIPI需要设置Lane的分布。

-   Hi3516DV500、Hi3516CV610和Hi3511CV100中，LANE\_DIVIDE\_MODE\_0表示4lane，LANE\_DIVIDE\_MODE\_1表示 2lane + 2lane接入。

【相关数据类型及接口】

[OT\_MIPI\_SET\_HS\_MODE](#ZH-CN_TOPIC_0000001338516834)

### input\_mode\_t<a name="ZH-CN_TOPIC_0000001389076289"></a>

【说明】

MIPI\_RX输入接口类型

【定义】

```
typedef enum {
    INPUT_MODE_MIPI = 0x0,                       /* mipi */
    INPUT_MODE_SUBLVDS = 0x1,                    /* SUB_LVDS */
    INPUT_MODE_LVDS = 0x2,                       /* LVDS */
    INPUT_MODE_HISPI = 0x3,                      /* HISPI */
    INPUT_MODE_BUTT
} input_mode_t;
```

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

无。

### mipi\_data\_rate\_t<a name="ZH-CN_TOPIC_0000001388876773"></a>

【说明】

MIPI\_RX输入速率。

【定义】

```
typedef enum 
{
    MIPI_DATA_RATE_X1 = 0,         /* output 1 pixel per clock */
    MIPI_DATA_RATE_X2 = 1,         /* output 2 pixel per clock */
    MIPI_DATA_RATE_BUTT
} mipi_data_rate_t;
```

【解决方案差异】

<a name="table1009mcpsimp"></a>
<table><thead align="left"><tr id="row1014mcpsimp"><th class="cellrowborder" valign="top" width="33%" id="mcps1.1.3.1.1"><p id="p1016mcpsimp"><a name="p1016mcpsimp"></a><a name="p1016mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="67%" id="mcps1.1.3.1.2"><p id="p1018mcpsimp"><a name="p1018mcpsimp"></a><a name="p1018mcpsimp"></a><strong id="b1248519813346"><a name="b1248519813346"></a><a name="b1248519813346"></a><span xml:lang="sv-SE" id="ph18485184348"><a name="ph18485184348"></a><a name="ph18485184348"></a>是否支持</span></strong>MIPI_DATA_RATE_X2</p>
</th>
</tr>
</thead>
<tbody><tr id="row1021mcpsimp"><td class="cellrowborder" valign="top" width="33%" headers="mcps1.1.3.1.1 "><p id="p1023mcpsimp"><a name="p1023mcpsimp"></a><a name="p1023mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="67%" headers="mcps1.1.3.1.2 "><p id="p1025mcpsimp"><a name="p1025mcpsimp"></a><a name="p1025mcpsimp"></a>不支持</p>
</td>
</tr>
<tr id="row149021938884"><td class="cellrowborder" valign="top" width="33%" headers="mcps1.1.3.1.1 "><p id="p1833713162311"><a name="p1833713162311"></a><a name="p1833713162311"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="67%" headers="mcps1.1.3.1.2 "><p id="p433121310231"><a name="p433121310231"></a><a name="p433121310231"></a>不支持</p>
</td>
</tr>
<tr id="row37821548101019"><td class="cellrowborder" valign="top" width="33%" headers="mcps1.1.3.1.1 "><p id="p5432752152214"><a name="p5432752152214"></a><a name="p5432752152214"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="67%" headers="mcps1.1.3.1.2 "><p id="p243375282214"><a name="p243375282214"></a><a name="p243375282214"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

无。

### img\_rect\_t<a name="ZH-CN_TOPIC_0000001338836410"></a>

【说明】

Mipi crop属性。

【定义】

```
typedef struct
{
    int x;
    int y;
    unsigned int width;
    unsigned int height;
} img_rect_t;
```

【成员】

<a name="table1378mcpsimp"></a>
<table><thead align="left"><tr id="row1383mcpsimp"><th class="cellrowborder" valign="top" width="25%" id="mcps1.1.3.1.1"><p id="p1385mcpsimp"><a name="p1385mcpsimp"></a><a name="p1385mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="75%" id="mcps1.1.3.1.2"><p id="p1387mcpsimp"><a name="p1387mcpsimp"></a><a name="p1387mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1389mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p1391mcpsimp"><a name="p1391mcpsimp"></a><a name="p1391mcpsimp"></a>x</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1393mcpsimp"><a name="p1393mcpsimp"></a><a name="p1393mcpsimp"></a>Crop 起始位置x。</p>
</td>
</tr>
<tr id="row1394mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p1396mcpsimp"><a name="p1396mcpsimp"></a><a name="p1396mcpsimp"></a>y</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1398mcpsimp"><a name="p1398mcpsimp"></a><a name="p1398mcpsimp"></a>Crop 起始位置y。</p>
</td>
</tr>
<tr id="row1399mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p1401mcpsimp"><a name="p1401mcpsimp"></a><a name="p1401mcpsimp"></a>width</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1403mcpsimp"><a name="p1403mcpsimp"></a><a name="p1403mcpsimp"></a>Crop 宽度，单位：像素。</p>
</td>
</tr>
<tr id="row1404mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p1406mcpsimp"><a name="p1406mcpsimp"></a><a name="p1406mcpsimp"></a>height</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1408mcpsimp"><a name="p1408mcpsimp"></a><a name="p1408mcpsimp"></a>Crop 高度，单位：像素。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

无。

### data\_type\_t<a name="ZH-CN_TOPIC_0000001388956353"></a>

【说明】

传输的数据类型。

【定义】

```
typedef enum
{
    DATA_TYPE_RAW_8BIT = 0,
    DATA_TYPE_RAW_10BIT,
    DATA_TYPE_RAW_12BIT,
    DATA_TYPE_RAW_14BIT,
    DATA_TYPE_RAW_16BIT,
    DATA_TYPE_YUV420_8BIT_NORMAL,
    DATA_TYPE_YUV420_8BIT_LEGACY,
    DATA_TYPE_YUV422_8BIT,
    DATA_TYPE_YUV422_PACKED,
    DATA_TYPE_BUTT
} data_type_t;
```

【成员】

<a name="table1434mcpsimp"></a>
<table><thead align="left"><tr id="row1439mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p1441mcpsimp"><a name="p1441mcpsimp"></a><a name="p1441mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p1443mcpsimp"><a name="p1443mcpsimp"></a><a name="p1443mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1445mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1447mcpsimp"><a name="p1447mcpsimp"></a><a name="p1447mcpsimp"></a>DATA_TYPE_RAW_8BIT</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1449mcpsimp"><a name="p1449mcpsimp"></a><a name="p1449mcpsimp"></a>8BIT的RAW数据。</p>
</td>
</tr>
<tr id="row1450mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1452mcpsimp"><a name="p1452mcpsimp"></a><a name="p1452mcpsimp"></a>DATA_TYPE_RAW_10BIT</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1454mcpsimp"><a name="p1454mcpsimp"></a><a name="p1454mcpsimp"></a>10BIT的RAW数据。</p>
</td>
</tr>
<tr id="row1455mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1457mcpsimp"><a name="p1457mcpsimp"></a><a name="p1457mcpsimp"></a>DATA_TYPE_RAW_12BIT</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1459mcpsimp"><a name="p1459mcpsimp"></a><a name="p1459mcpsimp"></a>12BIT的RAW数据。</p>
</td>
</tr>
<tr id="row1460mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1462mcpsimp"><a name="p1462mcpsimp"></a><a name="p1462mcpsimp"></a>DATA_TYPE_RAW_14BIT</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1464mcpsimp"><a name="p1464mcpsimp"></a><a name="p1464mcpsimp"></a>14BIT的RAW数据。</p>
</td>
</tr>
<tr id="row1465mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1467mcpsimp"><a name="p1467mcpsimp"></a><a name="p1467mcpsimp"></a>DATA_TYPE_RAW_16BIT</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1469mcpsimp"><a name="p1469mcpsimp"></a><a name="p1469mcpsimp"></a>16BIT的RAW数据。</p>
</td>
</tr>
<tr id="row1470mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1472mcpsimp"><a name="p1472mcpsimp"></a><a name="p1472mcpsimp"></a>DATA_TYPE_YUV420_8BIT_NORMAL</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1474mcpsimp"><a name="p1474mcpsimp"></a><a name="p1474mcpsimp"></a>8BIT的YUV420数据，NORMAL模式。</p>
</td>
</tr>
<tr id="row1475mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1477mcpsimp"><a name="p1477mcpsimp"></a><a name="p1477mcpsimp"></a>DATA_TYPE_YUV420_8BIT_LEGACY</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1479mcpsimp"><a name="p1479mcpsimp"></a><a name="p1479mcpsimp"></a>8BIT的YUV420数据，LEGACY模式。</p>
</td>
</tr>
<tr id="row1481mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1483mcpsimp"><a name="p1483mcpsimp"></a><a name="p1483mcpsimp"></a>DATA_TYPE_YUV422_8BIT</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1485mcpsimp"><a name="p1485mcpsimp"></a><a name="p1485mcpsimp"></a>8BIT的YUV422数据。</p>
</td>
</tr>
<tr id="row1486mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1488mcpsimp"><a name="p1488mcpsimp"></a><a name="p1488mcpsimp"></a>DATA_TYPE_YUV422_PACKED</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>YUV422数据在MIPI按16bit raw打包接收。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table1492mcpsimp"></a>
<table><thead align="left"><tr id="row1497mcpsimp"><th class="cellrowborder" valign="top" width="41%" id="mcps1.1.3.1.1"><p id="p1499mcpsimp"><a name="p1499mcpsimp"></a><a name="p1499mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="59%" id="mcps1.1.3.1.2"><p id="p1501mcpsimp"><a name="p1501mcpsimp"></a><a name="p1501mcpsimp"></a>支持的数据类型</p>
</th>
</tr>
</thead>
<tbody><tr id="row1503mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.1.3.1.1 "><p id="p1505mcpsimp"><a name="p1505mcpsimp"></a><a name="p1505mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.3.1.2 "><p id="p1507mcpsimp"><a name="p1507mcpsimp"></a><a name="p1507mcpsimp"></a>全部支持</p>
</td>
</tr>
<tr id="row11595018911"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.1.3.1.1 "><p id="p165571409712"><a name="p165571409712"></a><a name="p165571409712"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.3.1.2 "><p id="p1455750373"><a name="p1455750373"></a><a name="p1455750373"></a>除了DATA_TYPE_RAW_16BIT，DATA_TYPE_YUV420_8BIT_LEGACY，DATA_TYPE_YUV422_PACKED不支持，其余都支持</p>
</td>
</tr>
<tr id="row147051631111218"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.1.3.1.1 "><p id="p198101521112313"><a name="p198101521112313"></a><a name="p198101521112313"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.3.1.2 "><p id="p16810102117233"><a name="p16810102117233"></a><a name="p16810102117233"></a>仅支持DATA_TYPE_RAW_16BIT，DATA_TYPE_YUV422_8BIT</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

对于Hi3511CV100，VI的YUV420、YUV422在mipi中要配置成RAW16。

【相关数据类型及接口】

无。

### ext\_data\_type\_t<a name="ZH-CN_TOPIC_0000001338676458"></a>

【说明】

MIPI 扩展DATA TYPE属性。

【定义】

```
typedef struct {
    combo_dev_t devno;
    unsigned int num;
    unsigned int ext_data_bit_width[[MAX_EXT_DATA_TYPE_NUM](#ZH-CN_TOPIC_0000001338996354)];
    unsigned int ext_data_type[[MAX_EXT_DATA_TYPE_NUM](#ZH-CN_TOPIC_0000001338996354)];
} ext_data_type_t;
```

【成员】

<a name="table960mcpsimp"></a>
<table><thead align="left"><tr id="row965mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.3.1.1"><p id="p967mcpsimp"><a name="p967mcpsimp"></a><a name="p967mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="73%" id="mcps1.1.3.1.2"><p id="p969mcpsimp"><a name="p969mcpsimp"></a><a name="p969mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row971mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.3.1.1 "><p id="p973mcpsimp"><a name="p973mcpsimp"></a><a name="p973mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="73%" headers="mcps1.1.3.1.2 "><p id="p975mcpsimp"><a name="p975mcpsimp"></a><a name="p975mcpsimp"></a>MIPI_RX设备号</p>
</td>
</tr>
<tr id="row976mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.3.1.1 "><p id="p978mcpsimp"><a name="p978mcpsimp"></a><a name="p978mcpsimp"></a>num</p>
</td>
<td class="cellrowborder" valign="top" width="73%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p980mcpsimp"><a name="p980mcpsimp"></a><a name="p980mcpsimp"></a>支持的扩展DATA TYPE数量</p>
</td>
</tr>
<tr id="row981mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.3.1.1 "><p id="p983mcpsimp"><a name="p983mcpsimp"></a><a name="p983mcpsimp"></a>ext_data_bit_width</p>
</td>
<td class="cellrowborder" valign="top" width="73%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p985mcpsimp"><a name="p985mcpsimp"></a><a name="p985mcpsimp"></a>对应扩展DATA TYPE输入数据的位宽，可支持8bit/10bit/12bit/14bit/16bit, 当设置为0时，表示使用embedded data</p>
</td>
</tr>
<tr id="row986mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.3.1.1 "><p id="p988mcpsimp"><a name="p988mcpsimp"></a><a name="p988mcpsimp"></a>ext_data_type</p>
</td>
<td class="cellrowborder" valign="top" width="73%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p990mcpsimp"><a name="p990mcpsimp"></a><a name="p990mcpsimp"></a>对应扩展DATA TYPE的值</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无

【注意事项】

无

【相关数据类型及接口】

[OT\_MIPI\_SET\_EXT\_DATA\_TYPE](#ZH-CN_TOPIC_0000001338516838)

### mipi\_wdr\_mode\_t<a name="ZH-CN_TOPIC_0000001338996350"></a>

【说明】

MIPI WDR模式。

【定义】

```
typedef enum
{
    OT_MIPI_WDR_MODE_NONE = 0x0,
    OT_MIPI_WDR_MODE_VC   = 0x1,    /* Virtual Channel */
    OT_MIPI_WDR_MODE_DT   = 0x2,    /* Data Type */
    OT_MIPI_WDR_MODE_DOL  = 0x3,    /* DOL Mode */
    OT_MIPI_WDR_MODE_BUTT
} mipi_wdr_mode_t;
```

【成员】

<a name="table2507mcpsimp"></a>
<table><thead align="left"><tr id="row2512mcpsimp"><th class="cellrowborder" valign="top" width="40%" id="mcps1.1.3.1.1"><p id="p2514mcpsimp"><a name="p2514mcpsimp"></a><a name="p2514mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="60%" id="mcps1.1.3.1.2"><p id="p2516mcpsimp"><a name="p2516mcpsimp"></a><a name="p2516mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2518mcpsimp"><td class="cellrowborder" valign="top" width="40%" headers="mcps1.1.3.1.1 "><p id="p2520mcpsimp"><a name="p2520mcpsimp"></a><a name="p2520mcpsimp"></a>OT_MIPI_WDR_MODE_NONE</p>
</td>
<td class="cellrowborder" valign="top" width="60%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2522mcpsimp"><a name="p2522mcpsimp"></a><a name="p2522mcpsimp"></a>线性模式</p>
</td>
</tr>
<tr id="row2523mcpsimp"><td class="cellrowborder" valign="top" width="40%" headers="mcps1.1.3.1.1 "><p id="p2525mcpsimp"><a name="p2525mcpsimp"></a><a name="p2525mcpsimp"></a>OT_MIPI_WDR_MODE_VC</p>
</td>
<td class="cellrowborder" valign="top" width="60%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2527mcpsimp"><a name="p2527mcpsimp"></a><a name="p2527mcpsimp"></a>使用Packet header中的Virtual Channel区分长短曝光帧</p>
</td>
</tr>
<tr id="row2528mcpsimp"><td class="cellrowborder" valign="top" width="40%" headers="mcps1.1.3.1.1 "><p id="p2530mcpsimp"><a name="p2530mcpsimp"></a><a name="p2530mcpsimp"></a>OT_MIPI_WDR_MODE_DT</p>
</td>
<td class="cellrowborder" valign="top" width="60%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2532mcpsimp"><a name="p2532mcpsimp"></a><a name="p2532mcpsimp"></a>使用Packet header中的自定义Data type区分长短曝光帧</p>
</td>
</tr>
<tr id="row2533mcpsimp"><td class="cellrowborder" valign="top" width="40%" headers="mcps1.1.3.1.1 "><p id="p2535mcpsimp"><a name="p2535mcpsimp"></a><a name="p2535mcpsimp"></a>OT_MIPI_WDR_MODE_DOL</p>
</td>
<td class="cellrowborder" valign="top" width="60%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2537mcpsimp"><a name="p2537mcpsimp"></a><a name="p2537mcpsimp"></a>表示DOL模式WDR，使用Packet header之后的一个pixel识别长短曝光帧</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无

【注意事项】

VC模式时OT\_MIPI\_WDR\_MODE\_NONE与OT\_MIPI\_WDR\_MODE\_VC配置等效，一般线性模式下配置为OT\_MIPI\_WDR\_MODE\_NONE，VC\_WDR模式要根据sensor的情况来确定模式的配置，如果sensor数据是帧头共享的（两帧只有一个帧开始和帧结束标记），应该配置为MIPI\_WDR\_MODE\_VC，如果不是，应该配置为MIPI\_WDR\_MODE\_NONE。

【相关数据类型及接口】

无

### mipi\_dev\_attr\_t<a name="ZH-CN_TOPIC_0000001338676474"></a>

【说明】

MIPI设备属性。

【定义】

```
typedef struct
{
    data_type_t           input_data_type;
    mipi_wdr_mode_t       wdr_mode;
    short                   lane_id[MIPI_LANE_NUM];
    union
    {
    short data_type[WDR_VC_NUM];
    };
} mipi_dev_attr_t;
```

【成员】

<a name="table3994mcpsimp"></a>
<table><thead align="left"><tr id="row3999mcpsimp"><th class="cellrowborder" valign="top" width="25%" id="mcps1.1.3.1.1"><p id="p4001mcpsimp"><a name="p4001mcpsimp"></a><a name="p4001mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="75%" id="mcps1.1.3.1.2"><p id="p4003mcpsimp"><a name="p4003mcpsimp"></a><a name="p4003mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row4005mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p4007mcpsimp"><a name="p4007mcpsimp"></a><a name="p4007mcpsimp"></a>input_data_type</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p4009mcpsimp"><a name="p4009mcpsimp"></a><a name="p4009mcpsimp"></a>传输的数据类型。</p>
</td>
</tr>
<tr id="row4010mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p4012mcpsimp"><a name="p4012mcpsimp"></a><a name="p4012mcpsimp"></a>lane_id</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p4014mcpsimp"><a name="p4014mcpsimp"></a><a name="p4014mcpsimp"></a>发送端(sensor)和接收端(MIPI_RX) Lane的对应关系</p>
<p xml:lang="sv-SE" id="p4015mcpsimp"><a name="p4015mcpsimp"></a><a name="p4015mcpsimp"></a>未使用的Lane设置为-1。</p>
</td>
</tr>
<tr id="row4016mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p4018mcpsimp"><a name="p4018mcpsimp"></a><a name="p4018mcpsimp"></a>wdr_mode</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p4020mcpsimp"><a name="p4020mcpsimp"></a><a name="p4020mcpsimp"></a>MIPI WDR模式</p>
</td>
</tr>
<tr id="row4021mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p4023mcpsimp"><a name="p4023mcpsimp"></a><a name="p4023mcpsimp"></a>data_type</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p4025mcpsimp"><a name="p4025mcpsimp"></a><a name="p4025mcpsimp"></a>当wdr_mode为OT_MIPI_WDR_MODE_DT<span xml:lang="en-US" id="ph4026mcpsimp"><a name="ph4026mcpsimp"></a><a name="ph4026mcpsimp"></a>时</span>，<span xml:lang="en-US" id="ph4027mcpsimp"><a name="ph4027mcpsimp"></a><a name="ph4027mcpsimp"></a>需要设置</span>data_type，表示不同曝光长度数据对应的Data Type。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

-   [data\_type\_t](#ZH-CN_TOPIC_0000001388956353)
-   [mipi\_wdr\_mode\_t](#ZH-CN_TOPIC_0000001338996350)
-   [OT\_MIPI\_SET\_DEV\_ATTR](#ZH-CN_TOPIC_0000001338516814)

### lvds\_wdr\_mode\_t<a name="ZH-CN_TOPIC_0000001389156441"></a>

【说明】

LVDS WDR模式。

【定义】

```
typedef enum
{
    OT_WDR_MODE_NONE  = 0x0,
    OT_WDR_MODE_2F      = 0x1,
    OT_WDR_MODE_3F      = 0x2,
    OT_WDR_MODE_4F      = 0x3,
    OT_WDR_MODE_DOL_2F  = 0x4,
    OT_WDR_MODE_DOL_3F  = 0x5,
    OT_WDR_MODE_DOL_4F  = 0x6,
    OT_WDR_MODE_BUTT
} lvds_wdr_mode_t;
```

【成员】

<a name="table3522mcpsimp"></a>
<table><thead align="left"><tr id="row3527mcpsimp"><th class="cellrowborder" valign="top" width="35%" id="mcps1.1.3.1.1"><p id="p3529mcpsimp"><a name="p3529mcpsimp"></a><a name="p3529mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="65%" id="mcps1.1.3.1.2"><p id="p3531mcpsimp"><a name="p3531mcpsimp"></a><a name="p3531mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3533mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p3535mcpsimp"><a name="p3535mcpsimp"></a><a name="p3535mcpsimp"></a>OT_WDR_MODE_NONE</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3537mcpsimp"><a name="p3537mcpsimp"></a><a name="p3537mcpsimp"></a>线性模式</p>
</td>
</tr>
<tr id="row3538mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p3540mcpsimp"><a name="p3540mcpsimp"></a><a name="p3540mcpsimp"></a>OT_WDR_MODE_2F</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3542mcpsimp"><a name="p3542mcpsimp"></a><a name="p3542mcpsimp"></a>2合一WDR</p>
</td>
</tr>
<tr id="row3543mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p3545mcpsimp"><a name="p3545mcpsimp"></a><a name="p3545mcpsimp"></a>OT_WDR_MODE_3F</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3547mcpsimp"><a name="p3547mcpsimp"></a><a name="p3547mcpsimp"></a>3合一WDR</p>
</td>
</tr>
<tr id="row3548mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p3550mcpsimp"><a name="p3550mcpsimp"></a><a name="p3550mcpsimp"></a>OT_WDR_MODE_4F</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3552mcpsimp"><a name="p3552mcpsimp"></a><a name="p3552mcpsimp"></a>4合一WDR</p>
</td>
</tr>
<tr id="row3553mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p3555mcpsimp"><a name="p3555mcpsimp"></a><a name="p3555mcpsimp"></a>OT_WDR_MODE_DOL_2F</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3557mcpsimp"><a name="p3557mcpsimp"></a><a name="p3557mcpsimp"></a>DOL模式2合一WDR</p>
</td>
</tr>
<tr id="row3558mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p3560mcpsimp"><a name="p3560mcpsimp"></a><a name="p3560mcpsimp"></a>OT_WDR_MODE_DOL_3F</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3562mcpsimp"><a name="p3562mcpsimp"></a><a name="p3562mcpsimp"></a>DOL模式3合一WDR</p>
</td>
</tr>
<tr id="row3563mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p3565mcpsimp"><a name="p3565mcpsimp"></a><a name="p3565mcpsimp"></a>OT_WDR_MODE_DOL_4F</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3567mcpsimp"><a name="p3567mcpsimp"></a><a name="p3567mcpsimp"></a>DOL模式4合一WDR</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table3569mcpsimp"></a>
<table><thead align="left"><tr id="row3574mcpsimp"><th class="cellrowborder" valign="top" width="34.83%" id="mcps1.1.3.1.1"><p id="p3576mcpsimp"><a name="p3576mcpsimp"></a><a name="p3576mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="65.16999999999999%" id="mcps1.1.3.1.2"><p xml:lang="sv-SE" id="p3578mcpsimp"><a name="p3578mcpsimp"></a><a name="p3578mcpsimp"></a>WDR模式</p>
</th>
</tr>
</thead>
<tbody><tr id="row3580mcpsimp"><td class="cellrowborder" valign="top" width="34.83%" headers="mcps1.1.3.1.1 "><p id="p3582mcpsimp"><a name="p3582mcpsimp"></a><a name="p3582mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="65.16999999999999%" headers="mcps1.1.3.1.2 "><p id="p3584mcpsimp"><a name="p3584mcpsimp"></a><a name="p3584mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row208523312339"><td class="cellrowborder" valign="top" width="34.83%" headers="mcps1.1.3.1.1 "><p id="p97115328412"><a name="p97115328412"></a><a name="p97115328412"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="65.16999999999999%" headers="mcps1.1.3.1.2 "><p id="p471113211419"><a name="p471113211419"></a><a name="p471113211419"></a>仅支持线性模式、单路2合一WDR、DOL模式单路2合一WDR。</p>
</td>
</tr>
<tr id="row4167917181811"><td class="cellrowborder" valign="top" width="34.83%" headers="mcps1.1.3.1.1 "><p id="p11121193919272"><a name="p11121193919272"></a><a name="p11121193919272"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="65.16999999999999%" headers="mcps1.1.3.1.2 "><p id="p19121163913272"><a name="p19121163913272"></a><a name="p19121163913272"></a>不支持</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

-   DOL WDR模式需要配置为OT\_WDR\_MODE\_DOL\_2F/OT\_WDR\_MODE\_DOL\_3F/OT\_WDR\_MODE\_DOL\_4F。
-   Built-in WDR模式和帧合成WDR模式都需要配置为OT\_WDR\_MODE\_NONE。

【相关数据类型及接口】

无。

### lvds\_sync\_mode\_t<a name="ZH-CN_TOPIC_0000001389076301"></a>

【说明】

LVDS同步方式。

【定义】

```
typedef enum
{
    LVDS_SYNC_MODE_SOF = 0,         /* sensor SOL, EOL, SOF, EOF */
    LVDS_SYNC_MODE_SAV,             /* SAV, EAV */
    LVDS_SYNC_MODE_BUTT
} lvds_sync_mode_t;
```

**表 1**  LVDS同步方式

<a name="table3878mcpsimp"></a>
<table><thead align="left"><tr id="row3884mcpsimp"><th class="cellrowborder" valign="top" width="35%" id="mcps1.2.3.1.1"><p id="p3886mcpsimp"><a name="p3886mcpsimp"></a><a name="p3886mcpsimp"></a>sync_mode</p>
</th>
<th class="cellrowborder" valign="top" width="65%" id="mcps1.2.3.1.2"><p id="p3888mcpsimp"><a name="p3888mcpsimp"></a><a name="p3888mcpsimp"></a>同步方式</p>
</th>
</tr>
</thead>
<tbody><tr id="row3889mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.2.3.1.1 "><p id="p3891mcpsimp"><a name="p3891mcpsimp"></a><a name="p3891mcpsimp"></a>LVDS_SYNC_MODE_SOF</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.2.3.1.2 "><p id="p3893mcpsimp"><a name="p3893mcpsimp"></a><a name="p3893mcpsimp"></a>SOF、EOF、SOL、EOL</p>
<p id="p3894mcpsimp"><a name="p3894mcpsimp"></a><a name="p3894mcpsimp"></a>请参考<a href="#fig9405124663417">图1</a>。</p>
</td>
</tr>
<tr id="row3896mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.2.3.1.1 "><p id="p3898mcpsimp"><a name="p3898mcpsimp"></a><a name="p3898mcpsimp"></a>LVDS_SYNC_MODE_SAV</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.2.3.1.2 "><p id="p3900mcpsimp"><a name="p3900mcpsimp"></a><a name="p3900mcpsimp"></a>invalid SAV、invalid EAV、valid SAV、valid EAV</p>
<p id="p3901mcpsimp"><a name="p3901mcpsimp"></a><a name="p3901mcpsimp"></a>请参考<a href="#fig1737184853619">图2</a>。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

无。

### lvds\_bit\_endian\_t<a name="ZH-CN_TOPIC_0000001338836398"></a>

【说明】

比特位大小端模式

【定义】

```
typedef enum
{
    LVDS_ENDIAN_LITTLE  = 0x0,
    LVDS_ENDIAN_BIG     = 0x1,
    LVDS_ENDIAN_BUTT
} lvds_bit_endian_t;
```

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

无。

### lvds\_vsync\_type\_t<a name="ZH-CN_TOPIC_0000001388876789"></a>

【说明】

LVDS vsync类型。

【定义】

```
typedef enum
{
    LVDS_VSYNC_NORMAL   = 0x00,
    LVDS_VSYNC_SHARE     = 0x01,
    LVDS_VSYNC_HCONNECT= 0x02,
    LVDS_VSYNC_BUTT
} lvds_vsync_type_t;
```

【成员】

<a name="table1708mcpsimp"></a>
<table><thead align="left"><tr id="row1713mcpsimp"><th class="cellrowborder" valign="top" width="41%" id="mcps1.1.3.1.1"><p id="p1715mcpsimp"><a name="p1715mcpsimp"></a><a name="p1715mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="59%" id="mcps1.1.3.1.2"><p id="p1717mcpsimp"><a name="p1717mcpsimp"></a><a name="p1717mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1719mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.1.3.1.1 "><p id="p1721mcpsimp"><a name="p1721mcpsimp"></a><a name="p1721mcpsimp"></a>LVDS_VSYNC_NORMAL</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.3.1.2 "><p id="p1723mcpsimp"><a name="p1723mcpsimp"></a><a name="p1723mcpsimp"></a>长短曝光帧有独立的SOF-EOF、SOL-EOL或者invalid SAV-invalid EAV, valid SAV-valid EAV。</p>
</td>
</tr>
<tr id="row1724mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.1.3.1.1 "><p id="p1726mcpsimp"><a name="p1726mcpsimp"></a><a name="p1726mcpsimp"></a>LVDS_VSYNC_SHARE</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.3.1.2 "><p id="p1728mcpsimp"><a name="p1728mcpsimp"></a><a name="p1728mcpsimp"></a>长短曝光帧共用一对SOF-EOF标识，短曝光的起始几行用固定值填充。</p>
</td>
</tr>
<tr id="row1729mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.1.3.1.1 "><p id="LVDS_VSYNC_HCONNECT"><a name="LVDS_VSYNC_HCONNECT"></a><a name="LVDS_VSYNC_HCONNECT"></a>LVDS_VSYNC_HCONNECT</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.3.1.2 "><p id="p1732mcpsimp"><a name="p1732mcpsimp"></a><a name="p1732mcpsimp"></a>长短曝光帧共用一对<span xml:lang="sv-SE" id="ph1733mcpsimp"><a name="ph1733mcpsimp"></a><a name="ph1733mcpsimp"></a>SAV-EAV</span>标识<span xml:lang="sv-SE" id="ph1734mcpsimp"><a name="ph1734mcpsimp"></a><a name="ph1734mcpsimp"></a>，</span>长短曝光帧之间是固定周期的消隐。</p>
</td>
</tr>
</tbody>
</table>

-   LVDS\_VSYNC\_SHARE同步方式：

<a name="table1737mcpsimp"></a>
<table><tbody><tr id="row1748mcpsimp"><td class="cellrowborder" valign="top" width="11%"><p id="p1750mcpsimp"><a name="p1750mcpsimp"></a><a name="p1750mcpsimp"></a>SOF</p>
</td>
<td class="cellrowborder" rowspan="3" valign="top" width="22%"><p id="p1752mcpsimp"><a name="p1752mcpsimp"></a><a name="p1752mcpsimp"></a>Long Exposure</p>
</td>
<td class="cellrowborder" rowspan="5" valign="top" width="9%"><p id="p1754mcpsimp"><a name="p1754mcpsimp"></a><a name="p1754mcpsimp"></a>EOL</p>
</td>
<td class="cellrowborder" rowspan="5" valign="top" width="15%"><p id="p1756mcpsimp"><a name="p1756mcpsimp"></a><a name="p1756mcpsimp"></a>Horizontal Blanking</p>
</td>
<td class="cellrowborder" rowspan="5" valign="top" width="7.000000000000001%"><p id="p1758mcpsimp"><a name="p1758mcpsimp"></a><a name="p1758mcpsimp"></a>SOL</p>
</td>
<td class="cellrowborder" rowspan="2" valign="top" width="18%"><p id="p1760mcpsimp"><a name="p1760mcpsimp"></a><a name="p1760mcpsimp"></a>Padding</p>
</td>
<td class="cellrowborder" rowspan="4" valign="top" width="9%"><p id="p1762mcpsimp"><a name="p1762mcpsimp"></a><a name="p1762mcpsimp"></a>EOL</p>
</td>
<td class="cellrowborder" rowspan="5" valign="top" width="9%"><p id="p1764mcpsimp"><a name="p1764mcpsimp"></a><a name="p1764mcpsimp"></a>Horizontal Blanking</p>
</td>
</tr>
<tr id="row1765mcpsimp"><td class="cellrowborder" rowspan="4" valign="top"><p id="p1767mcpsimp"><a name="p1767mcpsimp"></a><a name="p1767mcpsimp"></a>SOL</p>
</td>
</tr>
<tr id="row1768mcpsimp"><td class="cellrowborder" rowspan="3" valign="top"><p id="p1770mcpsimp"><a name="p1770mcpsimp"></a><a name="p1770mcpsimp"></a>Short Exposure</p>
</td>
</tr>
<tr id="row1771mcpsimp"><td class="cellrowborder" rowspan="2" valign="top"><p id="p1773mcpsimp"><a name="p1773mcpsimp"></a><a name="p1773mcpsimp"></a>Padding</p>
</td>
</tr>
<tr id="row1774mcpsimp"><td class="cellrowborder" valign="top"><p id="p1776mcpsimp"><a name="p1776mcpsimp"></a><a name="p1776mcpsimp"></a>EOF</p>
</td>
</tr>
<tr id="row1777mcpsimp"><td class="cellrowborder" valign="top" width="11%"><p id="p1779mcpsimp"><a name="p1779mcpsimp"></a><a name="p1779mcpsimp"></a>SOV</p>
</td>
<td class="cellrowborder" valign="top" width="22%"><p id="p1781mcpsimp"><a name="p1781mcpsimp"></a><a name="p1781mcpsimp"></a>V.BLK</p>
</td>
<td class="cellrowborder" valign="top" width="9%"><p id="p1783mcpsimp"><a name="p1783mcpsimp"></a><a name="p1783mcpsimp"></a>EOV</p>
</td>
<td class="cellrowborder" valign="top" width="15%"><p id="p1785mcpsimp"><a name="p1785mcpsimp"></a><a name="p1785mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="7.000000000000001%"><p id="p1787mcpsimp"><a name="p1787mcpsimp"></a><a name="p1787mcpsimp"></a>SOV</p>
</td>
<td class="cellrowborder" valign="top" width="18%"><p id="p1789mcpsimp"><a name="p1789mcpsimp"></a><a name="p1789mcpsimp"></a>V.BLK</p>
</td>
<td class="cellrowborder" valign="top" width="9%"><p id="p1791mcpsimp"><a name="p1791mcpsimp"></a><a name="p1791mcpsimp"></a>EOV</p>
</td>
<td class="cellrowborder" valign="top" width="9%"><p id="p1793mcpsimp"><a name="p1793mcpsimp"></a><a name="p1793mcpsimp"></a>-</p>
</td>
</tr>
</tbody>
</table>

-   LVDS\_VSYNC\_HCONNECT同步方式：

<a name="table1796mcpsimp"></a>
<table><tbody><tr id="row1807mcpsimp"><td class="cellrowborder" rowspan="6" valign="top" width="6.93069306930693%"><p id="p1809mcpsimp"><a name="p1809mcpsimp"></a><a name="p1809mcpsimp"></a>SAV</p>
</td>
<td class="cellrowborder" rowspan="3" valign="top" width="14.851485148514849%"><p id="p1811mcpsimp"><a name="p1811mcpsimp"></a><a name="p1811mcpsimp"></a>Long Exposure</p>
<p id="p1812mcpsimp"><a name="p1812mcpsimp"></a><a name="p1812mcpsimp"></a>frame</p>
</td>
<td class="cellrowborder" rowspan="5" valign="top" width="13.86138613861386%"><p id="p1814mcpsimp"><a name="p1814mcpsimp"></a><a name="p1814mcpsimp"></a>Horizontal Blanking(fix period)</p>
</td>
<td class="cellrowborder" valign="top" width="18.81188118811881%"><p id="p1816mcpsimp"><a name="p1816mcpsimp"></a><a name="p1816mcpsimp"></a>V.BLK</p>
</td>
<td class="cellrowborder" rowspan="5" valign="top" width="13.86138613861386%"><p id="p1818mcpsimp"><a name="p1818mcpsimp"></a><a name="p1818mcpsimp"></a>Horizontal Blanking(fix period)</p>
</td>
<td class="cellrowborder" rowspan="2" valign="top" width="12.871287128712872%"><p id="p1820mcpsimp"><a name="p1820mcpsimp"></a><a name="p1820mcpsimp"></a>V.BLK</p>
</td>
<td class="cellrowborder" rowspan="6" valign="top" width="6.93069306930693%"><p id="p1822mcpsimp"><a name="p1822mcpsimp"></a><a name="p1822mcpsimp"></a>EAV</p>
</td>
<td class="cellrowborder" rowspan="5" valign="top" width="11.881188118811881%"><p id="p1824mcpsimp"><a name="p1824mcpsimp"></a><a name="p1824mcpsimp"></a>Horizontal Blanking</p>
</td>
</tr>
<tr id="row1825mcpsimp"><td class="cellrowborder" rowspan="3" valign="top"><p id="p1827mcpsimp"><a name="p1827mcpsimp"></a><a name="p1827mcpsimp"></a>Short ExposureFrame1</p>
</td>
</tr>
<tr id="row1828mcpsimp"><td class="cellrowborder" rowspan="3" valign="top"><p id="p1830mcpsimp"><a name="p1830mcpsimp"></a><a name="p1830mcpsimp"></a>Short Exposure Frame2</p>
</td>
</tr>
<tr id="row1831mcpsimp"><td class="cellrowborder" rowspan="2" valign="top"><p id="p1833mcpsimp"><a name="p1833mcpsimp"></a><a name="p1833mcpsimp"></a>V.BLK</p>
</td>
</tr>
<tr id="row1834mcpsimp"><td class="cellrowborder" valign="top"><p id="p1836mcpsimp"><a name="p1836mcpsimp"></a><a name="p1836mcpsimp"></a>V.BLK</p>
</td>
</tr>
<tr id="row1837mcpsimp"><td class="cellrowborder" colspan="5" valign="top"><p id="p1839mcpsimp"><a name="p1839mcpsimp"></a><a name="p1839mcpsimp"></a>V.BLK</p>
</td>
<td class="cellrowborder" valign="top"><p id="p1841mcpsimp"><a name="p1841mcpsimp"></a><a name="p1841mcpsimp"></a>-</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

[lvds\_vsync\_attr\_t](#ZH-CN_TOPIC_0000001338996390)

### lvds\_vsync\_attr\_t<a name="ZH-CN_TOPIC_0000001338996390"></a>

【说明】

LVDS vsync参数

【定义】

```
typedef struct
{
    lvds_vsync_type_t sync_type;
    unsigned short hblank1;
    unsigned short hblank2;
} lvds_vsync_attr_t;
```

【解决方案差异】

无。

【注意事项】

当sync\_type为LVDS\_VSYNC\_HCONNECT时，需要配置hblank1和hblank2，表示Hconnect的消隐区长度。

【相关数据类型及接口】

[lvds\_vsync\_type\_t](#ZH-CN_TOPIC_0000001388876789)

### lvds\_fid\_type\_t<a name="ZH-CN_TOPIC_0000001389076277"></a>

【说明】

Frame identification ID类型。

【定义】

```
typedef enum
{
    LVDS_FID_NONE    = 0x00,
    LVDS_FID_IN_SAV   = 0x01,    /* frame identification id in SAV 4th */
    LVDS_FID_IN_DATA  = 0x02,    /* frame identification id in first data */
    LVDS_FID_BUTT
} lvds_fid_type_t;
```

【成员】

<a name="table3921mcpsimp"></a>
<table><thead align="left"><tr id="row3926mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.3.1.1"><p id="p3928mcpsimp"><a name="p3928mcpsimp"></a><a name="p3928mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="72%" id="mcps1.1.3.1.2"><p id="p3930mcpsimp"><a name="p3930mcpsimp"></a><a name="p3930mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3932mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p3934mcpsimp"><a name="p3934mcpsimp"></a><a name="p3934mcpsimp"></a>LVDS_FID_NONE</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p3936mcpsimp"><a name="p3936mcpsimp"></a><a name="p3936mcpsimp"></a>不使用frame identification id。</p>
</td>
</tr>
<tr id="row3937mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p3939mcpsimp"><a name="p3939mcpsimp"></a><a name="p3939mcpsimp"></a>LVDS_FID_IN_SAV</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p3941mcpsimp"><a name="p3941mcpsimp"></a><a name="p3941mcpsimp"></a>FID插入在SAV第4个字段中，DOL 4个字段的同步码需要将fid_type配置为LVDS_FID_IN_SAV。</p>
</td>
</tr>
<tr id="row3942mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p3944mcpsimp"><a name="p3944mcpsimp"></a><a name="p3944mcpsimp"></a>LVDS_FID_IN_DATA</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3946mcpsimp"><a name="p3946mcpsimp"></a><a name="p3946mcpsimp"></a>FID<span xml:lang="en-US" id="ph3947mcpsimp"><a name="ph3947mcpsimp"></a><a name="ph3947mcpsimp"></a>作为</span>Frame information column<span xml:lang="en-US" id="ph3948mcpsimp"><a name="ph3948mcpsimp"></a><a name="ph3948mcpsimp"></a>插入在同步码之后的第一个像素之前</span>，DOL 5<span xml:lang="en-US" id="ph3949mcpsimp"><a name="ph3949mcpsimp"></a><a name="ph3949mcpsimp"></a>个字段的同步码需要将</span>fid_type<span xml:lang="en-US" id="ph3950mcpsimp"><a name="ph3950mcpsimp"></a><a name="ph3950mcpsimp"></a>配置为</span>LVDS_FID_IN_DATA<span xml:lang="en-US" id="ph3951mcpsimp"><a name="ph3951mcpsimp"></a><a name="ph3951mcpsimp"></a>。</span></p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

无。

### lvds\_fid\_attr\_t<a name="ZH-CN_TOPIC_0000001389076273"></a>

【说明】

Frame identification ID配置信息。

【定义】

```
typedef struct
{
    lvds_fid_type_t fid_type;
    unsigned char output_fil;
} lvds_fid_attr_t;
```

【成员】

<a name="table3746mcpsimp"></a>
<table><thead align="left"><tr id="row3751mcpsimp"><th class="cellrowborder" valign="top" width="25%" id="mcps1.1.3.1.1"><p id="p3753mcpsimp"><a name="p3753mcpsimp"></a><a name="p3753mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="75%" id="mcps1.1.3.1.2"><p id="p3755mcpsimp"><a name="p3755mcpsimp"></a><a name="p3755mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3757mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p3759mcpsimp"><a name="p3759mcpsimp"></a><a name="p3759mcpsimp"></a>fid_type</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p3761mcpsimp"><a name="p3761mcpsimp"></a><a name="p3761mcpsimp"></a>LVDS DOL模式下的Frame identification ID类型</p>
</td>
</tr>
<tr id="row3762mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p3764mcpsimp"><a name="p3764mcpsimp"></a><a name="p3764mcpsimp"></a>output_fil</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3766mcpsimp"><a name="p3766mcpsimp"></a><a name="p3766mcpsimp"></a>DOL模式中的Frame information line紧接在V-Blanking之后输出，Frame ID是Frame information line中的第一个像素值。</p>
<p xml:lang="sv-SE" id="p3767mcpsimp"><a name="p3767mcpsimp"></a><a name="p3767mcpsimp"></a>Frame information line中并不包含有效的视频数据：</p>
<a name="ul3768mcpsimp"></a><a name="ul3768mcpsimp"></a><ul id="ul3768mcpsimp"><li>如果output_fil设置为1，Frame information line会输出到后端设备。</li><li>如果output_fil设置为0，MIPI_RX将丢弃这一行数据。</li></ul>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

[lvds\_fid\_type\_t](#ZH-CN_TOPIC_0000001389076277)

### lvds\_dev\_attr\_t<a name="ZH-CN_TOPIC_0000001338516822"></a>

【说明】

LVDS/SubLVDS/HiSPI设备属性。

【定义】

```
typedef struct
{
    data_type_t         input_data_type;
    lvds_wdr_mode_t     wdr_mode;
    lvds_sync_mode_t    sync_mode;
    lvds_vsync_attr_t   vsync_attr;
    lvds_fid_attr_t     fid_attr;
    lvds_bit_endian_t   data_endian;
    lvds_bit_endian_t   sync_code_endian;
    short                lane_id[LVDS_LANE_NUM];
    unsigned short     sync_code[LVDS_LANE_NUM][WDR_VC_NUM][SYNC_CODE_NUM];
} lvds_dev_attr_t;
```

【成员】

<a name="table2022mcpsimp"></a>
<table><thead align="left"><tr id="row2027mcpsimp"><th class="cellrowborder" valign="top" width="24.98%" id="mcps1.1.3.1.1"><p id="p2029mcpsimp"><a name="p2029mcpsimp"></a><a name="p2029mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="75.02%" id="mcps1.1.3.1.2"><p id="p2031mcpsimp"><a name="p2031mcpsimp"></a><a name="p2031mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2033mcpsimp"><td class="cellrowborder" valign="top" width="24.98%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2035mcpsimp"><a name="p2035mcpsimp"></a><a name="p2035mcpsimp"></a>input_data_type</p>
</td>
<td class="cellrowborder" valign="top" width="75.02%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2037mcpsimp"><a name="p2037mcpsimp"></a><a name="p2037mcpsimp"></a>传输的数据类型。</p>
</td>
</tr>
<tr id="row2038mcpsimp"><td class="cellrowborder" valign="top" width="24.98%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2040mcpsimp"><a name="p2040mcpsimp"></a><a name="p2040mcpsimp"></a>wdr_mode</p>
</td>
<td class="cellrowborder" valign="top" width="75.02%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2042mcpsimp"><a name="p2042mcpsimp"></a><a name="p2042mcpsimp"></a>WDR模式。</p>
</td>
</tr>
<tr id="row2043mcpsimp"><td class="cellrowborder" valign="top" width="24.98%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2045mcpsimp"><a name="p2045mcpsimp"></a><a name="p2045mcpsimp"></a>sync_mode</p>
</td>
<td class="cellrowborder" valign="top" width="75.02%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2047mcpsimp"><a name="p2047mcpsimp"></a><a name="p2047mcpsimp"></a>LVDS同步模式。</p>
</td>
</tr>
<tr id="row2048mcpsimp"><td class="cellrowborder" valign="top" width="24.98%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2050mcpsimp"><a name="p2050mcpsimp"></a><a name="p2050mcpsimp"></a>vsync_attr</p>
</td>
<td class="cellrowborder" valign="top" width="75.02%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2053mcpsimp"><a name="p2053mcpsimp"></a><a name="p2053mcpsimp"></a>vsync类型，当wdr_mode为DOL模式并且sync_mode为LVDS_SYNC_MODE_SAV时，需要配置vsync的类型。</p>
</td>
</tr>
<tr id="row2054mcpsimp"><td class="cellrowborder" valign="top" width="24.98%" headers="mcps1.1.3.1.1 "><p id="p2056mcpsimp"><a name="p2056mcpsimp"></a><a name="p2056mcpsimp"></a>fid_attr</p>
</td>
<td class="cellrowborder" valign="top" width="75.02%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2058mcpsimp"><a name="p2058mcpsimp"></a><a name="p2058mcpsimp"></a>frame identification类型，当wdr_mode为DOL模式，并且sync_mode为LVDS_SYNC_MODE_SAV时，需要配置。</p>
</td>
</tr>
<tr id="row2059mcpsimp"><td class="cellrowborder" valign="top" width="24.98%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2061mcpsimp"><a name="p2061mcpsimp"></a><a name="p2061mcpsimp"></a>data_endian</p>
</td>
<td class="cellrowborder" valign="top" width="75.02%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2063mcpsimp"><a name="p2063mcpsimp"></a><a name="p2063mcpsimp"></a>数据大小端模式。</p>
</td>
</tr>
<tr id="row2064mcpsimp"><td class="cellrowborder" valign="top" width="24.98%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2066mcpsimp"><a name="p2066mcpsimp"></a><a name="p2066mcpsimp"></a>sync_code_endian</p>
</td>
<td class="cellrowborder" valign="top" width="75.02%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2068mcpsimp"><a name="p2068mcpsimp"></a><a name="p2068mcpsimp"></a>同步码大小端模式。</p>
</td>
</tr>
<tr id="row2069mcpsimp"><td class="cellrowborder" valign="top" width="24.98%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2071mcpsimp"><a name="p2071mcpsimp"></a><a name="p2071mcpsimp"></a>lane_id</p>
</td>
<td class="cellrowborder" valign="top" width="75.02%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2073mcpsimp"><a name="p2073mcpsimp"></a><a name="p2073mcpsimp"></a>发送端(sensor)和接收端(MIPI_RX) lane的对应关系</p>
<p xml:lang="sv-SE" id="p2074mcpsimp"><a name="p2074mcpsimp"></a><a name="p2074mcpsimp"></a>未使用的lane设置为-1</p>
<p xml:lang="sv-SE" id="p2075mcpsimp"><a name="p2075mcpsimp"></a><a name="p2075mcpsimp"></a>lane id的配置方式请参考“<a href="#ZH-CN_TOPIC_0000001338836394">MIPI RX Lane id如何配置</a>”。</p>
</td>
</tr>
<tr id="row2078mcpsimp"><td class="cellrowborder" valign="top" width="24.98%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2080mcpsimp"><a name="p2080mcpsimp"></a><a name="p2080mcpsimp"></a>sync_code</p>
</td>
<td class="cellrowborder" valign="top" width="75.02%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2082mcpsimp"><a name="p2082mcpsimp"></a><a name="p2082mcpsimp"></a>每个Virtual Channel有4个同步码，根据同步模式不同，分别表示SOF/EOF/ SOL/EOL的同步码或者invalid SAV/invalid EAV/ valid SAV/valid EAV的同步码。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无。

【注意事项】

使用该结构体，LVDS的LANE同步码同步到达。

【相关数据类型及接口】

-   [lvds\_wdr\_mode\_t](#ZH-CN_TOPIC_0000001389156441)
-   [lvds\_sync\_mode\_t](#ZH-CN_TOPIC_0000001389076301)
-   [data\_type\_t](#ZH-CN_TOPIC_0000001388956353)
-   [lvds\_bit\_endian\_t](#ZH-CN_TOPIC_0000001338836398)
-   [lvds\_vsync\_type\_t](#ZH-CN_TOPIC_0000001388876789)
-   [lvds\_fid\_type\_t](#ZH-CN_TOPIC_0000001389076277)
-   [OT\_MIPI\_SET\_DEV\_ATTR](#ZH-CN_TOPIC_0000001338516814)

### phy\_cmv\_mode\_t<a name="ZH-CN_TOPIC_0000001388956389"></a>

【说明】

PHY共模电压模式。

【定义】

```
typedef enum
{
    PHY_CMV_GE1200MV    = 0x00,
    PHY_CMV_LT1200MV    = 0x01,
    PHY_CMV_BUTT
} phy_cmv_mode_t;
```

【成员】

<a name="table2216mcpsimp"></a>
<table><thead align="left"><tr id="row2221mcpsimp"><th class="cellrowborder" valign="top" width="31%" id="mcps1.1.3.1.1"><p id="p2223mcpsimp"><a name="p2223mcpsimp"></a><a name="p2223mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="69%" id="mcps1.1.3.1.2"><p id="p2225mcpsimp"><a name="p2225mcpsimp"></a><a name="p2225mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2227mcpsimp"><td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.3.1.1 "><p id="p2229mcpsimp"><a name="p2229mcpsimp"></a><a name="p2229mcpsimp"></a>PHY_CMV_GE1200MV</p>
</td>
<td class="cellrowborder" valign="top" width="69%" headers="mcps1.1.3.1.2 "><p id="p2231mcpsimp"><a name="p2231mcpsimp"></a><a name="p2231mcpsimp"></a>PHY共模电压大于等于1200mv。</p>
</td>
</tr>
<tr id="row2232mcpsimp"><td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.3.1.1 "><p id="p2234mcpsimp"><a name="p2234mcpsimp"></a><a name="p2234mcpsimp"></a>PHY_CMV_LT1200MV</p>
</td>
<td class="cellrowborder" valign="top" width="69%" headers="mcps1.1.3.1.2 "><p id="p2236mcpsimp"><a name="p2236mcpsimp"></a><a name="p2236mcpsimp"></a>PHY共模电压小于1200mv。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

无。

### phy\_cmv\_t<a name="ZH-CN_TOPIC_0000001388876785"></a>

【说明】

PHY 共模电压配置信息。

【定义】

```
typedef struct
{
    combo_dev_t       devno;
    phy_cmv_mode_t    cmv_mode;
} phy_cmv_t;
```

【成员】

<a name="table2447mcpsimp"></a>
<table><thead align="left"><tr id="row2452mcpsimp"><th class="cellrowborder" valign="top" width="30%" id="mcps1.1.3.1.1"><p id="p2454mcpsimp"><a name="p2454mcpsimp"></a><a name="p2454mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="70%" id="mcps1.1.3.1.2"><p id="p2456mcpsimp"><a name="p2456mcpsimp"></a><a name="p2456mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2458mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.3.1.1 "><p id="p2460mcpsimp"><a name="p2460mcpsimp"></a><a name="p2460mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.1.3.1.2 "><p id="p2462mcpsimp"><a name="p2462mcpsimp"></a><a name="p2462mcpsimp"></a>MIPI_RX设备号。</p>
</td>
</tr>
<tr id="row2463mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.3.1.1 "><p id="p2465mcpsimp"><a name="p2465mcpsimp"></a><a name="p2465mcpsimp"></a>cmv_mode</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.1.3.1.2 "><p id="p2467mcpsimp"><a name="p2467mcpsimp"></a><a name="p2467mcpsimp"></a>PHY功能电压模式。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

无。

【注意事项】

无。

【相关数据类型及接口】

-   [phy\_cmv\_mode\_t](#ZH-CN_TOPIC_0000001388956389)
-   [OT\_MIPI\_SET\_PHY\_CMVMODE](#ZH-CN_TOPIC_0000001389076281)

### combo\_dev\_attr\_t<a name="ZH-CN_TOPIC_0000001388956373"></a>

【说明】

combo设备属性，由于MIPI\_RX能够对接CSI-2、LVDS、HiSPI等协议，所以将MIPI\_RX称为combo设备。

【定义】

```
typedef struct
{
    combo_dev_t           devno;
    input_mode_t          input_mode;
    mipi_data_rate_t      data_rate;
    img_rect_t            img_rect;
    union
    {
         mipi_dev_attr_t     mipi_attr;
         lvds_dev_attr_t     lvds_attr;

    };
} combo_dev_attr_t;
```

【成员】

<a name="table3320mcpsimp"></a>
<table><thead align="left"><tr id="row3325mcpsimp"><th class="cellrowborder" valign="top" width="25%" id="mcps1.1.3.1.1"><p id="p3327mcpsimp"><a name="p3327mcpsimp"></a><a name="p3327mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="75%" id="mcps1.1.3.1.2"><p id="p3329mcpsimp"><a name="p3329mcpsimp"></a><a name="p3329mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3331mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p3333mcpsimp"><a name="p3333mcpsimp"></a><a name="p3333mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p3335mcpsimp"><a name="p3335mcpsimp"></a><a name="p3335mcpsimp"></a>MIPI_RX设备号</p>
</td>
</tr>
<tr id="row3336mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p3338mcpsimp"><a name="p3338mcpsimp"></a><a name="p3338mcpsimp"></a>input_mode</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3340mcpsimp"><a name="p3340mcpsimp"></a><a name="p3340mcpsimp"></a>输入接口类型。</p>
</td>
</tr>
<tr id="row3341mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p3343mcpsimp"><a name="p3343mcpsimp"></a><a name="p3343mcpsimp"></a>data_rate</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3345mcpsimp"><a name="p3345mcpsimp"></a><a name="p3345mcpsimp"></a>接口传输速率。</p>
</td>
</tr>
<tr id="row3346mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p3348mcpsimp"><a name="p3348mcpsimp"></a><a name="p3348mcpsimp"></a>img_rect</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3350mcpsimp"><a name="p3350mcpsimp"></a><a name="p3350mcpsimp"></a>图像crop区域。</p>
</td>
</tr>
<tr id="row3351mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p3353mcpsimp"><a name="p3353mcpsimp"></a><a name="p3353mcpsimp"></a>mipi_attr</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3355mcpsimp"><a name="p3355mcpsimp"></a><a name="p3355mcpsimp"></a>如果input_mode配置为INPUT_MODE_MIPI，则必须配置mipi_attr。</p>
</td>
</tr>
<tr id="row3356mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p3358mcpsimp"><a name="p3358mcpsimp"></a><a name="p3358mcpsimp"></a>lvds_attr</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p3360mcpsimp"><a name="p3360mcpsimp"></a><a name="p3360mcpsimp"></a>如果input_mode配置为INPUT_MODE_SUBLVDS/INPUT_MODE_LVDS/INPUT_MODE_HISPI，则必须配置lvds_attr</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

<a name="table3362mcpsimp"></a>
<table><thead align="left"><tr id="row3367mcpsimp"><th class="cellrowborder" valign="top" width="31%" id="mcps1.1.3.1.1"><p id="p3369mcpsimp"><a name="p3369mcpsimp"></a><a name="p3369mcpsimp"></a>解决方案</p>
</th>
<th class="cellrowborder" valign="top" width="69%" id="mcps1.1.3.1.2"><p xml:lang="sv-SE" id="p3371mcpsimp"><a name="p3371mcpsimp"></a><a name="p3371mcpsimp"></a>本结构体</p>
</th>
</tr>
</thead>
<tbody><tr id="row3373mcpsimp"><td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.3.1.1 "><p id="p3375mcpsimp"><a name="p3375mcpsimp"></a><a name="p3375mcpsimp"></a>Hi3519DV500</p>
</td>
<td class="cellrowborder" valign="top" width="69%" headers="mcps1.1.3.1.2 "><p id="p3377mcpsimp"><a name="p3377mcpsimp"></a><a name="p3377mcpsimp"></a>支持</p>
</td>
</tr>
<tr id="row72064202391"><td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.3.1.1 "><p id="p1142617363819"><a name="p1142617363819"></a><a name="p1142617363819"></a>Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" width="69%" headers="mcps1.1.3.1.2 "><p id="p34261361586"><a name="p34261361586"></a><a name="p34261361586"></a>支持</p>
</td>
</tr>
<tr id="row682182211192"><td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.3.1.1 "><p id="p467373272819"><a name="p467373272819"></a><a name="p467373272819"></a>Hi3511CV100</p>
</td>
<td class="cellrowborder" valign="top" width="69%" headers="mcps1.1.3.1.2 "><p id="p167323252811"><a name="p167323252811"></a><a name="p167323252811"></a>不支持lvds_attr</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

-   img\_rect属性需要满足x,y\>=0，width、height和VI配置保持一致，以满足VI输入最小分辨率。
-   img\_rect属性配置为 width = 0 且 height = 0 时，禁用mipi crop剪裁功能。在某些输入宽高动态变化场景下需要禁用mipi crop。仅Hi3519DV500适用。
-   img\_rect属性配置本身没有2对齐的限制，但vi的输入有2对齐的限制，因此需要综合考虑。
-   img\_rect属性配置最大值在软件上没有限制，在满足phy data rate的前提下，根据前端实际输出配置即可。
-   Hi3511CV100上img\_rect属性配置的宽高需要包含随路帧信息的高度。

【相关数据类型及接口】

无。

### OT\_MIPI\_TX\_IOC\_MAGIC<a name="ZH-CN_TOPIC_0000001338676486"></a>

【说明】

MIPI Tx ioctl命令的幻数。

【定义】

```
#define OT_MIPI_TX_IOC_MAGIC   't'
```

【成员】

无

【注意事项】

无

【相关数据类型及接口】

无

### LANE\_MAX\_NUM<a name="ZH-CN_TOPIC_0000001338996386"></a>

【说明】

定义MIPI\_TX支持的最大Lane数。

【定义】

```
#define LANE_MAX_NUM           4
```

【注意事项】

无。

【相关数据类型及接口】

无。

### MIPI\_TX\_SET\_DATA\_SIZE<a name="ZH-CN_TOPIC_0000001388876757"></a>

【说明】

定义MIPI\_TX长指令支持的最大数据长度。

【定义】

```
#define MIPI_TX_SET_DATA_SIZE   800
```

【注意事项】

无。

【相关数据类型及接口】

无。

### MIPI\_TX\_GET\_DATA\_SIZE<a name="ZH-CN_TOPIC_0000001338836386"></a>

【说明】

定义MIPI\_TX读指令支持的最大数据长度。

【定义】

```
#define MIPI_TX_GET_DATA_SIZE 160
```

【注意事项】

无。

【相关数据类型及接口】

无。

### ATTRIBUTE<a name="ZH-CN_TOPIC_0000001338996370"></a>

【说明】

定义编译时对齐字节数。

【定义】

```
#define OT_ALIGN_NUM          8
#define ATTRIBUTE             __attribute__((aligned(OT_ALIGN_NUM)))
```

【注意事项】

无。

【相关数据类型及接口】

无。

### out\_mode\_t<a name="ZH-CN_TOPIC_0000001388956377"></a>

【说明】

MIPI\_TX输出或外设操作模式。

【定义】

```
typedef enum {
    OUT_MODE_CSI            = 0x0,
    OUT_MODE_DSI_VIDEO      = 0x1,
    OUT_MODE_DSI_CMD        = 0x2,
    OUT_MODE_BUTT
} out_mode_t;
```

【注意事项】

无。

【相关数据类型及接口】

无。

### mipi\_tx\_work\_mode\_t<a name="ZH-CN_TOPIC_0000001338676482"></a>

【说明】

MIPI\_TX 工作模式

【定义】

```
typedef enum {
    MIPI_TX_WORK_MODE_LP     = 0x0,
    MIPI_TX_WORK_MODE_HS     = 0x1,
    MIPI_TX_WORK_MODE_BUTT
} mipi_tx_work_mode_t;
```

【注意事项】

无。

【相关数据类型及接口】

无。

### video\_mode\_t<a name="ZH-CN_TOPIC_0000001389156429"></a>

【说明】

MIPI\_TX视频模式或视频格式，或包序列格式。

【定义】

```
typedef enum {
    BURST_MODE                      = 0x0,
    NON_BURST_MODE_SYNC_PULSES      = 0x1,
    NON_BURST_MODE_SYNC_EVENTS      = 0x2,
 
    VIDEO_DATA_MODE_BUTT
} video_mode_t;
```

【注意事项】

无。

【相关数据类型及接口】

无。

### out\_format\_t<a name="ZH-CN_TOPIC_0000001338676462"></a>

【说明】

MIPI\_TX输出数据格式。

【定义】

```
typedef enum {
    OUT_FORMAT_RGB_16BIT          = 0x0,
    OUT_FORMAT_RGB_18BIT          = 0x1,
    OUT_FORMAT_RGB_18BIT_LOOSELY  = 0x2,
    OUT_FORMAT_RGB_24BIT          = 0x3,
    OUT_FORMAT_YUV420_12BIT       = 0x4,
    OUT_FORMAT_YUV422_16BIT       = 0x5,
 
    OUT_FORMAT_YUV420_8BIT_NORMAL = 0x6,
    OUT_FORMAT_YUV420_8BIT_LEGACY = 0x7,
    OUT_FORMAT_YUV422_8BIT        = 0x8,
    OUT_FORMAT_RGB_888            = 0x9,
    OUT_FORMAT_RAW_8BIT           = 0xa,
    OUT_FORMAT_RAW_10BIT          = 0xb,
    OUT_FORMAT_RAW_12BIT          = 0xc,
    OUT_FORMAT_RAW_14BIT          = 0xd,
    OUT_FORMAT_RAW_16BIT          = 0xe,
    OUT_FORMAT_BUTT
} out_format_t;
```

【注意事项】

-   DSI模式（OUT\_MODE\_DSI\_CMD，或OUT\_MODE\_DSI\_VIDEO）支持数据格式范围：\[OUT\_FORMAT\_RGB\_16BIT, OUT\_FORMAT\_YUV422\_16BIT\]。
-   CSI模式（OUT\_MODE\_CSI）支持数据格式范围：\[OUT\_FORMAT\_YUV420\_8BIT\_NORMAL, OUT\_FORMAT\_RAW\_16BIT\]。

【相关数据类型及接口】

无。

### sync\_info\_t<a name="ZH-CN_TOPIC_0000001388876793"></a>

【说明】

MIPI\_TX设备同步信息。

【定义】

```
typedef struct {
    unsigned short  vact;
    unsigned short  vbp;
    unsigned short  vfp;

    unsigned short  hact;
    unsigned short  hbp;
    unsigned short  hfp;

    unsigned short  hpw;
    unsigned short  vpw;
} sync_info_t;
```

【成员】

<a name="table2260mcpsimp"></a>
<table><thead align="left"><tr id="row2265mcpsimp"><th class="cellrowborder" valign="top" width="28.999999999999996%" id="mcps1.1.3.1.1"><p id="p2267mcpsimp"><a name="p2267mcpsimp"></a><a name="p2267mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="71%" id="mcps1.1.3.1.2"><p id="p2269mcpsimp"><a name="p2269mcpsimp"></a><a name="p2269mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2271mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2273mcpsimp"><a name="p2273mcpsimp"></a><a name="p2273mcpsimp"></a>vact</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.1.3.1.2 "><p id="p134112616217"><a name="p134112616217"></a><a name="p134112616217"></a>垂直有效区行数，取值范围：[100, 4096]</p>
</td>
</tr>
<tr id="row2276mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2278mcpsimp"><a name="p2278mcpsimp"></a><a name="p2278mcpsimp"></a>vbp</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.1.3.1.2 "><p id="p89999451033"><a name="p89999451033"></a><a name="p89999451033"></a>垂直后消隐区行数，取值范围：[1, 256]</p>
</td>
</tr>
<tr id="row2283mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2285mcpsimp"><a name="p2285mcpsimp"></a><a name="p2285mcpsimp"></a>vfp</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.1.3.1.2 "><p id="p2287mcpsimp"><a name="p2287mcpsimp"></a><a name="p2287mcpsimp"></a>垂直前消隐区行数，取值范围：[1, 256]</p>
</td>
</tr>
<tr id="row2290mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2292mcpsimp"><a name="p2292mcpsimp"></a><a name="p2292mcpsimp"></a>hact</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.1.3.1.2 "><p id="p2294mcpsimp"><a name="p2294mcpsimp"></a><a name="p2294mcpsimp"></a>水平有效区像素个数，取值范围：[1, 4096]</p>
</td>
</tr>
<tr id="row2297mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2299mcpsimp"><a name="p2299mcpsimp"></a><a name="p2299mcpsimp"></a>hbp</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.1.3.1.2 "><p id="p2301mcpsimp"><a name="p2301mcpsimp"></a><a name="p2301mcpsimp"></a>水平后消隐区像素个数，取值范围：[1, 65535]</p>
</td>
</tr>
<tr id="row2304mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2306mcpsimp"><a name="p2306mcpsimp"></a><a name="p2306mcpsimp"></a>hfp</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.1.3.1.2 "><p id="p8268343736"><a name="p8268343736"></a><a name="p8268343736"></a>水平前消隐区像素个数，取值范围：[1, 65535]</p>
</td>
</tr>
<tr id="row2311mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2313mcpsimp"><a name="p2313mcpsimp"></a><a name="p2313mcpsimp"></a>hpw</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.1.3.1.2 "><p id="p1128494417210"><a name="p1128494417210"></a><a name="p1128494417210"></a>水平同步脉冲区像素个数，取值范围：[1, 65535]</p>
</td>
</tr>
<tr id="row2318mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2320mcpsimp"><a name="p2320mcpsimp"></a><a name="p2320mcpsimp"></a>vpw</p>
</td>
<td class="cellrowborder" valign="top" width="71%" headers="mcps1.1.3.1.2 "><p id="p2322mcpsimp"><a name="p2322mcpsimp"></a><a name="p2322mcpsimp"></a>垂直同步脉冲区行数，取值范围：[1, 256]</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

无。

### continue\_mode\_t<a name="ZH-CN_TOPIC_0000001390052006"></a>

【说明】

MIPI\_TX连续时钟模式。

【定义】

```
typedef enum {
    MIPI_TX_CLK_LANE_CONTINUE     = 0x0,
    MIPI_TX_CLK_LANE_NON_CONTINUE = 0x1,
    MIPI_TX_CLK_LANE_BUTT
} continue_mode_t;
```

【成员】

<a name="table2260mcpsimp"></a>
<table><thead align="left"><tr id="row2265mcpsimp"><th class="cellrowborder" valign="top" width="28.98%" id="mcps1.1.3.1.1"><p id="p2267mcpsimp"><a name="p2267mcpsimp"></a><a name="p2267mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="71.02000000000001%" id="mcps1.1.3.1.2"><p id="p2269mcpsimp"><a name="p2269mcpsimp"></a><a name="p2269mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2271mcpsimp"><td class="cellrowborder" valign="top" width="28.98%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2273mcpsimp"><a name="p2273mcpsimp"></a><a name="p2273mcpsimp"></a>MIPI_TX_CLK_LANE_CONTINUE</p>
</td>
<td class="cellrowborder" valign="top" width="71.02000000000001%" headers="mcps1.1.3.1.2 "><p id="p134112616217"><a name="p134112616217"></a><a name="p134112616217"></a>MIPI_TX clk lane的连续模式，在消隐区不进行LP和HS模式间的切换。</p>
</td>
</tr>
<tr id="row2276mcpsimp"><td class="cellrowborder" valign="top" width="28.98%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p2278mcpsimp"><a name="p2278mcpsimp"></a><a name="p2278mcpsimp"></a>MIPI_TX_CLK_LANE_NON_CONTINUE</p>
</td>
<td class="cellrowborder" valign="top" width="71.02000000000001%" headers="mcps1.1.3.1.2 "><p id="p2280mcpsimp"><a name="p2280mcpsimp"></a><a name="p2280mcpsimp"></a>MIPI_TX clk lane的非连续模式，在消隐区进行LP和HS模式间的切换。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

[OT\_MIPI\_TX\_SET\_DEV\_CFG](#ZH-CN_TOPIC_0000001389156413)

### combo\_dev\_cfg\_t<a name="ZH-CN_TOPIC_0000001389156405"></a>

【说明】

MIPI\_TX设备属性。

【定义】

```
typedef struct {
    unsigned int        devno;                   /* device number */
    short               lane_id[LANE_MAX_NUM];   /* lane_id: -1 - disable */
    out_mode_t          out_mode;                /* output mode: CSI/DSI_VIDEO/DSI_CMD */
    video_mode_t        video_mode;
    out_format_t        out_format;
    sync_info_t         sync_info;
    unsigned int        phy_data_rate;           /* Mbps */
    unsigned int        pixel_clk;               /* KHz */
    continue_mode_t     clklane_continue_mode;
} combo_dev_cfg_t;
```

【成员】

<a name="table333mcpsimp"></a>
<table><thead align="left"><tr id="row338mcpsimp"><th class="cellrowborder" valign="top" width="25%" id="mcps1.1.3.1.1"><p id="p340mcpsimp"><a name="p340mcpsimp"></a><a name="p340mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="75%" id="mcps1.1.3.1.2"><p id="p342mcpsimp"><a name="p342mcpsimp"></a><a name="p342mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row344mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p346mcpsimp"><a name="p346mcpsimp"></a><a name="p346mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p348mcpsimp"><a name="p348mcpsimp"></a><a name="p348mcpsimp"></a>MIPI_TX设备号，仅支持设备0。</p>
</td>
</tr>
<tr id="row349mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p351mcpsimp"><a name="p351mcpsimp"></a><a name="p351mcpsimp"></a>lane_id</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p353mcpsimp"><a name="p353mcpsimp"></a><a name="p353mcpsimp"></a>lane个数和模式配置，取决于lane_id中非-1值的个数，仅四种模式可选，且lane个数、lane号码、lane顺序可调整：</p>
<p xml:lang="sv-SE" id="p354mcpsimp"><a name="p354mcpsimp"></a><a name="p354mcpsimp"></a>配置方法参考本章<a href="#ZH-CN_TOPIC_0000001389156421">MIPI TX Lane id如何配置</a>小节。</p>
<p xml:lang="sv-SE" id="p358mcpsimp"><a name="p358mcpsimp"></a><a name="p358mcpsimp"></a>1 lane模式：lane0</p>
<p xml:lang="sv-SE" id="p359mcpsimp"><a name="p359mcpsimp"></a><a name="p359mcpsimp"></a>2 lane模式：lane0，lane1</p>
<p xml:lang="sv-SE" id="p360mcpsimp"><a name="p360mcpsimp"></a><a name="p360mcpsimp"></a>3 lane模式：lane0，lane1，lane2</p>
<p xml:lang="sv-SE" id="p361mcpsimp"><a name="p361mcpsimp"></a><a name="p361mcpsimp"></a>4 lane模式：lane0，lane1，lane2，lane3</p>
<p id="p362mcpsimp"><a name="p362mcpsimp"></a><a name="p362mcpsimp"></a>建议的配置方法<span xml:lang="sv-SE" id="ph363mcpsimp"><a name="ph363mcpsimp"></a><a name="ph363mcpsimp"></a>：</span></p>
<p xml:lang="sv-SE" id="p364mcpsimp"><a name="p364mcpsimp"></a><a name="p364mcpsimp"></a>1 lane<span xml:lang="en-US" id="ph365mcpsimp"><a name="ph365mcpsimp"></a><a name="ph365mcpsimp"></a>模式</span>，<span xml:lang="en-US" id="ph366mcpsimp"><a name="ph366mcpsimp"></a><a name="ph366mcpsimp"></a>配置成</span>：lane_id[4] = {0, -1, -1, -1}</p>
<p xml:lang="sv-SE" id="p367mcpsimp"><a name="p367mcpsimp"></a><a name="p367mcpsimp"></a>2 lane<span xml:lang="en-US" id="ph368mcpsimp"><a name="ph368mcpsimp"></a><a name="ph368mcpsimp"></a>模式</span>，<span xml:lang="en-US" id="ph369mcpsimp"><a name="ph369mcpsimp"></a><a name="ph369mcpsimp"></a>配置成</span>：lane_id[4] = {0, 1, -1, -1}</p>
<p id="p370mcpsimp"><a name="p370mcpsimp"></a><a name="p370mcpsimp"></a>3 lane模式，配置成：lane_id[4] = {0, 1, 2, -1}</p>
<p id="p371mcpsimp"><a name="p371mcpsimp"></a><a name="p371mcpsimp"></a>4 lane模式，配置成：lane_id[4] = {0, 1, 2, 3}</p>
</td>
</tr>
<tr id="row372mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p374mcpsimp"><a name="p374mcpsimp"></a><a name="p374mcpsimp"></a>out_mode</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p376mcpsimp"><a name="p376mcpsimp"></a><a name="p376mcpsimp"></a>MIPI_TX输出模式。</p>
</td>
</tr>
<tr id="row377mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p379mcpsimp"><a name="p379mcpsimp"></a><a name="p379mcpsimp"></a>video_mode</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p381mcpsimp"><a name="p381mcpsimp"></a><a name="p381mcpsimp"></a>MIPI_TX视频模式。</p>
</td>
</tr>
<tr id="row382mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p xml:lang="sv-SE" id="p384mcpsimp"><a name="p384mcpsimp"></a><a name="p384mcpsimp"></a>out_format</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p386mcpsimp"><a name="p386mcpsimp"></a><a name="p386mcpsimp"></a>MIPI_TX输出格式。</p>
</td>
</tr>
<tr id="row387mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p389mcpsimp"><a name="p389mcpsimp"></a><a name="p389mcpsimp"></a>sync_info</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p391mcpsimp"><a name="p391mcpsimp"></a><a name="p391mcpsimp"></a>MIPI_TX设备的同步信息。</p>
</td>
</tr>
<tr id="row392mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p394mcpsimp"><a name="p394mcpsimp"></a><a name="p394mcpsimp"></a>phy_data_rate</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p396mcpsimp"><a name="p396mcpsimp"></a><a name="p396mcpsimp"></a>MIPI_TX输出速率，输出范围请参考<span xml:lang="en-US" id="ph397mcpsimp"><a name="ph397mcpsimp"></a><a name="ph397mcpsimp"></a>芯片手册“</span>MIPI_TX<span xml:lang="en-US" id="ph398mcpsimp"><a name="ph398mcpsimp"></a><a name="ph398mcpsimp"></a>”</span>章节，MIPI_TX高速模式的速率范围的描述，单位是Mbps。</p>
<p xml:lang="sv-SE" id="p399mcpsimp"><a name="p399mcpsimp"></a><a name="p399mcpsimp"></a>取值范围：[80, 1800]</p>
</td>
</tr>
<tr id="row400mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p402mcpsimp"><a name="p402mcpsimp"></a><a name="p402mcpsimp"></a>pixel_clk</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p404mcpsimp"><a name="p404mcpsimp"></a><a name="p404mcpsimp"></a>像素时钟，单位为KHz。</p>
<p xml:lang="sv-SE" id="p405mcpsimp"><a name="p405mcpsimp"></a><a name="p405mcpsimp"></a>取值范围：[3333, 900000]</p>
</td>
</tr>
<tr id="row1844135814712"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p8441758776"><a name="p8441758776"></a><a name="p8441758776"></a>clklane_continue_mode</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p194465819720"><a name="p194465819720"></a><a name="p194465819720"></a>MIPI_TX 输出时序连续模式。</p>
<p id="p103981644489"><a name="p103981644489"></a><a name="p103981644489"></a>取值范围：[MIPI_TX_CLK_LANE_CONTINUE, MIPI_TX_CLK_LANE_NON_CONTINUE]</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

无。

### cmd\_info\_t<a name="ZH-CN_TOPIC_0000001389156417"></a>

【说明】

发送给MIPI\_TX设备的命令信息。

【定义】

```
typedef struct {
    unsigned int        devno;
    mipi_tx_work_mode_t work_mode;
    unsigned char       lp_clk_en;
    unsigned short      data_type;
    unsigned short      cmd_size;
    const unsigned char ATTRIBUTE *cmd;
} cmd_info_t;
```

【成员】

<a name="table2561mcpsimp"></a>
<table><thead align="left"><tr id="row2566mcpsimp"><th class="cellrowborder" valign="top" width="25%" id="mcps1.1.3.1.1"><p id="p2568mcpsimp"><a name="p2568mcpsimp"></a><a name="p2568mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="75%" id="mcps1.1.3.1.2"><p id="p2570mcpsimp"><a name="p2570mcpsimp"></a><a name="p2570mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2572mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p2574mcpsimp"><a name="p2574mcpsimp"></a><a name="p2574mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p2576mcpsimp"><a name="p2576mcpsimp"></a><a name="p2576mcpsimp"></a>MIPI_TX设备号，仅支持设备0。</p>
</td>
</tr>
<tr id="row2577mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p2579mcpsimp"><a name="p2579mcpsimp"></a><a name="p2579mcpsimp"></a>work_mode</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p2581mcpsimp"><a name="p2581mcpsimp"></a><a name="p2581mcpsimp"></a>工作模式：低功耗模式，高速模式。</p>
</td>
</tr>
<tr id="row2582mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p2584mcpsimp"><a name="p2584mcpsimp"></a><a name="p2584mcpsimp"></a>lp_clk_en</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p2586mcpsimp"><a name="p2586mcpsimp"></a><a name="p2586mcpsimp"></a>低功耗模式时钟开关。</p>
</td>
</tr>
<tr id="row2587mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p2589mcpsimp"><a name="p2589mcpsimp"></a><a name="p2589mcpsimp"></a>data_type</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2591mcpsimp"><a name="p2591mcpsimp"></a><a name="p2591mcpsimp"></a>命令数据类型。</p>
</td>
</tr>
<tr id="row2592mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p2594mcpsimp"><a name="p2594mcpsimp"></a><a name="p2594mcpsimp"></a>cmd_size</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2596mcpsimp"><a name="p2596mcpsimp"></a><a name="p2596mcpsimp"></a>短指令的数据，范围：[0, 0xFFFF]。</p>
<p xml:lang="sv-SE" id="p2597mcpsimp"><a name="p2597mcpsimp"></a><a name="p2597mcpsimp"></a>长指令的数据长度，范围：(0, <a href="#ZH-CN_TOPIC_0000001388876757">MIPI_TX_SET_DATA_SIZE</a>]，单位：字节。</p>
<p id="p2599mcpsimp"><a name="p2599mcpsimp"></a><a name="p2599mcpsimp"></a>注<span xml:lang="sv-SE" id="ph2600mcpsimp"><a name="ph2600mcpsimp"></a><a name="ph2600mcpsimp"></a>：cmd</span>置为<span xml:lang="sv-SE" id="ph2601mcpsimp"><a name="ph2601mcpsimp"></a><a name="ph2601mcpsimp"></a>NULL：cmd_size</span>表示短指令的数据<span xml:lang="sv-SE" id="ph2602mcpsimp"><a name="ph2602mcpsimp"></a><a name="ph2602mcpsimp"></a>，</span>低八位对应数据<span xml:lang="sv-SE" id="ph2603mcpsimp"><a name="ph2603mcpsimp"></a><a name="ph2603mcpsimp"></a>1</span>、高八位对应数据<span xml:lang="sv-SE" id="ph2604mcpsimp"><a name="ph2604mcpsimp"></a><a name="ph2604mcpsimp"></a>2</span>。</p>
<p xml:lang="sv-SE" id="p2605mcpsimp"><a name="p2605mcpsimp"></a><a name="p2605mcpsimp"></a>cmd<span xml:lang="en-US" id="ph2606mcpsimp"><a name="ph2606mcpsimp"></a><a name="ph2606mcpsimp"></a>置为非</span>NULL：<span xml:lang="en-US" id="ph2607mcpsimp"><a name="ph2607mcpsimp"></a><a name="ph2607mcpsimp"></a>cmd_size表示</span>长指令的数据长度。</p>
</td>
</tr>
<tr id="row2608mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p2610mcpsimp"><a name="p2610mcpsimp"></a><a name="p2610mcpsimp"></a>cmd</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p2612mcpsimp"><a name="p2612mcpsimp"></a><a name="p2612mcpsimp"></a>长指令数据指针。</p>
<a name="ul2613mcpsimp"></a><a name="ul2613mcpsimp"></a><ul id="ul2613mcpsimp"><li xml:lang="sv-SE">设置短指令时，需置为NULL；</li><li xml:lang="sv-SE">设置长指令时，需置为非NULL。</li></ul>
</td>
</tr>
</tbody>
</table>

【注意事项】

cmd成员为NULL时，将不对cmd\_size成员做取值范围检查。

【相关数据类型及接口】

无。

### get\_cmd\_info\_t<a name="ZH-CN_TOPIC_0000001389076293"></a>

【说明】

MIPI\_TX发送给接收端设备的命令信息以及回读的数据信息。

【定义】

```
typedef struct {
    unsigned int        devno;
    mipi_tx_work_mode_t work_mode;
    unsigned char       lp_clk_en;
    unsigned short      data_type;
    unsigned short      data_param;
    unsigned short      get_data_size;
    unsigned char       ATTRIBUTE *get_data;
} get_cmd_info_t;
```

【成员】

<a name="table894mcpsimp"></a>
<table><thead align="left"><tr id="row899mcpsimp"><th class="cellrowborder" valign="top" width="25%" id="mcps1.1.3.1.1"><p id="p901mcpsimp"><a name="p901mcpsimp"></a><a name="p901mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="75%" id="mcps1.1.3.1.2"><p id="p903mcpsimp"><a name="p903mcpsimp"></a><a name="p903mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row905mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p907mcpsimp"><a name="p907mcpsimp"></a><a name="p907mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p909mcpsimp"><a name="p909mcpsimp"></a><a name="p909mcpsimp"></a>MIPI_TX设备号，仅支持设备0。</p>
</td>
</tr>
<tr id="row910mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p912mcpsimp"><a name="p912mcpsimp"></a><a name="p912mcpsimp"></a>work_mode</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p914mcpsimp"><a name="p914mcpsimp"></a><a name="p914mcpsimp"></a>工作模式：低功耗模式，高速模式。</p>
</td>
</tr>
<tr id="row915mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p917mcpsimp"><a name="p917mcpsimp"></a><a name="p917mcpsimp"></a>lp_clk_en</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p919mcpsimp"><a name="p919mcpsimp"></a><a name="p919mcpsimp"></a>低功耗模式时钟开关。</p>
</td>
</tr>
<tr id="row920mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p922mcpsimp"><a name="p922mcpsimp"></a><a name="p922mcpsimp"></a>data_type</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p924mcpsimp"><a name="p924mcpsimp"></a><a name="p924mcpsimp"></a>命令数据类型。</p>
</td>
</tr>
<tr id="row925mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p927mcpsimp"><a name="p927mcpsimp"></a><a name="p927mcpsimp"></a>data_param</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p929mcpsimp"><a name="p929mcpsimp"></a><a name="p929mcpsimp"></a>数据参数，低八比特为第一个参数，高八比特为第二个参数、不用时填0。</p>
</td>
</tr>
<tr id="row930mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p932mcpsimp"><a name="p932mcpsimp"></a><a name="p932mcpsimp"></a>get_data_size</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p934mcpsimp"><a name="p934mcpsimp"></a><a name="p934mcpsimp"></a><span xml:lang="sv-SE" id="ph935mcpsimp"><a name="ph935mcpsimp"></a><a name="ph935mcpsimp"></a>预期获取的数据字节数，范围：(0,</span> <a href="#ZH-CN_TOPIC_0000001338836386">MIPI_TX_GET_DATA_SIZE</a><span xml:lang="sv-SE" id="ph937mcpsimp"><a name="ph937mcpsimp"></a><a name="ph937mcpsimp"></a>]。</span></p>
</td>
</tr>
<tr id="row938mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p940mcpsimp"><a name="p940mcpsimp"></a><a name="p940mcpsimp"></a>get_data</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p xml:lang="sv-SE" id="p942mcpsimp"><a name="p942mcpsimp"></a><a name="p942mcpsimp"></a>获取到的数据存放地址指针，需要用户分配，不能设置为NULL。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

无。

### MIPI\_LANE\_NUM\_PER\_DEV<a name="ZH-CN_TOPIC_0000001584638785"></a>

【说明】

定义MIPI\_TX 支持的Lane长度。

【定义】

```
#define MIPI_LANE_NUM_PER_DEV   4
```

【注意事项】

无。

【相关数据类型及接口】

无。

### combo\_dev\_pn\_swap\_t<a name="ZH-CN_TOPIC_0000001584239085"></a>

【说明】

MIPI\_TX数据lane PN互换属性信息。

【定义】

```
typedef struct {
    unsigned int        devno;
    unsigned char pn_swap[MIPI_LANE_NUM_PER_DEV];
} combo_dev_pn_swap_t;
```

【成员】

<a name="table88345591212"></a>
<table><thead align="left"><tr id="row883465920112"><th class="cellrowborder" valign="top" width="25%" id="mcps1.1.3.1.1"><p id="p9834159318"><a name="p9834159318"></a><a name="p9834159318"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="75%" id="mcps1.1.3.1.2"><p id="p138345591112"><a name="p138345591112"></a><a name="p138345591112"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row78349591116"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p12834145919111"><a name="p12834145919111"></a><a name="p12834145919111"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p8834175919119"><a name="p8834175919119"></a><a name="p8834175919119"></a>MIPI_TX设备号，仅支持设备0。</p>
</td>
</tr>
<tr id="row6834959110"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.3.1.1 "><p id="p68341259717"><a name="p68341259717"></a><a name="p68341259717"></a>pn_swap</p>
</td>
<td class="cellrowborder" valign="top" width="75%" headers="mcps1.1.3.1.2 "><p id="p1183417591610"><a name="p1183417591610"></a><a name="p1183417591610"></a>PN互换信息：配置0为默认，配置1为PN线交换，范围为[0, 1]。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

无。

### phy\_speed\_mode\_t<a name="ZH-CN_TOPIC_0000001584519017"></a>

【说明】

PHY速率模式。

【定义】

```
typedef enum {
    PHY_SPEED_LE1500M_BITPERSEC = 0x00,
    PHY_SPEED_GT1500M_BITPERSEC = 0x01, 
    PHY_SPEED_BUTT
} phy_speed_mode_t;
```

【成员】

<a name="table2216mcpsimp"></a>
<table><thead align="left"><tr id="row2221mcpsimp"><th class="cellrowborder" valign="top" width="31%" id="mcps1.1.3.1.1"><p id="p2223mcpsimp"><a name="p2223mcpsimp"></a><a name="p2223mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="69%" id="mcps1.1.3.1.2"><p id="p2225mcpsimp"><a name="p2225mcpsimp"></a><a name="p2225mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2227mcpsimp"><td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.3.1.1 "><p id="p14771423121713"><a name="p14771423121713"></a><a name="p14771423121713"></a>PHY_SPEED_LE1500M_BITPERSEC</p>
</td>
<td class="cellrowborder" valign="top" width="69%" headers="mcps1.1.3.1.2 "><p id="p2231mcpsimp"><a name="p2231mcpsimp"></a><a name="p2231mcpsimp"></a>PHY速率模式小于等于1.5Gbps。</p>
</td>
</tr>
<tr id="row2232mcpsimp"><td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.3.1.1 "><p id="p2234mcpsimp"><a name="p2234mcpsimp"></a><a name="p2234mcpsimp"></a>PHY_SPEED_GT1500M_BITPERSEC</p>
</td>
<td class="cellrowborder" valign="top" width="69%" headers="mcps1.1.3.1.2 "><p id="p2236mcpsimp"><a name="p2236mcpsimp"></a><a name="p2236mcpsimp"></a>PHY速率模式大于1.5Gbps。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

**Hi3511CV100不支持。**

【注意事项】

无。

【相关数据类型及接口】

无。

### phy\_speed\_t<a name="ZH-CN_TOPIC_0000001533919160"></a>

【说明】

PHY 速率配置信息。

【定义】

```
typedef struct {
    combo_dev_t devno;
    phy_speed_mode_t speed;
} phy_speed_t;
```

【成员】

<a name="table2447mcpsimp"></a>
<table><thead align="left"><tr id="row2452mcpsimp"><th class="cellrowborder" valign="top" width="30%" id="mcps1.1.3.1.1"><p id="p2454mcpsimp"><a name="p2454mcpsimp"></a><a name="p2454mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="70%" id="mcps1.1.3.1.2"><p id="p2456mcpsimp"><a name="p2456mcpsimp"></a><a name="p2456mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2458mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.3.1.1 "><p id="p2460mcpsimp"><a name="p2460mcpsimp"></a><a name="p2460mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.1.3.1.2 "><p id="p2462mcpsimp"><a name="p2462mcpsimp"></a><a name="p2462mcpsimp"></a>MIPI_RX设备号。</p>
</td>
</tr>
<tr id="row2463mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.3.1.1 "><p id="p2465mcpsimp"><a name="p2465mcpsimp"></a><a name="p2465mcpsimp"></a>speed</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.1.3.1.2 "><p id="p2467mcpsimp"><a name="p2467mcpsimp"></a><a name="p2467mcpsimp"></a>PHY速率模式。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

Hi3511CV100不支持。

【注意事项】

无。

【相关数据类型及接口】

-   [phy\_speed\_mode\_t](#ZH-CN_TOPIC_0000001584519017)
-   [OT\_MIPI\_SET\_PHY\_SPEED\_MODE](#ZH-CN_TOPIC_0000001583871205)

### mipirx\_phy\_speed\_mode\_t<a name="ZH-CN_TOPIC_0000002504044008"></a>

【说明】

PHY速率模式。

【定义】

```
typedef enum {
    PHY_SPEED_LE1500M_BITPERSEC = 0x00,
    PHY_SPEED_GT1500M_BITPERSEC = 0x01,
    PHY_SPEED_BUTT
} mipirx_phy_speed_mode_t;
```

【成员】

<a name="table2216mcpsimp"></a>
<table><thead align="left"><tr id="row2221mcpsimp"><th class="cellrowborder" valign="top" width="31%" id="mcps1.1.3.1.1"><p id="p2223mcpsimp"><a name="p2223mcpsimp"></a><a name="p2223mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="69%" id="mcps1.1.3.1.2"><p id="p2225mcpsimp"><a name="p2225mcpsimp"></a><a name="p2225mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2227mcpsimp"><td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.3.1.1 "><p id="p14771423121713"><a name="p14771423121713"></a><a name="p14771423121713"></a>PHY_SPEED_LE1500M_BITPERSEC</p>
</td>
<td class="cellrowborder" valign="top" width="69%" headers="mcps1.1.3.1.2 "><p id="p2231mcpsimp"><a name="p2231mcpsimp"></a><a name="p2231mcpsimp"></a>PHY速率模式小于等于1.5Gbps。</p>
</td>
</tr>
<tr id="row2232mcpsimp"><td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.3.1.1 "><p id="p2234mcpsimp"><a name="p2234mcpsimp"></a><a name="p2234mcpsimp"></a>PHY_SPEED_GT1500M_BITPERSEC</p>
</td>
<td class="cellrowborder" valign="top" width="69%" headers="mcps1.1.3.1.2 "><p id="p2236mcpsimp"><a name="p2236mcpsimp"></a><a name="p2236mcpsimp"></a>PHY速率模式大于1.5Gbps。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

仅Hi3511CV100支持。

【注意事项】

无。

【相关数据类型及接口】

无。

### phy\_speed\_t<a name="ZH-CN_TOPIC_0000002535763961"></a>

【说明】

PHY 速率配置信息。

【定义】

```
typedef struct {
    combo_dev_t devno;
    mipirx_phy_speed_mode_t speed;
} phy_speed_t;
```

【成员】

<a name="table2447mcpsimp"></a>
<table><thead align="left"><tr id="row2452mcpsimp"><th class="cellrowborder" valign="top" width="30%" id="mcps1.1.3.1.1"><p id="p2454mcpsimp"><a name="p2454mcpsimp"></a><a name="p2454mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="70%" id="mcps1.1.3.1.2"><p id="p2456mcpsimp"><a name="p2456mcpsimp"></a><a name="p2456mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2458mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.3.1.1 "><p id="p2460mcpsimp"><a name="p2460mcpsimp"></a><a name="p2460mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.1.3.1.2 "><p id="p2462mcpsimp"><a name="p2462mcpsimp"></a><a name="p2462mcpsimp"></a>MIPI_RX设备号。</p>
</td>
</tr>
<tr id="row2463mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.3.1.1 "><p id="p2465mcpsimp"><a name="p2465mcpsimp"></a><a name="p2465mcpsimp"></a>speed</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.1.3.1.2 "><p id="p2467mcpsimp"><a name="p2467mcpsimp"></a><a name="p2467mcpsimp"></a>PHY速率模式。</p>
</td>
</tr>
</tbody>
</table>

【解决方案差异】

仅Hi3511CV100支持。

【注意事项】

无。

【相关数据类型及接口】

-   [mipirx\_phy\_speed\_mode\_t](#ZH-CN_TOPIC_0000002504044008)
-   [OT\_MIPI\_SET\_PHY\_SPEED\_MODE](#ZH-CN_TOPIC_0000001583871205)

## MIPI TX模块参数<a name="ZH-CN_TOPIC_0000001338836402"></a>

-   **[g\_smooth](#ZH-CN_TOPIC_0000001388876781)**  

### g\_smooth<a name="ZH-CN_TOPIC_0000001388876781"></a>

g\_smooth模块参数用于实现平滑过渡，使用方法如下：

在Linux操作系统下，加载MIPI TX驱动的时候可以控制是否复位MIPI TX的逻辑。

-   insmod ot\_mipi\_tx.ko g\_smooth=1：加载ko时不进行逻辑复位。
-   insmod ot\_mipi\_tx.ko g\_smooth=0：加载ko时进行逻辑复位。

## Proc信息<a name="ZH-CN_TOPIC_0000001389076297"></a>

-   **[MIPI\_RX Proc信息（Hi3519DV500\)](#ZH-CN_TOPIC_0000001338836382)**  

-   **[MIPI\_RX Proc信息（Hi3516CV610）](#ZH-CN_TOPIC_0000001796929482)**  

-   **[MIPI\_RX Proc信息（Hi3511CV100）](#ZH-CN_TOPIC_0000002320831597)**  

-   **[MIPI\_TX Proc信息](#ZH-CN_TOPIC_0000001338836378)**  

### MIPI\_RX Proc信息（Hi3519DV500\)<a name="ZH-CN_TOPIC_0000001338836382"></a>

MIPI\_RX正常工作状态下proc信息中宽高应该是稳定不变且和sensor输出时序的宽高匹配，并且MIPI\_RX各种错误中断计数为0。如果错误中断计数不为0，请检查MIPI\_RX相关属性是否配置正确。

【调试信息】

```
[MIPI_RX] Version: [Hi3519DV500V1.0.0.0 B010 Release], Build Time[Jan 25 2022, 11:06:37]
-----mipi lane divide mode----------------------------------------------------------
  mode         lane divide
     0                   8
 
-----mipi dev attr----------------------------------------------------------------------
   devno  work_mode  data_rate           data_type  wdr_mode   img_x   img_y   img_w   img_h
       0       mipi         X1               raw12      none       0       0    3840    2160
 
-----mipi lane info---------------------------------------------------------------------
   devno                 lane_id                   speed_mode
       0         0,  1,  2,  3, -1, -1, -1, -1     LE1500Mbps
 
-----mipi phy data info------------------------------------------------------
  phy_id        lane_id           phy_data       mipi_data       lvds_data          freq
       0       0, 1, 2, 3    0x00,0x00,0x00,0x00    0x00,0x00,0x00,0x00    0x00,0x00,0x00,0x00       n/a
       1       4, 5, 6, 7    0x00,0x00,0x00,0x00    0x00,0x00,0x00,0x00    0x00,0x00,0x00,0x00       n/a
 
-----mipi detect info----------------------------------------------------
 devno vc   width  height
     0  0    1920    1080
     0  1       0       0
     0  2       0       0
     0  3       0       0
 
-----lvds detect info----------------------------------------------------
 devno vc   width  height
     0  0    3840    2160
     0  1       0       0
     0  2       0       0
     0  3       0       0
 
-----lvds lane detect info----------------------------------------------------
 devno  lane   width  height
     0     2     960    2179
     0     4     960    2179
     0     5     960    2179
     0     7     960    2179
 
-----phy cil err int info---------------------------------------------
  phy_id clk2_tmout clk_tmout lane0_tmout lane1_tmout lane2_tmout lane3_tmout clk2_esc clk_esc lane0_esc lane1_esc lane2_esc lane3_esc
       0          0         0           0           0           0           0        0       0         0         0         0         0
       1          0         0           0           0           0           0        0       0         0         0         0         0
 
-----mipi error int info1-----------------------------------------------------------
   devno  ecc2  vc0_crc  vc1_crc  vc2_crc  vc3_crc  vc0_ecc_correct  vc1_ecc_correct  vc2_ecc_correct  vc3_ecc_correct
   0     0        0        0        0        0                0                0                0                0
 
-----mipi error int info2-----------------------------------------------------------
   devno  vc0_frmnum  vc1_frmnum  vc2_frmnum  vc3_frmnum  vc0_frmmmatch  vc1_frmmmatch  vc2_frmmmatch  vc3_frmmmatch
       0           0           0           0           0              0              0              0              0
 
-----mipi error int info3-----------------------------------------------------------
   devno  data_fifo_rderr  cmd_fifo_rderr  vsync  cmd_fifo_wrerr  data_fifo_wrerr
       0                0               0      0               0                0
 
-----lvds error int info1-----------------------------------------------------------
   devno  vsync  cmd_rderr  cmd_wrerr  pop_err  stat_err
       0      0          0          0        0         0
 
-----lvds error int info2-----------------------------------------------------------
   devno  link0_wrerr  link1_wrerr  link2_wrerr  link0_rderr  link1_rderr  link2_rderr
       0            0            0            0            0            0            0
 
-----lvds error int info3-----------------------------------------------------------
   devno  lane0_err  lane1_err  lane2_err  lane3_err  lane4_err  lane5_err  lane6_err  lane7_err
       0          0          0          0          0          0          0          0          0
 
-----align error int info--------------------------------------
   devno  fifo_fullerr  lane0_err  lane1_err  lane2_err  lane3_err  lane4_err  lane5_err  lane6_err  lane7_err
       0             0          0          0          0          0          0          0          0          0
-----mipi dbg info-----------------------------------------------------------------------------------------------------
   phyno      skew_len0      skew_len1
```

【调试信息分析】

-   MIPI\_RX通过Phy接收sensor的差分数据，Phy Controller检测到同步头后，将每条lane上的数据对齐；
-   Pixel Controller解析同步信息并按照raw data的位宽将lane上面的数据合并为Pixel数据；Output模式将Pixel数据发送给后级模块。
-   Phy Controller 和 Pixel Controller由sensor的pixel clk提供时钟，output模块的时钟为称为随路时钟，与后级模块的工作时钟相同。MIPI\_RX的crop功能在Pixel Controller的末端实现，所以Crop后可以降低需要的随路时钟。

**图 1**  MIPI数据流<a name="fig34812154546"></a>  
![](figures/MIPI数据流.png "MIPI数据流")

【参数说明】

<a name="table2687mcpsimp"></a>
<table><thead align="left"><tr id="row2693mcpsimp"><th class="cellrowborder" colspan="2" valign="top" id="mcps1.1.4.1.1"><p id="p2695mcpsimp"><a name="p2695mcpsimp"></a><a name="p2695mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.1.4.1.2"><p id="p2697mcpsimp"><a name="p2697mcpsimp"></a><a name="p2697mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2699mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2701mcpsimp"><a name="p2701mcpsimp"></a><a name="p2701mcpsimp"></a>mipi lane divide mode</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2703mcpsimp"><a name="p2703mcpsimp"></a><a name="p2703mcpsimp"></a>mode</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2705mcpsimp"><a name="p2705mcpsimp"></a><a name="p2705mcpsimp"></a>MIPI_RX的lane分布模式</p>
</td>
</tr>
<tr id="row2706mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2708mcpsimp"><a name="p2708mcpsimp"></a><a name="p2708mcpsimp"></a>lane divide</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2710mcpsimp"><a name="p2710mcpsimp"></a><a name="p2710mcpsimp"></a>MIPI_RX详细的lane分布。</p>
</td>
</tr>
<tr id="row2711mcpsimp"><td class="cellrowborder" rowspan="9" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2713mcpsimp"><a name="p2713mcpsimp"></a><a name="p2713mcpsimp"></a>mipi dev attr</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2715mcpsimp"><a name="p2715mcpsimp"></a><a name="p2715mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2717mcpsimp"><a name="p2717mcpsimp"></a><a name="p2717mcpsimp"></a>MIPI设备号</p>
</td>
</tr>
<tr id="row2718mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2720mcpsimp"><a name="p2720mcpsimp"></a><a name="p2720mcpsimp"></a>work_mode</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2722mcpsimp"><a name="p2722mcpsimp"></a><a name="p2722mcpsimp"></a>MIPI设备工作模式：LVDS/MIPI等模式</p>
</td>
</tr>
<tr id="row2723mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2725mcpsimp"><a name="p2725mcpsimp"></a><a name="p2725mcpsimp"></a>data_rate</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2727mcpsimp"><a name="p2727mcpsimp"></a><a name="p2727mcpsimp"></a>MIPI_RX的速率。</p>
</td>
</tr>
<tr id="row2728mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2730mcpsimp"><a name="p2730mcpsimp"></a><a name="p2730mcpsimp"></a>data_type</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2732mcpsimp"><a name="p2732mcpsimp"></a><a name="p2732mcpsimp"></a>数据类型：RAW8 / RAW10/ RAW12/ RAW14/ RAW16 bit等类型</p>
</td>
</tr>
<tr id="row2733mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2735mcpsimp"><a name="p2735mcpsimp"></a><a name="p2735mcpsimp"></a>wdr_mode</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2737mcpsimp"><a name="p2737mcpsimp"></a><a name="p2737mcpsimp"></a>WDR模式：</p>
<a name="ul2738mcpsimp"></a><a name="ul2738mcpsimp"></a><ul id="ul2738mcpsimp"><li>None：非WDR模式</li><li>2To1：2合1 WDR</li><li>3To1：3合1 WDR</li><li>4To1：4合1 WDR</li><li>DOL2To1：DOL2合1WDR</li><li>DOL3To1：DOL3合1WDR</li><li>DOL4To1：DOL4合1WDR</li></ul>
</td>
</tr>
<tr id="row2746mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2748mcpsimp"><a name="p2748mcpsimp"></a><a name="p2748mcpsimp"></a>img_x</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2750mcpsimp"><a name="p2750mcpsimp"></a><a name="p2750mcpsimp"></a>Crop图像起始X</p>
</td>
</tr>
<tr id="row2751mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2753mcpsimp"><a name="p2753mcpsimp"></a><a name="p2753mcpsimp"></a>img_y</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2755mcpsimp"><a name="p2755mcpsimp"></a><a name="p2755mcpsimp"></a>Crop图像起始Y</p>
</td>
</tr>
<tr id="row2756mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2758mcpsimp"><a name="p2758mcpsimp"></a><a name="p2758mcpsimp"></a>img_w</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2760mcpsimp"><a name="p2760mcpsimp"></a><a name="p2760mcpsimp"></a>Crop图像宽度</p>
</td>
</tr>
<tr id="row2761mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2763mcpsimp"><a name="p2763mcpsimp"></a><a name="p2763mcpsimp"></a>img_h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2765mcpsimp"><a name="p2765mcpsimp"></a><a name="p2765mcpsimp"></a>Crop图像高度</p>
</td>
</tr>
<tr id="row2766mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2768mcpsimp"><a name="p2768mcpsimp"></a><a name="p2768mcpsimp"></a>mipi lane info</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2770mcpsimp"><a name="p2770mcpsimp"></a><a name="p2770mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2772mcpsimp"><a name="p2772mcpsimp"></a><a name="p2772mcpsimp"></a>MIPI设备号</p>
</td>
</tr>
<tr id="row2773mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2775mcpsimp"><a name="p2775mcpsimp"></a><a name="p2775mcpsimp"></a>lane_id</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2777mcpsimp"><a name="p2777mcpsimp"></a><a name="p2777mcpsimp"></a>Lane ID</p>
</td>
</tr>
<tr id="row738213336345"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p10382033203417"><a name="p10382033203417"></a><a name="p10382033203417"></a>speed_mode</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p203821833153411"><a name="p203821833153411"></a><a name="p203821833153411"></a>速率模式：LE1500Mbps/GT1500Mbps</p>
</td>
</tr>
<tr id="row2778mcpsimp"><td class="cellrowborder" rowspan="6" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2780mcpsimp"><a name="p2780mcpsimp"></a><a name="p2780mcpsimp"></a>mipi phy data info</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2782mcpsimp"><a name="p2782mcpsimp"></a><a name="p2782mcpsimp"></a>phy_id</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2784mcpsimp"><a name="p2784mcpsimp"></a><a name="p2784mcpsimp"></a>PHY ID序号</p>
</td>
</tr>
<tr id="row2785mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2787mcpsimp"><a name="p2787mcpsimp"></a><a name="p2787mcpsimp"></a>lane_id</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2789mcpsimp"><a name="p2789mcpsimp"></a><a name="p2789mcpsimp"></a>对应的Lane ID</p>
</td>
</tr>
<tr id="row2790mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2792mcpsimp"><a name="p2792mcpsimp"></a><a name="p2792mcpsimp"></a>phy_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2794mcpsimp"><a name="p2794mcpsimp"></a><a name="p2794mcpsimp"></a>PHY对应的4条Lane接收到的实时数据</p>
</td>
</tr>
<tr id="row2795mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2797mcpsimp"><a name="p2797mcpsimp"></a><a name="p2797mcpsimp"></a>mipi_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2799mcpsimp"><a name="p2799mcpsimp"></a><a name="p2799mcpsimp"></a>PHY对应的4条Lane检测到MIPI帧的数据包头数据</p>
</td>
</tr>
<tr id="row2800mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2802mcpsimp"><a name="p2802mcpsimp"></a><a name="p2802mcpsimp"></a>lvds_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2804mcpsimp"><a name="p2804mcpsimp"></a><a name="p2804mcpsimp"></a>PHY对应的4条Lane检测到LVDS帧同步信号后的实时数据</p>
</td>
</tr>
<tr id="row2805mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2807mcpsimp"><a name="p2807mcpsimp"></a><a name="p2807mcpsimp"></a>freq</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2809mcpsimp"><a name="p2809mcpsimp"></a><a name="p2809mcpsimp"></a>HS时钟频率测量值</p>
</td>
</tr>
<tr id="row2810mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2812mcpsimp"><a name="p2812mcpsimp"></a><a name="p2812mcpsimp"></a>mipi detect info (仅MIPI模式下可见)</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2814mcpsimp"><a name="p2814mcpsimp"></a><a name="p2814mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2816mcpsimp"><a name="p2816mcpsimp"></a><a name="p2816mcpsimp"></a>MIPI_RX设备号</p>
</td>
</tr>
<tr id="row2817mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2819mcpsimp"><a name="p2819mcpsimp"></a><a name="p2819mcpsimp"></a>vc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2821mcpsimp"><a name="p2821mcpsimp"></a><a name="p2821mcpsimp"></a>Virtual Channel</p>
</td>
</tr>
<tr id="row2822mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2824mcpsimp"><a name="p2824mcpsimp"></a><a name="p2824mcpsimp"></a>width</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2826mcpsimp"><a name="p2826mcpsimp"></a><a name="p2826mcpsimp"></a>MIPI控制器检测到的图像总宽度</p>
</td>
</tr>
<tr id="row2827mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2829mcpsimp"><a name="p2829mcpsimp"></a><a name="p2829mcpsimp"></a>height</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2831mcpsimp"><a name="p2831mcpsimp"></a><a name="p2831mcpsimp"></a>MIPI控制器检测到的图像总高度</p>
</td>
</tr>
<tr id="row2832mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2834mcpsimp"><a name="p2834mcpsimp"></a><a name="p2834mcpsimp"></a>lvds detect info (仅LVDS模式下可见)</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2836mcpsimp"><a name="p2836mcpsimp"></a><a name="p2836mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2838mcpsimp"><a name="p2838mcpsimp"></a><a name="p2838mcpsimp"></a>MIPI_RX设备号</p>
</td>
</tr>
<tr id="row2839mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2841mcpsimp"><a name="p2841mcpsimp"></a><a name="p2841mcpsimp"></a>vc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2843mcpsimp"><a name="p2843mcpsimp"></a><a name="p2843mcpsimp"></a>Virtual Channel</p>
</td>
</tr>
<tr id="row2844mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2846mcpsimp"><a name="p2846mcpsimp"></a><a name="p2846mcpsimp"></a>width</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2848mcpsimp"><a name="p2848mcpsimp"></a><a name="p2848mcpsimp"></a>MIPI控制器检测到的图像总宽度</p>
</td>
</tr>
<tr id="row2849mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2851mcpsimp"><a name="p2851mcpsimp"></a><a name="p2851mcpsimp"></a>height</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2853mcpsimp"><a name="p2853mcpsimp"></a><a name="p2853mcpsimp"></a>MIPI控制器检测到的图像总高度</p>
</td>
</tr>
<tr id="row2854mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2856mcpsimp"><a name="p2856mcpsimp"></a><a name="p2856mcpsimp"></a>lvds lane detect info (仅LVDS模式下可见)</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2858mcpsimp"><a name="p2858mcpsimp"></a><a name="p2858mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2860mcpsimp"><a name="p2860mcpsimp"></a><a name="p2860mcpsimp"></a>MIPI_RX设备号</p>
</td>
</tr>
<tr id="row2861mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2863mcpsimp"><a name="p2863mcpsimp"></a><a name="p2863mcpsimp"></a>lane</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2865mcpsimp"><a name="p2865mcpsimp"></a><a name="p2865mcpsimp"></a>Lane ID</p>
</td>
</tr>
<tr id="row2866mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2868mcpsimp"><a name="p2868mcpsimp"></a><a name="p2868mcpsimp"></a>width</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2870mcpsimp"><a name="p2870mcpsimp"></a><a name="p2870mcpsimp"></a>该lane上检测到的宽度。</p>
</td>
</tr>
<tr id="row2871mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2873mcpsimp"><a name="p2873mcpsimp"></a><a name="p2873mcpsimp"></a>height</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2875mcpsimp"><a name="p2875mcpsimp"></a><a name="p2875mcpsimp"></a>该lane上检测到的高度。</p>
</td>
</tr>
<tr id="row2876mcpsimp"><td class="cellrowborder" rowspan="13" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2878mcpsimp"><a name="p2878mcpsimp"></a><a name="p2878mcpsimp"></a>phy cil err int info</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2880mcpsimp"><a name="p2880mcpsimp"></a><a name="p2880mcpsimp"></a>phy_id</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2882mcpsimp"><a name="p2882mcpsimp"></a><a name="p2882mcpsimp"></a>PHY ID</p>
</td>
</tr>
<tr id="row2883mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2885mcpsimp"><a name="p2885mcpsimp"></a><a name="p2885mcpsimp"></a>clk2_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2887mcpsimp"><a name="p2887mcpsimp"></a><a name="p2887mcpsimp"></a>Clock2 Lane 从LP切换到HS 超时</p>
</td>
</tr>
<tr id="row2888mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2890mcpsimp"><a name="p2890mcpsimp"></a><a name="p2890mcpsimp"></a>clk_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2892mcpsimp"><a name="p2892mcpsimp"></a><a name="p2892mcpsimp"></a>Clock1 Lane 从LP切换到HS 超时</p>
</td>
</tr>
<tr id="row2893mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2895mcpsimp"><a name="p2895mcpsimp"></a><a name="p2895mcpsimp"></a>lane0_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2897mcpsimp"><a name="p2897mcpsimp"></a><a name="p2897mcpsimp"></a>DataLane 0从LP切换到HS超时</p>
</td>
</tr>
<tr id="row2898mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2900mcpsimp"><a name="p2900mcpsimp"></a><a name="p2900mcpsimp"></a>lane1_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2902mcpsimp"><a name="p2902mcpsimp"></a><a name="p2902mcpsimp"></a>Data Lane 1从LP切换到HS超时</p>
</td>
</tr>
<tr id="row2903mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2905mcpsimp"><a name="p2905mcpsimp"></a><a name="p2905mcpsimp"></a>lane2_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2907mcpsimp"><a name="p2907mcpsimp"></a><a name="p2907mcpsimp"></a>Data Lane 2从LP切换到HS超时</p>
</td>
</tr>
<tr id="row2908mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2910mcpsimp"><a name="p2910mcpsimp"></a><a name="p2910mcpsimp"></a>lane3_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2912mcpsimp"><a name="p2912mcpsimp"></a><a name="p2912mcpsimp"></a>Data Lane 3从LP切换到HS超时</p>
</td>
</tr>
<tr id="row2913mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2915mcpsimp"><a name="p2915mcpsimp"></a><a name="p2915mcpsimp"></a>clk2_esc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2917mcpsimp"><a name="p2917mcpsimp"></a><a name="p2917mcpsimp"></a>Clock2 Lane 切换到escape模式超时</p>
</td>
</tr>
<tr id="row2918mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2920mcpsimp"><a name="p2920mcpsimp"></a><a name="p2920mcpsimp"></a>clk_esc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2922mcpsimp"><a name="p2922mcpsimp"></a><a name="p2922mcpsimp"></a>Clock Lane 切换到escape模式超时</p>
</td>
</tr>
<tr id="row2923mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2925mcpsimp"><a name="p2925mcpsimp"></a><a name="p2925mcpsimp"></a>lane0_esc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2927mcpsimp"><a name="p2927mcpsimp"></a><a name="p2927mcpsimp"></a>Data Lane 0切换到escape模式超时</p>
</td>
</tr>
<tr id="row2928mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2930mcpsimp"><a name="p2930mcpsimp"></a><a name="p2930mcpsimp"></a>lane1_esc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2932mcpsimp"><a name="p2932mcpsimp"></a><a name="p2932mcpsimp"></a>Data Lane 1切换到escape模式超时</p>
</td>
</tr>
<tr id="row2933mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2935mcpsimp"><a name="p2935mcpsimp"></a><a name="p2935mcpsimp"></a>lane2_esc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2937mcpsimp"><a name="p2937mcpsimp"></a><a name="p2937mcpsimp"></a>Data Lane 2切换到escape模式超时</p>
</td>
</tr>
<tr id="row2938mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2940mcpsimp"><a name="p2940mcpsimp"></a><a name="p2940mcpsimp"></a>lane3_esc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2942mcpsimp"><a name="p2942mcpsimp"></a><a name="p2942mcpsimp"></a>Data Lane 3切换到escape模式超时</p>
</td>
</tr>
<tr id="row2943mcpsimp"><td class="cellrowborder" rowspan="10" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2945mcpsimp"><a name="p2945mcpsimp"></a><a name="p2945mcpsimp"></a>mipi error int info1 (仅MIPI模式下可见)</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2947mcpsimp"><a name="p2947mcpsimp"></a><a name="p2947mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2949mcpsimp"><a name="p2949mcpsimp"></a><a name="p2949mcpsimp"></a>MIPI_RX设备号。</p>
</td>
</tr>
<tr id="row2950mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2952mcpsimp"><a name="p2952mcpsimp"></a><a name="p2952mcpsimp"></a>ecc2</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2954mcpsimp"><a name="p2954mcpsimp"></a><a name="p2954mcpsimp"></a>Header至少2个错误，ECC无法纠错</p>
</td>
</tr>
<tr id="row2955mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2957mcpsimp"><a name="p2957mcpsimp"></a><a name="p2957mcpsimp"></a>vc0_crc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2959mcpsimp"><a name="p2959mcpsimp"></a><a name="p2959mcpsimp"></a>VC0通道数据的CRC错误计数。</p>
</td>
</tr>
<tr id="row2960mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2962mcpsimp"><a name="p2962mcpsimp"></a><a name="p2962mcpsimp"></a>vc1_crc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2964mcpsimp"><a name="p2964mcpsimp"></a><a name="p2964mcpsimp"></a>VC1通道数据的CRC错误计数。</p>
</td>
</tr>
<tr id="row2965mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2967mcpsimp"><a name="p2967mcpsimp"></a><a name="p2967mcpsimp"></a>vc2_crc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2969mcpsimp"><a name="p2969mcpsimp"></a><a name="p2969mcpsimp"></a>VC2通道数据的CRC错误计数。</p>
</td>
</tr>
<tr id="row2970mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2972mcpsimp"><a name="p2972mcpsimp"></a><a name="p2972mcpsimp"></a>vc3_crc</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2974mcpsimp"><a name="p2974mcpsimp"></a><a name="p2974mcpsimp"></a>VC3通道数据的CRC错误计数。</p>
</td>
</tr>
<tr id="row2975mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2977mcpsimp"><a name="p2977mcpsimp"></a><a name="p2977mcpsimp"></a>vc0_ecc_correct</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2979mcpsimp"><a name="p2979mcpsimp"></a><a name="p2979mcpsimp"></a>VC0通道Header的ECC已纠正的错误计数。</p>
</td>
</tr>
<tr id="row2980mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2982mcpsimp"><a name="p2982mcpsimp"></a><a name="p2982mcpsimp"></a>vc1_ecc_correct</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2984mcpsimp"><a name="p2984mcpsimp"></a><a name="p2984mcpsimp"></a>VC1通道Header的ECC已纠正的错误计数。</p>
</td>
</tr>
<tr id="row2985mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2987mcpsimp"><a name="p2987mcpsimp"></a><a name="p2987mcpsimp"></a>vc2_ecc_correct</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2989mcpsimp"><a name="p2989mcpsimp"></a><a name="p2989mcpsimp"></a>VC2通道Header的ECC已纠正的错误计数。</p>
</td>
</tr>
<tr id="row2990mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2992mcpsimp"><a name="p2992mcpsimp"></a><a name="p2992mcpsimp"></a>vc3_ecc_correct</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2994mcpsimp"><a name="p2994mcpsimp"></a><a name="p2994mcpsimp"></a>VC3通道Header的ECC已纠正的错误计数。</p>
</td>
</tr>
<tr id="row2995mcpsimp"><td class="cellrowborder" rowspan="9" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2997mcpsimp"><a name="p2997mcpsimp"></a><a name="p2997mcpsimp"></a>mipi error int info2 (仅MIPI模式下可见)</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2999mcpsimp"><a name="p2999mcpsimp"></a><a name="p2999mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p3001mcpsimp"><a name="p3001mcpsimp"></a><a name="p3001mcpsimp"></a>MIPI_RX设备号。</p>
</td>
</tr>
<tr id="row3002mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3004mcpsimp"><a name="p3004mcpsimp"></a><a name="p3004mcpsimp"></a>vc0_frmnum</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3006mcpsimp"><a name="p3006mcpsimp"></a><a name="p3006mcpsimp"></a>VC0的帧序错误计数</p>
</td>
</tr>
<tr id="row3007mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3009mcpsimp"><a name="p3009mcpsimp"></a><a name="p3009mcpsimp"></a>vc1_frmnum</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3011mcpsimp"><a name="p3011mcpsimp"></a><a name="p3011mcpsimp"></a>VC1的帧序错误计数</p>
</td>
</tr>
<tr id="row3012mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3014mcpsimp"><a name="p3014mcpsimp"></a><a name="p3014mcpsimp"></a>vc2_frmnum</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3016mcpsimp"><a name="p3016mcpsimp"></a><a name="p3016mcpsimp"></a>VC2的帧序错误计数</p>
</td>
</tr>
<tr id="row3017mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3019mcpsimp"><a name="p3019mcpsimp"></a><a name="p3019mcpsimp"></a>vc3_frmnum</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3021mcpsimp"><a name="p3021mcpsimp"></a><a name="p3021mcpsimp"></a>VC3的帧序错误计数</p>
</td>
</tr>
<tr id="row3022mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3024mcpsimp"><a name="p3024mcpsimp"></a><a name="p3024mcpsimp"></a>vc0_frmmmatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3026mcpsimp"><a name="p3026mcpsimp"></a><a name="p3026mcpsimp"></a>VC0通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row3027mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3029mcpsimp"><a name="p3029mcpsimp"></a><a name="p3029mcpsimp"></a>vc1_frmmmatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3031mcpsimp"><a name="p3031mcpsimp"></a><a name="p3031mcpsimp"></a>VC1通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row3032mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3034mcpsimp"><a name="p3034mcpsimp"></a><a name="p3034mcpsimp"></a>vc2_frmmmatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3036mcpsimp"><a name="p3036mcpsimp"></a><a name="p3036mcpsimp"></a>VC2通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row3037mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3039mcpsimp"><a name="p3039mcpsimp"></a><a name="p3039mcpsimp"></a>vc3_frmmmatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3041mcpsimp"><a name="p3041mcpsimp"></a><a name="p3041mcpsimp"></a>VC3通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row3042mcpsimp"><td class="cellrowborder" rowspan="6" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p3044mcpsimp"><a name="p3044mcpsimp"></a><a name="p3044mcpsimp"></a>mipi error int info3 (仅MIPI模式下可见)</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p3046mcpsimp"><a name="p3046mcpsimp"></a><a name="p3046mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p3048mcpsimp"><a name="p3048mcpsimp"></a><a name="p3048mcpsimp"></a>MIPI_RX设备号。</p>
</td>
</tr>
<tr id="row3049mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3051mcpsimp"><a name="p3051mcpsimp"></a><a name="p3051mcpsimp"></a>data_fifo_rderr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3053mcpsimp"><a name="p3053mcpsimp"></a><a name="p3053mcpsimp"></a>MIPI CTRL读数据FIFO中断计数</p>
</td>
</tr>
<tr id="row3054mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3056mcpsimp"><a name="p3056mcpsimp"></a><a name="p3056mcpsimp"></a>cmd_fifo_rderr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3058mcpsimp"><a name="p3058mcpsimp"></a><a name="p3058mcpsimp"></a>MIPI CTRL读命令FIFO中断计数</p>
</td>
</tr>
<tr id="row3059mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3061mcpsimp"><a name="p3061mcpsimp"></a><a name="p3061mcpsimp"></a>vsync</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3063mcpsimp"><a name="p3063mcpsimp"></a><a name="p3063mcpsimp"></a>MIPI CTR vsync中断计数</p>
</td>
</tr>
<tr id="row3064mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3066mcpsimp"><a name="p3066mcpsimp"></a><a name="p3066mcpsimp"></a>cmd_fifo_wrerr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3068mcpsimp"><a name="p3068mcpsimp"></a><a name="p3068mcpsimp"></a>MIPI CTRL写命令FIFO中断计数</p>
</td>
</tr>
<tr id="row3069mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3071mcpsimp"><a name="p3071mcpsimp"></a><a name="p3071mcpsimp"></a>data_fifo_wrerr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3073mcpsimp"><a name="p3073mcpsimp"></a><a name="p3073mcpsimp"></a>MIPI CTRL写数据FIFO中断计数</p>
</td>
</tr>
<tr id="row3074mcpsimp"><td class="cellrowborder" rowspan="6" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p3076mcpsimp"><a name="p3076mcpsimp"></a><a name="p3076mcpsimp"></a>lvds error int info1 (仅LVDS模式下可见)</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p3078mcpsimp"><a name="p3078mcpsimp"></a><a name="p3078mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p3080mcpsimp"><a name="p3080mcpsimp"></a><a name="p3080mcpsimp"></a>MIPI设备号</p>
</td>
</tr>
<tr id="row3081mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3083mcpsimp"><a name="p3083mcpsimp"></a><a name="p3083mcpsimp"></a>vsync</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3085mcpsimp"><a name="p3085mcpsimp"></a><a name="p3085mcpsimp"></a>lvds vsync中断计数</p>
</td>
</tr>
<tr id="row3086mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3088mcpsimp"><a name="p3088mcpsimp"></a><a name="p3088mcpsimp"></a>cmd_rderr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3090mcpsimp"><a name="p3090mcpsimp"></a><a name="p3090mcpsimp"></a>lvds CMD_FIFO读错误中断计数</p>
</td>
</tr>
<tr id="row3091mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3093mcpsimp"><a name="p3093mcpsimp"></a><a name="p3093mcpsimp"></a>cmd_wrerr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3095mcpsimp"><a name="p3095mcpsimp"></a><a name="p3095mcpsimp"></a>lvds CMD_FIFO写错误中断计数</p>
</td>
</tr>
<tr id="row3096mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3098mcpsimp"><a name="p3098mcpsimp"></a><a name="p3098mcpsimp"></a>pop_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3100mcpsimp"><a name="p3100mcpsimp"></a><a name="p3100mcpsimp"></a>lvds读取line_buf错误中断计数</p>
</td>
</tr>
<tr id="row3101mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3103mcpsimp"><a name="p3103mcpsimp"></a><a name="p3103mcpsimp"></a>stat_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3105mcpsimp"><a name="p3105mcpsimp"></a><a name="p3105mcpsimp"></a>lvds各lane同步错误中断计数</p>
</td>
</tr>
<tr id="row3106mcpsimp"><td class="cellrowborder" rowspan="7" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p3108mcpsimp"><a name="p3108mcpsimp"></a><a name="p3108mcpsimp"></a>lvds error int info2 (仅LVDS模式下可见)</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p3110mcpsimp"><a name="p3110mcpsimp"></a><a name="p3110mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p3112mcpsimp"><a name="p3112mcpsimp"></a><a name="p3112mcpsimp"></a>MIPI设备号</p>
</td>
</tr>
<tr id="row3113mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3115mcpsimp"><a name="p3115mcpsimp"></a><a name="p3115mcpsimp"></a>link0_wrerr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3117mcpsimp"><a name="p3117mcpsimp"></a><a name="p3117mcpsimp"></a>link0写FIFO错误中断计数</p>
</td>
</tr>
<tr id="row3118mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3120mcpsimp"><a name="p3120mcpsimp"></a><a name="p3120mcpsimp"></a>link1_wrerr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3122mcpsimp"><a name="p3122mcpsimp"></a><a name="p3122mcpsimp"></a>link1写FIFO错误中断计数</p>
</td>
</tr>
<tr id="row3123mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3125mcpsimp"><a name="p3125mcpsimp"></a><a name="p3125mcpsimp"></a>link2_wrerr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3127mcpsimp"><a name="p3127mcpsimp"></a><a name="p3127mcpsimp"></a>link2写FIFO错误中断计数</p>
</td>
</tr>
<tr id="row3128mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3130mcpsimp"><a name="p3130mcpsimp"></a><a name="p3130mcpsimp"></a>link0_rderr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3132mcpsimp"><a name="p3132mcpsimp"></a><a name="p3132mcpsimp"></a>link0读FIFO错误中断计数</p>
</td>
</tr>
<tr id="row3133mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3135mcpsimp"><a name="p3135mcpsimp"></a><a name="p3135mcpsimp"></a>link1_rderr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3137mcpsimp"><a name="p3137mcpsimp"></a><a name="p3137mcpsimp"></a>link1读FIFO错误中断计数</p>
</td>
</tr>
<tr id="row3138mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3140mcpsimp"><a name="p3140mcpsimp"></a><a name="p3140mcpsimp"></a>link2_rderr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3142mcpsimp"><a name="p3142mcpsimp"></a><a name="p3142mcpsimp"></a>link2读FIFO错误中断计数</p>
</td>
</tr>
<tr id="row3143mcpsimp"><td class="cellrowborder" rowspan="9" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p3145mcpsimp"><a name="p3145mcpsimp"></a><a name="p3145mcpsimp"></a>lvds error int info3 (仅LVDS模式下可见)</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p3147mcpsimp"><a name="p3147mcpsimp"></a><a name="p3147mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p3149mcpsimp"><a name="p3149mcpsimp"></a><a name="p3149mcpsimp"></a>MIPI设备号</p>
</td>
</tr>
<tr id="row3150mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3152mcpsimp"><a name="p3152mcpsimp"></a><a name="p3152mcpsimp"></a>lane0_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3154mcpsimp"><a name="p3154mcpsimp"></a><a name="p3154mcpsimp"></a>Lane0同步错误中断计数</p>
</td>
</tr>
<tr id="row3155mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3157mcpsimp"><a name="p3157mcpsimp"></a><a name="p3157mcpsimp"></a>lane1_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3159mcpsimp"><a name="p3159mcpsimp"></a><a name="p3159mcpsimp"></a>Lane1同步错误中断计数</p>
</td>
</tr>
<tr id="row3160mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3162mcpsimp"><a name="p3162mcpsimp"></a><a name="p3162mcpsimp"></a>lane2_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3164mcpsimp"><a name="p3164mcpsimp"></a><a name="p3164mcpsimp"></a>Lane2同步错误中断计数</p>
</td>
</tr>
<tr id="row3165mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3167mcpsimp"><a name="p3167mcpsimp"></a><a name="p3167mcpsimp"></a>lane3_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3169mcpsimp"><a name="p3169mcpsimp"></a><a name="p3169mcpsimp"></a>Lane3同步错误中断计数</p>
</td>
</tr>
<tr id="row3170mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3172mcpsimp"><a name="p3172mcpsimp"></a><a name="p3172mcpsimp"></a>lane4_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3174mcpsimp"><a name="p3174mcpsimp"></a><a name="p3174mcpsimp"></a>Lane4同步错误中断计数</p>
</td>
</tr>
<tr id="row3175mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3177mcpsimp"><a name="p3177mcpsimp"></a><a name="p3177mcpsimp"></a>lane5_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3179mcpsimp"><a name="p3179mcpsimp"></a><a name="p3179mcpsimp"></a>Lane5同步错误中断计数</p>
</td>
</tr>
<tr id="row3180mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3182mcpsimp"><a name="p3182mcpsimp"></a><a name="p3182mcpsimp"></a>lane6_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3184mcpsimp"><a name="p3184mcpsimp"></a><a name="p3184mcpsimp"></a>Lane6同步错误中断计数</p>
</td>
</tr>
<tr id="row3185mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3187mcpsimp"><a name="p3187mcpsimp"></a><a name="p3187mcpsimp"></a>lane7_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3189mcpsimp"><a name="p3189mcpsimp"></a><a name="p3189mcpsimp"></a>Lane7同步错误中断计数</p>
</td>
</tr>
<tr id="row3190mcpsimp"><td class="cellrowborder" rowspan="10" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p3192mcpsimp"><a name="p3192mcpsimp"></a><a name="p3192mcpsimp"></a>align error int info</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p3194mcpsimp"><a name="p3194mcpsimp"></a><a name="p3194mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p3196mcpsimp"><a name="p3196mcpsimp"></a><a name="p3196mcpsimp"></a>MIPI设备号</p>
</td>
</tr>
<tr id="row3197mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3199mcpsimp"><a name="p3199mcpsimp"></a><a name="p3199mcpsimp"></a>fifo_fullerr</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3201mcpsimp"><a name="p3201mcpsimp"></a><a name="p3201mcpsimp"></a>FIFO溢出</p>
</td>
</tr>
<tr id="row3202mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3204mcpsimp"><a name="p3204mcpsimp"></a><a name="p3204mcpsimp"></a>lane0_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3206mcpsimp"><a name="p3206mcpsimp"></a><a name="p3206mcpsimp"></a>Lane0 FIFO溢出</p>
</td>
</tr>
<tr id="row3207mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3209mcpsimp"><a name="p3209mcpsimp"></a><a name="p3209mcpsimp"></a>lane1_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3211mcpsimp"><a name="p3211mcpsimp"></a><a name="p3211mcpsimp"></a>Lane1 FIFO溢出</p>
</td>
</tr>
<tr id="row3212mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3214mcpsimp"><a name="p3214mcpsimp"></a><a name="p3214mcpsimp"></a>lane2_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3216mcpsimp"><a name="p3216mcpsimp"></a><a name="p3216mcpsimp"></a>Lane2 FIFO溢出</p>
</td>
</tr>
<tr id="row3217mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3219mcpsimp"><a name="p3219mcpsimp"></a><a name="p3219mcpsimp"></a>lane3_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3221mcpsimp"><a name="p3221mcpsimp"></a><a name="p3221mcpsimp"></a>Lane3 FIFO溢出</p>
</td>
</tr>
<tr id="row3222mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3224mcpsimp"><a name="p3224mcpsimp"></a><a name="p3224mcpsimp"></a>lane4_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3226mcpsimp"><a name="p3226mcpsimp"></a><a name="p3226mcpsimp"></a>Lane4 FIFO溢出</p>
</td>
</tr>
<tr id="row3227mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3229mcpsimp"><a name="p3229mcpsimp"></a><a name="p3229mcpsimp"></a>lane5_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3231mcpsimp"><a name="p3231mcpsimp"></a><a name="p3231mcpsimp"></a>Lane5 FIFO溢出</p>
</td>
</tr>
<tr id="row3232mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3234mcpsimp"><a name="p3234mcpsimp"></a><a name="p3234mcpsimp"></a>lane6_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3236mcpsimp"><a name="p3236mcpsimp"></a><a name="p3236mcpsimp"></a>Lane6 FIFO溢出</p>
</td>
</tr>
<tr id="row3237mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3239mcpsimp"><a name="p3239mcpsimp"></a><a name="p3239mcpsimp"></a>lane7_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3241mcpsimp"><a name="p3241mcpsimp"></a><a name="p3241mcpsimp"></a>Lane7 FIFO溢出</p>
</td>
</tr>
<tr id="row1519215114364"><td class="cellrowborder" rowspan="3" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p7192121173616"><a name="p7192121173616"></a><a name="p7192121173616"></a>mipi dbg info</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p1019221110365"><a name="p1019221110365"></a><a name="p1019221110365"></a>phyno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p619261113365"><a name="p619261113365"></a><a name="p619261113365"></a>MIPI PHY编号</p>
</td>
</tr>
<tr id="row444862215369"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p5449102293611"><a name="p5449102293611"></a><a name="p5449102293611"></a>skew_len0</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p204491222193616"><a name="p204491222193616"></a><a name="p204491222193616"></a>skew_len0 信息，非零时显示</p>
</td>
</tr>
<tr id="row9544836143617"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p454473673616"><a name="p454473673616"></a><a name="p454473673616"></a>skew_len1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18545183663613"><a name="p18545183663613"></a><a name="p18545183663613"></a>skew_len1 信息，非零时显示</p>
</td>
</tr>
</tbody>
</table>

### MIPI\_RX Proc信息（Hi3516CV610）<a name="ZH-CN_TOPIC_0000001796929482"></a>

```
Module: [MIPI_RX], Build Time[Jan 15 2024, 18:12:16]

-------------------------------------------------------lane_mode--------------------------------------------------------
lane_mode        :4          |                             |                             |                             |
-------------------------------------------------------port_attr--------------------------------------------------------
port_id          :0          |mipirx_work_mode :mipi       |data_rate        :x1         |mipirx_data_type :raw_12     |
img_rect_x       :0          |img_rect_y       :0          |img_width        :1920       |img_height       :1080       |
lane_id          :0,1,-1,-1  |wdr_mode         :DOL        |ext_dt_1         :0x2c       |ext_dt_width_1   :12         |
ext_dt_2         :0x2c       |ext_dt_width_2   :12         |ext_dt_3         :0x2c       |ext_dt_width_3   :12         |
sync_mode        :SOF        |data_endian      :BIG        |sync_code_endian :BIG        |                             |
wdr_type         :none       |L0_VC0_scode_0   :0x2        |L0_VC0_scode_1   :0x3        |L0_VC0_scode_2   :0x0        |
L0_VC0_scode_3   :0x1        |L0_VC1_scode_0   :0x2        |L0_VC1_scode_1   :0x3        |L0_VC1_scode_2   :0x0        |
L0_VC1_scode_3   :0x1        |L1_VC0_scode_0   :0x12       |L1_VC0_scode_1   :0x13       |L1_VC0_scode_2   :0x10       |
L1_VC0_scode_3   :0x11       |L1_VC1_scode_0   :0x12       |L1_VC1_scode_1   :0x13       |L1_VC1_scode_2   :0x10       |
L1_VC1_scode_3   :0x11       |L2_VC0_scode_0   :0x6        |L2_VC0_scode_1   :0x7        |L2_VC0_scode_2   :0x4        |
L2_VC0_scode_3   :0x5        |L2_VC1_scode_0   :0x6        |L2_VC1_scode_1   :0x7        |L2_VC1_scode_2   :0x4        |
L2_VC1_scode_3   :0x5        |L3_VC0_scode_0   :0x16       |L3_VC0_scode_1   :0x17       |L3_VC0_scode_2   :0x14       |
L3_VC0_scode_3   :0x15       |L3_VC1_scode_0   :0x16       |L3_VC1_scode_1   :0x17       |L3_VC1_scode_2   :0x14       |
L3_VC1_scode_3   :0x15       |                             |                             |                             |
-------------------------------------------------------clk_state--------------------------------------------------------
sensor_clk       :1          |mipi_clk         :1          |                             |                             |
--------------------------------------------------------phy_info--------------------------------------------------------
phy_id           :0          |phy_en           :1          |                             |                             |
phy_d0_term_en   :1          |phy_d1_term_en   :1          |phy_d2_term_en   :0          |phy_d3_term_en   :0          |
lane0_en         :1          |lane1_en         :1          |lane2_en         :0          |lane3_en         :0          |
lane0_map        :0x0        |lane1_map        :0x1        |lane2_map        :0x2        |lane3_map        :0x3        |
cil_d0_cur_stat  :HS_LP00    |cil_d0_nxt_stat  :HS_LP00    |cil_d1_cur_stat  :HS_LP00    |cil_d1_nxt_stat  :HS_LP00    |
cil_d2_cur_stat  :IDLE       |cil_d2_nxt_stat  :IDLE       |cil_d3_cur_stat  :IDLE       |cil_d3_nxt_stat  :IDLE       |
cil_clk_cur_stat :HS_LP00    |cil_clk_nxt_stat :HS_LP00    |cil_clk2_cur_stat:LP11       |cil_clk2_nxt_stat:LP11       |
------------------------------------------------------data_detect-------------------------------------------------------
phy_id           :0          |freq_measure     :40MHz      |                             |                             |
lane0_data       :0x8d       |lane1_data       :0x16       |lane2_data       :0x0        |lane3_data       :0x0        |
mipi_ph_d0       :0x2b       |mipi_ph_d1       :0x88       |mipi_ph_d2       :0x0        |mipi_ph_d3       :0x0        |
mipi_data0       :0x16       |mipi_data1       :0x15       |mipi_data2       :0x0        |mipi_data3       :0x0        |
mipi_vc0_w       :1920       |mipi_vc0_h       :1080       |mipi_vc1_w       :1920       |mipi_vc1_h       :1080       |
mipi_vc2_w       :0          |mipi_vc2_h       :0          |mipi_vc3_w       :0          |mipi_vc3_h       :0          |
lvds_data0       :0x0        |lvds_data1       :0x0        |lvds_data2       :0x0        |lvds_data3       :0x0        |
lvds_l0_width    :0          |lvds_l0_height   :0          |lvds_l1_width    :0          |lvds_l1_height   :0          |
lvds_l2_width    :0          |lvds_l2_height   :0          |lvds_l3_width    :0          |lvds_l3_height   :0          |
lvds_vc0_w       :0          |lvds_vc0_h       :0          |lvds_vc1_w       :0          |lvds_vc1_h       :0          |
lvds_vc2_w       :0          |lvds_vc2_h       :0          |lvds_vc3_w       :0          |lvds_vc3_h       :0          |
lvds_l02_pix_num :0          |lvds_l13_pix_num :0 
------------------------------------------------------phy_err_irq-------------------------------------------------------
phy_id           :0          |                             |                             |                             |
clk_fsm_tmout    :0x0        |clk_fsm_escape   :0x0        |d0_fsm_tmout     :0x0        |d1_fsm_tmout     :0x0        |
d2_fsm_tmout     :0x0        |d3_fsm_tmout     :0x0        |d0_err_escape    :0x0        |d1_err_escape    :0x0        |
d2_err_escape    :0x0        |d3_err_escape    :0x0        |                             |                             |
--------------------------------------------------------mipi_err--------------------------------------------------------
vc0_crc_err      :0x0        |vc1_crc_err      :0x0        |vc2_crc_err      :0x0        |vc3_crc_err      :0x0        |
vc0_ecc_err      :0x0        |vc1_ecc_err      :0x0        |vc2_ecc_err      :0x0        |vc3_ecc_err      :0x0        |
vc0_frm_num_err  :0x0        |vc1_frm_num_err  :0x0        |vc2_frm_num_err  :0x0        |vc3_frm_num_err  :0x0        |
vc0_frm_mismatch :0x0        |vc1_frm_mismatch :0x0        |vc2_frm_mismatch :0x0        |vc3_frm_mismatch :0x0        |
vsync_cnt        :0xe        |rd_data_fifo_err :0x2        |wr_data_fifo_err :0x12f9e    |rd_cmd_fifo_err  :0x3        |
wr_cmd_fifo_err  :0x0        |data_fifo_n_emt  :0x12f5c    |cmd_fifo_n_emt   :0x0        |                             |
--------------------------------------------------------lvds_err--------------------------------------------------------
rd_fifo_err_lk0  :0x0        |wr_fifo_err_lk0  :0x0        |rd_fifo_err_lk1  :0x0        |wr_fifo_err_lk1  :0x0        |
lane0_sync_err   :0x0        |lane1_sync_err   :0x0        |lane2_sync_err   :0x0        |lane3_sync_err   :0x0        |
vsync_cnt        :0x0        |                             |                             |                             |
-------------------------------------------------------align_err--------------------------------------------------------
fifo_ovfl        :0x0        |lane0_fifo_ovfl  :0x0        |lane1_fifo_ovfl  :0x0        |lane2_fifo_ovfl  :0x0        |
lane3_fifo_ovfl  :0x0        |                             |                             |                             |
-------------------------------------------------------diagnosis--------------------------------------------------------
```

【参数说明】

<a name="table2687mcpsimp"></a>
<table><thead align="left"><tr id="row2693mcpsimp"><th class="cellrowborder" colspan="2" valign="top" id="mcps1.1.4.1.1"><p id="p2695mcpsimp"><a name="p2695mcpsimp"></a><a name="p2695mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.1.4.1.2"><p id="p2697mcpsimp"><a name="p2697mcpsimp"></a><a name="p2697mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2699mcpsimp"><td class="cellrowborder" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2701mcpsimp"><a name="p2701mcpsimp"></a><a name="p2701mcpsimp"></a>lane_mode</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2703mcpsimp"><a name="p2703mcpsimp"></a><a name="p2703mcpsimp"></a>lane_mode</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2705mcpsimp"><a name="p2705mcpsimp"></a><a name="p2705mcpsimp"></a>MIPI_RX的lane分布模式</p>
</td>
</tr>
<tr id="row2711mcpsimp"><td class="cellrowborder" rowspan="52" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p2713mcpsimp"><a name="p2713mcpsimp"></a><a name="p2713mcpsimp"></a>port_attr</p>
<p id="p193297651013"><a name="p193297651013"></a><a name="p193297651013"></a></p>
<p id="p347581117106"><a name="p347581117106"></a><a name="p347581117106"></a></p>
<p id="p673512181261"><a name="p673512181261"></a><a name="p673512181261"></a></p>
<p id="p1415885273013"><a name="p1415885273013"></a><a name="p1415885273013"></a></p>
<p id="p2204258173016"><a name="p2204258173016"></a><a name="p2204258173016"></a></p>
<p id="p1484228318"><a name="p1484228318"></a><a name="p1484228318"></a></p>
<p id="p17998115153118"><a name="p17998115153118"></a><a name="p17998115153118"></a></p>
<p id="p151701692319"><a name="p151701692319"></a><a name="p151701692319"></a></p>
<p id="p1523664512819"><a name="p1523664512819"></a><a name="p1523664512819"></a></p>
<p id="p6522165014283"><a name="p6522165014283"></a><a name="p6522165014283"></a></p>
<p id="p18451735142910"><a name="p18451735142910"></a><a name="p18451735142910"></a></p>
<p id="p1785514389297"><a name="p1785514389297"></a><a name="p1785514389297"></a></p>
<p id="p6427104216293"><a name="p6427104216293"></a><a name="p6427104216293"></a></p>
<p id="p1830274510294"><a name="p1830274510294"></a><a name="p1830274510294"></a></p>
<p id="p3584203012318"><a name="p3584203012318"></a><a name="p3584203012318"></a></p>
<p id="p1318943353118"><a name="p1318943353118"></a><a name="p1318943353118"></a></p>
<p id="p184011136113118"><a name="p184011136113118"></a><a name="p184011136113118"></a></p>
<p id="p1997610243320"><a name="p1997610243320"></a><a name="p1997610243320"></a></p>
<p id="p6314431103216"><a name="p6314431103216"></a><a name="p6314431103216"></a></p>
<p id="p59204349329"><a name="p59204349329"></a><a name="p59204349329"></a></p>
<p id="p10395183723211"><a name="p10395183723211"></a><a name="p10395183723211"></a></p>
<p id="p1729922963313"><a name="p1729922963313"></a><a name="p1729922963313"></a></p>
<p id="p6820143193311"><a name="p6820143193311"></a><a name="p6820143193311"></a></p>
<p id="p125349340330"><a name="p125349340330"></a><a name="p125349340330"></a></p>
<p id="p17961164417334"><a name="p17961164417334"></a><a name="p17961164417334"></a></p>
<p id="p6256104218334"><a name="p6256104218334"></a><a name="p6256104218334"></a></p>
<p id="p116875399332"><a name="p116875399332"></a><a name="p116875399332"></a></p>
<p id="p74201737103314"><a name="p74201737103314"></a><a name="p74201737103314"></a></p>
<p id="p15460122893210"><a name="p15460122893210"></a><a name="p15460122893210"></a></p>
<p id="p24702197346"><a name="p24702197346"></a><a name="p24702197346"></a></p>
<p id="p411617231340"><a name="p411617231340"></a><a name="p411617231340"></a></p>
<p id="p2605112553417"><a name="p2605112553417"></a><a name="p2605112553417"></a></p>
<p id="p1522212863411"><a name="p1522212863411"></a><a name="p1522212863411"></a></p>
<p id="p1784014712348"><a name="p1784014712348"></a><a name="p1784014712348"></a></p>
<p id="p10341205812345"><a name="p10341205812345"></a><a name="p10341205812345"></a></p>
<p id="p48189517344"><a name="p48189517344"></a><a name="p48189517344"></a></p>
<p id="p145421554193417"><a name="p145421554193417"></a><a name="p145421554193417"></a></p>
<p id="p79435212350"><a name="p79435212350"></a><a name="p79435212350"></a></p>
<p id="p13441125113510"><a name="p13441125113510"></a><a name="p13441125113510"></a></p>
<p id="p48871386311"><a name="p48871386311"></a><a name="p48871386311"></a></p>
<p id="p437718387359"><a name="p437718387359"></a><a name="p437718387359"></a></p>
<p id="p178711411351"><a name="p178711411351"></a><a name="p178711411351"></a></p>
<p id="p19747143103515"><a name="p19747143103515"></a><a name="p19747143103515"></a></p>
<p id="p12657204603510"><a name="p12657204603510"></a><a name="p12657204603510"></a></p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p2715mcpsimp"><a name="p2715mcpsimp"></a><a name="p2715mcpsimp"></a>port_id</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2717mcpsimp"><a name="p2717mcpsimp"></a><a name="p2717mcpsimp"></a>MIPI设备号</p>
</td>
</tr>
<tr id="row2718mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2720mcpsimp"><a name="p2720mcpsimp"></a><a name="p2720mcpsimp"></a>work_mode</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2722mcpsimp"><a name="p2722mcpsimp"></a><a name="p2722mcpsimp"></a>MIPI设备工作模式：LVDS/MIPI等模式</p>
</td>
</tr>
<tr id="row2723mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2725mcpsimp"><a name="p2725mcpsimp"></a><a name="p2725mcpsimp"></a>data_rate</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2727mcpsimp"><a name="p2727mcpsimp"></a><a name="p2727mcpsimp"></a>MIPI_RX的速率。</p>
</td>
</tr>
<tr id="row2728mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2730mcpsimp"><a name="p2730mcpsimp"></a><a name="p2730mcpsimp"></a>data_type</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2732mcpsimp"><a name="p2732mcpsimp"></a><a name="p2732mcpsimp"></a>数据类型：RAW8 / RAW10/ RAW12/ RAW14 bit等类型</p>
</td>
</tr>
<tr id="row2746mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2748mcpsimp"><a name="p2748mcpsimp"></a><a name="p2748mcpsimp"></a>img_rect_x</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2750mcpsimp"><a name="p2750mcpsimp"></a><a name="p2750mcpsimp"></a>Crop图像起始X</p>
</td>
</tr>
<tr id="row2751mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2753mcpsimp"><a name="p2753mcpsimp"></a><a name="p2753mcpsimp"></a>img_rect_y</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2755mcpsimp"><a name="p2755mcpsimp"></a><a name="p2755mcpsimp"></a>Crop图像起始Y</p>
</td>
</tr>
<tr id="row2756mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2758mcpsimp"><a name="p2758mcpsimp"></a><a name="p2758mcpsimp"></a>img_width</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2760mcpsimp"><a name="p2760mcpsimp"></a><a name="p2760mcpsimp"></a>Crop图像宽度</p>
</td>
</tr>
<tr id="row2761mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2763mcpsimp"><a name="p2763mcpsimp"></a><a name="p2763mcpsimp"></a>img_height</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2765mcpsimp"><a name="p2765mcpsimp"></a><a name="p2765mcpsimp"></a>Crop图像高度</p>
</td>
</tr>
<tr id="row332912613103"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1232917631017"><a name="p1232917631017"></a><a name="p1232917631017"></a>lane_id</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p73291621018"><a name="p73291621018"></a><a name="p73291621018"></a>Lane ID</p>
</td>
</tr>
<tr id="row15475171191016"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p047511181020"><a name="p047511181020"></a><a name="p047511181020"></a>wdr_mode （仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p0916171351713"><a name="p0916171351713"></a><a name="p0916171351713"></a>WDR模式：</p>
<a name="ul6916191311176"></a><a name="ul6916191311176"></a><ul id="ul6916191311176"><li>none：非WDR模式</li><li>VC：使用VC（Virtual Channel）来区分长/短曝光数据</li><li>DT：使用DT（Data Type）来区分长/短曝光数据</li><li>DOL：DOL宽动态传输格式</li></ul>
</td>
</tr>
<tr id="row87357181266"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2735161819263"><a name="p2735161819263"></a><a name="p2735161819263"></a>ext_dt_1（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p197351418112612"><a name="p197351418112612"></a><a name="p197351418112612"></a>对应扩展Data Type1的值</p>
</td>
</tr>
<tr id="row201588527302"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p191581952123013"><a name="p191581952123013"></a><a name="p191581952123013"></a>ext_dt_width_1（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1215875223012"><a name="p1215875223012"></a><a name="p1215875223012"></a>对应扩展Data Type1输入数据的位宽</p>
</td>
</tr>
<tr id="row1520415811304"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p20204135863012"><a name="p20204135863012"></a><a name="p20204135863012"></a>ext_dt_2（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p6204175853015"><a name="p6204175853015"></a><a name="p6204175853015"></a>对应扩展Data Type2的值</p>
</td>
</tr>
<tr id="row64848243115"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p448472193115"><a name="p448472193115"></a><a name="p448472193115"></a>ext_dt_width_2（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p06041038104915"><a name="p06041038104915"></a><a name="p06041038104915"></a>对应扩展Data Type2输入数据的位宽</p>
</td>
</tr>
<tr id="row2998135133113"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p119981059318"><a name="p119981059318"></a><a name="p119981059318"></a>ext_dt_3（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2998165143117"><a name="p2998165143117"></a><a name="p2998165143117"></a>对应扩展Data Type3的值</p>
</td>
</tr>
<tr id="row201707973115"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1817017917319"><a name="p1817017917319"></a><a name="p1817017917319"></a>ext_dt_width_3（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1496116394496"><a name="p1496116394496"></a><a name="p1496116394496"></a>对应扩展Data Type3输入数据的位宽</p>
</td>
</tr>
<tr id="row6236184517282"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p102361452288"><a name="p102361452288"></a><a name="p102361452288"></a>sync_mode（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1823615455286"><a name="p1823615455286"></a><a name="p1823615455286"></a>LVDS同步方式，分为SOF和SAV</p>
</td>
</tr>
<tr id="row65229509283"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16522175022813"><a name="p16522175022813"></a><a name="p16522175022813"></a>data_endian（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p44182465115"><a name="p44182465115"></a><a name="p44182465115"></a>data比特位大小端，分为BIG（大端）和LITTLE（小端）</p>
</td>
</tr>
<tr id="row188453358292"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1684663552920"><a name="p1684663552920"></a><a name="p1684663552920"></a>sync_code_endian（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1184617354298"><a name="p1184617354298"></a><a name="p1184617354298"></a>同步码比特位大小端，分为BIG（大端）和LITTLE（小端）</p>
</td>
</tr>
<tr id="row185517383299"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p128555386293"><a name="p128555386293"></a><a name="p128555386293"></a>wdr_type（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1385518381297"><a name="p1385518381297"></a><a name="p1385518381297"></a>WDR模式：</p>
<a name="ul5400628125416"></a><a name="ul5400628125416"></a><ul id="ul5400628125416"><li>none：非WDR模式</li><li>IND_SOF：使用独立的SOF/EOF来区分长/短曝光帧</li><li>SHARE_SOF：长/短曝光帧共用一对SOF和EOF</li><li>DOL_4TH：4个字段的同步码，使用独立的SAV-EAV来区分长/短曝光帧</li><li>DOL_HCONN：长/短曝光帧共用一对SAV-EAV，长/短曝光帧之间使用消隐区来区分</li><li>DOL_5TH：5个字段的同步码，第5个字段标识长/短帧</li></ul>
</td>
</tr>
<tr id="row15427942112912"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1042813422291"><a name="p1042813422291"></a><a name="p1042813422291"></a>L0_VC0_scode_0（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p64281042192918"><a name="p64281042192918"></a><a name="p64281042192918"></a>Lane 0的VC0的SOF或invalid SAV同步码</p>
</td>
</tr>
<tr id="row153021045132920"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p183021945172917"><a name="p183021945172917"></a><a name="p183021945172917"></a>L0_VC0_scode_1（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p5302845122912"><a name="p5302845122912"></a><a name="p5302845122912"></a>Lane 0的VC0的EOF或invalid EAV同步码</p>
</td>
</tr>
<tr id="row4583193018316"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p12584173013115"><a name="p12584173013115"></a><a name="p12584173013115"></a>L0_VC0_scode_2（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18584183010316"><a name="p18584183010316"></a><a name="p18584183010316"></a>Lane 0的VC0的SOL或valid SAV同步码</p>
</td>
</tr>
<tr id="row51891733173111"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p118903318311"><a name="p118903318311"></a><a name="p118903318311"></a>L0_VC0_scode_3（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p21906333311"><a name="p21906333311"></a><a name="p21906333311"></a>Lane 0的VC0的EOL或valid EAV同步码</p>
</td>
</tr>
<tr id="row11401153633116"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1040183653111"><a name="p1040183653111"></a><a name="p1040183653111"></a>L0_VC1_scode_0（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p140113619315"><a name="p140113619315"></a><a name="p140113619315"></a>Lane 0的VC1的SOF或invalid SAV同步码</p>
</td>
</tr>
<tr id="row1097642473213"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p12976152412328"><a name="p12976152412328"></a><a name="p12976152412328"></a>L0_VC1_scode_1（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p179761424133211"><a name="p179761424133211"></a><a name="p179761424133211"></a>Lane 0的VC1的EOF或invalid EAV同步码</p>
</td>
</tr>
<tr id="row1231419314320"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p131453115321"><a name="p131453115321"></a><a name="p131453115321"></a>L0_VC1_scode_2（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p131411317322"><a name="p131411317322"></a><a name="p131411317322"></a>Lane 0的VC1的SOL或valid SAV同步码</p>
</td>
</tr>
<tr id="row1392013419324"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p9920113418323"><a name="p9920113418323"></a><a name="p9920113418323"></a>L0_VC1_scode_3（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p13920173473220"><a name="p13920173473220"></a><a name="p13920173473220"></a>Lane 0的VC1的EOL或valid EAV同步码</p>
</td>
</tr>
<tr id="row6395113703220"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p83951937153220"><a name="p83951937153220"></a><a name="p83951937153220"></a>L1_VC0_scode_0（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2396123713218"><a name="p2396123713218"></a><a name="p2396123713218"></a>Lane 1的VC0的SOF或invalid SAV同步码</p>
</td>
</tr>
<tr id="row12299142913319"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p429912297337"><a name="p429912297337"></a><a name="p429912297337"></a>L1_VC0_scode_1（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1529922923317"><a name="p1529922923317"></a><a name="p1529922923317"></a>Lane 1的VC0的EOF或invalid EAV同步码</p>
</td>
</tr>
<tr id="row1582043103310"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1682063183318"><a name="p1682063183318"></a><a name="p1682063183318"></a>L1_VC0_scode_2（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p188206318339"><a name="p188206318339"></a><a name="p188206318339"></a>Lane 1的VC0的SOL或valid SAV同步码</p>
</td>
</tr>
<tr id="row45343349334"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p453493493319"><a name="p453493493319"></a><a name="p453493493319"></a>L1_VC0_scode_3（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p653473414337"><a name="p653473414337"></a><a name="p653473414337"></a>Lane 1的VC0的EOL或valid EAV同步码</p>
</td>
</tr>
<tr id="row29611044193311"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1996116441337"><a name="p1996116441337"></a><a name="p1996116441337"></a>L1_VC1_scode_0（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1996134433318"><a name="p1996134433318"></a><a name="p1996134433318"></a>Lane 1的VC1的SOF或invalid SAV同步码</p>
</td>
</tr>
<tr id="row112553426338"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p162561142133319"><a name="p162561142133319"></a><a name="p162561142133319"></a>L1_VC1_scode_1（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p172566421338"><a name="p172566421338"></a><a name="p172566421338"></a>Lane 1的VC1的EOF或invalid EAV同步码</p>
</td>
</tr>
<tr id="row3687239133312"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p17687139193317"><a name="p17687139193317"></a><a name="p17687139193317"></a>L1_VC1_scode_2（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p136871739103318"><a name="p136871739103318"></a><a name="p136871739103318"></a>Lane 1的VC1的SOL或valid SAV同步码</p>
</td>
</tr>
<tr id="row941919374335"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p542053743316"><a name="p542053743316"></a><a name="p542053743316"></a>L1_VC1_scode_3（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18420113712337"><a name="p18420113712337"></a><a name="p18420113712337"></a>Lane 1的VC1的EOL或valid EAV同步码</p>
</td>
</tr>
<tr id="row154601528123216"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p446012286323"><a name="p446012286323"></a><a name="p446012286323"></a>L2_VC0_scode_0（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p7461228183214"><a name="p7461228183214"></a><a name="p7461228183214"></a>Lane 2的VC0的SOF或invalid SAV同步码</p>
</td>
</tr>
<tr id="row44695198341"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p11470161917348"><a name="p11470161917348"></a><a name="p11470161917348"></a>L2_VC0_scode_1（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p24701919203419"><a name="p24701919203419"></a><a name="p24701919203419"></a>Lane 2的VC0的EOF或invalid EAV同步码</p>
</td>
</tr>
<tr id="row1011632314341"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1211692373417"><a name="p1211692373417"></a><a name="p1211692373417"></a>L2_VC0_scode_2（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p6116223123417"><a name="p6116223123417"></a><a name="p6116223123417"></a>Lane 2的VC0的SOL或valid SAV同步码</p>
</td>
</tr>
<tr id="row1605162593410"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1060516259348"><a name="p1060516259348"></a><a name="p1060516259348"></a>L2_VC0_scode_3（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15606625193416"><a name="p15606625193416"></a><a name="p15606625193416"></a>Lane 2的VC0的EOL或valid EAV同步码</p>
</td>
</tr>
<tr id="row6222162816349"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p6222162853412"><a name="p6222162853412"></a><a name="p6222162853412"></a>L2_VC1_scode_0（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1822272810344"><a name="p1822272810344"></a><a name="p1822272810344"></a>Lane 2的VC1的SOF或invalid SAV同步码</p>
</td>
</tr>
<tr id="row2084010471345"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1484012479347"><a name="p1484012479347"></a><a name="p1484012479347"></a>L2_VC1_scode_1（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p14840164763410"><a name="p14840164763410"></a><a name="p14840164763410"></a>Lane 2的VC1的EOF或invalid EAV同步码</p>
</td>
</tr>
<tr id="row63411958193415"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p13341205853418"><a name="p13341205853418"></a><a name="p13341205853418"></a>L2_VC1_scode_2（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18341165823419"><a name="p18341165823419"></a><a name="p18341165823419"></a>Lane 2的VC1的SOL或valid SAV同步码</p>
</td>
</tr>
<tr id="row11818551203411"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4818151173417"><a name="p4818151173417"></a><a name="p4818151173417"></a>L2_VC1_scode_3（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p108182513347"><a name="p108182513347"></a><a name="p108182513347"></a>Lane 2的VC1的EOL或valid EAV同步码</p>
</td>
</tr>
<tr id="row1354295453412"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p11542354123413"><a name="p11542354123413"></a><a name="p11542354123413"></a>L3_VC0_scode_0（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19542115463416"><a name="p19542115463416"></a><a name="p19542115463416"></a>Lane 3的VC0的SOF或invalid SAV同步码</p>
</td>
</tr>
<tr id="row1194302183510"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p994332118350"><a name="p994332118350"></a><a name="p994332118350"></a>L3_VC0_scode_1（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p139438214351"><a name="p139438214351"></a><a name="p139438214351"></a>Lane 3的VC0的EOF或invalid EAV同步码</p>
</td>
</tr>
<tr id="row19344425203517"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p193441825153516"><a name="p193441825153516"></a><a name="p193441825153516"></a>L3_VC0_scode_2（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1234442510356"><a name="p1234442510356"></a><a name="p1234442510356"></a>Lane 3的VC0的SOL或valid SAV同步码</p>
</td>
</tr>
<tr id="row4887203873116"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2887438193113"><a name="p2887438193113"></a><a name="p2887438193113"></a>L3_VC0_scode_3（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p188873823110"><a name="p188873823110"></a><a name="p188873823110"></a>Lane 3的VC0的EOL或valid EAV同步码</p>
</td>
</tr>
<tr id="row18377193815358"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19377103814359"><a name="p19377103814359"></a><a name="p19377103814359"></a>L3_VC1_scode_0（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p203771338163510"><a name="p203771338163510"></a><a name="p203771338163510"></a>Lane 3的VC1的SOF或invalid SAV同步码</p>
</td>
</tr>
<tr id="row158713413355"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p14871841193517"><a name="p14871841193517"></a><a name="p14871841193517"></a>L3_VC1_scode_1（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1487124117357"><a name="p1487124117357"></a><a name="p1487124117357"></a>Lane 3的VC1的EOF或invalid EAV同步码</p>
</td>
</tr>
<tr id="row1674754343516"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p6747443163515"><a name="p6747443163515"></a><a name="p6747443163515"></a>L3_VC1_scode_2（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p6747134343511"><a name="p6747134343511"></a><a name="p6747134343511"></a>Lane 3的VC1的SOL或valid SAV同步码</p>
</td>
</tr>
<tr id="row19657184643511"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p5657746193518"><a name="p5657746193518"></a><a name="p5657746193518"></a>L3_VC1_scode_3（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1658134613514"><a name="p1658134613514"></a><a name="p1658134613514"></a>Lane 3的VC1的EOL或valid EAV同步码</p>
</td>
</tr>
<tr id="row1272141414329"><td class="cellrowborder" rowspan="2" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p12920383326"><a name="p12920383326"></a><a name="p12920383326"></a>clk_state</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p182731714173219"><a name="p182731714173219"></a><a name="p182731714173219"></a>sensor_clk</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p13273111403214"><a name="p13273111403214"></a><a name="p13273111403214"></a>sensor时钟状态，0表示关闭，1表示开启</p>
</td>
</tr>
<tr id="row1098531723220"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p7985201753218"><a name="p7985201753218"></a><a name="p7985201753218"></a>mipi_clk</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p370612153125"><a name="p370612153125"></a><a name="p370612153125"></a>MIPI时钟状态，0表示关闭，1表示开启</p>
</td>
</tr>
<tr id="row193975133217"><td class="cellrowborder" rowspan="26" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p173975143211"><a name="p173975143211"></a><a name="p173975143211"></a>phy_info</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p143935111328"><a name="p143935111328"></a><a name="p143935111328"></a>phy_id</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p1139125173215"><a name="p1139125173215"></a><a name="p1139125173215"></a>PHY ID序号</p>
</td>
</tr>
<tr id="row1442313853312"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p142303811339"><a name="p142303811339"></a><a name="p142303811339"></a>phy_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p842317385335"><a name="p842317385335"></a><a name="p842317385335"></a>phy 状态，0表示关闭，1表示开启</p>
</td>
</tr>
<tr id="row07591241143316"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p575944103310"><a name="p575944103310"></a><a name="p575944103310"></a>phy_d0_term_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1275994113339"><a name="p1275994113339"></a><a name="p1275994113339"></a>Lane 0终接匹配阻抗，0表示关闭，1表示打开</p>
</td>
</tr>
<tr id="row123531746103314"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2353124618336"><a name="p2353124618336"></a><a name="p2353124618336"></a>phy_d1_term_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p035364615331"><a name="p035364615331"></a><a name="p035364615331"></a>Lane 1终接匹配阻抗，0表示关闭，1表示打开</p>
</td>
</tr>
<tr id="row6231115118337"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p172311351193319"><a name="p172311351193319"></a><a name="p172311351193319"></a>phy_d2_term_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1123175143315"><a name="p1123175143315"></a><a name="p1123175143315"></a>Lane 2终接匹配阻抗，0表示关闭，1表示打开</p>
</td>
</tr>
<tr id="row20565105433316"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1156585433313"><a name="p1156585433313"></a><a name="p1156585433313"></a>phy_d3_term_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p85651454123319"><a name="p85651454123319"></a><a name="p85651454123319"></a>Lane 3终接匹配阻抗，0表示关闭，1表示打开</p>
</td>
</tr>
<tr id="row18277658193317"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p82779584336"><a name="p82779584336"></a><a name="p82779584336"></a>lane0_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1327719588339"><a name="p1327719588339"></a><a name="p1327719588339"></a>Lane 0工作使能，0表示关闭，1表示开启</p>
</td>
</tr>
<tr id="row14887121153416"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p13888711345"><a name="p13888711345"></a><a name="p13888711345"></a>lane1_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15888511349"><a name="p15888511349"></a><a name="p15888511349"></a>Lane 1工作使能，0表示关闭，1表示开启</p>
</td>
</tr>
<tr id="row13484107183420"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p84844723416"><a name="p84844723416"></a><a name="p84844723416"></a>lane2_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p44845773415"><a name="p44845773415"></a><a name="p44845773415"></a>Lane 2工作使能，0表示关闭，1表示开启</p>
</td>
</tr>
<tr id="row1679921016342"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19799610203416"><a name="p19799610203416"></a><a name="p19799610203416"></a>lane3_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1179911102347"><a name="p1179911102347"></a><a name="p1179911102347"></a>Lane 3工作使能，0表示关闭，1表示开启</p>
</td>
</tr>
<tr id="row7109101416347"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p101101214193410"><a name="p101101214193410"></a><a name="p101101214193410"></a>lane0_map</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19110131418343"><a name="p19110131418343"></a><a name="p19110131418343"></a>连接到Lane 0的Sensor的通道号</p>
</td>
</tr>
<tr id="row833217103411"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p03341716348"><a name="p03341716348"></a><a name="p03341716348"></a>lane1_map</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p8331517183416"><a name="p8331517183416"></a><a name="p8331517183416"></a>连接到Lane 1的Sensor的通道号</p>
</td>
</tr>
<tr id="row381032119349"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p118100211345"><a name="p118100211345"></a><a name="p118100211345"></a>lane2_map</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p781062119344"><a name="p781062119344"></a><a name="p781062119344"></a>连接到Lane 2的Sensor的通道号</p>
</td>
</tr>
<tr id="row64736273340"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p12473162703414"><a name="p12473162703414"></a><a name="p12473162703414"></a>lane3_map</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2047313270349"><a name="p2047313270349"></a><a name="p2047313270349"></a>连接到Lane 3的Sensor的通道号</p>
</td>
</tr>
<tr id="row14570103023418"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p05700304345"><a name="p05700304345"></a><a name="p05700304345"></a>cil_d0_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p10570133016343"><a name="p10570133016343"></a><a name="p10570133016343"></a>Lane 0 FSM当前的状态</p>
</td>
</tr>
<tr id="row91238491096"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p51231249391"><a name="p51231249391"></a><a name="p51231249391"></a>cil_d0_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p141230491890"><a name="p141230491890"></a><a name="p141230491890"></a>Lane 0 FSM的下一个状态</p>
</td>
</tr>
<tr id="row32402526919"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p172412052996"><a name="p172412052996"></a><a name="p172412052996"></a>cil_d1_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p5241052799"><a name="p5241052799"></a><a name="p5241052799"></a>Lane 1 FSM当前的状态</p>
</td>
</tr>
<tr id="row171295510915"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16712165520916"><a name="p16712165520916"></a><a name="p16712165520916"></a>cil_d1_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1371211551497"><a name="p1371211551497"></a><a name="p1371211551497"></a>Lane 1 FSM的下一个状态</p>
</td>
</tr>
<tr id="row187610581698"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p108760581199"><a name="p108760581199"></a><a name="p108760581199"></a>cil_d2_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p128767588917"><a name="p128767588917"></a><a name="p128767588917"></a>Lane 2 FSM当前的状态</p>
</td>
</tr>
<tr id="row525317271015"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p825319212104"><a name="p825319212104"></a><a name="p825319212104"></a>cil_d2_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1325315251011"><a name="p1325315251011"></a><a name="p1325315251011"></a>Lane 2 FSM的下一个状态</p>
</td>
</tr>
<tr id="row12833531011"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p20283165171017"><a name="p20283165171017"></a><a name="p20283165171017"></a>cil_d3_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1928317511104"><a name="p1928317511104"></a><a name="p1928317511104"></a>Lane 3 FSM当前的状态</p>
</td>
</tr>
<tr id="row18698629131010"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p10699152981017"><a name="p10699152981017"></a><a name="p10699152981017"></a>cil_d3_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1699172991014"><a name="p1699172991014"></a><a name="p1699172991014"></a>Lane 3 FSM的下一个状态</p>
</td>
</tr>
<tr id="row1857110327106"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2571193271012"><a name="p2571193271012"></a><a name="p2571193271012"></a>cil_clk_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p8571143214103"><a name="p8571143214103"></a><a name="p8571143214103"></a>clock 0 FSM当前的状态</p>
</td>
</tr>
<tr id="row539316436107"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p239354391012"><a name="p239354391012"></a><a name="p239354391012"></a>cil_clk_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1039384313101"><a name="p1039384313101"></a><a name="p1039384313101"></a>clock 0 FSM的下一个状态</p>
</td>
</tr>
<tr id="row1469412581114"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p669520582114"><a name="p669520582114"></a><a name="p669520582114"></a>cil_clk2_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p166951158191117"><a name="p166951158191117"></a><a name="p166951158191117"></a>clock 1 FSM当前的状态</p>
</td>
</tr>
<tr id="row457615210122"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3576162111213"><a name="p3576162111213"></a><a name="p3576162111213"></a>cil_clk2_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1757617210125"><a name="p1757617210125"></a><a name="p1757617210125"></a>clock 1 FSM的下一个状态</p>
</td>
</tr>
<tr id="row4465153021210"><td class="cellrowborder" rowspan="44" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p174650304126"><a name="p174650304126"></a><a name="p174650304126"></a>data_detect</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p94651330101216"><a name="p94651330101216"></a><a name="p94651330101216"></a>phy_id</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p17465143091216"><a name="p17465143091216"></a><a name="p17465143091216"></a>PHY ID序号</p>
</td>
</tr>
<tr id="row1838193414128"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1338113344129"><a name="p1338113344129"></a><a name="p1338113344129"></a>freq_measure</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1438117348120"><a name="p1438117348120"></a><a name="p1438117348120"></a>Data rate（MHz）</p>
</td>
</tr>
<tr id="row466953719122"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2066919374123"><a name="p2066919374123"></a><a name="p2066919374123"></a>lane0_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p666993751211"><a name="p666993751211"></a><a name="p666993751211"></a>PHY对应的Lane 0接收到的实时数据</p>
</td>
</tr>
<tr id="row1177824021212"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1677834018124"><a name="p1677834018124"></a><a name="p1677834018124"></a>lane1_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p157783406122"><a name="p157783406122"></a><a name="p157783406122"></a>PHY对应的Lane 1接收到的实时数据</p>
</td>
</tr>
<tr id="row22164245147"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p192165243147"><a name="p192165243147"></a><a name="p192165243147"></a>lane2_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p92167244144"><a name="p92167244144"></a><a name="p92167244144"></a>PHY对应的Lane 2接收到的实时数据</p>
</td>
</tr>
<tr id="row10813172617141"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18146269146"><a name="p18146269146"></a><a name="p18146269146"></a>lane3_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18814326161413"><a name="p18814326161413"></a><a name="p18814326161413"></a>PHY对应的Lane 3接收到的实时数据</p>
</td>
</tr>
<tr id="row88391246112818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p883974642814"><a name="p883974642814"></a><a name="p883974642814"></a>mipi_ph_d0（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1783911463287"><a name="p1783911463287"></a><a name="p1783911463287"></a>PHY对应的Lane 0检测到的MIPI帧的数据包头</p>
</td>
</tr>
<tr id="row181111651102817"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p161118518280"><a name="p161118518280"></a><a name="p161118518280"></a>mipi_ph_d1（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p311111516289"><a name="p311111516289"></a><a name="p311111516289"></a>PHY对应的Lane 1检测到的MIPI帧的数据包头</p>
</td>
</tr>
<tr id="row106741854162818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p56746541288"><a name="p56746541288"></a><a name="p56746541288"></a>mipi_ph_d2（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15674115442815"><a name="p15674115442815"></a><a name="p15674115442815"></a>PHY对应的Lane 2检测到的MIPI帧的数据包头</p>
</td>
</tr>
<tr id="row45971622113317"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p95974228331"><a name="p95974228331"></a><a name="p95974228331"></a>mipi_ph_d3（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p7597122283316"><a name="p7597122283316"></a><a name="p7597122283316"></a>PHY对应的Lane 3检测到的MIPI帧的数据包头</p>
</td>
</tr>
<tr id="row14690123123310"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p7690113117334"><a name="p7690113117334"></a><a name="p7690113117334"></a>mipi_data0（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p8690331143319"><a name="p8690331143319"></a><a name="p8690331143319"></a>PHY对应的Lane 0检测到的MIPI帧的实时数据</p>
</td>
</tr>
<tr id="row0139835123310"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19139133573320"><a name="p19139133573320"></a><a name="p19139133573320"></a>mipi_data1（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16139635173310"><a name="p16139635173310"></a><a name="p16139635173310"></a>PHY对应的Lane 1检测到的MIPI帧的实时数据</p>
</td>
</tr>
<tr id="row1107203953314"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1310713916332"><a name="p1310713916332"></a><a name="p1310713916332"></a>mipi_data2（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p810723920336"><a name="p810723920336"></a><a name="p810723920336"></a>PHY对应的Lane 2检测到的MIPI帧的实时数据</p>
</td>
</tr>
<tr id="row631121403418"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p23171483417"><a name="p23171483417"></a><a name="p23171483417"></a>mipi_data3（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p93171413342"><a name="p93171413342"></a><a name="p93171413342"></a>PHY对应的Lane 3检测到的MIPI帧的实时数据</p>
</td>
</tr>
<tr id="row4498151763417"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1449811712344"><a name="p1449811712344"></a><a name="p1449811712344"></a>mipi_vc0_w（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4498117173412"><a name="p4498117173412"></a><a name="p4498117173412"></a>MIPI控制器在VC0检测到的图像总宽度</p>
</td>
</tr>
<tr id="row7470134320444"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p24701431448"><a name="p24701431448"></a><a name="p24701431448"></a>mipi_vc0_h（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1947124314441"><a name="p1947124314441"></a><a name="p1947124314441"></a>MIPI控制器在VC0检测到的图像总高度</p>
</td>
</tr>
<tr id="row81202485445"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p6121134824414"><a name="p6121134824414"></a><a name="p6121134824414"></a>mipi_vc1_w（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4121154818448"><a name="p4121154818448"></a><a name="p4121154818448"></a>MIPI控制器在VC1检测到的图像总宽度</p>
</td>
</tr>
<tr id="row399961344911"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15999161313491"><a name="p15999161313491"></a><a name="p15999161313491"></a>mipi_vc1_h（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p14999113104915"><a name="p14999113104915"></a><a name="p14999113104915"></a>MIPI控制器在VC1检测到的图像总高度</p>
</td>
</tr>
<tr id="row48622204344"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p158621720173410"><a name="p158621720173410"></a><a name="p158621720173410"></a>mipi_vc2_w（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p586292033417"><a name="p586292033417"></a><a name="p586292033417"></a>MIPI控制器在VC2检测到的图像总宽度</p>
</td>
</tr>
<tr id="row1230035917529"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1830055985219"><a name="p1830055985219"></a><a name="p1830055985219"></a>mipi_vc2_h（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16300115995214"><a name="p16300115995214"></a><a name="p16300115995214"></a>MIPI控制器在VC2检测到的图像总高度</p>
</td>
</tr>
<tr id="row17244122175316"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p172451522534"><a name="p172451522534"></a><a name="p172451522534"></a>mipi_vc3_w（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p152457245315"><a name="p152457245315"></a><a name="p152457245315"></a>MIPI控制器在VC3检测到的图像总宽度</p>
</td>
</tr>
<tr id="row5424452532"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1842405165317"><a name="p1842405165317"></a><a name="p1842405165317"></a>mipi_vc3_h（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p242415145312"><a name="p242415145312"></a><a name="p242415145312"></a>MIPI控制器在VC3检测到的图像总高度</p>
</td>
</tr>
<tr id="row14464154353915"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1046484319392"><a name="p1046484319392"></a><a name="p1046484319392"></a>lvds_data0（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p746494393918"><a name="p746494393918"></a><a name="p746494393918"></a>PHY对应的Lane 0检测到的LVDS帧同步信号后的实时数据</p>
</td>
</tr>
<tr id="row15447143912"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1051472397"><a name="p1051472397"></a><a name="p1051472397"></a>lvds_data1（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1754473397"><a name="p1754473397"></a><a name="p1754473397"></a>PHY对应的Lane 1检测到的LVDS帧同步信号后的实时数据</p>
</td>
</tr>
<tr id="row75821649183919"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p258294910396"><a name="p258294910396"></a><a name="p258294910396"></a>lvds_data2（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p25821749173917"><a name="p25821749173917"></a><a name="p25821749173917"></a>PHY对应的Lane 2检测到的LVDS帧同步信号后的实时数据</p>
</td>
</tr>
<tr id="row114961520398"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1649675213910"><a name="p1649675213910"></a><a name="p1649675213910"></a>lvds_data3（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p9496252133916"><a name="p9496252133916"></a><a name="p9496252133916"></a>PHY对应的Lane 3检测到的LVDS帧同步信号后的实时数据</p>
</td>
</tr>
<tr id="row1728845520391"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1628814558397"><a name="p1628814558397"></a><a name="p1628814558397"></a>lvds_l0_width（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p202881955153914"><a name="p202881955153914"></a><a name="p202881955153914"></a>Lane 0上检测到的图像宽度</p>
</td>
</tr>
<tr id="row12913203694017"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1791343614011"><a name="p1791343614011"></a><a name="p1791343614011"></a>lvds_l0_height（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p209131736194014"><a name="p209131736194014"></a><a name="p209131736194014"></a>Lane 0上检测到的图像高度</p>
</td>
</tr>
<tr id="row169111739154011"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p209111939184015"><a name="p209111939184015"></a><a name="p209111939184015"></a>lvds_l1_width（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p10911839174014"><a name="p10911839174014"></a><a name="p10911839174014"></a>Lane 1上检测到的图像宽度</p>
</td>
</tr>
<tr id="row1949454234016"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p34951442114014"><a name="p34951442114014"></a><a name="p34951442114014"></a>lvds_l1_height（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19495642174011"><a name="p19495642174011"></a><a name="p19495642174011"></a>Lane 1上检测到的图像高度</p>
</td>
</tr>
<tr id="row1077545154018"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p477104513407"><a name="p477104513407"></a><a name="p477104513407"></a>lvds_l2_width（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18771145104019"><a name="p18771145104019"></a><a name="p18771145104019"></a>Lane 2上检测到的图像宽度</p>
</td>
</tr>
<tr id="row14596647154010"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1659694710403"><a name="p1659694710403"></a><a name="p1659694710403"></a>lvds_l2_height（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p8596164734018"><a name="p8596164734018"></a><a name="p8596164734018"></a>Lane 2上检测到的图像高度</p>
</td>
</tr>
<tr id="row79891649154018"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p998934917409"><a name="p998934917409"></a><a name="p998934917409"></a>lvds_l3_width（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p10989144994010"><a name="p10989144994010"></a><a name="p10989144994010"></a>Lane 3上检测到的图像宽度</p>
</td>
</tr>
<tr id="row19901253174015"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p490155364017"><a name="p490155364017"></a><a name="p490155364017"></a>lvds_l3_height（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p14908531406"><a name="p14908531406"></a><a name="p14908531406"></a>Lane 3上检测到的图像高度</p>
</td>
</tr>
<tr id="row17973855154013"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p697385516407"><a name="p697385516407"></a><a name="p697385516407"></a>lvds_vc0_w（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16973105519404"><a name="p16973105519404"></a><a name="p16973105519404"></a>控制器在VC0检测到的图像总宽度</p>
</td>
</tr>
<tr id="row76941358143918"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p186951658133919"><a name="p186951658133919"></a><a name="p186951658133919"></a>lvds_vc0_h（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p86951958103919"><a name="p86951958103919"></a><a name="p86951958103919"></a>控制器在VC0检测到的图像总高度</p>
</td>
</tr>
<tr id="row18239439174115"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1423983954115"><a name="p1423983954115"></a><a name="p1423983954115"></a>lvds_vc1_w（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p62391739144111"><a name="p62391739144111"></a><a name="p62391739144111"></a>控制器在VC1检测到的图像总宽度</p>
</td>
</tr>
<tr id="row129615429412"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1729624215415"><a name="p1729624215415"></a><a name="p1729624215415"></a>lvds_vc1_h（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p92961742104120"><a name="p92961742104120"></a><a name="p92961742104120"></a>控制器在VC1检测到的图像总高度</p>
</td>
</tr>
<tr id="row139361544134114"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p5936124417417"><a name="p5936124417417"></a><a name="p5936124417417"></a>lvds_vc2_w（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2936184419413"><a name="p2936184419413"></a><a name="p2936184419413"></a>控制器在VC2检测到的图像总宽度</p>
</td>
</tr>
<tr id="row3266194718418"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p6267447194114"><a name="p6267447194114"></a><a name="p6267447194114"></a>lvds_vc2_h（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p192671647194111"><a name="p192671647194111"></a><a name="p192671647194111"></a>控制器在VC2检测到的图像总高度</p>
</td>
</tr>
<tr id="row1575214494414"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p14752114994112"><a name="p14752114994112"></a><a name="p14752114994112"></a>lvds_vc3_w（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4752184919415"><a name="p4752184919415"></a><a name="p4752184919415"></a>控制器在VC3检测到的图像总宽度</p>
</td>
</tr>
<tr id="row711395215412"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p81131052184119"><a name="p81131052184119"></a><a name="p81131052184119"></a>lvds_vc3_h（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1113552114113"><a name="p1113552114113"></a><a name="p1113552114113"></a>控制器在VC3检测到的图像总高度</p>
</td>
</tr>
<tr id="row144255542414"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1042525419414"><a name="p1042525419414"></a><a name="p1042525419414"></a>lvds_l02_pix_num（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p164251254204118"><a name="p164251254204118"></a><a name="p164251254204118"></a>在Lane 0和Lane 2上的像素数量</p>
</td>
</tr>
<tr id="row4616957174119"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1961620576416"><a name="p1961620576416"></a><a name="p1961620576416"></a>lvds_l13_pix_num（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1761612571416"><a name="p1761612571416"></a><a name="p1761612571416"></a>在Lane 1和Lane 3上的像素数量</p>
</td>
</tr>
<tr id="row2097613915535"><td class="cellrowborder" rowspan="11" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p1597649135314"><a name="p1597649135314"></a><a name="p1597649135314"></a>phy_err_irq</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p13976099539"><a name="p13976099539"></a><a name="p13976099539"></a>phy_id</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p1797699125311"><a name="p1797699125311"></a><a name="p1797699125311"></a>PHY ID序号</p>
</td>
</tr>
<tr id="row7952182418512"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1595217242513"><a name="p1595217242513"></a><a name="p1595217242513"></a>clk_fsm_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1952182475112"><a name="p1952182475112"></a><a name="p1952182475112"></a>Clock Lane 从LP切换到HS 超时</p>
</td>
</tr>
<tr id="row1719311351977"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p219317354713"><a name="p219317354713"></a><a name="p219317354713"></a>clk_fsm_escape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p219313354720"><a name="p219313354720"></a><a name="p219313354720"></a>Clock Lane 0切换到escape模式超时</p>
</td>
</tr>
<tr id="row13338977"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1631638971"><a name="p1631638971"></a><a name="p1631638971"></a>d0_fsm_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p163738176"><a name="p163738176"></a><a name="p163738176"></a>Data Lane 0从LP切换到HS超时</p>
</td>
</tr>
<tr id="row21431242373"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p91431421079"><a name="p91431421079"></a><a name="p91431421079"></a>d1_fsm_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p61439421373"><a name="p61439421373"></a><a name="p61439421373"></a>Data Lane 1从LP切换到HS超时</p>
</td>
</tr>
<tr id="row102545171689"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p625510173813"><a name="p625510173813"></a><a name="p625510173813"></a>d2_fsm_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p32556171286"><a name="p32556171286"></a><a name="p32556171286"></a>Data Lane 2从LP切换到HS超时</p>
</td>
</tr>
<tr id="row1799819401287"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p11998124015814"><a name="p11998124015814"></a><a name="p11998124015814"></a>d3_fsm_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p169984404810"><a name="p169984404810"></a><a name="p169984404810"></a>Data Lane 3从LP切换到HS超时</p>
</td>
</tr>
<tr id="row13304174513813"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p430415451987"><a name="p430415451987"></a><a name="p430415451987"></a>d0_err_escape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2304154512811"><a name="p2304154512811"></a><a name="p2304154512811"></a>Data Lane 0切换到escape模式超时</p>
</td>
</tr>
<tr id="row187619487818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p476174818814"><a name="p476174818814"></a><a name="p476174818814"></a>d1_err_escape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p167610487817"><a name="p167610487817"></a><a name="p167610487817"></a>Data Lane 1切换到escape模式超时</p>
</td>
</tr>
<tr id="row12341551882"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1341151688"><a name="p1341151688"></a><a name="p1341151688"></a>d2_err_escape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3341451683"><a name="p3341451683"></a><a name="p3341451683"></a>Data Lane 2切换到escape模式超时</p>
</td>
</tr>
<tr id="row134611248201016"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1346144817108"><a name="p1346144817108"></a><a name="p1346144817108"></a>d3_err_escape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1146174813105"><a name="p1146174813105"></a><a name="p1146174813105"></a>Data Lane 3切换到escape模式超时</p>
</td>
</tr>
<tr id="row91797521101"><td class="cellrowborder" rowspan="23" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p11799528102"><a name="p11799528102"></a><a name="p11799528102"></a>mipi_err（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p7179155251015"><a name="p7179155251015"></a><a name="p7179155251015"></a>vc0_crc_err</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p6179135271013"><a name="p6179135271013"></a><a name="p6179135271013"></a>VC0通道数据的CRC错误计数</p>
</td>
</tr>
<tr id="row9181355141015"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p12181855131012"><a name="p12181855131012"></a><a name="p12181855131012"></a>vc1_crc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p918111555105"><a name="p918111555105"></a><a name="p918111555105"></a>VC1通道数据的CRC错误计数</p>
</td>
</tr>
<tr id="row1186712317118"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18867173171112"><a name="p18867173171112"></a><a name="p18867173171112"></a>vc2_crc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p13867203171118"><a name="p13867203171118"></a><a name="p13867203171118"></a>VC2通道数据的CRC错误计数</p>
</td>
</tr>
<tr id="row127281947111116"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p572984731114"><a name="p572984731114"></a><a name="p572984731114"></a>vc3_crc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1072911472112"><a name="p1072911472112"></a><a name="p1072911472112"></a>VC3通道数据的CRC错误计数</p>
</td>
</tr>
<tr id="row155711139159"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p125711432152"><a name="p125711432152"></a><a name="p125711432152"></a>vc0_ecc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p5571113141518"><a name="p5571113141518"></a><a name="p5571113141518"></a>VC0通道Header的ECC已纠正的错误计数</p>
</td>
</tr>
<tr id="row4309187191513"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1530918731515"><a name="p1530918731515"></a><a name="p1530918731515"></a>vc1_ecc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16309377154"><a name="p16309377154"></a><a name="p16309377154"></a>VC1通道Header的ECC已纠正的错误计数</p>
</td>
</tr>
<tr id="row19193910111516"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1319371018158"><a name="p1319371018158"></a><a name="p1319371018158"></a>vc2_ecc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3193210101515"><a name="p3193210101515"></a><a name="p3193210101515"></a>VC2通道Header的ECC已纠正的错误计数</p>
</td>
</tr>
<tr id="row13838912181512"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3838121231518"><a name="p3838121231518"></a><a name="p3838121231518"></a>vc3_ecc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p383819121151"><a name="p383819121151"></a><a name="p383819121151"></a>VC3通道Header的ECC已纠正的错误计数</p>
</td>
</tr>
<tr id="row1027318131612"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p82736851619"><a name="p82736851619"></a><a name="p82736851619"></a>vc0_frm_num_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p12732891611"><a name="p12732891611"></a><a name="p12732891611"></a>VC0的帧序错误计数</p>
</td>
</tr>
<tr id="row3971111101617"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1297191161612"><a name="p1297191161612"></a><a name="p1297191161612"></a>vc1_frm_num_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1097121171610"><a name="p1097121171610"></a><a name="p1097121171610"></a>VC1的帧序错误计数</p>
</td>
</tr>
<tr id="row18413151411614"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p34131514191613"><a name="p34131514191613"></a><a name="p34131514191613"></a>vc2_frm_num_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2413514101613"><a name="p2413514101613"></a><a name="p2413514101613"></a>VC2的帧序错误计数</p>
</td>
</tr>
<tr id="row19191711611"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1691111771614"><a name="p1691111771614"></a><a name="p1691111771614"></a>vc3_frm_num_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p59111731620"><a name="p59111731620"></a><a name="p59111731620"></a>VC3的帧序错误计数</p>
</td>
</tr>
<tr id="row058641811174"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p558681819176"><a name="p558681819176"></a><a name="p558681819176"></a>vc0_frm_mismatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1058641871715"><a name="p1058641871715"></a><a name="p1058641871715"></a>VC0通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row16291521121711"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1629132115173"><a name="p1629132115173"></a><a name="p1629132115173"></a>vc1_frm_mismatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p14629021191714"><a name="p14629021191714"></a><a name="p14629021191714"></a>VC1通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row191091326101715"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1109132611718"><a name="p1109132611718"></a><a name="p1109132611718"></a>vc2_frm_mismatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p13109026171710"><a name="p13109026171710"></a><a name="p13109026171710"></a>VC2通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row78324601913"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p88304621917"><a name="p88304621917"></a><a name="p88304621917"></a>vc3_frm_mismatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p10831846161917"><a name="p10831846161917"></a><a name="p10831846161917"></a>VC3通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row9339184971913"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p203391499193"><a name="p203391499193"></a><a name="p203391499193"></a>vsync_cnt</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4339949191916"><a name="p4339949191916"></a><a name="p4339949191916"></a>MIPI CTR vsync中断计数</p>
</td>
</tr>
<tr id="row6174552141917"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1317475220192"><a name="p1317475220192"></a><a name="p1317475220192"></a>rd_data_fifo_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1017455271919"><a name="p1017455271919"></a><a name="p1017455271919"></a>MIPI CTRL读数据FIFO中断计数</p>
</td>
</tr>
<tr id="row10990205418190"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p179901542192"><a name="p179901542192"></a><a name="p179901542192"></a>wr_data_fifo_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p17990125413197"><a name="p17990125413197"></a><a name="p17990125413197"></a>MIPI CTRL写数据FIFO中断计数</p>
</td>
</tr>
<tr id="row15448164912221"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16448349192219"><a name="p16448349192219"></a><a name="p16448349192219"></a>rd_cmd_fifo_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4448174972211"><a name="p4448174972211"></a><a name="p4448174972211"></a>MIPI CTRL读命令FIFO中断计数</p>
</td>
</tr>
<tr id="row1572415262413"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1372417292411"><a name="p1372417292411"></a><a name="p1372417292411"></a>wr_cmd_fifo_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1572419210247"><a name="p1572419210247"></a><a name="p1572419210247"></a>MIPI CTRL写命令FIFO中断计数</p>
</td>
</tr>
<tr id="row1142417182414"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1842427182414"><a name="p1842427182414"></a><a name="p1842427182414"></a>data_fifo_n_emt</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p842418792410"><a name="p842418792410"></a><a name="p842418792410"></a>MIPI CTRL数据同步时存在重叠</p>
</td>
</tr>
<tr id="row1487191122416"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p114876111242"><a name="p114876111242"></a><a name="p114876111242"></a>cmd_fifo_n_emt</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p194871611202412"><a name="p194871611202412"></a><a name="p194871611202412"></a>MIPI CTRL同步命令存在重叠</p>
</td>
</tr>
<tr id="row144223107312"><td class="cellrowborder" rowspan="9" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p7423141017312"><a name="p7423141017312"></a><a name="p7423141017312"></a>lvds_err（仅LVDS模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p342341083118"><a name="p342341083118"></a><a name="p342341083118"></a>rd_fifo_err_lk0</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p74231910113112"><a name="p74231910113112"></a><a name="p74231910113112"></a>link0读FIFO错误中断计数</p>
</td>
</tr>
<tr id="row1539651453118"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15396121403112"><a name="p15396121403112"></a><a name="p15396121403112"></a>wr_fifo_err_lk0</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1639611493114"><a name="p1639611493114"></a><a name="p1639611493114"></a>link0写FIFO错误中断计数</p>
</td>
</tr>
<tr id="row15192181811318"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p151926183319"><a name="p151926183319"></a><a name="p151926183319"></a>rd_fifo_err_lk1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p141938183314"><a name="p141938183314"></a><a name="p141938183314"></a>link1读FIFO错误中断计数</p>
</td>
</tr>
<tr id="row9916112016314"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1591714201312"><a name="p1591714201312"></a><a name="p1591714201312"></a>wr_fifo_err_lk1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p209175207319"><a name="p209175207319"></a><a name="p209175207319"></a>link1写FIFO错误中断计数</p>
</td>
</tr>
<tr id="row12868171513458"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p786961574517"><a name="p786961574517"></a><a name="p786961574517"></a>lane0_sync_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p10869171574517"><a name="p10869171574517"></a><a name="p10869171574517"></a>Lane0同步错误中断计数</p>
</td>
</tr>
<tr id="row286981804512"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1987071884515"><a name="p1987071884515"></a><a name="p1987071884515"></a>lane1_sync_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p13870181864518"><a name="p13870181864518"></a><a name="p13870181864518"></a>Lane1同步错误中断计数</p>
</td>
</tr>
<tr id="row1961311219456"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p12614182116459"><a name="p12614182116459"></a><a name="p12614182116459"></a>lane2_sync_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p561432112458"><a name="p561432112458"></a><a name="p561432112458"></a>Lane2同步错误中断计数</p>
</td>
</tr>
<tr id="row19647162424517"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p166481424174511"><a name="p166481424174511"></a><a name="p166481424174511"></a>lane3_sync_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p176481924144516"><a name="p176481924144516"></a><a name="p176481924144516"></a>Lane3同步错误中断计数</p>
</td>
</tr>
<tr id="row12271827174518"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p17272142715457"><a name="p17272142715457"></a><a name="p17272142715457"></a>vsync_cnt</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1227212714455"><a name="p1227212714455"></a><a name="p1227212714455"></a>LVDS CTR vsync中断计数</p>
</td>
</tr>
<tr id="row18891829174514"><td class="cellrowborder" rowspan="5" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p98911929134512"><a name="p98911929134512"></a><a name="p98911929134512"></a>align_err</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p0891152918456"><a name="p0891152918456"></a><a name="p0891152918456"></a>fifo_ovfl</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p148911529114515"><a name="p148911529114515"></a><a name="p148911529114515"></a>FIFO溢出</p>
</td>
</tr>
<tr id="row19518933104517"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p125180334455"><a name="p125180334455"></a><a name="p125180334455"></a>lane0_fifo_ovfl</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p351819334456"><a name="p351819334456"></a><a name="p351819334456"></a>Lane0 FIFO溢出</p>
</td>
</tr>
<tr id="row16757819164815"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4757161911487"><a name="p4757161911487"></a><a name="p4757161911487"></a>lane1_fifo_ovfl</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3757121914480"><a name="p3757121914480"></a><a name="p3757121914480"></a>Lane1 FIFO溢出</p>
</td>
</tr>
<tr id="row48915237485"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1889323164810"><a name="p1889323164810"></a><a name="p1889323164810"></a>lane2_fifo_ovfl</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p138982314486"><a name="p138982314486"></a><a name="p138982314486"></a>Lane2 FIFO溢出</p>
</td>
</tr>
<tr id="row1026317598493"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p6263259124917"><a name="p6263259124917"></a><a name="p6263259124917"></a>lane3_fifo_ovfl</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p526395994918"><a name="p526395994918"></a><a name="p526395994918"></a>Lane3 FIFO溢出</p>
</td>
</tr>
<tr id="row138911046112111"><td class="cellrowborder" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p137996832814"><a name="p137996832814"></a><a name="p137996832814"></a>diagnosis</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p12799517103016"><a name="p12799517103016"></a><a name="p12799517103016"></a>从mipi rx控制器角度对接收数据的初步诊断</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p2800183289"><a name="p2800183289"></a><a name="p2800183289"></a>仅用于辅助定位问题，具体问题原因以上述错误中断为准</p>
</td>
</tr>
</tbody>
</table>

### MIPI\_RX Proc信息（Hi3511CV100）<a name="ZH-CN_TOPIC_0000002320831597"></a>

```
-------------------------------------------------------lane_mode--------------------------------------------------------
lane_mode        :4          |                             |                             |                             |
-------------------------------------------------------port_attr--------------------------------------------------------
port_id          :0          |mipirx_work_mode :mipi       |data_rate        :x1         |mipirx_data_type :raw_16     |
img_rect_x       :0          |img_rect_y       :0          |img_width        :1920       |img_height       :1080       |
lane_id          :0,1,2,3    |wdr_mode         :none       |                             |                             |
-------------------------------------------------------clk_state--------------------------------------------------------
sensor_clk       :N          |mipi_clk         :Y          |bdl_clk          :Y          |                             |
--------------------------------------------------------phy_info--------------------------------------------------------
phy_id           :0          |phy_en           :Y          |                             |                             |
phy_d0_term_en   :Y          |phy_d1_term_en   :Y          |phy_d2_term_en   :Y          |phy_d3_term_en   :Y          |
lane0_en         :Y          |lane1_en         :Y          |lane2_en         :Y          |lane3_en         :Y          |
lane0_map        :0x0        |lane1_map        :0x1        |lane2_map        :0x2        |lane3_map        :0x3        |
cil_d0_cur_stat  :HS_LP00    |cil_d0_nxt_stat  :HS_LP00    |cil_d1_cur_stat  :HS_LP00    |cil_d1_nxt_stat  :HS_LP00    |
cil_d2_cur_stat  :IDLE       |cil_d2_nxt_stat  :IDLE       |cil_d3_cur_stat  :IDLE       |cil_d3_nxt_stat  :IDLE       |
cil_clk_cur_stat :HS_LP00    |cil_clk_nxt_stat :HS_LP00    |cil_clk2_cur_stat:LP11       |cil_clk2_nxt_stat:LP11       |
------------------------------------------------------data_detect-------------------------------------------------------
phy_id           :0          |freq_measure     :328MHz     |                             |                             |
lane0_data       :0xa9       |lane1_data       :0x85       |lane2_data       :0x86       |lane3_data       :0x0        |
mipi_ph_d0       :0x2e       |mipi_ph_d1       :0x0        |mipi_ph_d2       :0xf        |mipi_ph_d3       :0x12       |
mipi_data0       :0xa2       |mipi_data1       :0x7f       |mipi_data2       :0x7f       |mipi_data3       :0x82       |
mipi_vc0_w       :1920       |mipi_vc0_h       :1080       |mipi_vc1_w       :0          |mipi_vc1_h       :0          |
mipi_vc2_w       :0          |mipi_vc2_h       :0          |mipi_vc3_w       :0          |mipi_vc3_h       :0          |
bdl_ldo_en       :1          |bdl_lane_en      :1          |bdl_en           :0          |bdl_m_val        :0          |
bdl_code_val     :0          |                             |                             |                             |
------------------------------------------------------phy_err_irq-------------------------------------------------------
phy_id           :0          |                             |                             |                             |
clk_fsm_tmout    :0          |clk_fsm_escape   :0          |d0_fsm_tmout     :0          |d1_fsm_tmout     :0          |
d2_fsm_tmout     :0          |d3_fsm_tmout     :0          |d0_err_escape    :0          |d1_err_escape    :0          |
d2_err_escape    :0          |d3_err_escape    :0          |                             |                             |
--------------------------------------------------------mipi_err--------------------------------------------------------
vc0_crc_err      :0          |vc1_crc_err      :0          |vc2_crc_err      :0          |vc3_crc_err      :0          |
vc0_ecc_err      :0          |vc1_ecc_err      :0          |vc2_ecc_err      :0          |vc3_ecc_err      :0          |
vc0_frm_num_err  :3          |vc1_frm_num_err  :0          |vc2_frm_num_err  :0          |vc3_frm_num_err  :0          |
vc0_frm_mismatch :3          |vc1_frm_mismatch :0          |vc2_frm_mismatch :0          |vc3_frm_mismatch :0          |
vsync_cnt        :10         |rd_data_fifo_err :0          |wr_data_fifo_err :0          |rd_cmd_fifo_err  :0          |
wr_cmd_fifo_err  :0          |data_fifo_n_emt  :0          |cmd_fifo_n_emt   :0          |                             |
-------------------------------------------------------align_err--------------------------------------------------------
fifo_ovfl        :1          |lane0_fifo_ovfl  :1          |lane1_fifo_ovfl  :1          |lane2_fifo_ovfl  :1          |
lane3_fifo_ovfl  :0          |                             |                             |                             |
-------------------------------------------------------diagnosis--------------------------------------------------------
```

【参数说明】

<a name="table4347125014156"></a>
<table><thead align="left"><tr id="row73481850111516"><th class="cellrowborder" colspan="2" valign="top" id="mcps1.1.4.1.1"><p id="p185791330171618"><a name="p185791330171618"></a><a name="p185791330171618"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.1.4.1.2"><p id="p18923149111619"><a name="p18923149111619"></a><a name="p18923149111619"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row97141487184"><td class="cellrowborder" valign="top" width="20.64%" headers="mcps1.1.4.1.1 "><p id="p0697378183"><a name="p0697378183"></a><a name="p0697378183"></a>lane_mode</p>
</td>
<td class="cellrowborder" valign="top" width="30.18%" headers="mcps1.1.4.1.1 "><p id="p116974791813"><a name="p116974791813"></a><a name="p116974791813"></a>lane_mode</p>
</td>
<td class="cellrowborder" valign="top" width="49.18%" headers="mcps1.1.4.1.2 "><p id="p16697157121814"><a name="p16697157121814"></a><a name="p16697157121814"></a>MIPI_RX的lane分布模式</p>
</td>
</tr>
<tr id="row1871314818181"><td class="cellrowborder" rowspan="10" valign="top" width="20.64%" headers="mcps1.1.4.1.1 "><p id="p10697127161817"><a name="p10697127161817"></a><a name="p10697127161817"></a>port_attr</p>
<p id="p76983712189"><a name="p76983712189"></a><a name="p76983712189"></a></p>
<p id="p156981070181"><a name="p156981070181"></a><a name="p156981070181"></a></p>
<p id="p15698157161816"><a name="p15698157161816"></a><a name="p15698157161816"></a></p>
<p id="p2698671185"><a name="p2698671185"></a><a name="p2698671185"></a></p>
<p id="p1269818771813"><a name="p1269818771813"></a><a name="p1269818771813"></a></p>
<p id="p569817761815"><a name="p569817761815"></a><a name="p569817761815"></a></p>
</td>
<td class="cellrowborder" valign="top" width="30.18%" headers="mcps1.1.4.1.1 "><p id="p196981377186"><a name="p196981377186"></a><a name="p196981377186"></a>port_id</p>
</td>
<td class="cellrowborder" valign="top" width="49.18%" headers="mcps1.1.4.1.2 "><p id="p36981570189"><a name="p36981570189"></a><a name="p36981570189"></a>MIPI设备号</p>
</td>
</tr>
<tr id="row1971358111817"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1169812716189"><a name="p1169812716189"></a><a name="p1169812716189"></a>work_mode</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16981474183"><a name="p16981474183"></a><a name="p16981474183"></a>MIPI设备工作模式：MIPI模式</p>
</td>
</tr>
<tr id="row871312851810"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p86982711811"><a name="p86982711811"></a><a name="p86982711811"></a>data_rate</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1669812718187"><a name="p1669812718187"></a><a name="p1669812718187"></a>MIPI_RX的速率。</p>
</td>
</tr>
<tr id="row771320812189"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1769819712180"><a name="p1769819712180"></a><a name="p1769819712180"></a>data_type</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p86985720188"><a name="p86985720188"></a><a name="p86985720188"></a>数据类型：RAW16 bit、YUV422 8bit等类型</p>
</td>
</tr>
<tr id="row177137819181"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p36981272180"><a name="p36981272180"></a><a name="p36981272180"></a>img_rect_x</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16986710183"><a name="p16986710183"></a><a name="p16986710183"></a>Crop图像起始X</p>
</td>
</tr>
<tr id="row1371348161818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2069815714185"><a name="p2069815714185"></a><a name="p2069815714185"></a>img_rect_y</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p176998771811"><a name="p176998771811"></a><a name="p176998771811"></a>Crop图像起始Y</p>
</td>
</tr>
<tr id="row87138817188"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1269918711183"><a name="p1269918711183"></a><a name="p1269918711183"></a>img_width</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p569919710183"><a name="p569919710183"></a><a name="p569919710183"></a>Crop图像宽度</p>
</td>
</tr>
<tr id="row37137891816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1769918771810"><a name="p1769918771810"></a><a name="p1769918771810"></a>img_height</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p14699127161813"><a name="p14699127161813"></a><a name="p14699127161813"></a>Crop图像高度</p>
</td>
</tr>
<tr id="row10713128151816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2069912710182"><a name="p2069912710182"></a><a name="p2069912710182"></a>lane_id</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4699773188"><a name="p4699773188"></a><a name="p4699773188"></a>Lane ID</p>
</td>
</tr>
<tr id="row37121582182"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19699278189"><a name="p19699278189"></a><a name="p19699278189"></a>wdr_mode （仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p56991701816"><a name="p56991701816"></a><a name="p56991701816"></a>WDR模式：</p>
<a name="ul14699770187"></a><a name="ul14699770187"></a><ul id="ul14699770187"><li>none：非WDR模式</li><li>VC：使用VC（Virtual Channel）来区分长/短曝光数据</li><li>DT：使用DT（Data Type）来区分长/短曝光数据</li><li>DOL：DOL宽动态传输格式</li></ul>
</td>
</tr>
<tr id="row1708128151811"><td class="cellrowborder" rowspan="3" valign="top" width="20.64%" headers="mcps1.1.4.1.1 "><p id="p2070317710187"><a name="p2070317710187"></a><a name="p2070317710187"></a>clk_state</p>
<p id="p11514651192712"><a name="p11514651192712"></a><a name="p11514651192712"></a></p>
</td>
<td class="cellrowborder" valign="top" width="30.18%" headers="mcps1.1.4.1.1 "><p id="p1470316721811"><a name="p1470316721811"></a><a name="p1470316721811"></a>sensor_clk</p>
</td>
<td class="cellrowborder" valign="top" width="49.18%" headers="mcps1.1.4.1.2 "><p id="p1970315719186"><a name="p1970315719186"></a><a name="p1970315719186"></a>sensor时钟状态，N表示关闭，Y表示开启</p>
</td>
</tr>
<tr id="row27083811810"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p37032079185"><a name="p37032079185"></a><a name="p37032079185"></a>mipi_clk</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p117033731818"><a name="p117033731818"></a><a name="p117033731818"></a>MIPI时钟状态，N表示关闭，Y表示开启</p>
</td>
</tr>
<tr id="row20513155182712"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15142519278"><a name="p15142519278"></a><a name="p15142519278"></a>bdl_clk</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p251435132711"><a name="p251435132711"></a><a name="p251435132711"></a>模拟BDL的时钟状态，N表示关闭，Y表示开启</p>
</td>
</tr>
<tr id="row1870808151817"><td class="cellrowborder" rowspan="31" valign="top" width="20.64%" headers="mcps1.1.4.1.1 "><p id="p19703973182"><a name="p19703973182"></a><a name="p19703973182"></a>phy_info</p>
<p id="p4732557291"><a name="p4732557291"></a><a name="p4732557291"></a></p>
<p id="p157761691294"><a name="p157761691294"></a><a name="p157761691294"></a></p>
<p id="p10271151510291"><a name="p10271151510291"></a><a name="p10271151510291"></a></p>
<p id="p565181710297"><a name="p565181710297"></a><a name="p565181710297"></a></p>
<p id="p270602812294"><a name="p270602812294"></a><a name="p270602812294"></a></p>
</td>
<td class="cellrowborder" valign="top" width="30.18%" headers="mcps1.1.4.1.1 "><p id="p77030720187"><a name="p77030720187"></a><a name="p77030720187"></a>phy_id</p>
</td>
<td class="cellrowborder" valign="top" width="49.18%" headers="mcps1.1.4.1.2 "><p id="p167047718187"><a name="p167047718187"></a><a name="p167047718187"></a>PHY ID序号</p>
</td>
</tr>
<tr id="row37088815185"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p127046721817"><a name="p127046721817"></a><a name="p127046721817"></a>phy_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1370457161818"><a name="p1370457161818"></a><a name="p1370457161818"></a>phy 状态，N表示关闭，Y表示开启</p>
</td>
</tr>
<tr id="row1870838161817"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p197041579183"><a name="p197041579183"></a><a name="p197041579183"></a>phy_d0_term_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p9704167171814"><a name="p9704167171814"></a><a name="p9704167171814"></a>Lane 0终接匹配阻抗，N表示关闭，Y表示打开</p>
</td>
</tr>
<tr id="row1708138111810"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p14704157141817"><a name="p14704157141817"></a><a name="p14704157141817"></a>phy_d1_term_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p470414791813"><a name="p470414791813"></a><a name="p470414791813"></a>Lane 1终接匹配阻抗，N表示关闭，Y表示打开</p>
</td>
</tr>
<tr id="row37087831810"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1070417731813"><a name="p1070417731813"></a><a name="p1070417731813"></a>phy_d2_term_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p470416715188"><a name="p470416715188"></a><a name="p470416715188"></a>Lane 2终接匹配阻抗，N表示关闭，Y表示打开</p>
</td>
</tr>
<tr id="row97082861817"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16704117191814"><a name="p16704117191814"></a><a name="p16704117191814"></a>phy_d3_term_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p2704972187"><a name="p2704972187"></a><a name="p2704972187"></a>Lane 3终接匹配阻抗，N表示关闭，Y表示打开</p>
</td>
</tr>
<tr id="row1470811811183"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p97043716186"><a name="p97043716186"></a><a name="p97043716186"></a>lane0_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p57042716184"><a name="p57042716184"></a><a name="p57042716184"></a>Lane 0工作使能，N表示关闭，Y表示开启</p>
</td>
</tr>
<tr id="row1870788201816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p117049781813"><a name="p117049781813"></a><a name="p117049781813"></a>lane1_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p170427191816"><a name="p170427191816"></a><a name="p170427191816"></a>Lane 1工作使能，N表示关闭，Y表示开启</p>
</td>
</tr>
<tr id="row87074819183"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p270497191820"><a name="p270497191820"></a><a name="p270497191820"></a>lane2_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p117042079188"><a name="p117042079188"></a><a name="p117042079188"></a>Lane 2工作使能，N表示关闭，Y表示开启</p>
</td>
</tr>
<tr id="row1470738101811"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1370497191813"><a name="p1370497191813"></a><a name="p1370497191813"></a>lane3_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p47041372186"><a name="p47041372186"></a><a name="p47041372186"></a>Lane 3工作使能，N表示关闭，Y表示开启</p>
</td>
</tr>
<tr id="row170716817186"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p27045712187"><a name="p27045712187"></a><a name="p27045712187"></a>lane0_map</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p770577171816"><a name="p770577171816"></a><a name="p770577171816"></a>连接到Lane 0的Sensor的通道号</p>
</td>
</tr>
<tr id="row15707108121819"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p167057771817"><a name="p167057771817"></a><a name="p167057771817"></a>lane1_map</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p8705117131815"><a name="p8705117131815"></a><a name="p8705117131815"></a>连接到Lane 1的Sensor的通道号</p>
</td>
</tr>
<tr id="row19707888185"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p11705187131810"><a name="p11705187131810"></a><a name="p11705187131810"></a>lane2_map</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1570547161811"><a name="p1570547161811"></a><a name="p1570547161811"></a>连接到Lane 2的Sensor的通道号</p>
</td>
</tr>
<tr id="row14707178191811"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p870518711810"><a name="p870518711810"></a><a name="p870518711810"></a>lane3_map</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p570567181819"><a name="p570567181819"></a><a name="p570567181819"></a>连接到Lane 3的Sensor的通道号</p>
</td>
</tr>
<tr id="row147072841816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19705137181815"><a name="p19705137181815"></a><a name="p19705137181815"></a>cil_d0_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p770519713186"><a name="p770519713186"></a><a name="p770519713186"></a>Lane 0 FSM当前的状态</p>
</td>
</tr>
<tr id="row47071883187"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p11705874188"><a name="p11705874188"></a><a name="p11705874188"></a>cil_d0_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p870597131815"><a name="p870597131815"></a><a name="p870597131815"></a>Lane 0 FSM的下一个状态</p>
</td>
</tr>
<tr id="row170728141817"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p970519741815"><a name="p970519741815"></a><a name="p970519741815"></a>cil_d1_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p27058781810"><a name="p27058781810"></a><a name="p27058781810"></a>Lane 1 FSM当前的状态</p>
</td>
</tr>
<tr id="row137073891818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p107055761819"><a name="p107055761819"></a><a name="p107055761819"></a>cil_d1_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1705167151810"><a name="p1705167151810"></a><a name="p1705167151810"></a>Lane 1 FSM的下一个状态</p>
</td>
</tr>
<tr id="row1970618871819"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p97055771818"><a name="p97055771818"></a><a name="p97055771818"></a>cil_d2_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p57056712185"><a name="p57056712185"></a><a name="p57056712185"></a>Lane 2 FSM当前的状态</p>
</td>
</tr>
<tr id="row470612821817"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p670597131813"><a name="p670597131813"></a><a name="p670597131813"></a>cil_d2_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p270567101815"><a name="p270567101815"></a><a name="p270567101815"></a>Lane 2 FSM的下一个状态</p>
</td>
</tr>
<tr id="row470613811818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1770547191815"><a name="p1770547191815"></a><a name="p1770547191815"></a>cil_d3_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p107066781815"><a name="p107066781815"></a><a name="p107066781815"></a>Lane 3 FSM当前的状态</p>
</td>
</tr>
<tr id="row1870648101820"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p127064716188"><a name="p127064716188"></a><a name="p127064716188"></a>cil_d3_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p67060771817"><a name="p67060771817"></a><a name="p67060771817"></a>Lane 3 FSM的下一个状态</p>
</td>
</tr>
<tr id="row1870619815181"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p187061673188"><a name="p187061673188"></a><a name="p187061673188"></a>cil_clk_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p107061701818"><a name="p107061701818"></a><a name="p107061701818"></a>clock 0 FSM当前的状态</p>
</td>
</tr>
<tr id="row37069881812"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1470647111810"><a name="p1470647111810"></a><a name="p1470647111810"></a>cil_clk_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p970613720185"><a name="p970613720185"></a><a name="p970613720185"></a>clock 0 FSM的下一个状态</p>
</td>
</tr>
<tr id="row137062881818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1970687161818"><a name="p1970687161818"></a><a name="p1970687161818"></a>cil_clk2_cur_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4706157191817"><a name="p4706157191817"></a><a name="p4706157191817"></a>clock 1 FSM当前的状态</p>
</td>
</tr>
<tr id="row47061584183"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p137060719181"><a name="p137060719181"></a><a name="p137060719181"></a>cil_clk2_nxt_stat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1670611761810"><a name="p1670611761810"></a><a name="p1670611761810"></a>clock 1 FSM的下一个状态</p>
</td>
</tr>
<tr id="row97311514296"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p373214516299"><a name="p373214516299"></a><a name="p373214516299"></a>bdl_ldo_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p673214515296"><a name="p673214515296"></a><a name="p673214515296"></a>模拟参数 BDL功能的LDO电压使能，1为使能，0为不使能</p>
</td>
</tr>
<tr id="row17765932916"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p47761295291"><a name="p47761295291"></a><a name="p47761295291"></a>bdl_lane_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1016331517308"><a name="p1016331517308"></a><a name="p1016331517308"></a>模拟参数 BDL功能的lane使能，1为使能，0为不使能</p>
</td>
</tr>
<tr id="row327141582910"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p927111152292"><a name="p927111152292"></a><a name="p927111152292"></a>bdl_en</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p14271151513295"><a name="p14271151513295"></a><a name="p14271151513295"></a>模拟参数 BDL功能计算使能，1为使能，0为不使能</p>
</td>
</tr>
<tr id="row14650317132916"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p13651617102916"><a name="p13651617102916"></a><a name="p13651617102916"></a>bdl_m_val</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p168953444308"><a name="p168953444308"></a><a name="p168953444308"></a>模拟参数 BDL功能计算出的m值</p>
</td>
</tr>
<tr id="row07051628152911"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4706182811291"><a name="p4706182811291"></a><a name="p4706182811291"></a>bdl_code_val</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p10706172819292"><a name="p10706172819292"></a><a name="p10706172819292"></a>BDL功能，软件计算出的Code值</p>
</td>
</tr>
<tr id="row770688191810"><td class="cellrowborder" rowspan="22" valign="top" width="20.64%" headers="mcps1.1.4.1.1 "><p id="p17706079188"><a name="p17706079188"></a><a name="p17706079188"></a>data_detect</p>
</td>
<td class="cellrowborder" valign="top" width="30.18%" headers="mcps1.1.4.1.1 "><p id="p270697151817"><a name="p270697151817"></a><a name="p270697151817"></a>phy_id</p>
</td>
<td class="cellrowborder" valign="top" width="49.18%" headers="mcps1.1.4.1.2 "><p id="p137061712181"><a name="p137061712181"></a><a name="p137061712181"></a>PHY ID序号</p>
</td>
</tr>
<tr id="row9705168101818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3706107151815"><a name="p3706107151815"></a><a name="p3706107151815"></a>freq_measure</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p07067713181"><a name="p07067713181"></a><a name="p07067713181"></a>Data rate（MHz）</p>
</td>
</tr>
<tr id="row167051988184"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p13706376183"><a name="p13706376183"></a><a name="p13706376183"></a>lane0_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p27067731813"><a name="p27067731813"></a><a name="p27067731813"></a>PHY对应的Lane 0接收到的实时数据</p>
</td>
</tr>
<tr id="row57051587182"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1770617751817"><a name="p1770617751817"></a><a name="p1770617751817"></a>lane1_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1270719791813"><a name="p1270719791813"></a><a name="p1270719791813"></a>PHY对应的Lane 1接收到的实时数据</p>
</td>
</tr>
<tr id="row17051180184"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p27071071185"><a name="p27071071185"></a><a name="p27071071185"></a>lane2_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p187071670189"><a name="p187071670189"></a><a name="p187071670189"></a>PHY对应的Lane 2接收到的实时数据</p>
</td>
</tr>
<tr id="row570558181815"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p47074711813"><a name="p47074711813"></a><a name="p47074711813"></a>lane3_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p147071476181"><a name="p147071476181"></a><a name="p147071476181"></a>PHY对应的Lane 3接收到的实时数据</p>
</td>
</tr>
<tr id="row177058810185"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p370713741811"><a name="p370713741811"></a><a name="p370713741811"></a>mipi_ph_d0（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19707771181"><a name="p19707771181"></a><a name="p19707771181"></a>PHY对应的Lane 0检测到的MIPI帧的数据包头</p>
</td>
</tr>
<tr id="row07051851819"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p070720721818"><a name="p070720721818"></a><a name="p070720721818"></a>mipi_ph_d1（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15707137131811"><a name="p15707137131811"></a><a name="p15707137131811"></a>PHY对应的Lane 1检测到的MIPI帧的数据包头</p>
</td>
</tr>
<tr id="row7705158151813"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p57071073189"><a name="p57071073189"></a><a name="p57071073189"></a>mipi_ph_d2（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1970717111812"><a name="p1970717111812"></a><a name="p1970717111812"></a>PHY对应的Lane 2检测到的MIPI帧的数据包头</p>
</td>
</tr>
<tr id="row14705128131811"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1970718721816"><a name="p1970718721816"></a><a name="p1970718721816"></a>mipi_ph_d3（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15707973181"><a name="p15707973181"></a><a name="p15707973181"></a>PHY对应的Lane 3检测到的MIPI帧的数据包头</p>
</td>
</tr>
<tr id="row1270518811183"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p8707207131813"><a name="p8707207131813"></a><a name="p8707207131813"></a>mipi_data0（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p07076761818"><a name="p07076761818"></a><a name="p07076761818"></a>PHY对应的Lane 0检测到的MIPI帧的实时数据</p>
</td>
</tr>
<tr id="row170498161811"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p0707157191813"><a name="p0707157191813"></a><a name="p0707157191813"></a>mipi_data1（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p27076771816"><a name="p27076771816"></a><a name="p27076771816"></a>PHY对应的Lane 1检测到的MIPI帧的实时数据</p>
</td>
</tr>
<tr id="row870488141810"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3707107161813"><a name="p3707107161813"></a><a name="p3707107161813"></a>mipi_data2（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3707137191818"><a name="p3707137191818"></a><a name="p3707137191818"></a>PHY对应的Lane 2检测到的MIPI帧的实时数据</p>
</td>
</tr>
<tr id="row1270411819186"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p197085761819"><a name="p197085761819"></a><a name="p197085761819"></a>mipi_data3（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p147086715182"><a name="p147086715182"></a><a name="p147086715182"></a>PHY对应的Lane 3检测到的MIPI帧的实时数据</p>
</td>
</tr>
<tr id="row107041889185"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p770820751814"><a name="p770820751814"></a><a name="p770820751814"></a>mipi_vc0_w（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1570818719185"><a name="p1570818719185"></a><a name="p1570818719185"></a>MIPI控制器在VC0检测到的图像总宽度</p>
</td>
</tr>
<tr id="row77041589180"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p17081573188"><a name="p17081573188"></a><a name="p17081573188"></a>mipi_vc0_h（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p177086741815"><a name="p177086741815"></a><a name="p177086741815"></a>MIPI控制器在VC0检测到的图像总高度</p>
</td>
</tr>
<tr id="row167041588185"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1470812731817"><a name="p1470812731817"></a><a name="p1470812731817"></a>mipi_vc1_w（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p177086718186"><a name="p177086718186"></a><a name="p177086718186"></a>MIPI控制器在VC1检测到的图像总宽度</p>
</td>
</tr>
<tr id="row4704387189"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p170812720185"><a name="p170812720185"></a><a name="p170812720185"></a>mipi_vc1_h（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1770813711180"><a name="p1770813711180"></a><a name="p1770813711180"></a>MIPI控制器在VC1检测到的图像总高度</p>
</td>
</tr>
<tr id="row8704168141817"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15708117121818"><a name="p15708117121818"></a><a name="p15708117121818"></a>mipi_vc2_w（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1770887111818"><a name="p1770887111818"></a><a name="p1770887111818"></a>MIPI控制器在VC2检测到的图像总宽度</p>
</td>
</tr>
<tr id="row1370418171812"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1870810751815"><a name="p1870810751815"></a><a name="p1870810751815"></a>mipi_vc2_h（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p170837111818"><a name="p170837111818"></a><a name="p170837111818"></a>MIPI控制器在VC2检测到的图像总高度</p>
</td>
</tr>
<tr id="row87042811183"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1470811731816"><a name="p1470811731816"></a><a name="p1470811731816"></a>mipi_vc3_w（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1470827171815"><a name="p1470827171815"></a><a name="p1470827171815"></a>MIPI控制器在VC3检测到的图像总宽度</p>
</td>
</tr>
<tr id="row7704178141816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p97080717180"><a name="p97080717180"></a><a name="p97080717180"></a>mipi_vc3_h（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1970887131818"><a name="p1970887131818"></a><a name="p1970887131818"></a>MIPI控制器在VC3检测到的图像总高度</p>
</td>
</tr>
<tr id="row370116817184"><td class="cellrowborder" rowspan="11" valign="top" width="20.64%" headers="mcps1.1.4.1.1 "><p id="p1771119781812"><a name="p1771119781812"></a><a name="p1771119781812"></a>phy_err_irq</p>
</td>
<td class="cellrowborder" valign="top" width="30.18%" headers="mcps1.1.4.1.1 "><p id="p97111276186"><a name="p97111276186"></a><a name="p97111276186"></a>phy_id</p>
</td>
<td class="cellrowborder" valign="top" width="49.18%" headers="mcps1.1.4.1.2 "><p id="p1711371181"><a name="p1711371181"></a><a name="p1711371181"></a>PHY ID序号</p>
</td>
</tr>
<tr id="row12701148141816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p47112076181"><a name="p47112076181"></a><a name="p47112076181"></a>clk_fsm_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p14711107101811"><a name="p14711107101811"></a><a name="p14711107101811"></a>Clock Lane 从LP切换到HS 超时</p>
</td>
</tr>
<tr id="row0701128101813"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p177111713184"><a name="p177111713184"></a><a name="p177111713184"></a>clk_fsm_escape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p0711207141820"><a name="p0711207141820"></a><a name="p0711207141820"></a>Clock Lane 0切换到escape模式超时</p>
</td>
</tr>
<tr id="row127019831814"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1271118719181"><a name="p1271118719181"></a><a name="p1271118719181"></a>d0_fsm_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p7711175187"><a name="p7711175187"></a><a name="p7711175187"></a>Data Lane 0从LP切换到HS超时</p>
</td>
</tr>
<tr id="row87011891815"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p5712276185"><a name="p5712276185"></a><a name="p5712276185"></a>d1_fsm_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p107127731811"><a name="p107127731811"></a><a name="p107127731811"></a>Data Lane 1从LP切换到HS超时</p>
</td>
</tr>
<tr id="row127017831816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p20712157161814"><a name="p20712157161814"></a><a name="p20712157161814"></a>d2_fsm_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p10712878187"><a name="p10712878187"></a><a name="p10712878187"></a>Data Lane 2从LP切换到HS超时</p>
</td>
</tr>
<tr id="row5701148101813"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p671218741814"><a name="p671218741814"></a><a name="p671218741814"></a>d3_fsm_tmout</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p17712978185"><a name="p17712978185"></a><a name="p17712978185"></a>Data Lane 3从LP切换到HS超时</p>
</td>
</tr>
<tr id="row10701384183"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p87121375180"><a name="p87121375180"></a><a name="p87121375180"></a>d0_err_escape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15712873184"><a name="p15712873184"></a><a name="p15712873184"></a>Data Lane 0切换到escape模式超时</p>
</td>
</tr>
<tr id="row2700178171819"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p37120761818"><a name="p37120761818"></a><a name="p37120761818"></a>d1_err_escape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p187121072183"><a name="p187121072183"></a><a name="p187121072183"></a>Data Lane 1切换到escape模式超时</p>
</td>
</tr>
<tr id="row17001871818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p12712779189"><a name="p12712779189"></a><a name="p12712779189"></a>d2_err_escape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p8712871185"><a name="p8712871185"></a><a name="p8712871185"></a>Data Lane 2切换到escape模式超时</p>
</td>
</tr>
<tr id="row10700138171812"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3712274183"><a name="p3712274183"></a><a name="p3712274183"></a>d3_err_escape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1271211716186"><a name="p1271211716186"></a><a name="p1271211716186"></a>Data Lane 3切换到escape模式超时</p>
</td>
</tr>
<tr id="row97004811180"><td class="cellrowborder" rowspan="23" valign="top" width="20.64%" headers="mcps1.1.4.1.1 "><p id="p2712167171811"><a name="p2712167171811"></a><a name="p2712167171811"></a>mipi_err（仅MIPI模式下可见）</p>
</td>
<td class="cellrowborder" valign="top" width="30.18%" headers="mcps1.1.4.1.1 "><p id="p271267191815"><a name="p271267191815"></a><a name="p271267191815"></a>vc0_crc_err</p>
</td>
<td class="cellrowborder" valign="top" width="49.18%" headers="mcps1.1.4.1.2 "><p id="p127125791818"><a name="p127125791818"></a><a name="p127125791818"></a>VC0通道数据的CRC错误计数</p>
</td>
</tr>
<tr id="row77001187183"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p871318711819"><a name="p871318711819"></a><a name="p871318711819"></a>vc1_crc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p271319711180"><a name="p271319711180"></a><a name="p271319711180"></a>VC1通道数据的CRC错误计数</p>
</td>
</tr>
<tr id="row177001188186"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p971319711810"><a name="p971319711810"></a><a name="p971319711810"></a>vc2_crc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p87138781813"><a name="p87138781813"></a><a name="p87138781813"></a>VC2通道数据的CRC错误计数</p>
</td>
</tr>
<tr id="row3700158181818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p171387121818"><a name="p171387121818"></a><a name="p171387121818"></a>vc3_crc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p271320721819"><a name="p271320721819"></a><a name="p271320721819"></a>VC3通道数据的CRC错误计数</p>
</td>
</tr>
<tr id="row16700584182"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p187137761812"><a name="p187137761812"></a><a name="p187137761812"></a>vc0_ecc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p17713477182"><a name="p17713477182"></a><a name="p17713477182"></a>VC0通道Header的ECC已纠正的错误计数</p>
</td>
</tr>
<tr id="row570013821816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19713107111819"><a name="p19713107111819"></a><a name="p19713107111819"></a>vc1_ecc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19713172181"><a name="p19713172181"></a><a name="p19713172181"></a>VC1通道Header的ECC已纠正的错误计数</p>
</td>
</tr>
<tr id="row5699148191816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p97131716187"><a name="p97131716187"></a><a name="p97131716187"></a>vc2_ecc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p87131079182"><a name="p87131079182"></a><a name="p87131079182"></a>VC2通道Header的ECC已纠正的错误计数</p>
</td>
</tr>
<tr id="row969914841814"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p071310791815"><a name="p071310791815"></a><a name="p071310791815"></a>vc3_ecc_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p87136741817"><a name="p87136741817"></a><a name="p87136741817"></a>VC3通道Header的ECC已纠正的错误计数</p>
</td>
</tr>
<tr id="row1699108201816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p7713775189"><a name="p7713775189"></a><a name="p7713775189"></a>vc0_frm_num_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3713147141810"><a name="p3713147141810"></a><a name="p3713147141810"></a>VC0的帧序错误计数</p>
</td>
</tr>
<tr id="row186995810181"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18713107151813"><a name="p18713107151813"></a><a name="p18713107151813"></a>vc1_frm_num_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1871447141817"><a name="p1871447141817"></a><a name="p1871447141817"></a>VC1的帧序错误计数</p>
</td>
</tr>
<tr id="row76994851817"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1071467141810"><a name="p1071467141810"></a><a name="p1071467141810"></a>vc2_frm_num_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p27141974185"><a name="p27141974185"></a><a name="p27141974185"></a>VC2的帧序错误计数</p>
</td>
</tr>
<tr id="row1269911811810"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1714187141820"><a name="p1714187141820"></a><a name="p1714187141820"></a>vc3_frm_num_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1471457191819"><a name="p1471457191819"></a><a name="p1471457191819"></a>VC3的帧序错误计数</p>
</td>
</tr>
<tr id="row176992851818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p57145714180"><a name="p57145714180"></a><a name="p57145714180"></a>vc0_frm_mismatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4714207141818"><a name="p4714207141818"></a><a name="p4714207141818"></a>VC0通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row469908191819"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p871497111818"><a name="p871497111818"></a><a name="p871497111818"></a>vc1_frm_mismatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p471411717189"><a name="p471411717189"></a><a name="p471411717189"></a>VC1通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row1369910821818"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1671416717187"><a name="p1671416717187"></a><a name="p1671416717187"></a>vc2_frm_mismatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p177143714187"><a name="p177143714187"></a><a name="p177143714187"></a>VC2通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row56984819181"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p97147781817"><a name="p97147781817"></a><a name="p97147781817"></a>vc3_frm_mismatch</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p271412751820"><a name="p271412751820"></a><a name="p271412751820"></a>VC3通道的帧起始与帧结束短包不匹配计数</p>
</td>
</tr>
<tr id="row56982811816"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p6714673187"><a name="p6714673187"></a><a name="p6714673187"></a>vsync_cnt</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p5714278189"><a name="p5714278189"></a><a name="p5714278189"></a>MIPI CTR vsync中断计数</p>
</td>
</tr>
<tr id="row196982820181"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1371417121820"><a name="p1371417121820"></a><a name="p1371417121820"></a>rd_data_fifo_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p271517781819"><a name="p271517781819"></a><a name="p271517781819"></a>MIPI CTRL读数据FIFO中断计数</p>
</td>
</tr>
<tr id="row186988861815"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p177153721816"><a name="p177153721816"></a><a name="p177153721816"></a>wr_data_fifo_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p157152717183"><a name="p157152717183"></a><a name="p157152717183"></a>MIPI CTRL写数据FIFO中断计数</p>
</td>
</tr>
<tr id="row1969815813182"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p271577171817"><a name="p271577171817"></a><a name="p271577171817"></a>rd_cmd_fifo_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p127151473184"><a name="p127151473184"></a><a name="p127151473184"></a>MIPI CTRL读命令FIFO中断计数</p>
</td>
</tr>
<tr id="row269878171819"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p171587171810"><a name="p171587171810"></a><a name="p171587171810"></a>wr_cmd_fifo_err</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p171517710187"><a name="p171517710187"></a><a name="p171517710187"></a>MIPI CTRL写命令FIFO中断计数</p>
</td>
</tr>
<tr id="row15698138141812"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p371514791812"><a name="p371514791812"></a><a name="p371514791812"></a>data_fifo_n_emt</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p7715070187"><a name="p7715070187"></a><a name="p7715070187"></a>MIPI CTRL数据同步时存在重叠</p>
</td>
</tr>
<tr id="row86981385183"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p147155781815"><a name="p147155781815"></a><a name="p147155781815"></a>cmd_fifo_n_emt</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1671511741818"><a name="p1671511741818"></a><a name="p1671511741818"></a>MIPI CTRL同步命令存在重叠</p>
</td>
</tr>
<tr id="row1169748141815"><td class="cellrowborder" rowspan="5" valign="top" width="20.64%" headers="mcps1.1.4.1.1 "><p id="p177166711814"><a name="p177166711814"></a><a name="p177166711814"></a>align_err</p>
</td>
<td class="cellrowborder" valign="top" width="30.18%" headers="mcps1.1.4.1.1 "><p id="p197171472181"><a name="p197171472181"></a><a name="p197171472181"></a>fifo_ovfl</p>
</td>
<td class="cellrowborder" valign="top" width="49.18%" headers="mcps1.1.4.1.2 "><p id="p20717473184"><a name="p20717473184"></a><a name="p20717473184"></a>FIFO溢出</p>
</td>
</tr>
<tr id="row5697178141813"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18717117131811"><a name="p18717117131811"></a><a name="p18717117131811"></a>lane0_fifo_ovfl</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p57178761813"><a name="p57178761813"></a><a name="p57178761813"></a>Lane0 FIFO溢出</p>
</td>
</tr>
<tr id="row9697108171815"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p671715711810"><a name="p671715711810"></a><a name="p671715711810"></a>lane1_fifo_ovfl</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1371719714188"><a name="p1371719714188"></a><a name="p1371719714188"></a>Lane1 FIFO溢出</p>
</td>
</tr>
<tr id="row1969619841820"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1071716716185"><a name="p1071716716185"></a><a name="p1071716716185"></a>lane2_fifo_ovfl</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1771719741816"><a name="p1771719741816"></a><a name="p1771719741816"></a>Lane2 FIFO溢出</p>
</td>
</tr>
<tr id="row196969817188"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p371757111816"><a name="p371757111816"></a><a name="p371757111816"></a>lane3_fifo_ovfl</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p371707161819"><a name="p371707161819"></a><a name="p371707161819"></a>Lane3 FIFO溢出</p>
</td>
</tr>
<tr id="row37993842819"><td class="cellrowborder" valign="top" width="20.64%" headers="mcps1.1.4.1.1 "><p id="p137996832814"><a name="p137996832814"></a><a name="p137996832814"></a>diagnosis</p>
</td>
<td class="cellrowborder" valign="top" width="30.18%" headers="mcps1.1.4.1.1 "><p id="p12799517103016"><a name="p12799517103016"></a><a name="p12799517103016"></a>从mipi rx控制器角度对接收数据的初步诊断</p>
</td>
<td class="cellrowborder" valign="top" width="49.18%" headers="mcps1.1.4.1.2 "><p id="p2800183289"><a name="p2800183289"></a><a name="p2800183289"></a>仅用于辅助定位问题，具体问题原因以上述错误中断为准</p>
</td>
</tr>
</tbody>
</table>

### MIPI\_TX Proc信息<a name="ZH-CN_TOPIC_0000001338836378"></a>

MIPI\_TX的proc信息主要有：MIPI\_TX设备模块参数、MIPI\_TX设备配置信息、MIPI\_TX时序配置信息、MIPI\_TX设备状态信息。

【调试信息】

```
Module: [MIPI_TX], Build Time[Sep 15 2022, 10:05:54]
----------mipi_tx module config------------------------
smooth
0

----------mipi_tx dev config---------------------------
devno   lane0   lane1   lane2   lane3    output_mode  phy_data_rate pixel_clk(KHz)     video_mode     output_fmt     clklane_continue_mode
0       0       1       2       3              1            378          60000              0              3           
   NON-CONTINUE

----------mipi_tx sync config---------------------------
hact           hbp           hfp           hsa          vact           vbp           vfp           vsa
800            20            32            20          1280             6             8             4

----------mipi_tx pn_swap config------------------------
      lane0_pn      lane1_pn      lane2_pn      lane3_pn
             0             0             0             0

----------mipi_tx dev status---------------------------
width  height horiall vertall     hbp     hsa     vsa  sync_check
800    1280     843    1298     824      32       4           0
```

【调试信息分析】

MIPI\_TX模块参数、MIPI\_TX设备配置信息、MIPI\_TX时序配置信息等为设备启动前通过接口配置的信息；MIPI\_TX设备状态信息是设备运行时检测到的部分时序信息：有效宽高、水平总宽度、垂直总高度。

【参数说明】

<a name="table1168mcpsimp"></a>
<table><thead align="left"><tr id="row1174mcpsimp"><th class="cellrowborder" colspan="2" valign="top" id="mcps1.1.4.1.1"><p id="p1176mcpsimp"><a name="p1176mcpsimp"></a><a name="p1176mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.1.4.1.2"><p id="p1178mcpsimp"><a name="p1178mcpsimp"></a><a name="p1178mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1180mcpsimp"><td class="cellrowborder" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p1182mcpsimp"><a name="p1182mcpsimp"></a><a name="p1182mcpsimp"></a>mipi_tx module config</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p1184mcpsimp"><a name="p1184mcpsimp"></a><a name="p1184mcpsimp"></a>smooth</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p1186mcpsimp"><a name="p1186mcpsimp"></a><a name="p1186mcpsimp"></a>平滑过渡标记：</p>
<p id="p1187mcpsimp"><a name="p1187mcpsimp"></a><a name="p1187mcpsimp"></a>0：关闭。</p>
<p id="p1188mcpsimp"><a name="p1188mcpsimp"></a><a name="p1188mcpsimp"></a>1：开启。</p>
</td>
</tr>
<tr id="row1189mcpsimp"><td class="cellrowborder" rowspan="8" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p1191mcpsimp"><a name="p1191mcpsimp"></a><a name="p1191mcpsimp"></a>mipi_tx dev config</p>
<p id="p9330152013229"><a name="p9330152013229"></a><a name="p9330152013229"></a></p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p1193mcpsimp"><a name="p1193mcpsimp"></a><a name="p1193mcpsimp"></a>devno</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p1195mcpsimp"><a name="p1195mcpsimp"></a><a name="p1195mcpsimp"></a>设备号。</p>
</td>
</tr>
<tr id="row1196mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1198mcpsimp"><a name="p1198mcpsimp"></a><a name="p1198mcpsimp"></a>lane0</p>
<p id="p1199mcpsimp"><a name="p1199mcpsimp"></a><a name="p1199mcpsimp"></a>lane1</p>
<p id="p1200mcpsimp"><a name="p1200mcpsimp"></a><a name="p1200mcpsimp"></a>lane2</p>
<p id="p1201mcpsimp"><a name="p1201mcpsimp"></a><a name="p1201mcpsimp"></a>lane3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1203mcpsimp"><a name="p1203mcpsimp"></a><a name="p1203mcpsimp"></a>&gt;=0：lane号码。</p>
<p id="p1204mcpsimp"><a name="p1204mcpsimp"></a><a name="p1204mcpsimp"></a>-1：禁用。</p>
</td>
</tr>
<tr id="row1205mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1207mcpsimp"><a name="p1207mcpsimp"></a><a name="p1207mcpsimp"></a>output_mode</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1209mcpsimp"><a name="p1209mcpsimp"></a><a name="p1209mcpsimp"></a>0: csi mode</p>
<p id="p1210mcpsimp"><a name="p1210mcpsimp"></a><a name="p1210mcpsimp"></a>1: dsi video mode</p>
<p id="p1211mcpsimp"><a name="p1211mcpsimp"></a><a name="p1211mcpsimp"></a>2: dsi command mode</p>
</td>
</tr>
<tr id="row1212mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1214mcpsimp"><a name="p1214mcpsimp"></a><a name="p1214mcpsimp"></a>phy_data_rate</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1216mcpsimp"><a name="p1216mcpsimp"></a><a name="p1216mcpsimp"></a>Phy数据率。</p>
</td>
</tr>
<tr id="row1217mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1219mcpsimp"><a name="p1219mcpsimp"></a><a name="p1219mcpsimp"></a>pixel_clk(KHz)</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1221mcpsimp"><a name="p1221mcpsimp"></a><a name="p1221mcpsimp"></a>像素时钟(单位KHz)。</p>
</td>
</tr>
<tr id="row1222mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1224mcpsimp"><a name="p1224mcpsimp"></a><a name="p1224mcpsimp"></a>video_mode</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1226mcpsimp"><a name="p1226mcpsimp"></a><a name="p1226mcpsimp"></a>0: BURST_MODE</p>
<p id="p1227mcpsimp"><a name="p1227mcpsimp"></a><a name="p1227mcpsimp"></a>1: NON_BURST_MODE_SYNC_PULSES</p>
<p id="p1228mcpsimp"><a name="p1228mcpsimp"></a><a name="p1228mcpsimp"></a>2: NON_BURST_MODE_SYNC_EVENTS</p>
</td>
</tr>
<tr id="row1229mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1231mcpsimp"><a name="p1231mcpsimp"></a><a name="p1231mcpsimp"></a>output_fmt</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1233mcpsimp"><a name="p1233mcpsimp"></a><a name="p1233mcpsimp"></a>0: OUT_FORMAT_RGB_16BIT</p>
<p id="p1234mcpsimp"><a name="p1234mcpsimp"></a><a name="p1234mcpsimp"></a>1: OUT_FORMAT_RGB_18BIT</p>
<p id="p1235mcpsimp"><a name="p1235mcpsimp"></a><a name="p1235mcpsimp"></a>2: OUT_FORMAT_RGB_18BIT_LOOSELY</p>
<p id="p1236mcpsimp"><a name="p1236mcpsimp"></a><a name="p1236mcpsimp"></a>3: OUT_FORMAT_RGB_24BIT</p>
<p id="p1237mcpsimp"><a name="p1237mcpsimp"></a><a name="p1237mcpsimp"></a>4: OUT_FORMAT_YUV420_12BIT</p>
<p id="p1238mcpsimp"><a name="p1238mcpsimp"></a><a name="p1238mcpsimp"></a>5: OUT_FORMAT_YUV422_16BIT</p>
<p id="p1239mcpsimp"><a name="p1239mcpsimp"></a><a name="p1239mcpsimp"></a>6: OUT_FORMAT_YUV420_8BIT_NORMAL</p>
<p id="p1240mcpsimp"><a name="p1240mcpsimp"></a><a name="p1240mcpsimp"></a>7: OUT_FORMAT_YUV420_8BIT_LEGACY</p>
<p id="p1241mcpsimp"><a name="p1241mcpsimp"></a><a name="p1241mcpsimp"></a>8: OUT_FORMAT_YUV422_8BIT</p>
<p id="p1242mcpsimp"><a name="p1242mcpsimp"></a><a name="p1242mcpsimp"></a>9: OUT_FORMAT_RGB_888</p>
<p id="p1243mcpsimp"><a name="p1243mcpsimp"></a><a name="p1243mcpsimp"></a>10: OUT_FORMAT_RAW_8BIT</p>
<p id="p1244mcpsimp"><a name="p1244mcpsimp"></a><a name="p1244mcpsimp"></a>11: OUT_FORMAT_RAW_10BIT</p>
<p id="p1245mcpsimp"><a name="p1245mcpsimp"></a><a name="p1245mcpsimp"></a>12: OUT_FORMAT_RAW_12BIT</p>
<p id="p1246mcpsimp"><a name="p1246mcpsimp"></a><a name="p1246mcpsimp"></a>13: OUT_FORMAT_RAW_14BIT</p>
<p id="p1247mcpsimp"><a name="p1247mcpsimp"></a><a name="p1247mcpsimp"></a>14: OUT_FORMAT_RAW_16BIT</p>
</td>
</tr>
<tr id="row1533012209228"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p93313209228"><a name="p93313209228"></a><a name="p93313209228"></a>clklane_continue_mode</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18171115113255"><a name="p18171115113255"></a><a name="p18171115113255"></a>MIPITX的连续模式</p>
<p id="p2250154842518"><a name="p2250154842518"></a><a name="p2250154842518"></a>0：MIPI_TX_CLK_LANE_CONTINUE</p>
<p id="p1331172014226"><a name="p1331172014226"></a><a name="p1331172014226"></a>1：MIPI_TX_CLK_LANE_NON_CONTINUE</p>
</td>
</tr>
<tr id="row1248mcpsimp"><td class="cellrowborder" rowspan="8" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p1250mcpsimp"><a name="p1250mcpsimp"></a><a name="p1250mcpsimp"></a>mipi_tx sync config</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p1252mcpsimp"><a name="p1252mcpsimp"></a><a name="p1252mcpsimp"></a>hact</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p1254mcpsimp"><a name="p1254mcpsimp"></a><a name="p1254mcpsimp"></a>水平有效区。</p>
</td>
</tr>
<tr id="row1255mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1257mcpsimp"><a name="p1257mcpsimp"></a><a name="p1257mcpsimp"></a>hbp</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1259mcpsimp"><a name="p1259mcpsimp"></a><a name="p1259mcpsimp"></a>水平后消隐区。</p>
</td>
</tr>
<tr id="row1260mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1262mcpsimp"><a name="p1262mcpsimp"></a><a name="p1262mcpsimp"></a>hfp</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1264mcpsimp"><a name="p1264mcpsimp"></a><a name="p1264mcpsimp"></a>水平前消隐区。</p>
</td>
</tr>
<tr id="row1265mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1267mcpsimp"><a name="p1267mcpsimp"></a><a name="p1267mcpsimp"></a>hsa</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1269mcpsimp"><a name="p1269mcpsimp"></a><a name="p1269mcpsimp"></a>水平同步脉冲区。</p>
</td>
</tr>
<tr id="row1270mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1272mcpsimp"><a name="p1272mcpsimp"></a><a name="p1272mcpsimp"></a>vact</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1274mcpsimp"><a name="p1274mcpsimp"></a><a name="p1274mcpsimp"></a>垂直有效区。</p>
</td>
</tr>
<tr id="row1275mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1277mcpsimp"><a name="p1277mcpsimp"></a><a name="p1277mcpsimp"></a>vbp</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1279mcpsimp"><a name="p1279mcpsimp"></a><a name="p1279mcpsimp"></a>垂直后消隐区。</p>
</td>
</tr>
<tr id="row1280mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1282mcpsimp"><a name="p1282mcpsimp"></a><a name="p1282mcpsimp"></a>vfp</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1284mcpsimp"><a name="p1284mcpsimp"></a><a name="p1284mcpsimp"></a>垂直前消隐区。</p>
</td>
</tr>
<tr id="row1285mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1287mcpsimp"><a name="p1287mcpsimp"></a><a name="p1287mcpsimp"></a>vsa</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1289mcpsimp"><a name="p1289mcpsimp"></a><a name="p1289mcpsimp"></a>垂直同步脉冲区。</p>
</td>
</tr>
<tr id="row82431814172310"><td class="cellrowborder" rowspan="4" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p1924361482317"><a name="p1924361482317"></a><a name="p1924361482317"></a>mipi_tx pn_swap config</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p162431914122313"><a name="p162431914122313"></a><a name="p162431914122313"></a>lane0_pn</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p144508492520"><a name="p144508492520"></a><a name="p144508492520"></a>lane0 pn互换状态，</p>
<p id="p1424331422313"><a name="p1424331422313"></a><a name="p1424331422313"></a>0：不互换；1：互换</p>
</td>
</tr>
<tr id="row1624315141234"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p122444141239"><a name="p122444141239"></a><a name="p122444141239"></a>lane1_pn</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1424461412315"><a name="p1424461412315"></a><a name="p1424461412315"></a>lane1 pn互换状态，</p>
<p id="p4723357102511"><a name="p4723357102511"></a><a name="p4723357102511"></a>0：不互换；1：互换</p>
</td>
</tr>
<tr id="row11244151482315"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1924411422320"><a name="p1924411422320"></a><a name="p1924411422320"></a>lane2_pn</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p7244414162317"><a name="p7244414162317"></a><a name="p7244414162317"></a>lane2 pn互换状态，</p>
<p id="p1631248112612"><a name="p1631248112612"></a><a name="p1631248112612"></a>0：不互换；1：互换</p>
</td>
</tr>
<tr id="row1244214202310"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p72441814172319"><a name="p72441814172319"></a><a name="p72441814172319"></a>lane3_pn</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p11244614122310"><a name="p11244614122310"></a><a name="p11244614122310"></a>lane3 pn互换状态，</p>
<p id="p1790118972613"><a name="p1790118972613"></a><a name="p1790118972613"></a>0：不互换；1：互换</p>
</td>
</tr>
<tr id="row1290mcpsimp"><td class="cellrowborder" rowspan="8" valign="top" width="14.000000000000002%" headers="mcps1.1.4.1.1 "><p id="p1292mcpsimp"><a name="p1292mcpsimp"></a><a name="p1292mcpsimp"></a>mipi_tx dev status</p>
<p id="p16166201312523"><a name="p16166201312523"></a><a name="p16166201312523"></a></p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p1294mcpsimp"><a name="p1294mcpsimp"></a><a name="p1294mcpsimp"></a>width</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p1296mcpsimp"><a name="p1296mcpsimp"></a><a name="p1296mcpsimp"></a>检测到的宽。</p>
</td>
</tr>
<tr id="row1297mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1299mcpsimp"><a name="p1299mcpsimp"></a><a name="p1299mcpsimp"></a>height</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1301mcpsimp"><a name="p1301mcpsimp"></a><a name="p1301mcpsimp"></a>检测到的高。</p>
</td>
</tr>
<tr id="row1302mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1304mcpsimp"><a name="p1304mcpsimp"></a><a name="p1304mcpsimp"></a>horiall</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1306mcpsimp"><a name="p1306mcpsimp"></a><a name="p1306mcpsimp"></a>水平总宽。</p>
</td>
</tr>
<tr id="row1307mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1309mcpsimp"><a name="p1309mcpsimp"></a><a name="p1309mcpsimp"></a>vertall</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1311mcpsimp"><a name="p1311mcpsimp"></a><a name="p1311mcpsimp"></a>垂直总高。</p>
</td>
</tr>
<tr id="row1312mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1314mcpsimp"><a name="p1314mcpsimp"></a><a name="p1314mcpsimp"></a>hbp</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1316mcpsimp"><a name="p1316mcpsimp"></a><a name="p1316mcpsimp"></a>水平前肩。</p>
</td>
</tr>
<tr id="row1317mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1319mcpsimp"><a name="p1319mcpsimp"></a><a name="p1319mcpsimp"></a>hsa</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1321mcpsimp"><a name="p1321mcpsimp"></a><a name="p1321mcpsimp"></a>水平同步脉冲个数。</p>
</td>
</tr>
<tr id="row1322mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1324mcpsimp"><a name="p1324mcpsimp"></a><a name="p1324mcpsimp"></a>vsa</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1326mcpsimp"><a name="p1326mcpsimp"></a><a name="p1326mcpsimp"></a>垂直同步脉冲个数。</p>
</td>
</tr>
<tr id="row191660138523"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p161664131522"><a name="p161664131522"></a><a name="p161664131522"></a>sync_check</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4166191355211"><a name="p4166191355211"></a><a name="p4166191355211"></a>时序参数校验。</p>
<p id="p1264451135211"><a name="p1264451135211"></a><a name="p1264451135211"></a>将检测到的数值和配置数值进行对比，如相同则为1，不同则为0。</p>
</td>
</tr>
</tbody>
</table>

## FAQ<a name="ZH-CN_TOPIC_0000001338676466"></a>

MIPI具体规格请参考芯片手册。

-   **[MIPI RX Lane id如何配置](#ZH-CN_TOPIC_0000001338836394)**  

-   **[MIPI TX Lane id如何配置](#ZH-CN_TOPIC_0000001389156421)**  

-   **[MIPI频率说明](#ZH-CN_TOPIC_0000001389076305)**  

-   **[MIPI\_RX自诊断信息](#ZH-CN_TOPIC_0000001796774128)**  

-   **[MIPI\_RX Debug](#ZH-CN_TOPIC_0000001843573101)**  

-   **[Proc定位建议](#ZH-CN_TOPIC_0000001796933876)**  

-   **[LVDS配置示例](#ZH-CN_TOPIC_0000001968697196)**  

-   **[MIPI mipirx问题定位参考](#ZH-CN_TOPIC_0000001988400600)**  

-   **[MIPI mipitx问题定位参考](#ZH-CN_TOPIC_0000002344707173)**  

### MIPI RX Lane id如何配置<a name="ZH-CN_TOPIC_0000001338836394"></a>

Lane id的配置对应[mipi\_dev\_attr\_t](#ZH-CN_TOPIC_0000001338676474)中的short lane\_id\[[MIPI\_LANE\_NUM](#ZH-CN_TOPIC_0000001388956385)\]，其中lane\_id数组的索引号表示的是sensor的Lane ID，lane\_id数组的值表示的是MIPI的Lane ID。

对接sensor时，未使用的lane将其对应的lane\_id配置为-1。配置lane\_id还可以调整数据通道顺序，**根据硬件单板与实际sensor输出通道的对应关系调整lane\_id的配置。**

下面举例进行说明，例如MIPI与sensor的引脚硬件连接如[表1](#_Ref452366512)所示。

**表 1**  Sensor与MIPI\_RX管脚关系

<a name="_Ref452366512"></a>
<table><thead align="left"><tr id="row1602mcpsimp"><th class="cellrowborder" valign="top" width="34.239999999999995%" id="mcps1.2.3.1.1"><p id="p1604mcpsimp"><a name="p1604mcpsimp"></a><a name="p1604mcpsimp"></a>MIPI Lane管脚</p>
</th>
<th class="cellrowborder" valign="top" width="65.75999999999999%" id="mcps1.2.3.1.2"><p id="p1606mcpsimp"><a name="p1606mcpsimp"></a><a name="p1606mcpsimp"></a>sensor管脚</p>
</th>
</tr>
</thead>
<tbody><tr id="row1608mcpsimp"><td class="cellrowborder" valign="top" width="34.239999999999995%" headers="mcps1.2.3.1.1 "><p id="p1610mcpsimp"><a name="p1610mcpsimp"></a><a name="p1610mcpsimp"></a>MIPI_RX1_D0</p>
</td>
<td class="cellrowborder" valign="top" width="65.75999999999999%" headers="mcps1.2.3.1.2 "><p id="p1612mcpsimp"><a name="p1612mcpsimp"></a><a name="p1612mcpsimp"></a>Lane 0</p>
</td>
</tr>
<tr id="row1613mcpsimp"><td class="cellrowborder" valign="top" width="34.239999999999995%" headers="mcps1.2.3.1.1 "><p id="p1615mcpsimp"><a name="p1615mcpsimp"></a><a name="p1615mcpsimp"></a>MIPI_RX1_D1</p>
</td>
<td class="cellrowborder" valign="top" width="65.75999999999999%" headers="mcps1.2.3.1.2 "><p id="p1617mcpsimp"><a name="p1617mcpsimp"></a><a name="p1617mcpsimp"></a>Lane 1</p>
</td>
</tr>
<tr id="row1618mcpsimp"><td class="cellrowborder" valign="top" width="34.239999999999995%" headers="mcps1.2.3.1.1 "><p id="p1620mcpsimp"><a name="p1620mcpsimp"></a><a name="p1620mcpsimp"></a>MIPI_RX1_D2</p>
</td>
<td class="cellrowborder" valign="top" width="65.75999999999999%" headers="mcps1.2.3.1.2 "><p id="p1622mcpsimp"><a name="p1622mcpsimp"></a><a name="p1622mcpsimp"></a>Lane 2</p>
</td>
</tr>
<tr id="row1623mcpsimp"><td class="cellrowborder" valign="top" width="34.239999999999995%" headers="mcps1.2.3.1.1 "><p id="p1625mcpsimp"><a name="p1625mcpsimp"></a><a name="p1625mcpsimp"></a>MIPI_RX1_D3</p>
</td>
<td class="cellrowborder" valign="top" width="65.75999999999999%" headers="mcps1.2.3.1.2 "><p id="p1627mcpsimp"><a name="p1627mcpsimp"></a><a name="p1627mcpsimp"></a>Lane 3</p>
</td>
</tr>
</tbody>
</table>

MIPI的最大Lane数为8，理解为sensor的Lane数目最多8个，由于sensor实际只有4个Lane，只输出数据到MIPI的4个Lane，需要将sensor未连接的或者不存在的Lane的lane\_id配置为-1，所以lane\_id配置如下：

![](figures/3.png)

如果Sensor的Lane id和MIPI\_RX的Lane id线序不是一一对应，则存在乱序配置的场景，下面举例进行说明乱序场景下Lane id该如何配置。

**图 1**  Sensor场景下Lane id 配置<a name="fig1195453105313"></a>  
![](figures/Sensor场景下Lane-id-配置.png "Sensor场景下Lane-id-配置")

如[图1](#fig1195453105313)所示，sensor的lane 0对应MIPI\_RX的lane 1，sensor的lane 1对应MIPI\_RX的lane 0，该场景的lane id的配置为\{1, 0, 2, 3\}，也可表示为

```
lane_id[0] = 1; // 索引号表示sensor的lane id，值表示MIPI_RX的lane id
lane_id[1] = 0;
lane_id[2] = 2;
lane_id[3] = 3;
```

其中lane\_id\[0\]中的0表示的是sensor的lane ID，lane\_id\[0\] = 1中的1则表示MIPI\_RX的lane ID。

【注意事项】

sensor非标接入时注意事项：

-   非标接入指接入的实际sensor lane数小于对应hs\_mode lane分布模式下DEV对应lane数，如4+4模式下，dev0对接1lane sensor或2lane sensor，不推荐非标接入场景。
-   仅支持1,2,4,6,8 lane sensor，其他lane数sensor接入不支持。
-   8 lane模式下接入1,2,4 lane sensor时，不支持跨phy混合使用lane，请使用lane0\~3或者4\~7。
-   8 lane模式下接入6 lane sensor时，仅支持4+2/2+4跨phy混合使用。
-   单lane sensor可使用lane 0/1/4/5，双lane sensor优先使用0,2/1,3/4,6/5,7，如有需要也可使用0,1/4,5。

### MIPI TX Lane id如何配置<a name="ZH-CN_TOPIC_0000001389156421"></a>

Lane id的配置对应[combo\_dev\_cfg\_t](#ZH-CN_TOPIC_0000001389156405)中的short lane\_id\[[LANE\_MAX\_NUM](#ZH-CN_TOPIC_0000001338996386)\]，其中lane\_id数组的索引号即数组下标表示的是 MIPI TX 的Lane ID。lane\_id数组的值表示的是 MIPI TX 对端设备的Lane ID。

对接屏幕时，未使用的lane将其对应的lane\_id配置为-1。配置lane\_id还可以调整数据通道顺序，**根据硬件单板与实际屏幕输出通道的对应关系调整lane\_id的配置。**

下面举例进行说明，例如MIPI TX与屏幕的引脚硬件连接如[表1](#table1041mcpsimp)所示。

**表 1**  4lane屏幕与MIPI\_TX管脚关系

<a name="table1041mcpsimp"></a>
<table><thead align="left"><tr id="row1047mcpsimp"><th class="cellrowborder" valign="top" width="62%" id="mcps1.2.3.1.1"><p id="p1049mcpsimp"><a name="p1049mcpsimp"></a><a name="p1049mcpsimp"></a>MIPI TX Lane管脚</p>
</th>
<th class="cellrowborder" valign="top" width="38%" id="mcps1.2.3.1.2"><p id="p1051mcpsimp"><a name="p1051mcpsimp"></a><a name="p1051mcpsimp"></a>屏幕管脚</p>
</th>
</tr>
</thead>
<tbody><tr id="row1053mcpsimp"><td class="cellrowborder" valign="top" width="62%" headers="mcps1.2.3.1.1 "><p id="p1055mcpsimp"><a name="p1055mcpsimp"></a><a name="p1055mcpsimp"></a>MIPI_TX_D2</p>
</td>
<td class="cellrowborder" valign="top" width="38%" headers="mcps1.2.3.1.2 "><p id="p1057mcpsimp"><a name="p1057mcpsimp"></a><a name="p1057mcpsimp"></a>dev_lane0</p>
</td>
</tr>
<tr id="row1058mcpsimp"><td class="cellrowborder" valign="top" width="62%" headers="mcps1.2.3.1.1 "><p id="p1060mcpsimp"><a name="p1060mcpsimp"></a><a name="p1060mcpsimp"></a>MIPI_TX_D3</p>
</td>
<td class="cellrowborder" valign="top" width="38%" headers="mcps1.2.3.1.2 "><p id="p1062mcpsimp"><a name="p1062mcpsimp"></a><a name="p1062mcpsimp"></a>dev_lane1</p>
</td>
</tr>
<tr id="row1063mcpsimp"><td class="cellrowborder" valign="top" width="62%" headers="mcps1.2.3.1.1 "><p id="p1065mcpsimp"><a name="p1065mcpsimp"></a><a name="p1065mcpsimp"></a>MIPI_TX_D0</p>
</td>
<td class="cellrowborder" valign="top" width="38%" headers="mcps1.2.3.1.2 "><p id="p1067mcpsimp"><a name="p1067mcpsimp"></a><a name="p1067mcpsimp"></a>dev_lane2</p>
</td>
</tr>
<tr id="row1068mcpsimp"><td class="cellrowborder" valign="top" width="62%" headers="mcps1.2.3.1.1 "><p id="p1070mcpsimp"><a name="p1070mcpsimp"></a><a name="p1070mcpsimp"></a>MIPI_TX_D1</p>
</td>
<td class="cellrowborder" valign="top" width="38%" headers="mcps1.2.3.1.2 "><p id="p1072mcpsimp"><a name="p1072mcpsimp"></a><a name="p1072mcpsimp"></a>dev_lane3</p>
</td>
</tr>
</tbody>
</table>

MIPI TX的最大Lane数为4，屏幕实际可能有4、2个Lane，只使用到MIPI TX的4个Lane或2个lane，需要将屏幕端未连接的或者不存在的Lane的lane\_id配置为-1，所以4lane屏幕时，lane\_id配置如下：

**图 1**  4lane屏幕时，lane\_id配置<a name="fig266253917556"></a>  
![](figures/4lane屏幕时-lane_id配置.png "4lane屏幕时-lane_id配置")

**表 2**  2lane屏幕与MIPI\_TX管脚关系

<a name="table1076mcpsimp"></a>
<table><thead align="left"><tr id="row1082mcpsimp"><th class="cellrowborder" valign="top" width="62%" id="mcps1.2.3.1.1"><p id="p1084mcpsimp"><a name="p1084mcpsimp"></a><a name="p1084mcpsimp"></a>MIPI TX Lane管脚</p>
</th>
<th class="cellrowborder" valign="top" width="38%" id="mcps1.2.3.1.2"><p id="p1086mcpsimp"><a name="p1086mcpsimp"></a><a name="p1086mcpsimp"></a>屏幕管脚</p>
</th>
</tr>
</thead>
<tbody><tr id="row1088mcpsimp"><td class="cellrowborder" valign="top" width="62%" headers="mcps1.2.3.1.1 "><p id="p1090mcpsimp"><a name="p1090mcpsimp"></a><a name="p1090mcpsimp"></a>MIPI_TX_D1</p>
</td>
<td class="cellrowborder" valign="top" width="38%" headers="mcps1.2.3.1.2 "><p id="p1092mcpsimp"><a name="p1092mcpsimp"></a><a name="p1092mcpsimp"></a>dev_lane0</p>
</td>
</tr>
<tr id="row1093mcpsimp"><td class="cellrowborder" valign="top" width="62%" headers="mcps1.2.3.1.1 "><p id="p1095mcpsimp"><a name="p1095mcpsimp"></a><a name="p1095mcpsimp"></a>MIPI_TX_D0</p>
</td>
<td class="cellrowborder" valign="top" width="38%" headers="mcps1.2.3.1.2 "><p id="p1097mcpsimp"><a name="p1097mcpsimp"></a><a name="p1097mcpsimp"></a>dev_lane1</p>
</td>
</tr>
<tr id="row1098mcpsimp"><td class="cellrowborder" valign="top" width="62%" headers="mcps1.2.3.1.1 "><p id="p1100mcpsimp"><a name="p1100mcpsimp"></a><a name="p1100mcpsimp"></a>MIPI_TX_D2</p>
</td>
<td class="cellrowborder" valign="top" width="38%" headers="mcps1.2.3.1.2 "><p id="p1102mcpsimp"><a name="p1102mcpsimp"></a><a name="p1102mcpsimp"></a>未连接</p>
</td>
</tr>
<tr id="row1103mcpsimp"><td class="cellrowborder" valign="top" width="62%" headers="mcps1.2.3.1.1 "><p id="p1105mcpsimp"><a name="p1105mcpsimp"></a><a name="p1105mcpsimp"></a>MIPI_TX_D3</p>
</td>
<td class="cellrowborder" valign="top" width="38%" headers="mcps1.2.3.1.2 "><p id="p1107mcpsimp"><a name="p1107mcpsimp"></a><a name="p1107mcpsimp"></a>未连接</p>
</td>
</tr>
</tbody>
</table>

2lane屏幕时，lane\_id配置如下：

**图 2**  2lane屏幕时，lane\_id配置<a name="fig1274115905713"></a>  
![](figures/2lane屏幕时-lane_id配置.png "2lane屏幕时-lane_id配置")

### MIPI频率说明<a name="ZH-CN_TOPIC_0000001389076305"></a>

-   **[MIPI Lane频率与VI频率关系](#ZH-CN_TOPIC_0000001338676478)**  

#### MIPI Lane频率与VI频率关系<a name="ZH-CN_TOPIC_0000001338676478"></a>

使用MIPI多个Lanes进行数据传输，MIPI Lane的传输频率与VI处理频率如何对应，每一Lane可传输的最高速率如何计算？

-   MIPI\_Rx使用多Lane接收数据，会转成内部时序，送给VI模块进行处理，多Lane传输的数据总量不变，有这样的计算公式：

    VI\_Freq \* Pix\_Width = Lane\_Num \* MIPI\_Freq

-   其中，VI\_Freq为VI的工作时钟， Pix\_Width为像素位宽，Lane\_Num为传输lane个数，MIPI\_Freq为一个lane能接收的最大频率。
-   下面以VI工作频率为250M，MIPI数据为RAW 12, 4Lane传输为例进行说明：

    MIPI\_Freq = \(250 \* 12\) / 4 = 750

    即每个Lane最高频率为750MHz

### MIPI\_RX自诊断信息<a name="ZH-CN_TOPIC_0000001796774128"></a>

自诊断的提示信息会显示在proc下的diagnosis栏。如果没有显示任何提示，则表示根据当前已知的诊断都没有问题。

【提示说明】

<a name="table9965184794511"></a>
<table><thead align="left"><tr id="row12966647174511"><th class="cellrowborder" valign="top" width="49.59%" id="mcps1.1.3.1.1"><p id="p9966204794519"><a name="p9966204794519"></a><a name="p9966204794519"></a>提示</p>
</th>
<th class="cellrowborder" valign="top" width="50.41%" id="mcps1.1.3.1.2"><p id="p196613474451"><a name="p196613474451"></a><a name="p196613474451"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row18966124744519"><td class="cellrowborder" valign="top" width="49.59%" headers="mcps1.1.3.1.1 "><p id="p196634714456"><a name="p196634714456"></a><a name="p196634714456"></a>There is no data input for the phy module. Please check the phy configuration.</p>
</td>
<td class="cellrowborder" valign="top" width="50.41%" headers="mcps1.1.3.1.2 "><p id="p18966547174515"><a name="p18966547174515"></a><a name="p18966547174515"></a>表示PHY层没有数据，建议检查Sensor是否启动，初始化序列是否已经配置</p>
</td>
</tr>
<tr id="row16966154718453"><td class="cellrowborder" valign="top" width="49.59%" headers="mcps1.1.3.1.1 "><p id="p596613473459"><a name="p596613473459"></a><a name="p596613473459"></a>There is no data input for the mipi module. Please check the mipi configuration.</p>
</td>
<td class="cellrowborder" valign="top" width="50.41%" headers="mcps1.1.3.1.2 "><p id="p1596611474456"><a name="p1596611474456"></a><a name="p1596611474456"></a>仅在MIPI模式下生效。表示经过MIPI解析后没有数据，mipi 的配置以及sensor的配置。可以排查下mipi_ph，也就是mipi的包头的数据格式与mipi配置的包头数据格式是否一致</p>
</td>
</tr>
<tr id="row09661747104516"><td class="cellrowborder" valign="top" width="49.59%" headers="mcps1.1.3.1.1 "><p id="p1966184713451"><a name="p1966184713451"></a><a name="p1966184713451"></a>There is no data input for the lvds module. Please check the lvds configuration.</p>
</td>
<td class="cellrowborder" valign="top" width="50.41%" headers="mcps1.1.3.1.2 "><p id="p109664473454"><a name="p109664473454"></a><a name="p109664473454"></a>仅在LVDS模式下生效。表示lvds没有解析到数据，建议检查一下lvds的配置，重点检查同步码是否配置正确。</p>
</td>
</tr>
<tr id="row20966047184513"><td class="cellrowborder" valign="top" width="49.59%" headers="mcps1.1.3.1.1 "><p id="p79661847144517"><a name="p79661847144517"></a><a name="p79661847144517"></a>Some of the lanes may not have data flows. Please check whether receiver and transmitter have the correct number of the lanes enabled.</p>
</td>
<td class="cellrowborder" valign="top" width="50.41%" headers="mcps1.1.3.1.2 "><p id="p1396644712451"><a name="p1396644712451"></a><a name="p1396644712451"></a>部分lane没有数据，建议检查一下lane相关的配置是否和发送端相符。</p>
</td>
</tr>
<tr id="row1896617474451"><td class="cellrowborder" valign="top" width="49.59%" headers="mcps1.1.3.1.1 "><p id="p19661947154512"><a name="p19661947154512"></a><a name="p19661947154512"></a>The signal quality of the hardware may not be good. Please check the hardware design or the transmitter's parameter.</p>
</td>
<td class="cellrowborder" valign="top" width="50.41%" headers="mcps1.1.3.1.2 "><p id="p11966174754515"><a name="p11966174754515"></a><a name="p11966174754515"></a>crc的信号不太好，建议检查一下前端硬件，比如硬件走线是否符合标准。</p>
</td>
</tr>
<tr id="row1796684712453"><td class="cellrowborder" valign="top" width="49.59%" headers="mcps1.1.3.1.1 "><p id="p1696684704510"><a name="p1696684704510"></a><a name="p1696684704510"></a>The data flow is too fast to read. The data flow speed may exceed our capacity. Please reduce the data flow speed by using smaller resolution or smaller bit width.</p>
</td>
<td class="cellrowborder" valign="top" width="50.41%" headers="mcps1.1.3.1.2 "><p id="p1796612471457"><a name="p1796612471457"></a><a name="p1796612471457"></a>数据频率太高来不及读写，可通过降低数据频率或加大消隐区等方式降频来解决。</p>
</td>
</tr>
</tbody>
</table>

### MIPI\_RX Debug<a name="ZH-CN_TOPIC_0000001843573101"></a>

Hi3519DV500/Hi3516CV610：

```
echo command      para1 para2 para3  path                   explaination                   para descrption
echo cleanerr                        > /proc/umap/mipi_rx   clean err cnt
echo openlane     0     0     0      > /proc/umap/mipi_rx   open lane                      p0(port id) p1(lane index) p2(lane value)
echo closelane    0     0            > /proc/umap/mipi_rx   close lane                     p0(port id) p1(lane index)
echo colorbar     0     1     1      > /proc/umap/mipi_rx   color bar setting              p0(0:disable, 1:enable) p1(1:stripe, 0:fade) p2(0:lvds 1:mipi)
echo cropxy       0     1     1      > /proc/umap/mipi_rx   set crop coordinate            p0(port id) p1(x-coordinate x) p2(y-coordinate)
echo cropwh       0     1     1      > /proc/umap/mipi_rx   set crop size                  p0(port id) p1(width) p2(height)
echo seteq        0     8            > /proc/umap/mipi_rx   set eq                         p0(port id) eq(0-0xF)
```

Hi3511CV100：

```
echo command      para1 para2 para3 para4 para5 path                   explaination                   para descrption
echo cleanerr                                   > /proc/umap/mipi_rx   clean err cnt
echo openlane     0     0     0                 > /proc/umap/mipi_rx   open lane                      p0(port id) p1(lane index) p2(lane value)
echo closelane    0     0                       > /proc/umap/mipi_rx   close lane                     p0(port id) p1(lane index)
echo colorbar     0     1     0     1     0x1F  > /proc/umap/mipi_rx   color bar setting              p0*(0:disable, 1:enable) p1*(0:lvds 1:mipi) p2(0:purple, 1:green) p3(0:fade, 1:stripe, 2:diagonal, 3:flat) p4(colorbar width)
echo cropxy       0     1     1                 > /proc/umap/mipi_rx   set crop coordinate            p0(port id) p1(x-coordinate x) p2(y-coordinate)
echo cropwh       0     1     1                 > /proc/umap/mipi_rx   set crop size                  p0(port id) p1(width) p2(height)
echo seteq        0     8                       > /proc/umap/mipi_rx   set eq                         p0(port id) eq(0-0xF)
```

【参数说明】

<a name="table16872103618279"></a>
<table><thead align="left"><tr id="row1587263617278"><th class="cellrowborder" valign="top" width="28.050000000000004%" id="mcps1.1.3.1.1"><p id="p087243616275"><a name="p087243616275"></a><a name="p087243616275"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="71.95%" id="mcps1.1.3.1.2"><p id="p387223692719"><a name="p387223692719"></a><a name="p387223692719"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row38721636172712"><td class="cellrowborder" valign="top" width="28.050000000000004%" headers="mcps1.1.3.1.1 "><p id="p17872236122713"><a name="p17872236122713"></a><a name="p17872236122713"></a>echo cleanerr &gt; /proc/umap/mipi_rx</p>
</td>
<td class="cellrowborder" valign="top" width="71.95%" headers="mcps1.1.3.1.2 "><p id="p13872163613274"><a name="p13872163613274"></a><a name="p13872163613274"></a>可清除当前的中断计数，便于在有大量中断上报时分辨哪些中断在持续增加</p>
</td>
</tr>
<tr id="row8872143616275"><td class="cellrowborder" valign="top" width="28.050000000000004%" headers="mcps1.1.3.1.1 "><p id="p8872236142718"><a name="p8872236142718"></a><a name="p8872236142718"></a>echo open lane 0 0 0 &gt; /proc/umap/mipi_rx</p>
</td>
<td class="cellrowborder" valign="top" width="71.95%" headers="mcps1.1.3.1.2 "><p id="p9872193612715"><a name="p9872193612715"></a><a name="p9872193612715"></a>开启Lane并配置该Lane与Sensor 的Lane对应关系</p>
<a name="ul246104516298"></a><a name="ul246104516298"></a><ul id="ul246104516298"><li>para1 表示设备id</li><li>para2 表示Sensor的Lane ID</li><li>para3 表示该Sensor Lane ID对应的MIPI_RX的Lane ID</li></ul>
</td>
</tr>
<tr id="row178722366276"><td class="cellrowborder" valign="top" width="28.050000000000004%" headers="mcps1.1.3.1.1 "><p id="p158724366272"><a name="p158724366272"></a><a name="p158724366272"></a>echo closelane 0 0 &gt; /proc/umap/mipi_rx</p>
</td>
<td class="cellrowborder" valign="top" width="71.95%" headers="mcps1.1.3.1.2 "><p id="p108731936112716"><a name="p108731936112716"></a><a name="p108731936112716"></a>关闭Lane</p>
<a name="ul67558483415"></a><a name="ul67558483415"></a><ul id="ul67558483415"><li>para1 表示设备ID</li><li>para2 表示需要关闭的MIPI_RX的Lane ID</li></ul>
</td>
</tr>
<tr id="row8873103613279"><td class="cellrowborder" valign="top" width="28.050000000000004%" headers="mcps1.1.3.1.1 "><p id="p15123173710164"><a name="p15123173710164"></a><a name="p15123173710164"></a><strong id="b1978295451611"><a name="b1978295451611"></a><a name="b1978295451611"></a>Hi3519DV500/Hi3516CV610</strong>:</p>
<p id="p687373692715"><a name="p687373692715"></a><a name="p687373692715"></a>echo colorbar 0 1 1 &gt; /proc/umap/mipi_rx</p>
<p id="p108434161617"><a name="p108434161617"></a><a name="p108434161617"></a><strong id="b0128579165"><a name="b0128579165"></a><a name="b0128579165"></a>Hi3511CV100</strong>:</p>
<p id="p10843418165"><a name="p10843418165"></a><a name="p10843418165"></a>echo colorbar 0 1 0 1 0x1F &gt; /proc/umap/mipi_rx</p>
</td>
<td class="cellrowborder" valign="top" width="71.95%" headers="mcps1.1.3.1.2 "><p id="p1187319364273"><a name="p1187319364273"></a><a name="p1187319364273"></a>Colorbar 功能</p>
<p id="p19107025161718"><a name="p19107025161718"></a><a name="p19107025161718"></a><strong id="b1814182521717"><a name="b1814182521717"></a><a name="b1814182521717"></a>Hi3519DV500/Hi3516CV610</strong>:</p>
<a name="ul28101141103513"></a><a name="ul28101141103513"></a><ul id="ul28101141103513"><li>para1 表示开启（1）或关闭（0）</li><li>para2 表示Colobar的样式，彩条（1）或者渐变（0）</li><li>para3 表示Sensor的协议类型，MIPI（1）或LVDS（0）</li></ul>
<p id="p1561712015182"><a name="p1561712015182"></a><a name="p1561712015182"></a><strong id="b146023619189"><a name="b146023619189"></a><a name="b146023619189"></a>Hi3511CV100</strong>:</p>
<a name="ul756665614174"></a><a name="ul756665614174"></a><ul id="ul756665614174"><li>para1 表示开启（1）或关闭（0）（必须）</li><li>para2 表示Sensor的协议类型，MIPI（1）或LVDS（0）（必须）</li><li>para3 表示Colobar的初始颜色，绿色（1）或者紫色（0）</li><li>para4 表示Colobar的样式，彩条（1）或者渐变（0）或者斜纹（2）或者纯色（3）</li><li>para5 表示Colorbar的彩条宽度</li></ul>
</td>
</tr>
<tr id="row9873736152719"><td class="cellrowborder" valign="top" width="28.050000000000004%" headers="mcps1.1.3.1.1 "><p id="p1687316361277"><a name="p1687316361277"></a><a name="p1687316361277"></a>echo cropxy 0 1 1 &gt; /proc/umap/mipi_rx</p>
</td>
<td class="cellrowborder" valign="top" width="71.95%" headers="mcps1.1.3.1.2 "><p id="p19873836152717"><a name="p19873836152717"></a><a name="p19873836152717"></a>裁剪图像的起始坐标</p>
<a name="ul5831194243711"></a><a name="ul5831194243711"></a><ul id="ul5831194243711"><li>para1 表示设备ID</li><li>para2 表示起始坐标x的坐标值</li><li>para3 表示起始坐标y的坐标值</li></ul>
</td>
</tr>
<tr id="row8873103652718"><td class="cellrowborder" valign="top" width="28.050000000000004%" headers="mcps1.1.3.1.1 "><p id="p1687363662717"><a name="p1687363662717"></a><a name="p1687363662717"></a>echo cropwh 0 1 1 &gt; /proc/umap/mipi_rx</p>
</td>
<td class="cellrowborder" valign="top" width="71.95%" headers="mcps1.1.3.1.2 "><p id="p1187363615270"><a name="p1187363615270"></a><a name="p1187363615270"></a>裁剪图像的宽高</p>
<a name="ul12162123523816"></a><a name="ul12162123523816"></a><ul id="ul12162123523816"><li>para1 表示设备ID</li><li>para2 表示需要裁剪图像宽度的值</li><li>para3 表示需要裁剪图像高度的值</li></ul>
</td>
</tr>
<tr id="row1187353622714"><td class="cellrowborder" valign="top" width="28.050000000000004%" headers="mcps1.1.3.1.1 "><p id="p10873113615270"><a name="p10873113615270"></a><a name="p10873113615270"></a>echo seteq 0 8 &gt; /proc/umap/mipi_rx</p>
</td>
<td class="cellrowborder" valign="top" width="71.95%" headers="mcps1.1.3.1.2 "><p id="p10873836172713"><a name="p10873836172713"></a><a name="p10873836172713"></a>调整EQ，优化信号质量</p>
<a name="ul142261127153913"></a><a name="ul142261127153913"></a><ul id="ul142261127153913"><li>para1 表示设备ID</li><li>para2 表示EQ的值</li></ul>
</td>
</tr>
</tbody>
</table>

### Proc定位建议<a name="ZH-CN_TOPIC_0000001796933876"></a>

-   **[MIPI定位建议](#ZH-CN_TOPIC_0000001843453033)**  

-   **[LVDS定位建议](#ZH-CN_TOPIC_0000001796774132)**  

#### MIPI定位建议<a name="ZH-CN_TOPIC_0000001843453033"></a>

1.  连续查看两次proc，确认lane\_data是否有数据且数据是否有变化，如有变化，则表示PHY层有数据进来，进行下一步骤。也可通过phy\_info 中的cil\_stat来确认当前每条lane处于什么状态。其中“IDLE”表示没有数据进来，“LP11”表示该lane处于低功耗模式，“HS\_LP00”表示该lane处于高速传输数据的状态。
2.  查看mipi\_ph是否有数据，特别是mipi\_ph\_d0，一般表示的是数据格式。通过对比协议可判断传进来的数据的数据格式，再将该格式与MIPI配置进行比对，如果不一致，则调整sensor配置。如果一致，进行下一步。
3.  查看mipi\_data是否有数据，如果没有数据，则表示mipi没有解析出来，需要排查mipi的配置。
4.  多次查看proc，phy\_err/mipi\_err/align\_err是否有中断持续上报。
    -   遇到crc或ecc的err有持续增加，通常为硬件信号不稳定，建议排查硬件排线或检查信号质量；
    -   遇到fifo相关的err有持续增加，表示数据太快无法正常读写，建议提升data rate或减少分辨率或增加sensor消隐区。

#### LVDS定位建议<a name="ZH-CN_TOPIC_0000001796774132"></a>

1.  连续查看两次proc，确认lane\_data是否有数据且数据是否有变化，如有变化，则表示PHY层有数据进来，进行下一步骤。也可通过phy\_info 中的cil\_stat来确认当前每条lane处于什么状态。其中“IDLE”表示没有数据进来，“LP11”表示该lane处于低功耗模式，“HS\_LP00”表示该lane处于高速传输数据的状态。
2.  查看lvds\_data是否有数据，如果没有数据，表示lvds没有解析到数据。建议排查同步码是否配置正确。
3.  查看phy\_err/lvds\_err/align\_err是否有中断持续上报。
    -   遇到sync\_err持续增加，则表示部分lane无法检测到同步头，需排查同步头、大小端、每个像素的bit数是否和发送端匹配；
    -   遇到fifo相关的err有持续增加，表示数据太快无法正常读写，建议提升data rate或减少分辨率或增加sensor消隐区。

### LVDS配置示例<a name="ZH-CN_TOPIC_0000001968697196"></a>

在LVDS传输模式中，行场同步信号集成在数据流中，在数据流中的特殊码型SOF和EOF分别表示帧的起始和结束，SOL和EOL分别表示行的起始和结束。在数据流中，SOF/EOF/SOL/EOL由4个字段构成，每个字段的位宽与像素数据保持一致，前3个字段为固定的基准码字，根据第4个字段来区分帧/行的起始或结束。

**表 1**  LVDS同步码格式

<a name="table19688145915424"></a>
<table><thead align="left"><tr id="row374665934219"><th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.7.1.1"><p id="p137461559104215"><a name="p137461559104215"></a><a name="p137461559104215"></a>Field</p>
</th>
<th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.7.1.2"><p id="p1746135964214"><a name="p1746135964214"></a><a name="p1746135964214"></a>Bit Width</p>
</th>
<th class="cellrowborder" colspan="4" valign="top" id="mcps1.2.7.1.3"><p id="p1974611592428"><a name="p1974611592428"></a><a name="p1974611592428"></a>Sync code</p>
</th>
</tr>
<tr id="row159881477234"><th class="cellrowborder" valign="top" id="mcps1.2.7.2.1"><p id="p474618596427"><a name="p474618596427"></a><a name="p474618596427"></a>SOL/SAV(Valid line)</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.7.2.2"><p id="p1874635904214"><a name="p1874635904214"></a><a name="p1874635904214"></a>EOL/EAV(Valid line)</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.7.2.3"><p id="p374755919423"><a name="p374755919423"></a><a name="p374755919423"></a>SOF/SAV(Invalid line)</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.7.2.4"><p id="p11747175913428"><a name="p11747175913428"></a><a name="p11747175913428"></a>EOF/EAV(Invalid line)</p>
</th>
</tr>
</thead>
<tbody><tr id="row674765910423"><td class="cellrowborder" rowspan="5" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p374705914213"><a name="p374705914213"></a><a name="p374705914213"></a>1st code</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p14747759184211"><a name="p14747759184211"></a><a name="p14747759184211"></a>8bit</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p374725910427"><a name="p374725910427"></a><a name="p374725910427"></a>FFh</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p1874712595424"><a name="p1874712595424"></a><a name="p1874712595424"></a>FFh</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 "><p id="p97473591421"><a name="p97473591421"></a><a name="p97473591421"></a>FFh</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 "><p id="p174716594422"><a name="p174716594422"></a><a name="p174716594422"></a>FFh</p>
</td>
</tr>
<tr id="row2747115915424"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p19747185914217"><a name="p19747185914217"></a><a name="p19747185914217"></a>10bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p2747759184218"><a name="p2747759184218"></a><a name="p2747759184218"></a>3FFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p87471159184210"><a name="p87471159184210"></a><a name="p87471159184210"></a>3FFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p1874745917422"><a name="p1874745917422"></a><a name="p1874745917422"></a>3FFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p6747115914217"><a name="p6747115914217"></a><a name="p6747115914217"></a>3FFh</p>
</td>
</tr>
<tr id="row1474717594425"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p1674710593421"><a name="p1674710593421"></a><a name="p1674710593421"></a>12bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p1574715984218"><a name="p1574715984218"></a><a name="p1574715984218"></a>FFFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p2747155918424"><a name="p2747155918424"></a><a name="p2747155918424"></a>FFFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p207471659194215"><a name="p207471659194215"></a><a name="p207471659194215"></a>FFFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p1874710593420"><a name="p1874710593420"></a><a name="p1874710593420"></a>FFFh</p>
</td>
</tr>
<tr id="row14747145916421"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p11747185984216"><a name="p11747185984216"></a><a name="p11747185984216"></a>14bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p12747959144210"><a name="p12747959144210"></a><a name="p12747959144210"></a>3FFFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p107471459104217"><a name="p107471459104217"></a><a name="p107471459104217"></a>3FFFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p7747185912421"><a name="p7747185912421"></a><a name="p7747185912421"></a>3FFFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p12747125994218"><a name="p12747125994218"></a><a name="p12747125994218"></a>3FFFh</p>
</td>
</tr>
<tr id="row19747155913426"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p474725934220"><a name="p474725934220"></a><a name="p474725934220"></a>16bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p137471959184215"><a name="p137471959184215"></a><a name="p137471959184215"></a>FFFFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p97477592427"><a name="p97477592427"></a><a name="p97477592427"></a>FFFFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p1747115912427"><a name="p1747115912427"></a><a name="p1747115912427"></a>FFFFh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p774795974216"><a name="p774795974216"></a><a name="p774795974216"></a>FFFFh</p>
</td>
</tr>
<tr id="row1874713595429"><td class="cellrowborder" rowspan="5" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p9747185974211"><a name="p9747185974211"></a><a name="p9747185974211"></a>2nd code</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p8748959184220"><a name="p8748959184220"></a><a name="p8748959184220"></a>8bit</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p1174816591422"><a name="p1174816591422"></a><a name="p1174816591422"></a>00h</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p77481559134210"><a name="p77481559134210"></a><a name="p77481559134210"></a>00h</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 "><p id="p19748125994220"><a name="p19748125994220"></a><a name="p19748125994220"></a>00h</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 "><p id="p4748959124212"><a name="p4748959124212"></a><a name="p4748959124212"></a>00h</p>
</td>
</tr>
<tr id="row074885913428"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p1674825915423"><a name="p1674825915423"></a><a name="p1674825915423"></a>10bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p77485598424"><a name="p77485598424"></a><a name="p77485598424"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p14748459104216"><a name="p14748459104216"></a><a name="p14748459104216"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p1374895912429"><a name="p1374895912429"></a><a name="p1374895912429"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p157481859204213"><a name="p157481859204213"></a><a name="p157481859204213"></a>000h</p>
</td>
</tr>
<tr id="row197481859114219"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p37488599425"><a name="p37488599425"></a><a name="p37488599425"></a>12bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p107482596422"><a name="p107482596422"></a><a name="p107482596422"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p274825994212"><a name="p274825994212"></a><a name="p274825994212"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p77481659204215"><a name="p77481659204215"></a><a name="p77481659204215"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p107481959144216"><a name="p107481959144216"></a><a name="p107481959144216"></a>000h</p>
</td>
</tr>
<tr id="row1974817597426"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p1174817592425"><a name="p1174817592425"></a><a name="p1174817592425"></a>14bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p147481859144218"><a name="p147481859144218"></a><a name="p147481859144218"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p77487596422"><a name="p77487596422"></a><a name="p77487596422"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p1674845944215"><a name="p1674845944215"></a><a name="p1674845944215"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p474835934219"><a name="p474835934219"></a><a name="p474835934219"></a>0000h</p>
</td>
</tr>
<tr id="row374814597423"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p177481959114218"><a name="p177481959114218"></a><a name="p177481959114218"></a>16bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p8748359184210"><a name="p8748359184210"></a><a name="p8748359184210"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p10748459174213"><a name="p10748459174213"></a><a name="p10748459174213"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p374845964216"><a name="p374845964216"></a><a name="p374845964216"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p774813591422"><a name="p774813591422"></a><a name="p774813591422"></a>0000h</p>
</td>
</tr>
<tr id="row127488599429"><td class="cellrowborder" rowspan="5" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p574845914424"><a name="p574845914424"></a><a name="p574845914424"></a>3rd code</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p16748155918429"><a name="p16748155918429"></a><a name="p16748155918429"></a>8bit</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p1074865954216"><a name="p1074865954216"></a><a name="p1074865954216"></a>00h</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p11748165934211"><a name="p11748165934211"></a><a name="p11748165934211"></a>00h</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 "><p id="p974945914422"><a name="p974945914422"></a><a name="p974945914422"></a>00h</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 "><p id="p1174965934210"><a name="p1174965934210"></a><a name="p1174965934210"></a>00h</p>
</td>
</tr>
<tr id="row17749759134210"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p107491759154217"><a name="p107491759154217"></a><a name="p107491759154217"></a>10bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p574913591422"><a name="p574913591422"></a><a name="p574913591422"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p57491259194217"><a name="p57491259194217"></a><a name="p57491259194217"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p57491359184218"><a name="p57491359184218"></a><a name="p57491359184218"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p177491259134211"><a name="p177491259134211"></a><a name="p177491259134211"></a>000h</p>
</td>
</tr>
<tr id="row19749175914429"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p074913596426"><a name="p074913596426"></a><a name="p074913596426"></a>12bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p774913596424"><a name="p774913596424"></a><a name="p774913596424"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p9749155934220"><a name="p9749155934220"></a><a name="p9749155934220"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p57491859194214"><a name="p57491859194214"></a><a name="p57491859194214"></a>000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p10749125974218"><a name="p10749125974218"></a><a name="p10749125974218"></a>000h</p>
</td>
</tr>
<tr id="row4749155904210"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p2749195954218"><a name="p2749195954218"></a><a name="p2749195954218"></a>14bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p207501959194217"><a name="p207501959194217"></a><a name="p207501959194217"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p147501559164214"><a name="p147501559164214"></a><a name="p147501559164214"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p1675045915427"><a name="p1675045915427"></a><a name="p1675045915427"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p10750165914421"><a name="p10750165914421"></a><a name="p10750165914421"></a>0000h</p>
</td>
</tr>
<tr id="row775016596428"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p1975055904218"><a name="p1975055904218"></a><a name="p1975055904218"></a>16bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p775015944211"><a name="p775015944211"></a><a name="p775015944211"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p1875015917429"><a name="p1875015917429"></a><a name="p1875015917429"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p6750205912420"><a name="p6750205912420"></a><a name="p6750205912420"></a>0000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p27501459114212"><a name="p27501459114212"></a><a name="p27501459114212"></a>0000h</p>
</td>
</tr>
<tr id="row1475085994220"><td class="cellrowborder" rowspan="5" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p12750145934220"><a name="p12750145934220"></a><a name="p12750145934220"></a>4th code</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p117501359134217"><a name="p117501359134217"></a><a name="p117501359134217"></a>8bit</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p13750759174211"><a name="p13750759174211"></a><a name="p13750759174211"></a>XXh</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p57501059194213"><a name="p57501059194213"></a><a name="p57501059194213"></a>XXh</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 "><p id="p167501259184212"><a name="p167501259184212"></a><a name="p167501259184212"></a>XXh</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 "><p id="p7750105911429"><a name="p7750105911429"></a><a name="p7750105911429"></a>XXh</p>
</td>
</tr>
<tr id="row20750059134210"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p157508593420"><a name="p157508593420"></a><a name="p157508593420"></a>10bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p17750185912420"><a name="p17750185912420"></a><a name="p17750185912420"></a>XXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p137501359194219"><a name="p137501359194219"></a><a name="p137501359194219"></a>XXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p17750859124218"><a name="p17750859124218"></a><a name="p17750859124218"></a>XXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p1975095994212"><a name="p1975095994212"></a><a name="p1975095994212"></a>XXXh</p>
</td>
</tr>
<tr id="row1275017591424"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p18750165934211"><a name="p18750165934211"></a><a name="p18750165934211"></a>12bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p9750125904212"><a name="p9750125904212"></a><a name="p9750125904212"></a>XXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p12750195994213"><a name="p12750195994213"></a><a name="p12750195994213"></a>XXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p375015994214"><a name="p375015994214"></a><a name="p375015994214"></a>XXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p14750459114210"><a name="p14750459114210"></a><a name="p14750459114210"></a>XXXh</p>
</td>
</tr>
<tr id="row11750165918424"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p8750195984212"><a name="p8750195984212"></a><a name="p8750195984212"></a>14bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p14750115916423"><a name="p14750115916423"></a><a name="p14750115916423"></a>XXXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p19750159144215"><a name="p19750159144215"></a><a name="p19750159144215"></a>XXXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p1075011591428"><a name="p1075011591428"></a><a name="p1075011591428"></a>XXXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p775016599429"><a name="p775016599429"></a><a name="p775016599429"></a>XXXXh</p>
</td>
</tr>
<tr id="row1075015594423"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p1875135924211"><a name="p1875135924211"></a><a name="p1875135924211"></a>16bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p8751759174219"><a name="p8751759174219"></a><a name="p8751759174219"></a>XXXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p187511159144217"><a name="p187511159144217"></a><a name="p187511159144217"></a>XXXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p1675117596427"><a name="p1675117596427"></a><a name="p1675117596427"></a>XXXXh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p675145915424"><a name="p675145915424"></a><a name="p675145915424"></a>XXXXh</p>
</td>
</tr>
</tbody>
</table>

同步码前三个字段固定，第4个字段标识行场的起始或结束。第4个字段的值由图像传感器厂商确定，不同的厂商会使用不同的数值。

**表 2**  LVDS同步码第4个字段举例

<a name="table1257211344415"></a>
<table><thead align="left"><tr id="row18595713124420"><th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.7.1.1"><p id="p15595101394410"><a name="p15595101394410"></a><a name="p15595101394410"></a>Field</p>
</th>
<th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.7.1.2"><p id="p759591320449"><a name="p759591320449"></a><a name="p759591320449"></a>Bit Width</p>
</th>
<th class="cellrowborder" colspan="4" valign="top" id="mcps1.2.7.1.3"><p id="p1959571384418"><a name="p1959571384418"></a><a name="p1959571384418"></a>Sync code</p>
</th>
</tr>
<tr id="row579615817247"><th class="cellrowborder" valign="top" id="mcps1.2.7.2.1"><p id="p959531384412"><a name="p959531384412"></a><a name="p959531384412"></a>SAV(Valid line)</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.7.2.2"><p id="p4595201334413"><a name="p4595201334413"></a><a name="p4595201334413"></a>EAV(Valid line)</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.7.2.3"><p id="p75951013104416"><a name="p75951013104416"></a><a name="p75951013104416"></a>SAV(Invalid line)</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.7.2.4"><p id="p1759511138447"><a name="p1759511138447"></a><a name="p1759511138447"></a>EAV(Invalid line)</p>
</th>
</tr>
</thead>
<tbody><tr id="row1059561312445"><td class="cellrowborder" rowspan="5" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p155956137442"><a name="p155956137442"></a><a name="p155956137442"></a>4th code</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p259511364415"><a name="p259511364415"></a><a name="p259511364415"></a>8bit</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p6595613114419"><a name="p6595613114419"></a><a name="p6595613114419"></a>80h</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p35958133440"><a name="p35958133440"></a><a name="p35958133440"></a>9Dh</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 "><p id="p15958139448"><a name="p15958139448"></a><a name="p15958139448"></a>ABh</p>
</td>
<td class="cellrowborder" valign="top" width="16.666666666666668%" headers="mcps1.2.7.1.3 "><p id="p2595151310440"><a name="p2595151310440"></a><a name="p2595151310440"></a>B6h</p>
</td>
</tr>
<tr id="row19595181304417"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p9595111311446"><a name="p9595111311446"></a><a name="p9595111311446"></a>10bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p459516137443"><a name="p459516137443"></a><a name="p459516137443"></a>200h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p14595313154414"><a name="p14595313154414"></a><a name="p14595313154414"></a>274h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p195953135440"><a name="p195953135440"></a><a name="p195953135440"></a>2ACh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p659518133448"><a name="p659518133448"></a><a name="p659518133448"></a>2D8h</p>
</td>
</tr>
<tr id="row759519134445"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p205951213184419"><a name="p205951213184419"></a><a name="p205951213184419"></a>12bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p15596913194414"><a name="p15596913194414"></a><a name="p15596913194414"></a>800h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p1059651344417"><a name="p1059651344417"></a><a name="p1059651344417"></a>9D0h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p145967138445"><a name="p145967138445"></a><a name="p145967138445"></a>AB0h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p85965132443"><a name="p85965132443"></a><a name="p85965132443"></a>B60h</p>
</td>
</tr>
<tr id="row135961613194417"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p559691319442"><a name="p559691319442"></a><a name="p559691319442"></a>14bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p359621319444"><a name="p359621319444"></a><a name="p359621319444"></a>2000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p7596113134417"><a name="p7596113134417"></a><a name="p7596113134417"></a>2740h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p359651318442"><a name="p359651318442"></a><a name="p359651318442"></a>2AC0h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p1459681394416"><a name="p1459681394416"></a><a name="p1459681394416"></a>2D80h</p>
</td>
</tr>
<tr id="row6596161374415"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p059616137449"><a name="p059616137449"></a><a name="p059616137449"></a>16bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p1959601314446"><a name="p1959601314446"></a><a name="p1959601314446"></a>8000h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.3 "><p id="p159661319443"><a name="p159661319443"></a><a name="p159661319443"></a>9D00h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p145961813104413"><a name="p145961813104413"></a><a name="p145961813104413"></a>AB00h</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.3 "><p id="p175961313174411"><a name="p175961313174411"></a><a name="p175961313174411"></a>B600h</p>
</td>
</tr>
</tbody>
</table>

以4个Lane为例，LVDS同步码和像素数据在各个Lane上传输方式如[图1](#fig153261711124811)所示，图中H表示同步码，P表示像素，H和P的位宽与图像传感器输出单个像素的位宽一致。各个数据通道首先传输4个像素位宽的同步码，紧接着是像素数据，像素数据的分布与通道数有关。

**图 1**  LVDS同步码和图像传输模式1<a name="fig153261711124811"></a>  
![](figures/LVDS同步码和图像传输模式1.png "LVDS同步码和图像传输模式1")

以12bit配置示例代码：

只需要配上述的第四个字段，sync\_code每行是按照sof eof sol eol顺序

```
combo_dev_attr_t test =
{
    .devno = 0,
    .input_mode = INPUT_MODE_LVDS,
    .data_rate  = MIPI_DATA_RATE_X1,
    .img_rect   = {0, 0, 1920, 1080},
    .lvds_attr =
    {
        .input_data_type   = DATA_TYPE_RAW_12BIT,
        .wdr_mode          = HI_LVDS_WDR_MODE_NONE,
        .sync_mode         = LVDS_SYNC_MODE_SOF,
        .vsync_attr        = {LVDS_VSYNC_NORMAL, 0, 0},
        .fid_attr          = {LVDS_FID_NONE, HI_TRUE},
        .data_endian       = LVDS_ENDIAN_BIG,
        .sync_code_endian  = LVDS_ENDIAN_BIG,
        .lane_id = {0, 2, 1, 3},
        .sync_code = {
            {
                {0xAB0, 0xB60, 0x800, 0x9D0},      // lane 0
                {0xAB0, 0xB60, 0x800, 0x9D0},
                {0xAB0, 0xB60, 0x800, 0x9D0},
                {0xAB0, 0xB60, 0x800, 0x9D0}
            },
            {
                {0xAB0, 0xB60, 0x800, 0x9D0},      // lane 0
                {0xAB0, 0xB60, 0x800, 0x9D0},
                {0xAB0, 0xB60, 0x800, 0x9D0},
                {0xAB0, 0xB60, 0x800, 0x9D0}
            },
            {
                {0xAB0, 0xB60, 0x800, 0x9D0},      // lane 0
                {0xAB0, 0xB60, 0x800, 0x9D0},
                {0xAB0, 0xB60, 0x800, 0x9D0},
                {0xAB0, 0xB60, 0x800, 0x9D0}
            },
            {
                {0xAB0, 0xB60, 0x800, 0x9D0},      // lane 0
                {0xAB0, 0xB60, 0x800, 0x9D0},
                {0xAB0, 0xB60, 0x800, 0x9D0},
                {0xAB0, 0xB60, 0x800, 0x9D0}
            },
        }
    }
};
```

**图 2**  LVDS同步码和图像传输模式2<a name="fig510320115354"></a>  
![](figures/LVDS同步码和图像传输模式2.png "LVDS同步码和图像传输模式2")

配置示例代码：

只需要配上述的第四个字段，sync\_code每行是按照sof eof sol eol顺序

```
combo_dev_attr_t test =
{
    .devno = 0,
    .input_mode = INPUT_MODE_LVDS,
    .data_rate  = MIPI_DATA_RATE_X1,
    .img_rect   = {0, 0, 1920, 1080},
    .lvds_attr =
    {
        .input_data_type   = DATA_TYPE_RAW_12BIT,
        .wdr_mode          = HI_LVDS_WDR_MODE_NONE,
        .sync_mode         = LVDS_SYNC_MODE_SOF,
        .vsync_attr        = {LVDS_VSYNC_NORMAL, 0, 0},
        .fid_attr          = {LVDS_FID_NONE, HI_TRUE},
        .data_endian       = LVDS_ENDIAN_BIG,
        .sync_code_endian  = LVDS_ENDIAN_BIG,
        .lane_id = {0, 2, 1, 3},
        .sync_code = {
            {
                {0x002, 0x003, 0x000, 0x001},      // lane 0
                {0x002, 0x003, 0x000, 0x001},
                {0x002, 0x003, 0x000, 0x001},
                {0x002, 0x003, 0x000, 0x001}
            },
            {
                {0x012, 0x013, 0x010, 0x011},      // lane 1
                {0x012, 0x013, 0x010, 0x011},
                {0x012, 0x013, 0x010, 0x011},
                {0x012, 0x013, 0x010, 0x011}
            },
            {
                {0x006, 0x007, 0x004, 0x005},      // lane2
                {0x006, 0x007, 0x004, 0x005},
                {0x006, 0x007, 0x004, 0x005},
                {0x006, 0x007, 0x004, 0x005}
            },
            {
                {0x016, 0x017, 0x014, 0x015},      // lane3
                {0x016, 0x017, 0x014, 0x015},
                {0x016, 0x017, 0x014, 0x015},
                {0x016, 0x017, 0x014, 0x015}
            },
        }
    }
};
```

同步码和像素数据的传输是串行的，MIPI Rx支持数据的大小端可配置。以RAW12、大端模式为例，图像传感器输出单个像素点的时序如[图3](#fig1993182318489)所示。

**图 3**  LVDS单个像素点时序<a name="fig1993182318489"></a>  
![](figures/LVDS单个像素点时序.png "LVDS单个像素点时序")

### MIPI mipirx问题定位参考<a name="ZH-CN_TOPIC_0000001988400600"></a>

mipirx报错可能性很多，可能是硬件设计、mipi排线质量，或发送的速率太快等问题；mipi信号不符合协议要求，无输出无信号，一些简单的配置首先确认，时钟配置、时钟地址是否正确。

1.  调试sensor的lane模式时，mipirx要配置成对应模式，前提是需要sensor厂商提供sensor对应模式的新序列。例如客户想设置sensor为2+2lane模式，mipi端配置了2+2lane的模式，但是sensor用的是默认的4lane模式，模式不匹配，会导致出图异常。
2.  sensor的datarate较高时，mipirx接收会报错，计算datarate的公式：\[宽\*高\*频率\*（线性1或WDR2）\*（传输格式）\]/lane数。如4lane 1920\*1080P60 以WDR模式10bit传输，每lane的datarate为1920\*1080\*60\*2\*10/4=622.08Mbps

    如果sensor给的datarate比计算出的值大很多的话，首先考虑sensor降速。

3.  不出图问题，看mipirx的proc如果某几个通道没有数据，可以让硬件量一下信号，确定是不是真的没有数据，同步可以看gpio引脚配置是否正确。
4.  mipi采集sensor输出的数据时，看proc发现帧带宽正常，高度比预期小很多。
    -   首先可以测一个正常时候的速率，例如采集60fps时异常，30fps时正常。用示波器分别量60fps、30fps时的速率。
    -   若60fps量出是594Mbps，30fps是890Mbps，大概率是60fps时lane的速率不够。需要sensor厂商出高一点的速率配置。

5.  sensor接转接板接mipi，调试新方案没有出图，首先读proc及寄存器确定lane 2的数据一直是0，确定sensor出来的尺寸，需要为8字节对齐，比如1608\*1137需要配成1608\*1136，否则会报错。
6.  在无信号时，看mipi的proc信息，发现mipi检测到宽高信息不对，ECC2校验错误。可以尝试改sensor某些配置，将mipi clk速率加大翻倍后正常。

### MIPI mipitx问题定位参考<a name="ZH-CN_TOPIC_0000002344707173"></a>

若按照版本包里给的phy\_data\_rate的计算公式来配置后，观察到mipitx proc的mipi\_tx dev status里的检测参数和配置的不一致时，可以适当增大phy\_data\_rate的值来尝试解决这个问题。

## 错误码<a name="ZH-CN_TOPIC_0000001796775124"></a>

MIPI\_RX 输出API错误码如[表1](#table65321036191511)。

>![](public_sys-resources/icon-note.gif) **说明：** 
>Hi3519DV500不支持错误码，返回值仅为-1。

**表 1**  MIPI\_RX 输出API错误码

<a name="table65321036191511"></a>
<table><thead align="left"><tr id="row165328361157"><th class="cellrowborder" valign="top" width="14.79147914791479%" id="mcps1.2.4.1.1"><p id="p1353223617156"><a name="p1353223617156"></a><a name="p1353223617156"></a>错误代码</p>
</th>
<th class="cellrowborder" valign="top" width="38.05380538053805%" id="mcps1.2.4.1.2"><p id="p753283610151"><a name="p753283610151"></a><a name="p753283610151"></a>宏定义</p>
</th>
<th class="cellrowborder" valign="top" width="47.154715471547156%" id="mcps1.2.4.1.3"><p id="p1153214369154"><a name="p1153214369154"></a><a name="p1153214369154"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row11532163691514"><td class="cellrowborder" valign="top" width="14.79147914791479%" headers="mcps1.2.4.1.1 "><p id="p16532123651514"><a name="p16532123651514"></a><a name="p16532123651514"></a>0xa05e8001</p>
</td>
<td class="cellrowborder" valign="top" width="38.05380538053805%" headers="mcps1.2.4.1.2 "><p id="p18532143617158"><a name="p18532143617158"></a><a name="p18532143617158"></a>OT_ERR_MIPIRX_INVALID_PORT_ID</p>
</td>
<td class="cellrowborder" valign="top" width="47.154715471547156%" headers="mcps1.2.4.1.3 "><p id="p115329367152"><a name="p115329367152"></a><a name="p115329367152"></a>设备id无效</p>
</td>
</tr>
<tr id="row12532163691518"><td class="cellrowborder" valign="top" width="14.79147914791479%" headers="mcps1.2.4.1.1 "><p id="p153216365152"><a name="p153216365152"></a><a name="p153216365152"></a>0xa05e8006</p>
</td>
<td class="cellrowborder" valign="top" width="38.05380538053805%" headers="mcps1.2.4.1.2 "><p id="p135322036111515"><a name="p135322036111515"></a><a name="p135322036111515"></a>OT_ERR_MIPIRX_INVALID_LANE_ID</p>
</td>
<td class="cellrowborder" valign="top" width="47.154715471547156%" headers="mcps1.2.4.1.3 "><p id="p953373620155"><a name="p953373620155"></a><a name="p953373620155"></a>Lane id无效</p>
</td>
</tr>
<tr id="row953363614154"><td class="cellrowborder" valign="top" width="14.79147914791479%" headers="mcps1.2.4.1.1 "><p id="p053323613152"><a name="p053323613152"></a><a name="p053323613152"></a>0xa05e8007</p>
</td>
<td class="cellrowborder" valign="top" width="38.05380538053805%" headers="mcps1.2.4.1.2 "><p id="p17533836171510"><a name="p17533836171510"></a><a name="p17533836171510"></a>OT_ERR_MIPIRX_ILLEGAL_PARAM</p>
</td>
<td class="cellrowborder" valign="top" width="47.154715471547156%" headers="mcps1.2.4.1.3 "><p id="p553373611153"><a name="p553373611153"></a><a name="p553373611153"></a>MIPI_RX参数无效</p>
</td>
</tr>
<tr id="row9533183620154"><td class="cellrowborder" valign="top" width="14.79147914791479%" headers="mcps1.2.4.1.1 "><p id="p105337366151"><a name="p105337366151"></a><a name="p105337366151"></a>0xa05e800a</p>
</td>
<td class="cellrowborder" valign="top" width="38.05380538053805%" headers="mcps1.2.4.1.2 "><p id="p1253383661514"><a name="p1253383661514"></a><a name="p1253383661514"></a>OT_ERR_MIPIRX_NULL_PTR</p>
</td>
<td class="cellrowborder" valign="top" width="47.154715471547156%" headers="mcps1.2.4.1.3 "><p id="p19533113671513"><a name="p19533113671513"></a><a name="p19533113671513"></a>空指针</p>
</td>
</tr>
<tr id="row8533183691511"><td class="cellrowborder" valign="top" width="14.79147914791479%" headers="mcps1.2.4.1.1 "><p id="p253313681520"><a name="p253313681520"></a><a name="p253313681520"></a>0xa05e800b</p>
</td>
<td class="cellrowborder" valign="top" width="38.05380538053805%" headers="mcps1.2.4.1.2 "><p id="p55331036161511"><a name="p55331036161511"></a><a name="p55331036161511"></a>OT_ERR_MIPIRX_NOT_SET_LANE_MODE</p>
</td>
<td class="cellrowborder" valign="top" width="47.154715471547156%" headers="mcps1.2.4.1.3 "><p id="p9533113614155"><a name="p9533113614155"></a><a name="p9533113614155"></a>未设置lane组合模式</p>
</td>
</tr>
<tr id="row105331636161512"><td class="cellrowborder" valign="top" width="14.79147914791479%" headers="mcps1.2.4.1.1 "><p id="p185338366153"><a name="p185338366153"></a><a name="p185338366153"></a>0xa05e800c</p>
</td>
<td class="cellrowborder" valign="top" width="38.05380538053805%" headers="mcps1.2.4.1.2 "><p id="p853383691511"><a name="p853383691511"></a><a name="p853383691511"></a>OT_ERR_MIPIRX_MODE_NOT_SUPPORT</p>
</td>
<td class="cellrowborder" valign="top" width="47.154715471547156%" headers="mcps1.2.4.1.3 "><p id="p65331364158"><a name="p65331364158"></a><a name="p65331364158"></a>操作不支持</p>
</td>
</tr>
<tr id="row05335360157"><td class="cellrowborder" valign="top" width="14.79147914791479%" headers="mcps1.2.4.1.1 "><p id="p1553343661515"><a name="p1553343661515"></a><a name="p1553343661515"></a>0xa05e8014</p>
</td>
<td class="cellrowborder" valign="top" width="38.05380538053805%" headers="mcps1.2.4.1.2 "><p id="p55331436141511"><a name="p55331436141511"></a><a name="p55331436141511"></a>OT_ERR_MIPIRX_FAILED_MALLOC</p>
</td>
<td class="cellrowborder" valign="top" width="47.154715471547156%" headers="mcps1.2.4.1.3 "><p id="p18533736171514"><a name="p18533736171514"></a><a name="p18533736171514"></a>内存分配失败</p>
</td>
</tr>
<tr id="row165331036181514"><td class="cellrowborder" valign="top" width="14.79147914791479%" headers="mcps1.2.4.1.1 "><p id="p953313362156"><a name="p953313362156"></a><a name="p953313362156"></a>0xa05e8021</p>
</td>
<td class="cellrowborder" valign="top" width="38.05380538053805%" headers="mcps1.2.4.1.2 "><p id="p9533133631511"><a name="p9533133631511"></a><a name="p9533133631511"></a>OT_ERR_MIPIRX_BAD_IOREMAP</p>
</td>
<td class="cellrowborder" valign="top" width="47.154715471547156%" headers="mcps1.2.4.1.3 "><p id="p3533163691516"><a name="p3533163691516"></a><a name="p3533163691516"></a>寄存器地址映射失败</p>
</td>
</tr>
</tbody>
</table>

