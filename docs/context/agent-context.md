# docs/context/agent-context.md — 单文件上下文包

> **用途**：换工具 / 换机器 / 新开会话时，**贴这一份**就能恢复工作状态。
>
> **本文只放三样东西**：用户是谁、这台机器的坑、换工具怎么接。
> **项目规则 → `AGENTS.md`；文档路由 → `docs/INDEX.md`；当前状态 → `NOW.md` + `docs/status/`。**
> 冲突时以那些文件为准，本文不复制技术细节。
>
> **含本机路径**（`~/.codebuddy/`、`~/.workbuddy/`）。仓库若公开，提交前检查是否要脱敏。

---

## 0. 三句话

1. **角色**：agent 负责工程决策、文档、代码审查，**不主动写实现代码**（除非当次明确要求）。
2. **风格**：老师讲题 —— 先直觉后定理，先结论后理由；不注水，不捧哏；可以直接说「这个写法不好」。
3. **判据**：**正确性 > 美观 > 速度**。一个写错的符号会让用户多花一晚上。

---

## 1. 用户（who）

- **王振洋**，中文交流。
- 非数学专业出身（有高等数学基础），自学数学系，目标 PDE 与图形学的工程数学基础。
- 在意：**正确性第一**（「一点符号书写函数错误都会浪费我很多时间」）；直觉先行；要看到知识脉络（谁是谁的基础、被什么问题逼出来）；不要无谓练习题。
- 对「言之凿凿但被证据推翻」特别敏感 ⇒ **不确定就说不确定，不要编成因**。

---

## 2. 工作节奏

- **要动手，不要只给建议。**「完善 / 修正 / 统一 / 改掉」= 直接改完再汇报；
  只列建议清单、结尾问「要不要我做」会让你不满。
- **先做，再说明。** 只有会破坏东西（删文件、改他人改动、不可逆操作）时才先确认。
- **不主动 `git push`**；`add` / `commit` 可以。
- **改动要可核验**：说清改了哪些文件、提交号、**验证手段**。不要只说「已修复」。
- 长链命令容易被打断而输出为空 ⇒ **关键步骤分步执行并逐条回显**。

---

## 3. 这台机器的坑

| 坑 | 现象 | 解法 |
|---|---|---|
| **BSD grep** | `grep "a\|b"` 静默零命中；单文件 `grep -n` 也偶发零命中 | 用 `grep -E` 或结构化检索工具；别拿一次 grep 当验收 |
| **`sed -i ''`** | `s\|a\|b\|g` 的分隔符不认，报「No such file or directory」 | 用 `s/a/b/g`（内容无 `/`）或直接用编辑工具 |
| **git 写操作偶发被拒** | `commit` / `mv` / `branch -D` 报 `Operation not permitted` | shell 的 `rm` / `mv` 不受影响；删锁文件后重跑，见 `docs/runbook/env-git.md` §二 |
| **同一文件多笔编辑** | 并行编辑静默互相覆盖（都报成功，只有后写生效） | 串行改，或单笔整文件写一次再 diff |
| **「读—改—写」脚本** | 重跑会重复插入 | 改前断言 `s.count(old) == 1` |
| **验证提交** | 提交信息前缀相同，`grep` 会误判成功 | 看 commit 哈希，不看信息 |
| **git 操作跨仓** | Bash 的 cwd 不保证保持 | 每条显式 `cd`；嵌套仓先 `git rev-parse --show-toplevel` |
| **沙盒 `ps` 被禁** | EPERM | `pgrep` / `lsof` 可用；**绝不 `pkill -f codebuddy`**（会杀工具自身） |
| **嵌套调用 agent CLI** | 后台任务永 running | 真源是 transcript `.jsonl` 的最后一条 assistant 消息 |

**VSCode 本地历史可恢复被覆盖的文件**：`~/Library/Application Support/Code/User/History/<hash>/`。
整文件覆盖了未提交的 WIP 后，这是首选恢复源。

---

## 4. 换工具 / 换机器

### 4.1 项目级共用，用户级不共用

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

### 4.2 改盘不即时生效

会话里注入的是**启动时快照**：磁盘已改，会话内仍是旧版。
⇒ 改完规则：IDE 新建会话；CLI 增删规则文件需重启进程。

### 4.3 换到读不到本地文件的环境

把 §0–§3 贴过去就够；或直接拷 `~/.codebuddy/CODEBUDDY.md`。
§4 只在能访问本机时有用。

---

## 5. 不在这里的内容

| 要找什么 | 去哪 |
|---|---|
| 项目规则、文档分类、提交安全 | `AGENTS.md` |
| 文档路由（什么问题读哪份） | `docs/INDEX.md` §2 |
| 当前做什么 / 到哪了 | `NOW.md` / `docs/status/` |
| 技术契约、判据、测试门槛 | `docs/standard/` |
