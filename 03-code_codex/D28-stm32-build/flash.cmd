@echo off
setlocal
cd /d "%~dp0"
set "OCD_PY=C:\Users\Admin\.local\share\embedded-tools\pyocd\Scripts\python.exe"
"%OCD_PY%" -X utf8 D28-flash-check.py check
if errorlevel 1 exit /b 1
"%OCD_PY%" -X utf8 -m pyocd load --no-config --pack D:\embedded\packs\Keil.STM32F4xx_DFP.3.1.1.pack -u 07000001004200164300000d56314e36a5a5a5a597969908 -t stm32f401ccux -f 100000 -M halt -O auto_unlock=false -O dap_protocol=swd -e sector --format bin -a 0x08000000 build/D28-firmware.bin
if errorlevel 1 exit /b 1
"%OCD_PY%" -X utf8 D28-flash-check.py verify
if errorlevel 1 exit /b 1
echo FLASH_OK
