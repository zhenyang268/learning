# AGENTS.md — 项目协作规约（每个 session 自动加载）

> **读者**：编码 agent ｜ **最后更新**：2026-10-26
> **本文是入口文件**。展开内容按下方「文档地图」**按需读取，不要一次性全读**（`learning.md` 约 34 KB）。

---

## 一、文档地图

| 文件 | 内容 | 什么时候读 |
|---|---|---|
| `docs/agent-context.md` | **单文件上下文包**（身份 / 行为规则 / 表达约定 / 本机坑 / 真源地图 / 换工具步骤）。**只聚合跨会话必需项，不复制技术细节** | **新会话开场、换工具、换机器**；或想一次性看懂"这个 agent 该怎么工作" |
| `NOW.md` | **近期要做什么**（全仓唯一滚动文件，1–3 周一版，过期整篇重写） | **每次会话开始时** |
| `dev-progress.md` | **进度总览**（§0 现状表 + §2 Gate + §5 里程碑）。**不含日志正文** | 每次会话开始时 |
| `docs/logs/<YYYY-MM>.md` | **进度日志**（按月一个文件，append-only，最新在上） | 想知道"哪天做过什么"时，按月份查 |
| `docs/logs/dev-progress-status-2026-10-15.md` | 2026-10-15 的现状/下一步快照（**已过期，仅供考古**） | 只在追 V1.1–V1.7 实测数字、S1–S6b 提交序时 |
| `README.md` | 人读总纲：仓库职责、目录关系、样板 | 需要理解项目意图，或改动跨仓时 |
| `docs/route-math.md` | 数学**地图**（十段、依赖顺序、每段"看懂线"、不做的边界、Lee 读法） | 讲数学、判断先后顺序时 |
| `docs/math-to-code.md` | **数学对象 → 代码形态映射**：离散化第一刀、用法四层 L1–L4、**有无截断误差**的硬分界、强制带判据的映射表、可复用 prompt | 要写一个新的数学件，或判断"这条定理该不该进代码、以什么形态进"时 |
| `learning.md` | 数学**手推题库**（12 阶段经典问题）。**只是题，不含路线** | 讲数学题时，**只读相关阶段** |
| **`docs/standard/README.md`** | **开发手册门户（唯一入口）**：五章索引（01 数值契约 / 02 红线 / 03 测试标准 / 04 用例怎么写 / 05 可追溯）、按任务选入口、**冲突优先级**（红线 > 契约 > 标准 > 格式）、"一条事实只在一个文件里定义"的分工表、工业界组织方式对照 | **不知道某条规矩该去哪一章时，先读这个** |
| `docs/standard/02-redlines.md` | **设计红线 + 判据来历**：红线 #1–#5（违反即 bug）+ 判据五条为什么长这样（踩坑提炼）+ 已退役 `V*` 编号对照 | 写/改任何 `src/` 或 ctest 用例前 |
| `docs/standard/01-numerics.md` | **数值契约**（`D7`/`D12`/`D16`/`D19` 完整内容：除零两层、容差体系、错误类型三分、布局形状）。接管已删除 `matrix.md` 的契约部分 | 写任何 `src/` 数值代码前；看到源码里裸 `D12`/`§10.8` 引用时 |
| `docs/standard/05-traceability.md` | **接口 ↔ 测试可追溯图**（31 个自由函数 + 13 个 `Matrix` 成员 → 权威用例 → 判据编号；含**闸门漏项两条**） | 想知道"某接口被什么测了"、新增入口/用例、或怀疑覆盖有洞时 |
| `docs/standard/03-test-standard.md` | **数值测试标准（唯一上位规范）**：误差分析规程（误差量选择 / 误差来源四分 / **阈值反推四步** / 后向≠前向 / 收敛阶 / 多 seed 口径）、覆盖率规程（三指标 / **三类未解释行** / 采集口径 / 为什么不追 MC/DC）、**门禁 G1–G8**、注入对照规程、12 条反模式、工业对标映射（IEEE 754 / Higham / LAPACK / ASME V&V 20 / NASA-STD-7009 / DO-178C） | **写或改任何测试前**；判断"这条判据够不够标准"、阈值该怎么定、覆盖率数字该怎么解释时 |
| `docs/standard/04-test-writing.md` | **验收体系导读 + 目录规范 + gtest 写法规范（§5.7，唯一真源）**：三层各防什么事故（smoke 管编译 / ctest 管算法 / apps 与 pyapps 看现象）+ 命名与输出硬契约 + `TEST`/`TYPED_TEST` 怎么选 / `EXPECT_EXACT_THROW` / 计数口径 + 加东西的检查表 | 往 `demo/` 加任何文件前；写或改 gtest 用例前；或想快速知道"某个用例保护了什么" |
| `docs/pitfalls.md` | **口径与踩坑**（判据病态、共轴掩盖、holonomy 口径、泛型域、实例化才叫落地） | 判据出怪数、或怀疑"实现错"时 |
| `docs/prompt-gtest-migration.md` | **迁移流程 prompt（已近尾声，只剩 `core/tensor`）**：机械映射表 / 每文件流程含注入对照 / 改公共 `CMakeLists.txt` 的并发注意事项。**写法规则不在这里，在 `docs/standard/04-test-writing.md` §5.7** | 要把某个 `demo/` 用例迁到 gtest 时，**整份**交给执行者 |
| `docs/eng-competency.md` | **工程能力 60/80 基线**（四赛道检查点、赛道重叠矩阵、本仓现状对照）。**只管"能做出来"** | 评估"这个件做到什么程度算过关"，或对岗位要求时 |
| `docs/baseline-levels.md` | **四线 × 三档（60/80/90）× 两把尺子**（学习 vs 工程）。覆盖 **数学 / 数学物理 / CG / CS**；含**反例判据（§0.6 一票否决）**与**验证机制（§0.7）** | 自我评估"我到哪一档了"、区分"读懂"与"做出来"、找**降档信号**时 |
| `docs/interview-map.md` | **三方向 × 学科线的档位要求**（C++ 后端 / 算法测开 / CG）。回答"为了这个方向的面试，每条线要到哪一档"；**§5 面试深度 6 问 + §6 明确不做**（原 `interview-depth.md` 已并入） | 准备某个方向的面试、判断"这块要不要补"时 |
| `docs/engineering-readiness.md` | **工程化就绪与求职证据清单**：关 1-2-3 判定链、资产实测盘点（含"完成度未验"清单）、P0/P1/P2 与每条判据、不许写进简历的五条。**不含排期** | 想知道"什么算做到了"、或评估某份外部清单/候选项目该不该接时 |
| `graphics/demo/pyapps/tensor-convention.md` | pyapps 层张量记号约定（轴序 = 指标序、上下标进变量名、einsum 即文档） | 写 pyapps 张量脚本时 |
| `docs/env-git.md` | git 写操作被沙箱拒绝的成因与处理（锁文件清单、worktree 补法） | git 报 `Operation not permitted` / `File exists` 时 |
| `docs/doc-checkup.md` | 文档体检清单（低频，每月一次） | 大改文档后 |
| `learning-web/AGENTS.md` | 笔记 web 化的**入口规约**（真源约定、四问判据、硬规则、红线）｜ 在子仓内，只能按绝对路径访问 | 动 `learning-web` 任何东西之前 |
| `learning-web/DESIGN.md` | 笔记 web 化的架构与契约（决策 D1–D8、数据流、契约样例） | 动契约 / 渲染器 / `build/` 之前 |
| `11408-notebook/LEARNING.md` | **11408 考研学习引擎**（冲刺日历、刷题自主权、判卷/遗忘/归档工作流） | 会话涉及考研学习时，学哪个模块读对应 `modules/` |
| `11408-notebook/PROGRESS.md` | 11408 学习进度仪表盘（唯一进度真源） | 11408 学习会话开场 |
| `11408-notebook/AGENTS.md` | 11408 归档规约（对话/照片 → ipynb，只追加） | 归档或判卷照片时 |
| `learning-408/README.md` | 408 实践代码导航（**主题 → 代码映射真源**）｜ 独立子仓，只能按绝对路径访问 | 复习 408 要引实践代码时，**先读它再引代码，不得凭记忆编造路径** |

> **已删除（2026-10-26 / 10-28）** —— 下面这些路径**已不存在**，内容都已迁走，别再按旧路径找：
>
> | 已删除 | 内容现在在哪 |
> |---|---|
> | `learning-todo/matrix.md`、`docs/matrix.md` | **已彻底删除**。三处接管：红线 → `docs/standard/02-redlines.md` §0；**数值契约（除零/容差/错误类型/布局）→ `docs/standard/01-numerics.md`**；张量契约 → `tensor.hpp` 头注释。**源码里的 `matrix.md §N` 是历史出处，不是可跳转链接**，解码表见 `docs/standard/01-numerics.md` §9 |
> | `learning-todo/route-math.md` | `docs/route-math.md` |
> | `learning-todo/interview-depth.md` → `docs/interview-depth.md` | **两处都已删除（2026-10-28）**：并入 **`docs/interview-map.md` §5（面试深度 6 问）/ §6（不做）** |
> | `learning-todo/ns-progress.md` | `docs/math-log.md` |
> | `learning-todo/{math-plan,fan-plan,lie-plan}.md` | `docs/route-math.md`（口径警告在 `docs/pitfalls.md`） |
> | `learning-todo/stage1-wrapup.md` | `NOW.md` + `docs/interview-map.md` |
> | `graphics/plan.md` | 红线 → `docs/standard/02-redlines.md` §0；`V*` 编号对照 → §4 |
>
> **`docs/logs/` 与 `docs/math-log.md` 的历史条目仍按这些旧路径引用** —— 那些引用现在指向
> 不存在的文件，**属于历史记录，不要修**（改历史等于造假）。

**真源约定（避免重复维护）**：同一条事实只在一个文件里定义，别处只引用不重述。
各主题的真源已在上表「内容」列标出，此处不再逐条复述。只额外强调三条：
**引用 408 实践代码前必读 `learning-408/README.md`**（不许凭记忆编造路径）；
**git 环境坑只写在 `docs/env-git.md`**；**判据与踩坑只写在 `docs/standard/02-redlines.md` + `docs/pitfalls.md`**。

### 文档分三类（2026-10-26 定 —— 这是防腐化条款）

用户原话：「大阶段的 plan 没有意义，我也不会按着他来。每段时间都要整理一次文档，没有意义。」
据此把文档按**是否会腐化**分三类，越线即违规：

| 类 | 文件 | 允许写什么 |
|---|---|---|
| **滚动** | `NOW.md`（**唯一**） | 可以写"接下来做什么"。1–3 周一版，过期**整篇重写**，不追加、不归档、不留历史 |
| **契约/参考** | `docs/standard/`（01–05，**开发手册**）、`docs/pitfalls.md`、`docs/route-math.md`、`docs/interview-map.md`、`tensor-convention.md`、`docs/*.md`、`README.md` | **只写"是什么"。禁止写：下一步、阶段编号、月份、时间表、进度、验收关卡** |
| **就绪度台账** | `docs/engineering-readiness.md`（**唯一**） | 允许写**状态（带实测日期）+ 判据 + 阻塞关系**；`P0/P1/P2` 只表示「谁挡住谁」，**不表示先后安排**。**仍禁写**时间、排期、阶段编号、月份。**每行必须带「现状」列** —— 缺了它就不是台账，是愿望清单。**更新触发**：某行状态变了就只改那一行 + 改日期，**不做定期整体重写**（台账腐化的唯一形态是「状态变了但没改」） |
| **历史** | `docs/logs/<YYYY-MM>.md`（按月的进度日志）、`docs/math-log.md`（数学线日志）、`math-notebook/*.tex`、`learning-todo/imgs/` | append-only，可写日期与既成事实 |

> **产物不进父仓**：二进制/大文件（PNG、会话 ipynb）→ `learning-todo/`（独立仓）。
> 判断标准：**能进 git 的文本 → 父仓；二进制/大产物 → learning-todo。**

**日志写什么**（2026-10-28 用户要求精简。原话：「log 是不是只用持久化有用的信息？记录这么多 log 对于 agent 和我都没啥意义吧」）：

| 写 | 不写 |
|---|---|
| **踩了坑且下次会再踩**（现象 → 根因 → 解法） | 「我读了什么文件」「我改了哪几行」 |
| **推翻了什么旧口径**（旧说法 → 新说法 → 为什么） | 过程的试错（除非试错本身有教训） |
| **实测数字**（带条件：机器 / 规模 / 容差） | 计划与排期（那是 `NOW.md`） |
| **误判与更正**（错在哪、怎么发现的） | 常规提交的流水账 |

**判据一句话**：半年后的我看到这条，能不能少踩一次坑？不能就不写。

**禁止事项（硬规则）**：

1. **不得新建任何大阶段计划** —— 「阶段 1–6」「八刀路线」「扇面切片清单」「六阶段读书表」
   这类东西一律不再产生。要做的事只进 `NOW.md`，1–3 周为限。
2. **不得周期性"整理文档"** —— 整理只在两种情况下发生：触犯 `docs/doc-checkup.md` 的某一条，
   或用户明确要求。**"定期梳理一遍"本身不是理由。**
3. **旧路径不保留跳转页**（2026-10-26 用户改口径）。删/迁后 `docs/logs/` 里的历史引用会指向不存在的
   文件 —— **那是历史记录，不许修，也不必补兼容层**。
   **删前唯一必做的检查**：这个文件是否兼任**契约真源**（红线 / 判据 / 阈值 / 编号）？
   是则先把那部分原样搬走（`docs/standard/02-redlines.md` §0）再删。
   实例：`graphics/plan.md` 看着是"阶段计划"，实际 §0 是**设计红线 #1–#5 的唯一真源**，
   已抢救进 `docs/standard/02-redlines.md` §0。⇒ **"看起来是计划"≠"只有计划"。**

---

## 二、背景（为什么这么要求）

用户是**非数学专业出身**（有高等数学基础）在自学数学系，目标是拿到
**PDE 与计算机图形学所需的工程数学基础**。

**目标的口径（2026-10-14 用户定）**：NS 方程只是**打开整个学习路线的钥匙**，
用来选题与排序，**不代表这些基础不重要** —— 基础本身就是目标之一。
因此 agent 在排期建议里不得把「暂时用不到」当成长期降低某块基础的理由；
推迟只意味着「排到它的消费点再学」，不意味着「可以不学」。

因此默认取向是：**严谨优先于速度，直觉优先于形式化。**
特别复杂或纯技巧性的习题可以降级，但基础概念不允许含糊。

### 工程落脚点与口径

- **多仓结构与进度真源**：见 §一 文档地图 与 §七（子仓各自独立、父仓不跟踪、须绝对路径访问）。
  用户原话：这些子仓「都是外部的子仓，只是放到一起方便编程」。
- **不再提起的决定**：`graphics/` 定位偏窄这件事用户已明确决定「保持现状」——
  **不要再提**，也不要在排期建议里隐含否定它。
- **两条通用工程事故的本仓实例**（通用规则在用户级 `MEMORY.md`，实例见 `.workbuddy/memory/2026-10-17.md`）：
  ① 「读—改—写」脚本不幂等 ⇒ `graphics/demo/linalg/expm.cpp` 的 `[E]` 段被插两遍、`redefinition` 构建失败；
  ② 整文件 Write 覆盖未提交 WIP 后，靠 VSCode 本地历史恢复 `graphics/src/linalg/solve.hpp`（2026-10-14）。

---

## 三、命令

```bash
uv sync                                     # 安装/同步 Python 依赖
uv run pytest                               # Python 测试（testpaths 限死在 pyapps/tests）
./graphics/scripts/fetch_deps.sh            # C++ 第三方依赖预下载（gtest）+ Python 工具（gcovr）
                                            #   --verify 只校验 | --force 重下 | --clean 清理
cmake -S graphics -B graphics/build -DCMAKE_BUILD_TYPE=Debug
cmake --build graphics/build -j             # 构建 C++ 库与 demo
ctest --test-dir graphics/build --output-on-failure   # 跑 C++ 测试
./graphics/run_tests.sh                     # C++ 测试一键入口(配置+构建+ctest)
                                            #   -c 从零构建 | -d 打各用例内部明细 | -w 开 -Wall -Wextra
                                            #   --coverage 出 gcovr 报告(分母只算 src/) | -h 帮助
latexmk -pdfxe -interaction=nonstopmode main.tex   # 编译笔记（在 math-notebook/ 下执行；引擎坑见 §七）
bl image generate --model qwen-image-3.0-pro --watermark false --size "2048*2048"
```

---

## 四、代号速查

项目文档里大量使用缩写引用，释义如下：

- `B1` / `G3` / `G4` / `H5` / `E1` … = `math-notebook/<X>_*.tex` 内的 `\subsection{X#.}` 编号
  （`A_analysis`→A、`B_algebra`→B、`C_partial`→C、`D_classic`→D、`E_Field`→E、
  `F_quantum`→F、`G_numeric`→G、`H_cg`→H、`I_fluid`→I、`J_rtx`→J、
  `K_Feyman`→K、`L_Feyman`→L、`M_addition`→M、`P_computation`→P、
  `Q_topology`→Q、`R_complex`→R）
- `de1`–`de4` = `math-notebook/diffrential/de*.tex`（拉格朗日/哈密顿篇的「第 N 层」）
  > ⚠️ 目录名 **`diffrential` 就是这么拼的**（少一个 `e`），是真实存在的目录，
  > **不要「修正」成 `differential`** —— 改了会直接找不到文件。
- `lie1`–`lie3` = `math-notebook/li/lie*.tex`（李群篇）
  > 历史改名（`B_algbra`→`B_algebra`、`M_addtion`→`M_addition`、计算必修 `G1`–`G9`→`P1`–`P9`）
  > 见 `docs/doc-checkup.md` §历史改名记录；见到旧名按新名理解。
- `§NN.N` = **编译后**的全局章节号（`main.pdf` 里的编号），见下方警告
- `L0`–`L5` = **已废弃**的 NS 学习路线关卡（2026-10-23 被十段表取代，十段表见 `route-math.md`）。
  旧文里见到按层理解即可，**不要再使用**。
- `V1.1`–`V6.4` = **已退役**的验收项编号（2026-10-26）。对照表见 `docs/standard/02-redlines.md` §4，
  **只为读懂旧日志存在，不表示任何计划**。
- `Gate A/B/C` = `dev-progress.md` 的小项目启动门槛（数学与工程的**双条件**）

> **两个必须区分的东西**
> 1. **验收项写 `V*`，笔记代号写字母+数字**。历史上验收项用过 `A1`、`B1`、`E1` 这类裸字母编号，
>    与笔记代号（`B1`、`E1`…）撞名，是 agent 误读的主要来源，**已废弃**。
> 2. `§NN.N` 是全局编译编号，**插入新的 `.tex` 就会整体位移**。引用时优先写文件内编号（`B1`、`G1.1`），
>    只有必须跨篇交叉引用时才用 `§`，并注明可能漂移。

---

## 五、符号与书写作用域

| 场合 | 写法 |
|---|---|
| 聊天回复 | LaTeX 渲染：**一律用单行行内 `$…$`**（2026-10-26 用户定：行内禁 Unicode/ASCII 混排公式，如 `J^i_j`）；不输出裸 LaTeX 源码。**`$$…$$` 不许跨行**，见下方渲染坑 |
| 数学内容文档：`.ipynb`、`learning.md` | KaTeX：行内 `$…$`、行间 `$$…$$` |
| 工程文档：`docs/standard/02-redlines.md`、`docs/pitfalls.md`、`dev-progress.md`、`NOW.md`、`AGENTS.md`、`README.md`、`docs/*.md` | ASCII：`A^T`（转置）、`A^H`（共轭转置）、`[A,B] = AB − BA`（对易子） |
| C++ 代码与注释 | 同上一行（ASCII） |

**工程文档的统一细则（2026-09-22 起生效）**

- **上标一律用 `^`**，不用 Unicode 上标字符：写 `A^T`、`A^H`、`A^-1`、`n^2`、`h^4`、`O(n^2)`、`|ψ|^2`、`χ^2`，
  不写 `Aᵀ`、`Aᴴ`、`A⁻¹`、`n²`、`h⁴`、`O(n²)`、`|ψ|²`、`χ²`；`½` 写 `(1/2)`。
- 其他符号（`∫ Σ ∇ Λ Φ θ ω μ π δ ε ∞ ≈ ≤ ≥ ⟨⟩ ‖·‖ · −`）保持现状 —— 它们不是"两套写法"，是标准数学排版字符。
- **历史条目不动**：`ns-progress.md` 的会话日志是 append-only，旧条目里的 Unicode 写法保留原样；
  **新写入的内容**按上面的细则来。

> 判定规则很简单：**给 agent / 终端读的用 ASCII，给 Jupyter 渲染的用 KaTeX。**
> 同一份文档内不要混用两套写法。

**聊天回复的渲染坑（2026-10-30 用户反馈「碰到好几次了」，硬规则）**

- **`$$…$$` 块不许跨行。** 渲染器按行切分，跨行的 `$$` 块会被截断成「未闭合的 `$`」，
  报 `parse error: katex cannot use function '$' at position N`，整条消息的公式全不显示。
- 因此**优先只用单行行内 `$…$`**，一条公式一行；需要「两个式子并列」就拆成两行，
  不要用 `\qquad` 硬塞进同一个块。
- 避免这些在部分渲染器上不稳的写法：`\displaystyle`、`\operatorname`、`\mathsf`、`\big(` / `\Big(`。
  用 `\mathrm{}`、`\left(...\right)`、`\top` 代替。
- 一条消息里公式很多时，**宁可变丑也不要跨行** —— 报错时用户拿不到任何公式。

---

## 六、硬规则

### 数学

- **正确性第一。** 一个符号或函数写错就会浪费大量时间。**不确定就明确标注「待核」，不要含糊过去。**
- 先给直觉，再上定理；英文定理一律用括号附中文；希腊/拉丁字母附读法；集合类符号附解释。
- 复杂表达式必须拆解注解，不能只丢一个式子。
- 明确标出「谁是谁的基础」「谁解决什么问题」「历史上是被什么逼出来的」。
- 纯技巧性或过于严苛的习题可降级：**每节最多保留 1 道硬题**。

### 输出

- terminal 输出当课堂讲义用；`.ipynb` 当黑板与笔记用。
- **会话 ipynb 不再归档**（`learning-todo/chats/` 已于 2026-10-26 删除）。需要留档时，
  由用户当次指定路径，不要自建目录。
- **生成产物**一律进 `learning-todo/imgs/`（按主题分子目录，最多两级）。
- 只有明确要求写代码时才输出代码，不要附带多余的验证性代码。

### 图像生成（阿里云百炼 CLI）

- 目标是**自学导读 / 知识图谱**，不是海报：知识密度要高、字体不要大、不要醒目标题。
- 一律使用 `bl image generate --model qwen-image-3.0-pro`（走 Token Plan 订阅）。
  `qwen-image-3.0` 非 pro 版只扣免费额度且余额少，**不要默认使用**。
- 产物保存到 `learning-todo/` 及子目录（图片默认 `learning-todo/imgs/`，可按主题分类，**最多两级子目录**）。
- 尺寸参数含 `*` 时必须加引号（zsh 通配符）：`--size "2048*2048"`。
- 生成后**必须读图校验**数学内容（公式、坐标轴刻度、箭头指向）；有错就重出，或明确告知用户瑕疵。
- AI 生成图的坐标轴刻度数字经常乱码 → **讲义级精确配图改用 matplotlib 代码绘制**。

### 编程

- 介绍语言特性或设计写法时，**先讲它背后解决了什么问题**，再讲语法。
- C++ 使用 C++20；矩阵与线代的既定设计以**各头文件顶部注释** + `docs/standard/02-redlines.md` §0 为准，不要擅自改动（红线见第九节）。
- **写 / 改任何测试前先过 `docs/standard/03-test-standard.md`**（门禁 G1–G8）：阈值必须有误差预算依据、
  异常判精确类型、覆盖率只看未解释行、每用例至少一次注入对照。说不清"这条判据为什么是这个数"
  就是没做完 —— 这一条对 `graphics/` 全部测试生效，不只 `demo/`。

### `graphics/src/**/*.hpp` 注释结构（2026-10-29 定，三段式）

每个头文件按**固定三段**组织，**不许把公式散落在实现处**：

| 段 | 位置 | 写给谁 | 允许写什么 | 会腐化吗 |
|---|---|---|---|---|
| **① API 契约** | 文件开头 | 调用方 | 签名、形状、容差、异常类型、前置条件、不变量、用法 | 不会 |
| **② 调用顺序 + 内部机制** | 紧贴实现 | 维护者 | 为什么是这个算法、调用顺序、为什么不用另一种 | 慢 |
| **③ 数学公式与符号约定** | **文件末尾** | 学习者 + 未来自己 | 公式推导、编号、实测数字、踩坑与症状 | 慢 |

硬规则：

1. **① 段禁止**出现「待实现 / V1.2 / S2a / 日期」—— 这些一定会过期。
   ③ 段允许过时，但**必须带日期**并标明这是历史。
2. **公式只在末尾写一次**。实现处只写「公式见末尾 (Xn)」+ 工程理由。
   同一公式抄两处必然漂移（`eigen.hpp` 就发生过：头部 ③ 段与实现处各一份 2×2 旋转公式）。
3. **末尾必须有「符号表」**：代码里出现的每个符号（包括循环变量 i/j/k、
   θ、λ、σ、ε、halt 记号）都要列出它数学上是什么。这是**最低标准**。
4. **公式编号用「文件专属前缀 + 序号」**：`(Q1)` 四元数、`(MA1)` 矩阵、
   `(SO1)` so(3)、`(C1)` cholesky… **前缀必须全局唯一**，不许两个文件共用 `(M1)`。
5. 引用已删除文件的旧编号（`matrix.md §N`）一律改写为**文件名或内联说明**，
   不留指向不存在文件的指针（对照表见 `docs/standard/01-numerics.md` §9）。
6. 内容确实没有数学的极小文件（如 `scalar_traits.hpp` 只有一条前向声明）
   可以不加 ③ 段，但**必须在 ① 段说明为什么没有**。

写判据时配套的「判据边界表」见 `docs/standard/04-test-writing.md` §4.3.1。

---

## 七、环境与已知坑

- **Python**：项目用 uv 管理（`.venv` + `pyproject.toml` + `uv.lock`，Python 3.14，见 `.python-version`）。
  跑命令用 `uv run xxx`，装包用 `uv add xxx`。
  **禁止**使用系统 `python3`（`/usr/bin` 的 3.9.6）或裸 `pip install`。
  全局 `python3` 是 uv 托管的 3.14（`~/.local/bin`）；Homebrew python 已卸载，**不要再装回**。
- **四子仓**：`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-408/` 是**独立 git 仓**，各有自己的 remote，
  父仓不跟踪（无 `.gitmodules`、无 gitlink）。
  → 它们在 `git worktree` 与新的 clone 中**都不出现**，必须用绝对路径访问
  （如 `~/develop/learning/learning-todo/`）；**改动须在各自仓内提交**。
- **LaTeX 必须走 xelatex**：`latexmk -pdfxe`。若用 `-pdf`（走 pdfLaTeX），ctex 会报
  `fontset 'mac' unavailable` 并**卡在交互输入**等键盘，命令永远不返回（2026-09-24 实测）。
- **git 危险操作已于 2026-10-30 被无条件允许** ⇒ **沙箱不再拦，命令会真的执行**。
  风险位置因此翻转：从「命令被拒」变成「命令成功且不可逆」。
  **破坏性命令（`reset --hard` / `clean` / `checkout .` / `push --force` / `branch -D` / `stash clear`）
  执行前必读 `docs/env-git.md` §三**：分级禁令、四步仪式、reflog 救不了什么。
  两条最容易出事的：**`git clean -fdx` 会删掉 6 个独立子仓 + `third_party/`**；
  **`git add -A` 在多 agent 并行时会截胡别人的改动**。
- **（备用）git 写操作偶发被拒**：`commit` / `update-index` / `branch -D` / `worktree remove` 报
  `unable to unlink .../.git/index.lock: Operation not permitted`，并级联出
  `Another git process seems to be running`（看着像随机失败，其实是前一次失败的回声）。
  **处理**：用 shell `rm -f` 删掉**具体那一个**锁文件 → **立刻重跑**，循环 3–8 次基本必过。
  细节（成因、锁文件清单、worktree 补法）→ `docs/env-git.md` §二；skill `gitsandbox-write-workaround`。
- 全仓递归 `grep` / `ls -R` 容易被沙箱拒绝 → 改用结构化的文件检索工具。
- **`git add -A` 会带进不该进的东西**：`graphics/.cache/`（clangd 索引）、`__pycache__`、
  临时残留（如 `README.mdXXXXXX` 这种「主名 + 随机 6 字符」的原子写入残留）。暂存后必看 `git status`。
- **子仓嵌套三层**：`learning-408/raft/craft` 属于 **`learning-408/raft`** 仓，不是 `learning-408`。
  在错的层跑 `git status` 看不到改动 ⇒ 先 `git rev-parse --show-toplevel`。

---

## 八、目录用途

> 各仓**职责与状态**见 `README.md` §仓库职责（真源）；本节只记 agent 操作时需要的内部结构。

- `math-notebook/`：LaTeX 笔记（`.tex`，由 `main.tex` 统一 `\input`，已编译 `main.pdf`）
- `graphics/`：C++ 图形/线代引擎（`src/` 头文件库；`demo/<模块>/` 为 ctest 验收用例，
  一键入口 `run_tests.sh`；`demo/apps/` 为**附加区**——现象演示，不注册 ctest，用 `run_apps.sh` 跑；
  `test/` 是早期 C 实验与 notebook，与 ctest 无关）
- `learning-todo/`：**产物存档仓**（独立 git 仓，父仓不跟踪）。实际只有 `README.md` + `imgs/`
  （图 59 MB）。**文档不放这里** —— 2026-10-26 已全部搬回父仓 `docs/`；数学日志 → `docs/math-log.md`。
- `learning-viz/`：职责**收窄为计算/生成层**（Flask `/api/viz/*` + ImGui/matplotlib 本地渲染）；
  **不再承担笔记转换**（`notes_pipeline` 已移出）
- `learning-web/`：笔记 web 化的全部落地：`build/`（转换，Python）+ `graph/`（语义边真源）
  + `src/`（Vite 外壳）+ `dist/`（产物，gitignore）
- `11408-notebook/`：11408（政治/英一/数一/408）考研学习体系，五件套分工
  （`AGENTS.md` 归档规约 + `LEARNING.md` 学习引擎 + `TOOLKIT.md` 图技能 + `modules/` 模块路线，
  真源约定见其内部文件地图）。**只追加 ipynb，不改已有单元**
- `learning-408/`：408 实践代码汇总仓。本体只保留一份**主题 → 代码导航**（`README.md`），
  三个实践子仓 `jos/`（操作系统）、`cs144/`（网络）、`csapp/`（组成）被其 `.gitignore` 忽略、各自独立管理
- `docs/`：外移文档（`env-git.md` 环境坑、`doc-checkup.md` 低频体检清单）
- **四个子仓与父仓的关系、路径坑**见第七节；依赖约定：**子仓都不建自己的 `pyproject.toml`**，
  `uv add` 会写进**父仓** `pyproject.toml` + `uv.lock`

---

## 九、不要修改（Do Not Modify）

- **四个子仓不属于父仓**：`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-408/` 的改动只能在各自仓内提交。
- **`Matrix<T>` 的既定设计**（哑容器、不加缓存层、不把算法塞进类、实复差异只走 traits）：
  这些已在**各头文件顶部注释**里定稿。需要改设计，**先改注释或 `docs/standard/02-redlines.md` §0 并写清理由**，再动代码。
- **已写好的 `.ipynb` 单元**：只追加新单元，不重写旧单元。
- **`math-notebook/` 下的笔记**：非明确指示，不要修改。

---

## 十、提交

- **未经明确要求不要 `git push`**；在工作区内可以正常 `git add` / `git commit`。
- 提交信息用中文短句，说明**做了什么**，而不是罗列改了哪些文件。

**危险操作的自我审查（2026-10-30 用户无条件允许后新增，替代消失的沙箱闸门）**

> 全文与事故档案 → `docs/env-git.md` §三。这里只放**每次提交都要过一遍**的四条。

1. **机械允许 ≠ 被授权。** 判据只有一条：用户在这个会话里有没有要我做这件事。没要就不做。
2. **一律按路径 `git add <file>`，禁止 `git add -A` / `git add .`。**
   多 agent 并行时那会截胡别人的改动；也会把意外内容带进索引。
   加完先 `git status --short` 复核一遍再 commit。
3. **`git clean` 永远不加 `-x`。** 本仓 `.gitignore` 里登记了 6 个独立子仓
   （`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-benchmark/`、
   `11408-notebook/`、`learning-408/`）+ `graphics/third_party/` + `.venv/`，
   `-x` 会把它们连同各自的历史一起删掉，父仓无法恢复。
4. **任何会丢工作区改动的操作**（`reset --hard` / `checkout .` / `restore .` / `stash drop`）：
   先 `git status --short` 看现场 → `git branch backup/pre-op-$(date +%H%M%S)` 建零成本快照 →
   **在会话里写出「我要执行 X，会丢失 Y」** → 才执行。
   **`reflog` 救不了未提交的改动**，别拿它当兜底。

---

## 十一、安全

- 不在聊天或文件中回显完整 API Key，也不要输出 `.env` 的内容。
- `bl` 已配置好鉴权，**无需**在命令里传 `--api-key`。

---

## 十二、文档体检

**低频**（每次大改文档后，或每月一次），不必每个 session 做。7 类历史漂移、对应改法、
以及历史改名记录（`B_algbra`、`G1`–`G9`、`notebook/` 等）→ `docs/doc-checkup.md`。
