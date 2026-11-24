---
docs-build.title: Hi3516CV610 硬件设计 Checklist（QFN）
---

# 前言<a name="ZH-CN_TOPIC_0000001775036764"></a>

**概述<a name="section4537382116410"></a>**

本文档主要介绍Hi3516CV610芯片方案的硬件Checklist。

**产品版本<a name="section186mcpsimp"></a>**

与本文档相对应的产品版本如下。

<a name="table189mcpsimp"></a>
<table><thead align="left"><tr id="row194mcpsimp"><th class="cellrowborder" valign="top" width="32%" id="mcps1.1.3.1.1"><p id="p196mcpsimp"><a name="p196mcpsimp"></a><a name="p196mcpsimp"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68%" id="mcps1.1.3.1.2"><p id="p198mcpsimp"><a name="p198mcpsimp"></a><a name="p198mcpsimp"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row200mcpsimp"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p202mcpsimp"><a name="p202mcpsimp"></a><a name="p202mcpsimp"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p204mcpsimp"><a name="p204mcpsimp"></a><a name="p204mcpsimp"></a>V610</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-notice.gif) **须知：** 
>-   根据功能不同，将Hi3516CV610分为10B/00S/20S/00G/20G不同型号，差异部分请见《Hi3516CV610 超高清智慧视觉 SoC 产品简介》“型号配置差异”。
>-   本文档仅支持Hi3516CV610-10B/20S/20G。

**读者对象<a name="section205mcpsimp"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   单板硬件开发工程师

**符号约定<a name="section211mcpsimp"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table214mcpsimp"></a>
<table><thead align="left"><tr id="row219mcpsimp"><th class="cellrowborder" valign="top" width="21%" id="mcps1.1.3.1.1"><p id="p221mcpsimp"><a name="p221mcpsimp"></a><a name="p221mcpsimp"></a>符号</p>
</th>
<th class="cellrowborder" valign="top" width="79%" id="mcps1.1.3.1.2"><p id="p223mcpsimp"><a name="p223mcpsimp"></a><a name="p223mcpsimp"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row225mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p227mcpsimp"><a name="p227mcpsimp"></a><a name="p227mcpsimp"></a><a name="image106"></a><a name="image106"></a><span><img id="image106" src="figures/zh-cn_image_0000001775196440.png" height="25.270000000000003" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p229mcpsimp"><a name="p229mcpsimp"></a><a name="p229mcpsimp"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row230mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p232mcpsimp"><a name="p232mcpsimp"></a><a name="p232mcpsimp"></a><a name="image107"></a><a name="image107"></a><span><img id="image107" src="figures/zh-cn_image_0000001821796393.png" height="25.270000000000003" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p234mcpsimp"><a name="p234mcpsimp"></a><a name="p234mcpsimp"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row235mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p237mcpsimp"><a name="p237mcpsimp"></a><a name="p237mcpsimp"></a><a name="image108"></a><a name="image108"></a><span><img id="image108" src="figures/zh-cn_image_0000001775196436.png" height="25.270000000000003" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p239mcpsimp"><a name="p239mcpsimp"></a><a name="p239mcpsimp"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row240mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p242mcpsimp"><a name="p242mcpsimp"></a><a name="p242mcpsimp"></a><a name="image109"></a><a name="image109"></a><span><img id="image109" src="figures/zh-cn_image_0000001775036768.png" height="25.270000000000003" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p244mcpsimp"><a name="p244mcpsimp"></a><a name="p244mcpsimp"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p245mcpsimp"><a name="p245mcpsimp"></a><a name="p245mcpsimp"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row246mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p248mcpsimp"><a name="p248mcpsimp"></a><a name="p248mcpsimp"></a><a name="image110"></a><a name="image110"></a><span><img id="image110" src="figures/zh-cn_image_0000001821836365.png" height="25.270000000000003" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p250mcpsimp"><a name="p250mcpsimp"></a><a name="p250mcpsimp"></a>对正文中重点信息的补充说明。</p>
<p id="p251mcpsimp"><a name="p251mcpsimp"></a><a name="p251mcpsimp"></a>“说明”不是安全警示信息，不涉及人身、设备及环境伤害信息。</p>
</td>
</tr>
</tbody>
</table>

**修改记录<a name="section252mcpsimp"></a>**

<a name="table254mcpsimp"></a>
<table><thead align="left"><tr id="row260mcpsimp"><th class="cellrowborder" valign="top" width="21%" id="mcps1.1.4.1.1"><p id="p262mcpsimp"><a name="p262mcpsimp"></a><a name="p262mcpsimp"></a>文档版本</p>
</th>
<th class="cellrowborder" valign="top" width="26%" id="mcps1.1.4.1.2"><p id="p264mcpsimp"><a name="p264mcpsimp"></a><a name="p264mcpsimp"></a>发布日期</p>
</th>
<th class="cellrowborder" valign="top" width="53%" id="mcps1.1.4.1.3"><p id="p266mcpsimp"><a name="p266mcpsimp"></a><a name="p266mcpsimp"></a>修改说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row276mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.4.1.1 "><p id="p278mcpsimp"><a name="p278mcpsimp"></a><a name="p278mcpsimp"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="26%" headers="mcps1.1.4.1.2 "><p id="p280mcpsimp"><a name="p280mcpsimp"></a><a name="p280mcpsimp"></a>2026-06-30</p>
</td>
<td class="cellrowborder" valign="top" width="53%" headers="mcps1.1.4.1.3 "><p id="p282mcpsimp"><a name="p282mcpsimp"></a><a name="p282mcpsimp"></a>第1次临时版本发布。</p>
</td>
</tr>
</tbody>
</table>

# Checklist<a name="ZH-CN_TOPIC_0000001821796385"></a>

-   **[芯片电源地的设计要求](#ZH-CN_TOPIC_0000001775196424)**  

-   **[主芯片时钟电路设计要求](#ZH-CN_TOPIC_0000001821796373)**  

-   **[上下电时序设计要求](#ZH-CN_TOPIC_0000001775036752)**  

-   **[复位电路设计要求](#ZH-CN_TOPIC_0000001821836345)**  

-   **[IO电源设计要求](#ZH-CN_TOPIC_0000001775036760)**  

-   **[DDR电路设计要求](#ZH-CN_TOPIC_0000001821836361)**  

-   **[SPI NOR/SPI Nand/eMMC电路设计要求](#ZH-CN_TOPIC_0000001821796377)**  

-   **[SPI/I2C电路设计要求](#ZH-CN_TOPIC_0000001821836357)**  

-   **[视频输入电路设计要求](#ZH-CN_TOPIC_0000001821796389)**  

-   **[音频电路设计要求](#ZH-CN_TOPIC_0000001821836353)**  

-   **[ETH电路设计要求](#ZH-CN_TOPIC_0000001821796381)**  

-   **[USB电路设计要求](#ZH-CN_TOPIC_0000001775036748)**  

-   **[JTAG和系统控制电路设计要求](#ZH-CN_TOPIC_0000001775196416)**  

-   **[SDIO电路设计要求](#ZH-CN_TOPIC_0000001775196428)**  

-   **[UART电路设计要求](#ZH-CN_TOPIC_0000001821836349)**  

-   **[特殊GPIO设计要求](#ZH-CN_TOPIC_0000001775196432)**  

## 芯片电源地的设计要求<a name="ZH-CN_TOPIC_0000001775196424"></a>

<a name="table285mcpsimp"></a>
<table><thead align="left"><tr id="row292mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p294mcpsimp"><a name="p294mcpsimp"></a><a name="p294mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="42.34%" id="mcps1.1.5.1.2"><p id="p296mcpsimp"><a name="p296mcpsimp"></a><a name="p296mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="28.660000000000004%" id="mcps1.1.5.1.3"><p id="p298mcpsimp"><a name="p298mcpsimp"></a><a name="p298mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.5.1.4"><p id="p300mcpsimp"><a name="p300mcpsimp"></a><a name="p300mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row302mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="42.34%" headers="mcps1.1.5.1.2 "><p id="p5732194010119"><a name="p5732194010119"></a><a name="p5732194010119"></a>VDD电源选型:</p>
<p id="p3225161014596"><a name="p3225161014596"></a><a name="p3225161014596"></a>针对Hi3516CV610-10B，SOC的电源芯片选型要求其供电能力不小于2A，要求使用非轻载高效器件，选择开关频率1MHz及以上，非轻载高效的DC-DC，具体参考Hi3516CV610QDMEB最新原理图；</p>
<p id="p199588139592"><a name="p199588139592"></a><a name="p199588139592"></a>针对Hi3516CV610-20S/20G，SOC的电源芯片选型要求其供电能力不小于2.5A，要求使用非轻载高效器件，选择开关频率1MHz及以上，非轻载高效的DC-DC,具体参考Hi3516CV610QDMEB最新原理图；VDD电源的实际电压由SVB动态调压电路控制，具体参考Hi3516CV610QDMEB最新原理图。DCDC使用请咨询DCDC原厂。</p>
</td>
<td class="cellrowborder" valign="top" width="28.660000000000004%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row1815110227378"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="42.34%" headers="mcps1.1.5.1.2 "><p id="p16152192283710"><a name="p16152192283710"></a><a name="p16152192283710"></a>VDD电容滤波电容类型、数量和布局要求复制Hi3516CV610QDMEB，特别注意PIN11、PIN14及PIN 50需要表贴电容，具体参考Hi3516CV610QDMEB最新原理图和PCB。</p>
</td>
<td class="cellrowborder" valign="top" width="28.660000000000004%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row8865115114410"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="42.34%" headers="mcps1.1.5.1.2 "><p id="p88657519445"><a name="p88657519445"></a><a name="p88657519445"></a>保证VDD电源铜皮宽度达2A及以上的通流能力，DC-DC尽量靠近SOC放置；在兼顾散热孔前提下，保证芯片供电脚附近的铜皮不要被GND过孔打碎。详细请见《Hi3516CV610 硬件设计用户指南（QFN）》“2.1 电源与滤波电容设计”小节。</p>
</td>
<td class="cellrowborder" valign="top" width="28.660000000000004%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row314mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="42.34%" headers="mcps1.1.5.1.2 "><p id="p317mcpsimp"><a name="p317mcpsimp"></a><a name="p317mcpsimp"></a>Hi3516CV610内核电源必须采用SVB调压电路，否则会出现不稳定或死机等不可预知的现象。</p>
</td>
<td class="cellrowborder" valign="top" width="28.660000000000004%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row320mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="42.34%" headers="mcps1.1.5.1.2 "><p id="p323mcpsimp"><a name="p323mcpsimp"></a><a name="p323mcpsimp"></a>复位电源上电时序，请参见《Hi3516CV610 硬件设计用户指南（QFN）》“1.2.5 上下电时序”小节。</p>
<p id="p324mcpsimp"><a name="p324mcpsimp"></a><a name="p324mcpsimp"></a>复位电源下电时序，请参见《Hi3516CV610 硬件设计用户指南（QFN）》“1.2.5 上下电时序”小节。</p>
</td>
<td class="cellrowborder" valign="top" width="28.660000000000004%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row327mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="42.34%" headers="mcps1.1.5.1.2 "><p id="p332mcpsimp"><a name="p332mcpsimp"></a><a name="p332mcpsimp"></a>AVDD33_PLL与3.3V之间用磁珠（1kΩ@100MHz，内阻小于1.25Ω）进行隔离,靠近SOC放2.2uF电容， 滤波电容独立过孔与内层GND相连，TOP层与bottom层不与GND连接，选用非轻载高效DCDC<strong id="b449665810487"><a name="b449665810487"></a><a name="b449665810487"></a>。</strong></p>
<p id="p336mcpsimp"><a name="p336mcpsimp"></a><a name="p336mcpsimp"></a>AVDD33_DDR_PLL与3.3V之间用磁珠（1kΩ@100MHz，内阻小于1.25Ω）进行隔离，靠近SOC放100nF电容。</p>
</td>
<td class="cellrowborder" valign="top" width="28.660000000000004%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>


## 主芯片时钟电路设计要求<a name="ZH-CN_TOPIC_0000001821796373"></a>

<a name="table342mcpsimp"></a>
<table><thead align="left"><tr id="row349mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p351mcpsimp"><a name="p351mcpsimp"></a><a name="p351mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.2"><p id="p353mcpsimp"><a name="p353mcpsimp"></a><a name="p353mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.3"><p id="p355mcpsimp"><a name="p355mcpsimp"></a><a name="p355mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.4"><p id="p357mcpsimp"><a name="p357mcpsimp"></a><a name="p357mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row359mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p362mcpsimp"><a name="p362mcpsimp"></a><a name="p362mcpsimp"></a>主芯片需要一个24MHz外接时钟，最大偏差&plusmn;30ppm。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row365mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p368mcpsimp"><a name="p368mcpsimp"></a><a name="p368mcpsimp"></a>RTC时钟需要一个32.768kHz外接时钟，内置RTC的计时精度主要取决于外部晶体，请综合考虑晶体频率误差、温度漂移等因素，选择合适的晶体。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row371mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p374mcpsimp"><a name="p374mcpsimp"></a><a name="p374mcpsimp"></a>晶体及Xin，Xout，信号走线越短越好且全程做包地处理，保证有完整的参考平面，晶体电路下不能有高速信号穿过。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row377mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p380mcpsimp"><a name="p380mcpsimp"></a><a name="p380mcpsimp"></a>确保板面干净、整洁，防止锡渣粘连漏电，导致外置晶体高湿环境不起振。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## 上下电时序设计要求<a name="ZH-CN_TOPIC_0000001775036752"></a>

<a name="table384mcpsimp"></a>
<table><thead align="left"><tr id="row391mcpsimp"><th class="cellrowborder" valign="top" width="6.0606060606060606%" id="mcps1.1.5.1.1"><p id="p393mcpsimp"><a name="p393mcpsimp"></a><a name="p393mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="32.32323232323232%" id="mcps1.1.5.1.2"><p id="p395mcpsimp"><a name="p395mcpsimp"></a><a name="p395mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="31.313131313131308%" id="mcps1.1.5.1.3"><p id="p397mcpsimp"><a name="p397mcpsimp"></a><a name="p397mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="30.303030303030305%" id="mcps1.1.5.1.4"><p id="p399mcpsimp"><a name="p399mcpsimp"></a><a name="p399mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row401mcpsimp"><td class="cellrowborder" valign="top" width="6.0606060606060606%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="32.32323232323232%" headers="mcps1.1.5.1.2 "><p id="p404mcpsimp"><a name="p404mcpsimp"></a><a name="p404mcpsimp"></a>上电时序要求3.3V(1.8V)&gt;DDRIO&gt;VDD&gt;RESET。</p>
</td>
<td class="cellrowborder" valign="top" width="31.313131313131308%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.303030303030305%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row407mcpsimp"><td class="cellrowborder" valign="top" width="6.0606060606060606%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="32.32323232323232%" headers="mcps1.1.5.1.2 "><p id="p410mcpsimp"><a name="p410mcpsimp"></a><a name="p410mcpsimp"></a>3.3V到Core电源稳定时间需要在8ms以内。</p>
</td>
<td class="cellrowborder" valign="top" width="31.313131313131308%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.303030303030305%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row413mcpsimp"><td class="cellrowborder" valign="top" width="6.0606060606060606%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="32.32323232323232%" headers="mcps1.1.5.1.2 "><p id="p416mcpsimp"><a name="p416mcpsimp"></a><a name="p416mcpsimp"></a>下电时序要求:</p>
<p id="p417mcpsimp"><a name="p417mcpsimp"></a><a name="p417mcpsimp"></a>当3.3V电源电平下降到POR的<span>阈值</span>时，触发POR产生复位信号&gt;RESET&gt;VDD下电</p>
</td>
<td class="cellrowborder" valign="top" width="31.313131313131308%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.303030303030305%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## 复位电路设计要求<a name="ZH-CN_TOPIC_0000001821836345"></a>

<a name="table428mcpsimp"></a>
<table><thead align="left"><tr id="row435mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p437mcpsimp"><a name="p437mcpsimp"></a><a name="p437mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="33%" id="mcps1.1.5.1.2"><p id="p439mcpsimp"><a name="p439mcpsimp"></a><a name="p439mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="28.999999999999996%" id="mcps1.1.5.1.3"><p id="p441mcpsimp"><a name="p441mcpsimp"></a><a name="p441mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.4"><p id="p443mcpsimp"><a name="p443mcpsimp"></a><a name="p443mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row458mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="33%" headers="mcps1.1.5.1.2 "><p id="p461mcpsimp"><a name="p461mcpsimp"></a><a name="p461mcpsimp"></a>小系统相关的外设（例如：存放boot的flash器件）必须先于或同时于Hi3516CV610释放复位信号，否则可能会出现无法启动等异常情况。</p>
</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>


## IO电源设计要求<a name="ZH-CN_TOPIC_0000001775036760"></a>

<a name="table501mcpsimp"></a>
<table><thead align="left"><tr id="row508mcpsimp"><th class="cellrowborder" valign="top" width="6.9306930693069315%" id="mcps1.1.5.1.1"><p id="p510mcpsimp"><a name="p510mcpsimp"></a><a name="p510mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="41.584158415841586%" id="mcps1.1.5.1.2"><p id="p512mcpsimp"><a name="p512mcpsimp"></a><a name="p512mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="30.693069306930692%" id="mcps1.1.5.1.3"><p id="p514mcpsimp"><a name="p514mcpsimp"></a><a name="p514mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="20.792079207920793%" id="mcps1.1.5.1.4"><p id="p516mcpsimp"><a name="p516mcpsimp"></a><a name="p516mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row518mcpsimp"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="41.584158415841586%" headers="mcps1.1.5.1.2 "><p id="p521mcpsimp"><a name="p521mcpsimp"></a><a name="p521mcpsimp"></a>IO电源（管脚名DVDD33）：连接数字3.3V电源。Sensor时钟、MIPI/LVDS接口电源（管脚名AVDD18_MIPIRX）：连接数字1.8V电源。</p>
<p id="p19338175920561"><a name="p19338175920561"></a><a name="p19338175920561"></a>FLASH、EMMC、SDIO0接口IO电源（管脚名DVDD3318_FLASH）：连接数字3.3V/1.8V，实际连接的电源要与对接芯片的接口电平保持一致。</p>
<p id="p14563201819586"><a name="p14563201819586"></a><a name="p14563201819586"></a>sensor配置管脚IO电源（管脚名DVDD3318_SENSOR）：支持3.3V/1.8V电源，实际连接的电源要与对接芯片的接口电平保持一致。</p>
</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="20.792079207920793%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row524mcpsimp"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="41.584158415841586%" headers="mcps1.1.5.1.2 "><p id="p143292176018"><a name="p143292176018"></a><a name="p143292176018"></a>DVDD3318_FLASH电平存在3.3V和1.8V，两种电平模式支持最高速率不同：3.3V最高99MHz,1.8V最高75MHz，在硬件设计时，需要特别注意软件与硬件适配，如果选择1.8V器件，uboot表格软件上要适配最大不超过75MHz的频率；如果选择3.3V器件，uboot表格软件上要适配最大不超过99MHz的频率；防止出现速率与电平不匹配，出现flash启动异常。DMEB默认适配75MHz,如有快启需求，需要更新软件。</p>
<p id="p527mcpsimp"><a name="p527mcpsimp"></a><a name="p527mcpsimp"></a><strong id="b185781633185916"><a name="b185781633185916"></a><a name="b185781633185916"></a>务必进行软、硬件速率适配</strong></p>
</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="20.792079207920793%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## DDR电路设计要求<a name="ZH-CN_TOPIC_0000001821836361"></a>

<a name="table543mcpsimp"></a>
<table><thead align="left"><tr id="row550mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p552mcpsimp"><a name="p552mcpsimp"></a><a name="p552mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.2"><p id="p554mcpsimp"><a name="p554mcpsimp"></a><a name="p554mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.3"><p id="p556mcpsimp"><a name="p556mcpsimp"></a><a name="p556mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.4"><p id="p558mcpsimp"><a name="p558mcpsimp"></a><a name="p558mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row560mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p1761812141925"><a name="p1761812141925"></a><a name="p1761812141925"></a>Hi3516CV610-10B内置DDR2，电源典型IO电压（管脚名VDDIO_DDR）：连接1.8V/1.5V电源。</p>
<p id="p1962692612217"><a name="p1962692612217"></a><a name="p1962692612217"></a>Hi3516CV610-20S/20G内置DDR3/3L，电源典型IO电压（管脚名VDDIO_DDR）：连接1.5V（DDR3）/1.35V(DDR3L)电源。</p>
<p id="p341315396219"><a name="p341315396219"></a><a name="p341315396219"></a>电源芯片选型要求非轻载高效器件。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## SPI NOR/SPI Nand/eMMC电路设计要求<a name="ZH-CN_TOPIC_0000001821796377"></a>

<a name="table595mcpsimp"></a>
<table><thead align="left"><tr id="row602mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p604mcpsimp"><a name="p604mcpsimp"></a><a name="p604mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.2"><p id="p606mcpsimp"><a name="p606mcpsimp"></a><a name="p606mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.3"><p id="p608mcpsimp"><a name="p608mcpsimp"></a><a name="p608mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.4"><p id="p610mcpsimp"><a name="p610mcpsimp"></a><a name="p610mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row612mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p61421647513"><a name="p61421647513"></a><a name="p61421647513"></a>FLASH的设计要求请参考《Hi3516CV610 硬件设计用户指南（QFN）》“1.1.6 FLASH原理图设计”和“2.4 FLASH电路设计”小节。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row618mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p622mcpsimp"><a name="p622mcpsimp"></a><a name="p622mcpsimp"></a>DVDD3318_FLASH电平存在3.3V和1.8V，两种电平模式支持最高速率不同：3.3V最高99MHz,1.8V最高75MHz，在硬件设计时，需要特别注意软件与硬件适配，防止出现速率与电平不匹配，出现flash启动异常。</p>
<p id="p143292176018"><a name="p143292176018"></a><a name="p143292176018"></a>特别注意：如果选择1.8V器件，uboot表格软件上要适配最大不超过75MHz的频率；如果选择3.3V器件，uboot表格软件上要适配最大不超过99MHz的频率；防止出现速率与电平不匹配，出现flash启动异常。DMEB默认适配75MHz,如有快启需求，需要更新软件。</p>
<p id="p527mcpsimp"><a name="p527mcpsimp"></a><a name="p527mcpsimp"></a><strong id="b185781633185916"><a name="b185781633185916"></a><a name="b185781633185916"></a>务必进行软、硬件速率适配</strong></p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## SPI/I2C电路设计要求<a name="ZH-CN_TOPIC_0000001821836357"></a>

<a name="table641mcpsimp"></a>
<table><thead align="left"><tr id="row648mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p650mcpsimp"><a name="p650mcpsimp"></a><a name="p650mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.2"><p id="p652mcpsimp"><a name="p652mcpsimp"></a><a name="p652mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.3"><p id="p654mcpsimp"><a name="p654mcpsimp"></a><a name="p654mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.4"><p id="p656mcpsimp"><a name="p656mcpsimp"></a><a name="p656mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row658mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p661mcpsimp"><a name="p661mcpsimp"></a><a name="p661mcpsimp"></a>I2C信号SCL、SDA,需要外接上拉电阻，根据总线负载不同，选择不同阻值的电阻。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row670mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p673mcpsimp"><a name="p673mcpsimp"></a><a name="p673mcpsimp"></a>I<sup id="sup674mcpsimp"><a name="sup674mcpsimp"></a><a name="sup674mcpsimp"></a>2</sup>C总线上各器件地址不要冲突。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## 视频输入电路设计要求<a name="ZH-CN_TOPIC_0000001821796389"></a>

<a name="table678mcpsimp"></a>
<table><thead align="left"><tr id="row685mcpsimp"><th class="cellrowborder" valign="top" width="6.5600000000000005%" id="mcps1.1.5.1.1"><p id="p687mcpsimp"><a name="p687mcpsimp"></a><a name="p687mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="36.54%" id="mcps1.1.5.1.2"><p id="p689mcpsimp"><a name="p689mcpsimp"></a><a name="p689mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="25.900000000000002%" id="mcps1.1.5.1.3"><p id="p691mcpsimp"><a name="p691mcpsimp"></a><a name="p691mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.4"><p id="p693mcpsimp"><a name="p693mcpsimp"></a><a name="p693mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row695mcpsimp"><td class="cellrowborder" valign="top" width="6.5600000000000005%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.54%" headers="mcps1.1.5.1.2 "><p id="p698mcpsimp"><a name="p698mcpsimp"></a><a name="p698mcpsimp"></a>Hi3516CV610支持多路sensor输入，sensor的配置接口电平只支持3.3V/1.8V,设计请与对接sensor的电平匹配。</p>
</td>
<td class="cellrowborder" valign="top" width="25.900000000000002%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row701mcpsimp"><td class="cellrowborder" valign="top" width="6.5600000000000005%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.54%" headers="mcps1.1.5.1.2 "><p id="p704mcpsimp"><a name="p704mcpsimp"></a><a name="p704mcpsimp"></a>MIPI RX/LVDS接口内置了100Ω跨接匹配电阻，外部无需再设计或者预留。</p>
<p id="p705mcpsimp"><a name="p705mcpsimp"></a><a name="p705mcpsimp"></a>MIPI Rx/LVDS接口的设计要求，请参考《Hi3516CV610 硬件设计用户指南（QFN）》“1.3.2 音视频接口”小节的sensor配置接口设计。</p>
<p id="p706mcpsimp"><a name="p706mcpsimp"></a><a name="p706mcpsimp"></a>VI接口应用场景请参考《Hi3516CV610 VI输入场景详细说明》。</p>
</td>
<td class="cellrowborder" valign="top" width="25.900000000000002%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row709mcpsimp"><td class="cellrowborder" valign="top" width="6.5600000000000005%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.54%" headers="mcps1.1.5.1.2 "><p id="p712mcpsimp"><a name="p712mcpsimp"></a><a name="p712mcpsimp"></a>MIPI RX[0:1]的数据信号的线长均以MIPI RX[0:1]时钟信号的线长为基准，偏差控制在&plusmn;300mil以内(封装+PCB联合控制等长；</p>
<p id="p713mcpsimp"><a name="p713mcpsimp"></a><a name="p713mcpsimp"></a>差分信号组内走线长度偏差控制在&plusmn;5mil以内，差分阻抗控制在100Ω。</p>
<p id="p714mcpsimp"><a name="p714mcpsimp"></a><a name="p714mcpsimp"></a><strong id="b715mcpsimp"><a name="b715mcpsimp"></a><a name="b715mcpsimp"></a>注意：差分信号经过连接器时，相邻差分信号对之间必须使用GND管脚进行隔离。</strong></p>
</td>
<td class="cellrowborder" valign="top" width="25.900000000000002%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row718mcpsimp"><td class="cellrowborder" valign="top" width="6.5600000000000005%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.54%" headers="mcps1.1.5.1.2 "><p id="p721mcpsimp"><a name="p721mcpsimp"></a><a name="p721mcpsimp"></a>VI_CLK需在源端串33Ω，VI接口输入BT.1120信号时，高8bit是Y（亮度）信号，低8bit是C（色度）信号，注意不要对接错误。详细见《Hi3516CV610 VI输入场景详细说明》。</p>
</td>
<td class="cellrowborder" valign="top" width="25.900000000000002%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row12609113135913"><td class="cellrowborder" valign="top" width="6.5600000000000005%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.54%" headers="mcps1.1.5.1.2 "><p id="p1160912312594"><a name="p1160912312594"></a><a name="p1160912312594"></a>请参考“1.3.2.4 VI接口设计”中MIPI 4Lane模式及2lane+2lane模式下的线序要求进行检查</p>
</td>
<td class="cellrowborder" valign="top" width="25.900000000000002%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row4170131532719"><td class="cellrowborder" valign="top" width="6.5600000000000005%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.54%" headers="mcps1.1.5.1.2 "><p id="p1588122692716"><a name="p1588122692716"></a><a name="p1588122692716"></a>当两路时钟同时工作时，注意检查配置和物理连接。</p>
<p id="p112206374263"><a name="p112206374263"></a><a name="p112206374263"></a>sensor CLK其信号走线在 15 inch以内，其频率需在26MHz以内，sensor CLK其信号走线在4 inch，其频率需在75MHz以内。</p>
</td>
<td class="cellrowborder" valign="top" width="25.900000000000002%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## 音频电路设计要求<a name="ZH-CN_TOPIC_0000001821836353"></a>

<a name="table725mcpsimp"></a>
<table><thead align="left"><tr id="row732mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p734mcpsimp"><a name="p734mcpsimp"></a><a name="p734mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="36.33%" id="mcps1.1.5.1.2"><p id="p736mcpsimp"><a name="p736mcpsimp"></a><a name="p736mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="27.67%" id="mcps1.1.5.1.3"><p id="p738mcpsimp"><a name="p738mcpsimp"></a><a name="p738mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="28.999999999999996%" id="mcps1.1.5.1.4"><p id="p740mcpsimp"><a name="p740mcpsimp"></a><a name="p740mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row742mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.33%" headers="mcps1.1.5.1.2 "><p id="p745mcpsimp"><a name="p745mcpsimp"></a><a name="p745mcpsimp"></a>AC_VREF引脚上的滤波电容2.2uF+100nF。</p>
<p id="p746mcpsimp"><a name="p746mcpsimp"></a><a name="p746mcpsimp"></a>电容需要靠近主芯片放置，滤波电容地与强干扰的数字地做隔离。</p>
</td>
<td class="cellrowborder" valign="top" width="27.67%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row749mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.33%" headers="mcps1.1.5.1.2 "><p id="p752mcpsimp"><a name="p752mcpsimp"></a><a name="p752mcpsimp"></a>Hi3516CV610提供了1个AC_MICBIAS管脚，</p>
<p id="p753mcpsimp"><a name="p753mcpsimp"></a><a name="p753mcpsimp"></a>AC_MICBIAS管脚处需要放置一个2.2uF电容，与强干扰的数字地做隔离。</p>
</td>
<td class="cellrowborder" valign="top" width="27.67%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row756mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.33%" headers="mcps1.1.5.1.2 "><p id="p759mcpsimp"><a name="p759mcpsimp"></a><a name="p759mcpsimp"></a>Audio模块容易受电源噪声和信号串扰影响，为了有效降低音频底噪，需要根据使用场景做相应处理，具体请见《Hi3516CV610 硬件设计用户指南（QFN）》“2.7模拟音频电路设计”小节。</p>
</td>
<td class="cellrowborder" valign="top" width="27.67%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row762mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.33%" headers="mcps1.1.5.1.2 "><p id="p765mcpsimp"><a name="p765mcpsimp"></a><a name="p765mcpsimp"></a>在使用MIC输入时，仅支持差分输入，用伪差分接入方式，负端接地，伴随正端从座子处一直接入SOC。</p>
</td>
<td class="cellrowborder" valign="top" width="27.67%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row768mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.33%" headers="mcps1.1.5.1.2 "><p id="p771mcpsimp"><a name="p771mcpsimp"></a><a name="p771mcpsimp"></a>音频输入信号上的隔直电容靠近Hi3516CV610放置，电容容值推荐选择2.2uF，并靠近SOC串4.7KΩ电阻。</p>
</td>
<td class="cellrowborder" valign="top" width="27.67%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row774mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.33%" headers="mcps1.1.5.1.2 "><p id="p777mcpsimp"><a name="p777mcpsimp"></a><a name="p777mcpsimp"></a>模拟音频输入输出信号、MICBIAS信号以GND为参考平面，并保证参考平面完整。</p>
</td>
<td class="cellrowborder" valign="top" width="27.67%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row780mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.33%" headers="mcps1.1.5.1.2 "><p id="p783mcpsimp"><a name="p783mcpsimp"></a><a name="p783mcpsimp"></a>模拟音频输入全程包地处理，差分时要求整组包地，输出信号、MICBIAS信号要求全程包地处理，并且相邻信号之间的GND过孔均匀放置。</p>
</td>
<td class="cellrowborder" valign="top" width="27.67%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row786mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.33%" headers="mcps1.1.5.1.2 "><p id="p789mcpsimp"><a name="p789mcpsimp"></a><a name="p789mcpsimp"></a>为获得较好的音频质量，建议在音频输出管脚AC_OUT的外围增加音频放大器以及滤波电路，详细请参考Hi3516CV610QDMEB板最新版本原理图。</p>
</td>
<td class="cellrowborder" valign="top" width="27.67%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row106751612183520"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.33%" headers="mcps1.1.5.1.2 "><p id="p11925745143417"><a name="p11925745143417"></a><a name="p11925745143417"></a>电源 (特别是VDD)、音频信号线及功放运放器件的电源走线、信号走线不要出现空间重叠，做好空间隔离。</p>
<p id="p1254313285352"><a name="p1254313285352"></a><a name="p1254313285352"></a>如果SOC VDD的DCDC输入电源与运放或者功放供电电源合并，PCB设计上注意VDD的DCDC输入电源与运放或者功放的电源Y型走线。</p>
</td>
<td class="cellrowborder" valign="top" width="27.67%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row792mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="36.33%" headers="mcps1.1.5.1.2 "><p id="p795mcpsimp"><a name="p795mcpsimp"></a><a name="p795mcpsimp"></a>I2S接口的MCLK需在芯片近端串联33Ω电阻，用以获取更好的信号质量。</p>
</td>
<td class="cellrowborder" valign="top" width="27.67%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## ETH电路设计要求<a name="ZH-CN_TOPIC_0000001821796381"></a>

<a name="table840mcpsimp"></a>
<table><thead align="left"><tr id="row847mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p849mcpsimp"><a name="p849mcpsimp"></a><a name="p849mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="34.73%" id="mcps1.1.5.1.2"><p id="p851mcpsimp"><a name="p851mcpsimp"></a><a name="p851mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="27.27%" id="mcps1.1.5.1.3"><p id="p853mcpsimp"><a name="p853mcpsimp"></a><a name="p853mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.4"><p id="p855mcpsimp"><a name="p855mcpsimp"></a><a name="p855mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row857mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="34.73%" headers="mcps1.1.5.1.2 "><p id="p26752527123"><a name="p26752527123"></a><a name="p26752527123"></a>FE模块的模拟电源AVDD33_FE建议预留0Ω电阻与系统数字3.3V电源隔离，靠近管脚放置一个100nF电容。</p>
</td>
<td class="cellrowborder" valign="top" width="27.27%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row863mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="34.73%" headers="mcps1.1.5.1.2 "><p id="p3674161902920"><a name="p3674161902920"></a><a name="p3674161902920"></a>FE网口点灯控制管脚，存在3.3V和1.8V两种电平，根据实际LED选型进行设计。</p>
<p id="p10713355337"><a name="p10713355337"></a><a name="p10713355337"></a><strong id="b106401916173411"><a name="b106401916173411"></a><a name="b106401916173411"></a>注意：GPIO管脚外部的上下拉电阻设计与LED默认状态保持匹配，以防出现上电时LED异常“闪烁”的问题。</strong></p>
</td>
<td class="cellrowborder" valign="top" width="27.27%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row175408449137"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="34.73%" headers="mcps1.1.5.1.2 "><p id="p1754114448133"><a name="p1754114448133"></a><a name="p1754114448133"></a>防护设计，SOC与变压器间，串接2Ω电阻，封装大小0603，差分线PN之间预留TVS管电路，根据要求，实际测试TVS是否需要加上，建议参考Hi3516CV610QDMEB中的设计。</p>
</td>
<td class="cellrowborder" valign="top" width="27.27%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row8413154313368"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="34.73%" headers="mcps1.1.5.1.2 "><p id="p194861851123515"><a name="p194861851123515"></a><a name="p194861851123515"></a>LED灯设计需要增加限流电阻，不可IO直驱。</p>
</td>
<td class="cellrowborder" valign="top" width="27.27%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row869mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="34.73%" headers="mcps1.1.5.1.2 "><p id="p615mcpsimp"><a name="p615mcpsimp"></a><a name="p615mcpsimp"></a>ETH的设计要求请参考《Hi3516CV610 硬件设计用户指南（QFN）》的“1.3.1 百兆网络接口（FE接口）”和“2.5 FE信号PCB设计”小节。</p>
</td>
<td class="cellrowborder" valign="top" width="27.27%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>


## USB电路设计要求<a name="ZH-CN_TOPIC_0000001775036748"></a>

<a name="table882mcpsimp"></a>
<table><thead align="left"><tr id="row889mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p891mcpsimp"><a name="p891mcpsimp"></a><a name="p891mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.2"><p id="p893mcpsimp"><a name="p893mcpsimp"></a><a name="p893mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.3"><p id="p895mcpsimp"><a name="p895mcpsimp"></a><a name="p895mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.4"><p id="p897mcpsimp"><a name="p897mcpsimp"></a><a name="p897mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row899mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p902mcpsimp"><a name="p902mcpsimp"></a><a name="p902mcpsimp"></a>Hi3516CV610提供1个USB2.0接口，USB支持Host或者Device。详细请参考《Hi3516CV610 硬件设计用户指南（QFN）》“1.3.5 USB2.0接口”和“2.9 USB2.0信号设计”小节。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## JTAG和系统控制电路设计要求<a name="ZH-CN_TOPIC_0000001775196416"></a>

<a name="table906mcpsimp"></a>
<table><thead align="left"><tr id="row913mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p915mcpsimp"><a name="p915mcpsimp"></a><a name="p915mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.2"><p id="p917mcpsimp"><a name="p917mcpsimp"></a><a name="p917mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.3"><p id="p919mcpsimp"><a name="p919mcpsimp"></a><a name="p919mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.4"><p id="p921mcpsimp"><a name="p921mcpsimp"></a><a name="p921mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row923mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p926mcpsimp"><a name="p926mcpsimp"></a><a name="p926mcpsimp"></a>JTAG的TDI、TDO、TMS接4.7KΩ的上拉电阻，TCK接1KΩ的下拉电阻，TRSTN信号接10KΩ的下拉电阻，预留上拉电阻。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## SDIO电路设计要求<a name="ZH-CN_TOPIC_0000001775196428"></a>

<a name="table930mcpsimp"></a>
<table><thead align="left"><tr id="row937mcpsimp"><th class="cellrowborder" valign="top" width="6.9306930693069315%" id="mcps1.1.5.1.1"><p id="p939mcpsimp"><a name="p939mcpsimp"></a><a name="p939mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="31.683168316831683%" id="mcps1.1.5.1.2"><p id="p941mcpsimp"><a name="p941mcpsimp"></a><a name="p941mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="30.693069306930692%" id="mcps1.1.5.1.3"><p id="p943mcpsimp"><a name="p943mcpsimp"></a><a name="p943mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="30.693069306930692%" id="mcps1.1.5.1.4"><p id="p945mcpsimp"><a name="p945mcpsimp"></a><a name="p945mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row947mcpsimp"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.1.5.1.2 "><p id="p950mcpsimp"><a name="p950mcpsimp"></a><a name="p950mcpsimp"></a>SDIO0/1_CARD_POWER_EN_N低电平有效，其电平为3.3V电平。</p>
</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row953mcpsimp"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.1.5.1.2 "><p id="p956mcpsimp"><a name="p956mcpsimp"></a><a name="p956mcpsimp"></a>SDIO0/1可用于对接SD卡，SDIO0支持3318电源。</p>
</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row972mcpsimp"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.1.5.1.2 "><p id="p975mcpsimp"><a name="p975mcpsimp"></a><a name="p975mcpsimp"></a>当使用SD卡功能时，SDIO0/1_CARD_DETECT信号建议预留外接上拉电阻，推荐上拉电阻10KΩ。</p>
</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row980mcpsimp"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.1.5.1.2 "><p id="p983mcpsimp"><a name="p983mcpsimp"></a><a name="p983mcpsimp"></a>PCB布局时，SD卡背面不要放置大功率的器件，以防止SD卡高温下失效。</p>
</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## UART电路设计要求<a name="ZH-CN_TOPIC_0000001821836349"></a>

<a name="table987mcpsimp"></a>
<table><thead align="left"><tr id="row994mcpsimp"><th class="cellrowborder" valign="top" width="7.000000000000001%" id="mcps1.1.5.1.1"><p id="p996mcpsimp"><a name="p996mcpsimp"></a><a name="p996mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.2"><p id="p998mcpsimp"><a name="p998mcpsimp"></a><a name="p998mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.3"><p id="p1000mcpsimp"><a name="p1000mcpsimp"></a><a name="p1000mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.1.5.1.4"><p id="p1002mcpsimp"><a name="p1002mcpsimp"></a><a name="p1002mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row1004mcpsimp"><td class="cellrowborder" valign="top" width="7.000000000000001%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.2 "><p id="p1007mcpsimp"><a name="p1007mcpsimp"></a><a name="p1007mcpsimp"></a>默认使用UART0进行调试，UART应用必须参考《Hi3516CV610 硬件设计用户指南（QFN）》“1.3.9 UART”小节。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>

## 特殊GPIO设计要求<a name="ZH-CN_TOPIC_0000001775196432"></a>

<a name="table1011mcpsimp"></a>
<table><thead align="left"><tr id="row1018mcpsimp"><th class="cellrowborder" valign="top" width="6.9306930693069315%" id="mcps1.1.5.1.1"><p id="p1020mcpsimp"><a name="p1020mcpsimp"></a><a name="p1020mcpsimp"></a>√</p>
</th>
<th class="cellrowborder" valign="top" width="31.93319331933193%" id="mcps1.1.5.1.2"><p id="p1022mcpsimp"><a name="p1022mcpsimp"></a><a name="p1022mcpsimp"></a>Items</p>
</th>
<th class="cellrowborder" valign="top" width="30.443044304430444%" id="mcps1.1.5.1.3"><p id="p1024mcpsimp"><a name="p1024mcpsimp"></a><a name="p1024mcpsimp"></a>客户确认（PASS/NO PASS）</p>
</th>
<th class="cellrowborder" valign="top" width="30.693069306930692%" id="mcps1.1.5.1.4"><p id="p1026mcpsimp"><a name="p1026mcpsimp"></a><a name="p1026mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row1028mcpsimp"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.93319331933193%" headers="mcps1.1.5.1.2 "><p id="p1031mcpsimp"><a name="p1031mcpsimp"></a><a name="p1031mcpsimp"></a>GPIO0_0管脚号6，用于按键升级功能，需要接按键并上拉到DVDD3318_FLASH。</p>
</td>
<td class="cellrowborder" valign="top" width="30.443044304430444%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row1034mcpsimp"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.93319331933193%" headers="mcps1.1.5.1.2 "><p id="p1037mcpsimp"><a name="p1037mcpsimp"></a><a name="p1037mcpsimp"></a>如果客户不使用UPDATE_MODE_N功能，客户只能用该管脚的GPIO输出功能，硬件设计必须保证该管脚有外部上拉电阻，阻值建议为4.7KΩ，同时该引脚必须使用串阻和电容进行防护设计。</p>
</td>
<td class="cellrowborder" valign="top" width="30.443044304430444%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row1040mcpsimp"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.93319331933193%" headers="mcps1.1.5.1.2 "><p id="p1043mcpsimp"><a name="p1043mcpsimp"></a><a name="p1043mcpsimp"></a>MIPI RX复用了GPIO功能，如果需要使用这部分GPIO：</p>
<a name="ul1044mcpsimp"></a><a name="ul1044mcpsimp"></a><ul id="ul1044mcpsimp"><li>速率不能超过10MHz，走线长度不超过10inch，最大负载为10pF。</li><li>这些GPIO驱动能力弱，不能用作电流源（如用于驱动LED）。</li></ul>
</td>
<td class="cellrowborder" valign="top" width="30.443044304430444%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row13261737135416"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.93319331933193%" headers="mcps1.1.5.1.2 "><p id="p3261153705418"><a name="p3261153705418"></a><a name="p3261153705418"></a>如果使用GPIO作为跨板连接，建议靠近连接器设计串阻进行ESD防护，阻值建议100Ω。</p>
</td>
<td class="cellrowborder" valign="top" width="30.443044304430444%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row1186191295619"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.93319331933193%" headers="mcps1.1.5.1.2 "><p id="p21861912185619"><a name="p21861912185619"></a><a name="p21861912185619"></a>SENSOR0_CLK复用了TEST_CLK,在uboot生效前，此脚会输出波形，如果使用GPIO，需要评估是否有影响。</p>
</td>
<td class="cellrowborder" valign="top" width="30.443044304430444%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row13366405211"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.93319331933193%" headers="mcps1.1.5.1.2 "><p id="p16337140529"><a name="p16337140529"></a><a name="p16337140529"></a>注意检视配置字及UPDATE_MODE_N与外设的上电状态，是否符合设计预期。</p>
</td>
<td class="cellrowborder" valign="top" width="30.443044304430444%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row8907103116274"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.93319331933193%" headers="mcps1.1.5.1.2 "><p id="p811173282619"><a name="p811173282619"></a><a name="p811173282619"></a>PCB设计时特别注意配置字上下拉电阻的共焊盘设计，避免出现桩线，造成信号质量问题。</p>
</td>
<td class="cellrowborder" valign="top" width="30.443044304430444%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row68782561025"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.93319331933193%" headers="mcps1.1.5.1.2 "><p id="p76687171532"><a name="p76687171532"></a><a name="p76687171532"></a>如果存在GPIO使能、控灯等应用场景，请参考《Hi3516CV610_PINOUT_CN (QFN)》“4.管脚默认状态”页签，进行上电电平状态检查，防止出现异常现象。</p>
</td>
<td class="cellrowborder" valign="top" width="30.443044304430444%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
<tr id="row16294750173520"><td class="cellrowborder" valign="top" width="6.9306930693069315%" headers="mcps1.1.5.1.1 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="31.93319331933193%" headers="mcps1.1.5.1.2 "><p id="p1274505163913"><a name="p1274505163913"></a><a name="p1274505163913"></a>数字接口包括GPIO需要测试调整驱动到合适的值，防止过冲过大，超过器件使用规格；调试方法请参考《Hi3516CV610/Hi3516CV608 各IP/IO涉硬参数 调试指南》</p>
</td>
<td class="cellrowborder" valign="top" width="30.443044304430444%" headers="mcps1.1.5.1.3 ">&nbsp;&nbsp;</td>
<td class="cellrowborder" valign="top" width="30.693069306930692%" headers="mcps1.1.5.1.4 ">&nbsp;&nbsp;</td>
</tr>
</tbody>
</table>


