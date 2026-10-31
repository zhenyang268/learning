# CONTRIBUTING.md — 怎么往这个仓里提改动

> **读者**：用户本人 + 编码 agent。｜ **最后更新**：2026-10-31
> **前提**：这是一个**个人自学仓**，没有外部贡献者流程（无 CLA、无 issue 模板、无 PR 模板）。
> 本文件只规定「一次改动要过什么才算合格」，不规定协作仪式。
> 规矩的**内容**在 `docs/standard/`，本文只讲**流程**。

---

## 1. 环境一次到位

```bash
./graphics/scripts/fetch_deps.sh     # C++ 依赖（gtest，pin sha256）+ Python 工具（gcovr）
uv sync                              # Python 库
```

**构建期不联网**：CMake 里没有 `FetchContent`。依赖一律预下载，见 `graphics/deps.manifest`。

---

## 2. 三道门槛（缺一不可提交）

| # | 门槛 | 命令 / 判据 |
|---|---|---|
| 1 | 全部用例通过 | `./graphics/run_tests.sh` → **17/17** |
| 2 | 零告警 | `./graphics/run_tests.sh -w -c` → **0 警告 0 错误** |
| 3 | **新增或迁移的判据做过注入对照** | 往被测实现里故意注入那个 bug，确认用例变红；还原后再跑一次确认全绿 |

第 3 条是硬门槛，不是建议。理由见 `docs/standard/03-test-standard.md`（注入对照规程）
与 `docs/runbook/pitfalls.md` 里那两起「判据全绿但抓不到错」的事故。

Python 侧：`uv run pytest` 必须通过。

---

## 3. 提交规范

- **提交信息用中文短句，说「做了什么」**，不要逐列文件。
  正例：`迁移 linalg/cholesky 到 gtest（98 条断言保留，注入 SPD 档漏判已验）`
  反例：`update files`
- **一律按路径 `git add <file>`，禁止 `git add -A` / `git add .`。**
  同一时刻可能有多个 agent 在改不同文件，`-A` 会把别人半途的改动一起提交。
  加完先 `git status --short` 复核再 commit。
- **一个逻辑单元一个提交。** 尤其是：**「搬家 / 重命名」与「改内容」必须分成两个提交**，
  否则历史不可读、也看不出内容有没有被误改。
- **未经明确要求不要 `git push`。**
- 危险操作（`reset --hard` / `clean` / `checkout .` / `push --force`）执行前必读
  `docs/runbook/env-git.md` §三。**`git clean` 永远不加 `-x`**（会删掉 6 个独立子仓与 `third_party/`）。

---

## 4. 代码规范（内容真源在 `docs/standard/`）

- **C++20，header-only**，`src/` 只是 include 路径。**`src/` 零第三方依赖**（gtest 仅测试侧）；
  渲染 / 可视化 / IO 适配层允许重依赖（VTK、HDF5…），但**不得被 `src/` 反向依赖**。
- **架构级决定一律先过「工业级基准」**：五个判别式（有对标物 / 依赖单向 / 说得清失败模式 /
  可逆 / 有真源）+ ADR-lite 记录格式 → `docs/standard/02-redlines.md` §0.0。
  没写清「参照谁、放弃项为什么不选、换掉的成本」的设计，不进代码。
- **`Matrix` / `Tensor` 是哑容器**：只存数据与索引；一切指标收缩、乘法、求逆、einsum
  一律是**自由函数**，绝不进类。改这条设计前先改 `docs/standard/02-redlines.md` §0 并写清理由。
- **头文件三段式**：① API 契约（文件开头）/ ② 调用顺序与机制（贴实现）/ ③ 数学公式与符号表（文件末尾）。
  **公式只写一次**，实现处只写「见末尾 (Xn)」。
- **符号书写分档**：工程文档与 C++ 注释用 ASCII（`A^T`、`O(N^2)`）；
  聊天回复与 Jupyter 用 KaTeX。两者不要在同一份文档里混。
- 数值约束（除零两层、容差、错误类型三分、列向量分子布局、傅里叶符号约定）见
  `docs/standard/01-numerics.md`，写代码前必读。

---

## 5. 改文档要同步的几处

| 改了什么 | 必须同步 |
|---|---|
| `docs/standard/` 任一章 | `docs/INDEX.md` §4 真源分工表、`docs/context/agent-context.md` §5 真源地图、`docs/logs/<月>.md` 记一条 |
| 任何文件的**增删或改名** | `docs/INDEX.md` §1 两轴表与 §6 迁移沿革（**唯一文档地图**） |
| **口径**变化（推翻旧说法 / 改判据 / 改契约） | `docs/logs/<月>.md` **一行制**（最新在上）+ 对应真源文件；**格式与「什么值得写」→ `AGENTS.md` §一** |
| 文档大改之后 | 过一遍 `docs/runbook/doc-checkup.md` |

> **`docs/logs/` 里的旧路径不许改** —— 那是当时的真实状态，改历史等于造假。

---

## 6. 不要做

- 不改**已写好的 `.ipynb` 单元**（只追加新单元）。
- 不改 `math-notebook/` 下的笔记（除非明确指示）。
- 不删 `.codebuddy/`、`.workbuddy/`（工具的记忆与会话数据）。
- **不新建大阶段计划**（「阶段 1–6」「八刀路线」这类）。要做的事只进根 `NOW.md`，1–3 周为限。
- 不在 `src/` 里把算法塞进容器类；不引入编译期 rank；不加并发 / 引用计数 / COW / 表达式模板。
- 不给已删除的路径留跳转页（全仓规矩：旧路径不保留 stub）。
