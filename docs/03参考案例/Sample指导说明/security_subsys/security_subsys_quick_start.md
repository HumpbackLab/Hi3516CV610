# security_subsys 快速入门

## 1. 概述与作用

`security_subsys` 是 Hi3516CV610 安全子系统的密码学示例合集， 可执行文件`sample_cipher` 通过 `<index>` 分发 11 个子样例，覆盖对称密码（AES / SM4，含 ECB/CBC/CFB/OFB/CTR/GCM/CCM）、消息认证码（CBC-MAC / CMAC / HMAC）、散列（SHA256 / SM3）、密钥派生（PBKDF2）、真随机数（TRNG）、非对称密码（RSA-3072/4096、ECC brainpoolP256r1/P384r1/P512r1、SM2）以及密钥管理（KM/KLAD/RootKey/KDF/OTP）。每个子样例在内存中完成加解密 / 签名验签 / hash 比对。

适用对象：需要在产品中调用海思 Cipher 硬件加速做加解密、签名、hash、随机数生成，或验证 KLAD/RootKey/KDF 密钥派生链路的工程师。

## 2. 执行准备

### 2.1 编译

```bash
cd samples/mpp/security_subsys && make
```

编译成功之后，在当前目录下会生成一个`sample_cipher`的可执行文件，可以放社区支持的开发板上运行。

### 2.2 加载 KO 

ko加载脚本位于 `output/mpp/ko/load_ko`，有两个脚本，`load3516cv610_20s`和`load3516cv610_20s_debug`。区别为`load3516cv610_20s_debug`脚本会打开 `logmpp_show=1`（日志记录）、`proc_show=1`（proc信息打印），并将 `mem_process_isolation` 置为 0（不启用进程间mmz隔离）。

由于当前版本不支持进程间mmz隔离，因此需要在`load3516cv610_20s`脚本中将 `mem_process_isolation` 置为 0或者使用`load3516cv610_20s_debug`脚本，此处以`load3516cv610_20s_debug`脚本为例，20s内存大小为128M，默认分配为 32M os、96M mmz，加载命令为：

```
./load3516cv610_20s_debug -i
```

如果需要调整os和mmz的大小，需要参考`docs/04参考案例/调试调优/BSP/内存布局调整指南`对内存大小进行调整。

> 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，这些ko已经打包到文件系统中，烧录到单板上后位于`/ko`目录下，在系统启动后会自动加载这些ko。

<font color='red'>由于加载脚本默认没有加载ot_otp.ko，因此需要手动加载ot_otp.ko（或者修改加载脚本load3516cv610_20s_debug）</font>，加载命令为：

```shell
# 此处假设使用的是社区发布的镜像，ko都已经位于单板的/ko目录，如果放置在其他目录，请到ko所在的目录执行
cd /ko
insmod ot_otp.ko
```

### 2.3 运行时依赖

在运行样例前，需要提前准备：

- 指定运行时依赖的so库路径

  MPP样例依赖的so库位于`soc/libs/musl`下，需要将该目录下的so库拷贝到开发板上（或将这些so库所在的目录挂载到开发板上），并指定运行时依赖库的环境变量，假设这些so库位于`/mnt/libs/`，执行如下命令：

  ```shell
  export LD_LIBRARY_PATH=/mnt/libs/:$LD_LIBRARY_PATH
  ```

  > 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，这些so库已经打包到文件系统中，烧录到单板上后位于`/usr/lib`目录下，该目录是系统默认搜索目录，不需要执行`export LD_LIBRARY_PATH`命令去指定。

- 启动MPP服务

  当前MPP媒体模块处于用户态，通过一个独立进程提供相关接口的调用服务，该进程位于`samples/mpp/sdk_server`下，执行如下命令即可生成`sdk_server`可执行文件：

  ```shell
  cd samples/mpp/sdk_server && make
  ```

  在单板上执行`./sdk_server &`即可启动MPP服务。

  > 1. sdk_server同样依赖`soc/libs/musl`下的so库，因此也需要参照上述`export LD_LIBRARY_PATH`指定路径；
  > 2. 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，sdk_server进程已经打包到文件系统中，烧录到单板上后位于`/usr/bin`目录下，并在系统启动时会自动启动sdk_server。

- 样例运行时候需要的资源文件

  sample_cipher运行时，index为1-11，index为7时会失败，需编辑 `sample_rsa.c` 中 `get_rsa3072_key` 和 `get_rsa4096_key`（实现位于 `sample_utils.c`），填入真实 `priv_key` 和 `pub_key`。

### 2.4 运行样例

调用语法为 `./sample_cipher <index>`，index 为单数字 1–11，可以执行`./sample_cipher -h`查看用法和支持的算法列表。

![image-20260807174647750](figures/image-20260807174647750.png)

## 3. 支持的 Case 列表

调用语法：
```bash
./sample_cipher <index>      # index 1-11
```

| index | 算法名称 | 算法描述 |
|-------|--------|--------|
| 1 | sample_symc_clearkey | aes算法cbc,ofb,cfb,ctr,ccm和gcm模式使用明文key进行加解密运算 |
| 2 | sample_symc_rootkey | aes算法cbc,ofb,cfb,ctr模式使用rootkey进行加解密运算 |
| 3 | sample_symc_mac | 基于对称密钥分组加密算法的消息认证码 |
| 4 | sample_hash | hash克隆，单包数据计算，多次update，hmac计算 |
| 5 | sample_pbkdf2 | 使用sha224，sha256，sm3派生密钥 |
| 6 | sample_trng | 生成随机数 |
| 7 | sample_rsa | rsa公钥加密、私钥解密，私钥签名、公钥验证 |
| 8 | sample_ecc | ECC公私钥对生成，检查点在ECC曲线上，ECDH密钥交换，私钥签名、公钥验证 |
| 9 | sample_sm4 | sm4算法使用clearkey和rootkey进行加解密 |
| 10 | sample_sm3 | hash克隆，单包数据计算，多次update，hmac-sm3计算 |
| 11 | sample_sm2 | SM2公钥加密、私钥解密，签名验证、检查点在ECC曲线上 |

## 4. 执行结果验证

### 4.1 输出文件

无文件输出，全部在内存中比对密文 / hash / 签名。

### 4.2 控制台日志

每个case以 `************ test <algo> ************` 起，成功时打印 `************ test <algo> success ************`，失败时打印 `************ test <algo> failed ************`。

### 4.3 正确性判断

满足下面条件视为通过：
1. 控制台无 `Error:` 行，且出现 `test <algo> success`。

sample_cipher执行示例如下

![Alt text](figures/image.png)

case 7 在未填密钥前**预期失败**：打印 `Please implement this function to get rsa3072 key!!!`。需修改 `sample_rsa.c` 中 `get_rsa3072_key` 和 `get_rsa4096_key`（实现位于 `sample_utils.c`），填入真实 `priv_key` 和`pub_key`后重编再次运行。
