1. 执行命令：python model_convert.py  -s 1920x1080 , 其中1920x1080 为模型输出图像分辨率。
2. 输入会遍历每个目录下的bin模型和cfg配置文件
3. 需要依赖ATC工具，建议使用SDK包对应的CANN包来安装ATC工具。
    3.1 通过CANN包安装ATC简易步骤如下：
         3.1.1：获取软件包
                   包名Ascend-cann-toolkit_<version>_linux.x86_64.run（其中<version>表示软件版本号）
         3.1.2：上传软件包
                   使用CANN软件包的安装用户将获取的软件包上传到开发环境任意路径下。
         3.1.3：软件包安装
                   步骤1 已CANN包软件包的安装用户登录开发环境，切换到软件包所在路径。
                   步骤2 增加安装用户对软件包的可执行权限。
                            chmod +x *.run
                   步骤3 校验软件包。执行如下命令，校验软件包安装文件的一致性和完整性。
                            ./*.run --check
                   步骤4 执行如下命令进行安装。
                            ./*.run --install
                            若出现如下关键信息，则说明安装成功：
                            [INFO] xxx install success
                   步骤5 配置环境变量。
                            执行如下命令配置环境变量。
                            source ${INSTALL_DIR}/script/setenv.sh
                            ${INSTALL_DIR}默认为$HOME/Ascend/ascend-toolkit/<version>/x86_64-linux
           安装好CANN包后，即可使用atc工具。
       详细安装过程及约束可参考《驱动和开发环境安装指南》2.3.4
                      
4. xxxx.bin文件为输入模型文件，xxxx.cfg文件为模型配置文件， xxx.txt为模型时间戳文件，xxx_model_widthxheight[_模型后缀].bin为生成的板端可执行模型。
5. 文件目录
.
├── aibnr
│   ├── aibnr.bin
│   ├── aibnr.cfg
│   └── aibnr.txt
├── aibnr_2688_to_3840  // 宽度大于2688小于3840的低ISO模型目录
│   ├── aibnr_2688_to_3840.bin
│   ├── aibnr_2688_to_3840.cfg
│   └── aibnr_2688_to_3840.txt
├── aibnr_high_iso
│   ├── aibnr_high_iso.bin
│   ├── aibnr_high_iso.cfg
│   └── aibnr_high_iso.txt
├── aibnr_high_iso_2688_to_3840 // 宽度大于2688小于3840的高ISO模型目录
│   ├── aibnr_high_iso_2688_to_3840.bin
│   ├── aibnr_high_iso_2688_to_3840.cfg
│   └── aibnr_high_iso_2688_to_3840.txt
├── aibnr_pro
│   ├── aibnr_pro.bin
│   ├── aibnr_pro.cfg
│   └── aibnr_pro.txt
├── aibnr_high_iso_low_buf
│   ├── aibnr_high_iso_low_buf.bin
│   ├── aibnr_high_iso_low_buf.cfg
│   └── aibnr_high_iso_low_buf.txt
├── aibnr_low_buf
│   ├── aibnr_low_buf.bin
│   ├── aibnr_low_buf.cfg
│   └── aibnr_low_buf.txt
├── model_convert.py
├── readme_cn.txt
└── readme_en.txt

