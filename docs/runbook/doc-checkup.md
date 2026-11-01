# docs/runbook/doc-checkup.md — 文档体检清单（低频）

> 从根 `AGENTS.md` §十二 外移（2026-10-17），入口只留触发条件与指针。
> **什么时候读**：每次大改文档后，或每月一次。**不需要**每个 session 读。

下面每一条都是本仓**已经发生过**的漂移类型，逐条带修过的例子，照单核对即可。

1. **`docs/status/dev-progress.md` 的勾选/复述 ↔ `docs/logs/math-log.md`**
   —— 数学线明细只能存在于后者，前者只留指针。（2026-09-23 修过一次：§4 的 `- [ ]` 清单长期挂着
   「外测度未学」，与 §0 指针矛盾。）
2. **入口文件体积** —— `AGENTS.md` 目标 ≤ 15 KB。超阈值时把「低频 / 可外移的细节」搬进 `docs/`
   或子仓文档，入口只留规约与指针（`docs/runbook/env-git.md`、本文件就是这么来的；
   `learning-web/AGENTS.md` 超阈值时按其 §11 把「设计」外移到同仓 `DESIGN.md`）。
3. **状态措辞 ↔ 文件实际存在** —— 「空仓 / 待建 / 无提交」这类话，子仓一有提交就要同步
   根 `AGENTS.md` 第八节与 `README.md` 的仓库职责表。
4. **待办草案 ↔ 已落地内容** —— `.opencode/plans/`、`learning-todo/` 里的草案一旦落进
   `notebook/math/*.tex`，立刻标注「已完成」并指向真源，避免留下第二份过期等效数据。
5. **代号层级** —— 出现 `X#.k.j` 三级写法即错误（只到两级）。
6. **`docs/reference/learning.md`（约 46 KB）** —— 目前靠「只读相关阶段」的约定控制成本；若将来拆成目录分文件，
   所有引用它的文档要同步。
7. **路径写错** —— 笔记目录改过两次：2026-10-17 曾把 `notebook/` 误改成 `math-notebook/`；
   2026-11-01 又并回 `notebook/`（其下才是 `math/`）。**引用任何路径前先 `ls` 确认。**
   尤其 `notebook/math/diffrential/` 这类「目录名本身拼写就有误」的真实目录，不要顺手改。

## 附：历史改名记录（代号 / 文件名）

引用时若见到下列旧名，按新名理解 —— 这些是**已完成的改名**，不要再去「修」一遍。

- `B_algbra.tex`、`M_addtion.tex` 原为拼写错误，**2026-09-22 改名**为 `B_algebra.tex`、
  `M_addition.tex`（`main.tex` 的 `\input` 已同步）。
- 「计算必修清单」九组原记 `G1`–`G9`，因与 `G_numeric.tex` 的 `G1`–`G5` **撞名**，
  已统一改记为 `P1`–`P9`（黑板里的旧编号 `G$n$` = 笔记里的 `P$n$`）。
- 笔记目录 `notebook/` → 实为 `math-notebook/`（文档侧修正，2026-10-17）。
- `math-notebook/diffrential/`：**名字就是这么拼的**（少一个 `e`），是真实目录，
  **不要「修正」成 `differential`** —— 改了直接找不到文件。
  （2026-11-01 起该目录位于 `notebook/math/diffrential/`，拼写仍未变。）
- **2026-11-01**：`math-notebook/` 与 `11408-notebook/` 合并为 `notebook/`，
  下分 `math/`（LaTeX）· `kaoyan/`（考研，内嵌独立仓）· `projects/`（与考纲无关的工程笔记）。
  此前文里出现的 `math-notebook/` = 今 `notebook/math/`，`11408-notebook/` = 今 `notebook/kaoyan/`。
