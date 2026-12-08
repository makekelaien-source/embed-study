# D29 volatile与中断共享变量

计划位置：L7 EXTI，中断计数观测的前置。此前W1C/进制补强：学生第3位掩码写0x1000，教师明确二进制1000=十六进制0x8；0x前导零不改数值或类型宽度，当前严格C11不用0b。学生误认为PR &= ~1清第0位，教师分CPU计算1000与PR硬件执行清第3位解释，保留误答。学生后续用自己的话概括写入为清除位，提示后能解释，独立迁移待验。未上板。

volatile解决编译器对外部变化对象访问的优化问题，不是自动更新器或消抖器。示例对象plain_notice初值0和volatile unsigned int irq_notice初值0，0表示尚未通知，1表示中断已通知；不是原始按键电平或稳定电平。本例设中断把irq_notice置1。两个void无参数示例函数只在各自notice为0时空转等待，无数据返回；非零时结束并返回调用处。此忙等仅为观察编译优化，不作为本课按键程序结构。

教师源04-notes/D29-volatile-demo.c包含两函数实际定义。Cortex-M4、严格C11、Arm GCC15.2.Rel1、-O2汇编预检exit0：普通对象只在循环外读取，初始0进入无重读自环；volatile对象在每轮判断时重读。未运行或烧录，仅编译证据，回执D29-volatile-preflight.json。

走例：irq_notice初始0，等待函数每次判断读0；中断进入并将它写1；中断正常返回，下一次判断重新读取1，于是退出等待。volatile本身不把0变1，不生成周期检查，不保证count++等复合操作原子，也不是通用多线程同步工具。

理解题：中断已把irq_notice写1并正常返回，wait_irq_notice后续继续等待还是结束？待答。来源GCC官方Volatiles文档https://gcc.gnu.org/onlinedocs/gcc/Volatiles.html。
