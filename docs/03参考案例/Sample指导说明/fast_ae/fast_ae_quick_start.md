# fast_ae 快速入门

## 1. 概述与作用
本样例介绍如何使用fast\_ae做通路快启，快速收敛曝光。

本 样例 隶属 ISP 图像调优域，定位为 Hy006_3814_0011 sensor 的 Fast AE（快速自动曝光）参数抓取与复现工具，用于在前 3 帧内收敛 AE/AWB 并打印 9 个关键参数，便于二次冷启动时直接写入稳定画面。主要解决“冷启动初期画面过亮/过暗、AE 收敛慢”的问题。

专业名词与缩写：

> - AE — Auto Exposure，自动曝光
> - Fast AE / Quick Start AE — 快速收敛 AE，前 3 帧即收敛
> - AWB — Auto White Balance，自动白平衡
> - sns_exp — sensor 曝光行数（非时间）
> - again / dgain — sensor 模拟增益 / 数字增益，最小 1024 = 1x
> - isp_dgain — ISP 数字增益，最小 256 = 1x
> - exposure — ISP 曝光量
> - lines_per500ms — 500ms 内曝光行数
> - rgain / ggain / bgain — 白平衡 R/G/B 增益



## 2. 执行准备
### 2.1 编译

进入样例目录执行 make 即可完成编译：

```shell
cd samples/mpp/fast_ae && make
```

编译成功之后，在当前目录下会生成一个`sample_fast_ae`的可执行文件，可以放社区支持的开发板上运行。



### 2.2 加载 KO 

ko加载脚本位于 `output/mpp/ko/load_ko`，有两个脚本，`load3516cv610_20s`和`load3516cv610_20s_debug`。区别为`load3516cv610_20s_debug`脚本会打开 `logmpp_show=1`（日志记录）、`proc_show=1`（proc信息打印），并将 `mem_process_isolation` 置为 0（不启用进程间mmz隔离）。

由于当前版本不支持进程间mmz隔离，因此需要在`load3516cv610_20s`脚本中将 `mem_process_isolation` 置为 0或者使用`load3516cv610_20s_debug`脚本，此处以`load3516cv610_20s_debug`脚本为例，20s内存大小为128M，默认分配为 32M os、96M mmz，加载命令为：

```
./load3516cv610_20s_debug -i
```

如果需要调整os和mmz的大小，需要参考`docs/04参考案例/调试调优/BSP/内存布局调整指南`对内存大小进行调整。

> 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，这些ko已经打包到文件系统中，烧录到单板上后位于`/ko`目录下，在系统启动后会自动加载这些ko。



### 2.3 运行时依赖
在运行样例前，需要提前准备：

- 指定运行时依赖的so库路径

  MPP样例依赖的so库位于`soc/libs/musl`下，需要将该目录下的so库拷贝到开发板上（或将这些so库所在的目录挂载到开发板上），并指定运行时依赖库的环境变量，假设这些so库位于`/mnt/libs/`，执行如下命令：

  ```shell
  export LD_LIBRARY_PATH=/mnt/libs/:$LD_LIBRARY_PATH
  ```

  > 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，这些so库已经打包到文件系统中，烧录到单板上后位于`/usr/lib`目录下，该目录是系统默认搜索目录，不需要执行`export LD_LIBRARY_PATH`命令去指定。

- 启动MPP服务

  当前MPP媒体模块处于用户态，通过一个独立进程提供相关接口的调用服务，该进程位于`samples/mpp/sdk_server`下，执行如下命令即可生成`sdk_server`可执行文件：

  ```shell
  cd samples/mpp/sdk_server && make
  ```

  在单板上执行`./sdk_server &`即可启动MPP服务。

  > 1. sdk_server同样依赖`soc/libs/musl`下的so库，因此也需要参照上述`export LD_LIBRARY_PATH`指定路径；
  > 2. 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，sdk_server进程已经打包到文件系统中，烧录到单板上后位于`/usr/bin`目录下，并在系统启动时会自动启动sdk_server。

- 样例运行时候需要的资源文件

  无。



### 2.4 运行样例

可以执行`./sample_vie -h`查看用法。

![image-20260810103756851](figures/image-20260810103756851.png)



## 3. 支持的 Case 列表

#### 调用命令

调用语法（必须恰好 9 个数值参数，否则打印 usage 并退出）：

```
./sample_fast_ae <sns_exp> <sns_again> <sns_dgain> <isp_dgain> <exposure> <line_per500ms> <r_gain> <g_gain> <b_gain>
```

| 序号 | 调用示例 | 简述 | 备注 |
|------|---------|------|------|
| 1 | `./sample_fast_ae 0 0 0 0 0 0 0 0 0` | 全 0 启动，AE 自然收敛并打印 9 参数 | 推荐首次冷启动使用 |
| 2 | `./sample_fast_ae <打印出的 9 个值>` | 用首次打印的参数复现快速收敛 | 推荐二次冷启动使用 |



#### 软件配置流程

1.  使用sample\_comm\_vi\_start\_sensor启动mipi\_rx和时钟。
2.  调用sensor接口pfn\_set\_init配置sensor初始化序列和曝光，以及ae快速收敛使能。
3.  通路初始化\(不包含sensor\)。
4.  待通路收敛后，调用hi\_mpi\_isp\_query\_exposure\_info，获取并打印收敛后曝光参数。
5.  保存码流，退出通路。

样例会启动 1 路 VI+VPSS+VENC，ISP quick-start 使用给定参数，等待用户 `sample_pause` 回车，回读收敛 AE/AWB，打印 9 个参数。两步法来自 `samples/mpp/fast_ae/readme_cn.txt`：首次让 AE 自然收敛，二次用打印值复现。



#### 快速收敛曝光说明

快速收敛曝光需区分有光敏快速收敛和无光敏快速收敛。

-   有光敏快速收敛包含曝光初始值的查询和AE快速收敛算法。
-   无光敏快速收敛只包含AE快速收敛算法。

-   **[有光敏快速收敛](#ZH-CN_TOPIC_0000002210529262)**  

-   **[无光敏快速收敛](#ZH-CN_TOPIC_0000002245369465)**  

有光敏快速收敛<a name="ZH-CN_TOPIC_0000002210529262"></a>

1.  不同照度下，执行fast\_ae获取收敛后状态，将光敏输出与fast\_ae结果绑定，绘制成曝光表。
2.  使用快启时，通过光敏值输出，查询曝光表中对应的曝光结果。
3.  将曝光结果作为初始值用于fast\_ae的输入实现快速收敛。

无光敏快速收敛<a name="ZH-CN_TOPIC_0000002245369465"></a>

在最常用的场景下，执行fast\_ae获取收敛后状态，将该结果作为fast\_ae初始值。



## 4. 执行结果验证

### 4.1 输出文件
- `stream_chn0.h265` — VENC H265 CBR 30fps 1080p 码流。
- 核心输出为控制台 9 个参数。




### 4.2 控制台日志
退出时打印：
```
sns_exp = X again = X dgain = X isp_dgain = X exposure = X lines_per500ms = X awb_rgain = X, awb_ggain = X, awb_bgain = X
```
成功时绿色 `program exit normally!`，失败时红色 `program exit abnormally!`。



### 4.3 正确性判断

1. 执行sample_fast_ae，等待画面收敛后退出sample，打印出time，again，dgain等参数
2. 重新执行sample_fast_ae，使用步骤1的参数作为sample入参，得到模拟光敏快启的效果，要求码流3帧内收敛。
3. 重新执行sample_fast_ae，使用步骤1的参数，加减500倍曝光量作为sample入参，得到模拟无光敏快启的效果，要求码流在10帧内收敛。
