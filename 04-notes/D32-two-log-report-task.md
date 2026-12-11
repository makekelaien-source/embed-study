# D32｜两份设备日志：分别保存搜索结果与错误

本题在D32原300分钟容量内，完成多输入与诊断归属，并衔接独立组合。新增核心是一次搜索的双路重定向及即时保存状态；上一题已通过的计数、发布、退出状态部分由教师复用，不要求重写。

## 业务要求

从node-a.log和node-b.log两份输入中搜索包含大写WARN的行。把找到的完整行保存到matches，把搜索过程的错误说明保存到errors。两份输入都完整读取时发布WARN总行数；没有WARN也发布0。任一输入无法读取，不发布部分结果，保留上一份report。

## 已准备状态

脚本03-code_codex/D32-two-log-report.sh先cd到/home/box/d32-two-logs。初始只有node-a.log、node-b.log、report三个文件。matches/errors/draft不存在。

node-a.log：
```text
WARN motor-hot
OK startup
WARN motor-slow
```
node-b.log：
```text
OK fan
WARN sensor-gap
```
report：
```text
last-good
```

node-a.log和node-b.log是输入，禁止修改。matches是本轮匹配正文；errors只收搜索命令本身的错误诊断；draft是已有发布部分使用的候选计数文件；report是已发布报告。matches/errors每次覆盖，不追加。目录存在，输出可写，发布权限正常，本题异常输入只模拟日志缺失。

## 何时写哪个文件

执行搜索命令时就建立两路重定向，无须等待if判断；正常情况下两个目标文件都会创建或清空。有匹配行就写入matches，没有匹配行则matches为空；有搜索诊断就写入errors，没有诊断则errors为空。可能同时有部分匹配行和错误说明。读取失败时matches不能用于完整统计；errors是查明哪份输入遗漏的依据。是否发布由搜索完成后的状态判断决定。

## 学生只补的部分

在STUDENT BEGIN/END之间完成一次搜索及立即保存其退出状态到status。搜索两个固定输入中包含大写WARN的行；标准输出覆盖写matches；标准错误覆盖写errors。无需修改已有计数、if/then/else、mv、exit，也不要求加入管道。使用的grep多文件输入、>、2>、$?与赋值此前均已讲；未新增命令。

状态0：有匹配，两份输入完整读取，matches有效。
状态1：两份输入完整读取但无匹配，matches为空且有效，正确数量是0。
状态2：搜索发生读取错误，matches可能有部分行但不得用于完整报告，errors保留实际诊断。已有支架会打印read-error、保留report并exit2。

## 教师验收（每例独立恢复初始report为last-good）

|场景|matches|errors|report|脚本状态|
|---|---|---|---|---|
|给定的两份输入|3行，分别来自A两行、B一行|空文件|一行3|0|
|两份都可读，但都只含OK|空文件|空文件|一行0|0|
|B缺失、A保持原内容|A的2条匹配行，属于部分结果|包含B打不开的诊断|仍为last-good|2|
|给定输入连续运行两次|每次均3行，不累计|空文件|仍只一行3|每次0|

多文件grep默认给匹配行加文件名来源前缀。正常matches应为：
```text
node-a.log:WARN motor-hot
node-a.log:WARN motor-slow
node-b.log:WARN sensor-gap
```
错误诊断具体措辞受语言环境影响，只核验指向node-b.log且说明无法读取，不要求学生复刻英文文字。计数失败exit3/count-error是复用代码，原有四组验收记录保留。

## 提交

只编辑D32-two-log-report.sh标记区。写好后告诉教师，由教师读取实际文件、在独立临时目录代跑四例并保留源文件哈希。不要为切换测试手动改输入；不覆盖上一题源码、失败证据和旧练习。题目不存在等待学生猜的输出条件。
