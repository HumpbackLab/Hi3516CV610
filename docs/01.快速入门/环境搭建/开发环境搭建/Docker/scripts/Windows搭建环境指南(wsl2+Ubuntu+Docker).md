## Windows: WSL2+Ubuntu+Docker Cli环境安装指南

### 一、说明

1、开发环境主要以WSL2+Ubuntu+Docker Cli构成，最后的开发及编译使用的是Docker容器操作，本方案为纯命令行操作方案

WSL2+Ubuntu+Docker Cli方案，其烧录方式是：

使用tftp下载docker容器内编译好的产物

实现原理如下：

![img](../../images/E178DDE3-A26F-48E7-ACB0-B1152439FB20.png)

注意事项：
 1、windows防火墙最好全部关闭

2、电脑中最好不要有Docker Desktop软件，避免wsl启动时Desktop软件自行在后台启动

3、初次安装环境，执行脚本过程中会有1~2次自动重启，请保存好自己的文件

4、【建议】执行脚本前，提前将 USB 串口线连接开发板；若未连接也无妨，脚本会在串口绑定环节提示重新插拔并重新扫描

**【强烈建议】执行脚本前，提前下载 Ubuntu 系统文件**

脚本会自动尝试从阿里云等镜像下载 Ubuntu，但国内网络有时下载失败。建议提前手动下载，放在 D 盘根目录，脚本检测到后会直接使用，跳过下载步骤：

- 浏览器打开：`https://mirrors.aliyun.com/ubuntu-releases/22.04/`
- 下载文件：`ubuntu-22.04.5-wsl-amd64.wsl`
- 保存到：`D:\ubuntu-22.04.5-wsl-amd64.wsl`

### 二、环境安装

由于自行操作的步骤过多，因此这里推荐使用脚本安装环境，注意事项：

1、开发者本地即使有wsl、ubuntu也无需担心，脚本会判断本地环境，有则跳过

2、windows下搜索powershell，使用管理员身份运行windows powershell打开终端窗口
3、我们的脚本名为：”Install-Windows-WSL2-Ubuntu2204-Docker.ps1”

可自由选择一个路径存放脚本文件，复制文件所在路径替换如下命令里的路径，管理员运行PowerShell执行如下脚本命令：

```Plain
powershell -ExecutionPolicy Bypass -File "文件路径\Install-Windows-WSL2-Ubuntu2204-Docker.ps1"
```

例如：powershell -ExecutionPolicy Bypass -File "D:\temp\Install-Windows-WSL2-Ubuntu2204-Docker.ps1"



## 根据脚本提示进行操作：

### 1、安装wsl

若没有安装wsl，第一次安装完wsl后会重启，然后继续执行脚本，就会进入如下阶段，选择安装在哪个磁盘

![image-20260521162037663](../../images/image-20260521162037663.png)

1.1 下载安装ubuntu22.04，时间大约6~7分钟，可选择提前下载好放入D 盘根目录
![image-20260521162218557](../../images/image-20260521162218557.png)


其中有设定Ubuntu终端用户密码的操作，自行设置即可
ubuntu终端设置用户密码：

![image-20260521162458968](../../images/image-20260521162458968.png)

### 2、拉取docker镜像启动容器

拉取镜像时，需要手动输入镜像的版本号，不输入默认为wukun:1.1.0版本，按回车键执行拉取

![image-20260521193226225](../../images/image-20260521193226225.png)

启动容器命令 把 Windows D 盘的 tftp 文件夹挂载进了容器，容器里的 /srv/tftp 就是 Windows 的 D:\tftp，同时它也是 TFTP 服务的下载目录。

双向完全同步

```PowerShell
docker run -d --name wukun1 --privileged \
    -p 69:69/udp \
    -v /mnt/d/tftp:/srv/tftp \
    --entrypoint sleep \
    swr.cn-north-4.myhuaweicloud.com/hi_spark/wukun:1.1.0 infinity
```

> 容器以 `sleep infinity` 保持运行，使用 `docker exec -it wukun1 bash` 进入。

### 3、选择要绑定的USB串口

（1）如下图，这里是选择我们要绑定的USB口，脚本会自行判断主机的USB口，如有开发板串口会有提示，例如：原本我们应选择1-5(输入A/a)，但这里我故意输入b（选择1-8的usb口），结果强行占用了键盘！ 导致键盘无法再输入，所以这里一定要选择有黄色标记（脚本推荐）的usb口
         若选对了也依旧透传失败，可能是端口被占用，请关闭所有串口软件（如Mobaxterm、XCOM、SSCOM、Arduino IDE），然后重新插拔usb再按Y确认

![image-20260515094736040](../../images/image-20260515094736040.png)

（2）如下图，若忘记使用usb线连接主机与开发板，会提示没有发现开发板串口，提示连接开发板
![image-20260515100903645](../../images/image-20260515100903645.png)

（3）如下图，重新连接开发板后，输入R再次扫描usb口，而后选择开发板串口连接

![image-20260515101216231](../../images/image-20260515101216231.png)

（4）若输入usb设备ID之后wsl透传迟迟无法出现如下图描述之状况，可能是wsl未启动，在windows下搜索wsl点击开启，再回到此窗口回车重试

![image-20260515101502132](../../images/image-20260515101502132.png)



### 4、进入容器

进入容器后直接测试：
执行命令： sudo picocom -b 115200 /dev/ttyUSB0
连接串口（标准方式）进入开发板

![image-20260515094813240](../../images/image-20260515094813240.png)

如下图，已进入开发板linux命令行，若要退出：先按ctarl + a，再按ctrl + x

![image-20260521163717816](../../images/image-20260521163717816.png)

从docker容器进入开发板linux命令行，可再开发板命令行使用tftp测试能否下载docker容器里的文件（烧录编译产物可用），如下图：

1、修改开发板ip（与主机同一网段即可）

2、使用tftp工具即可下载容器内的文件到开发板

提醒：tftp的下载目录为容器内/srv/tftp

```Plain
#示例：文件名为abc
tftp -g -r abc 192.168.81.25
```

![image-20260515095125911](../../images/image-20260515095125911.png)

3、如果linux开发板下没有tftp功能，则进入u-boot命令行测试，如下图：修改mac、宿主机ip、开发板ip，测试

![image-20260521171614021](../../images/image-20260521171614021.png)

4、从开发板退回docker容器中，需按ctrl+a，再按ctrl+x

5、环境安装及测试已完毕，可在docker容器环境拉取代码做开发任务了，例如以下命令就可拉取hi_aiot_solution仓库的代码

```PowerShell
repo init -u https://gitcode.com/HiSpark/hi_aiot_solution_manifest.git -b main
repo sync
repo start master --all
```

### 

## 可能遇到的问题：

### 1、这个方案能实现的**前提**是wsl的ip与主机ip相同

脚本执行后会帮忙自动配置

![image-20260515095159899](../../images/image-20260515095159899.png)

### 2、串口节点绑定成功但在wsl中看不到节点

如下图，USB-SERIAL CH340为插入到主机上的开发板usb口，shared是未绑定状态

![image-20260515095237203](../../images/image-20260515095237203.png)

在wsl上是看不到串口节点的，如下图

![image-20260515095312675](../../images/image-20260515095312675.png)

解决方式：
关闭所有占用串口的软件（如Mobaxterm、XCOM、SSCOM、Arduino IDE），在设备管理器中卸载该设备的 COM 驱动，拔插 USB 后重试。

powershell下执行命令：

```Plain
#查找 USB 设备 BUSID
usbipd list

#设备绑定，<BUSID>为usb口的ID号
usbipd bind --busid <BUSID>

#附加设备到 WSL2
usbipd attach --wsl --busid <BUSID>
```

当STATE状态变为attach表明设备绑定成功

验证方式为wsl下输入命令：

```Plain
# 检查串口设备文件，成功可以看到节点输出
ls -la /dev/ttyUSB* /dev/ttyACM*
```

然后在docker容器中连接开发板串口，执行命令：sudo picocom -b 115200 /dev/ttyUSB0
能进入开发板命令行则成功

如果还未解决：
退出并停止正在运行的docker容器，然后重复一遍上述操作



### 关于docker的常用命令

例如

![image-20260515101712724](../../images/image-20260515101712724.png)

下面是一些关于docker的常用命令，在ubuntu终端使用

```Plain
#查看正在运行的容器
docker ps

#查看本机所有容器
docker ps -a

# 进入正在运行的容器
docker exec -it <容器名> /bin/bash

#退出容器
exit

#停止容器
docker stop <你的容器名/容器ID>

# 若不在图形界面启动，纯命令行操作则需输入两条命令：
# 启动容器
docker start <你的容器名/容器ID>
# 进入正在运行的容器
docker exec -it <容器名> bash

# 拉取docker镜像命令
docker pull <镜像名>:<标签>
#示例（此为脚本拉取的镜像命令）：
docker pull swr.cn-north-4.myhuaweicloud.com/hi_spark/wukun:1.1.0

# 查看容器日志
docker logs <容器名>

# 停止并删除容器
docker stop <容器名> && docker rm <容器名>

# 查看镜像列表
docker images
```

