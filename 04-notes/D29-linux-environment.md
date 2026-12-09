# Linux环境当前状态（2026-12-09）

Ubuntu24.04.5LTS已安装并通过实际运行验证，发行版Ubuntu-24.04、WSL2，安装目录D:/WSL/Ubuntu-24.04。普通用户box（uid1000）已由学生亲自完成首次账户设置，默认进入该用户，家目录/home/box可写。此为D29结束后的教师行政配置，不计学习，不创建D30实际学习记录。

## 已验证

- GCC13.3.0、GNU Make4.3：从Linux读取现有学生源码，严格C11编译并运行18项返回值检查、9轮完整状态检查、14轮模式检查，全部通过，未改学生核心。
- GDB15.1：普通用户启动程序，成功命中key_mode_step断点并读取mode=MODE_MANUAL。
- Python3.12.3：脚本断言通过，venv创建和虚拟环境内pip24.0均通过。
- 普通用户家目录可写，Windows D盘项目可读，Linux中调用Windows cmd.exe验证互操作成功；dpkg --audit无输出。
- 验证脚本整体退出0，标记LINUX_ENVIRONMENT_VERIFIED。摘要D29-linux-validation.json；原始日志与教师脚本位于D:/embedded/wsl-setup/verification。

## 使用入口

PowerShell执行：

```powershell
wsl -d Ubuntu-24.04
```

进入学习目录：

```bash
cd /mnt/d/Apostgraduate/opencode/embed-study/03-code_codex
```

这里验证的是Linux本机x86_64 C开发工具，不把它当STM32交叉工具链或独立授课证据。D29学习册及其离线备份保持原样。

## 已知、未隐藏的WSL提示

WSL3.0.1启动时systemd-binfmt.service有失败记录，初始日志含Read-only file system；上游有同版本报告https://github.com/microsoft/WSL/issues/41783 。实际binfmt挂载rw，WSLInterop/python3.12规则存在，Windows互操作与本次全部开发工具实测正常。未用屏蔽服务、关闭校验或重置failed状态伪造系统全健康；保留D:/embedded/wsl-setup/binfmt-initial-check.log。此项不宣称已修复。

Windows localhost代理在WSL NAT中不能自动镜像，提示仍保留；安装经阿里HTTPS软件源成功，未宣称WSL可以直接使用Windows localhost代理。未更改Windows防火墙或全局代理。

## 安装过程与原始断点（历史）

# D29 Linux 环境核验（教师执行）

2026-12-08日终用户要求由教师负责跑通Linux，不计学生有效学习。已检查本机与已有远端入口，当前尚未跑通。

本机：wsl --status默认版本2；wsl --list --verbose显示没有已安装的发行版。CIM核对Intel i7-14700KF的VirtualizationFirmwareEnabled=True、VMMonitorModeExtensions=True、SLAT=True，因此BIOS虚拟化已开，无需据WSL通用提示要求用户进BIOS。VirtualMachinePlatform和Microsoft-Windows-Subsystem-Linux的InstallState均2（禁用）；HypervisorPresent=False。缺口是Windows组件未启用及未装Linux发行版。

现有远端：按项目已验证SSH配置使用desktop-robot和desktop-robot-wired，两个入口本次均Connection timed out，未进入Linux、未做gcc/Python运行，不声称远端可用。未改SSH密钥、路由或机器人程序。

下一步具体方案：经用户确认允许新增软件后，用管理员权限启用WSL/虚拟机平台并安装Ubuntu，按Windows实际提示安排重启；重启后核对wsl -l -v进入WSL2，完成用户初始化后验证uname、shell路径/权限、gcc与make编译C11短例、python3脚本退出码。本次未启用功能、未安装发行版、未重启、未宣称安装成功。用户提供的全局规则要求“新增软件、MCP服务或账号权限时另行确认”，所以该软件/系统功能变更是明确审批点，不重复请求只读核验授权。

官方步骤：https://learn.microsoft.com/en-us/windows/wsl/install 。课程记录只记环境诊断与实际阻塞，不记学生已学Linux或独立掌握。

## 已授权安装，等待系统重启（2026-12-08T22:31:09+08:00，行政操作，不计学习）

用户确认下载并明确要求安装。找到D:/embedded/downloads/ubuntu-24.04.5-wsl-amd64.wsl，388975696字节，SHA256 bb415d824822c4b878125729af451a5d18fb13d1cf5cbed9a7393ad64ac6039e与官方校验一致。已有WSL3.0.1及内核6.18.40.1-1，无需另下WSL运行时。当前管理员权限已核对。

首次PowerShell7.6.9的Enable-WindowsOptionalFeature接口DismInitialize返回0x80070057，失败记录及原脚本保留D:/embedded/wsl-setup/feature-enable-first-failure.json与enable-features.ps1。未据此声称成功。改用Windows自带DISM原生命令，分别启用Microsoft-Windows-Subsystem-Linux和VirtualMachinePlatform，两次均exit3010（成功且需重启）；随后DISM Get-FeatureInfo和CIM均核对两个组件Enabled/InstallState1。

当前阶段waiting_for_reboot；未自动重启，Ubuntu尚未导入、未运行Linux、未安装gcc/Python工具链。安装状态与日志在D:/embedded/wsl-setup/state.json及该目录，源镜像保留原路径。重启后教师读取状态并运行continue-install.ps1（仅离线语法解析通过，尚未执行），重新校验镜像后以Ubuntu-24.04为名安装到D:/WSL/Ubuntu-24.04，随后验证实际Linux启动和C/Python环境；发现同名发行版/非空安装目录立即保留并检查，禁止注销或覆盖旧实例。重启完成前不记Linux已跑通。

## 2026-12-09 重启后继续安装（行政工作）

已核对Windows于2026-12-09重启，HypervisorPresent=True，WSL状态正常。镜像再次校验后安装Ubuntu-24.04到D:/WSL/Ubuntu-24.04，wsl --list --verbose确认版本2；显式root实际启动，uname为Linux6.18.40.1-microsoft-standard-WSL2、发行版Ubuntu24.04.5LTS。

配置软件源时，清华APT返回403并失败exit100，保留configure-tools-tuna-failure.log及原脚本，未关闭签名校验。Linux内实测阿里、中科大和官方源InRelease均HTTP200，已改阿里HTTPS源，保留原Signed-By与官方源备份。APT索引更新成功；工具链正在下载约90.3MB，最近缓存约58.9MB。原Windows监督脚本等待360秒超时，但原wsl.exe PID39640、Linux apt-get仍运行并继续写日志，不能重复启动第二个APT。以日志末尾LINUX_TOOLCHAIN_INSTALL_OK、进程状态和后续实测为准，不把监督超时当安装完成或软件已失败。

仍待首次普通账户设置：镜像/etc/wsl-distribution.conf配置OOBE命令/usr/lib/wsl/wsl-setup、defaultUid1000，getent1000目前无用户。用户可在自己PowerShell执行wsl -d Ubuntu-24.04并按提示创建用户名密码，密码不发聊天。教师随后核对账户及既有安装进程，再运行D:/embedded/wsl-setup/verification/verify.sh（已准备、未运行）验证真实Linux GCC/Make的原C验收、GDB断点、Python和venv。当前不能宣称C/Python环境全验通过，不晋升D30或计学生学时。
