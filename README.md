# learning — 项目总纲

> **读者**：人（项目全景）｜ **最后更新**：2026-11-02
> 给 agent 的协作规约、目录分层与硬规则全部在 **`AGENTS.md`**（每 session 自动加载），本文不重复。
>
> **真源约定**：**现在做什么 → `NOW.md`**（唯一滚动文件）｜ 进度与历史 → `docs/status/dev-progress.md` ｜
> 验收判据 → `docs/standard/02-redlines.md` ｜ 数学判据 → `docs/reference/math-criteria.md` ｜
> 红线 → `docs/standard/02-redlines.md` §0，设计理由 → 各头文件顶部注释 ｜ 踩坑与口径 → `docs/runbook/pitfalls.md`。
>
> **不再维护大阶段计划**（阶段 1–6 / 八刀 / 扇面切片 / 六阶段读书表已于 2026-10-26 全部退役）。
> 要做的事只进 `NOW.md`，1–3 周为限，过期整篇重写。理由见 `AGENTS.md` §一「文档分三类」。

> 自学数学系（→ PDE / 图形学工程数学）的多仓学习工程：**后端算、前端看。**
> 目标口径：NS / PDE 是**打开路线的钥匙**（用于选题与排序），基础本身也是目标 —— 不是可跳过的脚手架。

---

## 快速开始

```bash
uv sync                 # Python 依赖
./graphics/run_tests.sh # C++ 构建 + ctest 一键（-d 明细 / -c 从零 / -w 全告警）
```

> **完整命令表在 `AGENTS.md` §三**（含 `cmake` 分步、`latexmk` 引擎坑、图表命令）—— 本文不重复。

> ⚠️ 只有一条必须在这里强调：**笔记编译必须用 `-pdfxe`（xelatex）**。
> 用 `-pdf`（pdfLaTeX）时 ctex 会报 `fontset 'mac' unavailable` 并**卡在交互输入
> 等键盘，命令永远不返回**（2026-09-24 实测）。编译目录是 `notebook/math/`
> （`notebook/` 是笔记总仓，`math/` 是其中 LaTeX 那一套，见 §仓库职责）。

> **五个子仓（`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-408/`、`notebook/`）
> 不在本仓跟踪范围内**（无 `.gitmodules`、无 gitlink），新 clone 或 `git worktree` 里都不会出现。
> 绝对路径通常是 `~/develop/learning/<仓名>/`，**必须按绝对路径访问，改动在各自仓内提交**。
> `notebook/` 是单一仓：`math/` `kaoyan/` `projects/` 共用一个 `.git`。

---

## 仓库职责

> **`viz` 与 `web` 不是一条链上的两层**（2026-11-02 口径）：`learning-web` 是**纯独立仓**，
> 只做笔记展示（318/318 已完成，2026-10-04 收工），与计算链路无关；
> `learning-viz` 是**几何算子仓**（Python + vtk），只消费 `graphics` 产出的 `.npy + meta`，
> 产出 glTF / `.vtp`。依据 `docs/standard/02-redlines.md` §0.1 **A1–A9**，见下「项目设计」。
>
> 规约与设计真源在各自子仓（`learning-viz/README.md`、`learning-web/AGENTS.md` + `DESIGN.md`，
> 只能按绝对路径访问）。

| 仓 | 地址 | 职责 | 状态 |
|---|---|---|---|
| `learning` | https://github.com/zhenyang268/learning.git （镜像 `git@gitee.com:we_we_we/learning.git`） | 主仓/后端。C++ 单一实现，单元测试保接口与数据正确。含数学、图形学、笔记。 | 开发中 |
| `learning-todo` | https://github.com/zhenyang268/learning-todo.git | **产物存档仓**：只装不适合进父仓的二进制/大文件 —— `imgs/`（59 MB / 47 张图）+ `chats/`（会话 ipynb）。**文档不放这里**（2026-10-26 已全部搬回父仓 `docs/`），详见该仓 `README.md`。 | 使用中 |
| `learning-viz` | https://github.com/zhenyang268/learning-viz.git | **几何算子仓**（Python + vtk）：读 `graphics` 的 `.npy + meta`，做 contour / cut / streamline / glyph / clip，产 **glTF → UE5**、**`.vtp` → ParaView**。**不算数、不做服务端**（A5/A6/A3）。 | 骨架，待 M0' |
| `learning-web` | https://github.com/zhenyang268/learning-web.git | **笔记展示仓（纯独立）**：统一外壳 + 模块注册；`build/` 把笔记转成知识图谱与阅读面。**与计算链路无关**（2026-11-02 口径）。 | **已完成**（318/318） |
| `learning-408` | 独立子仓（被 `.gitignore` 忽略，各自管理） | 408 实践代码汇总。本体只保留一份**主题 → 代码导航**（`README.md`），下辖 `jos/`（操作系统）、`csapp/`（组成）两个实践子仓（`cs144` 已于 2026-11-03 移除）。 | 使用中 |
| `notebook` | 独立子仓（被 `.gitignore` 忽略）；remote 沿用原 `11408-notebook`（Gitee；GitHub 侧仓未建） | **笔记总仓**，2026-11-01 由 `math-notebook/` 与 `11408-notebook/` 合并而成，单一 git 仓。`math/`（LaTeX，含 `bridges/` 跨篇串讲）· `kaoyan/`（考研体系）· `projects/`（与考纲无关的工程笔记）。一个目录 = 一个迁移单元。 | 使用中 |

**`notebook/` 的三层**（真源见该仓 `README.md`）：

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

```
离线档:  graphics ──▶ .npy + meta ──▶ viz(vtk) ──▶ glTF / .vtp ──▶ UE5 / ParaView
实时档:  graphics ◀── #include ─────── UE Plugin（不经 viz、不落文件）
展示线:  web（笔记展示，与上面两条无关）
```

```
learning/                         viz/                      web/
  graphics/    C++ 引擎（header-only）  python/   几何算子          build/   笔记转换(Python)
    src/         头文件库（零第三方）    tests/    几何判据          graph/   语义边真源(yaml)
    demo/        ctest 验收用例                                     src/     shell / renderers
  notebook/    (子仓) 笔记总仓                                      dist/    产物(gitignore)
    ├ math/       LaTeX 数学 + bridges/ 跨篇串讲
    ├ kaoyan/     考研体系
    └ projects/   工程笔记（与考纲无关）
  learning-todo/  (子仓) 产物存档
  learning-408/   (子仓) 408 代码
  learning-viz/   (子仓) 几何算子  ← 现状 python/{app,contracts,tests,viz_modules} 属旧骨架，待重排
  learning-web/   (子仓) 笔记展示
  NOW.md       近期要做什么（唯一滚动）
  docs/        INDEX 总索引
               ├ standard/   规约手册 01–05（怎么写、怎么验）
               ├ reference/  查阅表（数学地图 / 题库 / 档位）
               ├ runbook/    排障（git / 坑集 / 文档体检）
               ├ playbook/   作业指导书（迁移 prompt）
               ├ status/     台账（进度 / 就绪度 / 数学日志）
               └ logs/       月日志（append-only）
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

> **完整的文档地图（含"什么时候读、真源在哪"）在 `AGENTS.md` §一** —— 本文只给
> 一张按问题分的速查表，不重复逐文件描述。

### 按「我要回答什么问题」找文档

> **完整地图在 `docs/INDEX.md`**（工业类型 × 维护纪律两轴表、按任务选入口、冲突优先级、
> 全仓「一条事实只在一个文件里定义」分工表）。本节只留最常用的五条，**不重复维护逐文件表**。

| 我要… | 读 |
|---|---|
| 知道**现在做什么** | `NOW.md`（全仓唯一滚动文件） |
| 知道**代码 / 测试怎么写、怎么验** | `docs/standard/README.md`（开发手册 01–05 门户） |
| 知道**学到哪** | `docs/logs/math-log.md` |
| 知道**什么算「做到了」** | `docs/status/engineering-readiness.md`、`docs/reference/baseline-levels.md` |
| **找某个具体文档** | `docs/INDEX.md` §1 |

> **已删除文件的去向表**（`matrix.md` / `plan.md` / `interview-depth.md` / 四个 `*-plan.md`）
> **只在 `AGENTS.md` §一「已删除」那张表里维护**，本文不重复。要点只有两条：
> `docs/matrix.md` 的数值契约 → `docs/standard/01-numerics.md`；
> `docs/logs/` 里的历史条目仍按旧路径引用，**属历史记录，不修**。

---

## 许可

本仓代码采用 **GPL-3.0-or-later**（全文见 `LICENSE`）。

- 允许商用，但**禁止闭源分发**衍生作品：分发时必须同时提供源码。
- 第三方组件与许可清单见 `THIRD_PARTY.md`（全部为 GPL 兼容许可）。
- **已知约束**：`graphics` 采用 GPL 后，**不得被链进 UE5 产物对外分发**（GPL 与 Epic EULA 冲突）；
  自用或本机开发不受限制。要发布 UE 版时，需走"双许可"或"独立进程交付"二选一。

