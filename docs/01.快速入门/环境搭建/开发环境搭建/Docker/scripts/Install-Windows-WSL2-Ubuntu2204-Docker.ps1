#Requires -RunAsAdministrator
<#
.SYNOPSIS
    WSL2 + Ubuntu 22.04 + Docker 一键安装脚本（含串口透传 + TFTP 服务）
.DESCRIPTION
    全自动完成：WSL2功能启用、WSL2镜像网络配置、Ubuntu 22.04安装、
    OpenSSH/Docker CE安装、wsl.conf开机自启配置、华为云镜像拉取、
    容器创建（含TFTP服务、picocom串口工具）及开发环境初始化。
    自动安装 usbipd-win 串口透传工具（bind/attach 每次使用时手动执行）。
    支持重启后自动续期（通过计划任务），支持自选安装驱动器。
.NOTES
    - 必须以管理员身份运行
    - 首次运行若需启用 Windows 功能，会自动重启并续期
    - 全程日志保存在 C:\wsl_setup\setup.log
#>

Set-StrictMode -Off
$ErrorActionPreference = "Continue"

# ================================================================
# 全局配置（$SETUP_DIR 固定在 C: 存放脚本状态，体积极小）
# ================================================================
$SCRIPT_PATH  = $PSCommandPath
$SETUP_DIR    = "C:\wsl_setup"
$LOG_FILE     = "$SETUP_DIR\setup.log"
$PHASE_FILE   = "$SETUP_DIR\phase.txt"
$DRIVE_FILE       = "$SETUP_DIR\install_drive.txt"     # 持久化驱动器选择
$DISTRO_FILE      = "$SETUP_DIR\selected_distro.txt"   # 持久化已选 Ubuntu 版本
$TASK_NAME        = "WSL2_Setup_AutoResume"
$PREFERRED_DISTRO = "Ubuntu-22.04"   # 无已有 Ubuntu 时默认安装的版本
$DISTRO           = $PREFERRED_DISTRO # 实际使用版本（启动时由检测结果动态确定）
$DOCKER_IMAGE_BASE = "swr.cn-north-4.myhuaweicloud.com/hi_spark/wukun"
$DOCKER_IMAGE_TAG  = "1.1.0"
$DOCKER_IMAGE      = "${DOCKER_IMAGE_BASE}:${DOCKER_IMAGE_TAG}"
$CONTAINER    = "wukun1"
$WIN_MOUNT    = "D:\tftp"            # Windows 侧共享目录（存放待下载固件）
$WSL_MOUNT    = "/mnt/d/tftp"        # WSL 侧路径
$CONT_MOUNT   = "/srv/tftp"          # 容器内 TFTP 服务目录

$WSLCONFIG_PATH = "$env:USERPROFILE\.wslconfig"

# ================================================================
# 工具函数
# ================================================================

function Initialize-Env {
    if (-not (Test-Path $SETUP_DIR)) {
        New-Item -ItemType Directory -Path $SETUP_DIR -Force | Out-Null
    }
}

function Write-Log {
    param([string]$Msg, [string]$Level = "INFO")
    $ts     = Get-Date -Format "HH:mm:ss"
    $colors = @{ INFO="Cyan"; WARN="Yellow"; ERROR="Red"; OK="Green" }
    $icons  = @{ INFO="  ●"; WARN="  ⚠"; ERROR="  ✗"; OK="  ✓" }
    Write-Host "$($icons[$Level]) $Msg" -ForegroundColor $colors[$Level]
    Add-Content -Path $LOG_FILE -Value "[$ts][$Level] $Msg" -EA SilentlyContinue
}

function Write-Section {
    param([string]$Title)
    Write-Host ""
    Write-Host "  ┌─────────────────────────────────────────────────────────┐" -ForegroundColor Magenta
    Write-Host "  │  $Title" -ForegroundColor Magenta
    Write-Host "  └─────────────────────────────────────────────────────────┘" -ForegroundColor Magenta
    Write-Host ""
    Add-Content -Path $LOG_FILE -Value "[$(Get-Date -Format 'HH:mm:ss')][SECTION] $Title" -EA SilentlyContinue
}

function Get-Phase {
    if (Test-Path $PHASE_FILE) {
        $v = (Get-Content $PHASE_FILE -Raw -EA SilentlyContinue).Trim()
        if ($v -match '^\d+$') { return [int]$v }
    }
    return 1
}

function Save-Phase {
    param([int]$p)
    Initialize-Env
    $p | Out-File $PHASE_FILE -Encoding utf8 -Force
}

function Register-AutoResume {
    if (-not $SCRIPT_PATH) {
        Write-Log "脚本路径未知，无法注册计划任务（请确保以 .ps1 文件方式运行）" "WARN"
        return
    }
    $action    = New-ScheduledTaskAction -Execute "PowerShell.exe" `
                   -Argument "-NoProfile -ExecutionPolicy Bypass -WindowStyle Normal -File `"$SCRIPT_PATH`""
    $trigger   = New-ScheduledTaskTrigger -AtLogOn -User $env:USERNAME
    $principal = New-ScheduledTaskPrincipal -UserId $env:USERNAME -RunLevel Highest
    $settings  = New-ScheduledTaskSettingsSet -ExecutionTimeLimit (New-TimeSpan -Hours 2)
    Register-ScheduledTask -TaskName $TASK_NAME -Action $action -Trigger $trigger `
        -Principal $principal -Settings $settings -Force | Out-Null
    Write-Log "已注册开机续期计划任务：$TASK_NAME" "OK"
}

function Remove-AutoResume {
    if (Get-ScheduledTask -TaskName $TASK_NAME -EA SilentlyContinue) {
        Unregister-ScheduledTask -TaskName $TASK_NAME -Confirm:$false
        Write-Log "已清除计划任务：$TASK_NAME" "OK"
    }
}

function Enable-WinFeature {
    param([string]$Name, [string]$Label)
    $info = dism.exe /online /get-featureinfo /featurename:$Name 2>&1
    if (($info -join "") -match "State : Enabled") {
        Write-Log "$Label 已启用" "OK"; return $false
    }
    Write-Log "正在启用 $Label..."
    dism.exe /online /enable-feature /featurename:$Name /all /norestart 2>&1 | Out-Null
    $code = $LASTEXITCODE
    if ($code -eq 0 -or $code -eq 3010) {
        Write-Log "$Label 启用成功" "OK"; return ($code -eq 3010)
    }
    Write-Log "启用 $Label 失败 (退出码: $code)" "ERROR"; exit 1
}

function Test-DistroReady {
    $out = wsl -d $DISTRO -u root -- bash -c "echo _READY_" 2>&1
    return (($out -join "") -match "_READY_")
}

function Wait-DockerDaemon {
    Write-Log "正在等待 Docker 后台服务启动..."
    for ($i = 1; $i -le 30; $i++) {
        $out = wsl -d $DISTRO -u root -- bash -c "docker info 2>&1" 2>&1
        $joined = $out -join ""
        if ($joined -match "Server Version|Containers:") {
            Write-Log "Docker 后台服务已就绪" "OK"; return $true
        }
        Start-Sleep -Seconds 2
    }
    Write-Log "Docker 后台服务启动超时，请稍后重试" "ERROR"; return $false
}

function Write-UnixFile {
    param([string]$Path, [string]$Content)
    $utf8NoBom = [System.Text.UTF8Encoding]::new($false)
    [System.IO.File]::WriteAllText($Path, $Content.Replace("`r`n", "`n"), $utf8NoBom)
}

# ----------------------------------------------------------------
# WSL2 镜像网络配置（.wslconfig）
# 使 WSL2 与 Windows 共享同一 IP，确保单板可访问 TFTP 服务
# ----------------------------------------------------------------
function Set-WSLMirrorConfig {
    $requiredBlock = @"
[wsl2]
networkingMode=mirrored
dnsTunneling=true
firewall=true
autoProxy=true
"@
    if (Test-Path $WSLCONFIG_PATH) {
        $existing = Get-Content $WSLCONFIG_PATH -Raw -Encoding UTF8 -EA SilentlyContinue
        if ($existing -match "networkingMode\s*=\s*mirrored") {
            Write-Log ".wslconfig 镜像网络模式已配置，跳过" "OK"
            return
        }
        Write-Log ".wslconfig 已存在，追加镜像网络配置..." "WARN"
        if ($existing -notmatch "\[wsl2\]") {
            $content = $existing.TrimEnd() + "`r`n`r`n" + $requiredBlock
        } else {
            $content = $existing.TrimEnd() + "`r`nnetworkingMode=mirrored`r`ndnsTunneling=true`r`nfirewall=true`r`nautoProxy=true`r`n"
        }
        [System.IO.File]::WriteAllText($WSLCONFIG_PATH, $content, [System.Text.Encoding]::UTF8)
    } else {
        Write-Log "创建 .wslconfig（WSL2 镜像网络模式）..."
        [System.IO.File]::WriteAllText($WSLCONFIG_PATH, $requiredBlock, [System.Text.Encoding]::UTF8)
    }
    Write-Log ".wslconfig 镜像网络配置写入完成（重启 WSL 后生效）" "OK"
}

function Remove-WSLMirrorConfig {
    if (-not (Test-Path $WSLCONFIG_PATH)) { return }
    $c = Get-Content $WSLCONFIG_PATH -Raw -Encoding UTF8 -EA SilentlyContinue
    $c = $c -replace '(?m)^\s*networkingMode\s*=.*(\r?\n|$)', ''
    $c = $c -replace '(?m)^\s*dnsTunneling\s*=.*(\r?\n|$)', ''
    $c = $c -replace '(?m)^\s*firewall\s*=.*(\r?\n|$)', ''
    $c = $c -replace '(?m)^\s*autoProxy\s*=.*(\r?\n|$)', ''
    [System.IO.File]::WriteAllText($WSLCONFIG_PATH, $c, [System.Text.Encoding]::UTF8)
}

function Test-WSL2Network {
    $r = wsl -d $DISTRO -u root -- bash -c "timeout 5 ping -c 1 -W 3 8.8.8.8 >/dev/null 2>&1 && echo OK || echo FAIL" 2>&1
    return (($r -join "") -match "OK")
}

function Ensure-WSLNetwork {
    # 已有网络则直接返回
    if (Test-WSL2Network) { Write-Log "WSL2 网络连通正常" "OK"; return }

    Write-Log "WSL2 网络不通，开始诊断..." "WARN"

    # 优先检查：IPv6 被禁用是镜像网络断网的最常见原因
    $ipv6Val = (Get-ItemProperty "HKLM:\SYSTEM\CurrentControlSet\Services\Tcpip6\Parameters" `
        -Name "DisabledComponents" -EA SilentlyContinue).DisabledComponents
    if ($ipv6Val -and $ipv6Val -ne 0) {
        Write-Log "根因：IPv6 已被禁用（0x$('{0:X2}' -f $ipv6Val)），WSL2 镜像模式需要 IPv6" "WARN"
        Write-Log "正在自动启用 IPv6..." "WARN"
        Set-ItemProperty "HKLM:\SYSTEM\CurrentControlSet\Services\Tcpip6\Parameters" `
            -Name "DisabledComponents" -Value 0 -Type DWord
        Write-Log "IPv6 已启用，需要重启系统后镜像网络才能生效" "OK"
        Register-AutoResume
        Write-Host ""
        Write-Host "  系统将在 10 秒后自动重启，重启后将自动继续安装..." -ForegroundColor Yellow
        for ($i = 10; $i -gt 0; $i--) {
            Write-Host "  $i..." -ForegroundColor Yellow -NoNewline; Start-Sleep 1
        }
        Write-Host ""; Restart-Computer -Force; exit
    }

    # IPv6 正常但仍断网，尝试重启 WSL（可能 .wslconfig 刚写入尚未生效）
    Write-Log "IPv6 正常，尝试重启 WSL 使镜像网络配置生效..." "WARN"
    wsl --shutdown
    Start-Sleep -Seconds 5
    wsl -d $DISTRO -u root -- bash -c "echo ready" | Out-Null
    Start-Sleep -Seconds 3

    if (Test-WSL2Network) { Write-Log "WSL2 网络已恢复（镜像模式）" "OK"; return }

    # 最后回退：改用 NAT 模式
    Write-Log "镜像模式仍不通，回退到 NAT 模式..." "WARN"
    Remove-WSLMirrorConfig
    wsl --shutdown
    Start-Sleep -Seconds 5
    wsl -d $DISTRO -u root -- bash -c "echo ready" | Out-Null
    Start-Sleep -Seconds 3

    if (Test-WSL2Network) {
        Write-Log "WSL2 网络已恢复（NAT 模式）" "OK"
        Write-Log "注意：NAT 模式下单板无法直接访问 TFTP，需配置 Windows 端口转发" "WARN"
    } else {
        Write-Log "WSL2 仍无法访问网络，请检查 Windows 防火墙或网络适配器配置" "ERROR"
        exit 1
    }
}

# ----------------------------------------------------------------
# WSL DNS 检测与修复
# 处理：符号链接 resolv.conf、WSL 重启生效、备用 DNS
# ----------------------------------------------------------------
function Test-WSLDns {
    # 用 getent（无需额外工具），比 nslookup 更可靠
    $r = wsl -d $DISTRO -u root -- bash -c "timeout 5 getent hosts mirrors.aliyun.com >/dev/null 2>&1 && echo OK || echo FAIL" 2>&1
    return (($r -join "") -match "OK")
}

function Repair-WSLDns {
    if (Test-WSLDns) { Write-Log "WSL DNS 解析正常" "OK"; return }

    Write-Log "WSL DNS 解析失败，开始自动修复..." "WARN"

    # 步骤1：删除符号链接，写入真实 resolv.conf（防止 WSL 覆盖）
    wsl -d $DISTRO -u root -- bash -c @"
rm -f /etc/resolv.conf
printf 'nameserver 8.8.8.8\nnameserver 114.114.114.114\n' > /etc/resolv.conf
"@

    # 步骤2：禁止 WSL 自动覆盖 resolv.conf
    $hasFlag = wsl -d $DISTRO -u root -- bash -c "grep -q 'generateResolvConf' /etc/wsl.conf 2>/dev/null && echo YES" 2>&1
    if (($hasFlag -join "") -notmatch "YES") {
        wsl -d $DISTRO -u root -- bash -c "printf '\n[network]\ngenerateResolvConf=false\n' >> /etc/wsl.conf"
        Write-Log "已禁用 WSL 自动覆盖 DNS（generateResolvConf=false）" "OK"
    }

    # 验证第一次修复
    if (Test-WSLDns) { Write-Log "DNS 修复成功（8.8.8.8）" "OK"; return }

    # 步骤3：重启 WSL 以应用 .wslconfig 镜像网络设置
    Write-Log "重启 WSL 以激活镜像网络模式..." "WARN"
    wsl --shutdown
    Start-Sleep -Seconds 5
    wsl -d $DISTRO -u root -- bash -c "echo ready" | Out-Null
    Start-Sleep -Seconds 3

    # 重启后 resolv.conf 可能被覆盖，再写一次
    wsl -d $DISTRO -u root -- bash -c @"
rm -f /etc/resolv.conf
printf 'nameserver 8.8.8.8\nnameserver 114.114.114.114\n' > /etc/resolv.conf
"@

    if (Test-WSLDns) {
        Write-Log "DNS 修复成功（重启 WSL 后生效）" "OK"
    } else {
        Write-Log "DNS 仍无法解析，请检查：" "WARN"
        Write-Log "  1. Windows 防火墙是否阻止 WSL2 出站流量" "WARN"
        Write-Log "  2. 在 PowerShell 中运行 nslookup mirrors.aliyun.com 确认 Windows DNS 正常" "WARN"
        Write-Log "  3. 如有 VPN/代理，确认 WSL2 可以通过代理访问网络" "WARN"
    }
}

# ----------------------------------------------------------------
# 安装 usbipd-win（USB 串口透传工具）
# ----------------------------------------------------------------
function Install-Usbipd {
    if (Get-Command usbipd -EA SilentlyContinue) {
        Write-Log "usbipd-win 已安装，跳过" "OK"; return
    }
    Write-Log "安装 usbipd-win（USB 串口透传工具）..."
    winget install dorssel.usbipd-win --silent --accept-package-agreements --accept-source-agreements 2>&1 | Out-Null
    if ($LASTEXITCODE -ne 0) {
        Write-Log "usbipd-win 自动安装失败，请手动执行：winget install dorssel.usbipd-win" "WARN"
        return
    }
    # 刷新当前会话 PATH
    $env:PATH = [System.Environment]::GetEnvironmentVariable("PATH","Machine") + ";" +
                [System.Environment]::GetEnvironmentVariable("PATH","User")
    Write-Log "usbipd-win 安装完成" "OK"
}

# ----------------------------------------------------------------
# 驱动器选择：首次运行弹出选项，重启续期时从文件恢复
# ----------------------------------------------------------------
function Select-InstallDrive {
    if (Test-Path $DRIVE_FILE) {
        $saved = (Get-Content $DRIVE_FILE -Raw -EA SilentlyContinue).Trim()
        if ($saved -match '^[CDEF]$') {
            Write-Log "恢复安装配置：目标驱动器 = ${saved}:" "OK"
            return $saved
        }
    }

    Write-Host ""
    Write-Host "  ┌──────────────────────────────────────────────────────────┐" -ForegroundColor Cyan
    Write-Host "  │        请选择将系统安装到哪个磁盘                         │" -ForegroundColor Cyan
    Write-Host "  │  Ubuntu 系统 + Docker 镜像大约需要 15~20 GB 空间         │" -ForegroundColor Cyan
    Write-Host "  │  建议选剩余空间标注【充足，推荐】的磁盘                   │" -ForegroundColor Cyan
    Write-Host "  ├──────────────────────────────────────────────────────────┤" -ForegroundColor Cyan

    foreach ($letter in @("C", "D", "E", "F")) {
        if (Test-Path "${letter}:\") {
            $drv    = Get-PSDrive -Name $letter -EA SilentlyContinue
            $freeGB = [math]::Round($drv.Free / 1GB, 1)
            $totGB  = [math]::Round(($drv.Free + $drv.Used) / 1GB, 1)
            $hint   = if ($freeGB -ge 20) {"充足，推荐"} elseif ($freeGB -ge 10) {"尚可，可用"} else {"空间不足，不建议"}
            Write-Host ("  │  输入 {0}  →  {0}: 盘   剩余 {1,6} GB / 总 {2,6} GB  [{3}]" -f $letter, $freeGB, $totGB, $hint) -ForegroundColor White
        } else {
            Write-Host "  │  $letter - ${letter}: 盘   （此磁盘不存在，不可选）" -ForegroundColor DarkGray
        }
    }

    Write-Host "  └──────────────────────────────────────────────────────────┘" -ForegroundColor Cyan
    Write-Host ""

    do {
        $choice = (Read-Host "  请输入磁盘字母（C / D / E / F），直接按回车则默认安装到 C 盘").ToUpper().Trim()
        if ([string]::IsNullOrEmpty($choice)) { $choice = "C" }
    } while ($choice -notin @("C", "D", "E", "F"))

    if (-not (Test-Path "${choice}:\")) {
        Write-Log "${choice}: 驱动器不存在，自动回退到 C:" "WARN"
        $choice = "C"
    }

    $choice | Out-File $DRIVE_FILE -Encoding utf8 -Force
    Write-Log "安装目标驱动器：${choice}:" "OK"
    return $choice
}

# ----------------------------------------------------------------
# Ubuntu 版本检测：自动识别已安装的 Ubuntu，询问用户是否沿用
# ----------------------------------------------------------------
function Resolve-ActiveDistro {
    if (Test-Path $DISTRO_FILE) {
        $saved = (Get-Content $DISTRO_FILE -Raw -EA SilentlyContinue).Trim()
        if ($saved) { Write-Log "恢复上次配置：Ubuntu 版本 = $saved" "OK"; return $saved }
    }

    $allDistros = @(wsl --list --quiet 2>&1 |
        ForEach-Object { ($_ -replace '\(Default\)','') -replace '\x00','' } |
        ForEach-Object { $_.Trim() } |
        Where-Object { $_ -match "^Ubuntu" })

    $has2204 = @($allDistros | Where-Object { $_ -eq "Ubuntu-22.04" })
    $others  = @($allDistros | Where-Object { $_ -ne "Ubuntu-22.04" })

    if ($has2204.Count -gt 0) {
        Write-Log "检测到 Ubuntu-22.04 已安装，将直接使用，跳过安装步骤" "OK"
        "Ubuntu-22.04" | Out-File $DISTRO_FILE -Encoding utf8 -Force
        return "Ubuntu-22.04"
    }

    if ($others.Count -eq 0) {
        Write-Log "未检测到已安装的 Ubuntu，将安装 Ubuntu-22.04" "INFO"
        "Ubuntu-22.04" | Out-File $DISTRO_FILE -Encoding utf8 -Force
        return "Ubuntu-22.04"
    }

    # 情况三：有其他版本的 Ubuntu → 询问用户
    Write-Host ""
    Write-Host "  检测到以下已安装的 Ubuntu 版本（非 22.04）：" -ForegroundColor Yellow
    for ($i = 0; $i -lt $others.Count; $i++) {
        Write-Host ("    {0}. {1}" -f ($i+1), $others[$i]) -ForegroundColor White
    }
    Write-Host ""
    Write-Host "  输入序号  → 使用该已有版本（不再安装新系统）" -ForegroundColor Yellow
    Write-Host "  输入 N   → 另外安装 Ubuntu-22.04（两个系统共存）" -ForegroundColor Yellow
    Write-Host ""

    do {
        $uInput = (Read-Host "  请输入选择").Trim().ToUpper()
    } while ($uInput -ne "N" -and -not ($uInput -match '^\d+$' -and [int]$uInput -ge 1 -and [int]$uInput -le $others.Count))

    if ($uInput -eq "N") {
        Write-Log "用户选择另外安装 Ubuntu-22.04" "OK"
        $chosen = "Ubuntu-22.04"
    } else {
        $chosen = $others[[int]$uInput - 1]
        Write-Log "用户选择使用已有版本：$chosen" "OK"
    }

    $chosen | Out-File $DISTRO_FILE -Encoding utf8 -Force
    return $chosen
}

# ----------------------------------------------------------------
# WSL 迁移：将指定发行版从 C: export 后重新 import 到目标驱动器
# ----------------------------------------------------------------
function Invoke-WSLMigration {
    param([string]$Drive, [string]$DistroName = "Ubuntu-22.04")
    if ($Drive -eq "C") { return }

    $safeName  = $DistroName -replace '[^A-Za-z0-9\-.]', '_'
    $targetDir = "${Drive}:\WSL\$safeName"
    $exportTar = "${Drive}:\WSL\${safeName}_export.tar"

    if (Test-Path "$targetDir\ext4.vhdx") {
        Write-Log "$DistroName 已在 ${Drive}: 盘，无需迁移" "OK"; return
    }

    Write-Log "正在将 $DistroName 从 C: 盘迁移到 ${Drive}: 盘，请勿关闭窗口..."
    Write-Log "共分三步，预计需要 3~8 分钟，请耐心等待" "WARN"

    New-Item -ItemType Directory -Path $targetDir -Force | Out-Null

    Write-Log "第 1 步（共 3 步）：正在打包 Ubuntu 系统文件，请等待..."
    wsl --export $DistroName $exportTar
    if ($LASTEXITCODE -ne 0) { Write-Log "打包失败，迁移中止，请重新运行脚本" "ERROR"; exit 1 }
    Write-Log "打包完成" "OK"

    Write-Log "第 2 步（共 3 步）：正在从 C: 盘移除旧的安装记录..."
    wsl --unregister $DistroName
    if ($LASTEXITCODE -ne 0) { Write-Log "移除失败，请重新运行脚本" "ERROR"; exit 1 }

    Write-Log "第 3 步（共 3 步）：正在将系统还原到 ${Drive}: 盘，请等待..."
    wsl --import $DistroName $targetDir $exportTar --version 2
    if ($LASTEXITCODE -ne 0) { Write-Log "还原失败，请重新运行脚本" "ERROR"; exit 1 }

    wsl --set-default $DistroName 2>&1 | Out-Null

    Write-Log "清理临时打包文件..."
    Remove-Item $exportTar -Force -EA SilentlyContinue

    Write-Log "迁移完成！$DistroName 已存放在 ${Drive}: 盘（路径：$targetDir）" "OK"
}

# ================================================================
# 入口
# ================================================================

Initialize-Env

Write-Host ""
Write-Host "  ╔════════════════════════════════════════════════════════════╗" -ForegroundColor Cyan
Write-Host "  ║   WSL2 + Ubuntu 22.04 + Docker 一键安装脚本               ║" -ForegroundColor Cyan
Write-Host "  ║   含：TFTP 服务 / 串口透传 / 镜像网络 / 防火墙配置        ║" -ForegroundColor Cyan
Write-Host "  ║   日志: $LOG_FILE" -ForegroundColor DarkCyan
Write-Host "  ╚════════════════════════════════════════════════════════════╝" -ForegroundColor Cyan

$INSTALL_DRIVE   = Select-InstallDrive
$DISTRO          = Resolve-ActiveDistro
$WSL_INSTALL_DIR = "${INSTALL_DRIVE}:\WSL\$DISTRO"

# 验证已保存的发行版是否真实存在于 WSL，避免静默失败
$_wslList = @(wsl --list --quiet 2>&1 |
    ForEach-Object { ($_ -replace '\(Default\)','') -replace '\x00','' } |
    ForEach-Object { $_.Trim() } | Where-Object { $_ -ne "" })
if ($DISTRO -notin $_wslList) {
    Write-Log "警告：已保存的发行版 '$DISTRO' 在 WSL 中不存在，重置配置..." "WARN"
    Remove-Item $DISTRO_FILE -Force -EA SilentlyContinue
    Remove-Item $PHASE_FILE  -Force -EA SilentlyContinue
    $DISTRO = Resolve-ActiveDistro
    $WSL_INSTALL_DIR = "${INSTALL_DRIVE}:\WSL\$DISTRO"
    Save-Phase 2
    $phase = 2
    Write-Log "重新从阶段 2 开始（发行版：$DISTRO）" "WARN"
}

# 检测已安装发行版的 Ubuntu codename（jammy/noble/focal 等），用于 sources.list
# 仅在 distro 已就绪时才能检测，否则先置空（Phase 3 前会重新检测）
$UBUNTU_CODENAME = ""
$_codeOut = wsl -d $DISTRO -u root -- bash -c "lsb_release -cs 2>/dev/null" 2>&1
$_code = ($_codeOut -join "").Trim()
if ($_code -match "^[a-z]+$") { $UBUNTU_CODENAME = $_code }

$phase = Get-Phase
Write-Log "当前安装阶段: $phase / 5  |  目标驱动器: ${INSTALL_DRIVE}:  |  Ubuntu 版本: $DISTRO  |  Codename: $(if($UBUNTU_CODENAME){$UBUNTU_CODENAME}else{'(安装后检测)'})"

# ================================================================
# 预检：IPv6（每次运行都检查，不受 Phase 限制）
# WSL2 镜像网络强依赖 IPv6，DisabledComponents 非零时镜像模式完全失效
# ================================================================
$_ipv6Raw = (Get-ItemProperty "HKLM:\SYSTEM\CurrentControlSet\Services\Tcpip6\Parameters" `
    -Name "DisabledComponents" -EA SilentlyContinue).DisabledComponents
$_ipv6Int = 0; [int]::TryParse("$_ipv6Raw", [ref]$_ipv6Int) | Out-Null
if ($_ipv6Int -ne 0) {
    Write-Log "检测到 IPv6 已被禁用（DisabledComponents=0x$('{0:X2}' -f $_ipv6Int)），WSL2 镜像网络无法工作" "WARN"
    Write-Log "正在自动修复 IPv6..." "WARN"
    Set-ItemProperty "HKLM:\SYSTEM\CurrentControlSet\Services\Tcpip6\Parameters" `
        -Name "DisabledComponents" -Value 0 -Type DWord
    Set-WSLMirrorConfig
    Register-AutoResume
    Write-Host ""
    Write-Host "  IPv6 已启用，系统将在 10 秒后自动重启，重启后从阶段 $phase 继续..." -ForegroundColor Yellow
    for ($i = 10; $i -gt 0; $i--) {
        Write-Host "  $i..." -ForegroundColor Yellow -NoNewline; Start-Sleep 1
    }
    Write-Host ""; Restart-Computer -Force; exit
}
Write-Log "IPv6 状态正常，WSL2 镜像网络可用" "OK"
Set-WSLMirrorConfig

# ================================================================
# 阶段 1 — 启用 Windows 功能 + 配置 WSL2 镜像网络
# ================================================================
if ($phase -eq 1) {
    Write-Section "阶段 1/5 — 开启 Windows 的 Linux 子系统功能，配置镜像网络"

    $r1 = Enable-WinFeature "Microsoft-Windows-Subsystem-Linux" "WSL (Linux 子系统)"
    $r2 = Enable-WinFeature "VirtualMachinePlatform"            "Virtual Machine Platform"
    $needReboot = $r1 -or $r2

    # 配置 .wslconfig 镜像网络（预检已调用，此处幂等跳过）
    Set-WSLMirrorConfig

    Save-Phase 2

    if ($needReboot) {
        Register-AutoResume
        Write-Log "Windows 功能已启用，需要重启系统" "WARN"
        Write-Host ""
        Write-Host "  系统将在 10 秒后自动重启，重启后将继续安装..." -ForegroundColor Yellow
        for ($i = 10; $i -gt 0; $i--) {
            Write-Host "  $i..." -ForegroundColor Yellow -NoNewline; Start-Sleep 1
        }
        Write-Host ""; Restart-Computer -Force; exit
    }

    Write-Log "所有 Windows 功能已就绪，无需重启" "OK"
    $phase = 2
}

# ================================================================
# 阶段 2 — 安装 Ubuntu 22.04（+ 迁移到目标驱动器）
# ================================================================
if ($phase -eq 2) {
    Write-Section "阶段 2/5 — 安装 Ubuntu 22.04 Linux 系统"
    Remove-AutoResume

    Write-Log "更新 WSL 至最新版本（最多等待 30 秒，超时自动跳过）..."
    $wslUpdateProc = Start-Process -FilePath "wsl.exe" -ArgumentList "--update" -NoNewWindow -PassThru -EA SilentlyContinue
    if ($wslUpdateProc) {
        $wslUpdateProc | Wait-Process -Timeout 30 -EA SilentlyContinue
        if (-not $wslUpdateProc.HasExited) {
            $wslUpdateProc.Kill() | Out-Null
            Write-Log "wsl --update 超时，已跳过（不影响后续安装）" "WARN"
        } else {
            Write-Log "WSL 更新完成" "OK"
        }
    } else {
        Write-Log "wsl --update 启动失败，已跳过" "WARN"
    }

    Write-Log "设置 WSL2 为默认版本..."
    wsl --set-default-version 2 2>&1 | Out-Null
    Write-Log "WSL2 已设置为默认版本" "OK"

    $listClean = @(wsl --list --quiet 2>&1 |
        ForEach-Object { ($_ -replace '\(Default\)','') -replace '\x00','' } |
        ForEach-Object { $_.Trim() } | Where-Object { $_ -ne "" })
    $alreadyInstalled = ($listClean | Where-Object { $_ -eq $DISTRO }).Count -gt 0

    $wasNewlyInstalled = $false
    if ($alreadyInstalled) {
        Write-Log "$DISTRO 已安装，跳过安装步骤，直接进行后续配置" "OK"
    } else {
        # 检测离线 rootfs：优先 D 盘根目录，其次脚本同目录、C:\wsl_setup\
        $offlineRootfs = $null
        $candidatePaths = @(
            "D:\ubuntu-22.04.5-wsl-amd64.wsl",
            "D:\ubuntu-22.04-wsl-amd64.wsl",
            "D:\ubuntu22.tar.gz",
            "$SETUP_DIR\ubuntu-22.04-wsl-amd64.wsl",
            "$SETUP_DIR\ubuntu22.tar.gz"
        )
        if ($SCRIPT_PATH) {
            $candidatePaths += "$(Split-Path $SCRIPT_PATH)\ubuntu-22.04-wsl-amd64.wsl"
            $candidatePaths += "$(Split-Path $SCRIPT_PATH)\ubuntu22.tar.gz"
        }
        foreach ($cp in $candidatePaths) {
            if ((Test-Path $cp) -and (Get-Item $cp).Length -gt 50MB) {
                $offlineRootfs = $cp; break
            }
        }

        # 若无本地 rootfs，则依次尝试阿里云/清华/USTC/Ubuntu 官方 CDN 下载
        if (-not $offlineRootfs) {
            $rootfsDst  = "$SETUP_DIR\ubuntu-22.04-wsl-amd64.wsl"
            $rootfsUrls = @(
                "https://mirrors.aliyun.com/ubuntu-releases/22.04/ubuntu-22.04.5-wsl-amd64.wsl",
                "https://mirrors.tuna.tsinghua.edu.cn/ubuntu-cloud-images/wsl/jammy/current/ubuntu-jammy-wsl-amd64-wsl.rootfs.tar.gz",
                "https://mirrors.ustc.edu.cn/ubuntu-cloud-images/wsl/jammy/current/ubuntu-jammy-wsl-amd64-wsl.rootfs.tar.gz",
                "https://cloud-images.ubuntu.com/wsl/jammy/current/ubuntu-jammy-wsl-amd64-wsl.rootfs.tar.gz"
            )
            foreach ($url in $rootfsUrls) {
                $srcHost = ([System.Uri]$url).Host
                Write-Log "尝试从 $srcHost 下载 Ubuntu 系统文件（约 500MB~1GB）..."
                try {
                    $ProgressPreference = 'SilentlyContinue'
                    Invoke-WebRequest -Uri $url -OutFile $rootfsDst -UseBasicParsing -TimeoutSec 1800
                    $dlSz = (Get-Item $rootfsDst -EA SilentlyContinue).Length
                    if ($dlSz -gt 50MB) {
                        Write-Log "下载完成（$([math]::Round($dlSz/1MB,0)) MB）" "OK"
                        $offlineRootfs = $rootfsDst
                        break
                    } else {
                        Write-Log "从 $srcHost 下载文件过小，跳过..." "WARN"
                        Remove-Item $rootfsDst -Force -EA SilentlyContinue
                    }
                } catch {
                    Write-Log "从 $srcHost 下载失败，尝试下一个源..." "WARN"
                    Remove-Item $rootfsDst -Force -EA SilentlyContinue
                }
            }
            if (-not $offlineRootfs) {
                Write-Host ""
                Write-Host "  ┌──────────────────────────────────────────────────────────┐" -ForegroundColor Yellow
                Write-Host "  │  ⚠  所有镜像下载均失败！                                 │" -ForegroundColor Yellow
                Write-Host "  │                                                            │" -ForegroundColor Yellow
                Write-Host "  │  推荐：手动下载后重新运行脚本（国内速度最快）：           │" -ForegroundColor Yellow
                Write-Host "  │    1. 浏览器打开：                                        │" -ForegroundColor Yellow
                Write-Host "  │       mirrors.aliyun.com/ubuntu-releases/22.04/           │" -ForegroundColor Yellow
                Write-Host "  │    2. 下载：ubuntu-22.04.5-wsl-amd64.wsl                 │" -ForegroundColor Yellow
                Write-Host "  │    3. 保存到：D:\ubuntu-22.04.5-wsl-amd64.wsl            │" -ForegroundColor Yellow
                Write-Host "  │    4. 重新运行此脚本                                      │" -ForegroundColor Yellow
                Write-Host "  │                                                            │" -ForegroundColor Yellow
                Write-Host "  │  或按 Enter 继续使用微软服务器安装（可能很慢）...        │" -ForegroundColor Yellow
                Write-Host "  └──────────────────────────────────────────────────────────┘" -ForegroundColor Yellow
                Write-Host ""
                $continueChoice = Read-Host "  输入 Q 退出去手动下载，直接按 Enter 继续使用 wsl --install"
                if ($continueChoice.Trim().ToUpper() -eq "Q") {
                    Write-Log "用户选择退出，请下载后重新运行脚本" "WARN"
                    Read-Host "按回车键退出"
                    exit 0
                }
                Write-Log "继续使用微软服务器（wsl --install），可能较慢..." "WARN"
            }
        }

        if ($offlineRootfs) {
            Write-Log "使用本地 rootfs 导入 $DISTRO：$offlineRootfs" "OK"
            $tmpDir = "$env:TEMP\wsl_import_tmp"
            New-Item -ItemType Directory -Path $tmpDir -Force | Out-Null
            wsl --import $DISTRO $tmpDir $offlineRootfs --version 2
            if ($LASTEXITCODE -ne 0) {
                Write-Log "导入失败，请检查文件是否完整后重新运行" "ERROR"
                Read-Host "按回车键退出"
                exit 1
            }
            wsl --set-default $DISTRO 2>&1 | Out-Null
            Write-Log "$DISTRO 导入成功" "OK"
        } else {
            $installOk = $false
            for ($attempt = 1; $attempt -le 2; $attempt++) {
                Write-Log "安装 $DISTRO，第 $attempt 次尝试（--no-launch 静默模式）..."
                wsl --install -d $DISTRO --no-launch 2>&1 | ForEach-Object { Write-Host "    $_" -ForegroundColor DarkGray }
                if ($LASTEXITCODE -eq 0) { $installOk = $true; break }
                Write-Log "第 $attempt 次安装失败，稍后重试..." "WARN"
                Start-Sleep -Seconds 5
            }

            if (-not $installOk) {
                Write-Log "--no-launch 不可用，切换交互式安装..." "WARN"
                Write-Host ""
                Write-Host "  即将弹出 Ubuntu 初始化终端，请按提示操作：" -ForegroundColor Yellow
                Write-Host "    1. 输入用户名（如 ubuntu）" -ForegroundColor Yellow
                Write-Host "    2. 设置密码（输入两次）" -ForegroundColor Yellow
                Write-Host "    3. 完成后关闭 Ubuntu 终端窗口" -ForegroundColor Yellow
                Write-Host "    4. 回到此窗口按 Enter 继续" -ForegroundColor Yellow
                Write-Host ""
                wsl --install -d $DISTRO
                Read-Host "Ubuntu 初始设置完成后，按 Enter 继续"
            } else {
                Start-Sleep -Seconds 3
                $testOut = wsl -d $DISTRO -u root -- bash -c "echo _READY_" 2>&1
                if (($testOut -join "") -notmatch "_READY_") {
                    Write-Log "Ubuntu 需要完成初始用户设置" "WARN"
                    Write-Host "  请在弹出的 Ubuntu 终端中完成设置，关闭后回来按 Enter" -ForegroundColor Yellow
                    Start-Process "wsl.exe" -ArgumentList "-d $DISTRO" -Wait
                    Read-Host "设置完成后，按 Enter 继续"
                }
            }
        }  # end else (no offline rootfs)

        $listClean2 = @(wsl --list --quiet 2>&1 |
            ForEach-Object { ($_ -replace '\(Default\)','') -replace '\x00','' } |
            ForEach-Object { $_.Trim() } | Where-Object { $_ -ne "" })
        if (-not ($listClean2 | Where-Object { $_ -eq $DISTRO })) {
            Write-Log "$DISTRO 安装失败，请手动安装后重新运行脚本" "ERROR"; exit 1
        }
        Write-Log "Ubuntu-22.04 安装成功" "OK"
        $wasNewlyInstalled = $true
    }

    if (-not (Test-DistroReady)) {
        Write-Log "以 root 访问 $DISTRO 失败，尝试打开终端完成设置..." "WARN"
        Start-Process "wsl.exe" -ArgumentList "-d $DISTRO" -Wait
        Read-Host "设置完成后，按 Enter 继续"
    }

    if ($wasNewlyInstalled) {
        Write-Log "请为 Ubuntu root 用户设置登录密码（用于 SSH 等远程登录）..."
        Write-Host ""
        Write-Host "  请输入密码并按回车（输入时不显示字符，属正常现象）" -ForegroundColor Yellow
        Write-Host "  需要输入两次以确认：" -ForegroundColor Yellow
        Write-Host ""
        wsl -d $DISTRO -u root -- passwd
        Write-Log "root 密码设置完成" "OK"
    }

    if ($wasNewlyInstalled -or $INSTALL_DRIVE -ne "C") {
        Invoke-WSLMigration -Drive $INSTALL_DRIVE -DistroName $DISTRO
    }

    Write-Log "$DISTRO 环境就绪（位于 ${INSTALL_DRIVE}:）" "OK"
    Save-Phase 3
    $phase = 3
}

# ================================================================
# 阶段 3 — 配置国内 apt 源 + 安装 OpenSSH + Docker CE + 开机自启
# ================================================================
if ($phase -eq 3) {
    Write-Section "阶段 3/5 — 配置软件源，安装 SSH 远程连接和 Docker CE 工具"

    if (-not (Test-DistroReady)) {
        Write-Log "无法连接到 Ubuntu，请检查 WSL 状态后重试" "ERROR"; exit 1
    }

    # 网络连通性检测：镜像模式不兼容时自动回退到 NAT
    Ensure-WSLNetwork

    # 检测 Ubuntu codename（jammy/noble/focal），用于写入正确的 sources.list
    if (-not $UBUNTU_CODENAME) {
        $_codeOut2 = wsl -d $DISTRO -u root -- bash -c "lsb_release -cs 2>/dev/null" 2>&1
        $_code2 = ($_codeOut2 -join "").Trim()
        if ($_code2 -match "^[a-z]+$") { $UBUNTU_CODENAME = $_code2 }
        else { $UBUNTU_CODENAME = "jammy" }  # 默认回退到 22.04
    }
    Write-Log "Ubuntu codename: $UBUNTU_CODENAME"

    # 配置阿里云 apt 镜像源（写入完整四行，确保 universe/multiverse/security 全部可用）
    $aliyunFull = wsl -d $DISTRO -u root -- bash -c "grep -c '${UBUNTU_CODENAME} main restricted universe' /etc/apt/sources.list 2>/dev/null || echo 0" 2>&1
    $_aliyunCnt = 0; [int]::TryParse(($aliyunFull -join "").Trim(), [ref]$_aliyunCnt) | Out-Null
    if ($_aliyunCnt -ge 1) {
        Write-Log "阿里云 apt 源已配置（完整），跳过" "OK"
    } else {
        Write-Log "写入完整阿里云 Ubuntu ($UBUNTU_CODENAME) 软件源..."
        $sourcesList = @"
deb http://mirrors.aliyun.com/ubuntu/ $UBUNTU_CODENAME main restricted universe multiverse
deb http://mirrors.aliyun.com/ubuntu/ $UBUNTU_CODENAME-updates main restricted universe multiverse
deb http://mirrors.aliyun.com/ubuntu/ $UBUNTU_CODENAME-backports main restricted universe multiverse
deb http://mirrors.aliyun.com/ubuntu/ $UBUNTU_CODENAME-security main restricted universe multiverse
"@
        Write-UnixFile "$SETUP_DIR\sources.list" $sourcesList
        wsl -d $DISTRO -u root -- bash -c "cp /etc/apt/sources.list /etc/apt/sources.list.bak 2>/dev/null || true; cp /mnt/c/wsl_setup/sources.list /etc/apt/sources.list" 2>&1 | Out-Null
        Write-Log "阿里云 apt 源写入完成（含 universe/multiverse/security）" "OK"
    }

    $sshInstalled    = wsl -d $DISTRO -u root -- bash -c "dpkg -l openssh-server 2>/dev/null | grep -q '^ii' && echo YES" 2>&1
    $dockerInstalled = wsl -d $DISTRO -u root -- bash -c "command -v docker >/dev/null 2>&1 && echo YES" 2>&1
    $needAptUpdate   = (($sshInstalled -join "") -notmatch "YES") -or (($dockerInstalled -join "") -notmatch "YES")

    if ($needAptUpdate) {
        Repair-WSLDns
        Write-Log "更新 apt 软件源..."
        $aptUpdateOut = wsl -d $DISTRO -u root -- bash -c "apt-get update 2>&1"
        if ($LASTEXITCODE -ne 0) {
            Write-Log "apt-get update 失败，输出如下：" "WARN"
            $aptUpdateOut | ForEach-Object { Write-Host "    $_" -ForegroundColor DarkYellow }
        } else {
            Write-Log "apt 源更新完成" "OK"
        }
    }

    if (($sshInstalled -join "") -match "YES") {
        Write-Log "OpenSSH 已安装，跳过" "OK"
    } else {
        Write-Log "安装 OpenSSH Server..."
        $sshOut = wsl -d $DISTRO -u root -- bash -c "DEBIAN_FRONTEND=noninteractive apt-get install -y openssh-server 2>&1"
        if ($LASTEXITCODE -ne 0) {
            Write-Log "OpenSSH 安装失败，错误信息：" "ERROR"
            $sshOut | ForEach-Object { Write-Host "    $_" -ForegroundColor Red }
            exit 1
        }
        Write-Log "OpenSSH 安装完成" "OK"
    }

    if (($dockerInstalled -join "") -match "YES") {
        Write-Log "Docker 已安装，跳过" "OK"
    } else {
        Write-Log "安装 Docker CE（阿里云镜像源）..."
        Write-Log "安装 Docker CE 依赖及 GPG 密钥，请稍候..." "WARN"

        # 写安装脚本到临时文件，避免 heredoc 嵌套问题
        Write-UnixFile "$SETUP_DIR\install_docker_ce.sh" @'
#!/bin/bash
set -e
apt-get install -y ca-certificates curl gnupg lsb-release 2>/dev/null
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
'@
        wsl -d $DISTRO -u root -- bash /mnt/c/wsl_setup/install_docker_ce.sh
        if ($LASTEXITCODE -ne 0) {
            Write-Log "Docker CE 安装失败，尝试回退到 docker.io..." "WARN"
            wsl -d $DISTRO -u root -- bash -c "DEBIAN_FRONTEND=noninteractive apt-get install -y docker.io docker-compose" 2>&1 | Out-Null
            if ($LASTEXITCODE -ne 0) { Write-Log "Docker 安装失败" "ERROR"; exit 1 }
            Write-Log "docker.io 安装完成（回退方案）" "OK"
        } else {
            Write-Log "Docker CE 安装完成" "OK"
        }
    }

    $rootLoginOk = wsl -d $DISTRO -u root -- bash -c "grep -q '^PermitRootLogin yes' /etc/ssh/sshd_config 2>/dev/null && echo YES" 2>&1
    if (($rootLoginOk -join "") -notmatch "YES") {
        wsl -d $DISTRO -u root -- bash -c "sed -i 's/^#\?PermitRootLogin.*/PermitRootLogin yes/' /etc/ssh/sshd_config" 2>&1 | Out-Null
        Write-Log "SSH 已配置允许 root 登录" "OK"
    } else {
        Write-Log "SSH root 登录已配置，跳过" "OK"
    }

    $wslConfOk = wsl -d $DISTRO -u root -- bash -c "grep -q 'wsl-boot.sh' /etc/wsl.conf 2>/dev/null && echo YES" 2>&1
    $needWSLRestart = $false
    if (($wslConfOk -join "") -match "YES") {
        Write-Log "wsl.conf 已配置，跳过" "OK"
    } else {
        Write-Log "写入开机自动启动服务的配置文件..."
        Write-UnixFile "$SETUP_DIR\wsl-boot.sh" @"
#!/bin/bash
service ssh start
service docker start
"@
        $wslSrc = "/mnt/c/wsl_setup"
        wsl -d $DISTRO -u root -- bash -c @"
cp $wslSrc/wsl-boot.sh /etc/wsl-boot.sh
chmod +x /etc/wsl-boot.sh
if [ ! -f /etc/wsl.conf ]; then
    printf '[user]\ndefault=root\n\n[boot]\nsystemd=false\ncommand=/bin/bash /etc/wsl-boot.sh\n' > /etc/wsl.conf
else
    grep -q '^\[user\]' /etc/wsl.conf || printf '\n[user]\ndefault=root\n' >> /etc/wsl.conf
    grep -q '^\[boot\]' /etc/wsl.conf  || printf '\n[boot]\nsystemd=false\ncommand=/bin/bash /etc/wsl-boot.sh\n' >> /etc/wsl.conf
fi
"@
        if ($LASTEXITCODE -ne 0) { Write-Log "配置文件安装失败" "ERROR"; exit 1 }
        Write-Log "开机自启配置写入完成（SSH + Docker 随 WSL 启动）" "OK"
        $needWSLRestart = $true
    }

    if ($needWSLRestart) {
        Write-Log "重启 WSL 使配置生效（同时激活镜像网络模式）..."
        wsl --shutdown; Start-Sleep -Seconds 5
        Write-Log "等待服务启动（约 15 秒）..."
        wsl -d $DISTRO -u root -- bash -c "echo 'WSL started'" | Out-Null
        Start-Sleep -Seconds 15
    } else {
        Write-Log "WSL 配置无变更，无需重启" "OK"
    }

    $sshOut = wsl -d $DISTRO -u root -- bash -c "service ssh status 2>&1" 2>&1
    if (($sshOut -join "") -match "running|active") {
        Write-Log "OpenSSH 服务运行正常" "OK"
    } else {
        Write-Log "OpenSSH 未运行（下次 WSL 启动时会自动拉起）" "WARN"
    }

    $dockerPid = wsl -d $DISTRO -u root -- bash -c "pgrep dockerd" 2>&1
    if ($dockerPid -and ($dockerPid -join "").Trim()) {
        Write-Log "Docker 后台服务运行正常" "OK"
    } else {
        Write-Log "Docker 未自动启动，正在手动启动，请稍候..." "WARN"
        wsl -d $DISTRO -u root -- bash -c "nohup dockerd > /var/log/dockerd.log 2>&1 &"
        Start-Sleep -Seconds 15
    }

    Save-Phase 4
    $phase = 4
}

# ================================================================
# 阶段 4 — 安装 usbipd-win + 拉取 Docker 镜像
# ================================================================
if ($phase -eq 4) {
    Write-Section "阶段 4/5 — 安装串口透传工具，下载开发环境镜像文件"

    # 安装 usbipd-win（USB 串口透传）
    Install-Usbipd

    if (-not (Wait-DockerDaemon)) {
        Write-Log "Docker 尚未启动，正在尝试手动启动..." "WARN"
        wsl -d $DISTRO -u root -- bash -c "nohup dockerd > /var/log/dockerd.log 2>&1 &"
        Start-Sleep -Seconds 10
        if (-not (Wait-DockerDaemon)) {
            Write-Log "Docker 启动失败，请检查后重试！" "ERROR"
            Write-Log "调试：wsl -d $DISTRO -u root -- cat /var/log/dockerd.log" "WARN"
            exit 1
        }
    }

    Write-Host ""
    Write-Host "  当前默认镜像版本：$DOCKER_IMAGE_TAG（版本号格式示例：1.1.0 / 1.2.0）" -ForegroundColor Cyan
    do {
        $inputTag = (Read-Host "  请输入镜像版本号（直接回车使用默认版本 $DOCKER_IMAGE_TAG）").Trim()
        if ([string]::IsNullOrEmpty($inputTag)) {
            Write-Log "使用默认镜像版本：$DOCKER_IMAGE" "OK"; break
        } elseif ($inputTag -match '^\d+\.\d+\.\d+$') {
            $DOCKER_IMAGE_TAG = $inputTag
            $DOCKER_IMAGE     = "${DOCKER_IMAGE_BASE}:${DOCKER_IMAGE_TAG}"
            Write-Log "使用自定义镜像版本：$DOCKER_IMAGE" "OK"; break
        } else {
            Write-Host "  ⚠  格式不正确，请输入如 1.1.0 的格式，或直接回车使用默认版本" -ForegroundColor Yellow
        }
    } while ($true)

    $imgId = wsl -d $DISTRO -u root -- bash -c "docker images -q '$DOCKER_IMAGE' 2>/dev/null" 2>&1
    if ($imgId -and ($imgId -join "").Trim()) {
        Write-Log "镜像已存在，跳过拉取" "OK"
    } else {
        Write-Log "拉取镜像: $DOCKER_IMAGE"
        Write-Log "根据网络情况，此步骤可能需要较长时间..." "WARN"
        $pullOk = $false
        for ($attempt = 1; $attempt -le 3; $attempt++) {
            Write-Log "拉取尝试 $attempt / 3..."
            wsl -d $DISTRO -u root -- bash -c "docker pull '$DOCKER_IMAGE'"
            if ($LASTEXITCODE -eq 0) { $pullOk = $true; break }
            Write-Log "第 $attempt 次拉取失败，等待 30 秒后重试..." "WARN"
            Start-Sleep -Seconds 30
        }
        if (-not $pullOk) {
            Write-Log "镜像拉取失败（已重试 3 次），请确认网络正常后手动执行：" "ERROR"
            Write-Log "  wsl -d $DISTRO -u root -- docker pull $DOCKER_IMAGE" "WARN"
            exit 1
        }
        Write-Log "镜像拉取成功" "OK"
    }

    Save-Phase 5
    $phase = 5
}

# ================================================================
# 阶段 5 — 创建容器 + 部署 TFTP + 安装调试工具
# ================================================================
if ($phase -eq 5) {
    Write-Section "阶段 5/5 — 创建容器，安装 TFTP 服务和串口调试工具"

    # 创建 Windows 侧 TFTP 共享目录
    if (-not (Test-Path $WIN_MOUNT)) {
        New-Item -ItemType Directory -Path $WIN_MOUNT -Force | Out-Null
        Write-Log "已创建 TFTP 共享目录: $WIN_MOUNT" "OK"
    } else {
        Write-Log "TFTP 共享目录已存在: $WIN_MOUNT" "OK"
    }

    $running = wsl -d $DISTRO -u root -- bash -c "docker ps --filter 'name=^/${CONTAINER}$' --format '{{.Names}}' 2>/dev/null" 2>&1
    $stopped = wsl -d $DISTRO -u root -- bash -c "docker ps -a --filter 'name=^/${CONTAINER}$' --format '{{.Names}}' 2>/dev/null" 2>&1
    if (($running -join "") -match $CONTAINER) {
        Write-Log "容器 $CONTAINER 已在运行，跳过创建" "OK"
    } elseif (($stopped -join "") -match $CONTAINER) {
        Write-Log "容器 $CONTAINER 已存在但已停止，重新启动..."
        wsl -d $DISTRO -u root -- bash -c "docker start $CONTAINER" 2>&1 | Out-Null
        Write-Log "容器 $CONTAINER 已启动" "OK"
    } else {
        $volArg = "${WSL_MOUNT}:${CONT_MOUNT}"
        Write-Log "创建容器: $CONTAINER"
        Write-Log "  挂载：$WIN_MOUNT  <-->  容器内 $CONT_MOUNT（TFTP 服务目录）" "OK"
        Write-Log "  选项：--privileged（允许访问串口设备）  -p 69:69/udp（TFTP 端口）" "OK"
        wsl -d $DISTRO -u root -- bash -c "docker run -d --name $CONTAINER --privileged -p 69:69/udp -v $volArg --entrypoint sleep $DOCKER_IMAGE infinity"
        if ($LASTEXITCODE -ne 0) { Write-Log "容器创建失败" "ERROR"; exit 1 }
        Write-Log "容器 $CONTAINER 创建成功" "OK"
    }

    Write-Log "镜像 $DOCKER_IMAGE 已内置所有工具（git、curl、picocom、tftpd-hpa、net-tools、repo），跳过容器内安装" "OK"

    if (Test-Path $PHASE_FILE) { Remove-Item $PHASE_FILE -Force }
    Remove-AutoResume

    # ── USB 串口透传：容器工具安装完成后执行，容器重启前绑定 ────────
    Write-Host ""
    Write-Host "  ─── USB 串口透传配置 ───" -ForegroundColor Cyan
    $serialDev = "/dev/ttyUSB0"   # 默认提示路径，最终由实际检测结果覆盖

    if (-not (Get-Command usbipd -EA SilentlyContinue)) {
        Write-Log "usbipd 未找到，跳过串口透传（可稍后手动执行）" "WARN"
    } else {
        $usbLabels   = @('A','B','C','D','E','F','G','H','I','J')
        $bindSuccess = $false

        do {
            Write-Host ""
            Write-Log "正在列出所有已连接的 USB 设备..."
            $usbRaw   = usbipd list 2>&1
            $usbLines = @($usbRaw | Where-Object { $_ -match '^\d+-\d+' })

            $maxShow  = [Math]::Min($usbLines.Count, $usbLabels.Count)

            Write-Host ""
            Write-Host "  当前已连接的 USB 设备（含鼠标/键盘/U盘等所有设备）：" -ForegroundColor Cyan
            Write-Host "  ──────────────────────────────────────────────────────────" -ForegroundColor DarkGray
            $hasSerial = $false
            for ($i = 0; $i -lt $maxShow; $i++) {
                $lbl      = $usbLabels[$i]
                $isSerial = $usbLines[$i] -match 'CH340|CH341|CP210|FTDI|FT232|USB-SERIAL|USB Serial|CDC|UART'
                if ($isSerial) { $hasSerial = $true }
                $hint     = if ($isSerial) { "  ← 疑似开发板串口" } else { "" }
                $color    = if ($isSerial) { "Yellow" } else { "White" }
                Write-Host ("  [{0}]  {1}{2}" -f $lbl, $usbLines[$i].Trim(), $hint) -ForegroundColor $color
            }
            Write-Host "  ──────────────────────────────────────────────────────────" -ForegroundColor DarkGray
            Write-Host ""

            # 列表中无黄色标注 → 开发板串口很可能未插，提示并给出重新扫描选项
            if (-not $hasSerial) {
                Write-Host "  ⚠  列表中未发现疑似开发板串口（CH340/CP210x/FTDI 等）" -ForegroundColor Yellow
                Write-Host "     请确认：① 开发板已上电  ② USB 串口线已插入电脑" -ForegroundColor Yellow
                Write-Host ""
            }

            Write-Host "  提示：开发板串口芯片通常为 CH340/CH341/CP210x/FTDI，已用黄色标注" -ForegroundColor DarkCyan
            Write-Host "        鼠标/键盘等 HID 设备无需透传，请勿选择" -ForegroundColor DarkCyan
            Write-Host "  输入字母（如 A）选择设备  │  R 重新扫描  │  S 跳过" -ForegroundColor Yellow
            Write-Host ""

            $validSet = @('R', 'S') + @($usbLabels[0..($maxShow - 1)])
            do {
                $sel = (Read-Host "  请输入").Trim().ToUpper()
            } while ($sel -notin $validSet)

            if ($sel -eq 'S') {
                Write-Log "已跳过串口透传" "WARN"
                Write-Log "如需串口，事后手动执行：usbipd bind --busid <BUSID> && usbipd attach --wsl --busid <BUSID>" "WARN"
                break
            }

            if ($sel -eq 'R') {
                Write-Log "重新扫描 USB 设备..."
                continue
            }

            $selIdx  = [array]::IndexOf($usbLabels, $sel)
            $selLine = $usbLines[$selIdx]
            $busid   = ($selLine -split '\s+')[0].Trim()

            Write-Log "已选择设备 [$sel]：$($selLine.Trim())" "OK"
            Write-Log "正在绑定设备 $busid（--force 强制抢占）..."
            usbipd bind --busid $busid --force 2>&1 | Out-Null

            # usbipd attach --wsl 需要 WSL 实例保持运行，先唤醒
            Write-Log "确保 WSL 已启动（usbipd attach 需要 WSL 保持运行）..."
            $wslWake = wsl -d $DISTRO -u root -- bash -c "echo wsl_ready" 2>&1
            if (($wslWake -join "") -notmatch "wsl_ready") {
                Write-Log "WSL 启动失败，请手动打开一个 WSL 终端后重试" "ERROR"
                Write-Log "方法：在任意终端运行  wsl -d $DISTRO" "WARN"
                break
            }
            Write-Log "WSL 已就绪" "OK"

            Write-Log "正在透传设备 $busid 到 WSL..."
            $attachOut = usbipd attach --wsl --busid $busid 2>&1
            $attachStr = ($attachOut -join " ")

            if ($attachStr -match "error|failed|busy" -and $attachStr -notmatch "already") {
                Write-Log "首次透传失败，2 秒后重试..." "WARN"
                Start-Sleep -Seconds 2
                $attachOut = usbipd attach --wsl --busid $busid 2>&1
                $attachStr = ($attachOut -join " ")
            }

            if ($attachStr -match "error|failed") {
                Write-Log "透传失败：$attachStr" "ERROR"
                Write-Log "该设备可能被其他软件占用（串口助手/XCOM 等），请先关闭占用软件" "WARN"
                $retry = (Read-Host "  是否重新选择其他设备？[Y/N]").Trim().ToUpper()
                if ($retry -ne 'Y') { break }
                continue
            }

            # 轮询等待 WSL 识别串口节点（最多 10 秒）
            Write-Log "等待 WSL 识别串口节点（最多 10 秒）..."
            $devFound = $false
            for ($w = 1; $w -le 5; $w++) {
                Start-Sleep -Seconds 2
                $devNodes = wsl -d $DISTRO -u root -- bash -c "ls /dev/ttyUSB* /dev/ttyACM* 2>/dev/null" 2>&1
                $devStr   = ($devNodes -join " ").Trim()
                if ($devStr) {
                    $serialDev   = $devStr.Split()[0]
                    $bindSuccess = $true
                    Write-Log "串口节点已出现：$devStr" "OK"
                    $devFound = $true
                    break
                }
            }

            if (-not $devFound) {
                Write-Log "WSL 内未出现串口节点（/dev/ttyUSB* 或 /dev/ttyACM*）" "WARN"
                Write-Log "可能原因：①选择了非串口设备（鼠标/键盘/U盘等）" "WARN"
                Write-Log "          ②串口驱动未加载，可在 WSL 内运行：modprobe ch341 或 modprobe cp210x" "WARN"
                Write-Log "          ③开发板未上电或 USB 线接触不良" "WARN"
                Write-Host ""
                Write-Host "  请确认：开发板已上电，Windows 设备管理器中能看到 CH340/COM 口" -ForegroundColor Yellow
                Write-Host ""
                # 解绑刚才绑定的设备，还原现场，方便重新选择
                usbipd detach --busid $busid 2>&1 | Out-Null
                usbipd unbind --busid $busid 2>&1 | Out-Null
                $retry = (Read-Host "  是否重新选择其他 USB 设备？[Y/N]").Trim().ToUpper()
                if ($retry -ne 'Y') { break }
            }

        } while (-not $bindSuccess)
    }

    # ── 防火墙：自动放行 UDP 69（TFTP），单板才能访问 ───────────────
    $fwRule = Get-NetFirewallRule -DisplayName "TFTP-WSL2-UDP69" -EA SilentlyContinue
    if (-not $fwRule) {
        Write-Log "配置 Windows 防火墙：放行 UDP 69 入站（TFTP 服务）..."
        New-NetFirewallRule -DisplayName "TFTP-WSL2-UDP69" `
            -Direction Inbound -Protocol UDP -LocalPort 69 `
            -Action Allow -Profile Any | Out-Null
        Write-Log "防火墙规则已添加（UDP 69 入站放行）" "OK"
    } else {
        Write-Log "防火墙 UDP 69 入站规则已存在，跳过" "OK"
    }

    # ── 重启容器：以当前设备状态（含串口节点）重新启动 ──────────────
    Write-Log "重启容器以加载最新设备状态..."
    wsl -d $DISTRO -u root -- bash -c "docker restart $CONTAINER" | Out-Null
    Start-Sleep -Seconds 3
    # 容器重启后服务不会自动起，需手动启动
    Write-Log "启动容器内 TFTP 服务（tftpd-hpa）..."
    wsl -d $DISTRO -u root -- bash -c "docker exec $CONTAINER service tftpd-hpa start" | Out-Null
    Write-Log "容器已就绪，TFTP 服务已启动" "OK"

    Write-Host ""
    Write-Host "  ╔════════════════════════════════════════════════════════════╗" -ForegroundColor Green
    Write-Host "  ║                    ✓  全部安装完成！                       ║" -ForegroundColor Green
    Write-Host "  ╠════════════════════════════════════════════════════════════╣" -ForegroundColor Green
    Write-Host "  ║  安装驱动器 : ${INSTALL_DRIVE}: 盘  ($WSL_INSTALL_DIR)" -ForegroundColor White
    Write-Host "  ║  容器名称   : $CONTAINER                                        ║" -ForegroundColor White
    Write-Host "  ║  TFTP 目录  : $WIN_MOUNT（Windows）<--> 容器内 $CONT_MOUNT  ║" -ForegroundColor White
    Write-Host "  ║  TFTP 端口  : UDP 69（需手动在防火墙放行，参考文档第8节）  ║" -ForegroundColor White
    Write-Host "  ║  已安装工具 : git, curl, picocom, tftpd-hpa, repo         ║" -ForegroundColor White
    Write-Host "  ╠════════════════════════════════════════════════════════════╣" -ForegroundColor Green
    Write-Host "  ║  网络模式   : WSL2 镜像网络（与 Windows 共享同一 IP）     ║" -ForegroundColor Cyan
    Write-Host "  ╠════════════════════════════════════════════════════════════╣" -ForegroundColor Green
    Write-Host "  ║  常用命令：                                                ║" -ForegroundColor Cyan
    Write-Host "  ║  进入容器  wsl -d $DISTRO -- docker exec -it $CONTAINER bash   ║" -ForegroundColor White
    Write-Host "  ║  启动TFTP  docker exec $CONTAINER service tftpd-hpa start      ║" -ForegroundColor White
    Write-Host "  ║  串口连接  picocom -b 115200 $serialDev                   ║" -ForegroundColor White
    Write-Host "  ╠════════════════════════════════════════════════════════════╣" -ForegroundColor Green
    Write-Host "  ║  每次重新使用时：                                          ║" -ForegroundColor Cyan
    Write-Host "  ║  1. usbipd attach --wsl --busid <BUSID>  （重插USB后）    ║" -ForegroundColor White
    Write-Host "  ║  2. docker start $CONTAINER                                     ║" -ForegroundColor White
    Write-Host "  ║  3. docker exec $CONTAINER service tftpd-hpa start             ║" -ForegroundColor White
    Write-Host "  ╚════════════════════════════════════════════════════════════╝" -ForegroundColor Green
    Write-Host ""

    $enter = Read-Host "  是否立即进入开发容器内部？输入 Y 进入，N 则退出脚本 [Y/N]"
    if ($enter -match "^[Yy]$") {
        Write-Host ""
        Write-Host "  【进入容器后的退出方式】" -ForegroundColor Yellow
        Write-Host "  按 Ctrl+P 再按 Ctrl+Q  →  退出容器但容器继续在后台运行" -ForegroundColor Yellow
        Write-Host "  输入 exit 后回车       →  退出容器并停止容器运行" -ForegroundColor Yellow
        Write-Host ""
        & wsl.exe -d $DISTRO -u root -- docker exec -it $CONTAINER bash
    }
}

Write-Log "脚本执行结束"
Write-Host ""
Read-Host "  按回车键关闭此窗口"
