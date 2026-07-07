# 前言<a name="ZH-CN_TOPIC_0000001945344881"></a>

**概述<a name="section4537382116410"></a>**

本文为使用DEVSTAT（Device status）的软件开发工程师而写，目的是为您在开发过程中提供使用指导和帮助。

**产品版本<a name="section20214455518"></a>**

与本文档相对应的产品版本如下：

<a name="table108mcpsimp"></a>
<table><thead align="left"><tr id="row113mcpsimp"><th class="cellrowborder" valign="top" width="32%" id="mcps1.1.3.1.1"><p id="p115mcpsimp"><a name="p115mcpsimp"></a><a name="p115mcpsimp"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68%" id="mcps1.1.3.1.2"><p id="p117mcpsimp"><a name="p117mcpsimp"></a><a name="p117mcpsimp"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row631219864413"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row119mcpsimp"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p121mcpsimp"><a name="p121mcpsimp"></a><a name="p121mcpsimp"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p123mcpsimp"><a name="p123mcpsimp"></a><a name="p123mcpsimp"></a>V610</p>
</td>
</tr>
<tr id="row1013241913168"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p7132121914166"><a name="p7132121914166"></a><a name="p7132121914166"></a>Hi3511C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p101321319151617"><a name="p101321319151617"></a><a name="p101321319151617"></a>V100</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section4378592816410"></a>**

本文档主要适用于软件开发工程师。

**符号约定<a name="section133020216410"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table2622507016410"></a>
<table><thead align="left"><tr id="row1530720816410"><th class="cellrowborder" valign="top" width="20.580000000000002%" id="mcps1.1.3.1.1"><p id="p6450074116410"><a name="p6450074116410"></a><a name="p6450074116410"></a><strong id="b2136615816410"><a name="b2136615816410"></a><a name="b2136615816410"></a>符号</strong></p>
</th>
<th class="cellrowborder" valign="top" width="79.42%" id="mcps1.1.3.1.2"><p id="p5435366816410"><a name="p5435366816410"></a><a name="p5435366816410"></a><strong id="b5941558116410"><a name="b5941558116410"></a><a name="b5941558116410"></a>说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1372280416410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p3734547016410"><a name="p3734547016410"></a><a name="p3734547016410"></a><a name="image2670064316410"></a><a name="image2670064316410"></a><span><img class="" id="image2670064316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001912665798.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p1757432116410"><a name="p1757432116410"></a><a name="p1757432116410"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row466863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1432579516410"><a name="p1432579516410"></a><a name="p1432579516410"></a><a name="image4895582316410"></a><a name="image4895582316410"></a><span><img class="" id="image4895582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001912825706.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p959197916410"><a name="p959197916410"></a><a name="p959197916410"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row123863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1232579516410"><a name="p1232579516410"></a><a name="p1232579516410"></a><a name="image1235582316410"></a><a name="image1235582316410"></a><span><img class="" id="image1235582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001945344889.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p123197916410"><a name="p123197916410"></a><a name="p123197916410"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row5786682116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p2204984716410"><a name="p2204984716410"></a><a name="p2204984716410"></a><a name="image4504446716410"></a><a name="image4504446716410"></a><span><img class="" id="image4504446716410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001912665806.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4388861916410"><a name="p4388861916410"></a><a name="p4388861916410"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p1238861916410"><a name="p1238861916410"></a><a name="p1238861916410"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row2856923116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p5555360116410"><a name="p5555360116410"></a><a name="p5555360116410"></a><a name="image799324016410"></a><a name="image799324016410"></a><span><img class="" id="image799324016410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001912825710.png"></span></p>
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
<td class="cellrowborder" valign="top" width="53.16%" headers="mcps1.1.4.1.3 "><p id="p1946537916410"><a name="p1946537916410"></a><a name="p1946537916410"></a>第一次临时版本发布。</p>
</td>
</tr>
</tbody>
</table>

# 概述<a name="ZH-CN_TOPIC_0000001912665486"></a>

DEVSTAT全称为Device status，是为用户提供的能够查询芯片部分设备状态的模块。本文主要介绍DEVSTAT的接口说明和使用注意事项。

# 功能描述<a name="ZH-CN_TOPIC_0000001945695281"></a>

使用DEVSTAT提供的接口，用户可以查询芯片内部的设备状态信息，如DDR时钟、DDR位宽、FMC时钟等。

除DEVSTAT模块外，其他模块查询状态的接口汇总如下：

-   使用ss\_mpi\_sys\_query\_mmz\_status接口查询MMZ的总内存和剩余可用内存，可参考文档《MPP 媒体处理软件 V6.0 开发参考》的“系统控制”章节。
-   使用ss\_mpi\_vi\_query\_pipe\_status接口查询VI PIPE状态，使用ss\_mpi\_vi\_query\_chn\_status接口查询VI通道状态，可参考文档《MPP 媒体处理软件 V6.0 开发参考》的“视频输入”章节。
-   使用ss\_mpi\_venc\_query\_status接口查询VENC通道状态，可参考文档《MPP 媒体处理软件 V6.0 开发参考》的“视频编码”章节。
-   使用ss\_mpi\_ai\_query\_file\_status/ss\_mpi\_ao\_query\_chn\_status/ss\_mpi\_ao\_query\_file\_status/ss\_mpi\_adec\_query\_chn\_status等接口查询音频相关状态，可参考文档《MPP 媒体处理软件 V6.0 开发参考》的“音频”章节。
-   使用svp\_acl\_query\_status接口查询当前设备上NPU核的状态，可参考SVP NPU的文档《应用开发指南》。

# API参考<a name="ZH-CN_TOPIC_0000001913496112"></a>

该模块为用户提供以下API：

[ss\_mpi\_devstat\_query\_device\_status](#ZH-CN_TOPIC_0000001913338104)：获取设备状态。

## ss\_mpi\_devstat\_query\_device\_status<a name="ZH-CN_TOPIC_0000001913338104"></a>

【描述】

查询设备状态。

【语法】

```
td_s32 ss_mpi_devstat_query_device_status(ot_devstat_device_status *device_status);
```

【参数】

<a name="table219mcpsimp"></a>
<table><thead align="left"><tr id="row225mcpsimp"><th class="cellrowborder" valign="top" width="20%" id="mcps1.1.4.1.1"><p id="p227mcpsimp"><a name="p227mcpsimp"></a><a name="p227mcpsimp"></a>参数名称</p>
</th>
<th class="cellrowborder" valign="top" width="64%" id="mcps1.1.4.1.2"><p id="p229mcpsimp"><a name="p229mcpsimp"></a><a name="p229mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="16%" id="mcps1.1.4.1.3"><p id="p231mcpsimp"><a name="p231mcpsimp"></a><a name="p231mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row233mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.1.4.1.1 "><p id="p235mcpsimp"><a name="p235mcpsimp"></a><a name="p235mcpsimp"></a>device_status</p>
</td>
<td class="cellrowborder" valign="top" width="64%" headers="mcps1.1.4.1.2 "><p id="p1595411214815"><a name="p1595411214815"></a><a name="p1595411214815"></a>设备状态指针。</p>
</td>
<td class="cellrowborder" valign="top" width="16%" headers="mcps1.1.4.1.3 "><p id="p241mcpsimp"><a name="p241mcpsimp"></a><a name="p241mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table250mcpsimp"></a>
<table><thead align="left"><tr id="row255mcpsimp"><th class="cellrowborder" valign="top" width="46%" id="mcps1.1.3.1.1"><p id="p257mcpsimp"><a name="p257mcpsimp"></a><a name="p257mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="54%" id="mcps1.1.3.1.2"><p id="p259mcpsimp"><a name="p259mcpsimp"></a><a name="p259mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row261mcpsimp"><td class="cellrowborder" valign="top" width="46%" headers="mcps1.1.3.1.1 "><p id="p263mcpsimp"><a name="p263mcpsimp"></a><a name="p263mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="54%" headers="mcps1.1.3.1.2 "><p id="p265mcpsimp"><a name="p265mcpsimp"></a><a name="p265mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row266mcpsimp"><td class="cellrowborder" valign="top" width="46%" headers="mcps1.1.3.1.1 "><p id="p268mcpsimp"><a name="p268mcpsimp"></a><a name="p268mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="54%" headers="mcps1.1.3.1.2 "><p id="p270mcpsimp"><a name="p270mcpsimp"></a><a name="p270mcpsimp"></a>失败，请参见<a href="#ZH-CN_TOPIC_0000001913496120">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_common\_devstat.h、ss\_mpi\_devstat.h
-   库文件：libss\_mpi\_devstat.a

【注意】

调用本接口时，需要先指定device\_status中的type字段，否则无法获取到对应设备的状态。

【举例】

```
ot_devstat_device_status ds = {0};
td_s32 ret;
ds.type = OT_DEVSTAT_DEVICE_TYPE_DDR;
ret = ss_mpi_devstat_query_device_status(&ds);
if (ret != TD_SUCCESS) {
    printf("get ddr status failed\n");
    return ret;
}
```

【相关主题】

无。

# 数据类型<a name="ZH-CN_TOPIC_0000001913336200"></a>

DEVSTAT模块相关数据类型定义如下：

-   [ot\_devstat\_ddr\_status](#ZH-CN_TOPIC_0000001913498008)：定义ddr设备状态。
-   [ot\_devstat\_fmc\_status](#ZH-CN_TOPIC_0000001945697157)：定义fmc设备状态。
-   [ot\_devstat\_device\_type](#ZH-CN_TOPIC_0000001913338108)：定义获取设备类型。
-   [ot\_devstat\_device\_status](#ZH-CN_TOPIC_0000001913498012)：定义查询设备状态。


## ot\_devstat\_ddr\_status<a name="ZH-CN_TOPIC_0000001913498008"></a>

【说明】

定义ddr设备状态。

【定义】

```
typedef struct {
    td_u32 clk; /* RO; unit: MHz */
    td_u32 bit_width; /* RO; unit: bit */
} ot_devstat_ddr_status;
```

【成员】

<a name="table301mcpsimp"></a>
<table><thead align="left"><tr id="row306mcpsimp"><th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.1"><p id="p308mcpsimp"><a name="p308mcpsimp"></a><a name="p308mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.2"><p id="p310mcpsimp"><a name="p310mcpsimp"></a><a name="p310mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row312mcpsimp"><td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.1 "><p id="p314mcpsimp"><a name="p314mcpsimp"></a><a name="p314mcpsimp"></a>clk</p>
</td>
<td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p316mcpsimp"><a name="p316mcpsimp"></a><a name="p316mcpsimp"></a>时钟，单位MHz。</p>
</td>
</tr>
<tr id="row317mcpsimp"><td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.1 "><p id="p319mcpsimp"><a name="p319mcpsimp"></a><a name="p319mcpsimp"></a>bit_width</p>
</td>
<td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p321mcpsimp"><a name="p321mcpsimp"></a><a name="p321mcpsimp"></a>位宽，单位bit。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

-   [ss\_mpi\_devstat\_query\_device\_status](#ZH-CN_TOPIC_0000001913338104)

-   [ot\_devstat\_device\_status](#ZH-CN_TOPIC_0000001913498012)

## ot\_devstat\_fmc\_status<a name="ZH-CN_TOPIC_0000001945697157"></a>

【说明】

定义fmc设备状态。

【定义】

```
typedef struct {
    td_u32 clk; /* RO; unit: MHz */
} ot_devstat_fmc_status;
```

【成员】

<a name="table301mcpsimp"></a>
<table><thead align="left"><tr id="row306mcpsimp"><th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.1"><p id="p308mcpsimp"><a name="p308mcpsimp"></a><a name="p308mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.2"><p id="p310mcpsimp"><a name="p310mcpsimp"></a><a name="p310mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row312mcpsimp"><td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.1 "><p id="p314mcpsimp"><a name="p314mcpsimp"></a><a name="p314mcpsimp"></a>clk</p>
</td>
<td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p316mcpsimp"><a name="p316mcpsimp"></a><a name="p316mcpsimp"></a>时钟，单位MHz。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

-   [ss\_mpi\_devstat\_query\_device\_status](#ZH-CN_TOPIC_0000001913338104)

-   [ot\_devstat\_device\_status](#ZH-CN_TOPIC_0000001913498012)

## ot\_devstat\_device\_type<a name="ZH-CN_TOPIC_0000001913338108"></a>

【说明】

定义获取设备类型。

【定义】

```
typedef enum {
    OT_DEVSTAT_DEVICE_TYPE_DDR,
    OT_DEVSTAT_DEVICE_TYPE_FMC,
    OT_DEVSTAT_DEVICE_TYPE_BUTT
} ot_devstat_device_type;
```

【成员】

<a name="table301mcpsimp"></a>
<table><thead align="left"><tr id="row306mcpsimp"><th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.1"><p id="p308mcpsimp"><a name="p308mcpsimp"></a><a name="p308mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.2"><p id="p310mcpsimp"><a name="p310mcpsimp"></a><a name="p310mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row312mcpsimp"><td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.1 "><p id="p12468619102813"><a name="p12468619102813"></a><a name="p12468619102813"></a>OT_DEVSTAT_DEVICE_TYPE_DDR</p>
</td>
<td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p316mcpsimp"><a name="p316mcpsimp"></a><a name="p316mcpsimp"></a>DDR设备类型。</p>
</td>
</tr>
<tr id="row317mcpsimp"><td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.1 "><p id="p153514288282"><a name="p153514288282"></a><a name="p153514288282"></a>OT_DEVSTAT_DEVICE_TYPE_FMC</p>
</td>
<td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p321mcpsimp"><a name="p321mcpsimp"></a><a name="p321mcpsimp"></a>FMC设备类型。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

-   [ss\_mpi\_devstat\_query\_device\_status](#ZH-CN_TOPIC_0000001913338104)

-   [ot\_devstat\_device\_status](#ZH-CN_TOPIC_0000001913498012)

## ot\_devstat\_device\_status<a name="ZH-CN_TOPIC_0000001913498012"></a>

【说明】

定义查询设备状态。

【定义】

```
typedef struct {
    ot_devstat_device_type type;
    union {
        ot_devstat_ddr_status ddr;
        ot_devstat_fmc_status fmc;
    };
} ot_devstat_device_status;
```

【成员】

<a name="table301mcpsimp"></a>
<table><thead align="left"><tr id="row306mcpsimp"><th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.1"><p id="p308mcpsimp"><a name="p308mcpsimp"></a><a name="p308mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.2"><p id="p310mcpsimp"><a name="p310mcpsimp"></a><a name="p310mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row312mcpsimp"><td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.1 "><p id="p12468619102813"><a name="p12468619102813"></a><a name="p12468619102813"></a>type</p>
</td>
<td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p316mcpsimp"><a name="p316mcpsimp"></a><a name="p316mcpsimp"></a>要查询的设备类型。</p>
</td>
</tr>
<tr id="row317mcpsimp"><td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.1 "><p id="p85785112318"><a name="p85785112318"></a><a name="p85785112318"></a>ddr</p>
</td>
<td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p321mcpsimp"><a name="p321mcpsimp"></a><a name="p321mcpsimp"></a>DDR设备状态。</p>
</td>
</tr>
<tr id="row2456136133219"><td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.1 "><p id="p1045615633215"><a name="p1045615633215"></a><a name="p1045615633215"></a>fmc</p>
</td>
<td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1345715616329"><a name="p1345715616329"></a><a name="p1345715616329"></a>FMC设备状态。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无。

【相关数据类型及接口】

-   [ot\_devstat\_ddr\_status](#ZH-CN_TOPIC_0000001913498008)
-   [ot\_devstat\_fmc\_status](#ZH-CN_TOPIC_0000001945697157)
-   [ot\_devstat\_device\_type](#ZH-CN_TOPIC_0000001913338108)
-   [ot\_devstat\_device\_status](#ZH-CN_TOPIC_0000001913498012)

# 注意事项<a name="ZH-CN_TOPIC_0000001945695285"></a>

芯片版本中load脚本默认不加载ot\_devstat.ko。执行load脚本后，需要手动加载ot\_devstat.ko：insmod ot\_devstat.ko。加载后方可使用DEVSTAT提供的接口。

# 错误码<a name="ZH-CN_TOPIC_0000001913496120"></a>

DEVSTAT API错误码如[表1](#_Ref248290030)所示。

**表 1**  DEVSTAT API错误码

<a name="_Ref248290030"></a>
<table><thead align="left"><tr id="row119mcpsimp"><th class="cellrowborder" valign="top" width="20%" id="mcps1.2.4.1.1"><p id="p121mcpsimp"><a name="p121mcpsimp"></a><a name="p121mcpsimp"></a>错误代码</p>
</th>
<th class="cellrowborder" valign="top" width="46%" id="mcps1.2.4.1.2"><p id="p123mcpsimp"><a name="p123mcpsimp"></a><a name="p123mcpsimp"></a>宏定义</p>
</th>
<th class="cellrowborder" valign="top" width="34%" id="mcps1.2.4.1.3"><p id="p125mcpsimp"><a name="p125mcpsimp"></a><a name="p125mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row127mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p3870821105416"><a name="p3870821105416"></a><a name="p3870821105416"></a>0xa060800a</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p131mcpsimp"><a name="p131mcpsimp"></a><a name="p131mcpsimp"></a>OT_ERR_DEVSTAT_NULL_PTR</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p133mcpsimp"><a name="p133mcpsimp"></a><a name="p133mcpsimp"></a>输入参数空指针错误</p>
</td>
</tr>
<tr id="row134mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p136mcpsimp"><a name="p136mcpsimp"></a><a name="p136mcpsimp"></a>0xa0608018</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p138mcpsimp"><a name="p138mcpsimp"></a><a name="p138mcpsimp"></a>OT_ERR_DEVSTAT_NOT_READY</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p140mcpsimp"><a name="p140mcpsimp"></a><a name="p140mcpsimp"></a>系统未准备就绪</p>
</td>
</tr>
<tr id="row141mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p143mcpsimp"><a name="p143mcpsimp"></a><a name="p143mcpsimp"></a>0xa0608008</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p145mcpsimp"><a name="p145mcpsimp"></a><a name="p145mcpsimp"></a>OT_ERR_DEVSTAT_EXIST</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p147mcpsimp"><a name="p147mcpsimp"></a><a name="p147mcpsimp"></a>对象已存在</p>
</td>
</tr>
<tr id="row148mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p150mcpsimp"><a name="p150mcpsimp"></a><a name="p150mcpsimp"></a>0xa0608009</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p152mcpsimp"><a name="p152mcpsimp"></a><a name="p152mcpsimp"></a>OT_ERR_DEVSTAT_UNEXIST</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p154mcpsimp"><a name="p154mcpsimp"></a><a name="p154mcpsimp"></a>对象不存在</p>
</td>
</tr>
<tr id="row0553937175519"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p19220120135612"><a name="p19220120135612"></a><a name="p19220120135612"></a>0xa060800c</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p955419377554"><a name="p955419377554"></a><a name="p955419377554"></a>OT_ERR_DEVSTAT_NOT_SUPPORT</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p0554937195516"><a name="p0554937195516"></a><a name="p0554937195516"></a>操作不支持</p>
</td>
</tr>
<tr id="row155mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p7219110125612"><a name="p7219110125612"></a><a name="p7219110125612"></a>0xa060800d</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p159mcpsimp"><a name="p159mcpsimp"></a><a name="p159mcpsimp"></a>OT_ERR_DEVSTAT_NOT_PERM</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p161mcpsimp"><a name="p161mcpsimp"></a><a name="p161mcpsimp"></a>权限不足导致操作不允许</p>
</td>
</tr>
<tr id="row162mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p121915085611"><a name="p121915085611"></a><a name="p121915085611"></a>0xa0608014</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p166mcpsimp"><a name="p166mcpsimp"></a><a name="p166mcpsimp"></a>OT_ERR_DEVSTAT_NOMEM</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p168mcpsimp"><a name="p168mcpsimp"></a><a name="p168mcpsimp"></a>分配内存失败</p>
</td>
</tr>
<tr id="row169mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p1721913015612"><a name="p1721913015612"></a><a name="p1721913015612"></a>0xa0608015</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p173mcpsimp"><a name="p173mcpsimp"></a><a name="p173mcpsimp"></a>OT_ERR_DEVSTAT_NOBUF</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p91241937135711"><a name="p91241937135711"></a><a name="p91241937135711"></a>分配BUF失败</p>
</td>
</tr>
<tr id="row176mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p15218200566"><a name="p15218200566"></a><a name="p15218200566"></a>0xa0608007</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p180mcpsimp"><a name="p180mcpsimp"></a><a name="p180mcpsimp"></a>OT_ERR_DEVSTAT_ILLEGAL_PARAM</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p182mcpsimp"><a name="p182mcpsimp"></a><a name="p182mcpsimp"></a>非法参数</p>
</td>
</tr>
<tr id="row183mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p02189013566"><a name="p02189013566"></a><a name="p02189013566"></a>0xa0608022</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p187mcpsimp"><a name="p187mcpsimp"></a><a name="p187mcpsimp"></a>OT_ERR_DEVSTAT_BUSY</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p189mcpsimp"><a name="p189mcpsimp"></a><a name="p189mcpsimp"></a>系统忙</p>
</td>
</tr>
<tr id="row190mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.4.1.1 "><p id="p16217709569"><a name="p16217709569"></a><a name="p16217709569"></a>0xa0608016</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.2.4.1.2 "><p id="p194mcpsimp"><a name="p194mcpsimp"></a><a name="p194mcpsimp"></a>OT_ERR_DEVSTAT_BUF_EMPTY</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.3 "><p id="p196mcpsimp"><a name="p196mcpsimp"></a><a name="p196mcpsimp"></a>缓冲区中无数据</p>
</td>
</tr>
</tbody>
</table>

