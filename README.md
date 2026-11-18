
# 项目介绍
本代码仓为非正式发布版，当前为beta测试版，提供Hi3516CV610 的 SDK 解决方案用于尝鲜体验。提供多媒体处理基本功能，主要功能有：音视频采集、音视频编解码、音视频输出、视频处理、智能处理、日志系统等，以及对应sample示例。可以参考《[版本说明](https://gitcode.com/HiSpark/Hi3516CV610/blob/main/docs/docs-zh-CN/overall-architecture/%E7%89%88%E6%9C%AC%E8%AF%B4%E6%98%8E.md)》获取更多规格和功能支持信息，参考《[Hi3516CV610 FAQ](https://gitcode.com/HiSpark/Hi3516CV610/blob/main/docs/docs-zh-CN/FAQ/Hi3516CV610%20FAQ.md)》查询使用过程中的问题。

如果您有其他任何问题，请在社区提交issue，我们会及时处理。

## 目录结构说明
```shell
.
└── CV610
    ├── boards                                      # 板级支持，开发板相关配置（例如设备树、patch等）
    │   ├── dmeb                                    # 610 demo 板相关内容
    │   └── README.md                               # 对各个板级支持的说明
    ├── build                                       # 构建总入口
    │   ├── README.md                               # 构建说明
    │   ├── build.sh                                # 构建脚本
    │   └── scripts                                 # 构建脚本和配置
    ├── docs                                        # 文档资料
    │   ├── README.md                               # 文档资料说明
    ├── licenses                                    # 开源许可文档存放目录
    ├── NOTICE                                      # 开源使用说明
    ├── LICENSE                                     # 开源LICENSE说明
    ├── output                                      # 构建结果目录
    │   ├── dmeb                                    # 单板构建镜像（uboot kernel等）
    │   └── mpp                                     # 媒体驱动构建结果
    ├── prebuilts                                   # 构建工具链
    ├── README.md                                   # 项目总体说明
    ├── examples                                    # 样例
    │   ├── mpp                                     # 媒体驱动使用样例
    │   └── README.md                               # 样例目录说明
    ├── soc                                         # 芯片SDK
    │   ├── config                                  # 配置文件
    │   ├── drivers                                 # 媒体驱动/库对应的源码
    │   ├── include                                 # SDK对外头文件
    │   ├── libs                                    # SDK对外库
    │   ├── platform                                # 平台依赖
    │   └── README.md                               # SDK目录说明
    ├── open_source                                 # 开源软件，提供配置指导和定制补丁
    │   ├── busybox
    │   ├── gzip
    │   ├── linux
    │   └── u-boot
    ├── vendor                                      # 存放合作厂商的开发板硬件和软件资料，包含案例代码、硬件原理图、案例开发指南文档
    └── tools                                       # 工具目录
        ├── README.md
        └── ToolPlatform
        └── PQTools
        └── SVP_NPU
        └── AQTools
```

## 代码下载编译

### 代码下载

- 代码主仓下载
```shell
git clone https://gitcode.com/HiSpark/Hi3516CV610.git
```

- 代码子仓下载
```shell
cd Hi3516CV610
git submodule init
git submodule update
```

### 代码编译

- #### 全量编译

  可以使用如下命令全量编译，编译产物包括`boot`、`kernel`、`rootfs`、`mpp`驱动以及`mpp sample`。

  ```shell
  cd build
  ./build.sh dmeb all
  ```

  编译产物在`output/dmeb/`目录下，包含如下子目录：

  ```shell
  .
  ├── image		# boot/kernel/rootfs编译结果
  ├── ko			# mpp内核态驱动编译结果
  └── sample		# mpp sample的编译结果
  ```

- #### 单独编译

  也可以将`boot/kernel/rootfs`、`ko`和`sample`单独编译，适用于改动其中部分后，针对改动部分进行编译。

  ```shell
  cd build
  ./build.sh dmeb boot              # 编译 uboot/kernel/文件系统
  ./build.sh dmeb sample            # 编译 sample
  ./build.sh dmeb ko                # 编译 ko
  ```

- #### `DEBUG`模式

  在日常开发过程中，经常涉及到串口烧录，需要使用`DEBUG`模式，因此要在编译中加`debug`参数，主要是涉及到`uboot`/`kernel`。

  ```shell
  cd build
  ./build.sh dmeb boot debug		# 编译 uboot/kernel/文件系统(debug模式) 
  ```

- #### `lib`库和`ko`打包到文件系统

  默认情况下，`mpp`的内核态驱动`ko`和用户态`lib`库是不打包到文件系统的，如果需要打包到文件系统，需要指定`pack`参数。

  它会做如下几个事情：

  1、将`ko`和`lib`库分别打包到文件系统的`/ko`和`/usr/lib`下

  2、将媒体服务进程`sdk_server`（用于提供媒体服务）和`sample_vie`打包到文件系统的`/usr/bin`下

  3、在系统启动最后，将`ko`插入到系统，将`sdk_server`进程拉起来，为应用程序运行做好准备

  ```shell
  cd build
  ./build.sh dmeb all debug pack    # 全量编译 (debug) 并打包到文件系统
  ```

日常调试命令推荐

```shell
cd build
./build.sh dmeb all debug pack
```



## 支持开发板

| 开发板名称            | 资料下载链接                                                 | 获取方式 | 开发板介绍                                                   |
| :-------------------- | :----------------------------------------------------------- | :------- | :----------------------------------------------------------- |
| Sunniwell CV610 DevBoard 生态开发套件 | [硬件使用指南](https://docs.hisilicon.com/projects/hi_aiot_solution/master/hardware-guide/hi3516cv610/sunniwell-cv610/product-introduction.html) | [获取渠道](https://docs.hisilicon.com/projects/hi_aiot_solution/master/hardware-guide/hi3516cv610/sunniwell-cv610/product-introduction.html#%E8%B4%AD%E4%B9%B0%E6%B8%A0%E9%81%93)   | Sunniwell CV610 DevBoard 生态开发套件（生态板）采用海思Hi3516CRNCV610媒体处理芯片（双核ARM Cortex-A7@950MHz，内置128MB DDR3）。通过串口与网口连接PC，可构建基础开发环境；并可扩展无线、屏显及Sensor等模块，系统展示芯片多媒体功能与丰富接口，为客户提供硬件设计参考，有效缩短开发周期。 |

本代码仓编译镜像基于开发板主板提供基础功能，相关扩展板功能的使用可以参考[aiot](https://gitcode.com/HiSpark/hi_aiot_solution)仓库。

## 支持Sensor列表

| Sensor          | 简介                                                         | resolution   | WDR mode | FPS  | source |
| --------------- | ------------------------------------------------------------ | ------------ | -------- | ---- | ------ |
| HY006-3814-0011 | 这是一款MIPI接口的CMOS图像传感器，在海思Hi3516CV610平台上作为默认双目sensor使用（sns0、sns1均配置为该型号），驱动库为libsns_hy006_3814_0011。 | 2560x1440@30<br>1920x1080@30 | linear | 2.5-30 |[驱动代码](https://gitcode.com/HiSpark/Hi3516CV610/tree/main/soc/drivers/mpp/cbb/isp/user/sensor/hi3516cv610/hy006_3814_0011)|



## 快速运行

可以参考[快速上手指南](https://gitcode.com/HiSpark/Hi3516CV610/blob/main/docs/docs-zh-CN/get-started/%E5%BF%AB%E9%80%9F%E5%90%AF%E5%8A%A8/%E5%BF%AB%E9%80%9F%E4%B8%8A%E6%89%8B%E6%8C%87%E5%8D%97.md)来快速将第一个媒体样例在开发板上运行起来，快速上手指南以sample_vie为例演示了图像采集到编码的完整通路。


## 许可证说明

本项目采用多许可证组合方式，具体如下：

### 1. 项目许可证

- **Apache License 2.0**
  - 适用于本SDK的用户态代码和组件，包括`examples/mpp`、`soc/config`、`soc/drivers/mpp/cbb/isp`、`soc/drivers/osal/src/linux/userspace`、`boards/dmeb`、`soc/include`。
  - 详细许可证内容请参见 [licenses/Apache License 2.0.txt](licenses/Apache%20License%202.0.txt)

- **GPL v2**
  - 适用于本SDK的内核态代码和组件，包括`soc/drivers/mpp/cbb/sysd`、`soc/drivers/common`、`soc/drivers/interdrv`、`soc/drivers/osal/src/linux/kernel`。
  - 详细许可证内容请参见 [licenses/GPLv2.txt](licenses/GPLv2.txt) |

- **End User License Agreement (EULA)**
  - 适用于本项目二进制库的使用条款，包括`soc/drivers/libs`。
  - 详细协议内容请参见 [licenses/End User License Agreement.txt](licenses/End%20User%20License%20Agreement.txt)

- **CC-BY-4.0**
  - 适用于本项目的文档，包括`docs`。
  - 详细协议内容请参见[licenses/CC-BY-4.0.txt](licenses/CC-BY-4.0.txt)

### 2. 开源组件许可证

本SDK包含的第三方开源软件组件采用各自的许可证，详细信息请参见 [NOTICE](NOTICE) 文件。常用开源许可证包括：

| 许可证 | 文件位置 |
|--------|----------|
| GPL v2 | [licenses/GPLv2.txt](licenses/GPLv2.txt) |
| Apache License 2.0 | [licenses/Apache License 2.0.txt](licenses/Apache%20License%202.0.txt) |
| CC-BY-4.0 | [licenses/CC-BY-4.0.txt](licenses/CC-BY-4.0.txt) |
| Mulan PSL v2 | [licenses/Mulan PSL v2.txt](licenses/Mulan%20PSL%20v2.txt) |

### 4. 主要开源组件

本项目使用了以下开源软件（完整列表请参见NOTICE文件）：

- **U-Boot** - GPL v3
- **Linux Kernel** - GPL v2
- **BusyBox** - GPL v2
- **gzip** - GPL v3

### 5. 许可证冲突处理

如果本许可证与第三方开源组件的许可证存在冲突，以第三方开源组件的许可证条款为准。

### 6. 完整许可证文本

请参阅项目根目录下的 [LICENSE](LICENSE) 文件获取完整的许可证信息。
