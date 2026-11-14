# AGENTS.md — graphics 工程仓协作规约

> **读者**：编码 agent。**本仓只做 graphics 工程**：写对 / 对标岗位 / 上报进度。
> 数学学习与整体规划在 `notebook` / `learning-todo`，本仓不承载，也不写它们的进度。
> **本仓的数学口径是工程数学**：能判类型 / 选算法 / 会验证就够，**不要求证明与手求解**
> （`docs/reference/method-selection.md` §0.1）。学习侧深度在 `notebook/LEARNING.md`，两套不互相要求。
> 展开内容按需读 `docs/INDEX.md`，不要一次全读。

---

## 一、文档

**唯一地图 → `docs/INDEX.md`**（作用 × 维护纪律、按任务选入口、全仓真源分工、冲突优先级）。
**同一条事实只在一个文件里定义**，别处只引用。

| 作用 | 文件 | 只许写 |
|---|---|---|
| **写对** | `docs/standard/`（01–05）、`docs/design/`、`docs/reference/`、`docs/runbook/`、`docs/context/`、根 `README` / `CONTRIBUTING` | 「是什么」。**禁写**下一步、阶段、月份、时间表、进度 |
| **对标岗位** | `docs/career/roles.md`、`docs/career/interview.md` | 岗位要求与证据形态 |
| **上报进度** | `NOW.md`、`docs/status/progress.md`、`docs/status/readiness.md`、`docs/status/doc-register.md` | 状态（带实测日期）+ 判据 + 阻塞关系；不写先后 |
| **历史** | `docs/logs/<YYYY-MM>.md`、`CHANGELOG.md` | append-only，不改旧条目 |

- `NOW.md` 是**唯一**写「接下来做什么」的文件：**1–2 个月一版**（按阶段推进，不写日历），过期整篇重写。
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
- `L0`–`L5`、十段表、`V1.1`–`V6.4` 已废弃，只为读懂旧日志（对照表 `docs/standard/02-redlines.md` §4）。
- `Gate A/B/C` = `docs/status/progress.md` 的小项目门槛。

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

### 头文件注释三段式（`graphics/src/**/*.hpp`）

| 段 | 位置 | 写什么 |
|---|---|---|
| **① API 契约** | 文件开头 | 签名、形状、容差、异常类型、前置条件、不变量 |
| **② 调用顺序与理由** | 紧贴实现 | 为什么这个算法、调用顺序、为什么不用另一个 |
| **③ 公式与符号** | **文件末尾** | 推导、编号、实测数字、踩坑（允许过时，须带日期） |

- ① 段不写「待实现 / 版本号 / 日期」。
- **公式只在 ③ 写一次**，实现处写「公式见末尾 (Xn)」+ 工程理由。
- ③ 末尾必须有**符号表**（含循环变量 i/j/k）。
- 公式编号带文件专属前缀（`(Q1)` `(MA1)` `(SO1)` `(C1)`），**全局唯一**。
- 引用已删文件的旧编号（`matrix.md §N`）改写为文件名或内联说明，不留死链（对照表 `01-numerics.md` §9）。

### 骨架先行（AI 出框架 / 用户填实现）

用户流程：**AI 生成框架 → 用户填实现**。`hpp` 与 `demo` 各有一套固定骨架，缺件不算框架。

**`src/**/*.hpp` 骨架**

1. `#pragma once` + 所需 include（只含签名用得上的）。
2. 文件头：分隔线 + `路径 —— 一句话功能` + `【状态】框架`
   （状态写在分隔线区，**不进 ① 段** —— ① 段禁止出现「待实现」）。
3. **① 段**：签名 / 形状（哪个是 `m`、哪个是 `r`）/ 容差参数 / 异常类型（**精确到子类**）/
   前置条件 / 不变量 / **精度边界**（哪个量是 `eps` 级、哪个是 `sqrt(eps)` 级、误差从哪来）。
4. 函数体只有 `throw std::logic_error("unimplemented")`；**不留 TODO、伪代码、半成品**。
5. 末尾留 **③ 段**标题：公式编号位 + 符号表（可空，但标题要在）。

**`demo/**/*.cpp` 骨架**

1. 头注释：`xxx.cpp -- <hpp> 验收（编号）`。
2. **判据清单** ①②③…，每条带**阈值 + 量级理由**（判据先行）。
3. **判据边界表**：`段 | 阈值 | 病态输入 | 专抓什么错`（格式见 `04-test-writing.md` §4.3.1）。
4. 段号体系：`[A]`–`[F]` 真判据段 + `[G]` 契约段 + `[P]` 占位段。
   - `[P]`：`TEST(XxxSkeleton, P1_EntryStillThrows)` + `EXPECT_EXACT_THROW(调用, std::logic_error)`；
     注释写 `// [P1] <入口> —— 待 ①`（指向真判据编号）。用户实现掉一条该用例自动变红，
     红 = 该换真判据（`05-traceability.md` §4.3）。
   - `[G]`：异常**精确到子类**。**不许为了变绿把 `[G]` 改成抓 `logic_error`** —— 那等于什么都没测。
   - `[P]` **只用于「实现后应正常返回」的入口**；若入口在正常路径本就该抛（非法输入），
     归 `[G]` 契约段，用 `[P]` 会永久通过、失去信号。
5. 注册：`CMakeLists.txt` 用 `graphics_add_gtest`；若新增**公开入口**，还要改 `smoke.cpp` 三处
   （`EntryTable` / `GateCount` / `kEntryCount`）；`05-traceability.md` §1 表补一行。

**不要给**：实现体、多个文件的完整实现、**编造的阈值**。
阈值必须能追到 `01-numerics.md` 或实测记录，写不出量级理由就别写这个数。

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

`learning-todo/`、`notebook/`、`learning-viz/`、`learning-web/`、`learning-408/`、`learning-benchmark/` 都是**独立 git 仓**，
父仓不跟踪：**用绝对路径访问**（`~/develop/learning/<仓名>/`），**改动在各自仓内提交**。
职责见 `README.md` §仓库职责。子仓不建自己的 `pyproject.toml`（`uv add` 写父仓）。

---

## 七、不要修改

- 六个独立仓的改动只能在各自仓内提交。
- `Matrix<T>` 的既定设计（哑容器、不加缓存层、算法不进类、实复差异只走 traits）：
  改设计先改头注释或 `02-redlines.md` §0 并写清理由。
- `notebook/math/` 下的笔记：非明确指示不要动。

---

## 八、提交

- 未经明确要求**不 `git push`**；提交信息用中文短句说「做了什么」，不罗列文件。
- **一律按路径 `git add <file>`**，禁止 `git add -A` / `git add .`；加完 `git status --short` 复核。
- **`git clean` 永远不加 `-x`** —— 会删掉 6 个独立仓与 `graphics/third_party/`，父仓无法恢复。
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

- 聊天里公式只用单行 `$…$`；`$$` 跨行会让整条消息渲染失败。
- 工程文档上标用 `^`（`O(h^2)`），不用 Unicode（`O(h²)`）。
- 只输出被要求的代码，不附带验证性代码。
- **演示归 `learning-web`**（交互、多页、系列讲解都在那边）；`learning-todo/anim` 只做**单概念三维**可视化（如立方体拆四面体），不做系列、不用静态截图。
