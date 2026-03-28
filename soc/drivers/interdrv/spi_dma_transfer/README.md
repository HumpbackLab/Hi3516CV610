# spi_dma_transfer
1. Go to the smp/a7_linux/source/interdrv/spi_dma_transfer directory and run the make command.
2. The generated spi_dma_transfer.ko file is stored in the smp/a7_linux/source/out/ko directory of the 
   Hi3516C V610 release package.
3. If the driver carries parameter test_show=1, a red image is sent for verification.
4. Used for the TE function input GPIO. The GPIO pin is multiplexed outside the driver.