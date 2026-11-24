---
docs-build.title: 哭声检测 API参考
---

# 前言<a name="ZH-CN_TOPIC_0000001847217057"></a>

**概述<a name="section4537382116410"></a>**

本文档为使用媒体处理芯片的哭声检测进行智能分析方案开发的程序员而写，目的是供您在开发过程中查阅哭声检测支持的各种参考信息，包括API、错误码等。

**产品版本<a name="section4378592816410"></a>**

与本文档相对应的产品版本如下。

<a name="table152142335911"></a>
<table><thead align="left"><tr id="row7576162395917"><th class="cellrowborder" valign="top" width="31.759999999999998%" id="mcps1.1.3.1.1"><p id="p757682325918"><a name="p757682325918"></a><a name="p757682325918"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68.24%" id="mcps1.1.3.1.2"><p id="p10576172375912"><a name="p10576172375912"></a><a name="p10576172375912"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row31981050154514"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row1576192335913"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p1857619232599"><a name="p1857619232599"></a><a name="p1857619232599"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p45761523195911"><a name="p45761523195911"></a><a name="p45761523195911"></a>V610</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section164mcpsimp"></a>**

本文档主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师

**符号约定<a name="section133020216410"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table2622507016410"></a>
<table><thead align="left"><tr id="row1530720816410"><th class="cellrowborder" valign="top" width="20.580000000000002%" id="mcps1.1.3.1.1"><p id="p6450074116410"><a name="p6450074116410"></a><a name="p6450074116410"></a><strong id="b2136615816410"><a name="b2136615816410"></a><a name="b2136615816410"></a>符号</strong></p>
</th>
<th class="cellrowborder" valign="top" width="79.42%" id="mcps1.1.3.1.2"><p id="p5435366816410"><a name="p5435366816410"></a><a name="p5435366816410"></a><strong id="b5941558116410"><a name="b5941558116410"></a><a name="b5941558116410"></a>说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1372280416410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p3734547016410"><a name="p3734547016410"></a><a name="p3734547016410"></a><a name="image2670064316410"></a><a name="image2670064316410"></a><span><img class="" id="image2670064316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001847217077.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p1757432116410"><a name="p1757432116410"></a><a name="p1757432116410"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row466863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1432579516410"><a name="p1432579516410"></a><a name="p1432579516410"></a><a name="image4895582316410"></a><a name="image4895582316410"></a><span><img class="" id="image4895582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001800338242.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p959197916410"><a name="p959197916410"></a><a name="p959197916410"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row123863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1232579516410"><a name="p1232579516410"></a><a name="p1232579516410"></a><a name="image1235582316410"></a><a name="image1235582316410"></a><span><img class="" id="image1235582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001847137149.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p123197916410"><a name="p123197916410"></a><a name="p123197916410"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row5786682116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p2204984716410"><a name="p2204984716410"></a><a name="p2204984716410"></a><a name="image4504446716410"></a><a name="image4504446716410"></a><span><img class="" id="image4504446716410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001847137137.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4388861916410"><a name="p4388861916410"></a><a name="p4388861916410"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p1238861916410"><a name="p1238861916410"></a><a name="p1238861916410"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row2856923116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p5555360116410"><a name="p5555360116410"></a><a name="p5555360116410"></a><a name="image799324016410"></a><a name="image799324016410"></a><span><img class="" id="image799324016410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001800497986.png"></span></p>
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
<td class="cellrowborder" valign="top" width="26.119999999999997%" headers="mcps1.1.4.1.2 "><p id="p648803616410"><a name="p648803616410"></a><a name="p648803616410"></a><span id="ph12765229315"><a name="ph12765229315"></a><a name="ph12765229315"></a>2026-06-30</span></p>
</td>
<td class="cellrowborder" valign="top" width="53.16%" headers="mcps1.1.4.1.3 "><p id="p1946537916410"><a name="p1946537916410"></a><a name="p1946537916410"></a>第1次临时版本发布</p>
</td>
</tr>
</tbody>
</table>

# 概述<a name="ZH-CN_TOPIC_0000001800497978"></a>

哭声检测提供了婴幼儿哭声检测（Baby Crying Detection，简称：BCD）功能。

# 重要概念<a name="ZH-CN_TOPIC_0000001800497974"></a>

-   哭声检测功能

    婴幼儿哭声检测功能基于独立封装的哭声检测库，可对婴幼儿哭声进行识别检测，并提供回调函数接口。

-   适用场景

    哭声检测功能仅适用于家居场景。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>仅Hi3516CV610支持哭声检测功能。

# API参考<a name="ZH-CN_TOPIC_0000001800338222"></a>

哭声检测相关API如下：

-   [ss\_baby\_crying\_detection\_init](#ZH-CN_TOPIC_0000001800338230)：初始化哭声检测模块。
-   [ss\_baby\_crying\_detection\_process](#ZH-CN_TOPIC_0000001847217061)：哭声检测处理。
-   [ss\_baby\_crying\_detection\_deinit](#ZH-CN_TOPIC_0000001847217065)：去初始化哭声检测模块。


## ss\_baby\_crying\_detection\_init<a name="ZH-CN_TOPIC_0000001800338230"></a>

【描述】

初始化哭声检测模块。

【语法】

```
td_s32 ss_baby_crying_detection_init(ot_bcd_handle *bcd, td_s32 sample_rate, const ot_bcd_config *bcd_config);
```

【参数】

<a name="table132mcpsimp"></a>
<table><thead align="left"><tr id="row138mcpsimp"><th class="cellrowborder" valign="top" width="18%" id="mcps1.1.4.1.1"><p id="p140mcpsimp"><a name="p140mcpsimp"></a><a name="p140mcpsimp"></a>参数名称</p>
</th>
<th class="cellrowborder" valign="top" width="65%" id="mcps1.1.4.1.2"><p id="p142mcpsimp"><a name="p142mcpsimp"></a><a name="p142mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="17%" id="mcps1.1.4.1.3"><p id="p144mcpsimp"><a name="p144mcpsimp"></a><a name="p144mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row146mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.4.1.1 "><p xml:lang="it-IT" id="p148mcpsimp"><a name="p148mcpsimp"></a><a name="p148mcpsimp"></a>bcd</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.4.1.2 "><p id="p150mcpsimp"><a name="p150mcpsimp"></a><a name="p150mcpsimp"></a>哭声检测句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.4.1.3 "><p id="p152mcpsimp"><a name="p152mcpsimp"></a><a name="p152mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row153mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.4.1.1 "><p xml:lang="it-IT" id="p155mcpsimp"><a name="p155mcpsimp"></a><a name="p155mcpsimp"></a>sample_rate</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.4.1.2 "><p id="p157mcpsimp"><a name="p157mcpsimp"></a><a name="p157mcpsimp"></a>待处理音频数据的采样率，仅支持16kHz。</p>
</td>
<td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.4.1.3 "><p id="p159mcpsimp"><a name="p159mcpsimp"></a><a name="p159mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row160mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.4.1.1 "><p xml:lang="it-IT" id="p162mcpsimp"><a name="p162mcpsimp"></a><a name="p162mcpsimp"></a>bcd_config</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.4.1.2 "><p id="p164mcpsimp"><a name="p164mcpsimp"></a><a name="p164mcpsimp"></a>哭声检测属性结构体的指针。</p>
</td>
<td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.4.1.3 "><p id="p166mcpsimp"><a name="p166mcpsimp"></a><a name="p166mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table168mcpsimp"></a>
<table><thead align="left"><tr id="row173mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p175mcpsimp"><a name="p175mcpsimp"></a><a name="p175mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p177mcpsimp"><a name="p177mcpsimp"></a><a name="p177mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row179mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p181mcpsimp"><a name="p181mcpsimp"></a><a name="p181mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p183mcpsimp"><a name="p183mcpsimp"></a><a name="p183mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row184mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p186mcpsimp"><a name="p186mcpsimp"></a><a name="p186mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p188mcpsimp"><a name="p188mcpsimp"></a><a name="p188mcpsimp"></a>失败，其值为<a href="#ZH-CN_TOPIC_0000001847137133">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ss\_audio\_bcd.h
-   库文件：libss\_bcd.a

【注意】

用户通过传入哭声检测属性结构体，初始化一个哭声检测模块，并返回哭声检测句柄，可以最后通过哭声检测句柄来注销该哭声检测模块。

【举例】

下面代码举例哭声检测模块的初始化：

```
td_s32 ret;
ot_bcd_config bcd_cfg;
ot_bcd_handle bcd = TD_NULL;
td_s32 sample_rate = 16000;

bcd_cfg.usr_mode = TD_TRUE;
bcd_cfg.bypass = TD_FALSE;
bcd_cfg.alarm_sensitivity = 80;
bcd_cfg.alarm_period = 3000;
bcd_cfg.alarm_count_threshold = 1;
bcd_cfg.alarm_interval = 0;
bcd_cfg.callback = (fn_bcd_callback)cry_callback;
ret = ss_baby_crying_detection_init(&bcd, sample_rate, &bcd_cfg);
if (ret != TD_SUCCESS) {
    return ret;
}
return TD_SUCCESS;
```

【相关主题】

无。

## ss\_baby\_crying\_detection\_process<a name="ZH-CN_TOPIC_0000001847217061"></a>

【描述】

哭声检测处理。

【语法】

```
td_s32 ss_baby_crying_detection_process(ot_bcd_handle bcd, ot_bcd_process_data *input_data, ot_bcd_process_data *output_data);
```

【参数】

<a name="table227mcpsimp"></a>
<table><thead align="left"><tr id="row233mcpsimp"><th class="cellrowborder" valign="top" width="17.82%" id="mcps1.1.4.1.1"><p id="p235mcpsimp"><a name="p235mcpsimp"></a><a name="p235mcpsimp"></a>参数名称</p>
</th>
<th class="cellrowborder" valign="top" width="60.480000000000004%" id="mcps1.1.4.1.2"><p id="p237mcpsimp"><a name="p237mcpsimp"></a><a name="p237mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="21.7%" id="mcps1.1.4.1.3"><p id="p239mcpsimp"><a name="p239mcpsimp"></a><a name="p239mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row241mcpsimp"><td class="cellrowborder" valign="top" width="17.82%" headers="mcps1.1.4.1.1 "><p xml:lang="it-IT" id="p243mcpsimp"><a name="p243mcpsimp"></a><a name="p243mcpsimp"></a>bcd</p>
</td>
<td class="cellrowborder" valign="top" width="60.480000000000004%" headers="mcps1.1.4.1.2 "><p id="p245mcpsimp"><a name="p245mcpsimp"></a><a name="p245mcpsimp"></a>哭声检测句柄（初始化哭声检测模块时获得的句柄）。</p>
</td>
<td class="cellrowborder" valign="top" width="21.7%" headers="mcps1.1.4.1.3 "><p id="p247mcpsimp"><a name="p247mcpsimp"></a><a name="p247mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row248mcpsimp"><td class="cellrowborder" valign="top" width="17.82%" headers="mcps1.1.4.1.1 "><p xml:lang="it-IT" id="p250mcpsimp"><a name="p250mcpsimp"></a><a name="p250mcpsimp"></a>input_data</p>
</td>
<td class="cellrowborder" valign="top" width="60.480000000000004%" headers="mcps1.1.4.1.2 "><p id="p252mcpsimp"><a name="p252mcpsimp"></a><a name="p252mcpsimp"></a>输入数据的指针。</p>
</td>
<td class="cellrowborder" valign="top" width="21.7%" headers="mcps1.1.4.1.3 "><p id="p254mcpsimp"><a name="p254mcpsimp"></a><a name="p254mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row255mcpsimp"><td class="cellrowborder" valign="top" width="17.82%" headers="mcps1.1.4.1.1 "><p xml:lang="it-IT" id="p257mcpsimp"><a name="p257mcpsimp"></a><a name="p257mcpsimp"></a>output_data</p>
</td>
<td class="cellrowborder" valign="top" width="60.480000000000004%" headers="mcps1.1.4.1.2 "><p id="p259mcpsimp"><a name="p259mcpsimp"></a><a name="p259mcpsimp"></a>输出数据的指针。</p>
</td>
<td class="cellrowborder" valign="top" width="21.7%" headers="mcps1.1.4.1.3 "><p id="p261mcpsimp"><a name="p261mcpsimp"></a><a name="p261mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table263mcpsimp"></a>
<table><thead align="left"><tr id="row268mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p270mcpsimp"><a name="p270mcpsimp"></a><a name="p270mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p272mcpsimp"><a name="p272mcpsimp"></a><a name="p272mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row274mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p276mcpsimp"><a name="p276mcpsimp"></a><a name="p276mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p278mcpsimp"><a name="p278mcpsimp"></a><a name="p278mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row279mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p281mcpsimp"><a name="p281mcpsimp"></a><a name="p281mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p283mcpsimp"><a name="p283mcpsimp"></a><a name="p283mcpsimp"></a>失败，其值为<a href="#ZH-CN_TOPIC_0000001847137133">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ss\_audio\_bcd.h
-   库文件：libss\_bcd.a

【注意】

-   哭声检测仅支持对单声道16bit位宽的音频数据进行处理，并输出单声道16bit位宽的音频数据。
-   哭声检测仅支持采样率为16kHz的音频数据，不支持低采样率的数据上采样到16kHz。
-   单次传入的输入数据长度必须为10ms，当采样率为16kHz、位宽为16bit时则该数据长度为320字节。
-   哭声检测的处理流程如[图1](#fig170424914313)所示。

    **图 1**  哭声检测的处理流程<a name="fig170424914313"></a>  
    ![](figures/哭声检测的处理流程.png "哭声检测的处理流程")

【举例】

无。

【相关主题】

无。

## ss\_baby\_crying\_detection\_deinit<a name="ZH-CN_TOPIC_0000001847217065"></a>

【描述】

去初始化哭声检测模块。

【语法】

```
td_s32 ss_baby_crying_detection_deinit(ot_bcd_handle bcd);
```

【参数】

<a name="table304mcpsimp"></a>
<table><thead align="left"><tr id="row310mcpsimp"><th class="cellrowborder" valign="top" width="18%" id="mcps1.1.4.1.1"><p id="p312mcpsimp"><a name="p312mcpsimp"></a><a name="p312mcpsimp"></a>参数名称</p>
</th>
<th class="cellrowborder" valign="top" width="59.45%" id="mcps1.1.4.1.2"><p id="p314mcpsimp"><a name="p314mcpsimp"></a><a name="p314mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22.55%" id="mcps1.1.4.1.3"><p id="p316mcpsimp"><a name="p316mcpsimp"></a><a name="p316mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row318mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.4.1.1 "><p xml:lang="it-IT" id="p320mcpsimp"><a name="p320mcpsimp"></a><a name="p320mcpsimp"></a>bcd</p>
</td>
<td class="cellrowborder" valign="top" width="59.45%" headers="mcps1.1.4.1.2 "><p id="p322mcpsimp"><a name="p322mcpsimp"></a><a name="p322mcpsimp"></a>哭声检测句柄（初始化哭声检测模块时获得的句柄）。</p>
</td>
<td class="cellrowborder" valign="top" width="22.55%" headers="mcps1.1.4.1.3 "><p id="p324mcpsimp"><a name="p324mcpsimp"></a><a name="p324mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table326mcpsimp"></a>
<table><thead align="left"><tr id="row331mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p333mcpsimp"><a name="p333mcpsimp"></a><a name="p333mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p335mcpsimp"><a name="p335mcpsimp"></a><a name="p335mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row337mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p339mcpsimp"><a name="p339mcpsimp"></a><a name="p339mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p341mcpsimp"><a name="p341mcpsimp"></a><a name="p341mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row342mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p344mcpsimp"><a name="p344mcpsimp"></a><a name="p344mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p346mcpsimp"><a name="p346mcpsimp"></a><a name="p346mcpsimp"></a>失败，其值为<a href="#ZH-CN_TOPIC_0000001847137133">错误码</a>。</p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ss\_audio\_bcd.h
-   库文件：libss\_bcd.a

【注意】

对于同一个哭声检测句柄，不能重复调用去初始化接口，否则会出现异常。

【举例】

无。

【相关主题】

无。

# 数据类型<a name="ZH-CN_TOPIC_0000001800338226"></a>

哭声检测相关数据类型、数据结构定义如下：

-   [ot\_bcd\_mode](#ZH-CN_TOPIC_0000002141827377)：定义哭声检测模式。
-   [ot\_bcd\_config](#ZH-CN_TOPIC_0000001847137129)：定义哭声检测属性结构体。
-   [ot\_bcd\_process\_data](#ZH-CN_TOPIC_0000001800497982)：定义哭声检测处理数据结构体。


## ot\_bcd\_mode<a name="ZH-CN_TOPIC_0000002141827377"></a>

【说明】

定义哭声检测模式。

【定义】

```
typedef enum {
    OT_BCD_MODE_NORMAL = 0,
    OT_BCD_MODE_FAST,
    OT_BCD_MODE_BUTT,
} ot_bcd_mode;
```

【成员】

<a name="table6466mcpsimp"></a>
<table><thead align="left"><tr id="row6471mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p6473mcpsimp"><a name="p6473mcpsimp"></a><a name="p6473mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p6475mcpsimp"><a name="p6475mcpsimp"></a><a name="p6475mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6477mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p6479mcpsimp"><a name="p6479mcpsimp"></a><a name="p6479mcpsimp"></a>OT_BCD_MODE_NORMAL</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p6481mcpsimp"><a name="p6481mcpsimp"></a><a name="p6481mcpsimp"></a>Normal模式。</p>
</td>
</tr>
<tr id="row6482mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p6484mcpsimp"><a name="p6484mcpsimp"></a><a name="p6484mcpsimp"></a>OT_BCD_MODE_FAST</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p6486mcpsimp"><a name="p6486mcpsimp"></a><a name="p6486mcpsimp"></a>Fast模式。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无

【相关数据类型及接口】

-   [ot\_bcd\_config](#ZH-CN_TOPIC_0000001847137129)
-   [ss\_baby\_crying\_detection\_init](#ZH-CN_TOPIC_0000001800338230)

## ot\_bcd\_config<a name="ZH-CN_TOPIC_0000001847137129"></a>

【说明】

定义哭声检测属性结构体。

**【**定义**】**

```
typedef struct {
    td_bool usr_mode;
    td_bool bypass;
    td_u32 alarm_sensitivity;
    td_u32 alarm_period;
    td_u32 alarm_count_threshold;
    td_u32 alarm_interval;
    fn_bcd_callback callback;
    ot_bcd_mode detect_mode;
} ot_bcd_config;
```

【成员】

<a name="table384mcpsimp"></a>
<table><thead align="left"><tr id="row389mcpsimp"><th class="cellrowborder" valign="top" width="34.04%" id="mcps1.1.3.1.1"><p id="p391mcpsimp"><a name="p391mcpsimp"></a><a name="p391mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="65.96%" id="mcps1.1.3.1.2"><p id="p393mcpsimp"><a name="p393mcpsimp"></a><a name="p393mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row395mcpsimp"><td class="cellrowborder" valign="top" width="34.04%" headers="mcps1.1.3.1.1 "><p xml:lang="fr-FR" id="p397mcpsimp"><a name="p397mcpsimp"></a><a name="p397mcpsimp"></a>usr_mode</p>
</td>
<td class="cellrowborder" valign="top" width="65.96%" headers="mcps1.1.3.1.2 "><p id="p399mcpsimp"><a name="p399mcpsimp"></a><a name="p399mcpsimp"></a>是否采用用户模式：</p>
<p id="p400mcpsimp"><a name="p400mcpsimp"></a><a name="p400mcpsimp"></a>0：自动模式</p>
<p id="p401mcpsimp"><a name="p401mcpsimp"></a><a name="p401mcpsimp"></a>1：用户模式</p>
<p id="p402mcpsimp"><a name="p402mcpsimp"></a><a name="p402mcpsimp"></a>默认值：0。</p>
</td>
</tr>
<tr id="row403mcpsimp"><td class="cellrowborder" valign="top" width="34.04%" headers="mcps1.1.3.1.1 "><p xml:lang="fr-FR" id="p405mcpsimp"><a name="p405mcpsimp"></a><a name="p405mcpsimp"></a>bypass</p>
</td>
<td class="cellrowborder" valign="top" width="65.96%" headers="mcps1.1.3.1.2 "><p id="p407mcpsimp"><a name="p407mcpsimp"></a><a name="p407mcpsimp"></a>是否开启旁路功能。</p>
<p id="p408mcpsimp"><a name="p408mcpsimp"></a><a name="p408mcpsimp"></a>0：不开启旁路功能，即使能哭声检测</p>
<p id="p409mcpsimp"><a name="p409mcpsimp"></a><a name="p409mcpsimp"></a>1：开启旁路功能，即不使能哭声检测</p>
<p id="p410mcpsimp"><a name="p410mcpsimp"></a><a name="p410mcpsimp"></a>默认值：0。</p>
</td>
</tr>
<tr id="row411mcpsimp"><td class="cellrowborder" valign="top" width="34.04%" headers="mcps1.1.3.1.1 "><p xml:lang="fr-FR" id="p413mcpsimp"><a name="p413mcpsimp"></a><a name="p413mcpsimp"></a>alarm_sensitivity</p>
</td>
<td class="cellrowborder" valign="top" width="65.96%" headers="mcps1.1.3.1.2 "><p id="p415mcpsimp"><a name="p415mcpsimp"></a><a name="p415mcpsimp"></a>告警阈值，即哭声检测的灵敏度。该值越小，误报率越高，漏检率越低。取值范围为[0,100]。</p>
<p id="p416mcpsimp"><a name="p416mcpsimp"></a><a name="p416mcpsimp"></a>默认值：80。</p>
</td>
</tr>
<tr id="row417mcpsimp"><td class="cellrowborder" valign="top" width="34.04%" headers="mcps1.1.3.1.1 "><p xml:lang="fr-FR" id="p419mcpsimp"><a name="p419mcpsimp"></a><a name="p419mcpsimp"></a>alarm_period</p>
</td>
<td class="cellrowborder" valign="top" width="65.96%" headers="mcps1.1.3.1.2 "><p id="p421mcpsimp"><a name="p421mcpsimp"></a><a name="p421mcpsimp"></a>告警时限，以ms为单位。取值范围为大于或等于1000。</p>
<p id="p422mcpsimp"><a name="p422mcpsimp"></a><a name="p422mcpsimp"></a>默认值：3000。</p>
</td>
</tr>
<tr id="row423mcpsimp"><td class="cellrowborder" valign="top" width="34.04%" headers="mcps1.1.3.1.1 "><p xml:lang="fr-FR" id="p425mcpsimp"><a name="p425mcpsimp"></a><a name="p425mcpsimp"></a>alarm_count_threshold</p>
</td>
<td class="cellrowborder" valign="top" width="65.96%" headers="mcps1.1.3.1.2 "><p id="p427mcpsimp"><a name="p427mcpsimp"></a><a name="p427mcpsimp"></a>告警次数阈值，在告警时限内若告警次数大于该值则判定为检测到哭声。取值范围为大于或等于1。</p>
<p id="p428mcpsimp"><a name="p428mcpsimp"></a><a name="p428mcpsimp"></a>默认值：1。</p>
</td>
</tr>
<tr id="row429mcpsimp"><td class="cellrowborder" valign="top" width="34.04%" headers="mcps1.1.3.1.1 "><p xml:lang="fr-FR" id="p431mcpsimp"><a name="p431mcpsimp"></a><a name="p431mcpsimp"></a>alarm_interval</p>
</td>
<td class="cellrowborder" valign="top" width="65.96%" headers="mcps1.1.3.1.2 "><p id="p433mcpsimp"><a name="p433mcpsimp"></a><a name="p433mcpsimp"></a>告警间隔，即两次告警之间的最小时间间隔。取值范围为大于或等于0。</p>
<p id="p434mcpsimp"><a name="p434mcpsimp"></a><a name="p434mcpsimp"></a>默认值：0。</p>
</td>
</tr>
<tr id="row1219245054215"><td class="cellrowborder" valign="top" width="34.04%" headers="mcps1.1.3.1.1 "><p id="p31921750194213"><a name="p31921750194213"></a><a name="p31921750194213"></a>detect_mode</p>
</td>
<td class="cellrowborder" valign="top" width="65.96%" headers="mcps1.1.3.1.2 "><p id="p19411344318"><a name="p19411344318"></a><a name="p19411344318"></a>检测模式：</p>
<p id="p179413139438"><a name="p179413139438"></a><a name="p179413139438"></a>0：Normal模式</p>
<p id="p10941213154313"><a name="p10941213154313"></a><a name="p10941213154313"></a>1：Fast模式</p>
<p id="p5951313134315"><a name="p5951313134315"></a><a name="p5951313134315"></a>默认值：0。</p>
</td>
</tr>
<tr id="row435mcpsimp"><td class="cellrowborder" valign="top" width="34.04%" headers="mcps1.1.3.1.1 "><p xml:lang="fr-FR" id="p437mcpsimp"><a name="p437mcpsimp"></a><a name="p437mcpsimp"></a>callback</p>
</td>
<td class="cellrowborder" valign="top" width="65.96%" headers="mcps1.1.3.1.2 "><p id="p439mcpsimp"><a name="p439mcpsimp"></a><a name="p439mcpsimp"></a>检测到哭声时执行的回调函数。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

-   当用户模式开启时，其余参数（回调函数除外）的配置才生效，否则按照默认值来配置。
-   在初始化哭声检测模块时，当开启用户模式后才会对其余参数（回调函数除外）做正确性检查，只有所有参数正确才能配置成功。
-   回调函数仅在开启旁路功能的时候可设置为NULL，其余情况下须保证其地址有效，否则会导致异常。
-   Fast模式相比Normal模式检测时延更小，但是虚警率相比偏大，可以适量提高告警阈值。

【相关数据类型及接口】

[ss\_baby\_crying\_detection\_init](#ZH-CN_TOPIC_0000001800338230)

## ot\_bcd\_process\_data<a name="ZH-CN_TOPIC_0000001800497982"></a>

【说明】

定义哭声检测处理数据结构体。

【定义】

```
typedef struct {
    td_s16 *data;
    td_s32 data_size;
} ot_bcd_process_data;
```

【成员】

<a name="table458mcpsimp"></a>
<table><thead align="left"><tr id="row463mcpsimp"><th class="cellrowborder" valign="top" width="43%" id="mcps1.1.3.1.1"><p id="p465mcpsimp"><a name="p465mcpsimp"></a><a name="p465mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="56.99999999999999%" id="mcps1.1.3.1.2"><p id="p467mcpsimp"><a name="p467mcpsimp"></a><a name="p467mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row469mcpsimp"><td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.3.1.1 "><p xml:lang="fr-FR" id="p471mcpsimp"><a name="p471mcpsimp"></a><a name="p471mcpsimp"></a>data</p>
</td>
<td class="cellrowborder" valign="top" width="56.99999999999999%" headers="mcps1.1.3.1.2 "><p id="p473mcpsimp"><a name="p473mcpsimp"></a><a name="p473mcpsimp"></a>数据缓冲区的指针。</p>
</td>
</tr>
<tr id="row474mcpsimp"><td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.3.1.1 "><p xml:lang="fr-FR" id="p476mcpsimp"><a name="p476mcpsimp"></a><a name="p476mcpsimp"></a>data_size</p>
</td>
<td class="cellrowborder" valign="top" width="56.99999999999999%" headers="mcps1.1.3.1.2 "><p id="p478mcpsimp"><a name="p478mcpsimp"></a><a name="p478mcpsimp"></a>数据大小，以byte为单位。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

在进行哭声检测时，须保证data的地址有效，且对应数据缓存区的有效长度不小于data\_size，否则会导致处理异常。

【相关数据类型及接口】

[ss\_baby\_crying\_detection\_process](#ZH-CN_TOPIC_0000001847217061)

# 错误码<a name="ZH-CN_TOPIC_0000001847137133"></a>

哭声检测API错误码如[表 1](#_Ref268526500)所示。

**表 1**  哭声检测API错误码

<a name="_Ref268526500"></a>
<table><thead align="left"><tr id="row496mcpsimp"><th class="cellrowborder" valign="top" width="20.792079207920793%" id="mcps1.2.4.1.1"><p id="p498mcpsimp"><a name="p498mcpsimp"></a><a name="p498mcpsimp"></a>错误代码</p>
</th>
<th class="cellrowborder" valign="top" width="45.54455445544555%" id="mcps1.2.4.1.2"><p id="p500mcpsimp"><a name="p500mcpsimp"></a><a name="p500mcpsimp"></a>宏定义</p>
</th>
<th class="cellrowborder" valign="top" width="33.663366336633665%" id="mcps1.2.4.1.3"><p id="p502mcpsimp"><a name="p502mcpsimp"></a><a name="p502mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row504mcpsimp"><td class="cellrowborder" valign="top" width="20.792079207920793%" headers="mcps1.2.4.1.1 "><p id="p506mcpsimp"><a name="p506mcpsimp"></a><a name="p506mcpsimp"></a>0xA0148100</p>
</td>
<td class="cellrowborder" valign="top" width="45.54455445544555%" headers="mcps1.2.4.1.2 "><p id="p508mcpsimp"><a name="p508mcpsimp"></a><a name="p508mcpsimp"></a>OT_ERR_BCD_INVALID_HANDLE</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.4.1.3 "><p id="p510mcpsimp"><a name="p510mcpsimp"></a><a name="p510mcpsimp"></a>句柄无效。</p>
</td>
</tr>
<tr id="row511mcpsimp"><td class="cellrowborder" valign="top" width="20.792079207920793%" headers="mcps1.2.4.1.1 "><p id="p513mcpsimp"><a name="p513mcpsimp"></a><a name="p513mcpsimp"></a>0xA0148101</p>
</td>
<td class="cellrowborder" valign="top" width="45.54455445544555%" headers="mcps1.2.4.1.2 "><p id="p515mcpsimp"><a name="p515mcpsimp"></a><a name="p515mcpsimp"></a>OT_ERR_BCD_MEMORY_ERROR</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.4.1.3 "><p id="p517mcpsimp"><a name="p517mcpsimp"></a><a name="p517mcpsimp"></a>系统内存不足。</p>
</td>
</tr>
<tr id="row518mcpsimp"><td class="cellrowborder" valign="top" width="20.792079207920793%" headers="mcps1.2.4.1.1 "><p id="p520mcpsimp"><a name="p520mcpsimp"></a><a name="p520mcpsimp"></a>0xA0148102</p>
</td>
<td class="cellrowborder" valign="top" width="45.54455445544555%" headers="mcps1.2.4.1.2 "><p id="p522mcpsimp"><a name="p522mcpsimp"></a><a name="p522mcpsimp"></a>OT_ERR_BCD_ILLEGAL_PARAM</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.4.1.3 "><p id="p524mcpsimp"><a name="p524mcpsimp"></a><a name="p524mcpsimp"></a>输入参数非法。</p>
</td>
</tr>
<tr id="row525mcpsimp"><td class="cellrowborder" valign="top" width="20.792079207920793%" headers="mcps1.2.4.1.1 "><p id="p527mcpsimp"><a name="p527mcpsimp"></a><a name="p527mcpsimp"></a>0xA0148103</p>
</td>
<td class="cellrowborder" valign="top" width="45.54455445544555%" headers="mcps1.2.4.1.2 "><p id="p529mcpsimp"><a name="p529mcpsimp"></a><a name="p529mcpsimp"></a>OT_ERR_BCD_NULL_PTR</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.4.1.3 "><p id="p531mcpsimp"><a name="p531mcpsimp"></a><a name="p531mcpsimp"></a>输入参数空指针错误。</p>
</td>
</tr>
<tr id="row532mcpsimp"><td class="cellrowborder" valign="top" width="20.792079207920793%" headers="mcps1.2.4.1.1 "><p id="p534mcpsimp"><a name="p534mcpsimp"></a><a name="p534mcpsimp"></a>0xA0148104</p>
</td>
<td class="cellrowborder" valign="top" width="45.54455445544555%" headers="mcps1.2.4.1.2 "><p id="p536mcpsimp"><a name="p536mcpsimp"></a><a name="p536mcpsimp"></a>OT_ERR_BCD_NOT_PERM</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.4.1.3 "><p id="p538mcpsimp"><a name="p538mcpsimp"></a><a name="p538mcpsimp"></a>操作不允许。</p>
</td>
</tr>
<tr id="row765265312457"><td class="cellrowborder" valign="top" width="20.792079207920793%" headers="mcps1.2.4.1.1 "><p id="p71501027465"><a name="p71501027465"></a><a name="p71501027465"></a>0xA0148105</p>
</td>
<td class="cellrowborder" valign="top" width="45.54455445544555%" headers="mcps1.2.4.1.2 "><p id="p10150172164612"><a name="p10150172164612"></a><a name="p10150172164612"></a>OT_ERR_BCD_PROCESS_ERROR</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.4.1.3 "><p id="p51513244612"><a name="p51513244612"></a><a name="p51513244612"></a>检测处理出错。</p>
</td>
</tr>
</tbody>
</table>

