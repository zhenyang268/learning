# docs/status/dev-progress.md — 进度总览

> **读者**：人 + agent ｜ **最后更新**：2026-10-30 ｜ **本文是「进度」的总览**
>
> **真源声明（2026-10-26 拆分后）**
> - 本文只回答**「整体现在大致在哪」**（§0 现状表）+ Gate 门槛（§2）+ 里程碑（§5）。
> - **「接下来做什么」只在根 `NOW.md`** —— 本文不写下一步、不写顺序。
> - **日志正文不在本文**：进度日志按月归档在 `docs/logs/<YYYY-MM>.md`（append-only，最新在上）。
> - **验收判据** → `docs/standard/02-redlines.md`；**数学判据** → `docs/reference/math-criteria.md`；
>   **设计理由** → 各头文件顶部注释；**踩坑** → `docs/runbook/pitfalls.md`。
>
> 分工（2026-10-23 用户明确）：**AI 只负责整个工程与文档** —— 排期 / 定门槛 / 验收阈值 /
> 设计契约 / 代码审查；**不写代码**（用户原话：「你永远只负责整个工程，以及文档，
> 不负责代码，代码我会在其它 agent 里自己写」）。优先学习，工程增量推进。

---

## 0. 当前指针（每次会话先看这里）

> **本节只写两件事**：现在大致在哪、以及历史日志的入口。
> **「接下来做什么」一律看根 `NOW.md`** —— 本节**不写下一步、不写顺序、不写阶段**（2026-10-26 定）。

| 线 | 现状（只写既成事实） |
|---|---|
| **数学** | **不再有路线**（十段表已于 2026-10-31 删除，口径：学到啥、用到啥、补啥）。判据与边界 → `docs/reference/math-criteria.md`；**某件工程物要哪些数学 → `docs/reference/capability-coverage.md` §2.7（`E` 层）**；明细日志 → `docs/logs/math-log.md` |
| **工程** | `graphics` HEAD `a7f6da4`，ctest **17/17**（其中 `tensor` 一项是 24 条占位判据「如实钉住仍不可用」⇒ **有效覆盖 16/17**）。**测试基础设施 2026-10-30 换代完成**：依赖走 `graphics/deps.manifest` + `scripts/fetch_deps.sh`（gtest 1.15.2，pin sha256）；用例注册分 `graphics_add_gtest` / `graphics_add_legacy_test` 两套，**已迁移 16/17**（唯一 legacy 是 `tensor`，迁移与实现合并做；`quaternion` 用 `TYPED_TEST` 保 double/float 双域）；覆盖率走 `./graphics/run_tests.sh --coverage`（gcovr，分母只算 `src/`，首次实测行 **79.2%** / 分支 35.7%）；Python 侧 `uv run pytest` 有 3 条 RK4 数值判据（`pyapps/tests/`）。`tensor` 的 24 条判据仍是"断言 throw"占位（文件里 `throw` **语句** **37 处** —— 其中 36 处是「待实现」占位、1 处是 `invalid_argument` 契约检查；`待实现` 63 处。2026-10-30 复测，只数语句不数注释）；`quat` **已全部落地**（9 个入口无占位，剩 5 处 `throw` 全是契约性：2 处 `domain_error` + 3 处 `invalid_argument`），验收 **160 项**。**`src/math/` 目录不存在**（`ode.hpp` 未建）。**2026-10-28 核实：`/tmp/tensor.full.{hpp,cpp}` 与 `.wip-tensor/` 均已空 —— 该 887 行备份已于 10-25 按用户指示删除，实现张量须从零，勿再找** |
| **pyapps** | G1–G6（球面）+ R1–R6（旋转）十二脚本已落地、复跑通过，图 13 张 → `learning-todo/imgs/{geo,rot}/` |
| **笔记** | `notebook/math/main.pdf` 112 页；编译必须 `-pdfxe`（`-pdf` 会卡在交互输入） |
| **笔记 web 化** | 已完成（318/318，2026-10-04 收工），不再推进 |
| **微基准 / benchmark** | ✅ **在本仓内**：`learning/learning-benchmark/`（独立 git 仓，父仓 `.gitignore` 第 71 行登记，父仓不跟踪）。**10 次提交**，最新 `fb44e7c`「工作流 v2：WSL2 唯一工作机，Mac 降级只读观察端」。**设计全部闭合（scope/algorithms/contract/env/plan/workflow 六份），代码未开工（M1 T1.1–T1.6 未写）**。真源 → 该仓 `docs/bench-plan.md`（排期）+ `docs/bench-workflow.md`（两机分工）。**两条实测定案**：① 硬件 PMU **不可用** ⇒ 归因只走对照实验；② **不绑核**（WSL2 拓扑是合成的）⇒ 多线程数据一律标 `reliable=false` |
| **小项目** | 未解锁（Gate A 差一个积分器 —— `math/ode.hpp`） |

> **已删除（2026-10-26）**：`graphics/plan.md`、`learning-todo/{math-plan,fan-plan,lie-plan,stage1-wrapup}.md`
> 连同文档迁走后留下的跳转页，全部删除。内容现在在根 `NOW.md` / `docs/standard/02-redlines.md` /
> `docs/reference/math-criteria.md` / `docs/runbook/pitfalls.md` / `docs/reference/interview-map.md`。
> （`docs/interview-depth.md` 也已于 2026-10-28 并入 `docs/reference/interview-map.md` §5/§6。）
> `docs/logs/` 里的历史条目仍按旧路径引用 —— **属历史记录，不要修**。

> **2026-09-22 修正**：本表原先写「L1 第 3 关 —— 外测度已学、勒贝格积分刚学」，
> 与当时数学线日志的「外测度 / Carathéodory **未接触**」**互相矛盾**。
> 已改为**只留指针不做重复记录** —— 数学线的关卡状态一律以 `docs/logs/math-log.md` 为准。
> 同日用户确认：**外测度确已学**，滞后的是日志一侧，已一并更新。

**更新方式**：每次会话用户报「学到哪 / 写到哪」→ 改上表 + 在第 6 节日志追加一条。
上表只保留**当前**状态（覆盖式），历史一律进日志（追加式，不删改）。

### 0.1 待办清单只有一份：`NOW.md`（2026-10-26 改口径）

> **旧口径作废**：本节原有「三份工程待办清单的裁决表」（`stage1-wrapup.md` 三档 / `matrix.md` §7.1
> 共用五件 / §4 下一版基线）。**三份并列本身就是病** —— 按新规「接下来做什么」只允许存在于 `NOW.md`。
> `stage1-wrapup.md` 与 `matrix.md` 均已删除（2026-10-26 / 2026-10-28）。

**规则**：

1. **问「现在做什么」→ 只看根 `NOW.md`。** 任何 session 都**不许**从别的文件里反推待办。
2. 「主干五件」（`ode.hpp` / `pde.hpp` / `fourier.hpp` / `Tensor` / `LaplacianMatrix`）**不是待办**，
   是「被多条 `S` 场景共用」的载体，归属见 `docs/reference/capability-coverage.md`（§2 载体 + §2.7 方程）。
   **不决定先后**。
3. 本文件 §4 里若还残留"下一版基线"之类**顺序性**内容，一律视为过期。发现即删，
   **不要搬进 `NOW.md`** —— 需要时由用户当次决定。

**历史结论保留一句**（供考古）：三份清单唯一的交集是 **`math/ode.hpp`** —— 无论按哪种口径它都第一，
因为它同时是 Gate A 的最后一块、变分/ODE 的曲线出口、CAE 60 的第一件。

> **一句话**：**`ode.hpp` 是三份清单唯一的交集，因此无论看哪份它都排第一。**

---

## 1. 协作模式

- 数学线（慢，优先）与工程线（快，够用即做）并行。
- 每次会话：用户报「学到哪 / 写到哪」 → AI 更新本文件并给下一步。
- **matrix 改造**与**自动微分**由用户自行抽时间完成，AI 只给验收点。

---

## 2. 小项目启动门槛（Gate）

> **2026-10-31 口径更新**：**数学不再有段号**（十段表已删除）。门槛改挂**能力接口 `IF-*`**
> （定义见 `docs/reference/capability-coverage.md` §1）。这样门槛与工程件共用一个编号体系，
> 不再出现「按段号对不上代码」的情况。旧 Gate 的「段 N」条件**作废**。

| 门槛 | 能力接口（`IF-*`） | 工程（`E` / `W`） | 解锁的 `S` 场景 |
|---|---|---|---|
| **Gate A** | `IF-A1` 测度与积分交换 · `IF-B3` 时间积分 | `ode.hpp`（`E-ODE-1`/`E-ODE-2`，`W2`） | `S-MECH-3B` `S-MECH-CHAOS` `S-MECH-RIGID` |
| **Gate B** | `IF-A2` $L^2$/正交基 · `IF-A3` 条件期望 · `IF-B1` 卷积 · `IF-B2` 采样 | `pde.hpp` + `fourier.hpp`（`W5` `W3`） | `S-HEAT` `S-WAVE-MODE` `S-OPT-DIFF` |
| **Gate C** ★真关卡 | `IF-A4` 弱形式 · `IF-A5` 谱分解 · `IF-B4` 条件数 | `pde.hpp` + 边界组装 + CG（`W5a` `W5b`） | `S-ELEC` `S-FLUID` |
| **Gate D** | `IF-C1` 李群 · `IF-C2` 张量 · `IF-C3` 微分几何 | `Tensor` + `geom.hpp`（`W1` `W7`） | `S-TENSOR` `S-GEO-SPHERE` `S-REL-GR` |

> **第一个小项目定在 Gate A**；数学只在某个 `E` 需要时补，不再有独立推进节奏（2026-10-31 口径）。
>
> **共用的「主干五件」**（`ode.hpp` / `pde.hpp` / `fourier.hpp` / `Tensor+Einsum` /
> `LaplacianMatrix`）是 **CG / GR / NS 三条支线全部共用**的。
> **不是「选一条支线」，而是「把主干修宽」** —— 主干修好，三个终点都能接着长，
> 任何一支都不浪费。工程排序的唯一判据：**这件东西在不在主干上。**

---

## 3. 现状明细（已迁出，2026-10-26）

> 本节实质内容（linalg 行数与用例数、V1.1–V1.7 落点、S1–S6b 提交序、autodiff 域分裂明细）
> 已归档 → `docs/logs/dev-progress-status-2026-10-15.md`（**快照截止 2026-10-15，已过期，仅供考古**）。
>
> **现在的现状只看两处**：跑 `ctest`（用例数就是进度）+ 读本文 §0 现状表。
> 不再维护「每个文件多少行、多少项用例」这类每天都会变的数据。

---

## 4. 下一步（已作废，2026-10-26）

> **「接下来做什么」只允许写在根 `NOW.md`。** 本节原有 120 行勾选清单（多为已完成项的 `[x]`）
> 已归档 → 同上文件。**不要在这里恢复任何待办列表。**

---

## 5. 里程碑

- [ ] Gate A 达成 → 启动第一个小项目（动力系统可视化）
- [x] ~~第一个小项目完成 → 拉 `viz` / `web` 多仓基建~~
      → **已提前至 2026-09-22**：不等 Gate A，直接以「笔记 web 化」启动两仓（理由见第 6 节日志）
- [x] ~~笔记 web 化 A1 垂直切片走完七步（`learning-web/AGENTS.md` §12 / `DESIGN.md` §5）~~
      → **✅ 已远超目标完成（2026-10-17 补记）**：不止 A1，**318/318 全部单元**入库、
      前端四层 + `dist/` 产物齐全，独立仓 139 次提交、2026-10-04 收工。
      （父仓此前指针停在「实现未开工」，是 2026-09-24 骨架期写下的过期状态，已订正。）

---

## 6. 进度日志（已迁出，2026-10-26 —— 按月归档，只追加）

> **日志不再写在本文件里。** 新条目直接写进**当月**文件；本文件永不因日志而变长。

| 月份 | 文件 | 覆盖 |
|---|---|---|
| 2026-09 及更早 | `docs/logs/2026-09.md` | 早期条目 |
| 2026-10 | `docs/logs/2026-10.md` | 10-13 → 10-26，15 条 |

**写日志规则**：① 新条目写进 `docs/logs/<YYYY-MM>.md` 的**最上面**；② **只追加，不改旧条目**；
③ 本文件不存任何日志正文。
