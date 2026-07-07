# 开发环境搭建总览

本文介绍Windows和Linux系统的 **Hi3516CV610** 平台开发环境搭建。提供docker和非docker两种编译调试环境方案，均支持：

- TFTP 连接
- USB 串口调试

---

## 工程目录结构

```
开发环境搭建/
├── README.md                                                      # 本文件（入口总览）
├── images/                                                        # README 所用图片
│
├── Docker/                                                        # 方案一：Docker开发环境
│   ├── docker环境指南.md                                           
│   └── scripts/
│       ├── Install-Windows-WSL2-Ubuntu2204-Docker.ps1             # windows系统Docker开发环境安装脚本
│       └── Windows搭建环境指南(wsl2+Ubuntu+Docker).md               # 脚本使用说明
│
└── NoDocker/                                                        # 方案二：非 Docker开发环境
    ├── 非docer环境指南.md               
    └── scripts/
        └── Install-Windows-WSL2-Ubuntu2204.ps1                   # windows系统Ubuntu开发环境安装脚本
```

---

## 选择方案

| | 方案一： Ubuntu + Docker | 方案二：Ubuntu（非 Docker） |
|---|---|---|
| **编译环境** | Docker 容器（wukun 镜像） | WSL/Linux 系统直接安装 |
| **依赖** | Docker 守护进程常驻 | 无需 Docker |
| **宿主机** | Windows（WSL2）或 Linux | Windows（WSL2）或 Linux |
| **易用性** | 独立完整的开发环境 | 需要单独安装开发依赖工具 |

---

## 方案一：Ubuntu + Docker

目录：[Docker/](Docker/)

![方案一架构](images/image-20260521210452988.png)

### 文档

| 文档 | 说明 |
|------|------|
| [使用脚本搭建环境指南](Docker/scripts/Windows搭建环境指南%28wsl2+Ubuntu+Docker%29.md) | 脚本安装流程图文说明 |
| [使用 Docker 搭建环境指南](Docker/docker环境指南.md) | 逐步手动操作，适合排查问题 |

### 环境构成

```
Windows
└── WSL2（Ubuntu 22.04）
    └── Docker 容器（wukun:1.1.0）
        ├── ARM 交叉编译器
        ├── TFTP 服务（UDP 69）
        └── picocom（串口工具）
            ↕ USB 串口透传（usbipd-win）
            开发板
```

---

## 方案二：Ubuntu（非 Docker）

目录：[NoDocker/](NoDocker/)

![方案二架构](images/image-20260521210706378.png)

### 文档

| 文档 | 说明 |
|------|------|
| [搭建环境指南](NoDocker/非docer环境指南.md) | Windows（WSL）和 Linux 宿主机均适用 |

### 环境构成

```
Windows / Linux
└── WSL2 Ubuntu-aiot-22.04  /  Linux 系统
    ├── ARM 交叉编译器（/opt/linux/x86-arm/）
    ├── Rust 工具链
    ├── TFTP 服务（tftpd-hpa，UDP 69）
    └── picocom（串口工具）
        ↕ USB 串口透传（usbipd-win，Windows 专用）
        开发板
```

---
