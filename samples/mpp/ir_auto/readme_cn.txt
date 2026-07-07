1. 此sample需要配置管脚复用, 请参考《SYS_CONFIG 配置指南》 "5.4 IR_AUTO管脚复用" 章节。
2. 加载sys_config.ko时, 参数-ir_auto默认配置为0，如果需要使用IR_AUTO，需要配置ir_auto为1，例如：
./load3516cv610_20s -i -ir_auto 1
3. 本sample会启动ISP，VPSS等业务，无需额外启动，只需要按照sample提示说明使用即可。
4. 本sample默认支持QFN单板，如需支持BGA板，需要修改sample目录下Makefile.param的BOARD_TYPE。
5. 使用方法请参考《Sample指导说明》 "ir_auto" 章节:
    1) 运行 sample_ir_auto 0（需在红外滤光片开启且红外灯亮起的场景下）。程序将输出 WB 的 Rgain 和 Bgain 范围，作为后续切换的判定阈值。
    2) 运行 sample_ir_auto 1 <normal2_ir_exp_thr> <ir2_normal_exp_thr> <rg_max> <rg_min> <bg_max> <bg_min> <ir_status>。
    注意：请将步骤 1 中获取的 Rgain/Bgain 范围值填入对应的 <rg_max>, <rg_min>, <bg_max>, <bg_min> 参数位置。
    功能：系统依据上述参数自动判断并切换至IR模式或普通模式。

详情可以通过以下命令查看：
linux:./sample_ir_auto -h
