# docs/context/agent-context.md — 工具接入与真源地图

> **用途**：仓库被 clone 到新机器、或换一个 agent 工具时，从这里接。
>
> **用户画像、协作方式、讲解标准、本机坑不在这里** —— 它们在云端文档 `learning`（腾讯文档，六节完整包），
> 真源是本机 `~/.workbuddy/user-*/MEMORY.md` 与 `notebook/LEARNING.md`。本文不复制它们的正文。
>
> **本文只放 git 里才有的两样**：两个工具怎么接、真源在哪。
> 若仓库公开：本文只含路径索引（`~/.codebuddy/`、`~/.workbuddy/`），不含凭据与个人信息。

---

## 1. 换工具：项目级共用，用户级不共用

| 层 | 路径 | 对方读吗 |
|---|---|---|
| 用户级身份 | `~/.workbuddy/user-*-personal/{SOUL,IDENTITY,USER,MEMORY}.md` | CodeBuddy **不读** |
| 项目级记忆 | `<repo>/.workbuddy/memory/` | CodeBuddy **不读** |
| 项目入口 | `<repo>/AGENTS.md` | CodeBuddy **读**（无 `CODEBUDDY.md` 时全文加载） |

CodeBuddy 的用户级落点是 `~/.codebuddy/CODEBUDDY.md`（官方 6 级加载链第 1 级）。
**改身份 / 规则改那个文件，不改本文。**

加载链：`~/.codebuddy/CODEBUDDY.md` → `~/.codebuddy/rules/*.md` →
`CODEBUDDY.md`（项目级，向上递归）→ `.codebuddy/rules/*.md` → `CODEBUDDY.local.md` →
子目录 `CODEBUDDY.md`。

> **硬警告：仓库根不要新建 `CODEBUDDY.md`。** 它存在时 `AGENTS.md` 被静默忽略。
> 要改项目规约，只改 `AGENTS.md`。

## 2. 改盘不即时生效

会话里注入的是**启动时快照**：磁盘已改，会话内仍是旧版。
⇒ 改完规则：IDE 新建会话；CLI 增删规则文件需重启进程。

## 3. 换到读不到本地文件的环境

用云端文档 `learning`，六节：§1 七仓地址（**重建仓库先按它 clone**）｜§2 协作方式｜§3 表达格式｜
§4 讲解标准（五条硬约束、判档、问题路由、六问、反模式）｜§5 本机坑｜§6 边界。

只有「本机路径」相关的内容需要真的能访问本机；其余照读即可。

## 4. 新环境的阅读入口

先读[协作规约](../../AGENTS.md)，按任务选择文档。人读的项目入口、运行步骤和独立仓库地址见[主仓首页](../../README.md)。需要核对文件职责时查[文档索引](../INDEX.md) §1 和 §4。

## 5. 独立仓库的分工

学习方法见 `notebook/LEARNING.md`。数学与工程的软上限、长期版本和能力覆盖由 `learning-todo` 维护，入口见[仓库职责](../../README.md#仓库职责)。本期目标和实测结果仍分别查 [NOW.md](../../NOW.md) 与[工程进度](../status/progress.md)。
