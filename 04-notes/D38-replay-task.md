# D38 第六单元｜让调用方知道草稿能否发布

上一个示例把管道整体状态直接交给调用者。两段状态 1 0（合法零条）和 2 1（读取和输出都失败）整体都是 1，业务决定相反。本题从两段状态做决定。你只在 `D:/Apostgraduate/opencode/embed-study/03-code_codex/D38-decision.sh` 写新增判断，不用抄下面的脚本。教师用临时副本连接两部分。

前置代码由 04-notes/D38-replay-prefix.sh 提供。

```bash
set +e
set -o pipefail
grep 'motion=on' motion.log 2>read.err | wc -l > draft.txt
search=${PIPESTATUS[0]} count=${PIPESTATUS[1]}
printf 'search=%s count=%s\n' "$search" "$count"
```

PIPESTATUS 是最近一条前台管道的逐段状态数组。方括号下标从 0 开始。这里第一段保存在 search，第二段保存在 count，两个都是退出状态。紧接管道在同一条赋值命令保存，后面的打印不会改变这两个已保存的值。若只读到一行 motion=off，打印 search=1 count=0，草稿是 0。匹配两行时打印 search=0 count=0，草稿是 2。

教师把你的文件内容接到末尾，同一个 Bash 中可以直接使用 "$search" 和 "$count"。只要求亲自写条件判断与明确的 exit。测试时外层固定使用 bash 加合成脚本的绝对路径，成功才执行 && mv draft.txt report.txt。学生不需要操作文件，空白原件不直接运行。

## 本题状态约定

- search 的 0 表示有匹配，1 表示读完且无匹配，2 表示读取失败，诊断见 read.err。只评测这三种值。
- count 的 0 表示计数完成并可读取候选数字，1 表示无法打开草稿，右段没有有效输出。草稿只在输入完整且计数成功时可用。
- 学生脚本 exit 0 允许更新，包含合法的零条。exit 2 表示仅读取失败，exit 3 表示仅计数或草稿写入失败，exit 4 表示两段都失败。三种非零均保留旧报告。以上为本题业务约定。

每例是独立的可写临时目录。初始 report.txt 为 OLD 加换行，read.err 不存在。除 E、F 的 draft.txt 是目录之外，其他组均无草稿。每条日志末尾有换行。A 至 C、E、F 从 project 启动。D 的 project 下有 A 同款日志，但启动目录为相邻的 job，旧报告放在 job，job 无日志。脚本入口均为绝对路径，日志与输出均相对工作目录。

| 组 | 输入条件 | search count | 应退出 | 最终 report.txt |
|---|---|---|---:|---|
| A | motion=on、motion=off、motion=on 各一行 | 0 0 | 0 | 2 |
| B | 仅一行 motion=off | 1 0 | 0 | 0 |
| C | 缺少 motion.log | 2 0 | 2 | OLD |
| D | 从 job 启动，在 job 找不到 motion.log | 2 0 | 2 | OLD |
| E | 与 B 同输入，draft.txt 为目录 | 1 1 | 3 | OLD |
| F | 缺少 motion.log，draft.txt 为目录 | 2 1 | 4 | OLD |

教师测试将对照退出状态、标准输出、错误、草稿和正式报告。此练习假设允许发布时移动成功，不用于真实报告。学生作答前只验证支架。此后学生选定一个反例，解释会识别哪一类错误。

## 第三稿后补充的分支检查

原 A–F 六组文件场景保留。C 和 D 验证的路径不同，传给判断段的状态都是 2 0，原场景只覆盖五种状态组合。教师另在临时 Bash 中直接给 search 和 count 赋值，接入学生原判断段，核对所有六种组合。此项不执行管道或移动文件。补到的 0 1 表示有匹配但草稿打开失败，按原约定仅右段失败，预期退出 3。两个测试结果分开记录。
