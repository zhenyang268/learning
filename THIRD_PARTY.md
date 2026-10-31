# THIRD_PARTY.md — 第三方组件与许可

> 本仓自身代码许可见根 `LICENSE`（**GPL-3.0-or-later**）。
> 下表列出**随仓分发**的第三方代码。所有条目均为 **GPL-3.0 兼容**许可。
> 引入新依赖前：查一次许可，确认兼容，再登记到本表。

## 随仓分发（vendored）

| 组件 | 位置 | 版本/来源 | 许可 | 备注 |
|---|---|---|---|---|
| Dear ImGui | `graphics/third_party/imgui/` | github.com/ocornut/imgui（见目录内提交） | **MIT**（`LICENSE.txt`） | 仅 GUI 演示用 |
| GoogleTest | `graphics/third_party/googletest/` | github.com/google/googletest（pin 于 `graphics/deps.manifest`） | **BSD-3-Clause**（`LICENSE`） | **仅测试侧**，不进 `src/` |

## 计划使用（尚未 vendor）

| 组件 | 许可 | 用在哪 | 注意 |
|---|---|---|---|
| VTK | **BSD-3-Clause** | `viz`（Python 绑定，资产烘焙） | 只允许出现在 `viz`；不进 `graphics/src` |
| ParaView | **BSD-3-Clause** | 开发期检视（外部程序） | 不随仓分发 |

## 禁入清单（许可不兼容）

| 组件 | 原因 |
|---|---|
| 任何 **GPL/AGPL 库** | 本仓已是 GPL-3.0，但**不得链进 UE**（Epic EULA 冲突）；且会收窄双许可空间 |
| Qt（**PyQt** 是 GPL/商业） | 需要 Qt 时用 **PySide6（LGPL）** |
| 未经确认许可的示例代码片段 | 抄 GPL 项目/Stack Overflow 会把传染带进来 |

## 抄代码纪律

1. 只从 **BSD / MIT / Apache-2.0** 源取（VTK 官方示例是 BSD，安全）。
2. 抄来的片段留 **URL + 许可** 一行注释。
3. 不确定许可就不抄，自己写。
