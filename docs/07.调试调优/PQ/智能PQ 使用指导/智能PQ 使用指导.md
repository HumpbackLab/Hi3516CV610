# 前言<a name="ZH-CN_TOPIC_0000001899341669"></a>

**概述<a name="section4537382116410"></a>**

智能PQ\(Picture Quality\)使用指导为使用海思媒体处理芯片和软件开发包\(SDK\)快速开发智能编码和智能AE效果提供指导。

**产品版本<a name="section1174611588278"></a>**

与本文档相对应的产品版本如下。

<a name="table1274715812717"></a>
<table><thead align="left"><tr id="row16800155812718"><th class="cellrowborder" valign="top" width="31.759999999999998%" id="mcps1.1.3.1.1"><p id="p58011558172719"><a name="p58011558172719"></a><a name="p58011558172719"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68.24%" id="mcps1.1.3.1.2"><p id="p2080145818271"><a name="p2080145818271"></a><a name="p2080145818271"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row380116586277"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p12801858102712"><a name="p12801858102712"></a><a name="p12801858102712"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p6801185872715"><a name="p6801185872715"></a><a name="p6801185872715"></a>V610</p>
</td>
</tr>
<tr id="row20524155318812"><td class="cellrowborder" valign="top" width="31.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p652445319813"><a name="p652445319813"></a><a name="p652445319813"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68.24%" headers="mcps1.1.3.1.2 "><p id="p115251353787"><a name="p115251353787"></a><a name="p115251353787"></a>V608</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section4378592816410"></a>**

本文档（本指南）主要适用于以下工程师：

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
<tbody><tr id="row1372280416410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p3734547016410"><a name="p3734547016410"></a><a name="p3734547016410"></a><a name="image2670064316410"></a><a name="image2670064316410"></a><span><img class="" id="image2670064316410" height="25.270000000000003" width="55.9265" src="figures/zh-cn_image_0000001899341693.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p1757432116410"><a name="p1757432116410"></a><a name="p1757432116410"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row466863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1432579516410"><a name="p1432579516410"></a><a name="p1432579516410"></a><a name="image4895582316410"></a><a name="image4895582316410"></a><span><img class="" id="image4895582316410" height="25.270000000000003" width="55.9265" src="figures/zh-cn_image_0000001899462241.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p959197916410"><a name="p959197916410"></a><a name="p959197916410"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row123863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1232579516410"><a name="p1232579516410"></a><a name="p1232579516410"></a><a name="image1235582316410"></a><a name="image1235582316410"></a><span><img class="" id="image1235582316410" height="25.270000000000003" width="55.9265" src="figures/zh-cn_image_0000001853301594.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p123197916410"><a name="p123197916410"></a><a name="p123197916410"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row5786682116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p2204984716410"><a name="p2204984716410"></a><a name="p2204984716410"></a><a name="image4504446716410"></a><a name="image4504446716410"></a><span><img class="" id="image4504446716410" height="25.270000000000003" width="55.9265" src="figures/zh-cn_image_0000001899341685.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4388861916410"><a name="p4388861916410"></a><a name="p4388861916410"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p1238861916410"><a name="p1238861916410"></a><a name="p1238861916410"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row2856923116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p5555360116410"><a name="p5555360116410"></a><a name="p5555360116410"></a><a name="image799324016410"></a><a name="image799324016410"></a><span><img class="" id="image799324016410" height="15.96" width="47.88" src="figures/zh-cn_image_0000001899462229.png"></span></p>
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

# 概述<a name="ZH-CN_TOPIC_0000001899341665"></a>

海思媒体处理芯片提供的智能应用包括：

-   智能编码：编码更低码率与前景保护的控制
-   智能AE：优化人脸欠曝和过曝的效果

    其中，本文档重点介绍如何通过SDK软件开发包中API接口、sample快速实现智能AE应用效果。

-   **[智能应用总体框架介绍](#ZH-CN_TOPIC_0000001853301566)**  

## 智能应用总体框架介绍<a name="ZH-CN_TOPIC_0000001853301566"></a>

**图 1**  智能应用框架示意图<a name="fig6399517192910"></a>  
![](figures/智能应用框架示意图.png "智能应用框架示意图")

如[图1](#fig6399517192910)所示，VENC、ISP是实现智能编码和智能AE的主要模块，这两个模块为开发智能应用提供了API接口。涉及的主要接口有：

-   《MPP 媒体处理软件 V6.0 开发参考》中：
    -   ss\_mpi\_venc\_enable\_svc
    -   ss\_mpi\_venc\_get\_svc\_param
    -   ss\_mpi\_venc\_set\_svc\_param
    -   ss\_mpi\_venc\_send\_svc\_region

-   《ISP 开发参考》中：
    -   ss\_mpi\_isp\_set\_smart\_exposure\_attr
    -   ss\_mpi\_isp\_get\_smart\_exposure\_attr

使用以上接口可以进行完整的智能应用的开发。为了方便用户适配，SDK还提供了智能AE使用的参考代码，路径为：mpp/sample/smart\_ae。

# 智能AE<a name="ZH-CN_TOPIC_0000001950864604"></a>

-   **[概述](#ZH-CN_TOPIC_0000001982424161)**  

-   **[API参考](#ZH-CN_TOPIC_0000001982544025)**  

-   **[数据类型](#ZH-CN_TOPIC_0000001982424165)**  

-   **[sample\_smart\_ae指南](#ZH-CN_TOPIC_0000001966372926)**  

-   **[智能AE调试说明](#ZH-CN_TOPIC_0000002000209442)**  

## 概述<a name="ZH-CN_TOPIC_0000001982424161"></a>

智能AE模块实现的功能：根据智能检测模块提供的检测目标\(人脸人形\)位置，统计对应画面中目标区域的亮度，作用于ISP AE模块中的曝光收敛。与传统的AE在效果上对比，更加侧重目标区域的曝光。大致流程如下：

**图 1**  智能AE作用流程<a name="fig3430555165611"></a>  
![](figures/智能AE作用流程.png "智能AE作用流程")

## API参考<a name="ZH-CN_TOPIC_0000001982544025"></a>

-   **[ss\_mpi\_smartae\_update\_roi\_info](#ZH-CN_TOPIC_0000001950864612)**  

### ss\_mpi\_smartae\_update\_roi\_info<a name="ZH-CN_TOPIC_0000001950864612"></a>

【描述】

根据目标检测结果和帧信息调整画面中人脸人形的曝光。

【语法】

```
td_s32 ss_mpi_smartae_update_roi_info(ot_vi_pipe vi_pipe, const ot_video_frame_info *frame_info, ot_smartae_roi_info *roi_info);
```

【参数】

<a name="table10718mcpsimp"></a>
<table><thead align="left"><tr id="row10724mcpsimp"><th class="cellrowborder" valign="top" width="18%" id="mcps1.1.4.1.1"><p id="p10726mcpsimp"><a name="p10726mcpsimp"></a><a name="p10726mcpsimp"></a>参数名称</p>
</th>
<th class="cellrowborder" valign="top" width="66%" id="mcps1.1.4.1.2"><p id="p10728mcpsimp"><a name="p10728mcpsimp"></a><a name="p10728mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="16%" id="mcps1.1.4.1.3"><p id="p10730mcpsimp"><a name="p10730mcpsimp"></a><a name="p10730mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row10731mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.4.1.1 "><p id="p10733mcpsimp"><a name="p10733mcpsimp"></a><a name="p10733mcpsimp"></a>vi_pipe</p>
</td>
<td class="cellrowborder" valign="top" width="66%" headers="mcps1.1.4.1.2 "><p id="p10735mcpsimp"><a name="p10735mcpsimp"></a><a name="p10735mcpsimp"></a>vi_pipe号。取值范围：[0, OT_ISP_MAX_PIPE_NUM)</p>
<p id="p531814074817"><a name="p531814074817"></a><a name="p531814074817"></a>OT_ISP_MAX_PIPE_NUM具体请见《ISP 开发参考》“系统控制”章节</p>
</td>
<td class="cellrowborder" valign="top" width="16%" headers="mcps1.1.4.1.3 "><p id="p10737mcpsimp"><a name="p10737mcpsimp"></a><a name="p10737mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row10738mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.4.1.1 "><p id="p10740mcpsimp"><a name="p10740mcpsimp"></a><a name="p10740mcpsimp"></a>frame_info</p>
</td>
<td class="cellrowborder" valign="top" width="66%" headers="mcps1.1.4.1.2 "><p id="p10742mcpsimp"><a name="p10742mcpsimp"></a><a name="p10742mcpsimp"></a>检测结果对应的帧信息。格式YUV，具体请见《MPP 媒体处理软件 V6.0 开发参考》“系统控制”章节。</p>
</td>
<td class="cellrowborder" valign="top" width="16%" headers="mcps1.1.4.1.3 "><p id="p10744mcpsimp"><a name="p10744mcpsimp"></a><a name="p10744mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2874124211136"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.4.1.1 "><p id="p6875104218136"><a name="p6875104218136"></a><a name="p6875104218136"></a>roi_info</p>
</td>
<td class="cellrowborder" valign="top" width="66%" headers="mcps1.1.4.1.2 "><p id="p78751542111315"><a name="p78751542111315"></a><a name="p78751542111315"></a>智能检测模块的检测结果。</p>
</td>
<td class="cellrowborder" valign="top" width="16%" headers="mcps1.1.4.1.3 "><p id="p687514241320"><a name="p687514241320"></a><a name="p687514241320"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table10747mcpsimp"></a>
<table><thead align="left"><tr id="row10752mcpsimp"><th class="cellrowborder" valign="top" width="30.709999999999997%" id="mcps1.1.3.1.1"><p id="p10754mcpsimp"><a name="p10754mcpsimp"></a><a name="p10754mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="69.28999999999999%" id="mcps1.1.3.1.2"><p id="p10756mcpsimp"><a name="p10756mcpsimp"></a><a name="p10756mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row10758mcpsimp"><td class="cellrowborder" valign="top" width="30.709999999999997%" headers="mcps1.1.3.1.1 "><p id="p10760mcpsimp"><a name="p10760mcpsimp"></a><a name="p10760mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="69.28999999999999%" headers="mcps1.1.3.1.2 "><p id="p10762mcpsimp"><a name="p10762mcpsimp"></a><a name="p10762mcpsimp"></a>成功。</p>
</td>
</tr>
<tr id="row10763mcpsimp"><td class="cellrowborder" valign="top" width="30.709999999999997%" headers="mcps1.1.3.1.1 "><p id="p10765mcpsimp"><a name="p10765mcpsimp"></a><a name="p10765mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="69.28999999999999%" headers="mcps1.1.3.1.2 "><p id="p10767mcpsimp"><a name="p10767mcpsimp"></a><a name="p10767mcpsimp"></a>失败，其值为错误码。具体请见《ISP 开发参考》"错误码"章节。</p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ss\_mpi\_smartae.h
-   库文件：libss\_mpi\_smartae.a

【注意】

-   frame\_info的格式只支持YVU420，非压缩格式，不支持低延时模式。
-   分辨率限制与ISP最大最小分辨率一致，具体请见《ISP 开发参考》“系统控制”章节的ot\_rect。
-   使用该接口时，需要提前调用ss\_mpi\_isp\_set\_smart\_exposure\_attr打开smart\_ae使能。
-   使用该接口时需要使用自动ae，手动ae下该接口不生效。
-   调用该接口传递的人脸人形，距离上一次检测到人脸人形的帧数间隔在proc中有打印，详见《ISP 开发参考》“Proc调试信息说明”章节。
-   该接口不支持wdr模式。

【举例】

参考sample\_smart\_ae。

【相关主题】

无

## 数据类型<a name="ZH-CN_TOPIC_0000001982424165"></a>

-   **[ot\_smartae\_roi\_info](#ZH-CN_TOPIC_0000001982544029)**  

-   **[ot\_smartae\_obj\_class](#ZH-CN_TOPIC_0000001950864616)**  

-   **[ot\_smartae\_obj\_type](#ZH-CN_TOPIC_0000001982424177)**  

-   **[ot\_smartae\_obj](#ZH-CN_TOPIC_0000001982544041)**  

-   **[OT\_SMARTAE\_MAX\_OBJ\_CLASS](#ZH-CN_TOPIC_0000001950864620)**  

-   **[OT\_SMARTAE\_MAX\_RECT\_NUM](#ZH-CN_TOPIC_0000001982424181)**  

### ot\_smartae\_roi\_info<a name="ZH-CN_TOPIC_0000001982544029"></a>

【说明】

定义智能检测模块传递给smartae的roi目标检测信息。

【定义】

```
typedef struct {
    td_u32 class_num;
    
    ot_smartae_obj_class obj_class[OT_SMARTAE_MAX_OBJ_CLASS];
} ot_smartae_roi_info;
```

【成员】

<a name="table15220mcpsimp"></a>
<table><thead align="left"><tr id="row15225mcpsimp"><th class="cellrowborder" valign="top" width="42.199999999999996%" id="mcps1.1.3.1.1"><p id="p15227mcpsimp"><a name="p15227mcpsimp"></a><a name="p15227mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="57.8%" id="mcps1.1.3.1.2"><p id="p15229mcpsimp"><a name="p15229mcpsimp"></a><a name="p15229mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row15230mcpsimp"><td class="cellrowborder" valign="top" width="42.199999999999996%" headers="mcps1.1.3.1.1 "><p id="p15232mcpsimp"><a name="p15232mcpsimp"></a><a name="p15232mcpsimp"></a>class_num</p>
</td>
<td class="cellrowborder" valign="top" width="57.8%" headers="mcps1.1.3.1.2 "><p id="p15234mcpsimp"><a name="p15234mcpsimp"></a><a name="p15234mcpsimp"></a>检测目标类型数量。范围：[0, <a href="#ZH-CN_TOPIC_0000001950864620">OT_SMARTAE_MAX_OBJ_CLASS</a>]</p>
</td>
</tr>
<tr id="row15235mcpsimp"><td class="cellrowborder" valign="top" width="42.199999999999996%" headers="mcps1.1.3.1.1 "><p id="p15237mcpsimp"><a name="p15237mcpsimp"></a><a name="p15237mcpsimp"></a>obj_class</p>
</td>
<td class="cellrowborder" valign="top" width="57.8%" headers="mcps1.1.3.1.2 "><p id="p15239mcpsimp"><a name="p15239mcpsimp"></a><a name="p15239mcpsimp"></a>检测目标属性。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无

【相关数据类型及接口】

[ss\_mpi\_smartae\_update\_roi\_info](#ZH-CN_TOPIC_0000001950864612)

### ot\_smartae\_obj\_class<a name="ZH-CN_TOPIC_0000001950864616"></a>

【说明】

定义单种目标检测结果。

【定义】

```
typedef struct {
    ot_smartae_obj_type type;
    td_u32 rect_num;
    ot_smartae_obj objs[OT_SMARTAE_MAX_RECT_NUM];
} ot_smartae_obj_class;
```

【成员】

<a name="table6567549102918"></a>
<table><thead align="left"><tr id="row15567164992917"><th class="cellrowborder" valign="top" width="31.180000000000003%" id="mcps1.1.3.1.1"><p id="p105671749142920"><a name="p105671749142920"></a><a name="p105671749142920"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="68.82000000000001%" id="mcps1.1.3.1.2"><p id="p1256718492291"><a name="p1256718492291"></a><a name="p1256718492291"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row13567204920292"><td class="cellrowborder" valign="top" width="31.180000000000003%" headers="mcps1.1.3.1.1 "><p id="p6567174942913"><a name="p6567174942913"></a><a name="p6567174942913"></a>type</p>
</td>
<td class="cellrowborder" valign="top" width="68.82000000000001%" headers="mcps1.1.3.1.2 "><p id="p85675493297"><a name="p85675493297"></a><a name="p85675493297"></a>检测目标类型。</p>
</td>
</tr>
<tr id="row9567204922920"><td class="cellrowborder" valign="top" width="31.180000000000003%" headers="mcps1.1.3.1.1 "><p id="p2056744918299"><a name="p2056744918299"></a><a name="p2056744918299"></a>rect_num</p>
</td>
<td class="cellrowborder" valign="top" width="68.82000000000001%" headers="mcps1.1.3.1.2 "><p id="p1356714992916"><a name="p1356714992916"></a><a name="p1356714992916"></a>目标个数。[0, <a href="#ZH-CN_TOPIC_0000001982424181">OT_SMARTAE_MAX_RECT_NUM</a>]</p>
</td>
</tr>
<tr id="row188612004314"><td class="cellrowborder" valign="top" width="31.180000000000003%" headers="mcps1.1.3.1.1 "><p id="p14862200153117"><a name="p14862200153117"></a><a name="p14862200153117"></a>objs</p>
</td>
<td class="cellrowborder" valign="top" width="68.82000000000001%" headers="mcps1.1.3.1.2 "><p id="p286230153112"><a name="p286230153112"></a><a name="p286230153112"></a>单个目标属性。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无

【相关数据类型及接口】

[ot\_smartae\_roi\_info](#ZH-CN_TOPIC_0000001982544029)

### ot\_smartae\_obj\_type<a name="ZH-CN_TOPIC_0000001982424177"></a>

【说明】

定义检测目标类型。

【定义】

```
typedef enum {
    OT_SMARTAE_OBJ_FACE = 0,
    OT_SMARTAE_OBJ_PEOPLE,
    OT_SMARTAE_OBJ_BUTT
} ot_smartae_obj_type;
```

【成员】

<a name="table57351755113113"></a>
<table><thead align="left"><tr id="row373535510311"><th class="cellrowborder" valign="top" width="41.08%" id="mcps1.1.3.1.1"><p id="p8735145513316"><a name="p8735145513316"></a><a name="p8735145513316"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="58.919999999999995%" id="mcps1.1.3.1.2"><p id="p97351355183116"><a name="p97351355183116"></a><a name="p97351355183116"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1473565513119"><td class="cellrowborder" valign="top" width="41.08%" headers="mcps1.1.3.1.1 "><p id="p11735125516318"><a name="p11735125516318"></a><a name="p11735125516318"></a>OT_SMARTAE_OBJ_FACE</p>
</td>
<td class="cellrowborder" valign="top" width="58.919999999999995%" headers="mcps1.1.3.1.2 "><p id="p16735255133119"><a name="p16735255133119"></a><a name="p16735255133119"></a>检测目标为人脸。</p>
</td>
</tr>
<tr id="row173595512314"><td class="cellrowborder" valign="top" width="41.08%" headers="mcps1.1.3.1.1 "><p id="p8735165516315"><a name="p8735165516315"></a><a name="p8735165516315"></a>OT_SMARTAE_OBJ_PEOPLE</p>
</td>
<td class="cellrowborder" valign="top" width="58.919999999999995%" headers="mcps1.1.3.1.2 "><p id="p1473515518316"><a name="p1473515518316"></a><a name="p1473515518316"></a>检测目标为人形。</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

无

【相关数据类型及接口】

[ot\_smartae\_obj\_class](#ZH-CN_TOPIC_0000001950864616)

### ot\_smartae\_obj<a name="ZH-CN_TOPIC_0000001982544041"></a>

【说明】

定义单个检测目标的位置和置信度。

【定义】

```
typedef struct {
    ot_rect rect;
    td_float score;
} ot_smartae_obj;
```

【成员】

<a name="table1757355312324"></a>
<table><thead align="left"><tr id="row8573155313326"><th class="cellrowborder" valign="top" width="52%" id="mcps1.1.3.1.1"><p id="p11573653153210"><a name="p11573653153210"></a><a name="p11573653153210"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="48%" id="mcps1.1.3.1.2"><p id="p18573115314323"><a name="p18573115314323"></a><a name="p18573115314323"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row14573115310325"><td class="cellrowborder" valign="top" width="52%" headers="mcps1.1.3.1.1 "><p id="p957315303212"><a name="p957315303212"></a><a name="p957315303212"></a>rect</p>
</td>
<td class="cellrowborder" valign="top" width="48%" headers="mcps1.1.3.1.2 "><p id="p5573165333220"><a name="p5573165333220"></a><a name="p5573165333220"></a>目标的位置属性。结构体具体请见《ISP 开发参考》“系统控制“章节。</p>
</td>
</tr>
<tr id="row3573105320325"><td class="cellrowborder" valign="top" width="52%" headers="mcps1.1.3.1.1 "><p id="p65731530324"><a name="p65731530324"></a><a name="p65731530324"></a>score</p>
</td>
<td class="cellrowborder" valign="top" width="48%" headers="mcps1.1.3.1.2 "><p id="p12574253103215"><a name="p12574253103215"></a><a name="p12574253103215"></a>目标的置信度。范围：[0, 1]</p>
</td>
</tr>
</tbody>
</table>

【注意事项】

-   rect的宽高不能超出帧的宽高。
-   置信度score当前不生效，建议设为1。

【相关数据类型及接口】

[ot\_smartae\_obj\_class](#ZH-CN_TOPIC_0000001950864616)

### OT\_SMARTAE\_MAX\_OBJ\_CLASS<a name="ZH-CN_TOPIC_0000001950864620"></a>

【说明】

表示智能AE最大识别的目标类型数量。

【定义】

```
#define OT_SMARTAE_MAX_OBJ_CLASS   2
```

【注意事项】

无

【相关数据类型及接口】

[ot\_smartae\_roi\_info](#ZH-CN_TOPIC_0000001982544029)

### OT\_SMARTAE\_MAX\_RECT\_NUM<a name="ZH-CN_TOPIC_0000001982424181"></a>

【说明】

表示智能AE单种类型最大检测数量。

【定义】

```
#define OT_SMARTAE_MAX_RECT_NUM   5
```

【注意事项】

无

【相关数据类型及接口】

[ot\_smartae\_obj\_class](#ZH-CN_TOPIC_0000001950864616)

## sample\_smart\_ae指南<a name="ZH-CN_TOPIC_0000001966372926"></a>

-   **[场景数据流介绍](#ZH-CN_TOPIC_0000002002813129)**  

-   **[使用指南](#ZH-CN_TOPIC_0000002002853693)**  

### 场景数据流介绍<a name="ZH-CN_TOPIC_0000002002813129"></a>

**图 1**  smart\_ae数据流<a name="fig188161248365"></a>  
![](figures/smart_ae数据流.png "smart_ae数据流")

### 使用指南<a name="ZH-CN_TOPIC_0000002002853693"></a>

-   运行条件
    -   正常demo板
    -   对接sensor在sensor list且与编译Makefile一致

-   预期运行结果
    -   码流显示正常
    -   logmpp无报错
    -   proc信息没有丢帧
    -   画面会根据人脸亮暗进行调节

>![](public_sys-resources/icon-caution.gif) **注意：** 
>sample原始代码不包含智能检测库，需手动下载安装并链接对应库，详见sample目录下的readme。

## 智能AE调试说明<a name="ZH-CN_TOPIC_0000002000209442"></a>

-   **[概述](#ZH-CN_TOPIC_0000002036447765)**  

-   **[调试步骤](#ZH-CN_TOPIC_0000002036368653)**  

-   **[自适应示例代码](#ZH-CN_TOPIC_0000002000367738)**  

### 概述<a name="ZH-CN_TOPIC_0000002036447765"></a>

使用智能AE模块对目标区域进行曝光调节，需要保证前端送给智能检测模块的图像能检测出目标区域，所以传统AE模块、drc、gamma、ldci、dehaze等模块，需要对亮度进行合理调节，避免暗区太暗，亮区过曝。调试方式可参考《ISP 图像调优指南》各模块章节。

### 调试步骤<a name="ZH-CN_TOPIC_0000002036368653"></a>

对目标区域曝光调优，主要包括目标亮度值调试、收敛速度和平滑性优化，以及目标离开后，图像曝光恢复调节。需要使用ss\_mpi\_isp\_set\_smart\_exposure\_attr接口进行相关参数配置，接口及参数含义可参考《ISP 开发参考》。

**图 1**  智能AE调试顺序图<a name="fig9536165017525"></a>  
![](figures/智能AE调试顺序图.png "智能AE调试顺序图")

1.  目标区域曝光调节的第一步是先确定目标亮度，目标亮度的调试标准是目标区域无明显过曝或过暗，主要涉及luma\_target和曝光系数的调节。
    -   当luma\_target较大时，如果目标区域处于整个图像较暗区，会导致整个图像过曝区域较多，从而损失过多亮区细节；
    -   当luma\_target较小时，如果目标区域处于整个图像较亮区，会导致整个图像过暗区域较多，从而损失过多暗区细节。
    -   可以使用exp\_coef\_max和exp\_coef\_min对目标区域亮度进行一定抑制，根据iso和曝光量进行自适应调节，以确保曝光的合理性，可参考[自适应示例代码](#ZH-CN_TOPIC_0000002000367738)章节示例代码。

2.  调节收敛速度和平滑性。调整智能运行间隔smart\_interval与智能调整速度smart\_speed均可以调整收敛速度。但智能运行间隔建议与智能检测保持一致，主要通过smart\_speed来调整收敛速度。收敛速度和平滑性存在一定平衡，在防止出现震荡的前提下，可以适当提高收敛速度，如果出现收敛震荡的现象，需要适当降低调整速度。智能AE的收敛速度和平滑性可以在目标区域明显过亮或过暗的场景下，开关智能AE进行调节。
3.  调节目标离开后图像曝光恢复时间。曝光恢复时间通过smart\_delay\_num控制，smart\_delay\_num不宜调节过小，否则在智能检测波动的场景容易出现亮度震荡。此外，在目标进出频繁的场景，建议smart\_delay\_num适当调大，避免出现图像亮度反复调节的情况。

**图 2**  智能AE效果示意图<a name="fig33568202548"></a>  
![](figures/智能AE效果示意图.png "智能AE效果示意图")

### 自适应示例代码<a name="ZH-CN_TOPIC_0000002000367738"></a>

```
    ot_isp_exp_info exp_info;
    ot_isp_wb_attr wb_attr;
    ot_isp_smart_info smart_info;
    ot_isp_smart_exposure_attr smart_exposure_attr;
    td_s32 ret = 0;

    ret = ss_mpi_isp_get_wb_attr(vi_pipe, &wb_attr);
    if (TD_SUCCESS != ret) { 
        printf("ss_mpi_isp_get_wb_attr error!(ret = 0x%x)\n", ret); 
        return TD_FAILURE; 
    } 
    ret = ss_mpi_isp_query_exposure_info(vi_pipe, &exp_info);
    if (TD_SUCCESS != ret) { 
        printf("ss_mpi_isp_query_exposure_info error!(ret = 0x%x)\n", ret); 
        return TD_FAILURE; 
    } 
    ret = ss_mpi_isp_get_smart_info(vi_pipe, &smart_info);
    if (TD_SUCCESS != ret) { 
        printf("ss_mpi_isp_get_smart_info error!(ret = 0x%x)\n", ret); 
        return TD_FAILURE; 
    }
    ret = ss_mpi_isp_get_smart_exposure_attr(vi_pipe, &smart_exposure_attr);
    if (TD_SUCCESS != ret) { 
        printf("ss_mpi_isp_get_smart_exposure_attr error!(ret = 0x%x)\n", ret); 
        return TD_FAILURE; 
    }
    if (smart_info.people_roi[0].enable) {
        if (exp_info.iso > 150) { /* iso larger than 150 */
            /* left leftValue right rightValue : 200, 1600, 2000, 1024 */
            smart_exposure_attr->exp_coef_max = scene_interpulate(exp_info.iso, 200, 1600, 2000, 1024);
            /* left leftValue right rightValue : 200, 512, 2000, 400 */
            smart_exposure_attr->exp_coef_min = scene_interpulate(exp_info.iso, 200, 512, 2000, 400);
        } else if (exp_info.exposure > 10000) { /* larger than 10000 */
            /* left leftValue right rightValue : 10000, 2048, 90000, 1600 */
            smart_exposure_attr->exp_coef_max = scene_interpulate(exp_info.exposure, 10000, 2048, 90000, 1600);
            /* left leftValue right rightValue : 10000, 650, 90000, 512 */
            smart_exposure_attr->exp_coef_min = scene_interpulate(exp_info.exposure, 10000, 650, 90000, 512);
        } else {
            /* left leftValue right rightValue : 2000, 1600, 10000, 2048 */
            smart_exposure_attr->exp_coef_max = scene_interpulate(exp_info.exposure, 2000, 1600, 10000, 2048);
            /* left leftValue right rightValue : 2000, 750, 10000, 650 */
            smart_exposure_attr->exp_coef_min = scene_interpulate(exp_info.exposure, 2000, 750, 10000, 650);
        }

        if (wb_attr.bypass == HI_TRUE) {
            smart_exposure_attr->ir_mode = HI_TRUE;
            /* left leftValue right rightValue : 100, 512, 1000, 400 */
            smart_exposure_attr->exp_coef_min = scene_interpulate(exp_info.iso, 100, 512, 1000, 400);
        }
    } else {
        if (wb_attr.bypass == HI_TRUE) {
            smart_exposure_attr->ir_mode = HI_TRUE;
            /* left leftValue right rightValue : 100, 512, 1000, 400 */
            smart_exposure_attr->exp_coef_min = scene_interpulate(exp_info.iso, 100, 512, 1000, 400);
            smart_exposure_attr->exp_coef_max = 1024; /* max exp coef 1024 */
        } else {
            if (exp_info.iso > 150) { /* iso larger than 150 */
                /* left leftValue right rightValue : 200, 1600, 2000, 1024 */
                smart_exposure_attr->exp_coef_max = scene_interpulate(exp_info.iso, 200, 1600, 2000, 1024);
            } else if (exp_info.exposure > 10000) { /* exp larger than 10000 */
                /* left leftValue right rightValue : 10000, 2048, 90000, 1600 */
                smart_exposure_attr->exp_coef_max = scene_interpulate(exp_info.exposure, 10000, 2048, 90000, 1600);
            } else {
                /* left leftValue right rightValue : 2000, 2300, 10000, 2048 */
                smart_exposure_attr->exp_coef_max = scene_interpulate(exp_info.exposure, 2000, 2300, 10000, 2048);
            }
            smart_exposure_attr->exp_coef_min = 1024; /* MIN expCoef 1024 */
        }
    }
    ret = ss_mpi_isp_set_smart_exposure_attr(vi_pipe, smart_exposure_attr);
    if (TD_SUCCESS != ret) { 
        printf("ss_mpi_isp_set_smart_exposure_attr error!(ret = 0x%x)\n", ret); 
        return TD_FAILURE; 
    } 
```

