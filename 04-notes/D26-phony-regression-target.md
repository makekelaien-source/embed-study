# D26｜Make动作目标与.PHONY

同主题构建/回归深化，沿用当天300分钟容量，实际分钟另计。已教Make目标/依赖/时间戳/变量/CPPFLAGS/$@，能力表无.PHONY已授证据，首次讲解此机制，不重写旧C核心。检索并读embedded-build-workflow后判断本题是PC Make动作可靠性，不涉及该技能要求的框架检查/迁移，不套用板端矩阵或扫描器。

Make普通目标默认按文件判断存在与依赖新旧；check没有依赖时，如磁盘已有check文件，可能显示up to date而不执行配方。退出0可以表示无需执行，不证明测试实际运行。.PHONY: check将check声明为伪目标，它被请求执行（或作为所需依赖）时不受同名文件存在/时间戳限制，仍运行配方。仅列出的目标变成伪目标，不会自动把其程序文件依赖也变成伪目标。指令本身不生成程序、不运行测试，具体动作在配方。@只隐藏命令回显，不阻止执行；配方行用TAB开始。

教师两个真实Makefile示例保存在03-code_codex/D26-regression-make/normal-demo、phony-demo。四步实际验证：普通目标无check文件输出RUN_CHECK；新增同名check文件后普通目标up to date且不输出；伪目标在有同名文件时首次/再次都输出RUN_CHECK。四次命令exit0、无stderr，验证回执D26-phony-demo-validation.json。示例echo只是观察动作是否执行，不是正式C回归成绩。

理解检查：check是伪目标、依赖的测试exe已最新，运行make check是否一定重新编译exe、是否仍执行check配方？待学生回答，未记掌握。下一步再接入已有真实三种端到端回归，不要求学生重复C函数；目前正式一条命令入口尚未完成。

## 教师纠正：check是自定义目标名，须先讲清

学生指出check也没讲过。教师此前直接用check且将其与.PHONY/实际程序路径混在一起，首次介绍不充分；明确承认，原题与日志保留，不把学生反馈算能力失败。已有文件目标基础不能替代动作目标命名与调用方式讲解。check无Make内置测试含义，是本题人为起名的目标；命令make check只是选择并构建该目标，实际动作来自它的配方。可起别的目标名，但命令须对应目标名。.PHONY是特殊声明，check是被声明的普通名字；TEST_EXE是宏展开后的实际程序路径，二者不同。

教师最小例hello目标/@echo HELLO在named-target-demo/Makefile，GNU Make实际调用hello输出HELLO，exit0/无stderr，D26-named-target-validation.json。随后以命令找目标→处理依赖→执行配方解释调用过程；本题仍由学生写check真实目标，教师未填目标答案。该示例不替代学生三模式/碰撞/失败传播原验收。
