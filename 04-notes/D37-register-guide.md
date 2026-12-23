# D37｜STM32F401CC 寄存器速查

先找问题属于哪一个外设，再找寄存器。偏移均以字节计算。GPIOB 基地址为 0x40020400，TIM4 基地址为 0x40000800。同为 +0x20，前者选引脚复用，后者控制通道使能。

## 引脚与按键

GPIO（General-Purpose Input/Output，通用输入输出）。D27–29 接触输入、输出和按键，D37 在电脑上实现了复用字段更新。

| 寄存器 | 英文全称 | 偏移 | 用法 |
|---|---|---|---|
| MODER | Mode Register | 0x00 | 每脚 2 位。00 输入，01 普通输出，10 复用，11 模拟 |
| OTYPER | Output Type Register | 0x04 | 每脚 1 位。0 推挽，1 开漏。开漏写 1 释放线路 |
| PUPDR | Pull-Up/Pull-Down Register | 0x0C | 每脚 2 位。00 不拉，01 上拉，10 下拉，11 保留 |
| IDR | Input Data Register | 0x10 | 读数字输入端采到的电平。PB12 用第 12 位 |
| ODR | Output Data Register | 0x14 | 普通输出锁存值。开漏写 1 而外部拉低时可与输入读数不同 |
| BSRR | Bit Set/Reset Register | 0x18 | 写 1 发命令。位 n 置位，位 n+16 复位，写 0 不操作 |
| AFRL | Alternate Function Low Register | 0x20 | 0–7 号脚各占 4 位 |
| AFRH | Alternate Function High Register | 0x24 | 8–15 号脚各占 4 位，8 号脚从位 0 开始 |

AF（Alternate Function，复用功能）编号由具体芯片的引脚表决定。PB7 的四位在 AFRL 的位 31–28，PB6 在位 27–24。0x72000000 → 0x22000000，只把 PB7 的串口接收切换到定时器 4 通道 2。仅改变复用选择不会停止内部时钟驱动的定时器。

## 定时器

TIM（Timer，定时器）。D30 教师板端示例为 TIM3。D36–37 读云台 TIM4，外部波形未实测。

| 寄存器 | 英文全称 | 偏移 | 作用 |
|---|---|---|---|
| CR1 | Control Register 1 | 0x00 | 位 0 控制计数器运行 |
| SR | Status Register | 0x10 | 查看更新等状态标志 |
| EGR | Event Generation Register | 0x14 | 位 0 写 1 产生更新事件，初始化时可用于装入预分频值 |
| CCMR1 | Capture/Compare Mode Register 1 | 0x18 | 通道 1、2 的模式和比较值预装载 |
| CCER | Capture/Compare Enable Register | 0x20 | 输出模式下，位 0、4 分别允许通道 1、2 输出。位 1、5 分别选极性 |
| CNT | Counter Register | 0x24 | 当前计数值 |
| PSC | Prescaler Register | 0x28 | 输入时钟每经过 PSC+1 个周期，计数器走一步 |
| ARR | Auto-Reload Register | 0x2C | 从 0 向上计到 ARR，共 ARR+1 拍 |
| CCR1、CCR2 | Capture/Compare Register 1、2 | 0x34、0x38 | 两路独立比较阈值 |

PWM（Pulse Width Modulation，脉冲宽度调制）。云台设计采用内部时钟、向上计数、边沿对齐、模式 1、高有效。假定定时器输入 16 MHz，PSC=15，每拍 1 微秒。ARR=19999，周期 20 毫秒。有效比较值为 1200 与 1800 时，拟输出高电平为 1.2 和 1.8 毫秒。预装载开启后需等更新事件。通道、引脚与实测分开核对。

## 见过的辅助寄存器

以下主要来自 D29、D30 的教师工程，供读源码时查找。

| 模块 | 寄存器及英文全称 | 作用 |
|---|---|---|
| RCC（Reset and Clock Control，复位与时钟控制） | CR（Clock Control Register）、CFGR（Clock Configuration Register） | 时钟源控制及配置 |
| RCC | AHB1ENR（AHB1 Peripheral Clock Enable Register）、APB1ENR、APB2ENR（APB1/2 Peripheral Clock Enable Register） | AHB（Advanced High-performance Bus，高性能总线）1 为 GPIO 开时钟。APB（Advanced Peripheral Bus，外设总线）1 为 TIM4 开时钟，APB2 为系统配置模块开时钟 |
| SYSCFG（System Configuration Controller，系统配置控制器） | EXTICR1（External Interrupt Configuration Register 1） | 为外部中断线 0–3 选择来源端口 |
| EXTI（External Interrupt/Event Controller，外部中断与事件控制器） | IMR（Interrupt Mask Register）、RTSR（Rising Trigger Selection Register）、FTSR（Falling Trigger Selection Register） | 选择是否放行中断、是否检测上升沿和下降沿 |
| EXTI | PR（Pending Register） | 读挂起状态，给要清除的位写 1，避免读改写误清别的位 |
| NVIC（Nested Vectored Interrupt Controller，嵌套向量中断控制器） | ISER0（Interrupt Set-Enable Register 0）、ICPR0（Interrupt Clear-Pending Register 0） | 使能中断、清控制器挂起状态。与外设挂起位分层处理 |
| SysTick（System Tick Timer，系统节拍定时器） | CSR（Control and Status Register）、RVR（Reload Value Register）、CVR（Current Value Register） | 控制和状态、重装值、当前计数值 |

## 复习入口

[D27 位操作](../02-logs/D27-2026-12-05.md) · [D28 引脚](../02-logs/D28-2026-12-07.md) · [D29 中断](../02-logs/D29-2026-12-08.md) · [D30 定时器](../02-logs/D30-2026-12-09.md) · [D36 比较输出](../02-logs/D36-2026-12-21.md) · [D37 双路输出](../02-logs/D37-2026-12-23.md)

[芯片参考手册 RM0368](https://www.st.com/resource/en/reference_manual/rm0368-stm32f401xbc-and-stm32f401xde-advanced-armbased-32bit-mcus-stmicroelectronics.pdf) · [引脚复用表第 45 页](https://www.st.com/resource/en/datasheet/stm32f401cc.pdf#page=45)

## 物理实现

典型配置寄存器由硅片上的晶体管、互连以及读写控制电路实现。两个反相器首尾相连可保持一位。节点 A 高、B 低与 A 低、B 高都能自洽。加上写入与时序控制即可构成锁存器或触发器等存储电路。普通触发器在供电和正常保持条件下无需处理器反复写入。PB7 选 AF2 的四位为 0010，保持的电信号送给功能选择电路。地址译码决定写哪组电路。输入读值、命令和计数器各自对应不同硬件，寄存器地址不能直接推断晶体管数量。此为教学模型，未核实芯片内部具体版图。[时序逻辑，第 8.2 节](https://computationstructures.org/notes/sequential_logic/notes.html)

并行存储时各位有各自的数据输入和输出，不把各路输出短接。功能还取决于地址译码、读写和更新逻辑。GPIOB 同一个外设中，给 AFRL 写 0x2 会将 PB0 的复用编号设为 2 并把其他七个字段写为 0，给 BSRR 写 0x2 则仅置位 ODR 第 1 位。

CPU、外设、寄存器都是电路。PB7 的 MODER 位 15–14 选模式，AFRL 位 31–28 选外设功能。复用模式下，输出数据和驱动许可来自所选外设，OTYPER 位 7 配置输出级，输入缓冲器也可将引脚电平送入 IDR 位 7。AF2 传定时器通道 2 的信号，AF7 选串口 1 接收。配置位不随每个脉冲变化。见 RM0368 第 155 页图 20。
