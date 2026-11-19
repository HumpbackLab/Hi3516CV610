---
docs-build.title: MPP 媒体处理软件 V6.0 FAQ
---

# 前言<a name="ZH-CN_TOPIC_0000001338111670"></a>

**概述<a name="section102mcpsimp"></a>**

本文为使用MPP媒体处理软件开发的程序员而写，目的是为您在开发过程中遇到的问题提供解决办法和帮助。

>![](public_sys-resources/icon-note.gif) **说明：** 
>-   未有特殊说明，Hi3516DV500与Hi3519DV500内容完全一致。
>-   根据功能不同，将Hi3516CV610分为10B/00S/20S/00G/20G不同型号，差异部分请见《Hi3516CV610 超高清智慧视觉 SoC 产品简介》“型号配置差异”。
>-   Hi3516CV610不支持“VO”和“VDEC”的内容。
>-   Hi3511CV100不支持“VO”、“音频”、“FMU”、“卷绕”的内容。

**产品版本<a name="section105mcpsimp"></a>**

与本文档相对应的产品版本如下。

<a name="table108mcpsimp"></a>
<table><thead align="left"><tr id="row113mcpsimp"><th class="cellrowborder" valign="top" width="32%" id="mcps1.1.3.1.1"><p id="p115mcpsimp"><a name="p115mcpsimp"></a><a name="p115mcpsimp"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68%" id="mcps1.1.3.1.2"><p id="p117mcpsimp"><a name="p117mcpsimp"></a><a name="p117mcpsimp"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row119mcpsimp"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p121mcpsimp"><a name="p121mcpsimp"></a><a name="p121mcpsimp"></a>Hi3519D</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p123mcpsimp"><a name="p123mcpsimp"></a><a name="p123mcpsimp"></a>V500</p>
</td>
</tr>
<tr id="row12794191717270"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p7849122410221"><a name="p7849122410221"></a><a name="p7849122410221"></a>Hi3516D</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p7849924132212"><a name="p7849924132212"></a><a name="p7849924132212"></a>V500</p>
</td>
</tr>
<tr id="row111261026141810"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row16798151557"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p48454467315"><a name="p48454467315"></a><a name="p48454467315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p168451046113111"><a name="p168451046113111"></a><a name="p168451046113111"></a>V610</p>
</td>
</tr>
<tr id="row430414499188"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p8712145364314"><a name="p8712145364314"></a><a name="p8712145364314"></a>Hi3511C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p12712155317439"><a name="p12712155317439"></a><a name="p12712155317439"></a>V100</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section129mcpsimp"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师

**符号约定<a name="section135mcpsimp"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table138mcpsimp"></a>
<table><thead align="left"><tr id="row143mcpsimp"><th class="cellrowborder" valign="top" width="23%" id="mcps1.1.3.1.1"><p id="p145mcpsimp"><a name="p145mcpsimp"></a><a name="p145mcpsimp"></a>符号</p>
</th>
<th class="cellrowborder" valign="top" width="77%" id="mcps1.1.3.1.2"><p id="p147mcpsimp"><a name="p147mcpsimp"></a><a name="p147mcpsimp"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row149mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p151mcpsimp"><a name="p151mcpsimp"></a><a name="p151mcpsimp"></a><a name="image102"></a><a name="image102"></a><span><img id="image102" src="figures/zh-cn_image_0000001388792057.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="77%" headers="mcps1.1.3.1.2 "><p id="p153mcpsimp"><a name="p153mcpsimp"></a><a name="p153mcpsimp"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row154mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p156mcpsimp"><a name="p156mcpsimp"></a><a name="p156mcpsimp"></a><a name="image103"></a><a name="image103"></a><span><img id="image103" src="figures/zh-cn_image_0000001338271678.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="77%" headers="mcps1.1.3.1.2 "><p id="p158mcpsimp"><a name="p158mcpsimp"></a><a name="p158mcpsimp"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row159mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p161mcpsimp"><a name="p161mcpsimp"></a><a name="p161mcpsimp"></a><a name="image104"></a><a name="image104"></a><span><img id="image104" src="figures/zh-cn_image_0000001388631581.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="77%" headers="mcps1.1.3.1.2 "><p id="p163mcpsimp"><a name="p163mcpsimp"></a><a name="p163mcpsimp"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row164mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p166mcpsimp"><a name="p166mcpsimp"></a><a name="p166mcpsimp"></a><a name="image105"></a><a name="image105"></a><span><img id="image105" src="figures/zh-cn_image_0000001338431650.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="77%" headers="mcps1.1.3.1.2 "><p id="p168mcpsimp"><a name="p168mcpsimp"></a><a name="p168mcpsimp"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p169mcpsimp"><a name="p169mcpsimp"></a><a name="p169mcpsimp"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row170mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p172mcpsimp"><a name="p172mcpsimp"></a><a name="p172mcpsimp"></a><a name="image106"></a><a name="image106"></a><span><img id="image106" src="figures/zh-cn_image_0000001338111766.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="77%" headers="mcps1.1.3.1.2 "><p id="p174mcpsimp"><a name="p174mcpsimp"></a><a name="p174mcpsimp"></a>对正文中重点信息的补充说明。</p>
<p id="p175mcpsimp"><a name="p175mcpsimp"></a><a name="p175mcpsimp"></a>“说明”不是安全警示信息，不涉及人身、设备及环境伤害信息。</p>
</td>
</tr>
</tbody>
</table>

**寄存器访问类型约定<a name="section176mcpsimp"></a>**

<a name="table178mcpsimp"></a>
<table><thead align="left"><tr id="row185mcpsimp"><th class="cellrowborder" valign="top" width="13%" id="mcps1.1.5.1.1"><p id="p187mcpsimp"><a name="p187mcpsimp"></a><a name="p187mcpsimp"></a>类型</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.1.5.1.2"><p id="p189mcpsimp"><a name="p189mcpsimp"></a><a name="p189mcpsimp"></a>说明</p>
</th>
<th class="cellrowborder" valign="top" width="12%" id="mcps1.1.5.1.3"><p id="p191mcpsimp"><a name="p191mcpsimp"></a><a name="p191mcpsimp"></a>类型</p>
</th>
<th class="cellrowborder" valign="top" width="43%" id="mcps1.1.5.1.4"><p id="p193mcpsimp"><a name="p193mcpsimp"></a><a name="p193mcpsimp"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row195mcpsimp"><td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.1 "><p id="p197mcpsimp"><a name="p197mcpsimp"></a><a name="p197mcpsimp"></a>RO</p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.5.1.2 "><p id="p199mcpsimp"><a name="p199mcpsimp"></a><a name="p199mcpsimp"></a>只读，不可写。</p>
</td>
<td class="cellrowborder" valign="top" width="12%" headers="mcps1.1.5.1.3 "><p id="p201mcpsimp"><a name="p201mcpsimp"></a><a name="p201mcpsimp"></a>RW</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.4 "><p id="p203mcpsimp"><a name="p203mcpsimp"></a><a name="p203mcpsimp"></a>可读可写。</p>
</td>
</tr>
<tr id="row204mcpsimp"><td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.1 "><p id="p206mcpsimp"><a name="p206mcpsimp"></a><a name="p206mcpsimp"></a>RC</p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.5.1.2 "><p id="p208mcpsimp"><a name="p208mcpsimp"></a><a name="p208mcpsimp"></a>读清零。</p>
</td>
<td class="cellrowborder" valign="top" width="12%" headers="mcps1.1.5.1.3 "><p id="p210mcpsimp"><a name="p210mcpsimp"></a><a name="p210mcpsimp"></a>WC</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.4 "><p id="p212mcpsimp"><a name="p212mcpsimp"></a><a name="p212mcpsimp"></a>可读，写1清零，写0保持不变。</p>
</td>
</tr>
</tbody>
</table>

**寄存器复位值约定<a name="section213mcpsimp"></a>**

在寄存器定义表格中：

-   如果某一个比特的复位值“Reset”（即“Reset”行）为“？”，表示复位值不确定。
-   如果某一个或者多个比特的复位值“Reset”为“？”，则整个寄存器的复位值“Total Reset Value”为“-”，表示复位值不确定。

**数值单位约定<a name="section219mcpsimp"></a>**

数据容量、频率、数据速率等的表达方式说明如下。

<a name="table222mcpsimp"></a>
<table><thead align="left"><tr id="row228mcpsimp"><th class="cellrowborder" valign="top" width="39.39393939393939%" id="mcps1.1.4.1.1"><p id="p230mcpsimp"><a name="p230mcpsimp"></a><a name="p230mcpsimp"></a>类别</p>
</th>
<th class="cellrowborder" valign="top" width="20.202020202020204%" id="mcps1.1.4.1.2"><p id="p232mcpsimp"><a name="p232mcpsimp"></a><a name="p232mcpsimp"></a>符号</p>
</th>
<th class="cellrowborder" valign="top" width="40.40404040404041%" id="mcps1.1.4.1.3"><p id="p234mcpsimp"><a name="p234mcpsimp"></a><a name="p234mcpsimp"></a>对应的数值</p>
</th>
</tr>
</thead>
<tbody><tr id="row236mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="39.39393939393939%" headers="mcps1.1.4.1.1 "><p id="p238mcpsimp"><a name="p238mcpsimp"></a><a name="p238mcpsimp"></a>数据容量（如RAM容量）</p>
</td>
<td class="cellrowborder" valign="top" width="20.202020202020204%" headers="mcps1.1.4.1.2 "><p id="p240mcpsimp"><a name="p240mcpsimp"></a><a name="p240mcpsimp"></a>1K</p>
</td>
<td class="cellrowborder" valign="top" width="40.40404040404041%" headers="mcps1.1.4.1.3 "><p id="p242mcpsimp"><a name="p242mcpsimp"></a><a name="p242mcpsimp"></a>1024</p>
</td>
</tr>
<tr id="row243mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p245mcpsimp"><a name="p245mcpsimp"></a><a name="p245mcpsimp"></a>1M</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p247mcpsimp"><a name="p247mcpsimp"></a><a name="p247mcpsimp"></a>1,048,576</p>
</td>
</tr>
<tr id="row248mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p250mcpsimp"><a name="p250mcpsimp"></a><a name="p250mcpsimp"></a>1G</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p252mcpsimp"><a name="p252mcpsimp"></a><a name="p252mcpsimp"></a>1,073,741,824</p>
</td>
</tr>
<tr id="row253mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="39.39393939393939%" headers="mcps1.1.4.1.1 "><p id="p255mcpsimp"><a name="p255mcpsimp"></a><a name="p255mcpsimp"></a>频率、数据速率等</p>
</td>
<td class="cellrowborder" valign="top" width="20.202020202020204%" headers="mcps1.1.4.1.2 "><p id="p257mcpsimp"><a name="p257mcpsimp"></a><a name="p257mcpsimp"></a>1k</p>
</td>
<td class="cellrowborder" valign="top" width="40.40404040404041%" headers="mcps1.1.4.1.3 "><p id="p259mcpsimp"><a name="p259mcpsimp"></a><a name="p259mcpsimp"></a>1000</p>
</td>
</tr>
<tr id="row260mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p262mcpsimp"><a name="p262mcpsimp"></a><a name="p262mcpsimp"></a>1M</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p264mcpsimp"><a name="p264mcpsimp"></a><a name="p264mcpsimp"></a>1,000,000</p>
</td>
</tr>
<tr id="row265mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p267mcpsimp"><a name="p267mcpsimp"></a><a name="p267mcpsimp"></a>1G</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p269mcpsimp"><a name="p269mcpsimp"></a><a name="p269mcpsimp"></a>1,000,000,000</p>
</td>
</tr>
</tbody>
</table>

地址、数据的表达方式说明如下。

<a name="table271mcpsimp"></a>
<table><thead align="left"><tr id="row277mcpsimp"><th class="cellrowborder" valign="top" width="16%" id="mcps1.1.4.1.1"><p id="p279mcpsimp"><a name="p279mcpsimp"></a><a name="p279mcpsimp"></a>符号</p>
</th>
<th class="cellrowborder" valign="top" width="30%" id="mcps1.1.4.1.2"><p id="p281mcpsimp"><a name="p281mcpsimp"></a><a name="p281mcpsimp"></a>举例</p>
</th>
<th class="cellrowborder" valign="top" width="54%" id="mcps1.1.4.1.3"><p id="p283mcpsimp"><a name="p283mcpsimp"></a><a name="p283mcpsimp"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row285mcpsimp"><td class="cellrowborder" valign="top" width="16%" headers="mcps1.1.4.1.1 "><p id="p287mcpsimp"><a name="p287mcpsimp"></a><a name="p287mcpsimp"></a>0x</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.4.1.2 "><p id="p289mcpsimp"><a name="p289mcpsimp"></a><a name="p289mcpsimp"></a>0xFE04、0x18</p>
</td>
<td class="cellrowborder" valign="top" width="54%" headers="mcps1.1.4.1.3 "><p id="p291mcpsimp"><a name="p291mcpsimp"></a><a name="p291mcpsimp"></a>用16进制表示的数据值、地址值。</p>
</td>
</tr>
<tr id="row292mcpsimp"><td class="cellrowborder" valign="top" width="16%" headers="mcps1.1.4.1.1 "><p id="p294mcpsimp"><a name="p294mcpsimp"></a><a name="p294mcpsimp"></a>0b</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.4.1.2 "><p id="p296mcpsimp"><a name="p296mcpsimp"></a><a name="p296mcpsimp"></a>0b000、0b00 00000000</p>
</td>
<td class="cellrowborder" valign="top" width="54%" headers="mcps1.1.4.1.3 "><p id="p298mcpsimp"><a name="p298mcpsimp"></a><a name="p298mcpsimp"></a>表示2进制的数据值以及2进制序列（寄存器描述中除外）。</p>
</td>
</tr>
<tr id="row299mcpsimp"><td class="cellrowborder" valign="top" width="16%" headers="mcps1.1.4.1.1 "><p id="p301mcpsimp"><a name="p301mcpsimp"></a><a name="p301mcpsimp"></a>X</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.4.1.2 "><p id="p303mcpsimp"><a name="p303mcpsimp"></a><a name="p303mcpsimp"></a>00X、1XX</p>
</td>
<td class="cellrowborder" valign="top" width="54%" headers="mcps1.1.4.1.3 "><p id="p305mcpsimp"><a name="p305mcpsimp"></a><a name="p305mcpsimp"></a>在数据的表达方式中，X表示0或1。</p>
<p id="p306mcpsimp"><a name="p306mcpsimp"></a><a name="p306mcpsimp"></a>例如：00X表示000或001；</p>
<p id="p307mcpsimp"><a name="p307mcpsimp"></a><a name="p307mcpsimp"></a>1XX表示100、101、110或111。</p>
</td>
</tr>
</tbody>
</table>

**其他约定<a name="section308mcpsimp"></a>**

本文档中所用的频率均遵守SDH规范。简称和对应的标称频率如下。

<a name="table311mcpsimp"></a>
<table><thead align="left"><tr id="row316mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p318mcpsimp"><a name="p318mcpsimp"></a><a name="p318mcpsimp"></a>频率简称</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p320mcpsimp"><a name="p320mcpsimp"></a><a name="p320mcpsimp"></a>对应的标称频率</p>
</th>
</tr>
</thead>
<tbody><tr id="row322mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p324mcpsimp"><a name="p324mcpsimp"></a><a name="p324mcpsimp"></a>19M</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p326mcpsimp"><a name="p326mcpsimp"></a><a name="p326mcpsimp"></a>19.44MHz</p>
</td>
</tr>
<tr id="row327mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p329mcpsimp"><a name="p329mcpsimp"></a><a name="p329mcpsimp"></a>38M</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p331mcpsimp"><a name="p331mcpsimp"></a><a name="p331mcpsimp"></a>38.88MHz</p>
</td>
</tr>
<tr id="row332mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p334mcpsimp"><a name="p334mcpsimp"></a><a name="p334mcpsimp"></a>77M</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p336mcpsimp"><a name="p336mcpsimp"></a><a name="p336mcpsimp"></a>77.76MHz</p>
</td>
</tr>
<tr id="row337mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p339mcpsimp"><a name="p339mcpsimp"></a><a name="p339mcpsimp"></a>622M</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p341mcpsimp"><a name="p341mcpsimp"></a><a name="p341mcpsimp"></a>622.08MHz</p>
</td>
</tr>
</tbody>
</table>

**修订记录<a name="section342mcpsimp"></a>**

修订记录累积了每次文档更新的说明。最新版本的文档包含以前所有文档版本的更新内容。

<a name="table345mcpsimp"></a>
<table><thead align="left"><tr id="row351mcpsimp"><th class="cellrowborder" valign="top" width="10.620000000000001%" id="mcps1.1.4.1.1"><p id="p19318191518166"><a name="p19318191518166"></a><a name="p19318191518166"></a>版本</p>
</th>
<th class="cellrowborder" valign="top" width="11.33%" id="mcps1.1.4.1.2"><p id="p353mcpsimp"><a name="p353mcpsimp"></a><a name="p353mcpsimp"></a>修订日期</p>
</th>
<th class="cellrowborder" valign="top" width="78.05%" id="mcps1.1.4.1.3"><p id="p357mcpsimp"><a name="p357mcpsimp"></a><a name="p357mcpsimp"></a>修订说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row589815491172"><td class="cellrowborder" valign="top" width="10.620000000000001%" headers="mcps1.1.4.1.1 "><p id="p19993312818"><a name="p19993312818"></a><a name="p19993312818"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="11.33%" headers="mcps1.1.4.1.2 "><p id="p1089818496718"><a name="p1089818496718"></a><a name="p1089818496718"></a><span id="ph1930716506920"><a name="ph1930716506920"></a><a name="ph1930716506920"></a>2026-06-30</span></p>
</td>
<td class="cellrowborder" valign="top" width="78.05%" headers="mcps1.1.4.1.3 "><p id="p13481072082"><a name="p13481072082"></a><a name="p13481072082"></a>第1次临时版本发布</p>
</td>
</tr>
</tbody>
</table>

# 系统控制<a name="ZH-CN_TOPIC_0000001388511549"></a>

-   **[日志信息](#ZH-CN_TOPIC_0000001338111674)**  

-   **[内存使用](#ZH-CN_TOPIC_0000001337952066)**  

-   **[性能相关](#ZH-CN_TOPIC_0000001388791993)**  

-   **[管脚复用、时钟门控、系统控制在哪里配置？](#ZH-CN_TOPIC_0000001338431582)**  

-   **[修改内核选项后重编ko流程](#ZH-CN_TOPIC_0000001388711649)**  

-   **[Quick schedule注意事项](#ZH-CN_TOPIC_0000001337952058)**  

## 日志信息<a name="ZH-CN_TOPIC_0000001338111674"></a>

-   **[如何查看MPP的日志信息](#ZH-CN_TOPIC_0000001338271586)**  

### 如何查看MPP的日志信息<a name="ZH-CN_TOPIC_0000001338271586"></a>

【现象】

需要查看日志和调整log日志的等级。

【分析】

Log日志记录SDK运行时错误的原因、大致位置以及一些系统运行状态等信息。因此可通过查看log日志，辅助错误定位。

目前日志分为7个等级，默认设置为等级3。等级设置的越高，表示记录到日志中的信息量就越多，当等级为7时，系统的整个运行状态实时的被记录到日志中，此时的信息量非常庞大，会大大降低系统的整体性能。因此，通常情况下，推荐设置为等级3，因为此时只有发生错误的情况下，才会将信息记录到日志中，辅助定位绝大多数的错误。

【解决】

获取日志记录或修改日志等级时用到的命令如下：

-   查看各模块的日志等级，可以使用命令**cat /proc/umap/logmpp**，此命令会列出所有模块日志等级。
-   修改某个模块的日志等级，可使用命令**echo“venc=4”\> /proc/umap/logmpp**，其中venc是模块名，与cat命令列出的模块名一致即可。
-   修改所有模块的日志等级，可以使用命令**echo “all=4” \> /proc/umap/logmpp**。
-   获取日志记录，可以使用命令**cat /dev/logmpp**，此命令将打印出所有的日志信息；如果日志已读空，命令会阻塞并等待新的日志信息，可以使用Ctrl+C退出。如果不想阻塞等待日志信息，可以使用命令echo wait=0 \> /proc/umap/logmpp取消阻塞等待。也可以使用open、read等系统调用来操作/dev/logmpp这个设备节点。

## 内存使用<a name="ZH-CN_TOPIC_0000001337952066"></a>

-   **[OS保留内存和线程栈大小调整](#ZH-CN_TOPIC_0000001388791961)**  

-   **[如何根据具体产品调整媒体业务所占内存](#ZH-CN_TOPIC_0000001388511553)**  

-   **[MMZ信息](#ZH-CN_TOPIC_0000001338431562)**  

### OS保留内存和线程栈大小调整<a name="ZH-CN_TOPIC_0000001388791961"></a>

【现象】Linux系统跑业务程序出现oom-killer。

【分析】可能的原因有

-   OS内存不足
-   系统保留内存太小

【解决】

-   增大OS内存
-   增大系统保留内存，可以在/etc/profile中加入以下命令将系统保留内存设置为4M（大小可调整）

    echo 2 \>/proc/sys/kernel/randomize\_va\_space

    echo 4096 \>/proc/sys/vm/min\_free\_kbytes

【现象】

系统跑业务程序出现创建线程失败打印pthread\_create: Resource temporarily unavailable的错误信息。

【分析】可能的原因有

-   OS内存不足
-   线程栈空间太大

【解决】

-   增大OS内存
-   调整线程最大栈空间大小，调整方式有2种：
    -   Linux系统可以使用ulimit -s命令修改线程栈大小，例如将线程栈大小设置成1M：ulimit -s 1024，可以在/etc/profile中加入此命令则可以开机就设置栈空间大小。
    -   使用pthread\_attr\_setstacksize在程序中改变线程栈大小。

### 如何根据具体产品调整媒体业务所占内存<a name="ZH-CN_TOPIC_0000001388511553"></a>

【现象】

媒体业务需要占用一定的内存（主要占用MMZ内存）以支持业务正常运转，MPP平台按典型业务形态分配内存。用户产品内存使用紧张时，可根据实际情况尝试采用相关的策略调整内存分配大小。

【分析】

针对内存使用紧张的产品，交付包中的SDK软件提供了一些方法对内存的分配做调整。这里只简单描述精简内存措施，具体措施的使用方法请参考相关文档。

【解决】

1.  确认OS及MMZ内存分配情况。
2.  根据实际使用情况调整SDK相关业务内存占用。
    -   产品应保证所有分辨率图像的大小应成整数倍的关系，如1080P为1920x1080，960H为960x480，而不应出现960H为960x756的类似情况；同时，也不应出现VI采集1920x1088大小的图像，而VENC编码为1920x1080的情况。
    -   每个模块的buffer配置最小值。

        参考文档：《MPP 媒体处理软件 V6.0 开发参考》。

    -   公共VB刚好分配足够。

        相关接口：ss\_mpi\_vb\_set\_cfg。

        参考文档：《MPP 媒体处理软件 V6.0 开发参考》“系统控制”章节。

        **特别提醒各个模块输出数据使用的VB大小计算较为复杂，具体计算公式参考代码ot\_buffer.h。**

        如何确认刚好：VB的proc信息里“pool\_type = common, owner = common”的为公共VB池，要使公共VB池的min\_free =0且logmpp里没有任何模块打印获取不到VB。

    -   使用紧凑型段压缩

        开启紧凑型段压缩，能够节省内存和带宽。如VI、VPSS通道可以使用紧凑型段压缩写出。

    -   各模块DDR小型化措施。

        参考文档：《性能╱带宽╱延时╱内存调优指南》。

### MMZ信息<a name="ZH-CN_TOPIC_0000001338431562"></a>

客户可以通过cat /proc/umap/media-mem命令查看当前系统MMZ信息和使用情况：

```
---ZONE: PHYS(0x64100000, 0xBFFFFFFF), GFP=0, nBYTES=1506304KB,  NAME="anonymous"
```

表示MMZ区域0，命名为anonymous，MMZ区间为\(0x64100000, 0xBFFFFFFF\)，大小为1506304KB。如果MMZ被分为多个区间会存在多个ZONE。

```
---MMZ_USE_INFO: total size=1512448KB(1477MB),used=86564KB(84MB + 548KB),remain=1425884KB(1392MB + 476KB),zone_number=2,block_number=16
```

表示整个MMZ统计信息，包括MMZ总大小、已使用大小、剩余大小、ZONE的个数等。

详见参考文档：《MPP 媒体处理软件 V6.0 开发参考》“Proc调试信息”章节。

## 性能相关<a name="ZH-CN_TOPIC_0000001388791993"></a>

-   **[CPU性能Top统计波动大问题](#ZH-CN_TOPIC_0000001338431578)**  

### CPU性能Top统计波动大问题<a name="ZH-CN_TOPIC_0000001338431578"></a>

【现象】使用top进行CPU占用率统计不够准确，可能出现波动，特别是在小业务场景，top统计的CPU占用率波动会很大。

【分析】Linux内核默认HZ值为100，这意味着每秒有100次时钟中断，每次中断的时间间隔为1/100秒（即10毫秒）。这导致调度和统计时间粒度较粗，从而影响统计精度。

【解决】如果期望获得更准确的CPU占用率统计值，可以考虑将内核的HZ值调整至更高（例如1000），以提高统计的时间分辨率。但需要注意的是，增加HZ值可能对系统性能产生额外的影响，因此在实施此更改前应进行充分的测试和评估。

## 管脚复用、时钟门控、系统控制在哪里配置？<a name="ZH-CN_TOPIC_0000001338431582"></a>

在单Linux multi-core方案中，管脚复用（pinmux），管脚驱动能力、时钟门控（clk）和系统控制（sysctl）的配置，集中在interdrv/sysconfig中进行配置，其中pin\_mux.c配置管脚复用，clk\_cfg.c配置时钟门控，sys\_ctrl.c配置系统控制，用户可以根据自身产品需要进行修改，编译成sys\_config.ko，加载ko后配置生效。

## 修改内核选项后重编ko流程<a name="ZH-CN_TOPIC_0000001388711649"></a>

【现象】

客户有修改内核选项的需求，重编内核后驱动ko需要重新编译。

【解决方案】

-   修改内核选项和重编内核，参照发布包中bsp目录下readme\_cn.txt/readme\_en.txt文件。
-   内核选项更改后，所有业务驱动需要重新编译链接。

    进入发布包source/out/obj目录，执行命令make clean; make。

【注意事项】

-   生成驱动ko会自动拷贝至source/out/ko目录，旧的驱动ko会被覆盖。
-   默认指定的内核源码路径为发布包中bsp/linux/linux-5.x.y路径\(x为内核版本\)，如需指定内核路径，使用如下命令编译业务驱动: make clean; make KERNEL\_ROOT=<内核源码路径\>。

## Quick schedule注意事项<a name="ZH-CN_TOPIC_0000001337952058"></a>

Quick schedule为一个VDEC-VPSS-VO整体优化方案，需要端到端的协同才能达到整体省内存的最佳效果，具体操作方式如下（Hi3519DV500/Hi3516CV610/Hi3511CV100不支持）：

-   通过接口ss\_mpi\_vb\_set\_mod\_pool\_cfg和ss\_mpi\_vb\_init\_mod\_common\_pool创建VDEC VB（支持模块VB和用户VB，建议使用模块VB）。
-   通过sys接口ss\_mpi\_sys\_set\_schedule\_mode设置系统调度模式为OT\_SCHEDULE\_QUICK快速调度模式；
-   通过接口ss\_mpi\_vdec\_set\_mod\_param设置vb\_src为OT\_VB\_SRC\_MOD（建议使用模块VB）。
-   设置VDEC的mark模式为快速mark模式。通过接口ss\_mpi\_vdec\_set\_chn\_param进行配置quick\_mark\_mode为OT\_QUICK\_MARK\_ADAPT或者OT\_QUICK\_MARK\_FORCE。
-   设置VDEC显示帧个数为0。通过接口ss\_mpi\_vdec\_set\_chn\_param进行配置display\_frame\_num为0。
-   通过VPSS接口ss\_mpi\_vpss\_enable\_quick\_send开启通道快速发送模式，同时建议不使能backup帧，通道模式设置为auto模式。
-   通过接口ss\_mpi\_vo\_set\_less\_buf\_attr设置VO省BUF开关使能enable为TD\_TRUE，根据不同的客户场景设置省BUF的vtth值, 具体见如下[VO](#ZH-CN_TOPIC_0000001338431622)详细描述。
-   通过接口ss\_mpi\_vo\_set\_video\_layer\_attr设置display\_buf\_len为2个buf，partition\_mode为OT\_VO\_PARTITION\_MODE\_MULTI模式，推荐使用MULTI模式。

-   **[VDEC](#ZH-CN_TOPIC_0000001338271566)**  

-   **[VPSS](#ZH-CN_TOPIC_0000001338271630)**  

-   **[VO](#ZH-CN_TOPIC_0000001338431622)**  

### VDEC<a name="ZH-CN_TOPIC_0000001338271566"></a>

-   VDEC的快速调度功能仅在VDEC-VO和VDEC-VPSS-VO的绑定关系下才会生效。
-   开启快速调度功能后，绑定后级与非绑定后级通道混用时建议使用user vb模式，并且非绑定后级的通道需绑定到与绑定后级的通道不同的pool上，否则部分通道可能获取不到VB，从而导致不能解码的现象。

    正确示例：假设当前共有6个解码通道，通道0\~3为VDEC-VPSS-VO，通道4\~5不绑定后级模块，可将通道0\~3 attach到pool 0上，通道4\~5 attach到pool 1上，pool 0按照省内存模式分配VB，pool 1按照正常模式分配VB。

-   快速释放参考帧模式默认为自适应模式（OT\_QUICK\_MARK\_ADAPT）。
-   快速释放参考帧模式设置为强制模式（OT\_QUICK\_MARK\_FORCE），能支持normalP和SmartP模式未设置跳帧参考的码流快速释放帧存，以达到节省VB的目的，但是如果编码器设置了跳帧参考或者参考帧个数大于2个，有解码兼容性风险，导致出现解码花屏。
-   开启复合解码功能解码增强层时，快速释放参考帧功能不生效，达不到省内存的效果。
-   开启快速调度功能后，不支持显示序输出、IPB解码模式和私有VB模式。
-   开启快速调度功能后，单个VDEC通道一绑多且后级绑定关系存在多个VO通道时，播放控制失效。
-   开启快速调度功能后，在播放控制场景下，如果需要和后级模块进行动态绑定和解绑，为了避免卡顿现象，建议在解绑之后绑定之前调用VPSS接口ss\_mpi\_vpss\_reset\_grp复位VPSS Group和调用VO接口ss\_mpi\_vo\_clear\_chn\_buf重置pts。
-   开启快速调度功能后，在播放控制场景下，如果需要解码存在跳帧参考的码流，为了避免卡顿现象，建议设置解码通道的显示帧个数为1。

### VPSS<a name="ZH-CN_TOPIC_0000001338271630"></a>

-   开启快速调度功能后，VPSS会优先处理绑定VO的Group，绑定非VO的Group实时性会受到影响。
-   开启快速调度功能后，在场景功能正常的情况下，VPSS的proc信息中old undo统计次数可能会增加，有多个Group时，每个Group的old undo统计次数可能不均匀，是正常现象。
-   VPSS快速发送模式的接口不支持动态设置，在通道未使能时才可以进行设置。
-   在使用VPSS快速发送模式时，不建议执行获取通道亮度和功能，否则获取的亮度和可能不准确。
-   开启快速调度功能后，多个VPSS通道绑定VO时，仅序号最小的通道（已使能）支持播放控制；单个VPSS通道绑定多个VO通道时，播放控制失效。

### VO<a name="ZH-CN_TOPIC_0000001338431622"></a>

-   VO省buf的vtth值vtth2的取值范围是\[2,vtth1\],其中最大值vtth1为ss\_mpi\_vo\_set\_vtth设置的vtth值。
-   在快速调度场景时，如果vtth2接近最小值2，可以保证VO无裂屏风险，但是可能会导致帧率不够或丢帧；如果vtth2接近最大值vtth1，快速调度可保证帧率足够，但是存在裂屏风险。
-   当通道数目较少，图像分辨率较大时，建议vtth2配置等于最大值vtth1-1；当通道数目较多，图像分辨率较小时，建议vtth2配置接近最小值2，保证无裂屏风险。

-   其他解决方案根据自己性能和场景选择合适的vtth2的配置。
-   在省BUF快速调度场景时，推荐使用MULIT模式，不建议使用SINGLE模式，SINGLE模式通路会比MULTI模式整个通路多占用VB，此外多画面拼接时会调用VGS模块拼接占有VB时间较长，整通路VB缓存导致SINGLE模式的播放控制和画面切换等场景VB不足导致失败。
-   在省BUF快速调度场景时，推荐使用hide/show的方式进行画面切换，不建议使用disable/enable的方式进行画面切换，如果客户使用disable/enable的方式，建议销毁前端已经去使能的通道保证VB足够，保证画面切换可正常切换成功。
-   在省BUF快速调度场景，VDEC配置预览，VPSS配置AUTO时，如果前端VDEC/VPSS性能已接近性能瓶颈，VO 2buf无法完全保证不丢帧，推荐配置成3buf。

# VI<a name="ZH-CN_TOPIC_0000001337952062"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>本章节适用于Hi3519DV500/Hi3516DV500/Hi3516CV610/Hi3516CV608。

-   **[热成像探测器对接](#ZH-CN_TOPIC_0000001338431590)**  

-   **[VI YUV时序配置](#ZH-CN_TOPIC_0000001338111698)**  

-   **[VI DC时序配置](#ZH-CN_TOPIC_0000001583013074)**  

-   **[VI RAW时序配置](#ZH-CN_TOPIC_0000001930131486)**  

-   **[mipi\_switch多目接入](#ZH-CN_TOPIC_0000002010620081)**  

## 热成像探测器对接<a name="ZH-CN_TOPIC_0000001338431590"></a>

请参考《thermo开发参考》"热成像探测器对接VI接口配置具体说明”章节。

>![](public_sys-resources/icon-note.gif) **说明：** 
>仅Hi3519DV500/Hi3516DV500支持热成像对接。

## VI YUV时序配置<a name="ZH-CN_TOPIC_0000001338111698"></a>

VI进YUV的场景配置需要注意的地方比较多，首先要配置管脚复用，时钟选择（通过load脚本的-sensor参数传递，细节请参见\(sysconfig.c）然后对MIPI、VI设备和VI PIPE做配置，差异点如下。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>-   VI进YUV且Bypass ISP的场景下\(pipe属性中的bIspBypass配置为TD\_TRUE\)，强烈建议不调用ISP业务，避免内存等资源的浪费。
>-   各接口的load脚本的参数，请参考各芯片的load脚本。
>-   接线时序不同会导致dev component\_mask配置不同，具体请参考《MPP 媒体处理软件 V6.0 开发参考》“视频输入”章节的掩码配置介绍。

-   **[BT.1120](#ZH-CN_TOPIC_0000001388711617)**  

-   **[BT.656](#ZH-CN_TOPIC_0000001388711613)**  

-   **[MIPI\_YUV](#ZH-CN_TOPIC_0000001388792001)**  

-   **[LVDS接YUV422](#ZH-CN_TOPIC_0000001388631497)**  

### BT.1120<a name="ZH-CN_TOPIC_0000001388711617"></a>

-   **[SYS\_CONFIG配置](#ZH-CN_TOPIC_0000001338111726)**  

-   **[MIPI配置](#ZH-CN_TOPIC_0000001338111694)**  

-   **[VI DEV配置](#ZH-CN_TOPIC_0000001388511573)**  

-   **[VI PIPE配置](#ZH-CN_TOPIC_0000001388711625)**  

#### SYS\_CONFIG配置<a name="ZH-CN_TOPIC_0000001338111726"></a>

-   使用ko目录下的load3519dv500/load3516cv610配置，sensor参数为BT.1120，通过指定该参数配置BT.1120的管脚复用：vi\_bt1120\_mode\_mux\(void\)，CMOS时钟：cmos\_clock\_config\(int index\) 等配置。
-   AD芯片默认使用sensor2时钟，若有其他使用场景可自行修改SYSCONFIG文件。
-   使用dev1 需传入-sensor1参数，使用dev3 需传入-sensor3参数。Hi3516CV610只有dev1支持BT时序。

    ```
    ./load3519dv500 -sensor1 bt1120 –sensor3 bt1120
    ./load3516cv610 -sensor1 bt1120
    ```

#### MIPI配置<a name="ZH-CN_TOPIC_0000001338111694"></a>

BT.1120时序不需要配置MIPI\_RX，建议不调用MIPI\_RX模块。

#### VI DEV配置<a name="ZH-CN_TOPIC_0000001388511573"></a>

-   接口模式：OT\_VI\_INTF\_MODE\_BT1120
-   Mask设置：component\_mask\[0\] = 0x00FF0000，component\_mask\[1\] = 0xFF000000
-   扫描格式：只支持逐行OT\_VI\_SCAN\_PROGRESSIVE
-   UV顺序：UV顺序根据实际输入时序确定是OT\_VI\_DATA\_SEQ\_VUVU还是OT\_VI\_DATA\_SEQ\_UVUV
-   数据类型：BT.1120进YUV数据，因此是OT\_VI\_DATA\_TYPE\_YUV
-   Hi3516CV610仅支持DEV1和BT.1120时序
-   配置BT.1120时需使用VI DEV1/DEV3,  Hi3516DV500 时仅支持DEV1。其管脚复用的配置在sysconfig文件已配置封装好，可通过对应load脚本指令进行对应的选择，详情请查看ko目录下的load脚本。

    ```
    ot_vi_dev_attr vi_bt1120_dev_attr = {
        .intf_mode = OT_VI_INTF_MODE_BT1120,
        .work_mode = OT_VI_WORK_MODE_MULTIPLEX_1,
        .component_mask = {0x00FF0000, 0xFF000000},
        .scan_mode = OT_VI_SCAN_PROGRESSIVE,
        .ad_chn_id = {-1, -1, -1, -1},
        .data_seq = OT_VI_DATA_SEQ_UVUV,
        .sync_cfg = {
            .vsync           = OT_VI_VSYNC_PULSE,
            .vsync_neg       = OT_VI_VSYNC_NEG_LOW,
            .hsync           = OT_VI_HSYNC_VALID_SIG,
            .hsync_neg       = OT_VI_HSYNC_NEG_HIGH,
            .vsync_valid     = OT_VI_VSYNC_VALID_SIG,
            .vsync_valid_neg = OT_VI_VSYNC_VALID_NEG_HIGH,
            .timing_blank    = {
                /* hsync_hfb    hsync_act    hsync_hhb */
                   0,           0,        0,
                /* vsync0_vhb   vsync0_act   vsync0_hhb */
                   0,           0,         0,
                /* vsync1_vhb   vsync1_act   vsync1_hhb */
                   0,           0,           0
            }
        },
        .data_type = OT_VI_DATA_TYPE_YUV,
        .data_reverse = TD_FALSE,
        .in_size = {1920, 1080},
        .data_rate = OT_DATA_RATE_X1,
    };
    ```

#### VI PIPE配置<a name="ZH-CN_TOPIC_0000001388711625"></a>

-   PIPE的isp\_bypass设置为TD\_TRUE。
-   PIPE的像素格式设置为OT\_PIXEL\_FORMAT\_YVU\_SEMIPLANAR\_422。

    ```
    ot_vi_pipe_attr vi_bt1120_pipe_attr = {
        .pipe_bypass_mode = OT_VI_PIPE_BYPASS_NONE,
        .isp_bypass       = TD_TRUE,
        .size             = {1920, 1080},
        .pixel_format     = OT_PIXEL_FORMAT_YVU_SEMIPLANAR_422,
        .compress_mode  = OT_COMPRESS_MODE_NONE,
        .frame_rate_ctrl   = {-1, -1},
    };
    ```

### BT.656<a name="ZH-CN_TOPIC_0000001388711613"></a>

-   **[SYS\_CONFIG配置](#ZH-CN_TOPIC_0000001388711653)**  

-   **[MIPI配置](#ZH-CN_TOPIC_0000001338271634)**  

-   **[VI DEV配置](#ZH-CN_TOPIC_0000001338431602)**  

-   **[VI PIPE配置](#ZH-CN_TOPIC_0000001388791945)**  

-   **[BT656复合配置](#ZH-CN_TOPIC_0000001590054089)**  

#### SYS\_CONFIG配置<a name="ZH-CN_TOPIC_0000001388711653"></a>

-   使用ko目录下的load3519dv500/load3516cv610配置，sensor参数为BT.656，通过指定该参数配置BT.656的管脚复用：vi\_bt656\_mode\_mux\(void\)，CMOS时钟：cmos\_clock\_config\(int index\) 等配置。
-   AD芯片默认使用sensor2时钟，若有其他使用场景可自行修改SYSCONFIG文件。
-   Hi3516CV610仅dev1支持BT.656。
-   使用dev1 需传入-sensor1参数，使用dev3 需传入-sensor3参数；若使用BT.656复合时则必须配置为 -sensor3 BT.656。

    ```
    ./load3519dv500 -sensor1 bt656 –sensor3 bt656
    ./load3516cv610 -sensor1 bt656
    ```

#### MIPI配置<a name="ZH-CN_TOPIC_0000001338271634"></a>

BT.656时序不需要配置MIPI\_RX，建议不调用MIPI\_RX模块。

#### VI DEV配置<a name="ZH-CN_TOPIC_0000001338431602"></a>

-   接口模式：OT\_VI\_INTF\_MODE\_BT656
-   Mask设置：component\_mask\[0\] = 0x00FF0000, component\_mask\[1\] = 0x0
-   扫描格式：只支持逐行OT\_VI\_SCAN\_PROGRESSIVE
-   UV顺序：UV顺序根据实际输入时序确定是OT\_VI\_DATA\_SEQ\_UYVY/OT\_VI\_DATA\_SEQ\_VYUY/OT\_VI\_DATA\_SEQ\_YUYV/OT\_VI\_DATA\_SEQ\_YVYU。
-   数据类型：BT.656进YUV数据，因此是OT\_VI\_DATA\_TYPE\_YUV
-   Hi3516CV610仅支持DEV1和BT.656时序
-   配置BT.656时需使用VI DEV1/DEV3,  Hi3516DV500 时仅支持DEV1。其管脚复用的配置在sysconfig文件已配置封装好，可通过对应load脚本指令进行对应的选择，详情请查看ko目录下的load脚本。

    ```
    ot_vi_dev_attr vi_bt656_dev_attr = {
        .intf_mode = OT_VI_INTF_MODE_BT656,
        .work_mode = OT_VI_WORK_MODE_MULTIPLEX_1,
        .component_mask = {0x00FF0000, 0x0},
        .scan_mode = OT_VI_SCAN_PROGRESSIVE,
        .ad_chn_id = {-1, -1, -1, -1},
        .data_seq = OT_VI_DATA_SEQ_UVUV, 
        .sync_cfg = {
            .vsync           = OT_VI_VSYNC_PULSE,
            .vsync_neg       = OT_VI_VSYNC_NEG_LOW,
            .hsync           = OT_VI_HSYNC_VALID_SIG,
            .hsync_neg       = OT_VI_HSYNC_NEG_HIGH,
            .vsync_valid     = OT_VI_VSYNC_VALID_SIG,
            .vsync_valid_neg = OT_VI_VSYNC_VALID_NEG_HIGH,
            .timing_blank    = {
                /* hsync_hfb    hsync_act    hsync_hhb */
                   0,           0,        0,
                /* vsync0_vhb   vsync0_act   vsync0_hhb */
                   0,           0,         0,
                /* vsync1_vhb   vsync1_act   vsync1_hhb */
                   0,           0,           0
            }
        },
        .data_type = OT_VI_DATA_TYPE_YUV,
        .data_reverse = TD_FALSE,
        .in_size = {1920, 1080},
        .data_rate = OT_DATA_RATE_X1,
    };
    ```

#### VI PIPE配置<a name="ZH-CN_TOPIC_0000001388791945"></a>

-   PIPE的isp\_bypass设置为TD\_TRUE。
-   PIPE的像素格式设置为OT\_PIXEL\_FORMAT\_YVU\_SEMIPLANAR\_422。

    ```
    ot_vi_pipe_attr vi_bt656_pipe_attr = {
        .pipe_bypass_mode = OT_VI_PIPE_BYPASS_NONE,
        .isp_bypass       = TD_TRUE,
        .size             = {1920, 1080},
        .pixel_format     = OT_PIXEL_FORMAT_YVU_SEMIPLANAR_422,
        .compress_mode     = OT_COMPRESS_MODE_NONE,
        .frame_rate_ctrl   = {-1, -1},
    };
    ```

#### BT656复合配置<a name="ZH-CN_TOPIC_0000001590054089"></a>

-   BT656复合时，Hi3519DV500需使用DEV3，Hi3516DV500需使用DEV1。
-   VI DEV 复合模式 work\_mode配置为1/2/4路复合：OT\_VI\_WORK\_MODE\_MULTIPLEX\_1/OT\_VI\_WORK\_MODE\_MULTIPLEX\_2/OT\_VI\_WORK\_MODE\_MULTIPLEX\_4。
-   使用多路复合时，需要绑定多个pipe。

    以两路复合为例，DEV 3设置OT\_VI\_WORK\_MODE\_MULTIPLEX\_2，DEV设备绑定pipe3、4。

>![](public_sys-resources/icon-note.gif) **说明：** 
>Hi3516CV610不支持BT.656复合。

### MIPI\_YUV<a name="ZH-CN_TOPIC_0000001388792001"></a>

-   **[SYS\_CONFIG配置](#ZH-CN_TOPIC_0000001388711657)**  

-   **[MIPI配置](#ZH-CN_TOPIC_0000001338431606)**  

-   **[VI DEV配置](#ZH-CN_TOPIC_0000001388711633)**  

-   **[VI PIPE配置](#ZH-CN_TOPIC_0000001388631553)**  

#### SYS\_CONFIG配置<a name="ZH-CN_TOPIC_0000001388711657"></a>

-   使用ko目录下的load3519dv500/load3516cv610配置，sensor参数为mipi\_ad。
-   AD芯片默认使用sensor0时钟，若有其他使用场景可自行修改SYSCONFIG文件。

    ```
    ./load3519dv500 –sensor0 mipi_ad
    ./load3516cv610 –sensor0 mipi_ad
    ```

#### MIPI配置<a name="ZH-CN_TOPIC_0000001338431606"></a>

-   配置MIPI输入模式为INPUT\_MODE\_MIPI。
-   MIPI属性输入数据类型input\_data\_type根据输入的数据类型设置，若输入YUV422则设置为DATA\_TYPE\_YUV422\_8BIT，输入为legacy YUV420则设置为DATA\_TYPE\_YUV420\_8BIT\_LEGACY， 输入为normal YUV420则设置为DATA\_TYPE\_YUV420\_8BIT\_NORMAL。

    ```
    combo_dev_attr_t MIPI_4lane_CHN0_xxx_2M_SP422_ATTR = {
        .devno = 0,
        .input_mode = INPUT_MODE_MIPI,
        .data_rate  = MIPI_DATA_RATE_X1,
        .img_rect   = {0, 0, 1920, 1080},
        .mipi_attr = {
            DATA_TYPE_YUV422_8BIT,
            OT_MIPI_WDR_MODE_NONE,
            {0, 1, 2, 3, -1, -1, -1, -1}
        }
    };
    ```

#### VI DEV配置<a name="ZH-CN_TOPIC_0000001388711633"></a>

-   接口模式：根据输入的数据类型设置，若输入YUV422则设置为OT\_VI\_INTF\_MODE\_MIPI\_YUV422，输入为legacy YUV420则设置为OT\_VI\_INTF\_MODE\_MIPI\_YUV420\_LEGACY，输入为normal YUV420则设置为OT\_VI\_INTF\_MODE\_MIPI\_YUV420\_NORM
-   Mask设置：component\_mask\[0\] = 0xFF000000，component\_mask\[1\] = 0x00FF0000
-   扫描格式：只支持逐行OT\_VI\_SCAN\_PROGRESSIVE
-   UV顺序：UV顺序根据实际输入时序确定是OT\_VI\_DATA\_SEQ\_VUVU还是OT\_VI\_DATA\_SEQ\_UVUV
-   数据类型：MIPI进YUV数据，因此是OT\_VI\_DATA\_TYPE\_YUV

    ```
    ot_vi_dev_attr vi_mipi_yuv422_dev_attr = {
        .intf_mode = OT_VI_INTF_MODE_MIPI_YUV422,
        .work_mode = OT_VI_WORK_MODE_MULTIPLEX_1,
        .component_mask = { 0xFF000000, 0x00FF0000},
        .scan_mode = OT_VI_SCAN_PROGRESSIVE,
        .ad_chn_id = {-1, -1, -1, -1},
        .data_seq = OT_VI_DATA_SEQ_UVUV,
        .sync_cfg = {
            .vsync           = OT_VI_VSYNC_PULSE,
            .vsync_neg       = OT_VI_VSYNC_NEG_LOW,
            .hsync           = OT_VI_HSYNC_VALID_SIG,
            .hsync_neg       = OT_VI_HSYNC_NEG_HIGH,
            .vsync_valid     = OT_VI_VSYNC_VALID_SIG,
            .vsync_valid_neg = OT_VI_VSYNC_VALID_NEG_HIGH,
            .timing_blank    = {
                /* hsync_hfb    hsync_act    hsync_hhb */
                   0,           0,        0,
                /* vsync0_vhb   vsync0_act   vsync0_hhb */
                   0,           0,         0,
                /* vsync1_vhb   vsync1_act   vsync1_hhb */
                   0,           0,           0
            }
        },
        .data_type = OT_VI_DATA_TYPE_YUV,
        .data_reverse = TD_FALSE,
        .in_size = {1920, 1080},
        .data_rate = OT_DATA_RATE_X1,
    };
    ```

#### VI PIPE配置<a name="ZH-CN_TOPIC_0000001388631553"></a>

-   PIPE的isp\_bypass设置为TD\_TRUE。
-   PIPE的像素格式设置为OT\_PIXEL\_FORMAT\_YVU\_SEMIPLANAR\_422。

    ```
    ot_vi_pipe_attr vi_mipi_yuv_pipe_attr = {
        .pipe_bypass_mode = OT_VI_PIPE_BYPASS_NONE,
        .isp_bypass       = TD_TRUE,
        .size             = {1920, 1080},
        .pixel_format     = OT_PIXEL_FORMAT_YVU_SEMIPLANAR_422,
        .compress_mode  = OT_COMPRESS_MODE_NONE,
        .frame_rate_ctrl   = {-1, -1},
    };
    ```

-   MIPI\_YUV复合时，需要绑定多个pipe，以两路复合\(1080P+720P\)为例，dev设置为OT\_VI\_WORK\_MODE\_MULTIPLEX\_1， dev绑定pipe3，4 ，pipe3设置vc\_num 0，pipe 4设置vc\_num1。

    具体的，SYS\_CONFIG配置、MIPI配置、VI DEV配置均以1080P配置，PIPE根据实际的分辨率配置。

    ```
    ot_vi_pipe_attr vi_mipi_yuv_pipe_attr3 = {
        .pipe_bypass_mode = OT_VI_PIPE_BYPASS_NONE,
        .isp_bypass       = TD_TRUE,
        .size             = {1920, 1080},
        .pixel_format     = OT_PIXEL_FORMAT_YVU_SEMIPLANAR_422,
        .compress_mode  = OT_COMPRESS_MODE_NONE,
        .frame_rate_ctrl   = {-1, -1},
    };
    ot_vi_pipe_attr vi_mipi_yuv_pipe_attr4 = {
        .pipe_bypass_mode = OT_VI_PIPE_BYPASS_NONE,
        .isp_bypass       = TD_TRUE,
        .size             = {1080, 720},
        .pixel_format     = OT_PIXEL_FORMAT_YVU_SEMIPLANAR_422,
        .compress_mode  = OT_COMPRESS_MODE_NONE,
        .frame_rate_ctrl   = {-1, -1},
    };
    ```

    通过接口ss\_mpi\_vi\_set\_pipe\_vc\_number（具体请见《MPP 媒体处理软件 V6.0 开发参考》“视频输入”章节）绑定指定的VC号。

-   Hi3516CV610中，VI在线不支持接入MIPI\_YUV420，如需接入MIPI\_YUV420，可使用PIPE1离线接入。

### LVDS接YUV422<a name="ZH-CN_TOPIC_0000001388631497"></a>

使用LVDS的方式传输YUV422数据时，YC两分量按16bitRAW组织后传输。需注意的配置如下：

-   MIPI\_RX 配置lvds属性，input\_data\_type需配置为DATA\_TYPE\_RAW\_12BIT；

    ```
    combo_dev_attr_t LVDS_4lane_CHN0_SENSOR_XXX_12BIT_2M_NOWDR_ATTR =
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
    .lane_id = {0, 2, 1, 3, -1, -1, -1, -1},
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

-   VI DEV属性 intf\_mode配置为OT\_VI\_INTF\_MODE\_MIPI，data\_type配置为OT\_VI\_DATA\_TYPE\_YUV；
-   VI PIPE属性 pixel\_format配置为实际的像素格式OT\_PIXEL\_FORMAT\_YUV\_SEMIPLANAR\_422，在VI PIPE按照YUV422写出。

## VI DC时序配置<a name="ZH-CN_TOPIC_0000001583013074"></a>

-   **[SYS\_CONFIG配置](#ZH-CN_TOPIC_0000001633052233)**  

-   **[MIPI配置](#ZH-CN_TOPIC_0000001583172862)**  

-   **[VI配置](#ZH-CN_TOPIC_0000001633132773)**  

### SYS\_CONFIG配置<a name="ZH-CN_TOPIC_0000001633052233"></a>

-   使用ko目录下的load3519dv500/load3516cv610配置，sensor参数为BT.1120，参考BT.1120的管脚复用配置：vi\_bt1120\_mode\_mux\(void\) 。

    注意：DC时序在BT.1120基础上增加了HS VS管脚，需要增加对应GPIO配置，如参考典型场景使用raw16接入，则增加管脚配置如下：

    0x00EFF002C寄存器配置为0x1207，0x00EFF0030寄存器配置为0x1207。

    ```
     sys_writel(iocfg3_base + 0x002C, 0x1207); /* VI_VS */
     sys_writel(iocfg3_base + 0x0030, 0x1207); /* VI_HS */
    ```

    注意: Hi3516CV610依赖于整芯片的内部连线，DC时序需要在BT.1120的基础上选择为DVP模式;

    ```
    sensor0:sys_writel(g_reg_vivo_misc_base, 0x0038, 0x1);
    sensor1:sys_writel(g_reg_vivo_misc_base, 0x0038, 0x10);
    ```

-   使用dev1 需传入-sensor1参数，使用dev3 需传入-sensor3参数。

    ```
    ./load3519dv500 -sensor1 bt1120 –sensor3 bt1120
    ./load3516cv610 -sensor0 bt1120
    ```

### MIPI配置<a name="ZH-CN_TOPIC_0000001583172862"></a>

DC 时序不需要配置MIPI\_RX，建议不调用MIPI\_RX模块。

### VI配置<a name="ZH-CN_TOPIC_0000001633132773"></a>

-   接口模式：OT\_VI\_INTF\_MODE\_DC
-   Mask设置：根据实际输入格式确定，参考[BT.1120](#ZH-CN_TOPIC_0000001388711617)配置。
-   数据类型：DC进RAW数据，因此是OT\_VI\_DATA\_TYPE\_RAW。
-   配置BT.1120时需使用VI DEV1/DEV3,  Hi3516DV500 时仅支持DEV1。

## VI RAW时序配置<a name="ZH-CN_TOPIC_0000001930131486"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>仅提供Hi3519DV500/Hi3516DV500配置。

-   **[MIPI\_YUV](#ZH-CN_TOPIC_0000001957210929)**  

-   **[BT.656](#ZH-CN_TOPIC_0000001929972134)**  

### MIPI\_YUV<a name="ZH-CN_TOPIC_0000001957210929"></a>

-   **[SYS\_CONFIG配置](#ZH-CN_TOPIC_0000001957290773)**  

-   **[MIPI配置](#ZH-CN_TOPIC_0000001929972130)**  

-   **[VI DEV配置](#ZH-CN_TOPIC_0000001930131490)**  

-   **[VI PIPE配置](#ZH-CN_TOPIC_0000001957210933)**  

-   **[VI CHN配置](#ZH-CN_TOPIC_0000001957290777)**  

#### SYS\_CONFIG配置<a name="ZH-CN_TOPIC_0000001957290773"></a>

使用ko目录下的load3519dv500配置，sensor参数为mipi\_ad。

AD芯片默认使用sensor0时钟，若有其他使用场景可自行修改SYSCONFIG文件。

```
./load3519dv500 –sensor0 mipi_ad
```

#### MIPI配置<a name="ZH-CN_TOPIC_0000001929972130"></a>

```
combo_dev_attr_t MIPI_4lane_CHN0_xxx_2M_SP422_ATTR = {
.devno = 0,
.input_mode = INPUT_MODE_MIPI,
.data_rate = MIPI_DATA_RATE_X1,
.img_rect = {0, 0, 1920, 1080},
.mipi_attr = {
DATA_TYPE_YUV422_PACKED,
OT_MIPI_WDR_MODE_NONE,
{0, 1, 2, 3, -1, -1, -1, -1}
```

【差异点】

input\_data\_type需配置为**DATA\_TYPE\_YUV422\_PACKED**。

#### VI DEV配置<a name="ZH-CN_TOPIC_0000001930131490"></a>

```
ot_vi_dev_attr vi_mipi_yuv422_dev_attr = {
.intf_mode = OT_VI_INTF_MODE_MIPI_YUV422,
.work_mode = OT_VI_WORK_MODE_MULTIPLEX_1,
.component_mask = { 0xFFFF0000, 0x0},
.scan_mode = OT_VI_SCAN_PROGRESSIVE,
.ad_chn_id = {-1, -1, -1, -1},
.data_seq = OT_VI_DATA_SEQ_YVYU,
.sync_cfg = {
.vsync = OT_VI_VSYNC_PULSE,
.vsync_neg = OT_VI_VSYNC_NEG_LOW,
.hsync = OT_VI_HSYNC_VALID_SIG,
.hsync_neg = OT_VI_HSYNC_NEG_HIGH,
.vsync_valid = OT_VI_VSYNC_VALID_SIG,
.vsync_valid_neg = OT_VI_VSYNC_VALID_NEG_HIGH,
.timing_blank = {
/* hsync_hfb hsync_act hsync_hhb */
0, 0, 0,
/* vsync0_vhb vsync0_act vsync0_hhb */
0, 0, 0,
/* vsync1_vhb vsync1_act vsync1_hhb */
0, 0, 0
},
.data_type = OT_VI_DATA_TYPE_YUV,
.data_reverse = TD_FALSE,
.in_size = {1920, 1080},
.data_rate = OT_DATA_RATE_X1,
};
```

【差异点】

-   Mask设置：component\_mask\[0\] =  **0xFFFF0000**，component\_mask\[1\] =**0x0**
-   UV顺序**data\_seq = OT\_VI\_DATA\_SEQ\_YVYU\(AD实际输出格式为UYVY\)**

#### VI PIPE配置<a name="ZH-CN_TOPIC_0000001957210933"></a>

```
ot_vi_pipe_attr vi_mipi_yuv_pipe_attr = {
.pipe_bypass_mode = OT_VI_PIPE_BYPASS_BE,
.isp_bypass = TD_TRUE,
.size = {1920, 1080},
.pixel_format = OT_PIXEL_FORMAT_RGB_BAYER_16BPP_INDICATE_YUYV_PACKAGE_422,
.compress_mode = OT_COMPRESS_MODE_NONE,
.frame_rate_ctrl = {-1, -1},
};
```

#### VI CHN配置<a name="ZH-CN_TOPIC_0000001957290777"></a>

```
chn_attr.pixel_format = OT_PIXEL_FORMAT_YVU_SEMIPLANAR_420
chn_attr.compress_mode = OT_COMPRESS_MODE_NONE,
```

### BT.656<a name="ZH-CN_TOPIC_0000001929972134"></a>

-   **[SYS\_CONFIG配置](#ZH-CN_TOPIC_0000001930131494)**  

-   **[MIPI配置](#ZH-CN_TOPIC_0000001957210937)**  

-   **[VI DEV配置](#ZH-CN_TOPIC_0000001957290781)**  

-   **[VI PIPE配置](#ZH-CN_TOPIC_0000001929972138)**  

-   **[VI CHN配置](#ZH-CN_TOPIC_0000001930131502)**  

#### SYS\_CONFIG配置<a name="ZH-CN_TOPIC_0000001930131494"></a>

-   使用ko目录下的load3519dv500配置，sensor参数为bt656，通过指定该参数配置bt656的管脚复用：vi\_bt656\_mode\_mux\(void\)，CMOS时钟：cmos\_clock\_config\(int index\) 等配置。
-   AD芯片默认使用sensor2时钟，若有其他使用场景可自行修改SYSCONFIG文件。
-   使用dev1 需传入-sensor1参数，使用dev3 需传入-sensor3参数；若使用bt656复合时则必须配置为 -sensor3 bt656。

    ```
    ./load3519dv500 -sensor1 bt656 –sensor3 bt656
    ```

#### MIPI配置<a name="ZH-CN_TOPIC_0000001957210937"></a>

BT.656时序不需要配置MIPI\_RX，建议不调用MIPI\_RX模块。

#### VI DEV配置<a name="ZH-CN_TOPIC_0000001957290781"></a>

-   接口模式：OT\_VI\_INTF\_MODE\_BT656
-   Mask设置：component\_mask\[0\] = 0x00FF0000, component\_mask\[1\] = 0x0
-   扫描格式：只支持逐行OT\_VI\_SCAN\_PROGRESSIVE
-   UV顺序：UV顺序根据实际输入时序确定是OT\_VI\_DATA\_SEQ\_UYVY/OT\_VI\_DATA\_SEQ\_VYUY/OT\_VI\_DATA\_SEQ\_YUYV/OT\_VI\_DATA\_SEQ\_YVYU。
-   数据类型：BT.656进YUV数据，因此是OT\_VI\_DATA\_TYPE\_YUV
-   配置BT.656时需使用VI DEV1/DEV3,  Hi3516DV500 时仅支持DEV1。其管脚复用的配置在sysconfig文件已配置封装好，可通过对应load脚本指令进行对应的选择，详情请查看ko目录下的load3519dv500。

    ```
    ot_vi_dev_attr vi_bt656_dev_attr = { 
        .intf_mode = OT_VI_INTF_MODE_BT656, 
        .work_mode = OT_VI_WORK_MODE_MULTIPLEX_1, 
        .component_mask = {0x00FF0000, 0x0}, 
        .scan_mode = OT_VI_SCAN_PROGRESSIVE, 
        .ad_chn_id = {-1, -1, -1, -1}, 
        .data_seq = OT_VI_DATA_SEQ_UVUV,  
        .sync_cfg = { 
            .vsync           = OT_VI_VSYNC_PULSE, 
            .vsync_neg       = OT_VI_VSYNC_NEG_LOW, 
            .hsync           = OT_VI_HSYNC_VALID_SIG, 
            .hsync_neg       = OT_VI_HSYNC_NEG_HIGH, 
            .vsync_valid     = OT_VI_VSYNC_VALID_SIG, 
            .vsync_valid_neg = OT_VI_VSYNC_VALID_NEG_HIGH, 
            .timing_blank    = { 
                /* hsync_hfb    hsync_act    hsync_hhb */ 
                   0,           0,        0, 
                /* vsync0_vhb   vsync0_act   vsync0_hhb */ 
                   0,           0,         0, 
                /* vsync1_vhb   vsync1_act   vsync1_hhb */ 
                   0,           0,           0 
            } 
        }, 
        .data_type = OT_VI_DATA_TYPE_YUV, 
        .data_reverse = TD_FALSE, 
        .in_size = {1920, 1080}, 
        .data_rate = OT_DATA_RATE_X1, 
    };
    ```

#### VI PIPE配置<a name="ZH-CN_TOPIC_0000001929972138"></a>

-   PIPE的isp\_bypass设置为TD\_TRUE。
-   PIPE的像素格式设置为OT\_PIXEL\_FORMAT\_RGB\_BAYER\_8BPP\_INDICATE\_UYVY\_PACKAGE\_422。

    ```
    ot_vi_pipe_attr vi_bt656_pipe_attr = { 
        .pipe_bypass_mode = OT_VI_PIPE_BYPASS_BE, 
        .isp_bypass       = TD_TRUE, 
        .size             = {1920, 1080}, 
        .pixel_format     = OT_PIXEL_FORMAT_RGB_BAYER_8BPP_INDICATE_UYVY_PACKAGE_422, 
        .compress_mode     = OT_COMPRESS_MODE_NONE, 
        .frame_rate_ctrl   = {-1, -1}, 
    };
    ```

#### VI CHN配置<a name="ZH-CN_TOPIC_0000001930131502"></a>

```
chn_attr.pixel_format = HI_PIXEL_FORMAT_YVU_SEMIPLANAR_420
```

## mipi\_switch多目接入<a name="ZH-CN_TOPIC_0000002010620081"></a>

-   仅Hi3516CV610支持mipi\_switch多目方案。
-   Hi3516CV610只有两个port口，理论上只能接入两路sensor，通过mipi\_switch结合sensor从模式可以实现多路sensor分时接入，总体数据流如[图1](#fig1819316465511)所示。

    **图 1**  总体数据流<a name="fig1819316465511"></a>  
    ![](figures/总体数据流.png "总体数据流")

-   多目mipi\_switch的使用步骤如下。

1.  硬件上支持mipi\_switch;
2.  根据硬件连线配置管脚复用和sensor驱动；
3.  软件配置分发属性。

-   **[硬件设计](#ZH-CN_TOPIC_0000001980287842)**  

-   **[sensor驱动适配](#ZH-CN_TOPIC_0000002016807777)**  

-   **[VI配置](#ZH-CN_TOPIC_0000002025185709)**  

-   **[ISP软件](#ZH-CN_TOPIC_0000002016887277)**  

### 硬件设计<a name="ZH-CN_TOPIC_0000001980287842"></a>

-   原理图及PCB，具体请参考《HI3516CV610E4PERB\_VER\_A\_SCH》及《HI3516CV610E4PERB\_VER\_A\_PCB》。
-   管脚复用：请参考《SYS\_CONFIG 配置指南》，根据实际使用的管脚，正确配置管脚复用。

### sensor驱动适配<a name="ZH-CN_TOPIC_0000002016807777"></a>

-   多目mipi\_switch方案中，sensor驱动必须使用sensor从模式驱动，sensor从模式会配置SOC侧（Hi3516CV610）的HS/VS信号，具体参数详见《ISP开发参考》的ss\_mpi\_isp\_set\_sns\_slave\_attr接口。
-   若sensor支持VS下降沿触发帧起始信号，可以单独使用VS0驱动四个sensor，也可以VS0/VS1单独控制两组sensor，该场景下VS信号控制sensor及mipi\_switch模式。

    假设sensor时钟为24M，帧率为15fps，vs信号配置成50%的占空比。

    vs\_time = \(24000000 / 15\) = 1600000;

    vs\_cycle= 1/2 \* hs\_time = 800000;

    则sensor驱动的从模式属性配置为：

    ot\_isp\_slave\_sns\_sync slave\_sync;

    slave\_sync.cfg.bytes = 0xc0000000;

    slave\_sync.vs\_time = 1600000;

    slave\_sync.vs\_cyc = 800000;

    ot\_mpi\_isp\_set\_sns\_slave\_attr\(slave\_dev, &slave\_sync\);

-   若sensor不支持VS下降沿触发帧起始信号，需要使用VS结合HS0驱动共同驱动，该场景下VS控制sensor0/2，HS控制sensor1/3和mipi\_switch，该模式的HS信号必须配置反向。

    假设sensor时钟为24M，帧率为15fps，vs/hs信号配置成50%的占空比。

    hs\_time = vs\_time = \(24000000 / 15\) = 1600000;

    hs\_cycle= vs\_cycle= 1/2 \* hs\_time = 800000;

    则sensor驱动的从模式属性配置为：

    ot\_isp\_slave\_sns\_sync slave\_sync;

    slave\_sync.cfg.bytes = 0xc0010000; /\* HS反向 \*/

    slave\_sync.hs\_time = 1600000;

    slave\_sync.vs\_time = 1600000;

    slave\_sync.hs\_cyc = 800000;

    slave\_sync.vs\_cyc = 800000;

    ot\_mpi\_isp\_set\_sns\_slave\_attr\(slave\_dev, &slave\_sync\);

-   若涉及起不同帧率场景（帧率在初始化时配置，不支持动态修改），先在cmos\_fps\_set函数中计算出对应帧率下的vs\_time值，保存成变量，在调cmos\_isp\_init初始化时，根据存下来的vs\_time，配置sensor驱动的从模式属性：

    ot\_isp\_slave\_sns\_sync slave\_sync;

    slave\_sync.vs\_time = vs\_time;

    slave\_sync.hs\_time = vs\_time;

    slave\_sync.hs\_cyc = slave\_sync.hs\_time / 2;

    slave\_sync.vs\_cyc = slave\_sync.vs\_time / 2;

    ot\_mpi\_isp\_set\_sns\_slave\_attr\(slave\_dev, &slave\_sync\);

-   cmos\_isp\_init接口初始化时，需要根据pipe号，物理pipe与虚拟pipe配置不同的i2c.addr，以此来区分sensor，从而实现物理pipe与虚拟pipe独立控制sensor。

### VI配置<a name="ZH-CN_TOPIC_0000002025185709"></a>

调用ss\_mpi\_vi\_set\_distribute\_grp\_attr配置分发组属性，将两路的数据分发到指定pipe，pipe\_id\[0\]接收硬件sensor0帧数据，pipe\_id\[1\]接收硬件sensor1帧数据。

**图 1**  VI配置<a name="fig1825432955015"></a>  
![](figures/VI配置.png "VI配置")

### ISP软件<a name="ZH-CN_TOPIC_0000002016887277"></a>

1. 虚拟pipe需要独立控制sensor，起通路时，调用sensor 驱动接口pfn\_set\_bus\_info设置正确的i2c节点号（以前传统方案虚拟pipe不控制sensor，i2c节点号会配置-1，mipi\_switch推荐使用与同一Group的物理pipe相同的i2c节点号）。

2. mipi\_switch场景推荐使用BE的AE统计信息。

3. 不支持ISP动态切换分辨率。若需要切换分辨率，则需要销毁vi pipe, 退出isp后再重建。

4. 所有pipe都需要调用ss\_mpi\_isp\_run接口运行ISP Firmware，不支持使用ss\_mpi\_isp\_run\_once

5. 所有pipe都不支持ss\_mpi\_isp\_set\_ctrl\_param接口中断源选择isp\_run\_wakeup\_select参数配置为BE帧结束中断。

6. 所有pipe都不支持动态调用ss\_mpi\_isp\_set\_pub\_attr接口修改帧率。

7. 所有pipe都不支持调用ss\_mpi\_isp\_set\_exposure\_attr设置auto\_attr.ae\_mode为 OT\_ISP\_AE\_MODE\_SLOW\_SHUTTER模式。

8. 一个Group内的所有pipe分辨率\(包括裁剪配置\)和帧率要保持一致。若所有pipe都是由同一个从模式VS信号触发的，则所有pipe帧率都需要一致。

9. 若一个组内pipe采集图像不均匀时（如通路刚启动时），可能出现前几帧图像效果不佳的现象，建议一个Group的pipe优先创建，可以减少不均匀的帧数。

10. 使用mipi\_switch时，需要将vi/isp全部创建好后，再调用ss\_mpi\_vi\_start\_pipe开始采集，否则可能会造成第一帧数据异常且前几帧图像isp效果不佳。

# VI2<a name="ZH-CN_TOPIC_0000002320847897"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>本章节仅适用于Hi3511CV100。

-   **[VI YUV时序配置](#ZH-CN_TOPIC_0000002286248436)**  

## VI YUV时序配置<a name="ZH-CN_TOPIC_0000002286248436"></a>

VI进YUV的场景配置需要注意的地方比较多，首先要配置管脚复用，时钟选择（通过load脚本的-sensor参数传递，细节请参见\(sysconfig.c）然后对MIPI、VI设备做配置，差异点如下。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>-   各接口的load脚本的参数，请参考各芯片的load脚本。
>-   接线时序不用会导致dev component\_mask配置不同，具体请参考《MPP 媒体处理软件 V6.0 开发参考》“视频输入”章节的掩码配置介绍。

-   **[MIPI\_YUV](#ZH-CN_TOPIC_0000002320880957)**  

### MIPI\_YUV<a name="ZH-CN_TOPIC_0000002320880957"></a>

-   **[MIPI配置](#ZH-CN_TOPIC_0000002286351690)**  

-   **[VI DEV配置](#ZH-CN_TOPIC_0000002320847901)**  

-   **[VI CHN配置](#ZH-CN_TOPIC_0000002286248444)**  

#### MIPI配置<a name="ZH-CN_TOPIC_0000002286351690"></a>

-   MIPI属性输入数据类型设置为DATA\_TYPE\_RAW\_16BIT。

    ```
    combo_dev_attr_t g_mipi_4lane_chn0_2m_attr = {
        .devno = 0,
        .input_mode = INPUT_MODE_MIPI,
        .data_rate  = MIPI_DATA_RATE_X1,
        .img_rect   = {0, 0, 1920, 1080},
        .mipi_attr = {
            DATA_TYPE_RAW_16BIT,
            OT_MIPI_WDR_MODE_NONE,
            {0, 1, 2, 3}
        }
    };
    ```

-   MIPI级联场景，主片发送的帧携带了随帧信息，则从片在配置MIPI时，需要包含主片随帧信息的高度。主片随帧信息的高度设置：随帧信息大小除以帧的宽度，再向上取整。
-   从片mipi\_rx需要配置成csi模式。

#### VI DEV配置<a name="ZH-CN_TOPIC_0000002320847901"></a>

-   接口模式：输入设置为OT\_VI\_MODE\_MIPI\_YUV422
-   Mask设置：component\_mask\[0\] = 0xFF000000，component\_mask\[1\] = 0x00FF0000
-   UV顺序：UV顺序根据实际输入时序确定是OT\_VI\_IN\_DATA\_VUVU还是OT\_VI\_IN\_DATA\_UVUV

    ```
    ot_vi_dev_attr vi_mipi_yuv422_dev_attr = {
        .intf_mode = OT_VI_MODE_MIPI_YUV422,
        .work_mode = OT_VI_WORK_MODE_MULTIPLEX_1,
        .component_mask = { 0xFF000000, 0x00FF0000},
        .data_seq = OT_VI_IN_DATA_YVYU,
        .sync_cfg = {
            .vsync           = OT_VI_VSYNC_PULSE,
            .vsync_neg       = OT_VI_VSYNC_NEG_LOW,
            .hsync           = OT_VI_HSYNC_VALID_SIG,
            .hsync_neg       = OT_VI_HSYNC_NEG_HIGH,
            .vsync_valid     = OT_VI_VSYNC_VALID_SIG,
            .vsync_valid_neg = OT_VI_VSYNC_VALID_NEG_HIGH,
            .timing_blank    = {
                /* hsync_hfb    hsync_act    hsync_hhb */
                   0,           0,        0,
                /* vsync0_vhb   vsync0_act   vsync0_hhb */
                   0,           0,         0,
                /* vsync1_vhb   vsync1_act   vsync1_hhb */
                   0,           0,           0
            }
        },
        .data_reverse_en = TD_FALSE,
    };
    ```

#### VI CHN配置<a name="ZH-CN_TOPIC_0000002286248444"></a>

-   在MIPI级联场景中，主片配置了随帧信息，从片需要使能通道随帧信息处理，并根据主片的随帧信息大小配置从片通道的随帧信息大小。接口详情参考《MPP 媒体处理软件 V6.0 开发参考》ss\_mpi\_vi\_set\_chn\_subsidiary\_attr和ss\_mpi\_vi\_get\_chn\_subsidiary\_attr。

    ```
    ot_vi_dev vi_dev = 0;
    ot_vi_chn vi_chn = 0;
    ot_size sub_info_size = {
        .width = 1920, // 根据主片设置的宽度而设置
        .height = 2 // 根据主片计算出来的随帧信息高度而设置
    };
    ot_vi_chn_subsidiary_attr sub_attr = {0};
    /*
     * MIPI YUV 420: combo_dev_attr.img_rect.height += 4;
     * start sys and base route ...
     */
    ss_mpi_vi_disable_chn(vi_chn);
    ss_mpi_vi_get_chn_subsidiary_attr(vi_chn, &sub_attr);
    sub_attr.frame_info_en = TD_TRUE;
    sub_attr.frame_info_size = sub_info_size;
    ss_mpi_vi_set_chn_subsidiary_attr(vi_chn, &sub_attr);
    ss_mpi_vi_enable_chn(vi_chn);
    ```

-   主片配置了随帧信息，并且输入多路，从片可以使能虚拟通道分发，配置通路帧与虚拟通道的映射关系及虚拟通道与后续模块的绑定关系，进行多路分发。接口详情参考《MPP 媒体处理软件 V6.0 开发参考》ss\_mpi\_vi\_set\_chn\_distribute\_attr和ss\_mpi\_vi\_get\_chn\_distribute\_attr。

    ```
    ot_vi_pipe vi_chn = 0;
    ot_vi_chn_distribute_attr distribute_attr;
    /*
     * start sys and base route ...
     * enable frame info
     */
    ss_mpi_vi_get_chn_distribute_attr(vi_chn, &distribute_attr);
    distribute_attr.enable = TD_TRUE;
    // 设置sensor_id 1与virt_chn 1的对应关系
    distribute_attr.distribute[0].virt_chn = 1;
    distribute_attr.distribute[0].sensor_id = 1;
    // 设置sensor_id 2与virt_chn 2的对应关系
    distribute_attr.distribute[1].virt_chn = 2;
    distribute_attr.distribute[1].sensor_id = 2;
    // 先关闭通道
    ss_mpi_vi_disable_chn(vi_chn);
    ss_mpi_vi_set_chn_distribute_attr(vi_chn, &distribute_attr);
    ss_mpi_vi_enable_chn(vi_chn);
    ```

# 音频<a name="ZH-CN_TOPIC_0000001388631493"></a>

-   **[PC如何播放由MPP编码的音频码流](#ZH-CN_TOPIC_0000001338271662)**  

-   **[MPP如何播放标准的音频码流](#ZH-CN_TOPIC_0000001388631505)**  

-   **[为什么使能VQE后会有高频部分缺失](#ZH-CN_TOPIC_0000001388631509)**  

-   **[G726码流的pop音问题](#ZH-CN_TOPIC_0000001338271582)**  

-   **[音频内置CODEC输出\(AO输出\)出现幅频响应异常](#ZH-CN_TOPIC_0000001388511565)**  

-   **[如何使用静态库以及静态库注册功能](#ZH-CN_TOPIC_0000001388631517)**  

-   **[加载内置ACODEC模块出现pop音的解决方法](#ZH-CN_TOPIC_0000001338271602)**  

-   **[如何对多声道的音频数据进行交织处理](#ZH-CN_TOPIC_0000001388631549)**  

-   **[如何对多声道的音频数据进行混音处理](#ZH-CN_TOPIC_0000001388631513)**  

-   **[AO播放出现pop音的解决方法](#ZH-CN_TOPIC_0000001388631525)**  

-   **[音频时钟源被占用的解决方法](#ZH-CN_TOPIC_0000001388711669)**  

-   **[音频AI与AO复用时钟功能的使用方法](#ZH-CN_TOPIC_0000001388711601)**  

-   **[如何调节音频录制时的音量](#ZH-CN_TOPIC_0000001843672277)**  

-   **[如何调节音频播放时的音量](#ZH-CN_TOPIC_0000001796993134)**  

## PC如何播放由MPP编码的音频码流<a name="ZH-CN_TOPIC_0000001338271662"></a>

-   **[PC如何播放由MPP编码的音频G711/G726/ADPCM码流](#ZH-CN_TOPIC_0000001388511601)**  

-   **[PC如何播放由MPP编码的OPUS码流](#ZH-CN_TOPIC_0000001632957364)**  

### PC如何播放由MPP编码的音频G711/G726/ADPCM码流<a name="ZH-CN_TOPIC_0000001388511601"></a>

【现象】

由MPP编码的音频G711/G726/ADPCM码流不能直接用PC端软件播放。

【分析】

由MPP编码的音频码流，会在每一帧数据前添加一个语音帧头\(详见《MPP 媒体处理软件 V6.0 开发参考》“9.2.2.3 语音帧结构”章节\)，PC端软件不能识别语音帧头。

【解决】

PC端软件播放时，需要先去除每一帧数据前的语音帧头得到裸码流后，再添加WAV Header进行播放。去除语音帧头的操作如[图1](#fig929312992612)所示。

**图 1**  去除语音帧头示意图<a name="fig929312992612"></a>  
![](figures/去除语音帧头示意图.png "去除语音帧头示意图")

去除语音帧头参考代码：

```
int voice_get_raw_stream(short *voice_data, short *out_data, int sample_len)
{
    int len = 0, out_len = 0;
    short *copy_data, *copy_out_data;
    int copy_sample_len = 0;
 
    copy_sample_len = sample_len;
    copy_data = voice_data;
    copy_out_data = out_data;
 
    while(copy_sample_len > 2)
    {
        len = copy_data[1]&0x00ff;
        copy_sample_len -= 2;
        copy_data += 2;
        if(copy_sample_len < len)
        {
            break;
        }
        memcpy(copy_out_data, copy_data, len * sizeof(short));
        copy_out_data += len;
        copy_data += len;
        copy_sample_len -= len;
        out_len += len;
    }
 
    return out_len;
}
```

>![](public_sys-resources/icon-note.gif) **说明：** 
>-   ADPCM格式中，ADPCM\_DVI4和ADPCM\_ORG\_DVI4适用于网络RTP传输使用，不能通过该方式在PC客户端上播放，详情请参考rfc3551标准。
>-   添加WAV Header的操作略，客户可以根据WAV Header标准参考链接1  [https://msdn.microsoft.com/en-us/library/dd390970(v=vs.85).aspx](https://msdn.microsoft.com/en-us/library/dd390970(v=vs.85).aspx)和链接2  [http://www.moon-soft.com/program/FORMAT/windows/wavec.htm](http://www.moon-soft.com/program/FORMAT/windows/wavec.htm)进行添加。

### PC如何播放由MPP编码的OPUS码流<a name="ZH-CN_TOPIC_0000001632957364"></a>

【现象】

由MPP编码的OPUS码流不能直接用PC端软件播放。

【分析】

由MPP编码的OPUS码流，会在每一帧数据前添加一个OPUS自定义帧头\(详见《音频组件 API参考》“OPUS自定义帧结构”章节\)，PC端软件不能识别该语音帧头。

【解决】

PC端软件播放时，需要先去除每一帧数据前的自定义帧头得到OPUS裸码流后，再对OPUS裸码流使用OGG、MP4、MATROSKA等封装格式进行封装后播放。去除OPUS自定义帧头的操作如[图1](#fig19441555164316)所示。

**图 1**  去除OPUS自定义帧头示意图<a name="fig19441555164316"></a>  
![](figures/去除OPUS自定义帧头示意图.png "去除OPUS自定义帧头示意图")

去除OPUS自定义帧头参考代码：

```
int voice_get_raw_stream(short *voice_data, short *out_data, int sample_len)
{
    int len = 0, out_len = 0;
    short *copy_data, *copy_out_data;
    int copy_sample_len = 0;
 
    copy_sample_len = sample_len;
    copy_data = voice_data;
    copy_out_data = out_data;
 
    while(copy_sample_len > 2)
    {
        len = copy_data[1]&0x00ff;
        copy_sample_len -= 2;
        copy_data += 2;
        if(copy_sample_len < len)
        {
            break;
        }
        memcpy(copy_out_data, copy_data, len * sizeof(short));
        copy_out_data += len;
        copy_data += len;
        copy_sample_len -= len;
        out_len += len;
    }
    return out_len;
}
```

>![](public_sys-resources/icon-note.gif) **说明：** 
>关于OPUS裸流使用OGG格式封装，详情请参考rfc7845标准。

## MPP如何播放标准的音频码流<a name="ZH-CN_TOPIC_0000001388631505"></a>

-   **[MPP如何播放标准的音频G711/G726/ADPCM码流](#ZH-CN_TOPIC_0000001337952038)**  

-   **[MPP如何播放OGG封装格式的OPUS码流](#ZH-CN_TOPIC_0000001632958444)**  

### MPP如何播放标准的音频G711/G726/ADPCM码流<a name="ZH-CN_TOPIC_0000001337952038"></a>

【现象】

MPP不能直接播放标准的音频G711/G726/ADPCM码流。

【分析】

MPP为了兼容上一代芯片，要求在音频裸码流每帧数据前添加语音帧头才能播放。

【解决】

MPP播放标准的音频G711/G726/ADPCM码流时，需要先获取RAW流数据，再根据每帧数据长度per\_sample\_len添加语音帧头才能播放。

1.  获取RAW流数据：

    如果码流添加了WAV Header，则需要先去除WAV Header。

2.  获取每帧数据长度per\_sample\_len\(计量单位为short型\)：

    **表 1**  每帧数据长度

    <a name="table7757252142910"></a>
    <table><thead align="left"><tr id="row482625292918"><th class="cellrowborder" valign="top" width="23.9%" id="mcps1.2.4.1.1"><p id="p282655220296"><a name="p282655220296"></a><a name="p282655220296"></a>编码格式</p>
    </th>
    <th class="cellrowborder" valign="top" width="22.61%" id="mcps1.2.4.1.2"><p id="p1482610522294"><a name="p1482610522294"></a><a name="p1482610522294"></a>每帧数据长度</p>
    </th>
    <th class="cellrowborder" valign="top" width="53.49%" id="mcps1.2.4.1.3"><p id="p582605215292"><a name="p582605215292"></a><a name="p582605215292"></a>备注</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row582716523297"><td class="cellrowborder" valign="top" width="23.9%" headers="mcps1.2.4.1.1 "><p id="p2827165202910"><a name="p2827165202910"></a><a name="p2827165202910"></a>G711</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.61%" headers="mcps1.2.4.1.2 "><p id="p188271852112917"><a name="p188271852112917"></a><a name="p188271852112917"></a>N*40</p>
    </td>
    <td class="cellrowborder" valign="top" width="53.49%" headers="mcps1.2.4.1.3 "><p id="p17827452182918"><a name="p17827452182918"></a><a name="p17827452182918"></a>N为[1,5]的任意正整数</p>
    </td>
    </tr>
    <tr id="row1382735202911"><td class="cellrowborder" valign="top" width="23.9%" headers="mcps1.2.4.1.1 "><p id="p2082718529297"><a name="p2082718529297"></a><a name="p2082718529297"></a>G726-16kbps</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.61%" headers="mcps1.2.4.1.2 "><p id="p282716521294"><a name="p282716521294"></a><a name="p282716521294"></a>N *10</p>
    </td>
    <td class="cellrowborder" valign="top" width="53.49%" headers="mcps1.2.4.1.3 "><p id="p68271552122920"><a name="p68271552122920"></a><a name="p68271552122920"></a>N为[1,5] 的任意正整数</p>
    </td>
    </tr>
    <tr id="row198271952162917"><td class="cellrowborder" valign="top" width="23.9%" headers="mcps1.2.4.1.1 "><p id="p2827052162913"><a name="p2827052162913"></a><a name="p2827052162913"></a>G726-24kbps</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.61%" headers="mcps1.2.4.1.2 "><p id="p5827175216292"><a name="p5827175216292"></a><a name="p5827175216292"></a>N *15</p>
    </td>
    <td class="cellrowborder" valign="top" width="53.49%" headers="mcps1.2.4.1.3 "><p id="p1482765282911"><a name="p1482765282911"></a><a name="p1482765282911"></a>N为[1,5] 的任意正整数</p>
    </td>
    </tr>
    <tr id="row98274525290"><td class="cellrowborder" valign="top" width="23.9%" headers="mcps1.2.4.1.1 "><p id="p382715528290"><a name="p382715528290"></a><a name="p382715528290"></a>G726-32kbps</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.61%" headers="mcps1.2.4.1.2 "><p id="p282795232916"><a name="p282795232916"></a><a name="p282795232916"></a>N *20</p>
    </td>
    <td class="cellrowborder" valign="top" width="53.49%" headers="mcps1.2.4.1.3 "><p id="p782735211299"><a name="p782735211299"></a><a name="p782735211299"></a>N为[1,5] 的任意正整数</p>
    </td>
    </tr>
    <tr id="row782717525296"><td class="cellrowborder" valign="top" width="23.9%" headers="mcps1.2.4.1.1 "><p id="p1782775232918"><a name="p1782775232918"></a><a name="p1782775232918"></a>G726-40kbps</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.61%" headers="mcps1.2.4.1.2 "><p id="p1482710521294"><a name="p1482710521294"></a><a name="p1482710521294"></a>N *25</p>
    </td>
    <td class="cellrowborder" valign="top" width="53.49%" headers="mcps1.2.4.1.3 "><p id="p1282795211297"><a name="p1282795211297"></a><a name="p1282795211297"></a>N为[1,5] 的任意正整数</p>
    </td>
    </tr>
    <tr id="row138271752202910"><td class="cellrowborder" valign="top" width="23.9%" headers="mcps1.2.4.1.1 "><p id="p882714521294"><a name="p882714521294"></a><a name="p882714521294"></a>IMA ADPCM</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.61%" headers="mcps1.2.4.1.2 "><p id="p1827205212914"><a name="p1827205212914"></a><a name="p1827205212914"></a>每块字节数/2</p>
    </td>
    <td class="cellrowborder" valign="top" width="53.49%" headers="mcps1.2.4.1.3 "><p id="p882710524296"><a name="p882710524296"></a><a name="p882710524296"></a>每块字节数为IMA ADPCM的每块编码数据字节数，对应IMA ADPCM WAV Header的block_align (0x20-0x21, 2bytes)</p>
    </td>
    </tr>
    </tbody>
    </table>

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >-   ADPCM格式中，仅支持IMA ADPCM格式，每采样点比特数\(bits\_per\_sample\)只支持4。
    >-   如果ADPCM码流添加了WAV Header，可以从WAV Header中获得每块字节数信息；如果为ADPCM裸码流，则需要从码流提供方获取每块字节数信息。
    >-   编码格式仅支持单声道编码格式。

3.  添加语音帧头的操作如[图1](#fig38842398312)所示。

    **图 1**  添加语音帧头示意图<a name="fig38842398312"></a>  
    ![](figures/添加语音帧头示意图.png "添加语音帧头示意图")

    添加语音帧头参考代码：

    ```
    int voice_add_header(short *input_data, short *voice_data, int per_sample_len,int input_sample_len)
    {
        int out_len = 0;
        short header[2];
        short *copy_data, *copy_input_data;
        int copy_sample_len = 0;
     
        header[0] = (short)(0x001<<8) & (0x0300);
        header[1] = per_sample_len & 0x00ff;
     
        copy_sample_len = input_sample_len;
        copy_data = voice_data;
        copy_input_data = input_data;
     
        while(copy_sample_len >= per_sample_len)
        {
            memcpy(copy_data, header, 2 * sizeof(short));
            out_len += 2;
            copy_data += 2;
            memcpy(copy_data, copy_input_data, per_sample_len * sizeof(short));
            copy_input_data += per_sample_len;
            copy_data += per_sample_len;
            copy_sample_len -= per_sample_len;
            out_len += per_sample_len;
        }
        return out_len;
    }
    ```

### MPP如何播放OGG封装格式的OPUS码流<a name="ZH-CN_TOPIC_0000001632958444"></a>

【现象】

MPP不能直接播放OGG封装格式的OPUS码流。

【分析】

MPP要求在OPUS音频RAW流每帧数据前添加MPP自定义OPUS帧头才能播放。

【解决】

MPP播放OGG封装格式的OPUS码流时，需要先获取OPUS 裸流数据，再将每帧裸流数据长度添加到自定义帧头中才能播放。

1.  获取裸流数据：

    如果码流使用了OGG封装格式，则需要先提取出其中的每帧的裸流数据。

2.  获取每帧裸流数据长度。
3.  添加OPUS自定义帧头的操作如[图1](#fig19187165774518)所示。

    **图 1**  添加OPUS自定义帧头示意图<a name="fig19187165774518"></a>  
    ![](figures/添加OPUS自定义帧头示意图.png "添加OPUS自定义帧头示意图")

    添加OPUS自定义帧头参考代码：

    ```
    void int_to_char(unsigned int i, unsigned char ch[4])
    {
        ch[0] = i>>24;
        ch[1] = (i>>16)&0xFF;
        ch[2] = (i>>8)&0xFF;
        ch[3] = i&0xFF;
    }
    void opus_add_header(unsigned char *input_data, int input_data_len, unsigned char *opus_data, int *opus_data_len) 
    { 
        int_to_char(input_data_len, opus_data);
        opus_data += 8;
        memcpy(opus_data, input_data, input_data_len);
        *opus_data_len = input_data_len + 8; 
        return;
    }
    ```

>![](public_sys-resources/icon-note.gif) **说明：** 
>解码需要正确配置MPP的OPUS解码器的采样率和通道数\(详见《音频组件 API参考》“ot\_adec\_attr\_opus”章节\)。

## 为什么使能VQE后会有高频部分缺失<a name="ZH-CN_TOPIC_0000001388631509"></a>

-   **[为什么使能VQE后会有高频部分缺失](#ZH-CN_TOPIC_0000001388711605)**  

### 为什么使能VQE后会有高频部分缺失<a name="ZH-CN_TOPIC_0000001388711605"></a>

【现象】

配置AI采样率\(AISampleRate\)为32kHz，使能VQE功能，配置VQE工作采样率\(VQEWorkSampleRate\)为16kHz；使能重采样功能，配置输出采样率\(ResOutSampleRate\)为48kHz，分析输出序列，发现8kHz以上高频部分缺失。

【分析】

VQE实际工作采样率仅支持8kHz和16kHz，考虑到客户需要，MPP在VQE封装了重采样层以支持8kHz到48kHz的任意标准采样率处理。当客户配置AISampleRate = 32kHz，VQEWorkSampleRate = 16kHz，ResOutSampleRate = 48kHz时，重采样层会先将数据由32kHz重采样到16kHz，经过VQE处理后，再由16kHz重采样到48kHz输出。流程如[图1](#fig1162284414169)所示。

**图 1**  VQE处理流程图<a name="fig1162284414169"></a>  
![](figures/VQE处理流程图.png "VQE处理流程图")

在进行重采样层：32kHz-\>16kHz时，造成了8kHz以上的高频部分缺失。

在当前应用场景中，输出序列的频段信息如下：

1.  不使能VQE，不使能重采样：按照AISampleRate/2输出信息频段。如配置AI采样率为48kHz，输出信息频段为0 – 24kHz。
2.  使能重采样，不使能VQE：取min\(AISampleRate, ResOutSampleRate\) /2 输出信息频段。如配置AI采样率16kHz，输出采样率32kHz，min\(AISampleRate, ResOutSampleRate\) = 16kHz，则输出信息频段为0 – 8kHz。
3.  使能VQE，不使能重采样：取min\(AISampleRate, VQEWorkSampleRate\) /2 输出信息频段。如配置AI采样率为32kHz，VQEWorkSampleRate为16kHz，min\(AISampleRate, VQEWorkSampleRate\) = 16kHz，则输出信息频段为0 – 8kHz。
4.  使能VQE，使能重采样：取min\(AISampleRate, VQEWorkSampleRate, ResOutSampleRate\) /2 输出信息频段。如配置AI采样率为32kHz，VQEWorkSampleRate为16kHz，重采样模块输出采样率为48kHz，则min\(AISampleRate, VQEWorkSampleRate, ResOutSampleRate\) = 16kHz，输出信息频段为0 – 8kHz。

>![](public_sys-resources/icon-note.gif) **说明：** 
>-   配置采样率后，输出信息频段为采样率的1/2。
>-   当前支持8kHz到48kHz标准采样率，分别为：8kHz，11.025kHz，12kHz，16kHz，22.05kHz，32kHz，44.1kHz，48kHz。
>-   AO处理流程类同AI处理流程。

## G726码流的pop音问题<a name="ZH-CN_TOPIC_0000001338271582"></a>

【现象】

在生成G726码流的过程中，反复销毁和创建编码通道，然后将获得的码流解码播放，发现存在pop音现象。

【分析】

G726协议编解码过程中需要使用到上一帧的历史信息作为预测编解码，这些历史信息在编解码每一帧的过程中不断更新，如果突然重启编码器，所有这些历史信息被复位，再次编码的时候用到了复位后的历史信息，导致与重置之前数据不衔接、有异常，解码时在重置编解码器的位置由于编码数据异常，从而会导致爆破音，用其他非MPP解码器解码也同样会出现pop音。对于需要依赖上一帧信息的编码协议，重置编解码器时，整个音频相关通路建议相应重置。

## 音频内置CODEC输出\(AO输出\)出现幅频响应异常<a name="ZH-CN_TOPIC_0000001388511565"></a>

【现象】

测试AUDIO CODEC（DAC）输出\(AO输出\)幅频响应，出现2KHz以上频段幅频响应严重衰减。

【分析】

这是由于AUDIO CODEC控制寄存器（参考芯片手册）的dacl\_deemph和dacr\_deemph位开启去加重导致的。去加重是相对于预加重而言的，是对预加重的修正，如果输入给AO通道是经过预加重的音频信号，那么开启去加重功能可以恢复到正常频响；如果输入给AO通道的音频信号没有预加重，此时dacl\_deemph和dacr\_deemph位开启去加重（不为00），就会对幅频响应产生影响。本次测试是在关闭VQE功能下测试的。测试时，输入给AO通道的数据没有预加重，而AUDIO CODEC控制寄存器的dacl\_deemph和dacr\_deemph位未关闭（都不为00），故出现此问题。

【解决】

在AI通道，AUDIO CODEC控制寄存器是没有开设预加重功能的，所以AUDIO CODEC控制寄存器的dacl\_deemph和dacr\_deemph位默认是需要关闭的，都配置为00。预加重和去加重功能是匹配成对出现的，使用时需要注意。

【注意事项】

如果AUDIO CODEC控制寄存器没有dacl\_deemph和dacr\_deemph位则表示不支持去加重功能，此时需按默认配置使用，不允许额外配置。

## 如何使用静态库以及静态库注册功能<a name="ZH-CN_TOPIC_0000001388631517"></a>

对于支持VQE静态库注册功能的芯片，如果需要使用静态库，需要做静态库注册，具体为根据实际应用场景选用所需的声音质量增强及重采样模块，再通过ss\_mpi\_audio\_register\_vqe\_mod接口向音频系统注册选定的模块，具体使用方法参见《MPP 媒体处理软件 V6.0 开发参考》“音频”章节。

对于支持AAC静态库注册功能的芯片，可根据实际应用场景选择是否使用SBRENC、SBRDEC模块。当使用EAAC或者EAACPLUS编解码类型时，须在注册编解码器之前进行SBRENC、SBRDEC功能模块的静态注册，具体使用方法参见《音频组件 API参考》。

## 加载内置ACODEC模块出现pop音的解决方法<a name="ZH-CN_TOPIC_0000001338271602"></a>

【现象】

在加载内置acodec模块时，单板的音频输出端存在pop音。

【分析】

以Hi3519DV500为例，其demo板功放的解mute操作在sys\_config模块中实现，对应函数为amp\_unmute\_pin\_mux，而内置acodec模块的加载顺序在sys\_config模块之后，因此在acodec模块加载时功放已解mute，从而导致pop音。

【解决】

以Hi3519DV500为例，将sys\_config模块中功放解mute的操作移至load3519dv500脚本中的insert\_audio操作之后。

## 如何对多声道的音频数据进行交织处理<a name="ZH-CN_TOPIC_0000001388631549"></a>

【现象】

MPP音频帧的不同声道数据地址是独立的，需要存放到同一个PCM文件。

【分析】

当音频的声道数多于一个时，音频数据的存放有两种格式，即交织的（interleave）和非交织的（non-interleave）。交织的是指同一个采样点的多声道数据依次放在一起；非交织的是指先放第一声道的所有采样点的数据，再放第二声道的所有采样点的数据，依次类推，直至全部声道存放完毕。

【解决】

以最常见的2声道为例，交织后的数据排布为L1/R1/L2/R2/…/Ln-1/Rn-1/Ln/Rn（L表示左声道，R表示右声道，数字表示第几个采样点）。

2声道音频数据交织的参考代码：

```
static td_void interleave_16bit(td_s16 *dest, td_s16 *src_left, td_s16 *src_right, td_u32 samples)
{
    td_u32 i;
 
    if ((dest == TD_NULL) || (src_left == TD_NULL) || (src_right == TD_NULL)) {
        return;
    }
 
    for (i = 0; i < samples; i++) {
        dest[2 * i] = *src_left; /* 2: 2chn */
        dest[2 * i + 1] = *src_right; /* 2: 2chn */
        src_left++;
        src_right++;
    }
}
```

## 如何对多声道的音频数据进行混音处理<a name="ZH-CN_TOPIC_0000001388631513"></a>

【现象】

多个声道的音频数据需要混音到单声道进行输出。

【分析】

当只有一个物理输出通道时，不同来源的声音要整合到同一个音轨进行播放。

【解决】

以最常见的2声道为例，可以考虑采用线性叠加的方式实现混音。需要注意的是，2声道线性叠加可能会导致溢出，可在混音前对左右声道分别进行限幅。

2声道音频数据混音的参考代码：

```
static td_void remix_16bit(td_s16 *dest, td_s16 *src_left, td_s16 *src_right, td_u32 samples)
{
    td_u32 i;
 
    if ((dest == TD_NULL) || (src_left == TD_NULL) || (src_right == TD_NULL)) {
        return;
    }
 
    for (i = 0; i < samples; i++) {
        dest[i] = (*src_left) + (*src_right);
        src_left++;
        src_right++;
    }
}
```

## AO播放出现pop音的解决方法<a name="ZH-CN_TOPIC_0000001388631525"></a>

【现象】

在往AO模块送音频帧的开始阶段，单板的音频输出端存在pop音。另外，在往AO模块送完音频帧之后，调节AO或者DAC的音量，单板的音频输出端也出现pop音。

【分析】

在往AO模块送音频帧时，最开始的采样点与之前最后一次的采样点的采样值差异较大，声音数据突变从而导致pop音。另外，在往AO模块送完音频帧之后，最后一次的采样点的采样值可能是较大的数值，此时调节后级的音量，也会出现声音数据突变从而导致pop音。

【解决】

在往AO模块送音频帧时，确保前1-2帧及最后1-2帧是静音数据或者是缓变的声音，即保证声音数据连续，且最后一个采样点是静音或者尽可能小的采样值。

## 音频时钟源被占用的解决方法<a name="ZH-CN_TOPIC_0000001388711669"></a>

【现象】

如果VO模块和音频使用同一个时钟源，在调整VO输出制式的时候，音频输入输出的声音出现变调或者断续等异常现象。

【分析】

在某些芯片上，VO模块和音频使用同一个时钟源，在调整VO输出制式的时候，会调整PLL的分频系数，从而影响到音频的时钟分频，导致音频的工作时钟或者输出时钟不正常。

【解决】

切换音频使用的时钟源，可通过ss\_mpi\_audio\_set\_mod\_param接口设置时钟源，使用方法请参考文档《MPP 媒体处理软件 V6.0 开发参考》中的“音频”章节。

## 音频AI与AO复用时钟功能的使用方法<a name="ZH-CN_TOPIC_0000001388711601"></a>

【现象】

在AI和AO对接内置codec，或者使用同一组I2S时钟管脚对接外置codec的输入输出时，需要设置AI与AO复用同一个时钟，此时要求二者的采样率保持一致。

【分析】

在AI和AO对接内置codec时，由于内置codec只有一组工作时钟，因此要求AI与AO复用同一个时钟。

在某些芯片上，由于I2S管脚资源有限，一般需要使用同一组I2S时钟管脚对接外置codec的输入输出，且以对接AO的时钟为基准，此时亦要求AI与AO复用同一个时钟。

此外，如果使用场景上要求AI与AO的时钟严格同步，即使二者对接的设备类型不一样，此时也要求AI与AO复用同一个时钟。

【解决】

在设置AI的设备属性时，clk\_share=1表示AI复用AO的时钟。需要注意的是，对于个别芯片，由于解决方案中的时钟选择已固定，clk\_share配置无效，详情请参考文档《MPP 媒体处理软件 V6.0 开发参考》中的“音频”章节。

## 如何调节音频录制时的音量<a name="ZH-CN_TOPIC_0000001843672277"></a>

不同类型输入设备有不同的音量调节方式。

-   当AI设备对接内置codec时，其音频输入通路如[图1](#fig83542318408)，可以通过OT\_ACODEC\_SET\_INPUT\_VOLUM接口调节内置codec的总输入音量，更多内置codec输入音量调节接口参考《MPP 媒体处理软件 V6.0 开发参考》的“音频”章节的“内置Audio Codec”小节。

    **图 1**  AI设备对接内置codec的音频输入通路<a name="fig83542318408"></a>  
    ![](figures/AI设备对接内置codec的音频输入通路.png "AI设备对接内置codec的音频输入通路")

-   当AI设备对接DMIC时，其音频输入通路如[图2](#fig5398205618411)，可以通过ss\_mpi\_ai\_set\_dmic\_gain接口调节内置DMIC的输入增益。

    **图 2**  AI设备对接DMIC的音频输入通路<a name="fig5398205618411"></a>  
    ![](figures/AI设备对接DMIC的音频输入通路.png "AI设备对接DMIC的音频输入通路")

-   当AI设备对接外置codec时，其音频输入通路如[图3](#fig3845182915452)，输入音量由外置codec进行调节。

    **图 3**  AI设备对接外置codec的音频输入通路<a name="fig3845182915452"></a>  
    ![](figures/AI设备对接外置codec的音频输入通路.png "AI设备对接外置codec的音频输入通路")

## 如何调节音频播放时的音量<a name="ZH-CN_TOPIC_0000001796993134"></a>

不同类型输出设备有不同的音量设置方式。

-   当AO设备对接内置codec时，其音频输出通路如[图1](#fig19696154495516)，可以通过ss\_mpi\_ao\_set\_volume接口设置AO设备的输出音量，OT\_ACODEC\_SET\_OUTPUT\_VOLUME接口设置内置codec输出音量，更多内置codec输出音量调节接口参考《MPP 媒体处理软件 V6.0 开发参考》的“音频”章节的内置Audio Codec小节。

    **图 1**  AO设备对接内置codec的音频输出通路<a name="fig19696154495516"></a>  
    ![](figures/AO设备对接内置codec的音频输出通路.png "AO设备对接内置codec的音频输出通路")

-   当AO设备对接内置HDMI时，其音频输出通路如[图2](#fig45814424576)，可以通过ss\_mpi\_ao\_set\_volume接口设置AO设备的输出音量。

    **图 2**  AO设备对接内置HDMI的音频输出通路<a name="fig45814424576"></a>  
    ![](figures/AO设备对接内置HDMI的音频输出通路.png "AO设备对接内置HDMI的音频输出通路")

-   当AO设备对接外置codec时，其音频输出通路如[图3](#fig39971132883)，可以通过ss\_mpi\_ao\_set\_volume接口设置AO设备的输出音量，外置codec输出音量由外置codec进行调节。

    **图 3**  AO对接外置codec的音频输出通路示意图<a name="fig39971132883"></a>  
    ![](figures/AO对接外置codec的音频输出通路示意图.png "AO对接外置codec的音频输出通路示意图")

# VO<a name="ZH-CN_TOPIC_0000001338111706"></a>

-   **[VO用户时序如何配置](#ZH-CN_TOPIC_0000001338271606)**  

-   **[切分割/画面切换](#ZH-CN_TOPIC_0000001388511525)**  

-   **[视频同步方案](#ZH-CN_TOPIC_0000001388791973)**  

-   **[开机画面平滑/非平滑过渡](#ZH-CN_TOPIC_0000001337952090)**  

-   **[数据透传](#ZH-CN_TOPIC_0000001388511533)**  

-   **[开机画面调试](#ZH-CN_TOPIC_0000001338111702)**  

-   **[不同场景下，销毁VDEC通道，VO显示差异说明](#ZH-CN_TOPIC_0000001605608128)**  

## VO用户时序如何配置<a name="ZH-CN_TOPIC_0000001338271606"></a>

-   **[时序结构配置](#ZH-CN_TOPIC_0000001338271598)**  

-   **[时钟大小配置](#ZH-CN_TOPIC_0000001338271638)**  

-   **[用户时序下MIPI\_TX接口](#ZH-CN_TOPIC_0000001388711641)**  

### 时序结构配置<a name="ZH-CN_TOPIC_0000001338271598"></a>

在ss\_mpi\_vo\_set\_pub\_attr接口中配置pub\_attr\> intf\_sync为OT\_VO\_OUT\_USER，然后配置sync\_info结构体。关于sync\_info结构体中各参数的解释如下：

```
typedef struct {
    td_bool syncm; /* RW; sync mode(0:timing,as BT.656; 1:signal,as LCD) */
    td_bool iop; /* RW; interlaced or progressive display(0:i; 1:p) */
    td_u8 intfb; /* RW; interlaced bit width while output */
 
    td_u16 vact; /* RW; vertical active area */
    td_u16 vbb; /* RW; vertical back blank porch */
    td_u16 vfb; /* RW; vertical front blank porch */
 
    td_u16 hact; /* RW; horizontal active area */
    td_u16 hbb; /* RW; horizontal back blank porch */
    td_u16 hfb; /* RW; horizontal front blank porch */
    td_u16 hmid; /* RW; bottom horizontal active area */
 
    td_u16 bvact; /* RW; bottom vertical active area */
    td_u16 bvbb; /* RW; bottom vertical back blank porch */
    td_u16 bvfb; /* RW; bottom vertical front blank porch */
 
    td_u16 hpw; /* RW; horizontal pulse width */
    td_u16 vpw; /* RW; vertical pulse width */
 
    td_bool idv; /* RW; inverse data valid of output */
    td_bool ihs; /* RW; inverse horizontal synchronization signal */
    td_bool ivs; /* RW; inverse vertical synchronization signal */
} ot_vo_sync_info;
```

各参数说明，如[表1](#_Ref469323123)所示。

**表 1**  参数说明

<a name="_Ref469323123"></a>
<table><thead align="left"><tr id="row2640mcpsimp"><th class="cellrowborder" valign="top" width="18%" id="mcps1.2.3.1.1"><p id="p2642mcpsimp"><a name="p2642mcpsimp"></a><a name="p2642mcpsimp"></a>参数名称</p>
</th>
<th class="cellrowborder" valign="top" width="82%" id="mcps1.2.3.1.2"><p id="p2644mcpsimp"><a name="p2644mcpsimp"></a><a name="p2644mcpsimp"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row2646mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2648mcpsimp"><a name="p2648mcpsimp"></a><a name="p2648mcpsimp"></a>syncm</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2650mcpsimp"><a name="p2650mcpsimp"></a><a name="p2650mcpsimp"></a>同步模式，LCD选择1，表示信号同步。</p>
</td>
</tr>
<tr id="row2651mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2653mcpsimp"><a name="p2653mcpsimp"></a><a name="p2653mcpsimp"></a>iop</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2655mcpsimp"><a name="p2655mcpsimp"></a><a name="p2655mcpsimp"></a>0为隔行，1为逐行，LCD一般配置1。</p>
</td>
</tr>
<tr id="row2656mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2658mcpsimp"><a name="p2658mcpsimp"></a><a name="p2658mcpsimp"></a>intfb</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2660mcpsimp"><a name="p2660mcpsimp"></a><a name="p2660mcpsimp"></a>无效参数，可以忽略。</p>
</td>
</tr>
<tr id="row2661mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2663mcpsimp"><a name="p2663mcpsimp"></a><a name="p2663mcpsimp"></a>vact</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2665mcpsimp"><a name="p2665mcpsimp"></a><a name="p2665mcpsimp"></a>垂直有效区，隔行输出时表示顶场垂直有效区。单位：行。</p>
</td>
</tr>
<tr id="row2666mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2668mcpsimp"><a name="p2668mcpsimp"></a><a name="p2668mcpsimp"></a>vbb</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2670mcpsimp"><a name="p2670mcpsimp"></a><a name="p2670mcpsimp"></a>垂直消隐后肩，隔行输出时表示顶场垂直消隐后肩。单位：行。</p>
</td>
</tr>
<tr id="row2671mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2673mcpsimp"><a name="p2673mcpsimp"></a><a name="p2673mcpsimp"></a>vfb</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2675mcpsimp"><a name="p2675mcpsimp"></a><a name="p2675mcpsimp"></a>垂直消隐前肩，隔行输出时表示顶场垂直消隐前肩。单位：行。</p>
</td>
</tr>
<tr id="row2676mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2678mcpsimp"><a name="p2678mcpsimp"></a><a name="p2678mcpsimp"></a>hact</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2680mcpsimp"><a name="p2680mcpsimp"></a><a name="p2680mcpsimp"></a>水平有效区。单位：像素。</p>
</td>
</tr>
<tr id="row2681mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2683mcpsimp"><a name="p2683mcpsimp"></a><a name="p2683mcpsimp"></a>hbb</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2685mcpsimp"><a name="p2685mcpsimp"></a><a name="p2685mcpsimp"></a>水平消隐后肩。单位：像素。</p>
</td>
</tr>
<tr id="row2686mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2688mcpsimp"><a name="p2688mcpsimp"></a><a name="p2688mcpsimp"></a>hfb</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2690mcpsimp"><a name="p2690mcpsimp"></a><a name="p2690mcpsimp"></a>水平消隐前肩。单位：像素。</p>
</td>
</tr>
<tr id="row2691mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2693mcpsimp"><a name="p2693mcpsimp"></a><a name="p2693mcpsimp"></a>hmid</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2695mcpsimp"><a name="p2695mcpsimp"></a><a name="p2695mcpsimp"></a>底场垂直同步有效像素值。</p>
</td>
</tr>
<tr id="row2696mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2698mcpsimp"><a name="p2698mcpsimp"></a><a name="p2698mcpsimp"></a>bvact</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2700mcpsimp"><a name="p2700mcpsimp"></a><a name="p2700mcpsimp"></a>底场垂直有效区，隔行时有效。单位：行。</p>
</td>
</tr>
<tr id="row2701mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2703mcpsimp"><a name="p2703mcpsimp"></a><a name="p2703mcpsimp"></a>bvbb</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2705mcpsimp"><a name="p2705mcpsimp"></a><a name="p2705mcpsimp"></a>底场垂直消隐后肩，隔行时有效。单位：行。</p>
</td>
</tr>
<tr id="row2706mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2708mcpsimp"><a name="p2708mcpsimp"></a><a name="p2708mcpsimp"></a>bvfb</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2710mcpsimp"><a name="p2710mcpsimp"></a><a name="p2710mcpsimp"></a>底场垂直消隐前肩，隔行时有效。单位：行。</p>
</td>
</tr>
<tr id="row2711mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2713mcpsimp"><a name="p2713mcpsimp"></a><a name="p2713mcpsimp"></a>hpw</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2715mcpsimp"><a name="p2715mcpsimp"></a><a name="p2715mcpsimp"></a>水平同步信号的宽度。单位：像素。</p>
</td>
</tr>
<tr id="row2716mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2718mcpsimp"><a name="p2718mcpsimp"></a><a name="p2718mcpsimp"></a>vpw</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2720mcpsimp"><a name="p2720mcpsimp"></a><a name="p2720mcpsimp"></a>垂直同步信号的宽度。单位：行。</p>
</td>
</tr>
<tr id="row2721mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2723mcpsimp"><a name="p2723mcpsimp"></a><a name="p2723mcpsimp"></a>idv</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2725mcpsimp"><a name="p2725mcpsimp"></a><a name="p2725mcpsimp"></a>数据有效信号的极性。配置0为高有效，配置1为低有效。</p>
</td>
</tr>
<tr id="row2726mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2728mcpsimp"><a name="p2728mcpsimp"></a><a name="p2728mcpsimp"></a>ihs</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2730mcpsimp"><a name="p2730mcpsimp"></a><a name="p2730mcpsimp"></a>水平有效信号的极性，配置0为高有效，配置1为低有效。</p>
</td>
</tr>
<tr id="row2731mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.3.1.1 "><p id="p2733mcpsimp"><a name="p2733mcpsimp"></a><a name="p2733mcpsimp"></a>ivs</p>
</td>
<td class="cellrowborder" valign="top" width="82%" headers="mcps1.2.3.1.2 "><p id="p2735mcpsimp"><a name="p2735mcpsimp"></a><a name="p2735mcpsimp"></a>垂直有效信号的极性，配置0为高有效，配置1为低有效。</p>
</td>
</tr>
</tbody>
</table>

下面以Hi3519DV500上配置384\*288P@25fps的用户时序为例，sync\_info的配置如下：

```
pub_attr->sync.info. syncm = 0;
pub_attr->sync.info. iop = 1;
pub_attr->sync.info. intfb = 0;
pub_attr->sync.info. vact = 288;
pub_attr->sync.info. vbb = 200;
pub_attr->sync.info. vfb = 112;
pub_attr->sync.info. hact = 384;
pub_attr->sync.info. hbb = 300;
pub_attr->sync.info. hfb = 216;
pub_attr->sync.info. hmid = 1;
pub_attr->sync.info. bvact = 1;
pub_attr->sync.info. bvbb = 1;
pub_attr->sync.info. bvfb = 1;
pub_attr->sync.info. hpw = 4;
pub_attr->sync.info. vpw = 5;
pub_attr->sync.info. idv = 0;
pub_attr->sync.info. ihs = 0;
pub_attr->sync.info. ivs = 0;
```

此时，VO的时钟配置应该为（384+300+216）\*（288+200+112）\*25=13500000，即VO的时钟应该配置为13.5M。

计算公式为：

（有效宽+水平后消隐+水平前消隐）\*（有效高+垂直后消隐+垂直前消隐）\*帧率=时钟。

### 时钟大小配置<a name="ZH-CN_TOPIC_0000001338271638"></a>

通过ss\_mpi\_vo\_set\_user\_sync\_info接口来配置用户时序的时钟、分频比等信息。

具体的接口使用方法请参考文档《MPP 媒体处理软件 V6.0 开发参考》中的“视频输出”章节。

### 用户时序下MIPI\_TX接口<a name="ZH-CN_TOPIC_0000001388711641"></a>

MIPI\_TX没有用户时序的说法，无论VO设置为用户时序还是通过枚举选择了某个时序，MIPI\_TX接口都需要按照VO的时序结构，填充MIPI\_TX中combo\_dev\_cfg\_t结构体的对应成员。

## 切分割/画面切换<a name="ZH-CN_TOPIC_0000001388511525"></a>

-   **[通道属性发生变化](#ZH-CN_TOPIC_0000001388511577)**  

-   **[建议的实现方式](#ZH-CN_TOPIC_0000001338271642)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001525926632)**  

### 通道属性发生变化<a name="ZH-CN_TOPIC_0000001388511577"></a>

切分割/画面切换：通道在显示状态下，其显示位置和大小发生变化。

### 建议的实现方式<a name="ZH-CN_TOPIC_0000001338271642"></a>

通道已经使能或显示的状态下，凡涉及到修改该通道属性（调用ss\_mpi\_vo\_set\_chn\_attr）（假设通道号为chn-x），建议按照以下步骤完成：

1.  设置通道所在层批处理begin（ss\_mpi\_vo\_batch\_begin）
2.  隐藏所有通道（ss\_mpi\_vo\_hide\_chn）
3.  设置目标通道chn-x （可以是多个通道）的通道属性（ss\_mpi\_vo\_set\_chn\_attr）
4.  显示所有通道（ss\_mpi\_vo\_show\_chn）
5.  设置通道所在层批处理end（ss\_mpi\_vo\_batch\_end）

可参考流程：

```
/*
* n --> m : change n chns to m chns.
* 设置目标通道chn-0,chn-1,…,chn-m的通道属性
*/
set_chn_m_attr(void)
{
    /* batch begin  */
    ret = ot_mpi_vo_batch_begin(0);
    if (TD_SUCCESS != ret) {
        sample_prt("ot_mpi_vo_batch_begin(0) failed!\n");
    }
    /* hide all n chns */
    for (i = 0; i < n; i++) {
        ret = ot_mpi_vo_hide_chn(0, i);
        if (TD_SUCCESS != ret) {
            sample_prt("ot_mpi_vo_hide_chn(0,%d) failed!\n", i);
        }
    }
    /* change all m chns’s attr */
    for (j = 0; j < m; j++) {
        ret = ot_mpi_vo_set_chn_attr(0, j, &chn_attr);
        if (TD_SUCCESS != ret) {
            sample_prt("ot_mpi_vo_set_chn_attr(0,%d) failed!\n", j);
        }
    }
    /* show all m chns*/
    for (i = 0; i < m; i++) {
        s32Ret = ot_mpi_vo_show_chn(0, i);
        if (TD_SUCCESS != s32Ret) {
            sample_prt("ot_mpi_vo_show_chn(0,%d) failed!\n", i);
        }
    }
    /* batch end */
    s32Ret = ot_mpi_vo_batch_end(0);
    if (TD_SUCCESS != s32Ret) {
        sample_prt("ot_mpi_vo_batch_end(0) failed!\n");
    }
}
```

### 注意事项<a name="ZH-CN_TOPIC_0000001525926632"></a>

-   切分割/画面切换时建议使用批处理进行操作。
-   不使用批处理时，需严格按照[建议的实现方式](#ZH-CN_TOPIC_0000001338271642)中步骤2\~步骤4进行操作，即设置完所有通道的通道属性之后，再统一显示所有通道。否则已显示通道会占用显示VB，导致其他通道在设置通道属性时无法重新分配显示VB，最终出现画面卡住。

## 视频同步方案<a name="ZH-CN_TOPIC_0000001388791973"></a>

视频同步是指一个芯片的不同VO设备或者不同芯片的VO设备实现视频同步输出。视频同步场景一般是多路切分的解码经过VPSS再送给多个VO设备进行拼接，为了保证拼接效果，需要对各VO设备进行视频同步操作。

-   **[实现原理](#ZH-CN_TOPIC_0000001338271646)**  

### 实现原理<a name="ZH-CN_TOPIC_0000001338271646"></a>

视频同步方案的基本实现原理是保证对VO发送视频帧的同步以及VO输出时钟的同步。

-   时钟同步：

    通过模块参数dev\_clk\_ext\_en控制，在系统初始化之前置此模块参数为1（默认为0），代表VO设备的接口时钟由用户自己配置，在业务启动后，用户可以采用关各VO设备时钟再开时钟的方式保证各设备时钟的同步输出。

-   发送帧同步：

    ot\_user驱动提供了对VO设备中断的响应函数，用户可以藉此设置监听响应机制，等到中断上报后再对VO设备做发送视频帧操作，用户可在此基础上自行增加一些同步发送帧机制。

-   设备开关：

    在时钟同步的基础上增加了对设备开关的外部调用函数ot\_vo\_enable\_dev\_export / ot\_vo\_disable\_dev\_export（需要保证接口时钟开启的时候进行操作），实现对各设备的同时显示和关闭。

调用者应有的声明格式：

-   extern td\_void ot\_vo\_enable\_dev\_export \(ot\_vo\_dev dev\);
-   extern td\_void ot\_vo\_disable\_dev\_export \(ot\_vo\_dev dev\);

## 开机画面平滑/非平滑过渡<a name="ZH-CN_TOPIC_0000001337952090"></a>

平滑过渡是指开机画面平滑地切换至业务画面，期间不关闭VO以及MIPITX、BT1120、HDMI、VGA、CVBS等接口的显示输出，画面过渡流畅，不黑屏，信号不中断，否则称切换过程为非平滑过渡。

-   开机画面：进入uboot后，使用开机画面命令或相关函数启动的画面。
-   业务画面：进入内核后，使用VO的MPI接口启动的画面。

-   **[操作步骤](#ZH-CN_TOPIC_0000001388631545)**  

### 操作步骤<a name="ZH-CN_TOPIC_0000001388631545"></a>

平滑过渡要求业务画面继续沿用开机画面下设置的设备号、接口类型和时序类型，操作步骤如下（以下步骤中接口类型相关的操作根据具体情况选择）：

1.  进入uboot界面，启动开机画面进行显示。
2.  进入内核界面，根据不同的接口可能有不同的操作：

    1.  操作MIPI\_TX：加载ko时设置平滑过渡模块参数g\_smooth 为1：insmod ot\_mipi\_tx.ko g\_smooth=1；
    2.  操作VO：使用ss\_mpi\_vo\_set\_pub\_attr设置设备属性，设备号dev、背景色bg\_color、接口类型intf\_type、时序类型intf\_sync设置、用户时序信息sync\_info（用户时序时有效）与开机画面一致；使用ss\_mpi\_vo\_enable使能设备；开机画面是用户时序时，注意业务画面不要使用ss\_mpi\_vo\_set\_user\_sync\_info配置时钟相关的参数（或者配成一样的时钟参数），这样，业务画面就会直接沿用开机画面的时钟配置，否则，如果ss\_mpi\_vo\_set\_user\_sync\_info配置了不同的时钟参数生效可能导致显示异常；
    3.  操作HDMI：正常开启HDMI的流程中去掉设置hdmi属性ss\_mpi\_hdmi\_set\_attr）的部分，这样做是为了使有开机画面情况下的内核操作步骤与无开机画面情况下的内核操作步骤能够尽量归一化；或者无任何HDMI操作，这样做切换将会更加的流畅；可根据实际需要进行选择；
    4.  操作MIPI\_TX：无任何MIPI\_TX操作；

    **预期效果**：视频层开机画面不再显示，图形层开机画面继续显示，未被视频层和图形层覆盖的区域将显示VO设备背景色（直通时显示开机画面背景色，非直通时显示业务画面背景色）。

3.  操作视频层：设置并使能视频层、通道；
4.  操作图形层：使用open操作文件/dev/fbn。

    **预期效果**：显示视频层业务画面，显示图形层业务画面，未被视频层和图形层覆盖的区域将显示VO设备背景色（直通时显示开机画面背景色，非直通时显示业务画面背景色）。

5.  按一般流程关闭业务画面。

非平滑过渡不要求业务画面继续沿用开机画面下设置的设备号、接口类型和时序，操作步骤如下（以下步骤中接口类型相关的操作根据具体情况选择）：

1.  进入uboot界面，启动开机画面显示。
2.  进入内核界面，根据不同的接口可能有不同的操作：

    1.  操作MIPI\_TX: 加载ko时设置平滑过渡模块参数g\_smooth 为0：insmod ot\_mipi\_tx.ko g\_smooth=0;
    2.  操作HDMI：调用HDMI相关接口ss\_mpi\_hdmi\_init，ss\_mpi\_hdmi\_open，ss\_mpi\_hdmi\_set\_attr，ss\_mpi\_hdmi\_start，ss\_mpi\_hdmi\_stop、ss\_mpi\_hdmi\_close、ss\_mpi\_hdmi\_deinit禁用HDMI；
    3.  操作MIPI\_TX：使用open打开文件/dev/ot\_mipi\_tx，然后调用OT\_MIPI\_TX\_DISABLE接口禁用MIPI\_TX设备；
    4.  操作VO：使用ss\_mpi\_vo\_set\_pub\_attr设置设备属性，设备号dev、背景色bg\_color、接口类型intf\_type、时序类型intf\_sync设置、用户时序信息sync\_info（用户时序时有效）与开机画面一致；调用接口ss\_mpi\_vo\_disable禁用VO设备；

    **预期效果**：开机画面停止显示或信号中断。

3.  使用ss\_mpi\_vo\_set\_pub\_attr设置新的设备属性，使用ss\_mpi\_vo\_enable使能设备；调用HDMI的接口ss\_mpi\_hdmi\_init，ss\_mpi\_hdmi\_open，ss\_mpi\_hdmi\_set\_attr，ss\_mpi\_hdmi\_start，设置并使能HDMI；调用MIPI\_TX的接口OT\_MIPI\_TX\_SET\_DEV\_CFG，OT\_MIPI\_TX\_SET\_CMD，OT\_MIPI\_TX\_ENABLE，设置并使能MIPI\_TX。

    **预期效果**：视频层开机画面不再显示，图形层开机画面继续显示，未被视频层和图形层覆盖的区域将显示VO设备背景色（直通时显示开机画面背景色，非直通时显示业务画面背景色）。

4.  操作视频层：设置并使能视频层、通道；
5.  操作图形层：使用open操作文件/dev/fbn，以关闭并另起图形层画面。
6.  按一般流程关闭业务画面。

## 数据透传<a name="ZH-CN_TOPIC_0000001388511533"></a>

数据透传是指输入VO的数据与VO输出的数据保持不变，使用VO提供的视频接口如MIPI、BT.1120可实现数据透传（以下简称“透传接口”）。数据透传场景中VO称为发送端，连接到透传接口的另一端称为接收端，透传场景设置步骤如下：

1.  设置VO输出接口为透传接口，调用ss\_mpi\_vo\_set\_dev\_param打开VO数据透传功能，按一般流程启动VO。
2.  根据VO接口类型，匹配设置接收端接口类型，如VO设置为BT.1120接口输出，则接收端设备需按照BT.1120接口进行配置，然后按一般流程启动接收端。

-   **[BT.1120](#ZH-CN_TOPIC_0000001337952046)**  

-   **[MIPI\_TX RAW16BIT格式透传](#ZH-CN_TOPIC_0000001338271590)**  

-   **[MIPI\_TX YVU422 SEMIPLANAR格式透传](#ZH-CN_TOPIC_0000001388791949)**  

### BT.1120<a name="ZH-CN_TOPIC_0000001337952046"></a>

发送端VO的BT.1120配置可参考《MPP 媒体处理软件 V6.0 开发参考》“视频输出”章节。

接收端VI的BT.1120参考“[VI YUV时序配置](#ZH-CN_TOPIC_0000001338111698)”中的“BT.1120”小节。

### MIPI\_TX RAW16BIT格式透传<a name="ZH-CN_TOPIC_0000001338271590"></a>

发送端VO的MIPI\_TX配置可参考《MPP 媒体处理软件 V6.0 开发参考》“视频输出”章节。

发送端MIPI\_TX配置示例如下（以1920x1080分辨率为例）：

```
// mipi_tx
combo_dev_cfg_t mipi_tx_combo_dev_cfg = {
    .devno = 0,
    .lane_id = {
        0, 1, 2, 3,
    },
    .out_mode      = OUT_MODE_CSI,
    .video_mode    = BURST_MODE,
    .out_format    = OUT_FORMAT_RAW_16BIT,
    .sync_info     = {
        .hpw = 44 ,
        .hbp = 148 ,
        .hact = 1920,
        .hfp = 88,
        .vpw = 5 ,
        .vbp = 36,
        .vact = 1080,
        .vfp = 4,
    },
    .phy_data_rate = tx_phy_data_rate,
    .pixel_clk     = tx_pixel_clk,
};
```

对应的MIPI\_RX配置如下（以1920x1080分辨率为例）：

```
// mipi rx ext data (使用OT_MIPI_SET_EXT_DATA_TYPE接口设置)
vi_mipi_ext_data_attr ext_data_attr = 
{
    .ext_data_bit_width[0] = 16,
    .ext_data_bit_width[1] = 16,
    .ext_data_bit_width[2] = 16,
    .ext_data_type[0] = 0x2E,
    .ext_data_type[1] = 0x2E,
    .ext_data_type[2] = 0x2E,
};
 
// mipi_rx
combo_dev_attr_t mipi_rx_combo_dev_cfg =
{
    .devno = 0,
    .input_mode = INPUT_MODE_MIPI,
    .data_rate = MIPI_DATA_RATE_X1,
    .img_rect = {0, 0, 1920, 1080},
 
    {
        .mipi_attr =
        {
            DATA_TYPE_RAW_16BIT,
            OT_MIPI_WDR_MODE_NONE,
            {0, 1, 2, 3, -1, -1, -1, -1}
        }
    }
};
```

### MIPI\_TX YVU422 SEMIPLANAR格式透传<a name="ZH-CN_TOPIC_0000001388791949"></a>

发送端VO的MIPI\_TX配置可参考《MPP 媒体处理软件 V6.0 开发参考》“视频输出”章节。

发送端MIPI\_TX配置示例如下（以1920x1080分辨率为例）：

```
// mipi_tx
combo_dev_cfg_t mipi_tx_combo_dev_cfg = {
    .devno = 0,
    .lane_id = {
        0, 1, 2, 3,
    },
    .out_mode      = OUT_MODE_CSI,
    .video_mode    = BURST_MODE,
    .out_format    = OUT_FORMAT_YUV422_8BIT,
    .sync_info     = {
        .hsa_pixels = 44 ,
        .hbp_pixels = 148 ,
        .hact_pixels = 1920,
        .hfp_pixels = 88,
        .vsa_lines = 5 ,
        .vbp_lines = 36,
        .vact_lines = 1080,
        .vfp_lines = 4,
    },
    .phy_data_rate = tx_phy_data_rate, /* 2259 */
    .pixel_clk     = tx_pixel_clk, /* 148500 */
};
```

对应的MIPI\_RX和VI设备配置如下（以1920x1080分辨率为例）：

```
// mipi_rx
combo_dev_attr_t mipi_rx_combo_dev_cfg =
{
    .devno = 0,
    .input_mode = INPUT_MODE_MIPI,
    .data_rate = MIPI_DATA_RATE_X1,
    .img_rect = {0, 0, 1920, 1080},
 
    {
        .mipi_attr =
        {
            DATA_TYPE_YUV422_8BIT,
            OT_MIPI_WDR_MODE_NONE,
            {0, 1, 2, 3, -1, -1, -1, -1}
        }
    }
};
 
// vi设备
static ot_vi_dev_attr g_mipi_yuv422_dev_attr = {
    /* 接口模式 */
    .intf_mode = OT_VI_INTF_MODE_MIPI_YUV422,
 
    /* 1、2、4路工作模式, 无效参数 */
    .work_mode = OT_VI_WORK_MODE_MULTIPLEX_1,
 
    /* mask分量 */
    .component_mask = {0xFF000000,    0x3FC000},
 
         /* 逐行/隔行，不支持隔行 */
         .scan_mode = OT_VI_SCAN_PROGRESSIVE,
 
    /* ad chn id, 无效参数 */
    .ad_chn_id = {-1, -1, -1, -1},
 
    /* data seq */
    .data_seq = OT_VI_DATA_SEQ_UVUV,
 
    /* 时序同步配置 */
    .sync_cfg = {
        .vsync           = OT_VI_VSYNC_PULSE,
        .vsync_neg       = OT_VI_VSYNC_NEG_LOW,
        .hsync           = OT_VI_HSYNC_VALID_SIG,
        .hsync_neg       = OT_VI_HSYNC_NEG_HIGH,
        .vsync_valid     = OT_VI_VSYNC_VALID_SIG,
        .vsync_valid_neg = OT_VI_VSYNC_VALID_NEG_HIGH,
        .timing_blank    = {
            /* hsync_hfb    hsync_act    hsync_hhb */
               0,           0,        0,
            /* vsync0_vhb   vsync0_act   vsync0_hhb */
               0,           0,         0,
            /* vsync1_vhb   vsync1_act   vsync1_hhb */
               0,           0,           0
        }
    },
 
    /* data type */
    .data_type = OT_VI_DATA_TYPE_YUV,
 
    /* data reverse */
    .data_reverse = TD_FALSE,
 
    /* input size */
    .in_size = {1920, 1080},
 
    /* data rate */
    .data_rate = OT_DATA_RATE_X1,
};
```

## 开机画面调试<a name="ZH-CN_TOPIC_0000001338111702"></a>

-   **[tftp使用注意事项](#ZH-CN_TOPIC_0000001337952054)**  

### tftp使用注意事项<a name="ZH-CN_TOPIC_0000001337952054"></a>

在uboot中调试使用startvl，startgx命令调试开机画面时，可能用到tftp命令，tftp命令使用示例如下所示：

```
# tftp 0x40000000 demo.jpg
```

通过tftp命令只能将文件下载到DDR前512MB的地址空间，第一个参数只能是DDR前512MB地址空间，即\[ddr\_start\_addr, ddr\_start\_addr + 0x20000000 – 1\]，ddr\_start\_addr表示DDR起始地址。

如果需要把文件加载到512M以上的地址空间，则可以先通过tftp命令将文件下载到512MB以内的地址空间，再通过cp.b命令将文件拷贝到512MB以上的地址空间，cp.b命令使用示例如下：

```
# cp.b 0x40000000 0x60000000 0x100
```

上述cp.b命令中，第一个参数为源地址，第二个参数为目的地址，第三个参数为长度。

## 不同场景下，销毁VDEC通道，VO显示差异说明<a name="ZH-CN_TOPIC_0000001605608128"></a>

-   场景1：VDEC-VO（VDEC系统绑定VO），销毁VDEC通道时，VO显示为背景色；
-   场景2：VDEC-VPSS-VO（VDEC系统绑定VPSS，VPSS系统绑定VO），销毁VDEC通道时，VO显示为最后一帧图像。

原因为在私有VB模式下，销毁VDEC通道或解绑定VDEC与后级模块时，VDEC会主动回收私有VB，造成：

-   场景1的VO无输入图像而显示背景色；
-   场景2的VO可继续使用VPSS输出的VB而显示最后一帧。

# VENC<a name="ZH-CN_TOPIC_0000001388791981"></a>

-   **[JPEG量化表配置注意事项](#ZH-CN_TOPIC_0000001337952082)**  

-   **[JPEG发灰发蒙问题](#ZH-CN_TOPIC_0000001338431586)**  

-   **[P帧帧内刷新功能会有较明显的画面滚动效果](#ZH-CN_TOPIC_0000001338431566)**  

-   **[质量均衡如何使用](#ZH-CN_TOPIC_0000001447020217)**  

-   **[不同增帧模式\(OT\_VENC\_DUPLICATE\_FRAME\_STRATEGE\_RECODE/OT\_VENC\_DUPLICATE\_FRAME\_STRATEGE\_COPY\)下如何配置GOP大小和帧率控制](#ZH-CN_TOPIC_0000002105183717)**  

-   **[SVAC3.0 CRR 获取码流后如何判断I帧P帧类型](#ZH-CN_TOPIC_0000002058027010)**  

-   **[SVAC3.0 CRR编码场景约束说明](#ZH-CN_TOPIC_0000001953547185)**  

-   **[SVAC3.0 SmartCRR+切片 码率节省适用场景说明](#ZH-CN_TOPIC_0000002028644797)**  

-   **[H.264 低照光线渐变场景图像两侧模糊问题](#ZH-CN_TOPIC_0000002058005832)**  

-   **[H.264 在光线变化场景出现水波纹现象](#ZH-CN_TOPIC_0000002057847520)**  

-   **[Hi3511CV100 SVAC3.0 前景改善策略](#ZH-CN_TOPIC_0000002369573050)**  

-   **[Hi3511CV100 SVAC3.0 预滤波编码使用说明](#ZH-CN_TOPIC_0000002369413178)**  

-   **[低码率复杂场景质量均衡自适应说明](#ZH-CN_TOPIC_0000002492489534)**  

-   **[SVAC3.0 语义分割功能注意事项](#ZH-CN_TOPIC_0000002524609245)**  

## JPEG量化表配置注意事项<a name="ZH-CN_TOPIC_0000001337952082"></a>

目前的JPEG编码，如果配置的qfactor过低，会导致编码出来的JPEG图片出现偏色等现象，原因是色度的量化步长过大。用户可以通过调用ss\_mpi\_venc\_set\_jpeg\_param 接口修改色度的量化表，限制色度的量化步长，避免偏色等现象。具体的qfactor与量化表的关系请见RFC2435标准。修改色度的量化表有可能会导致JPEG图片容量变大，用户需要权衡图像质量和JPEG图像容量。

## JPEG发灰发蒙问题<a name="ZH-CN_TOPIC_0000001338431586"></a>

**具体表现**：与视频对比，JPEG图像发蒙，通透性不好。

**原因分析**：这是由于不同显示器或不同码流分析工具显示的差别导致的。有些分析工具在解析H.265或H.264视频码流时无法解析vui\_parameters\_present\_flag语法元素，导致人眼观看视频码流和YUV源时对比度不同。进而在对比视频码流和JPEG编码图片时，人眼感官两者清晰度不同，错误的判断JPEG图像效果有问题，发灰发蒙，其实JPEG编码后结果和原始YUV整体清晰度其实是保持一致的。

**解决方法**：

以MPC码流播放软件为例，修改播放软件配置，使视频录像的对比度与JPEG的对比度在人眼视觉上基本相当。

1.  将播放-\>滤镜-\>LAV Video Decoder\(internal\)-\>Hardware Decoder to use配置成None；

    ![](figures/zh-cn_image_0000001338431674.png)

    ![](figures/zh-cn_image_0000001388792077.png)

1.  查看-\>渲染器设置-\>输出范围设置为0\~255；

    ![](figures/zh-cn_image_0000001388711717.png)

2.  选项-\>回放-\>输出-\>DirectShow设置为VMR-9\(未渲染\)；

    ![](figures/zh-cn_image_0000001338271702.png)

3.  关闭播放器再重新打开码流。

## P帧帧内刷新功能会有较明显的画面滚动效果<a name="ZH-CN_TOPIC_0000001338431566"></a>

**具体表现**：在P帧开启Intra Refresh功能，画面会出现较明显的滚动效果，面对纹理较多的场景更为明显。

**原因分析**：这个算法设计背景：I帧可能会带来带宽的突然增大，也可能会带来严重的呼吸效应，为消除这一部分的影响，将不再插I帧，而是在后续的P帧刷新一定行数的I块，但是I块和P块参考原理是不同的，I块是空域参考而P块是时域参考，由于参考的不连续性，会导致在一些场景下出现滚动效果。

**解决方法**:

1.  找到背景非常平滑的场景；
2.  提升码率并同时调节refresh\_num参数，具体调整到多少需要根据场景进行尝试。

## 质量均衡如何使用<a name="ZH-CN_TOPIC_0000001447020217"></a>

在ss\_mpi\_venc\_set\_quality\_balance接口中配置quality\_balance结构体，结构体各个参数的描述如下：

```
typedef struct {
    td_bool enable;
    td_bool level_adaptive_en;
    td_u32 interval;
    td_u32 target_ratio;
    td_s32 ratio_offset_i;
    td_s32 ratio_offset_p; 
    td_u32 quality_switch;
    td_u8 threshold[OT_VENC_MAX_QUALITY_BALANCE_NUM];
    td_u8 level[OT_VENC_MAX_QUALITY_BALANCE_NUM];
} ot_venc_quality_balance;
```

各个参数说明如下所示：

<a name="table0476942134415"></a>
<table><thead align="left"><tr id="row54761242114416"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p147684210448"><a name="p147684210448"></a><a name="p147684210448"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p id="p1347674244416"><a name="p1347674244416"></a><a name="p1347674244416"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row11476164215449"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p013342812478"><a name="p013342812478"></a><a name="p013342812478"></a>enable</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p726mcpsimp"><a name="p726mcpsimp"></a><a name="p726mcpsimp"></a>标识质量均衡是否使能</p>
<p id="p12690mcpsimp"><a name="p12690mcpsimp"></a><a name="p12690mcpsimp"></a>取值范围：[0, 1]。</p>
<p id="p12691mcpsimp"><a name="p12691mcpsimp"></a><a name="p12691mcpsimp"></a>默认值：0。</p>
</td>
</tr>
<tr id="row12755103516509"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p14756113512505"><a name="p14756113512505"></a><a name="p14756113512505"></a>level_adaptive_en</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p187561635125015"><a name="p187561635125015"></a><a name="p187561635125015"></a>qp_level自适应是否使能</p>
<p id="p1424516765210"><a name="p1424516765210"></a><a name="p1424516765210"></a>0：手动设置target_ratio</p>
<p id="p478013259521"><a name="p478013259521"></a><a name="p478013259521"></a>1：不需要设置target_ratio，内部自适应配置</p>
<p id="p891517410527"><a name="p891517410527"></a><a name="p891517410527"></a>取值范围：[0, 1]。</p>
<p id="p159154417523"><a name="p159154417523"></a><a name="p159154417523"></a>默认值：0。</p>
</td>
</tr>
<tr id="row5476124254410"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p1043816369474"><a name="p1043816369474"></a><a name="p1043816369474"></a>interval</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p994342715117"><a name="p994342715117"></a><a name="p994342715117"></a>多少帧间隔进行一次质量均衡调节。</p>
<p id="p96731343104519"><a name="p96731343104519"></a><a name="p96731343104519"></a>取值范围：[0, 30]。</p>
<p id="p0673143124520"><a name="p0673143124520"></a><a name="p0673143124520"></a>默认值：5。</p>
</td>
</tr>
<tr id="row3579182016449"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p1358020204448"><a name="p1358020204448"></a><a name="p1358020204448"></a>target_ratio</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p44571112165414"><a name="p44571112165414"></a><a name="p44571112165414"></a>质量均衡调节阈值，大于阈值选择使用质量均衡门限thr前一段门限调节，小于阈值选择使用质量均衡门限thr后一段门限调节。</p>
<p id="p6381114554516"><a name="p6381114554516"></a><a name="p6381114554516"></a>取值范围：[0, 127]。</p>
<p id="p173818457452"><a name="p173818457452"></a><a name="p173818457452"></a>默认值：45。</p>
</td>
</tr>
<tr id="row66431716482"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p13747151210447"><a name="p13747151210447"></a><a name="p13747151210447"></a>ratio_offset_i</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p17270202984417"><a name="p17270202984417"></a><a name="p17270202984417"></a>自适应模式下I帧target_ratio的偏移量。在码控平稳情况下，值越小，I帧图像质量越好。注意：target_ratio+ ratio_offset_i需要clip [0, 127]</p>
<p id="p142701729124419"><a name="p142701729124419"></a><a name="p142701729124419"></a>取值范围：[-127, 127]。</p>
<p id="p1327016292447"><a name="p1327016292447"></a><a name="p1327016292447"></a>默认值：0。</p>
</td>
</tr>
<tr id="row1174618624811"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p630712014415"><a name="p630712014415"></a><a name="p630712014415"></a>ratio_offset_p</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1441714474443"><a name="p1441714474443"></a><a name="p1441714474443"></a>自适应模式下P帧target_ratio的偏移量。在码控平稳情况下，值越小，P帧图像质量越好。注意：target_ratio+ ratio_offset_p需要clip [0, 127]</p>
<p id="p7417104720448"><a name="p7417104720448"></a><a name="p7417104720448"></a>取值范围：[-127, 127]。</p>
<p id="p11417174794414"><a name="p11417174794414"></a><a name="p11417174794414"></a>默认值：0。</p>
</td>
</tr>
<tr id="row131669212454"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p116652144514"><a name="p116652144514"></a><a name="p116652144514"></a>quality_switch</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p42821858134913"><a name="p42821858134913"></a><a name="p42821858134913"></a>用于选择thr的下标，通过下标分两段数组，前面这一段减qp，后面这一段加qp</p>
<p id="p1326010478458"><a name="p1326010478458"></a><a name="p1326010478458"></a>取值范围：[0, 7]。</p>
<p id="p142601478454"><a name="p142601478454"></a><a name="p142601478454"></a>默认值：4。</p>
</td>
</tr>
<tr id="row202389297448"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p1323842934418"><a name="p1323842934418"></a><a name="p1323842934418"></a>threshold</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p032202564218"><a name="p032202564218"></a><a name="p032202564218"></a>质量均衡调节门限，通过quality_switch确定下标分前后两段，每一段的值都是递增， 实际质量均衡值减去target_ratio，正数时选择前一段，负数选择后一段。</p>
<p id="p8691184910453"><a name="p8691184910453"></a><a name="p8691184910453"></a>取值范围：[0, 255]。</p>
<p id="p6365752124217"><a name="p6365752124217"></a><a name="p6365752124217"></a>默认值[0,0,0,7,19,13,13,26]。</p>
</td>
</tr>
<tr id="row1823832994417"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p19238162919449"><a name="p19238162919449"></a><a name="p19238162919449"></a>level</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p1934183524213"><a name="p1934183524213"></a><a name="p1934183524213"></a>调节qp的幅度</p>
<p id="p44565511451"><a name="p44565511451"></a><a name="p44565511451"></a>取值范围：[0, 15]。</p>
<p id="p1992819280439"><a name="p1992819280439"></a><a name="p1992819280439"></a>默认值[1,1,1,1,1,1,1,1]。</p>
</td>
</tr>
</tbody>
</table>

主要参数使用说明：

-   level\_adaptive\_en：qp\_level自适应是否使能，当level\_adaptive\_en为1时内部开启自适应生成target\_ratio，用户无需配置target\_ratio。当level\_adaptive\_en为0时需要用户自行配置target\_ratio。
-   threshold\[OT\_VENC\_MAX\_QUALITY\_BALANCE\_NUM\]，level\[OT\_VENC\_MAX\_QUALITY\_BALANCE\_NUM\]：threshold为衡量宏块复杂度的一组阈值，这组阈值通过quality\_switch分割成两段，每段都是从小到大的顺序依次排列，每个阈值的取值范围为\[0,255\]。这组阈值用于在进行宏块级码率控制时，根据图像复杂度对每个宏块的Qp进行适当的调整。对于H.264/H.265协议，宏块级码率控制既有加QP，也有减QP，quality\_switch决定这组阈值的数组下标，前一段做减QP，后一段做加QP，加减幅度由level控制。level为qp调节幅度的一组参数，这组参数控制QP加减幅度，每个参数的取值范围为\[0,15\]。加减幅度的数组长度由quality\_switch控制，quality\_switch为level和threshold的数组下标。假设quality\_switch为4，target\_ratio为45，threshold为\[0,0,0,7,19,13,13,26\]，被quality\_switch分成两段\[0,0,0,7,19\]和\[13,13,26\]，level为\[1,1,1,1,1,1,1,1\]，被quality\_switch分成两段\[1,1,1,1,1\]和\[1,1,1\]。C表示当前宏块的复杂度且为60，60-45=15，15为正数，落在减QP段即threshold为\[0,0,0,7,19\],15大于前四个数，因此对应减去level前四个数之和1+1+1+1=4，此时宏块QP减4。C为30时，30-45=-15，-15为负数，落在加QP段即threshold为\[13,13,26\]，-15的绝对值为15小于26，大于前两个数，因此对应加去level前两个数之和1+1=2，此时宏块QP加2。

## 不同增帧模式\(OT\_VENC\_DUPLICATE\_FRAME\_STRATEGE\_RECODE/OT\_VENC\_DUPLICATE\_FRAME\_STRATEGE\_COPY\)下如何配置GOP大小和帧率控制<a name="ZH-CN_TOPIC_0000002105183717"></a>

以实际帧率20，目标帧率30为例进行说明。为方便两种策略说明，OT\_VENC\_DUPLICATE\_FRAME\_STRATEGE\_RECODE简称为YUV重编增帧，OT\_VENC\_DUPLICATE\_FRAME\_STRATEGE\_COPY简称为码流拷贝增帧。

1.  当1个GOP包含1秒时长时
    -   YUV重编增帧：是在启动编码前实现增帧，等效于前级送30帧YUV其中有10帧是内容重复的，因此设置GOP为30，编码前增帧通过chn\_param 中（src\_frame\_rate，dst\_frame\_rate）控制，设置为（20，30）。此时编码的实际帧率是30帧，为保证码控统计准确，码控参数中src\_frame\_rate，dst\_frame\_rate按照实际帧率都设置为30。
    -   码流拷贝增帧：是编码后实现增帧，编码过程中按照前级送帧的实际帧率编码。实际的编码帧率是20帧，因此GOP 设置20，实际输出码流再拷贝增帧后GOP变为30。编码后增帧通过chn\_param 中（src\_frame\_rate，dst\_frame\_rate）控制，配置为（20，30）。因为编码过程实际只编了20帧，码控参数中src\_frame\_rate，dst\_frame\_rate按照实际帧率都设置为20。

2.  当1个GOP包含4秒时长时
    -   YUV重编增帧：4秒中包含80个原始输入，增帧后4秒包含120个等效YUV输入，GOP设置为120即可。chn\_param 中（src\_frame\_rate，dst\_frame\_rate）配置为（20, 30）。码控参数src\_frame\_rate，dst\_frame\_rate按照实际帧率编码帧率都设置为30。
    -   码流拷贝增帧：4秒中包含80个原始输入，先将80个原始YUV编码一个GOP，内部通过修改码流增加的120帧，因此GOP设置为80，chn\_param 中（src\_frame\_rate，dst\_frame\_rate）配置为（80，120）。码控参数src\_frame\_rate，dst\_frame\_rate按照实际帧率编码帧率都设置为20。

## SVAC3.0 CRR 获取码流后如何判断I帧P帧类型<a name="ZH-CN_TOPIC_0000002058027010"></a>

多包模式下如[图1](#fig570623118224)所示，is\_library 对应ot\_venc\_stream.svac3\_info.is\_library字段，data\_type对应ot\_venc\_pack\[i\].data\_type.svac3\_type。

**图 1**  帧类型说明<a name="fig570623118224"></a>  
![](figures/帧类型说明.png "帧类型说明")

## SVAC3.0 CRR编码场景约束说明<a name="ZH-CN_TOPIC_0000001953547185"></a>

**具体表现**：在有光线变化场景、遮挡物体移动场景、云台转动场景，采用CRR参考结构的SVAC3.0 编码图像质量会出现运动模糊、背景模糊等副作用，尤其在低码率下副作用较为明显，如[图1](#fig184781912134514)和[图2](#fig178724374511)所示。

**图 1**  遮挡物体移动场景<a name="fig184781912134514"></a>  
![](figures/遮挡物体移动场景.png "遮挡物体移动场景")

**图 2**  云台转动场景<a name="fig178724374511"></a>  
![](figures/云台转动场景.png "云台转动场景")

**原因分析**：CRR参考结构的Lib帧作为长期参考帧，最重要的作用是对后面的编码帧有一个较好的参考图像质量的参考帧，若有场景切换、光线变换、有大面积运动遮挡这类的场景，后面的编码帧无法获得更好的参考效果，因此产生图像编码副作用。

**解决方法**: 这类场景不适用CRR参考结构，目前Hi3516CV610上没有优化手段。

## SVAC3.0 SmartCRR+切片 码率节省适用场景说明<a name="ZH-CN_TOPIC_0000002028644797"></a>

**表 1**  SVAC3.0 SmartCRR + 切片 VS  H265 CBR SmartP

<a name="table22059181960"></a>
<table><thead align="left"><tr id="row8205818963"><th class="cellrowborder" valign="top" width="20.23%" id="mcps1.2.5.1.1"><p id="p1295312231661"><a name="p1295312231661"></a><a name="p1295312231661"></a>适用场景特点</p>
</th>
<th class="cellrowborder" valign="top" width="18.15%" id="mcps1.2.5.1.2"><p id="p162057181260"><a name="p162057181260"></a><a name="p162057181260"></a>结论</p>
</th>
<th class="cellrowborder" valign="top" width="35.65%" id="mcps1.2.5.1.3"><p id="p1820501819619"><a name="p1820501819619"></a><a name="p1820501819619"></a>场景示意图</p>
</th>
<th class="cellrowborder" valign="top" width="25.97%" id="mcps1.2.5.1.4"><p id="p220519181365"><a name="p220519181365"></a><a name="p220519181365"></a>雷达图打分</p>
</th>
</tr>
</thead>
<tbody><tr id="row142052181265"><td class="cellrowborder" valign="top" width="20.23%" headers="mcps1.2.5.1.1 "><p id="p1171375219611"><a name="p1171375219611"></a><a name="p1171375219611"></a>背景较为稳定，运动面积占比较小（运动面积小于10%）</p>
<p id="p177134521368"><a name="p177134521368"></a><a name="p177134521368"></a></p>
<p id="p1171319526615"><a name="p1171319526615"></a><a name="p1171319526615"></a><span>SmartCRR</span><span>+</span><span>切片表现较好场景（</span><span>I</span><span>类）</span></p>
</td>
<td class="cellrowborder" valign="top" width="18.15%" headers="mcps1.2.5.1.2 "><p id="p142187319713"><a name="p142187319713"></a><a name="p142187319713"></a>码率节省15%下，整体编码效果与H265相当，整体pattern表现较好。</p>
</td>
<td class="cellrowborder" valign="top" width="35.65%" headers="mcps1.2.5.1.3 "><p id="p176540112077"><a name="p176540112077"></a><a name="p176540112077"></a>场景：白天树木草地、会议室、小商超、白天园区穿梭车道、家居红外场景。</p>
<p id="p7654611277"><a name="p7654611277"></a><a name="p7654611277"></a><a name="image199258171371"></a><a name="image199258171371"></a><span><img id="image199258171371" src="figures/zh-cn_image_0000002028758649.png" width="219.45000000000002" height="83.2181"></span></p>
</td>
<td class="cellrowborder" rowspan="2" valign="top" width="25.97%" headers="mcps1.2.5.1.4 "><p id="p114322291087"><a name="p114322291087"></a><a name="p114322291087"></a><a name="image342215774820"></a><a name="image342215774820"></a><span><img id="image342215774820" src="figures/zh-cn_image_0000002028747157.png" width="151.62" height="92.26210000000002"></span></p>
</td>
</tr>
<tr id="row620541820612"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p117141352868"><a name="p117141352868"></a><a name="p117141352868"></a>背景相对稳定，变化小，偶尔有少量的光线变化（AE引起或环境光引起），运动面积<span>占比</span>适中（运动面积小于15%）。</p>
<p id="p137141521062"><a name="p137141521062"></a><a name="p137141521062"></a></p>
<p id="p47146522619"><a name="p47146522619"></a><a name="p47146522619"></a><span>SmartCRR</span><span>+</span><span>切片表现良好场景（</span><span>II</span><span>类）</span></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p19218539711"><a name="p19218539711"></a><a name="p19218539711"></a>码率节省10%下，整体编码效果与H265相当，整体pattern表现较好，个别场景色彩残留稍重，部分场景1.5Mbps码率下存在平坦区稍模糊和运动后模糊的问题。</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p9654121111716"><a name="p9654121111716"></a><a name="p9654121111716"></a>场景：大堂云台转动、室内家居、室内人物运动红外、夜晚闸口、室内人物运动、白天树木草地场景。</p>
<p id="p46541611577"><a name="p46541611577"></a><a name="p46541611577"></a><a name="image14471245811"></a><a name="image14471245811"></a><span><img id="image14471245811" src="figures/zh-cn_image_0000001992318792.png" width="219.45000000000002" height="61.938100000000006"></span></p>
</td>
</tr>
<tr id="row32067182616"><td class="cellrowborder" valign="top" width="20.23%" headers="mcps1.2.5.1.1 "><p id="p107145521268"><a name="p107145521268"></a><a name="p107145521268"></a>背景较为不稳定，运动面积大（&gt;50%）或有光线频繁变化等场景</p>
<p id="p2714752866"><a name="p2714752866"></a><a name="p2714752866"></a></p>
<p id="p37145526610"><a name="p37145526610"></a><a name="p37145526610"></a><span>SmartCRR</span><span>+</span><span>切片不适用场景（</span><span>IV</span><span>类）</span></p>
</td>
<td class="cellrowborder" valign="top" width="18.15%" headers="mcps1.2.5.1.2 "><p id="p17218731478"><a name="p17218731478"></a><a name="p17218731478"></a>码率节省下的整体编码表现略差，模糊块较重。不节省码率时编码效果较好。</p>
<p id="p1021893571"><a name="p1021893571"></a><a name="p1021893571"></a>【码率节省10%以下或不节省】</p>
</td>
<td class="cellrowborder" valign="top" width="35.65%" headers="mcps1.2.5.1.3 "><p id="p136543111974"><a name="p136543111974"></a><a name="p136543111974"></a>场景：云台转动、开关灯、夜晚交通路口、夜晚频繁的车辆出入口、球机频繁转动场景。</p>
<p id="p1965418114712"><a name="p1965418114712"></a><a name="p1965418114712"></a><a name="image1933116110818"></a><a name="image1933116110818"></a><span><img id="image1933116110818" src="figures/zh-cn_image_0000002028878217.png" width="222.11" height="88.48490000000001"></span></p>
</td>
<td class="cellrowborder" valign="top" width="25.97%" headers="mcps1.2.5.1.4 "><p id="p12146164712813"><a name="p12146164712813"></a><a name="p12146164712813"></a>______________</p>
</td>
</tr>
</tbody>
</table>

**表 2**  SVAC3.0 SmartCRR + 切片 VS  H265 CBR NormalP

<a name="table6111842194"></a>
<table><thead align="left"><tr id="row1911742493"><th class="cellrowborder" valign="top" width="20.23%" id="mcps1.2.5.1.1"><p id="p58174576918"><a name="p58174576918"></a><a name="p58174576918"></a>适用场景特点</p>
</th>
<th class="cellrowborder" valign="top" width="18.33%" id="mcps1.2.5.1.2"><p id="p119617111020"><a name="p119617111020"></a><a name="p119617111020"></a>结论</p>
</th>
<th class="cellrowborder" valign="top" width="36.44%" id="mcps1.2.5.1.3"><p id="p10209564104"><a name="p10209564104"></a><a name="p10209564104"></a>场景示意图</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.4"><p id="p9406171061017"><a name="p9406171061017"></a><a name="p9406171061017"></a>雷达图打分</p>
</th>
</tr>
</thead>
<tbody><tr id="row1611154217914"><td class="cellrowborder" valign="top" width="20.23%" headers="mcps1.2.5.1.1 "><p id="p195841263105"><a name="p195841263105"></a><a name="p195841263105"></a>背景较为稳定，运动面积占比较小（运动面积小于10%）</p>
<p id="p1964213912714"><a name="p1964213912714"></a><a name="p1964213912714"></a></p>
<p id="p8584132612104"><a name="p8584132612104"></a><a name="p8584132612104"></a><span>SmartCRR</span><span>+</span><span>切片表现较好场景（</span><span>I</span><span>类）</span></p>
</td>
<td class="cellrowborder" valign="top" width="18.33%" headers="mcps1.2.5.1.2 "><p id="p145571935201015"><a name="p145571935201015"></a><a name="p145571935201015"></a>码率节省30%下，整体编码效果与H265相当，整体pattern表现较好。</p>
<p id="p14557133551016"><a name="p14557133551016"></a><a name="p14557133551016"></a></p>
</td>
<td class="cellrowborder" valign="top" width="36.44%" headers="mcps1.2.5.1.3 "><p id="p1237187101119"><a name="p1237187101119"></a><a name="p1237187101119"></a>场景：白天树木草地、会议室、小商超、夜晚闸口、室内静物、白天园区穿梭车道、家居红外场景。</p>
<p id="p142372721112"><a name="p142372721112"></a><a name="p142372721112"></a><a name="image14544123711115"></a><a name="image14544123711115"></a><span><img id="image14544123711115" src="figures/zh-cn_image_0000001992159052.png" width="219.45000000000002" height="59.224900000000005"></span></p>
<p id="p132371673119"><a name="p132371673119"></a><a name="p132371673119"></a></p>
</td>
<td class="cellrowborder" rowspan="3" valign="top" width="25%" headers="mcps1.2.5.1.4 "><p id="p6422192604919"><a name="p6422192604919"></a><a name="p6422192604919"></a><a name="image10196526152113"></a><a name="image10196526152113"></a><span><img id="image10196526152113" src="figures/zh-cn_image_0000002044145073.png" width="151.62" height="91.6104"></span></p>
<p id="p16549724112614"><a name="p16549724112614"></a><a name="p16549724112614"></a></p>
</td>
</tr>
<tr id="row101211421991"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p6584112641015"><a name="p6584112641015"></a><a name="p6584112641015"></a>背景相对稳定，变化小，偶尔有少量的光线变化（AE引起或环境光引起），运动面积<span>占比</span>适中（面积小于15%）。</p>
<p id="p19584326201015"><a name="p19584326201015"></a><a name="p19584326201015"></a></p>
<p id="p10584162616102"><a name="p10584162616102"></a><a name="p10584162616102"></a><span>SmartCRR</span><span>+</span><span>切片表现良好场景（</span><span>II</span><span>类）</span></p>
<p id="p1584172641013"><a name="p1584172641013"></a><a name="p1584172641013"></a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p15557153513107"><a name="p15557153513107"></a><a name="p15557153513107"></a>码率节省25%下，整体编码效果与H265相当，整体pattern表现较好，部分场景1.5Mbps码率下存在平坦区稍模糊和运动后模糊的问题。</p>
<p id="p7557123517100"><a name="p7557123517100"></a><a name="p7557123517100"></a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p1123719714114"><a name="p1123719714114"></a><a name="p1123719714114"></a>场景：室内家居、地下车库、室内人物运动、室内人物运动红外场景。</p>
<p id="p1623710711116"><a name="p1623710711116"></a><a name="p1623710711116"></a><a name="image1276071219122"></a><a name="image1276071219122"></a><span><img id="image1276071219122" src="figures/zh-cn_image_0000002028758653.png" width="219.45000000000002" height="83.0053"></span></p>
</td>
</tr>
<tr id="row121211421397"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p258432631013"><a name="p258432631013"></a><a name="p258432631013"></a>背景部分区域稳定，运动面积占比较大（&gt;25%）或时域上有持续的光线变化；</p>
<p id="p858411267108"><a name="p858411267108"></a><a name="p858411267108"></a></p>
<p id="p125841267107"><a name="p125841267107"></a><a name="p125841267107"></a><span>SmartCRR</span><span>+</span><span>切片表现一般场景或差（</span><span>III</span><span>类）</span></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p955717350107"><a name="p955717350107"></a><a name="p955717350107"></a>码率节省15%下，整体效果与H.265相当，在超低1.5Mbps码率下有运动拖尾等现象。</p>
<p id="p16557153521012"><a name="p16557153521012"></a><a name="p16557153521012"></a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p02378714117"><a name="p02378714117"></a><a name="p02378714117"></a>场景：室外纹理复杂场景、运动密集场景</p>
<p id="p1598319222122"><a name="p1598319222122"></a><a name="p1598319222122"></a><a name="image023612371217"></a><a name="image023612371217"></a><span><img id="image023612371217" src="figures/zh-cn_image_0000001992318796.png"></span></p>
</td>
</tr>
<tr id="row189543193102"><td class="cellrowborder" valign="top" width="20.23%" headers="mcps1.2.5.1.1 "><p id="p15585132616109"><a name="p15585132616109"></a><a name="p15585132616109"></a>背景较为不稳定，运动面积大（&gt;50%）或有光线频繁变化等场景</p>
<p id="p25852268106"><a name="p25852268106"></a><a name="p25852268106"></a><span>SmartCRR</span><span>+</span><span>切片不适用场景（</span><span>IV</span><span>类）</span></p>
</td>
<td class="cellrowborder" valign="top" width="18.33%" headers="mcps1.2.5.1.2 "><p id="p165571135111015"><a name="p165571135111015"></a><a name="p165571135111015"></a>码率节省下的整体编码表现略差，模糊块较重。</p>
<p id="p165571735131015"><a name="p165571735131015"></a><a name="p165571735131015"></a>在同码率下编码效果基本相当，有些场景表现较好。</p>
<p id="p155571435141014"><a name="p155571435141014"></a><a name="p155571435141014"></a>【码率节省在10%以下或不节省】</p>
</td>
<td class="cellrowborder" valign="top" width="36.44%" headers="mcps1.2.5.1.3 "><p id="p8237870113"><a name="p8237870113"></a><a name="p8237870113"></a>场景：云台转动、开关灯、夜晚交通路口、夜晚频繁的车辆出入口、球机频繁转动场景。</p>
<p id="p118843327121"><a name="p118843327121"></a><a name="p118843327121"></a><a name="image15661933121217"></a><a name="image15661933121217"></a><span><img id="image15661933121217" src="figures/zh-cn_image_0000002028878225.png" width="222.11" height="40.6847"></span></p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.4 "><p id="p19541119151019"><a name="p19541119151019"></a><a name="p19541119151019"></a>_________</p>
</td>
</tr>
</tbody>
</table>

## H.264 低照光线渐变场景图像两侧模糊问题<a name="ZH-CN_TOPIC_0000002058005832"></a>

具体表现：在低照度光线逐渐变化场景，H.264编码图像两侧容易出现模糊现象（H.265不存在该问题），如[图1](#fig188611156132218)所示。

规避方案：该问题主要是低功耗算法引起，可通过接口关闭低功耗，接口参考《MPP 媒体处理软件 V6.0 开发参考》 数据类型ot\_venc\_mod\_param里low\_power\_mode参数置为0。

副作用：功耗上升较大。

**图 1**  低照光线渐变场景图像两侧模糊<a name="fig188611156132218"></a>  
![](figures/低照光线渐变场景图像两侧模糊.png "低照光线渐变场景图像两侧模糊")

## H.264 在光线变化场景出现水波纹现象<a name="ZH-CN_TOPIC_0000002057847520"></a>

具体表现：在光线变化或极低照度下，出现一行一行图像不连续的现象。主要是H.264 的DCT变换尺寸较小，对于量化步长的差异较为敏感，编码上下两行QP相差1，在低照或者光线变化场景下细节损失差异较为明显，引起了水波纹的现象，如[图1](#fig763115466262)所示。

规避方案及副作用：关闭行级码控可减轻此现象，但会引起帧级码率的频繁波动。

**图 1**  光线变化场景出现水波纹<a name="fig763115466262"></a>  
![](figures/光线变化场景出现水波纹.png "光线变化场景出现水波纹")

## Hi3511CV100 SVAC3.0 前景改善策略<a name="ZH-CN_TOPIC_0000002369573050"></a>

极低码率测试条件下，SVAC3.0在码率降低20%的情况下，与H.265相比，其PQ效果在较复杂场景的运动主体细节（如：弱纹理、远处小脸）稍差。针对这种问题，提供前景效果模式（foreground\_mode）和均衡效果模式（balance\_mode），客户可根据自身对于前景图像的需求，通过调用接口ss\_mpi\_venc\_set\_fg\_mode进行配置。

-   前景效果模式：倾向性的保护前景区域，使得前景质量能相对较好。但在编码压力高的场景中，前景质量仍可能下降，尤其是背景区域，运动后露出区域，质量下降会更明显。若在前景效果模式下需提升背景区域质量，应适当升高编码码率。

    前景模式对比同平台H.265编码方案的主要效果，如[表1](#table789610471941)所示。  

    **表 1**  前景模式正负效果

    <a name="table789610471941"></a>
    <table><thead align="left"><tr id="row1889634717418"><th class="cellrowborder" valign="top" width="13.420000000000002%" id="mcps1.2.5.1.1"><p id="p6896134710418"><a name="p6896134710418"></a><a name="p6896134710418"></a>码率</p>
    </th>
    <th class="cellrowborder" valign="top" width="31.59%" id="mcps1.2.5.1.2"><p id="p19896134717410"><a name="p19896134717410"></a><a name="p19896134717410"></a>正效果</p>
    </th>
    <th class="cellrowborder" valign="top" width="29.99%" id="mcps1.2.5.1.3"><p id="p989624713412"><a name="p989624713412"></a><a name="p989624713412"></a>负效果</p>
    </th>
    <th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.4"><p id="p1989610471048"><a name="p1989610471048"></a><a name="p1989610471048"></a>总体效果</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row68964476415"><td class="cellrowborder" valign="top" width="13.420000000000002%" headers="mcps1.2.5.1.1 "><p id="p198960471411"><a name="p198960471411"></a><a name="p198960471411"></a>与H.265同等码率</p>
    </td>
    <td class="cellrowborder" valign="top" width="31.59%" headers="mcps1.2.5.1.2 "><p id="p254172415610"><a name="p254172415610"></a><a name="p254172415610"></a>前景和运动小物体质量相当，其他维度（ring.背景，拖尾等）质量更优</p>
    </td>
    <td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.5.1.3 "><p id="p1614015461968"><a name="p1614015461968"></a><a name="p1614015461968"></a>在个别复杂场景中，少量前景区域略显不足</p>
    </td>
    <td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.4 "><p id="p134836920716"><a name="p134836920716"></a><a name="p134836920716"></a>大部分场景整体明显优于H.265，但在某些复杂场景相当</p>
    </td>
    </tr>
    <tr id="row168971847343"><td class="cellrowborder" valign="top" width="13.420000000000002%" headers="mcps1.2.5.1.1 "><p id="p768413521756"><a name="p768413521756"></a><a name="p768413521756"></a>较H.265下降10%</p>
    </td>
    <td class="cellrowborder" valign="top" width="31.59%" headers="mcps1.2.5.1.2 "><p id="p48312301565"><a name="p48312301565"></a><a name="p48312301565"></a>大部分场景前景和运动小物体质量相当，其他维度相当或更优</p>
    </td>
    <td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.5.1.3 "><p id="p817285213618"><a name="p817285213618"></a><a name="p817285213618"></a>在个别复杂场景中，前景清晰度略显不足，拖尾露出区域略差</p>
    </td>
    <td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.4 "><p id="p78791515577"><a name="p78791515577"></a><a name="p78791515577"></a>大部分场景相当，较复杂场景略差</p>
    </td>
    </tr>
    <tr id="row8897647349"><td class="cellrowborder" valign="top" width="13.420000000000002%" headers="mcps1.2.5.1.1 "><p id="p1089719471349"><a name="p1089719471349"></a><a name="p1089719471349"></a>较H.265下降20%</p>
    </td>
    <td class="cellrowborder" valign="top" width="31.59%" headers="mcps1.2.5.1.2 "><p id="p4407539967"><a name="p4407539967"></a><a name="p4407539967"></a>大部分场景中，前景和运动小物体的清晰度与H.265相当</p>
    </td>
    <td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.5.1.3 "><p id="p36681733710"><a name="p36681733710"></a><a name="p36681733710"></a>在个别场景中，前景略显不足。背景清晰度，拖尾、露出区域的质量从稍复杂场景开始变差，随着场景复杂度升高质量差距更明显</p>
    </td>
    <td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.4 "><p id="p10896152014712"><a name="p10896152014712"></a><a name="p10896152014712"></a>整体差于H.265</p>
    </td>
    </tr>
    </tbody>
    </table>

-   均衡效果模式：优化了帧内的的码率分配，将不易察觉差异的前景区域节省的码率用于背景区域，更高效地利用有限的码率，提升整体PQ效果。

前景改善策略：NormalP SVAC3.0（2688x1520@25fps 2.4Mbps） VS H.265（2688x1520@25fps 3Mbps），效果对比如[图1](#fig4205195805814)所示。

**图 1**  SVAC 均衡模式（左）/SVAC 前景模式（中）/H.265 3Mbps（右）<a name="fig4205195805814"></a>  
![](figures/SVAC-均衡模式（左）-SVAC-前景模式（中）-H-265-3Mbps（右）.png "SVAC-均衡模式（左）-SVAC-前景模式（中）-H-265-3Mbps（右）")

![](figures/zh-cn_image_0000002403172769.png)

在采用前景模式后，前景区域（车牌，小运动物体）的质量显著提升，即使码率降20%的情况下，也能达到与H.265相当的效果，这充分证明了前景改善策略的有效性。

## Hi3511CV100 SVAC3.0 预滤波编码使用说明<a name="ZH-CN_TOPIC_0000002369413178"></a>

预滤波编码是集成在编码器内，对不同图像区域进行的编码前的滤波，用于极低码率下平滑图像质量，降低编码压力大导致的pattern、块等副作用。该功能通过调用ss\_mpi\_venc\_set\_svac3\_prefilter\_effect接口配置，目前该算法仅支持Hi3511CV100。

**表 1**  SVAC3.0 预滤波编码参数说明

<a name="table73863133301"></a>
<table><thead align="left"><tr id="row74031413193018"><th class="cellrowborder" valign="top" width="20.369999999999997%" id="mcps1.2.3.1.1"><p id="p640301314305"><a name="p640301314305"></a><a name="p640301314305"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="79.63%" id="mcps1.2.3.1.2"><p id="p0403513153020"><a name="p0403513153020"></a><a name="p0403513153020"></a>参数释义</p>
</th>
</tr>
</thead>
<tbody><tr id="row1403161373011"><td class="cellrowborder" valign="top" width="20.369999999999997%" headers="mcps1.2.3.1.1 "><p id="p44030135307"><a name="p44030135307"></a><a name="p44030135307"></a>enable</p>
</td>
<td class="cellrowborder" valign="top" width="79.63%" headers="mcps1.2.3.1.2 "><p id="p440381343018"><a name="p440381343018"></a><a name="p440381343018"></a>滤波使能信号。默认值：0</p>
</td>
</tr>
<tr id="row8403151313304"><td class="cellrowborder" valign="top" width="20.369999999999997%" headers="mcps1.2.3.1.1 "><p id="p140312134308"><a name="p140312134308"></a><a name="p140312134308"></a>filter_mode</p>
</td>
<td class="cellrowborder" valign="top" width="79.63%" headers="mcps1.2.3.1.2 "><p id="p274516511310"><a name="p274516511310"></a><a name="p274516511310"></a>滤波模式。分为两种模式：</p>
<a name="ul19527192410464"></a><a name="ul19527192410464"></a><ul id="ul19527192410464"><li>强纹理区域滤波</li><li>全区域滤波</li></ul>
<p id="p13403313203013"><a name="p13403313203013"></a><a name="p13403313203013"></a>默认值：1</p>
</td>
</tr>
<tr id="row17403151317308"><td class="cellrowborder" valign="top" width="20.369999999999997%" headers="mcps1.2.3.1.1 "><p id="p18403201353016"><a name="p18403201353016"></a><a name="p18403201353016"></a>filter_range</p>
</td>
<td class="cellrowborder" valign="top" width="79.63%" headers="mcps1.2.3.1.2 "><p id="p115172536383"><a name="p115172536383"></a><a name="p115172536383"></a>通过强纹理阈值判断预滤波范围大小。分为三种范围：</p>
<a name="ul53500153467"></a><a name="ul53500153467"></a><ul id="ul53500153467"><li>小范围</li><li>中范围</li><li>大范围</li></ul>
<p id="p1403101312304"><a name="p1403101312304"></a><a name="p1403101312304"></a>默认值：1</p>
</td>
</tr>
<tr id="row17403191373010"><td class="cellrowborder" valign="top" width="20.369999999999997%" headers="mcps1.2.3.1.1 "><p id="p14403111363018"><a name="p14403111363018"></a><a name="p14403111363018"></a>filter_strength</p>
</td>
<td class="cellrowborder" valign="top" width="79.63%" headers="mcps1.2.3.1.2 "><p id="p1743143711466"><a name="p1743143711466"></a><a name="p1743143711466"></a>主要通过滤波器模式，变化像素范围进行控制。强度从1到4依次递增，图像模糊程度依次递增。</p>
<p id="p840319139304"><a name="p840319139304"></a><a name="p840319139304"></a>默认值：2</p>
</td>
</tr>
</tbody>
</table>

-   **[filter\_mode](#ZH-CN_TOPIC_0000002403172765)**  

-   **[filter\_range](#ZH-CN_TOPIC_0000002403012909)**  

-   **[filter\_strength](#ZH-CN_TOPIC_0000002369573054)**  

### filter\_mode<a name="ZH-CN_TOPIC_0000002403172765"></a>

编码器内部可利用检测算法识别纹理复杂程度，后对指定区域进行滤波。目前只区分了强纹理区域和全区域。强纹理区域如[图1](#fig14771145144617)中红色标记所示。

**图 1**  强纹理区域<a name="fig14771145144617"></a>  
![](figures/强纹理区域.png "强纹理区域")

### filter\_range<a name="ZH-CN_TOPIC_0000002403012909"></a>

通过控制编码器内部检测粒度，对强纹理区域分为三种不同强度的纹理区域，从而调节预滤波区域的面积，包括小范围、中范围、大范围，如[图1](#fig48451959123415)至[图3](#fig1899014326377)所示。

**图 1**  强纹理区域小范围<a name="fig48451959123415"></a>  
![](figures/强纹理区域小范围.png "强纹理区域小范围")

**图 2**  强纹理区域中范围<a name="fig1977732910372"></a>  
![](figures/强纹理区域中范围.png "强纹理区域中范围")

**图 3**  强纹理区域大范围<a name="fig1899014326377"></a>  
![](figures/强纹理区域大范围.png "强纹理区域大范围")

### filter\_strength<a name="ZH-CN_TOPIC_0000002369573054"></a>

滤波强度从1到4依次递增，图像的模糊程度依次递增。强度越大，图像与原始像素偏离越大，细节损失越多。

## 低码率复杂场景质量均衡自适应说明<a name="ZH-CN_TOPIC_0000002492489534"></a>

目前客户在测试的Hi3516CV610/Hi3516CV608编码器，在多种复杂场景中产生了大量的马赛克、运动拖尾等问题，不满足客户的交付条件，影响客户量产。对此场景提出需求：要求一款芯片、一套底层参数对接不同产品，如室内机、室外机、云台产品，尤其在极致低码率的同时又要保证复杂场景的图像质量，针对这类的需求，设计了一套兼顾低码率以及复杂场景图像质量的自适应调节码率和马赛克调优策略方案。

-   **[问题产生原因及策略](#ZH-CN_TOPIC_0000002524489265)**  

-   **[ISP优化策略](#ZH-CN_TOPIC_0000002492329566)**  

-   **[整体解决方案及参数说明](#ZH-CN_TOPIC_0000002524617635)**  

### 问题产生原因及策略<a name="ZH-CN_TOPIC_0000002524489265"></a>

<a name="table17231342202014"></a>
<table><thead align="left"><tr id="row7327642132013"><th class="cellrowborder" valign="top" width="16.950000000000003%" id="mcps1.1.4.1.1"><p id="p832714216201"><a name="p832714216201"></a><a name="p832714216201"></a>问题</p>
</th>
<th class="cellrowborder" valign="top" width="43.26%" id="mcps1.1.4.1.2"><p id="p14327742192010"><a name="p14327742192010"></a><a name="p14327742192010"></a>产生原因</p>
</th>
<th class="cellrowborder" valign="top" width="39.79%" id="mcps1.1.4.1.3"><p id="p6327114219209"><a name="p6327114219209"></a><a name="p6327114219209"></a>应对策略</p>
</th>
</tr>
</thead>
<tbody><tr id="row4327042172011"><td class="cellrowborder" rowspan="4" valign="top" width="16.950000000000003%" headers="mcps1.1.4.1.1 "><p id="p732794252019"><a name="p732794252019"></a><a name="p732794252019"></a>场景大面积马赛克</p>
</td>
<td class="cellrowborder" valign="top" width="43.26%" headers="mcps1.1.4.1.2 "><p id="p1139105711017"><a name="p1139105711017"></a><a name="p1139105711017"></a>编码压力较大，目前整体前端调节的高频细节较多，有好多黑点，以及噪点，对编码特别不友好。</p>
<p id="p17327184211207"><a name="p17327184211207"></a><a name="p17327184211207"></a>优化前见<a href="#fig17575105995614">图2</a>所示。</p>
<p id="p1671913581608"><a name="p1671913581608"></a><a name="p1671913581608"></a>优化后见<a href="#fig11872111195719">图3</a>所示。</p>
</td>
<td class="cellrowborder" valign="top" width="39.79%" headers="mcps1.1.4.1.3 "><p id="p4327144213203"><a name="p4327144213203"></a><a name="p4327144213203"></a>降低高频细节，可降低编码压力，平均降低了1~2个QP，如<a href="#fig1373459102618">图1</a>所示。具体调节方案见<a href="#ZH-CN_TOPIC_0000002492329566">ISP优化策略</a>章节。</p>
</td>
</tr>
<tr id="row16327164242018"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p43271142132010"><a name="p43271142132010"></a><a name="p43271142132010"></a>I帧引入的马赛克，由于I帧的QP较大，在场景复杂情况下，易出现pattern、马赛克问题</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1632794252013"><a name="p1632794252013"></a><a name="p1632794252013"></a>在极低码率下，限制I帧的帧级QP，调节模式选择，达到更好的图像质量。调用接口ss_mpi_venc_set_scene_mode场景模式4。</p>
</td>
</tr>
<tr id="row193271942192020"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1032714424207"><a name="p1032714424207"></a><a name="p1032714424207"></a>极端复杂场景造成全屏马赛克问题，整体QP基本达到了51，且此时码控基本已经失效，控制不住了（<span>镜头固定</span>）。</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1632784212205"><a name="p1632784212205"></a><a name="p1632784212205"></a>1、超码率p_skip策略，在码率超过一定范围时开启强制skip帧，降低编码压力。</p>
<p id="p6327104242011"><a name="p6327104242011"></a><a name="p6327104242011"></a>2、码率自适应，在编码压力大的场景提升码率。</p>
</td>
</tr>
<tr id="row113272042102018"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p932764232018"><a name="p932764232018"></a><a name="p932764232018"></a>复杂场景下云台转动全屏马赛克问题：</p>
<p id="p5327144232019"><a name="p5327144232019"></a><a name="p5327144232019"></a>1、超码率p_skip 策略引起，强制插skip帧会破坏时域上的连续性，时域参考不好导致编码intra模式</p>
<p id="p4327164222012"><a name="p4327164222012"></a><a name="p4327164222012"></a>2、图像细节较多，引起的pattern问题</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p133274423208"><a name="p133274423208"></a><a name="p133274423208"></a>1、在云台转动过程中，自适应关闭p_skip。调用接口ss_mpi_venc_set_scene_mode 设置场景模式4，具体效果见<a href="#fig8654916142715">图4</a>所示。</p>
<p id="p73271942102016"><a name="p73271942102016"></a><a name="p73271942102016"></a>2、客户可根据实际情况调节前端清晰度。</p>
</td>
</tr>
<tr id="row2032711428208"><td class="cellrowborder" rowspan="3" valign="top" width="16.950000000000003%" headers="mcps1.1.4.1.1 "><p id="p1932794232010"><a name="p1932794232010"></a><a name="p1932794232010"></a>运动拖尾问题</p>
</td>
<td class="cellrowborder" valign="top" width="43.26%" headers="mcps1.1.4.1.2 "><p id="p183283428204"><a name="p183283428204"></a><a name="p183283428204"></a>运动引起的亮度有跳动的原因，时域上的不稳定,尤其在大面积平坦区域。</p>
</td>
<td class="cellrowborder" valign="top" width="39.79%" headers="mcps1.1.4.1.3 "><p id="p93286429206"><a name="p93286429206"></a><a name="p93286429206"></a>修改了LDCI参数，具体调试方法见<a href="#ZH-CN_TOPIC_0000002492329566">ISP优化策略</a>章节。</p>
</td>
</tr>
<tr id="row1632834242012"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18328174216208"><a name="p18328174216208"></a><a name="p18328174216208"></a>编码压力大引起的运动拖尾马赛克问题：运动过后的区域是强纹理区域，由于QP较大导致的pattern、马赛克问题，见<a href="#fig19730182313289">图5</a>所示。</p>
</td>
<td class="cellrowborder" rowspan="2" valign="top" headers="mcps1.1.4.1.2 "><p id="p16328134216202"><a name="p16328134216202"></a><a name="p16328134216202"></a>根据编码压力，自适应的调节deblur参数qpdelta大小。</p>
<p id="p133282042102016"><a name="p133282042102016"></a><a name="p133282042102016"></a></p>
</td>
</tr>
<tr id="row16328642132014"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p23287425206"><a name="p23287425206"></a><a name="p23287425206"></a>运动拖尾模糊问题：运动过后的区域是弱纹理区域，由于细节较弱，尤其是使用了AVBR码控，量化步长增加，残差基本被量化为0，无法拉回细节，导致运动过后背景模糊，收敛减慢。见<a href="#fig054717124614">图6</a>所示。</p>
</td>
</tr>
<tr id="row1832810423203"><td class="cellrowborder" valign="top" width="16.950000000000003%" headers="mcps1.1.4.1.1 "><p id="p133281542152012"><a name="p133281542152012"></a><a name="p133281542152012"></a>转动场景收敛慢问题</p>
</td>
<td class="cellrowborder" valign="top" width="43.26%" headers="mcps1.1.4.1.2 "><p id="p13281642162015"><a name="p13281642162015"></a><a name="p13281642162015"></a>在低码率下草地细节较弱，尤其是使用了AVBR码控，量化步长增加，残差基本被量化为0，无法拉回细节。见<a href="#fig188597116291">图7</a>所示。</p>
</td>
<td class="cellrowborder" valign="top" width="39.79%" headers="mcps1.1.4.1.3 "><p id="p12328144216203"><a name="p12328144216203"></a><a name="p12328144216203"></a>检测运动状态，在运动静止后强制刷新（关闭强制零残差、调节帧级QP），在复杂场景码率会偏高5%左右，平均下来基本相差不大。调用接口ss_mpi_venc_set_scene_mode 设置场景模式4。</p>
</td>
</tr>
</tbody>
</table>

**图 1**  ISP参数调优编码压力对比图<a name="fig1373459102618"></a>  
![](figures/ISP参数调优编码压力对比图.png "ISP参数调优编码压力对比图")

**图 2**  优化前高频黑点多<a name="fig17575105995614"></a>  
![](figures/优化前高频黑点多.png "优化前高频黑点多")

**图 3**  调优后<a name="fig11872111195719"></a>  
![](figures/调优后.png "调优后")

**图 4**  自适应关闭p\_skip策略对比图<a name="fig8654916142715"></a>  
![](figures/自适应关闭p_skip策略对比图.png "自适应关闭p_skip策略对比图")

**图 5**  运动过后背景细节强纹理产生的拖尾问题<a name="fig19730182313289"></a>  
![](figures/运动过后背景细节强纹理产生的拖尾问题.png "运动过后背景细节强纹理产生的拖尾问题")

**图 6**  运动过后背景细节弱纹理产生的拖尾问题<a name="fig054717124614"></a>  
![](figures/运动过后背景细节弱纹理产生的拖尾问题.png "运动过后背景细节弱纹理产生的拖尾问题")

**图 7**  转动场景收敛慢优化效果示例<a name="fig188597116291"></a>  
![](figures/转动场景收敛慢优化效果示例.png "转动场景收敛慢优化效果示例")

### ISP优化策略<a name="ZH-CN_TOPIC_0000002492329566"></a>

**降低高频细节<a name="section579114577102"></a>**

在低码率复杂细节场景，高频细节过多会增大编码压力，可适当降低高频细节，主要通过调节Sharpen高频增强参数texture\_freq实现。

**图 1**  对比图<a name="fig2225142271015"></a>  
![](figures/对比图.png "对比图")

适当降低Sharpen高频强度\(如texture\_freq调为64\)，减弱图像高频细节及部分较孤立的黑白点，可有效减弱编码压力，但是同时会使细节变粗，要根据编码后效果综合考量确定最终参数。

**优化亮度过渡<a name="section2237411151117"></a>**

对比度较强时，运动后区域由于画面内容发生变化，可能出现亮度变化，导致最终编码结果不稳定。建议低码率场景对比度不要过强，重点关注LDCI模块he\_neg\_wgt.wgt。

**图 2**  对比图<a name="fig2403924151014"></a>  
![](figures/对比图-0.png "对比图-0")

LDCI模块he\_neg\_wgt.wgt在低码率复杂场景下，不建议调试超过50，保证亮度过渡平滑。

### 整体解决方案及参数说明<a name="ZH-CN_TOPIC_0000002524617635"></a>

具体方案：

-   渐进式码率自适应：在编码压力到达一定程度时（使用实时上报的帧级QP统计信息），在原来的目标码率的基础上乘以一定的系数。注意码控统计不能清零，参数clear\_stats\_after\_set\_attr需设置为0。
-   Deblur自适应qpdelta调节：根据现在的编码压力，动态地调节qpdelta，优化运动过后存在的拖尾问题。在帧级QP越高的情况下，qpdelta调节的力度越大。
-   超码率p\_skip帧策略：固定为超目标码率的2倍使能p\_skip策略，客户可根据实际需求调节。
-   新增场景模式4：在开启的情况下，驱动内部会调用相应的优化措施，包括I帧的Qp限制、转动过程中和停止后编码马赛克及收敛慢的问题、编码模式选择参数优化等。

    以上自适应策略调用的接口有：

    -   ss\_mpi\_venc\_get\_scene\_mode
    -   ss\_mpi\_venc\_get\_chn\_attr/ss\_mpi\_venc\_set\_chn\_attr
    -   ss\_mpi\_venc\_get\_rc\_adv\_param、ss\_mpi\_venc\_set\_rc\_adv\_param
    -   ss\_mpi\_venc\_get\_frame\_lost\_strategy/ss\_mpi\_venc\_set\_frame\_lost\_strategy
    -   ss\_mpi\_venc\_get\_adv\_deblur/ ss\_mpi\_venc\_set\_adv\_deblur

-   参考sample路径为：xxx\\mpp\\sample\\hi3516cv610\\scene\_auto\\
-   控制ini参数路径为：xxx\\mpp\\sample\\hi3516cv610\\scene\_auto\\param\\sensor\_xxx\\config\_product\_scene\_4m25\_linear.ini
-   参数说明如[表1](#table18114113173114)所示。

    **表 1**  scene\_auto 低码率复杂场景质量均衡自适应参数说明表

    <a name="table18114113173114"></a>
    <table><thead align="left"><tr id="row18113113111311"><th class="cellrowborder" valign="top" width="17.87%" id="mcps1.2.3.1.1"><p id="p1511213113316"><a name="p1511213113316"></a><a name="p1511213113316"></a>成员名称</p>
    </th>
    <th class="cellrowborder" valign="top" width="82.13000000000001%" id="mcps1.2.3.1.2"><p id="p51128311314"><a name="p51128311314"></a><a name="p51128311314"></a>参数释义</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row1111393113117"><td class="cellrowborder" valign="top" width="17.87%" headers="mcps1.2.3.1.1 "><p id="p14113123163119"><a name="p14113123163119"></a><a name="p14113123163119"></a>venc_bitrate_mode</p>
    </td>
    <td class="cellrowborder" valign="top" width="82.13000000000001%" headers="mcps1.2.3.1.2 "><p id="p1113431193117"><a name="p1113431193117"></a><a name="p1113431193117"></a>码率自适应方案。</p>
    <p id="p91132313311"><a name="p91132313311"></a><a name="p91132313311"></a>0比特位：夜晚iso自适应降码率模式</p>
    <p id="p1811320312316"><a name="p1811320312316"></a><a name="p1811320312316"></a>1比特位：低码率复杂场景质量均衡自适应模式</p>
    <p id="p14113193119312"><a name="p14113193119312"></a><a name="p14113193119312"></a>两个比特位分别控制，若想两种模式同时生效设置为3。</p>
    <p id="p211373173110"><a name="p211373173110"></a><a name="p211373173110"></a>默认值：0</p>
    </td>
    </tr>
    <tr id="row171131131153119"><td class="cellrowborder" valign="top" width="17.87%" headers="mcps1.2.3.1.1 "><p id="p3113113114313"><a name="p3113113114313"></a><a name="p3113113114313"></a>qp_thresh_cnt</p>
    </td>
    <td class="cellrowborder" valign="top" width="82.13000000000001%" headers="mcps1.2.3.1.2 "><p id="p10113113113114"><a name="p10113113113114"></a><a name="p10113113113114"></a>自适应调节档位参数，跟之前算法对齐设置了6个档位区间段。可根据实际需要设置</p>
    <p id="p1311315317314"><a name="p1311315317314"></a><a name="p1311315317314"></a>默认值：6</p>
    </td>
    </tr>
    <tr id="row1113183173110"><td class="cellrowborder" valign="top" width="17.87%" headers="mcps1.2.3.1.1 "><p id="p1811383113114"><a name="p1811383113114"></a><a name="p1811383113114"></a>qp_thresh_ltoh</p>
    </td>
    <td class="cellrowborder" valign="top" width="82.13000000000001%" headers="mcps1.2.3.1.2 "><p id="p51131431183111"><a name="p51131431183111"></a><a name="p51131431183111"></a>渐进式调节码率帧级QP阈值。在实时反馈的帧级QP达到下面数值的区间，或触发最大最小值，开始调节目标码率。目前六个值不能设置为相同值。</p>
    <p id="p12113183112313"><a name="p12113183112313"></a><a name="p12113183112313"></a>默认值：39, 40, 41, 42, 43, 44</p>
    </td>
    </tr>
    <tr id="row161131431163111"><td class="cellrowborder" valign="top" width="17.87%" headers="mcps1.2.3.1.1 "><p id="p131131231133112"><a name="p131131231133112"></a><a name="p131131231133112"></a>manual_percent1</p>
    </td>
    <td class="cellrowborder" valign="top" width="82.13000000000001%" headers="mcps1.2.3.1.2 "><p id="p16113631103118"><a name="p16113631103118"></a><a name="p16113631103118"></a>渐进式调节码率自适应力度：6个档位，与上面QP阈值一一对应，例如，实时统计的帧级QP到达40时，目标码率调整为原始目标码率的125/100倍。可根据实际情况调整上下两组值。</p>
    <p id="p12113163133116"><a name="p12113163133116"></a><a name="p12113163133116"></a>默认值：100, 125, 135, 150, 175, 200</p>
    </td>
    </tr>
    <tr id="row11113173117311"><td class="cellrowborder" valign="top" width="17.87%" headers="mcps1.2.3.1.1 "><p id="p201131317314"><a name="p201131317314"></a><a name="p201131317314"></a>near_bg_qp_delta</p>
    </td>
    <td class="cellrowborder" valign="top" width="82.13000000000001%" headers="mcps1.2.3.1.2 "><p id="p611323163116"><a name="p611323163116"></a><a name="p611323163116"></a>检测为离运动物体较近的拖尾与残留区域qpdelta调节：6个档位，实时统计的QP越大，qpdelta调整力度越大。</p>
    <p id="p1011353183119"><a name="p1011353183119"></a><a name="p1011353183119"></a>默认值：2, 2, 2, 3, 3, 3</p>
    </td>
    </tr>
    <tr id="row4114113110313"><td class="cellrowborder" valign="top" width="17.87%" headers="mcps1.2.3.1.1 "><p id="p71134313316"><a name="p71134313316"></a><a name="p71134313316"></a>far_bg_qp_delta</p>
    </td>
    <td class="cellrowborder" valign="top" width="82.13000000000001%" headers="mcps1.2.3.1.2 "><p id="p9113113111312"><a name="p9113113111312"></a><a name="p9113113111312"></a>检测为离运动物体较远的拖尾与残留区域qpdelta调节：6个档位，实时统计的QP越大，qpdelta调整力度越大。</p>
    <p id="p511383117314"><a name="p511383117314"></a><a name="p511383117314"></a>默认值：2, 2, 2, 3, 3, 3</p>
    </td>
    </tr>
    </tbody>
    </table>

## SVAC3.0 语义分割功能注意事项<a name="ZH-CN_TOPIC_0000002524609245"></a>

-   点模式下编码性能受category\_num、aiseg\_num、point\_num三者乘积的影响，在符合芯片性能前提下最大支持48个对象。

    典型配置category\_num=1，aiseg\_num=48，point\_num=255，其他配置按照category\_num、aiseg\_num、point\_num三者乘积相等的原则换算即可。

-   框模式下编码性能受category\_num、aiseg\_num两者乘积的影响，在符合芯片性能前提下最大支持4590个对象。

    典型配置category\_num=18，aiseg\_num=255，其他配置按照category\_num、aiseg\_num两者乘积下相等原则换算。

-   点模式数据与框模式数据同时接收时，最大支持的对象个数为：点模式24个对象，框模式2295个对象。
-   用户若送入超过上述额定的对象数量，VENC可继续运行，但不保证性能。
-   除改变category\_num/aiseg\_num/point\_num的配置的方式外，控制携带语义分割点框信息的帧数量也可以提升性能。
-   性能受CPU负载影响，当CPU负载导致性能下降时，可通过减少单帧语义分割数据量或者隔帧附带语义分割信息的方式提升性能。
-   仅Hi3511CV100支持语义分割功能。

# 通路调试指南<a name="ZH-CN_TOPIC_0000001337952050"></a>

-   **[VI通路调试](#ZH-CN_TOPIC_0000001388631529)**  

-   **[VO通路调试](#ZH-CN_TOPIC_0000001338111658)**  

## VI通路调试<a name="ZH-CN_TOPIC_0000001388631529"></a>

-   通过proc信息中的valid\_width\(设备检测到有效的宽度\)、valid\_height（设备检测到有效的高度）、vfb\_height（设备检测前消隐的高度）、vbb\_height（设备检测后消隐的高度），计算ISP处理能力所允许的最大帧率max\_fps，计算方法为max\_fps = isp0\_freq /\(\(valid\_width + 64\) \* \(vfb\_height + valid\_height + vbb\_height\)\)。
-   遇到ISP处理能力足够，但还是有低带宽的情况，检查sensor序列原帧率。
-   将vicap viproc信息均打印，遇到“eof+overflow”可怀疑是写出低带宽。

## VO通路调试<a name="ZH-CN_TOPIC_0000001338111658"></a>

-   **[VO Color Bar使用说明](#ZH-CN_TOPIC_0000001338111710)**  

-   **[VO Color Bar配置](#ZH-CN_TOPIC_0000001388792017)**  

### VO Color Bar使用说明<a name="ZH-CN_TOPIC_0000001338111710"></a>

在VO Color Bar调试前需要保证VO输出通路正常，以DHD0输出HDMI逐行时序水平Color Bar为例：

```
bspmm 0x17a0d000 0xe0000011;
```

当开启color bar时，显示设备正常时会显示八条颜色各异的竖条，见下图。

![](figures/zh-cn_image_0000001388511653.png)

### VO Color Bar配置<a name="ZH-CN_TOPIC_0000001388792017"></a>

-   VO模块支持输出水平Color Bar和垂直Color Bar用于逐行和隔行不同场景下问题定位。
-   VO模块支持设备输出YUV格式和RGB格式的Color Bar，对于HDMI接口可设置设备输出YUV格式Color Bar。对于VGA接口可设置设备输出RGB格式Color Bar，然后关闭接口上CSC观察Color Bar是否正常。
-   在隔行时序和逐行时序输出时配置有差异，对于设备不支持逐行时序的，例如DSD0的配置，则选择使用隔行时序配置。
-   不同设备的配置的寄存器地址不一样，设备分别对应的寄存器地址如下，更多配置见[表1](#_Ref28612008)。

    ```
    DHD0:
    bspmm 0x17a0d000 0xe0000011     //打开逐行时序的YUV输出的水平Color Bar
    bspmm 0x17a0d000 0x80000011     //恢复Color Bar
    bspmm 0x17a0d000 0xc0000011     //打开逐行时序的RGB输出的水平Color Bar
    bspmd.l 0x17a0d520      //先读取当前的VGA接口输出的CSC配置，例如为0x00700600
    bspmm 0x17a0d520 0x00300600     //关闭CSC开关csc_en，第22BIT从1变成0.
    bspmm 0x17a0d520 0x00700600     //恢复CSC开关csc_en，第22BIT从0变成1.
    bspmm 0x17a0d000 0x80000011     //恢复Color Bar
    ```

**表 1**  VO Color配置表

<a name="_Ref28612008"></a>
<table><thead align="left"><tr id="row3134mcpsimp"><th class="cellrowborder" valign="top" width="41%" id="mcps1.2.4.1.1"><p id="p3136mcpsimp"><a name="p3136mcpsimp"></a><a name="p3136mcpsimp"></a>Color Bar场景</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.2.4.1.2"><p id="p3138mcpsimp"><a name="p3138mcpsimp"></a><a name="p3138mcpsimp"></a>配置Color Bar寄存器值</p>
</th>
<th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.2.4.1.3"><p id="p3140mcpsimp"><a name="p3140mcpsimp"></a><a name="p3140mcpsimp"></a>恢复Color Bar寄存器值</p>
</th>
</tr>
</thead>
<tbody><tr id="row3142mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.4.1.1 "><p id="p3144mcpsimp"><a name="p3144mcpsimp"></a><a name="p3144mcpsimp"></a>逐行时序+水平Cbar+YUV输出</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.4.1.2 "><p id="p3146mcpsimp"><a name="p3146mcpsimp"></a><a name="p3146mcpsimp"></a>0xe0000011</p>
</td>
<td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.2.4.1.3 "><p id="p3148mcpsimp"><a name="p3148mcpsimp"></a><a name="p3148mcpsimp"></a>0x80000011</p>
</td>
</tr>
<tr id="row3149mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.4.1.1 "><p id="p3151mcpsimp"><a name="p3151mcpsimp"></a><a name="p3151mcpsimp"></a>逐行时序+垂直Cbar+YUV输出</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.4.1.2 "><p id="p3153mcpsimp"><a name="p3153mcpsimp"></a><a name="p3153mcpsimp"></a>0xe0040011</p>
</td>
<td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.2.4.1.3 "><p id="p3155mcpsimp"><a name="p3155mcpsimp"></a><a name="p3155mcpsimp"></a>0x80000011</p>
</td>
</tr>
<tr id="row3156mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.4.1.1 "><p id="p3158mcpsimp"><a name="p3158mcpsimp"></a><a name="p3158mcpsimp"></a>隔行时序+水平Cbar+YUV输出</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.4.1.2 "><p id="p3160mcpsimp"><a name="p3160mcpsimp"></a><a name="p3160mcpsimp"></a>0xe0000001</p>
</td>
<td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.2.4.1.3 "><p id="p3162mcpsimp"><a name="p3162mcpsimp"></a><a name="p3162mcpsimp"></a>0x80000001</p>
</td>
</tr>
<tr id="row3163mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.4.1.1 "><p id="p3165mcpsimp"><a name="p3165mcpsimp"></a><a name="p3165mcpsimp"></a>隔行时序+垂直Cbar+YUV输出</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.4.1.2 "><p id="p3167mcpsimp"><a name="p3167mcpsimp"></a><a name="p3167mcpsimp"></a>0xe0040001</p>
</td>
<td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.2.4.1.3 "><p id="p3169mcpsimp"><a name="p3169mcpsimp"></a><a name="p3169mcpsimp"></a>0x80000001</p>
</td>
</tr>
<tr id="row3170mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.4.1.1 "><p id="p3172mcpsimp"><a name="p3172mcpsimp"></a><a name="p3172mcpsimp"></a>逐行时序+水平Cbar+RGB输出</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.4.1.2 "><p id="p3174mcpsimp"><a name="p3174mcpsimp"></a><a name="p3174mcpsimp"></a>0xc0000011</p>
</td>
<td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.2.4.1.3 "><p id="p3176mcpsimp"><a name="p3176mcpsimp"></a><a name="p3176mcpsimp"></a>0x80000011</p>
</td>
</tr>
<tr id="row3177mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.4.1.1 "><p id="p3179mcpsimp"><a name="p3179mcpsimp"></a><a name="p3179mcpsimp"></a>逐行时序+垂直Cbar+RGB输出</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.4.1.2 "><p id="p3181mcpsimp"><a name="p3181mcpsimp"></a><a name="p3181mcpsimp"></a>0xc0040011</p>
</td>
<td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.2.4.1.3 "><p id="p3183mcpsimp"><a name="p3183mcpsimp"></a><a name="p3183mcpsimp"></a>0x80000011</p>
</td>
</tr>
<tr id="row3184mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.4.1.1 "><p id="p3186mcpsimp"><a name="p3186mcpsimp"></a><a name="p3186mcpsimp"></a>隔行时序+水平Cbar+RGB输出</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.4.1.2 "><p id="p3188mcpsimp"><a name="p3188mcpsimp"></a><a name="p3188mcpsimp"></a>0xc0000001</p>
</td>
<td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.2.4.1.3 "><p id="p3190mcpsimp"><a name="p3190mcpsimp"></a><a name="p3190mcpsimp"></a>0x80000001</p>
</td>
</tr>
<tr id="row3191mcpsimp"><td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.4.1.1 "><p id="p3193mcpsimp"><a name="p3193mcpsimp"></a><a name="p3193mcpsimp"></a>隔行时序+垂直Cbar+RGB输出</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.4.1.2 "><p id="p3195mcpsimp"><a name="p3195mcpsimp"></a><a name="p3195mcpsimp"></a>0xc0040001</p>
</td>
<td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.2.4.1.3 "><p id="p3197mcpsimp"><a name="p3197mcpsimp"></a><a name="p3197mcpsimp"></a>0x80000001</p>
</td>
</tr>
</tbody>
</table>

# FMU<a name="ZH-CN_TOPIC_0000001549186825"></a>

-   **[FMU使用场景和影响说明](#ZH-CN_TOPIC_0000001622217501)**  

-   **[FMU使用WRAP模式出现malloc err的解决办法？](#ZH-CN_TOPIC_0000001622497157)**  

## FMU使用场景和影响说明<a name="ZH-CN_TOPIC_0000001622217501"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>Hi3516CV610/Hi3511CV100不支持FMU使用场景。

<a name="table05731132133410"></a>
<table><thead align="left"><tr id="row457414325344"><th class="cellrowborder" valign="top" width="5.4905490549054905%" id="mcps1.1.6.1.1"><p id="p35741832183418"><a name="p35741832183418"></a><a name="p35741832183418"></a>模式</p>
</th>
<th class="cellrowborder" valign="top" width="18.401840184018404%" id="mcps1.1.6.1.2"><p id="p1557410324343"><a name="p1557410324343"></a><a name="p1557410324343"></a>使用场景</p>
</th>
<th class="cellrowborder" valign="top" width="23.42234223422342%" id="mcps1.1.6.1.3"><p id="p1574133253415"><a name="p1574133253415"></a><a name="p1574133253415"></a>优势</p>
</th>
<th class="cellrowborder" valign="top" width="18.901890189018903%" id="mcps1.1.6.1.4"><p id="p20574103263412"><a name="p20574103263412"></a><a name="p20574103263412"></a>劣势</p>
</th>
<th class="cellrowborder" valign="top" width="33.78337833783379%" id="mcps1.1.6.1.5"><p id="p8939175055610"><a name="p8939175055610"></a><a name="p8939175055610"></a>特别说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row82001386410"><td class="cellrowborder" valign="top" width="5.4905490549054905%" headers="mcps1.1.6.1.1 "><p id="p72008388418"><a name="p72008388418"></a><a name="p72008388418"></a>OFF</p>
</td>
<td class="cellrowborder" valign="top" width="18.401840184018404%" headers="mcps1.1.6.1.2 "><p id="p52005387419"><a name="p52005387419"></a><a name="p52005387419"></a>适用于所有场景、所有功能组合。</p>
</td>
<td class="cellrowborder" valign="top" width="23.42234223422342%" headers="mcps1.1.6.1.3 "><p id="p13200338194114"><a name="p13200338194114"></a><a name="p13200338194114"></a>性能最高、场景最全</p>
</td>
<td class="cellrowborder" valign="top" width="18.901890189018903%" headers="mcps1.1.6.1.4 "><p id="p520019382410"><a name="p520019382410"></a><a name="p520019382410"></a>内存最多、带宽最大</p>
</td>
<td class="cellrowborder" rowspan="3" valign="top" width="33.78337833783379%" headers="mcps1.1.6.1.5 "><p id="p61781823153111"><a name="p61781823153111"></a><a name="p61781823153111"></a>多sensor输入的多路数据场景下FMU有WRAP、DIRECT、OFF两种或两种以上组合方式时，viproc、vpss、venc模块性能（直观体现就是帧率）会受到多路组合的分辨率、帧率、功能等因素的综合影响而比单路下降更多，极个别场景可能影响很大。因此多路组合场景如果帧率不满足场景要求时建议切换到全OFF模式。</p>
<p id="p6688165312116"><a name="p6688165312116"></a><a name="p6688165312116"></a>备注：使用mpi接口送帧，等同于OFF模式。</p>
</td>
</tr>
<tr id="row9574103210349"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p1557415323347"><a name="p1557415323347"></a><a name="p1557415323347"></a>WRAP</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p15574163273411"><a name="p15574163273411"></a><a name="p15574163273411"></a>有场景约束，参考&lt;PQTools&gt; 中"PQ FMU Tool"建议</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p15574183215347"><a name="p15574183215347"></a><a name="p15574183215347"></a>可节省DDR占用：无需分配完整一帧buffer</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p16450175585716"><a name="p16450175585716"></a><a name="p16450175585716"></a>比OFF模式性能会下降5%~10%左右。</p>
</td>
</tr>
<tr id="row55741432173416"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p155747324347"><a name="p155747324347"></a><a name="p155747324347"></a>DIRECT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p20558172412413"><a name="p20558172412413"></a><a name="p20558172412413"></a>有场景约束，参考&lt;PQTools&gt; 中"PQ FMU Tool"建议</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><a name="ul16505152020503"></a><a name="ul16505152020503"></a><ul id="ul16505152020503"><li>可节省DDR占用：无需分配buffer</li></ul>
<a name="ul1443182715015"></a><a name="ul1443182715015"></a><ul id="ul1443182715015"><li>可节省带宽占用：direct帧不占带宽，节省带宽 2*帧率*帧数据size</li></ul>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p15908147142710"><a name="p15908147142710"></a><a name="p15908147142710"></a>比OFF模式性能会下降5%~10%左右。</p>
</td>
</tr>
</tbody>
</table>

【说明】

FMU性能下降是相对模块极限性能来说的。如果产品场景并没有用满viproc、vpss、venc模块的性能，则开启FMU可能感知不到模块性能下降或者下降非常少。

## FMU使用WRAP模式出现malloc err的解决办法？<a name="ZH-CN_TOPIC_0000001622497157"></a>

【现象1】OT\_VI\_ONLINE\_VPSS\_OFFLINE模式下，viproc-vpss之间使用OT\_FMU\_MODE\_WRAP模式容易出现malloc err报错。

【现象2】 OT\_VI\_ONLINE\_VPSS\_ONLINE模式下，vpss-venc之间使用OT\_FMU\_MODE\_WRAP模式容易出现malloc err报错。

【说明】两个模式都是因为卷绕buffer不够大导致，需要将卷绕buffer分大一些。

文件<ot\_buffer.h\>中的接口“ot\_common\_get\_fmu\_wrap\_page\_num”只适合计算vi-vpss之间是offline模式下使用fmu功能的卷绕buffer大小。当vi-vpss之间是online模式时，卷绕buffer大小跟sensor消隐区时间长短、编码路数、编码中码流分辨率、编码小码流分辨率等因素关系极大，无法精确计算。举个例子，假设消隐区时间很短，编码在消隐区不能把中码流和小码流编完及时切换到FMU通道，则需要较大的缓存buffer缓存已经开始采集的新帧数据，否则buffer不够大就会导致程序报错丢帧。

【解决】将卷绕buffer分大一些，实际需要多大需根据场景实测，建议至少分配半帧高度的卷绕buffer。

# 卷绕<a name="ZH-CN_TOPIC_0000001909205937"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>Hi3511CV100不支持卷绕使用场景。

-   **[VI卷绕](#ZH-CN_TOPIC_0000001901172826)**  

-   **[VPSS卷绕](#ZH-CN_TOPIC_0000001939612229)**  

## VI卷绕<a name="ZH-CN_TOPIC_0000001901172826"></a>

【现象1】单路开启VI卷绕，卷绕行号过小，运行过程中报卷绕溢出错误。

【分析1】若配置的VI卷绕行函数远小于计算公式计算的值，因CPU波动产生调度问题时，过小的卷绕行会发生溢出错误。

【解决1】使用卷绕计算公式计算卷绕行。

【现象2】接入时报卷绕前错误。

【分析2】卷绕帧提前发送，出现时序不完整时会报前卷绕错误。

【解决2】排查时序配置。

【现象3】双路SENSOR从模式卷绕下，报卷绕溢出错误。

【分析3】一般是卷绕行配置过小，或者两路从模式信号帧起始GAP不对导致。

【解决3】排查SENSOR从模式配置，看proc信息中的pts\_gap是否符合预期；例如两路分辨率一致时，两路的pts\_gap应一致。

## VPSS卷绕<a name="ZH-CN_TOPIC_0000001939612229"></a>

【现象1】大码流开卷绕，同时开小码流编码，运行一段时间后会出现小码流通道VB队列占满（VB占用多）和VPSS送帧时因为队列满丢帧等问题，无法消除。

【分析1】其他通道开了重编，但是有卷绕通道的情况下开重编的通道得不到连续两次调度，导致无法及时处理。

【解决1】VEDU通道存在VPSS-VENC处于卷绕低延时，则其他通道都不开重编（最大重编次数设置为0），否则会出现VB队列占满（VB占用多）和VPSS送帧时因为队列满丢帧等问题。

【现象2】VPSS全在线情况下，与VEDU大码流通路开卷绕，同时开多路小码流编码，总体性能需求在芯片规格范围内，但是大码流通路一直报miss start丢帧。

【分析2】小码流编码在消隐区完成，消隐区时间短小码流不能完成编码，导致大码流处理不及时丢帧。

【解决2】需要前级时序保证合理，消隐区时间内能完成小码流编码。

【现象3】VPSS全在线情况下，开卷绕，业务压力大的情况下，VENC log报miss start、ring back、ring buf full中断丢帧。nolog版本可以查看VENC proc信息中的venc wrap info小节，miss start、ring back、ring buf full字段对应的计数值会增加。

【分析3】卷绕buf较小导致后级无法跟上前级模块。

【解决3】根据实际情况合理增大VPSS卷绕buf line及buf size。

【现象4】离线通路帧率较高，VPSS-VENC从非卷绕切换到卷绕时，出现编码报time\_ref err。

【分析4】非卷绕时VPSS在完成帧时送给VENC，卷绕时VPSS在硬件启动前就发送帧给VENC。因此非卷绕切换为卷绕时，可能前一个非卷绕帧还未做完，此时编码已收到新帧，后续才收到上一非卷绕帧，导致time\_ref错误，编码丢掉最后一个非卷绕帧。

【解决4】此报错可不关注，或者在切换时业务代码增加适当延时。

【现象5】卷绕情况下，VENC的总性能达不到宣称性能

【分析5】卷绕情况下，VENC受前级反压，工作时间可能变长。比如前级开启WDR的情况下，时序有效区变长，导致VENC工作完成一帧的时间变长，导致实际处理的总性能下降。

【解决5】受到工作原理约束，无法规避。

# 其它<a name="ZH-CN_TOPIC_0000001338271650"></a>

-   **[动态库](#ZH-CN_TOPIC_0000001337952074)**  

-   **[红外模式下编码块效应明显如何解决](#ZH-CN_TOPIC_0000001338431638)**  

-   **[OSD的透明度和颜色问题](#ZH-CN_TOPIC_0000001338431550)**  

-   **[VGS实现画中画功能](#ZH-CN_TOPIC_0000001697291213)**  

-   **[启动VI部分通道黑屏问题](#ZH-CN_TOPIC_0000001388511605)**  

-   **[回放模式下反压VDEC失败问题](#ZH-CN_TOPIC_0000001388791989)**  

-   **[MIPI\_RX管脚复用配置问题](#ZH-CN_TOPIC_0000001388631565)**  

-   **[VI用户图片使用的软件定时器](#ZH-CN_TOPIC_0000001337952022)**  

-   **[EARLY/ EARLY\_END模式下early\_line配置建议](#ZH-CN_TOPIC_0000001388792033)**  

-   **[在线WDR模式输出画面分层或者抖动问题](#ZH-CN_TOPIC_0000001583178712)**  

-   **[VI PIPE低延时one\_buffer功能低延时行号配置问题](#ZH-CN_TOPIC_0000002266537033)**  

-   **[USB虚拟网络传输码流性能优化问题](#ZH-CN_TOPIC_0000002521909198)**  

-   **[Hi3511CV100PCIe Gen3 x2连接时，可能会导致其他媒体模块性能下降](#ZH-CN_TOPIC_0000002552909161)**  

-   **[Hi3511CV100网络接收码流后做转码可能出现丢帧](#ZH-CN_TOPIC_0000002599342499)**  

## 动态库<a name="ZH-CN_TOPIC_0000001337952074"></a>

-   **[为什么使用静态编译方式编译应用程序无法使用动态库](#ZH-CN_TOPIC_0000001388511545)**  

-   **[为什么使用libss\_upvqe.a和libss\_dnvqe.a动态编译时出现重定义](#ZH-CN_TOPIC_0000001388792021)**  

### 为什么使用静态编译方式编译应用程序无法使用动态库<a name="ZH-CN_TOPIC_0000001388511545"></a>

【现象】

客户A现行文件系统/执行程序都是使用静态编译方式编译，以至于不能使用版本发布的动态库。

【分析】

当前ARM-Linux-GCC提供了3种编译方式，分别是静态编译，动态编译，半静态编译。其中：

-   静态编译\(-static -pthread -lrt -ldl\)将会将libc, libpthread, librt, libdl都编译到执行程序中，这样的编译方式将会不依赖任何系统动态库（即可独立执行），但无法使用动态库系统。
-   动态编译\(普通编译\)将会采取链接系统库的方式去链接/lib目录下的系统动态库，这样编译出来的程序需要依赖系统动态库，优点是系统动态库可以被多个可执行程序共用，如/bin目录下的busybox，mount等。
-   半静态编译\(-static-libgcc -static-libstdc++ -L. -pthread -lrt -ldl\)则会将gcc以及stdc++编译到可执行程序中去，其他系统库依然依赖系统动态库。这种编译方式，可以使用动态库系统，但是依然需要在系统目录下放置libc, libpthread, librt, libdl等文件。

【解决】

采取动态编译方式，在/lib目录下放置动态库依赖的系统文件ld-uClibc.so.0, libc.so.0, libpthread.so.0, librt.so.0, libdl.so.0即可。

### 为什么使用libss\_upvqe.a和libss\_dnvqe.a动态编译时出现重定义<a name="ZH-CN_TOPIC_0000001388792021"></a>

【现象】

客户B使用音频组件库的libss\_upvqe.a和libss\_dnvqe.a编译成一个动态库，编译时发生重定义报错，编译语句为：

```
$(CC) -shared -o $@ -L. -Wl,--whole-archive libss_upvqe.a libss_dnvqe.a -Wl,--no-whole-archive
```

【分析】

libss\_upvqe.a和libss\_dnvqe.a中，都使用了一些共同的功能模块，以达到代码重用以及模块化的目的，并可以在编译成elf文件时节省文件空间。

在使用静态库编译动态库时，有3种方式：

-   直接使用-l方式编译，编译语句为：

    ```
    $(CC) -shared -o libshare.so -L. -lss_upvqe -lss_dnvqe
    ```

    该编译为链接编译，该方式编译生成后的libshare.so将不会链入静态库的函数符号；

-   使用-Wl,--whole-archive编译，编译语句为：

    ```
    $(CC) -shared -o $@ -L. -Wl,--whole-archive libss_upvqe.a libss_dnvqe.a -Wl,--no-whole-archive
    ```

    该编译方式能够将静态库中的函数符号都编译到libshare.so中，但是这种编译方式存在限制，libss\_upvqe.a和libss\_dnvqe.a中不能有同名的函数；

-   先将.a库分别拆成.o，再行编译.so，编译语句为：

    ```
    LIB_PATH = ./
    EXTERN_OBJ_DIR = ./EXTERN_OBJ
    LIBUPVQE_NAME = libss_upvqe.a
    LIBDNVQE_NAME = libss_dnvqe.a
    EXTERN_OBJ = $(EXTERN_OBJ_DIR)/*.o
    all: pre_mk $(TARGET) pre_clr
    pre_mk:
            @mkdir -p $(EXTERN_OBJ_DIR);
            @cp $(LIB_PATH)$(LIBUPVQE_NAME) $(EXTERN_OBJ_DIR);
            @cd $(EXTERN_OBJ_DIR); $(AR) -x $(LIBUPVQE_NAME);
            @cp $(LIB_PATH)$(LIBDNVQE_NAME) $(EXTERN_OBJ_DIR);
            @cd $(EXTERN_OBJ_DIR); $(AR) -x $(LIBDNVQE_NAME);
            
    $(TARGET):
            #$(CC) -shared -o $@ -L. libss_upvqe.so libss_dnvqe.so
            $(CC) -shared -o $@ -L. $(EXTERN_OBJ)
            
    pre_clr:
    @rm -rf $(EXTERN_OBJ_DIR);
    ```

>![](public_sys-resources/icon-note.gif) **说明：** 
>这种编译方式，则是先将libss\_upvqe.a和libss\_dnvqe.a分别先拆分成.o，再通过.o编译成.so文件。该方式能够将静态库中的函数符号加入.so文件中，并不会产生同名函数冲突。

【解决】

客户B编译时，采取了第二种编译方式，但是受限于libss\_upvqe.a和libss\_dnvqe.a中存在同名的函数，导致编译时报了重定义错误。基于此，客户可以使用第一种或者第三种编译方式，都可以顺利地生成libshare.so文件。

## 红外模式下编码块效应明显如何解决<a name="ZH-CN_TOPIC_0000001338431638"></a>

【现象】

在红外模式下，3DNR模块的IES强度较高时，画面整体毛刺感比较强烈。而在该模式下的画面纹理较少，因此这种毛刺感会造成平坦区域相对而言没有那么平坦，加大编码器压力。同时在光线变化的时候，帧与帧之间的亮度变化较大，因此在光线变化（例如人物走动，镜头遮挡等）产生时，编码器压力也会比较大。

【解决】

将3DNR模块中的IES在红外模式下设置为0（默认为4），该方法可显著提高红外模式下的编码效率。同时为了加强一定的去噪能力，将强去噪通道的TFR（HTFR）设置为56。

## OSD的透明度和颜色问题<a name="ZH-CN_TOPIC_0000001338431550"></a>

【现象】

-   RGN打overlay到VPSS，像素格式ARGB4444，颜色0xffff透明度值达到最大，但图像还是有点透明。
-   RGN打overlay、或者vgs打osd，白色纯色块，出来纯色块颜色偏淡。

【说明】

OSD支持像素格式有ARGB1555、ARGB4444、ARGB8888，芯片处理都是转为8bit，但是由于ARGB1555、ARGB4444每位元素都不够8位，逻辑会对它们进行移位，补足8位，精度不匹配，导致：透明度值达到最大，但图像还是有点透明、或纯色块颜色偏淡等现象。

## VGS实现画中画功能<a name="ZH-CN_TOPIC_0000001697291213"></a>

【现象】

有画中画实现需求。

【说明】

-   VGS实现画中画流程如[图1](#fig2072751105615)所示，输入A\(VB1\),B\(VB2\)两张图，目的是裁切A图中某个区域得到VB3，将VB3中的图像经过旋转后得到VB4，最终将VB4中的图像叠加至B\(VB2\)图中。

    >![](public_sys-resources/icon-notice.gif) **须知：** 
    >在[图1](#fig2072751105615)的 “3 ss\_mpi\_vgs\_add\_scale\_task”，task\_attr中输入图像img\_in是VB4的小图，输出图像img\_out是VB2的大图，在提交任务前需将img\_out修改为小图宽高（若需实现叠加的位置可以变化，那需要计算物理地址偏移），执行完scale任务后再还原为大图的宽高（若叠加位置变化，物理地址也需要还原），此时VB2中的大图中则在指定位置有VB4中相同小图存在，实现画中画功能。

    **图 1**  VGS实现画中画流程（输入A图和B图）<a name="fig2072751105615"></a>  
    ![](figures/VGS实现画中画流程（输入A图和B图）.png "VGS实现画中画流程（输入A图和B图）")

-   若需要将A图中某一区域图像裁剪放大旋转后再叠加到A图中，可选择[图2](#fig14710124995416)所示方式

    **图 2**  VGS实现画中画流程（仅输入A图）<a name="fig14710124995416"></a>  
    ![](figures/VGS实现画中画流程（仅输入A图）.png "VGS实现画中画流程（仅输入A图）")

-   若小图的左上角在大图中的坐标为（x,y），此时ss\_mpi\_vgs\_add\_scale\_task中img\_out物理地址修改的计算公式为：
    -   当非压缩planar420时

        task\_attr.img\_out.video\_frame.phys\_addr\[0\] += \(y \* task\_attr.img\_out.video\_frame.stride\[0\] +  x\);

        task\_attr.img\_out.video\_frame.phys\_addr\[1\] += \(y \* task\_attr.img\_out.video\_frame.stride\[1\] +  x\);

    -   当非压缩semiplanar420时

        task\_attr.img\_out.video\_frame.phys\_addr\[0\] += \(y \* task\_attr.img\_out.video\_frame.stride\[0\] +  x\);

        task\_attr.img\_out.video\_frame.phys\_addr\[1\] += \(y \* task\_attr.img\_out.video\_frame.stride\[1\] \>\> 1 +  x\);

## 启动VI部分通道黑屏问题<a name="ZH-CN_TOPIC_0000001388511605"></a>

【现象】

双沿模式下，业务起来后VI部分通道无图像。

【说明】

请勿修改驱动默认配置时钟的顺序，顺序错乱，可能导致芯片逻辑异常，AD时钟切换前，保证VI设备处于复位状态。

## 回放模式下反压VDEC失败问题<a name="ZH-CN_TOPIC_0000001388791989"></a>

【现象】

VDEC-VPSS-VO（1080P@60）回放通路下，VDEC帧率远高于VPSS帧率。

【说明】

在VDEC-VPSS-后级模块回放通路下，如果后级模块从vpss取帧及时，并有丢帧，使得vpss buf一直没满，就不会造成反压。例如：VO输出时序为1080P@60时，VDEC输出前后两帧PTS差值小于1/60秒时，VO会丢弃新帧，不会造成VDEC反压。

**注意：**VPSS设置为USER模式下也不会造成VDEC反压。

## MIPI\_RX管脚复用配置问题<a name="ZH-CN_TOPIC_0000001388631565"></a>

【现象】

MIPI模式时候，管脚复用被误配置为CMOS管脚，会导致MIPI\_RX的PHY被烧毁。

【说明】

在MIPI模式时候，管脚复用被误配置为CMOS管脚，将会出现烧坏MIPI\_RX的逻辑，因此MIPI\_RX在配置MIPI接口时候会强制管脚复用为MIPI\_RX管脚，避免MIPI\_RX的PHY被烧毁。

## VI用户图片使用的软件定时器<a name="ZH-CN_TOPIC_0000001337952022"></a>

【现象】

VI启用用户图片后，帧率可能会有波动。

【说明】

Hi3519DV500/Hi3516CV610用户图片使用的是内核自带软件定时器，精度会有波动。

## EARLY/ EARLY\_END模式下early\_line配置建议<a name="ZH-CN_TOPIC_0000001388792033"></a>

【现象】

EARLY/EARLY\_END模式下early\_line配置受系统响应及时性影响，会存在较大波动。提供EARLY中断响应时真实的cur\_line和历史最小的min\_line，提供配置early\_line的参考。

【说明】

![](figures/111.png)

当cur\_line/min\_line为负数，表示响应时间跨帧到下一个帧起始之后；cur\_line/min\_line为0表示下一帧正在采集第0行的位置。

根据proc中的min\_line辅助信息，如果min\_line为负值或0值，实际参考设置的行号为：当前设置early\_line行号+跨帧到下帧的行数（绝对值）+消隐区的行数+预留安全值（安全值可以根据经验设置），即为early\_line（最小值为40）应该设置的数值；如果min\_line为正值，实际参考设置的行号可减小，满足安全设计值要求，可以达到省占用VB时间的目的。

或者可以使用以下方法训练得到应该设置的行数值： early\_line设置偏大（可为高度的2/3或者3/4），此时可以训练得到最差情况的early\_line值，实际参考设置的行号为：设置early\_line值-min\_line+预留安全值。

## 在线WDR模式输出画面分层或者抖动问题<a name="ZH-CN_TOPIC_0000001583178712"></a>

【现象】

在线WDR模式，配置了wdr 卷绕行数，输出的画面分层或者抖动。

【说明】

在线行模式WDR cache\_line 表示离线PIPE数据可缓存的最大行数，需要根据带宽的使用情况和sensor的曝光行差等因素来调节到合适值，推荐配置为pipe输出高度的一半。若cache\_line配置过小，可能导致在线PIPE追上离线PIPE写出数据，导致WDR融合错行，画面分层或者抖动等现象。

## VI PIPE低延时one\_buffer功能低延时行号配置问题<a name="ZH-CN_TOPIC_0000002266537033"></a>

【现象】使能PIPE低延时one buffer功能后，若低延时行号配置太大，图像会出现花屏，若低延时行号配置太小，VIPROC的处理时间会变长导致后端模块省VB效果变差。因此需要配置一个合适的低延时行号。

【说明】业务运行时，VI的PROC信息会提供一个参考的低延时行号one\_buf\_max\_line，该值的计算依赖时序帧率。由于运行过程中驱动统计的帧率不完全准确，帧率波动时提供的值会出现误差。因此提供一个简单的计算公式。

1.  T1 = \(width+192\) \* height / 2 / Freq\_viproc; 其中width为图像宽度，height为图像高度， Freq\_viproc为viproc的时钟频点（单位M：默认264M）;
2.  T2 = 1000000 / fps / \(height + vbb\_height\) \* \(height- low\_delay\_line\) ; 其中fps为时序帧率，height为图像高度，vbb\_height为垂直后消隐区，low\_delay\_line即为需要配置的低延时行。
3.  T1 < T2， 计算出最大的low\_delay\_line，考虑CPU波动，one\_buf\_max\_line = low\_delay\_line \* 9 / 10即为最大低延时行号。

## USB虚拟网络传输码流性能优化问题<a name="ZH-CN_TOPIC_0000002521909198"></a>

【现象】SS928V100作为主片，通过USB虚拟网络传输码流时，会概率性出现虚拟网络速率时延高的情况，导致从片业务接收端的帧率不稳定。因此需要针对该问题进行性能优化。

【说明】可以参考《[性能╱带宽╱延时╱内存调优指南](https://idp.huawei.com/idp-designer-war/design?op=edit#)》性能调优章节，落入 dwc3中断绑核和提高dwc3线程\(fifo\)优先级措施来改善该问题。

## Hi3511CV100PCIe Gen3 x2连接时，可能会导致其他媒体模块性能下降<a name="ZH-CN_TOPIC_0000002552909161"></a>

【现象】PCIe Gen3 x2连接并传输数据，导致其他媒体模块性能下降，达不到宣称性能。

【说明】PCIe Gen3 x2传输数据时，瞬时读写DDR次数过高，反压了其他媒体模块。

【解决方法】

可以按如下方式将PCIe端口的平均带宽限制到对应大小：

bspmm 0x11140700 0xc1270000    \#750M

bspmm 0x11140700 0xc13B0000    \#800M

bspmm 0x11140700 0xc1620000    \#900M

bspmm 0x11140700 0xc18a0000    \#1000M

## Hi3511CV100网络接收码流后做转码可能出现丢帧<a name="ZH-CN_TOPIC_0000002599342499"></a>

【现象】Hi3511CV100网络接收码流，先解码后送编码，出现丢帧的现象

【说明】主要是由于用户送解码的帧间隔不均匀，导致瞬时需要更多的缓冲VB

【解决方法】有两种解决方法：

-   增加VB数量，确保各模块都能正常获取到VB；
-   在送解码前做码流缓冲，然后使用定时器均匀地将码流发送到解码模块，必要时将内核的HZ值调整至更高（例如1000），以达到更加精细的送帧间隔时间控制。

