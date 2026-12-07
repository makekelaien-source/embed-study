# STM32F401 洞洞板接线

![接线图](terminal-pin-wiring.png)

| 主控 | 连接 |
|---|---|
| PB0 | 旋钮 2 滑动端 2 / ADC1_IN8 |
| PA7 | Flash 1 DI / SPI1 MOSI |
| PA6 | Flash 4 DO / SPI1 MISO |
| PA5 | Flash 2 CLK / SPI1 SCK |
| PA4 | Flash 5 CS / GPIO 输出 |
| PA3 | nanoDAP TX / USART2 RX |
| PA2 | nanoDAP RX / USART2 TX |
| PA1 | 旋钮 1 滑动端 2 / ADC1_IN1 |
| PB6 | R1 → LED1 阳极 / TIM4_CH1 |
| PB7 | R2 → LED2 阳极 / TIM4_CH2 |
| PB8 | 传感器 SCL/T / I²C1 SCL |
| PB9 | 传感器 SDA/RH / I²C1 SDA |
| GND | 公共地 |
| 3V3 | 3.3 V 公共电源 |

3V3 → 旋钮 1、2 各自的端子 3，Flash 6 VCC。

GND → 两旋钮端子 1、两 LED 阴极、Flash 3 GND。

两路各串 1 kΩ / ¼ W，使用 5 mm 普通红 LED。

Flash 依资料从方焊盘数起：

1 DI　2 CLK　3 GND　4 DO　5 CS　6 VCC。

旋钮为面板安装，各用三根绝缘引线。

调试探针与目标板共地，SPI 片选空闲为高。

核心板 Type-C 单独供电。nanoDAP 用 DIO、CLK、GND 接 SWD 口对应丝印，串口按上表交叉接。SHT3X 四孔见照片；上电前核实 VIN 和总线上拉，地址脚按实板既有配置处理。

[原始核心板图](sources/board-pinout.jpg) · [模块正面](sources/sensor-front.jpg) · [模块背面](sources/sensor-back.jpg) · [ST 复用表](https://www.st.com/resource/en/datasheet/stm32f401cc.pdf)
