# docs/status/progress.md — graphics 工程进度

> **读者**：进度检查 agent + 人。
> **只写**：graphics 工程线的**既成事实**，每行带实测日期。
> **不写**：接下来做什么（→ 根 `NOW.md`）；学习进度（→ `learning-todo` 仓）；判据与阈值（→ `docs/standard/`）。

---

## 0. 当前指针（覆盖式，改状态不改历史）

**仓状态**：HEAD `d6b55fa`（2026-11-23）。工作区有未提交改动：6 份文档 + `src/linalg/qr.hpp`（注释）；
⑤⑥ 的 8 个新头与 `graphics/test/` **仍未跟踪**，新 clone 里没有。

| 层 | 模块 | 状态（各格自标实测日期，最近 2026-12-08） |
|---|---|---|
| ① 值 | `core/`：`Matrix` / `Complex` / `ScalarTraits` / `Tensor` | **全实现**；`tensor` 24 入口落地，判据 `[A]`–`[G]` 七组，double/float 各一轮，单跑 148 项 FAIL 0 |
| ② 稠密代数 | `linalg/`：LU / QR / SVD / eigen / cholesky / expm / inverse / solve / so3 | **齐全**，ctest 覆盖 |
| ③ 微分 | `autodiff/`：`Dual` / `Jacobian` / `grad_graph` | **齐全**，jacobian 18 项 / backward 29 项 |
| ④ 变换与分布 | `math/`：`fourier` / `series` / `special` / `prob` | **部分落地**（2026-12-08 实测）：`fourier` 函数体已写但**编不过**（`double * Complex` 无重载、`const` 入参上 `std::swap`，2 类）；`series` 仅 `FourierCoefficients` 落地、`Reconstruct` 仍 `throw`；`special` / `prob` 仍为骨架（`throw` 5 / 4 处）；`ode` 已实现（535 行） |
| ⑤ 离散化 | `grid` / `sparse` / `assemble` | **骨架**（2026-11-16 建，2026-11-23 实测）：函数体全 `throw`，无 ctest |
| ⑥ 求解与产物 | `cg` / `io/npy` | **骨架**（2026-11-16 建，2026-11-23 实测）：函数体全 `throw`，无 ctest |
| 测试基础设施 | gtest 1.15.2 pin sha256；`run_tests.sh` 一键；覆盖率 gcovr | **20 个 ctest 注册 / 19 有效**；唯一红 = `math/ode`（`demo/math/ode.cpp` 仍是「断言仍 throw」的占位，**不是回归**）；行覆盖 **79.2%** / 分支 35.7%（分母只算 `src/`） |
| 附加区 | `demo/apps/` | 不进 ctest，`run_apps.sh` 跑 |
| 微基准 | `learning-benchmark/`（独立子仓） | **设计闭合（6 份文档，10 提交），代码未开工**（M1 的 T1.1–T1.6 未写）；两条定案：硬件 PMU 不可用 ⇒ 只走唯一变量对照；不绑核 ⇒ 多线程数据 `reliable=false` |

**一句话**：①–③ 齐；④ 部分落地（`fourier` 编不过）；⑤⑥ 只有骨架（全 `throw`）；测试基础设施已换代。

---

## 1. 小项目门槛（Gate）

> 门槛只看**工程件是否齐**；数学侧条件已不在本仓维护。

| 门槛 | 工程件 | 解锁场景 |
|---|---|---|
| **Gate A** | `math/ode.hpp`（实现已完，**缺真判据**） | 动力系统可视化 |
| **Gate B** | `pde.hpp` + `fourier.hpp` | 热 / 波 / 光流 |
| **Gate C**（真关卡） | `pde.hpp` + 边界组装 + `cg.hpp` | 静电场 / 流体 |
| **Gate D** | `Tensor` + `geom.hpp` | 张量场 / 球面测地线 / GR |

**主干五件**（`ode` / `pde` / `fourier` / `Tensor+Einsum` / `LaplacianMatrix`）是 CG / GR / NS 三条终点线共用的；
工程排序的唯一判据是「在不在主干上」，不由本文件提议先后。

---

## 2. 更新规则

1. **覆盖式**：状态变了就改那一行 + 改日期，不追加、不留旧值。
2. **证据只认实跑**：`ctest` 用例数、`run_tests.sh --coverage` 的数字。不写「大概」「应该」。
3. **历史**：每次状态变化记 `docs/logs/<YYYY-MM>.md` 一行（做了什么 / 为什么 / 指针）。
4. **不写下一步**：那是 `NOW.md` 的唯一职责。
