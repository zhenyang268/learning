# AGENTS.md — learning 工作区工程协作规约

> **读者**：编码 agent。本文件管工程执行、数值契约、子仓边界与进度上报。
> `graphics/` 的工程目标是写对 / 对标岗位 / 上报进度；数学学习与整体规划在 `notebook` / `learning-todo`，不在本文件复制其方法。
> **本仓的数学口径是工程数学**：能判类型 / 选算法 / 会验证就够，**不要求证明与手求解**
> （`docs/reference/method-selection.md` §0.1）。学习侧深度在 `notebook/LEARNING.md`，两套不互相要求。
> **个人能力只按软上限标定**，定义见独立仓 `learning-todo/levels.md` §0。按具体问题说明能独立判断什么、还有什么缺口，停用分数分档。项目验收仍按各自契约。
> **角色边界**：agent 不主动写实现代码（`src/` 的 `.hpp` / `.cpp`、演示 `.py`），除非用户当次明确要求。职责是设计契约（骨架 / 注释规格）、验收阈值、代码审查、文档、排期。「要动手不要只给建议」指文档与工程决策要落地，不是去写代码。
>
> **执行和验收**　在目标仓先用 `git status --short` 和目标文件的差异确认已有改动，只改本次相关部分。查错先复现或给出可区分原因的观测，审查按影响列出位置、触发条件与后果。文档核对路径和引用，代码或测试按对应契约验证。汇报写明改了什么、实际跑了什么、结果和未验证项。骨架按预期抛错只能证明占位行为，不能算算法通过。
>
> **读法**：本文件每次会话自动加载，是项目规则的唯一预读入口；开场不要先读 `docs/INDEX.md`、`NOW.md` 或日志。其余文档由任务触发，一次读一两份：
>
> | 在做的事 | 读 |
> |---|---|
> | 从新公式或场景找扩展位置 | `docs/reference/math-to-code.md` §6、`README.md` §目录关系 |
> | 出骨架、审查实现、改 `src/` | §四，再 `docs/standard/01-numerics.md`、`02-redlines.md` |
> | 写或改测试、判断测够了没 | `docs/standard/03-test-standard.md`、`04-test-writing.md`、`05-traceability.md` |
> | 写某交付物的验收规格 | `docs/reference/closure-spec.md`、`math-to-code.md` §3.1 |
> | 定架构、选算法 | `02-redlines.md` §0.0、`docs/reference/method-selection.md` |
> | 核对或更新进度 | `docs/status/progress.md`（实测后覆盖） |
> | 增删或改名文档、改文档结构 | `docs/INDEX.md`、`CONTRIBUTING.md` §4 |
> | git 出事、跑危险命令 | `docs/runbook/env-git.md` |
> | 结果不对、查不出原因 | `docs/runbook/pitfalls.md` |
>
> `docs/INDEX.md` 是完整版地图（含真源分工、冲突优先级），改文档结构时才读。

---

## 一、文档

**唯一地图 → `docs/INDEX.md`**（作用 × 维护纪律、按任务选入口、全仓真源分工、冲突优先级）。
**同一条事实只在一个文件里定义**，别处只引用。
**维护边界**：文档写职责、标准、可复核事实和场景验收。接口签名、逐参数契约和局部公式归头文件；具体断言、阈值与注入记录归用例。日常改动优先只改源码和用例。只有实测结论改变才更新 `progress.md`，稳定文档按 `CONTRIBUTING.md` §4 的事实变化触发。

| 作用 | 文件 | 只许写 |
|---|---|---|
| **写对** | `docs/standard/`（01–05）、`docs/design/`、`docs/reference/`、`docs/runbook/`、`docs/context/`、根 `README` / `CONTRIBUTING` | 「是什么」。**禁写**下一步、阶段、月份、时间表、进度 |
| **对标岗位** | `docs/career/roles.md`、`docs/career/interview.md`、`docs/career/market-sample.md` | 岗位要求与证据形态 |
| **上报进度** | `NOW.md`、`docs/status/progress.md`、`docs/status/readiness.md`、`docs/status/doc-register.md` | 状态（带实测日期）+ 判据 + 阻塞关系；不写先后 |
| **历史** | `docs/logs/<YYYY-MM>.md`、`CHANGELOG.md` | append-only，不改旧条目 |

- `NOW.md` 是**唯一**写「**本期**接下来做什么」的文件：**1–2 个月一版**（按阶段推进，不写日历），过期整篇重写。**长期版本先后 / 候选扩展 / 深浅 → `learning-todo` 仓 `version.md`**（跨仓规划，不在本仓）。**读者是人**：`NOW.md` 是用户抽出来给人看的规划文档，agent 只在用户要求时改它（如状态列纠错），不按 agent 的加载成本瘦身或重组。
- **「阶段」只允许是能力里程碑**（有判据、可打勾、可验收）；**日历排期**（第几周做哪步）仍然禁止。
- 日志一行制：`- YYYY-MM-DD ｜ 做了什么 / 为什么 ｜ → 真源`。只写踩坑、推翻口径、实测数字、更正；不写过程与流水账。
- 三条禁令：**不建时间排期型的大阶段计划**（周次表、读书表、扇面清单；**能力阶段不算**）；**不做周期性整理**（除非触发 `docs/runbook/doc-checkup.md` 或用户明确要求）；**旧路径不留跳转页**（删前先确认它是否兼任契约真源 —— 「看起来是计划」≠「只有计划」）。

---

## 二、命令

```bash
uv sync                                              # Python 依赖
uv run pytest                                        # Python 测试
./graphics/scripts/fetch_deps.sh                     # C++ 依赖预下载（gtest）+ gcovr
                                                     #   --verify | --force | --clean
cmake -S graphics -B graphics/build -DCMAKE_BUILD_TYPE=Debug
cmake --build graphics/build -j
ctest --test-dir graphics/build --output-on-failure
./graphics/run_tests.sh                              # 配置 + 构建 + ctest 一键
                                                     #   -c 从零 | -d 明细 | -w 全告警
                                                     #   --coverage | -h
```

---

## 三、编号

- 验收项 / 能力接口带前缀：`IF-*`、`E-*`、`W*`。
- 笔记代号（`B1` / `E1` / `de1` / `lie1`）与 `§NN.N` 属 `notebook` 仓，本仓不用，读到按「已迁出」处理。
- `L0`–`L5`、十段表 已废弃（学习侧掌握度旧标尺，只在旧日志里出现，**无对照表**）。
- `V1.1`–`V6.4` 已废弃，只为读懂旧日志（对照表 `docs/standard/02-redlines.md` §4）。
- `Gate A/B/C/D` = `docs/status/progress.md` 的小项目门槛。

---

## 四、代码规则

- **C++20**。矩阵与线代的既定设计见各头文件顶部注释 + `docs/standard/02-redlines.md` §0，**不要擅自改**。
- **公开 / 内部分层**：有 ① 段契约的函数放全局；只被 `src/` 内部调的辅助函数放 `namespace detail`；
  **运算符不放进 `detail`**（靠 ADL 生效）。判据见 `02-redlines.md` §0 红线 #6。
- **架构级决定**（分层 / 依赖方向 / 接口形态 / 数据格式 / 第三方库）先过 `02-redlines.md` §0.0 的五判别式，
  按 ADR-lite 记「选项 / 取舍 / 放弃项为什么不选 / 可逆性」。**说不清就不开工。**
- **写 / 改任何测试前先过 `docs/standard/03-test-standard.md`**（门禁 G1–G8）：阈值有误差预算依据、
  异常判精确类型、覆盖率只看未解释行、每用例至少一次注入对照。
- **许可 GPL-3.0-or-later**：只收 BSD/MIT/Apache，登记 `THIRD_PARTY.md`；GPL/AGPL 不得链进 UE。
- **数学符号的写法按载体分四档**（真源 `docs/standard/01-numerics.md` §12）：客户端对话 → KaTeX；
  终端对话与源码注释 → 纯 ASCII；`docs/**/*.md` → Unicode 符号 + `^` 上标，默认不用 `$...$`。
  **禁止 Unicode 拼的上标**（`²` `ᴴ` `ᵀ`）进任何文件，一律 `^`。

### 头文件注释三段式（`graphics/src/**/*.hpp`）

| 段 | 位置 | 写什么 |
|---|---|---|
| **① API 契约** | 文件开头 | 签名、形状、容差、异常类型、前置条件、不变量 |
| **② 调用顺序与理由** | 紧贴实现 | 从问题出发，解释算法选择、关键步骤的先后和放弃其他方案的理由 |
| **③ 公式与符号** | **文件末尾** | 推导、编号、实测数字、踩坑（允许过时，须带日期） |

**算法注释先问再答**。随算法实现或复核逐步补入 ②。从下面三个视角还原「为什么会想到这样做」，围绕实际取舍保留关键问答，避免逐行复述代码。

- **算法设计者**：原问题要求什么？最直接的做法卡在哪里？利用了什么性质，才想到这一步？
- **计算机实现者**：把数学步骤搬到机器上，精度、存储或计算代价改变了什么？换一种顺序或省掉一步会怎样？
- **面试官**：改变哪个前提会让结论失效？哪个反例能暴露问题？观察什么才能区分算法限制、实现错误和判据错误？

例如，选主元时先追问「可逆矩阵为什么仍会遇到零主元？换行解决了什么，又不能保证什么？」推导和数学反例放 ③，具体测试输入、断言与阈值留在用例。

- ① 段不写「待实现 / 版本号 / 日期」。
- **公式只在 ③ 写一次**，实现处写「公式见末尾 (Xn)」+ 工程理由。
- ③ 末尾必须有**符号表**（含循环变量 i/j/k）。
- 公式编号带文件专属前缀（`(Q1)` `(MA1)` `(SO1)` `(C1)`），**全局唯一**。
- 引用已删文件的旧编号（`matrix.md §N`）改写为文件名或内联说明，不留死链（对照表 `01-numerics.md` §9）。

### 骨架先行（AI 出框架 / 用户填实现）

**`src/**/*.hpp`**：① `#pragma once` 与必要 include；② 文件头标【状态】框架（不进①段）；
③ ①段写签名、形状、容差、精确异常子类、前置条件、不变量与误差来源；④ 函数体仅
`throw std::logic_error("unimplemented")`，不留 TODO/伪代码；⑤ 末尾保留③段标题与符号表。

**`demo/**/*.cpp`**：先写判据清单与「段｜阈值｜病态输入｜专抓什么错」边界表；
段号用 `[A]`–`[F]` 真判据、`[G]` 契约、`[P]` 占位。`[P]` 只用于实现后应正常返回的入口，
用 `EXPECT_EXACT_THROW(..., std::logic_error)`，实现后应变红；`[G]` 异常精确到子类，不得为变绿改宽。
注册用 `graphics_add_gtest`；新增公开入口按 `05-traceability.md` §1 同步 `smoke.cpp` 三处和专项用例，不在文档逐项登记。

**不要给实现体或编造阈值。** 阈值必须能追到 `01-numerics.md` 或实测记录，写不出量级理由就别写。

---

## 五、环境坑

- **Python 用 uv**：`uv run xxx` / `uv add xxx`。禁用系统 `python3` 与裸 `pip install`。
- **git 危险操作真实执行**（无沙箱闸门）。清单与事故档案 → `docs/runbook/env-git.md` §三。
- git 写操作偶发 `unable to unlink .git/index.lock: Operation not permitted`（会级联出
  「Another git process seems to be running」）：`rm -f` **具体那个**锁文件 → 立刻重跑，3–8 次基本必过。
- 全仓递归 `grep` / `ls -R` 容易被拒 → 改用结构化检索工具。
- `git add -A` 会带进 `graphics/.cache/`、`__pycache__`、原子写残留。
- `learning-408/raft/craft` 属于 `learning-408/raft` 仓，不是 `learning-408`。

---

## 六、子仓

`learning-todo/`、`notebook/`、`learning-viz/`、`learning-web/`、`learning-lab/`、`learning-408/`、`learning-benchmark/` 都是**独立 git 仓**，
父仓不跟踪：**用绝对路径访问**（`~/develop/learning/<仓名>/`），**改动在各自仓内提交**。
职责见 `README.md` §仓库职责。子仓不建自己的 `pyproject.toml`（`uv add` 写父仓）。

---

## 七、不要修改

- 各独立仓的改动只能在各自仓内提交。
- `Matrix<T>` 的既定设计（哑容器、不加缓存层、算法不进类、实复差异只走 traits）：
  改设计先改头注释或 `02-redlines.md` §0 并写清理由。
- `notebook/math/` 下的笔记：非明确指示不要动。

---

## 八、提交

- 未经明确要求**不 `git push`**；提交信息用中文短句说「做了什么」，不罗列文件。
- **一律按路径 `git add <file>`**，禁止 `git add -A` / `git add .`；加完 `git status --short` 复核。
- **`git clean` 永远不加 `-x`** —— 可能删掉未跟踪的工作区文件与 `graphics/third_party/`，父仓无法恢复。
- 会丢工作区改动的操作（`reset --hard` / `checkout .` / `restore .` / `stash drop`）：
  先 `git status --short` 看现场 → `git branch backup/pre-op-$(date +%H%M%S)` 建快照 →
  在会话里写出「执行 X 会丢失 Y」→ 才执行。**`reflog` 救不了未提交的改动。**
- **机械允许 ≠ 被授权**：用户在这个会话里没要求的事，不做。

---

## 九、安全

- 不回显完整 API Key，不输出 `.env`。`bl` 已配置鉴权，无需传 `--api-key`。

---

## 十、文档体检

低频（大改文档后，或触犯某条才跑）：`docs/runbook/doc-checkup.md`。

---

## 十一、习惯（提醒，不是规定）

- 只有当次明确要求实现时才写实现。审查、设计和排错可以给复现输入、预期结果及验证命令，遵守开头的角色边界。
- 笔记、正文内联演示与系列讲义归 `learning-web`，408 和数学一独立交互教学实验归 `learning-lab`；`learning-todo/anim` 只做**单概念三维**可视化（如立方体拆四面体），不做系列、不用静态截图。
