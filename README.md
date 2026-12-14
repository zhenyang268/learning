# learning · graphics 数学库与仿真验证

`graphics/` 是主工程。用泊松、频谱分析、流体和几何场景发现数学库缺少的能力。交付物包括 **C++ 数学库、能复现的仿真案例、能识别错误的验证体系**。

| 我想知道 | 入口 |
|---|---|
| 数学库如何组合，为什么这样设计 | [九个主题](docs/design/README.md) · [四个计算案例](docs/design/scenarios.md) · [设计初衷与取舍](docs/design/origin.md) |
| 有了新公式，应该扩展哪个文件 | [从场景定位文件](docs/reference/math-to-code.md#6-从场景定位文件) · [完整目录](#目录关系) |
| 一个场景怎样才算通过 | [验收依据](docs/reference/closure-spec.md) |
| 现在做什么，实际能跑到哪 | [本期目标](NOW.md) · [实测状态](docs/status/progress.md) |
| 写代码和测试要遵守什么 | [开发手册](docs/standard/README.md) · [提交流程](CONTRIBUTING.md) |
| 岗位需要哪些证据 | [岗位要求](docs/career/roles.md) |
| 其他文档谁负责维护 | [文档索引](docs/INDEX.md) |

## 快速开始

```bash
./graphics/scripts/fetch_deps.sh  # 首次准备 GoogleTest 和覆盖率工具
uv sync                 # Python 依赖
./graphics/run_tests.sh # C++ 构建 + ctest 一键（-d 明细 / -c 从零 / -w 全告警）
```

> **完整命令表在 `AGENTS.md` §二**（含 `cmake` 分步、覆盖率、脚本）—— 本文不重复。

> **笔记编译不在本仓**：`notebook/` 是独立仓，LaTeX 引擎坑（必须 `-pdfxe`）见该仓文档。

> **六个独立仓（`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-408/`、`notebook/`、`learning-benchmark/`）
> 不在本仓跟踪范围内**（无 `.gitmodules`、无 gitlink），新 clone 或 `git worktree` 里都不会出现。
> 绝对路径通常是 `~/develop/learning/<仓名>/`，**必须按绝对路径访问，改动在各自仓内提交**。
> `notebook/` 是单一仓：`math/` `kaoyan/` `projects/` 共用一个 `.git`。

---

## 仓库职责

| 仓库 | 职责 |
|---|---|
| [`learning`](https://github.com/zhenyang268/learning) | 主仓（镜像 `git@gitee.com:we_we_we/learning.git`）。维护 `graphics`、验收依据和工程状态 |
| [`learning-todo`](https://github.com/zhenyang268/learning-todo) | 跨仓规划、版本取舍与学习日志 |
| [`learning-viz`](https://github.com/zhenyang268/learning-viz) | 消费数组与元数据，做几何处理和资产导出 |
| [`learning-web`](https://github.com/zhenyang268/learning-web) | 学习内容及阅读、交互演示，独立于计算管线 |
| `learning-408` | 计算机基础实践 |
| `learning-benchmark` | 微基准和性能归因 |
| `notebook` | 历史笔记、学习方法及题库 |

## 项目设计

**两条线，互不依赖**（2026-11-02 起；依据 `docs/standard/02-redlines.md` §0.1 A1–A9）：

```
计算线  graphics (C++ header-only)
          ├─ 离线档: .npy + meta.json ──▶ viz (vtk) ──▶ glTF / .vtp ──▶ UE5 / ParaView
          └─ 实时档: UE Plugin 直接 #include（无文件、无中间层）

展示线  web ── 笔记展示（与计算链路无关）
```

- **`graphics` 只产原始数据**（A4）：`.npy` + `meta.json`，不产任何几何格式；
- **几何算子全在 `viz`**（A5），vtk 只准出现在这里（A6）；
- **计算链不做 IPC / 服务端 / Web**（A3）：结果的 3D 展示归 UE5；
- **交付不构建 `.so`、不做 Python 绑定**（A2）：`graphics` 是 header-only，UE 直接 include；
  **测试侧**可选 pybind11 进程内对拍（精度 / 性能），不进交付产物、不进 `src/`。

**原则**：单一实现、不重复实现（Python 只在测试层允许朴素对拍）；
时间轴 = 渲染层、物理参数 = 计算层；每功能一份数据契约 + version。

---

## 目录关系

按**数学职责**定位。表中列出文件归属，能否用于计算以 [实测状态](docs/status/progress.md) 为准。下列路径相对 `graphics/src/`。

| 需要扩展的能力 | 文件 |
|---|---|
| 通用数值约定、标量域、实复分流 | [`core/common.hpp`](graphics/src/core/common.hpp)、[`core/scalar.hpp`](graphics/src/core/scalar.hpp)、[`core/scalar_traits.hpp`](graphics/src/core/scalar_traits.hpp) |
| 复数、矩阵、张量与视图的表示 | [`core/complex.hpp`](graphics/src/core/complex.hpp)、[`core/matrix.hpp`](graphics/src/core/matrix.hpp)、[`core/tensor.hpp`](graphics/src/core/tensor.hpp) |
| 直接解、正定分解、按结构求逆 | [`linalg/solve.hpp`](graphics/src/linalg/solve.hpp)、[`linalg/cholesky.hpp`](graphics/src/linalg/cholesky.hpp)、[`linalg/inverse.hpp`](graphics/src/linalg/inverse.hpp) |
| 正交分解、奇异值、对称或 Hermitian 特征问题 | [`linalg/qr.hpp`](graphics/src/linalg/qr.hpp)、[`linalg/svd.hpp`](graphics/src/linalg/svd.hpp)、[`linalg/eigen.hpp`](graphics/src/linalg/eigen.hpp) |
| 矩阵指数、内积与算子基础 | [`linalg/expm.hpp`](graphics/src/linalg/expm.hpp)、[`linalg/operator.hpp`](graphics/src/linalg/operator.hpp) |
| 旋转代数、四元数 | [`linalg/so3.hpp`](graphics/src/linalg/so3.hpp)、[`quat/quaternion.hpp`](graphics/src/quat/quaternion.hpp) |
| 稀疏表示与乘法、共轭梯度迭代 | [`linalg/sparse.hpp`](graphics/src/linalg/sparse.hpp)、[`linalg/cg.hpp`](graphics/src/linalg/cg.hpp) |
| 前向微分、矩阵微分与雅可比、反向图 | [`autodiff/dual.hpp`](graphics/src/autodiff/dual.hpp)、[`autodiff/dual_matrix.hpp`](graphics/src/autodiff/dual_matrix.hpp)、[`autodiff/grad_graph.hpp`](graphics/src/autodiff/grad_graph.hpp) |
| 频域变换与卷积、级数重构 | [`math/fourier.hpp`](graphics/src/math/fourier.hpp)、[`math/series.hpp`](graphics/src/math/series.hpp) |
| 特殊函数、概率与统计 | [`math/special.hpp`](graphics/src/math/special.hpp)、[`math/prob.hpp`](graphics/src/math/prob.hpp) |
| 网格和连接、有限元装配与边界、时间推进 | [`math/grid.hpp`](graphics/src/math/grid.hpp)、[`math/assemble.hpp`](graphics/src/math/assemble.hpp)、[`math/ode.hpp`](graphics/src/math/ode.hpp) |
| 微分形式、截断泰勒代数、曲率与测地线 | [`math/forms.hpp`](graphics/src/math/forms.hpp)、[`math/taylor.hpp`](graphics/src/math/taylor.hpp)、[`math/geom.hpp`](graphics/src/math/geom.hpp) |
| 数组与元数据写出 | [`io/npy.hpp`](graphics/src/io/npy.hpp) |

`graphics/demo/` 存放可判定对错的用例，`demo/apps/` 放观察现象的程序，`graphics/test/` 放独立实验。运行入口为 `graphics/run_tests.sh` 和 `graphics/run_apps.sh`。依赖由 `graphics/deps.manifest` 锁定，GoogleTest 下载到未入库的 `graphics/third_party/googletest/`。

## 工程示例（设计用途，完成度见实测状态）

| 示例 | `graphics`（算 → `kind`） | 呈现 |
|---|---|---|
| **太阳系** | Kepler 求解 → `trajectory` | UE5（离线档播放或实时档积分） |
| **三体 / 刚体** | `ode.hpp` → `trajectory` | UE5 实时档（状态 ≤ 10^3、单帧 < 2 ms） |
| **热传导** | FDM → `scalar_field` | vtk contour → glTF → UE5 |
| **流场** | → `vector_field` | vtk stream tracer → glTF → UE5 |
| **谱分析** | FFT → `spectrum` | PNG（2D 图不进 glTF） |
| **张量 / 特征值** | → `matrix` | PNG 热图 |
| **自动微分** | `grad_graph` / `dual` → DAG + 数值 | 2D 图（PNG） |
| **TCP 传输** | （`learning-408` 承担） | `web` 时间轴（独立线，不经 `graphics`） |

> 双档判据与 `kind` 表见 `docs/design/ue5-pipeline.md` §2.1 / 表 2。
> 2D 图（谱 / 矩阵热图）**一律不进 glTF**（表 3 硬约束）。

---

## 许可

本仓代码采用 **GPL-3.0-or-later**（全文见 `LICENSE`）。

- 允许商用，但**禁止闭源分发**衍生作品：分发时必须同时提供源码。
- 第三方组件与许可清单见 `THIRD_PARTY.md`（全部为 GPL 兼容许可）。
- **已知约束**：`graphics` 采用 GPL 后，**不得被链进 UE5 产物对外分发**（GPL 与 Epic EULA 冲突）；
  自用或本机开发不受限制。要发布 UE 版时，需走"双许可"或"独立进程交付"二选一。
