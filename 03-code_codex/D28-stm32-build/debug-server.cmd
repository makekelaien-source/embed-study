@echo off
setlocal
cd /d "%~dp0"
"C:\Users\Admin\.local\share\embedded-tools\pyocd\Scripts\python.exe" -X utf8 -m pyocd gdbserver --no-config --pack D:\embedded\packs\Keil.STM32F4xx_DFP.3.1.1.pack -u 07000001004200164300000d56314e36a5a5a5a597969908 -t stm32f401ccux -f 100000 -M halt -O auto_unlock=false -O dap_protocol=swd -O serve_local_only=true --port 3333 --soft-bkpt-as-hard --elf build/D28-firmware.elf
