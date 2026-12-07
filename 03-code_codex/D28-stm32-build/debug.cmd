@echo off
setlocal
cd /d "%~dp0"
"D:\embedded\arm-gnu-toolchain-15.2.rel1-mingw-w64-i686-arm-none-eabi\bin\arm-none-eabi-gdb.exe" --nx --nh build/D28-firmware.elf -ex "set pagination off" -ex "target remote 127.0.0.1:3333"
