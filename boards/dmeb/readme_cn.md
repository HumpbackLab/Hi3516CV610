# BSP 顶层 Makefile 使用说明

## 基本说明

1. 由于 Makefile 中文件系统编译依赖组件较多，不能保证单独编译的文件系统可用，建议采用 `make all` 编译。

2. 可单独编译 uboot、kernel。

3. 本 readme 针对 hi3516cv610 进行说明。

4. 本目录支持使用 `arm-openeuler-linux-musleabi` 32bit 工具链进行编译。

5. 总体编译时，请配置 `LIB_TYPE=musl`。

6. 单独编译时，请配置 `CROSS_COMPILE=arm-openeuler-linux-musleabi-`。

7. 编译 KOL 版本需要加上 `KOL=1` 的参数。注意：KOL 版本暂时不支持 release 版本和 emmc 介质，编译 KOL 版本时参数必须要有 `DEBUG=1`。

8. 以下以 musl 交叉工具链编译命令为例。

***

## 编译命令

### (1) 编译整个 bsp 目录

```shell
make all
```

默认编译：

```shell
make LIB_TYPE=musl CHIP=hi3516cv610 DEBUG=0 all
```

**编译参数说明：**

| 参数           | 说明                                                                    |
| ------------ | --------------------------------------------------------------------- |
| `BOOT_MEDIA` | 默认 `spi` 启动，可选 `emmc`；nand 介质需传入 `spi_nand`                           |
| `LIB_TYPE`   | 默认为 musl 编译                                                           |
| `CHIP`       | 默认为 hi3516cv610，可选择 hi3516cv610 或 hi3516cv608 编译，即 `CHIP=hi3516cv610` |
| `DEBUG`      | 默认为 `DEBUG=0`，表示编译 release 版本系统镜像。可选择为 `DEBUG=1`，即编译 debug 版本系统镜像     |

编译完成后，`bsp/pub` 目录下文件即为所编译小系统镜像。

### (2) 清除整个 bsp 目录的编译文件

```shell
make clean
```

### (3) 彻底清除整个 bsp 目录的编译中间文件

```shell
make distclean
```

### (4) 单独编译 kernel image

```shell
make kernel
```

**修改 config 配置，重编 kernel 镜像的方法：**

1. 进入 `open_source/linux/linux-5.10.y` 目录，执行：

   ```shell
   make ARCH=arm CROSS_COMPILE=arm-openeuler-linux-musleabi- menuconfig
   ```

   修改 config 配置。

2. 执行以下命令生成 defconfig 文件：

   ```shell
   make ARCH=arm CROSS_COMPILE=arm-openeuler-linux-musleabi- savedefconfig
   ```

3. 将生成的 defconfig 文件拷贝为新的 deconfig 文件：

   ```shell
   cp defconfig arch/arm/configs/hi3516cv610_new_defconfig
   ```

4. 进入 bsp 目录，重新执行：

   ```shell
   make KERNEL_CFG=hi3516cv610_new_defconfig kernel
   ```

   > 注：eMMC 介质需加上 `BOOT_MEDIA=emmc` 参数。

### (5) 单独编译非安全启动镜像

```shell
make gslboot_build -j
```

如果没有使用默认表格，需要把表格拷贝到 `tools/pc/boot_tools`，在编译 boot 时加参数 `REGBIN_XLSM` 指定表格，如在 `bsp/` 目录下执行：

```shell
make gslboot_build REGBIN_XLSM=xxxx.xlsm -j
```

### (6) 制作文件系统镜像（以 hi3516cv610 为例）

在 `bsp/pub/` 中有已经编译好的文件系统，因此无需再重复编译文件系统，只需要根据单板上启动介质的规格型号制作文件系统镜像即可。

#### SPI Flash (jffs2 格式)

SPI flash 使用 jffs2 格式的镜像，制作 jffs2 镜像时，需要用到 SPI flash 的块大小。这些信息会在 uboot 启动时打印出来。建议使用时先直接运行 `mkfs.jffs2` 工具，根据打印信息填写相关参数。

下面以块大小为 64KB 为例：

```shell
./bsp/pub/bin/pc/mkfs.jffs2 \
  -d bsp/pub/rootfs_musl_arm \
  -l -e 0x10000 \
  -o bsp/pub/rootfs_hi3516cv610_64k.jffs2
```

#### NAND Flash (ubifs 格式)

NAND flash 使用 ubifs 格式的镜像，制作 ubifs 镜像时，需要用到 NAND flash 的 pagesize 和 blocksize。这些信息会在 uboot 启动时打印出来。

下面以 2KB pagesize、128KB block size 为例：

```shell
./bsp/tools/pc/ubi_sh/mkubiimg.sh \
  hi3516cv610 2k 128k \
  bsp/pub/rootfs_musl_arm 32M \
  bsp/pub/bin/pc
```

#### eMMC (ext4 格式)

以 96MB 镜像为例（需要准备 `rootfs_hi3516cv610_96M.ext4`、`rootfs_musl`、`populate-extfs.sh`）：

```shell
dd if=/dev/zero of=bsp/pub/hi3516cv610_emmc_image_musl/rootfs_hi3516cv610_96M.ext4 bs=512 count=196608
```

> 备注：196608 = 96 * 1024 * 1024 / 512

```shell
./bsp/pub/bin/pc/mkfs.ext4 bsp/pub/hi3516cv610_emmc_image_musl/rootfs_hi3516cv610_96M.ext4
```

进入 `open_source/e2fsprogs/out/pc/contrib`：

```shell
./populate-extfs.sh \
  ../../../../../smp/a7_linux/source/bsp/pub/rootfs_musl_arm \
  ../../../../../smp/a7_linux/source/bsp/pub/hi3516cv610_emmc_image_musl/rootfs_hi3516cv610_96M.ext4
```

***

## 注意事项

### 1. Windows 下复制源码包

在 Windows 下复制源码包时，Linux 下的可执行文件可能变为非可执行文件，导致无法编译使用。u-boot 或内核下编译后，会有很多符号链接文件，在 Windows 下复制这些源码包，会使源码包变得巨大，因为 Linux 下的符号链接文件变为 Windows 下实实在在的文件，导致源码包膨胀。因此使用时请注意不要在 Windows 下复制源代码包。

### 2. 浮点运算单元和 NEON

此芯片具有浮点运算单元和 NEON。文件系统中的库是采用兼容软浮点调用接口的硬浮点和 NEON 编译而成，因此请用户注意，所有此芯片板端代码编译时需要在 Makefile 里面添加选项 `-mcpu=cortex-a7`、`-mfloat-abi=softfp` 和 `-mfpu=neon-vfpv4`。

例如，对于 A7：

```makefile
CFLAGS   += -mcpu=cortex-a7 -mfloat-abi=softfp -mfpu=neon-vfpv4
CXXFLAGS += -mcpu=cortex-a7 -mfloat-abi=softfp -mfpu=neon-vfpv4
```

