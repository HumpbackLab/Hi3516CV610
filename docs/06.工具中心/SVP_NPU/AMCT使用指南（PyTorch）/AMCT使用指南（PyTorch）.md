# 前言<a name="ZH-CN_TOPIC_0000001446990022"></a>

**概述<a name="section5246mcpsimp"></a>**

本文档详细介绍了如何使用AMCT，对pytorch框架的网络模型进行量化。

**产品版本<a name="section300mcpsimp"></a>**

与本文档相对应的产品版本如下。

<a name="table303mcpsimp"></a>
<table><thead align="left"><tr id="row308mcpsimp"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p310mcpsimp"><a name="p310mcpsimp"></a><a name="p310mcpsimp"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p312mcpsimp"><a name="p312mcpsimp"></a><a name="p312mcpsimp"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row314mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p316mcpsimp"><a name="p316mcpsimp"></a><a name="p316mcpsimp"></a>Hi3519D</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p318mcpsimp"><a name="p318mcpsimp"></a><a name="p318mcpsimp"></a>V500</p>
</td>
</tr>
<tr id="row1376073312191"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p5760533111913"><a name="p5760533111913"></a><a name="p5760533111913"></a>Hi3516D</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p6760333131918"><a name="p6760333131918"></a><a name="p6760333131918"></a>V500</p>
</td>
</tr>
<tr id="row159788173415"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row1537903675210"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p195752125612"><a name="p195752125612"></a><a name="p195752125612"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1995718265610"><a name="p1995718265610"></a><a name="p1995718265610"></a>V610</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-note.gif) **说明：** 
>本文如无特殊说明，Hi3519DV500与Hi3516DV500内容完全一致；Hi3516CV608与Hi3516CV610内容完全一致。

**读者对象<a name="section5249mcpsimp"></a>**

本文档主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师

掌握以下经验和技能可以更好地理解本文档：

-   熟悉Linux基本命令。
-   对_图像分析方法_有一定的了解。

**符号约定<a name="section133020216410"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table2622507016410"></a>
<table><thead align="left"><tr id="row1530720816410"><th class="cellrowborder" valign="top" width="20.580000000000002%" id="mcps1.1.3.1.1"><p id="p6450074116410"><a name="p6450074116410"></a><a name="p6450074116410"></a><strong id="b2136615816410"><a name="b2136615816410"></a><a name="b2136615816410"></a>符号</strong></p>
</th>
<th class="cellrowborder" valign="top" width="79.42%" id="mcps1.1.3.1.2"><p id="p5435366816410"><a name="p5435366816410"></a><a name="p5435366816410"></a><strong id="b5941558116410"><a name="b5941558116410"></a><a name="b5941558116410"></a>说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1372280416410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p3734547016410"><a name="p3734547016410"></a><a name="p3734547016410"></a><a name="image2670064316410"></a><a name="image2670064316410"></a><span><img class="" id="image2670064316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001447150006.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p1757432116410"><a name="p1757432116410"></a><a name="p1757432116410"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row466863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1432579516410"><a name="p1432579516410"></a><a name="p1432579516410"></a><a name="image4895582316410"></a><a name="image4895582316410"></a><span><img class="" id="image4895582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001496950065.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p959197916410"><a name="p959197916410"></a><a name="p959197916410"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row123863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1232579516410"><a name="p1232579516410"></a><a name="p1232579516410"></a><a name="image1235582316410"></a><a name="image1235582316410"></a><span><img class="" id="image1235582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001496829877.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p123197916410"><a name="p123197916410"></a><a name="p123197916410"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row5786682116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p2204984716410"><a name="p2204984716410"></a><a name="p2204984716410"></a><a name="image4504446716410"></a><a name="image4504446716410"></a><span><img class="" id="image4504446716410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001446670182.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4388861916410"><a name="p4388861916410"></a><a name="p4388861916410"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p1238861916410"><a name="p1238861916410"></a><a name="p1238861916410"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row2856923116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p5555360116410"><a name="p5555360116410"></a><a name="p5555360116410"></a><a name="image799324016410"></a><a name="image799324016410"></a><span><img class="" id="image799324016410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001446830110.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4612588116410"><a name="p4612588116410"></a><a name="p4612588116410"></a>对正文中重点信息的补充说明。</p>
<p id="p1232588116410"><a name="p1232588116410"></a><a name="p1232588116410"></a>“说明”不是安全警示信息，不涉及人身、设备及环境伤害信息。</p>
</td>
</tr>
</tbody>
</table>

**修改记录<a name="section2467512116410"></a>**

<a name="table1557726816410"></a>
<table><thead align="left"><tr id="row2942532716410"><th class="cellrowborder" valign="top" width="20.7%" id="mcps1.1.4.1.1"><p id="p3778275416410"><a name="p3778275416410"></a><a name="p3778275416410"></a><strong id="b5687322716410"><a name="b5687322716410"></a><a name="b5687322716410"></a>文档版本</strong></p>
</th>
<th class="cellrowborder" valign="top" width="21.65%" id="mcps1.1.4.1.2"><p id="p5627845516410"><a name="p5627845516410"></a><a name="p5627845516410"></a><strong id="b5800814916410"><a name="b5800814916410"></a><a name="b5800814916410"></a>发布日期</strong></p>
</th>
<th class="cellrowborder" valign="top" width="57.65%" id="mcps1.1.4.1.3"><p id="p2382284816410"><a name="p2382284816410"></a><a name="p2382284816410"></a><strong id="b3316380216410"><a name="b3316380216410"></a><a name="b3316380216410"></a>修改说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row5947359616410"><td class="cellrowborder" valign="top" width="20.7%" headers="mcps1.1.4.1.1 "><p id="p179411646763"><a name="p179411646763"></a><a name="p179411646763"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="21.65%" headers="mcps1.1.4.1.2 "><p id="p5281mcpsimp"><a name="p5281mcpsimp"></a><a name="p5281mcpsimp"></a>2026-06-30</p>
</td>
<td class="cellrowborder" valign="top" width="57.65%" headers="mcps1.1.4.1.3 "><p id="p5283mcpsimp"><a name="p5283mcpsimp"></a><a name="p5283mcpsimp"></a>第1次临时版本发布</p>
</td>
</tr>
</tbody>
</table>

# 概述<a name="ZH-CN_TOPIC_0000001447149974"></a>

>![](public_sys-resources/icon-notice.gif) **须知：** 
>文中的Ubuntu XX.XX均指 Ubuntu 18.04 \(Hi3519DV500\)或Ubuntu 22.04 \(Hi3516CV610\)。

-   **[简介](#ZH-CN_TOPIC_0000001496550477)**  

-   **[概念介绍](#ZH-CN_TOPIC_0000001496709925)**  

-   **[运行流程](#ZH-CN_TOPIC_0000001496950013)**  

## 简介<a name="ZH-CN_TOPIC_0000001496550477"></a>

本文介绍如何通过高级模型压缩工具（Advanced Model Compression Toolkit，简称AMCT）对原始pytorch框架的网络模型进行量化，量化是指对模型的权重（weight）和数据（activation）进行低比特处理，让最终生成的网络模型更加轻量化，从而达到节省网络模型存储空间、降低传输时延、提高计算效率，达到性能提升与优化的目标。

AMCT是基于pytorch框架的Python工具包，实现了模型中算子融合，和对模型中可量化层的独立量化，并将量化后的模型保存为onnx文件。其中量化后的仿真模型可以在CPU或者GPU上运行，完成精度仿真；量化后的部署模型可以部署在SoC上运行，达到提升推理性能的目的。该工具优点如下：

-   使用方便，接口简单，pip install安装后，在用户原有的pytorch推理脚本上调用API即可完成量化。
-   与硬件配套，生成的量化模型（deploy模型）经过ATC工具转换后可用于对硬件的推理。
-   量化可配置，用户可自行修改量化配置文件，调整量化策略，获取较优的量化结果。
-   支持混合精度、高级离线量化调优和自定义量化算法。
-   引入了Torch.FX静态图特性，支持在pytorch上直接进行中间结果导出和模型可视化。

AMCT使用场景如[图1](#fig530421204511)所示，AMCT当前仅支持在Ubuntu XX.XX架构操作系统进行部署，配套信息请参见“[环境准备](#ZH-CN_TOPIC_0000001446670166)”。使用该工具量化完的模型，需要借助ATC工具转换成SoC的离线模型，然后完成推理操作。

**图 1**  部署架构<a name="fig530421204511"></a>  
![](figures/部署架构.png "部署架构")

## 概念介绍<a name="ZH-CN_TOPIC_0000001496709925"></a>

根据量化方法不同，分为训练后量化（Post-Training Quantization）和量化感知训练（Quantization-Aware Training）；上述两种量化方法，根据量化对象不同，分为权重（weight）量化和数据（activation）量化。

下面分别介绍相关概念：

-   **[训练后量化](#ZH-CN_TOPIC_0000001446670150)**  

-   **[量化感知训练](#ZH-CN_TOPIC_0000001496829837)**  

### 训练后量化<a name="ZH-CN_TOPIC_0000001446670150"></a>

训练后量化，是指将训练后模型中的权重由float32量化到int8或者int4，并通过少量校准数据集在模型推理时对数据（activation）进行校准量化。量化过程请参见“[训练后量化](#ZH-CN_TOPIC_0000001496950009)”。

-   **校准数据集**

    数据的量化因子的确定过程（calibration过程），网络模型将校准集中的每一份数据作为输入进行前向推理，量化算法积攒下每个待量化层/算子的对应输入数据，据此来确定量化因子。由于量化因子的确定和校准数据集的选择相关，量化后模型的精度也和校准数据集的选择相关，推荐使用验证集的子集作为校准数据集。

-   **数据（activation）量化**

    数据量化是对每个待量化的层/算子的输入数据进行统计，每个层/算子计算出最优的一组scale和offset（参数解释请参见“[量化因子记录文件说明](#ZH-CN_TOPIC_0000001496709933)”）。

    数据是模型推理计算的中间结果，其范围与模型输入相关，因此需要使用一组参考输入（校准数据集）作为激励，从而记录下来待量化层/算子的输入数据，搜索得到量化因子（scale和offset）。由于在做数据calibration的过程中，需要占用额外的存储空间（显存/内存）来存储用于确定量化因子的输入数据，所以对于显存/内存的占用，比仅推理的过程要高，额外占用空间的大小和calibration过程中的batch\_size\* batch\_num正相关。支持4bit、8bit和16bit量化。

-   **权重（weight）量化**

    训练后模型的权值已经确定，数值的范围也已经确定，因此直接根据权值的数据范围进行量化。支持4bit和8bit量化。

-   **反量化**

    反量化指权重（weight）/数据（activation）/偏差（bias）从已量化的int转化成float的过程，如[图1](#fig12771415124116)所示。

    **图 1**  反量化示意图<a name="fig12771415124116"></a>  
    ![](figures/反量化示意图.png "反量化示意图")

-   **伪量化**

    伪量化主要针对训练和推理过程中对量化误差的模拟场景，其能够保证大多数浮点训练框架不变的情况下，通过量化-反量化的机制来模拟误差。

    例如，数据和权重从float32类型转化为int8类型，然后再经过一轮反量化转换回float32类型，如[图2](#fig8680173722710)所示，量化（Quant）和反量化（DeQuant）的过程组合为伪量化。

    **图 2** **伪量化示意图**<a name="fig8680173722710"></a>  
    ![](figures/伪量化示意图.png "伪量化示意图")

-   **真量化**

    真量化能够模拟板端硬件的误差。例如[图3](#fig12679247202216)所示，权重（weight）/数据（activation）/偏差（bias）经过量化转化int类型，然后执行后续的乘法运算和加法运算，再次从浮点重量化（ReQuant）为定点的计算过程称为真量化。

    **图 3**  真量化示意图<a name="fig12679247202216"></a>  
    ![](figures/真量化示意图.png "真量化示意图")

### 量化感知训练<a name="ZH-CN_TOPIC_0000001496829837"></a>

量化感知训练，是指借助用户完整训练数据集，在训练过程中引入量化操作，通过在训练前向计算中对数据和权重进行量化反量化，引入量化误差损失，从而在训练过程中提高模型对量化效应的适应能力，提高最终的量化模型精度。

量化感知训练缺点是较为耗时，同时需要大量数据。量化过程请参见“[量化感知训练](#ZH-CN_TOPIC_0000001496550473)”。

-   **训练数据集**

    基于用户训练网络中的数据集。

-   **数据（activation）量化**

    数据量化是迭代训练截断最大值和截断最小值，并通过这两个值来计算当前的scale和offset。数据是模型推理计算的中间结果，通过数据量化算法，在量化感知训练的过程中，不断优化这两个参数，得到最终的最优参数。

-   **权重（weight）量化**

    权重量化指的是在量化感知训练的过程中不断优化权重的量化参数，通过权重量化算法，得到最终的权重量化参数。

量化训练，支持量化的层以及约束参见[表1](#table146mcpsimp)。

## 运行流程<a name="ZH-CN_TOPIC_0000001496950013"></a>

具体运行流程如[图1](#fig47396592320)所示。因为最终部署模型为.onnx模型，原始被转换模型需要是可转为onnx的模型。

**图 1**  运行流程<a name="fig47396592320"></a>  
![](figures/运行流程.png "运行流程")

**表 1**  运行流程关键操作步骤说明

<a name="table462mcpsimp"></a>
<table><thead align="left"><tr id="row468mcpsimp"><th class="cellrowborder" valign="top" width="20%" id="mcps1.2.3.1.1"><p id="p470mcpsimp"><a name="p470mcpsimp"></a><a name="p470mcpsimp"></a>关键步骤</p>
</th>
<th class="cellrowborder" valign="top" width="80%" id="mcps1.2.3.1.2"><p id="p472mcpsimp"><a name="p472mcpsimp"></a><a name="p472mcpsimp"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row474mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.3.1.1 "><p id="p476mcpsimp"><a name="p476mcpsimp"></a><a name="p476mcpsimp"></a>获取软件包</p>
</td>
<td class="cellrowborder" valign="top" width="80%" headers="mcps1.2.3.1.2 "><p id="p478mcpsimp"><a name="p478mcpsimp"></a><a name="p478mcpsimp"></a>安装前请先获取对应软件包，详情请参见“<a href="#ZH-CN_TOPIC_0000001446670146">获取软件包</a>”。</p>
</td>
</tr>
<tr id="row480mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.3.1.1 "><p id="p482mcpsimp"><a name="p482mcpsimp"></a><a name="p482mcpsimp"></a>安装前准备</p>
</td>
<td class="cellrowborder" valign="top" width="80%" headers="mcps1.2.3.1.2 "><p id="p484mcpsimp"><a name="p484mcpsimp"></a><a name="p484mcpsimp"></a>安装AMCT之前，需要创建AMCT的安装用户，检查系统环境是否满足要求，安装依赖以及上传软件包等一系列动作。详细操作请参见“<a href="#ZH-CN_TOPIC_0000001496950033">安装前准备</a>”。</p>
</td>
</tr>
<tr id="row486mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.3.1.1 "><p id="p488mcpsimp"><a name="p488mcpsimp"></a><a name="p488mcpsimp"></a>安装</p>
</td>
<td class="cellrowborder" valign="top" width="80%" headers="mcps1.2.3.1.2 "><p id="p490mcpsimp"><a name="p490mcpsimp"></a><a name="p490mcpsimp"></a>参见“<a href="#ZH-CN_TOPIC_0000001446670134">安装</a>”安装pytorch框架的AMCT。</p>
</td>
</tr>
<tr id="row492mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.3.1.1 "><p id="p494mcpsimp"><a name="p494mcpsimp"></a><a name="p494mcpsimp"></a>（可选）编写脚本，调用AMCT的API</p>
</td>
<td class="cellrowborder" valign="top" width="80%" headers="mcps1.2.3.1.2 "><p id="p496mcpsimp"><a name="p496mcpsimp"></a><a name="p496mcpsimp"></a>如果用户需要量化自己的网络模型，不使用本手册提供的sample进行量化，则需要修改量化脚本，进行适配，然后才能进行量化。</p>
</td>
</tr>
<tr id="row497mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.3.1.1 "><p id="p499mcpsimp"><a name="p499mcpsimp"></a><a name="p499mcpsimp"></a>执行量化</p>
</td>
<td class="cellrowborder" valign="top" width="80%" headers="mcps1.2.3.1.2 "><p id="p501mcpsimp"><a name="p501mcpsimp"></a><a name="p501mcpsimp"></a>根据量化方法不同，分为训练后量化和量化感知训练。详细量化步骤请参见“<a href="#ZH-CN_TOPIC_0000001496950009">训练后量化</a>”和“<a href="#ZH-CN_TOPIC_0000001496550473">量化感知训练</a>”。</p>
</td>
</tr>
<tr id="row504mcpsimp"><td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.3.1.1 "><p id="p506mcpsimp"><a name="p506mcpsimp"></a><a name="p506mcpsimp"></a>使用MindCmd工具进行模型转换</p>
</td>
<td class="cellrowborder" valign="top" width="80%" headers="mcps1.2.3.1.2 "><p id="p508mcpsimp"><a name="p508mcpsimp"></a><a name="p508mcpsimp"></a>用户使用上述量化后的部署模型，通过MindCmd工具转换成SoC的离线模型，详细可参考对应的用户指南，然后可以使用该模型进行推理。</p>
</td>
</tr>
</tbody>
</table>

# 工具安装<a name="ZH-CN_TOPIC_0000001450036226"></a>

-   **[安装AMCT](#ZH-CN_TOPIC_0000001446830082)**  

-   **[更新AMCT](#ZH-CN_TOPIC_0000001447149970)**  

-   **[卸载AMCT](#ZH-CN_TOPIC_0000001496709937)**  

## 安装AMCT<a name="ZH-CN_TOPIC_0000001446830082"></a>

-   **[获取软件包](#ZH-CN_TOPIC_0000001446670146)**  

-   **[安装前准备](#ZH-CN_TOPIC_0000001496950033)**  

-   **[安装](#ZH-CN_TOPIC_0000001446670134)**  

-   **[日志级别控制](#ZH-CN_TOPIC_0000001496709945)**  

### 获取软件包<a name="ZH-CN_TOPIC_0000001446670146"></a>

AMCT只支持在Ubuntu XX.XX x86\_64架构服务器安装；安装前，请先获取AMCT软件包：amct\_pytorch

### 安装前准备<a name="ZH-CN_TOPIC_0000001496950033"></a>

-   **[Ubuntu x86系统](#ZH-CN_TOPIC_0000001446990018)**  

#### Ubuntu x86系统<a name="ZH-CN_TOPIC_0000001446990018"></a>

-   **[用户准备（可选）](#ZH-CN_TOPIC_0000001496550497)**  

-   **[配置AMCT安装用户权限（可选）](#ZH-CN_TOPIC_0000001447149958)**  

-   **[环境准备](#ZH-CN_TOPIC_0000001446670166)**  

-   **[检查源](#ZH-CN_TOPIC_0000001496709941)**  

-   **[安装依赖](#ZH-CN_TOPIC_0000001447149978)**  

-   **[上传软件包](#ZH-CN_TOPIC_0000001496829817)**  

##### 用户准备（可选）<a name="ZH-CN_TOPIC_0000001496550497"></a>

支持任意用户（root或者非root）安装AMCT，本章节以非root用户为例进行操作。

-   若使用root用户安装，则不需要操作该章节，不需要对root用户做任何设置。
-   若使用已存在的非root用户安装，须保证该用户对$HOME目录具有读写以及可执行权限。
-   若使用新的非root用户安装，请参考如下步骤进行创建，如下操作请在root用户下执行。本手册以该种场景为例执行AMCT的安装。
    1.  执行以下命令创建AMCT安装用户并设置该用户的$HOME目录。

        ```
        useradd -d /home/username -m username
        ```

    1.  执行以下命令设置密码。

        ```
        passwd username
        ```

>![](public_sys-resources/icon-note.gif) **说明：** 
>_username_为安装AMCT的用户名，该用户的umask值不能小于0027：
>-   若要查看umask的值，则执行命令**：umask**
>-   若要修改umask的值，则执行命令：**umask  _新的取值_**

##### 配置AMCT安装用户权限（可选）<a name="ZH-CN_TOPIC_0000001447149958"></a>

当用户使用非root用户安装时，需要操作该章节，否则请忽略。

AMCT安装前需要下载相关依赖软件，下载依赖软件需要使用**sudo apt-get**权限，请以root用户执行如下操作。

1.  打开“/etc/sudoers”文件：

    ```
    chmod u+w /etc/sudoers
    vi /etc/sudoers
    ```

2.  在该文件“\# User privilege specification”下面增加如下内容：

    Hi3519DV500:

    ```
    username ALL=(ALL:ALL)   NOPASSWD:SETENV:/usr/bin/apt-get,/usr/bin/pip, /bin/tar, /bin/mkdir, /bin/sh, /bin/bash, /usr/bin/make, /usr/bin/pip3, /usr/bin/pip3.7, /usr/bin/pip3.7.5, /bin/ln
    ```

    Hi3516CV610:

    ```
    username ALL=(ALL:ALL)   NOPASSWD:SETENV:/usr/bin/apt-get,/usr/local/bin/pip, /usr/bin/tar, /usr/bin/mkdir, /usr/bin/sh, /usr/bin/bash, /usr/bin/make, /usr/local/bin/pip3, /usr/local/bin/pip3.10, /usr/local/bin/pip3.10.12, /usr/bin/ln
    ```

    “username”为执行安装脚本的非root用户名。

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >请确保“/etc/sudoers”文件的最后一行为“\#includedir /etc/sudoers.d”，如果没有该信息，请手动添加。

3.  添加完成后，执行**:wq!**保存文件。
4.  执行以下命令取消“/etc/sudoers”文件的写权限：

    ```
    chmod u-w /etc/sudoers
    ```

##### 环境准备<a name="ZH-CN_TOPIC_0000001446670166"></a>

AMCT目前仅支持在Ubuntu XX.XX x86\_64架构操作系统安装，配套信息如[表1 Ubuntu X86\_64架构配套版本信息](#table558mcpsimp)：

**表 1**  Ubuntu XX.XX X86\_64架构配套版本信息

<a name="table558mcpsimp"></a>
<table><thead align="left"><tr id="row566mcpsimp"><th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.7.1.1"><p id="p568mcpsimp"><a name="p568mcpsimp"></a><a name="p568mcpsimp"></a>类别</p>
<p id="p11613358125815"><a name="p11613358125815"></a><a name="p11613358125815"></a></p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.2.7.1.2"><p id="p570mcpsimp"><a name="p570mcpsimp"></a><a name="p570mcpsimp"></a>版本限制</p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.2.7.1.3"><p id="p572mcpsimp"><a name="p572mcpsimp"></a><a name="p572mcpsimp"></a>获取方式</p>
</th>
<th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.7.1.4"><p id="p574mcpsimp"><a name="p574mcpsimp"></a><a name="p574mcpsimp"></a>注意事项</p>
</th>
</tr>
<tr id="row361295810585"><th class="cellrowborder" valign="top" id="mcps1.2.7.2.1"><p id="p106131258105816"><a name="p106131258105816"></a><a name="p106131258105816"></a>Hi3519DV500</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.7.2.2"><p id="p161320585585"><a name="p161320585585"></a><a name="p161320585585"></a>Hi3516CV610</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.7.2.3"><p id="p15377195555917"><a name="p15377195555917"></a><a name="p15377195555917"></a>Hi3519DV500</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.7.2.4"><p id="p037725595919"><a name="p037725595919"></a><a name="p037725595919"></a>Hi3516CV610</p>
</th>
</tr>
</thead>
<tbody><tr id="row576mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p578mcpsimp"><a name="p578mcpsimp"></a><a name="p578mcpsimp"></a>操作系统</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p580mcpsimp"><a name="p580mcpsimp"></a><a name="p580mcpsimp"></a>18.04 64位Ubuntu操作系统</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.3 "><p id="p31004193120"><a name="p31004193120"></a><a name="p31004193120"></a>22.04 64位Ubuntu操作系统</p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p582mcpsimp"><a name="p582mcpsimp"></a><a name="p582mcpsimp"></a>请从<a href="http://old-releases.ubuntu.com/releases/18.04.1/" target="_blank" rel="noopener noreferrer">http://old-releases.ubuntu.com/releases/18.04.1/</a>网站下载对应版本软件进行安装，可以下载Server版“ubuntu-18.04-server-amd64.iso”</p>
<p id="p78992034175811"><a name="p78992034175811"></a><a name="p78992034175811"></a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p585mcpsimp"><a name="p585mcpsimp"></a><a name="p585mcpsimp"></a><em id="i586mcpsimp"><a name="i586mcpsimp"></a><a name="i586mcpsimp"></a>-</em></p>
</td>
</tr>
<tr id="row587mcpsimp"><td class="cellrowborder" valign="top" width="9.139999999999999%" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p589mcpsimp"><a name="p589mcpsimp"></a><a name="p589mcpsimp"></a>Python</p>
</td>
<td class="cellrowborder" valign="top" width="11.31%" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p591mcpsimp"><a name="p591mcpsimp"></a><a name="p591mcpsimp"></a>3.7.5</p>
</td>
<td class="cellrowborder" valign="top" width="9.68%" headers="mcps1.2.7.1.2 mcps1.2.7.2.3 "><p id="p1910010193119"><a name="p1910010193119"></a><a name="p1910010193119"></a>3.9.11/3.10.12</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p593mcpsimp"><a name="p593mcpsimp"></a><a name="p593mcpsimp"></a>请参见<a href="#ZH-CN_TOPIC_0000001850029273">Hi3519DV500 安装Python3.7.5（Ubuntu）</a>。</p>
</td>
<td class="cellrowborder" valign="top" width="25.47%" headers="mcps1.2.7.1.3 "><p id="p1062624214511"><a name="p1062624214511"></a><a name="p1062624214511"></a>python3.10.12：ubuntu系统默认python解释器（推荐）。</p>
<p id="p19902134416461"><a name="p19902134416461"></a><a name="p19902134416461"></a>python3.9.11：请参见<a href="#ZH-CN_TOPIC_0000001803230470">Hi3516CV610 安装Python3.9.11（Ubuntu）</a>。</p>
</td>
<td class="cellrowborder" valign="top" width="19.900000000000002%" headers="mcps1.2.7.1.4 "><p id="p596mcpsimp"><a name="p596mcpsimp"></a><a name="p596mcpsimp"></a>使用<strong id="b597mcpsimp"><a name="b597mcpsimp"></a><a name="b597mcpsimp"></a>apt-get</strong>命令安装依赖时，请确保服务器能够连接网络。</p>
</td>
</tr>
<tr id="row881218016211"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p1281211010211"><a name="p1281211010211"></a><a name="p1281211010211"></a>pip</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p1981215019219"><a name="p1981215019219"></a><a name="p1981215019219"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.3 "><p id="p5202521185818"><a name="p5202521185818"></a><a name="p5202521185818"></a>-</p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p1581230102110"><a name="p1581230102110"></a><a name="p1581230102110"></a>pip install --upgrade pip</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p5812170142119"><a name="p5812170142119"></a><a name="p5812170142119"></a>pip 需要更新到最新版本</p>
</td>
</tr>
<tr id="row609mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p611mcpsimp"><a name="p611mcpsimp"></a><a name="p611mcpsimp"></a>CUDA toolkit/CUDA driver</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p613mcpsimp"><a name="p613mcpsimp"></a><a name="p613mcpsimp"></a>10.2/11.3</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.3 "><p id="p13202821155810"><a name="p13202821155810"></a><a name="p13202821155810"></a>12.2</p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p615mcpsimp"><a name="p615mcpsimp"></a><a name="p615mcpsimp"></a>请用户自行获取相关软件包进行安装，例如可以参见如下链接获取相关toolkit包，该包中包括driver软件包。</p>
<p id="p616mcpsimp"><a name="p616mcpsimp"></a><a name="p616mcpsimp"></a><a href="https://developer.nvidia.com/cuda-toolkit-archive" target="_blank" rel="noopener noreferrer">https://developer.nvidia.com/cuda-toolkit-archive</a></p>
<p id="p289973425813"><a name="p289973425813"></a><a name="p289973425813"></a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p619mcpsimp"><a name="p619mcpsimp"></a><a name="p619mcpsimp"></a>如果使用GPU模式执行量化功能，则CUDA软件必须安装。</p>
</td>
</tr>
<tr id="row132190378180"><td class="cellrowborder" valign="top" headers="mcps1.2.7.1.1 mcps1.2.7.2.1 "><p id="p121919372186"><a name="p121919372186"></a><a name="p121919372186"></a>graphviz</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.2 "><p id="p72191737111818"><a name="p72191737111818"></a><a name="p72191737111818"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.2 mcps1.2.7.2.3 "><p id="p1820282116589"><a name="p1820282116589"></a><a name="p1820282116589"></a>-</p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.7.1.3 mcps1.2.7.2.4 "><p id="p17131131516242"><a name="p17131131516242"></a><a name="p17131131516242"></a>sudo apt-get install graphviz</p>
<p id="p11899734175811"><a name="p11899734175811"></a><a name="p11899734175811"></a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.7.1.4 "><p id="p221943741819"><a name="p221943741819"></a><a name="p221943741819"></a>生成svg依赖的系统工具包</p>
</td>
</tr>
</tbody>
</table>

##### 检查源<a name="ZH-CN_TOPIC_0000001496709941"></a>

安装依赖时，请确保AMCT所在服务器能够连接网络，请在root用户下执行如下命令检查源是否可用。

```
apt-get update
```

如果命令执行报错，则检查网络是否连接或者把“/etc/apt/sources.list”文件中的源更换为可用的源。

##### 安装依赖<a name="ZH-CN_TOPIC_0000001447149978"></a>

请使用AMCT的安装用户安装依赖的软件，参考[表1](#table678mcpsimp)。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>Hi3516CV610  [表1](#table678mcpsimp)环境安装说明以python3.10.12为例进行说明，python3.9.11与之相同，不再赘述。

**表 1**  依赖列表

<a name="table678mcpsimp"></a>
<table><thead align="left"><tr id="row685mcpsimp"><th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.6.1.1"><p id="p687mcpsimp"><a name="p687mcpsimp"></a><a name="p687mcpsimp"></a>依赖名称</p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.2.6.1.2"><p id="p689mcpsimp"><a name="p689mcpsimp"></a><a name="p689mcpsimp"></a>版本号</p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.2.6.1.3"><p id="p691mcpsimp"><a name="p691mcpsimp"></a><a name="p691mcpsimp"></a>安装命令</p>
</th>
</tr>
<tr id="row35260382214"><th class="cellrowborder" valign="top" id="mcps1.2.6.2.1"><p id="p106131258105816"><a name="p106131258105816"></a><a name="p106131258105816"></a>Hi3519DV500</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.6.2.2"><p id="p161320585585"><a name="p161320585585"></a><a name="p161320585585"></a>Hi3516CV610</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.6.2.3"><p id="p0317141633"><a name="p0317141633"></a><a name="p0317141633"></a>Hi3519DV500</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.6.2.4"><p id="p431720418318"><a name="p431720418318"></a><a name="p431720418318"></a>Hi3516CV610</p>
</th>
</tr>
</thead>
<tbody><tr id="row701mcpsimp"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p703mcpsimp"><a name="p703mcpsimp"></a><a name="p703mcpsimp"></a>pytorch版本的CPU或GPU</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p705mcpsimp"><a name="p705mcpsimp"></a><a name="p705mcpsimp"></a>1.10.2</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p152851222235"><a name="p152851222235"></a><a name="p152851222235"></a>2.1.0</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><div class="p" id="p14966152491015"><a name="p14966152491015"></a><a name="p14966152491015"></a>1.10.2版本pytorch，CPU或GPU安装命令：<a name="ul710mcpsimp"></a><a name="ul710mcpsimp"></a><ul id="ul710mcpsimp"><li>CPU版本安装命令：<pre class="screen" id="screen1594152820145"><a name="screen1594152820145"></a><a name="screen1594152820145"></a>python3.7.5 -m pip --trusted-host=download.pytorch.org install torch==1.10.2+cpu torchvision==0.11.3+cpu torchaudio==0.10.2 -f https://download.pytorch.org/whl/torch_stable.html</pre>
</li></ul>
<a name="ul713mcpsimp"></a><a name="ul713mcpsimp"></a><ul id="ul713mcpsimp"><li>GPU版本安装命令：<pre class="screen" id="screen955343619140"><a name="screen955343619140"></a><a name="screen955343619140"></a># CUDA 10.2:
python3.7.5 -m pip --trusted-host=download.pytorch.org install torch==1.10.2+cu102 torchvision==0.11.3+cu102 torchaudio==0.10.2 -f https://download.pytorch.org/whl/torch_stable.html
# CUDA 11.3:
python3.7.5 -m pip --trusted-host=download.pytorch.org install torch==1.10.2+cu113 torchvision==0.11.3+cu113 torchaudio==0.10.2 -f https://download.pytorch.org/whl/torch_stable.html</pre>
</li></ul>
</div>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><div class="p" id="p1413854812316"><a name="p1413854812316"></a><a name="p1413854812316"></a>2.1.0版本pytorch，CPU或GPU安装命令：<a name="ul61384481037"></a><a name="ul61384481037"></a><ul id="ul61384481037"><li>CPU版本安装命令：<pre class="screen" id="screen8138134815318"><a name="screen8138134815318"></a><a name="screen8138134815318"></a>python -m pip --trusted-host=download.pytorch.org install torch==2.1.0+cpu torchvision==0.16.0+cpu -f https://download.pytorch.org/whl/torch_stable.html</pre>
</li></ul>
<a name="ul213811481838"></a><a name="ul213811481838"></a><ul id="ul213811481838"><li>GPU版本安装命令：<pre class="screen" id="screen413913486310"><a name="screen413913486310"></a><a name="screen413913486310"></a># CUDA 12.1:
python -m pip --trusted-host=download.pytorch.org install torch==2.1.0+cu121 torchvision==0.16.0+cu121 -f https://download.pytorch.org/whl/torch_stable.html</pre>
</li></ul>
</div>
</td>
</tr>
<tr id="row723mcpsimp"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p725mcpsimp"><a name="p725mcpsimp"></a><a name="p725mcpsimp"></a>numpy</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p727mcpsimp"><a name="p727mcpsimp"></a><a name="p727mcpsimp"></a>&gt;=1.16.0</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p8285122638"><a name="p8285122638"></a><a name="p8285122638"></a>&gt;=1.16.0</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p729mcpsimp"><a name="p729mcpsimp"></a><a name="p729mcpsimp"></a>pip3.7.5 install numpy==1.16.0</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p181395485315"><a name="p181395485315"></a><a name="p181395485315"></a>pip install numpy==1.22.4</p>
</td>
</tr>
<tr id="row737mcpsimp"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p739mcpsimp"><a name="p739mcpsimp"></a><a name="p739mcpsimp"></a>protobuf</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p144841041633"><a name="p144841041633"></a><a name="p144841041633"></a>&gt;=3.13.0</p>
<p id="p741mcpsimp"><a name="p741mcpsimp"></a><a name="p741mcpsimp"></a>&lt;=3.19.0</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p328515221738"><a name="p328515221738"></a><a name="p328515221738"></a>&gt;=3.19.0</p>
<p id="p3336384504"><a name="p3336384504"></a><a name="p3336384504"></a>&lt;=3.20.3</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p743mcpsimp"><a name="p743mcpsimp"></a><a name="p743mcpsimp"></a>pip3.7.5 install protobuf==3.13.0</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p613915481434"><a name="p613915481434"></a><a name="p613915481434"></a>pip install protobuf==3.19.0</p>
</td>
</tr>
<tr id="row744mcpsimp"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p746mcpsimp"><a name="p746mcpsimp"></a><a name="p746mcpsimp"></a>ONNX</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p748mcpsimp"><a name="p748mcpsimp"></a><a name="p748mcpsimp"></a>&gt;=1.6.0</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p62855221737"><a name="p62855221737"></a><a name="p62855221737"></a>&gt;=1.12.0</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p750mcpsimp"><a name="p750mcpsimp"></a><a name="p750mcpsimp"></a>pip3.7.5 install onnx==1.6.0</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p713915481239"><a name="p713915481239"></a><a name="p713915481239"></a>pip install onnx==1.12.0</p>
</td>
</tr>
<tr id="row758mcpsimp"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p760mcpsimp"><a name="p760mcpsimp"></a><a name="p760mcpsimp"></a>interval</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p762mcpsimp"><a name="p762mcpsimp"></a><a name="p762mcpsimp"></a>1.0.0</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p527012812213"><a name="p527012812213"></a><a name="p527012812213"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p764mcpsimp"><a name="p764mcpsimp"></a><a name="p764mcpsimp"></a>pip3.7.5 install interval==1.0.0</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p397748182518"><a name="p397748182518"></a><a name="p397748182518"></a>-</p>
</td>
</tr>
<tr id="row14316131131316"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p9316153116131"><a name="p9316153116131"></a><a name="p9316153116131"></a>pyyaml</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p931653151312"><a name="p931653151312"></a><a name="p931653151312"></a>&gt;=5.4</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p1285722331"><a name="p1285722331"></a><a name="p1285722331"></a>&gt;=6.0</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p7316103118131"><a name="p7316103118131"></a><a name="p7316103118131"></a>pip3.7.5 install pyyaml==5.4</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p2076211112515"><a name="p2076211112515"></a><a name="p2076211112515"></a>pip install pyyaml==6.0</p>
</td>
</tr>
<tr id="row930194915438"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p83184916433"><a name="p83184916433"></a><a name="p83184916433"></a>scikit-learn</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p1131049134310"><a name="p1131049134310"></a><a name="p1131049134310"></a>&gt;=1.0.2</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p92851223317"><a name="p92851223317"></a><a name="p92851223317"></a>&gt;=1.0.2</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p1231154912434"><a name="p1231154912434"></a><a name="p1231154912434"></a>pip3.7.5 install scikit-learn==1.0.2</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p276611172513"><a name="p276611172513"></a><a name="p276611172513"></a>pip install scikit-learn==1.0.2</p>
</td>
</tr>
<tr id="row1739272262219"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p51201445651"><a name="p51201445651"></a><a name="p51201445651"></a>bokeh</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p2051214514227"><a name="p2051214514227"></a><a name="p2051214514227"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p1393174222211"><a name="p1393174222211"></a><a name="p1393174222211"></a>2.4.3</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p835941814248"><a name="p835941814248"></a><a name="p835941814248"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p79311242202210"><a name="p79311242202210"></a><a name="p79311242202210"></a>pip install bokeh==2.4.3</p>
</td>
</tr>
<tr id="row113121818141315"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p10312191811312"><a name="p10312191811312"></a><a name="p10312191811312"></a>pydot</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p3313151813135"><a name="p3313151813135"></a><a name="p3313151813135"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p20120194512510"><a name="p20120194512510"></a><a name="p20120194512510"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p1831319183131"><a name="p1831319183131"></a><a name="p1831319183131"></a>pip3.7.5 install pydot</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p15139748737"><a name="p15139748737"></a><a name="p15139748737"></a>pip install pydot</p>
</td>
</tr>
<tr id="row105491741134"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p45491247138"><a name="p45491247138"></a><a name="p45491247138"></a>scipy</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p955034121311"><a name="p955034121311"></a><a name="p955034121311"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p102867221534"><a name="p102867221534"></a><a name="p102867221534"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p2055014441312"><a name="p2055014441312"></a><a name="p2055014441312"></a>pip3.7.5 install scipy</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p413910481833"><a name="p413910481833"></a><a name="p413910481833"></a>pip install scipy</p>
</td>
</tr>
<tr id="row111831536924"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p31848361227"><a name="p31848361227"></a><a name="p31848361227"></a>wheel</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p1718416362212"><a name="p1718416362212"></a><a name="p1718416362212"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p161361322020"><a name="p161361322020"></a><a name="p161361322020"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p1818413369211"><a name="p1818413369211"></a><a name="p1818413369211"></a>pip3.7.5 install wheel</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p201391148139"><a name="p201391148139"></a><a name="p201391148139"></a>pip install wheel</p>
</td>
</tr>
<tr id="row1660617479405"><td class="cellrowborder" valign="top" width="7.920792079207921%" headers="mcps1.2.6.1.1 mcps1.2.6.2.1 "><p id="p1660604717404"><a name="p1660604717404"></a><a name="p1660604717404"></a>setuptools</p>
</td>
<td class="cellrowborder" valign="top" width="8.550855085508552%" headers="mcps1.2.6.1.2 mcps1.2.6.2.2 "><p id="p498104134311"><a name="p498104134311"></a><a name="p498104134311"></a>setuptools&gt;=42.0.0</p>
<p id="p129811141104317"><a name="p129811141104317"></a><a name="p129811141104317"></a>setuptools&lt;70.0.0</p>
</td>
<td class="cellrowborder" valign="top" width="8.380838083808381%" headers="mcps1.2.6.1.2 mcps1.2.6.2.3 "><p id="p5607164717403"><a name="p5607164717403"></a><a name="p5607164717403"></a>setuptools&gt;=42.0.0</p>
<p id="p44871931154119"><a name="p44871931154119"></a><a name="p44871931154119"></a>setuptools&lt;70.0.0</p>
</td>
<td class="cellrowborder" valign="top" width="37.80378037803781%" headers="mcps1.2.6.1.3 mcps1.2.6.2.4 "><p id="p26071047104012"><a name="p26071047104012"></a><a name="p26071047104012"></a>pip install setuptools==69.5.1</p>
</td>
<td class="cellrowborder" valign="top" width="37.34373437343734%" headers="mcps1.2.6.1.3 "><p id="p7607154764016"><a name="p7607154764016"></a><a name="p7607154764016"></a>pip install setuptools==69.5.1</p>
</td>
</tr>
</tbody>
</table>

##### 上传软件包<a name="ZH-CN_TOPIC_0000001496829817"></a>

以AMCT的安装用户将**amct\_pytorch**软件包上传到Linux服务器任意目录下，本示例为上传到$HOME/_amct_/目录。

获得如下内容：

**表 1**  AMCT软件包解压后内容

<a name="table770mcpsimp"></a>
<table><thead align="left"><tr id="row778mcpsimp"><th class="cellrowborder" valign="top" width="10.1010101010101%" id="mcps1.2.5.1.1"><p id="p780mcpsimp"><a name="p780mcpsimp"></a><a name="p780mcpsimp"></a>一级目录</p>
</th>
<th class="cellrowborder" valign="top" width="32.113211321132106%" id="mcps1.2.5.1.2"><p id="p782mcpsimp"><a name="p782mcpsimp"></a><a name="p782mcpsimp"></a>二级目录</p>
</th>
<th class="cellrowborder" valign="top" width="16.371637163716372%" id="mcps1.2.5.1.3"><p id="p784mcpsimp"><a name="p784mcpsimp"></a><a name="p784mcpsimp"></a>说明</p>
</th>
<th class="cellrowborder" valign="top" width="41.41414141414141%" id="mcps1.2.5.1.4"><p id="p786mcpsimp"><a name="p786mcpsimp"></a><a name="p786mcpsimp"></a>使用场景及注意事项</p>
</th>
</tr>
</thead>
<tbody><tr id="row788mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" headers="mcps1.2.5.1.1 "><p id="p790mcpsimp"><a name="p790mcpsimp"></a><a name="p790mcpsimp"></a><strong id="b791mcpsimp"><a name="b791mcpsimp"></a><a name="b791mcpsimp"></a>amct_pytorch/</strong></p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.5.1.2 mcps1.2.5.1.3 "><p id="p793mcpsimp"><a name="p793mcpsimp"></a><a name="p793mcpsimp"></a>pytorch框架AMCT目录。</p>
</td>
<td class="cellrowborder" rowspan="3" valign="top" headers="mcps1.2.5.1.4 "><a name="ul795mcpsimp"></a><a name="ul795mcpsimp"></a><ul id="ul795mcpsimp"><li><strong id="b797mcpsimp"><a name="b797mcpsimp"></a><a name="b797mcpsimp"></a>只支持部署在Ubuntu XX.XX x86_64架构服务器。</strong></li><li>量化完的模型，如果要执行推理，则需要在板端推理环境运行。</li></ul>
</td>
</tr>
<tr id="row800mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p316510341615"><a name="p316510341615"></a><a name="p316510341615"></a>Hi3519DV500：</p>
<p id="p2754154912156"><a name="p2754154912156"></a><a name="p2754154912156"></a>hotwheels_amct_pytorch-<em id="i12151155691511"><a name="i12151155691511"></a><a name="i12151155691511"></a>{version}</em>-py3-none-linux_<em id="i1215195619154"><a name="i1215195619154"></a><a name="i1215195619154"></a>{arch}</em>.tar.gz</p>
<p id="p5443165881517"><a name="p5443165881517"></a><a name="p5443165881517"></a>Hi3516CV610：</p>
<a name="ul17206171819167"></a><a name="ul17206171819167"></a><ul id="ul17206171819167"><li>hotwheels_amct_pytorch-<em id="i803mcpsimp"><a name="i803mcpsimp"></a><a name="i803mcpsimp"></a>{version}</em>-py310-none-linux_<em id="i804mcpsimp"><a name="i804mcpsimp"></a><a name="i804mcpsimp"></a>{arch}</em>.tar.gz</li><li>hotwheels_amct_pytorch-<em id="i1111443414233"><a name="i1111443414233"></a><a name="i1111443414233"></a>{version}</em>-py39-none-linux_<em id="i31146343238"><a name="i31146343238"></a><a name="i31146343238"></a>{arch}</em>.tar.gz</li></ul>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p806mcpsimp"><a name="p806mcpsimp"></a><a name="p806mcpsimp"></a>pytorch框架AMCT源码安装包。</p>
</td>
</tr>
<tr id="row807mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p809mcpsimp"><a name="p809mcpsimp"></a><a name="p809mcpsimp"></a>amct_pytorch_sample.tar.gz</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p811mcpsimp"><a name="p811mcpsimp"></a><a name="p811mcpsimp"></a>pytorch框架量化sample包。</p>
</td>
</tr>
</tbody>
</table>

其中：_\{version\}_表示AMCT具体版本号。_\{arch\}_表示linux操作系统的架构。

### 安装<a name="ZH-CN_TOPIC_0000001446670134"></a>

1.  在AMCT软件包所在目录下，执行如下命令进行源码安装。

    ```
    pipX.X.X install hotwheels_amct_pytorch-{version}-py3-none-linux_{arch}.tar.gz
    ```

    其中：_\{version\}_表示AMCT具体版本号和CUDA的版本，_\{arch\}_表示软件包支持的安装服务器具体架构形态。如果用户使用root用户安装AMCT，并且使用了--target参数，请确保--target参数指定的路径为当前用户的路径，避免指定到其他非root用户。

2.  若出现如下信息则说明工具安装成功。

    ```
    Successfully build hotwheels-amct-pytorch 
    ... 
    Successfully installed hotwheels-amct-pytorch-{version}
    ```

    用户可以在pythonX.X.X软件包所在路径下（例如：_$HOME/.local/lib/pythonX.X.X/site-packages_）查看已经安装的AMCT，例如：

    ```
    drwxr-xr-x  5 amct amct   4096 Mar 17 11:50 hotwheels/ 
    drwxr-xr-x  2 amct amct   4096 Mar 17 11:50 hotwheels_amct_pytorch-{version}.dist-info/
    ```

    其中amct\_pytorch即为AMCT所在安装目录。

### 日志级别控制<a name="ZH-CN_TOPIC_0000001496709945"></a>

AMCT量化过程中的日志信息以及日志级别，可以通过环境变量设置，本章节给出详细设置方法。其中日志包括打印在屏幕上的日志以及保存到amct\_log/amct\_pytorch.log文件中的日志。该部分环境变量为可选配置，如果不设置，则按照默认日志级别，默认级别为INFO。

-   **变量取值**

    日志打印级别通过如下两个变量设置：

    -   **AMCT\_LOG\_FILE\_LEVEL**： 控制amct\_pytorch.log日志文件的信息级别以及生成精度仿真模型时，对应量化层生成的日志文件信息级别。
    -   **AMCT\_LOG\_LEVEL**：控制屏幕输出的信息级别。

    有效取值以及含义如[表1](#zh-cn_topic_0240188730_table1332501419)所示。

**表 1**  变量取值范围

<a name="zh-cn_topic_0240188730_table1332501419"></a>
<table><thead align="left"><tr id="row854mcpsimp"><th class="cellrowborder" valign="top" width="18%" id="mcps1.2.4.1.1"><p id="p856mcpsimp"><a name="p856mcpsimp"></a><a name="p856mcpsimp"></a>信息级别</p>
</th>
<th class="cellrowborder" valign="top" width="34%" id="mcps1.2.4.1.2"><p id="p858mcpsimp"><a name="p858mcpsimp"></a><a name="p858mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="48%" id="mcps1.2.4.1.3"><p id="p860mcpsimp"><a name="p860mcpsimp"></a><a name="p860mcpsimp"></a>信息描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row862mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.4.1.1 "><p id="p864mcpsimp"><a name="p864mcpsimp"></a><a name="p864mcpsimp"></a>DEBUG</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.2 "><p id="p866mcpsimp"><a name="p866mcpsimp"></a><a name="p866mcpsimp"></a>输出DEBUG/INFO/WARNING/ERROR级别的运行信息。</p>
</td>
<td class="cellrowborder" valign="top" width="48%" headers="mcps1.2.4.1.3 "><p id="p868mcpsimp"><a name="p868mcpsimp"></a><a name="p868mcpsimp"></a>详细的流程信息，包括量化层及对应的处理阶段（融合，参数量化或者数据量化等）。</p>
<p id="p13982629216"><a name="p13982629216"></a><a name="p13982629216"></a>该模式下额外处理如下：</p>
<a name="ul1899613422010"></a><a name="ul1899613422010"></a><ul id="ul1899613422010"><li>保留tmp_model.onnx浮点模型和tmp_record.txt。</li><li>简易量化配置中指定cube算子不量化时，不会自动设置quant_enable为True，只能用于调试阶段，关闭cube算子量化，定位量化问题。</li><li>自动优化svg图的布局，但在模型较大情况下，生成svg图会变慢。</li></ul>
</td>
</tr>
<tr id="row869mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.4.1.1 "><p id="p871mcpsimp"><a name="p871mcpsimp"></a><a name="p871mcpsimp"></a>INFO</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.2 "><p id="p873mcpsimp"><a name="p873mcpsimp"></a><a name="p873mcpsimp"></a>输出INFO/WARNING/ERROR级别的运行信息。默认为INFO。</p>
</td>
<td class="cellrowborder" valign="top" width="48%" headers="mcps1.2.4.1.3 "><p id="p875mcpsimp"><a name="p875mcpsimp"></a><a name="p875mcpsimp"></a>概要的量化处理信息，包含量化的阶段等信息。</p>
</td>
</tr>
<tr id="row876mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.4.1.1 "><p id="p878mcpsimp"><a name="p878mcpsimp"></a><a name="p878mcpsimp"></a>WARNING</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.2 "><p id="p880mcpsimp"><a name="p880mcpsimp"></a><a name="p880mcpsimp"></a>输出WARNING/ERROR级别的运行信息。</p>
</td>
<td class="cellrowborder" valign="top" width="48%" headers="mcps1.2.4.1.3 "><p id="p882mcpsimp"><a name="p882mcpsimp"></a><a name="p882mcpsimp"></a>量化处理过程中的警告信息。</p>
</td>
</tr>
<tr id="row883mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.4.1.1 "><p id="p885mcpsimp"><a name="p885mcpsimp"></a><a name="p885mcpsimp"></a>ERROR</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.4.1.2 "><p id="p887mcpsimp"><a name="p887mcpsimp"></a><a name="p887mcpsimp"></a>输出ERROR级别的运行信息。</p>
</td>
<td class="cellrowborder" valign="top" width="48%" headers="mcps1.2.4.1.3 "><p id="p889mcpsimp"><a name="p889mcpsimp"></a><a name="p889mcpsimp"></a>量化处理过程中的错误信息。</p>
</td>
</tr>
</tbody>
</table>

信息级别不区分大小写，即Info、info、INFO均为有效取值。

-   **使用示例**

    如下命令只是样例，用户根据实际情况进行设置。

    -   将量化日志amct\_pytorch.log信息级别设置为INFO级别。

        export AMCT\_LOG\_FILE\_LEVEL=INFO

    -   将屏幕打印输出信息级别设置为INFO级别。

        export AMCT\_LOG\_LEVEL=INFO

## 更新AMCT<a name="ZH-CN_TOPIC_0000001447149970"></a>

建议使用最新版本的AMCT，以便获得最新功能。使用新版本之前请先参见“[卸载AMCT](#ZH-CN_TOPIC_0000001496709937)”卸载之前版本的AMCT，然后参见“[安装AMCT](#ZH-CN_TOPIC_0000001446830082)”安装最新版本。

## 卸载AMCT<a name="ZH-CN_TOPIC_0000001496709937"></a>

若用户不再使用AMCT时，可以参见该章节将其卸载。

1.  以AMCT的安装用户在Linux服务器任意目录执行如下命令进行卸载：

    ```
    pipX.X.X uninstall hotwheels-amct-pytorch
    ```

2.  出现如下信息时，输入“y”：

    ```
    Uninstalling hotwheels-amct-pytorch-{version}:  
       Would remove: 
        ...
        ...  
    Proceed (y/n)? y
    ```

    若出现如下信息则说明卸载成功：

    ```
    Successfully uninstalled hotwheels-amct-pytorch-{version} 
    ```

# 量化<a name="ZH-CN_TOPIC_0000001499515361"></a>

-   **[训练后量化](#ZH-CN_TOPIC_0000001496950009)**  

-   **[量化感知训练](#ZH-CN_TOPIC_0000001496550473)**  

-   **[自动混合精度量化](#ZH-CN_TOPIC_0000001499903969)**  

-   **[高级离线量化](#ZH-CN_TOPIC_0000001503311005)**  

-   **[量化算法](#ZH-CN_TOPIC_0000001449984124)**  

-   **[工具实现的融合功能](#ZH-CN_TOPIC_0000001446989978)**  

-   **[量化误差分析](#ZH-CN_TOPIC_0000001847125189)**  

## 训练后量化<a name="ZH-CN_TOPIC_0000001496950009"></a>

-   **[实现原理](#ZH-CN_TOPIC_0000001450463712)**  

-   **[量化示例](#ZH-CN_TOPIC_0000001496829841)**  

-   **[量化调优](#ZH-CN_TOPIC_0000001496550509)**  

### 实现原理<a name="ZH-CN_TOPIC_0000001450463712"></a>

**图 1**  训练后量化实现原理<a name="fig44212565592"></a>  
![](figures/训练后量化实现原理.png "训练后量化实现原理")

### 量化示例<a name="ZH-CN_TOPIC_0000001496829841"></a>

-   **[量化前提](#ZH-CN_TOPIC_0000001496950029)**  

-   **[量化步骤](#ZH-CN_TOPIC_0000001496550505)**  

#### 量化前提<a name="ZH-CN_TOPIC_0000001496950029"></a>

-   **[模型准备](#ZH-CN_TOPIC_0000001447149962)**  

-   **[数据集准备](#ZH-CN_TOPIC_0000001446990010)**  

-   **[校准集准备](#ZH-CN_TOPIC_0000001496550493)**  

##### 模型准备<a name="ZH-CN_TOPIC_0000001447149962"></a>

以AMCT的安装用户将需要量化的pytorch模型上传到Linux服务器任意目录下，模型初始化时指定pretrained=True时，会自动下载预训练权重，如因网络问题下载失败，请根据控制台信息手动下载，并复制到对应路径。本手册以下载的resnet50网络模型为例进行说明（sample中提供的mobilenet\_v2模型量化脚本和resnet50网络模型量化脚本一样，仅模型不同，不再介绍）。

用户准备的模型，建议先在pytorch环境中执行推理，并确保能成功运行，精度没有异常。

##### 数据集准备<a name="ZH-CN_TOPIC_0000001446990010"></a>

使用AMCT对模型完成量化后，需要对模型进行推理，以测试量化数据的精度。推理过程中需要使用和模型相匹配的数据集。

以AMCT的安装用户将和模型相匹配的数据集上传到Linux服务器任意目录下。

当前calibration的sample提供160张的images数据集，继承torch.utils.data.Dataset，读取images数据集中的image\_label.txt的图片路径和标签，自定义ImagesDataset，方便用户快速上手使用。

##### 校准集准备<a name="ZH-CN_TOPIC_0000001496550493"></a>

校准集用来产生量化参数，保证精度。

计算量化参数的过程被称为“校准\(calibration\)”。校准过程需要使用一部分测试图片来针对性计算量化参数。batch\_num\*batch\_size为量化使用的校准集图片数量，其中batch\_size为每个batch所用的图片数量该值为sample中传入的batch\_size参数，batch\_num为config.json中的量化参数默认为1。当前sample使用images dataloader的一个batch的数据作为校准集。

#### 量化步骤<a name="ZH-CN_TOPIC_0000001496550505"></a>

下面以sample包中分类网络量化脚本**resnet50\_a8w8\_ptq.py**，演示如何执行量化脚本，执行前需要额外安装一个第三方python工具包pillow，安装命令：pip install pillow。

1.  获取量化脚本。

    在量化脚本sample包**amct\_pytorch\_sample.tar.gz**所在路径下执行如下解压命令，获取量化脚本。

    ```
    tar -zxvf amct_pytorch_sample.tar.gz 
    cd sample
    ```

    其中：

    ```
    resnet50/ 
    ├── calibration
    │   ├── images
    │   │   ├── xx.jpg		# 验证集图片
    │   │   └── image_label.txt	# 验证集和标签的文本列表
    │   ├── resnet50_auto_a8w4_aptq.py	# 自动混精量化脚本
    │   ├── resnet50_a8w8_ptq.py	# calibration量化脚本
    │   └── resnet50_a8w4_aptq.py   # 权重压缩混精量化脚本
    ├── dump_layer_outputs.py 	# 保存量化模型中每一层网络的输出
    ├── eval.py		# 加载量化模型并评估模型精度
    ├── quantize_conf
    │   └── custom_quantize.yml	# 简易量化配置文件
    ├── retrain
    │   ├── a8w4
    │   │   ├── README.md
    │   │   ├── __init__.py
    │   │   ├── config
    │   │   │   ├── conf_def
    │   │   │   │   └── resnet50_custom_quantize.yml  # 简易量化配置文件
    │   │   │   ├── resnet50_a8w4.yaml  # resnet50的train.py超参(8卡高精度训练，时间20H左右，精度接近浮点)
    │   │   │   └── resnet50_a8w4_fast.yaml  # resnet50的train.py超参(单卡快速训练，时间10H左右，精度掉点0.2以内)
    │   │   ├── strategy
    │   │   │   ├── __init__.py
    │   │   │   ├── losses.py   # 损失函数
    │   │   │   ├── regularizer.py  # 正则训练策略
    │   │   │   └── scheduler.py    # 学习率调节器
    │   │   ├── train.py    # 训练脚本 
    │   │   ├── utils
    │   │   │   ├── __init__.py
    │   │   │   ├── meters.py       # 训练过程打印指标函数
    │   │   │   ├── model_util.py   # 模型工具
    │   │   │   └── prepare.py      # 预处理
    │   │   └── val.py      # 验证脚本
    │   ├── a8w8
    │   │   ├── resnet50_retrain.py		# 重训量化脚本
    │   │   └── resnet50_retrain_from_checkpoint.py	#断点重训脚本
    └── README.md
    ```

2.  执行量化。

    切换到量化脚本所在目录sample/resnet50/**calibration**，执行如下命令量化resnet50网络模型：

    ```
    pythonX.X.X resnet50_a8w8_ptq.py --benchmark
    # dump layer outputs
    pythonX.X.X ../dump_layer_outputs.py --config_file ./tmp/calibration/config.json --pt ./checkpoints/a8w8_ptq/resnet50_a8w8_ptq.pt
    # evaluate
    pythonX.X.X ../eval.py --eval_set /user/eval_set --config_file ./tmp/a8w8_ptq/config.json --pt ./checkpoints/a8w8_ptq/resnet50_a8w8_ptq.pt
    ```

    >![](public_sys-resources/icon-notice.gif) **须知：** 
    >-   默认使用sample中自带的images验证集
    >-   如果无GPU环境，直接执行上述量化命令，则使用cpu进行训练，训练速度较慢。
    >-   如果存在多个GPU，默认使用0号GPU，也可以在上述命令前面加上CUDA\_VISIBLE\_DEVICES=gpu\_index，修改gpu\_index来切换其他GPU。
    >-   暂不支持多卡量化

    **表 1**  训练后量化所用参数说明

    <a name="table2367mcpsimp"></a>
    <table><thead align="left"><tr id="row2373mcpsimp"><th class="cellrowborder" valign="top" width="42.15%" id="mcps1.2.3.1.1"><p id="p2375mcpsimp"><a name="p2375mcpsimp"></a><a name="p2375mcpsimp"></a>参数</p>
    </th>
    <th class="cellrowborder" valign="top" width="57.85%" id="mcps1.2.3.1.2"><p id="p2377mcpsimp"><a name="p2377mcpsimp"></a><a name="p2377mcpsimp"></a>说明</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row2413mcpsimp"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p2415mcpsimp"><a name="p2415mcpsimp"></a><a name="p2415mcpsimp"></a>--eval_set</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul2417mcpsimp"></a><a name="ul2417mcpsimp"></a><ul id="ul2417mcpsimp"><li>是否必填：是。</li><li>数据类型：string。</li><li>默认值：./images/image_label.txt。</li><li>参数解释：验证数据集路径，默认使用sample自带的images。</li></ul>
    </td>
    </tr>
    <tr id="row091944724812"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p191934784814"><a name="p191934784814"></a><a name="p191934784814"></a>--eval_iter</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul1845217413498"></a><a name="ul1845217413498"></a><ul id="ul1845217413498"><li>是否必填：否。</li><li>数据类型：int。</li><li>默认值：20。</li><li>参数解释：验证数据集的迭代次数。</li></ul>
    </td>
    </tr>
    <tr id="row2431mcpsimp"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p2433mcpsimp"><a name="p2433mcpsimp"></a><a name="p2433mcpsimp"></a>--batch_size</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul2435mcpsimp"></a><a name="ul2435mcpsimp"></a><ul id="ul2435mcpsimp"><li>是否必填：否。</li><li>数据类型：int。</li><li>默认值：16。</li><li>参数解释：pytorch执行一次前向推理所使用的样本数量，根据内存或显存大小酌情调整。</li></ul>
    </td>
    </tr>
    <tr id="row15284142112405"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p1828510215400"><a name="p1828510215400"></a><a name="p1828510215400"></a>--benchmark</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul534119351408"></a><a name="ul534119351408"></a><ul id="ul534119351408"><li>是否必填：否。</li><li>数据类型：bool。</li><li>默认值：False。</li><li>参数解释：迭代全量数据集进行模型推理，传入即开启。</li></ul>
    </td>
    </tr>
    <tr id="row186771558182419"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p1867785812412"><a name="p1867785812412"></a><a name="p1867785812412"></a>--config_def</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul1743910182510"></a><a name="ul1743910182510"></a><ul id="ul1743910182510"><li>是否必填：否。</li><li>数据类型：string。</li><li>参数解释：简易量化配置文件。</li></ul>
    </td>
    </tr>
    </tbody>
    </table>

    若出现如下信息，则说明量化成功：

    ```
    ==> [AMCT]: run resnet50_a8w8_ptq.py in 30s
    ```

3.  量化结果说明。

    量化成功后，在脚本的同级目录下还会生成量化配置文件等中间文件、量化日志文件以及量化结果文件：

    -   amct\_log/hotwheels.amct\_pytorch.log：量化日志文件，记录了量化过程的日志信息。
    -   checkpoints/a8w8\_ptq：训练后量化结果文件：
        -   resnet50\_a8w8\_ptq\_deploy\_model.onnx：量化后的可在SoC部署的模型文件。
        -   resnet50\_quant\_param\_record.txt：量化参数文件。
        -   resnet50\_a8w8\_ptq.pt：校准后保存下来的pytorch模型权重文件。

    -   tmp/a8w8\_ptq：临时文件
        -   config.json：描述了如何对模型中的每一层进行量化。如果量化脚本所在目录下已经存在量化配置文件，则再次调用[create\_quant\_config\_fx](#ZH-CN_TOPIC_0000001496950021)接口时，如果新生成的量化配置文件与已有的文件同名，则会覆盖已有的量化配置文件，否则生成新的量化配置文件。

            如果量化后的模型推理精度不满足要求，用户可以修改config.json文件，量化配置文件内容、修改原则以及参数解释请参见“[量化调优](#ZH-CN_TOPIC_0000001496550509)”。

        -   float.svg：用户需要量化的pytorch模型原始浮点静态图。
        -   quant.svg：用户需要量化的pytorch模型插入量化层以及融合后的静态图。

4.  如果用户需要将量化后的deploy模型，转换为适配SoC的离线模型，则请参见《MindCmd 使用指南》。

### 量化调优<a name="ZH-CN_TOPIC_0000001496550509"></a>

本章节以分类网络量化配置文件为例进行说明。

-   **[参数配置说明](#ZH-CN_TOPIC_0000001496550501)**  

-   **[参数调优说明](#ZH-CN_TOPIC_0000001446830086)**  

#### 参数配置说明<a name="ZH-CN_TOPIC_0000001496550501"></a>

如果通过create\_quant\_config\_fx接口生成的calibration\_config.json量化配置文件，推理精度不满足要求，则需要参见该章节不断调整calibration\_config.json文件中的内容，直至精度满足要求，该文件部分内容样例如下：

```
{
    "add":{
        "quant_enable":true,
        "activation_quant_params":[
            {
                "quantizer":"UlqFakeQuantize",
                "quantizer_args":{
                    "num_bits":8,
                    "fixed_min":false,
                    "observer":"IFMRObserver",
                    "batch_num":1,
                    "object_layer":"add"
                }
            },
            {
                "quantizer":"UlqFakeQuantize",
                "quantizer_args":{
                    "num_bits":8,
                    "fixed_min":false,
                    "observer":"IFMRObserver",
                    "batch_num":1,
                    "object_layer":"add"
                }
            }
        ]
    },
"conv1":{
        "quant_enable":true,
        "activation_quant_params":[
            {
                "quantizer":"UlqFakeQuantize",
                "quantizer_args":{
                    "num_bits":8,
                    "fixed_min":false,
                    "observer":"IFMRObserver",
                    "batch_num":1,
                    "object_layer":"conv1"
                }
            }
        ],
        "weight_quant_params":{
            "quantizer":"ArqWeightFakeQuantize",
            "quantizer_args":{
                "observer":"ArqObserver",
                "num_bits":8,
                "channel_wise":true
            }
        }
    },
    "fc":{
        "quant_enable":true,
        "activation_quant_params":[
            {
                "quantizer":"UlqFakeQuantize",
                "quantizer_args":{
                    "num_bits":8,
                    "fixed_min":false,
                    "observer":"IFMRObserver",
                    "batch_num":1,
                    "object_layer":"fc"
                }
            }
        ],
        "weight_quant_params":{
            "quantizer":"ArqWeightFakeQuantize",
            "quantizer_args":{
                "observer":"ArqObserver",
                "num_bits":8,
                "channel_wise":false
            }
        }
    },
}
```

配置文件中参数说明如下：

**表 1**  quant\_enable参数说明

<a name="table1401mcpsimp"></a>
<table><tbody><tr id="row1407mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.1.1"><p id="p1953589113116"><a name="p1953589113116"></a><a name="p1953589113116"></a>作用</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.1.1 "><p id="p12535159103120"><a name="p12535159103120"></a><a name="p12535159103120"></a>该层是否可量化。</p>
</td>
</tr>
<tr id="row1412mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.2.1"><p id="p7535999314"><a name="p7535999314"></a><a name="p7535999314"></a>类型</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.2.1 "><p id="p3535990312"><a name="p3535990312"></a><a name="p3535990312"></a>bool</p>
</td>
</tr>
<tr id="row1417mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.3.1"><p id="p55351897315"><a name="p55351897315"></a><a name="p55351897315"></a>取值范围</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.3.1 "><p id="p1053514919312"><a name="p1053514919312"></a><a name="p1053514919312"></a>true或false</p>
</td>
</tr>
<tr id="row1422mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.4.1"><p id="p1353516912310"><a name="p1353516912310"></a><a name="p1353516912310"></a>参数说明</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.4.1 "><p id="p175354983111"><a name="p175354983111"></a><a name="p175354983111"></a>取值为true时量化该层，取值为false时不量化该层。</p>
</td>
</tr>
<tr id="row1427mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.5.1"><p id="p05359953113"><a name="p05359953113"></a><a name="p05359953113"></a>推荐配置</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.5.1 "><p id="p8535296315"><a name="p8535296315"></a><a name="p8535296315"></a>true</p>
</td>
</tr>
<tr id="row1432mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.6.1"><p id="p753510953111"><a name="p753510953111"></a><a name="p753510953111"></a>必选或可选</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.6.1 "><p id="p145351897314"><a name="p145351897314"></a><a name="p145351897314"></a>必选</p>
</td>
</tr>
</tbody>
</table>

**表 2**  activation\_quant\_params参数说明

<a name="table1806mcpsimp"></a>
<table><tbody><tr id="row1812mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.1.1"><p id="p1814mcpsimp"><a name="p1814mcpsimp"></a><a name="p1814mcpsimp"></a>作用</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.1.1 "><p id="p1816mcpsimp"><a name="p1816mcpsimp"></a><a name="p1816mcpsimp"></a>该层数据量化的参数。</p>
</td>
</tr>
<tr id="row1817mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.2.1"><p id="p1819mcpsimp"><a name="p1819mcpsimp"></a><a name="p1819mcpsimp"></a>类型</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.2.1 "><p id="p1821mcpsimp"><a name="p1821mcpsimp"></a><a name="p1821mcpsimp"></a>object</p>
</td>
</tr>
<tr id="row1822mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.3.1"><p id="p1824mcpsimp"><a name="p1824mcpsimp"></a><a name="p1824mcpsimp"></a>取值范围</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.3.1 "><p id="p1826mcpsimp"><a name="p1826mcpsimp"></a><a name="p1826mcpsimp"></a>无</p>
</td>
</tr>
<tr id="row1827mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.4.1"><p id="p1829mcpsimp"><a name="p1829mcpsimp"></a><a name="p1829mcpsimp"></a>参数说明</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.4.1 "><p id="p1831mcpsimp"><a name="p1831mcpsimp"></a><a name="p1831mcpsimp"></a>activation_quant_params内部包含如下参数：</p>
<a name="ul1832mcpsimp"></a><a name="ul1832mcpsimp"></a><ul id="ul1832mcpsimp"><li>quantizer</li><li>quantizer_args</li></ul>
</td>
</tr>
<tr id="row1838mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.5.1"><p id="p1840mcpsimp"><a name="p1840mcpsimp"></a><a name="p1840mcpsimp"></a>推荐配置</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.5.1 "><p id="p1842mcpsimp"><a name="p1842mcpsimp"></a><a name="p1842mcpsimp"></a>无</p>
</td>
</tr>
<tr id="row1843mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.6.1"><p id="p1845mcpsimp"><a name="p1845mcpsimp"></a><a name="p1845mcpsimp"></a>必选或可选</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.6.1 "><p id="p1847mcpsimp"><a name="p1847mcpsimp"></a><a name="p1847mcpsimp"></a>可选</p>
</td>
</tr>
</tbody>
</table>

**表 3**  weight\_quant\_params参数说明

<a name="table1848mcpsimp"></a>
<table><tbody><tr id="row1854mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.1.1"><p id="p1856mcpsimp"><a name="p1856mcpsimp"></a><a name="p1856mcpsimp"></a>作用</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.1.1 "><p id="p1858mcpsimp"><a name="p1858mcpsimp"></a><a name="p1858mcpsimp"></a>该层权重量化的参数。</p>
</td>
</tr>
<tr id="row1859mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.2.1"><p id="p1861mcpsimp"><a name="p1861mcpsimp"></a><a name="p1861mcpsimp"></a>类型</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.2.1 "><p id="p1863mcpsimp"><a name="p1863mcpsimp"></a><a name="p1863mcpsimp"></a>object</p>
</td>
</tr>
<tr id="row1864mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.3.1"><p id="p1866mcpsimp"><a name="p1866mcpsimp"></a><a name="p1866mcpsimp"></a>取值范围</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.3.1 "><p id="p1868mcpsimp"><a name="p1868mcpsimp"></a><a name="p1868mcpsimp"></a>无</p>
</td>
</tr>
<tr id="row1869mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.4.1"><p id="p1871mcpsimp"><a name="p1871mcpsimp"></a><a name="p1871mcpsimp"></a>参数说明</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.4.1 "><a name="ul37691725193418"></a><a name="ul37691725193418"></a><ul id="ul37691725193418"><li>quantizer</li><li>quantizer_args</li></ul>
</td>
</tr>
<tr id="row1886mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.5.1"><p id="p1888mcpsimp"><a name="p1888mcpsimp"></a><a name="p1888mcpsimp"></a>推荐配置</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.5.1 "><p id="p1890mcpsimp"><a name="p1890mcpsimp"></a><a name="p1890mcpsimp"></a>无</p>
</td>
</tr>
<tr id="row1891mcpsimp"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.6.1"><p id="p1893mcpsimp"><a name="p1893mcpsimp"></a><a name="p1893mcpsimp"></a>必选或可选</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.6.1 "><p id="p1895mcpsimp"><a name="p1895mcpsimp"></a><a name="p1895mcpsimp"></a>可选</p>
</td>
</tr>
</tbody>
</table>

**表 4**  quantizer参数说明

<a name="table15844035812"></a>
<table><tbody><tr id="row38441031283"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.1.1"><p id="p20844143184"><a name="p20844143184"></a><a name="p20844143184"></a>作用</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.1.1 "><p id="p14844732815"><a name="p14844732815"></a><a name="p14844732815"></a><a href="#ZH-CN_TOPIC_0000001453843160">fakequant算法</a></p>
</td>
</tr>
<tr id="row28441332819"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.2.1"><p id="p38441332815"><a name="p38441332815"></a><a name="p38441332815"></a>类型</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.2.1 "><p id="p68441631988"><a name="p68441631988"></a><a name="p68441631988"></a>object</p>
</td>
</tr>
<tr id="row38444310816"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.3.1"><p id="p8844731081"><a name="p8844731081"></a><a name="p8844731081"></a>取值范围</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.3.1 "><p id="p148441837818"><a name="p148441837818"></a><a name="p148441837818"></a>无</p>
</td>
</tr>
<tr id="row16844631082"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.4.1"><p id="p184453587"><a name="p184453587"></a><a name="p184453587"></a>参数说明</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.4.1 "><p id="p14543837183"><a name="p14543837183"></a><a name="p14543837183"></a>用来量化数据和权重的量化算法</p>
</td>
</tr>
<tr id="row48454313816"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.5.1"><p id="p138451032083"><a name="p138451032083"></a><a name="p138451032083"></a>推荐配置</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.5.1 "><p id="p78451231081"><a name="p78451231081"></a><a name="p78451231081"></a>无</p>
</td>
</tr>
<tr id="row7845731286"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.6.1"><p id="p58451937812"><a name="p58451937812"></a><a name="p58451937812"></a>必选或可选</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.6.1 "><p id="p4845633815"><a name="p4845633815"></a><a name="p4845633815"></a>必选</p>
</td>
</tr>
</tbody>
</table>

**表 5**  quantizer\_args参数说明

<a name="table69946214359"></a>
<table><tbody><tr id="row099492153511"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.1.1"><p id="p39941821163518"><a name="p39941821163518"></a><a name="p39941821163518"></a>作用</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.1.1 "><p id="p199942217356"><a name="p199942217356"></a><a name="p199942217356"></a>数据量化和权重量化中的quantizer的量化参数</p>
</td>
</tr>
<tr id="row19948211354"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.2.1"><p id="p19943219355"><a name="p19943219355"></a><a name="p19943219355"></a>类型</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.2.1 "><p id="p0994202113520"><a name="p0994202113520"></a><a name="p0994202113520"></a>object</p>
</td>
</tr>
<tr id="row149942021153511"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.3.1"><p id="p299417215355"><a name="p299417215355"></a><a name="p299417215355"></a>取值范围</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.3.1 "><p id="p199416215355"><a name="p199416215355"></a><a name="p199416215355"></a>无</p>
</td>
</tr>
<tr id="row8994102113352"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.4.1"><p id="p159943216351"><a name="p159943216351"></a><a name="p159943216351"></a>参数说明</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.4.1 "><a name="ul53951940183712"></a><a name="ul53951940183712"></a><ul id="ul53951940183712"><li>num_bits</li><li>fixed_min</li><li>observer</li><li>batch_num</li><li>object_layer</li><li>channel_wise</li></ul>
</td>
</tr>
<tr id="row39943218359"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.5.1"><p id="p19994162113351"><a name="p19994162113351"></a><a name="p19994162113351"></a>推荐配置</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.5.1 "><p id="p699417219354"><a name="p699417219354"></a><a name="p699417219354"></a>无</p>
</td>
</tr>
<tr id="row999462193512"><th class="firstcol" valign="top" width="21%" id="mcps1.2.3.6.1"><p id="p199517212354"><a name="p199517212354"></a><a name="p199517212354"></a>必选或可选</p>
</th>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.2.3.6.1 "><p id="p999515215352"><a name="p999515215352"></a><a name="p999515215352"></a>必选</p>
</td>
</tr>
</tbody>
</table>

#### 参数调优说明<a name="ZH-CN_TOPIC_0000001446830086"></a>

按照calibration\_config.json文件中的默认配置进行量化，若量化后的推理精度不满足要求，则按照如下步骤调整量化配置文件中的参数。

1.  <a name="li94941111142"></a>执行**amct\_pytorch\_sample.tar.gz**包中的量化脚本，根据create\_quant\_config\_fx接口生成的默认配置进行量化。
2.  若根据[1](#li94941111142)中的默认配置进行量化后，精度满足要求，则调参结束，否则进行[3](#li1538218662119)。
3.  <a name="li1538218662119"></a>手动调整量化策略
    -   调整[IFMRObserver](#ZH-CN_TOPIC_0000001454162952)算法中的batch\_num：

        batch\_num控制量化使用数据的batch数目，可根据batch的大小以及量化需要使用的图片数量调整。通常情况下，量化过程中使用的数据样本越多，量化后精度损失越小，但过多的数据并不会带来精度的提升，反而会占用较多的内存，降低量化的速度，并可能引起内存、显存、线程资源不足等情况。因此，建议batch\_num\*batch\_size为16或32。

    -   其他的observer算法，则调整forward轮次，减少或增加。

4.  若按照[3](#li1538218662119)中的量化配置进行量化后，精度满足要求，则调参结束，否则进行[6](#li94941819148)。
5.  使用[量化误差分析](#ZH-CN_TOPIC_0000001847125189)  对模型进行单层量化敏感度分析和整体模型量化分析，根据分析报告，进行下面步骤的操作。
6.  <a name="li94941819148"></a>手动调整量化配置文件中的quant\_enable：
    -   quant\_enable可以指定该层是否量化，取值为true时量化该层，取值为false时不量化该层。通常情况下，量化层数目越少，量化后精度越高。

    -   某些层对量化比较敏感，比如说首层和尾层，量化后精度会有较大的下降，可按照精度情况调整量化层。
    -   通过配置减少量化层，比如只量化CUBE类算子，可以使用简易量化配置来指定量化某个算子或某类层或跳过量化，详细可参考[静态图简易量化配置功能说明](#ZH-CN_TOPIC_0000001515178017)。
    -   复杂的小算子封成函数wrap起来，示例参考[如何跳过整个模块量化（如: 后处理）](#ZH-CN_TOPIC_0000001678920017)。

7.  若按照[6](#li94941819148)中的量化配置进行量化后，精度满足要求，则调参结束，否则进行[8](#li349421121420)。
8.  <a name="li349421121420"></a>手动调整量化配置文件中的activation\_quant\_params和weight\_quant\_params：
    -   activation\_quant\_params中的num\_bits\(4 or 8\~12（整数类型） or 16\)控制数据量化的位宽，数据量化高精推荐使用12bit。需要注意的是，下游ATC（Advanced Tensor Compiler）中--compile\_mode参数选项也可对量化后的数据bit位宽进行指定（8/16 bit），相比较而言，AMCT activation\_quant\_params中对于位宽的指定具有更高的优先级。
    -   weight\_quant\_params中的channel\_wise控制权重量化时每个channel是否采用不同的量化因子，取值为true时，每个channel独立量化，量化因子不同；取值为false时所有channel同时量化，共享同一个量化因子。通常情况下，每个channel独立量化，量化后的精度会比较高，推荐使用。但全连接层没有channel，修改该参数不起作用。

9.  若按照[8](#li349421121420)中的量化配置进行量化后，精度满足要求，则调参结束，否则表明全网量化对精度影响很大，可以尝试[cube only 量化](#ZH-CN_TOPIC_0000002009421384)的全网8bit或全网12bit量化或8和12bit的混合量化。

    **图 1**  调参流程<a name="fig9825154214173"></a>  
    ![](figures/调参流程.png "调参流程")

## 量化感知训练<a name="ZH-CN_TOPIC_0000001496550473"></a>

-   **[实现原理](#ZH-CN_TOPIC_0000001503688253)**  

-   **[量化示例](#ZH-CN_TOPIC_0000001446989986)**  

-   **[量化调优](#ZH-CN_TOPIC_0000001446989990)**  

### 实现原理<a name="ZH-CN_TOPIC_0000001503688253"></a>

**图 1**  量化感知训练实现原理<a name="fig936695415614"></a>  
![](figures/量化感知训练实现原理.png "量化感知训练实现原理")

### 量化示例<a name="ZH-CN_TOPIC_0000001446989986"></a>

-   **[量化前提](#ZH-CN_TOPIC_0000001446670126)**  

-   **[量化步骤](#ZH-CN_TOPIC_0000001446830062)**  

#### 量化前提<a name="ZH-CN_TOPIC_0000001446670126"></a>

-   **模型准备**

    请参见“[模型准备](#ZH-CN_TOPIC_0000001447149962)”。

-   **数据集准备**

    由于进行量化感知训练需要使用大量数据对量化参数进行进一步优化，因此进行量化感知训练数据需要与模型训练数据一致。ResNet50的数据集是在ImageNet的子集ILSVRC-2012-CLS上训练而来，因此需要用户自己准备ImagenetPytorch格式的数据集（获取方式请参见[https://github.com/pytorch/examples/tree/master/imagenet](https://github.com/pytorch/examples/tree/master/imagenet)）。如果更换其他数据集，则需要自己进行数据预处理。

#### 量化步骤<a name="ZH-CN_TOPIC_0000001446830062"></a>

1.  执行resnet50网络模型的量化感知训练。

    切换到sample目录，执行如下命令。

    -   单卡量化感知训练

        ```
        CUDA_VISIBLE_DEVICES=0 pythonX.X.X resnet50_retrain.py --train_set /user/train_set --eval_set /user/eval_set --benchmark
        ```

    -   多卡量化感知训练

        ```
        CUDA_VISIBLE_DEVICES=0,1,2,3 pythonX.X.X resnet50_retrain.py --train_set /user/train_set --eval_set /user/eval_set --distributed --benchmark
        ```

        >![](public_sys-resources/icon-notice.gif) **须知：** 
        >仅支持伪量化多卡训练，仅支持DistributedDataParallel模式的多卡训练，不支持DataParallel模式的多卡训练。
        >仅量化模型可以转换成DDP模型，进行训练和推理，生成量化配置文件和量化模型时，用到的浮点模型不能转换成DDP。

    -   断点重训

        ```
        pythonX.X.X resnet50_retrain_from_checkpoint.py --config_file ./tmp/retrain/config.json --pt ./checkpoints/retrain/resnet50_retrain_last.pt --train_set /user/train_set --eval_set /user/eval_set --distributed --benchmark
        ```

    -   保存模型的每一层输出

        ```
        pythonX.X.X ../dump_layer_outputs.py --config_file ./tmp/retrain/config.json --pt ./checkpoints/retrain/resnet50_retrain_best.pt --state_dict_name quant_model_weights
        ```

    注意：train\_set和eval\_set需指定对应服务器上的数据集路径。

    上述命令只给出了常用的参数，不常用参数以及各个参数解释请参见[表1](#table144403385410)。

    **表 1**  量化感知训练所用参数说明

    <a name="table144403385410"></a>
    <table><thead align="left"><tr id="row164413382418"><th class="cellrowborder" valign="top" width="42.15%" id="mcps1.2.3.1.1"><p id="p1144193819413"><a name="p1144193819413"></a><a name="p1144193819413"></a>参数</p>
    </th>
    <th class="cellrowborder" valign="top" width="57.85%" id="mcps1.2.3.1.2"><p id="p644133814114"><a name="p644133814114"></a><a name="p644133814114"></a>说明</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row444123894116"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p444173817411"><a name="p444173817411"></a><a name="p444173817411"></a>--train_set</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul244183811417"></a><a name="ul244183811417"></a><ul id="ul244183811417"><li>是否必填：是。</li><li>数据类型：string。</li><li>参数解释：训练数据集路径。</li></ul>
    </td>
    </tr>
    <tr id="row64411738174111"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p144422382417"><a name="p144422382417"></a><a name="p144422382417"></a>--eval_set</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul124421138194113"></a><a name="ul124421138194113"></a><ul id="ul124421138194113"><li>是否必填：是。</li><li>数据类型：string。</li><li>参数解释：验证数据集路径。</li></ul>
    </td>
    </tr>
    <tr id="row1944293844112"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p94426388415"><a name="p94426388415"></a><a name="p94426388415"></a>--num_parallel_reads</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul544216386415"></a><a name="ul544216386415"></a><ul id="ul544216386415"><li>是否必填：否。</li><li>数据类型：int。</li><li>默认值：4。</li><li>参数解释：用于读取数据集的线程数，根据硬件运算能力酌情调整。</li></ul>
    </td>
    </tr>
    <tr id="row146741144504"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p196741314105014"><a name="p196741314105014"></a><a name="p196741314105014"></a>--epochs</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul939112301503"></a><a name="ul939112301503"></a><ul id="ul939112301503"><li>是否必填：否。</li><li>数据类型：int。</li><li>默认值：10。</li><li>参数解释：量化训练过程中的样本训练次数。</li></ul>
    </td>
    </tr>
    <tr id="row19442183834116"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p104421738114117"><a name="p104421738114117"></a><a name="p104421738114117"></a>--batch_size</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul2442238114115"></a><a name="ul2442238114115"></a><ul id="ul2442238114115"><li>是否必填：否。</li><li>数据类型：int。</li><li>默认值：16。</li><li>参数解释：pytorch执行一次前向推理所使用的样本数量，根据内存或显存大小酌情调整。</li></ul>
    </td>
    </tr>
    <tr id="row4442133811414"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p14443193815411"><a name="p14443193815411"></a><a name="p14443193815411"></a>--learning_rate</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul15443143814419"></a><a name="ul15443143814419"></a><ul id="ul15443143814419"><li>是否必填：否。</li><li>数据类型：float。</li><li>默认值：1e-5。</li><li>参数解释：学习率。</li></ul>
    </td>
    </tr>
    <tr id="row11443103811410"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p544313817415"><a name="p544313817415"></a><a name="p544313817415"></a>--train_iter</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul154431038194113"></a><a name="ul154431038194113"></a><ul id="ul154431038194113"><li>是否必填：否。</li><li>数据类型：int。</li><li>默认值：50。</li><li>参数解释：在每个epoch中，要运行的总迭代次数，为了展示量化过程，缩短训练时间，将train_iter设置为较小的值，train_iter的值不能超过train_set的长度。</li></ul>
    </td>
    </tr>
    <tr id="row515082955216"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p12150132995211"><a name="p12150132995211"></a><a name="p12150132995211"></a>--eval_iter</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul54211650125215"></a><a name="ul54211650125215"></a><ul id="ul54211650125215"><li>是否必填：否。</li><li>数据类型：int。</li><li>默认值：50。</li><li>参数解释：验证数据集的迭代次数。</li></ul>
    </td>
    </tr>
    <tr id="row044383811412"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p944323820413"><a name="p944323820413"></a><a name="p944323820413"></a>--print_freq</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul34431538174118"></a><a name="ul34431538174118"></a><ul id="ul34431538174118"><li>是否必填：否。</li><li>数据类型：int。</li><li>默认值：10。</li><li>参数解释：训练及测试信息的打印频率。</li></ul>
    </td>
    </tr>
    <tr id="row1744312381416"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p1344343854115"><a name="p1344343854115"></a><a name="p1344343854115"></a>--dist_url</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul7443153854111"></a><a name="ul7443153854111"></a><ul id="ul7443153854111"><li>是否必填：否。</li><li>数据类型：string。</li><li>默认值：tcp://127.0.0.1:50011。</li><li>参数解释：初始化多卡训练通信进程的方法。</li></ul>
    </td>
    </tr>
    <tr id="row2444143815411"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p2444738194111"><a name="p2444738194111"></a><a name="p2444738194111"></a>--distributed</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul1644453819416"></a><a name="ul1644453819416"></a><ul id="ul1644453819416"><li>是否必填：否。</li><li>数据类型：无。</li><li>参数解释：使用该参数表示进行多卡训练，否则不进行多卡训练。</li></ul>
    </td>
    </tr>
    <tr id="row727819834317"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p82780813432"><a name="p82780813432"></a><a name="p82780813432"></a>--benchmark</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul534119351408"></a><a name="ul534119351408"></a><ul id="ul534119351408"><li>是否必填：否。</li><li>数据类型：bool。</li><li>默认值：False。</li><li>参数解释：迭代全量数据集进行模型训练和推理，传入即开启。</li></ul>
    </td>
    </tr>
    <tr id="row147310210468"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p1867785812412"><a name="p1867785812412"></a><a name="p1867785812412"></a>--config_def</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul1743910182510"></a><a name="ul1743910182510"></a><ul id="ul1743910182510"><li>是否必填：否。</li><li>数据类型：string。</li><li>参数解释：简易量化配置文件的路径。</li></ul>
    </td>
    </tr>
    <tr id="row1294635553814"><td class="cellrowborder" valign="top" width="42.15%" headers="mcps1.2.3.1.1 "><p id="p159466558386"><a name="p159466558386"></a><a name="p159466558386"></a>--state_dict_name</p>
    </td>
    <td class="cellrowborder" valign="top" width="57.85%" headers="mcps1.2.3.1.2 "><a name="ul1078711917392"></a><a name="ul1078711917392"></a><ul id="ul1078711917392"><li>是否必填：否。</li><li>数据类型：string。</li><li>参数解释：权重文件中的权重对应的键值。</li></ul>
    </td>
    </tr>
    </tbody>
    </table>

2.  若出现如下信息，则说明执行量化感知训练成功：

    ```
    ==> AMCT run resnet50_retrain.py in 387.5s
    ```

3.  量化结果说明。

    量化成功后，在脚本的同级目录下还会生成量化配置文件等中间文件、量化日志文件以及量化结果文件：

    -   amct\_log/hotwheels.amct\_pytorch.log：量化日志文件，记录了量化过程的日志信息。
    -   checkpoints/retrain：
        -   resnet50\_retrain\_best.pt：real quant top1 最高的量化模型权重。
        -   resnet50\_retrain\_last.pt：最后一个epoch的量化模型权重。
        -   resnet50\_retrain\_last\_deploy\_model.onnx：可在SoC部署的量化模型。
        -   resnet50\_epoch\_0\_quant\_param\_record.txt：量化参数文件。

    -   tmp/retrain：临时文件
        -   config.json：描述了如何对模型中的每一层进行量化。如果量化脚本所在目录下已经存在量化配置文件，则再次调用[create\_quant\_config\_fx](#ZH-CN_TOPIC_0000001496950021)接口时，如果新生成的量化配置文件与已有的文件同名，则会覆盖已有的量化配置文件，否则生成新的量化配置文件。

            如果量化后的模型推理精度不满足要求，用户可以修改config.json文件，量化配置文件内容、修改原则以及参数解释请参见“[量化调优](#ZH-CN_TOPIC_0000001446989990)”。

        -   float.svg：用户需要量化的pytorch模型原始浮点静态图。
        -   quant.svg：用户需要量化的pytorch模型插入量化层以及融合后的静态图。
        -   results.csv：保存每一个epoch的量化模型准确率。

4.  如果用户需要将量化后的deploy模型，转换为适配SoC的离线模型，则请参见《MindCmd 使用指南》。

### 量化调优<a name="ZH-CN_TOPIC_0000001446989990"></a>

-   **[参数配置说明](#ZH-CN_TOPIC_0000001496950037)**  

-   **[参数调优说明](#ZH-CN_TOPIC_0000001503086889)**  

#### 参数配置说明<a name="ZH-CN_TOPIC_0000001496950037"></a>

如果模型微调重训后，模型不收敛或精度不达标的情况，则需要对训练超参和训练策略进行调整，或者通过减少量化层和提高量化层位宽的方式来减少量化误差，加快模型收敛。

#### 参数调优说明<a name="ZH-CN_TOPIC_0000001503086889"></a>

训练超参调整：

-   LR：降低学习率，原因在于量化后权重和激活在反向传播中引入离散误差，若学习率过大可能导致训练不稳定；使用较小学习率有助于模型平稳收敛。通常使用原始浮点模型学习率的  **1/10\~1/2**左右，范围在1e-5～1e-4左右。结合学习率调度，包括  **StepLR（多阶段衰减）**、**CosineAnnealingLR（余弦退火）**、**ReduceLROnPlateau（指标不降时衰减）**、**分组学习率（Grouped Learning Rates）**等。
-   epoch：QAT 通常是在一个训练好的浮点模型基础上进行微调，量化模型已经处于一个较优解附近，更多是“微调”，通常不需要从头训练那么多 epochs，训练太久可能会导致过拟合，一般为原浮点训练epoch的 10%\~50%，若模型的还未收敛，增加10-20%的epoch，进行断点重训。

除以上参数外，其它的训练参数和策略一般和浮点训练环境保持一致即可。

量化层调整：

-   仅量化cube算子：可以使用简易量化配置cubeonly量化方式来减少vector算子量化。
-   通过量化分析工具识别模型中对精度敏感的层。对于vector算子，在 retrain\_config.json 中关闭其量化开关；对于 cube 算子，则设置其数据位宽为高精（9\~16 bit）以提高精度。

## 自动混合精度量化<a name="ZH-CN_TOPIC_0000001499903969"></a>

-   **[量化原理](#ZH-CN_TOPIC_0000001503448501)**  

-   **[量化示例](#ZH-CN_TOPIC_0000001505788333)**  

### 量化原理<a name="ZH-CN_TOPIC_0000001503448501"></a>

**图 1**  自动混合精度后量化实现原理<a name="fig1622824511716"></a>  
![](figures/自动混合精度后量化实现原理.png "自动混合精度后量化实现原理")

AMCT提供自动混合精度量化接口[auto\_mixed\_precision\_search](#ZH-CN_TOPIC_0000001496829853)，基于自动混合精度量化配置自动生成模型量化bit位宽分配策略，保存为简易量化配置文件。

### 量化示例<a name="ZH-CN_TOPIC_0000001505788333"></a>

数据集参考[•数据集准备](#li2349mcpsimp)

```
# 自动混合精度后进行高级离线量化
pythonX.X.X resnet50_auto_a8w4_aptq.py --eval_set /user/eval_set --benchmark

# 权重压缩优先的混合精度后进行高级离线量化
pythonX.X.X resnet50_a8w4_aptq.py --eval_set /user/eval_set --benchmark

# 数据和权重4bit压缩的混合精度量化重训
在sample/resnet50/retrain/a8w4/README.md中有详细介绍
```

所用参数说明可参考  [量化步骤](#ZH-CN_TOPIC_0000001496550505)的步骤2中参数使用说明

调用示例：

```
import hotwheels.amct_pytorch as amct
model = resnet50(pretrained=True) 
model.eval() 
# Step1. 调用自动混合精度量化接口生成简易量化配置文件
CONFIG_DEFINATION = "./configs/custom_quantize.yml"
mix_precision_config = {
    'mode': 'auto'
}
amct.auto_mixed_precision_search(model, images, mix_precision_config, CONFIG_DEFINATION)
# Step2.生成量化配置文件
config_file="./configs/config.json"
amct.create_quant_config_fx(config_file, model, config_definition=CONFIG_DEFINATION)
```

## 高级离线量化<a name="ZH-CN_TOPIC_0000001503311005"></a>

-   **[量化原理](#ZH-CN_TOPIC_0000001453968466)**  

-   **[量化示例](#ZH-CN_TOPIC_0000001455708806)**  

-   **[量化调优](#ZH-CN_TOPIC_0000001631262544)**  

### 量化原理<a name="ZH-CN_TOPIC_0000001453968466"></a>

**图 1**  自动混精+高级离线量化实现原理<a name="fig12883239816"></a>  
![](figures/自动混精+高级离线量化实现原理.png "自动混精+高级离线量化实现原理")

-   AMCT提供APTQ（AdvancedPostTrainingQuantizer高级离线量化）方法，相比传统基于统计的训练后量化方法，通过使用更多的无标注量化图片，和更智能的优化调整量化相关的参数，获得比传统统计方法更高的量化精度。但APTQ比传统PTQ耗时更长，推荐使用GPU资源来减少量化耗时。
-   APTQ可结合MPQ（自动混合精度）一起使用， MPQ决策某些权重做4比特压缩。APTQ负责量化相关参数的优化和调整。在权重压缩场景，在精度损失可接受的条件下， 通过混入更多的权重4比特，来达到比8比特更低的权重压缩率。APTQ使用的是AdvancedPostTrainingQuantizer.optimize\(\) 接口进行推理。
-   为了更好的控制优化过程，APTQ有一系列相关的超参。在一般情形，这些超参不需要过多修改。在某些精度损失异常的场景，可以通过调整超参来定位和尝试解决问题。

具体流程可参考[图1](#fig12883239816)。

### 量化示例<a name="ZH-CN_TOPIC_0000001455708806"></a>

```
# 量化脚本命令参考[量化示例](#ZH-CN_TOPIC_0000001505788333)目前训练后量化推荐混精和高级离线量化一起使用，量化重训暂不支持高级离线量化。
```

所用参数说明可参考  [量化步骤](#ZH-CN_TOPIC_0000001496550505)的步骤2中参数使用说明

若出现如下信息，则说明开始进行高级离线量化

Start aptq inference ...

Step1 Quantized progress: ▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋

Step2 Quantized progress: ▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋▋

End aptq inference.

高级离线量化所需时间与模型复杂度和迭代次数相关，resnet50\_a8w8\_ptq.py 中设置的高级离线量化迭代次数为默认值20000次，可参考  [AdvancedPostTrainingQuantizer](#ZH-CN_TOPIC_0000001447329098)里的参数配置和说明。

调用示例：

```
import hotwheels.amct_pytorch as amct
model = resnet50(pretrained=True) 
model.eval() 
# Step1. 调用自动混合精度量化接口生成简易量化配置文件
CONFIG_DEFINATION = "./configs/custom_quantize.yml"
mix_precision_config = {
    'mode': 'auto'
}
amct.auto_mixed_precision_search(model, images, mix_precision_config, CONFIG_DEFINATION)
# Step2.生成量化配置文件
config_file="./configs/config.json"
amct.create_quant_config_fx(config_file, model, config_definition=CONFIG_DEFINATION)
# Step3.生成量化模型
quantized_model = amct.create_quant_model_fx(config_file, model)
# Step4. 使用aptq高级离线量化进行推理，默认迭代次数为20000
aptq_quantizer = amct.AdvancedPostTrainingQuantizer()
# 快速验证APTQ的功能
# aptq_quantizer.config.a_iters=1
# 下面行的代码的iters值设为1
quant_model = aptq_quantizer.optimize(quantized_model, inputs, iters=20000)
# Step5. 保存量化模型
amct.save_quant_model_fx(quant_model, save_path, input_data)
```

>![](public_sys-resources/icon-caution.gif) **注意：** 
>由于学习过程存在随机性，在同样的数据下结果可能存在精度抖动，下面以混合精度auto模式进行高级离线量化为例：
>-   yolov5s 网络在混合精度auto模式下进行高级离线量化，相同的数据下，精度在0.1\~0.2%以内符合预期，用户遇到该问题，可进行多次尝试，选取最好的结果。
>-   mobilenetv2网络在混合精度auto模式下进行高级离线量化，相同的数据下，精度在0.5%以内符合预期，用户遇到该问题，可进行多次尝试，选取最好的结果。

### 量化调优<a name="ZH-CN_TOPIC_0000001631262544"></a>

为了更好的控制优化过程，APTQ提供相关参数配置，在一般情形，这些超参不需要过多修改。在某些精度损失异常的场景，可以通过调整超参来定位和尝试解决问题。

-   **[参数配置说明](#ZH-CN_TOPIC_0000001680182561)**  

-   **[参数调优说明](#ZH-CN_TOPIC_0000001680062297)**  

#### 参数配置说明<a name="ZH-CN_TOPIC_0000001680182561"></a>

**表 1**  APTQ Config参数配置说明

<a name="table3495mcpsimp"></a>
<table><thead align="left"><tr id="row3502mcpsimp"><th class="cellrowborder" valign="top" width="12.53%" id="mcps1.2.6.1.1"><p id="p3504mcpsimp"><a name="p3504mcpsimp"></a><a name="p3504mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="46.72%" id="mcps1.2.6.1.2"><p id="p3508mcpsimp"><a name="p3508mcpsimp"></a><a name="p3508mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="11.709999999999999%" id="mcps1.2.6.1.3"><p id="p591612291337"><a name="p591612291337"></a><a name="p591612291337"></a>类型</p>
</th>
<th class="cellrowborder" valign="top" width="17.990000000000002%" id="mcps1.2.6.1.4"><p id="p418115651115"><a name="p418115651115"></a><a name="p418115651115"></a>默认值</p>
</th>
<th class="cellrowborder" valign="top" width="11.05%" id="mcps1.2.6.1.5"><p id="p3222025113111"><a name="p3222025113111"></a><a name="p3222025113111"></a>是否必填</p>
</th>
</tr>
</thead>
<tbody><tr id="row516616459193"><td class="cellrowborder" valign="top" width="12.53%" headers="mcps1.2.6.1.1 "><p id="p416764541915"><a name="p416764541915"></a><a name="p416764541915"></a>version</p>
</td>
<td class="cellrowborder" valign="top" width="46.72%" headers="mcps1.2.6.1.2 "><p id="p11167144520192"><a name="p11167144520192"></a><a name="p11167144520192"></a>APTQ方案选择，可输入的值为 standard 和 aggressive</p>
</td>
<td class="cellrowborder" valign="top" width="11.709999999999999%" headers="mcps1.2.6.1.3 "><p id="p691502903316"><a name="p691502903316"></a><a name="p691502903316"></a>string</p>
</td>
<td class="cellrowborder" valign="top" width="17.990000000000002%" headers="mcps1.2.6.1.4 "><p id="p8167144531914"><a name="p8167144531914"></a><a name="p8167144531914"></a>默认值为standard</p>
</td>
<td class="cellrowborder" valign="top" width="11.05%" headers="mcps1.2.6.1.5 "><p id="p7222625103119"><a name="p7222625103119"></a><a name="p7222625103119"></a>否</p>
</td>
</tr>
<tr id="row3512mcpsimp"><td class="cellrowborder" valign="top" width="12.53%" headers="mcps1.2.6.1.1 "><p id="p1333451412560"><a name="p1333451412560"></a><a name="p1333451412560"></a>iters</p>
</td>
<td class="cellrowborder" valign="top" width="46.72%" headers="mcps1.2.6.1.2 "><p id="p452533711570"><a name="p452533711570"></a><a name="p452533711570"></a>权重量化阶段迭代次数</p>
</td>
<td class="cellrowborder" valign="top" width="11.709999999999999%" headers="mcps1.2.6.1.3 "><p id="p2091452953319"><a name="p2091452953319"></a><a name="p2091452953319"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="17.990000000000002%" headers="mcps1.2.6.1.4 "><p id="p1060418616122"><a name="p1060418616122"></a><a name="p1060418616122"></a>默认20000</p>
</td>
<td class="cellrowborder" valign="top" width="11.05%" headers="mcps1.2.6.1.5 "><p id="p422212253313"><a name="p422212253313"></a><a name="p422212253313"></a>否</p>
</td>
</tr>
<tr id="row3521mcpsimp"><td class="cellrowborder" valign="top" width="12.53%" headers="mcps1.2.6.1.1 "><p id="p54572718588"><a name="p54572718588"></a><a name="p54572718588"></a>a_iters</p>
</td>
<td class="cellrowborder" valign="top" width="46.72%" headers="mcps1.2.6.1.2 "><p id="p135241037125719"><a name="p135241037125719"></a><a name="p135241037125719"></a>数据量化阶段迭代次数</p>
</td>
<td class="cellrowborder" valign="top" width="11.709999999999999%" headers="mcps1.2.6.1.3 "><p id="p6913162993310"><a name="p6913162993310"></a><a name="p6913162993310"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="17.990000000000002%" headers="mcps1.2.6.1.4 "><p id="p13651796127"><a name="p13651796127"></a><a name="p13651796127"></a>默认2000</p>
</td>
<td class="cellrowborder" valign="top" width="11.05%" headers="mcps1.2.6.1.5 "><p id="p82226251312"><a name="p82226251312"></a><a name="p82226251312"></a>否</p>
</td>
</tr>
<tr id="row1929182405617"><td class="cellrowborder" valign="top" width="12.53%" headers="mcps1.2.6.1.1 "><p id="p52952485610"><a name="p52952485610"></a><a name="p52952485610"></a>batch_size</p>
</td>
<td class="cellrowborder" valign="top" width="46.72%" headers="mcps1.2.6.1.2 "><p id="p476885225516"><a name="p476885225516"></a><a name="p476885225516"></a>APTQ过程中使用batch的大小，当出现Out of Memory场景时可调整</p>
</td>
<td class="cellrowborder" valign="top" width="11.709999999999999%" headers="mcps1.2.6.1.3 "><p id="p14912162993319"><a name="p14912162993319"></a><a name="p14912162993319"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="17.990000000000002%" headers="mcps1.2.6.1.4 "><p id="p18784121091210"><a name="p18784121091210"></a><a name="p18784121091210"></a>默认32</p>
</td>
<td class="cellrowborder" valign="top" width="11.05%" headers="mcps1.2.6.1.5 "><p id="p1822213252317"><a name="p1822213252317"></a><a name="p1822213252317"></a>否</p>
</td>
</tr>
<tr id="row3530mcpsimp"><td class="cellrowborder" valign="top" width="12.53%" headers="mcps1.2.6.1.1 "><p id="p239916147589"><a name="p239916147589"></a><a name="p239916147589"></a>act_lr</p>
</td>
<td class="cellrowborder" valign="top" width="46.72%" headers="mcps1.2.6.1.2 "><p id="p7522437145712"><a name="p7522437145712"></a><a name="p7522437145712"></a>数据量化阶段学习率</p>
</td>
<td class="cellrowborder" valign="top" width="11.709999999999999%" headers="mcps1.2.6.1.3 "><p id="p1091162910338"><a name="p1091162910338"></a><a name="p1091162910338"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="17.990000000000002%" headers="mcps1.2.6.1.4 "><p id="p41835618118"><a name="p41835618118"></a><a name="p41835618118"></a>默认1e-4</p>
</td>
<td class="cellrowborder" valign="top" width="11.05%" headers="mcps1.2.6.1.5 "><p id="p18222152519316"><a name="p18222152519316"></a><a name="p18222152519316"></a>否</p>
</td>
</tr>
<tr id="row2768195218559"><td class="cellrowborder" valign="top" width="12.53%" headers="mcps1.2.6.1.1 "><p id="p2768125211557"><a name="p2768125211557"></a><a name="p2768125211557"></a>w_lr</p>
</td>
<td class="cellrowborder" valign="top" width="46.72%" headers="mcps1.2.6.1.2 "><p id="p17331041183513"><a name="p17331041183513"></a><a name="p17331041183513"></a>权重量化阶段学习率</p>
</td>
<td class="cellrowborder" valign="top" width="11.709999999999999%" headers="mcps1.2.6.1.3 "><p id="p4911929193312"><a name="p4911929193312"></a><a name="p4911929193312"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="17.990000000000002%" headers="mcps1.2.6.1.4 "><p id="p9499161991216"><a name="p9499161991216"></a><a name="p9499161991216"></a>默认1e-2</p>
</td>
<td class="cellrowborder" valign="top" width="11.05%" headers="mcps1.2.6.1.5 "><p id="p9222152512314"><a name="p9222152512314"></a><a name="p9222152512314"></a>否</p>
</td>
</tr>
<tr id="row196267583555"><td class="cellrowborder" valign="top" width="12.53%" headers="mcps1.2.6.1.1 "><p id="p0627658185520"><a name="p0627658185520"></a><a name="p0627658185520"></a>skip_8bit_learning</p>
</td>
<td class="cellrowborder" valign="top" width="46.72%" headers="mcps1.2.6.1.2 "><p id="p1627105816555"><a name="p1627105816555"></a><a name="p1627105816555"></a>是否跳过w8的量化参数学习</p>
</td>
<td class="cellrowborder" valign="top" width="11.709999999999999%" headers="mcps1.2.6.1.3 "><p id="p1291012299332"><a name="p1291012299332"></a><a name="p1291012299332"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="17.990000000000002%" headers="mcps1.2.6.1.4 "><p id="p518155621115"><a name="p518155621115"></a><a name="p518155621115"></a>默认为True</p>
</td>
<td class="cellrowborder" valign="top" width="11.05%" headers="mcps1.2.6.1.5 "><p id="p1022282513113"><a name="p1022282513113"></a><a name="p1022282513113"></a>否</p>
</td>
</tr>
<tr id="row184932813238"><td class="cellrowborder" valign="top" width="12.53%" headers="mcps1.2.6.1.1 "><p id="p684932816238"><a name="p684932816238"></a><a name="p684932816238"></a>train_bn_param</p>
</td>
<td class="cellrowborder" valign="top" width="46.72%" headers="mcps1.2.6.1.2 "><p id="p15849628122310"><a name="p15849628122310"></a><a name="p15849628122310"></a>是否调整batch norm参数</p>
</td>
<td class="cellrowborder" valign="top" width="11.709999999999999%" headers="mcps1.2.6.1.3 "><p id="p488762920338"><a name="p488762920338"></a><a name="p488762920338"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="17.990000000000002%" headers="mcps1.2.6.1.4 "><p id="p38501289238"><a name="p38501289238"></a><a name="p38501289238"></a>默认为False</p>
</td>
<td class="cellrowborder" valign="top" width="11.05%" headers="mcps1.2.6.1.5 "><p id="p16222112510318"><a name="p16222112510318"></a><a name="p16222112510318"></a>否</p>
</td>
</tr>
<tr id="row4528176191916"><td class="cellrowborder" valign="top" width="12.53%" headers="mcps1.2.6.1.1 "><p id="p17528263197"><a name="p17528263197"></a><a name="p17528263197"></a>fuse_bn</p>
</td>
<td class="cellrowborder" valign="top" width="46.72%" headers="mcps1.2.6.1.2 "><p id="p65284615190"><a name="p65284615190"></a><a name="p65284615190"></a>是否对conv和bn融合</p>
</td>
<td class="cellrowborder" valign="top" width="11.709999999999999%" headers="mcps1.2.6.1.3 "><p id="p14528568198"><a name="p14528568198"></a><a name="p14528568198"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="17.990000000000002%" headers="mcps1.2.6.1.4 "><p id="p85288621919"><a name="p85288621919"></a><a name="p85288621919"></a>默认为True</p>
</td>
<td class="cellrowborder" valign="top" width="11.05%" headers="mcps1.2.6.1.5 "><p id="p142221425193111"><a name="p142221425193111"></a><a name="p142221425193111"></a>否</p>
</td>
</tr>
</tbody>
</table>

Config参数使用方式：

以修改APTQ config的batch\_size 为示例：

```
aptq_quantizer = amct.AdvancedPostTrainingQuantizer()
# 设置batch_size 为16
aptq_quantizer.config.batch_size = 16
optimized_model= aptq_quantizer.optimize(model: torch.fx.GraphModule, inputs, iters：int, keep_gpu: boolean)
```

#### 参数调优说明<a name="ZH-CN_TOPIC_0000001680062297"></a>

APTQ精度分析流程：

1.  检查操作流程是否正确， 记录下使用接口信息
    1.  检查输入数据inputs

        数据里面是否图片数目过少？小于500会有精度下降的风险。

        数据是否最接近实际场景，有没有shuffle保证采样均匀，数据是否符合模型的格式，是否做了归一化处理。

    2.  检查iters

        iters设置是否在1w到2w以内，迭代次数小于1w有精度下降的风险。

    3.  检查log日志

        查看log，是否出现异常warning日志，如初始化值不合理，Loss没有下降等情况，如果没有warning，建议打开debug级别日志。

        将屏幕打印输出信息或者保存日志级别设置为DEBUG级别

        export AMCT\_LOG\_LEVEL=DEBUG

        export AMCT\_LOG\_FILE\_LEVEL=DEBUG

2.  检查掉点的比特设置
    1.  分别对模型只做权重量化和数据量化， 分析在哪个阶段掉点。
    2.  数据量化掉点，可尝试使用激进版本调整，具体可参考[APTQ调参流程的步骤1](#li105159121109)。
    3.  权重掉点， 可以将skip\_8bit\_learning设置为False，进行学习调整，具体可参考[APTQ调参流程的步骤2](#li25157121809)。

APTQ调参流程：

1.  <a name="li105159121109"></a>方案选择
    -   标准（standard）适用于AUTO模式，权重压缩优先模式以及数据全8bit掉点少的场景。
    -   激进（aggressive）适用于数据全8bit存在掉点， 或者数据4bit和权重4bit掉点严重的情况，可以尝试激进方案。

2.  <a name="li25157121809"></a>权重量化阶段涉及的调参建议
    -   iters：迭代次数， 默认值2w，一般不小于1w。否则存在精度风险。
    -   w\_lr: 学习率。默认为1e-2。
    -   skip\_8bit\_learning:是否跳过数据8bit和权重8bit的学习，默认为True。设置False后，时间会变长，但有可能会获得更高精度。
    -   batch\_size：如果有报oom的warn或者错误， 建议减小batch\_size， 否则将大幅增加优化所需时间。

3.  数据量化阶段涉及的调参建议
    -   a\_iters： 迭代次数，默认2000，图片数少时，可适量减少迭代次数，减小过拟合风险。
    -   act\_lr: 学习率，默认1e-4，如果损失不下降，必须修改学习率直到loss能够下降。
    -   batch\_size：如果有oom的warning或者error，建议减小batch size。

4.  分类任务模型的调参建议
    -   fuse\_bn 和 train\_bn\_param ：在数据4bit和权重4bit掉点严重的场景下，可将fuse\_bn设置为False，train\_bn\_param设置为True。

>![](public_sys-resources/icon-note.gif) **说明：** 
>高级离线量化暂无对transformer结构做优化，有transformer量化掉点问题，建议走QAT。

## 量化算法<a name="ZH-CN_TOPIC_0000001449984124"></a>

本章节介绍的observer算法和fakequant算法，继承了torch官方量化算法。observer对应量化过程中的calibration场景，fakequant算法对应量化过程中模型训练和推理场景。

-   **[observer算法](#ZH-CN_TOPIC_0000001454322764)**  

-   **[fakequant算法](#ZH-CN_TOPIC_0000001453843160)**  

-   **[自定义量化算法](#ZH-CN_TOPIC_0000001447502752)**  

### observer算法<a name="ZH-CN_TOPIC_0000001454322764"></a>

Hi3516CV610不支持SnqObserver算法。

-   **[IFMRObserver](#ZH-CN_TOPIC_0000001454162952)**  

-   **[ArqObserver](#ZH-CN_TOPIC_0000001504162781)**  

-   **[LuqMseObserver](#ZH-CN_TOPIC_0000001453843276)**  

-   **[SnqObserver](#ZH-CN_TOPIC_0000001947911468)**  

-   **[BrentoObserver](#ZH-CN_TOPIC_0000001582838126)**  

-   **[BruthSearchObserver](#ZH-CN_TOPIC_0000001582359018)**  

-   **[QuantileObserver](#ZH-CN_TOPIC_0000001582518810)**  

-   **[OCTAVObserver](#ZH-CN_TOPIC_0000001632438729)**  

#### IFMRObserver<a name="ZH-CN_TOPIC_0000001454162952"></a>

作用：统计权重和数据的max、min、scale和zero\_point。

**表 1**  IFMRObserver

<a name="table15727125775212"></a>
<table><thead align="left"><tr id="row12727185725214"><th class="cellrowborder" valign="top" width="13.871387138713873%" id="mcps1.2.7.1.1"><p id="p81231110164419"><a name="p81231110164419"></a><a name="p81231110164419"></a><strong id="b187281457105218"><a name="b187281457105218"></a><a name="b187281457105218"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="53.71537153715372%" id="mcps1.2.7.1.2"><p id="p8728175745215"><a name="p8728175745215"></a><a name="p8728175745215"></a><strong id="b1072835715217"><a name="b1072835715217"></a><a name="b1072835715217"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="6.580658065806581%" id="mcps1.2.7.1.3"><p id="p372813573525"><a name="p372813573525"></a><a name="p372813573525"></a><strong id="b772816573522"><a name="b772816573522"></a><a name="b772816573522"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="7.010701070107012%" id="mcps1.2.7.1.4"><p id="p97281857135220"><a name="p97281857135220"></a><a name="p97281857135220"></a><strong id="b572825713521"><a name="b572825713521"></a><a name="b572825713521"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="12.651265126512653%" id="mcps1.2.7.1.5"><p id="p1772819575524"><a name="p1772819575524"></a><a name="p1772819575524"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="6.170617061706171%" id="mcps1.2.7.1.6"><p id="p1072865785217"><a name="p1072865785217"></a><a name="p1072865785217"></a><strong id="b9728125710521"><a name="b9728125710521"></a><a name="b9728125710521"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1728157105219"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p1572813574525"><a name="p1572813574525"></a><a name="p1572813574525"></a>object_layer</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><p id="p272815715212"><a name="p272815715212"></a><a name="p272815715212"></a>节点层名</p>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p87283578524"><a name="p87283578524"></a><a name="p87283578524"></a>string</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p19728857205218"><a name="p19728857205218"></a><a name="p19728857205218"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p57285573524"><a name="p57285573524"></a><a name="p57285573524"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p1072817575522"><a name="p1072817575522"></a><a name="p1072817575522"></a>否</p>
</td>
</tr>
<tr id="row10728957185215"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p272817576529"><a name="p272817576529"></a><a name="p272817576529"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><p id="p17281457165214"><a name="p17281457165214"></a><a name="p17281457165214"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p772865775213"><a name="p772865775213"></a><a name="p772865775213"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p8728125714521"><a name="p8728125714521"></a><a name="p8728125714521"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p127291357165214"><a name="p127291357165214"></a><a name="p127291357165214"></a>4、[8~16]整数</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p6729857165214"><a name="p6729857165214"></a><a name="p6729857165214"></a>否</p>
</td>
</tr>
<tr id="row77291457135218"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p37291557125213"><a name="p37291557125213"></a><a name="p37291557125213"></a>batch_num</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><p id="p16729145711521"><a name="p16729145711521"></a><a name="p16729145711521"></a>如果不配置，则使用默认值1</p>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p1972945713526"><a name="p1972945713526"></a><a name="p1972945713526"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p1872955795211"><a name="p1872955795211"></a><a name="p1872955795211"></a>2</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p177291257175213"><a name="p177291257175213"></a><a name="p177291257175213"></a>大于0</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p672914578523"><a name="p672914578523"></a><a name="p672914578523"></a>否</p>
</td>
</tr>
<tr id="row4729857135212"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p11729657115212"><a name="p11729657115212"></a><a name="p11729657115212"></a>with_offset</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><p id="p13729257115213"><a name="p13729257115213"></a><a name="p13729257115213"></a>是否使用偏移</p>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p12729165715211"><a name="p12729165715211"></a><a name="p12729165715211"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p1672912573528"><a name="p1672912573528"></a><a name="p1672912573528"></a>True</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p572915576523"><a name="p572915576523"></a><a name="p572915576523"></a>True、False</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p67293571529"><a name="p67293571529"></a><a name="p67293571529"></a>否</p>
</td>
</tr>
<tr id="row197291057195219"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p18729175735211"><a name="p18729175735211"></a><a name="p18729175735211"></a>max_percentile</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><p id="p16729057105216"><a name="p16729057105216"></a><a name="p16729057105216"></a>在从大到小排序的一组数中，决定取第多少大的数，比如有100个数，1.0表示取第100-100*1.0=0，对应的就是第一个大的数。</p>
<p id="p15729115725219"><a name="p15729115725219"></a><a name="p15729115725219"></a>对待量化的数据做截断处理时，该值越大，说明截断的上边界越接近待量化数据的最大值。</p>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p19730145718524"><a name="p19730145718524"></a><a name="p19730145718524"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p97301857145213"><a name="p97301857145213"></a><a name="p97301857145213"></a>0.999999</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p197309573525"><a name="p197309573525"></a><a name="p197309573525"></a>（0.5,1.0]</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p1373025710527"><a name="p1373025710527"></a><a name="p1373025710527"></a>否</p>
</td>
</tr>
<tr id="row6730125716523"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p273085725218"><a name="p273085725218"></a><a name="p273085725218"></a>min_percentile</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><p id="p5730115755218"><a name="p5730115755218"></a><a name="p5730115755218"></a>在从小到大排序的一组数中，决定取第多少小的数，比如有100个数，1.0表示取第100-100*1.0=0，对应的就是第一个小的数。</p>
<p id="p37306571527"><a name="p37306571527"></a><a name="p37306571527"></a>对待量化的数据做截断处理时，该值越大，说明截断的下边界越接近待量化数据的最小值。</p>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p7730165711520"><a name="p7730165711520"></a><a name="p7730165711520"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p20730957185214"><a name="p20730957185214"></a><a name="p20730957185214"></a>0.999999</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p197301157195212"><a name="p197301157195212"></a><a name="p197301157195212"></a>（0.5,1.0]</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p1073017573528"><a name="p1073017573528"></a><a name="p1073017573528"></a>否</p>
</td>
</tr>
<tr id="row2730195715529"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p67301257165210"><a name="p67301257165210"></a><a name="p67301257165210"></a>search_start</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><p id="p1473095725213"><a name="p1473095725213"></a><a name="p1473095725213"></a>控制量化因子的搜索开始的点</p>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p9730357155214"><a name="p9730357155214"></a><a name="p9730357155214"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p16730857145210"><a name="p16730857145210"></a><a name="p16730857145210"></a>0.7</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p2730165711522"><a name="p2730165711522"></a><a name="p2730165711522"></a>[0.7,1.3]</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p1373020576529"><a name="p1373020576529"></a><a name="p1373020576529"></a>否</p>
</td>
</tr>
<tr id="row07309578527"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p97311157115213"><a name="p97311157115213"></a><a name="p97311157115213"></a>search_end</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><p id="p5731357185218"><a name="p5731357185218"></a><a name="p5731357185218"></a>控制量化因子的搜索结束的点</p>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p147319579525"><a name="p147319579525"></a><a name="p147319579525"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p87313573521"><a name="p87313573521"></a><a name="p87313573521"></a>1.3</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p7731145755214"><a name="p7731145755214"></a><a name="p7731145755214"></a>[0.7,1.3]</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p1173125765210"><a name="p1173125765210"></a><a name="p1173125765210"></a>否</p>
</td>
</tr>
<tr id="row8731105755216"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p37311257165218"><a name="p37311257165218"></a><a name="p37311257165218"></a>search_step</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><p id="p117311057105212"><a name="p117311057105212"></a><a name="p117311057105212"></a>控制截断的上边界的浮动范围步长，值越小，浮动步长越小。</p>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p1731557115210"><a name="p1731557115210"></a><a name="p1731557115210"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p1973185716527"><a name="p1973185716527"></a><a name="p1973185716527"></a>0.01</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p3731155705214"><a name="p3731155705214"></a><a name="p3731155705214"></a>(0,  (search_end-search_start)]</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p373110577524"><a name="p373110577524"></a><a name="p373110577524"></a>否</p>
</td>
</tr>
</tbody>
</table>

#### ArqObserver<a name="ZH-CN_TOPIC_0000001504162781"></a>

作用：为ARQ算法定制的算法。

**表 1**  ArqObserver

<a name="table15727125775212"></a>
<table><thead align="left"><tr id="row12727185725214"><th class="cellrowborder" valign="top" width="13.871387138713873%" id="mcps1.2.7.1.1"><p id="p1072765765212"><a name="p1072765765212"></a><a name="p1072765765212"></a><strong id="b187281457105218"><a name="b187281457105218"></a><a name="b187281457105218"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="53.71537153715372%" id="mcps1.2.7.1.2"><p id="p8728175745215"><a name="p8728175745215"></a><a name="p8728175745215"></a><strong id="b1072835715217"><a name="b1072835715217"></a><a name="b1072835715217"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="6.580658065806581%" id="mcps1.2.7.1.3"><p id="p372813573525"><a name="p372813573525"></a><a name="p372813573525"></a><strong id="b772816573522"><a name="b772816573522"></a><a name="b772816573522"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="7.010701070107012%" id="mcps1.2.7.1.4"><p id="p97281857135220"><a name="p97281857135220"></a><a name="p97281857135220"></a><strong id="b572825713521"><a name="b572825713521"></a><a name="b572825713521"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="12.651265126512653%" id="mcps1.2.7.1.5"><p id="p1772819575524"><a name="p1772819575524"></a><a name="p1772819575524"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="6.170617061706171%" id="mcps1.2.7.1.6"><p id="p1072865785217"><a name="p1072865785217"></a><a name="p1072865785217"></a><strong id="b9728125710521"><a name="b9728125710521"></a><a name="b9728125710521"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1728157105219"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p1883713385583"><a name="p1883713385583"></a><a name="p1883713385583"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><p id="p367775945818"><a name="p367775945818"></a><a name="p367775945818"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p02463141598"><a name="p02463141598"></a><a name="p02463141598"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p13246214155916"><a name="p13246214155916"></a><a name="p13246214155916"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p1246181420594"><a name="p1246181420594"></a><a name="p1246181420594"></a>4、8</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p7246151415919"><a name="p7246151415919"></a><a name="p7246151415919"></a>否</p>
</td>
</tr>
<tr id="row425813412587"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p1783863814584"><a name="p1783863814584"></a><a name="p1783863814584"></a>channel_wise</p>
</td>
<td class="cellrowborder" valign="top" width="53.71537153715372%" headers="mcps1.2.7.1.2 "><a name="ul5677155955818"></a><a name="ul5677155955818"></a><ul id="ul5677155955818"><li>取值为true时，每个channel独立量化，量化因子不同。</li><li>取值为false时，所有channel同时量化，共享同一个量化因子。</li></ul>
</td>
<td class="cellrowborder" valign="top" width="6.580658065806581%" headers="mcps1.2.7.1.3 "><p id="p42465149591"><a name="p42465149591"></a><a name="p42465149591"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="7.010701070107012%" headers="mcps1.2.7.1.4 "><p id="p19246201425912"><a name="p19246201425912"></a><a name="p19246201425912"></a>True</p>
</td>
<td class="cellrowborder" valign="top" width="12.651265126512653%" headers="mcps1.2.7.1.5 "><p id="p8246614175917"><a name="p8246614175917"></a><a name="p8246614175917"></a>True、false</p>
</td>
<td class="cellrowborder" valign="top" width="6.170617061706171%" headers="mcps1.2.7.1.6 "><p id="p1824616145597"><a name="p1824616145597"></a><a name="p1824616145597"></a>否</p>
</td>
</tr>
</tbody>
</table>

#### LuqMseObserver<a name="ZH-CN_TOPIC_0000001453843276"></a>

作用：为[LUQ量化算法](#ZH-CN_TOPIC_0000001503114037)算法定制的MSE算法。

**表 1**  LuqMseObserver

<a name="table15727125775212"></a>
<table><thead align="left"><tr id="row12727185725214"><th class="cellrowborder" valign="top" width="13.871387138713873%" id="mcps1.2.7.1.1"><p id="p1072765765212"><a name="p1072765765212"></a><a name="p1072765765212"></a><strong id="b187281457105218"><a name="b187281457105218"></a><a name="b187281457105218"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="42.304230423042306%" id="mcps1.2.7.1.2"><p id="p8728175745215"><a name="p8728175745215"></a><a name="p8728175745215"></a><strong id="b1072835715217"><a name="b1072835715217"></a><a name="b1072835715217"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="9.44094409440944%" id="mcps1.2.7.1.3"><p id="p372813573525"><a name="p372813573525"></a><a name="p372813573525"></a><strong id="b772816573522"><a name="b772816573522"></a><a name="b772816573522"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="10.221022102210222%" id="mcps1.2.7.1.4"><p id="p97281857135220"><a name="p97281857135220"></a><a name="p97281857135220"></a><strong id="b572825713521"><a name="b572825713521"></a><a name="b572825713521"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="16.961696169616964%" id="mcps1.2.7.1.5"><p id="p1772819575524"><a name="p1772819575524"></a><a name="p1772819575524"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="7.200720072007201%" id="mcps1.2.7.1.6"><p id="p1072865785217"><a name="p1072865785217"></a><a name="p1072865785217"></a><strong id="b9728125710521"><a name="b9728125710521"></a><a name="b9728125710521"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1728157105219"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p1014083016119"><a name="p1014083016119"></a><a name="p1014083016119"></a>qscheme</p>
</td>
<td class="cellrowborder" valign="top" width="42.304230423042306%" headers="mcps1.2.7.1.2 "><p id="p11140123011116"><a name="p11140123011116"></a><a name="p11140123011116"></a>量化方案</p>
</td>
<td class="cellrowborder" valign="top" width="9.44094409440944%" headers="mcps1.2.7.1.3 "><p id="p191401730317"><a name="p191401730317"></a><a name="p191401730317"></a>string</p>
</td>
<td class="cellrowborder" valign="top" width="10.221022102210222%" headers="mcps1.2.7.1.4 "><p id="p91403305115"><a name="p91403305115"></a><a name="p91403305115"></a>symmetric</p>
</td>
<td class="cellrowborder" valign="top" width="16.961696169616964%" headers="mcps1.2.7.1.5 "><p id="p7140330313"><a name="p7140330313"></a><a name="p7140330313"></a>dynamic、affine和symmetric</p>
</td>
<td class="cellrowborder" valign="top" width="7.200720072007201%" headers="mcps1.2.7.1.6 "><p id="p2014013306120"><a name="p2014013306120"></a><a name="p2014013306120"></a>否</p>
</td>
</tr>
<tr id="row55957171214"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p19140730812"><a name="p19140730812"></a><a name="p19140730812"></a>quant_min</p>
</td>
<td class="cellrowborder" valign="top" width="42.304230423042306%" headers="mcps1.2.7.1.2 "><p id="p614012301414"><a name="p614012301414"></a><a name="p614012301414"></a>量化范围最小值</p>
</td>
<td class="cellrowborder" valign="top" width="9.44094409440944%" headers="mcps1.2.7.1.3 "><p id="p91401530612"><a name="p91401530612"></a><a name="p91401530612"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="10.221022102210222%" headers="mcps1.2.7.1.4 "><p id="p101407300115"><a name="p101407300115"></a><a name="p101407300115"></a>-128</p>
</td>
<td class="cellrowborder" valign="top" width="16.961696169616964%" headers="mcps1.2.7.1.5 "><p id="p81408301415"><a name="p81408301415"></a><a name="p81408301415"></a>-(2**(num_bits - 1))</p>
</td>
<td class="cellrowborder" valign="top" width="7.200720072007201%" headers="mcps1.2.7.1.6 "><p id="p71401301118"><a name="p71401301118"></a><a name="p71401301118"></a>否</p>
</td>
</tr>
<tr id="row322281816111"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p314018308111"><a name="p314018308111"></a><a name="p314018308111"></a>quant_max</p>
</td>
<td class="cellrowborder" valign="top" width="42.304230423042306%" headers="mcps1.2.7.1.2 "><p id="p161406302116"><a name="p161406302116"></a><a name="p161406302116"></a>量化范围最大值</p>
</td>
<td class="cellrowborder" valign="top" width="9.44094409440944%" headers="mcps1.2.7.1.3 "><p id="p8140730916"><a name="p8140730916"></a><a name="p8140730916"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="10.221022102210222%" headers="mcps1.2.7.1.4 "><p id="p191406301110"><a name="p191406301110"></a><a name="p191406301110"></a>127</p>
</td>
<td class="cellrowborder" valign="top" width="16.961696169616964%" headers="mcps1.2.7.1.5 "><p id="p4140730613"><a name="p4140730613"></a><a name="p4140730613"></a>(2**(num_bits - 1)) - 1</p>
</td>
<td class="cellrowborder" valign="top" width="7.200720072007201%" headers="mcps1.2.7.1.6 "><p id="p141401430410"><a name="p141401430410"></a><a name="p141401430410"></a>否</p>
</td>
</tr>
<tr id="row71097191512"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p14140130218"><a name="p14140130218"></a><a name="p14140130218"></a>search_start</p>
</td>
<td class="cellrowborder" valign="top" width="42.304230423042306%" headers="mcps1.2.7.1.2 "><p id="p214118309111"><a name="p214118309111"></a><a name="p214118309111"></a>搜索开始位置</p>
</td>
<td class="cellrowborder" valign="top" width="9.44094409440944%" headers="mcps1.2.7.1.3 "><p id="p101414306112"><a name="p101414306112"></a><a name="p101414306112"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="10.221022102210222%" headers="mcps1.2.7.1.4 "><p id="p3141193011115"><a name="p3141193011115"></a><a name="p3141193011115"></a>0.5</p>
</td>
<td class="cellrowborder" valign="top" width="16.961696169616964%" headers="mcps1.2.7.1.5 "><p id="p1014133014120"><a name="p1014133014120"></a><a name="p1014133014120"></a>[0.5,1.5]</p>
</td>
<td class="cellrowborder" valign="top" width="7.200720072007201%" headers="mcps1.2.7.1.6 "><p id="p71411230917"><a name="p71411230917"></a><a name="p71411230917"></a>否</p>
</td>
</tr>
<tr id="row15620182012117"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p121413304111"><a name="p121413304111"></a><a name="p121413304111"></a>search_end</p>
</td>
<td class="cellrowborder" valign="top" width="42.304230423042306%" headers="mcps1.2.7.1.2 "><p id="p14141530614"><a name="p14141530614"></a><a name="p14141530614"></a>搜索结束位置</p>
</td>
<td class="cellrowborder" valign="top" width="9.44094409440944%" headers="mcps1.2.7.1.3 "><p id="p91411230416"><a name="p91411230416"></a><a name="p91411230416"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="10.221022102210222%" headers="mcps1.2.7.1.4 "><p id="p114163016111"><a name="p114163016111"></a><a name="p114163016111"></a>1.5</p>
</td>
<td class="cellrowborder" valign="top" width="16.961696169616964%" headers="mcps1.2.7.1.5 "><p id="p314183011117"><a name="p314183011117"></a><a name="p314183011117"></a>[0.5,1.5]</p>
</td>
<td class="cellrowborder" valign="top" width="7.200720072007201%" headers="mcps1.2.7.1.6 "><p id="p201411530517"><a name="p201411530517"></a><a name="p201411530517"></a>否</p>
</td>
</tr>
<tr id="row15721721719"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p6141930016"><a name="p6141930016"></a><a name="p6141930016"></a>steps</p>
</td>
<td class="cellrowborder" valign="top" width="42.304230423042306%" headers="mcps1.2.7.1.2 "><p id="p1814112301218"><a name="p1814112301218"></a><a name="p1814112301218"></a>搜索步长</p>
</td>
<td class="cellrowborder" valign="top" width="9.44094409440944%" headers="mcps1.2.7.1.3 "><p id="p19141103018118"><a name="p19141103018118"></a><a name="p19141103018118"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="10.221022102210222%" headers="mcps1.2.7.1.4 "><p id="p1014112301815"><a name="p1014112301815"></a><a name="p1014112301815"></a>100</p>
</td>
<td class="cellrowborder" valign="top" width="16.961696169616964%" headers="mcps1.2.7.1.5 "><p id="p714117301313"><a name="p714117301313"></a><a name="p714117301313"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="7.200720072007201%" headers="mcps1.2.7.1.6 "><p id="p131418301519"><a name="p131418301519"></a><a name="p131418301519"></a>否</p>
</td>
</tr>
<tr id="row162232451509"><td class="cellrowborder" valign="top" width="13.871387138713873%" headers="mcps1.2.7.1.1 "><p id="p1522344512017"><a name="p1522344512017"></a><a name="p1522344512017"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="42.304230423042306%" headers="mcps1.2.7.1.2 "><p id="p12232454012"><a name="p12232454012"></a><a name="p12232454012"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="9.44094409440944%" headers="mcps1.2.7.1.3 "><p id="p142231452013"><a name="p142231452013"></a><a name="p142231452013"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="10.221022102210222%" headers="mcps1.2.7.1.4 "><p id="p1122319455019"><a name="p1122319455019"></a><a name="p1122319455019"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="16.961696169616964%" headers="mcps1.2.7.1.5 "><p id="p142231945803"><a name="p142231945803"></a><a name="p142231945803"></a>[8~16]</p>
</td>
<td class="cellrowborder" valign="top" width="7.200720072007201%" headers="mcps1.2.7.1.6 "><p id="p52233452011"><a name="p52233452011"></a><a name="p52233452011"></a>否</p>
</td>
</tr>
</tbody>
</table>

#### SnqObserver<a name="ZH-CN_TOPIC_0000001947911468"></a>

作用：为LNQ算法定制的4bit非均匀算法。（Hi3516CV610不支持）

**表 1**  SnqObserver

<a name="table9565113411218"></a>
<table><thead align="left"><tr id="row175654347124"><th class="cellrowborder" valign="top" width="15.959999999999999%" id="mcps1.2.7.1.1"><p id="p5565934141214"><a name="p5565934141214"></a><a name="p5565934141214"></a><strong id="b856533419121"><a name="b856533419121"></a><a name="b856533419121"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="24.55%" id="mcps1.2.7.1.2"><p id="p12566133414128"><a name="p12566133414128"></a><a name="p12566133414128"></a><strong id="b7566103481218"><a name="b7566103481218"></a><a name="b7566103481218"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="10.86%" id="mcps1.2.7.1.3"><p id="p75662034191218"><a name="p75662034191218"></a><a name="p75662034191218"></a><strong id="b17566143421211"><a name="b17566143421211"></a><a name="b17566143421211"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="11.12%" id="mcps1.2.7.1.4"><p id="p1156653431217"><a name="p1156653431217"></a><a name="p1156653431217"></a><strong id="b2056693451210"><a name="b2056693451210"></a><a name="b2056693451210"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="27.43%" id="mcps1.2.7.1.5"><p id="p195661234111212"><a name="p195661234111212"></a><a name="p195661234111212"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.08%" id="mcps1.2.7.1.6"><p id="p14566173471217"><a name="p14566173471217"></a><a name="p14566173471217"></a><strong id="b1566234161213"><a name="b1566234161213"></a><a name="b1566234161213"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row11461351172116"><td class="cellrowborder" valign="top" width="15.959999999999999%" headers="mcps1.2.7.1.1 "><p id="p546295112211"><a name="p546295112211"></a><a name="p546295112211"></a>max_iteration</p>
</td>
<td class="cellrowborder" valign="top" width="24.55%" headers="mcps1.2.7.1.2 "><p id="p1546218510215"><a name="p1546218510215"></a><a name="p1546218510215"></a>寻找聚类的最大迭代次数</p>
</td>
<td class="cellrowborder" valign="top" width="10.86%" headers="mcps1.2.7.1.3 "><p id="p1346275116214"><a name="p1346275116214"></a><a name="p1346275116214"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="11.12%" headers="mcps1.2.7.1.4 "><p id="p7462195119218"><a name="p7462195119218"></a><a name="p7462195119218"></a>1000</p>
</td>
<td class="cellrowborder" valign="top" width="27.43%" headers="mcps1.2.7.1.5 "><p id="p164622516218"><a name="p164622516218"></a><a name="p164622516218"></a>[500, 2000]整数</p>
</td>
<td class="cellrowborder" valign="top" width="10.08%" headers="mcps1.2.7.1.6 "><p id="p114621251162110"><a name="p114621251162110"></a><a name="p114621251162110"></a>否</p>
</td>
</tr>
<tr id="row695625562214"><td class="cellrowborder" valign="top" width="15.959999999999999%" headers="mcps1.2.7.1.1 "><p id="p10668183112495"><a name="p10668183112495"></a><a name="p10668183112495"></a>cali_min_distance</p>
</td>
<td class="cellrowborder" valign="top" width="24.55%" headers="mcps1.2.7.1.2 "><p id="p1095655572220"><a name="p1095655572220"></a><a name="p1095655572220"></a>寻找聚类的最小距离</p>
</td>
<td class="cellrowborder" valign="top" width="10.86%" headers="mcps1.2.7.1.3 "><p id="p1995695512210"><a name="p1995695512210"></a><a name="p1995695512210"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="11.12%" headers="mcps1.2.7.1.4 "><p id="p7956205517225"><a name="p7956205517225"></a><a name="p7956205517225"></a>1e-10</p>
</td>
<td class="cellrowborder" valign="top" width="27.43%" headers="mcps1.2.7.1.5 "><p id="p690012222502"><a name="p690012222502"></a><a name="p690012222502"></a>[1e-10, 1e-3]</p>
</td>
<td class="cellrowborder" valign="top" width="10.08%" headers="mcps1.2.7.1.6 "><p id="p13389202273316"><a name="p13389202273316"></a><a name="p13389202273316"></a>否</p>
</td>
</tr>
<tr id="row1736351013256"><td class="cellrowborder" valign="top" width="15.959999999999999%" headers="mcps1.2.7.1.1 "><p id="p13364191012513"><a name="p13364191012513"></a><a name="p13364191012513"></a>channel_wise</p>
</td>
<td class="cellrowborder" valign="top" width="24.55%" headers="mcps1.2.7.1.2 "><p id="p93646109259"><a name="p93646109259"></a><a name="p93646109259"></a>是否对每个channel采用不同的量化因子</p>
</td>
<td class="cellrowborder" valign="top" width="10.86%" headers="mcps1.2.7.1.3 "><p id="p93646100251"><a name="p93646100251"></a><a name="p93646100251"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="11.12%" headers="mcps1.2.7.1.4 "><p id="p20364410152519"><a name="p20364410152519"></a><a name="p20364410152519"></a>True</p>
</td>
<td class="cellrowborder" valign="top" width="27.43%" headers="mcps1.2.7.1.5 "><p id="p147721518518"><a name="p147721518518"></a><a name="p147721518518"></a>True、False</p>
</td>
<td class="cellrowborder" valign="top" width="10.08%" headers="mcps1.2.7.1.6 "><p id="p48181622173315"><a name="p48181622173315"></a><a name="p48181622173315"></a>否</p>
</td>
</tr>
<tr id="row115661634141218"><td class="cellrowborder" valign="top" width="15.959999999999999%" headers="mcps1.2.7.1.1 "><p id="p17566163410121"><a name="p17566163410121"></a><a name="p17566163410121"></a>init_algo</p>
</td>
<td class="cellrowborder" valign="top" width="24.55%" headers="mcps1.2.7.1.2 "><p id="p756617341127"><a name="p756617341127"></a><a name="p756617341127"></a>聚类中心初始化方式</p>
</td>
<td class="cellrowborder" valign="top" width="10.86%" headers="mcps1.2.7.1.3 "><p id="p87315163315"><a name="p87315163315"></a><a name="p87315163315"></a>str</p>
</td>
<td class="cellrowborder" valign="top" width="11.12%" headers="mcps1.2.7.1.4 "><p id="p1697985143314"><a name="p1697985143314"></a><a name="p1697985143314"></a>"uniform"</p>
</td>
<td class="cellrowborder" valign="top" width="27.43%" headers="mcps1.2.7.1.5 "><p id="p9566153491215"><a name="p9566153491215"></a><a name="p9566153491215"></a>"uniform"、"gaussian"、"d2sampling"</p>
</td>
<td class="cellrowborder" valign="top" width="10.08%" headers="mcps1.2.7.1.6 "><p id="p1156653431212"><a name="p1156653431212"></a><a name="p1156653431212"></a>否</p>
</td>
</tr>
</tbody>
</table>

#### BrentoObserver<a name="ZH-CN_TOPIC_0000001582838126"></a>

作用：为LearnableFakeQuantize 4bit数据量化定制的算法

**表 1**  BrentoObserver数据量化算法参数

<a name="table11590223462"></a>
<table><thead align="left"><tr id="row1059092134620"><th class="cellrowborder" valign="top" width="15.960000000000003%" id="mcps1.2.7.1.1"><p id="p2059114274618"><a name="p2059114274618"></a><a name="p2059114274618"></a><strong id="b55910214617"><a name="b55910214617"></a><a name="b55910214617"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.860000000000003%" id="mcps1.2.7.1.2"><p id="p1559110210465"><a name="p1559110210465"></a><a name="p1559110210465"></a><strong id="b3591127461"><a name="b3591127461"></a><a name="b3591127461"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="24.680000000000003%" id="mcps1.2.7.1.3"><p id="p55913211463"><a name="p55913211463"></a><a name="p55913211463"></a><strong id="b105915214464"><a name="b105915214464"></a><a name="b105915214464"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="19.01%" id="mcps1.2.7.1.4"><p id="p259112174612"><a name="p259112174612"></a><a name="p259112174612"></a><strong id="b459110214610"><a name="b459110214610"></a><a name="b459110214610"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="11.41%" id="mcps1.2.7.1.5"><p id="p779617012111"><a name="p779617012111"></a><a name="p779617012111"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.080000000000002%" id="mcps1.2.7.1.6"><p id="p1659132144619"><a name="p1659132144619"></a><a name="p1659132144619"></a><strong id="b659142134611"><a name="b659142134611"></a><a name="b659142134611"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row197271437172619"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p12515103272610"><a name="p12515103272610"></a><a name="p12515103272610"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p10361122112713"><a name="p10361122112713"></a><a name="p10361122112713"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p72451318102719"><a name="p72451318102719"></a><a name="p72451318102719"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p17321715102710"><a name="p17321715102710"></a><a name="p17321715102710"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p6226637115019"><a name="p6226637115019"></a><a name="p6226637115019"></a>4</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p96791176349"><a name="p96791176349"></a><a name="p96791176349"></a>是</p>
</td>
</tr>
<tr id="row1551493262613"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p761952702618"><a name="p761952702618"></a><a name="p761952702618"></a>fixed_min</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p113611321112717"><a name="p113611321112717"></a><a name="p113611321112717"></a>截断量化算法最小值固定为0</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1924561852716"><a name="p1924561852716"></a><a name="p1924561852716"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1379611411317"><a name="p1379611411317"></a><a name="p1379611411317"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p11796008217"><a name="p11796008217"></a><a name="p11796008217"></a>[True, False]</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p179227104273"><a name="p179227104273"></a><a name="p179227104273"></a>是</p>
</td>
</tr>
<tr id="row414014168483"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p10140516134817"><a name="p10140516134817"></a><a name="p10140516134817"></a>symmetric</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p51401716114810"><a name="p51401716114810"></a><a name="p51401716114810"></a>是否对称</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p714118167483"><a name="p714118167483"></a><a name="p714118167483"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1714113169484"><a name="p1714113169484"></a><a name="p1714113169484"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p1914110164481"><a name="p1914110164481"></a><a name="p1914110164481"></a>[True, False]</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p414181604810"><a name="p414181604810"></a><a name="p414181604810"></a>是</p>
</td>
</tr>
</tbody>
</table>

#### BruthSearchObserver<a name="ZH-CN_TOPIC_0000001582359018"></a>

作用：为LearnableFakeQuantize 4bit数据量化定制的算法。

**表 1**  BruthSearchObserver数据量化算法参数

<a name="table11590223462"></a>
<table><thead align="left"><tr id="row1059092134620"><th class="cellrowborder" valign="top" width="15.960000000000003%" id="mcps1.2.7.1.1"><p id="p2059114274618"><a name="p2059114274618"></a><a name="p2059114274618"></a><strong id="b55910214617"><a name="b55910214617"></a><a name="b55910214617"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.860000000000003%" id="mcps1.2.7.1.2"><p id="p1559110210465"><a name="p1559110210465"></a><a name="p1559110210465"></a><strong id="b3591127461"><a name="b3591127461"></a><a name="b3591127461"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="24.680000000000003%" id="mcps1.2.7.1.3"><p id="p55913211463"><a name="p55913211463"></a><a name="p55913211463"></a><strong id="b105915214464"><a name="b105915214464"></a><a name="b105915214464"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="19.01%" id="mcps1.2.7.1.4"><p id="p259112174612"><a name="p259112174612"></a><a name="p259112174612"></a><strong id="b459110214610"><a name="b459110214610"></a><a name="b459110214610"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="11.41%" id="mcps1.2.7.1.5"><p id="p779617012111"><a name="p779617012111"></a><a name="p779617012111"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.080000000000002%" id="mcps1.2.7.1.6"><p id="p1659132144619"><a name="p1659132144619"></a><a name="p1659132144619"></a><strong id="b659142134611"><a name="b659142134611"></a><a name="b659142134611"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row197271437172619"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p12515103272610"><a name="p12515103272610"></a><a name="p12515103272610"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p10361122112713"><a name="p10361122112713"></a><a name="p10361122112713"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p72451318102719"><a name="p72451318102719"></a><a name="p72451318102719"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p17321715102710"><a name="p17321715102710"></a><a name="p17321715102710"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p6226637115019"><a name="p6226637115019"></a><a name="p6226637115019"></a>4</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p96791176349"><a name="p96791176349"></a><a name="p96791176349"></a>是</p>
</td>
</tr>
<tr id="row1551493262613"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p761952702618"><a name="p761952702618"></a><a name="p761952702618"></a>fixed_min</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p113611321112717"><a name="p113611321112717"></a><a name="p113611321112717"></a>截断量化算法最小值固定为0</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1924561852716"><a name="p1924561852716"></a><a name="p1924561852716"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1379611411317"><a name="p1379611411317"></a><a name="p1379611411317"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p11796008217"><a name="p11796008217"></a><a name="p11796008217"></a>[True, False]</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p179227104273"><a name="p179227104273"></a><a name="p179227104273"></a>是</p>
</td>
</tr>
<tr id="row414014168483"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p10140516134817"><a name="p10140516134817"></a><a name="p10140516134817"></a>symmetric</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p51401716114810"><a name="p51401716114810"></a><a name="p51401716114810"></a>是否对称</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p714118167483"><a name="p714118167483"></a><a name="p714118167483"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1714113169484"><a name="p1714113169484"></a><a name="p1714113169484"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p1914110164481"><a name="p1914110164481"></a><a name="p1914110164481"></a>[True, False]</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p414181604810"><a name="p414181604810"></a><a name="p414181604810"></a>是</p>
</td>
</tr>
</tbody>
</table>

#### QuantileObserver<a name="ZH-CN_TOPIC_0000001582518810"></a>

作用：为LearnableFakeQuantize 8bit 数据量化定制的算法

**表 1**  QuantileObserver数据量化算法参数

<a name="table11590223462"></a>
<table><thead align="left"><tr id="row1059092134620"><th class="cellrowborder" valign="top" width="15.960000000000003%" id="mcps1.2.7.1.1"><p id="p2059114274618"><a name="p2059114274618"></a><a name="p2059114274618"></a><strong id="b55910214617"><a name="b55910214617"></a><a name="b55910214617"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.860000000000003%" id="mcps1.2.7.1.2"><p id="p1559110210465"><a name="p1559110210465"></a><a name="p1559110210465"></a><strong id="b3591127461"><a name="b3591127461"></a><a name="b3591127461"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="24.680000000000003%" id="mcps1.2.7.1.3"><p id="p55913211463"><a name="p55913211463"></a><a name="p55913211463"></a><strong id="b105915214464"><a name="b105915214464"></a><a name="b105915214464"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="19.01%" id="mcps1.2.7.1.4"><p id="p259112174612"><a name="p259112174612"></a><a name="p259112174612"></a><strong id="b459110214610"><a name="b459110214610"></a><a name="b459110214610"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="11.41%" id="mcps1.2.7.1.5"><p id="p779617012111"><a name="p779617012111"></a><a name="p779617012111"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.080000000000002%" id="mcps1.2.7.1.6"><p id="p1659132144619"><a name="p1659132144619"></a><a name="p1659132144619"></a><strong id="b659142134611"><a name="b659142134611"></a><a name="b659142134611"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row197271437172619"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p12515103272610"><a name="p12515103272610"></a><a name="p12515103272610"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p10361122112713"><a name="p10361122112713"></a><a name="p10361122112713"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p72451318102719"><a name="p72451318102719"></a><a name="p72451318102719"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p17321715102710"><a name="p17321715102710"></a><a name="p17321715102710"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p6226637115019"><a name="p6226637115019"></a><a name="p6226637115019"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p96791176349"><a name="p96791176349"></a><a name="p96791176349"></a>是</p>
</td>
</tr>
<tr id="row1551493262613"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p761952702618"><a name="p761952702618"></a><a name="p761952702618"></a>fixed_min</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p113611321112717"><a name="p113611321112717"></a><a name="p113611321112717"></a>截断量化算法最小值固定为0</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1924561852716"><a name="p1924561852716"></a><a name="p1924561852716"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1379611411317"><a name="p1379611411317"></a><a name="p1379611411317"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p11796008217"><a name="p11796008217"></a><a name="p11796008217"></a>[True, False]</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p179227104273"><a name="p179227104273"></a><a name="p179227104273"></a>是</p>
</td>
</tr>
<tr id="row414014168483"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p10140516134817"><a name="p10140516134817"></a><a name="p10140516134817"></a>symmetric</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p51401716114810"><a name="p51401716114810"></a><a name="p51401716114810"></a>是否对称</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p714118167483"><a name="p714118167483"></a><a name="p714118167483"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1714113169484"><a name="p1714113169484"></a><a name="p1714113169484"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p1914110164481"><a name="p1914110164481"></a><a name="p1914110164481"></a>[True, False]</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p414181604810"><a name="p414181604810"></a><a name="p414181604810"></a>是</p>
</td>
</tr>
</tbody>
</table>

#### OCTAVObserver<a name="ZH-CN_TOPIC_0000001632438729"></a>

作用：为LearnableFakeQuantize权重量化定制的算法

**表 1**  OCTAVObserver权重量化算法参数

<a name="table5722102013544"></a>
<table><thead align="left"><tr id="row772212035417"><th class="cellrowborder" valign="top" width="15.898410158984102%" id="mcps1.2.7.1.1"><p id="p1858914816119"><a name="p1858914816119"></a><a name="p1858914816119"></a><strong id="b10589124819120"><a name="b10589124819120"></a><a name="b10589124819120"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="22.427757224277574%" id="mcps1.2.7.1.2"><p id="p16645173795618"><a name="p16645173795618"></a><a name="p16645173795618"></a><strong id="b17589134819112"><a name="b17589134819112"></a><a name="b17589134819112"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="22.83771622837716%" id="mcps1.2.7.1.3"><p id="p106451437165616"><a name="p106451437165616"></a><a name="p106451437165616"></a><strong id="b185901348515"><a name="b185901348515"></a><a name="b185901348515"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.60813918608139%" id="mcps1.2.7.1.4"><p id="p206455379566"><a name="p206455379566"></a><a name="p206455379566"></a><strong id="b659024812120"><a name="b659024812120"></a><a name="b659024812120"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="9.839016098390161%" id="mcps1.2.7.1.5"><p id="p8590114812112"><a name="p8590114812112"></a><a name="p8590114812112"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.388961103889612%" id="mcps1.2.7.1.6"><p id="p136461637175613"><a name="p136461637175613"></a><a name="p136461637175613"></a><strong id="b19590144813118"><a name="b19590144813118"></a><a name="b19590144813118"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row17561152445414"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p1370162395420"><a name="p1370162395420"></a><a name="p1370162395420"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p1237002314543"><a name="p1237002314543"></a><a name="p1237002314543"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p143701523165417"><a name="p143701523165417"></a><a name="p143701523165417"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p537010233543"><a name="p537010233543"></a><a name="p537010233543"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p83701323105413"><a name="p83701323105413"></a><a name="p83701323105413"></a>[4, 8]整数</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p63701232548"><a name="p63701232548"></a><a name="p63701232548"></a>是</p>
</td>
</tr>
<tr id="row125619249549"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p123709234544"><a name="p123709234544"></a><a name="p123709234544"></a>channel_wise</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p3370122345417"><a name="p3370122345417"></a><a name="p3370122345417"></a>是否对每个channel采用不同的量化因子</p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p1937092311546"><a name="p1937092311546"></a><a name="p1937092311546"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p1370123155413"><a name="p1370123155413"></a><a name="p1370123155413"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p4370142305418"><a name="p4370142305418"></a><a name="p4370142305418"></a>[True, False]</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p1337062317544"><a name="p1337062317544"></a><a name="p1337062317544"></a>是</p>
</td>
</tr>
</tbody>
</table>

### fakequant算法<a name="ZH-CN_TOPIC_0000001453843160"></a>

>![](public_sys-resources/icon-caution.gif) **注意：** 
>Hi3516CV610不支持LNQ权重量化算法。
>数据量化位宽为\[9\~16\]bit时，权重量化位宽只支持8bit。
>数据量化位宽为4bit时，权重量化位宽只支持4bit。

-   **[ARQ权重量化算法](#ZH-CN_TOPIC_0000001453487982)**  

-   **[ULQ数据量化算法](#ZH-CN_TOPIC_0000001503088813)**  

-   **[LUQ量化算法](#ZH-CN_TOPIC_0000001503114037)**  

-   **[LNQ权重量化算法](#ZH-CN_TOPIC_0000001976637449)**  

-   **[Fixed量化算法](#ZH-CN_TOPIC_0000001564771386)**  

-   **[Learnable量化算法](#ZH-CN_TOPIC_0000001582674894)**  

#### ARQ权重量化算法<a name="ZH-CN_TOPIC_0000001453487982"></a>

ARQ （Adaptive Range Quantization）算法是对权重直接量化的算法。该算法提供了 两种方式，channel\_wise（是否对每个channel采用不同的量化因子）量化和非channel\_wise量化，量化原理图如下所示：

channel\_wise=False 量化

![](figures/zh-cn_image_0000001454685178.png)

channel\_wise=True 量化

![](figures/zh-cn_image_0000001504286033.png)

量化配置中ArqWeightFakeQuantize提供的参数channel\_wise用来选择量化方式：

-   channel\_wise为False时，所有filter一起分析数据分布，进行量化，某一层的所有不同channel共用一个量化因子。
-   channel\_wise为True时，每个filter独立做数据分析，进行量化，同一层的每个channel有独立的量化因子。一般来说，每一个filter独立进行量化，channel\_wise设为True，量化精度较高；如果每个filter的数据量比较少，量化效果会比较差，此时推荐channel\_wise设为False。

注意：全连接层、平均下采样层Pooling（下采样方式为AVE，且非global pooling\)和LSTM层没有channel，设置channel\_wise为True时，会提示错误信息。

作用：该层权重量化配置。

**表 1**  ArqWeightFakeQuantize

<a name="table17723101544517"></a>
<table><thead align="left"><tr id="row57597159452"><th class="cellrowborder" valign="top" width="12.61%" id="mcps1.2.7.1.1"><p id="p1675951504514"><a name="p1675951504514"></a><a name="p1675951504514"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="25.06%" id="mcps1.2.7.1.2"><p id="p9759141544510"><a name="p9759141544510"></a><a name="p9759141544510"></a>参数说明</p>
</th>
<th class="cellrowborder" valign="top" width="21.5%" id="mcps1.2.7.1.3"><p id="p14759151516453"><a name="p14759151516453"></a><a name="p14759151516453"></a>类型</p>
</th>
<th class="cellrowborder" valign="top" width="14.82%" id="mcps1.2.7.1.4"><p id="p207592158454"><a name="p207592158454"></a><a name="p207592158454"></a>默认值</p>
</th>
<th class="cellrowborder" valign="top" width="13.54%" id="mcps1.2.7.1.5"><p id="p1575931594515"><a name="p1575931594515"></a><a name="p1575931594515"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="12.47%" id="mcps1.2.7.1.6"><p id="p075911514458"><a name="p075911514458"></a><a name="p075911514458"></a>是否必填</p>
</th>
</tr>
</thead>
<tbody><tr id="row8759161554514"><td class="cellrowborder" valign="top" width="12.61%" headers="mcps1.2.7.1.1 "><p id="p17759191554516"><a name="p17759191554516"></a><a name="p17759191554516"></a>observer</p>
</td>
<td class="cellrowborder" valign="top" width="25.06%" headers="mcps1.2.7.1.2 "><p id="p1575920158451"><a name="p1575920158451"></a><a name="p1575920158451"></a><a href="#ZH-CN_TOPIC_0000001504162781">ArqObserver</a></p>
</td>
<td class="cellrowborder" valign="top" width="21.5%" headers="mcps1.2.7.1.3 "><p id="p127593153452"><a name="p127593153452"></a><a name="p127593153452"></a>torch.quantization.ObserverBase</p>
</td>
<td class="cellrowborder" valign="top" width="14.82%" headers="mcps1.2.7.1.4 "><p id="p7759615174513"><a name="p7759615174513"></a><a name="p7759615174513"></a>ArqObserver</p>
</td>
<td class="cellrowborder" valign="top" width="13.54%" headers="mcps1.2.7.1.5 "><p id="p1275912157452"><a name="p1275912157452"></a><a name="p1275912157452"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="12.47%" headers="mcps1.2.7.1.6 "><p id="p12759415194512"><a name="p12759415194512"></a><a name="p12759415194512"></a>否</p>
</td>
</tr>
<tr id="row17759215124517"><td class="cellrowborder" valign="top" width="12.61%" headers="mcps1.2.7.1.1 "><p id="p10759101584513"><a name="p10759101584513"></a><a name="p10759101584513"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="25.06%" headers="mcps1.2.7.1.2 "><p id="p9759171511452"><a name="p9759171511452"></a><a name="p9759171511452"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="21.5%" headers="mcps1.2.7.1.3 "><p id="p776011515455"><a name="p776011515455"></a><a name="p776011515455"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="14.82%" headers="mcps1.2.7.1.4 "><p id="p976081584516"><a name="p976081584516"></a><a name="p976081584516"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="13.54%" headers="mcps1.2.7.1.5 "><p id="p1476011534513"><a name="p1476011534513"></a><a name="p1476011534513"></a>4、8</p>
</td>
<td class="cellrowborder" valign="top" width="12.47%" headers="mcps1.2.7.1.6 "><p id="p376081519455"><a name="p376081519455"></a><a name="p376081519455"></a>否</p>
</td>
</tr>
<tr id="row1476051534516"><td class="cellrowborder" valign="top" width="12.61%" headers="mcps1.2.7.1.1 "><p id="p8760215134516"><a name="p8760215134516"></a><a name="p8760215134516"></a>channel_wise</p>
</td>
<td class="cellrowborder" valign="top" width="25.06%" headers="mcps1.2.7.1.2 "><p id="p976061515453"><a name="p976061515453"></a><a name="p976061515453"></a>是否对每个channel采用不同的量化因子</p>
</td>
<td class="cellrowborder" valign="top" width="21.5%" headers="mcps1.2.7.1.3 "><p id="p8760161517459"><a name="p8760161517459"></a><a name="p8760161517459"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="14.82%" headers="mcps1.2.7.1.4 "><p id="p10760101584510"><a name="p10760101584510"></a><a name="p10760101584510"></a>True</p>
</td>
<td class="cellrowborder" valign="top" width="13.54%" headers="mcps1.2.7.1.5 "><p id="p87602015164517"><a name="p87602015164517"></a><a name="p87602015164517"></a>True、False</p>
</td>
<td class="cellrowborder" valign="top" width="12.47%" headers="mcps1.2.7.1.6 "><p id="p77601815144519"><a name="p77601815144519"></a><a name="p77601815144519"></a>否</p>
</td>
</tr>
<tr id="row832334413135"><td class="cellrowborder" valign="top" width="12.61%" headers="mcps1.2.7.1.1 "><p id="p732334481310"><a name="p732334481310"></a><a name="p732334481310"></a>eps</p>
</td>
<td class="cellrowborder" valign="top" width="25.06%" headers="mcps1.2.7.1.2 "><p id="p12323844191313"><a name="p12323844191313"></a><a name="p12323844191313"></a>scale的最小截断值</p>
</td>
<td class="cellrowborder" valign="top" width="21.5%" headers="mcps1.2.7.1.3 "><p id="p203231444151320"><a name="p203231444151320"></a><a name="p203231444151320"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="14.82%" headers="mcps1.2.7.1.4 "><p id="p1632334481316"><a name="p1632334481316"></a><a name="p1632334481316"></a>1.19209290 * 1e-7</p>
</td>
<td class="cellrowborder" valign="top" width="13.54%" headers="mcps1.2.7.1.5 "><p id="p3323174416133"><a name="p3323174416133"></a><a name="p3323174416133"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="12.47%" headers="mcps1.2.7.1.6 "><p id="p19323144421317"><a name="p19323144421317"></a><a name="p19323144421317"></a>否</p>
</td>
</tr>
</tbody>
</table>

#### ULQ数据量化算法<a name="ZH-CN_TOPIC_0000001503088813"></a>

ULQ（Universal Linear Quantization）算法在训练过程中不断训练量化因子，以减少量化损失。该算法初始化时会对数值做量化（包含截断），对初始化敏感。该算法支持ULQ数据量化算法。

作用：该层数据量化配置。

**表 1**  UlqFakeQuantize

<a name="table11590223462"></a>
<table><thead align="left"><tr id="row15914212462"><th class="cellrowborder" valign="top" width="12.049999999999999%" id="mcps1.2.7.1.1"><p id="p2059114274618"><a name="p2059114274618"></a><a name="p2059114274618"></a><strong id="b55910214617"><a name="b55910214617"></a><a name="b55910214617"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="21.97%" id="mcps1.2.7.1.2"><p id="p1559110210465"><a name="p1559110210465"></a><a name="p1559110210465"></a><strong id="b3591127461"><a name="b3591127461"></a><a name="b3591127461"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="23.49%" id="mcps1.2.7.1.3"><p id="p55913211463"><a name="p55913211463"></a><a name="p55913211463"></a><strong id="b105915214464"><a name="b105915214464"></a><a name="b105915214464"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="16.689999999999998%" id="mcps1.2.7.1.4"><p id="p259112174612"><a name="p259112174612"></a><a name="p259112174612"></a><strong id="b459110214610"><a name="b459110214610"></a><a name="b459110214610"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="14.59%" id="mcps1.2.7.1.5"><p id="p278585116204"><a name="p278585116204"></a><a name="p278585116204"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="11.21%" id="mcps1.2.7.1.6"><p id="p1659132144619"><a name="p1659132144619"></a><a name="p1659132144619"></a><strong id="b659142134611"><a name="b659142134611"></a><a name="b659142134611"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row197271437172619"><td class="cellrowborder" valign="top" width="12.049999999999999%" headers="mcps1.2.7.1.1 "><p id="p4727143742618"><a name="p4727143742618"></a><a name="p4727143742618"></a>observer</p>
</td>
<td class="cellrowborder" valign="top" width="21.97%" headers="mcps1.2.7.1.2 "><p id="p8361521182720"><a name="p8361521182720"></a><a name="p8361521182720"></a><a href="#ZH-CN_TOPIC_0000001454162952">IFMRObserver</a></p>
</td>
<td class="cellrowborder" valign="top" width="23.49%" headers="mcps1.2.7.1.3 "><p id="p1024520183272"><a name="p1024520183272"></a><a name="p1024520183272"></a>torch.quantization.ObserverBase</p>
</td>
<td class="cellrowborder" valign="top" width="16.689999999999998%" headers="mcps1.2.7.1.4 "><p id="p133241515273"><a name="p133241515273"></a><a name="p133241515273"></a>IFMRObserver</p>
</td>
<td class="cellrowborder" valign="top" width="14.59%" headers="mcps1.2.7.1.5 "><p id="p18785451132015"><a name="p18785451132015"></a><a name="p18785451132015"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.21%" headers="mcps1.2.7.1.6 "><p id="p1992231014270"><a name="p1992231014270"></a><a name="p1992231014270"></a>否</p>
</td>
</tr>
<tr id="row1551493262613"><td class="cellrowborder" valign="top" width="12.049999999999999%" headers="mcps1.2.7.1.1 "><p id="p12515103272610"><a name="p12515103272610"></a><a name="p12515103272610"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="21.97%" headers="mcps1.2.7.1.2 "><p id="p10361122112713"><a name="p10361122112713"></a><a name="p10361122112713"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="23.49%" headers="mcps1.2.7.1.3 "><p id="p72451318102719"><a name="p72451318102719"></a><a name="p72451318102719"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="16.689999999999998%" headers="mcps1.2.7.1.4 "><p id="p17321715102710"><a name="p17321715102710"></a><a name="p17321715102710"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="14.59%" headers="mcps1.2.7.1.5 "><p id="p5785105111206"><a name="p5785105111206"></a><a name="p5785105111206"></a>[4~16]整数</p>
</td>
<td class="cellrowborder" valign="top" width="11.21%" headers="mcps1.2.7.1.6 "><p id="p96791176349"><a name="p96791176349"></a><a name="p96791176349"></a>否</p>
</td>
</tr>
<tr id="row361812742618"><td class="cellrowborder" valign="top" width="12.049999999999999%" headers="mcps1.2.7.1.1 "><p id="p761952702618"><a name="p761952702618"></a><a name="p761952702618"></a>fixed_min</p>
</td>
<td class="cellrowborder" valign="top" width="21.97%" headers="mcps1.2.7.1.2 "><p id="p113611321112717"><a name="p113611321112717"></a><a name="p113611321112717"></a>截断量化算法最小值固定为0</p>
</td>
<td class="cellrowborder" valign="top" width="23.49%" headers="mcps1.2.7.1.3 "><p id="p1924561852716"><a name="p1924561852716"></a><a name="p1924561852716"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="16.689999999999998%" headers="mcps1.2.7.1.4 "><p id="p1532151512277"><a name="p1532151512277"></a><a name="p1532151512277"></a>False</p>
</td>
<td class="cellrowborder" valign="top" width="14.59%" headers="mcps1.2.7.1.5 "><p id="p178575118202"><a name="p178575118202"></a><a name="p178575118202"></a>True、False</p>
</td>
<td class="cellrowborder" valign="top" width="11.21%" headers="mcps1.2.7.1.6 "><p id="p179227104273"><a name="p179227104273"></a><a name="p179227104273"></a>否</p>
</td>
</tr>
</tbody>
</table>

#### LUQ量化算法<a name="ZH-CN_TOPIC_0000001503114037"></a>

默认支持luq mse算法，luq算法支持数据和权重量化算法。

作用：该层数据量化配置。

**表 1**  LuqActivationFakeQuantize

<a name="table11590223462"></a>
<table><thead align="left"><tr id="row1059092134620"><th class="cellrowborder" valign="top" width="15.960000000000003%" id="mcps1.2.7.1.1"><p id="p2059114274618"><a name="p2059114274618"></a><a name="p2059114274618"></a><strong id="b55910214617"><a name="b55910214617"></a><a name="b55910214617"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.860000000000003%" id="mcps1.2.7.1.2"><p id="p1559110210465"><a name="p1559110210465"></a><a name="p1559110210465"></a><strong id="b3591127461"><a name="b3591127461"></a><a name="b3591127461"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="24.680000000000003%" id="mcps1.2.7.1.3"><p id="p55913211463"><a name="p55913211463"></a><a name="p55913211463"></a><strong id="b105915214464"><a name="b105915214464"></a><a name="b105915214464"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="19.01%" id="mcps1.2.7.1.4"><p id="p259112174612"><a name="p259112174612"></a><a name="p259112174612"></a><strong id="b459110214610"><a name="b459110214610"></a><a name="b459110214610"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="11.41%" id="mcps1.2.7.1.5"><p id="p779617012111"><a name="p779617012111"></a><a name="p779617012111"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.080000000000002%" id="mcps1.2.7.1.6"><p id="p1659132144619"><a name="p1659132144619"></a><a name="p1659132144619"></a><strong id="b659142134611"><a name="b659142134611"></a><a name="b659142134611"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row15914212462"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p4727143742618"><a name="p4727143742618"></a><a name="p4727143742618"></a>observer</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p8361521182720"><a name="p8361521182720"></a><a name="p8361521182720"></a><a href="#ZH-CN_TOPIC_0000001453843276">LuqMseObserver</a></p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1024520183272"><a name="p1024520183272"></a><a name="p1024520183272"></a>torch.quantization.ObserverBase</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p133241515273"><a name="p133241515273"></a><a name="p133241515273"></a>LuqMseObserver</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p137961803211"><a name="p137961803211"></a><a name="p137961803211"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p1992231014270"><a name="p1992231014270"></a><a name="p1992231014270"></a>否</p>
</td>
</tr>
<tr id="row197271437172619"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p12515103272610"><a name="p12515103272610"></a><a name="p12515103272610"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p10361122112713"><a name="p10361122112713"></a><a name="p10361122112713"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p72451318102719"><a name="p72451318102719"></a><a name="p72451318102719"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p17321715102710"><a name="p17321715102710"></a><a name="p17321715102710"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p57968012118"><a name="p57968012118"></a><a name="p57968012118"></a>[8~16]整数</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p96791176349"><a name="p96791176349"></a><a name="p96791176349"></a>否</p>
</td>
</tr>
<tr id="row1551493262613"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p761952702618"><a name="p761952702618"></a><a name="p761952702618"></a>max_value_eps</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p113611321112717"><a name="p113611321112717"></a><a name="p113611321112717"></a>max_value的最小值</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1924561852716"><a name="p1924561852716"></a><a name="p1924561852716"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1532151512277"><a name="p1532151512277"></a><a name="p1532151512277"></a>0.00038928920371275036</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p11796008217"><a name="p11796008217"></a><a name="p11796008217"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p179227104273"><a name="p179227104273"></a><a name="p179227104273"></a>否</p>
</td>
</tr>
</tbody>
</table>

**表 2**  LuqWeightFakeQuantize

<a name="table5722102013544"></a>
<table><thead align="left"><tr id="row772212035417"><th class="cellrowborder" valign="top" width="15.898410158984102%" id="mcps1.2.7.1.1"><p id="p1858914816119"><a name="p1858914816119"></a><a name="p1858914816119"></a><strong id="b10589124819120"><a name="b10589124819120"></a><a name="b10589124819120"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="22.427757224277574%" id="mcps1.2.7.1.2"><p id="p16645173795618"><a name="p16645173795618"></a><a name="p16645173795618"></a><strong id="b17589134819112"><a name="b17589134819112"></a><a name="b17589134819112"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="22.83771622837716%" id="mcps1.2.7.1.3"><p id="p106451437165616"><a name="p106451437165616"></a><a name="p106451437165616"></a><strong id="b185901348515"><a name="b185901348515"></a><a name="b185901348515"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.60813918608139%" id="mcps1.2.7.1.4"><p id="p206455379566"><a name="p206455379566"></a><a name="p206455379566"></a><strong id="b659024812120"><a name="b659024812120"></a><a name="b659024812120"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="9.839016098390161%" id="mcps1.2.7.1.5"><p id="p8590114812112"><a name="p8590114812112"></a><a name="p8590114812112"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.388961103889612%" id="mcps1.2.7.1.6"><p id="p136461637175613"><a name="p136461637175613"></a><a name="p136461637175613"></a><strong id="b19590144813118"><a name="b19590144813118"></a><a name="b19590144813118"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row2723172075418"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p1272322045416"><a name="p1272322045416"></a><a name="p1272322045416"></a>observer</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p117231520115413"><a name="p117231520115413"></a><a name="p117231520115413"></a><a href="#ZH-CN_TOPIC_0000001453843276">LuqMseObserver</a></p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p1672372025419"><a name="p1672372025419"></a><a name="p1672372025419"></a>torch.quantization.ObserverBase</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p1972392005415"><a name="p1972392005415"></a><a name="p1972392005415"></a>LuqMseObserver</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p164018618211"><a name="p164018618211"></a><a name="p164018618211"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p11723820175410"><a name="p11723820175410"></a><a name="p11723820175410"></a>否</p>
</td>
</tr>
<tr id="row97231320185412"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p19723220165417"><a name="p19723220165417"></a><a name="p19723220165417"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p18723162019548"><a name="p18723162019548"></a><a name="p18723162019548"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p47231220105418"><a name="p47231220105418"></a><a name="p47231220105418"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p8723420165411"><a name="p8723420165411"></a><a name="p8723420165411"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p0401166122114"><a name="p0401166122114"></a><a name="p0401166122114"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p18723152014549"><a name="p18723152014549"></a><a name="p18723152014549"></a>否</p>
</td>
</tr>
<tr id="row1172317200545"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p197231820165416"><a name="p197231820165416"></a><a name="p197231820165416"></a>max_value_eps</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p67231720135417"><a name="p67231720135417"></a><a name="p67231720135417"></a>max_value的最小值</p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p1723162016542"><a name="p1723162016542"></a><a name="p1723162016542"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p572332065411"><a name="p572332065411"></a><a name="p572332065411"></a>0.00038928920371275036</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p3401561210"><a name="p3401561210"></a><a name="p3401561210"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p2723202016542"><a name="p2723202016542"></a><a name="p2723202016542"></a>否</p>
</td>
</tr>
</tbody>
</table>

#### LNQ权重量化算法<a name="ZH-CN_TOPIC_0000001976637449"></a>

4bit非均匀权重量化算法。

作用：该层权重量化配置。

**表 1**  LnqFakeQuantize

<a name="table9565113411218"></a>
<table><thead align="left"><tr id="row175654347124"><th class="cellrowborder" valign="top" width="15.960000000000003%" id="mcps1.2.7.1.1"><p id="p5565934141214"><a name="p5565934141214"></a><a name="p5565934141214"></a><strong id="b856533419121"><a name="b856533419121"></a><a name="b856533419121"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.860000000000003%" id="mcps1.2.7.1.2"><p id="p12566133414128"><a name="p12566133414128"></a><a name="p12566133414128"></a><strong id="b7566103481218"><a name="b7566103481218"></a><a name="b7566103481218"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="24.680000000000003%" id="mcps1.2.7.1.3"><p id="p75662034191218"><a name="p75662034191218"></a><a name="p75662034191218"></a><strong id="b17566143421211"><a name="b17566143421211"></a><a name="b17566143421211"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="19.01%" id="mcps1.2.7.1.4"><p id="p1156653431217"><a name="p1156653431217"></a><a name="p1156653431217"></a><strong id="b2056693451210"><a name="b2056693451210"></a><a name="b2056693451210"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="11.41%" id="mcps1.2.7.1.5"><p id="p195661234111212"><a name="p195661234111212"></a><a name="p195661234111212"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.080000000000002%" id="mcps1.2.7.1.6"><p id="p14566173471217"><a name="p14566173471217"></a><a name="p14566173471217"></a><strong id="b1566234161213"><a name="b1566234161213"></a><a name="b1566234161213"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row556615348122"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p205661934121220"><a name="p205661934121220"></a><a name="p205661934121220"></a>observer</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p7566034191220"><a name="p7566034191220"></a><a name="p7566034191220"></a><a href="#ZH-CN_TOPIC_0000001947911468">SnqObserver</a></p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p20566113471217"><a name="p20566113471217"></a><a name="p20566113471217"></a>torch.quantization.ObserverBase</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p105668349120"><a name="p105668349120"></a><a name="p105668349120"></a>SnqObserver</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p175660345129"><a name="p175660345129"></a><a name="p175660345129"></a>SnqObserver</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p10566034201215"><a name="p10566034201215"></a><a name="p10566034201215"></a>否</p>
</td>
</tr>
<tr id="row78018223166"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p168011722191618"><a name="p168011722191618"></a><a name="p168011722191618"></a>cluster_freq</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p1801112213163"><a name="p1801112213163"></a><a name="p1801112213163"></a>更新聚类中心的频率</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1180152231611"><a name="p1180152231611"></a><a name="p1180152231611"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p180122201612"><a name="p180122201612"></a><a name="p180122201612"></a>400</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p880115225169"><a name="p880115225169"></a><a name="p880115225169"></a>正整数</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p1680172212163"><a name="p1680172212163"></a><a name="p1680172212163"></a>否</p>
</td>
</tr>
<tr id="row11461351172116"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p546295112211"><a name="p546295112211"></a><a name="p546295112211"></a>max_iteration</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p1546218510215"><a name="p1546218510215"></a><a name="p1546218510215"></a>寻找聚类的最大迭代次数</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1346275116214"><a name="p1346275116214"></a><a name="p1346275116214"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p7462195119218"><a name="p7462195119218"></a><a name="p7462195119218"></a>1000</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p164622516218"><a name="p164622516218"></a><a name="p164622516218"></a>[500, 2000]整数</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p114621251162110"><a name="p114621251162110"></a><a name="p114621251162110"></a>否</p>
</td>
</tr>
<tr id="row695625562214"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p10956145519225"><a name="p10956145519225"></a><a name="p10956145519225"></a>min_distance</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p1095655572220"><a name="p1095655572220"></a><a name="p1095655572220"></a>寻找聚类的最小距离</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1995695512210"><a name="p1995695512210"></a><a name="p1995695512210"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p7956205517225"><a name="p7956205517225"></a><a name="p7956205517225"></a>1e-4</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p595625514226"><a name="p595625514226"></a><a name="p595625514226"></a>[1e-8, 1e-2]</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p13389202273316"><a name="p13389202273316"></a><a name="p13389202273316"></a>否</p>
</td>
</tr>
<tr id="row1736351013256"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p13364191012513"><a name="p13364191012513"></a><a name="p13364191012513"></a>clip_max</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p93646109259"><a name="p93646109259"></a><a name="p93646109259"></a>学习的边界初始值</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p93646100251"><a name="p93646100251"></a><a name="p93646100251"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p20364410152519"><a name="p20364410152519"></a><a name="p20364410152519"></a>3.0</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p03641510162518"><a name="p03641510162518"></a><a name="p03641510162518"></a>大于0</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p48181622173315"><a name="p48181622173315"></a><a name="p48181622173315"></a>否</p>
</td>
</tr>
<tr id="row115661634141218"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p17566163410121"><a name="p17566163410121"></a><a name="p17566163410121"></a>symmetric</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p756617341127"><a name="p756617341127"></a><a name="p756617341127"></a>是否对称</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p87315163315"><a name="p87315163315"></a><a name="p87315163315"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1697985143314"><a name="p1697985143314"></a><a name="p1697985143314"></a>False</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p9566153491215"><a name="p9566153491215"></a><a name="p9566153491215"></a>True、False</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p1156653431212"><a name="p1156653431212"></a><a name="p1156653431212"></a>否</p>
</td>
</tr>
</tbody>
</table>

#### Fixed量化算法<a name="ZH-CN_TOPIC_0000001564771386"></a>

FixedFakeQuantize分为数据和权重量化算法

**表 1**  FixedFakeQuantize 数据量化算法参数

<a name="table11590223462"></a>
<table><thead align="left"><tr id="row1059092134620"><th class="cellrowborder" valign="top" width="15.960000000000003%" id="mcps1.2.7.1.1"><p id="p2059114274618"><a name="p2059114274618"></a><a name="p2059114274618"></a><strong id="b55910214617"><a name="b55910214617"></a><a name="b55910214617"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.860000000000003%" id="mcps1.2.7.1.2"><p id="p1559110210465"><a name="p1559110210465"></a><a name="p1559110210465"></a><strong id="b3591127461"><a name="b3591127461"></a><a name="b3591127461"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="24.680000000000003%" id="mcps1.2.7.1.3"><p id="p55913211463"><a name="p55913211463"></a><a name="p55913211463"></a><strong id="b105915214464"><a name="b105915214464"></a><a name="b105915214464"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="19.01%" id="mcps1.2.7.1.4"><p id="p259112174612"><a name="p259112174612"></a><a name="p259112174612"></a><strong id="b459110214610"><a name="b459110214610"></a><a name="b459110214610"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="11.41%" id="mcps1.2.7.1.5"><p id="p779617012111"><a name="p779617012111"></a><a name="p779617012111"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.080000000000002%" id="mcps1.2.7.1.6"><p id="p1659132144619"><a name="p1659132144619"></a><a name="p1659132144619"></a><strong id="b659142134611"><a name="b659142134611"></a><a name="b659142134611"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row15914212462"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p4727143742618"><a name="p4727143742618"></a><a name="p4727143742618"></a>scale</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p64709211412"><a name="p64709211412"></a><a name="p64709211412"></a>量化系数</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1024520183272"><a name="p1024520183272"></a><a name="p1024520183272"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p133241515273"><a name="p133241515273"></a><a name="p133241515273"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p137961803211"><a name="p137961803211"></a><a name="p137961803211"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p1992231014270"><a name="p1992231014270"></a><a name="p1992231014270"></a>是</p>
</td>
</tr>
<tr id="row197271437172619"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p12515103272610"><a name="p12515103272610"></a><a name="p12515103272610"></a>zero_point</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p10361122112713"><a name="p10361122112713"></a><a name="p10361122112713"></a>量化零点值</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p72451318102719"><a name="p72451318102719"></a><a name="p72451318102719"></a>float 或 int</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p17321715102710"><a name="p17321715102710"></a><a name="p17321715102710"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p57968012118"><a name="p57968012118"></a><a name="p57968012118"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p96791176349"><a name="p96791176349"></a><a name="p96791176349"></a>是</p>
</td>
</tr>
<tr id="row1551493262613"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p761952702618"><a name="p761952702618"></a><a name="p761952702618"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p113611321112717"><a name="p113611321112717"></a><a name="p113611321112717"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1924561852716"><a name="p1924561852716"></a><a name="p1924561852716"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1532151512277"><a name="p1532151512277"></a><a name="p1532151512277"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p11796008217"><a name="p11796008217"></a><a name="p11796008217"></a>[4~16]整数</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p179227104273"><a name="p179227104273"></a><a name="p179227104273"></a>否</p>
</td>
</tr>
</tbody>
</table>

**表 2**  FixedFakeQuantize 权重量化算法参数

<a name="table5722102013544"></a>
<table><thead align="left"><tr id="row772212035417"><th class="cellrowborder" valign="top" width="15.898410158984102%" id="mcps1.2.7.1.1"><p id="p1858914816119"><a name="p1858914816119"></a><a name="p1858914816119"></a><strong id="b10589124819120"><a name="b10589124819120"></a><a name="b10589124819120"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="22.427757224277574%" id="mcps1.2.7.1.2"><p id="p16645173795618"><a name="p16645173795618"></a><a name="p16645173795618"></a><strong id="b17589134819112"><a name="b17589134819112"></a><a name="b17589134819112"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="22.83771622837716%" id="mcps1.2.7.1.3"><p id="p106451437165616"><a name="p106451437165616"></a><a name="p106451437165616"></a><strong id="b185901348515"><a name="b185901348515"></a><a name="b185901348515"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.60813918608139%" id="mcps1.2.7.1.4"><p id="p206455379566"><a name="p206455379566"></a><a name="p206455379566"></a><strong id="b659024812120"><a name="b659024812120"></a><a name="b659024812120"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="9.839016098390161%" id="mcps1.2.7.1.5"><p id="p8590114812112"><a name="p8590114812112"></a><a name="p8590114812112"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.388961103889612%" id="mcps1.2.7.1.6"><p id="p136461637175613"><a name="p136461637175613"></a><a name="p136461637175613"></a><strong id="b19590144813118"><a name="b19590144813118"></a><a name="b19590144813118"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row2723172075418"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p1272322045416"><a name="p1272322045416"></a><a name="p1272322045416"></a>scale</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p117231520115413"><a name="p117231520115413"></a><a name="p117231520115413"></a>量化系数</p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p1672372025419"><a name="p1672372025419"></a><a name="p1672372025419"></a>List：[float, float] 或 float</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p1972392005415"><a name="p1972392005415"></a><a name="p1972392005415"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p164018618211"><a name="p164018618211"></a><a name="p164018618211"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p11723820175410"><a name="p11723820175410"></a><a name="p11723820175410"></a>是</p>
</td>
</tr>
<tr id="row1172317200545"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p197231820165416"><a name="p197231820165416"></a><a name="p197231820165416"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p67231720135417"><a name="p67231720135417"></a><a name="p67231720135417"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p1723162016542"><a name="p1723162016542"></a><a name="p1723162016542"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p572332065411"><a name="p572332065411"></a><a name="p572332065411"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p3401561210"><a name="p3401561210"></a><a name="p3401561210"></a>[4, 8]整数</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p2723202016542"><a name="p2723202016542"></a><a name="p2723202016542"></a>否</p>
</td>
</tr>
</tbody>
</table>

示例：

```
{
    "maxpool":{
        "quant_enable":true,
        "activation_quant_params":[
            {
                "quantizer":"FixedFakeQuantize",
                "quantizer_args":{
                    "scale":0.0118393,
                    "zero_point":-128.0,
                    "num_bits":8,
                }
            }
        ]
    },
    "conv1":{
        "quant_enable":true,
        "activation_quant_params":[
            {
                "quantizer": "FixedFakeQuantize",
                "quantizer_args": {
                    "scale": 0.0061145,
                    "zero_point": -128.0,
                    "num_bits": 8,
                }
            }
        ],
        "weight_quant_params":{
                "quantizer":"FixedFakeQuantize",
                "quantizer_args":{
                    "scale":[0.010429775, 0.009767545],
                    "num_bits":8,
                }
            }
    },
}
```

#### Learnable量化算法<a name="ZH-CN_TOPIC_0000001582674894"></a>

LearnableFakeQuantize分为数据和权重量化算法，数据量化算法支持的observer有BrentoObserver、QuantileObserver和BruthSearchObserver，权重量化算法支持的observer有OCTAVObserver，暂不支持其它的observer，并且LearnableFakeQuantize支持的四个observer不支持其它的quantizer，请勿混用。Learnable量化算法仅支持量化重训。

**表 1**  LearnableActFakeQuantize数据量化算法参数

<a name="table11590223462"></a>
<table><thead align="left"><tr id="row1059092134620"><th class="cellrowborder" valign="top" width="15.960000000000003%" id="mcps1.2.7.1.1"><p id="p2059114274618"><a name="p2059114274618"></a><a name="p2059114274618"></a><strong id="b55910214617"><a name="b55910214617"></a><a name="b55910214617"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.860000000000003%" id="mcps1.2.7.1.2"><p id="p1559110210465"><a name="p1559110210465"></a><a name="p1559110210465"></a><strong id="b3591127461"><a name="b3591127461"></a><a name="b3591127461"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="24.680000000000003%" id="mcps1.2.7.1.3"><p id="p55913211463"><a name="p55913211463"></a><a name="p55913211463"></a><strong id="b105915214464"><a name="b105915214464"></a><a name="b105915214464"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="19.01%" id="mcps1.2.7.1.4"><p id="p259112174612"><a name="p259112174612"></a><a name="p259112174612"></a><strong id="b459110214610"><a name="b459110214610"></a><a name="b459110214610"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="11.41%" id="mcps1.2.7.1.5"><p id="p779617012111"><a name="p779617012111"></a><a name="p779617012111"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.080000000000002%" id="mcps1.2.7.1.6"><p id="p1659132144619"><a name="p1659132144619"></a><a name="p1659132144619"></a><strong id="b659142134611"><a name="b659142134611"></a><a name="b659142134611"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row15914212462"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p4727143742618"><a name="p4727143742618"></a><a name="p4727143742618"></a>observer</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p64709211412"><a name="p64709211412"></a><a name="p64709211412"></a>num_bits=4:BrentoObserver,BruthSearchObserver;num_bits=8:QuantileObserver</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1024520183272"><a name="p1024520183272"></a><a name="p1024520183272"></a>str</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p133241515273"><a name="p133241515273"></a><a name="p133241515273"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p137961803211"><a name="p137961803211"></a><a name="p137961803211"></a>[BrentoObserver,BruthSearchObserver QuantileObserver]</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p1992231014270"><a name="p1992231014270"></a><a name="p1992231014270"></a>否</p>
</td>
</tr>
<tr id="row197271437172619"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p12515103272610"><a name="p12515103272610"></a><a name="p12515103272610"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p10361122112713"><a name="p10361122112713"></a><a name="p10361122112713"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p72451318102719"><a name="p72451318102719"></a><a name="p72451318102719"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p17321715102710"><a name="p17321715102710"></a><a name="p17321715102710"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p6226637115019"><a name="p6226637115019"></a><a name="p6226637115019"></a>[4, 8]整数</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p96791176349"><a name="p96791176349"></a><a name="p96791176349"></a>否</p>
</td>
</tr>
<tr id="row1551493262613"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p761952702618"><a name="p761952702618"></a><a name="p761952702618"></a>fixed_min</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p113611321112717"><a name="p113611321112717"></a><a name="p113611321112717"></a>截断量化算法最小值固定为0</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p1924561852716"><a name="p1924561852716"></a><a name="p1924561852716"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1532151512277"><a name="p1532151512277"></a><a name="p1532151512277"></a>False</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p11796008217"><a name="p11796008217"></a><a name="p11796008217"></a>[True, False]</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p179227104273"><a name="p179227104273"></a><a name="p179227104273"></a>否</p>
</td>
</tr>
<tr id="row414014168483"><td class="cellrowborder" valign="top" width="15.960000000000003%" headers="mcps1.2.7.1.1 "><p id="p10140516134817"><a name="p10140516134817"></a><a name="p10140516134817"></a>symmetric</p>
</td>
<td class="cellrowborder" valign="top" width="18.860000000000003%" headers="mcps1.2.7.1.2 "><p id="p51401716114810"><a name="p51401716114810"></a><a name="p51401716114810"></a>是否对称</p>
</td>
<td class="cellrowborder" valign="top" width="24.680000000000003%" headers="mcps1.2.7.1.3 "><p id="p714118167483"><a name="p714118167483"></a><a name="p714118167483"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="19.01%" headers="mcps1.2.7.1.4 "><p id="p1714113169484"><a name="p1714113169484"></a><a name="p1714113169484"></a>False</p>
</td>
<td class="cellrowborder" valign="top" width="11.41%" headers="mcps1.2.7.1.5 "><p id="p1914110164481"><a name="p1914110164481"></a><a name="p1914110164481"></a>[True, False]</p>
</td>
<td class="cellrowborder" valign="top" width="10.080000000000002%" headers="mcps1.2.7.1.6 "><p id="p414181604810"><a name="p414181604810"></a><a name="p414181604810"></a>否</p>
</td>
</tr>
</tbody>
</table>

**表 2**  LearnableWtFakeQuantize权重量化算法参数

<a name="table5722102013544"></a>
<table><thead align="left"><tr id="row772212035417"><th class="cellrowborder" valign="top" width="15.898410158984102%" id="mcps1.2.7.1.1"><p id="p1858914816119"><a name="p1858914816119"></a><a name="p1858914816119"></a><strong id="b10589124819120"><a name="b10589124819120"></a><a name="b10589124819120"></a>参数名</strong></p>
</th>
<th class="cellrowborder" valign="top" width="22.427757224277574%" id="mcps1.2.7.1.2"><p id="p16645173795618"><a name="p16645173795618"></a><a name="p16645173795618"></a><strong id="b17589134819112"><a name="b17589134819112"></a><a name="b17589134819112"></a>参数说明</strong></p>
</th>
<th class="cellrowborder" valign="top" width="22.83771622837716%" id="mcps1.2.7.1.3"><p id="p106451437165616"><a name="p106451437165616"></a><a name="p106451437165616"></a><strong id="b185901348515"><a name="b185901348515"></a><a name="b185901348515"></a>类型</strong></p>
</th>
<th class="cellrowborder" valign="top" width="18.60813918608139%" id="mcps1.2.7.1.4"><p id="p206455379566"><a name="p206455379566"></a><a name="p206455379566"></a><strong id="b659024812120"><a name="b659024812120"></a><a name="b659024812120"></a>默认值</strong></p>
</th>
<th class="cellrowborder" valign="top" width="9.839016098390161%" id="mcps1.2.7.1.5"><p id="p8590114812112"><a name="p8590114812112"></a><a name="p8590114812112"></a>参数范围</p>
</th>
<th class="cellrowborder" valign="top" width="10.388961103889612%" id="mcps1.2.7.1.6"><p id="p136461637175613"><a name="p136461637175613"></a><a name="p136461637175613"></a><strong id="b19590144813118"><a name="b19590144813118"></a><a name="b19590144813118"></a>是否必填</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row18561152418544"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p1837072316545"><a name="p1837072316545"></a><a name="p1837072316545"></a>observer</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p2893847155413"><a name="p2893847155413"></a><a name="p2893847155413"></a>OCTAVObserver</p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p1937017231540"><a name="p1937017231540"></a><a name="p1937017231540"></a>str</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p3370142316544"><a name="p3370142316544"></a><a name="p3370142316544"></a>OCTAVObserver</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p1602457135412"><a name="p1602457135412"></a><a name="p1602457135412"></a>无</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p737072305412"><a name="p737072305412"></a><a name="p737072305412"></a>否</p>
</td>
</tr>
<tr id="row17561152445414"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p1370162395420"><a name="p1370162395420"></a><a name="p1370162395420"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p1237002314543"><a name="p1237002314543"></a><a name="p1237002314543"></a>量化位宽</p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p143701523165417"><a name="p143701523165417"></a><a name="p143701523165417"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p537010233543"><a name="p537010233543"></a><a name="p537010233543"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p83701323105413"><a name="p83701323105413"></a><a name="p83701323105413"></a>[4, 8]整数</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p63701232548"><a name="p63701232548"></a><a name="p63701232548"></a>否</p>
</td>
</tr>
<tr id="row125619249549"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p123709234544"><a name="p123709234544"></a><a name="p123709234544"></a>channel_wise</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p3370122345417"><a name="p3370122345417"></a><a name="p3370122345417"></a>是否对每个channel采用不同的量化因子</p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p1937092311546"><a name="p1937092311546"></a><a name="p1937092311546"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p1370123155413"><a name="p1370123155413"></a><a name="p1370123155413"></a>True</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p4370142305418"><a name="p4370142305418"></a><a name="p4370142305418"></a>[True, False]</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p1337062317544"><a name="p1337062317544"></a><a name="p1337062317544"></a>否</p>
</td>
</tr>
<tr id="row15561132410541"><td class="cellrowborder" valign="top" width="15.898410158984102%" headers="mcps1.2.7.1.1 "><p id="p104309282551"><a name="p104309282551"></a><a name="p104309282551"></a>channel_len</p>
</td>
<td class="cellrowborder" valign="top" width="22.427757224277574%" headers="mcps1.2.7.1.2 "><p id="p4370023105415"><a name="p4370023105415"></a><a name="p4370023105415"></a>通道长度(无需手动配置)</p>
</td>
<td class="cellrowborder" valign="top" width="22.83771622837716%" headers="mcps1.2.7.1.3 "><p id="p337052355416"><a name="p337052355416"></a><a name="p337052355416"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="18.60813918608139%" headers="mcps1.2.7.1.4 "><p id="p737022365415"><a name="p737022365415"></a><a name="p737022365415"></a>1</p>
</td>
<td class="cellrowborder" valign="top" width="9.839016098390161%" headers="mcps1.2.7.1.5 "><p id="p133719233547"><a name="p133719233547"></a><a name="p133719233547"></a>int</p>
</td>
<td class="cellrowborder" valign="top" width="10.388961103889612%" headers="mcps1.2.7.1.6 "><p id="p6371423175414"><a name="p6371423175414"></a><a name="p6371423175414"></a>否</p>
</td>
</tr>
</tbody>
</table>

示例：

```
{
    "features_9_conv_2":{
        "quant_enable":true,
        "activation_quant_params":[
            {
                "quantizer":"LearnableFakeQuantize",
                "quantizer_args":{
                    "num_bits":4,
                    "fixed_min":true,
                    "symmetric":false,
                    "observer":"BrentoObserver"
                }
            }
        ],
        "weight_quant_params":{
            "quantizer":"LearnableFakeQuantize",
            "quantizer_args":{
                "num_bits":4,
                "channel_wise":true,
                "channel_len":64,
                "observer":"OCTAVObserver"
            }
        }
    },
    "flatten":{
        "quant_enable":true,
        "activation_quant_params":[
            {
                "quantizer":"LearnableFakeQuantize",
                "quantizer_args":{
                    "num_bits":4,
                    "fixed_min":true,
                    "symmetric":false,
                    "observer":"BrentoObserver"
                }
            }
        ]
    }
}
```

### 自定义量化算法<a name="ZH-CN_TOPIC_0000001447502752"></a>

本版本对用户自定义量化算法完全开放，算法满足如下条件即可使用：

1.  线性量化算法, 量化到torch.qint \(quint不支持\)
2.  带有scale和zero\_point属性
3.  带有quant\_min和quant\_max属性\(可选，不带时按照\(-128, 127\)处理\)

自定义算法以包名发现，即时注册的方式引入，将算法类的完整包名配置到quantizer字段，将类需要的初始化属性配置到quantizer\_args字段\(属性中有复杂类型也用包名\)，就能实时注册到AMCT中使用。

以torch.quantization.FakeQuantize为例，修改量化配置文件config.json或者简易量化配置文件\(参考sample中的custom\_quantize.yml\)即可实现：

```
"conv1": {
    "quant_enable": true,
    "activation_quant_params": [
        {
            "quantizer": "torch.quantization.FakeQuantize",
            "quantizer_args": {
                "observer": "torch.quantization.PerChannelMinMaxObserver",
                "quant_min": -128,
                "quant_max": 127,
                "dtype": "torch.qint8",
                "qscheme": "torch.per_channel_symmetric",
                "reduce_range": false
                "ch_axis": 0
            }
        },
        {
            "quantizer": "torch.quantization.FakeQuantize",
            "quantizer_args": {
                "observer": "torch.quantization.MovingAverageMinMaxObserver",
                "quant_min": -128,
                "quant_max": 127,
                "dtype": "torch.qint8",
                "qscheme": "torch.per_tensor_affine",
                "reduce_range": false
            }
        }
    ]
}
```

>![](public_sys-resources/icon-notice.gif) **须知：** 
>此特性具有过高的开放和灵活性，AMCT无法知道自定义算法内部的功能正确与否，推荐使用基于torch.quantization.FakeQuantizeBase拓展的算法子类。

## 工具实现的融合功能<a name="ZH-CN_TOPIC_0000001446989978"></a>

当前该工具主要实现的融合功能包括：

-   Conv2d+Batchnorm2d/SyncBatchnorm2d融合：在模型保存阶段进行融合成Conv2d算子。
-   量化层之间的融合比如：Dequant反量化和Quant量化算子会融合成ReQuant重量化算子。

## 量化误差分析<a name="ZH-CN_TOPIC_0000001847125189"></a>

AMCT提供量化误差分析功能，可对模型进行单层量化敏感度分析和整体模型量化分析，通过可视化每层量化敏感度和每层数据分布，指出模型中存在的敏感层以及整体量化误差分布。

-   **[误差分析功能](#ZH-CN_TOPIC_0000001800487976)**  

-   **[误差分析示例](#ZH-CN_TOPIC_0000001800328228)**  

-   **[误差原因](#ZH-CN_TOPIC_0000002005433320)**  

### 误差分析功能<a name="ZH-CN_TOPIC_0000001800487976"></a>

本章介绍量化误差分析功能，我们提供四种方式帮助对模型进行误差分析，分别是layerwise\_analyze、graphwise\_analyze、statistical\_analyze、single\_op\_analyze和analyze方式，建议先按照layerwise\_analyze到analyze顺序分析使用。

1.  layerwise\_analyze：分析网络中单独的量化层对网络输出的影响情况，该方法分析的误差不是累计的，会遍历量化模型中的一层，并计算量化该层后模型的输出，每层量化的结果会最终可视化折线和表格包含在Sensitivity Analysis（敏感度分析）页面中，使用该方法会生成一个layerwise\_analysis\_report.html文件，直接从浏览器打开即可看到分析情况，接口使用可参考[QuantAnalyzer](#ZH-CN_TOPIC_0000001849905137)。

    **图 1**  layerwise\_analyze 敏感度分析结果图<a name="fig1751810571433"></a>  
    ![](figures/layerwise_analyze-敏感度分析结果图.png "layerwise_analyze-敏感度分析结果图")

    其中layer\_name对应的是某算子输入的量化插层的名字，sensitive\_metric的值反映该算子输入量化和权重量化（仅Conv2d、ConvTranspose2d和Linear有权重量化）对网络输出的影响，复制layer\_name在quant.svg中搜索量化插层，该插层连接的下一个算子就是要量化的算子，该算子图节点第一行就是算子名，可以在简易量化配置yaml文件或quant.json中，用这个算子名字配置该算子的量化配置。

    **图 2**  quant.svg<a name="fig15711173773513"></a>  
    ![](figures/quant-svg.png "quant-svg")

2.  graphwise\_analyze：分析网络中的每层的fakequant和realquant输出分别对浮点的余弦相似度情况。使用该方法会生成一个graphwise\_analysis\_report.html文件，直接从浏览器打开即可看到分析情况，接口使用可参考[QuantAnalyzer](#ZH-CN_TOPIC_0000001849905137)。其中html文件包含以下页面：

    Cosine Similarity（余弦相似度）页面，该页面包含两条曲线，fakequant和realquant分别对浮点的余弦相似度曲线。

    **图 3**  graphwise\_analyze余弦相似度结果图<a name="fig462913247485"></a>  
    ![](figures/graphwise_analyze余弦相似度结果图.png "graphwise_analyze余弦相似度结果图")

3.  statistical\_analyze：遍历量化前后模型的每层输出，并统计每一层量化前后的输出以及权重的统计分布情况和可视化直方图，会在对应路径生成statistic.csv和statistic\_analysis\_report.html，推荐在使用graphwise\_analyze时，需要查看输出层里面详细的值，可调用statistical\_analyse 辅助分析，接口使用可参考[QuantAnalyzer](#ZH-CN_TOPIC_0000001849905137)。

    **图 4**  statistical\_analyze对应量化前后模型每层输出csv<a name="fig391952817157"></a>  
    
    ![](figures/zh-cn_image_0000001945131569.png)

    **图 5**  每层输出和权重输出可视化直方图<a name="fig65238311415"></a>  
    
    ![](figures/zh-cn_image_0000002084740102.png)

    **表 1**  statistic.csv 量化前后权重和输出层的具体数据信息说明

    <a name="table1991914283154"></a>
    <table><thead align="left"><tr id="row1292052814157"><th class="cellrowborder" valign="top" width="45.95%" id="mcps1.2.3.1.1"><p id="p1192011280155"><a name="p1192011280155"></a><a name="p1192011280155"></a>表格信息</p>
    </th>
    <th class="cellrowborder" valign="top" width="54.05%" id="mcps1.2.3.1.2"><p id="p11920928181511"><a name="p11920928181511"></a><a name="p11920928181511"></a>说明</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row5920122817156"><td class="cellrowborder" valign="top" width="45.95%" headers="mcps1.2.3.1.1 "><p id="p16920142871516"><a name="p16920142871516"></a><a name="p16920142871516"></a>Var Name</p>
    </td>
    <td class="cellrowborder" valign="top" width="54.05%" headers="mcps1.2.3.1.2 "><p id="p19920192821519"><a name="p19920192821519"></a><a name="p19920192821519"></a>层的名称（有输出层和权重层2种类型）</p>
    </td>
    </tr>
    <tr id="row203460115399"><td class="cellrowborder" valign="top" width="45.95%" headers="mcps1.2.3.1.1 "><p id="p12346121193913"><a name="p12346121193913"></a><a name="p12346121193913"></a>Var Type</p>
    </td>
    <td class="cellrowborder" valign="top" width="54.05%" headers="mcps1.2.3.1.2 "><p id="p534619117392"><a name="p534619117392"></a><a name="p534619117392"></a>层的输出或权重</p>
    </td>
    </tr>
    <tr id="row29209288159"><td class="cellrowborder" valign="top" width="45.95%" headers="mcps1.2.3.1.1 "><p id="p19208284152"><a name="p19208284152"></a><a name="p19208284152"></a>FP Min</p>
    </td>
    <td class="cellrowborder" valign="top" width="54.05%" headers="mcps1.2.3.1.2 "><p id="p89200289155"><a name="p89200289155"></a><a name="p89200289155"></a>量化前输出层/权重层的最小值</p>
    </td>
    </tr>
    <tr id="row1692010284152"><td class="cellrowborder" valign="top" width="45.95%" headers="mcps1.2.3.1.1 "><p id="p692032815157"><a name="p692032815157"></a><a name="p692032815157"></a>Quantized Min</p>
    </td>
    <td class="cellrowborder" valign="top" width="54.05%" headers="mcps1.2.3.1.2 "><p id="p1392032816150"><a name="p1392032816150"></a><a name="p1392032816150"></a>量化后输出层/权重层的最小值</p>
    </td>
    </tr>
    <tr id="row492052891513"><td class="cellrowborder" valign="top" width="45.95%" headers="mcps1.2.3.1.1 "><p id="p1992062816158"><a name="p1992062816158"></a><a name="p1992062816158"></a>FP Max</p>
    </td>
    <td class="cellrowborder" valign="top" width="54.05%" headers="mcps1.2.3.1.2 "><p id="p1592042851510"><a name="p1592042851510"></a><a name="p1592042851510"></a>量化前输出层/权重层的最大值</p>
    </td>
    </tr>
    <tr id="row1920142851517"><td class="cellrowborder" valign="top" width="45.95%" headers="mcps1.2.3.1.1 "><p id="p192013287153"><a name="p192013287153"></a><a name="p192013287153"></a>Quantized Max</p>
    </td>
    <td class="cellrowborder" valign="top" width="54.05%" headers="mcps1.2.3.1.2 "><p id="p7920152818152"><a name="p7920152818152"></a><a name="p7920152818152"></a>量化后输出层/权重层的最大值</p>
    </td>
    </tr>
    <tr id="row392020282152"><td class="cellrowborder" valign="top" width="45.95%" headers="mcps1.2.3.1.1 "><p id="p09201828171513"><a name="p09201828171513"></a><a name="p09201828171513"></a>FP Mean</p>
    </td>
    <td class="cellrowborder" valign="top" width="54.05%" headers="mcps1.2.3.1.2 "><p id="p89201428181518"><a name="p89201428181518"></a><a name="p89201428181518"></a>量化前输出层/权重层的平均值</p>
    </td>
    </tr>
    <tr id="row179207283152"><td class="cellrowborder" valign="top" width="45.95%" headers="mcps1.2.3.1.1 "><p id="p69202028161512"><a name="p69202028161512"></a><a name="p69202028161512"></a>Quantized Mean</p>
    </td>
    <td class="cellrowborder" valign="top" width="54.05%" headers="mcps1.2.3.1.2 "><p id="p592012831518"><a name="p592012831518"></a><a name="p592012831518"></a>量化后输出层/权重层的平均值</p>
    </td>
    </tr>
    <tr id="row39203281151"><td class="cellrowborder" valign="top" width="45.95%" headers="mcps1.2.3.1.1 "><p id="p1192032851516"><a name="p1192032851516"></a><a name="p1192032851516"></a>FP Std</p>
    </td>
    <td class="cellrowborder" valign="top" width="54.05%" headers="mcps1.2.3.1.2 "><p id="p39211528161518"><a name="p39211528161518"></a><a name="p39211528161518"></a>量化前输出层/权重层的方差值</p>
    </td>
    </tr>
    <tr id="row15921112881517"><td class="cellrowborder" valign="top" width="45.95%" headers="mcps1.2.3.1.1 "><p id="p1692112284154"><a name="p1692112284154"></a><a name="p1692112284154"></a>Quantized Std</p>
    </td>
    <td class="cellrowborder" valign="top" width="54.05%" headers="mcps1.2.3.1.2 "><p id="p39211028171520"><a name="p39211028171520"></a><a name="p39211028171520"></a>量化后输出层/权重层的方差值</p>
    </td>
    </tr>
    </tbody>
    </table>

    **表 2**  statistic\_analysis\_report.html 参数说明

    <a name="table148721829553"></a>
    <table><thead align="left"><tr id="row2087219295515"><th class="cellrowborder" valign="top" width="46.35%" id="mcps1.2.3.1.1"><p id="p1387212275517"><a name="p1387212275517"></a><a name="p1387212275517"></a>表格信息</p>
    </th>
    <th class="cellrowborder" valign="top" width="53.65%" id="mcps1.2.3.1.2"><p id="p17872726558"><a name="p17872726558"></a><a name="p17872726558"></a>说明</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row6872223556"><td class="cellrowborder" valign="top" width="46.35%" headers="mcps1.2.3.1.1 "><p id="p1387219265511"><a name="p1387219265511"></a><a name="p1387219265511"></a>float hist plot</p>
    </td>
    <td class="cellrowborder" valign="top" width="53.65%" headers="mcps1.2.3.1.2 "><p id="p1687315215516"><a name="p1687315215516"></a><a name="p1687315215516"></a>fp32的数据分布</p>
    </td>
    </tr>
    <tr id="row38731125553"><td class="cellrowborder" valign="top" width="46.35%" headers="mcps1.2.3.1.1 "><p id="p78731526557"><a name="p78731526557"></a><a name="p78731526557"></a>quant hist plot</p>
    </td>
    <td class="cellrowborder" valign="top" width="53.65%" headers="mcps1.2.3.1.2 "><p id="p1087319213555"><a name="p1087319213555"></a><a name="p1087319213555"></a>伪量化之后的fp32的数据分布</p>
    </td>
    </tr>
    <tr id="row7873727552"><td class="cellrowborder" valign="top" width="46.35%" headers="mcps1.2.3.1.1 "><p id="p1087342135512"><a name="p1087342135512"></a><a name="p1087342135512"></a>ape hist plot</p>
    </td>
    <td class="cellrowborder" valign="top" width="53.65%" headers="mcps1.2.3.1.2 "><p id="p6873324555"><a name="p6873324555"></a><a name="p6873324555"></a>绝对误差百分比数据分布，计算公式：abs(quant_fp32 - fp32) / abs(fp32)，注意：超过200%被截断为200%。</p>
    </td>
    </tr>
    </tbody>
    </table>

4.  single\_op\_analyze：分析网络中单算子量化对网络输出的影响情况，最终生成两个页面。
    -   Single Op quant With weight：分别量化带权重的单算子的数据、权重和数据权重同时量化对网络的影响，页面包含三种模式的余弦相似度的折线图和量化前后网络输出的余弦相似度（cos）、最大绝对误差（mae）和平均绝对百分比误差（mape:最大值为1）的表格。注意：matmul的第二路认为是权重，所以matmul的量化误差也在该页面中展示。
    -   Single Op Quant：每次只量化一个算子，查看单算子量化误差情况，如果该算子带权重，那么数据和权重同时量化。

5.  analyze：量化误差分析总接口，分析网络中的整体量化误差情况，包含前三种误差分析，使用该方法会生成一个quant\_analysis\_report.html文件，直接从浏览器打开即可看到分析情况，接口使用可参考[QuantAnalyzer](#ZH-CN_TOPIC_0000001849905137)。

    -   layerwise\_analyze：分析网络中单独的量化层对网络输出的影响情况。
    -   graphwise\_analyze：分析网络中的每层的量化输出对浮点的余弦相似度情况。
    -   statistical\_analyze：分析统计每一层量化前后的输出以及权重的统计分布情况。
    -   single\_op\_analyze：分析单算子量化前后误差情况

    >![](public_sys-resources/icon-caution.gif) **注意：** 
    >目前量化误差分析功能仅适用于分类和检测网，输入数据建议使用预处理数据，否则误差分析可能不准确。
    >仅在Cosine Similarity（余弦相似度）页面引入了realquant，其他分析报告中的量化均为fakequant。

### 误差分析示例<a name="ZH-CN_TOPIC_0000001800328228"></a>

以mobilenetv3\_small网络为例，先使用layerwise\_analyze得到单层量化误差的分析结果：

-   点击 Sensetive Analysis 页面，查看单层敏感度分析报告，报告分为折线图和对应数据表图，数据表图会有详细的名称和对应评估值。
-   在误差分析中，首先看敏感度分析的折线图：

    折线图的x轴是量化的层名称，y轴是开启此层量化前后输出结果的评估值，该方法分析的误差不是累计的，会遍历量化模型中的一层，并计算量化该层后模型的输出。

    如果存在某层相对其他层，值明显偏大，那可能此层量化影响结果，可能需要关闭此层量化层，再去评测精度。

    在mobilenetv3\_small网络中，[图1](#fig134641228173415)  敏感度分析的折线图 features\_0\_2\_post\_act\_real\_quantizer层的值明显比其他层的大，所以可以尝试在对应层采用高精或者关闭量化，去评估精度，看精度是否有提升。

    **图 1**  mobilenetv3\_small网络误差分析报告<a name="fig134641228173415"></a>  
    ![](figures/mobilenetv3_small网络误差分析报告.png "mobilenetv3_small网络误差分析报告")

    **表 1**  评估方式说明

    <a name="table9281546145914"></a>
    <table><thead align="left"><tr id="row192874625918"><th class="cellrowborder" valign="top" width="28.939999999999998%" id="mcps1.2.3.1.1"><p id="p42854618596"><a name="p42854618596"></a><a name="p42854618596"></a>评估方式</p>
    </th>
    <th class="cellrowborder" valign="top" width="71.06%" id="mcps1.2.3.1.2"><p id="p6282468598"><a name="p6282468598"></a><a name="p6282468598"></a>说明</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row152824615911"><td class="cellrowborder" valign="top" width="28.939999999999998%" headers="mcps1.2.3.1.1 "><p id="p1281468596"><a name="p1281468596"></a><a name="p1281468596"></a>余弦相似度 Cosine Similarity</p>
    </td>
    <td class="cellrowborder" valign="top" width="71.06%" headers="mcps1.2.3.1.2 "><p id="p182824616596"><a name="p182824616596"></a><a name="p182824616596"></a>进行余弦相似度算法比对出来的结果，范围：[-1,1]，比对的结果如果越接近1，表示两者的值越相近，越接近-1意味着两者的值越相反</p>
    </td>
    </tr>
    <tr id="row1628546195914"><td class="cellrowborder" valign="top" width="28.939999999999998%" headers="mcps1.2.3.1.1 "><p id="p228146145912"><a name="p228146145912"></a><a name="p228146145912"></a>敏感度评估 Sensetive Analysis</p>
    </td>
    <td class="cellrowborder" valign="top" width="71.06%" headers="mcps1.2.3.1.2 "><p id="p142874655916"><a name="p142874655916"></a><a name="p142874655916"></a>使用的是KL散度（ KullbackLeiblerDivergence ）敏感度分析：</p>
    <p id="p171811455162114"><a name="p171811455162114"></a><a name="p171811455162114"></a>衡量两个概率分布之间的相似性，两个概率分布越相近，KL散度越小，取值范围是0到无穷大。KL 散度越小，真实分布与近似分布之间的匹配越好</p>
    </td>
    </tr>
    </tbody>
    </table>

-   在输出层和权重层的可视化直方图中，会统计每一层的输出以及参数的统计分布情况，直方分布图可观察更具体的数值分布，将更清晰地了解网络的量化情况，可以将关闭 features\_0\_2\_post\_act\_real\_quantizer层的量化模型再去调用layerwise\_analyze和graphwise\_analyze接口，看最终敏感度和整体量化误差分布是否趋于一致。
-   详细的使用方法见[误差分析功能的使用介绍](#ZH-CN_TOPIC_0000002045410293)。

### 误差原因<a name="ZH-CN_TOPIC_0000002005433320"></a>

浮点数据先量化（quantize）再反量化（dequantize）还原浮点数据的过程。

**图 1**  伪量化计算图（scale=11.76，zero\_point=0）<a name="fig199217190410"></a>  
![](figures/伪量化计算图（scale-11-76-zero_point-0）.png "伪量化计算图（scale-11-76-zero_point-0）")

如[图1](#fig199217190410)某些值\(如 3.08/3.02 \)在量化到 INT8 后，都被分配了相同的值36。当值\(36\)反量化\(dequantize\)回FP32时，会丢失一些精度，变得无法再区分，这种现象被称为量化误差 。

通过比较原始值（original）和反量化值（dequantized）之间的差值来计算这个误差，如图[图2](#fig137723213418)所示。

**图 2**  量化误差<a name="fig137723213418"></a>  
![](figures/量化误差.png "量化误差")

常规情况位宽越低，量化误差越大。

但低比特量化有一个明显的缺点，那就是有离群值（outlier）时不太好处理。

假设有一个向量，其值如[图3](#fig347511241743)所示。

**图 3**  向量值<a name="fig347511241743"></a>  

![](figures/zh-cn_image_0000002042240260.png)

如果其中一个数值（value）远大于其他所有数值，该数值就可以被视作离群值（outlier）。 如果要量化这个向量的全部数值，那么所有较小的数值都将映射到相同的较低位表示，并因此失去它们的独特特性。

**图 4**  浮点数据量化到定点值映射图<a name="fig14348182613416"></a>  
![](figures/浮点数据量化到定点值映射图.png "浮点数据量化到定点值映射图")

-   **[权重分布](#ZH-CN_TOPIC_0000002041434961)**  

-   **[反量化溢出](#ZH-CN_TOPIC_0000002005275900)**  

#### 权重分布<a name="ZH-CN_TOPIC_0000002041434961"></a>

**图 1**  权重分布不均<a name="fig102171335115419"></a>  
![](figures/权重分布不均.png "权重分布不均")

误差原因：quant\_params\_recorded.txt中记录该层权重的scale为10.505216，从statistic.csv中记录该层权重的最小值为-12.089，最大值为7.722，从该层的直方图上可以看出，该层权重大部分值集中在0附近，而边缘值极少。

那么最小值经过量化：

-12.089 \* 10.505216 = -126.06

clip\(round\(-126.06\)，-128, 127\) = -126

再经过反量化：

-126 / 10.505216 = -11.99404

量化值-11.99404和伪量化值误差很小。

但是0附近的浮点小数经过上述过程之后，比如0.1经过量化为0，再反量化之后仍然为0，这时候，绝大部分值存量化误差，导致掉点。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>[图1](#fig102171335115419)展示的为linear的权重，该算子为权重pertensor量化，只有一个scale，而conv2d和deconv可能为perchannel量化，每个通道对应一个scale，权重直方图和statistic.csv仅统计整个权重的范围。

**图 2**  权重分布不均<a name="fig181961010112417"></a>  
![](figures/权重分布不均-0.png "权重分布不均-0")

[图2](#fig181961010112417)为权重的某一通道的数据分布，最大值为0.9496，最小值为0.003，但大部分值都在0.04以下，scale为0.007477，最大值是最小值的300倍左右，8bit的量化范围在-128到127，量化域无法表示浮点较小值。从而导致量化误差。该数据的量化过程展示如下：

-   最大值0.9496，经过量化和反量化clip\(round\(0.9496 / 0.007477\)\) / 0.007477 = 0.949579，误差极小。
-   量化之后被round成0的最小值0.499，但是小于 0.499 \* 0.007477 = 0.00373的值都被量化成0，导致量化误差。

解决方法：

1.  在保证精度的情况下将，权重clip在大部分值所在的区域，减少边缘较大值存在。
2.  微调浮点模型，通过一些训练track，比如权重正则化，避免权重过大，分布不均。
3.  QAT重训。

#### 反量化溢出<a name="ZH-CN_TOPIC_0000002005275900"></a>

数据高精时，数据量化系数的倒数会变小，反量化系数（dequant\_scale）等于数据量化系数倒数乘以权重量化系数的倒数也会跟着变小。

1.  定点bias类型为INT32，浮点bias除以反量化系数就有可能超出INT32的范围从而被截断导致量化误差。
2.  反量化系数如果超过FLT\_EPSILON（浮点小数能表示的最小值1.19209290 \* 1e-7），会被截断在FLT\_EPSILON。

解决方法：

1.  数据高精位宽可以选择\[9-15\]bit，避免16bit可能出现的溢出。
2.  权重量化配置使用pertensor量化（channel\_wise: False），一般perchannel量化的精度较高。
3.  当bias较大时提高权重量化配置的的eps（最小截断值）。
4.  将下一个的算子的量化开关打开，反量化与下一个算子的量化将会变为重量化，从而降低溢出风险。

# Transformer加速<a name="ZH-CN_TOPIC_0000001738115477"></a>

-   **[简介](#ZH-CN_TOPIC_0000001737961181)**  

-   **[安装](#ZH-CN_TOPIC_0000001738121065)**  

-   **[picovision.nn.models](#ZH-CN_TOPIC_0000001737961185)**  

-   **[picovision.models](#ZH-CN_TOPIC_0000001738121069)**  

## 简介<a name="ZH-CN_TOPIC_0000001737961181"></a>

为了加速Transformer的模型，SVP NPU提供名为Picovision的Python增强包，该工具包提供以下主要功能和示例。

-   提供亲和当前硬件平台的算子和Backbone实现
-   和AMCT工具配合，在Transformer模型上提供无缝的模型压缩用户体验
-   网络加速和量化部署示例, 如SwinTransformer、MOTRv2等

## 安装<a name="ZH-CN_TOPIC_0000001738121065"></a>

-   **[软件包](#ZH-CN_TOPIC_0000001689962442)**  

-   **[安装](#ZH-CN_TOPIC_0000001690122178)**  

### 软件包<a name="ZH-CN_TOPIC_0000001689962442"></a>

Picovision由一个收录算子和Backbone的Python包和一个Sample包组成。

**表 1**  Picovision软件包内容

<a name="table112mcpsimp"></a>
<table><thead align="left"><tr id="row124mcpsimp"><th class="cellrowborder" valign="top" width="17%" id="mcps1.2.4.1.1"><p id="p126mcpsimp"><a name="p126mcpsimp"></a><a name="p126mcpsimp"></a>一级目录</p>
</th>
<th class="cellrowborder" valign="top" width="41.6%" id="mcps1.2.4.1.2"><p id="p128mcpsimp"><a name="p128mcpsimp"></a><a name="p128mcpsimp"></a>二级目录</p>
</th>
<th class="cellrowborder" valign="top" width="41.4%" id="mcps1.2.4.1.3"><p id="p130mcpsimp"><a name="p130mcpsimp"></a><a name="p130mcpsimp"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row132mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="17%" headers="mcps1.2.4.1.1 "><p id="p134mcpsimp"><a name="p134mcpsimp"></a><a name="p134mcpsimp"></a><strong id="b135mcpsimp"><a name="b135mcpsimp"></a><a name="b135mcpsimp"></a>Picovision/</strong></p>
</td>
<td class="cellrowborder" valign="top" width="41.6%" headers="mcps1.2.4.1.2 "><p id="p316510341615"><a name="p316510341615"></a><a name="p316510341615"></a>Hi3519DV500：</p>
<a name="ul19283154251218"></a><a name="ul19283154251218"></a><ul id="ul19283154251218"><li>picovision-<em id="i18855204518119"><a name="i18855204518119"></a><a name="i18855204518119"></a>{version}</em>+cu102-py3-none-linux_x86_64.tar.gz</li><li>picovision-<em id="i7658917111217"><a name="i7658917111217"></a><a name="i7658917111217"></a>{version}</em>+cu113-py3-none-linux_x86_64.tar.gz</li><li>picovision-<em id="i13141102311213"><a name="i13141102311213"></a><a name="i13141102311213"></a>{version}</em>+cu118-py39-none-linux_x86_64.tar.gz</li><li>picovision-<em id="i10682151312458"><a name="i10682151312458"></a><a name="i10682151312458"></a>{version}</em>+cu122-py39-none-linux_x86_64.tar.gz</li></ul>
<p id="p1341062471119"><a name="p1341062471119"></a><a name="p1341062471119"></a>Hi3516CV610：</p>
<a name="ul105232227912"></a><a name="ul105232227912"></a><ul id="ul105232227912"><li>picovision-<em id="i1637575017146"><a name="i1637575017146"></a><a name="i1637575017146"></a>{version}</em>+cu122-py39-none-linux_x86_64.tar.gz</li><li>picovision-<em id="i1332819275512"><a name="i1332819275512"></a><a name="i1332819275512"></a>{version}</em>+cu122-py310-none-linux_x86_64.tar.gz</li></ul>
</td>
<td class="cellrowborder" valign="top" width="41.4%" headers="mcps1.2.4.1.3 "><p id="p142mcpsimp"><a name="p142mcpsimp"></a><a name="p142mcpsimp"></a>python和torch版本要求说明：</p>
<p id="p24990565452"><a name="p24990565452"></a><a name="p24990565452"></a>Hi3519DV500：</p>
<a name="ul85208511731"></a><a name="ul85208511731"></a><ul id="ul85208511731"><li>python3.7.5、torch1.10.2+cu102</li><li>python3.7.5、torch1.10.2+cu113</li><li>python3.9.11、torch2.1.0+cu118</li><li>python3.9.11、torch2.1.0+cu121</li></ul>
<p id="p1829821117617"><a name="p1829821117617"></a><a name="p1829821117617"></a>Hi3516CV610：</p>
<a name="ul279871416618"></a><a name="ul279871416618"></a><ul id="ul279871416618"><li>python3.9.11、torch2.1.0+cu121</li><li>python3.10.12、torch2.1.0+cu121</li></ul>
<p id="p10275141210442"><a name="p10275141210442"></a><a name="p10275141210442"></a>CPU服务器安装picovision的任意cuda版本即可。如果导入picovision时，出现libcudart.so的报错，请安装对应cuda版本的torch。</p>
</td>
</tr>
<tr id="row144mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p146mcpsimp"><a name="p146mcpsimp"></a><a name="p146mcpsimp"></a>picovision_sample.tar.gz</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p148mcpsimp"><a name="p148mcpsimp"></a><a name="p148mcpsimp"></a>Transformer量化示例</p>
</td>
</tr>
</tbody>
</table>

_\{version\}_表示Picovision具体版本号。

### 安装<a name="ZH-CN_TOPIC_0000001690122178"></a>

1.  在Picovision软件包所在目录下执行如下命令进行安装。

    ```
    pipX.X.X install picovision-{version}-py3-none-linux_x86_64.tar.gz
    ```

2.  若出现如下信息说明工具安装成功。

    ```
    Successfully built picovision
    ...
    Successfully installed picovision-{version}
    ```

    用户可以在pythonX.X.X软件包所在路径下（例如：_$HOME/.local/lib/pythonX.X.X/site-packages_）查看已经安装的Picovision，例如：

    ```
    drwxr-xr-x  5 amct amct   4096 Mar 17 11:50 picovision/
    drwxr-xr-x  2 amct amct   4096 Mar 17 11:50 picovision-{version}.dist-info/
    ```

    其中picovision即为Picovision所在安装目录。

## picovision.nn.models<a name="ZH-CN_TOPIC_0000001737961185"></a>

**表 1**  picovision.nn提供亲和硬件的算子

<a name="table170mcpsimp"></a>
<table><thead align="left"><tr id="row176mcpsimp"><th class="cellrowborder" valign="top" width="38.62%" id="mcps1.2.4.1.1"><p id="p178mcpsimp"><a name="p178mcpsimp"></a><a name="p178mcpsimp"></a>算子</p>
</th>
<th class="cellrowborder" valign="top" width="26.83%" id="mcps1.2.4.1.2"><p id="p180mcpsimp"><a name="p180mcpsimp"></a><a name="p180mcpsimp"></a>对应开源算子</p>
</th>
<th class="cellrowborder" valign="top" width="34.55%" id="mcps1.2.4.1.3"><p id="p182mcpsimp"><a name="p182mcpsimp"></a><a name="p182mcpsimp"></a>区别</p>
</th>
</tr>
</thead>
<tbody><tr id="row183mcpsimp"><td class="cellrowborder" valign="top" width="38.62%" headers="mcps1.2.4.1.1 "><p id="p185mcpsimp"><a name="p185mcpsimp"></a><a name="p185mcpsimp"></a>picovision.nn.GELU</p>
</td>
<td class="cellrowborder" valign="top" width="26.83%" headers="mcps1.2.4.1.2 "><p id="p187mcpsimp"><a name="p187mcpsimp"></a><a name="p187mcpsimp"></a>torch.nn.GELU</p>
</td>
<td class="cellrowborder" valign="top" width="34.55%" headers="mcps1.2.4.1.3 "><p id="p189mcpsimp"><a name="p189mcpsimp"></a><a name="p189mcpsimp"></a>torch.nn.GELU的近似实现</p>
</td>
</tr>
<tr id="row190mcpsimp"><td class="cellrowborder" valign="top" width="38.62%" headers="mcps1.2.4.1.1 "><p id="p192mcpsimp"><a name="p192mcpsimp"></a><a name="p192mcpsimp"></a>picovision.nn.LayerNorm</p>
</td>
<td class="cellrowborder" valign="top" width="26.83%" headers="mcps1.2.4.1.2 "><p id="p194mcpsimp"><a name="p194mcpsimp"></a><a name="p194mcpsimp"></a>torch.nn.LayerNorm</p>
</td>
<td class="cellrowborder" valign="top" width="34.55%" headers="mcps1.2.4.1.3 "><p id="p196mcpsimp"><a name="p196mcpsimp"></a><a name="p196mcpsimp"></a>沿着给定的axis运算。对单轴进行归一化，一般是C轴，而不是沿着后面几个维度运算。</p>
</td>
</tr>
<tr id="row197mcpsimp"><td class="cellrowborder" valign="top" width="38.62%" headers="mcps1.2.4.1.1 "><p id="p199mcpsimp"><a name="p199mcpsimp"></a><a name="p199mcpsimp"></a>picovision.nn.GroupLayerNorm</p>
</td>
<td class="cellrowborder" valign="top" width="26.83%" headers="mcps1.2.4.1.2 "><p id="p201mcpsimp"><a name="p201mcpsimp"></a><a name="p201mcpsimp"></a>torch.nn.GroupNorm</p>
</td>
<td class="cellrowborder" valign="top" width="34.55%" headers="mcps1.2.4.1.3 "><p id="p203mcpsimp"><a name="p203mcpsimp"></a><a name="p203mcpsimp"></a>用picovision.nn.LayerNorm实现的GroupNorm, 和torch.nn.GroupNorm不等价。</p>
</td>
</tr>
<tr id="row1220615354500"><td class="cellrowborder" valign="top" width="38.62%" headers="mcps1.2.4.1.1 "><p id="p16206163510501"><a name="p16206163510501"></a><a name="p16206163510501"></a>picovision.nn.functional.grid_sample</p>
</td>
<td class="cellrowborder" valign="top" width="26.83%" headers="mcps1.2.4.1.2 "><p id="p4206535205014"><a name="p4206535205014"></a><a name="p4206535205014"></a>torch.nn.functional.grid_sample</p>
</td>
<td class="cellrowborder" valign="top" width="34.55%" headers="mcps1.2.4.1.3 "><p id="p82061835185011"><a name="p82061835185011"></a><a name="p82061835185011"></a>推理模型固定为nearest，并自定义实现了backward。</p>
</td>
</tr>
<tr id="row205mcpsimp"><td class="cellrowborder" valign="top" width="38.62%" headers="mcps1.2.4.1.1 "><p id="p207mcpsimp"><a name="p207mcpsimp"></a><a name="p207mcpsimp"></a>picovision.nn.MultiheadConvAttention</p>
</td>
<td class="cellrowborder" valign="top" width="26.83%" headers="mcps1.2.4.1.2 "><p id="p209mcpsimp"><a name="p209mcpsimp"></a><a name="p209mcpsimp"></a>MOTRv2中的MultiheadAttention</p>
</td>
<td class="cellrowborder" valign="top" width="34.55%" headers="mcps1.2.4.1.3 "><p id="p211mcpsimp"><a name="p211mcpsimp"></a><a name="p211mcpsimp"></a>将attention block用conv算子进行重新包装，输入输出与开源attention block一致。</p>
</td>
</tr>
<tr id="row212mcpsimp"><td class="cellrowborder" valign="top" width="38.62%" headers="mcps1.2.4.1.1 "><p id="p214mcpsimp"><a name="p214mcpsimp"></a><a name="p214mcpsimp"></a>picovision.nn.MultiScaleDeformableConvAttention</p>
</td>
<td class="cellrowborder" valign="top" width="26.83%" headers="mcps1.2.4.1.2 "><p id="p216mcpsimp"><a name="p216mcpsimp"></a><a name="p216mcpsimp"></a>MOTRv2中的MSDeformAttn</p>
</td>
<td class="cellrowborder" valign="top" width="34.55%" headers="mcps1.2.4.1.3 "><p id="p218mcpsimp"><a name="p218mcpsimp"></a><a name="p218mcpsimp"></a>使用4x bilinear upsample + nearest gridsample 替代 bilinear gridsample，精度与开源实现有差别，重训后可恢复精度。</p>
</td>
</tr>
<tr id="row1387231214361"><td class="cellrowborder" valign="top" width="38.62%" headers="mcps1.2.4.1.1 "><p id="p8872101218366"><a name="p8872101218366"></a><a name="p8872101218366"></a>picovision.nn.BiMultiHeadConvAttention</p>
</td>
<td class="cellrowborder" valign="top" width="26.83%" headers="mcps1.2.4.1.2 "><p id="p1187221217365"><a name="p1187221217365"></a><a name="p1187221217365"></a>GroundingDINO中的BiMultiHeadAttention</p>
</td>
<td class="cellrowborder" valign="top" width="34.55%" headers="mcps1.2.4.1.3 "><p id="p1687221233610"><a name="p1687221233610"></a><a name="p1687221233610"></a>用conv算子进行重新包装，输入输出与开源attention block一致。</p>
</td>
</tr>
<tr id="row219mcpsimp"><td class="cellrowborder" valign="top" width="38.62%" headers="mcps1.2.4.1.1 "><p id="p221mcpsimp"><a name="p221mcpsimp"></a><a name="p221mcpsimp"></a>picovision.nn.SpaceToDepth</p>
</td>
<td class="cellrowborder" valign="top" width="26.83%" headers="mcps1.2.4.1.2 "><p id="p223mcpsimp"><a name="p223mcpsimp"></a><a name="p223mcpsimp"></a>onnx 算子中的SpaceToDepth</p>
</td>
<td class="cellrowborder" valign="top" width="34.55%" headers="mcps1.2.4.1.3 "><p id="p225mcpsimp"><a name="p225mcpsimp"></a><a name="p225mcpsimp"></a>不同于torch.nn.PixelUnshuffle , 和picovision.nn.DepthToSpace成对使用。</p>
</td>
</tr>
<tr id="row226mcpsimp"><td class="cellrowborder" valign="top" width="38.62%" headers="mcps1.2.4.1.1 "><p id="p228mcpsimp"><a name="p228mcpsimp"></a><a name="p228mcpsimp"></a>picovision.nn.DepthToSpace</p>
</td>
<td class="cellrowborder" valign="top" width="26.83%" headers="mcps1.2.4.1.2 "><p id="p230mcpsimp"><a name="p230mcpsimp"></a><a name="p230mcpsimp"></a>onnx 算子中的DepthToSpace的DCR模式</p>
</td>
<td class="cellrowborder" valign="top" width="34.55%" headers="mcps1.2.4.1.3 "><p id="p232mcpsimp"><a name="p232mcpsimp"></a><a name="p232mcpsimp"></a>不同于torch.nn.PixelShuffle, PixelShuffle, 对应的是DepthToSpace的CRD模式。</p>
</td>
</tr>
</tbody>
</table>

**表 2**  picovision.nn使用到的自定义算子

<a name="table234mcpsimp"></a>
<table><thead align="left"><tr id="row239mcpsimp"><th class="cellrowborder" valign="top" width="46.56%" id="mcps1.2.3.1.1"><p id="p241mcpsimp"><a name="p241mcpsimp"></a><a name="p241mcpsimp"></a>算子</p>
</th>
<th class="cellrowborder" valign="top" width="53.44%" id="mcps1.2.3.1.2"><p id="p243mcpsimp"><a name="p243mcpsimp"></a><a name="p243mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row244mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p246mcpsimp"><a name="p246mcpsimp"></a><a name="p246mcpsimp"></a>torch.ops.pico_ops.LayerNorm</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p248mcpsimp"><a name="p248mcpsimp"></a><a name="p248mcpsimp"></a>层归一化，对网络中每一层的输出进行归一化，使其具有相似的分布。</p>
</td>
</tr>
<tr id="row249mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p251mcpsimp"><a name="p251mcpsimp"></a><a name="p251mcpsimp"></a>torch.ops.pico_ops.Gelu</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p253mcpsimp"><a name="p253mcpsimp"></a><a name="p253mcpsimp"></a>高斯误差线性单元激活函数。</p>
</td>
</tr>
<tr id="row254mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p256mcpsimp"><a name="p256mcpsimp"></a><a name="p256mcpsimp"></a>torch.ops.pico_ops.WinPartition</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p258mcpsimp"><a name="p258mcpsimp"></a><a name="p258mcpsimp"></a>Swin Transformer系列网络中窗口划分的算子。</p>
</td>
</tr>
<tr id="row259mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p261mcpsimp"><a name="p261mcpsimp"></a><a name="p261mcpsimp"></a>torch.ops.pico_ops.WinPartitionReverse</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p263mcpsimp"><a name="p263mcpsimp"></a><a name="p263mcpsimp"></a>WinPartition的逆操作。</p>
</td>
</tr>
<tr id="row264mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p266mcpsimp"><a name="p266mcpsimp"></a><a name="p266mcpsimp"></a>torch.ops.pico_ops.Roll</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p268mcpsimp"><a name="p268mcpsimp"></a><a name="p268mcpsimp"></a>对窗口内的数据做滚动偏移，同开源算子torch.Roll。</p>
</td>
</tr>
<tr id="row269mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p271mcpsimp"><a name="p271mcpsimp"></a><a name="p271mcpsimp"></a>torch.ops.pico_ops.PosEncode</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p273mcpsimp"><a name="p273mcpsimp"></a><a name="p273mcpsimp"></a>将输入进行position encoding，同motrv2开源代码中的pos2posemb。</p>
<p id="p172291839191314"><a name="p172291839191314"></a><a name="p172291839191314"></a><a name="image128991210204018"></a><a name="image128991210204018"></a><span><img class="mathml" id="image128991210204018" src="figures/zh-cn_formulaimage_0000001690446366.png" width="230.09" height="62.4302"></span></p>
<p id="p64573314261"><a name="p64573314261"></a><a name="p64573314261"></a><a name="image19157222185611"></a><a name="image19157222185611"></a><span><img class="mathml" id="image19157222185611" src="figures/zh-cn_formulaimage_0000001690428942.png" width="271.32" height="69.0669"></span></p>
</td>
</tr>
<tr id="row276mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p278mcpsimp"><a name="p278mcpsimp"></a><a name="p278mcpsimp"></a>torch.ops.pico_ops.GridSampleXDec</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p280mcpsimp"><a name="p280mcpsimp"></a><a name="p280mcpsimp"></a>与MulReduceSum共同构成MOTRv2中的deformable attention。</p>
</td>
</tr>
<tr id="row281mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p283mcpsimp"><a name="p283mcpsimp"></a><a name="p283mcpsimp"></a>torch.ops.pico_ops.MulReduceSum</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p285mcpsimp"><a name="p285mcpsimp"></a><a name="p285mcpsimp"></a>与GridSampleXDec共同构成MOTRv2中的deformable attention。</p>
</td>
</tr>
<tr id="row286mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p288mcpsimp"><a name="p288mcpsimp"></a><a name="p288mcpsimp"></a>torch.ops.pico_ops.InverseSigmoid</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p290mcpsimp"><a name="p290mcpsimp"></a><a name="p290mcpsimp"></a>对应MOTRv2中的inverse_sigmoid。</p>
</td>
</tr>
<tr id="row291mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p293mcpsimp"><a name="p293mcpsimp"></a><a name="p293mcpsimp"></a>torch.ops.pico_ops.DepthToSpaceDCR</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p295mcpsimp"><a name="p295mcpsimp"></a><a name="p295mcpsimp"></a>对应onnx 算子中DepthToSpace的DCR 模式。</p>
</td>
</tr>
<tr id="row296mcpsimp"><td class="cellrowborder" valign="top" width="46.56%" headers="mcps1.2.3.1.1 "><p id="p298mcpsimp"><a name="p298mcpsimp"></a><a name="p298mcpsimp"></a>torch.ops.pico_ops.SpaceToDepth</p>
</td>
<td class="cellrowborder" valign="top" width="53.44%" headers="mcps1.2.3.1.2 "><p id="p300mcpsimp"><a name="p300mcpsimp"></a><a name="p300mcpsimp"></a>对应onnx 算子SpaceToDepth。</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-notice.gif) **须知：** 
>torch.ops.pico\_ops提供的算子必须在import picovision后才能被识别。

## picovision.models<a name="ZH-CN_TOPIC_0000001738121069"></a>

**表 1**  picovision.models提供亲和硬件的开源模型block

<a name="table303mcpsimp"></a>
<table><thead align="left"><tr id="row309mcpsimp"><th class="cellrowborder" valign="top" width="22%" id="mcps1.2.4.1.1"><p id="p311mcpsimp"><a name="p311mcpsimp"></a><a name="p311mcpsimp"></a>开源模型</p>
</th>
<th class="cellrowborder" valign="top" width="31.05%" id="mcps1.2.4.1.2"><p id="p313mcpsimp"><a name="p313mcpsimp"></a><a name="p313mcpsimp"></a>开源block</p>
</th>
<th class="cellrowborder" valign="top" width="46.949999999999996%" id="mcps1.2.4.1.3"><p id="p315mcpsimp"><a name="p315mcpsimp"></a><a name="p315mcpsimp"></a>Picovision block</p>
</th>
</tr>
</thead>
<tbody><tr id="row317mcpsimp"><td class="cellrowborder" rowspan="6" valign="top" width="22%" headers="mcps1.2.4.1.1 "><p id="p319mcpsimp"><a name="p319mcpsimp"></a><a name="p319mcpsimp"></a>Swin Transformer V1</p>
</td>
<td class="cellrowborder" valign="top" width="31.05%" headers="mcps1.2.4.1.2 "><p id="p321mcpsimp"><a name="p321mcpsimp"></a><a name="p321mcpsimp"></a>SwinTransformerBlock</p>
</td>
<td class="cellrowborder" valign="top" width="46.949999999999996%" headers="mcps1.2.4.1.3 "><p id="p323mcpsimp"><a name="p323mcpsimp"></a><a name="p323mcpsimp"></a>picovision.models.swin_transformer.SwinTransformerBlock</p>
</td>
</tr>
<tr id="row324mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p326mcpsimp"><a name="p326mcpsimp"></a><a name="p326mcpsimp"></a>PatchMerging</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p328mcpsimp"><a name="p328mcpsimp"></a><a name="p328mcpsimp"></a>picovision.models.swin_transformer.PatchMerging</p>
</td>
</tr>
<tr id="row329mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p331mcpsimp"><a name="p331mcpsimp"></a><a name="p331mcpsimp"></a>PatchEmbed</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p333mcpsimp"><a name="p333mcpsimp"></a><a name="p333mcpsimp"></a>picovision.models.swin_transformer.PatchEmbed</p>
</td>
</tr>
<tr id="row334mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p336mcpsimp"><a name="p336mcpsimp"></a><a name="p336mcpsimp"></a>Mlp</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p338mcpsimp"><a name="p338mcpsimp"></a><a name="p338mcpsimp"></a>picovision.models.swin_transformer.Mlp</p>
</td>
</tr>
<tr id="row339mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p341mcpsimp"><a name="p341mcpsimp"></a><a name="p341mcpsimp"></a>window_partition</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p343mcpsimp"><a name="p343mcpsimp"></a><a name="p343mcpsimp"></a>picovision.models.swin_transformer.window_partition</p>
</td>
</tr>
<tr id="row344mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p346mcpsimp"><a name="p346mcpsimp"></a><a name="p346mcpsimp"></a>WindowAttention</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p348mcpsimp"><a name="p348mcpsimp"></a><a name="p348mcpsimp"></a>picovision.models.swin_transformer.WindowAttention</p>
</td>
</tr>
<tr id="row349mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="22%" headers="mcps1.2.4.1.1 "><p id="p351mcpsimp"><a name="p351mcpsimp"></a><a name="p351mcpsimp"></a>Swin Transformer V2</p>
</td>
<td class="cellrowborder" valign="top" width="31.05%" headers="mcps1.2.4.1.2 "><p id="p353mcpsimp"><a name="p353mcpsimp"></a><a name="p353mcpsimp"></a>SwinTransformerBlock</p>
</td>
<td class="cellrowborder" valign="top" width="46.949999999999996%" headers="mcps1.2.4.1.3 "><p id="p355mcpsimp"><a name="p355mcpsimp"></a><a name="p355mcpsimp"></a>picovision.models.swin_transformer_v2.SwinTransformerBlockV2</p>
</td>
</tr>
<tr id="row356mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p358mcpsimp"><a name="p358mcpsimp"></a><a name="p358mcpsimp"></a>PatchMerging</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p360mcpsimp"><a name="p360mcpsimp"></a><a name="p360mcpsimp"></a>picovision.models.swin_transformer_v2.PatchMergingV2</p>
</td>
</tr>
<tr id="row361mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="22%" headers="mcps1.2.4.1.1 "><p id="p363mcpsimp"><a name="p363mcpsimp"></a><a name="p363mcpsimp"></a>MOTRv2</p>
</td>
<td class="cellrowborder" valign="top" width="31.05%" headers="mcps1.2.4.1.2 "><p id="p365mcpsimp"><a name="p365mcpsimp"></a><a name="p365mcpsimp"></a>DeformableTransformer</p>
</td>
<td class="cellrowborder" valign="top" width="46.949999999999996%" headers="mcps1.2.4.1.3 "><p id="p367mcpsimp"><a name="p367mcpsimp"></a><a name="p367mcpsimp"></a>picovision.models.motr.DeformableTransformerSlim</p>
</td>
</tr>
<tr id="row368mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p370mcpsimp"><a name="p370mcpsimp"></a><a name="p370mcpsimp"></a>pos2posemb</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p372mcpsimp"><a name="p372mcpsimp"></a><a name="p372mcpsimp"></a>picovision.models.motr.pos2posemb</p>
</td>
</tr>
<tr id="row373mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.4.1.1 "><p id="p375mcpsimp"><a name="p375mcpsimp"></a><a name="p375mcpsimp"></a>执行InverseSigmoid和Sigmoid算子的block</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.4.1.2 "><p id="p377mcpsimp"><a name="p377mcpsimp"></a><a name="p377mcpsimp"></a>picovision.models.motr.bbox_refinement</p>
</td>
</tr>
</tbody>
</table>

# 接口说明<a name="ZH-CN_TOPIC_0000001496709917"></a>

-   **[create\_quant\_config\_fx](#ZH-CN_TOPIC_0000001496950021)**  

-   **[create\_quant\_model\_fx](#ZH-CN_TOPIC_0000001447149954)**  

-   **[save\_quant\_model\_fx](#ZH-CN_TOPIC_0000001496550517)**  

-   **[enable\_quantization](#ZH-CN_TOPIC_0000001497648873)**  

-   **[auto\_mixed\_precision\_search](#ZH-CN_TOPIC_0000001496829853)**  

-   **[AdvancedPostTrainingQuantizer](#ZH-CN_TOPIC_0000001447329098)**  

-   **[enable\_dump](#ZH-CN_TOPIC_0000001497408969)**  

-   **[restore\_quant\_model\_fx](#ZH-CN_TOPIC_0000001447489014)**  

-   **[QuantAnalyzer](#ZH-CN_TOPIC_0000001849905137)**  

## create\_quant\_config\_fx<a name="ZH-CN_TOPIC_0000001496950021"></a>

功能说明：生成量化配置文件接口，根据图的结构找到所有可量化的层，自动生成量化配置文件，并将可量化层的量化配置信息写入文件。

函数原型：

```
create_quant_config_fx(config_file: str, model: torch.nn.Module, config_definition: str)
```

参数说明：

<a name="table3262mcpsimp"></a>
<table><thead align="left"><tr id="row3269mcpsimp"><th class="cellrowborder" valign="top" width="13.040000000000001%" id="mcps1.1.5.1.1"><p id="p3271mcpsimp"><a name="p3271mcpsimp"></a><a name="p3271mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="10.88%" id="mcps1.1.5.1.2"><p id="p3273mcpsimp"><a name="p3273mcpsimp"></a><a name="p3273mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="41.09%" id="mcps1.1.5.1.3"><p id="p3275mcpsimp"><a name="p3275mcpsimp"></a><a name="p3275mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="34.99%" id="mcps1.1.5.1.4"><p id="p3277mcpsimp"><a name="p3277mcpsimp"></a><a name="p3277mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3279mcpsimp"><td class="cellrowborder" valign="top" width="13.040000000000001%" headers="mcps1.1.5.1.1 "><p id="p3281mcpsimp"><a name="p3281mcpsimp"></a><a name="p3281mcpsimp"></a>config_file</p>
</td>
<td class="cellrowborder" valign="top" width="10.88%" headers="mcps1.1.5.1.2 "><p id="p3283mcpsimp"><a name="p3283mcpsimp"></a><a name="p3283mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="41.09%" headers="mcps1.1.5.1.3 "><p id="p3285mcpsimp"><a name="p3285mcpsimp"></a><a name="p3285mcpsimp"></a>待生成的量化配置文件存放路径及名称。</p>
<p id="p3286mcpsimp"><a name="p3286mcpsimp"></a><a name="p3286mcpsimp"></a>如果存放路径下已经存在该文件，则调用该接口时会覆盖已有文件。</p>
</td>
<td class="cellrowborder" valign="top" width="34.99%" headers="mcps1.1.5.1.4 "><p id="p3288mcpsimp"><a name="p3288mcpsimp"></a><a name="p3288mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3289mcpsimp"><td class="cellrowborder" valign="top" width="13.040000000000001%" headers="mcps1.1.5.1.1 "><p id="p3291mcpsimp"><a name="p3291mcpsimp"></a><a name="p3291mcpsimp"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="10.88%" headers="mcps1.1.5.1.2 "><p id="p3293mcpsimp"><a name="p3293mcpsimp"></a><a name="p3293mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="41.09%" headers="mcps1.1.5.1.3 "><p id="p3295mcpsimp"><a name="p3295mcpsimp"></a><a name="p3295mcpsimp"></a>待量化的模型，已加载权重。</p>
</td>
<td class="cellrowborder" valign="top" width="34.99%" headers="mcps1.1.5.1.4 "><p id="p3297mcpsimp"><a name="p3297mcpsimp"></a><a name="p3297mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
<tr id="row3298mcpsimp"><td class="cellrowborder" valign="top" width="13.040000000000001%" headers="mcps1.1.5.1.1 "><p id="p178620214312"><a name="p178620214312"></a><a name="p178620214312"></a>config_definition</p>
</td>
<td class="cellrowborder" valign="top" width="10.88%" headers="mcps1.1.5.1.2 "><p id="p17785112184320"><a name="p17785112184320"></a><a name="p17785112184320"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="41.09%" headers="mcps1.1.5.1.3 "><p id="p1278422134311"><a name="p1278422134311"></a><a name="p1278422134311"></a>简易量化配置文件路径，也可用自动混精生成的配置文件，限定为yaml格式文件（.yml或.yaml）</p>
</td>
<td class="cellrowborder" valign="top" width="34.99%" headers="mcps1.1.5.1.4 "><p id="p107681323435"><a name="p107681323435"></a><a name="p107681323435"></a>数据类型：string</p>
</td>
</tr>
</tbody>
</table>

返回值说明：无。

函数输出：输出一个calibration\_config.json格式的量化配置文件（重新执行量化时，该接口输出的量化配置文件将会被覆盖）。

## create\_quant\_model\_fx<a name="ZH-CN_TOPIC_0000001447149954"></a>

功能说明：接收create\_quant\_config\_fx生成的量化配置文件，对模型进行量化，并生成原始模型和量化后模型的图结构，返回修改后的torch.fx.GraphModule静态量化模型。

函数原型：

```
create_quant_model_fx(config_file: str, model: torch.nn.Module)
```

参数说明：

<a name="table3376mcpsimp"></a>
<table><thead align="left"><tr id="row3383mcpsimp"><th class="cellrowborder" valign="top" width="15.151515151515152%" id="mcps1.1.5.1.1"><p id="p3385mcpsimp"><a name="p3385mcpsimp"></a><a name="p3385mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="14.14141414141414%" id="mcps1.1.5.1.2"><p id="p3387mcpsimp"><a name="p3387mcpsimp"></a><a name="p3387mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="45.45454545454545%" id="mcps1.1.5.1.3"><p id="p3389mcpsimp"><a name="p3389mcpsimp"></a><a name="p3389mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="25.252525252525253%" id="mcps1.1.5.1.4"><p id="p3391mcpsimp"><a name="p3391mcpsimp"></a><a name="p3391mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3393mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3395mcpsimp"><a name="p3395mcpsimp"></a><a name="p3395mcpsimp"></a>config_file</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3397mcpsimp"><a name="p3397mcpsimp"></a><a name="p3397mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3399mcpsimp"><a name="p3399mcpsimp"></a><a name="p3399mcpsimp"></a>用户生成的量化配置文件，用于指定模型network中量化层的配置情况。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3401mcpsimp"><a name="p3401mcpsimp"></a><a name="p3401mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3420mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3422mcpsimp"><a name="p3422mcpsimp"></a><a name="p3422mcpsimp"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3424mcpsimp"><a name="p3424mcpsimp"></a><a name="p3424mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3426mcpsimp"><a name="p3426mcpsimp"></a><a name="p3426mcpsimp"></a>待量化的模型，已加载权重。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3428mcpsimp"><a name="p3428mcpsimp"></a><a name="p3428mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
<tr id="row3469mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p68126364311"><a name="p68126364311"></a><a name="p68126364311"></a>量化后的GraphModule</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3473mcpsimp"><a name="p3473mcpsimp"></a><a name="p3473mcpsimp"></a>返回值</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3475mcpsimp"><a name="p3475mcpsimp"></a><a name="p3475mcpsimp"></a>修改后的torch.fx.GraphModule量化模型。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3478mcpsimp"><a name="p3478mcpsimp"></a><a name="p3478mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
</tbody>
</table>

返回值说明：返回修改后的torch.fx.GraphModule量化模型

## save\_quant\_model\_fx<a name="ZH-CN_TOPIC_0000001496550517"></a>

功能说明：保存量化模型，将用户量化的模型保存为可以在SoC做推理的部署模型，并生成模型量化过程中的参数quant\_param\_record.txt。

函数原型：

```
save_quant_model_fx(model: torch.fx.GraphModule, save_path: str, input_data, onnx_export_setting = None)
```

参数说明：

<a name="table3495mcpsimp"></a>
<table><thead align="left"><tr id="row3502mcpsimp"><th class="cellrowborder" valign="top" width="17%" id="mcps1.1.5.1.1"><p id="p3504mcpsimp"><a name="p3504mcpsimp"></a><a name="p3504mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="13%" id="mcps1.1.5.1.2"><p id="p3506mcpsimp"><a name="p3506mcpsimp"></a><a name="p3506mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="43%" id="mcps1.1.5.1.3"><p id="p3508mcpsimp"><a name="p3508mcpsimp"></a><a name="p3508mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="27%" id="mcps1.1.5.1.4"><p id="p3510mcpsimp"><a name="p3510mcpsimp"></a><a name="p3510mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3512mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p1333451412560"><a name="p1333451412560"></a><a name="p1333451412560"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3516mcpsimp"><a name="p3516mcpsimp"></a><a name="p3516mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.3 "><p id="p3518mcpsimp"><a name="p3518mcpsimp"></a><a name="p3518mcpsimp"></a>量化训练后的模型</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3520mcpsimp"><a name="p3520mcpsimp"></a><a name="p3520mcpsimp"></a>数据类型：torch.fx.GraphModule</p>
</td>
</tr>
<tr id="row3521mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p3523mcpsimp"><a name="p3523mcpsimp"></a><a name="p3523mcpsimp"></a>save_path</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3525mcpsimp"><a name="p3525mcpsimp"></a><a name="p3525mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.3 "><p id="p3527mcpsimp"><a name="p3527mcpsimp"></a><a name="p3527mcpsimp"></a>模型保存的路径和模型的名字前缀的拼接字符串</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3529mcpsimp"><a name="p3529mcpsimp"></a><a name="p3529mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3530mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p22431129175613"><a name="p22431129175613"></a><a name="p22431129175613"></a>input_data</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3534mcpsimp"><a name="p3534mcpsimp"></a><a name="p3534mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.3 "><p id="p3536mcpsimp"><a name="p3536mcpsimp"></a><a name="p3536mcpsimp"></a>模型的输入</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3540mcpsimp"><a name="p3540mcpsimp"></a><a name="p3540mcpsimp"></a>数据类型：不固定，参考实际模型。</p>
</td>
</tr>
<tr id="row3541mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p3543mcpsimp"><a name="p3543mcpsimp"></a><a name="p3543mcpsimp"></a>onnx_export_setting</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3545mcpsimp"><a name="p3545mcpsimp"></a><a name="p3545mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.3 "><p id="p3547mcpsimp"><a name="p3547mcpsimp"></a><a name="p3547mcpsimp"></a>详情请参考torch.onnx.export中的参数</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3549mcpsimp"><a name="p3549mcpsimp"></a><a name="p3549mcpsimp"></a>默认值：None</p>
<p id="p13310112317315"><a name="p13310112317315"></a><a name="p13310112317315"></a>数据类型：字典</p>
</td>
</tr>
</tbody>
</table>

返回值说明：无。

函数输出：

-   部署模型文件：ONNX格式的模型文件，模型名中包含deploy，经过ATC转换工具转换后可部署到在SoC。
-   浮点模型文件：ONNX格式的原始torch模型文件。
-   量化参数文件：记录每一层算子的量化参数的txt文件。

重新执行量化时，该接口输出的上述文件将会被覆盖。

## enable\_quantization<a name="ZH-CN_TOPIC_0000001497648873"></a>

功能说明：量化模型状态开关，支持四种状态calibration、fake\_quant、real\_quant和原始float模型推理。

函数原型：

```
enable_quantization(model: torch.fx.GraphModule, calibration=False, fake_quant=False, real_quant=False)
```

参数说明：

-   浮点模式: 三个参数都为False，可用于训练/推理。
-   校准模式:
    -   模式一：calibration为True, 其他为False，推荐用于量化校准。
    -   模式二：calibration和fake\_quant为True，其他为False，可用于量化重训前的预校准

-   伪量化模式：fake\_quant为True, 其他为False，可用于训练/推理。

-   真量化模式: real\_quant为True, 其他为False，可用于训练/推理。

<a name="table3495mcpsimp"></a>
<table><thead align="left"><tr id="row3502mcpsimp"><th class="cellrowborder" valign="top" width="17%" id="mcps1.1.5.1.1"><p id="p3504mcpsimp"><a name="p3504mcpsimp"></a><a name="p3504mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="23.21%" id="mcps1.1.5.1.2"><p id="p3506mcpsimp"><a name="p3506mcpsimp"></a><a name="p3506mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="23.080000000000002%" id="mcps1.1.5.1.3"><p id="p3508mcpsimp"><a name="p3508mcpsimp"></a><a name="p3508mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="36.71%" id="mcps1.1.5.1.4"><p id="p3510mcpsimp"><a name="p3510mcpsimp"></a><a name="p3510mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3512mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p1333451412560"><a name="p1333451412560"></a><a name="p1333451412560"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="23.21%" headers="mcps1.1.5.1.2 "><p id="p3516mcpsimp"><a name="p3516mcpsimp"></a><a name="p3516mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="23.080000000000002%" headers="mcps1.1.5.1.3 "><p id="p3518mcpsimp"><a name="p3518mcpsimp"></a><a name="p3518mcpsimp"></a>量化后的模型</p>
</td>
<td class="cellrowborder" valign="top" width="36.71%" headers="mcps1.1.5.1.4 "><p id="p3520mcpsimp"><a name="p3520mcpsimp"></a><a name="p3520mcpsimp"></a>数据类型：torch.fx.GraphModule</p>
</td>
</tr>
<tr id="row3521mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p3523mcpsimp"><a name="p3523mcpsimp"></a><a name="p3523mcpsimp"></a>calibration</p>
</td>
<td class="cellrowborder" valign="top" width="23.21%" headers="mcps1.1.5.1.2 "><p id="p3525mcpsimp"><a name="p3525mcpsimp"></a><a name="p3525mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="23.080000000000002%" headers="mcps1.1.5.1.3 "><p id="p3527mcpsimp"><a name="p3527mcpsimp"></a><a name="p3527mcpsimp"></a>校准</p>
</td>
<td class="cellrowborder" valign="top" width="36.71%" headers="mcps1.1.5.1.4 "><p id="p20736145911148"><a name="p20736145911148"></a><a name="p20736145911148"></a>默认值<u id="u19736105991420"><a name="u19736105991420"></a><a name="u19736105991420"></a>：False</u></p>
<p id="p3529mcpsimp"><a name="p3529mcpsimp"></a><a name="p3529mcpsimp"></a>数据类型：bool</p>
</td>
</tr>
<tr id="row3530mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p22431129175613"><a name="p22431129175613"></a><a name="p22431129175613"></a>fake_quant</p>
</td>
<td class="cellrowborder" valign="top" width="23.21%" headers="mcps1.1.5.1.2 "><p id="p3534mcpsimp"><a name="p3534mcpsimp"></a><a name="p3534mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="23.080000000000002%" headers="mcps1.1.5.1.3 "><p id="p3536mcpsimp"><a name="p3536mcpsimp"></a><a name="p3536mcpsimp"></a>伪量化</p>
</td>
<td class="cellrowborder" valign="top" width="36.71%" headers="mcps1.1.5.1.4 "><p id="p445212165012"><a name="p445212165012"></a><a name="p445212165012"></a>默认值<u id="u1645281185013"><a name="u1645281185013"></a><a name="u1645281185013"></a>：</u><u id="u18845161695010"><a name="u18845161695010"></a><a name="u18845161695010"></a>False</u></p>
<p id="p3540mcpsimp"><a name="p3540mcpsimp"></a><a name="p3540mcpsimp"></a>数据类型：bool</p>
</td>
</tr>
<tr id="row3541mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p3543mcpsimp"><a name="p3543mcpsimp"></a><a name="p3543mcpsimp"></a>real_quant</p>
</td>
<td class="cellrowborder" valign="top" width="23.21%" headers="mcps1.1.5.1.2 "><p id="p3545mcpsimp"><a name="p3545mcpsimp"></a><a name="p3545mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="23.080000000000002%" headers="mcps1.1.5.1.3 "><p id="p3547mcpsimp"><a name="p3547mcpsimp"></a><a name="p3547mcpsimp"></a>真量化</p>
</td>
<td class="cellrowborder" valign="top" width="36.71%" headers="mcps1.1.5.1.4 "><p id="p3549mcpsimp"><a name="p3549mcpsimp"></a><a name="p3549mcpsimp"></a>默认值<u id="u109780481141"><a name="u109780481141"></a><a name="u109780481141"></a>：</u><u id="u282241895014"><a name="u282241895014"></a><a name="u282241895014"></a>False</u></p>
<p id="p13310112317315"><a name="p13310112317315"></a><a name="p13310112317315"></a>数据类型：bool</p>
</td>
</tr>
</tbody>
</table>

返回值说明：无

函数输出：无

## auto\_mixed\_precision\_search<a name="ZH-CN_TOPIC_0000001496829853"></a>

功能说明：在指定压缩率、模式下，根据图的结构找到所有支持混合精度量化的层（torch.nn.Conv2d、torch.nn.ConvTranspose2d和torch.nn.Linear（Hi3516CV610不支持）），自动生成混合精度量化策略，并将量化配置信息写入简易量化配置文件。

函数原型：

```
auto_mixed_precision_search(model: torch.nn.Module, input_data: torch.Tesnor, mixed_precision_config: Dict, save_path: str)
```

参数说明：

<a name="table18477145518453"></a>
<table><thead align="left"><tr id="row144777556459"><th class="cellrowborder" valign="top" width="17.96%" id="mcps1.1.5.1.1"><p id="p3271mcpsimp"><a name="p3271mcpsimp"></a><a name="p3271mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="11.16%" id="mcps1.1.5.1.2"><p id="p3273mcpsimp"><a name="p3273mcpsimp"></a><a name="p3273mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="30.080000000000002%" id="mcps1.1.5.1.3"><p id="p3275mcpsimp"><a name="p3275mcpsimp"></a><a name="p3275mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="40.8%" id="mcps1.1.5.1.4"><p id="p3277mcpsimp"><a name="p3277mcpsimp"></a><a name="p3277mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row2047745534516"><td class="cellrowborder" valign="top" width="17.96%" headers="mcps1.1.5.1.1 "><p id="p1347719558455"><a name="p1347719558455"></a><a name="p1347719558455"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="11.16%" headers="mcps1.1.5.1.2 "><p id="p204771955104520"><a name="p204771955104520"></a><a name="p204771955104520"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="30.080000000000002%" headers="mcps1.1.5.1.3 "><p id="p19477165512456"><a name="p19477165512456"></a><a name="p19477165512456"></a>待量化的模型，已加载权重。</p>
</td>
<td class="cellrowborder" valign="top" width="40.8%" headers="mcps1.1.5.1.4 "><p id="p6477855134511"><a name="p6477855134511"></a><a name="p6477855134511"></a>数据类型：torch.nn.Module</p>
</td>
</tr>
<tr id="row0477115594515"><td class="cellrowborder" valign="top" width="17.96%" headers="mcps1.1.5.1.1 "><p id="p184771355174515"><a name="p184771355174515"></a><a name="p184771355174515"></a>input_data</p>
</td>
<td class="cellrowborder" valign="top" width="11.16%" headers="mcps1.1.5.1.2 "><p id="p84771555164512"><a name="p84771555164512"></a><a name="p84771555164512"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="30.080000000000002%" headers="mcps1.1.5.1.3 "><p id="p1147715513453"><a name="p1147715513453"></a><a name="p1147715513453"></a>模型的输入推理数据，用于生成混合精度策略。</p>
</td>
<td class="cellrowborder" valign="top" width="40.8%" headers="mcps1.1.5.1.4 "><p id="p17384104313563"><a name="p17384104313563"></a><a name="p17384104313563"></a>数据类型：torch.Tensor 或者 tuple&lt;torch.Tensor&gt;</p>
<div class="notice" id="note159106287423"><a name="note159106287423"></a><a name="note159106287423"></a><span class="noticetitle"> 须知： </span><div class="noticebody"><p id="p1491042816421"><a name="p1491042816421"></a><a name="p1491042816421"></a>（1）混合精度接口需保证效果，输入数据至少要使用32张图片预处理生成的torch.Tensor，推荐使用128张图片生成。</p>
<p id="p14248174820210"><a name="p14248174820210"></a><a name="p14248174820210"></a>（2）如果图片未进行预处理，直接使用auto模式，由于是精度优先策略，可能会出现全8bit场景。</p>
</div></div>
</td>
</tr>
<tr id="row1247735514453"><td class="cellrowborder" valign="top" width="17.96%" headers="mcps1.1.5.1.1 "><p id="p124771955194519"><a name="p124771955194519"></a><a name="p124771955194519"></a>mixed_precision_config</p>
</td>
<td class="cellrowborder" valign="top" width="11.16%" headers="mcps1.1.5.1.2 "><p id="p16477055174514"><a name="p16477055174514"></a><a name="p16477055174514"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="30.080000000000002%" headers="mcps1.1.5.1.3 "><p id="p5477955194518"><a name="p5477955194518"></a><a name="p5477955194518"></a>自动混合精度量化配置。</p>
</td>
<td class="cellrowborder" valign="top" width="40.8%" headers="mcps1.1.5.1.4 "><p id="p19141134575616"><a name="p19141134575616"></a><a name="p19141134575616"></a>数据类型：dict</p>
<p id="p3329mcpsimp"><a name="p3329mcpsimp"></a><a name="p3329mcpsimp"></a>以下配置样例仅用作语法演示。</p>
<a name="ul3330mcpsimp"></a><a name="ul3330mcpsimp"></a><ul id="ul3330mcpsimp"><li>使用自适应混合精度量化策略:<pre class="codeblock" id="codeblock15994165319586"><a name="codeblock15994165319586"></a><a name="codeblock15994165319586"></a>{
'mode': 'auto'
}</pre>
</li><li>使用自定义混合精度量化策略:<pre class="codeblock" id="codeblock12743130165911"><a name="codeblock12743130165911"></a><a name="codeblock12743130165911"></a>{
'mode': 'custom',
'weights_compress_ratio': 2.0,
'flops_compress_ratio': 1.0
}</pre>
</li></ul>
</td>
</tr>
<tr id="row9478115510451"><td class="cellrowborder" valign="top" width="17.96%" headers="mcps1.1.5.1.1 "><p id="p20478455144514"><a name="p20478455144514"></a><a name="p20478455144514"></a>save_path</p>
</td>
<td class="cellrowborder" valign="top" width="11.16%" headers="mcps1.1.5.1.2 "><p id="p447815558452"><a name="p447815558452"></a><a name="p447815558452"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="30.080000000000002%" headers="mcps1.1.5.1.3 "><p id="p17478355184514"><a name="p17478355184514"></a><a name="p17478355184514"></a>自动混合精度简易量化配置文件保存路径</p>
</td>
<td class="cellrowborder" valign="top" width="40.8%" headers="mcps1.1.5.1.4 "><p id="p19768124511567"><a name="p19768124511567"></a><a name="p19768124511567"></a>数据类型：str</p>
</td>
</tr>
</tbody>
</table>

**表 1**  自动混合精度量化配置说明

<a name="table034641465219"></a>
<table><thead align="left"><tr id="row134616149526"><th class="cellrowborder" valign="top" width="17.94%" id="mcps1.2.5.1.1"><p id="p73464144528"><a name="p73464144528"></a><a name="p73464144528"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="9.34%" id="mcps1.2.5.1.2"><p id="p18511175710347"><a name="p18511175710347"></a><a name="p18511175710347"></a>数据类型</p>
</th>
<th class="cellrowborder" valign="top" width="13.780000000000001%" id="mcps1.2.5.1.3"><p id="p334618141529"><a name="p334618141529"></a><a name="p334618141529"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="58.940000000000005%" id="mcps1.2.5.1.4"><p id="p117081439548"><a name="p117081439548"></a><a name="p117081439548"></a>参数解释</p>
</th>
</tr>
</thead>
<tbody><tr id="row134651405215"><td class="cellrowborder" valign="top" width="17.94%" headers="mcps1.2.5.1.1 "><p id="p1934681418521"><a name="p1934681418521"></a><a name="p1934681418521"></a>mode</p>
</td>
<td class="cellrowborder" valign="top" width="9.34%" headers="mcps1.2.5.1.2 "><p id="p9511175793419"><a name="p9511175793419"></a><a name="p9511175793419"></a>string</p>
</td>
<td class="cellrowborder" valign="top" width="13.780000000000001%" headers="mcps1.2.5.1.3 "><p id="p17346914145215"><a name="p17346914145215"></a><a name="p17346914145215"></a>['custom', 'auto']</p>
</td>
<td class="cellrowborder" valign="top" width="58.940000000000005%" headers="mcps1.2.5.1.4 "><p id="p9708203205420"><a name="p9708203205420"></a><a name="p9708203205420"></a>'custom'：表示使用自定义压缩率模式生成混合精度简易量化配置文件。</p>
<p id="p115474348563"><a name="p115474348563"></a><a name="p115474348563"></a>'auto'：表示使用自适应压缩率模式生成混合精度简易量化配置文件。算法自动生成一个相对较优的压缩率，并基于此压缩率生成简易量化配置文件。模型首次进行混合精度量化，推荐先使用此模式得到一个相对较优的压缩率，后续可基于此压缩率，配置为custom模式继续调优。</p>
</td>
</tr>
<tr id="row7346014185214"><td class="cellrowborder" valign="top" width="17.94%" headers="mcps1.2.5.1.1 "><p id="p14346214185214"><a name="p14346214185214"></a><a name="p14346214185214"></a>weights_compress_ratio</p>
</td>
<td class="cellrowborder" valign="top" width="9.34%" headers="mcps1.2.5.1.2 "><p id="p55111057193414"><a name="p55111057193414"></a><a name="p55111057193414"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="13.780000000000001%" headers="mcps1.2.5.1.3 "><p id="p434681419523"><a name="p434681419523"></a><a name="p434681419523"></a>[1.0, 2.0]</p>
</td>
<td class="cellrowborder" valign="top" width="58.940000000000005%" headers="mcps1.2.5.1.4 "><p id="p16232195710225"><a name="p16232195710225"></a><a name="p16232195710225"></a>权重压缩率：[不压缩权重，权重全4bit压缩]。</p>
</td>
</tr>
<tr id="row1234619144520"><td class="cellrowborder" valign="top" width="17.94%" headers="mcps1.2.5.1.1 "><p id="p53471314145214"><a name="p53471314145214"></a><a name="p53471314145214"></a>flops_compress_ratio</p>
</td>
<td class="cellrowborder" valign="top" width="9.34%" headers="mcps1.2.5.1.2 "><p id="p1351135793417"><a name="p1351135793417"></a><a name="p1351135793417"></a>float</p>
</td>
<td class="cellrowborder" valign="top" width="13.780000000000001%" headers="mcps1.2.5.1.3 "><p id="p10322175010116"><a name="p10322175010116"></a><a name="p10322175010116"></a>[1.0, 4.0]</p>
</td>
<td class="cellrowborder" valign="top" width="58.940000000000005%" headers="mcps1.2.5.1.4 "><p id="p370811313544"><a name="p370811313544"></a><a name="p370811313544"></a>计算量压缩率：[不压缩计算量，计算量全4bit压缩]</p>
<p id="p199011031307"><a name="p199011031307"></a><a name="p199011031307"></a>计算量压缩率会影响权重压缩率，当计算量全4bit压缩时，权重也会同步全4bit压缩。</p>
<p id="p1089182133011"><a name="p1089182133011"></a><a name="p1089182133011"></a></p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-note.gif) **说明：** 
>1.  混合精度的模型压缩率，在weights\_compress\_ratio 和 flops\_compress\_ratio 中，是按照权重8bit和计算量8bit为基准。
>2.  模型的输入和输出支持torch.tensor 或者tuple<torch.tensor\>或者list<torch.tensor\>，请确保模型符合要求，否则混合精度生成量化配置文件会出错。
>3.  Hi3519DV500和Hi3516CV610混精策略差异说明：
>    -   auto模式：
>        -   Hi3519DV500：以压缩om大小为目标，其支持在a8w8、a8w4间搜索最优的混精配置。
>        -   Hi3516CV610：以压缩flops为目标，其支持在a8w8、a8w4间搜索最优的混精配置。
>    -   custom模式：
>        -   Hi3519DV500：先压缩flops，om大小不满足指定压缩率时再压缩om大小；其支持在a8w8、a8w4、a4w4间搜索满足压缩率的最优精度混精配置。
>        -   Hi3516CV610：先压缩flops，om大小不满足指定压缩率时再压缩om大小；当flops压缩率在\[1.0，2.0\]在a8w8、a8w4间搜索最优精度混精配置；当flops压缩率在（2.0，4.0\]在a8w8、a8w4、a4w4间最优精度混精配置。

返回值说明：无

函数输出：将混合精度量化生成的bit位宽配置信息写入函数参数指定的简易量化配置文件

## AdvancedPostTrainingQuantizer<a name="ZH-CN_TOPIC_0000001447329098"></a>

功能说明：AMCT提供APTQ（AdvancedPostTrainingQuantizer高级离线量化）方法进行推理，替换原有的PTQ推理，在不影响原有的量化插层和bit设置策略下，提供一个可学习的量化参数方法，对推理后的量化参数进行优化后固定，最终输出fx.GraphModule模型。

函数原型：

```
aptq_quantizer = amct.AdvancedPostTrainingQuantizer()
optimized_model= aptq_quantizer.optimize(model: torch.fx.GraphModule, inputs, iters：int, keep_gpu: boolean)
```

参数说明：

<a name="table18477145518453"></a>
<table><thead align="left"><tr id="row144777556459"><th class="cellrowborder" valign="top" width="14.67%" id="mcps1.1.5.1.1"><p id="p3271mcpsimp"><a name="p3271mcpsimp"></a><a name="p3271mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="14.760000000000002%" id="mcps1.1.5.1.2"><p id="p3273mcpsimp"><a name="p3273mcpsimp"></a><a name="p3273mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="33.15%" id="mcps1.1.5.1.3"><p id="p3275mcpsimp"><a name="p3275mcpsimp"></a><a name="p3275mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="37.419999999999995%" id="mcps1.1.5.1.4"><p id="p3277mcpsimp"><a name="p3277mcpsimp"></a><a name="p3277mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row2047745534516"><td class="cellrowborder" valign="top" width="14.67%" headers="mcps1.1.5.1.1 "><p id="p1347719558455"><a name="p1347719558455"></a><a name="p1347719558455"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="14.760000000000002%" headers="mcps1.1.5.1.2 "><p id="p204771955104520"><a name="p204771955104520"></a><a name="p204771955104520"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.15%" headers="mcps1.1.5.1.3 "><p id="p19477165512456"><a name="p19477165512456"></a><a name="p19477165512456"></a>torch.fx.GraphModule 已经量化后模型</p>
</td>
<td class="cellrowborder" valign="top" width="37.419999999999995%" headers="mcps1.1.5.1.4 "><p id="p6477855134511"><a name="p6477855134511"></a><a name="p6477855134511"></a>必须输入，数据类型：torch.fx.GraphModule</p>
</td>
</tr>
<tr id="row0477115594515"><td class="cellrowborder" valign="top" width="14.67%" headers="mcps1.1.5.1.1 "><p id="p184771355174515"><a name="p184771355174515"></a><a name="p184771355174515"></a>inputs</p>
</td>
<td class="cellrowborder" valign="top" width="14.760000000000002%" headers="mcps1.1.5.1.2 "><p id="p84771555164512"><a name="p84771555164512"></a><a name="p84771555164512"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.15%" headers="mcps1.1.5.1.3 "><p id="p1147715513453"><a name="p1147715513453"></a><a name="p1147715513453"></a>模型的输入推理数据，用于进行aptq推理的输入数据，可以输入单Tensor，包含多组tensors的tuple，或者是torch.utils.data.DataLoader</p>
</td>
<td class="cellrowborder" valign="top" width="37.419999999999995%" headers="mcps1.1.5.1.4 "><p id="p17384104313563"><a name="p17384104313563"></a><a name="p17384104313563"></a>必须输入，数据类型：torch.Tensor / tuple(torch.Tensor) / torch.utils.data.DataLoader</p>
<div class="notice" id="note1662919261320"><a name="note1662919261320"></a><a name="note1662919261320"></a><span class="noticetitle"> 须知： </span><div class="noticebody"><a name="ul14849106516"></a><a name="ul14849106516"></a><ul id="ul14849106516"><li>高级离线量化接口需保证效果，输入数据推荐使用1024张图片预处理生成的torch.Tensor，数据过少会有精度风险。</li><li>输入数据需要是NCHW格式，首维度必须是N。</li></ul>
</div></div>
</td>
</tr>
<tr id="row1247735514453"><td class="cellrowborder" valign="top" width="14.67%" headers="mcps1.1.5.1.1 "><p id="p124771955194519"><a name="p124771955194519"></a><a name="p124771955194519"></a>iters</p>
</td>
<td class="cellrowborder" valign="top" width="14.760000000000002%" headers="mcps1.1.5.1.2 "><p id="p16477055174514"><a name="p16477055174514"></a><a name="p16477055174514"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.15%" headers="mcps1.1.5.1.3 "><p id="p1580110269403"><a name="p1580110269403"></a><a name="p1580110269403"></a>迭代次数</p>
</td>
<td class="cellrowborder" valign="top" width="37.419999999999995%" headers="mcps1.1.5.1.4 "><p id="p2070610229413"><a name="p2070610229413"></a><a name="p2070610229413"></a>可选，迭代次数，默认迭代次数为20000</p>
<div class="caution" id="note1649519217190"><a name="note1649519217190"></a><a name="note1649519217190"></a><span class="cautiontitle"> 注意： </span><div class="cautionbody"><p id="p124951721101918"><a name="p124951721101918"></a><a name="p124951721101918"></a>一般情况不建议减少迭代次数，如要修改，自定义迭代次数需大于10000，迭代次数过少会影响精度。</p>
</div></div>
</td>
</tr>
<tr id="row9478115510451"><td class="cellrowborder" valign="top" width="14.67%" headers="mcps1.1.5.1.1 "><p id="p20478455144514"><a name="p20478455144514"></a><a name="p20478455144514"></a>keep_gpu</p>
</td>
<td class="cellrowborder" valign="top" width="14.760000000000002%" headers="mcps1.1.5.1.2 "><p id="p447815558452"><a name="p447815558452"></a><a name="p447815558452"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.15%" headers="mcps1.1.5.1.3 "><p id="p3792103584011"><a name="p3792103584011"></a><a name="p3792103584011"></a>是否完全使用GPU运算</p>
</td>
<td class="cellrowborder" valign="top" width="37.419999999999995%" headers="mcps1.1.5.1.4 "><p id="p397574616403"><a name="p397574616403"></a><a name="p397574616403"></a>可选，默认True，使用GPU进行运算</p>
</td>
</tr>
</tbody>
</table>

返回值说明：

optimized\_model：torch.fx.GraphModule （经过高级离线量化后生成的fx模型）

>![](public_sys-resources/icon-note.gif) **说明：** 
>为了更好的控制优化过程，APTQ提供相关参数配置，在一般情形，这些超参不需要过多修改。在某些精度损失异常的场景，可以通过调整超参来定位和尝试解决问题，APTQ Config参数配置说明可参考[参数配置说明](#ZH-CN_TOPIC_0000001680182561)
>以修改APTQ config的batch\_size 为示例：
>```
>aptq_quantizer = amct.AdvancedPostTrainingQuantizer()
># 设置batch_size 为16
>aptq_quantizer.config.batch_size = 16
>optimized_model= aptq_quantizer.optimize(model: torch.fx.GraphModule, inputs, iters：int, keep_gpu: boolean)
>```

## enable\_dump<a name="ZH-CN_TOPIC_0000001497408969"></a>

功能说明：调用此函数，该函数会把下一次量化模型推理过程每一层的输出保存为一个文件，有效期仅一次forword。

函数原型：

```
enable_dump(model: torch.fx.GraphModule, dump_dir=None, dump_format=None)
```

参数说明：

<a name="table3495mcpsimp"></a>
<table><thead align="left"><tr id="row3502mcpsimp"><th class="cellrowborder" valign="top" width="17%" id="mcps1.1.5.1.1"><p id="p3504mcpsimp"><a name="p3504mcpsimp"></a><a name="p3504mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="13%" id="mcps1.1.5.1.2"><p id="p3506mcpsimp"><a name="p3506mcpsimp"></a><a name="p3506mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="25.869999999999997%" id="mcps1.1.5.1.3"><p id="p3508mcpsimp"><a name="p3508mcpsimp"></a><a name="p3508mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="44.13%" id="mcps1.1.5.1.4"><p id="p3510mcpsimp"><a name="p3510mcpsimp"></a><a name="p3510mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3512mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p1333451412560"><a name="p1333451412560"></a><a name="p1333451412560"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3516mcpsimp"><a name="p3516mcpsimp"></a><a name="p3516mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="25.869999999999997%" headers="mcps1.1.5.1.3 "><p id="p3518mcpsimp"><a name="p3518mcpsimp"></a><a name="p3518mcpsimp"></a>量化训练后的模型</p>
</td>
<td class="cellrowborder" valign="top" width="44.13%" headers="mcps1.1.5.1.4 "><p id="p3520mcpsimp"><a name="p3520mcpsimp"></a><a name="p3520mcpsimp"></a>数据类型：torch.fx.GraphModule</p>
</td>
</tr>
<tr id="row3521mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p54572718588"><a name="p54572718588"></a><a name="p54572718588"></a>dump_dir</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3525mcpsimp"><a name="p3525mcpsimp"></a><a name="p3525mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="25.869999999999997%" headers="mcps1.1.5.1.3 "><p id="p18375727175817"><a name="p18375727175817"></a><a name="p18375727175817"></a>数据保存的目录</p>
</td>
<td class="cellrowborder" valign="top" width="44.13%" headers="mcps1.1.5.1.4 "><p id="p20736145911148"><a name="p20736145911148"></a><a name="p20736145911148"></a>默认值：None</p>
<p id="p3529mcpsimp"><a name="p3529mcpsimp"></a><a name="p3529mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3530mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p239916147589"><a name="p239916147589"></a><a name="p239916147589"></a>dump_format</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3534mcpsimp"><a name="p3534mcpsimp"></a><a name="p3534mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="25.869999999999997%" headers="mcps1.1.5.1.3 "><p id="p3536mcpsimp"><a name="p3536mcpsimp"></a><a name="p3536mcpsimp"></a>保存数据的文件格式</p>
</td>
<td class="cellrowborder" valign="top" width="44.13%" headers="mcps1.1.5.1.4 "><p id="p445212165012"><a name="p445212165012"></a><a name="p445212165012"></a>默认值：None</p>
<p id="p3540mcpsimp"><a name="p3540mcpsimp"></a><a name="p3540mcpsimp"></a>数据类型：string 支持.npy  .float .txt 文件类型</p>
</td>
</tr>
</tbody>
</table>

返回值说明：无。

函数输出：模型每一层输出的值保存为一个文件。

## restore\_quant\_model\_fx<a name="ZH-CN_TOPIC_0000001447489014"></a>

功能说明：使用量化模型的config.json和量化模型保存的权重文件pt，将用户未量化的模型重新加载为量化模型

函数原型：

```
restore_quant_model_fx(config_file: str, model: torch.nn.Module, pth_file: str, state_dict_name: str = None)
```

<a name="table3495mcpsimp"></a>
<table><thead align="left"><tr id="row3502mcpsimp"><th class="cellrowborder" valign="top" width="17%" id="mcps1.1.5.1.1"><p id="p3504mcpsimp"><a name="p3504mcpsimp"></a><a name="p3504mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="12.989999999999998%" id="mcps1.1.5.1.2"><p id="p3506mcpsimp"><a name="p3506mcpsimp"></a><a name="p3506mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="43.01%" id="mcps1.1.5.1.3"><p id="p3508mcpsimp"><a name="p3508mcpsimp"></a><a name="p3508mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="27%" id="mcps1.1.5.1.4"><p id="p3510mcpsimp"><a name="p3510mcpsimp"></a><a name="p3510mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3512mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p1333451412560"><a name="p1333451412560"></a><a name="p1333451412560"></a>config_file</p>
</td>
<td class="cellrowborder" valign="top" width="12.989999999999998%" headers="mcps1.1.5.1.2 "><p id="p3516mcpsimp"><a name="p3516mcpsimp"></a><a name="p3516mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43.01%" headers="mcps1.1.5.1.3 "><p id="p3518mcpsimp"><a name="p3518mcpsimp"></a><a name="p3518mcpsimp"></a>量化训练后保存的模型量化配置文件</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3520mcpsimp"><a name="p3520mcpsimp"></a><a name="p3520mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3521mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p3523mcpsimp"><a name="p3523mcpsimp"></a><a name="p3523mcpsimp"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="12.989999999999998%" headers="mcps1.1.5.1.2 "><p id="p3525mcpsimp"><a name="p3525mcpsimp"></a><a name="p3525mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43.01%" headers="mcps1.1.5.1.3 "><p id="p3527mcpsimp"><a name="p3527mcpsimp"></a><a name="p3527mcpsimp"></a>原始未量化pytorch模型</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3529mcpsimp"><a name="p3529mcpsimp"></a><a name="p3529mcpsimp"></a>数据类型：torch.nn.Module</p>
</td>
</tr>
<tr id="row3530mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p22431129175613"><a name="p22431129175613"></a><a name="p22431129175613"></a>pth_file</p>
</td>
<td class="cellrowborder" valign="top" width="12.989999999999998%" headers="mcps1.1.5.1.2 "><p id="p3534mcpsimp"><a name="p3534mcpsimp"></a><a name="p3534mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43.01%" headers="mcps1.1.5.1.3 "><p id="p3536mcpsimp"><a name="p3536mcpsimp"></a><a name="p3536mcpsimp"></a>量化模型的权重文件路径</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3540mcpsimp"><a name="p3540mcpsimp"></a><a name="p3540mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3541mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p3543mcpsimp"><a name="p3543mcpsimp"></a><a name="p3543mcpsimp"></a>state_dict_name</p>
</td>
<td class="cellrowborder" valign="top" width="12.989999999999998%" headers="mcps1.1.5.1.2 "><p id="p3545mcpsimp"><a name="p3545mcpsimp"></a><a name="p3545mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43.01%" headers="mcps1.1.5.1.3 "><p id="p0949132112469"><a name="p0949132112469"></a><a name="p0949132112469"></a>权重文件中的权重对应的键值</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3549mcpsimp"><a name="p3549mcpsimp"></a><a name="p3549mcpsimp"></a>默认值：None</p>
<p id="p13310112317315"><a name="p13310112317315"></a><a name="p13310112317315"></a>数据类型：字符串</p>
</td>
</tr>
</tbody>
</table>

返回值说明：量化模型。

## QuantAnalyzer<a name="ZH-CN_TOPIC_0000001849905137"></a>

功能说明：对pytorch浮点模型或amct量化模型进行量化误差分析，通过分析网络中的整体量化误差情况、单层量化误差情况，生成误差分析报告和统计分布文件。

函数原型：

```
quant_analyzer = amct.QuantAnalyzer(model: torch.nn.Module, input_data: Union[torch.Tensor, Tuple, List], save_path: str)

# quant_analyzer.layerwise_analyze() # 分析网络中单独的量化层对网络输出的影响情况
# quant_analyzer.graphwise_analyze() # 分析网络中的每层的量化输出对浮点的余弦相似度误差情况
# quant_analyzer.statistical_analyze() # 统计每一层量化前后的输出以及权重的统计分布情况
# quant_analyzer.single_op_analyze() # 分析网络中的单算子量化误差情况
quant_analyzer.analyze() # 总分析接口，包含layerwise_analyze、graphwise_analyze、statistical_analyze和single_op_analyze结果
```

参数说明：

<a name="table18477145518453"></a>
<table><thead align="left"><tr id="row144777556459"><th class="cellrowborder" valign="top" width="14.67%" id="mcps1.1.5.1.1"><p id="p3271mcpsimp"><a name="p3271mcpsimp"></a><a name="p3271mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="14.760000000000002%" id="mcps1.1.5.1.2"><p id="p3273mcpsimp"><a name="p3273mcpsimp"></a><a name="p3273mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="33.15%" id="mcps1.1.5.1.3"><p id="p3275mcpsimp"><a name="p3275mcpsimp"></a><a name="p3275mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="37.419999999999995%" id="mcps1.1.5.1.4"><p id="p3277mcpsimp"><a name="p3277mcpsimp"></a><a name="p3277mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row2047745534516"><td class="cellrowborder" valign="top" width="14.67%" headers="mcps1.1.5.1.1 "><p id="p1347719558455"><a name="p1347719558455"></a><a name="p1347719558455"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="14.760000000000002%" headers="mcps1.1.5.1.2 "><p id="p279654618380"><a name="p279654618380"></a><a name="p279654618380"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.15%" headers="mcps1.1.5.1.3 "><p id="p1779684683813"><a name="p1779684683813"></a><a name="p1779684683813"></a>待量化的模型，已加载权重，或者经过AMCT量化后的模型</p>
</td>
<td class="cellrowborder" valign="top" width="37.419999999999995%" headers="mcps1.1.5.1.4 "><p id="p4796346163810"><a name="p4796346163810"></a><a name="p4796346163810"></a>数据类型：torch.nn.Module / 量化后的GraphModule</p>
</td>
</tr>
<tr id="row0477115594515"><td class="cellrowborder" valign="top" width="14.67%" headers="mcps1.1.5.1.1 "><p id="p184771355174515"><a name="p184771355174515"></a><a name="p184771355174515"></a>inputs</p>
</td>
<td class="cellrowborder" valign="top" width="14.760000000000002%" headers="mcps1.1.5.1.2 "><p id="p56211556173810"><a name="p56211556173810"></a><a name="p56211556173810"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.15%" headers="mcps1.1.5.1.3 "><p id="p146211356173815"><a name="p146211356173815"></a><a name="p146211356173815"></a>模型的输入推理数据，用于量化误差分析。</p>
</td>
<td class="cellrowborder" valign="top" width="37.419999999999995%" headers="mcps1.1.5.1.4 "><p id="p96211856173815"><a name="p96211856173815"></a><a name="p96211856173815"></a>数据类型：torch.Tensor / tuple&lt;torch.Tensor&gt; / List&lt;torch.Tensor&gt;</p>
<div class="note" id="note988323118336"><a name="note988323118336"></a><a name="note988323118336"></a><span class="notetitle"> 说明： </span><div class="notebody"><p id="p14248174820210"><a name="p14248174820210"></a><a name="p14248174820210"></a>为保证精度分析功能的准确性，建议输入为真实图片预处理生成的torch.Tensor</p>
</div></div>
</td>
</tr>
<tr id="row1247735514453"><td class="cellrowborder" valign="top" width="14.67%" headers="mcps1.1.5.1.1 "><p id="p124771955194519"><a name="p124771955194519"></a><a name="p124771955194519"></a>save_dir</p>
</td>
<td class="cellrowborder" valign="top" width="14.760000000000002%" headers="mcps1.1.5.1.2 "><p id="p447815558452"><a name="p447815558452"></a><a name="p447815558452"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.15%" headers="mcps1.1.5.1.3 "><p id="p17478355184514"><a name="p17478355184514"></a><a name="p17478355184514"></a>量化分析报告保存路径。</p>
</td>
<td class="cellrowborder" valign="top" width="37.419999999999995%" headers="mcps1.1.5.1.4 "><p id="p1351143104418"><a name="p1351143104418"></a><a name="p1351143104418"></a>默认值：None</p>
<p id="p19768124511567"><a name="p19768124511567"></a><a name="p19768124511567"></a>数据类型：str</p>
</td>
</tr>
</tbody>
</table>

1.  graphwise\_analyze 每层的量化输出对浮点的余弦相似度分析输出文件：graphwise\_analysis\_report.html 包含 Cosine Similarity（余弦相似度）页面。
2.  layerwise\_analyze 网络单层量化误差分析输出文件：layerwise\_analysis\_report.html 包含 Sensitivity Analysis（敏感度分析）页面。
3.  statistical\_analyze 量化前后数据统计分布输出文件：statistic.csv 统计分布文件、Output Hist Plot（每层输出直方图）页面和Weight Hist Plot（权重输出直方图）页面。
4.  single\_op\_analyze 单算子量化前后误差分析输出文件：single\_op\_quant\_analysis\_report.html包含Single Op quant With weight 带权重的单算子量化误差分析页面和Single Op Quant 单算子量化误差分析页面。
5.  analyze 精度误差分析总接口输出文件：
    1.  quant\_analysis\_report.html 包含Sensitivity Analysis（敏感度分析）页面、Cosine Similarity（余弦相似度）页面、Output Hist Plot（每层输出直方图）页面、Weight Hist Plot（权重输出直方图）页面、Single Op quant With weight 带权重的单算子量化误差分析页面和Single Op Quant 单算子量化误差分析页面。
    2.  statistic.csv 统计分布文件。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>1.  若模型输出为多个tensor，在计算损失时，若指标为余弦相似度，则分别计算各输出的余弦相似度以量化损失，并选取把最小值作为模型损失值；对于非余弦相似度的损失计算时，把最大值作为模型指标，比如敏感度。但无法指定某路输出进行量化分析。
>2.  如果模型的输出不是list\(tensor1,tensor2\)或tuple\(tensor1,tensor2\)或tensor格式输出时，则无法进行量化分析。
>解决以上问题，可以通过对量化分析工具打patch的方式进行自定义。示例如下：
>```
>from hotwheels.amct_pytorch.fx.analyzer import quant_analyzer
>from typing import Union, Tuple, List
>@torch.no_grad()
>def custom_model_forward(model: any, input_data: Union[torch.Tensor, Tuple, List]):
>    if isinstance(input_data, tuple):
>        out = model(*input_data)
>    else:
>        out = model(input_data)
>    # 针对某路模型输出进行量化分析。
>    # out is dict
>    return out.model_output
>    # out is tuple list
>    # return out[1]
>setattr(quant_analyzer, '_model_forward', custom_model_forward)
>quant_analyzer = amct.QuantAnalyzer(model: torch.nn.Module, input_data: Union[torch.Tensor, Tuple, List], save_path: str)
>quant_analyzer.analyze()
>```

# 静态图量化限制<a name="ZH-CN_TOPIC_0000001617815160"></a>

-   **[不支持torch的自动混精模式](#ZH-CN_TOPIC_0000001666655461)**  

-   **[不支持动态控制流](#ZH-CN_TOPIC_0000001617655764)**  

## 不支持torch的自动混精模式<a name="ZH-CN_TOPIC_0000001666655461"></a>

AMCT基于模型中float32类型的数据进行量化，如果使用torch的自动混精模式（amp），模型的中的数据类型转变为float16，会导致精度损失。

## 不支持动态控制流<a name="ZH-CN_TOPIC_0000001617655764"></a>

由于torch的静态图机制不支持动态控制流，因此AMCT工具也不支持动态控制流，关于动态控制流的约束和规避方法请参考[fx.symbolic\_trace异常场景汇总](#ZH-CN_TOPIC_0000001446830070)。

# 动态图版本说明<a name="ZH-CN_TOPIC_0000001773932836"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>Hi3516CV610不支持动态图版本。

amct动态图版本的功能和API在静态图版本中仍能够正常使用。动态图版本的模型压缩量化工具在该场景下需借助通过pytorch导出onnx的方式构建图结构，并添加拓展标记层记录层名，以此建立pytorch和onnx层名的映射。量化工具通过该方式，实现模型的量化配置的生成、量化层的插入和量化参数的保存。但是，由于pytorch与onnx的算子映射不能一一对应，例如pytorch中的GlobalAvgPooling算子，在onnx中会被拆分为Pad+Pool的算子组合，因此，动态图版本中的量化策略需要对上述转换的场景进行特殊适配。此外，动态图版本中用户的量化model如果存在function类型算子，如torch.nn.functional.sigmoid，需要手动替换成module实现，以保证量化层名的标记。上述特点均易导致工具代码的灵活性和扩展性差，用户使用不方便，不易维护等问题。

-   **[接口说明](#ZH-CN_TOPIC_0000001773773176)**  

-   **[动态图版本FAQ](#ZH-CN_TOPIC_0000001773932848)**  

-   **[拓展单输入单输出module量化](#ZH-CN_TOPIC_0000001773773192)**  

-   **[动态图附录](#ZH-CN_TOPIC_0000001820572873)**  

## 接口说明<a name="ZH-CN_TOPIC_0000001773773176"></a>

-   **[训练后量化](#ZH-CN_TOPIC_0000001820572857)**  

-   **[量化感知训练](#ZH-CN_TOPIC_0000001820452837)**  

### 训练后量化<a name="ZH-CN_TOPIC_0000001820572857"></a>

-   **[create\_quant\_config](#ZH-CN_TOPIC_0000001820452833)**  

-   **[quantize\_model](#ZH-CN_TOPIC_0000001773932840)**  

-   **[save\_model](#ZH-CN_TOPIC_0000001773773180)**  

-   **[update\_bn\_status](#ZH-CN_TOPIC_0000001820572861)**  

#### create\_quant\_config<a name="ZH-CN_TOPIC_0000001820452833"></a>

create\_quant\_config

功能说明：训练后量化接口，根据图的结构找到所有可量化的层，自动生成量化配置文件，并将可量化层的量化配置信息写入文件。

函数原型：

```
create_quant_config(config_file, model, input_data, skip_layers=None, batch_num=1, activation_offset=True, config_defination=None)
```

参数说明：

<a name="table3262mcpsimp"></a>
<table><thead align="left"><tr id="row3269mcpsimp"><th class="cellrowborder" valign="top" width="11%" id="mcps1.1.5.1.1"><p id="p3271mcpsimp"><a name="p3271mcpsimp"></a><a name="p3271mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="12.920000000000002%" id="mcps1.1.5.1.2"><p id="p3273mcpsimp"><a name="p3273mcpsimp"></a><a name="p3273mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="33.08%" id="mcps1.1.5.1.3"><p id="p3275mcpsimp"><a name="p3275mcpsimp"></a><a name="p3275mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="43%" id="mcps1.1.5.1.4"><p id="p3277mcpsimp"><a name="p3277mcpsimp"></a><a name="p3277mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3279mcpsimp"><td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.1 "><p id="p3281mcpsimp"><a name="p3281mcpsimp"></a><a name="p3281mcpsimp"></a>config_file</p>
</td>
<td class="cellrowborder" valign="top" width="12.920000000000002%" headers="mcps1.1.5.1.2 "><p id="p3283mcpsimp"><a name="p3283mcpsimp"></a><a name="p3283mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.08%" headers="mcps1.1.5.1.3 "><p id="p3285mcpsimp"><a name="p3285mcpsimp"></a><a name="p3285mcpsimp"></a>待生成的量化配置文件存放路径及名称。</p>
<p id="p3286mcpsimp"><a name="p3286mcpsimp"></a><a name="p3286mcpsimp"></a>如果存放路径下已经存在该文件，则调用该接口时会覆盖已有文件。</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.4 "><p id="p3288mcpsimp"><a name="p3288mcpsimp"></a><a name="p3288mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3289mcpsimp"><td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.1 "><p id="p3291mcpsimp"><a name="p3291mcpsimp"></a><a name="p3291mcpsimp"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="12.920000000000002%" headers="mcps1.1.5.1.2 "><p id="p3293mcpsimp"><a name="p3293mcpsimp"></a><a name="p3293mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.08%" headers="mcps1.1.5.1.3 "><p id="p3295mcpsimp"><a name="p3295mcpsimp"></a><a name="p3295mcpsimp"></a>待量化的模型，已加载权重。</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.4 "><p id="p3297mcpsimp"><a name="p3297mcpsimp"></a><a name="p3297mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
<tr id="row3298mcpsimp"><td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.1 "><p id="p3300mcpsimp"><a name="p3300mcpsimp"></a><a name="p3300mcpsimp"></a>input_data</p>
</td>
<td class="cellrowborder" valign="top" width="12.920000000000002%" headers="mcps1.1.5.1.2 "><p id="p3302mcpsimp"><a name="p3302mcpsimp"></a><a name="p3302mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.08%" headers="mcps1.1.5.1.3 "><p id="p3304mcpsimp"><a name="p3304mcpsimp"></a><a name="p3304mcpsimp"></a>模型的输入数据。一个torch.tensor会被等价为tuple（torch.tensor）。</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.4 "><p id="p3306mcpsimp"><a name="p3306mcpsimp"></a><a name="p3306mcpsimp"></a>数据类型：tuple</p>
</td>
</tr>
<tr id="row3307mcpsimp"><td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.1 "><p id="p3309mcpsimp"><a name="p3309mcpsimp"></a><a name="p3309mcpsimp"></a>skip_layers</p>
</td>
<td class="cellrowborder" valign="top" width="12.920000000000002%" headers="mcps1.1.5.1.2 "><p id="p3311mcpsimp"><a name="p3311mcpsimp"></a><a name="p3311mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.08%" headers="mcps1.1.5.1.3 "><p id="p3313mcpsimp"><a name="p3313mcpsimp"></a><a name="p3313mcpsimp"></a>可量化但不需要量化的层的层名。</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.4 "><p id="p3315mcpsimp"><a name="p3315mcpsimp"></a><a name="p3315mcpsimp"></a>默认值：None</p>
<p id="p3316mcpsimp"><a name="p3316mcpsimp"></a><a name="p3316mcpsimp"></a>数据类型：list，列表中元素类型为string</p>
<p id="p3317mcpsimp"><a name="p3317mcpsimp"></a><a name="p3317mcpsimp"></a>使用约束：如果使用简易配置文件作为入参，则该参数需要在简易配置文件中设置，此时输入参数中该参数配置不生效。</p>
</td>
</tr>
<tr id="row3318mcpsimp"><td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.1 "><p id="p3320mcpsimp"><a name="p3320mcpsimp"></a><a name="p3320mcpsimp"></a>batch_num</p>
</td>
<td class="cellrowborder" valign="top" width="12.920000000000002%" headers="mcps1.1.5.1.2 "><p id="p3322mcpsimp"><a name="p3322mcpsimp"></a><a name="p3322mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.08%" headers="mcps1.1.5.1.3 "><p id="p3324mcpsimp"><a name="p3324mcpsimp"></a><a name="p3324mcpsimp"></a>量化使用的batch数量，即使用多少个batch的数据生成量化因子。</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.4 "><p id="p3326mcpsimp"><a name="p3326mcpsimp"></a><a name="p3326mcpsimp"></a>数据类型：int</p>
<p id="p3327mcpsimp"><a name="p3327mcpsimp"></a><a name="p3327mcpsimp"></a>取值范围：大于0的整数</p>
<p id="p3328mcpsimp"><a name="p3328mcpsimp"></a><a name="p3328mcpsimp"></a>默认值：1</p>
<p id="p3329mcpsimp"><a name="p3329mcpsimp"></a><a name="p3329mcpsimp"></a>使用约束：</p>
<a name="ul3330mcpsimp"></a><a name="ul3330mcpsimp"></a><ul id="ul3330mcpsimp"><li>batch_num不宜过大，batch_num与batch_size的乘积为量化过程中使用的图片数量，过多的图片会占用较大的内存。</li><li>如果使用简易配置文件作为入参，则该参数需要在简易配置文件中设置，此时输入参数中该参数配置不生效。</li></ul>
</td>
</tr>
<tr id="row3333mcpsimp"><td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.1 "><p id="p3335mcpsimp"><a name="p3335mcpsimp"></a><a name="p3335mcpsimp"></a>activation_offset</p>
</td>
<td class="cellrowborder" valign="top" width="12.920000000000002%" headers="mcps1.1.5.1.2 "><p id="p3337mcpsimp"><a name="p3337mcpsimp"></a><a name="p3337mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.08%" headers="mcps1.1.5.1.3 "><p id="p3339mcpsimp"><a name="p3339mcpsimp"></a><a name="p3339mcpsimp"></a>数据量化是否带offset。</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.4 "><p id="p3341mcpsimp"><a name="p3341mcpsimp"></a><a name="p3341mcpsimp"></a>默认值：true</p>
<p id="p3342mcpsimp"><a name="p3342mcpsimp"></a><a name="p3342mcpsimp"></a>数据类型：bool</p>
<p id="p3343mcpsimp"><a name="p3343mcpsimp"></a><a name="p3343mcpsimp"></a>使用约束：如果使用简易配置文件作为入参，则该参数需要在简易配置文件中设置，此时输入参数中该参数配置不生效。</p>
</td>
</tr>
<tr id="row3344mcpsimp"><td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.1 "><p id="p3346mcpsimp"><a name="p3346mcpsimp"></a><a name="p3346mcpsimp"></a>config_defination</p>
</td>
<td class="cellrowborder" valign="top" width="12.920000000000002%" headers="mcps1.1.5.1.2 "><p id="p3348mcpsimp"><a name="p3348mcpsimp"></a><a name="p3348mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.08%" headers="mcps1.1.5.1.3 "><p id="p3350mcpsimp"><a name="p3350mcpsimp"></a><a name="p3350mcpsimp"></a>基于calibration_config_pytorch.proto文件生成的简易量化配置文件<em id="i3351mcpsimp"><a name="i3351mcpsimp"></a><a name="i3351mcpsimp"></a>quant</em>.cfg，calibration_config_pytorch.proto文件所在路径为：<em id="i3352mcpsimp"><a name="i3352mcpsimp"></a><a name="i3352mcpsimp"></a>AMCT安装目录</em>/amct_pytorch/proto/calibration_config_pytorch.proto。</p>
<p id="p3353mcpsimp"><a name="p3353mcpsimp"></a><a name="p3353mcpsimp"></a>calibration_config_pytorch.proto文件参数解释以及生成的<em id="i3354mcpsimp"><a name="i3354mcpsimp"></a><a name="i3354mcpsimp"></a>quant</em>.cfg简易量化配置文件样例请参见<a href="#ZH-CN_TOPIC_0000001820452849">训练后量化简易配置文件说明</a>。</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.4 "><p id="p3357mcpsimp"><a name="p3357mcpsimp"></a><a name="p3357mcpsimp"></a>默认值：None</p>
<p id="p3358mcpsimp"><a name="p3358mcpsimp"></a><a name="p3358mcpsimp"></a>数据类型：string</p>
<p id="p3359mcpsimp"><a name="p3359mcpsimp"></a><a name="p3359mcpsimp"></a>使用约束：当取值为None时，使用输入参数生成配置文件；否则，忽略输入的其他量化参数（skip_layers，batch_num，activation_offset），根据简易量化配置文件参数config_defination生成json格式的配置文件。</p>
</td>
</tr>
</tbody>
</table>

返回值说明：无。

函数输出：输出一个json格式的量化配置文件（重新执行量化时，该接口输出的量化配置文件将会被覆盖）。

```
{ 
    "version":1, 
    "batch_num":2, 
    "activation_offset":true, 
    "do_fusion":true, 
    "skip_fusion_layers":[], 
    "conv1":{ 
        "quant_enable":true, 
        "activation_quant_params":[
{ 
                "max_percentile":0.999999, 
                "min_percentile":0.999999, 
                "search_range":[ 
                    0.7, 
                    1.3 
                ], 
                "search_step":0.01 
            }
], 
        "weight_quant_params":{ 
            "channel_wise":true 
        } 
    }, 
    "layer1.0.conv1":{ 
        "quant_enable":true, 
        "activation_quant_params":[
{ 
                "max_percentile":0.999999, 
                "min_percentile":0.999999, 
                "search_range":[ 
                    0.7, 
                    1.3 
                ], 
                "search_step":0.01 
            }
```

```
        ], 
         "weight_quant_params":{ 
             "channel_wise":false 
         } 
     } 
 }
```

调用示例：

```
import hotwheels.amct_pytorch as amct 
# 建立待量化的网络图结构 
model = build_model() 
model.load_state_dict(torch.load(state_dict_path)) 
input_data = tuple([torch.randn(input_shape)]) 
model.eval() 
 
# 生成量化配置文件 
amct.create_quant_config(config_file="./configs/config.json", 
                         model=model, 
                         input_data=input_data, 
                         skip_layers=None, 
                         batch_num=1, 
                         activation_offset=True)
```

#### quantize\_model<a name="ZH-CN_TOPIC_0000001773932840"></a>

功能说明：训练后量化接口，将输入的待量化的图结构按照给定的量化配置文件进行量化处理，在传入的图结构中插入量化相关的算子，生成量化因子记录文件record\_file，返回修改后的torch.nn.module校准模型。

函数原型：

```
calibration_torch_model = quantize_model(config_file, modfied_onnx_file, record_file, model, input_data, input_names=None, output_names=None, dynamic_axes=None)
```

参数说明：

<a name="table3376mcpsimp"></a>
<table><thead align="left"><tr id="row3383mcpsimp"><th class="cellrowborder" valign="top" width="15.151515151515152%" id="mcps1.1.5.1.1"><p id="p3385mcpsimp"><a name="p3385mcpsimp"></a><a name="p3385mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="14.14141414141414%" id="mcps1.1.5.1.2"><p id="p3387mcpsimp"><a name="p3387mcpsimp"></a><a name="p3387mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="45.45454545454545%" id="mcps1.1.5.1.3"><p id="p3389mcpsimp"><a name="p3389mcpsimp"></a><a name="p3389mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="25.252525252525253%" id="mcps1.1.5.1.4"><p id="p3391mcpsimp"><a name="p3391mcpsimp"></a><a name="p3391mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3393mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3395mcpsimp"><a name="p3395mcpsimp"></a><a name="p3395mcpsimp"></a>config_file</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3397mcpsimp"><a name="p3397mcpsimp"></a><a name="p3397mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3399mcpsimp"><a name="p3399mcpsimp"></a><a name="p3399mcpsimp"></a>用户生成的量化配置文件，用于指定模型network中量化层的配置情况。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3401mcpsimp"><a name="p3401mcpsimp"></a><a name="p3401mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3402mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3404mcpsimp"><a name="p3404mcpsimp"></a><a name="p3404mcpsimp"></a>modfied_onnx_file</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3406mcpsimp"><a name="p3406mcpsimp"></a><a name="p3406mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3408mcpsimp"><a name="p3408mcpsimp"></a><a name="p3408mcpsimp"></a>文件名，用于存储融合后模型的onnx格式。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3410mcpsimp"><a name="p3410mcpsimp"></a><a name="p3410mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3411mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3413mcpsimp"><a name="p3413mcpsimp"></a><a name="p3413mcpsimp"></a>record_file</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3415mcpsimp"><a name="p3415mcpsimp"></a><a name="p3415mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3417mcpsimp"><a name="p3417mcpsimp"></a><a name="p3417mcpsimp"></a>量化因子记录文件路径及名称。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3419mcpsimp"><a name="p3419mcpsimp"></a><a name="p3419mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3420mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3422mcpsimp"><a name="p3422mcpsimp"></a><a name="p3422mcpsimp"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3424mcpsimp"><a name="p3424mcpsimp"></a><a name="p3424mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3426mcpsimp"><a name="p3426mcpsimp"></a><a name="p3426mcpsimp"></a>待量化的模型，已加载权重。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3428mcpsimp"><a name="p3428mcpsimp"></a><a name="p3428mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
<tr id="row3429mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3431mcpsimp"><a name="p3431mcpsimp"></a><a name="p3431mcpsimp"></a>input_data</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3433mcpsimp"><a name="p3433mcpsimp"></a><a name="p3433mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3435mcpsimp"><a name="p3435mcpsimp"></a><a name="p3435mcpsimp"></a>模型的输入数据。一个torch.tensor会被等价为tuple（torch.tensor）。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3437mcpsimp"><a name="p3437mcpsimp"></a><a name="p3437mcpsimp"></a>数据类型：tuple</p>
</td>
</tr>
<tr id="row3438mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3440mcpsimp"><a name="p3440mcpsimp"></a><a name="p3440mcpsimp"></a>input_names</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3442mcpsimp"><a name="p3442mcpsimp"></a><a name="p3442mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3444mcpsimp"><a name="p3444mcpsimp"></a><a name="p3444mcpsimp"></a>模型的输入的名称，用于modfied_onnx_file中显示。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3446mcpsimp"><a name="p3446mcpsimp"></a><a name="p3446mcpsimp"></a>默认值：None</p>
<p id="p3447mcpsimp"><a name="p3447mcpsimp"></a><a name="p3447mcpsimp"></a>数据类型：list(string)</p>
</td>
</tr>
<tr id="row3448mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3450mcpsimp"><a name="p3450mcpsimp"></a><a name="p3450mcpsimp"></a>output_names</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3452mcpsimp"><a name="p3452mcpsimp"></a><a name="p3452mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3454mcpsimp"><a name="p3454mcpsimp"></a><a name="p3454mcpsimp"></a>模型的输出的名称，用于modfied_onnx_file中显示。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3456mcpsimp"><a name="p3456mcpsimp"></a><a name="p3456mcpsimp"></a>默认值：None</p>
<p id="p3457mcpsimp"><a name="p3457mcpsimp"></a><a name="p3457mcpsimp"></a>数据类型：list(string)</p>
</td>
</tr>
<tr id="row3458mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3460mcpsimp"><a name="p3460mcpsimp"></a><a name="p3460mcpsimp"></a>dynamic_axes</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3462mcpsimp"><a name="p3462mcpsimp"></a><a name="p3462mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3464mcpsimp"><a name="p3464mcpsimp"></a><a name="p3464mcpsimp"></a>对模型输入输出动态轴的指定，例如对于输入inputs（NCHW），N、H、W为不确定大小，输出outputs（NL），N为不确定大小，则{"inputs": [0,2,3], "outputs": [0]}</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3466mcpsimp"><a name="p3466mcpsimp"></a><a name="p3466mcpsimp"></a>默认值：None</p>
<p id="p3467mcpsimp"><a name="p3467mcpsimp"></a><a name="p3467mcpsimp"></a>数据类型：dict&lt;string, dict&lt;python:int, string&gt;&gt; or dict&lt;string, list(int)<em id="i3468mcpsimp"><a name="i3468mcpsimp"></a><a name="i3468mcpsimp"></a>&gt;</em></p>
</td>
</tr>
<tr id="row3469mcpsimp"><td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.5.1.1 "><p id="p3471mcpsimp"><a name="p3471mcpsimp"></a><a name="p3471mcpsimp"></a>calibration_torch_model</p>
</td>
<td class="cellrowborder" valign="top" width="14.14141414141414%" headers="mcps1.1.5.1.2 "><p id="p3473mcpsimp"><a name="p3473mcpsimp"></a><a name="p3473mcpsimp"></a>返回值</p>
</td>
<td class="cellrowborder" valign="top" width="45.45454545454545%" headers="mcps1.1.5.1.3 "><p id="p3475mcpsimp"><a name="p3475mcpsimp"></a><a name="p3475mcpsimp"></a>修改后的torch.nn.module校准模型。</p>
</td>
<td class="cellrowborder" valign="top" width="25.252525252525253%" headers="mcps1.1.5.1.4 "><p id="p3477mcpsimp"><a name="p3477mcpsimp"></a><a name="p3477mcpsimp"></a>默认值：None</p>
<p id="p3478mcpsimp"><a name="p3478mcpsimp"></a><a name="p3478mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
</tbody>
</table>

返回值说明：

返回修改后的torch.nn.module校准模型和原始图结构。

调用示例：

```
import hotwheels.amct_pytorch as amct 
# 建立待量化的网络图结构 
model = build_model() 
model.load_state_dict(torch.load(state_dict_path)) 
input_data = tuple([torch.randn(input_shape)]) 
 
scale_offset_record_file = os.path.join(TMP, 'scale_offset_record.txt') 
modified_model = os.path.join(TMP, 'modified_model.onnx') 
# 插入量化API 
calibration_torch_model = amct.quantize_model(config_json_file, 
                                        modified_model, 
                                        scale_offset_record_file, 
                                        model, 
                                        input_data, 
                                        input_names=['input'], 
                                        output_names=['output'], 
                                        dynamic_axes={'input':{0: 'batch_size'}, 
                                                      'output':{0: 'batch_size'}})
```

#### save\_model<a name="ZH-CN_TOPIC_0000001773773180"></a>

功能说明：训练后量化接口，根据量化因子记录文件record\_file将用户待量化的模型保存为可以在ONNX Runtime环境进行量化精度仿真的精度仿真模型，和可以在SoC做推理的部署模型。

约束说明：

-   在网络推理的batch数目达到batch\_num后，再调用该接口，否则量化因子不正确，量化结果不正确。
-   该接口只接收[quantize\_model](#ZH-CN_TOPIC_0000001773932840)接口产生的onnx类型模型文件。
-   该接口需要输入量化因子记录文件，量化因子记录文件在[quantize\_model](#ZH-CN_TOPIC_0000001773932840)阶段生成，在模型推理阶段填充有效值。

函数原型：

```
save_model(modfied_onnx_file, record_file, save_path, calibration_torch_model)
```

参数说明：

<a name="table3495mcpsimp"></a>
<table><thead align="left"><tr id="row3502mcpsimp"><th class="cellrowborder" valign="top" width="17%" id="mcps1.1.5.1.1"><p id="p3504mcpsimp"><a name="p3504mcpsimp"></a><a name="p3504mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="13%" id="mcps1.1.5.1.2"><p id="p3506mcpsimp"><a name="p3506mcpsimp"></a><a name="p3506mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="43%" id="mcps1.1.5.1.3"><p id="p3508mcpsimp"><a name="p3508mcpsimp"></a><a name="p3508mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="27%" id="mcps1.1.5.1.4"><p id="p3510mcpsimp"><a name="p3510mcpsimp"></a><a name="p3510mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3512mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p3514mcpsimp"><a name="p3514mcpsimp"></a><a name="p3514mcpsimp"></a>modfied_onnx_file</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3516mcpsimp"><a name="p3516mcpsimp"></a><a name="p3516mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.3 "><p id="p3518mcpsimp"><a name="p3518mcpsimp"></a><a name="p3518mcpsimp"></a>文件名，存储融合后模型的onnx格式。</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3520mcpsimp"><a name="p3520mcpsimp"></a><a name="p3520mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3521mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p3523mcpsimp"><a name="p3523mcpsimp"></a><a name="p3523mcpsimp"></a>record_file</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3525mcpsimp"><a name="p3525mcpsimp"></a><a name="p3525mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.3 "><p id="p3527mcpsimp"><a name="p3527mcpsimp"></a><a name="p3527mcpsimp"></a>文件名，存储量化因子</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3529mcpsimp"><a name="p3529mcpsimp"></a><a name="p3529mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3530mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p3532mcpsimp"><a name="p3532mcpsimp"></a><a name="p3532mcpsimp"></a>save_path</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3534mcpsimp"><a name="p3534mcpsimp"></a><a name="p3534mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.3 "><p id="p3536mcpsimp"><a name="p3536mcpsimp"></a><a name="p3536mcpsimp"></a>模型存放路径。</p>
<p id="p3537mcpsimp"><a name="p3537mcpsimp"></a><a name="p3537mcpsimp"></a>该路径需要包含模型名前缀，例如./quantized_model/*<em id="i3538mcpsimp"><a name="i3538mcpsimp"></a><a name="i3538mcpsimp"></a>model</em>。</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3540mcpsimp"><a name="p3540mcpsimp"></a><a name="p3540mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3541mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.1.5.1.1 "><p id="p3543mcpsimp"><a name="p3543mcpsimp"></a><a name="p3543mcpsimp"></a>calibration_torch_model</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.2 "><p id="p3545mcpsimp"><a name="p3545mcpsimp"></a><a name="p3545mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.1.5.1.3 "><p id="p3547mcpsimp"><a name="p3547mcpsimp"></a><a name="p3547mcpsimp"></a>有quantize_model接口返回的经过量化的模型文件</p>
</td>
<td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.5.1.4 "><p id="p3549mcpsimp"><a name="p3549mcpsimp"></a><a name="p3549mcpsimp"></a>数据类型：torch.nn.Module</p>
</td>
</tr>
</tbody>
</table>

返回值说明：无。

函数输出：

-   精度仿真模型文件：ONNX格式的模型文件，模型名中包含fake\_quant，可以在ONNX Runtime环境进行精度仿真。
-   部署模型文件：ONNX格式的模型文件，模型名中包含deploy，经过ATC转换工具转换后可部署到在SoC。

重新执行量化时，该接口输出的上述文件将会被覆盖。

调用示例：

```
import hotwheels.amct_pytorch as amct 
# 进行网络推理，期间完成量化 
for i in batch_num: 
    output = calibration_model(input_batch) 
# 插入API，将量化的模型存为onnx文件 
amct.save_model(modfied_onnx_file="./tmp/modified_model.onnx", 
record_file=”./tmp/scale_offset_record.txt”,
                save_path="./results/model",
                calibration_torch_model)
```

#### update\_bn\_status<a name="ZH-CN_TOPIC_0000001820572861"></a>

功能说明：该接口只在4bit calibration算法时调用，用于更新BN层的权重为可学习状态或不可学习状态。

函数原型：

```
update_bn_status(calibration_model, training=True)
```

参数说明：

<a name="table3565mcpsimp"></a>
<table><thead align="left"><tr id="row3572mcpsimp"><th class="cellrowborder" valign="top" width="15.740000000000002%" id="mcps1.1.5.1.1"><p id="p3574mcpsimp"><a name="p3574mcpsimp"></a><a name="p3574mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="12.26%" id="mcps1.1.5.1.2"><p id="p3576mcpsimp"><a name="p3576mcpsimp"></a><a name="p3576mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="42%" id="mcps1.1.5.1.3"><p id="p3578mcpsimp"><a name="p3578mcpsimp"></a><a name="p3578mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="30%" id="mcps1.1.5.1.4"><p id="p3580mcpsimp"><a name="p3580mcpsimp"></a><a name="p3580mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3582mcpsimp"><td class="cellrowborder" valign="top" width="15.740000000000002%" headers="mcps1.1.5.1.1 "><p id="p3584mcpsimp"><a name="p3584mcpsimp"></a><a name="p3584mcpsimp"></a>calibration_model</p>
</td>
<td class="cellrowborder" valign="top" width="12.26%" headers="mcps1.1.5.1.2 "><p id="p3586mcpsimp"><a name="p3586mcpsimp"></a><a name="p3586mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="42%" headers="mcps1.1.5.1.3 "><p id="p3588mcpsimp"><a name="p3588mcpsimp"></a><a name="p3588mcpsimp"></a>待修改BN状态的模型文件</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3590mcpsimp"><a name="p3590mcpsimp"></a><a name="p3590mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
<tr id="row3591mcpsimp"><td class="cellrowborder" valign="top" width="15.740000000000002%" headers="mcps1.1.5.1.1 "><p id="p3593mcpsimp"><a name="p3593mcpsimp"></a><a name="p3593mcpsimp"></a>training</p>
</td>
<td class="cellrowborder" valign="top" width="12.26%" headers="mcps1.1.5.1.2 "><p id="p3595mcpsimp"><a name="p3595mcpsimp"></a><a name="p3595mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="42%" headers="mcps1.1.5.1.3 "><p id="p3597mcpsimp"><a name="p3597mcpsimp"></a><a name="p3597mcpsimp"></a>True: 更新BN的权重为可学习状态</p>
<p id="p3598mcpsimp"><a name="p3598mcpsimp"></a><a name="p3598mcpsimp"></a>False: 更新BN的权重为不可学习状态</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3600mcpsimp"><a name="p3600mcpsimp"></a><a name="p3600mcpsimp"></a>数据类型：bool</p>
</td>
</tr>
</tbody>
</table>

返回值说明：无。

调用示例：

```
import hotwheels.amct_pytorch as amct 
# 建立待量化的网络图结构 

modified_model = os.path.join(TMP, 'modified_model.onnx') 
# 插入API，修改BN为可学习状态 
amct.update_bn_status(calibration_model, False)
```

### 量化感知训练<a name="ZH-CN_TOPIC_0000001820452837"></a>

-   **[create\_quant\_retrain\_config](#ZH-CN_TOPIC_0000001773932844)**  

-   **[create\_quant\_retrain\_model](#ZH-CN_TOPIC_0000001773773184)**  

-   **[restore\_quant\_retrain\_model](#ZH-CN_TOPIC_0000001820572865)**  

-   **[save\_quant\_retrain\_model](#ZH-CN_TOPIC_0000001820452841)**  

#### create\_quant\_retrain\_config<a name="ZH-CN_TOPIC_0000001773932844"></a>

功能说明：量化感知训练接口，根据图的结构找到所有可量化的层，自动生成量化配置文件，并将可量化层的量化配置信息写入配置文件。

函数原型：

```
create_quant_retrain_config(config_file, model, input_data, config_defination=None)
```

参数说明：

<a name="table3610mcpsimp"></a>
<table><thead align="left"><tr id="row3617mcpsimp"><th class="cellrowborder" valign="top" width="13%" id="mcps1.1.5.1.1"><p id="p3619mcpsimp"><a name="p3619mcpsimp"></a><a name="p3619mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="11%" id="mcps1.1.5.1.2"><p id="p3621mcpsimp"><a name="p3621mcpsimp"></a><a name="p3621mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="46%" id="mcps1.1.5.1.3"><p id="p3623mcpsimp"><a name="p3623mcpsimp"></a><a name="p3623mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="30%" id="mcps1.1.5.1.4"><p id="p3625mcpsimp"><a name="p3625mcpsimp"></a><a name="p3625mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3627mcpsimp"><td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.1 "><p id="p3629mcpsimp"><a name="p3629mcpsimp"></a><a name="p3629mcpsimp"></a>config_file</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3631mcpsimp"><a name="p3631mcpsimp"></a><a name="p3631mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.1.5.1.3 "><p id="p3633mcpsimp"><a name="p3633mcpsimp"></a><a name="p3633mcpsimp"></a>待生成的量化感知训练配置文件存放路径及名称。</p>
<p id="p3634mcpsimp"><a name="p3634mcpsimp"></a><a name="p3634mcpsimp"></a>如果存放路径下已经存在该文件，则调用该接口时会覆盖已有文件。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3636mcpsimp"><a name="p3636mcpsimp"></a><a name="p3636mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3637mcpsimp"><td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.1 "><p id="p3639mcpsimp"><a name="p3639mcpsimp"></a><a name="p3639mcpsimp"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3641mcpsimp"><a name="p3641mcpsimp"></a><a name="p3641mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.1.5.1.3 "><p id="p3643mcpsimp"><a name="p3643mcpsimp"></a><a name="p3643mcpsimp"></a>待进行量化感知训练的模型，已加载权重。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3645mcpsimp"><a name="p3645mcpsimp"></a><a name="p3645mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
<tr id="row3646mcpsimp"><td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.1 "><p id="p3648mcpsimp"><a name="p3648mcpsimp"></a><a name="p3648mcpsimp"></a>input_data</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3650mcpsimp"><a name="p3650mcpsimp"></a><a name="p3650mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.1.5.1.3 "><p id="p3652mcpsimp"><a name="p3652mcpsimp"></a><a name="p3652mcpsimp"></a>模型的输入数据。一个torch.tensor会被等价为tuple(torch.tensor)。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3654mcpsimp"><a name="p3654mcpsimp"></a><a name="p3654mcpsimp"></a>数据类型：tuple</p>
</td>
</tr>
<tr id="row3655mcpsimp"><td class="cellrowborder" valign="top" width="13%" headers="mcps1.1.5.1.1 "><p id="p3657mcpsimp"><a name="p3657mcpsimp"></a><a name="p3657mcpsimp"></a>config_defination</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3659mcpsimp"><a name="p3659mcpsimp"></a><a name="p3659mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.1.5.1.3 "><p id="p3661mcpsimp"><a name="p3661mcpsimp"></a><a name="p3661mcpsimp"></a>简易配置文件。</p>
<p id="p3662mcpsimp"><a name="p3662mcpsimp"></a><a name="p3662mcpsimp"></a>基于retrain_config_pytorch.proto文件生成的简易配置文件quant.cfg，</p>
<p id="p3663mcpsimp"><a name="p3663mcpsimp"></a><a name="p3663mcpsimp"></a>retrain_config_pytorch.proto文件所在路径为：<em id="i3664mcpsimp"><a name="i3664mcpsimp"></a><a name="i3664mcpsimp"></a>AMCT安装目录</em>/amct_pytorch/proto/retrain_config_pytorch.proto。</p>
<p id="p3665mcpsimp"><a name="p3665mcpsimp"></a><a name="p3665mcpsimp"></a>retrain_config_pytorch.proto文件参数解释以及生成的<em id="i3666mcpsimp"><a name="i3666mcpsimp"></a><a name="i3666mcpsimp"></a>quant</em>.cfg简易量化配置文件样例请参见“<a href="#ZH-CN_TOPIC_0000001773932856">量化感知训练简易配置文件说明</a>”。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3669mcpsimp"><a name="p3669mcpsimp"></a><a name="p3669mcpsimp"></a>默认值：None</p>
<p id="p3670mcpsimp"><a name="p3670mcpsimp"></a><a name="p3670mcpsimp"></a>数据类型：string</p>
<p id="p3671mcpsimp"><a name="p3671mcpsimp"></a><a name="p3671mcpsimp"></a>使用约束：当取值为None时，使用输入参数生成配置文件；否则，根据量化感知训练简易配置文件参数config_defination生成json格式的配置文件。</p>
</td>
</tr>
</tbody>
</table>

返回值说明：无。

函数输出：输出一个json格式的量化感知训练配置文件（重新执行量化感知训练时，该接口输出的配置文件将会被覆盖）。样例如下：

```
{ 
    "version":1, 
    "batch_num":1, 
    "conv1":{
    "retrain_enable":true,
          "retrain_data_config":[
             {
                "algo":"luq_quantize",
                "num_bits":8
             }
    ],
        "retrain_weight_config":{
            "algo":"arq_retrain",
            "num_bits":8,
            "channel_wise":true
        }
},
"layer1.0.conv1":{
        "retrain_enable":true,
        "retrain_data_config":[
            {
                "algo":"luq_quantize",
                "num_bits":8
            }
    ],
        "retrain_weight_config":{
            "algo":"lnq_retrain",
            "num_bits":4,
            "clip_max":3.0,
            "cluster_freq":1200,
            "max_iteration":1000,
            "min_distance":0.0001,
"channel_wise":false
    }
},
"layer1.0.eltwise_add":{
        "retrain_enable":true,
        "retrain_data_config":[
            {
                "algo":"luq_quantize",
                "num_bits":8
            },
            {
                "algo":"luq_quantize",
                "num_bits":8
            }
    ]
},
    "fc":{
        "retrain_enable":true,
        "retrain_data_config":[
            {
                 "algo":"luq_quantize",
                 "num_bits":8
            }
    ],
        "retrain_weight_config":{
            "algo":"arq_retrain",
            "num_bits":8,
            "channel_wise":false
        }
    }
```

```
}
```

调用示例：

```
import hotwheels.amct_pytorch as amct 
# 建立待量化的网络图结构 
model = build_model() 
model.load_state_dict(torch.load(state_dict_path)) 
input_data = tuple([torch.randn(input_shape)]) 
  
# 生成量化配置文件 
amct.create_quant_retrain_config(config_file="./configs/config.json", 
                            model=model, 
                            input_data=input_data)
```

#### create\_quant\_retrain\_model<a name="ZH-CN_TOPIC_0000001773773184"></a>

功能说明：量化感知训练接口，将输入的待量化的图结构按照给定的量化配置文件进行量化处理，在传入的图结构中插入量化相关的算子（数据和权重的量化感知训练层以及找N的层），生成量化因子记录文件record\_file，返回修改后可用于量化感知训练的torch.nn.module模型。

函数原型：

```
quant_retrain_model = create_quant_retrain_model (config_file, model, record_file, input_data)
```

参数说明：

<a name="table3740mcpsimp"></a>
<table><thead align="left"><tr id="row3747mcpsimp"><th class="cellrowborder" valign="top" width="17.82178217821782%" id="mcps1.1.5.1.1"><p id="p3749mcpsimp"><a name="p3749mcpsimp"></a><a name="p3749mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="7.940794079407941%" id="mcps1.1.5.1.2"><p id="p3751mcpsimp"><a name="p3751mcpsimp"></a><a name="p3751mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="44.53445344534453%" id="mcps1.1.5.1.3"><p id="p3753mcpsimp"><a name="p3753mcpsimp"></a><a name="p3753mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="29.7029702970297%" id="mcps1.1.5.1.4"><p id="p3755mcpsimp"><a name="p3755mcpsimp"></a><a name="p3755mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3757mcpsimp"><td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.1.5.1.1 "><p id="p3759mcpsimp"><a name="p3759mcpsimp"></a><a name="p3759mcpsimp"></a>config_file</p>
</td>
<td class="cellrowborder" valign="top" width="7.940794079407941%" headers="mcps1.1.5.1.2 "><p id="p3761mcpsimp"><a name="p3761mcpsimp"></a><a name="p3761mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44.53445344534453%" headers="mcps1.1.5.1.3 "><p id="p3763mcpsimp"><a name="p3763mcpsimp"></a><a name="p3763mcpsimp"></a>用户生成的量化感知训练配置文件，用于指定模型network中量化层的配置。</p>
</td>
<td class="cellrowborder" valign="top" width="29.7029702970297%" headers="mcps1.1.5.1.4 "><p id="p3765mcpsimp"><a name="p3765mcpsimp"></a><a name="p3765mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3766mcpsimp"><td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.1.5.1.1 "><p id="p3768mcpsimp"><a name="p3768mcpsimp"></a><a name="p3768mcpsimp"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="7.940794079407941%" headers="mcps1.1.5.1.2 "><p id="p3770mcpsimp"><a name="p3770mcpsimp"></a><a name="p3770mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44.53445344534453%" headers="mcps1.1.5.1.3 "><p id="p3772mcpsimp"><a name="p3772mcpsimp"></a><a name="p3772mcpsimp"></a>待进行量化感知训练的模型，已加载权重。</p>
</td>
<td class="cellrowborder" valign="top" width="29.7029702970297%" headers="mcps1.1.5.1.4 "><p id="p3774mcpsimp"><a name="p3774mcpsimp"></a><a name="p3774mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
<tr id="row3775mcpsimp"><td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.1.5.1.1 "><p id="p3777mcpsimp"><a name="p3777mcpsimp"></a><a name="p3777mcpsimp"></a>record_file</p>
</td>
<td class="cellrowborder" valign="top" width="7.940794079407941%" headers="mcps1.1.5.1.2 "><p id="p3779mcpsimp"><a name="p3779mcpsimp"></a><a name="p3779mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44.53445344534453%" headers="mcps1.1.5.1.3 "><p id="p3781mcpsimp"><a name="p3781mcpsimp"></a><a name="p3781mcpsimp"></a>量化因子记录文件路径及名称。</p>
</td>
<td class="cellrowborder" valign="top" width="29.7029702970297%" headers="mcps1.1.5.1.4 "><p id="p3783mcpsimp"><a name="p3783mcpsimp"></a><a name="p3783mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3784mcpsimp"><td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.1.5.1.1 "><p id="p3786mcpsimp"><a name="p3786mcpsimp"></a><a name="p3786mcpsimp"></a>input_data</p>
</td>
<td class="cellrowborder" valign="top" width="7.940794079407941%" headers="mcps1.1.5.1.2 "><p id="p3788mcpsimp"><a name="p3788mcpsimp"></a><a name="p3788mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44.53445344534453%" headers="mcps1.1.5.1.3 "><p id="p3790mcpsimp"><a name="p3790mcpsimp"></a><a name="p3790mcpsimp"></a>模型的输入数据。一个torch.tensor会被等价为tuple(torch.tensor)。</p>
</td>
<td class="cellrowborder" valign="top" width="29.7029702970297%" headers="mcps1.1.5.1.4 "><p id="p3792mcpsimp"><a name="p3792mcpsimp"></a><a name="p3792mcpsimp"></a>数据类型：tuple</p>
</td>
</tr>
<tr id="row3793mcpsimp"><td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.1.5.1.1 "><p id="p3795mcpsimp"><a name="p3795mcpsimp"></a><a name="p3795mcpsimp"></a>quant_retrain_model</p>
</td>
<td class="cellrowborder" valign="top" width="7.940794079407941%" headers="mcps1.1.5.1.2 "><p id="p3797mcpsimp"><a name="p3797mcpsimp"></a><a name="p3797mcpsimp"></a>返回值</p>
</td>
<td class="cellrowborder" valign="top" width="44.53445344534453%" headers="mcps1.1.5.1.3 "><p id="p3799mcpsimp"><a name="p3799mcpsimp"></a><a name="p3799mcpsimp"></a>修改后可用于量化感知训练的torch.nn.module模型。</p>
</td>
<td class="cellrowborder" valign="top" width="29.7029702970297%" headers="mcps1.1.5.1.4 "><p id="p3801mcpsimp"><a name="p3801mcpsimp"></a><a name="p3801mcpsimp"></a>默认值：None</p>
<p id="p3802mcpsimp"><a name="p3802mcpsimp"></a><a name="p3802mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
</tbody>
</table>

返回值说明：量化感知训练的模型。

函数输出：无。

调用示例：

```
import hotwheels.amct_pytorch as amct 
# 建立待进行量化感知训练的网络图结构 
model = build_model() 
model.load_state_dict(torch.load(state_dict_path)) 
input_data = tuple([torch.randn(input_shape)]) 
  
scale_offset_record_file = os.path.join(TMP, 'scale_offset_record.txt') 
# 插入量化API 
quant_retrain_model = amct.create_quant_retrain_model( 
               config_json_file, 
               model, 
               scale_offset_record_file, 
               input_data)
```

#### restore\_quant\_retrain\_model<a name="ZH-CN_TOPIC_0000001820572865"></a>

功能说明：量化感知训练接口，将输入的待量化的图结构按照给定的量化感知训练配置文件进行量化处理，在传入的图结构中插入量化感知训练相关的算子（数据和权重的量化感知训练层以及找N的层），生成量化因子记录文件record\_file，加载训练过程中保存的checkpoint权重参数，返回修改后的torch.nn.module量化感知训练模型。

函数原型：

```
quant_retrain_model = restore_quant_retrain_model (config_file, model, record_file, input_data, pth_file, state_dict_name=None)
```

参数说明：

<a name="table3812mcpsimp"></a>
<table><thead align="left"><tr id="row3819mcpsimp"><th class="cellrowborder" valign="top" width="18.000000000000004%" id="mcps1.1.5.1.1"><p id="p3821mcpsimp"><a name="p3821mcpsimp"></a><a name="p3821mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="11.000000000000002%" id="mcps1.1.5.1.2"><p id="p3823mcpsimp"><a name="p3823mcpsimp"></a><a name="p3823mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="33.39%" id="mcps1.1.5.1.3"><p id="p3825mcpsimp"><a name="p3825mcpsimp"></a><a name="p3825mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="37.61000000000001%" id="mcps1.1.5.1.4"><p id="p3827mcpsimp"><a name="p3827mcpsimp"></a><a name="p3827mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3829mcpsimp"><td class="cellrowborder" valign="top" width="18.000000000000004%" headers="mcps1.1.5.1.1 "><p id="p3831mcpsimp"><a name="p3831mcpsimp"></a><a name="p3831mcpsimp"></a>config_file</p>
</td>
<td class="cellrowborder" valign="top" width="11.000000000000002%" headers="mcps1.1.5.1.2 "><p id="p3833mcpsimp"><a name="p3833mcpsimp"></a><a name="p3833mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.39%" headers="mcps1.1.5.1.3 "><p id="p3835mcpsimp"><a name="p3835mcpsimp"></a><a name="p3835mcpsimp"></a>用户生成的量化感知训练配置文件，用于指定模型network中量化层的配置情况。</p>
</td>
<td class="cellrowborder" valign="top" width="37.61000000000001%" headers="mcps1.1.5.1.4 "><p id="p3837mcpsimp"><a name="p3837mcpsimp"></a><a name="p3837mcpsimp"></a>数据类型：string</p>
<p id="p3838mcpsimp"><a name="p3838mcpsimp"></a><a name="p3838mcpsimp"></a>使用约束：该接口输入的config.json必须和<a href="#ZH-CN_TOPIC_0000001773773184">create_quant_retrain_model</a>接口输入的config.json一致。</p>
</td>
</tr>
<tr id="row3840mcpsimp"><td class="cellrowborder" valign="top" width="18.000000000000004%" headers="mcps1.1.5.1.1 "><p id="p3842mcpsimp"><a name="p3842mcpsimp"></a><a name="p3842mcpsimp"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="11.000000000000002%" headers="mcps1.1.5.1.2 "><p id="p3844mcpsimp"><a name="p3844mcpsimp"></a><a name="p3844mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.39%" headers="mcps1.1.5.1.3 "><p id="p3846mcpsimp"><a name="p3846mcpsimp"></a><a name="p3846mcpsimp"></a>待进行量化感知训练的原始模型，未加载权重。</p>
</td>
<td class="cellrowborder" valign="top" width="37.61000000000001%" headers="mcps1.1.5.1.4 "><p id="p3848mcpsimp"><a name="p3848mcpsimp"></a><a name="p3848mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
<tr id="row3849mcpsimp"><td class="cellrowborder" valign="top" width="18.000000000000004%" headers="mcps1.1.5.1.1 "><p id="p3851mcpsimp"><a name="p3851mcpsimp"></a><a name="p3851mcpsimp"></a>record_file</p>
</td>
<td class="cellrowborder" valign="top" width="11.000000000000002%" headers="mcps1.1.5.1.2 "><p id="p3853mcpsimp"><a name="p3853mcpsimp"></a><a name="p3853mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.39%" headers="mcps1.1.5.1.3 "><p id="p3855mcpsimp"><a name="p3855mcpsimp"></a><a name="p3855mcpsimp"></a>量化因子记录文件路径及名称。</p>
</td>
<td class="cellrowborder" valign="top" width="37.61000000000001%" headers="mcps1.1.5.1.4 "><p id="p3857mcpsimp"><a name="p3857mcpsimp"></a><a name="p3857mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3858mcpsimp"><td class="cellrowborder" valign="top" width="18.000000000000004%" headers="mcps1.1.5.1.1 "><p id="p3860mcpsimp"><a name="p3860mcpsimp"></a><a name="p3860mcpsimp"></a>input_data</p>
</td>
<td class="cellrowborder" valign="top" width="11.000000000000002%" headers="mcps1.1.5.1.2 "><p id="p3862mcpsimp"><a name="p3862mcpsimp"></a><a name="p3862mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.39%" headers="mcps1.1.5.1.3 "><p id="p3864mcpsimp"><a name="p3864mcpsimp"></a><a name="p3864mcpsimp"></a>模型的输入数据。一个torch.tensor会被等价为tuple（torch.tensor）。</p>
</td>
<td class="cellrowborder" valign="top" width="37.61000000000001%" headers="mcps1.1.5.1.4 "><p id="p3866mcpsimp"><a name="p3866mcpsimp"></a><a name="p3866mcpsimp"></a>数据类型：tuple</p>
</td>
</tr>
<tr id="row3867mcpsimp"><td class="cellrowborder" valign="top" width="18.000000000000004%" headers="mcps1.1.5.1.1 "><p id="p3869mcpsimp"><a name="p3869mcpsimp"></a><a name="p3869mcpsimp"></a>pth_file</p>
</td>
<td class="cellrowborder" valign="top" width="11.000000000000002%" headers="mcps1.1.5.1.2 "><p id="p3871mcpsimp"><a name="p3871mcpsimp"></a><a name="p3871mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.39%" headers="mcps1.1.5.1.3 "><p id="p3873mcpsimp"><a name="p3873mcpsimp"></a><a name="p3873mcpsimp"></a>训练过程中保存的权重文件。</p>
</td>
<td class="cellrowborder" valign="top" width="37.61000000000001%" headers="mcps1.1.5.1.4 "><p id="p3875mcpsimp"><a name="p3875mcpsimp"></a><a name="p3875mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3876mcpsimp"><td class="cellrowborder" valign="top" width="18.000000000000004%" headers="mcps1.1.5.1.1 "><p id="p3878mcpsimp"><a name="p3878mcpsimp"></a><a name="p3878mcpsimp"></a>state_dict_name</p>
</td>
<td class="cellrowborder" valign="top" width="11.000000000000002%" headers="mcps1.1.5.1.2 "><p id="p3880mcpsimp"><a name="p3880mcpsimp"></a><a name="p3880mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="33.39%" headers="mcps1.1.5.1.3 "><p id="p3882mcpsimp"><a name="p3882mcpsimp"></a><a name="p3882mcpsimp"></a>权重文件中的权重对应的键值。</p>
</td>
<td class="cellrowborder" valign="top" width="37.61000000000001%" headers="mcps1.1.5.1.4 "><p id="p3884mcpsimp"><a name="p3884mcpsimp"></a><a name="p3884mcpsimp"></a>默认值：None</p>
<p id="p3885mcpsimp"><a name="p3885mcpsimp"></a><a name="p3885mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3886mcpsimp"><td class="cellrowborder" valign="top" width="18.000000000000004%" headers="mcps1.1.5.1.1 "><p id="p3888mcpsimp"><a name="p3888mcpsimp"></a><a name="p3888mcpsimp"></a>quant_retrain_model</p>
</td>
<td class="cellrowborder" valign="top" width="11.000000000000002%" headers="mcps1.1.5.1.2 "><p id="p3890mcpsimp"><a name="p3890mcpsimp"></a><a name="p3890mcpsimp"></a>返回值</p>
</td>
<td class="cellrowborder" valign="top" width="33.39%" headers="mcps1.1.5.1.3 "><p id="p3892mcpsimp"><a name="p3892mcpsimp"></a><a name="p3892mcpsimp"></a>修改后的torch.nn.module量化感知训练模型。</p>
</td>
<td class="cellrowborder" valign="top" width="37.61000000000001%" headers="mcps1.1.5.1.4 "><p id="p3894mcpsimp"><a name="p3894mcpsimp"></a><a name="p3894mcpsimp"></a>默认值：None</p>
<p id="p3895mcpsimp"><a name="p3895mcpsimp"></a><a name="p3895mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
</tbody>
</table>

返回值说明：量化感知训练的模型。

函数输出：无。

调用示例：

```
import hotwheels.amct_pytorch as amct 
# 建立待量化的网络图结构 
model = build_model() 
input_data = tuple([torch.randn(input_shape)]) 
  
scale_offset_record_file = os.path.join(TMP, 'scale_offset_record.txt') 
# 插入量化API 
quant_retrain_model = amct.restore_quant_retrain_model( 
               config_json_file, 
               model, 
               scale_offset_record_file, 
               input_data, 
               pth_file)
```

#### save\_quant\_retrain\_model<a name="ZH-CN_TOPIC_0000001820452841"></a>

功能说明：量化感知训练接口，根据用户最终的重训练好的模型，生成最终量化精度仿真模型以及量化部署模型。

函数原型：

```
save_quant_retrain_model (config_file, model, record_file, save_path, input_data, input_names=None, output_names=None, dynamic_axes=None)
```

参数说明：

<a name="table3906mcpsimp"></a>
<table><thead align="left"><tr id="row3913mcpsimp"><th class="cellrowborder" valign="top" width="15%" id="mcps1.1.5.1.1"><p id="p3915mcpsimp"><a name="p3915mcpsimp"></a><a name="p3915mcpsimp"></a>参数名</p>
</th>
<th class="cellrowborder" valign="top" width="11%" id="mcps1.1.5.1.2"><p id="p3917mcpsimp"><a name="p3917mcpsimp"></a><a name="p3917mcpsimp"></a>输入/返回值</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.5.1.3"><p id="p3919mcpsimp"><a name="p3919mcpsimp"></a><a name="p3919mcpsimp"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="30%" id="mcps1.1.5.1.4"><p id="p3921mcpsimp"><a name="p3921mcpsimp"></a><a name="p3921mcpsimp"></a>使用限制</p>
</th>
</tr>
</thead>
<tbody><tr id="row3923mcpsimp"><td class="cellrowborder" valign="top" width="15%" headers="mcps1.1.5.1.1 "><p id="p3925mcpsimp"><a name="p3925mcpsimp"></a><a name="p3925mcpsimp"></a>config_file</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3927mcpsimp"><a name="p3927mcpsimp"></a><a name="p3927mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.5.1.3 "><p id="p3929mcpsimp"><a name="p3929mcpsimp"></a><a name="p3929mcpsimp"></a>用户生成的量化感知训练配置文件，用于指定模型network中量化层的配置情况。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3931mcpsimp"><a name="p3931mcpsimp"></a><a name="p3931mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3932mcpsimp"><td class="cellrowborder" valign="top" width="15%" headers="mcps1.1.5.1.1 "><p id="p3934mcpsimp"><a name="p3934mcpsimp"></a><a name="p3934mcpsimp"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3936mcpsimp"><a name="p3936mcpsimp"></a><a name="p3936mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.5.1.3 "><p id="p3938mcpsimp"><a name="p3938mcpsimp"></a><a name="p3938mcpsimp"></a>已进行量化感知训练后的量化模型。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3940mcpsimp"><a name="p3940mcpsimp"></a><a name="p3940mcpsimp"></a>数据类型：torch.nn.module</p>
</td>
</tr>
<tr id="row3941mcpsimp"><td class="cellrowborder" valign="top" width="15%" headers="mcps1.1.5.1.1 "><p id="p3943mcpsimp"><a name="p3943mcpsimp"></a><a name="p3943mcpsimp"></a>record_file</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3945mcpsimp"><a name="p3945mcpsimp"></a><a name="p3945mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.5.1.3 "><p id="p3947mcpsimp"><a name="p3947mcpsimp"></a><a name="p3947mcpsimp"></a>量化因子记录文件路径及名称。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3949mcpsimp"><a name="p3949mcpsimp"></a><a name="p3949mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3950mcpsimp"><td class="cellrowborder" valign="top" width="15%" headers="mcps1.1.5.1.1 "><p id="p3952mcpsimp"><a name="p3952mcpsimp"></a><a name="p3952mcpsimp"></a>save_path</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3954mcpsimp"><a name="p3954mcpsimp"></a><a name="p3954mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.5.1.3 "><p id="p3956mcpsimp"><a name="p3956mcpsimp"></a><a name="p3956mcpsimp"></a>量化模型存放路径。</p>
<p id="p3957mcpsimp"><a name="p3957mcpsimp"></a><a name="p3957mcpsimp"></a>该路径需要包含模型名前缀，例如./quantized_model/*model。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3959mcpsimp"><a name="p3959mcpsimp"></a><a name="p3959mcpsimp"></a>数据类型：string</p>
</td>
</tr>
<tr id="row3960mcpsimp"><td class="cellrowborder" valign="top" width="15%" headers="mcps1.1.5.1.1 "><p id="p3962mcpsimp"><a name="p3962mcpsimp"></a><a name="p3962mcpsimp"></a>input_data</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3964mcpsimp"><a name="p3964mcpsimp"></a><a name="p3964mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.5.1.3 "><p id="p3966mcpsimp"><a name="p3966mcpsimp"></a><a name="p3966mcpsimp"></a>模型的输入数据。一个torch.tensor会被等价为tuple（torch.tensor）。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3968mcpsimp"><a name="p3968mcpsimp"></a><a name="p3968mcpsimp"></a>数据类型：tuple</p>
</td>
</tr>
<tr id="row3969mcpsimp"><td class="cellrowborder" valign="top" width="15%" headers="mcps1.1.5.1.1 "><p id="p3971mcpsimp"><a name="p3971mcpsimp"></a><a name="p3971mcpsimp"></a>input_names</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3973mcpsimp"><a name="p3973mcpsimp"></a><a name="p3973mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.5.1.3 "><p id="p3975mcpsimp"><a name="p3975mcpsimp"></a><a name="p3975mcpsimp"></a>模型的输入的名称，用于保存的量化onnx模型中显示。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3977mcpsimp"><a name="p3977mcpsimp"></a><a name="p3977mcpsimp"></a>默认值：None</p>
<p id="p3978mcpsimp"><a name="p3978mcpsimp"></a><a name="p3978mcpsimp"></a>数据类型：list(string)</p>
</td>
</tr>
<tr id="row3979mcpsimp"><td class="cellrowborder" valign="top" width="15%" headers="mcps1.1.5.1.1 "><p id="p3981mcpsimp"><a name="p3981mcpsimp"></a><a name="p3981mcpsimp"></a>output_names</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3983mcpsimp"><a name="p3983mcpsimp"></a><a name="p3983mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.5.1.3 "><p id="p3985mcpsimp"><a name="p3985mcpsimp"></a><a name="p3985mcpsimp"></a>模型的输出的名称，用于保存的量化onnx模型中显示。</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3987mcpsimp"><a name="p3987mcpsimp"></a><a name="p3987mcpsimp"></a>默认值：None</p>
<p id="p3988mcpsimp"><a name="p3988mcpsimp"></a><a name="p3988mcpsimp"></a>数据类型：list(string)</p>
</td>
</tr>
<tr id="row3989mcpsimp"><td class="cellrowborder" valign="top" width="15%" headers="mcps1.1.5.1.1 "><p id="p3991mcpsimp"><a name="p3991mcpsimp"></a><a name="p3991mcpsimp"></a>dynamic_axes</p>
</td>
<td class="cellrowborder" valign="top" width="11%" headers="mcps1.1.5.1.2 "><p id="p3993mcpsimp"><a name="p3993mcpsimp"></a><a name="p3993mcpsimp"></a>输入</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.5.1.3 "><p id="p3995mcpsimp"><a name="p3995mcpsimp"></a><a name="p3995mcpsimp"></a>对模型输入输出动态轴的指定，例如对于输入inputs（NCHW），N、H、W为不确定大小，输出outputs（NL），N为不确定大小，则 { "inputs": [0,2,3], "outputs": [0]}</p>
</td>
<td class="cellrowborder" valign="top" width="30%" headers="mcps1.1.5.1.4 "><p id="p3998mcpsimp"><a name="p3998mcpsimp"></a><a name="p3998mcpsimp"></a>默认值：None</p>
<p id="p3999mcpsimp"><a name="p3999mcpsimp"></a><a name="p3999mcpsimp"></a>数据类型：dict&lt;string, dict&lt;python:int, string&gt;&gt; or dict&lt;string, list(int)<em id="i4000mcpsimp"><a name="i4000mcpsimp"></a><a name="i4000mcpsimp"></a>&gt;</em></p>
</td>
</tr>
</tbody>
</table>

返回值说明：无。

函数输出：

-   精度仿真模型文件：模型名中包含fake\_quant，该模型可以在ONNX Runtime环境进行精度仿真。
-   部署模型文件：模型名中包含deploy，经过ATC转换工具转换后可部署到在SoC。

重新执行量化感知训练时，该接口输出的上述文件将会被覆盖。

调用示例：

```
import hotwheels.amct_pytorch as amct 
# 建立待量化的网络图结构 
model = build_model() 
model.load_state_dict(torch.load(state_dict_path)) 
input_data = tuple([torch.randn(input_shape)]) 
# 训练量化retrain模型，训练量化因子 
train_model(quant_retrain_model, input_batch) 
# 推理量化retrain模型，导出量化因子 
infer_model(quant_retrain_model, input_batch) 
  
# 插入量化API，将量化感知训练的模型存为onnx文件 
amct.save_quant_retrain_model( 
               config_json_file, 
               model,  
               scale_offset_record_file, 
               input_data, 
               input_names=['input'], 
               output_names=['output'], 
               dynamic_axes={'input':{0: 'batch_size'}, 
                             'output':{0: 'batch_size'}})
```

>![](public_sys-resources/icon-caution.gif) **注意：** 
>1.  多GPU训练时，由于保存模型的操作涉及到写文件等操作，请务必在主进程调用save\_quant\_retrain\_model接口，防止出现写文件冲突。
>    调用示例：
>    ```
>    def is_master_proc(num_gpus=8):
>        """
>        Determines if the current process is the master process.
>        """
>        if torch.distributed.is_available() and torch.distributed.is_initialized():
>            return dist.get_rank() % num_gpus == 0
>        else:
>            return True
>    if is_master_proc():
>        amct.save_quant_retrain_model(...)
>    ```
>1.  optimizer的构建需使用amct添加量化模块之后的model，否则量化模块中的可学习参数不会更新，例如：
>    ```
>    # Define optimizer.
>        optimizer = torch.optim.SGD(model.parameters(), args.learning_rate,
>                                    momentum=0.9,
>                                    weight_decay=1e-4)
>    # optimizer 需在添加量化模块后构建
>    ```

## 动态图版本FAQ<a name="ZH-CN_TOPIC_0000001773932848"></a>

-   **[AMCT Pytorch量化约束说明](#ZH-CN_TOPIC_0000001773773188)**  

-   **[如何适配拓展层](#ZH-CN_TOPIC_0000001820572869)**  

-   **[retrain场景，重复使用的层需多次定义](#ZH-CN_TOPIC_0000001820452845)**  

-   **[chunk算子替换成split算子](#ZH-CN_TOPIC_0000001773932852)**  

### AMCT Pytorch量化约束说明<a name="ZH-CN_TOPIC_0000001773773188"></a>

-   **数据类型约束**

    NN层数据支持INT8、INT16，权重支持INT8、INT4；

    非NN层数据支持INT8、INT16、FP16

-   **网络结构约束**

    AMCT针对不同结构的模型量化过程中，会结合模型和生成的量化配置文件对量化进行前置校验，以判断用户模型的当前量化状态是否满足后续量化流程。

    对于校验的详情，包括不限于以下若干场景：

    1.  **场景1：量化层数量校验**

        对于生成的量化配置文件，如果其中不包含任何需要量化的层，校验会抛出异常：” No quant enable layer in quant config file, please check the quant config file.”。例如，在config.json中，包含的层 quant\_enable均为false

        ```
        {
            "version":1,
            "batch_num":2,
            "activation_offset":true,
            "do_fusion":true,
            "skip_fusion_layers":[],
            "update_bn":false,
            "add_1":{
                "quant_enable":false,
                "activation_quant_params":[
                    {
                        "num_bits":8,
                        "max_percentile":0.999999,
                        "min_percentile":0.999999,
                        "search_range":[
                            0.7,
                            1.3
                        ],
                        "search_step":0.01
                    },
                    {
                        "num_bits":8,
                        "max_percentile":0.999999,
                        "min_percentile":0.999999,
                        "search_range":[
                            0.7,
                            1.3
                        ],
                        "search_step":0.01
                    }
                ]
            }
        }
        ```

    2.  **场景2：一出多算子节点输出量化一致性校验**

        对于一出多算子，AMCT要求其多路输出的量化参数必须一致，否则校验拦截，提示形如：”Outputs \{\}\(onnx name: \{\}\) and \{\}\(onnx name: \{\}\) of layer \{\}\(onnx name: \{\}\) should have consistent”。例如，模型onnx拓扑如下：

        ![](figures/zh-cn_image_0000001773773196.png)

        其中，OP1存在两路输出，分别对应OP2和OP3的其中一路输入。在这种情况下，OP2和OP3的对应路的输入量化参数需要保持一致。

        如下量化配置config.json文件内容，红框中的两个参数需相等。

        ![](figures/zh-cn_image_0000001820572877.png)

    3.  **场景3：无指令层前后量化参数一致性校验**

        针对无指令层（没有计算，只有shape相关操作的数据传输层）算子（'Concat', 'Split', 'Reshape', 'Flatten', 'Slice', 'Transpose', 'Tile', 'Squeeze'等），其输入的量化参数应与下一层节点的输入量化参数保持一致，否则校验报错：” Layer \{\} should have consistent \{\} with no command layer \{\}”。例如，如下图所示模型结构：

        ![](figures/zh-cn_image_0000001820452853.png)

        其中，OP为无指令层关联的下一层算子节点。

        两个层的输入量化参数需保持一致，无指令层处于尾层的场景除外（该场景跳过校验）

        ![](figures/zh-cn_image_0000001773932872.png)

    4.  **场景4：CUBE算子量化校验**

        如'Conv', 'Gemm', 'ConvTranspose', 'MaxPool', 'AveragePool', 'GlobalMaxPool', 'GlobalAveragePool' 的于CUBE单元上计算的算子必须量化，否则校验报错：” Layer \{\} must be quantized as it is an operation calculated on CUBE”。

        对于生成的config.json，其量化参数内容会被解析以确定待量化的层（quant\_layers），quant\_layers会统计config.json中存在参数且quant\_enable字段为True的层。如果模型中CUBE类型算子不在 quant\_layers 中，会触发校验异常。

### 如何适配拓展层<a name="ZH-CN_TOPIC_0000001820572869"></a>

当前小型化工具仅支持pytorch官方的算子的量化，也就是支持[支持量化的算子列表](#ZH-CN_TOPIC_0000001455006722)中罗列的算子，如果用户基于这些算子做了定制化适配，小型化工具就无法识别，如[图1](#fig156101015419)所示。

**图 1**  自定义Conv层<a name="fig156101015419"></a>  
![](figures/自定义Conv层.png "自定义Conv层")

这样的模型，小型化无法识别到模型中带有Conv层，需要将卷积和padding实现放到模型的forward方法中，如[图2](#fig8996117171)所示。

**图 2**  修改后的模型定义<a name="fig8996117171"></a>  
![](figures/修改后的模型定义.png "修改后的模型定义")

### retrain场景，重复使用的层需多次定义<a name="ZH-CN_TOPIC_0000001820452845"></a>

retrain场景，对于不带权重重复使用的层，需要根据使用次数在模型init方法中定义相应次数。原始模型如[图1](#fig627315983714)。

**图 1**  原始模型定义<a name="fig627315983714"></a>  
![](figures/原始模型定义.png "原始模型定义")

将加法和cat运算全部替换为amct\_pytorch拓展算子，且加法按使用次数定义，如[图2](#fig547329203813)所示。

**图 2**  替换加法和cat运算为amct\_pytorch的拓展算子<a name="fig547329203813"></a>  
![](figures/替换加法和cat运算为amct_pytorch的拓展算子.png "替换加法和cat运算为amct_pytorch的拓展算子")

如果网络中存在多轮循环调用相同层的场景，如[图3](#fig3167839163012)所示：

**图 3**  在循环中调用‘+’<a name="fig3167839163012"></a>  
![](figures/在循环中调用-+.png "在循环中调用-+")

需要在\_\_init\_\_方法中按照使用次数定义Eltwise module，由于出现的两轮循环，其命名可以带上每轮循环对应的编号，如[图4](#fig19841359153019)所示。

**图 4**  修改后的循环调用eltwise的module<a name="fig19841359153019"></a>  
![](figures/修改后的循环调用eltwise的module.png "修改后的循环调用eltwise的module")

### chunk算子替换成split算子<a name="ZH-CN_TOPIC_0000001773932852"></a>

当前1.10.2版本的pytorch，指定onnx opset version为13进行pytorch到onnx的算子转换时，torch.chunk算子会变成小算子组合，这使得量化配置及量化参数映射流程极其复杂。此时需要用户手动将chunk算子替换为split算子。torch.chunk算子的含义是将tensor拆分成n块，torch.split算子的含义是将tensor拆分成大小为n的多块。经过替换后的模型，先进行一轮数据forward，确保所有split算子的chunk属性被初始化，再进行模型修改和forward。

**图 1**  Shufflenet中原始InvertedResidual定义<a name="fig97951756133413"></a>  
![](figures/Shufflenet中原始InvertedResidual定义.png "Shufflenet中原始InvertedResidual定义")

**图 2**  chunk修改为split定义后的InvertedResidual定义<a name="fig2082061113612"></a>  
![](figures/chunk修改为split定义后的InvertedResidual定义.png "chunk修改为split定义后的InvertedResidual定义")

## 拓展单输入单输出module量化<a name="ZH-CN_TOPIC_0000001773773192"></a>

1.  对于单输入单输出且有module表示的算子，不在[支持量化的算子列表](#ZH-CN_TOPIC_0000001455006722)中，可以手动进行拓展，打开site-packages/hotwheels/amct\_pytorch/capacity/capacity\_config.csv，在NO\_WEIGHT\_QUANT\_TYPES增加要拓展的pytorch层类型，NO\_WEIGHT\_QUANT\_ONNX\_TYPES中增加该层转换到onnx对应的层类型。例如，客户想要增加torch.nn.XLayer的量化，可以将‘Xlayer’添加到NO\_WEIGHT\_QUANT\_TYPES列表末尾，并用逗号分隔，再将其在opset\_version为13下转为onnx对应的算子类型ONNX\_XLayer添加到NO\_WEIGHT\_QUANT\_ONNX\_TYPES列表末尾，并用逗号分隔。
2.  对于单输入单输出且无module表示的算子，可参考site-packages/hotwheels/amct\_pytorch/custom\_op/max/max.py的拓展方式，基于CustomModuleBase拓展对应算子，并将其按照第1条的描述加入到支持量化的算子列表中。

## 动态图附录<a name="ZH-CN_TOPIC_0000001820572873"></a>

-   **[训练后量化简易配置文件说明](#ZH-CN_TOPIC_0000001820452849)**  

-   **[量化感知训练简易配置文件说明](#ZH-CN_TOPIC_0000001773932856)**  

### 训练后量化简易配置文件说明<a name="ZH-CN_TOPIC_0000001820452849"></a>

calibration\_config\_pytorch.proto文件参数说明如[表1](#d0e6229)所示。

**表 1**  calibration\_config\_pytorch.proto参数说明

<a name="d0e6229"></a>
<table><thead align="left"><tr id="row4050mcpsimp"><th class="cellrowborder" valign="top" width="17.169999999999998%" id="mcps1.2.6.1.1"><p id="p4052mcpsimp"><a name="p4052mcpsimp"></a><a name="p4052mcpsimp"></a>消息</p>
</th>
<th class="cellrowborder" valign="top" width="7.07%" id="mcps1.2.6.1.2"><p id="p4054mcpsimp"><a name="p4054mcpsimp"></a><a name="p4054mcpsimp"></a>是否必填</p>
</th>
<th class="cellrowborder" valign="top" width="11.110000000000001%" id="mcps1.2.6.1.3"><p id="p4056mcpsimp"><a name="p4056mcpsimp"></a><a name="p4056mcpsimp"></a>类型</p>
</th>
<th class="cellrowborder" valign="top" width="13.13%" id="mcps1.2.6.1.4"><p id="p4058mcpsimp"><a name="p4058mcpsimp"></a><a name="p4058mcpsimp"></a>字段</p>
</th>
<th class="cellrowborder" valign="top" width="51.519999999999996%" id="mcps1.2.6.1.5"><p id="p4060mcpsimp"><a name="p4060mcpsimp"></a><a name="p4060mcpsimp"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row4062mcpsimp"><td class="cellrowborder" rowspan="13" valign="top" width="17.169999999999998%" headers="mcps1.2.6.1.1 "><p id="p4064mcpsimp"><a name="p4064mcpsimp"></a><a name="p4064mcpsimp"></a>AMCTConfig</p>
</td>
<td class="cellrowborder" valign="top" width="7.07%" headers="mcps1.2.6.1.2 "><p id="p4066mcpsimp"><a name="p4066mcpsimp"></a><a name="p4066mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.110000000000001%" headers="mcps1.2.6.1.3 "><p id="p4068mcpsimp"><a name="p4068mcpsimp"></a><a name="p4068mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="13.13%" headers="mcps1.2.6.1.4 "><p id="p4070mcpsimp"><a name="p4070mcpsimp"></a><a name="p4070mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.6.1.5 "><p id="p4072mcpsimp"><a name="p4072mcpsimp"></a><a name="p4072mcpsimp"></a>AMCT训练后量化的简易量化配置。</p>
</td>
</tr>
<tr id="row4073mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4075mcpsimp"><a name="p4075mcpsimp"></a><a name="p4075mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4077mcpsimp"><a name="p4077mcpsimp"></a><a name="p4077mcpsimp"></a>uint32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4079mcpsimp"><a name="p4079mcpsimp"></a><a name="p4079mcpsimp"></a>batch_num</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4081mcpsimp"><a name="p4081mcpsimp"></a><a name="p4081mcpsimp"></a>量化使用的batch数量。</p>
</td>
</tr>
<tr id="row4082mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4084mcpsimp"><a name="p4084mcpsimp"></a><a name="p4084mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4086mcpsimp"><a name="p4086mcpsimp"></a><a name="p4086mcpsimp"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4088mcpsimp"><a name="p4088mcpsimp"></a><a name="p4088mcpsimp"></a>activation_offset</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4090mcpsimp"><a name="p4090mcpsimp"></a><a name="p4090mcpsimp"></a>数据量化是否带offset。</p>
</td>
</tr>
<tr id="row4091mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4093mcpsimp"><a name="p4093mcpsimp"></a><a name="p4093mcpsimp"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4095mcpsimp"><a name="p4095mcpsimp"></a><a name="p4095mcpsimp"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4097mcpsimp"><a name="p4097mcpsimp"></a><a name="p4097mcpsimp"></a>skip_layers</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4099mcpsimp"><a name="p4099mcpsimp"></a><a name="p4099mcpsimp"></a>不需要量化层的层名。</p>
</td>
</tr>
<tr id="row4100mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4102mcpsimp"><a name="p4102mcpsimp"></a><a name="p4102mcpsimp"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4104mcpsimp"><a name="p4104mcpsimp"></a><a name="p4104mcpsimp"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4106mcpsimp"><a name="p4106mcpsimp"></a><a name="p4106mcpsimp"></a>skip_layer_types</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4108mcpsimp"><a name="p4108mcpsimp"></a><a name="p4108mcpsimp"></a>不需要量化的ONNX层类型。</p>
</td>
</tr>
<tr id="row4109mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4111mcpsimp"><a name="p4111mcpsimp"></a><a name="p4111mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4113mcpsimp"><a name="p4113mcpsimp"></a><a name="p4113mcpsimp"></a>CalibrationConfig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4115mcpsimp"><a name="p4115mcpsimp"></a><a name="p4115mcpsimp"></a>common_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4117mcpsimp"><a name="p4117mcpsimp"></a><a name="p4117mcpsimp"></a>通用的量化配置，若某层未被override_layer_types或者override_layer_configs重写，则使用该配置。</p>
</td>
</tr>
<tr id="row4118mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4120mcpsimp"><a name="p4120mcpsimp"></a><a name="p4120mcpsimp"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4122mcpsimp"><a name="p4122mcpsimp"></a><a name="p4122mcpsimp"></a>OverrideLayerType</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4124mcpsimp"><a name="p4124mcpsimp"></a><a name="p4124mcpsimp"></a>override_layer_types</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4126mcpsimp"><a name="p4126mcpsimp"></a><a name="p4126mcpsimp"></a>重写某一类型层的量化配置。</p>
</td>
</tr>
<tr id="row4127mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4129mcpsimp"><a name="p4129mcpsimp"></a><a name="p4129mcpsimp"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4131mcpsimp"><a name="p4131mcpsimp"></a><a name="p4131mcpsimp"></a>OverrideLayer</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4133mcpsimp"><a name="p4133mcpsimp"></a><a name="p4133mcpsimp"></a>override_layer_configs</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4135mcpsimp"><a name="p4135mcpsimp"></a><a name="p4135mcpsimp"></a>重写某一层的量化配置。</p>
</td>
</tr>
<tr id="row4136mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4138mcpsimp"><a name="p4138mcpsimp"></a><a name="p4138mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4140mcpsimp"><a name="p4140mcpsimp"></a><a name="p4140mcpsimp"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4142mcpsimp"><a name="p4142mcpsimp"></a><a name="p4142mcpsimp"></a>do_fusion</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4144mcpsimp"><a name="p4144mcpsimp"></a><a name="p4144mcpsimp"></a>是否开启BN融合功能，默认为true，表示开启该功能。</p>
</td>
</tr>
<tr id="row4145mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4147mcpsimp"><a name="p4147mcpsimp"></a><a name="p4147mcpsimp"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4149mcpsimp"><a name="p4149mcpsimp"></a><a name="p4149mcpsimp"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4151mcpsimp"><a name="p4151mcpsimp"></a><a name="p4151mcpsimp"></a>skip_fusion_layers</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4153mcpsimp"><a name="p4153mcpsimp"></a><a name="p4153mcpsimp"></a>跳过BN融合的层，配置之后这些层不会进行BN融合。</p>
</td>
</tr>
<tr id="row4154mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4156mcpsimp"><a name="p4156mcpsimp"></a><a name="p4156mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4158mcpsimp"><a name="p4158mcpsimp"></a><a name="p4158mcpsimp"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4160mcpsimp"><a name="p4160mcpsimp"></a><a name="p4160mcpsimp"></a>update_bn</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4162mcpsimp"><a name="p4162mcpsimp"></a><a name="p4162mcpsimp"></a>是否开启BN更新功能。</p>
</td>
</tr>
<tr id="row4163mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4165mcpsimp"><a name="p4165mcpsimp"></a><a name="p4165mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4167mcpsimp"><a name="p4167mcpsimp"></a><a name="p4167mcpsimp"></a>BnUpdateConfig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4169mcpsimp"><a name="p4169mcpsimp"></a><a name="p4169mcpsimp"></a>bn_update_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4171mcpsimp"><a name="p4171mcpsimp"></a><a name="p4171mcpsimp"></a>BN层进行更新的参数配置。</p>
</td>
</tr>
<tr id="row1089913914558"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p47241622135512"><a name="p47241622135512"></a><a name="p47241622135512"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p158992920555"><a name="p158992920555"></a><a name="p158992920555"></a>CalibrationOmConig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p389939105518"><a name="p389939105518"></a><a name="p389939105518"></a>om_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p88996910554"><a name="p88996910554"></a><a name="p88996910554"></a>debug场景，模型转换时会生成一个以.om.json为后缀的文件，其中会包含各层输入的量化位宽信息，可以用这个文件进行配置重新生成config.json进行校准，当前仅支持eltwise_add层的处理。</p>
</td>
</tr>
<tr id="row11490175172617"><td class="cellrowborder" rowspan="2" valign="top" width="17.169999999999998%" headers="mcps1.2.6.1.1 "><p id="p5870140202"><a name="p5870140202"></a><a name="p5870140202"></a>CalibrationOmConig</p>
</td>
<td class="cellrowborder" valign="top" width="7.07%" headers="mcps1.2.6.1.2 "><p id="p749055120261"><a name="p749055120261"></a><a name="p749055120261"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.110000000000001%" headers="mcps1.2.6.1.3 "><p id="p11490195110269"><a name="p11490195110269"></a><a name="p11490195110269"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="13.13%" headers="mcps1.2.6.1.4 "><p id="p849095192610"><a name="p849095192610"></a><a name="p849095192610"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.6.1.5 "><p id="p1349025192619"><a name="p1349025192619"></a><a name="p1349025192619"></a>om_json量化配置。</p>
</td>
</tr>
<tr id="row17869706020"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p887010708"><a name="p887010708"></a><a name="p887010708"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p38701601206"><a name="p38701601206"></a><a name="p38701601206"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p176465479253"><a name="p176465479253"></a><a name="p176465479253"></a>mapping_file</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p10870130309"><a name="p10870130309"></a><a name="p10870130309"></a>om_json所在路径。</p>
</td>
</tr>
<tr id="row0731219102712"><td class="cellrowborder" rowspan="3" valign="top" width="17.169999999999998%" headers="mcps1.2.6.1.1 "><p id="p4174mcpsimp"><a name="p4174mcpsimp"></a><a name="p4174mcpsimp"></a>OverrideLayerType</p>
</td>
<td class="cellrowborder" valign="top" width="7.07%" headers="mcps1.2.6.1.2 "><p id="p073111197270"><a name="p073111197270"></a><a name="p073111197270"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.110000000000001%" headers="mcps1.2.6.1.3 "><p id="p4731161982711"><a name="p4731161982711"></a><a name="p4731161982711"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="13.13%" headers="mcps1.2.6.1.4 "><p id="p873131915277"><a name="p873131915277"></a><a name="p873131915277"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.6.1.5 "><p id="p9731121917278"><a name="p9731121917278"></a><a name="p9731121917278"></a>override layer量化配置。</p>
</td>
</tr>
<tr id="row4172mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4176mcpsimp"><a name="p4176mcpsimp"></a><a name="p4176mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4178mcpsimp"><a name="p4178mcpsimp"></a><a name="p4178mcpsimp"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4180mcpsimp"><a name="p4180mcpsimp"></a><a name="p4180mcpsimp"></a>layer_type</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4182mcpsimp"><a name="p4182mcpsimp"></a><a name="p4182mcpsimp"></a>支持量化的ONNX层类型的名字。</p>
</td>
</tr>
<tr id="row4183mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4185mcpsimp"><a name="p4185mcpsimp"></a><a name="p4185mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4187mcpsimp"><a name="p4187mcpsimp"></a><a name="p4187mcpsimp"></a>CalibrationConfig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4189mcpsimp"><a name="p4189mcpsimp"></a><a name="p4189mcpsimp"></a>calibration_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4191mcpsimp"><a name="p4191mcpsimp"></a><a name="p4191mcpsimp"></a>重置的量化配置。</p>
</td>
</tr>
<tr id="row4192mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="17.169999999999998%" headers="mcps1.2.6.1.1 "><p id="p4194mcpsimp"><a name="p4194mcpsimp"></a><a name="p4194mcpsimp"></a>OverrideLayer</p>
</td>
<td class="cellrowborder" valign="top" width="7.07%" headers="mcps1.2.6.1.2 "><p id="p4196mcpsimp"><a name="p4196mcpsimp"></a><a name="p4196mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.110000000000001%" headers="mcps1.2.6.1.3 "><p id="p4198mcpsimp"><a name="p4198mcpsimp"></a><a name="p4198mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="13.13%" headers="mcps1.2.6.1.4 "><p id="p4200mcpsimp"><a name="p4200mcpsimp"></a><a name="p4200mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.6.1.5 "><p id="p4202mcpsimp"><a name="p4202mcpsimp"></a><a name="p4202mcpsimp"></a>重置某层量化配置。</p>
</td>
</tr>
<tr id="row4203mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4205mcpsimp"><a name="p4205mcpsimp"></a><a name="p4205mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4207mcpsimp"><a name="p4207mcpsimp"></a><a name="p4207mcpsimp"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4209mcpsimp"><a name="p4209mcpsimp"></a><a name="p4209mcpsimp"></a>layer_name</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4211mcpsimp"><a name="p4211mcpsimp"></a><a name="p4211mcpsimp"></a>被重置层的层名。</p>
</td>
</tr>
<tr id="row4212mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4214mcpsimp"><a name="p4214mcpsimp"></a><a name="p4214mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4216mcpsimp"><a name="p4216mcpsimp"></a><a name="p4216mcpsimp"></a>CalibrationConfig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4218mcpsimp"><a name="p4218mcpsimp"></a><a name="p4218mcpsimp"></a>calibration_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4220mcpsimp"><a name="p4220mcpsimp"></a><a name="p4220mcpsimp"></a>重置的量化配置。</p>
</td>
</tr>
<tr id="row4221mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="17.169999999999998%" headers="mcps1.2.6.1.1 "><p id="p4223mcpsimp"><a name="p4223mcpsimp"></a><a name="p4223mcpsimp"></a>BnUpdateConfig</p>
</td>
<td class="cellrowborder" valign="top" width="7.07%" headers="mcps1.2.6.1.2 "><p id="p4225mcpsimp"><a name="p4225mcpsimp"></a><a name="p4225mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.110000000000001%" headers="mcps1.2.6.1.3 "><p id="p4227mcpsimp"><a name="p4227mcpsimp"></a><a name="p4227mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="13.13%" headers="mcps1.2.6.1.4 "><p id="p4229mcpsimp"><a name="p4229mcpsimp"></a><a name="p4229mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.6.1.5 "><p id="p4231mcpsimp"><a name="p4231mcpsimp"></a><a name="p4231mcpsimp"></a>控制BN更新的参数。</p>
</td>
</tr>
<tr id="row4232mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4234mcpsimp"><a name="p4234mcpsimp"></a><a name="p4234mcpsimp"></a>optinal</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4236mcpsimp"><a name="p4236mcpsimp"></a><a name="p4236mcpsimp"></a>uint32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4238mcpsimp"><a name="p4238mcpsimp"></a><a name="p4238mcpsimp"></a>bn_update_iterations</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4240mcpsimp"><a name="p4240mcpsimp"></a><a name="p4240mcpsimp"></a>控制BN更新的迭代次数。</p>
</td>
</tr>
<tr id="row4241mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4243mcpsimp"><a name="p4243mcpsimp"></a><a name="p4243mcpsimp"></a>optinal</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4245mcpsimp"><a name="p4245mcpsimp"></a><a name="p4245mcpsimp"></a>double</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4247mcpsimp"><a name="p4247mcpsimp"></a><a name="p4247mcpsimp"></a>bn_momentum</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4249mcpsimp"><a name="p4249mcpsimp"></a><a name="p4249mcpsimp"></a>控制BN更新的滑动学习率。</p>
</td>
</tr>
<tr id="row4250mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" width="17.169999999999998%" headers="mcps1.2.6.1.1 "><p id="p4252mcpsimp"><a name="p4252mcpsimp"></a><a name="p4252mcpsimp"></a>CalibrationConfig</p>
</td>
<td class="cellrowborder" valign="top" width="7.07%" headers="mcps1.2.6.1.2 "><p id="p4254mcpsimp"><a name="p4254mcpsimp"></a><a name="p4254mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.110000000000001%" headers="mcps1.2.6.1.3 "><p id="p4256mcpsimp"><a name="p4256mcpsimp"></a><a name="p4256mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="13.13%" headers="mcps1.2.6.1.4 "><p id="p4258mcpsimp"><a name="p4258mcpsimp"></a><a name="p4258mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.6.1.5 "><p id="p4260mcpsimp"><a name="p4260mcpsimp"></a><a name="p4260mcpsimp"></a>Calibration量化的配置。</p>
</td>
</tr>
<tr id="row4261mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4263mcpsimp"><a name="p4263mcpsimp"></a><a name="p4263mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4265mcpsimp"><a name="p4265mcpsimp"></a><a name="p4265mcpsimp"></a>ARQuantize</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4267mcpsimp"><a name="p4267mcpsimp"></a><a name="p4267mcpsimp"></a>arq_quantize</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4269mcpsimp"><a name="p4269mcpsimp"></a><a name="p4269mcpsimp"></a>权重量化算法配置。</p>
<p id="p4270mcpsimp"><a name="p4270mcpsimp"></a><a name="p4270mcpsimp"></a>arq_quantize：ARQ量化算法配置。</p>
</td>
</tr>
<tr id="row4271mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4273mcpsimp"><a name="p4273mcpsimp"></a><a name="p4273mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4275mcpsimp"><a name="p4275mcpsimp"></a><a name="p4275mcpsimp"></a>SNQuantize</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4277mcpsimp"><a name="p4277mcpsimp"></a><a name="p4277mcpsimp"></a>snq_quantize</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4279mcpsimp"><a name="p4279mcpsimp"></a><a name="p4279mcpsimp"></a>权重量化算法配置。</p>
<p id="p4280mcpsimp"><a name="p4280mcpsimp"></a><a name="p4280mcpsimp"></a>snq_quantize：SNQ量化算法配置。</p>
</td>
</tr>
<tr id="row4281mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4283mcpsimp"><a name="p4283mcpsimp"></a><a name="p4283mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4285mcpsimp"><a name="p4285mcpsimp"></a><a name="p4285mcpsimp"></a>FMRQuantize</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4287mcpsimp"><a name="p4287mcpsimp"></a><a name="p4287mcpsimp"></a>ifmr_quantize</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4289mcpsimp"><a name="p4289mcpsimp"></a><a name="p4289mcpsimp"></a>数据量化算法配置。</p>
<p id="p4290mcpsimp"><a name="p4290mcpsimp"></a><a name="p4290mcpsimp"></a>ifmr_quantize：IFMR量化算法配置。</p>
</td>
</tr>
<tr id="row4291mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="17.169999999999998%" headers="mcps1.2.6.1.1 "><p id="p4293mcpsimp"><a name="p4293mcpsimp"></a><a name="p4293mcpsimp"></a>ARQuantize</p>
</td>
<td class="cellrowborder" valign="top" width="7.07%" headers="mcps1.2.6.1.2 "><p id="p4295mcpsimp"><a name="p4295mcpsimp"></a><a name="p4295mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.110000000000001%" headers="mcps1.2.6.1.3 "><p id="p4297mcpsimp"><a name="p4297mcpsimp"></a><a name="p4297mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="13.13%" headers="mcps1.2.6.1.4 "><p id="p4299mcpsimp"><a name="p4299mcpsimp"></a><a name="p4299mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.6.1.5 "><p id="p4301mcpsimp"><a name="p4301mcpsimp"></a><a name="p4301mcpsimp"></a>ARQ量化算法配置。</p>
</td>
</tr>
<tr id="row4302mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4304mcpsimp"><a name="p4304mcpsimp"></a><a name="p4304mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4306mcpsimp"><a name="p4306mcpsimp"></a><a name="p4306mcpsimp"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4308mcpsimp"><a name="p4308mcpsimp"></a><a name="p4308mcpsimp"></a>channel_wise</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4310mcpsimp"><a name="p4310mcpsimp"></a><a name="p4310mcpsimp"></a>是否对每个channel采用不同的量化因子。</p>
</td>
</tr>
<tr id="row4311mcpsimp"><td class="cellrowborder" rowspan="6" valign="top" width="17.169999999999998%" headers="mcps1.2.6.1.1 "><p id="p4313mcpsimp"><a name="p4313mcpsimp"></a><a name="p4313mcpsimp"></a>SNQuantize</p>
</td>
<td class="cellrowborder" valign="top" width="7.07%" headers="mcps1.2.6.1.2 "><p id="p4315mcpsimp"><a name="p4315mcpsimp"></a><a name="p4315mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.110000000000001%" headers="mcps1.2.6.1.3 "><p id="p4317mcpsimp"><a name="p4317mcpsimp"></a><a name="p4317mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="13.13%" headers="mcps1.2.6.1.4 "><p id="p4319mcpsimp"><a name="p4319mcpsimp"></a><a name="p4319mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.6.1.5 "><p id="p4321mcpsimp"><a name="p4321mcpsimp"></a><a name="p4321mcpsimp"></a>SNQ量化算法配置。</p>
</td>
</tr>
<tr id="row4322mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4324mcpsimp"><a name="p4324mcpsimp"></a><a name="p4324mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4326mcpsimp"><a name="p4326mcpsimp"></a><a name="p4326mcpsimp"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4328mcpsimp"><a name="p4328mcpsimp"></a><a name="p4328mcpsimp"></a>channel_wise</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4330mcpsimp"><a name="p4330mcpsimp"></a><a name="p4330mcpsimp"></a>是否对每个channel采用不同的量化因子。</p>
</td>
</tr>
<tr id="row4331mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4333mcpsimp"><a name="p4333mcpsimp"></a><a name="p4333mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4335mcpsimp"><a name="p4335mcpsimp"></a><a name="p4335mcpsimp"></a>uint32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4337mcpsimp"><a name="p4337mcpsimp"></a><a name="p4337mcpsimp"></a>max_iteration</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4339mcpsimp"><a name="p4339mcpsimp"></a><a name="p4339mcpsimp"></a>最大迭代次数。</p>
</td>
</tr>
<tr id="row4340mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4342mcpsimp"><a name="p4342mcpsimp"></a><a name="p4342mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4344mcpsimp"><a name="p4344mcpsimp"></a><a name="p4344mcpsimp"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4346mcpsimp"><a name="p4346mcpsimp"></a><a name="p4346mcpsimp"></a>min_distance</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4348mcpsimp"><a name="p4348mcpsimp"></a><a name="p4348mcpsimp"></a>迭代更新聚类中心的最小距离。</p>
</td>
</tr>
<tr id="row4349mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4351mcpsimp"><a name="p4351mcpsimp"></a><a name="p4351mcpsimp"></a>optinal</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4353mcpsimp"><a name="p4353mcpsimp"></a><a name="p4353mcpsimp"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4355mcpsimp"><a name="p4355mcpsimp"></a><a name="p4355mcpsimp"></a>init_algo</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4357mcpsimp"><a name="p4357mcpsimp"></a><a name="p4357mcpsimp"></a>聚类中心初始化方式。</p>
</td>
</tr>
<tr id="row4358mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4360mcpsimp"><a name="p4360mcpsimp"></a><a name="p4360mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4362mcpsimp"><a name="p4362mcpsimp"></a><a name="p4362mcpsimp"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4364mcpsimp"><a name="p4364mcpsimp"></a><a name="p4364mcpsimp"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4366mcpsimp"><a name="p4366mcpsimp"></a><a name="p4366mcpsimp"></a>量化位宽。</p>
</td>
</tr>
<tr id="row4367mcpsimp"><td class="cellrowborder" rowspan="6" valign="top" width="17.169999999999998%" headers="mcps1.2.6.1.1 "><p id="p4369mcpsimp"><a name="p4369mcpsimp"></a><a name="p4369mcpsimp"></a>FMRQuantize</p>
</td>
<td class="cellrowborder" valign="top" width="7.07%" headers="mcps1.2.6.1.2 "><p id="p4371mcpsimp"><a name="p4371mcpsimp"></a><a name="p4371mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.110000000000001%" headers="mcps1.2.6.1.3 "><p id="p4373mcpsimp"><a name="p4373mcpsimp"></a><a name="p4373mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="13.13%" headers="mcps1.2.6.1.4 "><p id="p4375mcpsimp"><a name="p4375mcpsimp"></a><a name="p4375mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.6.1.5 "><p id="p4377mcpsimp"><a name="p4377mcpsimp"></a><a name="p4377mcpsimp"></a>FMR量化算法配置。</p>
</td>
</tr>
<tr id="row4378mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4380mcpsimp"><a name="p4380mcpsimp"></a><a name="p4380mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4382mcpsimp"><a name="p4382mcpsimp"></a><a name="p4382mcpsimp"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4384mcpsimp"><a name="p4384mcpsimp"></a><a name="p4384mcpsimp"></a>search_range_start</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4386mcpsimp"><a name="p4386mcpsimp"></a><a name="p4386mcpsimp"></a>量化因子搜索范围左边界。</p>
</td>
</tr>
<tr id="row4387mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4389mcpsimp"><a name="p4389mcpsimp"></a><a name="p4389mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4391mcpsimp"><a name="p4391mcpsimp"></a><a name="p4391mcpsimp"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4393mcpsimp"><a name="p4393mcpsimp"></a><a name="p4393mcpsimp"></a>search_range_end</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4395mcpsimp"><a name="p4395mcpsimp"></a><a name="p4395mcpsimp"></a>量化因子搜索范围右边界。</p>
</td>
</tr>
<tr id="row4396mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4398mcpsimp"><a name="p4398mcpsimp"></a><a name="p4398mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4400mcpsimp"><a name="p4400mcpsimp"></a><a name="p4400mcpsimp"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4402mcpsimp"><a name="p4402mcpsimp"></a><a name="p4402mcpsimp"></a>search_step</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4404mcpsimp"><a name="p4404mcpsimp"></a><a name="p4404mcpsimp"></a>量化因子搜索步长。</p>
</td>
</tr>
<tr id="row4405mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4407mcpsimp"><a name="p4407mcpsimp"></a><a name="p4407mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4409mcpsimp"><a name="p4409mcpsimp"></a><a name="p4409mcpsimp"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4411mcpsimp"><a name="p4411mcpsimp"></a><a name="p4411mcpsimp"></a>max_percentile</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4413mcpsimp"><a name="p4413mcpsimp"></a><a name="p4413mcpsimp"></a>最大值搜索位置。</p>
</td>
</tr>
<tr id="row4414mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4416mcpsimp"><a name="p4416mcpsimp"></a><a name="p4416mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4418mcpsimp"><a name="p4418mcpsimp"></a><a name="p4418mcpsimp"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4420mcpsimp"><a name="p4420mcpsimp"></a><a name="p4420mcpsimp"></a>min_percentile</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4422mcpsimp"><a name="p4422mcpsimp"></a><a name="p4422mcpsimp"></a>最小值搜索位置。</p>
</td>
</tr>
</tbody>
</table>

基于该文件构造的**均匀量化简易配置文件**_quant_.cfg样例如下所示：

```
# global quantize parameter 
batch_num : 2 
activation_offset : true 
do_fusion: true 
skip_fusion_layers : "layer1.1.conv2" 
update_bn: true
bn_update_config: {
    bn_momentum : 0.1
    bn_update_iterations : 30
}
om_config : {
    mapping_file : "./retrain_conf/inst.om.json"
}
common_config : { 
     snq_quantize : { 
        channel_wise : true
        max_iteration : 1000
        min_distance : 1e-10
        init_algo: 'uniform'
        num_bits: 4
    }
    ifmr_quantize : { 
        search_range_start : 0.7 
        search_range_end : 1.3 
        search_step : 0.01 
        max_percentile : 0.999999 
        min_percentile : 0.999999 
        num_bits: 12
    } 
} 
  
override_layer_types : { 
    layer_type : "Gemm" 
    calibration_config : { 
        arq_quantize : { 
            channel_wise : false 
        } 
        ifmr_quantize : { 
            search_range_start : 0.8 
            search_range_end : 1.2 
            search_step : 0.02 
            max_percentile : 0.999999 
            min_percentile : 0.999999 
            num_bits: 12
        } 
    } 
} 
  
override_layer_configs : { 
    layer_name :"layer1.2.conv2" 
    calibration_config : { 
        arq_quantize : { 
            channel_wise : true 
            num_bits: 8
        } 
        ifmr_quantize : { 
            search_range_start : 0.8 
            search_range_end : 1.2 
            search_step : 0.02 
            max_percentile : 0.999999 
            min_percentile : 0.999999 
```

```
            num_bits: 12
         } 
     } 
 }
```

### 量化感知训练简易配置文件说明<a name="ZH-CN_TOPIC_0000001773932856"></a>

retrain\_config\_pytorch.proto文件参数说明如[表1](#d0e6800)所示。

**表 1**  retrain\_config\_pytorch.proto参数说明

<a name="d0e6800"></a>
<table><thead align="left"><tr id="row4458mcpsimp"><th class="cellrowborder" valign="top" width="23.47%" id="mcps1.2.6.1.1"><p id="p4460mcpsimp"><a name="p4460mcpsimp"></a><a name="p4460mcpsimp"></a>消息</p>
</th>
<th class="cellrowborder" valign="top" width="11.219999999999999%" id="mcps1.2.6.1.2"><p id="p4462mcpsimp"><a name="p4462mcpsimp"></a><a name="p4462mcpsimp"></a>是否必填</p>
</th>
<th class="cellrowborder" valign="top" width="18.37%" id="mcps1.2.6.1.3"><p id="p4464mcpsimp"><a name="p4464mcpsimp"></a><a name="p4464mcpsimp"></a>类型</p>
</th>
<th class="cellrowborder" valign="top" width="17.32%" id="mcps1.2.6.1.4"><p id="p4466mcpsimp"><a name="p4466mcpsimp"></a><a name="p4466mcpsimp"></a>字段</p>
</th>
<th class="cellrowborder" valign="top" width="29.62%" id="mcps1.2.6.1.5"><p id="p4468mcpsimp"><a name="p4468mcpsimp"></a><a name="p4468mcpsimp"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row4470mcpsimp"><td class="cellrowborder" rowspan="9" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p4472mcpsimp"><a name="p4472mcpsimp"></a><a name="p4472mcpsimp"></a>AMCTRetrainConfig</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p4474mcpsimp"><a name="p4474mcpsimp"></a><a name="p4474mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p4476mcpsimp"><a name="p4476mcpsimp"></a><a name="p4476mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p4478mcpsimp"><a name="p4478mcpsimp"></a><a name="p4478mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p4480mcpsimp"><a name="p4480mcpsimp"></a><a name="p4480mcpsimp"></a>AMCT量化感知训练的简易配置。</p>
</td>
</tr>
<tr id="row4481mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4483mcpsimp"><a name="p4483mcpsimp"></a><a name="p4483mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4485mcpsimp"><a name="p4485mcpsimp"></a><a name="p4485mcpsimp"></a>uint32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4487mcpsimp"><a name="p4487mcpsimp"></a><a name="p4487mcpsimp"></a>batch_num</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4489mcpsimp"><a name="p4489mcpsimp"></a><a name="p4489mcpsimp"></a>量化使用的batch数量。</p>
</td>
</tr>
<tr id="row4490mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4492mcpsimp"><a name="p4492mcpsimp"></a><a name="p4492mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4494mcpsimp"><a name="p4494mcpsimp"></a><a name="p4494mcpsimp"></a>RetrainDataQuantConfig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4496mcpsimp"><a name="p4496mcpsimp"></a><a name="p4496mcpsimp"></a>retrain_data_quant_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4498mcpsimp"><a name="p4498mcpsimp"></a><a name="p4498mcpsimp"></a>retrain data quant的参数。</p>
</td>
</tr>
<tr id="row4499mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4501mcpsimp"><a name="p4501mcpsimp"></a><a name="p4501mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4503mcpsimp"><a name="p4503mcpsimp"></a><a name="p4503mcpsimp"></a>RetrainWeightQuantConfig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4505mcpsimp"><a name="p4505mcpsimp"></a><a name="p4505mcpsimp"></a>retrain_weight_quant_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4507mcpsimp"><a name="p4507mcpsimp"></a><a name="p4507mcpsimp"></a>retrain weights quant的参数。</p>
</td>
</tr>
<tr id="row4508mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4510mcpsimp"><a name="p4510mcpsimp"></a><a name="p4510mcpsimp"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4512mcpsimp"><a name="p4512mcpsimp"></a><a name="p4512mcpsimp"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4514mcpsimp"><a name="p4514mcpsimp"></a><a name="p4514mcpsimp"></a>skip_layers</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4516mcpsimp"><a name="p4516mcpsimp"></a><a name="p4516mcpsimp"></a>不需要量化层的层名。</p>
</td>
</tr>
<tr id="row4517mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4519mcpsimp"><a name="p4519mcpsimp"></a><a name="p4519mcpsimp"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4521mcpsimp"><a name="p4521mcpsimp"></a><a name="p4521mcpsimp"></a>RetrainOverrideLayer</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4523mcpsimp"><a name="p4523mcpsimp"></a><a name="p4523mcpsimp"></a>override_layer_configs</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4525mcpsimp"><a name="p4525mcpsimp"></a><a name="p4525mcpsimp"></a>按层名重写哪些层。</p>
</td>
</tr>
<tr id="row4526mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4528mcpsimp"><a name="p4528mcpsimp"></a><a name="p4528mcpsimp"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4530mcpsimp"><a name="p4530mcpsimp"></a><a name="p4530mcpsimp"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4532mcpsimp"><a name="p4532mcpsimp"></a><a name="p4532mcpsimp"></a>skip_layer_types</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4534mcpsimp"><a name="p4534mcpsimp"></a><a name="p4534mcpsimp"></a>不需要量化的层类型。</p>
</td>
</tr>
<tr id="row4535mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4537mcpsimp"><a name="p4537mcpsimp"></a><a name="p4537mcpsimp"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4539mcpsimp"><a name="p4539mcpsimp"></a><a name="p4539mcpsimp"></a>RetrainOverrideLayerType</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4541mcpsimp"><a name="p4541mcpsimp"></a><a name="p4541mcpsimp"></a>override_layer_types</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4543mcpsimp"><a name="p4543mcpsimp"></a><a name="p4543mcpsimp"></a>按层类型重写哪些层。</p>
</td>
</tr>
<tr id="row16586150202416"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p3586145052413"><a name="p3586145052413"></a><a name="p3586145052413"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p05866509248"><a name="p05866509248"></a><a name="p05866509248"></a>RetrainOmConig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p358665072411"><a name="p358665072411"></a><a name="p358665072411"></a>om_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p88996910554"><a name="p88996910554"></a><a name="p88996910554"></a>debug场景，模型转换时会生成一个以.om.json为后缀的文件，其中会包含各层输入的量化位宽信息，可以用这个文件进行配置重新生成config.json进行校准，当前仅支持eltwise_add层的处理。</p>
</td>
</tr>
<tr id="row264584752514"><td class="cellrowborder" rowspan="2" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p20645847162515"><a name="p20645847162515"></a><a name="p20645847162515"></a>RetrainOmConig</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p116551813267"><a name="p116551813267"></a><a name="p116551813267"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p6339143115265"><a name="p6339143115265"></a><a name="p6339143115265"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p81933335260"><a name="p81933335260"></a><a name="p81933335260"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p1349025192619"><a name="p1349025192619"></a><a name="p1349025192619"></a>om_json量化配置</p>
</td>
</tr>
<tr id="row171696116265"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p6246519192614"><a name="p6246519192614"></a><a name="p6246519192614"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p198721131172612"><a name="p198721131172612"></a><a name="p198721131172612"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p1869283322614"><a name="p1869283322614"></a><a name="p1869283322614"></a>mapping_file</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p192721614112812"><a name="p192721614112812"></a><a name="p192721614112812"></a>om_json量化配置文件所在路径</p>
</td>
</tr>
<tr id="row4544mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p4546mcpsimp"><a name="p4546mcpsimp"></a><a name="p4546mcpsimp"></a>RetrainDataQuantConfig</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p4548mcpsimp"><a name="p4548mcpsimp"></a><a name="p4548mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p4550mcpsimp"><a name="p4550mcpsimp"></a><a name="p4550mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p4552mcpsimp"><a name="p4552mcpsimp"></a><a name="p4552mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p4554mcpsimp"><a name="p4554mcpsimp"></a><a name="p4554mcpsimp"></a>retrain data参数配置。</p>
</td>
</tr>
<tr id="row4555mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4557mcpsimp"><a name="p4557mcpsimp"></a><a name="p4557mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4559mcpsimp"><a name="p4559mcpsimp"></a><a name="p4559mcpsimp"></a>ULQuantize</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4561mcpsimp"><a name="p4561mcpsimp"></a><a name="p4561mcpsimp"></a>ulq_retrain</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4563mcpsimp"><a name="p4563mcpsimp"></a><a name="p4563mcpsimp"></a>数据重训ulq的算法。</p>
</td>
</tr>
<tr id="row4564mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4566mcpsimp"><a name="p4566mcpsimp"></a><a name="p4566mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4568mcpsimp"><a name="p4568mcpsimp"></a><a name="p4568mcpsimp"></a>LUQuantize</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4570mcpsimp"><a name="p4570mcpsimp"></a><a name="p4570mcpsimp"></a>luq_retrain</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4572mcpsimp"><a name="p4572mcpsimp"></a><a name="p4572mcpsimp"></a>数据重训luq算法，目前默认支持luq算法。</p>
</td>
</tr>
<tr id="row1154452317554"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p1854532335513"><a name="p1854532335513"></a><a name="p1854532335513"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p15451623205512"><a name="p15451623205512"></a><a name="p15451623205512"></a>FixedQuantize</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p11545102315515"><a name="p11545102315515"></a><a name="p11545102315515"></a>fixed_quant_param_retrain</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p2545202385514"><a name="p2545202385514"></a><a name="p2545202385514"></a>固定数据量化配置</p>
</td>
</tr>
<tr id="row4573mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p4575mcpsimp"><a name="p4575mcpsimp"></a><a name="p4575mcpsimp"></a>ULQuantize</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p4577mcpsimp"><a name="p4577mcpsimp"></a><a name="p4577mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p4579mcpsimp"><a name="p4579mcpsimp"></a><a name="p4579mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p4581mcpsimp"><a name="p4581mcpsimp"></a><a name="p4581mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p4583mcpsimp"><a name="p4583mcpsimp"></a><a name="p4583mcpsimp"></a>ULQ算法参数。</p>
</td>
</tr>
<tr id="row4584mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4586mcpsimp"><a name="p4586mcpsimp"></a><a name="p4586mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4588mcpsimp"><a name="p4588mcpsimp"></a><a name="p4588mcpsimp"></a>ClipMaxMin</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4590mcpsimp"><a name="p4590mcpsimp"></a><a name="p4590mcpsimp"></a>clip_max_min</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4592mcpsimp"><a name="p4592mcpsimp"></a><a name="p4592mcpsimp"></a>初始化的上下限值，如果不配置，默认用ifmr进行初始化。</p>
</td>
</tr>
<tr id="row4593mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4595mcpsimp"><a name="p4595mcpsimp"></a><a name="p4595mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4597mcpsimp"><a name="p4597mcpsimp"></a><a name="p4597mcpsimp"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4599mcpsimp"><a name="p4599mcpsimp"></a><a name="p4599mcpsimp"></a>fixed_min</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4601mcpsimp"><a name="p4601mcpsimp"></a><a name="p4601mcpsimp"></a>是否下限不学习且固定为0。默认Relu后为true，其他为false。</p>
</td>
</tr>
<tr id="row4602mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4604mcpsimp"><a name="p4604mcpsimp"></a><a name="p4604mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4606mcpsimp"><a name="p4606mcpsimp"></a><a name="p4606mcpsimp"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4608mcpsimp"><a name="p4608mcpsimp"></a><a name="p4608mcpsimp"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4610mcpsimp"><a name="p4610mcpsimp"></a><a name="p4610mcpsimp"></a>量化位宽</p>
</td>
</tr>
<tr id="row4611mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p4613mcpsimp"><a name="p4613mcpsimp"></a><a name="p4613mcpsimp"></a>LUQuantize</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p4615mcpsimp"><a name="p4615mcpsimp"></a><a name="p4615mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p4617mcpsimp"><a name="p4617mcpsimp"></a><a name="p4617mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p4619mcpsimp"><a name="p4619mcpsimp"></a><a name="p4619mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p4621mcpsimp"><a name="p4621mcpsimp"></a><a name="p4621mcpsimp"></a>LUQ算法参数。</p>
</td>
</tr>
<tr id="row4622mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4624mcpsimp"><a name="p4624mcpsimp"></a><a name="p4624mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4626mcpsimp"><a name="p4626mcpsimp"></a><a name="p4626mcpsimp"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4628mcpsimp"><a name="p4628mcpsimp"></a><a name="p4628mcpsimp"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4630mcpsimp"><a name="p4630mcpsimp"></a><a name="p4630mcpsimp"></a>量化位宽</p>
</td>
</tr>
<tr id="row4631mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p4633mcpsimp"><a name="p4633mcpsimp"></a><a name="p4633mcpsimp"></a>ClipMaxMin</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p4635mcpsimp"><a name="p4635mcpsimp"></a><a name="p4635mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p4637mcpsimp"><a name="p4637mcpsimp"></a><a name="p4637mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p4639mcpsimp"><a name="p4639mcpsimp"></a><a name="p4639mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p4641mcpsimp"><a name="p4641mcpsimp"></a><a name="p4641mcpsimp"></a>初始上下限。</p>
</td>
</tr>
<tr id="row4642mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4644mcpsimp"><a name="p4644mcpsimp"></a><a name="p4644mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4646mcpsimp"><a name="p4646mcpsimp"></a><a name="p4646mcpsimp"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4648mcpsimp"><a name="p4648mcpsimp"></a><a name="p4648mcpsimp"></a>clip_max</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4650mcpsimp"><a name="p4650mcpsimp"></a><a name="p4650mcpsimp"></a>初始上限值。</p>
</td>
</tr>
<tr id="row4651mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4653mcpsimp"><a name="p4653mcpsimp"></a><a name="p4653mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4655mcpsimp"><a name="p4655mcpsimp"></a><a name="p4655mcpsimp"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4657mcpsimp"><a name="p4657mcpsimp"></a><a name="p4657mcpsimp"></a>clip_min</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4659mcpsimp"><a name="p4659mcpsimp"></a><a name="p4659mcpsimp"></a>初始下限值。</p>
</td>
</tr>
<tr id="row4660mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p4662mcpsimp"><a name="p4662mcpsimp"></a><a name="p4662mcpsimp"></a>RetrainWeightQuantConfig</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p4664mcpsimp"><a name="p4664mcpsimp"></a><a name="p4664mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p4666mcpsimp"><a name="p4666mcpsimp"></a><a name="p4666mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p4668mcpsimp"><a name="p4668mcpsimp"></a><a name="p4668mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p4670mcpsimp"><a name="p4670mcpsimp"></a><a name="p4670mcpsimp"></a>retrain weights参数配置。</p>
</td>
</tr>
<tr id="row4671mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4673mcpsimp"><a name="p4673mcpsimp"></a><a name="p4673mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4675mcpsimp"><a name="p4675mcpsimp"></a><a name="p4675mcpsimp"></a>ARQRetrain</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4677mcpsimp"><a name="p4677mcpsimp"></a><a name="p4677mcpsimp"></a>arq_retrain</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4679mcpsimp"><a name="p4679mcpsimp"></a><a name="p4679mcpsimp"></a>weights线性量化arq</p>
</td>
</tr>
<tr id="row4680mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4682mcpsimp"><a name="p4682mcpsimp"></a><a name="p4682mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4684mcpsimp"><a name="p4684mcpsimp"></a><a name="p4684mcpsimp"></a>LNQRetrain</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4686mcpsimp"><a name="p4686mcpsimp"></a><a name="p4686mcpsimp"></a>lnq_retrain</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4688mcpsimp"><a name="p4688mcpsimp"></a><a name="p4688mcpsimp"></a>weights非线性量化lnq</p>
</td>
</tr>
<tr id="row4689mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p4691mcpsimp"><a name="p4691mcpsimp"></a><a name="p4691mcpsimp"></a>ARQRetrain</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p4693mcpsimp"><a name="p4693mcpsimp"></a><a name="p4693mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p4695mcpsimp"><a name="p4695mcpsimp"></a><a name="p4695mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p4697mcpsimp"><a name="p4697mcpsimp"></a><a name="p4697mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p4699mcpsimp"><a name="p4699mcpsimp"></a><a name="p4699mcpsimp"></a>ARQ算法参数。</p>
</td>
</tr>
<tr id="row4700mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4702mcpsimp"><a name="p4702mcpsimp"></a><a name="p4702mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4704mcpsimp"><a name="p4704mcpsimp"></a><a name="p4704mcpsimp"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4706mcpsimp"><a name="p4706mcpsimp"></a><a name="p4706mcpsimp"></a>channel_wise</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4708mcpsimp"><a name="p4708mcpsimp"></a><a name="p4708mcpsimp"></a>是否做channel wise的arq。</p>
</td>
</tr>
<tr id="row4709mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4711mcpsimp"><a name="p4711mcpsimp"></a><a name="p4711mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4713mcpsimp"><a name="p4713mcpsimp"></a><a name="p4713mcpsimp"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4715mcpsimp"><a name="p4715mcpsimp"></a><a name="p4715mcpsimp"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4717mcpsimp"><a name="p4717mcpsimp"></a><a name="p4717mcpsimp"></a>权重量化位宽</p>
</td>
</tr>
<tr id="row4718mcpsimp"><td class="cellrowborder" rowspan="7" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p4720mcpsimp"><a name="p4720mcpsimp"></a><a name="p4720mcpsimp"></a>LNQRetrain</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p4722mcpsimp"><a name="p4722mcpsimp"></a><a name="p4722mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p4724mcpsimp"><a name="p4724mcpsimp"></a><a name="p4724mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p4726mcpsimp"><a name="p4726mcpsimp"></a><a name="p4726mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p4728mcpsimp"><a name="p4728mcpsimp"></a><a name="p4728mcpsimp"></a>LNQ算法参数。</p>
</td>
</tr>
<tr id="row4729mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4732mcpsimp"><a name="p4732mcpsimp"></a><a name="p4732mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4734mcpsimp"><a name="p4734mcpsimp"></a><a name="p4734mcpsimp"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4736mcpsimp"><a name="p4736mcpsimp"></a><a name="p4736mcpsimp"></a>cluster_freq</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4738mcpsimp"><a name="p4738mcpsimp"></a><a name="p4738mcpsimp"></a>更新聚类中心的频率</p>
</td>
</tr>
<tr id="row4739mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4742mcpsimp"><a name="p4742mcpsimp"></a><a name="p4742mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4744mcpsimp"><a name="p4744mcpsimp"></a><a name="p4744mcpsimp"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4746mcpsimp"><a name="p4746mcpsimp"></a><a name="p4746mcpsimp"></a>channel_wise</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4748mcpsimp"><a name="p4748mcpsimp"></a><a name="p4748mcpsimp"></a>默认为false，当前lnq_retrain算法只支持channel_wise为false，配置成true时不会生效</p>
</td>
</tr>
<tr id="row4749mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4752mcpsimp"><a name="p4752mcpsimp"></a><a name="p4752mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4754mcpsimp"><a name="p4754mcpsimp"></a><a name="p4754mcpsimp"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4756mcpsimp"><a name="p4756mcpsimp"></a><a name="p4756mcpsimp"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4758mcpsimp"><a name="p4758mcpsimp"></a><a name="p4758mcpsimp"></a>权重量化位宽</p>
</td>
</tr>
<tr id="row4759mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4762mcpsimp"><a name="p4762mcpsimp"></a><a name="p4762mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4764mcpsimp"><a name="p4764mcpsimp"></a><a name="p4764mcpsimp"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4766mcpsimp"><a name="p4766mcpsimp"></a><a name="p4766mcpsimp"></a>clip_max</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4768mcpsimp"><a name="p4768mcpsimp"></a><a name="p4768mcpsimp"></a>学习的边界初始值</p>
</td>
</tr>
<tr id="row4769mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4772mcpsimp"><a name="p4772mcpsimp"></a><a name="p4772mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4774mcpsimp"><a name="p4774mcpsimp"></a><a name="p4774mcpsimp"></a>uint32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4776mcpsimp"><a name="p4776mcpsimp"></a><a name="p4776mcpsimp"></a>max_iteration</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4778mcpsimp"><a name="p4778mcpsimp"></a><a name="p4778mcpsimp"></a>寻找聚类的最大迭代次数</p>
</td>
</tr>
<tr id="row4779mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4782mcpsimp"><a name="p4782mcpsimp"></a><a name="p4782mcpsimp"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4784mcpsimp"><a name="p4784mcpsimp"></a><a name="p4784mcpsimp"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4786mcpsimp"><a name="p4786mcpsimp"></a><a name="p4786mcpsimp"></a>min_distance</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4788mcpsimp"><a name="p4788mcpsimp"></a><a name="p4788mcpsimp"></a>寻找聚类的最小距离</p>
</td>
</tr>
<tr id="row4789mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p4791mcpsimp"><a name="p4791mcpsimp"></a><a name="p4791mcpsimp"></a>RetrainOverrideLayer</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p4793mcpsimp"><a name="p4793mcpsimp"></a><a name="p4793mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p4795mcpsimp"><a name="p4795mcpsimp"></a><a name="p4795mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p4797mcpsimp"><a name="p4797mcpsimp"></a><a name="p4797mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p4799mcpsimp"><a name="p4799mcpsimp"></a><a name="p4799mcpsimp"></a>重写的层配置。</p>
</td>
</tr>
<tr id="row4800mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4802mcpsimp"><a name="p4802mcpsimp"></a><a name="p4802mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4804mcpsimp"><a name="p4804mcpsimp"></a><a name="p4804mcpsimp"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4806mcpsimp"><a name="p4806mcpsimp"></a><a name="p4806mcpsimp"></a>layer_name</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4808mcpsimp"><a name="p4808mcpsimp"></a><a name="p4808mcpsimp"></a>层名。</p>
</td>
</tr>
<tr id="row4809mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4811mcpsimp"><a name="p4811mcpsimp"></a><a name="p4811mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4813mcpsimp"><a name="p4813mcpsimp"></a><a name="p4813mcpsimp"></a>RetrainDataQuantConfig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4815mcpsimp"><a name="p4815mcpsimp"></a><a name="p4815mcpsimp"></a>retrain_data_quant_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4817mcpsimp"><a name="p4817mcpsimp"></a><a name="p4817mcpsimp"></a>重写的数据层量化参数。</p>
</td>
</tr>
<tr id="row4818mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4820mcpsimp"><a name="p4820mcpsimp"></a><a name="p4820mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4822mcpsimp"><a name="p4822mcpsimp"></a><a name="p4822mcpsimp"></a>RetrainWeightQuantConfig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4824mcpsimp"><a name="p4824mcpsimp"></a><a name="p4824mcpsimp"></a>retrain_weight_quant_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4826mcpsimp"><a name="p4826mcpsimp"></a><a name="p4826mcpsimp"></a>重写的weights层量化参数。</p>
</td>
</tr>
<tr id="row4827mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" width="23.47%" headers="mcps1.2.6.1.1 "><p id="p4829mcpsimp"><a name="p4829mcpsimp"></a><a name="p4829mcpsimp"></a>RetrainOverrideLayerType</p>
</td>
<td class="cellrowborder" valign="top" width="11.219999999999999%" headers="mcps1.2.6.1.2 "><p id="p4831mcpsimp"><a name="p4831mcpsimp"></a><a name="p4831mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="18.37%" headers="mcps1.2.6.1.3 "><p id="p4833mcpsimp"><a name="p4833mcpsimp"></a><a name="p4833mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="17.32%" headers="mcps1.2.6.1.4 "><p id="p4835mcpsimp"><a name="p4835mcpsimp"></a><a name="p4835mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="29.62%" headers="mcps1.2.6.1.5 "><p id="p4837mcpsimp"><a name="p4837mcpsimp"></a><a name="p4837mcpsimp"></a>重写的层类型配置。</p>
</td>
</tr>
<tr id="row4838mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4840mcpsimp"><a name="p4840mcpsimp"></a><a name="p4840mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4842mcpsimp"><a name="p4842mcpsimp"></a><a name="p4842mcpsimp"></a>string</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4844mcpsimp"><a name="p4844mcpsimp"></a><a name="p4844mcpsimp"></a>layer_type</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4846mcpsimp"><a name="p4846mcpsimp"></a><a name="p4846mcpsimp"></a>层type。（转为ONNX的层类型）</p>
</td>
</tr>
<tr id="row4847mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4849mcpsimp"><a name="p4849mcpsimp"></a><a name="p4849mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4851mcpsimp"><a name="p4851mcpsimp"></a><a name="p4851mcpsimp"></a>RetrainDataQuantConfig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4853mcpsimp"><a name="p4853mcpsimp"></a><a name="p4853mcpsimp"></a>retrain_data_quant_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4855mcpsimp"><a name="p4855mcpsimp"></a><a name="p4855mcpsimp"></a>重写的数据层量化参数。</p>
</td>
</tr>
<tr id="row4856mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4858mcpsimp"><a name="p4858mcpsimp"></a><a name="p4858mcpsimp"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p4860mcpsimp"><a name="p4860mcpsimp"></a><a name="p4860mcpsimp"></a>RetrainWeightQuantConfig</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p4862mcpsimp"><a name="p4862mcpsimp"></a><a name="p4862mcpsimp"></a>retrain_weight_quant_config</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p4864mcpsimp"><a name="p4864mcpsimp"></a><a name="p4864mcpsimp"></a>重写的weights层量化参数。</p>
</td>
</tr>
</tbody>
</table>

基于该文件构造的**量化感知训练简易配置文件**_quant_.cfg样例如下所示：

数据ulq\_retrain，权重arq\_retrain

```
# global quantize parameter 
retrain_data_quant_config: { 
    luq_retrain: { 
        num_bits: 8 
    } 
} 
 
om_config : {
    mapping_file : "./retrain_conf/inst.om.json"
}
override_layer_types : { 
    layer_type: "Gemm" 
    retrain_weight_quant_config: { 
        lnq_retrain: {
            channel_wise: false
            num_bits:4
            clip_max:3.0
            cluster_freq:1200
        }
```

```
} 
 } 
  
 override_layer_configs : { 
    layer_name: "Conv" 
    retrain_data_quant_config: { 
        ulq_quantize: { 
            clip_max_min: { 
                clip_max: 3.0 
                clip_min: -3.0 
            } 
        } 
    } 
    retrain_weight_quant_config: { 
       arq_retrain: { 
          channel_wise: true 
         } 
       } 
 }
```

# FAQ<a name="ZH-CN_TOPIC_0000001447149986"></a>

-   **[fx.symbolic\_trace异常场景汇总](#ZH-CN_TOPIC_0000001446830070)**  

-   **[如何跳过整个模块量化（如: 后处理）](#ZH-CN_TOPIC_0000001678920017)**  

-   **[静态图模型如何定位bug](#ZH-CN_TOPIC_0000001519960549)**  

-   **[forward方法中包含动态获取的参数](#ZH-CN_TOPIC_0000001496709905)**  

-   **[pip install 安装torch包失败](#ZH-CN_TOPIC_0000001446670122)**  

-   **[onnx算子拆分场景说明](#ZH-CN_TOPIC_0000001447149950)**  

-   **[安装python3-tk时提示错误信息](#ZH-CN_TOPIC_0000001489659460)**  

-   **[不支持输入大于两维且bias为True的linear量化](#ZH-CN_TOPIC_0000001784667146)**  

-   **[离线计算卷积量化后转om报错](#ZH-CN_TOPIC_0000001853259908)**  

-   **[避免在pytorch模型脚本中引入无效的操作导致掉点](#ZH-CN_TOPIC_0000002021394978)**  

-   **[兄弟节点量化系数不一致导致atc报错](#ZH-CN_TOPIC_0000002258527546)**  

-   **[找不到dot文件](#ZH-CN_TOPIC_0000002093069134)**  

-   **[ModuleNotFoundError: No module named 'wheel' or No module named 'torch'](#ZH-CN_TOPIC_0000002202648961)**  

-   **[libcudart.so.\*: cannot open shared object file: No such file or directory](#ZH-CN_TOPIC_0000002168932770)**  

-   **[mamtul第二路值域较宽导致掉点问题](#ZH-CN_TOPIC_0000002412412400)**  

-   **[共享卷积导致精度掉点](#ZH-CN_TOPIC_0000002484266250)**  

## fx.symbolic\_trace异常场景汇总<a name="ZH-CN_TOPIC_0000001446830070"></a>

**torch.fx 符号跟踪 API 的限制**

torch.fx 符号跟踪的局限性：[https://pytorch.org/docs/stable/fx.html#limitations-of-symbolic-tracing](https://pytorch.org/docs/stable/fx.html#limitations-of-symbolic-tracing)

>![](public_sys-resources/icon-caution.gif) **注意：** 
>1.  被wrap的自定义函数必须要接收一个在线的输入，这个在线输入不管有没有被用到，都要被传入自定义函数。
>2.  被wrap的自定义函数要模型前面前进行初始化，以便被torch.fx检测到。
>3.  如果@torch.fx.wrap没有生效，可以采用torch.fx.wrap\('my\_custom\_function'\)的方式.
>4.  如果两种方式都不生效，请排查一下wrap的函数是否在模型初始化前被初始化，尽量写在模型定义代码上面。

-   **[torch.fx不支持动态控制流](#ZH-CN_TOPIC_0000001505368440)**  

-   **[Tracer使用类自定义跟踪](#ZH-CN_TOPIC_0000001505528344)**  

-   **[非torch函数不可追踪](#ZH-CN_TOPIC_0000001556328265)**  

-   **[张量构造函数不可追踪](#ZH-CN_TOPIC_0000001505208560)**  

-   **[tensor.dtype类型转换函数不可追踪](#ZH-CN_TOPIC_0000001510552508)**  

-   **[assert函数不可追踪](#ZH-CN_TOPIC_0000001556568193)**  

-   **[数据按下标或切片赋值操作不可追踪](#ZH-CN_TOPIC_0000001505048648)**  

-   **[proxy对象不可迭代](#ZH-CN_TOPIC_0000001536451010)**  

-   **[fx模型中的变量类型无法判断](#ZH-CN_TOPIC_0000001803361284)**  

-   **[静态控制流变量](#ZH-CN_TOPIC_0000002204745857)**  

-   **[proxy对象无法被deepcopy](#ZH-CN_TOPIC_0000002343499317)**  

### torch.fx不支持动态控制流<a name="ZH-CN_TOPIC_0000001505368440"></a>

-   **动态控制流程**

    条件可能取决于某些输入值的循环或 if-else 语句。它只能跟踪一个执行路径，所有其他未跟踪的分支将被忽略。例如，跟踪简单函数时，将失败并显示 TraceError ：“符号跟踪变量不能用作控制流的输入”：

    ```
    def func_to_trace(x):
        if x.sum() > 0:
            return torch.relu(x)
        else:
            return torch.neg(x)
     traced = torch.fx.symbolic_trace(func_to_trace)
    """  <...>  File "dyn.py", line 6, in func_to_trace    if x.sum() > 0:  File "pytorch/torch/fx/proxy.py", line 155, in __bool__    return self.tracer.to_bool(self)  File "pytorch/torch/fx/proxy.py", line 85, in to_bool    raise TraceError('symbolically traced variables cannot be used as inputs to control flow')torch.fx.proxy.TraceError: symbolically traced variables cannot be used as inputs to control flow"""
    ```

    if语句的条件依赖于x.sum\(\)的值，而 又依赖于x函数输入的值。由于x可以更改（即，如果您将新的输入张量传递给跟踪函数），这就是_动态控制流_。回溯遍历您的代码以向您展示这种情况发生的位置。

-   **静态控制流程**

    另一方面，支持所谓的_静态控制流。_静态控制流是循环或if语句，其值不能在调用之间更改。通常，在 pytorch 程序中，此控制流的出现是为了根据超参数对模型架构做出代码决策。作为一个具体的例子：

    ```
    import torch
    import torch.fx
    class MyModule(torch.nn.Module):
        def __init__(self, do_activation : bool = False):
            super().__init__()
            self.do_activation = do_activation
            self.linear = torch.nn.Linear(512, 512)
    
         def forward(self, x):
            x = self.linear(x)
            # This if-statement is so-called static control flow.
            # Its condition does not depend on any input values
            if self.do_activation:
                x = torch.relu(x)
            return x
    
    without_activation = MyModule(do_activation=False)
    with_activation = MyModule(do_activation=True)
    
    traced_without_activation = torch.fx.symbolic_trace(without_activation)
    print(traced_without_activation.code)
    """def forward(self, x):
        linear_1 = self.linear(x);  x = None    
    return linear_1"""
    
    traced_with_activation = torch.fx.symbolic_trace(with_activation)
    print(traced_with_activation.code)
    """import torch
    def forward(self, x):
        linear_1 = self.linear(x); x = None
        relu_1 = torch.relu(linear_1);  linear_1 = None
        return relu_1"""
    ```

    if self.do\_activation不依赖于任何函数输入，因此它是静态的。do\_activation可以被认为是一个超参数。

### Tracer使用类自定义跟踪<a name="ZH-CN_TOPIC_0000001505528344"></a>

该类[Tracer](https://pytorch.org/docs/stable/fx.html#torch.fx.Tracer)是实现symbolic\_trace. 跟踪的行为可以通过子类化 Tracer 来定制，

叶模块是在符号跟踪中显示为调用而不是被跟踪的模块。默认的叶模块集是标准torch.nn模块实例集。例如：

叶模块集可以通过重写来定制 Tracer.is\_leaf\_module\(\)。

如下所示：

amct内部实现了自定义Tracer，把amct标准torch.nn模块实例集和自定义的nn作为叶子节点。

```
class CustomTracer(torch.fx.Tracer):
    def is_leaf_module(self, m: torch.nn.Module, module_qualified_name: str) -> bool:
        if m.__module__.startswith('torch.nn') and not isinstance(m, torch.nn.Sequential):
            return True
        elif m.__module__.startswith('hotwheels.amct_pytorch.nn'):
            return True
        else:
            return False

# Let's use this custom tracer to trace through this module
class MyModule(torch.nn.Module):
    def forward(self, x):
        return torch.relu(x) + torch.ones(3, 4)
mod = MyModule()
traced_graph = CustomTracer().trace(mod)
# trace() returns a Graph. Let's wrap it up in a
# GraphModule to make it runnable
traced = torch.fx.GraphModule(mod, traced_graph)
```

### 非torch函数不可追踪<a name="ZH-CN_TOPIC_0000001556328265"></a>

FX\_\_torch\_function\_\_用作拦截调用的机制（有关此的更多信息，请参阅[技术概述](https://github.com/pytorch/pytorch/tree/main/torch/fx)）。一些函数，例如内置的 Python 函数或math模块中的函数，未包含在中 \_\_torch\_function\_\_，但我们仍然希望在符号跟踪中捕获它们。例如：

```
import torch.fx
from math import sqrt
def normalize(x):
    """
    Normalize `x` by the size of the batch dimension
    """
    return x / sqrt(len(x))
# It's valid Python code
normalize(torch.rand(3, 4))
traced = torch.fx.symbolic_trace(normalize)
"""
  <...>
  File "sqrt.py", line 9, in normalize
    return x / sqrt(len(x))
  File "pytorch/torch/fx/proxy.py", line 161, in __len__
    raise RuntimeError("'len' is not supported in symbolic tracing by default. If you want "
RuntimeError: 'len' is not supported in symbolic tracing by default. If you want this call to be recorded, please call torch.fx.wrap('len') at module scope
"""
```

该错误告诉我们不支持内置函数。我们可以将这样的函数作为使用[wrap\(\)](https://pytorch.org/docs/stable/fx.html#torch.fx.wrap)  API 的直接调用记录在跟踪中 ：

```
torch.fx.wrap('len')
torch.fx.wrap('sqrt')
traced = torch.fx.symbolic_trace(normalize)
print(traced.code)
"""
import math
def forward(self, x):
    len_1 = len(x)
    sqrt_1 = math.sqrt(len_1);  len_1 = None
    truediv = x / sqrt_1;  x = sqrt_1 = None
    return truediv
"""
```

### 张量构造函数不可追踪<a name="ZH-CN_TOPIC_0000001505208560"></a>

```
def f(x):
    return torch.arange(x.shape[0], device=x.device)
torch.fx.symbolic_trace(f)
Error traceback:
    return torch.arange(x.shape[0], device=x.device)
    TypeError: arange() received an invalid combination of arguments - got (Proxy, device=Attribute), but expected one of:
    * (Number end, *, Tensor out, torch.dtype dtype, torch.layout layout, torch.device device, bool pin_memory, bool requires_grad)
    * (Number start, Number end, Number step, *, Tensor out, torch.dtype dtype, torch.layout layout, torch.device device, bool pin_memory, bool requires_grad)
```

上面的代码片段是有问题的，因为 torch.arange\(\) 的参数依赖于输入。此问题的解决方法：

-   使用确定性构造函数（硬编码），以便将它们产生的值作为常量嵌入到graph：

    ```
    def f(x):
         return torch.arange(8, device=device)
    ```

-   或者使用 torch.fx.wrap API 包装 torch.arange\(\) 并调用它：

    ```
    @torch.fx.wrap
    def do_not_trace_me(x):
        return torch.arange(x.shape[0], device=x.device)
    def f(x):
        return do_not_trace_me(x)
    torch.fx.symbolic_trace(f)
    ```

### tensor.dtype类型转换函数不可追踪<a name="ZH-CN_TOPIC_0000001510552508"></a>

报错提示：TypeError: dtype must be a type, str, or dtype object

修改方法：将 dtype类型转换算子写入到单独的函数中，用@torch.fx.wrap装饰该函数。

```
@torch.fx.wrap
def do_not_trace_me(x):
    return torch.randn(2).type(x.data.type())
```

### assert函数不可追踪<a name="ZH-CN_TOPIC_0000001556568193"></a>

报错提示：torch.fx.proxy.TraceError: symbolically traced variables cannot be used as inputs to control flow

修改方法：删除 assert代码

### 数据按下标或切片赋值操作不可追踪<a name="ZH-CN_TOPIC_0000001505048648"></a>

报错提示：TypeError: 'Proxy' object does not support item assignment

修改方法：把相关操作封装为一个函数，对该函数加装饰器@torch.fx.wrap

### proxy对象不可迭代<a name="ZH-CN_TOPIC_0000001536451010"></a>

报错提示：Proxy object cannot be iterated. This can be attempted when the Proxy is used in a loop or as a \*args or \*\*kwargs function argument.

1.  列表、元组等可迭代对象不能被遍历。

    ```
    # y = list(x.chunk(2))
    y0, y1 = x.chunk(2)
    y = [y0, y1]
    ```

    修改方法：chunk算子返回的是元组类型，在trace的过程返回的proxy对象。需要把proxy对象进行解包再重组，才能进行遍历。

1.  函数位置参数和关键字参数不能用\*args和\*\*kwargs接收。

### fx模型中的变量类型无法判断<a name="ZH-CN_TOPIC_0000001803361284"></a>

-   静态图模型输入的类型是<class 'torch.fx.proxy.Proxy'\>
-   静态图模型forward过程中函数的返回值类型是<class 'torch.fx.proxy.Proxy'\>

以上两种情况在torch.fx.symbolic\_trace 追踪过程中都无法判断浮点模型中变量的真实类型，从而导致静态图模型和浮点模型的计算流不一致。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>浮点模型类的属性变量和静态图模型的在forward保持一致，可以进行类型判断。

### 静态控制流变量<a name="ZH-CN_TOPIC_0000002204745857"></a>

torch.\_C.\_get\_tracing\_state\(\)的返回值在torch的trace过程中恒为True，所以trace之后的静态图结构和该条件下的模型结构一致。

### proxy对象无法被deepcopy<a name="ZH-CN_TOPIC_0000002343499317"></a>

报错提示：

```
 raise NotImplementedError(f"argument of type: {type(a)}")
NotImplementedError: argument of type: <class 'torch.fx.graph_module.GraphModule.__new__.<locals>.GraphModuleImpl'>

```

原因：在对静态图模型进行trace的过程中，如果将proxy对象赋值为模型的类属性，deepcopy操作将无法对该proxy对象进行深拷贝，从而导致出错。

生成proxy的场景有：

-   被torch.fx.warp的函数返回值
-   无法进一步trace的算子比如：Conv2d、Linear、DeConv、算数类算子、形变类算子等小算子。

解决方法：从模型设计上避免将proxy对象赋值为模型的类属性。

## 如何跳过整个模块量化（如: 后处理）<a name="ZH-CN_TOPIC_0000001678920017"></a>

针对于模型中存在后处理且后处理存在很多小算子的情况。

```
import torch

class Model(torch.nn.Module):

    def __init__(self):
        super().__init__()
        self.conv = torch.nn.Conv2d(3, 3, 3)

    def forward(self, x):
        x = self.conv(x)

        # Some operations in the model we don't want it to be quantized.
        # For example, for the following four lines of code,
        # we encapsulate these four lines of code into a function, and then decorate the function with torch.fx.wrap or use torch.fx.wrap('func_name')
        m = torch.meshgrid(torch.arange(x.size()[-1]), torch.arange(x.size()[-1]))[0].unsqueeze(0).unsqueeze(0)
        x = torch.cat((x, m), dim=1)
        x = x.view(-1)
        x = x.sigmoid()

        return x
```

针对上面的模型，假如我们要跳过其中的四行代码量化，可以把这四行代码封装为一个函数，然后用torch.fx.wrap装饰该函数或使用torch.fx.wrap\('函数名'\)。

修改如下：

```
import torch
import torch.fx


@torch.fx.wrap
def my_custom_function(x):
    m = torch.meshgrid(torch.arange(x.size()[-1]), torch.arange(x.size()[-1]))[0].unsqueeze(0).unsqueeze(0)
    x = torch.cat((x, m), dim=1)
    x = x.view(-1)
    x = x.sigmoid()
    return x


# torch.fx.wrap('my_custom_function')


class Model(torch.nn.Module):

    def __init__(self):
        super().__init__()
        self.conv = torch.nn.Conv2d(3, 3, 3)

    def forward(self, x):
        x = self.conv(x)
        x = my_custom_function(x)
        return x
```

>![](public_sys-resources/icon-caution.gif) **注意：** 
>不能跳过pooling/conv/matmul/convtranspose等矩阵运算单元的量化
>关于torch.fx.wrap更多信息请参考[fx.symbolic\_trace异常场景汇总](#ZH-CN_TOPIC_0000001446830070)

## 静态图模型如何定位bug<a name="ZH-CN_TOPIC_0000001519960549"></a>

如果静态图模型内部逻辑有错误，那么在量化过程中报错打印信息无法准确的给出模型内部的报错点，因此需要在报错的函数前将静态模型转为动态模型作为后续量化的模型，该动态模型保存在下面函数的指定目录下，重新运行量化脚本查看报错信息，该动态模型仅用于debug，当bug解决之后，删除该静态图转动态图的操作。以下为静态图转动态图示例代码，仅供参考。

```
def graph_to_dynamic_module(graph_module: torch.fx.GraphModule, save_module_path: str,
                            module_name: str = 'FxModule') -> torch.nn.Module:
    """
    Convert static graph to dynamic module
    @param graph_module: fx static graph
    @param save_module_path: path where the dynamic model is to be saved
    @param module_name: Top-level name to use for the ``Module`` while writing out the code
    @return: dynamic module
    """
    sys.path.append(save_module_path)
    device = torch.quantization.fx.utils.assert_and_get_unique_device(graph_module)
    with warnings.catch_warnings():
        warnings.simplefilter('ignore')
        graph_module.to_folder(save_module_path, module_name)
    if 'module' in sys.modules:
        del sys.modules['module']
    module = getattr(importlib.import_module('module'), module_name)
    return module().to(device) if device else module()
```

## forward方法中包含动态获取的参数<a name="ZH-CN_TOPIC_0000001496709905"></a>

当前部署方案是将pytorch模型文件转为onnx模型，编译生成om上板部署，pytorch中如果包含了过多的运算，往往会导致转出的onnx图结构非常复杂，因此，请尽量简化图结构，保证转出的onnx图简洁。

**图 1**  forward中存在运算过程<a name="fig3817852151918"></a>  
![](figures/forward中存在运算过程.png "forward中存在运算过程")

对于这种情况，x的大小往往是固定的，或者在固定的循环时是固定的，此时建议在init方法中将x的大小通过数组或固定值的方式提前写好，直接进行调用。如[图2](#fig15813225189)所示。

**图 2**  优化后模型定义<a name="fig15813225189"></a>  
![](figures/优化后模型定义.png "优化后模型定义")

## pip install 安装torch包失败<a name="ZH-CN_TOPIC_0000001446670122"></a>

按照如下指令安装torch及torch相关依赖，出现代理错误。

Hi3519DV500：

```
python3.7.5 -m pip --trusted-host=download.pytorch.org install torch==1.10.2+cu102 torchvision==0.11.3+cu102 torchaudio==0.10.2 -f https://download.pytorch.org/whl/torch_stable.html
```

Hi3516CV610：

```
python -m pip --trusted-host=download.pytorch.org install torch==2.1.0+cu121 torchvision==0.16.0+cu121 -f https://download.pytorch.org/whl/torch_stable.html
```

可以去https://download.pytorch.org/whl/torch_stable.html网页，下载和python、cuda的对应版本，并通过pip install package_name手动安装。

## onnx算子拆分场景说明<a name="ZH-CN_TOPIC_0000001447149950"></a>

**表 1**  onnx算子拆分场景说明

<a name="table3812mcpsimp"></a>
<table><thead align="left"><tr id="row3819mcpsimp"><th class="cellrowborder" valign="top" width="21.87%" id="mcps1.2.5.1.1"><p id="p39382420443"><a name="p39382420443"></a><a name="p39382420443"></a>原始算子</p>
</th>
<th class="cellrowborder" valign="top" width="17.96%" id="mcps1.2.5.1.2"><p id="p3823mcpsimp"><a name="p3823mcpsimp"></a><a name="p3823mcpsimp"></a>拆分后算子</p>
</th>
<th class="cellrowborder" valign="top" width="29.5%" id="mcps1.2.5.1.3"><p id="p3825mcpsimp"><a name="p3825mcpsimp"></a><a name="p3825mcpsimp"></a>（包含该算子拆分场景的）典型网络</p>
</th>
<th class="cellrowborder" valign="top" width="30.669999999999998%" id="mcps1.2.5.1.4"><p id="p135814441412"><a name="p135814441412"></a><a name="p135814441412"></a>torch.onnx.symbolic_opset版本号</p>
</th>
</tr>
</thead>
<tbody><tr id="row3829mcpsimp"><td class="cellrowborder" valign="top" width="21.87%" headers="mcps1.2.5.1.1 "><p id="p1749212724711"><a name="p1749212724711"></a><a name="p1749212724711"></a>chunk</p>
</td>
<td class="cellrowborder" valign="top" width="17.96%" headers="mcps1.2.5.1.2 "><p id="p78321244124420"><a name="p78321244124420"></a><a name="p78321244124420"></a>gather、Shape、Add、Div、Mul和Slice</p>
</td>
<td class="cellrowborder" valign="top" width="29.5%" headers="mcps1.2.5.1.3 "><p id="p184892137218"><a name="p184892137218"></a><a name="p184892137218"></a><strong id="b1489161312118"><a name="b1489161312118"></a><a name="b1489161312118"></a>ViT</strong></p>
</td>
<td class="cellrowborder" valign="top" width="30.669999999999998%" headers="mcps1.2.5.1.4 "><p id="p19358134418418"><a name="p19358134418418"></a><a name="p19358134418418"></a>opset_version13</p>
</td>
</tr>
</tbody>
</table>

AMCT量化过程中会对原始模型进行onnx导出，过程中部分算子会拆分成小算子的组合，如[表1](#table3812mcpsimp)所示。当前AMCT不会对拆分后的算子进行量化，建议将原始模型中的对应算子进行手动替换以实现量化。

## 安装python3-tk时提示错误信息<a name="ZH-CN_TOPIC_0000001489659460"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>Hi3519DV500安装python3-tk时可能会出现如下错误提示信息。

问题描述：安装python3-tk依赖时，错误提示如[图1](#fig16788010493)所示。

**图 1**  错误提示信息<a name="fig16788010493"></a>  
![](figures/错误提示信息.png "错误提示信息")

解决方案：

将缺失的文件py\_compile.py复制到/usr/lib/python3.7路径，然后重新安装。

```
cp /usr/local/python3.7.5/lib/python3.7/py_compile.py  /usr/lib/python3.7
```

/usr/local/python3.7.5/lib/python3.7/py\_compile.py请以该文件所在实际路径进行替换。

## 不支持输入大于两维且bias为True的linear量化<a name="ZH-CN_TOPIC_0000001784667146"></a>

linear算子在bias为True的情况下，AMCT默认该类型算子的数据量化带偏移值，with\_offset默认为true。在onnx转换过程中，如果该算子的输入张量的形状大于两维且bias=True，则linear会被转换为matmul和add算子，而atc仅支持matmul算子offset为0，所以AMCT也不支持这种算子的量化，但可以调整该类型算子的实现来规避。

方法一：

把linear算子的输入变成两维，经该算子后，得到的数据再还原回之前的形状。

```
class Model(torch.nn.Module):
    def __init__(self):
        super().__init__()
        self.linear = torch.nn.Linear(8, 4, bias=True)

    def forward(self, inputs):
        out1 = self.linear(inputs)

        # plan A
        b, c, w = inputs.data.shape
 
        out2 = self.linear(inputs.reshape(-1, w)).reshape(b, c, -1)
        return out1, out2

x = torch.randn(1, 4, 8)
model = Model()
model.eval()
out1, out2 = model(x)
assert torch.all(out1 == out2)

```

方法二：

把linear算子的换成1\*1卷积核的conv2d来实现，修改输入和还原输出的形状，加载原来模型的权重文件，把linear的权重和bias复制到新的conv2d中。

```
class Model(torch.nn.Module):
    def __init__(self):
        super().__init__()
        self.linear = torch.nn.Linear(8, 4, bias=True)
        self.conv = torch.nn.Conv2d(8, 4, 1, bias=True)

    def forward(self, inputs):
        out1 = self.linear(inputs)

        # plan B
        # inputs.shape: 3dims
        out2 = self.conv(inputs.unsqueeze(1).permute(0, 3, 1, 2)).permute(0, 2, 3, 1).squeeze(1)
        # inputs.shape: 4dims
        # out2 = self.conv(inputs.permute(0, 3, 1, 2)).permute(0, 2, 3, 1)
        return out1, out2

    def _load_from_state_dict(self, state_dict, prefix, local_metadata, strict,
                              missing_keys, unexpected_keys, error_msgs):
        state_dict['conv.weight'] = state_dict['linear.weight'].unsqueeze(-1).unsqueeze(-1)
        state_dict['conv.bias'] = state_dict['linear.bias']
        super()._load_from_state_dict(state_dict, prefix, local_metadata, strict,
                                      missing_keys, unexpected_keys, error_msgs)

x = torch.randn(1, 4, 8)
model = Model()
model.eval()
ckpt = torch.load(r'original_model.pt')
model.load_state_dict(ckpt)
out1, out2 = model(x)
assert torch.all(out1 == out2)

```

以上调整在保证修改前后输出等价之后，就可以删掉旧的代码了。

注意：当前场景的报错信息无法获取到具体哪个算子，请排查pytorch模型中的所有的linear算子。

## 离线计算卷积量化后转om报错<a name="ZH-CN_TOPIC_0000001853259908"></a>

离线计算卷积：输入是获取在线Tensor.data的卷积。

报错信息：\[ERROR\]\[OfflineCalc\]\[348\] \[conv2\]: float weight or bias is null, can't gen offline output!

原因：atc不支持量化的离线计算卷积。

解决：跳过离线计算卷积的量化。

方法一：在量化的config.json中，将报错的卷积的quant\_enable改为false，跳过量化。

方法二：在简易量化yml配skip\_layers: \['layer\_name'\]，在create\_quant\_config\_fx传入yml文件。

## 避免在pytorch模型脚本中引入无效的操作导致掉点<a name="ZH-CN_TOPIC_0000002021394978"></a>

无效操作示例：

-   切片前后数据相等
-   乘除1的操作
-   加减0的操作
-   sum\(\[tensor0, tensor1, tensor2\]\)，对多个tensor累加求和，第一个tensor会先加0，导致onnx中会出现加0的无效算子，建议改成tensor0+tensor1+tensor2。

解决：在pytorch模型脚本中引入上述无效操作，可能导致量化后模型掉点，请检查模型脚本中是否包含无效操作的代码并进行删除。

## 兄弟节点量化系数不一致导致atc报错<a name="ZH-CN_TOPIC_0000002258527546"></a>

报错信息：\[ERROR\]\[CheckDataTypeForOutputPrint\]\[604\] Op\[sub\_6\] input\[/Slice\_20 output 0\] quantize param data type\[S8\] scale\[0.998590\] offset\[-128.000000\] should equal to Op\[/mul 6/Mul\] input\[/Slice 20 output 0\] quantize param data type\(FP16\] scale\[1.000000\] offset\[0.000000\].

原因：Slice\_20子节点是sub\_6和/mul 6/Mul，sub\_6算子的量化系数是‘data type\[S8\] scale\[0.998590\] offset\[-128.000000\]’，/mul 6/Mul的量化系数是‘type\(FP16\] scale\[1.000000\] offset\[0.000000\]’，这两个兄弟节点的量化系数应该相等。

**图 1**  deploy\_model.onnx<a name="fig756113359912"></a>  
![](figures/deploy_model-onnx.png "deploy_model-onnx")

在deploy\_model.onnx中搜索sub\_6，可以看到slice和sub\_6中间有个cast算子，slice的子节点为cast和mul\_6，在amct中sub\_6和mul\_6算子不是兄弟节点。

**图 2**  cnn\_net\_tree\_parser.dot和quant\_param\_record.txt<a name="fig034516611109"></a>  
![](figures/cnn_net_tree_parser-dot和quant_param_record-txt.png "cnn_net_tree_parser-dot和quant_param_record-txt")

从atc生成的cnn\_net\_tree\_parser.dot转的pdf图模型中可以看到cast算子被融合掉，导致sub\_6和mul\_6算子变成了兄弟节点，此时amct生成的quant\_param\_record.txt中，sub\_6算子为s8量化，而mul\_6算子为fp16，兄弟节点量化系数不一致导致atc报错。

解决：

1.  在config.json中将sub\_6的量化开关关掉，此时sub\_6和mul\_6算子均不量化，数据类型均为fp16。
2.  cast算子在pytorch中是类型转换操作，有可能是fp32转fp32，属于无效算子，建议手动修改模型的代码，从源头消除cast算子。

以上问题，在其他结构中也可能出现，大部分都是atc融合导致，建议对比deploy\_model.onnx和atc生成的dot图模型，结合quant\_param\_record.txt量化系数，通过修改config.json和模型结构来处理。

## 找不到dot文件<a name="ZH-CN_TOPIC_0000002093069134"></a>

报错信息：FileNotFoundError: \[Errno 2\] No such file or directory: 'dot': 'dot'

报错原因：缺少graphviz工具。

解决方案：sudo apt-get install graphviz

## ModuleNotFoundError: No module named 'wheel' or No module named 'torch'<a name="ZH-CN_TOPIC_0000002202648961"></a>

报错原因：缺少wheel或torch安装包

解决方法：使用“pip list”查看python开发环境中，是否有wheel和torch。如果缺少wheel，则使用“pip install wheel”命令进行安装。如果缺少torch，参考[安装依赖](#ZH-CN_TOPIC_0000001447149978)中关于pytorch的安装。

## libcudart.so.\*: cannot open shared object file: No such file or directory<a name="ZH-CN_TOPIC_0000002168932770"></a>

报错原因：amct和picovision基于某一个版本的cuda进行编译，依赖了cuda的部分so包。

解决方法：1、按照[环境准备](#ZH-CN_TOPIC_0000001446670166)指导安装CUDA toolkit，2、保证torch的cuda版本和amct或picovision的cuda版本一致，如果不一致，先卸载torch、amct或picovision，然后安装对应版本的torch，再安装和torch的cuda版本一致的amct或picovision。

注意：Hi3516CV610的amct和picovision基于torch2.1.0+cu121进行编译的，对应amct的cu122的版本。

## mamtul第二路值域较宽导致掉点问题<a name="ZH-CN_TOPIC_0000002412412400"></a>

掉点原因：MatMul 算子第二路仅能执行8bit对称量化，当第二路浮点输入的范围值域较大（比如：-30.6857\~12.2666），量化到int8\(-128\~127\)，会导致scale值较大，从而产生较大量化误差较大。

解决方法： 将该mamtul的左右输入调换，使第一路进行做高精度量化，示例如下：

```
import torch 
A = torch.randn(1, 3, 3) 
B = torch.randn(1, 3, 3) 
assert torch.all(torch.matmul(A, B) == (torch.matmul(B.permute(0, 2, 1), A.permute(0, 2, 1))).permute(0, 2, 1))
```

## 共享卷积导致精度掉点<a name="ZH-CN_TOPIC_0000002484266250"></a>

# 附录<a name="ZH-CN_TOPIC_0000001496550513"></a>

-   **[支持量化的算子列表](#ZH-CN_TOPIC_0000001455006722)**  

-   **[静态图简易量化配置功能说明](#ZH-CN_TOPIC_0000001515178017)**  

-   **[cube only 量化](#ZH-CN_TOPIC_0000002009421384)**  

-   **[误差分析功能的使用介绍](#ZH-CN_TOPIC_0000002045410293)**  

-   **[量化因子记录文件说明](#ZH-CN_TOPIC_0000001496709933)**  

-   **[Hi3519DV500 安装Python3.7.5（Ubuntu）](#ZH-CN_TOPIC_0000001850029273)**  

-   **[Hi3516CV610 安装Python3.9.11（Ubuntu）](#ZH-CN_TOPIC_0000001803230470)**  

-   **[dot图可视化](#ZH-CN_TOPIC_0000002293384873)**  

## 支持量化的算子列表<a name="ZH-CN_TOPIC_0000001455006722"></a>

训练后量化，支持量化的层以及约束如下：

**表 1**  量化支持的层以及约束

<a name="table146mcpsimp"></a>
<table><thead align="left"><tr id="row154mcpsimp"><th class="cellrowborder" valign="top" width="11.16%" id="mcps1.2.5.1.1"><p id="entry155mcpsimpp0"><a name="entry155mcpsimpp0"></a><a name="entry155mcpsimpp0"></a>量化类型</p>
</th>
<th class="cellrowborder" valign="top" width="38.17%" id="mcps1.2.5.1.2"><p id="p157mcpsimp"><a name="p157mcpsimp"></a><a name="p157mcpsimp"></a>算子类型</p>
</th>
<th class="cellrowborder" valign="top" width="23.79%" id="mcps1.2.5.1.3"><p id="p159mcpsimp"><a name="p159mcpsimp"></a><a name="p159mcpsimp"></a>约束</p>
</th>
<th class="cellrowborder" valign="top" width="26.88%" id="mcps1.2.5.1.4"><p id="p161mcpsimp"><a name="p161mcpsimp"></a><a name="p161mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="row163mcpsimp"><td class="cellrowborder" rowspan="6" valign="top" width="11.16%" headers="mcps1.2.5.1.1 "><p id="p165mcpsimp"><a name="p165mcpsimp"></a><a name="p165mcpsimp"></a>支持权重及数据量化的层</p>
</td>
<td class="cellrowborder" valign="top" width="38.17%" headers="mcps1.2.5.1.2 "><p id="p167mcpsimp"><a name="p167mcpsimp"></a><a name="p167mcpsimp"></a>torch.nn.Linear</p>
</td>
<td class="cellrowborder" valign="top" width="23.79%" headers="mcps1.2.5.1.3 "><p id="p169mcpsimp"><a name="p169mcpsimp"></a><a name="p169mcpsimp"></a><a href="#ZH-CN_TOPIC_0000001784667146">不支持输入大于两维且bias为True的linear量化</a></p>
</td>
<td class="cellrowborder" rowspan="3" valign="top" width="26.88%" headers="mcps1.2.5.1.4 "><a name="ul37131516105913"></a><a name="ul37131516105913"></a><ul id="ul37131516105913"><li>复用层（共用weight和bias参数）支持量化。</li><li>Hi3519DV500：均支持权重perchannel量化。Linear算子默认使用pertensor量化，其权重量化参数的channel_wise为False，若需启用perchannel量化，在已生成的config.json或者在简易量化配置的override_layer_types或override_layer_configs修改Linear算子的权重量化参数的channel_wise为True。可参考<a href="#li346404125216">3</a>。</li><li>Hi3516CV610：仅Linear算子不支持perchannel量化。</li><li>aptq不支持Linear算子权重的perchannel量化。如果量化配置中Linear的channel_wise为True，aptq内部自动设置为False，工具不会报错。</li></ul>
</td>
</tr>
<tr id="row172mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p174mcpsimp"><a name="p174mcpsimp"></a><a name="p174mcpsimp"></a>torch.nn.Conv2d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p176mcpsimp"><a name="p176mcpsimp"></a><a name="p176mcpsimp"></a>-</p>
</td>
</tr>
<tr id="row177mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p179mcpsimp"><a name="p179mcpsimp"></a><a name="p179mcpsimp"></a>torch.nn.ConvTranspose2d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p49825892615"><a name="p49825892615"></a><a name="p49825892615"></a>-</p>
</td>
</tr>
<tr id="row467215558271"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1567265522715"><a name="p1567265522715"></a><a name="p1567265522715"></a>torch.nn.RNN</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p9672175514277"><a name="p9672175514277"></a><a name="p9672175514277"></a>不支持num_layers&gt;1；不支持nonlinearity='relu'；仅支持Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p367218559271"><a name="p367218559271"></a><a name="p367218559271"></a>-</p>
</td>
</tr>
<tr id="row9656104213329"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p106561042173210"><a name="p106561042173210"></a><a name="p106561042173210"></a>torch.nn.GRU</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p19656174253214"><a name="p19656174253214"></a><a name="p19656174253214"></a>不支持num_layers&gt;1；仅支持Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p9656144211323"><a name="p9656144211323"></a><a name="p9656144211323"></a>-</p>
</td>
</tr>
<tr id="row14283148103119"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p928374817318"><a name="p928374817318"></a><a name="p928374817318"></a>torch.nn.LSTM</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p17283174823110"><a name="p17283174823110"></a><a name="p17283174823110"></a>不支持num_layers&gt;1；仅支持Hi3516CV610</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p32832048143119"><a name="p32832048143119"></a><a name="p32832048143119"></a>-</p>
</td>
</tr>
<tr id="row182mcpsimp"><td class="cellrowborder" rowspan="56" valign="top" width="11.16%" headers="mcps1.2.5.1.1 "><p id="p184mcpsimp"><a name="p184mcpsimp"></a><a name="p184mcpsimp"></a>支持数据量化的层</p>
</td>
<td class="cellrowborder" valign="top" width="38.17%" headers="mcps1.2.5.1.2 "><p id="p741813710107"><a name="p741813710107"></a><a name="p741813710107"></a>torch.nn.MaxPool2d,</p>
<p id="p186mcpsimp"><a name="p186mcpsimp"></a><a name="p186mcpsimp"></a>torch.nn.functional.max_pool2d,</p>
<p id="p16624340181511"><a name="p16624340181511"></a><a name="p16624340181511"></a>torch.nn.functional.max_pool2d_with_indices</p>
</td>
<td class="cellrowborder" valign="top" width="23.79%" headers="mcps1.2.5.1.3 "><p id="entry187mcpsimpp0"><a name="entry187mcpsimpp0"></a><a name="entry187mcpsimpp0"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="26.88%" headers="mcps1.2.5.1.4 "><p id="entry188mcpsimpp0"><a name="entry188mcpsimpp0"></a><a name="entry188mcpsimpp0"></a>-</p>
</td>
</tr>
<tr id="row123911933121820"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p343784011013"><a name="p343784011013"></a><a name="p343784011013"></a>torch.nn.AvgPool2d</p>
<p id="p336mcpsimp"><a name="p336mcpsimp"></a><a name="p336mcpsimp"></a>torch.nn.functional.avg_pool2d,</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p18391033141817"><a name="p18391033141817"></a><a name="p18391033141817"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p2039119338185"><a name="p2039119338185"></a><a name="p2039119338185"></a>-</p>
</td>
</tr>
<tr id="row189mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p10977114371016"><a name="p10977114371016"></a><a name="p10977114371016"></a>torch.nn.AdaptiveMaxPool2d</p>
<p id="p191mcpsimp"><a name="p191mcpsimp"></a><a name="p191mcpsimp"></a>torch.nn.functional.adaptive_max_pool2d</p>
<p id="p838714761610"><a name="p838714761610"></a><a name="p838714761610"></a>torch.nn.functional.adaptive_max_pool2d_with_indices</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="entry192mcpsimpp0"><a name="entry192mcpsimpp0"></a><a name="entry192mcpsimpp0"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="entry193mcpsimpp0"><a name="entry193mcpsimpp0"></a><a name="entry193mcpsimpp0"></a>-</p>
</td>
</tr>
<tr id="row194mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p82081247171014"><a name="p82081247171014"></a><a name="p82081247171014"></a>torch.nn.AdaptiveAvgPool2d</p>
<p id="p196mcpsimp"><a name="p196mcpsimp"></a><a name="p196mcpsimp"></a>torch.nn.functional.adaptive_avg_pool2d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="entry197mcpsimpp0"><a name="entry197mcpsimpp0"></a><a name="entry197mcpsimpp0"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="entry198mcpsimpp0"><a name="entry198mcpsimpp0"></a><a name="entry198mcpsimpp0"></a>-</p>
</td>
</tr>
<tr id="row1653824712014"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p153819470200"><a name="p153819470200"></a><a name="p153819470200"></a>torch.nn.LayerNorm</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p7538647102011"><a name="p7538647102011"></a><a name="p7538647102011"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p15539547132018"><a name="p15539547132018"></a><a name="p15539547132018"></a>-</p>
</td>
</tr>
<tr id="row199mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1518785913114"><a name="p1518785913114"></a><a name="p1518785913114"></a>+(operator.add)</p>
<p id="p659791201212"><a name="p659791201212"></a><a name="p659791201212"></a>torch.add</p>
<p id="p201mcpsimp"><a name="p201mcpsimp"></a><a name="p201mcpsimp"></a>Tensor.add</p>
<p id="p1672474714113"><a name="p1672474714113"></a><a name="p1672474714113"></a>Tensor.add_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p203mcpsimp"><a name="p203mcpsimp"></a><a name="p203mcpsimp"></a>至少有一路输入类型是Tensor</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p266612714812"><a name="p266612714812"></a><a name="p266612714812"></a>-</p>
</td>
</tr>
<tr id="row135713285221"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p710263684417"><a name="p710263684417"></a><a name="p710263684417"></a>-(operator.sub)</p>
<p id="p8736138101212"><a name="p8736138101212"></a><a name="p8736138101212"></a>torch.sub</p>
<p id="p155711228182215"><a name="p155711228182215"></a><a name="p155711228182215"></a>Tensor.sub</p>
<p id="p189671924134310"><a name="p189671924134310"></a><a name="p189671924134310"></a>Tensor.sub_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p16571162832213"><a name="p16571162832213"></a><a name="p16571162832213"></a>至少有一路输入类型是Tensor</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p1866610271385"><a name="p1866610271385"></a><a name="p1866610271385"></a>-</p>
</td>
</tr>
<tr id="row207mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p29561910131212"><a name="p29561910131212"></a><a name="p29561910131212"></a>*(operator.mul)</p>
<p id="p360741413121"><a name="p360741413121"></a><a name="p360741413121"></a>torch.mul</p>
<p id="p209mcpsimp"><a name="p209mcpsimp"></a><a name="p209mcpsimp"></a>Tensor.mul</p>
<p id="p463014302073"><a name="p463014302073"></a><a name="p463014302073"></a>Tensor.mul_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p211mcpsimp"><a name="p211mcpsimp"></a><a name="p211mcpsimp"></a>至少有一路输入类型是Tensor</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p2066612271785"><a name="p2066612271785"></a><a name="p2066612271785"></a>-</p>
</td>
</tr>
<tr id="row343410238388"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1355722117128"><a name="p1355722117128"></a><a name="p1355722117128"></a>/(operator.truediv)</p>
<p id="p12548182441220"><a name="p12548182441220"></a><a name="p12548182441220"></a>torch.div</p>
<p id="p6435142383816"><a name="p6435142383816"></a><a name="p6435142383816"></a>Tensor.div</p>
<p id="p1824016411394"><a name="p1824016411394"></a><a name="p1824016411394"></a>Tensor.div_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p1243512318380"><a name="p1243512318380"></a><a name="p1243512318380"></a>至少有一路输入类型是Tensor</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p1543514235387"><a name="p1543514235387"></a><a name="p1543514235387"></a>-</p>
</td>
</tr>
<tr id="row10288170135919"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p546711272121"><a name="p546711272121"></a><a name="p546711272121"></a>**(operator.pow)</p>
<p id="p135170291126"><a name="p135170291126"></a><a name="p135170291126"></a>torch.pow,</p>
<p id="p17288170145915"><a name="p17288170145915"></a><a name="p17288170145915"></a>Tensor.pow</p>
<p id="p942825913910"><a name="p942825913910"></a><a name="p942825913910"></a>Tensor.pow_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p928819015912"><a name="p928819015912"></a><a name="p928819015912"></a>至少有一路输入类型是Tensor</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p172881608592"><a name="p172881608592"></a><a name="p172881608592"></a>-</p>
</td>
</tr>
<tr id="row1987415661618"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p887419601614"><a name="p887419601614"></a><a name="p887419601614"></a>torch.bmm</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p1487519617163"><a name="p1487519617163"></a><a name="p1487519617163"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p15875968166"><a name="p15875968166"></a><a name="p15875968166"></a>-</p>
</td>
</tr>
<tr id="row1951213559181"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p8849175541812"><a name="p8849175541812"></a><a name="p8849175541812"></a>torch.sum</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p451275521819"><a name="p451275521819"></a><a name="p451275521819"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p351220551180"><a name="p351220551180"></a><a name="p351220551180"></a>-</p>
</td>
</tr>
<tr id="row175394810813"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p165391989819"><a name="p165391989819"></a><a name="p165391989819"></a>torch.matmul</p>
<p id="p32041188811"><a name="p32041188811"></a><a name="p32041188811"></a>operator.matmul</p>
<p id="p3103544487"><a name="p3103544487"></a><a name="p3103544487"></a>Tensor.matmul</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p139521358384"><a name="p139521358384"></a><a name="p139521358384"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><a name="ul155633131645"></a><a name="ul155633131645"></a><ul id="ul155633131645"><li>Hi3519DV500：当第二路为离线输入时，该路支持perchannel量化。默认使用pertensor量化，若需启用perchannel量化，可在简易量化配置的override_layer_types或override_layer_configs配置matmul的权重量化算法，并且channel_wise设置为True，可参考<a href="#li346404125216">3</a>。</li><li>Hi3516CV610：不支持perchannel量化</li><li>aptq不支持matmul算子的perchannel量化，工具会报错。</li></ul>
</td>
</tr>
<tr id="row1549415873515"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p174941987355"><a name="p174941987355"></a><a name="p174941987355"></a>torch.abs</p>
<p id="p14175416123515"><a name="p14175416123515"></a><a name="p14175416123515"></a>Tensor.abs</p>
<p id="p8717151264117"><a name="p8717151264117"></a><a name="p8717151264117"></a>Tensor.abs_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p1449418883516"><a name="p1449418883516"></a><a name="p1449418883516"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p54942820354"><a name="p54942820354"></a><a name="p54942820354"></a>-</p>
</td>
</tr>
<tr id="row855717206173"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p37051933151416"><a name="p37051933151416"></a><a name="p37051933151416"></a>torch.max</p>
<p id="p45122111719"><a name="p45122111719"></a><a name="p45122111719"></a>Tensor.max</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p12558320191713"><a name="p12558320191713"></a><a name="p12558320191713"></a>keepdim=True</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p9558122012174"><a name="p9558122012174"></a><a name="p9558122012174"></a>-</p>
</td>
</tr>
<tr id="row3287155210177"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1929614364145"><a name="p1929614364145"></a><a name="p1929614364145"></a>torch.min</p>
<p id="p393025214172"><a name="p393025214172"></a><a name="p393025214172"></a>Tensor.min</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p142879520173"><a name="p142879520173"></a><a name="p142879520173"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p92871852201710"><a name="p92871852201710"></a><a name="p92871852201710"></a>-</p>
</td>
</tr>
<tr id="row137818741816"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p4797145141112"><a name="p4797145141112"></a><a name="p4797145141112"></a>Tensor.mean</p>
<p id="p1826019814187"><a name="p1826019814187"></a><a name="p1826019814187"></a>torch.mean</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p1781579186"><a name="p1781579186"></a><a name="p1781579186"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p1678197111818"><a name="p1678197111818"></a><a name="p1678197111818"></a>-</p>
</td>
</tr>
<tr id="row14729154971916"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p152481050111118"><a name="p152481050111118"></a><a name="p152481050111118"></a>torch.clamp</p>
<p id="p18253115021911"><a name="p18253115021911"></a><a name="p18253115021911"></a>Tensor.clamp</p>
<p id="p10208986421"><a name="p10208986421"></a><a name="p10208986421"></a>Tensor.clamp_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p157295499199"><a name="p157295499199"></a><a name="p157295499199"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p1173012491192"><a name="p1173012491192"></a><a name="p1173012491192"></a>-</p>
</td>
</tr>
<tr id="row8104175031110"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p139627411195"><a name="p139627411195"></a><a name="p139627411195"></a>torch.permute</p>
<p id="p1596217418913"><a name="p1596217418913"></a><a name="p1596217418913"></a>Tensor.permute</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p13105115012116"><a name="p13105115012116"></a><a name="p13105115012116"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p111056503115"><a name="p111056503115"></a><a name="p111056503115"></a>-</p>
</td>
</tr>
<tr id="row195203791214"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p10342168181219"><a name="p10342168181219"></a><a name="p10342168181219"></a>torch.nn.Upsample</p>
<p id="p1623312561171"><a name="p1623312561171"></a><a name="p1623312561171"></a>torch.nn.functional.upsample</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p352127141212"><a name="p352127141212"></a><a name="p352127141212"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p752111711121"><a name="p752111711121"></a><a name="p752111711121"></a>-</p>
</td>
</tr>
<tr id="row732455713125"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p15882105791217"><a name="p15882105791217"></a><a name="p15882105791217"></a>torch.nn.functional.interpolate</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p10324157171216"><a name="p10324157171216"></a><a name="p10324157171216"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p1325457101215"><a name="p1325457101215"></a><a name="p1325457101215"></a>-</p>
</td>
</tr>
<tr id="row239mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p44984541106"><a name="p44984541106"></a><a name="p44984541106"></a>Tensor.transpose</p>
<p id="p241mcpsimp"><a name="p241mcpsimp"></a><a name="p241mcpsimp"></a>torch.transpose</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="entry242mcpsimpp0"><a name="entry242mcpsimpp0"></a><a name="entry242mcpsimpp0"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p38161532189"><a name="p38161532189"></a><a name="p38161532189"></a>-</p>
</td>
</tr>
<tr id="row1536719410917"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p26817685720"><a name="p26817685720"></a><a name="p26817685720"></a>torch.concat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p15367841993"><a name="p15367841993"></a><a name="p15367841993"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p13672411596"><a name="p13672411596"></a><a name="p13672411596"></a>-</p>
</td>
</tr>
<tr id="row245mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p247mcpsimp"><a name="p247mcpsimp"></a><a name="p247mcpsimp"></a>torch.cat</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="entry248mcpsimpp0"><a name="entry248mcpsimpp0"></a><a name="entry248mcpsimpp0"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p14816153217816"><a name="p14816153217816"></a><a name="p14816153217816"></a>-</p>
</td>
</tr>
<tr id="row9722111651514"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p7722416151517"><a name="p7722416151517"></a><a name="p7722416151517"></a>torch.stack</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p137226161154"><a name="p137226161154"></a><a name="p137226161154"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p117231716101515"><a name="p117231716101515"></a><a name="p117231716101515"></a>-</p>
</td>
</tr>
<tr id="row62561548873"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p15544103135814"><a name="p15544103135814"></a><a name="p15544103135814"></a>Tensor.flatten</p>
<p id="p733111115811"><a name="p733111115811"></a><a name="p733111115811"></a>torch.flatten</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p19256848773"><a name="p19256848773"></a><a name="p19256848773"></a>和非shape类算子搭配使用时才量化</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p132566481675"><a name="p132566481675"></a><a name="p132566481675"></a>-</p>
</td>
</tr>
<tr id="row2199645105818"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p19978851009"><a name="p19978851009"></a><a name="p19978851009"></a>torch.squeeze</p>
<p id="p0889145512582"><a name="p0889145512582"></a><a name="p0889145512582"></a>Tensor.squeeze</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p619994514586"><a name="p619994514586"></a><a name="p619994514586"></a>和非shape类算子搭配使用时才量化</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p31991145115819"><a name="p31991145115819"></a><a name="p31991145115819"></a>-</p>
</td>
</tr>
<tr id="row19204232155717"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p159516404586"><a name="p159516404586"></a><a name="p159516404586"></a>torch.unsqueeze</p>
<p id="p10983129855"><a name="p10983129855"></a><a name="p10983129855"></a>Tensor.unsqueeze</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p1120418329576"><a name="p1120418329576"></a><a name="p1120418329576"></a>和非shape类算子搭配使用时才量化</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p9204103265717"><a name="p9204103265717"></a><a name="p9204103265717"></a>-</p>
</td>
</tr>
<tr id="row104591472591"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p54871721112"><a name="p54871721112"></a><a name="p54871721112"></a>Tensor.reshape</p>
<p id="p11024301814"><a name="p11024301814"></a><a name="p11024301814"></a>torch.reshape</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p1745911718595"><a name="p1745911718595"></a><a name="p1745911718595"></a>和非shape类算子搭配使用时才量化</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p124591372596"><a name="p124591372596"></a><a name="p124591372596"></a>-</p>
</td>
</tr>
<tr id="row46017419599"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p19614416592"><a name="p19614416592"></a><a name="p19614416592"></a>Tensor.view</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p66110419598"><a name="p66110419598"></a><a name="p66110419598"></a>和非shape类算子搭配使用时才量化</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p1861542597"><a name="p1861542597"></a><a name="p1861542597"></a>-</p>
</td>
</tr>
<tr id="row4145102445720"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1714517247577"><a name="p1714517247577"></a><a name="p1714517247577"></a>torch.split</p>
<p id="p1497383814418"><a name="p1497383814418"></a><a name="p1497383814418"></a>Tensor.split</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p8145924105716"><a name="p8145924105716"></a><a name="p8145924105716"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p18145122495713"><a name="p18145122495713"></a><a name="p18145122495713"></a>-</p>
</td>
</tr>
<tr id="row634016118234"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p4959137161114"><a name="p4959137161114"></a><a name="p4959137161114"></a>torch.nn.ReLU</p>
<p id="p76972125112"><a name="p76972125112"></a><a name="p76972125112"></a>torch.nn.functional.relu</p>
<p id="p67181915201120"><a name="p67181915201120"></a><a name="p67181915201120"></a>torch.nn.functional.relu_(inplace不推荐使用）</p>
<p id="p72918257595"><a name="p72918257595"></a><a name="p72918257595"></a>Tensor.relu</p>
<p id="p1234031132315"><a name="p1234031132315"></a><a name="p1234031132315"></a>Tensor.relu_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p6639037188"><a name="p6639037188"></a><a name="p6639037188"></a>该算子在Conv2d或ConvTranspose2d后面时不进行量化</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p334021116236"><a name="p334021116236"></a><a name="p334021116236"></a>-</p>
</td>
</tr>
<tr id="row20407191051415"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p20407111011410"><a name="p20407111011410"></a><a name="p20407111011410"></a>torch.nn.ReLU6</p>
<p id="p47482033181418"><a name="p47482033181418"></a><a name="p47482033181418"></a>torch.nn.functional.relu6</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p340781016143"><a name="p340781016143"></a><a name="p340781016143"></a>该算子在Conv2d或ConvTranspose2d后面时不进行量化</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p13407910171412"><a name="p13407910171412"></a><a name="p13407910171412"></a>-</p>
</td>
</tr>
<tr id="row2420209122010"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p411782081115"><a name="p411782081115"></a><a name="p411782081115"></a>Tensor.sigmoid</p>
<p id="p14522135124411"><a name="p14522135124411"></a><a name="p14522135124411"></a>Tensor.sigmoid_(inplace不推荐使用）</p>
<p id="p14131111092013"><a name="p14131111092013"></a><a name="p14131111092013"></a>torch.nn.functional.sigmoid</p>
<p id="p1839503384713"><a name="p1839503384713"></a><a name="p1839503384713"></a>torch.sigmoid</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p14204912011"><a name="p14204912011"></a><a name="p14204912011"></a>该算子在Conv2d或ConvTranspose2d后面时不进行量化</p>
<p id="p365010562552"><a name="p365010562552"></a><a name="p365010562552"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把sigmoid的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p54202918203"><a name="p54202918203"></a><a name="p54202918203"></a>-</p>
</td>
</tr>
<tr id="row1881183582017"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1178953632017"><a name="p1178953632017"></a><a name="p1178953632017"></a>Tensor.tanh</p>
<p id="p8326511164510"><a name="p8326511164510"></a><a name="p8326511164510"></a>Tensor.tanh_(inplace不推荐使用）</p>
<p id="p178911361208"><a name="p178911361208"></a><a name="p178911361208"></a>torch.nn.Tanh</p>
<p id="p12789133610207"><a name="p12789133610207"></a><a name="p12789133610207"></a>torch.nn.functional.tanh</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p178116357203"><a name="p178116357203"></a><a name="p178116357203"></a>该算子在Conv2d或ConvTranspose2d后面时不进行量化</p>
<p id="p8576147155014"><a name="p8576147155014"></a><a name="p8576147155014"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把tanh的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p981193582018"><a name="p981193582018"></a><a name="p981193582018"></a>-</p>
</td>
</tr>
<tr id="row1064110619214"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1477162871118"><a name="p1477162871118"></a><a name="p1477162871118"></a>torch.nn.LeakyReLU</p>
<p id="p19727730201117"><a name="p19727730201117"></a><a name="p19727730201117"></a>torch.nn.functional.leaky_relu</p>
<p id="p1890815720211"><a name="p1890815720211"></a><a name="p1890815720211"></a>torch.nn.functional.leaky_relu_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p464117615210"><a name="p464117615210"></a><a name="p464117615210"></a>该算子在Conv2d或ConvTranspose2d后面时不进行量化</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p18641146192118"><a name="p18641146192118"></a><a name="p18641146192118"></a>-</p>
</td>
</tr>
<tr id="row1532215278191"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p133223272191"><a name="p133223272191"></a><a name="p133223272191"></a>torch.nn.PReLU</p>
<p id="p19433203521919"><a name="p19433203521919"></a><a name="p19433203521919"></a>torch.nn.functional.prelu</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p732202731911"><a name="p732202731911"></a><a name="p732202731911"></a>该算子在Conv2d或ConvTranspose2d后面时不进行量化</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p532212716194"><a name="p532212716194"></a><a name="p532212716194"></a>-</p>
</td>
</tr>
<tr id="row176266361366"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1462653643610"><a name="p1462653643610"></a><a name="p1462653643610"></a>torch.nn.GELU</p>
<p id="p1881154316368"><a name="p1881154316368"></a><a name="p1881154316368"></a>torch.nn.functional.gelu</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p156268366367"><a name="p156268366367"></a><a name="p156268366367"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把gelu的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p176261336133616"><a name="p176261336133616"></a><a name="p176261336133616"></a>-</p>
</td>
</tr>
<tr id="row166054452210"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p156618449224"><a name="p156618449224"></a><a name="p156618449224"></a>torch.nn.Hardtanh</p>
<p id="p849462372414"><a name="p849462372414"></a><a name="p849462372414"></a>torch.nn.functional.hardtanh</p>
<p id="p207529339247"><a name="p207529339247"></a><a name="p207529339247"></a>torch.nn.functional.hardtanh_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p1766194422212"><a name="p1766194422212"></a><a name="p1766194422212"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把hardtanh的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p26611444152210"><a name="p26611444152210"></a><a name="p26611444152210"></a>-</p>
</td>
</tr>
<tr id="row3605553142420"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p16840905710"><a name="p16840905710"></a><a name="p16840905710"></a>torch.nn.Softmax</p>
<p id="p712785518245"><a name="p712785518245"></a><a name="p712785518245"></a>torch.nn.functional.softmax</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p8605453132419"><a name="p8605453132419"></a><a name="p8605453132419"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p3606165315249"><a name="p3606165315249"></a><a name="p3606165315249"></a>-</p>
</td>
</tr>
<tr id="row1256165216221"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p357105217227"><a name="p357105217227"></a><a name="p357105217227"></a>torch.nn.Softmax2d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p85795218226"><a name="p85795218226"></a><a name="p85795218226"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p185745242213"><a name="p185745242213"></a><a name="p185745242213"></a>-</p>
</td>
</tr>
<tr id="row105181331142513"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p12518183116252"><a name="p12518183116252"></a><a name="p12518183116252"></a>torch.nn.LogSoftmax</p>
<p id="p436441613418"><a name="p436441613418"></a><a name="p436441613418"></a>torch.nn.functional.log_softmax</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p14518931132518"><a name="p14518931132518"></a><a name="p14518931132518"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p3518103172510"><a name="p3518103172510"></a><a name="p3518103172510"></a>-</p>
</td>
</tr>
<tr id="row8646155304811"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p92671336131114"><a name="p92671336131114"></a><a name="p92671336131114"></a>torch.nn.ELU</p>
<p id="p10287439181118"><a name="p10287439181118"></a><a name="p10287439181118"></a>torch.nn.functional.elu</p>
<p id="p1064619538481"><a name="p1064619538481"></a><a name="p1064619538481"></a>torch.nn.functional.elu_(inplace不推荐使用）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p9646145312484"><a name="p9646145312484"></a><a name="p9646145312484"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把elu的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p16646553204819"><a name="p16646553204819"></a><a name="p16646553204819"></a>-</p>
</td>
</tr>
<tr id="row1220016231317"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p52001723153118"><a name="p52001723153118"></a><a name="p52001723153118"></a>torch.nn.LogSigmoid</p>
<p id="p9258104418328"><a name="p9258104418328"></a><a name="p9258104418328"></a>torch.nn.functional.logsigmoid</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p1720032312311"><a name="p1720032312311"></a><a name="p1720032312311"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把logsigmoid的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p1920015238319"><a name="p1920015238319"></a><a name="p1920015238319"></a>-</p>
</td>
</tr>
<tr id="row14822765313"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1882296123110"><a name="p1882296123110"></a><a name="p1882296123110"></a>torch.nn.Softsign</p>
<p id="p9749547183312"><a name="p9749547183312"></a><a name="p9749547183312"></a>torch.nn.functional.softsign</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p13822106133112"><a name="p13822106133112"></a><a name="p13822106133112"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把softsign的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p17822664318"><a name="p17822664318"></a><a name="p17822664318"></a>-</p>
</td>
</tr>
<tr id="row6222101543118"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p172221015193118"><a name="p172221015193118"></a><a name="p172221015193118"></a>torch.nn.Softmin</p>
<p id="p141091659133317"><a name="p141091659133317"></a><a name="p141091659133317"></a>torch.nn.functional.softmin</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p17222181518317"><a name="p17222181518317"></a><a name="p17222181518317"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p822291573114"><a name="p822291573114"></a><a name="p822291573114"></a>-</p>
</td>
</tr>
<tr id="row1830217128316"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1330241217312"><a name="p1330241217312"></a><a name="p1330241217312"></a>torch.nn.Tanhshrink</p>
<p id="p66581256340"><a name="p66581256340"></a><a name="p66581256340"></a>torch.nn.functional.tanhshrink</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p1630217125317"><a name="p1630217125317"></a><a name="p1630217125317"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把tanhshrink的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p11302812133112"><a name="p11302812133112"></a><a name="p11302812133112"></a>-</p>
</td>
</tr>
<tr id="row174321810103411"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1443221013413"><a name="p1443221013413"></a><a name="p1443221013413"></a>torch.nn.GLU</p>
<p id="p15274164114340"><a name="p15274164114340"></a><a name="p15274164114340"></a>torch.nn.functional.glu</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p327213815412"><a name="p327213815412"></a><a name="p327213815412"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把glu的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p943281019342"><a name="p943281019342"></a><a name="p943281019342"></a>-</p>
</td>
</tr>
<tr id="row757413912319"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1857499163113"><a name="p1857499163113"></a><a name="p1857499163113"></a>torch.nn.Hardswish</p>
<p id="p680192210472"><a name="p680192210472"></a><a name="p680192210472"></a>torch.nn.functional.hardswish</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p357415963116"><a name="p357415963116"></a><a name="p357415963116"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把hardwish的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p205745919313"><a name="p205745919313"></a><a name="p205745919313"></a>-</p>
</td>
</tr>
<tr id="row6335827194615"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p123361127134615"><a name="p123361127134615"></a><a name="p123361127134615"></a>torch.nn.SiLU</p>
<p id="p325154614717"><a name="p325154614717"></a><a name="p325154614717"></a>torch.nn.functional.silu</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p13366273469"><a name="p13366273469"></a><a name="p13366273469"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把silu的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p153369273465"><a name="p153369273465"></a><a name="p153369273465"></a>-</p>
</td>
</tr>
<tr id="row12777172317466"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p977812314462"><a name="p977812314462"></a><a name="p977812314462"></a>torch.nn.Mish</p>
<p id="p84971413154617"><a name="p84971413154617"></a><a name="p84971413154617"></a>torch.nn.functional.mish</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p1477817235464"><a name="p1477817235464"></a><a name="p1477817235464"></a>作为激活函数默认不量化，如有需要可在量化配置文件中手动把mish的量化开关打开</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p15778823134616"><a name="p15778823134616"></a><a name="p15778823134616"></a>-</p>
</td>
</tr>
<tr id="row7167431136"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p16164433316"><a name="p16164433316"></a><a name="p16164433316"></a>torch.nn.BatchNorm2d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p51624320315"><a name="p51624320315"></a><a name="p51624320315"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p916194317310"><a name="p916194317310"></a><a name="p916194317310"></a>-</p>
</td>
</tr>
<tr id="row2047814393018"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p141316485308"><a name="p141316485308"></a><a name="p141316485308"></a>torch.nn.SyncBatchNorm2d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p0479543193011"><a name="p0479543193011"></a><a name="p0479543193011"></a>不和Conv融合时，会单独做激活量化</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p94798438309"><a name="p94798438309"></a><a name="p94798438309"></a>-</p>
</td>
</tr>
<tr id="row17600151032813"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p156001105288"><a name="p156001105288"></a><a name="p156001105288"></a>torch.nn.InstanceNorm2d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p11600101062810"><a name="p11600101062810"></a><a name="p11600101062810"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p9600610192819"><a name="p9600610192819"></a><a name="p9600610192819"></a>-</p>
</td>
</tr>
<tr id="row81111154282"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p1511215172816"><a name="p1511215172816"></a><a name="p1511215172816"></a>torch.nn.GroupNorm</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p811171516288"><a name="p811171516288"></a><a name="p811171516288"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p01141510283"><a name="p01141510283"></a><a name="p01141510283"></a>-</p>
</td>
</tr>
<tr id="row15963226114817"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p19542059135317"><a name="p19542059135317"></a><a name="p19542059135317"></a>torch.nn.InstanceNorm2d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="p162161336204813"><a name="p162161336204813"></a><a name="p162161336204813"></a>-</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="p15216936164819"><a name="p15216936164819"></a><a name="p15216936164819"></a>-</p>
</td>
</tr>
<tr id="row270245221713"><td class="cellrowborder" rowspan="5" valign="top" width="11.16%" headers="mcps1.2.5.1.1 "><p id="p16318298182"><a name="p16318298182"></a><a name="p16318298182"></a>output层量化</p>
</td>
<td class="cellrowborder" valign="top" width="38.17%" headers="mcps1.2.5.1.2 "><p id="p1069011358194"><a name="p1069011358194"></a><a name="p1069011358194"></a>torch.nn.Flatten</p>
<p id="p0703125281718"><a name="p0703125281718"></a><a name="p0703125281718"></a>torch.flatten</p>
<p id="p1490413711914"><a name="p1490413711914"></a><a name="p1490413711914"></a>Tensor.flatten</p>
</td>
<td class="cellrowborder" rowspan="5" valign="top" width="23.79%" headers="mcps1.2.5.1.3 "><p id="p879720377215"><a name="p879720377215"></a><a name="p879720377215"></a>当模型尾层是这些算子时</p>
<a name="ul66881220171615"></a><a name="ul66881220171615"></a><ul id="ul66881220171615"><li>模型处于训练状态下，默认对模型输出层量化。</li><li>模型处于推理状态下，默认不量化输出层，如果量化可能存在精度掉点的情况。</li></ul>
</td>
<td class="cellrowborder" rowspan="5" valign="top" width="26.88%" headers="mcps1.2.5.1.4 "><p id="p386711331546"><a name="p386711331546"></a><a name="p386711331546"></a>仅Hi3516CV610支持output层量化。</p>
</td>
</tr>
<tr id="row787015621714"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p11870155615173"><a name="p11870155615173"></a><a name="p11870155615173"></a>torch.squeeze</p>
<p id="p103201423182016"><a name="p103201423182016"></a><a name="p103201423182016"></a>squeeze</p>
</td>
</tr>
<tr id="row035211012183"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p14352110171815"><a name="p14352110171815"></a><a name="p14352110171815"></a>torch.unsqueeze</p>
<p id="p646020419206"><a name="p646020419206"></a><a name="p646020419206"></a>unsqueeze</p>
</td>
</tr>
<tr id="row1783319331817"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p11542101182118"><a name="p11542101182118"></a><a name="p11542101182118"></a>torch.reshape</p>
<p id="p14833732187"><a name="p14833732187"></a><a name="p14833732187"></a>reshape</p>
</td>
</tr>
<tr id="row169791983186"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="p297988151814"><a name="p297988151814"></a><a name="p297988151814"></a>view</p>
</td>
</tr>
</tbody>
</table>

## 静态图简易量化配置功能说明<a name="ZH-CN_TOPIC_0000001515178017"></a>

1.  静态图简易量化配置功能支持用户通过自定义yaml格式文件生成量化配置，提供简易量化配置yaml文件示例内容如下（用户可根据需求自定义修改）。

    ```
    # Layer name not to be quantized
    skip_layers: []
    
    # om.json generated from model convert for config calibration
    #
    om_config:
      mapping_file: "./om_json/resnet50.om.json"
    
    # default config
    common_config:
      {
        weight_quant_params:
          {
            quantizer: "ArqWeightFakeQuantize",
            quantizer_args:
              {
                observer: "ArqObserver",
                num_bits: 8,
              }
          },
        activation_quant_params:
          {
            quantizer: "UlqFakeQuantize",
            quantizer_args:
              {
                num_bits: 8,
                observer: "IFMRObserver",
              }
          }
      }
    
    
    # layer config user defined for overriding
    override_layer_configs:
      [
        {
          layer_name: "fc",
          weight_quant_params:
            {
              quantizer: "ArqWeightFakeQuantize",
              quantizer_args:
                {
                  observer: "ArqObserver",
                  num_bits: 8,
                  channel_wise: false
                }
            },
          activation_quant_params:
            {
              quantizer: "UlqFakeQuantize",
              quantizer_args:
                {
                  num_bits: 8,
                  observer: "IFMRObserver",
                }
            }
        },
        {
          # User-defined or third-party quantization algorithm
          layer_name: "conv1",
          weight_quant_params:
            {
              quantizer: "torch.quantization.FakeQuantize",
              quantizer_args:
                {
                  observer: "torch.quantization.PerChannelMinMaxObserver",
                  quant_min: -128,
                  quant_max: 127,
                  dtype: "torch.qint8",
                  qscheme: "torch.per_channel_symmetric",
                  reduce_range: false,
                  ch_axis: 0
                }
            },
          activation_quant_params:
            {
              quantizer: "torch.quantization.FakeQuantize",
              quantizer_args:
                {
                  observer: "torch.quantization.MovingAverageMinMaxObserver",
                  quant_min: -128,
                  quant_max: 127,
                  dtype: "torch.qint8",
                  qscheme: "torch.per_tensor_affine",
                  reduce_range: false
                }
            }
        }
      ]
    
    # layer config by types user defined for overriding
    override_layer_types:
      [
        {
          layer_type: "torch.nn.MaxPool2d",
          activation_quant_params:
            {
              quantizer: "LuqActivationFakeQuantize",
              quantizer_args:
                {
                  num_bits: 8,
                  observer: "LuqMseObserver"
                }
            }
        },
        {
          layer_type: ["torch.cat", "torch.nn.AvgPool2d"],
    
        }
      ]
    ```

    **表 1**  静态图简易量化配置参数说明

    <a name="table18859203810017"></a>
    <table><thead align="left"><tr id="row486014387015"><th class="cellrowborder" valign="top" width="18.63%" id="mcps1.2.6.1.1"><p id="p188602038709"><a name="p188602038709"></a><a name="p188602038709"></a>参数名</p>
    </th>
    <th class="cellrowborder" valign="top" width="10.38%" id="mcps1.2.6.1.2"><p id="p386010381502"><a name="p386010381502"></a><a name="p386010381502"></a>类型</p>
    </th>
    <th class="cellrowborder" valign="top" width="9.16%" id="mcps1.2.6.1.3"><p id="p19845538140"><a name="p19845538140"></a><a name="p19845538140"></a>是否必填</p>
    </th>
    <th class="cellrowborder" valign="top" width="22.15%" id="mcps1.2.6.1.4"><p id="p1586018384019"><a name="p1586018384019"></a><a name="p1586018384019"></a>字段</p>
    </th>
    <th class="cellrowborder" valign="top" width="39.68%" id="mcps1.2.6.1.5"><p id="p17860338104"><a name="p17860338104"></a><a name="p17860338104"></a>含义</p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="row5860173812015"><td class="cellrowborder" valign="top" width="18.63%" headers="mcps1.2.6.1.1 "><p id="p286012380010"><a name="p286012380010"></a><a name="p286012380010"></a>skip_layers</p>
    </td>
    <td class="cellrowborder" valign="top" width="10.38%" headers="mcps1.2.6.1.2 "><p id="p3860738906"><a name="p3860738906"></a><a name="p3860738906"></a>List&lt;String&gt;</p>
    </td>
    <td class="cellrowborder" valign="top" width="9.16%" headers="mcps1.2.6.1.3 "><p id="p38450387411"><a name="p38450387411"></a><a name="p38450387411"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.15%" headers="mcps1.2.6.1.4 "><p id="p1886020381703"><a name="p1886020381703"></a><a name="p1886020381703"></a>-</p>
    </td>
    <td class="cellrowborder" valign="top" width="39.68%" headers="mcps1.2.6.1.5 "><p id="p88601380015"><a name="p88601380015"></a><a name="p88601380015"></a>需要跳过量化的pytorch层名</p>
    </td>
    </tr>
    <tr id="row88602382018"><td class="cellrowborder" valign="top" width="18.63%" headers="mcps1.2.6.1.1 "><p id="p118600385010"><a name="p118600385010"></a><a name="p118600385010"></a>mapping_file</p>
    </td>
    <td class="cellrowborder" valign="top" width="10.38%" headers="mcps1.2.6.1.2 "><p id="p148601438704"><a name="p148601438704"></a><a name="p148601438704"></a>string</p>
    </td>
    <td class="cellrowborder" valign="top" width="9.16%" headers="mcps1.2.6.1.3 "><p id="p484633817418"><a name="p484633817418"></a><a name="p484633817418"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.15%" headers="mcps1.2.6.1.4 "><p id="p7860173812019"><a name="p7860173812019"></a><a name="p7860173812019"></a>-</p>
    </td>
    <td class="cellrowborder" valign="top" width="39.68%" headers="mcps1.2.6.1.5 "><p id="p32015181269"><a name="p32015181269"></a><a name="p32015181269"></a>Mindcmd工具一键比对功能，基于已生成的模型进行模型转换时会生成一个以.om.json为后缀的文件，其中包含各层输入的量化位宽等信息，一键比对指定--realquant参数，Mindcmd工具将该文件配置在mapping_file中，重新生成config.json，支持eltwise_add层的处理，支持torch.nn.Conv2d按输入和权重的输入通道做L0c的切分处理（仅Hi3516CV610支持）。</p>
    </td>
    </tr>
    <tr id="row16620194517598"><td class="cellrowborder" rowspan="3" valign="top" width="18.63%" headers="mcps1.2.6.1.1 "><p id="p824810322504"><a name="p824810322504"></a><a name="p824810322504"></a>common_config</p>
    </td>
    <td class="cellrowborder" valign="top" width="10.38%" headers="mcps1.2.6.1.2 "><p id="p146211945155912"><a name="p146211945155912"></a><a name="p146211945155912"></a>bool</p>
    </td>
    <td class="cellrowborder" valign="top" width="9.16%" headers="mcps1.2.6.1.3 "><p id="p1762134545916"><a name="p1762134545916"></a><a name="p1762134545916"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.15%" headers="mcps1.2.6.1.4 "><p id="p86211945175911"><a name="p86211945175911"></a><a name="p86211945175911"></a>quant_enable</p>
    </td>
    <td class="cellrowborder" valign="top" width="39.68%" headers="mcps1.2.6.1.5 "><a name="ul685335210497"></a><a name="ul685335210497"></a><ul id="ul685335210497"><li>取值为true时量化</li><li>取值为false时不量化</li><li>默认为true</li></ul>
    </td>
    </tr>
    <tr id="row78604381004"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p198601138603"><a name="p198601138603"></a><a name="p198601138603"></a>-</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p28461384419"><a name="p28461384419"></a><a name="p28461384419"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p1586053816018"><a name="p1586053816018"></a><a name="p1586053816018"></a>weight_quant_params</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p148605380020"><a name="p148605380020"></a><a name="p148605380020"></a>权重量化配置参数</p>
    </td>
    </tr>
    <tr id="row627510399714"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p1227533919717"><a name="p1227533919717"></a><a name="p1227533919717"></a>-</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p2027516394710"><a name="p2027516394710"></a><a name="p2027516394710"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p122751394710"><a name="p122751394710"></a><a name="p122751394710"></a>activation_quant_params</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p827523918713"><a name="p827523918713"></a><a name="p827523918713"></a>数据量化配置参数</p>
    </td>
    </tr>
    <tr id="row955835081211"><td class="cellrowborder" rowspan="2" valign="top" width="18.63%" headers="mcps1.2.6.1.1 "><p id="p75586503127"><a name="p75586503127"></a><a name="p75586503127"></a>weight_quant_params</p>
    </td>
    <td class="cellrowborder" valign="top" width="10.38%" headers="mcps1.2.6.1.2 "><p id="p65581250121219"><a name="p65581250121219"></a><a name="p65581250121219"></a>string</p>
    </td>
    <td class="cellrowborder" valign="top" width="9.16%" headers="mcps1.2.6.1.3 "><p id="p18558115010121"><a name="p18558115010121"></a><a name="p18558115010121"></a>required</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.15%" headers="mcps1.2.6.1.4 "><p id="p18558135020127"><a name="p18558135020127"></a><a name="p18558135020127"></a>quantizer</p>
    </td>
    <td class="cellrowborder" valign="top" width="39.68%" headers="mcps1.2.6.1.5 "><p id="p16558135061216"><a name="p16558135061216"></a><a name="p16558135061216"></a>权重量化算法类的包名</p>
    </td>
    </tr>
    <tr id="row964910342141"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p3650934121418"><a name="p3650934121418"></a><a name="p3650934121418"></a>-</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p1965093411411"><a name="p1965093411411"></a><a name="p1965093411411"></a>required</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p14650113461416"><a name="p14650113461416"></a><a name="p14650113461416"></a>quantizer_args</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p8650173410149"><a name="p8650173410149"></a><a name="p8650173410149"></a>算法类初始化的属性（支持即时注册，存在扩展）</p>
    </td>
    </tr>
    <tr id="row3225124131317"><td class="cellrowborder" rowspan="2" valign="top" width="18.63%" headers="mcps1.2.6.1.1 "><p id="p15225448133"><a name="p15225448133"></a><a name="p15225448133"></a>activation_quant_params</p>
    </td>
    <td class="cellrowborder" valign="top" width="10.38%" headers="mcps1.2.6.1.2 "><p id="p182253415138"><a name="p182253415138"></a><a name="p182253415138"></a>string</p>
    </td>
    <td class="cellrowborder" valign="top" width="9.16%" headers="mcps1.2.6.1.3 "><p id="p102251431318"><a name="p102251431318"></a><a name="p102251431318"></a>required</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.15%" headers="mcps1.2.6.1.4 "><p id="p822574121315"><a name="p822574121315"></a><a name="p822574121315"></a>quantizer</p>
    </td>
    <td class="cellrowborder" valign="top" width="39.68%" headers="mcps1.2.6.1.5 "><p id="p946421663113"><a name="p946421663113"></a><a name="p946421663113"></a>数据量化算法类的包名</p>
    </td>
    </tr>
    <tr id="row17149423151516"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p17150523171512"><a name="p17150523171512"></a><a name="p17150523171512"></a>-</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p715016233156"><a name="p715016233156"></a><a name="p715016233156"></a>required</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p171501123171515"><a name="p171501123171515"></a><a name="p171501123171515"></a>quantizer_args</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p515082314159"><a name="p515082314159"></a><a name="p515082314159"></a>算法类初始化的属性（支持即时注册，存在扩展）</p>
    </td>
    </tr>
    <tr id="row0307133417377"><td class="cellrowborder" valign="top" width="18.63%" headers="mcps1.2.6.1.1 "><p id="p030753413378"><a name="p030753413378"></a><a name="p030753413378"></a>hardware_aware_params</p>
    </td>
    <td class="cellrowborder" valign="top" width="10.38%" headers="mcps1.2.6.1.2 "><p id="p17307183416375"><a name="p17307183416375"></a><a name="p17307183416375"></a>List&lt;int&gt;</p>
    </td>
    <td class="cellrowborder" valign="top" width="9.16%" headers="mcps1.2.6.1.3 "><p id="p16307193483714"><a name="p16307193483714"></a><a name="p16307193483714"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.15%" headers="mcps1.2.6.1.4 "><p id="p230743433710"><a name="p230743433710"></a><a name="p230743433710"></a>in_channel_split_stride</p>
    </td>
    <td class="cellrowborder" valign="top" width="39.68%" headers="mcps1.2.6.1.5 "><p id="p02825104412"><a name="p02825104412"></a><a name="p02825104412"></a>从mapping_file中解析出来的L0c切分步长，该参数不存在时默认不切分。l0c切分主要应用于精度要求较高的像素级网络，做了L0c切分的算子的realquant和仿真的余弦相似度为1和最大绝对误差为0时，达到比特一致。当前仅支持torch.nn.Conv2d算子。</p>
    </td>
    </tr>
    <tr id="row76715504162"><td class="cellrowborder" rowspan="3" valign="top" width="18.63%" headers="mcps1.2.6.1.1 "><p id="p06716502162"><a name="p06716502162"></a><a name="p06716502162"></a>quantizer_args</p>
    </td>
    <td class="cellrowborder" valign="top" width="10.38%" headers="mcps1.2.6.1.2 "><p id="p16681050131620"><a name="p16681050131620"></a><a name="p16681050131620"></a>string</p>
    </td>
    <td class="cellrowborder" valign="top" width="9.16%" headers="mcps1.2.6.1.3 "><p id="p136855041612"><a name="p136855041612"></a><a name="p136855041612"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.15%" headers="mcps1.2.6.1.4 "><p id="p116845015165"><a name="p116845015165"></a><a name="p116845015165"></a>observer</p>
    </td>
    <td class="cellrowborder" valign="top" width="39.68%" headers="mcps1.2.6.1.5 "><p id="p96855019168"><a name="p96855019168"></a><a name="p96855019168"></a>observer对应量化过程中的calibration场景，其对应不同类型的算法，算法详情参见<a href="#ZH-CN_TOPIC_0000001454322764">observer算法</a>。</p>
    </td>
    </tr>
    <tr id="row351716333205"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p4518633112015"><a name="p4518633112015"></a><a name="p4518633112015"></a>bool</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p16518183392015"><a name="p16518183392015"></a><a name="p16518183392015"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p451873319204"><a name="p451873319204"></a><a name="p451873319204"></a>channel_wise</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><a name="ul5677155955818"></a><a name="ul5677155955818"></a><ul id="ul5677155955818"><li>取值为true时，每个channel独立量化，量化因子不同。</li><li>取值为false时，所有channel同时量化，共享同一个量化因子。</li></ul>
    </td>
    </tr>
    <tr id="row1454618166179"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p35566459271"><a name="p35566459271"></a><a name="p35566459271"></a>int</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p1554641615175"><a name="p1554641615175"></a><a name="p1554641615175"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p6546131611173"><a name="p6546131611173"></a><a name="p6546131611173"></a>num_bits</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.4 "><p id="p1654631621712"><a name="p1654631621712"></a><a name="p1654631621712"></a>量化位宽</p>
    </td>
    </tr>
    <tr id="row054412761812"><td class="cellrowborder" rowspan="4" valign="top" width="18.63%" headers="mcps1.2.6.1.1 "><p id="p454513751818"><a name="p454513751818"></a><a name="p454513751818"></a>override_layer_configs</p>
    </td>
    <td class="cellrowborder" rowspan="4" valign="top" width="10.38%" headers="mcps1.2.6.1.2 "><p id="p754557191810"><a name="p754557191810"></a><a name="p754557191810"></a>List</p>
    </td>
    <td class="cellrowborder" valign="top" width="9.16%" headers="mcps1.2.6.1.3 "><p id="p15545278185"><a name="p15545278185"></a><a name="p15545278185"></a>required</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.15%" headers="mcps1.2.6.1.4 "><p id="p554510771811"><a name="p554510771811"></a><a name="p554510771811"></a>layer_name</p>
    </td>
    <td class="cellrowborder" valign="top" width="39.68%" headers="mcps1.2.6.1.5 "><p id="p7545167161810"><a name="p7545167161810"></a><a name="p7545167161810"></a>需要覆盖自定义量化配置的层名</p>
    </td>
    </tr>
    <tr id="row153271233713"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p9328733011"><a name="p9328733011"></a><a name="p9328733011"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p332893320120"><a name="p332893320120"></a><a name="p332893320120"></a>quant_enable</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><a name="ul1945143181018"></a><a name="ul1945143181018"></a><ul id="ul1945143181018"><li>取值为true时量化</li><li>取值为false时不量化</li><li>默认为true</li></ul>
    </td>
    </tr>
    <tr id="row1980613458197"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p1807124541918"><a name="p1807124541918"></a><a name="p1807124541918"></a>-</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p0807945181912"><a name="p0807945181912"></a><a name="p0807945181912"></a>activation_quant_params</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p380714517192"><a name="p380714517192"></a><a name="p380714517192"></a>数据量化配置参数</p>
    </td>
    </tr>
    <tr id="row1293110416201"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p1393112472020"><a name="p1393112472020"></a><a name="p1393112472020"></a>-</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p8931104162015"><a name="p8931104162015"></a><a name="p8931104162015"></a>weight_quant_params</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p1594218818332"><a name="p1594218818332"></a><a name="p1594218818332"></a>权重量化配置参数</p>
    </td>
    </tr>
    <tr id="row6169112312110"><td class="cellrowborder" rowspan="4" valign="top" width="18.63%" headers="mcps1.2.6.1.1 "><p id="p131692239211"><a name="p131692239211"></a><a name="p131692239211"></a>override_layer_types</p>
    </td>
    <td class="cellrowborder" rowspan="4" valign="top" width="10.38%" headers="mcps1.2.6.1.2 "><p id="p8169023152113"><a name="p8169023152113"></a><a name="p8169023152113"></a>List</p>
    </td>
    <td class="cellrowborder" valign="top" width="9.16%" headers="mcps1.2.6.1.3 "><p id="p11696238216"><a name="p11696238216"></a><a name="p11696238216"></a>required</p>
    </td>
    <td class="cellrowborder" valign="top" width="22.15%" headers="mcps1.2.6.1.4 "><p id="p14169102313215"><a name="p14169102313215"></a><a name="p14169102313215"></a>layer_type</p>
    </td>
    <td class="cellrowborder" valign="top" width="39.68%" headers="mcps1.2.6.1.5 "><p id="p6953185423216"><a name="p6953185423216"></a><a name="p6953185423216"></a>需要覆盖自定义量化配置的层类型</p>
    </td>
    </tr>
    <tr id="row168802522118"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p11880852115"><a name="p11880852115"></a><a name="p11880852115"></a>optional</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p108807523114"><a name="p108807523114"></a><a name="p108807523114"></a>quant_enable</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><a name="ul20739530191018"></a><a name="ul20739530191018"></a><ul id="ul20739530191018"><li>取值为true时量化</li><li>取值为false时不量化</li><li>默认为true</li></ul>
    </td>
    </tr>
    <tr id="row1141574222116"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p5415134217216"><a name="p5415134217216"></a><a name="p5415134217216"></a>-</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p1415442172113"><a name="p1415442172113"></a><a name="p1415442172113"></a>activation_quant_params</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p541515421211"><a name="p541515421211"></a><a name="p541515421211"></a>数据量化配置参数</p>
    </td>
    </tr>
    <tr id="row1727313832120"><td class="cellrowborder" valign="top" headers="mcps1.2.6.1.1 "><p id="p14273738132119"><a name="p14273738132119"></a><a name="p14273738132119"></a>-</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.2 "><p id="p1273153842111"><a name="p1273153842111"></a><a name="p1273153842111"></a>weight_quant_params</p>
    </td>
    <td class="cellrowborder" valign="top" headers="mcps1.2.6.1.3 "><p id="p61325803310"><a name="p61325803310"></a><a name="p61325803310"></a>权重量化配置参数</p>
    </td>
    </tr>
    </tbody>
    </table>

2.  对于既有json格式的简易量化配置内容，为减少手动构造配置文件的工作量，可以通过yaml包的dump方法保存为yaml格式文件，供量化工具接口读取，示例如下：

    ```
    import yaml
    
    def trans():
        fx_quant = {
            "skip_layers": [],
            "override_layer_configs": [
                {
                    "layer_name": "fc",
                    "weight_quant_params": {
                        "quantizer": "ArqWeightFakeQuantize",
                        "quantizer_args": {
                            "observer": "ArqObserver",
                            "num_bits": 8,
                            "channel_wise": False
                        }
                    },
                     "activation_quant_params": {
                         "quantizer": "UlqFakeQuantize",
                        "quantizer_args": {
                            "observer": "IFMRObserver",
                             "num_bits": 12
                        }
                    }
                }
            ]
        }
    with open('./test.yaml', 'w', encoding="utf-8") as f:
        yaml.dump(fx_quant, f, sort_keys=False)
    
    if __name__=='__main__':
        trans()
    ```

    保存得到yaml格式简易量化配置文件内容如下：

    ```
    skip_layers: []
    override_layer_configs:
    - layer_name: fc
      weight_quant_params:
        quantizer: ArqWeightFakeQuantize
        quantizer_args:
          observer: ArqObserver
          num_bits: 8
          channel_wise: false
      activation_quant_params:
        quantizer: UlqFakeQuantize
        quantizer_args:
          observer: IFMRObserver
          num_bits: 12
    ```

3.  Linear算子和matmul做perchannel量化简易量化配置示例：

    ```
    override_layer_types:
      [
        {
          'layer_type': [ "torch.nn.Linear" ],
          'weight_quant_params':
            {
              'quantizer_args':
                {
                  "channel_wise": true
                }
            },
        },
        {
          'layer_type': [ "torch.matmul", "matmul", "operator.matmul" ],
          'weight_quant_params':
            {
              'quantizer_args':
                {
                  "channel_wise": true  # 当matmul第二路为离线输入时，才会做perchannel量化，否则还是pertensor量化。
                }
            },
        },
      ]
    
    override_layer_configs:
      [
        {
          layer_name: "fc1",
          weight_quant_params:
            {
              quantizer_args:
                {
                  channel_wise: true
                }
            },
        },
        {
          layer_name: "matmul_1",
          weight_quant_params:
            {
              quantizer_args:
                {
                  channel_wise: true 
                }
            },
        }
      ]
    ```

## cube only 量化<a name="ZH-CN_TOPIC_0000002009421384"></a>

仅量化CUBE算子（Conv2d、ConvTranspose2d、Linear、matmul和pooling系列算子），可以减少量化误差，但性能会相应降低，带宽会相应提高，推荐在全网8bit PTQ量化误差较大时使用。

1. cube\_only\_8bit.yaml，cube only 8bit量化配置。

```
common_config: # 全局量化算法配置
  quant_enable: false  # 是否量化
  weight_quant_params:  # 权重量化配置参数
    quantizer: ArqWeightFakeQuantize  # 权重量化算法
  activation_quant_params:  # 数据量化配置参数
    quantizer: UlqFakeQuantize  # 数据量化算法
override_layer_types:  # 根据算子类型设置量化算法
- layer_type:  # cube算子
  - torch.nn.Conv2d
  - torch.nn.ConvTranspose2d
  weight_quant_params:
    quantizer: ArqWeightFakeQuantize
    quantizer_args:  # 权重量化算法参数
      observer: ArqObserver  # 权重校准算法
      num_bits: 8  # 量化位宽
  activation_quant_params:  
    quantizer: UlqFakeQuantize  # 数据量化算法
    quantizer_args:  # 数据量化算法参数
      observer: IFMRObserver  # 数据校准算法
      num_bits: 8  # 位宽
- layer_type:  # cube算子
  - torch.nn.Linear
  weight_quant_params:
    quantizer: ArqWeightFakeQuantize
    quantizer_args:  # 权重量化算法参数
      observer: ArqObserver  # 权重校准算法
      num_bits: 8  # 量化位宽
  activation_quant_params:  
    quantizer_args:  # 数据量化算法参数
      observer: IFMRObserver  # 数据校准算法
      num_bits: 8  # 位宽
- layer_type:  # matmul算子
  - torch.matmul
  - operator.matmul
  - matmul
  activation_quant_params:
  - quantizer: LuqActivationFakeQuantize
    quantizer_args:
      observer: IFMRObserver
      num_bits: 8
      batch_num: 1
      qscheme: symmetric  # 对称量化
      with_offset: false  # 对称量化
  - quantizer: LuqActivationFakeQuantize
    quantizer_args:
      observer: IFMRObserver
      num_bits: 8  # matmul算子的第二路默认为权重，不支持高精。
      batch_num: 1
      qscheme: symmetric
      with_offset: false
- layer_type:  # pooling算子
  - torch.nn.MaxPool2d
  - torch.nn.AdaptiveMaxPool2d
  - torch.nn.functional.max_pool2d
  - torch.nn.functional.max_pool2d_with_indices
  - torch.nn.functional.adaptive_max_pool2d
  - torch.nn.functional.adaptive_max_pool2d_with_indices
  - torch.nn.functional.adaptive_avg_pool2d
  - torch.nn.AdaptiveAvgPool2d
  - torch.nn.AvgPool2d
  - torch.nn.functional.avg_pool2d
  activation_quant_params:
    quantizer: UlqFakeQuantize
    quantizer_args:
      observer: IFMRObserver
      num_bits: 8
override_layer_configs: # 指定算子名设置量化配置参数
- layer_name: []
  weight_quant_params:
    quantizer: ArqWeightFakeQuantize
    quantizer_args:
      observer: ArqObserver
      num_bits: 8  # 权重仅支持4和8bit量化
      channel_wise: true  # True：perchannel量化，False：pertensor量化
      eps: 0.000000119209290  # 权重scale的最小截断值，当bias大于6.4031265时，自动增大eps为0.00000763312164，防止bias溢出。
  activation_quant_params:
    quantizer: UlqFakeQuantize
    quantizer_args:
      num_bits: 16  # 高精[9-16], 对应芯片中类型S16
      observer: IFMRObserver
# skip_layers:  # 指定算子名跳过量化，算子名可在deploy.onnx、quant.json、float.svg和quant.svg中找到。
#  - add
#  - add_1

```

2.  cube\_only\_12bit.yaml，cube only 12bit量化配置。

```
common_config: # 全局量化算法配置
  quant_enable: false  # 是否量化
  weight_quant_params:  # 权重量化配置参数
    quantizer: ArqWeightFakeQuantize  # 权重量化算法
  activation_quant_params:  # 数据量化配置参数
    quantizer: UlqFakeQuantize  # 数据量化算法
override_layer_types:  # 根据算子类型设置量化算法
- layer_type:  # cube算子
  - torch.nn.Conv2d
  - torch.nn.ConvTranspose2d
  weight_quant_params:
    quantizer: ArqWeightFakeQuantize
    quantizer_args:  # 权重量化算法参数
      observer: ArqObserver  # 权重校准算法
      num_bits: 8  # 量化位宽
  activation_quant_params:  
    quantizer: UlqFakeQuantize  # 数据量化算法
    quantizer_args:  # 数据量化算法参数
      observer: IFMRObserver  # 数据校准算法
      num_bits: 12  # 位宽
- layer_type:  # cube算子
  - torch.nn.Linear
  weight_quant_params:
    quantizer: ArqWeightFakeQuantize
    quantizer_args:  # 权重量化算法参数
      observer: ArqObserver  # 权重校准算法
      num_bits: 8  # 量化位宽
  activation_quant_params:  
    quantizer_args:  # 数据量化算法参数
      observer: IFMRObserver  # 数据校准算法
      num_bits: 12  # 位宽
- layer_type:  # matmul算子
  - torch.matmul
  - operator.matmul
  - matmul
  activation_quant_params:
  - quantizer: LuqActivationFakeQuantize
    quantizer_args:
      observer: IFMRObserver
      num_bits: 12
      batch_num: 1
      qscheme: symmetric  # 对称量化
      with_offset: false  # 对称量化
  - quantizer: LuqActivationFakeQuantize
    quantizer_args:
      observer: IFMRObserver
      num_bits: 8  # matmul算子的第二路默认为权重，不支持高精。
      batch_num: 1
      qscheme: symmetric
      with_offset: false
- layer_type:  # pooling算子
  - torch.nn.MaxPool2d
  - torch.nn.AdaptiveMaxPool2d
  - torch.nn.functional.max_pool2d
  - torch.nn.functional.max_pool2d_with_indices
  - torch.nn.functional.adaptive_max_pool2d
  - torch.nn.functional.adaptive_max_pool2d_with_indices
  - torch.nn.functional.adaptive_avg_pool2d
  - torch.nn.AdaptiveAvgPool2d
  - torch.nn.AvgPool2d
  - torch.nn.functional.avg_pool2d
  activation_quant_params:
    quantizer: UlqFakeQuantize
    quantizer_args:
      observer: IFMRObserver
      num_bits: 12
override_layer_configs: # 指定算子名设置量化配置参数
- layer_name: []
  weight_quant_params:
    quantizer: ArqWeightFakeQuantize
    quantizer_args:
      observer: ArqObserver
      num_bits: 8  # 权重仅支持4和8bit量化
      channel_wise: true  # True：perchannel量化，False：pertensor量化
      eps: 0.000000119209290  # 权重scale的最小截断值，当bias大于6.4031265时，自动增大eps为0.00000763312164，防止bias溢出。
  activation_quant_params:
    quantizer: UlqFakeQuantize
    quantizer_args:
      num_bits: 12  # 高精[9-16], 对应芯片中类型S16
      observer: IFMRObserver
# skip_layers:  # 指定算子名跳过量化，算子名可在deploy.onnx、quant.json、float.svg和quant.svg中找到。
#  - add
#  - add_1

```

使用方法：

-   通过mindcmd oneclick 指定命令行参数 --quant\_config cube\_only\_8bit.yaml。
-   通过create\_quant\_config\_fx函数传入参数config\_definition=r'cube\_only\_8bit.yaml'。

## 误差分析功能的使用介绍<a name="ZH-CN_TOPIC_0000002045410293"></a>

1.  使用mindcmd进行误差分析：

    示例：

    model.py  \# 模型所在python文件

    ```
    import torch
    
    class Model(torch.nn.Module):
        def __init__(self, *args, **kwargs):
            super().__init__()
            self.conv = torch.nn.Conv2d(3, 3, 1)
    
        def forward(self, x):
            x = self.conv(x)
            return x
    
    def load_pytorch_model():
        # 模型实例化，可以加载浮点权重、一些自定义处理等操作
        model = Model(args, kwargs)
        model.eval()
        ckpt = torch.load(r'ckpt.pt', map_location='cpu')
        model.load_state_dict(ckpt)
        return model
    ```

    mindcmd 一键比对：

    ```
    # 将上面的model.py所在文件夹路径设置为python的导包路径
    export PYTHONPATH=dirpath:$PYTHONPATH
    
    # 打开mindcmd.ini的IS_QUANT_ANALYSIS_OPEN
    mindcmd config -g is_quant_analysis_open=1
    注意：误差分析功能仅支持模型的输出的类型为List[torch.Tensor, torch.Tensor]、Tuple(torch.Tensor, torch.Tensor)和torch.Tensor, torch.Tensor
    
    # mindcmd 一键推理，更多参数请查阅《MindCmd 使用指南》一键推理章节
    mkdir ./save_dir
    mindcmd oneclick -k ./save_dir pytorch -m model.load_pytorch_model -w quant_model_ckpt.pt --quant_config quant_config.json --input_shape 1,3,64,64 -i input.npy --realquant
    # 执行完成之后，会在workspace中./*/output/latest_result/amct/pytorch/quant_analyzer生成三份分析报告
    # layerwise_analysis_report.html：分析网络中单独的量化层对网络输出的影响情况
    # graphwise_analysis_report.html：分析网络中的每层的fakequant和realquant输出分别对浮点的余弦相似度情况
    # statistic_analysis_report.html：统计每一层量化前后的输出以及权重的统计分布情况和可视化直方图
    # workspace中./*/output/latest_result/dump中有模型每一层输出的比对结果。
    
    ```

2.  手动调用amct误差分析接口：

    ```
    import torchvision
    
    model = torchvision.models.resnet50(pretrained=True)
    model.eval()
    # 加载已量化的模型
    quant_model = amct.restore_quant_model_fx('quant_config.json', model, "quant_model_ckpt.pt")
    
    # 1、可以对已量化的模型进行分析
    quant_analyzer = amct.QuantAnalyzer(quant_model, inputs, save_dir)
    quant_analyzer.analyze()
    
    # 2、可以对未量化的模型进行分析
    quant_analyzer = amct.QuantAnalyzer(model, inputs, save_dir)
    quant_analyzer.analyze()
    
    # 执行完成之后会在save_dir中生成分析报告，详细请参考“[量化误差分析](#ZH-CN_TOPIC_0000001847125189)”章节。
    ```

## 量化因子记录文件说明<a name="ZH-CN_TOPIC_0000001496709933"></a>

-   **[量化因子记录文件格式说明](#ZH-CN_TOPIC_0000001496829829)**  

-   **[量化因子说明](#ZH-CN_TOPIC_0000001496829825)**  

### 量化因子记录文件格式说明<a name="ZH-CN_TOPIC_0000001496829829"></a>

量化因子record文件格式，为基于protobuf协议的序列化数据结构文件，其对应的protobuf原型定义为（或查看_AMCT安装目录_/hotwheels/amct\_pytorch/proto/scale\_offset\_record\_pytorch.proto文件）：

```
syntax = "proto2";
package AMCTPytorchProto;
 
message ActivationQuantParam
{
    required float scale_d = 1;
    required int32 offset_d = 2;
    required int32 index = 3;
    optional int32 num_bits_d = 9;
}
 
message SingleLayerRecord {
    repeated ActivationQuantParam record_d = 1;
    repeated float scale_w = 3;
    repeated int32 offset_w = 4;
    repeated uint32 shift_bit = 5;
    optional int32 num_bits_w = 6;
    optional bool skip_fusion = 9 [default = false];
    repeated int32 params = 10;
    repeated float centroids = 11;
    optional float weight_clip_max = 12;
}
 
message MapFiledEntry {
    optional string key = 1;
    optional SingleLayerRecord value = 2;
}
 
message ScaleOffsetRecord {
    repeated MapFiledEntry record = 1;
```

```
}
```

参数说明如下：

<a name="table8491191213216"></a>
<table><thead align="left"><tr id="row13582141203213"><th class="cellrowborder" valign="top" width="16.33163316331633%" id="mcps1.1.6.1.1"><p id="p158251219327"><a name="p158251219327"></a><a name="p158251219327"></a>消息</p>
</th>
<th class="cellrowborder" valign="top" width="8.160816081608163%" id="mcps1.1.6.1.2"><p id="p1758211223216"><a name="p1758211223216"></a><a name="p1758211223216"></a>是否必填</p>
</th>
<th class="cellrowborder" valign="top" width="11.221122112211221%" id="mcps1.1.6.1.3"><p id="p1258211128328"><a name="p1258211128328"></a><a name="p1258211128328"></a>类型</p>
</th>
<th class="cellrowborder" valign="top" width="12.241224122412241%" id="mcps1.1.6.1.4"><p id="p205821212183213"><a name="p205821212183213"></a><a name="p205821212183213"></a>字段</p>
</th>
<th class="cellrowborder" valign="top" width="52.04520452045204%" id="mcps1.1.6.1.5"><p id="p1158251263215"><a name="p1158251263215"></a><a name="p1158251263215"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row55821012173213"><td class="cellrowborder" rowspan="10" valign="top" width="16.33163316331633%" headers="mcps1.1.6.1.1 "><p id="p65821512113219"><a name="p65821512113219"></a><a name="p65821512113219"></a>SingleLayerRecord</p>
</td>
<td class="cellrowborder" valign="top" width="8.160816081608163%" headers="mcps1.1.6.1.2 "><p id="p85825124320"><a name="p85825124320"></a><a name="p85825124320"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.221122112211221%" headers="mcps1.1.6.1.3 "><p id="p758281253217"><a name="p758281253217"></a><a name="p758281253217"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="12.241224122412241%" headers="mcps1.1.6.1.4 "><p id="p15827128329"><a name="p15827128329"></a><a name="p15827128329"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="52.04520452045204%" headers="mcps1.1.6.1.5 "><p id="p6582151283212"><a name="p6582151283212"></a><a name="p6582151283212"></a>包含了量化层所需要的所有量化因子记录信息。</p>
</td>
</tr>
<tr id="row0582312153220"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p858251210323"><a name="p858251210323"></a><a name="p858251210323"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p16582141213328"><a name="p16582141213328"></a><a name="p16582141213328"></a>ActivationQuantParam</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p1758218124329"><a name="p1758218124329"></a><a name="p1758218124329"></a>record_d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p25821712103219"><a name="p25821712103219"></a><a name="p25821712103219"></a>数据量化因子</p>
</td>
</tr>
<tr id="row758213127327"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p1258331223220"><a name="p1258331223220"></a><a name="p1258331223220"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p125831912153212"><a name="p125831912153212"></a><a name="p125831912153212"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p858311293213"><a name="p858311293213"></a><a name="p858311293213"></a>scale_w</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p15583412173210"><a name="p15583412173210"></a><a name="p15583412173210"></a>权重量化scale因子，支持标量（对当前层的权重进行统一量化），向量（对当前层的权重按channel_wise方式进行量化）两种模式，仅支持Conv2d类型进行channel_wise量化模式。</p>
</td>
</tr>
<tr id="row7583111210323"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p1558361217327"><a name="p1558361217327"></a><a name="p1558361217327"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p1458341203212"><a name="p1458341203212"></a><a name="p1458341203212"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p65831912163211"><a name="p65831912163211"></a><a name="p65831912163211"></a>offset_w</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p195837122321"><a name="p195837122321"></a><a name="p195837122321"></a>权重量化offset因子，同scale_w一样支持标量和向量两种模式，且需要同scale_w维度一致，当前不支持权重带offset量化模式，offset_w仅支持0。</p>
</td>
</tr>
<tr id="row1858311253220"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p18583191253216"><a name="p18583191253216"></a><a name="p18583191253216"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p2583212123213"><a name="p2583212123213"></a><a name="p2583212123213"></a>uint32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p20583212153220"><a name="p20583212153220"></a><a name="p20583212153220"></a>shift_bit</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p858310125324"><a name="p858310125324"></a><a name="p858310125324"></a>移位因子</p>
</td>
</tr>
<tr id="row2058311293213"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p1458314123322"><a name="p1458314123322"></a><a name="p1458314123322"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p35831312113218"><a name="p35831312113218"></a><a name="p35831312113218"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p5583101216326"><a name="p5583101216326"></a><a name="p5583101216326"></a>num_bits_w</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p205839124321"><a name="p205839124321"></a><a name="p205839124321"></a>权重量化位宽</p>
</td>
</tr>
<tr id="row95831212153213"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p1758331212329"><a name="p1758331212329"></a><a name="p1758331212329"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p158351273217"><a name="p158351273217"></a><a name="p158351273217"></a>bool</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p35838123326"><a name="p35838123326"></a><a name="p35838123326"></a>skip_fusion</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p85837124321"><a name="p85837124321"></a><a name="p85837124321"></a>配置当前层是否要跳过Conv+BN融合，默认为false，即当前层要做上述融合。</p>
</td>
</tr>
<tr id="row11583151218322"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p858315121321"><a name="p858315121321"></a><a name="p858315121321"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p958311220327"><a name="p958311220327"></a><a name="p958311220327"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p158314121321"><a name="p158314121321"></a><a name="p158314121321"></a>params</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p35835123326"><a name="p35835123326"></a><a name="p35835123326"></a>量化参数</p>
</td>
</tr>
<tr id="row25831812193212"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p1758321263211"><a name="p1758321263211"></a><a name="p1758321263211"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p11583312183217"><a name="p11583312183217"></a><a name="p11583312183217"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p10583121233218"><a name="p10583121233218"></a><a name="p10583121233218"></a>centroids</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p0583131223216"><a name="p0583131223216"></a><a name="p0583131223216"></a>聚类中心</p>
</td>
</tr>
<tr id="row2583141213219"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p158351214329"><a name="p158351214329"></a><a name="p158351214329"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p65832128329"><a name="p65832128329"></a><a name="p65832128329"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p1158361273214"><a name="p1158361273214"></a><a name="p1158361273214"></a>weight_clip_max</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p4583161273219"><a name="p4583161273219"></a><a name="p4583161273219"></a>权重量化学习的最大值</p>
</td>
</tr>
<tr id="row7583191211324"><td class="cellrowborder" rowspan="2" valign="top" width="16.33163316331633%" headers="mcps1.1.6.1.1 "><p id="p185843125326"><a name="p185843125326"></a><a name="p185843125326"></a>ScaleOffsetRecord</p>
</td>
<td class="cellrowborder" valign="top" width="8.160816081608163%" headers="mcps1.1.6.1.2 "><p id="p45841612153210"><a name="p45841612153210"></a><a name="p45841612153210"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.221122112211221%" headers="mcps1.1.6.1.3 "><p id="p85842012173211"><a name="p85842012173211"></a><a name="p85842012173211"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="12.241224122412241%" headers="mcps1.1.6.1.4 "><p id="p1558481243212"><a name="p1558481243212"></a><a name="p1558481243212"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="52.04520452045204%" headers="mcps1.1.6.1.5 "><p id="p16584141243217"><a name="p16584141243217"></a><a name="p16584141243217"></a>map结构，为保证兼容性，采用离散的map结构。</p>
</td>
</tr>
<tr id="row85845122328"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p1758415124324"><a name="p1758415124324"></a><a name="p1758415124324"></a>repeated</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p6584812183210"><a name="p6584812183210"></a><a name="p6584812183210"></a>MapFiledEntry</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p12584812133218"><a name="p12584812133218"></a><a name="p12584812133218"></a>record</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p105841612123216"><a name="p105841612123216"></a><a name="p105841612123216"></a>每个record对应一个量化层的量化因子记录；record包括两个成员：</p>
<a name="ul16584171215326"></a><a name="ul16584171215326"></a><ul id="ul16584171215326"><li>key为所记录量化层的layer name。</li><li>value对应SingleLayerRecord定义的具体量化因子。</li></ul>
</td>
</tr>
<tr id="row1558451215324"><td class="cellrowborder" rowspan="2" valign="top" width="16.33163316331633%" headers="mcps1.1.6.1.1 "><p id="p12584012173212"><a name="p12584012173212"></a><a name="p12584012173212"></a>MapFiledEntry</p>
</td>
<td class="cellrowborder" valign="top" width="8.160816081608163%" headers="mcps1.1.6.1.2 "><p id="p175849125324"><a name="p175849125324"></a><a name="p175849125324"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" width="11.221122112211221%" headers="mcps1.1.6.1.3 "><p id="p25840128322"><a name="p25840128322"></a><a name="p25840128322"></a>string</p>
</td>
<td class="cellrowborder" valign="top" width="12.241224122412241%" headers="mcps1.1.6.1.4 "><p id="p3584141212329"><a name="p3584141212329"></a><a name="p3584141212329"></a>key</p>
</td>
<td class="cellrowborder" valign="top" width="52.04520452045204%" headers="mcps1.1.6.1.5 "><p id="p45847128320"><a name="p45847128320"></a><a name="p45847128320"></a>层名。</p>
</td>
</tr>
<tr id="row258451211323"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p10584161216329"><a name="p10584161216329"></a><a name="p10584161216329"></a>optional</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p17584612183214"><a name="p17584612183214"></a><a name="p17584612183214"></a>SingleLayerRecord</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p17584912173217"><a name="p17584912173217"></a><a name="p17584912173217"></a>value</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p115844128326"><a name="p115844128326"></a><a name="p115844128326"></a>量化因子配置。</p>
</td>
</tr>
<tr id="row11584012133210"><td class="cellrowborder" rowspan="5" valign="top" width="16.33163316331633%" headers="mcps1.1.6.1.1 "><p id="p18584312173212"><a name="p18584312173212"></a><a name="p18584312173212"></a>ActivationQuantParam</p>
</td>
<td class="cellrowborder" valign="top" width="8.160816081608163%" headers="mcps1.1.6.1.2 "><p id="p1958401219327"><a name="p1958401219327"></a><a name="p1958401219327"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="11.221122112211221%" headers="mcps1.1.6.1.3 "><p id="p558551210321"><a name="p558551210321"></a><a name="p558551210321"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="12.241224122412241%" headers="mcps1.1.6.1.4 "><p id="p15851912133212"><a name="p15851912133212"></a><a name="p15851912133212"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="52.04520452045204%" headers="mcps1.1.6.1.5 "><p id="p155851712153214"><a name="p155851712153214"></a><a name="p155851712153214"></a>数据量化因子</p>
</td>
</tr>
<tr id="row6585512173215"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p858541220326"><a name="p858541220326"></a><a name="p858541220326"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p558521263215"><a name="p558521263215"></a><a name="p558521263215"></a>float</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p758551218326"><a name="p758551218326"></a><a name="p758551218326"></a>scale_d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p8585181213213"><a name="p8585181213213"></a><a name="p8585181213213"></a>数据量化scale因子，仅支持对数据进行统一量化。</p>
</td>
</tr>
<tr id="row1458541212328"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p4585012143211"><a name="p4585012143211"></a><a name="p4585012143211"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p1658581217327"><a name="p1658581217327"></a><a name="p1658581217327"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p258551216328"><a name="p258551216328"></a><a name="p258551216328"></a>offset_d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p105851412153217"><a name="p105851412153217"></a><a name="p105851412153217"></a>数据量化offset因子，仅支持对数据进行统一量化。</p>
</td>
</tr>
<tr id="row9585612123218"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p14585712203216"><a name="p14585712203216"></a><a name="p14585712203216"></a>required</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p05851612163220"><a name="p05851612163220"></a><a name="p05851612163220"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p12585141216322"><a name="p12585141216322"></a><a name="p12585141216322"></a>index</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p1258531213219"><a name="p1258531213219"></a><a name="p1258531213219"></a>记录第几路输入</p>
</td>
</tr>
<tr id="row7585012173210"><td class="cellrowborder" valign="top" headers="mcps1.1.6.1.1 "><p id="p1758531223213"><a name="p1758531223213"></a><a name="p1758531223213"></a>optinal</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.2 "><p id="p95869124326"><a name="p95869124326"></a><a name="p95869124326"></a>int32</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.3 "><p id="p1258616127323"><a name="p1258616127323"></a><a name="p1258616127323"></a>num_bits_d</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.6.1.4 "><p id="p15586191211321"><a name="p15586191211321"></a><a name="p15586191211321"></a>数据量化位宽</p>
</td>
</tr>
</tbody>
</table>

**对于optional字段，由于protobuf协议未对重复出现的值报错，而是采用覆盖处理，因此出现重复配置的optional字段内容时会默认保留最后一次配置的值，需要用户自己保证文件的正确性**。

对于一般量化层需要配置包含scale\_d、offset\_d、scale\_w、offset\_w、shift\_bit参数，量化因子record文件格式参考示例如下：

```
record { 
  key: "conv1" 
  value { 
    scale_d: 0.0798481479 
    offset_d: 1 
    scale_w: 0.00297622895 
    offset_w: 0 
    shift_bit: 1 
    skip_fusion: true 
  } 
} 
record { 
  key: "fc"
  value {
    record_d {
      scale_d: 0.016266866
      offset_d: -128
      index: 0
      num_bits_d: 8
    }
    scale_w: 0.00089841383
    offset_w: 0
    num_bits_w: 4
    params: -85
    params: -59
    params: -45
    centroids: -0.65496659
    centroids: -0.45462388
    centroids: -0.34674704
    weight_clip_max: 3.6236975
```

```
   }
 }
```

### 量化因子说明<a name="ZH-CN_TOPIC_0000001496829825"></a>

对于量化层数据和权重分别需要提供量化因子scale（浮点数的缩放因子），offset（偏移量）两项，AMCT采用的是统一的量化数据格式，参考如下，其应用表达式为：

![](figures/zh-cn_formulaimage_0000001496829881.png)

支持的取值范围为：

![](figures/zh-cn_formulaimage_0000001496950089.png)

![](figures/zh-cn_formulaimage_0000001496550549.png)

量化通常分为对称量化算法、非对称量化算法两类：

1.  对称量化算法原理：

    原始高精度数据和量化后int8数据的转换为：![](figures/zh-cn_formulaimage_0000001496829889.png)，其中scale是float32的浮点数，为了能够表示正负数，![](figures/zh-cn_formulaimage_0000001496950081.png)采用signed int8的数据类型，通过原始高精度数据转换到int8数据的操作如下，其中round为取整函数，量化算法需要确定的数值即为常数scale：

    ![](figures/zh-cn_formulaimage_0000001447150022.png)

    对权值和数据的量化可以归结为寻找scale的过程，由于![](figures/zh-cn_formulaimage_0000001496829897.png)为有符号数，要保证正负数值表示范围的对称性，因此对所有数据首先进行取绝对值的操作，使待量化数据的范围变换为![](figures/zh-cn_formulaimage_0000001496950073.png)，再来确定_scale_。由于INT8在正数范围内能表示的数值范围为\[0,127\]，因此_scale_可以通过如下方式计算得到：

    ![](figures/zh-cn_formulaimage_0000001496550561.png)

    确定了_scale_之后，INT8数据对应的表示范围为![](figures/zh-cn_formulaimage_0000001496950077.png)，量化操作即为对量化数据以![](figures/zh-cn_formulaimage_0000001447150010.png)进行饱和，即超过范围的数据饱和到边界值，然后进行公式所示量化操作即可。

2.  非对称量化算法原理：

    与对称量化算法主要区别在于数据转换的方式不同，如下，同样需要确定_scale_与_offset_这两个常数。

    ![](figures/zh-cn_formulaimage_0000001447150026.png)

    确定后通过原始高精度数据计算得到UINT8数据的转换，即为如下公式所示：

    ![](figures/zh-cn_formulaimage_0000001496550553.png)

    其中，scale是FP32浮点数，![](figures/zh-cn_image_0000001446990046.png)为unsigned INT8定点数，offset是INT8定点数。其表示的数据范围为![](figures/zh-cn_formulaimage_0000001447150018.png)。若待量化数据的取值范围为![](figures/zh-cn_formulaimage_0000001496829885.png)，则scale和offset的计算方式如下：

    ![](figures/zh-cn_formulaimage_0000001496950085.png)，![](figures/zh-cn_formulaimage_0000001446670186.png)

    量化数据格式统一：通过将非对称量化公式进行简单的数据变换，可以使得量化后的数据与对称量化算法在数据格式上保持一致，均为int格式。具体变换过程如下：

    以int8量化为例进行说明，公式符号与之前保持一致，输入原始高精度浮点数据为![](figures/zh-cn_formulaimage_0000001496829893.png)，原始量化后的定点数为![](figures/zh-cn_formulaimage_0000001496950069.png)，量化scale，原始量化![](figures/zh-cn_formulaimage_0000001496550545.png)（算法要求强制过零点，否则可能会出现精度问题），原始量化的计算原理公式如下：

    ![](figures/zh-cn_formulaimage_0000001496550557.png)

    其中![](figures/zh-cn_formulaimage_0000001447150030.png)。通过上述变换，可以将量化数据也转成int8格式。确定scale和变换后的offset'后，通过原始高精度浮点数据计算得到INT8数据的转换即为如下公式所示：

    ![](figures/zh-cn_formulaimage_0000001447150014.png)

## Hi3519DV500 安装Python3.7.5（Ubuntu）<a name="ZH-CN_TOPIC_0000001850029273"></a>

1.  检查系统是否安装python3.7.5开发环境。

    分别使用命令**python3.7.5 --version**、**python3.7 --version**、**pip3.7.5 --version、pip3.7 --version**检查是否已经安装，如果返回如下信息则说明已经安装，否则请参见下一步。

    ```
    Python 3.7.5 
    pip 19.2.3 from /usr/local/python3.7.5/lib/python3.7/site-packages/pip (python 3.7)
    ```

2.  安装python3.7.5依赖的包。

    ```
    sudo apt-get install -y make zlib1g zlib1g-dev build-essential libbz2-dev libsqlite3-dev libssl-dev libxslt1-dev libffi-dev openssl python3-tk
    ```

    libsqlite3-dev需要在python安装之前安装，如果用户操作系统已经安装python3.7.5环境，在此之后再安装libsqlite3-dev，则需要重新编译python环境。如果安装python3-tk失败，请参见[安装python3-tk时提示错误信息](#ZH-CN_TOPIC_0000001489659460)。

3.  安装python3.7.5。
    1.  使用wget下载python3.7.5源码包，可以下载到AMCT所在服务器任意目录，命令为：

        ```
        wget https://www.python.org/ftp/python/3.7.5/Python-3.7.5.tgz
        ```

    2.  进入下载后的目录，解压源码包，命令为：

        ```
        tar -zxvf Python-3.7.5.tgz
        ```

    3.  进入解压后的文件夹，执行配置、编译和安装命令：

        ```
        cd Python-3.7.5
        ./configure --prefix=/usr/local/python3.7.5 --enable-loadable-sqlite-extensions --enable-shared
        make
        sudo make install
        ```

        其中“--prefix”参数用于指定python安装路径，用户根据实际情况进行修改，“--enable-shared”参数用于编译出libpython3.7m.so.1.0动态库，“--enable-loadable-sqlite-extensions”参数用于加载sqlite-devel依赖。

        本手册以--prefix=/usr/local/python3.7.5路径为例进行说明。执行配置、编译和安装命令后，安装包在/usr/local/python3.7.5路径，libpython3.7m.so.1.0动态库在/usr/local/python3.7.5/lib/libpython3.7m.so.1.0路径。

    4.  执行如下命令设置软链接：

        ```
        sudo ln -s /usr/local/python3.7.5/bin/python3 /usr/local/python3.7.5/bin/python3.7.5
        sudo ln -s /usr/local/python3.7.5/bin/pip3 /usr/local/python3.7.5/bin/pip3.7.5
        ```

    5.  设置python3.7.5环境变量。
        -   如果python安装用户为root：

            该场景下AMCT使用root用户进行安装，请在当前终端窗口直接执行如下命令设置环境变量。

            ```
            #用于设置python3.7.5库文件路径
            export LD_LIBRARY_PATH=/usr/local/python3.7.5/lib:$LD_LIBRARY_PATH
            #如果用户环境存在多个python3版本，则指定使用python3.7.5版本
            export PATH=/usr/local/python3.7.5/bin:$PATH
            ```

            >![](public_sys-resources/icon-notice.gif) **须知：** 
            >运行用户是root，不建议修改.bashrc，否则可能会影响其它系统提供的python工具的使用，如果仍想使用系统默认工具，则请重新开启终端窗口。

    -   如果python安装用户为非root：

        该场景下AMCT使用非root用户进行安装，请以非root用户在任意目录下执行**vi \~/.bashrc**命令，打开**.bashrc**文件，在文件最后一行后面添加如下内容。

        ```
        #用于设置python3.7.5库文件路径
        export LD_LIBRARY_PATH=/usr/local/python3.7.5/lib:$LD_LIBRARY_PATH
        #如果用户环境存在多个python3版本，则指定使用python3.7.5版本
        export PATH=/usr/local/python3.7.5/bin:$PATH
        ```

        执行**:wq!**命令保存文件并退出，执行**source \~/.bashrc**命令使其立即生效。

1.  安装完成之后，执行如下命令查看安装版本，如果返回相关版本信息，则说明安装成功。

    ```
    python3.7.5 --version
    pip3.7.5  --version
    python3.7 --version
    pip3.7  --version
    ```

## Hi3516CV610 安装Python3.9.11（Ubuntu）<a name="ZH-CN_TOPIC_0000001803230470"></a>

1.  检查系统是否安装python3.9.11开发环境。

    分别使用命令**python3.9.11 --version**、**python3.9 --version**、**pip3.9.11 --version、pip3.9 --version**检查是否已经安装，如果返回如下信息则说明已经安装，否则请参见下一步。

    ```
    Python 3.9.11 
    Usage:
      pip3.9.11 <command> [options]
    ```

2.  安装python3.9.11依赖的包。

    ```
    sudo apt-get install -y build-essential  zlib1g-dev  libncurses5-dev  libgdbm-dev  libnss3-dev  libssl-dev  libreadline-dev  libffi-dev libbz2-dev
    ```

3.  安装python3.9.11。
    1.  使用wget下载python3.9.11源码包，可以下载到AMCT所在服务器任意目录，命令为：

        ```
        wget https://www.python.org/ftp/python/3.9.11/Python-3.9.11.tgz
        ```

    2.  进入下载后的目录，解压源码包，命令为：

        ```
        tar -zxvf Python-3.9.11.tgz 
        ```

    3.  进入解压后的文件夹，执行配置、编译和安装命令：

        ```
        cd Python-3.9.11
        ./configure --prefix=/usr/local/python3.9.11 --enable-optimizations --enable-shared
        make -j 4
        sudo make altinstall
        ```

        其中"--prefix": 参数用于指定python安装路径，用户根据实际情况进行修改，"enable-optimizations": 启用优化选项，提高 Python 执行效率，"--enable-share": 启用共享库编译选项，生成共享库文件。

    4.  执行如下命令设置软链接：

        ```
        sudo ln -s /usr/local/python3.9.11/bin/python3.9 /usr/local/python3.9.11/bin/python3.9.11
        sudo ln -s /usr/local/python3.9.11/bin/pip3.9 /usr/local/python3.9.11/bin/pip3.9.11
        ```

    5.  设置python3.9.11环境变量。
        -   如果python安装用户为root：

            该场景下AMCT使用root用户进行安装，请在当前终端窗口直接执行如下命令设置环境变量。

            ```
            #用于设置python3.9.11库文件路径
            export LD_LIBRARY_PATH=/usr/local/python3.9.11/lib:$LD_LIBRARY_PATH
            #如果用户环境存在多个python3版本，则指定使用python3.9.11版本
            export PATH=/usr/local/python3.9.11/bin:$PATH
            ```

            >![](public_sys-resources/icon-notice.gif) **须知：** 
            >如果运行用户是root，不建议修改.bashrc，否则可能会影响其它系统提供的python工具的使用，如果仍想使用系统默认工具，则请重新开启终端窗口。

        -   如果python安装用户为非root：

            该场景下AMCT使用非root用户进行安装，请以非root用户在任意目录下执行**vi \~/.bashrc**命令，打开**.bashrc**文件，在文件最后一行后面添加如下内容。

            ```
            #用于设置python3.9.11库文件路径
            export LD_LIBRARY_PATH=/usr/local/python3.9.11/lib:$LD_LIBRARY_PATH
            #如果用户环境存在多个python3版本，则指定使用python3.9.11版本
            export PATH=/usr/local/python3.9.11/bin:$PATH
            ```

            执行**:wq!**命令保存文件并退出，执行**source \~/.bashrc**命令使其立即生效。

1.  安装完成之后，执行如下命令查看安装版本，如果返回相关版本信息，则说明安装成功。

    ```
    python3.9.11 --version
    pip3.9.11  --version
    python3.9.11 --version
    pip3.9.11  --version
    ```

## dot图可视化<a name="ZH-CN_TOPIC_0000002293384873"></a>

使用python工具将atc生成dot可视化。

demo：

```
# dot2pdf.py
import glob
import sys
import os.path

from graphviz import Source  # pip install graphviz


def dot2pdf(dot_path):
    if os.path.isfile(dot_path) and dot_path.endswith(".dot"):
        dot_paths = [dot_path]
    elif os.path.isdir(dot_path):
        dot_paths = list(glob.glob(f'{dot_path}/*.dot'))
    else:
        raise FileNotFoundError

    if len(dot_paths) == 0:
        raise FileNotFoundError
    for dot_path in dot_paths:
        with open(dot_path) as f:
            dot_data = f.read()
        graph = Source(dot_data)
        output = os.path.splitext(dot_path)[0]
        graph.render(output, format="pdf", cleanup=True)
        print('generated file {}.pdf successfully'.format(output))


if __name__ == '__main__':
    dot_source = sys.argv[1]
    dot2pdf(dot_source)

```

执行命令：python dot2pdf.py your\_dot\_path

