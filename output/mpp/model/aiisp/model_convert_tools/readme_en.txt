1. Run the script like: python model_convert.py -s 1920x1080. (1920x1080 indicates the output image resolution of the model).
2. The system traverses the bin model and cfg configuration file in each directory.
3. The ATC tool is required. For details about how to install the ATC tool, see chapter 2 "Getting Started" in the ATC Tool User Guide.
4. The xxxx.bin file is the input model file, the xxxx.cfg file is the model configuration file, the xxx.txt file is the model timestamp file, and the xxx_model_widthxheight[_model suffix].bin file is the generated executable model on the board.
5. File tree as
.
├── aibnr
│   ├── aibnr.bin
│   ├── aibnr.cfg
│   └── aibnr.txt
├── aibnr_2688_to_3840 //  low ISO model when width is between 2688 and 3840
│   ├── aibnr_2688_to_3840.bin
│   ├── aibnr_2688_to_3840.cfg
│   └── aibnr_2688_to_3840.txt
├── aibnr_high_iso
│   ├── aibnr_high_iso.bin
│   ├── aibnr_high_iso.cfg
│   └── aibnr_high_iso.txt
├── aibnr_high_iso_2688_to_3840 // high ISO model when width is between 2688 and 3840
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
