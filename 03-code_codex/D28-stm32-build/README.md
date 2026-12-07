# D28 STM32F401CC build exercise

教师提供的独立构建/调试观察工程，不要求学生重写已讲代码。目标配置F401CC：Flash256KB、SRAM64KB。现有SWD读设备ID仅确认F401xB/C族；具体容量板测待做，当前只构建，不烧录。

在PowerShell执行：`cd D:\Apostgraduate\opencode\embed-study\03-code_codex\D28-stm32-build`，然后`./build.cmd`。

验收：退出0并出现BUILD_OK；学生指出build/D28-firmware.elf、build/D28-firmware.map用途；尚不代表下载或板上运行。

main.c复用本课观察示例。启动模板来自ST官方cmsis-device-f4的Source/Templates/gcc/startup_stm32f401xc.s，原许可说明保留。system_minimal.c与ld/build是教师支架，使用复位默认时钟、无HAL/标准库/中断使能/构造函数；不是一般Cube工程模板。链接时预留最少4KB栈，无堆支持。芯片专用烧录支持、旧固件恢复与启动模式需在上板步骤落实。

教师预检在临时副本执行，工作区build未生成时由学生首次执行；不把教师预检记为学生独立构建。

## 下载（需学生明确进入本步骤后执行）

运行`./flash.cmd`会暂停芯片，擦写固件涉及的Flash扇区并复位运行；不修改选项字节、不自动解锁或全片擦除。F401CC专用Pack3.1.1已核对。原固件完整256KB备份在D:/embedded/backups，manifest记录其SHA。脚本校验输入与备份后按0x08000000写入bin，再读取556字节逐字节比较，最终FLASH_OK才算成功。真实下载尚待学生执行。
