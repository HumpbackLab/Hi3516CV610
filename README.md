
# 项目介绍
本目录为Hi3516CV610的SDK解决方案，提供多媒体处理基本功能，主要功能有：音视频采集、音视频编解码、音视频输出、视频前处理、日志系统等。
本次发布beta版本，仅提供基础通路：视频采集-视频编码，可参考samples/mpp/vie的示例进行试用，更完整的功能将会在后续版本中陆续推出。
如果您有任何问题，请在社区提交issue，我们会及时处理。

## 目录结构说明
```shell
.
└── CV610
    ├── boards                                      # 板级支持，开发板相关配置（例如设备树、patch等）
    │   ├── dmeb                                    # 610demo 板相关内容
    │   └── README.md                               # 对各个板级支持的说明
    ├── build                                       # 构建总入口
    │   ├── README.md                               # 构建说明
    │   └── Makefile                                # 构建Makefile
    ├── docs                                        # 文档资料
    │   ├── README.md                               # 文档资料说明
    │   └── soc                                     # 芯片文档
    ├── licenses                                    # 开源许可文档存放目录
    ├── NOTICE                                      # 开源使用说明
    ├── LICENSE                                     # 开源LICENSE说明
    ├── output                                      # 构建结果目录
    │   ├── dmeb                                    # 单板构建镜像（uboot kernel等）
    │   └── mpp                                     # 媒体驱动构建结果
    ├── prebuilts                                   # 构建工具链
    ├── README.md                                   # 项目总体说明
    ├── samples                                     # 样例
    │   ├── mpp                                     # 媒体驱动使用样例
    │   └── README.md                               # 样例目录说明
    ├── scripts                                     # 构建脚本和配置
    ├── soc                                         # 芯片SDK
    │   ├── config                                  # 配置文件
    │   ├── drivers                                 # 媒体驱动/库对应的源码
    │   ├── include                                 # SDK对外头文件
    │   ├── libs                                    # SDK对外库
    │   ├── platform                                # 平台依赖
    │   └── README.md                               # SDK目录说明
    ├── third_party                                 # 三方开源软件，提供配置指导和定制补丁
    │   ├── busybox
    │   ├── gzip
    │   ├── linux
    │   └── u-boot
    └── tools                                       # 工具目录
        ├── README.md
        └── ToolPlatform

```

## 代码下载编译

- 代码主仓下载
```shell
git clone https://gitcode.com/HiSpark/Hi3516CV610_INNER.git
```

- 代码子仓下载
```shell
cd Hi3516CV610_INNER
git submodule init
git submodule update
```

- 代码编译

```shell
# 编译uboot/kernel/文件系统镜像
cd boards/dmeb
make LIB_TYPE=musl CHIP=hi3516cv610 all -j

# 编译媒体驱动，编译结果在output/mpp/ko
cd soc/drivers
make

# 编译sample，编译结果在samples/mpp/vie/sample_vie
cd samples/mpp/vie
make
```
> 如果需要使用串口烧写，编译 uboot/kernel/文件系统镜像 时，请使用 `make LIB_TYPE=musl CHIP=hi3516cv610 DEBUG=1 all -j`


## 许可证说明

本项目采用多许可证组合方式，具体如下：

### 1. 项目许可证

- **Apache License 2.0**
  - 适用于本SDK的用户态代码和组件，包括`samples/mpp`、`soc/config`、`soc/drivers/mpp/cbb/isp`、`soc/drivers/osal/src/linux/userspace`、`boards/dmeb`、`soc/include`。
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
