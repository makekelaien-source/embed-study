# D29 volatile：只改变一个关键词的实测对照

同一变量notice、同一wait_notice函数，两份C源仅在notice定义前相差volatile，diff已核对。源码plain.c与volatile.c保留；均无参数、无返回数据，notice为0时空转，非0时返回。notice初始0表示未收到通知，演示情境由中断执行notice=1u表示通知已到。

教师Arm GNU GCC15.2.Rel1、Cortex-M4、严格C11，分别-O0/-O2编译生成汇编，四次exit0。-O0两版都在循环内读取notice；-O2普通版循环前读取一次，0则进入只跳回自身的循环（b .L3），不再读取notice；volatile版循环内保留ldr读取并判断。因此在假设中断确实将内存notice改1且返回后，普通O2版仍可能卡住，因为生成的循环不再读取notice；volatile版在下一次条件检查重新读到1并返回。此为编译结果与情境推演，未运行、未烧录，不能宣称本次实板中断验证通过。

volatile要求保留程序执行到相应位置时对该对象的访问，不能随意以旧副本替代或省去；变量实际变值仍来自赋值或硬件行为。不是定时器、自动更新器，不禁止所有优化，不保证count++等复合操作的原子性。本课不先引入其他IRQ编写任务，仅用本对照解释读取差别。

记录validation.json保存四组命令和完整函数汇编；plain-O0.s/plain-O2.s/volatile-O0.s/volatile-O2.s为实际产物。此前单元示例比较不同命名对象且马上转无关中断题，本次按用户要求改为同一程序只改变volatile。

理解题：中断确实已把notice写成1，普通O2版本仍卡住，是内存值没改，还是循环不再重新读取？待答。

## volatile与原子操作

学生在纠正后的同程序对照中正确解释普通O2循环不再读取notice；随后正确指出持续观察应读notice而非snapshot，记能解释/即时迁移，不记独立编写或板测。

新边界示例04-notes/D29-volatile-comparison/increment.c：volatile unsigned int count=0u；void increase_count(void){count++;}。教师严格C11 Cortex-M4 O2编译exit0，实际汇编读取LDR、加一ADDS、写回STR，说明volatile自增仍是多步骤，未上板执行。假设count初值5，主循环读取5后被中断打断，中断完整自增到6并返回，主循环再把保留的5加1写6，两次增加最终6而非7；真实读写存在，错误来自读改写穿插，并非编译器省读。单写者ISR、主循环只读可避免此具体双写者覆盖，但不推广为任意类型原子读取或通用同步方案。边界理解题待答：这里丢计数的原因是省略读取还是读改写穿插？
