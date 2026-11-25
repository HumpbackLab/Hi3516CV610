---
docs-build.title: TinyML使用指南
---

# 前言<a name="ZH-CN_TOPIC_0000002091861829"></a>

**概述<a name="zh-cn_topic_0000001868885689_section4537382116410"></a>**

本文介绍了TinyML工具的特性、安装、使用配置和异常，帮助您掌握TinyML的使用方法。

**读者对象<a name="zh-cn_topic_0000001868885689_section4378592816410"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师

**修改记录<a name="zh-cn_topic_0000001868885689_section2467512116410"></a>**

<a name="zh-cn_topic_0000001868885689_table1557726816410"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868885689_row2942532716410"><th class="cellrowborder" valign="top" width="20.72%" id="mcps1.1.4.1.1"><p id="zh-cn_topic_0000001868885689_p3778275416410"><a name="zh-cn_topic_0000001868885689_p3778275416410"></a><a name="zh-cn_topic_0000001868885689_p3778275416410"></a><strong id="zh-cn_topic_0000001868885689_b5687322716410"><a name="zh-cn_topic_0000001868885689_b5687322716410"></a><a name="zh-cn_topic_0000001868885689_b5687322716410"></a>文档版本</strong></p>
</th>
<th class="cellrowborder" valign="top" width="26.119999999999997%" id="mcps1.1.4.1.2"><p id="zh-cn_topic_0000001868885689_p5627845516410"><a name="zh-cn_topic_0000001868885689_p5627845516410"></a><a name="zh-cn_topic_0000001868885689_p5627845516410"></a><strong id="zh-cn_topic_0000001868885689_b5800814916410"><a name="zh-cn_topic_0000001868885689_b5800814916410"></a><a name="zh-cn_topic_0000001868885689_b5800814916410"></a>发布日期</strong></p>
</th>
<th class="cellrowborder" valign="top" width="53.16%" id="mcps1.1.4.1.3"><p id="zh-cn_topic_0000001868885689_p2382284816410"><a name="zh-cn_topic_0000001868885689_p2382284816410"></a><a name="zh-cn_topic_0000001868885689_p2382284816410"></a><strong id="zh-cn_topic_0000001868885689_b3316380216410"><a name="zh-cn_topic_0000001868885689_b3316380216410"></a><a name="zh-cn_topic_0000001868885689_b3316380216410"></a>修改说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868885689_row5947359616410"><td class="cellrowborder" valign="top" width="20.72%" headers="mcps1.1.4.1.1 "><p id="zh-cn_topic_0000001868885689_p2149706016410"><a name="zh-cn_topic_0000001868885689_p2149706016410"></a><a name="zh-cn_topic_0000001868885689_p2149706016410"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="26.119999999999997%" headers="mcps1.1.4.1.2 "><p id="zh-cn_topic_0000001868885689_p648803616410"><a name="zh-cn_topic_0000001868885689_p648803616410"></a><a name="zh-cn_topic_0000001868885689_p648803616410"></a><span id="zh-cn_topic_0000001868885689_ph777856151911"><a name="zh-cn_topic_0000001868885689_ph777856151911"></a><a name="zh-cn_topic_0000001868885689_ph777856151911"></a>2026-06-30</span></p>
</td>
<td class="cellrowborder" valign="top" width="53.16%" headers="mcps1.1.4.1.3 "><p id="zh-cn_topic_0000001868885689_p1946537916410"><a name="zh-cn_topic_0000001868885689_p1946537916410"></a><a name="zh-cn_topic_0000001868885689_p1946537916410"></a>第1次临时版本发布。</p>
</td>
</tr>
</tbody>
</table>

# 概述<a name="ZH-CN_TOPIC_0000002055818544"></a>

-   **[功能介绍](#ZH-CN_TOPIC_0000002091975793)**  

## 功能介绍<a name="ZH-CN_TOPIC_0000002091975793"></a>

TinyML是一款针对端侧芯片设计的AutoML（自动机器学习）工具。用户提供数据，TinyML自动输出芯片侧模型和部署参考代码。当前TinyML支持的特性如[Table 1](#zh-cn_topic_0000001822086076_table1239mcpsimp)所示。

**表 1**  支持的特性

<a name="zh-cn_topic_0000001822086076_table1239mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086076_row1246mcpsimp"><th class="cellrowborder" valign="top" width="15.73%" id="mcps1.2.4.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1248mcpsimp"><a name="zh-cn_topic_0000001822086076_p1248mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1248mcpsimp"></a>特性</p>
</th>
<th class="cellrowborder" valign="top" width="49.43%" id="mcps1.2.4.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1250mcpsimp"><a name="zh-cn_topic_0000001822086076_p1250mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1250mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="34.839999999999996%" id="mcps1.2.4.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1252mcpsimp"><a name="zh-cn_topic_0000001822086076_p1252mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1252mcpsimp"></a>输出</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086076_row1253mcpsimp"><td class="cellrowborder" valign="top" width="15.73%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1255mcpsimp"><a name="zh-cn_topic_0000001822086076_p1255mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1255mcpsimp"></a>模型搜索（search）</p>
</td>
<td class="cellrowborder" valign="top" width="49.43%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1257mcpsimp"><a name="zh-cn_topic_0000001822086076_p1257mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1257mcpsimp"></a>根据用户提供的数据，TinyML自动搜索出性能满足用户要求，且效果最优的模型。</p>
</td>
<td class="cellrowborder" valign="top" width="34.839999999999996%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p123187115332"><a name="zh-cn_topic_0000001822086076_p123187115332"></a><a name="zh-cn_topic_0000001822086076_p123187115332"></a>deploy文件夹，包含板端和pc端推理工程；dataset_analysis文件夹，包含任务所用训练集、测试集的统计、校验信息。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1259mcpsimp"><a name="zh-cn_topic_0000001822086076_p1259mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1259mcpsimp"></a>详见<a href="#ZH-CN_TOPIC_0000002055976892">search,prune,finetune生成的文件结构</a></p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086076_row1261mcpsimp"><td class="cellrowborder" valign="top" width="15.73%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1263mcpsimp"><a name="zh-cn_topic_0000001822086076_p1263mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1263mcpsimp"></a>剪枝（prune）</p>
</td>
<td class="cellrowborder" valign="top" width="49.43%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1265mcpsimp"><a name="zh-cn_topic_0000001822086076_p1265mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1265mcpsimp"></a>基于TinyML输出的模型，进行小型化，包括模型的大小、峰值内存、带宽、推理耗时以及功耗。</p>
</td>
<td class="cellrowborder" valign="top" width="34.839999999999996%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p10223173153314"><a name="zh-cn_topic_0000001822086076_p10223173153314"></a><a name="zh-cn_topic_0000001822086076_p10223173153314"></a>deploy文件夹，包含板端和pc端推理工程；dataset_analysis文件夹，包含任务所用训练集、测试集的统计、校验信息。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1267mcpsimp"><a name="zh-cn_topic_0000001822086076_p1267mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1267mcpsimp"></a>详见<a href="#ZH-CN_TOPIC_0000002055976892">search,prune,finetune生成的文件结构</a></p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086076_row1269mcpsimp"><td class="cellrowborder" valign="top" width="15.73%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1271mcpsimp"><a name="zh-cn_topic_0000001822086076_p1271mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1271mcpsimp"></a>微调（finetune）</p>
</td>
<td class="cellrowborder" valign="top" width="49.43%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p72941328153416"><a name="zh-cn_topic_0000001822086076_p72941328153416"></a><a name="zh-cn_topic_0000001822086076_p72941328153416"></a>1.基于TinyML输出的模型，进行效果调优。在应用开发中，如果模型的性能已经达标，但存在效果问题，用户可以调整训练超参，补充训练数据等方式对模型进行微调。</p>
<p id="zh-cn_topic_0000001822086076_p102348331605"><a name="zh-cn_topic_0000001822086076_p102348331605"></a><a name="zh-cn_topic_0000001822086076_p102348331605"></a>2.基于TinyML输出的模型，使用少量目标场景问题数据，解决目标场景效果问题（该功能称作few_data_finetune）。</p>
<p id="zh-cn_topic_0000001822086076_p181731830808"><a name="zh-cn_topic_0000001822086076_p181731830808"></a><a name="zh-cn_topic_0000001822086076_p181731830808"></a>few_data_finetune对于目标场景训练数据准备的要求如下：</p>
<a name="zh-cn_topic_0000001822086076_ul173835409236"></a><a name="zh-cn_topic_0000001822086076_ul173835409236"></a><ul id="zh-cn_topic_0000001822086076_ul173835409236"><li>有标数据：选取并标注泛化性强的问题数据（如：对于一个漏检或误检人形，应覆盖此人形在不同遮挡，不同光照等条件下的数据）。数据量在百张量级（最低不少于24张）</li><li>无标数据：选取大约5倍有标数据量级的相同场景问题数据，此数据不需要标注。</li></ul>
<p id="zh-cn_topic_0000001822086076_p470911394519"><a name="zh-cn_topic_0000001822086076_p470911394519"></a><a name="zh-cn_topic_0000001822086076_p470911394519"></a>few_data_finetune根据原始训练数据是否可见分为：</p>
<a name="zh-cn_topic_0000001822086076_ul88259216240"></a><a name="zh-cn_topic_0000001822086076_ul88259216240"></a><ul id="zh-cn_topic_0000001822086076_ul88259216240"><li>有源域few_data_finetune：原始训练数据可见，并参与训练。</li><li>无源域few_data_finetune：原始训练数据不可见或仅少量可见，无法全部参与训练。在此情况，模型finetune后，在原始数据域上效果可能会略微下降</li></ul>
<p id="zh-cn_topic_0000001822086076_p16659174611274"><a name="zh-cn_topic_0000001822086076_p16659174611274"></a><a name="zh-cn_topic_0000001822086076_p16659174611274"></a>使用few_data_finetune时，建议每次处理少量的问题场景，效果提升更加明显（如：使用固定摄像头拍摄的单一场景数据）。</p>
<p id="zh-cn_topic_0000001822086076_p127816418566"><a name="zh-cn_topic_0000001822086076_p127816418566"></a><a name="zh-cn_topic_0000001822086076_p127816418566"></a>3.基于TinyML内置的模型库（详见<a href="#zh-cn_topic_0000001868885721_table1337114010121">表2</a>），进行训练。</p>
<p id="zh-cn_topic_0000001822086076_p1378185591"><a name="zh-cn_topic_0000001822086076_p1378185591"></a><a name="zh-cn_topic_0000001822086076_p1378185591"></a>4.基于TinyML输出的模型，进行量化感知训练（QAT）。量化感知训练，是指借助用户完整训练数据集，在训练过程中引入量化操作，通过在训练前向计算中对数据和权重进行量化反量化，引入量化误差损失，从而在训练过程中提高模型对量化效应的适应能力，提高最终的量化模型精度。注意，由于进行量化感知训练需要使用大量数据对量化参数进行进一步优化，因此进行量化感知训练数据需要与模型训练数据一致。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1273mcpsimp"><a name="zh-cn_topic_0000001822086076_p1273mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1273mcpsimp"></a><strong id="zh-cn_topic_0000001822086076_b271919314341"><a name="zh-cn_topic_0000001822086076_b271919314341"></a><a name="zh-cn_topic_0000001822086076_b271919314341"></a>注意：如果修改模型输入分辨率，模型性能数据将会发生变化，性能以模型描述文件为准。</strong></p>
</td>
<td class="cellrowborder" valign="top" width="34.839999999999996%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p21821246333"><a name="zh-cn_topic_0000001822086076_p21821246333"></a><a name="zh-cn_topic_0000001822086076_p21821246333"></a>deploy文件夹，包含板端和pc端推理工程；dataset_analysis文件夹，包含任务所用训练集、测试集的统计、校验信息。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1275mcpsimp"><a name="zh-cn_topic_0000001822086076_p1275mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1275mcpsimp"></a>详见<a href="#ZH-CN_TOPIC_0000002055976892">search,prune,finetune生成的文件结构</a></p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086076_row1277mcpsimp"><td class="cellrowborder" valign="top" width="15.73%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1279mcpsimp"><a name="zh-cn_topic_0000001822086076_p1279mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1279mcpsimp"></a>效果评估（eval）</p>
</td>
<td class="cellrowborder" valign="top" width="49.43%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1281mcpsimp"><a name="zh-cn_topic_0000001822086076_p1281mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1281mcpsimp"></a>对TinyML输出的模型，进行效果评估。</p>
</td>
<td class="cellrowborder" valign="top" width="34.839999999999996%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p495151651820"><a name="zh-cn_topic_0000001822086076_p495151651820"></a><a name="zh-cn_topic_0000001822086076_p495151651820"></a>评估结果文件；dataset_analysis文件夹，包含任务所用训练集、测试集的统计、校验信息。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1283mcpsimp"><a name="zh-cn_topic_0000001822086076_p1283mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1283mcpsimp"></a>详见<a href="#ZH-CN_TOPIC_0000002055818596">eval生成文件结构</a></p>
</td>
</tr>
</tbody>
</table>

当前TinyML支持的任务类型如[Table 2](#zh-cn_topic_0000001822086076_table1286mcpsimp)所示。

**表 2**  支持的任务类型

<a name="zh-cn_topic_0000001822086076_table1286mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086076_row1292mcpsimp"><th class="cellrowborder" valign="top" width="30.97%" id="mcps1.2.3.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1294mcpsimp"><a name="zh-cn_topic_0000001822086076_p1294mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1294mcpsimp"></a>类型</p>
</th>
<th class="cellrowborder" valign="top" width="69.03%" id="mcps1.2.3.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1296mcpsimp"><a name="zh-cn_topic_0000001822086076_p1296mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1296mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086076_row1297mcpsimp"><td class="cellrowborder" valign="top" width="30.97%" headers="mcps1.2.3.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1299mcpsimp"><a name="zh-cn_topic_0000001822086076_p1299mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1299mcpsimp"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="69.03%" headers="mcps1.2.3.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1301mcpsimp"><a name="zh-cn_topic_0000001822086076_p1301mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1301mcpsimp"></a>基于框的检测任务，如二维码检测等</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086076_row1302mcpsimp"><td class="cellrowborder" valign="top" width="30.97%" headers="mcps1.2.3.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1304mcpsimp"><a name="zh-cn_topic_0000001822086076_p1304mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1304mcpsimp"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="69.03%" headers="mcps1.2.3.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086076_p1306mcpsimp"><a name="zh-cn_topic_0000001822086076_p1306mcpsimp"></a><a name="zh-cn_topic_0000001822086076_p1306mcpsimp"></a>如宠物分类，垃圾分类等</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086076_row16789929202817"><td class="cellrowborder" valign="top" width="30.97%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001822086076_p4790429132819"><a name="zh-cn_topic_0000001822086076_p4790429132819"></a><a name="zh-cn_topic_0000001822086076_p4790429132819"></a>关键点检测</p>
</td>
<td class="cellrowborder" valign="top" width="69.03%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001822086076_p20790162922815"><a name="zh-cn_topic_0000001822086076_p20790162922815"></a><a name="zh-cn_topic_0000001822086076_p20790162922815"></a>通用关键点检测，目前只支持5米内目标数据</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086076_row19571246202016"><td class="cellrowborder" valign="top" width="30.97%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001822086076_p3957446132018"><a name="zh-cn_topic_0000001822086076_p3957446132018"></a><a name="zh-cn_topic_0000001822086076_p3957446132018"></a>旋转框检测</p>
</td>
<td class="cellrowborder" valign="top" width="69.03%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001822086076_p6957746132011"><a name="zh-cn_topic_0000001822086076_p6957746132011"></a><a name="zh-cn_topic_0000001822086076_p6957746132011"></a>在框检测任务基础上可检测出目标的旋转角度</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086076_row1147115217549"><td class="cellrowborder" valign="top" width="30.97%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001822086076_p1247112213547"><a name="zh-cn_topic_0000001822086076_p1247112213547"></a><a name="zh-cn_topic_0000001822086076_p1247112213547"></a>语义分割</p>
</td>
<td class="cellrowborder" valign="top" width="69.03%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001822086076_p15471323542"><a name="zh-cn_topic_0000001822086076_p15471323542"></a><a name="zh-cn_topic_0000001822086076_p15471323542"></a>对图片中的每一个像素点进行分类</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086076_row112115492469"><td class="cellrowborder" valign="top" width="30.97%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001822086076_p912234934613"><a name="zh-cn_topic_0000001822086076_p912234934613"></a><a name="zh-cn_topic_0000001822086076_p912234934613"></a>实例分割</p>
</td>
<td class="cellrowborder" valign="top" width="69.03%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001822086076_p6122154944612"><a name="zh-cn_topic_0000001822086076_p6122154944612"></a><a name="zh-cn_topic_0000001822086076_p6122154944612"></a>对图片中的每一个像素点进行分类和实例区分</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086076_row13567191591811"><td class="cellrowborder" valign="top" width="30.97%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001822086076_p2545216171811"><a name="zh-cn_topic_0000001822086076_p2545216171811"></a><a name="zh-cn_topic_0000001822086076_p2545216171811"></a>属性识别</p>
</td>
<td class="cellrowborder" valign="top" width="69.03%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001822086076_p1954541661814"><a name="zh-cn_topic_0000001822086076_p1954541661814"></a><a name="zh-cn_topic_0000001822086076_p1954541661814"></a>对图片中的单个目标进行属性识别，如行人属性识别等</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086076_row766910154718"><td class="cellrowborder" valign="top" width="30.97%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001822086076_p26691815377"><a name="zh-cn_topic_0000001822086076_p26691815377"></a><a name="zh-cn_topic_0000001822086076_p26691815377"></a>人脸识别</p>
</td>
<td class="cellrowborder" valign="top" width="69.03%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001822086076_p1066911151973"><a name="zh-cn_topic_0000001822086076_p1066911151973"></a><a name="zh-cn_topic_0000001822086076_p1066911151973"></a>人脸相似度比对，比对两张图片中人脸的相似度，并返回相似度分值</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-note.gif) **说明：** 
>本工具支持的任务类型及ModelZoo（见[表2](#zh-cn_topic_0000001868885721_table1337114010121)）不同芯片略有不同，以具体软件包中提供的配置文件为准。

# 安装<a name="ZH-CN_TOPIC_0000002091857213"></a>

-   **[最低硬件要求](#ZH-CN_TOPIC_0000002055976848)**  

-   **[软件要求](#ZH-CN_TOPIC_0000002055818548)**  

-   **[TinyML安装](#ZH-CN_TOPIC_0000002091975797)**  

-   **[卸载](#ZH-CN_TOPIC_0000002055818556)**  

-   **[升级](#ZH-CN_TOPIC_0000002055976860)**  

## 最低硬件要求<a name="ZH-CN_TOPIC_0000002055976848"></a>

**表 1**  最低硬件要求

<a name="zh-cn_topic_0000001822245888_table379mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822245888_row386mcpsimp"><th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p388mcpsimp"><a name="zh-cn_topic_0000001822245888_p388mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p388mcpsimp"></a>名称</p>
<p id="zh-cn_topic_0000001822245888_p595219488105"><a name="zh-cn_topic_0000001822245888_p595219488105"></a><a name="zh-cn_topic_0000001822245888_p595219488105"></a></p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p390mcpsimp"><a name="zh-cn_topic_0000001822245888_p390mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p390mcpsimp"></a>要求</p>
</th>
<th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p392mcpsimp"><a name="zh-cn_topic_0000001822245888_p392mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p392mcpsimp"></a>备注</p>
<p id="zh-cn_topic_0000001822245888_p69539481109"><a name="zh-cn_topic_0000001822245888_p69539481109"></a><a name="zh-cn_topic_0000001822245888_p69539481109"></a></p>
</th>
</tr>
<tr id="zh-cn_topic_0000001822245888_row895234881017"><th class="cellrowborder" valign="top" id="mcps1.2.5.2.2"><p id="zh-cn_topic_0000001822245888_p49536486103"><a name="zh-cn_topic_0000001822245888_p49536486103"></a><a name="zh-cn_topic_0000001822245888_p49536486103"></a>Hi3516CV610</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.5.2.3"><p id="zh-cn_topic_0000001822245888_p19276162011114"><a name="zh-cn_topic_0000001822245888_p19276162011114"></a><a name="zh-cn_topic_0000001822245888_p19276162011114"></a>其他芯片</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822245888_row393mcpsimp"><td class="cellrowborder" valign="top" width="10.91%" headers="mcps1.2.5.1.1 mcps1.2.5.2.1 mcps1.2.5.2.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p395mcpsimp"><a name="zh-cn_topic_0000001822245888_p395mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p395mcpsimp"></a>操作系统</p>
</td>
<td class="cellrowborder" valign="top" width="18.19%" headers="mcps1.2.5.1.2 mcps1.2.5.2.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p397mcpsimp"><a name="zh-cn_topic_0000001822245888_p397mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p397mcpsimp"></a>Ubuntu 22.04-x86_64</p>
</td>
<td class="cellrowborder" valign="top" width="17.7%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245888_p19276320131113"><a name="zh-cn_topic_0000001822245888_p19276320131113"></a><a name="zh-cn_topic_0000001822245888_p19276320131113"></a>Ubuntu 18.04-x86_64</p>
</td>
<td class="cellrowborder" valign="top" width="53.2%" headers="mcps1.2.5.1.3 mcps1.2.5.2.4 "><a name="zh-cn_topic_0000001822245888_ol12535248471"></a><a name="zh-cn_topic_0000001822245888_ol12535248471"></a><ol id="zh-cn_topic_0000001822245888_ol12535248471"><li xml:lang="en-US">请参考官网进行安装</li><li xml:lang="en-US">开启 nfs 服务，并将 TinyML 使用的用户目录添加到/etc/exports，如： /home/tinyml *(rw,sync,no_root_squash)。修改/etc/exports后需要重启nfs服务才能生效，nfs服务重启命令：sudo systemctl restart nfs-server.service</li><li>配置localhost：① sudo vim /etc/hosts ② 添加 本机ip地址 localhost</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245888_row401mcpsimp"><td class="cellrowborder" valign="top" width="10.91%" headers="mcps1.2.5.1.1 mcps1.2.5.2.1 mcps1.2.5.2.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p403mcpsimp"><a name="zh-cn_topic_0000001822245888_p403mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p403mcpsimp"></a>内存</p>
</td>
<td class="cellrowborder" valign="top" width="18.19%" headers="mcps1.2.5.1.2 mcps1.2.5.2.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p405mcpsimp"><a name="zh-cn_topic_0000001822245888_p405mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p405mcpsimp"></a>&gt;= 16GB</p>
</td>
<td class="cellrowborder" valign="top" width="17.7%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245888_p927619203117"><a name="zh-cn_topic_0000001822245888_p927619203117"></a><a name="zh-cn_topic_0000001822245888_p927619203117"></a>&gt;= 16GB</p>
</td>
<td class="cellrowborder" valign="top" width="53.2%" headers="mcps1.2.5.1.3 mcps1.2.5.2.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p407mcpsimp"><a name="zh-cn_topic_0000001822245888_p407mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p407mcpsimp"></a>无</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245888_row408mcpsimp"><td class="cellrowborder" valign="top" width="10.91%" headers="mcps1.2.5.1.1 mcps1.2.5.2.1 mcps1.2.5.2.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p410mcpsimp"><a name="zh-cn_topic_0000001822245888_p410mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p410mcpsimp"></a>英伟达GPU</p>
</td>
<td class="cellrowborder" valign="top" width="18.19%" headers="mcps1.2.5.1.2 mcps1.2.5.2.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p412mcpsimp"><a name="zh-cn_topic_0000001822245888_p412mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p412mcpsimp"></a>&gt;= 1个，显存&gt;=8GB</p>
</td>
<td class="cellrowborder" valign="top" width="17.7%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245888_p22765201113"><a name="zh-cn_topic_0000001822245888_p22765201113"></a><a name="zh-cn_topic_0000001822245888_p22765201113"></a>&gt;= 1个，显存&gt;=8GB</p>
</td>
<td class="cellrowborder" valign="top" width="53.2%" headers="mcps1.2.5.1.3 mcps1.2.5.2.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p414mcpsimp"><a name="zh-cn_topic_0000001822245888_p414mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p414mcpsimp"></a>多个GPU可提升工具运行速率；</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p415mcpsimp"><a name="zh-cn_topic_0000001822245888_p415mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p415mcpsimp"></a>显存越大，可配置的batch_size越大。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245888_row416mcpsimp"><td class="cellrowborder" valign="top" width="10.91%" headers="mcps1.2.5.1.1 mcps1.2.5.2.1 mcps1.2.5.2.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p418mcpsimp"><a name="zh-cn_topic_0000001822245888_p418mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p418mcpsimp"></a>远程单板</p>
</td>
<td class="cellrowborder" valign="top" width="18.19%" headers="mcps1.2.5.1.2 mcps1.2.5.2.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245888_p420mcpsimp"><a name="zh-cn_topic_0000001822245888_p420mcpsimp"></a><a name="zh-cn_topic_0000001822245888_p420mcpsimp"></a>Dpico类型单板</p>
</td>
<td class="cellrowborder" valign="top" width="17.7%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245888_p12276152001118"><a name="zh-cn_topic_0000001822245888_p12276152001118"></a><a name="zh-cn_topic_0000001822245888_p12276152001118"></a>Dpico类型单板</p>
</td>
<td class="cellrowborder" valign="top" width="53.2%" headers="mcps1.2.5.1.3 mcps1.2.5.2.4 "><a name="zh-cn_topic_0000001822245888_ol17746173616475"></a><a name="zh-cn_topic_0000001822245888_ol17746173616475"></a><ol id="zh-cn_topic_0000001822245888_ol17746173616475"><li xml:lang="en-US">单板需开启SSH服务，且保证与服务器网络互通。</li><li xml:lang="en-US">确保单板能够运行智能业务，提前加载ko并导入动态库等。</li><li xml:lang="en-US">确保一个任务独占一块单板，直至任务结束，否则会引起冲突。</li><li>确保单板无其他业务运行，否则可能会资源不足导致任务失败。</li><li>确保单板能够正常执行source /etc/profile命令，否则将会影响TinyML硬件在环功能。</li></ol>
</td>
</tr>
</tbody>
</table>

## 软件要求<a name="ZH-CN_TOPIC_0000002055818548"></a>

**表 1**  软件要求

<a name="zh-cn_topic_0000001822245884_table1526mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822245884_row1533mcpsimp"><th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1535mcpsimp"><a name="zh-cn_topic_0000001822245884_p1535mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1535mcpsimp"></a>名称</p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1537mcpsimp"><a name="zh-cn_topic_0000001822245884_p1537mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1537mcpsimp"></a>版本</p>
</th>
<th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1539mcpsimp"><a name="zh-cn_topic_0000001822245884_p1539mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1539mcpsimp"></a>备注</p>
</th>
</tr>
<tr id="zh-cn_topic_0000001822245884_row127092353713"><th class="cellrowborder" valign="top" id="mcps1.2.5.2.2"><p id="zh-cn_topic_0000001822245884_p9710173193715"><a name="zh-cn_topic_0000001822245884_p9710173193715"></a><a name="zh-cn_topic_0000001822245884_p9710173193715"></a>Hi3516CV610</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.5.2.3"><p id="zh-cn_topic_0000001822245884_p1512481753710"><a name="zh-cn_topic_0000001822245884_p1512481753710"></a><a name="zh-cn_topic_0000001822245884_p1512481753710"></a>其他芯片</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822245884_row1540mcpsimp"><td class="cellrowborder" valign="top" width="23.807619238076192%" headers="mcps1.2.5.1.1 mcps1.2.5.2.1 mcps1.2.5.2.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1542mcpsimp"><a name="zh-cn_topic_0000001822245884_p1542mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1542mcpsimp"></a>Miniconda</p>
</td>
<td class="cellrowborder" valign="top" width="16.068393160683932%" headers="mcps1.2.5.1.2 mcps1.2.5.2.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1544mcpsimp"><a name="zh-cn_topic_0000001822245884_p1544mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1544mcpsimp"></a>Python 3.9</p>
</td>
<td class="cellrowborder" valign="top" width="19.768023197680233%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245884_p11248173378"><a name="zh-cn_topic_0000001822245884_p11248173378"></a><a name="zh-cn_topic_0000001822245884_p11248173378"></a>Python 3.7</p>
</td>
<td class="cellrowborder" valign="top" width="40.355964403559646%" headers="mcps1.2.5.1.3 mcps1.2.5.2.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1546mcpsimp"><a name="zh-cn_topic_0000001822245884_p1546mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1546mcpsimp"></a>请参考官网进行安装</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245884_row1547mcpsimp"><td class="cellrowborder" valign="top" width="23.807619238076192%" headers="mcps1.2.5.1.1 mcps1.2.5.2.1 mcps1.2.5.2.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1549mcpsimp"><a name="zh-cn_topic_0000001822245884_p1549mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1549mcpsimp"></a>NVIDIA显卡驱动</p>
</td>
<td class="cellrowborder" valign="top" width="16.068393160683932%" headers="mcps1.2.5.1.2 mcps1.2.5.2.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1551mcpsimp"><a name="zh-cn_topic_0000001822245884_p1551mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1551mcpsimp"></a>/</p>
</td>
<td class="cellrowborder" valign="top" width="19.768023197680233%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245884_p1712517175371"><a name="zh-cn_topic_0000001822245884_p1712517175371"></a><a name="zh-cn_topic_0000001822245884_p1712517175371"></a>/</p>
</td>
<td class="cellrowborder" valign="top" width="40.355964403559646%" headers="mcps1.2.5.1.3 mcps1.2.5.2.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1553mcpsimp"><a name="zh-cn_topic_0000001822245884_p1553mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1553mcpsimp"></a>请参考官网进行安装</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245884_row1554mcpsimp"><td class="cellrowborder" valign="top" width="23.807619238076192%" headers="mcps1.2.5.1.1 mcps1.2.5.2.1 mcps1.2.5.2.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1556mcpsimp"><a name="zh-cn_topic_0000001822245884_p1556mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1556mcpsimp"></a>CUDA Toolkit</p>
</td>
<td class="cellrowborder" valign="top" width="16.068393160683932%" headers="mcps1.2.5.1.2 mcps1.2.5.2.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1558mcpsimp"><a name="zh-cn_topic_0000001822245884_p1558mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1558mcpsimp"></a>Cuda 12.2</p>
</td>
<td class="cellrowborder" valign="top" width="19.768023197680233%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245884_p51259175377"><a name="zh-cn_topic_0000001822245884_p51259175377"></a><a name="zh-cn_topic_0000001822245884_p51259175377"></a>Cuda 11.3</p>
</td>
<td class="cellrowborder" valign="top" width="40.355964403559646%" headers="mcps1.2.5.1.3 mcps1.2.5.2.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245884_p1560mcpsimp"><a name="zh-cn_topic_0000001822245884_p1560mcpsimp"></a><a name="zh-cn_topic_0000001822245884_p1560mcpsimp"></a>请参考官网进行安装</p>
</td>
</tr>
</tbody>
</table>

## TinyML安装<a name="ZH-CN_TOPIC_0000002091975797"></a>

-   **[发布包结构说明](#ZH-CN_TOPIC_0000002091857217)**  

-   **[安装步骤](#ZH-CN_TOPIC_0000002055976852)**  

-   **[Docker环境下安装TinyML说明](#ZH-CN_TOPIC_0000002055818552)**  

### 发布包结构说明<a name="ZH-CN_TOPIC_0000002091857217"></a>

```
TINYML_ROOT
└── configs #TinyML使用默认配置
├── config.txt #TinyML安装所依赖的配置文件，install.sh依赖该文件
├── install.sh #TinyML安装脚本
├── sample #TinyML快速开始sample
├── tinyml-<version>-py3-none-any.whl #TinyML
```

### 安装步骤<a name="ZH-CN_TOPIC_0000002055976852"></a>

1.  ATC版本检查与安装
    1.  用户在终端输入以下命令可查看ATC版本，版本信息示例如[Figure 1](#zh-cn_topic_0000001868885669_fig1176mcpsimp)所示，版本最低要求为Mapper Version 26052217421ae3a38\(CPU\)。

        **Figure  1**  ATC版本信息示例图<a name="zh-cn_topic_0000001868885669_fig1176mcpsimp"></a>  
        
        ![](figures/zh-cn_image_0000002623659221.png)

        >![](public_sys-resources/icon-caution.gif) **CAUTION:** 
        >输入atc命令后，会在当前目录下生成mapper\_debug.log 和mapper\_error.log文件，请记得删除。

    2.  安装请参考芯片发布包中《驱动和开发环境安装指南》中“软件包安装”章节。

2.  交叉编译环境检查

    请参考芯片发布包中《驱动和开发环境安装指南》中“交叉编译环境准备”章节进行交叉编译环境安装与检查。

3.  创建TinyML运行环境，示例中虚拟环境名称以tinyml为例

    \# 如果您安装了多款芯片的TinyML工具，建议创建不同的conda env进行环境隔离。

    ```
    conda create -n tinyml python=3.X.X
    ```

    >![](public_sys-resources/icon-notice.gif) **NOTICE:** 
    >无特别说明，文中的python 3.X.X均指python 3.7.5，若芯片为Hi3516CV610则指python 3.9.11

4.  激活TinyML运行环境

    ```
    conda activate tinyml
    ```

5.  创建TinyML第三方依赖包资源文件夹Resources

    ```
    cd ${TINYML_ROOT};
    mkdir Resources
    ```

6.  拷贝芯片发布包中SVP\_NNN\_PC\_\{version\}.tgz到$\{TINYML\_ROOT\}/Resources目录

1.  配置PIP源

    ```
    cd ${TINYML_ROOT}
    vim install.sh
    ```

    \# 检查config.txt配置文件中关于pip源配置项\[pip\_resource\]是否正确，如不正确请自行修改。

    \# 如果用户已有pip源配置，请注释install.sh文件中set\_pip\_mirror的函数调用。

1.  安装TinyML

    ```
    chmod 550 install.sh && ./install.sh
    ```

1.  检查TinyML是否安装成功

    终端输入以下命令，如出现[Figure 2](#zh-cn_topic_0000001868885669_fig1230mcpsimp)示例信息，则安装成功。图例中版本号仅为示例，具体版本号以实际输出为准。

    ```
    pip list | grep tinyml
    ```

    **Figure  2**  TinyML安装信息示例图<a name="zh-cn_topic_0000001868885669_fig1230mcpsimp"></a>  
    ![](figures/TinyML安装信息示例图.png "TinyML安装信息示例图")

### Docker环境下安装TinyML说明<a name="ZH-CN_TOPIC_0000002055818552"></a>

-   **[宿主机与容器操作系统兼容性关系](#ZH-CN_TOPIC_0000002091975801)**  

-   **[Docker容器软件清单](#ZH-CN_TOPIC_0000002091857221)**  

-   **[操作步骤](#ZH-CN_TOPIC_0000002055976856)**  

#### 宿主机与容器操作系统兼容性关系<a name="ZH-CN_TOPIC_0000002091975801"></a>

当前采用Ubuntu 18.04 x86\_64 作为宿主机操作系统和容器的操作系统构建容器镜像，兼容性关系如[表1](#zh-cn_topic_0000001822245872_table223617168502)所示。

**表 1**  宿主机与容器操作系统

<a name="zh-cn_topic_0000001822245872_table223617168502"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822245872_row1623661610509"><th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.4.1.1"><p id="zh-cn_topic_0000001822245872_p142368167507"><a name="zh-cn_topic_0000001822245872_p142368167507"></a><a name="zh-cn_topic_0000001822245872_p142368167507"></a>宿主机OS</p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.2.4.1.2"><p id="zh-cn_topic_0000001822245872_p132361616135010"><a name="zh-cn_topic_0000001822245872_p132361616135010"></a><a name="zh-cn_topic_0000001822245872_p132361616135010"></a>容器镜像OS</p>
</th>
</tr>
<tr id="zh-cn_topic_0000001822245872_row9719119002"><th class="cellrowborder" valign="top" id="mcps1.2.4.2.2"><p id="zh-cn_topic_0000001822245872_p1512481753710"><a name="zh-cn_topic_0000001822245872_p1512481753710"></a><a name="zh-cn_topic_0000001822245872_p1512481753710"></a>其他芯片</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.4.2.3"><p id="zh-cn_topic_0000001822245872_p39421730006"><a name="zh-cn_topic_0000001822245872_p39421730006"></a><a name="zh-cn_topic_0000001822245872_p39421730006"></a>Hi3516CV610</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822245872_row02361216135019"><td class="cellrowborder" valign="top" width="27.35%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245872_p397mcpsimp"><a name="zh-cn_topic_0000001822245872_p397mcpsimp"></a><a name="zh-cn_topic_0000001822245872_p397mcpsimp"></a>Ubuntu 18.04-x86_64</p>
</td>
<td class="cellrowborder" valign="top" width="39.79%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245872_p113884496518"><a name="zh-cn_topic_0000001822245872_p113884496518"></a><a name="zh-cn_topic_0000001822245872_p113884496518"></a>Ubuntu 18.04-x86_64</p>
</td>
<td class="cellrowborder" valign="top" width="32.86%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822245872_p119421730105"><a name="zh-cn_topic_0000001822245872_p119421730105"></a><a name="zh-cn_topic_0000001822245872_p119421730105"></a>Ubuntu 22.04-x86_64</p>
</td>
</tr>
</tbody>
</table>

#### Docker容器软件清单<a name="ZH-CN_TOPIC_0000002091857221"></a>

**表 1**  Docker容器软件清单

<a name="zh-cn_topic_0000001822086048_table920461892111"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086048_row182051318132115"><th class="cellrowborder" rowspan="2" valign="top" id="mcps1.2.4.1.1"><p id="zh-cn_topic_0000001822086048_p1205171842116"><a name="zh-cn_topic_0000001822086048_p1205171842116"></a><a name="zh-cn_topic_0000001822086048_p1205171842116"></a>序号</p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.2.4.1.2"><p id="zh-cn_topic_0000001822086048_p1720531852110"><a name="zh-cn_topic_0000001822086048_p1720531852110"></a><a name="zh-cn_topic_0000001822086048_p1720531852110"></a>软件版本</p>
</th>
</tr>
<tr id="zh-cn_topic_0000001822086048_row1014293212134"><th class="cellrowborder" valign="top" id="mcps1.2.4.2.2"><p id="zh-cn_topic_0000001822086048_p41421032181316"><a name="zh-cn_topic_0000001822086048_p41421032181316"></a><a name="zh-cn_topic_0000001822086048_p41421032181316"></a>其他芯片</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.4.2.3"><p id="zh-cn_topic_0000001822086048_p668374721311"><a name="zh-cn_topic_0000001822086048_p668374721311"></a><a name="zh-cn_topic_0000001822086048_p668374721311"></a>Hi3516CV610</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086048_row8205111832119"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p1420519183213"><a name="zh-cn_topic_0000001822086048_p1420519183213"></a><a name="zh-cn_topic_0000001822086048_p1420519183213"></a>1</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p720514185215"><a name="zh-cn_topic_0000001822086048_p720514185215"></a><a name="zh-cn_topic_0000001822086048_p720514185215"></a>Ubuntu 18.04</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p13684144713138"><a name="zh-cn_topic_0000001822086048_p13684144713138"></a><a name="zh-cn_topic_0000001822086048_p13684144713138"></a>Ubuntu 22.04</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row72051218162113"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p122051618152116"><a name="zh-cn_topic_0000001822086048_p122051618152116"></a><a name="zh-cn_topic_0000001822086048_p122051618152116"></a>2</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p1320571811211"><a name="zh-cn_topic_0000001822086048_p1320571811211"></a><a name="zh-cn_topic_0000001822086048_p1320571811211"></a>Miniconda Python 3.7</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p1268464771311"><a name="zh-cn_topic_0000001822086048_p1268464771311"></a><a name="zh-cn_topic_0000001822086048_p1268464771311"></a>Miniconda Python 3.9</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row520591813211"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p142051018122111"><a name="zh-cn_topic_0000001822086048_p142051018122111"></a><a name="zh-cn_topic_0000001822086048_p142051018122111"></a>3</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p6205318182119"><a name="zh-cn_topic_0000001822086048_p6205318182119"></a><a name="zh-cn_topic_0000001822086048_p6205318182119"></a>gcc</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p56848477131"><a name="zh-cn_topic_0000001822086048_p56848477131"></a><a name="zh-cn_topic_0000001822086048_p56848477131"></a>gcc</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row11205171813217"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p520510186210"><a name="zh-cn_topic_0000001822086048_p520510186210"></a><a name="zh-cn_topic_0000001822086048_p520510186210"></a>4</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p13205181802116"><a name="zh-cn_topic_0000001822086048_p13205181802116"></a><a name="zh-cn_topic_0000001822086048_p13205181802116"></a>g++</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p468484711312"><a name="zh-cn_topic_0000001822086048_p468484711312"></a><a name="zh-cn_topic_0000001822086048_p468484711312"></a>g++</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row4205181820212"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p820519185211"><a name="zh-cn_topic_0000001822086048_p820519185211"></a><a name="zh-cn_topic_0000001822086048_p820519185211"></a>5</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p73296351478"><a name="zh-cn_topic_0000001822086048_p73296351478"></a><a name="zh-cn_topic_0000001822086048_p73296351478"></a>cmake 3.20.5</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p106841047151317"><a name="zh-cn_topic_0000001822086048_p106841047151317"></a><a name="zh-cn_topic_0000001822086048_p106841047151317"></a>cmake 3.22.1</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row132054186219"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p16206181802115"><a name="zh-cn_topic_0000001822086048_p16206181802115"></a><a name="zh-cn_topic_0000001822086048_p16206181802115"></a>6</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p202473373473"><a name="zh-cn_topic_0000001822086048_p202473373473"></a><a name="zh-cn_topic_0000001822086048_p202473373473"></a>make</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p9684154711317"><a name="zh-cn_topic_0000001822086048_p9684154711317"></a><a name="zh-cn_topic_0000001822086048_p9684154711317"></a>make</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row148342134818"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p19484142114484"><a name="zh-cn_topic_0000001822086048_p19484142114484"></a><a name="zh-cn_topic_0000001822086048_p19484142114484"></a>7</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p8484162113483"><a name="zh-cn_topic_0000001822086048_p8484162113483"></a><a name="zh-cn_topic_0000001822086048_p8484162113483"></a>unzip</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p156849478131"><a name="zh-cn_topic_0000001822086048_p156849478131"></a><a name="zh-cn_topic_0000001822086048_p156849478131"></a>unzip</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row1756194064815"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p11756340144816"><a name="zh-cn_topic_0000001822086048_p11756340144816"></a><a name="zh-cn_topic_0000001822086048_p11756340144816"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p47561040134812"><a name="zh-cn_topic_0000001822086048_p47561040134812"></a><a name="zh-cn_topic_0000001822086048_p47561040134812"></a>libglib2.0-0</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p86841847151313"><a name="zh-cn_topic_0000001822086048_p86841847151313"></a><a name="zh-cn_topic_0000001822086048_p86841847151313"></a>libglib2.0-0</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row11588184354815"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p12588543164814"><a name="zh-cn_topic_0000001822086048_p12588543164814"></a><a name="zh-cn_topic_0000001822086048_p12588543164814"></a>9</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p19387165464816"><a name="zh-cn_topic_0000001822086048_p19387165464816"></a><a name="zh-cn_topic_0000001822086048_p19387165464816"></a>libsm6</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p668419473132"><a name="zh-cn_topic_0000001822086048_p668419473132"></a><a name="zh-cn_topic_0000001822086048_p668419473132"></a>libsm6</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row3724133416486"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p16724113484810"><a name="zh-cn_topic_0000001822086048_p16724113484810"></a><a name="zh-cn_topic_0000001822086048_p16724113484810"></a>10</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p16118145911481"><a name="zh-cn_topic_0000001822086048_p16118145911481"></a><a name="zh-cn_topic_0000001822086048_p16118145911481"></a>libxrender1</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p126841470136"><a name="zh-cn_topic_0000001822086048_p126841470136"></a><a name="zh-cn_topic_0000001822086048_p126841470136"></a>libxrender1</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row1887063710481"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p19870837114814"><a name="zh-cn_topic_0000001822086048_p19870837114814"></a><a name="zh-cn_topic_0000001822086048_p19870837114814"></a>11</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p26577313497"><a name="zh-cn_topic_0000001822086048_p26577313497"></a><a name="zh-cn_topic_0000001822086048_p26577313497"></a>libxext6</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p96848471137"><a name="zh-cn_topic_0000001822086048_p96848471137"></a><a name="zh-cn_topic_0000001822086048_p96848471137"></a>libxext6</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row1848131194812"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p10848113118489"><a name="zh-cn_topic_0000001822086048_p10848113118489"></a><a name="zh-cn_topic_0000001822086048_p10848113118489"></a>12</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p1895987154910"><a name="zh-cn_topic_0000001822086048_p1895987154910"></a><a name="zh-cn_topic_0000001822086048_p1895987154910"></a>vim</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p116841247171319"><a name="zh-cn_topic_0000001822086048_p116841247171319"></a><a name="zh-cn_topic_0000001822086048_p116841247171319"></a>vim</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row9796202844819"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p979602804820"><a name="zh-cn_topic_0000001822086048_p979602804820"></a><a name="zh-cn_topic_0000001822086048_p979602804820"></a>13</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p1988161294914"><a name="zh-cn_topic_0000001822086048_p1988161294914"></a><a name="zh-cn_topic_0000001822086048_p1988161294914"></a>iputils-ping</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p136841447131316"><a name="zh-cn_topic_0000001822086048_p136841447131316"></a><a name="zh-cn_topic_0000001822086048_p136841447131316"></a>iputils-ping</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row1728622519461"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p128642574615"><a name="zh-cn_topic_0000001822086048_p128642574615"></a><a name="zh-cn_topic_0000001822086048_p128642574615"></a>14</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p182869257468"><a name="zh-cn_topic_0000001822086048_p182869257468"></a><a name="zh-cn_topic_0000001822086048_p182869257468"></a>libssl-dev</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p6684174716130"><a name="zh-cn_topic_0000001822086048_p6684174716130"></a><a name="zh-cn_topic_0000001822086048_p6684174716130"></a>libssl-dev</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row77221317165915"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p372214173592"><a name="zh-cn_topic_0000001822086048_p372214173592"></a><a name="zh-cn_topic_0000001822086048_p372214173592"></a>15</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p8723121710595"><a name="zh-cn_topic_0000001822086048_p8723121710595"></a><a name="zh-cn_topic_0000001822086048_p8723121710595"></a>wget</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p46841647141311"><a name="zh-cn_topic_0000001822086048_p46841647141311"></a><a name="zh-cn_topic_0000001822086048_p46841647141311"></a>wget</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row17546625184814"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p12546152534814"><a name="zh-cn_topic_0000001822086048_p12546152534814"></a><a name="zh-cn_topic_0000001822086048_p12546152534814"></a>16</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p1530221610573"><a name="zh-cn_topic_0000001822086048_p1530221610573"></a><a name="zh-cn_topic_0000001822086048_p1530221610573"></a>Ascend-cann-toolkit_{version}_linux.x86_64.run</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p206845476139"><a name="zh-cn_topic_0000001822086048_p206845476139"></a><a name="zh-cn_topic_0000001822086048_p206845476139"></a>Ascend-cann-toolkit_{version}_linux.x86_64.run</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row1720681812112"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p820641812210"><a name="zh-cn_topic_0000001822086048_p820641812210"></a><a name="zh-cn_topic_0000001822086048_p820641812210"></a>17</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p1020614180213"><a name="zh-cn_topic_0000001822086048_p1020614180213"></a><a name="zh-cn_topic_0000001822086048_p1020614180213"></a>{SoC_version}_SDK_{version}</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p1768494761315"><a name="zh-cn_topic_0000001822086048_p1768494761315"></a><a name="zh-cn_topic_0000001822086048_p1768494761315"></a>{SoC_version}_SDK_{version}</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row16760185013016"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p276015507019"><a name="zh-cn_topic_0000001822086048_p276015507019"></a><a name="zh-cn_topic_0000001822086048_p276015507019"></a>18</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p4760185016018"><a name="zh-cn_topic_0000001822086048_p4760185016018"></a><a name="zh-cn_topic_0000001822086048_p4760185016018"></a>芯片发布包中对应的交叉编译器</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p568417476136"><a name="zh-cn_topic_0000001822086048_p568417476136"></a><a name="zh-cn_topic_0000001822086048_p568417476136"></a>芯片发布包中对应的交叉编译器</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row933344520414"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p233420451447"><a name="zh-cn_topic_0000001822086048_p233420451447"></a><a name="zh-cn_topic_0000001822086048_p233420451447"></a>19</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p33344451845"><a name="zh-cn_topic_0000001822086048_p33344451845"></a><a name="zh-cn_topic_0000001822086048_p33344451845"></a>graphviz</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p168494761310"><a name="zh-cn_topic_0000001822086048_p168494761310"></a><a name="zh-cn_topic_0000001822086048_p168494761310"></a>graphviz</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row134511855122320"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p44528559231"><a name="zh-cn_topic_0000001822086048_p44528559231"></a><a name="zh-cn_topic_0000001822086048_p44528559231"></a>20</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p1452255162310"><a name="zh-cn_topic_0000001822086048_p1452255162310"></a><a name="zh-cn_topic_0000001822086048_p1452255162310"></a>unrar</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p645295512317"><a name="zh-cn_topic_0000001822086048_p645295512317"></a><a name="zh-cn_topic_0000001822086048_p645295512317"></a>unrar</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row131152522419"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p16115185142413"><a name="zh-cn_topic_0000001822086048_p16115185142413"></a><a name="zh-cn_topic_0000001822086048_p16115185142413"></a>21</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p9115145122410"><a name="zh-cn_topic_0000001822086048_p9115145122410"></a><a name="zh-cn_topic_0000001822086048_p9115145122410"></a>net-tools</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p19115145132411"><a name="zh-cn_topic_0000001822086048_p19115145132411"></a><a name="zh-cn_topic_0000001822086048_p19115145132411"></a>net-tools</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086048_row13900315162416"><td class="cellrowborder" valign="top" width="27.400000000000002%" headers="mcps1.2.4.1.1 mcps1.2.4.2.1 mcps1.2.4.2.2 "><p id="zh-cn_topic_0000001822086048_p9900131552417"><a name="zh-cn_topic_0000001822086048_p9900131552417"></a><a name="zh-cn_topic_0000001822086048_p9900131552417"></a>22</p>
</td>
<td class="cellrowborder" valign="top" width="39.879999999999995%" headers="mcps1.2.4.1.2 mcps1.2.4.2.3 "><p id="zh-cn_topic_0000001822086048_p119001715182416"><a name="zh-cn_topic_0000001822086048_p119001715182416"></a><a name="zh-cn_topic_0000001822086048_p119001715182416"></a>/</p>
</td>
<td class="cellrowborder" valign="top" width="32.72%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086048_p8900171517241"><a name="zh-cn_topic_0000001822086048_p8900171517241"></a><a name="zh-cn_topic_0000001822086048_p8900171517241"></a>libgl1-mesa-dev</p>
</td>
</tr>
</tbody>
</table>

#### 操作步骤<a name="ZH-CN_TOPIC_0000002055976856"></a>

TinyML工具在运行时需要和远程单板进行交互，涉及到的交互路径包含有安装TinyML工具的Python环境路径与配置文件中所配置的common\["work\_dir"\]配置项，所以在Docker环境下安装TinyML时需进行如下操作：

1.  Docker基础镜像检查与准备；
    1.  用户在终端输入以下命令可查看基础镜像是否存在

        ```
        docker images | grep ubuntu
        ```

        **图 1**  Docker基础镜像检查示例图<a name="zh-cn_topic_0000001868885697_fig1764343211502"></a>  
        ![](figures/Docker基础镜像检查示例图.png "Docker基础镜像检查示例图")

    2.  如果不存在ubuntu:XX.XX镜像请准备

2.  宿主机创建容器挂载路径；
    1.  需在宿主机创建用于挂载容器内Miniconda安装路径与配置项common\["work\_dir"\]工作空间的路径，例如：/home/tinyml/miniconda3和/home/tinyml/work\_dirs
    2.  确保上述创建的路径已正确配置NFS服务并可正常访问。如需配置nfs服务，请参考[最低硬件要求](#ZH-CN_TOPIC_0000002055976848)章节[表1](#zh-cn_topic_0000001822245888_table379mcpsimp)“操作系统”项备注。

3.  运行容器；

    使用docker run命令运行容器时，使用-v参数对步骤1中创建的宿主机路径与容器内路径进行挂载，示例如下:

    ```
    docker run --name ${container_name} -itd -v /home/tinyml/miniconda3:/home/tinyml/miniconda3 -v /home/tinyml/work_dirs:/home/tinyml/work_dirs --ipc=host --gpus all ubuntu:xx.xx
    ```

    **表 1**  运行容器命令参数说明

    <a name="zh-cn_topic_0000001868885697_table470183516545"></a>
    <table><thead align="left"><tr id="zh-cn_topic_0000001868885697_row17691535125413"><th class="cellrowborder" valign="top" width="25.380000000000003%" id="mcps1.2.3.1.1"><p id="zh-cn_topic_0000001868885697_p16963520547"><a name="zh-cn_topic_0000001868885697_p16963520547"></a><a name="zh-cn_topic_0000001868885697_p16963520547"></a><strong id="zh-cn_topic_0000001868885697_b269103510541"><a name="zh-cn_topic_0000001868885697_b269103510541"></a><a name="zh-cn_topic_0000001868885697_b269103510541"></a>参数</strong></p>
    </th>
    <th class="cellrowborder" valign="top" width="74.62%" id="mcps1.2.3.1.2"><p id="zh-cn_topic_0000001868885697_p369635185412"><a name="zh-cn_topic_0000001868885697_p369635185412"></a><a name="zh-cn_topic_0000001868885697_p369635185412"></a><strong id="zh-cn_topic_0000001868885697_b13691035135416"><a name="zh-cn_topic_0000001868885697_b13691035135416"></a><a name="zh-cn_topic_0000001868885697_b13691035135416"></a>说明</strong></p>
    </th>
    </tr>
    </thead>
    <tbody><tr id="zh-cn_topic_0000001868885697_row57083595411"><td class="cellrowborder" valign="top" width="25.380000000000003%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001868885697_p17691635115412"><a name="zh-cn_topic_0000001868885697_p17691635115412"></a><a name="zh-cn_topic_0000001868885697_p17691635115412"></a>--name ${container_name}</p>
    </td>
    <td class="cellrowborder" valign="top" width="74.62%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001868885697_p126915359548"><a name="zh-cn_topic_0000001868885697_p126915359548"></a><a name="zh-cn_topic_0000001868885697_p126915359548"></a>为容器指定一个名称</p>
    </td>
    </tr>
    <tr id="zh-cn_topic_0000001868885697_row187015359546"><td class="cellrowborder" valign="top" width="25.380000000000003%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001868885697_p1070153510549"><a name="zh-cn_topic_0000001868885697_p1070153510549"></a><a name="zh-cn_topic_0000001868885697_p1070153510549"></a>-itd</p>
    </td>
    <td class="cellrowborder" valign="top" width="74.62%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001868885697_p870203545420"><a name="zh-cn_topic_0000001868885697_p870203545420"></a><a name="zh-cn_topic_0000001868885697_p870203545420"></a>-i：以交互模式运行容器</p>
    <p id="zh-cn_topic_0000001868885697_p137019359540"><a name="zh-cn_topic_0000001868885697_p137019359540"></a><a name="zh-cn_topic_0000001868885697_p137019359540"></a>-t：为容器重新分配一个伪输入终端</p>
    <p id="zh-cn_topic_0000001868885697_p1470103512542"><a name="zh-cn_topic_0000001868885697_p1470103512542"></a><a name="zh-cn_topic_0000001868885697_p1470103512542"></a>-d：后台运行容器，并返回容器ID</p>
    </td>
    </tr>
    <tr id="zh-cn_topic_0000001868885697_row1470135205414"><td class="cellrowborder" valign="top" width="25.380000000000003%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001868885697_p157013352547"><a name="zh-cn_topic_0000001868885697_p157013352547"></a><a name="zh-cn_topic_0000001868885697_p157013352547"></a>-v</p>
    </td>
    <td class="cellrowborder" valign="top" width="74.62%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001868885697_p270143545413"><a name="zh-cn_topic_0000001868885697_p270143545413"></a><a name="zh-cn_topic_0000001868885697_p270143545413"></a>挂载宿主机路径到容器路径</p>
    </td>
    </tr>
    <tr id="zh-cn_topic_0000001868885697_row1287724615424"><td class="cellrowborder" valign="top" width="25.380000000000003%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001868885697_p1287712463423"><a name="zh-cn_topic_0000001868885697_p1287712463423"></a><a name="zh-cn_topic_0000001868885697_p1287712463423"></a>--ipc=host</p>
    </td>
    <td class="cellrowborder" valign="top" width="74.62%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001868885697_p1987714615429"><a name="zh-cn_topic_0000001868885697_p1987714615429"></a><a name="zh-cn_topic_0000001868885697_p1987714615429"></a>在容器中使用宿主机的 IPC 通信命名空间，达到容器使用宿主机全部共享内存目的。</p>
    </td>
    </tr>
    <tr id="zh-cn_topic_0000001868885697_row177083514542"><td class="cellrowborder" valign="top" width="25.380000000000003%" headers="mcps1.2.3.1.1 "><p id="zh-cn_topic_0000001868885697_p37012356545"><a name="zh-cn_topic_0000001868885697_p37012356545"></a><a name="zh-cn_topic_0000001868885697_p37012356545"></a>--gpus all</p>
    </td>
    <td class="cellrowborder" valign="top" width="74.62%" headers="mcps1.2.3.1.2 "><p id="zh-cn_topic_0000001868885697_p7701335195419"><a name="zh-cn_topic_0000001868885697_p7701335195419"></a><a name="zh-cn_topic_0000001868885697_p7701335195419"></a>指定容器可使用GPU，示例中为all，即使用所有显卡</p>
    </td>
    </tr>
    </tbody>
    </table>

4.  进入容器；

    ```
    docker exec -it ${container_name} /bin/bash
    ```

5.  安装容器环境依赖包，下述命令以Hi3516CV610为例；

    ```
    apt-get update
    apt-get install -y gcc g++ cmake make unzip libglib2.0-0 libsm6 libxrender1 libxext6 vim iputils-ping libssl-dev wget graphviz unrar net-tools libgl1-mesa-dev
    ```

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >如果命令执行报错，请检查网络是否连接或者检查apt源是否配置正确。
    >依赖包安装完成之后，请检查版本是否与[表1](#zh-cn_topic_0000001822086048_table920461892111)中的需求是否一致，如不一致，请安装指定版本。

6.  在容器内环境挂载路径（例如：/home/tinyml/miniconda3）中参考[软件要求](#ZH-CN_TOPIC_0000002055818548)安装Miniconda；
7.  按照[安装步骤](#ZH-CN_TOPIC_0000002055976852)章节安装TinyML；
8.  运行TinyML任务。

    运行TinyML任务时，配置文件中的common\["work\_dir"\]配置项需配置为工作空间挂载路径（例如：/home/tinyml/work\_dirs/xxx）。

## 卸载<a name="ZH-CN_TOPIC_0000002055818556"></a>

-   **[卸载TinyML](#ZH-CN_TOPIC_0000002091975805)**  

-   **[卸载整个环境](#ZH-CN_TOPIC_0000002091857225)**  

### 卸载TinyML<a name="ZH-CN_TOPIC_0000002091975805"></a>

```
conda activate tinyml
pip uninstall tinyml
```

### 卸载整个环境<a name="ZH-CN_TOPIC_0000002091857225"></a>

```
conda activate base
conda remove -n tinyml --all
```

## 升级<a name="ZH-CN_TOPIC_0000002055976860"></a>

```
pip uninstall tinyml
pip install tinyml-<version>-py3-none-any.whl
```

# tinyml\_cmd使用<a name="ZH-CN_TOPIC_0000002055818560"></a>

-   **[tinyml\_cmd介绍](#ZH-CN_TOPIC_0000002091975809)**  

-   **[tinyml\_cmd指令格式](#ZH-CN_TOPIC_0000002091857229)**  

-   **[tinyml\_cmd指令说明](#ZH-CN_TOPIC_0000002055976864)**  

-   **[快速开始](#ZH-CN_TOPIC_0000002055818564)**  

## tinyml\_cmd介绍<a name="ZH-CN_TOPIC_0000002091975809"></a>

通过本文档“[安装](#ZH-CN_TOPIC_0000002091857213)”章节，会在当前虚拟环境中生成tinyml\_cmd命令行工具，用户可使用该工具快速开始模型开发。

## tinyml\_cmd指令格式<a name="ZH-CN_TOPIC_0000002091857229"></a>

```
tinyml_cmd -t xxx -p yyy
```

注意：如tinyml\_cmd运行过程中占用过多的CPU资源，导致系统运行变慢，可通过以下方式限定tinyml\_cmd的CPU占用，示例中0-64则表示tinyml\_cmd 只会占用0-64号CPU：

```
taskset -c 0-64 tinyml_cmd -t xxx -p yyy
```

## tinyml\_cmd指令说明<a name="ZH-CN_TOPIC_0000002055976864"></a>

**表 1**  tinyml\_cmd指令说明

<a name="zh-cn_topic_0000001822086088_table113mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086088_row121mcpsimp"><th class="cellrowborder" valign="top" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p123mcpsimp"><a name="zh-cn_topic_0000001822086088_p123mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p123mcpsimp"></a>参数名称</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p125mcpsimp"><a name="zh-cn_topic_0000001822086088_p125mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p125mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p127mcpsimp"><a name="zh-cn_topic_0000001822086088_p127mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p127mcpsimp"></a>可选值及说明</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086088_row128mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p130mcpsimp"><a name="zh-cn_topic_0000001822086088_p130mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p130mcpsimp"></a>-h, --help</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p132mcpsimp"><a name="zh-cn_topic_0000001822086088_p132mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p132mcpsimp"></a>查看tinyml_cmd帮助信息</p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p134mcpsimp"><a name="zh-cn_topic_0000001822086088_p134mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p134mcpsimp"></a>-</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row136mcpsimp"><td class="cellrowborder" rowspan="5" valign="top" width="15%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p138mcpsimp"><a name="zh-cn_topic_0000001822086088_p138mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p138mcpsimp"></a>-t, --tool</p>
<p id="zh-cn_topic_0000001822086088_p73797134257"><a name="zh-cn_topic_0000001822086088_p73797134257"></a><a name="zh-cn_topic_0000001822086088_p73797134257"></a></p>
<p id="zh-cn_topic_0000001822086088_p1155412268192"><a name="zh-cn_topic_0000001822086088_p1155412268192"></a><a name="zh-cn_topic_0000001822086088_p1155412268192"></a></p>
</td>
<td class="cellrowborder" rowspan="5" valign="top" width="31%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p140mcpsimp"><a name="zh-cn_topic_0000001822086088_p140mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p140mcpsimp"></a>指定TinyML工具类型</p>
</td>
<td class="cellrowborder" valign="top" width="13%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p142mcpsimp"><a name="zh-cn_topic_0000001822086088_p142mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p142mcpsimp"></a>search</p>
</td>
<td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p144mcpsimp"><a name="zh-cn_topic_0000001822086088_p144mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p144mcpsimp"></a>搜索</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row145mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p147mcpsimp"><a name="zh-cn_topic_0000001822086088_p147mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p147mcpsimp"></a>prune</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p149mcpsimp"><a name="zh-cn_topic_0000001822086088_p149mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p149mcpsimp"></a>剪枝</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row150mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p152mcpsimp"><a name="zh-cn_topic_0000001822086088_p152mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p152mcpsimp"></a>finetune</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p154mcpsimp"><a name="zh-cn_topic_0000001822086088_p154mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p154mcpsimp"></a>微调</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row155mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p157mcpsimp"><a name="zh-cn_topic_0000001822086088_p157mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p157mcpsimp"></a>eval</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p159mcpsimp"><a name="zh-cn_topic_0000001822086088_p159mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p159mcpsimp"></a>评估</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row12554142691910"><td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822086088_p155462621916"><a name="zh-cn_topic_0000001822086088_p155462621916"></a><a name="zh-cn_topic_0000001822086088_p155462621916"></a>注意：Hi3516CV610暂不支持search、prune工具类型</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row160mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p162mcpsimp"><a name="zh-cn_topic_0000001822086088_p162mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p162mcpsimp"></a>-p, --path</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p164mcpsimp"><a name="zh-cn_topic_0000001822086088_p164mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p164mcpsimp"></a>指定配置文件路径</p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.5.1.3 "><a name="zh-cn_topic_0000001822086088_ol410255124015"></a><a name="zh-cn_topic_0000001822086088_ol410255124015"></a><ol id="zh-cn_topic_0000001822086088_ol410255124015"><li xml:lang="en-US">可使用相对路径（相对于tinyml_cmd执行所在目录的路径）或绝对路径。</li><li xml:lang="en-US">配置文件中的配置项及说明请查阅“<a href="#ZH-CN_TOPIC_0000002091975813">配置文件说明</a>”部分。</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row5416103319526"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822086088_p341717331525"><a name="zh-cn_topic_0000001822086088_p341717331525"></a><a name="zh-cn_topic_0000001822086088_p341717331525"></a>-r，--resume</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822086088_p8813498594"><a name="zh-cn_topic_0000001822086088_p8813498594"></a><a name="zh-cn_topic_0000001822086088_p8813498594"></a>断点恢复</p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822086088_p1579955594119"><a name="zh-cn_topic_0000001822086088_p1579955594119"></a><a name="zh-cn_topic_0000001822086088_p1579955594119"></a>指令格式：</p>
<pre class="codeblock" id="zh-cn_topic_0000001822086088_codeblock586020237355"><a name="zh-cn_topic_0000001822086088_codeblock586020237355"></a><a name="zh-cn_topic_0000001822086088_codeblock586020237355"></a>tinyml_cmd -t xxx -p yyy -r</pre>
<p id="zh-cn_topic_0000001822086088_p01785472354"><a name="zh-cn_topic_0000001822086088_p01785472354"></a><a name="zh-cn_topic_0000001822086088_p01785472354"></a>仅search，prune，finetune支持断点恢复。断点恢复配置文件较原配置文件只可修改以下参数：<a href="#zh-cn_topic_0000001822086040_p1796mcpsimp">gpu_id</a>，<a href="#zh-cn_topic_0000001822086040_p1804mcpsimp">ddp_master_port</a>，<a href="#zh-cn_topic_0000001868885717_p1967mcpsimp">board_info</a>，<a href="#zh-cn_topic_0000001868885717_p1975mcpsimp">server_ip</a>，<a href="#zh-cn_topic_0000001822245924_p1156mcpsimp">num_workers</a>，<a href="#zh-cn_topic_0000001822245924_p1163mcpsimp">cache_images</a>。</p>
<p id="zh-cn_topic_0000001822086088_p186831150181514"><a name="zh-cn_topic_0000001822086088_p186831150181514"></a><a name="zh-cn_topic_0000001822086088_p186831150181514"></a>注意：search，prune，finetune中的auto_hp环节仅在不报错的情况下支持断点恢复。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row169mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p171mcpsimp"><a name="zh-cn_topic_0000001822086088_p171mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p171mcpsimp"></a>-v，--version</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p173mcpsimp"><a name="zh-cn_topic_0000001822086088_p173mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p173mcpsimp"></a>查看TinyML版本号</p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p175mcpsimp"><a name="zh-cn_topic_0000001822086088_p175mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p175mcpsimp"></a>版本信息格式：TinyML版本号_时间戳_芯片平台</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row65511025144419"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822086088_p25511725184415"><a name="zh-cn_topic_0000001822086088_p25511725184415"></a><a name="zh-cn_topic_0000001822086088_p25511725184415"></a>env</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822086088_p16551172584411"><a name="zh-cn_topic_0000001822086088_p16551172584411"></a><a name="zh-cn_topic_0000001822086088_p16551172584411"></a>TinyML环境配置</p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822086088_p95425348463"><a name="zh-cn_topic_0000001822086088_p95425348463"></a><a name="zh-cn_topic_0000001822086088_p95425348463"></a>详见<a href="#zh-cn_topic_0000001822086088_table1531712238473">表2</a></p>
</td>
</tr>
</tbody>
</table>

**表 2**  tinyml\_cmd env指令说明

<a name="zh-cn_topic_0000001822086088_table1531712238473"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086088_row231742314715"><th class="cellrowborder" valign="top" width="15.161516151615162%" id="mcps1.2.4.1.1"><p id="zh-cn_topic_0000001822086088_p13177238474"><a name="zh-cn_topic_0000001822086088_p13177238474"></a><a name="zh-cn_topic_0000001822086088_p13177238474"></a>参数名称</p>
</th>
<th class="cellrowborder" valign="top" width="30.733073307330734%" id="mcps1.2.4.1.2"><p id="zh-cn_topic_0000001822086088_p1317122384710"><a name="zh-cn_topic_0000001822086088_p1317122384710"></a><a name="zh-cn_topic_0000001822086088_p1317122384710"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="54.10541054105411%" id="mcps1.2.4.1.3"><p id="zh-cn_topic_0000001822086088_p20317172334714"><a name="zh-cn_topic_0000001822086088_p20317172334714"></a><a name="zh-cn_topic_0000001822086088_p20317172334714"></a>可选值及说明</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086088_row6317023174712"><td class="cellrowborder" valign="top" width="15.161516151615162%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001822086088_p19317923144717"><a name="zh-cn_topic_0000001822086088_p19317923144717"></a><a name="zh-cn_topic_0000001822086088_p19317923144717"></a>-h, --help</p>
</td>
<td class="cellrowborder" valign="top" width="30.733073307330734%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086088_p431716238478"><a name="zh-cn_topic_0000001822086088_p431716238478"></a><a name="zh-cn_topic_0000001822086088_p431716238478"></a>查看TinyML环境配置的帮助信息</p>
</td>
<td class="cellrowborder" valign="top" width="54.10541054105411%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001822086088_p163172238478"><a name="zh-cn_topic_0000001822086088_p163172238478"></a><a name="zh-cn_topic_0000001822086088_p163172238478"></a>-</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row133171237473"><td class="cellrowborder" valign="top" width="15.161516151615162%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001822086088_p931752315471"><a name="zh-cn_topic_0000001822086088_p931752315471"></a><a name="zh-cn_topic_0000001822086088_p931752315471"></a>--list</p>
</td>
<td class="cellrowborder" valign="top" width="30.733073307330734%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086088_p5317112374718"><a name="zh-cn_topic_0000001822086088_p5317112374718"></a><a name="zh-cn_topic_0000001822086088_p5317112374718"></a>查看TinyML环境配置项列表</p>
</td>
<td class="cellrowborder" valign="top" width="54.10541054105411%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001822086088_p43183236471"><a name="zh-cn_topic_0000001822086088_p43183236471"></a><a name="zh-cn_topic_0000001822086088_p43183236471"></a>指令说明：tinyml_cmd env --list</p>
<p id="zh-cn_topic_0000001822086088_p166831710101610"><a name="zh-cn_topic_0000001822086088_p166831710101610"></a><a name="zh-cn_topic_0000001822086088_p166831710101610"></a>注意：当前只支持<a href="#zh-cn_topic_0000001822086088_p4321325171412">filter_third_party_warnings</a>，用来配置第三方warning信息是否打印。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086088_row1712112515117"><td class="cellrowborder" valign="top" width="15.161516151615162%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001822086088_p18712142535114"><a name="zh-cn_topic_0000001822086088_p18712142535114"></a><a name="zh-cn_topic_0000001822086088_p18712142535114"></a>--variable</p>
</td>
<td class="cellrowborder" valign="top" width="30.733073307330734%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086088_p7712192519516"><a name="zh-cn_topic_0000001822086088_p7712192519516"></a><a name="zh-cn_topic_0000001822086088_p7712192519516"></a>查看或修改TinyML环境配置项</p>
</td>
<td class="cellrowborder" valign="top" width="54.10541054105411%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001822086088_p1771282510518"><a name="zh-cn_topic_0000001822086088_p1771282510518"></a><a name="zh-cn_topic_0000001822086088_p1771282510518"></a>查看环境配置项信息：</p>
<p id="zh-cn_topic_0000001822086088_p1369425335116"><a name="zh-cn_topic_0000001822086088_p1369425335116"></a><a name="zh-cn_topic_0000001822086088_p1369425335116"></a>tinyml_cmd env --variable 环境配置项关键字</p>
<p id="zh-cn_topic_0000001822086088_p0620119161415"><a name="zh-cn_topic_0000001822086088_p0620119161415"></a><a name="zh-cn_topic_0000001822086088_p0620119161415"></a>示例：查看base_config中第三方warning信息是否打印：</p>
<p id="zh-cn_topic_0000001822086088_p1461132351511"><a name="zh-cn_topic_0000001822086088_p1461132351511"></a><a name="zh-cn_topic_0000001822086088_p1461132351511"></a>tinyml_cmd env --variable base_config.filter_third_party_warnings</p>
<p id="zh-cn_topic_0000001822086088_p10288162313547"><a name="zh-cn_topic_0000001822086088_p10288162313547"></a><a name="zh-cn_topic_0000001822086088_p10288162313547"></a>修改环境配置项：</p>
<p id="zh-cn_topic_0000001822086088_p47546366536"><a name="zh-cn_topic_0000001822086088_p47546366536"></a><a name="zh-cn_topic_0000001822086088_p47546366536"></a>tinyml_cmd env --variable 环境配置项关键字=环境配置项修改值</p>
<p id="zh-cn_topic_0000001822086088_p1636211126161"><a name="zh-cn_topic_0000001822086088_p1636211126161"></a><a name="zh-cn_topic_0000001822086088_p1636211126161"></a>示例：配置base_config中第三方warning信息不打印：</p>
<p id="zh-cn_topic_0000001822086088_p43621812141620"><a name="zh-cn_topic_0000001822086088_p43621812141620"></a><a name="zh-cn_topic_0000001822086088_p43621812141620"></a>tinyml_cmd env --variable base_config.filter_third_party_warnings=True</p>
</td>
</tr>
</tbody>
</table>

**表 3**  env base\_config参数

<a name="zh-cn_topic_0000001822086088_table8321225141410"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086088_row232152515146"><th class="cellrowborder" valign="top" width="33.33333333333333%" id="mcps1.2.4.1.1"><p id="zh-cn_topic_0000001822086088_p13329257146"><a name="zh-cn_topic_0000001822086088_p13329257146"></a><a name="zh-cn_topic_0000001822086088_p13329257146"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="33.33333333333333%" id="mcps1.2.4.1.2"><p id="zh-cn_topic_0000001822086088_p18324257142"><a name="zh-cn_topic_0000001822086088_p18324257142"></a><a name="zh-cn_topic_0000001822086088_p18324257142"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="33.33333333333333%" id="mcps1.2.4.1.3"><p id="zh-cn_topic_0000001822086088_p832925171415"><a name="zh-cn_topic_0000001822086088_p832925171415"></a><a name="zh-cn_topic_0000001822086088_p832925171415"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086088_row63215255143"><td class="cellrowborder" valign="top" width="33.33333333333333%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001822086088_p4321325171412"><a name="zh-cn_topic_0000001822086088_p4321325171412"></a><a name="zh-cn_topic_0000001822086088_p4321325171412"></a>filter_third_party_warnings</p>
</td>
<td class="cellrowborder" valign="top" width="33.33333333333333%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086088_p1962mcpsimp"><a name="zh-cn_topic_0000001822086088_p1962mcpsimp"></a><a name="zh-cn_topic_0000001822086088_p1962mcpsimp"></a>True，False</p>
</td>
<td class="cellrowborder" valign="top" width="33.33333333333333%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001822086088_p1321625111413"><a name="zh-cn_topic_0000001822086088_p1321625111413"></a><a name="zh-cn_topic_0000001822086088_p1321625111413"></a>第三方warning信息是否打印</p>
</td>
</tr>
</tbody>
</table>

## 快速开始<a name="ZH-CN_TOPIC_0000002055818564"></a>

本章节以搜索二维码检测模型为样例，让您快速了解TinyML开发模型的过程。在$\{TINYML\_ROOT\}/sample/qrcode\_detect目录下存放了搜索二维码检测模型所需的数据和配置文件。具体步骤如下：

1.  单板准备
    1.  烧写好单板镜像，并启动单板；
    2.  配置IP；
    3.  启动SSH服务；
    4.  加载mpp的ko，加载完毕后请使用lsmod命令查看ot\_svp\_nnn\(后缀nnn根据发布包内文件的实际名称进行修改\)是否加载，如无则手动加载此ko ;
    5.  添加动态库环境变量：将如下代码复制到/etc/profile中，$\{mpp\}为SDK包里的mpp在单板的位置，请根据实际位置进行替换：

        ```
        export LD_LIBRARY_PATH=${mpp}/out/lib:${mpp}/out/lib/svp_nnn  #(后缀nnn根据发布包内文件的实际名称进行修改)
        ```

    1.  板端执行：

        ```
        source /etc/profile
        ```

2.  进入sample目录：

    ```
    cd ${TINYML_ROOT}/sample/qrcode_detect
    ```

3.  首先补齐finetune\_qrcode\_detect.py文件中prof信息。保存后运行二维码检测模型训练任务（此步骤需要一定时间，请等待任务运行结束）：

    ```
    tinyml_cmd -t finetune -p finetune_qrcode_detect.py
    ```

    >![](public_sys-resources/icon-caution.gif) **注意：** 
    >对于小数据集，网络训练前期还未收敛，精度可能较低，出现mAP、mAR趋近于零是正常现象；可通过调小samples\_per\_gpu和gpu数量，加快小数据集的收敛速度，可在较少的轮次训练后达到可观的精度。

4.  任务运行结束后，会在当前目录下生成finetune\_workspace（该目录为配置文件finetune\_qrcode\_detect.py所配置的“work\_dir”）目录，其目录结构如下：

    ```
    finetune_workspace
     ├── deploy
     │      ├── best_model_description.json  #模型描述文件，文件中保存了模型的效果与性能数据，详见best_model_description.json文件说明。
     │      ├── board  #板端推理工程
     │      │      ├── build.sh  # 板端工程编译构建脚本
     │      │      ├── code  #板端推理代码
     │      │      │      ├── CMakeLists.txt
     │      │      │      ├── BaseModelConfig.cpp
     │      │      │      ├── BaseModelConfig.h
     │      │      │      ├── ModelConfig.cpp
     │      │      │      ├── ModelConfig.h
     │      │      │      ├── PostProcess.cpp
     │      │      │      ├── PostProcess.h
     │      │      │      ├── DeployEngine.cpp
     │      │      │      ├── DeployEngine.h
     │      │      │      ├── main.cpp
     │      │      │      ├── Utils.cpp
     │      │      │      └── Utils.h
     │      │      ├── data  #板端推理所依赖的数据
     │      │      │      ├── best.om  #板端模型文件
     │      │      │      ├── model.cfg  #板端模型配置文件
     │      │      │      └── sample_input.yuv  #板端推理样例图片
     │      │      ├── tool  #可视化脚本工具
     │      │      │      ├── draw_box.py  #检测及旋转框检测任务特有，板端推理结果可视化脚本
     │      │      └── readme_zh.txt
     │      └── pc  #pc推理工程
     │              ├── code  #pc端推理代码
     │              │      └── detect.py
     │              ├── data  #pc端推理所依赖的数据
     │              │      ├── best.checkpoint  #pc端模型
     │              │      └── sample_input.jpg  #pc端推理样例图片
     │              └── readme_zh.txt
     └── dataset_analysis
             ├── trainsets  #训练集数据分析结果
             │      ├── dataset_0  #0号数据集分析结果
             │      │      ├── xxx_num_of_classes.png  #数据集类别分布饼状图
             │      │      ├── xxx_num_of_classes.txt  #数据集类别分布信息列表
             │      │      ├── vis_sample_xxx.jpg  #数据集可视化样例，仅检测任务有可视化样例
             │      │      ├── image_missing_info.txt  #图片缺失信息，若无图片缺失则不生成该文件
             │      │      ├── anno_missing_info.txt  #标注缺失信息，若无标注缺失则不生成该文件
             │      │      └── invalid_info.txt  #数据集中的非法数据信息，若无非法数据则不生成该文件
             │      └── data_summary  #所有训练数据集的统计信息
             │              ├── xxx_num_of_classes.png  #数据集类别分布饼状图
             │              └── xxx_num_of_classes.txt  #数据集类别分布信息列表
             └── testsets  #测试集数据分析结果
                     ├── dataset_0  #0号数据集分析结果，目录结构同trainsets中的dataset_0分析结果
                     └── data_summary  #所有测试数据集的统计信息
                             ├── xxx_num_of_classes.png  #数据集类别分布饼状图
                             └── xxx_num_of_classes.txt  #数据集类别分布信息列表
    ```

5.  运行pc端推理代码，执行完毕后便生成推理结果图片out\_sample\_input.jpg：

    ```
    cd ${TINYML_ROOT}/sample/qrcode_detect/finetune_workspace/deploy/pc/code
    python detect.py -c ../data/best.checkpoint -i ../data/sample_input.jpg
    ```

    >![](public_sys-resources/icon-notice.gif) **须知：** 
    >不同模型生成的PC端推理代码用法不一样，具体用法参考步骤4目录下的pc推理工程使用指南readme\_zh.txt。

6.  运行board端推理代码：

    根据《readme\_zh.txt》完成board推理程序的编译，并在board端完成样例图片的推理。

7.  在服务器端运行draw\_box.py，对board端推理结果进行可视化，对检测出来的结果画上框，并标注出其类别：

    ```
    cd ${TINYML_ROOT}/sample/qrcode_detect/finetune_workspace/deploy/board/tool
    python draw_box.py  -i ../../pc/data/sample_input.jpg -r ../output/sample_input_result.txt
    ```

8.  另外sample中还提供了prune\_qrcode\_detect.py，finetune\_qrcode\_detect.py和eval\_qrcode\_detect.py配置文件，帮您快速了解剪枝、微调、评估的功能。

    >![](public_sys-resources/icon-notice.gif) **须知：** 
    >该sample支持的任务类型，以sample中提供的配置文件为准。

# 配置文件说明<a name="ZH-CN_TOPIC_0000002091975813"></a>

本章节将介绍TinyML工具的配置参数。TinyML是基于配置文件的自动机器学习框架，所以掌握各配置参数的含义对开发模型尤为重要，请您务必阅读。为了便于使用，TinyML在$\{TINYML\_ROOT\}/configs目录下提供了默认配置文件，您可基于此做一些必要修改（见[Table 4](#zh-cn_topic_0000001868925529_table285mcpsimp)）来快速进行模型开发。默认配置文件列表如[Table 2](#zh-cn_topic_0000001868925529_table178mcpsimp)所示。

**表 1**  配置目录说明

<a name="zh-cn_topic_0000001868925529_table57638413162"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925529_row137649461613"><th class="cellrowborder" valign="top" width="21.14%" id="mcps1.2.4.1.1"><p id="zh-cn_topic_0000001868925529_p1176415451614"><a name="zh-cn_topic_0000001868925529_p1176415451614"></a><a name="zh-cn_topic_0000001868925529_p1176415451614"></a>目录名</p>
</th>
<th class="cellrowborder" valign="top" width="32.62%" id="mcps1.2.4.1.2"><p id="zh-cn_topic_0000001868925529_p4824134911715"><a name="zh-cn_topic_0000001868925529_p4824134911715"></a><a name="zh-cn_topic_0000001868925529_p4824134911715"></a>任务类型</p>
</th>
<th class="cellrowborder" valign="top" width="46.239999999999995%" id="mcps1.2.4.1.3"><p id="zh-cn_topic_0000001868925529_p576424101612"><a name="zh-cn_topic_0000001868925529_p576424101612"></a><a name="zh-cn_topic_0000001868925529_p576424101612"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925529_row376444191616"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p1876464161613"><a name="zh-cn_topic_0000001868925529_p1876464161613"></a><a name="zh-cn_topic_0000001868925529_p1876464161613"></a>classification_v1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p18824749141717"><a name="zh-cn_topic_0000001868925529_p18824749141717"></a><a name="zh-cn_topic_0000001868925529_p18824749141717"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p076411413169"><a name="zh-cn_topic_0000001868925529_p076411413169"></a><a name="zh-cn_topic_0000001868925529_p076411413169"></a>该文件夹下存放ClassificationV1模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row586218535477"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p1186335364710"><a name="zh-cn_topic_0000001868925529_p1186335364710"></a><a name="zh-cn_topic_0000001868925529_p1186335364710"></a>classification_v1_1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p086315314717"><a name="zh-cn_topic_0000001868925529_p086315314717"></a><a name="zh-cn_topic_0000001868925529_p086315314717"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p12863115316471"><a name="zh-cn_topic_0000001868925529_p12863115316471"></a><a name="zh-cn_topic_0000001868925529_p12863115316471"></a>该文件夹下存放ClassificationV1_1模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row8767151014475"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p17597141894715"><a name="zh-cn_topic_0000001868925529_p17597141894715"></a><a name="zh-cn_topic_0000001868925529_p17597141894715"></a>classification_v1_2</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p1059715180479"><a name="zh-cn_topic_0000001868925529_p1059715180479"></a><a name="zh-cn_topic_0000001868925529_p1059715180479"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p1959781854712"><a name="zh-cn_topic_0000001868925529_p1959781854712"></a><a name="zh-cn_topic_0000001868925529_p1959781854712"></a>该文件夹下存放ClassificationV1_2模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row177901239171911"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p4788134061918"><a name="zh-cn_topic_0000001868925529_p4788134061918"></a><a name="zh-cn_topic_0000001868925529_p4788134061918"></a>classification_v1_3</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p1478854081920"><a name="zh-cn_topic_0000001868925529_p1478854081920"></a><a name="zh-cn_topic_0000001868925529_p1478854081920"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p15788154041919"><a name="zh-cn_topic_0000001868925529_p15788154041919"></a><a name="zh-cn_topic_0000001868925529_p15788154041919"></a>该文件夹下存放ClassificationV1_3模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row1476414131611"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p776417417166"><a name="zh-cn_topic_0000001868925529_p776417417166"></a><a name="zh-cn_topic_0000001868925529_p776417417166"></a>classification_v2</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p12824349151718"><a name="zh-cn_topic_0000001868925529_p12824349151718"></a><a name="zh-cn_topic_0000001868925529_p12824349151718"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p1976484171617"><a name="zh-cn_topic_0000001868925529_p1976484171617"></a><a name="zh-cn_topic_0000001868925529_p1976484171617"></a>该文件夹下存放ClassificationV2模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row5245717122913"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p824521712910"><a name="zh-cn_topic_0000001868925529_p824521712910"></a><a name="zh-cn_topic_0000001868925529_p824521712910"></a>classification_v2_1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p18245201716299"><a name="zh-cn_topic_0000001868925529_p18245201716299"></a><a name="zh-cn_topic_0000001868925529_p18245201716299"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p172451717122919"><a name="zh-cn_topic_0000001868925529_p172451717122919"></a><a name="zh-cn_topic_0000001868925529_p172451717122919"></a>该文件夹下存放ClassificationV2_1模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row167646421619"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p10764164141614"><a name="zh-cn_topic_0000001868925529_p10764164141614"></a><a name="zh-cn_topic_0000001868925529_p10764164141614"></a>detection_v2</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p28241549191716"><a name="zh-cn_topic_0000001868925529_p28241549191716"></a><a name="zh-cn_topic_0000001868925529_p28241549191716"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p1276484181617"><a name="zh-cn_topic_0000001868925529_p1276484181617"></a><a name="zh-cn_topic_0000001868925529_p1276484181617"></a>该文件夹下存放DetectionV2模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row656116388554"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p35611638185520"><a name="zh-cn_topic_0000001868925529_p35611638185520"></a><a name="zh-cn_topic_0000001868925529_p35611638185520"></a>detection_v2_1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p8562113816558"><a name="zh-cn_topic_0000001868925529_p8562113816558"></a><a name="zh-cn_topic_0000001868925529_p8562113816558"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p056293817556"><a name="zh-cn_topic_0000001868925529_p056293817556"></a><a name="zh-cn_topic_0000001868925529_p056293817556"></a>该文件夹下存放DetectionV2_1模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row8597121183913"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p259821173918"><a name="zh-cn_topic_0000001868925529_p259821173918"></a><a name="zh-cn_topic_0000001868925529_p259821173918"></a>detection_v2_2</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p9598311103913"><a name="zh-cn_topic_0000001868925529_p9598311103913"></a><a name="zh-cn_topic_0000001868925529_p9598311103913"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p1659831111399"><a name="zh-cn_topic_0000001868925529_p1659831111399"></a><a name="zh-cn_topic_0000001868925529_p1659831111399"></a>该文件夹下存放DetectionV2_2模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row132321432162016"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p375012406208"><a name="zh-cn_topic_0000001868925529_p375012406208"></a><a name="zh-cn_topic_0000001868925529_p375012406208"></a>detection_v2_3</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p197501940162017"><a name="zh-cn_topic_0000001868925529_p197501940162017"></a><a name="zh-cn_topic_0000001868925529_p197501940162017"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p47507401203"><a name="zh-cn_topic_0000001868925529_p47507401203"></a><a name="zh-cn_topic_0000001868925529_p47507401203"></a>该文件夹下存放DetectionV2_3模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row15531103972018"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p11606841122014"><a name="zh-cn_topic_0000001868925529_p11606841122014"></a><a name="zh-cn_topic_0000001868925529_p11606841122014"></a>detection_v2_4</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p13606174162010"><a name="zh-cn_topic_0000001868925529_p13606174162010"></a><a name="zh-cn_topic_0000001868925529_p13606174162010"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p19606541102015"><a name="zh-cn_topic_0000001868925529_p19606541102015"></a><a name="zh-cn_topic_0000001868925529_p19606541102015"></a>该文件夹下存放DetectionV2_4模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row1653493532013"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p11530104232017"><a name="zh-cn_topic_0000001868925529_p11530104232017"></a><a name="zh-cn_topic_0000001868925529_p11530104232017"></a>detection_v2_5</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p25305422208"><a name="zh-cn_topic_0000001868925529_p25305422208"></a><a name="zh-cn_topic_0000001868925529_p25305422208"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p1953054252019"><a name="zh-cn_topic_0000001868925529_p1953054252019"></a><a name="zh-cn_topic_0000001868925529_p1953054252019"></a>该文件夹下存放DetectionV2_5模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row476416415166"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p13764124131614"><a name="zh-cn_topic_0000001868925529_p13764124131614"></a><a name="zh-cn_topic_0000001868925529_p13764124131614"></a>detection_v3</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p148254499173"><a name="zh-cn_topic_0000001868925529_p148254499173"></a><a name="zh-cn_topic_0000001868925529_p148254499173"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p177645431610"><a name="zh-cn_topic_0000001868925529_p177645431610"></a><a name="zh-cn_topic_0000001868925529_p177645431610"></a>该文件夹下存放DetectionV3模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row553317991814"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p1753313914186"><a name="zh-cn_topic_0000001868925529_p1753313914186"></a><a name="zh-cn_topic_0000001868925529_p1753313914186"></a>keypoint_detection_v1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p155332915187"><a name="zh-cn_topic_0000001868925529_p155332915187"></a><a name="zh-cn_topic_0000001868925529_p155332915187"></a>关键点检测</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p653349141811"><a name="zh-cn_topic_0000001868925529_p653349141811"></a><a name="zh-cn_topic_0000001868925529_p653349141811"></a>该文件夹下存放KeypointDetectionV1模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row1289822942120"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p147911130152118"><a name="zh-cn_topic_0000001868925529_p147911130152118"></a><a name="zh-cn_topic_0000001868925529_p147911130152118"></a>keypoint_detection_v1_1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p27916300211"><a name="zh-cn_topic_0000001868925529_p27916300211"></a><a name="zh-cn_topic_0000001868925529_p27916300211"></a>关键点检测</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p2791730192110"><a name="zh-cn_topic_0000001868925529_p2791730192110"></a><a name="zh-cn_topic_0000001868925529_p2791730192110"></a>该文件夹下存放KeypointDetectionV1_1模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row1014331414185"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p10143201431817"><a name="zh-cn_topic_0000001868925529_p10143201431817"></a><a name="zh-cn_topic_0000001868925529_p10143201431817"></a>obb_detection_v1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p51434145184"><a name="zh-cn_topic_0000001868925529_p51434145184"></a><a name="zh-cn_topic_0000001868925529_p51434145184"></a>旋转框检测</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p914317140183"><a name="zh-cn_topic_0000001868925529_p914317140183"></a><a name="zh-cn_topic_0000001868925529_p914317140183"></a>该文件夹下存放OBBDetectionV1模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row556318264523"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p14563112612524"><a name="zh-cn_topic_0000001868925529_p14563112612524"></a><a name="zh-cn_topic_0000001868925529_p14563112612524"></a>semantic_segmentation_v1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p15563026185219"><a name="zh-cn_topic_0000001868925529_p15563026185219"></a><a name="zh-cn_topic_0000001868925529_p15563026185219"></a>语义分割</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p115639268523"><a name="zh-cn_topic_0000001868925529_p115639268523"></a><a name="zh-cn_topic_0000001868925529_p115639268523"></a>该文件夹下存放SemanticSegmentationV1模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row3229151619480"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p7229916174819"><a name="zh-cn_topic_0000001868925529_p7229916174819"></a><a name="zh-cn_topic_0000001868925529_p7229916174819"></a>instance_segmentation_v1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p7229171612484"><a name="zh-cn_topic_0000001868925529_p7229171612484"></a><a name="zh-cn_topic_0000001868925529_p7229171612484"></a>实例分割</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p7229171644817"><a name="zh-cn_topic_0000001868925529_p7229171644817"></a><a name="zh-cn_topic_0000001868925529_p7229171644817"></a>该文件夹下存放InstanceSegmentationV1模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row4610845191919"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p177861946111919"><a name="zh-cn_topic_0000001868925529_p177861946111919"></a><a name="zh-cn_topic_0000001868925529_p177861946111919"></a>attribute_recognition_v1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p97860462196"><a name="zh-cn_topic_0000001868925529_p97860462196"></a><a name="zh-cn_topic_0000001868925529_p97860462196"></a>属性识别</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p20786446101915"><a name="zh-cn_topic_0000001868925529_p20786446101915"></a><a name="zh-cn_topic_0000001868925529_p20786446101915"></a>该文件夹下存放AttributeRecognitionV1模型相关的配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row1713812101916"><td class="cellrowborder" valign="top" width="21.14%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p41391118196"><a name="zh-cn_topic_0000001868925529_p41391118196"></a><a name="zh-cn_topic_0000001868925529_p41391118196"></a>recognition_v1</p>
</td>
<td class="cellrowborder" valign="top" width="32.62%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p813910113190"><a name="zh-cn_topic_0000001868925529_p813910113190"></a><a name="zh-cn_topic_0000001868925529_p813910113190"></a>人脸识别</p>
</td>
<td class="cellrowborder" valign="top" width="46.239999999999995%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p6139018198"><a name="zh-cn_topic_0000001868925529_p6139018198"></a><a name="zh-cn_topic_0000001868925529_p6139018198"></a>该文件夹下存放RecognitionV1模型相关的配置文件</p>
</td>
</tr>
</tbody>
</table>

**表 2**  默认配置文件

<a name="zh-cn_topic_0000001868925529_table178mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925529_row185mcpsimp"><th class="cellrowborder" valign="top" width="30%" id="mcps1.2.4.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p187mcpsimp"><a name="zh-cn_topic_0000001868925529_p187mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p187mcpsimp"></a>文件名</p>
</th>
<th class="cellrowborder" valign="top" width="29.020000000000003%" id="mcps1.2.4.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p189mcpsimp"><a name="zh-cn_topic_0000001868925529_p189mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p189mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="40.98%" id="mcps1.2.4.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p191mcpsimp"><a name="zh-cn_topic_0000001868925529_p191mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p191mcpsimp"></a>命令行</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925529_row192mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p194mcpsimp"><a name="zh-cn_topic_0000001868925529_p194mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p194mcpsimp"></a>eval.py</p>
</td>
<td class="cellrowborder" valign="top" width="29.020000000000003%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p196mcpsimp"><a name="zh-cn_topic_0000001868925529_p196mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p196mcpsimp"></a>评估模型效果</p>
</td>
<td class="cellrowborder" valign="top" width="40.98%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p198mcpsimp"><a name="zh-cn_topic_0000001868925529_p198mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p198mcpsimp"></a>tinyml_cmd -t eval -p eval.py</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row199mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p201mcpsimp"><a name="zh-cn_topic_0000001868925529_p201mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p201mcpsimp"></a>finetune.py</p>
</td>
<td class="cellrowborder" valign="top" width="29.020000000000003%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p203mcpsimp"><a name="zh-cn_topic_0000001868925529_p203mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p203mcpsimp"></a>微调模型</p>
</td>
<td class="cellrowborder" valign="top" width="40.98%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p205mcpsimp"><a name="zh-cn_topic_0000001868925529_p205mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p205mcpsimp"></a>tinyml_cmd -t finetune -p finetune.py</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row206mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p208mcpsimp"><a name="zh-cn_topic_0000001868925529_p208mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p208mcpsimp"></a>prune.py</p>
</td>
<td class="cellrowborder" valign="top" width="29.020000000000003%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p210mcpsimp"><a name="zh-cn_topic_0000001868925529_p210mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p210mcpsimp"></a>裁剪模型，如不存在则代表该类型模型不支持该功能</p>
</td>
<td class="cellrowborder" valign="top" width="40.98%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p212mcpsimp"><a name="zh-cn_topic_0000001868925529_p212mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p212mcpsimp"></a>tinyml_cmd -t prune -p prune.py</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row213mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p215mcpsimp"><a name="zh-cn_topic_0000001868925529_p215mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p215mcpsimp"></a>search.py</p>
</td>
<td class="cellrowborder" valign="top" width="29.020000000000003%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p217mcpsimp"><a name="zh-cn_topic_0000001868925529_p217mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p217mcpsimp"></a>搜索模型，如不存在则代表该类型模型不支持该功能</p>
</td>
<td class="cellrowborder" valign="top" width="40.98%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p219mcpsimp"><a name="zh-cn_topic_0000001868925529_p219mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p219mcpsimp"></a>tinyml_cmd -t search -p search.py</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row220mcpsimp"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p222mcpsimp"><a name="zh-cn_topic_0000001868925529_p222mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p222mcpsimp"></a>source_depend_finetune.py</p>
</td>
<td class="cellrowborder" valign="top" width="29.020000000000003%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p224mcpsimp"><a name="zh-cn_topic_0000001868925529_p224mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p224mcpsimp"></a>有源域数据的微调模型，如不存在则代表该类型模型不支持该功能</p>
</td>
<td class="cellrowborder" valign="top" width="40.98%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p226mcpsimp"><a name="zh-cn_topic_0000001868925529_p226mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p226mcpsimp"></a>tinyml_cmd -t finetune -p source_depend_finetune.py</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row19844111325318"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p1184561316535"><a name="zh-cn_topic_0000001868925529_p1184561316535"></a><a name="zh-cn_topic_0000001868925529_p1184561316535"></a>source_free_finetune.py</p>
</td>
<td class="cellrowborder" valign="top" width="29.020000000000003%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p11845151305310"><a name="zh-cn_topic_0000001868925529_p11845151305310"></a><a name="zh-cn_topic_0000001868925529_p11845151305310"></a>无源域数据的微调模型，如不存在则代表该类型模型不支持该功能</p>
</td>
<td class="cellrowborder" valign="top" width="40.98%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p684501311536"><a name="zh-cn_topic_0000001868925529_p684501311536"></a><a name="zh-cn_topic_0000001868925529_p684501311536"></a>tinyml_cmd -t finetune -p source_free_finetune.py</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row36052052019"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868925529_p1060192092011"><a name="zh-cn_topic_0000001868925529_p1060192092011"></a><a name="zh-cn_topic_0000001868925529_p1060192092011"></a>qat.py</p>
</td>
<td class="cellrowborder" valign="top" width="29.020000000000003%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868925529_p13608203203"><a name="zh-cn_topic_0000001868925529_p13608203203"></a><a name="zh-cn_topic_0000001868925529_p13608203203"></a>量化感知训练</p>
</td>
<td class="cellrowborder" valign="top" width="40.98%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868925529_p86002017207"><a name="zh-cn_topic_0000001868925529_p86002017207"></a><a name="zh-cn_topic_0000001868925529_p86002017207"></a>tinyml_cmd -t finetune -p qat.py</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-caution.gif) **注意：** 
>-   配置文件中的所有参数，除特别描述外，只可改值，不可增删；
>-   命令行tinyml\_cmd的工具类型、任务类型要与默认配置文件一一对应，不可混用，如： tinyml\_cmd -t search -p prune.py，此命令工具类型“search”与配置文件类型“prune”不一致，执行失败。

TinyML配置参数分为4大类，如[Table 3](#zh-cn_topic_0000001868925529_table253mcpsimp)所示。

**表 3**  参数分类

<a name="zh-cn_topic_0000001868925529_table253mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925529_row259mcpsimp"><th class="cellrowborder" valign="top" width="14.000000000000002%" id="mcps1.2.3.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p261mcpsimp"><a name="zh-cn_topic_0000001868925529_p261mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p261mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="86%" id="mcps1.2.3.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p263mcpsimp"><a name="zh-cn_topic_0000001868925529_p263mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p263mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925529_row264mcpsimp"><td class="cellrowborder" valign="top" width="14.000000000000002%" headers="mcps1.2.3.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p266mcpsimp"><a name="zh-cn_topic_0000001868925529_p266mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p266mcpsimp"></a>common</p>
</td>
<td class="cellrowborder" valign="top" width="86%" headers="mcps1.2.3.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p268mcpsimp"><a name="zh-cn_topic_0000001868925529_p268mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p268mcpsimp"></a>公共参数，配置工作目录，GPU资源，单板资源</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row269mcpsimp"><td class="cellrowborder" valign="top" width="14.000000000000002%" headers="mcps1.2.3.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p271mcpsimp"><a name="zh-cn_topic_0000001868925529_p271mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p271mcpsimp"></a>data</p>
</td>
<td class="cellrowborder" valign="top" width="86%" headers="mcps1.2.3.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p273mcpsimp"><a name="zh-cn_topic_0000001868925529_p273mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p273mcpsimp"></a>数据集参数，配置模型开发所需的数据集信息</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row274mcpsimp"><td class="cellrowborder" valign="top" width="14.000000000000002%" headers="mcps1.2.3.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p276mcpsimp"><a name="zh-cn_topic_0000001868925529_p276mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p276mcpsimp"></a>model</p>
</td>
<td class="cellrowborder" valign="top" width="86%" headers="mcps1.2.3.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p278mcpsimp"><a name="zh-cn_topic_0000001868925529_p278mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p278mcpsimp"></a>模型参数，如模型文件的路径</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row279mcpsimp"><td class="cellrowborder" valign="top" width="14.000000000000002%" headers="mcps1.2.3.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p281mcpsimp"><a name="zh-cn_topic_0000001868925529_p281mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p281mcpsimp"></a>pipeline</p>
</td>
<td class="cellrowborder" valign="top" width="86%" headers="mcps1.2.3.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p283mcpsimp"><a name="zh-cn_topic_0000001868925529_p283mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p283mcpsimp"></a>工作流参数，配置工具的工作流。</p>
</td>
</tr>
</tbody>
</table>

用户必须配置的参数如[Table 4](#zh-cn_topic_0000001868925529_table285mcpsimp)。

**表 4**  必配参数

<a name="zh-cn_topic_0000001868925529_table285mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925529_row293mcpsimp"><th class="cellrowborder" valign="top" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p295mcpsimp"><a name="zh-cn_topic_0000001868925529_p295mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p295mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p297mcpsimp"><a name="zh-cn_topic_0000001868925529_p297mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p297mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p299mcpsimp"><a name="zh-cn_topic_0000001868925529_p299mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p299mcpsimp"></a>备注</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925529_row300mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p302mcpsimp"><a name="zh-cn_topic_0000001868925529_p302mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p302mcpsimp"></a><a href="#zh-cn_topic_0000001822086040_p28982316231">common</a></p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p305mcpsimp"><a name="zh-cn_topic_0000001868925529_p305mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p305mcpsimp"></a><a href="#zh-cn_topic_0000001822086040_p1786mcpsimp">work_dir</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p308mcpsimp"><a name="zh-cn_topic_0000001868925529_p308mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p308mcpsimp"></a>工作目录，用于存储程序运行中生成的文件。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row309mcpsimp"><td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.5.1.1 mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p311mcpsimp"><a name="zh-cn_topic_0000001868925529_p311mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p311mcpsimp"></a><a href="#zh-cn_topic_0000001822086040_p1804mcpsimp">ddp_master_port</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p314mcpsimp"><a name="zh-cn_topic_0000001868925529_p314mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p314mcpsimp"></a>多卡训练主端口号，请确保端口未被占用。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p315mcpsimp"><a name="zh-cn_topic_0000001868925529_p315mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p315mcpsimp"></a>注：可通过sudo netstat -anp | grep xxxx</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p316mcpsimp"><a name="zh-cn_topic_0000001868925529_p316mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p316mcpsimp"></a>来查看端口xxxx有无被占用</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row317mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p319mcpsimp"><a name="zh-cn_topic_0000001868925529_p319mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p319mcpsimp"></a><a href="#zh-cn_topic_0000001868885717_p1958mcpsimp">prof</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p322mcpsimp"><a name="zh-cn_topic_0000001868925529_p322mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p322mcpsimp"></a><a href="#zh-cn_topic_0000001868925501_p1004mcpsimp">board_info</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p325mcpsimp"><a name="zh-cn_topic_0000001868925529_p325mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p325mcpsimp"></a>单板信息，请确保以下几点：</p>
<a name="zh-cn_topic_0000001868925529_ol398892920481"></a><a name="zh-cn_topic_0000001868925529_ol398892920481"></a><ol id="zh-cn_topic_0000001868925529_ol398892920481"><li xml:lang="en-US">本机能够通过SSH登录此单板</li><li xml:lang="en-US">本机<a href="#zh-cn_topic_0000001822086040_p1786mcpsimp">work_dir</a>目录能够挂载到单板</li><li xml:lang="en-US">一块单板只能被一个任务独占，直至任务结束</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row330mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p332mcpsimp"><a name="zh-cn_topic_0000001868925529_p332mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p332mcpsimp"></a><a href="#zh-cn_topic_0000001868885717_p1975mcpsimp">server_ip</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p335mcpsimp"><a name="zh-cn_topic_0000001868925529_p335mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p335mcpsimp"></a>本机ip地址</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row336mcpsimp"><td class="cellrowborder" rowspan="6" valign="top" width="14.000000000000002%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p338mcpsimp"><a name="zh-cn_topic_0000001868925529_p338mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p338mcpsimp"></a><a href="#zh-cn_topic_0000001868925493_p816mcpsimp">data</a></p>
</td>
<td class="cellrowborder" rowspan="3" valign="top" width="17%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p341mcpsimp"><a name="zh-cn_topic_0000001868925529_p341mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p341mcpsimp"></a><a href="#zh-cn_topic_0000001868925493_p818mcpsimp">train_args</a></p>
</td>
<td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p344mcpsimp"><a name="zh-cn_topic_0000001868925529_p344mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p344mcpsimp"></a><a href="#zh-cn_topic_0000001822245924_p1118mcpsimp">img_dirs</a></p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p347mcpsimp"><a name="zh-cn_topic_0000001868925529_p347mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p347mcpsimp"></a>训练集图片目录路径</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row348mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p350mcpsimp"><a name="zh-cn_topic_0000001868925529_p350mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p350mcpsimp"></a><a href="#zh-cn_topic_0000001822245924_p1127mcpsimp">annotations</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p353mcpsimp"><a name="zh-cn_topic_0000001868925529_p353mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p353mcpsimp"></a>训练集标注文件路径（检测任务、关键点检测任务、旋转框检测任务、语义分割任务、实例分割任务及属性识别任务特有）</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row267163155418"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p8342451185420"><a name="zh-cn_topic_0000001868925529_p8342451185420"></a><a name="zh-cn_topic_0000001868925529_p8342451185420"></a><a href="#ZH-CN_TOPIC_0000002091857237">anno_map_paths</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925529_p26724313546"><a name="zh-cn_topic_0000001868925529_p26724313546"></a><a name="zh-cn_topic_0000001868925529_p26724313546"></a>训练集标注补充信息路径（语义分割任务及属性识别任务特有）</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row354mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p356mcpsimp"><a name="zh-cn_topic_0000001868925529_p356mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p356mcpsimp"></a><a href="#zh-cn_topic_0000001868925493_p827mcpsimp">test_args</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p132764572419"><a name="zh-cn_topic_0000001868925529_p132764572419"></a><a name="zh-cn_topic_0000001868925529_p132764572419"></a><a href="#zh-cn_topic_0000001822245924_p1118mcpsimp">img_dirs</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p362mcpsimp"><a name="zh-cn_topic_0000001868925529_p362mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p362mcpsimp"></a>测试集图片目录路径</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row363mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p1827611575415"><a name="zh-cn_topic_0000001868925529_p1827611575415"></a><a name="zh-cn_topic_0000001868925529_p1827611575415"></a><a href="#zh-cn_topic_0000001822245924_p1127mcpsimp">annotations</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p368mcpsimp"><a name="zh-cn_topic_0000001868925529_p368mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p368mcpsimp"></a>测试集标注文件路径（检测任务、关键点检测任务、旋转框检测任务、语义分割任务、实例分割任务、人脸识别任务及属性识别任务特有）</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row78792195618"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925529_p9883211566"><a name="zh-cn_topic_0000001868925529_p9883211566"></a><a name="zh-cn_topic_0000001868925529_p9883211566"></a><a href="#ZH-CN_TOPIC_0000002091857237">anno_map_paths</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925529_p128818219569"><a name="zh-cn_topic_0000001868925529_p128818219569"></a><a name="zh-cn_topic_0000001868925529_p128818219569"></a>测试集标注补充信息路径（语义分割任务及属性识别任务特有）</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row369mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p371mcpsimp"><a name="zh-cn_topic_0000001868925529_p371mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p371mcpsimp"></a><a href="#zh-cn_topic_0000001868885721_p1897mcpsimp">model</a></p>
</td>
<td class="cellrowborder" colspan="2" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p374mcpsimp"><a name="zh-cn_topic_0000001868925529_p374mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p374mcpsimp"></a><a href="#zh-cn_topic_0000001868885721_p1899mcpsimp">load_from</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925529_p377mcpsimp"><a name="zh-cn_topic_0000001868925529_p377mcpsimp"></a><a name="zh-cn_topic_0000001868925529_p377mcpsimp"></a>模型checkpoint文件路径（prune/finetune/eval工具特有）或 <a href="#zh-cn_topic_0000001868885721_table1337114010121">Table 2</a>内置模型名（finetune/search工具特有）</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925529_row57421411102515"><td class="cellrowborder" valign="top" width="14.000000000000002%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925529_p16194323611"><a name="zh-cn_topic_0000001868925529_p16194323611"></a><a name="zh-cn_topic_0000001868925529_p16194323611"></a><a href="#ZH-CN_TOPIC_0000002091975821">pipeline</a></p>
</td>
<td class="cellrowborder" valign="top" width="17%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925529_p1318430367"><a name="zh-cn_topic_0000001868925529_p1318430367"></a><a name="zh-cn_topic_0000001868925529_p1318430367"></a><a href="#ZH-CN_TOPIC_0000002055976880">deploy</a></p>
</td>
<td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925529_p121743183617"><a name="zh-cn_topic_0000001868925529_p121743183617"></a><a name="zh-cn_topic_0000001868925529_p121743183617"></a><a href="#ZH-CN_TOPIC_0000002055976880">data_list</a></p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868925529_p1113436366"><a name="zh-cn_topic_0000001868925529_p1113436366"></a><a name="zh-cn_topic_0000001868925529_p1113436366"></a>转换模型时生成量化参数所用的校准图片路径列表文件</p>
</td>
</tr>
</tbody>
</table>

-   **[common参数](#ZH-CN_TOPIC_0000002091857233)**  

-   **[data参数](#ZH-CN_TOPIC_0000002091975817)**  

-   **[model参数](#ZH-CN_TOPIC_0000002055818572)**  

-   **[pipeline参数](#ZH-CN_TOPIC_0000002091975821)**  

## common参数<a name="ZH-CN_TOPIC_0000002091857233"></a>

**表 1**  common参数

<a name="zh-cn_topic_0000001822086040_table1756mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086040_row1764mcpsimp"><th class="cellrowborder" valign="top" width="14.000000000000002%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1766mcpsimp"><a name="zh-cn_topic_0000001822086040_p1766mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1766mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="20.549999999999997%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1768mcpsimp"><a name="zh-cn_topic_0000001822086040_p1768mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1768mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="32.45%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1770mcpsimp"><a name="zh-cn_topic_0000001822086040_p1770mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1770mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="33%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1772mcpsimp"><a name="zh-cn_topic_0000001822086040_p1772mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1772mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086040_row1784mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" width="14.000000000000002%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822086040_p28982316231"><a name="zh-cn_topic_0000001822086040_p28982316231"></a><a name="zh-cn_topic_0000001822086040_p28982316231"></a>common</p>
</td>
<td class="cellrowborder" valign="top" width="20.549999999999997%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1786mcpsimp"><a name="zh-cn_topic_0000001822086040_p1786mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1786mcpsimp"></a>work_dir</p>
</td>
<td class="cellrowborder" valign="top" width="32.45%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1788mcpsimp"><a name="zh-cn_topic_0000001822086040_p1788mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1788mcpsimp"></a>可使用绝对路径或相对路径（相对于tinyml_cmd执行所在目录的路径），如'./output/'</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1789mcpsimp"><a name="zh-cn_topic_0000001822086040_p1789mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1789mcpsimp"></a>不支持中文以及特殊字符</p>
</td>
<td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1791mcpsimp"><a name="zh-cn_topic_0000001822086040_p1791mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1791mcpsimp"></a>工作目录，用于存储程序运行中生成的文件</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1792mcpsimp"><a name="zh-cn_topic_0000001822086040_p1792mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1792mcpsimp"></a>具体生成文件请参考“<a href="#ZH-CN_TOPIC_0000002091857257">生成文件说明</a>”</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086040_row1794mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1796mcpsimp"><a name="zh-cn_topic_0000001822086040_p1796mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1796mcpsimp"></a>gpu_id</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1798mcpsimp"><a name="zh-cn_topic_0000001822086040_p1798mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1798mcpsimp"></a>可指定一张或多张gpu，参考训练服务器的gpu数量和id，如[0]，[0, 1]</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1800mcpsimp"><a name="zh-cn_topic_0000001822086040_p1800mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1800mcpsimp"></a>gpu的id列表</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1801mcpsimp"><a name="zh-cn_topic_0000001822086040_p1801mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1801mcpsimp"></a>适当增加gpu数量可加速训练，但不宜过多，会增加cpu的负担，反而性能下降。</p>
<p id="zh-cn_topic_0000001822086040_p21407207220"><a name="zh-cn_topic_0000001822086040_p21407207220"></a><a name="zh-cn_topic_0000001822086040_p21407207220"></a>当同时启动多个任务时，建议不要使用相同的gpu_id。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086040_row1802mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1804mcpsimp"><a name="zh-cn_topic_0000001822086040_p1804mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1804mcpsimp"></a>ddp_master_port</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1806mcpsimp"><a name="zh-cn_topic_0000001822086040_p1806mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1806mcpsimp"></a>[1024, 65535]内可使用的端口号，如10000</p>
<p id="zh-cn_topic_0000001822086040_p1129914327138"><a name="zh-cn_topic_0000001822086040_p1129914327138"></a><a name="zh-cn_topic_0000001822086040_p1129914327138"></a>注：若运行过程中被占用，报错信息一般为：RuntimeError: Address already in use，需更换端口号</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1809mcpsimp"><a name="zh-cn_topic_0000001822086040_p1809mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1809mcpsimp"></a>DDP训练的端口号，当用户指定多张gpu时，TinyML以DDP方式训练。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086040_row1810mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1812mcpsimp"><a name="zh-cn_topic_0000001822086040_p1812mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1812mcpsimp"></a>prof</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1815mcpsimp"><a name="zh-cn_topic_0000001822086040_p1815mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1815mcpsimp"></a>详见<a href="#zh-cn_topic_0000001868885717_p1958mcpsimp">prof</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086040_p1818mcpsimp"><a name="zh-cn_topic_0000001822086040_p1818mcpsimp"></a><a name="zh-cn_topic_0000001822086040_p1818mcpsimp"></a>模型性能评估器参数</p>
</td>
</tr>
</tbody>
</table>

-   **[prof参数](#ZH-CN_TOPIC_0000002055976868)**  

-   **[board\_info参数](#ZH-CN_TOPIC_0000002055818568)**  

### prof参数<a name="ZH-CN_TOPIC_0000002055976868"></a>

**表 1**  prof参数

<a name="zh-cn_topic_0000001868885717_table1939mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868885717_row1947mcpsimp"><th class="cellrowborder" valign="top" width="13.861386138613863%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1949mcpsimp"><a name="zh-cn_topic_0000001868885717_p1949mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1949mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="19.801980198019802%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1951mcpsimp"><a name="zh-cn_topic_0000001868885717_p1951mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1951mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="33.6033603360336%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1953mcpsimp"><a name="zh-cn_topic_0000001868885717_p1953mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1953mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="32.73327332733273%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1955mcpsimp"><a name="zh-cn_topic_0000001868885717_p1955mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1955mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868885717_row1956mcpsimp"><td class="cellrowborder" rowspan="3" valign="top" width="13.861386138613863%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1958mcpsimp"><a name="zh-cn_topic_0000001868885717_p1958mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1958mcpsimp"></a>prof</p>
</td>
<td class="cellrowborder" valign="top" width="19.801980198019802%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1960mcpsimp"><a name="zh-cn_topic_0000001868885717_p1960mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1960mcpsimp"></a>type</p>
</td>
<td class="cellrowborder" valign="top" width="33.6033603360336%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1962mcpsimp"><a name="zh-cn_topic_0000001868885717_p1962mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1962mcpsimp"></a>'Dpico'，'Local'</p>
</td>
<td class="cellrowborder" valign="top" width="32.73327332733273%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p4606164919583"><a name="zh-cn_topic_0000001868885717_p4606164919583"></a><a name="zh-cn_topic_0000001868885717_p4606164919583"></a>单板类型</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p3752555125812"><a name="zh-cn_topic_0000001868885717_p3752555125812"></a><a name="zh-cn_topic_0000001868885717_p3752555125812"></a>Dpico：Dpico架构类型单板</p>
<p id="zh-cn_topic_0000001868885717_p9983101325914"><a name="zh-cn_topic_0000001868885717_p9983101325914"></a><a name="zh-cn_topic_0000001868885717_p9983101325914"></a>Local：本地模式，仅支持finetune工具，无需配置<a href="#ZH-CN_TOPIC_0000002055818568">board_info</a>和<a href="#zh-cn_topic_0000001868885717_p1975mcpsimp">server_ip</a>，<a href="#ZH-CN_TOPIC_0000002091975845">best_model_description.json</a>中<a href="#ZH-CN_TOPIC_0000002091857249">performances</a>指标都为-1，表示无效。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885717_row1965mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1967mcpsimp"><a name="zh-cn_topic_0000001868885717_p1967mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1967mcpsimp"></a>board_info</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1969mcpsimp"><a name="zh-cn_topic_0000001868885717_p1969mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1969mcpsimp"></a>详见<a href="#zh-cn_topic_0000001868925501_p1004mcpsimp">board_info</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1972mcpsimp"><a name="zh-cn_topic_0000001868885717_p1972mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1972mcpsimp"></a>单板信息</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885717_row1973mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1975mcpsimp"><a name="zh-cn_topic_0000001868885717_p1975mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1975mcpsimp"></a>server_ip</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1977mcpsimp"><a name="zh-cn_topic_0000001868885717_p1977mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1977mcpsimp"></a>可使用的ip地址</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885717_p1979mcpsimp"><a name="zh-cn_topic_0000001868885717_p1979mcpsimp"></a><a name="zh-cn_topic_0000001868885717_p1979mcpsimp"></a>本机ip地址</p>
</td>
</tr>
</tbody>
</table>

### board\_info参数<a name="ZH-CN_TOPIC_0000002055818568"></a>

**表 1**  board\_info参数

<a name="zh-cn_topic_0000001868925501_table985mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925501_row993mcpsimp"><th class="cellrowborder" valign="top" width="15%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p995mcpsimp"><a name="zh-cn_topic_0000001868925501_p995mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p995mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="20%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p997mcpsimp"><a name="zh-cn_topic_0000001868925501_p997mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p997mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="33%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p999mcpsimp"><a name="zh-cn_topic_0000001868925501_p999mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p999mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1001mcpsimp"><a name="zh-cn_topic_0000001868925501_p1001mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1001mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925501_row1002mcpsimp"><td class="cellrowborder" rowspan="4" valign="top" width="15%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1004mcpsimp"><a name="zh-cn_topic_0000001868925501_p1004mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1004mcpsimp"></a>board_info</p>
</td>
<td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1006mcpsimp"><a name="zh-cn_topic_0000001868925501_p1006mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1006mcpsimp"></a>board_ip</p>
</td>
<td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1008mcpsimp"><a name="zh-cn_topic_0000001868925501_p1008mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1008mcpsimp"></a>可使用的ip地址</p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1010mcpsimp"><a name="zh-cn_topic_0000001868925501_p1010mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1010mcpsimp"></a>单板ip地址</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925501_row1011mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1013mcpsimp"><a name="zh-cn_topic_0000001868925501_p1013mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1013mcpsimp"></a>username</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1015mcpsimp"><a name="zh-cn_topic_0000001868925501_p1015mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1015mcpsimp"></a>SSH用户名</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1017mcpsimp"><a name="zh-cn_topic_0000001868925501_p1017mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1017mcpsimp"></a>单板SSH用户名</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925501_row1018mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1020mcpsimp"><a name="zh-cn_topic_0000001868925501_p1020mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1020mcpsimp"></a>pwd</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1022mcpsimp"><a name="zh-cn_topic_0000001868925501_p1022mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1022mcpsimp"></a>SSH密码</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1024mcpsimp"><a name="zh-cn_topic_0000001868925501_p1024mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1024mcpsimp"></a>单板SSH密码</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925501_row1025mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1027mcpsimp"><a name="zh-cn_topic_0000001868925501_p1027mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1027mcpsimp"></a>port</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1029mcpsimp"><a name="zh-cn_topic_0000001868925501_p1029mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1029mcpsimp"></a>SSH端口号</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925501_p1031mcpsimp"><a name="zh-cn_topic_0000001868925501_p1031mcpsimp"></a><a name="zh-cn_topic_0000001868925501_p1031mcpsimp"></a>单板SSH端口号</p>
</td>
</tr>
</tbody>
</table>

## data参数<a name="ZH-CN_TOPIC_0000002091975817"></a>

**表 1**  data参数

<a name="zh-cn_topic_0000001868925493_table797mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925493_row805mcpsimp"><th class="cellrowborder" valign="top" width="14.000000000000002%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p807mcpsimp"><a name="zh-cn_topic_0000001868925493_p807mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p807mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="20%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p809mcpsimp"><a name="zh-cn_topic_0000001868925493_p809mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p809mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="34%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p811mcpsimp"><a name="zh-cn_topic_0000001868925493_p811mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p811mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p813mcpsimp"><a name="zh-cn_topic_0000001868925493_p813mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p813mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925493_row814mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="14.000000000000002%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p816mcpsimp"><a name="zh-cn_topic_0000001868925493_p816mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p816mcpsimp"></a>data</p>
</td>
<td class="cellrowborder" valign="top" width="20%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p818mcpsimp"><a name="zh-cn_topic_0000001868925493_p818mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p818mcpsimp"></a>train_args</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p821mcpsimp"><a name="zh-cn_topic_0000001868925493_p821mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p821mcpsimp"></a>详见 <a href="#zh-cn_topic_0000001822245924_p1105mcpsimp">train_args</a></p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p824mcpsimp"><a name="zh-cn_topic_0000001868925493_p824mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p824mcpsimp"></a>训练数据参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925493_row825mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p827mcpsimp"><a name="zh-cn_topic_0000001868925493_p827mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p827mcpsimp"></a>test_args</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p830mcpsimp"><a name="zh-cn_topic_0000001868925493_p830mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p830mcpsimp"></a>详见 <a href="#zh-cn_topic_0000001822245924_p1107mcpsimp">test_args</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925493_p833mcpsimp"><a name="zh-cn_topic_0000001868925493_p833mcpsimp"></a><a name="zh-cn_topic_0000001868925493_p833mcpsimp"></a>测试数据参数</p>
</td>
</tr>
</tbody>
</table>

-   **[train\_args,test\_args参数](#ZH-CN_TOPIC_0000002091857237)**  

-   **[categories\_group](#ZH-CN_TOPIC_0000002055976872)**  

### train\_args,test\_args参数<a name="ZH-CN_TOPIC_0000002091857237"></a>

**表 1**  train\_args,test\_args参数

<a name="zh-cn_topic_0000001822245924_table1086mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822245924_row1094mcpsimp"><th class="cellrowborder" valign="top" width="10.82108210821082%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1096mcpsimp"><a name="zh-cn_topic_0000001822245924_p1096mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1096mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="12.85128512851285%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1098mcpsimp"><a name="zh-cn_topic_0000001822245924_p1098mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1098mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="36.353635363536355%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1100mcpsimp"><a name="zh-cn_topic_0000001822245924_p1100mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1100mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="39.97399739973997%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1102mcpsimp"><a name="zh-cn_topic_0000001822245924_p1102mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1102mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822245924_row1103mcpsimp"><td class="cellrowborder" rowspan="11" valign="top" width="10.82108210821082%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1105mcpsimp"><a name="zh-cn_topic_0000001822245924_p1105mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1105mcpsimp"></a>train_args</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1106mcpsimp"><a name="zh-cn_topic_0000001822245924_p1106mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1106mcpsimp"></a>或</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1107mcpsimp"><a name="zh-cn_topic_0000001822245924_p1107mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1107mcpsimp"></a>test_args</p>
</td>
<td class="cellrowborder" valign="top" width="12.85128512851285%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1109mcpsimp"><a name="zh-cn_topic_0000001822245924_p1109mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1109mcpsimp"></a>type</p>
</td>
<td class="cellrowborder" valign="top" width="36.353635363536355%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p13529174461014"><a name="zh-cn_topic_0000001822245924_p13529174461014"></a><a name="zh-cn_topic_0000001822245924_p13529174461014"></a>'COCODataset' 或</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p318114193103"><a name="zh-cn_topic_0000001822245924_p318114193103"></a><a name="zh-cn_topic_0000001822245924_p318114193103"></a>'COCOKeypointDetectionDataset' 或</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1111mcpsimp"><a name="zh-cn_topic_0000001822245924_p1111mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1111mcpsimp"></a>'ImagenetDataset' 或 'OBBDetDataset' 或</p>
<p id="zh-cn_topic_0000001822245924_p5851172413285"><a name="zh-cn_topic_0000001822245924_p5851172413285"></a><a name="zh-cn_topic_0000001822245924_p5851172413285"></a>'SemSegDataset' 或 'COCOInstanceSegmentationDataset' 或 'ARDataset' 或 'LFWDataset'</p>
</td>
<td class="cellrowborder" valign="top" width="39.97399739973997%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1113mcpsimp"><a name="zh-cn_topic_0000001822245924_p1113mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1113mcpsimp"></a>数据类型，按照任务选择对应数据类型</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1114mcpsimp"><a name="zh-cn_topic_0000001822245924_p1114mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1114mcpsimp"></a>检测任务：COCODataset，仅支持COCO格式的标注文件</p>
<p id="zh-cn_topic_0000001822245924_p10156111614117"><a name="zh-cn_topic_0000001822245924_p10156111614117"></a><a name="zh-cn_topic_0000001822245924_p10156111614117"></a>关键点检测任务：COCOKeypointDetectionDataset，仅支持COCO格式的标注文件</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1115mcpsimp"><a name="zh-cn_topic_0000001822245924_p1115mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1115mcpsimp"></a>分类任务：ImagenetDataset</p>
<p id="zh-cn_topic_0000001822245924_p1830016122517"><a name="zh-cn_topic_0000001822245924_p1830016122517"></a><a name="zh-cn_topic_0000001822245924_p1830016122517"></a>旋转框检测任务：OBBDetDataset，仅支持COCO格式的标注文件</p>
<p id="zh-cn_topic_0000001822245924_p1051012361202"><a name="zh-cn_topic_0000001822245924_p1051012361202"></a><a name="zh-cn_topic_0000001822245924_p1051012361202"></a>语义分割任务：SemSegDataset</p>
<p id="zh-cn_topic_0000001822245924_p89481952105217"><a name="zh-cn_topic_0000001822245924_p89481952105217"></a><a name="zh-cn_topic_0000001822245924_p89481952105217"></a>实例分割任务：COCOInstanceSegmentationDataset，仅支持COCO格式的标注文件</p>
<p id="zh-cn_topic_0000001822245924_p8501143414280"><a name="zh-cn_topic_0000001822245924_p8501143414280"></a><a name="zh-cn_topic_0000001822245924_p8501143414280"></a>属性识别任务：ARDataset</p>
<p id="zh-cn_topic_0000001822245924_p2497163919387"><a name="zh-cn_topic_0000001822245924_p2497163919387"></a><a name="zh-cn_topic_0000001822245924_p2497163919387"></a>人脸识别任务：ImagenetDataset、LFWDataset</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245924_row1116mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1118mcpsimp"><a name="zh-cn_topic_0000001822245924_p1118mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1118mcpsimp"></a>img_dirs</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1120mcpsimp"><a name="zh-cn_topic_0000001822245924_p1120mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1120mcpsimp"></a>可使用绝对路径或相对路径（相对于tinyml_cmd执行所在目录的路径），如['./images/']。不支持特殊字符</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1122mcpsimp"><a name="zh-cn_topic_0000001822245924_p1122mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1122mcpsimp"></a>数据路径列表</p>
<a name="zh-cn_topic_0000001822245924_ul1615716344717"></a><a name="zh-cn_topic_0000001822245924_ul1615716344717"></a><ul id="zh-cn_topic_0000001822245924_ul1615716344717"><li>检测任务：'./images/'下是图片数据<a name="zh-cn_topic_0000001822245924_ul1235815819119"></a><a name="zh-cn_topic_0000001822245924_ul1235815819119"></a><ul id="zh-cn_topic_0000001822245924_ul1235815819119"><li>train_args中可配置多个数据集路径</li><li>test_args中一般只能配置单个数据集路径；仅在使用few_data_finetune功能时，test_args可配置2个测试集</li></ul>
</li></ul>
<a name="zh-cn_topic_0000001822245924_ul1228814175482"></a><a name="zh-cn_topic_0000001822245924_ul1228814175482"></a><ul id="zh-cn_topic_0000001822245924_ul1228814175482"><li>关键点检测任务：'./images/'下是图片数据</li></ul>
<a name="zh-cn_topic_0000001822245924_ul712410254481"></a><a name="zh-cn_topic_0000001822245924_ul712410254481"></a><ul id="zh-cn_topic_0000001822245924_ul712410254481"><li>分类任务：'./images/'下是以类别为名的文件夹</li><li>旋转框检测任务：'./images/'下是图片数据</li><li>语义分割任务：'./images/'下是图片数据<a name="zh-cn_topic_0000001822245924_ul787195019482"></a><a name="zh-cn_topic_0000001822245924_ul787195019482"></a><ul id="zh-cn_topic_0000001822245924_ul787195019482"><li>test_args中，"img_dirs"路径文件夹下的图片需保持图像分辨率一致</li></ul>
</li><li>实例分割任务：'./images/'下是图片数据</li><li>属性识别任务：'./images/'下是图片数据</li><li>人脸识别任务：'./images/'下是以类别为名的文件夹</li></ul>
<p id="zh-cn_topic_0000001822245924_p49141758131214"><a name="zh-cn_topic_0000001822245924_p49141758131214"></a><a name="zh-cn_topic_0000001822245924_p49141758131214"></a>仅支持['png', 'jpg', 'jpeg', 'bmp']四种图片格式</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245924_row1125mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1127mcpsimp"><a name="zh-cn_topic_0000001822245924_p1127mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1127mcpsimp"></a>annotations</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1129mcpsimp"><a name="zh-cn_topic_0000001822245924_p1129mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1129mcpsimp"></a>可使用绝对路径或相对路径（相对于tinyml_cmd执行所在目录的路径），如['./labels.json']或['./labels/']。不支持特殊字符</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1131mcpsimp"><a name="zh-cn_topic_0000001822245924_p1131mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1131mcpsimp"></a>检测任务、关键点检测任务、旋转框检测任务、语义分割任务、实例分割任务、属性识别任务及人脸识别任务特有，标签路径列表</p>
<p id="zh-cn_topic_0000001822245924_p134001541195016"><a name="zh-cn_topic_0000001822245924_p134001541195016"></a><a name="zh-cn_topic_0000001822245924_p134001541195016"></a>检测任务：</p>
<a name="zh-cn_topic_0000001822245924_ul1871474795012"></a><a name="zh-cn_topic_0000001822245924_ul1871474795012"></a><ul id="zh-cn_topic_0000001822245924_ul1871474795012"><li>训练支持多数据集，须保证annotations中每个数据集的标注与img_dirs中数据路径按顺序一一对应，且标注类别须一致</li></ul>
<p id="zh-cn_topic_0000001822245924_p166811845112611"><a name="zh-cn_topic_0000001822245924_p166811845112611"></a><a name="zh-cn_topic_0000001822245924_p166811845112611"></a>关键点检测任务：</p>
<a name="zh-cn_topic_0000001822245924_ul1918310247273"></a><a name="zh-cn_topic_0000001822245924_ul1918310247273"></a><ul id="zh-cn_topic_0000001822245924_ul1918310247273"><li>annotations的“categories”中必须包含“keypoints”<a name="zh-cn_topic_0000001822245924_ul990684415364"></a><a name="zh-cn_topic_0000001822245924_ul990684415364"></a><ul id="zh-cn_topic_0000001822245924_ul990684415364"><li>关键点名词说明：严格遵循关键点顺序，若为人体关键点检测，请严格按照COCO官网提供的名词说明</li></ul>
</li><li>annotations的“categories”中必须包含“skeleton”<a name="zh-cn_topic_0000001822245924_ul84247334375"></a><a name="zh-cn_topic_0000001822245924_ul84247334375"></a><ul id="zh-cn_topic_0000001822245924_ul84247334375"><li>关键点两两连线方式（仅支持数字）：若不需要进行连线，则记为[]；若需要连线，如“keypoints”中名词说明为["nose", "left_eye", "right_eye"]，需将nose和left_eye、nose和right_eye对应连线，则记为[[1, 2], [1, 3]]</li></ul>
</li><li>annotations中若不包含“bbox”，则会在所给关键点坐标周围自行生成一个bbox</li></ul>
<p id="zh-cn_topic_0000001822245924_p42881412192920"><a name="zh-cn_topic_0000001822245924_p42881412192920"></a><a name="zh-cn_topic_0000001822245924_p42881412192920"></a>旋转框检测任务：</p>
<a name="zh-cn_topic_0000001822245924_ul15292161216293"></a><a name="zh-cn_topic_0000001822245924_ul15292161216293"></a><ul id="zh-cn_topic_0000001822245924_ul15292161216293"><li>annotations的“bbox”字段分别描述的是：中心点x坐标，中心点y坐标，框的宽度，框的高度，框的旋转角度。其中旋转角度的范围为[0&deg;, 180&deg;)，表示水平方向顺时针旋转到w边所在方向的角度。</li></ul>
<div class="p" id="zh-cn_topic_0000001822245924_p10446207419"><a name="zh-cn_topic_0000001822245924_p10446207419"></a><a name="zh-cn_topic_0000001822245924_p10446207419"></a>语义分割任务：<a name="zh-cn_topic_0000001822245924_ul6738121512418"></a><a name="zh-cn_topic_0000001822245924_ul6738121512418"></a><ul id="zh-cn_topic_0000001822245924_ul6738121512418"><li>仅支持'./labels/'下是标签图片数据（此处特指灰度图，灰度图的像素点数值要求见"anno_map_paths"），且仅支持['png', 'jpg', 'jpeg', 'bmp']四种图片格式</li><li>"annotations"与"img_dirs"路径文件夹下的图片需一一对应，同时需保证一一对应的图片数据名称（不包括格式）和图像分辨率均保持一致</li><li>test_args中，"annotations"路径文件夹下的图片需保持图像分辨率一致</li></ul>
</div>
<p id="zh-cn_topic_0000001822245924_p1696611110211"><a name="zh-cn_topic_0000001822245924_p1696611110211"></a><a name="zh-cn_topic_0000001822245924_p1696611110211"></a>实例分割任务：</p>
<a name="zh-cn_topic_0000001822245924_ul1945617371464"></a><a name="zh-cn_topic_0000001822245924_ul1945617371464"></a><ul id="zh-cn_topic_0000001822245924_ul1945617371464"><li>annotations须包含“bbox”和“segmentation”</li><li>annotations的“segmentation”字段，仅支持COCO常规的列表形式，不支持“counts”掩码形式等</li></ul>
<p id="zh-cn_topic_0000001822245924_p5726175143016"><a name="zh-cn_topic_0000001822245924_p5726175143016"></a><a name="zh-cn_topic_0000001822245924_p5726175143016"></a>属性识别任务：</p>
<a name="zh-cn_topic_0000001822245924_ul583318073115"></a><a name="zh-cn_topic_0000001822245924_ul583318073115"></a><ul id="zh-cn_topic_0000001822245924_ul583318073115"><li>"annotations"为文件夹路径，文件夹下包含与"img_dirs"路径文件夹下的图片一一对应的txt标注</li><li>每一个txt包含一行0/1属性标注，以空格划分，每个值为0或1，按顺序对应当前任务的每一个属性，为1则代表当前图片拥有对应属性</li><li>训练支持多数据集，须保证annotations中每个标注路径与img_dirs中数据路径按顺序一一对应，且标注类别须一致</li></ul>
<p id="zh-cn_topic_0000001822245924_p13364164017529"><a name="zh-cn_topic_0000001822245924_p13364164017529"></a><a name="zh-cn_topic_0000001822245924_p13364164017529"></a>人脸识别任务：</p>
<a name="zh-cn_topic_0000001822245924_ul14871131975312"></a><a name="zh-cn_topic_0000001822245924_ul14871131975312"></a><ul id="zh-cn_topic_0000001822245924_ul14871131975312"><li>"annotations"为文件路径，格式为txt文件</li><li>文件中每行表示一个样本对，由图片1路径  图片2路径  是否为同一个人（1：是；0：否）三个元素组成</li></ul>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245924_row74889169819"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822245924_p15488121618817"><a name="zh-cn_topic_0000001822245924_p15488121618817"></a><a name="zh-cn_topic_0000001822245924_p15488121618817"></a>anno_map_paths</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245924_p2489616687"><a name="zh-cn_topic_0000001822245924_p2489616687"></a><a name="zh-cn_topic_0000001822245924_p2489616687"></a>可使用绝对路径或相对路径（相对于tinyml_cmd执行所在目录的路径），如['./classes.json']。不支持特殊字符</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822245924_p1016991065413"><a name="zh-cn_topic_0000001822245924_p1016991065413"></a><a name="zh-cn_topic_0000001822245924_p1016991065413"></a>语义分割任务与属性识别任务特有，标签补充信息路径列表</p>
<p id="zh-cn_topic_0000001822245924_p184891316383"><a name="zh-cn_topic_0000001822245924_p184891316383"></a><a name="zh-cn_topic_0000001822245924_p184891316383"></a>语义分割任务：</p>
<a name="zh-cn_topic_0000001822245924_ul1365253482118"></a><a name="zh-cn_topic_0000001822245924_ul1365253482118"></a><ul id="zh-cn_topic_0000001822245924_ul1365253482118"><li>仅支持json文件，格式如下：{"0": "background", "1": "person"}</li><li>含义如下：灰度图中，像素点数值为"0"的区域为"background"，像素点数值为"1"的区域为"person"</li><li>灰度图的像素点数值仅支持从0开始的连续正整数</li><li>需包含2个及2个以上的类别</li></ul>
<p id="zh-cn_topic_0000001822245924_p11801833135313"><a name="zh-cn_topic_0000001822245924_p11801833135313"></a><a name="zh-cn_topic_0000001822245924_p11801833135313"></a>属性识别任务：</p>
<a name="zh-cn_topic_0000001822245924_ul6998114315512"></a><a name="zh-cn_topic_0000001822245924_ul6998114315512"></a><ul id="zh-cn_topic_0000001822245924_ul6998114315512"><li>仅支持json文件，包含'attributes_names'、'multiclass_attributes'两个属性</li><li>attributes_names：list，属性名，按顺序与txt标注一致</li><li>multiclass_attributes：list，其中每个元素为一组属性，表示这些属性为互斥属性，例如年龄属性[AgeOver60, Age18-60, AgeLess18]</li><li>训练支持多数据集，须保证anno_map_paths中每个数据集的标签补充信息与annotations中标签路径按顺序一一对应，且attributes_names按顺序与txt标注一致</li></ul>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245924_row12489131283314"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822245924_p63561119163312"><a name="zh-cn_topic_0000001822245924_p63561119163312"></a><a name="zh-cn_topic_0000001822245924_p63561119163312"></a>categories_group</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245924_p11776144312399"><a name="zh-cn_topic_0000001822245924_p11776144312399"></a><a name="zh-cn_topic_0000001822245924_p11776144312399"></a>列表，列表成员详见<a href="#zh-cn_topic_0000001868885677_p816mcpsimp">categories_group列表成员</a></p>
<a name="zh-cn_topic_0000001822245924_ul1759818392564"></a><a name="zh-cn_topic_0000001822245924_ul1759818392564"></a><ul id="zh-cn_topic_0000001822245924_ul1759818392564"><li>用例场景1：为训练检测人脸、人形的模型收集到多个数据集，但这多个数据集中各自还有别的类别，则可以通过配置挑选共有类别进行训练<a name="zh-cn_topic_0000001822245924_ul158482047185615"></a><a name="zh-cn_topic_0000001822245924_ul158482047185615"></a><ul id="zh-cn_topic_0000001822245924_ul158482047185615"><li>数据集详情：<a name="zh-cn_topic_0000001822245924_ul153481110175712"></a><a name="zh-cn_topic_0000001822245924_ul153481110175712"></a><ul id="zh-cn_topic_0000001822245924_ul153481110175712"><li>A：包含person、face、dog</li><li>B：包含person、face、cat</li></ul>
</li><li>目标：训练一个模型可检测person、face</li><li>配置为：<a name="zh-cn_topic_0000001822245924_ul1774515017015"></a><a name="zh-cn_topic_0000001822245924_ul1774515017015"></a><ul id="zh-cn_topic_0000001822245924_ul1774515017015"><li>img_dirs = [A, B]</li><li>categories_group = [<p id="zh-cn_topic_0000001822245924_p174631101405"><a name="zh-cn_topic_0000001822245924_p174631101405"></a><a name="zh-cn_topic_0000001822245924_p174631101405"></a>dict(category_names=['person', 'face'], dataset_ids=[0, 1]),</p>
<p id="zh-cn_topic_0000001822245924_p17463151010014"><a name="zh-cn_topic_0000001822245924_p17463151010014"></a><a name="zh-cn_topic_0000001822245924_p17463151010014"></a>]</p>
</li></ul>
</li></ul>
</li></ul>
<p id="zh-cn_topic_0000001822245924_p51271180314"><a name="zh-cn_topic_0000001822245924_p51271180314"></a><a name="zh-cn_topic_0000001822245924_p51271180314"></a></p>
<a name="zh-cn_topic_0000001822245924_ul1741913293317"></a><a name="zh-cn_topic_0000001822245924_ul1741913293317"></a><ul id="zh-cn_topic_0000001822245924_ul1741913293317"><li>用例场景2：在用例1的基础上，想要给模型新增一个车辆检测功能，但车辆数据只标注了车辆，而原来的人脸人形数据中也未标注车辆，为了不增加成本去统一标注现有数据，则可以通过配置分组，使人脸人形和车辆的训练数据互不干扰<a name="zh-cn_topic_0000001822245924_ul641952916317"></a><a name="zh-cn_topic_0000001822245924_ul641952916317"></a><ul id="zh-cn_topic_0000001822245924_ul641952916317"><li>数据集详情：<a name="zh-cn_topic_0000001822245924_ul17419152910319"></a><a name="zh-cn_topic_0000001822245924_ul17419152910319"></a><ul id="zh-cn_topic_0000001822245924_ul17419152910319"><li>A：包含person、face、dog</li><li>B：包含person、face、cat</li><li>C：包含vehicle</li></ul>
</li><li>目标：训练一个模型可检测person、face、vehicle</li><li>配置为：<a name="zh-cn_topic_0000001822245924_ul14206292036"></a><a name="zh-cn_topic_0000001822245924_ul14206292036"></a><ul id="zh-cn_topic_0000001822245924_ul14206292036"><li>img_dirs = [A, B, C]</li><li>categories_group = [<p id="zh-cn_topic_0000001822245924_p74204296319"><a name="zh-cn_topic_0000001822245924_p74204296319"></a><a name="zh-cn_topic_0000001822245924_p74204296319"></a>dict(category_names=['person', 'face'], dataset_ids=[0, 1]),</p>
<p id="zh-cn_topic_0000001822245924_p1776401613144"><a name="zh-cn_topic_0000001822245924_p1776401613144"></a><a name="zh-cn_topic_0000001822245924_p1776401613144"></a>dict(category_names=['vehicle'], dataset_ids=[2]),</p>
<p id="zh-cn_topic_0000001822245924_p742022910313"><a name="zh-cn_topic_0000001822245924_p742022910313"></a><a name="zh-cn_topic_0000001822245924_p742022910313"></a>]</p>
</li></ul>
</li></ul>
</li></ul>
<p id="zh-cn_topic_0000001822245924_p2023455924"><a name="zh-cn_topic_0000001822245924_p2023455924"></a><a name="zh-cn_topic_0000001822245924_p2023455924"></a></p>
<a name="zh-cn_topic_0000001822245924_ul19498578201"></a><a name="zh-cn_topic_0000001822245924_ul19498578201"></a><ul id="zh-cn_topic_0000001822245924_ul19498578201"><li>用例场景3：训练类似于COCO的类别众多的数据集时，可以省略类别填写，tinyml会自动使用dataset_ids中所有数据集的类别交集作为训练类别<a name="zh-cn_topic_0000001822245924_ul194925711206"></a><a name="zh-cn_topic_0000001822245924_ul194925711206"></a><ul id="zh-cn_topic_0000001822245924_ul194925711206"><li>数据集详情：<a name="zh-cn_topic_0000001822245924_ul159491957112010"></a><a name="zh-cn_topic_0000001822245924_ul159491957112010"></a><ul id="zh-cn_topic_0000001822245924_ul159491957112010"><li>COCO：包含80类</li></ul>
</li><li>目标：训练一个COCO 80类的检测模型</li><li>配置为：<a name="zh-cn_topic_0000001822245924_ul99501257162016"></a><a name="zh-cn_topic_0000001822245924_ul99501257162016"></a><ul id="zh-cn_topic_0000001822245924_ul99501257162016"><li>img_dirs = [COCO]</li><li>categories_group = [<p id="zh-cn_topic_0000001822245924_p12950115716204"><a name="zh-cn_topic_0000001822245924_p12950115716204"></a><a name="zh-cn_topic_0000001822245924_p12950115716204"></a>dict(category_names=[], dataset_ids=[0]),</p>
<p id="zh-cn_topic_0000001822245924_p695065792011"><a name="zh-cn_topic_0000001822245924_p695065792011"></a><a name="zh-cn_topic_0000001822245924_p695065792011"></a>]</p>
</li></ul>
</li></ul>
</li></ul>
<p id="zh-cn_topic_0000001822245924_p1326710550214"><a name="zh-cn_topic_0000001822245924_p1326710550214"></a><a name="zh-cn_topic_0000001822245924_p1326710550214"></a></p>
<a name="zh-cn_topic_0000001822245924_ul19109927112510"></a><a name="zh-cn_topic_0000001822245924_ul19109927112510"></a><ul id="zh-cn_topic_0000001822245924_ul19109927112510"><li>用例场景4：对用例3训练的80类检测模型的部分类别效果进行评估，则可以通过配置test_arg中的categories_group 进行筛选<a name="zh-cn_topic_0000001822245924_ul1310962719250"></a><a name="zh-cn_topic_0000001822245924_ul1310962719250"></a><ul id="zh-cn_topic_0000001822245924_ul1310962719250"><li>数据集详情：<a name="zh-cn_topic_0000001822245924_ul810911277252"></a><a name="zh-cn_topic_0000001822245924_ul810911277252"></a><ul id="zh-cn_topic_0000001822245924_ul810911277252"><li>COCO：包含80类</li></ul>
</li><li>目标：评估检测模型的cat、dog的检测效果</li><li>配置为：<a name="zh-cn_topic_0000001822245924_ul191096278255"></a><a name="zh-cn_topic_0000001822245924_ul191096278255"></a><ul id="zh-cn_topic_0000001822245924_ul191096278255"><li>img_dirs = [COCO]</li><li>categories_group = [<p id="zh-cn_topic_0000001822245924_p410910270252"><a name="zh-cn_topic_0000001822245924_p410910270252"></a><a name="zh-cn_topic_0000001822245924_p410910270252"></a>dict(category_names=['cat', 'dog'], dataset_ids=[0]),</p>
<p id="zh-cn_topic_0000001822245924_p1310972714256"><a name="zh-cn_topic_0000001822245924_p1310972714256"></a><a name="zh-cn_topic_0000001822245924_p1310972714256"></a>]</p>
</li></ul>
</li></ul>
</li></ul>
<p id="zh-cn_topic_0000001822245924_p970064317381"><a name="zh-cn_topic_0000001822245924_p970064317381"></a><a name="zh-cn_topic_0000001822245924_p970064317381"></a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822245924_p7515627171319"><a name="zh-cn_topic_0000001822245924_p7515627171319"></a><a name="zh-cn_topic_0000001822245924_p7515627171319"></a>检测任务与属性识别任务特有，可指定部分类别进行训练，除<a href="#zh-cn_topic_0000001868885721_p586844715610">DetectionV3</a>外支持配置多组，解决同一模型的各个训练数据集间标注不统一的问题。</p>
<a name="zh-cn_topic_0000001822245924_ul169451659175"></a><a name="zh-cn_topic_0000001822245924_ul169451659175"></a><ul id="zh-cn_topic_0000001822245924_ul169451659175"><li><a href="#zh-cn_topic_0000001822245924_p1105mcpsimp">train_args</a><a name="zh-cn_topic_0000001822245924_ul7506201313174"></a><a name="zh-cn_topic_0000001822245924_ul7506201313174"></a><ul id="zh-cn_topic_0000001822245924_ul7506201313174"><li>支持多组设置，用于指定类别分组以及用于各组训练的数据集</li><li>在已有模型基础上进行<a href="#zh-cn_topic_0000001822086088_p142mcpsimp">search</a>、<a href="#zh-cn_topic_0000001822086088_p147mcpsimp">prune</a>、<a href="#zh-cn_topic_0000001822086088_p152mcpsimp">finetune</a>等任务时，categories_group中每一组的顺序以及<a href="#zh-cn_topic_0000001868885677_p1054220477916">category_names</a>的设定须与已有模型设置一致，仅<a href="#zh-cn_topic_0000001868885677_p827mcpsimp">dataset_ids</a>可变</li></ul>
</li></ul>
<a name="zh-cn_topic_0000001822245924_ul1942722313312"></a><a name="zh-cn_topic_0000001822245924_ul1942722313312"></a><ul id="zh-cn_topic_0000001822245924_ul1942722313312"><li><a href="#zh-cn_topic_0000001822245924_p1107mcpsimp">test_args</a><a name="zh-cn_topic_0000001822245924_ul0237153253317"></a><a name="zh-cn_topic_0000001822245924_ul0237153253317"></a><ul id="zh-cn_topic_0000001822245924_ul0237153253317"><li>仅支持1组设置，且数据集数量为1，<a href="#zh-cn_topic_0000001868885677_p827mcpsimp">dataset_ids</a>为[0]，<a href="#zh-cn_topic_0000001868885677_p1054220477916">category_names</a>表示参与测试的类别</li><li>使用few_data_finetune工具：仅在使用有源域的few_data_finetune时可在test_args中传入两个数据集，分别为原始训练数据集以及新增的目标域数据集；此时categories_group也只支持配置为一组，<a href="#zh-cn_topic_0000001868885677_p827mcpsimp">dataset_ids</a>需配置为[0，1]。</li></ul>
</li></ul>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245924_row1132mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1134mcpsimp"><a name="zh-cn_topic_0000001822245924_p1134mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1134mcpsimp"></a>img_size</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1136mcpsimp"><a name="zh-cn_topic_0000001822245924_p1136mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1136mcpsimp"></a>分类模型：高宽必须相等，取值范围[32, 480]，且16字节对齐；</p>
<p id="zh-cn_topic_0000001822245924_p937113124530"><a name="zh-cn_topic_0000001822245924_p937113124530"></a><a name="zh-cn_topic_0000001822245924_p937113124530"></a>关键点检测模型：高宽不必相等，取值范围[96, 640]，且32字节对齐；</p>
<p id="zh-cn_topic_0000001822245924_p82482818536"><a name="zh-cn_topic_0000001822245924_p82482818536"></a><a name="zh-cn_topic_0000001822245924_p82482818536"></a>框检测模型：高宽不必相等，取值范围[96, 4096]（Hi3516CV610芯片时取值范围为[96, 1024]），且32字节对齐；特例<a href="#zh-cn_topic_0000001868885721_p586844715610">DetectionV3</a>当前取值范围[96, 640]，且32字节对齐；</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1137mcpsimp"><a name="zh-cn_topic_0000001822245924_p1137mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1137mcpsimp"></a>旋转框检测模型：高宽不必相等，取值范围[128, 4096]，且64字节对齐；</p>
<p id="zh-cn_topic_0000001822245924_p1770844015017"><a name="zh-cn_topic_0000001822245924_p1770844015017"></a><a name="zh-cn_topic_0000001822245924_p1770844015017"></a>语义分割模型：高宽不必相等，取值范围[256, 640]，且128字节对齐；</p>
<p id="zh-cn_topic_0000001822245924_p617154614123"><a name="zh-cn_topic_0000001822245924_p617154614123"></a><a name="zh-cn_topic_0000001822245924_p617154614123"></a>实例分割模型：高宽不必相等，取值范围[96, 640]，且32字节对齐；</p>
<p id="zh-cn_topic_0000001822245924_p1521961617131"><a name="zh-cn_topic_0000001822245924_p1521961617131"></a><a name="zh-cn_topic_0000001822245924_p1521961617131"></a>属性识别模型：高宽不必相等，取值范围[32， 480]，且16字节对齐；</p>
<p id="zh-cn_topic_0000001822245924_p101274422334"><a name="zh-cn_topic_0000001822245924_p101274422334"></a><a name="zh-cn_topic_0000001822245924_p101274422334"></a>人脸识别模型：</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p2098275114338"><a name="zh-cn_topic_0000001822245924_p2098275114338"></a><a name="zh-cn_topic_0000001822245924_p2098275114338"></a>高宽必须相等，取值范围[32, 480]，且16字节对齐。</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1139mcpsimp"><a name="zh-cn_topic_0000001822245924_p1139mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1139mcpsimp"></a>模型的输入分辨率。分类模型及人脸识别模型只支持正方形输入，检测模型、关键点检测模型、旋转框检测模型、语义分割模型及属性识别模型支持矩形输入。img_size越大，模型推理计算量越大，性能越差，但效果可能会有提升。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1140mcpsimp"><a name="zh-cn_topic_0000001822245924_p1140mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1140mcpsimp"></a>注意：①模型输入分辨率与训练集分辨率保持相同高宽比，会获得更好的模型效果</p>
<p id="zh-cn_topic_0000001822245924_p2023157134717"><a name="zh-cn_topic_0000001822245924_p2023157134717"></a><a name="zh-cn_topic_0000001822245924_p2023157134717"></a>②使用评估工具时，img_size不一致，评估结果也有可能不一致</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245924_row8811220105815"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822245924_p8811720185811"><a name="zh-cn_topic_0000001822245924_p8811720185811"></a><a name="zh-cn_topic_0000001822245924_p8811720185811"></a>unlabeled_img_dir</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245924_p19811220175811"><a name="zh-cn_topic_0000001822245924_p19811220175811"></a><a name="zh-cn_topic_0000001822245924_p19811220175811"></a>可使用绝对路径或相对路径（相对于tinyml_cmd执行所在目录的路径）。例如"./unlabeled_img_dir"，不支持特殊字符</p>
<a name="zh-cn_topic_0000001822245924_ul730134914102"></a><a name="zh-cn_topic_0000001822245924_ul730134914102"></a><ul id="zh-cn_topic_0000001822245924_ul730134914102"><li>用例场景：已训练模型在新的场景中存在误检或漏检问题，采样问题场景的码流，从中选取包含误漏检问题的图像约120帧，其中20帧按照COCO格式进行标注；10张训练集图片及标注放入'./target_train_data'目录，10张验证集图片及标注放入'./target_val_data'目录, 分别其余未标注数据放入unlabeled_false_negative_imgs目录中。<a name="zh-cn_topic_0000001822245924_ul1726964715146"></a><a name="zh-cn_topic_0000001822245924_ul1726964715146"></a><ul id="zh-cn_topic_0000001822245924_ul1726964715146"><li>配置为：<a name="zh-cn_topic_0000001822245924_ul8134112917189"></a><a name="zh-cn_topic_0000001822245924_ul8134112917189"></a><ul id="zh-cn_topic_0000001822245924_ul8134112917189"><li>train_args=dict(<p id="zh-cn_topic_0000001822245924_p176781245123217"><a name="zh-cn_topic_0000001822245924_p176781245123217"></a><a name="zh-cn_topic_0000001822245924_p176781245123217"></a><a href="#zh-cn_topic_0000001822245924_p1118mcpsimp">img_dirs</a>=['./target_train_data/images'],</p>
<p id="zh-cn_topic_0000001822245924_p720782823418"><a name="zh-cn_topic_0000001822245924_p720782823418"></a><a name="zh-cn_topic_0000001822245924_p720782823418"></a><a href="#ZH-CN_TOPIC_0000002091857237">annotations</a>=['./target_train_data/annotations/train.json'],</p>
<p id="zh-cn_topic_0000001822245924_p19637733512"><a name="zh-cn_topic_0000001822245924_p19637733512"></a><a name="zh-cn_topic_0000001822245924_p19637733512"></a>unlabeled_img_dir = "./unlabeled_false_negative_imgs",</p>
<p id="zh-cn_topic_0000001822245924_p192181233133213"><a name="zh-cn_topic_0000001822245924_p192181233133213"></a><a name="zh-cn_topic_0000001822245924_p192181233133213"></a>)</p>
</li><li>test_args=dict(<p id="zh-cn_topic_0000001822245924_p2732202133613"><a name="zh-cn_topic_0000001822245924_p2732202133613"></a><a name="zh-cn_topic_0000001822245924_p2732202133613"></a><a href="#zh-cn_topic_0000001822245924_p1118mcpsimp">img_dirs</a>=['./target_val_data/images'],</p>
<p id="zh-cn_topic_0000001822245924_p119015193362"><a name="zh-cn_topic_0000001822245924_p119015193362"></a><a name="zh-cn_topic_0000001822245924_p119015193362"></a><a href="#zh-cn_topic_0000001822245924_p1127mcpsimp">annotations</a>=['./target_val_data/annotations/val.json'],</p>
<p id="zh-cn_topic_0000001822245924_p9147169364"><a name="zh-cn_topic_0000001822245924_p9147169364"></a><a name="zh-cn_topic_0000001822245924_p9147169364"></a>)</p>
</li></ul>
</li></ul>
</li></ul>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822245924_p97267188146"><a name="zh-cn_topic_0000001822245924_p97267188146"></a><a name="zh-cn_topic_0000001822245924_p97267188146"></a>无标注数据目录路径。few_data_finetune时该项及关联项配置注意如下：</p>
<a name="zh-cn_topic_0000001822245924_ul108694137568"></a><a name="zh-cn_topic_0000001822245924_ul108694137568"></a><ul id="zh-cn_topic_0000001822245924_ul108694137568"><li>有标注的目标域训练集必须包含全部类别，且必须配置到train_args中的<a href="#zh-cn_topic_0000001822245924_p1118mcpsimp">img_dirs</a>以及<a href="#zh-cn_topic_0000001822245924_p1127mcpsimp">annotations</a></li><li>有标注的目标域测试集必须配置到test_args中的<a href="#zh-cn_topic_0000001822245924_p1118mcpsimp">img_dirs</a>以及<a href="#zh-cn_topic_0000001822245924_p1127mcpsimp">annotations</a></li><li>建议unlabeled_img_dir中图片的数量为目标域有标图片数量的10倍以内</li></ul>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245924_row861913546614"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822245924_p1661916541613"><a name="zh-cn_topic_0000001822245924_p1661916541613"></a><a name="zh-cn_topic_0000001822245924_p1661916541613"></a>source_dataset_ids</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245924_p20718445093"><a name="zh-cn_topic_0000001822245924_p20718445093"></a><a name="zh-cn_topic_0000001822245924_p20718445093"></a>列表，配置为原模型训练使用的数据集在img_dirs列表中的索引值</p>
<p id="zh-cn_topic_0000001822245924_p1961912541865"><a name="zh-cn_topic_0000001822245924_p1961912541865"></a><a name="zh-cn_topic_0000001822245924_p1961912541865"></a>非负整数，0 &lt;= 索引值 &lt;= 数据集数量 - 1</p>
<p id="zh-cn_topic_0000001822245924_p17784204518221"><a name="zh-cn_topic_0000001822245924_p17784204518221"></a><a name="zh-cn_topic_0000001822245924_p17784204518221"></a>数据集数量 = img_dirs列表中的数据集个数</p>
<a name="zh-cn_topic_0000001822245924_ul44843388378"></a><a name="zh-cn_topic_0000001822245924_ul44843388378"></a><ul id="zh-cn_topic_0000001822245924_ul44843388378"><li>用例场景，有源域的few_data_finetune，其中源域数据路径为'./source_train_data', './source_val_data', 目标场景数据为'./target_train_data', './target_val_data'<a name="zh-cn_topic_0000001822245924_ul8893164994717"></a><a name="zh-cn_topic_0000001822245924_ul8893164994717"></a><ul id="zh-cn_topic_0000001822245924_ul8893164994717"><li>配置为<a name="zh-cn_topic_0000001822245924_ul1183718559478"></a><a name="zh-cn_topic_0000001822245924_ul1183718559478"></a><ul id="zh-cn_topic_0000001822245924_ul1183718559478"><li>train_args=dict(<p id="zh-cn_topic_0000001822245924_p15909511483"><a name="zh-cn_topic_0000001822245924_p15909511483"></a><a name="zh-cn_topic_0000001822245924_p15909511483"></a><a href="#zh-cn_topic_0000001822245924_p1118mcpsimp">img_dirs</a>=['./target_train_data/images', './source_train_data/images'],</p>
<p id="zh-cn_topic_0000001822245924_p185907594819"><a name="zh-cn_topic_0000001822245924_p185907594819"></a><a name="zh-cn_topic_0000001822245924_p185907594819"></a><a href="#zh-cn_topic_0000001822245924_p1127mcpsimp">annotations</a>=['./target_train_data/annotations/train.json', './source_train_data/annotations/train.json'],</p>
<p id="zh-cn_topic_0000001822245924_p20590455480"><a name="zh-cn_topic_0000001822245924_p20590455480"></a><a name="zh-cn_topic_0000001822245924_p20590455480"></a>source_dataset_ids=[1],</p>
<p id="zh-cn_topic_0000001822245924_p157762194913"><a name="zh-cn_topic_0000001822245924_p157762194913"></a><a name="zh-cn_topic_0000001822245924_p157762194913"></a>)</p>
</li><li>test_args=dict(<p id="zh-cn_topic_0000001822245924_p75909594816"><a name="zh-cn_topic_0000001822245924_p75909594816"></a><a name="zh-cn_topic_0000001822245924_p75909594816"></a><a href="#zh-cn_topic_0000001822245924_p1118mcpsimp">img_dirs</a>=['./target_val_data/images', './source_val_data/images'],</p>
<p id="zh-cn_topic_0000001822245924_p11590256488"><a name="zh-cn_topic_0000001822245924_p11590256488"></a><a name="zh-cn_topic_0000001822245924_p11590256488"></a><a href="#zh-cn_topic_0000001822245924_p1127mcpsimp">annotations</a>=['./target_val_data/annotations/val.json', './source_val_data/annotations/val.json'],</p>
<p id="zh-cn_topic_0000001822245924_p64171815165014"><a name="zh-cn_topic_0000001822245924_p64171815165014"></a><a name="zh-cn_topic_0000001822245924_p64171815165014"></a>source_dataset_ids=[1],</p>
<p id="zh-cn_topic_0000001822245924_p65903554818"><a name="zh-cn_topic_0000001822245924_p65903554818"></a><a name="zh-cn_topic_0000001822245924_p65903554818"></a>)</p>
</li></ul>
</li></ul>
</li></ul>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822245924_p1918843520"><a name="zh-cn_topic_0000001822245924_p1918843520"></a><a name="zh-cn_topic_0000001822245924_p1918843520"></a>源域数据集索引。该项配置注意如下：</p>
<p id="zh-cn_topic_0000001822245924_p925516471100"><a name="zh-cn_topic_0000001822245924_p925516471100"></a><a name="zh-cn_topic_0000001822245924_p925516471100"></a></p>
<a name="zh-cn_topic_0000001822245924_ul6406171017281"></a><a name="zh-cn_topic_0000001822245924_ul6406171017281"></a><ul id="zh-cn_topic_0000001822245924_ul6406171017281"><li>必须将数据集中的原始数据集的索引配置该列表</li><li>使用无源域few_data_finetune时，test_args中不可配置source_dataset_ids项，否则报错</li></ul>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245924_row1142mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1144mcpsimp"><a name="zh-cn_topic_0000001822245924_p1144mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1144mcpsimp"></a>samples_per_gpu</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1146mcpsimp"><a name="zh-cn_topic_0000001822245924_p1146mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1146mcpsimp"></a>正整数，推荐为2的幂次或2的倍数</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1147mcpsimp"><a name="zh-cn_topic_0000001822245924_p1147mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1147mcpsimp"></a>1 &lt;= samples_per_gpu &lt;= 总样本数 / gpu个数</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1148mcpsimp"><a name="zh-cn_topic_0000001822245924_p1148mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1148mcpsimp"></a>gpu个数 = gpu_id列表中的id个数</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1150mcpsimp"><a name="zh-cn_topic_0000001822245924_p1150mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1150mcpsimp"></a>单张gpu一次训练时选取的数据样本数</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1151mcpsimp"><a name="zh-cn_topic_0000001822245924_p1151mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1151mcpsimp"></a>batch_size = gpu个数 * samples_per_gpu</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1152mcpsimp"><a name="zh-cn_topic_0000001822245924_p1152mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1152mcpsimp"></a>batch_size是所有gpu上一次训练时选取的数据样本总数</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1153mcpsimp"><a name="zh-cn_topic_0000001822245924_p1153mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1153mcpsimp"></a>batch_size越大，训练越稳定，耗时越短，但显存越大，参数修正越慢；batch_size越小，显存越小，但耗时越长，训练不稳定</p>
<p id="zh-cn_topic_0000001822245924_p5698171241819"><a name="zh-cn_topic_0000001822245924_p5698171241819"></a><a name="zh-cn_topic_0000001822245924_p5698171241819"></a>使用时需要根据数据集规模调整gpu个数和samples_per_gpu，得到合适的batch_size进行训练。</p>
<p id="zh-cn_topic_0000001822245924_p3430163321116"><a name="zh-cn_topic_0000001822245924_p3430163321116"></a><a name="zh-cn_topic_0000001822245924_p3430163321116"></a>对于千百张数据量级的小数据集设置batch_size为2/4/8即可（如2个gpu、samples_per_gpu=4），若设置过大batch_size会导致小数据集需要较多训练轮次才能收敛</p>
<p id="zh-cn_topic_0000001822245924_p46601433101816"><a name="zh-cn_topic_0000001822245924_p46601433101816"></a><a name="zh-cn_topic_0000001822245924_p46601433101816"></a>对于万级以上的数据集，batch_size可设置为16、32、64等较大数量，最大建议不超过256</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245924_row1154mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1156mcpsimp"><a name="zh-cn_topic_0000001822245924_p1156mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1156mcpsimp"></a>num_workers</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p166562375321"><a name="zh-cn_topic_0000001822245924_p166562375321"></a><a name="zh-cn_topic_0000001822245924_p166562375321"></a>&gt;=0，且保证任务占用的总进程数&lt;=min(系统总逻辑CPU数, 总样本数 / (samples_per_gpu * gpus * 2))。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1158mcpsimp"><a name="zh-cn_topic_0000001822245924_p1158mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1158mcpsimp"></a>任务占用的总进程数= 1 + GPU数量 * （num_workers + 1）</p>
<p id="zh-cn_topic_0000001822245924_p12338831331"><a name="zh-cn_topic_0000001822245924_p12338831331"></a><a name="zh-cn_topic_0000001822245924_p12338831331"></a>注意：使用few_data_finetune工具时，任务占用的总进程数= 1 + GPU数量 * （num_workers x 2 + 1）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1160mcpsimp"><a name="zh-cn_topic_0000001822245924_p1160mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1160mcpsimp"></a>为每块GPU加载数据的子进程数，此值越大，数据加载速度越快，开辟的进程数会成倍增大。请在运行任务前根据pytorch官方文档合理设置num_workers。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245924_row1161mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1163mcpsimp"><a name="zh-cn_topic_0000001822245924_p1163mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1163mcpsimp"></a>cache_images</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1165mcpsimp"><a name="zh-cn_topic_0000001822245924_p1165mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1165mcpsimp"></a>True 或 False</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1167mcpsimp"><a name="zh-cn_topic_0000001822245924_p1167mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1167mcpsimp"></a>是否缓存数据</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1168mcpsimp"><a name="zh-cn_topic_0000001822245924_p1168mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1168mcpsimp"></a>True：缓存数据，占用内存增加，但是数据加载加快</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822245924_p1169mcpsimp"><a name="zh-cn_topic_0000001822245924_p1169mcpsimp"></a><a name="zh-cn_topic_0000001822245924_p1169mcpsimp"></a>False：不缓存数据</p>
<p id="zh-cn_topic_0000001822245924_p5219181016613"><a name="zh-cn_topic_0000001822245924_p5219181016613"></a><a name="zh-cn_topic_0000001822245924_p5219181016613"></a>注意：①cache占用内存=</p>
<p id="zh-cn_topic_0000001822245924_p12174109611"><a name="zh-cn_topic_0000001822245924_p12174109611"></a><a name="zh-cn_topic_0000001822245924_p12174109611"></a>单份数据集的大小*卡数；cache开启状态下会动态显示单份数据集的大小，请根据系统可用内存情况合理配置此选项及相关参数，避免出现内存不够程序失败的情况。</p>
<p id="zh-cn_topic_0000001822245924_p11551322125610"><a name="zh-cn_topic_0000001822245924_p11551322125610"></a><a name="zh-cn_topic_0000001822245924_p11551322125610"></a>②当数据量较大或硬件资源较为紧张时，会出现cache时间超过30min引起运行失败的问题，此时将cache_images配置为False可以规避。</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-caution.gif) **注意：** 
>-   当任务处于稳定训练状态时，使用nvidia-smi命令查看GPU使用情况，使用htop查看CPU使用情况。
>-   训练耗时瓶颈在GPU：当任务相关的GPU的利用率都稳定于95%以上，而任务相关的CPU的利用率都较低（如70%以下），则可修改[gpu\_id](#zh-cn_topic_0000001822086040_p1796mcpsimp)，适当增加gpu数；
>-   训练耗时瓶颈在CPU：当任务相关的GPU的利用率较低（如70%以下），而任务相关的CPU的利用率都稳定于90%以上，如果系统可用cpu核数充足则优先适当提高[num\_workers](#zh-cn_topic_0000001822245924_p1156mcpsimp)；如果系统内存充足，还可将[cache\_images](#zh-cn_topic_0000001822245924_p1163mcpsimp)设置为True，进一步提速；
>-   训练时CPU&GPU利用率都很高：说明整条训练链路都在进行高效率运作，如果此时还想提速的话，可在系统资源允许的情况下，适当同时增加gpu数量和[num\_workers](#zh-cn_topic_0000001822245924_p1156mcpsimp)，并将[cache\_images](#zh-cn_topic_0000001822245924_p1163mcpsimp)设置为True；
>-   训练时CPU&GPU利用率都不高，且显存充足：说明训练资源比较丰富，如果您想加快训练速度的话，可以适当提高[samples\_per\_gpu](#zh-cn_topic_0000001822245924_p1144mcpsimp)；
>-   由于评估数据相较于训练数据量比较小，在CPU核数比较吃紧的情况下，可以适当降低[test\_args](#zh-cn_topic_0000001822245924_p1107mcpsimp)的[num\_workers](#zh-cn_topic_0000001822245924_p1156mcpsimp)；
>-   由于训练过程中需要反复申请释放CUDA显存，因此运行时间久了后可能会出现一些由内存碎片化引起的反常，比如：1.训练一段时间后，每次迭代耗时变久，甚至是训练前期的数倍；2. CUDA out of memory。此时建议停止任务，并使用[断点恢复](#zh-cn_topic_0000001822086088_p8813498594)功能续训；
>-   在训练过程中的模型效果评估阶段，如果出现主GPU利用率为0，辅GPU利用率为100%，此为正常情况，不会影响任务执行。

### categories\_group<a name="ZH-CN_TOPIC_0000002055976872"></a>

<a name="zh-cn_topic_0000001868885677_table797mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868885677_row805mcpsimp"><th class="cellrowborder" valign="top" width="10.92%" id="mcps1.1.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868885677_p807mcpsimp"><a name="zh-cn_topic_0000001868885677_p807mcpsimp"></a><a name="zh-cn_topic_0000001868885677_p807mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="11.04%" id="mcps1.1.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868885677_p809mcpsimp"><a name="zh-cn_topic_0000001868885677_p809mcpsimp"></a><a name="zh-cn_topic_0000001868885677_p809mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="21.77%" id="mcps1.1.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868885677_p811mcpsimp"><a name="zh-cn_topic_0000001868885677_p811mcpsimp"></a><a name="zh-cn_topic_0000001868885677_p811mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="56.269999999999996%" id="mcps1.1.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868885677_p813mcpsimp"><a name="zh-cn_topic_0000001868885677_p813mcpsimp"></a><a name="zh-cn_topic_0000001868885677_p813mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868885677_row814mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="10.92%" headers="mcps1.1.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885677_p816mcpsimp"><a name="zh-cn_topic_0000001868885677_p816mcpsimp"></a><a name="zh-cn_topic_0000001868885677_p816mcpsimp"></a>categories_group</p>
</td>
<td class="cellrowborder" valign="top" width="11.04%" headers="mcps1.1.5.1.2 "><p id="zh-cn_topic_0000001868885677_p1054220477916"><a name="zh-cn_topic_0000001868885677_p1054220477916"></a><a name="zh-cn_topic_0000001868885677_p1054220477916"></a>category_names</p>
</td>
<td class="cellrowborder" valign="top" width="21.77%" headers="mcps1.1.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885677_p821mcpsimp"><a name="zh-cn_topic_0000001868885677_p821mcpsimp"></a><a name="zh-cn_topic_0000001868885677_p821mcpsimp"></a>列表，成员为类别名（字符串类型）</p>
</td>
<td class="cellrowborder" valign="top" width="56.269999999999996%" headers="mcps1.1.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885677_p824mcpsimp"><a name="zh-cn_topic_0000001868885677_p824mcpsimp"></a><a name="zh-cn_topic_0000001868885677_p824mcpsimp"></a>在同一组进行训练的类别。该项配置注意如下：</p>
<a name="zh-cn_topic_0000001868885677_ul5931141120238"></a><a name="zh-cn_topic_0000001868885677_ul5931141120238"></a><ul id="zh-cn_topic_0000001868885677_ul5931141120238"><li>各组的category_names互斥，即一个类别只能存在于某一组中</li><li>若某组category_names未设定，则为该组数据集共有类别</li></ul>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885677_row825mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.1.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885677_p827mcpsimp"><a name="zh-cn_topic_0000001868885677_p827mcpsimp"></a><a name="zh-cn_topic_0000001868885677_p827mcpsimp"></a>dataset_ids</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.5.1.2 "><p id="zh-cn_topic_0000001868885677_p789194618229"><a name="zh-cn_topic_0000001868885677_p789194618229"></a><a name="zh-cn_topic_0000001868885677_p789194618229"></a>列表，成员为数据集索引（int类型）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885677_p833mcpsimp"><a name="zh-cn_topic_0000001868885677_p833mcpsimp"></a><a name="zh-cn_topic_0000001868885677_p833mcpsimp"></a>在同一组进行训练的数据集索引。该项配置注意如下：</p>
<a name="zh-cn_topic_0000001868885677_ul2331123553014"></a><a name="zh-cn_topic_0000001868885677_ul2331123553014"></a><ul id="zh-cn_topic_0000001868885677_ul2331123553014"><li>每一个数据集至少出现于一组，同一个数据集可存在于不同组</li><li>若某组未设定dataset_ids，则该组包含所有数据集</li><li>若某组设定了category_names，则该组的每个数据集必须包含category_names中的所有类别</li></ul>
</td>
</tr>
</tbody>
</table>

## model参数<a name="ZH-CN_TOPIC_0000002055818572"></a>

**表 1**  model参数

<a name="zh-cn_topic_0000001868885721_table1878mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868885721_row1886mcpsimp"><th class="cellrowborder" valign="top" width="7.31%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868885721_p1888mcpsimp"><a name="zh-cn_topic_0000001868885721_p1888mcpsimp"></a><a name="zh-cn_topic_0000001868885721_p1888mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="11.379999999999999%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868885721_p1890mcpsimp"><a name="zh-cn_topic_0000001868885721_p1890mcpsimp"></a><a name="zh-cn_topic_0000001868885721_p1890mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="40.31%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868885721_p1892mcpsimp"><a name="zh-cn_topic_0000001868885721_p1892mcpsimp"></a><a name="zh-cn_topic_0000001868885721_p1892mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="41%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868885721_p1894mcpsimp"><a name="zh-cn_topic_0000001868885721_p1894mcpsimp"></a><a name="zh-cn_topic_0000001868885721_p1894mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868885721_row1895mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="7.31%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885721_p1897mcpsimp"><a name="zh-cn_topic_0000001868885721_p1897mcpsimp"></a><a name="zh-cn_topic_0000001868885721_p1897mcpsimp"></a>model</p>
<p id="zh-cn_topic_0000001868885721_p15214135818215"><a name="zh-cn_topic_0000001868885721_p15214135818215"></a><a name="zh-cn_topic_0000001868885721_p15214135818215"></a></p>
</td>
<td class="cellrowborder" valign="top" width="11.379999999999999%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885721_p1899mcpsimp"><a name="zh-cn_topic_0000001868885721_p1899mcpsimp"></a><a name="zh-cn_topic_0000001868885721_p1899mcpsimp"></a>load_from</p>
</td>
<td class="cellrowborder" valign="top" width="40.31%" headers="mcps1.2.5.1.3 "><a name="zh-cn_topic_0000001868885721_ol197122554512"></a><a name="zh-cn_topic_0000001868885721_ol197122554512"></a><ol id="zh-cn_topic_0000001868885721_ol197122554512"><li xml:lang="en-US">可使用绝对路径或相对路径（相对于tinyml_cmd执行所在目录的路径），如'./best.checkpoint'（适用工具：finetune、prune、eval）</li><li>可传入<a href="#zh-cn_topic_0000001868885721_table1337114010121">表2</a>内置模型结构名称（适用工具：finetune、search）</li><li>对于few_data_finetune功能时，仅支持传入checkpoint路径</li><li>传入checkpoint路径时不支持中文以及特殊字符</li><li>对于QAT功能，仅支持传入checkpoint路径</li><li>需传入与当前配置文件模型类型匹配的checkpoint</li></ol>
</td>
<td class="cellrowborder" valign="top" width="41%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885721_p1903mcpsimp"><a name="zh-cn_topic_0000001868885721_p1903mcpsimp"></a><a name="zh-cn_topic_0000001868885721_p1903mcpsimp"></a>pc端模型路径或内置模型结构名称</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row22141158142119"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868885721_p1321445892111"><a name="zh-cn_topic_0000001868885721_p1321445892111"></a><a name="zh-cn_topic_0000001868885721_p1321445892111"></a>strict</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868885721_p1021418586214"><a name="zh-cn_topic_0000001868885721_p1021418586214"></a><a name="zh-cn_topic_0000001868885721_p1021418586214"></a>True 或 False（适用工具：<a href="#zh-cn_topic_0000001822086076_p1271mcpsimp">微调（finetune）</a>）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><a name="zh-cn_topic_0000001868885721_ol61021458112112"></a><a name="zh-cn_topic_0000001868885721_ol61021458112112"></a><ol id="zh-cn_topic_0000001868885721_ol61021458112112"><li>当load_from为checkpoint时，strict配置为True，则要求输入checkpoint与数据集的类别完全匹配</li><li>当load_from为checkpoint时，strict配置为False，则输入checkpoint与数据集类别不需要一致，仅使用部分预训练权重</li><li>当load_from不为checkpoint，strict配置不生效</li></ol>
</td>
</tr>
</tbody>
</table>

**表 2**  ModelZoo

<a name="zh-cn_topic_0000001868885721_table1337114010121"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868885721_row15372164051214"><th class="cellrowborder" valign="top" width="19.24192419241924%" id="mcps1.2.4.1.1"><p id="zh-cn_topic_0000001868885721_p16372174018120"><a name="zh-cn_topic_0000001868885721_p16372174018120"></a><a name="zh-cn_topic_0000001868885721_p16372174018120"></a>模型名称</p>
</th>
<th class="cellrowborder" valign="top" width="14.931493149314932%" id="mcps1.2.4.1.2"><p id="zh-cn_topic_0000001868885721_p12372540181212"><a name="zh-cn_topic_0000001868885721_p12372540181212"></a><a name="zh-cn_topic_0000001868885721_p12372540181212"></a>任务类型</p>
</th>
<th class="cellrowborder" valign="top" width="65.82658265826583%" id="mcps1.2.4.1.3"><p id="zh-cn_topic_0000001868885721_p737244001211"><a name="zh-cn_topic_0000001868885721_p737244001211"></a><a name="zh-cn_topic_0000001868885721_p737244001211"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868885721_row537214071220"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p1437284091218"><a name="zh-cn_topic_0000001868885721_p1437284091218"></a><a name="zh-cn_topic_0000001868885721_p1437284091218"></a>DetectionV2</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p7730171132115"><a name="zh-cn_topic_0000001868885721_p7730171132115"></a><a name="zh-cn_topic_0000001868885721_p7730171132115"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p66926433221"><a name="zh-cn_topic_0000001868885721_p66926433221"></a><a name="zh-cn_topic_0000001868885721_p66926433221"></a>检测模型V2版本</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row179861743115611"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p586844715610"><a name="zh-cn_topic_0000001868885721_p586844715610"></a><a name="zh-cn_topic_0000001868885721_p586844715610"></a>DetectionV3</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p18868247165613"><a name="zh-cn_topic_0000001868885721_p18868247165613"></a><a name="zh-cn_topic_0000001868885721_p18868247165613"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p18691476565"><a name="zh-cn_topic_0000001868885721_p18691476565"></a><a name="zh-cn_topic_0000001868885721_p18691476565"></a>检测模型V3版本，推理性能优于DetectionV2，效果略低于DetectionV2</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row188491889227"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p11850882221"><a name="zh-cn_topic_0000001868885721_p11850882221"></a><a name="zh-cn_topic_0000001868885721_p11850882221"></a>DetectionV2_1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p17850158152215"><a name="zh-cn_topic_0000001868885721_p17850158152215"></a><a name="zh-cn_topic_0000001868885721_p17850158152215"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p1485011802219"><a name="zh-cn_topic_0000001868885721_p1485011802219"></a><a name="zh-cn_topic_0000001868885721_p1485011802219"></a>检测模型V2_1版本，推理性能优于DetectionV3，效果略低于DetectionV3</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row769718337404"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p176984330402"><a name="zh-cn_topic_0000001868885721_p176984330402"></a><a name="zh-cn_topic_0000001868885721_p176984330402"></a>DetectionV2_2</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p56981933144010"><a name="zh-cn_topic_0000001868885721_p56981933144010"></a><a name="zh-cn_topic_0000001868885721_p56981933144010"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p96981833134012"><a name="zh-cn_topic_0000001868885721_p96981833134012"></a><a name="zh-cn_topic_0000001868885721_p96981833134012"></a>检测模型V2_2版本，推理带宽优于DetectionV2，效果持平DetectionV2</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row1887845414365"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p587855493617"><a name="zh-cn_topic_0000001868885721_p587855493617"></a><a name="zh-cn_topic_0000001868885721_p587855493617"></a>DetectionV2_3</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p1587805416361"><a name="zh-cn_topic_0000001868885721_p1587805416361"></a><a name="zh-cn_topic_0000001868885721_p1587805416361"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p2878115416361"><a name="zh-cn_topic_0000001868885721_p2878115416361"></a><a name="zh-cn_topic_0000001868885721_p2878115416361"></a>检测模型V2_3版本，基于DetectionV2的小型化模型</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row1616215588366"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p14162185893613"><a name="zh-cn_topic_0000001868885721_p14162185893613"></a><a name="zh-cn_topic_0000001868885721_p14162185893613"></a>DetectionV2_4</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p10162658143618"><a name="zh-cn_topic_0000001868885721_p10162658143618"></a><a name="zh-cn_topic_0000001868885721_p10162658143618"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p316214586367"><a name="zh-cn_topic_0000001868885721_p316214586367"></a><a name="zh-cn_topic_0000001868885721_p316214586367"></a>检测模型V2_4版本，基于DetectionV2的小型化模型，性能优于V2_3</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row12600912377"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p3600201113717"><a name="zh-cn_topic_0000001868885721_p3600201113717"></a><a name="zh-cn_topic_0000001868885721_p3600201113717"></a>DetectionV2_5</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p1860017112372"><a name="zh-cn_topic_0000001868885721_p1860017112372"></a><a name="zh-cn_topic_0000001868885721_p1860017112372"></a>检测</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p1360016103713"><a name="zh-cn_topic_0000001868885721_p1360016103713"></a><a name="zh-cn_topic_0000001868885721_p1360016103713"></a>检测模型V2_5版本，基于DetectionV2的小型化模型，效果优于V2_3</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row67561156135314"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p19756356165310"><a name="zh-cn_topic_0000001868885721_p19756356165310"></a><a name="zh-cn_topic_0000001868885721_p19756356165310"></a>KeypointDetectionV1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p18756356175313"><a name="zh-cn_topic_0000001868885721_p18756356175313"></a><a name="zh-cn_topic_0000001868885721_p18756356175313"></a>关键点检测</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p575715612531"><a name="zh-cn_topic_0000001868885721_p575715612531"></a><a name="zh-cn_topic_0000001868885721_p575715612531"></a>关键点检测模型V1版本</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row284709124115"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p68471893412"><a name="zh-cn_topic_0000001868885721_p68471893412"></a><a name="zh-cn_topic_0000001868885721_p68471893412"></a>KeypointDetectionV1_1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p188472954115"><a name="zh-cn_topic_0000001868885721_p188472954115"></a><a name="zh-cn_topic_0000001868885721_p188472954115"></a>关键点检测</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p084720914419"><a name="zh-cn_topic_0000001868885721_p084720914419"></a><a name="zh-cn_topic_0000001868885721_p084720914419"></a>关键点检测模型V1_1版本，效果优于V1</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row20852502365"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p28524093617"><a name="zh-cn_topic_0000001868885721_p28524093617"></a><a name="zh-cn_topic_0000001868885721_p28524093617"></a>OBBDetectionV1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p78521020369"><a name="zh-cn_topic_0000001868885721_p78521020369"></a><a name="zh-cn_topic_0000001868885721_p78521020369"></a>旋转框检测</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p138521501360"><a name="zh-cn_topic_0000001868885721_p138521501360"></a><a name="zh-cn_topic_0000001868885721_p138521501360"></a>旋转框检测模型V1版本</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row1137274010128"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p12372240151220"><a name="zh-cn_topic_0000001868885721_p12372240151220"></a><a name="zh-cn_topic_0000001868885721_p12372240151220"></a>ClassificationV1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p1137334012129"><a name="zh-cn_topic_0000001868885721_p1137334012129"></a><a name="zh-cn_topic_0000001868885721_p1137334012129"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p5373164011124"><a name="zh-cn_topic_0000001868885721_p5373164011124"></a><a name="zh-cn_topic_0000001868885721_p5373164011124"></a>分类模型V1版本</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row1237344031215"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p16373134014127"><a name="zh-cn_topic_0000001868885721_p16373134014127"></a><a name="zh-cn_topic_0000001868885721_p16373134014127"></a>ClassificationV2</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p437324011215"><a name="zh-cn_topic_0000001868885721_p437324011215"></a><a name="zh-cn_topic_0000001868885721_p437324011215"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p5892528141411"><a name="zh-cn_topic_0000001868885721_p5892528141411"></a><a name="zh-cn_topic_0000001868885721_p5892528141411"></a>分类模型V2版本，效果优于ClassificationV1</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row19991751142215"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p129921251122211"><a name="zh-cn_topic_0000001868885721_p129921251122211"></a><a name="zh-cn_topic_0000001868885721_p129921251122211"></a>ClassificationV1_1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p89921551132215"><a name="zh-cn_topic_0000001868885721_p89921551132215"></a><a name="zh-cn_topic_0000001868885721_p89921551132215"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p39921051182212"><a name="zh-cn_topic_0000001868885721_p39921051182212"></a><a name="zh-cn_topic_0000001868885721_p39921051182212"></a>分类模型V1_1版本，推理性能优于ClassificationV1</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row12933839125319"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p1693443945317"><a name="zh-cn_topic_0000001868885721_p1693443945317"></a><a name="zh-cn_topic_0000001868885721_p1693443945317"></a>ClassificationV1_2</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p993463945315"><a name="zh-cn_topic_0000001868885721_p993463945315"></a><a name="zh-cn_topic_0000001868885721_p993463945315"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p39346396535"><a name="zh-cn_topic_0000001868885721_p39346396535"></a><a name="zh-cn_topic_0000001868885721_p39346396535"></a>分类模型V1_2版本，推理性能相较于ClassificationV2有明显优势，效果略低于ClassificationV2</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row1935834914112"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p19358649114119"><a name="zh-cn_topic_0000001868885721_p19358649114119"></a><a name="zh-cn_topic_0000001868885721_p19358649114119"></a>ClassificationV1_3</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p53591049104117"><a name="zh-cn_topic_0000001868885721_p53591049104117"></a><a name="zh-cn_topic_0000001868885721_p53591049104117"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p5359249184116"><a name="zh-cn_topic_0000001868885721_p5359249184116"></a><a name="zh-cn_topic_0000001868885721_p5359249184116"></a>分类模型V1_3版本，推理性能优于ClassificationV1_1</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row96798565363"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p8680165663614"><a name="zh-cn_topic_0000001868885721_p8680165663614"></a><a name="zh-cn_topic_0000001868885721_p8680165663614"></a>ClassificationV2_1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p13680105633619"><a name="zh-cn_topic_0000001868885721_p13680105633619"></a><a name="zh-cn_topic_0000001868885721_p13680105633619"></a>分类</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p1468025643614"><a name="zh-cn_topic_0000001868885721_p1468025643614"></a><a name="zh-cn_topic_0000001868885721_p1468025643614"></a>分类模型V2_1版本，推理带宽优于ClassificationV2，效果持平ClassificationV2</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row202071137185214"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p220833705216"><a name="zh-cn_topic_0000001868885721_p220833705216"></a><a name="zh-cn_topic_0000001868885721_p220833705216"></a>SemanticSegmentationV1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p102081237125212"><a name="zh-cn_topic_0000001868885721_p102081237125212"></a><a name="zh-cn_topic_0000001868885721_p102081237125212"></a>语义分割</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p320813775212"><a name="zh-cn_topic_0000001868885721_p320813775212"></a><a name="zh-cn_topic_0000001868885721_p320813775212"></a>语义分割V1版本</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row19371193612132"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p1937193621311"><a name="zh-cn_topic_0000001868885721_p1937193621311"></a><a name="zh-cn_topic_0000001868885721_p1937193621311"></a>InstanceSegmentationV1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p19371193601313"><a name="zh-cn_topic_0000001868885721_p19371193601313"></a><a name="zh-cn_topic_0000001868885721_p19371193601313"></a>实例分割</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p1037153617138"><a name="zh-cn_topic_0000001868885721_p1037153617138"></a><a name="zh-cn_topic_0000001868885721_p1037153617138"></a>实例分割V1版本</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row0262518121519"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p830712361157"><a name="zh-cn_topic_0000001868885721_p830712361157"></a><a name="zh-cn_topic_0000001868885721_p830712361157"></a>AttributeRecognitionV1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p526351817152"><a name="zh-cn_topic_0000001868885721_p526351817152"></a><a name="zh-cn_topic_0000001868885721_p526351817152"></a>属性识别</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p72636182158"><a name="zh-cn_topic_0000001868885721_p72636182158"></a><a name="zh-cn_topic_0000001868885721_p72636182158"></a>属性识别V1版本</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885721_row184516415143"><td class="cellrowborder" valign="top" width="19.24192419241924%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001868885721_p784515471412"><a name="zh-cn_topic_0000001868885721_p784515471412"></a><a name="zh-cn_topic_0000001868885721_p784515471412"></a>RecognitionV1</p>
</td>
<td class="cellrowborder" valign="top" width="14.931493149314932%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001868885721_p3845154151415"><a name="zh-cn_topic_0000001868885721_p3845154151415"></a><a name="zh-cn_topic_0000001868885721_p3845154151415"></a>人脸识别</p>
</td>
<td class="cellrowborder" valign="top" width="65.82658265826583%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001868885721_p1684524111418"><a name="zh-cn_topic_0000001868885721_p1684524111418"></a><a name="zh-cn_topic_0000001868885721_p1684524111418"></a>人脸识别V1版本</p>
</td>
</tr>
</tbody>
</table>

## pipeline参数<a name="ZH-CN_TOPIC_0000002091975821"></a>

-   **[search（搜索工具）pipeline参数](#ZH-CN_TOPIC_0000002091857241)**  

-   **[prune（剪枝工具）pipeline参数](#ZH-CN_TOPIC_0000002055976876)**  

-   **[finetune（微调工具）pipeline参数](#ZH-CN_TOPIC_0000002055818576)**  

-   **[auto\_hp参数](#ZH-CN_TOPIC_0000002091975825)**  

-   **[train,finetune参数](#ZH-CN_TOPIC_0000002091857245)**  

-   **[deploy参数](#ZH-CN_TOPIC_0000002055976880)**  

-   **[search参数](#ZH-CN_TOPIC_0000002055818580)**  

-   **[target参数](#ZH-CN_TOPIC_0000002091975829)**  

-   **[performances参数](#ZH-CN_TOPIC_0000002091857249)**  

-   **[strategy参数](#ZH-CN_TOPIC_0000002055976884)**  

-   **[priority参数](#ZH-CN_TOPIC_0000002055818584)**  

-   **[prune参数](#ZH-CN_TOPIC_0000002091975833)**  

-   **[quant参数](#ZH-CN_TOPIC_0000002091857253)**  

-   **[activation\_quant\_params参数](#ZH-CN_TOPIC_0000002055976888)**  

-   **[weight\_quant\_params参数](#ZH-CN_TOPIC_0000002055818588)**  

-   **[quantizer\_args参数](#ZH-CN_TOPIC_0000002091975837)**  

### search（搜索工具）pipeline参数<a name="ZH-CN_TOPIC_0000002091857241"></a>

**表 1**  search pipeline参数

<a name="zh-cn_topic_0000001868925469_table1034mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925469_row1042mcpsimp"><th class="cellrowborder" valign="top" width="12%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1044mcpsimp"><a name="zh-cn_topic_0000001868925469_p1044mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1044mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="24%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1046mcpsimp"><a name="zh-cn_topic_0000001868925469_p1046mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1046mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1048mcpsimp"><a name="zh-cn_topic_0000001868925469_p1048mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1048mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1050mcpsimp"><a name="zh-cn_topic_0000001868925469_p1050mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1050mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925469_row9316238965"><td class="cellrowborder" rowspan="4" valign="top" width="12%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925469_p431714384610"><a name="zh-cn_topic_0000001868925469_p431714384610"></a><a name="zh-cn_topic_0000001868925469_p431714384610"></a>pipeline</p>
<p id="zh-cn_topic_0000001868925469_p7973114018247"><a name="zh-cn_topic_0000001868925469_p7973114018247"></a><a name="zh-cn_topic_0000001868925469_p7973114018247"></a></p>
<p id="zh-cn_topic_0000001868925469_p1319113197365"><a name="zh-cn_topic_0000001868925469_p1319113197365"></a><a name="zh-cn_topic_0000001868925469_p1319113197365"></a></p>
<p id="zh-cn_topic_0000001868925469_p121915194362"><a name="zh-cn_topic_0000001868925469_p121915194362"></a><a name="zh-cn_topic_0000001868925469_p121915194362"></a></p>
<p id="zh-cn_topic_0000001868925469_p1019171910363"><a name="zh-cn_topic_0000001868925469_p1019171910363"></a><a name="zh-cn_topic_0000001868925469_p1019171910363"></a></p>
</td>
<td class="cellrowborder" valign="top" width="24%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925469_p15317113810619"><a name="zh-cn_topic_0000001868925469_p15317113810619"></a><a name="zh-cn_topic_0000001868925469_p15317113810619"></a>auto_hp</p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868925469_p1131718387618"><a name="zh-cn_topic_0000001868925469_p1131718387618"></a><a name="zh-cn_topic_0000001868925469_p1131718387618"></a>详见<a href="#ZH-CN_TOPIC_0000002091975825">auto_hp</a></p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001868925469_p1157793051910"><a name="zh-cn_topic_0000001868925469_p1157793051910"></a><a name="zh-cn_topic_0000001868925469_p1157793051910"></a>自动化超参搜索参数</p>
<p id="zh-cn_topic_0000001868925469_p11381921424"><a name="zh-cn_topic_0000001868925469_p11381921424"></a><a name="zh-cn_topic_0000001868925469_p11381921424"></a>可配置项，若不配置（删掉整个auto_hp字典）则不开启自动化超参搜索环节</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925469_row1061mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1063mcpsimp"><a name="zh-cn_topic_0000001868925469_p1063mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1063mcpsimp"></a>search</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1065mcpsimp"><a name="zh-cn_topic_0000001868925469_p1065mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1065mcpsimp"></a>详见<a href="#zh-cn_topic_0000001822086052_p1654mcpsimp">search</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1068mcpsimp"><a name="zh-cn_topic_0000001868925469_p1068mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1068mcpsimp"></a>模型搜索参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925469_row1069mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1071mcpsimp"><a name="zh-cn_topic_0000001868925469_p1071mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1071mcpsimp"></a>finetune</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1073mcpsimp"><a name="zh-cn_topic_0000001868925469_p1073mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1073mcpsimp"></a>详见<a href="#zh-cn_topic_0000001868925521_p1433mcpsimp">finetune</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1076mcpsimp"><a name="zh-cn_topic_0000001868925469_p1076mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1076mcpsimp"></a>模型微调参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925469_row1077mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1079mcpsimp"><a name="zh-cn_topic_0000001868925469_p1079mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1079mcpsimp"></a>deploy</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1081mcpsimp"><a name="zh-cn_topic_0000001868925469_p1081mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1081mcpsimp"></a>详见<a href="#zh-cn_topic_0000001868925509_p1924mcpsimp">deploy</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925469_p1084mcpsimp"><a name="zh-cn_topic_0000001868925469_p1084mcpsimp"></a><a name="zh-cn_topic_0000001868925469_p1084mcpsimp"></a>板端模型部署参数</p>
</td>
</tr>
</tbody>
</table>

### prune（剪枝工具）pipeline参数<a name="ZH-CN_TOPIC_0000002055976876"></a>

**表 1**  prune pipeline参数

<a name="zh-cn_topic_0000001822245896_table1352mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822245896_row1360mcpsimp"><th class="cellrowborder" valign="top" width="12%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1362mcpsimp"><a name="zh-cn_topic_0000001822245896_p1362mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1362mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="24%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1364mcpsimp"><a name="zh-cn_topic_0000001822245896_p1364mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1364mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1366mcpsimp"><a name="zh-cn_topic_0000001822245896_p1366mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1366mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1368mcpsimp"><a name="zh-cn_topic_0000001822245896_p1368mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1368mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822245896_row186371548201010"><td class="cellrowborder" rowspan="5" valign="top" width="12%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822245896_p363811481103"><a name="zh-cn_topic_0000001822245896_p363811481103"></a><a name="zh-cn_topic_0000001822245896_p363811481103"></a>pipeline</p>
</td>
<td class="cellrowborder" valign="top" width="24%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822245896_p15317113810619"><a name="zh-cn_topic_0000001822245896_p15317113810619"></a><a name="zh-cn_topic_0000001822245896_p15317113810619"></a>auto_hp</p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822245896_p763844811013"><a name="zh-cn_topic_0000001822245896_p763844811013"></a><a name="zh-cn_topic_0000001822245896_p763844811013"></a>详见<a href="#ZH-CN_TOPIC_0000002091975825">auto_hp</a></p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001822245896_p1963854819102"><a name="zh-cn_topic_0000001822245896_p1963854819102"></a><a name="zh-cn_topic_0000001822245896_p1963854819102"></a>自动化超参搜索参数</p>
<p id="zh-cn_topic_0000001822245896_p11381921424"><a name="zh-cn_topic_0000001822245896_p11381921424"></a><a name="zh-cn_topic_0000001822245896_p11381921424"></a>可配置项，若不配置（删掉整个auto_hp字典）则不开启自动化超参搜索环节</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245896_row1369mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1373mcpsimp"><a name="zh-cn_topic_0000001822245896_p1373mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1373mcpsimp"></a>train</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1375mcpsimp"><a name="zh-cn_topic_0000001822245896_p1375mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1375mcpsimp"></a>详见<a href="#zh-cn_topic_0000001868925521_p1431mcpsimp">train</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1378mcpsimp"><a name="zh-cn_topic_0000001822245896_p1378mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1378mcpsimp"></a>初始训练参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245896_row1379mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1381mcpsimp"><a name="zh-cn_topic_0000001822245896_p1381mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1381mcpsimp"></a>prune</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1383mcpsimp"><a name="zh-cn_topic_0000001822245896_p1383mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1383mcpsimp"></a>详见<a href="#zh-cn_topic_0000001822086056_p1690mcpsimp">prune</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1386mcpsimp"><a name="zh-cn_topic_0000001822245896_p1386mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1386mcpsimp"></a>模型剪枝参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245896_row1387mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1389mcpsimp"><a name="zh-cn_topic_0000001822245896_p1389mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1389mcpsimp"></a>finetune</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1391mcpsimp"><a name="zh-cn_topic_0000001822245896_p1391mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1391mcpsimp"></a>详见<a href="#zh-cn_topic_0000001868925521_p1433mcpsimp">finetune</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1394mcpsimp"><a name="zh-cn_topic_0000001822245896_p1394mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1394mcpsimp"></a>模型微调参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822245896_row1395mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1397mcpsimp"><a name="zh-cn_topic_0000001822245896_p1397mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1397mcpsimp"></a>deploy</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1399mcpsimp"><a name="zh-cn_topic_0000001822245896_p1399mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1399mcpsimp"></a>详见<a href="#zh-cn_topic_0000001868925509_p1924mcpsimp">deploy</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245896_p1402mcpsimp"><a name="zh-cn_topic_0000001822245896_p1402mcpsimp"></a><a name="zh-cn_topic_0000001822245896_p1402mcpsimp"></a>板端模型部署参数</p>
</td>
</tr>
</tbody>
</table>

### finetune（微调工具）pipeline参数<a name="ZH-CN_TOPIC_0000002055818576"></a>

**表 1**  finetune pipeline参数

<a name="zh-cn_topic_0000001868885685_table426mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868885685_row434mcpsimp"><th class="cellrowborder" valign="top" width="12%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868885685_p436mcpsimp"><a name="zh-cn_topic_0000001868885685_p436mcpsimp"></a><a name="zh-cn_topic_0000001868885685_p436mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="24%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868885685_p438mcpsimp"><a name="zh-cn_topic_0000001868885685_p438mcpsimp"></a><a name="zh-cn_topic_0000001868885685_p438mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868885685_p440mcpsimp"><a name="zh-cn_topic_0000001868885685_p440mcpsimp"></a><a name="zh-cn_topic_0000001868885685_p440mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868885685_p442mcpsimp"><a name="zh-cn_topic_0000001868885685_p442mcpsimp"></a><a name="zh-cn_topic_0000001868885685_p442mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868885685_row1548123981119"><td class="cellrowborder" rowspan="4" valign="top" width="12%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868885685_p849183941113"><a name="zh-cn_topic_0000001868885685_p849183941113"></a><a name="zh-cn_topic_0000001868885685_p849183941113"></a>pipeline</p>
<p id="zh-cn_topic_0000001868885685_p17517133914913"><a name="zh-cn_topic_0000001868885685_p17517133914913"></a><a name="zh-cn_topic_0000001868885685_p17517133914913"></a></p>
</td>
<td class="cellrowborder" valign="top" width="24%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868885685_p18491539141119"><a name="zh-cn_topic_0000001868885685_p18491539141119"></a><a name="zh-cn_topic_0000001868885685_p18491539141119"></a>auto_hp</p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868885685_p1749193916117"><a name="zh-cn_topic_0000001868885685_p1749193916117"></a><a name="zh-cn_topic_0000001868885685_p1749193916117"></a>详见<a href="#ZH-CN_TOPIC_0000002091975825">auto_hp</a></p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001868885685_p14499397110"><a name="zh-cn_topic_0000001868885685_p14499397110"></a><a name="zh-cn_topic_0000001868885685_p14499397110"></a>自动化超参搜索参数</p>
<p id="zh-cn_topic_0000001868885685_p11381921424"><a name="zh-cn_topic_0000001868885685_p11381921424"></a><a name="zh-cn_topic_0000001868885685_p11381921424"></a>可配置项，若不配置（删掉整个auto_hp字典）则不开启自动化超参搜索环节</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885685_row443mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885685_p447mcpsimp"><a name="zh-cn_topic_0000001868885685_p447mcpsimp"></a><a name="zh-cn_topic_0000001868885685_p447mcpsimp"></a>train</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885685_p450mcpsimp"><a name="zh-cn_topic_0000001868885685_p450mcpsimp"></a><a name="zh-cn_topic_0000001868885685_p450mcpsimp"></a>详见<a href="#zh-cn_topic_0000001868925521_p1431mcpsimp">train</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885685_p453mcpsimp"><a name="zh-cn_topic_0000001868885685_p453mcpsimp"></a><a name="zh-cn_topic_0000001868885685_p453mcpsimp"></a>训练参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885685_row454mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885685_p456mcpsimp"><a name="zh-cn_topic_0000001868885685_p456mcpsimp"></a><a name="zh-cn_topic_0000001868885685_p456mcpsimp"></a>deploy</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885685_p459mcpsimp"><a name="zh-cn_topic_0000001868885685_p459mcpsimp"></a><a name="zh-cn_topic_0000001868885685_p459mcpsimp"></a>详见<a href="#zh-cn_topic_0000001868925509_p1924mcpsimp">deploy</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885685_p462mcpsimp"><a name="zh-cn_topic_0000001868885685_p462mcpsimp"></a><a name="zh-cn_topic_0000001868885685_p462mcpsimp"></a>板端模型部署参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885685_row95178391099"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868885685_p12517339791"><a name="zh-cn_topic_0000001868885685_p12517339791"></a><a name="zh-cn_topic_0000001868885685_p12517339791"></a>quant</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868885685_p351763919918"><a name="zh-cn_topic_0000001868885685_p351763919918"></a><a name="zh-cn_topic_0000001868885685_p351763919918"></a>详见<a href="#zh-cn_topic_0000001876057588_table11881149181211">表1 quant参数</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868885685_p75171239598"><a name="zh-cn_topic_0000001868885685_p75171239598"></a><a name="zh-cn_topic_0000001868885685_p75171239598"></a>模型量化感知训练参数</p>
</td>
</tr>
</tbody>
</table>

### auto\_hp参数<a name="ZH-CN_TOPIC_0000002091975825"></a>

**表 1**  auto\_hp参数

<a name="zh-cn_topic_0000001868925497_table426mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925497_row434mcpsimp"><th class="cellrowborder" valign="top" width="12%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925497_p436mcpsimp"><a name="zh-cn_topic_0000001868925497_p436mcpsimp"></a><a name="zh-cn_topic_0000001868925497_p436mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="24%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868925497_p438mcpsimp"><a name="zh-cn_topic_0000001868925497_p438mcpsimp"></a><a name="zh-cn_topic_0000001868925497_p438mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868925497_p440mcpsimp"><a name="zh-cn_topic_0000001868925497_p440mcpsimp"></a><a name="zh-cn_topic_0000001868925497_p440mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="32%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868925497_p442mcpsimp"><a name="zh-cn_topic_0000001868925497_p442mcpsimp"></a><a name="zh-cn_topic_0000001868925497_p442mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925497_row1548123981119"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925497_p849183941113"><a name="zh-cn_topic_0000001868925497_p849183941113"></a><a name="zh-cn_topic_0000001868925497_p849183941113"></a>auto_hp</p>
</td>
<td class="cellrowborder" valign="top" width="24%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925497_p18491539141119"><a name="zh-cn_topic_0000001868925497_p18491539141119"></a><a name="zh-cn_topic_0000001868925497_p18491539141119"></a>hyperparameters</p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868925497_p2838181619173"><a name="zh-cn_topic_0000001868925497_p2838181619173"></a><a name="zh-cn_topic_0000001868925497_p2838181619173"></a>'lr'</p>
</td>
<td class="cellrowborder" valign="top" width="32%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001868925497_p14499397110"><a name="zh-cn_topic_0000001868925497_p14499397110"></a><a name="zh-cn_topic_0000001868925497_p14499397110"></a>自动化超参搜索的超参类型列表，现在仅支持学习率</p>
<p id="zh-cn_topic_0000001868925497_p14349184399"><a name="zh-cn_topic_0000001868925497_p14349184399"></a><a name="zh-cn_topic_0000001868925497_p14349184399"></a>使用few_data_finetune功能时，默认会启用auto_hp功能，此处若删除auto_hp配置项，仅会关闭对 lr 的搜索。</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-caution.gif) **注意：** 
>-   开启auto\_hp时，会在服务器临时目录下生成临时文件夹ray，随着任务的执行次数增多，占用的存储空间会变大。用户需定期清理，避免空间不足而引起任务不可运行；
>-   服务器临时目录为系统环境变量“TMPDIR”所指定的目录，若未设置该环境变量，则默认为“/tmp”；
>-   在有resume需求或auto\_hp任务正在运行时，切忌进行临时文件清理，避免任务执行失败。

### train,finetune参数<a name="ZH-CN_TOPIC_0000002091857245"></a>

**表 1**  train,finetune参数

<a name="zh-cn_topic_0000001868925521_table1412mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925521_row1420mcpsimp"><th class="cellrowborder" valign="top" width="12%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1422mcpsimp"><a name="zh-cn_topic_0000001868925521_p1422mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1422mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="24%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1424mcpsimp"><a name="zh-cn_topic_0000001868925521_p1424mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1424mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="21%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1426mcpsimp"><a name="zh-cn_topic_0000001868925521_p1426mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1426mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="43%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1428mcpsimp"><a name="zh-cn_topic_0000001868925521_p1428mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1428mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925521_row2997181917218"><td class="cellrowborder" rowspan="5" valign="top" width="12%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1431mcpsimp"><a name="zh-cn_topic_0000001868925521_p1431mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1431mcpsimp"></a>train</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1432mcpsimp"><a name="zh-cn_topic_0000001868925521_p1432mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1432mcpsimp"></a>或</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1433mcpsimp"><a name="zh-cn_topic_0000001868925521_p1433mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1433mcpsimp"></a>finetune</p>
</td>
<td class="cellrowborder" valign="top" width="24%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925521_p399717198216"><a name="zh-cn_topic_0000001868925521_p399717198216"></a><a name="zh-cn_topic_0000001868925521_p399717198216"></a>mode</p>
</td>
<td class="cellrowborder" valign="top" width="21%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868925521_p4997519152116"><a name="zh-cn_topic_0000001868925521_p4997519152116"></a><a name="zh-cn_topic_0000001868925521_p4997519152116"></a>'slow'或'fast'</p>
</td>
<td class="cellrowborder" valign="top" width="43%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001868925521_p367613202248"><a name="zh-cn_topic_0000001868925521_p367613202248"></a><a name="zh-cn_topic_0000001868925521_p367613202248"></a>仅在使用few_data_finetune时配置:</p>
<p id="zh-cn_topic_0000001868925521_p159971319152113"><a name="zh-cn_topic_0000001868925521_p159971319152113"></a><a name="zh-cn_topic_0000001868925521_p159971319152113"></a>1、配置为'fast'则使用快速finetune，训练速度较快，时长较短，此时无需配置unlabeled_img_dir 以及 teacher_load_from</p>
<p id="zh-cn_topic_0000001868925521_p9231244182618"><a name="zh-cn_topic_0000001868925521_p9231244182618"></a><a name="zh-cn_topic_0000001868925521_p9231244182618"></a>2、配置为'slow'则其训练时长较长，目标场景效果优于fast模式</p>
<p id="zh-cn_topic_0000001868925521_p1929103217160"><a name="zh-cn_topic_0000001868925521_p1929103217160"></a><a name="zh-cn_topic_0000001868925521_p1929103217160"></a>3、人脸识别任务不支持配置mode，默认为'fast'模式</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925521_row194816162113"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925521_p199519166215"><a name="zh-cn_topic_0000001868925521_p199519166215"></a><a name="zh-cn_topic_0000001868925521_p199519166215"></a>teacher_load_from</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p49247619531"><a name="zh-cn_topic_0000001868925521_p49247619531"></a><a name="zh-cn_topic_0000001868925521_p49247619531"></a>1.可使用绝对路径或相对路径（相对于tinyml_cmd执行所在目录的路径），如'./best.checkpoint'</p>
<p id="zh-cn_topic_0000001868925521_p9234641344"><a name="zh-cn_topic_0000001868925521_p9234641344"></a><a name="zh-cn_topic_0000001868925521_p9234641344"></a>2.传入checkpoint路径时不支持中文以及特殊字符</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1903mcpsimp"><a name="zh-cn_topic_0000001868925521_p1903mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1903mcpsimp"></a>pc端模型路径，仅在使用few_data_finetune时配置:</p>
<p id="zh-cn_topic_0000001868925521_p49561672117"><a name="zh-cn_topic_0000001868925521_p49561672117"></a><a name="zh-cn_topic_0000001868925521_p49561672117"></a>建议配置checkpoint为使用tinyml工具在源域数据集上训练的参数量更大，效果更优的模型【例如使用finetune训练默认的model zoo生成的模型】</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925521_row164115411211"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925521_p174111943214"><a name="zh-cn_topic_0000001868925521_p174111943214"></a><a name="zh-cn_topic_0000001868925521_p174111943214"></a>full_source_data</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1165mcpsimp"><a name="zh-cn_topic_0000001868925521_p1165mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1165mcpsimp"></a>True 或 False</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1167mcpsimp"><a name="zh-cn_topic_0000001868925521_p1167mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1167mcpsimp"></a>是否使用全量源域数据进行few_data_finetune</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p058245011365"><a name="zh-cn_topic_0000001868925521_p058245011365"></a><a name="zh-cn_topic_0000001868925521_p058245011365"></a>True：使用全量源域数据finetune，此时为有源域few_data_finetune，请参考source_depend_finetune.py配置参数</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1168mcpsimp"><a name="zh-cn_topic_0000001868925521_p1168mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1168mcpsimp"></a>False：使用少量或不使用源域数据finetune，此时为无源域few_data_finetune，请参考source_free_finetune.py配置参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925521_row1429mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1435mcpsimp"><a name="zh-cn_topic_0000001868925521_p1435mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1435mcpsimp"></a>epochs</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1437mcpsimp"><a name="zh-cn_topic_0000001868925521_p1437mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1437mcpsimp"></a>正整数，推荐[30, 300]</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1440mcpsimp"><a name="zh-cn_topic_0000001868925521_p1440mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1440mcpsimp"></a>训练全部数据集的轮数。epochs越大，耗时越长，模型效果越好。一般情况下，模型训练到一定轮数后，模型效果指标趋于平稳，不再有大的效果提升，因此epochs也不必过大。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925521_row1441mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1443mcpsimp"><a name="zh-cn_topic_0000001868925521_p1443mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1443mcpsimp"></a>eval_interval</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1445mcpsimp"><a name="zh-cn_topic_0000001868925521_p1445mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1445mcpsimp"></a>正整数，如10</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1447mcpsimp"><a name="zh-cn_topic_0000001868925521_p1447mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1447mcpsimp"></a>模型效果评估频率，且保存下每次评估的模型文件(checkpoint)。如epochs=50，eval_interval=10，则评估第10,20,30,40,50次epoch训练结束后的模型效果。eval_interval越小，越容易找到效果最好的checkpoint，同时训练时长会有所增长。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925521_p1448mcpsimp"><a name="zh-cn_topic_0000001868925521_p1448mcpsimp"></a><a name="zh-cn_topic_0000001868925521_p1448mcpsimp"></a>注意：整个训练过程，一定会评估最后一个epoch的模型。因此如果eval_interval设定的值超过epochs，则全程只会评估一次模型</p>
</td>
</tr>
</tbody>
</table>

### deploy参数<a name="ZH-CN_TOPIC_0000002055976880"></a>

**表 1**  deploy参数

<a name="zh-cn_topic_0000001868925509_table1905mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925509_row1913mcpsimp"><th class="cellrowborder" valign="top" width="12%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1915mcpsimp"><a name="zh-cn_topic_0000001868925509_p1915mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1915mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="23.97%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1917mcpsimp"><a name="zh-cn_topic_0000001868925509_p1917mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1917mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="33.03%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1919mcpsimp"><a name="zh-cn_topic_0000001868925509_p1919mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1919mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1921mcpsimp"><a name="zh-cn_topic_0000001868925509_p1921mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1921mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925509_row1922mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="12%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1924mcpsimp"><a name="zh-cn_topic_0000001868925509_p1924mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1924mcpsimp"></a>deploy</p>
</td>
<td class="cellrowborder" valign="top" width="23.97%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1926mcpsimp"><a name="zh-cn_topic_0000001868925509_p1926mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1926mcpsimp"></a>data_list</p>
</td>
<td class="cellrowborder" valign="top" width="33.03%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p15378163016569"><a name="zh-cn_topic_0000001868925509_p15378163016569"></a><a name="zh-cn_topic_0000001868925509_p15378163016569"></a>转换模型时生成量化参数所用的校准图片路径列表文件，文件后缀必须为.txt，不支持特殊字符。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1928mcpsimp"><a name="zh-cn_topic_0000001868925509_p1928mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1928mcpsimp"></a>注意：建议列表内的校准图片路径写成绝对路径。如果写成相对路径，请以tinyml_cmd命令执行所在目录为相对路径，否则模型转换会找不到校准图片。</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1930mcpsimp"><a name="zh-cn_topic_0000001868925509_p1930mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1930mcpsimp"></a>建议从测试集里选择典型场景图片（如覆盖不同光照，场景等），一般选32张及以上即可获得较好的量化效果</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925509_row1931mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1933mcpsimp"><a name="zh-cn_topic_0000001868925509_p1933mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1933mcpsimp"></a>data_input_format</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1935mcpsimp"><a name="zh-cn_topic_0000001868925509_p1935mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1935mcpsimp"></a>'YUV420SP'或'YVU420SP'</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925509_p1937mcpsimp"><a name="zh-cn_topic_0000001868925509_p1937mcpsimp"></a><a name="zh-cn_topic_0000001868925509_p1937mcpsimp"></a>板端模型输入数据格式，用户根据自身的业务自行选择</p>
</td>
</tr>
</tbody>
</table>

### search参数<a name="ZH-CN_TOPIC_0000002055818580"></a>

**表 1**  search参数

<a name="zh-cn_topic_0000001822086052_table1635mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086052_row1643mcpsimp"><th class="cellrowborder" valign="top" width="12%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1645mcpsimp"><a name="zh-cn_topic_0000001822086052_p1645mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1645mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="24%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1647mcpsimp"><a name="zh-cn_topic_0000001822086052_p1647mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1647mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="33%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1649mcpsimp"><a name="zh-cn_topic_0000001822086052_p1649mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1649mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1651mcpsimp"><a name="zh-cn_topic_0000001822086052_p1651mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1651mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086052_row1652mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="12%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1654mcpsimp"><a name="zh-cn_topic_0000001822086052_p1654mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1654mcpsimp"></a>search</p>
</td>
<td class="cellrowborder" valign="top" width="24%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1656mcpsimp"><a name="zh-cn_topic_0000001822086052_p1656mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1656mcpsimp"></a>target</p>
</td>
<td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1658mcpsimp"><a name="zh-cn_topic_0000001822086052_p1658mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1658mcpsimp"></a>详见<a href="#zh-cn_topic_0000001822245904_p54881502327">target</a></p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1661mcpsimp"><a name="zh-cn_topic_0000001822086052_p1661mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1661mcpsimp"></a>搜索目标参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086052_row1662mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1664mcpsimp"><a name="zh-cn_topic_0000001822086052_p1664mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1664mcpsimp"></a>strategy</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1666mcpsimp"><a name="zh-cn_topic_0000001822086052_p1666mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1666mcpsimp"></a>详见<a href="#zh-cn_topic_0000001868885681_p969mcpsimp">strategy</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086052_p1669mcpsimp"><a name="zh-cn_topic_0000001822086052_p1669mcpsimp"></a><a name="zh-cn_topic_0000001822086052_p1669mcpsimp"></a>搜索策略参数</p>
</td>
</tr>
</tbody>
</table>

### target参数<a name="ZH-CN_TOPIC_0000002091975829"></a>

**表 1**  target参数

<a name="zh-cn_topic_0000001822245904_table1599mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822245904_row1607mcpsimp"><th class="cellrowborder" valign="top" width="12%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822245904_p1609mcpsimp"><a name="zh-cn_topic_0000001822245904_p1609mcpsimp"></a><a name="zh-cn_topic_0000001822245904_p1609mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="24%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822245904_p1611mcpsimp"><a name="zh-cn_topic_0000001822245904_p1611mcpsimp"></a><a name="zh-cn_topic_0000001822245904_p1611mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="33%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822245904_p1613mcpsimp"><a name="zh-cn_topic_0000001822245904_p1613mcpsimp"></a><a name="zh-cn_topic_0000001822245904_p1613mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001822245904_p1615mcpsimp"><a name="zh-cn_topic_0000001822245904_p1615mcpsimp"></a><a name="zh-cn_topic_0000001822245904_p1615mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822245904_row1626mcpsimp"><td class="cellrowborder" valign="top" width="12%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822245904_p54881502327"><a name="zh-cn_topic_0000001822245904_p54881502327"></a><a name="zh-cn_topic_0000001822245904_p54881502327"></a>target</p>
</td>
<td class="cellrowborder" valign="top" width="24%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245904_p1628mcpsimp"><a name="zh-cn_topic_0000001822245904_p1628mcpsimp"></a><a name="zh-cn_topic_0000001822245904_p1628mcpsimp"></a>performances</p>
</td>
<td class="cellrowborder" valign="top" width="33%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245904_p1630mcpsimp"><a name="zh-cn_topic_0000001822245904_p1630mcpsimp"></a><a name="zh-cn_topic_0000001822245904_p1630mcpsimp"></a>详见<a href="#zh-cn_topic_0000001822086060_p1719mcpsimp">performances</a>，可配置一个或多个成员</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822245904_p1633mcpsimp"><a name="zh-cn_topic_0000001822245904_p1633mcpsimp"></a><a name="zh-cn_topic_0000001822245904_p1633mcpsimp"></a>模型板端性能指标</p>
</td>
</tr>
</tbody>
</table>

### performances参数<a name="ZH-CN_TOPIC_0000002091857249"></a>

**表 1**  performances参数

<a name="zh-cn_topic_0000001822086060_table1700mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086060_row1708mcpsimp"><th class="cellrowborder" valign="top" width="37.37373737373737%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1710mcpsimp"><a name="zh-cn_topic_0000001822086060_p1710mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1710mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="15.151515151515152%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1712mcpsimp"><a name="zh-cn_topic_0000001822086060_p1712mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1712mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="15.91159115911591%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1714mcpsimp"><a name="zh-cn_topic_0000001822086060_p1714mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1714mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="31.563156315631563%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1716mcpsimp"><a name="zh-cn_topic_0000001822086060_p1716mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1716mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086060_row1717mcpsimp"><td class="cellrowborder" rowspan="5" valign="top" width="37.37373737373737%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1719mcpsimp"><a name="zh-cn_topic_0000001822086060_p1719mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1719mcpsimp"></a>performances</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1720mcpsimp"><a name="zh-cn_topic_0000001822086060_p1720mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1720mcpsimp"></a>如您对size,memory,bandwidth,power没有明确的要求，建议选择配置latency。power数值存在波动性，如无必要，不建议配置。</p>
</td>
<td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1722mcpsimp"><a name="zh-cn_topic_0000001822086060_p1722mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1722mcpsimp"></a>latency</p>
</td>
<td class="cellrowborder" valign="top" width="15.91159115911591%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1724mcpsimp"><a name="zh-cn_topic_0000001822086060_p1724mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1724mcpsimp"></a>latency &gt; 0</p>
</td>
<td class="cellrowborder" valign="top" width="31.563156315631563%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p2246782001"><a name="zh-cn_topic_0000001822086060_p2246782001"></a><a name="zh-cn_topic_0000001822086060_p2246782001"></a>模型板端推理耗时，单位是μs。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1726mcpsimp"><a name="zh-cn_topic_0000001822086060_p1726mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1726mcpsimp"></a>注意：如不需要则删除该配置。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086060_row1727mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1729mcpsimp"><a name="zh-cn_topic_0000001822086060_p1729mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1729mcpsimp"></a>size</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1731mcpsimp"><a name="zh-cn_topic_0000001822086060_p1731mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1731mcpsimp"></a>size &gt; 0</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p471662005"><a name="zh-cn_topic_0000001822086060_p471662005"></a><a name="zh-cn_topic_0000001822086060_p471662005"></a>模型板端推理模型大小，单位是bytes。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1733mcpsimp"><a name="zh-cn_topic_0000001822086060_p1733mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1733mcpsimp"></a>注意：如不需要则删除该配置。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086060_row1734mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1736mcpsimp"><a name="zh-cn_topic_0000001822086060_p1736mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1736mcpsimp"></a>memory</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1738mcpsimp"><a name="zh-cn_topic_0000001822086060_p1738mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1738mcpsimp"></a>memory &gt; 0</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p113721059016"><a name="zh-cn_topic_0000001822086060_p113721059016"></a><a name="zh-cn_topic_0000001822086060_p113721059016"></a>模型板端推理所需内存，单位是bytes。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1740mcpsimp"><a name="zh-cn_topic_0000001822086060_p1740mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1740mcpsimp"></a>注意：如不需要则删除该配置。在剪枝任务中，当使用芯片、ATC工具的profiling无法提供各层网络的memory信息时，应删除该配置，否则可能出现无效剪枝迭代。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086060_row1741mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1743mcpsimp"><a name="zh-cn_topic_0000001822086060_p1743mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1743mcpsimp"></a>bandwidth</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1745mcpsimp"><a name="zh-cn_topic_0000001822086060_p1745mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1745mcpsimp"></a>bandwidth &gt; 0</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p16694710605"><a name="zh-cn_topic_0000001822086060_p16694710605"></a><a name="zh-cn_topic_0000001822086060_p16694710605"></a>帧率为1fps时，模型在板端推理的带宽，单位是bps。 根据实际业务要求，此处bandwidth应设置为：业务带宽/业务帧率。如业务带宽要求低于30*1024fps，帧率要求为30fps，则此处bandwidth=30*1024/30 bps。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1747mcpsimp"><a name="zh-cn_topic_0000001822086060_p1747mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1747mcpsimp"></a>注意：如不需要则删除该配置。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086060_row1748mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1750mcpsimp"><a name="zh-cn_topic_0000001822086060_p1750mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1750mcpsimp"></a>power</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1752mcpsimp"><a name="zh-cn_topic_0000001822086060_p1752mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1752mcpsimp"></a>power &gt; 0</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p185417123014"><a name="zh-cn_topic_0000001822086060_p185417123014"></a><a name="zh-cn_topic_0000001822086060_p185417123014"></a>帧率为30fps时，模型板端推理功耗，单位是mw。</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086060_p1754mcpsimp"><a name="zh-cn_topic_0000001822086060_p1754mcpsimp"></a><a name="zh-cn_topic_0000001822086060_p1754mcpsimp"></a>注意：如不需要则删除该配置。</p>
</td>
</tr>
</tbody>
</table>

### strategy参数<a name="ZH-CN_TOPIC_0000002055976884"></a>

**表 1**  strategy参数

<a name="zh-cn_topic_0000001868885681_table950mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868885681_row958mcpsimp"><th class="cellrowborder" valign="top" width="16.831683168316832%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p960mcpsimp"><a name="zh-cn_topic_0000001868885681_p960mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p960mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="17.82178217821782%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p962mcpsimp"><a name="zh-cn_topic_0000001868885681_p962mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p962mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="33.663366336633665%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p964mcpsimp"><a name="zh-cn_topic_0000001868885681_p964mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p964mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="31.683168316831683%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p966mcpsimp"><a name="zh-cn_topic_0000001868885681_p966mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p966mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868885681_row967mcpsimp"><td class="cellrowborder" rowspan="2" valign="top" width="16.831683168316832%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p969mcpsimp"><a name="zh-cn_topic_0000001868885681_p969mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p969mcpsimp"></a>strategy</p>
</td>
<td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p971mcpsimp"><a name="zh-cn_topic_0000001868885681_p971mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p971mcpsimp"></a>iteration</p>
</td>
<td class="cellrowborder" valign="top" width="33.663366336633665%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p973mcpsimp"><a name="zh-cn_topic_0000001868885681_p973mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p973mcpsimp"></a>正整数，如100</p>
</td>
<td class="cellrowborder" valign="top" width="31.683168316831683%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p975mcpsimp"><a name="zh-cn_topic_0000001868885681_p975mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p975mcpsimp"></a>搜索轮数，一轮搜索一个子网。此值越大越容易搜索到更优的模型，但会带来时间消耗，主要来源于模型效果评估的时间</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868885681_row976mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p978mcpsimp"><a name="zh-cn_topic_0000001868885681_p978mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p978mcpsimp"></a>priority</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p980mcpsimp"><a name="zh-cn_topic_0000001868885681_p980mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p980mcpsimp"></a>列表，详见<a href="#zh-cn_topic_0000001868885713_p774316533313">priority</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885681_p983mcpsimp"><a name="zh-cn_topic_0000001868885681_p983mcpsimp"></a><a name="zh-cn_topic_0000001868885681_p983mcpsimp"></a>模型择优优先级列表，排在前面的优先级高。</p>
</td>
</tr>
</tbody>
</table>

### priority参数<a name="ZH-CN_TOPIC_0000002055818584"></a>

**表 1**  priority参数

<a name="zh-cn_topic_0000001868885713_table464mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868885713_row472mcpsimp"><th class="cellrowborder" valign="top" width="17%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868885713_p474mcpsimp"><a name="zh-cn_topic_0000001868885713_p474mcpsimp"></a><a name="zh-cn_topic_0000001868885713_p474mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="18%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868885713_p476mcpsimp"><a name="zh-cn_topic_0000001868885713_p476mcpsimp"></a><a name="zh-cn_topic_0000001868885713_p476mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="34%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868885713_p478mcpsimp"><a name="zh-cn_topic_0000001868885713_p478mcpsimp"></a><a name="zh-cn_topic_0000001868885713_p478mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="31%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868885713_p480mcpsimp"><a name="zh-cn_topic_0000001868885713_p480mcpsimp"></a><a name="zh-cn_topic_0000001868885713_p480mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868885713_row491mcpsimp"><td class="cellrowborder" valign="top" width="17%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868885713_p774316533313"><a name="zh-cn_topic_0000001868885713_p774316533313"></a><a name="zh-cn_topic_0000001868885713_p774316533313"></a>priority</p>
</td>
<td class="cellrowborder" valign="top" width="18%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885713_p493mcpsimp"><a name="zh-cn_topic_0000001868885713_p493mcpsimp"></a><a name="zh-cn_topic_0000001868885713_p493mcpsimp"></a>performances</p>
</td>
<td class="cellrowborder" valign="top" width="34%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885713_p495mcpsimp"><a name="zh-cn_topic_0000001868885713_p495mcpsimp"></a><a name="zh-cn_topic_0000001868885713_p495mcpsimp"></a>'latency' 或 'memory' 或</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868885713_p496mcpsimp"><a name="zh-cn_topic_0000001868885713_p496mcpsimp"></a><a name="zh-cn_topic_0000001868885713_p496mcpsimp"></a>'bandwidth' 或 'power' 或</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868885713_p497mcpsimp"><a name="zh-cn_topic_0000001868885713_p497mcpsimp"></a><a name="zh-cn_topic_0000001868885713_p497mcpsimp"></a>'size'。可指定一个或多个指标</p>
</td>
<td class="cellrowborder" valign="top" width="31%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868885713_p499mcpsimp"><a name="zh-cn_topic_0000001868885713_p499mcpsimp"></a><a name="zh-cn_topic_0000001868885713_p499mcpsimp"></a>模型性能选择优化列表</p>
<p id="zh-cn_topic_0000001868885713_p1065519144710"><a name="zh-cn_topic_0000001868885713_p1065519144710"></a><a name="zh-cn_topic_0000001868885713_p1065519144710"></a>注意：配置文件中performances是基于5.6T算力高性能芯片的示例，若使用低性能芯片需对应修改。</p>
</td>
</tr>
</tbody>
</table>

### prune参数<a name="ZH-CN_TOPIC_0000002091975833"></a>

**表 1**  prune参数

<a name="zh-cn_topic_0000001822086056_table1671mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086056_row1679mcpsimp"><th class="cellrowborder" valign="top" width="11%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822086056_p1681mcpsimp"><a name="zh-cn_topic_0000001822086056_p1681mcpsimp"></a><a name="zh-cn_topic_0000001822086056_p1681mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822086056_p1683mcpsimp"><a name="zh-cn_topic_0000001822086056_p1683mcpsimp"></a><a name="zh-cn_topic_0000001822086056_p1683mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="39%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822086056_p1685mcpsimp"><a name="zh-cn_topic_0000001822086056_p1685mcpsimp"></a><a name="zh-cn_topic_0000001822086056_p1685mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001822086056_p1687mcpsimp"><a name="zh-cn_topic_0000001822086056_p1687mcpsimp"></a><a name="zh-cn_topic_0000001822086056_p1687mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086056_row1688mcpsimp"><td class="cellrowborder" valign="top" width="11%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086056_p1690mcpsimp"><a name="zh-cn_topic_0000001822086056_p1690mcpsimp"></a><a name="zh-cn_topic_0000001822086056_p1690mcpsimp"></a>prune</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086056_p1692mcpsimp"><a name="zh-cn_topic_0000001822086056_p1692mcpsimp"></a><a name="zh-cn_topic_0000001822086056_p1692mcpsimp"></a>performances</p>
</td>
<td class="cellrowborder" valign="top" width="39%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086056_p1694mcpsimp"><a name="zh-cn_topic_0000001822086056_p1694mcpsimp"></a><a name="zh-cn_topic_0000001822086056_p1694mcpsimp"></a>详见<a href="#zh-cn_topic_0000001822086060_p1719mcpsimp">performances</a>。可配置一个或多个成员</p>
</td>
<td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086056_p1697mcpsimp"><a name="zh-cn_topic_0000001822086056_p1697mcpsimp"></a><a name="zh-cn_topic_0000001822086056_p1697mcpsimp"></a>板端性能指标，如果性能指标设置过于苛刻，存在剪枝失败的可能，此时建议使用Search重新搜索模型</p>
<p id="zh-cn_topic_0000001822086056_p181871835165317"><a name="zh-cn_topic_0000001822086056_p181871835165317"></a><a name="zh-cn_topic_0000001822086056_p181871835165317"></a>注意：配置文件中performances是基于5.6T算力高性能芯片的示例，若使用低性能芯片需对应修改。</p>
</td>
</tr>
</tbody>
</table>

### quant参数<a name="ZH-CN_TOPIC_0000002091857253"></a>

**表 1**  quant参数

<a name="zh-cn_topic_0000001876057588_table11881149181211"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001876057588_row118829920121"><th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.1"><p id="zh-cn_topic_0000001876057588_p148821395125"><a name="zh-cn_topic_0000001876057588_p148821395125"></a><a name="zh-cn_topic_0000001876057588_p148821395125"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.2"><p id="zh-cn_topic_0000001876057588_p118823910122"><a name="zh-cn_topic_0000001876057588_p118823910122"></a><a name="zh-cn_topic_0000001876057588_p118823910122"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.3"><p id="zh-cn_topic_0000001876057588_p1288212921215"><a name="zh-cn_topic_0000001876057588_p1288212921215"></a><a name="zh-cn_topic_0000001876057588_p1288212921215"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.4"><p id="zh-cn_topic_0000001876057588_p888279141218"><a name="zh-cn_topic_0000001876057588_p888279141218"></a><a name="zh-cn_topic_0000001876057588_p888279141218"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001876057588_row1488214915123"><td class="cellrowborder" rowspan="2" valign="top" width="25%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001876057588_p1188269121219"><a name="zh-cn_topic_0000001876057588_p1188269121219"></a><a name="zh-cn_topic_0000001876057588_p1188269121219"></a>quant</p>
<p id="zh-cn_topic_0000001876057588_p630763952519"><a name="zh-cn_topic_0000001876057588_p630763952519"></a><a name="zh-cn_topic_0000001876057588_p630763952519"></a></p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001876057588_p794273122515"><a name="zh-cn_topic_0000001876057588_p794273122515"></a><a name="zh-cn_topic_0000001876057588_p794273122515"></a>activation_quant_params</p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001876057588_p1588216991212"><a name="zh-cn_topic_0000001876057588_p1588216991212"></a><a name="zh-cn_topic_0000001876057588_p1588216991212"></a>详见<a href="#ZH-CN_TOPIC_0000002055976888">activation_quant_params</a></p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001876057588_p688215971218"><a name="zh-cn_topic_0000001876057588_p688215971218"></a><a name="zh-cn_topic_0000001876057588_p688215971218"></a></p>
<p id="zh-cn_topic_0000001876057588_p8411129182717"><a name="zh-cn_topic_0000001876057588_p8411129182717"></a><a name="zh-cn_topic_0000001876057588_p8411129182717"></a>数据量化的参数。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001876057588_row17307539152510"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001876057588_p13307143952514"><a name="zh-cn_topic_0000001876057588_p13307143952514"></a><a name="zh-cn_topic_0000001876057588_p13307143952514"></a>weight_quant_params</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001876057588_p1030753919254"><a name="zh-cn_topic_0000001876057588_p1030753919254"></a><a name="zh-cn_topic_0000001876057588_p1030753919254"></a>详见<a href="#ZH-CN_TOPIC_0000002055818588">weight_quant_params</a></p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001876057588_p630703919256"><a name="zh-cn_topic_0000001876057588_p630703919256"></a><a name="zh-cn_topic_0000001876057588_p630703919256"></a></p>
<p id="zh-cn_topic_0000001876057588_p960253372711"><a name="zh-cn_topic_0000001876057588_p960253372711"></a><a name="zh-cn_topic_0000001876057588_p960253372711"></a>权重量化的参数。</p>
</td>
</tr>
</tbody>
</table>

### activation\_quant\_params参数<a name="ZH-CN_TOPIC_0000002055976888"></a>

**表 1**  activation\_quant\_params参数

<a name="zh-cn_topic_0000001928708520_table117684143222"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001928708520_row1768161482214"><th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.1"><p id="zh-cn_topic_0000001928708520_p97681714152210"><a name="zh-cn_topic_0000001928708520_p97681714152210"></a><a name="zh-cn_topic_0000001928708520_p97681714152210"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.2"><p id="zh-cn_topic_0000001928708520_p1276819140229"><a name="zh-cn_topic_0000001928708520_p1276819140229"></a><a name="zh-cn_topic_0000001928708520_p1276819140229"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.3"><p id="zh-cn_topic_0000001928708520_p976818148225"><a name="zh-cn_topic_0000001928708520_p976818148225"></a><a name="zh-cn_topic_0000001928708520_p976818148225"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.4"><p id="zh-cn_topic_0000001928708520_p276821418229"><a name="zh-cn_topic_0000001928708520_p276821418229"></a><a name="zh-cn_topic_0000001928708520_p276821418229"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001928708520_row776801462219"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001928708520_p11768121412219"><a name="zh-cn_topic_0000001928708520_p11768121412219"></a><a name="zh-cn_topic_0000001928708520_p11768121412219"></a>activation_quant_params</p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001928708520_p2076818147226"><a name="zh-cn_topic_0000001928708520_p2076818147226"></a><a name="zh-cn_topic_0000001928708520_p2076818147226"></a>quantizer_args</p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001928708520_p2768131452213"><a name="zh-cn_topic_0000001928708520_p2768131452213"></a><a name="zh-cn_topic_0000001928708520_p2768131452213"></a>详见<a href="#ZH-CN_TOPIC_0000002091975837">quantizer_args</a></p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001928708520_p1934316262516"><a name="zh-cn_topic_0000001928708520_p1934316262516"></a><a name="zh-cn_topic_0000001928708520_p1934316262516"></a>数据量化中的quantizer的量化参数。</p>
</td>
</tr>
</tbody>
</table>

### weight\_quant\_params参数<a name="ZH-CN_TOPIC_0000002055818588"></a>

**表 1**  weight\_quant\_params参数

<a name="zh-cn_topic_0000001956067161_table250511119216"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001956067161_row8505611182119"><th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.1"><p id="zh-cn_topic_0000001956067161_p750541112119"><a name="zh-cn_topic_0000001956067161_p750541112119"></a><a name="zh-cn_topic_0000001956067161_p750541112119"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.2"><p id="zh-cn_topic_0000001956067161_p7505151112116"><a name="zh-cn_topic_0000001956067161_p7505151112116"></a><a name="zh-cn_topic_0000001956067161_p7505151112116"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.3"><p id="zh-cn_topic_0000001956067161_p3505201118213"><a name="zh-cn_topic_0000001956067161_p3505201118213"></a><a name="zh-cn_topic_0000001956067161_p3505201118213"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.4"><p id="zh-cn_topic_0000001956067161_p125052119210"><a name="zh-cn_topic_0000001956067161_p125052119210"></a><a name="zh-cn_topic_0000001956067161_p125052119210"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001956067161_row185057116211"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001956067161_p9505171132112"><a name="zh-cn_topic_0000001956067161_p9505171132112"></a><a name="zh-cn_topic_0000001956067161_p9505171132112"></a>weight_quant_params</p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001956067161_p17505511192118"><a name="zh-cn_topic_0000001956067161_p17505511192118"></a><a name="zh-cn_topic_0000001956067161_p17505511192118"></a>quantizer_args</p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001956067161_p8505101112216"><a name="zh-cn_topic_0000001956067161_p8505101112216"></a><a name="zh-cn_topic_0000001956067161_p8505101112216"></a>详见<a href="#ZH-CN_TOPIC_0000002091975837">quantizer_args</a></p>
</td>
<td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001956067161_p1934316262516"><a name="zh-cn_topic_0000001956067161_p1934316262516"></a><a name="zh-cn_topic_0000001956067161_p1934316262516"></a>权重量化中的quantizer的量化参数。</p>
</td>
</tr>
</tbody>
</table>

### quantizer\_args参数<a name="ZH-CN_TOPIC_0000002091975837"></a>

**表 1**  quantizer\_args参数

<a name="zh-cn_topic_0000001928867876_table8175114532615"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001928867876_row15176145192620"><th class="cellrowborder" valign="top" width="25%" id="mcps1.2.5.1.1"><p id="zh-cn_topic_0000001928867876_p6176164516267"><a name="zh-cn_topic_0000001928867876_p6176164516267"></a><a name="zh-cn_topic_0000001928867876_p6176164516267"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="16.81%" id="mcps1.2.5.1.2"><p id="zh-cn_topic_0000001928867876_p131761945142612"><a name="zh-cn_topic_0000001928867876_p131761945142612"></a><a name="zh-cn_topic_0000001928867876_p131761945142612"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="38.97%" id="mcps1.2.5.1.3"><p id="zh-cn_topic_0000001928867876_p121761045202619"><a name="zh-cn_topic_0000001928867876_p121761045202619"></a><a name="zh-cn_topic_0000001928867876_p121761045202619"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="19.220000000000002%" id="mcps1.2.5.1.4"><p id="zh-cn_topic_0000001928867876_p10176154542610"><a name="zh-cn_topic_0000001928867876_p10176154542610"></a><a name="zh-cn_topic_0000001928867876_p10176154542610"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001928867876_row20176145132614"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001928867876_p1717644511267"><a name="zh-cn_topic_0000001928867876_p1717644511267"></a><a name="zh-cn_topic_0000001928867876_p1717644511267"></a>quantizer_args</p>
</td>
<td class="cellrowborder" valign="top" width="16.81%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001928867876_p131769454267"><a name="zh-cn_topic_0000001928867876_p131769454267"></a><a name="zh-cn_topic_0000001928867876_p131769454267"></a>num_bits</p>
</td>
<td class="cellrowborder" valign="top" width="38.97%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001928867876_p11941013241"><a name="zh-cn_topic_0000001928867876_p11941013241"></a><a name="zh-cn_topic_0000001928867876_p11941013241"></a>activation_quant_params['quantizer_args']['num_bits']取值范围参考《AMCT使用指南（PyTorch）》中“ULQ数据量化算法”。</p>
<p id="zh-cn_topic_0000001928867876_p121212238229"><a name="zh-cn_topic_0000001928867876_p121212238229"></a><a name="zh-cn_topic_0000001928867876_p121212238229"></a>weight_quant_params['quantizer_args']['num_bits']取值范围参数参考《AMCT使用指南（PyTorch）》中“ARQ权重量化算法”。</p>
</td>
<td class="cellrowborder" valign="top" width="19.220000000000002%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001928867876_p19426141318231"><a name="zh-cn_topic_0000001928867876_p19426141318231"></a><a name="zh-cn_topic_0000001928867876_p19426141318231"></a>量化位宽 。</p>
</td>
</tr>
</tbody>
</table>

# 生成文件说明<a name="ZH-CN_TOPIC_0000002091857257"></a>

-   **[search,prune,finetune生成的文件结构](#ZH-CN_TOPIC_0000002055976892)**  

-   **[eval生成文件结构](#ZH-CN_TOPIC_0000002055818596)**  

## search,prune,finetune生成的文件结构<a name="ZH-CN_TOPIC_0000002055976892"></a>

-   **[search,prune,finetune生成的目录结构](#ZH-CN_TOPIC_0000002055818592)**  

-   **[best\_model\_description.json文件说明](#ZH-CN_TOPIC_0000002091975845)**  

-   **[metrics参数](#ZH-CN_TOPIC_0000002091857265)**  

### search,prune,finetune生成的目录结构<a name="ZH-CN_TOPIC_0000002055818592"></a>

如下展示了search（模型搜索），prune（模型裁剪），finetune（模型调优）的输出目录结构。 

```
work_dir/
 ├── deploy
 │      ├── best_model_description.json  #模型描述文件
 │      ├── board  #板端推理工程
 │      │      ├── build.sh  #板端工程编译构建脚本
 │      │      ├── code  #板端推理代码目录
 │      │      ├── data  #板端推理依赖的数据
 │      │      │      ├── best.om  #板端模型文件
 │      │      │      ├── model.cfg  #板端模型配置文件
 │      │      │      └── sample_input.yuv  #板端推理样例图片
 │      │      ├── tool  #可视化工具脚本
 │      │      │      ├── draw_image.py  #语义分割任务特有，板端推理结果可视化工具
 │      │      │      ├── draw_instance_segmentation_image.py  #实例分割任务特有，板端推理结果可视化工具
 │      │      │      ├── draw_box.py  #检测及旋转框检测任务特有，板端推理结果可视化工具
 │      │      │      └── draw_box_and_keypoint.py  #关键点检测任务特有，板端推理结果可视化工具
 │      │      └── readme_zh.txt  #板端推理工程使用指南
 │      └── pc  #pc推理工程
 │              ├── code  #pc推理代码
 │              ├── data  #pc推理依赖的数据
 │              │      ├── best.checkpoint  #pc端模型
 │              │      └── sample_input.jpg  #pc端推理样例图片
 │              └── readme_zh.txt  #pc推理工程使用指南
 └── dataset_analysis
         ├── trainsets  #训练集数据分析结果
         │      ├── dataset_0  #0号数据集分析结果
         │      │      ├── xxx_num_of_classes.png  #数据集类别分布饼状图，除语义分割任务外均有
         │      │      ├── xxx_num_of_classes.txt  #数据集类别分布信息列表，除语义分割任务外均有
         │      │      ├── vis_sample_xxx.jpg  #数据集可视化样例，仅检测任务、关键点检测任务、旋转框检测任务、语义分割任务与实例分割任务有可视化样例
         │      │      ├── image_missing_info.txt  #图片缺失信息，若无图片缺失则不生成该文件，除语义分割及属性识别任务外均有
         │      │      ├── anno_missing_info.txt  #标注缺失信息，若无标注缺失则不生成该文件，除语义分割任务外均有
         │      │      ├── invalid_info.txt  #数据集中的非法数据信息，若无非法数据则不生成该文件，除语义分割及属性识别任务外均有
         │      │      ├── keypoints_invalid_info.txt  #关键点检测任务特有，数据集中的非法关键点数据信息，若无非法关键点数据则不生成该文件
         │      │      ├── class_check_info.txt  #语义分割任务特有，数据集中的非法类别信息，若无非法类别则不生成该文件
         │      │      ├── image_format_info.txt  #语义分割及属性识别任务特有，数据集中的非法图片格式信息，若无非法图片格式则不生成该文件
         │      │      ├── anno_format_info.txt  #语义分割任务特有，数据集中的非法标注格式信息，若无非法标注格式则不生成该文件
         │      │      ├── image_size_invalid_info.txt  #语义分割任务特有，数据集中的非法图像分辨率信息，若无非法图像分辨率则不生成该文件
         │      │      ├── instance_segmentation_invalid_info.txt  #实例分割任务特有，数据集中的非法分割标注信息，若无非法分割标注则不生成该文件
         │      │      ├── anno_validation_info.txt  #属性识别任务特有，数据集中的非法标注信息，若无非法标注则不生成该文件
         │      │      └── multi_class_validation_info.txt  #属性识别任务特有，数据集中的非法互斥属性标注信息，若无非法互斥属性标注则不生成该文件
         │      ├── dataset_1  #1号训练集数据分析结果
         │      ├—— ··· #每个数据集有各自的保存目录
         │      └── data_summary  #所有训练数据集的统计信息，除语义分割任务外均有
         │              ├── xxx_num_of_classes.png  #数据集类别分布饼状图
         │              └── xxx_num_of_classes.txt  #数据集类别分布信息列表
         └── testsets  #测试集数据分析结果
                 ├── dataset_0  #0号数据集分析结果，目录结构同trainsets中的dataset_0分析结果
                 └── data_summary  #所有测试数据集的统计信息，除语义分割任务外均有
                         ├── xxx_num_of_classes.png  #数据集类别分布饼状图
                         └── xxx_num_of_classes.txt  #数据集类别分布信息列表
```

### best\_model\_description.json文件说明<a name="ZH-CN_TOPIC_0000002091975845"></a>

以检测任务qrcode\_detect示例输出的best\_model\_description.json文件来做说明，其他任务可参照该描述。

qrcode\_detect示例输出的模型描述文件如下所示： 

```
{
    "input_shape": [1, 3, 384, 640],  # 模型输入分辨率：NCHW
    "data_input_format": "YUV420SP", # 板端模型输入数据格式
    "feature_map_stride": [8, 16, 32], # 下采样信息，检测任务、关键点检测任务、旋转框检测任务、语义分割任务与实例分割任务特有
    "num_classes": [  # 每一个group中的类别数量，按顺序对应categories_group中的每一组，检测任务、属性识别任务及实例分割任务特有
        1
    ],
    "classes": [  # 检测、旋转框检测、属性识别、语义分割或实例分割类别列表
        "barcode"  # 二维码
    ],
    "iou": 0.45,  # 检测或旋转框检测建议IOU阈值
    "best_confidence_threshold": { # 各类别最佳置信度，除语义分割任务外均有
        "barcode": 0.85  # barcode最佳置信度为0.85
    },
    "eval_result": {  # 评估结果，关键点检测任务、语义分割任务与属性识别任务请见特殊说明
        "metrics": {   # 效果结果
          "mAP": 0.973,
          "mAR": 0.975,
          "F1": {  # 各类别F1值
            "barcode": [  # 二维码各置信度下的F1
               # [confidence, precision, recall, F1]
               [0.0, 0.3276, 1.0, 0.4935],
               [0.05, 1.0, 1.0, 1.0],
               ....
               [1.0, 0.0, 0.0, 0.0]
            ]
          }
        }
    },
    "performances": {  # 性能结果
        "size": 2740878,  # 模型大小，单位：字节。当prof["type"]="Local"时该值等于-1,表示无效。
        "memory": 2820800,  # 模型运行所需内存，单位：字节。当prof["type"]="Local"时该值等于-1,表示无效。
        "latency": 2706,    # 模型推理耗时，不包含前后处理部分，单位：微秒。当prof["type"]="Local"时该值等于-1,表示无效。
        "bandwidth": 117534392,  # 模型推理一帧所需带宽，单位：比特/秒。当prof["type"]="Local"时该值等于-1,表示无效。
        "power": 8            # 模型推理三十帧的功耗，单位：毫瓦。当prof["type"]="Local"时该值等于-1,表示无效。
         }
    }
}
```

注意，关键点检测任务的模型描述文件，还包含如下项（示例数字仅作参考）：

```
{
    "num_keypoints": 17,  # 关键点个数
    "pck_threshold": 0.05, # 非人体关键点检测任务特有
    "skeleton": [], # 关键点两两连线方式
    "is_oks": true, # 是否为OKS评估，人体关键点检测时为True，非人体关键点检测时为False
    "eval_result": {  # 评估结果
        "metrics": {   # 效果结果
          "mAP": 0.973, # 人体关键点检测任务特有
          "mAR": 0.975, # 人体关键点检测任务特有
          "PCK@0.05": 0.1522, # 非人体关键点检测任务特有
          "PCK@0.1": 0.3478, # 非人体关键点检测任务特有
          "PCK@0.2": 0.7609, # 非人体关键点检测任务特有
          "F1": {  # 非人体关键点检测任务参考此处说明，人体关键点检测任务参考上述说明
            "PCK@0.05": {
              "face": [
                # [confidence, PCK, precision, F1]
                [0.0, 0.1522, 0.0047, 0.0091],
                [0.05, 0.1522, 0.0047, 0.0091],
                ....
                [1.0, 0.0, 0.0, 0.0]
              ]
            },
            "PCK@0.1": {...},
            "PCK@0.2": {...},
          }
        }
    }
}
```

注意，旋转框检测任务的模型描述文件，还包含如下项（示例数字仅作参考）：

```
{
    "angle_max": 5, # 旋转角度区间数，如0°-180°被均分为5个区间，最终旋转角度为所在区间+角度偏移量
}
```

注意，语义分割任务的模型描述文件，还包含如下项（示例数字仅作参考）：

```
{
    "num_classes": 2,  # 语义分割类别数量
    "eval_result": {  # 评估结果
        "metrics": {   # 效果结果
          "mIoU": 0.9733,
          "accuracy": 0.9755,
        }
    },
}
```

注意，实例分割任务的模型描述文件，还包含如下项（示例数字仅作参考）：

```
{
    "num_masks": 32,  # 实例分割掩码数量
    "mask_down_ratio": 4,  # 实例分割掩码下采样倍率
}
```

注意，属性识别任务的模型描述文件，还包含如下项（示例数字仅作参考）：

```
{
    "is_group_binary": [  # 每一个group是否为二分类，按顺序对应categories_group中的每一组
        true
    ],  
    "eval_result": {  # 评估结果
        "metrics": {   # 效果结果
          "mA": 0.7059,
          ...
        }
    },
}
```

注意，人脸识别任务的模型描述文件，还包含如下项（示例数字仅作参考）：

```
{
    "num_classes": 6000, # 人脸识别训练集类别数量
    "best_confidence_threshold": 0.9501, # 人脸对比最佳置信度
    "eval_result": {  # 评估结果
        "metrics": {   # 效果结果
            "accuracy": 0.9545,
            "TAR": 0.4818,
            "FAR": 0.0273,
            "best_threshold": 0.9501  # 人脸对比最佳置信度
            ...
        },
    },
}
```

### metrics参数<a name="ZH-CN_TOPIC_0000002091857265"></a>

**表 1**  metrics参数

<a name="zh-cn_topic_0000001822086080_table1308mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086080_row1316mcpsimp"><th class="cellrowborder" valign="top" width="17%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1318mcpsimp"><a name="zh-cn_topic_0000001822086080_p1318mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1318mcpsimp"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="19%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1320mcpsimp"><a name="zh-cn_topic_0000001822086080_p1320mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1320mcpsimp"></a>成员</p>
</th>
<th class="cellrowborder" valign="top" width="18.93%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1322mcpsimp"><a name="zh-cn_topic_0000001822086080_p1322mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1322mcpsimp"></a>取值范围</p>
</th>
<th class="cellrowborder" valign="top" width="45.07%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1324mcpsimp"><a name="zh-cn_topic_0000001822086080_p1324mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1324mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086080_row1325mcpsimp"><td class="cellrowborder" rowspan="8" valign="top" width="17%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1327mcpsimp"><a name="zh-cn_topic_0000001822086080_p1327mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1327mcpsimp"></a>metrics</p>
<p id="zh-cn_topic_0000001822086080_p83117592174"><a name="zh-cn_topic_0000001822086080_p83117592174"></a><a name="zh-cn_topic_0000001822086080_p83117592174"></a></p>
<p id="zh-cn_topic_0000001822086080_p1055353841317"><a name="zh-cn_topic_0000001822086080_p1055353841317"></a><a name="zh-cn_topic_0000001822086080_p1055353841317"></a></p>
<p id="zh-cn_topic_0000001822086080_p208949276159"><a name="zh-cn_topic_0000001822086080_p208949276159"></a><a name="zh-cn_topic_0000001822086080_p208949276159"></a></p>
</td>
<td class="cellrowborder" valign="top" width="19%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1329mcpsimp"><a name="zh-cn_topic_0000001822086080_p1329mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1329mcpsimp"></a>mAP</p>
</td>
<td class="cellrowborder" valign="top" width="18.93%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1331mcpsimp"><a name="zh-cn_topic_0000001822086080_p1331mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1331mcpsimp"></a>0 &lt; mAP &lt; 1</p>
</td>
<td class="cellrowborder" valign="top" width="45.07%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1333mcpsimp"><a name="zh-cn_topic_0000001822086080_p1333mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1333mcpsimp"></a>检测任务、旋转框检测任务、人体关键点检测任务与实例分割任务特有。平均精度，值越大，误检越少。详见“<a href="#ZH-CN_TOPIC_0000002055976896">效果指标名词解释</a>”</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086080_row1335mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1337mcpsimp"><a name="zh-cn_topic_0000001822086080_p1337mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1337mcpsimp"></a>mAR</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1339mcpsimp"><a name="zh-cn_topic_0000001822086080_p1339mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1339mcpsimp"></a>0 &lt; mAR &lt; 1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1341mcpsimp"><a name="zh-cn_topic_0000001822086080_p1341mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1341mcpsimp"></a>检测任务、旋转框检测任务、人体关键点检测任务与实例分割任务特有。平均召回率，值越大，漏检越少。详见“<a href="#ZH-CN_TOPIC_0000002055976896">效果指标名词解释</a>”</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086080_row1343mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1345mcpsimp"><a name="zh-cn_topic_0000001822086080_p1345mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1345mcpsimp"></a>accuracy</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1347mcpsimp"><a name="zh-cn_topic_0000001822086080_p1347mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1347mcpsimp"></a>0 &lt; accuracy &lt; 1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086080_p1349mcpsimp"><a name="zh-cn_topic_0000001822086080_p1349mcpsimp"></a><a name="zh-cn_topic_0000001822086080_p1349mcpsimp"></a>分类任务与语义分割任务特有。准确率，值越大，分类越准确。详见“<a href="#ZH-CN_TOPIC_0000002055976896">效果指标名词解释</a>”</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086080_row154102514494"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822086080_p114102051134920"><a name="zh-cn_topic_0000001822086080_p114102051134920"></a><a name="zh-cn_topic_0000001822086080_p114102051134920"></a>PCK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822086080_p1541017512494"><a name="zh-cn_topic_0000001822086080_p1541017512494"></a><a name="zh-cn_topic_0000001822086080_p1541017512494"></a>0 &lt; PCK &lt; 1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822086080_p1041065134919"><a name="zh-cn_topic_0000001822086080_p1041065134919"></a><a name="zh-cn_topic_0000001822086080_p1041065134919"></a>关键点检测任务（除人体关键点检测任务以外）特有。正确估计出的关键点的百分比，值越大，正确率越高。详见“<a href="#ZH-CN_TOPIC_0000002055976896">效果指标名词解释</a>”</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086080_row34151801147"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822086080_p741510011416"><a name="zh-cn_topic_0000001822086080_p741510011416"></a><a name="zh-cn_topic_0000001822086080_p741510011416"></a>mIoU</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822086080_p174156091418"><a name="zh-cn_topic_0000001822086080_p174156091418"></a><a name="zh-cn_topic_0000001822086080_p174156091418"></a>0 &lt; mIoU &lt; 1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822086080_p20415100181411"><a name="zh-cn_topic_0000001822086080_p20415100181411"></a><a name="zh-cn_topic_0000001822086080_p20415100181411"></a>语义分割任务特有。平均交并比，值越大，语义分割越准确。详见“<a href="#ZH-CN_TOPIC_0000002055976896">效果指标名词解释</a>”</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086080_row131259191717"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822086080_p18328590172"><a name="zh-cn_topic_0000001822086080_p18328590172"></a><a name="zh-cn_topic_0000001822086080_p18328590172"></a>mA</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822086080_p1932155916177"><a name="zh-cn_topic_0000001822086080_p1932155916177"></a><a name="zh-cn_topic_0000001822086080_p1932155916177"></a>0 &lt; mA &lt; 1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822086080_p1932155911171"><a name="zh-cn_topic_0000001822086080_p1932155911171"></a><a name="zh-cn_topic_0000001822086080_p1932155911171"></a>属性识别任务特有。平均准确度，值越大精度越高。详见“<a href="#ZH-CN_TOPIC_0000002055976896">效果指标名词解释</a>”</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086080_row1355243810137"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822086080_p1355363817132"><a name="zh-cn_topic_0000001822086080_p1355363817132"></a><a name="zh-cn_topic_0000001822086080_p1355363817132"></a>TAR</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822086080_p1555317384138"><a name="zh-cn_topic_0000001822086080_p1555317384138"></a><a name="zh-cn_topic_0000001822086080_p1555317384138"></a>0 &lt; TAR &lt; 1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822086080_p9553738101318"><a name="zh-cn_topic_0000001822086080_p9553738101318"></a><a name="zh-cn_topic_0000001822086080_p9553738101318"></a>人脸识别任务特有。正确接受的比例，值越大越好。详见“<a href="#ZH-CN_TOPIC_0000002055976896">效果指标名词解释</a></p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086080_row9894122710153"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001822086080_p2089492791512"><a name="zh-cn_topic_0000001822086080_p2089492791512"></a><a name="zh-cn_topic_0000001822086080_p2089492791512"></a>FAR</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001822086080_p1189418277159"><a name="zh-cn_topic_0000001822086080_p1189418277159"></a><a name="zh-cn_topic_0000001822086080_p1189418277159"></a>0 &lt; FAR &lt; 1</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001822086080_p12894927191517"><a name="zh-cn_topic_0000001822086080_p12894927191517"></a><a name="zh-cn_topic_0000001822086080_p12894927191517"></a>人脸识别任务特有。错误接受的比例，值越小越好。详见“<a href="#ZH-CN_TOPIC_0000002055976896">效果指标名词解释</a></p>
</td>
</tr>
</tbody>
</table>

-   **[效果指标名词解释](#ZH-CN_TOPIC_0000002055976896)**  

#### 效果指标名词解释<a name="ZH-CN_TOPIC_0000002055976896"></a>

**表 1**  TP、FP、FN、TN名词解释

<a name="zh-cn_topic_0000001868925473_table839mcpsimp"></a>
<table><tbody><tr id="zh-cn_topic_0000001868925473_row847mcpsimp"><th class="firstcol" rowspan="2" valign="top" width="13.13131313131313%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p849mcpsimp"><a name="zh-cn_topic_0000001868925473_p849mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p849mcpsimp"></a>实际类别</p>
</th>
<td class="cellrowborder" valign="top" width="12.121212121212121%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p851mcpsimp"><a name="zh-cn_topic_0000001868925473_p851mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p851mcpsimp"></a>positive</p>
</td>
<td class="cellrowborder" valign="top" width="37.37373737373737%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p853mcpsimp"><a name="zh-cn_topic_0000001868925473_p853mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p853mcpsimp"></a>TP（正例被预测为正例的数量）</p>
</td>
<td class="cellrowborder" valign="top" width="37.37373737373737%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p855mcpsimp"><a name="zh-cn_topic_0000001868925473_p855mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p855mcpsimp"></a>FN（正例被预测为负例的数量）</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row856mcpsimp"><td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p858mcpsimp"><a name="zh-cn_topic_0000001868925473_p858mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p858mcpsimp"></a>negative</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p860mcpsimp"><a name="zh-cn_topic_0000001868925473_p860mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p860mcpsimp"></a>FP（负例被预测为正例的数量）</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p862mcpsimp"><a name="zh-cn_topic_0000001868925473_p862mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p862mcpsimp"></a>TN（负例被预测为负例的数量）</p>
</td>
</tr>
</tbody>
</table>

**表 2**  效果指标名词解释

<a name="zh-cn_topic_0000001868925473_table863mcpsimp"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001868925473_row871mcpsimp"><th class="cellrowborder" valign="top" width="10.52%" id="mcps1.2.5.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p873mcpsimp"><a name="zh-cn_topic_0000001868925473_p873mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p873mcpsimp"></a>指标</p>
</th>
<th class="cellrowborder" valign="top" width="15.58%" id="mcps1.2.5.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p875mcpsimp"><a name="zh-cn_topic_0000001868925473_p875mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p875mcpsimp"></a>全称</p>
</th>
<th class="cellrowborder" valign="top" width="12.479999999999999%" id="mcps1.2.5.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p877mcpsimp"><a name="zh-cn_topic_0000001868925473_p877mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p877mcpsimp"></a>任务</p>
</th>
<th class="cellrowborder" valign="top" width="61.419999999999995%" id="mcps1.2.5.1.4"><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p879mcpsimp"><a name="zh-cn_topic_0000001868925473_p879mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p879mcpsimp"></a>注释</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001868925473_row880mcpsimp"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p882mcpsimp"><a name="zh-cn_topic_0000001868925473_p882mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p882mcpsimp"></a>iou</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p884mcpsimp"><a name="zh-cn_topic_0000001868925473_p884mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p884mcpsimp"></a>intersection over union</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p886mcpsimp"><a name="zh-cn_topic_0000001868925473_p886mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p886mcpsimp"></a>检测、旋转框检测与关键点检测</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p888mcpsimp"><a name="zh-cn_topic_0000001868925473_p888mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p888mcpsimp"></a>“预测框”和“真实框”的交叠率。该值起到预测框筛选的作用，超过该值的预测框被保留，反之则丢弃。该值越高，则精度越高(误检少)，召回率越低（漏检多）。该实际应用中（如人脸人形检测）一般设为0.5</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row971719442163"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925473_p137179449166"><a name="zh-cn_topic_0000001868925473_p137179449166"></a><a name="zh-cn_topic_0000001868925473_p137179449166"></a>mIoU</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925473_p20717844151619"><a name="zh-cn_topic_0000001868925473_p20717844151619"></a><a name="zh-cn_topic_0000001868925473_p20717844151619"></a>mean intersection over union</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868925473_p197171144171614"><a name="zh-cn_topic_0000001868925473_p197171144171614"></a><a name="zh-cn_topic_0000001868925473_p197171144171614"></a>语义分割</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001868925473_p7717144181610"><a name="zh-cn_topic_0000001868925473_p7717144181610"></a><a name="zh-cn_topic_0000001868925473_p7717144181610"></a>各类别iou均值。mIoU越高表示模型总体（多类别）误检少，漏检多</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row889mcpsimp"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p891mcpsimp"><a name="zh-cn_topic_0000001868925473_p891mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p891mcpsimp"></a>precision</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p893mcpsimp"><a name="zh-cn_topic_0000001868925473_p893mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p893mcpsimp"></a>precision</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p895mcpsimp"><a name="zh-cn_topic_0000001868925473_p895mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p895mcpsimp"></a>检测、旋转框检测与关键点检测</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p897mcpsimp"><a name="zh-cn_topic_0000001868925473_p897mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p897mcpsimp"></a>精度，单个类别正例被预测为正例的数量在预测的总正例数的占比。精度高表示模型误检少</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p898mcpsimp"><a name="zh-cn_topic_0000001868925473_p898mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p898mcpsimp"></a>precision = TP/(TP+FP)</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row899mcpsimp"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p901mcpsimp"><a name="zh-cn_topic_0000001868925473_p901mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p901mcpsimp"></a>recall</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p903mcpsimp"><a name="zh-cn_topic_0000001868925473_p903mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p903mcpsimp"></a>recall</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p905mcpsimp"><a name="zh-cn_topic_0000001868925473_p905mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p905mcpsimp"></a>检测、旋转框检测与关键点检测</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p907mcpsimp"><a name="zh-cn_topic_0000001868925473_p907mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p907mcpsimp"></a>召回率，单个类别正例被预测为正例的数量在实际正确数量的占比。召回率高表示模型漏检少</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p908mcpsimp"><a name="zh-cn_topic_0000001868925473_p908mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p908mcpsimp"></a>recall = TP/(TP+FN)</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row909mcpsimp"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p911mcpsimp"><a name="zh-cn_topic_0000001868925473_p911mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p911mcpsimp"></a>mAP</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p913mcpsimp"><a name="zh-cn_topic_0000001868925473_p913mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p913mcpsimp"></a>mean average precision</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p915mcpsimp"><a name="zh-cn_topic_0000001868925473_p915mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p915mcpsimp"></a>检测、旋转框检测、人体关键点检测与实例分割</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p917mcpsimp"><a name="zh-cn_topic_0000001868925473_p917mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p917mcpsimp"></a>各类别精度均值。在TinyML中“mAP”参数实则为mAP@[.5:.95]，即IOU 从0.5~0.95，步长为0.05的mAP的均值。mAP越高表示模型总体（多类别）误检少</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row918mcpsimp"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p920mcpsimp"><a name="zh-cn_topic_0000001868925473_p920mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p920mcpsimp"></a>mAR</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p922mcpsimp"><a name="zh-cn_topic_0000001868925473_p922mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p922mcpsimp"></a>mean average recall</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p924mcpsimp"><a name="zh-cn_topic_0000001868925473_p924mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p924mcpsimp"></a>检测、旋转框检测、人体关键点检测与实例分割</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p926mcpsimp"><a name="zh-cn_topic_0000001868925473_p926mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p926mcpsimp"></a>各类别召回率均值。在TinyML中“mAR”参数实则为mAR@[.5:.95]，即IOU 从0.5~0.95，步长为0.05的mAR的均值。mAR越高表示模型总体（多类别）漏检少</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row927mcpsimp"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p929mcpsimp"><a name="zh-cn_topic_0000001868925473_p929mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p929mcpsimp"></a>accuracy</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p931mcpsimp"><a name="zh-cn_topic_0000001868925473_p931mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p931mcpsimp"></a>accuracy</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p933mcpsimp"><a name="zh-cn_topic_0000001868925473_p933mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p933mcpsimp"></a>分类、人脸识别</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p935mcpsimp"><a name="zh-cn_topic_0000001868925473_p935mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p935mcpsimp"></a>准确率。预测正确的数量占总预测数的比例。accuracy越高分类越准确</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p936mcpsimp"><a name="zh-cn_topic_0000001868925473_p936mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p936mcpsimp"></a>accuracy = (TP+TN)/(TP+TN+FP+FN)</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row937mcpsimp"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p939mcpsimp"><a name="zh-cn_topic_0000001868925473_p939mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p939mcpsimp"></a>F1</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p941mcpsimp"><a name="zh-cn_topic_0000001868925473_p941mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p941mcpsimp"></a>F1 Score</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p943mcpsimp"><a name="zh-cn_topic_0000001868925473_p943mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p943mcpsimp"></a>分类、检测、旋转框检测、关键点检测与实例分割</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p xml:lang="en-US" id="zh-cn_topic_0000001868925473_p945mcpsimp"><a name="zh-cn_topic_0000001868925473_p945mcpsimp"></a><a name="zh-cn_topic_0000001868925473_p945mcpsimp"></a>精度和召回率的调和平均数。F1=(2*precision*recall)/(precision+recall)。TinyML则利用F1值来筛选各类别最佳置信度，即各类F1值最高时所对应的置信度为该类别最佳置信度。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row18229165164912"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925473_p822910574911"><a name="zh-cn_topic_0000001868925473_p822910574911"></a><a name="zh-cn_topic_0000001868925473_p822910574911"></a>PCK</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925473_p112291517499"><a name="zh-cn_topic_0000001868925473_p112291517499"></a><a name="zh-cn_topic_0000001868925473_p112291517499"></a>percentage of correct keypoints</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868925473_p1622918594912"><a name="zh-cn_topic_0000001868925473_p1622918594912"></a><a name="zh-cn_topic_0000001868925473_p1622918594912"></a>关键点检测</p>
<p id="zh-cn_topic_0000001868925473_p76475054910"><a name="zh-cn_topic_0000001868925473_p76475054910"></a><a name="zh-cn_topic_0000001868925473_p76475054910"></a>（除人体关键点检测任务以外）</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001868925473_p3752132911716"><a name="zh-cn_topic_0000001868925473_p3752132911716"></a><a name="zh-cn_topic_0000001868925473_p3752132911716"></a>预测点与真实点之间的归一化距离小于设定阈值的比例，阈值越小评估越严格。在TinyML中“PCK”参数提供了三组PCK数据，分别为：PCK@0.05、PCK@0.1、PCK@0.2。</p>
<p id="zh-cn_topic_0000001868925473_p122295504917"><a name="zh-cn_topic_0000001868925473_p122295504917"></a><a name="zh-cn_topic_0000001868925473_p122295504917"></a>PCK@0.05：预测点与真实点的归一化距离 &lt; 0.05的比例</p>
<p id="zh-cn_topic_0000001868925473_p9407814202"><a name="zh-cn_topic_0000001868925473_p9407814202"></a><a name="zh-cn_topic_0000001868925473_p9407814202"></a>PCK@0.1：预测点与真实点的归一化距离 &lt; 0.1的比例</p>
<p id="zh-cn_topic_0000001868925473_p1298414792018"><a name="zh-cn_topic_0000001868925473_p1298414792018"></a><a name="zh-cn_topic_0000001868925473_p1298414792018"></a>PCK@0.2：预测点与真实点的归一化距离 &lt; 0.2的比例</p>
<p id="zh-cn_topic_0000001868925473_p11576101962917"><a name="zh-cn_topic_0000001868925473_p11576101962917"></a><a name="zh-cn_topic_0000001868925473_p11576101962917"></a>归一化距离：预测点与真实点之间的欧氏距离 / 被测目标的尺度。如手势关键点检测，则以掌根点长度作为被测目标尺度。</p>
<p id="zh-cn_topic_0000001868925473_p3105219114016"><a name="zh-cn_topic_0000001868925473_p3105219114016"></a><a name="zh-cn_topic_0000001868925473_p3105219114016"></a>TinyML默认以PCK@0.05指标的F1确定最佳置信度。客户根据实际业务需要，参考对应的PCK指标来部署自己的业务。</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row20367127132015"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925473_p14367172712203"><a name="zh-cn_topic_0000001868925473_p14367172712203"></a><a name="zh-cn_topic_0000001868925473_p14367172712203"></a>mA</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925473_p136792720209"><a name="zh-cn_topic_0000001868925473_p136792720209"></a><a name="zh-cn_topic_0000001868925473_p136792720209"></a>mean Accuracy</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868925473_p183671227172014"><a name="zh-cn_topic_0000001868925473_p183671227172014"></a><a name="zh-cn_topic_0000001868925473_p183671227172014"></a>属性识别</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001868925473_p103676274209"><a name="zh-cn_topic_0000001868925473_p103676274209"></a><a name="zh-cn_topic_0000001868925473_p103676274209"></a>平均准确率，所有属性准确率的平均值。 每一个属性的准确率分正、负样本准确率两部分，取其平均值作为该属性的准确率。mA计算方式如下，其中M为属性数。</p>
<p id="zh-cn_topic_0000001868925473_p1714182402412"><a name="zh-cn_topic_0000001868925473_p1714182402412"></a><a name="zh-cn_topic_0000001868925473_p1714182402412"></a><a name="zh-cn_topic_0000001868925473_image796741110330"></a><a name="zh-cn_topic_0000001868925473_image796741110330"></a><span><img class="mathml" id="zh-cn_topic_0000001868925473_image796741110330" src="figures/zh-cn_formulaimage_0000001921594793.png" width="353.115" height="72.484734"></span></p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row7827205041615"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925473_p082725001619"><a name="zh-cn_topic_0000001868925473_p082725001619"></a><a name="zh-cn_topic_0000001868925473_p082725001619"></a>TAR</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925473_p682735013167"><a name="zh-cn_topic_0000001868925473_p682735013167"></a><a name="zh-cn_topic_0000001868925473_p682735013167"></a>true accept rate</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868925473_p9827050181620"><a name="zh-cn_topic_0000001868925473_p9827050181620"></a><a name="zh-cn_topic_0000001868925473_p9827050181620"></a>人脸识别</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001868925473_p1482785071614"><a name="zh-cn_topic_0000001868925473_p1482785071614"></a><a name="zh-cn_topic_0000001868925473_p1482785071614"></a>所有相同人的人脸图像对匹配之后正确通过的比例，其中T为最佳置信度阈值。</p>
<p id="zh-cn_topic_0000001868925473_p13672135801816"><a name="zh-cn_topic_0000001868925473_p13672135801816"></a><a name="zh-cn_topic_0000001868925473_p13672135801816"></a><a name="zh-cn_topic_0000001868925473_image1314818531911"></a><a name="zh-cn_topic_0000001868925473_image1314818531911"></a><span><img id="zh-cn_topic_0000001868925473_image1314818531911" src="figures/zh-cn_image_0000001923154033.png"></span></p>
</td>
</tr>
<tr id="zh-cn_topic_0000001868925473_row1628905711176"><td class="cellrowborder" valign="top" width="10.52%" headers="mcps1.2.5.1.1 "><p id="zh-cn_topic_0000001868925473_p122901157191716"><a name="zh-cn_topic_0000001868925473_p122901157191716"></a><a name="zh-cn_topic_0000001868925473_p122901157191716"></a>FAR</p>
</td>
<td class="cellrowborder" valign="top" width="15.58%" headers="mcps1.2.5.1.2 "><p id="zh-cn_topic_0000001868925473_p929065713174"><a name="zh-cn_topic_0000001868925473_p929065713174"></a><a name="zh-cn_topic_0000001868925473_p929065713174"></a>false accept rate</p>
</td>
<td class="cellrowborder" valign="top" width="12.479999999999999%" headers="mcps1.2.5.1.3 "><p id="zh-cn_topic_0000001868925473_p1290115751713"><a name="zh-cn_topic_0000001868925473_p1290115751713"></a><a name="zh-cn_topic_0000001868925473_p1290115751713"></a>人脸识别</p>
</td>
<td class="cellrowborder" valign="top" width="61.419999999999995%" headers="mcps1.2.5.1.4 "><p id="zh-cn_topic_0000001868925473_p5290105751715"><a name="zh-cn_topic_0000001868925473_p5290105751715"></a><a name="zh-cn_topic_0000001868925473_p5290105751715"></a>所有不相同人的人脸图像对匹配之后错误通过的比例，其中T为为最佳置信度阈值。</p>
<p id="zh-cn_topic_0000001868925473_p16368153416191"><a name="zh-cn_topic_0000001868925473_p16368153416191"></a><a name="zh-cn_topic_0000001868925473_p16368153416191"></a><a name="zh-cn_topic_0000001868925473_image199860376195"></a><a name="zh-cn_topic_0000001868925473_image199860376195"></a><span><img id="zh-cn_topic_0000001868925473_image199860376195" src="figures/zh-cn_image_0000001923154581.png"></span></p>
</td>
</tr>
</tbody>
</table>

## eval生成文件结构<a name="ZH-CN_TOPIC_0000002055818596"></a>

如下所示，模型效果评估输出。eval\_result.json文件描述可参考“[best\_model\_description.json文件说明](#ZH-CN_TOPIC_0000002091975845)”中的metrics。

```
work_dir/
 ├—— eval_result.json  #评估结果文件
 └── dataset_analysis
         └── testsets  #测试集数据分析结果
                 ├── dataset_0  #0号数据集分析结果
                 │      ├── xxx_num_of_classes.png  #数据集类别分布饼状图，除语义分割任务外均有
                 │      ├── xxx_num_of_classes.txt  #数据集类别分布信息列表，除语义分割任务外均有
                 │      ├── vis_sample_xxx.jpg  #数据集可视化样例，仅检测任务、关键点检测任务、旋转框检测任务、语义分割任务与实例分割任务有可视化样例
                 │      ├── image_missing_info.txt  #图片缺失信息，若无图片缺失则不生成该文件，除语义分割任务外均有
                 │      ├── anno_missing_info.txt  #标注缺失信息，若无标注缺失则不生成该文件，除语义分割任务外均有
         │      │      ├── invalid_info.txt  #数据集中的非法数据信息，若无非法数据则不生成该文件，除语义分割任务外均有
         │      │      ├── keypoints_invalid_info.txt  #关键点检测任务特有，数据集中的非法关键点数据信息，若无非法关键点数据则不生成该文件
         │      │      ├── class_check_info.txt  #语义分割任务特有，数据集中的非法类别信息，若无非法类别则不生成该文件
         │      │      ├── image_format_info.txt  #语义分割及属性识别任务特有，数据集中的非法图片格式信息，若无非法图片格式则不生成该文件
         │      │      ├── anno_format_info.txt  #语义分割任务特有，数据集中的非法标注格式信息，若无非法标注格式则不生成该文件
         │      │      ├── image_size_invalid_info.txt  #语义分割任务特有，数据集中的非法图像分辨率信息，若无非法图像分辨率则不生成该文件
         │      │      ├── instance_segmentation_invalid_info.txt  #实例分割任务特有，数据集中的非法分割标注信息，若无非法分割标注则不生成该文件
         │      │      ├── anno_validation_info.txt  #属性识别任务特有，数据集中的非法标注信息，若无非法标注则不生成该文件
         │      │      └── multi_class_validation_info.txt  #属性识别任务特有，数据集中的非法互斥属性标注信息，若无非法互斥属性标注则不生成该文件
                 └── data_summary  #所有测试数据集的统计信息，除语义分割任务外均有
                         ├── xxx_num_of_classes.png  #数据集类别分布饼状图
                         └── xxx_num_of_classes.txt  #数据集类别分布信息列表
```

# 异常说明<a name="ZH-CN_TOPIC_0000002091975849"></a>

-   **[异常格式说明](#ZH-CN_TOPIC_0000002091857269)**  

-   **[异常说明](#ZH-CN_TOPIC_0000002055976900)**  

-   **[特殊异常说明](#ZH-CN_TOPIC_0000002055818600)**  

## 异常格式说明<a name="ZH-CN_TOPIC_0000002091857269"></a>

-   TinyML异常格式为：tinyml.exceptions.errors.xxxError：error message
-   异常格式中“xxxError”为具体异常类型，例如：tinyml.exceptions.errors.TinyMLGpuResourceError异常，用户可定位至“[TinyMLGpuResourceError](#zh-cn_topic_0000001822086072_p537mcpsimp)”查看错误信息描述与解决方案。
-   若TinyML异常格式为：tinyml.exceptions.errors.TinyMLException：error message，根据具体异常信息定位问题。
-   如果运行过程中错误或异常由PyTorch抛出，请根据报错信息到PyTorch官网搜寻解决办法。
-   如果运行过程中出现异常（包含：用户通过“ctrl+c”等）导致程序中断，用户需自检是否存在残留进程，以免残留进程与其他进程或断点恢复发生资源挤占等导致失败的情况。用户可使用ps -f -u uid的命令查看uid对应用户下的进程信息，结合进程启动时间（STIME列）及状态（STAT列）筛选残留进程pid，并使用kill pid命令进行手动杀除。

## 异常说明<a name="ZH-CN_TOPIC_0000002055976900"></a>

**表 1**  TinyML异常说明

<a name="zh-cn_topic_0000001822086072__安装"></a>
<table><thead align="left"><tr id="zh-cn_topic_0000001822086072_row528mcpsimp"><th class="cellrowborder" valign="top" width="28.52%" id="mcps1.2.4.1.1"><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p530mcpsimp"><a name="zh-cn_topic_0000001822086072_p530mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p530mcpsimp"></a>异常名称</p>
</th>
<th class="cellrowborder" valign="top" width="29.99%" id="mcps1.2.4.1.2"><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p532mcpsimp"><a name="zh-cn_topic_0000001822086072_p532mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p532mcpsimp"></a>单板异常信息描述</p>
</th>
<th class="cellrowborder" valign="top" width="41.49%" id="mcps1.2.4.1.3"><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p534mcpsimp"><a name="zh-cn_topic_0000001822086072_p534mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p534mcpsimp"></a>解决方案</p>
</th>
</tr>
</thead>
<tbody><tr id="zh-cn_topic_0000001822086072_row535mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p537mcpsimp"><a name="zh-cn_topic_0000001822086072_p537mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p537mcpsimp"></a>TinyMLGpuResourceError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p539mcpsimp"><a name="zh-cn_topic_0000001822086072_p539mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p539mcpsimp"></a>gpu资源配置错误</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol154097469119"></a><a name="zh-cn_topic_0000001822086072_ol154097469119"></a><ol id="zh-cn_topic_0000001822086072_ol154097469119"><li xml:lang="en-US">修改配置文件中common['gpu_id']</li><li xml:lang="en-US">确保gpu_id不超过服务器显卡数量-1</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row543mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p545mcpsimp"><a name="zh-cn_topic_0000001822086072_p545mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p545mcpsimp"></a>BoardConnectError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p547mcpsimp"><a name="zh-cn_topic_0000001822086072_p547mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p547mcpsimp"></a>单板连接错误，包括网络异常、单板ip配置错误等</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol10757125811111"></a><a name="zh-cn_topic_0000001822086072_ol10757125811111"></a><ol id="zh-cn_topic_0000001822086072_ol10757125811111"><li xml:lang="en-US">检查网络状态是否正常</li><li xml:lang="en-US">检查配置文件中单板ip是否配置正确</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row551mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p553mcpsimp"><a name="zh-cn_topic_0000001822086072_p553mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p553mcpsimp"></a>BoardPermissionError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p555mcpsimp"><a name="zh-cn_topic_0000001822086072_p555mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p555mcpsimp"></a>单板权限错误，包括用户名或密码错误等</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p1025332129"><a name="zh-cn_topic_0000001822086072_p1025332129"></a><a name="zh-cn_topic_0000001822086072_p1025332129"></a>检查配置文件中单板用户名和密码是否配置正确</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row559mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p561mcpsimp"><a name="zh-cn_topic_0000001822086072_p561mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p561mcpsimp"></a>BoardMountError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p563mcpsimp"><a name="zh-cn_topic_0000001822086072_p563mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p563mcpsimp"></a>单板mount错误</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol565mcpsimp"></a><a name="zh-cn_topic_0000001822086072_ol565mcpsimp"></a><ol id="zh-cn_topic_0000001822086072_ol565mcpsimp"><li xml:lang="en-US">检查板端mount路径是否存在</li><li xml:lang="en-US">检查板端mount路径状态</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row568mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p570mcpsimp"><a name="zh-cn_topic_0000001822086072_p570mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p570mcpsimp"></a>BoardUmountError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p572mcpsimp"><a name="zh-cn_topic_0000001822086072_p572mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p572mcpsimp"></a>单板umount错误</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol574mcpsimp"></a><a name="zh-cn_topic_0000001822086072_ol574mcpsimp"></a><ol id="zh-cn_topic_0000001822086072_ol574mcpsimp"><li xml:lang="en-US">检查板端umount路径是否存在</li><li xml:lang="en-US">检查板端umount路径状态</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row577mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p579mcpsimp"><a name="zh-cn_topic_0000001822086072_p579mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p579mcpsimp"></a>TinyMLFileNotFoundError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p581mcpsimp"><a name="zh-cn_topic_0000001822086072_p581mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p581mcpsimp"></a>文件/文件夹不存在</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p552018841211"><a name="zh-cn_topic_0000001822086072_p552018841211"></a><a name="zh-cn_topic_0000001822086072_p552018841211"></a>检查配置文件中对应配置项成员是否配置正确</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row585mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p587mcpsimp"><a name="zh-cn_topic_0000001822086072_p587mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p587mcpsimp"></a>ConfigFileNotFoundError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p589mcpsimp"><a name="zh-cn_topic_0000001822086072_p589mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p589mcpsimp"></a>配置文件不存在</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p65247861210"><a name="zh-cn_topic_0000001822086072_p65247861210"></a><a name="zh-cn_topic_0000001822086072_p65247861210"></a>修改配置文件路径</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row593mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p595mcpsimp"><a name="zh-cn_topic_0000001822086072_p595mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p595mcpsimp"></a>WorkspaceNotFoundError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p597mcpsimp"><a name="zh-cn_topic_0000001822086072_p597mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p597mcpsimp"></a>Workspace路径不存在</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p952648121212"><a name="zh-cn_topic_0000001822086072_p952648121212"></a><a name="zh-cn_topic_0000001822086072_p952648121212"></a>检查配置文件中common['work_dir']配置是否正确</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row601mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p603mcpsimp"><a name="zh-cn_topic_0000001822086072_p603mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p603mcpsimp"></a>ModelPathNotFoundError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p605mcpsimp"><a name="zh-cn_topic_0000001822086072_p605mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p605mcpsimp"></a>模型文件路径不存在</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p952714814123"><a name="zh-cn_topic_0000001822086072_p952714814123"></a><a name="zh-cn_topic_0000001822086072_p952714814123"></a>检查配置文件中model['load_from']配置是否正确</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row609mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p611mcpsimp"><a name="zh-cn_topic_0000001822086072_p611mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p611mcpsimp"></a>DatasetPathNotFoundError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p613mcpsimp"><a name="zh-cn_topic_0000001822086072_p613mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p613mcpsimp"></a>1. 数据集路径不存在</p>
<p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p614mcpsimp"><a name="zh-cn_topic_0000001822086072_p614mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p614mcpsimp"></a>2. 数据集标签文件不存在</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol616mcpsimp"></a><a name="zh-cn_topic_0000001822086072_ol616mcpsimp"></a><ol id="zh-cn_topic_0000001822086072_ol616mcpsimp"><li xml:lang="en-US">检查配置文件中data['train_args', 'test_args']['img_dirs']配置是否正确</li><li xml:lang="en-US">数据集中存在标签文件时，请检查配置文件中data['train_args', 'test_args'] ['annotations']配置是否正确</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row619mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p621mcpsimp"><a name="zh-cn_topic_0000001822086072_p621mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p621mcpsimp"></a>UnsupportedConfigTypeError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p623mcpsimp"><a name="zh-cn_topic_0000001822086072_p623mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p623mcpsimp"></a>配置文件类型不支持</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p169521922181213"><a name="zh-cn_topic_0000001822086072_p169521922181213"></a><a name="zh-cn_topic_0000001822086072_p169521922181213"></a>TinyML配置文件统一为.py格式，请修改配置文件</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row627mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p629mcpsimp"><a name="zh-cn_topic_0000001822086072_p629mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p629mcpsimp"></a>UnsupportedBoardTypeError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p631mcpsimp"><a name="zh-cn_topic_0000001822086072_p631mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p631mcpsimp"></a>单板类型不支持</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol633mcpsimp"></a><a name="zh-cn_topic_0000001822086072_ol633mcpsimp"></a><ol id="zh-cn_topic_0000001822086072_ol633mcpsimp"><li xml:lang="en-US">检查配置文件中单板类型配置是否正确</li><li xml:lang="en-US">支持的单板类型请查阅“<a href="#ZH-CN_TOPIC_0000002091975813">配置文件说明</a>”</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row637mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p639mcpsimp"><a name="zh-cn_topic_0000001822086072_p639mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p639mcpsimp"></a>UnsupportedMetricsError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p641mcpsimp"><a name="zh-cn_topic_0000001822086072_p641mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p641mcpsimp"></a>效果评估方式类型不支持</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol643mcpsimp"></a><a name="zh-cn_topic_0000001822086072_ol643mcpsimp"></a><ol id="zh-cn_topic_0000001822086072_ol643mcpsimp"><li xml:lang="en-US">修改配置文件中'metrics'的相关配置项</li><li xml:lang="en-US">支持的效果评估方式类型请查阅“<a href="#ZH-CN_TOPIC_0000002091975813">配置文件说明</a>”</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row647mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p649mcpsimp"><a name="zh-cn_topic_0000001822086072_p649mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p649mcpsimp"></a>UnsupportedDatasetTypeError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p651mcpsimp"><a name="zh-cn_topic_0000001822086072_p651mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p651mcpsimp"></a>数据集类型不支持</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol1423115920234"></a><a name="zh-cn_topic_0000001822086072_ol1423115920234"></a><ol id="zh-cn_topic_0000001822086072_ol1423115920234"><li xml:lang="en-US">修改配置文件中data['train_args', 'test_args']['type']</li><li xml:lang="en-US">支持的数据集类型请查阅本“<a href="#ZH-CN_TOPIC_0000002091975813">配置文件说明</a>”</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row747mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p749mcpsimp"><a name="zh-cn_topic_0000001822086072_p749mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p749mcpsimp"></a>UnsupportedStrategyTypeError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p751mcpsimp"><a name="zh-cn_topic_0000001822086072_p751mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p751mcpsimp"></a>strategy类型不支持</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol753mcpsimp"></a><a name="zh-cn_topic_0000001822086072_ol753mcpsimp"></a><ol id="zh-cn_topic_0000001822086072_ol753mcpsimp"><li xml:lang="en-US">修改配置文件中'strategy'的相关配置项</li><li xml:lang="en-US">支持的strategy类型请查阅“<a href="#ZH-CN_TOPIC_0000002091975813">配置文件说明</a>”</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row767mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p769mcpsimp"><a name="zh-cn_topic_0000001822086072_p769mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p769mcpsimp"></a>TinyMLParametersError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p771mcpsimp"><a name="zh-cn_topic_0000001822086072_p771mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p771mcpsimp"></a>参数异常</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p734141216157"><a name="zh-cn_topic_0000001822086072_p734141216157"></a><a name="zh-cn_topic_0000001822086072_p734141216157"></a>修改配置文件中对应参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row775mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p777mcpsimp"><a name="zh-cn_topic_0000001822086072_p777mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p777mcpsimp"></a>ParametersTypeError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p779mcpsimp"><a name="zh-cn_topic_0000001822086072_p779mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p779mcpsimp"></a>参数类型错误</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol781mcpsimp"></a><a name="zh-cn_topic_0000001822086072_ol781mcpsimp"></a><ol id="zh-cn_topic_0000001822086072_ol781mcpsimp"><li xml:lang="en-US">根据异常信息修改对应参数类型</li><li xml:lang="en-US">查阅“<a href="#ZH-CN_TOPIC_0000002091975813">配置文件说明</a>”对应参数说明</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row785mcpsimp"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p787mcpsimp"><a name="zh-cn_topic_0000001822086072_p787mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p787mcpsimp"></a>ParametersValueError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p xml:lang="en-US" id="zh-cn_topic_0000001822086072_p789mcpsimp"><a name="zh-cn_topic_0000001822086072_p789mcpsimp"></a><a name="zh-cn_topic_0000001822086072_p789mcpsimp"></a>参数取值范围错误</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol791mcpsimp"></a><a name="zh-cn_topic_0000001822086072_ol791mcpsimp"></a><ol id="zh-cn_topic_0000001822086072_ol791mcpsimp"><li xml:lang="en-US">根据异常信息修改对应参数</li><li xml:lang="en-US">查阅“<a href="#ZH-CN_TOPIC_0000002091975813">配置文件说明</a>”对应参数说明</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row10279192325412"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001822086072_p0280152305418"><a name="zh-cn_topic_0000001822086072_p0280152305418"></a><a name="zh-cn_topic_0000001822086072_p0280152305418"></a>TinyMLException</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086072_p1428082319543"><a name="zh-cn_topic_0000001822086072_p1428082319543"></a><a name="zh-cn_topic_0000001822086072_p1428082319543"></a>通用异常</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><a name="zh-cn_topic_0000001822086072_ol1445175814711"></a><a name="zh-cn_topic_0000001822086072_ol1445175814711"></a><ol id="zh-cn_topic_0000001822086072_ol1445175814711"><li xml:lang="en-US">根据异常信息修改对应参数</li><li xml:lang="en-US">查阅“<a href="#ZH-CN_TOPIC_0000002091975813">配置文件说明</a>”对应参数说明</li></ol>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row647243132017"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001822086072_p64721636204"><a name="zh-cn_topic_0000001822086072_p64721636204"></a><a name="zh-cn_topic_0000001822086072_p64721636204"></a>TinyMLUnsupportedError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086072_p8472535201"><a name="zh-cn_topic_0000001822086072_p8472535201"></a><a name="zh-cn_topic_0000001822086072_p8472535201"></a>方法/类型不支持</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001822086072_p847216332010"><a name="zh-cn_topic_0000001822086072_p847216332010"></a><a name="zh-cn_topic_0000001822086072_p847216332010"></a>根据异常信息修改对应参数</p>
</td>
</tr>
<tr id="zh-cn_topic_0000001822086072_row362193982819"><td class="cellrowborder" valign="top" width="28.52%" headers="mcps1.2.4.1.1 "><p id="zh-cn_topic_0000001822086072_p86217395287"><a name="zh-cn_topic_0000001822086072_p86217395287"></a><a name="zh-cn_topic_0000001822086072_p86217395287"></a>TinyMLResourceBusyError</p>
</td>
<td class="cellrowborder" valign="top" width="29.99%" headers="mcps1.2.4.1.2 "><p id="zh-cn_topic_0000001822086072_p36211392285"><a name="zh-cn_topic_0000001822086072_p36211392285"></a><a name="zh-cn_topic_0000001822086072_p36211392285"></a>资源繁忙错误</p>
</td>
<td class="cellrowborder" valign="top" width="41.49%" headers="mcps1.2.4.1.3 "><p id="zh-cn_topic_0000001822086072_p462339172820"><a name="zh-cn_topic_0000001822086072_p462339172820"></a><a name="zh-cn_topic_0000001822086072_p462339172820"></a>根据异常信息修改对应参数</p>
</td>
</tr>
</tbody>
</table>

## 特殊异常说明<a name="ZH-CN_TOPIC_0000002055818600"></a>

如果在TinyML运行过程中出现错误，抛出错误信息之后未直接退出，可直接使用按键“ctrl-c”退出程序，再按照[异常格式说明](#ZH-CN_TOPIC_0000002091857269)中说明检查残留进程即可。

# 典型场景使用指导<a name="ZH-CN_TOPIC_0000002091975853"></a>

-   **[总体说明](#ZH-CN_TOPIC_0000002091857273)**  

-   **[机非人检测](#ZH-CN_TOPIC_0000002055976904)**  

-   **[人体关键点检测](#ZH-CN_TOPIC_0000002091857277)**  

-   **[旋转目标检测](#ZH-CN_TOPIC_0000002091975865)**  

-   **[语义分割](#ZH-CN_TOPIC_0000002055818612)**  

-   **[属性识别](#ZH-CN_TOPIC_0000002055976916)**  

-   **[人脸识别](#ZH-CN_TOPIC_0000002091857289)**  

-   **[实例分割](#ZH-CN_TOPIC_0000002091975877)**  

## 总体说明<a name="ZH-CN_TOPIC_0000002091857273"></a>

本章节着重介绍，以开源数据集为例在TinyML上开发模型。所涉及的样例数据集由使用者自行下载。

## 机非人检测<a name="ZH-CN_TOPIC_0000002055976904"></a>

-   **[样例介绍](#ZH-CN_TOPIC_0000002055818604)**  

-   **[操作步骤](#ZH-CN_TOPIC_0000002091975857)**  

### 样例介绍<a name="ZH-CN_TOPIC_0000002055818604"></a>

本样例简单介绍如何使用TinyML开发机非人（机动车、非机动车、行人）目标检测（Object Detection），实现对图像中的此三类目标的检测功能，返回每个目标的矩形框位置信息以及类别信息。

**图 1**  车辆目标检测数据示例<a name="zh-cn_topic_0000001822245908_fig59441414143817"></a>  
![](figures/车辆目标检测数据示例.png "车辆目标检测数据示例")

### 操作步骤<a name="ZH-CN_TOPIC_0000002091975857"></a>

1.  数据集准备
    1.  前往COCO数据集官方网站下载
    2.  用户自有数据集

2.  数据集转换
    1.  若数据集为COCO格式，则无需转换
    2.  其余数据格式需进行转换，此处以常见的Yolo数据格式为例
        1.  yolo数据集格式为图片与标注一一对应，一张图片对应一个txt文件，txt文件中每一行表示一个目标的\[class\_id x y w h\]，如YOLO格式标注示例所示；

            **图 1**  yolo格式标注示例<a name="zh-cn_topic_0000001822086092_fig532420103175"></a>  
            ![](figures/yolo格式标注示例.png "yolo格式标注示例")

        2.  yolo数据集还包含一个classes列表文件，每一行的行号即为该行类别所对应的class\_id；

            **图 2**  yolo数据集classes列表文件示例<a name="zh-cn_topic_0000001822086092_fig6470167102012"></a>  
            ![](figures/yolo数据集classes列表文件示例.png "yolo数据集classes列表文件示例")

        3.  yolo转coco数据格式可参考数据转换脚本：https://gitee.com/HiEuler/hieuler_tinyml_samp/blob/master/SS928V100/sample/qrcode_detect/train_coco.py

3.  配置文件准备
    1.  目标检测对应的配置文件目录为：configs/detection\_v2/
    2.  参考[配置文件说明](#ZH-CN_TOPIC_0000002091975813)，理解参数内容及其含义，至少修改[表4](#zh-cn_topic_0000001868925529_table285mcpsimp)，完成配置文件准备
    3.  使用COCO数据集训练机非人任务，不需要所有的类别，只需要机非人相关类别即可，将训练集和测试集的_categories\_group_参数配置为

        ```
        categories_group=[
            dict(category_names=['person', 'bicycle', 'car', 'motorcycle', 'bus', 'truck'], dataset_ids=[0]),
        ],
        ```

4.  环境准备
    1.  参考[安装](#ZH-CN_TOPIC_0000002091857213)，完成环境准备

5.  端到端验证数据集正确性
    1.  修改配置文件finetune.py，修改参数如下：
        1.  pipeline/train/eval\_interval=1
        2.  pipeline/train/epochs=1

    2.  参考[tinyml\_cmd使用](#ZH-CN_TOPIC_0000002055818560)，运行TinyML，执行命令如下：
        1.  tinyml\_cmd -t finetune -p finetune.py

    3.  若任务正常运行完毕，则完成验证；若任务失败，请参考异常报错信息，进行问题定位，详情请参考[异常说明](#ZH-CN_TOPIC_0000002091975849)

6.  按照业务需求配置pipeline/train/eval\_interval、pipeline/train/epochs等参数进行模型开发

## 人体关键点检测<a name="ZH-CN_TOPIC_0000002091857277"></a>

-   **[样例介绍](#ZH-CN_TOPIC_0000002055976908)**  

-   **[操作步骤](#ZH-CN_TOPIC_0000002055818608)**  

### 样例介绍<a name="ZH-CN_TOPIC_0000002055976908"></a>

TinyML支持的关键点检测为通用关键点检测，其中包括人体关键点检测（Human Keypoints Detection）这一基础任务，实现检测图像中的人体并返回人体矩形框位置，精准定位多个核心关键点。

-   用户可通过提供满足要求的标注文件，自由配置所需的核心关键点位置和个数

-   支持5米内单人/多人检测，不限人体数量，适应人体轻度重叠、遮挡、截断、背面、侧面、中低空俯拍、大动作等复杂场景

COCO数据集是最为常用的人体关键点数据集之一，它把人体关键点表示为17个关节，分别是鼻子、左右眼、左右耳、左右肩、左右肘、左右腕、左右臀、左右膝、左右脚踝，最多标注全身的17个关键点，平均一幅图像2个人，最多有13个人。

**图 1**  COCO数据集关键点示例图<a name="zh-cn_topic_0000001822245916_fig137963221216"></a>  
![](figures/COCO数据集关键点示例图.png "COCO数据集关键点示例图")

### 操作步骤<a name="ZH-CN_TOPIC_0000002055818608"></a>

1.  原始数据集准备

    前往COCO数据集官网下载人体关键点检测训练集和测试集

2.  数据转换

    可直接使用原始数据集中的图像及其对应的标注文件，无需进行数据转换

3.  配置文件准备
    1.  人体关键点检测对应的配置文件目录为：configs/keypoint\_detection\_v1/
    2.  参考[配置文件说明](#ZH-CN_TOPIC_0000002091975813)，理解参数内容及其含义，至少修改[表4](#zh-cn_topic_0000001868925529_table285mcpsimp)，完成配置文件准备

4.  环境准备

    参考[安装](#ZH-CN_TOPIC_0000002091857213)，完成环境准备

5.  端到端验证数据集正确性
    1.  修改配置文件finetune.py，填入必配参数，包括如下：
        1.  data/train\_args/img\_dirs：训练集图像路径
        2.  data/train\_args/annotations：训练集标注文件路径
        3.  data/test\_args/img\_dirs：测试集图像路径
        4.  data/test\_args/annotations：测试集标注文件路径

    2.  继续修改配置文件finetune.py，修改参数如下：
        1.  pipeline/train/eval\_interval=1
        2.  pipeline/train/epochs=1

    3.  参考[tinyml\_cmd使用](#ZH-CN_TOPIC_0000002055818560)，运行TinyML，执行命令如下：

        ```
        tinyml_cmd -t finetune -p finetune.py
        ```

    4.  若任务正常运行完毕，则完成验证；若任务失败，请参考异常报错信息，进行问题定位，详情请参考[异常说明](#ZH-CN_TOPIC_0000002091975849)。

6.  按照业务需求配置参数进行模型开发。

## 旋转目标检测<a name="ZH-CN_TOPIC_0000002091975865"></a>

-   **[样例介绍](#ZH-CN_TOPIC_0000002091857281)**  

-   **[操作步骤](#ZH-CN_TOPIC_0000002055976912)**  

### 样例介绍<a name="ZH-CN_TOPIC_0000002091857281"></a>

本样例简单介绍如何使用TinyML开发旋转目标检测。以遥感飞机图片为例，可以检测出带有旋转角度的框坐标及对应的类别置信度。

**图 1**  遥感飞机目标检测效果示例<a name="zh-cn_topic_0000001875965362_fig1592161311408"></a>  
![](figures/遥感飞机目标检测效果示例.png "遥感飞机目标检测效果示例")

### 操作步骤<a name="ZH-CN_TOPIC_0000002055976912"></a>

1.  数据集准备

    参考[train\_args,test\_args参数](#ZH-CN_TOPIC_0000002091857237)中的[img\_dirs](#zh-cn_topic_0000001822245924_p1118mcpsimp)、和[annotations](#zh-cn_topic_0000001822245924_p1127mcpsimp)准备旋转目标检测训练集和测试集。

2.  数据集转换
    1.  若数据集为COCO格式，则无需转换。
    2.  其余数据格式需进行转换。转换方法与机非人检测[数据集转换](#zh-cn_topic_0000001822086092_li473815471952)类似，仅"bbox"字段含义不同，参考[旋转框检测任务的annotations](#zh-cn_topic_0000001822245924_li1715518323294)，中心点x坐标、中心点y坐标、框的宽度w、框的高度h及框的旋转角度α如下图所示。

        **图 1**  旋转目标标注示意图<a name="zh-cn_topic_0000001921724841_fig1286091193713"></a>  
        ![](figures/旋转目标标注示意图.png "旋转目标标注示意图")

3.  配置文件准备
    1.  旋转目标检测对应的配置文件目录为：configs/obb\_detection\_v1。
    2.  参考[配置文件说明](#ZH-CN_TOPIC_0000002091975813)，理解参数内容及其含义，至少修改[表4](#zh-cn_topic_0000001868925529_table285mcpsimp)，完成配置文件准备。

4.  环境准备
    1.  参考[安装](#ZH-CN_TOPIC_0000002091857213)，完成环境准备。

5.  端到端验证数据集正确性
    1.  修改配置文件finetune.py，填入必配参数，包括如下：
        1.  data/train\_args/img\_dirs：训练集图像路径
        2.  data/train\_args/annotations：训练集标注文件路径
        3.  data/test\_args/img\_dirs：测试集图像路径
        4.  data/test\_args/annotations：测试集标注文件路径

    2.  继续修改配置文件finetune.py，修改参数如下：
        1.  pipeline/train/eval\_interval=1
        2.  pipeline/train/epochs=1

    3.  参考[tinyml\_cmd使用](#ZH-CN_TOPIC_0000002055818560)，运行TinyML，执行命令如下：

        ```
        tinyml_cmd -t finetune -p finetune.py
        ```

    4.  若任务正常运行完毕，则完成验证；若任务失败，请参考异常报错信息，进行问题定位，详情请参考[异常说明](#ZH-CN_TOPIC_0000002091975849)。

6.  按照业务需求配置pipeline/train/eval\_interval、pipeline/train/epochs等参数进行模型开发

## 语义分割<a name="ZH-CN_TOPIC_0000002055818612"></a>

-   **[样例介绍](#ZH-CN_TOPIC_0000002091975869)**  

-   **[操作步骤](#ZH-CN_TOPIC_0000002091857285)**  

### 样例介绍<a name="ZH-CN_TOPIC_0000002091975869"></a>

本样例简单介绍如何使用TinyML开发语义分割（Semantic Segmentation），实现对图像中每一个像素点进行语义分类。

用户可通过提供满足要求的标注文件，自由配置语义分割的类别和个数

**图 1**  语义分割数据示例<a name="zh-cn_topic_0000001921469229_fig1265212295115"></a>  
![](figures/语义分割数据示例.png "语义分割数据示例")

### 操作步骤<a name="ZH-CN_TOPIC_0000002091857285"></a>

1.  原始数据集准备

    参考[train\_args,test\_args参数](#ZH-CN_TOPIC_0000002091857237)中的[img\_dirs](#zh-cn_topic_0000001822245924_p1118mcpsimp)、[annotations](#zh-cn_topic_0000001822245924_p1127mcpsimp)和[anno\_map\_paths](#zh-cn_topic_0000001822245924_p15488121618817)准备语义分割训练集和测试集

2.  数据转换

    可直接使用原始数据集中的图像及其对应的标注文件，无需进行数据转换

3.  配置文件准备
    1.  语义分割对应的配置文件目录为：configs/semantic\_segmentation\_v1/
    2.  参考[配置文件说明](#ZH-CN_TOPIC_0000002091975813)，理解参数内容及其含义，至少修改[表4](#zh-cn_topic_0000001868925529_table285mcpsimp)，完成配置文件准备

4.  环境准备

    参考[安装](#ZH-CN_TOPIC_0000002091857213)，完成环境准备

5.  端到端验证数据集正确性
    1.  修改配置文件finetune.py，填入必配参数，包括如下：
        1.  data/train\_args/img\_dirs：训练集图像路径
        2.  data/train\_args/annotations：训练集标注文件路径
        3.  data/train\_args/anno\_map\_paths：训练集标注文件路径
        4.  data/test\_args/img\_dirs：测试集图像路径
        5.  data/test\_args/annotations：测试集标注文件路径
        6.  data/test\_args/anno\_map\_paths：测试集标注文件路径

    2.  继续修改配置文件finetune.py，修改参数如下：
        1.  pipeline/train/eval\_interval=1
        2.  pipeline/train/epochs=1

    3.  参考[tinyml\_cmd使用](#ZH-CN_TOPIC_0000002055818560)，运行TinyML，执行命令如下：

        ```
        tinyml_cmd -t finetune -p finetune.py
        ```

    4.  若任务正常运行完毕，则完成验证；若任务失败，请参考异常报错信息，进行问题定位，详情请参考[异常说明](#ZH-CN_TOPIC_0000002091975849)。

6.  按照业务需求配置参数进行模型开发。

## 属性识别<a name="ZH-CN_TOPIC_0000002055976916"></a>

-   **[样例介绍](#ZH-CN_TOPIC_0000002055818616)**  

-   **[操作步骤](#ZH-CN_TOPIC_0000002091975873)**  

### 样例介绍<a name="ZH-CN_TOPIC_0000002055818616"></a>

本样例简单介绍如何使用TinyML开发属性识别。

### 操作步骤<a name="ZH-CN_TOPIC_0000002091975873"></a>

1.  数据集准备

    参考[train\_args,test\_args参数](#ZH-CN_TOPIC_0000002091857237)中的[img\_dirs](#zh-cn_topic_0000001822245924_p1118mcpsimp)、[annotations](#zh-cn_topic_0000001822245924_p1127mcpsimp)和[anno\_map\_paths](#zh-cn_topic_0000001822245924_p15488121618817)准备属性识别训练集和测试集。

2.  数据集转换

    [annotations](#zh-cn_topic_0000001822245924_p1127mcpsimp)中的txt文件及[anno\_map\_paths](#zh-cn_topic_0000001822245924_p15488121618817)的json文件按照对应描述进行转换。

3.  配置文件准备
    1.  属性识别对应的配置文件目录为：configs/attribute\_recognition\_v1。
    2.  参考[配置文件说明](#ZH-CN_TOPIC_0000002091975813)，理解参数内容及其含义，至少修改[表4](#zh-cn_topic_0000001868925529_table285mcpsimp)，完成配置文件准备。

4.  环境准备
    1.  参考[安装](#ZH-CN_TOPIC_0000002091857213)，完成环境准备。

5.  端到端验证数据集正确性
    1.  修改配置文件finetune.py，填入必配参数，包括如下：
        1.  data/train\_args/img\_dirs：训练集图像路径
        2.  data/train\_args/annotations：训练集标注文件路径
        3.  data/train\_args/anno\_map\_paths：训练集标注文件路径
        4.  data/test\_args/img\_dirs：测试集图像路径
        5.  data/test\_args/annotations：测试集标注文件路径
        6.  data/test\_args/anno\_map\_paths：测试集标注文件路径

    2.  继续修改配置文件finetune.py，修改参数如下：
        1.  pipeline/train/eval\_interval=1
        2.  pipeline/train/epochs=1

    3.  参考[tinyml\_cmd使用](#ZH-CN_TOPIC_0000002055818560)，运行TinyML，执行命令如下：

        ```
        tinyml_cmd -t finetune -p finetune.py
        ```

    4.  若任务正常运行完毕，则完成验证；若任务失败，请参考异常报错信息，进行问题定位，详情请参考[异常说明](#ZH-CN_TOPIC_0000002091975849)。

6.  按照业务需求配置pipeline/train/eval\_interval、pipeline/train/epochs等参数进行模型开发

## 人脸识别<a name="ZH-CN_TOPIC_0000002091857289"></a>

-   **[样例介绍](#ZH-CN_TOPIC_0000002055976920)**  

-   **[操作步骤](#ZH-CN_TOPIC_0000002055818620)**  

### 样例介绍<a name="ZH-CN_TOPIC_0000002055976920"></a>

本样例简单介绍如何使用TinyML开发人脸识别任务，实现两张人脸进行1:1比对，得到人脸相似度。

### 操作步骤<a name="ZH-CN_TOPIC_0000002055818620"></a>

1.  数据集准备
    1.  前往ImageNet数据集官方网站下载，用作训练集
    2.  前往LFW数据集官方网站下载，用作测试集
    3.  用户自有数据集

2.  数据集转换
    1.  若数据集为ImageNet格式，则无需转换
    2.  若数据集为LFW格式，则无需转换
    3.  其余数据格式需进行转换，ImageNet标准格式参考官方网站，此处针对LFW数据集进行格式说明
        1.  图像路径参考[img\_dirs](#zh-cn_topic_0000001822245924_p1118mcpsimp)
        2.  LFW格式标注文件为一个txt文件，文件中每行表示一个样本对，由三个元素组成，格式如下所示：

            图片1路径   图片2路径   是否为同一个人（1：是；0：否）

            **图 1**  LFW格式标注示例<a name="zh-cn_topic_0000001921984437_fig19241181131511"></a>  
            ![](figures/LFW格式标注示例.png "LFW格式标注示例")

3.  配置文件准备
    1.  人脸识别任务对应的配置文件目录为：configs/recognition\_v1
    2.  参考[配置文件说明](#ZH-CN_TOPIC_0000002091975813)，理解参数内容及其含义，至少修改[表4](#zh-cn_topic_0000001868925529_table285mcpsimp)，完成配置文件准备

4.  环境准备

    参考[安装](#ZH-CN_TOPIC_0000002091857213)，完成环境准备

5.  端到端验证数据集正确性
    1.  修改配置文件finetune.py，填入必配参数，包括如下：
        1.  data/train\_args/img\_dirs：训练集图像路径
        2.  data/test\_args/img\_dirs：测试集图像路径
        3.  data/test\_args/annotations：测试集标注文件路径
        4.  pipeline/train/eval\_interval=1
        5.  pipeline/train/epochs=1

    2.  参考[tinyml\_cmd使用](#ZH-CN_TOPIC_0000002055818560)，运行TinyML，执行命令如下：

        ```
        tinyml_cmd -t finetune -p finetune.py
        ```

6.  按照业务需求配置参数进行模型开发

## 实例分割<a name="ZH-CN_TOPIC_0000002091975877"></a>

-   **[样例介绍](#ZH-CN_TOPIC_0000002091857293)**  

-   **[操作步骤](#ZH-CN_TOPIC_0000002055976924)**  

### 样例介绍<a name="ZH-CN_TOPIC_0000002091857293"></a>

本样例简单介绍如何使用TinyML开发实例分割（Instance Segmentation），实现对图像中每一个像素点进行语义分类和实例区分。

**图 1**  实例分割数据示例<a name="zh-cn_topic_0000001932949480_fig1739722269"></a>  
![](figures/实例分割数据示例.jpg "实例分割数据示例")

### 操作步骤<a name="ZH-CN_TOPIC_0000002055976924"></a>

1.  数据集准备

    前往COCO数据集官网下载检测训练集和测试集（标注中已包含"segmentation"项）

2.  数据集转换

    可直接使用原始数据集中的图像及其对应的标注文件，无需进行数据转换

3.  配置文件准备
    1.  实例分割对应的配置文件目录为：configs/instance\_segmentation\_v1/
    2.  参考[配置文件说明](#ZH-CN_TOPIC_0000002091975813)，理解参数内容及其含义，至少修改[表4](#zh-cn_topic_0000001868925529_table285mcpsimp)，完成配置文件准备

4.  环境准备
    1.  参考[安装](#ZH-CN_TOPIC_0000002091857213)，完成环境准备

5.  端到端验证数据集正确性
    1.  修改配置文件finetune.py，修改参数如下：
        1.  pipeline/train/eval\_interval=1
        2.  pipeline/train/epochs=1

    2.  参考[tinyml\_cmd使用](#ZH-CN_TOPIC_0000002055818560)，运行TinyML，执行命令如下：
        1.  tinyml\_cmd -t finetune -p finetune.py

    3.  若任务正常运行完毕，则完成验证；若任务失败，请参考异常报错信息，进行问题定位，详情请参考[异常说明](#ZH-CN_TOPIC_0000002091975849)

6.  按照业务需求配置pipeline/train/eval\_interval、pipeline/train/epochs等参数进行模型开发

# FAQ<a name="ZH-CN_TOPIC_0000002055818624"></a>

-   **[TinyML使用推荐pipeline](#ZH-CN_TOPIC_0000002091975881)**  

-   **[显存不足](#ZH-CN_TOPIC_0000002091857297)**  

-   **[初始训练速度慢](#ZH-CN_TOPIC_0000002055976928)**  

-   **[训练中后期越来越慢](#ZH-CN_TOPIC_0000002055818628)**  

-   **[训练任务阶段性主GPU利用率为0](#ZH-CN_TOPIC_0000002091975885)**  

-   **[硬件在环异常解决方案指导](#ZH-CN_TOPIC_0000002091857301)**  

-   **[设置不同samples\_per\_gpu导致eval结果存在微小差异](#ZH-CN_TOPIC_0000002055818636)**  

## TinyML使用推荐pipeline<a name="ZH-CN_TOPIC_0000002091975881"></a>

TinyML提供几种优化模型的方法，在实际开发中，请参照[图1](#zh-cn_topic_0000001868925525_fig875815564435)所示流程进行开发，以获得更佳的模型和高效的开发过程。

**图 1**  TinyML使用推荐pipeline<a name="zh-cn_topic_0000001868925525_fig875815564435"></a>  
![](figures/TinyML使用推荐pipeline.png "TinyML使用推荐pipeline")

## 显存不足<a name="ZH-CN_TOPIC_0000002091857297"></a>

**问题描述<a name="zh-cn_topic_0000001868925517_section81721422152611"></a>**

TinyML运行时因显存不足而停止

常见报错关键字段：

-   CUDA out of memory
-   running low on memory
-   out of memory
-   Unable to find a valid cuDNN algorithm to run convolution

**问题原因<a name="zh-cn_topic_0000001868925517_section44461930132716"></a>**

-   原因1：训练服务器显存太小，在训练初期便会报显存不足；
-   原因2：显存碎片化，在训练较长一段时间后出现显存不足；
-   原因3：其他任务占用同一张卡的显存；
-   原因4：执行卷积操作时，显存不足，本质为原因1。

**解决办法<a name="zh-cn_topic_0000001868925517_section197401617193414"></a>**

-   方法1：针对原因1，适当减小[samples\_per\_gpu](#zh-cn_topic_0000001822245924_p1144mcpsimp)；
-   方法2：针对原因2，使用断点续训功能直至任务正常结束；
-   方法3：针对原因3，合理分配训练任务（如关闭同一张显卡上的其他任务），确保任务有足够的显存；
-   方法4：针对原因4，适当减小[samples\_per\_gpu](#zh-cn_topic_0000001822245924_p1144mcpsimp)。

## 初始训练速度慢<a name="ZH-CN_TOPIC_0000002055976928"></a>

**问题描述<a name="zh-cn_topic_0000001822245920_section840413371060"></a>**

TinyML运行训练任务，每轮迭代耗时较久。

**问题原因<a name="zh-cn_topic_0000001822245920_section125891455174"></a>**

训练任务整条流水线：IO数据读取，CPU数据处理，GPU推理和反传运算存在瓶颈点，导致整体训练速度慢。

**解决办法<a name="zh-cn_topic_0000001822245920_section4805122118102"></a>**

-   当任务处于稳定训练状态时，使用nvidia-smi命令查看GPU使用情况，使用htop查看CPU使用情况；
-   训练耗时瓶颈在GPU：当任务相关的GPU的利用率都稳定于95%以上，而任务相关的CPU的利用率都较低（如70%以下），则可修改[gpu\_id](#zh-cn_topic_0000001822086040_p1796mcpsimp)，适当增加GPU数；
-   训练耗时瓶颈在CPU：当任务相关的GPU的利用率较低（如70%以下），而任务相关的CPU的利用率都稳定于90%以上，如果系统可用CPU核数充足则优先适当提高[num\_workers](#zh-cn_topic_0000001822245924_p1156mcpsimp)；如果系统内存充足，还可将[cache\_images](#zh-cn_topic_0000001822245924_p1163mcpsimp)设置为True，进一步提速；
-   训练时CPU&GPU利用率都很高：说明整条训练链路都在进行高效率运作，如果此时还想提速的话，可在系统资源允许的情况下，适当同时增加GPU数量和[num\_workers](#zh-cn_topic_0000001822245924_p1156mcpsimp)，并将[cache\_images](#zh-cn_topic_0000001822245924_p1163mcpsimp)设置为True；
-   训练时CPU&GPU利用率都不高，且显存充足：说明训练资源比较丰富，如果您想加快训练速度的话，可以适当提高[samples\_per\_gpu](#zh-cn_topic_0000001822245924_p1144mcpsimp)；
-   由于评估数据相较于训练数据量比较小，在CPU核数比较吃紧的情况下，可以适当降低[test\_args](#zh-cn_topic_0000001822245924_p1107mcpsimp)的[num\_workers](#zh-cn_topic_0000001822245924_p1156mcpsimp)。

## 训练中后期越来越慢<a name="ZH-CN_TOPIC_0000002055818628"></a>

**问题描述<a name="zh-cn_topic_0000001868885733_section840413371060"></a>**

TinyML运行训练任务，训练到中后期，训练速度相较于训练初期，速度越来越慢。

**问题原因<a name="zh-cn_topic_0000001868885733_section125891455174"></a>**

训练过程中会不断申请与释放GPU显存，时间久了会出现显存碎片化，导致后续申请显存时间变久。

**解决办法<a name="zh-cn_topic_0000001868885733_section4805122118102"></a>**

停止任务，并使用[断点恢复](#zh-cn_topic_0000001822086088_p8813498594)功能续训

## 训练任务阶段性主GPU利用率为0<a name="ZH-CN_TOPIC_0000002091975885"></a>

**现象描述<a name="zh-cn_topic_0000001822086096_section840413371060"></a>**

TinyML运行训练任务，阶段性出现任务相关主GPU利用率为0，辅GPU利用率为100%。此为正常现象，不会影响任务执行。

**现象原因<a name="zh-cn_topic_0000001822086096_section125891455174"></a>**

训练过程中会阶段性对模型进行效果评估，此时有大量计算会在CPU上进行，GPU训练处于挂起状态。

## 硬件在环异常解决方案指导<a name="ZH-CN_TOPIC_0000002091857301"></a>

-   **[挂载单板失败](#ZH-CN_TOPIC_0000002055976932)**  

-   **[转换模型失败](#ZH-CN_TOPIC_0000002055818632)**  

-   **[获取latency和memory失败](#ZH-CN_TOPIC_0000002091975889)**  

-   **[获取bandwidth失败](#ZH-CN_TOPIC_0000002091857305)**  

-   **[获取power失败](#ZH-CN_TOPIC_0000002055976936)**  

### 挂载单板失败<a name="ZH-CN_TOPIC_0000002055976932"></a>

**问题描述<a name="zh-cn_topic_0000001873234693_section538910122011"></a>**

TinyML mount单板失败

常见报错关键字段：

-   Stale file handle/Permission denied
-   Permission denied
-   Resource busy

**可能的问题原因<a name="zh-cn_topic_0000001873234693_section17404124505516"></a>**

-   原因1：服务器nfs配置错误或未启动nfs服务
-   原因2：挂载的服务器目录没有读写执行权限
-   原因3：挂载的单板目录被占用
-   原因4：单板执行source /etc/profile输出异常

**解决办法<a name="zh-cn_topic_0000001873234693_section4805122118102"></a>**

-   方法1：针对原因1，配置正确的nfs或启动nfs服务，可参考网上的解决方法
-   方法2：针对原因2，更改挂载目录的读写执行权限
-   方法3：针对原因3，确保挂载的单板目录未被占用
-   方法4：针对原因4，在单板执行source /etc/profile，确保无异常输出

### 转换模型失败<a name="ZH-CN_TOPIC_0000002055818632"></a>

**问题描述<a name="zh-cn_topic_0000001873114889_section4902354793"></a>**

TinyML 转换模型失败

常见报错关键字段：

-   atc: not found
-   \[ERROR\]\[GetImageAbsolutePath\]\[439\] Not found image file

**可能的问题原因<a name="zh-cn_topic_0000001873114889_section190245414913"></a>**

-   原因1：atc环境变量配置错误或未配置atc环境变量
-   原因2：量化图片路径配置错误

**解决办法<a name="zh-cn_topic_0000001873114889_section119024541299"></a>**

-   方法1：针对原因1，通过which atc检查atc环境变量是否配置正确
-   方法2：针对原因2，配置正确的量化图片路径

### 获取latency和memory失败<a name="ZH-CN_TOPIC_0000002091975889"></a>

**问题描述<a name="zh-cn_topic_0000001826275382_section187428590203"></a>**

TinyML 获取latency和memory失败

常见报错关键字段：

-   -sh:  ./forward\_bin: not found

-   open /dev/svp\_npu err
-   error while loading shared libraries: libsvp\_acl.so

**可能的问题原因<a name="zh-cn_topic_0000001826275382_section1174295972018"></a>**

-   原因1：atc与单板不匹配或tinyml安装包与单板不匹配

-   原因2：单板ko依赖未正确加载
-   原因3：单板LD\_LIBRARY\_PATH中未包含SVP动态库依赖

**解决办法<a name="zh-cn_topic_0000001826275382_section15742135952019"></a>**

-   方法1：针对原因1，确认单板与atc或tinyml安装包匹配

-   方法2：针对原因2，正确配置单板ko依赖
-   方法3：针对原因3，正确配置单板SVP动态库依赖

### 获取bandwidth失败<a name="ZH-CN_TOPIC_0000002091857305"></a>

**问题描述<a name="zh-cn_topic_0000001826435182_section172421421366"></a>**

TinyML 获取bandwidth失败

常见报错关键字段：

-   Stale file handle
-   Msprof can not get op\_summary\_data/op\_static\_data/acl\_statistic\_data

**可能的问题原因<a name="zh-cn_topic_0000001826435182_section524214215366"></a>**

-   原因1：服务器上nfs配置中的用户映射选项配置错误
-   原因2：环境变量中存在同名的msprof路径

**解决办法<a name="zh-cn_topic_0000001826435182_section10243112193616"></a>**

-   方法1：针对原因1，将服务器上nfs配置中的选项配置为\*\(rw, sync, no\_root\_squash\)
-   方法2：针对原因2，将异常输出的msprof的路径手动添加到环境变量的最前面

### 获取power失败<a name="ZH-CN_TOPIC_0000002055976936"></a>

**问题描述<a name="zh-cn_topic_0000001873234697_section1414112423519"></a>**

TinyML 获取power失败

常见报错关键字段：

Error writing to the file.

**可能的问题原因<a name="zh-cn_topic_0000001873234697_section41442473520"></a>**

原因1：无法读取i2c的基地址或i2c的器件地址

**解决办法<a name="zh-cn_topic_0000001873234697_section1215162473518"></a>**

方法1：针对原因1，确保单板有i2c的基地址或i2c的器件地址

## 设置不同samples\_per\_gpu导致eval结果存在微小差异<a name="ZH-CN_TOPIC_0000002055818636"></a>

**问题描述<a name="zh-cn_topic_0000001840797388_section1414112423519"></a>**

使用eval模式对模型进行评估时，设置不同samples\_per\_gpu，模型评估的结果存在微小差异。

**问题原因<a name="zh-cn_topic_0000001840797388_section41442473520"></a>**

在底层CUDA实现的卷积中，卷积计算的算法选择，对于batch\_size、HW不同会选择不同的计算方法以实现高速率，因此会存在一定的计算结果差异。

