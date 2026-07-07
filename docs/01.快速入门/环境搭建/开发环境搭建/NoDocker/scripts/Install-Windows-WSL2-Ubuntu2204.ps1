#Requires -RunAsAdministrator
<#
.SYNOPSIS
    一键安装 Ubuntu-aiot-22.04 WSL 编译环境
.DESCRIPTION
    为 HiSilicon Hi3516CV610 平台（hi_aiot_solution 工程）配置 WSL 编译环境。
    环境完全对齐 hi_spark/wukun:1.1.0 Docker 镜像，包含：
      - Ubuntu 22.04 LTS
      - ARM 交叉编译器 arm-v01c02-linux-musleabi-gcc (GCC 10.3.0)
      - cmake 3.22.1 / ninja 1.10.1 / meson 0.61.2
      - Rust toolchain (rustc 1.94.0) + arm-unknown-linux-musleabi target
      - 完整构建依赖（make/bison/flex/gawk/openssl 等 30+ 包）
.NOTES
    运行前提：
      1. 以管理员身份运行 PowerShell
      2. 准备好交叉编译器压缩包 arm-v01c02-linux-musleabi-gcc.tar.gz（路径脚本运行时输入）
    使用方式：
      PowerShell（管理员）> .\setup_ubuntu_aiot.ps1
#>

$ErrorActionPreference = 'Stop'
$ProgressPreference    = 'SilentlyContinue'

# 全局异常捕获：出错时显示错误信息并暂停，防止窗口直接关闭
trap {
    Write-Host "`n[ERROR] 脚本执行出错：" -ForegroundColor Red
    Write-Host $_.Exception.Message -ForegroundColor Red
    Write-Host $_.ScriptStackTrace -ForegroundColor DarkRed
    Write-Host ''
    Read-Host '按回车键退出'
    exit 1
}

# ============================================================
#  彩色输出
# ============================================================
function Write-Info { param($m) Write-Host "[INFO]  $m" -ForegroundColor Cyan    }
function Write-Ok   { param($m) Write-Host "[OK]    $m" -ForegroundColor Green   }
function Write-Warn { param($m) Write-Host "[WARN]  $m" -ForegroundColor Yellow  }
function Write-Err  { param($m) Write-Host "[ERROR] $m" -ForegroundColor Red     }
function Write-Step { param($m) Write-Host "`n=== $m ===" -ForegroundColor Magenta }

function Set-WSLMirrorConfig {
    $cfg = "$env:USERPROFILE\.wslconfig"
    $block = "[wsl2]`r`nnetworkingMode=mirrored`r`ndnsTunneling=true`r`nfirewall=true`r`nautoProxy=true`r`n"
    if (Test-Path $cfg) {
        $existing = Get-Content $cfg -Raw -Encoding UTF8 -EA SilentlyContinue
        if ($existing -match 'networkingMode\s*=\s*mirrored') {
            Write-Ok '.wslconfig 镜像网络已配置，跳过'; return
        }
        Write-Warn '.wslconfig 已存在，追加镜像网络配置...'
        $content = if ($existing -match '\[wsl2\]') {
            $existing.TrimEnd() + "`r`nnetworkingMode=mirrored`r`ndnsTunneling=true`r`nfirewall=true`r`nautoProxy=true`r`n"
        } else {
            $existing.TrimEnd() + "`r`n`r`n" + $block
        }
        [IO.File]::WriteAllText($cfg, $content, [Text.Encoding]::UTF8)
    } else {
        [IO.File]::WriteAllText($cfg, $block, [Text.Encoding]::UTF8)
    }
    Write-Ok '.wslconfig 镜像网络配置完成（重启 WSL 后生效）'
}

function Install-Usbipd {
    if (Get-Command usbipd -EA SilentlyContinue) {
        Write-Ok 'usbipd-win 已安装，跳过'; return
    }
    Write-Info '安装 usbipd-win（USB 串口透传工具）...'
    winget install dorssel.usbipd-win --silent --accept-package-agreements --accept-source-agreements 2>&1 | Out-Null
    if ($LASTEXITCODE -ne 0) {
        Write-Warn 'usbipd-win 自动安装失败，请手动执行：winget install dorssel.usbipd-win'
        return
    }
    $env:PATH = [Environment]::GetEnvironmentVariable('PATH','Machine') + ';' +
                [Environment]::GetEnvironmentVariable('PATH','User')
    Write-Ok 'usbipd-win 安装完成'
}

# ============================================================
#  配置项（按需修改）
# ============================================================
$DISTRO_NAME  = 'Ubuntu-aiot-22.04'
$INSTALL_DIR  = 'D:\WSL\Ubuntu-aiot-22.04'
$ROOTFS_URL   = 'https://cloud-images.ubuntu.com/releases/22.04/release/ubuntu-22.04-server-cloudimg-amd64-wsl.rootfs.tar.gz'

# ============================================================
#  Bash 环境配置脚本（原样写入 WSL，注意：此 here-string 内容
#  不会被 PowerShell 做变量展开，$ 符号全部保留给 bash 使用）
# ============================================================
$BASH_SETUP = @'
#!/bin/bash
# ================================================================
#  Ubuntu-aiot-22.04 内部配置脚本
#  对齐 hi_spark/wukun:1.1.0 镜像环境
# ================================================================
set -euo pipefail

RED='\033[31;1m'; GREEN='\033[32;1m'
YELLOW='\033[33;1m'; CYAN='\033[36;1m'; NC='\033[0m'
log_info()  { echo -e "${CYAN}[INFO]${NC}  $*"; }
log_ok()    { echo -e "${GREEN}[OK]${NC}    $*"; }
log_warn()  { echo -e "${YELLOW}[WARN]${NC}  $*"; }
log_step()  { echo -e "\n${GREEN}>>> $*${NC}"; }

echo ""
log_step "Ubuntu-aiot-22.04 开发环境配置（共 7 步）"
echo ""

# ────────────────────────────────────────────────────────────
# [1/7] 配置 APT 软件源（阿里云镜像）
# ────────────────────────────────────────────────────────────
log_step "[1/7] 配置 APT 软件源"
cp /etc/apt/sources.list /etc/apt/sources.list.bak 2>/dev/null || true
sed -i "s@http://archive.ubuntu.com@http://mirrors.aliyun.com@g"  /etc/apt/sources.list
sed -i "s@http://security.ubuntu.com@http://mirrors.aliyun.com@g" /etc/apt/sources.list
log_ok "APT 源配置完成（阿里云镜像）"

# ────────────────────────────────────────────────────────────
# [2/7] 安装系统依赖包
# ────────────────────────────────────────────────────────────
log_step "[2/7] 安装系统依赖包（约 1-2 GB，耗时较长）"
export DEBIAN_FRONTEND=noninteractive
log_info "更新软件包索引..."
apt-get update -q

log_info "安装编译工具链及系统库..."
apt-get install -y \
    apt-utils \
    make \
    libc6-i386 lib32z1 lib32stdc++6 \
    zlib1g-dev liblzo2-dev \
    rename \
    pigz \
    libncurses5-dev libncursesw5-dev ncurses-term \
    ffmpeg \
    autopoint \
    g++ \
    u-boot-tools \
    texinfo \
    gawk \
    libssl-dev openssl \
    bc \
    p7zip-full \
    gperf \
    bison flex \
    diffutils \
    git \
    unzip \
    libffi-dev \
    libtool \
    libfreetype6 \
    dos2unix \
    uuid-dev \
    pkg-config \
    automake \
    texlive \
    unrar \
    vim \
    sudo \
    curl wget \
    po4a \
    fakeroot \
    python3-pip \
    cmake \
    ninja-build \
    meson \
    libmpc-dev \
    picocom \
    net-tools \
    iputils-ping \
    tftpd-hpa

apt-get clean
log_ok "系统依赖包安装完成"

# ────────────────────────────────────────────────────────────
# [3/7] 基础系统配置
# ────────────────────────────────────────────────────────────
log_step "[3/7] 基础系统配置"

# sh -> bash（构建脚本依赖 bash 语法）
echo "dash dash/sh boolean false" | debconf-set-selections
dpkg-reconfigure dash -u 2>/dev/null || true
log_ok "sh 已指向 bash"

# 清空 ld.so.preload
touch /etc/ld.so.preload
printf '' > /etc/ld.so.preload

# python -> python3 软链接
ln -sf /usr/bin/python3 /usr/bin/python 2>/dev/null || true

# TFTP：/srv/tftp 软链接指向 /mnt/d/tftp（即 Windows D:\tftp），文件双向同步
rm -rf /srv/tftp 2>/dev/null || true
ln -sfn /mnt/d/tftp /srv/tftp
cat > /etc/default/tftpd-hpa << 'TFTPEOF'
TFTP_USERNAME="root"
TFTP_DIRECTORY="/mnt/d/tftp"
TFTP_ADDRESS="0.0.0.0:69"
TFTP_OPTIONS="--secure --create"
TFTPEOF
log_ok "基础系统配置完成"

# ────────────────────────────────────────────────────────────
# [4/7] 安装 Python 工具包
# ────────────────────────────────────────────────────────────
log_step "[4/7] 安装 Python 工具包"
pip3 install -q -i https://pypi.tuna.tsinghua.edu.cn/simple \
    wheel pycryptodome pyelftools cryptography kconfiglib requests
log_ok "Python 工具包安装完成"

# ────────────────────────────────────────────────────────────
# [5/7] 安装 repo 工具
# ────────────────────────────────────────────────────────────
log_step "[5/7] 安装 repo 工具"
mkdir -p /usr/local/bin
if curl -sSo /usr/local/bin/repo \
    https://mirrors.tuna.tsinghua.edu.cn/git/git-repo 2>/dev/null; then
    chmod 755 /usr/local/bin/repo
    log_ok "repo 安装完成（清华镜像）"
else
    log_warn "repo 安装跳过，可后续手动安装"
fi

# ────────────────────────────────────────────────────────────
# [6/7] 安装 Rust 工具链
# ────────────────────────────────────────────────────────────
log_step "[6/7] 安装 Rust 工具链"
export CARGO_HOME=/root/.cargo
export RUSTUP_HOME=/root/.rustup
# 必须 export 才能被管道右侧的 sh 子进程继承
export RUSTUP_DIST_SERVER=https://mirrors.ustc.edu.cn/rust-static
export RUSTUP_UPDATE_ROOT=https://mirrors.ustc.edu.cn/rust-static/rustup

if command -v rustup &>/dev/null; then
    log_warn "Rust 已安装，使用中科大镜像更新..."
    rustup update stable 2>&1 | tail -5
else
    log_info "下载并安装 rustup（中科大镜像）..."
    # 注意：curl ... | sh 管道中，变量必须提前 export 才能被 sh 继承
    if curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | \
       sh -s -- -y --no-modify-path --default-toolchain stable 2>&1; then
        log_ok "Rust 安装成功（中科大镜像）"
    else
        log_warn "安装失败，尝试直接下载 rustup-init..."
        # 直接从中科大下载安装器，绕过 sh.rustup.rs
        curl -sSf "https://mirrors.ustc.edu.cn/rust-static/rustup/dist/x86_64-unknown-linux-gnu/rustup-init" \
            -o /tmp/rustup-init && \
        chmod +x /tmp/rustup-init && \
        /tmp/rustup-init -y --no-modify-path --default-toolchain stable 2>&1 || \
        { log_warn "中科大失败，使用官方源..."; unset RUSTUP_DIST_SERVER RUSTUP_UPDATE_ROOT
          curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | \
              sh -s -- -y --no-modify-path --default-toolchain stable 2>&1; }
    fi
fi

source /root/.cargo/env

log_info "添加 arm-unknown-linux-musleabi 目标..."
rustup target add arm-unknown-linux-musleabi 2>&1 || \
    rustup target add arm-unknown-linux-musleabi 2>&1

RUST_VER=$(rustc --version 2>/dev/null || echo "unknown")
log_ok "Rust 就绪：$RUST_VER"

mkdir -p /root/.cargo
cat > /root/.cargo/config.toml << 'CARGOEOF'
[target.arm-unknown-linux-musleabi]
linker = "arm-v01c02-linux-musleabi-gcc"
CARGOEOF
log_ok "Cargo linker 配置完成"

# ────────────────────────────────────────────────────────────
# [7/7] 配置环境变量
# ────────────────────────────────────────────────────────────
log_step "[7/7] 配置环境变量"

# /etc/profile（幂等追加）
if ! grep -qF '/opt/linux/x86-arm' /etc/profile; then
    cat >> /etc/profile << 'PROFEOF'

# ARM cross-compiler (arm-v01c02-linux-musleabi-gcc)
export PATH="/opt/linux/x86-arm/arm-v01c02-linux-musleabi-gcc/bin:$PATH"
# Rust cargo
source $HOME/.cargo/env 2>/dev/null || true
PROFEOF
fi

# /etc/profile.d 脚本
cat > /etc/profile.d/arm-toolchain.sh << 'PDEOF'
export PATH="/opt/linux/x86-arm/arm-v01c02-linux-musleabi-gcc/bin:$PATH"
PDEOF
chmod 755 /etc/profile.d/arm-toolchain.sh

# .bashrc 引用 /etc/profile
grep -qF 'source /etc/profile' /root/.bashrc 2>/dev/null || \
    echo 'if [ -f /etc/profile ]; then source /etc/profile; fi' >> /root/.bashrc

# /etc/wsl.conf
cat > /etc/wsl.conf << 'WSLEOF'
[boot]
systemd=false
command=/bin/bash -c 'modprobe ch341 2>/dev/null; modprobe cp210x 2>/dev/null; modprobe cdc_acm 2>/dev/null; service tftpd-hpa start >/dev/null 2>&1 || true'

[interop]
appendWindowsPath=false

[user]
default=root
WSLEOF
log_ok "环境变量配置完成"

echo ""
log_ok "================================================================"
log_ok " Ubuntu 内部配置全部完成！"
log_ok "================================================================"
'@

# ============================================================
#  主流程
# ============================================================
Write-Host ''
Write-Host '================================================================' -ForegroundColor Green
Write-Host '   Ubuntu-aiot-22.04 WSL 编译环境安装脚本' -ForegroundColor Green
Write-Host '   适用于 HiSilicon Hi3516CV610 (hi_aiot_solution)' -ForegroundColor Green
Write-Host '================================================================' -ForegroundColor Green
Write-Host ''

# ────────────────────────────────────────────────────────────
# 步骤 1：管理员权限
# ────────────────────────────────────────────────────────────
Write-Step '步骤 1/7 检查运行权限'
$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole(
    [Security.Principal.WindowsBuiltInRole]::Administrator)
if (-not $isAdmin) {
    Write-Err '请以管理员身份运行此脚本！'
    Write-Err '右键 PowerShell -> 以管理员身份运行，然后重新执行。'
    exit 1
}
Write-Ok '管理员权限确认'

# ────────────────────────────────────────────────────────────
# 步骤 2：检查并启用 WSL
# ────────────────────────────────────────────────────────────
Write-Step '步骤 2/7 检查 WSL 状态'

$wslOk = $false
try { $null = & wsl --version 2>&1; $wslOk = ($LASTEXITCODE -eq 0) } catch { }
if (-not $wslOk) {
    try { $null = & wsl --status 2>&1; $wslOk = ($LASTEXITCODE -eq 0) } catch { }
}

if (-not $wslOk) {
    Write-Warn 'WSL 未安装，正在启用相关 Windows 功能...'
    try {
        Enable-WindowsOptionalFeature -Online -FeatureName Microsoft-Windows-Subsystem-Linux -NoRestart -ErrorAction Stop | Out-Null
        Enable-WindowsOptionalFeature -Online -FeatureName VirtualMachinePlatform -NoRestart -ErrorAction Stop | Out-Null
        Write-Warn 'WSL 功能已启用！请重启计算机，然后重新运行此脚本。'
        Read-Host '按回车键退出'
        exit 0
    } catch {
        Write-Err "启用 WSL 失败：$_"
        Write-Err '请手动在「启用或关闭 Windows 功能」中勾选：'
        Write-Err '  - 适用于 Linux 的 Windows 子系统'
        Write-Err '  - 虚拟机平台'
        exit 1
    }
}
Write-Ok 'WSL 已就绪'
& wsl --set-default-version 2 2>&1 | Out-Null
Write-Ok 'WSL2 已设置为默认版本'

# 配置 WSL2 镜像网络（WSL IP = Windows IP，单板才能访问 TFTP）
Set-WSLMirrorConfig

# ────────────────────────────────────────────────────────────
# 步骤 3：检查已有 WSL 发行版
# ────────────────────────────────────────────────────────────
Write-Step '步骤 3/7 检查 WSL 发行版'

$rawList    = & wsl --list --quiet 2>&1
$distroList = @($rawList | Where-Object { $_ -match '\S' } | ForEach-Object { $_.Trim() -replace '\x00','' })

if ($distroList.Count -gt 0) {
    Write-Info '已安装的发行版：'
    $distroList | ForEach-Object { Write-Host "    $_" }
} else {
    Write-Info '当前无已安装的 WSL 发行版'
}

$distroExists = $distroList | Where-Object { $_ -match [regex]::Escape($DISTRO_NAME) }

if ($distroExists) {
    Write-Warn "$DISTRO_NAME 已存在！"
    $choice = ''
    while ($choice -notin @('y','n','Y','N')) {
        $choice = Read-Host '是否卸载并全新安装？(警告：将删除该发行版内所有数据) (y/n)'
    }
    if ($choice -in @('y','Y')) {
        Write-Info "卸载旧的 $DISTRO_NAME..."
        & wsl --unregister $DISTRO_NAME
        if ($LASTEXITCODE -ne 0) { Write-Err '卸载失败'; exit 1 }
        Write-Ok "$DISTRO_NAME 已卸载，准备全新安装"
        $distroExists = $null
    } else {
        Write-Info '保留现有实例，跳过 rootfs 导入，直接进行环境配置...'
    }
} else {
    Write-Ok "未检测到已有 $DISTRO_NAME，将进行全新安装"
}

# ────────────────────────────────────────────────────────────
# 步骤 4：下载 rootfs 并导入 WSL
# ────────────────────────────────────────────────────────────
if (-not $distroExists) {
    Write-Step '步骤 4/7 准备 Ubuntu 22.04 rootfs'

    # 导入用的 tar 路径（不压缩，wsl --export 输出 .tar）
    $ROOTFS_TAR = "$env:TEMP\ubuntu2204_wsl_base.tar"

    $rootfsReady = $false

    # ── 最优方案：本地预下载的 .wsl 文件 ─────────────────────
    # 推荐提前从阿里云下载：https://mirrors.aliyun.com/ubuntu-releases/22.04/ubuntu-22.04.5-wsl-amd64.wsl
    $localWslCandidates = @(
        'D:\ubuntu-22.04.5-wsl-amd64.wsl',
        'D:\ubuntu-22.04-wsl-amd64.wsl',
        'D:\ubuntu22.tar.gz'
    )
    foreach ($wslFile in $localWslCandidates) {
        if ((Test-Path $wslFile) -and (Get-Item $wslFile).Length -gt 50MB) {
            Write-Info "发现本地 Ubuntu 文件：$wslFile，直接使用"
            $ROOTFS_TAR  = $wslFile
            $rootfsReady = $true
            break
        }
    }

    # ── 备选方案一：从已有 Ubuntu WSL 实例导出 ──────────────────
    $existingUbuntu = $distroList | Where-Object { $_ -match '^Ubuntu' } | Select-Object -First 1
    if ($existingUbuntu) {
        Write-Info "检测到已有 Ubuntu 实例：$existingUbuntu，直接导出用作基础（无需下载）"

        # 若缓存已存在且足够大则复用
        if ((Test-Path $ROOTFS_TAR) -and (Get-Item $ROOTFS_TAR).Length -gt 100MB) {
            Write-Info "发现已有导出缓存，直接使用：$ROOTFS_TAR"
            $rootfsReady = $true
        } else {
            Write-Info "正在导出 $existingUbuntu -> $ROOTFS_TAR （约需 1-3 分钟）..."
            & wsl --export $existingUbuntu $ROOTFS_TAR
            if ($LASTEXITCODE -eq 0 -and (Test-Path $ROOTFS_TAR)) {
                $expSize = [math]::Round((Get-Item $ROOTFS_TAR).Length / 1MB, 0)
                Write-Ok "导出完成（${expSize} MB）"
                $rootfsReady = $true
            } else {
                Write-Warn "导出失败，改为下载 rootfs..."
            }
        }
    }

    # ── 备选方案：从网络下载 rootfs ───────────────────────────
    if (-not $rootfsReady) {
        # 尝试多个备用 URL（阿里云优先，国内速度最快）
        $ROOTFS_URLS = @(
            'https://mirrors.aliyun.com/ubuntu-releases/22.04/ubuntu-22.04.5-wsl-amd64.wsl',
            'https://cloud-images.ubuntu.com/wsl/releases/22.04/current/ubuntu-jammy-wsl-amd64-wsl.rootfs.tar.gz',
            'https://cloud-images.ubuntu.com/releases/jammy/release/ubuntu-22.04-server-cloudimg-amd64-wsl.rootfs.tar.gz',
            $ROOTFS_URL
        )
        $ROOTFS_CACHE_GZ = "$env:TEMP\ubuntu2204_wsl.tar.gz"
        $dlOk = $false

        foreach ($url in $ROOTFS_URLS) {
            if ($dlOk) { break }
            Write-Info "尝试下载：$url"
            try {
                Invoke-WebRequest -Uri $url -OutFile $ROOTFS_CACHE_GZ -UseBasicParsing -TimeoutSec 1800
                $dlSz = (Get-Item $ROOTFS_CACHE_GZ -EA SilentlyContinue).Length
                if ($dlSz -gt 50MB) {
                    Write-Ok "下载完成（$([math]::Round($dlSz/1MB,0)) MB）"
                    $dlOk = $true
                    # 下载的是 .tar.gz，直接用于 import（wsl --import 支持 .tar.gz）
                    $ROOTFS_TAR = $ROOTFS_CACHE_GZ
                    $rootfsReady = $true
                } else {
                    Write-Warn "文件过小（$dlSz bytes），跳过此 URL"
                }
            } catch {
                Write-Warn "下载失败：$($_.Exception.Message)"
            }
        }

        if (-not $rootfsReady) {
            Write-Err '所有下载源均失败。'
            Write-Err ''
            Write-Err '【解决方法】请手动下载 Ubuntu 系统文件后重新运行脚本：'
            Write-Err '  1. 用浏览器打开：https://mirrors.aliyun.com/ubuntu-releases/22.04/'
            Write-Err '  2. 下载文件：ubuntu-22.04.5-wsl-amd64.wsl'
            Write-Err '  3. 将文件保存到：D:\ubuntu-22.04.5-wsl-amd64.wsl'
            Write-Err '  4. 重新运行此脚本'
            Read-Host '按回车键退出'
            exit 1
        }
    }

    Write-Info "创建安装目录：$INSTALL_DIR"
    New-Item -ItemType Directory -Force -Path $INSTALL_DIR | Out-Null

    Write-Info "导入 $DISTRO_NAME（WSL2）..."
    & wsl --import $DISTRO_NAME $INSTALL_DIR $ROOTFS_TAR --version 2
    if ($LASTEXITCODE -ne 0) {
        Write-Err "导入失败（退出码 $LASTEXITCODE）"
        Read-Host '按回车键退出'
        exit 1
    }
    Write-Ok "$DISTRO_NAME 导入成功 -> $INSTALL_DIR"
} else {
    Write-Step '步骤 4/7 跳过 rootfs 导入（使用已有实例）'
}

# ────────────────────────────────────────────────────────────
# 步骤 5：验证 WSL 实例
# ────────────────────────────────────────────────────────────
Write-Step '步骤 5/7 验证 WSL 实例'
# 用最简单的命令验证，避免复杂引号
$osCheck = & wsl -d $DISTRO_NAME -- grep PRETTY_NAME /etc/os-release 2>&1
if ($LASTEXITCODE -ne 0 -or $osCheck -notmatch 'Ubuntu') {
    Write-Err 'WSL 实例无法启动，请检查导入是否成功。'
    exit 1
}
Write-Ok "WSL 实例就绪：$osCheck"

# ────────────────────────────────────────────────────────────
# 步骤 6：在 Ubuntu 内执行环境配置
# ────────────────────────────────────────────────────────────
Write-Step '步骤 6/7 配置 Ubuntu 开发环境（最耗时，约 20-60 分钟）'
Write-Warn '正在下载安装大量软件包，请勿关闭窗口...'

# 提前创建 D:\tftp，确保 bash 脚本运行时 /mnt/d/tftp 路径已存在
if (-not (Test-Path 'D:\tftp')) {
    New-Item -ItemType Directory -Path 'D:\tftp' -Force | Out-Null
    Write-Ok '已创建 TFTP 目录：D:\tftp'
} else {
    Write-Ok 'TFTP 目录已存在：D:\tftp'
}

# 写入 bash 脚本（LF 换行 + UTF-8 无 BOM）
$setupWinPath = "$env:TEMP\setup_ubuntu_aiot_inner.sh"
$utf8NoBom    = New-Object System.Text.UTF8Encoding $false
$scriptBytes  = $utf8NoBom.GetBytes(($BASH_SETUP -replace "`r`n", "`n"))
[System.IO.File]::WriteAllBytes($setupWinPath, $scriptBytes)

# 转换为 WSL 路径（C:\...\file.sh -> /mnt/c/.../file.sh）
$drvLetter    = $setupWinPath[0].ToString().ToLower()
$pathRel      = $setupWinPath.Substring(2) -replace '\\', '/'
$setupWslPath = "/mnt/$drvLetter$pathRel"

& wsl -d $DISTRO_NAME -- bash "$setupWslPath"
if ($LASTEXITCODE -ne 0) {
    Write-Err 'Ubuntu 环境配置失败！请查看上方错误信息。'
    Remove-Item $setupWinPath -Force -ErrorAction SilentlyContinue
    exit 1
}

# 重启实例以应用 wsl.conf
Write-Info '重启 WSL 实例以应用配置...'
& wsl --terminate $DISTRO_NAME 2>&1 | Out-Null
Start-Sleep -Seconds 3
Write-Ok 'WSL 实例已重启'

# ────────────────────────────────────────────────────────────
# 步骤 7：安装交叉编译器
# ────────────────────────────────────────────────────────────
Write-Step '步骤 7/7 安装 ARM 交叉编译器'

Write-Host ''
Write-Host '  ┌─────────────────────────────────────────────────────┐' -ForegroundColor Cyan
Write-Host '  │  需要输入编译器 【压缩包文件】 的完整路径           │' -ForegroundColor Cyan
Write-Host '  │  支持格式：.tar.gz  .tar.xz  .tar.bz2  .zip        │' -ForegroundColor Cyan
Write-Host '  │                                                     │' -ForegroundColor Cyan
Write-Host '  │  ✔ 正确：D:\docker_3\arm-v01c02-linux-musleabi-gcc.tar.gz │' -ForegroundColor Green
Write-Host '  │  ✘ 错误：D:\docker_3         ← 这是文件夹，不是文件│' -ForegroundColor Red
Write-Host '  │                                                     │' -ForegroundColor Cyan
Write-Host '  │  提示：在文件上右键 → 复制文件地址，粘贴到下方     │' -ForegroundColor Yellow
Write-Host '  │  （直接按回车可跳过，后续手动安装）                 │' -ForegroundColor DarkGray
Write-Host '  └─────────────────────────────────────────────────────┘' -ForegroundColor Cyan
Write-Host ''

$COMPILER_WIN = ''
while ($true) {
    $userInput = (Read-Host '  编译器压缩包文件完整路径').Trim()
    if ([string]::IsNullOrEmpty($userInput)) {
        Write-Warn '已跳过编译器安装，请后续在 WSL 内手动解压到 /opt/linux/x86-arm/'
        break
    }
    # 去掉首尾引号（用户可能从资源管理器复制带引号的路径）
    $userInput = $userInput.Trim('"').Trim("'")
    if (Test-Path $userInput -PathType Container) {
        Write-Warn "输入的是文件夹，请输入压缩包文件的完整路径（含文件名）"
        Write-Warn "  例：$userInput\arm-v01c02-linux-musleabi-gcc.tar.gz"
        continue
    }
    if (-not (Test-Path $userInput -PathType Leaf)) {
        Write-Warn "文件不存在：$userInput，请重新输入"
        continue
    }
    $fileSz = (Get-Item $userInput).Length
    if ($fileSz -lt 1MB) {
        Write-Warn "文件过小（$fileSz bytes），可能不是有效的编译器压缩包，请确认后重新输入"
        continue
    }
    $COMPILER_WIN = $userInput
    break
}

if ($COMPILER_WIN) {
    # Windows 路径 → WSL 路径（D:\foo\bar → /mnt/d/foo/bar）
    $drvLetter    = $COMPILER_WIN[0].ToString().ToLower()
    $pathRel      = $COMPILER_WIN.Substring(2) -replace '\\', '/'
    $COMPILER_WSL = "/mnt/$drvLetter$pathRel"

    $compSizeMB = [math]::Round((Get-Item $COMPILER_WIN).Length / 1MB, 1)
    Write-Info "编译器包（${compSizeMB} MB）：$COMPILER_WIN"
    Write-Info "WSL 路径：$COMPILER_WSL"
    Write-Info '正在解压到 /opt/linux/x86-arm/ ...'

    # 根据扩展名选择解压命令
    $extractCmd = switch -Regex ($COMPILER_WIN.ToLower()) {
        '\.tar\.gz$|\.tgz$'  { "tar -xzf '$COMPILER_WSL' -C /opt/linux/x86-arm/" }
        '\.tar\.xz$'         { "tar -xJf '$COMPILER_WSL' -C /opt/linux/x86-arm/" }
        '\.tar\.bz2$'        { "tar -xjf '$COMPILER_WSL' -C /opt/linux/x86-arm/" }
        '\.zip$'             { "unzip -q '$COMPILER_WSL' -d /opt/linux/x86-arm/" }
        default              { "tar -xf  '$COMPILER_WSL' -C /opt/linux/x86-arm/" }
    }
    $installCmd = "set -e; mkdir -p /opt/linux/x86-arm; rm -rf /opt/linux/x86-arm/arm-v01c02-linux-musleabi-gcc; $extractCmd; echo OK"
    & wsl -d $DISTRO_NAME -- bash -c $installCmd
    if ($LASTEXITCODE -ne 0) {
        Write-Err '编译器解压失败，请检查压缩包是否完整。'
        Read-Host '按回车键退出'
        exit 1
    }

    $gccVer = & wsl -d $DISTRO_NAME -- bash --login -c 'arm-v01c02-linux-musleabi-gcc --version 2>/dev/null | head -1' 2>&1
    if ($gccVer -match 'gcc') {
        Write-Ok "编译器安装成功：$gccVer"
    } else {
        Write-Err '编译器验证失败，请检查编译器包是否完整。'
        Read-Host '按回车键退出'
        exit 1
    }
}

# ────────────────────────────────────────────────────────────
# 最终环境验证
# ────────────────────────────────────────────────────────────
Write-Host ''
Write-Host '-- 环境验证 --' -ForegroundColor Cyan

$checks = @(
    @{ Name='ARM GCC' ; Cmd='arm-v01c02-linux-musleabi-gcc --version 2>/dev/null | head -1' },
    @{ Name='cmake'   ; Cmd='cmake --version 2>/dev/null | head -1' },
    @{ Name='make'    ; Cmd='make --version 2>/dev/null | head -1' },
    @{ Name='ninja'   ; Cmd='ninja --version 2>/dev/null' },
    @{ Name='meson'   ; Cmd='meson --version 2>/dev/null' },
    @{ Name='Python3' ; Cmd='python3 --version 2>/dev/null' },
    @{ Name='pip3'    ; Cmd='pip3 --version 2>/dev/null' },
    @{ Name='rustc'   ; Cmd='rustc --version 2>/dev/null' },
    @{ Name='cargo'   ; Cmd='cargo --version 2>/dev/null' },
    @{ Name='git'     ; Cmd='git --version 2>/dev/null' },
    @{ Name='repo'    ; Cmd='repo --version 2>/dev/null | head -1' },
    @{ Name='gawk'    ; Cmd='gawk --version 2>/dev/null | head -1' },
    @{ Name='bison'   ; Cmd='bison --version 2>/dev/null | head -1' },
    @{ Name='flex'    ; Cmd='flex --version 2>/dev/null | head -1' }
)

$allPass = $true
foreach ($chk in $checks) {
    $result = & wsl -d $DISTRO_NAME -- bash --login -c $chk.Cmd 2>&1
    if ($result -and $LASTEXITCODE -le 1) {
        Write-Host ("  [OK] {0,-12} {1}" -f ($chk.Name + ':'), $result.ToString().Trim()) -ForegroundColor Green
    } else {
        Write-Host ("  [!!] {0,-12} not found" -f ($chk.Name + ':')) -ForegroundColor Red
        $allPass = $false
    }
}
Write-Host '--------------------------------------' -ForegroundColor Cyan

# ────────────────────────────────────────────────────────────
# 完成提示
# ────────────────────────────────────────────────────────────
Write-Host ''
if ($allPass) {
    Write-Host '================================================================' -ForegroundColor Green
    Write-Host '   配置完成！Ubuntu-aiot-22.04 编译环境已就绪。' -ForegroundColor Green
    Write-Host '================================================================' -ForegroundColor Green
} else {
    Write-Host '================================================================' -ForegroundColor Yellow
    Write-Host '   配置基本完成，部分工具验证异常，请查看上方标记。' -ForegroundColor Yellow
    Write-Host '================================================================' -ForegroundColor Yellow
}

Write-Host ''
Write-Host '【进入 Ubuntu 环境】' -ForegroundColor Cyan
Write-Host '  wsl -d Ubuntu-aiot-22.04'
Write-Host ''
Write-Host '【编译 hi_aiot_solution 工程】' -ForegroundColor Cyan
Write-Host '  # 解压工程：'
Write-Host '  tar -xzf /mnt/d/编译器/工程/hi_aiot_solution.tar.gz -C /root/workspace/'
Write-Host '  # 进入并编译：'
Write-Host '  cd /root/workspace/hi_aiot_solution'
Write-Host '  bash scripts/build.sh --target cv610_ev_board refs ai_table_lamp'
Write-Host ''
Write-Host '【交叉编译器位置】' -ForegroundColor Cyan
Write-Host '  /opt/linux/x86-arm/arm-v01c02-linux-musleabi-gcc/bin/'
Write-Host ''
Write-Host '【注意事项】' -ForegroundColor Yellow
Write-Host '  - WSL 实例默认以 root 身份运行'
Write-Host '  - appendWindowsPath=false 已关闭，避免 Windows 路径干扰编译'
Write-Host '  - 首次 build.sh 会自动下载 SDK，约需 5-10 分钟'
Write-Host ''

Remove-Item $setupWinPath -Force -ErrorAction SilentlyContinue

# ────────────────────────────────────────────────────────────
# 串口透传工具 + TFTP 目录 + 防火墙
# ────────────────────────────────────────────────────────────
Write-Step '安装串口透传工具 + 创建 TFTP 目录 + 放行防火墙'

Install-Usbipd

# 创建 Windows 侧 TFTP 目录（WSL 内 /mnt/d/tftp 即此目录，双向同步）
$WIN_TFTP = 'D:\tftp'
if (-not (Test-Path $WIN_TFTP)) {
    New-Item -ItemType Directory -Path $WIN_TFTP -Force | Out-Null
    Write-Ok "已创建 TFTP 目录：$WIN_TFTP"
} else {
    Write-Ok "TFTP 目录已存在：$WIN_TFTP"
}

$fwName = 'TFTP-WSL2-UDP69'
if (-not (Get-NetFirewallRule -DisplayName $fwName -EA SilentlyContinue)) {
    New-NetFirewallRule -DisplayName $fwName -Direction Inbound `
        -Protocol UDP -LocalPort 69 -Action Allow -Profile Any | Out-Null
    Write-Ok "防火墙规则已添加：$fwName（UDP 69）"
} else {
    Write-Ok "防火墙规则已存在：$fwName，跳过"
}

# ────────────────────────────────────────────────────────────
# USB 串口透传：交互式选择并绑定到 WSL
# ────────────────────────────────────────────────────────────
Write-Step 'USB 串口透传配置'
$serialDev = '/dev/ttyUSB0'

if (-not (Get-Command usbipd -EA SilentlyContinue)) {
    Write-Warn 'usbipd 未找到，跳过串口透传（可稍后手动执行）'
} else {
    # usbipd 会把纯提示信息写入 stderr，PowerShell 5.1 的 2>&1 会把 stderr 包装成
    # ErrorRecord，配合顶部 Stop 策略会误触 trap。整个 USB 交互块切换为 Continue。
    $ErrorActionPreference = 'Continue'

    $usbLabels   = @('A','B','C','D','E','F','G','H','I','J')
    $bindSuccess = $false

    do {
        Write-Host ''
        Write-Info '正在列出所有已连接的 USB 设备...'
        $usbRaw   = usbipd list
        $usbLines = @($usbRaw | Where-Object { $_ -match '^\d+-\d+' })
        $maxShow  = [Math]::Min($usbLines.Count, $usbLabels.Count)

        Write-Host ''
        Write-Host '  当前已连接的 USB 设备（含鼠标/键盘/U盘等所有设备）：' -ForegroundColor Cyan
        Write-Host '  ──────────────────────────────────────────────────────────' -ForegroundColor DarkGray
        $hasSerial = $false
        for ($i = 0; $i -lt $maxShow; $i++) {
            $lbl      = $usbLabels[$i]
            $isSerial = $usbLines[$i] -match 'CH340|CH341|CP210|FTDI|FT232|USB-SERIAL|USB Serial|CDC|UART'
            if ($isSerial) { $hasSerial = $true }
            $hint  = if ($isSerial) { '  ← 疑似开发板串口' } else { '' }
            $color = if ($isSerial) { 'Yellow' } else { 'White' }
            Write-Host ("  [{0}]  {1}{2}" -f $lbl, $usbLines[$i].Trim(), $hint) -ForegroundColor $color
        }
        Write-Host '  ──────────────────────────────────────────────────────────' -ForegroundColor DarkGray
        Write-Host ''

        if (-not $hasSerial) {
            Write-Host '  ⚠  列表中未发现疑似开发板串口（CH340/CP210x/FTDI 等）' -ForegroundColor Yellow
            Write-Host '     请确认：① 开发板已上电  ② USB 串口线已插入电脑' -ForegroundColor Yellow
            Write-Host ''
        }

        Write-Host '  提示：开发板串口芯片通常为 CH340/CH341/CP210x/FTDI，已用黄色标注' -ForegroundColor DarkCyan
        Write-Host '        鼠标/键盘等 HID 设备无需透传，请勿选择' -ForegroundColor DarkCyan
        Write-Host '  输入字母（如 A）选择设备  |  R 重新扫描  |  S 跳过' -ForegroundColor Yellow
        Write-Host ''

        $validSet = @('R','S') + @($usbLabels[0..($maxShow - 1)])
        do {
            $sel = (Read-Host '  请输入').Trim().ToUpper()
        } while ($sel -notin $validSet)

        if ($sel -eq 'S') {
            Write-Warn '已跳过串口透传'
            Write-Warn '事后手动执行：usbipd bind --busid <BUSID> --force  &&  usbipd attach --wsl --busid <BUSID>'
            break
        }

        if ($sel -eq 'R') { Write-Info '重新扫描 USB 设备...'; continue }

        $selIdx  = [array]::IndexOf($usbLabels, $sel)
        $selLine = $usbLines[$selIdx]
        $busid   = ($selLine -split '\s+')[0].Trim()

        Write-Ok "已选择设备 [$sel]：$($selLine.Trim())"
        Write-Info "正在绑定设备 $busid（--force 强制抢占）..."
        # 不用 2>&1：usbipd 的 stderr 提示（如 already shared）在 PS5.1 中被包装为
        # ErrorRecord，会误触 trap；直接让它原样输出到终端即可
        usbipd bind --busid $busid --force | Out-Null

        Write-Info '确保 WSL 已启动（usbipd attach 需要 WSL 保持运行）...'
        $wslWake = & wsl -d $DISTRO_NAME -- bash -c 'echo wsl_ready'
        if (($wslWake -join '') -notmatch 'wsl_ready') {
            Write-Err 'WSL 启动失败，请手动打开 WSL 终端后重试'
            Write-Warn "方法：在任意终端运行  wsl -d $DISTRO_NAME"
            break
        }
        Write-Ok 'WSL 已就绪'

        Write-Info "正在透传设备 $busid 到 WSL..."
        $attachOut = usbipd attach --wsl --busid $busid
        $attachStr = ($attachOut -join ' ')

        if ($attachStr -match 'error|failed|busy' -and $attachStr -notmatch 'already') {
            Write-Warn '首次透传失败，2 秒后重试...'
            Start-Sleep -Seconds 2
            $attachOut = usbipd attach --wsl --busid $busid
            $attachStr = ($attachOut -join ' ')
        }

        if ($LASTEXITCODE -ne 0 -and $attachStr -match 'error|failed') {
            Write-Err "透传失败：$attachStr"
            Write-Warn '该设备可能被其他软件占用（串口助手/XCOM 等），请先关闭占用软件'
            $retry = (Read-Host '  是否重新选择其他设备？[Y/N]').Trim().ToUpper()
            if ($retry -ne 'Y') { break }
            continue
        }

        # 加载 USB 串口内核驱动（attach 成功后驱动未加载则设备不会出现）
        Write-Info '加载 USB 串口内核驱动（ch341 / cp210x / cdc_acm）...'
        & wsl -d $DISTRO_NAME -- bash -c 'modprobe ch341 2>/dev/null; modprobe cp210x 2>/dev/null; modprobe cdc_acm 2>/dev/null; true'

        Write-Info '等待 WSL 识别串口节点（最多 10 秒）...'
        $devFound = $false
        for ($w = 1; $w -le 5; $w++) {
            Start-Sleep -Seconds 2
            $devNodes = & wsl -d $DISTRO_NAME -- bash -c 'ls /dev/ttyUSB* /dev/ttyACM* 2>/dev/null'
            $devStr   = ($devNodes -join ' ').Trim()
            if ($devStr) {
                $serialDev   = $devStr.Split()[0]
                $bindSuccess = $true
                Write-Ok "串口节点已出现：$devStr"
                $devFound = $true
                break
            }
        }

        if (-not $devFound) {
            Write-Warn 'WSL 内未出现串口节点（/dev/ttyUSB* 或 /dev/ttyACM*）'
            Write-Warn '可能原因：① 选择了非串口设备（鼠标/键盘/U盘等）'
            Write-Warn '          ② 串口驱动未加载，可在 WSL 内运行：modprobe ch341 或 modprobe cp210x'
            Write-Warn '          ③ 开发板未上电或 USB 线接触不良'
            Write-Host ''
            Write-Host '  请确认：开发板已上电，Windows 设备管理器中能看到 CH340/COM 口' -ForegroundColor Yellow
            Write-Host ''
            usbipd detach --busid $busid | Out-Null
            usbipd unbind --busid $busid | Out-Null
            $retry = (Read-Host '  是否重新选择其他 USB 设备？[Y/N]').Trim().ToUpper()
            if ($retry -ne 'Y') { break }
        }

    } while (-not $bindSuccess)

    $ErrorActionPreference = 'Stop'
}

# ────────────────────────────────────────────────────────────
# 完成汇总
# ────────────────────────────────────────────────────────────
Write-Host ''
Write-Host '  ╔════════════════════════════════════════════════════════════╗' -ForegroundColor Green
Write-Host '  ║                  ✓  全部安装完成！                         ║' -ForegroundColor Green
Write-Host '  ╠════════════════════════════════════════════════════════════╣' -ForegroundColor Green
Write-Host "  ║  WSL 发行版   : $DISTRO_NAME" -ForegroundColor White
Write-Host "  ║  TFTP 目录    : D:\tftp（Windows）<--> /mnt/d/tftp（WSL）  ║" -ForegroundColor White
Write-Host "  ║  串口节点     : $serialDev（透传成功后可用）" -ForegroundColor White
Write-Host '  ╠════════════════════════════════════════════════════════════╣' -ForegroundColor Green
Write-Host '  ║  常用操作：                                                ║' -ForegroundColor Cyan
Write-Host "  ║  进入 WSL     : wsl -d $DISTRO_NAME" -ForegroundColor White
Write-Host "  ║  连接串口     : picocom -b 115200 $serialDev" -ForegroundColor White
Write-Host '  ║  编译工程     : cd /root/workspace/hi_aiot_solution        ║' -ForegroundColor White
Write-Host '  ║                 bash scripts/build.sh --target cv610_ev_board refs ai_table_lamp  ║' -ForegroundColor White
Write-Host '  ╠════════════════════════════════════════════════════════════╣' -ForegroundColor Green
Write-Host '  ║  每次重新使用（重插 USB 后）：                             ║' -ForegroundColor Cyan
Write-Host '  ║  1. usbipd attach --wsl --busid <BUSID>                   ║' -ForegroundColor White
Write-Host '  ║  2. wsl -d Ubuntu-aiot-22.04                              ║' -ForegroundColor White
Write-Host "  ║  3. picocom -b 115200 $serialDev" -ForegroundColor White
Write-Host '  ╚════════════════════════════════════════════════════════════╝' -ForegroundColor Green
Write-Host ''

Read-Host '按回车键退出'
