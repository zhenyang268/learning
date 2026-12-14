# learning — 项目总纲

> **读者**：人（项目全景）
> 给 agent 的协作规约与硬规则在 **`AGENTS.md`**（每 session 自动加载）；本文负责项目全景与目录/文件地图，不重复规约内容。
>
> **真源约定**：**现在做什么 → `NOW.md`**（唯一滚动文件）；**其余真源（红线 / 数值契约 / 判据 /
> 踩坑）→ `docs/INDEX.md` §4 的分工表**，本文不维护第二份。学习方法 → `notebook/LEARNING.md`。
>
> **不再维护时间排期型的大阶段计划**（周次表 / 八刀 / 六阶段读书表）。能力阶段见 `NOW.md` §0.0。
> 要做的事只进 `NOW.md`，1–2 个月为限，过期整篇重写。理由见 `AGENTS.md` §一。

> 自学数学系（→ PDE / 图形学工程数学）的多仓学习工程：**后端算、前端看。**
> 目标口径：NS / PDE 是**打开路线的钥匙**（用于选题与排序），基础本身也是目标 —— 不是可跳过的脚手架。

---

## 快速开始

```bash
uv sync                 # Python 依赖
./graphics/run_tests.sh # C++ 构建 + ctest 一键（-d 明细 / -c 从零 / -w 全告警）
```

> **完整命令表在 `AGENTS.md` §三**（含 `cmake` 分步、覆盖率、脚本）—— 本文不重复。

> **笔记编译不在本仓**：`notebook/` 是独立仓，LaTeX 引擎坑（必须 `-pdfxe`）见该仓文档。

> **六个独立仓（`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-408/`、`notebook/`、`learning-benchmark/`）
> 不在本仓跟踪范围内**（无 `.gitmodules`、无 gitlink），新 clone 或 `git worktree` 里都不会出现。
> 绝对路径通常是 `~/develop/learning/<仓名>/`，**必须按绝对路径访问，改动在各自仓内提交**。
> `notebook/` 是单一仓：`math/` `kaoyan/` `projects/` 共用一个 `.git`。

---

## 仓库职责

> **`viz` 与 `web` 不是一条链上的两层**（2026-11-02 口径）：`learning-web` 是**纯独立仓**，
> 只做内容真源与阅读面（2026-12-05 起），与计算链路无关；
> `learning-viz` 是**几何算子仓**（Python + vtk），只消费 `graphics` 产出的 `.npy + meta`，
> 产出 glTF / `.vtp`。依据 `docs/standard/02-redlines.md` §0.1 **A1–A9**，见下「项目设计」。
>
> 规约与设计真源在各自子仓（`learning-viz/README.md`、`learning-web/AGENTS.md` + `DESIGN.md`，
> 只能按绝对路径访问）。

| 仓 | 地址 | 职责 | 状态 |
|---|---|---|---|
| `learning` | https://github.com/zhenyang268/learning.git （镜像 `git@gitee.com:we_we_we/learning.git`） | 主仓/后端。C++ 单一实现（`graphics`），单元测试保接口与数据正确。 | 开发中 |
| `learning-todo` | https://github.com/zhenyang268/learning-todo.git | **跨仓规划 + 产物仓**：`levels.md`（档位）/ `coverage.md`（能力覆盖）/ `math-log.md`（学习日志）+ `daily/`（每日执行）/ `anim/`（manim 演示）。详见该仓 `README.md`。 | 使用中 |
| `learning-viz` | https://github.com/zhenyang268/learning-viz.git | **几何算子仓**（Python + vtk）：读 `graphics` 的 `.npy + meta`，做 contour / cut / streamline / glyph / clip，产 **glTF → UE5**、**`.vtp` → ParaView**。**不算数、不做服务端**（A5/A6/A3）。 | 骨架，待 M0' |
| `learning-web` | https://github.com/zhenyang268/learning-web.git | **内容真源 + 阅读面（纯独立）**：`json/` + `guide/` 是内容真源，`dist/` 出单文件 HTML；`build/` 做校验与转换。旧笔记转换线（318/318）已归档。**与计算链路无关**（2026-11-02 口径）。 | 使用中 |
| `learning-408` | 独立子仓（被 `.gitignore` 忽略，各自管理） | 408 实践代码汇总。本体只保留一份**主题 → 代码导航**（该仓 `README.md`）；下辖 `jos/`（操作系统）、`csapp/`（组成）、`algorithm/`（数据结构）、`raft/`（分布式，含 C++ `craft/`）、`parallel-cs149/`、`nand2tetris/`、`cs336/` 七个实践子仓。 | 使用中 |
| `learning-benchmark` | 独立子仓（被 `.gitignore` 忽略） | **微基准与归因框架**：`docs/bench-*.md` 六份设计闭合，代码未开工（M1 T1.1–T1.6）。 | 设计完成，代码未开工 |
| `notebook` | 独立子仓（被 `.gitignore` 忽略）；remote 沿用原 `11408-notebook`（Gitee；GitHub 侧仓未建） | **历史笔记仓**（2026-12-05 起内容真源迁到 `learning-web`，见该仓 D31）。`math/`（LaTeX 历史源，PDF 编译链仍用）· `kaoyan/`（考研源与题库）· `projects/`（工程笔记历史源）。学习准则 `LEARNING.md` 与题库 `math/question-bank.md` 仍在此，被跨仓按节号引用。 | 历史源（只读） |

**`notebook/` 的三层**（内容真源已是 `learning-web`；本仓只留历史源与方法层）：

| 子目录 | 内容 | 技术栈 |
|---|---|---|
| `notebook/math/` | 数学笔记 A–R 各篇 + 专题一（微分方程）/ 二（李群）/ 三（跨篇串讲） | LaTeX，`latexmk -pdfxe` |
| `notebook/kaoyan/` | 11408 考研体系：`syllabus/`（考纲 + KP 主键）、`exam/`（一个 KP = 一个文件）、`projects/`、`reviews/`、`tools/` + 五件套 | Markdown + KaTeX，`tools/lint.py` 校验 |
| `notebook/projects/` | 与考纲无关的工程笔记（cs149 / cs231n / cs336 / cmu11785 / pku-cg） | Markdown + KaTeX |

**`notebook/kaoyan/` 只服务考研，与 408 实践代码仓是两回事**；
agent 默认不碰（用户 2026-10-17 明确「不用管考研线」）。

---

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

> 数据怎么流、谁调谁 → 上一节「项目设计」。**本节只写「文件是什么」**：
> 每个头的契约与判据在头文件 ①③ 段，实现状态在 `NOW.md` / `docs/status/progress.md` —— 这里不抄，
> 所以本表只在**增删文件**时改。

```
learning/                          主仓（父仓只管 graphics + docs 这一层）
├── graphics/                      C++ 引擎：header-only、零第三方
│   ├── src/
│   │   ├── core/                  ① 值（哑容器 + 标量域）
│   │   │   ├── common.hpp         容差常量与公共小工具
│   │   │   ├── scalar.hpp         Scalar 概念、ScalarTraits<Dual>
│   │   │   ├── scalar_traits.hpp  实 / 复 / 对偶域分流
│   │   │   ├── complex.hpp        Complex（自实现，Smith 除法）
│   │   │   ├── matrix.hpp         Matrix<T>：访问 / 转置 / 乘法
│   │   │   └── tensor.hpp         Tensor / TensorView（strides 与视图别名）
│   │   ├── linalg/                ② 稠密代数 + ⑥ 迭代解
│   │   │   ├── solve.hpp          LU 分解与直接解
│   │   │   ├── cholesky.hpp       对称正定分解与求解
│   │   │   ├── qr.hpp             Householder / Givens / Shimit
│   │   │   ├── svd.hpp            奇异值分解
│   │   │   ├── eigen.hpp          一般与对称特征值（Jacobi）
│   │   │   ├── expm.hpp           矩阵指数（Padé）
│   │   │   ├── inverse.hpp        矩阵分类 + 各结构求逆
│   │   │   ├── operator.hpp       Dot / Abs2
│   │   │   ├── so3.hpp            Cross / Hat / Vee
│   │   │   ├── sparse.hpp         CSR 存储、SpMV、三对角直接解
│   │   │   └── cg.hpp             共轭梯度（吃「能乘向量」，不绑 CSR）
│   │   ├── autodiff/              ③ 微分
│   │   │   ├── dual.hpp           Dual 前向模式（含二阶入口）
│   │   │   ├── dual_matrix.hpp    矩阵上的 Apply / Derive / Jacobian
│   │   │   └── grad_graph.hpp     反向图
│   │   ├── math/                  ④ 变换与分布 + ⑤ 离散化
│   │   │   ├── fourier.hpp        DFT / FFT / 卷积 / 频轴
│   │   │   ├── series.hpp         傅里叶级数系数与重构
│   │   │   ├── special.hpp        erf / 正态 pdf·cdf·分位数
│   │   │   ├── prob.hpp           特征函数 / 采样 / 统计推断
│   │   │   ├── ode.hpp            Euler / RK4 / 辛 Euler / Verlet
│   │   │   ├── grid.hpp           1D / 2D 结构化网格与边界自由度
│   │   │   ├── assemble.hpp       P1 刚度、载荷、Dirichlet
│   │   │   ├── forms.hpp          微分形式 / 外微分 / Hodge / Stokes
│   │   │   ├── taylor.hpp         多变元截断泰勒代数
│   │   │   └── geom.hpp           Christoffel / Riemann / 测地线
│   │   ├── io/npy.hpp             ⑥ .npy + .meta.json 落盘
│   │   └── quat/quaternion.hpp    四元数
│   ├── demo/                      按 src 同名目录放 ctest 用例（ctest 名 = 文件名）
│   │   ├── core/ autodiff/ linalg/ math/ quat/    与 src/ 同名目录一一对应
│   │   ├── smoke.cpp              公开入口的实例化闸门（EntryTable + kEntryCount）
│   │   └── apps/                  不进 ctest 的现象演示
│   ├── scripts/fetch_deps.sh      预下载 gtest / gcovr（构建期不联网）
│   ├── run_tests.sh  run_apps.sh  一键构建 + ctest / 跑 apps
│   └── third_party/gtest          vendored，许可见 THIRD_PARTY.md
├── docs/                          文档（路由见 docs/INDEX.md）
│   ├── standard/                  01 数值契约 · 02 红线 · 03 测试标准 · 04 写法 · 05 追溯
│   ├── design/                    .npy + meta → UE5 / VTK 数据契约
│   ├── reference/                 数学→代码 · 选型与 ADR · 闭环验收规格
│   ├── runbook/                   git 事故 · 坑集 · 文档体检
│   ├── career/                    岗位 ↔ 载体 · 市场抽样 · 面试
│   ├── status/                    进度 · 就绪度 · 文档登记
│   ├── context/                   agent 接入与真源地图
│   └── logs/                      月日志（append-only）
├── NOW.md                         本期做什么（唯一滚动，过期整篇重写）
├── AGENTS.md                      工程规约（每 session 自动加载）
├── CONTRIBUTING.md                提交流程（三道门槛）
└── 以下为独立仓（父仓不跟踪，按绝对路径访问）
    ├── notebook/                  math/（LaTeX 历史源）· kaoyan/（考研）· projects/
    ├── learning-todo/             levels / coverage / version / math-log + daily/ + anim/
    ├── learning-viz/              几何算子：python/{app,contracts,tests,viz_modules}（旧骨架，待重排）
    ├── learning-web/              内容真源 + 阅读面：json/ + guide/ → dist/ 单文件 HTML
    ├── learning-408/              408 实践子仓群（导航见该仓 README）
    └── learning-benchmark/        微基准与归因框架
```

---

## 工程示例（谁算、谁做几何、谁呈现）

| 示例 | `graphics`（算 → `kind`） | 呈现 |
|---|---|---|
| **太阳系** | Kepler 求解 → `trajectory` | UE5（离线档播放或实时档积分） |
| **三体 / 刚体** | `ode.hpp` → `trajectory` | UE5 实时档（状态 ≤ 10³、单帧 < 2 ms） |
| **热传导** | FDM → `scalar_field` | vtk contour → glTF → UE5 |
| **流场** | → `vector_field` | vtk stream tracer → glTF → UE5 |
| **谱分析** | FFT → `spectrum` | PNG（2D 图不进 glTF） |
| **张量 / 特征值** | → `matrix` | PNG 热图 |
| **自动微分** | `grad_graph` / `dual` → DAG + 数值 | 2D 图（PNG，或 `web`） |
| **TCP 传输** | （`learning-408` 承担） | `web` 时间轴（独立线，不经 `graphics`） |

> 双档判据与 `kind` 表见 `docs/design/ue5-pipeline.md` §2.1 / 表 2。
> 2D 图（谱 / 矩阵热图）**一律不进 glTF**（表 3 硬约束）。

---

## 文档导航

> **完整文档地图在 `docs/INDEX.md`**（作用 × 维护纪律两轴表、按任务选入口、冲突优先级、
> 全仓「一条事实只在一个文件里定义」分工表）。本节只留最常用的五条，**不重复维护逐文件表**。

| 我要… | 读 |
|---|---|
| 知道**现在做什么** | `NOW.md`（全仓唯一滚动文件） |
| 知道**代码 / 测试怎么写、怎么验** | `docs/standard/README.md`（开发手册 01–05 门户） |
| 知道**目标岗位要什么** | `docs/career/roles.md` |
| 知道**什么算「做到了」** | `docs/status/readiness.md`、`docs/status/progress.md` |
| **找某个具体文档** | `docs/INDEX.md` §1 |

---

## 许可

本仓代码采用 **GPL-3.0-or-later**（全文见 `LICENSE`）。

- 允许商用，但**禁止闭源分发**衍生作品：分发时必须同时提供源码。
- 第三方组件与许可清单见 `THIRD_PARTY.md`（全部为 GPL 兼容许可）。
- **已知约束**：`graphics` 采用 GPL 后，**不得被链进 UE5 产物对外分发**（GPL 与 Epic EULA 冲突）；
  自用或本机开发不受限制。要发布 UE 版时，需走"双许可"或"独立进程交付"二选一。

