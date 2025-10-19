@echo off

set TARGET=board/stm32f4discovery.cfg
set BIN_FILE=Debug/USB_device.bin
set FLASH_ADDR=0x08000000

openocd ^
  -f %TARGET% ^
  -c "program %BIN_FILE% verify reset exit %FLASH_ADDR%"
pause