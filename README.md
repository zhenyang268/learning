# learning — 项目总纲

> **读者**：人（项目全景）｜ **最后更新**：2026-10-26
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

> `viz` 与 `web` 已建仓并各有提交（骨架 + 文档，2026-09-22）；
> 首个真实内容是「笔记 web 化」，**已完成**（`learning-web` 独立仓 318/318 单元入库，2026-10-04 收工）。
> 规约与设计真源在 `learning-web` 子仓（`AGENTS.md` + `DESIGN.md`，只能按绝对路径访问）。
>
> **职责切分（2026-09-22 起）**：笔记的**转换链路整体归 `learning-web/build/`**；
> `learning-viz` 收窄为**计算模块的后端**（`/api/viz/*` + 本地渲染），不再有 `/api/notes/*`。

| 仓 | 地址 | 职责 | 状态 |
|---|---|---|---|
| `learning` | https://github.com/zhenyang268/learning.git （镜像 `git@gitee.com:we_we_we/learning.git`） | 主仓/后端。C++ 单一实现，单元测试保接口与数据正确。含数学、图形学、笔记。 | 开发中 |
| `learning-todo` | https://github.com/zhenyang268/learning-todo.git | **产物存档仓**：只装不适合进父仓的二进制/大文件 —— `imgs/`（59 MB / 47 张图）+ `chats/`（会话 ipynb）。**文档不放这里**（2026-10-26 已全部搬回父仓 `docs/`），详见该仓 `README.md`。 | 使用中 |
| `learning-viz` | https://github.com/zhenyang268/learning-viz.git | 计算/生成层。调 `learning` 接口，产完整结果（轨道、DAG）并本地渲染（ImGui / matplotlib）。 | 开发中 |
| `learning-web` | https://github.com/zhenyang268/learning-web.git | 展示平台 + 笔记转换。统一外壳 + 模块注册；`build/` 把笔记转成知识图谱与阅读面。 | **已完成**（318/318） |
| `learning-408` | 独立子仓（被 `.gitignore` 忽略，各自管理） | 408 实践代码汇总。本体只保留一份**主题 → 代码导航**（`README.md`），下辖 `jos/`（操作系统）、`cs144/`（网络）、`csapp/`（组成）三个实践子仓。 | 使用中 |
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

- **数据流**：`learning`(纯函数) ← `viz`(生成+渲染) ← `web`(外壳+模块)。
- **例外**：**笔记 web 化**不走这条链 —— 笔记是内容不是计算，其转换链路
  （`.tex` → JSON / standalone HTML）整体在 `learning-web/build/`，只有**计算模块的演示**
  才经 `viz` 出契约。见子仓 `learning-web/AGENTS.md` 决策 D1 / D6。
- **原则**：
  - 单一实现 + 绑定（Python 复用 C++，仅测试层允许朴素对拍）；
  - 不重复实现；
  - `scene` 归 `viz`、`learning` 无状态；
  - **时间轴 = 渲染层、物理参数 = 计算层**；
  - 每功能独立数据契约 + version。

---

## 目录关系

```
learning/  ──构建──▶  .so + python绑定  ──被调用──▶  viz/  ──Flask+契约──▶  web/
```

```
learning/                        viz/                        web/
  graphics/    C++ 引擎            cpp/    ImGui/OpenGL         build/      笔记转换(Python)
  notebook/    (子仓) 笔记总仓      python/ app(Flask) / 模块      graph/      语义边真源(yaml)
    ├ math/       LaTeX 数学 + bridges/ 跨篇串讲
    ├ kaoyan/     考研体系（内嵌独立仓）
    └ projects/   工程笔记（与考纲无关）
  learning-todo/  (子仓) 存档       viz_modules/ 计算模块          src/        shell / renderers / viz / modules
  learning-408/   (子仓) 408 代码   contracts/ 契约 schema        dist/       产物(gitignore)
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

## 工程示例（各部件承担什么）

| 示例 | `learning`（后端：算） | `viz`（生成 + 本地渲染） | `web`（渲染 + 交互） |
|---|---|---|---|
| **太阳系** | 轨道要素 + Kepler 方程求解 → 行星位置序列 | 生成整条轨道与太阳方向，出服务端点 | 3D 渲染器：画星球/轨道、相机、时间轴播放 |
| **自动微分** | `grad_graph`/`dual` → 计算 DAG + 每节点前值/微分 | 生成 DAG 结构（含数值） | 图渲染器：节点-边展示，可点节点看值/导数 |
| **TCP 传输** | （由 `learning-408/cs144` 承担） | （同左） | 时间轴渲染器：重放报文/状态动画 |

> 注：TCP 的后端是 `learning-408` 子仓（承担 `learning`/`viz` 的角色），`web` 复用同一时间轴渲染器
> ——这正是 web「多后端复用」的验证。

### 地球（唯一展开的样板）

**前后端责任划分**

| 目标 | 后端（`learning` + `viz`） | 前端（`web`） |
|---|---|---|
| 数据准确度 | 轨道要素、Kepler 求解、地轴倾角、自转角、太阳方向、时间系统 | 不参与，只把后端给的方向/角度喂给光照 |
| 视觉逼真度 | 不参与 | 贴图、PBR 材质、昼夜混合、大气、云层、后处理、性能优化 |

**接口**：后端随时间/参数吐出

```
{ time, earth: {position, rotation_angle, axis_tilt}, sun: {direction} }
```

**准确度分级**：T1 理想开普勒（低） / **T2 JPL 近似轨道要素表（推荐起步）** / T3 DE440 星历 + 岁差章动（高）。

**资源清单**

- 贴图（进 `web`）：Blue Marble 地表、地形法线、夜灯、云层、星空 cubemap —— 来源 NASA Visible Earth / Earth at Night / solarsystemscope。
- 天文数据（进 `learning`/`viz`）：JPL 近似轨道要素表（T2）、DE440 星历（T3）、IAU 常数。

**仓库约定**：大贴图 → `web` 仓走 Git LFS/CDN；星历大文件 → 不提交、脚本下载 + 缓存；每个资源记来源 + 授权。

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

