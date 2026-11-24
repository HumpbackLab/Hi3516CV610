---
docs-build.title: RTC 应用指南
---

# 前言<a name="ZH-CN_TOPIC_0000001481691388"></a>

**概述<a name="section4537382116410"></a>**

本文档主要介绍RTC的校准方案，确保RTC计时准确。

>![](public_sys-resources/icon-note.gif) **说明：** 
>未有特殊说明，Hi3516DV500与Hi3519DV500、Hi3516CV608与Hi3516CV610内容完全一致。

**产品版本<a name="section1356919128576"></a>**

与本文档相对应的产品版本如下。

<a name="table1857021285714"></a>
<table><thead align="left"><tr id="row10739191212574"><th class="cellrowborder" valign="top" width="31.759999999999998%" id="mcps1.1.3.1.1"><p id="p18739151275713"><a name="p18739151275713"></a><a name="p18739151275713"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68.24%" id="mcps1.1.3.1.2"><p id="p2739151235719"><a name="p2739151235719"></a><a name="p2739151235719"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row12884218104513"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p1188421812452"><a name="p1188421812452"></a><a name="p1188421812452"></a>Hi3519D</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p188842188454"><a name="p188842188454"></a><a name="p188842188454"></a>V500</p>
</td>
</tr>
<tr id="row1534233459"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p85320233452"><a name="p85320233452"></a><a name="p85320233452"></a>Hi3516D</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p1153623114514"><a name="p1153623114514"></a><a name="p1153623114514"></a>V500</p>
</td>
</tr>
<tr id="row78341225187"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row1833052912916"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p995820281114"><a name="p995820281114"></a><a name="p995820281114"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p139582211113"><a name="p139582211113"></a><a name="p139582211113"></a>V610</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section4378592816410"></a>**

本文档（本指南）主要适用技术支持工程师。

**符号约定<a name="section133020216410"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table2622507016410"></a>
<table><thead align="left"><tr id="row1530720816410"><th class="cellrowborder" valign="top" width="20.580000000000002%" id="mcps1.1.3.1.1"><p id="p6450074116410"><a name="p6450074116410"></a><a name="p6450074116410"></a><strong id="b2136615816410"><a name="b2136615816410"></a><a name="b2136615816410"></a>符号</strong></p>
</th>
<th class="cellrowborder" valign="top" width="79.42%" id="mcps1.1.3.1.2"><p id="p5435366816410"><a name="p5435366816410"></a><a name="p5435366816410"></a><strong id="b5941558116410"><a name="b5941558116410"></a><a name="b5941558116410"></a>说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1372280416410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p3734547016410"><a name="p3734547016410"></a><a name="p3734547016410"></a><a name="image2670064316410"></a><a name="image2670064316410"></a><span><img class="" id="image2670064316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001532451189.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p1757432116410"><a name="p1757432116410"></a><a name="p1757432116410"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row466863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1432579516410"><a name="p1432579516410"></a><a name="p1432579516410"></a><a name="image4895582316410"></a><a name="image4895582316410"></a><span><img class="" id="image4895582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001481371800.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p959197916410"><a name="p959197916410"></a><a name="p959197916410"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row123863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1232579516410"><a name="p1232579516410"></a><a name="p1232579516410"></a><a name="image1235582316410"></a><a name="image1235582316410"></a><span><img class="" id="image1235582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001532691629.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p123197916410"><a name="p123197916410"></a><a name="p123197916410"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row5786682116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p2204984716410"><a name="p2204984716410"></a><a name="p2204984716410"></a><a name="image4504446716410"></a><a name="image4504446716410"></a><span><img class="" id="image4504446716410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001532811265.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4388861916410"><a name="p4388861916410"></a><a name="p4388861916410"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p1238861916410"><a name="p1238861916410"></a><a name="p1238861916410"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row2856923116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p5555360116410"><a name="p5555360116410"></a><a name="p5555360116410"></a><a name="image799324016410"></a><a name="image799324016410"></a><span><img class="" id="image799324016410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001532571149.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4612588116410"><a name="p4612588116410"></a><a name="p4612588116410"></a>对正文中重点信息的补充说明。</p>
<p id="p1232588116410"><a name="p1232588116410"></a><a name="p1232588116410"></a>“说明”不是安全警示信息，不涉及人身、设备及环境伤害信息。</p>
</td>
</tr>
</tbody>
</table>

**修订记录<a name="section1635413195820"></a>**

修订记录累积了每次文档更新的说明。最新版本的文档包含以前所有文档版本的更新内容。

<a name="table63551312589"></a>
<table><thead align="left"><tr id="row20582183175815"><th class="cellrowborder" valign="top" width="18.3018301830183%" id="mcps1.1.4.1.1"><p id="p105821331155817"><a name="p105821331155817"></a><a name="p105821331155817"></a>修订日期</p>
</th>
<th class="cellrowborder" valign="top" width="12.26122612261226%" id="mcps1.1.4.1.2"><p id="p175827313584"><a name="p175827313584"></a><a name="p175827313584"></a>版本</p>
</th>
<th class="cellrowborder" valign="top" width="69.43694369436943%" id="mcps1.1.4.1.3"><p id="p16582143117581"><a name="p16582143117581"></a><a name="p16582143117581"></a>修订说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row85851931105810"><td class="cellrowborder" valign="top" width="18.3018301830183%" headers="mcps1.1.4.1.1 "><p id="p165856313582"><a name="p165856313582"></a><a name="p165856313582"></a><span id="ph20743949595"><a name="ph20743949595"></a><a name="ph20743949595"></a>2026-06-30</span></p>
</td>
<td class="cellrowborder" valign="top" width="12.26122612261226%" headers="mcps1.1.4.1.2 "><p id="p15866317581"><a name="p15866317581"></a><a name="p15866317581"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="69.43694369436943%" headers="mcps1.1.4.1.3 "><p id="p158610312587"><a name="p158610312587"></a><a name="p158610312587"></a>第1次临时版本发布</p>
</td>
</tr>
</tbody>
</table>

# 概述<a name="ZH-CN_TOPIC_0000001481531424"></a>

-   **[RTC芯片分类](#ZH-CN_TOPIC_0000001532451181)**  

-   **[RTC工作模式](#ZH-CN_TOPIC_0000001532811253)**  

## RTC芯片分类<a name="ZH-CN_TOPIC_0000001532451181"></a>

常见的RTC芯片，大致可分为三类：

-   非集成RTC：只有RTC计时电路，不集成晶体、不集成温度补偿电路。这类芯片的计时精度主要取决于外接晶体的精度，而且受温度影响较大。通常在室温环境下，计时精度较高；随着温度升高或降低，计时偏差逐渐增大。
-   集成晶体的RTC：将RTC计时电路与晶体集成，但没有温度补偿电路。这类芯片在室温环境下，计时精度更高。但仍然无法消除温度的影响。
-   集成RTC：将RTC计时电路、晶体、温度补偿电路（含温度传感器）都集成在一颗芯片中，出厂时进行调教。这类RTC的计时精度可以做到很高，且由于温补电路的作用，受环境温度的影响很小。

## RTC工作模式<a name="ZH-CN_TOPIC_0000001532811253"></a>

内置RTC可支持固定分频模式：

-   与非集成RTC相同，内置RTC的时钟直接采用外部晶体与振荡电路产生的经过分频后的时钟，工作时分频比固定不变。这种工作模式下，RTC计时精度取决于外接晶体的频率精度，而且受环境温度影响。在非集成RTC这类芯片适用的场景，可以选择内置RTC替代外置非集成RTC，节省一些器件成本。
-   HI3519DV500 RTC无内置温度补偿电路，只支持工作在固定分频模式，若RTC时钟的频偏较大，可通过调节RTC的分频系数来微调RTC的时钟频率。对计时精度有严格要求的客户，建议选择集成晶体的RTC，或者带有温度补偿的RTC。

# RTC的硬件参考电路<a name="ZH-CN_TOPIC_0000001481531420"></a>

-   **[硬件参考电路](#ZH-CN_TOPIC_0000001532571141)**  

-   **[选择晶体](#ZH-CN_TOPIC_0000001532571137)**  

-   **[选择电容](#ZH-CN_TOPIC_0000001532691617)**  

## 硬件参考电路<a name="ZH-CN_TOPIC_0000001532571141"></a>

RTC的硬件参考电路如[图1](#fig166071839818)所示，主要涉及晶体和电容的选择。

**图 1**  RTC晶体的硬件参考电路<a name="fig166071839818"></a>  
![](figures/RTC晶体的硬件参考电路.png "RTC晶体的硬件参考电路")

## 选择晶体<a name="ZH-CN_TOPIC_0000001532571137"></a>

选择晶体需要注意以下几个指标：

-   标准负载电容（Load capacitance/CL）：晶体的标准负载电容，晶体对负载电容有着严格的规定，只有实际负载电容和晶体的SPEC中的负载电容一致时，晶体频率才能达到标称频率。
-   串联电阻（Series resistance/Rs/ESR）：晶体的谐振腔等效串联电阻，当ESR越大，表示晶体越难以驱动。晶体规格中会指出Rs的典型值与最大值。

    芯片晶体振荡电路适用于Rs最大值<70KΩ的晶体。

-   最大驱动级别（Max Drive Level/DL）：表示晶体最大的振荡幅度，当振荡幅度超过一定幅度时，晶体容易发生损坏。

晶体选型约束，如[表1](#table66952590)所示。

**表 1**  晶体选型约束表

<a name="table66952590"></a>
<table><thead align="left"><tr id="row18966447"><th class="cellrowborder" valign="top" width="25.82545213207234%" id="mcps1.2.7.1.1"><p id="p13896948558"><a name="p13896948558"></a><a name="p13896948558"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="17.554338808694208%" id="mcps1.2.7.1.2"><p id="p1262405116516"><a name="p1262405116516"></a><a name="p1262405116516"></a>符号</p>
</th>
<th class="cellrowborder" valign="top" width="13.2818981251037%" id="mcps1.2.7.1.3"><p id="p59887278"><a name="p59887278"></a><a name="p59887278"></a>MIN</p>
</th>
<th class="cellrowborder" valign="top" width="10.502737680438027%" id="mcps1.2.7.1.4"><p id="p19031382"><a name="p19031382"></a><a name="p19031382"></a>TYP</p>
</th>
<th class="cellrowborder" valign="top" width="12.950058072009291%" id="mcps1.2.7.1.5"><p id="p65146958"><a name="p65146958"></a><a name="p65146958"></a>MAX</p>
</th>
<th class="cellrowborder" valign="top" width="19.88551518168243%" id="mcps1.2.7.1.6"><p id="p42412222"><a name="p42412222"></a><a name="p42412222"></a>单位</p>
</th>
</tr>
</thead>
<tbody><tr id="row46165683"><td class="cellrowborder" valign="top" width="25.82545213207234%" headers="mcps1.2.7.1.1 "><p id="p48432843"><a name="p48432843"></a><a name="p48432843"></a>串联电阻</p>
</td>
<td class="cellrowborder" valign="top" width="17.554338808694208%" headers="mcps1.2.7.1.2 "><p id="p30746224"><a name="p30746224"></a><a name="p30746224"></a>ESR</p>
</td>
<td class="cellrowborder" valign="top" width="13.2818981251037%" headers="mcps1.2.7.1.3 "><p id="p7416201"><a name="p7416201"></a><a name="p7416201"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="10.502737680438027%" headers="mcps1.2.7.1.4 "><p id="p63841407"><a name="p63841407"></a><a name="p63841407"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="12.950058072009291%" headers="mcps1.2.7.1.5 "><p id="p3771449"><a name="p3771449"></a><a name="p3771449"></a>70</p>
</td>
<td class="cellrowborder" valign="top" width="19.88551518168243%" headers="mcps1.2.7.1.6 "><p id="p37051935"><a name="p37051935"></a><a name="p37051935"></a>KΩ</p>
</td>
</tr>
<tr id="row65031967"><td class="cellrowborder" valign="top" width="25.82545213207234%" headers="mcps1.2.7.1.1 "><p id="p33097971"><a name="p33097971"></a><a name="p33097971"></a>负载电容</p>
</td>
<td class="cellrowborder" valign="top" width="17.554338808694208%" headers="mcps1.2.7.1.2 "><p id="p63690024"><a name="p63690024"></a><a name="p63690024"></a>CL</p>
</td>
<td class="cellrowborder" valign="top" width="13.2818981251037%" headers="mcps1.2.7.1.3 "><p id="p58618342"><a name="p58618342"></a><a name="p58618342"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="10.502737680438027%" headers="mcps1.2.7.1.4 "><p id="p50465236"><a name="p50465236"></a><a name="p50465236"></a>12.5</p>
</td>
<td class="cellrowborder" valign="top" width="12.950058072009291%" headers="mcps1.2.7.1.5 "><p id="p61152282"><a name="p61152282"></a><a name="p61152282"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="19.88551518168243%" headers="mcps1.2.7.1.6 "><p id="p54387809"><a name="p54387809"></a><a name="p54387809"></a>pF</p>
</td>
</tr>
<tr id="row19728236"><td class="cellrowborder" valign="top" width="25.82545213207234%" headers="mcps1.2.7.1.1 "><p id="p54483287"><a name="p54483287"></a><a name="p54483287"></a>Shunt Capacitance</p>
</td>
<td class="cellrowborder" valign="top" width="17.554338808694208%" headers="mcps1.2.7.1.2 "><p id="p51070102"><a name="p51070102"></a><a name="p51070102"></a>C0</p>
</td>
<td class="cellrowborder" valign="top" width="13.2818981251037%" headers="mcps1.2.7.1.3 "><p id="p43037586"><a name="p43037586"></a><a name="p43037586"></a>1</p>
</td>
<td class="cellrowborder" valign="top" width="10.502737680438027%" headers="mcps1.2.7.1.4 "><p id="p63492402"><a name="p63492402"></a><a name="p63492402"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="12.950058072009291%" headers="mcps1.2.7.1.5 "><p id="p42610910"><a name="p42610910"></a><a name="p42610910"></a>2</p>
</td>
<td class="cellrowborder" valign="top" width="19.88551518168243%" headers="mcps1.2.7.1.6 "><p id="p28931711"><a name="p28931711"></a><a name="p28931711"></a>pF</p>
</td>
</tr>
<tr id="row59058815"><td class="cellrowborder" valign="top" width="25.82545213207234%" headers="mcps1.2.7.1.1 "><p id="p19034730"><a name="p19034730"></a><a name="p19034730"></a>Motional Capacitance</p>
</td>
<td class="cellrowborder" valign="top" width="17.554338808694208%" headers="mcps1.2.7.1.2 "><p id="p65418174"><a name="p65418174"></a><a name="p65418174"></a>C1</p>
</td>
<td class="cellrowborder" valign="top" width="13.2818981251037%" headers="mcps1.2.7.1.3 "><p id="p64380705"><a name="p64380705"></a><a name="p64380705"></a>2</p>
</td>
<td class="cellrowborder" valign="top" width="10.502737680438027%" headers="mcps1.2.7.1.4 "><p id="p47454654"><a name="p47454654"></a><a name="p47454654"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="12.950058072009291%" headers="mcps1.2.7.1.5 "><p id="p18621755"><a name="p18621755"></a><a name="p18621755"></a>6</p>
</td>
<td class="cellrowborder" valign="top" width="19.88551518168243%" headers="mcps1.2.7.1.6 "><p id="p31967168"><a name="p31967168"></a><a name="p31967168"></a>fF</p>
</td>
</tr>
</tbody>
</table>

## 选择电容<a name="ZH-CN_TOPIC_0000001532691617"></a>

实际CL的示意图如[图1](#ref343181544)所示。

**图 1**  实际CL的示意图<a name="ref343181544"></a>  
![](figures/实际CL的示意图.png "实际CL的示意图")

CL\_SPEC=CL1//CL2+Cs1//Cs2+Cs3

Pierce振荡器中，一般将CL1与CL2取相同的值。

其中：

-   CL\_SPEC为晶体规格书中规定的标准负载电容；
-   CL1、CL2为晶体匹配电容；
-   Cs1、Cs2、Cs3为寄生电容，一般取值为3\~5pF。

以12.5pF的晶体为例，CL1与CL2一般取值为（12.5pF-3pF）\*2=19pF。

因为寄生电容随PCB板设计以及晶体和主控选型不同而变化，故亦可确定PCB板设计以后，通过测试频偏来选取不同容值的CL1来获得最接近32.768kHz的输出频率，偏测试方法请参考“[晶体相关指标测试方法](#ZH-CN_TOPIC_0000001481371792)”章节的相关内容。

# Linux内核标准RTC驱动使用说明<a name="ZH-CN_TOPIC_0000001532691621"></a>

-   **[编译](#ZH-CN_TOPIC_0000001481691384)**  

-   **[使用](#ZH-CN_TOPIC_0000001532811257)**  

## 编译<a name="ZH-CN_TOPIC_0000001481691384"></a>

支持内核标准RTC驱动，使用前请打开内核RTC驱动选项。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>打开 RTC 选项后没有接 RTC 电源或者 RTC 没有正常供电都会造成内核挂死。

## 使用<a name="ZH-CN_TOPIC_0000001532811257"></a>

将内核烧写到单板后，启动单板，执行下面命令：

```
ls /dev/rtc0
```

能够查看到RTC设备，表示内核标准RTC驱动正确加载。

内核标准RTC驱动支持ioctl系统调用。

**表 1**  内核标准RTC驱动 ioctl指令功能描述

<a name="table41317711"></a>
<table><thead align="left"><tr id="row18205171"><th class="cellrowborder" valign="top" width="24.240000000000002%" id="mcps1.2.3.1.1"><p id="p65332776"><a name="p65332776"></a><a name="p65332776"></a>指令</p>
</th>
<th class="cellrowborder" valign="top" width="75.76%" id="mcps1.2.3.1.2"><p id="p57463526"><a name="p57463526"></a><a name="p57463526"></a>功能描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row24034004"><td class="cellrowborder" valign="top" width="24.240000000000002%" headers="mcps1.2.3.1.1 "><p id="p597274"><a name="p597274"></a><a name="p597274"></a>RTC_ALM_READ</p>
</td>
<td class="cellrowborder" valign="top" width="75.76%" headers="mcps1.2.3.1.2 "><p id="p48379233"><a name="p48379233"></a><a name="p48379233"></a>读取闹钟时间</p>
</td>
</tr>
<tr id="row32759916"><td class="cellrowborder" valign="top" width="24.240000000000002%" headers="mcps1.2.3.1.1 "><p id="p36307543"><a name="p36307543"></a><a name="p36307543"></a>RTC_ALM_SET</p>
</td>
<td class="cellrowborder" valign="top" width="75.76%" headers="mcps1.2.3.1.2 "><p id="p55229846"><a name="p55229846"></a><a name="p55229846"></a>设置闹钟时间</p>
</td>
</tr>
<tr id="row27306569"><td class="cellrowborder" valign="top" width="24.240000000000002%" headers="mcps1.2.3.1.1 "><p id="p64348450"><a name="p64348450"></a><a name="p64348450"></a>RTC_SET_TIME</p>
</td>
<td class="cellrowborder" valign="top" width="75.76%" headers="mcps1.2.3.1.2 "><p id="p44841923"><a name="p44841923"></a><a name="p44841923"></a>设置时间与日期</p>
</td>
</tr>
<tr id="row924126"><td class="cellrowborder" valign="top" width="24.240000000000002%" headers="mcps1.2.3.1.1 "><p id="p7745407"><a name="p7745407"></a><a name="p7745407"></a>RTC_PIE_ON</p>
</td>
<td class="cellrowborder" valign="top" width="75.76%" headers="mcps1.2.3.1.2 "><p id="p23398269"><a name="p23398269"></a><a name="p23398269"></a>开RTC全局中断</p>
</td>
</tr>
<tr id="row9257834"><td class="cellrowborder" valign="top" width="24.240000000000002%" headers="mcps1.2.3.1.1 "><p id="p11687102"><a name="p11687102"></a><a name="p11687102"></a>RTC_PIE_OFF</p>
</td>
<td class="cellrowborder" valign="top" width="75.76%" headers="mcps1.2.3.1.2 "><p id="p7131169"><a name="p7131169"></a><a name="p7131169"></a>关RTC全局中断</p>
</td>
</tr>
<tr id="row64180529"><td class="cellrowborder" valign="top" width="24.240000000000002%" headers="mcps1.2.3.1.1 "><p id="p31240369"><a name="p31240369"></a><a name="p31240369"></a>RTC_AIE_ON</p>
</td>
<td class="cellrowborder" valign="top" width="75.76%" headers="mcps1.2.3.1.2 "><p id="p47441941"><a name="p47441941"></a><a name="p47441941"></a>使能RTC闹钟中断</p>
</td>
</tr>
<tr id="row24324288"><td class="cellrowborder" valign="top" width="24.240000000000002%" headers="mcps1.2.3.1.1 "><p id="p24110326"><a name="p24110326"></a><a name="p24110326"></a>RTC_AIE_OFF</p>
</td>
<td class="cellrowborder" valign="top" width="75.76%" headers="mcps1.2.3.1.2 "><p id="p6779396"><a name="p6779396"></a><a name="p6779396"></a>禁止RTC闹钟中断</p>
</td>
</tr>
<tr id="row61014572"><td class="cellrowborder" valign="top" width="24.240000000000002%" headers="mcps1.2.3.1.1 "><p id="p43233331"><a name="p43233331"></a><a name="p43233331"></a>RTC_UIE_ON</p>
</td>
<td class="cellrowborder" valign="top" width="75.76%" headers="mcps1.2.3.1.2 "><p id="p12238885"><a name="p12238885"></a><a name="p12238885"></a>使能RTC更新中断</p>
</td>
</tr>
<tr id="row43041107"><td class="cellrowborder" valign="top" width="24.240000000000002%" headers="mcps1.2.3.1.1 "><p id="p63777619"><a name="p63777619"></a><a name="p63777619"></a>RTC_UIE_OFF</p>
</td>
<td class="cellrowborder" valign="top" width="75.76%" headers="mcps1.2.3.1.2 "><p id="p65713524"><a name="p65713524"></a><a name="p65713524"></a>禁止RTC更新中断</p>
</td>
</tr>
<tr id="row54550808"><td class="cellrowborder" valign="top" width="24.240000000000002%" headers="mcps1.2.3.1.1 "><p id="p56539341"><a name="p56539341"></a><a name="p56539341"></a>RTC_IRQP_SET</p>
</td>
<td class="cellrowborder" valign="top" width="75.76%" headers="mcps1.2.3.1.2 "><p id="p16283894"><a name="p16283894"></a><a name="p16283894"></a>设置中断的频率</p>
</td>
</tr>
</tbody>
</table>

**设置获取时间<a name="section58400296"></a>**

-   通过如下命令可设置RTC时间：

    ```
    ioctl(fd, RTC_SET_TIME, &rtc_tm);
    ```

-   通过如下命令可获取RTC时间：

    ```
    ioctl(fd, RTC_RD_TIME, &rtc_tm);
    ```

# 晶体相关指标测试方法<a name="ZH-CN_TOPIC_0000001481371792"></a>

-   **[频偏测试](#ZH-CN_TOPIC_0000001481851256)**  

-   **[安全因子测试](#ZH-CN_TOPIC_0000001481531416)**  

-   **[DL测试](#ZH-CN_TOPIC_0000001532451177)**  

-   **[起振时间测试](#ZH-CN_TOPIC_0000001481851252)**  

## 频偏测试<a name="ZH-CN_TOPIC_0000001481851256"></a>

-   用频率计通过同轴电缆连接专门的时钟测试脚（TEST\_CLK）在U-Boot下，配置寄存器，将管脚复用为CLK\_TEST功能，并选择32.768kHz时钟信号输出，测试RTC频率。
-   **强烈建议**：不要在晶振引脚上用示波器直接测量（一个典型无源探头的电容值在 10pF 之内，输入阻抗大约为 10MΩ。 两个值都会大大影响晶体振荡器的运行方式）。
-   当测得的频率过高时，负载电容的值必须增加，当测得的频率太低时，就要减少负载电容的值。客户可根据自己的产品需求来确定晶体振荡频偏范围。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>在单板设计时需要将TEST\_CLK管脚引出测试点，方便后续晶体指标测试。

## 安全因子测试<a name="ZH-CN_TOPIC_0000001481531416"></a>

增加一个与晶振串联的电阻RQ，如[图1](#ref487810335)所示。增加RQ的值，直到晶体恰好不起振，得到RQ电阻最大值RQ<sub>max</sub><sub>。</sub>（RQ<sub>max</sub>的值应该由 SMD 电阻进行验证，不建议用可调电位器）。

**图 1**  安全因子测试示意图<a name="ref487810335"></a>  
![](figures/安全因子测试示意图.png "安全因子测试示意图")

借助于以上测试，可测得晶体振荡电路振荡裕度 \(OA\) 和安全因子。

振荡裕度 OA =RQ<sub>max</sub>  + ESR

安全因子 \(SF\)：

![](figures/zh-cn_formulaimage_0000001532571145.png)

**表 1**  安全因子约束限定条件

<a name="table52181377"></a>
<table><thead align="left"><tr id="row3755663"><th class="cellrowborder" valign="top" width="32.32%" id="mcps1.2.3.1.1"><p id="p35773276"><a name="p35773276"></a><a name="p35773276"></a>安全因子（SF）</p>
</th>
<th class="cellrowborder" valign="top" width="67.67999999999999%" id="mcps1.2.3.1.2"><p id="p11954225"><a name="p11954225"></a><a name="p11954225"></a>限定条件</p>
</th>
</tr>
</thead>
<tbody><tr id="row40479167"><td class="cellrowborder" valign="top" width="32.32%" headers="mcps1.2.3.1.1 "><p id="p57587060"><a name="p57587060"></a><a name="p57587060"></a>SF&lt;2</p>
</td>
<td class="cellrowborder" valign="top" width="67.67999999999999%" headers="mcps1.2.3.1.2 "><p id="p34040261"><a name="p34040261"></a><a name="p34040261"></a>不安全</p>
</td>
</tr>
<tr id="row37926900"><td class="cellrowborder" valign="top" width="32.32%" headers="mcps1.2.3.1.1 "><p id="p52180092"><a name="p52180092"></a><a name="p52180092"></a>2≤SF&lt;3</p>
</td>
<td class="cellrowborder" valign="top" width="67.67999999999999%" headers="mcps1.2.3.1.2 "><p id="p65837908"><a name="p65837908"></a><a name="p65837908"></a>适用</p>
</td>
</tr>
<tr id="row55670261"><td class="cellrowborder" valign="top" width="32.32%" headers="mcps1.2.3.1.1 "><p id="p12997321"><a name="p12997321"></a><a name="p12997321"></a>3≤SF&lt;5</p>
</td>
<td class="cellrowborder" valign="top" width="67.67999999999999%" headers="mcps1.2.3.1.2 "><p id="p46150081"><a name="p46150081"></a><a name="p46150081"></a>安全</p>
</td>
</tr>
<tr id="row12697550"><td class="cellrowborder" valign="top" width="32.32%" headers="mcps1.2.3.1.1 "><p id="p21868664"><a name="p21868664"></a><a name="p21868664"></a>SF≥5</p>
</td>
<td class="cellrowborder" valign="top" width="67.67999999999999%" headers="mcps1.2.3.1.2 "><p id="p26531387"><a name="p26531387"></a><a name="p26531387"></a>非常安全</p>
</td>
</tr>
</tbody>
</table>

注意：要求安全因子至少大于3。

例：晶体ESR为60kΩ，如果串联的额外电阻RQ<sub>max</sub>为120kΩ，则刚刚达到安全级别。

## DL测试<a name="ZH-CN_TOPIC_0000001532451177"></a>

芯片晶体振荡电路内部限制了RTC\_XIN与RTC\_XOUT管脚振荡的振荡幅度，可以通过以下公式估计电路工作时的实际Drive Level，并确定此值小于晶体规格中规定的最大Drive Level。

**DL\_actual=0.35\*Rs\_max\*\(π\*f\*Vpp<sub>XOUT</sub>\*CL\)<sup>2</sup>/2**

其中：

-   Rs\_max为晶体规格书中的串联电阻的最大值。
-   f为晶体的谐振频率。
-   Vpp<sub>XOUT</sub>为示波器测量的RTC\_XOUT管脚的peak to peak电压。
-   CL为晶体规格书的标准负载电容。

>![](public_sys-resources/icon-note.gif) **说明：** 
>由于测试电压时示波器探头的寄生电阻和电容效应，会导致测试结果存在偏差，因此以上公式只是较简单的估算DL的方法，如果有需求, 可以找晶体厂商进行更精确测试。

## 起振时间测试<a name="ZH-CN_TOPIC_0000001481851252"></a>

一般情况下，对于RTC振荡电路而言，介于几百毫秒到几秒钟之间的起振时间均为正常值，晶体振荡器的起振时间取决于不同的因素：

-   频率越低起振时间就越长（相对24MHz系统时钟）。
-   负载电容越大，起振时间就越长。
-   晶体ESR越高起振时间就越长（晶体选型时关注）。
-   振荡裕度 \(OA\)越大，启动快（也就是说安全因子越大，启动越快）。
-   晶体寄生电容越大，起振时间越长。

鉴于以上因素的影响，测试起振时间前，优先测试安全因子和频偏。

用示波器量测RTC\_Xout波形，捕获波形第一个上升沿，量测从第一个上升沿到输出稳定频率的时间，如[图1](#ref487810968)所示。

**图 1**  起振时间示意图<a name="ref487810968"></a>  
![](figures/起振时间示意图.png "起振时间示意图")

# Q&A<a name="ZH-CN_TOPIC_0000001532811249"></a>

-   **[振荡器不振](#ZH-CN_TOPIC_0000001532691613)**  

-   **[振荡器的输出频率是200K](#ZH-CN_TOPIC_0000001481691380)**  

-   **[振荡频率虽然是32.768K附近，但是频率却不准](#ZH-CN_TOPIC_0000001481371788)**  

## 振荡器不振<a name="ZH-CN_TOPIC_0000001532691613"></a>

【现象】

32.768K时钟无输出，RTC计时电路中的秒寄存器值恒定不变。

【分析】

使用示波器探头观察RTC\_XIN管脚振荡波形，引起不同的振荡波形的情况有以下几种：

-   如果无振荡波形，可能是晶体损坏。
-   如果有32K左右频率正弦波，且peak to peak幅度小于600mV，则可能是因为CL1与CL2过大，导致振荡电路驱动不足，从而幅度偏小，振荡波形无法通过后续的施密特触发器。
-   如果有200K左右频率的正弦波，且peak to peak幅度小于600mV，则可能是因为CL1与CL2偏小，导致振荡电路振荡到200K频点，且由于200K频点振幅较小，所以无法通过后续的施密特触发器。

【解决】

-   如果确定晶体损坏，请更换晶体。
-   如果为32K左右频率正弦波，幅度不够，请检查CL1与CL2是否偏大，并更换正确的电容。
-   如果为200K左右频率正弦波，幅度不够，请检查CL1与CL2是否偏小，并更换正确的电容。

## 振荡器的输出频率是200K<a name="ZH-CN_TOPIC_0000001481691380"></a>

【现象】

32.768K时钟输出频率接近200K，RTC计时电路中的秒寄存器值每秒钟增加6。

【分析】

因为32.768K晶体存在6.1倍频的谐振点，如果晶体有异常，则可能振荡到6倍频附近。

【解决】

建议首先检查CL1与CL2是否偏小；如果CL1与CL2为正确值，但振荡频率仍然为200K，则可以在电路中添加如[图1](#ref343696979)所示的Rd，Rd取值为1/\(2π x 32768 x CL2\)，Rd与CL2可以形成一个RC滤波器，降低6.1倍频处的环路增益。

**图 1**  200K振荡解决方案电路<a name="ref343696979"></a>  
![](figures/200K振荡解决方案电路.png "200K振荡解决方案电路")

>![](public_sys-resources/icon-note.gif) **说明：** 
>一般情况不建议增加Rd，如果采用增加Rd的方法，需要确定RTC\_XOUT管脚信号幅度不会过小。

## 振荡频率虽然是32.768K附近，但是频率却不准<a name="ZH-CN_TOPIC_0000001481371788"></a>

【现象】

32.768K时钟输出频率偏离32.768K。

【分析】

振荡电路振荡频率主要由晶体和负载电容共同保证，晶体本身确定了频率的大致范围（即[图1](#ref343698274)所示中的0偏差对应的频率），而实际负载电容的大小则确定了频率的偏移量（即[图1](#ref343698274)所示中的实际频率偏离0的值）。

**图 1**  频率偏差和负载容量C<sub>L</sub>的关系<a name="ref343698274"></a>  
![](figures/频率偏差和负载容量CL的关系.png "频率偏差和负载容量CL的关系")

【解决】

如果频率偏离了32.768K，首先需要确认晶体引脚弯折不会对内部晶体部分施加应力，并确定焊接过程中的温度符合datasheet规范；其次，检查CL1与CL2取值是否正确，并更换正确的电容。

