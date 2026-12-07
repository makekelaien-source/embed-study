@echo off
setlocal
set "ARM_BIN=D:\embedded\arm-gnu-toolchain-15.2.rel1-mingw-w64-i686-arm-none-eabi\bin"
cd /d "%~dp0"
if not exist "build" mkdir "build"
set "CFLAGS=-mcpu=cortex-m4 -mthumb -mfloat-abi=soft -O0 -g3 -std=c11 -Wall -Wextra -Werror -ffreestanding -fno-common -ffunction-sections -fdata-sections -fno-unwind-tables -fno-asynchronous-unwind-tables"
"%ARM_BIN%\arm-none-eabi-gcc.exe" %CFLAGS% -c main.c -o build\main.o
if errorlevel 1 exit /b 1
"%ARM_BIN%\arm-none-eabi-gcc.exe" %CFLAGS% -c system_minimal.c -o build\system_minimal.o
if errorlevel 1 exit /b 1
"%ARM_BIN%\arm-none-eabi-gcc.exe" -mcpu=cortex-m4 -mthumb -g3 -c startup_stm32f401xc.s -o build\startup.o
if errorlevel 1 exit /b 1
"%ARM_BIN%\arm-none-eabi-gcc.exe" -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -nostdlib -T stm32f401cc.ld -Wl,--gc-sections,-Map=build/D28-firmware.map build/main.o build/system_minimal.o build/startup.o -o build/D28-firmware.elf
if errorlevel 1 exit /b 1
"%ARM_BIN%\arm-none-eabi-objcopy.exe" -O binary build/D28-firmware.elf build/D28-firmware.bin
if errorlevel 1 exit /b 1
"%ARM_BIN%\arm-none-eabi-size.exe" build/D28-firmware.elf
if errorlevel 1 exit /b 1
echo BUILD_OK
