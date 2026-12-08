# D29 volatile 实板对照结果

2026-12-08上海时间。用户已确认学习板只接DAP、USB和板载按键。选定历史同UID的MuseLab DAP，实际读DEV_ID低12位0x423、Flash256KiB，目标F401xB/C，沿用已验证F401CCUx器件支持。精确板修订未另外识别。

两份源码仅irq_count声明前有无volatile不同；均严格C11、Cortex-M4、O2、744字节。中断处理函数清EXTI0挂起位并增加irq_count；主循环复制irq_count到seen_count，并递增loop_count。源码main.c、启动依赖来源、SHA和命令见build-manifest.json。教师提供代码，不计学生独立实现。

两版都在真实STM32上运行。教师通过SWD向EXTI_SWIER0写入请求，每次由真实NVIC/CPU执行固件的EXTI0_IRQHandler；未由调试器直接写SRAM计数，未在采样期间halt。每版3次请求，均准确处理一次、PR0清零、ready1和内核RUNNING；PA0一直1，未加入物理按键动作。

| 请求次数 | 普通版irq_count | 普通版seen_count | volatile版irq_count | volatile版seen_count |
|---:|---:|---:|---:|---:|
| 0 | 0 | 0 | 0 | 0 |
| 1 | 1 | 0 | 1 | 1 |
| 2 | 2 | 0 | 2 | 2 |
| 3 | 3 | 0 | 3 | 3 |

普通版loop_count从14140140增至15656370；volatile版从11394030增至12741652。两版主循环都在运行，普通版不是整机停止，而是循环未重新读取变化后的共享变量。反汇编与板端现象相符。

原始记录：[普通版](evidence/plain-software-irq.json)、[volatile版](evidence/volatile-software-irq.json)。两版首16KiB写后读回均完全匹配，最终板上运行volatile版，RUNNING、ready1。上述软件请求对照阶段未验证物理按键；后续KEY结果见下节。消抖/模式切换仍未验，不把软件请求当物理边沿。

恢复点：D:\embedded\backups\D29-sector0-20261208-215204.bin，首16384字节SHA256 11aebc447f304251ee31e0bed7fe623a81162e725190a3735f195a68fdee0386。只修改了首16KiB，原内容经两次独立读取一致后保全。board_demo.py restore可恢复原首扇区并全读回校验，未在结束时执行恢复，因为当前保留正确的volatile演示版供课堂观察。

教师错误与修正：初次plain镜像写入及首扇区读回已成功，但启动阶段调用了pyOCD不存在的reset_and_run，导致AttributeError。原脚本board_demo-before-api-fix.py及evidence/plain-start-failure.json保留。核对实际API后改用reset_and_halt及resume，重新核对plain完整首扇区，再验证RUNNING/ready与三次真实中断；volatile版也按原条件全部验证。未跳过或弱化启动、读回及功能检查。

脚本动作：preflight离线校验、backup目标身份和首扇区双读、flash仅首扇区、watch只读观察输出CSV、restore原首扇区恢复；不自动解锁、不全片擦除、不改选项字节。实际软件请求只写EXTI_SWIER0，不直接写计数或mode。

## 随后进行的真实 KEY 实测

学生本人按住并松开板载KEY两次，并报告已完成。原始CSV记录两完整按松路径：

| 动作 | PA0 | irq_count | seen_count |
|---|---:|---:|---:|
| 初始松开 | 1 | 3 | 3 |
| 第一次按下后 | 0 | 4 | 4 |
| 第一次松开后 | 1 | 5 | 5 |
| 第二次按下后 | 0 | 6 | 6 |
| 第二次松开后 | 1 | 7 | 7 |

证据：evidence/volatile-watch-20261208-215622.csv，239行，至43.031秒；有36.156秒输入已读0而两项计数仍为3的过渡记录，36.344秒两项都变4。由于引脚与计数不是同时读取，不能据此推算188ms响应延迟。

首次60秒观察在43.031秒后因SWD NoACK异常结束，原CSV和physical-watch-first-failure.json保留，不称初次完整通过。改10kHz做一次attach重连，不复位/不重烧，镜像一致、计数7/7、ready1、CFSR0且主循环继续增长，见physical-watch-reconnect.json。随后按同一watch流程补跑完整60秒，退出0、FINAL_STATE RUNNING，记录volatile-watch-20261208-215811.csv。没有让学生重复按键；本次恢复根因未明，不以一次成功保证长期链路可靠。

未来只读attach采样默认10kHz，修改前脚本保全board_demo-before-swd-tuning.py；固件未变。实际板载按键→EXTI→ISR计数→主循环读取链条已观察到。计数此次每个边沿加一次，不能据此宣称消抖通过或其他按钮总是无抖动；学生原消抖/模式核心尚未接入这份演示固件。
