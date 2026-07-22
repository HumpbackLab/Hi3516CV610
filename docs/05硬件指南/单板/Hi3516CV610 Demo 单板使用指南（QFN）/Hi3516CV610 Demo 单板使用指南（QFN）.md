# 前言<a name="ZH-CN_TOPIC_0000001789564110"></a>

**概述<a name="section4537382116410"></a>**

本文档主要介绍Hi3516CV610单板基本功能和硬件特性、多功能硬件配置、软件调试操作使用方法。

**产品版本<a name="section1824515610315"></a>**

与本文档相对应的产品版本如下。

<a name="table925126103119"></a>
<table><thead align="left"><tr id="row16267156143111"><th class="cellrowborder" valign="top" width="31.759999999999998%" id="mcps1.1.3.1.1"><p id="p132679613112"><a name="p132679613112"></a><a name="p132679613112"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68.24%" id="mcps1.1.3.1.2"><p id="p826710673117"><a name="p826710673117"></a><a name="p826710673117"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row1326713673112"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p1426726143114"><a name="p1426726143114"></a><a name="p1426726143114"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p102671861318"><a name="p102671861318"></a><a name="p102671861318"></a>V610</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-notice.gif) **须知：** 
>-   根据功能不同，将Hi3516CV610分为10B/00S/20S/00G/20G五个不同型号，差异部分请见《Hi3516CV610 超高清智慧视觉 SoC 产品简介》“型号配置差异”。
>-   本文档仅支持Hi3516CV610-10B/20S/20G。

**读者对象<a name="section4378592816410"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   单板硬件开发工程师

**符号约定<a name="section133020216410"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table2622507016410"></a>
<table><thead align="left"><tr id="row1530720816410"><th class="cellrowborder" valign="top" width="20.580000000000002%" id="mcps1.1.3.1.1"><p id="p6450074116410"><a name="p6450074116410"></a><a name="p6450074116410"></a><strong id="b2136615816410"><a name="b2136615816410"></a><a name="b2136615816410"></a>符号</strong></p>
</th>
<th class="cellrowborder" valign="top" width="79.42%" id="mcps1.1.3.1.2"><p id="p5435366816410"><a name="p5435366816410"></a><a name="p5435366816410"></a><strong id="b5941558116410"><a name="b5941558116410"></a><a name="b5941558116410"></a>说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1372280416410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p3734547016410"><a name="p3734547016410"></a><a name="p3734547016410"></a><a name="image2670064316410"></a><a name="image2670064316410"></a><span><img class="" id="image2670064316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001789564122.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p1757432116410"><a name="p1757432116410"></a><a name="p1757432116410"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row466863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1432579516410"><a name="p1432579516410"></a><a name="p1432579516410"></a><a name="image4895582316410"></a><a name="image4895582316410"></a><span><img class="" id="image4895582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001836163653.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p959197916410"><a name="p959197916410"></a><a name="p959197916410"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row123863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1232579516410"><a name="p1232579516410"></a><a name="p1232579516410"></a><a name="image1235582316410"></a><a name="image1235582316410"></a><span><img class="" id="image1235582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001836043601.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p123197916410"><a name="p123197916410"></a><a name="p123197916410"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row5786682116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p2204984716410"><a name="p2204984716410"></a><a name="p2204984716410"></a><a name="image4504446716410"></a><a name="image4504446716410"></a><span><img class="" id="image4504446716410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001789404426.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4388861916410"><a name="p4388861916410"></a><a name="p4388861916410"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p1238861916410"><a name="p1238861916410"></a><a name="p1238861916410"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row2856923116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p5555360116410"><a name="p5555360116410"></a><a name="p5555360116410"></a><a name="image799324016410"></a><a name="image799324016410"></a><span><img class="" id="image799324016410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001836043597.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4612588116410"><a name="p4612588116410"></a><a name="p4612588116410"></a>对正文中重点信息的补充说明。</p>
<p id="p1232588116410"><a name="p1232588116410"></a><a name="p1232588116410"></a>“说明”不是安全警示信息，不涉及人身、设备及环境伤害信息。</p>
</td>
</tr>
</tbody>
</table>

**修改记录<a name="section2467512116410"></a>**

<a name="table1557726816410"></a>
<table><thead align="left"><tr id="row2942532716410"><th class="cellrowborder" valign="top" width="20.630000000000003%" id="mcps1.1.4.1.1"><p id="p3778275416410"><a name="p3778275416410"></a><a name="p3778275416410"></a><strong id="b5687322716410"><a name="b5687322716410"></a><a name="b5687322716410"></a>文档版本</strong></p>
</th>
<th class="cellrowborder" valign="top" width="26.27%" id="mcps1.1.4.1.2"><p id="p5627845516410"><a name="p5627845516410"></a><a name="p5627845516410"></a><strong id="b5800814916410"><a name="b5800814916410"></a><a name="b5800814916410"></a>发布日期</strong></p>
</th>
<th class="cellrowborder" valign="top" width="53.1%" id="mcps1.1.4.1.3"><p id="p2382284816410"><a name="p2382284816410"></a><a name="p2382284816410"></a><strong id="b3316380216410"><a name="b3316380216410"></a><a name="b3316380216410"></a>修改说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row5947359616410"><td class="cellrowborder" valign="top" width="20.630000000000003%" headers="mcps1.1.4.1.1 "><p id="p2149706016410"><a name="p2149706016410"></a><a name="p2149706016410"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="26.27%" headers="mcps1.1.4.1.2 "><p id="p648803616410"><a name="p648803616410"></a><a name="p648803616410"></a>2026-06-30</p>
</td>
<td class="cellrowborder" valign="top" width="53.1%" headers="mcps1.1.4.1.3 "><p id="p1946537916410"><a name="p1946537916410"></a><a name="p1946537916410"></a>第1次临时版本发布。</p>
</td>
</tr>
</tbody>
</table>

# 概述<a name="ZH-CN_TOPIC_0000001836163645"></a>

-   **[简介](#ZH-CN_TOPIC_0000001789404414)**  

-   **[功能特性](#ZH-CN_TOPIC_0000001836043593)**  

-   **[产品交付件清单](#ZH-CN_TOPIC_0000001789564106)**  

-   **[相关组件](#ZH-CN_TOPIC_0000001836163641)**  

## 简介<a name="ZH-CN_TOPIC_0000001789404414"></a>

DMEB是针对海思Hi3516CV610 媒体处理芯片开发的演示评估板，用于给客户展示Hi3516CV610 芯片的多媒体功能和丰富的外围接口，同时为客户提供基于Hi3516CV610 芯片的硬件设计参考，缩短客户产品的开发周期。

DMEB通过串口和网口线与PC连接，组成一个基本开发系统。为实现更完整的开发系统或演示环境，需增加如下设备或部件：

-   显示器
-   音频源及音箱
-   USB 2.0 Device设备
-   RealView ICE仿真器
-   U盘、TF Card等存储设备

>![](public_sys-resources/icon-note.gif) **说明：** 
>海思提供成熟的Hi-Boot程序（即U-Boot\)，可以脱离仿真器，通过网络TFTP的方式进行软件调试。

## 功能特性<a name="ZH-CN_TOPIC_0000001836043593"></a>

DMEB包含以下功能特性：

-   支持1个90pin BTB连接器（位号J1111），可以扩展sensor输入接口；
-   支持1个RJ45网络接口，支持10M/100M bits全双工或半双工模式；
-   支持1个USB2.0接口；
-   支持1个RS232调试串口，1200～115200bit/s波特率；
-   支持1个Micro SD卡接口；
-   支持1个60pin BTB SDIO连接器（不支持SD卡），可以扩展SDIO WIFI等；
-   支持1个JTAG调试口；
-   支持模拟音频输入输出接口。

**表 1**  DMEB存储器参数表

<a name="table207mcpsimp"></a>
<table><thead align="left"><tr id="row215mcpsimp"><th class="cellrowborder" valign="top" width="27.042704270427038%" id="mcps1.2.5.1.1"><p id="p217mcpsimp"><a name="p217mcpsimp"></a><a name="p217mcpsimp"></a>存储器</p>
</th>
<th class="cellrowborder" valign="top" width="18.52185218521852%" id="mcps1.2.5.1.2"><p id="p219mcpsimp"><a name="p219mcpsimp"></a><a name="p219mcpsimp"></a>数据位宽</p>
</th>
<th class="cellrowborder" valign="top" width="32.21322132213221%" id="mcps1.2.5.1.3"><p id="p221mcpsimp"><a name="p221mcpsimp"></a><a name="p221mcpsimp"></a>频率</p>
</th>
<th class="cellrowborder" valign="top" width="22.222222222222225%" id="mcps1.2.5.1.4"><p id="p223mcpsimp"><a name="p223mcpsimp"></a><a name="p223mcpsimp"></a>容量</p>
</th>
</tr>
</thead>
<tbody><tr id="row224mcpsimp"><td class="cellrowborder" valign="top" width="27.042704270427038%" headers="mcps1.2.5.1.1 "><p id="p226mcpsimp"><a name="p226mcpsimp"></a><a name="p226mcpsimp"></a>SPI Nand Flash（默认)</p>
</td>
<td class="cellrowborder" valign="top" width="18.52185218521852%" headers="mcps1.2.5.1.2 "><p id="p229mcpsimp"><a name="p229mcpsimp"></a><a name="p229mcpsimp"></a>1/2/4bit</p>
</td>
<td class="cellrowborder" valign="top" width="32.21322132213221%" headers="mcps1.2.5.1.3 "><p id="p231mcpsimp"><a name="p231mcpsimp"></a><a name="p231mcpsimp"></a>最高支持75MHz（1.8V电源）</p>
<p id="p232mcpsimp"><a name="p232mcpsimp"></a><a name="p232mcpsimp"></a>最高支持99MHz（3.3V电源，默认75MHz）</p>
</td>
<td class="cellrowborder" valign="top" width="22.222222222222225%" headers="mcps1.2.5.1.4 "><p id="entry233mcpsimpp0"><a name="entry233mcpsimpp0"></a><a name="entry233mcpsimpp0"></a>1Gbit</p>
</td>
</tr>
<tr id="row234mcpsimp"><td class="cellrowborder" valign="top" width="27.042704270427038%" headers="mcps1.2.5.1.1 "><p id="p236mcpsimp"><a name="p236mcpsimp"></a><a name="p236mcpsimp"></a>EMMC（预留）</p>
</td>
<td class="cellrowborder" valign="top" width="18.52185218521852%" headers="mcps1.2.5.1.2 "><p id="p238mcpsimp"><a name="p238mcpsimp"></a><a name="p238mcpsimp"></a>4bit</p>
</td>
<td class="cellrowborder" valign="top" width="32.21322132213221%" headers="mcps1.2.5.1.3 "><p id="p240mcpsimp"><a name="p240mcpsimp"></a><a name="p240mcpsimp"></a>最高支持148.5MHz（1.8V电源）</p>
<p id="p5507235181118"><a name="p5507235181118"></a><a name="p5507235181118"></a>最高支持50MHz（3.3V电源）</p>
</td>
<td class="cellrowborder" valign="top" width="22.222222222222225%" headers="mcps1.2.5.1.4 "><p id="p242mcpsimp"><a name="p242mcpsimp"></a><a name="p242mcpsimp"></a>8GB</p>
</td>
</tr>
</tbody>
</table>

## 产品交付件清单<a name="ZH-CN_TOPIC_0000001789564106"></a>

DMEB交付件主要包括以下物品：

-   DMEB
-   电源适配器，规格：输入100V AC～240V AC，50Hz；输出12V DC，5A
-   sensor板1块

## 相关组件<a name="ZH-CN_TOPIC_0000001836163641"></a>

以下所列组件不包含在DMEB的交付清单之内，但它们是用户程序调试过程中必备的。

-   网线
-   电视机、音响和摄像头等音视频接收设备
-   串口线

# 硬件介绍<a name="ZH-CN_TOPIC_0000001836163649"></a>

-   **[结构与接口](#ZH-CN_TOPIC_0000001789564114)**  

-   **[GPIO分配](#ZH-CN_TOPIC_0000001789404418)**  

-   **[Sensor配置管脚说明](#ZH-CN_TOPIC_0000001836043589)**  

-   **[I2C地址的分配](#ZH-CN_TOPIC_0000001836163637)**  

-   **[单板多功能操作补充说明](#ZH-CN_TOPIC_0000001789564118)**  

## 结构与接口<a name="ZH-CN_TOPIC_0000001789564114"></a>

**图 1**  单板接口结构示意图（正面）<a name="_Ref420592038"></a>  
![](figures/单板接口结构示意图（正面）.png "单板接口结构示意图（正面）")

**表 1**  单板接口说明

<a name="table268mcpsimp"></a>
<table><thead align="left"><tr id="row274mcpsimp"><th class="cellrowborder" valign="top" width="12%" id="mcps1.2.3.1.1"><p id="p276mcpsimp"><a name="p276mcpsimp"></a><a name="p276mcpsimp"></a>序号</p>
</th>
<th class="cellrowborder" valign="top" width="88%" id="mcps1.2.3.1.2"><p id="p278mcpsimp"><a name="p278mcpsimp"></a><a name="p278mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row280mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p282mcpsimp"><a name="p282mcpsimp"></a><a name="p282mcpsimp"></a>1</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p284mcpsimp"><a name="p284mcpsimp"></a><a name="p284mcpsimp"></a>单板电源输入接口</p>
</td>
</tr>
<tr id="row285mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p287mcpsimp"><a name="p287mcpsimp"></a><a name="p287mcpsimp"></a>2</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p289mcpsimp"><a name="p289mcpsimp"></a><a name="p289mcpsimp"></a>单板电源开关</p>
</td>
</tr>
<tr id="row290mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p292mcpsimp"><a name="p292mcpsimp"></a><a name="p292mcpsimp"></a>3</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p294mcpsimp"><a name="p294mcpsimp"></a><a name="p294mcpsimp"></a>UART0接口，系统主调试串口，使用时需外接串口转接板</p>
</td>
</tr>
<tr id="row295mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p297mcpsimp"><a name="p297mcpsimp"></a><a name="p297mcpsimp"></a>4</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p299mcpsimp"><a name="p299mcpsimp"></a><a name="p299mcpsimp"></a>RJ45百兆网口</p>
</td>
</tr>
<tr id="row300mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p302mcpsimp"><a name="p302mcpsimp"></a><a name="p302mcpsimp"></a>5</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p304mcpsimp"><a name="p304mcpsimp"></a><a name="p304mcpsimp"></a>SDIO1接口，使用时需外接SDIO WIFI</p>
</td>
</tr>
<tr id="row305mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p307mcpsimp"><a name="p307mcpsimp"></a><a name="p307mcpsimp"></a>6</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p309mcpsimp"><a name="p309mcpsimp"></a><a name="p309mcpsimp"></a>JTAG连接器</p>
</td>
</tr>
<tr id="row310mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p312mcpsimp"><a name="p312mcpsimp"></a><a name="p312mcpsimp"></a>7</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p314mcpsimp"><a name="p314mcpsimp"></a><a name="p314mcpsimp"></a>Sensor接口</p>
</td>
</tr>
<tr id="row315mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p317mcpsimp"><a name="p317mcpsimp"></a><a name="p317mcpsimp"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p319mcpsimp"><a name="p319mcpsimp"></a><a name="p319mcpsimp"></a>音频右声道输入接口</p>
</td>
</tr>
<tr id="row320mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p322mcpsimp"><a name="p322mcpsimp"></a><a name="p322mcpsimp"></a>9</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p324mcpsimp"><a name="p324mcpsimp"></a><a name="p324mcpsimp"></a>音频左声道输入接口</p>
</td>
</tr>
<tr id="row325mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p327mcpsimp"><a name="p327mcpsimp"></a><a name="p327mcpsimp"></a>10</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p329mcpsimp"><a name="p329mcpsimp"></a><a name="p329mcpsimp"></a>音频输出接口，连接到AC_OUT管脚，经过运放输出音频</p>
</td>
</tr>
<tr id="row330mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p332mcpsimp"><a name="p332mcpsimp"></a><a name="p332mcpsimp"></a>11</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p334mcpsimp"><a name="p334mcpsimp"></a><a name="p334mcpsimp"></a>USB接口</p>
</td>
</tr>
<tr id="row335mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p337mcpsimp"><a name="p337mcpsimp"></a><a name="p337mcpsimp"></a>12</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p339mcpsimp"><a name="p339mcpsimp"></a><a name="p339mcpsimp"></a>Micro SD卡接口</p>
</td>
</tr>
<tr id="row340mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p342mcpsimp"><a name="p342mcpsimp"></a><a name="p342mcpsimp"></a>13</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p344mcpsimp"><a name="p344mcpsimp"></a><a name="p344mcpsimp"></a>1V8_SOC/DDR_VDDIO/DVDD电源测试接口</p>
</td>
</tr>
<tr id="row345mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p347mcpsimp"><a name="p347mcpsimp"></a><a name="p347mcpsimp"></a>14</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p349mcpsimp"><a name="p349mcpsimp"></a><a name="p349mcpsimp"></a>一键升级按键</p>
</td>
</tr>
<tr id="row350mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p352mcpsimp"><a name="p352mcpsimp"></a><a name="p352mcpsimp"></a>15</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p354mcpsimp"><a name="p354mcpsimp"></a><a name="p354mcpsimp"></a>模拟输入按钮，按下时，LSADC_CH1检测电平为0.3V</p>
</td>
</tr>
<tr id="row355mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p357mcpsimp"><a name="p357mcpsimp"></a><a name="p357mcpsimp"></a>16</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p359mcpsimp"><a name="p359mcpsimp"></a><a name="p359mcpsimp"></a>模拟输入按钮，按下时，LSADC_CH1检测电平为0.55V</p>
</td>
</tr>
<tr id="row360mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.3.1.1 "><p id="p362mcpsimp"><a name="p362mcpsimp"></a><a name="p362mcpsimp"></a>17-18</p>
</td>
<td class="cellrowborder" valign="top" width="88%" headers="mcps1.2.3.1.2 "><p id="p364mcpsimp"><a name="p364mcpsimp"></a><a name="p364mcpsimp"></a>拨码开关</p>
</td>
</tr>
</tbody>
</table>

## GPIO分配<a name="ZH-CN_TOPIC_0000001789404418"></a>

**表 1**  GPIO分配

<a name="table421mcpsimp"></a>
<table><thead align="left"><tr id="row429mcpsimp"><th class="cellrowborder" valign="top" width="36.693669366936696%" id="mcps1.2.5.1.1"><p id="p431mcpsimp"><a name="p431mcpsimp"></a><a name="p431mcpsimp"></a>管脚名</p>
</th>
<th class="cellrowborder" valign="top" width="17.761776177617765%" id="mcps1.2.5.1.2"><p id="p433mcpsimp"><a name="p433mcpsimp"></a><a name="p433mcpsimp"></a>管脚默认配置</p>
</th>
<th class="cellrowborder" valign="top" width="33.663366336633665%" id="mcps1.2.5.1.3"><p id="p435mcpsimp"><a name="p435mcpsimp"></a><a name="p435mcpsimp"></a>用途</p>
</th>
<th class="cellrowborder" valign="top" width="11.881188118811883%" id="mcps1.2.5.1.4"><p id="p437mcpsimp"><a name="p437mcpsimp"></a><a name="p437mcpsimp"></a>单板处理</p>
</th>
</tr>
</thead>
<tbody><tr id="row439mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p441mcpsimp"><a name="p441mcpsimp"></a><a name="p441mcpsimp"></a>GPIO0_0/UPDATE_MODE_N</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p443mcpsimp"><a name="p443mcpsimp"></a><a name="p443mcpsimp"></a>UPDATE_MODE_N</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p445mcpsimp"><a name="p445mcpsimp"></a><a name="p445mcpsimp"></a>UPDATE_MODE,外接按键：</p>
<p id="p446mcpsimp"><a name="p446mcpsimp"></a><a name="p446mcpsimp"></a>0：升级模式；</p>
<p id="p447mcpsimp"><a name="p447mcpsimp"></a><a name="p447mcpsimp"></a>1：功能模式。</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p449mcpsimp"><a name="p449mcpsimp"></a><a name="p449mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row450mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p452mcpsimp"><a name="p452mcpsimp"></a><a name="p452mcpsimp"></a>SVB_PWM/GPIO2_0</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p454mcpsimp"><a name="p454mcpsimp"></a><a name="p454mcpsimp"></a>SVB_PWM</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p456mcpsimp"><a name="p456mcpsimp"></a><a name="p456mcpsimp"></a>DVDD调压。</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p458mcpsimp"><a name="p458mcpsimp"></a><a name="p458mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row459mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p461mcpsimp"><a name="p461mcpsimp"></a><a name="p461mcpsimp"></a>GPIO1_1/SDIO1_CDATA0/I2S_SD_RX/UART2_RXD/SPI0_SDO/PWM1_OUT4</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p463mcpsimp"><a name="p463mcpsimp"></a><a name="p463mcpsimp"></a>SDIO1_CDATA0</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p1994028191420"><a name="p1994028191420"></a><a name="p1994028191420"></a>通过J5跳帽选择[0: JUMP，1: NO JUMP]：</p>
<p id="p1194102871412"><a name="p1194102871412"></a><a name="p1194102871412"></a>0: PWM1_OUT4，DDR_VDDIO调压；</p>
<p id="p1394628131416"><a name="p1394628131416"></a><a name="p1394628131416"></a>1[默认]: SDIO1_CDATA0</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p467mcpsimp"><a name="p467mcpsimp"></a><a name="p467mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row468mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p470mcpsimp"><a name="p470mcpsimp"></a><a name="p470mcpsimp"></a>GPIO7_6/UART2_TXD/SDIO1_CDATA1/SPI0_SDI/PWM1_OUT5</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p472mcpsimp"><a name="p472mcpsimp"></a><a name="p472mcpsimp"></a>SDIO1_CDATA1</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p583115327196"><a name="p583115327196"></a><a name="p583115327196"></a>通过J5跳帽选择[0: JUMP，1: NO JUMP]：</p>
<p id="p20831183219195"><a name="p20831183219195"></a><a name="p20831183219195"></a>0: PWM1_OUT5，用于3V3调压测试；</p>
<p id="p583115321194"><a name="p583115321194"></a><a name="p583115321194"></a>1[默认]: SDIO1_CDATA1</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="entry475mcpsimpp0"><a name="entry475mcpsimpp0"></a><a name="entry475mcpsimpp0"></a>-</p>
</td>
</tr>
<tr id="row476mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p635394114213"><a name="p635394114213"></a><a name="p635394114213"></a>GPIO7_7/SDIO1_CDATA2/I2S_MCLK/UART1_RTSN/SPI1_SDO/PWM1_OUT0</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p480mcpsimp"><a name="p480mcpsimp"></a><a name="p480mcpsimp"></a>SDIO1_CDATA2</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p22741922119"><a name="p22741922119"></a><a name="p22741922119"></a>通过J5跳帽选择[0: JUMP，1: NO JUMP]：</p>
<p id="p19279190212"><a name="p19279190212"></a><a name="p19279190212"></a>0: IRCUT-CONTROL1；</p>
<p id="p1727121982112"><a name="p1727121982112"></a><a name="p1727121982112"></a>1[默认]: SDIO1_CDATA2</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p486mcpsimp"><a name="p486mcpsimp"></a><a name="p486mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row487mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p489mcpsimp"><a name="p489mcpsimp"></a><a name="p489mcpsimp"></a>GPIO1_0/SDIO1_CDATA3/I2S_SD_TX/UART1_CTSN/SPI1_SDI/PWM1_OUT1</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p491mcpsimp"><a name="p491mcpsimp"></a><a name="p491mcpsimp"></a>SDIO1_CDATA3</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p16441653114510"><a name="p16441653114510"></a><a name="p16441653114510"></a>通过J5跳帽选择[0: JUMP，1: NO JUMP]：</p>
<p id="p1441353174513"><a name="p1441353174513"></a><a name="p1441353174513"></a>0: IRCUT-CONTROL2；</p>
<p id="p744125344518"><a name="p744125344518"></a><a name="p744125344518"></a>1[默认]: SDIO1_CDATA3</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p497mcpsimp"><a name="p497mcpsimp"></a><a name="p497mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row498mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p500mcpsimp"><a name="p500mcpsimp"></a><a name="p500mcpsimp"></a>GPIO1_2/I2S_BCLK/SDIO1_CCMD/SENSOR1_RSTN/SPI1_CSN/PWM1_OUT2</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p502mcpsimp"><a name="p502mcpsimp"></a><a name="p502mcpsimp"></a>SDIO1_CCMD</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p1966531274716"><a name="p1966531274716"></a><a name="p1966531274716"></a>通过J5跳帽选择[0: JUMP，1: NO JUMP]：</p>
<p id="p166651312134716"><a name="p166651312134716"></a><a name="p166651312134716"></a>0:  IRCUT-CONTROL3；</p>
<p id="p266516128473"><a name="p266516128473"></a><a name="p266516128473"></a>1[默认]: SDIO1_CCMD</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p508mcpsimp"><a name="p508mcpsimp"></a><a name="p508mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row509mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p511mcpsimp"><a name="p511mcpsimp"></a><a name="p511mcpsimp"></a>JTAG_TCK/I2S_WS/SDIO1_CCLK_OUT/SPI1_SCLK/PWM1_OUT3/GPIO1_3</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p513mcpsimp"><a name="p513mcpsimp"></a><a name="p513mcpsimp"></a>SDIO1_CCLK</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p1882121924719"><a name="p1882121924719"></a><a name="p1882121924719"></a>通过J5/J1301跳帽选择[0: JUMP，1: NO JUMP]：</p>
<p id="p28212195474"><a name="p28212195474"></a><a name="p28212195474"></a>00: JTAG_TCK；</p>
<p id="p132301115712"><a name="p132301115712"></a><a name="p132301115712"></a>01: IRCUT-CONTROL4；</p>
<p id="p1282121944718"><a name="p1282121944718"></a><a name="p1282121944718"></a>1X[默认]: SDIO1_CCLK</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p519mcpsimp"><a name="p519mcpsimp"></a><a name="p519mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row520mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p522mcpsimp"><a name="p522mcpsimp"></a><a name="p522mcpsimp"></a>JTAG_TMS/GPIO7_5/SDIO1_CARD_DETECT/I2C2_SDA/SPI0_SCLK/PWM1_OUT6/SENSOR1_RSTN</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p524mcpsimp"><a name="p524mcpsimp"></a><a name="p524mcpsimp"></a>I2C2_SDA</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p526mcpsimp"><a name="p526mcpsimp"></a><a name="p526mcpsimp"></a>通过J1301/J1302跳帽选择[0: JUMP，1: NO JUMP]：</p>
<p id="p527mcpsimp"><a name="p527mcpsimp"></a><a name="p527mcpsimp"></a>0X: JTAG_TMS；</p>
<p id="p694635831313"><a name="p694635831313"></a><a name="p694635831313"></a>10: PWR_EN1，WiFi使能；</p>
<p id="p528mcpsimp"><a name="p528mcpsimp"></a><a name="p528mcpsimp"></a>11[默认]: I2C2_SDA，用于功耗测试</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p530mcpsimp"><a name="p530mcpsimp"></a><a name="p530mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row531mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p533mcpsimp"><a name="p533mcpsimp"></a><a name="p533mcpsimp"></a>JTAG_TDO/GPIO7_4/SDIO1_CARD_POWER_EN_N/I2C2_SCL/SPI0_CSN0/PWM1_OUT7</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p535mcpsimp"><a name="p535mcpsimp"></a><a name="p535mcpsimp"></a>I2C2_SCL</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p127561295312"><a name="p127561295312"></a><a name="p127561295312"></a>通过J1301/J1302跳帽选择[0: JUMP，1: NO JUMP]：</p>
<p id="p207561998315"><a name="p207561998315"></a><a name="p207561998315"></a>0X: JTAG_TDO；</p>
<p id="p1475610919313"><a name="p1475610919313"></a><a name="p1475610919313"></a>10: PWR_WAKEUP0，WiFi唤醒；</p>
<p id="p2075617923118"><a name="p2075617923118"></a><a name="p2075617923118"></a>11[默认]: I2C2_SCL，用于功耗测试。</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p539mcpsimp"><a name="p539mcpsimp"></a><a name="p539mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row540mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p542mcpsimp"><a name="p542mcpsimp"></a><a name="p542mcpsimp"></a>JTAG_TRSTN/UART1_RXD/ETH_LINK_STA_LED/I2C0_SCL/SPI0_CSN1/PWM0_OUT1/GPIO0_6</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p544mcpsimp"><a name="p544mcpsimp"></a><a name="p544mcpsimp"></a>ETH_LINK_STA_LED</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p1615125463312"><a name="p1615125463312"></a><a name="p1615125463312"></a>通过J1301/J1302跳帽选择[0: JUMP，1: NO JUMP]：</p>
<p id="p7615135493319"><a name="p7615135493319"></a><a name="p7615135493319"></a>0X: JTAG_TRSTN；</p>
<p id="p166151554163310"><a name="p166151554163310"></a><a name="p166151554163310"></a>10: I2C0_SCL；</p>
<p id="p1461595418337"><a name="p1461595418337"></a><a name="p1461595418337"></a>11[默认]: ETH_LINK_STA_LED</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p548mcpsimp"><a name="p548mcpsimp"></a><a name="p548mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row549mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p551mcpsimp"><a name="p551mcpsimp"></a><a name="p551mcpsimp"></a>JTAG_TDI/UART1_TXD/ETH_LINK_ACT_LED/ETH_STA_ACT_LED/I2C0_SDA/USB2_PWREN/PWM0_OUT2/GPIO0_7</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p553mcpsimp"><a name="p553mcpsimp"></a><a name="p553mcpsimp"></a>ETH_LINK_ACT_LED</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p34541533103812"><a name="p34541533103812"></a><a name="p34541533103812"></a>通过J1301/J1302跳帽选择[0: JUMP，1: NO JUMP]：</p>
<p id="p18454163363817"><a name="p18454163363817"></a><a name="p18454163363817"></a>0X: JTAG_TDI；</p>
<p id="p0454193311382"><a name="p0454193311382"></a><a name="p0454193311382"></a>10: I2C0_SDA；</p>
<p id="p9454193319389"><a name="p9454193319389"></a><a name="p9454193319389"></a>11[默认]: ETH_LINK_ACT_LED</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="entry560mcpsimpp0"><a name="entry560mcpsimpp0"></a><a name="entry560mcpsimpp0"></a>-</p>
</td>
</tr>
<tr id="row561mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p283912197459"><a name="p283912197459"></a><a name="p283912197459"></a>LSADC_CH1/I2C1_SDA/PWM0_OUT2/UART2_RXD/GPIO1_5</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p565mcpsimp"><a name="p565mcpsimp"></a><a name="p565mcpsimp"></a>LSADC_CH1</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p571mcpsimp"><a name="p571mcpsimp"></a><a name="p571mcpsimp"></a>功能选择按键。</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="entry572mcpsimpp0"><a name="entry572mcpsimpp0"></a><a name="entry572mcpsimpp0"></a>-</p>
</td>
</tr>
<tr id="row573mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p1995174218471"><a name="p1995174218471"></a><a name="p1995174218471"></a>LSADC_CH0/I2C1_SCL/PWM0_OUT3/UART2_TXD/GPIO1_4</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p577mcpsimp"><a name="p577mcpsimp"></a><a name="p577mcpsimp"></a>GPIO1_4</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p583mcpsimp"><a name="p583mcpsimp"></a><a name="p583mcpsimp"></a>MUTE，音频mute。</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p585mcpsimp"><a name="p585mcpsimp"></a><a name="p585mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row586mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p588mcpsimp"><a name="p588mcpsimp"></a><a name="p588mcpsimp"></a>UART0_RXD/GPIO0_2</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p590mcpsimp"><a name="p590mcpsimp"></a><a name="p590mcpsimp"></a>UART0_RXD</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p592mcpsimp"><a name="p592mcpsimp"></a><a name="p592mcpsimp"></a>UART0，系统调试串口。</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="entry593mcpsimpp0"><a name="entry593mcpsimpp0"></a><a name="entry593mcpsimpp0"></a>-</p>
</td>
</tr>
<tr id="row594mcpsimp"><td class="cellrowborder" valign="top" width="36.693669366936696%" headers="mcps1.2.5.1.1 "><p id="p596mcpsimp"><a name="p596mcpsimp"></a><a name="p596mcpsimp"></a>UART0_TXD/GPIO0_3</p>
</td>
<td class="cellrowborder" valign="top" width="17.761776177617765%" headers="mcps1.2.5.1.2 "><p id="p598mcpsimp"><a name="p598mcpsimp"></a><a name="p598mcpsimp"></a>UART0_TXD</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p id="p689158135316"><a name="p689158135316"></a><a name="p689158135316"></a>UART0，系统调试串口。</p>
</td>
<td class="cellrowborder" valign="top" width="11.881188118811883%" headers="mcps1.2.5.1.4 "><p id="p602mcpsimp"><a name="p602mcpsimp"></a><a name="p602mcpsimp"></a>-</p>
</td>
</tr>
</tbody>
</table>

## Sensor配置管脚说明<a name="ZH-CN_TOPIC_0000001836043589"></a>

**表 1**  Sensor配置管脚说明

<a name="table604mcpsimp"></a>
<table><thead align="left"><tr id="row611mcpsimp"><th class="cellrowborder" valign="top" width="20%" id="mcps1.2.4.1.1"><p id="p613mcpsimp"><a name="p613mcpsimp"></a><a name="p613mcpsimp"></a>应用场景</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.4.1.2"><p id="p615mcpsimp"><a name="p615mcpsimp"></a><a name="p615mcpsimp"></a>管脚/功能名</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.2.4.1.3"><p id="p617mcpsimp"><a name="p617mcpsimp"></a><a name="p617mcpsimp"></a>信号说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row619mcpsimp"><td class="cellrowborder" rowspan="6" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p621mcpsimp"><a name="p621mcpsimp"></a><a name="p621mcpsimp"></a>单路sensor主模式场景</p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.4.1.2 "><p id="p623mcpsimp"><a name="p623mcpsimp"></a><a name="p623mcpsimp"></a>51/SENSOR0_CLK</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.2.4.1.3 "><p id="p625mcpsimp"><a name="p625mcpsimp"></a><a name="p625mcpsimp"></a>SENSOR时钟</p>
</td>
</tr>
<tr id="row631mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p633mcpsimp"><a name="p633mcpsimp"></a><a name="p633mcpsimp"></a>47/SENSOR0_RSTN</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p635mcpsimp"><a name="p635mcpsimp"></a><a name="p635mcpsimp"></a>SENSOR复位信号</p>
</td>
</tr>
<tr id="row641mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p643mcpsimp"><a name="p643mcpsimp"></a><a name="p643mcpsimp"></a>44/I2C0_SDA/SPI0_SD0</p>
</td>
<td class="cellrowborder" rowspan="4" valign="top" headers="mcps1.2.4.1.2 "><p id="p645mcpsimp"><a name="p645mcpsimp"></a><a name="p645mcpsimp"></a>SENSOR I2C/SPI配置信号</p>
</td>
</tr>
<tr id="row646mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p648mcpsimp"><a name="p648mcpsimp"></a><a name="p648mcpsimp"></a>43/I2C0_SCL/SPI0_SCLK</p>
</td>
</tr>
<tr id="row649mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p651mcpsimp"><a name="p651mcpsimp"></a><a name="p651mcpsimp"></a>46/I2C1_SDA/SPI0_CSN0</p>
</td>
</tr>
<tr id="row652mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p654mcpsimp"><a name="p654mcpsimp"></a><a name="p654mcpsimp"></a>45/I2C1_SCL/SPI0_SDI</p>
</td>
</tr>
<tr id="row655mcpsimp"><td class="cellrowborder" rowspan="8" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p657mcpsimp"><a name="p657mcpsimp"></a><a name="p657mcpsimp"></a>双路sensor主模式场景</p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.4.1.2 "><p id="p659mcpsimp"><a name="p659mcpsimp"></a><a name="p659mcpsimp"></a>51/SENSOR0_CLK</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.2.4.1.3 "><p id="p661mcpsimp"><a name="p661mcpsimp"></a><a name="p661mcpsimp"></a>SENSOR0时钟</p>
</td>
</tr>
<tr id="row667mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p669mcpsimp"><a name="p669mcpsimp"></a><a name="p669mcpsimp"></a>47/SENSOR0_RSTN</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p671mcpsimp"><a name="p671mcpsimp"></a><a name="p671mcpsimp"></a>SENSOR0复位信号</p>
</td>
</tr>
<tr id="row691mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p693mcpsimp"><a name="p693mcpsimp"></a><a name="p693mcpsimp"></a>52/SENSOR1_CLK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p695mcpsimp"><a name="p695mcpsimp"></a><a name="p695mcpsimp"></a>SENSOR1时钟</p>
</td>
</tr>
<tr id="row701mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p703mcpsimp"><a name="p703mcpsimp"></a><a name="p703mcpsimp"></a>48/SENSOR1_RSTN</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p705mcpsimp"><a name="p705mcpsimp"></a><a name="p705mcpsimp"></a>SENSOR1复位信号</p>
</td>
</tr>
<tr id="row711mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p15230681119"><a name="p15230681119"></a><a name="p15230681119"></a>44/I2C0_SDA</p>
</td>
<td class="cellrowborder" rowspan="4" valign="top" headers="mcps1.2.4.1.2 "><p id="p715mcpsimp"><a name="p715mcpsimp"></a><a name="p715mcpsimp"></a>SENSOR I2C配置信号</p>
</td>
</tr>
<tr id="row716mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p237331416112"><a name="p237331416112"></a><a name="p237331416112"></a>43/I2C0_SCL</p>
</td>
</tr>
<tr id="row719mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p927515244111"><a name="p927515244111"></a><a name="p927515244111"></a>46/I2C1_SDA</p>
</td>
</tr>
<tr id="row722mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p724mcpsimp"><a name="p724mcpsimp"></a><a name="p724mcpsimp"></a>45/I2C1_SCL</p>
</td>
</tr>
<tr id="row042114663910"><td class="cellrowborder" rowspan="6" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p15421126153916"><a name="p15421126153916"></a><a name="p15421126153916"></a>单路sensor从模式场景</p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.4.1.2 "><p id="p1242115613915"><a name="p1242115613915"></a><a name="p1242115613915"></a>51/SENSOR0_CLK</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.2.4.1.3 "><p id="p104219611397"><a name="p104219611397"></a><a name="p104219611397"></a>SENSOR时钟</p>
</td>
</tr>
<tr id="row12731191010393"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p137311210103917"><a name="p137311210103917"></a><a name="p137311210103917"></a>47/SENSOR0_RSTN</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p4731810133920"><a name="p4731810133920"></a><a name="p4731810133920"></a>SENSOR复位信号</p>
</td>
</tr>
<tr id="row265891433920"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p1965881413919"><a name="p1965881413919"></a><a name="p1965881413919"></a>46/SENSOR0_HS</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p1065814141399"><a name="p1065814141399"></a><a name="p1065814141399"></a>SENSOR行同步信号</p>
</td>
</tr>
<tr id="row16882181718398"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p28821417183919"><a name="p28821417183919"></a><a name="p28821417183919"></a>45/SENSOR0_VS</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p1088215179399"><a name="p1088215179399"></a><a name="p1088215179399"></a>SENSOR场同步信号</p>
</td>
</tr>
<tr id="row13025224391"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p4302152223914"><a name="p4302152223914"></a><a name="p4302152223914"></a>44/I2C0_SDA</p>
</td>
<td class="cellrowborder" rowspan="2" valign="top" headers="mcps1.2.4.1.2 "><p id="p1294072516401"><a name="p1294072516401"></a><a name="p1294072516401"></a>SENSOR I2C配置信号</p>
</td>
</tr>
<tr id="row536252663917"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p33621526123918"><a name="p33621526123918"></a><a name="p33621526123918"></a>43/I2C0_SCL</p>
</td>
</tr>
<tr id="row529096881"><td class="cellrowborder" rowspan="12" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p157612016989"><a name="p157612016989"></a><a name="p157612016989"></a>双路sensor从模式场景</p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.4.1.2 "><p id="p0761141618817"><a name="p0761141618817"></a><a name="p0761141618817"></a>51/SENSOR0_CLK</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.2.4.1.3 "><p id="p187627162080"><a name="p187627162080"></a><a name="p187627162080"></a>SENSOR0时钟</p>
</td>
</tr>
<tr id="row1347135671119"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p9471856201112"><a name="p9471856201112"></a><a name="p9471856201112"></a>47/SENSOR0_RSTN</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p94735631113"><a name="p94735631113"></a><a name="p94735631113"></a>SENSOR0复位信号</p>
</td>
</tr>
<tr id="row20212221219"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p4214212124"><a name="p4214212124"></a><a name="p4214212124"></a>46/SENSOR0_HS</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p22114215121"><a name="p22114215121"></a><a name="p22114215121"></a>SENSOR0行同步信号</p>
</td>
</tr>
<tr id="row1148274124"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p21481715124"><a name="p21481715124"></a><a name="p21481715124"></a>45/SENSOR0_VS</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p81485710124"><a name="p81485710124"></a><a name="p81485710124"></a>SENSOR0场同步信号</p>
</td>
</tr>
<tr id="row06442103129"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p5644410131219"><a name="p5644410131219"></a><a name="p5644410131219"></a>52/SENSOR1_CLK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p0644210191218"><a name="p0644210191218"></a><a name="p0644210191218"></a>SENSOR1时钟</p>
</td>
</tr>
<tr id="row1470502017257"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p870682017254"><a name="p870682017254"></a><a name="p870682017254"></a>48/SENSOR1_RSTN</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p16706162020258"><a name="p16706162020258"></a><a name="p16706162020258"></a>SENSOR1复位信号</p>
</td>
</tr>
<tr id="row14706811142915"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p1570711122919"><a name="p1570711122919"></a><a name="p1570711122919"></a>44/SENSOR1_HS</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p9707151162913"><a name="p9707151162913"></a><a name="p9707151162913"></a>SENSOR1行同步信号</p>
</td>
</tr>
<tr id="row15919415162916"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p6920141542919"><a name="p6920141542919"></a><a name="p6920141542919"></a>43/SENSOR1_VS</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p992061516299"><a name="p992061516299"></a><a name="p992061516299"></a>SENSOR1场同步信号</p>
</td>
</tr>
<tr id="row810672002417"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p3107132022413"><a name="p3107132022413"></a><a name="p3107132022413"></a>26/ETH_LINK_ACT_LED/I2C0_SDA</p>
</td>
<td class="cellrowborder" rowspan="4" valign="top" headers="mcps1.2.4.1.2 "><p id="p15240155423220"><a name="p15240155423220"></a><a name="p15240155423220"></a>SENSOR I2C配置信号（含3V3 to 1V8 levelshift）</p>
</td>
</tr>
<tr id="row14470173115257"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p547063115250"><a name="p547063115250"></a><a name="p547063115250"></a>27/ETH_LINK_STA_LED/I2C0_SCL</p>
</td>
</tr>
<tr id="row18103120183019"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p810320003017"><a name="p810320003017"></a><a name="p810320003017"></a>30/LSADC_CH1/I2C1_SDA</p>
</td>
</tr>
<tr id="row342063123016"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p1042014315305"><a name="p1042014315305"></a><a name="p1042014315305"></a>29/LSADC_CH0/I2C1_SCL</p>
</td>
</tr>
</tbody>
</table>

## I2C地址的分配<a name="ZH-CN_TOPIC_0000001836163637"></a>

DMEB有3组I2C管脚，其中：

-   I2C0到I2C1外接sensor
-   I2C2用于功耗测试的AD

**表 1**  I2C2设备的地址列表

<a name="table730mcpsimp"></a>
<table><thead align="left"><tr id="row736mcpsimp"><th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.2.3.1.1"><p id="p738mcpsimp"><a name="p738mcpsimp"></a><a name="p738mcpsimp"></a>I2C2外设名称</p>
</th>
<th class="cellrowborder" valign="top" width="45%" id="mcps1.2.3.1.2"><p id="p740mcpsimp"><a name="p740mcpsimp"></a><a name="p740mcpsimp"></a>I2C2外设地址</p>
</th>
</tr>
</thead>
<tbody><tr id="row747mcpsimp"><td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.2.3.1.1 "><p id="p749mcpsimp"><a name="p749mcpsimp"></a><a name="p749mcpsimp"></a>用于检测DVDD电压的AD</p>
</td>
<td class="cellrowborder" valign="top" width="45%" headers="mcps1.2.3.1.2 "><p id="p751mcpsimp"><a name="p751mcpsimp"></a><a name="p751mcpsimp"></a>0x9e</p>
</td>
</tr>
<tr id="row757mcpsimp"><td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.2.3.1.1 "><p id="p759mcpsimp"><a name="p759mcpsimp"></a><a name="p759mcpsimp"></a>用于检测DDR_VDDIO电压的AD</p>
</td>
<td class="cellrowborder" valign="top" width="45%" headers="mcps1.2.3.1.2 "><p id="p761mcpsimp"><a name="p761mcpsimp"></a><a name="p761mcpsimp"></a>0x9a</p>
</td>
</tr>
<tr id="row762mcpsimp"><td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.2.3.1.1 "><p id="p764mcpsimp"><a name="p764mcpsimp"></a><a name="p764mcpsimp"></a>用于检测3.3V电压（SOC端）的AD</p>
</td>
<td class="cellrowborder" valign="top" width="45%" headers="mcps1.2.3.1.2 "><p id="p766mcpsimp"><a name="p766mcpsimp"></a><a name="p766mcpsimp"></a>0x98</p>
</td>
</tr>
<tr id="row767mcpsimp"><td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.2.3.1.1 "><p id="p769mcpsimp"><a name="p769mcpsimp"></a><a name="p769mcpsimp"></a>用于检测1.8V电压（SOC端）的AD</p>
</td>
<td class="cellrowborder" valign="top" width="45%" headers="mcps1.2.3.1.2 "><p id="p771mcpsimp"><a name="p771mcpsimp"></a><a name="p771mcpsimp"></a>0x92</p>
</td>
</tr>
</tbody>
</table>

## 单板多功能操作补充说明<a name="ZH-CN_TOPIC_0000001789564118"></a>

如要实现DMEB的多功能切换，需按照[表1](#_Ref471742676)和[表2](#table801mcpsimp)所示进行配置。

**表 1**  单双路sensor主从模式的切换配置

<a name="_Ref471742676"></a>
<table><thead align="left"><tr id="row785mcpsimp"><th class="cellrowborder" valign="top" width="23%" id="mcps1.2.3.1.1"><p id="p787mcpsimp"><a name="p787mcpsimp"></a><a name="p787mcpsimp"></a>MODE</p>
</th>
<th class="cellrowborder" valign="top" width="77%" id="mcps1.2.3.1.2"><p id="p789mcpsimp"><a name="p789mcpsimp"></a><a name="p789mcpsimp"></a>需要进行的硬件配置</p>
</th>
</tr>
</thead>
<tbody><tr id="row791mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.3.1.1 "><p id="p793mcpsimp"><a name="p793mcpsimp"></a><a name="p793mcpsimp"></a>单/双路sensor主模式</p>
</td>
<td class="cellrowborder" valign="top" width="77%" headers="mcps1.2.3.1.2 "><p id="p795mcpsimp"><a name="p795mcpsimp"></a><a name="p795mcpsimp"></a>[默认]焊接R805,R807,R802,R846,断开R806,R845,R848,R847</p>
</td>
</tr>
<tr id="row796mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.3.1.1 "><p id="p798mcpsimp"><a name="p798mcpsimp"></a><a name="p798mcpsimp"></a>单路sensor从模式</p>
</td>
<td class="cellrowborder" valign="top" width="77%" headers="mcps1.2.3.1.2 "><p id="p800mcpsimp"><a name="p800mcpsimp"></a><a name="p800mcpsimp"></a>焊接R805,R807,R848,R847,断开R806,R845,R802,R846</p>
</td>
</tr>
<tr id="row10202142182417"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.3.1.1 "><p id="p1820244252413"><a name="p1820244252413"></a><a name="p1820244252413"></a>双路sensor从模式</p>
</td>
<td class="cellrowborder" valign="top" width="77%" headers="mcps1.2.3.1.2 "><p id="p17821757132911"><a name="p17821757132911"></a><a name="p17821757132911"></a>J1301/J1302选择10[0: JUMP，1: NO JUMP]，焊接R806,R845,R848,R847,R849,R852,R1116,R1108,R1106,R1105,断开R805,R807,R802,R846,R850,R851,R1117,R1118,R1119,R1120</p>
</td>
</tr>
</tbody>
</table>

**表 2**  SDIO1/JTAG/ETH\_LED/I2C2/IR-CUT功能的切换配置

<a name="table801mcpsimp"></a>
<table><thead align="left"><tr id="row806mcpsimp"><th class="cellrowborder" valign="top" width="23.02%" id="mcps1.2.3.1.1"><p id="p808mcpsimp"><a name="p808mcpsimp"></a><a name="p808mcpsimp"></a>MODE</p>
</th>
<th class="cellrowborder" valign="top" width="76.98%" id="mcps1.2.3.1.2"><p id="p810mcpsimp"><a name="p810mcpsimp"></a><a name="p810mcpsimp"></a>需要进行的硬件配置[0: JUMP，1: NO JUMP]</p>
</th>
</tr>
</thead>
<tbody><tr id="row817mcpsimp"><td class="cellrowborder" valign="top" width="23.02%" headers="mcps1.2.3.1.1 "><p id="p819mcpsimp"><a name="p819mcpsimp"></a><a name="p819mcpsimp"></a>SDIO1</p>
</td>
<td class="cellrowborder" valign="top" width="76.98%" headers="mcps1.2.3.1.2 "><p id="p821mcpsimp"><a name="p821mcpsimp"></a><a name="p821mcpsimp"></a>[默认]J5选择1</p>
</td>
</tr>
<tr id="row175481924175320"><td class="cellrowborder" valign="top" width="23.02%" headers="mcps1.2.3.1.1 "><p id="p7609204217532"><a name="p7609204217532"></a><a name="p7609204217532"></a>JTAG</p>
</td>
<td class="cellrowborder" valign="top" width="76.98%" headers="mcps1.2.3.1.2 "><p id="p16092042165318"><a name="p16092042165318"></a><a name="p16092042165318"></a>J5/J1301选择00</p>
</td>
</tr>
<tr id="row1758952185420"><td class="cellrowborder" valign="top" width="23.02%" headers="mcps1.2.3.1.1 "><p id="p1175818522547"><a name="p1175818522547"></a><a name="p1175818522547"></a>ETH_LED/I2C2</p>
</td>
<td class="cellrowborder" valign="top" width="76.98%" headers="mcps1.2.3.1.2 "><p id="p0758115212546"><a name="p0758115212546"></a><a name="p0758115212546"></a>[默认]J1301/J1302选择11</p>
</td>
</tr>
<tr id="row4876175514547"><td class="cellrowborder" valign="top" width="23.02%" headers="mcps1.2.3.1.1 "><p id="p7876165519548"><a name="p7876165519548"></a><a name="p7876165519548"></a>IR-CUT</p>
</td>
<td class="cellrowborder" valign="top" width="76.98%" headers="mcps1.2.3.1.2 "><p id="p187645514542"><a name="p187645514542"></a><a name="p187645514542"></a>J5/J1301选择01</p>
</td>
</tr>
</tbody>
</table>

# 操作指南<a name="ZH-CN_TOPIC_0000001836043585"></a>

-   **[注意事项](#ZH-CN_TOPIC_0000001789404410)**  

-   **[单板硬件配置](#ZH-CN_TOPIC_0000001789404422)**  

-   **[单板软件配置](#ZH-CN_TOPIC_0000001881576432)**  

## 注意事项<a name="ZH-CN_TOPIC_0000001789404410"></a>

单板适用于实验室或者工程开发环境。在开始操作之前，请先阅读以下注意事项。

-   任何情况下均不能对单板进行热插拔操作。
-   在拆封单板包装与安装之前，为避免静电释放（ESD）对单板硬件造成损伤，需采取必要的防静电措施。
-   手持单板时请拿单板的边沿，不要触碰到单板上的外露金属部分，以免静电对单板元器件造成损坏。
-   请将单板放置于干燥的平面上，并保证它远离热源、电磁干扰源与辐射源、电磁辐射敏感设备（如：医疗设备）等。
-   请对照[图1](#_Ref420592038)熟悉单板的结构布局，确保能够在单板上辨认出可操作部件，如电源、连接器以及指示灯的位置。

## 单板硬件配置<a name="ZH-CN_TOPIC_0000001789404422"></a>

DMEB 单板通过配置拨码开关，选择 Hi3516CV610-10B/20S/20G的工作模式。

>![](public_sys-resources/icon-note.gif) **说明：** 
>默认状态：SW1拨至1X1X，SW1300拨至XX01；在使用时请注意核对拨码开关是否正确。

**表 1**  启动介质选择

<a name="table836mcpsimp"></a>
<table><thead align="left"><tr id="row843mcpsimp"><th class="cellrowborder" valign="top" width="24.18%" id="mcps1.2.4.1.1"><p id="p845mcpsimp"><a name="p845mcpsimp"></a><a name="p845mcpsimp"></a>网络名</p>
</th>
<th class="cellrowborder" valign="top" width="30.44%" id="mcps1.2.4.1.2"><p id="p847mcpsimp"><a name="p847mcpsimp"></a><a name="p847mcpsimp"></a>操作方法</p>
</th>
<th class="cellrowborder" valign="top" width="45.379999999999995%" id="mcps1.2.4.1.3"><p id="p849mcpsimp"><a name="p849mcpsimp"></a><a name="p849mcpsimp"></a>含义</p>
</th>
</tr>
</thead>
<tbody><tr id="row851mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="24.18%" headers="mcps1.2.4.1.1 "><p id="p853mcpsimp"><a name="p853mcpsimp"></a><a name="p853mcpsimp"></a>BOOT_SEL1</p>
<p id="p854mcpsimp"><a name="p854mcpsimp"></a><a name="p854mcpsimp"></a>SFC_CLK/BOOT_SEL0</p>
</td>
<td class="cellrowborder" valign="top" width="30.44%" headers="mcps1.2.4.1.2 "><p id="p856mcpsimp"><a name="p856mcpsimp"></a><a name="p856mcpsimp"></a>SW1300(pin3)选择0</p>
<p id="p857mcpsimp"><a name="p857mcpsimp"></a><a name="p857mcpsimp"></a>SW1300(pin4)选择0</p>
</td>
<td class="cellrowborder" valign="top" width="45.379999999999995%" headers="mcps1.2.4.1.3 "><p id="p859mcpsimp"><a name="p859mcpsimp"></a><a name="p859mcpsimp"></a>启动介质选择</p>
<p id="p860mcpsimp"><a name="p860mcpsimp"></a><a name="p860mcpsimp"></a>00：从SPI NOR FLASH启动；</p>
</td>
</tr>
<tr id="row861mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p863mcpsimp"><a name="p863mcpsimp"></a><a name="p863mcpsimp"></a>SW1300(pin3)选择0</p>
<p id="p864mcpsimp"><a name="p864mcpsimp"></a><a name="p864mcpsimp"></a>SW1300(pin4)选择1</p>
<p id="p4542926132214"><a name="p4542926132214"></a><a name="p4542926132214"></a>并将U909更换为SPI NAND FLASH器件</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p866mcpsimp"><a name="p866mcpsimp"></a><a name="p866mcpsimp"></a>01：从SPI NAND FLASH启动；</p>
</td>
</tr>
<tr id="row867mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p869mcpsimp"><a name="p869mcpsimp"></a><a name="p869mcpsimp"></a>SW1300(pin3)选择1</p>
<p id="p870mcpsimp"><a name="p870mcpsimp"></a><a name="p870mcpsimp"></a>SW1300(pin4)选择1</p>
<p id="p591114514221"><a name="p591114514221"></a><a name="p591114514221"></a>信号线：从SDIO0切换成EMMC，焊接R828,R816,R818,R820,R822,R824,R826，断开R810,R817,R819,R821,R823,R825,R827</p>
<p id="p1418716427459"><a name="p1418716427459"></a><a name="p1418716427459"></a>电平默认3.3V,软件版本适配，即不支持HS200模式,更多信息请参考《外围设备驱动 操作指南》</p>
<p id="p8195125734217"><a name="p8195125734217"></a><a name="p8195125734217"></a>如果进一步需要支持HS200模式，电平需要切换成1.8V：焊接R812，R11,R1229.断开R813，R12,R1230.</p>
<p id="p69648115474"><a name="p69648115474"></a><a name="p69648115474"></a>更多信息请参考《外围设备驱动 操作指南》</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p872mcpsimp"><a name="p872mcpsimp"></a><a name="p872mcpsimp"></a>11：从EMMC启动；</p>
</td>
</tr>
<tr id="row873mcpsimp"><td class="cellrowborder" valign="top" width="24.18%" headers="mcps1.2.4.1.1 "><p id="p875mcpsimp"><a name="p875mcpsimp"></a><a name="p875mcpsimp"></a>SENSOR0_CLK/SFC_EMMC_BOOT_MODE</p>
</td>
<td class="cellrowborder" valign="top" width="30.44%" headers="mcps1.2.4.1.2 "><p id="p877mcpsimp"><a name="p877mcpsimp"></a><a name="p877mcpsimp"></a>SW1(pin3)</p>
</td>
<td class="cellrowborder" valign="top" width="45.379999999999995%" headers="mcps1.2.4.1.3 "><a name="ul880mcpsimp"></a><a name="ul880mcpsimp"></a><ul id="ul880mcpsimp"><li>当从SPI NOR FLASH启动时，表示SPI NOR FLASH启动地址模式选择。<p id="p882mcpsimp"><a name="p882mcpsimp"></a><a name="p882mcpsimp"></a>0：3Byte地址模式；</p>
<p id="p883mcpsimp"><a name="p883mcpsimp"></a><a name="p883mcpsimp"></a>1：4Byte地址模式。</p>
</li><li>当从SPI NAND FLASH启动时，表示SPI NAND FLASH启动模式选择。<p id="p885mcpsimp"><a name="p885mcpsimp"></a><a name="p885mcpsimp"></a>0：1线启动模式；</p>
<p id="p886mcpsimp"><a name="p886mcpsimp"></a><a name="p886mcpsimp"></a>1：4线启动模式。</p>
</li><li>当从EMMC启动时，表示EMMC启动模式选择。<p id="p888mcpsimp"><a name="p888mcpsimp"></a><a name="p888mcpsimp"></a>0：4Bit启动模式。</p>
<p id="p4227622124311"><a name="p4227622124311"></a><a name="p4227622124311"></a>1：保留。</p>
</li></ul>
</td>
</tr>
<tr id="row890mcpsimp"><td class="cellrowborder" valign="top" width="24.18%" headers="mcps1.2.4.1.1 "><p id="p892mcpsimp"><a name="p892mcpsimp"></a><a name="p892mcpsimp"></a>SENSOR1_CLK/FAST_BOOT_MODE</p>
</td>
<td class="cellrowborder" valign="top" width="30.44%" headers="mcps1.2.4.1.2 "><p id="p894mcpsimp"><a name="p894mcpsimp"></a><a name="p894mcpsimp"></a>SW1(pin1)</p>
</td>
<td class="cellrowborder" valign="top" width="45.379999999999995%" headers="mcps1.2.4.1.3 "><p id="p897mcpsimp"><a name="p897mcpsimp"></a><a name="p897mcpsimp"></a>BOOTROM串口通信模式</p>
<p id="p898mcpsimp"><a name="p898mcpsimp"></a><a name="p898mcpsimp"></a>0：直接从启动介质启动；</p>
<p id="p899mcpsimp"><a name="p899mcpsimp"></a><a name="p899mcpsimp"></a>1：进入串口烧写Flash模式。</p>
</td>
</tr>
</tbody>
</table>

**表 2**  SFC电平速率说明

<a name="table692719151419"></a>
<table><thead align="left"><tr id="row192719191410"><th class="cellrowborder" valign="top" width="25%" id="mcps1.2.4.1.1"><p id="p692712951413"><a name="p692712951413"></a><a name="p692712951413"></a>网络名</p>
</th>
<th class="cellrowborder" valign="top" width="34%" id="mcps1.2.4.1.2"><p id="p192715914145"><a name="p192715914145"></a><a name="p192715914145"></a>操作方法</p>
</th>
<th class="cellrowborder" valign="top" width="41%" id="mcps1.2.4.1.3"><p id="p13927792148"><a name="p13927792148"></a><a name="p13927792148"></a>含义</p>
</th>
</tr>
</thead>
<tbody><tr id="row8927692148"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.4.1.1 "><p id="p1292712919144"><a name="p1292712919144"></a><a name="p1292712919144"></a>DVDD3318</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.2 "><p id="p1292809141419"><a name="p1292809141419"></a><a name="p1292809141419"></a>3.3V[默认]：焊接R813,R12，断开R812,R11，在Uboot配置速率最高不超过99MHz</p>
<p id="p11928129181419"><a name="p11928129181419"></a><a name="p11928129181419"></a>1.8V：焊接R812,R11，断开R813,R12，在Uboot配置速率不超过75MHz，并将U909更换为1.8V电源的FLASH</p>
</td>
<td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.4.1.3 "><p id="p99284941416"><a name="p99284941416"></a><a name="p99284941416"></a>SFC电平对应性能，需软件适配，无硬件字配置：</p>
<p id="p179767561820"><a name="p179767561820"></a><a name="p179767561820"></a>3.3V：最高速率99MHz，默认75MHz</p>
<p id="p5998122051819"><a name="p5998122051819"></a><a name="p5998122051819"></a>1.8V：最高速率75MHz</p>
</td>
</tr>
</tbody>
</table>

## 单板软件配置<a name="ZH-CN_TOPIC_0000001881576432"></a>

-   单板的镜像已烧写到小系统中，无需再烧写，可直接使用。
-   ko、lib库以及sample已拷贝到单板里，可直接运行业务（详细如何执行sample等可参考单板readme说明）

