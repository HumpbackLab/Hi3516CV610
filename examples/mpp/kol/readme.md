# Notice
1. Change Makefile `AIDETECT_ENABLE ?= n` to `AIDETECT_ENABLE ?= y` to use AIDETECT, depends on AiComponent package
2. Change Makefile `IR_CUT_ENABLE ?= n` to `IR_CUT_ENABLE ?= y` to use ir cut control, depends on gpio driver is open and change the pin mux
Use `-ir_auto 1` when load35xxx to use default ir cut and change Makefile.param `BOARD_TYPE` to change board, or change state_machine_action.c `g_ir_cut_gpio` array to use other gpio
3. Only support one route for now
