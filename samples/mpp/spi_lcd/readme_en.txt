1. Compile the SPI video output sample
  Download the FFmpeg official software ffmpeg-7.1.tar.gz and save it to open_source/ffmpeg/ffmpeg-7.1.tar.gz.
  cd smp/a7_linux/source/mpp/sample/spi_lcd Generating sample_spi_lcd
  make clean;make
 The sample generated after compilation is stored in smp/a7_linux/source/mpp/sample/spi_lcd/sample_spi_lcd.

2. Run the SPI video output sample
2.1. Pin multiplexing
  SPI pin multiplexing involves SPI_SCL, SPI_MISO, and SPI_CSN. GPIO pin multiplexing involves DC (data/cmd) and TE (Tear Effect).
  Pin reuse needs to be configured in sysconfig.
    bspmm 0x11130034 0x1233
    bspmm 0x11130030 0x1233
2.2. The GPIO and SPI clocks are enabled by default in Linux. To compile the Linux kernel with small configurations such as fast start, confirm the following:
  2.2.1. First, load the system's basic dependencies, such as ot_osal.ko and ot_mmz.ko.
         Compile the driver of the screen peripheral:spi_xxx.ko. Load spi_xxx.ko in sequence first, and then load ot_spi_dma_transfer.ko.
  2.2.2. Run the sample
  ./sample_spi_lcd 0 capture video data from camera  to the lcd.
  ./sample_spi_lcd 1 Decode the data from file to the lcd. The decoding depends on the H.265 file: input.h265.
