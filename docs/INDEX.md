# 主仓文档索引

从[项目首页](../README.md)开始了解项目——**按任务找入口的导航表在首页 [读法](../README.md#读法) 一节，本文保留完整版**。查具体文件看 §1，按任务选读看 §2，判断改动归属看 §3–4。规则冲突按 §5 处理。

## 1. 文件与维护职责

| 用途 | 文件 | 何时更新 |
|---|---|---|
| 工程入口 | [README](../README.md) · [协作规约](../AGENTS.md) · [贡献流程](../CONTRIBUTING.md) | 仓库边界、模块归属或流程变化 |
| 设计哲学（大 README） | [数学库设计通论](design/README.md) · [取舍与未定](design/origin.md) | 数学职责、概念定义或设计取舍变化 |
| 设计细则（代码与数据） | [计算案例](design/scenarios.md) · [结果交换](design/ue5-pipeline.md) | 中间量、计算依赖或数据语义变化 |
| 实现与验证 | [开发手册](standard/README.md)及其五章，分工见 §4 | 全库契约、测试规程或追溯要求变化 |
| 工程参考 | [数学到代码](reference/math-to-code.md) · [方法选择](reference/method-selection.md) · [场景验收](reference/closure-spec.md) | 选型条件、场景分工或验收依据变化 |
| 岗位 | [岗位证据](career/roles.md) · [招聘样本](career/market-sample.md) · [面试追问](career/interview.md) | 岗位范围、样本或证据要求变化 |
| 目标与状态 | [本期目标](../NOW.md) · [实测结果](status/progress.md) · [交付条件](status/readiness.md) · [文档变更查询](status/doc-register.md) | 目标按用户决定，实测结论变化才覆盖进度 |
| 排障与接入 | [环境与 Git](runbook/env-git.md) · [常见问题](runbook/pitfalls.md) · [换工具或机器](context/agent-context.md) · [文档体检](runbook/doc-checkup.md) | 补充可复核的问题和处理办法 |
| 历史 | [月日志与历史记录](logs/) · [变更记录](../CHANGELOG.md) | 只追加，保留当时的路径与判断 |
| 许可 | [许可证](../LICENSE) · [第三方清单](../THIRD_PARTY.md) | 引入或更新依赖时核对 |

## 2. 按任务找入口

| 任务 | 阅读路径 |
|---|---|
| 拿到一个新公式 | [场景定位](reference/math-to-code.md#6-从场景定位文件) → [头文件目录](../README.md#目录关系) → 文件头契约 |
| 换算法、改架构或引入依赖 | [方法选择](reference/method-selection.md) → [架构红线](standard/02-redlines.md) §0.0–0.2 |
| 从公式追到计算结果 | [设计通论](design/README.md) → [计算案例](design/scenarios.md) → [场景验收](reference/closure-spec.md) → [实测范围](status/progress.md) |
| 写实现或改测试 | [开发手册](standard/README.md) → [贡献流程](../CONTRIBUTING.md) |
| 测试失败或怀疑漏检 | [排查顺序](standard/04-test-writing.md) §5.4 → [误差与注入](standard/03-test-standard.md) → [追溯规则](standard/05-traceability.md) |
| 判断能否交付或展示 | [交付条件](status/readiness.md) → [实测结果](status/progress.md) → [岗位证据](career/roles.md) |
| 找软上限、长期版本或其他项目 | [独立仓库入口](../README.md#仓库职责) |

## 3. 维护触发

按[协作规约](../AGENTS.md) §一和[贡献流程](../CONTRIBUTING.md) §4 维护。增删或改名时更新 §1、受影响的引用，以及[首页读法表](../README.md#读法)里的入口名。职责迁移时核对 §4 与[工具接入](context/agent-context.md)，迁移与内容修改分开提交。历史日志不回填。主仓只记外仓名称和仓内路径。

## 4. 一条事实只在一个文件里定义

**文件分工查 [README 目录](../README.md#目录关系)，具体契约查 `graphics/src/` 头文件，逐项测试证据查 `graphics/demo/` 与构建注册。** 文档只负责跨文件规则、场景依据和可复核事实。

| 事实 | 唯一位置 |
|---|---|
| 数学对象的表示、组合与兼容条件（完整设计哲学） | [数学库设计通论](design/README.md) |
| 设计动机和候选取舍 | [设计初衷](../README.md#设计初衷) · [取舍与未定](design/origin.md) |
| 案例的中间量、调用关系与重算条件 | [场景计算过程](design/scenarios.md) |
| 物理数据交换与展示边界 | [交换管线](design/ue5-pipeline.md) |
| `D` 编号、容差分级、异常类型、布局与形状、**傅里叶符号约定（D20）**、**数学符号书写载体（§12）** | [01-numerics.md](standard/01-numerics.md) |
| 设计红线、判据五条的来历、`V*` 旧编号对照 | [02-redlines.md](standard/02-redlines.md) |
| 算法、场景组合和判据的归属 | [02-redlines.md](standard/02-redlines.md) §0.2 |
| 误差分析规程、覆盖率规程、门禁 G1–G8、注入规程、反模式、工业对标 | [03-test-standard.md](standard/03-test-standard.md) |
| 目录规范、三层分工、判据边界表**格式**、gtest **写法**、排障顺序 | [04-test-writing.md](standard/04-test-writing.md) |
| 追溯规则、证据分类与缺口处理 | [05-traceability.md](standard/05-traceability.md) |
| 踩坑案例集（参考，**不是标准**） | [pitfalls.md](runbook/pitfalls.md) |
| 数学判据（看懂线、边界、教材坑） | `notebook/LEARNING.md`（**外仓，主仓不承载**） |
| 数学对象 → 代码形态（离散化、截断误差分界、场景定位文件 §6） | [math-to-code.md](reference/math-to-code.md) |
| 不同离散方法的复用边界 | [math-to-code.md](reference/math-to-code.md) §1.2 |
| 判据四类范式（精确恒等式 / 收敛阶 / 物理不变量 / 解析基准） | [math-to-code.md](reference/math-to-code.md) §3.1 |
| 方程/矩阵性质 → 离散与求解器选型、ADR 模板 | [method-selection.md](reference/method-selection.md) |
| 场景验收、独立参考与跨模块判据 | [closure-spec.md](reference/closure-spec.md) |
| 岗位要求 → 本仓证据类型 | [roles.md](career/roles.md) |
| 岗位抽样的市场事实（目标样本与排除项分列） | [market-sample.md](career/market-sample.md) |
| 面试问法与工作边界 | [interview.md](career/interview.md) |
| git remote 口径、危险操作禁令 | [env-git.md](runbook/env-git.md) |
| 本期接下来做什么（**唯一**） | [NOW.md](../NOW.md) |
| 数学与工程的软上限 | `learning-todo` 仓 `levels.md` §0（外仓） |
| 长期版本先后 / 候选扩展 / 深浅 | `learning-todo` 仓 `version.md`（外仓，跨仓规划） |
| 现在大致在哪（不含下一步） | [progress.md](status/progress.md) §0 |
| 什么算做到了（工程就绪） | [readiness.md](status/readiness.md) |
| 数学学习进度（外仓） | `learning-todo` 仓 `math-log.md` / `notebook/math/question-bank.md` |
| 哪天做过什么 | `docs/logs/<YYYY-MM>.md` |

---

## 5. 冲突时谁说了算

**02 §0 红线 > 01 数值契约 > 03 测试标准 > 04 / 05 的格式与登记 > 状态台账 > 日志。**

一句话记法：**红线说「不许」，契约说「必须」，标准说「够不够」，格式说「怎么写」，台账说「到哪了」。**
