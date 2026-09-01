本目录为芯片软件解决方案相关，包括`lib`库，驱动源码，头文件等。

```shell
├── config					# 配置定义
│   ├── clang				# clang工具链对应的配置文件
│   └── gcc					# gcc工具链对应的配置文件
├── drivers					# SDK驱动
│   ├── common				# 公共驱动模块
│   ├── interdrv			# 内部设备驱动，例如 mipi-tx mipi-rx irq等
│   ├── mpp					# 媒体驱动
│   └── osal				# 操作系统接口适配层
├── include					# 对外头文件
├── libs					# lib库
│   ├── glibc				# 基于glibc lib 库
│   └── musl				# 基于musl lib 库
├── osdrv					# BSP相关，编译 uboot、kernel
│   ├── Makefile
│   ├── components
│   ├── readme_cn.txt
│   ├── readme_en.txt
│   └── tools
├── platform                # 平台库依赖，当前是华为安全函数库
├── middleware              # 基于SDK接口提供的通用平台，用于支撑多芯片平台开发，提供录像、播放器、文件封装、文件管理日志等核心组件lib库和头文件
└── README.md
```

