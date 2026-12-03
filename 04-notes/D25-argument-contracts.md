# D25｜参数有效性契约

当前仍为L6连续C，进入A03输入/参数错误路径。原七项课堂内容已覆盖及讲解后校正，不等于300分钟有效学习或G0通过。本段预留85分钟（契约25、新增检查35、回归25），使用原300分钟内提前完成释放的容量，不在总量之外另加课时；实际净分钟单列。教师准备不计学习。

## 目标

区别合法空批、无效参数与无有效样本。现有collect_samples尚未提供完整坏参数拒绝契约，本段先明确新约定，随后在独立版本增量实现，不冒充旧实现已具备。

指针说明地址，count说明请求读取多少元素，二者需组合判断。本次拟定：count0时允许NULL，表示空批且不读取元素；count正数时samples须非NULL，且调用者保证至少count个有效int；负count是无效数量，不能默认为空批。检查非NULL不能证明任意地址都有效。

## 短路机制示例

NULL不指向对象，不可解引用。&&先计算左侧；左侧为假时，不计算右侧。因此p!=NULL && p[0]>0在p为NULL时不读取p[0]。示例范围只含NULL或指向单个有效int。has_positive_first为1表示有可读的那个int且值大于0；为0表示本例没有地址或该值不大于0，不代表读到了数值0。

完整教师示例与预检见03-code_codex/D25-argument-contracts/D25-short-circuit-demo.c及preflight.json。严格C11构建0/运行0，NULL case标志0，valid int case标志1，均为教师验证。

## 当前理解检查

samples=NULL/count0与samples=NULL/count2，哪种是本次约定的合法空批，哪种必须拒绝，为什么？学生尚待答。暂未布置目标防御函数，未给目标实现。

## 新增防御检查任务

学生已正确判断NULL/0合法且不读、NULL/2无地址必须拒绝。

独立版本03-code_codex/D25-argument-contracts/D25-collect-checked.c复用旧主体，持续collect-samples.c不改；新头D25-collect-checked.h保留原0/1/2并追加COLLECT_BAD_ARGUMENT=3。学生只在状态分支之前新增参数检查，不重写旧统计函数。

坏参数：out为NULL、count负数、samples为NULL且count正数。坏参数检查优先于状态判断；任何状态遇坏参数均BAD_ARGUMENT，不读输入、不写输出。out非NULL时旧报告保持，out为NULL则无可写对象。合法参数下原状态/报告契约保持；count0允许samples=NULL。非NULL指针有效性、数组至少count项及合法状态枚举由调用者保证，本题不宣称可检测任意悬空地址。

最小对照：IDLE/NULL/0/有效out为INACTIVE且旧报告保持；RUN/NULL/0/有效out为NO_DATA且全零；IDLE或RUN/NULL/2/有效out为BAD_ARGUMENT且保持。RUN/有效samples/-1/有效out为BAD_ARGUMENT且保持。

教师先建16例，再放入未加检查的旧主体，v0保全。严格C11 build0，先过原8例，第9例RUN_negative_count实测返回1（NO_DATA）且清零，与应返回3/保持不符；run1。采用首失败即停止，后7例尚未执行，不声称它们已测。完整预检命令/输出/输入哈希在D25-checked-v0-validation.json。修复后原16例保持，必须补齐剩余执行。新增检查核心尚待学生编写，未提供目标实现。
