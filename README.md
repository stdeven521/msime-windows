# 小马哥水杉输入法 r8 · 太空工程师 1 兼容版

**[下载 Windows x64 完整安装包](https://github.com/stdeven521/msime-windows/releases/download/v0.11.1-se-r8/Metasequoia-SpaceEngineers-r8-Full-Setup-unsigned.exe)**　[源码分支](https://github.com/stdeven521/msime-windows/tree/space-engineers)　[发布说明与 SHA256](https://github.com/stdeven521/msime-windows/releases/tag/v0.11.1-se-r8)

本版基于[水杉输入法 Windows v0.11.1](https://github.com/metasequoiaime/msime-windows/tree/v0.11.1)，为《太空工程师 1》和有类似中文输入问题的游戏而修改。**目前只有《太空工程师 1》经过游戏实测，其他游戏和《太空工程师 2》尚未测试。**

**本页所在的 develop 保留上游开发代码。** 查阅或构建游戏兼容版请使用 [space-engineers 分支](https://github.com/stdeven521/msime-windows/tree/space-engineers) 或 [含子模块的 r8 源码 ZIP](https://github.com/stdeven521/msime-windows/releases/download/v0.11.1-se-r8/Metasequoia-SpaceEngineers-r8-source.zip)。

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

[游戏兼容技术说明](https://github.com/stdeven521/msime-windows/blob/space-engineers/docs/space-engineers-r7.md) · [完整安装包构建方法](https://github.com/stdeven521/msime-windows/tree/space-engineers/installer/space-engineers) · [上一版本 r7](https://github.com/stdeven521/msime-windows/releases/tag/v0.11.1-se-r7)

---

## 上游原版项目资料

以下是原始水杉项目的介绍、徽章和下载入口，不代表本修改版的发布状态。

# 水杉输入法

[官网](https://msime.app) · [用户文档](https://msime.app/docs/) · [隐私说明](PRIVACY.md) · [代码签名策略 / Code signing policy](docs/code-signing-policy.md) · [English README](README.en.md)

<!-- badges:start -->
[![CI](https://img.shields.io/github/actions/workflow/status/metasequoiaime/MSIME-Windows/ci.yml?branch=develop&label=CI)](https://github.com/metasequoiaime/MSIME-Windows/actions/workflows/ci.yml)
[![CodeQL](https://img.shields.io/github/actions/workflow/status/metasequoiaime/MSIME-Windows/codeql.yml?branch=develop&label=CodeQL)](https://github.com/metasequoiaime/MSIME-Windows/actions/workflows/codeql.yml)
[![Release](https://img.shields.io/github/v/release/metasequoiaime/MSIME-Windows?include_prereleases&label=release)](https://github.com/metasequoiaime/MSIME-Windows/releases)
[![Downloads](https://img.shields.io/github/downloads/metasequoiaime/MSIME-Windows/total?label=downloads)](https://github.com/metasequoiaime/MSIME-Windows/releases)
[![License](https://img.shields.io/github/license/metasequoiaime/MSIME-Windows)](LICENSE)
[![Stars](https://img.shields.io/github/stars/metasequoiaime/MSIME-Windows?style=flat)](https://github.com/metasequoiaime/MSIME-Windows/stargazers)
<!-- badges:end -->

一款开源的自由 Windows 输入法，面向 Windows 10 / Windows 11，采用纯 TSF 方案。

## 下载与安装

- **安装包**：[Releases](https://github.com/metasequoiaime/MSIME-Windows/releases)，或[官网下载页](https://msime.app/download/)
- **安装步骤与常见问题**：[docs/installation.md](docs/installation.md)

安装后用 `Win + 空格` 切换到水杉输入法。如果切换不过去、Server 反复退出或设置窗口一闪即关，多半是缺少 Visual C++ 2015–2022 Redistributable（**x64**），处理办法见安装文档的常见问题。

其他平台：[macOS 与 iOS](https://github.com/metasequoiaime/MSIME-Apple) · [Linux](https://github.com/metasequoiaime/MSIME-Linux)

## 参与贡献

本项目现在及未来都会保持 100% 开源，欢迎提交 PR，也接受借助 AI 完成的 PR，唯一的请求是友善交流。不会写 TSF 或 C++ 也没关系。

Issue 已经逐条核过并按可接手程度打了标签，可以直接筛：

- [good first issue](https://github.com/metasequoiaime/MSIME-Windows/issues?q=is%3Aissue+is%3Aopen+label%3A%22good+first+issue%22)——改动小，根因和修法已经写明
- [no-code](https://github.com/metasequoiaime/MSIME-Windows/issues?q=is%3Aissue+is%3Aopen+label%3Ano-code)——不需要写代码：图标资源、词库条目、文档、调研
- [help wanted](https://github.com/metasequoiaime/MSIME-Windows/issues?q=is%3Aissue+is%3Aopen+label%3A%22help+wanted%22)——根因明确、改动中等
- [needs-design](https://github.com/metasequoiaime/MSIME-Windows/issues?q=is%3Aissue+is%3Aopen+label%3Aneeds-design)——方案未定，先在 Issue 里讨论再动手

写代码、写文档、整理词库、测试 Bug、制作教程，都是非常有价值的开源贡献。可以纯手写，也可以借助 AI；但请认真检查和测试，并注意不要在 PR、Issue、截图或日志中泄露 API Key 等敏感信息。完整的贡献约定见[贡献指南](https://github.com/metasequoiaime/.github/blob/main/CONTRIBUTING.md)。

**要动代码的话，本仓的环境要求、从源码构建、打包和提交前检查全部写在 [CONTRIBUTING.md](CONTRIBUTING.md) 里。**

## 文档

- [功能说明](docs/features.md)：功能简介、各功能的用法与软件截图
- [项目结构](docs/project-structure.md)：目录职责与引擎来源

## 代码签名策略

Free code signing provided by [SignPath.io](https://about.signpath.io/), certificate by [SignPath Foundation](https://signpath.org/).

签名范围、团队角色（Committers / Reviewers / Approvers）、构建与发布流程以及当前状态见 [Code signing policy](docs/code-signing-policy.md)，隐私说明见 [PRIVACY.md](PRIVACY.md)。

## 开源协议

GPL-3.0。

## 参考

### Windows 开源输入法参考

以下是一些 Windows 的开源输入法的参考项目。

- [Microsoft TSF IME Demo](https://github.com/microsoft/Windows-classic-samples/tree/main/Samples/IME/cpp/SampleIME)
- [weasel](https://github.com/rime/weasel)
- [PIME](https://github.com/EasyIME/PIME)
- [WindInput](https://github.com/huanfeng/WindInput)

### 一些其他输入法相关的资源

- 微软双拼方案来源：<https://www.bilibili.com/opus/550351671882601523>

<!-- star-history:start -->
## Star History

<a href="https://star-history.com/#metasequoiaime/MSIME-Windows&Date">
  <img src="https://api.star-history.com/svg?repos=metasequoiaime/MSIME-Windows&type=Date" alt="Star History Chart" width="600">
</a>
<!-- star-history:end -->

## 赞赏支持

如果水杉输入法对您有帮助，欢迎请我吃个烤红薯/烤玉米/烤栗子/烤白果。

<img src="docs/images/sponsor-wechat.jpg" width="300" alt="苏小凡 Channel 的微信赞赏码">
