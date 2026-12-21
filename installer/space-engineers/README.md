# 小马哥水杉输入法 r8 · 太空工程师 1 兼容版

**[下载 Windows x64 完整安装包](https://github.com/stdeven521/msime-windows/releases/download/v0.11.1-se-r8/Metasequoia-SpaceEngineers-r8-Full-Setup-unsigned.exe)**　[源码分支](https://github.com/stdeven521/msime-windows/tree/space-engineers)　[发布说明与 SHA256](https://github.com/stdeven521/msime-windows/releases/tag/v0.11.1-se-r8)

本版基于[水杉输入法 Windows v0.11.1](https://github.com/metasequoiaime/msime-windows/tree/v0.11.1)，为《太空工程师 1》和有类似中文输入问题的游戏而修改。**目前只有《太空工程师 1》经过游戏实测，其他游戏和《太空工程师 2》尚未测试。**

## r8 新增全拼固定首选词

打开 **水杉设置 → 输入**，选择中文和全拼。页面最上方的 **固定首选词** 默认使用「智能 ABC 常用字」。也可以切换到「自定义常用字」或「关闭」。展开箭头即可修改，回车或移开焦点保存，单项留空恢复词库排序。

| 输入 | d | y | yi | i | h | m | n | x | zh | sh | ch |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 第一候选 | 的 | 有 | 一 | 一 | 和 | 没 | 年 | 小 | 这 | 上 | 出 |

只对完整匹配的小写编码置顶。输入 `y` 显示「有」，继续输入 `yi` 则显示「一」，再继续输入 `ying` 会按正常拼音查词。按空格选中第一项。常用字参考[智能 ABC 单键表](https://www.ecsponline.com/yz/B73232A7A27294A2A82E6133D054B84F6000.pdf#page=19)，另外加入了 `yi → 一`。

## 安装和恢复

1. 保存工作，结束正在输入的内容并退出游戏。双击完整 EXE，确认 Windows 管理员提示。首次安装请完成内置的官方 v0.11.1 向导，随后自动应用游戏修复和首选词更新。
2. 已装对应版本的用户可以直接运行。程序会核对文件并备份原版服务和设置程序，更新时水杉短暂停止。请重启需要输入中文的应用。若游戏内无法选择水杉，请在设置中启用游戏兼容名称「拼音输入法」，完全重启游戏。
3. 只想恢复默认排序可关闭「固定首选词」。恢复官方程序请给同一个安装包加 `/rollback` 参数，保留用户词库。卸载前请先回滚。

**非官方、未签名测试版。** 内置官方安装器保留原签名，外层 EXE、兼容 DLL、服务和设置程序均未签名，管理员窗口输入可能受限。保留原项目 GPL-3.0 许可。

r8 沿用 r7 的游戏 DLL。在 Windows 11、Steam《太空工程师 1》01_210_014、DX11 窗口模式下，r7 已验证中文组合、候选、英文、空格、聊天关闭后移动和窗口切换。r8 已通过三组自动测试，含 751 项服务端测试。尚未在干净系统完整走完安装向导或在游戏里复测 r8。

## 重新打包

在 x64 Native Tools Command Prompt for VS 2022 中，进入本目录。使用仓库构建说明编译 x64 Release 的 Server 和 Settings。运行以下命令，传入官方 v0.11.1 安装器、已验证的 r7 DLL 和包含两个新程序的 Release 目录。

```bat
build.cmd "D:\build\MetasequoiaIME_Setup_v0.11.1.exe" "D:\build\MetasequoiaImeTsf.dll" "D:\build\bin\Release"
```

原版安装器可从上游 v0.11.1 发布页取得，r7 DLL 见本仓库 r7 发布页的 x64 包。脚本核对这两个文件的固定 SHA256 并生成两个新程序的校验文件。输出在 staging 目录。若重新编译游戏 DLL，需要重新核验版本、更新对应哈希并重新测试。用 `/extract "新目录的绝对路径"` 可在不安装的情况下解包检查。
