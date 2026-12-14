# CONTRIBUTING.md — 怎么往这个仓里提改动

> **读者**：用户本人 + 编码 agent。
> **本文只讲流程**：一次改动要过什么、怎么提交、改完要同步哪里。
> **规矩的内容不在这里** —— 代码规则见 `AGENTS.md` §四，契约与判据见 `docs/standard/`。
> **前提**：个人自学仓，无外部贡献者流程（无 CLA、无 issue/PR 模板）。

---

## 1. 环境一次到位

```bash
./graphics/scripts/fetch_deps.sh     # C++ 依赖（gtest，pin sha256）+ Python 工具（gcovr）
uv sync                              # Python 库
```

**构建期不联网**：CMake 里没有 `FetchContent`，依赖一律预下载（`graphics/deps.manifest`）。

---

## 2. 三道门槛（缺一不可提交）

| # | 门槛 | 判据 |
|---|---|---|
| 1 | **全部用例通过** | `./graphics/run_tests.sh` 全绿。当前用例数与已知红见 `docs/status/progress.md` |
| 2 | **零告警** | `./graphics/run_tests.sh -w -c` → 0 警告 0 错误 |
| 3 | **注入对照** | 新增或迁移的判据：把 bug 注进去确认变红，还原后确认全绿 |

第 3 条是硬门槛。理由与事故案例 → `docs/standard/03-test-standard.md`（注入规程）、
`docs/runbook/pitfalls.md`。

涉及 Python 验收时运行 `uv run pytest`，明确记录测试范围。退出码 5 表示没有收集到用例，不计为通过。纯 C++ 工作不依赖未建立的 Python 测试。

---

## 3. 提交

- **提交信息用中文短句，说「做了什么」**，不逐列文件。
  正例：`迁移 linalg/cholesky 到 gtest（98 条断言保留，注入 SPD 档漏判已验）`
- **一个逻辑单元一个提交。**「搬家 / 重命名」与「改内容」必须分开，否则历史不可读。
- 其余提交安全规则（按路径 `add`、`clean` 不加 `-x`、`push` 需授权）→ `AGENTS.md` §八。

---

## 4. 根据事实变化选择要改的文件

**默认只改源码、测试和必要的构建注册。** 改接口时，头文件负责签名、适用范围、异常及公式，测试负责判据编号、具体阈值、边界和注入记录。新增一个重载、修改循环、增加测试输入都不要求重写手册。

| 发生的变化 | 写在哪里 |
|---|---|
| 模块新增、改名、职责迁移 | `README.md` 目录。场景归属判断也变了才修改 `math-to-code.md` §6 |
| 全库约束、架构、验收方法改变 | 只改对应标准。场景的独立真值或通过条件改变才改 `closure-spec.md` |
| 外部数据语义或兼容性改变 | `docs/design/ue5-pipeline.md`。按架构规则记取舍与兼容边界 |
| 实测结论或阻塞改变 | 覆盖 `docs/status/progress.md` 对应条目。目标和任务范围改变时由用户决定更新 `NOW.md` |
| 文档新增、改名、职责迁移 | `docs/INDEX.md` §1 和受影响的引用。只有入口或归属变化才同步 §4 及 `docs/context/agent-context.md` |
| 推翻口径、纠错、关键实测或踩坑 | `docs/logs/<YYYY-MM>.md` 一行，指向真源。旧日志保持原样 |

大改后按 [体检清单](docs/runbook/doc-checkup.md) 复核。普通文案调整不触发全仓刷新。

---

## 5. 不要做

- 不改**已写好的 `.ipynb` 单元**（只追加新单元）。
- 不改 `notebook/math/` 下的笔记（除非明确指示）。
- 不删 `.codebuddy/`、`.workbuddy/`（工具的记忆与会话数据）。

> 其余禁令（阶段计划、跳转页、算法进容器类）→ `AGENTS.md` §一 / §七。

---

## 6. 规范内容在哪

| 要查什么 | 去哪 |
|---|---|
| 代码规则（C++20、哑容器、头文件三段式、许可） | `AGENTS.md` §四 |
| 数值契约（除零、容差、错误类型、布局、傅里叶约定） | `docs/standard/01-numerics.md` |
| 架构红线与已定决策 | `docs/standard/02-redlines.md` §0 |
| 测试标准与用例写法 | `docs/standard/03-test-standard.md` / `04-test-writing.md` |
| 从能力追到测试证据 | `docs/standard/05-traceability.md` |
