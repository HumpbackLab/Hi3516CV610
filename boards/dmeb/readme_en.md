# BSP Top-Level Makefile Usage

## Overview

1. Since there are many dependency components for compiling a ROOTFS in Makefile, it is not guaranteed that a separately compiled ROOTFS is available. `make all` compiler is recommended.

2. uboot, kernel can be compiled separately.

3. This readme describes hi3516cv610.

4. This directory supports the `arm-openeuler-linux-musleabi` 32bit toolchain for compilation.

5. During overall compilation, configure `LIB_TYPE=musl`.

6. During separate compilation, configure `CROSS_COMPILE=arm-openeuler-linux-musleabi-`.

7. The `KOL=1` parameter needs to be added for compiling the KOL version. Note: Currently, the KOL version does not support the release version and eMMC media. When compiling the KOL version, the DEBUG parameter must be set to `DEBUG=1`.

8. Taking the musl cross toolchain compilation command as an example.

***

## Compilation Commands

### (1) Compile the entire bsp directory

```shell
make all
```

Default compilation:

```shell
make BOOT_MEDIA=spi LIB_TYPE=musl DEBUG=0 all
```

**Compilation parameter description:**

| Parameter          | Description                                                                                                       |
| ------------------ | ----------------------------------------------------------------------------------------------------------------- |
| `BOOT_MEDIA`&#x20; | Defaults to `spi` boot. Options: `emmc`, `spi_nand`                                                               |
| `LIB_TYPE`         | Defaults to musl compilation.                                                                                     |
| `CHIP`             | Defaults to hi3516cv610, can be optionally changed to hi3516cv610 or hi3516cv608.                                 |
| `DEBUG`            | Defaults to `DEBUG=0` to compile the release version of the system image. `DEBUG=1` to compile the debug version. |

OS image files will be built to the `bsp/pub` directory.

### (2) Clear all compiled files under bsp directory

```shell
make clean
```

### (3) Completely remove all compiled files and generated images

```shell
make distclean
```

### (4) Separately compile kernel

```shell
make kernel -j
```

**To modify the config configuration and recompile the kernel image:**

1. Go to the `open_source/linux/linux-5.10.y` directory and run:

   ```shell
   make ARCH=arm CROSS_COMPILE=arm-openeuler-linux-musleabi- menuconfig
   ```

   Modify the config file.

2. Generate the defconfig file:

   ```shell
   make ARCH=arm CROSS_COMPILE=arm-openeuler-linux-musleabi- savedefconfig
   ```

3. Copy the generated defconfig file as a new deconfig file:

   ```shell
   cp defconfig arch/arm/configs/hi3516cv610_new_defconfig
   ```

4. Go to the bsp directory and run:

   ```shell
   make KERNEL_CFG=hi3516cv610_new_defconfig kernel
   ```

   > Note: Add argument `BOOT_MEDIA=emmc` if boot media is eMMC.

### (5) Separately compile non-secure boot image

```shell
make gslboot_build -j
```

If you are not using the default boot table, you need to copy the table to `tools/pc/boot_tools` and add the parameter `REGBIN_XLSM` to specify the boot table when compiling the boot. For example, run the following command in `bsp/` directory:

```shell
make gslboot_build REGBIN_XLSM=xxxx.xlsm -j
```

### (6) Build file system image (take hi3516cv610 for example)

After compiling the entire bsp directory, the compiled file system and default file system images will be generated in the `bsp/pub/` directory. If the specifications of the startup media used by the user do not match the default file system images, the file system images can be made according to the specifications of the startup media on the single board.

#### SPI Flash (jffs2 format)

Filesystem images of jffs2 format are available for SPI flash. While making jffs2 image, you need to specify the SPI flash block size. The flash block size will be printed when uboot runs. Run `mkfs.jffs2` first to get the right parameters from its printed information.

Here the block size is 64KB, for example:

```shell
./bsp/pub/bin/pc/mkfs.jffs2 \
  -d bsp/pub/rootfs_musl_arm \
  -l -e 0x10000 \
  -o bsp/pub/rootfs_hi3516cv610_64k.jffs2
```

#### NAND Flash (ubifs format)

UBIFS format image is available for NAND flash. Pagesize and blocksize of NAND flash are needed when making UBIFS image. This information will be printed when uboot starts.

The following example is 2KB page size, 128KB block size:

```shell
./bsp/tools/pc/ubi_sh/mkubiimg.sh \
  hi3516cv610 2k 128k \
  bsp/pub/rootfs_musl_arm 32M \
  bsp/pub/bin/pc
```

#### eMMC (ext4 format)

Taking 96MB image as an example (need to prepare `rootfs_hi3516cv610_96M.ext4`, `rootfs_musl_arm`, `populate-extfs.sh`):

```shell
dd if=/dev/zero of=bsp/pub/hi3516cv610_emmc_image_musl/rootfs_hi3516cv610_96M.ext4 bs=512 count=196608
```

> Note: 196608 = 96 * 1024 * 1024 / 512

```shell
./bsp/pub/bin/pc/mkfs.ext4 bsp/pub/hi3516cv610_emmc_image_musl/rootfs_hi3516cv610_96M.ext4
```

Enter directory `open_source/e2fsprogs/out/pc/contrib`:

```shell
./populate-extfs.sh \
  ../../../../../smp/a7_linux/source/bsp/pub/rootfs_musl_arm \
  ../../../../../smp/a7_linux/source/bsp/pub/hi3516cv610_emmc_image_musl/rootfs_hi3516cv610_96M.ext4
```

***

## Notes

### 1. Copying source package in Windows

Executable files in Linux may become non-executable after copying them to somewhere else under Windows, and result in source code cannot be compiled. Many symbolic link files will be generated in the source package after compiling the u-boot or the kernel. The volume of the source package will become very big, because all the symbolic link files are turning out to be real files in Windows. **DO NOT copy source package in Windows.**

### 2. Floating-point unit and NEON

This chip has a floating-point unit and NEON. The libraries in the file system are compiled with hard floating-point and NEON using a compatible soft floating-point calling interface. Therefore, users should note that all code on this chip board needs to add the following items in the Makefile during compilation: `-mcpu=cortex-a7`, `-mfloat-abi=softfp`, and `-mfpu=neon-vfpv4`.

For example, for A7:

```makefile
CFLAGS   += -mcpu=cortex-a7 -mfloat-abi=softfp -mfpu=neon-vfpv4
CXXFLAGS += -mcpu=cortex-a7 -mfloat-abi=softfp -mfpu=neon-vfpv4
```

