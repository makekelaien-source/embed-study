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
