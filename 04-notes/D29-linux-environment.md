# D29 Linux 环境核验（教师执行）

2026-12-08日终用户要求由教师负责跑通Linux，不计学生有效学习。已检查本机与已有远端入口，当前尚未跑通。

本机：wsl --status默认版本2；wsl --list --verbose显示没有已安装的发行版。CIM核对Intel i7-14700KF的VirtualizationFirmwareEnabled=True、VMMonitorModeExtensions=True、SLAT=True，因此BIOS虚拟化已开，无需据WSL通用提示要求用户进BIOS。VirtualMachinePlatform和Microsoft-Windows-Subsystem-Linux的InstallState均2（禁用）；HypervisorPresent=False。缺口是Windows组件未启用及未装Linux发行版。

现有远端：按项目已验证SSH配置使用desktop-robot和desktop-robot-wired，两个入口本次均Connection timed out，未进入Linux、未做gcc/Python运行，不声称远端可用。未改SSH密钥、路由或机器人程序。

下一步具体方案：经用户确认允许新增软件后，用管理员权限启用WSL/虚拟机平台并安装Ubuntu，按Windows实际提示安排重启；重启后核对wsl -l -v进入WSL2，完成用户初始化后验证uname、shell路径/权限、gcc与make编译C11短例、python3脚本退出码。本次未启用功能、未安装发行版、未重启、未宣称安装成功。用户提供的全局规则要求“新增软件、MCP服务或账号权限时另行确认”，所以该软件/系统功能变更是明确审批点，不重复请求只读核验授权。

官方步骤：https://learn.microsoft.com/en-us/windows/wsl/install 。课程记录只记环境诊断与实际阻塞，不记学生已学Linux或独立掌握。
