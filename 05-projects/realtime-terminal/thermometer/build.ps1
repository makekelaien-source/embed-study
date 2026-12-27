$ErrorActionPreference="Stop"
Set-Location $PSScriptRoot
$base="../../../03-code_codex/D29-volatile-board/support"
$ld=(Get-Content "$base/stm32f401cc.ld" -Raw).Replace("0x08000000, LENGTH = 256K","0x08004000, LENGTH = 16K").Replace("    /DISCARD/", "    .sample (NOLOAD) : { KEEP(*(.sample)) } > RAM`n    /DISCARD/")
Set-Content build/app.ld $ld -Encoding ascii
$t="build/tinyusb/src"
$sources=@("main.c","$base/startup_stm32f401xc.s","$t/tusb.c","$t/common/tusb_fifo.c","$t/device/usbd.c","$t/device/usbd_control.c","$t/class/cdc/cdc_device.c","$t/portable/synopsys/dwc2/dcd_dwc2.c","$t/portable/synopsys/dwc2/dwc2_common.c")
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -Os -g -flto -Wall -Wextra -Werror -ffunction-sections -fdata-sections -DSTM32F401xC -I. "-I$t" -Ibuild/CMSIS_5/CMSIS/Core/Include -Ibuild/cmsis-device-f4/Include @sources -nostartfiles --specs=nano.specs --specs=nosys.specs "-Tbuild/app.ld" "-Wl,--gc-sections,-Map=build/app.map" -o build/app.elf
if ($LASTEXITCODE) {throw "build"}
arm-none-eabi-objcopy -O binary build/app.elf build/app.bin
if ($LASTEXITCODE) {throw "objcopy"}
arm-none-eabi-size build/app.elf
arm-none-eabi-nm -n build/app.elf | Select-String 'latest|Reset_Handler|_ebss|_estack|OTG_FS_IRQHandler|SysTick_Handler'

