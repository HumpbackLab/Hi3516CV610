---
docs-build.title: Hi35xxVxxx 安全启动使用指南
---

# 前言<a name="ZH-CN_TOPIC_0000001834374449"></a>

**概述<a name="section931mcpsimp"></a>**

本文档主要是指导使用本安全启动方案的相关人员了解整个安全方案的流程，再通过一定的操作步骤和方法来使用本安全启动方案。主要介绍本安全启动的规格和特性，包括安全启动基本流程和key的层级结构与验签逻辑，及其整个安全启动方案的使用。

>![](public_sys-resources/icon-note.gif) **说明：** 
>以下描述以Hi3516CV610为例，如无特殊说明，Hi3516CV608的描述与Hi3516CV610一致。

**产品版本<a name="section934mcpsimp"></a>**

与本文档相对应的产品版本如下。

<a name="table937mcpsimp"></a>
<table><thead align="left"><tr id="row942mcpsimp"><th class="cellrowborder" valign="top" width="32%" id="mcps1.1.3.1.1"><p id="p944mcpsimp"><a name="p944mcpsimp"></a><a name="p944mcpsimp"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="68%" id="mcps1.1.3.1.2"><p id="p946mcpsimp"><a name="p946mcpsimp"></a><a name="p946mcpsimp"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row4900133464819"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row1468573891013"><td class="cellrowborder" valign="top" width="32%" headers="mcps1.1.3.1.1 "><p id="p2685183831010"><a name="p2685183831010"></a><a name="p2685183831010"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="68%" headers="mcps1.1.3.1.2 "><p id="p1668512382100"><a name="p1668512382100"></a><a name="p1668512382100"></a>V610</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section953mcpsimp"></a>**

本文档（本指南）主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师

**符号约定<a name="section959mcpsimp"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table962mcpsimp"></a>
<table><thead align="left"><tr id="row967mcpsimp"><th class="cellrowborder" valign="top" width="21%" id="mcps1.1.3.1.1"><p id="p969mcpsimp"><a name="p969mcpsimp"></a><a name="p969mcpsimp"></a><strong id="b970mcpsimp"><a name="b970mcpsimp"></a><a name="b970mcpsimp"></a>符号</strong></p>
</th>
<th class="cellrowborder" valign="top" width="79%" id="mcps1.1.3.1.2"><p id="p972mcpsimp"><a name="p972mcpsimp"></a><a name="p972mcpsimp"></a><strong id="b973mcpsimp"><a name="b973mcpsimp"></a><a name="b973mcpsimp"></a>说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row975mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p977mcpsimp"><a name="p977mcpsimp"></a><a name="p977mcpsimp"></a><a name="image258"></a><a name="image258"></a><span><img id="image258" src="figures/zh-cn_image_0000001787694898.png" height="23.94" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p979mcpsimp"><a name="p979mcpsimp"></a><a name="p979mcpsimp"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row980mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p982mcpsimp"><a name="p982mcpsimp"></a><a name="p982mcpsimp"></a><a name="image259"></a><a name="image259"></a><span><img id="image259" src="figures/zh-cn_image_0000001787535270.png" height="23.94" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p984mcpsimp"><a name="p984mcpsimp"></a><a name="p984mcpsimp"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row985mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p987mcpsimp"><a name="p987mcpsimp"></a><a name="p987mcpsimp"></a><a name="image260"></a><a name="image260"></a><span><img id="image260" src="figures/zh-cn_image_0000001834294465.png" height="23.94" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p989mcpsimp"><a name="p989mcpsimp"></a><a name="p989mcpsimp"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row990mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p992mcpsimp"><a name="p992mcpsimp"></a><a name="p992mcpsimp"></a><a name="image261"></a><a name="image261"></a><span><img id="image261" src="figures/zh-cn_image_0000001787535266.png" height="23.94" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p994mcpsimp"><a name="p994mcpsimp"></a><a name="p994mcpsimp"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p995mcpsimp"><a name="p995mcpsimp"></a><a name="p995mcpsimp"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row996mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.3.1.1 "><p class="msonormal" id="p998mcpsimp"><a name="p998mcpsimp"></a><a name="p998mcpsimp"></a><a name="image262"></a><a name="image262"></a><span><img id="image262" src="figures/zh-cn_image_0000001834374513.png" height="23.94" width="67.83"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79%" headers="mcps1.1.3.1.2 "><p id="p1000mcpsimp"><a name="p1000mcpsimp"></a><a name="p1000mcpsimp"></a>对正文中重点信息的补充说明。</p>
<p id="p1001mcpsimp"><a name="p1001mcpsimp"></a><a name="p1001mcpsimp"></a>“说明”不是安全警示信息，不涉及人身、设备及环境伤害信息。</p>
</td>
</tr>
</tbody>
</table>

**修改记录<a name="section1002mcpsimp"></a>**

<a name="table1004mcpsimp"></a>
<table><thead align="left"><tr id="row1010mcpsimp"><th class="cellrowborder" valign="top" width="20.669999999999998%" id="mcps1.1.4.1.1"><p id="p1012mcpsimp"><a name="p1012mcpsimp"></a><a name="p1012mcpsimp"></a><strong id="b1013mcpsimp"><a name="b1013mcpsimp"></a><a name="b1013mcpsimp"></a>文档版本</strong></p>
</th>
<th class="cellrowborder" valign="top" width="19.52%" id="mcps1.1.4.1.2"><p id="p1015mcpsimp"><a name="p1015mcpsimp"></a><a name="p1015mcpsimp"></a><strong id="b1016mcpsimp"><a name="b1016mcpsimp"></a><a name="b1016mcpsimp"></a>发布日期</strong></p>
</th>
<th class="cellrowborder" valign="top" width="59.809999999999995%" id="mcps1.1.4.1.3"><p id="p1018mcpsimp"><a name="p1018mcpsimp"></a><a name="p1018mcpsimp"></a><strong id="b1019mcpsimp"><a name="b1019mcpsimp"></a><a name="b1019mcpsimp"></a>修改说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1021mcpsimp"><td class="cellrowborder" valign="top" width="20.669999999999998%" headers="mcps1.1.4.1.1 "><p id="p1023mcpsimp"><a name="p1023mcpsimp"></a><a name="p1023mcpsimp"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="19.52%" headers="mcps1.1.4.1.2 "><p id="p1025mcpsimp"><a name="p1025mcpsimp"></a><a name="p1025mcpsimp"></a>2026-06-30</p>
</td>
<td class="cellrowborder" valign="top" width="59.809999999999995%" headers="mcps1.1.4.1.3 "><p id="p1027mcpsimp"><a name="p1027mcpsimp"></a><a name="p1027mcpsimp"></a>第1次临时版本发布。</p>
</td>
</tr>
</tbody>
</table>

# 启动特性<a name="ZH-CN_TOPIC_0000001834374477"></a>

-   **[安全特性](#ZH-CN_TOPIC_0000001834374437)**  

-   **[启动阶段Flash提频](#ZH-CN_TOPIC_0000001834294381)**  

-   **[安全boot镜像备份](#ZH-CN_TOPIC_0000001834294437)**  

-   **[多boot表格](#ZH-CN_TOPIC_0000001834294421)**  

## 安全特性<a name="ZH-CN_TOPIC_0000001834374437"></a>

-   **[芯片内置OTP资源](#ZH-CN_TOPIC_0000001834294417)**  

-   **[内置密钥管理模块](#ZH-CN_TOPIC_0000001834294405)**  

-   **[镜像验签](#ZH-CN_TOPIC_0000001787535134)**  

-   **[镜像加密](#ZH-CN_TOPIC_0000001834374457)**  

-   **[版本防回滚](#ZH-CN_TOPIC_0000001834294337)**  

-   **[镜像结构统一](#ZH-CN_TOPIC_0000001787694842)**  

-   **[安全模拟](#ZH-CN_TOPIC_0000001834374473)**  

-   **[支持TEE OS安全内核](#ZH-CN_TOPIC_0000001787694858)**  

### 芯片内置OTP资源<a name="ZH-CN_TOPIC_0000001834294417"></a>

OTP是一种特殊的非易失性存储器，允许编程一次，数据永久有效。利用OTP一次性编程的物理特性保存一些不可逆控制开关、硬件根密钥等。其中，密钥区域提供多个对称根密钥Slot，用于存储多个对称根密钥。密钥区域只能一次烧写，自动锁定，且不可回读。状态控制区域和用户自定义区域，可多次烧写，对应比特位只能由0编程为1，已经为1的比特不可更新；如果需要一次烧写后，其内容不可更改，则可在数据写入后，锁定该区域。版本控制区域可多次烧写，所有比特只能由0写为1，不可逆，也不可锁定。

### 内置密钥管理模块<a name="ZH-CN_TOPIC_0000001834294405"></a>

对于已经烧写进OTP的每一个对称根密钥，密钥管理模块会根据相应的外部输入（密钥派生材料），进行多级派生，生成对应的工作密钥，并将工作密钥直接送到加解密引擎，实现对最终的数据进行加解密运算。整个密钥派生过程都在硬件逻辑内部完成，根密钥、密钥保护密钥、工作密钥都不会在内存中出现，也不能通过软件读取，提升了密钥的安全性。

### 镜像验签<a name="ZH-CN_TOPIC_0000001787535134"></a>

使用密码学工具保证Flash中的镜像不被篡改。

### 镜像加密<a name="ZH-CN_TOPIC_0000001834374457"></a>

镜像加密保存在 Flash 中，运行时在板端解密。

### 版本防回滚<a name="ZH-CN_TOPIC_0000001834294337"></a>

芯片OTP中预留版本控制区域，以便安全启动、安全升级中，实现版本防回滚控制，防止攻击者利用某个有缺陷的历史版本，回退替换新版本对设备进行攻击。

### 镜像结构统一<a name="ZH-CN_TOPIC_0000001787694842"></a>

安全启动和非安全启动镜像结构统一，适用于产线烧写场景。在没有镜像加密的情况下，可以直接烧写安全镜像到没有烧写 OTP 的裸设备并通过非安全启动流程启动。烧写安全 OTP 后通过安全流程启动。

安全启动涉及较多的密钥和签名，需要附加在最终镜像中。为避免镜像制作和使用过程因多个版本而引入的各种问题，降低使用难度，本启动方案将安全启动、非安全启动的所使用的镜像统一为一种格式。在SoC不使能安全启动的情况下，非加密的安全启动镜像（带有对应的公钥和签名），仍可正常启动。

### 安全模拟<a name="ZH-CN_TOPIC_0000001834374473"></a>

安全模拟功能仅适用于OEM安全启动调试阶段，防止误烧 OTP 造成芯片不可用。

安全模拟包括两部分功能：一方面是对镜像验签模拟，另一方面是对镜像加解密模拟。

安全验签模拟功能表示仅通过 Flash 镜像中的标识决定是否使能校验。不需要烧写校验使能 OTP，只需烧写校验所需的根公钥Hash。一旦发现 OTP 误烧，安全校验不通过，可以通过重烧非安镜像启动设备。

安全加解密模拟功能表示仅通过 Flash 镜像中的标识决定是否使能加解密。不需要烧写解密使能 OTP，只需烧写校验所需的root key，便可以对镜像加解密进行模拟。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>只有No TEE安全模拟的SoC可以通过重烧非安镜像启动设备。

### 支持TEE OS安全内核<a name="ZH-CN_TOPIC_0000001787694858"></a>

安全启动方案支持从硬件-\>可信根-\>BOOTROM-\>SecureBootloader\(GSL\)-\>TEE OS以及REE侧各部分的可信校验，即TEE信任链和REE信任链分离。

## 启动阶段Flash提频<a name="ZH-CN_TOPIC_0000001834294381"></a>

加速启动镜像读写，提高启动速度。启动阶段 Flash 接口时钟频率可选。

## 安全boot镜像备份<a name="ZH-CN_TOPIC_0000001834294437"></a>

在安全启动场景下，支持烧写一个备份 Boot Image。当主 Boot Image 校验失败，引导程序会从启动介质搜寻可用的备份 Boot Image，并引导启动。

## 多boot表格<a name="ZH-CN_TOPIC_0000001834294421"></a>

支持在镜像中配置多个boot表格，通过修改 GSL 代码中多表格函数钩子，实现一个镜像可适配多种板型。

# 启动方案<a name="ZH-CN_TOPIC_0000001834374369"></a>

-   **[非安全启动](#ZH-CN_TOPIC_0000001787535206)**  

-   **[安全启动](#ZH-CN_TOPIC_0000001787694758)**  

## 非安全启动<a name="ZH-CN_TOPIC_0000001787535206"></a>

**图 1**  非安全启动流程<a name="fig181891124184413"></a>  
![](figures/非安全启动流程.png "非安全启动流程")

非安全启动，也就是没有验签的启动过程。芯片上电后 GSL 作为一级 bootloader 负责初始化 DDR 并加载 U-Boot。U-Boot 通过命令行加载 Kernel。非安全启动的总体流程如[图1](#fig181891124184413)所示。

## 安全启动<a name="ZH-CN_TOPIC_0000001787694758"></a>

**图 1**  安全启动流程<a name="fig164779215384"></a>  
![](figures/安全启动流程.png "安全启动流程")

安全启动与非安全启动相比多了对 GSL、U-Boot 的验签过程。在有 TEE 的情况下, 由 GSL 对 TEE OS 进行验签。

GSL 的验签由固化在 SoC 里的 BootRom 负责。U-Boot, TEE OS 的验签由 GSL 负责。验签失败则 SoC复位，保证 SoC 不会运行恶意镜像。

使能 TEE 的场景下，GSL 和 TEE OS 都运行在 TEE 环境下。TEE OS 由 GSL 启动，启动完成后，设备回到 U-Boot 环境验签并启动 Linux。

# 镜像验签与加密<a name="ZH-CN_TOPIC_0000001834374441"></a>

本节中介绍了以下内容：

-   介绍镜像的验签与加解密原理。
-   验签信任链。描述了如何通过 OTP 如何保证镜像不被篡改。
-   密钥派生关系与加解密。根密钥如何派生出各个工作密钥，并用工作密钥解密镜像。

本节中会尽量使用密码学中的概念来描述启动方案中的安全机制。

-   **[镜像验签](#ZH-CN_TOPIC_0000001787535226)**  

-   **[加解密](#ZH-CN_TOPIC_0000001787694822)**  

## 镜像验签<a name="ZH-CN_TOPIC_0000001787535226"></a>

安全方案中的验签方法结合了非对称验签与哈希机制。

[图1](#fig114211656144819)展示了通用验签流，对每一个需要验签的 Code 区都会经过如下的验签链。其中根公钥校验章节和外部公钥对镜像校验章节展示了校验的手段。

**图 1**  通用验签流<a name="fig114211656144819"></a>  
![](figures/通用验签流.png "通用验签流")

-   **[根公钥校验](#ZH-CN_TOPIC_0000001787694814)**  

-   **[外部公钥对镜像校验](#ZH-CN_TOPIC_0000001787694810)**  

-   **[验签链与验签中的角色](#ZH-CN_TOPIC_0000001834374409)**  

-   **[版本防回滚](#ZH-CN_TOPIC_0000001787694866)**  

### 根公钥校验<a name="ZH-CN_TOPIC_0000001787694814"></a>

通过在板端计算根公钥的Hash值和OTP 中的值比较实现校验。Hash 算法可通过 OTP 选择为 SHA256 。

### 外部公钥对镜像校验<a name="ZH-CN_TOPIC_0000001787694810"></a>

外部公钥对 Code 区的校验相对复杂。镜像布局和验签关系见[图1](#fig4814135424819)。需要通过根公钥-\>Key Area-\>Code Info-\>Code这一验签链实现完整的镜像验签。

外部公钥保存在 Key Area里。对 Key Area的验签需要通过根公钥或者已经被校验过的上一级外部公钥实现验签。Key Area 中包含了上一级公私钥对的签名。

外部公钥被验签完成后，使用外部公钥对 Code Info验签。外部公钥的签名被保存在 Code Info 区。

Code Info 中保存了 Code 的 Hash 值，通过比较镜像Code区的 Hash 值和保存在 Code Info 中的 Hash 值可以确保镜像没有被篡改。

**图 1**  验签时通用的镜像结构<a name="fig4814135424819"></a>  
![](figures/验签时通用的镜像结构.png "验签时通用的镜像结构")

### 验签链与验签中的角色<a name="ZH-CN_TOPIC_0000001834374409"></a>

[图1](#fig18662539160)中展示了完整的验签关系。上级公钥经过验签后再去验签下一级。整个验签的过程发生在已经被验签过的 Code 中。

**图 1**  公钥验签链<a name="fig18662539160"></a>  
![](figures/公钥验签链.png "公钥验签链")

>![](public_sys-resources/icon-note.gif) **说明：** 
>[图1](#fig18662539160)三种颜色分别表示三种角色的验签链。
>-   红色表示 TEE Owner 的验签链。
>-   黑色表示 REE Owner 的验签链。
>-   蓝色表示 SoC  vendor 的验签链。
>-   在 Non-TEE 时 gsl\_external\_public\_key 被 ree\_root\_pub\_key 验签，用虚线表示。

验签关系中定义了三种角色：

-   TEE Owner，REE Owner。TEE Owner 是 GSL，TEE OS 和 TA 的属主；
-   REE Owner 是 U-Boot，Linux，RootFS 的属主，当 Non-TEE 时 GSL 也属于 REE。

其中 TEE Owner 和 REE Owner 必须是 OEM。不能有 TEE 验签而 REE 不验签的情况。

本节中所描述的公私钥由以上三种角色派生，并在启动流程中被三种角色所持有的 Hash 或公钥验签。其中公钥用于镜像的验签，保存在镜像中，为公开信息。

需要注意，GSL 在 Non-TEE 时属于 REE，在使能 TEE 时属于 TEE。

-   在 Non-TEE 时 gsl\_external\_public\_key 被 ree\_root\_pub\_key 验签；
-   TEE 时 gsl\_external\_public\_key 被 tee\_root\_pub\_key 验签。

[表1](#table183mcpsimp)列出了安全启动所需的公钥。

**表 1**  验签公钥表

<a name="table183mcpsimp"></a>
<table><thead align="left"><tr id="row191mcpsimp"><th class="cellrowborder" valign="top" width="23.74237423742374%" id="mcps1.2.6.1.1"><p id="p193mcpsimp"><a name="p193mcpsimp"></a><a name="p193mcpsimp"></a>名称</p>
</th>
<th class="cellrowborder" valign="top" width="9.83098309830983%" id="mcps1.2.6.1.2"><p id="p195mcpsimp"><a name="p195mcpsimp"></a><a name="p195mcpsimp"></a>属主</p>
</th>
<th class="cellrowborder" valign="top" width="22.842284228422837%" id="mcps1.2.6.1.3"><p id="p197mcpsimp"><a name="p197mcpsimp"></a><a name="p197mcpsimp"></a>验签链上级</p>
</th>
<th class="cellrowborder" valign="top" width="25.762576257625756%" id="mcps1.2.6.1.4"><p id="p199mcpsimp"><a name="p199mcpsimp"></a><a name="p199mcpsimp"></a>验签链下级</p>
</th>
<th class="cellrowborder" valign="top" width="17.82178217821782%" id="mcps1.2.6.1.5"><p id="p201mcpsimp"><a name="p201mcpsimp"></a><a name="p201mcpsimp"></a>位置</p>
</th>
</tr>
</thead>
<tbody><tr id="row202mcpsimp"><td class="cellrowborder" valign="top" width="23.74237423742374%" headers="mcps1.2.6.1.1 "><p id="p204mcpsimp"><a name="p204mcpsimp"></a><a name="p204mcpsimp"></a>tee_hash_flash_root_key</p>
</td>
<td class="cellrowborder" valign="top" width="9.83098309830983%" headers="mcps1.2.6.1.2 "><p id="p206mcpsimp"><a name="p206mcpsimp"></a><a name="p206mcpsimp"></a>TEE</p>
</td>
<td class="cellrowborder" valign="top" width="22.842284228422837%" headers="mcps1.2.6.1.3 "><p id="p208mcpsimp"><a name="p208mcpsimp"></a><a name="p208mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="25.762576257625756%" headers="mcps1.2.6.1.4 "><p id="p210mcpsimp"><a name="p210mcpsimp"></a><a name="p210mcpsimp"></a>tee_root_pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.2.6.1.5 "><p id="p212mcpsimp"><a name="p212mcpsimp"></a><a name="p212mcpsimp"></a>OTP</p>
</td>
</tr>
<tr id="row213mcpsimp"><td class="cellrowborder" valign="top" width="23.74237423742374%" headers="mcps1.2.6.1.1 "><p id="p215mcpsimp"><a name="p215mcpsimp"></a><a name="p215mcpsimp"></a>ree_hash_flash_root_key</p>
</td>
<td class="cellrowborder" valign="top" width="9.83098309830983%" headers="mcps1.2.6.1.2 "><p id="p217mcpsimp"><a name="p217mcpsimp"></a><a name="p217mcpsimp"></a>REE</p>
</td>
<td class="cellrowborder" valign="top" width="22.842284228422837%" headers="mcps1.2.6.1.3 "><p id="p219mcpsimp"><a name="p219mcpsimp"></a><a name="p219mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="25.762576257625756%" headers="mcps1.2.6.1.4 "><p id="p221mcpsimp"><a name="p221mcpsimp"></a><a name="p221mcpsimp"></a>ree_root_pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.2.6.1.5 "><p id="p223mcpsimp"><a name="p223mcpsimp"></a><a name="p223mcpsimp"></a>OTP</p>
</td>
</tr>
<tr id="row224mcpsimp"><td class="cellrowborder" valign="top" width="23.74237423742374%" headers="mcps1.2.6.1.1 "><p id="p226mcpsimp"><a name="p226mcpsimp"></a><a name="p226mcpsimp"></a>soc_hash_flash_root_key</p>
</td>
<td class="cellrowborder" valign="top" width="9.83098309830983%" headers="mcps1.2.6.1.2 "><p id="p228mcpsimp"><a name="p228mcpsimp"></a><a name="p228mcpsimp"></a>SoC Vendor</p>
</td>
<td class="cellrowborder" valign="top" width="22.842284228422837%" headers="mcps1.2.6.1.3 "><p id="p230mcpsimp"><a name="p230mcpsimp"></a><a name="p230mcpsimp"></a>-</p>
</td>
<td class="cellrowborder" valign="top" width="25.762576257625756%" headers="mcps1.2.6.1.4 "><p id="p31764496593"><a name="p31764496593"></a><a name="p31764496593"></a>tee_root_pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.2.6.1.5 "><p id="p234mcpsimp"><a name="p234mcpsimp"></a><a name="p234mcpsimp"></a>OTP</p>
</td>
</tr>
<tr id="row235mcpsimp"><td class="cellrowborder" valign="top" width="23.74237423742374%" headers="mcps1.2.6.1.1 "><p id="p237mcpsimp"><a name="p237mcpsimp"></a><a name="p237mcpsimp"></a>tee_root_pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="9.83098309830983%" headers="mcps1.2.6.1.2 "><p id="p239mcpsimp"><a name="p239mcpsimp"></a><a name="p239mcpsimp"></a>TEE</p>
</td>
<td class="cellrowborder" valign="top" width="22.842284228422837%" headers="mcps1.2.6.1.3 "><p id="p241mcpsimp"><a name="p241mcpsimp"></a><a name="p241mcpsimp"></a>tee_hash_flash_root_key</p>
</td>
<td class="cellrowborder" valign="top" width="25.762576257625756%" headers="mcps1.2.6.1.4 "><p id="p243mcpsimp"><a name="p243mcpsimp"></a><a name="p243mcpsimp"></a>gsl_external_public_key(TEE)</p>
</td>
<td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.2.6.1.5 "><p id="p245mcpsimp"><a name="p245mcpsimp"></a><a name="p245mcpsimp"></a>boot_image.bin</p>
</td>
</tr>
<tr id="row246mcpsimp"><td class="cellrowborder" valign="top" width="23.74237423742374%" headers="mcps1.2.6.1.1 "><p id="p248mcpsimp"><a name="p248mcpsimp"></a><a name="p248mcpsimp"></a>ree_root_pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="9.83098309830983%" headers="mcps1.2.6.1.2 "><p id="p250mcpsimp"><a name="p250mcpsimp"></a><a name="p250mcpsimp"></a>REE</p>
</td>
<td class="cellrowborder" valign="top" width="22.842284228422837%" headers="mcps1.2.6.1.3 "><p id="p252mcpsimp"><a name="p252mcpsimp"></a><a name="p252mcpsimp"></a>ree_hash_flash_root_key</p>
</td>
<td class="cellrowborder" valign="top" width="25.762576257625756%" headers="mcps1.2.6.1.4 "><p id="p254mcpsimp"><a name="p254mcpsimp"></a><a name="p254mcpsimp"></a>uboot_external_public_key,</p>
<p id="p9581141122713"><a name="p9581141122713"></a><a name="p9581141122713"></a>gsl_external_public_key(Non-TEE)</p>
</td>
<td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.2.6.1.5 "><p id="p256mcpsimp"><a name="p256mcpsimp"></a><a name="p256mcpsimp"></a>boot_image.bin</p>
</td>
</tr>
<tr id="row268mcpsimp"><td class="cellrowborder" valign="top" width="23.74237423742374%" headers="mcps1.2.6.1.1 "><p id="p270mcpsimp"><a name="p270mcpsimp"></a><a name="p270mcpsimp"></a>gsl_external_public_key</p>
</td>
<td class="cellrowborder" valign="top" width="9.83098309830983%" headers="mcps1.2.6.1.2 "><p id="p272mcpsimp"><a name="p272mcpsimp"></a><a name="p272mcpsimp"></a>TEE</p>
</td>
<td class="cellrowborder" valign="top" width="22.842284228422837%" headers="mcps1.2.6.1.3 "><p id="p274mcpsimp"><a name="p274mcpsimp"></a><a name="p274mcpsimp"></a>tee_root_pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="25.762576257625756%" headers="mcps1.2.6.1.4 "><p id="p276mcpsimp"><a name="p276mcpsimp"></a><a name="p276mcpsimp"></a>GSL</p>
<p id="p277mcpsimp"><a name="p277mcpsimp"></a><a name="p277mcpsimp"></a>teeos_external_public_key</p>
</td>
<td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.2.6.1.5 "><p id="p279mcpsimp"><a name="p279mcpsimp"></a><a name="p279mcpsimp"></a>boot_image.bin</p>
</td>
</tr>
<tr id="row295mcpsimp"><td class="cellrowborder" valign="top" width="23.74237423742374%" headers="mcps1.2.6.1.1 "><p id="p297mcpsimp"><a name="p297mcpsimp"></a><a name="p297mcpsimp"></a>uboot_external_public_key</p>
</td>
<td class="cellrowborder" valign="top" width="9.83098309830983%" headers="mcps1.2.6.1.2 "><p id="p299mcpsimp"><a name="p299mcpsimp"></a><a name="p299mcpsimp"></a>REE</p>
</td>
<td class="cellrowborder" valign="top" width="22.842284228422837%" headers="mcps1.2.6.1.3 "><p id="p301mcpsimp"><a name="p301mcpsimp"></a><a name="p301mcpsimp"></a>ree_root_pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="25.762576257625756%" headers="mcps1.2.6.1.4 "><p id="p303mcpsimp"><a name="p303mcpsimp"></a><a name="p303mcpsimp"></a>U-Boot</p>
</td>
<td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.2.6.1.5 "><p id="p305mcpsimp"><a name="p305mcpsimp"></a><a name="p305mcpsimp"></a>boot_image.bin</p>
</td>
</tr>
<tr id="row306mcpsimp"><td class="cellrowborder" valign="top" width="23.74237423742374%" headers="mcps1.2.6.1.1 "><p id="p308mcpsimp"><a name="p308mcpsimp"></a><a name="p308mcpsimp"></a>teeos_external_public_key</p>
</td>
<td class="cellrowborder" valign="top" width="9.83098309830983%" headers="mcps1.2.6.1.2 "><p id="p310mcpsimp"><a name="p310mcpsimp"></a><a name="p310mcpsimp"></a>TEE</p>
</td>
<td class="cellrowborder" valign="top" width="22.842284228422837%" headers="mcps1.2.6.1.3 "><p id="p312mcpsimp"><a name="p312mcpsimp"></a><a name="p312mcpsimp"></a>gsl_external_public_key</p>
</td>
<td class="cellrowborder" valign="top" width="25.762576257625756%" headers="mcps1.2.6.1.4 "><p id="p315mcpsimp"><a name="p315mcpsimp"></a><a name="p315mcpsimp"></a>TEE OS</p>
</td>
<td class="cellrowborder" valign="top" width="17.82178217821782%" headers="mcps1.2.6.1.5 "><p id="p317mcpsimp"><a name="p317mcpsimp"></a><a name="p317mcpsimp"></a>tee_image.bin</p>
</td>
</tr>
</tbody>
</table>

公私钥对可使用 RSA3072 或 SM2 算法。

openssl 生成国密（SM2）公私钥对命令示例。

私钥生成：

```
openssl genpkey -algorithm EC -pkeyopt ec_paramgen_curve:sm2 -out priv_key_file.pem
```

公钥生成：

```
openssl ec -in priv_key_file.pem -pubout -out pub_key_file.pem
```

openssl 生成 RSA 公私钥对命令示例。

私钥生成：

```
openssl genrsa -f4 -out priv_key_file.pem 3072
```

公钥生成：

```
openssl rsa -in priv_key_file.pem -pubout -out pub_key_file.pem
```

### 版本防回滚<a name="ZH-CN_TOPIC_0000001787694866"></a>

在验签过程中，会将签名后的镜像中 version 字段和 otp 中的值比较。防止使用有风险的老版本镜像实现恶意攻击。

校验条件： version\_ext & mask\_version\_ext 中高位的个数大于等于 otp\_ver & mask\_version\_ext 中高位的个数。

有些镜像中 key 区和 info 区中有各自的 version 字段，但是都是和同一个 otp 比较。可以通过 key 区的 version mask 把 otp 划分出 key 区校验位域与 info 区校验位域。

例如：

某一 otp 中的 version 占用 8 bit。高 4 bit 分给 key 区的 version，低 4 bit 分给 info 区的 version。

则 key 区 version mask 应该配成 0b11110000。key 区的 version 按照 0b00010000，0b00110000，0b01110000，0b11110000 递增。

info 区的 version mask 应该配成 0b00001111。info 区的 version 按照 0b00000001，0b00000011，0b00000111，0b00001111 递增。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>1、tee code info的版本防回滚检查方式比较特殊，它的version\_ext无需和掩码mask\_version\_ext进行与运算，而是直接给定自然数。如：tee code info区的version\_ext给定0x10（自然数为16）
>2、tee key area和tee code info的版本防回滚检查共用了一个64bit的otp\_ver，当tee key area的掩码mask\_version\_ext 决定用多少个bit后，剩下的bit均可供tee code info使用。
>3、tee key area的version\_ext不能超出32bit。

## 加解密<a name="ZH-CN_TOPIC_0000001787694822"></a>

用于镜像加解密的算法可选为AES。

考虑到实际业务中存在多种加解密场景，出于安全性考虑不同加解密场景会使用不同的密钥。SoC 中提供了一种，只烧写一个 OTP 并生成不同的加解密密钥的方式。实际用于加解密的密钥一般称其为工作密钥，由芯片内部的 KM 模块生成。

**图 1**  KM模块工作机制<a name="fig139144207548"></a>  
![](figures/KM模块工作机制.png "KM模块工作机制")

镜像制作工具在 PC 端模拟了工作密钥生成过程，并在 PC 端进行加密。镜像解密场景下加扰后的根密钥特指 Obfu\_MRK1。

密钥派生材料和加密后的密钥都是存储在镜像里的字段，是公开信息。影响工作密钥的值，但是不影响工作密钥的安全性。

KM 模块生成工作密钥后会直接在硬件中送给 SPACC 模块，软件不可读。SPACC 收到工作密钥后应用 AES 解密算法对镜像解密。

# 启动镜像制作及烧写<a name="ZH-CN_TOPIC_0000001834294325"></a>

本章介绍了Hi35xxVxx镜像制作步骤、OTP烧写步骤、镜像烧写方法，以及给出了环境变量配置参考值。

本节中所描述的启动镜像包含了，Boot 镜像和 TEE OS 镜像。

-   [启动镜像制作流程](#ZH-CN_TOPIC_0000001787694838)中简要介绍了启动镜像的制作流程，并描述了启动镜像制作过程中的组件及用途。
-   [整编生成启动镜像](#ZH-CN_TOPIC_0000001787694798)中介绍了一种简化的整编生成 TEE 安全启动镜像与非安全启动镜像的方式。
-   [生成输入镜像](#ZH-CN_TOPIC_0000001787535130)介绍了镜像生成过程中所用到的输入镜像及生成方式。
-   [镜像制作工具image\_tool](#ZH-CN_TOPIC_0000001787535222)介绍了镜像制作工具的使用方法。其中包含如何使用默认的配置项和快速镜像构建脚本生成启动镜像。
-   [镜像烧写与环境变量配置](#ZH-CN_TOPIC_0000001787535142)介绍了镜像烧写与环境变量配置。

建议先阅读[启动镜像制作流程](#ZH-CN_TOPIC_0000001787694838)后选择性阅读其他章节。如果想使用默认配置快速生成非加密的安全和非安全启动镜像可以直接阅读[生成输入镜像](#ZH-CN_TOPIC_0000001787535130)、[镜像烧写与环境变量配置](#ZH-CN_TOPIC_0000001787535142)。关于本节中提及的 OTP 烧写请参考  [OTP烧写](#ZH-CN_TOPIC_0000001834374481)章节。

-   **[启动镜像制作流程](#ZH-CN_TOPIC_0000001787694838)**  

-   **[整编生成启动镜像](#ZH-CN_TOPIC_0000001787694798)**  

-   **[生成输入镜像](#ZH-CN_TOPIC_0000001787535130)**  

-   **[镜像制作工具image\_tool](#ZH-CN_TOPIC_0000001787535222)**  

-   **[镜像烧写与环境变量配置](#ZH-CN_TOPIC_0000001787535142)**  

## 启动镜像制作流程<a name="ZH-CN_TOPIC_0000001787694838"></a>

快速启动方案的镜像制作方法与传统的启动方案相同；若要制作非安全启动、安全启动和TEE安全启动的启动镜像，则需要借助“image\_tool”镜像制作脚本。本节将阐述Hi35xxVxx各启动方案的镜像制作步骤。

**图 1**  启动镜像制作流程<a name="fig8448145045618"></a>  
![](figures/启动镜像制作流程.png "启动镜像制作流程")

启动镜像制作总体流程如[图1](#fig8448145045618)所示。黄底色字体表示需要客户参与或执行的动作。其中并非所有过程都需要考虑。

-   **[非安全启动](#ZH-CN_TOPIC_0000001787535242)**  

-   **[安全启动](#ZH-CN_TOPIC_0000001787694818)**  

-   **[镜像制作工具生成的启动镜像](#ZH-CN_TOPIC_0000001834374401)**  

-   **[原始镜像](#ZH-CN_TOPIC_0000001834294365)**  

-   **[验签公私钥](#ZH-CN_TOPIC_0000001834294441)**  

-   **[根密钥](#ZH-CN_TOPIC_0000001834294393)**  

-   **[密钥派生材料](#ZH-CN_TOPIC_0000001787535218)**  

-   **[KM 模块](#ZH-CN_TOPIC_0000001834374373)**  

-   **[SPACC 模块](#ZH-CN_TOPIC_0000001834294385)**  

### 非安全启动<a name="ZH-CN_TOPIC_0000001787535242"></a>

对于非安全启动。用户只需关注[图1](#fig8448145045618)中：

-   第 1 步“生成原始镜像”；
-   第 5 步“生成启动镜像”；
-   第 9 步“烧写镜像”。

### 安全启动<a name="ZH-CN_TOPIC_0000001787694818"></a>

对于有验签的安全启动，除非安全启动中的步骤外，需要注意[图1](#fig8448145045618)中：

-   第 1 步“生成原始镜像”；
-   **第 2 步，生成公私钥对；**
-   第 5 步“生成启动镜像”；
-   **第 8 步，烧录公钥哈希到 OTP。其中的烧录脚本由镜像制作工具在生成镜像的同时生成；**
-   第 9 步“烧写镜像”。

对于有加密的安全启动镜像需关注[图1](#fig8448145045618)中：

-   第 1 步“生成原始镜像”；
-   第 2 步，生成公私钥对；
-   **第 3 步，生成根密钥；**
-   **第 4 步，生成密钥派生材料；**
-   第 5 步“生成启动镜像”；
-   **第 7 步，烧录根密钥；**
-   第 8 步，烧录公钥哈希到 OTP。其中的烧录脚本由镜像制作工具在生成镜像的同时生成；
-   第 9 步“烧写镜像”。

**建议：镜像加密必须做验签，否则可能会存在网络安全风险。**

### 镜像制作工具生成的启动镜像<a name="ZH-CN_TOPIC_0000001834374401"></a>

不同场景下镜像制作工具需要生成的启动镜像不同。

-   **[生成的 Non-TEE 启动镜像](#ZH-CN_TOPIC_0000001787535174)**  

-   **[生成的 TEE 安全启动镜像](#ZH-CN_TOPIC_0000001834294357)**  

#### 生成的 Non-TEE 启动镜像<a name="ZH-CN_TOPIC_0000001787535174"></a>

boot\_image.bin 是 GSL 和 U-Boot 打包后的安全启动镜像。

#### 生成的 TEE 安全启动镜像<a name="ZH-CN_TOPIC_0000001834294357"></a>

-   boot\_image.bin 是 GSL 和 U-Boot 打包后的安全启动镜像。
-   对于存在 TEE 的场景， tee\_image.bin 包含  tee.bin（TEE OS 的镜像）。

### 原始镜像<a name="ZH-CN_TOPIC_0000001834294365"></a>

-   gsl.bin：GSL 镜像；
-   reg\_info.bin：Boot 表格，在安全方案里称其为Params Area；
-   tee.bin（可选）：TEE OS 的镜像，有TEE场景时需要；
-   u-boot-original.bin：U-Boot 镜像。

### 验签公私钥<a name="ZH-CN_TOPIC_0000001834294441"></a>

验签过程中用到的公私钥对列表见[验签链与验签中的角色](#ZH-CN_TOPIC_0000001834374409)。镜像制作工具接受 pem 文件格式的公私钥。公私钥对生成方式请参考[外部公钥对镜像校验](#ZH-CN_TOPIC_0000001787694810)。

### 根密钥<a name="ZH-CN_TOPIC_0000001834294393"></a>

根密钥在安全启动里特指 Obfu\_MDRK1，需要烧写到 SoC 中的 OTP 里，并且需要和配置文件中 oem\_root\_key 字段保持一致。 Obfu\_MRK1 和 MRK1一 一对应但是并不相等。Obfu 前缀表示加扰的意思。目前各个OEM厂商所使用的加扰方法相同，加扰起不到保护作用。板端解密用到的 MRK1 烧写在 OTP 中，烧写方法请见《Hi35xxVxxx 安全子系统使用说明》"OTP" 章节。

建议在安全服务器上使用 openssl rand -hex 16 命令生成。并保存在安全服务器上。

和上面提到的公私钥不同，加解密用的是对称密钥。

### 密钥派生材料<a name="ZH-CN_TOPIC_0000001787535218"></a>

密钥材料是镜像中涉及密钥派生字段的统称，这些字段和根密钥一起派生对镜像加解密的密钥（一般称其为工作密钥）。

### KM 模块<a name="ZH-CN_TOPIC_0000001834374373"></a>

加解密密钥管理模块，向 SPACC 模块配置加解密密钥。具体请见《Hi35xxVxxx 安全子系统使用说明》。

### SPACC 模块<a name="ZH-CN_TOPIC_0000001834294385"></a>

支持以下安全特性：

-   对称加解密算法
-   HASH 算法和非对称加解密算法
-   验签算法

具体请见《Hi35xxVxxx 安全子系统使用说明》。

## 整编生成启动镜像<a name="ZH-CN_TOPIC_0000001787694798"></a>

本节中介绍了一种整编生成启动镜像的方式。

-   **[整编生成非安全启动镜像](#ZH-CN_TOPIC_0000001787535178)**  

-   **[整编生成Non-TEE安全启动镜像](#ZH-CN_TOPIC_0000001894123661)**  

-   **[整编生成TEE安全启动镜像](#ZH-CN_TOPIC_0000001974944393)**  

### 整编生成非安全启动镜像<a name="ZH-CN_TOPIC_0000001787535178"></a>

在boards/dmeb目录下执行：

```
make gslboot_build -j
```

若使用debug版本，则使用下面的命令。

```
make gslboot_build DEBUG=1 -j
```

生成的非安全启动镜像位于 boot\_image.bin。

或者可以整编boards/dmeb 目录生成完整的系统镜像。

```
make -j
```

### 整编生成Non-TEE安全启动镜像<a name="ZH-CN_TOPIC_0000001894123661"></a>

在boards/dmeb目录下执行：

```
make SECURE_BOOT_ENABLE=1 gslboot_build -j
```

如果缺少某一公私钥则会出现如下打印：

```
enter y to generate a key pair, otherwise, exit.
```

此时输入 y 将自动生成对应的公私钥对。并继续进行编译。缺少多个 key 的时候需要重复输入。

生成安全启动镜像boot\_image.bin。

并自动生成需要烧写的 OTP  all\_merge\_uboot\_otp\_cmd.txt。

生成的公钥区哈希值位于 tools/pc/image\_tool/oem/tmp/ 目录下的 oem\_ree\_root\_public\_key\_area\_checksum.txt 文件。

如果已经存在默认的公私钥对则不会另外生成。生成的公私钥对位于tools/pc/image\_tool/pub\_private\_key 目录下，其中公钥用于镜像验签，需要在安全服务器中妥善保存。

如果公私钥对已经存在，可编译完整的系统镜像：

```
make SECURE_BOOT_ENABLE=1 -j
```

### 整编生成TEE安全启动镜像<a name="ZH-CN_TOPIC_0000001974944393"></a>

在boards/dmeb目录下执行：

```
make TEE_ENABLE=1 gslboot_build -j
```

如果缺少某一公私钥则会出现如下打印：

```
enter y to generate a key pair, otherwise, exit.
```

此时输入 y 将自动生成对应的公私钥对。并继续进行编译。缺少多个 key 的时候需要重复输入。

生成带tee的安全启动镜像boot\_image.bin和tee\_image.bin。

如果已经存在默认的公私钥对则不会另外生成。生成的公私钥对位于tools/pc/image\_tool/pub\_private\_key 目录下，其中公钥用于镜像验签，需要在安全服务器中妥善保存。

如果公私钥对已经存在，可编译完整的系统镜像：

```
make TEE_ENABLE=1 -j
```

## 生成输入镜像<a name="ZH-CN_TOPIC_0000001787535130"></a>

单步生成输入镜像的方式。如果选择boards/dmeb目录下make gslboot\_build生成输出镜像，无需单独生成输入镜像，可略过本章内容。

-   **[GSL 编译](#ZH-CN_TOPIC_0000001787535238)**  

-   **[Boot表格生成](#ZH-CN_TOPIC_0000001834374425)**  

-   **[U-Boot 编译](#ZH-CN_TOPIC_0000001787535158)**  

-   **[OP-TEE 编译（可选）](#ZH-CN_TOPIC_0000001787535146)**  

### GSL 编译<a name="ZH-CN_TOPIC_0000001787535238"></a>

boards/dmeb/components/gsl 目录下，执行：

```
make CHIP=hi35xxvxx
```

位于 pub/gsl.bin 处生成 gsl.bin 二进制镜像。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>使用国密算法时需要按照如下步骤编译 GSL。
>1. 需要将64字节的国密公钥填写至boards/dmeb/components/gsl/boot/checkup.c 文件的全局数组g\_sm\_ree\_root\_public\_key\[64\]中。
>2. 打开gsl/cfg.mk文件中的国密使能宏CFG\_SM\_SUPPORT=1
>3. 重编gsl，将生成的gsl.bin拷贝至boards/dmeb/tools/pc/image\_tool/input目录
>4. 参考 "镜像生成" 小节执行命令重编 boot 镜像。python oem/oem\_main.py  build oem/quick\_build\_sm\_secure\_boot\_config.json
>使用如下命令查看公钥，其中第一个字节不需要填写，只需填写后面64字节
>openssl ec -in ree\_root\_pub\_key.pem -pubin -noout -text

### Boot表格生成<a name="ZH-CN_TOPIC_0000001834374425"></a>

需要用Windows系统进入boards/dmeb/tools/pc/boot\_tools/目录，打开对应单板的Excel文件，选择main标签，点击“Generate reg bin file”按钮，生成对应平台的Boot表格文件reg\_info.bin。

### U-Boot 编译<a name="ZH-CN_TOPIC_0000001787535158"></a>

third\_party/u-boot 源码目录下执行

```
make -j
```

位于 u-boot-2022.07/u-boot-hi35xxvxx.bin 处生成 U-Boot 二进制镜像。

### OP-TEE 编译（可选）<a name="ZH-CN_TOPIC_0000001787535146"></a>

如果需要用到 TEE 环境，需在third\_party/optee 源码目录下执行：

```
make CHIP=hi35xxxx OSDRV_CROSS=xxxx  -j
```

位于 ./optee\_os-3.20.0/out/arm-plat-vendor/core/tee.bin 处生成 TEE OS 二进制镜像。

## 镜像制作工具image\_tool<a name="ZH-CN_TOPIC_0000001787535222"></a>

镜像制作工具是 boards/dmeb/tools/pc/image\_tool 目录下接收输入镜像并生成输出镜像的一系列脚本。使用流程见[图1](#fig1091384716595)。

**图 1**  镜像制作工具使用流程<a name="fig1091384716595"></a>  
![](figures/镜像制作工具使用流程.png "镜像制作工具使用流程")

除了生成镜像功能，其还承担了生成配置文件模板的功能。镜像制作工具的配置文件使用 .json。

如果客户第一次执行，需要执行第1步生成配置文件与第2步生成镜像。如果已经存在配置文件则可直接执行第2步。

-   **[镜像制作工具文件结构](#ZH-CN_TOPIC_0000001787535214)**  

-   **[快速制作镜像](#ZH-CN_TOPIC_0000001834374377)**  

-   **[定制化启动镜像制作](#ZH-CN_TOPIC_0000001787535182)**  

### 镜像制作工具文件结构<a name="ZH-CN_TOPIC_0000001787535214"></a>

```
.
├── common
├── input
├── oem
│   ├── oem_main.py
│   ├── oem_quick_build.py
│   ├── oem_quick_build_tee.py
│   ├── oem_quick_build_secure_boot.py
│   └── tool
├── README_CN.md
├── README_EN.md
```

-   common：目录为工具函数集合；
-   input：目录用来保存输入镜像；
-   oem：为 oem 用到的脚本目录。oem\_quick\_build.py 脚本用于生成非安镜像。oem\_quick\_build\_tee.py 用于生成带 tee 的启动镜像。oem\_quick\_build\_secure\_boot.py 用于生成 Non-TEE 的安全启动镜像。

输出镜像路径在配置文件中。

### 快速制作镜像<a name="ZH-CN_TOPIC_0000001834374377"></a>

本节描述了如何使用默认的配置文件快速生成启动镜像，无需单独生成模板。

-   **[快速制作非安全启动镜像](#ZH-CN_TOPIC_0000001787535210)**  

#### 快速制作非安全启动镜像<a name="ZH-CN_TOPIC_0000001787535210"></a>

在 boards/dmeb/tools/pc/image\_tool目录下执行以下步骤：

1.  拷贝以下文件到input目录。
    -   gsl.bin 为 gsl 二进制镜像。
    -   reg\_info.bin 为boot表格。
    -   u-boot-original.bin为 U-Boot 二进制镜像。

1.  执行快速构建脚本。

    ```
    python oem/oem_quick_build.py
    ```

    生成镜像位于 image/oem/boot\_image.bin。

### 定制化启动镜像制作<a name="ZH-CN_TOPIC_0000001787535182"></a>

-   **[配置文件模板生成](#ZH-CN_TOPIC_0000001834294373)**  

-   **[镜像生成](#ZH-CN_TOPIC_0000001787535234)**  

#### 配置文件模板生成<a name="ZH-CN_TOPIC_0000001834294373"></a>

执行如下命令可生成配置文件模板：

```
python oem/oem_main.py gencfg oem/oem_config.json
```

执行命令之后会产生一段交互，用户可根据使用场景生成配置文件模板。

\# 选择安全模式，安全启动或者没有安全启动

Security Mode:

0.Non-Secure

1.Secure

\# 是否使能 TEE

Start Flow:

0.Non-TEE

1.TEE

\# GSL 是否加密

Encrypt GSL Code:

0.No

1.YES

\# UBOOT 是否加密

Encrypt Boot Code:

0.No

1.YES

\# TEE OS 是否加密

Encrypt ATF\_TEE\_Code:

0.No

1.YES

\# 加密和验签算法

algorithm:

0.RSA3072+SHA256+AES

生成的配置文件参数请参考[镜像制作工具配置项](#ZH-CN_TOPIC_0000001787694826)进行填写。

#### 镜像生成<a name="ZH-CN_TOPIC_0000001787535234"></a>

```
python oem/oem_main.py build oem/oem_config.json
```

生成启动镜像。

oem/oem\_config.json 为镜像工具配置文件，如果已经存在无需再次生成。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>相比于非国密json文件，国密镜像制作的json文件需要多填写国密公私钥字段"REE\_root\_pub\_key\_sm"和"REE\_root\_private\_key\_sm"

## 镜像烧写与环境变量配置<a name="ZH-CN_TOPIC_0000001787535142"></a>

-   **[镜像烧写](#ZH-CN_TOPIC_0000001834374465)**  

-   **[单板环境变量配置参考](#ZH-CN_TOPIC_0000001834294413)**  

### 镜像烧写<a name="ZH-CN_TOPIC_0000001834374465"></a>

本节以SPI NOR存储介质为例，介绍如何使用ToolPlatform工具烧写启动镜像。

选用其它存储介质（SPI NAND、eMMC）时，文件系统的类型和烧写长度与SPI NOR不同，其余镜像的大小和烧写布局与SPI NOR相同。

-   **[非安全启动和Non-TEE安全启动](#ZH-CN_TOPIC_0000001834374429)**  

-   **[TEE安全启动](#ZH-CN_TOPIC_0000001834374381)**  

#### 非安全启动和Non-TEE安全启动<a name="ZH-CN_TOPIC_0000001834374429"></a>

非安全启动和Non-TEE安全启动的镜像烧写布局如[图1](#fig18482194815113)所示。

**图 1**  非安全启动和Non-TEE安全启动ToolPlatform烧写分区参考图<a name="fig18482194815113"></a>  
![](figures/非安全启动和Non-TEE安全启动ToolPlatform烧写分区参考图.png "非安全启动和Non-TEE安全启动ToolPlatform烧写分区参考图")

如果在boards/dmeb目录下进行整编则会生成默认的分区模板，可以直接选用上图中名为 nor\_burn\_table.xml 文件中的分区表模板。

#### TEE安全启动<a name="ZH-CN_TOPIC_0000001834374381"></a>

暂不支持。

### 单板环境变量配置参考<a name="ZH-CN_TOPIC_0000001834294413"></a>

本节基于[镜像烧写](#ZH-CN_TOPIC_0000001834374465)的镜像布局，提供SPI NOR、SPI NAND和eMMC作为启动介质时的环境变量配置示例。如果已经烧写整编生成的 env.bin 分区，则无需额外配置环境变量。默认的 U-Boot 环境变量位于 tools/pc/uboot\_env/env\_text/hi3516cv610/ 目录下，Hi3516CV608 环境变量位于 tools/pc/uboot\_env/env\_text/hi3516cv608/ 目录下。

-   **[非安全启动和Non-TEE安全启动模式](#ZH-CN_TOPIC_0000001834294361)**  

#### 非安全启动和Non-TEE安全启动模式<a name="ZH-CN_TOPIC_0000001834294361"></a>

-   SPI NOR

    ```
    setenv bootargs 'mem=32m earlycon=pl011,0x11040000 console=ttyAMA0,115200 clk_ignore_unused initcall_debug rw root=/dev/mtdblock3 rootfstype=jffs2 clk_ignore_unused initcall_debug mtdparts=sfc:512K(boot),512K(env),4M(kernel),10M(rootfs)';sa
    setenv bootcmd 'sf probe 0; sf read 0x41000000 0x100000 0x400000; bootm 0x41000000';sa
    ```

-   SPI NAND和并口NAND

    ```
    setenv bootargs 'mem=32m  console=ttyAMA0,115200 clk_ignore_unused root=ubi0:ubifs rootfstype=ubifs rw ubi.mtd=3 mtdparts=nand:512K(boot),512K(env),4M(kernel),32M(rootfs)';sa
    setenv bootcmd 'nand read 0x41000000 0x100000 0x400000; bootm 0x41000000';sa
    ```

-   eMMC

    ```
    setenv bootargs 'mem=32m console=ttyAMA0,115200 clk_ignore_unused root=/dev/mmcblk0p4 rootfstype=ext4 rw rootwait blkdevparts=mmcblk0:512K(boot),512K(env),4M(kernel),96M(rootfs)';sa
    setenv bootcmd 'mmc read 0 0x41000000 0x800 0x2000; bootm 0x41000000';sa
    ```

# OTP 配置与烧写<a name="ZH-CN_TOPIC_0000001834374489"></a>

-   **[OTP 说明](#ZH-CN_TOPIC_0000001834374405)**  

-   **[OTP烧写](#ZH-CN_TOPIC_0000001834374481)**  

-   **[不同场景下的 OTP 烧写](#ZH-CN_TOPIC_0000001787694794)**  

## OTP 说明<a name="ZH-CN_TOPIC_0000001834374405"></a>

OTP 模块的使用与字段说明与偏移，请参考《Hi35xxVxxx安全子系统使用说明》的 OTP 章节。

## OTP烧写<a name="ZH-CN_TOPIC_0000001834374481"></a>

-   **[使用寄存器读写命令烧写 OTP](#ZH-CN_TOPIC_0000001787694830)**  

-   **[使用安全子系统 API 烧写 OTP](#ZH-CN_TOPIC_0000001787694778)**  

### 使用寄存器读写命令烧写 OTP<a name="ZH-CN_TOPIC_0000001787694830"></a>

以下命令为烧写偏移为 0xe0 的 Obfu\_rusk 字段的示例，请不要直接执行。

mw 命令为 U-Boot 下的直接读写寄存器命令，请客户自行替换为对应平台的寄存器读写命令。

```
OTP write cmd:
mw 0x101e1038 0x1
mw 0x101e1004 0xe0 // 字段OTP起始地址
mw 0x101e1008 0xxx // 烧写的值
mw 0x101e1000 0x5
…… // 字段OTP其他地址烧写
mw 0x101e1038 0x1
mw 0x101e1004 0xef // 字段OTP结束地址
mw 0x101e1008 0xxx // 烧写的值
mw 0x101e1000 0x5
mw 0x101e1038 0x3 // 结束
// OTP烧写命令输入结束后，可以通过回读指令，对烧写命令执行是否成功进行判断。
OTP read cmd:
mw 0x101e1038 0x1
mw 0x101e1004 0xe0 // 需要读取的OTP地址
mw 0x101e1000 0x3
md 0x101e100C 0x1
mw 0x101e1038 0x3
```

寄存器回读：

```
mw 0x101e1038 0x1
mw 0x101e1004 0xe0 // 需要读取的OTP地址
mw 0x101e1000 0x3
md 0x101e100C 0x1
mw 0x101e1038 0x3
```

### 使用安全子系统 API 烧写 OTP<a name="ZH-CN_TOPIC_0000001787694778"></a>

请见《Hi35xxVxxx 安全子系统使用说明》文档中 OTP 章节的描述实现 OTP 烧写程序。

## 不同场景下的 OTP 烧写<a name="ZH-CN_TOPIC_0000001787694794"></a>

OTP 模块的使用与字段详细说明与偏移，请参考《Hi35xxVxxx安全子系统使用说明》中 OTP 章节。OTP 烧写请参考 “[OTP烧写](#ZH-CN_TOPIC_0000001834374481)“ 小节。

-   **[Non-TEE 验签（安全启动）需要烧写的 OTP 字段](#ZH-CN_TOPIC_0000001834374417)**  

-   **[TEE 使能时需要烧写的 OTP](#ZH-CN_TOPIC_0000001834294333)**  

-   **[镜像加密时需要烧写的 OTP](#ZH-CN_TOPIC_0000001787694786)**  

-   **[安全模拟时需要烧写的 OTP](#ZH-CN_TOPIC_0000001787694770)**  

### Non-TEE 验签（安全启动）需要烧写的 OTP 字段<a name="ZH-CN_TOPIC_0000001834374417"></a>

-   ree\_verify\_enable：REE 校验使能
-   ree\_hash\_flash\_root\_key：ree root key 哈希值
-   msid（可选）：区分市场区域时烧写。
-   params\_ver（可选）：Boot表防回滚。
-   ree\_boot\_ver（可选）：Boot Code防回滚。
-   scs\_alg\_sel（可选）：安全算法选择。

### TEE 使能时需要烧写的 OTP<a name="ZH-CN_TOPIC_0000001834294333"></a>

-   soc\_tee\_enable：SoC TEE 使能，否则整个芯片不区分 TEE 与 REE 环境
-   ree\_verify\_enable：REE 校验使能，不能有 TEE 验签而 REE 不验签的情况
-   tee\_verify\_enable：TEE 校验使能
-   tee\_hash\_flash\_root\_key：tee root key 哈希值
-   ree\_hash\_flash\_root\_key：ree root key 哈希值
-   tee\_boot\_ver（可选）：GSL 防回滚。
-   tee\_os\_ver（可选）：TEE OS 防回滚。
-   params\_ver（可选）：Boot表防回滚。
-   ree\_boot\_ver（可选）：Boot Code防回滚。
-   msid（可选）：区分市场区域时烧写。
-   obfu\_rusk（可选）：安全存储场景烧写。
-   scs\_alg\_sel（可选）：安全算法选择。

### 镜像加密时需要烧写的 OTP<a name="ZH-CN_TOPIC_0000001787694786"></a>

在验签 OTP 基础上需要额外烧写以下 OTP。

-   ree\_dec\_enable：REE 解密使能
-   obfu\_mrk1：obfu\_mrk1 加扰后的根密钥
-   tee\_dec\_enable（可选）：TEE 解密使能

>![](public_sys-resources/icon-notice.gif) **须知：** 
>obfu\_mrk1和oem\_rootkey0表示同一个OTP。

### 安全模拟时需要烧写的 OTP<a name="ZH-CN_TOPIC_0000001787694770"></a>

需要注意，Non-TEE 安全启动时才能进行安全模拟。

验签安全模拟时不烧写 ree\_verify\_enable，其他 OTP和Non-TEE 验签（安全启动）镜像的场景相同。

加解密安全模拟时不烧写 ree\_dec\_enable，仅烧写 obfu\_mrk1 时可以对镜像加密进行模拟。

-   ree\_hash\_flash\_root\_key：ree root key 哈希值。
-   obfu\_mrk1（可选）：obfu\_mrk1 加扰后的根密钥，需要对镜像加解密进行模拟时需要烧写。
-   msid（可选）：区分市场区域时烧写。
-   params\_ver（可选）：Boot表防回滚。
-   ree\_boot\_ver（可选）：Boot Code防回滚。
-   scs\_alg\_sel（可选）：安全算法选择。

# 镜像制作工具配置项<a name="ZH-CN_TOPIC_0000001787694826"></a>

本节对镜像制作工具配置文件中各个配置项进行描述。请在已经生成配置文件模板的情况下参考本节中的描述填写配置项。本节中的文件路径以boards/dmeb/tools/pc/image\_tool 为工作目录。配置项模板生成请参考[配置文件模板生成](#ZH-CN_TOPIC_0000001834294373)。本章中提到的 OTP 字段，请参考《Hi35xxVxxx安全子系统使用说明》中OTP 章节。

-   **[安全模式配置项](#ZH-CN_TOPIC_0000001787535150)**  

-   **[安全算法选择配置项](#ZH-CN_TOPIC_0000001834294397)**  

-   **[TEE 使能配置项](#ZH-CN_TOPIC_0000001834294349)**  

-   **[TEE 所有者选择](#ZH-CN_TOPIC_0000001787535190)**  

-   **[OEM 信息配置项](#ZH-CN_TOPIC_0000001834294329)**  

-   **[根公钥区配置项](#ZH-CN_TOPIC_0000001834374393)**  

-   **[GSL 相关配置项](#ZH-CN_TOPIC_0000001834374493)**  

-   **[REE Boot 相关配置项](#ZH-CN_TOPIC_0000001834374397)**  

-   **[TEE 相关配置项](#ZH-CN_TOPIC_0000001787535170)**  

-   **[维护模式相关配置项](#ZH-CN_TOPIC_0000001834294389)**  

-   **[加解密配置项](#ZH-CN_TOPIC_0000002017792838)**  

-   **[安全模拟配置项](#ZH-CN_TOPIC_0000001787535154)**  

## 安全模式配置项<a name="ZH-CN_TOPIC_0000001787535150"></a>

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p0244157185810"><a name="p0244157185810"></a><a name="p0244157185810"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p17911717464"><a name="p17911717464"></a><a name="p17911717464"></a>security_mode</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p4213202819466"><a name="p4213202819466"></a><a name="p4213202819466"></a>是否为安全模式。需要烧写 OTP。</p>
<a name="ul15213112816462"></a><a name="ul15213112816462"></a><ul id="ul15213112816462"><li>"Secure"：安全启动</li><li>"Non-Secure"：非安全启动</li></ul>
</td>
</tr>
</tbody>
</table>

## 安全算法选择配置项<a name="ZH-CN_TOPIC_0000001834294397"></a>

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p0244157185810"><a name="p0244157185810"></a><a name="p0244157185810"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p2022033452411"><a name="p2022033452411"></a><a name="p2022033452411"></a>algorithm</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p1622033452415"><a name="p1622033452415"></a><a name="p1622033452415"></a>安全算法。影响镜像结构,需要烧写 OTP。</p>
<p id="p14220103442415"><a name="p14220103442415"></a><a name="p14220103442415"></a>"RSA3072+SHA256+AES"</p>
</td>
</tr>
</tbody>
</table>

## TEE 使能配置项<a name="ZH-CN_TOPIC_0000001834294349"></a>

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p0244157185810"><a name="p0244157185810"></a><a name="p0244157185810"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p10928243112417"><a name="p10928243112417"></a><a name="p10928243112417"></a>start_Flow</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p1092834352419"><a name="p1092834352419"></a><a name="p1092834352419"></a>是否是 TEE 启动流程，影响验签流，需要烧写 OTP。</p>
<a name="ul7928144314240"></a><a name="ul7928144314240"></a><ul id="ul7928144314240"><li>“TEE”：有 TEE</li><li>“Non-TEE”：无 TEE</li></ul>
</td>
</tr>
</tbody>
</table>

## TEE 所有者选择<a name="ZH-CN_TOPIC_0000001787535190"></a>

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p0244157185810"><a name="p0244157185810"></a><a name="p0244157185810"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p17210014251"><a name="p17210014251"></a><a name="p17210014251"></a>TEE_owner</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p187215082520"><a name="p187215082520"></a><a name="p187215082520"></a>TEE 所有者</p>
<a name="ul16732032518"></a><a name="ul16732032518"></a><ul id="ul16732032518"><li>"OEM"</li><li>"Vendor"</li></ul>
</td>
</tr>
</tbody>
</table>

## OEM 信息配置项<a name="ZH-CN_TOPIC_0000001834294329"></a>

OEM\_info 字段的子配置项

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p0244157185810"><a name="p0244157185810"></a><a name="p0244157185810"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p1063221510250"><a name="p1063221510250"></a><a name="p1063221510250"></a>oem_msid_ext, mask_oem_msid_ext</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p863241572520"><a name="p863241572520"></a><a name="p863241572520"></a>Msid 市场区域标识，隔离不同市场区域的镜像。验签场景时使用。4 字节。和 msid OTP 匹配。</p>
<p id="p36326159254"><a name="p36326159254"></a><a name="p36326159254"></a>校验条件：(msid_otp & mask_oem_msid_ext) != (oem_msid_ext & mask_oem_msid_ext) 时无法成功验签镜像。</p>
<p id="p5632171582510"><a name="p5632171582510"></a><a name="p5632171582510"></a>防止 A 区域的设备流入 B 区域，在烧写 B 区域的镜像后正常启动。</p>
</td>
</tr>
</tbody>
</table>

## 根公钥区配置项<a name="ZH-CN_TOPIC_0000001834374393"></a>

root\_key 字段的子配置项

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p0244157185810"><a name="p0244157185810"></a><a name="p0244157185810"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p17696193092513"><a name="p17696193092513"></a><a name="p17696193092513"></a>REE_root_pub_key, REE_root_private_key</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p11696103019251"><a name="p11696103019251"></a><a name="p11696103019251"></a>REE 根公私钥对文件路径。验签场景时使用。</p>
<a name="ul1169618301256"></a><a name="ul1169618301256"></a><ul id="ul1169618301256"><li>REE_root_pub_key：REE Boot 验签根公钥</li><li>REE_root_private_key：REE Boot 验签根私钥</li></ul>
<p id="p15696123016253"><a name="p15696123016253"></a><a name="p15696123016253"></a>REE_root_pub_key Hash 值需要和 OTP 中的 Hash 值 ree_hash_flash_root_key匹配。</p>
</td>
</tr>
<tr id="row1817152416616"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p12696193082518"><a name="p12696193082518"></a><a name="p12696193082518"></a>TEE_root_pub_key, TEE_root_private_key</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p146961930192513"><a name="p146961930192513"></a><a name="p146961930192513"></a>TEE 根公私钥对文件路径。验签场景时使用。</p>
<a name="ul0696193014252"></a><a name="ul0696193014252"></a><ul id="ul0696193014252"><li>TEE_root_pub_key：TEE Boot 验签根公钥</li><li>TEE_root_private_key：TEE Boot 验签根私钥</li></ul>
<p id="p1669633020257"><a name="p1669633020257"></a><a name="p1669633020257"></a>TEE_root_pub_key Hash 值需要和 OTP 中的 Hash 值 tee_hash_flash_root_key匹配。</p>
</td>
</tr>
</tbody>
</table>

## GSL 相关配置项<a name="ZH-CN_TOPIC_0000001834374493"></a>

GSL字段的子配置项包括以下内容。

-   **[GSL Key 区配置项](#ZH-CN_TOPIC_0000001787694862)**  

-   **[GSL Info 区配置项](#ZH-CN_TOPIC_0000001834374453)**  

-   **[GSL code 区配置项](#ZH-CN_TOPIC_0000001787694762)**  

### GSL Key 区配置项<a name="ZH-CN_TOPIC_0000001787694862"></a>

GSL\_key\_area 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p2118125615372"><a name="p2118125615372"></a><a name="p2118125615372"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p668991292617"><a name="p668991292617"></a><a name="p668991292617"></a>GSL_key_version_ext, mask_GSL_key_version_ext</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p66891412172618"><a name="p66891412172618"></a><a name="p66891412172618"></a>GSL key 区版本和掩码。验签场景下版本防回滚时使用。</p>
<p id="p176891512192610"><a name="p176891512192610"></a><a name="p176891512192610"></a>2 字节大小。和 OTP 字段 tee_boot_ver 相关。</p>
<p id="p168951216263"><a name="p168951216263"></a><a name="p168951216263"></a>每个版本按照 0, 1(0b1), 3(0b11), 7(0b111), 0xf(0b1111)递增，新的版本比老版本多一个 bit。</p>
<p id="p16689101232613"><a name="p16689101232613"></a><a name="p16689101232613"></a>校验条件：GSL_key_version_ext & mask_GSL_key_version_ext 中高位的个数大于等于 tee_boot_ver & mask_GSL_key_version_ext 中高位的个数。</p>
<p id="p146891812122618"><a name="p146891812122618"></a><a name="p146891812122618"></a>不需要验签时不烧 OTP 并且设置为 0 即可。</p>
</td>
</tr>
<tr id="row1764216197156"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p12689141219261"><a name="p12689141219261"></a><a name="p12689141219261"></a>GSL_external_public_key, GSL_external_private_key</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p4689141222610"><a name="p4689141222610"></a><a name="p4689141222610"></a>GSL 外部公私钥对文件路径。验签场景时使用。</p>
<a name="ul13689201242618"></a><a name="ul13689201242618"></a><ul id="ul13689201242618"><li>GSL_external_public_key：GSL 外部公钥文件路径</li><li>GSL_external_private_key：GSL 外部私钥文件路径</li></ul>
</td>
</tr>
</tbody>
</table>

### GSL Info 区配置项<a name="ZH-CN_TOPIC_0000001834374453"></a>

GSL\_Info\_area 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.759999999999998%" id="mcps1.1.3.1.1"><p id="p3242195817378"><a name="p3242195817378"></a><a name="p3242195817378"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.24%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p109214425261"><a name="p109214425261"></a><a name="p109214425261"></a>GSL_code_version_ext, mask_GSL_code_version_ext</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p1492112427268"><a name="p1492112427268"></a><a name="p1492112427268"></a>GSL Info 版本和掩码。验签场景下版本防回滚时使用。</p>
<p id="p7921242102610"><a name="p7921242102610"></a><a name="p7921242102610"></a>2 字节大小。和 OTP 字段 tee_boot_ver 相关。</p>
<p id="p19921114218263"><a name="p19921114218263"></a><a name="p19921114218263"></a>每个版本按照 0, 1(0b1), 3(0b11), 7(0b111), 0xf(0b1111)递增，新的版本比老版本多一个 bit。</p>
<p id="p189211742112618"><a name="p189211742112618"></a><a name="p189211742112618"></a>校验条件：GSL_code_version_ext& mask_GSL_code_version_ext 中高位的个数大于等于 tee_boot_ver & mask_GSL_code_version_ext 中高位的个数。</p>
<p id="p192144272618"><a name="p192144272618"></a><a name="p192144272618"></a>不需要验签时不烧 OTP 并且设置为 0 即可。</p>
</td>
</tr>
<tr id="row1764216197156"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p092112424266"><a name="p092112424266"></a><a name="p092112424266"></a>key_material_gsl</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p1292164212614"><a name="p1292164212614"></a><a name="p1292164212614"></a>密钥材料，存放在镜像中。GSL 加密场景时使用。</p>
<p id="p1992104202617"><a name="p1992104202617"></a><a name="p1992104202617"></a>加密安全性不依赖此密钥材料，不需要保证安全性。但是需要保证随机性。</p>
<p id="p13921154212264"><a name="p13921154212264"></a><a name="p13921154212264"></a>安全服务器上生成的随机数，为 16 字节 16 进制数。</p>
</td>
</tr>
<tr id="row2046161814289"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p169216426261"><a name="p169216426261"></a><a name="p169216426261"></a>GSL_iv</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p99213422260"><a name="p99213422260"></a><a name="p99213422260"></a>加密 IV 值。不需要保证安全性但是需要保证随机性。</p>
<p id="p1292174217260"><a name="p1292174217260"></a><a name="p1292174217260"></a>安全服务器上生成的随机数，为 16 字节 16 进制数。建议通过 openssl rand -hex 16 生成。</p>
</td>
</tr>
<tr id="row168061940122817"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p6922142192610"><a name="p6922142192610"></a><a name="p6922142192610"></a>GSL_code_enc_flag</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p2092215420261"><a name="p2092215420261"></a><a name="p2092215420261"></a>GSL 加密标记。</p>
<a name="ul20922042192620"></a><a name="ul20922042192620"></a><ul id="ul20922042192620"><li>0x3C7896E1，不加密</li><li>其他，加密使能</li></ul>
</td>
</tr>
<tr id="row10371161916302"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p14922134212262"><a name="p14922134212262"></a><a name="p14922134212262"></a>GSL_code_FlashReadClk</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p9922174218261"><a name="p9922174218261"></a><a name="p9922174218261"></a>选择启动阶段 Flash 接口时钟频率。</p>
<p id="p192204220268"><a name="p192204220268"></a><a name="p192204220268"></a>加速启动镜像读写，提高启动速度。</p>
</td>
</tr>
</tbody>
</table>

### GSL code 区配置项<a name="ZH-CN_TOPIC_0000001787694762"></a>

GSL\_code\_area 字段的子配置项

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p0244157185810"><a name="p0244157185810"></a><a name="p0244157185810"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p2198628195412"><a name="p2198628195412"></a><a name="p2198628195412"></a>GSL_code_file</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p772mcpsimp"><a name="p772mcpsimp"></a><a name="p772mcpsimp"></a>GSL 二进制文件路径。</p>
</td>
</tr>
</tbody>
</table>

## REE Boot 相关配置项<a name="ZH-CN_TOPIC_0000001834374397"></a>

REE\_boot 字段的子配置项。主要和 U-Boot 相关。

-   **[REE Boot Key 区配置项](#ZH-CN_TOPIC_0000001834374385)**  

-   **[Boot 表格 Info 区配置项](#ZH-CN_TOPIC_0000001834294429)**  

-   **[REE Boot Info 区配置项](#ZH-CN_TOPIC_0000001787535138)**  

-   **[uboot Code 区配置项](#ZH-CN_TOPIC_0000001787535166)**  

### REE Boot Key 区配置项<a name="ZH-CN_TOPIC_0000001834374385"></a>

uboot\_key\_area 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p79866133814"><a name="p79866133814"></a><a name="p79866133814"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p789712214131"><a name="p789712214131"></a><a name="p789712214131"></a>uboot_key_version_ext, mask_uboot_key_version_ext</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p1444145121318"><a name="p1444145121318"></a><a name="p1444145121318"></a>U-Boot key 区版本和掩码。验签场景时使用。</p>
<p id="p1727131213145"><a name="p1727131213145"></a><a name="p1727131213145"></a>4 字节大小。和 OTP 字段 ree_boot_ver 相关。</p>
<p id="p745mcpsimp"><a name="p745mcpsimp"></a><a name="p745mcpsimp"></a>每个版本按照 0, 1(0b1), 3(0b11), 7(0b111), 0xf(0b1111)递增，新的版本比老版本多一个 bit。</p>
<p id="p1636854123617"><a name="p1636854123617"></a><a name="p1636854123617"></a>校验条件：uboot_key_version_ext & mask_uboot_key_version_ext 中高位的个数大于等于 ree_boot_ver &mask_uboot_key_version_ext 中高位的个数。</p>
<p id="p744mcpsimp"><a name="p744mcpsimp"></a><a name="p744mcpsimp"></a>不需要验签时不烧 OTP 并且设置为 0 即可。</p>
</td>
</tr>
<tr id="row1764216197156"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p359201543815"><a name="p359201543815"></a><a name="p359201543815"></a>uboot_external_public_key, uboot_external_private_key</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p65967414619"><a name="p65967414619"></a><a name="p65967414619"></a>U-Boot 外部公私钥对文件路径。验签场景时使用。</p>
<a name="ul1333613487171"></a><a name="ul1333613487171"></a><ul id="ul1333613487171"><li>uboot_external_public_key：U-Boot 外部公钥文件路径</li><li>uboot_external_private_key：U-Boot 外部私钥文件路径</li></ul>
</td>
</tr>
</tbody>
</table>

### Boot 表格 Info 区配置项<a name="ZH-CN_TOPIC_0000001834294429"></a>

boot\_params\_Info 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.759999999999998%" id="mcps1.1.3.1.1"><p id="p13727123163819"><a name="p13727123163819"></a><a name="p13727123163819"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.24%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p0834778424"><a name="p0834778424"></a><a name="p0834778424"></a>boot_param_version_ext, mask_boot_param_version_ext</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p1444145121318"><a name="p1444145121318"></a><a name="p1444145121318"></a>boot 表格区版本和掩码。验签场景时使用。</p>
<p id="p1727131213145"><a name="p1727131213145"></a><a name="p1727131213145"></a>4 字节大小。和 OTP 字段 params_ver 相关。</p>
<p id="p745mcpsimp"><a name="p745mcpsimp"></a><a name="p745mcpsimp"></a>每个版本按照 0, 1(0b1), 3(0b11), 7(0b111), 0xf(0b1111)递增，新的版本比老版本多一个 bit。</p>
<p id="p1636854123617"><a name="p1636854123617"></a><a name="p1636854123617"></a>校验条件：boot_param_version_ext & mask_boot_param_version_ext 中高位的个数大于等于 params_ver & mask_boot_param_version_ext 中高位的个数。</p>
<p id="p744mcpsimp"><a name="p744mcpsimp"></a><a name="p744mcpsimp"></a>不需要验签时不烧 OTP 并且设置为 0 即可。</p>
</td>
</tr>
<tr id="row1764216197156"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p359201543815"><a name="p359201543815"></a><a name="p359201543815"></a>single_param_size</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p8938164620438"><a name="p8938164620438"></a><a name="p8938164620438"></a>单个 boot 表格大小，每个表格默认按12K(0x3000)对齐，可根据实际情况调整</p>
</td>
</tr>
<tr id="row1948217142510"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p1088133410264"><a name="p1088133410264"></a><a name="p1088133410264"></a>boot_param_total_num</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p2048214717252"><a name="p2048214717252"></a><a name="p2048214717252"></a>所填boot 表格最大数量， 固定为8，无需改写</p>
</td>
</tr>
<tr id="row24388163447"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p7438171644413"><a name="p7438171644413"></a><a name="p7438171644413"></a>boot_param_file0</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p592623494412"><a name="p592623494412"></a><a name="p592623494412"></a>boot 表格0的bin文件路径</p>
</td>
</tr>
<tr id="row1441731516328"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p5418915153213"><a name="p5418915153213"></a><a name="p5418915153213"></a>boot_param_file1</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p16418121533217"><a name="p16418121533217"></a><a name="p16418121533217"></a>boot 表格1的bin文件路径</p>
</td>
</tr>
<tr id="row287313612328"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p11873961322"><a name="p11873961322"></a><a name="p11873961322"></a>boot_param_file2</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p28731461325"><a name="p28731461325"></a><a name="p28731461325"></a>boot 表格2的bin文件路径</p>
</td>
</tr>
<tr id="row1020421173219"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p2204181173215"><a name="p2204181173215"></a><a name="p2204181173215"></a>boot_param_file3</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p1620416112326"><a name="p1620416112326"></a><a name="p1620416112326"></a>boot 表格3的bin文件路径</p>
</td>
</tr>
<tr id="row1621165714315"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p182295715310"><a name="p182295715310"></a><a name="p182295715310"></a>boot_param_file4</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p162217575314"><a name="p162217575314"></a><a name="p162217575314"></a>boot 表格4的bin文件路径</p>
</td>
</tr>
<tr id="row971911293213"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p77191225321"><a name="p77191225321"></a><a name="p77191225321"></a>boot_param_file5</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p471917211328"><a name="p471917211328"></a><a name="p471917211328"></a>boot 表格5的bin文件路径</p>
</td>
</tr>
<tr id="row656414018326"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p125641640163220"><a name="p125641640163220"></a><a name="p125641640163220"></a>boot_param_file6</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p14564104023216"><a name="p14564104023216"></a><a name="p14564104023216"></a>boot 表格6的bin文件路径</p>
</td>
</tr>
<tr id="row108584351329"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p9858183515321"><a name="p9858183515321"></a><a name="p9858183515321"></a>boot_param_file7</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p19858193593218"><a name="p19858193593218"></a><a name="p19858193593218"></a>boot 表格7的bin文件路径</p>
</td>
</tr>
</tbody>
</table>

>![](public_sys-resources/icon-note.gif) **说明：** 
>boot 表格的bin文件路径需要时配置为文件的绝对路径或者input文件夹内部相对路径，不使用此表格可以不配置或者直接配置为空即可。

### REE Boot Info 区配置项<a name="ZH-CN_TOPIC_0000001787535138"></a>

uboot\_info\_area 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p84051653381"><a name="p84051653381"></a><a name="p84051653381"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p4802145512515"><a name="p4802145512515"></a><a name="p4802145512515"></a>uboot_version_ext, mask_uboot_version_ext</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p1444145121318"><a name="p1444145121318"></a><a name="p1444145121318"></a>U-Boot Info 区版本和掩码。验签场景时使用。</p>
<p id="p1727131213145"><a name="p1727131213145"></a><a name="p1727131213145"></a>4 字节大小。和 OTP 字段 ree_boot_ver 相关。</p>
<p id="p745mcpsimp"><a name="p745mcpsimp"></a><a name="p745mcpsimp"></a>每个版本按照 0, 1(0b1), 3(0b11), 7(0b111), 0xf(0b1111)递增，新的版本比老版本多一个 bit。</p>
<p id="p1636854123617"><a name="p1636854123617"></a><a name="p1636854123617"></a>校验条件：uboot_version_ext & mask_uboot_version_ext 中高位的个数大于等于 ree_boot_ver &mask_uboot_version_ext 中高位的个数。</p>
<p id="p744mcpsimp"><a name="p744mcpsimp"></a><a name="p744mcpsimp"></a>不需要验签时不烧 OTP 并且设置为 0 即可。</p>
</td>
</tr>
<tr id="row1764216197156"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p12404516162814"><a name="p12404516162814"></a><a name="p12404516162814"></a>key_material_uboot</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p164048168281"><a name="p164048168281"></a><a name="p164048168281"></a>密钥材料，存放在镜像中。U-Boot 加密场景时使用。</p>
<p id="p194041516102815"><a name="p194041516102815"></a><a name="p194041516102815"></a>加密安全性不依赖此密钥材料，不需要保证安全性。但是需要保证随机性。</p>
<p id="p1440421682810"><a name="p1440421682810"></a><a name="p1440421682810"></a>安全服务器上生成的随机数，为 16 字节 16 进制数。</p>
</td>
</tr>
<tr id="row7720113519533"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p1172193513535"><a name="p1172193513535"></a><a name="p1172193513535"></a>uboot_iv</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p18721113517534"><a name="p18721113517534"></a><a name="p18721113517534"></a>加密 IV 值。U-Boot 加密场景时使用。不需要保证安全性但是需要保证随机性。</p>
<p id="p763mcpsimp"><a name="p763mcpsimp"></a><a name="p763mcpsimp"></a>安全服务器上生成的随机数，为 16 字节 16 进制数。</p>
</td>
</tr>
<tr id="row34911945115511"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p18491174565515"><a name="p18491174565515"></a><a name="p18491174565515"></a>uboot_code_enc_flag</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p1011316346117"><a name="p1011316346117"></a><a name="p1011316346117"></a>U-Boot 加密标记。</p>
<a name="ul3367748151212"></a><a name="ul3367748151212"></a><ul id="ul3367748151212"><li>0x3C7896E1，不加密</li><li>其他，加密使能</li></ul>
</td>
</tr>
<tr id="row988214155617"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p188822041165610"><a name="p188822041165610"></a><a name="p188822041165610"></a>uboot_entry_point</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p167433045719"><a name="p167433045719"></a><a name="p167433045719"></a>U-Boot 入口地址。</p>
<p id="p78821413566"><a name="p78821413566"></a><a name="p78821413566"></a>控制 GSL 搬移 U-Boot 的位置，不能控制 U-Boot 的运行地址。</p>
<p id="p67642520556"><a name="p67642520556"></a><a name="p67642520556"></a>默认为"0x48700000"。</p>
</td>
</tr>
</tbody>
</table>

### uboot Code 区配置项<a name="ZH-CN_TOPIC_0000001787535166"></a>

uboot\_area 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p13727123163819"><a name="p13727123163819"></a><a name="p13727123163819"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p0834778424"><a name="p0834778424"></a><a name="p0834778424"></a>uboot_code_file</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p812mcpsimp"><a name="p812mcpsimp"></a><a name="p812mcpsimp"></a>U-Boot 二进制文件路径。</p>
</td>
</tr>
</tbody>
</table>

## TEE 相关配置项<a name="ZH-CN_TOPIC_0000001787535170"></a>

TEE 字段的子配置项如下。

-   **[TEEOS Key 区配置项](#ZH-CN_TOPIC_0000001834294341)**  

-   **[TEEOS Info 区配置项](#ZH-CN_TOPIC_0000001787694806)**  

-   **[TEE OS Code 区配置项](#ZH-CN_TOPIC_0000001834374485)**  

### TEEOS Key 区配置项<a name="ZH-CN_TOPIC_0000001834294341"></a>

TEEOS\_key\_area 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p0244157185810"><a name="p0244157185810"></a><a name="p0244157185810"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p11419174225918"><a name="p11419174225918"></a><a name="p11419174225918"></a>TEEOS_key_version_ext, mask_TEEOS_key_version_ext</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p1444145121318"><a name="p1444145121318"></a><a name="p1444145121318"></a>TEE OS key 区版本和掩码。验签场景时使用。</p>
<p id="p1727131213145"><a name="p1727131213145"></a><a name="p1727131213145"></a>8 字节大小。和 OTP 字段 tee_os_ver 相关。</p>
<p id="p745mcpsimp"><a name="p745mcpsimp"></a><a name="p745mcpsimp"></a>每个版本按照 0, 1(0b1), 3(0b11), 7(0b111), 0xf(0b1111)递增，新的版本比老版本多一个 bit。</p>
<p id="p1636854123617"><a name="p1636854123617"></a><a name="p1636854123617"></a>校验条件：TEEOS_key_version_ext & mask_TEEOS_key_version_ext 中高位的个数大于等于 tee_os_ver & mask_TEEOS_key_version_ext 中高位的个数。</p>
<p id="p744mcpsimp"><a name="p744mcpsimp"></a><a name="p744mcpsimp"></a>不需要验签时不烧 OTP 并且设置为 0 即可。</p>
</td>
</tr>
<tr id="row1764216197156"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p359201543815"><a name="p359201543815"></a><a name="p359201543815"></a>TEEOS_external_public_key, TEEOS_external_private_key</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p65967414619"><a name="p65967414619"></a><a name="p65967414619"></a>TEE OS 外部公私钥对文件路径。验签场景时使用。</p>
<a name="ul1333613487171"></a><a name="ul1333613487171"></a><ul id="ul1333613487171"><li>TEEOS_external_public_key：TEE OS 外部公钥文件路径</li><li>TEEOS_external_private_key：TEE OS 外部私钥文件路径</li></ul>
</td>
</tr>
</tbody>
</table>

### TEEOS Info 区配置项<a name="ZH-CN_TOPIC_0000001787694806"></a>

TEEOS\_info\_area 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.759999999999998%" id="mcps1.1.3.1.1"><p id="p44231711203817"><a name="p44231711203817"></a><a name="p44231711203817"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.24%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p4802145512515"><a name="p4802145512515"></a><a name="p4802145512515"></a>TEEOS_version_ext, mask_TEEOS_version_ext</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p1910714191318"><a name="p1910714191318"></a><a name="p1910714191318"></a>TEE OS Info 区版本和掩码。验签场景时使用。</p>
<p id="p1727131213145"><a name="p1727131213145"></a><a name="p1727131213145"></a>8 字节大小。和 OTP 字段 tee_os_ver 相关。</p>
<p id="p745mcpsimp"><a name="p745mcpsimp"></a><a name="p745mcpsimp"></a>每个版本按照 0, 1, 2, 3, 4, 递增，新的版本比老版本加1。</p>
<p id="p1636854123617"><a name="p1636854123617"></a><a name="p1636854123617"></a>校验条件：(1  &lt;&lt; TEEOS_version_ext) - 1 & mask_TEEOS_version_ext中高位的个数大于等于 tee_os_ver & mask_TEEOS_version_ext中高位的个数。</p>
<p id="p744mcpsimp"><a name="p744mcpsimp"></a><a name="p744mcpsimp"></a>不需要验签时不烧 OTP 并且设置为 0 即可。</p>
</td>
</tr>
<tr id="row1764216197156"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p18909150182810"><a name="p18909150182810"></a><a name="p18909150182810"></a>key_material_TEEOS</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p1490975016281"><a name="p1490975016281"></a><a name="p1490975016281"></a>密钥材料，存放在镜像中。TEE OS 加密场景时使用。</p>
<p id="p29091250182811"><a name="p29091250182811"></a><a name="p29091250182811"></a>加密安全性不依赖此密钥材料，不需要保证安全性。但是需要保证随机性。</p>
<p id="p109099507280"><a name="p109099507280"></a><a name="p109099507280"></a>安全服务器上生成的随机数，为 16 字节 16 进制数。</p>
</td>
</tr>
<tr id="row7720113519533"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p220610157413"><a name="p220610157413"></a><a name="p220610157413"></a>TEEOS_ATF_iv</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p18721113517534"><a name="p18721113517534"></a><a name="p18721113517534"></a>加密 IV 值。TEE OS 加密场景时使用。不需要保证安全性但是需要保证随机性。</p>
<p id="p763mcpsimp"><a name="p763mcpsimp"></a><a name="p763mcpsimp"></a>安全服务器上生成的随机数，为 16 字节 16 进制数。</p>
</td>
</tr>
<tr id="row34911945115511"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p18491174565515"><a name="p18491174565515"></a><a name="p18491174565515"></a>TEEOS_ATF_enc_flag</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p1011316346117"><a name="p1011316346117"></a><a name="p1011316346117"></a>TEE OS 加密标记。</p>
<a name="ul3367748151212"></a><a name="ul3367748151212"></a><ul id="ul3367748151212"><li>0x3C7896E1，不加密</li><li>其他，加密使能</li></ul>
</td>
</tr>
</tbody>
</table>

### TEE OS Code 区配置项<a name="ZH-CN_TOPIC_0000001834374485"></a>

TEEOS\_code\_area 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p13727123163819"><a name="p13727123163819"></a><a name="p13727123163819"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p0834778424"><a name="p0834778424"></a><a name="p0834778424"></a>TEEOS_code_file</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p812mcpsimp"><a name="p812mcpsimp"></a><a name="p812mcpsimp"></a>TEE OS 二进制文件路径。</p>
</td>
</tr>
</tbody>
</table>

## 维护模式相关配置项<a name="ZH-CN_TOPIC_0000001834294389"></a>

maintenance\_mode 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.52%" id="mcps1.1.3.1.1"><p id="p0244157185810"><a name="p0244157185810"></a><a name="p0244157185810"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.47999999999999%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.52%" headers="mcps1.1.3.1.1 "><p id="p513453714516"><a name="p513453714516"></a><a name="p513453714516"></a>GSL_key_maintenance_mode</p>
</td>
<td class="cellrowborder" valign="top" width="80.47999999999999%" headers="mcps1.1.3.1.2 "><p id="p191020581956"><a name="p191020581956"></a><a name="p191020581956"></a>GSL 维护模式标记。</p>
<a name="ul58641118162"></a><a name="ul58641118162"></a><ul id="ul58641118162"><li>0x3C7896E1，使能。</li><li>其他，不使能。</li></ul>
</td>
</tr>
<tr id="row0864731267"><td class="cellrowborder" valign="top" width="19.52%" headers="mcps1.1.3.1.1 "><p id="p286417311562"><a name="p286417311562"></a><a name="p286417311562"></a>uboot_key_maintenance_mode</p>
</td>
<td class="cellrowborder" valign="top" width="80.47999999999999%" headers="mcps1.1.3.1.2 "><p id="p23492456615"><a name="p23492456615"></a><a name="p23492456615"></a>U-Boot 维护模式标记。</p>
<a name="ul1034917458616"></a><a name="ul1034917458616"></a><ul id="ul1034917458616"><li>0x3C7896E1，使能。</li><li>其他，不使能。</li></ul>
</td>
</tr>
<tr id="row1766911531763"><td class="cellrowborder" valign="top" width="19.52%" headers="mcps1.1.3.1.1 "><p id="p15475175915615"><a name="p15475175915615"></a><a name="p15475175915615"></a>TEEOS_key_maintenance_mode</p>
</td>
<td class="cellrowborder" valign="top" width="80.47999999999999%" headers="mcps1.1.3.1.2 "><p id="p184858311710"><a name="p184858311710"></a><a name="p184858311710"></a>TEE OS 维护模式标记。</p>
<a name="ul104854317713"></a><a name="ul104854317713"></a><ul id="ul104854317713"><li>0x3C7896E1，使能。</li><li>其他，不使能。</li></ul>
</td>
</tr>
<tr id="row83361833385"><td class="cellrowborder" valign="top" width="19.52%" headers="mcps1.1.3.1.1 "><p id="p2336133984"><a name="p2336133984"></a><a name="p2336133984"></a>DIE_ID</p>
</td>
<td class="cellrowborder" valign="top" width="80.47999999999999%" headers="mcps1.1.3.1.2 "><p id="p131144013812"><a name="p131144013812"></a><a name="p131144013812"></a>芯片唯一标识，长度为16 字节。</p>
<p id="p1731740283"><a name="p1731740283"></a><a name="p1731740283"></a>芯片出厂时烧写在 OTP 中无法篡改。使用时需从板端读取。</p>
<p id="p14319409816"><a name="p14319409816"></a><a name="p14319409816"></a>配置文件中按大端序保存 DIE_ID。为公开信息。</p>
</td>
</tr>
</tbody>
</table>

## 加解密配置项<a name="ZH-CN_TOPIC_0000002017792838"></a>

<a name="table64405566310"></a>
<table><thead align="left"><tr id="row124408561038"><th class="cellrowborder" valign="top" width="19.759999999999998%" id="mcps1.1.3.1.1"><p id="p12394151683819"><a name="p12394151683819"></a><a name="p12394151683819"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.24%" id="mcps1.1.3.1.2"><p id="p144125618311"><a name="p144125618311"></a><a name="p144125618311"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row54416569318"><td class="cellrowborder" valign="top" width="19.759999999999998%" headers="mcps1.1.3.1.1 "><p id="p16121324191011"><a name="p16121324191011"></a><a name="p16121324191011"></a>oem_root_key</p>
</td>
<td class="cellrowborder" valign="top" width="80.24%" headers="mcps1.1.3.1.2 "><p id="p12441456132"><a name="p12441456132"></a><a name="p12441456132"></a>需要和 OTP 中 Obfu_MRK1 的值保持一致。安全服务器上生成的随机数，为 16 字节 16 进制数。</p>
</td>
</tr>
</tbody>
</table>

## 安全模拟配置项<a name="ZH-CN_TOPIC_0000001787535154"></a>

SCS\_simulate 字段的子配置项。

<a name="table7244137175815"></a>
<table><thead align="left"><tr id="row162441975581"><th class="cellrowborder" valign="top" width="19.78%" id="mcps1.1.3.1.1"><p id="p12394151683819"><a name="p12394151683819"></a><a name="p12394151683819"></a>配置项</p>
</th>
<th class="cellrowborder" valign="top" width="80.22%" id="mcps1.1.3.1.2"><p id="p1824418720589"><a name="p1824418720589"></a><a name="p1824418720589"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row524417775817"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p16121324191011"><a name="p16121324191011"></a><a name="p16121324191011"></a>REE_verify_simulate</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p191020581956"><a name="p191020581956"></a><a name="p191020581956"></a>REE 验签模拟模式标记。</p>
<a name="ul58641118162"></a><a name="ul58641118162"></a><ul id="ul58641118162"><li>0x2A13C812，使能。</li><li>其他，不使能。</li></ul>
</td>
</tr>
<tr id="row115024458103"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p18502164531015"><a name="p18502164531015"></a><a name="p18502164531015"></a>TEE_verify_simulate</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p5754185215102"><a name="p5754185215102"></a><a name="p5754185215102"></a>TEE 验签模拟模式标记。</p>
<a name="ul67547521106"></a><a name="ul67547521106"></a><ul id="ul67547521106"><li>0x2A13C812，使能。</li><li>其他，不使能。</li></ul>
</td>
</tr>
<tr id="row8168134912494"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p16390230191616"><a name="p16390230191616"></a><a name="p16390230191616"></a>GSL_code_enc_flag</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p339019306165"><a name="p339019306165"></a><a name="p339019306165"></a>GSL code 加解密模拟模式标记。</p>
<a name="ul1420953217205"></a><a name="ul1420953217205"></a><ul id="ul1420953217205"><li>0x3C7896E1，不使能。</li><li>其他，使能。</li></ul>
</td>
</tr>
<tr id="row1781175844914"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p2066212491612"><a name="p2066212491612"></a><a name="p2066212491612"></a>uboot_code_enc_flag</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p1466332415166"><a name="p1466332415166"></a><a name="p1466332415166"></a>Uboot code 加解密模拟模式标记。</p>
<a name="ul27611157142111"></a><a name="ul27611157142111"></a><ul id="ul27611157142111"><li>0x3C7896E1，不使能。</li><li>其他，使能。</li></ul>
</td>
</tr>
<tr id="row936519313545"><td class="cellrowborder" valign="top" width="19.78%" headers="mcps1.1.3.1.1 "><p id="p1022932555316"><a name="p1022932555316"></a><a name="p1022932555316"></a>TEEOS_ATF_enc_flag</p>
</td>
<td class="cellrowborder" valign="top" width="80.22%" headers="mcps1.1.3.1.2 "><p id="p14608182025314"><a name="p14608182025314"></a><a name="p14608182025314"></a>TEEOS code和AFT code 加解密模拟模式标记。</p>
<a name="ul15608320195314"></a><a name="ul15608320195314"></a><ul id="ul15608320195314"><li>0x3C7896E1，不使能。</li><li>其他，使能。</li></ul>
</td>
</tr>
</tbody>
</table>

# 内核及文件系统安全启动校验<a name="ZH-CN_TOPIC_0000001876533885"></a>

该方案是基于上述安全启动方案的特性，在U-Boot验签通过后，再通过在U-Boot上实现验签内核的功能。前一阶段系统引导下一阶段系统前，先对待启动系统进行验签，如果验签成功，再启动Linux系统，否则系统启动失败。验签机制可以保证系统镜像的完整性，如果镜像被篡改或损坏，系统将不会被启动。

-   **[安全镜像结构](#ZH-CN_TOPIC_0000001829734676)**  

-   **[安全启动流程](#ZH-CN_TOPIC_0000001876614105)**  

-   **[安全镜像制作指导](#ZH-CN_TOPIC_0000001829894440)**  

-   **[U-Boot 支持安全启动配置](#ZH-CN_TOPIC_0000001876533889)**  

## 安全镜像结构<a name="ZH-CN_TOPIC_0000001829734676"></a>

安全镜像由 Key Area、Code Info Area 和原始镜像三部分组成，如[图1](#fig5122442121510)所示。

**图 1**  安全镜像结构图<a name="fig5122442121510"></a>  
![](figures/安全镜像结构图.png "安全镜像结构图")

1.  Key Area 保存了 External Public Key和对 Key Area Body 区域的签名，该区域使用 U-Boot 代码中的 Root Public Key进行验签来保证其完整性。
2.  Code Info Area 里保存了原始镜像的hash值和对Code Info Area Body区域的签名，该区域使用Key Area中的 External Public Key 进行验签来保证其完整性。
3.  Code Area 为原始镜像，该区域通过计算其 hash 值，与 Code Info Area 中保存的 hash 值进行比较来保证其完整性。

>![](public_sys-resources/icon-warning.gif) **警告：** 
>reserved4 区域未经过校验，因此无法保证其数据完整性，在该区域中不应该保存任何有效信息。

## 安全启动流程<a name="ZH-CN_TOPIC_0000001876614105"></a>

本节只描述 U-Boot 校验内核的流程，如[图1](#fig387218539179)所示。若存在其他类型的镜像需要校验（如文件系统），可以参照该流程进行设计，本文不进行说明。

**图 1**  U-Boot 校验内核流程<a name="fig387218539179"></a>  
![](figures/U-Boot-校验内核流程.png "U-Boot-校验内核流程")

## 安全镜像制作指导<a name="ZH-CN_TOPIC_0000001829894440"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>当前的Verify Boot功能支持RSA3072+SHA256，以及SM2+SM3验签。

-   **[rsa验签镜像制作](#ZH-CN_TOPIC_0000002260834785)**  

-   **[国密sm2+sm3验签镜像制作](#ZH-CN_TOPIC_0000002225805130)**  

### rsa验签镜像制作<a name="ZH-CN_TOPIC_0000002260834785"></a>

本节提供通过shell命令完成安全镜像制作，以 kernel.bin 镜像为例，最终得到安全镜像 kernel\_sign.bin。

建议用户新建一个目录，将编译的镜像ulmage重命名为kernel.bin，拷贝到新建目录下，执行以下命令，用于生成rsa验签镜像。

1.  生成两个私钥文件

    ```
    openssl genrsa -out root_private_key.pem 3072;
    openssl genrsa -out extern_private_key.pem 3072;
    ```

2.  制作 Key Area 镜像

    ```
    dd if=/dev/zero of=image_key_area_1.bin count=252 bs=1
    openssl rsa -in extern_private_key.pem -modulus -noout | sed 's/Modulus=//'| xxd -r -p > modulus.bin
    echo "00010001"| xxd -r -p > exponent.bin
    cat image_key_area_1.bin modulus.bin exponent.bin > image_key_area_body.bin
    openssl dgst -sha256 -sigopt rsa_padding_mode:pss -sign root_private_key.pem -out image_key_area_signature.bin image_key_area_body.bin
    cat image_key_area_body.bin image_key_area_signature.bin > image_key_area.bin
    ```

3.  制作 Code Info Area 镜像

    ```
    dd if=/dev/zero of=code_info_area_1.bin count=36 bs=1
    printf "%08x" $(wc -c < kernel.bin) | sed -r 's/(..)(..)(..)(..)/\4\3\2\1/g' | xxd -r -ps > code_area_len.bin
    sha256sum kernel.bin | awk '{printf $1}' | xxd -r -ps > code_area_hash.bin
    dd if=/dev/zero of=code_info_area_2.bin count=184 bs=1
    cat code_info_area_1.bin code_area_len.bin code_area_hash.bin code_info_area_2.bin > code_info_area_body.bin
    openssl dgst -sha256 -sigopt rsa_padding_mode:pss -sign extern_private_key.pem -out code_info_area_signature.bin code_info_area_body.bin
    dd if=/dev/zero of=sig_code_info_ext.bin count=384 bs=1
    cat code_info_area_body.bin code_info_area_signature.bin sig_code_info_ext.bin > code_info_area.bin
    ```

4.  制作最终签名镜像

    ```
    cat image_key_area.bin code_info_area.bin kernel.bin > kernel_sign.bin
    ```

### 国密sm2+sm3验签镜像制作<a name="ZH-CN_TOPIC_0000002225805130"></a>

本节提供通过python脚本完成安全镜像制作，以 ulmage 镜像为例，最终得到安全镜像 kernel\_image.bin。

解压版本SDK包Hi35xxVxxx\_SDK\_Vx.x.x.x\_xxx.tgz后，执行./sdk.unpack。

1.  编译镜像

    ```
    cd boards/dmeb
    make gslboot_build DEBUG=1 -j
    make kernel DEBUG=1 -j
    ```

    将生成的ulmage拷贝到tools/pc/image\_tool/input目录下

2.  制作安全镜像。
    1.  将boards/dmeb/components/verify\_boot\_script/目录下的verify\_boot\_quick\_build.py文件拷贝到tools/pc/image\_tool/oem目录下。
    2.  服务器中执行以下命令用于生成签名镜像。

        ```
        cd tools/pc/image_tool/
        python oem/verify_boot_quick_build.py
        ```

    1.  如果没有提前放置公私钥，会创建目录pub\_private\_key，并生成以下公钥对和私钥对。

        ```
        kernel_external_pub_key.pem 
        kernel_external_private_key.pem
        kernel_root_pub_key.pem
        kernel_root_private_key.pem
        ```

        签名加密后的kernel镜像是image\_tool/image/oem/kernel\_image.bin

        执行xxd -i oem/tmp/kernel\_external\_pubkey.bin 打印出公钥，此公钥需要填入verify\_boot.c的g\_root\_pub\_key中。

## U-Boot 支持安全启动配置<a name="ZH-CN_TOPIC_0000001876533889"></a>

1.  编译 U-Boot 时添加 Verify Boot 支持

    在编译 U-Boot 时执行 make ARCH=arm menuconfig 命令进入配置选择页面，依次进入 Product ---\> verify boot enable，按 Y 选中保存并退出。

    ```
    cd open_source/u-boot/u-boot-2022.07
    cp configs/hi35xxvxxx_debug_defconfig .config
    make ARCH=arm menuconfig  //使能product下的verify boot enable
    cp .config configs/hi35xxvxxx_debug_defconfig   //拷贝.config文件为默认配置文件
    ```

2.  在 U-Boot 代码中填入 Root Public Key 公钥

    修改 Hi35xxVxxx\_SDK\_Vx.x.x.x/open\_source/u-boot/u-boot-2022.07/product/verify\_boot/verify\_boot.c 文件，非国密安全启动将 root\_private\_key.pem 中的公钥对（N，E）填入 g\_root\_pub\_key 数组；国密安全启动将kernel\_external\_pubkey.bin公钥填入g\_root\_pub\_key 数组。

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >-   可使用 openssl rsa -in root\_private\_key.pem -modulus -noout | sed 's/Modulus=//'| xxd -r -p \> modulus.bin 从私钥中导出 N，E 的值固定为 4 Bytes 的 \{0x00, 0x01, 0x00, 0x01\}，打印N的命令为xxd -i modulus.bin
    >-   RSA算法支持二级校验，保证Key Area和Code Info Area区域的完整性，Key Area验签需要开启宏CONFIG\_VERIFY\_KEY\_AREA\_SUPPORT，开启目录：Hi3511CV100\_SDK\_Vx.x.x.x/open\_source/u-boot/u-boot-2022.07/product/verify\_boot/Makefile
    >-   国密算法只支持一级校验，保证Code Info Area区域的完整性，执行xxd -i oem/tmp/kernel\_external\_pubkey.bin 打印出公钥

3.  重新编译 U-Boot 即可。

上述步骤编译的 U-Boot 镜像会增加一条 verify\_boot 命令，需要修改 bootcmd 才能最终开启安全启动功能。

bootcmd 修改参考如下（以 kernel 镜像为例，flash 介质为 spi nor，其位于 flash 1M 偏移，大小为 4M）：

不开启安全启动时，bootcmd 命令为：sf probe 0; sf read 0x41000000 0x100000 0x400000; bootm 0x41000000;

开启安全启动后，bootcmd 命令应该修改为：sf probe 0; sf read 0x41000000 0x100000 0x400000; verify\_boot kernel 0x41000000; bootm 0x41000800;

修改点主要是两个地方：

1.  将镜像从 flash 读到 ddr 后，需要先使用 verify\_boot 命令传入两个参数（镜像名和 ddr 地址），该命令会校验位于该 ddr 地址的镜像的合法性，若校验不通过则系统复位。
2.  bootm 启动地址需要增加 0x800 的偏移，因为支持安全启动后，镜像会增加 0x800 的镜像头信息。

>![](public_sys-resources/icon-warning.gif) **警告：** 
>调试时可以在 U-Boot 命令行中修改 bootcmd 命令，但在量产版本中不允许启动时进入 U-Boot 命令行，必须将 bootcmd命令在 U-Boot 编译时配置好。

# 内核及文件系统安全启动验签方案参考<a name="ZH-CN_TOPIC_0000001787535194"></a>

该参考方案是基于上述安全启动方案的特性，在U-Boot验签通过后，再通过在U-Boot上实现验签内核的功能。前一阶段系统引导下一阶段系统前，先对待启动系统进行验签，如果验签成功，再启动Linux系统，否则系统启动失败。验签机制可以保证系统镜像的完整性，如果镜像被篡改或损坏，系统将不会被启动。

-   **[安全启动流程](#ZH-CN_TOPIC_0000001787694782)**  

-   **[附验证信息U-Boot镜像结构](#ZH-CN_TOPIC_0000001787694790)**  

-   **[安全Kernel镜像结构](#ZH-CN_TOPIC_0000001787535230)**  

-   **[功能实现](#ZH-CN_TOPIC_0000001834294377)**  

## 安全启动流程<a name="ZH-CN_TOPIC_0000001787694782"></a>

本文中描述的只涉及BOOTROM验签后启动U-Boot，U-Boot验签后启动Kernel，如[图1](#_fig135231753812)所示。其它文件系统等的验签流程，以及相关数据加解密保护可参照这种模式进行设计开发，本文不进行说明。

方案在制作非安全的U-Boot原始镜像先使其镜像大小16字节对齐，对齐之后再往Boot原始镜像上追加内核的安全验签公钥Key的信息等信息至镜像尾部，再通过“[启动镜像制作流程](#ZH-CN_TOPIC_0000001787694838)”对追加信息后U-Boot生成新的安全启动镜像。

**图 1**  内核及文件系统启动验签流程框图<a name="_fig135231753812"></a>  
![](figures/内核及文件系统启动验签流程框图.png "内核及文件系统启动验签流程框图")

安全启动验签流程涉及的哈希值计算、非对称RSA加解密，请自行查询相关资料，本文不再进行说明。如果需要进一步开发加解密功能，可了解其它加密算法，例如对称AES加密算法。

## 附验证信息U-Boot镜像结构<a name="ZH-CN_TOPIC_0000001787694790"></a>

附验证信息的U-Boot镜像结构如[图1](#_fig13141855185214)所示。在U-Boot镜像尾部追加Kernel相关安全信息，再将带Kernel验证信息的U-Boot镜像制作成安全启动镜像。

**图 1**  附验证信息U-Boot镜像结构<a name="_fig13141855185214"></a>  
![](figures/附验证信息U-Boot镜像结构.png "附验证信息U-Boot镜像结构")

## 安全Kernel镜像结构<a name="ZH-CN_TOPIC_0000001787535230"></a>

安全Kernel镜像由头部信息、Kernel镜像和签名信息等组成，如[图1](#_fig47919505579)所示。在原有Kernel镜像结构进行拼接，其中Kernel镜像为压缩镜像。Kernel验签使用的RSA公钥信息保存在U-Boot原始镜像中，随安全镜像一起整合成安全启动镜像。

**图 1**  安全Kernel镜像结构图<a name="_fig47919505579"></a>  
![](figures/安全Kernel镜像结构图.png "安全Kernel镜像结构图")

## 功能实现<a name="ZH-CN_TOPIC_0000001834294377"></a>

U-Boot验签Kernel部分功能实现请参考《安全子系统 API 参考》文档“RSA签名及验签使用流程”章节调用相应API接口实现。

# 安全Boot 镜像备份功能<a name="ZH-CN_TOPIC_0000001787535202"></a>

Boot 镜像备份指的是在介质中存放两个Boot 镜像，其中从0地址开始的第一个Boot分区为主分区，第二个Boot分区为备份分区，当主Boot 镜像校验失败（包括key、gsl、uboot区域）后，便软复位从介质中搜寻备份分区起始地址标志，匹配成功后重新从备份分区启动。

如需使用安全 Boot 镜像备份功能，请先烧写安全 Boot备份启动对应的OTP。OTP定义详见《Hi35xxVxxx 安全子系统使用说明》的OTP章节中“boot\_backup\_enable”字段。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>-   仅支持备份1个  **安全**Boot Image，且备份Boot Image需放置在主Boot Image之后。
>-   当存储介质为Flash时，备份镜像最大SIZE:512KB；当存储介质为emmc时，备份镜像最大SIZE:2M。
>-   烧写的备份 Boot Image 起始地址要求64K对齐。
>-   当存储介质为spi nand时，第一个block不能擦除或者损坏。

# 多Boot表格功能<a name="ZH-CN_TOPIC_0000001787694846"></a>

在镜像制作工具中配置多个boot表格（见 Boot 表格 Info 区配置项）。并修改 gsl/boot/board\_type.c代码中多表格函数钩子get\_board\_param\_index\(\) 实现一个镜像适配多种板型。

下面以demo板为例进行使用说明：

1.  boot\_param\_file0-7为镜像脚本工具中.json文件配置项，位于配置文件boards/dmeb/tools/pc/image\_tool/oem/quick\_build\_config.json中，即SDK版本包默认编译的非安场景配置文件；另外同级目录下的quick\_build\_secure\_boot\_config.json为安全non-TEE场景使用，quick\_build\_tee\_config.json为安全TEE场景使用，请按需选择。
2.  指定单个表格文件路径方法

    例如配置"boot\_param\_file7": "./input/reg\_info.bin"，需要将表格文件reg\_info.bin放入镜像工具相对路径boards/dmeb/tools/pc/image\_tool/input中，编译时会自动编译进入boot\_image.bin中，也可以指定为表格文件的绝对路径，请按需配置。

3.  指定多个表格文件路径方法

    例如同时配置3个表格："boot\_param\_file0": "./input/reg\_info0.bin"，"boot\_param\_file3": "./input/reg\_info3.bin"，"boot\_param\_file7": "./input/reg\_info7.bin"，编译时reg\_info0.bin、reg\_info3.bin，reg\_info7.bin 3个表格都会自动编译进入boot\_image.bin中；也可以指定为表格文件的绝对路径，请按需设置。

4.  总体示例

    如在镜像表格文件配置项中boot\_param\_file0和boot\_param\_file7给定了boot表格路径，当配置get\_board\_param\_index\(\)的返回值为0，则启动时会选择boot\_param\_file0对应的boot表格，当配置get\_board\_param\_index\(\)的返回值为7，则启动时会选择boot\_param\_file7对应的boot表格。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>-   boot表格个数最大不超过8个，boot表格bin文件大小最大不超过15KB。
>-   以上json文件修改只能修改规定预留区域，即双引号内预留的填充区，不能删除或增加行数，否则会存在编译表格镜像与拨码不匹配问题。

# 维护模式<a name="ZH-CN_TOPIC_0000001787535198"></a>

维护模式适用于海思需要在OEM设备上调试安全设备的情况。该设备已经被OEM烧写了根公钥，避免每次重烧镜像都需要 OEM 重新签名。调试 key 和 DIE\_ID（每个芯片有唯一的 DIE\_ID） 绑定，保证调试 key无法在设备间共用。调试结束后 OEM 重烧 OTP 使海思调试 key 失效。此模式可以解决在调试场景下海思和 OEM 之间互信的问题。

**图 1**  维护模式镜像制作<a name="fig47866162012"></a>  
![](figures/维护模式镜像制作.png "维护模式镜像制作")

如[图1](#fig47866162012)所示。海思会根据实际情况提供 GSL，U-Boot，TEE OS 的调试外部公钥。

OEM 拿到调试外部公钥后使用镜像制作工具生成维护模式镜像。启用维护模式需要参考[维护模式相关配置项](#ZH-CN_TOPIC_0000001834294389)  中的描述，打开对应选项。镜像中的 DIE ID，维护模式标记，KEY 区版本，海思调试公钥被一起验签，海思无法篡改。

结束调试后，OEM 根据实际情况来烧写以下 OTP失效海思调试公钥：

-   tee\_boot\_ver：对应 GSL 外部公钥
-   ree\_boot\_ver：对应 U-Boot 外部公钥
-   tee\_os\_ver：对应 TEE OS 外部公钥

失效原理请参考[版本防回滚](#ZH-CN_TOPIC_0000001787694866)，OTP 烧写请参考《Hi35xxVxxx 安全子系统使用说明》。

注意：开启第三方验签的设备无法使用维护模式。

# 错误码<a name="ZH-CN_TOPIC_0000001787694766"></a>

-   **[BOOTROM部分](#ZH-CN_TOPIC_0000001834294409)**  

-   **[GSL部分](#ZH-CN_TOPIC_0000001834294353)**  

## BOOTROM部分<a name="ZH-CN_TOPIC_0000001834294409"></a>

<a name="table10298354113015"></a>
<table><thead align="left"><tr id="row19348115410304"><th class="cellrowborder" valign="top" width="7.380000000000001%" id="mcps1.1.4.1.1"><p id="p434816548301"><a name="p434816548301"></a><a name="p434816548301"></a>错误码</p>
</th>
<th class="cellrowborder" valign="top" width="24.5%" id="mcps1.1.4.1.2"><p id="p14348154103012"><a name="p14348154103012"></a><a name="p14348154103012"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="68.12%" id="mcps1.1.4.1.3"><p id="p123485549308"><a name="p123485549308"></a><a name="p123485549308"></a>排查方向</p>
</th>
</tr>
</thead>
<tbody><tr id="row134855463015"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p163485542303"><a name="p163485542303"></a><a name="p163485542303"></a>3</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p203481554173016"><a name="p203481554173016"></a><a name="p203481554173016"></a>检测启动介质或检测uart、usb失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p1334855473010"><a name="p1334855473010"></a><a name="p1334855473010"></a>1.该错误码对应串口打印信息“no device”</p>
<p id="p33481854113017"><a name="p33481854113017"></a><a name="p33481854113017"></a>2.说明没有检测到 eMMC、FLASH、SD等启动介质，且没有选择UART、USB烧写方式,请检查拨码是否正确</p>
</td>
</tr>
<tr id="row1348254123011"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p16348115403014"><a name="p16348115403014"></a><a name="p16348115403014"></a>5</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p2034915416304"><a name="p2034915416304"></a><a name="p2034915416304"></a>UART下载镜像失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p1634914546302"><a name="p1634914546302"></a><a name="p1634914546302"></a>请确认gsl代码大小是否增加，应小于64KB</p>
</td>
</tr>
<tr id="row33495549305"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p16349145414301"><a name="p16349145414301"></a><a name="p16349145414301"></a>6</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p9349054203012"><a name="p9349054203012"></a><a name="p9349054203012"></a>UART下载镜像失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p3349115483016"><a name="p3349115483016"></a><a name="p3349115483016"></a>请确认镜像gsl info区相关字段是否存在异常</p>
</td>
</tr>
<tr id="row7349354183016"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p193491354113020"><a name="p193491354113020"></a><a name="p193491354113020"></a>7</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p3349554193015"><a name="p3349554193015"></a><a name="p3349554193015"></a>SD下载镜像失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p1934914542303"><a name="p1934914542303"></a><a name="p1934914542303"></a>请检查SD格式化工具是否为mkdosfs</p>
</td>
</tr>
<tr id="row19349155410303"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p2349125415306"><a name="p2349125415306"></a><a name="p2349125415306"></a>8</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p9349175473014"><a name="p9349175473014"></a><a name="p9349175473014"></a>SD下载GSL CODE失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p1349175411306"><a name="p1349175411306"></a><a name="p1349175411306"></a>请检查SD格式化工具是否为mkdosfs</p>
</td>
</tr>
<tr id="row73491254103013"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p834925463015"><a name="p834925463015"></a><a name="p834925463015"></a>9</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p5349135423012"><a name="p5349135423012"></a><a name="p5349135423012"></a>USB下载镜像失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p103491254153012"><a name="p103491254153012"></a><a name="p103491254153012"></a>请确认gsl代码大小是否增加，应小于64KB</p>
</td>
</tr>
<tr id="row53491554103012"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p15349105418302"><a name="p15349105418302"></a><a name="p15349105418302"></a>10</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p13349154153013"><a name="p13349154153013"></a><a name="p13349154153013"></a>USB下载镜像失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p1734935419303"><a name="p1734935419303"></a><a name="p1734935419303"></a>请确认镜像gsl info区相关字段是否存在异常</p>
</td>
</tr>
<tr id="row143504541303"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p93501454193013"><a name="p93501454193013"></a><a name="p93501454193013"></a>11</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p1535020549304"><a name="p1535020549304"></a><a name="p1535020549304"></a>FLASH介质启动，查找镜像位置失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p33501154173017"><a name="p33501154173017"></a><a name="p33501154173017"></a>请确认备份镜像是否烧写正确</p>
</td>
</tr>
<tr id="row2035017542309"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p73501554123019"><a name="p73501554123019"></a><a name="p73501554123019"></a>12</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p1935065473018"><a name="p1935065473018"></a><a name="p1935065473018"></a>FLASH下载镜像失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p1035155423019"><a name="p1035155423019"></a><a name="p1035155423019"></a>请检查FLASH介质及其相关硬件环境</p>
</td>
</tr>
<tr id="row1735165414306"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p11351185403018"><a name="p11351185403018"></a><a name="p11351185403018"></a>51</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p163511354183011"><a name="p163511354183011"></a><a name="p163511354183011"></a>fmc提频失败，按24Mhz启动</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p19351145419301"><a name="p19351145419301"></a><a name="p19351145419301"></a>请检查镜像工具提频相关参数是否正确</p>
</td>
</tr>
<tr id="row133511454203014"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p12351454103016"><a name="p12351454103016"></a><a name="p12351454103016"></a>52</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p935175493014"><a name="p935175493014"></a><a name="p935175493014"></a>fmc提频失败，按24Mhz启动</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p23515541306"><a name="p23515541306"></a><a name="p23515541306"></a>请检查FLASH介质及其相关硬件环境</p>
</td>
</tr>
<tr id="row1535155419309"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p113516541304"><a name="p113516541304"></a><a name="p113516541304"></a>53</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p635175410306"><a name="p635175410306"></a><a name="p635175410306"></a>fmc提频失败，按24Mhz启动</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p935165493010"><a name="p935165493010"></a><a name="p935165493010"></a>请检查镜像工具提频相关参数是否正确</p>
</td>
</tr>
<tr id="row1935110546300"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p15351135416301"><a name="p15351135416301"></a><a name="p15351135416301"></a>54</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p2035105443013"><a name="p2035105443013"></a><a name="p2035105443013"></a>FLASH下载GSL CODE失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p143511454163019"><a name="p143511454163019"></a><a name="p143511454163019"></a>1.FMC提频场景：请确认FLASH器件是否支持75Mhz</p>
<p id="p935145453010"><a name="p935145453010"></a><a name="p935145453010"></a>2.FMC非提频场景(默认不提频)：请检查FLASH介质及其相关硬件环境</p>
</td>
</tr>
<tr id="row6351054203010"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p173511154103014"><a name="p173511154103014"></a><a name="p173511154103014"></a>13</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p16351155423014"><a name="p16351155423014"></a><a name="p16351155423014"></a>EMMC介质启动，查找镜像位置失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p535125413300"><a name="p535125413300"></a><a name="p535125413300"></a>请确认备份镜像是否烧写正确</p>
</td>
</tr>
<tr id="row1335175433013"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p23513547302"><a name="p23513547302"></a><a name="p23513547302"></a>14</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p12351354183015"><a name="p12351354183015"></a><a name="p12351354183015"></a>EMMC下载镜像失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p6351175483011"><a name="p6351175483011"></a><a name="p6351175483011"></a>请检查eMMC介质及其相关硬件环境</p>
</td>
</tr>
<tr id="row113512540302"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p1135135423012"><a name="p1135135423012"></a><a name="p1135135423012"></a>55</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p9351135413016"><a name="p9351135413016"></a><a name="p9351135413016"></a>EMMC下载GSL CODE失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p10351165473018"><a name="p10351165473018"></a><a name="p10351165473018"></a>请检查eMMC介质及其相关硬件环境</p>
</td>
</tr>
<tr id="row2351195453016"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p13352175483014"><a name="p13352175483014"></a><a name="p13352175483014"></a>56</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p19352195423015"><a name="p19352195423015"></a><a name="p19352195423015"></a>下载GSL CODE失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p1035275433014"><a name="p1035275433014"></a><a name="p1035275433014"></a>请参考eMMC、FLASH下载失败错误码</p>
</td>
</tr>
<tr id="row193522540305"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p1035215545303"><a name="p1035215545303"></a><a name="p1035215545303"></a>15</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p835285443019"><a name="p835285443019"></a><a name="p835285443019"></a>下载镜像失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p0352654143014"><a name="p0352654143014"></a><a name="p0352654143014"></a>请参考eMMC、FLASH、SD、UART、USB下载失败错误码</p>
</td>
</tr>
<tr id="row1435265443016"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p19352185403014"><a name="p19352185403014"></a><a name="p19352185403014"></a>42</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p835215548309"><a name="p835215548309"></a><a name="p835215548309"></a>GSL KEY区校验失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p1335215413309"><a name="p1335215413309"></a><a name="p1335215413309"></a>1.请检查gsl key区数据签名结果是否正确</p>
<p id="p1352954153019"><a name="p1352954153019"></a><a name="p1352954153019"></a>2.请检查gsl key区数据字段是否正确</p>
</td>
</tr>
<tr id="row43521354143017"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p7352554173015"><a name="p7352554173015"></a><a name="p7352554173015"></a>50</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p1635215433013"><a name="p1635215433013"></a><a name="p1635215433013"></a>GSL INFO区校验失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p635220548302"><a name="p635220548302"></a><a name="p635220548302"></a>1.请检查gsl info区数据签名结果是否正确</p>
<p id="p103521454163013"><a name="p103521454163013"></a><a name="p103521454163013"></a>2.请检查gsl info区数据字段是否正确</p>
</td>
</tr>
<tr id="row17352195403011"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p7352254123018"><a name="p7352254123018"></a><a name="p7352254123018"></a>60</p>
</td>
<td class="cellrowborder" valign="top" width="24.5%" headers="mcps1.1.4.1.2 "><p id="p113521354173011"><a name="p113521354173011"></a><a name="p113521354173011"></a>GSL CODE校验失败</p>
</td>
<td class="cellrowborder" valign="top" width="68.12%" headers="mcps1.1.4.1.3 "><p id="p1435213541306"><a name="p1435213541306"></a><a name="p1435213541306"></a>1.如果为加密场景，请先检查gsl code区加密结果是否正确</p>
<p id="p635265443013"><a name="p635265443013"></a><a name="p635265443013"></a>2.请检查gsl code区hash结果是否正确</p>
</td>
</tr>
</tbody>
</table>

## GSL部分<a name="ZH-CN_TOPIC_0000001834294353"></a>

<a name="table3973133142815"></a>
<table><thead align="left"><tr id="row221183411280"><th class="cellrowborder" valign="top" width="7.380000000000001%" id="mcps1.1.4.1.1"><p id="p192118348280"><a name="p192118348280"></a><a name="p192118348280"></a>错误码</p>
</th>
<th class="cellrowborder" valign="top" width="24.83%" id="mcps1.1.4.1.2"><p id="p9214342287"><a name="p9214342287"></a><a name="p9214342287"></a>含义</p>
</th>
<th class="cellrowborder" valign="top" width="67.78999999999999%" id="mcps1.1.4.1.3"><p id="p1521183414286"><a name="p1521183414286"></a><a name="p1521183414286"></a>排查方向</p>
</th>
</tr>
</thead>
<tbody><tr id="row1621334142812"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p142193414289"><a name="p142193414289"></a><a name="p142193414289"></a>62</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p112193462816"><a name="p112193462816"></a><a name="p112193462816"></a>栈保护检查报错</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><p id="p182153482818"><a name="p182153482818"></a><a name="p182153482818"></a>-</p>
</td>
</tr>
<tr id="row1021183415286"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p182153418284"><a name="p182153418284"></a><a name="p182153418284"></a>63</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p621934102817"><a name="p621934102817"></a><a name="p621934102817"></a>检测启动介质或检测uart、usb失败</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><p id="p521103415284"><a name="p521103415284"></a><a name="p521103415284"></a>说明没有检测到eMMC、FLASH、 SD等启动介质，且没有选择UART、USB烧写方式,请检查启动类型寄存器(0x1102031c)参数是否OK</p>
</td>
</tr>
<tr id="row192114344286"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p321183402811"><a name="p321183402811"></a><a name="p321183402811"></a>64</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p1721113420287"><a name="p1721113420287"></a><a name="p1721113420287"></a>SDIO设备状态检查错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><p id="p22153422817"><a name="p22153422817"></a><a name="p22153422817"></a>请检查SD卡设备是否存在异常</p>
</td>
</tr>
<tr id="row1321534142815"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p22120346282"><a name="p22120346282"></a><a name="p22120346282"></a>65</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p1022183442813"><a name="p1022183442813"></a><a name="p1022183442813"></a>从uart下载uboot key与boot表格失败</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><p id="p42219344285"><a name="p42219344285"></a><a name="p42219344285"></a>请检查boot表格(DDR 表格)长度是否超过15KB</p>
</td>
</tr>
<tr id="row12224340281"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p1022113462810"><a name="p1022113462810"></a><a name="p1022113462810"></a>66</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p132212341283"><a name="p132212341283"></a><a name="p132212341283"></a>从USB下载uboot key与boot表格失败</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><p id="p2227346287"><a name="p2227346287"></a><a name="p2227346287"></a>请检查boot表格(DDR 表格)长度是否超过15KB</p>
</td>
</tr>
<tr id="row202203418286"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p202233416283"><a name="p202233416283"></a><a name="p202233416283"></a>67</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p1722934142815"><a name="p1722934142815"></a><a name="p1722934142815"></a>uboot key区与boot表格数据长度错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><p id="p14221034142815"><a name="p14221034142815"></a><a name="p14221034142815"></a>请检查镜像param info区相关字段是否存在异常</p>
</td>
</tr>
<tr id="row1222634102814"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p722193411284"><a name="p722193411284"></a><a name="p722193411284"></a>68</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p322193492816"><a name="p322193492816"></a><a name="p322193492816"></a>uboot info区与uboot code区数据长度错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><p id="p82273482816"><a name="p82273482816"></a><a name="p82273482816"></a>请检查镜像uboot info区相关字段是否存在异常</p>
</td>
</tr>
<tr id="row142273422818"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p6226342288"><a name="p6226342288"></a><a name="p6226342288"></a>101</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p522153442818"><a name="p522153442818"></a><a name="p522153442818"></a>boot表格数量参数错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><p id="p72215349289"><a name="p72215349289"></a><a name="p72215349289"></a>请检查镜像param info区boot 表格数量字段是否存在异常</p>
</td>
</tr>
<tr id="row522113412282"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p172273462819"><a name="p172273462819"></a><a name="p172273462819"></a>102</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p1322334172812"><a name="p1322334172812"></a><a name="p1322334172812"></a>boot表格长度参数错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><p id="p5222343281"><a name="p5222343281"></a><a name="p5222343281"></a>请检查镜像param info区boot 表格长度字段是否存在异常</p>
</td>
</tr>
<tr id="row1322434172810"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p1022183413280"><a name="p1022183413280"></a><a name="p1022183413280"></a>104</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p192253472812"><a name="p192253472812"></a><a name="p192253472812"></a>REE boot key区数据错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><a name="ol14393191713715"></a><a name="ol14393191713715"></a><ol id="ol14393191713715"><li>请检查REE boot key区签名结果是否正常</li><li>请检查REE boot key区数据字段是否正常</li></ol>
</td>
</tr>
<tr id="row14221334182812"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p202273422817"><a name="p202273422817"></a><a name="p202273422817"></a>105</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p12293412818"><a name="p12293412818"></a><a name="p12293412818"></a>param info区校验错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><a name="ol139401719719"></a><a name="ol139401719719"></a><ol id="ol139401719719"><li>请检查param info区签名结果是否正常</li><li>请检查param info区数据字段是否正常</li></ol>
</td>
</tr>
<tr id="row423123411283"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p1323113482818"><a name="p1323113482818"></a><a name="p1323113482818"></a>106</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p1123153492820"><a name="p1123153492820"></a><a name="p1123153492820"></a>param data区(DDR 表格)校验错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><p id="p132343420288"><a name="p132343420288"></a><a name="p132343420288"></a>请检查param data区hash结果是否正确</p>
</td>
</tr>
<tr id="row172393442815"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p1323153418287"><a name="p1323153418287"></a><a name="p1323153418287"></a>111</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p1023103432816"><a name="p1023103432816"></a><a name="p1023103432816"></a>从uart下载uboot info与uboot code失败</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><a name="ol1266182610714"></a><a name="ol1266182610714"></a><ol id="ol1266182610714"><li>请检查boot表格(DDR表格)是否存在异常</li><li>请检查镜像uboot code区是否有增加，应小于1M</li></ol>
</td>
</tr>
<tr id="row9238348286"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p723183452812"><a name="p723183452812"></a><a name="p723183452812"></a>112</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p102310345280"><a name="p102310345280"></a><a name="p102310345280"></a>从usb下载uboot info与uboot code失败</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><a name="ol226616261976"></a><a name="ol226616261976"></a><ol id="ol226616261976"><li>请检查boot表格(DDR表格)是否存在异常</li><li>请检查镜像uboot code区是否有增加，应小于1M</li></ol>
</td>
</tr>
<tr id="row423133442815"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p152314348281"><a name="p152314348281"></a><a name="p152314348281"></a>113</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p18231434102817"><a name="p18231434102817"></a><a name="p18231434102817"></a>uboot info区校验错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><a name="ol1926613264713"></a><a name="ol1926613264713"></a><ol id="ol1926613264713"><li>请检查uboot info区数据签名结果是否正确</li><li>请检查uboot info区数据字段是否正确</li></ol>
</td>
</tr>
<tr id="row92312344282"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p1323193418282"><a name="p1323193418282"></a><a name="p1323193418282"></a>114</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p1323143415285"><a name="p1323143415285"></a><a name="p1323143415285"></a>uboot code区校验错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><a name="ol526662615718"></a><a name="ol526662615718"></a><ol id="ol526662615718"><li>如果为加密场景，请先检查uboot code区加密结果是否正确</li><li>请检查uboot code区hash结果是否正确</li></ol>
</td>
</tr>
<tr id="row122393482810"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p1523103472811"><a name="p1523103472811"></a><a name="p1523103472811"></a>115</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p112313345287"><a name="p112313345287"></a><a name="p112313345287"></a>TEE key区校验错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><a name="ol455824116715"></a><a name="ol455824116715"></a><ol id="ol455824116715"><li>请检查TEE key区数据签名结果是否正确</li><li>请检查TEE key区数据字段是否正确</li></ol>
</td>
</tr>
<tr id="row172493416285"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p1524103472820"><a name="p1524103472820"></a><a name="p1524103472820"></a>116</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p1324153413287"><a name="p1324153413287"></a><a name="p1324153413287"></a>TEE info区校验错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><a name="ol1055818411712"></a><a name="ol1055818411712"></a><ol id="ol1055818411712"><li>请检查TEE info区数据签名结果是否正确</li><li>请检查TEE info区数据字段是否正确</li></ol>
</td>
</tr>
<tr id="row924034142819"><td class="cellrowborder" valign="top" width="7.380000000000001%" headers="mcps1.1.4.1.1 "><p id="p1324143418282"><a name="p1324143418282"></a><a name="p1324143418282"></a>118</p>
</td>
<td class="cellrowborder" valign="top" width="24.83%" headers="mcps1.1.4.1.2 "><p id="p824123411281"><a name="p824123411281"></a><a name="p824123411281"></a>TEEOS code区校验错误</p>
</td>
<td class="cellrowborder" valign="top" width="67.78999999999999%" headers="mcps1.1.4.1.3 "><a name="ol72119551272"></a><a name="ol72119551272"></a><ol id="ol72119551272"><li>如果为加密场景，请先检查TEEOS code区加密结果是否正确</li><li>请检查TEEOS code区hash结果是否正确</li></ol>
</td>
</tr>
</tbody>
</table>

# 缩略语<a name="ZH-CN_TOPIC_0000001787535126"></a>

<a name="table1071mcpsimp"></a>
<table><tbody><tr id="row1076mcpsimp"><td class="cellrowborder" colspan="2" valign="top"><p id="p1078mcpsimp"><a name="p1078mcpsimp"></a><a name="p1078mcpsimp"></a><strong id="b1079mcpsimp"><a name="b1079mcpsimp"></a><a name="b1079mcpsimp"></a>A</strong></p>
</td>
</tr>
<tr id="row1080mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1082mcpsimp"><a name="p1082mcpsimp"></a><a name="p1082mcpsimp"></a>AES</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1084mcpsimp"><a name="p1084mcpsimp"></a><a name="p1084mcpsimp"></a>Advanced Encryption Standard</p>
</td>
</tr>
<tr id="row1085mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1087mcpsimp"><a name="p1087mcpsimp"></a><a name="p1087mcpsimp"></a>ATF</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1089mcpsimp"><a name="p1089mcpsimp"></a><a name="p1089mcpsimp"></a>Arm Trust Firmware</p>
</td>
</tr>
<tr id="row1090mcpsimp"><td class="cellrowborder" colspan="2" valign="top"><p id="p1092mcpsimp"><a name="p1092mcpsimp"></a><a name="p1092mcpsimp"></a><strong id="b1093mcpsimp"><a name="b1093mcpsimp"></a><a name="b1093mcpsimp"></a>C</strong></p>
</td>
</tr>
<tr id="row1094mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1096mcpsimp"><a name="p1096mcpsimp"></a><a name="p1096mcpsimp"></a>CPU</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1098mcpsimp"><a name="p1098mcpsimp"></a><a name="p1098mcpsimp"></a>Central Processing Unit</p>
</td>
</tr>
<tr id="row1099mcpsimp"><td class="cellrowborder" colspan="2" valign="top"><p id="p1101mcpsimp"><a name="p1101mcpsimp"></a><a name="p1101mcpsimp"></a><strong id="b1102mcpsimp"><a name="b1102mcpsimp"></a><a name="b1102mcpsimp"></a>G</strong></p>
</td>
</tr>
<tr id="row1103mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1105mcpsimp"><a name="p1105mcpsimp"></a><a name="p1105mcpsimp"></a>GSL</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1107mcpsimp"><a name="p1107mcpsimp"></a><a name="p1107mcpsimp"></a>Secure Bootloader</p>
</td>
</tr>
<tr id="row1108mcpsimp"><td class="cellrowborder" colspan="2" valign="top"><p id="p1110mcpsimp"><a name="p1110mcpsimp"></a><a name="p1110mcpsimp"></a><strong id="b1111mcpsimp"><a name="b1111mcpsimp"></a><a name="b1111mcpsimp"></a>J</strong></p>
</td>
</tr>
<tr id="row1112mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1114mcpsimp"><a name="p1114mcpsimp"></a><a name="p1114mcpsimp"></a>JTAG</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1116mcpsimp"><a name="p1116mcpsimp"></a><a name="p1116mcpsimp"></a>Joint Test Action Group</p>
</td>
</tr>
<tr id="row1117mcpsimp"><td class="cellrowborder" colspan="2" valign="top"><p id="p1119mcpsimp"><a name="p1119mcpsimp"></a><a name="p1119mcpsimp"></a><strong id="b1120mcpsimp"><a name="b1120mcpsimp"></a><a name="b1120mcpsimp"></a>K</strong></p>
</td>
</tr>
<tr id="row1121mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1123mcpsimp"><a name="p1123mcpsimp"></a><a name="p1123mcpsimp"></a>KeyLadder</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1125mcpsimp"><a name="p1125mcpsimp"></a><a name="p1125mcpsimp"></a>A structured multi-level key mechanism that ensures secure transmission of control words.</p>
</td>
</tr>
<tr id="row1126mcpsimp"><td class="cellrowborder" colspan="2" valign="top"><p id="p1128mcpsimp"><a name="p1128mcpsimp"></a><a name="p1128mcpsimp"></a><strong id="b1129mcpsimp"><a name="b1129mcpsimp"></a><a name="b1129mcpsimp"></a>M</strong></p>
</td>
</tr>
<tr id="row1130mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1132mcpsimp"><a name="p1132mcpsimp"></a><a name="p1132mcpsimp"></a>MCipher</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1134mcpsimp"><a name="p1134mcpsimp"></a><a name="p1134mcpsimp"></a>Multi-channel Cipher module</p>
</td>
</tr>
<tr id="row1135mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1137mcpsimp"><a name="p1137mcpsimp"></a><a name="p1137mcpsimp"></a>MSID</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1139mcpsimp"><a name="p1139mcpsimp"></a><a name="p1139mcpsimp"></a>MarketSegmentID.</p>
</td>
</tr>
<tr id="row1140mcpsimp"><td class="cellrowborder" colspan="2" valign="top"><p id="p1142mcpsimp"><a name="p1142mcpsimp"></a><a name="p1142mcpsimp"></a><strong id="b1143mcpsimp"><a name="b1143mcpsimp"></a><a name="b1143mcpsimp"></a>O</strong></p>
</td>
</tr>
<tr id="row1144mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1146mcpsimp"><a name="p1146mcpsimp"></a><a name="p1146mcpsimp"></a>OS</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1148mcpsimp"><a name="p1148mcpsimp"></a><a name="p1148mcpsimp"></a>Operating System</p>
</td>
</tr>
<tr id="row1149mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1151mcpsimp"><a name="p1151mcpsimp"></a><a name="p1151mcpsimp"></a>OEM</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1153mcpsimp"><a name="p1153mcpsimp"></a><a name="p1153mcpsimp"></a>Original Equipment Manufacturer</p>
</td>
</tr>
<tr id="row1154mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1156mcpsimp"><a name="p1156mcpsimp"></a><a name="p1156mcpsimp"></a>OTP</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1158mcpsimp"><a name="p1158mcpsimp"></a><a name="p1158mcpsimp"></a>One Time Programmable</p>
</td>
</tr>
<tr id="row1159mcpsimp"><td class="cellrowborder" colspan="2" valign="top"><p id="p1161mcpsimp"><a name="p1161mcpsimp"></a><a name="p1161mcpsimp"></a><strong id="b1162mcpsimp"><a name="b1162mcpsimp"></a><a name="b1162mcpsimp"></a>R</strong></p>
</td>
</tr>
<tr id="row1163mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1165mcpsimp"><a name="p1165mcpsimp"></a><a name="p1165mcpsimp"></a>REE</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1167mcpsimp"><a name="p1167mcpsimp"></a><a name="p1167mcpsimp"></a>Rich Execution Environment</p>
</td>
</tr>
<tr id="row1168mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1170mcpsimp"><a name="p1170mcpsimp"></a><a name="p1170mcpsimp"></a>RKP</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1172mcpsimp"><a name="p1172mcpsimp"></a><a name="p1172mcpsimp"></a>Root Key Process</p>
</td>
</tr>
<tr id="row1173mcpsimp"><td class="cellrowborder" colspan="2" valign="top"><p id="p1175mcpsimp"><a name="p1175mcpsimp"></a><a name="p1175mcpsimp"></a><strong id="b1176mcpsimp"><a name="b1176mcpsimp"></a><a name="b1176mcpsimp"></a>S</strong></p>
</td>
</tr>
<tr id="row1177mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1179mcpsimp"><a name="p1179mcpsimp"></a><a name="p1179mcpsimp"></a>SCS</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1181mcpsimp"><a name="p1181mcpsimp"></a><a name="p1181mcpsimp"></a>Secure Chipset Startup</p>
</td>
</tr>
<tr id="row1182mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1184mcpsimp"><a name="p1184mcpsimp"></a><a name="p1184mcpsimp"></a>SMC</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1186mcpsimp"><a name="p1186mcpsimp"></a><a name="p1186mcpsimp"></a>Secure Monitor Call</p>
</td>
</tr>
<tr id="row1187mcpsimp"><td class="cellrowborder" colspan="2" valign="top"><p id="p1189mcpsimp"><a name="p1189mcpsimp"></a><a name="p1189mcpsimp"></a><strong id="b1190mcpsimp"><a name="b1190mcpsimp"></a><a name="b1190mcpsimp"></a>T</strong></p>
</td>
</tr>
<tr id="row1191mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1193mcpsimp"><a name="p1193mcpsimp"></a><a name="p1193mcpsimp"></a>TEE</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1672101812264"><a name="p1672101812264"></a><a name="p1672101812264"></a>Trusted Execution Environment</p>
</td>
</tr>
<tr id="row1196mcpsimp"><td class="cellrowborder" valign="top" width="16%"><p id="p1198mcpsimp"><a name="p1198mcpsimp"></a><a name="p1198mcpsimp"></a>TZASC</p>
</td>
<td class="cellrowborder" valign="top" width="84%"><p id="p1200mcpsimp"><a name="p1200mcpsimp"></a><a name="p1200mcpsimp"></a>Trustzone Address Space Controller</p>
</td>
</tr>
</tbody>
</table>

