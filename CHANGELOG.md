# Changelog

> 格式参照 [Keep a Changelog](https://keepachangelog.com/zh-CN/1.1.0/)。
> **版本号尚未语义化** —— 这是 `docs/status/readiness.md` P0 #7 的待办项；
> 在补 tag 之前，本文件按日期分组，不按版本号分组。
>
> **逐日明细不在这里**，在 `docs/logs/<YYYY-MM>.md`（append-only，最新在上）。
> 本文件只记「对外可见的能力变化」。

---

## [Unreleased]

### 计划中（不是承诺，见 `NOW.md`）

- `graphics/src/math/`：`ode.hpp`（积分器）、`fourier.hpp`（DFT/FFT/卷积）、
  `special.hpp`（erf/ppf）、`prob.hpp`（正态特征函数 / Box–Muller）。
- CI（push 快检 + MR 全检 + main 保护）。
- 版本号 + 发布 tag。

---

## [2026-11-13]

### 文档

- **主仓收敛为纯工程仓**：数学学习与整体规划迁 `notebook` / `learning-todo`；
  `docs/` 的分类轴从「工业文件类型」改为「作用 × 维护纪律」（写对 / 对标岗位 / 上报进度 / 历史）。
- 新增 `docs/reference/method-selection.md`：方程/矩阵性质 → 离散与求解器选型、
  选型三层与 ADR 模板（含 Stable Fluids 压力投影示例）。
- `docs/reference/math-to-code.md` 新增 §3.1 **四类验证范式**（精确恒等式 / 收敛阶 /
  物理不变量 / 解析基准）及各自边界；补离散外微分的 `d = ∂^T` 依赖配对、FEEC/Whitney 桥、
  GR 两条验证线的措辞纠正。
- 新增 `docs/career/roles.md`（岗位 → 本仓载体 / 缺口）与 `docs/career/interview.md`（怎么讲）。
- `docs/status/progress.md` 重写为纯工程进度；`docs/status/readiness.md` 删简历三节。
- 迁移映射见 `docs/INDEX.md` §6。

---

## [2026-10-31]

### 文档

- **按工业文件类型重建目录结构**：14 份文档从「根目录 + `docs/` 平铺」收进
  `docs/{context,reference,runbook,playbook,status}/`，`git mv` 保留历史，只搬不改。
- 新增 `docs/INDEX.md`（**唯一文档地图**：工业类型 × 维护纪律两轴表、按任务选入口、
  全仓「一条事实只在一个文件里定义」分工表、冲突优先级）。
- 新增 `CONTRIBUTING.md`（三道提交门槛、提交规范、文档同步要求）与 `CHANGELOG.md`（本文件）。
- 全仓引用改为**根相对路径**（`docs/reference/route-math.md` 形式），不随引用文件深度失效。

### 工程化

- 新增 `docs/status/readiness.md`：求职向的工程化就绪台账
  （关 1-2-3 判定链、资产实测盘点、P0/P1/P2 与判据、不许写进简历的五条）。

---

## [2026-10-30]

### 测试基础设施

- **接入 googletest**：依赖走 `graphics/deps.manifest`（pin sha256）+ `graphics/scripts/fetch_deps.sh`
  预下载；CMake 找不到 gtest 直接报错，不静默跳过。
- **判据从手写 `Checker` 迁到 gtest**：`TYPED_TEST` 保 `double`/`float` 双域；
  契约判据改用 `EXPECT_EXACT_THROW`（判精确类型，防 `invalid_argument` 冒充 `logic_error`）。
- **覆盖率链路**：`./graphics/run_tests.sh --coverage`（gcovr，分母只算 `src/`，默认强制重建构建目录）。
- **Python 侧**：`uv run pytest` 接入，首批判据对拍 `pyapps` 的 RK4（收敛阶、解析解、数组状态）。

### 规约

- 五份真源（`numeric-contract` / `acceptance` / `test-standard` / `test-map` / `demo/README`）
  合成 `docs/standard/01–05`，按「实现准则 / 验证准则」两半切。
- 新增 `D20`：**傅里叶与特征函数的符号约定**（归一化跟 `numpy.fft`；`phi_X(t) = P(-xi)`，只翻频轴不共轭）。

### 文档

- `docs/runbook/env-git.md` 新增 §三：**危险 git 操作的自我审查**（沙箱闸门拆除后的替代防线）；
  记录 `git clean -fdx` 会删掉 6 个独立子仓。

---

## [2026-10-29 及更早]

此前的能力演进（linalg 全入口落地、autodiff 反向模式、四元数全落地、
`smoke` 实例化闸门、笔记 web 化 318 单元等）**未在本文登记** —— 明细见
`docs/logs/2026-09.md`、`docs/logs/2026-10.md` 与 `docs/status/progress.md`。
