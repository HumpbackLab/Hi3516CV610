# Hi3516CV610工具说明

本文档对 Hi3516CV610相关的工具简介和下载说明，包含音频质量调试、图像质量调试、SVP NPU 模型转换与推理、单板烧写等工具。详细使用方法请参考 `docs/zh-CN/tools` 下对应的使用指南。

## 工具说明

### AQTools（音频质量调试工具）

AQTools工具用于辅助调试人员进行音频效果及差异化调节，覆盖音频算法参数在线调试与效果评估，工具包下载后包含如下部分，说明如下（xxx为版本号的指代，下同）：

* `pc/AQTools_Vxxx.zip`：PC 端调试工具：与板端 AQ 配合完成音频效果调试。

* `board/Hi3516CV610_AQ_Vxxx.tgz`：板端 AQ 调试组件，部署于单板提供音频调试接口。

* `board/Hi3516CV610_AQ_ext_api_Vxxx.tgz`：此包用于将AQTools工具部分功能编译到用户业务中的小型化场景。

| 版本       | 下载链接                                                                                          | 备注 |
| :------- | :-------------------------------------------------------------------------------------------- | :- |
| 1.2.22.1 | [下载地址](https://gitcode.com/HiSpark/Hi3516CV610/releases/download/Tools_V1.0.1/AQTools.tar.gz) |    |

参考文档：`docs/zh-CN/tools/AQTools/音频质量调试工具使用指南`

### PQTools（图像质量调试工具）

PQTools工具辅助调试人员进行图像效果及差异化调节，支持在线调参、点播抓帧、流媒体预览等，工具包下载后包含如下部分，说明如下：

* `pc/PQTools_Vxxx.zip`：PC 端图像质量调试工具。

* `pc/PQStream_Vxxx.zip`：PC 端点播流工具，配合 PQTools 实现图像数据抓灌与预览。

* `board/Hi3516CV610_PQ_Vxxx.tgz`：板端 PQ 调试组件，部署于单板提供图像调试接口。

* `board/Hi3516CV610_PQ_ext_api_Vxxx.tgz`：此包用于将PQTools工具部分功能编译到用户业务中的小型化场景。

* `board/readme.txt`：板端 PQ 部署与 ini 配置注意事项（含场景限制、抓灌数据配置说明）。

| 版本       | 下载链接                                                                                               | 备注 |
| :------- | :------------------------------------------------------------------------------------------------- | :- |
| 1.2.60.2 | [下载地址](https://gitcode.com/HiSpark/Hi3516CV610/releases/download/Tools_V1.0.1/PQTools.tar.gz)      |    |
| 1.2.60.4 | [下载地址](https://gitcode.com/HiSpark/Hi3516CV610/releases/download/Tools_V2.1.0_Beta/PQTools.tar.gz) |    |

参考文档：`docs/zh-CN/tools/PQTools/图像质量调试工具使用指南`

### SVP_NPU（神经网络处理单元工具）

SVP_NNN PC 发布包，用于将开源框架模型（Caffe、ONNX 等）转换为 NPU 支持的离线模型，并在 PC 或单板上完成推理。包内集成 ATC、AMCT、MindCmd 等子工具，工具包下载后包含如下部分，说明如下：

* `SVP_NNN_PC_Vxxx.11.tgz`：PC 端 SVP NNN 发布包，解压后包含：

  * **ATC（Advanced Tensor Compiler）**：模型转换工具，将原始网络转换为离线模型，支持算子调度优化、权值重排、内存优化等。

  * **AMCT（Advanced Model Compression Toolkit）**：模型量化压缩工具，支持 Caffe、PyTorch 框架。

  * **MindCmd**：命令行工具，支持一键推理、数据预处理、模型压缩/转换、仿真推理、上板推理、精度比对、性能分析等。

  * **SVP ACL**：基于 C 语言的图像分析应用开发 API 库。

| 版本     | 下载链接                                                     | 备注 |
| :------- | :----------------------------------------------------------- | :--- |
| 5.0.3.11 | [下载地址](https://gitcode.com/HiSpark/Hi3516CV610/releases/download/Tools_V1.0.1/SVP_PC.tar.gz) |      |
| 5.0.3.14 | [下载地址](https://gitcode.com/HiSpark/Hi3516CV610/releases/download/Tools_V2.1.0_Beta/SVP_PC.tar.gz) |      |
| 5.0.3.17 | [下载地址](https://gitcode.com/HiSpark/Hi3516CV610/releases/download/Tools_V2.2.0_Beta/SVP_PC_V5.0.3.17.rar) |      |

参考文档：`docs/zh-CN/tools/SVP_NPU/`（含快速上手、ATC、AMCT、MindCmd、应用开发、驱动安装等指南）

### ToolPlatform（烧录工具）

集成 BurnTool 等工具的烧录平台，提供统一的工具启动与管理界面，工具包下载后包含如下部分，说明如下：

* `ToolPlatform-CAM-xxx-win32-x86_64.zip`：Windows 端工具平台，集成：

  * **BurnTool**：单板烧写工具，支持空板烧写 boot、按地址烧写镜像、一键烧写全部镜像等场景。

| 版本     | 下载链接                                                                                               | 备注 |
| :----- | :------------------------------------------------------------------------------------------------- | :- |
| 5.7.14 | [下载地址](https://gitcode.com/HiSpark/Hi3516CV610/releases/download/Tools_V1.0.1/ToolPlatform.tar.gz) |    |

参考文档：`docs/zh-CN/tools/ToolPlatform/`（含 ToolPlatform 平台使用指南与 BurnTool 烧写指南）



### TinyML（自动启机学习工具）

TinyML包含库和文件，提供端侧芯片的自动机器学习相关接口。



| 版本       | 下载链接                                                                                              | 备注 |
| :------- | :------------------------------------------------------------------------------------------------ | :- |
| 1.1.2.23 | [下载地址](https://gitcode.com/HiSpark/Hi3516CV610/releases/download/Tools_V2.1.0_Beta/TinyML.tar.gz) |    |

