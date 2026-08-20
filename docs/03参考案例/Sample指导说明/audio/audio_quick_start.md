# Audio 快速入门

## 1. 概述与作用

本样例演示 Hi3516CV610 上音频子系统（AI/AO/AENC/ADEC/ACODEC/VQE）的端到端调用流程，隶属于音频媒体域，解决 IPC 摄像机双向对讲、录音保存、文件播放与语音质量增强等场景的接入需求。

专业名词与缩写：

> - AI — Audio Input，音频输入/麦克风采集
> - AO — Audio Output，音频输出/扬声器
> - AENC/ADEC — Audio Encode/Decode，音频编解码
> - VQE — Voice Quality Enhancement，语音质量增强，含RecordVQE/TalkVQE/TalkVQEV2这3类VQE算法
> - HPF — High-Pass Filter，高通滤波，去除低频直流偏置
> - ANR — Audio Noise Reduction，音频降噪
> - AGC — Auto Gain Control，自动增益控制
> - AEC — Acoustic Echo Cancellation，回声消除
> - EQ — Equalizer，频段均衡器
> - AAC/MP3/OPUS/G711A/G711U/G726/ADPCM/LPCM — 常见音频编解码格式
> - ACODEC — Audio Codec，板载音频编解码芯片
> - AMP — 功放，由 GPIO1_4 控制，SGM8903 unmute



## 2. 执行准备

### 2.1 编译

进入样例目录执行 make 即可完成编译：

```shell
cd samples/mpp/audio && make
```

编译成功之后，在当前目录下会生成一个`sample_audio`的可执行文件，可以放社区支持的开发板上运行。

### 2.2 加载 KO 

ko加载脚本位于 `output/mpp/ko/load_ko`，有两个脚本，`load3516cv610_20s`和`load3516cv610_20s_debug`。区别为`load3516cv610_20s_debug`脚本会打开 `logmpp_show=1`（日志记录）、`proc_show=1`（proc信息打印），并将 `mem_process_isolation` 置为 0（不启用进程间mmz隔离）。

由于当前版本不支持进程间mmz隔离，因此需要在`load3516cv610_20s`脚本中将 `mem_process_isolation` 置为 0或者使用`load3516cv610_20s_debug`脚本，此处以`load3516cv610_20s_debug`脚本为例，20s内存大小为128M，默认分配为 32M os、96M mmz，加载命令为：

```
./load3516cv610_20s_debug -i
```

如果需要调整os和mmz的大小，需要参考`docs/04参考案例/调试调优/BSP/内存布局调整指南`对内存大小进行调整。

> 如果是使用社区默认提供的[镜像](https://gitcode.com/HiSpark/Hi3516CV610/releases/tag_V1.0.1)，这些ko已经打包到文件系统中，烧录到单板上后位于`/ko`目录下，在系统启动后会自动加载这些ko。

加载脚本会调用 `insert_audio` 自动加载 `ot_aio.ko`、`ot_ai.ko`、`ot_ao.ko`、`ot_aenc.ko`、`ot_adec.ko`、`ot_acodec.ko`。

> 备注：
>
> 1. AMP 由 `sys_config.ko` 配置 `amp_unmute_pin_mux`（GPIO1_4 控制 SGM8903）；
> 2. 板级需 mic 与 speaker 硬件就绪。

### 2.3 运行时依赖

在运行样例前，需要提前准备：

- 硬件：mic/speaker 已连接并已 unmute

- 指定运行时依赖的so库路径

  运行依赖动态库libmp3_enc.so、libmp3_lame.so、libmp3_dec.so等so库位于`soc/libs/musl`下，需要将该目录下的so库拷贝到开发板上（或将这些so库所在的目录挂载到开发板上），并指定运行时依赖库的环境变量，假设这些so库位于`/mnt/libs/`，执行如下命令：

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

  case 2 需用户提供解码输入文件（如 `./audio_chn0.aac`），格式须匹配 decoder 类型；缺失时 ADEC 报 `0x...` 错误并退出。



### 2.4 运行样例

调用语法：`./sample_audio <index> [encoder_type|decoder_type|vqe_type] [decode_file_path]`，无交互菜单；运行中按 Ctrl+C 退出。可以执行`./sample_audio -h`查看用法。

![image-20260810093505457](figures/image-20260810093505457.png)



## 3. 支持的 Case 列表

### 3.1 case 1：sample\_audio\_ai\_ao

主要演示AI录音，AO播放相关接口调用流程。一般没有AI录音送AO播放的实际应用场景。

#### 调用命令

```shell
./sample_audio 0
```



#### 软件配置流程

1. 音频模块初始化，参考ss_mpi_audio_init接口。
2. 设置AI设备属性，使能AI设备和通道，参考ss_mpi_ai_set_pub_attr、ss_mpi_ai_enable、ss_mpi_ai_enable_chn等接口。
3. 设置AO设备属性，使能AO设备和通道，参考ss_mpi_ao_set_pub_attr、ss_mpi_ao_enable、ss_mpi_ao_enable_chn等接口。
4. 配置内置ACODEC的采样率、输入方式、输入和输出音，参考OT_ACODEC_SET_I2S1_FS、OT_ACODEC_SET_MIXER_MIC、OT_ACODEC_SET_INPUT_VOLUME、OT_ACODEC_SET_OUTPUT_VOLUME等ioctl接口。
5. 绑定AO通道到AI通道，或者创建线程从AI获取音频帧送往AO进行播放，参考ss_mpi_sys_bind、ss_mpi_ai_get_frame、ss_mpi_ao_send_frame等接口



#### 数据流

![Figure Name:unnaming.png CAD Name:zh-cn_image_0000002250477057.png](figures/1_zh-cn_image_0000002250477057.png)



### 3.2 case 2：sample_audio_ai_aenc

主要演示AI录音，AENC编码相关接口调用流程。

#### 调用命令

```shell
./sample_audio 1
```



#### 软件配置流程

1. 音频模块初始化，参考ss_mpi_audio_init接口。
2. 设置AI设备属性，使能AI设备和通道，参考ss_mpi_ai_set_pub_attr、ss_mpi_ai_enable、ss_mpi_ai_enable_chn等接口。
3. 配置内置ACODEC的采样率、输入方式、输入和输出音，参考OT_ACODEC_SET_I2S1_FS、OT_ACODEC_SET_MIXER_MIC、OT_ACODEC_SET_INPUT_VOLUME、OT_ACODEC_SET_OUTPUT_VOLUME等ioctl接口。
4. 创建编码通道，参考ss_mpi_aenc_create_chn接口。
5. 绑定AI通道到AENC通道，或者创建线程从AI获取音频帧送往AENC进行编码，参考ss_mpi_sys_bind、ss_mpi_ai_get_frame、ss_mpi_aenc_send_frame等接口。



#### 数据流

![Figure Name:unnaming.png CAD Name:zh-cn_image_0000002215477370.png](figures/1_zh-cn_image_0000002215477370.png)



### 3.3 case 3：sample_audio_adec_ao

主要演示ADEC解码，AO播放相关接口调用流程。

#### 调用命令

```shell
./sample_audio 2
```



#### 软件配置流程

1. 音频模块初始化，参考ss_mpi_audio_init接口。
2. 创建解码通道，参考ss_mpi_adec_create_chn接口。
3. 设置AO设备属性，使能AO设备和通道，参考ss_mpi_ao_set_pub_attr、ss_mpi_ao_enable、ss_mpi_ao_enable_chn等接口。
4. 配置内置ACODEC的采样率、输入方式、输入和输出音，参考OT_ACODEC_SET_I2S1_FS、OT_ACODEC_SET_MIXER_MIC、OT_ACODEC_SET_INPUT_VOLUME、OT_ACODEC_SET_OUTPUT_VOLUME等ioctl接口。
5. 绑定ADEC通道到AO通道，参考ss_mpi_sys_bind接口。
6. 创建线程从码流文件中读取数据送往解码通道进行解码，参考ss_mpi_adec_send_end_of_stream接口。



#### 数据流

![Figure Name:unnaming.png CAD Name:zh-cn_image_0000002215637178.png](figures/1_zh-cn_image_0000002215637178.png)



### 3.4 case 4：sample_audio_ai_vqe_process_ao

主要演示AI录音并开启声音质量增强（VQE）功能，AO播放相关接口调用流程。

#### 调用命令

```shell
./sample_audio 3
```



#### 软件配置流程

1. 音频模块初始化，参考ss_mpi_audio_init接口。
2. 设置AI设备属性，使能AI设备和通道，参考ss_mpi_ai_set_pub_attr、ss_mpi_ai_enable、ss_mpi_ai_enable_chn等接口。
3. 设置AI通道VQE属性，使能通道VQE，参考ss_mpi_ai_set_record_vqe_attr、ss_mpi_ai_set_talk_vqe_attr、ss_mpi_ai_set_talk_vqe_v2_attr、ss_mpi_ai_enable_vqe等接口。
4. 设置AO设备属性，使能AO设备和通道，参考ss_mpi_ao_set_pub_attr、ss_mpi_ao_enable、ss_mpi_ao_enable_chn等接口。
5. 配置内置ACODEC的采样率、输入方式、输入和输出音，参考OT_ACODEC_SET_I2S1_FS、OT_ACODEC_SET_MIXER_MIC、OT_ACODEC_SET_INPUT_VOLUME、OT_ACODEC_SET_OUTPUT_VOLUME等ioctl接口。
6. 绑定AO通道到AI通道，或者创建线程从AI获取音频帧送往AO进行播放，参考ss_mpi_sys_bind、ss_mpi_ai_get_frame、ss_mpi_ao_send_frame等接口。



#### 数据流

![Figure Name:unnaming.png CAD Name:zh-cn_image_0000002250557181.png](figures/1_zh-cn_image_0000002250557181.png)



### 3.5 case 5：sample_audio_ai_to_ao_sys_chn

主要演示AI录音，AO系统音通道播放相关接口调用流程。

#### 调用命令

```shell
./sample_audio 4
```



#### 软件配置流程

代码流程：

1. 音频模块初始化，参考ss_mpi_audio_init接口。
2. 设置AI设备属性，使能AI设备和通道，参考ss_mpi_ai_set_pub_attr、ss_mpi_ai_enable、ss_mpi_ai_enable_chn等接口。
3. 设置AO设备属性，使能AO设备和通道，参考ss_mpi_ao_set_pub_attr、ss_mpi_ao_enable、ss_mpi_ao_enable_chn等接口。
4. 使能AO系统音通道，系统音通道号为OT_AO_SYS_CHN_ID，参考ss_mpi_ao_enable_chn接口。
5. 配置内置ACODEC的采样率、输入方式、输入和输出音，参考OT_ACODEC_SET_I2S1_FS、OT_ACODEC_SET_MIXER_MIC、OT_ACODEC_SET_INPUT_VOLUME、OT_ACODEC_SET_OUTPUT_VOLUME等ioctl接口。
6. 绑定AO通道到AI通道，或者创建线程从AI获取音频帧送往AO进行播放，参考ss_mpi_sys_bind、ss_mpi_ai_get_frame、ss_mpi_ao_send_frame等接口。



#### 数据流

![Figure Name:unnaming.png CAD Name:zh-cn_image_0000002250477061.png](figures/1_zh-cn_image_0000002250477061.png)



### 3.6 case 6：sample_audio_ai_to_ext_resample

主要演示AI录音，使用vqe_res重采样功能库进行重采样相关接口调用流程。

#### 调用命令

```shell
./sample_audio 5
```



#### 软件配置流程

1. 音频模块初始化，参考ss_mpi_audio_init接口。
2. 设置AI设备属性，使能AI设备和通道，参考ss_mpi_ai_set_pub_attr、ss_mpi_ai_enable、ss_mpi_ai_enable_chn等接口。
3. 配置内置ACODEC的采样率、输入方式、输入和输出音，参考OT_ACODEC_SET_I2S1_FS、OT_ACODEC_SET_MIXER_MIC、OT_ACODEC_SET_INPUT_VOLUME、OT_ACODEC_SET_OUTPUT_VOLUME等ioctl接口。
4. 获取vqe_res库对外接口符号，可以使用静态注册方式，也可以使用动态加载的方式，参考OT_VQE_USE_STATIC_MODULE_REGISTER功能宏的使用。
5. 创建线程从AI获取帧，送vqe_res库处理接口进行重采样，将重采样后的数据存为文件，参考ss_mpi_ai_get_frame、ss_resample_process接口。



#### 数据流

![Figure Name:unnaming.png CAD Name:zh-cn_image_0000002215477374.png](figures/1_zh-cn_image_0000002215477374.png)



## 4. 执行结果验证

### 4.1 输出文件

- case 1：`audio_chn<ae_chn>.<ext>`，如 `audio_chn0.aac`。
- case 5：`res_chn<ai_chn>.pcm`，如 `res_chn0.pcm`。
- 其余 case 无文件存盘。

### 4.2 控制台日志

正常日志：
```
bind ai(...) to ao(...) ok
open stream file:"audio_chn0.aac" for aenc ok
```
错误码以 `0x...` 形式输出（如 `0xA00B800X`）。

### 4.3 正确性判断

1. case 0/1/2/3/4：speaker 应听到 mic 回放；case 2：speaker 应听到解码文件的回放；
2. case 1 G711：文件大小约等于 `sample_rate * 0.5 字节/样本 * duration`；AAC/MP3 大小符合对应码率。
3. case 5：PCM 文件大小 = `out_sample_rate * 2 字节 * duration`。
4. 控制台无 `0x...` 错误码，退出时打印正常结束日志。
