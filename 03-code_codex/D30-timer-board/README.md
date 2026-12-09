# D30 内部时基与双通道计数观测

本目录是教师构建/调试证据，不是学生独立编写驱动或外部波形验收。

## 学生与教师边界

- 学生核心：上级目录D30-periodic-take.c，链接时保留原文及已验SHA。
- 教师支架：D30-timer-board-main.c、D30-timer-board.py，复用D29已验ST启动文件、最小系统层及链接脚本。
- 前置实际状态：2026-12-09学生确认板上只有DAP、USB和板载KEY。板身份须运行时验证DEV_ID0x423、Flash256KiB。
- 本次不切换任何GPIO为定时器复用输出。TIM3的比较通道只在芯片内部配置，既不接舵机，也不宣称已测引脚波形。

## 固件行为

1. 检查HSI ready及SYSCLK/AHB/APB分频，条件不符则置clock_error并停止初始化。
2. 按HSI标称16MHz设置SysTick重装15999，产生标称1ms节拍。没有外部频率标定。
3. TIM3分频15、ARR19999，PWM1和通道预装载启用，初始CCR1/2为1000/1750。
4. 主循环每轮读取milliseconds快照，调用学生函数处理500ms、750ms任务，按触发次数交替写入CCR。
5. 每100ms发布一致观测数据：sequence、now、A次数、B次数、A记录起点、B记录起点、CCR1、CCR2、loop次数、TIM3状态。偶数且前后相同的sequence用于确认读取没有跨发布。

观测CCR读值只证明软件可见比较配置，不证明活动影子值何时装载或引脚波形。读取共享值在不停机情况下进行；SWD传输及Python轮询不作为响应时间仪器。

## 操作与恢复

runner动作分开：build离线；backup只读身份和首16KiB双读一致后另存D:/embedded/backups；flash只对首扇区写入且全读回；watch采样并验证；restore恢复本次backup保存的首扇区。禁止自动解锁、全片擦除及选项字节修改。

最终结果以backup.json、flash.json、watch.json或failure文件为准。manifest.json仅证明构建/向量校验，不证明烧录或硬件运行。旧D29恢复点独立保留。

## 观测支架首版失败

v1严格构建、写入及全读回通过，但首轮watch无法取得一致快照。实测每次完整读取需125ms，发布间隔仅100ms。三次序列变化及RUNNING状态保存在v1-coherence-diagnosis.json，首版源码/镜像/回执保存在v1-observation-failure。失败记录不删除。

v2增加观察专用request/ack握手：只暂存快照，时基和应用任务继续运行；读完释放。保留相同序列一致性及原功能检查，未改学生函数。v2结果以最终flash.json/watch.json为准。两版都没有配置GPIO定时器复用。

## v2实际结果

严格C11构建、首扇区烧录/完整读回、RUNNING/ready1/clock_error0及8次一致观察均通过。watch.json中原14项检查全部True，脚本exit0。学生500ms任务记录80→91，750ms任务53→61；软件时基40200→45800；主循环仍推进。首版失败不改为通过，v2是纠正后复验。

局限：未验证GPIO输出、外部频率/脉宽精度、活动影子装载瞬间或舵机动作。芯片内观察不是外部波形仪器，读到CCR不是测到引脚。最终板上保留此v2，恢复动作未执行，本次D29原镜像备份始终保留。
