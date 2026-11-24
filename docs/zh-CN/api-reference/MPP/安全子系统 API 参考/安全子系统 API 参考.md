---
docs-build.title: 安全子系统 API 参考
---

# 前言<a name="ZH-CN_TOPIC_0000001427652810"></a>

**概述<a name="section4537382116410"></a>**

本文档主要介绍了安全驱动 API 及其用法。

>![](public_sys-resources/icon-note.gif) **说明：** 
>本文以Hi3519DV500为例，未有特殊说明，Hi3516DV500与Hi3519DV500内容完全一致。

**产品版本<a name="section127451910450"></a>**

与本文档相对应的产品版本如下。

<a name="table1083616258458"></a>
<table><thead align="left"><tr id="row785362514458"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p7853162554516"><a name="p7853162554516"></a><a name="p7853162554516"></a>产品名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p1585392510456"><a name="p1585392510456"></a><a name="p1585392510456"></a>产品版本</p>
</th>
</tr>
</thead>
<tbody><tr id="row1853132524515"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p14853425184513"><a name="p14853425184513"></a><a name="p14853425184513"></a>Hi3516D</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p68531425194518"><a name="p68531425194518"></a><a name="p68531425194518"></a>V500</p>
</td>
</tr>
<tr id="row881583113452"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1681513194519"><a name="p1681513194519"></a><a name="p1681513194519"></a>Hi3519D</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p18151311455"><a name="p18151311455"></a><a name="p18151311455"></a>V500</p>
</td>
</tr>
<tr id="row17742131871714"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p63331555172315"><a name="p63331555172315"></a><a name="p63331555172315"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p141352132417"><a name="p141352132417"></a><a name="p141352132417"></a>V608</p>
</td>
</tr>
<tr id="row26691850878"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p153282812243"><a name="p153282812243"></a><a name="p153282812243"></a>Hi3516C</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p11532528182413"><a name="p11532528182413"></a><a name="p11532528182413"></a>V610</p>
</td>
</tr>
<tr id="row1562321615814"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p12723104515610"><a name="p12723104515610"></a><a name="p12723104515610"></a>Hi3511C</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p17236456565"><a name="p17236456565"></a><a name="p17236456565"></a>V100</p>
</td>
</tr>
</tbody>
</table>

**读者对象<a name="section4378592816410"></a>**

本文档主要适用于以下工程师：

-   技术支持工程师
-   软件开发工程师
-   测试工程师

**符号约定<a name="section133020216410"></a>**

在本文中可能出现下列标志，它们所代表的含义如下。

<a name="table2622507016410"></a>
<table><thead align="left"><tr id="row1530720816410"><th class="cellrowborder" valign="top" width="20.580000000000002%" id="mcps1.1.3.1.1"><p id="p6450074116410"><a name="p6450074116410"></a><a name="p6450074116410"></a><strong id="b2136615816410"><a name="b2136615816410"></a><a name="b2136615816410"></a>符号</strong></p>
</th>
<th class="cellrowborder" valign="top" width="79.42%" id="mcps1.1.3.1.2"><p id="p5435366816410"><a name="p5435366816410"></a><a name="p5435366816410"></a><strong id="b5941558116410"><a name="b5941558116410"></a><a name="b5941558116410"></a>说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row1372280416410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p3734547016410"><a name="p3734547016410"></a><a name="p3734547016410"></a><a name="image2670064316410"></a><a name="image2670064316410"></a><span><img class="" id="image2670064316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001427492862.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p1757432116410"><a name="p1757432116410"></a><a name="p1757432116410"></a>表示如不避免则将会导致死亡或严重伤害的具有高等级风险的危害。</p>
</td>
</tr>
<tr id="row466863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1432579516410"><a name="p1432579516410"></a><a name="p1432579516410"></a><a name="image4895582316410"></a><a name="image4895582316410"></a><span><img class="" id="image4895582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001477489709.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p959197916410"><a name="p959197916410"></a><a name="p959197916410"></a>表示如不避免则可能导致死亡或严重伤害的具有中等级风险的危害。</p>
</td>
</tr>
<tr id="row123863216410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p1232579516410"><a name="p1232579516410"></a><a name="p1232579516410"></a><a name="image1235582316410"></a><a name="image1235582316410"></a><span><img class="" id="image1235582316410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001477729421.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p123197916410"><a name="p123197916410"></a><a name="p123197916410"></a>表示如不避免则可能导致轻微或中度伤害的具有低等级风险的危害。</p>
</td>
</tr>
<tr id="row5786682116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p2204984716410"><a name="p2204984716410"></a><a name="p2204984716410"></a><a name="image4504446716410"></a><a name="image4504446716410"></a><span><img class="" id="image4504446716410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001477849165.png"></span></p>
</td>
<td class="cellrowborder" valign="top" width="79.42%" headers="mcps1.1.3.1.2 "><p id="p4388861916410"><a name="p4388861916410"></a><a name="p4388861916410"></a>用于传递设备或环境安全警示信息。如不避免则可能会导致设备损坏、数据丢失、设备性能降低或其它不可预知的结果。</p>
<p id="p1238861916410"><a name="p1238861916410"></a><a name="p1238861916410"></a>“须知”不涉及人身伤害。</p>
</td>
</tr>
<tr id="row2856923116410"><td class="cellrowborder" valign="top" width="20.580000000000002%" headers="mcps1.1.3.1.1 "><p id="p5555360116410"><a name="p5555360116410"></a><a name="p5555360116410"></a><a name="image799324016410"></a><a name="image799324016410"></a><span><img class="" id="image799324016410" height="25.270000000000003" width="67.83" src="figures/zh-cn_image_0000001427969730.png"></span></p>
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
<th class="cellrowborder" valign="top" width="20.849999999999998%" id="mcps1.1.4.1.2"><p id="p5627845516410"><a name="p5627845516410"></a><a name="p5627845516410"></a><strong id="b5800814916410"><a name="b5800814916410"></a><a name="b5800814916410"></a>发布日期</strong></p>
</th>
<th class="cellrowborder" valign="top" width="58.43000000000001%" id="mcps1.1.4.1.3"><p id="p2382284816410"><a name="p2382284816410"></a><a name="p2382284816410"></a><strong id="b3316380216410"><a name="b3316380216410"></a><a name="b3316380216410"></a>修改说明</strong></p>
</th>
</tr>
</thead>
<tbody><tr id="row5947359616410"><td class="cellrowborder" valign="top" width="20.72%" headers="mcps1.1.4.1.1 "><p id="p2149706016410"><a name="p2149706016410"></a><a name="p2149706016410"></a>00B01</p>
</td>
<td class="cellrowborder" valign="top" width="20.849999999999998%" headers="mcps1.1.4.1.2 "><p id="p648803616410"><a name="p648803616410"></a><a name="p648803616410"></a><span id="ph10344101044212"><a name="ph10344101044212"></a><a name="ph10344101044212"></a>2026-06-30</span></p>
</td>
<td class="cellrowborder" valign="top" width="58.43000000000001%" headers="mcps1.1.4.1.3 "><p id="p1946537916410"><a name="p1946537916410"></a><a name="p1946537916410"></a>第1次临时版本发布。</p>
</td>
</tr>
</tbody>
</table>

# 安全驱动概述<a name="ZH-CN_TOPIC_0000001476063665"></a>

-   **[CIPHER DRIVER](#ZH-CN_TOPIC_0000001425627318)**  

-   **[KM DRIVER](#ZH-CN_TOPIC_0000001425627342)**  

-   **[OTP DRIVER](#ZH-CN_TOPIC_0000001426104214)**  

## CIPHER DRIVER<a name="ZH-CN_TOPIC_0000001425627318"></a>

-   **[功能描述](#ZH-CN_TOPIC_0000001425787290)**  

-   **[使用流程](#ZH-CN_TOPIC_0000001476063669)**  

### 功能描述<a name="ZH-CN_TOPIC_0000001425787290"></a>

CIPHER DRIVER为安全算法模块，包括两层接口：MPI层、KAPI。

接口说明：

-   MPI 层

    由用户层应用调用，为 CA/TA 提供安全驱动能力。

-   KAPI 层

    由内核模块调用，为内核模块提供安全驱动能力。

功能描述：

-   CIPHER DRIVER提供如下算法：
    -   AES、SM4、TDES等对称加解密算法；
    -   HASH、SM3及HASH-MAC、SM3-MAC摘要算法；
    -   PBKDF2 算法；
    -   RSA、ECC、SM2等非对称签名验签、密钥协商、加解密算法，大数运算；
    -   随机数算法。

-   CIPHER DRIVER包括3个子模块：SPACC、PKE、TRNG。

-   **[SPACC](#ZH-CN_TOPIC_0000001425944898)**  

-   **[PKE](#ZH-CN_TOPIC_0000001426104186)**  

-   **[TRNG](#ZH-CN_TOPIC_0000001475824189)**  

#### SPACC<a name="ZH-CN_TOPIC_0000001425944898"></a>

SPACC（Security Protocol Accelerator，安全协议加速器）模块实现了对称加解密算法、HASH及HMAC摘要算法。

-   **[对称加解密算法](#ZH-CN_TOPIC_0000001475943897)**  

-   **[摘要算法](#ZH-CN_TOPIC_0000001476143621)**  

##### 对称加解密算法<a name="ZH-CN_TOPIC_0000001475943897"></a>

-   AES：支持ECB/CBC/CFB/OFB/CTR/CCM/GCM/CMAC/CBC\_MAC共9种工作模式。其中：
    -   CFB模式支持的加密数据位宽可为8/128bit，Hi3516CV610、Hi3511CV100支持1bit。
    -   ECB/CBC/OFB/CTR/CCM/GCM/CMAC/CBC\_MAC模式支持的加密数据位宽可为128bit。
    -   CCM/GCM模式下，加解密结束后需获取一次TAG值。
    -   ECB、CBC、CBC\_MAC模式加密数据长度必须为16字节对齐，CMAC允许最后一块加密数据长度非16字节对齐。
    -   支持AES-128/AES-256/AES-192（128、256、192均指传入的密钥长度，单位为bit）。注：Hi3519DV500不支持AES-192。
    -   CCM/GCM模式下，加密数据位宽为无效参数。

-   SM4：支持ECB/CBC/CTR共3种工作模式，Hi3516CV610、Hi3511CV100还支持CFB/OFB模式。支持SM4-128；除CTR模式外，加密数据长度须为16字节对齐。
-   TDES：支持CBC/CFB/ECB/OFB共4种工作模式。支持TDES-128。其中：
    -   CFB模式支持的加密数据位宽可为8/64bit。
    -   CBC/ECB/OFB模式支持的加密数据位宽可为64bit。
    -   ECB/CBC模式加密数据长度必须为8字节对齐。

cipher驱动支持软件多通道，单个进程最多可以同时申请32个，Hi3516CV610、Hi3511CV100默认配置为8个；支持低功耗模式，默认开启低功耗；支持轮询和wait\_event模式，默认开启wait\_event模式。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>-   TDES算法及ECB模式属于非安全算法，不建议使用。
>-   Hi3516CV610、Hi3511CV100不支持TDES算法。
>-   Hi3519DV500不支持AES-192。

##### 摘要算法<a name="ZH-CN_TOPIC_0000001476143621"></a>

-   HASH：支持SHA256/SHA384/SHA512/SM3。
-   HMAC：支持HMAC\_SHA256/HMAC\_SHA384/HMAC\_SHA512/HMAC\_SM3。
    -   HASH和HMAC支持中途传入非block size对齐的数据块；
    -   支持软件多通道，单进程最多可以同时申请32个，Hi3516CV610、Hi3511CV100默认配置为8。

>![](public_sys-resources/icon-note.gif) **说明：** 
>Hi3516CV610、Hi3511CV100不支持SHA384/SHA512、HMAC\_SHA384/HMAC\_SHA512。
>HMAC走长期通道，计算时会占用一个物理通道；HASH走短期通道，计算时会占用一个软件通道。

#### PKE<a name="ZH-CN_TOPIC_0000001426104186"></a>

PKE（Public Key Encryption，公钥加密），即非对称加解密算法。常用于文件的签名和验签，以及非对称密钥的加解密，主要包括以下算法：

-   RSA
    -   支持 PKCS\#1 v1.5和 PKCS\#1 v2.1 PSS两种模式的私钥签名和公钥验签。
    -   支持PKCS\#1 v1.5 和 PKCS\#1 v2.1 OAEP两种模式的公钥加密和私钥解密。
    -   支持密钥位宽2048/3072/4096。

-   ECC
    -   支持 RFC 5639 - Brainpool 256/384/512、NIST FIPS 186 - 4 P 256/384/521 和 RFC 8032 - ED25519（即EDDSA）的私钥签名和公钥验签，Hi3516CV610、Hi3511CV100不支持RFC 8032。
    -   支持密钥位宽256/384/512\(521\)。

-   SM2
    -   支持SM2公钥加密和私钥解密。
    -   支持SM2私钥签名和公钥验签。

-   密钥协商
    -   支持RFC 5639 - Brainpool 256/384/512、NIST FIPS 186 - 4 P 256/384/521、RFC 7748 - Curve25519、 RFC 8032 - ED25519（即EDDSA）和SM2的公私钥对生成，及由给定的私钥生成其对应的公钥，Hi3516CV610、Hi3511CV100不支持RFC 7748和RFC 8032。
    -   支持RFC 5639 - Brainpool 256/384/512、NIST FIPS 186 - 4 P 256/384/521、RFC 7748 - Curve25519和SM2的密钥交换（ECDH），Hi3516CV610、Hi3511CV100不支持RFC 7748。

-   曲线上点的验证

    支持RFC 5639 - Brainpool 256/384/512、NIST FIPS 186 - 4 P 256/384/521和SM2的点是否在曲线上的验证。

-   大数运算
    -   支持256/384/521/2048/3072/4096位的模加、模减、模乘和模运算。
    -   支持256/384/521的模逆、乘法运算；支持密钥位宽为256位的Curve25519蒙哥马利点乘。
    -   支持密钥位宽为256位的ED25519 ED点乘。
    -   支持密钥位宽为256/384/521位的ED点加（Uranus ES不支持）。
    -   支持密钥位宽为256/384/521位的ECC点乘、点加、倍点运算。
    -   支持2048/3072/4096位的模幂运算。
    -   Hi3516CV610、Hi3511CV100不支持大数运算。

PKE支持低功耗模式，并支持PKE时钟的开启与关闭。当关闭时钟时，PKE模块整个不可用。支持轮询和wait\_event模式，默认开启wait\_event模式。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>-   默认不支持NIST FIPS 186-4 P256/384/521曲线，如需打开需要用户在security\_subsys/crypto\_features.h中定义宏CONFIG\_PKE\_SUPPORT\_ECC\_FIPS\_P256R、CONFIG\_PKE\_SUPPORT\_ECC\_FIPS\_P384R、CONFIG\_PKE\_SUPPORT\_ECC\_FIPS\_P521R，并重新编译驱动。
>-   默认不支持RSA算法PKCS\#1 v1.5填充模式，如需打开需要用户在security\_subsys/crypto\_features.h中定义宏CONFIG\_PKE\_RSA\_V15\_SUPPORT，并重新编译驱动。
>-   默认不支持对称算法ECB模式，如需打开需要用户在security\_subsys/crypto\_features.h中定义宏CONFIG\_SYMC\_MODE\_ECB\_SUPPORT，并重新编译驱动。
>-   默认不支持RSA2048，如需打开需要用户在security\_subsys/crypto\_features.h中定义宏CONFIG\_PKE\_RSA\_2048\_SUPPORT，并重新编译驱动。
>-   默认不支持SHA224，如需打开需要用户在security\_subsys/crypto\_features.h中定义宏CONFIG\_HASH\_SHA224\_SUPPORT，并重新编译驱动。

#### TRNG<a name="ZH-CN_TOPIC_0000001475824189"></a>

随机数获取模块，获取硬件产生的真随机数（满足FIPS 140-2标准）。

### 使用流程<a name="ZH-CN_TOPIC_0000001476063669"></a>

-   **[HASH计算](#ZH-CN_TOPIC_0000001425627322)**  

-   **[HMAC计算](#ZH-CN_TOPIC_0000001476143625)**  

-   **[HASH Clone 计算](#ZH-CN_TOPIC_0000001425627326)**  

-   **[HMAC Clone 计算](#ZH-CN_TOPIC_0000001429833388)**  

-   **[PBKDF2计算](#ZH-CN_TOPIC_0000001476143629)**  

-   **[获取真随机数](#ZH-CN_TOPIC_0000001426104194)**  

-   **[对称加解密，工作模式为ECB/CBC/CTR/OFB/CFB/ CFB8](#ZH-CN_TOPIC_0000001475824197)**  

-   **[对称加解密，工作模式为GCM/CCM](#ZH-CN_TOPIC_0000001476063677)**  

-   **[SYMC MAC](#ZH-CN_TOPIC_0000001425787302)**  

-   **[RSA加解密](#ZH-CN_TOPIC_0000001425944910)**  

-   **[RSA签名验签](#ZH-CN_TOPIC_0000001475824201)**  

-   **[SM2加解密](#ZH-CN_TOPIC_0000001425944914)**  

-   **[SM2签名验签](#ZH-CN_TOPIC_0000001426104202)**  

-   **[ECDSA签名验签](#ZH-CN_TOPIC_0000001425627338)**  

-   **[EDDSA签名验签](#ZH-CN_TOPIC_0000001476143641)**  

#### HASH计算<a name="ZH-CN_TOPIC_0000001425627322"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001425787294)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001425944902)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001475943901)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001425787294"></a>

获取消息摘要。

##### 工作流程<a name="ZH-CN_TOPIC_0000001425944902"></a>

1.  HASH 模块初始化。调用  [ot\_mpi\_cipher\_hash\_init](#ZH-CN_TOPIC_0000001475943933)接口完成。
2.  创建一路HASH，配置当前HASH计算类型，并获取HASH句柄。调用[ot\_mpi\_cipher\_hash\_create](#ZH-CN_TOPIC_0000001426104222)  接口完成。
3.  传入消息数据，对消息进行摘要计算，调用[ot\_mpi\_cipher\_hash\_update](#ZH-CN_TOPIC_0000001475824225)  接口完成。
4.  获取消息摘要，调用[ot\_mpi\_cipher\_hash\_finish](#ZH-CN_TOPIC_0000001476063705)接口完成。

##### 注意事项<a name="ZH-CN_TOPIC_0000001475943901"></a>

支持多段数据连续update，结果与多段数据一次性update结果一致。

#### HMAC计算<a name="ZH-CN_TOPIC_0000001476143625"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001426104190)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001475824193)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001476063673)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001426104190"></a>

计算一块数据的 HMAC值。

##### 工作流程<a name="ZH-CN_TOPIC_0000001475824193"></a>

1.  HASH 模块初始化。调用  [ot\_mpi\_cipher\_hash\_init](#ZH-CN_TOPIC_0000001475943933)  接口完成。
2.  创建一路HASH，配置当前HMAC算法及密钥并获取HASH句柄。调用[ot\_mpi\_cipher\_hash\_create](#ZH-CN_TOPIC_0000001426104222)  接口完成。
3.  传入消息数据，对消息进行摘要计算，调用[ot\_mpi\_cipher\_hash\_update](#ZH-CN_TOPIC_0000001475824225)  接口完成。
4.  获取消息摘要，调用[ot\_mpi\_cipher\_hash\_finish](#ZH-CN_TOPIC_0000001476063705)接口完成。

##### 注意事项<a name="ZH-CN_TOPIC_0000001476063673"></a>

支持明文key与硬件key，支持多段数据连续update，结果与多段数据一次性update结果一致。

#### HASH Clone 计算<a name="ZH-CN_TOPIC_0000001425627326"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001425787298)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001425944906)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001475943905)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001425787298"></a>

计算HASH\(Message1 || Message2\)，其中Message1的处理由hash\_handle1完成，Message2的处理由hash\_handle2完成，最终由hash\_handle2计算出HASH\(Message1 || Message2\)的结果。

##### 工作流程<a name="ZH-CN_TOPIC_0000001425944906"></a>

1.  HASH 模块初始化。调用  [ot\_mpi\_cipher\_hash\_init](#ZH-CN_TOPIC_0000001475943933)  接口完成。
2.  创建一路HASH，设置当前HASH算法获取hash\_handle1。调用[ot\_mpi\_cipher\_hash\_create](#ZH-CN_TOPIC_0000001426104222)  接口完成。
3.  创建第二路HASH，获取hash\_handle2。调用[ot\_mpi\_cipher\_hash\_create](#ZH-CN_TOPIC_0000001426104222)  接口完成。
4.  hash\_handle1 传入 Message1进行摘要计算，调用[ot\_mpi\_cipher\_hash\_update](#ZH-CN_TOPIC_0000001475824225)接口完成。
5.  获取 hash\_handle1的计算中间结果，调用[ot\_mpi\_cipher\_hash\_get](#ZH-CN_TOPIC_0000001425787330)接口完成。
6.  销毁hash\_handle1，调用[ot\_mpi\_cipher\_hash\_destroy](#ZH-CN_TOPIC_0000001425944938)接口完成。
7.  将步骤5获取的中间结果设置到 hash\_handle2，调用[ot\_mpi\_cipher\_hash\_set](#ZH-CN_TOPIC_0000001425627358)接口完成。
8.  hash\_handle2传入Message2进行摘要计算，调用[ot\_mpi\_cipher\_hash\_update](#ZH-CN_TOPIC_0000001475824225)接口完成。
9.  使用hash\_handle2获取消息摘要，调用[ot\_mpi\_cipher\_hash\_finish](#ZH-CN_TOPIC_0000001476063705)接口完成。

##### 注意事项<a name="ZH-CN_TOPIC_0000001475943905"></a>

-   支持多段数据连续update，结果与多段数据一次性update结果一致。
-   HASH Clone计算时，若两个handle的type不一致以第一个handle的配置为准。

#### HMAC Clone 计算<a name="ZH-CN_TOPIC_0000001429833388"></a>

-   HMAC在使用硬件算法时，不支持Clone计算
-   HMAC在使用明文key软件算法时，支持Clone计算，流程同HASH Clone

#### PBKDF2计算<a name="ZH-CN_TOPIC_0000001476143629"></a>

调用[ot\_mpi\_cipher\_pbkdf2](#ZH-CN_TOPIC_0000001475943937)进行PBKDF2计算。

#### 获取真随机数<a name="ZH-CN_TOPIC_0000001426104194"></a>

调用[ot\_mpi\_cipher\_trng\_get\_random](#ZH-CN_TOPIC_0000001426104226)  获取四个字节的真随机数或调用[ot\_mpi\_cipher\_trng\_get\_multi\_random](#ZH-CN_TOPIC_0000001446361910)获取任意字节的真随机数。

#### 对称加解密，工作模式为ECB/CBC/CTR/OFB/CFB/ CFB8<a name="ZH-CN_TOPIC_0000001475824197"></a>

1.  调用[ot\_mpi\_cipher\_symc\_init](#ZH-CN_TOPIC_0000001425627370)初始化SYMC模块；
2.  调用[ot\_mpi\_cipher\_symc\_create](#ZH-CN_TOPIC_0000001425944950)创建SYMC句柄；
3.  调用[ot\_mpi\_cipher\_symc\_attach](#ZH-CN_TOPIC_0000001475824241)绑定KEYSLOT通道，KEYSLOT通道创建可参考KEYSLOT&KLAD相关接口说明；
4.  调用[ot\_mpi\_cipher\_symc\_set\_config](#ZH-CN_TOPIC_0000001476143673)设置算法参数；
5.  调用[ot\_mpi\_cipher\_symc\_encrypt](#ZH-CN_TOPIC_0000001476063721)进行加密（或调用[ot\_mpi\_cipher\_symc\_decrypt](#ZH-CN_TOPIC_0000001425627374)进行解密）；
6.  调用[ot\_mpi\_cipher\_symc\_destroy](#ZH-CN_TOPIC_0000001475943949)销毁SYMC句柄；
7.  调用[ot\_mpi\_cipher\_symc\_deinit](#ZH-CN_TOPIC_0000001425787342)去初始化SYMC模块。

>![](public_sys-resources/icon-caution.gif) **注意：** 
>步骤5进行加密后，iv值会更新。如果要使用相同的SYMC句柄进行解密，需要重新进行步骤4设置算法参数。

#### 对称加解密，工作模式为GCM/CCM<a name="ZH-CN_TOPIC_0000001476063677"></a>

1.  调用[ot\_mpi\_cipher\_symc\_init](#ZH-CN_TOPIC_0000001425627370)初始化SYMC模块；
2.  调用[ot\_mpi\_cipher\_symc\_create](#ZH-CN_TOPIC_0000001425944950)创建SYMC句柄；
3.  调用[ot\_mpi\_cipher\_symc\_attach](#ZH-CN_TOPIC_0000001475824241)绑定KEYSLOT通道，KEYSLOT通道创建可参考KEYSLOT&KLAD相关接口说明；
4.  调用[ot\_mpi\_cipher\_symc\_set\_config](#ZH-CN_TOPIC_0000001476143673)设置算法参数；
5.  调用[ot\_mpi\_cipher\_symc\_encrypt](#ZH-CN_TOPIC_0000001476063721)进行加密（或调用[ot\_mpi\_cipher\_symc\_decrypt](#ZH-CN_TOPIC_0000001425627374)进行解密）；
6.  调用[ot\_mpi\_cipher\_symc\_get\_tag](#ZH-CN_TOPIC_0000001475943953)获得tag值；
7.  调用[ot\_mpi\_cipher\_symc\_destroy](#ZH-CN_TOPIC_0000001475943949)销毁SYMC句柄；
8.  调用[ot\_mpi\_cipher\_symc\_deinit](#ZH-CN_TOPIC_0000001425787342)去初始化SYMC模块。

#### SYMC MAC<a name="ZH-CN_TOPIC_0000001425787302"></a>

1.  调用[ot\_mpi\_cipher\_symc\_init](#ZH-CN_TOPIC_0000001425627370)初始化SYMC模块；
2.  调用[ot\_mpi\_cipher\_mac\_start](#ZH-CN_TOPIC_0000001476143677)  创建句柄；
3.  调用[ot\_mpi\_cipher\_mac\_update](#ZH-CN_TOPIC_0000001426104242)传入数据（可调用一次或多次）；
4.  调用[ot\_mpi\_cipher\_mac\_finish](#ZH-CN_TOPIC_0000001475824245)获取MAC值，并销毁句柄；
5.  调用[ot\_mpi\_cipher\_symc\_deinit](#ZH-CN_TOPIC_0000001425787342)去初始化SYMC模块。

#### RSA加解密<a name="ZH-CN_TOPIC_0000001425944910"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001475943909)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001476143633)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001426104198)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001475943909"></a>

RSA加解密为公钥加密私钥解密应用场景。

##### 工作流程<a name="ZH-CN_TOPIC_0000001476143633"></a>

1.  PKE 模块初始化，调用[ot\_mpi\_cipher\_pke\_init](#ZH-CN_TOPIC_0000001476063709)  接口完成；
2.  公钥加密，调用[ot\_mpi\_cipher\_pke\_rsa\_public\_encrypt](#ZH-CN_TOPIC_0000001475943941)接口完成；
3.  私钥解密，调用[ot\_mpi\_cipher\_pke\_rsa\_private\_decrypt](#ZH-CN_TOPIC_0000001476143665)接口完成；
4.  PKE模块去初始化，调用[ot\_mpi\_cipher\_pke\_deinit](#ZH-CN_TOPIC_0000001425627362)接口完成。

##### 注意事项<a name="ZH-CN_TOPIC_0000001426104198"></a>

支持PKCS\#1 v1.5 和 PKCS\#1 v2.1 OAEP两种模式，且用户标签数据（label）可选， 该label仅在PKCS\#1 v2.1 OAEP模式下使用。

#### RSA签名验签<a name="ZH-CN_TOPIC_0000001475824201"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001476063681)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001425627334)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001425787306)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001476063681"></a>

RSA签名验签主要应用场景是私钥签名和公钥验签。

##### 工作流程<a name="ZH-CN_TOPIC_0000001425627334"></a>

1.  PKE 模块初始化，调用  [ot\_mpi\_cipher\_pke\_init](#ZH-CN_TOPIC_0000001476063709)  接口完成；
2.  私钥签名，调用[ot\_mpi\_cipher\_pke\_rsa\_sign](#ZH-CN_TOPIC_0000001425787334)接口完成；
3.  公钥验签，调用[ot\_mpi\_cipher\_pke\_rsa\_verify](#ZH-CN_TOPIC_0000001425944942)接口完成；
4.  PKE模块去初始化，调用[ot\_mpi\_cipher\_pke\_deinit](#ZH-CN_TOPIC_0000001425627362)接口完成。

##### 注意事项<a name="ZH-CN_TOPIC_0000001425787306"></a>

支持 PKCS\#1 v1.5和 PKCS\#1 v2.1 PSS两种模式的私钥签名和公钥验签。

#### SM2加解密<a name="ZH-CN_TOPIC_0000001425944914"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001475943913)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001476143637)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001475943913"></a>

SM2加解密应用场景是公钥加密私钥解密。

##### 工作流程<a name="ZH-CN_TOPIC_0000001476143637"></a>

1.  PKE 模块初始化，调用  [ot\_mpi\_cipher\_pke\_init](#ZH-CN_TOPIC_0000001476063709)  接口完成；
2.  公钥加密，调用[ot\_mpi\_cipher\_pke\_sm2\_public\_encrypt](#ZH-CN_TOPIC_0000001425787338)接口完成；
3.  私钥解密，调用[ot\_mpi\_cipher\_pke\_sm2\_private\_decrypt](#ZH-CN_TOPIC_0000001425944946)接口完成；
4.  PKE模块去初始化，调用[ot\_mpi\_cipher\_pke\_deinit](#ZH-CN_TOPIC_0000001425627362)接口完成。

#### SM2签名验签<a name="ZH-CN_TOPIC_0000001426104202"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001475824205)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001476063685)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001475824205"></a>

SM2签名验签主要应用场景是私钥签名和公钥验签。

##### 工作流程<a name="ZH-CN_TOPIC_0000001476063685"></a>

1.  PKE 模块初始化，调用  [ot\_mpi\_cipher\_pke\_init](#ZH-CN_TOPIC_0000001476063709)  接口完成；
2.  生成消息对应的HASH摘要，调用[ot\_mpi\_cipher\_pke\_sm2\_dsa\_hash](#ZH-CN_TOPIC_0000001476143669)接口完成；
3.  私钥签名，调用[ot\_mpi\_cipher\_pke\_ecdsa\_sign](#ZH-CN_TOPIC_0000001476063713)接口完成；
4.  公钥验签，调用[ot\_mpi\_cipher\_pke\_ecdsa\_verify](#ZH-CN_TOPIC_0000001425627366)接口完成；
5.  PKE模块去初始化，调用[ot\_mpi\_cipher\_pke\_deinit](#ZH-CN_TOPIC_0000001425627362)接口完成。

>![](public_sys-resources/icon-note.gif) **说明：** 
>签名验签所需要的公私钥对可调用[ot\_mpi\_cipher\_pke\_ecc\_gen\_key](#ZH-CN_TOPIC_0000001426104230)接口生成，可以调用[ot\_mpi\_cipher\_pke\_check\_dot\_on\_curve](#ZH-CN_TOPIC_0000001475943945)接口以确认公钥确实是曲线上的点。

#### ECDSA签名验签<a name="ZH-CN_TOPIC_0000001425627338"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001425787310)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001425944918)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001475943917)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001425787310"></a>

ECDSA签名验签主要应用场景是私钥签名和公钥验签。

##### 工作流程<a name="ZH-CN_TOPIC_0000001425944918"></a>

1.  PKE 模块初始化，调用  [ot\_mpi\_cipher\_pke\_init](#ZH-CN_TOPIC_0000001476063709)  接口完成。
2.  生成消息对应的HASH摘要，调用HASH/HMAC相应接口完成。
3.  私钥签名，调用[ot\_mpi\_cipher\_pke\_ecdsa\_sign](#ZH-CN_TOPIC_0000001476063713)接口完成。
4.  公钥验签，调用[ot\_mpi\_cipher\_pke\_ecdsa\_verify](#ZH-CN_TOPIC_0000001425627366)接口完成。
5.  PKE模块去初始化，调用[ot\_mpi\_cipher\_pke\_deinit](#ZH-CN_TOPIC_0000001425627362)接口完成。

##### 注意事项<a name="ZH-CN_TOPIC_0000001475943917"></a>

支持 RFC 5639 - Brainpool 256/384/512、NIST FIPS 186 - 4 P 256/384/521的私钥签名和公钥验签。

#### EDDSA签名验签<a name="ZH-CN_TOPIC_0000001476143641"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001426104206)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001475824209)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001476063689)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001426104206"></a>

EDDSA签名验签主要应用场景是私钥签名和公钥验签，是使用ed25519这种特殊曲线签名验签。

##### 工作流程<a name="ZH-CN_TOPIC_0000001475824209"></a>

1.  PKE 模块初始化，调用  [ot\_mpi\_cipher\_pke\_init](#ZH-CN_TOPIC_0000001476063709)  接口完成。
2.  私钥签名，调用[ot\_mpi\_cipher\_pke\_eddsa\_sign](#ZH-CN_TOPIC_0000001426104234)接口完成。
3.  公钥验签，调用[ot\_mpi\_cipher\_pke\_eddsa\_verify](#ZH-CN_TOPIC_0000001475824237)接口完成。
4.  PKE模块去初始化，调用[ot\_mpi\_cipher\_pke\_deinit](#ZH-CN_TOPIC_0000001425627362)接口完成。

##### 注意事项<a name="ZH-CN_TOPIC_0000001476063689"></a>

支持 RFC 8032 - ED25519的私钥签名和公钥验签。

## KM DRIVER<a name="ZH-CN_TOPIC_0000001425627342"></a>

-   **[功能描述](#ZH-CN_TOPIC_0000001425787314)**  

-   **[使用流程](#ZH-CN_TOPIC_0000001476143645)**  

### 功能描述<a name="ZH-CN_TOPIC_0000001425787314"></a>

KM DRIVER为密钥管理模块，对外提供两层接口：MPI 层、KAPI 层。

接口说明：

-   MPI 层

    由用户层应用调用，为 CA/TA 提供密钥管理驱动能力。

-   KAPI 层

    由内核模块调用，为内核模块提供密钥管理驱动能力。

功能描述：

-   KM DRIVER提供如下算法：
    -   明文KEY传递
    -   ROOTKEY传递

-   **[明文KEY传递](#ZH-CN_TOPIC_0000001425944922)**  

-   **[ROOTKEY传递](#ZH-CN_TOPIC_0000001475943921)**  

#### 明文KEY传递<a name="ZH-CN_TOPIC_0000001425944922"></a>

-   支持 AES 128/192/256bits加解密。
-   支持 SM4 128bits加解密。
-   支持TDES 128bits加解密。
-   支持HMAC。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>-   明文KEY即加解密引擎使用的工作密钥，应由用户妥善保管。
>-   Hi3516CV610、Hi3511CV100不支持TDES。
>-   Hi3519DV500不支持192bits

#### ROOTKEY传递<a name="ZH-CN_TOPIC_0000001475943921"></a>

ROOTKEY即通过OTP模块的根密钥，经密钥解混淆、密钥派生后产生的KEY。ROOTKEY存储在硬件中，用户不可读取。加解密的工作密钥是KLAD多次层级传递后得到的KEY，该KEY也是存储在硬件中，用户不可读取。该方案大多用于安全方案要求高的场景。

-   支持 AES 128/192/256bits加解密。
-   支持 SM4 128bits加解密。
-   支持TDES 128bits加解密。
-   支持HMAC

>![](public_sys-resources/icon-notice.gif) **须知：** 
>-   派生材料由用户妥善保管，SBRK0在启动阶段使用并关闭，启动后不可使用。
>-   Hi3516CV610、Hi3511CV100不支持TDES。
>-   Hi3519DV500不支持192bits

### 使用流程<a name="ZH-CN_TOPIC_0000001476143645"></a>

-   **[明文KEY传递](#ZH-CN_TOPIC_0000001426104210)**  

-   **[ROOTKEY传递](#ZH-CN_TOPIC_0000001425787318)**  

#### 明文KEY传递<a name="ZH-CN_TOPIC_0000001426104210"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001475824213)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001476063693)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001425627346)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001475824213"></a>

当用于加解密的工作密钥由用户自己传入时，需使用到明文KEY相关的接口。KLAD将工作密钥传递给一个KEYSLOT。加解密时，加解密引擎取对应KEYSLOT中的KEY用于加解密。

##### 工作流程<a name="ZH-CN_TOPIC_0000001476063693"></a>

1.  KLAD 设备初始化。调用  [ot\_mpi\_km\_init](#ZH-CN_TOPIC_0000001425627378)  接口完成。
2.  创建KEYSLOT句柄。调用[ot\_mpi\_keyslot\_create](#ZH-CN_TOPIC_0000001475943961)接口完成。
3.  创建KLAD句柄。调用[ot\_mpi\_klad\_create](#ZH-CN_TOPIC_0000001425944958)  接口完成。
4.  绑定KLAD和KEYSLOT句柄，调用[ot\_mpi\_klad\_attach](#ZH-CN_TOPIC_0000001476143681)  接口完成。
5.  设置KLAD属性，调用[ot\_mpi\_klad\_set\_attr](#ZH-CN_TOPIC_0000001475824249)接口完成。
6.  设置明文KEY，调用[ot\_mpi\_klad\_set\_clear\_key](#ZH-CN_TOPIC_0000001425944962)接口完成。
7.  解绑定KLAD和KEYSLOT句柄，调用[ot\_mpi\_klad\_detach](#ZH-CN_TOPIC_0000001426104246)接口完成。
8.  销毁KLAD句柄，调用[ot\_mpi\_klad\_destroy](#ZH-CN_TOPIC_0000001475943957)接口完成。
9.  去初始化KLAD设备，调用接口[ot\_mpi\_km\_deinit](#ZH-CN_TOPIC_0000001425787350)接口完成。

##### 注意事项<a name="ZH-CN_TOPIC_0000001425627346"></a>

KEYSLOT句柄在配置KLAD的过程中必须已创建。

#### ROOTKEY传递<a name="ZH-CN_TOPIC_0000001425787318"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001425944926)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001475943925)**  

-   **[注意事项](#ZH-CN_TOPIC_0000001476143649)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001425944926"></a>

当安全方案要求高的场景下采用，ROOTKEY经密钥解混淆、密钥派生后产生，经多级KLAD传递后得到一个真正的工作密钥。工作密钥存储在硬件中，用户不可读取。KLAD将工作密钥传递给一个KEYSLOT。加解密时，加解密引擎取对应KEYSLOT中的KEY用于加解密。

##### 工作流程<a name="ZH-CN_TOPIC_0000001475943925"></a>

1.  KLAD 设备初始化。调用  [ot\_mpi\_km\_init](#ZH-CN_TOPIC_0000001425627378)  接口完成。
2.  创建KEYSLOT句柄。调用[ot\_mpi\_keyslot\_create](#ZH-CN_TOPIC_0000001475943961)接口完成。
3.  创建KLAD句柄。调用[ot\_mpi\_klad\_create](#ZH-CN_TOPIC_0000001425944958)  接口完成。
4.  绑定KLAD和KEYSLOT句柄，调用[ot\_mpi\_klad\_attach](#ZH-CN_TOPIC_0000001476143681)  接口完成。
5.  设置KLAD属性，调用[ot\_mpi\_klad\_set\_attr](#ZH-CN_TOPIC_0000001475824249)接口完成。
6.  Hi3516CV610、Hi3511CV100设置盐值，调用[ot\_mpi\_klad\_set\_effective\_key](#ZH-CN_TOPIC_0000001843466309)接口完成。Hi3519DV500设置一级KEY，调用[ot\_mpi\_klad\_set\_session\_key](#ZH-CN_TOPIC_0000001425627382)接口完成；设置二级KEY，调用[ot\_mpi\_klad\_set\_content\_key](#ZH-CN_TOPIC_0000001425787354)接口完成。
7.  解绑定KLAD和KEYSLOT句柄，调用[ot\_mpi\_klad\_detach](#ZH-CN_TOPIC_0000001426104246)接口完成。
8.  销毁KLAD句柄，调用[ot\_mpi\_klad\_destroy](#ZH-CN_TOPIC_0000001475943957)接口完成。
9.  去初始化KLAD设备，调用接口[ot\_mpi\_km\_deinit](#ZH-CN_TOPIC_0000001425787350)接口完成。

##### 注意事项<a name="ZH-CN_TOPIC_0000001476143649"></a>

KEYSLOT句柄在配置KLAD的过程中必须已创建。

-   session\_key为一级密钥。
-   content\_key为二级密钥。

>![](public_sys-resources/icon-notice.gif) **须知：** 
>-   Hi3516CV610、Hi3511CV100不支持二级KLAD派生，即不支持session\_key和content\_key。只支持使用effective\_key，调用[ot\_mpi\_klad\_set\_effective\_key](#ZH-CN_TOPIC_0000001843466309)接口完成。
>-   Hi3516CV610、Hi3511CV100 OTP密钥区域对应派生密钥类型：
>    obfu\_mrk1对应密钥CRYPTO\_KDF\_HARD\_KEY\_TYPE\_ERK\_TEE、CRYPTO\_KDF\_HARD\_KEY\_TYPE\_ERK\_REE
>    oem\_rootkey1对应密钥CRYPTO\_KDF\_HARD\_KEY\_TYPE\_ERK1\_REE
>    oem\_rootkey2对应密钥CRYPTO\_KDF\_HARD\_KEY\_TYPE\_ERK2\_REE

## OTP DRIVER<a name="ZH-CN_TOPIC_0000001426104214"></a>

-   **[功能描述](#ZH-CN_TOPIC_0000001475824217)**  

-   **[使用流程](#ZH-CN_TOPIC_0000001476063697)**  

### 功能描述<a name="ZH-CN_TOPIC_0000001475824217"></a>

OTP DRIVER主要实现OTP非易失性存储器的读写，对外提供两层接口：MPI 层、KAPI 层。

接口说明：

-   MPI 层

    由用户层应用调用，为 CA/TA 提供OTP读写能力。

-   KAPI 层

    由内核模块调用，为内核模块提供OTP读写能力。

功能描述：

OTP DRIVER支持按字节读、按字节写和按字读。

### 使用流程<a name="ZH-CN_TOPIC_0000001476063697"></a>

-   **[OTP按字节读](#ZH-CN_TOPIC_0000001425627350)**  

-   **[OTP按字节写](#ZH-CN_TOPIC_0000001475943929)**  

-   **[OTP按字读](#ZH-CN_TOPIC_0000001475824221)**  

#### OTP按字节读<a name="ZH-CN_TOPIC_0000001425627350"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001425787322)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001425944930)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001425787322"></a>

支持用户读取指定地址的一字节OTP数据。

##### 工作流程<a name="ZH-CN_TOPIC_0000001425944930"></a>

1.  OTP 设备初始化。调用  [ot\_mpi\_otp\_init](#ZH-CN_TOPIC_0000001475824253)  接口完成。
2.  按字节读。调用[ot\_mpi\_otp\_read\_byte](#ZH-CN_TOPIC_0000001425787358)  接口完成。
3.  去初始化OTP设备，调用接口[ot\_mpi\_otp\_deinit](#ZH-CN_TOPIC_0000001476063733)接口完成。

#### OTP按字节写<a name="ZH-CN_TOPIC_0000001475943929"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001476143653)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001426104218)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001476143653"></a>

支持用户在指定地址写入一字节OTP数据。

##### 工作流程<a name="ZH-CN_TOPIC_0000001426104218"></a>

1.  OTP 设备初始化。调用  [ot\_mpi\_otp\_init](#ZH-CN_TOPIC_0000001475824253)  接口完成。
2.  按字节写。调用[ot\_mpi\_otp\_write\_byte](#ZH-CN_TOPIC_0000001425944966)  接口完成。
3.  去初始化OTP设备，调用[ot\_mpi\_otp\_deinit](#ZH-CN_TOPIC_0000001476063733)接口完成。

#### OTP按字读<a name="ZH-CN_TOPIC_0000001475824221"></a>

-   **[场景说明](#ZH-CN_TOPIC_0000001476063701)**  

-   **[工作流程](#ZH-CN_TOPIC_0000001425627354)**  

##### 场景说明<a name="ZH-CN_TOPIC_0000001476063701"></a>

支持用户读取指定地址的一字长OTP数据。

##### 工作流程<a name="ZH-CN_TOPIC_0000001425627354"></a>

1.  OTP 设备初始化。调用  [ot\_mpi\_otp\_init](#ZH-CN_TOPIC_0000001475824253)  接口完成。
2.  按字读。调用[ot\_mpi\_otp\_read\_word](#ZH-CN_TOPIC_0000001425627386)  接口完成。
3.  去初始化OTP设备，调用接口[ot\_mpi\_otp\_deinit](#ZH-CN_TOPIC_0000001476063733)接口完成。

# API参考<a name="ZH-CN_TOPIC_0000001425787326"></a>

-   **[SPACC HASH API](#ZH-CN_TOPIC_0000001425944934)**  

-   **[TRNG](#ZH-CN_TOPIC_0000001476143661)**  

-   **[PKE](#ZH-CN_TOPIC_0000001475824229)**  

-   **[SPACC SYMC API](#ZH-CN_TOPIC_0000001476063717)**  

-   **[KM](#ZH-CN_TOPIC_0000001476063725)**  

-   **[OTP](#ZH-CN_TOPIC_0000001426104250)**  

## SPACC HASH API<a name="ZH-CN_TOPIC_0000001425944934"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>以下 API 说明适用于 MPI, KAPI 两层接口，此处以MPI层接口为例，MPI层接口以 ot\_mpi开头，KAPI层接口以kapi开头，后缀命名和参数均一致。KAPI层代码仅提供给在内核下有开发需求的用户使用，如无此需求，则只需使用MPI层接口，MPI层接口在Linux、U-Boot、OP-TEE三个环境下使用方式完全一致。
>U-BOOT下如需使用安全子系统接口则应将安全子系统编译宏打开，在编译配置文件中设置 CONFIG\_SECURITY\_SUBSYS\_ENABLE=y，并在使用安全子系统前调用 crypto\_cipher\_init\(\) 接口初始化驱动，该接口对应的头文件为security\_subsys\_init.h。

-   **[ot\_mpi\_cipher\_hash\_init](#ZH-CN_TOPIC_0000001475943933)**  

-   **[ot\_mpi\_cipher\_hash\_deinit](#ZH-CN_TOPIC_0000001476143657)**  

-   **[ot\_mpi\_cipher\_hash\_create](#ZH-CN_TOPIC_0000001426104222)**  

-   **[ot\_mpi\_cipher\_hash\_update](#ZH-CN_TOPIC_0000001475824225)**  

-   **[ot\_mpi\_cipher\_hash\_finish](#ZH-CN_TOPIC_0000001476063705)**  

-   **[ot\_mpi\_cipher\_hash\_set](#ZH-CN_TOPIC_0000001425627358)**  

-   **[ot\_mpi\_cipher\_hash\_get](#ZH-CN_TOPIC_0000001425787330)**  

-   **[ot\_mpi\_cipher\_hash\_destroy](#ZH-CN_TOPIC_0000001425944938)**  

-   **[ot\_mpi\_cipher\_pbkdf2](#ZH-CN_TOPIC_0000001475943937)**  

### ot\_mpi\_cipher\_hash\_init<a name="ZH-CN_TOPIC_0000001475943933"></a>

【描述】

HASH 模块初始化。

【语法】

```
td_s32 ot_mpi_cipher_hash_init(td_void);
```

【返回值】

<a name="table1470mcpsimp"></a>
<table><thead align="left"><tr id="row1475mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p1477mcpsimp"><a name="p1477mcpsimp"></a><a name="p1477mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p1479mcpsimp"><a name="p1479mcpsimp"></a><a name="p1479mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1481mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1483mcpsimp"><a name="p1483mcpsimp"></a><a name="p1483mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1485mcpsimp"><a name="p1485mcpsimp"></a><a name="p1485mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row1486mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1488mcpsimp"><a name="p1488mcpsimp"></a><a name="p1488mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

无

### ot\_mpi\_cipher\_hash\_deinit<a name="ZH-CN_TOPIC_0000001476143657"></a>

【描述】

HASH 模块去初始化。

【语法】

```
td_s32 ot_mpi_cipher_hash_deinit(td_void);
```

【返回值】

<a name="table1119mcpsimp"></a>
<table><thead align="left"><tr id="row1124mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p1126mcpsimp"><a name="p1126mcpsimp"></a><a name="p1126mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p1128mcpsimp"><a name="p1128mcpsimp"></a><a name="p1128mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1130mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1132mcpsimp"><a name="p1132mcpsimp"></a><a name="p1132mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1134mcpsimp"><a name="p1134mcpsimp"></a><a name="p1134mcpsimp"></a>成功</p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

该接口不会返回失败，若接口内出错会打印 warn 日志。

### ot\_mpi\_cipher\_hash\_create<a name="ZH-CN_TOPIC_0000001426104222"></a>

【描述】

创建HASH句柄，并配置算法参数。

【语法】

```
td_s32 ot_mpi_cipher_hash_create(td_handle *mpi_hash_handle, const crypto_hash_attr *hash_attr);
```

【参数】

<a name="table1192mcpsimp"></a>
<table><thead align="left"><tr id="row1198mcpsimp"><th class="cellrowborder" valign="top" width="21%" id="mcps1.1.4.1.1"><p id="p1200mcpsimp"><a name="p1200mcpsimp"></a><a name="p1200mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="59%" id="mcps1.1.4.1.2"><p id="p1202mcpsimp"><a name="p1202mcpsimp"></a><a name="p1202mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="20%" id="mcps1.1.4.1.3"><p id="p1204mcpsimp"><a name="p1204mcpsimp"></a><a name="p1204mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row1206mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.4.1.1 "><p id="p1208mcpsimp"><a name="p1208mcpsimp"></a><a name="p1208mcpsimp"></a>mpi_hash_handle</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p1210mcpsimp"><a name="p1210mcpsimp"></a><a name="p1210mcpsimp"></a>HASH句柄</p>
</td>
<td class="cellrowborder" valign="top" width="20%" headers="mcps1.1.4.1.3 "><p id="p1212mcpsimp"><a name="p1212mcpsimp"></a><a name="p1212mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row1213mcpsimp"><td class="cellrowborder" valign="top" width="21%" headers="mcps1.1.4.1.1 "><p id="p1215mcpsimp"><a name="p1215mcpsimp"></a><a name="p1215mcpsimp"></a>hash_attr</p>
</td>
<td class="cellrowborder" valign="top" width="59%" headers="mcps1.1.4.1.2 "><p id="p1217mcpsimp"><a name="p1217mcpsimp"></a><a name="p1217mcpsimp"></a>配置HASH句柄基本属性</p>
</td>
<td class="cellrowborder" valign="top" width="20%" headers="mcps1.1.4.1.3 "><p id="p1219mcpsimp"><a name="p1219mcpsimp"></a><a name="p1219mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table1221mcpsimp"></a>
<table><thead align="left"><tr id="row1226mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p1228mcpsimp"><a name="p1228mcpsimp"></a><a name="p1228mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p1230mcpsimp"><a name="p1230mcpsimp"></a><a name="p1230mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1232mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1234mcpsimp"><a name="p1234mcpsimp"></a><a name="p1234mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1236mcpsimp"><a name="p1236mcpsimp"></a><a name="p1236mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row1237mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1239mcpsimp"><a name="p1239mcpsimp"></a><a name="p1239mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   mpi\_hash\_handle不能为空指针。
-   通道数可通过头文件crypto\_features.h中宏定义CONFIG\_HASH\_VIRT\_CHN\_NUM进行调整。

### ot\_mpi\_cipher\_hash\_update<a name="ZH-CN_TOPIC_0000001475824225"></a>

【描述】

HASH或HMAC update 计算。

【语法】

```
td_s32 ot_mpi_cipher_hash_update(td_handle mpi_hash_handle, const crypto_buf_attr *src_buf, const td_u32 len);
```

【参数】

<a name="table2904mcpsimp"></a>
<table><thead align="left"><tr id="row2910mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p2912mcpsimp"><a name="p2912mcpsimp"></a><a name="p2912mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="41.52415241524153%" id="mcps1.1.4.1.2"><p id="p2914mcpsimp"><a name="p2914mcpsimp"></a><a name="p2914mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="32.73327332733273%" id="mcps1.1.4.1.3"><p id="p2916mcpsimp"><a name="p2916mcpsimp"></a><a name="p2916mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row2918mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2920mcpsimp"><a name="p2920mcpsimp"></a><a name="p2920mcpsimp"></a>mpi_hash_handle</p>
</td>
<td class="cellrowborder" valign="top" width="41.52415241524153%" headers="mcps1.1.4.1.2 "><p id="p2922mcpsimp"><a name="p2922mcpsimp"></a><a name="p2922mcpsimp"></a>HASH句柄</p>
</td>
<td class="cellrowborder" valign="top" width="32.73327332733273%" headers="mcps1.1.4.1.3 "><p id="p2924mcpsimp"><a name="p2924mcpsimp"></a><a name="p2924mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2925mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2927mcpsimp"><a name="p2927mcpsimp"></a><a name="p2927mcpsimp"></a>src_buf</p>
</td>
<td class="cellrowborder" valign="top" width="41.52415241524153%" headers="mcps1.1.4.1.2 "><p id="p2929mcpsimp"><a name="p2929mcpsimp"></a><a name="p2929mcpsimp"></a>源 Buffer</p>
</td>
<td class="cellrowborder" valign="top" width="32.73327332733273%" headers="mcps1.1.4.1.3 "><p id="p2931mcpsimp"><a name="p2931mcpsimp"></a><a name="p2931mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2932mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2934mcpsimp"><a name="p2934mcpsimp"></a><a name="p2934mcpsimp"></a>len</p>
</td>
<td class="cellrowborder" valign="top" width="41.52415241524153%" headers="mcps1.1.4.1.2 "><p id="p2936mcpsimp"><a name="p2936mcpsimp"></a><a name="p2936mcpsimp"></a>源 Buffer 大小</p>
</td>
<td class="cellrowborder" valign="top" width="32.73327332733273%" headers="mcps1.1.4.1.3 "><p id="p2938mcpsimp"><a name="p2938mcpsimp"></a><a name="p2938mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table2940mcpsimp"></a>
<table><thead align="left"><tr id="row2945mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p2947mcpsimp"><a name="p2947mcpsimp"></a><a name="p2947mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p2949mcpsimp"><a name="p2949mcpsimp"></a><a name="p2949mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2951mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2953mcpsimp"><a name="p2953mcpsimp"></a><a name="p2953mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p2955mcpsimp"><a name="p2955mcpsimp"></a><a name="p2955mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row2956mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2958mcpsimp"><a name="p2958mcpsimp"></a><a name="p2958mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   len 不可为0，且最大长度为4294901760（即16进制0xFFFF0000），无对齐要求（需保证为传入的buf长度）。
-   src\_buf目前只支持使用virt\_addr类型（即通过malloc or kmalloc等接口申请的虚拟内存），不支持其他类型。
-   对于一段数据，调用一次update传入整段数据和调用多次update分段传入数据，结果相同。

### ot\_mpi\_cipher\_hash\_finish<a name="ZH-CN_TOPIC_0000001476063705"></a>

【描述】

HASH或HMAC计算获取摘要信息，并在计算成功的时候销毁HASH句柄。

【语法】

```
td_s32 ot_mpi_cipher_hash_finish(td_handle mpi_hash_handle, td_u8 *virt_addr, td_u32 buffer_len, td_u32 *result_len);
```

【参数】

<a name="table344mcpsimp"></a>
<table><thead align="left"><tr id="row350mcpsimp"><th class="cellrowborder" valign="top" width="28.999999999999996%" id="mcps1.1.4.1.1"><p id="p352mcpsimp"><a name="p352mcpsimp"></a><a name="p352mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="35.23%" id="mcps1.1.4.1.2"><p id="p354mcpsimp"><a name="p354mcpsimp"></a><a name="p354mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="35.77%" id="mcps1.1.4.1.3"><p id="p356mcpsimp"><a name="p356mcpsimp"></a><a name="p356mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row358mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.4.1.1 "><p id="p360mcpsimp"><a name="p360mcpsimp"></a><a name="p360mcpsimp"></a>mpi_hash_handle</p>
</td>
<td class="cellrowborder" valign="top" width="35.23%" headers="mcps1.1.4.1.2 "><p id="p362mcpsimp"><a name="p362mcpsimp"></a><a name="p362mcpsimp"></a>HASH句柄</p>
</td>
<td class="cellrowborder" valign="top" width="35.77%" headers="mcps1.1.4.1.3 "><p id="p364mcpsimp"><a name="p364mcpsimp"></a><a name="p364mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row365mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.4.1.1 "><p id="p367mcpsimp"><a name="p367mcpsimp"></a><a name="p367mcpsimp"></a>virt_addr</p>
</td>
<td class="cellrowborder" valign="top" width="35.23%" headers="mcps1.1.4.1.2 "><p id="p369mcpsimp"><a name="p369mcpsimp"></a><a name="p369mcpsimp"></a>存储摘要信息的 Buffer</p>
</td>
<td class="cellrowborder" valign="top" width="35.77%" headers="mcps1.1.4.1.3 "><p id="p371mcpsimp"><a name="p371mcpsimp"></a><a name="p371mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row372mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.4.1.1 "><p id="p374mcpsimp"><a name="p374mcpsimp"></a><a name="p374mcpsimp"></a>buffer_len</p>
</td>
<td class="cellrowborder" valign="top" width="35.23%" headers="mcps1.1.4.1.2 "><p id="p376mcpsimp"><a name="p376mcpsimp"></a><a name="p376mcpsimp"></a>输入 Buffer 大小</p>
</td>
<td class="cellrowborder" valign="top" width="35.77%" headers="mcps1.1.4.1.3 "><p id="p378mcpsimp"><a name="p378mcpsimp"></a><a name="p378mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row379mcpsimp"><td class="cellrowborder" valign="top" width="28.999999999999996%" headers="mcps1.1.4.1.1 "><p id="p381mcpsimp"><a name="p381mcpsimp"></a><a name="p381mcpsimp"></a>result_len</p>
</td>
<td class="cellrowborder" valign="top" width="35.23%" headers="mcps1.1.4.1.2 "><p id="p383mcpsimp"><a name="p383mcpsimp"></a><a name="p383mcpsimp"></a>摘要信息的实际大小</p>
</td>
<td class="cellrowborder" valign="top" width="35.77%" headers="mcps1.1.4.1.3 "><p id="p385mcpsimp"><a name="p385mcpsimp"></a><a name="p385mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table387mcpsimp"></a>
<table><thead align="left"><tr id="row392mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p394mcpsimp"><a name="p394mcpsimp"></a><a name="p394mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p396mcpsimp"><a name="p396mcpsimp"></a><a name="p396mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row398mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p400mcpsimp"><a name="p400mcpsimp"></a><a name="p400mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p402mcpsimp"><a name="p402mcpsimp"></a><a name="p402mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row403mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   可不调用update接口，直接调用finish接口，表示计算空数据的HASH值。
-   buffer\_len输入值应该为传入buffer的大小，不应小于HASH算法对应的HASH值长度，输出为实际的HASH值长度。

### ot\_mpi\_cipher\_hash\_set<a name="ZH-CN_TOPIC_0000001425627358"></a>

【描述】

设置HASH句柄属性。

【语法】

```
td_s32 ot_mpi_cipher_hash_set(td_handle mpi_hash_handle, const crypto_hash_clone_ctx *hash_clone_ctx);
```

【参数】

<a name="table2227mcpsimp"></a>
<table><thead align="left"><tr id="row2233mcpsimp"><th class="cellrowborder" valign="top" width="25%" id="mcps1.1.4.1.1"><p id="p2235mcpsimp"><a name="p2235mcpsimp"></a><a name="p2235mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="40.22%" id="mcps1.1.4.1.2"><p id="p2237mcpsimp"><a name="p2237mcpsimp"></a><a name="p2237mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="34.78%" id="mcps1.1.4.1.3"><p id="p2239mcpsimp"><a name="p2239mcpsimp"></a><a name="p2239mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row2241mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.4.1.1 "><p id="p2243mcpsimp"><a name="p2243mcpsimp"></a><a name="p2243mcpsimp"></a>mpi_hash_handle</p>
</td>
<td class="cellrowborder" valign="top" width="40.22%" headers="mcps1.1.4.1.2 "><p id="p2245mcpsimp"><a name="p2245mcpsimp"></a><a name="p2245mcpsimp"></a>HASH句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="34.78%" headers="mcps1.1.4.1.3 "><p id="p2247mcpsimp"><a name="p2247mcpsimp"></a><a name="p2247mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2248mcpsimp"><td class="cellrowborder" valign="top" width="25%" headers="mcps1.1.4.1.1 "><p id="p2250mcpsimp"><a name="p2250mcpsimp"></a><a name="p2250mcpsimp"></a>hash_clone_ctx</p>
</td>
<td class="cellrowborder" valign="top" width="40.22%" headers="mcps1.1.4.1.2 "><p id="p2252mcpsimp"><a name="p2252mcpsimp"></a><a name="p2252mcpsimp"></a>HASH 计算中间结果</p>
</td>
<td class="cellrowborder" valign="top" width="34.78%" headers="mcps1.1.4.1.3 "><p id="p2254mcpsimp"><a name="p2254mcpsimp"></a><a name="p2254mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table2256mcpsimp"></a>
<table><thead align="left"><tr id="row2261mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p2263mcpsimp"><a name="p2263mcpsimp"></a><a name="p2263mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p2265mcpsimp"><a name="p2265mcpsimp"></a><a name="p2265mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2267mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p2269mcpsimp"><a name="p2269mcpsimp"></a><a name="p2269mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p2271mcpsimp"><a name="p2271mcpsimp"></a><a name="p2271mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row2272mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p2274mcpsimp"><a name="p2274mcpsimp"></a><a name="p2274mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

无

### ot\_mpi\_cipher\_hash\_get<a name="ZH-CN_TOPIC_0000001425787330"></a>

【描述】

获取HASH句柄属性。

【语法】

```
td_s32 ot_mpi_cipher_hash_get(td_handle mpi_hash_handle, crypto_hash_clone_ctx *hash_clone_ctx);
```

【参数】

<a name="table4796mcpsimp"></a>
<table><thead align="left"><tr id="row4802mcpsimp"><th class="cellrowborder" valign="top" width="18%" id="mcps1.1.4.1.1"><p id="p4804mcpsimp"><a name="p4804mcpsimp"></a><a name="p4804mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="41.510000000000005%" id="mcps1.1.4.1.2"><p id="p4806mcpsimp"><a name="p4806mcpsimp"></a><a name="p4806mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="40.489999999999995%" id="mcps1.1.4.1.3"><p id="p4808mcpsimp"><a name="p4808mcpsimp"></a><a name="p4808mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row4810mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.4.1.1 "><p id="p4812mcpsimp"><a name="p4812mcpsimp"></a><a name="p4812mcpsimp"></a>mpi_hash_handle</p>
</td>
<td class="cellrowborder" valign="top" width="41.510000000000005%" headers="mcps1.1.4.1.2 "><p id="p4814mcpsimp"><a name="p4814mcpsimp"></a><a name="p4814mcpsimp"></a>HASH句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="40.489999999999995%" headers="mcps1.1.4.1.3 "><p id="p4816mcpsimp"><a name="p4816mcpsimp"></a><a name="p4816mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row4817mcpsimp"><td class="cellrowborder" valign="top" width="18%" headers="mcps1.1.4.1.1 "><p id="p4819mcpsimp"><a name="p4819mcpsimp"></a><a name="p4819mcpsimp"></a>hash_clone_ctx</p>
</td>
<td class="cellrowborder" valign="top" width="41.510000000000005%" headers="mcps1.1.4.1.2 "><p id="p4821mcpsimp"><a name="p4821mcpsimp"></a><a name="p4821mcpsimp"></a>HASH 计算中间结果。</p>
</td>
<td class="cellrowborder" valign="top" width="40.489999999999995%" headers="mcps1.1.4.1.3 "><p id="p4823mcpsimp"><a name="p4823mcpsimp"></a><a name="p4823mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table4825mcpsimp"></a>
<table><thead align="left"><tr id="row4830mcpsimp"><th class="cellrowborder" valign="top" width="54%" id="mcps1.1.3.1.1"><p id="p4832mcpsimp"><a name="p4832mcpsimp"></a><a name="p4832mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="46%" id="mcps1.1.3.1.2"><p id="p4834mcpsimp"><a name="p4834mcpsimp"></a><a name="p4834mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row4836mcpsimp"><td class="cellrowborder" valign="top" width="54%" headers="mcps1.1.3.1.1 "><p id="p4838mcpsimp"><a name="p4838mcpsimp"></a><a name="p4838mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.1.3.1.2 "><p id="p4840mcpsimp"><a name="p4840mcpsimp"></a><a name="p4840mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row4841mcpsimp"><td class="cellrowborder" valign="top" width="54%" headers="mcps1.1.3.1.1 "><p id="p4843mcpsimp"><a name="p4843mcpsimp"></a><a name="p4843mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="46%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

无

### ot\_mpi\_cipher\_hash\_destroy<a name="ZH-CN_TOPIC_0000001425944938"></a>

【描述】

销毁HASH句柄。

【语法】

```
td_s32 ot_mpi_cipher_hash_destroy(td_handle mpi_hash_handle);
```

【参数】

<a name="table4972mcpsimp"></a>
<table><thead align="left"><tr id="row4978mcpsimp"><th class="cellrowborder" valign="top" width="23.232323232323232%" id="mcps1.1.4.1.1"><p id="p4980mcpsimp"><a name="p4980mcpsimp"></a><a name="p4980mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="38.38383838383838%" id="mcps1.1.4.1.2"><p id="p4982mcpsimp"><a name="p4982mcpsimp"></a><a name="p4982mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="38.38383838383838%" id="mcps1.1.4.1.3"><p id="p4984mcpsimp"><a name="p4984mcpsimp"></a><a name="p4984mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row4986mcpsimp"><td class="cellrowborder" valign="top" width="23.232323232323232%" headers="mcps1.1.4.1.1 "><p id="p4988mcpsimp"><a name="p4988mcpsimp"></a><a name="p4988mcpsimp"></a>mpi_hash_handle</p>
</td>
<td class="cellrowborder" valign="top" width="38.38383838383838%" headers="mcps1.1.4.1.2 "><p id="p4990mcpsimp"><a name="p4990mcpsimp"></a><a name="p4990mcpsimp"></a>HASH句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="38.38383838383838%" headers="mcps1.1.4.1.3 "><p id="p4992mcpsimp"><a name="p4992mcpsimp"></a><a name="p4992mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table4994mcpsimp"></a>
<table><thead align="left"><tr id="row4999mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p5001mcpsimp"><a name="p5001mcpsimp"></a><a name="p5001mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p5003mcpsimp"><a name="p5003mcpsimp"></a><a name="p5003mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5005mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5007mcpsimp"><a name="p5007mcpsimp"></a><a name="p5007mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p5009mcpsimp"><a name="p5009mcpsimp"></a><a name="p5009mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5010mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   必须已经创建了HASH句柄。
-   如已经调用了  [ot\_mpi\_cipher\_hash\_finish](#ZH-CN_TOPIC_0000001476063705)  接口销毁 HASH 句柄，则不能再次调用该接口。
-   无论之前流程计算成功与否，均可调用该接口销毁HASH句柄。

### ot\_mpi\_cipher\_pbkdf2<a name="ZH-CN_TOPIC_0000001475943937"></a>

【描述】

PBKDF2 计算。

【语法】

```
td_s32 ot_mpi_cipher_pbkdf2(const crypto_kdf_pbkdf2_param *param, td_u8 *out, const td_u32 out_len);
```

【参数】

<a name="table454mcpsimp"></a>
<table><thead align="left"><tr id="row460mcpsimp"><th class="cellrowborder" valign="top" width="23.232323232323232%" id="mcps1.1.4.1.1"><p id="p462mcpsimp"><a name="p462mcpsimp"></a><a name="p462mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="38.38383838383838%" id="mcps1.1.4.1.2"><p id="p464mcpsimp"><a name="p464mcpsimp"></a><a name="p464mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="38.38383838383838%" id="mcps1.1.4.1.3"><p id="p466mcpsimp"><a name="p466mcpsimp"></a><a name="p466mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row468mcpsimp"><td class="cellrowborder" valign="top" width="23.232323232323232%" headers="mcps1.1.4.1.1 "><p id="p470mcpsimp"><a name="p470mcpsimp"></a><a name="p470mcpsimp"></a>param</p>
</td>
<td class="cellrowborder" valign="top" width="38.38383838383838%" headers="mcps1.1.4.1.2 "><p id="p472mcpsimp"><a name="p472mcpsimp"></a><a name="p472mcpsimp"></a>PBKDF2 算法参数</p>
</td>
<td class="cellrowborder" valign="top" width="38.38383838383838%" headers="mcps1.1.4.1.3 "><p id="p474mcpsimp"><a name="p474mcpsimp"></a><a name="p474mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row475mcpsimp"><td class="cellrowborder" valign="top" width="23.232323232323232%" headers="mcps1.1.4.1.1 "><p id="p477mcpsimp"><a name="p477mcpsimp"></a><a name="p477mcpsimp"></a>out</p>
</td>
<td class="cellrowborder" valign="top" width="38.38383838383838%" headers="mcps1.1.4.1.2 "><p id="p479mcpsimp"><a name="p479mcpsimp"></a><a name="p479mcpsimp"></a>保存计算结果的 Buffer</p>
</td>
<td class="cellrowborder" valign="top" width="38.38383838383838%" headers="mcps1.1.4.1.3 "><p id="p481mcpsimp"><a name="p481mcpsimp"></a><a name="p481mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row482mcpsimp"><td class="cellrowborder" valign="top" width="23.232323232323232%" headers="mcps1.1.4.1.1 "><p id="p484mcpsimp"><a name="p484mcpsimp"></a><a name="p484mcpsimp"></a>out_len</p>
</td>
<td class="cellrowborder" valign="top" width="38.38383838383838%" headers="mcps1.1.4.1.2 "><p id="p486mcpsimp"><a name="p486mcpsimp"></a><a name="p486mcpsimp"></a>Buffer 的大小，最大为 1023，最小可以为 0</p>
</td>
<td class="cellrowborder" valign="top" width="38.38383838383838%" headers="mcps1.1.4.1.3 "><p id="p488mcpsimp"><a name="p488mcpsimp"></a><a name="p488mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table490mcpsimp"></a>
<table><thead align="left"><tr id="row495mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p497mcpsimp"><a name="p497mcpsimp"></a><a name="p497mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p499mcpsimp"><a name="p499mcpsimp"></a><a name="p499mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row501mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p503mcpsimp"><a name="p503mcpsimp"></a><a name="p503mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p505mcpsimp"><a name="p505mcpsimp"></a><a name="p505mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row506mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   param和out不能为空指针。
-   迭代次数超过10000次，out\_len为1023的高压场景下，接口耗时较长超过10分钟。

## TRNG<a name="ZH-CN_TOPIC_0000001476143661"></a>

-   **[ot\_mpi\_cipher\_trng\_get\_random](#ZH-CN_TOPIC_0000001426104226)**  

-   **[ot\_mpi\_cipher\_trng\_get\_multi\_random](#ZH-CN_TOPIC_0000001446361910)**  

### ot\_mpi\_cipher\_trng\_get\_random<a name="ZH-CN_TOPIC_0000001426104226"></a>

【描述】

获取4字节的硬件随机数。

【语法】

```
td_s32 ot_mpi_cipher_trng_get_random(td_u32 *randnum);
```

【参数】

<a name="table3243mcpsimp"></a>
<table><thead align="left"><tr id="row3249mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.4.1.1"><p id="p3251mcpsimp"><a name="p3251mcpsimp"></a><a name="p3251mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.4.1.2"><p id="p3253mcpsimp"><a name="p3253mcpsimp"></a><a name="p3253mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="23%" id="mcps1.1.4.1.3"><p id="p3255mcpsimp"><a name="p3255mcpsimp"></a><a name="p3255mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row3257mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.4.1.1 "><p id="p3259mcpsimp"><a name="p3259mcpsimp"></a><a name="p3259mcpsimp"></a>randnum</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.4.1.2 "><p id="p3261mcpsimp"><a name="p3261mcpsimp"></a><a name="p3261mcpsimp"></a>指向存储生成的随机数的缓冲区的指针。</p>
</td>
<td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.4.1.3 "><p id="p3263mcpsimp"><a name="p3263mcpsimp"></a><a name="p3263mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table3265mcpsimp"></a>
<table><thead align="left"><tr id="row3270mcpsimp"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p3272mcpsimp"><a name="p3272mcpsimp"></a><a name="p3272mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p3274mcpsimp"><a name="p3274mcpsimp"></a><a name="p3274mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3276mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p3278mcpsimp"><a name="p3278mcpsimp"></a><a name="p3278mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p3280mcpsimp"><a name="p3280mcpsimp"></a><a name="p3280mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row3281mcpsimp"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

randnum不能为空指针。

### ot\_mpi\_cipher\_trng\_get\_multi\_random<a name="ZH-CN_TOPIC_0000001446361910"></a>

【描述】

获取指定字节的硬件随机数。

【语法】

```
td_s32 ot_mpi_cipher_trng_get_multi_random(td_u32 size, td_u8 *randnum);
```

【参数】

<a name="table1370112003419"></a>
<table><thead align="left"><tr id="row17022020348"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.4.1.1"><p id="p1171120113413"><a name="p1171120113413"></a><a name="p1171120113413"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.4.1.2"><p id="p1471182013341"><a name="p1471182013341"></a><a name="p1471182013341"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="23%" id="mcps1.1.4.1.3"><p id="p1071192014341"><a name="p1071192014341"></a><a name="p1071192014341"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row148520186362"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.4.1.1 "><p id="p194860182366"><a name="p194860182366"></a><a name="p194860182366"></a>size</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.4.1.2 "><p id="p13486161863611"><a name="p13486161863611"></a><a name="p13486161863611"></a>需要生成的随机数的字节数</p>
</td>
<td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.4.1.3 "><p id="p8486161812362"><a name="p8486161812362"></a><a name="p8486161812362"></a>输入</p>
</td>
</tr>
<tr id="row1471162012342"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.4.1.1 "><p id="p15713205347"><a name="p15713205347"></a><a name="p15713205347"></a>randnum</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.4.1.2 "><p id="p771152023418"><a name="p771152023418"></a><a name="p771152023418"></a>指向存储生成的随机数的缓冲区的指针。</p>
</td>
<td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.4.1.3 "><p id="p471112033413"><a name="p471112033413"></a><a name="p471112033413"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table1971820133417"></a>
<table><thead align="left"><tr id="row10717205345"><th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.1"><p id="p147112201342"><a name="p147112201342"></a><a name="p147112201342"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="50%" id="mcps1.1.3.1.2"><p id="p1071820133417"><a name="p1071820133417"></a><a name="p1071820133417"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row171620123419"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p871112063419"><a name="p871112063419"></a><a name="p871112063419"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p37192017341"><a name="p37192017341"></a><a name="p37192017341"></a>成功</p>
</td>
</tr>
<tr id="row27122093411"><td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.1 "><p id="p177211548174510"><a name="p177211548174510"></a><a name="p177211548174510"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="50%" headers="mcps1.1.3.1.2 "><p id="p971192020342"><a name="p971192020342"></a><a name="p971192020342"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   size不能为0，且不得大于1024
-   randnum不能为空指针。

## PKE<a name="ZH-CN_TOPIC_0000001475824229"></a>

-   **[ot\_mpi\_cipher\_pke\_init](#ZH-CN_TOPIC_0000001476063709)**  

-   **[ot\_mpi\_cipher\_pke\_deinit](#ZH-CN_TOPIC_0000001425627362)**  

-   **[ot\_mpi\_cipher\_pke\_rsa\_sign](#ZH-CN_TOPIC_0000001425787334)**  

-   **[ot\_mpi\_cipher\_pke\_rsa\_verify](#ZH-CN_TOPIC_0000001425944942)**  

-   **[ot\_mpi\_cipher\_pke\_rsa\_public\_encrypt](#ZH-CN_TOPIC_0000001475943941)**  

-   **[ot\_mpi\_cipher\_pke\_rsa\_private\_decrypt](#ZH-CN_TOPIC_0000001476143665)**  

-   **[ot\_mpi\_cipher\_pke\_ecc\_gen\_key](#ZH-CN_TOPIC_0000001426104230)**  

-   **[ot\_mpi\_cipher\_pke\_ecc\_gen\_ecdh\_key](#ZH-CN_TOPIC_0000001475824233)**  

-   **[ot\_mpi\_cipher\_pke\_ecdsa\_sign](#ZH-CN_TOPIC_0000001476063713)**  

-   **[ot\_mpi\_cipher\_pke\_ecdsa\_verify](#ZH-CN_TOPIC_0000001425627366)**  

-   **[ot\_mpi\_cipher\_pke\_sm2\_public\_encrypt](#ZH-CN_TOPIC_0000001425787338)**  

-   **[ot\_mpi\_cipher\_pke\_sm2\_private\_decrypt](#ZH-CN_TOPIC_0000001425944946)**  

-   **[ot\_mpi\_cipher\_pke\_check\_dot\_on\_curve](#ZH-CN_TOPIC_0000001475943945)**  

-   **[ot\_mpi\_cipher\_pke\_sm2\_dsa\_hash](#ZH-CN_TOPIC_0000001476143669)**  

-   **[ot\_mpi\_cipher\_pke\_eddsa\_sign](#ZH-CN_TOPIC_0000001426104234)**  

-   **[ot\_mpi\_cipher\_pke\_eddsa\_verify](#ZH-CN_TOPIC_0000001475824237)**  

### ot\_mpi\_cipher\_pke\_init<a name="ZH-CN_TOPIC_0000001476063709"></a>

【描述】

pke 模块初始化。

【语法】

```
td_s32 ot_mpi_cipher_pke_init(td_void);
```

【返回值】

<a name="table522mcpsimp"></a>
<table><thead align="left"><tr id="row527mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p529mcpsimp"><a name="p529mcpsimp"></a><a name="p529mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p531mcpsimp"><a name="p531mcpsimp"></a><a name="p531mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row533mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p535mcpsimp"><a name="p535mcpsimp"></a><a name="p535mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p537mcpsimp"><a name="p537mcpsimp"></a><a name="p537mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row538mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

无

### ot\_mpi\_cipher\_pke\_deinit<a name="ZH-CN_TOPIC_0000001425627362"></a>

【描述】

pke 模块去初始化。

【语法】

```
td_s32 ot_mpi_cipher_pke_deinit(td_void);
```

【返回值】

<a name="table559mcpsimp"></a>
<table><thead align="left"><tr id="row564mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p566mcpsimp"><a name="p566mcpsimp"></a><a name="p566mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p568mcpsimp"><a name="p568mcpsimp"></a><a name="p568mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row570mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p572mcpsimp"><a name="p572mcpsimp"></a><a name="p572mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p574mcpsimp"><a name="p574mcpsimp"></a><a name="p574mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row575mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p577mcpsimp"><a name="p577mcpsimp"></a><a name="p577mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

无

### ot\_mpi\_cipher\_pke\_rsa\_sign<a name="ZH-CN_TOPIC_0000001425787334"></a>

【描述】

RSA签名，签名对象必须为HASH值。

【语法】

```
td_s32 ot_mpi_cipher_pke_rsa_sign(
    const drv_pke_rsa_priv_key *priv_key,
    drv_pke_rsa_scheme scheme,
    drv_pke_hash_type hash_type,
    const drv_pke_data *input_hash,
    drv_pke_data *sign);
```

【参数】

<a name="table2613mcpsimp"></a>
<table><thead align="left"><tr id="row2619mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p2621mcpsimp"><a name="p2621mcpsimp"></a><a name="p2621mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p2623mcpsimp"><a name="p2623mcpsimp"></a><a name="p2623mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p2625mcpsimp"><a name="p2625mcpsimp"></a><a name="p2625mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row2627mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2629mcpsimp"><a name="p2629mcpsimp"></a><a name="p2629mcpsimp"></a>priv_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2631mcpsimp"><a name="p2631mcpsimp"></a><a name="p2631mcpsimp"></a>RSA私钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2633mcpsimp"><a name="p2633mcpsimp"></a><a name="p2633mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2634mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2636mcpsimp"><a name="p2636mcpsimp"></a><a name="p2636mcpsimp"></a>scheme</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2638mcpsimp"><a name="p2638mcpsimp"></a><a name="p2638mcpsimp"></a>RSA签名模式，支持PKCSv15、PKCSv21</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2640mcpsimp"><a name="p2640mcpsimp"></a><a name="p2640mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2641mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2643mcpsimp"><a name="p2643mcpsimp"></a><a name="p2643mcpsimp"></a>hash_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2645mcpsimp"><a name="p2645mcpsimp"></a><a name="p2645mcpsimp"></a>HASH算法类型</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2647mcpsimp"><a name="p2647mcpsimp"></a><a name="p2647mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2648mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2650mcpsimp"><a name="p2650mcpsimp"></a><a name="p2650mcpsimp"></a>input_hash</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2652mcpsimp"><a name="p2652mcpsimp"></a><a name="p2652mcpsimp"></a>待签名的HASH值</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2654mcpsimp"><a name="p2654mcpsimp"></a><a name="p2654mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2655mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2657mcpsimp"><a name="p2657mcpsimp"></a><a name="p2657mcpsimp"></a>sign</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2659mcpsimp"><a name="p2659mcpsimp"></a><a name="p2659mcpsimp"></a>HASH签名结果</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2661mcpsimp"><a name="p2661mcpsimp"></a><a name="p2661mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table2663mcpsimp"></a>
<table><thead align="left"><tr id="row2668mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p2670mcpsimp"><a name="p2670mcpsimp"></a><a name="p2670mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p2672mcpsimp"><a name="p2672mcpsimp"></a><a name="p2672mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2674mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2676mcpsimp"><a name="p2676mcpsimp"></a><a name="p2676mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p2678mcpsimp"><a name="p2678mcpsimp"></a><a name="p2678mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row2679mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2681mcpsimp"><a name="p2681mcpsimp"></a><a name="p2681mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

priv\_key、input\_hash和sign不能为空指针；Hi3516CV610只支持SHA256的HASH。

### ot\_mpi\_cipher\_pke\_rsa\_verify<a name="ZH-CN_TOPIC_0000001425944942"></a>

【描述】

RSA验签，与RSA签名相对应。

【语法】

```
td_s32 ot_mpi_cipher_pke_rsa_verify(
    const drv_pke_rsa_pub_key *pub_key,
    drv_pke_rsa_scheme scheme,
    drv_pke_hash_type hash_type,
    drv_pke_data *input_hash,
    const drv_pke_data *sig
);
```

【参数】

<a name="table2293mcpsimp"></a>
<table><thead align="left"><tr id="row2299mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p2301mcpsimp"><a name="p2301mcpsimp"></a><a name="p2301mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p2303mcpsimp"><a name="p2303mcpsimp"></a><a name="p2303mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p2305mcpsimp"><a name="p2305mcpsimp"></a><a name="p2305mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row2307mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2309mcpsimp"><a name="p2309mcpsimp"></a><a name="p2309mcpsimp"></a>pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2311mcpsimp"><a name="p2311mcpsimp"></a><a name="p2311mcpsimp"></a>RSA公钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2313mcpsimp"><a name="p2313mcpsimp"></a><a name="p2313mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2314mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2316mcpsimp"><a name="p2316mcpsimp"></a><a name="p2316mcpsimp"></a>scheme</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2318mcpsimp"><a name="p2318mcpsimp"></a><a name="p2318mcpsimp"></a>RSA签名模式，支持PKCSv15、PKCSv21</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2320mcpsimp"><a name="p2320mcpsimp"></a><a name="p2320mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2321mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2323mcpsimp"><a name="p2323mcpsimp"></a><a name="p2323mcpsimp"></a>hash_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2325mcpsimp"><a name="p2325mcpsimp"></a><a name="p2325mcpsimp"></a>HASH算法类型</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2327mcpsimp"><a name="p2327mcpsimp"></a><a name="p2327mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2328mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2330mcpsimp"><a name="p2330mcpsimp"></a><a name="p2330mcpsimp"></a>input_hash</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2332mcpsimp"><a name="p2332mcpsimp"></a><a name="p2332mcpsimp"></a>已签名的HASH值</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2334mcpsimp"><a name="p2334mcpsimp"></a><a name="p2334mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2335mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2337mcpsimp"><a name="p2337mcpsimp"></a><a name="p2337mcpsimp"></a>sig</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2339mcpsimp"><a name="p2339mcpsimp"></a><a name="p2339mcpsimp"></a>HASH签名结果</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2341mcpsimp"><a name="p2341mcpsimp"></a><a name="p2341mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table2350mcpsimp"></a>
<table><thead align="left"><tr id="row2355mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p2357mcpsimp"><a name="p2357mcpsimp"></a><a name="p2357mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p2359mcpsimp"><a name="p2359mcpsimp"></a><a name="p2359mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2361mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2363mcpsimp"><a name="p2363mcpsimp"></a><a name="p2363mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p2365mcpsimp"><a name="p2365mcpsimp"></a><a name="p2365mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row2366mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

pub\_key、input\_hash、sig不能为空指针。

### ot\_mpi\_cipher\_pke\_rsa\_public\_encrypt<a name="ZH-CN_TOPIC_0000001475943941"></a>

【描述】

RSA公钥加密，与RSA私钥解密相对应。

【语法】

```
td_s32 ot_mpi_cipher_pke_rsa_public_encrypt(
    drv_pke_rsa_scheme scheme,
    drv_pke_hash_type hash_type,
    const drv_pke_rsa_pub_key *pub_key,
    const drv_pke_data *input,
    const drv_pke_data *label,
    drv_pke_data *output);
```

【参数】

<a name="table3033mcpsimp"></a>
<table><thead align="left"><tr id="row3039mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p3041mcpsimp"><a name="p3041mcpsimp"></a><a name="p3041mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p3043mcpsimp"><a name="p3043mcpsimp"></a><a name="p3043mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p3045mcpsimp"><a name="p3045mcpsimp"></a><a name="p3045mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row3047mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3049mcpsimp"><a name="p3049mcpsimp"></a><a name="p3049mcpsimp"></a>scheme</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3051mcpsimp"><a name="p3051mcpsimp"></a><a name="p3051mcpsimp"></a>RSA公钥加密模式，支持PKCSv15、PKCSv21</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3053mcpsimp"><a name="p3053mcpsimp"></a><a name="p3053mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3054mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3056mcpsimp"><a name="p3056mcpsimp"></a><a name="p3056mcpsimp"></a>hash_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3058mcpsimp"><a name="p3058mcpsimp"></a><a name="p3058mcpsimp"></a>HASH算法类型</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3060mcpsimp"><a name="p3060mcpsimp"></a><a name="p3060mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3061mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3063mcpsimp"><a name="p3063mcpsimp"></a><a name="p3063mcpsimp"></a>pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3065mcpsimp"><a name="p3065mcpsimp"></a><a name="p3065mcpsimp"></a>公钥 （e, n）</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3067mcpsimp"><a name="p3067mcpsimp"></a><a name="p3067mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3068mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3070mcpsimp"><a name="p3070mcpsimp"></a><a name="p3070mcpsimp"></a>input</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3072mcpsimp"><a name="p3072mcpsimp"></a><a name="p3072mcpsimp"></a>待加密的消息</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3074mcpsimp"><a name="p3074mcpsimp"></a><a name="p3074mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3075mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3077mcpsimp"><a name="p3077mcpsimp"></a><a name="p3077mcpsimp"></a>label</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3079mcpsimp"><a name="p3079mcpsimp"></a><a name="p3079mcpsimp"></a>OAEP Padding方式中的buffer标识选项</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3081mcpsimp"><a name="p3081mcpsimp"></a><a name="p3081mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3082mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3084mcpsimp"><a name="p3084mcpsimp"></a><a name="p3084mcpsimp"></a>output</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3086mcpsimp"><a name="p3086mcpsimp"></a><a name="p3086mcpsimp"></a>加密完成的密文</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3088mcpsimp"><a name="p3088mcpsimp"></a><a name="p3088mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table3090mcpsimp"></a>
<table><thead align="left"><tr id="row3095mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p3097mcpsimp"><a name="p3097mcpsimp"></a><a name="p3097mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p3099mcpsimp"><a name="p3099mcpsimp"></a><a name="p3099mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3101mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p3103mcpsimp"><a name="p3103mcpsimp"></a><a name="p3103mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p3105mcpsimp"><a name="p3105mcpsimp"></a><a name="p3105mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row3106mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p3108mcpsimp"><a name="p3108mcpsimp"></a><a name="p3108mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   pub\_key、input和output不能为空指针。
-   使用label需要开启宏CONFIG\_PKE\_RSA\_LABEL\_SUPPORT。

### ot\_mpi\_cipher\_pke\_rsa\_private\_decrypt<a name="ZH-CN_TOPIC_0000001476143665"></a>

【描述】

RSA私钥解密，与RSA公钥加密相对应。

【语法】

```
td_s32 ot_mpi_cipher_pke_rsa_private_decrypt(
    drv_pke_rsa_scheme scheme,
    drv_pke_hash_type hash_type,
    const drv_pke_rsa_priv_key *priv_key,
    const drv_pke_data *input,
    const drv_pke_data *label,
    drv_pke_data *output);
```

【参数】

<a name="table2031mcpsimp"></a>
<table><thead align="left"><tr id="row2037mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p2039mcpsimp"><a name="p2039mcpsimp"></a><a name="p2039mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p2041mcpsimp"><a name="p2041mcpsimp"></a><a name="p2041mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p2043mcpsimp"><a name="p2043mcpsimp"></a><a name="p2043mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row2045mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2047mcpsimp"><a name="p2047mcpsimp"></a><a name="p2047mcpsimp"></a>scheme</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2049mcpsimp"><a name="p2049mcpsimp"></a><a name="p2049mcpsimp"></a>RSA私钥解密模式，支持PKCSv15、PKCSv21</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2051mcpsimp"><a name="p2051mcpsimp"></a><a name="p2051mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2052mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2054mcpsimp"><a name="p2054mcpsimp"></a><a name="p2054mcpsimp"></a>hash_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2056mcpsimp"><a name="p2056mcpsimp"></a><a name="p2056mcpsimp"></a>HASH算法类型</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2058mcpsimp"><a name="p2058mcpsimp"></a><a name="p2058mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2059mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2061mcpsimp"><a name="p2061mcpsimp"></a><a name="p2061mcpsimp"></a>priv_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2063mcpsimp"><a name="p2063mcpsimp"></a><a name="p2063mcpsimp"></a>私钥 （d, n）</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2065mcpsimp"><a name="p2065mcpsimp"></a><a name="p2065mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2066mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2068mcpsimp"><a name="p2068mcpsimp"></a><a name="p2068mcpsimp"></a>input</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2070mcpsimp"><a name="p2070mcpsimp"></a><a name="p2070mcpsimp"></a>待解密的密文</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2072mcpsimp"><a name="p2072mcpsimp"></a><a name="p2072mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2073mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2075mcpsimp"><a name="p2075mcpsimp"></a><a name="p2075mcpsimp"></a>label</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2077mcpsimp"><a name="p2077mcpsimp"></a><a name="p2077mcpsimp"></a>OAEP Padding方式中的buffer标识选项</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2079mcpsimp"><a name="p2079mcpsimp"></a><a name="p2079mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2080mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2082mcpsimp"><a name="p2082mcpsimp"></a><a name="p2082mcpsimp"></a>output</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2084mcpsimp"><a name="p2084mcpsimp"></a><a name="p2084mcpsimp"></a>解密完成的消息</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2086mcpsimp"><a name="p2086mcpsimp"></a><a name="p2086mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table2088mcpsimp"></a>
<table><thead align="left"><tr id="row2093mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p2095mcpsimp"><a name="p2095mcpsimp"></a><a name="p2095mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p2097mcpsimp"><a name="p2097mcpsimp"></a><a name="p2097mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2099mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2101mcpsimp"><a name="p2101mcpsimp"></a><a name="p2101mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p2103mcpsimp"><a name="p2103mcpsimp"></a><a name="p2103mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row2104mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2106mcpsimp"><a name="p2106mcpsimp"></a><a name="p2106mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   priv\_key、input和output不能为空指针。
-   使用label需要开启宏CONFIG\_PKE\_RSA\_LABEL\_SUPPORT

### ot\_mpi\_cipher\_pke\_ecc\_gen\_key<a name="ZH-CN_TOPIC_0000001426104230"></a>

【描述】

ECC密钥生成。

【语法】

```
td_s32 ot_mpi_cipher_pke_ecc_gen_key(
    drv_pke_ecc_curve_type curve_type,
    const drv_pke_data *input_priv_key,
    const drv_pke_data *output_priv_key,
    const drv_pke_ecc_point *output_pub_key);
```

【参数】

<a name="table5543mcpsimp"></a>
<table><thead align="left"><tr id="row5549mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p5551mcpsimp"><a name="p5551mcpsimp"></a><a name="p5551mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p5553mcpsimp"><a name="p5553mcpsimp"></a><a name="p5553mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p5555mcpsimp"><a name="p5555mcpsimp"></a><a name="p5555mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row5557mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5559mcpsimp"><a name="p5559mcpsimp"></a><a name="p5559mcpsimp"></a>curve_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5561mcpsimp"><a name="p5561mcpsimp"></a><a name="p5561mcpsimp"></a>ECC曲线参数</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5563mcpsimp"><a name="p5563mcpsimp"></a><a name="p5563mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5564mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5566mcpsimp"><a name="p5566mcpsimp"></a><a name="p5566mcpsimp"></a>input_priv_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5568mcpsimp"><a name="p5568mcpsimp"></a><a name="p5568mcpsimp"></a>可选，指定输入私钥，若指定，则output_priv_key与之相同</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5570mcpsimp"><a name="p5570mcpsimp"></a><a name="p5570mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5571mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5573mcpsimp"><a name="p5573mcpsimp"></a><a name="p5573mcpsimp"></a>output_priv_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5575mcpsimp"><a name="p5575mcpsimp"></a><a name="p5575mcpsimp"></a>生成的私钥，若input_priv_key为空则为随机数生成，反之则为input_priv_key</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5577mcpsimp"><a name="p5577mcpsimp"></a><a name="p5577mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row5578mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5580mcpsimp"><a name="p5580mcpsimp"></a><a name="p5580mcpsimp"></a>output_pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5582mcpsimp"><a name="p5582mcpsimp"></a><a name="p5582mcpsimp"></a>根据私钥生成的公钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5584mcpsimp"><a name="p5584mcpsimp"></a><a name="p5584mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table5586mcpsimp"></a>
<table><thead align="left"><tr id="row5591mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p5593mcpsimp"><a name="p5593mcpsimp"></a><a name="p5593mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p5595mcpsimp"><a name="p5595mcpsimp"></a><a name="p5595mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5597mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5599mcpsimp"><a name="p5599mcpsimp"></a><a name="p5599mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p5601mcpsimp"><a name="p5601mcpsimp"></a><a name="p5601mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5602mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

output\_priv\_key和output\_pub\_key不能为空指针。

### ot\_mpi\_cipher\_pke\_ecc\_gen\_ecdh\_key<a name="ZH-CN_TOPIC_0000001475824233"></a>

【描述】

ECDH密钥交换。

【语法】

```
td_s32 ot_mpi_cipher_pke_ecc_gen_ecdh_key(
    drv_pke_ecc_curve_type curve_type,
    const drv_pke_ecc_point *input_pub_key,
    const drv_pke_data *input_priv_key,
    const drv_pke_data *output_shared_key);
```

【参数】

<a name="table6697mcpsimp"></a>
<table><thead align="left"><tr id="row6703mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p6705mcpsimp"><a name="p6705mcpsimp"></a><a name="p6705mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p6707mcpsimp"><a name="p6707mcpsimp"></a><a name="p6707mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p6709mcpsimp"><a name="p6709mcpsimp"></a><a name="p6709mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row6711mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p1578573723010"><a name="p1578573723010"></a><a name="p1578573723010"></a>curve_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p6715mcpsimp"><a name="p6715mcpsimp"></a><a name="p6715mcpsimp"></a>ECC曲线参数</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p6717mcpsimp"><a name="p6717mcpsimp"></a><a name="p6717mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row6718mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p6720mcpsimp"><a name="p6720mcpsimp"></a><a name="p6720mcpsimp"></a>input_pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p6722mcpsimp"><a name="p6722mcpsimp"></a><a name="p6722mcpsimp"></a>对方公钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p6724mcpsimp"><a name="p6724mcpsimp"></a><a name="p6724mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row6725mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p6727mcpsimp"><a name="p6727mcpsimp"></a><a name="p6727mcpsimp"></a>input_priv_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p6729mcpsimp"><a name="p6729mcpsimp"></a><a name="p6729mcpsimp"></a>我方私钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p6731mcpsimp"><a name="p6731mcpsimp"></a><a name="p6731mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row6732mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p6734mcpsimp"><a name="p6734mcpsimp"></a><a name="p6734mcpsimp"></a>output_shared_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p6736mcpsimp"><a name="p6736mcpsimp"></a><a name="p6736mcpsimp"></a>根据对方公钥和我方私钥计算得到的共享密钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p6738mcpsimp"><a name="p6738mcpsimp"></a><a name="p6738mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table6740mcpsimp"></a>
<table><thead align="left"><tr id="row6745mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p6747mcpsimp"><a name="p6747mcpsimp"></a><a name="p6747mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p6749mcpsimp"><a name="p6749mcpsimp"></a><a name="p6749mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6751mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p6753mcpsimp"><a name="p6753mcpsimp"></a><a name="p6753mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p6755mcpsimp"><a name="p6755mcpsimp"></a><a name="p6755mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row6756mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

input\_pub\_key、input\_priv\_key和output\_shared\_key不能为空指针。

### ot\_mpi\_cipher\_pke\_ecdsa\_sign<a name="ZH-CN_TOPIC_0000001476063713"></a>

【描述】

ECC签名，签名对象必须为HASH值。

【语法】

```
td_s32 ot_mpi_cipher_pke_ecdsa_sign(
    drv_pke_ecc_curve_type curve_type,
    const drv_pke_data *priv_key,
    const drv_pke_data *hash,
    const drv_pke_ecc_sig *sig);
```

【参数】

<a name="table5939mcpsimp"></a>
<table><thead align="left"><tr id="row5945mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p5947mcpsimp"><a name="p5947mcpsimp"></a><a name="p5947mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p5949mcpsimp"><a name="p5949mcpsimp"></a><a name="p5949mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p5951mcpsimp"><a name="p5951mcpsimp"></a><a name="p5951mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row5953mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5955mcpsimp"><a name="p5955mcpsimp"></a><a name="p5955mcpsimp"></a>curve_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5957mcpsimp"><a name="p5957mcpsimp"></a><a name="p5957mcpsimp"></a>ECC曲线参数</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5959mcpsimp"><a name="p5959mcpsimp"></a><a name="p5959mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5960mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5962mcpsimp"><a name="p5962mcpsimp"></a><a name="p5962mcpsimp"></a>priv_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5964mcpsimp"><a name="p5964mcpsimp"></a><a name="p5964mcpsimp"></a>ECC私钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5966mcpsimp"><a name="p5966mcpsimp"></a><a name="p5966mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5967mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5969mcpsimp"><a name="p5969mcpsimp"></a><a name="p5969mcpsimp"></a>hash</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5971mcpsimp"><a name="p5971mcpsimp"></a><a name="p5971mcpsimp"></a>待签名的HASH值</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5973mcpsimp"><a name="p5973mcpsimp"></a><a name="p5973mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5974mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5976mcpsimp"><a name="p5976mcpsimp"></a><a name="p5976mcpsimp"></a>sig</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5978mcpsimp"><a name="p5978mcpsimp"></a><a name="p5978mcpsimp"></a>签名结果</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5980mcpsimp"><a name="p5980mcpsimp"></a><a name="p5980mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table5982mcpsimp"></a>
<table><thead align="left"><tr id="row5987mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p5989mcpsimp"><a name="p5989mcpsimp"></a><a name="p5989mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p5991mcpsimp"><a name="p5991mcpsimp"></a><a name="p5991mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5993mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5995mcpsimp"><a name="p5995mcpsimp"></a><a name="p5995mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p5997mcpsimp"><a name="p5997mcpsimp"></a><a name="p5997mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5998mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p6000mcpsimp"><a name="p6000mcpsimp"></a><a name="p6000mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   priv\_key、hash和sig不能为空指针。
-   可开启宏CONFIG\_PKE\_ECC\_SECURITY\_STRENGTH\_CHECK，增加安全长度检查。

### ot\_mpi\_cipher\_pke\_ecdsa\_verify<a name="ZH-CN_TOPIC_0000001425627366"></a>

【描述】

ECC签名验证，签名对象必须为HASH值。

【语法】

```
td_s32 ot_mpi_cipher_pke_ecdsa_verify(
    drv_pke_ecc_curve_type curve_type,
    const drv_pke_ecc_point *pub_key,
    const drv_pke_data *hash,
    const drv_pke_ecc_sig *sig
);
```

【参数】

<a name="table2745mcpsimp"></a>
<table><thead align="left"><tr id="row2751mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p2753mcpsimp"><a name="p2753mcpsimp"></a><a name="p2753mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p2755mcpsimp"><a name="p2755mcpsimp"></a><a name="p2755mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p2757mcpsimp"><a name="p2757mcpsimp"></a><a name="p2757mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row2759mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2761mcpsimp"><a name="p2761mcpsimp"></a><a name="p2761mcpsimp"></a>curve_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2763mcpsimp"><a name="p2763mcpsimp"></a><a name="p2763mcpsimp"></a>ECC曲线参数</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2765mcpsimp"><a name="p2765mcpsimp"></a><a name="p2765mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2766mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2768mcpsimp"><a name="p2768mcpsimp"></a><a name="p2768mcpsimp"></a>pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2770mcpsimp"><a name="p2770mcpsimp"></a><a name="p2770mcpsimp"></a>ECC公钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2772mcpsimp"><a name="p2772mcpsimp"></a><a name="p2772mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2773mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2775mcpsimp"><a name="p2775mcpsimp"></a><a name="p2775mcpsimp"></a>hash</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2777mcpsimp"><a name="p2777mcpsimp"></a><a name="p2777mcpsimp"></a>待签名的HASH值</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2779mcpsimp"><a name="p2779mcpsimp"></a><a name="p2779mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2780mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2782mcpsimp"><a name="p2782mcpsimp"></a><a name="p2782mcpsimp"></a>sig</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2784mcpsimp"><a name="p2784mcpsimp"></a><a name="p2784mcpsimp"></a>待验证的签名</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2786mcpsimp"><a name="p2786mcpsimp"></a><a name="p2786mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table2795mcpsimp"></a>
<table><thead align="left"><tr id="row2800mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p2802mcpsimp"><a name="p2802mcpsimp"></a><a name="p2802mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p2804mcpsimp"><a name="p2804mcpsimp"></a><a name="p2804mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2806mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2808mcpsimp"><a name="p2808mcpsimp"></a><a name="p2808mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p2810mcpsimp"><a name="p2810mcpsimp"></a><a name="p2810mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row2811mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   pub\_key、hash、sig不能为空指针。
-   可开启宏CONFIG\_PKE\_ECC\_SECURITY\_STRENGTH\_CHECK，增加安全长度检查。

### ot\_mpi\_cipher\_pke\_sm2\_public\_encrypt<a name="ZH-CN_TOPIC_0000001425787338"></a>

【描述】

SM2公钥加密。

【语法】

```
td_s32 ot_mpi_cipher_pke_sm2_public_encrypt(
    const drv_pke_ecc_point *pub_key,
    const drv_pke_data *plain_text,
    drv_pke_data *cipher_text);
```

【参数】

<a name="table3682mcpsimp"></a>
<table><thead align="left"><tr id="row3688mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p3690mcpsimp"><a name="p3690mcpsimp"></a><a name="p3690mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p3692mcpsimp"><a name="p3692mcpsimp"></a><a name="p3692mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p3694mcpsimp"><a name="p3694mcpsimp"></a><a name="p3694mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row3696mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3698mcpsimp"><a name="p3698mcpsimp"></a><a name="p3698mcpsimp"></a>pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3700mcpsimp"><a name="p3700mcpsimp"></a><a name="p3700mcpsimp"></a>SM2公钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3702mcpsimp"><a name="p3702mcpsimp"></a><a name="p3702mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3703mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3705mcpsimp"><a name="p3705mcpsimp"></a><a name="p3705mcpsimp"></a>plain_text</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3707mcpsimp"><a name="p3707mcpsimp"></a><a name="p3707mcpsimp"></a>待加密的消息</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3709mcpsimp"><a name="p3709mcpsimp"></a><a name="p3709mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3710mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3712mcpsimp"><a name="p3712mcpsimp"></a><a name="p3712mcpsimp"></a>cipher_text</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3714mcpsimp"><a name="p3714mcpsimp"></a><a name="p3714mcpsimp"></a>密文</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3716mcpsimp"><a name="p3716mcpsimp"></a><a name="p3716mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table3718mcpsimp"></a>
<table><thead align="left"><tr id="row3723mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p3725mcpsimp"><a name="p3725mcpsimp"></a><a name="p3725mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p3727mcpsimp"><a name="p3727mcpsimp"></a><a name="p3727mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3729mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p3731mcpsimp"><a name="p3731mcpsimp"></a><a name="p3731mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p3733mcpsimp"><a name="p3733mcpsimp"></a><a name="p3733mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row3734mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p3736mcpsimp"><a name="p3736mcpsimp"></a><a name="p3736mcpsimp"></a></p>
<p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

pub\_key、plain\_text、cipher\_text不能为空指针。

### ot\_mpi\_cipher\_pke\_sm2\_private\_decrypt<a name="ZH-CN_TOPIC_0000001425944946"></a>

【描述】

SM2私钥解密。

【语法】

```
td_s32 ot_mpi_cipher_pke_sm2_private_decrypt(
    const drv_pke_data *priv_key,
    const drv_pke_data *cipher_text,
    drv_pke_data *plain_text);
```

【参数】

<a name="table4667mcpsimp"></a>
<table><thead align="left"><tr id="row4673mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p4675mcpsimp"><a name="p4675mcpsimp"></a><a name="p4675mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p4677mcpsimp"><a name="p4677mcpsimp"></a><a name="p4677mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p4679mcpsimp"><a name="p4679mcpsimp"></a><a name="p4679mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row4681mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p4683mcpsimp"><a name="p4683mcpsimp"></a><a name="p4683mcpsimp"></a>priv_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p4685mcpsimp"><a name="p4685mcpsimp"></a><a name="p4685mcpsimp"></a>Sm2私钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p4687mcpsimp"><a name="p4687mcpsimp"></a><a name="p4687mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row4688mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p4690mcpsimp"><a name="p4690mcpsimp"></a><a name="p4690mcpsimp"></a>cipher_text</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p4692mcpsimp"><a name="p4692mcpsimp"></a><a name="p4692mcpsimp"></a>待解密的密文</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p4694mcpsimp"><a name="p4694mcpsimp"></a><a name="p4694mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row4695mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p4697mcpsimp"><a name="p4697mcpsimp"></a><a name="p4697mcpsimp"></a>plain_text</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p4699mcpsimp"><a name="p4699mcpsimp"></a><a name="p4699mcpsimp"></a>解密的消息</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p4701mcpsimp"><a name="p4701mcpsimp"></a><a name="p4701mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table4703mcpsimp"></a>
<table><thead align="left"><tr id="row4708mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p4710mcpsimp"><a name="p4710mcpsimp"></a><a name="p4710mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p4712mcpsimp"><a name="p4712mcpsimp"></a><a name="p4712mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row4714mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p4716mcpsimp"><a name="p4716mcpsimp"></a><a name="p4716mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p4718mcpsimp"><a name="p4718mcpsimp"></a><a name="p4718mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row4719mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

priv\_key、plain\_text、cipher\_text不能为空指针。

### ot\_mpi\_cipher\_pke\_check\_dot\_on\_curve<a name="ZH-CN_TOPIC_0000001475943945"></a>

【描述】

检查点是否在曲线上。

【语法】

```
td_s32 ot_mpi_cipher_pke_check_dot_on_curve(drv_pke_ecc_curve_type curve_type, const drv_pke_ecc_point *pub_key, td_bool *is_on_curve);
```

【参数】

<a name="table5296mcpsimp"></a>
<table><thead align="left"><tr id="row5302mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p5304mcpsimp"><a name="p5304mcpsimp"></a><a name="p5304mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p5306mcpsimp"><a name="p5306mcpsimp"></a><a name="p5306mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p5308mcpsimp"><a name="p5308mcpsimp"></a><a name="p5308mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row5310mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2761mcpsimp"><a name="p2761mcpsimp"></a><a name="p2761mcpsimp"></a>curve_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2763mcpsimp"><a name="p2763mcpsimp"></a><a name="p2763mcpsimp"></a>ECC曲线参数</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2765mcpsimp"><a name="p2765mcpsimp"></a><a name="p2765mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5317mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2768mcpsimp"><a name="p2768mcpsimp"></a><a name="p2768mcpsimp"></a>pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2770mcpsimp"><a name="p2770mcpsimp"></a><a name="p2770mcpsimp"></a>ECC公钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2772mcpsimp"><a name="p2772mcpsimp"></a><a name="p2772mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5324mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5326mcpsimp"><a name="p5326mcpsimp"></a><a name="p5326mcpsimp"></a>is_on_curve</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5328mcpsimp"><a name="p5328mcpsimp"></a><a name="p5328mcpsimp"></a>是否在曲线上</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5330mcpsimp"><a name="p5330mcpsimp"></a><a name="p5330mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table5332mcpsimp"></a>
<table><thead align="left"><tr id="row5337mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p5339mcpsimp"><a name="p5339mcpsimp"></a><a name="p5339mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p5341mcpsimp"><a name="p5341mcpsimp"></a><a name="p5341mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5343mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5345mcpsimp"><a name="p5345mcpsimp"></a><a name="p5345mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p5347mcpsimp"><a name="p5347mcpsimp"></a><a name="p5347mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5348mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

curve\_type、pub\_key、is\_on\_curve不能为空指针。

### ot\_mpi\_cipher\_pke\_sm2\_dsa\_hash<a name="ZH-CN_TOPIC_0000001476143669"></a>

【描述】

使用sm3计算sm2签名验证的HASH值。

【语法】

```
td_s32 ot_mpi_cipher_pke_sm2_dsa_hash(const drv_pke_data *sm2_id, const drv_pke_ecc_point *pub_key, const drv_pke_msg *msg, drv_pke_data *hash);
```

【参数】

<a name="table4589mcpsimp"></a>
<table><thead align="left"><tr id="row4595mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p4597mcpsimp"><a name="p4597mcpsimp"></a><a name="p4597mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p4599mcpsimp"><a name="p4599mcpsimp"></a><a name="p4599mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p4601mcpsimp"><a name="p4601mcpsimp"></a><a name="p4601mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row4603mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p4605mcpsimp"><a name="p4605mcpsimp"></a><a name="p4605mcpsimp"></a>sm2_id</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p4607mcpsimp"><a name="p4607mcpsimp"></a><a name="p4607mcpsimp"></a>Sm2的id值</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p4609mcpsimp"><a name="p4609mcpsimp"></a><a name="p4609mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row4610mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p4612mcpsimp"><a name="p4612mcpsimp"></a><a name="p4612mcpsimp"></a>pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p4614mcpsimp"><a name="p4614mcpsimp"></a><a name="p4614mcpsimp"></a>Sm2公钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p4616mcpsimp"><a name="p4616mcpsimp"></a><a name="p4616mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row4617mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p4619mcpsimp"><a name="p4619mcpsimp"></a><a name="p4619mcpsimp"></a>msg</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p4621mcpsimp"><a name="p4621mcpsimp"></a><a name="p4621mcpsimp"></a>待计算sm3 HASH的消息</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p4623mcpsimp"><a name="p4623mcpsimp"></a><a name="p4623mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row4624mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p4626mcpsimp"><a name="p4626mcpsimp"></a><a name="p4626mcpsimp"></a>hash</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p4628mcpsimp"><a name="p4628mcpsimp"></a><a name="p4628mcpsimp"></a>HASH结果</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p4630mcpsimp"><a name="p4630mcpsimp"></a><a name="p4630mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table4632mcpsimp"></a>
<table><thead align="left"><tr id="row4637mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p4639mcpsimp"><a name="p4639mcpsimp"></a><a name="p4639mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p4641mcpsimp"><a name="p4641mcpsimp"></a><a name="p4641mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row4643mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p4645mcpsimp"><a name="p4645mcpsimp"></a><a name="p4645mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p4647mcpsimp"><a name="p4647mcpsimp"></a><a name="p4647mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row4648mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p4650mcpsimp"><a name="p4650mcpsimp"></a><a name="p4650mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

sm2\_id、pub\_key、msg、hash不能为空指针。

### ot\_mpi\_cipher\_pke\_eddsa\_sign<a name="ZH-CN_TOPIC_0000001426104234"></a>

【描述】

使用爱德华曲线进行EDDSA签名。

【语法】

```
td_s32 ot_mpi_cipher_pke_eddsa_sign(drv_pke_ecc_curve_type curve_type, const drv_pke_data *priv_key, const drv_pke_msg *msg, const drv_pke_ecc_sig *sig);
```

【参数】

<a name="table5618mcpsimp"></a>
<table><thead align="left"><tr id="row5624mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p5626mcpsimp"><a name="p5626mcpsimp"></a><a name="p5626mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p5628mcpsimp"><a name="p5628mcpsimp"></a><a name="p5628mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p5630mcpsimp"><a name="p5630mcpsimp"></a><a name="p5630mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row5632mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5634mcpsimp"><a name="p5634mcpsimp"></a><a name="p5634mcpsimp"></a>curve_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5636mcpsimp"><a name="p5636mcpsimp"></a><a name="p5636mcpsimp"></a>ECC曲线参数</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5638mcpsimp"><a name="p5638mcpsimp"></a><a name="p5638mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5639mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5641mcpsimp"><a name="p5641mcpsimp"></a><a name="p5641mcpsimp"></a>priv_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5643mcpsimp"><a name="p5643mcpsimp"></a><a name="p5643mcpsimp"></a>私钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5645mcpsimp"><a name="p5645mcpsimp"></a><a name="p5645mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5646mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5648mcpsimp"><a name="p5648mcpsimp"></a><a name="p5648mcpsimp"></a>msg</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5650mcpsimp"><a name="p5650mcpsimp"></a><a name="p5650mcpsimp"></a>待签名的消息</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5652mcpsimp"><a name="p5652mcpsimp"></a><a name="p5652mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5653mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5655mcpsimp"><a name="p5655mcpsimp"></a><a name="p5655mcpsimp"></a>sig</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5657mcpsimp"><a name="p5657mcpsimp"></a><a name="p5657mcpsimp"></a>签名结果</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5659mcpsimp"><a name="p5659mcpsimp"></a><a name="p5659mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table5661mcpsimp"></a>
<table><thead align="left"><tr id="row5666mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p5668mcpsimp"><a name="p5668mcpsimp"></a><a name="p5668mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p5670mcpsimp"><a name="p5670mcpsimp"></a><a name="p5670mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5672mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5674mcpsimp"><a name="p5674mcpsimp"></a><a name="p5674mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p5676mcpsimp"><a name="p5676mcpsimp"></a><a name="p5676mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5677mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

priv\_key、msg、sig不能为空指针。

### ot\_mpi\_cipher\_pke\_eddsa\_verify<a name="ZH-CN_TOPIC_0000001475824237"></a>

【描述】

使用爱德华曲线进行eddsa签名验证。

【语法】

```
td_s32 ot_mpi_cipher_pke_eddsa_verify(drv_pke_ecc_curve_type curve_type, const [drv_pke_ecc_point](#ZH-CN_TOPIC_0000001425627402) *pub_key, const [drv_pke_msg](#ZH-CN_TOPIC_0000001430000028) *msg, const [drv_pke_ecc_sig](#ZH-CN_TOPIC_0000001425787374) *sig);
```

```
td_s32 ot_mpi_cipher_pke_eddsa_verify(drv_pke_ecc_curve_type curve_type, const drv_pke_ecc_point *pub_key, const drv_pke_msg *msg, const drv_pke_ecc_sig *sig);
```

【参数】

<a name="table648mcpsimp"></a>
<table><thead align="left"><tr id="row654mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p656mcpsimp"><a name="p656mcpsimp"></a><a name="p656mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p658mcpsimp"><a name="p658mcpsimp"></a><a name="p658mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p660mcpsimp"><a name="p660mcpsimp"></a><a name="p660mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row662mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p664mcpsimp"><a name="p664mcpsimp"></a><a name="p664mcpsimp"></a>curve_type</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p666mcpsimp"><a name="p666mcpsimp"></a><a name="p666mcpsimp"></a>ECC曲线参数</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p668mcpsimp"><a name="p668mcpsimp"></a><a name="p668mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row669mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p671mcpsimp"><a name="p671mcpsimp"></a><a name="p671mcpsimp"></a>pub_key</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p673mcpsimp"><a name="p673mcpsimp"></a><a name="p673mcpsimp"></a>公钥</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p675mcpsimp"><a name="p675mcpsimp"></a><a name="p675mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row676mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p678mcpsimp"><a name="p678mcpsimp"></a><a name="p678mcpsimp"></a>msg</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p680mcpsimp"><a name="p680mcpsimp"></a><a name="p680mcpsimp"></a>签名的消息</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p682mcpsimp"><a name="p682mcpsimp"></a><a name="p682mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row683mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p685mcpsimp"><a name="p685mcpsimp"></a><a name="p685mcpsimp"></a>sig</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p687mcpsimp"><a name="p687mcpsimp"></a><a name="p687mcpsimp"></a>签名</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p689mcpsimp"><a name="p689mcpsimp"></a><a name="p689mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table691mcpsimp"></a>
<table><thead align="left"><tr id="row696mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p698mcpsimp"><a name="p698mcpsimp"></a><a name="p698mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p700mcpsimp"><a name="p700mcpsimp"></a><a name="p700mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row702mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p704mcpsimp"><a name="p704mcpsimp"></a><a name="p704mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p706mcpsimp"><a name="p706mcpsimp"></a><a name="p706mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row707mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p709mcpsimp"><a name="p709mcpsimp"></a><a name="p709mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

pub\_key、msg、sig不能为空指针。

## SPACC SYMC API<a name="ZH-CN_TOPIC_0000001476063717"></a>

-   **[ot\_mpi\_cipher\_symc\_init](#ZH-CN_TOPIC_0000001425627370)**  

-   **[ot\_mpi\_cipher\_symc\_deinit](#ZH-CN_TOPIC_0000001425787342)**  

-   **[ot\_mpi\_cipher\_symc\_create](#ZH-CN_TOPIC_0000001425944950)**  

-   **[ot\_mpi\_cipher\_symc\_destroy](#ZH-CN_TOPIC_0000001475943949)**  

-   **[ot\_mpi\_cipher\_symc\_set\_config](#ZH-CN_TOPIC_0000001476143673)**  

-   **[ot\_mpi\_cipher\_symc\_attach](#ZH-CN_TOPIC_0000001475824241)**  

-   **[ot\_mpi\_cipher\_symc\_encrypt](#ZH-CN_TOPIC_0000001476063721)**  

-   **[ot\_mpi\_cipher\_symc\_decrypt](#ZH-CN_TOPIC_0000001425627374)**  

-   **[ot\_mpi\_cipher\_symc\_get\_tag](#ZH-CN_TOPIC_0000001475943953)**  

-   **[ot\_mpi\_cipher\_mac\_start](#ZH-CN_TOPIC_0000001476143677)**  

-   **[ot\_mpi\_cipher\_mac\_update](#ZH-CN_TOPIC_0000001426104242)**  

-   **[ot\_mpi\_cipher\_mac\_finish](#ZH-CN_TOPIC_0000001475824245)**  

### ot\_mpi\_cipher\_symc\_init<a name="ZH-CN_TOPIC_0000001425627370"></a>

【描述】

SYMC 模块初始化。

【语法】

```
td_s32 ot_mpi_cipher_symc_init(td_void);
```

【返回值】

<a name="table6080mcpsimp"></a>
<table><thead align="left"><tr id="row6085mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p6087mcpsimp"><a name="p6087mcpsimp"></a><a name="p6087mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p6089mcpsimp"><a name="p6089mcpsimp"></a><a name="p6089mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6091mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p6093mcpsimp"><a name="p6093mcpsimp"></a><a name="p6093mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p6095mcpsimp"><a name="p6095mcpsimp"></a><a name="p6095mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row6096mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

无

### ot\_mpi\_cipher\_symc\_deinit<a name="ZH-CN_TOPIC_0000001425787342"></a>

【描述】

SYMC 模块去初始化。

【语法】

```
td_s32 ot_mpi_cipher_symc_deinit(td_void);
```

【返回值】

<a name="table1663mcpsimp"></a>
<table><thead align="left"><tr id="row1668mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p1670mcpsimp"><a name="p1670mcpsimp"></a><a name="p1670mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p1672mcpsimp"><a name="p1672mcpsimp"></a><a name="p1672mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1674mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1676mcpsimp"><a name="p1676mcpsimp"></a><a name="p1676mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1678mcpsimp"><a name="p1678mcpsimp"></a><a name="p1678mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row183011929143915"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

该接口不会返回失败，若接口内出错会打印 warn 日志。

### ot\_mpi\_cipher\_symc\_create<a name="ZH-CN_TOPIC_0000001425944950"></a>

【描述】

SYMC 模块创建通道。

【语法】

```
td_s32 ot_mpi_cipher_symc_create(td_handle *symc_handle, const crypto_symc_attr *symc_attr);
```

【参数】

<a name="table3362mcpsimp"></a>
<table><thead align="left"><tr id="row3368mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p3370mcpsimp"><a name="p3370mcpsimp"></a><a name="p3370mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p3372mcpsimp"><a name="p3372mcpsimp"></a><a name="p3372mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p3374mcpsimp"><a name="p3374mcpsimp"></a><a name="p3374mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row3376mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3378mcpsimp"><a name="p3378mcpsimp"></a><a name="p3378mcpsimp"></a>symc_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3380mcpsimp"><a name="p3380mcpsimp"></a><a name="p3380mcpsimp"></a>SYMC句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3382mcpsimp"><a name="p3382mcpsimp"></a><a name="p3382mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row3383mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p3385mcpsimp"><a name="p3385mcpsimp"></a><a name="p3385mcpsimp"></a>symc_attr</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p3387mcpsimp"><a name="p3387mcpsimp"></a><a name="p3387mcpsimp"></a>SYMC通道属性</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p3389mcpsimp"><a name="p3389mcpsimp"></a><a name="p3389mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table3391mcpsimp"></a>
<table><thead align="left"><tr id="row3396mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p3398mcpsimp"><a name="p3398mcpsimp"></a><a name="p3398mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p3400mcpsimp"><a name="p3400mcpsimp"></a><a name="p3400mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3402mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p3404mcpsimp"><a name="p3404mcpsimp"></a><a name="p3404mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p3406mcpsimp"><a name="p3406mcpsimp"></a><a name="p3406mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row3407mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   最多只支持创建32个通道。Hi3516CV610、Hi3511CV100默认为8通道。
-   通道数可通过头文件crypto\_features.h中宏定义CONFIG\_SYMC\_VIRT\_CHN\_NUM进行调整。
-   symc\_handle、symc\_attr不能为空指针。

### ot\_mpi\_cipher\_symc\_destroy<a name="ZH-CN_TOPIC_0000001475943949"></a>

【描述】

SYMC 模块销毁通道。

【语法】

```
td_s32 ot_mpi_cipher_symc_destroy(td_handle symc_handle);
```

【参数】

<a name="table807mcpsimp"></a>
<table><thead align="left"><tr id="row813mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p815mcpsimp"><a name="p815mcpsimp"></a><a name="p815mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p817mcpsimp"><a name="p817mcpsimp"></a><a name="p817mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p819mcpsimp"><a name="p819mcpsimp"></a><a name="p819mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row821mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p823mcpsimp"><a name="p823mcpsimp"></a><a name="p823mcpsimp"></a>symc_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p825mcpsimp"><a name="p825mcpsimp"></a><a name="p825mcpsimp"></a>SYMC句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p827mcpsimp"><a name="p827mcpsimp"></a><a name="p827mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table829mcpsimp"></a>
<table><thead align="left"><tr id="row834mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p836mcpsimp"><a name="p836mcpsimp"></a><a name="p836mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p838mcpsimp"><a name="p838mcpsimp"></a><a name="p838mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row840mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p842mcpsimp"><a name="p842mcpsimp"></a><a name="p842mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p844mcpsimp"><a name="p844mcpsimp"></a><a name="p844mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row845mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

无。

### ot\_mpi\_cipher\_symc\_set\_config<a name="ZH-CN_TOPIC_0000001476143673"></a>

【描述】

SYMC 模块设置算法参数。

【语法】

```
td_s32 ot_mpi_cipher_symc_set_config(td_handle symc_handle, const crypto_symc_ctrl_t *symc_ctrl);
```

【参数】

<a name="table6299mcpsimp"></a>
<table><thead align="left"><tr id="row6305mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p6307mcpsimp"><a name="p6307mcpsimp"></a><a name="p6307mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p6309mcpsimp"><a name="p6309mcpsimp"></a><a name="p6309mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p6311mcpsimp"><a name="p6311mcpsimp"></a><a name="p6311mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row6313mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p6315mcpsimp"><a name="p6315mcpsimp"></a><a name="p6315mcpsimp"></a>symc_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p6317mcpsimp"><a name="p6317mcpsimp"></a><a name="p6317mcpsimp"></a>SYMC句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p6319mcpsimp"><a name="p6319mcpsimp"></a><a name="p6319mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row6320mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p6322mcpsimp"><a name="p6322mcpsimp"></a><a name="p6322mcpsimp"></a>symc_ctrl</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p6324mcpsimp"><a name="p6324mcpsimp"></a><a name="p6324mcpsimp"></a>算法参数结构体</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p6326mcpsimp"><a name="p6326mcpsimp"></a><a name="p6326mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table6328mcpsimp"></a>
<table><thead align="left"><tr id="row6333mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p6335mcpsimp"><a name="p6335mcpsimp"></a><a name="p6335mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p6337mcpsimp"><a name="p6337mcpsimp"></a><a name="p6337mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6339mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p6341mcpsimp"><a name="p6341mcpsimp"></a><a name="p6341mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p6343mcpsimp"><a name="p6343mcpsimp"></a><a name="p6343mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row6344mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p6346mcpsimp"><a name="p6346mcpsimp"></a><a name="p6346mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

symc\_ctrl不能为空指针。

### ot\_mpi\_cipher\_symc\_attach<a name="ZH-CN_TOPIC_0000001475824241"></a>

【描述】

SYMC 模块绑定 KEYSLOT 句柄。

【语法】

```
td_s32 ot_mpi_cipher_symc_attach(td_handle symc_handle, td_handle keyslot_handle);
```

【参数】

<a name="table1603mcpsimp"></a>
<table><thead align="left"><tr id="row1609mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p1611mcpsimp"><a name="p1611mcpsimp"></a><a name="p1611mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p1613mcpsimp"><a name="p1613mcpsimp"></a><a name="p1613mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p1615mcpsimp"><a name="p1615mcpsimp"></a><a name="p1615mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row1617mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p1619mcpsimp"><a name="p1619mcpsimp"></a><a name="p1619mcpsimp"></a>symc_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p1621mcpsimp"><a name="p1621mcpsimp"></a><a name="p1621mcpsimp"></a>SYMC句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p1623mcpsimp"><a name="p1623mcpsimp"></a><a name="p1623mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row1624mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p1626mcpsimp"><a name="p1626mcpsimp"></a><a name="p1626mcpsimp"></a>keyslot_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p1628mcpsimp"><a name="p1628mcpsimp"></a><a name="p1628mcpsimp"></a>KEYSLOT 句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p1630mcpsimp"><a name="p1630mcpsimp"></a><a name="p1630mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table1632mcpsimp"></a>
<table><thead align="left"><tr id="row1637mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p1639mcpsimp"><a name="p1639mcpsimp"></a><a name="p1639mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p1641mcpsimp"><a name="p1641mcpsimp"></a><a name="p1641mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1643mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p1645mcpsimp"><a name="p1645mcpsimp"></a><a name="p1645mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1647mcpsimp"><a name="p1647mcpsimp"></a><a name="p1647mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row1648mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

此接口应在[ot\_mpi\_cipher\_symc\_set\_config](#ZH-CN_TOPIC_0000001476143673)前调用。

### ot\_mpi\_cipher\_symc\_encrypt<a name="ZH-CN_TOPIC_0000001476063721"></a>

【描述】

SYMC 模块加密。

【语法】

```
td_s32 ot_mpi_cipher_symc_encrypt(td_handle symc_handle, const crypto_buf_attr *src_buf, const crypto_buf_attr *dst_buf, td_u32 length);
```

【参数】

<a name="table719mcpsimp"></a>
<table><thead align="left"><tr id="row725mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p727mcpsimp"><a name="p727mcpsimp"></a><a name="p727mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p729mcpsimp"><a name="p729mcpsimp"></a><a name="p729mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p731mcpsimp"><a name="p731mcpsimp"></a><a name="p731mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row733mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p735mcpsimp"><a name="p735mcpsimp"></a><a name="p735mcpsimp"></a>symc_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p737mcpsimp"><a name="p737mcpsimp"></a><a name="p737mcpsimp"></a>SYMC句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p739mcpsimp"><a name="p739mcpsimp"></a><a name="p739mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row740mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p742mcpsimp"><a name="p742mcpsimp"></a><a name="p742mcpsimp"></a>src_buf</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p744mcpsimp"><a name="p744mcpsimp"></a><a name="p744mcpsimp"></a>源数据buf</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p746mcpsimp"><a name="p746mcpsimp"></a><a name="p746mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row747mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p749mcpsimp"><a name="p749mcpsimp"></a><a name="p749mcpsimp"></a>dst_buf</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p751mcpsimp"><a name="p751mcpsimp"></a><a name="p751mcpsimp"></a>目的数据buf</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p753mcpsimp"><a name="p753mcpsimp"></a><a name="p753mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row754mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p756mcpsimp"><a name="p756mcpsimp"></a><a name="p756mcpsimp"></a>length</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p758mcpsimp"><a name="p758mcpsimp"></a><a name="p758mcpsimp"></a>数据长度</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p760mcpsimp"><a name="p760mcpsimp"></a><a name="p760mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table762mcpsimp"></a>
<table><thead align="left"><tr id="row767mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p769mcpsimp"><a name="p769mcpsimp"></a><a name="p769mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p771mcpsimp"><a name="p771mcpsimp"></a><a name="p771mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row773mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p775mcpsimp"><a name="p775mcpsimp"></a><a name="p775mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p777mcpsimp"><a name="p777mcpsimp"></a><a name="p777mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row778mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p782mcpsimp"><a name="p782mcpsimp"></a><a name="p782mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   src\_buf和dst\_buf 仅支持 phys\_addr 内存类型。
-   src\_buf和dst\_buf 不能为空指针。

### ot\_mpi\_cipher\_symc\_decrypt<a name="ZH-CN_TOPIC_0000001425627374"></a>

【描述】

SYMC 模块解密。

【语法】

```
td_s32 ot_mpi_cipher_symc_decrypt(td_handle symc_handle, const crypto_buf_attr *src_buf, const crypto_buf_attr *dst_buf, td_u32 length);
```

【参数】

<a name="table2121mcpsimp"></a>
<table><thead align="left"><tr id="row2127mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p2129mcpsimp"><a name="p2129mcpsimp"></a><a name="p2129mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p2131mcpsimp"><a name="p2131mcpsimp"></a><a name="p2131mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p2133mcpsimp"><a name="p2133mcpsimp"></a><a name="p2133mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row2135mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2137mcpsimp"><a name="p2137mcpsimp"></a><a name="p2137mcpsimp"></a>symc_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2139mcpsimp"><a name="p2139mcpsimp"></a><a name="p2139mcpsimp"></a>SYMC句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2141mcpsimp"><a name="p2141mcpsimp"></a><a name="p2141mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2142mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2144mcpsimp"><a name="p2144mcpsimp"></a><a name="p2144mcpsimp"></a>src_buf</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2146mcpsimp"><a name="p2146mcpsimp"></a><a name="p2146mcpsimp"></a>源数据buf</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2148mcpsimp"><a name="p2148mcpsimp"></a><a name="p2148mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2149mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2151mcpsimp"><a name="p2151mcpsimp"></a><a name="p2151mcpsimp"></a>dst_buf</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2153mcpsimp"><a name="p2153mcpsimp"></a><a name="p2153mcpsimp"></a>目的数据buf</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2155mcpsimp"><a name="p2155mcpsimp"></a><a name="p2155mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row2156mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2158mcpsimp"><a name="p2158mcpsimp"></a><a name="p2158mcpsimp"></a>length</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2160mcpsimp"><a name="p2160mcpsimp"></a><a name="p2160mcpsimp"></a>数据长度</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2162mcpsimp"><a name="p2162mcpsimp"></a><a name="p2162mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table2164mcpsimp"></a>
<table><thead align="left"><tr id="row2169mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p2171mcpsimp"><a name="p2171mcpsimp"></a><a name="p2171mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p2173mcpsimp"><a name="p2173mcpsimp"></a><a name="p2173mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2175mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2177mcpsimp"><a name="p2177mcpsimp"></a><a name="p2177mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p2179mcpsimp"><a name="p2179mcpsimp"></a><a name="p2179mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row2180mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2182mcpsimp"><a name="p2182mcpsimp"></a><a name="p2182mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   src\_buf和dst\_buf仅支持 phys\_addr 内存类型。
-   src\_buf和dst\_buf不能为空指针。

### ot\_mpi\_cipher\_symc\_get\_tag<a name="ZH-CN_TOPIC_0000001475943953"></a>

【描述】

SYMC 模块获取 Tag 值。

【语法】

```
td_s32 ot_mpi_cipher_symc_get_tag(td_handle symc_handle, td_u8 *tag, td_u32 tag_length);
```

【参数】

<a name="table5470mcpsimp"></a>
<table><thead align="left"><tr id="row5476mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p5478mcpsimp"><a name="p5478mcpsimp"></a><a name="p5478mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p5480mcpsimp"><a name="p5480mcpsimp"></a><a name="p5480mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p5482mcpsimp"><a name="p5482mcpsimp"></a><a name="p5482mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row5484mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5486mcpsimp"><a name="p5486mcpsimp"></a><a name="p5486mcpsimp"></a>symc_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5488mcpsimp"><a name="p5488mcpsimp"></a><a name="p5488mcpsimp"></a>SYMC句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5490mcpsimp"><a name="p5490mcpsimp"></a><a name="p5490mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5491mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5493mcpsimp"><a name="p5493mcpsimp"></a><a name="p5493mcpsimp"></a>tag</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5495mcpsimp"><a name="p5495mcpsimp"></a><a name="p5495mcpsimp"></a>tag 值</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5497mcpsimp"><a name="p5497mcpsimp"></a><a name="p5497mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row5498mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p5500mcpsimp"><a name="p5500mcpsimp"></a><a name="p5500mcpsimp"></a>tag_length</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p5502mcpsimp"><a name="p5502mcpsimp"></a><a name="p5502mcpsimp"></a>tag 值长度</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p5504mcpsimp"><a name="p5504mcpsimp"></a><a name="p5504mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table5506mcpsimp"></a>
<table><thead align="left"><tr id="row5511mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p5513mcpsimp"><a name="p5513mcpsimp"></a><a name="p5513mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p5515mcpsimp"><a name="p5515mcpsimp"></a><a name="p5515mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5517mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5519mcpsimp"><a name="p5519mcpsimp"></a><a name="p5519mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p5521mcpsimp"><a name="p5521mcpsimp"></a><a name="p5521mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5522mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5524mcpsimp"><a name="p5524mcpsimp"></a><a name="p5524mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

tag不能为空指针。

### ot\_mpi\_cipher\_mac\_start<a name="ZH-CN_TOPIC_0000001476143677"></a>

【描述】

SYMC 模块创建 MAC 句柄。

【语法】

```
td_s32 ot_mpi_cipher_mac_start(td_handle *symc_handle, const crypto_symc_mac_attr *mac_attr);
```

【参数】

<a name="table4734mcpsimp"></a>
<table><thead align="left"><tr id="row4740mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p4742mcpsimp"><a name="p4742mcpsimp"></a><a name="p4742mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p4744mcpsimp"><a name="p4744mcpsimp"></a><a name="p4744mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p4746mcpsimp"><a name="p4746mcpsimp"></a><a name="p4746mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row4748mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p4750mcpsimp"><a name="p4750mcpsimp"></a><a name="p4750mcpsimp"></a>symc_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p4752mcpsimp"><a name="p4752mcpsimp"></a><a name="p4752mcpsimp"></a>SYMC句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p4754mcpsimp"><a name="p4754mcpsimp"></a><a name="p4754mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row4755mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p4757mcpsimp"><a name="p4757mcpsimp"></a><a name="p4757mcpsimp"></a>mac_attr</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p4759mcpsimp"><a name="p4759mcpsimp"></a><a name="p4759mcpsimp"></a>mac 算法参数</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p4761mcpsimp"><a name="p4761mcpsimp"></a><a name="p4761mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table4763mcpsimp"></a>
<table><thead align="left"><tr id="row4768mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p4770mcpsimp"><a name="p4770mcpsimp"></a><a name="p4770mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p4772mcpsimp"><a name="p4772mcpsimp"></a><a name="p4772mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row4774mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p4776mcpsimp"><a name="p4776mcpsimp"></a><a name="p4776mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p4778mcpsimp"><a name="p4778mcpsimp"></a><a name="p4778mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row4779mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p4781mcpsimp"><a name="p4781mcpsimp"></a><a name="p4781mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

symc\_handle、mac\_attr不能为空指针。

### ot\_mpi\_cipher\_mac\_update<a name="ZH-CN_TOPIC_0000001426104242"></a>

【描述】

对传入 SYMC 模块的数据进行 MAC 计算。

【语法】

```
td_s32 ot_mpi_cipher_mac_update(td_handle symc_handle, const crypto_buf_attr *src_buf, td_u32 length);
```

【参数】

<a name="table6399mcpsimp"></a>
<table><thead align="left"><tr id="row6405mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p6407mcpsimp"><a name="p6407mcpsimp"></a><a name="p6407mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p6409mcpsimp"><a name="p6409mcpsimp"></a><a name="p6409mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p6411mcpsimp"><a name="p6411mcpsimp"></a><a name="p6411mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row6413mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p6415mcpsimp"><a name="p6415mcpsimp"></a><a name="p6415mcpsimp"></a>symc_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p6417mcpsimp"><a name="p6417mcpsimp"></a><a name="p6417mcpsimp"></a>SYMC句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p6419mcpsimp"><a name="p6419mcpsimp"></a><a name="p6419mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row6420mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p6422mcpsimp"><a name="p6422mcpsimp"></a><a name="p6422mcpsimp"></a>src_buf</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p6424mcpsimp"><a name="p6424mcpsimp"></a><a name="p6424mcpsimp"></a>数据buf</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p6426mcpsimp"><a name="p6426mcpsimp"></a><a name="p6426mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row6427mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p6429mcpsimp"><a name="p6429mcpsimp"></a><a name="p6429mcpsimp"></a>length</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p6431mcpsimp"><a name="p6431mcpsimp"></a><a name="p6431mcpsimp"></a>数据长度</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p6433mcpsimp"><a name="p6433mcpsimp"></a><a name="p6433mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table6435mcpsimp"></a>
<table><thead align="left"><tr id="row6440mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p6442mcpsimp"><a name="p6442mcpsimp"></a><a name="p6442mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p6444mcpsimp"><a name="p6444mcpsimp"></a><a name="p6444mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6446mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p6448mcpsimp"><a name="p6448mcpsimp"></a><a name="p6448mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p6450mcpsimp"><a name="p6450mcpsimp"></a><a name="p6450mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row6451mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2770143184111"><a name="p2770143184111"></a><a name="p2770143184111"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

-   length 要求为16字节的整数倍且不为0，最大长度为4294901760（即16进制0xFFFF0000）；
-   src\_buf不能为空指针。

### ot\_mpi\_cipher\_mac\_finish<a name="ZH-CN_TOPIC_0000001475824245"></a>

【描述】

获取 SYMC 模块数据的 MAC 计算结果。

【语法】

```
td_s32 ot_mpi_cipher_mac_finish(td_handle symc_handle, td_u8 *mac, td_u32 *mac_length);
```

【参数】

<a name="table2426mcpsimp"></a>
<table><thead align="left"><tr id="row2432mcpsimp"><th class="cellrowborder" valign="top" width="25.742574257425744%" id="mcps1.1.4.1.1"><p id="p2434mcpsimp"><a name="p2434mcpsimp"></a><a name="p2434mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49.504950495049506%" id="mcps1.1.4.1.2"><p id="p2436mcpsimp"><a name="p2436mcpsimp"></a><a name="p2436mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="24.752475247524753%" id="mcps1.1.4.1.3"><p id="p2438mcpsimp"><a name="p2438mcpsimp"></a><a name="p2438mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row2440mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2442mcpsimp"><a name="p2442mcpsimp"></a><a name="p2442mcpsimp"></a>symc_handle</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2444mcpsimp"><a name="p2444mcpsimp"></a><a name="p2444mcpsimp"></a>SYMC句柄</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2446mcpsimp"><a name="p2446mcpsimp"></a><a name="p2446mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2447mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2449mcpsimp"><a name="p2449mcpsimp"></a><a name="p2449mcpsimp"></a>mac</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2451mcpsimp"><a name="p2451mcpsimp"></a><a name="p2451mcpsimp"></a>mac 结果</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2453mcpsimp"><a name="p2453mcpsimp"></a><a name="p2453mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row2454mcpsimp"><td class="cellrowborder" valign="top" width="25.742574257425744%" headers="mcps1.1.4.1.1 "><p id="p2456mcpsimp"><a name="p2456mcpsimp"></a><a name="p2456mcpsimp"></a>mac_length</p>
</td>
<td class="cellrowborder" valign="top" width="49.504950495049506%" headers="mcps1.1.4.1.2 "><p id="p2458mcpsimp"><a name="p2458mcpsimp"></a><a name="p2458mcpsimp"></a>输入为传入的mac指针buf长度，输出为mac实际长度</p>
</td>
<td class="cellrowborder" valign="top" width="24.752475247524753%" headers="mcps1.1.4.1.3 "><p id="p2460mcpsimp"><a name="p2460mcpsimp"></a><a name="p2460mcpsimp"></a>输入/输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table2462mcpsimp"></a>
<table><thead align="left"><tr id="row2467mcpsimp"><th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.1"><p id="p2469mcpsimp"><a name="p2469mcpsimp"></a><a name="p2469mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.2"><p id="p2471mcpsimp"><a name="p2471mcpsimp"></a><a name="p2471mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2473mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p2475mcpsimp"><a name="p2475mcpsimp"></a><a name="p2475mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p2477mcpsimp"><a name="p2477mcpsimp"></a><a name="p2477mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row2478mcpsimp"><td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_cipher.h
-   库文件：libot\_mpi\_cipher.a

【注意】

mac、mac\_length不能为空指针。

## KM<a name="ZH-CN_TOPIC_0000001476063725"></a>

-   **[ot\_mpi\_km\_init](#ZH-CN_TOPIC_0000001425627378)**  

-   **[ot\_mpi\_km\_deinit](#ZH-CN_TOPIC_0000001425787350)**  

-   **[ot\_mpi\_klad\_create](#ZH-CN_TOPIC_0000001425944958)**  

-   **[ot\_mpi\_klad\_destroy](#ZH-CN_TOPIC_0000001475943957)**  

-   **[ot\_mpi\_klad\_attach](#ZH-CN_TOPIC_0000001476143681)**  

-   **[ot\_mpi\_klad\_detach](#ZH-CN_TOPIC_0000001426104246)**  

-   **[ot\_mpi\_klad\_set\_attr](#ZH-CN_TOPIC_0000001475824249)**  

-   **[ot\_mpi\_klad\_get\_attr](#ZH-CN_TOPIC_0000001476063729)**  

-   **[ot\_mpi\_klad\_set\_session\_key](#ZH-CN_TOPIC_0000001425627382)**  

-   **[ot\_mpi\_klad\_set\_content\_key](#ZH-CN_TOPIC_0000001425787354)**  

-   **[ot\_mpi\_klad\_set\_clear\_key](#ZH-CN_TOPIC_0000001425944962)**  

-   **[ot\_mpi\_keyslot\_create](#ZH-CN_TOPIC_0000001475943961)**  

-   **[ot\_mpi\_keyslot\_destroy](#ZH-CN_TOPIC_0000001476143685)**  

-   **[ot\_mpi\_klad\_set\_effective\_key](#ZH-CN_TOPIC_0000001843466309)**  

### ot\_mpi\_km\_init<a name="ZH-CN_TOPIC_0000001425627378"></a>

【描述】

初始化KLAD模块。

【语法】

```
td_s32 ot_mpi_km_init(td_void);
```

【返回值】

<a name="table5440mcpsimp"></a>
<table><thead align="left"><tr id="row5445mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p5447mcpsimp"><a name="p5447mcpsimp"></a><a name="p5447mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p5449mcpsimp"><a name="p5449mcpsimp"></a><a name="p5449mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5451mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5453mcpsimp"><a name="p5453mcpsimp"></a><a name="p5453mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p5455mcpsimp"><a name="p5455mcpsimp"></a><a name="p5455mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5456mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5458mcpsimp"><a name="p5458mcpsimp"></a><a name="p5458mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

无

### ot\_mpi\_km\_deinit<a name="ZH-CN_TOPIC_0000001425787350"></a>

【描述】

去初始化KLAD模块。

【语法】

```
td_s32 ot_mpi_km_deinit(td_void);
```

【返回值】

<a name="table5780mcpsimp"></a>
<table><thead align="left"><tr id="row5785mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p5787mcpsimp"><a name="p5787mcpsimp"></a><a name="p5787mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p5789mcpsimp"><a name="p5789mcpsimp"></a><a name="p5789mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5791mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5793mcpsimp"><a name="p5793mcpsimp"></a><a name="p5793mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p5795mcpsimp"><a name="p5795mcpsimp"></a><a name="p5795mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5796mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5798mcpsimp"><a name="p5798mcpsimp"></a><a name="p5798mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

km模块必须已经初始化。

### ot\_mpi\_klad\_create<a name="ZH-CN_TOPIC_0000001425944958"></a>

【描述】

创建KLAD句柄。

【语法】

```
td_s32 ot_mpi_klad_create(crypto_handle *mpi_klad_handle);
```

【参数】

<a name="table1253mcpsimp"></a>
<table><thead align="left"><tr id="row1259mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p1261mcpsimp"><a name="p1261mcpsimp"></a><a name="p1261mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p1263mcpsimp"><a name="p1263mcpsimp"></a><a name="p1263mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p1265mcpsimp"><a name="p1265mcpsimp"></a><a name="p1265mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row1267mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p1269mcpsimp"><a name="p1269mcpsimp"></a><a name="p1269mcpsimp"></a>mpi_klad_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p1271mcpsimp"><a name="p1271mcpsimp"></a><a name="p1271mcpsimp"></a>KLAD句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p1273mcpsimp"><a name="p1273mcpsimp"></a><a name="p1273mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table1275mcpsimp"></a>
<table><thead align="left"><tr id="row1280mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p1282mcpsimp"><a name="p1282mcpsimp"></a><a name="p1282mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p1284mcpsimp"><a name="p1284mcpsimp"></a><a name="p1284mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1286mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p1288mcpsimp"><a name="p1288mcpsimp"></a><a name="p1288mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1290mcpsimp"><a name="p1290mcpsimp"></a><a name="p1290mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row1291mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p1293mcpsimp"><a name="p1293mcpsimp"></a><a name="p1293mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

mpi\_klad\_handle不能为空。

### ot\_mpi\_klad\_destroy<a name="ZH-CN_TOPIC_0000001475943957"></a>

【描述】

销毁KLAD句柄。

【语法】

```
td_s32 ot_mpi_klad_destroy(crypto_handle mpi_klad_handle);
```

【参数】

<a name="table6164mcpsimp"></a>
<table><thead align="left"><tr id="row6170mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p6172mcpsimp"><a name="p6172mcpsimp"></a><a name="p6172mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p6174mcpsimp"><a name="p6174mcpsimp"></a><a name="p6174mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p6176mcpsimp"><a name="p6176mcpsimp"></a><a name="p6176mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row6178mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p6180mcpsimp"><a name="p6180mcpsimp"></a><a name="p6180mcpsimp"></a>mpi_klad_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p6182mcpsimp"><a name="p6182mcpsimp"></a><a name="p6182mcpsimp"></a>KLAD句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p6184mcpsimp"><a name="p6184mcpsimp"></a><a name="p6184mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table6186mcpsimp"></a>
<table><thead align="left"><tr id="row6191mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p6193mcpsimp"><a name="p6193mcpsimp"></a><a name="p6193mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p6195mcpsimp"><a name="p6195mcpsimp"></a><a name="p6195mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6197mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p6199mcpsimp"><a name="p6199mcpsimp"></a><a name="p6199mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p6201mcpsimp"><a name="p6201mcpsimp"></a><a name="p6201mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row6202mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p6204mcpsimp"><a name="p6204mcpsimp"></a><a name="p6204mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   KLAD句柄必须已创建。
-   销毁KLAD句柄的task必须与创建KLAD句柄的task是同一个。

### ot\_mpi\_klad\_attach<a name="ZH-CN_TOPIC_0000001476143681"></a>

【描述】

绑定KLAD句柄与KEYSLOT通道。

【语法】

```
td_s32 ot_mpi_klad_attach(crypto_handle mpi_klad_handle, km_klad_dest_type klad_type, crypto_handle mpi_keyslot_handle);
```

【参数】

<a name="table2827mcpsimp"></a>
<table><thead align="left"><tr id="row2833mcpsimp"><th class="cellrowborder" valign="top" width="26.280000000000005%" id="mcps1.1.4.1.1"><p id="p2835mcpsimp"><a name="p2835mcpsimp"></a><a name="p2835mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="52.820000000000014%" id="mcps1.1.4.1.2"><p id="p2837mcpsimp"><a name="p2837mcpsimp"></a><a name="p2837mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="20.900000000000002%" id="mcps1.1.4.1.3"><p id="p2839mcpsimp"><a name="p2839mcpsimp"></a><a name="p2839mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row2841mcpsimp"><td class="cellrowborder" valign="top" width="26.280000000000005%" headers="mcps1.1.4.1.1 "><p id="p2843mcpsimp"><a name="p2843mcpsimp"></a><a name="p2843mcpsimp"></a>mpi_klad_handle</p>
</td>
<td class="cellrowborder" valign="top" width="52.820000000000014%" headers="mcps1.1.4.1.2 "><p id="p2845mcpsimp"><a name="p2845mcpsimp"></a><a name="p2845mcpsimp"></a>KLAD句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="20.900000000000002%" headers="mcps1.1.4.1.3 "><p id="p2847mcpsimp"><a name="p2847mcpsimp"></a><a name="p2847mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2848mcpsimp"><td class="cellrowborder" valign="top" width="26.280000000000005%" headers="mcps1.1.4.1.1 "><p id="p2850mcpsimp"><a name="p2850mcpsimp"></a><a name="p2850mcpsimp"></a>klad_type</p>
</td>
<td class="cellrowborder" valign="top" width="52.820000000000014%" headers="mcps1.1.4.1.2 "><p id="p2852mcpsimp"><a name="p2852mcpsimp"></a><a name="p2852mcpsimp"></a>绑定的KEYSLOT类型。</p>
</td>
<td class="cellrowborder" valign="top" width="20.900000000000002%" headers="mcps1.1.4.1.3 "><p id="p2854mcpsimp"><a name="p2854mcpsimp"></a><a name="p2854mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row2855mcpsimp"><td class="cellrowborder" valign="top" width="26.280000000000005%" headers="mcps1.1.4.1.1 "><p id="p2857mcpsimp"><a name="p2857mcpsimp"></a><a name="p2857mcpsimp"></a>mpi_keyslot_handle</p>
</td>
<td class="cellrowborder" valign="top" width="52.820000000000014%" headers="mcps1.1.4.1.2 "><p id="p2859mcpsimp"><a name="p2859mcpsimp"></a><a name="p2859mcpsimp"></a>当klad_type为MCIPHER或HMAC时，指KEYSLOT句柄；当klad_type为FLASH，指km_klad_flash_key_type。</p>
</td>
<td class="cellrowborder" valign="top" width="20.900000000000002%" headers="mcps1.1.4.1.3 "><p id="p2861mcpsimp"><a name="p2861mcpsimp"></a><a name="p2861mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table2863mcpsimp"></a>
<table><thead align="left"><tr id="row2868mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p2870mcpsimp"><a name="p2870mcpsimp"></a><a name="p2870mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p2872mcpsimp"><a name="p2872mcpsimp"></a><a name="p2872mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2874mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p2876mcpsimp"><a name="p2876mcpsimp"></a><a name="p2876mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p2878mcpsimp"><a name="p2878mcpsimp"></a><a name="p2878mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row2879mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p2881mcpsimp"><a name="p2881mcpsimp"></a><a name="p2881mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   KLAD句柄必须已创建。
-   执行绑定操作的task必须与创建KLAD句柄的task是同一个。

### ot\_mpi\_klad\_detach<a name="ZH-CN_TOPIC_0000001426104246"></a>

【描述】

解绑KLAD句柄与KEYSLOT通道。

【语法】

```
td_s32 ot_mpi_klad_detach(crypto_handle mpi_klad_handle, km_klad_dest_type klad_type, crypto_handle mpi_keyslot_handle);
```

【参数】

<a name="table3494mcpsimp"></a>
<table><thead align="left"><tr id="row3500mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p3502mcpsimp"><a name="p3502mcpsimp"></a><a name="p3502mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p3504mcpsimp"><a name="p3504mcpsimp"></a><a name="p3504mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p3506mcpsimp"><a name="p3506mcpsimp"></a><a name="p3506mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row3508mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p3510mcpsimp"><a name="p3510mcpsimp"></a><a name="p3510mcpsimp"></a>mpi_klad_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p3512mcpsimp"><a name="p3512mcpsimp"></a><a name="p3512mcpsimp"></a>KLAD句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p3514mcpsimp"><a name="p3514mcpsimp"></a><a name="p3514mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3515mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p3517mcpsimp"><a name="p3517mcpsimp"></a><a name="p3517mcpsimp"></a>klad_type</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p3519mcpsimp"><a name="p3519mcpsimp"></a><a name="p3519mcpsimp"></a>解绑的KEYSLOT类型。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p3521mcpsimp"><a name="p3521mcpsimp"></a><a name="p3521mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3522mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p3524mcpsimp"><a name="p3524mcpsimp"></a><a name="p3524mcpsimp"></a>mpi_keyslot_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p3526mcpsimp"><a name="p3526mcpsimp"></a><a name="p3526mcpsimp"></a>当klad_type为MCIPHER或HMAC时，指KEYSLOT句柄；当klad_type为FLASH，指km_klad_flash_key_type。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p3528mcpsimp"><a name="p3528mcpsimp"></a><a name="p3528mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table3530mcpsimp"></a>
<table><thead align="left"><tr id="row3535mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p3537mcpsimp"><a name="p3537mcpsimp"></a><a name="p3537mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p3539mcpsimp"><a name="p3539mcpsimp"></a><a name="p3539mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3541mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p3543mcpsimp"><a name="p3543mcpsimp"></a><a name="p3543mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p3545mcpsimp"><a name="p3545mcpsimp"></a><a name="p3545mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row3546mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p3548mcpsimp"><a name="p3548mcpsimp"></a><a name="p3548mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   KLAD句柄必须已创建。
-   KLAD句柄必须已绑定了KEYSLOT通道。
-   执行解绑操作的task必须与创建KLAD句柄的task是同一个。

### ot\_mpi\_klad\_set\_attr<a name="ZH-CN_TOPIC_0000001475824249"></a>

【描述】

设置KLAD句柄属性。

【语法】

```
td_s32 ot_mpi_klad_set_attr(crypto_handle mpi_klad_handle, const km_klad_attr *attr);
```

【参数】

<a name="table1853mcpsimp"></a>
<table><thead align="left"><tr id="row1859mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p1861mcpsimp"><a name="p1861mcpsimp"></a><a name="p1861mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p1863mcpsimp"><a name="p1863mcpsimp"></a><a name="p1863mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p1865mcpsimp"><a name="p1865mcpsimp"></a><a name="p1865mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row1867mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p1869mcpsimp"><a name="p1869mcpsimp"></a><a name="p1869mcpsimp"></a>mpi_klad_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p1871mcpsimp"><a name="p1871mcpsimp"></a><a name="p1871mcpsimp"></a>KLAD句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p1873mcpsimp"><a name="p1873mcpsimp"></a><a name="p1873mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row1874mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p1876mcpsimp"><a name="p1876mcpsimp"></a><a name="p1876mcpsimp"></a>attr</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p1878mcpsimp"><a name="p1878mcpsimp"></a><a name="p1878mcpsimp"></a>KLAD句柄属性指针。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p1880mcpsimp"><a name="p1880mcpsimp"></a><a name="p1880mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table1882mcpsimp"></a>
<table><thead align="left"><tr id="row1887mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p1889mcpsimp"><a name="p1889mcpsimp"></a><a name="p1889mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p1891mcpsimp"><a name="p1891mcpsimp"></a><a name="p1891mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1893mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p1895mcpsimp"><a name="p1895mcpsimp"></a><a name="p1895mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1897mcpsimp"><a name="p1897mcpsimp"></a><a name="p1897mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row1898mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p1900mcpsimp"><a name="p1900mcpsimp"></a><a name="p1900mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   KLAD句柄必须已创建。
-   KLAD句柄属性指针不能为空。
-   执行set操作的task必须与创建KLAD句柄的task是同一个。

### ot\_mpi\_klad\_get\_attr<a name="ZH-CN_TOPIC_0000001476063729"></a>

【描述】

获取KLAD句柄属性。

【语法】

```
td_s32 ot_mpi_klad_get_attr(crypto_handle mpi_klad_handle, km_klad_attr *attr);
```

【参数】

<a name="table6468mcpsimp"></a>
<table><thead align="left"><tr id="row6474mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p6476mcpsimp"><a name="p6476mcpsimp"></a><a name="p6476mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p6478mcpsimp"><a name="p6478mcpsimp"></a><a name="p6478mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p6480mcpsimp"><a name="p6480mcpsimp"></a><a name="p6480mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row6482mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p6484mcpsimp"><a name="p6484mcpsimp"></a><a name="p6484mcpsimp"></a>mpi_klad_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p6486mcpsimp"><a name="p6486mcpsimp"></a><a name="p6486mcpsimp"></a>KLAD句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p6488mcpsimp"><a name="p6488mcpsimp"></a><a name="p6488mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row6489mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p6491mcpsimp"><a name="p6491mcpsimp"></a><a name="p6491mcpsimp"></a>attr</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p6493mcpsimp"><a name="p6493mcpsimp"></a><a name="p6493mcpsimp"></a>KLAD句柄属性的指针。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p6495mcpsimp"><a name="p6495mcpsimp"></a><a name="p6495mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table6497mcpsimp"></a>
<table><thead align="left"><tr id="row6502mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p6504mcpsimp"><a name="p6504mcpsimp"></a><a name="p6504mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p6506mcpsimp"><a name="p6506mcpsimp"></a><a name="p6506mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6508mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p6510mcpsimp"><a name="p6510mcpsimp"></a><a name="p6510mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p6512mcpsimp"><a name="p6512mcpsimp"></a><a name="p6512mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row6513mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p6515mcpsimp"><a name="p6515mcpsimp"></a><a name="p6515mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   KLAD句柄必须已创建。
-   KLAD句柄属性指针不能为空。
-   执行get操作的task必须与创建KLAD句柄的task是同一个。

### ot\_mpi\_klad\_set\_session\_key<a name="ZH-CN_TOPIC_0000001425627382"></a>

【描述】

设置密文密钥一级密钥。

【语法】

```
td_s32 ot_mpi_klad_set_session_key(crypto_handle mpi_klad_handle, const km_klad_session_key *key);
```

【参数】

<a name="table1534mcpsimp"></a>
<table><thead align="left"><tr id="row1540mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p1542mcpsimp"><a name="p1542mcpsimp"></a><a name="p1542mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p1544mcpsimp"><a name="p1544mcpsimp"></a><a name="p1544mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p1546mcpsimp"><a name="p1546mcpsimp"></a><a name="p1546mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row1548mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p1550mcpsimp"><a name="p1550mcpsimp"></a><a name="p1550mcpsimp"></a>mpi_klad_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p1552mcpsimp"><a name="p1552mcpsimp"></a><a name="p1552mcpsimp"></a>KLAD句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p1554mcpsimp"><a name="p1554mcpsimp"></a><a name="p1554mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row1555mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p1557mcpsimp"><a name="p1557mcpsimp"></a><a name="p1557mcpsimp"></a>key</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p1559mcpsimp"><a name="p1559mcpsimp"></a><a name="p1559mcpsimp"></a>存储一级key属性的指针。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p1561mcpsimp"><a name="p1561mcpsimp"></a><a name="p1561mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table1563mcpsimp"></a>
<table><thead align="left"><tr id="row1568mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p1570mcpsimp"><a name="p1570mcpsimp"></a><a name="p1570mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p1572mcpsimp"><a name="p1572mcpsimp"></a><a name="p1572mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1574mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p1576mcpsimp"><a name="p1576mcpsimp"></a><a name="p1576mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1578mcpsimp"><a name="p1578mcpsimp"></a><a name="p1578mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row1579mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p1581mcpsimp"><a name="p1581mcpsimp"></a><a name="p1581mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   KLAD句柄必须已创建。
-   存储一级key属性的指针不能为空。
-   执行操作的task必须与创建KLAD句柄的task是同一个。
-   Hi3516CV610、Hi3511CV100不支持此接口。

### ot\_mpi\_klad\_set\_content\_key<a name="ZH-CN_TOPIC_0000001425787354"></a>

【描述】

设置密文密钥二级密钥。

【语法】

```
td_s32 ot_mpi_klad_set_content_key(crypto_handle mpi_klad_handle, const km_klad_content_key *key);
```

【参数】

<a name="table3180mcpsimp"></a>
<table><thead align="left"><tr id="row3186mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p3188mcpsimp"><a name="p3188mcpsimp"></a><a name="p3188mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p3190mcpsimp"><a name="p3190mcpsimp"></a><a name="p3190mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p3192mcpsimp"><a name="p3192mcpsimp"></a><a name="p3192mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row3194mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p3196mcpsimp"><a name="p3196mcpsimp"></a><a name="p3196mcpsimp"></a>mpi_klad_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p3198mcpsimp"><a name="p3198mcpsimp"></a><a name="p3198mcpsimp"></a>KLAD句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p3200mcpsimp"><a name="p3200mcpsimp"></a><a name="p3200mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3201mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p3203mcpsimp"><a name="p3203mcpsimp"></a><a name="p3203mcpsimp"></a>key</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p3205mcpsimp"><a name="p3205mcpsimp"></a><a name="p3205mcpsimp"></a>存储二级key属性的指针。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p3207mcpsimp"><a name="p3207mcpsimp"></a><a name="p3207mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table3209mcpsimp"></a>
<table><thead align="left"><tr id="row3214mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p3216mcpsimp"><a name="p3216mcpsimp"></a><a name="p3216mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p3218mcpsimp"><a name="p3218mcpsimp"></a><a name="p3218mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3220mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p3222mcpsimp"><a name="p3222mcpsimp"></a><a name="p3222mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p3224mcpsimp"><a name="p3224mcpsimp"></a><a name="p3224mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row3225mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p3227mcpsimp"><a name="p3227mcpsimp"></a><a name="p3227mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   KLAD句柄必须已创建。
-   存储二级key属性的指针不能为空。
-   执行操作的task必须与创建KLAD句柄的task是同一个。
-   Hi3516CV610、Hi3511CV100不支持此接口。

### ot\_mpi\_klad\_set\_clear\_key<a name="ZH-CN_TOPIC_0000001425944962"></a>

【描述】

设置明文密钥。

【语法】

```
td_s32 ot_mpi_klad_set_clear_key(crypto_handle mpi_klad_handle, const km_klad_clear_key *key);
```

【参数】

<a name="table5233mcpsimp"></a>
<table><thead align="left"><tr id="row5239mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p5241mcpsimp"><a name="p5241mcpsimp"></a><a name="p5241mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p5243mcpsimp"><a name="p5243mcpsimp"></a><a name="p5243mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p5245mcpsimp"><a name="p5245mcpsimp"></a><a name="p5245mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row5247mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p5249mcpsimp"><a name="p5249mcpsimp"></a><a name="p5249mcpsimp"></a>mpi_klad_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p5251mcpsimp"><a name="p5251mcpsimp"></a><a name="p5251mcpsimp"></a>KLAD句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p5253mcpsimp"><a name="p5253mcpsimp"></a><a name="p5253mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5254mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p5256mcpsimp"><a name="p5256mcpsimp"></a><a name="p5256mcpsimp"></a>key</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p5258mcpsimp"><a name="p5258mcpsimp"></a><a name="p5258mcpsimp"></a>存储明文key属性的指针。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p5260mcpsimp"><a name="p5260mcpsimp"></a><a name="p5260mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table5262mcpsimp"></a>
<table><thead align="left"><tr id="row5267mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p5269mcpsimp"><a name="p5269mcpsimp"></a><a name="p5269mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p5271mcpsimp"><a name="p5271mcpsimp"></a><a name="p5271mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5273mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5275mcpsimp"><a name="p5275mcpsimp"></a><a name="p5275mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p5277mcpsimp"><a name="p5277mcpsimp"></a><a name="p5277mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5278mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5280mcpsimp"><a name="p5280mcpsimp"></a><a name="p5280mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   KLAD句柄必须已创建。
-   存储明文key属性的指针不能为空。
-   执行操作的task必须与创建KLAD句柄的task是同一个。

### ot\_mpi\_keyslot\_create<a name="ZH-CN_TOPIC_0000001475943961"></a>

【描述】

创建KEYSLOT句柄。

【语法】

```
td_s32 ot_mpi_keyslot_create(crypto_handle *mpi_keyslot_handle, km_keyslot_type keyslot_type);
```

【参数】

<a name="table588mcpsimp"></a>
<table><thead align="left"><tr id="row594mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p596mcpsimp"><a name="p596mcpsimp"></a><a name="p596mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p598mcpsimp"><a name="p598mcpsimp"></a><a name="p598mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p600mcpsimp"><a name="p600mcpsimp"></a><a name="p600mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row602mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p604mcpsimp"><a name="p604mcpsimp"></a><a name="p604mcpsimp"></a>mpi_keyslot_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p606mcpsimp"><a name="p606mcpsimp"></a><a name="p606mcpsimp"></a>KEYSLOT句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p608mcpsimp"><a name="p608mcpsimp"></a><a name="p608mcpsimp"></a>输出</p>
</td>
</tr>
<tr id="row609mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p611mcpsimp"><a name="p611mcpsimp"></a><a name="p611mcpsimp"></a>keyslot_type</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p613mcpsimp"><a name="p613mcpsimp"></a><a name="p613mcpsimp"></a>KEYSLOT类型。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p615mcpsimp"><a name="p615mcpsimp"></a><a name="p615mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table617mcpsimp"></a>
<table><thead align="left"><tr id="row622mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p624mcpsimp"><a name="p624mcpsimp"></a><a name="p624mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p626mcpsimp"><a name="p626mcpsimp"></a><a name="p626mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row628mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p630mcpsimp"><a name="p630mcpsimp"></a><a name="p630mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p632mcpsimp"><a name="p632mcpsimp"></a><a name="p632mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row633mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p635mcpsimp"><a name="p635mcpsimp"></a><a name="p635mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   Hi3516CV610对称算法支持2个硬件通道，Hi3511CV100对称算法支持8个硬件通道，两者的hash算法都只支持2个硬件通道。
-   km\_keyslot\_type参数目前不生效，默认为KM\_KEYSLOT\_TYPE\_MCIPHER，实际的密钥类型由ot\_mpi\_klad\_attach接口km\_klad\_dest\_type参数决定。

### ot\_mpi\_keyslot\_destroy<a name="ZH-CN_TOPIC_0000001476143685"></a>

【描述】

销毁KEYSLOT句柄。

【语法】

```
td_s32 ot_mpi_keyslot_destroy(crypto_handle mpi_keyslot_handle);
```

【参数】

<a name="table6109mcpsimp"></a>
<table><thead align="left"><tr id="row6115mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p6117mcpsimp"><a name="p6117mcpsimp"></a><a name="p6117mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p6119mcpsimp"><a name="p6119mcpsimp"></a><a name="p6119mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p6121mcpsimp"><a name="p6121mcpsimp"></a><a name="p6121mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row6123mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p6125mcpsimp"><a name="p6125mcpsimp"></a><a name="p6125mcpsimp"></a>mpi_keyslot_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p6127mcpsimp"><a name="p6127mcpsimp"></a><a name="p6127mcpsimp"></a>KEYSLOT句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p6129mcpsimp"><a name="p6129mcpsimp"></a><a name="p6129mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table6131mcpsimp"></a>
<table><thead align="left"><tr id="row6136mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p6138mcpsimp"><a name="p6138mcpsimp"></a><a name="p6138mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p6140mcpsimp"><a name="p6140mcpsimp"></a><a name="p6140mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6142mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p6144mcpsimp"><a name="p6144mcpsimp"></a><a name="p6144mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p6146mcpsimp"><a name="p6146mcpsimp"></a><a name="p6146mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row6147mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p6149mcpsimp"><a name="p6149mcpsimp"></a><a name="p6149mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   KEYSLOT句柄必须已创建。
-   执行操作的task必须与创建KEYSLOT句柄的task是同一个。
-   此API是销毁KM模块中KEYSLOT句柄的相关资源，销毁后对应的KEYSLOT行为与具体芯片有关。不要在销毁后再使用此KEYSLOT。

### ot\_mpi\_klad\_set\_effective\_key<a name="ZH-CN_TOPIC_0000001843466309"></a>

【描述】

设置硬件派生密钥。

【语法】

```
td_s32 ot_mpi_klad_set_effective_key(crypto_handle mpi_klad_handle, const km_klad_effective_key *key);
```

【参数】

<a name="table5233mcpsimp"></a>
<table><thead align="left"><tr id="row5239mcpsimp"><th class="cellrowborder" valign="top" width="27%" id="mcps1.1.4.1.1"><p id="p5241mcpsimp"><a name="p5241mcpsimp"></a><a name="p5241mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="51%" id="mcps1.1.4.1.2"><p id="p5243mcpsimp"><a name="p5243mcpsimp"></a><a name="p5243mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="22%" id="mcps1.1.4.1.3"><p id="p5245mcpsimp"><a name="p5245mcpsimp"></a><a name="p5245mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row5247mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p5249mcpsimp"><a name="p5249mcpsimp"></a><a name="p5249mcpsimp"></a>mpi_klad_handle</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p5251mcpsimp"><a name="p5251mcpsimp"></a><a name="p5251mcpsimp"></a>KLAD句柄。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p5253mcpsimp"><a name="p5253mcpsimp"></a><a name="p5253mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5254mcpsimp"><td class="cellrowborder" valign="top" width="27%" headers="mcps1.1.4.1.1 "><p id="p5256mcpsimp"><a name="p5256mcpsimp"></a><a name="p5256mcpsimp"></a>key</p>
</td>
<td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.4.1.2 "><p id="p5258mcpsimp"><a name="p5258mcpsimp"></a><a name="p5258mcpsimp"></a>存储effective key属性的指针。</p>
</td>
<td class="cellrowborder" valign="top" width="22%" headers="mcps1.1.4.1.3 "><p id="p5260mcpsimp"><a name="p5260mcpsimp"></a><a name="p5260mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table5262mcpsimp"></a>
<table><thead align="left"><tr id="row5267mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p5269mcpsimp"><a name="p5269mcpsimp"></a><a name="p5269mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p5271mcpsimp"><a name="p5271mcpsimp"></a><a name="p5271mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5273mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5275mcpsimp"><a name="p5275mcpsimp"></a><a name="p5275mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p5277mcpsimp"><a name="p5277mcpsimp"></a><a name="p5277mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5278mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5280mcpsimp"><a name="p5280mcpsimp"></a><a name="p5280mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p68301518542"><a name="p68301518542"></a><a name="p68301518542"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ot\_mpi\_km.h
-   库文件：libot\_mpi\_km.a

【注意】

-   KLAD句柄必须已创建。
-   存储effective key属性的指针不能为空。
-   执行操作的task必须与创建KLAD句柄的task是同一个。

## OTP<a name="ZH-CN_TOPIC_0000001426104250"></a>

-   **[ot\_mpi\_otp\_init](#ZH-CN_TOPIC_0000001475824253)**  

-   **[ot\_mpi\_otp\_deinit](#ZH-CN_TOPIC_0000001476063733)**  

-   **[ot\_mpi\_otp\_read\_word](#ZH-CN_TOPIC_0000001425627386)**  

-   **[ot\_mpi\_otp\_read\_byte](#ZH-CN_TOPIC_0000001425787358)**  

-   **[ot\_mpi\_otp\_write\_byte](#ZH-CN_TOPIC_0000001425944966)**  

### ot\_mpi\_otp\_init<a name="ZH-CN_TOPIC_0000001475824253"></a>

【描述】

OTP模块初始化。

【语法】

```
td_s32 ot_mpi_otp_init(td_void);
```

【返回值】

<a name="table424mcpsimp"></a>
<table><thead align="left"><tr id="row429mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p431mcpsimp"><a name="p431mcpsimp"></a><a name="p431mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p433mcpsimp"><a name="p433mcpsimp"></a><a name="p433mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row435mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p437mcpsimp"><a name="p437mcpsimp"></a><a name="p437mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p439mcpsimp"><a name="p439mcpsimp"></a><a name="p439mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row440mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p442mcpsimp"><a name="p442mcpsimp"></a><a name="p442mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ss\_mpi\_otp.h
-   库文件：libss\_mpi\_otp.a

【注意】

无

### ot\_mpi\_otp\_deinit<a name="ZH-CN_TOPIC_0000001476063733"></a>

【描述】

OTP模块去初始化。

【语法】

```
td_s32 ot_mpi_otp_deinit(td_void);
```

【返回值】

<a name="table1309mcpsimp"></a>
<table><thead align="left"><tr id="row1314mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p1316mcpsimp"><a name="p1316mcpsimp"></a><a name="p1316mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p1318mcpsimp"><a name="p1318mcpsimp"></a><a name="p1318mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1320mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p1322mcpsimp"><a name="p1322mcpsimp"></a><a name="p1322mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1324mcpsimp"><a name="p1324mcpsimp"></a><a name="p1324mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row1325mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p1327mcpsimp"><a name="p1327mcpsimp"></a><a name="p1327mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ss\_mpi\_otp.h
-   库文件：libss\_mpi\_otp.a

【注意】

无。

### ot\_mpi\_otp\_read\_word<a name="ZH-CN_TOPIC_0000001425627386"></a>

【描述】

按字读取指定OTP地址中的值。

【语法】

```
td_s32 ot_mpi_otp_read_word(td_u32 offset, td_u32 *data);
```

【参数】

<a name="table1791mcpsimp"></a>
<table><thead align="left"><tr id="row1797mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.4.1.1"><p id="p1799mcpsimp"><a name="p1799mcpsimp"></a><a name="p1799mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.4.1.2"><p id="p1801mcpsimp"><a name="p1801mcpsimp"></a><a name="p1801mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="23%" id="mcps1.1.4.1.3"><p id="p1803mcpsimp"><a name="p1803mcpsimp"></a><a name="p1803mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row1805mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.4.1.1 "><p id="p1807mcpsimp"><a name="p1807mcpsimp"></a><a name="p1807mcpsimp"></a>offset</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.4.1.2 "><p id="p1809mcpsimp"><a name="p1809mcpsimp"></a><a name="p1809mcpsimp"></a>要执行读操作的OTP地址。</p>
</td>
<td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.4.1.3 "><p id="p1811mcpsimp"><a name="p1811mcpsimp"></a><a name="p1811mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row1812mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.4.1.1 "><p id="p1814mcpsimp"><a name="p1814mcpsimp"></a><a name="p1814mcpsimp"></a>data</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.4.1.2 "><p id="p1816mcpsimp"><a name="p1816mcpsimp"></a><a name="p1816mcpsimp"></a>存储从指定OTP地址中读取出的值。</p>
</td>
<td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.4.1.3 "><p id="p1818mcpsimp"><a name="p1818mcpsimp"></a><a name="p1818mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table1820mcpsimp"></a>
<table><thead align="left"><tr id="row1825mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p1827mcpsimp"><a name="p1827mcpsimp"></a><a name="p1827mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p1829mcpsimp"><a name="p1829mcpsimp"></a><a name="p1829mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1831mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p1833mcpsimp"><a name="p1833mcpsimp"></a><a name="p1833mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1835mcpsimp"><a name="p1835mcpsimp"></a><a name="p1835mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row1836mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p1838mcpsimp"><a name="p1838mcpsimp"></a><a name="p1838mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ss\_mpi\_otp.h
-   库文件：libss\_mpi\_otp.a

【注意】

data指针不能为空

### ot\_mpi\_otp\_read\_byte<a name="ZH-CN_TOPIC_0000001425787358"></a>

【描述】

按字节读取指定OTP地址中的值。

【语法】

```
td_s32 ot_mpi_otp_read_byte(td_u32 offset, td_u8 *data);
```

【参数】

<a name="table5872mcpsimp"></a>
<table><thead align="left"><tr id="row5878mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.4.1.1"><p id="p5880mcpsimp"><a name="p5880mcpsimp"></a><a name="p5880mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.4.1.2"><p id="p5882mcpsimp"><a name="p5882mcpsimp"></a><a name="p5882mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="23%" id="mcps1.1.4.1.3"><p id="p5884mcpsimp"><a name="p5884mcpsimp"></a><a name="p5884mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row5886mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.4.1.1 "><p id="p5888mcpsimp"><a name="p5888mcpsimp"></a><a name="p5888mcpsimp"></a>offset</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.4.1.2 "><p id="p5890mcpsimp"><a name="p5890mcpsimp"></a><a name="p5890mcpsimp"></a>要执行读操作的OTP地址。</p>
</td>
<td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.4.1.3 "><p id="p5892mcpsimp"><a name="p5892mcpsimp"></a><a name="p5892mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row5893mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.4.1.1 "><p id="p5895mcpsimp"><a name="p5895mcpsimp"></a><a name="p5895mcpsimp"></a>data</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.4.1.2 "><p id="p5897mcpsimp"><a name="p5897mcpsimp"></a><a name="p5897mcpsimp"></a>存储从指定OTP地址中读取出的值。</p>
</td>
<td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.4.1.3 "><p id="p5899mcpsimp"><a name="p5899mcpsimp"></a><a name="p5899mcpsimp"></a>输出</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table5901mcpsimp"></a>
<table><thead align="left"><tr id="row5906mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p5908mcpsimp"><a name="p5908mcpsimp"></a><a name="p5908mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p5910mcpsimp"><a name="p5910mcpsimp"></a><a name="p5910mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5912mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5914mcpsimp"><a name="p5914mcpsimp"></a><a name="p5914mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p5916mcpsimp"><a name="p5916mcpsimp"></a><a name="p5916mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row5917mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p5919mcpsimp"><a name="p5919mcpsimp"></a><a name="p5919mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ss\_mpi\_otp.h
-   库文件：libss\_mpi\_otp.a

【注意】

data指针不能为空

### ot\_mpi\_otp\_write\_byte<a name="ZH-CN_TOPIC_0000001425944966"></a>

【描述】

按字节写OTP。

【语法】

```
td_s32 ot_mpi_otp_write_byte(td_u32 offset, td_u8 data);
```

【参数】

<a name="table3579mcpsimp"></a>
<table><thead align="left"><tr id="row3585mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.4.1.1"><p id="p3587mcpsimp"><a name="p3587mcpsimp"></a><a name="p3587mcpsimp"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.4.1.2"><p id="p3589mcpsimp"><a name="p3589mcpsimp"></a><a name="p3589mcpsimp"></a>描述</p>
</th>
<th class="cellrowborder" valign="top" width="23%" id="mcps1.1.4.1.3"><p id="p3591mcpsimp"><a name="p3591mcpsimp"></a><a name="p3591mcpsimp"></a>输入/输出</p>
</th>
</tr>
</thead>
<tbody><tr id="row3593mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.4.1.1 "><p id="p3595mcpsimp"><a name="p3595mcpsimp"></a><a name="p3595mcpsimp"></a>offset</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.4.1.2 "><p id="p3597mcpsimp"><a name="p3597mcpsimp"></a><a name="p3597mcpsimp"></a>要执行写操作的OTP地址。</p>
</td>
<td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.4.1.3 "><p id="p3599mcpsimp"><a name="p3599mcpsimp"></a><a name="p3599mcpsimp"></a>输入</p>
</td>
</tr>
<tr id="row3600mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.4.1.1 "><p id="p3602mcpsimp"><a name="p3602mcpsimp"></a><a name="p3602mcpsimp"></a>data</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.4.1.2 "><p id="p3604mcpsimp"><a name="p3604mcpsimp"></a><a name="p3604mcpsimp"></a>指定OTP地址中要写入的值。</p>
</td>
<td class="cellrowborder" valign="top" width="23%" headers="mcps1.1.4.1.3 "><p id="p3606mcpsimp"><a name="p3606mcpsimp"></a><a name="p3606mcpsimp"></a>输入</p>
</td>
</tr>
</tbody>
</table>

【返回值】

<a name="table3608mcpsimp"></a>
<table><thead align="left"><tr id="row3613mcpsimp"><th class="cellrowborder" valign="top" width="51%" id="mcps1.1.3.1.1"><p id="p3615mcpsimp"><a name="p3615mcpsimp"></a><a name="p3615mcpsimp"></a>返回值</p>
</th>
<th class="cellrowborder" valign="top" width="49%" id="mcps1.1.3.1.2"><p id="p3617mcpsimp"><a name="p3617mcpsimp"></a><a name="p3617mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3619mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p3621mcpsimp"><a name="p3621mcpsimp"></a><a name="p3621mcpsimp"></a>0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p3623mcpsimp"><a name="p3623mcpsimp"></a><a name="p3623mcpsimp"></a>成功</p>
</td>
</tr>
<tr id="row3624mcpsimp"><td class="cellrowborder" valign="top" width="51%" headers="mcps1.1.3.1.1 "><p id="p3626mcpsimp"><a name="p3626mcpsimp"></a><a name="p3626mcpsimp"></a>非0</p>
</td>
<td class="cellrowborder" valign="top" width="49%" headers="mcps1.1.3.1.2 "><p id="p1490mcpsimp"><a name="p1490mcpsimp"></a><a name="p1490mcpsimp"></a>参见<a href="#ZH-CN_TOPIC_0000001476143713">错误码</a></p>
</td>
</tr>
</tbody>
</table>

【需求】

-   头文件：ss\_mpi\_otp.h
-   库文件：libss\_mpi\_otp.a

【注意】

可执行写操作的OTP地址范围为\(0x00\~0x3ff\)。

# 数据类型<a name="ZH-CN_TOPIC_0000001475943965"></a>

-   **[SPACC Common](#ZH-CN_TOPIC_0000001476143689)**  

-   **[SPACC HASH](#ZH-CN_TOPIC_0000001476063737)**  

-   **[SPACC SYMC](#ZH-CN_TOPIC_0000001476143693)**  

-   **[PKE](#ZH-CN_TOPIC_0000001425787370)**  

-   **[KM](#ZH-CN_TOPIC_0000001425944982)**  

-   **[OTP](#ZH-CN_TOPIC_0000001475943989)**  

## SPACC Common<a name="ZH-CN_TOPIC_0000001476143689"></a>

-   **[crypto\_buffer\_secure](#ZH-CN_TOPIC_0000001426104254)**  

-   **[crypto\_buf\_attr](#ZH-CN_TOPIC_0000001475824257)**  

### crypto\_buffer\_secure<a name="ZH-CN_TOPIC_0000001426104254"></a>

【描述】

内存安全属性

【定义】

```
typedef enum {
    CRYPTO_BUF_SECURE,
    CRYPTO_BUF_NONSECURE,
} crypto_buffer_secure;
```

【成员】

<a name="table5126mcpsimp"></a>
<table><thead align="left"><tr id="row5131mcpsimp"><th class="cellrowborder" valign="top" width="39%" id="mcps1.1.3.1.1"><p id="p5133mcpsimp"><a name="p5133mcpsimp"></a><a name="p5133mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="61%" id="mcps1.1.3.1.2"><p id="p5135mcpsimp"><a name="p5135mcpsimp"></a><a name="p5135mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5137mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p5139mcpsimp"><a name="p5139mcpsimp"></a><a name="p5139mcpsimp"></a>CRYPTO_BUF_SECURE</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p5141mcpsimp"><a name="p5141mcpsimp"></a><a name="p5141mcpsimp"></a>安全内存</p>
</td>
</tr>
<tr id="row5142mcpsimp"><td class="cellrowborder" valign="top" width="39%" headers="mcps1.1.3.1.1 "><p id="p5144mcpsimp"><a name="p5144mcpsimp"></a><a name="p5144mcpsimp"></a>CRYPTO_BUF_NONSECURE</p>
</td>
<td class="cellrowborder" valign="top" width="61%" headers="mcps1.1.3.1.2 "><p id="p5146mcpsimp"><a name="p5146mcpsimp"></a><a name="p5146mcpsimp"></a>非安全内存</p>
</td>
</tr>
</tbody>
</table>

【注意】

无

### crypto\_buf\_attr<a name="ZH-CN_TOPIC_0000001475824257"></a>

【描述】

内存属性

【定义】

```
typedef struct {
    unsigned long long uapi_mem_handle;
    unsigned long long addr_offset;
    td_void *kapi_mem_handle;
    unsigned long long phys_addr;
    void *virt_addr;
    crypto_buffer_secure buf_sec;
} crypto_buf_attr;
```

【成员】

<a name="table1695mcpsimp"></a>
<table><thead align="left"><tr id="row1700mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.3.1.1"><p id="p1702mcpsimp"><a name="p1702mcpsimp"></a><a name="p1702mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="72%" id="mcps1.1.3.1.2"><p id="p1704mcpsimp"><a name="p1704mcpsimp"></a><a name="p1704mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1706mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1708mcpsimp"><a name="p1708mcpsimp"></a><a name="p1708mcpsimp"></a>uapi_mem_handle</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p1710mcpsimp"><a name="p1710mcpsimp"></a><a name="p1710mcpsimp"></a>用户侧内存句柄</p>
</td>
</tr>
<tr id="row1711mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1660112268193"><a name="p1660112268193"></a><a name="p1660112268193"></a>addr_offset</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p02081411191"><a name="p02081411191"></a><a name="p02081411191"></a>内存偏移</p>
</td>
</tr>
<tr id="row1716mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1718mcpsimp"><a name="p1718mcpsimp"></a><a name="p1718mcpsimp"></a>kapi_mem_handle</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p1720mcpsimp"><a name="p1720mcpsimp"></a><a name="p1720mcpsimp"></a>内核侧内存句柄</p>
</td>
</tr>
<tr id="row1721mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1723mcpsimp"><a name="p1723mcpsimp"></a><a name="p1723mcpsimp"></a>phys_addr</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p1725mcpsimp"><a name="p1725mcpsimp"></a><a name="p1725mcpsimp"></a>Buffer的物理地址</p>
</td>
</tr>
<tr id="row1726mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1728mcpsimp"><a name="p1728mcpsimp"></a><a name="p1728mcpsimp"></a>virt_addr</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p1730mcpsimp"><a name="p1730mcpsimp"></a><a name="p1730mcpsimp"></a>Buffer的虚拟地址</p>
</td>
</tr>
<tr id="row1731mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1733mcpsimp"><a name="p1733mcpsimp"></a><a name="p1733mcpsimp"></a>buf_sec</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p1735mcpsimp"><a name="p1735mcpsimp"></a><a name="p1735mcpsimp"></a>内存的安全属性</p>
</td>
</tr>
</tbody>
</table>

【注意】

内存支持如下地址类型：

-   只传入virt\_addr；
-   只传入 phys\_addr；
-   同时传入virt\_addr和phys\_addr；
-   HASH的摘要数据输入支持仅传入virt\_addr或同时传入virt\_addr和phys\_addr；
-   SYMC的加解密数据输入支持仅传入phys\_addr或同时传入virt\_addr和phys\_addr。

## SPACC HASH<a name="ZH-CN_TOPIC_0000001476063737"></a>

-   **[crypto\_hash\_type](#ZH-CN_TOPIC_0000001425627390)**  

-   **[crypto\_hash\_attr](#ZH-CN_TOPIC_0000001425787362)**  

-   **[crypto\_hash\_clone\_ctx](#ZH-CN_TOPIC_0000001425944970)**  

-   **[crypto\_kdf\_pbkdf2\_param](#ZH-CN_TOPIC_0000001475943969)**  

### crypto\_hash\_type<a name="ZH-CN_TOPIC_0000001425627390"></a>

【描述】

HASH 算法类型。

【定义】

```
typedef enum {
    /* Hash. */
    CRYPTO_HASH_TYPE_SHA1 = 0xf690a0,
    CRYPTO_HASH_TYPE_SHA224= 0x10690e0,
    CRYPTO_HASH_TYPE_SHA256 = 0x1169100,
    CRYPTO_HASH_TYPE_SHA384 = 0x127a180,
    CRYPTO_HASH_TYPE_SHA512 = 0x137a200,
    CRYPTO_HASH_TYPE_SM3 = 0x2169100,
    /* HMAC. */
    CRYPTO_HASH_TYPE_HMAC_SHA1 = 0x10f690a0,
    CRYPTO_HASH_TYPE_HMAC_SHA224 = 0x110690e0,
    CRYPTO_HASH_TYPE_HMAC_SHA256 = 0x11169100,
    CRYPTO_HASH_TYPE_HMAC_SHA384 = 0x1127a180,
    CRYPTO_HASH_TYPE_HMAC_SHA512 = 0x1137a200,
    CRYPTO_HASH_TYPE_HMAC_SM3 = 0x12169100,
    CRYPTO_HASH_TYPE_INVALID = 0xffffffff,
} crypto_hash_type;
```

【成员】

<a name="table1926mcpsimp"></a>
<table><thead align="left"><tr id="row1931mcpsimp"><th class="cellrowborder" valign="top" width="43.62%" id="mcps1.1.3.1.1"><p id="p1933mcpsimp"><a name="p1933mcpsimp"></a><a name="p1933mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="56.379999999999995%" id="mcps1.1.3.1.2"><p id="p1935mcpsimp"><a name="p1935mcpsimp"></a><a name="p1935mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row069216551260"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p669211551367"><a name="p669211551367"></a><a name="p669211551367"></a>CRYPTO_HASH_TYPE_SHA1</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p106921455163"><a name="p106921455163"></a><a name="p106921455163"></a>SHA1算法，弱安全算法，默认不支持。</p>
</td>
</tr>
<tr id="row1358612516616"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p11586551368"><a name="p11586551368"></a><a name="p11586551368"></a>CRYPTO_HASH_TYPE_SHA224</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p185861151268"><a name="p185861151268"></a><a name="p185861151268"></a>SHA224算法，弱安全算法，默认不支持。</p>
</td>
</tr>
<tr id="row1937mcpsimp"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p1939mcpsimp"><a name="p1939mcpsimp"></a><a name="p1939mcpsimp"></a>CRYPTO_HASH_TYPE_SHA256</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p1941mcpsimp"><a name="p1941mcpsimp"></a><a name="p1941mcpsimp"></a>SHA256 算法。</p>
</td>
</tr>
<tr id="row1942mcpsimp"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p1944mcpsimp"><a name="p1944mcpsimp"></a><a name="p1944mcpsimp"></a>CRYPTO_HASH_TYPE_SHA384</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p1946mcpsimp"><a name="p1946mcpsimp"></a><a name="p1946mcpsimp"></a>SHA384 算法。</p>
</td>
</tr>
<tr id="row1947mcpsimp"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p1949mcpsimp"><a name="p1949mcpsimp"></a><a name="p1949mcpsimp"></a>CRYPTO_HASH_TYPE_SHA512</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p1951mcpsimp"><a name="p1951mcpsimp"></a><a name="p1951mcpsimp"></a>SHA512 算法。</p>
</td>
</tr>
<tr id="row1952mcpsimp"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p1954mcpsimp"><a name="p1954mcpsimp"></a><a name="p1954mcpsimp"></a>CRYPTO_HASH_TYPE_SM3</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p1956mcpsimp"><a name="p1956mcpsimp"></a><a name="p1956mcpsimp"></a>SM3 算法。</p>
</td>
</tr>
<tr id="row178294233117"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p54911583311"><a name="p54911583311"></a><a name="p54911583311"></a>CRYPTO_HASH_TYPE_HMAC_SHA1</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p749113553315"><a name="p749113553315"></a><a name="p749113553315"></a>HMAC_SHA1算法，弱安全算法，默认不支持。</p>
</td>
</tr>
<tr id="row791691711715"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p159168171272"><a name="p159168171272"></a><a name="p159168171272"></a>CRYPTO_HASH_TYPE_HMAC_SHA224</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p119163171677"><a name="p119163171677"></a><a name="p119163171677"></a>HMAC_SHA224算法，弱安全算法，默认不支持。</p>
</td>
</tr>
<tr id="row1957mcpsimp"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p1959mcpsimp"><a name="p1959mcpsimp"></a><a name="p1959mcpsimp"></a>CRYPTO_HASH_TYPE_HMAC_SHA256</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p1961mcpsimp"><a name="p1961mcpsimp"></a><a name="p1961mcpsimp"></a>HMAC_SHA256 算法。</p>
</td>
</tr>
<tr id="row1962mcpsimp"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p1964mcpsimp"><a name="p1964mcpsimp"></a><a name="p1964mcpsimp"></a>CRYPTO_HASH_TYPE_HMAC_SHA384</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p1966mcpsimp"><a name="p1966mcpsimp"></a><a name="p1966mcpsimp"></a>HMAC_SHA384 算法。</p>
</td>
</tr>
<tr id="row1967mcpsimp"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p1969mcpsimp"><a name="p1969mcpsimp"></a><a name="p1969mcpsimp"></a>CRYPTO_HASH_TYPE_HMAC_SHA512</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p1971mcpsimp"><a name="p1971mcpsimp"></a><a name="p1971mcpsimp"></a>HMAC_SHA512 算法。</p>
</td>
</tr>
<tr id="row1972mcpsimp"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p1974mcpsimp"><a name="p1974mcpsimp"></a><a name="p1974mcpsimp"></a>CRYPTO_HASH_TYPE_HMAC_SM3</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p1976mcpsimp"><a name="p1976mcpsimp"></a><a name="p1976mcpsimp"></a>HMAC_SM3 算法。</p>
</td>
</tr>
<tr id="row1459010137260"><td class="cellrowborder" valign="top" width="43.62%" headers="mcps1.1.3.1.1 "><p id="p6590111313261"><a name="p6590111313261"></a><a name="p6590111313261"></a>CRYPTO_HASH_TYPE_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="56.379999999999995%" headers="mcps1.1.3.1.2 "><p id="p195901313192610"><a name="p195901313192610"></a><a name="p195901313192610"></a>代表无效枚举值。</p>
</td>
</tr>
</tbody>
</table>

【注意】

Hi3511CV100与Hi3516CV610仅支持HMAC\_SHA256和HMAC\_SM3哈希算法。

### crypto\_hash\_attr<a name="ZH-CN_TOPIC_0000001425787362"></a>

【描述】

HASH 句柄属性。

【定义】

```
typedef struct {
    td_u8 *key;
    td_u32 key_len;
    td_handle drv_keyslot_handle;
    crypto_hash_type hash_type;
    td_bool is_keyslot;
    td_bool is_long_term;
} crypto_hash_attr;
```

【成员】

<a name="table1064mcpsimp"></a>
<table><thead align="left"><tr id="row1069mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.3.1.1"><p id="p1071mcpsimp"><a name="p1071mcpsimp"></a><a name="p1071mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="72%" id="mcps1.1.3.1.2"><p id="p1073mcpsimp"><a name="p1073mcpsimp"></a><a name="p1073mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row161151912131020"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1854111195108"><a name="p1854111195108"></a><a name="p1854111195108"></a>key</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p135416191108"><a name="p135416191108"></a><a name="p135416191108"></a>HMAC算法且is_keyslot为TD_FALSE时有效，表示 HMAC 使用的 key</p>
</td>
</tr>
<tr id="row1998898191011"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1170642911015"><a name="p1170642911015"></a><a name="p1170642911015"></a>key_len</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p4706142912105"><a name="p4706142912105"></a><a name="p4706142912105"></a>HMAC算法时有效，表示key 的长度</p>
</td>
</tr>
<tr id="row23912517104"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p18746193611102"><a name="p18746193611102"></a><a name="p18746193611102"></a>drv_keyslot_handle</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p11746123611016"><a name="p11746123611016"></a><a name="p11746123611016"></a>HMAC 算法且is_keyslot 为 TD_TRUE 时有效，表示 HMAC 绑定的 KEYSLOT handle</p>
</td>
</tr>
<tr id="row1075mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1077mcpsimp"><a name="p1077mcpsimp"></a><a name="p1077mcpsimp"></a>hash_type</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p1079mcpsimp"><a name="p1079mcpsimp"></a><a name="p1079mcpsimp"></a>HASH 算法类型。</p>
</td>
</tr>
<tr id="row1080mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1082mcpsimp"><a name="p1082mcpsimp"></a><a name="p1082mcpsimp"></a>is_keyslot</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p1084mcpsimp"><a name="p1084mcpsimp"></a><a name="p1084mcpsimp"></a>HMAC 算法时有效，该成员表示使用 KEYSLOT 还是明文 key</p>
</td>
</tr>
<tr id="row1100mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1102mcpsimp"><a name="p1102mcpsimp"></a><a name="p1102mcpsimp"></a>is_long_term</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p1104mcpsimp"><a name="p1104mcpsimp"></a><a name="p1104mcpsimp"></a>该成员表示使用长期占用还是短期占用</p>
<p id="p1105mcpsimp"><a name="p1105mcpsimp"></a><a name="p1105mcpsimp"></a>TD_TRUE - 长期占用</p>
<p id="p1106mcpsimp"><a name="p1106mcpsimp"></a><a name="p1106mcpsimp"></a>TD_FALSE - 短期占用</p>
</td>
</tr>
</tbody>
</table>

【注意】

-   is\_keyslot 为TD\_FALSE时，使用软件算法，为TD\_TRUE时，使用Keyslot和硬件算法；
-   当key\_len为0时，key可为NULL；
-   key\_len 不超过 HASH 算法对应的 Block Size。（SHA256/SM3 为 64 Bytes，SHA384/SHA512 为 128 Bytes）；
-   is\_keyslot 为 TD\_TRUE 时，drv\_keyslot\_handle应配置为Keyslot通道号。
-   hash\_type为非HMAC算法时，is\_long\_term值为0。

### crypto\_hash\_clone\_ctx<a name="ZH-CN_TOPIC_0000001425944970"></a>

【描述】

HASH 计算中间数据结构体。

【定义】

```
typedef struct {
    td_u32 length[2];
    td_u32 state[CRYPTO_HASH_RESULT_SIZE_MAX_IN_WORD];
    td_u32 tail_len;
    crypto_hash_type hash_type;
    td_u8 o_key_pad[CRYPTO_HASH_BLOCK_SIZE_MAX];
    td_u8 i_key_pad[CRYPTO_HASH_BLOCK_SIZE_MAX];
    td_u8 tail[CRYPTO_HASH_BLOCK_SIZE_MAX];
} crypto_hash_clone_ctx;
```

【成员】

<a name="table6545mcpsimp"></a>
<table><thead align="left"><tr id="row6550mcpsimp"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p6552mcpsimp"><a name="p6552mcpsimp"></a><a name="p6552mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p6554mcpsimp"><a name="p6554mcpsimp"></a><a name="p6554mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6561mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p6563mcpsimp"><a name="p6563mcpsimp"></a><a name="p6563mcpsimp"></a>length</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p6565mcpsimp"><a name="p6565mcpsimp"></a><a name="p6565mcpsimp"></a>要计算摘要的消息总长度, length[0] 是低地址。</p>
</td>
</tr>
<tr id="row6566mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p6568mcpsimp"><a name="p6568mcpsimp"></a><a name="p6568mcpsimp"></a>state</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p6570mcpsimp"><a name="p6570mcpsimp"></a><a name="p6570mcpsimp"></a>摘要计算内部状态值。</p>
</td>
</tr>
<tr id="row6576mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p6578mcpsimp"><a name="p6578mcpsimp"></a><a name="p6578mcpsimp"></a>tail_len</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p6580mcpsimp"><a name="p6580mcpsimp"></a><a name="p6580mcpsimp"></a>尾部数据长度</p>
</td>
</tr>
<tr id="row34381251151711"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p262575391713"><a name="p262575391713"></a><a name="p262575391713"></a>hash_type</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p136250534173"><a name="p136250534173"></a><a name="p136250534173"></a>HASH 算法类型。</p>
</td>
</tr>
<tr id="row6581mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p6583mcpsimp"><a name="p6583mcpsimp"></a><a name="p6583mcpsimp"></a>o_key_pad</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p6585mcpsimp"><a name="p6585mcpsimp"></a><a name="p6585mcpsimp"></a>o_key_pad数据，用于 HMAC 计算</p>
</td>
</tr>
<tr id="row6586mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p6588mcpsimp"><a name="p6588mcpsimp"></a><a name="p6588mcpsimp"></a>i_key_pad</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p6590mcpsimp"><a name="p6590mcpsimp"></a><a name="p6590mcpsimp"></a>i_key_pad数据，用于 HMAC 计算</p>
</td>
</tr>
<tr id="row1387118246264"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p10942129132616"><a name="p10942129132616"></a><a name="p10942129132616"></a>tail</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p12942129202610"><a name="p12942129202610"></a><a name="p12942129202610"></a>tail大小为处理过的数据总长度对当前 HASH 算法的 block size 取余的结果</p>
</td>
</tr>
</tbody>
</table>

【注意】

CRYPTO\_HASH\_RESULT\_SIZE\_MAX\_IN\_WORD 为 16，CRYPTO\_HASH\_BLOCK\_SIZE\_MAX 为 128。

### crypto\_kdf\_pbkdf2\_param<a name="ZH-CN_TOPIC_0000001475943969"></a>

【描述】

HASH 计算中间数据结构体。

【定义】

```
typedef struct {
    [crypto_hash_type](#ZH-CN_TOPIC_0000001425627390)crypto_hash_type hash_type;
    td_u8 *password;
    td_u32 plen;
    td_u8 *salt;
    td_u32 slen;
    td_u16 count;
} crypto_kdf_pbkdf2_param;
```

【成员】

<a name="table3129mcpsimp"></a>
<table><thead align="left"><tr id="row3134mcpsimp"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p3136mcpsimp"><a name="p3136mcpsimp"></a><a name="p3136mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p3138mcpsimp"><a name="p3138mcpsimp"></a><a name="p3138mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3140mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p3142mcpsimp"><a name="p3142mcpsimp"></a><a name="p3142mcpsimp"></a>hash_type</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p3144mcpsimp"><a name="p3144mcpsimp"></a><a name="p3144mcpsimp"></a>HASH 算法类型。</p>
</td>
</tr>
<tr id="row3145mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p3147mcpsimp"><a name="p3147mcpsimp"></a><a name="p3147mcpsimp"></a>password</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p3149mcpsimp"><a name="p3149mcpsimp"></a><a name="p3149mcpsimp"></a>PBKDF2 算法传入的 password</p>
<p id="p3150mcpsimp"><a name="p3150mcpsimp"></a><a name="p3150mcpsimp"></a>只有plen为0时才可为NULL</p>
</td>
</tr>
<tr id="row3151mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p3153mcpsimp"><a name="p3153mcpsimp"></a><a name="p3153mcpsimp"></a>plen</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p3155mcpsimp"><a name="p3155mcpsimp"></a><a name="p3155mcpsimp"></a>password 的长度，不能超过对应 HASH 算法的 Block Size</p>
</td>
</tr>
<tr id="row3156mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p3158mcpsimp"><a name="p3158mcpsimp"></a><a name="p3158mcpsimp"></a>salt</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p3160mcpsimp"><a name="p3160mcpsimp"></a><a name="p3160mcpsimp"></a>PBKDF2 算法传入的盐值</p>
<p id="p3161mcpsimp"><a name="p3161mcpsimp"></a><a name="p3161mcpsimp"></a>只有slen为0时才可为NULL</p>
</td>
</tr>
<tr id="row3162mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p3164mcpsimp"><a name="p3164mcpsimp"></a><a name="p3164mcpsimp"></a>slen</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p3166mcpsimp"><a name="p3166mcpsimp"></a><a name="p3166mcpsimp"></a>salt的长度，可以为0，最大为1024</p>
</td>
</tr>
<tr id="row3167mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p3169mcpsimp"><a name="p3169mcpsimp"></a><a name="p3169mcpsimp"></a>count</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p3171mcpsimp"><a name="p3171mcpsimp"></a><a name="p3171mcpsimp"></a>PBKDF2算法迭代次数</p>
</td>
</tr>
</tbody>
</table>

【注意】

此处hash\_type成员支持的HASH算法类型仅为HMAC算法。

## SPACC SYMC<a name="ZH-CN_TOPIC_0000001476143693"></a>

-   **[crypto\_symc\_pack](#ZH-CN_TOPIC_0000001426104258)**  

-   **[crypto\_symc\_type](#ZH-CN_TOPIC_0000001475824261)**  

-   **[crypto\_symc\_attr](#ZH-CN_TOPIC_0000001476063741)**  

-   **[crypto\_symc\_alg](#ZH-CN_TOPIC_0000001425627394)**  

-   **[crypto\_symc\_work\_mode](#ZH-CN_TOPIC_0000001425787366)**  

-   **[crypto\_symc\_key\_length](#ZH-CN_TOPIC_0000001425944974)**  

-   **[crypto\_symc\_key\_parity](#ZH-CN_TOPIC_0000001475943973)**  

-   **[crypto\_symc\_bit\_width](#ZH-CN_TOPIC_0000001476143697)**  

-   **[crypto\_symc\_iv\_change\_type](#ZH-CN_TOPIC_0000001426104262)**  

-   **[crypto\_symc\_config\_aes\_ccm\_gcm](#ZH-CN_TOPIC_0000001475824265)**  

-   **[crypto\_symc\_ctrl\_t](#ZH-CN_TOPIC_0000001476063745)**  

-   **[crypto\_symc\_mac\_attr](#ZH-CN_TOPIC_0000001425627398)**  

### crypto\_symc\_pack<a name="ZH-CN_TOPIC_0000001426104258"></a>

【描述】

SYMC数据pack类型。

【定义】

```
typedef struct {
    crypto_buf_attr buf_attr;
    td_u32 length;
} crypto_symc_pack;
```

【成员】

<a name="table304mcpsimp"></a>
<table><thead align="left"><tr id="row309mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.3.1.1"><p id="p311mcpsimp"><a name="p311mcpsimp"></a><a name="p311mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="72%" id="mcps1.1.3.1.2"><p id="p313mcpsimp"><a name="p313mcpsimp"></a><a name="p313mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row315mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p317mcpsimp"><a name="p317mcpsimp"></a><a name="p317mcpsimp"></a>buf_attr</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p19851132918469"><a name="p19851132918469"></a><a name="p19851132918469"></a>数据地址及其属性</p>
</td>
</tr>
<tr id="row320mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p322mcpsimp"><a name="p322mcpsimp"></a><a name="p322mcpsimp"></a>length</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p391913335449"><a name="p391913335449"></a><a name="p391913335449"></a>数据长度</p>
</td>
</tr>
</tbody>
</table>

【注意】

无

### crypto\_symc\_type<a name="ZH-CN_TOPIC_0000001475824261"></a>

【描述】

SYMC 通道类型。

【定义】

```
typedef enum {
    CRYPTO_SYMC_TYPE_NORMAL = 0x0,
    CRYPTO_SYMC_TYPE_REG,
    CRYPTO_SYMC_TYPE_MAX,
    CRYPTO_SYMC_TYPE_INVALID = 0xffffffff,
} crypto_symc_type;
```

【成员】

<a name="table304mcpsimp"></a>
<table><thead align="left"><tr id="row309mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.3.1.1"><p id="p311mcpsimp"><a name="p311mcpsimp"></a><a name="p311mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="72%" id="mcps1.1.3.1.2"><p id="p313mcpsimp"><a name="p313mcpsimp"></a><a name="p313mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row315mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p2092521514013"><a name="p2092521514013"></a><a name="p2092521514013"></a>CRYPTO_SYMC_TYPE_NORMAL</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p319mcpsimp"><a name="p319mcpsimp"></a><a name="p319mcpsimp"></a>常规DMA通道</p>
</td>
</tr>
<tr id="row320mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p277382013400"><a name="p277382013400"></a><a name="p277382013400"></a>CRYPTO_SYMC_TYPE_REG</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p4455193583218"><a name="p4455193583218"></a><a name="p4455193583218"></a>寄存器通道</p>
</td>
</tr>
<tr id="row1311712569323"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p41173562322"><a name="p41173562322"></a><a name="p41173562322"></a>CRYPTO_SYMC_TYPE_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p51928435405"><a name="p51928435405"></a><a name="p51928435405"></a>代表最大值</p>
</td>
</tr>
<tr id="row1429611495334"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p172974495336"><a name="p172974495336"></a><a name="p172974495336"></a>CRYPTO_SYMC_TYPE_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p19297144919334"><a name="p19297144919334"></a><a name="p19297144919334"></a>代表无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无

### crypto\_symc\_attr<a name="ZH-CN_TOPIC_0000001476063741"></a>

【描述】

SYMC 句柄属性。

【定义】

```
typedef struct {
    crypto_symc_alg symc_alg;
    crypto_symc_work_mode work_mode;
    crypto_symc_type symc_type;
    td_bool is_long_term;
} crypto_symc_attr;
```

【成员】

<a name="table304mcpsimp"></a>
<table><thead align="left"><tr id="row309mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.3.1.1"><p id="p311mcpsimp"><a name="p311mcpsimp"></a><a name="p311mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="72%" id="mcps1.1.3.1.2"><p id="p313mcpsimp"><a name="p313mcpsimp"></a><a name="p313mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1525163412262"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p725134172617"><a name="p725134172617"></a><a name="p725134172617"></a>symc_alg</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p122611347268"><a name="p122611347268"></a><a name="p122611347268"></a>选择软件算法的加解密算法，当前不支持软件算法，无需配置</p>
</td>
</tr>
<tr id="row5607103015269"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p1960713010261"><a name="p1960713010261"></a><a name="p1960713010261"></a>work_mode</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p5607183012261"><a name="p5607183012261"></a><a name="p5607183012261"></a>选择软件算法的工作模式，当前不支持软件算法，无需配置</p>
</td>
</tr>
<tr id="row315mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p317mcpsimp"><a name="p317mcpsimp"></a><a name="p317mcpsimp"></a>symc_type</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p319mcpsimp"><a name="p319mcpsimp"></a><a name="p319mcpsimp"></a>SYMC 通道类型</p>
</td>
</tr>
<tr id="row320mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p322mcpsimp"><a name="p322mcpsimp"></a><a name="p322mcpsimp"></a>is_long_term</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p324mcpsimp"><a name="p324mcpsimp"></a><a name="p324mcpsimp"></a>该成员表示使用长期占用还是短期占用</p>
<p id="p325mcpsimp"><a name="p325mcpsimp"></a><a name="p325mcpsimp"></a>TD_TRUE - 长期占用</p>
<p id="p326mcpsimp"><a name="p326mcpsimp"></a><a name="p326mcpsimp"></a>TD_FALSE - 短期占用</p>
</td>
</tr>
</tbody>
</table>

【注意】

-   symc\_alg 参数为软件算法配置，目前不支持，未生效。
-   work\_mode 参数为软件算法配置，目前不支持，未生效。
-   symc\_type 参数目前不生效，默认为DMA通道。

### crypto\_symc\_alg<a name="ZH-CN_TOPIC_0000001425627394"></a>

【描述】

SYMC 算法。

【定义】

```
typedef enum {
    CRYPTO_SYMC_ALG_TDES = 0x0,
    CRYPTO_SYMC_ALG_AES = 0x1,
    CRYPTO_SYMC_ALG_SM4 = 0x2,
    CRYPTO_SYMC_ALG_LEA = 0x3,
    CRYPTO_SYMC_ALG_DMA = 0x4,
    CRYPTO_SYMC_ALG_MAX,
    CRYPTO_SYMC_ALG_INVALID = 0xffffffff,
} crypto_symc_alg;
```

【成员】

<a name="table304mcpsimp"></a>
<table><thead align="left"><tr id="row309mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.3.1.1"><p id="p311mcpsimp"><a name="p311mcpsimp"></a><a name="p311mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="72%" id="mcps1.1.3.1.2"><p id="p313mcpsimp"><a name="p313mcpsimp"></a><a name="p313mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row315mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p0626173133216"><a name="p0626173133216"></a><a name="p0626173133216"></a>CRYPTO_SYMC_ALG_TDES</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p319mcpsimp"><a name="p319mcpsimp"></a><a name="p319mcpsimp"></a>TDES算法(Hi3516CV610、Hi3511CV100不支持)</p>
</td>
</tr>
<tr id="row320mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p322mcpsimp"><a name="p322mcpsimp"></a><a name="p322mcpsimp"></a>CRYPTO_SYMC_ALG_AES</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p4455193583218"><a name="p4455193583218"></a><a name="p4455193583218"></a>AES算法</p>
</td>
</tr>
<tr id="row1311712569323"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p41173562322"><a name="p41173562322"></a><a name="p41173562322"></a>CRYPTO_SYMC_ALG_SM4</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p173501053315"><a name="p173501053315"></a><a name="p173501053315"></a>SM4国密算法</p>
</td>
</tr>
<tr id="row1621240154911"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p462244019492"><a name="p462244019492"></a><a name="p462244019492"></a>CRYPTO_SYMC_ALG_LEA</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p126222409499"><a name="p126222409499"></a><a name="p126222409499"></a>LEA算法（均不支持）</p>
</td>
</tr>
<tr id="row172154519493"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p10394520494"><a name="p10394520494"></a><a name="p10394520494"></a>CRYPTO_SYMC_ALG_DMA</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p9319459495"><a name="p9319459495"></a><a name="p9319459495"></a>DMA功能（均不支持）</p>
</td>
</tr>
<tr id="row1429611495334"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p172974495336"><a name="p172974495336"></a><a name="p172974495336"></a>CRYPTO_SYMC_ALG_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p19297144919334"><a name="p19297144919334"></a><a name="p19297144919334"></a>代表最大值</p>
</td>
</tr>
<tr id="row481711183413"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p12851173420"><a name="p12851173420"></a><a name="p12851173420"></a>CRYPTO_SYMC_ALG_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p185111345"><a name="p185111345"></a><a name="p185111345"></a>代表无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无

### crypto\_symc\_work\_mode<a name="ZH-CN_TOPIC_0000001425787366"></a>

【描述】

SYMC 算法工作模式。

【定义】

```
typedef enum {
    CRYPTO_SYMC_WORK_MODE_ECB = 0x0,
    CRYPTO_SYMC_WORK_MODE_CBC,
    CRYPTO_SYMC_WORK_MODE_CTR,
    CRYPTO_SYMC_WORK_MODE_OFB,
    CRYPTO_SYMC_WORK_MODE_CFB,
    CRYPTO_SYMC_WORK_MODE_CCM,
    CRYPTO_SYMC_WORK_MODE_GCM,
    CRYPTO_SYMC_WORK_MODE_CBC_MAC,
    CRYPTO_SYMC_WORK_MODE_CMAC,
    CRYPTO_SYMC_WORK_MODE_MAX,
    CRYPTO_SYMC_WORK_MODE_INVALID = 0xffffffff,
} crypto_symc_work_mode;
```

【成员】

<a name="table304mcpsimp"></a>
<table><thead align="left"><tr id="row309mcpsimp"><th class="cellrowborder" valign="top" width="38.54%" id="mcps1.1.3.1.1"><p id="p311mcpsimp"><a name="p311mcpsimp"></a><a name="p311mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="61.46%" id="mcps1.1.3.1.2"><p id="p313mcpsimp"><a name="p313mcpsimp"></a><a name="p313mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row315mcpsimp"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p572214573512"><a name="p572214573512"></a><a name="p572214573512"></a>CRYPTO_SYMC_WORK_MODE_ECB</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p319mcpsimp"><a name="p319mcpsimp"></a><a name="p319mcpsimp"></a>对称算法ECB模式</p>
</td>
</tr>
<tr id="row320mcpsimp"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p124001852123516"><a name="p124001852123516"></a><a name="p124001852123516"></a>CRYPTO_SYMC_WORK_MODE_CBC</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p4455193583218"><a name="p4455193583218"></a><a name="p4455193583218"></a>对称算法CBC模式</p>
</td>
</tr>
<tr id="row1311712569323"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p8299125913516"><a name="p8299125913516"></a><a name="p8299125913516"></a>CRYPTO_SYMC_WORK_MODE_CTR</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p173501053315"><a name="p173501053315"></a><a name="p173501053315"></a>对称算法CTR模式</p>
</td>
</tr>
<tr id="row1770618118364"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p27071411153615"><a name="p27071411153615"></a><a name="p27071411153615"></a>CRYPTO_SYMC_WORK_MODE_OFB</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p9168129153815"><a name="p9168129153815"></a><a name="p9168129153815"></a>对称算法OFB模式</p>
</td>
</tr>
<tr id="row1839781583615"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p17397615103618"><a name="p17397615103618"></a><a name="p17397615103618"></a>CRYPTO_SYMC_WORK_MODE_CFB</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p176502923813"><a name="p176502923813"></a><a name="p176502923813"></a>对称算法CFB模式</p>
</td>
</tr>
<tr id="row823102819369"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p923228193614"><a name="p923228193614"></a><a name="p923228193614"></a>CRYPTO_SYMC_WORK_MODE_CCM</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p1717951011389"><a name="p1717951011389"></a><a name="p1717951011389"></a>对称算法CCM模式</p>
</td>
</tr>
<tr id="row20187113110364"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p1118710310361"><a name="p1118710310361"></a><a name="p1118710310361"></a>CRYPTO_SYMC_WORK_MODE_GCM</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p20668201013380"><a name="p20668201013380"></a><a name="p20668201013380"></a>对称算法GCM模式</p>
</td>
</tr>
<tr id="row18950143312362"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p13950833193617"><a name="p13950833193617"></a><a name="p13950833193617"></a>CRYPTO_SYMC_WORK_MODE_CBC_MAC</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p18170181173810"><a name="p18170181173810"></a><a name="p18170181173810"></a>对称算法CBC_MAC模式</p>
</td>
</tr>
<tr id="row281953793610"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p5819133711361"><a name="p5819133711361"></a><a name="p5819133711361"></a>CRYPTO_SYMC_WORK_MODE_CMAC</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p17837131113818"><a name="p17837131113818"></a><a name="p17837131113818"></a>对称算法CMAC模式</p>
</td>
</tr>
<tr id="row1429611495334"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p172974495336"><a name="p172974495336"></a><a name="p172974495336"></a>CRYPTO_SYMC_WORK_MODE_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p19297144919334"><a name="p19297144919334"></a><a name="p19297144919334"></a>代表最大值</p>
</td>
</tr>
<tr id="row481711183413"><td class="cellrowborder" valign="top" width="38.54%" headers="mcps1.1.3.1.1 "><p id="p12851173420"><a name="p12851173420"></a><a name="p12851173420"></a>CRYPTO_SYMC_WORK_MODE_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="61.46%" headers="mcps1.1.3.1.2 "><p id="p185111345"><a name="p185111345"></a><a name="p185111345"></a>代表无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

-   CFB工作模式在加密位宽为1bit且datasize大于2M时，计算会超时；
-   宏定义CONFIG\_SYMC\_WAIT\_TIMEOUT\_IN\_US可调整超时时间。

### crypto\_symc\_key\_length<a name="ZH-CN_TOPIC_0000001425944974"></a>

【描述】

SYMC 算法key长度。

【定义】

```
typedef enum {
    CRYPTO_SYMC_KEY_64BIT =  0x0,
    CRYPTO_SYMC_KEY_128BIT = 0x1,
    CRYPTO_SYMC_KEY_192BIT = 0x2,
    CRYPTO_SYMC_KEY_256BIT = 0x3,
    CRYPTO_SYMC_KEY_LENGTH_MAX,
    CRYPTO_SYMC_KEY_LENGTH_INVALID = 0xffffffff,
} crypto_symc_key_length;
```

【成员】

<a name="table304mcpsimp"></a>
<table><thead align="left"><tr id="row309mcpsimp"><th class="cellrowborder" valign="top" width="38.34%" id="mcps1.1.3.1.1"><p id="p311mcpsimp"><a name="p311mcpsimp"></a><a name="p311mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="61.660000000000004%" id="mcps1.1.3.1.2"><p id="p313mcpsimp"><a name="p313mcpsimp"></a><a name="p313mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row315mcpsimp"><td class="cellrowborder" valign="top" width="38.34%" headers="mcps1.1.3.1.1 "><p id="p572214573512"><a name="p572214573512"></a><a name="p572214573512"></a>CRYPTO_SYMC_KEY_64BIT</p>
</td>
<td class="cellrowborder" valign="top" width="61.660000000000004%" headers="mcps1.1.3.1.2 "><p id="p319mcpsimp"><a name="p319mcpsimp"></a><a name="p319mcpsimp"></a>密钥长度64bit</p>
</td>
</tr>
<tr id="row320mcpsimp"><td class="cellrowborder" valign="top" width="38.34%" headers="mcps1.1.3.1.1 "><p id="p124001852123516"><a name="p124001852123516"></a><a name="p124001852123516"></a>CRYPTO_SYMC_KEY_128BIT</p>
</td>
<td class="cellrowborder" valign="top" width="61.660000000000004%" headers="mcps1.1.3.1.2 "><p id="p4455193583218"><a name="p4455193583218"></a><a name="p4455193583218"></a>密钥长度128bit</p>
</td>
</tr>
<tr id="row1311712569323"><td class="cellrowborder" valign="top" width="38.34%" headers="mcps1.1.3.1.1 "><p id="p8299125913516"><a name="p8299125913516"></a><a name="p8299125913516"></a>CRYPTO_SYMC_KEY_192BIT</p>
</td>
<td class="cellrowborder" valign="top" width="61.660000000000004%" headers="mcps1.1.3.1.2 "><p id="p173501053315"><a name="p173501053315"></a><a name="p173501053315"></a>密钥长度192bit</p>
</td>
</tr>
<tr id="row1770618118364"><td class="cellrowborder" valign="top" width="38.34%" headers="mcps1.1.3.1.1 "><p id="p27071411153615"><a name="p27071411153615"></a><a name="p27071411153615"></a>CRYPTO_SYMC_KEY_256BIT</p>
</td>
<td class="cellrowborder" valign="top" width="61.660000000000004%" headers="mcps1.1.3.1.2 "><p id="p9168129153815"><a name="p9168129153815"></a><a name="p9168129153815"></a>密钥长度256bit</p>
</td>
</tr>
<tr id="row1839781583615"><td class="cellrowborder" valign="top" width="38.34%" headers="mcps1.1.3.1.1 "><p id="p17397615103618"><a name="p17397615103618"></a><a name="p17397615103618"></a>CRYPTO_SYMC_KEY_LENGTH_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="61.660000000000004%" headers="mcps1.1.3.1.2 "><p id="p19297144919334"><a name="p19297144919334"></a><a name="p19297144919334"></a>代表最大值</p>
</td>
</tr>
<tr id="row823102819369"><td class="cellrowborder" valign="top" width="38.34%" headers="mcps1.1.3.1.1 "><p id="p923228193614"><a name="p923228193614"></a><a name="p923228193614"></a>CRYPTO_SYMC_KEY_LENGTH_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="61.660000000000004%" headers="mcps1.1.3.1.2 "><p id="p185111345"><a name="p185111345"></a><a name="p185111345"></a>代表无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无

### crypto\_symc\_key\_parity<a name="ZH-CN_TOPIC_0000001475943973"></a>

【描述】

SYMC 算法key奇偶性。

【定义】

```
typedef enum {
    CRYPTO_SYMC_KEY_EVEN =  0x0,
    CRYPTO_SYMC_KEY_ODD  =  0x1,
    CRYPTO_SYMC_KEY_PARITY_MAX,
    CRYPTO_SYMC_KEY_PARITY_INVALID = 0xffffffff,
} crypto_symc_key_parity;
```

【成员】

<a name="table304mcpsimp"></a>
<table><thead align="left"><tr id="row309mcpsimp"><th class="cellrowborder" valign="top" width="44.7%" id="mcps1.1.3.1.1"><p id="p311mcpsimp"><a name="p311mcpsimp"></a><a name="p311mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.300000000000004%" id="mcps1.1.3.1.2"><p id="p313mcpsimp"><a name="p313mcpsimp"></a><a name="p313mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row315mcpsimp"><td class="cellrowborder" valign="top" width="44.7%" headers="mcps1.1.3.1.1 "><p id="p572214573512"><a name="p572214573512"></a><a name="p572214573512"></a>CRYPTO_SYMC_KEY_EVEN</p>
</td>
<td class="cellrowborder" valign="top" width="55.300000000000004%" headers="mcps1.1.3.1.2 "><p id="p319mcpsimp"><a name="p319mcpsimp"></a><a name="p319mcpsimp"></a>偶密钥</p>
</td>
</tr>
<tr id="row320mcpsimp"><td class="cellrowborder" valign="top" width="44.7%" headers="mcps1.1.3.1.1 "><p id="p124001852123516"><a name="p124001852123516"></a><a name="p124001852123516"></a>CRYPTO_SYMC_KEY_ODD</p>
</td>
<td class="cellrowborder" valign="top" width="55.300000000000004%" headers="mcps1.1.3.1.2 "><p id="p4455193583218"><a name="p4455193583218"></a><a name="p4455193583218"></a>奇密钥</p>
</td>
</tr>
<tr id="row1311712569323"><td class="cellrowborder" valign="top" width="44.7%" headers="mcps1.1.3.1.1 "><p id="p8299125913516"><a name="p8299125913516"></a><a name="p8299125913516"></a>CRYPTO_SYMC_KEY_PARITY_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="55.300000000000004%" headers="mcps1.1.3.1.2 "><p id="p994017855716"><a name="p994017855716"></a><a name="p994017855716"></a>代表最大值</p>
</td>
</tr>
<tr id="row1770618118364"><td class="cellrowborder" valign="top" width="44.7%" headers="mcps1.1.3.1.1 "><p id="p27071411153615"><a name="p27071411153615"></a><a name="p27071411153615"></a>CRYPTO_SYMC_KEY_PARITY_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="55.300000000000004%" headers="mcps1.1.3.1.2 "><p id="p13121949578"><a name="p13121949578"></a><a name="p13121949578"></a>代表无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

当前默认为偶密钥，该配置项暂未使用。

### crypto\_symc\_bit\_width<a name="ZH-CN_TOPIC_0000001476143697"></a>

【描述】

SYMC 算法位宽。

【定义】

```
typedef enum {
    CRYPTO_SYMC_BIT_WIDTH_1BIT = 0x0,
    CRYPTO_SYMC_BIT_WIDTH_8BIT = 0x1,
    CRYPTO_SYMC_BIT_WIDTH_64BIT = 0x2,
    CRYPTO_SYMC_BIT_WIDTH_128BIT = 0x3,
    CRYPTO_SYMC_BIT_WIDTH_MAX,
    CRYPTO_SYMC_BIT_WIDTH_INVALID = 0xffffffff,
} crypto_symc_bit_width;
```

【成员】

<a name="table304mcpsimp"></a>
<table><thead align="left"><tr id="row309mcpsimp"><th class="cellrowborder" valign="top" width="42.74%" id="mcps1.1.3.1.1"><p id="p311mcpsimp"><a name="p311mcpsimp"></a><a name="p311mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="57.26%" id="mcps1.1.3.1.2"><p id="p313mcpsimp"><a name="p313mcpsimp"></a><a name="p313mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row315mcpsimp"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p572214573512"><a name="p572214573512"></a><a name="p572214573512"></a>CRYPTO_SYMC_BIT_WIDTH_1BIT</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p319mcpsimp"><a name="p319mcpsimp"></a><a name="p319mcpsimp"></a>位宽1bit</p>
</td>
</tr>
<tr id="row320mcpsimp"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p124001852123516"><a name="p124001852123516"></a><a name="p124001852123516"></a>CRYPTO_SYMC_BIT_WIDTH_8BIT</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p4455193583218"><a name="p4455193583218"></a><a name="p4455193583218"></a>位宽8bit</p>
</td>
</tr>
<tr id="row1311712569323"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p8299125913516"><a name="p8299125913516"></a><a name="p8299125913516"></a>CRYPTO_SYMC_BIT_WIDTH_64BIT</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p994017855716"><a name="p994017855716"></a><a name="p994017855716"></a>位宽64bit</p>
</td>
</tr>
<tr id="row1770618118364"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p27071411153615"><a name="p27071411153615"></a><a name="p27071411153615"></a>CRYPTO_SYMC_BIT_WIDTH_128BIT</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p13121949578"><a name="p13121949578"></a><a name="p13121949578"></a>位宽128bit</p>
</td>
</tr>
<tr id="row180562818511"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p880662819513"><a name="p880662819513"></a><a name="p880662819513"></a>CRYPTO_SYMC_BIT_WIDTH_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p10806828951"><a name="p10806828951"></a><a name="p10806828951"></a>代表最大值</p>
</td>
</tr>
<tr id="row1499616319512"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p99961313512"><a name="p99961313512"></a><a name="p99961313512"></a>CRYPTO_SYMC_BIT_WIDTH_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p18104457616"><a name="p18104457616"></a><a name="p18104457616"></a>代表无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无

### crypto\_symc\_iv\_change\_type<a name="ZH-CN_TOPIC_0000001426104262"></a>

【描述】

SYMC 算法iv 标志。

【定义】

```
typedef enum {
    CRYPTO_SYMC_IV_DO_NOT_CHANGE = 0,
    CRYPTO_SYMC_IV_CHANGE_ONE_PKG,
    CRYPTO_SYMC_IV_CHANGE_ALL_PKG,
    /* GCM. */
    CRYPTO_SYMC_GCM_IV_DO_NOT_CHANGE,
    CRYPTO_SYMC_GCM_IV_CHANGE_START,
    CRYPTO_SYMC_GCM_IV_CHANGE_UPDATE,
    CRYPTO_SYMC_GCM_IV_CHANGE_FINISH,
    /* CCM. */
    CRYPTO_SYMC_CCM_IV_DO_NOT_CHANGE,
    CRYPTO_SYMC_CCM_IV_CHANGE_START,
    CRYPTO_SYMC_CCM_IV_CHANGE_UPDATE,
    CRYPTO_SYMC_CCM_IV_CHANGE_FINISH,
    CRYPTO_SYMC_IV_CHANGE_MAX,
    CRYPTO_SYMC_IV_CHANGE_INVALID = 0xffffffff,
} crypto_symc_iv_change_type;
```

【成员】

<a name="table304mcpsimp"></a>
<table><thead align="left"><tr id="row309mcpsimp"><th class="cellrowborder" valign="top" width="42.74%" id="mcps1.1.3.1.1"><p id="p311mcpsimp"><a name="p311mcpsimp"></a><a name="p311mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="57.26%" id="mcps1.1.3.1.2"><p id="p313mcpsimp"><a name="p313mcpsimp"></a><a name="p313mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row983181517612"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p0847151661"><a name="p0847151661"></a><a name="p0847151661"></a>CRYPTO_SYMC_IV_DO_NOT_CHANGE</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p1684171517610"><a name="p1684171517610"></a><a name="p1684171517610"></a>表示不更新IV，暂不支持配置</p>
</td>
</tr>
<tr id="row169421238164616"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p129421238124611"><a name="p129421238124611"></a><a name="p129421238124611"></a>CRYPTO_SYMC_IV_CHANGE_ONE_PKG</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p2942438144617"><a name="p2942438144617"></a><a name="p2942438144617"></a>多包计算，使用上个包迭代出来的IV值，暂不支持配置</p>
</td>
</tr>
<tr id="row424764319462"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p9247943144613"><a name="p9247943144613"></a><a name="p9247943144613"></a>CRYPTO_SYMC_IV_CHANGE_ALL_PKG</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p624734312462"><a name="p624734312462"></a><a name="p624734312462"></a>多包计算，每个包单独更新其IV值，暂不支持配置</p>
</td>
</tr>
<tr id="row7875548114618"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p38758488469"><a name="p38758488469"></a><a name="p38758488469"></a>CRYPTO_SYMC_GCM_IV_DO_NOT_CHANGE</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p118751648204619"><a name="p118751648204619"></a><a name="p118751648204619"></a>GCM算法不更新IV，暂不支持配置</p>
</td>
</tr>
<tr id="row77076516464"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p8707651134616"><a name="p8707651134616"></a><a name="p8707651134616"></a>CRYPTO_SYMC_GCM_IV_CHANGE_START</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p870725113463"><a name="p870725113463"></a><a name="p870725113463"></a>GCM算法IV状态为计算开始，暂不支持配置（GCM模式需要配置）</p>
</td>
</tr>
<tr id="row2671102134716"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p067111284714"><a name="p067111284714"></a><a name="p067111284714"></a>CRYPTO_SYMC_GCM_IV_CHANGE_UPDATE</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p46711524476"><a name="p46711524476"></a><a name="p46711524476"></a>GCM算法IV状态为计算进行中，暂不支持配置</p>
</td>
</tr>
<tr id="row15975953473"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p697514564713"><a name="p697514564713"></a><a name="p697514564713"></a>CRYPTO_SYMC_GCM_IV_CHANGE_FINISH</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p797518534719"><a name="p797518534719"></a><a name="p797518534719"></a>GCM算法IV状态为计算结束，暂不支持配置</p>
</td>
</tr>
<tr id="row626513346471"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p1526593464712"><a name="p1526593464712"></a><a name="p1526593464712"></a>CRYPTO_SYMC_CCM_IV_DO_NOT_CHANGE</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p0265193415472"><a name="p0265193415472"></a><a name="p0265193415472"></a>CCM算法不更新IV，暂不支持配置</p>
</td>
</tr>
<tr id="row9667153794715"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p266763744714"><a name="p266763744714"></a><a name="p266763744714"></a>CRYPTO_SYMC_CCM_IV_CHANGE_START</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p166753724711"><a name="p166753724711"></a><a name="p166753724711"></a>CCM算法IV状态为计算开始，暂不支持配置（CCM模式需要配置）</p>
</td>
</tr>
<tr id="row18543114915471"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p15437498479"><a name="p15437498479"></a><a name="p15437498479"></a>CRYPTO_SYMC_CCM_IV_CHANGE_UPDATE</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p4543124918478"><a name="p4543124918478"></a><a name="p4543124918478"></a>CCM算法IV状态为计算进行中，暂不支持配置</p>
</td>
</tr>
<tr id="row1345131184815"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p1945318485"><a name="p1945318485"></a><a name="p1945318485"></a>CRYPTO_SYMC_CCM_IV_CHANGE_FINISH</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p34541164812"><a name="p34541164812"></a><a name="p34541164812"></a>CCM算法IV状态为计算结束，暂不支持配置</p>
</td>
</tr>
<tr id="row1215711018488"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p915771054810"><a name="p915771054810"></a><a name="p915771054810"></a>CRYPTO_SYMC_IV_CHANGE_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p01578104486"><a name="p01578104486"></a><a name="p01578104486"></a>枚举最大值</p>
</td>
</tr>
<tr id="row1634510181489"><td class="cellrowborder" valign="top" width="42.74%" headers="mcps1.1.3.1.1 "><p id="p113451118114810"><a name="p113451118114810"></a><a name="p113451118114810"></a>CRYPTO_SYMC_IV_CHANGE_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="57.26%" headers="mcps1.1.3.1.2 "><p id="p113451718154817"><a name="p113451718154817"></a><a name="p113451718154817"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

-   CCM 需要配置CRYPTO\_SYMC\_CCM\_IV\_CHANGE\_START；
-   GCM 需要配置CRYPTO\_SYMC\_GCM\_IV\_CHANGE\_START；
-   其余算法无需配置该参数，初始化为0。

### crypto\_symc\_config\_aes\_ccm\_gcm<a name="ZH-CN_TOPIC_0000001475824265"></a>

【描述】

SYMC 算法CCM&GCM参数。

【定义】

```
typedef struct {
    crypto_buf_attr aad_buf;
    td_u32 aad_len;
    td_u32 data_len;
    td_u32 tag_len;
    td_u32 total_aad_len;
} crypto_symc_config_aes_ccm_gcm;
```

【成员】

<a name="table5033mcpsimp"></a>
<table><thead align="left"><tr id="row5038mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.3.1.1"><p id="p5040mcpsimp"><a name="p5040mcpsimp"></a><a name="p5040mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="72%" id="mcps1.1.3.1.2"><p id="p5042mcpsimp"><a name="p5042mcpsimp"></a><a name="p5042mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5044mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p5046mcpsimp"><a name="p5046mcpsimp"></a><a name="p5046mcpsimp"></a>aad_buf</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p5048mcpsimp"><a name="p5048mcpsimp"></a><a name="p5048mcpsimp"></a>aad数据buf</p>
</td>
</tr>
<tr id="row5049mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p5051mcpsimp"><a name="p5051mcpsimp"></a><a name="p5051mcpsimp"></a>aad_len</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p5053mcpsimp"><a name="p5053mcpsimp"></a><a name="p5053mcpsimp"></a>aad数据buf长度</p>
</td>
</tr>
<tr id="row5054mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p5056mcpsimp"><a name="p5056mcpsimp"></a><a name="p5056mcpsimp"></a>data_len</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p5058mcpsimp"><a name="p5058mcpsimp"></a><a name="p5058mcpsimp"></a>加解密数据长度</p>
</td>
</tr>
<tr id="row5059mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p5061mcpsimp"><a name="p5061mcpsimp"></a><a name="p5061mcpsimp"></a>tag_len</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p5063mcpsimp"><a name="p5063mcpsimp"></a><a name="p5063mcpsimp"></a>tag值长度</p>
</td>
</tr>
<tr id="row125241931183414"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p94716122514"><a name="p94716122514"></a><a name="p94716122514"></a>total_aad_len</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p11471181215516"><a name="p11471181215516"></a><a name="p11471181215516"></a>aad数据总长度</p>
</td>
</tr>
</tbody>
</table>

【注意】

aad\_buf的虚拟地址及物理地址字段均需填充，U-BOOT下物理地址及虚拟地址应为同一值。

### crypto\_symc\_ctrl\_t<a name="ZH-CN_TOPIC_0000001476063745"></a>

【描述】

SYMC 算法参数。

【定义】

```
typedef struct {
    crypto_symc_alg symc_alg;
    crypto_symc_work_mode work_mode;
    crypto_symc_key_length symc_key_length;
    crypto_symc_key_parity key_parity;
    crypto_symc_bit_width symc_bit_width;
    crypto_symc_iv_change_type iv_change_flag;
    td_u8 iv[CRYPTO_IV_LEN_IN_BYTES];
    td_u32 iv_length;
    td_void *param;
} crypto_symc_ctrl_t;
```

【成员】

<a name="table6229mcpsimp"></a>
<table><thead align="left"><tr id="row6239mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.3.1.1"><p id="p6241mcpsimp"><a name="p6241mcpsimp"></a><a name="p6241mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="72%" id="mcps1.1.3.1.2"><p id="p6243mcpsimp"><a name="p6243mcpsimp"></a><a name="p6243mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6244mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p6246mcpsimp"><a name="p6246mcpsimp"></a><a name="p6246mcpsimp"></a>symc_alg</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p6248mcpsimp"><a name="p6248mcpsimp"></a><a name="p6248mcpsimp"></a>SYMC算法</p>
</td>
</tr>
<tr id="row6249mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p6251mcpsimp"><a name="p6251mcpsimp"></a><a name="p6251mcpsimp"></a>work_mode</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p6253mcpsimp"><a name="p6253mcpsimp"></a><a name="p6253mcpsimp"></a>SYMC算法工作模式</p>
</td>
</tr>
<tr id="row6254mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p6256mcpsimp"><a name="p6256mcpsimp"></a><a name="p6256mcpsimp"></a>symc_key_length</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p6258mcpsimp"><a name="p6258mcpsimp"></a><a name="p6258mcpsimp"></a>SYMC算法key的长度</p>
</td>
</tr>
<tr id="row6259mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p6261mcpsimp"><a name="p6261mcpsimp"></a><a name="p6261mcpsimp"></a>key_parity</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p6263mcpsimp"><a name="p6263mcpsimp"></a><a name="p6263mcpsimp"></a>SYMC算法key的奇偶性</p>
</td>
</tr>
<tr id="row6264mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p6266mcpsimp"><a name="p6266mcpsimp"></a><a name="p6266mcpsimp"></a>symc_bit_width</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p6268mcpsimp"><a name="p6268mcpsimp"></a><a name="p6268mcpsimp"></a>SYMC算法位宽</p>
</td>
</tr>
<tr id="row6269mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p6271mcpsimp"><a name="p6271mcpsimp"></a><a name="p6271mcpsimp"></a>iv_change_flag</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p6273mcpsimp"><a name="p6273mcpsimp"></a><a name="p6273mcpsimp"></a>SYMC算法iv更新标志</p>
</td>
</tr>
<tr id="row6274mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p6276mcpsimp"><a name="p6276mcpsimp"></a><a name="p6276mcpsimp"></a>iv</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p6278mcpsimp"><a name="p6278mcpsimp"></a><a name="p6278mcpsimp"></a>SYMC算法iv值</p>
</td>
</tr>
<tr id="row6279mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p6281mcpsimp"><a name="p6281mcpsimp"></a><a name="p6281mcpsimp"></a>iv_length</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p6283mcpsimp"><a name="p6283mcpsimp"></a><a name="p6283mcpsimp"></a>SYMC算法iv长度</p>
</td>
</tr>
<tr id="row6284mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p6286mcpsimp"><a name="p6286mcpsimp"></a><a name="p6286mcpsimp"></a>param</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p6288mcpsimp"><a name="p6288mcpsimp"></a><a name="p6288mcpsimp"></a>SYMC算法额外参数指针</p>
<p id="p6289mcpsimp"><a name="p6289mcpsimp"></a><a name="p6289mcpsimp"></a>CCM/GCM 算法，该指针指向crypto_symc_config_aes_ccm_gcm 结构体</p>
</td>
</tr>
</tbody>
</table>

【注意】

-   key\_parity参数未起作用，可暂时忽略；
-   CRYPTO\_IV\_LEN\_IN\_BYTES 取值为 16。

### crypto\_symc\_mac\_attr<a name="ZH-CN_TOPIC_0000001425627398"></a>

【描述】

SYMC 算法MAC参数。

【定义】

```
typedef struct {
    td_bool is_long_term;
    crypto_symc_alg symc_alg;
    crypto_symc_work_mode work_mode;
    crypto_symc_key_length symc_key_length;
    td_u32 keyslot_chn;
} crypto_symc_mac_attr;
```

【成员】

<a name="table2388mcpsimp"></a>
<table><thead align="left"><tr id="row2393mcpsimp"><th class="cellrowborder" valign="top" width="28.000000000000004%" id="mcps1.1.3.1.1"><p id="p2395mcpsimp"><a name="p2395mcpsimp"></a><a name="p2395mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="72%" id="mcps1.1.3.1.2"><p id="p2397mcpsimp"><a name="p2397mcpsimp"></a><a name="p2397mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row203354454551"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p15335145195511"><a name="p15335145195511"></a><a name="p15335145195511"></a>is_long_term</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p53351045105515"><a name="p53351045105515"></a><a name="p53351045105515"></a>是否长期占用</p>
</td>
</tr>
<tr id="row2399mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p2401mcpsimp"><a name="p2401mcpsimp"></a><a name="p2401mcpsimp"></a>symc_alg</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p2403mcpsimp"><a name="p2403mcpsimp"></a><a name="p2403mcpsimp"></a>算法</p>
</td>
</tr>
<tr id="row2404mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p2406mcpsimp"><a name="p2406mcpsimp"></a><a name="p2406mcpsimp"></a>work_mode</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p2408mcpsimp"><a name="p2408mcpsimp"></a><a name="p2408mcpsimp"></a>工作模式</p>
</td>
</tr>
<tr id="row2409mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p2411mcpsimp"><a name="p2411mcpsimp"></a><a name="p2411mcpsimp"></a>symc_key_length</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p2413mcpsimp"><a name="p2413mcpsimp"></a><a name="p2413mcpsimp"></a>key长度</p>
</td>
</tr>
<tr id="row2414mcpsimp"><td class="cellrowborder" valign="top" width="28.000000000000004%" headers="mcps1.1.3.1.1 "><p id="p2416mcpsimp"><a name="p2416mcpsimp"></a><a name="p2416mcpsimp"></a>keyslot_chn</p>
</td>
<td class="cellrowborder" valign="top" width="72%" headers="mcps1.1.3.1.2 "><p id="p2418mcpsimp"><a name="p2418mcpsimp"></a><a name="p2418mcpsimp"></a>KEYSLOT通道号（KEYSLOT句柄）</p>
</td>
</tr>
</tbody>
</table>

【注意】

work\_mode 当前支持CRYPTO\_SYMC\_WORK\_MODE\_CBC\_MAC和CRYPTO\_SYMC\_WORK\_MODE\_CMAC。

## PKE<a name="ZH-CN_TOPIC_0000001425787370"></a>

-   **[drv\_pke\_rsa\_priv\_key](#ZH-CN_TOPIC_0000001425944978)**  

-   **[drv\_pke\_rsa\_pub\_key](#ZH-CN_TOPIC_0000001475943977)**  

-   **[drv\_pke\_data](#ZH-CN_TOPIC_0000001475824269)**  

-   **[drv\_pke\_buffer\_secure](#ZH-CN_TOPIC_0000001480119445)**  

-   **[drv\_pke\_msg](#ZH-CN_TOPIC_0000001430000028)**  

-   **[drv\_pke\_len](#ZH-CN_TOPIC_0000001479999677)**  

-   **[drv\_pke\_ecc\_curve\_type](#ZH-CN_TOPIC_0000001479919969)**  

-   **[drv\_pke\_ecc\_curve](#ZH-CN_TOPIC_0000001476063749)**  

-   **[drv\_pke\_ecc\_point](#ZH-CN_TOPIC_0000001425627402)**  

-   **[drv\_pke\_ecc\_sig](#ZH-CN_TOPIC_0000001425787374)**  

-   **[drv\_pke\_rsa\_scheme](#ZH-CN_TOPIC_0000001430580154)**  

-   **[drv\_pke\_hash\_type](#ZH-CN_TOPIC_0000001480459789)**  

### drv\_pke\_rsa\_priv\_key<a name="ZH-CN_TOPIC_0000001425944978"></a>

【描述】

RSA私钥结构体。

【定义】

```
typedef struct {
    td_u8 *n;          /* *< public modulus */
    td_u8 *e;          /* *< public exponent */
    td_u8 *d;          /* *< private exponent */
    td_u8 *p;          /* *< 1st prime factor */
    td_u8 *q;          /* *< 2nd prime factor */
    td_u8 *dp;         /* *< D % (P - 1) */
    td_u8 *dq;         /* *< D % (Q - 1) */
    td_u8 *qp;         /* *< 1 / (Q % P) */
    td_u16 n_len;      /* *< length of public modulus */
    td_u16 e_len;      /* *< length of public exponent */
    td_u16 d_len;      /* *< length of private exponent */
    td_u16 p_len;      /* *< length of 1st prime factor,should be half of u16NLen */
    td_u16 q_len;      /* *< length of 2nd prime factor,should be half of u16NLen */
    td_u16 dp_len;     /* *< length of D % (P - 1),should be half of u16NLen */
    td_u16 dq_len;     /* *< length of D % (Q - 1),should be half of u16NLen */
    td_u16 qp_len;     /* *< length of 1 / (Q % P),should be half of u16NLen */
} drv_pke_rsa_priv_key;
```

【成员】

<a name="table138mcpsimp"></a>
<table><thead align="left"><tr id="row143mcpsimp"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p145mcpsimp"><a name="p145mcpsimp"></a><a name="p145mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p147mcpsimp"><a name="p147mcpsimp"></a><a name="p147mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row149mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p151mcpsimp"><a name="p151mcpsimp"></a><a name="p151mcpsimp"></a>n</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p153mcpsimp"><a name="p153mcpsimp"></a><a name="p153mcpsimp"></a>公钥模数</p>
</td>
</tr>
<tr id="row154mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p156mcpsimp"><a name="p156mcpsimp"></a><a name="p156mcpsimp"></a>e</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p158mcpsimp"><a name="p158mcpsimp"></a><a name="p158mcpsimp"></a>公钥指数</p>
</td>
</tr>
<tr id="row159mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p161mcpsimp"><a name="p161mcpsimp"></a><a name="p161mcpsimp"></a>d</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p163mcpsimp"><a name="p163mcpsimp"></a><a name="p163mcpsimp"></a>私钥指数</p>
</td>
</tr>
<tr id="row164mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p166mcpsimp"><a name="p166mcpsimp"></a><a name="p166mcpsimp"></a>p</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p168mcpsimp"><a name="p168mcpsimp"></a><a name="p168mcpsimp"></a>密钥生成需要的参数</p>
</td>
</tr>
<tr id="row169mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p171mcpsimp"><a name="p171mcpsimp"></a><a name="p171mcpsimp"></a>q</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p173mcpsimp"><a name="p173mcpsimp"></a><a name="p173mcpsimp"></a>密钥生成需要的参数</p>
</td>
</tr>
<tr id="row174mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p176mcpsimp"><a name="p176mcpsimp"></a><a name="p176mcpsimp"></a>dp</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p178mcpsimp"><a name="p178mcpsimp"></a><a name="p178mcpsimp"></a>Crt解密参数（暂未支持）</p>
</td>
</tr>
<tr id="row179mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p181mcpsimp"><a name="p181mcpsimp"></a><a name="p181mcpsimp"></a>dq</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p183mcpsimp"><a name="p183mcpsimp"></a><a name="p183mcpsimp"></a>Crt解密参数（暂未支持）</p>
</td>
</tr>
<tr id="row184mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p186mcpsimp"><a name="p186mcpsimp"></a><a name="p186mcpsimp"></a>qp</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p188mcpsimp"><a name="p188mcpsimp"></a><a name="p188mcpsimp"></a>Crt解密参数（暂未支持）</p>
</td>
</tr>
<tr id="row189mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p191mcpsimp"><a name="p191mcpsimp"></a><a name="p191mcpsimp"></a>n_len</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p193mcpsimp"><a name="p193mcpsimp"></a><a name="p193mcpsimp"></a>公钥模数长度（按字节算）</p>
</td>
</tr>
<tr id="row194mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p196mcpsimp"><a name="p196mcpsimp"></a><a name="p196mcpsimp"></a>e_len</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p198mcpsimp"><a name="p198mcpsimp"></a><a name="p198mcpsimp"></a>公钥指数长度（按字节算）</p>
</td>
</tr>
<tr id="row199mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p201mcpsimp"><a name="p201mcpsimp"></a><a name="p201mcpsimp"></a>d_len</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p203mcpsimp"><a name="p203mcpsimp"></a><a name="p203mcpsimp"></a>私钥指数长度（按字节算）</p>
</td>
</tr>
<tr id="row204mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p206mcpsimp"><a name="p206mcpsimp"></a><a name="p206mcpsimp"></a>p_len</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p208mcpsimp"><a name="p208mcpsimp"></a><a name="p208mcpsimp"></a>参数p长度（按字节算）</p>
</td>
</tr>
<tr id="row209mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p211mcpsimp"><a name="p211mcpsimp"></a><a name="p211mcpsimp"></a>q_len</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p213mcpsimp"><a name="p213mcpsimp"></a><a name="p213mcpsimp"></a>参数q长度（按字节算）</p>
</td>
</tr>
<tr id="row214mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p216mcpsimp"><a name="p216mcpsimp"></a><a name="p216mcpsimp"></a>dp_len</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p218mcpsimp"><a name="p218mcpsimp"></a><a name="p218mcpsimp"></a>参数dp长度（按字节算）</p>
</td>
</tr>
<tr id="row219mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p221mcpsimp"><a name="p221mcpsimp"></a><a name="p221mcpsimp"></a>dq_len</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p223mcpsimp"><a name="p223mcpsimp"></a><a name="p223mcpsimp"></a>参数dq长度（按字节算）</p>
</td>
</tr>
<tr id="row224mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p226mcpsimp"><a name="p226mcpsimp"></a><a name="p226mcpsimp"></a>qp_len</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p228mcpsimp"><a name="p228mcpsimp"></a><a name="p228mcpsimp"></a>参数qp长度（按字节算）</p>
</td>
</tr>
</tbody>
</table>

【注意】

p、q用于RSA密钥生成，dp、dq、qp用于crt解密算法。

### drv\_pke\_rsa\_pub\_key<a name="ZH-CN_TOPIC_0000001475943977"></a>

【描述】

RSA公钥结构体。

【定义】

```
typedef struct {
    td_u8  *n;            /* point to public modulus */
    td_u8  *e;            /* point to public exponent */
    td_u16 len;           /* length of public modulus, max value is 512Byte */
} drv_pke_rsa_pub_key;
```

【成员】

<a name="table5077mcpsimp"></a>
<table><thead align="left"><tr id="row5082mcpsimp"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p5084mcpsimp"><a name="p5084mcpsimp"></a><a name="p5084mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p5086mcpsimp"><a name="p5086mcpsimp"></a><a name="p5086mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5088mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p5090mcpsimp"><a name="p5090mcpsimp"></a><a name="p5090mcpsimp"></a>n</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p5092mcpsimp"><a name="p5092mcpsimp"></a><a name="p5092mcpsimp"></a>公钥模数</p>
</td>
</tr>
<tr id="row5093mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p5095mcpsimp"><a name="p5095mcpsimp"></a><a name="p5095mcpsimp"></a>e</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p5097mcpsimp"><a name="p5097mcpsimp"></a><a name="p5097mcpsimp"></a>公钥指数</p>
</td>
</tr>
<tr id="row5098mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p5100mcpsimp"><a name="p5100mcpsimp"></a><a name="p5100mcpsimp"></a>len</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p5102mcpsimp"><a name="p5102mcpsimp"></a><a name="p5102mcpsimp"></a>n的长度（按字节算）</p>
</td>
</tr>
</tbody>
</table>

【注意】

公钥指数e需在前面填充0，直到长度与公钥模数n相同。

### drv\_pke\_data<a name="ZH-CN_TOPIC_0000001475824269"></a>

【描述】

PKE中高频使用的数据结构体，有数据内容和长度两个属性。

【定义】

```
typedef struct {
    td_u32  length;
    td_u8  *data;
} drv_pke_data;
```

【成员】

<a name="table1345mcpsimp"></a>
<table><thead align="left"><tr id="row1350mcpsimp"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p1352mcpsimp"><a name="p1352mcpsimp"></a><a name="p1352mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p1354mcpsimp"><a name="p1354mcpsimp"></a><a name="p1354mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1356mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1358mcpsimp"><a name="p1358mcpsimp"></a><a name="p1358mcpsimp"></a>length</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1360mcpsimp"><a name="p1360mcpsimp"></a><a name="p1360mcpsimp"></a>数据长度（按字节算）</p>
</td>
</tr>
<tr id="row1361mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1363mcpsimp"><a name="p1363mcpsimp"></a><a name="p1363mcpsimp"></a>data</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1365mcpsimp"><a name="p1365mcpsimp"></a><a name="p1365mcpsimp"></a>数据内容</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### drv\_pke\_buffer\_secure<a name="ZH-CN_TOPIC_0000001480119445"></a>

【描述】

数据所在buffer的安全属性枚举类型。

【定义】

```
typedef enum {
    DRV_PKE_BUF_NONSECURE = 0x00,
    DRV_PKE_BUF_SECURE,
    DRV_PKE_BUF_INVALID = 0xffffffff,
} drv_pke_buffer_secure;
```

【成员】

<a name="table166742368466"></a>
<table><thead align="left"><tr id="row5674153616462"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p106740366469"><a name="p106740366469"></a><a name="p106740366469"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p367403614462"><a name="p367403614462"></a><a name="p367403614462"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row86741436144610"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p9157321184817"><a name="p9157321184817"></a><a name="p9157321184817"></a>DRV_PKE_BUF_NONSECURE</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1067411367469"><a name="p1067411367469"></a><a name="p1067411367469"></a>非安全buffer</p>
</td>
</tr>
<tr id="row1867483654620"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p17674193615469"><a name="p17674193615469"></a><a name="p17674193615469"></a>DRV_PKE_BUF_SECURE</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p767414369469"><a name="p767414369469"></a><a name="p767414369469"></a>安全buffer</p>
</td>
</tr>
<tr id="row8674536164614"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p867416364467"><a name="p867416364467"></a><a name="p867416364467"></a>DRV_PKE_BUF_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p8674203614617"><a name="p8674203614617"></a><a name="p8674203614617"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### drv\_pke\_msg<a name="ZH-CN_TOPIC_0000001430000028"></a>

【描述】

PKE中高频使用的数据结构体，比drv\_pke\_data多一个buffer属性。

【定义】

```
typedef struct {
    td_u32  length;
    td_u8  *data;
    drv_pke_buffer_secure buf_sec;
} drv_pke_msg;
```

【成员】

<a name="table123046432614"></a>
<table><thead align="left"><tr id="row8327144192615"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p63275417262"><a name="p63275417262"></a><a name="p63275417262"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p132712415266"><a name="p132712415266"></a><a name="p132712415266"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row7327241267"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p33271543264"><a name="p33271543264"></a><a name="p33271543264"></a>length</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1332712416260"><a name="p1332712416260"></a><a name="p1332712416260"></a>数据长度（按字节算）</p>
</td>
</tr>
<tr id="row1032714192616"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1332718422612"><a name="p1332718422612"></a><a name="p1332718422612"></a>data</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p153274432611"><a name="p153274432611"></a><a name="p153274432611"></a>数据内容</p>
</td>
</tr>
<tr id="row032712416265"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p153272414268"><a name="p153272414268"></a><a name="p153272414268"></a>buf_sec</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p193276412266"><a name="p193276412266"></a><a name="p193276412266"></a>是否为安全buffer</p>
</td>
</tr>
</tbody>
</table>

【注意】

buf\_sec参数当前暂未使用。

### drv\_pke\_len<a name="ZH-CN_TOPIC_0000001479999677"></a>

【描述】

ECC密钥字节长度枚举类型。

【定义】

```
typedef enum {
    DRV_PKE_LEN_192 = 24,
    DRV_PKE_LEN_224 = 28,
    DRV_PKE_LEN_256 = 32,
    DRV_PKE_LEN_384 = 48,
    DRV_PKE_LEN_448 = 56,
    DRV_PKE_LEN_512 = 64,
    DRV_PKE_LEN_521 = 68,
    DRV_PKE_LEN_576 = 72,
    DRV_PKE_LEN_1024 = 128,
    DRV_PKE_LEN_1536 = 192,
    DRV_PKE_LEN_2048 = 256,
    DRV_PKE_LEN_3072 = 384,
    DRV_PKE_LEN_4096 = 512,
    DRV_PKE_LEN_MAX,
    DRV_PKE_LEN_INVALID = 0xffffffff,
} drv_pke_len;
```

【成员】

<a name="table056355411343"></a>
<table><thead align="left"><tr id="row656315414343"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p55631354173410"><a name="p55631354173410"></a><a name="p55631354173410"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p556315417341"><a name="p556315417341"></a><a name="p556315417341"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1798112212362"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p129313502810"><a name="p129313502810"></a><a name="p129313502810"></a>DRV_PKE_LEN_192</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1193850688"><a name="p1193850688"></a><a name="p1193850688"></a>24字节长度</p>
</td>
</tr>
<tr id="row17189112611361"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p161911847383"><a name="p161911847383"></a><a name="p161911847383"></a>DRV_PKE_LEN_224</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1219124718814"><a name="p1219124718814"></a><a name="p1219124718814"></a>28字节长度</p>
</td>
</tr>
<tr id="row12563954123414"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1588418273511"><a name="p1588418273511"></a><a name="p1588418273511"></a>DRV_PKE_LEN_256</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p195641454203415"><a name="p195641454203415"></a><a name="p195641454203415"></a>32字节长度</p>
</td>
</tr>
<tr id="row105640547345"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p85641754143410"><a name="p85641754143410"></a><a name="p85641754143410"></a>DRV_PKE_LEN_384</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1468016438367"><a name="p1468016438367"></a><a name="p1468016438367"></a>48字节长度</p>
</td>
</tr>
<tr id="row16317143920360"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1233559589"><a name="p1233559589"></a><a name="p1233559589"></a>DRV_PKE_LEN_448</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p53314592820"><a name="p53314592820"></a><a name="p53314592820"></a>56字节长度</p>
</td>
</tr>
<tr id="row1156413545344"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1856410545345"><a name="p1856410545345"></a><a name="p1856410545345"></a>DRV_PKE_LEN_512</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p2069216435363"><a name="p2069216435363"></a><a name="p2069216435363"></a>64字节长度</p>
</td>
</tr>
<tr id="row13564754183417"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p5564175413347"><a name="p5564175413347"></a><a name="p5564175413347"></a>DRV_PKE_LEN_521</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p127043438365"><a name="p127043438365"></a><a name="p127043438365"></a>68字节长度</p>
</td>
</tr>
<tr id="row19564185411345"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p3564135413414"><a name="p3564135413414"></a><a name="p3564135413414"></a>DRV_PKE_LEN_576</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p18707104353620"><a name="p18707104353620"></a><a name="p18707104353620"></a>72字节长度</p>
</td>
</tr>
<tr id="row178963526361"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1914219913136"><a name="p1914219913136"></a><a name="p1914219913136"></a>DRV_PKE_LEN_1024</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p614215919134"><a name="p614215919134"></a><a name="p614215919134"></a>128字节长度</p>
</td>
</tr>
<tr id="row17401574362"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1300121531516"><a name="p1300121531516"></a><a name="p1300121531516"></a>DRV_PKE_LEN_1536</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1430031501516"><a name="p1430031501516"></a><a name="p1430031501516"></a>192字节长度</p>
</td>
</tr>
<tr id="row25641254183412"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p135641954123411"><a name="p135641954123411"></a><a name="p135641954123411"></a>DRV_PKE_LEN_2048</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1671024310364"><a name="p1671024310364"></a><a name="p1671024310364"></a>256字节长度</p>
</td>
</tr>
<tr id="row1565185473417"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p4565654133418"><a name="p4565654133418"></a><a name="p4565654133418"></a>DRV_PKE_LEN_3072</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p4713164313365"><a name="p4713164313365"></a><a name="p4713164313365"></a>384字节长度</p>
</td>
</tr>
<tr id="row18565185414345"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p13565554203411"><a name="p13565554203411"></a><a name="p13565554203411"></a>DRV_PKE_LEN_4096</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p20931137376"><a name="p20931137376"></a><a name="p20931137376"></a>512字节长度</p>
</td>
</tr>
<tr id="row135654549348"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p135655545348"><a name="p135655545348"></a><a name="p135655545348"></a>DRV_PKE_LEN_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1056595417348"><a name="p1056595417348"></a><a name="p1056595417348"></a>枚举最大值</p>
</td>
</tr>
<tr id="row12565115411342"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p656505416345"><a name="p656505416345"></a><a name="p656505416345"></a>DRV_PKE_LEN_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1456545493419"><a name="p1456545493419"></a><a name="p1456545493419"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

Hi3519DV500不支持DRV\_PKE\_LEN\_192、DRV\_PKE\_LEN\_224、DRV\_PKE\_LEN\_448、DRV\_PKE\_LEN\_1024、DRV\_PKE\_LEN\_1536。

### drv\_pke\_ecc\_curve\_type<a name="ZH-CN_TOPIC_0000001479919969"></a>

【描述】

ECC曲线类型。

【定义】

```
typedef enum {
   DRV_PKE_ECC_TYPE_RFC5639_P256 = 0x20,
   DRV_PKE_ECC_TYPE_RFC5639_P384 = 0x430,
   DRV_PKE_ECC_TYPE_RFC5639_P512 = 0x840,
   DRV_PKE_ECC_TYPE_FIPS_P256K = 0xc20,
   DRV_PKE_ECC_TYPE_FIPS_P192R = 0x1018,
   DRV_PKE_ECC_TYPE_FIPS_P224R = 0x141c,
   DRV_PKE_ECC_TYPE_FIPS_P256R = 0x1820,
   DRV_PKE_ECC_TYPE_FIPS_P384R = 0x1c30,
   DRV_PKE_ECC_TYPE_FIPS_P521R = 0x2048,
   DRV_PKE_ECC_TYPE_RFC7748 = 0x2420,
   DRV_PKE_ECC_TYPE_RFC7748_448 = 0x2838,
   DRV_PKE_ECC_TYPE_RFC8032 = 0x2c20,
   DRV_PKE_ECC_TYPE_SM2 = 0x3020,
   DRV_PKE_ECC_TYPE_MAX,
   DRV_PKE_ECC_TYPE_INVALID = 0xffffffff,
} drv_pke_ecc_curve_type;
```

【成员】

<a name="table22761128142515"></a>
<table><thead align="left"><tr id="row1827715287253"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p172775282254"><a name="p172775282254"></a><a name="p172775282254"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p18277132852514"><a name="p18277132852514"></a><a name="p18277132852514"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row127772811256"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p15277328132518"><a name="p15277328132518"></a><a name="p15277328132518"></a>DRV_PKE_ECC_TYPE_RFC5639_P256</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p3277162817259"><a name="p3277162817259"></a><a name="p3277162817259"></a>RFC 5639 - Brainpool P256曲线</p>
</td>
</tr>
<tr id="row62771228172512"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p52771128102520"><a name="p52771128102520"></a><a name="p52771128102520"></a>DRV_PKE_ECC_TYPE_RFC5639_P384</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1887319932814"><a name="p1887319932814"></a><a name="p1887319932814"></a>RFC 5639 - Brainpool P384曲线</p>
</td>
</tr>
<tr id="row927782813252"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p3277122832516"><a name="p3277122832516"></a><a name="p3277122832516"></a>DRV_PKE_ECC_TYPE_RFC5639_P512</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p02771628182519"><a name="p02771628182519"></a><a name="p02771628182519"></a>RFC 5639 - Brainpool P512曲线</p>
</td>
</tr>
<tr id="row5727956183712"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p64445716547"><a name="p64445716547"></a><a name="p64445716547"></a>DRV_PKE_ECC_TYPE_FIPS_P192R</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p54411572548"><a name="p54411572548"></a><a name="p54411572548"></a>NIST FIPS 186-4 P192R曲线（非安全算法不建议使用）</p>
</td>
</tr>
<tr id="row133163053815"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p11651502552"><a name="p11651502552"></a><a name="p11651502552"></a>DRV_PKE_ECC_TYPE_FIPS_P224R</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p201659095517"><a name="p201659095517"></a><a name="p201659095517"></a>NIST FIPS 186-4 P224R曲线</p>
</td>
</tr>
<tr id="row1591622172612"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1760152211264"><a name="p1760152211264"></a><a name="p1760152211264"></a>DRV_PKE_ECC_TYPE_FIPS_P256K</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p176092222616"><a name="p176092222616"></a><a name="p176092222616"></a>NIST FIPS 186-4 P256K曲线</p>
</td>
</tr>
<tr id="row0501329102619"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p550162962616"><a name="p550162962616"></a><a name="p550162962616"></a>DRV_PKE_ECC_TYPE_FIPS_P256R</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p175012919267"><a name="p175012919267"></a><a name="p175012919267"></a>NIST FIPS 186-4 P256R曲线</p>
</td>
</tr>
<tr id="row10530114819267"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p2530104802615"><a name="p2530104802615"></a><a name="p2530104802615"></a>DRV_PKE_ECC_TYPE_FIPS_P384R</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p8530348172617"><a name="p8530348172617"></a><a name="p8530348172617"></a>NIST FIPS 186-4 P384R曲线</p>
</td>
</tr>
<tr id="row136818589264"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1236815892615"><a name="p1236815892615"></a><a name="p1236815892615"></a>DRV_PKE_ECC_TYPE_FIPS_P521R</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p371918020300"><a name="p371918020300"></a><a name="p371918020300"></a>NIST FIPS 186-4 P521R曲线</p>
</td>
</tr>
<tr id="row1486178122714"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p648618102712"><a name="p648618102712"></a><a name="p648618102712"></a>DRV_PKE_ECC_TYPE_RFC7748</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p0486988271"><a name="p0486988271"></a><a name="p0486988271"></a>RFC 7748 - Curve25519曲线</p>
</td>
</tr>
<tr id="row8240633133819"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p351275242016"><a name="p351275242016"></a><a name="p351275242016"></a>DRV_PKE_ECC_TYPE_RFC7748_448</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p2512155213209"><a name="p2512155213209"></a><a name="p2512155213209"></a>RFC 7748 - Curve448曲线</p>
</td>
</tr>
<tr id="row2014652119273"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p9146192162715"><a name="p9146192162715"></a><a name="p9146192162715"></a>DRV_PKE_ECC_TYPE_RFC8032</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1314662132715"><a name="p1314662132715"></a><a name="p1314662132715"></a>RFC 8032 - ED25519曲线</p>
</td>
</tr>
<tr id="row1979325112715"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1802255272"><a name="p1802255272"></a><a name="p1802255272"></a>DRV_PKE_ECC_TYPE_SM2</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p880132513279"><a name="p880132513279"></a><a name="p880132513279"></a>GMT 0003.2-2012曲线</p>
</td>
</tr>
<tr id="row943853317278"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p0438233182714"><a name="p0438233182714"></a><a name="p0438233182714"></a>DRV_PKE_ECC_TYPE_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p6438153382720"><a name="p6438153382720"></a><a name="p6438153382720"></a>枚举最大值</p>
</td>
</tr>
<tr id="row1112164112717"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p41219415275"><a name="p41219415275"></a><a name="p41219415275"></a>DRV_PKE_ECC_TYPE_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p18707104593011"><a name="p18707104593011"></a><a name="p18707104593011"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

Hi3519DV500不支持DRV\_PKE\_ECC\_TYPE\_FIPS\_P192R、DRV\_PKE\_ECC\_TYPE\_FIPS\_P224R。

### drv\_pke\_ecc\_curve<a name="ZH-CN_TOPIC_0000001476063749"></a>

【描述】

ECC曲线参数。

【定义】

```
typedef struct {
    const td_u8 *p;   /* prime specifying the base field.*/
    const td_u8 *a;   /* Curve parameter a.*/
    const td_u8 *b;   /* Curve parameter b.*/
    const td_u8 *gx;  /* X coordinates of G which is a base point on the curve. */
    const td_u8 *gy;  /* Y coordinates of G which is a base point on the curve. */
    const td_u8 *n;   /* Prime which is the order of G point. */
    td_u32 h;         /* Cofactor, which is the order of the elliptic curve divided by the order of the point G. */
    drv_pke_len ksize;         /* Ecc key size in bytes. It corresponds to the size in bytes of the prime. */
    drv_pke_ecc_curve_type ecc_type; /* Type of ECC curve */
} drv_pke_ecc_curve;
```

【成员】

<a name="table1390mcpsimp"></a>
<table><thead align="left"><tr id="row1395mcpsimp"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p1397mcpsimp"><a name="p1397mcpsimp"></a><a name="p1397mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p1399mcpsimp"><a name="p1399mcpsimp"></a><a name="p1399mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1401mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1403mcpsimp"><a name="p1403mcpsimp"></a><a name="p1403mcpsimp"></a>p</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1405mcpsimp"><a name="p1405mcpsimp"></a><a name="p1405mcpsimp"></a>ECC曲线素数有限域 点的数量p</p>
</td>
</tr>
<tr id="row1406mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1408mcpsimp"><a name="p1408mcpsimp"></a><a name="p1408mcpsimp"></a>a</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1410mcpsimp"><a name="p1410mcpsimp"></a><a name="p1410mcpsimp"></a>ECC曲线参数a</p>
</td>
</tr>
<tr id="row1411mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1413mcpsimp"><a name="p1413mcpsimp"></a><a name="p1413mcpsimp"></a>b</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1415mcpsimp"><a name="p1415mcpsimp"></a><a name="p1415mcpsimp"></a>ECC曲线参数b</p>
</td>
</tr>
<tr id="row1416mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1418mcpsimp"><a name="p1418mcpsimp"></a><a name="p1418mcpsimp"></a>gx</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1420mcpsimp"><a name="p1420mcpsimp"></a><a name="p1420mcpsimp"></a>ECC曲线 基点 x坐标</p>
</td>
</tr>
<tr id="row1421mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1423mcpsimp"><a name="p1423mcpsimp"></a><a name="p1423mcpsimp"></a>gy</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1425mcpsimp"><a name="p1425mcpsimp"></a><a name="p1425mcpsimp"></a>ECC曲线 基点 y坐标</p>
</td>
</tr>
<tr id="row1426mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1428mcpsimp"><a name="p1428mcpsimp"></a><a name="p1428mcpsimp"></a>n</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1430mcpsimp"><a name="p1430mcpsimp"></a><a name="p1430mcpsimp"></a>ECC曲线 基点的阶</p>
</td>
</tr>
<tr id="row1431mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1433mcpsimp"><a name="p1433mcpsimp"></a><a name="p1433mcpsimp"></a>h</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1435mcpsimp"><a name="p1435mcpsimp"></a><a name="p1435mcpsimp"></a>P和n做除法的商的整数部分</p>
</td>
</tr>
<tr id="row1436mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1438mcpsimp"><a name="p1438mcpsimp"></a><a name="p1438mcpsimp"></a>ksize</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1440mcpsimp"><a name="p1440mcpsimp"></a><a name="p1440mcpsimp"></a>密钥长度（按字节算）</p>
</td>
</tr>
<tr id="row1441mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1443mcpsimp"><a name="p1443mcpsimp"></a><a name="p1443mcpsimp"></a>ecc_type</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1445mcpsimp"><a name="p1445mcpsimp"></a><a name="p1445mcpsimp"></a>ECC曲线类型</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### drv\_pke\_ecc\_point<a name="ZH-CN_TOPIC_0000001425627402"></a>

【描述】

描述ECC曲线中的点的结构体。

【定义】

```
typedef struct {
    td_u8 *x;   /* X coordinates of the generated public key */
    td_u8 *y;   /* Y coordinates of the generated public key */
    td_u32 length;
} drv_pke_ecc_point;
```

【成员】

<a name="table5703mcpsimp"></a>
<table><thead align="left"><tr id="row5708mcpsimp"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p5710mcpsimp"><a name="p5710mcpsimp"></a><a name="p5710mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p5712mcpsimp"><a name="p5712mcpsimp"></a><a name="p5712mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5714mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p5716mcpsimp"><a name="p5716mcpsimp"></a><a name="p5716mcpsimp"></a>x</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p5718mcpsimp"><a name="p5718mcpsimp"></a><a name="p5718mcpsimp"></a>公钥X坐标</p>
</td>
</tr>
<tr id="row5719mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p5721mcpsimp"><a name="p5721mcpsimp"></a><a name="p5721mcpsimp"></a>y</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p5723mcpsimp"><a name="p5723mcpsimp"></a><a name="p5723mcpsimp"></a>公钥Y坐标</p>
</td>
</tr>
<tr id="row5724mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p5726mcpsimp"><a name="p5726mcpsimp"></a><a name="p5726mcpsimp"></a>length</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p5728mcpsimp"><a name="p5728mcpsimp"></a><a name="p5728mcpsimp"></a>x、y的长度（按字节算）</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### drv\_pke\_ecc\_sig<a name="ZH-CN_TOPIC_0000001425787374"></a>

【描述】

描述ECC签名结果的结构体。

【定义】

```
typedef struct {
    td_u8 *r;   /* r component of the signature. */
    td_u8 *s;   /* s component of the signature. */
    td_u32 length;
} drv_pke_ecc_sig;
```

【成员】

<a name="table6364mcpsimp"></a>
<table><thead align="left"><tr id="row6369mcpsimp"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p6371mcpsimp"><a name="p6371mcpsimp"></a><a name="p6371mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p6373mcpsimp"><a name="p6373mcpsimp"></a><a name="p6373mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6375mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p6377mcpsimp"><a name="p6377mcpsimp"></a><a name="p6377mcpsimp"></a>r</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p6379mcpsimp"><a name="p6379mcpsimp"></a><a name="p6379mcpsimp"></a>ECC签名结果分量r</p>
</td>
</tr>
<tr id="row6380mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p6382mcpsimp"><a name="p6382mcpsimp"></a><a name="p6382mcpsimp"></a>s</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p6384mcpsimp"><a name="p6384mcpsimp"></a><a name="p6384mcpsimp"></a>ECC签名结果分量s</p>
</td>
</tr>
<tr id="row6385mcpsimp"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p6387mcpsimp"><a name="p6387mcpsimp"></a><a name="p6387mcpsimp"></a>length</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p6389mcpsimp"><a name="p6389mcpsimp"></a><a name="p6389mcpsimp"></a>r、s的长度（按字节算）</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### drv\_pke\_rsa\_scheme<a name="ZH-CN_TOPIC_0000001430580154"></a>

【描述】

描述RSA填充方式的枚举类型。

【定义】

```
typedef enum {
    DRV_PKE_RSA_SCHEME_PKCS1_V15 = 0x00,  /* PKCS#1 V15 */
    DRV_PKE_RSA_SCHEME_PKCS1_V21,         /* PKCS#1 V21, PSS for signing, OAEP for encryption */
    DRV_PKE_RSA_SCHEME_MAX,
    DRV_PKE_RSA_SCHEME_INVALID = 0xffffffff,
} drv_pke_rsa_scheme;
```

【成员】

<a name="table1236127165614"></a>
<table><thead align="left"><tr id="row133611715567"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p8365710564"><a name="p8365710564"></a><a name="p8365710564"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p236147185613"><a name="p236147185613"></a><a name="p236147185613"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1636117105619"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p193610745616"><a name="p193610745616"></a><a name="p193610745616"></a>DRV_PKE_RSA_SCHEME_PKCS1_V15</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p193617705611"><a name="p193617705611"></a><a name="p193617705611"></a>PKCS#1 V15填充</p>
</td>
</tr>
<tr id="row113619712567"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p123615705618"><a name="p123615705618"></a><a name="p123615705618"></a>DRV_PKE_RSA_SCHEME_PKCS1_V21</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p76232521608"><a name="p76232521608"></a><a name="p76232521608"></a>PKCS#1 V21填充</p>
</td>
</tr>
<tr id="row10361372565"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p173617105617"><a name="p173617105617"></a><a name="p173617105617"></a>DRV_PKE_RSA_SCHEME_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p437107195611"><a name="p437107195611"></a><a name="p437107195611"></a>枚举最大值</p>
</td>
</tr>
<tr id="row20840516608"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p4840201615020"><a name="p4840201615020"></a><a name="p4840201615020"></a>DRV_PKE_RSA_SCHEME_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1684013166012"><a name="p1684013166012"></a><a name="p1684013166012"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### drv\_pke\_hash\_type<a name="ZH-CN_TOPIC_0000001480459789"></a>

【描述】

PKE 模块的HASH算法枚举类型。

【定义】

```
typedef enum {
    DRV_PKE_HASH_TYPE_SHA1 = 0x00,   /* Suggest Not to use */
    DRV_PKE_HASH_TYPE_SHA224,
    DRV_PKE_HASH_TYPE_SHA256,
    DRV_PKE_HASH_TYPE_SHA384,
    DRV_PKE_HASH_TYPE_SHA512,
    DRV_PKE_HASH_TYPE_SM3,
    DRV_PKE_HASH_TYPE_MAX,
    DRV_PKE_HASH_TYPE_INVALID = 0xffffffff,
} drv_pke_hash_type;
```

【成员】

<a name="table1165664424"></a>
<table><thead align="left"><tr id="row8656164923"><th class="cellrowborder" valign="top" width="45%" id="mcps1.1.3.1.1"><p id="p1865620419218"><a name="p1865620419218"></a><a name="p1865620419218"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="55.00000000000001%" id="mcps1.1.3.1.2"><p id="p156561742211"><a name="p156561742211"></a><a name="p156561742211"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3656149216"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p05891884416"><a name="p05891884416"></a><a name="p05891884416"></a>DRV_PKE_HASH_TYPE_SHA1</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p36567419210"><a name="p36567419210"></a><a name="p36567419210"></a>SHA1算法，弱安全算法，默认不支持。</p>
</td>
</tr>
<tr id="row1965624928"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p336615143418"><a name="p336615143418"></a><a name="p336615143418"></a>DRV_PKE_HASH_TYPE_SHA224</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p325015206520"><a name="p325015206520"></a><a name="p325015206520"></a>SHA224算法，弱安全算法，默认不支持。</p>
</td>
</tr>
<tr id="row126904217411"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p9691112115413"><a name="p9691112115413"></a><a name="p9691112115413"></a>DRV_PKE_HASH_TYPE_SHA256</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p165181921455"><a name="p165181921455"></a><a name="p165181921455"></a>SHA256算法</p>
</td>
</tr>
<tr id="row1160410261547"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p56051826143"><a name="p56051826143"></a><a name="p56051826143"></a>DRV_PKE_HASH_TYPE_SHA384</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p144802210511"><a name="p144802210511"></a><a name="p144802210511"></a>SHA384算法</p>
</td>
</tr>
<tr id="row26613331846"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p1566153312414"><a name="p1566153312414"></a><a name="p1566153312414"></a>DRV_PKE_HASH_TYPE_SHA512</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p58391822359"><a name="p58391822359"></a><a name="p58391822359"></a>SHA512算法</p>
</td>
</tr>
<tr id="row14411741840"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p2041110411415"><a name="p2041110411415"></a><a name="p2041110411415"></a>DRV_PKE_HASH_TYPE_SM3</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p14747823752"><a name="p14747823752"></a><a name="p14747823752"></a>SM3算法</p>
</td>
</tr>
<tr id="row2656442217"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p194444511511"><a name="p194444511511"></a><a name="p194444511511"></a>DRV_PKE_HASH_TYPE_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p3656445214"><a name="p3656445214"></a><a name="p3656445214"></a>枚举最大值</p>
</td>
</tr>
<tr id="row136561145216"><td class="cellrowborder" valign="top" width="45%" headers="mcps1.1.3.1.1 "><p id="p17766125519516"><a name="p17766125519516"></a><a name="p17766125519516"></a>DRV_PKE_HASH_TYPE_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="55.00000000000001%" headers="mcps1.1.3.1.2 "><p id="p1865718414210"><a name="p1865718414210"></a><a name="p1865718414210"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

Hi3511CV100与Hi3516CV610 rsa加解密仅支持SHA256算法。

## KM<a name="ZH-CN_TOPIC_0000001425944982"></a>

-   **[km\_keyslot\_type](#ZH-CN_TOPIC_0000001475943981)**  

-   **[km\_klad\_hmac\_type](#ZH-CN_TOPIC_0000001476143705)**  

-   **[km\_klad\_sec](#ZH-CN_TOPIC_0000001426104270)**  

-   **[km\_klad\_level](#ZH-CN_TOPIC_0000001475824273)**  

-   **[km\_klad\_alg\_type](#ZH-CN_TOPIC_0000001476063753)**  

-   **[km\_crypto\_alg](#ZH-CN_TOPIC_0000001425627406)**  

-   **[km\_klad\_dest\_type](#ZH-CN_TOPIC_0000001425787378)**  

-   **[km\_klad\_flash\_key\_type](#ZH-CN_TOPIC_0000001425944986)**  

-   **[km\_klad\_key\_parity](#ZH-CN_TOPIC_0000001475943985)**  

-   **[km\_klad\_config](#ZH-CN_TOPIC_0000001476143709)**  

-   **[km\_klad\_key\_secure\_config](#ZH-CN_TOPIC_0000001426104274)**  

-   **[km\_klad\_key\_config](#ZH-CN_TOPIC_0000001475824277)**  

-   **[km\_klad\_attr](#ZH-CN_TOPIC_0000001476063757)**  

-   **[km\_klad\_session\_key](#ZH-CN_TOPIC_0000001425627410)**  

-   **[km\_klad\_content\_key](#ZH-CN_TOPIC_0000001425787382)**  

-   **[km\_klad\_clear\_key](#ZH-CN_TOPIC_0000001425944990)**  

-   **[crypto\_kdf\_hard\_alg](#ZH-CN_TOPIC_0000001802957616)**  

-   **[crypto\_klad\_key\_size](#ZH-CN_TOPIC_0000001849836405)**  

-   **[km\_klad\_effective\_key](#ZH-CN_TOPIC_0000001796952908)**  

### km\_keyslot\_type<a name="ZH-CN_TOPIC_0000001475943981"></a>

【描述】

KM 模块支持的 KEYSLOT 类型。

【定义】

```
typedef enum {
    KM_KEYSLOT_TYPE_MCIPHER = 0x00,
    KM_KEYSLOT_TYPE_HMAC,
    KM_KEYSLOT_TYPE_MAX,
    KM_KEYSLOT_TYPE_INVALID = 0xffffffff,
} km_keyslot_type;
```

【成员】

<a name="table1757mcpsimp"></a>
<table><thead align="left"><tr id="row1762mcpsimp"><th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.1"><p id="p1764mcpsimp"><a name="p1764mcpsimp"></a><a name="p1764mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.2"><p id="p1766mcpsimp"><a name="p1766mcpsimp"></a><a name="p1766mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1768mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p1770mcpsimp"><a name="p1770mcpsimp"></a><a name="p1770mcpsimp"></a>KM_KEYSLOT_TYPE_MCIPHER</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p1772mcpsimp"><a name="p1772mcpsimp"></a><a name="p1772mcpsimp"></a>SYMC 类型。</p>
</td>
</tr>
<tr id="row1773mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p1775mcpsimp"><a name="p1775mcpsimp"></a><a name="p1775mcpsimp"></a>KM_KEYSLOT_TYPE_HMAC</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p1777mcpsimp"><a name="p1777mcpsimp"></a><a name="p1777mcpsimp"></a>HMAC 类型。</p>
</td>
</tr>
<tr id="row1778mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p1780mcpsimp"><a name="p1780mcpsimp"></a><a name="p1780mcpsimp"></a>KM_KEYSLOT_TYPE_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p1782mcpsimp"><a name="p1782mcpsimp"></a><a name="p1782mcpsimp"></a>枚举边界值。</p>
</td>
</tr>
<tr id="row015119481614"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p181510411166"><a name="p181510411166"></a><a name="p181510411166"></a>KM_KEYSLOT_TYPE_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p1151144111618"><a name="p1151144111618"></a><a name="p1151144111618"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_klad\_hmac\_type<a name="ZH-CN_TOPIC_0000001476143705"></a>

【描述】

Klad 支持的 HMAC 类型。

【定义】

```
typedef enum {
    KM_KLAD_HMAC_SHA1 = 0x20, /* Do Not Recommend to Use */
    KM_KLAD_HMAC_SHA224,      /* Software Kdf not support */
    KM_KLAD_HMAC_SHA256,
    KM_KLAD_HMAC_SHA384,
    KM_KLAD_HMAC_SHA512,
    KM_KLAD_HMAC_SM3 = 0x30,
    KM_KLAD_HMAC_MAX,
    KM_KLAD_HMAC_INVALID = 0xffffffff,
} km_klad_hmac_type;
```

【成员】

<a name="table874mcpsimp"></a>
<table><thead align="left"><tr id="row879mcpsimp"><th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.1"><p id="p881mcpsimp"><a name="p881mcpsimp"></a><a name="p881mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.2"><p id="p883mcpsimp"><a name="p883mcpsimp"></a><a name="p883mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1025644310574"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p15256543135716"><a name="p15256543135716"></a><a name="p15256543135716"></a>KM_KLAD_HMAC_SHA1</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p19256174313576"><a name="p19256174313576"></a><a name="p19256174313576"></a>HMAC_SHA1，弱安全算法，默认不支持</p>
</td>
</tr>
<tr id="row158524381575"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p1285311384575"><a name="p1285311384575"></a><a name="p1285311384575"></a>KM_KLAD_HMAC_SHA224</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p9853838175717"><a name="p9853838175717"></a><a name="p9853838175717"></a>HMAC_SHA224，弱安全算法，默认不支持</p>
</td>
</tr>
<tr id="row885mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p887mcpsimp"><a name="p887mcpsimp"></a><a name="p887mcpsimp"></a>KM_KLAD_HMAC_SHA256</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p889mcpsimp"><a name="p889mcpsimp"></a><a name="p889mcpsimp"></a>HMAC_SHA256</p>
</td>
</tr>
<tr id="row890mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p892mcpsimp"><a name="p892mcpsimp"></a><a name="p892mcpsimp"></a>KM_KLAD_HMAC_SHA384</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p894mcpsimp"><a name="p894mcpsimp"></a><a name="p894mcpsimp"></a>HMAC_SHA384</p>
</td>
</tr>
<tr id="row895mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p897mcpsimp"><a name="p897mcpsimp"></a><a name="p897mcpsimp"></a>KM_KLAD_HMAC_SHA512</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p899mcpsimp"><a name="p899mcpsimp"></a><a name="p899mcpsimp"></a>HMAC_SHA512</p>
</td>
</tr>
<tr id="row900mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p902mcpsimp"><a name="p902mcpsimp"></a><a name="p902mcpsimp"></a>KM_KLAD_HMAC_SM3</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p904mcpsimp"><a name="p904mcpsimp"></a><a name="p904mcpsimp"></a>HMAC_SM3</p>
</td>
</tr>
<tr id="row905mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p907mcpsimp"><a name="p907mcpsimp"></a><a name="p907mcpsimp"></a>KM_KLAD_HMAC_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p909mcpsimp"><a name="p909mcpsimp"></a><a name="p909mcpsimp"></a>枚举边界值。</p>
</td>
</tr>
<tr id="row856934131614"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p1756911419162"><a name="p1756911419162"></a><a name="p1756911419162"></a>KM_KLAD_HMAC_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p7569194114167"><a name="p7569194114167"></a><a name="p7569194114167"></a>无效枚举值。</p>
</td>
</tr>
</tbody>
</table>

【注意】

Hi3511CV100与Hi3516CV610不支持HMAC\_SHA1，HMAC\_SHA224，HMAC\_SHA384及HMAC\_SHA512算法。

### km\_klad\_sec<a name="ZH-CN_TOPIC_0000001426104270"></a>

【描述】

密钥安全属性。

【定义】

```
typedef enum {
    KM_KLAD_SEC_DISABLE = 0,
    KM_KLAD_SEC_ENABLE,
    KM_KLAD_SEC_MAX,
    KM_KLAD_SEC_INVALID = 0xffffffff,
} km_klad_sec;
```

【成员】

<a name="table3645mcpsimp"></a>
<table><thead align="left"><tr id="row3650mcpsimp"><th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.1"><p id="p3652mcpsimp"><a name="p3652mcpsimp"></a><a name="p3652mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.2"><p id="p3654mcpsimp"><a name="p3654mcpsimp"></a><a name="p3654mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row3656mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p3658mcpsimp"><a name="p3658mcpsimp"></a><a name="p3658mcpsimp"></a>KM_KLAD_SEC_DISABLE</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p3660mcpsimp"><a name="p3660mcpsimp"></a><a name="p3660mcpsimp"></a>非安全密钥。</p>
</td>
</tr>
<tr id="row3661mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p3663mcpsimp"><a name="p3663mcpsimp"></a><a name="p3663mcpsimp"></a>KM_KLAD_SEC_ENABLE</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p3665mcpsimp"><a name="p3665mcpsimp"></a><a name="p3665mcpsimp"></a>安全密钥，仅安全buffer可以访问。</p>
</td>
</tr>
<tr id="row3666mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p3668mcpsimp"><a name="p3668mcpsimp"></a><a name="p3668mcpsimp"></a>KM_KLAD_SEC_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p3670mcpsimp"><a name="p3670mcpsimp"></a><a name="p3670mcpsimp"></a>枚举边界值。</p>
</td>
</tr>
<tr id="row79331013176"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p793110191715"><a name="p793110191715"></a><a name="p793110191715"></a>KM_KLAD_SEC_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p13932108178"><a name="p13932108178"></a><a name="p13932108178"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_klad\_level<a name="ZH-CN_TOPIC_0000001475824273"></a>

【描述】

密钥层级。

【定义】

```
typedef enum {
    KM_KLAD_LEVEL1 = 0,
    KM_KLAD_LEVEL_MAX,
    KM_KLAD_LEVEL_INVALID = 0xffffffff,
} km_klad_level;
```

【成员】

<a name="table2579mcpsimp"></a>
<table><thead align="left"><tr id="row2584mcpsimp"><th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.1"><p id="p2586mcpsimp"><a name="p2586mcpsimp"></a><a name="p2586mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.2"><p id="p2588mcpsimp"><a name="p2588mcpsimp"></a><a name="p2588mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2590mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p2592mcpsimp"><a name="p2592mcpsimp"></a><a name="p2592mcpsimp"></a>KM_KLAD_LEVEL1</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p2594mcpsimp"><a name="p2594mcpsimp"></a><a name="p2594mcpsimp"></a>一级密钥。</p>
</td>
</tr>
<tr id="row2595mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p2597mcpsimp"><a name="p2597mcpsimp"></a><a name="p2597mcpsimp"></a>KM_KLAD_LEVEL_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p2599mcpsimp"><a name="p2599mcpsimp"></a><a name="p2599mcpsimp"></a>枚举边界值。</p>
</td>
</tr>
<tr id="row1010572901719"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p01051129161711"><a name="p01051129161711"></a><a name="p01051129161711"></a>KM_KLAD_LEVEL_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p20105202931714"><a name="p20105202931714"></a><a name="p20105202931714"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_klad\_alg\_type<a name="ZH-CN_TOPIC_0000001476063753"></a>

【描述】

密钥派生算法。

【定义】

```
typedef enum {
    KM_KLAD_ALG_TYPE_TDES = 0, /* Do Not Recommend to Use */
    KM_KLAD_ALG_TYPE_AES,
    KM_KLAD_ALG_TYPE_SM4,
    KM_KLAD_ALG_TYPE_MAX,
    KM_KLAD_ALG_TYPE_INVALID = 0xffffffff,
} km_klad_alg_type;
```

【成员】

<a name="table5159mcpsimp"></a>
<table><thead align="left"><tr id="row5164mcpsimp"><th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.1"><p id="p5166mcpsimp"><a name="p5166mcpsimp"></a><a name="p5166mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.2"><p id="p5168mcpsimp"><a name="p5168mcpsimp"></a><a name="p5168mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5170mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5172mcpsimp"><a name="p5172mcpsimp"></a><a name="p5172mcpsimp"></a>KM_KLAD_ALG_TYPE_TDES</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p5174mcpsimp"><a name="p5174mcpsimp"></a><a name="p5174mcpsimp"></a>使用 TDES 算法派生密钥，非安全算法不建议使用。</p>
</td>
</tr>
<tr id="row5175mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5177mcpsimp"><a name="p5177mcpsimp"></a><a name="p5177mcpsimp"></a>KM_KLAD_ALG_TYPE_AES</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p5179mcpsimp"><a name="p5179mcpsimp"></a><a name="p5179mcpsimp"></a>使用 AES 算法派生密钥。</p>
</td>
</tr>
<tr id="row5180mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5182mcpsimp"><a name="p5182mcpsimp"></a><a name="p5182mcpsimp"></a>KM_KLAD_ALG_TYPE_SM4</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p5184mcpsimp"><a name="p5184mcpsimp"></a><a name="p5184mcpsimp"></a>使用 SM4 算法派生密钥。</p>
</td>
</tr>
<tr id="row5185mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5187mcpsimp"><a name="p5187mcpsimp"></a><a name="p5187mcpsimp"></a>KM_KLAD_ALG_TYPE_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p5189mcpsimp"><a name="p5189mcpsimp"></a><a name="p5189mcpsimp"></a>枚举边界值。</p>
</td>
</tr>
<tr id="row1538264613173"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p1638344615174"><a name="p1638344615174"></a><a name="p1638344615174"></a>KM_KLAD_ALG_TYPE_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p193831646181717"><a name="p193831646181717"></a><a name="p193831646181717"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_crypto\_alg<a name="ZH-CN_TOPIC_0000001425627406"></a>

【描述】

派生出的密钥可用于的模块和对应算法。

【定义】

```
typedef enum {
    KM_CRYPTO_ALG_AES = 0x20,
    KM_CRYPTO_ALG_LEA = 0x40,    /* Flash online decryption and Cipher offline encryption */
    KM_CRYPTO_ALG_SM4 = 0x50,
    KM_CRYPTO_ALG_TDES = 0x70,       /* Do Not Recommend to Use */
    KM_CRYPTO_ALG_HMAC_SHA1 = 0xA0,  /* Do Not Recommend to Use */
    KM_CRYPTO_ALG_HMAC_SHA2 = 0xA1,
    KM_CRYPTO_ALG_HMAC_SM3 = 0xA2,
    KM_CRYPTO_ALG_MAX,
    KM_CRYPTO_ALG_INVALID = 0xffffffff,
} km_crypto_alg;
```

【成员】

<a name="table5823mcpsimp"></a>
<table><thead align="left"><tr id="row5828mcpsimp"><th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.1"><p id="p5830mcpsimp"><a name="p5830mcpsimp"></a><a name="p5830mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.2"><p id="p5832mcpsimp"><a name="p5832mcpsimp"></a><a name="p5832mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5834mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5836mcpsimp"><a name="p5836mcpsimp"></a><a name="p5836mcpsimp"></a>KM_CRYPTO_ALG_AES</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p5838mcpsimp"><a name="p5838mcpsimp"></a><a name="p5838mcpsimp"></a>AES 算法。</p>
</td>
</tr>
<tr id="row102189483317"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p122181487312"><a name="p122181487312"></a><a name="p122181487312"></a>KM_CRYPTO_ALG_LEA</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p221810484319"><a name="p221810484319"></a><a name="p221810484319"></a>LEA算法。</p>
</td>
</tr>
<tr id="row5839mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5841mcpsimp"><a name="p5841mcpsimp"></a><a name="p5841mcpsimp"></a>KM_CRYPTO_ALG_SM4</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p5843mcpsimp"><a name="p5843mcpsimp"></a><a name="p5843mcpsimp"></a>SM4 算法。</p>
</td>
</tr>
<tr id="row5844mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5846mcpsimp"><a name="p5846mcpsimp"></a><a name="p5846mcpsimp"></a>KM_CRYPTO_ALG_TDES</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p693710461844"><a name="p693710461844"></a><a name="p693710461844"></a>TDES 算法，不建议使用。</p>
</td>
</tr>
<tr id="row988605215318"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p198861652338"><a name="p198861652338"></a><a name="p198861652338"></a>KM_CRYPTO_ALG_HMAC_SHA1</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p88863528319"><a name="p88863528319"></a><a name="p88863528319"></a>HMAC_SHA1，不建议使用。</p>
</td>
</tr>
<tr id="row5849mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5851mcpsimp"><a name="p5851mcpsimp"></a><a name="p5851mcpsimp"></a>KM_CRYPTO_ALG_HMAC_SHA2</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p5853mcpsimp"><a name="p5853mcpsimp"></a><a name="p5853mcpsimp"></a>包括 HMAC_SHA256、HMAC_SHA384、HMAC_SHA512。</p>
</td>
</tr>
<tr id="row5854mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5856mcpsimp"><a name="p5856mcpsimp"></a><a name="p5856mcpsimp"></a>KM_CRYPTO_ALG_HMAC_SM3</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p5858mcpsimp"><a name="p5858mcpsimp"></a><a name="p5858mcpsimp"></a>HMAC_SM3。</p>
</td>
</tr>
<tr id="row5859mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5861mcpsimp"><a name="p5861mcpsimp"></a><a name="p5861mcpsimp"></a>KM_CRYPTO_ALG_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p5863mcpsimp"><a name="p5863mcpsimp"></a><a name="p5863mcpsimp"></a>枚举边界值。</p>
</td>
</tr>
<tr id="row11702784185"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p370217817186"><a name="p370217817186"></a><a name="p370217817186"></a>KM_CRYPTO_ALG_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p770268151814"><a name="p770268151814"></a><a name="p770268151814"></a>无效枚举值。</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_klad\_dest\_type<a name="ZH-CN_TOPIC_0000001425787378"></a>

【描述】

派生出的密钥将被送往的模块。

【定义】

```
typedef enum {
    KM_KLAD_DEST_TYPE_MCIPHER = 0x00,   /* keyslot for mcipher */
    KM_KLAD_DEST_TYPE_HMAC,             /* keyslot for hmac */
    KM_KLAD_DEST_TYPE_FLASH,            /* flash controller, for flash on line decryption and authentication */
    KM_KLAD_DEST_TYPE_NPU,                    /* for NPU */
    KM_KLAD_DEST_TYPE_MAX,
    KM_KLAD_DEST_TYPE_INVALID = 0xffffffff,
} km_klad_dest_type;
```

【成员】

<a name="table1151mcpsimp"></a>
<table><thead align="left"><tr id="row1156mcpsimp"><th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.1"><p id="p1158mcpsimp"><a name="p1158mcpsimp"></a><a name="p1158mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.2"><p id="p1160mcpsimp"><a name="p1160mcpsimp"></a><a name="p1160mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1162mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p1164mcpsimp"><a name="p1164mcpsimp"></a><a name="p1164mcpsimp"></a>KM_KLAD_DEST_TYPE_MCIPHER</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p1166mcpsimp"><a name="p1166mcpsimp"></a><a name="p1166mcpsimp"></a>指定密钥将被送往 SYMC 模块。</p>
</td>
</tr>
<tr id="row1167mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p1169mcpsimp"><a name="p1169mcpsimp"></a><a name="p1169mcpsimp"></a>KM_KLAD_DEST_TYPE_HMAC</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p1171mcpsimp"><a name="p1171mcpsimp"></a><a name="p1171mcpsimp"></a>指定密钥将被送往 HMAC 模块。</p>
</td>
</tr>
<tr id="row1172mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p1174mcpsimp"><a name="p1174mcpsimp"></a><a name="p1174mcpsimp"></a>KM_KLAD_DEST_TYPE_FLASH</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p1176mcpsimp"><a name="p1176mcpsimp"></a><a name="p1176mcpsimp"></a>指定密钥被送往 FLASH 控制器，将用于 FLASH 在线解密和在线解密校验。</p>
</td>
</tr>
<tr id="row18323102112616"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p044618242620"><a name="p044618242620"></a><a name="p044618242620"></a>KM_KLAD_DEST_TYPE_NPU</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p1332310211269"><a name="p1332310211269"></a><a name="p1332310211269"></a>指定密钥将被送往 NPU 模块。</p>
</td>
</tr>
<tr id="row1177mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p1179mcpsimp"><a name="p1179mcpsimp"></a><a name="p1179mcpsimp"></a>KM_KLAD_DEST_TYPE_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p1181mcpsimp"><a name="p1181mcpsimp"></a><a name="p1181mcpsimp"></a>枚举边界值。</p>
</td>
</tr>
<tr id="row14335174415181"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p113361844191820"><a name="p113361844191820"></a><a name="p113361844191820"></a>KM_KLAD_DEST_TYPE_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p19336044161815"><a name="p19336044161815"></a><a name="p19336044161815"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_klad\_flash\_key\_type<a name="ZH-CN_TOPIC_0000001425944986"></a>

【描述】

定义 flash 在线解密和在线解密校验密钥类型。

【定义】

```
typedef enum {
    KM_KLAD_FLASH_KEY_TYPE_REE_DEC = 0x00,  /* REE flash online decryption key */
    KM_KLAD_FLASH_KEY_TYPE_TEE_DEC,         /* TEE flash online decryption key */
    KM_KLAD_FLASH_KEY_TYPE_TEE_AUT,         /* TEE flash online authentication key */
    KM_KLAD_FLASH_KEY_TYPE_MAX,
    KM_KLAD_FLASH_KEY_TYPE_INVALID = 0xffffffff,
} km_klad_flash_key_type;
```

【成员】

<a name="table6037mcpsimp"></a>
<table><thead align="left"><tr id="row6042mcpsimp"><th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.1"><p id="p6044mcpsimp"><a name="p6044mcpsimp"></a><a name="p6044mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.2"><p id="p6046mcpsimp"><a name="p6046mcpsimp"></a><a name="p6046mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6048mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p6050mcpsimp"><a name="p6050mcpsimp"></a><a name="p6050mcpsimp"></a>KM_KLAD_FLASH_KEY_TYPE_REE_DEC</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p6052mcpsimp"><a name="p6052mcpsimp"></a><a name="p6052mcpsimp"></a>用于 REE boot 配置 ACPU和PCPU  FLASH 在线解密。</p>
</td>
</tr>
<tr id="row6053mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p6055mcpsimp"><a name="p6055mcpsimp"></a><a name="p6055mcpsimp"></a>KM_KLAD_FLASH_KEY_TYPE_TEE_DEC</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p6057mcpsimp"><a name="p6057mcpsimp"></a><a name="p6057mcpsimp"></a>用于 TEE boot 配置 SCPU FLASH在线解密。</p>
</td>
</tr>
<tr id="row6058mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p6060mcpsimp"><a name="p6060mcpsimp"></a><a name="p6060mcpsimp"></a>KM_KLAD_FLASH_KEY_TYPE_TEE_AUT</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p6062mcpsimp"><a name="p6062mcpsimp"></a><a name="p6062mcpsimp"></a>用于 TEE boot 配置 SCPU FLASH在线校验。</p>
</td>
</tr>
<tr id="row6063mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p6065mcpsimp"><a name="p6065mcpsimp"></a><a name="p6065mcpsimp"></a>KM_KLAD_FLASH_KEY_TYPE_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p6067mcpsimp"><a name="p6067mcpsimp"></a><a name="p6067mcpsimp"></a>枚举边界值。</p>
</td>
</tr>
<tr id="row386621812196"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p38661418161910"><a name="p38661418161910"></a><a name="p38661418161910"></a>KM_KLAD_FLASH_KEY_TYPE_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p1486671851913"><a name="p1486671851913"></a><a name="p1486671851913"></a>无效枚举值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_klad\_key\_parity<a name="ZH-CN_TOPIC_0000001475943985"></a>

【描述】

定义密钥奇偶属性。

【定义】

```
typedef enum {
    KM_KLAD_KEY_EVEN =  0x0,   /*  even key  */
    KM_KLAD_KEY_ODD  =  0x1,   /*  odd key */
    KM_KLAD_KEY_PARITY_MAX,
    KM_KLAD_KEY_PARITY_INVALID = 0xffffffff,
} km_klad_key_parity;
```

【成员】

<a name="table6659mcpsimp"></a>
<table><thead align="left"><tr id="row6664mcpsimp"><th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.1"><p id="p6666mcpsimp"><a name="p6666mcpsimp"></a><a name="p6666mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.2"><p id="p6668mcpsimp"><a name="p6668mcpsimp"></a><a name="p6668mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6670mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p6672mcpsimp"><a name="p6672mcpsimp"></a><a name="p6672mcpsimp"></a>KM_KLAD_KEY_EVEN</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p6674mcpsimp"><a name="p6674mcpsimp"></a><a name="p6674mcpsimp"></a>偶密钥。</p>
</td>
</tr>
<tr id="row6675mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p6677mcpsimp"><a name="p6677mcpsimp"></a><a name="p6677mcpsimp"></a>KM_KLAD_KEY_ODD</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p6679mcpsimp"><a name="p6679mcpsimp"></a><a name="p6679mcpsimp"></a>奇密钥。</p>
</td>
</tr>
<tr id="row6680mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p6682mcpsimp"><a name="p6682mcpsimp"></a><a name="p6682mcpsimp"></a>KM_KLAD_KEY_PARITY_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p6684mcpsimp"><a name="p6684mcpsimp"></a><a name="p6684mcpsimp"></a>枚举边界值。</p>
</td>
</tr>
<tr id="row17942154811198"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p18942174841917"><a name="p18942174841917"></a><a name="p18942174841917"></a>KM_KLAD_KEY_PARITY_INVALID</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p89421483196"><a name="p89421483196"></a><a name="p89421483196"></a>无效枚举值。</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_klad\_config<a name="ZH-CN_TOPIC_0000001476143709"></a>

【描述】

定义KLAD根密钥属性。

【定义】

```
typedef struct {
    td_u32 rootkey_type;  /* Keyladder rootkey type, KM_KLAD_KEY_TYPE_xxx. */
} km_klad_config;
enum {
    /* SBRK0, TEE Global Boot Root Key0, delivered from MRK1, soc_tee_enable and Hash of TEE Root Public Key */
    KM_KLAD_KEY_TYPE_SBRK0  = 0x03000000,
    /* SBRK1, TEE Global Boot Root Key1, delivered from MRK1, soc_tee_enable and Hash of TEE Root Public Key */
    KM_KLAD_KEY_TYPE_SBRK1,
    /* SBRK2, TEE Global Boot Root Key2, delivered from MRK1, soc_tee_enable and Hash of TEE Root Public Key */
    KM_KLAD_KEY_TYPE_SBRK2,
    /* ABRK0, REE Global Boot Root Key0, delivered from MRK1 */
    KM_KLAD_KEY_TYPE_ABRK0,
    /* ABRK1, REE Global Boot Root Key1, delivered from MRK1 */
    KM_KLAD_KEY_TYPE_ABRK1,
    /* ABRK2, REE Global Boot Root Key2, delivered from MRK1 */
    KM_KLAD_KEY_TYPE_ABRK2,
    /* DRK0, TEE unique data decryption root key, delivered from USK */
    KM_KLAD_KEY_TYPE_DRK0,
    /* DRK1, REE unique data decryption root key, delivered from USK */
    KM_KLAD_KEY_TYPE_DRK1,
    /* RDRK0, TEE random data decryption root key, delivered from RUSK */
    KM_KLAD_KEY_TYPE_RDRK0,
    /* RDRK1, REE random data decryption root key, delivered from RUSK */
    KM_KLAD_KEY_TYPE_RDRK1,
    /* PSK, delivered from MRK1 */
    KM_KLAD_KEY_TYPE_PSK,
    /* ODRK0, TEE flash online decryption root key, delivered from MRK0/1,
        soc_tee_enable and Hash of TEE Root Public Key */
    KM_KLAD_KEY_TYPE_ODRK0,
    /* OARK0  TEE flash online authentication root key, delivered from MRK0/1,
        soc_tee_enable and Hash of TEE Root Public Key */
    KM_KLAD_KEY_TYPE_OARK0,
    /* ODRK1, REE flash online decryption root key, delivered from MRK1 */
    KM_KLAD_KEY_TYPE_ODRK1,
    /* MDRK0 */
    KM_KLAD_KEY_TYPE_MDRK0,
    /* MDRK1 */
    KM_KLAD_KEY_TYPE_MDRK1,
    /* MDRK2 */
    KM_KLAD_KEY_TYPE_MDRK2,
    /* MDRK3 */
    KM_KLAD_KEY_TYPE_MDRK3,

    KM_KLAD_KEY_TYPE_ABRK_REE,
    KM_KLAD_KEY_TYPE_ABRK_TEE,
    KM_KLAD_KEY_TYPE_RDRK_REE,
    KM_KLAD_KEY_TYPE_RDRK_TEE,
    KM_KLAD_KEY_TYPE_ERK_TEE,
    KM_KLAD_KEY_TYPE_ERK_REE
};
```

【成员】

<a name="table5200mcpsimp"></a>
<table><thead align="left"><tr id="row5205mcpsimp"><th class="cellrowborder" valign="top" width="56.00000000000001%" id="mcps1.1.3.1.1"><p id="p5207mcpsimp"><a name="p5207mcpsimp"></a><a name="p5207mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="44%" id="mcps1.1.3.1.2"><p id="p5209mcpsimp"><a name="p5209mcpsimp"></a><a name="p5209mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row5211mcpsimp"><td class="cellrowborder" valign="top" width="56.00000000000001%" headers="mcps1.1.3.1.1 "><p id="p5213mcpsimp"><a name="p5213mcpsimp"></a><a name="p5213mcpsimp"></a>rootkey_type</p>
</td>
<td class="cellrowborder" valign="top" width="44%" headers="mcps1.1.3.1.2 "><p id="p5215mcpsimp"><a name="p5215mcpsimp"></a><a name="p5215mcpsimp"></a>密钥派生使用的根密钥类型。</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_klad\_key\_secure\_config<a name="ZH-CN_TOPIC_0000001426104274"></a>

【描述】

密钥的安全属性配置。

【定义】

```
typedef struct {
    km_klad_sec key_sec; /* Secure key can only be used by TEE CPU and AIDSP locked cipher and hash channel */
    /* Only the cipher or hash channel which is locked by same CPU as keyladder can use this key,
    valid only for TEE CPU and AIDSP */
    td_bool master_only_enable;
    td_bool dest_buf_sec_support;     /* The destination buffer of target engine can be secure. */
    td_bool dest_buf_non_sec_support; /* The destination buffer of target engine can be non-secure. */
    td_bool src_buf_sec_support;      /* The source buffer of target engine can be secure. */
    td_bool src_buf_non_sec_support;  /* The source buffer of target engine can be non-secure. */
} km_klad_key_secure_config;
```

【成员】

<a name="table246mcpsimp"></a>
<table><thead align="left"><tr id="row251mcpsimp"><th class="cellrowborder" valign="top" width="32.34%" id="mcps1.1.3.1.1"><p id="p253mcpsimp"><a name="p253mcpsimp"></a><a name="p253mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="67.66%" id="mcps1.1.3.1.2"><p id="p255mcpsimp"><a name="p255mcpsimp"></a><a name="p255mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row257mcpsimp"><td class="cellrowborder" valign="top" width="32.34%" headers="mcps1.1.3.1.1 "><p id="p259mcpsimp"><a name="p259mcpsimp"></a><a name="p259mcpsimp"></a>key_sec</p>
</td>
<td class="cellrowborder" valign="top" width="67.66%" headers="mcps1.1.3.1.2 "><p id="p261mcpsimp"><a name="p261mcpsimp"></a><a name="p261mcpsimp"></a>安全密钥，只能用于 S 核和 AIDSP 锁定的 SYMC 和 HASH 通道。</p>
</td>
</tr>
<tr id="row262mcpsimp"><td class="cellrowborder" valign="top" width="32.34%" headers="mcps1.1.3.1.1 "><p id="p264mcpsimp"><a name="p264mcpsimp"></a><a name="p264mcpsimp"></a>master_only_enable</p>
</td>
<td class="cellrowborder" valign="top" width="67.66%" headers="mcps1.1.3.1.2 "><p id="p266mcpsimp"><a name="p266mcpsimp"></a><a name="p266mcpsimp"></a>只有锁定 SYMC 或 HASH 通道的核或模块类型与创建 KLAD 句柄一致时，才可以使用该密钥，S 核和 AIDSP 创建的 KLAD 派生的密钥会对该属性进行判断。</p>
</td>
</tr>
<tr id="row267mcpsimp"><td class="cellrowborder" valign="top" width="32.34%" headers="mcps1.1.3.1.1 "><p id="p269mcpsimp"><a name="p269mcpsimp"></a><a name="p269mcpsimp"></a>dest_buf_sec_support</p>
</td>
<td class="cellrowborder" valign="top" width="67.66%" headers="mcps1.1.3.1.2 "><p id="p271mcpsimp"><a name="p271mcpsimp"></a><a name="p271mcpsimp"></a>密钥加/解密出的数据可以放在安全缓冲区。</p>
</td>
</tr>
<tr id="row272mcpsimp"><td class="cellrowborder" valign="top" width="32.34%" headers="mcps1.1.3.1.1 "><p id="p274mcpsimp"><a name="p274mcpsimp"></a><a name="p274mcpsimp"></a>dest_buf_non_sec_support</p>
</td>
<td class="cellrowborder" valign="top" width="67.66%" headers="mcps1.1.3.1.2 "><p id="p276mcpsimp"><a name="p276mcpsimp"></a><a name="p276mcpsimp"></a>密钥加/解密出的数据可以放在非安全缓冲区。</p>
</td>
</tr>
<tr id="row277mcpsimp"><td class="cellrowborder" valign="top" width="32.34%" headers="mcps1.1.3.1.1 "><p id="p279mcpsimp"><a name="p279mcpsimp"></a><a name="p279mcpsimp"></a>src_buf_sec_support</p>
</td>
<td class="cellrowborder" valign="top" width="67.66%" headers="mcps1.1.3.1.2 "><p id="p281mcpsimp"><a name="p281mcpsimp"></a><a name="p281mcpsimp"></a>密钥要加/解密的原始数据可以放在安全缓冲区。</p>
</td>
</tr>
<tr id="row282mcpsimp"><td class="cellrowborder" valign="top" width="32.34%" headers="mcps1.1.3.1.1 "><p id="p284mcpsimp"><a name="p284mcpsimp"></a><a name="p284mcpsimp"></a>src_buf_non_sec_support</p>
</td>
<td class="cellrowborder" valign="top" width="67.66%" headers="mcps1.1.3.1.2 "><p id="p286mcpsimp"><a name="p286mcpsimp"></a><a name="p286mcpsimp"></a>密钥要加/解密的原始数据可以放在非安全缓冲区。</p>
</td>
</tr>
</tbody>
</table>

【注意】

-   master\_only\_enable参数在Hi3516CV610及Hi3511CV100上配置无效，无需关注。
-   tee环境下，密钥加解密出的数据或者密钥要加解密的数据放在安全缓冲区。
-   ree环境下，密钥加解密出的数据或者密钥要加解密的数据放在非安全缓冲区。

### km\_klad\_key\_config<a name="ZH-CN_TOPIC_0000001475824277"></a>

【描述】

密钥属性配置。

【定义】

```
typedef struct {
    km_crypto_alg engine; /* The content key can be used for which algorithm of the crypto engine. */
    td_bool decrypt_support;  /* The content key can be used for decrypting. */
    td_bool encrypt_support;  /* The content key can be used for encrypting. */
} km_klad_key_config;
```

【成员】

<a name="table6603mcpsimp"></a>
<table><thead align="left"><tr id="row6608mcpsimp"><th class="cellrowborder" valign="top" width="35%" id="mcps1.1.3.1.1"><p id="p6610mcpsimp"><a name="p6610mcpsimp"></a><a name="p6610mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="65%" id="mcps1.1.3.1.2"><p id="p6612mcpsimp"><a name="p6612mcpsimp"></a><a name="p6612mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row6614mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p6616mcpsimp"><a name="p6616mcpsimp"></a><a name="p6616mcpsimp"></a>engine</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p6618mcpsimp"><a name="p6618mcpsimp"></a><a name="p6618mcpsimp"></a>指定密钥可用于的模块和算法类型。</p>
</td>
</tr>
<tr id="row6619mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p6621mcpsimp"><a name="p6621mcpsimp"></a><a name="p6621mcpsimp"></a>decrypt_support</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p6623mcpsimp"><a name="p6623mcpsimp"></a><a name="p6623mcpsimp"></a>指定密钥是否可用于解密。</p>
</td>
</tr>
<tr id="row6624mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p6626mcpsimp"><a name="p6626mcpsimp"></a><a name="p6626mcpsimp"></a>encrypt_support</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p6628mcpsimp"><a name="p6628mcpsimp"></a><a name="p6628mcpsimp"></a>指定密钥是否可用于加密。</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_klad\_attr<a name="ZH-CN_TOPIC_0000001476063757"></a>

【描述】

KLAD句柄属性。

【定义】

```
typedef struct {
    km_klad_config klad_cfg;          /* The keyladder configuration, valid for hardware key. */
    km_klad_key_config key_cfg;       /* The content key configuration. */
    km_klad_key_secure_config key_sec_cfg; /* The content key security configuration. */
    td_u32 rkp_sw_cfg;   /* The software configuration for NPU */
} km_klad_attr;
```

【成员】

<a name="table1017mcpsimp"></a>
<table><thead align="left"><tr id="row1022mcpsimp"><th class="cellrowborder" valign="top" width="35%" id="mcps1.1.3.1.1"><p id="p1024mcpsimp"><a name="p1024mcpsimp"></a><a name="p1024mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="65%" id="mcps1.1.3.1.2"><p id="p1026mcpsimp"><a name="p1026mcpsimp"></a><a name="p1026mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1028mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p1030mcpsimp"><a name="p1030mcpsimp"></a><a name="p1030mcpsimp"></a>klad_cfg</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p1032mcpsimp"><a name="p1032mcpsimp"></a><a name="p1032mcpsimp"></a>KLAD 根密钥配置，使用硬件 key 时将会判断该属性。</p>
</td>
</tr>
<tr id="row1033mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p1035mcpsimp"><a name="p1035mcpsimp"></a><a name="p1035mcpsimp"></a>key_cfg</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p1037mcpsimp"><a name="p1037mcpsimp"></a><a name="p1037mcpsimp"></a>密钥属性配置。</p>
</td>
</tr>
<tr id="row1038mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p1040mcpsimp"><a name="p1040mcpsimp"></a><a name="p1040mcpsimp"></a>key_sec_cfg</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p1042mcpsimp"><a name="p1042mcpsimp"></a><a name="p1042mcpsimp"></a>密钥安全属性配置。</p>
</td>
</tr>
<tr id="row1596031510518"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p996151515511"><a name="p996151515511"></a><a name="p996151515511"></a>rkp_sw_cfg</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p3961181595111"><a name="p3961181595111"></a><a name="p3961181595111"></a>NPU软件配置。</p>
</td>
</tr>
</tbody>
</table>

【注意】

在set\_clear\_key明文密钥属性配置中HMAC类型选择256或SM3时，key\_cfg中engine属性配置无效。

### km\_klad\_session\_key<a name="ZH-CN_TOPIC_0000001425627410"></a>

【描述】

多级密钥属性配置。

【定义】

```
typedef struct {
    km_klad_level level;              /* the level of session key. */
    km_klad_alg_type alg;             /* the algorithm used to derive session key. */
    td_u32 key_size;                      /* the size of session key, should be 16. */
    td_u8 *key;   /* the session key. */
} km_klad_session_key;
```

【成员】

<a name="table923mcpsimp"></a>
<table><thead align="left"><tr id="row928mcpsimp"><th class="cellrowborder" valign="top" width="35%" id="mcps1.1.3.1.1"><p id="p930mcpsimp"><a name="p930mcpsimp"></a><a name="p930mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="65%" id="mcps1.1.3.1.2"><p id="p932mcpsimp"><a name="p932mcpsimp"></a><a name="p932mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row934mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p936mcpsimp"><a name="p936mcpsimp"></a><a name="p936mcpsimp"></a>level</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p938mcpsimp"><a name="p938mcpsimp"></a><a name="p938mcpsimp"></a>密钥层级。</p>
</td>
</tr>
<tr id="row939mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p941mcpsimp"><a name="p941mcpsimp"></a><a name="p941mcpsimp"></a>alg</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p943mcpsimp"><a name="p943mcpsimp"></a><a name="p943mcpsimp"></a>密钥派生使用的算法。</p>
</td>
</tr>
<tr id="row944mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p946mcpsimp"><a name="p946mcpsimp"></a><a name="p946mcpsimp"></a>key_size</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p948mcpsimp"><a name="p948mcpsimp"></a><a name="p948mcpsimp"></a>多级密钥的长度，应该为16字节。</p>
</td>
</tr>
<tr id="row949mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p951mcpsimp"><a name="p951mcpsimp"></a><a name="p951mcpsimp"></a>key</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p953mcpsimp"><a name="p953mcpsimp"></a><a name="p953mcpsimp"></a>多级密钥数据内容，当前 KLAD 仅支持两级密钥。</p>
</td>
</tr>
</tbody>
</table>

【注意】

无。

### km\_klad\_content\_key<a name="ZH-CN_TOPIC_0000001425787382"></a>

【描述】

密文密钥属性配置。

【定义】

```
typedef struct {
    km_klad_alg_type alg;             /* The algorithm of the content key. */
    td_u32 key_size;                      /* The size of content key, should be 16 or 32. */
    td_u8 *key;                           /* The content key. */
    km_klad_key_parity key_parity;    /* Odd or even key flag. */
} km_klad_content_key;
```

【成员】

<a name="table973mcpsimp"></a>
<table><thead align="left"><tr id="row978mcpsimp"><th class="cellrowborder" valign="top" width="35%" id="mcps1.1.3.1.1"><p id="p980mcpsimp"><a name="p980mcpsimp"></a><a name="p980mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="65%" id="mcps1.1.3.1.2"><p id="p982mcpsimp"><a name="p982mcpsimp"></a><a name="p982mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row984mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p986mcpsimp"><a name="p986mcpsimp"></a><a name="p986mcpsimp"></a>alg</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p988mcpsimp"><a name="p988mcpsimp"></a><a name="p988mcpsimp"></a>指定密钥派生使用的算法。</p>
</td>
</tr>
<tr id="row989mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p991mcpsimp"><a name="p991mcpsimp"></a><a name="p991mcpsimp"></a>key_size</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p993mcpsimp"><a name="p993mcpsimp"></a><a name="p993mcpsimp"></a>指定密钥大小，只能为16或32字节。</p>
</td>
</tr>
<tr id="row994mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p996mcpsimp"><a name="p996mcpsimp"></a><a name="p996mcpsimp"></a>key</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p998mcpsimp"><a name="p998mcpsimp"></a><a name="p998mcpsimp"></a>密文密钥数据内容。</p>
</td>
</tr>
<tr id="row999mcpsimp"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p1001mcpsimp"><a name="p1001mcpsimp"></a><a name="p1001mcpsimp"></a>key_parity</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p1003mcpsimp"><a name="p1003mcpsimp"></a><a name="p1003mcpsimp"></a>密钥奇偶属性配置。</p>
</td>
</tr>
</tbody>
</table>

【注意】

当前只支持使用偶密钥。

### km\_klad\_clear\_key<a name="ZH-CN_TOPIC_0000001425944990"></a>

【描述】

明文密钥属性配置。

【定义】

```
typedef struct {
    km_klad_hmac_type hmac_type;      /* hmac type, only send hmac key need to config. */
    td_u32 key_size;                      /* The size of content key, 16, 24 or 32 for cipher, not more than block size for HMAC. */
    td_u8 *key;                           /* The content key. */
    km_klad_key_parity key_parity;    /* Odd or even key flag. */
} km_klad_clear_key;
```

【成员】

<a name="table2701mcpsimp"></a>
<table><thead align="left"><tr id="row2706mcpsimp"><th class="cellrowborder" valign="top" width="32.51%" id="mcps1.1.3.1.1"><p id="p2708mcpsimp"><a name="p2708mcpsimp"></a><a name="p2708mcpsimp"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="67.49000000000001%" id="mcps1.1.3.1.2"><p id="p2710mcpsimp"><a name="p2710mcpsimp"></a><a name="p2710mcpsimp"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row2712mcpsimp"><td class="cellrowborder" valign="top" width="32.51%" headers="mcps1.1.3.1.1 "><p id="p2714mcpsimp"><a name="p2714mcpsimp"></a><a name="p2714mcpsimp"></a>hmac_type</p>
</td>
<td class="cellrowborder" valign="top" width="67.49000000000001%" headers="mcps1.1.3.1.2 "><p id="p2716mcpsimp"><a name="p2716mcpsimp"></a><a name="p2716mcpsimp"></a>HMAC 类型，只有给 HMAC模块 送密钥时才需指定。</p>
</td>
</tr>
<tr id="row2717mcpsimp"><td class="cellrowborder" valign="top" width="32.51%" headers="mcps1.1.3.1.1 "><p id="p2719mcpsimp"><a name="p2719mcpsimp"></a><a name="p2719mcpsimp"></a>key_size</p>
</td>
<td class="cellrowborder" valign="top" width="67.49000000000001%" headers="mcps1.1.3.1.2 "><p id="p2721mcpsimp"><a name="p2721mcpsimp"></a><a name="p2721mcpsimp"></a>明文密钥长度，对于 SYMC 模块只能为16、24或32字节，对于 HMAC 模块，则不应该大于对应 HMAC 类型的块大小。</p>
</td>
</tr>
<tr id="row2722mcpsimp"><td class="cellrowborder" valign="top" width="32.51%" headers="mcps1.1.3.1.1 "><p id="p2724mcpsimp"><a name="p2724mcpsimp"></a><a name="p2724mcpsimp"></a>key</p>
</td>
<td class="cellrowborder" valign="top" width="67.49000000000001%" headers="mcps1.1.3.1.2 "><p id="p2726mcpsimp"><a name="p2726mcpsimp"></a><a name="p2726mcpsimp"></a>明文密钥数据内容。</p>
</td>
</tr>
<tr id="row2727mcpsimp"><td class="cellrowborder" valign="top" width="32.51%" headers="mcps1.1.3.1.1 "><p id="p2729mcpsimp"><a name="p2729mcpsimp"></a><a name="p2729mcpsimp"></a>key_parity</p>
</td>
<td class="cellrowborder" valign="top" width="67.49000000000001%" headers="mcps1.1.3.1.2 "><p id="p2731mcpsimp"><a name="p2731mcpsimp"></a><a name="p2731mcpsimp"></a>密钥奇偶属性配置。</p>
</td>
</tr>
</tbody>
</table>

【注意】

当前只支持使用偶密钥。

### crypto\_kdf\_hard\_alg<a name="ZH-CN_TOPIC_0000001802957616"></a>

【描述】

KDF硬件派生算法

【定义】

```
typedef enum {
    CRYPTO_KDF_HARD_ALG_SHA256 = 0,
    CRYPTO_KDF_HARD_ALG_SM3,
    CRYPTO_KDF_HARD_ALG_MAX
} crypto_kdf_hard_alg;
```

【成员】

<a name="table2371103919555"></a>
<table><thead align="left"><tr id="row14372193919550"><th class="cellrowborder" valign="top" width="35%" id="mcps1.1.3.1.1"><p id="p193721039165513"><a name="p193721039165513"></a><a name="p193721039165513"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="65%" id="mcps1.1.3.1.2"><p id="p123722393552"><a name="p123722393552"></a><a name="p123722393552"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row137203935514"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p12372153995518"><a name="p12372153995518"></a><a name="p12372153995518"></a>CRYPTO_KDF_HARD_ALG_SHA256</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p11372339145513"><a name="p11372339145513"></a><a name="p11372339145513"></a>基于SHA256哈希算法进行KDF派生</p>
</td>
</tr>
<tr id="row53722039205519"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p337253955510"><a name="p337253955510"></a><a name="p337253955510"></a>CRYPTO_KDF_HARD_ALG_SM3</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p637219395554"><a name="p637219395554"></a><a name="p637219395554"></a>基于SM3哈希算法进行KDF派生</p>
</td>
</tr>
<tr id="row23724397559"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p1837214395558"><a name="p1837214395558"></a><a name="p1837214395558"></a>CRYPTO_KDF_HARD_ALG_MAX</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p13372153995514"><a name="p13372153995514"></a><a name="p13372153995514"></a>枚举边界值</p>
</td>
</tr>
</tbody>
</table>

【注意】

无

### crypto\_klad\_key\_size<a name="ZH-CN_TOPIC_0000001849836405"></a>

【描述】

KDF硬件派生密钥长度

【定义】

```
typedef enum {
    CRYPTO_KLAD_KEY_SIZE_128BIT,
    CRYPTO_KLAD_KEY_SIZE_192BIT,
    CRYPTO_KLAD_KEY_SIZE_256BIT,
} crypto_klad_key_size;
```

【成员】

<a name="table175921425135918"></a>
<table><thead align="left"><tr id="row95921525125919"><th class="cellrowborder" valign="top" width="35%" id="mcps1.1.3.1.1"><p id="p135921525125914"><a name="p135921525125914"></a><a name="p135921525125914"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="65%" id="mcps1.1.3.1.2"><p id="p45923253594"><a name="p45923253594"></a><a name="p45923253594"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row85921225185915"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p4592112518597"><a name="p4592112518597"></a><a name="p4592112518597"></a>CRYPTO_KLAD_KEY_SIZE_128BIT</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p1959262515592"><a name="p1959262515592"></a><a name="p1959262515592"></a>长度为128bit</p>
</td>
</tr>
<tr id="row15592625135913"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p17592142525916"><a name="p17592142525916"></a><a name="p17592142525916"></a>CRYPTO_KLAD_KEY_SIZE_192BIT</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p659372513599"><a name="p659372513599"></a><a name="p659372513599"></a>长度为192bit</p>
</td>
</tr>
<tr id="row95931125135915"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p159314253596"><a name="p159314253596"></a><a name="p159314253596"></a>CRYPTO_KLAD_KEY_SIZE_256BIT</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p1559332517591"><a name="p1559332517591"></a><a name="p1559332517591"></a>长度为256bit</p>
</td>
</tr>
</tbody>
</table>

【注意】

无

### km\_klad\_effective\_key<a name="ZH-CN_TOPIC_0000001796952908"></a>

【描述】

硬件密钥属性配置。

【定义】

```
typedef struct {
    crypto_kdf_hard_alg kdf_hard_alg;
    td_bool key_parity;
    crypto_klad_key_size key_size;
    td_u8 *salt;
    td_u32 salt_length;
    td_bool oneway;
} km_klad_effective_key;
```

【成员】

<a name="table13265026193710"></a>
<table><thead align="left"><tr id="row10266192643712"><th class="cellrowborder" valign="top" width="35%" id="mcps1.1.3.1.1"><p id="p52662264376"><a name="p52662264376"></a><a name="p52662264376"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="65%" id="mcps1.1.3.1.2"><p id="p16266112683710"><a name="p16266112683710"></a><a name="p16266112683710"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row326618263376"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p59432052194011"><a name="p59432052194011"></a><a name="p59432052194011"></a>kdf_hard_alg</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p152661266379"><a name="p152661266379"></a><a name="p152661266379"></a>KDF硬件派生算法</p>
</td>
</tr>
<tr id="row4266152663716"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p18500758124018"><a name="p18500758124018"></a><a name="p18500758124018"></a>key_parity</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p18266182614373"><a name="p18266182614373"></a><a name="p18266182614373"></a>密钥奇偶属性配置</p>
</td>
</tr>
<tr id="row1113614289446"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p1013622834412"><a name="p1013622834412"></a><a name="p1013622834412"></a>key_size</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p31361128184418"><a name="p31361128184418"></a><a name="p31361128184418"></a>指定密钥大小</p>
</td>
</tr>
<tr id="row2266172653713"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p9897131554112"><a name="p9897131554112"></a><a name="p9897131554112"></a>salt</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p192664265370"><a name="p192664265370"></a><a name="p192664265370"></a>盐值</p>
</td>
</tr>
<tr id="row926616261370"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p7668142594113"><a name="p7668142594113"></a><a name="p7668142594113"></a>salt_length</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p13266182619372"><a name="p13266182619372"></a><a name="p13266182619372"></a>盐值长度</p>
</td>
</tr>
<tr id="row2011613064119"><td class="cellrowborder" valign="top" width="35%" headers="mcps1.1.3.1.1 "><p id="p611663013418"><a name="p611663013418"></a><a name="p611663013418"></a>oneway</p>
</td>
<td class="cellrowborder" valign="top" width="65%" headers="mcps1.1.3.1.2 "><p id="p7116330174119"><a name="p7116330174119"></a><a name="p7116330174119"></a>ONEWAY寄存器配置</p>
</td>
</tr>
</tbody>
</table>

【注意】

effective key的盐值长度固定为28字节。

## OTP<a name="ZH-CN_TOPIC_0000001475943989"></a>

无。

# 错误码<a name="ZH-CN_TOPIC_0000001476143713"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>本章描述了CIPHER DRIVER、KM DRIVER、OTP DRIVER的错误码，便于开发人员理解与定位所发生的错误。

-   **[错误码结构与说明](#ZH-CN_TOPIC_0000001427583904)**  

## 错误码结构与说明<a name="ZH-CN_TOPIC_0000001427583904"></a>

Cipher驱动返回值通常有成功和失败两种类型，如[表1](#table43725474449)所示。

**表 1**  Cipher驱动返回值

<a name="table43725474449"></a>
<table><thead align="left"><tr id="row1148544724414"><th class="cellrowborder" valign="top" width="48.480000000000004%" id="mcps1.2.3.1.1"><p id="p3485194715441"><a name="p3485194715441"></a><a name="p3485194715441"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="51.519999999999996%" id="mcps1.2.3.1.2"><p id="p5485104710448"><a name="p5485104710448"></a><a name="p5485104710448"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1048513477440"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.2.3.1.1 "><p id="p74852477442"><a name="p74852477442"></a><a name="p74852477442"></a>CRYPTO_SUCCESS</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.3.1.2 "><p id="p104851947134411"><a name="p104851947134411"></a><a name="p104851947134411"></a>0</p>
</td>
</tr>
<tr id="row144851047204413"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.2.3.1.1 "><p id="p34854472441"><a name="p34854472441"></a><a name="p34854472441"></a>CRYPTO_FAILURE</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.2.3.1.2 "><p id="p74852474441"><a name="p74852474441"></a><a name="p74852474441"></a>0xFFFFFFFF（Hi3516CV610、Hi3511CV100为-1）</p>
</td>
</tr>
</tbody>
</table>

为了通过错误码更加清晰的标识错误发生的具体信息，采用了层级结构的信息拼接。其结构为：

Env\(4 bits\) | Layer\(4 bits\) | Modules\(4 bits\) | Reserved\(12 bits\) | Error Code\(8 bits\)

-   **[ENV](#ZH-CN_TOPIC_0000001427586080)**  

-   **[LAYER](#ZH-CN_TOPIC_0000001427746020)**  

-   **[MODULE](#ZH-CN_TOPIC_0000001478062901)**  

-   **[错误类型](#ZH-CN_TOPIC_0000001478182605)**  

### ENV<a name="ZH-CN_TOPIC_0000001427586080"></a>

【描述】

错误码发生的操作系统环境。

【定义】

```
#define ERROR_ENV_LINUX         0x1
#define ERROR_ENV_ITRUSTEE      0x2
#define ERROR_ENV_OPTEE         0x3
#define ERROR_ENV_LITEOS        0x4
#define ERROR_ENV_SELITEOS      0x5
#define ERROR_ENV_NOOS          0x6
#define ERROR_ENV_FREERTOS      0x7
#define ERROR_ENV_ALIOS         0x8
```

【成员】

<a name="table43725474449"></a>
<table><thead align="left"><tr id="row1148544724414"><th class="cellrowborder" valign="top" width="48.480000000000004%" id="mcps1.1.3.1.1"><p id="p3485194715441"><a name="p3485194715441"></a><a name="p3485194715441"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="51.519999999999996%" id="mcps1.1.3.1.2"><p id="p5485104710448"><a name="p5485104710448"></a><a name="p5485104710448"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1048513477440"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p74852477442"><a name="p74852477442"></a><a name="p74852477442"></a>ERROR_ENV_LINUX</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p104851947134411"><a name="p104851947134411"></a><a name="p104851947134411"></a>LINUX</p>
</td>
</tr>
<tr id="row144851047204413"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p34854472441"><a name="p34854472441"></a><a name="p34854472441"></a>ERROR_ENV_ITRUSTEE</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p74852474441"><a name="p74852474441"></a><a name="p74852474441"></a>ITRUSTEE</p>
</td>
</tr>
<tr id="row1250571717145"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p18506151713146"><a name="p18506151713146"></a><a name="p18506151713146"></a>ERROR_ENV_OPTEE</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p050691718143"><a name="p050691718143"></a><a name="p050691718143"></a>OPTEE</p>
</td>
</tr>
<tr id="row134152211413"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p747223143"><a name="p747223143"></a><a name="p747223143"></a>ERROR_ENV_LITEOS</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p10492211143"><a name="p10492211143"></a><a name="p10492211143"></a>LITEOS</p>
</td>
</tr>
<tr id="row9458123517144"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p184582035161419"><a name="p184582035161419"></a><a name="p184582035161419"></a>ERROR_ENV_SELITEOS</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p145811354148"><a name="p145811354148"></a><a name="p145811354148"></a>SELITEOS</p>
</td>
</tr>
<tr id="row11207121216433"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p810641114432"><a name="p810641114432"></a><a name="p810641114432"></a>ERROR_ENV_NOOS</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p161060116432"><a name="p161060116432"></a><a name="p161060116432"></a>无OS环境</p>
</td>
</tr>
<tr id="row109822132811"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p15109360555"><a name="p15109360555"></a><a name="p15109360555"></a>ERROR_ENV_FREERTOS</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p1010956175511"><a name="p1010956175511"></a><a name="p1010956175511"></a>FREERTOS</p>
</td>
</tr>
<tr id="row7939121810810"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p3990427555"><a name="p3990427555"></a><a name="p3990427555"></a>ERROR_ENV_ALIOS</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p1499942155514"><a name="p1499942155514"></a><a name="p1499942155514"></a>ALIOS</p>
</td>
</tr>
</tbody>
</table>

【注意】

Hi3519DV500不支持ERROR\_ENV\_FREERTOS和ERROR\_ENV\_ALIOS。

### LAYER<a name="ZH-CN_TOPIC_0000001427746020"></a>

【描述】

错误码发生的代码层级。

【定义】

```
enum {
    ERROR_LAYER_UAPI = 0x1,
    ERROR_LAYER_DISPATCH,
    ERROR_LAYER_KAPI,
    ERROR_LAYER_DRV,
    ERROR_LAYER_HAL,
};
```

【成员】

<a name="table43725474449"></a>
<table><thead align="left"><tr id="row1148544724414"><th class="cellrowborder" valign="top" width="48.480000000000004%" id="mcps1.1.3.1.1"><p id="p3485194715441"><a name="p3485194715441"></a><a name="p3485194715441"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="51.519999999999996%" id="mcps1.1.3.1.2"><p id="p5485104710448"><a name="p5485104710448"></a><a name="p5485104710448"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1048513477440"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p161921743162711"><a name="p161921743162711"></a><a name="p161921743162711"></a>ERROR_LAYER_UAPI</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p104851947134411"><a name="p104851947134411"></a><a name="p104851947134411"></a>用户接口层</p>
</td>
</tr>
<tr id="row144851047204413"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p34854472441"><a name="p34854472441"></a><a name="p34854472441"></a>ERROR_LAYER_DISPATCH</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p74852474441"><a name="p74852474441"></a><a name="p74852474441"></a>指令分发层</p>
</td>
</tr>
<tr id="row1250571717145"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p2018045316279"><a name="p2018045316279"></a><a name="p2018045316279"></a>ERROR_LAYER_KAPI</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p050691718143"><a name="p050691718143"></a><a name="p050691718143"></a>内核接口层</p>
</td>
</tr>
<tr id="row134152211413"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p8859257162719"><a name="p8859257162719"></a><a name="p8859257162719"></a>ERROR_LAYER_DRV</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p10492211143"><a name="p10492211143"></a><a name="p10492211143"></a>驱动逻辑层</p>
</td>
</tr>
<tr id="row9458123517144"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p1536012216287"><a name="p1536012216287"></a><a name="p1536012216287"></a>ERROR_LAYER_HAL</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p145811354148"><a name="p145811354148"></a><a name="p145811354148"></a>硬件适配层</p>
</td>
</tr>
</tbody>
</table>

【注意】

无

### MODULE<a name="ZH-CN_TOPIC_0000001478062901"></a>

【描述】

错误码发生的CIPHER模块。

【定义】

```
enum {
    ERROR_MODULE_SYMC = 0x1,
    ERROR_MODULE_HASH,
    ERROR_MODULE_PKE,
    ERROR_MODULE_TRNG,
    ERROR_MODULE_KM,
    ERROR_MODULE_OTP,
    ERROR_MODULE_OTHER
};
```

【成员】

<a name="table43725474449"></a>
<table><thead align="left"><tr id="row1148544724414"><th class="cellrowborder" valign="top" width="48.480000000000004%" id="mcps1.1.3.1.1"><p id="p3485194715441"><a name="p3485194715441"></a><a name="p3485194715441"></a>成员名称</p>
</th>
<th class="cellrowborder" valign="top" width="51.519999999999996%" id="mcps1.1.3.1.2"><p id="p5485104710448"><a name="p5485104710448"></a><a name="p5485104710448"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row1048513477440"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p1253144319371"><a name="p1253144319371"></a><a name="p1253144319371"></a>ERROR_MODULE_SYMC</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p104851947134411"><a name="p104851947134411"></a><a name="p104851947134411"></a>对称加解密模块</p>
</td>
</tr>
<tr id="row144851047204413"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p19147144714377"><a name="p19147144714377"></a><a name="p19147144714377"></a>ERROR_MODULE_HASH</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p74852474441"><a name="p74852474441"></a><a name="p74852474441"></a>摘要算法模块</p>
</td>
</tr>
<tr id="row1250571717145"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p18386115410374"><a name="p18386115410374"></a><a name="p18386115410374"></a>ERROR_MODULE_PKE</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p050691718143"><a name="p050691718143"></a><a name="p050691718143"></a>非对称加解密模块</p>
</td>
</tr>
<tr id="row134152211413"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p8859257162719"><a name="p8859257162719"></a><a name="p8859257162719"></a>ERROR_MODULE_TRNG</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p10492211143"><a name="p10492211143"></a><a name="p10492211143"></a>随机数模块</p>
</td>
</tr>
<tr id="row387814461016"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p1187819461004"><a name="p1187819461004"></a><a name="p1187819461004"></a>ERROR_MODULE_KM</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p587864619010"><a name="p587864619010"></a><a name="p587864619010"></a>密钥管理模块</p>
</td>
</tr>
<tr id="row155017161319"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p75015160115"><a name="p75015160115"></a><a name="p75015160115"></a>ERROR_MODULE_OTP</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p105110161415"><a name="p105110161415"></a><a name="p105110161415"></a>OTP 模块</p>
</td>
</tr>
<tr id="row9458123517144"><td class="cellrowborder" valign="top" width="48.480000000000004%" headers="mcps1.1.3.1.1 "><p id="p16388435388"><a name="p16388435388"></a><a name="p16388435388"></a>ERROR_MODULE_OTHER</p>
</td>
<td class="cellrowborder" valign="top" width="51.519999999999996%" headers="mcps1.1.3.1.2 "><p id="p145811354148"><a name="p145811354148"></a><a name="p145811354148"></a>其他模块</p>
</td>
</tr>
</tbody>
</table>

【注意】

无

### 错误类型<a name="ZH-CN_TOPIC_0000001478182605"></a>

【描述】

错误码发生的具体错误类型。

【定义】

```
/* Common Error Code. 0x01 ~ 0x3F. */
    ERROR_INVALID_PARAM = 0x1,      /* return when the input param's value is not in the valid range. */
    ERROR_PARAM_IS_NULL,            /* return when the input param is NULL and required not NULL. */
    ERROR_NOT_INIT,                 /* return when call other functions before call init function. */
    ERROR_UNSUPPORT,                /* return when some configuration is unsupport. */
    ERROR_UNEXPECTED,               /* return when unexpected error occurs. */
    ERROR_TRY_TIMES,                /* return when the number of try attempts failed. */
    ERROR_CHN_BUSY,                 /* return when try to create one channel but all channels are busy. */
    ERROR_CTX_CLOSED,               /* return when using one ctx to do something but has been closed. */
    ERROR_NOT_SET_CONFIG,           /* return when not set_config but need for symc. */
    ERROR_NOT_ATTACHED,             /* return when not attach but need for symc. */
    ERROR_NOT_SET_SESSION_KEY,      /* return when not set_session_key but need for klad. */
    ERROR_NOT_MAC_START,            /* return when not mac_start but need for symc. */
    ERROR_INVALID_HANDLE,           /* return when pass one invalid handle. */
    ERROR_GET_PHYS_ADDR,            /* return when transfer from virt_addr to phys_addr failed. */
    ERROR_SYMC_LEN_NOT_ALIGNED,     /* return when length isn't aligned to 16-Byte except CTR/CCM/GCM.  */
    ERROR_SYMC_ADDR_NOT_ALIGNED,    /* return when the phys_addr writing to register is not aligned to 4-Byte. */
    ERROR_PKE_RSA_SAME_DATA,        /* return when rsa exp_mod, the input is equal to output. */
    ERROR_PKE_RSA_CRYPTO_V15_CHECK, /* return when rsa crypto v15 padding check failed. */
    ERROR_PKE_RSA_CRYPTO_OAEP_CHECK,    /* return when rsa crypto oaep padding check failed. */
    ERROR_PKE_RSA_VERIFY_V15_CHECK,     /* return when rsa verify v15 padding check failed. */
    ERROR_PKE_RSA_VERIFY_PSS_CHECK,     /* return when rsa verify pss padding check failed. */
    ERROR_PKE_RSA_GEN_KEY,          /* return when rsa generate key failed. */
    ERROR_PKE_SM2_DECRYPT,          /* return when sm2 decrypt failed. */
    ERROR_ECDSA_SIGN_R_IS_ZERO,     /* return when ecdsa sign, the sig_r is zero. */
    ERROR_ECDSA_SIGN_S_IS_ZERO,     /* return when ecdsa sign, the sig_s is zero. */
    ERROR_PKE_ECDSA_VERIFY_CHECK,   /* return when ecdsa verify check failed. */
    ERROR_OTP_ADDR_NOT_ALIGNED,     /* return when otp address is not aligned to 4. */
    ERROR_HASH_ADDR_NOT_ALIGNED,    /* return when hash data's address is not aligned */

    ERROR_HASH_LEN_NOT_ALIGNED,     /* return when hash length is not aligned to block size. */
    ERROR_PKE_SM2_T_IS_ZERO,          /* return when sm2 encrypt or decrypt kdf out is zero. */
    /* Outer's Error Code. 0x40 ~ 0x5F. */
    ERROR_MEMCPY_S      = 0x40,     /* return when call memcpy_s failed. */
    ERROR_MALLOC,                   /* return when call xxx_malloc failed. */
    ERROR_MUTEX_INIT,               /* return when call xxx_mutex_init failed. */
    ERROR_MUTEX_LOCK,               /* return when call xxx_lock failed. */
    /* Specific Error Code for UAPI. 0x60 ~ 0x6F. */
    ERROR_DEV_OPEN_FAILED,          /* return when open dev failed. */
    ERROR_COUNT_OVERFLOW,           /* return when call init too many times. */
    /* Specific Error Code for Dispatch. 0x70 ~ 0x7F. */
    ERROR_CMD_DISMATCH  = 0x70,     /* return when cmd is dismatched. */
    ERROR_COPY_FROM_USER,           /* return when call copy_from_user failed. */
    ERROR_COPY_TO_USER,             /* return when call copy_to_user failed. */
    ERROR_MEM_HANDLE_GET,           /* return when parse user's mem handle to kernel's mem handle failed. */
    ERROR_GET_OWNER,                /* return when call crypto_get_owner failed. */

    /* Specific Error Code for KAPI. 0x80 ~ 0x8F. */
    ERROR_PROCESS_NOT_INIT = 0x80,  /* return when one process not call kapi_xxx_init first. */
    ERROR_MAX_PROCESS,              /* return when process's num is over the limit. */
    ERROR_MEMORY_ACCESS,            /* return when access the memory that does not belong to itself.  */
    ERROR_INVALID_PROCESS,          /* return when the process accesses resources of other processes. */
    /* Specific Error Code for DRV. 0x90 ~ 0x9F. */

    /* Specific Error Code for HAL. 0xA0 ~ 0xAF. */
    ERROR_HASH_LOGIC    = 0xA0,     /* return when hash logic's error occurs. */
    ERROR_PKE_LOGIC,                /* return when pke logic's error occurs. */
    ERROR_INVALID_CPU_TYPE,         /* return when logic get the invalid cpu type. */
    ERROR_INVALID_REGISTER_VALUE,   /* return when value in register is invalid. */
    ERROR_INVALID_PHYS_ADDR,        /* return when phys_addr is invalid. */
    ERROR_OTP_PERMISSION,           /* return when otp access is forbidden. */
    ERROR_KM_LOGIC,                 /* return when km logic's error occurs. */
    ERROR_KM_KL_LOGIC,              /* return when km HKL logic's error occurs. */
    ERROR_KM_KC_LOGIC,              /* return when km KEY CTRL logic's error occurs. */
    ERROR_KLAD_ROOTKEY_NOT_READY,   /* return when klad rootkey is not ready. */
 
    /* Specific Error Code for Timeout. 0xB0 ~ 0xBF. */
    ERROR_GET_TRNG_TIMEOUT = 0xB0,  /* return when logic get rnd timeout. */
    ERROR_HASH_CLEAR_CHN_TIMEOUT,   /* return when clear hash channel timeout. */
    ERROR_HASH_CALC_TIMEOUT,        /* return when hash calculation timeout. */
    ERROR_SYMC_CLEAR_CHN_TIMEOUT,   /* return when clear symc channel timeout. */
    ERROR_SYMC_CALC_TIMEOUT,        /* return when symc crypto timeout. */
    ERROR_SYMC_GET_TAG_TIMEOUT,     /* return when symc get tag timeout. */
    ERROR_PKE_LOCK_TIMEOUT,         /* return when pke lock timeout. */
    ERROR_PKE_WAIT_DONE_TIMEOUT,    /* return when pke wait done timeout. */
    ERROR_PKE_ROBUST_WARNING,       /* return when pke wait done timeout. */
    ERROR_RKP_LOCK_TIMEOUT,         /* return when rkp lock timeout. */
    ERROR_RKP_CALC_TIMEOUT,         /* return when rkp calculate timeout. */
    ERROR_KLAD_COM_ROUTE_TIMEOUT,   /* return when klad com route timeout. */
    ERROR_OTP_TIMEOUT,          /* return when otp wait timeout. */
    ERROR_KEYSLOT_TIMEOUT,       /* return when keyslot wait timeout. */
    ERROR_KEYSLOT_LOCK,          /* return when keyslot lock or unlock fail. */
    ERROR_KLAD_TIMEOUT,          /* return when klad wait timeout. */
    ERROR_KLAD_LOCK,             /* return when klad lock or unlock fail. */
```

【成员】

<a name="table1937884774412"></a>
<table><thead align="left"><tr id="row1748717478441"><th class="cellrowborder" valign="top" id="mcps1.1.4.1.1"><p id="p248718479446"><a name="p248718479446"></a><a name="p248718479446"></a>类型</p>
</th>
<th class="cellrowborder" colspan="2" valign="top" id="mcps1.1.4.1.2"><p id="p1448716479442"><a name="p1448716479442"></a><a name="p1448716479442"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row20487194716441"><td class="cellrowborder" rowspan="29" valign="top" width="27.662766276627664%" headers="mcps1.1.4.1.1 "><p id="p13487104715446"><a name="p13487104715446"></a><a name="p13487104715446"></a>COMMON</p>
</td>
<td class="cellrowborder" valign="top" width="37.99379937993799%" headers="mcps1.1.4.1.2 "><p id="p17487247114419"><a name="p17487247114419"></a><a name="p17487247114419"></a>ERROR_INVALID_PARAM</p>
</td>
<td class="cellrowborder" valign="top" width="34.34343434343434%" headers="mcps1.1.4.1.2 "><p id="p7488154714411"><a name="p7488154714411"></a><a name="p7488154714411"></a>输入参数在无效范围</p>
</td>
</tr>
<tr id="row648834717442"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3488447164418"><a name="p3488447164418"></a><a name="p3488447164418"></a>ERROR_PARAM_IS_NULL</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p948884764411"><a name="p948884764411"></a><a name="p948884764411"></a>输入非法空指针参数</p>
</td>
</tr>
<tr id="row848834724415"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p11488647164410"><a name="p11488647164410"></a><a name="p11488647164410"></a>ERROR_NOT_INIT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p34885477442"><a name="p34885477442"></a><a name="p34885477442"></a>未调用初始化函数</p>
</td>
</tr>
<tr id="row348819477440"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p54881347114417"><a name="p54881347114417"></a><a name="p54881347114417"></a>ERROR_UNSUPPORT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p18488184734414"><a name="p18488184734414"></a><a name="p18488184734414"></a>算法或配置未支持</p>
</td>
</tr>
<tr id="row72794427211"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p102792042526"><a name="p102792042526"></a><a name="p102792042526"></a>ERROR_UNEXPECTED</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p162793421429"><a name="p162793421429"></a><a name="p162793421429"></a>预期之外的错误</p>
</td>
</tr>
<tr id="row12807037101717"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p380713713179"><a name="p380713713179"></a><a name="p380713713179"></a>ERROR_TRY_TIMES</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1980783701710"><a name="p1980783701710"></a><a name="p1980783701710"></a>超过尝试次数后仍失败</p>
</td>
</tr>
<tr id="row194883476443"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4488104764418"><a name="p4488104764418"></a><a name="p4488104764418"></a>ERROR_CHN_BUSY</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p34881547164410"><a name="p34881547164410"></a><a name="p34881547164410"></a>通道均被占用时尝试创建通道</p>
</td>
</tr>
<tr id="row104881476443"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p348984774410"><a name="p348984774410"></a><a name="p348984774410"></a>ERROR_CTX_CLOSED</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p6489164754417"><a name="p6489164754417"></a><a name="p6489164754417"></a>尝试使用已关闭的CTX</p>
</td>
</tr>
<tr id="row1948964794414"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1648934744412"><a name="p1648934744412"></a><a name="p1648934744412"></a>ERROR_NOT_SET_CONFIG</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p2489124734419"><a name="p2489124734419"></a><a name="p2489124734419"></a>SYMC未调用set_config函数</p>
</td>
</tr>
<tr id="row248944715440"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1348910472448"><a name="p1348910472448"></a><a name="p1348910472448"></a>ERROR_NOT_ATTACHED</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1948954704420"><a name="p1948954704420"></a><a name="p1948954704420"></a>SYMC未绑定KEYSLOT</p>
</td>
</tr>
<tr id="row1323895218191"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p17238195261920"><a name="p17238195261920"></a><a name="p17238195261920"></a>ERROR_NOT_SET_SESSION_KEY</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1723885216196"><a name="p1723885216196"></a><a name="p1723885216196"></a>使用 klad 但是没有设置 session_key</p>
</td>
</tr>
<tr id="row7489154718448"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p448924713447"><a name="p448924713447"></a><a name="p448924713447"></a>ERROR_NOT_MAC_START</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p348913471446"><a name="p348913471446"></a><a name="p348913471446"></a>SYMC未调用mac_start函数</p>
</td>
</tr>
<tr id="row14489164712449"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1848904714419"><a name="p1848904714419"></a><a name="p1848904714419"></a>ERROR_INVALID_HANDLE</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p648915470442"><a name="p648915470442"></a><a name="p648915470442"></a>传入了无效的handle</p>
</td>
</tr>
<tr id="row1848914710442"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4489134711442"><a name="p4489134711442"></a><a name="p4489134711442"></a>ERROR_GET_PHYS_ADDR</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p16489184774416"><a name="p16489184774416"></a><a name="p16489184774416"></a>获取物理地址失败</p>
</td>
</tr>
<tr id="row148915475444"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1489124716441"><a name="p1489124716441"></a><a name="p1489124716441"></a>ERROR_SYMC_LEN_NOT_ALIGNED</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p19521122105512"><a name="p19521122105512"></a><a name="p19521122105512"></a>非 CTR/CCM/GCM 模式下，数据长度未 16 字节对齐</p>
</td>
</tr>
<tr id="row12490174724411"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p84905473441"><a name="p84905473441"></a><a name="p84905473441"></a>ERROR_SYMC_ADDR_NOT_ALIGNED</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p10490647184416"><a name="p10490647184416"></a><a name="p10490647184416"></a>SYMC写到寄存器的物理地址没有按照4字节对齐</p>
</td>
</tr>
<tr id="row18490164774419"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1349015478441"><a name="p1349015478441"></a><a name="p1349015478441"></a>ERROR_PKE_RSA_SAME_DATA</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p54904477440"><a name="p54904477440"></a><a name="p54904477440"></a>RSA模幂运算时，输入和输出相等</p>
</td>
</tr>
<tr id="row1949024764420"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1449010473445"><a name="p1449010473445"></a><a name="p1449010473445"></a>ERROR_PKE_RSA_CRYPTO_V15_CHECK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p849044717446"><a name="p849044717446"></a><a name="p849044717446"></a>RSA PKCSV15 解密 Padding校验失败</p>
</td>
</tr>
<tr id="row5490947124413"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p84901947104412"><a name="p84901947104412"></a><a name="p84901947104412"></a>ERROR_PKE_RSA_CRYPTO_OAEP_CHECK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1449016476447"><a name="p1449016476447"></a><a name="p1449016476447"></a>RSA OAEP 解密 Padding校验失败</p>
</td>
</tr>
<tr id="row1249016473444"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p6490194764413"><a name="p6490194764413"></a><a name="p6490194764413"></a>ERROR_PKE_RSA_VERIFY_V15_CHECK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1749194713448"><a name="p1749194713448"></a><a name="p1749194713448"></a>RSA PKCSV15 验签 Padding校验失败</p>
</td>
</tr>
<tr id="row1549184718442"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p649174764418"><a name="p649174764418"></a><a name="p649174764418"></a>ERROR_PKE_RSA_VERIFY_PSS_CHECK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p164911475449"><a name="p164911475449"></a><a name="p164911475449"></a>RSA PSS 验签 Padding校验失败</p>
</td>
</tr>
<tr id="row15391820184410"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p12540720174411"><a name="p12540720174411"></a><a name="p12540720174411"></a>ERROR_PKE_RSA_GEN_KEY</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p723510716153"><a name="p723510716153"></a><a name="p723510716153"></a>RSA 密钥生成失败</p>
</td>
</tr>
<tr id="row1962514914217"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15625144918212"><a name="p15625144918212"></a><a name="p15625144918212"></a>ERROR_PKE_SM2_DECRYPT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p86252499216"><a name="p86252499216"></a><a name="p86252499216"></a>SM2 算法解密失败</p>
</td>
</tr>
<tr id="row872332124919"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1450892623615"><a name="p1450892623615"></a><a name="p1450892623615"></a>ERROR_ECDSA_SIGN_R_IS_ZERO</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p350832610366"><a name="p350832610366"></a><a name="p350832610366"></a>ECDSA签名结果分量R为0</p>
</td>
</tr>
<tr id="row92752624918"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p67251029143616"><a name="p67251029143616"></a><a name="p67251029143616"></a>ERROR_ECDSA_SIGN_S_IS_ZERO</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p18725429163618"><a name="p18725429163618"></a><a name="p18725429163618"></a>ECDSA签名结果分量S为0</p>
</td>
</tr>
<tr id="row3491154718444"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p54914479445"><a name="p54914479445"></a><a name="p54914479445"></a>ERROR_PKE_ECDSA_VERIFY_CHECK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p2491947164412"><a name="p2491947164412"></a><a name="p2491947164412"></a>ECDSA 验签失败</p>
</td>
</tr>
<tr id="row13118166234"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p511914682315"><a name="p511914682315"></a><a name="p511914682315"></a>ERROR_OTP_ADDR_NOT_ALIGNED</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1511996192314"><a name="p1511996192314"></a><a name="p1511996192314"></a>OTP 地址未 4 字节对齐</p>
</td>
</tr>
<tr id="row151128354491"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p193331413362"><a name="p193331413362"></a><a name="p193331413362"></a>ERROR_HASH_ADDR_NOT_ALIGNED</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1633334113366"><a name="p1633334113366"></a><a name="p1633334113366"></a>HASH数据地址未对齐</p>
</td>
</tr>
<tr id="row17988103818498"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19955154433618"><a name="p19955154433618"></a><a name="p19955154433618"></a>ERROR_HASH_LEN_NOT_ALIGNED</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p10955124463618"><a name="p10955124463618"></a><a name="p10955124463618"></a>HASH数据长度未对齐</p>
</td>
</tr>
<tr id="row1449120473443"><td class="cellrowborder" rowspan="4" valign="top" width="27.662766276627664%" headers="mcps1.1.4.1.1 "><p id="p949154710440"><a name="p949154710440"></a><a name="p949154710440"></a>OUTER</p>
</td>
<td class="cellrowborder" valign="top" width="37.99379937993799%" headers="mcps1.1.4.1.2 "><p id="p184911647194413"><a name="p184911647194413"></a><a name="p184911647194413"></a>ERROR_MEMCPY_S</p>
</td>
<td class="cellrowborder" valign="top" width="34.34343434343434%" headers="mcps1.1.4.1.2 "><p id="p114911147174410"><a name="p114911147174410"></a><a name="p114911147174410"></a>调用memcpy_s失败</p>
</td>
</tr>
<tr id="row949124717443"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p149116477447"><a name="p149116477447"></a><a name="p149116477447"></a>ERROR_MALLOC</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p3492154711447"><a name="p3492154711447"></a><a name="p3492154711447"></a>调用xxx_malloc失败</p>
</td>
</tr>
<tr id="row1649211475444"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p20492347204412"><a name="p20492347204412"></a><a name="p20492347204412"></a>ERROR_MUTEX_INIT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p0492204724414"><a name="p0492204724414"></a><a name="p0492204724414"></a>调用xxx_mutex_init失败</p>
</td>
</tr>
<tr id="row049204715444"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4492747104413"><a name="p4492747104413"></a><a name="p4492747104413"></a>ERROR_MUTEX_LOCK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1449215472442"><a name="p1449215472442"></a><a name="p1449215472442"></a>调用xxx_lock失败</p>
</td>
</tr>
<tr id="row24921347134420"><td class="cellrowborder" rowspan="2" valign="top" width="27.662766276627664%" headers="mcps1.1.4.1.1 "><p id="p12492154717448"><a name="p12492154717448"></a><a name="p12492154717448"></a>SPECIFIC UAPI</p>
</td>
<td class="cellrowborder" valign="top" width="37.99379937993799%" headers="mcps1.1.4.1.2 "><p id="p10492347134417"><a name="p10492347134417"></a><a name="p10492347134417"></a>ERROR_DEV_OPEN_FAILED</p>
</td>
<td class="cellrowborder" valign="top" width="34.34343434343434%" headers="mcps1.1.4.1.2 "><p id="p7492114716442"><a name="p7492114716442"></a><a name="p7492114716442"></a>打开设备失败</p>
</td>
</tr>
<tr id="row184927475444"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p84921447114417"><a name="p84921447114417"></a><a name="p84921447114417"></a>ERROR_COUNT_OVERFLOW</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p104921747164414"><a name="p104921747164414"></a><a name="p104921747164414"></a>调用太多次初始化</p>
</td>
</tr>
<tr id="row849244754412"><td class="cellrowborder" rowspan="5" valign="top" width="27.662766276627664%" headers="mcps1.1.4.1.1 "><p id="p4492134719444"><a name="p4492134719444"></a><a name="p4492134719444"></a>SPECIFIC DISPATCH</p>
</td>
<td class="cellrowborder" valign="top" width="37.99379937993799%" headers="mcps1.1.4.1.2 "><p id="p74927472440"><a name="p74927472440"></a><a name="p74927472440"></a>ERROR_CMD_DISMATCH</p>
</td>
<td class="cellrowborder" valign="top" width="34.34343434343434%" headers="mcps1.1.4.1.2 "><p id="p13492184712445"><a name="p13492184712445"></a><a name="p13492184712445"></a>CMD无匹配项</p>
</td>
</tr>
<tr id="row111411349312"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p914112348319"><a name="p914112348319"></a><a name="p914112348319"></a>ERROR_COPY_FROM_USER</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p414119341439"><a name="p414119341439"></a><a name="p414119341439"></a>从用户态拷贝发生错误</p>
</td>
</tr>
<tr id="row1847113541333"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p547119544319"><a name="p547119544319"></a><a name="p547119544319"></a>ERROR_COPY_TO_USER</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1547117541133"><a name="p1547117541133"></a><a name="p1547117541133"></a>向用户态拷贝发生错误</p>
</td>
</tr>
<tr id="row13351051438"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p9335851733"><a name="p9335851733"></a><a name="p9335851733"></a>ERROR_MEM_HANDLE_GET</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p2335205115319"><a name="p2335205115319"></a><a name="p2335205115319"></a>获取句柄发生错误</p>
</td>
</tr>
<tr id="row59653375318"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1396617371431"><a name="p1396617371431"></a><a name="p1396617371431"></a>ERROR_GET_OWNER</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p109662373315"><a name="p109662373315"></a><a name="p109662373315"></a>获取使用者发生错误</p>
</td>
</tr>
<tr id="row10610193814612"><td class="cellrowborder" rowspan="4" valign="top" width="27.662766276627664%" headers="mcps1.1.4.1.1 "><p id="p136101938861"><a name="p136101938861"></a><a name="p136101938861"></a>SPECIFIC KAPI</p>
</td>
<td class="cellrowborder" valign="top" width="37.99379937993799%" headers="mcps1.1.4.1.2 "><p id="p961012381267"><a name="p961012381267"></a><a name="p961012381267"></a>ERROR_PROCESS_NOT_INIT</p>
</td>
<td class="cellrowborder" valign="top" width="34.34343434343434%" headers="mcps1.1.4.1.2 "><p id="p1261017381964"><a name="p1261017381964"></a><a name="p1261017381964"></a>进程未初始化</p>
</td>
</tr>
<tr id="row63961754715"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1397151577"><a name="p1397151577"></a><a name="p1397151577"></a>ERROR_MAX_PROCESS</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p63979515716"><a name="p63979515716"></a><a name="p63979515716"></a>数值超过了最大值</p>
</td>
</tr>
<tr id="row479814211711"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p13798421177"><a name="p13798421177"></a><a name="p13798421177"></a>ERROR_MEMORY_ACCESS</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p16798221711"><a name="p16798221711"></a><a name="p16798221711"></a>没有该内存的访问权限</p>
</td>
</tr>
<tr id="row176403323241"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p3640532102417"><a name="p3640532102417"></a><a name="p3640532102417"></a>ERROR_INVALID_PROCESS</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1640193212416"><a name="p1640193212416"></a><a name="p1640193212416"></a>进程非法访问其他进程的资源</p>
</td>
</tr>
<tr id="row154923471440"><td class="cellrowborder" rowspan="10" valign="top" width="27.662766276627664%" headers="mcps1.1.4.1.1 "><p id="p74924477442"><a name="p74924477442"></a><a name="p74924477442"></a>SPECIFIC HAL</p>
</td>
<td class="cellrowborder" valign="top" width="37.99379937993799%" headers="mcps1.1.4.1.2 "><p id="p18492194794418"><a name="p18492194794418"></a><a name="p18492194794418"></a>ERROR_HASH_LOGIC</p>
</td>
<td class="cellrowborder" valign="top" width="34.34343434343434%" headers="mcps1.1.4.1.2 "><p id="p1649274710445"><a name="p1649274710445"></a><a name="p1649274710445"></a>HASH发生硬件逻辑错误</p>
</td>
</tr>
<tr id="row7493747154414"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p134931147124419"><a name="p134931147124419"></a><a name="p134931147124419"></a>ERROR_PKE_LOGIC</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p144931147124419"><a name="p144931147124419"></a><a name="p144931147124419"></a>PKE发生硬件逻辑错误</p>
</td>
</tr>
<tr id="row184931247154415"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1549314478442"><a name="p1549314478442"></a><a name="p1549314478442"></a>ERROR_INVALID_CPU_TYPE</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p449324715448"><a name="p449324715448"></a><a name="p449324715448"></a>逻辑拿到了无效的CPU类型</p>
</td>
</tr>
<tr id="row7493447184416"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p17493144711442"><a name="p17493144711442"></a><a name="p17493144711442"></a>ERROR_INVALID_REGISTER_VALUE</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p949319474442"><a name="p949319474442"></a><a name="p949319474442"></a>寄存器中的值是无效的</p>
</td>
</tr>
<tr id="row18219311686"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p113173114818"><a name="p113173114818"></a><a name="p113173114818"></a>ERROR_INVALID_PHYS_ADDR</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p6393115819"><a name="p6393115819"></a><a name="p6393115819"></a>无效的物理地址</p>
</td>
</tr>
<tr id="row1519620814265"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p121966815264"><a name="p121966815264"></a><a name="p121966815264"></a>ERROR_OTP_PERMISSION</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p21969872612"><a name="p21969872612"></a><a name="p21969872612"></a>OTP 访问被拒绝</p>
</td>
</tr>
<tr id="row9556912112616"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p5556141211269"><a name="p5556141211269"></a><a name="p5556141211269"></a>ERROR_KM_LOGIC</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1855611216261"><a name="p1855611216261"></a><a name="p1855611216261"></a>密钥管理模块逻辑错误</p>
</td>
</tr>
<tr id="row1183791412501"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p18623125924016"><a name="p18623125924016"></a><a name="p18623125924016"></a>ERROR_KM_KL_LOGIC</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p562325974014"><a name="p562325974014"></a><a name="p562325974014"></a>密钥管理模块HKL逻辑错误</p>
</td>
</tr>
<tr id="row1693702015012"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p10768102574317"><a name="p10768102574317"></a><a name="p10768102574317"></a>ERROR_KM_KC_LOGIC</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1076819251431"><a name="p1076819251431"></a><a name="p1076819251431"></a>密钥管理模块KEY CTRL逻辑错误</p>
</td>
</tr>
<tr id="row16593132419508"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p96437312434"><a name="p96437312434"></a><a name="p96437312434"></a>ERROR_KLAD_ROOTKEY_NOT_READY</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p264373117431"><a name="p264373117431"></a><a name="p264373117431"></a>KLAD ROOTKEY未准备好</p>
</td>
</tr>
<tr id="row2049312479447"><td class="cellrowborder" rowspan="17" valign="top" width="27.662766276627664%" headers="mcps1.1.4.1.1 "><p id="p9493447164417"><a name="p9493447164417"></a><a name="p9493447164417"></a>TIMEOUT</p>
<p id="p1919133811914"><a name="p1919133811914"></a><a name="p1919133811914"></a></p>
<p id="p0275134399"><a name="p0275134399"></a><a name="p0275134399"></a></p>
<p id="p11369122920918"><a name="p11369122920918"></a><a name="p11369122920918"></a></p>
<p id="p14401165120278"><a name="p14401165120278"></a><a name="p14401165120278"></a></p>
<p id="p149001356182719"><a name="p149001356182719"></a><a name="p149001356182719"></a></p>
<p id="p107487416285"><a name="p107487416285"></a><a name="p107487416285"></a></p>
<p id="p152241587283"><a name="p152241587283"></a><a name="p152241587283"></a></p>
<p id="p1481914166281"><a name="p1481914166281"></a><a name="p1481914166281"></a></p>
</td>
<td class="cellrowborder" valign="top" width="37.99379937993799%" headers="mcps1.1.4.1.2 "><p id="p15494194744416"><a name="p15494194744416"></a><a name="p15494194744416"></a>ERROR_GET_TRNG_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" width="34.34343434343434%" headers="mcps1.1.4.1.2 "><p id="p194941247144416"><a name="p194941247144416"></a><a name="p194941247144416"></a>获取随机数超时</p>
</td>
</tr>
<tr id="row11494154714415"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1649519477449"><a name="p1649519477449"></a><a name="p1649519477449"></a>ERROR_HASH_CLEAR_CHN_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1449534714444"><a name="p1449534714444"></a><a name="p1449534714444"></a>HASH清通道超时</p>
</td>
</tr>
<tr id="row9495447194415"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19495347194414"><a name="p19495347194414"></a><a name="p19495347194414"></a>ERROR_HASH_CALC_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p174955476449"><a name="p174955476449"></a><a name="p174955476449"></a>HASH计算超时</p>
</td>
</tr>
<tr id="row1495047164416"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1495347184414"><a name="p1495347184414"></a><a name="p1495347184414"></a>ERROR_SYMC_CLEAR_CHN_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p7495194710444"><a name="p7495194710444"></a><a name="p7495194710444"></a>SYMC清通道超时</p>
</td>
</tr>
<tr id="row194951478448"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p84962473444"><a name="p84962473444"></a><a name="p84962473444"></a>ERROR_SYMC_CALC_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p10496204724418"><a name="p10496204724418"></a><a name="p10496204724418"></a>SYMC计算超时</p>
</td>
</tr>
<tr id="row13496174711447"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p144960479444"><a name="p144960479444"></a><a name="p144960479444"></a>ERROR_SYMC_GET_TAG_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p34968471448"><a name="p34968471448"></a><a name="p34968471448"></a>获取tag值超时</p>
</td>
</tr>
<tr id="row28514242919"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p148511724792"><a name="p148511724792"></a><a name="p148511724792"></a>ERROR_PKE_LOCK_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p2085117241098"><a name="p2085117241098"></a><a name="p2085117241098"></a>PKE锁超时</p>
</td>
</tr>
<tr id="row149624754410"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p15496947124413"><a name="p15496947124413"></a><a name="p15496947124413"></a>ERROR_PKE_WAIT_DONE_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1496174734411"><a name="p1496174734411"></a><a name="p1496174734411"></a>PKE计算超时</p>
</td>
</tr>
<tr id="row181914381097"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p52033817912"><a name="p52033817912"></a><a name="p52033817912"></a>ERROR_PKE_ROBUST_WARNING</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1320738790"><a name="p1320738790"></a><a name="p1320738790"></a>PKE等待超时</p>
</td>
</tr>
<tr id="row102751234491"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p827523412913"><a name="p827523412913"></a><a name="p827523412913"></a>ERROR_RKP_LOCK_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1227563417914"><a name="p1227563417914"></a><a name="p1227563417914"></a>RKP锁超时</p>
</td>
</tr>
<tr id="row123692291493"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p4369429599"><a name="p4369429599"></a><a name="p4369429599"></a>ERROR_RKP_CALC_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1436932918916"><a name="p1436932918916"></a><a name="p1436932918916"></a>RKP计算超时</p>
</td>
</tr>
<tr id="row1860453115010"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p19597550114315"><a name="p19597550114315"></a><a name="p19597550114315"></a>ERROR_KLAD_COM_ROUTE_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p1759716509434"><a name="p1759716509434"></a><a name="p1759716509434"></a>KLAD COM ROUTE超时</p>
</td>
</tr>
<tr id="row7400135111275"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p940112516274"><a name="p940112516274"></a><a name="p940112516274"></a>ERROR_OTP_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p640165172719"><a name="p640165172719"></a><a name="p640165172719"></a>OTP访问超时</p>
</td>
</tr>
<tr id="row1890025652718"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p39001356132716"><a name="p39001356132716"></a><a name="p39001356132716"></a>ERROR_KEYSLOT_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p690015672719"><a name="p690015672719"></a><a name="p690015672719"></a>KEYSLOT上锁或解锁操作超时</p>
</td>
</tr>
<tr id="row1474884192811"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p1974819472820"><a name="p1974819472820"></a><a name="p1974819472820"></a>ERROR_KEYSLOT_LOCK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p3748144132815"><a name="p3748144132815"></a><a name="p3748144132815"></a>KEYSLOT上锁或解锁失败</p>
</td>
</tr>
<tr id="row6224786282"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p16224982285"><a name="p16224982285"></a><a name="p16224982285"></a>ERROR_KLAD_TIMEOUT</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p13224687285"><a name="p13224687285"></a><a name="p13224687285"></a>KLAD计算超时</p>
</td>
</tr>
<tr id="row58192162287"><td class="cellrowborder" valign="top" headers="mcps1.1.4.1.1 "><p id="p8819716152811"><a name="p8819716152811"></a><a name="p8819716152811"></a>ERROR_KLAD_LOCK</p>
</td>
<td class="cellrowborder" valign="top" headers="mcps1.1.4.1.2 "><p id="p2819216122814"><a name="p2819216122814"></a><a name="p2819216122814"></a>KLAD上锁或解锁失败</p>
</td>
</tr>
</tbody>
</table>

【注意】

-   Hi3516CV610、Hi3511CV100错误码的起始值从1开始，即 ERROR\_INVALID\_PARAM = 0x1
-   Hi3519DV500不支持ERROR\_ECDSA\_SIGN\_R\_IS\_ZERO、ERROR\_ECDSA\_SIGN\_S\_IS\_ZERO、ERROR\_HASH\_ADDR\_NOT\_ALIGNED、ERROR\_HASH\_LEN\_NOT\_ALIGNED、ERROR\_KM\_KL\_LOGIC、ERROR\_KM\_KC\_LOGIC、ERROR\_KLAD\_ROOTKEY\_NOT\_READY、ERROR\_KLAD\_COM\_ROUTE\_TIMEOUT。

# 网络安全注意事项<a name="ZH-CN_TOPIC_0000001426104278"></a>

-   **[安全驱动](#ZH-CN_TOPIC_0000001475824281)**  

-   **[其他使用安全注意事项](#ZH-CN_TOPIC_0000001476063761)**  

## 安全驱动<a name="ZH-CN_TOPIC_0000001475824281"></a>

-   Cipher驱动实现了标准的对称加密AES/TDES/SM4算法，非对称RSA、ECDSA/SM2/ED25519算法，摘要算法SHA/SM3/HMAC\_SHA/SM3，密钥协商算法ECDH，密钥派生算法PBKDF2，没有使用任何私有算法。
-   对称算法使用建议：
    -   TDES为非安全算法，不建议使用。
    -   AES/SM4算法ECB模式为非安全算法，不建议使用。
    -   对称算法的密钥的长度越长，安全等级越高，建议用户使用AES 128bits及以上的密钥。

-   非对称算法使用建议：
    -   RSA算法建议使用密钥长度3072bits及以上的密钥。
    -   RSA签名算法padding方式建议使用PSS padding方式。
    -   RSA加解密算法padding方式建议使用OAEP padding方式。
    -   ECDSA算法建议使用密钥长度256bits及以上的密钥。
    -   ECDSA算法曲线不建议使用NIST P256/384/521曲线。

-   摘要算法使用建议：

    SHA/HMAC\_SHA算法建议使用SHA256/HMAC\_SHA256及以上的算法。

-   密钥协商算法使用建议：

    ECDH算法建议使用密钥长度256bits及以上的密钥。

-   密钥派生算法使用建议：
    -   迭代次数和安全性成正比，也与计算时间成正比，迭代次数越大，意味着计算密钥花费时间越长，同时抗暴力破解能力越强。对于性能不敏感或高安全性要求场景推荐迭代次数至少需要10000000次，其他场景迭代次数默认推荐至少10000次；对于性能有特殊要求的产品最低可以迭代1000次（NIST SP 800 -132）。
    -   哈希函数推荐选择SHA256或更安全的哈希算法。
    -   盐值至少16字节，应使用安全的随机数。
    -   用于口令单向哈希时，其输出长度应该不小于256bit。

## 其他使用安全注意事项<a name="ZH-CN_TOPIC_0000001476063761"></a>

-   **[JTAG接口](#ZH-CN_TOPIC_0000001425627414)**  

### JTAG接口<a name="ZH-CN_TOPIC_0000001425627414"></a>

恶意者可通过JTAG接口，篡改系统和配置，恶意破坏系统。

建议用户采用以下措施：

-   产品出厂时，将JTAG接口从物理上删除。
-   芯片提供JTAG disable功能，软件通过写OTP，可从芯片层面直接永久关闭JTAG。

# 附录<a name="ZH-CN_TOPIC_0000001425787386"></a>

-   **[HASH 不同算法对应参数](#ZH-CN_TOPIC_0000001425944994)**  

-   **[默认关闭算法](#ZH-CN_TOPIC_0000001479063945)**  

## HASH 不同算法对应参数<a name="ZH-CN_TOPIC_0000001425944994"></a>

<a name="table4507mcpsimp"></a>
<table><thead align="left"><tr id="row4517mcpsimp"><th class="cellrowborder" valign="top" width="11.111111111111112%" id="mcps1.1.8.1.1"><p id="entry4518mcpsimpp0"><a name="entry4518mcpsimpp0"></a><a name="entry4518mcpsimpp0"></a>-</p>
</th>
<th class="cellrowborder" valign="top" width="13.131313131313133%" id="mcps1.1.8.1.2"><p id="p4520mcpsimp"><a name="p4520mcpsimp"></a><a name="p4520mcpsimp"></a>SHA1</p>
</th>
<th class="cellrowborder" valign="top" width="16.161616161616163%" id="mcps1.1.8.1.3"><p id="p4522mcpsimp"><a name="p4522mcpsimp"></a><a name="p4522mcpsimp"></a>SHA224</p>
</th>
<th class="cellrowborder" valign="top" width="16.161616161616163%" id="mcps1.1.8.1.4"><p id="p4524mcpsimp"><a name="p4524mcpsimp"></a><a name="p4524mcpsimp"></a>SHA256</p>
</th>
<th class="cellrowborder" valign="top" width="16.161616161616163%" id="mcps1.1.8.1.5"><p id="p4526mcpsimp"><a name="p4526mcpsimp"></a><a name="p4526mcpsimp"></a>SHA384</p>
</th>
<th class="cellrowborder" valign="top" width="15.151515151515152%" id="mcps1.1.8.1.6"><p id="p4528mcpsimp"><a name="p4528mcpsimp"></a><a name="p4528mcpsimp"></a>SHA512</p>
</th>
<th class="cellrowborder" valign="top" width="12.121212121212123%" id="mcps1.1.8.1.7"><p id="p4530mcpsimp"><a name="p4530mcpsimp"></a><a name="p4530mcpsimp"></a>SM3</p>
</th>
</tr>
</thead>
<tbody><tr id="row4531mcpsimp"><td class="cellrowborder" valign="top" width="11.111111111111112%" headers="mcps1.1.8.1.1 "><p id="p4533mcpsimp"><a name="p4533mcpsimp"></a><a name="p4533mcpsimp"></a>消息摘要长度</p>
</td>
<td class="cellrowborder" valign="top" width="13.131313131313133%" headers="mcps1.1.8.1.2 "><p id="p4535mcpsimp"><a name="p4535mcpsimp"></a><a name="p4535mcpsimp"></a>160</p>
</td>
<td class="cellrowborder" valign="top" width="16.161616161616163%" headers="mcps1.1.8.1.3 "><p id="p4537mcpsimp"><a name="p4537mcpsimp"></a><a name="p4537mcpsimp"></a>224</p>
</td>
<td class="cellrowborder" valign="top" width="16.161616161616163%" headers="mcps1.1.8.1.4 "><p id="p4539mcpsimp"><a name="p4539mcpsimp"></a><a name="p4539mcpsimp"></a>256</p>
</td>
<td class="cellrowborder" valign="top" width="16.161616161616163%" headers="mcps1.1.8.1.5 "><p id="p4541mcpsimp"><a name="p4541mcpsimp"></a><a name="p4541mcpsimp"></a>384</p>
</td>
<td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.8.1.6 "><p id="p4543mcpsimp"><a name="p4543mcpsimp"></a><a name="p4543mcpsimp"></a>512</p>
</td>
<td class="cellrowborder" valign="top" width="12.121212121212123%" headers="mcps1.1.8.1.7 "><p id="p4545mcpsimp"><a name="p4545mcpsimp"></a><a name="p4545mcpsimp"></a>256</p>
</td>
</tr>
<tr id="row4546mcpsimp"><td class="cellrowborder" valign="top" width="11.111111111111112%" headers="mcps1.1.8.1.1 "><p id="p4548mcpsimp"><a name="p4548mcpsimp"></a><a name="p4548mcpsimp"></a>消息长度</p>
</td>
<td class="cellrowborder" valign="top" width="13.131313131313133%" headers="mcps1.1.8.1.2 "><p id="p4550mcpsimp"><a name="p4550mcpsimp"></a><a name="p4550mcpsimp"></a>&lt;2<sup id="sup4551mcpsimp"><a name="sup4551mcpsimp"></a><a name="sup4551mcpsimp"></a>64</sup></p>
</td>
<td class="cellrowborder" valign="top" width="16.161616161616163%" headers="mcps1.1.8.1.3 "><p id="p4553mcpsimp"><a name="p4553mcpsimp"></a><a name="p4553mcpsimp"></a>&lt;2<sup id="sup4554mcpsimp"><a name="sup4554mcpsimp"></a><a name="sup4554mcpsimp"></a>64</sup></p>
</td>
<td class="cellrowborder" valign="top" width="16.161616161616163%" headers="mcps1.1.8.1.4 "><p id="p4556mcpsimp"><a name="p4556mcpsimp"></a><a name="p4556mcpsimp"></a>&lt;2<sup id="sup4557mcpsimp"><a name="sup4557mcpsimp"></a><a name="sup4557mcpsimp"></a>64</sup></p>
</td>
<td class="cellrowborder" valign="top" width="16.161616161616163%" headers="mcps1.1.8.1.5 "><p id="p4559mcpsimp"><a name="p4559mcpsimp"></a><a name="p4559mcpsimp"></a>&lt;2<sup id="sup4560mcpsimp"><a name="sup4560mcpsimp"></a><a name="sup4560mcpsimp"></a>128</sup></p>
</td>
<td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.8.1.6 "><p id="p4562mcpsimp"><a name="p4562mcpsimp"></a><a name="p4562mcpsimp"></a>&lt;2<sup id="sup4563mcpsimp"><a name="sup4563mcpsimp"></a><a name="sup4563mcpsimp"></a>128</sup></p>
</td>
<td class="cellrowborder" valign="top" width="12.121212121212123%" headers="mcps1.1.8.1.7 "><p id="p4565mcpsimp"><a name="p4565mcpsimp"></a><a name="p4565mcpsimp"></a>&lt;2<sup id="sup4566mcpsimp"><a name="sup4566mcpsimp"></a><a name="sup4566mcpsimp"></a>128</sup></p>
</td>
</tr>
<tr id="row4567mcpsimp"><td class="cellrowborder" valign="top" width="11.111111111111112%" headers="mcps1.1.8.1.1 "><p id="p4569mcpsimp"><a name="p4569mcpsimp"></a><a name="p4569mcpsimp"></a>分组长度</p>
</td>
<td class="cellrowborder" valign="top" width="13.131313131313133%" headers="mcps1.1.8.1.2 "><p id="p4571mcpsimp"><a name="p4571mcpsimp"></a><a name="p4571mcpsimp"></a>512</p>
</td>
<td class="cellrowborder" valign="top" width="16.161616161616163%" headers="mcps1.1.8.1.3 "><p id="p4573mcpsimp"><a name="p4573mcpsimp"></a><a name="p4573mcpsimp"></a>512</p>
</td>
<td class="cellrowborder" valign="top" width="16.161616161616163%" headers="mcps1.1.8.1.4 "><p id="p4575mcpsimp"><a name="p4575mcpsimp"></a><a name="p4575mcpsimp"></a>512</p>
</td>
<td class="cellrowborder" valign="top" width="16.161616161616163%" headers="mcps1.1.8.1.5 "><p id="p4577mcpsimp"><a name="p4577mcpsimp"></a><a name="p4577mcpsimp"></a>1024</p>
</td>
<td class="cellrowborder" valign="top" width="15.151515151515152%" headers="mcps1.1.8.1.6 "><p id="p4579mcpsimp"><a name="p4579mcpsimp"></a><a name="p4579mcpsimp"></a>1024</p>
</td>
<td class="cellrowborder" valign="top" width="12.121212121212123%" headers="mcps1.1.8.1.7 "><p id="p4581mcpsimp"><a name="p4581mcpsimp"></a><a name="p4581mcpsimp"></a>512</p>
</td>
</tr>
</tbody>
</table>

注：所有的长度以 bit 为单位。

## 默认关闭算法<a name="ZH-CN_TOPIC_0000001479063945"></a>

>![](public_sys-resources/icon-note.gif) **说明：** 
>通过删除smp/a7\_linux/source/out/include/autoconf.h文件中与security\_subsys相关的宏定义，可以裁剪security\_subsys对外接口，从而减小重新编译后的.ko和静态库大小。

<a name="table172391624195614"></a>
<table><thead align="left"><tr id="row928292412562"><th class="cellrowborder" valign="top" width="21.88%" id="mcps1.1.4.1.1"><p id="p628222411568"><a name="p628222411568"></a><a name="p628222411568"></a>算法</p>
</th>
<th class="cellrowborder" valign="top" width="46.69%" id="mcps1.1.4.1.2"><p id="p328202415563"><a name="p328202415563"></a><a name="p328202415563"></a>参数</p>
</th>
<th class="cellrowborder" valign="top" width="31.430000000000003%" id="mcps1.1.4.1.3"><p id="p328212465618"><a name="p328212465618"></a><a name="p328212465618"></a>描述</p>
</th>
</tr>
</thead>
<tbody><tr id="row128211246565"><td class="cellrowborder" valign="top" width="21.88%" headers="mcps1.1.4.1.1 "><p id="p16282112418568"><a name="p16282112418568"></a><a name="p16282112418568"></a>ECC所有算法</p>
</td>
<td class="cellrowborder" valign="top" width="46.69%" headers="mcps1.1.4.1.2 "><p id="p1228252425612"><a name="p1228252425612"></a><a name="p1228252425612"></a>DRV_PKE_ECC_TYPE_FIPS_P256K</p>
</td>
<td class="cellrowborder" valign="top" width="31.430000000000003%" headers="mcps1.1.4.1.3 "><p id="p8282112485617"><a name="p8282112485617"></a><a name="p8282112485617"></a>FIPS P256K曲线</p>
</td>
</tr>
<tr id="row16282824185619"><td class="cellrowborder" valign="top" width="21.88%" headers="mcps1.1.4.1.1 "><p id="p16282182405613"><a name="p16282182405613"></a><a name="p16282182405613"></a>ECC所有算法</p>
</td>
<td class="cellrowborder" valign="top" width="46.69%" headers="mcps1.1.4.1.2 "><p id="p8282142445610"><a name="p8282142445610"></a><a name="p8282142445610"></a>DRV_PKE_ECC_TYPE_FIPS_P256R</p>
</td>
<td class="cellrowborder" valign="top" width="31.430000000000003%" headers="mcps1.1.4.1.3 "><p id="p162821224155617"><a name="p162821224155617"></a><a name="p162821224155617"></a>FIPS P256R曲线</p>
</td>
</tr>
<tr id="row6282102418567"><td class="cellrowborder" valign="top" width="21.88%" headers="mcps1.1.4.1.1 "><p id="p1928242410565"><a name="p1928242410565"></a><a name="p1928242410565"></a>ECC所有算法</p>
</td>
<td class="cellrowborder" valign="top" width="46.69%" headers="mcps1.1.4.1.2 "><p id="p628232412567"><a name="p628232412567"></a><a name="p628232412567"></a>DRV_PKE_ECC_TYPE_FIPS_P384R</p>
</td>
<td class="cellrowborder" valign="top" width="31.430000000000003%" headers="mcps1.1.4.1.3 "><p id="p192831724185617"><a name="p192831724185617"></a><a name="p192831724185617"></a>FIPS P384R曲线</p>
</td>
</tr>
<tr id="row4283624145611"><td class="cellrowborder" valign="top" width="21.88%" headers="mcps1.1.4.1.1 "><p id="p72833244565"><a name="p72833244565"></a><a name="p72833244565"></a>ECC所有算法</p>
</td>
<td class="cellrowborder" valign="top" width="46.69%" headers="mcps1.1.4.1.2 "><p id="p5283724105616"><a name="p5283724105616"></a><a name="p5283724105616"></a>DRV_PKE_ECC_TYPE_FIPS_P521R</p>
</td>
<td class="cellrowborder" valign="top" width="31.430000000000003%" headers="mcps1.1.4.1.3 "><p id="p20283192415563"><a name="p20283192415563"></a><a name="p20283192415563"></a>FIPS P521R曲线</p>
</td>
</tr>
<tr id="row13283824185615"><td class="cellrowborder" valign="top" width="21.88%" headers="mcps1.1.4.1.1 "><p id="p728352414563"><a name="p728352414563"></a><a name="p728352414563"></a>RSA加解密</p>
</td>
<td class="cellrowborder" valign="top" width="46.69%" headers="mcps1.1.4.1.2 "><p id="p328362419568"><a name="p328362419568"></a><a name="p328362419568"></a>PKCSV15</p>
</td>
<td class="cellrowborder" valign="top" width="31.430000000000003%" headers="mcps1.1.4.1.3 "><p id="p1128352410560"><a name="p1128352410560"></a><a name="p1128352410560"></a>PKCSV15 的Padding方式</p>
</td>
</tr>
<tr id="row1228332419563"><td class="cellrowborder" valign="top" width="21.88%" headers="mcps1.1.4.1.1 "><p id="p112831724145610"><a name="p112831724145610"></a><a name="p112831724145610"></a>RSA签名验签</p>
</td>
<td class="cellrowborder" valign="top" width="46.69%" headers="mcps1.1.4.1.2 "><p id="p18283142475616"><a name="p18283142475616"></a><a name="p18283142475616"></a>PKCSV15</p>
</td>
<td class="cellrowborder" valign="top" width="31.430000000000003%" headers="mcps1.1.4.1.3 "><p id="p4283112435613"><a name="p4283112435613"></a><a name="p4283112435613"></a>PKCSV15 的Padding方式</p>
</td>
</tr>
<tr id="row728372411565"><td class="cellrowborder" valign="top" width="21.88%" headers="mcps1.1.4.1.1 "><p id="p9283132412565"><a name="p9283132412565"></a><a name="p9283132412565"></a>SYMC加解密</p>
</td>
<td class="cellrowborder" valign="top" width="46.69%" headers="mcps1.1.4.1.2 "><p id="p18283202415611"><a name="p18283202415611"></a><a name="p18283202415611"></a>CRYPTO_SYMC_ALG_TDES</p>
</td>
<td class="cellrowborder" valign="top" width="31.430000000000003%" headers="mcps1.1.4.1.3 "><p id="p228332417566"><a name="p228332417566"></a><a name="p228332417566"></a>TDES 算法</p>
</td>
</tr>
<tr id="row15283102435616"><td class="cellrowborder" valign="top" width="21.88%" headers="mcps1.1.4.1.1 "><p id="p12283132495614"><a name="p12283132495614"></a><a name="p12283132495614"></a>SYMC加解密</p>
</td>
<td class="cellrowborder" valign="top" width="46.69%" headers="mcps1.1.4.1.2 "><p id="p7283152495614"><a name="p7283152495614"></a><a name="p7283152495614"></a>CRYPTO_SYMC_WORK_MODE_ECB</p>
</td>
<td class="cellrowborder" valign="top" width="31.430000000000003%" headers="mcps1.1.4.1.3 "><p id="p1628352413569"><a name="p1628352413569"></a><a name="p1628352413569"></a>ECB 工作模式</p>
</td>
</tr>
<tr id="row1283172420561"><td class="cellrowborder" valign="top" width="21.88%" headers="mcps1.1.4.1.1 "><p id="p1328372416562"><a name="p1328372416562"></a><a name="p1328372416562"></a>SYMC加解密</p>
</td>
<td class="cellrowborder" valign="top" width="46.69%" headers="mcps1.1.4.1.2 "><p id="p14283182412563"><a name="p14283182412563"></a><a name="p14283182412563"></a>CRYPTO_SYMC_KEY_64BIT</p>
</td>
<td class="cellrowborder" valign="top" width="31.430000000000003%" headers="mcps1.1.4.1.3 "><p id="p928312419569"><a name="p928312419569"></a><a name="p928312419569"></a>密钥长度 64 bit</p>
</td>
</tr>
<tr id="row5283162455617"><td class="cellrowborder" valign="top" width="21.88%" headers="mcps1.1.4.1.1 "><p id="p828382445619"><a name="p828382445619"></a><a name="p828382445619"></a>SYMC加解密</p>
</td>
<td class="cellrowborder" valign="top" width="46.69%" headers="mcps1.1.4.1.2 "><p id="p62831724125612"><a name="p62831724125612"></a><a name="p62831724125612"></a>CRYPTO_SYMC_BIT_WIDTH_64BIT</p>
</td>
<td class="cellrowborder" valign="top" width="31.430000000000003%" headers="mcps1.1.4.1.3 "><p id="p0283162495613"><a name="p0283162495613"></a><a name="p0283162495613"></a>算法位宽 64 bit</p>
</td>
</tr>
</tbody>
</table>

/\* 使能hash相关接口的宏\*/

CONFIG\_HASH\_SUPPORT

CONFIG\_HASH\_PBKDF2\_SUPPORT

CONFIG\_HASH\_CLONE\_SUPPORT

/\* 使能SYMC相关接口的宏\*/

CONFIG\_SYMC\_SUPPORT

CONFIG\_SYMC\_CCM\_SUPPORT

CONFIG\_SYMC\_GCM\_SUPPORT

CONFIG\_SYMC\_CMAC\_SUPPORT

CONFIG\_SYMC\_CBC\_MAC\_SUPPORT

/\* 使能PKE ECC相关接口的宏\*/

CONFIG\_PKE\_ECC\_SUPPORT

CONFIG\_PKE\_ECC\_GEN\_KEY\_SUPPORT

CONFIG\_PKE\_ECC\_ECDH\_SUPPORT

CONFIG\_PKE\_ECC\_ECDSA\_SIGN\_SUPPORT

CONFIG\_PKE\_ECC\_ECDSA\_VERIFY\_SUPPORT

CONFIG\_PKE\_ECC\_CHECK\_DOT\_ON\_CURVE\_SUPPORT

CONFIG\_PKE\_ECC\_SM2\_DSA\_HASH\_SUPPORT

CONFIG\_PKE\_ECC\_SM2\_PUB\_ENC\_SUPPORT

CONFIG\_PKE\_ECC\_SM2\_PRIV\_DEC\_SUPPORT

/\* 使能PKE RSA相关接口的宏\*/

CONFIG\_PKE\_RSA\_SUPPORT

CONFIG\_PKE\_RSA\_SIGN\_SUPPORT

CONFIG\_PKE\_RSA\_VERIFY\_SUPPORT

CONFIG\_PKE\_RSA\_PUB\_ENC\_SUPPORT

CONFIG\_PKE\_RSA\_PRIV\_DEC\_SUPPORT

/\* 使能大数计算相关接口的宏\*/

CONFIG\_PKE\_MOD\_SUPPORT

CONFIG\_PKE\_EXP\_MOD\_SUPPORT

/\* 使能TRNG相关接口的宏\*/

CONFIG\_TRNG\_GET\_RANDOM\_SUPPORT

CONFIG\_TRNG\_GET\_MULTI\_RANDOM\_SUPPORT

/\* 使能KM相关接口的宏\*/

CONFIG\_OT\_KM\_SUPPORT

CONFIG\_KM\_CLEAR\_KEY\_SUPPORT

CONFIG\_KM\_EFFECTIVE\_KEY\_SUPPORT

>![](public_sys-resources/icon-notice.gif) **须知：** 
>相关接口的功能由宏CONFIG\_HASH\_SUPPORT、CONFIG\_SYMC\_SUPPORT、CONFIG\_PKE\_ECC\_SUPPORT和CONFIG\_PKE\_RSA\_SUPPORT分别控制，要支持以上接口，需要先在代码中定义相应的宏。
>-   CONFIG\_HASH\_SUPPORT用于哈希功能
>-   CONFIG\_SYMC\_SUPPORT用于对称加密功能
>-   CONFIG\_PKE\_ECC\_SUPPORT用于椭圆曲线加密（ECC）功能
>-   CONFIG\_PKE\_RSA\_SUPPORT用于RSA加密功能

