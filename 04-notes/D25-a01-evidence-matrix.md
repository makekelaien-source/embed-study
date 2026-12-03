# D25｜A01证据矩阵

> 当前结果：本表所列PC功能用例由教师实测通过；学生独立诊断/提示后修订分开记录。不是全部能力独立闭环，不代表G0通过。2026-12-03课中整理，未收课。

| 要求 | 前置与输入 | 明确预期 | 实际结果 | 运行与版本证据 |
|---|---|---|---|---|
| 正常统计 | {12,24}，count2，每批独立 | 有效2/无效0/和36/均值18 | 教师通过 | D25-diagnosis-repair-validation.json |
| 空批 | 现有数组，count0 | 四字段全零；collect在RUN时NO_DATA | 教师通过 | D25-contract-validation.json |
| 单有效项 | RUN，{42}，count1 | OK，1/0/42/42 | 教师通过 | D25-contract-validation.json |
| 单无效项 | RUN，{-999}，count1 | NO_DATA，0/1/0/0；均值非有效测量 | 教师通过 | D25-contract-validation.json |
| 空队列 | drain后再取，out73 | EMPTY，out73保持，count0 | 教师通过 | D25-teacher-wrap-validation.json |
| 满队拒绝 | 入1/2/3，出1/2，再入4/5，拒6 | FULL，索引/槽位/count保持，随后FIFO3/4/5 | 学生选例/预测，教师通过 | D25-teacher-wrap-validation.json |
| 回绕 | 同上异值历史 | 索引回绕而FIFO不乱 | 教师通过 | D25-teacher-wrap-validation.json |
| 非法转换 | BOOT+START等不允许组合，4状态乘5事件 | 保持或转换符合既有20项期望矩阵 | 教师20项通过 | D25-contract-validation.json |
| 输出保持 | BOOT/IDLE/SAFE及IDLE空批，旧报告2/1/30/15 | INACTIVE，旧报告保持 | 教师通过；学生首答误判后对照修正 | D25-contract-validation.json |
| 容量与诊断 | QUEUE_CAPACITY3，严格C11 | 显式容量；所列用例无失败，无未解释诊断 | 当前已覆盖测试通过，非穷尽越界证明 | 各回执包含完整命令和源码SHA |

## 完整证据入口

- [D25-teacher-wrap-validation.json](../03-code_codex/D25-queue-evidence/D25-teacher-wrap-validation.json)
- [D25-teacher-stats-preflight.json](../03-code_codex/D25-statistics-evidence/D25-teacher-stats-preflight.json)
- [D25-diagnosis-repair-validation.json](../03-code_codex/D25-statistics-diagnosis/D25-diagnosis-repair-validation.json)
- [D25-contract-validation.json](../03-code_codex/D25-contract-evidence/D25-contract-validation.json)
- [D25-client-v3-validation.json](../03-code_codex/D25-static-functions/D25-client-v3-validation.json)

原链接失败和修复证据在D25-link-diagnosis；原统计故障v1与修复v2、static客户端v1/v2/v3均保留。所列回执引用的源码/测试文件当前SHA已逐项核对一致，可复用其运行结果，未伪报再次执行。

## 范围与能力边界

- 状态机测试仅覆盖已声明4状态/5事件；未知枚举值不在本轮通过声明内。
- 测试采用有效数组及约定计数；负计数/非法指针等更广参数契约未在本表声明通过，A03差额继续保留。
- 链接漏对象定位由学生H0提出修正命令，教师代运行。
- 统计跨批污染在H2后提出修法；公开接口调用在带读及H1名称核对后修订。均不记完整H0/延迟迁移通过。
- 学生IDLE空批首答误判；RUN空批对照回答NO_DATA/0正确，记H2后即时理解。
- A02超时/校验/后续板端、A03其余参数路径仍待；G0未通过。教师证据整理不计学生学习。

## 已核对版本（SHA-256）

- `03-code_codex\D21-queue-device\D19-ring-queue.c`：`241f73760ef3f959fb0a9809e9665a0193d302b1471e61259af208d8d5d2bd3b`
- `03-code_codex\D21-queue-device\D19-ring-queue.h`：`8a19d9b705b342aee9e63767b54242115e1133222d6a981dd9cf57e6be0a9266`
- `03-code_codex\D21-queue-device\D20-device-state.h`：`be6f2143fb170ca9d9cca7c6d36c77b678e4d4d569cc5121d2d5de0d2b8aecee`
- `03-code_codex\D21-queue-device\D20-device-step.c`：`7837d5b9d20b5cfba00b7819a5bbeb2960030e36ed208f56d07bc58013d3cf30`
- `03-code_codex\D22-statistics\collect-samples.c`：`11312e4a48a099acce648f2a814f5d3cb7a5e2775a88d26eb505fa9530936a7b`
- `03-code_codex\D22-statistics\collect-samples.h`：`4279913c26ad77bc075a40d07bbb8178859dc4398618753f4a8db41b5fbf9833`
- `03-code_codex\D22-statistics\sample-stats.c`：`9ac5b972a80302ba308120a95921c6eede6d2917e14ca7a5be4f72d92c859ad2`
- `03-code_codex\D22-statistics\sample-stats.h`：`a8a9a9a605268093389c86c724da90dfabdbbc2c581d589774956d9a7d52bdd0`
- `03-code_codex\D23-device-statistics\stats-equal.c`：`8997b85c5403512b749d2452945f1cef6fe061b60a23de733488d778bb180115`
- `03-code_codex\D25-contract-evidence\D25-teacher-contract-check.c`：`5d68cd1f01417fd8c1952be3a7136b4b62dd7982fa4a2b1dc8c72351bf517079`
- `03-code_codex\D25-queue-evidence\D25-teacher-wrap-test.c`：`fe016bf9f1541cbacbd59fc890c3fe8a5e3073a1bc5962ed8a0bc3d805237489`
- `03-code_codex\D25-static-functions\D25-adjust.c`：`7d8d3749d1d9f88face8452fe4adc0012d463c9e5b3bc15c5fece132ec39748f`
- `03-code_codex\D25-static-functions\D25-adjust.h`：`537cac740277aaf3b477f885d6cd609dd2ee5f767025eeb5a4615eabe467cb18`
- `03-code_codex\D25-static-functions\D25-client-v1.c`：`3013734b4e11ba80e49adecc19610d8ed1a8602c3605ef2a520efa2c57dc0777`
- `03-code_codex\D25-static-functions\D25-client-v2.c`：`951cbdd0e26731c980ec17a7bd8115fb8cb2db6a98195b22cc5c4303ebc33446`
- `03-code_codex\D25-static-functions\D25-client-v3.c`：`15aa3b36a63179e670b0c0cd184df846bae07ae6d093955bd26279b42aad115f`
- `03-code_codex\D25-static-functions\D25-client.c`：`15aa3b36a63179e670b0c0cd184df846bae07ae6d093955bd26279b42aad115f`
- `03-code_codex\D25-statistics-diagnosis\D25-statistics-fault-v1.c`：`76dc47401700be417631b3115223351a14b056783b2a56431e5fa125060e6fdf`
- `03-code_codex\D25-statistics-diagnosis\D25-statistics-fault-v2.c`：`efcb7352fb481a31fa56a9976bf08e8aadf6b4536c1defef4d7bce3c6f7f4dd0`
- `03-code_codex\D25-statistics-diagnosis\D25-statistics-fault.c`：`efcb7352fb481a31fa56a9976bf08e8aadf6b4536c1defef4d7bce3c6f7f4dd0`
- `03-code_codex\D25-statistics-diagnosis\D25-stats-case.h`：`6cc40efe7a30ec1714f7835aa94f215c30b89a43968739101c55f0f1d3920942`
- `03-code_codex\D25-statistics-diagnosis\D25-stats-cases.c`：`f6dba30d316b9e474af3db6fa72b7576c2a72df203cb86f94df4e113b0bcc352`
- `03-code_codex\D25-statistics-diagnosis\D25-stats-runner.c`：`0de3e98f3b10e38f977273a435144553031bcfc80e7b4c31a099befe5add6802`
- `03-code_codex\D25-statistics-evidence\D25-teacher-stats-preflight.c`：`34f201a2e3ff10dc6008e75bd0096f97b9a2f37e9928c606d3eff8c637181ed4`

## A03参数拒绝的课中增量

独立版本D25-argument-contracts/D25-collect-checked.c新增BAD_ARGUMENT，学生H0写参数防御，教师完整16例通过。回执[D25-checked-v1-validation.json](../03-code_codex/D25-argument-contracts/D25-checked-v1-validation.json)。坏输出指针/负数量/NULL输入配正数量在任意有效状态下拒绝，不写报告；NULL空批继续合法。这里是新练习实现的已测范围，不将原持续接口或其他参数类别自动升级为通过。原8项合法路径回归通过；v0失败、v1成功及同一测试哈希均保留。
