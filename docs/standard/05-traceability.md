# 05 · 接口 ↔ 测试的可追溯路径（`graphics/`）— 谁被谁测了

> **定位**：只回答「这个接口被什么测了、测到什么程度、用什么阈值」。
> **不写**怎么做（`docs/standard/02-redlines.md`）｜**不写**数值契约（`docs/standard/01-numerics.md`）｜
> **不写**进度与排期（根 `NOW.md`）。
>
> **本文两类内容**：**§1 是台账**（会变，允许日期）；**§0、§2–§7 是稳定规程**
> （怎么建追溯链、判据怎么分类、断点怎么记）。改台账只改 §1。
>
> **为什么要有这份文件**：`demo/` 下的 19 个 ctest **不是悬垂的测试脚本**，
> 每一个都挂在 `src/` 的**具体接口**上，且头部注释里写着「多少算对」。
> 这条路径目前只存在于**每个文件自己的注释**里 —— 全局看不可见，
> 于是「哪个接口被漏测了」没人能一眼回答。本文就是那张全局图。

---

## 0. 三层结构：先认清追溯链

```
第 1 层  接口清单（真源：demo/smoke.cpp 的 EntryTable，40 条 = 27 自由函数 + 13 成员）
            ↓  取函数指针 ⇒ odr-use ⇒ 强制实例化
第 2 层  专项用例（16 个，每个覆盖一组接口，判据 18~266 项）
            ↓  头部注释即判据规格（「判据」一节，编号 ①②③…）
第 3 层  判据实现（文件内的 [A]/[B]/[C] 段与 [P] 占位段）
```

**实际公开自由函数是 31 个，闸门登记 27 个 —— 漏了 4 个**（详见 §4.1）。
所以 `EntryTable` 的 40 条**不等于**「全部接口」，它只等于「当时被登记的那些」。这是本文最重要的一个事实。

**任何一层的断点都是真问题**：
- 第 1 层漏项 → 接口从未被编译器见过（`docs/standard/02-redlines.md` §2 闸门的意义）
- 第 2 层缺失 → 接口只有「跑得通」级验证，没有权威阈值
- 第 3 层是 `[P]` 占位 → **如实记录「它现在不可用」**，而不是假装可用

> **⚠️ 这里的「三层」与 `docs/standard/04-test-writing.md` 的「三层」不是一回事**（名字撞了）：
> 本文按**追溯链**切（接口 → 用例 → 判据），`docs/standard/04-test-writing.md` 按**职责**切
> （smoke 管编译 / ctest 管算法 / apps 看现象）。
> **本文管「谁测了谁」，那边管「怎么放、怎么写」。**

---

## 1. 全仓现状（**台账节**：允许日期；刷新方法见本节末）

**19 个 ctest = 18 个 gtest + 1 个 legacy（`tensor`，24 条断言）。**

| # | ctest | `TEST` 数 | 覆盖模块 | 权威性 |
|---|---|---:|---|---|
| 1 | `scalar_traits` | 18 | `core/scalar.hpp` + `core/complex.hpp` + `autodiff/dual.hpp` | **权威**（concept 契约 + `a*b==b*a` 单测） |
| 2 | `tensor` | 24 条断言（legacy） | `core/tensor.hpp` | **占位**（`[P1]`–`[P24]` 全为「断言仍 throw」） |
| 3 | `compute_graph` | 4 | `autodiff/grad_graph.hpp` | **权威**（含三方对拍） |
| 4 | `apply` | 6 | `autodiff/dual_matrix.hpp` 的 `Apply` | 权威 |
| 5 | `backward` | 7 | `autodiff/grad_graph.hpp` 反向 | **权威**（最小闭环三方对拍） |
| 6 | `jacobian` | 11 | `autodiff/dual_matrix.hpp` | 权威 |
| 7 | `solve` | 6 | `linalg/solve.hpp` | **权威** |
| 8 | `inverse` | 8 | `linalg/inverse.hpp` | **权威** |
| 9 | `cholesky` | 10 | `linalg/cholesky.hpp` | **权威** |
| 10 | `eigen` | 5 | `linalg/eigen.hpp` | **权威** |
| 11 | `svd` | 6 | `linalg/svd.hpp` | **权威**（判据最多） |
| 12 | `qr` | 5 | `linalg/qr.hpp` | **权威**（三个分解各一遍） |
| 13 | `dual_complex` | 6 | `linalg` × `autodiff` 交叉 | 权威 |
| 14 | `expm` | 5 | `linalg/expm.hpp` | 权威（Taylor + Padé 互为对照） |
| 15 | `so3` | 13 | `linalg/so3.hpp` | **权威**（两条代码路径对拍） |
| 16 | `smoke` | 3 | **40 个公开入口** | **轻量**（阈值 `1e-10`，只判跑得通） |
| 17 | `quaternion` | 14 | `quat/quaternion.hpp` | **权威**（`[A]/[B]` 全落地，**已无 `[P]` 段**） |
| 18 | `matrix` | 5 | `core/matrix.hpp` | **权威**（构造 / 访问 / 白名单运算 / 四类契约异常） |
| 19 | `operator` | 4 | `linalg/operator.hpp` | **权威**（`Dot`/`Abs2` + 形状不匹配 throw，注入对照已做） |

**本节刻意不登记「判据数」**：它是运行期条数，任何拆分/合并都会变（上一版记
`backward 31`、`eigen 119`，迁到 gtest 后是 35 / 124，于是「合计 1175」当场失真）。
按 `docs/standard/03-test-standard.md` §2 的口径，**判据的强弱由编号与边界表决定，不由条数决定**。

**`smoke` 的 3 个 `TEST` 不是给某个算法定阈值** —— 它的 `[B]` 段每个入口只跑一次、
阈值刻意放松（源码原话：「专项判据才是权威」）；强弱看入口覆盖率（40 条）。

**刷新（改完用例后跑一遍，把上表按输出改）**：

```bash
for b in graphics/build/demo/*/*; do
  [ -x "$b" ] || continue
  printf '%-22s %s\n' "${b#graphics/build/demo/}" "$("$b" --gtest_list_tests | grep -cE '^  ')"
done
```

⚠ `tensor` 是 legacy：`--gtest_list_tests` 对它无效（会打出自己的计分板），按 24 条断言单记。

---

### 1.1 反向表：`src/` 每个头文件 → 谁在测

> 上一张表是「用例 → 覆盖模块」，看不出「哪个 hpp 没人管」。本表补这个方向。
> **「无专属」不代表没测**，但必须写明谁在间接压它。

| `src/` 文件 | 权威用例 | 专属？ |
|---|---|---|
| `core/common.hpp` | 无（纯工具：常量 / 量度） | 无 |
| `core/complex.hpp` | `scalar_traits`、`dual_complex` | 无（间接） |
| `core/matrix.hpp` | `matrix` | **有**（2026-11-13 补） |
| `core/scalar.hpp` | `scalar_traits` | 无（concept 定义） |
| `core/scalar_traits.hpp` | `scalar_traits` | **有** |
| `core/tensor.hpp` | `tensor`（legacy） | **有** |
| `autodiff/dual.hpp` | `scalar_traits`、`dual_complex`、`apply` | 无（间接） |
| `autodiff/dual_matrix.hpp` | `apply`、`jacobian`、`backward` | 无（拆三个） |
| `autodiff/grad_graph.hpp` | `compute_graph`、`backward` | 无（拆两个） |
| `linalg/operator.hpp` | `operator` | **有**（2026-11-13 补） |
| `linalg/solve.hpp` | `solve` | **有** |
| `linalg/inverse.hpp` | `inverse` | **有** |
| `linalg/cholesky.hpp` | `cholesky` | **有** |
| `linalg/eigen.hpp` | `eigen` | **有** |
| `linalg/svd.hpp` | `svd` | **有** |
| `linalg/qr.hpp` | `qr` | **有** |
| `linalg/expm.hpp` | `expm` | **有** |
| `linalg/so3.hpp` | `so3` | **有** |
| `quat/quaternion.hpp` | `quaternion` | **有** |
| `math/ode.hpp` | `ode`（`[P]` 占位） | **有**（未实现） |
| `math/fourier.hpp` | 无 | 无（骨架） |
| `math/series.hpp` | 无 | 无（骨架） |
| `math/special.hpp` | 无 | 无（骨架） |
| `math/prob.hpp` | 无 | 无（骨架） |

**规则**：新增 `src/**/*.hpp` 时本表必须同时加一行。
「专属 = 无」的必须写明谁在间接压它；四个骨架件在填实现时补用例（`NOW.md` 条目 6）。

## 2. 接口 → 用例 映射表（31 个自由函数 + 13 个 `Matrix` 成员）

**数目核对**（本轮逐头文件数出来的）：

| 头文件 | 自由函数 | 闸门登记 |
|---|---:|---:|
| `solve.hpp` | 4 | 4 |
| `inverse.hpp` | 11（`Inverse` 两个重载） | 11 |
| `cholesky.hpp` | 2 | 2 |
| `eigen.hpp` | 3 | 3 |
| `svd.hpp` | 1 | 1 |
| `qr.hpp` | 3 | 3 |
| **`expm.hpp`** | **2** | **1** ⚠️ 漏 `expm_pade` |
| `operator.hpp` | 2 | 2 |
| **`so3.hpp`** | **3** | **0** ⚠️ 整个文件未进闸门 |
| **合计** | **31** | **27** |

**覆盖强度分级**：
- **★** 有专项用例，权威阈值
- **○** 只有 `smoke` 的轻量判据（跑得通 + 方向对）
- **▣** 占位（`[P]` 段，断言仍然 throw）

### 2.1 `linalg/solve.hpp`（4）

| 入口 | 覆盖 | 权威出处 | 关键判据 |
|---|---|---|---|
| `LU(A)` | ★ | `solve` ① ② | `P·A = L·U`，**`P` 由 `piv` 独立重建，不复用 LU 内部逻辑** |
| `Solve(A,B)` | ★ | `solve` ③ ④ ⑤ | `‖AX−B‖∞/(1+‖B‖∞) < 1e-10`；与「朴素列主元高斯消元」**逐元素对拍** |
| `SwapRow` | ★ | `solve`（结构判据内） | 行交换后 `L` 的乘子顺序必须同步换 |
| `SwapMultipliers` | ○ | `smoke [B]` only | **无专项判据** —— 见 §5 弱覆盖清单 |

### 2.2 `linalg/inverse.hpp`（11）

| 入口 | 覆盖 | 权威出处 | 关键判据 |
|---|---|---|---|
| `Inverse(A)` | ★ | `inverse` ① ② ③ | `‖A·A⁻¹−I‖∞ < 1e-8` **且** `‖A⁻¹·A−I‖∞ < 1e-8`（**两个方向都测**） |
| `Inverse(A, hint)` | ★ | `inverse` ⑤ | 与 `Inverse(A)` 结果一致 —— **`hint` 只跳过探测，不改结果** |
| `Classify(A, tol)` | ★ | `inverse` ④ | 对角/旋转/随机/对称分别落到对应 `kind` |
| `is_diagonal` | ★ | `inverse` ③ | 结构分支：对角 → 逐元倒数 |
| `is_symmetric` | ★ | `inverse` ④ | |
| `is_orthogonal` | ★ | `inverse` ③ | 正交（旋转）→ `A^T` |
| `is_positive_definite` | ★ | `cholesky` ⑥ | **判据本体 = Cholesky 走通** |
| `lu_inverse` | ★ | `inverse` ① | |
| `diagonal_inverse` | ○ | `smoke [B]` only | **无专项判据** —— 但它有独立奇异判据（`docs/standard/01-numerics.md` §3.1） |
| `cholesky_inverse` | ★ | `inverse` ⑦ | SPD 档，与 LU 路径对拍 |
| `qr_inverse` | ★ | `inverse` ⑧ | `A⁻¹ = R⁻¹·Q^H`；**必查 `Q^H` 不是 `Q^T`**（实域等价，复域错） |

### 2.3 `linalg/cholesky.hpp`（2）

| 入口 | 覆盖 | 权威出处 | 关键判据 |
|---|---|---|---|
| `cholesky(A)` | ★ | `cholesky` ① ③ ④ | `‖L·L^H−A‖∞ < 1e-8`；严格上三角全 0；对角元为正实数 |
| `cholesky_solve` | ★ | `cholesky` ② | 与 LU 解之差 `< 1e-8`，自身残差 `< 1e-10` |

### 2.4 `linalg/eigen.hpp`（3）

| 入口 | 覆盖 | 权威出处 | 关键判据 |
|---|---|---|---|
| `eig(A)` | ★ | `eigen`（非对称分支） | 非对称走通用路径 |
| `eig_symmetric(A)` | ★ | `eigen` ① ② ③ ④ | 重构 `max|A−QΛQ^H| < 1e-8`；`‖Q^HQ−I‖∞ < 1e-12`；`Σλ = tr(A)` |
| `jacobi_rotation` | ○ | `smoke [B]` only | **无专项判据**（它是 `eig_symmetric` 的内部件，被间接覆盖） |

### 2.5 `linalg/svd.hpp`（1）

| 入口 | 覆盖 | 权威出处 | 关键判据 |
|---|---|---|---|
| `svd(A)` | ★ | `svd` ①–⑥ | 重构 `1e-8`；正交 `1e-12`；**独立交叉验证 `Σσ² = ‖A‖_F²`**（长方阵也成立）；`σ` 非负降序；秩亏 → `U` 走正交补 |

**注**：SVD 走 `A^HA`，**可信线 `σ/σ_max ≳ 1e-6`**，`< 1e-8` 当 0
（`docs/standard/01-numerics.md` §4.3 ③）。

### 2.6 `linalg/qr.hpp`（3）

| 入口 | 覆盖 | 权威出处 | 关键判据 |
|---|---|---|---|
| `QR_Householder` | ★ | `qr` ①–⑤ | 重构 `1e-8`；`‖Q^HQ−I‖∞ < 1e-12`；`R` 严格下三角恒 0；**Q 是 m×n、R 是 n×n（thin）** |
| `QR_givens` | ★ | 同上 | 同上 |
| `QR_Shimit` (MGS) | ★ | 同上 | 同上 |

**为什么三条都测、且不直接比 `Q`**（`qr.cpp` 原话）：

> 同一个 `A`，三个实现给出的 `Q` **差一个对角相位**（`R` 对角符号约定各不相同），
> 所以 `Q` 本身不可比；但 `Q·R = A` 与 `Q^H·Q = I` **与约定无关**。

**这是「判据必须独立于实现路径」的教科书案例** —— 判据选的量要对**所有合法实现**都成立。

### 2.7 `linalg/expm.hpp`（2 个入口，闸门只登了 1 个）

| 入口 | 覆盖 | 权威出处 | 关键判据 |
|---|---|---|---|
| `expm(A)` | ★ | `expm` 25 项 `[A]`–`[D]` | 幂零恒等式（**判精确**）、`expm(0)`、`det(exp X) = exp(tr X)`、`RᵀR=I`、`tr R = 1+2cosθ` |
| `expm_pade(A)` | ★ | `expm` `[E]` 段（7 处） | 与 Taylor 版**互为对照基线** |

**⚠️ `expm_pade` 不在 `smoke.cpp` EntryTable** —— 见 §4.1 漏项 ①。

### 2.8 `linalg/operator.hpp`（2）

| 入口 | 覆盖 | 权威出处 | 关键判据 |
|---|---|---|---|
| `Dot(a,b)` | ★ | `smoke [B12]` 是它的**第一个调用方** | `<v,v> = Σ|v_i|²`，**复数域必须共轭第一个参数** |
| `Abs2(x)` | ★ | `smoke [B12]` 同处 | 与 `Dot` 钉在一起 |

### 2.9 `linalg/so3.hpp`（3 个入口，**整个文件未进闸门**）

| 入口 | 覆盖 | 权威出处 | 关键判据 |
|---|---|---|---|
| `Cross(a,b)` | ★ | `so3 [C] [D] [F]` | 基元乘法表 + 反交换 + 正交；**手写三分量 vs 走 `Matrix` 乘法两条路径对拍**；**与四元数纯虚积对拍**（唯一同时穿过三条线的恒等式） |
| `Hat(u)` | ★ | `so3 [A] [B] [E]` | `K + K^T = 0`、对角**精确** 0；`Vee∘Hat = id` **且** `Hat∘Vee = id`；`Hat³ = −|u|²Hat` |
| `Vee(K)` | ★ | `so3 [B]` | 读 `(2,1)(0,2)(1,0)`，与 `_rot_core.py:71/:79` 同口径 |

**⚠️ `smoke.cpp` 既没 include `so3.hpp`，也没有它的 `EntryTable` 条目** —— 见 §4.1 漏项 ②。
（好在 `so3` 有 51 项专项判据且实/复各实例化过，**实际风险低**，但闸门的完整性声明不成立。）

**已知判据盲区**（`so3.cpp` 与 `docs/standard/02-redlines.md` §2 都记了）：
`Hat³ = −|u|²Hat` 与 `Vee∘Hat = id` **抓不到 `Hat` 的整体符号翻转**
（两边都是奇次，翻号互相抵消）⇒ **符号必须靠六个非对角位置逐位比对 + `Cross` 对拍钉。**

### 2.10 `core/` 与 `autodiff/`

| 入口 | 覆盖 | 权威出处 |
|---|---|---|
| `Scalar` / `CommutativeScalar` concept | ★ | `scalar_traits`（**编译期静态断言**） |
| `ScalarTraits<T>::{zero,one,fromReal,conj,abs2,real}` | ★ | `scalar_traits` |
| `Complex<T>::operator/` | ★ | `scalar_traits`（Smith 1962 算法，**除零不判**） |
| `Matrix<T>` 13 个成员 | ○ | `smoke [A]`（取地址强制实例化）+ 各用例实际使用 |
| `Tensor<T>` 24 个入口 | ▣ | `tensor`（`[P1]`–`[P24]` 断言**仍然 throw**） |
| `Apply` / `Derive` | ★ | `apply` |
| 反向图 `Backward` | ★ | `backward`（含最小闭环三方对拍） |
| `Jacobian(f,x)` | ★ | `jacobian`（分子布局，一次 sweep 填第 j 列） |

### 2.11 `quat/`（1 类）

| 入口 | 覆盖 | 说明 |
|---|---|---|
| `+ - 一元- 标量乘`、`Conjugate`、`SquaredNorm`、`Norm`、`operator*` | ★ | `quaternion [A] [B]` 真判据 |
| `Inverse`、`Normalize`、`FromAxisAngle`、`ToMatrix`、`FromMatrix`、`Rotate`、`Slerp`、`Nlerp`、`AngleOf` | ▣ | `[P]` 段**断言仍然 throw**（10 处） |

**`[P]` 的结构是一套机制，不是偷懒**（`quaternion.cpp` 原话）：

> 你实现掉一条，对应的 `[P]` 就会**变红** —— 红就是提醒，提醒你把占位判据换成真判据。
> 留空的话，实现了也没人知道，没实现也没人知道。

---

## 3. 判据的六种类型（写新用例时照这个分类）

从 19 个用例归纳出来的，**不是每个都用满六种，但每种都要考虑**。

| 类型 | 问什么 | 例子 | 不受什么影响 |
|---|---|---|---|
| **① 结构性** | 形状/三角/对角是否**精确**成立 | `L` 严格上三角全 0；`K+K^T=0`；`R` 严格下三角恒 0 | 舍入（这些位置**必须精确 0**） |
| **② 重构** | `f` 的正逆是否闭合 | `‖Q·R−A‖∞`、`‖L·L^H−A‖∞`、`‖UΣV^H−A‖∞` | 实现路径 |
| **③ 独立不变量** | 有没有一条**与实现无关**的守恒量 | `Σσ²=‖A‖_F²`、`Σλ=tr(A)`、`det(exp X)=exp(tr X)` | **实现路径**（最强判据） |
| **④ 解析对拍** | 手算的闭式解对不对 | `2×2` 闭式特征值；`2×2` Hermitian 的 `L`；`|R11|,|R22|` | 数值方法（有闭式就用闭式） |
| **⑤ 跨实现对拍** | 两条**独立代码路径**是否一致 | SVD vs `eig(A^HA)`；`Cross` 手写三分量 vs `Matrix` 乘法；三个 QR 分解 | 单一实现的 bug |
| **⑥ 异常路径** | 该抛的是否抛、抛对类型 | 奇异/非方阵/`m<n`/空矩阵全 throw；**类型符合 `docs/standard/01-numerics.md` §5** | — |

**判据强度排序**（`docs/standard/02-redlines.md` §1 第 2 条的精神）：

> **③ 独立不变量 > ⑤ 跨实现对拍 > ④ 解析对拍 > ② 重构 > ① 结构性 > ⑥ 异常**

前四种**都不复用被测实现的逻辑**，是最可信的。而「拿实现 A 的输出当实现 A 的输入验」是最弱的。

**反面教材（本仓真实发生）**：`Hat³ = −|u|²Hat` 属于 ③，看起来很强 ——
但它对**奇次符号翻转不敏感**，所以 ③ 也有盲区，必须配 ① 逐位比对。

---

## 4. 已知断点（必须知道，改之前先看这里）

### 4.1 闸门漏项两条（**本文最该被记住的发现**）

`smoke.cpp` 自己定的规矩：

> 新增公开入口时**必须**补一行（`EntryTable` + `GateCount` 两处，加 `kEntryCount` 计数），
> 否则闸门静默失效。

**规矩被违反了两次，原因都是「新增文件/入口时没回头补闸门」**：

#### ① `expm_pade`（登记漏 1 个入口）

`src/linalg/expm.hpp:72` 的 `expm_pade` 是**公开入口**，
`demo/linalg/expm.cpp` 里有 **7 处**使用（`[E]` 段 4 项判据，它是 Padé 路线的唯一验证），
但 **`EntryTable` 没有它**（`grep -c expm_pade demo/smoke.cpp` → **0**）。

**修法**（三处，缺一处无效）：
1. `EntryTable` 加 `static constexpr auto expm_pade_all = &expm_pade<T>;`
2. `GateCount()` 加 `touch(E::expm_pade_all);`
3. `kEntryCount` `40` → `41`，注释「27 自由函数 + 13 成员」→「28 + 13」

#### ② `so3.hpp` 整个文件（登记漏 3 个入口）

`src/linalg/so3.hpp` 的 `Cross` / `Hat` / `Vee` ——
**`smoke.cpp` 既没有 `#include "linalg/so3.hpp"`，也没有对应条目**。
而 `smoke.cpp` 头部声明「本闸门覆盖 **core + linalg**」，`so3.hpp` 就在 `linalg/` 下。

**为什么会漏**：`so3.hpp` 是 **2026-10-20** 新增的，而 `smoke.cpp` 的体检是 **2026-10-14**。
**新增一个头文件时，闸门不会自己知道。**

**实际风险：低但存在。** `so3` 有 51 项专项判据，且实/复各实例化过 ——
所以不是「从未被编译器见过」，只是**失去了「后续改动仍被实例化」的保障**。
（闸门防的正是这个：`docs/standard/02-redlines.md` §2 原文「将来某人给某入口加了新的模板分支、
或某个入口失去全部调用方之后再被改坏，专项用例都发现不了，本文件能」。）

**修法**：`#include "linalg/so3.hpp"` + `EntryTable` 三条 + `GateCount()` 三行 +
`kEntryCount` 再加 3（与 ① 合计 `44`）。

#### 两条合起来的结论

> **闸门只保证「登记过的入口」被实例化，不保证「全部入口」被登记。**
> 所以本文的 §2 表才是「接口全图」的真源，`EntryTable` 只是它的子集。
> **每次新增 `src/` 头文件或公开函数，都要回来改这份表** —— 这是本文存在的第二个理由。

### 4.2 只有 `smoke` 级覆盖的入口（无专项判据）

| 入口 | 现状 | 风险 |
|---|---|---|
| `SwapMultipliers` | 仅 `smoke [B]` | 它是 `LU` 换行时同步乘子的内部件，**错了会静默给出错的 `L`** |
| `jacobi_rotation` | 仅 `smoke [B]` | `eig_symmetric` 的内部件，被间接覆盖（可接受） |
| `diagonal_inverse` | 仅 `smoke [B]` | ⚠️ **它有独立奇异判据**（`|d| <= tol` 抛），但**没有专项用例验证它真的抛** |

**这三条不一定要马上补**（`smoke [B]` 至少保证跑得通且方向对），
但**不能以为它们是"权威覆盖"** —— 它们的阈值是 `1e-10` 的轻量判据，不是算法精度判据。

### 4.3 占位覆盖（`[P]` 段）

| 用例 | 占位项数 | 对应 `src` 的 `throw` 语句 | 框架 |
|---|---:|---|---|
| `tensor` | 24（`[P1]`–`[P24]`）+ `[G]` 8 条已写好但未注册 | 35 处 `throw std::...` | legacy |
| `quaternion` | **0**（`[P]` 段已全部落地，现存 14 个 `TEST`） | 剩 5 处全是契约性：2 处 `domain_error` + 3 处 `invalid_argument` | **gtest**（2026-10-30） |
| `scalar_traits` | 0 | — | **gtest**（2026-10-30） |
| `solve` | 0 | 4 处 `throw` 全有 `[E] Contract` 覆盖（2 `runtime_error` + 2 `invalid_argument`） | **gtest**（2026-10-30） |
| `expm` | 0 | ⚠️ `expm_pade` 的 2 处 `invalid_argument`（非方阵 / 空矩阵，`expm.hpp:133,136`）**无契约判据** —— 覆盖率实测唯一的两行 0 命中，属「契约用例缺一条」 | **gtest**（2026-10-30） |
| `inverse` | 0 | ⚠️ `diagonal_inverse` 近奇异 throw（`inverse.hpp:183`）+ `RigidTransform`/`Projection`/兜底 三处 `logic_error`（249/250/252）**无判据** | **gtest**（2026-10-30） |
| `cholesky` | 0 | 8 处 `throw` 全有 `[H] Contract` 覆盖 | **gtest**（2026-10-30） |
| `eigen` | 0 | ⚠️ `eig_symmetric` 的非方阵/空矩阵（139/142）与 **Jacobi 迭代上限**（216）无判据；`eig` 的非对称 `logic_error` 有 `[E]` | **gtest**（2026-10-30） |
| `svd` | 0 | ⚠️ 正交补补不出基（`svd.hpp:111` 内部错误 `runtime_error`）无判据；空矩阵两入口有 `[F]` | **gtest**（2026-10-30） |
| `qr` | 0 | 三个入口的空矩阵 / m<n **都有** `[E]`；⚠️ 内部 `QR: 无法补出正交方向`（138）无判据 | **gtest**（2026-10-30） |
| `dual_complex` | 0 | 不直接判 `throw`（走 `solve` 的约定，`[F]` 各一条 `invalid_argument` / `runtime_error`） | **gtest**（2026-10-30） |
| `so3` | 0 | 5 处形状 `invalid_argument` 全有 `[G1]`–`[G5]` | **gtest**（2026-10-30） |
| `smoke` | 0 | 无 `throw` 判据（它是闸门）；`[B6e]` 借 `qr_inverse` 的零矩阵奇异 | **gtest**（2026-10-30） |
| `compute_graph` | 0 | 未实现的 `GradOp` 在本用例里不出现（占位归 `backward`） | **gtest**（2026-10-30） |
| `apply` | 0 | `[F1]`/`[F2]` 形状 `invalid_argument` + `[F3]` 1×1 广播不抛 | **gtest**（2026-10-30） |
| `backward` | 0 | `[E1]`/`[E1b]`/`[E2]`/`[E3]` 钉住 `CWisePow`/`Inverse`/`Sigmoid` 的占位 throw 与 arity 守卫 | **gtest**（2026-10-30） |
| `jacobian` | 0 | `[G1]`–`[G4]` 覆盖行向量/输出非列/谎报 m/`Apply` 形状；⚠️ **3 参数版**的 x 非列与 m<0（243/247）无判据 | **gtest**（2026-10-30） |

**占位的语义是「如实钉住不可用」**，不是「测过了」。
**统计覆盖率时 `tensor` 这一块必须单列**，不能算进「已实现」——
它使 `ctest 17/17` 的有效覆盖实为 **16/17**。

**计数口径（2026-10-30 定）**：只数 `throw` **语句**（行首 `throw std::`），**不数注释里出现的字样**。
含注释的计数会把 `tensor.hpp` 数成 55（该文件注释大量讨论 throw 的类型约定），
这正是同一事实先后写出 51 / 55 / 62 三个数的原因。可复现命令：

```
uv run python -c "import re;s=open('graphics/src/core/tensor.hpp',encoding='utf-8').read();print(len(re.findall(r'(?m)^\s*throw\s+std::',s)))"
```

### 4.4 无实现的模块（无 ctest）

`pde.hpp` **不存在**（PDE 侧落在 `grid` / `assemble`）。
`grid` / `assemble` / `forms` / `geom` / `taylor`、`linalg/{sparse,cg}`、`io/npy` 均已有骨架但**无 ctest**。
`src/linalg/operator.hpp` 的 `LinearOperator` 只有 40 行骨架。
`classify.hpp` 不存在（`Classify` 暂住在 `inverse.hpp`）。

---

## 5. 新增一个接口 / 一个用例的检查表

### 5.1 新增公开入口（`src/` 侧）

- [ ] **`docs/standard/01-numerics.md` §8 九条全过**（形状检查/数值检查/容差参数/`abs2`/实复实例化/`Dual<Complex>` 实例化…）
- [ ] `smoke.cpp` **三处**：`EntryTable` 一行 + `GateCount()` 一行 + `kEntryCount` 计数
      （**§4.1 两条漏项就是漏了这一步**）
- [ ] 新增**头文件**时额外补 `#include`（`so3.hpp` 的漏法）
- [ ] 在本文 §2 的表里**补一行**
- [ ] 若有专项用例 → 标 **★**；若只有 `smoke` → 标 **○** 并进 §4.2 弱覆盖清单

### 5.2 新增一个 ctest 用例

- [ ] **头部注释先写判据**（`docs/standard/02-redlines.md` §1「判据先行」）：
      编号 `①②③…` + **每条的具体阈值** + 「为什么是这个量级」（`docs/standard/01-numerics.md` §4.2）
- [ ] 覆盖 §3 的六种类型中**能用的全部**，尤其是 **③ 独立不变量**
- [ ] **实/复各实例化一次**（`docs/standard/02-redlines.md` §1 第 1 条，此坑已 5 次）
- [ ] **病态输入必列**：`n=0/1`、近奇异、零阵、尺度悬殊
- [ ] **判据函数与批量循环包 `try`**（异常会 terminate，退出码 134）
- [ ] `CMakeLists.txt` 注册 `add_test`
- [ ] 在本文 §1 表里补一行（填入**实测判据数**，不是估算）

### 5.3 判据数怎么填

**不要估算。** 跑一遍数 `[OK]` 行：

```bash
cd graphics && for t in core/scalar_traits linalg/svd ...; do
  echo "$t = $(./build/demo/$t 2>&1 | grep -c '\[OK\]')"
done
```

理由：`Checker` 有两种输出格式（`[OK]` 与 `got=/want=`）。
**用 `grep '检查'` 会漏掉 `scalar_traits` 和 `compute_graph`** —— 本轮实测踩过。

---

## 6. 怎么读失败输出

```bash
./graphics/run_tests.sh          # 全量：只看到哪个 ctest 红
./graphics/run_tests.sh -d       # 明细：看到逐项 [OK]/[FAIL]
./graphics/build/demo/linalg/svd # 单跑某个用例
```

**定位顺序**：

1. 先看 `[FAIL]` 那一行的**名字**（`Checker::check(bool, name)` 的名字是手写的，通常已含数值）
2. 回到该用例头部的「判据」编号，找到**它属于 ①②③ 哪一条**
3. 按那一类的**阈值依据**判断是「实现错」还是「判据病态」
   - ① 结构性（要求精确 0）红 → **几乎一定是实现错**
   - ③ 独立不变量红 → 先查判据的量级（`docs/standard/01-numerics.md` §4.2）
4. 仍判断不了 → 跑 `run_tests.sh -w` 看 `-Wall -Wextra` 的模板告警

**退出码**：`0` 全过 / `1` 有 FAIL。`run_tests.sh` 用 ctest 聚合，
**单项用例的退出码 134 = SIGABRT = 判据函数没包 `try`**。

---

## 7. 与其它文档的关系

| 问题 | 去哪 |
|---|---|
| 「多少算对」「判据五条」「闸门与注入」 | `docs/standard/02-redlines.md` |
| 「除零/容差/错误类型/布局」这些**硬约束** | `docs/standard/01-numerics.md` |
| 「这个接口被什么测了、判据多少项」 | **本文** |
| 「接下来做什么」 | 根 `NOW.md` |
| 「这个件由哪条 `E` / 哪个 `W` 承担」 | `learning-todo` 仓 `coverage.md` |
| 「这个件的工程水平算几档」 | `learning-todo` 仓 `levels.md` + `docs/career/roles.md` |

**一句话**：`docs/standard/02-redlines.md` 说**怎么验**，`docs/standard/01-numerics.md` 说**必须满足什么**，
本文说**已经验了什么、还差什么**。
