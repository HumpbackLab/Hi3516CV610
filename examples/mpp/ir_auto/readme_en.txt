linux:
1. Pin_mux needs to be configured for ir_auto. For details, see section "IR_AUTO Pin Multiplexing" in SYS_CONFIG Guide.
2. When insmod sys_config.ko, the default value of -ir_auto is 0. To use IR_AUTO, need to enable it, eg:
./load3516cv610_20s -i -ir_auto 1
3. This sample will open devices like ISP, VPSS and so on first, then run the IR_CUT switch thread. It will run right when the settings are correct.
4. This sample supports the QFN board by default. To supports the BGA board, modify the BOARD_TYPE parameter in Makefile.param in the sample directory.
5. For details about how to use the sample, see the "ir_auto" section in Sample Instructions:
    1) Run sample_ir_auto 0 in a scene where the infrared filter is engaged and the IR illuminator is active. The system will output the White Balance (WB) Rgain and Bgain ranges, which will serve as the baseline thresholds for subsequent switching operations.
    2) Run sample_ir_auto 1 <normal2_ir_exp_thr> <ir2_normal_exp_thr> <rg_max> <rg_min> <bg_max> <bg_min> <ir_status>.
    Input Requirement: Insert the Rgain and Bgain values obtained in Step 1 into the corresponding parameters (<rg_max>, <rg_min>, <bg_max>, <bg_min>).
    Function: The system will automatically determine and switch between IR Mode and Normal Mode based on the provided parameters.

Using the below commands for more information:
linux:./sample_ir_auto -h
