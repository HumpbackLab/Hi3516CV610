# 前言<a name="ZH-CN_TOPIC_0000001498848353"></a>

**概述<a name="section240113714107"></a>**

本文档主要介绍如何基于Fmcv100驱动新增Flash器件及常见问题分析。

本文档中涉及的器件型号，仅表示测试结果，不提供兼容性承诺。

**产品版本<a name="section2404107161020"></a>**

与本文档相对应的产品版本如下。

<a name="table194288761014"></a>
<table><thead align="left"><tr id="row85232791011"><th class="cellrowborder" valign="top" width="31.759999999999998%" id="mcps1.1.3.1.1"><p id="p452397191019"><a name="p452397191019"></a><a name="p452397191019"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68.24%" id="mcps1.1.3.1.2"><p id="p1752397171020"><a name="p1752397171020"></a><a name="p1752397171020"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row49610302592"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p8622349102117"><a name="p8622349102117"></a><a name="p8622349102117"></a>Hi3519D</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p9185184311112"><a name="p9185184311112"></a><a name="p9185184311112"></a>V500</p>
</td>
</tr>
<tr id="row11360121713521"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p0682111855212"><a name="p0682111855212"></a><a name="p0682111855212"></a>Hi3516D</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p196821718165211"><a name="p196821718165211"></a><a name="p196821718165211"></a>V500</p>
</td>
</tr>
<tr id="row12726914553"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row37731460351"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p97731569356"><a name="p97731569356"></a><a name="p97731569356"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p167741565353"><a name="p167741565353"></a><a name="p167741565353"></a>V610</p>
</td>
</tr>
<tr id="row9374138152211"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p13829173116816"><a name="p13829173116816"></a><a name="p13829173116816"></a>Hi3511C</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p737519384226"><a name="p737519384226"></a><a name="p737519384226"></a>V100</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section1417470106"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师

**符号约定<a name="section04189781013"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table34295712104"></a>
<table><thead align="left"><tr id="row3523778100"><th class="cellrowborder" valign="top" width="23.21%" id="mcps1.1.3.1.1"><p id="p55234719104"><a name="p55234719104"></a><a name="p55234719104"></a>符号</p>
</th>
<th class="cellrowborder" valign="top" width="76.79%" id="mcps1.1.3.1.2"><p id="p1952310771012"><a name="p1952310771012"></a><a name="p1952310771012"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row1952318710106"><td class="cellrowborder" valign="top" width="23.21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p186mcpsimp"><a name="p186mcpsimp"></a><a name="p186mcpsimp"></a><a name="image103"></a><a name="image103"></a><span><img id="image103" src="figures/zh-cn_image_0000001498968121.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="76.79%" headers="mcps1.1.3.1.2 "><p id="p1652367101017"><a name="p1652367101017"></a><a name="p1652367101017"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row13524578105"><td class="cellrowborder" valign="top" width="23.21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p191mcpsimp"><a name="p191mcpsimp"></a><a name="p191mcpsimp"></a><a name="image104"></a><a name="image104"></a><span><img id="image104" src="figures/zh-cn_image_0000001499088045.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="76.79%" headers="mcps1.1.3.1.2 "><p id="p752427131012"><a name="p752427131012"></a><a name="p752427131012"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row15241715103"><td class="cellrowborder" valign="top" width="23.21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p196mcpsimp"><a name="p196mcpsimp"></a><a name="p196mcpsimp"></a><a name="image105"></a><a name="image105"></a><span><img id="image105" src="figures/zh-cn_image_0000001449048148.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="76.79%" headers="mcps1.1.3.1.2 "><p id="p55247716102"><a name="p55247716102"></a><a name="p55247716102"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row15247714108"><td class="cellrowborder" valign="top" width="23.21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p201mcpsimp"><a name="p201mcpsimp"></a><a name="p201mcpsimp"></a><a name="image106"></a><a name="image106"></a><span><img id="image106" src="figures/zh-cn_image_0000001499088041.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="76.79%" headers="mcps1.1.3.1.2 "><p id="p35246712108"><a name="p35246712108"></a><a name="p35246712108"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p14524157111019"><a name="p14524157111019"></a><a name="p14524157111019"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row155242741016"><td class="cellrowborder" valign="top" width="23.21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p207mcpsimp"><a name="p207mcpsimp"></a><a name="p207mcpsimp"></a><a name="image107"></a><a name="image107"></a><span><img id="image107" src="figures/zh-cn_image_0000001498848377.png" height="27.93" width="75.81"></span></p>
</td>
<td class="cellrowborder" valign="top" width="76.79%" headers="mcps1.1.3.1.2 "><p id="p1524177141013"><a name="p1524177141013"></a><a name="p1524177141013"></a>对正文中重点信息的补充说明。</p>
<p id="p195241679109"><a name="p195241679109"></a><a name="p195241679109"></a>“说明”不是安全警示信息，不涉及人身、设备及环境伤害信息。</p>
</td>
</tr>
</tbody>
</table>

**修改记录<a name="section2467512116410"></a>**

<a name="table1557726816410"></a>
<table><thead align="left"><tr id="row2942532716410"><th class="cellrowborder" valign="top" width="20.72%" id="mcps1.1.4.1.1"><p id="p3778275416410"><a name="p3778275416410"></a><a name="p3778275416410"></a><strong id="b5687322716410"><a name="b5687322716410"></a><a name="b5687322716410"></a>文档版本</strong></p>
</th>
<th class="cellrowborder" valign="top" width="23.919999999999998%" id="mcps1.1.4.1.2"><p id="p5627845516410"><a name="p5627845516410"></a><a name="p5627845516410"></a><strong id="b5800814916410"><a name="b5800814916410"></a><a name="b5800814916410"></a>发布日期</strong></p>
</th>
<th class="cellrowborder" valign="top" width="55.36%" id="mcps1.1.4.1.3"><p id="p2382284816410"><a name="p2382284816410"></a><a name="p2382284816410"></a><strong id="b3316380216410"><a name="b3316380216410"></a><a name="b3316380216410"></a>修改说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row5947359616410"><td class="cellrowborder" valign="top" width="20.72%" headers="mcps1.1.4.1.1 "><p id="p2149706016410"><a name="p2149706016410"></a><a name="p2149706016410"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="23.919999999999998%" headers="mcps1.1.4.1.2 "><p id="p648803616410"><a name="p648803616410"></a><a name="p648803616410"></a><span id="ph17879829452"><a name="ph17879829452"></a><a name="ph17879829452"></a>2026-06-30</span></p>
</td>
<td class="cellrowborder" valign="top" width="55.36%" headers="mcps1.1.4.1.3 "><p id="p1946537916410"><a name="p1946537916410"></a><a name="p1946537916410"></a>第1次临时版本发布。</p>
</td>
</tr>
</tbody>
</table>

# 新Flash器件移植<a name="ZH-CN_TOPIC_0000001448568292"></a>

-   **[导读](#ZH-CN_TOPIC_0000001449048136)**  

-   **[SPI NOR Flash器件的移植](#ZH-CN_TOPIC_0000001448248524)**  

-   **[SPI NAND Flash器件的移植](#ZH-CN_TOPIC_0000001498968097)**  

## 导读<a name="ZH-CN_TOPIC_0000001449048136"></a>

本文档基于Fmcv100（Flash Memory Controller以下简称FMC）控制器，提供FLASH器件的移植方法。FMC集成SPI NOR Flash、SPI NAND Flash、并口Nand Flash三个控制器，部分平台上裁剪成二合一的控制器，即包含SPI NOR Flash和SPI NAND Flash两个控制器。

-   当选用的SPI NOR Flash器件的型号与SPI NOR Flash器件兼容性列表中型号不同时，需要在SPI NOR Flash驱动的ID列表中新增器件ID节点以及器件相关的功能函数，主要包括读写擦类型、时钟、ID值、实现并指定器件相关的功能函数（4Byte寻址，四线读写使能、复位函数等）。
-   当选用的SPI NAND Flash器件的型号与SPI NAND Flash器件兼容性列表中型号不同时，需要在SPI NAND Flash驱动的ID列表中新增ID节点以及器件相关的功能函数，主要包括读写类型、时钟频率，ID值、实现并指定四线使能处理函数。

## SPI NOR Flash器件的移植<a name="ZH-CN_TOPIC_0000001448248524"></a>

由于Flash驱动都在标准化，内核下的SPI NOR Flash驱动已经匹配最新的标准化驱动框架，而U-Boot下的SPI NOR Flash驱动使用的是非标准化的版本。

当前u-boot-2022.07支持使用**4 Byte命令**访问大于16MB的SPI NOR Flash，详见[u-boot-2022.07下大于16MB SPI NOR Flash的移植](#ZH-CN_TOPIC_0000001449048128)。

-   **[SPI-Nor U-Boot下的移植](#ZH-CN_TOPIC_0000001498968093)**  

-   **[SPI-Nor内核下的移植](#ZH-CN_TOPIC_0000001498968089)**  

### SPI-Nor U-Boot下的移植<a name="ZH-CN_TOPIC_0000001498968093"></a>

-   **[相关驱动路径](#ZH-CN_TOPIC_0000001498968101)**  

-   **[如何新增一颗SPI NOR Flash](#ZH-CN_TOPIC_0000001498729085)**  

-   **[3Byte/4Byte切换和QE使能专题](#ZH-CN_TOPIC_0000001499088029)**  

-   **[u-boot-2022.07下大于16MB SPI NOR Flash的移植](#ZH-CN_TOPIC_0000001449048128)**  

-   **[DTR模式SPI NOR Flash的移植](#ZH-CN_TOPIC_0000001499088017)**  

#### 相关驱动路径<a name="ZH-CN_TOPIC_0000001498968101"></a>

目前U-Boot下的SPI NOR Flash驱动使用的是没有标准化的版本。

U-Boot下的路径：drivers/mtd/spi/fmc100/

非标准化SPI NOR Flash驱动新器件移植有关的目录如下[表1](#_Ref485833972)所示。

**表 1**  SPI NOR Flash器件相关的主要目录结构

<a name="_Ref485833972"></a>
<table><thead align="left"><tr id="row128mcpsimp"><th class="cellrowborder" valign="top" width="36%" id="mcps1.2.3.1.1"><p id="p130mcpsimp"><a name="p130mcpsimp"></a><a name="p130mcpsimp"></a>fmc100目录/文件名</p>
</th>
<th class="cellrowborder" valign="top" width="64%" id="mcps1.2.3.1.2"><p id="p132mcpsimp"><a name="p132mcpsimp"></a><a name="p132mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row134mcpsimp"><td class="cellrowborder" valign="top" width="36%" headers="mcps1.2.3.1.1 "><p id="p136mcpsimp"><a name="p136mcpsimp"></a><a name="p136mcpsimp"></a>fmc_spi_nor_ids.c</p>
</td>
<td class="cellrowborder" valign="top" width="64%" headers="mcps1.2.3.1.2 "><p id="p138mcpsimp"><a name="p138mcpsimp"></a><a name="p138mcpsimp"></a>SPI NOR Flash器件ID表，移植新的器件主要修改的文件，主要包含SPI NOR Flash器件的读写擦的参数和功能函数钩子的赋值。</p>
</td>
</tr>
<tr id="row139mcpsimp"><td class="cellrowborder" valign="top" width="36%" headers="mcps1.2.3.1.1 "><p id="p141mcpsimp"><a name="p141mcpsimp"></a><a name="p141mcpsimp"></a>fmc100_spi_general.c</p>
</td>
<td class="cellrowborder" valign="top" width="64%" headers="mcps1.2.3.1.2 "><p id="p143mcpsimp"><a name="p143mcpsimp"></a><a name="p143mcpsimp"></a>SPI NOR Flash驱动大部分器件通用的功能函数代码。包含写使能等操作，4Byte寻址与四线读写，但是只适应部分厂商，特殊器件需要根据器件手册增加相应的实现函数</p>
</td>
</tr>
</tbody>
</table>

#### 如何新增一颗SPI NOR Flash<a name="ZH-CN_TOPIC_0000001498729085"></a>

新移植一个SPI NOR Flash器件，简单来说就是往_fmc\_spi\_nor\_ids.c_的ID注册信息结构体中增加一个ID节点，如[图1](#fig5282195516493)所示。

接下来详细讲述如何在ID表里面新增一颗SPI NOR Flash。

**图 1**  SPI Nor 注册信息详解<a name="fig5282195516493"></a>  
![](figures/SPI-Nor-注册信息详解.png "SPI-Nor-注册信息详解")

1.  填写器件基础信息。

    “spi\_nor\_name”：填写器件名字，在启动的阶段方便查看。

    \{0xid, 0xid, 0xid\}：填写器件ID，从器件手册中通过查找**9FH**命令，查看器件ID信息。

    3, \_16M,  \_64K, 3：分别对应是器件id长度，器件大小，器件块大小，器件寻址模式。这些信息都可以在器件手册的FEATURES页查看到

    例如：根据下面的图和器件信息可以得知：器件id长度为3、器件大小为256Mb，即为32M、器件块大小可以为4K、32K、64K可选。器件寻址模式根据器件大小来定，大于16M的为4，小于等于16M的为3。

    ![](figures/ID信息.png)

    获取器件的chip size、block size信息

    -   256 Mb: 268,435,456 x 1 bit structure or 134,217,728 x 2 bits \(two I/O mode\) structure or 67,108,864 x 4 bits \(four I/O mode\) structure
    -   Equal Sectors with 4k byte each, or Equal Blocks with 32K byte each or Equal Blocks with 64K byte each

1.  填写读写模式：从器件手册的**Features**章节中获取器件所支持的接口类型。

    ![](figures/zh-cn_image_0000001448568320.jpg)

    上图可以看出器件支持Fast Read, 2READ, DREAD, 4READ, QREAD这几种读模式，通过查询[表1](#table4894172861919)，可以匹配出spi nor器件所支持的接口及其对应的驱动中的宏定义，如[表1](#table4894172861919)斜体字所示。写模式同理。

    器件可能同时支持好几种读模式和写模式，可以根据场景挑选最优模式匹配填写即可。此外，Erase操作我们默认匹配Block Erase 64K命令。

    例如：通过器件手册可以查询到03H、0BH、3BH、BBH和02H、32H关键字，说明器件支持对应的读写模式，这时填入注册信息结构体的就是_**驱动中的宏定义**_那一列的信息

    **表 1**  SPI 接口匹配查询表

    <a name="table4894172861919"></a>
    <table><thead align="left"><tr id="row104912920195"><th class="cellrowborder" valign="top" width="21.17%" id="mcps1.2.5.1.1"><p id="p349142911912"><a name="p349142911912"></a><a name="p349142911912"></a>器件支持的接口</p>
    </th>
    <th class="cellrowborder" valign="top" width="19.66%" id="mcps1.2.5.1.2"><p id="p14912915194"><a name="p14912915194"></a><a name="p14912915194"></a>命令字</p>
    </th>
    <th class="cellrowborder" valign="top" width="27.6%" id="mcps1.2.5.1.3"><p id="p8492296193"><a name="p8492296193"></a><a name="p8492296193"></a>对应的FMC的接口</p>
    </th>
    <th class="cellrowborder" valign="top" width="31.569999999999997%" id="mcps1.2.5.1.4"><p id="p2491929161911"><a name="p2491929161911"></a><a name="p2491929161911"></a>驱动中的宏定义</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row9491129171917"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p3495296193"><a name="p3495296193"></a><a name="p3495296193"></a><em id="i13806350122213"><a name="i13806350122213"></a><a name="i13806350122213"></a>READ</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p6499299194"><a name="p6499299194"></a><a name="p6499299194"></a><em id="i3823165062217"><a name="i3823165062217"></a><a name="i3823165062217"></a><strong id="b949192915196"><a name="b949192915196"></a><a name="b949192915196"></a><span>03h</span></strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p34952914192"><a name="p34952914192"></a><a name="p34952914192"></a><em id="i18836195002214"><a name="i18836195002214"></a><a name="i18836195002214"></a>Standard SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p194917295195"><a name="p194917295195"></a><a name="p194917295195"></a><em id="i283717507229"><a name="i283717507229"></a><a name="i283717507229"></a><span>READ_STD</span></em></p>
    </td>
    </tr>
    <tr id="row1849112981913"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p84918295193"><a name="p84918295193"></a><a name="p84918295193"></a><em id="i1683835011221"><a name="i1683835011221"></a><a name="i1683835011221"></a>FAST READ</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p24942911911"><a name="p24942911911"></a><a name="p24942911911"></a><em id="i10839195013224"><a name="i10839195013224"></a><a name="i10839195013224"></a><strong id="b6491929131913"><a name="b6491929131913"></a><a name="b6491929131913"></a><span>0Bh</span></strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p749172981919"><a name="p749172981919"></a><a name="p749172981919"></a><em id="i28401750142210"><a name="i28401750142210"></a><a name="i28401750142210"></a>Standard SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p17505292197"><a name="p17505292197"></a><a name="p17505292197"></a><em id="i1784112505223"><a name="i1784112505223"></a><a name="i1784112505223"></a><span>READ_FAST</span></em></p>
    </td>
    </tr>
    <tr id="row75082961911"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p8501829141913"><a name="p8501829141913"></a><a name="p8501829141913"></a><em id="i148425506226"><a name="i148425506226"></a><a name="i148425506226"></a>2READ</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p13504295191"><a name="p13504295191"></a><a name="p13504295191"></a><em id="i10843650142214"><a name="i10843650142214"></a><a name="i10843650142214"></a><strong id="b3501329101913"><a name="b3501329101913"></a><a name="b3501329101913"></a><span>3Bh</span></strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p3501629161917"><a name="p3501629161917"></a><a name="p3501629161917"></a><em id="i1084485016229"><a name="i1084485016229"></a><a name="i1084485016229"></a>Dual-Output/Dual-Input SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p1550329171917"><a name="p1550329171917"></a><a name="p1550329171917"></a><em id="i1584545072218"><a name="i1584545072218"></a><a name="i1584545072218"></a><span>READ_DUAL</span></em></p>
    </td>
    </tr>
    <tr id="row750029101910"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p1050152971920"><a name="p1050152971920"></a><a name="p1050152971920"></a><em id="i1384615062216"><a name="i1384615062216"></a><a name="i1384615062216"></a>DREAD</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p175062991916"><a name="p175062991916"></a><a name="p175062991916"></a><em id="i88479507228"><a name="i88479507228"></a><a name="i88479507228"></a><strong id="b050142911915"><a name="b050142911915"></a><a name="b050142911915"></a><span>BBh</span></strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p15052911193"><a name="p15052911193"></a><a name="p15052911193"></a><em id="i16848135017223"><a name="i16848135017223"></a><a name="i16848135017223"></a>DualI/O SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p85013292194"><a name="p85013292194"></a><a name="p85013292194"></a><em id="i284935002217"><a name="i284935002217"></a><a name="i284935002217"></a><span>READ_DUAL_ADDR</span></em></p>
    </td>
    </tr>
    <tr id="row1650182917191"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p55015299197"><a name="p55015299197"></a><a name="p55015299197"></a><em id="i18850115010226"><a name="i18850115010226"></a><a name="i18850115010226"></a>4READ</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p195032981912"><a name="p195032981912"></a><a name="p195032981912"></a><em id="i2850195011226"><a name="i2850195011226"></a><a name="i2850195011226"></a><strong id="b1350729111915"><a name="b1350729111915"></a><a name="b1350729111915"></a><span>6Bh</span></strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p950142991916"><a name="p950142991916"></a><a name="p950142991916"></a><em id="i9852750182220"><a name="i9852750182220"></a><a name="i9852750182220"></a>Quad-Output/Quad-Input SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p1850122991910"><a name="p1850122991910"></a><a name="p1850122991910"></a><em id="i12854125012225"><a name="i12854125012225"></a><a name="i12854125012225"></a><span>READ_QUAD</span></em></p>
    </td>
    </tr>
    <tr id="row25032941916"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p1550162919197"><a name="p1550162919197"></a><a name="p1550162919197"></a><em id="i1985575092219"><a name="i1985575092219"></a><a name="i1985575092219"></a>QREAD</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p145014295191"><a name="p145014295191"></a><a name="p145014295191"></a><em id="i18569508223"><a name="i18569508223"></a><a name="i18569508223"></a><strong id="b1450729121917"><a name="b1450729121917"></a><a name="b1450729121917"></a><span>EBh</span></strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p550529171915"><a name="p550529171915"></a><a name="p550529171915"></a><em id="i18857165018227"><a name="i18857165018227"></a><a name="i18857165018227"></a>Quad I/O SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p9511529111917"><a name="p9511529111917"></a><a name="p9511529111917"></a><em id="i58581250172217"><a name="i58581250172217"></a><a name="i58581250172217"></a><span>READ_QUAD_ADDR</span></em></p>
    </td>
    </tr>
    <tr id="row12511829111914"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p155112916193"><a name="p155112916193"></a><a name="p155112916193"></a><em id="i1885911509224"><a name="i1885911509224"></a><a name="i1885911509224"></a>PP</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p135142910192"><a name="p135142910192"></a><a name="p135142910192"></a><em id="i986005072217"><a name="i986005072217"></a><a name="i986005072217"></a><strong id="b85112920195"><a name="b85112920195"></a><a name="b85112920195"></a><span>02h</span></strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p85116296194"><a name="p85116296194"></a><a name="p85116296194"></a><em id="i13861155013226"><a name="i13861155013226"></a><a name="i13861155013226"></a>Standard SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p125110292198"><a name="p125110292198"></a><a name="p125110292198"></a><em id="i14862195019229"><a name="i14862195019229"></a><a name="i14862195019229"></a><span>WRITE_STD</span></em></p>
    </td>
    </tr>
    <tr id="row5515295194"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p3514297190"><a name="p3514297190"></a><a name="p3514297190"></a>DPP(page program)</p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p19515299191"><a name="p19515299191"></a><a name="p19515299191"></a><strong id="b16516291192"><a name="b16516291192"></a><a name="b16516291192"></a><span>A2h</span></strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p1951122913194"><a name="p1951122913194"></a><a name="p1951122913194"></a>Dual-Output/Dual-Input SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p1151829161911"><a name="p1151829161911"></a><a name="p1151829161911"></a><span>WRITE_DUAL</span></p>
    </td>
    </tr>
    <tr id="row135152981911"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p05113294199"><a name="p05113294199"></a><a name="p05113294199"></a>2PP</p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p11511329151914"><a name="p11511329151914"></a><a name="p11511329151914"></a><strong id="b175172911195"><a name="b175172911195"></a><a name="b175172911195"></a><span>D2h</span></strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p1511429181915"><a name="p1511429181915"></a><a name="p1511429181915"></a>Dual I/O SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p1051132917191"><a name="p1051132917191"></a><a name="p1051132917191"></a><span>WRITE_DUAL_ADDR</span></p>
    </td>
    </tr>
    <tr id="row1451829131913"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p251829181918"><a name="p251829181918"></a><a name="p251829181918"></a>QPP</p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p155172914197"><a name="p155172914197"></a><a name="p155172914197"></a><strong id="b2051162917195"><a name="b2051162917195"></a><a name="b2051162917195"></a><span>32h</span></strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p451329101917"><a name="p451329101917"></a><a name="p451329101917"></a>Quad-Output/Quad-Input SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p1952029101913"><a name="p1952029101913"></a><a name="p1952029101913"></a><span>WRITE_QUAD</span></p>
    </td>
    </tr>
    <tr id="row8521129141916"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p1521229131911"><a name="p1521229131911"></a><a name="p1521229131911"></a><em id="i2912131110239"><a name="i2912131110239"></a><a name="i2912131110239"></a>4PP</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p185202914197"><a name="p185202914197"></a><a name="p185202914197"></a><em id="i7913151162311"><a name="i7913151162311"></a><a name="i7913151162311"></a><strong id="b2052112911198"><a name="b2052112911198"></a><a name="b2052112911198"></a><span>38h</span></strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p1352192916192"><a name="p1352192916192"></a><a name="p1352192916192"></a><em id="i1914911152311"><a name="i1914911152311"></a><a name="i1914911152311"></a>Quad I/O SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p95262941910"><a name="p95262941910"></a><a name="p95262941910"></a><em id="i1091511113233"><a name="i1091511113233"></a><a name="i1091511113233"></a><span>WRITE_QUAD_ADDR</span></em></p>
    </td>
    </tr>
    <tr id="row8524291197"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p1352162981916"><a name="p1352162981916"></a><a name="p1352162981916"></a>Block Erase 4K</p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p6528299192"><a name="p6528299192"></a><a name="p6528299192"></a><strong id="b1652152914194"><a name="b1652152914194"></a><a name="b1652152914194"></a><span>20h</span></strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p195212292195"><a name="p195212292195"></a><a name="p195212292195"></a>Standard SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p145262911912"><a name="p145262911912"></a><a name="p145262911912"></a><span>ERASE_SECTOR_4K</span></p>
    </td>
    </tr>
    <tr id="row5521229101913"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p13521029191913"><a name="p13521029191913"></a><a name="p13521029191913"></a>Block Erase 32K</p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p1352182961911"><a name="p1352182961911"></a><a name="p1352182961911"></a><strong id="b1252729141911"><a name="b1252729141911"></a><a name="b1252729141911"></a><span>52h</span></strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p1752162941917"><a name="p1752162941917"></a><a name="p1752162941917"></a>Standard SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p45292921913"><a name="p45292921913"></a><a name="p45292921913"></a><span>ERASE_SECTOR_32K</span></p>
    </td>
    </tr>
    <tr id="row1952429131915"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p135215299190"><a name="p135215299190"></a><a name="p135215299190"></a><em id="i483822222319"><a name="i483822222319"></a><a name="i483822222319"></a>Block Erase 64K</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p20526294195"><a name="p20526294195"></a><a name="p20526294195"></a><em id="i1285242212313"><a name="i1285242212313"></a><a name="i1285242212313"></a><strong id="b145222921918"><a name="b145222921918"></a><a name="b145222921918"></a><span>D8h</span></strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p1152142941913"><a name="p1152142941913"></a><a name="p1152142941913"></a><em id="i178651422172315"><a name="i178651422172315"></a><a name="i178651422172315"></a>Standard SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p3531629131912"><a name="p3531629131912"></a><a name="p3531629131912"></a><em id="i10866922142312"><a name="i10866922142312"></a><a name="i10866922142312"></a><span>ERASE_SECTOR_64K</span></em></p>
    </td>
    </tr>
    <tr id="row953112981910"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p14531929131918"><a name="p14531929131918"></a><a name="p14531929131918"></a>Block Erase 128K</p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p125320295195"><a name="p125320295195"></a><a name="p125320295195"></a><strong id="b053192931919"><a name="b053192931919"></a><a name="b053192931919"></a><span>D8h</span></strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p1453129181912"><a name="p1453129181912"></a><a name="p1453129181912"></a>Standard SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p1453172941917"><a name="p1453172941917"></a><a name="p1453172941917"></a><span>ERASE_SECTOR_128K</span></p>
    </td>
    </tr>
    <tr id="row1853182920198"><td class="cellrowborder" valign="top" width="21.17%" headers="mcps1.2.5.1.1 "><p id="p1553529171913"><a name="p1553529171913"></a><a name="p1553529171913"></a>Block Erase 256K</p>
    </td>
    <td class="cellrowborder" valign="top" width="19.66%" headers="mcps1.2.5.1.2 "><p id="p653829111916"><a name="p653829111916"></a><a name="p653829111916"></a><strong id="b19531291197"><a name="b19531291197"></a><a name="b19531291197"></a><span>D8h</span></strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="27.6%" headers="mcps1.2.5.1.3 "><p id="p553122971910"><a name="p553122971910"></a><a name="p553122971910"></a>Standard SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="31.569999999999997%" headers="mcps1.2.5.1.4 "><p id="p253172910196"><a name="p253172910196"></a><a name="p253172910196"></a><span>ERASE_SECTOR_256K</span></p>
    </td>
    </tr>
    </tbody>
    </table>

    >![](public_sys-resources/icon-caution.gif) **注意：** 
    >在器件注册信息结构体适配过程中，不需要将所有的读写模式都全部填写上去。上面的示例是为了更好的描述如何适配器件。实际使用过程中，读写模式都可以根据使用场景只适配一种即可。步骤4中的宏定义同上。

2.  确定接口的dummy值和工作时钟。

    -   Dummy num的确认

        根据SPI NOR Flash的SPI接口的定义的特点，可以有以下结论。

        -   Standard SPI STD Read和所有Write及Erase接口的Dummy值为0；
        -   Dual-Output/Dual-Input SPI和Quad-Output/Quad-Input SPI接口Dummy值为1；
        -   Dual I/O SPI和Quad I/O SPI的接口Dummy值需要参考手册计算。

    >![](public_sys-resources/icon-danger.gif) **危险：** 
    >因为有的器件dummy的计算还要依据读写接口的驱动能力（详见手册Output Driver Strength Table）做调整，比较复杂，所以建议用户在移植器件接口时可以适当舍去Dual I/O SPI（2READ/2PP）和Quad I/O SPI\(4READ/4PP\)两种接口类型。对于性能的需求不是很苛刻的场景，这两种接口相对于Dual-Output/Dual-Input SPI和Quad-Output/Quad-Input SPI并不会有很大的性能收益。

    这里只举例在器件默认DC值为0x00时的dummy值计算方法：

    1.  Dual I/O SPI Read

    ![](figures/FIGURE-30-2.png)

    从器件手册中的波形图可以看出Dual I/O SPI Read需要20-23的4个dummy cycle的时钟周期，又因为接口是两线，所以相当于要有8 dummy cycle bit，相当于1 dummy cycle Byte。根据芯片手册dummy\_num的定义：&READ\_DUAL\_ADDR\(**1**, INFINITE, 84\)中dummy值填1。

    1.  Quad I/O SPI Read

    ![](figures/FIGURE-32-4.png)

    从器件手册中的波形图可以看出Quad I/O SPI Read需要14-15的2个cycle的Performance enhance（有的厂家的器件是M7-M0）的时钟周期，16-19的4个dummy cycle的时钟周期，加起来6个cycle。又因为接口是四线，所以相当于要有24 dummy cycle bit，相当于3 dummy cycle Byte。根据芯片手册dummy\_num的定义：&READ\_QUAD\_ADDR \(**3**, INFINITE, 80\)中dummy值填**3**。

    -   接口工作时钟

        接口&READ\_QUAD\_ADDR\(3, INFINITE,  **80**\)中的工作频率是依据每个手册里面的AC CHARACTERISTICS表获取。

        ![](figures/TABLE-16.png)

    >![](public_sys-resources/icon-notice.gif) **须知：** 
    >从手册里面可以看到器件所能支持的最高接口时钟84MHz/133MHz，但是目前FMC对于1.8V IO接口时钟最高只能支持150MHz（即75MHz），所以如果器件为1.8V的话填写80MHz，主要是为了限制接口时钟。器件为3.3V的话接口时钟最大支持到99MHz。

1.  当根据上述步骤填写完如图所示接口的信息后，需匹配宏定义。

    ![](figures/zh-cn_image_0000002465098036.png)

    在fmc\_spi\_nor\_ids.c源代码路径开头几行中匹配宏定义。

    ![](figures/zh-cn_image_0000002465176268.png)

2.  匹配完接口信息，最后一步要匹配器件相关功能函数钩子。目前提供了两个基础功能函数钩子：分别是有qe使能和没有qe使能两种。我们需要关注的以下几个接口赋值：

    ```
    static struct spi_drv spi_driver_general = {
    .wait_ready = spi_general_wait_ready,
    .write_enable = spi_general_write_enable,
    .entry_4addr = spi_general_entry_4addr,
    .qe_enable = spi_general_qe_enable,
    };
    static struct spi_drv spi_driver_no_qe = {
    .wait_ready = spi_general_wait_ready,
    .write_enable = spi_general_write_enable,
    .entry_4addr = spi_general_entry_4addr,
    .qe_enable = spi_do_not_qe_enable,
    };
    ```

    -   .wait\_ready = spi\_general\_wait\_ready，等待器件ready。

        通过读器件状态寄存器的WIP bit来判断器件是否处于空闲状态，一般所有SPI NOR Flash都满足这个机制。

        ![](figures/1.png)

    -   .write\_enable = spi\_general\_write\_enable，写使能接口。

        通过写器件状态寄存器的WEL bit来改变器件是否可操作，一般所有SPI NOR Flash都满足这个机制。

        ![](figures/2.png)

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >-   因为各个厂家对器件状态寄存器的命名方法有差异，如[图2](#fig7545125818468)所示，但是访问寄存器的命令字是一样的，所以下面我们使用命令字来区分状态寄存器：05状态寄存器、35状态寄存器和15状态寄存器。
    >-   如上所述WIP bit和WEL bit基本上在所有的SPI NOR Flash的状态寄存器上的位置都一致，都是第0和第1个bit位置。

    **图 2**  状态寄存器<a name="fig7545125818468"></a>  
    ![](figures/状态寄存器.jpg "状态寄存器")

    以下3Byte/4Byte切换和QE使能所涉及的35状态寄存器和15状态寄存器不同厂家和器件存在很大的差异，所以将以一个专题来讲解。

#### 3Byte/4Byte切换和QE使能专题<a name="ZH-CN_TOPIC_0000001499088029"></a>

.entry\_4addr = spi\_general\_entry\_4addr和qe\_enable = spi\_general\_qe\_enable，这两个接口内容比较多，作为一个专题来讲解。

>![](public_sys-resources/icon-note.gif) **说明：** 
>用户在移植新的Flash器件时，需要根据器件的具体情况来适配3Byte/4Byte模式切换的接口。

-   .entry\_4addr = spi\_general\_entry\_4addr，切换器件3Byte/4Byte模式的接口，只有当器件容量大于16MB时，才会调用这个接口。

    一般的器件SPI NOR Flash都是提供Enter 4-byte mode \(EN4B\)和Exit 4-byte mode \(EX4B\)来实现器件3Byte/4Byte模式的切换，并通过判断15状态寄存器的bit5来判断是否切换成功。

    **图 1**  15状态寄存器<a name="fig315mcpsimp"></a>  
    ![](figures/15状态寄存器.png "15状态寄存器")

    而其他器件在切换3Byte/4Byte模式之间的差异总体上分为以下三类：

    -   切换3Byte/4Byte模式的方式不一样：

        一般不是通过发EN4B和EX4B命令来切换3Byte/4Byte模式的，而是通过改变Bank Address Register的bit7的值来切换。

    **图 2**  Bank地址寄存器<a name="fig321mcpsimp"></a>  
    ![](figures/Bank地址寄存器.png "Bank地址寄存器")

    -   通过命令来切换3Byte/4Byte模式，但是检查是否切换成功的寄存器不是15状态寄存器，而是通过检查器件的FLAG STATUS REGISTER的bit0来判断切换3Byte/4Byte模式是否成功。
    -   不能简单通过EX4B命令来将4Byte模式切换回3Byte模式，得通过发送复位命令来将4Byte模式切换回3Byte模式。

-   .qe\_enable = spi\_general\_qe\_enable，器件四线使能的函数接口。

    使能器件的QE（QUAD ENABLE）bit的差异主要是不同厂家不同器件的QE bit分布不一样导致的。这些差异只能通过实际的器件手册来分析。

    接下来详细讲解一下这个接口的函数实现，其他器件都是大同小异。

**图 3**  四线使能函数实现<a name="fig332mcpsimp"></a>  

![](figures/4线使能函数详解.png)

如果需要新增一个QE使能接口，可以参考上面的代码实现，代码流程不需要更改，需要关注的是代码中的几处标识：

-   tag1：读取QE bit所在器件寄存器的命令；
-   tag2：写入QE bit所在器件寄存器的命令；
-   tag3：判断QE bit是否设置成功。

#### u-boot-2022.07下大于16MB SPI NOR Flash的移植<a name="ZH-CN_TOPIC_0000001449048128"></a>

u-boot-2022.07版本的芯片平台优化了Fmcv100控制器，解除需要硬件接reset管脚的限制。但对于容量大于16MB的器件必须要求支持4 Byte命令。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>如果移植大于16MB的SPI NOR Flash器件不支持4Byte命令，请参考“[如何新增一颗SPI NOR Flash](#ZH-CN_TOPIC_0000001498729085)”进行移植，但是必须把接口限制成2线且硬件连reset引脚。

以下描述如何在ID表里面新增一颗支持4Byte命令的SPI NOR Flash。

在ID表里面新增一颗支持4Byte命令的SPI NOR Flash，跟“[如何新增一颗SPI NOR Flash](#ZH-CN_TOPIC_0000001498729085)”章节的步骤1,3,4,5一样。唯一的差异就是步骤2中。读写模式的命令字不同，所以填写驱动中的宏定义也有所不同，如下所示：

```
{
        "spi_nor_name", {0xid, 0xid, 0xid}, 3, _32M,  _64K, 4,
        {
                &read_quad_addr4b(3, INFINITE, 99),
                0
        },
        {
                &write_quad4b(0, 256, 99),
                0
        },
        {
                &erase_sector_64k4b(0, _64K, 99),
                0
        },
        &spi_driver_general,
 },
```

首先，从器件手册的**command set**章节中确认是否支持4Byte命令。

![](figures/zh-cn_image_0000001498848389.png)

通过查询[表1](#_Ref514054257)，可以查询支持的接口及其对应的驱动中的宏定义，如[表1](#_Ref514054257)斜体所示。

此外，Erase操作我们默认匹配Block Erase 64K4B命令。

**表 1**  SPI 接口匹配查询表

<a name="_Ref514054257"></a>
<table><thead align="left"><tr id="row666mcpsimp"><th class="cellrowborder" valign="top" width="21.782178217821784%" id="mcps1.2.5.1.1"><p id="p668mcpsimp"><a name="p668mcpsimp"></a><a name="p668mcpsimp"></a>器件支持的接口</p>
</th>
<th class="cellrowborder" valign="top" width="13.861386138613863%" id="mcps1.2.5.1.2"><p id="p670mcpsimp"><a name="p670mcpsimp"></a><a name="p670mcpsimp"></a>命令字</p>
</th>
<th class="cellrowborder" valign="top" width="31.683168316831683%" id="mcps1.2.5.1.3"><p id="p672mcpsimp"><a name="p672mcpsimp"></a><a name="p672mcpsimp"></a>对应的FMC的接口</p>
</th>
<th class="cellrowborder" valign="top" width="32.67326732673268%" id="mcps1.2.5.1.4"><p id="p674mcpsimp"><a name="p674mcpsimp"></a><a name="p674mcpsimp"></a>驱动中的宏定义</p>
</th>
</tr>
</thead>
<tbody><tr id="row676mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p678mcpsimp"><a name="p678mcpsimp"></a><a name="p678mcpsimp"></a><em id="i968914101351"><a name="i968914101351"></a><a name="i968914101351"></a>READ4B</em></p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p680mcpsimp"><a name="p680mcpsimp"></a><a name="p680mcpsimp"></a><em id="i769111083513"><a name="i769111083513"></a><a name="i769111083513"></a><strong id="b681mcpsimp"><a name="b681mcpsimp"></a><a name="b681mcpsimp"></a>13h</strong></em></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p683mcpsimp"><a name="p683mcpsimp"></a><a name="p683mcpsimp"></a><em id="i18693610193517"><a name="i18693610193517"></a><a name="i18693610193517"></a>Standard SPI</em></p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p685mcpsimp"><a name="p685mcpsimp"></a><a name="p685mcpsimp"></a><em id="i1369481093519"><a name="i1369481093519"></a><a name="i1369481093519"></a>READ_STD4B</em></p>
</td>
</tr>
<tr id="row686mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p688mcpsimp"><a name="p688mcpsimp"></a><a name="p688mcpsimp"></a><em id="i16694151010353"><a name="i16694151010353"></a><a name="i16694151010353"></a>FAST READ4B</em></p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p690mcpsimp"><a name="p690mcpsimp"></a><a name="p690mcpsimp"></a><em id="i1269531093520"><a name="i1269531093520"></a><a name="i1269531093520"></a><strong id="b691mcpsimp"><a name="b691mcpsimp"></a><a name="b691mcpsimp"></a>0Ch</strong></em></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p693mcpsimp"><a name="p693mcpsimp"></a><a name="p693mcpsimp"></a><em id="i2069681012357"><a name="i2069681012357"></a><a name="i2069681012357"></a>Standard SPI</em></p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p695mcpsimp"><a name="p695mcpsimp"></a><a name="p695mcpsimp"></a><em id="i18696181016358"><a name="i18696181016358"></a><a name="i18696181016358"></a>READ_FAST4B</em></p>
</td>
</tr>
<tr id="row696mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p698mcpsimp"><a name="p698mcpsimp"></a><a name="p698mcpsimp"></a><em id="i669791043513"><a name="i669791043513"></a><a name="i669791043513"></a>2READ4B</em></p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p700mcpsimp"><a name="p700mcpsimp"></a><a name="p700mcpsimp"></a><em id="i769891014359"><a name="i769891014359"></a><a name="i769891014359"></a><strong id="b701mcpsimp"><a name="b701mcpsimp"></a><a name="b701mcpsimp"></a>3Ch</strong></em></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p703mcpsimp"><a name="p703mcpsimp"></a><a name="p703mcpsimp"></a><em id="i20699710103516"><a name="i20699710103516"></a><a name="i20699710103516"></a>Dual-Output/Dual-Input SPI</em></p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p705mcpsimp"><a name="p705mcpsimp"></a><a name="p705mcpsimp"></a><em id="i13699171083513"><a name="i13699171083513"></a><a name="i13699171083513"></a>READ_DUAL4B</em></p>
</td>
</tr>
<tr id="row706mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p708mcpsimp"><a name="p708mcpsimp"></a><a name="p708mcpsimp"></a><em id="i870020101357"><a name="i870020101357"></a><a name="i870020101357"></a>DREAD4B</em></p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p710mcpsimp"><a name="p710mcpsimp"></a><a name="p710mcpsimp"></a><em id="i197011910163514"><a name="i197011910163514"></a><a name="i197011910163514"></a><strong id="b711mcpsimp"><a name="b711mcpsimp"></a><a name="b711mcpsimp"></a>BCh</strong></em></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p713mcpsimp"><a name="p713mcpsimp"></a><a name="p713mcpsimp"></a><em id="i67015103352"><a name="i67015103352"></a><a name="i67015103352"></a>DualI/O SPI</em></p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p715mcpsimp"><a name="p715mcpsimp"></a><a name="p715mcpsimp"></a><em id="i5702161083511"><a name="i5702161083511"></a><a name="i5702161083511"></a>READ_DUAL_ADDR4B</em></p>
</td>
</tr>
<tr id="row716mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p718mcpsimp"><a name="p718mcpsimp"></a><a name="p718mcpsimp"></a><em id="i07039101358"><a name="i07039101358"></a><a name="i07039101358"></a>4READ4B</em></p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p720mcpsimp"><a name="p720mcpsimp"></a><a name="p720mcpsimp"></a><em id="i670441019359"><a name="i670441019359"></a><a name="i670441019359"></a><strong id="b721mcpsimp"><a name="b721mcpsimp"></a><a name="b721mcpsimp"></a>6Ch</strong></em></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p723mcpsimp"><a name="p723mcpsimp"></a><a name="p723mcpsimp"></a><em id="i14705110103514"><a name="i14705110103514"></a><a name="i14705110103514"></a>Quad-Output/Quad-Input SPI</em></p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p725mcpsimp"><a name="p725mcpsimp"></a><a name="p725mcpsimp"></a><em id="i1170511093517"><a name="i1170511093517"></a><a name="i1170511093517"></a>READ_QUAD4B</em></p>
</td>
</tr>
<tr id="row726mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p728mcpsimp"><a name="p728mcpsimp"></a><a name="p728mcpsimp"></a><em id="i5706121003519"><a name="i5706121003519"></a><a name="i5706121003519"></a>QREAD4B</em></p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p730mcpsimp"><a name="p730mcpsimp"></a><a name="p730mcpsimp"></a><em id="i37071010123520"><a name="i37071010123520"></a><a name="i37071010123520"></a><strong id="b731mcpsimp"><a name="b731mcpsimp"></a><a name="b731mcpsimp"></a>EBh</strong></em></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p733mcpsimp"><a name="p733mcpsimp"></a><a name="p733mcpsimp"></a><em id="i18708101043514"><a name="i18708101043514"></a><a name="i18708101043514"></a>Quad I/O SPI</em></p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p735mcpsimp"><a name="p735mcpsimp"></a><a name="p735mcpsimp"></a><em id="i5708310143514"><a name="i5708310143514"></a><a name="i5708310143514"></a>READ_QUAD_ADDR4B</em></p>
</td>
</tr>
<tr id="row736mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p738mcpsimp"><a name="p738mcpsimp"></a><a name="p738mcpsimp"></a><em id="i07094103354"><a name="i07094103354"></a><a name="i07094103354"></a>PP4B</em></p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p740mcpsimp"><a name="p740mcpsimp"></a><a name="p740mcpsimp"></a><em id="i471021015354"><a name="i471021015354"></a><a name="i471021015354"></a><strong id="b741mcpsimp"><a name="b741mcpsimp"></a><a name="b741mcpsimp"></a>12h</strong></em></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p743mcpsimp"><a name="p743mcpsimp"></a><a name="p743mcpsimp"></a><em id="i4710171063518"><a name="i4710171063518"></a><a name="i4710171063518"></a>Standard SPI</em></p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p745mcpsimp"><a name="p745mcpsimp"></a><a name="p745mcpsimp"></a><em id="i117119103358"><a name="i117119103358"></a><a name="i117119103358"></a>WRITE_STD4B</em></p>
</td>
</tr>
<tr id="row746mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p748mcpsimp"><a name="p748mcpsimp"></a><a name="p748mcpsimp"></a><em id="i16712181014358"><a name="i16712181014358"></a><a name="i16712181014358"></a>4PP4B</em></p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p750mcpsimp"><a name="p750mcpsimp"></a><a name="p750mcpsimp"></a><em id="i15713171019355"><a name="i15713171019355"></a><a name="i15713171019355"></a><strong id="b751mcpsimp"><a name="b751mcpsimp"></a><a name="b751mcpsimp"></a>3Eh</strong></em></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p753mcpsimp"><a name="p753mcpsimp"></a><a name="p753mcpsimp"></a><em id="i871315100353"><a name="i871315100353"></a><a name="i871315100353"></a>Quad I/O SPI</em></p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p755mcpsimp"><a name="p755mcpsimp"></a><a name="p755mcpsimp"></a><em id="i071481016350"><a name="i071481016350"></a><a name="i071481016350"></a>WRITE_QUAD_ADDR4B</em></p>
</td>
</tr>
<tr id="row756mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p758mcpsimp"><a name="p758mcpsimp"></a><a name="p758mcpsimp"></a>BE4K4B Block Erase 4K4B</p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p760mcpsimp"><a name="p760mcpsimp"></a><a name="p760mcpsimp"></a><strong id="b761mcpsimp"><a name="b761mcpsimp"></a><a name="b761mcpsimp"></a>21h</strong></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p763mcpsimp"><a name="p763mcpsimp"></a><a name="p763mcpsimp"></a>Standard SPI</p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p765mcpsimp"><a name="p765mcpsimp"></a><a name="p765mcpsimp"></a>ERASE_SECTOR_4K4B</p>
</td>
</tr>
<tr id="row766mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p768mcpsimp"><a name="p768mcpsimp"></a><a name="p768mcpsimp"></a>BE32K4B Block Erase 32K4B</p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p770mcpsimp"><a name="p770mcpsimp"></a><a name="p770mcpsimp"></a><strong id="b771mcpsimp"><a name="b771mcpsimp"></a><a name="b771mcpsimp"></a>5Ch</strong></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p773mcpsimp"><a name="p773mcpsimp"></a><a name="p773mcpsimp"></a>Standard SPI</p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p775mcpsimp"><a name="p775mcpsimp"></a><a name="p775mcpsimp"></a>ERASE_SECTOR_32K4B</p>
</td>
</tr>
<tr id="row776mcpsimp"><td class="cellrowborder" valign="top" width="21.782178217821784%" headers="mcps1.2.5.1.1 "><p id="p778mcpsimp"><a name="p778mcpsimp"></a><a name="p778mcpsimp"></a><em id="i096261814352"><a name="i096261814352"></a><a name="i096261814352"></a>BE4B Block Erase 64K</em>4B</p>
</td>
<td class="cellrowborder" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.2 "><p id="p780mcpsimp"><a name="p780mcpsimp"></a><a name="p780mcpsimp"></a><em id="i79781182359"><a name="i79781182359"></a><a name="i79781182359"></a><strong id="b781mcpsimp"><a name="b781mcpsimp"></a><a name="b781mcpsimp"></a>DCh</strong></em></p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.3 "><p id="p783mcpsimp"><a name="p783mcpsimp"></a><a name="p783mcpsimp"></a><em id="i5991818103511"><a name="i5991818103511"></a><a name="i5991818103511"></a>Standard SPI</em></p>
</td>
<td class="cellrowborder" valign="top" width="32.67326732673268%" headers="mcps1.2.5.1.4 "><p id="p785mcpsimp"><a name="p785mcpsimp"></a><a name="p785mcpsimp"></a><em id="i6992131812357"><a name="i6992131812357"></a><a name="i6992131812357"></a>ERASE_SECTOR_64K4B</em></p>
</td>
</tr>
</tbody>
</table>

#### DTR模式SPI NOR Flash的移植<a name="ZH-CN_TOPIC_0000001499088017"></a>

>![](public_sys-resources/icon-notice.gif) **须知：** 
>Flash器件本身支持DTR功能，才能进行DTR模式的适配。DTR模式只支持读操作。

驱动中通过宏开关CONFIG\_DTR\_MODE\_SUPPORT来打开和关闭DTR接口，很多平台上是默认没有打开DTR接口的，使用DTR模式必须确保四线接口开放。

u-boot-2022.07版本支持DTR模式的宏开关在menuconfig中通过选项Device Drivers-\> MTD Support-\>SPI Flash Support-\>  Spi Nor Device DTR mode Support打开。

同STR单沿模式适配的不同点，如[图1](#_Ref534271300)所示的红色标记部分。

**图 1**  注册信息示例图<a name="_Ref534271300"></a>  

![](figures/DTR模式.png)

DTR模式移植步骤跟[如何新增一颗SPI NOR Flash](#ZH-CN_TOPIC_0000001498729085)章节一样，这里不再赘述。下面主要阐述同[如何新增一颗SPI NOR Flash](#ZH-CN_TOPIC_0000001498729085)章节步骤2的差异。

从厂家提供的器件手册“**Features”**章节中获取器件所支持的接口类型。

![](figures/zh-cn_image_0000001498848365.png)

通过[表1](#_Ref534271674)所示，可以匹配出器件的接口及其对应的驱动中的宏定义。

**表 1**  SPI DTR接口匹配查询表

<a name="_Ref534271674"></a>
<table><thead align="left"><tr id="row1182mcpsimp"><th class="cellrowborder" valign="top" width="22.000000000000004%" id="mcps1.2.5.1.1"><p id="p1184mcpsimp"><a name="p1184mcpsimp"></a><a name="p1184mcpsimp"></a>器件支持的接口</p>
</th>
<th class="cellrowborder" valign="top" width="12.000000000000002%" id="mcps1.2.5.1.2"><p id="p1186mcpsimp"><a name="p1186mcpsimp"></a><a name="p1186mcpsimp"></a>命令字</p>
</th>
<th class="cellrowborder" valign="top" width="30.000000000000004%" id="mcps1.2.5.1.3"><p id="p1188mcpsimp"><a name="p1188mcpsimp"></a><a name="p1188mcpsimp"></a>对应的FMC的接口</p>
</th>
<th class="cellrowborder" valign="top" width="36.00000000000001%" id="mcps1.2.5.1.4"><p id="p1190mcpsimp"><a name="p1190mcpsimp"></a><a name="p1190mcpsimp"></a>驱动中的宏定义</p>
</th>
</tr>
</thead>
<tbody><tr id="row1192mcpsimp"><td class="cellrowborder" valign="top" width="22.000000000000004%" headers="mcps1.2.5.1.1 "><p id="p1194mcpsimp"><a name="p1194mcpsimp"></a><a name="p1194mcpsimp"></a>4DTRD4B</p>
</td>
<td class="cellrowborder" valign="top" width="12.000000000000002%" headers="mcps1.2.5.1.2 "><p id="p1196mcpsimp"><a name="p1196mcpsimp"></a><a name="p1196mcpsimp"></a><strong id="b1197mcpsimp"><a name="b1197mcpsimp"></a><a name="b1197mcpsimp"></a>EEh</strong></p>
</td>
<td class="cellrowborder" valign="top" width="30.000000000000004%" headers="mcps1.2.5.1.3 "><p id="p1199mcpsimp"><a name="p1199mcpsimp"></a><a name="p1199mcpsimp"></a>DTR Fast Read Quad I/O</p>
</td>
<td class="cellrowborder" valign="top" width="36.00000000000001%" headers="mcps1.2.5.1.4 "><p id="p1201mcpsimp"><a name="p1201mcpsimp"></a><a name="p1201mcpsimp"></a>READ_QUAD_DTR4B</p>
</td>
</tr>
<tr id="row1202mcpsimp"><td class="cellrowborder" valign="top" width="22.000000000000004%" headers="mcps1.2.5.1.1 "><p id="p1204mcpsimp"><a name="p1204mcpsimp"></a><a name="p1204mcpsimp"></a>4DTRD</p>
</td>
<td class="cellrowborder" valign="top" width="12.000000000000002%" headers="mcps1.2.5.1.2 "><p id="p1206mcpsimp"><a name="p1206mcpsimp"></a><a name="p1206mcpsimp"></a><strong id="b1207mcpsimp"><a name="b1207mcpsimp"></a><a name="b1207mcpsimp"></a>EDh</strong></p>
</td>
<td class="cellrowborder" valign="top" width="30.000000000000004%" headers="mcps1.2.5.1.3 "><p id="p1209mcpsimp"><a name="p1209mcpsimp"></a><a name="p1209mcpsimp"></a>DTR Fast Read Quad I/O</p>
</td>
<td class="cellrowborder" valign="top" width="36.00000000000001%" headers="mcps1.2.5.1.4 "><p id="p1211mcpsimp"><a name="p1211mcpsimp"></a><a name="p1211mcpsimp"></a>READ_QUAD_DTR</p>
</td>
</tr>
</tbody>
</table>

### SPI-Nor内核下的移植<a name="ZH-CN_TOPIC_0000001498968089"></a>

-   **[相关驱动路径](#ZH-CN_TOPIC_0000001449048132)**  

-   **[如何新增一颗SPI NOR Flash](#ZH-CN_TOPIC_0000001498729077)**  

#### 相关驱动路径<a name="ZH-CN_TOPIC_0000001449048132"></a>

目前内核下的SPI Nor驱动使用的是标准化的版本。

驱动路径：drivers/mtd/spi-nor/

标准化SPI Nor驱动新器件移植有关系的目录如[表1](#_Ref484782744)所示。

**表 1**  标准化SPI Nor器件相关的主要目录结构

<a name="_Ref484782744"></a>
<table><thead align="left"><tr id="row598mcpsimp"><th class="cellrowborder" valign="top" width="30%" id="mcps1.2.3.1.1"><p id="p600mcpsimp"><a name="p600mcpsimp"></a><a name="p600mcpsimp"></a>文件名</p>
</th>
<th class="cellrowborder" valign="top" width="70%" id="mcps1.2.3.1.2"><p id="p602mcpsimp"><a name="p602mcpsimp"></a><a name="p602mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row604mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p2837111942410"><a name="p2837111942410"></a><a name="p2837111942410"></a>bsp-generic.c</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p3402113816396"><a name="p3402113816396"></a><a name="p3402113816396"></a>内核下的注册信息文件如果bsp-generic.c无法支持就添加到spi-nor.c文件下面。</p>
<p id="p608mcpsimp"><a name="p608mcpsimp"></a><a name="p608mcpsimp"></a>标准驱动框架，定义SPI Nor驱动中主要的数据结构；定义SPI Nor器件id表，移植新SPI Nor器件主要修改的文件；区分不同器件3/4byte切换及其四线使能等操作。</p>
</td>
</tr>
</tbody>
</table>

#### 如何新增一颗SPI NOR Flash<a name="ZH-CN_TOPIC_0000001498729077"></a>

新移植一个SPI NOR Flash器件，简单来说就是往对应厂商的.c文件或者bsp-generic.c的ID注册信息结构体中增加一个ID节点，如[图1](#_Toc486002435)所示。

接下来详细讲述如何在ID表里面新增一颗SPI NOR Flash。

**图 1**  标准驱动中SPI Nor ID注册信息示例<a name="_Toc486002435"></a>  

![](figures/spi_内核.png)

>![](public_sys-resources/icon-notice.gif) **须知：** 
>不像SPI Nor的非标准化驱动，可以对同一个厂家的不同器件适配不同的接口函数，标准驱动中，只对厂家做出区分，如果同一个厂家不同的器件在接口类型的匹配上存在差异，可能需要限制接口来兼容。

1.  填写器件基础信息。

    -   “spi\_nor\_name”：填写器件名字，在启动的阶段方便查看。
    -   0xid1id2id3：填写器件ID，从器件手册中通过查找9FH命令，查看器件ID信息。示例：0xAABBCC
    -   64 \* 1024, 256：分别是器件块大小，器件块数量。示例：器件大小为16M，块大小为64K，那么块数量就是16\*1024/64=256

    例如：根据下面的图和器件信息可以得知：器件大小为32M，块大小为64K，块数量为512

    ![](figures/ID信息-0.png)

    获取器件的**chip size、block size**信息，分别是32MB、64KB：

    -   256Mb: 268,435,456 x 1 bit structure or 134,217,728 x 2 bits \(two I/O mode\) structure or 67,108,864 x 4 bits \(four I/O mode\) structure
    -   Equal Sectors with 4K byte each, or Equal Blocks with 32K byte each or Equal Blocks with 64K byte each

2.  关于读写接口都统一在drivers/mtd/spi-nor/core.h，根据厂家进行区分，参考代码如下。

    ![](figures/params结构体.png)

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >如图，PARAMS\(xxx\)全接口支持表示的是器件支持1-wire（STD和FAST READ）、2-wire（DUAL-OUTPUT/DUAL-INPUT和DUAL-I/O）、4-wire（QUAD-OUTPUT/QUAD-INPUT和QUAD-I/O）所有接口。当ID节点中PARAMS\(xxx\)参数缺省时，器件的接口类型由节点里面的SPI\_NOR\_QUAD\_READ/SPI\_NOR\_DUAL\_READ指定。所以，当新增器件无法全接口匹配时，可以使用SPI\_NOR\_QUAD\_READ/SPI\_NOR\_DUAL\_READ指定器件的接口。

3.  确定的工作时钟。

    >![](public_sys-resources/icon-notice.gif) **须知：** 
    >版本默认发布的工作时钟的值是经过兼容性测试的，所以这个值不建议修改。

    参考器件手册中AC CHARACTERISTICS表获取器件的工作时钟，根据实际使用的接口类型选择相应的时钟：

    ![](figures/3.png)

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >鉴于当前《XX兼容器件列表》中的所有器件均支持FAST READ（由DTS中的m25p,fast-read指定），因此上图中READ命令（对应STD READ）支持的最大时钟频率可以忽略。从器件手册，该器件支持的最大时钟频率为133MHz，然后2READ/4READ接口仅支持至84MHz。由于我们对器件实现是全接口支持（通过PARAMS\(xxx\)定义），故应将器件的时钟频率设定为较小的84MHz。

    确定完器件所能支持的最大时钟，接下来要确定芯片CRG提供给FMC控制器的最大时钟，参考对应芯片手册的“系统”章节，假如FMC的时钟源最佳可以匹配到150MHz的时钟，在boards/dmeb/dts/xxxx-demb.dts文件中，如果是64位项目，对应路径为arch/arm64/boot/dts/vendor/xxxx-demb.dts。找到以下设备节点，并更改spi-max-frequency = <150000000\>;的值，**注意：**真实填写到这个节点的频率值都是2X时钟，也就是说当spi-max-frequency参数填写150000000 \(Hz\) 时，CRG实际提供的时钟是75MHz。

    ![](figures/无标题.png)

    综合上面提到的**器件时钟**和**CRG时钟**，这两个的最小值就是实际接口时钟75MHz。

## SPI NAND Flash器件的移植<a name="ZH-CN_TOPIC_0000001498968097"></a>

-   **[相关驱动路径](#ZH-CN_TOPIC_0000001499088021)**  

-   **[如何新增一颗SPI NAND Flash](#ZH-CN_TOPIC_0000001448888192)**  

### 相关驱动路径<a name="ZH-CN_TOPIC_0000001499088021"></a>

目前SPI Nand驱动使用的都是没有标准化的版本。

-   Uboot的驱动路径：drivers/mtd/nand/raw/fmc100/
-   内核的驱动路径：drivers/mtd/nand/fmc100/

非标准化SPI Nand驱动新器件移植有关系的目录如[表1](#_Ref484780097)所示。

**表 1**  SPI Nand器件相关的主要路径

<a name="_Ref484780097"></a>
<table><thead align="left"><tr id="row621mcpsimp"><th class="cellrowborder" valign="top" width="33%" id="mcps1.2.3.1.1"><p id="p623mcpsimp"><a name="p623mcpsimp"></a><a name="p623mcpsimp"></a>fmc100目录/文件名</p>
</th>
<th class="cellrowborder" valign="top" width="67%" id="mcps1.2.3.1.2"><p id="p625mcpsimp"><a name="p625mcpsimp"></a><a name="p625mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row627mcpsimp"><td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.3.1.1 "><p id="p7484761919"><a name="p7484761919"></a><a name="p7484761919"></a><span>fmc_ids_hi3516cv610.c</span></p>
<p id="p175398579191"><a name="p175398579191"></a><a name="p175398579191"></a><span>fmc_ids_hi3519dv500.c</span></p>
<p id="p115399573199"><a name="p115399573199"></a><a name="p115399573199"></a><span>fmc_ids_hi3511cv100.</span>c</p>
</td>
<td class="cellrowborder" valign="top" width="67%" headers="mcps1.2.3.1.2 "><p id="p631mcpsimp"><a name="p631mcpsimp"></a><a name="p631mcpsimp"></a>SPI Nand器件ID表，移植新SPI Nand器件主要修改的文件。主要包含SPI Nand器件的读写擦除参数；下面描述以<em id="i1103mcpsimp"><a name="i1103mcpsimp"></a><a name="i1103mcpsimp"></a>fmc_ids_hi35xxvxxx.c</em>为例。</p>
</td>
</tr>
<tr id="row632mcpsimp"><td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.3.1.1 "><p id="p634mcpsimp"><a name="p634mcpsimp"></a><a name="p634mcpsimp"></a>fmc100_spi_general.c</p>
</td>
<td class="cellrowborder" valign="top" width="67%" headers="mcps1.2.3.1.2 "><p id="p636mcpsimp"><a name="p636mcpsimp"></a><a name="p636mcpsimp"></a>SPI Nand驱动大部分器件通用的功能驱动代码，包含写使能操作、QE bit使能函数。</p>
</td>
</tr>
</tbody>
</table>

### 如何新增一颗SPI NAND Flash<a name="ZH-CN_TOPIC_0000001448888192"></a>

>![](public_sys-resources/icon-notice.gif) **须知：** 
>FMC控制器自身集成ECC纠错功能，如[图1](#fig229113110384)所示，FMC启动之后会关掉SPI NAND Flash器件的ECC，而关闭ECC这个动作，只能支持将B0h Feature寄存器的bit4置成0。所以，判断一颗SPI NAND Flash器件FMC能不能支持的第一步就是先看看这颗器件的B0h Feature寄存器的bit4是否是ECC\_EN bit，如果不是，那就不支持。

**图 1**  ECC纠错功能图<a name="fig229113110384"></a>  
![](figures/ECC纠错功能图.png "ECC纠错功能图")

新移植一个SPI NAND Flash器件，简单来说就是往_fmc\_ids\_hi35xxvxxx.c_的ID注册信息结构体中增加一个ID节点，如[图2](#_Toc486002432)所示。

以下描述如何在ID表里新增一颗SPI NAND Flash。

**图 2**  非标驱动中SPI Nand ID注册信息示例<a name="_Toc486002432"></a>  

![](figures/spi_nand_基础.png)

1.  填写器件基础信息。

    -   “spi\_nand\_name”：填写器件名字，在启动的阶段方便查看。
    -   \{0xid, 0xid, 0xid\}：填写器件ID，从器件手册中通过查找**9FH**命令，查看器件ID信息。

    ![](figures/ID信息_NAND.png)

    获取器件的**chip size、block size\(erase size\)、page size、OOB size**信息，其他信息不确定的情况下，请保持跟示例中的ID信息一致。

    ![](figures/fmc控制器.png)

2.  从手册的Features章节中获取器件所支持的接口类型

    ![](figures/zh-cn_image_0000001498848385.png)

    上图可以看出器件支持Fast Read, 2READ, DREAD, 4READ, QREAD这几种读模式，通过查询[表1](#_Ref495480325)，可以匹配出spi nor器件所支持的接口及其对应的驱动中的宏定义，如[表1](#_Ref495480325)斜体字所示。写模式同理。器件可能同时支持好几种读模式和写模式，可以根据场景挑选最优模式匹配填写即可。

    根据步骤1中可以知道**器件**的block size是128K，所以我们应该匹配Block Erase 128K命令。

    **表 1**  SPI 接口匹配查询表

    <a name="_Ref495480325"></a>
    <table><thead align="left"><tr id="row418mcpsimp"><th class="cellrowborder" valign="top" width="23%" id="mcps1.2.5.1.1"><p id="p420mcpsimp"><a name="p420mcpsimp"></a><a name="p420mcpsimp"></a>器件支持的接口</p>
    </th>
    <th class="cellrowborder" valign="top" width="12%" id="mcps1.2.5.1.2"><p id="p422mcpsimp"><a name="p422mcpsimp"></a><a name="p422mcpsimp"></a>命令字</p>
    </th>
    <th class="cellrowborder" valign="top" width="33%" id="mcps1.2.5.1.3"><p id="p424mcpsimp"><a name="p424mcpsimp"></a><a name="p424mcpsimp"></a>对应的FMC的接口</p>
    </th>
    <th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.4"><p id="p426mcpsimp"><a name="p426mcpsimp"></a><a name="p426mcpsimp"></a>驱动中的宏定义</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row428mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p430mcpsimp"><a name="p430mcpsimp"></a><a name="p430mcpsimp"></a><em id="i19803111917214"><a name="i19803111917214"></a><a name="i19803111917214"></a>READ</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p432mcpsimp"><a name="p432mcpsimp"></a><a name="p432mcpsimp"></a><em id="i080512191827"><a name="i080512191827"></a><a name="i080512191827"></a><strong id="b433mcpsimp"><a name="b433mcpsimp"></a><a name="b433mcpsimp"></a>03h</strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p435mcpsimp"><a name="p435mcpsimp"></a><a name="p435mcpsimp"></a><em id="i98072199214"><a name="i98072199214"></a><a name="i98072199214"></a>Standard SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p437mcpsimp"><a name="p437mcpsimp"></a><a name="p437mcpsimp"></a><em id="i1380710193215"><a name="i1380710193215"></a><a name="i1380710193215"></a>READ_STD</em></p>
    </td>
    </tr>
    <tr id="row438mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p440mcpsimp"><a name="p440mcpsimp"></a><a name="p440mcpsimp"></a><em id="i680814193219"><a name="i680814193219"></a><a name="i680814193219"></a>FAST READ</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p442mcpsimp"><a name="p442mcpsimp"></a><a name="p442mcpsimp"></a><em id="i11809819923"><a name="i11809819923"></a><a name="i11809819923"></a><strong id="b443mcpsimp"><a name="b443mcpsimp"></a><a name="b443mcpsimp"></a>0Bh</strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p445mcpsimp"><a name="p445mcpsimp"></a><a name="p445mcpsimp"></a><em id="i381012191023"><a name="i381012191023"></a><a name="i381012191023"></a>Standard SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p447mcpsimp"><a name="p447mcpsimp"></a><a name="p447mcpsimp"></a><em id="i2810111913219"><a name="i2810111913219"></a><a name="i2810111913219"></a>READ_FAST</em></p>
    </td>
    </tr>
    <tr id="row448mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p450mcpsimp"><a name="p450mcpsimp"></a><a name="p450mcpsimp"></a><em id="i178116191826"><a name="i178116191826"></a><a name="i178116191826"></a>2READ</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p452mcpsimp"><a name="p452mcpsimp"></a><a name="p452mcpsimp"></a><em id="i1081271910211"><a name="i1081271910211"></a><a name="i1081271910211"></a><strong id="b453mcpsimp"><a name="b453mcpsimp"></a><a name="b453mcpsimp"></a>3Bh</strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p455mcpsimp"><a name="p455mcpsimp"></a><a name="p455mcpsimp"></a><em id="i1381216195211"><a name="i1381216195211"></a><a name="i1381216195211"></a>Dual-Output/Dual-Input SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p457mcpsimp"><a name="p457mcpsimp"></a><a name="p457mcpsimp"></a><em id="i1981311197218"><a name="i1981311197218"></a><a name="i1981311197218"></a>READ_DUAL</em></p>
    </td>
    </tr>
    <tr id="row458mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p460mcpsimp"><a name="p460mcpsimp"></a><a name="p460mcpsimp"></a><em id="i18141119924"><a name="i18141119924"></a><a name="i18141119924"></a>DREAD</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p462mcpsimp"><a name="p462mcpsimp"></a><a name="p462mcpsimp"></a><em id="i881514191823"><a name="i881514191823"></a><a name="i881514191823"></a><strong id="b463mcpsimp"><a name="b463mcpsimp"></a><a name="b463mcpsimp"></a>BBh</strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p465mcpsimp"><a name="p465mcpsimp"></a><a name="p465mcpsimp"></a><em id="i58155193218"><a name="i58155193218"></a><a name="i58155193218"></a>DualI/O SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p467mcpsimp"><a name="p467mcpsimp"></a><a name="p467mcpsimp"></a><em id="i581621917219"><a name="i581621917219"></a><a name="i581621917219"></a>READ_DUAL_ADDR</em></p>
    </td>
    </tr>
    <tr id="row468mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p470mcpsimp"><a name="p470mcpsimp"></a><a name="p470mcpsimp"></a><em id="i881719198218"><a name="i881719198218"></a><a name="i881719198218"></a>4READ</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p472mcpsimp"><a name="p472mcpsimp"></a><a name="p472mcpsimp"></a><em id="i5817101918219"><a name="i5817101918219"></a><a name="i5817101918219"></a><strong id="b473mcpsimp"><a name="b473mcpsimp"></a><a name="b473mcpsimp"></a>6Bh</strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p475mcpsimp"><a name="p475mcpsimp"></a><a name="p475mcpsimp"></a><em id="i781811199210"><a name="i781811199210"></a><a name="i781811199210"></a>Quad-Output/Quad-Input SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p477mcpsimp"><a name="p477mcpsimp"></a><a name="p477mcpsimp"></a><em id="i181941915218"><a name="i181941915218"></a><a name="i181941915218"></a>READ_QUAD</em></p>
    </td>
    </tr>
    <tr id="row478mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p480mcpsimp"><a name="p480mcpsimp"></a><a name="p480mcpsimp"></a><em id="i182018191420"><a name="i182018191420"></a><a name="i182018191420"></a>QREAD</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p482mcpsimp"><a name="p482mcpsimp"></a><a name="p482mcpsimp"></a><em id="i28234196212"><a name="i28234196212"></a><a name="i28234196212"></a><strong id="b483mcpsimp"><a name="b483mcpsimp"></a><a name="b483mcpsimp"></a>EBh</strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p485mcpsimp"><a name="p485mcpsimp"></a><a name="p485mcpsimp"></a><em id="i48242192217"><a name="i48242192217"></a><a name="i48242192217"></a>Quad I/O SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p487mcpsimp"><a name="p487mcpsimp"></a><a name="p487mcpsimp"></a><em id="i1482561919217"><a name="i1482561919217"></a><a name="i1482561919217"></a>READ_QUAD_ADDR</em></p>
    </td>
    </tr>
    <tr id="row488mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p490mcpsimp"><a name="p490mcpsimp"></a><a name="p490mcpsimp"></a><em id="i6825171920220"><a name="i6825171920220"></a><a name="i6825171920220"></a>PP</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p492mcpsimp"><a name="p492mcpsimp"></a><a name="p492mcpsimp"></a><em id="i582691920210"><a name="i582691920210"></a><a name="i582691920210"></a><strong id="b493mcpsimp"><a name="b493mcpsimp"></a><a name="b493mcpsimp"></a>02h</strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p495mcpsimp"><a name="p495mcpsimp"></a><a name="p495mcpsimp"></a><em id="i182711191724"><a name="i182711191724"></a><a name="i182711191724"></a>Standard SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p497mcpsimp"><a name="p497mcpsimp"></a><a name="p497mcpsimp"></a><em id="i182812191022"><a name="i182812191022"></a><a name="i182812191022"></a>WRITE_STD</em></p>
    </td>
    </tr>
    <tr id="row498mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p500mcpsimp"><a name="p500mcpsimp"></a><a name="p500mcpsimp"></a>DPP</p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p502mcpsimp"><a name="p502mcpsimp"></a><a name="p502mcpsimp"></a><strong id="b503mcpsimp"><a name="b503mcpsimp"></a><a name="b503mcpsimp"></a>A2h</strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p505mcpsimp"><a name="p505mcpsimp"></a><a name="p505mcpsimp"></a>Dual-Output/Dual-Input SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p507mcpsimp"><a name="p507mcpsimp"></a><a name="p507mcpsimp"></a>WRITE_DUAL</p>
    </td>
    </tr>
    <tr id="row508mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p510mcpsimp"><a name="p510mcpsimp"></a><a name="p510mcpsimp"></a>2PP</p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p512mcpsimp"><a name="p512mcpsimp"></a><a name="p512mcpsimp"></a><strong id="b513mcpsimp"><a name="b513mcpsimp"></a><a name="b513mcpsimp"></a>D2h</strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p515mcpsimp"><a name="p515mcpsimp"></a><a name="p515mcpsimp"></a>Dual I/O SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p517mcpsimp"><a name="p517mcpsimp"></a><a name="p517mcpsimp"></a>WRITE_DUAL_ADDR</p>
    </td>
    </tr>
    <tr id="row518mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p520mcpsimp"><a name="p520mcpsimp"></a><a name="p520mcpsimp"></a><em id="i48112719214"><a name="i48112719214"></a><a name="i48112719214"></a>QPP</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p522mcpsimp"><a name="p522mcpsimp"></a><a name="p522mcpsimp"></a><em id="i158218271210"><a name="i158218271210"></a><a name="i158218271210"></a><strong id="b523mcpsimp"><a name="b523mcpsimp"></a><a name="b523mcpsimp"></a>32h</strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p525mcpsimp"><a name="p525mcpsimp"></a><a name="p525mcpsimp"></a><em id="i5823271219"><a name="i5823271219"></a><a name="i5823271219"></a>Quad-Output/Quad-Input SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p527mcpsimp"><a name="p527mcpsimp"></a><a name="p527mcpsimp"></a><em id="i188317271525"><a name="i188317271525"></a><a name="i188317271525"></a>WRITE_QUAD</em></p>
    </td>
    </tr>
    <tr id="row528mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p530mcpsimp"><a name="p530mcpsimp"></a><a name="p530mcpsimp"></a>4PP</p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p532mcpsimp"><a name="p532mcpsimp"></a><a name="p532mcpsimp"></a><strong id="b533mcpsimp"><a name="b533mcpsimp"></a><a name="b533mcpsimp"></a>38h</strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p535mcpsimp"><a name="p535mcpsimp"></a><a name="p535mcpsimp"></a>Quad I/O SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p537mcpsimp"><a name="p537mcpsimp"></a><a name="p537mcpsimp"></a>WRITE_QUAD_ADDR</p>
    </td>
    </tr>
    <tr id="row538mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p540mcpsimp"><a name="p540mcpsimp"></a><a name="p540mcpsimp"></a>Block Erase 4K</p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p542mcpsimp"><a name="p542mcpsimp"></a><a name="p542mcpsimp"></a><strong id="b543mcpsimp"><a name="b543mcpsimp"></a><a name="b543mcpsimp"></a>20h</strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p545mcpsimp"><a name="p545mcpsimp"></a><a name="p545mcpsimp"></a>Standard SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p547mcpsimp"><a name="p547mcpsimp"></a><a name="p547mcpsimp"></a>ERASE_SECTOR_4K</p>
    </td>
    </tr>
    <tr id="row548mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p550mcpsimp"><a name="p550mcpsimp"></a><a name="p550mcpsimp"></a>Block Erase 32K</p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p552mcpsimp"><a name="p552mcpsimp"></a><a name="p552mcpsimp"></a><strong id="b553mcpsimp"><a name="b553mcpsimp"></a><a name="b553mcpsimp"></a>52h</strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p555mcpsimp"><a name="p555mcpsimp"></a><a name="p555mcpsimp"></a>Standard SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p557mcpsimp"><a name="p557mcpsimp"></a><a name="p557mcpsimp"></a>ERASE_SECTOR_32K</p>
    </td>
    </tr>
    <tr id="row558mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p560mcpsimp"><a name="p560mcpsimp"></a><a name="p560mcpsimp"></a>Block Erase 64K</p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p562mcpsimp"><a name="p562mcpsimp"></a><a name="p562mcpsimp"></a><strong id="b563mcpsimp"><a name="b563mcpsimp"></a><a name="b563mcpsimp"></a>D8h</strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p565mcpsimp"><a name="p565mcpsimp"></a><a name="p565mcpsimp"></a>Standard SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p567mcpsimp"><a name="p567mcpsimp"></a><a name="p567mcpsimp"></a>ERASE_SECTOR_64K</p>
    </td>
    </tr>
    <tr id="row568mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p570mcpsimp"><a name="p570mcpsimp"></a><a name="p570mcpsimp"></a><em id="i162457358219"><a name="i162457358219"></a><a name="i162457358219"></a>Block Erase 128K</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p572mcpsimp"><a name="p572mcpsimp"></a><a name="p572mcpsimp"></a><em id="i924812351821"><a name="i924812351821"></a><a name="i924812351821"></a><strong id="b573mcpsimp"><a name="b573mcpsimp"></a><a name="b573mcpsimp"></a>D8h</strong></em></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p575mcpsimp"><a name="p575mcpsimp"></a><a name="p575mcpsimp"></a><em id="i1824913351522"><a name="i1824913351522"></a><a name="i1824913351522"></a>Standard SPI</em></p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p577mcpsimp"><a name="p577mcpsimp"></a><a name="p577mcpsimp"></a><em id="i1825003512218"><a name="i1825003512218"></a><a name="i1825003512218"></a>ERASE_SECTOR_128K</em></p>
    </td>
    </tr>
    <tr id="row578mcpsimp"><td class="cellrowborder" valign="top" width="23%" headers="mcps1.2.5.1.1 "><p id="p580mcpsimp"><a name="p580mcpsimp"></a><a name="p580mcpsimp"></a>Block Erase 256K</p>
    </td>
    <td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.2 "><p id="p582mcpsimp"><a name="p582mcpsimp"></a><a name="p582mcpsimp"></a><strong id="b583mcpsimp"><a name="b583mcpsimp"></a><a name="b583mcpsimp"></a>D8h</strong></p>
    </td>
    <td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p id="p585mcpsimp"><a name="p585mcpsimp"></a><a name="p585mcpsimp"></a>Standard SPI</p>
    </td>
    <td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="p587mcpsimp"><a name="p587mcpsimp"></a><a name="p587mcpsimp"></a>ERASE_SECTOR_256K</p>
    </td>
    </tr>
    </tbody>
    </table>

3.  确定接口的dummy值和工作时钟

    1.  **Dummy num的确认**

    参照手册SPI NAND Flash的SPI接口的定义：

    （1）Standard SPI STD Read的Dummy值为1，所有Write及Erase接口的Dummy值为0；

    （2）Dual-Output/Dual-Input SPI和Quad-Output/Quad-Input SPI接口Dummy值为1；

    （3）Dual I/O SPI和Quad I/O SPI的接口Dummy值要参考手册计算：

    -   Dual I/O SPI Read

        **图 3**  Dual I/O SPI Read时序图<a name="fig862mcpsimp"></a>  
        ![](figures/Dual-I-O-SPI-Read时序图.png "Dual-I-O-SPI-Read时序图")

        从器件手册中的波形图可以看出Dual I/O SPI Read需要16-19的4个dummy cycle的时钟周期，又因为接口是两线，所以相当于要有8 dummy cycle bit，相当于1 dummy cycle Byte。根据芯片手册dummy\_num的定义：&READ\_DUAL\_ADDR\(**1**, INFINITE, 120\)中dummy值填1。

    -   Quad I/O SPI Read

        **图 4**  Quad I/O SPI Read时序图<a name="fig868mcpsimp"></a>  
        ![](figures/Quad-I-O-SPI-Read时序图.png "Quad-I-O-SPI-Read时序图")

        从器件手册中的波形图可以看出Quad I/O SPI Read需要12-13的2个dummy cycle的时钟周期。又因为接口是四线，所以相当于要有8 dummy cycle bit，相当于1 dummy cycle Byte。根据芯片手册dummy\_num的定义：&READ\_QUAD\_ADDR \(**1**, INFINITE, 120\)中dummy值填1。

    1.  **接口工作时钟**

    举个例子，接口&READ\_QUAD\_ADDR\(1, INFINITE,  **120**\)中的工作频率是依据每个手册里面的AC CHARACTERISTICS表获取。

    **图 5**  AC CHARACTERISTICS表<a name="fig876mcpsimp"></a>  
    ![](figures/AC-CHARACTERISTICS表.png "AC-CHARACTERISTICS表")

4.  当根据上面几个步骤填好如下图接口的信息之后，要匹配宏定义。

    ![](figures/zh-cn_image_0000001448248548.png)

    在_fmc\_ids\_hi35xxvxxx.c_源代码路径开头几行中匹配宏定义：

    ![](figures/zh-cn_image_0000001448248544.png)

5.  匹配完接口信息，最后一步要匹配器件相关函数钩子&spi\_driver\_no\_qe和&spi\_driver\_general,（结构体struct spi\_drv）。

    ```
    .wait_ready = spi_general_wait_ready,
    .write_enable = spi_general_write_enable,
    .qe_enable = spi_general_qe_enable,或.qe_enable = spi_do_not_qe_enable
    ```

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >目前驱动中&spi\_driver\_no\_qe和&spi\_driver\_general对于大部分SPI NAND Flash厂家的所使用的功能函数都是有匹配的，如果新增器件是表格中所列厂家的器件可以尝试使用现成的，不需要额外匹配。

    -   .wait\_ready = spi\_general\_wait\_ready,等待器件ready。

        通过读器件C0h feature寄存器的bit0 WIP来判断器件是否处于空闲状态，目前所有SPI NAND Flash都满足这个机制。

        ![](figures/zh-cn_image_0000001448888224.png)

    -   .write\_enable = spi\_general\_write\_enable,写使能接口。

        通过写C0h feature寄存器的bit1 WEL来改变器件是否可操作，目前所有SPI NAND Flash都满足这个机制。

        ![](figures/zh-cn_image_0000001498729109.png)

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >区别于SPI NOR Flash，SPI NAND Flash器件是不需要复位脚的，因为FMC会自动下发复位命令，所以，SPI NAND Flash默认匹配为四线模式。但是，不是所有的厂家的SPI NAND Flash器件出厂时都默认四线，根据QE bit的情况分为两类。

    **图 6**  不带QE bit的Feature寄存器<a name="fig1322mcpsimp"></a>  
    ![](figures/不带QE-bit的Feature寄存器.png "不带QE-bit的Feature寄存器")

    **图 7**  带QE bit的Feature寄存器<a name="fig1324mcpsimp"></a>  
    ![](figures/带QE-bit的Feature寄存器.png "带QE-bit的Feature寄存器")

    -   .qe\_enable = spi\_do\_not\_qe\_enable，器件四线接口使能的函数接口：有的SPI NAND Flash器件默认上电是四线使能，所以不需要使能四线。但是，有的SPI NAND Flash需要使能四线才能使用QUAD接口，对应的函数接口是：.qe\_enable = spi\_general\_qe\_enable。

    ![](figures/zh-cn_image_0000001498848381.png)

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >当前市面上的SPI NAND Flash的QE bit使能都是遵循上面驱动中的操作。如果所新增的器件QE bit使能的方式有所差异，可以参考上面的驱动代码进行修改。

6.  将ID合入到_fmc\_ids\_hi35xxvxxx.c_文件中后，编译烧写上电启动查看U-Boot的打印信息，查看ECC是否跟手册要求的ECC类型匹配。

    ![](figures/zh-cn_image_0000001499088053.png)

    >![](public_sys-resources/icon-warning.gif) **警告：** 
    >驱动匹配出的ECC大小必须保证不小于SPI NAND Flash手册要求的ECC大小。建议用户在实际使用过程中尽量匹配更高的ECC类型，这样有利于提高器件的寿命。
    >在使用量产工具（spinand\_product/nand\_product）制作烧录镜像时，所输入ECC type参数：
    >ECC type ECC size:
    >1        4bit/512B
    >2        16bit/1K
    >3        24bit/1K
    >4        28bit/1K
    >一定要匹配实际使用的ECC type，可以从U-Boot驱动打印信息中获取。

# 常见问题整理<a name="ZH-CN_TOPIC_0000001448888204"></a>

-   **[SPI NOR Flash 3byte/4byte启动和SPI NAND Flash 1/4线启动](#ZH-CN_TOPIC_0000001499088025)**  

-   **[BurnTool显示烧写成功，但串口没打印](#ZH-CN_TOPIC_0000001448248520)**  

-   **[4bit ECC、8bit ECC和8bit/1k ECC、16bit/1k ECC](#ZH-CN_TOPIC_0000001448248528)**  

-   **[使用大容量NAND应该注意的地方](#ZH-CN_TOPIC_0000001498848361)**  

-   **[为什么在NAND上, U-Boot保存环境变量后，系统无法启动](#ZH-CN_TOPIC_0000001498729081)**  

-   **[如何正确使用mtd-utils的nandwrite裸写工具](#ZH-CN_TOPIC_0000001448248516)**  

-   **[如何查看U-Boot下flash相关的报错信息以及器件名长度限制](#ZH-CN_TOPIC_0000001731168905)**  

-   **[Hi3516CV610/Hi3516CV608芯片 Flash最高频率支持修改](#ZH-CN_TOPIC_0000002019701261)**  

-   **[多Die功能驱动适配](#ZH-CN_TOPIC_0000002629287932)**  

## SPI NOR Flash 3byte/4byte启动和SPI NAND Flash 1/4线启动<a name="ZH-CN_TOPIC_0000001499088025"></a>

3Byte/4Byte地址位宽这个概念是针对于SPI Nor的。芯片在上电启动的时候，会去读取SPI NOR Flash的前1MB空间，单板上的3Byte/4Byte决定了控制器读取时下发的地址宽度。

-   3Byte地址位宽最大的寻址空间是16MB，所以对于容量不大于16MB的SPI NOR Flash的3Byte/4Byte模式拨码必须是3Byte；
-   对于大部分32MB及其更大容量的SPI NOR Flash，出厂时器件默认是3Byte模式，意味着只能访问前16MB空间，所以此时3Byte/4Byte模式拨码必须是3Byte；
-   对于一小部分32MB及其更大容量的SPI NOR Flash，出厂时器件默认是4Byte模式，这类器件3Byte/4Byte模式拨码必须是4Byte。

1/4线启动是针对SPI NAND Flash的，这里必须强调SPI NOR Flash是默认1线启动，几乎所有的SPI NAND Flash都支持1线和4线，4线接口向下兼容1线。1/4线拨码取决于硬件设计：

-   当[图1](#_Ref495483219)SIO3接到芯片上有效IO上时，表示支持4线，1/4线拨码应拨成4线启动，可以得到更快的启动速度；
-   当[图1](#_Ref495483219)  SIO3没有接有效IO时，这种场景是有的，因为产品SPI Nor和SPI Nand是共焊盘的，而SPI NOR Flash IO3一般复用成reset信号，此时1/4线拨码应拨成1线启动。

**图 1**  8-WSON 封装<a name="_Ref495483219"></a>  
![](figures/8-WSON-封装.png "8-WSON-封装")

## BurnTool显示烧写成功，但串口没打印<a name="ZH-CN_TOPIC_0000001448248520"></a>

实际使用过程中，我们可能会遇到这样的一个场景，出现BurnTool提示写成功，但是串口却持续输出空格。一般情况下有两个情况可能导致这种问题：

-   SPI Nor 3Byte/4Byte问题

    确认3Byte/4Byte问题的方法是，Fastboot先选择烧写DDR，启动之后读写数据，如果读出来的数据跟原始数据对比发现数据错位，基本上可以确认是3Byte/4Byte接口问题。还有一种厂家是掉电能启动，发送复位命令发现Flash启动不了，一般也是这个问题。

    **图 1**  SPI Nor 3Byte/4Byte问题数据对比图<a name="fig251mcpsimp"></a>  
    ![](figures/SPI-Nor-3Byte-4Byte问题数据对比图.png "SPI-Nor-3Byte-4Byte问题数据对比图")

    **SPI Nor 3Byte/4Byte问题处理方法：**检查一下单板拨码，或者要检查一下软件复位流程是否成功。

-   SPI Nor/SPI Nand 4线问题

    确认4线接口问题的方法是，Fastboot先选择烧写DDR，启动之后读写数据，如果发现读出来的数据跟原始数据对比出现很多1bit翻转的情况，基本上可以确认是4线接口问题。

    **图 2**  SPI Nor/SPI Nand 4线问题数据对比图<a name="fig258mcpsimp"></a>  
    ![](figures/SPI-Nor-SPI-Nand-4线问题数据对比图.png "SPI-Nor-SPI-Nand-4线问题数据对比图")

    **SPI Nor/SPI Nand 4线问题处理方法：**检查一下硬件的接口连线。

    -   IO3必须接有效的IO信息线；
    -   IO3必须加上拉。

## 4bit ECC、8bit ECC和8bit/1k ECC、16bit/1k ECC<a name="ZH-CN_TOPIC_0000001448248528"></a>

由于历史原因，用户可能会对4bit ECC和8bit/1K ECC，8bit ECC和16bit/1k ECC产生混淆。器件说的4bit ECC和8bit ECC每个纠错单元是512B，而Fmcv100的8bit和16bit每个纠错单元是1KB（1KB指1KB数量级，并不是严格意义上的1024Byte；512B指512数量级，并不是严格的512Byte，一般是526Byte）。所以，其实4bit/512B等价于8bit/1K，8bit/512B等价于16bit/1K。

建议我们的开发和支撑人员在跟客户交流ECC的时候，把纠错单元的大小也指明，免得造成误解。

## 使用大容量NAND应该注意的地方<a name="ZH-CN_TOPIC_0000001498848361"></a>

大容量 NAND是指容量\>4G的NAND器件。4G是一个32位无符号整型所能表示的最大极限，超过这个界限，32位变量会发生回绕。当前测试过的最大容量为8G。使用\>4G的器件时，应该注意文件系统（UBI/YAFFS2）分区大小不能超过4G，否则文件系统可能回绕。

## 为什么在NAND上, U-Boot保存环境变量后，系统无法启动<a name="ZH-CN_TOPIC_0000001498729081"></a>

有些用户在NAND上烧写完U-Boot后，系统能正常启动，但保存环境变量后，系统无法启动。

原因如[图1](#_Ref495477416)所示，U-Boot占三个好块，NAND起始位置有三个坏块，保存环境变量后，fastboot内容被擦除，系统无法启动。这个时候，要把环境变量地址往后挪。

**图 1**  坏块分布示意图<a name="_Ref495477416"></a>  
![](figures/坏块分布示意图.png "坏块分布示意图")

## 如何正确使用mtd-utils的nandwrite裸写工具<a name="ZH-CN_TOPIC_0000001448248516"></a>

使用mtd-utils的nandwrite裸写工具时，如果写的是u-boot.bin镜像，且镜像大小大于Nand Flash的一个块的大小，一定要保证u-boot.bin镜像的数据按块对齐填充。否则，写进去的u-boot.bin镜像无法正常启动。

具体原因如下：

由于个别Nand Flash出厂时坏块标记位（BB，Bad Block）被标记为非全0的数，例如0xFE，在判断坏块的时候，容易被FMC控制器利用ECC纠错为0xFF\(因为全0xFF在控制器的ECC算法上是合法可纠错的\)，故在每一个page的OOB信息的最后两个byte设置空块标记（EB，Empty Block）位。如[图1](#_Toc486002436)所示，在U-Boot启动时，逻辑上把block视为好块的前提条件是：block的第一个page 1和最后一个page N的BB=0xFF，EB=0x00。

**图 1**  Nand Flash 块结构图<a name="_Toc486002436"></a>  
![](figures/Nand-Flash-块结构图.jpg "Nand-Flash-块结构图")

nandwrite是根据镜像文件大小逐页写数据的，并且写page时，会自动将当页的EB位配置为0x00。当写的最后一个page不是所在block的最后一个page时，由于所在block最后一个page的EB=0xFF，逻辑就是视这个block为空块不会去读数据，导致U-Boot启动失败。

值得注意的是，由于Nand Flash器件出厂时保证第一个块为好块，故逻辑不会去判断第一个块的情况，所以当u-boot.bin镜像大小小于一个块大小时，U-Boot是可以正常启动的。

此外，一旦U-Boot正常启动，软件上我们不会再去判断EB位，这也是为什么使用nandwrite写内核镜像和文件系统镜像时可以不考虑镜像大小是否块对齐。

## 如何查看U-Boot下flash相关的报错信息以及器件名长度限制<a name="ZH-CN_TOPIC_0000001731168905"></a>

U-Boot下部分flash相关的报错信息都是默认未打开的。如果需要此信息，可以在configs/hi35xxx\_defconfig，将CONFIG\_LOGLEVEL=4修改成CONFIG\_LOGLEVEL=8。

flash器件在适配过程中，器件名的长度是有限制的，当前器件名长度限制在32bit以内，超过这个长度会导致器件启动失败。如需调整这个器件名长度，修改文件include/linux/mtd/mtd.h，将MAX\_FLASH\_NAME\_LEN宏定义的值调大即可。

## Hi3516CV610/Hi3516CV608芯片 Flash最高频率支持修改<a name="ZH-CN_TOPIC_0000002019701261"></a>

Flash频率高低决定了Flash读速，影响了U-Boot镜像、内核镜像、rootfs镜像加载及文件系统读速，对快速启动有极其重要的影响。

Hi3516CV610和Hi3516CV608芯片Flash默认电压是1.8V，此电压下最高只能支持到75MHz频率。如果选型的Flash能支持更高频率，需要修改BOOT表格FMC\_VOLT\_REG寄存器，使Flash电压支持到3.3V。

如下图所示，修改BOOT表格中FMC\_VOLT\_REG项的Value值：可以填0x0或者0x1 （当前版本默认是0x1）

SFC器件工作电压和速率选择：

0x0: 最高支持99MHz（仅3.3V支持）

0x1: 最高支持75MHz \(3.3V/1.8V均支持\)

**图 1**  BOOT表格<a name="fig16709715532"></a>  
![](figures/BOOT表格.png "BOOT表格")

表格路径：boards/dmeb/tools/pc/boot\_tools/

>![](public_sys-resources/icon-note.gif) **说明：** 
>请根据产品实际Flash选型对应型号Flash手册查看Flash支持的最高频率，再确定是否要修改。

## 多Die功能驱动适配<a name="ZH-CN_TOPIC_0000002629287932"></a>

**方案设计思路<a name="section2926165115572"></a>**

硬件多Die逻辑：多Die芯片如2Gbit芯片由两个1Gbit的Die堆叠而成，在逻辑上共享片选，但拥有独立的内部存储阵列。访问第2个Die时，必须满足两个条件：

-   发送Die选中命令：向芯片发送特定指令（如0xC2）切换内部活跃Die。
-   物理地址回绕：发送给2Die的行地址（Row Address 必须扣除1Die的偏移量，从0x0开始重新计算）。

内存控制器适配策略：核心需在内存控制器的read、write、erase核心入口函数中实现对访问地址的判断和发送切换接口命令。

**代码修改思路<a name="section1693141013581"></a>**

-   在器件适配的结构体中添加两个成员用于描述2Die相关信息
    -   成员一：用于描述该器件是1Die还是2Die器件。
    -   成员二：用于定义单Die 的边界大小。

-   在读写擦接口（read/write/ erase ）中注入判断：
    -   检查是否为2Die器件，若不是则继续执行后续流程。
    -   如果是2Die器件，则判断偏移地址是否大于等于单个Die的容量。如果是，将偏移地址减去一个 Die 的容量。然后调用切换Die的接口，完成后正常做读写擦代码即可。

**实现切换Die的接口函数 send\_die\_select\_cmd<a name="section14240163410589"></a>**

判断超过单 Die 边界后 ，利用 fmc 寄存器（如 FMC\_CMD, FMC\_OP\_CFG等 ）发送 0xc2（命令为示例）命令给器件做切换 Die 处理 。

