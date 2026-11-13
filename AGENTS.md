# AGENTS.md — 项目协作规约（每个 session 自动加载）

> **读者**：编码 agent ｜ **最后更新**：2026-11-13
> **本文是入口文件**。展开内容按「文档地图」**按需读取，不要一次性全读**。
> **主仓边界（2026-11-13）**：本仓只做 graphics 工程 —— 写对、对标岗位、上报进度。
> 数学学习与整体规划**不在本仓**（`notebook` / `learning-todo`）；本仓文档不承载它们的进度。

---

## 一、文档地图

**完整地图 → `docs/INDEX.md`**（唯一维护逐文件表的地方：**作用 × 维护纪律**两轴表、
按任务选入口、「一条事实只在一个文件里定义」全仓分工表、冲突优先级）。
**本节不再重复维护逐文件表** —— 同一张表维护两处必然漂移。

**按任务找入口 → `docs/INDEX.md` §2**（含「现在做什么 / 写到哪 / 怎么验 / 找某份文档」全部分流）。
**已删除路径 → `docs/INDEX.md` §6 迁移沿革** —— 那里是唯一一份，本节不重复；
`docs/logs/` 里的旧路径引用**属历史记录，不要修**（改历史等于造假）。

**真源约定**：同一条事实只在一个文件里定义，别处只引用不重述。全仓分工表 → `docs/INDEX.md` §4。
三条最容易违反的：**引用 408 实践代码前必读 `learning-408/README.md`**（不许凭记忆编造路径）；
**git 坑只在 `docs/runbook/env-git.md`**；**判据与踩坑只在 `02-redlines.md` + `pitfalls.md`**。

### 文档分四类（2026-11-13 换轴；原「三类」按形态分，已废）

用户原话：「大阶段的 plan 没有意义，我也不会按着他来。每段时间都要整理一次文档，没有意义。」
判类看**作用**，越线即违规：

| 类 | 文件 | 允许写什么 |
|---|---|---|
| **写对**（契约/参考） | `README.md`、`CONTRIBUTING.md`、`docs/INDEX.md`、`docs/standard/`（01–05）、`docs/design/`、`docs/reference/`、`docs/runbook/`、`docs/context/`、`graphics/demo/pyapps/tensor-convention.md` | **只写"是什么"。禁止写：下一步、阶段编号、月份、时间表、进度、验收关卡**。增删或改名 → 同步 `docs/INDEX.md` §1 |
| **对标岗位** | `docs/career/roles.md`（岗位 → 载体 / 缺口）、`docs/career/interview.md`（做出来怎么讲） | 只写**岗位要求与证据形态**；不写"我现在到哪一档"（外仓），不写简历 |
| **上报进度** | `NOW.md`（滚动，**唯一**）、`docs/status/progress.md`（现状）、`docs/status/readiness.md`（就绪度）、`docs/status/doc-register.md` | `NOW.md` 可写"接下来做什么"，1–3 周一版，过期**整篇重写**。台账允许**状态（带实测日期）+ 判据 + 阻塞关系**；`P0/P1/P2` 只表示阻塞，**不表示先后**。**仍禁写**时间、排期、阶段编号。**每行必须带「现状」列**；状态变了只改那一行 + 改日期 |
| **历史** | `docs/logs/<YYYY-MM>.md`、`CHANGELOG.md` | append-only，可写日期与既成事实 |

> **文本归属（2026-11-13 修订）**：**代码仓只放工程文档**。跨仓的规划、学习内容、二进制产物
> 一律不进本仓。旧的「能进 git 的文本 → 父仓」口径已作废 —— 它会与「`learning-todo` 管整体规划」冲突。

**日志：一行制**（2026-10-31 用户定）。`docs/logs/` 的新条目只写一行：

```
- 2026-11-02 ｜ 一句话（做了什么 / 为什么） ｜ → 真源 §N
```

**只写四类，全部带指针**：踩了坑（→ `pitfalls` §N）／推翻旧口径（→ `02`/`01` 编号）／
实测数字（→ 真源）／误判与更正（→ 真源）。
**不写**：「我读了什么文件」「我改了哪几行」、过程试错、计划排期、常规提交流水账。
**判据**：半年后的我看到这条，能不能少踩一次坑？不能就不写。
**唯一例外**：真源里没有的（动机、跨事件因果）可写 2–3 行，但必须标「无其它真源」——
这是 log 存在的唯一理由（它按**事件**聚合，`git log` 按**改动**聚合）。
**旧条目不改**（append-only），规则只约束 2026-10-31 之后。

**禁止事项（硬规则）**：

1. **不得新建任何大阶段计划** —— 「阶段 1–6」「八刀路线」「扇面切片清单」「六阶段读书表」
   这类东西一律不再产生。要做的事只进 `NOW.md`，1–3 周为限。
2. **不得周期性"整理文档"** —— 整理只在两种情况下发生：触犯 `docs/runbook/doc-checkup.md` 的某一条，
   或用户明确要求。**"定期梳理一遍"本身不是理由。**
3. **旧路径不保留跳转页**。删/迁后 `docs/logs/` 的历史引用会指向不存在的文件 —— **那是历史记录，
   不许修，也不必补兼容层**。**删前唯一必做的检查**：它是否兼任**契约真源**（红线 / 判据 / 阈值 / 编号）？
   是则先把那部分搬走再删。实例：`graphics/plan.md` 看着是「阶段计划」，实际 §0 是**设计红线 #1–#5
   的唯一真源**，已抢救进 `docs/standard/02-redlines.md` §0。⇒ **「看起来是计划」≠「只有计划」。**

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

- **不再提起**：`graphics/` 定位偏窄这件事用户已决定「保持现状」，**不要再提**，
  也不要在给建议时隐含否定它。

---

## 三、命令

```bash
uv sync                                     # 安装/同步 Python 依赖
uv run pytest                               # Python 测试（当前无 Python 用例，见 pyproject.toml）
./graphics/scripts/fetch_deps.sh            # C++ 第三方依赖预下载（gtest）+ Python 工具（gcovr）
                                            #   --verify 只校验 | --force 重下 | --clean 清理
cmake -S graphics -B graphics/build -DCMAKE_BUILD_TYPE=Debug
cmake --build graphics/build -j             # 构建 C++ 库与 demo
ctest --test-dir graphics/build --output-on-failure   # 跑 C++ 测试
./graphics/run_tests.sh                     # C++ 测试一键入口(配置+构建+ctest)
                                            #   -c 从零构建 | -d 打各用例内部明细 | -w 开 -Wall -Wextra
                                            #   --coverage 出 gcovr 报告(分母只算 src/) | -h 帮助
```

---

## 四、编号约定

- **验收项 / 能力接口写带前缀的编号**（`IF-*`、`E-*`、`W*`）。历史上验收项用过裸字母，
  与笔记代号撞名 —— **新编号一律带前缀**。
- **笔记代号（`B1` / `E1` / `de1` / `lie1`）与 `§NN.N` 全局章节号属 `notebook` 仓**，
  本仓文档不再使用。读到旧文档里的这类引用，按「已迁出」处理，**不要去找定义**。
- `L0`–`L5`、十段表、`V1.1`–`V6.4` = **全部已废弃**，只为读懂旧日志存在
  （对照表 `docs/standard/02-redlines.md` §4）。**都不要再使用。**
- `Gate A/B/C` = `docs/status/progress.md` 的小项目门槛。

---

## 五、符号与书写作用域

| 场合 | 写法 |
|---|---|
| 聊天回复 | LaTeX 渲染：**一律用单行行内 `$…$`**（2026-10-26 用户定：行内禁 Unicode/ASCII 混排公式，如 `J^i_j`）；不输出裸 LaTeX 源码。**`$$…$$` 不许跨行**，见下方渲染坑 |
| 工程文档：`docs/standard/02-redlines.md`、`docs/runbook/pitfalls.md`、`docs/status/progress.md`、`NOW.md`、`AGENTS.md`、`README.md`、`docs/*.md` | ASCII：`A^T`（转置）、`A^H`（共轭转置）、`[A,B] = AB − BA`（对易子） |
| C++ 代码与注释 | 同上一行（ASCII） |

**工程文档的统一细则（2026-09-22 起生效）**

- **上标一律用 `^`**，不用 Unicode 上标字符：写 `A^T`、`A^H`、`A^-1`、`n^2`、`h^4`、`O(n^2)`、`|ψ|^2`、`χ^2`，
  不写 `Aᵀ`、`Aᴴ`、`A⁻¹`、`n²`、`h⁴`、`O(n²)`、`|ψ|²`、`χ²`；`½` 写 `(1/2)`。
- 其他符号（`∫ Σ ∇ Λ Φ θ ω μ π δ ε ∞ ≈ ≤ ≥ ⟨⟩ ‖·‖ · −`）保持现状 —— 它们不是"两套写法"，是标准数学排版字符。
- **历史条目不动**（日志 append-only，旧条目里的 Unicode 写法保留原样）；**新写入的内容**按上面的细则来。

> 判定规则：**本仓文档一律 ASCII**；数学内容文档（KaTeX）已随 `notebook` 迁出。
> 同一份文档内不要混用两套写法。

**聊天回复的渲染坑（2026-10-30，硬规则，用户反馈「碰到好几次了」）**

- **`$$…$$` 不许跨行**：渲染器按行切分，跨行块被截断成「未闭合的 `$`」，报
  `parse error: katex cannot use function '$'`，**整条消息的公式全不显示**。
  ⇒ 只用单行行内 `$…$`，一条公式一行；并列式子拆两行，不要用 `\qquad` 硬塞。
- 避免不稳写法：`\displaystyle` / `\operatorname` / `\mathsf` / `\big(`。用 `\mathrm{}`、`\left(...\right)`、`\top`。
- 公式多时**宁可变丑也不要跨行** —— 报错时用户拿不到任何公式。

---

## 六、硬规则

### 输出

- terminal 输出当课堂讲义用；`.ipynb` 当黑板与笔记用。
- **会话 ipynb 不再归档**（`learning-todo/chats/` 已于 2026-10-26 删除）。需要留档时，
  由用户当次指定路径，不要自建目录。
- **生成产物**一律进 `learning-todo/imgs/`（按主题分子目录，最多两级）。
- 只有明确要求写代码时才输出代码，不要附带多余的验证性代码。

### 编程

- 介绍语言特性或设计写法时，**先讲它背后解决了什么问题**，再讲语法。
- C++ 使用 C++20；矩阵与线代的既定设计以**各头文件顶部注释** + `docs/standard/02-redlines.md` §0 为准，不要擅自改动（红线见 §九 + `02-redlines.md` §0）。
- **许可是 GPL-3.0-or-later**：引任何第三方代码/库前先查许可（只收 BSD/MIT/Apache），登记进 `THIRD_PARTY.md`；**GPL/AGPL 库不得链进 UE**（与 Epic EULA 冲突）。外部贡献需先确认许可兼容（暂不接受未约定许可的 PR）。
- **涉及架构的决定（分层 / 依赖方向 / 接口形态 / 数据格式 / 第三方库）先过「工业级基准」** ——`docs/standard/02-redlines.md` §0.0 的五个判别式：有对标物、依赖单向、说得清失败模式、可逆、有真源；并按 ADR-lite 记「选项 / 取舍 / 放弃项为什么不选 / 可逆性」。**说不清就不开工。**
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
- **五子仓**：`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-408/`、`notebook/` 是**独立 git 仓**，各有自己的 remote，
  父仓不跟踪（无 `.gitmodules`、无 gitlink）。
  → 它们在 `git worktree` 与新的 clone 中**都不出现**，必须用绝对路径访问
  （如 `~/develop/learning/learning-todo/`）；**改动须在各自仓内提交**。
  **`notebook/` 是单一仓**（2026-11-01 合并完成）：`math/`、`kaoyan/`、`projects/` 共用同一个 `.git`，
  remote 沿用原 `11408-notebook` 的地址。**没有内嵌子仓了**，不要按旧结构找 `kaoyan/.git`。
- **git 危险操作已被无条件允许**（2026-10-30）⇒ 沙箱不再拦，命令**真的会执行**。
  执行清单见 §十；成因与事故档案见 `docs/runbook/env-git.md` §三。
- **（备用）git 写操作偶发被拒**：`commit` / `update-index` / `branch -D` / `worktree remove` 报
  `unable to unlink .../.git/index.lock: Operation not permitted`，并级联出
  `Another git process seems to be running`（看着像随机失败，其实是前一次失败的回声）。
  **处理**：用 shell `rm -f` 删掉**具体那一个**锁文件 → **立刻重跑**，循环 3–8 次基本必过。
  细节（成因、锁文件清单、worktree 补法）→ `docs/runbook/env-git.md` §二；skill `gitsandbox-write-workaround`。
- 全仓递归 `grep` / `ls -R` 容易被沙箱拒绝 → 改用结构化的文件检索工具。
- **`git add -A` 会带进不该进的东西**：`graphics/.cache/`（clangd 索引）、`__pycache__`、
  临时残留（如 `README.mdXXXXXX` 这种「主名 + 随机 6 字符」的原子写入残留）。暂存后必看 `git status`。
- **子仓嵌套三层**：`learning-408/raft/craft` 属于 **`learning-408/raft`** 仓，不是 `learning-408`。
  在错的层跑 `git status` 看不到改动 ⇒ 先 `git rev-parse --show-toplevel`。

---

## 八、目录用途

> 各仓**职责与状态**见 `README.md` §仓库职责（真源）；本节只记 agent 操作时需要的内部结构。

- `notebook/`：**笔记与学习内容仓**（独立 git 仓，父仓不跟踪）。`math/`（LaTeX 笔记）· `kaoyan/`（考研体系）
  · `projects/`（工程笔记）。**学习准则 `LEARNING.md`（方法层唯一真源）、题库 `math/question-bank.md`、
  教材读法 `math/READING.md` 都在这里**。结构细节见该仓 `README.md` / `kaoyan/AGENTS.md`，本仓不复述。
- `graphics/`：C++ 图形/线代引擎（`src/` 头文件库；`demo/<模块>/` 为 ctest 验收用例，
  一键入口 `run_tests.sh`；`demo/apps/` 为**附加区**——现象演示，不注册 ctest，用 `run_apps.sh` 跑；
  `test/` 是早期 C 实验与 notebook，与 ctest 无关）
- `learning-todo/`：**跨仓规划 + 产物仓**（独立 git 仓，父仓不跟踪）。
  `levels.md`（档位）、`coverage.md`（能力覆盖）、`math-log.md`（学习日志）、`imgs/`（59 MB）、`daily/`（每日执行）。
  **主仓不依赖其内容**，引用只写仓名。
- `learning-viz/`：**几何算子仓**（Python + vtk）——读 `graphics` 的 `.npy + meta`，做
  contour / cut / streamline / glyph / clip，产 glTF / `.vtp`。**不算数、不做服务端**（A3/A5/A6）
- `learning-web/`：**笔记展示仓（纯独立）**（`build/` 转换 + `graph/` 语义边 + `src/` Vite +
  `dist/` 产物），与计算链路无关
- `learning-408/`：408 实践代码导航（`jos/` `csapp/` 等被其 `.gitignore` 忽略、各自独立管理）
- **五个子仓与父仓的关系、路径坑**见第七节；依赖约定：**子仓都不建自己的 `pyproject.toml`**，
  `uv add` 会写进**父仓** `pyproject.toml` + `uv.lock`

---

## 九、不要修改（Do Not Modify）

- **五个子仓不属于父仓**：`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-408/`、`notebook/`
  的改动只能在各自仓内提交。
- **`Matrix<T>` 的既定设计**（哑容器、不加缓存层、不把算法塞进类、实复差异只走 traits）：
  这些已在**各头文件顶部注释**里定稿。需要改设计，**先改注释或 `docs/standard/02-redlines.md` §0 并写清理由**，再动代码。
- **已写好的 `.ipynb` 单元**：只追加新单元，不重写旧单元。
- **`notebook/math/` 下的笔记**：非明确指示，不要修改。

---

## 十、提交

- **未经明确要求不要 `git push`**；在工作区内可以正常 `git add` / `git commit`。
- 提交信息用中文短句，说明**做了什么**，而不是罗列改了哪些文件。

**危险操作的自我审查（2026-10-30 用户无条件允许后新增，替代消失的沙箱闸门）**

> 全文与事故档案 → `docs/runbook/env-git.md` §三。这里只放**每次提交都要过一遍**的四条。

1. **机械允许 ≠ 被授权。** 判据只有一条：用户在这个会话里有没有要我做这件事。没要就不做。
2. **一律按路径 `git add <file>`，禁止 `git add -A` / `git add .`。**
   多 agent 并行时那会截胡别人的改动；也会把意外内容带进索引。
   加完先 `git status --short` 复核一遍再 commit。
3. **`git clean` 永远不加 `-x`。** 本仓 `.gitignore` 里登记了 6 个独立仓
   （`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-benchmark/`、
   `notebook/`、`learning-408/`）+ `graphics/third_party/` + `.venv/`，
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
以及历史改名记录（`B_algbra`、`G1`–`G9`、`notebook/` 等）→ `docs/runbook/doc-checkup.md`。
