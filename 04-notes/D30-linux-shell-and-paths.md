# D30 Linux首课：终端、shell与路径

用户于2026-12-09要求转学Linux。本块接语言/工具计划L7：环境、shell、路径与权限，随后依序接L8文件目录、重定向与管道。Linux连续成块，本日不再返回C新题。原C参数设计/选例和短复盘待下次接续，预算保留；未结束D30。

先准备45分钟有效内容：终端/shell与进入Ubuntu10分钟，pwd/绝对及相对路径15分钟，cd/ls实际导航20分钟。休息另计，实际按采样记录，不将教师安装或等待算学生学习。后续按当日未用300分钟余额滚动，不把45分钟写成已学。

## 环境与证据

已有Ubuntu-24.04/WSL2，普通用户box。教师本次实际用wsl -d Ubuntu-24.04 -- bash --noprofile --norc -c执行只读检查：id -un输出box；pwd输出/mnt/d/Apostgraduate/opencode/embed-study；HOME=/home/box；SHELL=/bin/bash；学习目录存在。命令exit0。WSL NAT localhost代理警告仍存在，Windows stderr编码显示异常，不作为启动失败/已修复。此为教师环境检查，不是学生能力。

Codex工具open_in_codex terminal返回queued，read_thread_terminal返回No app terminal session is attached to this thread yet；不宣称用户终端已打开。通过学生自己的PowerShell进入已安装Ubuntu并回传结果完成首项互动，不要求额外安装。

## 首讲正文

终端是显示输入/输出的交互界面；shell是读取、解释并执行命令的程序。本环境shell为Bash。Windows PowerShell和Linux Bash是不同shell，本单元先用PowerShell命令wsl -d Ubuntu-24.04进入Ubuntu的交互shell，保持该会话再执行Linux命令。

pwd（print working directory）无参数时打印当前工作目录的绝对路径，不创建/修改文件，也不移动目录；执行完返回命令行。示例输出/mnt/d/Apostgraduate/opencode/embed-study表示当前位于项目目录。工作目录是终端内shell当前所处位置，不自动等于脚本所在位置。

Linux绝对路径从/开始，用/分隔目录；/home/box为用户家目录，当前环境/mnt/d为Windows D盘挂载位置；进入WSL时通常继承启动位置，因此不预设学生pwd一定是/home/box。后续再讲cd、ls、~、.、..，尚未讲的命令不作为首问必需条件。

## 当前首项实践

学生在PowerShell执行wsl -d Ubuntu-24.04，进入后执行pwd，将结果发回。此时不安排学生编程，不需要新核心代码空白文件。学生实际输出待收，不记独立导航通过。

## 实际进展与下一步

学生本人执行入口与pwd，输出/mnt/c/Users/Admin，符合从PowerShell C:/Users/Admin继承位置的机制。代理警告保留，本地命令已成功。

cd（change directory）后跟目录路径，改变当前shell工作目录；例如cd /mnt/d/Apostgraduate/opencode/embed-study/03-code_codex。成功通常不打印文字，pwd用于确认；目标不存在/不是目录/无访问权限时报错，不应把错误当已进入。

ls（list）不带参数列出当前目录的非隐藏文件和子目录名称；不改变位置，不展示文件正文，不默认递归。先cd再pwd确认，然后ls查看。目标是学生回传新pwd及一个真实条目，不需要完整清单。

学生先误输cs/mnt/...，随后正确cd并pwd确认；两次数字1s报command not found，经字母l/数字1纠正后本人ls成功，清单含study-books及今日代码。

## 相对路径与上一级

绝对路径从/开始；相对路径不从/开始，以当前工作目录为起点。例当前03-code_codex，cd study-books进入子目录；cd ..返回父目录03-code_codex。..可作为路径的一部分，用于先走到上一级再找其子项。目录树中02-logs和03-code_codex并列，study-books在后者内部。相对路径起点改变时，其指向也可能改变。

教师独立WSL会话验证上述往返pwd，exit0；学生练习仅用相对路径从03-code_codex进入02-logs，实际输出待收。学生会话不因教师另起WSL核验而自动移动。


## 读取文件与命令选项

学生本人分步相对路径抵达02-logs，pwd/ls证据正确；中间cmd不存在，不影响位置。

head -n 5 D30-2026-12-09.md读取文件前5行；head命令、-n选项、5选项值、目标文件路径用空格分开。空行计行，文件不足5行则到末尾结束；不改文件、不移动目录、不执行文件内容，无-n默认10行。教师实测exit0；学生输出待收。先用这条命令认识选项与参数，后续再接权限与文件操作，不冒充L8整单元完成。


## head实测与权限入门

学生亲自运行head -n 5与不带-n的head，分别看到5/10行，本次对照正确。

ls -ld /home/box：-l长格式，-d查看目录本身属性；不移动当前目录、不修改权限。教师实际输出drwxr-x--- 3 box box 4096 Dec 9 11:40 /home/box。首字符d是目录，接着每3位一组：rwx所有者、r-x所属组、---其他用户。目录r列名字，x进入/沿目录访问路径，w修改目录条目（一般需同时有x）。其余列为链接数、所有者、组、大小、修改时间、路径；目录大小不代表其全部内容占用。当前用户box，也是/home/box所有者。学生观察/解释待收。


## 普通文件与目录的rwx

学生正确判断/home/box的其他普通用户无法进入，实际ls -ld操作未回传。普通文件首字符-，r读正文、w改正文、x执行；目录首字符d，r列名字、w改目录条目（通常需x）、x进入/穿过目录。读取普通文件正文不要求该文件有x，仍需沿途目录可访问。head运行的是head程序，不是输入文件。

实际例/etc/hostname权限-rw-r--r--、root/root，教师head -n 1读到ZBX13327195027，exit0。box有读取权限，学生实际操作待收，不修改系统文件。
