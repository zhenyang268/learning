# docs/INDEX.md — 文档总索引（唯一文档地图）

> **这是全仓唯一维护「哪个文档是什么类型、给谁看、什么时候改」的地方。**
> `AGENTS.md` §一 只留入口指针，不再重复维护逐文件表。
> **最后更新**：2026-10-31 ｜ 结构对应当日的目录重组（见 §6 迁移沿革）

---

## 0. 三个入口，三十秒分流

| 你是谁 / 要干什么 | 先读 |
|---|---|
| **人**，第一次看这个仓 | `README.md` |
| **agent**，新会话开场 | `AGENTS.md` →（需要时）`docs/context/agent-context.md` |
| **任何人**，要找某个具体文档 | 本文件 §1 |

---

## 1. 按类型找文件（两轴表）

**轴一 = 工业文件类型**（决定放哪、谁读）；**轴二 = 维护纪律**（决定腐化速度与更新触发）。
两轴都要看：同类型的两份文档，维护纪律可能完全不同。

| 工业类型（对标） | 文件 | 主要读者 | 维护纪律 |
|---|---|---|---|
| **Index / 入口**<br>README | `README.md` | 人 | 稳定。仓库职责或目录关系变了才改 |
| **Agent 契约**<br>CONTRIBUTING + Style Guide | `AGENTS.md`<br>`CONTRIBUTING.md` | agent（前者）<br>人 + agent（后者） | 稳定。改动要同步三处（见 §5） |
| **Standard / 规约手册**<br>开发计划 + 验证计划（ISO/IEC/IEEE 12207 + 29119） | `docs/standard/README.md`<br>`docs/standard/01-numerics.md`<br>`docs/standard/02-redlines.md`<br>`docs/standard/03-test-standard.md`<br>`docs/standard/04-test-writing.md`<br>`docs/standard/05-traceability.md` | 人 + agent | 稳定。**不加第六份**，新内容先问归 01–05 哪一章 |
| **Onboarding / Context pack** | `docs/context/agent-context.md` | agent（换工具 / 换机器） | 稳定。**只聚合跨会话必需项，不复制技术细节** |
| **Compliance / 合规**<br>NOTICE, third-party licenses | `THIRD_PARTY.md`（许可 GPL-3.0-or-later；vendored 清单 + 禁入清单 + 抄代码纪律）、根 `LICENSE` | 人 + agent | 加依赖时更新；引第三方前先查许可 |
| **Design / 设计说明**<br>SAD-lite, design doc | `docs/design/ue5-pipeline.md`（**v0.1 定稿**：C++ 输出契约 + UE5/VTK 落地；**接口前置，不占主线优先级**） | 人 + agent | 稳定。改 `kind`/meta 字段要同步 `NOW.md` 与日志；落地里程碑不阻塞主线 |
| **Reference / 查阅表**<br>Handbook, API reference | `docs/reference/math-criteria.md`（**数学判据与边界，不含路线**）<br>`docs/reference/math-to-code.md`<br>`docs/reference/capability-coverage.md`（**四层 `S`/`E`/`W`/`IF` 覆盖矩阵 + 完整性与缺口**；不写顺序）<br>`docs/reference/baseline-levels.md`<br>`docs/reference/interview-map.md`<br>`docs/reference/eng-competency.md`<br>`docs/reference/learning.md`（**Handbook：数学习题库，笔记类**，不参与判据/门禁纪律）<br>`graphics/demo/pyapps/tensor-convention.md` | 人 | 稳定。**只写「是什么」**，禁写进度与时间 |
| **Runbook / 排障**<br>RUNBOOK, TROUBLESHOOTING | `docs/runbook/env-git.md`<br>`docs/runbook/pitfalls.md`<br>`docs/runbook/doc-checkup.md` | 人 + agent | **追加为主**。踩到新坑就加一条，不改旧条目 |
| **Status / Roadmap**<br>ROADMAP, STATUS | `NOW.md`（滚动）<br>`docs/status/dev-progress.md`<br>`docs/status/engineering-readiness.md`<br>`docs/status/doc-register.md`（哪份文档最久没动，git 口径） | 人 + agent | **会腐化，各有触发条件**（见 §3）。这类是唯一需要主动维护的 |
| **Log / Postmortem**<br>CHANGELOG, incident log | `CHANGELOG.md`<br>`docs/logs/<YYYY-MM>.md`（**2026-10-31 起一行制**，见 `AGENTS.md` §一）<br>`docs/logs/math-log.md`（数学线会话日志）<br>`docs/logs/dev-progress-status-2026-10-15.md` | 人 | **append-only，最新在上，不改旧条目** |
| **兄弟仓（不属本仓）** | `learning-web/AGENTS.md`<br>`learning-web/DESIGN.md`<br>`notebook/kaoyan/{LEARNING,PROGRESS,AGENTS}.md`<br>`learning-408/README.md` | 人 | 各自仓内维护；**只能用绝对路径访问** |

---

## 2. 按任务找入口

| 你在干什么 | 先读 | 再读 |
|---|---|---|
| **定架构 / 引第三方库 / 定管线** | `docs/standard/02-redlines.md` **§0.0 基准 + §0.1 已定决策 A1–A8** | `01-numerics.md` 的依赖政策 |
| 写 / 改 `src/` | `docs/standard/01-numerics.md` | `02-redlines.md`（红线）+ `05-traceability.md`（这接口该谁测） |
| 写 / 改测试 | `docs/standard/03-test-standard.md` | `04-test-writing.md`（写法与工具） |
| 判断「这块测够了没有」 | `05-traceability.md` | `03-test-standard.md` §3（三类未解释行） |
| 判据红了，怀疑阈值 | `04-test-writing.md` §5.4 | `03-test-standard.md` §1（误差预算） |
| 交付 / 收口前 | `03-test-standard.md` §4 门禁 G1–G8 | 同章 §8 一页检查表 |
| 想知道某条规矩的**来历** | `02-redlines.md` | `docs/runbook/pitfalls.md` |
| **现在做什么** | `NOW.md` | `docs/status/dev-progress.md` §0 |
| 学到哪了 | `docs/logs/math-log.md` | `docs/reference/math-criteria.md`（什么叫看懂） |
| 什么算「做到了」 | `docs/status/engineering-readiness.md` | `docs/reference/baseline-levels.md`（我到哪一档） |
| 某条能力由谁压到 / 还缺什么 | `docs/reference/capability-coverage.md` | `docs/reference/eng-competency.md`（档位判据） |
| git 出问题 / 要跑危险命令 | `docs/runbook/env-git.md` §三 | — |
| 新会话 / 换工具 / 换机器 | `docs/context/agent-context.md` | — |
| 大改文档之后 | `docs/runbook/doc-checkup.md` | 本文件 §1 |
| 找人读得懂的项目说明 | `README.md` | `docs/reference/math-to-code.md` |

---

## 3. 维护触发

**纪律的真源在 `AGENTS.md` §一「文档分三类」**（滚动 / 契约参考 / 状态台账 / 历史，
各自的允许内容与禁止事项）。本节**不重复**，只补两条表格里没写的：

- **改名或增删文件** → 改本文件 §1 与 §6；**不改 `docs/logs/` 里的旧路径**（那是当时的真实状态）。
- **迁移 / 重组** → 搬家用一个提交（`git mv`），改内容用另一个提交；两者混在一起历史不可读。

---

## 4. 一条事实只在一个文件里定义

`docs/standard/README.md` 已定义「规约内部」的分工。这里是**全仓**的：

| 事实 | 唯一位置 |
|---|---|
| `D` 编号、容差分级、异常类型、布局与形状、**傅里叶符号约定（D20）** | `docs/standard/01-numerics.md` |
| 设计红线、判据五条的来历、`V*` 旧编号对照 | `docs/standard/02-redlines.md` |
| 误差分析规程、覆盖率规程、门禁 G1–G8、注入规程、反模式、工业对标 | `docs/standard/03-test-standard.md` |
| 目录规范、三层分工、判据边界表**格式**、gtest **写法**、排障顺序 | `docs/standard/04-test-writing.md` |
| 接口 ↔ 用例映射、占位与未覆盖行**登记** | `docs/standard/05-traceability.md` |
| 踩坑案例集（参考，**不是标准**） | `docs/runbook/pitfalls.md` |
| 数学判据（看懂线、边界、教材坑） | `docs/reference/math-criteria.md` |
| 数学对象 → 代码形态（离散化、截断误差分界） | `docs/reference/math-to-code.md` |
| git remote 口径、危险操作禁令 | `docs/runbook/env-git.md` |
| 接下来做什么（**唯一**） | `NOW.md` |
| 现在大致在哪（不含下一步） | `docs/status/dev-progress.md` §0 |
| 什么算做到了、求职证据 | `docs/status/engineering-readiness.md` |
| 学过什么（数学线明细） | `docs/logs/math-log.md` |
| 哪天做过什么 | `docs/logs/<YYYY-MM>.md` |

> **本文件只记「哪个文件是什么」，不复制任何事实。** 看到本文件里有具体数字或结论，就是写错了。

---

## 5. 冲突时谁说了算

**02 §0 红线 > 01 数值契约 > 03 测试标准 > 04 / 05 的格式与登记 > 状态台账 > 日志。**

一句话记法：**红线说「不许」，契约说「必须」，标准说「够不够」，格式说「怎么写」，台账说「到哪了」。**

---

## 6. 迁移沿革

### 2026-10-31：按工业文件类型分目录

14 个文件从「根目录 + `docs/` 平铺」收进 `docs/{context,reference,runbook,playbook,status}/`
（`playbook/` 同日随迁移收口删除，见 §6 表末行），
**`git mv` 保留历史，只搬不改**（内容另提交）。同时新增本文件、`CONTRIBUTING.md`、`CHANGELOG.md`。

- 引用一律改写成**根相对路径**（`docs/reference/math-criteria.md`），不写 `../`，不随引用文件所在深度失效。
- `docs/logs/` 里的旧路径**是当时的真实状态，不修改**（规矩：不改旧条目）。
- 旧路径**不保留跳转页**（全仓规矩）。

> 下表**左列是已不存在的旧路径**，只为考古；自动链接检查会从这里报假阳，属预期。

| 旧路径 | 新路径 |
|---|---|
| `docs/agent-context.md` | `docs/context/agent-context.md` |
| `learning.md`（根） | `docs/reference/learning.md` |
| `math-criteria.md` / `math-to-code.md` / `baseline-levels.md` / `interview-map.md` / `eng-competency.md` | `docs/reference/…` |
| `docs/env-git.md` / `pitfalls.md` / `doc-checkup.md` | `docs/runbook/…` |
| `docs/prompt-gtest-migration.md` | `docs/playbook/…` → **2026-10-31 已删除**（迁移收口：写法规则在 `docs/standard/04-test-writing.md` §5.7，git 侧在 `docs/runbook/env-git.md` §3.5） |
| `dev-progress.md`（根） / `docs/engineering-readiness.md` | `docs/status/…`；`docs/math-log.md` → `docs/logs/`（日志归日志） |

### 已删除文件与其内容去向（**唯一一份，`AGENTS.md` 不再重复**）

> 2026-10-26 起分批删除，路径**都不存在**了，别再按旧路径找。
> `docs/logs/` 里的历史条目仍按这些旧路径引用 —— **属历史记录，不要修**（改历史等于造假）。

| 已删除 | 内容现在在哪 |
|---|---|
| `learning-todo/matrix.md`、`docs/matrix.md` | 红线 → `docs/standard/02-redlines.md` §0；数值契约 → `docs/standard/01-numerics.md`；张量契约 → `tensor.hpp` 头注释。**源码里的 `matrix.md §N` 是历史出处、不是可跳转链接**，解码表见 `01-numerics.md` §9 |
| `learning-todo/route-math.md`、`docs/reference/route-math.md` | **都已删除（2026-10-31）**。判据与边界 → `docs/reference/math-criteria.md`；**数学不再有路线**，「某件工程物要哪些数学」→ `docs/reference/capability-coverage.md` §2.7 |
| `learning-todo/interview-depth.md` → `docs/interview-depth.md` | 并入 `docs/reference/interview-map.md` §5（面试深度 6 问）/ §6（不做） |
| `learning-todo/ns-progress.md` | `docs/logs/math-log.md` |
| `learning-todo/{math-plan,fan-plan,lie-plan}.md` | 并入 `math-criteria.md`；**数学学习不再有独立规划**（2026-10-31 口径：学到啥、用到啥、补啥） |
| `learning-todo/stage1-wrapup.md` | `NOW.md` + `docs/reference/interview-map.md` |
| `graphics/plan.md` | 红线 → `docs/standard/02-redlines.md` §0；`V*` 编号对照 → §4 |
| `graphics/README.md` | 方向性描述已失真，删除；渲染线重启时落点是 `learning-viz/README.md` |

### 2026-10-31（同日，更早）：五份真源合成 `docs/standard/`

`graphics/{numeric-contract,acceptance,test-standard,test-map}.md` 与 `graphics/demo/README.md`
→ `docs/standard/01–05`。细节见 `docs/standard/README.md` 变更规则与 `docs/logs/2026-10.md`。
