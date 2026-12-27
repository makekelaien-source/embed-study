# 温湿度测试器

2026-12-27 实验台终端专用。原应用 terminal-f401 2.0 已替换为独立测温固件，原 ADC、PWM、外置存储及命令功能不在本版运行。保留 WeAct 引导区。此板实际为 PB9 时钟、PB8 数据，和早期图纸相反。SHT3x 优先 0x44，其次 0x45，单次高重复性转换，校验两组数据。参考 [Sensirion 数据手册](https://admin.sensirion.com/media/documents/213E6A3B/63A5A569/Datasheet_SHT3x_DIS.pdf)。

## Windows 使用

当前用户登录后托盘程序每约 250 ms 检查指定设备的串口。DAP 串口使用 PA2 输出，9600 8N1。板载 USB-C 使用 TinyUSB CDC，固定本地实验设备串号 ZBXTH401D41，未做商品化 USB 标识分配。两个端口同时存在时优先板载口。实际插拔延迟还包括 Windows 枚举时间。关闭窗口会留在托盘并继续记录，单击托盘图标或再次运行程序重新打开，右键退出监测可释放串口。再次运行 %LOCALAPPDATA%\TerminalThermo\TerminalThermo.exe 可重启。仅在需要关闭登录启动时，删除当前用户 Run 键下的 TerminalThermo 值。

串口每 500 ms 发送一帧。12 字节依次为 TH、1 字节有效标记、2 字节小端序号、6 字节传感器原始回复、1 字节校验。校验多项式 0x31，初值 0xFF。无效数据不参与统计。电脑端按有效读数计算摄氏度极值、算术平均值。重新统计、设备重连、设备序号重启、超过 1.8 秒断流后的恢复、切换端口或重启监测程序会另开 CSV，旧文件保留。湿度为百分比。CSV 在 %LOCALAPPDATA%\TerminalThermo\logs，每条均写入时间和序号。时间为电脑接收时刻。当前程序不会自动删除历史记录。

## 工程与恢复

仅此板，勿用于其他终端。原启动文件与链接布局来自 03-code_codex/D29-volatile-board/support。应用限定到 0x08004000 起的单个 16 KiB 扇区。板上 25 MHz 外部晶振驱动正常计时，USB PLL 输出 48 MHz。外部时钟未就绪时保留内部时钟串口路径。

在本目录已有的 build 下使用以下依赖和 Arm GNU 15.2，运行 build.ps1 生成 build/app.elf、app.bin、app.map。install.ps1 通过系统 .NET Framework 编译窗口并配置当前用户登录启动，重新编译前从托盘退出旧进程。

- [TinyUSB](https://github.com/hathach/tinyusb/tree/86ad6e56c1700e85f1c5678607a762cfe3aa2f47) 放在 build/tinyusb，用于 STM32 原生 USB CDC。
- [STM32F4 设备头文件](https://github.com/STMicroelectronics/cmsis-device-f4/tree/5f41fb29d22773896c780052bf61e47fc924d524) 放在 build/cmsis-device-f4。
- [Arm CMSIS 5](https://github.com/ARM-software/CMSIS_5/tree/2b7495b8535bdcb306dac29b9ded4cfb679d7e5c) 放在 build/CMSIS_5。

使用本机 pyOCD 虚拟环境运行 deploy.py verify 只核对应用区与引导区。deploy.py restore 将覆盖应用扇区，恢复 D:/embedded/backups/terminal-2.0-sector1.bin。deploy.py install 只允许从原应用换回已验的 D:/embedded/backups/thermometer-d41.bin。两项写操作都会检查原版本、芯片、探针与备份，并在写后重读。恢复未执行。保留全部本机备份，设备标识和工具路径来自 D28 清单。


## 2026-12-27 窗口重连复核

原日志 15:18:53 到 15:19:09，COM6 设备序号 343 变为 6，旧版沿用同一日志。新版 Monitor.cs 对照设备实例、到达时间、端口、帧序号和断流时长。重连会短暂置顶 1.4 秒。日常关闭进入托盘，不重复弹窗。登录启动参数 --watch，显式再启动时通知已有实例显示。Design.cs 负责图表和窗口。install.ps1 编译并替换当前用户安装，不刷新设备固件。

Check.cs 的十项主机测试通过，含同端口到达时间变化、序号重启及正常回绕。实测隐藏后释放 COM6 六秒，15:27:58 恢复帧 1064 自动弹出并另建 CSV，15:28:10 再次启动唤起同一实例，保留本次日志。可查看 %LOCALAPPDATA%/TerminalThermo/events.log 和 status.txt。系统对单独重启串口设备返回 3010，随后 50，未重启电脑。软件关闭重开串口已实测，物理重插和板载 USB-C 未验。
