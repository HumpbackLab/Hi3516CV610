## 非docker编译环境手动搭建指南

### 一、总体

本方案适用于 HiSilicon Hi3516CV610 平台（hi_aiot_solution 工程）的编译与调试环境搭建，**不依赖 Docker**。

本文档同时适用于以下两种宿主机环境，按需选择：

| 环境 | 操作路径 |
|------|----------|
| **Windows 宿主机** | 需要参照第三节完成 WSL2 + Ubuntu安装，然后配置Ubuntu下开发环境。WSL2 + Ubuntu安装建议使用安装脚本scripts\setup_ubuntu_aiot.ps1 |
| **Linux 宿主机**（需 root 权限） | **跳过第三节**（WSL2 安装）、**跳过第五节**（串口透传由 USB 直通，无需额外配置），其余章节中标注了 Linux 差异的步骤按说明操作 |

两种环境最终均提供：

- ARM 交叉编译器（arm-v01c02-linux-musleabi-gcc，GCC 10.3.0）
- TFTP 服务（开发板可直接从主机下载编译产物）
- USB 串口连接（picocom 连接开发板）
- Rust 工具链（含 arm-unknown-linux-musleabi 目标）

> **说明：** 文档中凡标注「PowerShell（管理员）」的命令，均需在 Windows 搜索栏搜索 PowerShell，右键选择「以管理员身份运行」后执行。标注「WSL 终端（root）」的命令，则是在进入 WSL 后的 Ubuntu bash 中执行。

---

### 二、准备工作

> **Linux 宿主机**只需完成第 3 条，第 1、2 条为 Windows 专用。

1. **【Windows】** 以**管理员身份**运行 PowerShell（后续所有 Windows 端命令均在此窗口执行）

2. **【Windows】提前下载 Ubuntu 22.04 系统文件**（推荐，避免国内网络下载失败）：
   - 浏览器打开：`https://mirrors.aliyun.com/ubuntu-releases/22.04/`
   - 下载文件：`ubuntu-22.04.5-wsl-amd64.wsl`
   - 保存到：`D:\ubuntu-22.04.5-wsl-amd64.wsl`

3. 准备好 ARM 交叉编译器压缩包（`.tar.gz` 格式）备用
   - **Windows**：放到任意本地路径（如 `D:\tools\`）
   - **Linux**：放到任意本地路径（如 `/opt/tools/`）

---

### 三、安装 WSL2+Ubuntu（Linux 宿主机跳过本节）

#### 3.1 启用 Windows 功能

```powershell
dism.exe /online /enable-feature /featurename:Microsoft-Windows-Subsystem-Linux /all /norestart
dism.exe /online /enable-feature /featurename:VirtualMachinePlatform /all /norestart
```

执行后**重启计算机**，重启后继续：

```powershell
# 设置 WSL2 为默认版本
wsl --set-default-version 2
```

#### 3.2 导入 Ubuntu-aiot-22.04

```powershell
# 创建安装目录
New-Item -ItemType Directory -Force -Path "D:\WSL\Ubuntu-aiot-22.04"

# 使用提前下载的文件导入（推荐）
wsl --import Ubuntu-aiot-22.04 "D:\WSL\Ubuntu-aiot-22.04" "D:\ubuntu-22.04.5-wsl-amd64.wsl" --version 2
```

若未提前下载，可直接从网络安装（速度较慢）：

```powershell
wsl --install -d Ubuntu-22.04 --no-launch
```

验证安装：

```powershell
wsl --list --verbose
# 应看到 Ubuntu-aiot-22.04，Version 为 2
```

#### 3.3 配置 WSL2 镜像网络

镜像网络使 WSL IP = Windows IP，开发板才能直接访问 TFTP 服务。

编辑（或创建）`%USERPROFILE%\.wslconfig`，添加如下内容：

```ini
[wsl2]
networkingMode=mirrored
dnsTunneling=true
firewall=true
autoProxy=true
```

保存后重启 WSL 使配置生效：

```powershell
wsl --shutdown
```

---

### 四、配置 Ubuntu 开发环境

进入 Ubuntu：

- **Windows - PowerShell（管理员）：**
  ```powershell
  wsl -d Ubuntu-aiot-22.04
  ```
- **Linux - 终端（root）：** 直接打开终端，切换到 root 身份即可：
  ```bash
  sudo -i
  # 或
  su -
  ```

以下命令均在 **Ubuntu 终端内**执行（以 root 身份）。

#### 4.1 配置 APT 软件源（阿里云镜像）

```bash
cp /etc/apt/sources.list /etc/apt/sources.list.bak 2>/dev/null || true
sed -i "s@http://archive.ubuntu.com@http://mirrors.aliyun.com@g"  /etc/apt/sources.list
sed -i "s@http://security.ubuntu.com@http://mirrors.aliyun.com@g" /etc/apt/sources.list
apt-get update -q
```

#### 4.2 安装系统依赖包

```bash
export DEBIAN_FRONTEND=noninteractive
apt-get install -y \
    apt-utils make \
    libc6-i386 lib32z1 lib32stdc++6 \
    zlib1g-dev liblzo2-dev rename pigz \
    libncurses5-dev libncursesw5-dev ncurses-term \
    ffmpeg autopoint g++ u-boot-tools texinfo gawk \
    libssl-dev openssl bc p7zip-full gperf \
    bison flex diffutils git unzip \
    libffi-dev libtool libfreetype6 dos2unix \
    uuid-dev pkg-config automake texlive unrar \
    vim sudo curl wget po4a fakeroot \
    python3-pip cmake ninja-build meson \
    libmpc-dev picocom net-tools iputils-ping tftpd-hpa
apt-get clean
```

> 此步骤下载约 1～2 GB，耗时较长，请耐心等待。

#### 4.3 基础系统配置

```bash
# sh -> bash（构建脚本依赖 bash 语法）
echo "dash dash/sh boolean false" | debconf-set-selections
dpkg-reconfigure dash -u 2>/dev/null || true

# 清空 ld.so.preload（避免某些构建脚本报错）
printf '' > /etc/ld.so.preload

# python -> python3 软链接
ln -sf /usr/bin/python3 /usr/bin/python 2>/dev/null || true
```

#### 4.4 配置 TFTP 服务

**Windows - WSL 终端（root）：**

`/srv/tftp` 作为软链接指向 `/mnt/d/tftp`（即 Windows `D:\tftp`），文件双向同步，无需手动复制。

```bash
# 创建软链接（/srv/tftp -> /mnt/d/tftp）
rm -rf /srv/tftp
ln -sfn /mnt/d/tftp /srv/tftp

# 配置 TFTP 服务
cat > /etc/default/tftpd-hpa << 'EOF'
TFTP_USERNAME="root"
TFTP_DIRECTORY="/mnt/d/tftp"
TFTP_ADDRESS="0.0.0.0:69"
TFTP_OPTIONS="--secure --create"
EOF
```

在 **Windows PowerShell（管理员）** 中创建 TFTP 目录：

```powershell
New-Item -ItemType Directory -Force -Path "D:\tftp"
```

**Linux - 终端（root）：**

直接使用本地目录作为 TFTP 根目录。

```bash
# 创建 TFTP 目录并授权
mkdir -p /srv/tftp
chown -R root:root /srv/tftp
chmod 777 /srv/tftp

# 配置 TFTP 服务
cat > /etc/default/tftpd-hpa << 'EOF'
TFTP_USERNAME="root"
TFTP_DIRECTORY="/srv/tftp"
TFTP_ADDRESS="0.0.0.0:69"
TFTP_OPTIONS="--secure --create"
EOF
```

> 编译完成后将产物 `cp` 到 `/srv/tftp/` 即可供开发板下载。

#### 4.5 安装 Python 工具包

```bash
pip3 install -q -i https://pypi.tuna.tsinghua.edu.cn/simple \
    wheel pycryptodome pyelftools cryptography kconfiglib requests
```

#### 4.6 安装 repo 工具

```bash
mkdir ~/bin
curl https://raw.gitcode.com/gitcode-dev/repo/raw/main/repo-py3 -o ~/bin/repo
chmod a+x ~/bin/repo
pip3 install -i https://repo.huaweicloud.com/repository/pypi/simple requests

vim ~/.bashrc               # 编辑环境变量
export PATH=~/bin:$PATH     # 在环境变量的最后添加一行repo路径信息
source ~/.bashrc            # 应用环境变量
```

#### 4.7 安装 Rust 工具链

```bash
export CARGO_HOME=/root/.cargo
export RUSTUP_HOME=/root/.rustup
export RUSTUP_DIST_SERVER=https://mirrors.ustc.edu.cn/rust-static
export RUSTUP_UPDATE_ROOT=https://mirrors.ustc.edu.cn/rust-static/rustup

curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | \
    sh -s -- -y --no-modify-path --default-toolchain stable

source /root/.cargo/env

# 添加 ARM 裸机目标
rustup target add arm-unknown-linux-musleabi

# 配置 Cargo linker
mkdir -p /root/.cargo
cat > /root/.cargo/config.toml << 'EOF'
[target.arm-unknown-linux-musleabi]
linker = "arm-v01c02-linux-musleabi-gcc"
EOF
```

#### 4.8 安装 ARM 交叉编译器

```bash
mkdir -p /opt/linux/x86-arm
```

- **Windows - WSL 终端（root）：** 编译器压缩包放在 Windows 磁盘上，通过 `/mnt/<盘符>/路径` 访问：
  ```bash
  # 示例：文件在 D:\tools\arm-v01c02-linux-musleabi-gcc.tar.gz
  # Windows 路径转 WSL 路径规则：D:\foo\bar → /mnt/d/foo/bar
  tar -xzf /mnt/d/tools/arm-v01c02-linux-musleabi-gcc.tar.gz \
      -C /opt/linux/x86-arm/
  ```

- **Linux - 终端（root）：** 压缩包放在本地任意路径，直接解压：
  ```bash
  # 示例：文件在 /opt/tools/arm-v01c02-linux-musleabi-gcc.tar.gz
  tar -xzf /opt/tools/arm-v01c02-linux-musleabi-gcc.tar.gz \
      -C /opt/linux/x86-arm/
  ```

验证安装：

```bash
/opt/linux/x86-arm/arm-v01c02-linux-musleabi-gcc/bin/arm-v01c02-linux-musleabi-gcc --version
```

#### 4.9 配置环境变量

```bash
# 追加到 /etc/profile（幂等，已有则跳过）
grep -qF '/opt/linux/x86-arm' /etc/profile || cat >> /etc/profile << 'EOF'

# ARM cross-compiler (arm-v01c02-linux-musleabi-gcc)
export PATH="/opt/linux/x86-arm/arm-v01c02-linux-musleabi-gcc/bin:$PATH"
# Rust cargo
source $HOME/.cargo/env 2>/dev/null || true
EOF

# /etc/profile.d 脚本（对所有登录 shell 生效）
cat > /etc/profile.d/arm-toolchain.sh << 'EOF'
export PATH="/opt/linux/x86-arm/arm-v01c02-linux-musleabi-gcc/bin:$PATH"
EOF
chmod 755 /etc/profile.d/arm-toolchain.sh

# .bashrc 引用 /etc/profile
grep -qF 'source /etc/profile' /root/.bashrc 2>/dev/null || \
    echo 'if [ -f /etc/profile ]; then source /etc/profile; fi' >> /root/.bashrc
```

#### 4.10 配置开机自启（TFTP + 串口驱动）

**Windows - WSL 终端（root）：** 通过 `wsl.conf` 在 WSL 启动时自动拉起 TFTP 服务并加载串口驱动模块：

```bash
cat > /etc/wsl.conf << 'EOF'
[boot]
systemd=false
command=/bin/bash -c 'modprobe ch341 2>/dev/null; modprobe cp210x 2>/dev/null; modprobe cdc_acm 2>/dev/null; service tftpd-hpa start >/dev/null 2>&1 || true'

[interop]
appendWindowsPath=false

[user]
default=root
EOF
```

退出 WSL 并重启使配置生效：

```bash
exit
```

```powershell
wsl --terminate Ubuntu-aiot-22.04
# 等待几秒后重新进入
wsl -d Ubuntu-aiot-22.04
```

**Linux - 终端（root）：** 通过 systemd 设置 TFTP 服务开机自启（Linux 无 `wsl.conf`，串口驱动由内核自动加载）：

```bash
systemctl enable tftpd-hpa
systemctl start tftpd-hpa

# 验证服务状态
systemctl status tftpd-hpa
```

---

### 五、串口透传配置（Linux 宿主机跳过本节）

> **Linux 宿主机：** USB 串口设备由内核直接识别，插入开发板 USB 线后即可看到 `/dev/ttyUSB0`（或 `/dev/ttyACM0`），无需任何透传配置，直接跳到第六节使用 `picocom` 连接即可。

#### 5.1 安装 usbipd-win（在 Windows PowerShell 管理员窗口）

```powershell
winget install dorssel.usbipd-win
```

#### 5.2 添加 TFTP 防火墙规则

```powershell
New-NetFirewallRule -DisplayName "TFTP-WSL2-UDP69" `
    -Direction Inbound -Protocol UDP -LocalPort 69 `
    -Action Allow -Profile Any
```

#### 5.3 每次使用前绑定串口

```powershell
# 查看 USB 设备列表，找到开发板串口（CH340/CP210x 等）的 BUSID
usbipd list

# 绑定并透传到 WSL（替换 <BUSID>，如 1-5）
usbipd bind --busid <BUSID> --force
usbipd attach --wsl --busid <BUSID>
```

在 WSL 内验证串口节点出现：

```bash
ls /dev/ttyUSB*
```

#### 5.4 连接开发板串口

```bash
picocom -b 115200 /dev/ttyUSB0
```

---

### 六、使用说明

#### 进入编译环境

- **Windows - PowerShell（管理员）：**
  ```powershell
  wsl -d Ubuntu-aiot-22.04
  ```
- **Linux - 终端（root）：** 打开终端，切换 root 后直接使用：
  ```bash
  sudo -i
  ```

#### 例如：编译 hi_aiot_solution 工程

```bash
cd /root/workspace/hi_aiot_solution
bash scripts/build.sh --target cv610_ev_board refs ai_table_lamp
```

#### 通过 TFTP 传输文件到开发板

将编译产物放入 TFTP 目录：

- **Windows：** 放入 `D:\tftp`（与 WSL 的 `/srv/tftp` 完全同步）
- **Linux：** 放入 `/srv/tftp/`

在开发板 **U-Boot 命令行**（串口连接后上电时按回车打断启动）中执行：

```
# 首次使用需设置 MAC 地址（只需设置一次，saveenv 保存后永久生效）
setenv ethaddr 00:11:22:33:44:55
setenv serverip 192.168.81.25    # 主机 IP，根据实际填写
setenv ipaddr   192.168.81.150   # 开发板 IP，与主机同网段即可
saveenv

# 下载文件到内存
tftp 0x40000000 uImage
```

> **TFTP 目录对应关系（Windows）：**
> Windows `D:\tftp` = WSL `/srv/tftp` = WSL `/mnt/d/tftp`（三者完全同步）

---

### 七、常见问题

| 现象 | 原因 / 解决 |
|------|------------|
| `wsl --import` 失败（Windows） | 检查 `D:\WSL\` 是否可写，磁盘剩余空间需 ≥ 5 GB |
| apt-get update 报 SSL 错误 | 系统时钟不准；执行 `hwclock -s` 同步时间后重试 |
| Rust 安装超时 | 中科大镜像暂不可用；手动改用官方源：`unset RUSTUP_DIST_SERVER RUSTUP_UPDATE_ROOT` |
| 串口节点不出现（Windows/WSL） | 重新插拔 USB，关闭占用串口的软件（XCOM/MobaXterm 等），再执行 `usbipd attach` |
| 串口节点不出现（Linux） | 执行 `dmesg | grep tty` 确认内核识别；检查当前用户是否在 `dialout` 组：`usermod -aG dialout $USER` |
| TFTP 服务未启动（Linux） | 执行 `systemctl restart tftpd-hpa && systemctl status tftpd-hpa` 检查状态 |
| U-Boot tftp 报 `ethaddr not set` | 执行 `setenv ethaddr 00:11:22:33:44:55; saveenv` |
| `/srv/tftp` 为空（Windows/WSL） | 检查软链接：`ls -la /srv/tftp`，应指向 `/mnt/d/tftp`；手动修复：`rm -rf /srv/tftp && ln -sfn /mnt/d/tftp /srv/tftp` |

---

### 八、拉取工程代码（可选）

环境搭建完成后，在 **Ubuntu 终端内**执行以下命令拉取 hi_aiot_solution 工程代码：

```bash
repo init -u https://gitcode.com/HiSpark/hi_aiot_solution_manifest.git -b main
repo sync
repo start master --all
```
