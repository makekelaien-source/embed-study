# D26｜联动验证与重复定义

## 学生联动预测及实测

学生原答：第一步RUN OK更新；第二步IDLE BAD保留；第三步IDLE INACTIVE保留；第四步RUN NODATA更新。提供已教状态机全表后学生四步预测全对，未获四步目标答案。教师建立D26-end-to-end-test.c复用原函数，串联分帧→计数入队→FIFO→状态机→学生collect_and_print，固定全部13字节先接收再按题面消费。严格C11 build0、零诊断；整块13、切块2/8/3、逐字节13次三种方式各run0，四次输出完全相符，报告依次2/1/60/30、保持、保持、全零；输入保持、满拒0及队列清空通过。D26-end-to-end-validation.json含源码/头文件SHA、命令及精确输出。教师执行，不记学生亲手操作；G0仍未整体通过。

## 新知识：multiple definition

普通外部函数在一个最终程序中须由一个定义提供；同名声明可在头文件重复包含（按各头保护），不能把两个同名外部函数体都链接进来。文件分别编译只看到各自翻译单元，因此可能各自通过；链接汇总目标文件，遇两个同名强定义报multiple definition，不自动选择新版。与undefined reference所表示缺少定义区分。单个T表示该对象提供全局代码定义；本例两个对象各有T collect_samples，合并会冲突。

实际教师故障：在已通过的联动构建中额外加入旧03-code_codex/D22-statistics/collect-samples.c，与新03-code_codex/D26-caller-integration/D25-collect-checked.c同时提供collect_samples。链接exit1，诊断multiple definition of collect_samples / first defined here，保留D26-duplicate-provider-failure.json；没有运行失败构建。单独严格C11编译旧/新分别exit0且零诊断，nm各输出T collect_samples，见D26-provider-symbols.json。旧版无参数防御/无BAD_ARGUMENT，新版有今日新增契约。只是保留旧源码在目录中不导致冲突，同时进入链接才导致冲突。

学生诊断任务：为保持今日四状态契约，本次构建应选哪个提供者？说明另一个应从哪个构建环节排除，历史源码保留。先由学生提出，再由教师机械调整构建输入，按原四步/三切块联动验收复跑；未获学生方案前不代修，不把故意失败记成学生代码错误。

## 学生方案及实测修复

学生选择新版正确，称不要在头文件中链接需纠正：#include提供声明，.c/.o构建输入决定定义是否进入程序。教师按新版选择，从原故意失败命令仅移除旧.c输入，头文件/源码原件保留，原三轨迹/四步整链完整复验通过；原失败保留，见D26-provider-fixed-validation.json。选版本与理解构建机制分开记，理解检查待答。
