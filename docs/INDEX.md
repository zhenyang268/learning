# docs/INDEX.md — 文档总索引（唯一文档地图）

> **读者**：人 + agent。
> **这是全仓唯一维护「哪个文档是什么类型、给谁看、什么时候改」的地方。**
> `AGENTS.md` §一 只留入口指针，不再重复维护逐文件表。

---

## 0. 三个入口，三十秒分流

| 你是谁 / 要干什么 | 先读 |
|---|---|
| **人**，第一次看这个仓 | `README.md` |
| **agent**，新会话开场 | `AGENTS.md` →（换工具 / 换机器时才）`docs/context/agent-context.md` |
| **任何人**，要找某个具体文档 | 本文件 §1 |

---

## 1. 按作用找文件（两轴表）

**轴一 = 作用**（这份文档服务哪件事）；**轴二 = 维护纪律**（决定腐化速度与更新触发）。
主仓只做 graphics 工程，所以作用只有四种：**写对 / 对标岗位 / 上报进度 / 记录历史**。
数学学习内容与整体规划不在本仓（内容在 `learning-web`，方法在 `notebook/LEARNING.md`，规划在 `learning-todo`）。

| 作用 | 文件 | 主要读者 | 维护纪律 |
|---|---|---|---|
| **导航**<br>Index | `README.md`、本文件 | 人 | 稳定。仓库职责或目录关系变了才改 |
| **Agent 契约**<br>CONTRIBUTING + Style Guide | `AGENTS.md`<br>`CONTRIBUTING.md` | agent（前者）<br>人 + agent（后者） | 稳定。按 `CONTRIBUTING.md` §4 的触发条件维护 |
| **写对：开发准则**<br>Standard（开发计划 + 验证计划） | `docs/standard/README.md`<br>`docs/standard/01-numerics.md`<br>`docs/standard/02-redlines.md`<br>`docs/standard/03-test-standard.md`<br>`docs/standard/04-test-writing.md`<br>`docs/standard/05-traceability.md` | 人 + agent | 稳定。**不加第六份**，新内容先问归 01–05 哪一章 |
| **写对：设计契约**<br>SAD-lite | [数学库设计](design/README.md) · [设计初衷与取舍](design/origin.md) · [场景计算过程](design/scenarios.md) · [结果交换与展示](design/ue5-pipeline.md) | 人 + agent | 稳定。数学职责、计算依赖或交换语义变化时改对应说明 |
| **写对：工程参考**<br>Handbook / Spec | `docs/reference/math-to-code.md`（含 §3.1 四类验证范式）<br>`docs/reference/method-selection.md`（选型 + ADR 模板）<br>`docs/reference/closure-spec.md`（闭环缺口的验收规格） | 人 + agent | 稳定。**只写「是什么」**，禁写进度与时间 |
| **写对：排障**<br>Runbook | `docs/runbook/env-git.md`<br>`docs/runbook/pitfalls.md` | 人 + agent | **追加为主**。踩到新坑就加一条，不改旧条目 |
| **对标岗位**<br>Scope / Requirements | `docs/career/roles.md`（岗位 → 载体 / 缺口）<br>`docs/career/market-sample.md`（岗位样本与统计口径）<br>`docs/career/interview.md`（做出来怎么讲） | 人 | 稳定。岗位要求变了才改 |
| **上报进度**<br>Roadmap / STATUS | `NOW.md`（滚动）<br>`docs/status/progress.md`<br>`docs/status/readiness.md`<br>`docs/status/doc-register.md` | 人 + agent（进度检查） | 实测进度随结论更新，目标按用户决定调整。就绪判据与查询方法按规则变化维护 |
| **历史**<br>Changelog / Postmortem | `CHANGELOG.md`<br>`docs/logs/<YYYY-MM>.md`（**2026-10-31 起一行制**）<br>`docs/logs/dev-progress-status-2026-10-15.md` | 人 | **append-only，最新在上，不改旧条目** |
| **Onboarding**<br>Context pack | `docs/context/agent-context.md` | agent（换工具 / 换机器） | 稳定。**工具接入 + 真源地图**；用户画像与讲解标准在云端 `learning`（不在 git） |
| **合规**<br>NOTICE | `THIRD_PARTY.md`（GPL-3.0-or-later；vendored 清单 + 禁入清单）、`LICENSE` | 人 + agent | 加依赖时更新；引第三方前先查许可 |
| **文档治理** | `docs/runbook/doc-checkup.md` | 人 + agent | 低频。大改文档后或触犯某条才跑 |
| **兄弟仓（不属本仓）** | `notebook/`、`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-408/`、`learning-benchmark/` | 人 | 各自仓内维护；**只能用绝对路径访问** |

---

## 2. 按任务找入口

| 你在干什么 | 先读 | 再读 |
|---|---|---|
| **定架构 / 引第三方库 / 定管线** | `docs/standard/02-redlines.md` **§0.0 基准 + §0.1 已定决策 A1–A9** | `01-numerics.md` 的依赖政策 |
| 新公式缺什么、扩展哪个文件 | [按场景找文件](reference/math-to-code.md#6-从场景定位文件) | [模块目录](../README.md#目录关系) → 头文件契约 |
| 写 / 改 `src/` | `docs/standard/01-numerics.md` | `02-redlines.md`（红线）+ `05-traceability.md`（如何找到测试证据） |
| 写 / 改测试 | `docs/standard/03-test-standard.md` | `04-test-writing.md`（写法与工具） |
| 判断「这块测够了没有」 | `05-traceability.md` | `03-test-standard.md` §3（三类未解释行） |
| 判据红了，怀疑阈值 | `04-test-writing.md` §5.4 | `03-test-standard.md` §1（误差预算） |
| 交付 / 收口前 | `03-test-standard.md` §4 门禁 G1–G8 | 同章 §8 一页检查表 |
| 想知道某条规矩的**来历** | `02-redlines.md` | `docs/runbook/pitfalls.md` |
| 想知道设计的初衷、取舍理由与未定项 | `docs/design/origin.md` | `docs/design/README.md` |
| 从公式走到数据、求解和独立对照 | [四个案例](design/scenarios.md) | [九个主题](design/README.md) |
| **现在做什么** | `NOW.md` | `docs/status/progress.md` §0 |
| 目标岗位要求什么、本仓缺什么 | `docs/career/roles.md` | `docs/status/progress.md` |
| 什么算「做到了」 | `docs/status/readiness.md` | `docs/status/progress.md` |
| 做出来怎么讲 / 面试会被问什么 | `docs/career/interview.md` | `docs/reference/method-selection.md` |
| git 出问题 / 要跑危险命令 | `docs/runbook/env-git.md` §三 | — |
| 换工具 / 换机器（新会话不必） | `docs/context/agent-context.md` | — |
| 大改文档之后 | `docs/runbook/doc-checkup.md` | 本文件 §1 |
| 找人读得懂的项目说明 | `README.md` | `docs/reference/math-to-code.md` |

---

## 3. 维护触发

**纪律的真源在 `AGENTS.md` §一「文档四类」**（写对 / 对标岗位 / 上报进度 / 历史，
各自的允许内容与禁止事项）。本节**不重复**，按 [贡献流程 §4](../CONTRIBUTING.md) 判断哪些事实变了：

- **主仓边界**：不承载数学学习与整体规划（内容 → `learning-web`，方法 → `notebook/LEARNING.md`，规划 → `learning-todo`）。
  对它们的引用只写仓名，**不写绝对路径**，也不要求主仓文档能跳转过去。
- **改名或增删文件** → 改本文件 §1；**不改 `docs/logs/` 里的旧路径**（那是当时的真实状态）。
- **迁移 / 重组** → 搬家用一个提交（`git mv`），改内容用另一个提交；两者混在一起历史不可读。

---

## 4. 一条事实只在一个文件里定义

**文件分工查 [README 目录](../README.md#目录关系)，具体契约查 `graphics/src/` 头文件，逐项测试证据查 `graphics/demo/` 与构建注册。** 文档只负责跨文件规则、场景依据和可复核事实。

| 事实 | 唯一位置 |
|---|---|
| 数学对象的表示、组合与兼容条件 | [数学库设计](design/README.md) |
| 设计动机和候选取舍 | [设计初衷](design/origin.md) |
| 案例的中间量、调用关系与重算条件 | [场景计算过程](design/scenarios.md) |
| 物理数据交换与展示边界 | [交换管线](design/ue5-pipeline.md) |
| `D` 编号、容差分级、异常类型、布局与形状、**傅里叶符号约定（D20）**、**数学符号书写载体（§12）** | `docs/standard/01-numerics.md` |
| 设计红线、判据五条的来历、`V*` 旧编号对照 | `docs/standard/02-redlines.md` |
| 算法、场景组合和判据的归属 | `docs/standard/02-redlines.md` §0.2 |
| 误差分析规程、覆盖率规程、门禁 G1–G8、注入规程、反模式、工业对标 | `docs/standard/03-test-standard.md` |
| 目录规范、三层分工、判据边界表**格式**、gtest **写法**、排障顺序 | `docs/standard/04-test-writing.md` |
| 追溯规则、证据分类与缺口处理 | `docs/standard/05-traceability.md` |
| 踩坑案例集（参考，**不是标准**） | `docs/runbook/pitfalls.md` |
| 数学判据（看懂线、边界、教材坑） | `notebook/LEARNING.md`（**外仓，主仓不承载**） |
| 数学对象 → 代码形态（离散化、截断误差分界、场景定位文件 §6） | `docs/reference/math-to-code.md` |
| 不同离散方法的复用边界 | `docs/reference/math-to-code.md` §1.2 |
| 判据四类范式（精确恒等式 / 收敛阶 / 物理不变量 / 解析基准） | `docs/reference/math-to-code.md` §3.1 |
| 方程/矩阵性质 → 离散与求解器选型、ADR 模板 | `docs/reference/method-selection.md` |
| 场景验收、独立参考与跨模块判据 | `docs/reference/closure-spec.md` |
| 岗位要求 → 本仓证据类型 | `docs/career/roles.md` |
| 岗位抽样的市场事实（目标样本与排除项分列） | `docs/career/market-sample.md` |
| 面试问法与工作边界 | `docs/career/interview.md` |
| git remote 口径、危险操作禁令 | `docs/runbook/env-git.md` |
| 本期接下来做什么（**唯一**） | `NOW.md` |
| 长期版本先后 / 候选扩展 / 深浅 | `learning-todo` 仓 `version.md`（外仓，跨仓规划） |
| 现在大致在哪（不含下一步） | `docs/status/progress.md` §0 |
| 什么算做到了（工程就绪） | `docs/status/readiness.md` |
| 数学学习进度（外仓） | `learning-todo` 仓 `math-log.md` / `notebook/math/question-bank.md` |
| 哪天做过什么 | `docs/logs/<YYYY-MM>.md` |

> **本文件只记「哪个文件是什么」，不复制任何事实。** 看到本文件里有具体数字或结论，就是写错了。

---

## 5. 冲突时谁说了算

**02 §0 红线 > 01 数值契约 > 03 测试标准 > 04 / 05 的格式与登记 > 状态台账 > 日志。**

一句话记法：**红线说「不许」，契约说「必须」，标准说「够不够」，格式说「怎么写」，台账说「到哪了」。**
