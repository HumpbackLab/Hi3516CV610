# 使用 Docker 搭建环境指南（ Ubuntu + Docker）

本文档说明使用dockers搭建开发环境的步骤，同时适用于Windows和Linux两种宿主机环境，按需选择：

| 环境 | 操作路径 |
|------|----------|
| **Windows 宿主机** | 安装 WSL2 + Ubuntu 22.04 + Docker，按顺序完成全部阶段。建议使用提供的安装脚本：使用脚本搭建环境指南/Install-WSL2-Ubuntu2204-Docker.ps1` |
| **Linux 宿主机**（需 root 权限） | **跳过第一、二阶段**（WSL2 安装），**跳过第四阶段 4.1 节**（串口透传），其余阶段中标注了 Linux 差异的步骤按说明操作 |

**说明1：** 文档中凡标注「PowerShell（管理员）」的命令，均需在 Windows 搜索栏搜索 PowerShell，右键选择「以管理员身份运行」后执行。标注「WSL 终端」的命令，则是在 WSL 内部的 Ubuntu bash 中执行，通过 `wsl -d Ubuntu-22.04 -u root` 进入

---

## Docker 镜像说明（wukun:1.1.0）

安装完成后，开发工作在容器内进行。以下为镜像预置内容，供安装前知晓。

### 基础信息

| 项目 | 版本 |
|------|------|
| 托管地址 | swr.cn-north-4.myhuaweicloud.com/hi_spark/wukun:1.1.0 |
| 基础系统 | Ubuntu 22.04.4 LTS (Jammy Jellyfish) |

### ARM 交叉编译工具链（镜像内已预装）

| 项目 | 内容 |
|------|------|
| 工具链版本 | arm-v01c02-linux-musleabi-gcc 10.3.0（musl-1.2.3，2025-03-05） |
| 安装路径 | ``/opt/linux/x86-arm/arm-v01c02-linux-musleabi-gcc/` |
| PATH 状态 | 已通过 `/etc/profile.d/arm-toolchain.sh` 和 `/etc/profile` 自动加入 PATH |
| 包含工具 | gcc、g++、gdb、ld、ar、objcopy、objdump、readelf、strip、nm、ranlib、size、strings、addr2line 等完整工具链 |

### 预装开发工具

| 类别 | 工具 / 版本 |
|------|------------|
| 版本控制 | git 2.34.1、git-lfs 3.0.2 |
| 代码仓库 | repo 2.8 |
| 网络工具 | curl 7.81.0、wget 1.21.2、net-tools 1.60（netstat/ifconfig） |
| 构建辅助 | bc、flex 2.6.4、bison 3.8.2、gawk 5.1.0、patch、dos2unix、p7zip-full、unzip |
| 调试串口 | picocom 3.1 |
| TFTP 服务 | tftpd-hpa 5.2（容器启动后自动运行） |
| Rust 工具链 | rustc / cargo 1.94.0（含 clippy、rust-analyzer、rust-gdb） |
| Python | 3.10.12 |
| Make | 4.3 |
| CMake | 3.22.1 |
| Ninja | 1.10.1 |

### 预装 Python 包（pip3）

`pycryptodome`、`pyelftools`、`cryptography`、`kconfiglib`、`requests`、`wheel`、`meson`

### 预装开发库

| 库 | 版本 |
|----|------|
| libssl-dev（OpenSSL） | 3.0.2 |
| zlib1g-dev | 1.2.11 |
| libncurses5-dev | 6.3 |
| liblzo2-dev | 2.10 |
| libffi-dev | 3.4.2 |
| uuid-dev | 2.37.2 |
| libfreetype6 | 2.11.1 |
| libc6-i386（32 位兼容） | 2.35 |


---

## 前置要求

**Windows 宿主机：**
- Windows 10 21H2 或 Windows 11
- 以管理员身份运行 PowerShell
- 磁盘剩余空间 ≥ 20 GB（建议 D: 盘或其他非系统盘）
- 确认 IPv6 未被禁用（见第一阶段 1.1 节）

**Linux 宿主机：**
- 已安装 Docker（若未安装，见第三阶段末尾的 Linux 安装说明）
- 需要 root 或 docker 组权限

---

## 第一阶段：启用 Windows 功能 + 配置 WSL2 镜像网络（Linux 宿主机跳过本阶段）

### 1.1 检查并启用 IPv6

WSL2 镜像网络模式依赖 IPv6，若被禁用需先恢复。

> **执行位置：Windows PowerShell（管理员）**

```powershell
# 检查 IPv6 状态（返回 0 表示正常）
(Get-ItemProperty "HKLM:\SYSTEM\CurrentControlSet\Services\Tcpip6\Parameters" -Name "DisabledComponents" -EA SilentlyContinue).DisabledComponents

# 若返回非 0，执行以下命令启用 IPv6，然后重启系统
Set-ItemProperty "HKLM:\SYSTEM\CurrentControlSet\Services\Tcpip6\Parameters" -Name "DisabledComponents" -Value 0 -Type DWord
Restart-Computer
```

### 1.2 启用 WSL 和虚拟机平台功能

> **执行位置：Windows PowerShell（管理员）**

```powershell
dism.exe /online /enable-feature /featurename:Microsoft-Windows-Subsystem-Linux /all /norestart
dism.exe /online /enable-feature /featurename:VirtualMachinePlatform /all /norestart
```

> 若命令返回退出码 `3010`，表示需要重启系统后继续。

### 1.3 配置 WSL2 镜像网络（.wslconfig）

使 WSL2 与 Windows 共享同一 IP，单板可直接访问 TFTP 服务。

编辑（或新建）文件 `C:\Users\<用户名>\.wslconfig`，添加以下内容：

> **执行位置：Windows 文本编辑器**（编辑 `C:\Users\<用户名>\.wslconfig`）

```ini
[wsl2]
networkingMode=mirrored
dnsTunneling=true
firewall=true
autoProxy=true
```

---

## 第二阶段：安装 Ubuntu 22.04（Linux 宿主机跳过本阶段）

### 2.1 更新 WSL 并设置默认版本

> **执行位置：Windows PowerShell（管理员）**

```powershell
wsl --update
wsl --set-default-version 2
```

### 2.2 安装 Ubuntu 22.04

**方式一：从阿里云下载 WSL 镜像导入（推荐，国内速度最快）**

> **执行位置：浏览器下载 + Windows PowerShell（管理员）导入**

```powershell
# 方法 A：浏览器下载（推荐，可看到下载进度）
# 打开浏览器访问 https://mirrors.aliyun.com/ubuntu-releases/22.04/
# 下载文件 ubuntu-22.04.5-wsl-amd64.wsl，保存到 D:\ubuntu-22.04.5-wsl-amd64.wsl

# 方法 B：PowerShell 命令下载
Invoke-WebRequest -Uri "https://mirrors.aliyun.com/ubuntu-releases/22.04/ubuntu-22.04.5-wsl-amd64.wsl" -OutFile "D:\ubuntu-22.04.5-wsl-amd64.wsl"
```

下载完成后导入：

```powershell
# 创建目标目录（以 D: 盘为例）
New-Item -ItemType Directory -Path "D:\WSL\Ubuntu-22.04" -Force

# 导入
wsl --import Ubuntu-22.04 "D:\WSL\Ubuntu-22.04" "D:\ubuntu-22.04.5-wsl-amd64.wsl" --version 2
wsl --set-default Ubuntu-22.04
```

**方式二：通过微软商店或命令安装（在国内网速可能很慢）**

> **执行位置：Windows PowerShell（管理员）**

```powershell
wsl --install -d Ubuntu-22.04 --no-launch
```

### 2.3 将 Ubuntu 迁移到非 C 盘（可选）

若系统已安装在 C 盘，需要迁移到其他盘：

> **执行位置：Windows PowerShell（管理员）**

```powershell
# 1. 导出
wsl --export Ubuntu-22.04 "D:\WSL\ubuntu22_export.tar"

# 2. 注销旧安装
wsl --unregister Ubuntu-22.04

# 3. 导入到目标目录
New-Item -ItemType Directory -Path "D:\WSL\Ubuntu-22.04" -Force
wsl --import Ubuntu-22.04 "D:\WSL\Ubuntu-22.04" "D:\WSL\ubuntu22_export.tar" --version 2
wsl --set-default Ubuntu-22.04

# 4. 清理临时文件
Remove-Item "D:\WSL\ubuntu22_export.tar" -Force
```

### 2.4 设置 root 密码

> **执行位置：Windows PowerShell（管理员）**

```powershell
wsl -d Ubuntu-22.04 -u root -- passwd
```

---

## 第三阶段：安装 Docker（Windows 环境配置 WSL + Docker CE；Linux 环境见本阶段末尾）

> **以下 3.1 ～ 3.6 节均为 Windows 环境（WSL）专用，Linux 宿主机跳至本阶段末尾的「Linux 安装 Docker」。**

### 3.1 配置阿里云 apt 镜像源

> **执行位置：WSL Ubuntu 终端**（wsl -d Ubuntu-22.04 -u root）

```bash
# 备份原有源
cp /etc/apt/sources.list /etc/apt/sources.list.bak

# 写入阿里云源（Ubuntu 22.04 / jammy）
cat > /etc/apt/sources.list << 'EOF'
deb http://mirrors.aliyun.com/ubuntu/ jammy main restricted universe multiverse
deb http://mirrors.aliyun.com/ubuntu/ jammy-updates main restricted universe multiverse
deb http://mirrors.aliyun.com/ubuntu/ jammy-backports main restricted universe multiverse
deb http://mirrors.aliyun.com/ubuntu/ jammy-security main restricted universe multiverse
EOF

apt-get update
```

> 如果使用其他 Ubuntu 版本，将 `jammy` 替换为对应 codename（如 `focal`、`noble`）。

### 3.2 修复 DNS（若 apt-get update 失败）

> **执行位置：WSL Ubuntu 终端**（wsl -d Ubuntu-22.04 -u root）

```bash
rm -f /etc/resolv.conf
printf 'nameserver 8.8.8.8\nnameserver 114.114.114.114\n' > /etc/resolv.conf

# 禁止 WSL 自动覆盖 DNS
printf '\n[network]\ngenerateResolvConf=false\n' >> /etc/wsl.conf
```

### 3.3 安装 OpenSSH Server

> **执行位置：WSL Ubuntu 终端**（wsl -d Ubuntu-22.04 -u root）

```bash
DEBIAN_FRONTEND=noninteractive apt-get install -y openssh-server

# 允许 root 登录
sed -i 's/^#\?PermitRootLogin.*/PermitRootLogin yes/' /etc/ssh/sshd_config
```

### 3.4 安装 Docker CE

> **执行位置：WSL Ubuntu 终端**（wsl -d Ubuntu-22.04 -u root）

```bash
apt-get install -y ca-certificates curl gnupg lsb-release

install -m 0755 -d /etc/apt/keyrings
curl -fsSL https://mirrors.aliyun.com/docker-ce/linux/ubuntu/gpg \
    | gpg --dearmor -o /etc/apt/keyrings/docker.gpg
chmod a+r /etc/apt/keyrings/docker.gpg

echo "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/docker.gpg] \
    https://mirrors.aliyun.com/docker-ce/linux/ubuntu \
    $(lsb_release -cs) stable" \
    > /etc/apt/sources.list.d/docker.list

apt-get update -qq
DEBIAN_FRONTEND=noninteractive apt-get install -y \
    docker-ce docker-ce-cli containerd.io docker-buildx-plugin docker-compose-plugin
```

### 3.5 配置开机自启（SSH + Docker）

> **执行位置：WSL Ubuntu 终端**（wsl -d Ubuntu-22.04 -u root）

```bash
cat > /etc/wsl-boot.sh << 'EOF'
#!/bin/bash
service ssh start
service docker start
EOF

chmod +x /etc/wsl-boot.sh

# 写入 wsl.conf（若文件已存在，手动追加 [boot] 节）
cat > /etc/wsl.conf << 'EOF'
[user]
default=root

[boot]
systemd=false
command=/bin/bash /etc/wsl-boot.sh
EOF
```

> **注意：** 如果在步骤 3.2 中修复了 DNS（追加了 `[network]` 节），此处 `cat >` 会覆盖该设置。需在上方命令执行后手动追加：
> ```bash
> printf '\n[network]\ngenerateResolvConf=false\n' >> /etc/wsl.conf
> ```

### 3.6 重启 WSL 使配置生效

> **执行位置：Windows PowerShell（管理员）**

```powershell
wsl --shutdown
# 等待 5 秒后重新进入，WSL 会自动拉起 SSH 和 Docker
Start-Sleep -Seconds 5
wsl -d Ubuntu-22.04 -u root
```

### Linux 环境：安装 Docker

> **Linux 宿主机**若已安装 Docker，跳过此节，直接进入第四阶段。

```bash
# 安装 Docker CE（以 Ubuntu/Debian 为例）
apt-get install -y ca-certificates curl gnupg lsb-release

install -m 0755 -d /etc/apt/keyrings
curl -fsSL https://mirrors.aliyun.com/docker-ce/linux/ubuntu/gpg \
    | gpg --dearmor -o /etc/apt/keyrings/docker.gpg
chmod a+r /etc/apt/keyrings/docker.gpg

echo "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/docker.gpg] \
    https://mirrors.aliyun.com/docker-ce/linux/ubuntu \
    $(lsb_release -cs) stable" \
    > /etc/apt/sources.list.d/docker.list

apt-get update -qq
apt-get install -y docker-ce docker-ce-cli containerd.io

# 启动并设置开机自启
systemctl enable docker
systemctl start docker
```

验证安装：

```bash
docker info
```

---

## 第四阶段：安装串口透传工具 + 拉取 Docker 镜像

### 4.1 安装 usbipd-win（Linux 宿主机跳过本节）

> **Linux 宿主机：** USB 串口设备由内核直接识别，容器以 `--privileged` 运行后可直接访问 `/dev/ttyUSB0`，无需任何透传工具，跳过本节。

> **执行位置：Windows PowerShell（管理员）**

```powershell
winget install dorssel.usbipd-win --silent --accept-package-agreements --accept-source-agreements
```

安装完成后关闭并重新打开 PowerShell 以刷新 PATH。

### 4.2 拉取 Docker 镜像

- **Windows - PowerShell（管理员）：**

  ```powershell
  wsl -d Ubuntu-22.04 -u root -- docker pull swr.cn-north-4.myhuaweicloud.com/hi_spark/wukun:1.1.0
  ```

- **Linux - 终端（root）：**

  ```bash
  docker pull swr.cn-north-4.myhuaweicloud.com/hi_spark/wukun:1.1.0
  ```

> 网络较慢时可能需要数分钟，失败后可重试。

---

## 第五阶段：创建容器 + 部署 TFTP + 安装调试工具

### 5.1 创建 TFTP 共享目录

- **Windows - PowerShell（管理员）：**

  ```powershell
  New-Item -ItemType Directory -Path "D:\tftp" -Force
  ```

- **Linux - 终端（root）：**

  ```bash
  mkdir -p /srv/host-tftp
  chmod 777 /srv/host-tftp
  ```

### 5.2 创建开发容器

- **Windows - PowerShell（管理员）：**

  ```powershell
  wsl -d Ubuntu-22.04 -u root -- docker run -d --name wukun1 --privileged `
      -p 69:69/udp `
      -v /mnt/d/tftp:/srv/tftp `
      --entrypoint sleep `
      swr.cn-north-4.myhuaweicloud.com/hi_spark/wukun:1.1.0 infinity
  ```

- **Linux - 终端（root）：**

  ```bash
  docker run -d --name wukun1 --privileged \
      -p 69:69/udp \
      -v /srv/host-tftp:/srv/tftp \
      --entrypoint sleep \
      swr.cn-north-4.myhuaweicloud.com/hi_spark/wukun:1.1.0 infinity
  ```

### 5.3 配置容器内 TFTP 服务

镜像已预装 tftpd-hpa，只需确认配置并启动：

- **Windows - PowerShell（管理员）：**

  ```powershell
  wsl -d Ubuntu-22.04 -u root -- docker exec wukun1 bash -c "service tftpd-hpa start"
  ```

- **Linux - 终端（root）：**

  ```bash
  docker exec wukun1 bash -c "service tftpd-hpa start"
  ```

验证（在容器内执行）：

```bash
docker exec wukun1 bash -c "echo TFTP_OK > /srv/tftp/test && service tftpd-hpa status"
```

### 5.4 放行 TFTP 端口（UDP 69）

- **Windows - PowerShell（管理员）：**

  ```powershell
  New-NetFirewallRule -DisplayName "TFTP-WSL2-UDP69" `
      -Direction Inbound -Protocol UDP -LocalPort 69 `
      -Action Allow -Profile Any
  ```

- **Linux - 终端（root）：** 若开启了 ufw/iptables，放行 UDP 69：

  ```bash
  # ufw
  ufw allow 69/udp
  # 或 iptables
  iptables -A INPUT -p udp --dport 69 -j ACCEPT
  ```

### 5.5 USB 串口透传（Linux 宿主机跳过本节）

> **Linux 宿主机：** 容器以 `--privileged` 运行，主机上的 `/dev/ttyUSB0` 在容器内直接可见，无需任何透传操作，跳过本节。

**Windows - PowerShell（管理员）**，每次插拔开发板 USB 后执行：

```powershell
# 查看所有 USB 设备
usbipd list

# 绑定串口设备（替换 <BUSID> 为实际编号，如 2-3）
usbipd bind --busid <BUSID> --force

# 透传到 WSL
usbipd attach --wsl --busid <BUSID>

# 验证设备节点出现
wsl -d Ubuntu-22.04 -u root -- ls /dev/ttyUSB* /dev/ttyACM*
```

---

## 第六阶段：进入容器后的验证与调试

进入容器：

- **Windows - PowerShell（管理员）：**

  ```powershell
  wsl -d Ubuntu-22.04 -- docker exec -it wukun1 bash
  ```

- **Linux - 终端（root）：**

  ```bash
  docker exec -it wukun1 bash
  ```

### 6.1 检查 TFTP 目录，确认测试文件存在

> **执行位置：容器内部 bash**（docker exec -it wukun1 bash）

```bash
ls -la /srv/tftp
```

正常输出示例：

```
total 12
drwxrwxrwx 2 root root 4096 Jan  1 00:00 .
drwxr-xr-x 3 root root 4096 Jan  1 00:00 ..
-rw-r--r-- 1 root root    8 Jan  1 00:00 abc
```

若目录为空，手动创建测试文件：

```bash
mkdir -p /srv/tftp
chmod 777 /srv/tftp
echo "TFTP_OK" > /srv/tftp/abc
cat /srv/tftp/abc   # 验证内容：应输出 TFTP_OK
```

### 6.2 检查 TFTP 服务是否已启动

> **执行位置：容器内部 bash**（docker exec -it wukun1 bash）

```bash
service tftpd-hpa status
```

- 输出包含 `is running` → 服务正常
- 输出包含 `not running` 或无输出 → 执行以下命令启动：

```bash
service tftpd-hpa start
```

若启动失败，检查配置文件是否正确：

```bash
cat /etc/default/tftpd-hpa
```

应包含以下内容：

```
TFTP_USERNAME="root"
TFTP_DIRECTORY="/srv/tftp"
TFTP_ADDRESS="0.0.0.0:69"
TFTP_OPTIONS="--secure --create"
```

### 6.3 验证 UDP 69 端口监听

> **执行位置：容器内部 bash**（docker exec -it wukun1 bash）

```bash
netstat -ulnp | grep 69
```

正常输出示例（见到 `tftpd-hpa` 占用 `0.0.0.0:69`）：

```
udp  0  0  0.0.0.0:69  0.0.0.0:*  2345/tftpd-hpa
```

若无输出，说明服务未启动，重新执行 6.2 节的启动命令。

### 6.4 容器内调试串口，连接开发板

> **执行位置：容器内部 bash**（docker exec -it wukun1 bash）

> 前提：已在 Windows 侧完成 usbipd 透传（第五阶段 5.5 节），WSL 中可见 `/dev/ttyUSB0`。

```bash
# 连接串口（波特率 115200，/dev/ttyUSB0 根据实际节点修改）
picocom -b 115200 /dev/ttyUSB0
```

| 芯片型号 | 设备节点 |
|----------|----------|
| CH340 | `/dev/ttyUSB0` |
| CP2102 | `/dev/ttyUSB0` |
| CDC ACM（Arduino 等） | `/dev/ttyACM0` |

退出 picocom：按 `Ctrl+A` 再按 `Ctrl+X`。

若提示 `Permission denied`，赋予权限：

```bash
chmod 666 /dev/ttyUSB0
```

### 6.5 在开发板 Linux 命令行中验证 TFTP 下载

> **执行位置：开发板终端**（通过 picocom 串口连接进入后在开发板上执行）

在开发板终端（通过串口进入后）执行：

```bash
# 从 TFTP 服务器下载测试文件
# 将 192.168.81.182 替换为 Windows 主机实际 IP（与 WSL2 共享同一 IP）
tftp -g -r abc 192.168.81.182

# 验证下载内容（应输出 TFTP_OK）
cat abc
```

若开发板使用 U-Boot，在 U-Boot 命令行执行：

```bash
# 配置网络参数（根据实际环境修改）
setenv ethaddr 1E:47:4B:3D:91:F3   # 开发板 MAC 地址
setenv ipaddr   192.168.81.135      # 开发板 IP（与服务器同网段）
setenv netmask  255.255.254.0       # 子网掩码
setenv serverip 192.168.81.182      # TFTP 服务器 IP（Windows/WSL2 的 IP）
saveenv                             # 保存配置

# 测试网络连通性（出现 is alive 表示正常）
ping 192.168.81.182

# 下载测试文件到内存地址 0x41000000
tftp 0x41000000 abc
```

成功输出示例：

```
TFTP from server 192.168.81.182; our IP address is 192.168.81.135
Filename 'abc'.
Load address: 0x41000000
Loading: #
Bytes transferred = 7 (7 hex)
```

`Bytes transferred` 有数值即表示 TFTP 链路完全正常。

---

## 安装完成后的常用命令

| 操作 | Windows - PowerShell（管理员） | Linux - 终端（root） |
|------|-------------------------------|---------------------|
| 进入容器 | `wsl -d Ubuntu-22.04 -- docker exec -it wukun1 bash` | `docker exec -it wukun1 bash` |
| 启动容器 | `wsl -d Ubuntu-22.04 -u root -- docker start wukun1` | `docker start wukun1` |
| 停止容器 | `wsl -d Ubuntu-22.04 -u root -- docker stop wukun1` | `docker stop wukun1` |
| 启动 TFTP | `wsl -d Ubuntu-22.04 -u root -- docker exec wukun1 service tftpd-hpa start` | `docker exec wukun1 service tftpd-hpa start` |
| 串口连接 | 容器内执行：`picocom -b 115200 /dev/ttyUSB0` | 同左 |
| 重新透传串口 | `usbipd attach --wsl --busid <BUSID>` | 无需透传，直接可用 |
| 查看容器状态 | `wsl -d Ubuntu-22.04 -u root -- docker ps` | `docker ps` |
| 关闭 WSL | `wsl --shutdown` | — |

---

## 常见问题排查

### WSL2 网络不通

1. 检查 IPv6 是否被禁用（见步骤 1.1）
2. 重启 WSL：`wsl --shutdown`，等待 5 秒后重新启动
3. 若仍不通，删除 `.wslconfig` 中的 `networkingMode=mirrored`，改用 NAT 模式

### DNS 解析失败（apt-get update 报错）

参考步骤 3.2，手动写入 `/etc/resolv.conf` 并禁止自动覆盖。

### Docker 未启动

```powershell
wsl -d Ubuntu-22.04 -u root -- bash -c "nohup dockerd > /var/log/dockerd.log 2>&1 &"
# 等待 15 秒
Start-Sleep -Seconds 15
wsl -d Ubuntu-22.04 -u root -- docker info
```

### 串口透传失败（Windows）

- 关闭占用 COM 口的软件（串口助手、XCOM 等）
- 重新执行 `usbipd bind` 和 `usbipd attach`

### 串口不可用（Linux）

- 执行 `dmesg | grep tty` 确认内核已识别设备
- 检查权限：`ls -la /dev/ttyUSB0`，若需要可执行 `chmod 666 /dev/ttyUSB0`

---

## 目录结构说明

**Windows 环境：**

| 路径 | 说明 |
|------|------|
| `D:\WSL\Ubuntu-22.04\` | Ubuntu 系统文件（ext4.vhdx） |
| `D:\tftp\` | Windows 侧 TFTP 共享目录 |
| `/mnt/d/tftp`（WSL 内） | 对应 Windows `D:\tftp` |
| `/srv/tftp`（容器内） | TFTP 服务根目录，与 Windows `D:\tftp` 双向同步 |

**Linux 环境：**

| 路径 | 说明 |
|------|------|
| `/srv/host-tftp/` | 主机侧 TFTP 共享目录 |
| `/srv/tftp`（容器内） | TFTP 服务根目录，与主机 `/srv/host-tftp` 双向同步 |

---

## 拉取工程代码（可选）

环境搭建完成后，在 **Docker 容器内**执行以下命令拉取 hi_aiot_solution 工程代码：

```bash
repo init -u https://gitcode.com/HiSpark/hi_aiot_solution_manifest.git -b main
repo sync
repo start master --all
```
