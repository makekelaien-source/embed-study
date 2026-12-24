# D38｜从一摞图纸到函数调用栈

## 栈和栈帧

三张图纸 A、B、C 依次叠放，约定只从上面取。最后放的是 C，最先取的也是 C。只按这个顺序增减元素的结构叫栈（stack）。规则为 LIFO（Last In, First Out，后进先出）。

| 术语 | 本例 |
|---|---|
| 栈顶 top | 当前最上面的 C，是下一张要取的图纸 |
| 栈底 bottom | 最早放入且仍在的 A |
| 入栈 push | 在栈顶再放一张 D，D 成为新栈顶 |
| 查看栈顶 peek | 看 D，D 还在 |
| 出栈 pop | 取走 D，C 重新成为栈顶 |
| 栈深度 depth | 当前元素数，放 D 前为 3，放后为 4，取走后回到 3 |

## 为什么函数调用要用栈

同一份 apply 代码有两处调用。第一次要返回 roll_task，第二次要返回 pitch_task。每一层都要知道这次工作完成后回哪里继续。在本次未优化主机示例中，一次仍未结束的函数调用对应一个栈帧（stack frame）。这些帧组成调用栈（call stack）。调用者（caller）发起调用，被调用者（callee）接到调用。返回地址（return address）用于回到调用者继续执行，与函数交回的数据即返回值不同。

源程序和七处停点原文见同册 04-notes/D38-stack-trace.txt，采用本次 D38 移动保存位置后的版本。roll_task 先把横滚改为 1700，返回 main 后才保存值，再调用 pitch_task 和 apply。调试器 GDB（GNU Debugger，GNU 调试器）暂停时执行 bt（backtrace，调用栈回溯），只显示当下的调用关系。命令本身不让程序继续执行。编号从最内层 #0 开始，#1 是其直接调用者。

| 观察位置 | #0 | #1 | #2 |
|---|---|---|---|
| 第二次进入 apply，尚未执行第一句赋值 | apply | pitch_task | main |
| apply 已经返回，停在 pitch_task 的右花括号 | pitch_task | main | |
| pitch_task 也已经返回 | main | | |

栈帧编号随观察时刻变化。第一次的 roll_task 已返回，第二轮回溯里看不到它。全局数组 pulse 具有静态存储期，函数返回后写入的值仍在。图纸的上下只代表顺序，不规定内存地址的增长方向。参数、局部变量和返回地址的具体保存位置取决于平台与编译器，可能用到寄存器。SP（Stack Pointer，栈指针）指示机器栈的当前位置。栈空间有上限，需求超出可用空间称为栈溢出。栈深度仅数调用层数，各层消耗的字节数可以不同。

用第一轮返回阶段作理解检查。学生只需读图和判断帧号，暂不要求写程序。教师主机七次回溯均按预期，板端栈用量未测。

参考 [栈的定义](https://xlinux.nist.gov/dads/HTML/stack.html)、[GDB 栈帧](https://sourceware.org/gdb/current/onlinedocs/gdb.html/Frames.html)和[回溯](https://sourceware.org/gdb/current/onlinedocs/gdb.html/Backtrace.html)。
