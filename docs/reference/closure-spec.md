# docs/reference/closure-spec.md — 闭环缺口的验收规格

> **定位**：`NOW.md` §1 / §2 的技术规格 —— 每个交付物的「做什么 / 算做完 / 不做什么 / 前置」。
> **不写**：接下来做什么、先后顺序（→ `NOW.md`）；判据方法论（→ `docs/standard/04-test-writing.md` §4）。
> **编号 `1.`–`10.` 与 `NOW.md` 的条目一一对应**，改一边必须改另一边。
> **条目 11–14 的判据已在 `NOW.md` §2　末尾**，详细规格开工时补；本文当前覆盖 1–10。
> **§3 接缝级判据骨架**：2026-11-18 从 `NOW.md` §2b.2 迁入（跨模块约定错判据，工程判据真源）。

---

## 1. 闭环缺口（本版主体，六件）

载体编号：`grid`/`assemble` → `W5a`；`sparse`/`cg` → `W5b`；第 6 条 → `W3`/`W4`；
`npy` 属输出契约（`ue5-pipeline`），不占 `W`。编号体系不在本仓，按需查规划。

### 1. `math/grid.hpp` —— 结构化网格（1D / 2D）

**位置**：⑤ 层的地基，`sparse` 与 `assemble` 都吃它。

- **做什么**：
  - `Grid1D`：`[a,b]` 上 `n` 个**节点**、`n-1` 个**单元**，间距 `h=(b-a)/(n-1)`。
  - `Grid2D`：`nx × ny` 节点，`(nx-1)(ny-1)` 个矩形单元，**每格切两个三角形**（固定对角线，方向写死）。
    节点编号**行主序** `p = j*nx + i`，单元表存三角形→3 个全局节点号。
  - 边界查询：`DirichletDofs()` 返回边界节点号（1D 两端；2D 四条边）。
  - 只存**几何与连接**，不存值（值是 `Matrix`）。
- **算做完**：
  - 1D `n=5, [0,1]` → 节点 `{0, .25, .5, .75, 1}`，边界 `{0,4}`（手算表对拍）。
  - 2D `4×3` → 12 节点，内部 `(4-2)(3-2)=2` 个，边界 **10** 个；三角形数 `2*3*2=12`（手算对拍）。
  - 编号与单元表用**独立手算表**核对 —— 不许用"遍历一遍看像不像"当判据。
- **不做**：非结构网格 / 自适应加密 / 高阶单元 / 周期边界 / 曲线边界。
- **前置**：无。

### 2. `linalg/sparse.hpp` —— CSR 存储与 SpMV

**位置**：⑤ 层的存储格式；`assemble` 生产它，`cg` 通过 `Multiply` 消费它。

- **做什么**：
  - `CSR<T> { int rows, cols; std::vector<T> values; std::vector<int> colIdx; std::vector<int> rowPtr; }`，
    `rowPtr` 长度 `rows+1`、`rowPtr[0]=0`、`rowPtr[rows]=nnz`。
  - `FromDense(const Matrix<T>&)`（只给测试与小规模用）。
  - `Multiply(const CSR<T>&, const Matrix<T>& x) -> Matrix<T>`（`x` 是 `n×1`，D19）。
  - `ToDense(const CSR<T>&)`（**只给对拍用**，不许出现在生产路径）。
- **算做完**：
  - 与稠密乘逐点对拍：随机 `100×100`、密度 5%，`<= 1e-14`。
  - 三对角手算：`[-1,2,-1]` 的 `rowPtr = [0,2,5,8,...]` 逐项核对。
  - 边界形状：`1×1`、单行、单列、全零行、`nnz=0` 都不许崩。
  - 复杂度记一笔：一次 SpMV `O(nnz)`，与稠密 `O(n^2)` 在 `n=1024` 的耗时比进日志。

**算法集合（与稠密分开，不共用）**

| 算法 | 稀疏侧 | 理由 |
|---|---|---|
| SpMV | 要 | 所有 Krylov 方法只靠它 |
| CG | 要（通过 `apply`） | 只需要 `A*x` |
| Thomas（1D 三对角） | 要 | `O(n)` 直接解 |
| LU / QR / SVD / eigen | **不重写** | 需要符号分解、填充控制、重排序，是另一个项目 |
| 预条件（ILU / AMG） | 不做（`NOW.md` §3 已挂起） | 需要额外的三角结构 |

**接口形态**：不引入 `Matrix_View`，不引入算子类。`CG` 用模板参数接 `apply`（见条目 4）：

```cpp
template <class T, std::invocable<const Matrix<T>&> Apply>
CGResult<T> CG(Apply&& apply, const Matrix<T>& b, T tol, int maxIter);
```

**唯一不同的地方**：稠密 SpMV 是 `n×n` 双重循环；CSR 是「外层 `n` 行、内层该行 `nnz`」。
**CG 主体一行不改** —— 它只通过 `apply` 认识矩阵。

- **不做**：CSC / COO / 块稀疏 / 重排 / 并行 / 插入式组装（装配直接产出三数组）。
- **前置**：无（不依赖 `grid`）。

### 3. `math/assemble.hpp` —— P1 拉普拉斯装配 + Dirichlet

**位置**：⑤ 层的核心。输入网格，输出 `(A, b)`。**这是"连续 → 离散"唯一的一次翻译。**

- **做什么**：
  - `LaplacianMatrix(const Grid1D&) -> CSR<T>`：P1 有限元，单元刚度 `K_e = (1/h)[[1,-1],[-1,1]]`。
  - `LaplacianMatrix(const Grid2D&) -> CSR<T>`：P1 三角元，直角三角形
    `K_e = (1/2)[[2,-1,-1],[-1,1,0],[-1,0,1]]`；装配靠单元循环 + 局部→全局映射。
  - `AssembleLoad(const Grid1D& / Grid2D&, f) -> Matrix<T>`：`b_i = ∫ f φ_i`。`f` **只接受多项式（次数 <= 2）**，
    用闭式积分：1D 线性 `f` 为单元上 `h/6 * [2f_i + f_{i+1}, f_i + 2f_{i+1}]`；
    2D 三角形用 `∫ λ1^a λ2^b λ3^c dA = 2A * a!b!c!/(a+b+c+2)!`。
    **不用集中质量（lumped）** —— 那是另一种离散，会与 P1 插值误差混在一起，让"阶 2"无法归因。
    非多项式 `f` 需要求积器：本期不做（见 §3）。
  - `ApplyDirichlet(CSR<T>& A, Matrix<T>& b, dofs, values)`：行/列清零 + 对角置 1 + `b` 减去边界值贡献
    （**保持对称**，CG 才成立）。
- **算做完**：
  - 1D 手算：`n=3, h=0.5` → `A = (1/h)[[1,-1,0],[-1,2,-1],[0,-1,1]]`，逐项对拍。
  - 对称性：`A(i,j) == A(j,i)` 逐项（浮点精确相等 —— 装配同一条路径算两次）。
  - 行和：未加边界时内部节点行和为 0（常数在核里）。
  - **1D 节点精确性**：`u=x(1-x)`、`f=2`，P1 解在**节点上与解析解逐点相等**（机器精度）。
    这条最狠：载荷装配错、边界处理错、单元刚度错，任一都立刻红。
  - **收敛阶**：同上的 L2 误差（节点之间是插值误差）随 `h` 降 4 倍，`n=16/32/64/128` 三次比值在 `[3.8, 4.2]`。
  - 2D：`u=x(1-x)y(1-y)`、`f=2y(1-y)+2x(1-x)`，L2 阶 2（2D 节点**不**精确，别套 S1 的判据）。
- **不做**：非结构网格、P2/高阶、混合元、变系数（先常系数）、Neumann 与 Robin（自然边界要改 `b`，
  留到下一轮）、周期边界。
- **前置**：`grid.hpp` + `sparse.hpp`。

### 4. `linalg/cg.hpp` —— 共轭梯度

**位置**：⑥ 求解层。吃"能乘向量"，**不绑定 CSR**。

- **做什么**：
  - `CG(apply, b, tol, maxIter) -> CGResult{ x, iters, residual }`，
    `apply: Matrix<T>(const Matrix<T>&)`。`apply` 用**模板参数 + `std::invocable` 约束**（零开销），
    **不引入算子类型** —— CG 只需要"乘一下"，不需要伴随/复合（见条目末的更正）。
  - 前置检查：`b` 是 `n×1`、`tol > 0`、`maxIter > 0` → `invalid_argument`；
    迭代到上限仍不满足 → `runtime_error`（输入合法但数值做不到）。
- **算做完**：
  - 与直接解（`linalg/solve` 或 Cholesky）在 1D 泊松上逐点对拍，残差 `<= 1e-10`。
  - 迭代数**只记录不设阈值**：`n=32/64/128` 的 `iters` 报出来（1D 无预条件约 `O(n)` 量级；
    不要把理论上界当判据）。
  - **失败模式必须能报**：给一个非 SPD 的 `apply`（例如未加边界的纯拉普拉斯，零空间非平凡），
    必须表现为残差停滞/上升并被 `maxIter` 截断抛 `runtime_error`，**不许死循环**。
  - 注入对照：把 `alpha = r·r / (p·Ap)` 写成反号 → 立刻发散，用例红。
- **不做**：预条件（Jacobi / ILU）、GMRES / BiCGStab、重启、复域（先只要实 SPD）。
- **前置**：无（`apply` 用 lambda 传，`sparse` 只是它的一个用法）。
- **更正（2026-11-02）**：CG **不需要**伴随/算子复合，所以它不是 `LinearOperator` 的消费者。
  `LinearOperator`（`apply` + `adjoint` + 复合）等**预条件或最小二乘**出现时再建 —— 现在建就是没有消费者的层。

### 5. `io/npy.hpp` —— 产物落盘

**位置**：⑥ 末端。没有它，前面所有层都只能靠 `printf` 验收。

- **做什么**：
  - `WriteNpy(path, const Matrix<T>&)`：`.npy` **v1.0**，`<f8` 小端，C-order，`shape = (rows, cols)`。
  - `WriteMeta(path, kind, shape, params)`：手写 JSON（**不引第三方**）；`kind` 取
    `docs/design/ue5-pipeline.md` 表 2 的枚举（`scalar_field` / `vector_field` / `spectrum` / `trajectory` …）。
- **算做完**：
  - 用 `uv run python -c "import numpy as np; a=np.load('x.npy'); print(a.shape, a.dtype)"` 读回，
    shape/dtype 一致，逐点数值相同（`<= 1e-15`）。
  - 四种形状：`1×1`、`1×N`、`N×1`、`0×0`（空矩阵要能写能读）。
  - 头部对齐按 npy 规范（header 总长是 64 的倍数）。
- **不做**：读 `.npy`（numpy 是唯一读者）、`.npz`、大端、压缩、vtk。
- **前置**：无。
- **契约真源**：`docs/design/ue5-pipeline.md` v0.1（输出 = `.npy` + `meta.json`；一个文件一种 `kind`）。

### 6. `math/` 四件填实现 —— `fourier` / `series` / `special` / `prob`

**位置**：④ 层。**骨架已建（2026-11-02），函数体全 `throw`，注释即规格。**

- **做什么**：按各头文件「一、API 契约」把函数体填上，并补 5 个 ctest：
  `fourier` / `series` / `special` / `prob` / `fft_prob`（跨文件三角）。
- **算做完**（判据口径已按 D20 修正）：
  - `FFT` vs 朴素 `DFT`：`N=1024` 复数随机，`‖FFT-DFT‖∞ / ‖X‖∞ <= 1e-13`；
    **另加有条件逐点**：只对 `|X_k| >= 0.1‖X‖∞` 的 bin 判逐点。
    （原写法"逐点相对 `1e-12`"是病态判据，近零 bin 必然假红。）
  - 卷积**三条路径**（时域直接 / 频域补零 / 循环矩阵乘）逐点 `<= 1e-12`；Parseval 带 `1/N` 同量级。
  - 方波 Gibbs 过冲 `≈1.0895`（跳变的 8.95%）且**不随 K 减小**；`Reconstruct` 漏乘 `n` 的病态要能被幅度判据抓住。
  - `erf` 与 Python `math.erf` 差 `<= 2 ulp`；`Φ(Φ^{-1}(p))-p <= 1e-14`（`p ∈ [1e-12, 1-1e-12]`）。
  - `BoxMuller`：`N=1e6` 时 `|mean| <= 3/sqrt(N)`、`|var-1| <= 3*sqrt(2/N)`、同 seed 逐位可复现。
  - 接缝：实 PMF 与**复 PMF** 各一次（只翻频轴不共轭；实 PMF 下共轭恰好成立，测不出来）。
  - 高斯不动点：`dx ∈ {0.5,0.4,0.3,0.25}` 四点，残差斜率与 `exp(-pi/dx^2)` 的预测一致（实测后填表）。
- **不做**：任意长度 FFT / 2D / `rfft` / 窗函数 / 多元正态 / 拒绝采样 / KS 检验。
- **前置**：无。

#### 6b 统计推断（并入 `prob.hpp`）

- **做什么**（4 个函数）：
  - `SampleStatsOf(vector) -> {mean, var, se}`，`se = sqrt(var/n)`，`var` 用 `n-1`。
  - `NormalCI(mean, se, level) -> [lo, hi]`（大样本正态区间）。
  - `MonteCarloIntegrate(f, sampler, n) -> {value, se}`。
  - `Coverage(truth, n, R) -> double`：重复 `R` 次，真值落在 CI 内的比例。
- **算做完**：
  - 无偏 + 一致：`∫_0^1 x^2 dx = 1/3`，`N=1e6`，`|est - 1/3| <= 3·se`。
  - 标准误按 `1/sqrt(N)` 降：`N` 翻 4 倍，`se` 比值 ∈ `[1.9, 2.1]`。
  - 95% CI 覆盖率：`R=200`、`N=1e4`，覆盖率 ∈ `[0.93, 0.97]`。
  - 同 seed 逐位可复现。
- **不做**：MCMC / 重要性采样 / 准蒙特卡洛 / 核密度 / 假设检验。
- **注意**：覆盖率用例标 `[slow]`，不进默认 ctest（`R×N = 2e6` 次采样）。

---

## 2. 不在闭环上，但仍在本期（三件 + 一条支线）

### 7. 张量 `Tensor` / `TensorView` —— **已完成（2026-11-06）**

`src/core/tensor.hpp` ①–⑤ 全部落地（775 行、`待实现` 只剩一句注释、13 处 `throw` 全契约性）；
`demo/core/tensor.cpp` 的 `[P1]`–`[P24]` 占位已换成 `[A]`–`[G]` 七组真判据
（double/float 各一遍，单跑 **148 项 FAIL 0**）。

遗留（不进本期）：仍走 legacy Checker 未迁 gtest；`demo/core/CMakeLists.txt` 顶部
「骨架期 24 条 `[P]` 占位」那段注释已过期。

- **不做**：收缩 / 乘法 / einsum 进类（都是自由函数）；编译期 rank；并发 / COW / 表达式模板。
- **前置**：无。设计口径真源 = `tensor.hpp` 头注释 + `docs/standard/02-redlines.md` §0。

### 8. `math/ode.hpp` —— Euler / RK4 / Verlet·辛欧拉

**位置**：③ 层的"时间方向"。**不在闭环上**（泊松是稳态问题），但它是 `E-ODE-3` 与保结构判据的出口。

- **状态（2026-11-07 实测）**：**实现已完成**（`ode.hpp` 536 行、六入口、`待实现` 0、`throw` 只 2 处，
  都在 `Integrate` / `IntegratePhase` 的入参校验）。缺的是验收：`demo/math/ode.cpp` 仍是
  `[P1]`–`[P6]`「断言它仍 throw」⇒ **6 条全红，是 ctest 唯一的红**。
- **算做完**：`[A]` 一阶斜率 −1 / `[B]` RK4 斜率 −4 / `[C]` 保结构能量包络不增长 /
  `[D]` 与自建参考 RK4 逐点对拍 / `[E]` 入参校验的**精确异常类型**（外加「界内不抛」反向判据）。
  **`[E]` 先要定口径**：四个 `*Step` 入口没有守卫（只有 `Integrate` 两个有）—— 要么给 step 补前置检查，
  要么 `[E]` 只覆盖两个 `Integrate`，不要写成「六个入口」。
- **不做**：自适应步长（RK45）、隐式（BDF/Radau）、事件检测。
- **前置**：无。

### 9. `math/forms.hpp` —— 微分形式 / 外微分 / Stokes 三定理

**位置**：数学完整线，**不在闭环上**。`IF-C2`（张量与指标）的第一个真消费者。

- **做什么**（一个 hpp + 两个 ctest）：
  1. `Form<T>` 哑容器（`(n,k)` + 压缩分量 `C(n,k)`）+ 组合工具（`Binomial` / 字典序索引 / 补集索引）；
     一切运算仍是自由函数。
  2. `Wedge` / `HodgeStar`（只做欧氏）/ `InteriorProduct` / `Pullback`（Cauchy–Binet 子式）。
  3. `ExteriorDerivative(w, dcoeff)` —— **偏导由调用方给**（`C(n,k) x n`），库只做反对称组装。
- **算做完**：
  1. `d^2 = 0` 与 Leibniz 律在**二次多项式系数**上逐分量 `<= 1e-14`（精确代数恒等式，不是收敛）。
  2. `F*dω = d(F*ω)`（线性 `F` 与二次 `F` 各一）；`F*(dx∧dy) = det(J) dx∧dy`。
  3. Hodge 对合 `**w = (-1)^(k*(n-k)) w` 逐分量。
  4. **n=3 字典**：0-形式↔`grad`、1-形式↔`curl`、2-形式↔`div`，与显式叉积/散度对拍。
  5. **Stokes 验证分两步**（否则红了无法归因）：

     | 步 | 依赖 | 判据 | 红了说明 |
     |---|---|---|---|
     | ① 连续侧 | 只有 `forms`（无网格） | Green / 散度 / Stokes：三次多项式 + 张量积 Simpson，两边 `<= 1e-13` | `Wedge` / `d` / `Hodge` 错 |
     | ② 离散侧 | `forms` + `grid` + DEC（条目 14） | `∂∂ = 0`（整数）；`⟨dω,σ⟩ = ⟨ω,∂σ⟩` `<= 1e-15`；内部面抵消 | `grid` 三角形表或 incidence 符号错 |

     > Stokes 同时是 `grid` 与 `forms` 的消费者，但**必须分两步验收**：
     > ①过、②不过 ⇒ 问题在网格或定向，不在微分形式。
- **不做**：流形/图册/坐标卡（只在 `R^n` 单个坐标卡上）、de Rham 上同调、
  DEC 主件（**2D DEC 作为条目 14 选做**）、通用求积器、非欧度量下的 Hodge。
- **约定来源（不自创）**：外积 / `d` / 拉回 / Hodge / 边界定向照 Lee Ch.14–16 与 Tu；
  **定义用性质**（`ω ∧ *η = ⟨ω,η⟩ vol`、`∫_∂M ω = ∫_M dω`），分量公式只作推论写进 ③段。
- **越界口径**：`k+l > n` 时 `Wedge` 抛 `invalid_argument`（表示层存不下，不是数学上非法）。
- **前置**：无（不依赖 `Tensor`；反对称化的外部真值用叉积/行列式）。

### 10. 并行支线：开发回路（与 vtk / UE5 **无关**）

**位置**：不在六层里 —— 它是"算完能看见"的**最短通路**，也是 `§0.5` 三个自检场景的**手动版**。
与 vtk / UE5 **并行**的含义是：**共用同一套数据契约（`.npy` + `meta.json`），不共用代码路径**。
所以这条线做完，将来 vtk / UE5 直接吃同一批文件，不用重写。

**为什么它能独立**：不被 `grid` / `assemble` / `cg` 阻塞 —— 第一阶段用**解析场**就能把
"写 → 读 → 画"整条通路跑通；等闭环齐了，同一个 app 加一个 `--mode fem` 就接上了。

- **做什么**（三件）：
  1. `graphics/demo/apps/poisson1d.cpp`（`EXCLUDE_FROM_ALL`，**不进 ctest**；在
     `demo/apps/CMakeLists.txt` 加三行）：
     `--mode analytic`（默认，写 `u=sin(pi x)` 的采样）/ `--mode fem`（等闭环；未实现时
     打印它依赖哪几条并以**退出码 2** 退出，不许假装成功）；`--n`、`--out <dir>`；
     末行打印 `iters` / `residual` / 产物绝对路径。
  2. `graphics/scripts/quicklook.py`：读 `.npy` + **同名** `.meta.json`
     （`poisson1d.npy` ↔ `poisson1d.meta.json`）→ 存 PNG（`matplotlib` **无头后端** `Agg`）；
     标题里带 `n`，fem 模式再带 `iters` / `residual` —— **图本身就是一次验收**，不用回终端对数字。
  3. `run_apps.sh` 已有"构建 + 运行 + 透传参数"，**不改**；端到端就是两条命令（见下）。
- **算做完**：
  - 两条命令出图：
    `./graphics/run_apps.sh poisson1d -- --mode analytic --n 64 --out graphics/build/out`
    → `uv run python graphics/scripts/quicklook.py graphics/build/out/poisson1d.npy`。
  - `np.load` 读得回、`json.load` 读得回、PNG 存在且非空（`> 1 KB`）。
  - **改一行源码 → 图变**：增量构建 + 运行 + 画图 `< 10 s`。这是"回路通了"的唯一硬判据，
    比"能出图"重要得多。
  - 依赖只有 `numpy` / `matplotlib`（已在 `pyproject.toml`）；脚本 `import` 里出现
    `vtk` / `OpenGL` / `imgui` 就算越界。
- **不做**：vtk / UE5 / OpenGL / ImGui（那是别的落点）、交互窗口与 `plt.show()`
  （无头环境会挂，一律存 PNG）、视频 / GIF、通用 CLI 解析库、配置文件格式、
  自动把 PNG 提交进 `learning-todo/`（留档是显式动作）。
- **前置**：`WriteNpy`（第 5 条，可先只支持 `<f8`）—— **只有这一条**，所以支线可以立刻开工；
  `--mode fem` 的前置是第 1–4 条。

---

## 3. 接缝级判据骨架（2026-11-18 从 NOW.md §2b.2 迁入）

> **是什么**：模块级判据（`[A]`–`[G]`）证明「每个零件对」；**接缝级判据证明「零件装在一起还对」**。
> 专抓单模块测试抓不到的**约定错**（D19 转置 / D20 归一化 / 半角）。几乎不增代码（调两个已有函数 + 断言恒等式）。
> **放哪**：`demo/seams/` 跨模块用例，注册 ctest、登记 `05-traceability.md`；是新增判据类别，不替换模块级。
> 阈值是**量级建议**，正式值按 `03-test-standard.md` 误差预算定；注入用例规格补进本文。
> **候选来源**（喂哪些场景 / 前置）→ `learning-todo` 仓 `version.md` §1b；本文只存判据。

| 接缝（左 × 右） | 恒等式 | 范式 · 量级 | 主线 / 喂 | 注入抓什么 | 引用 |
|---|---|---|---|---|---|
| fourier × assemble | 周期 Laplacian `L·F_k = λ_k F_k`，`λ_k=(2-2cos(2πk/n))/h^2`，`F_k`=DFT 基 | 解析基准 · 1e-12 | 谱 / S-WAVE-MODE | 周期边界 / 编号错 | 新 |
| expm × assemble × ode | 热一步 `u(t+h)=expm(αh·L)u(t)` 对解析热解 | 解析基准 · 1e-10 | 谱 / S-HEAT | Δ 符号错 → 增长 | 新 |
| eigen × ode | `(sI-A)^{-1}` 极点 = `eig(A)`；稳定 ⇔ 实部 < 0 | 解析基准 · 1e-10 | 谱 / ODE 稳定 | 符号约定 → 判反 | 新 |
| assemble × cg × eigen | `K=K^T`（浮点精确）、`λ>0`、CG iters ~ `√κ` | 精确恒等式 + 收敛阶 | 谱+变分 / S-ELEC | 边界破坏对称 → CG 停滞 | 扩展 NOW.md §0.1 阶段 B |
| complex × autodiff × so3 | 全纯 `J=[[a,b],[-b,a]]`，`J^T J=(a^2+b^2)I`（共形无剪切） | 精确恒等式 · 1e-13 | 雅可比-李 / 黑板 | D19 转置错 → CR 不成立 | 新 |
| forms × autodiff | `F*(ω)=J^T·ω` 逐点 | 精确恒等式 · 1e-13 | 雅可比-李 / D19 | 分子 / 分母布局混 | **= NOW.md §2 条目 13** |
| so3 × quat | `ToMatrix(quat.Exp)=expm(Hat(u))`（两条独立路径） | 精确恒等式 · 1e-13 | 雅可比-李 / 旋转黑板 | 半角 / 全角混（θ/2 vs θ） | 新 |
| series × so3 × quat | BCH `log(e^X e^Y)=X+Y+½[X,Y]+…` 截断测阶 | 收敛阶 · 斜率 k+1 | 雅可比-李 / 李群刀 | 交换子符号错 → 阶不对 | **= version.md §1b BCH** |
| forms × cg | 投影后 `∇·v_proj=0`，`v-v_proj=∇φ`（Hodge） | 物理不变量 · 1e-10 | 变分 / S-FLUID | 没去梯度部分 → 散度非零 | **= NOW.md §0.1 阶段 C** |
| prob × autodiff × fourier | `φ^(k)(0)/i^k = E[X^k]`（Dual 求导特征函数） | 精确恒等式 · 1e-12 | 概率 / 矩验证 | 特征函数符号 / 归一化错 | 新 |
| fourier × prob | `φ(t_k)=DFT(pmf)_k`，`t_k=2πk/n`（D20 接缝） | 精确恒等式 · 1e-12 | 概率×傅里叶 | D20 归一化 / 符号错 | 新 |
| taylor × autodiff | 泰勒系数 vs `Dual<Dual>` 逐阶 vs 符号展开三方对拍 | 精确恒等式 · 1e-14 | 逼近 / item 11 | 截断阶数错 | **= NOW.md §2 条目 11** |

> **打勾即证据**：这张表打勾的过程，就是把「三条主线」从叙述变成 V1.0「可讲述」证据链的过程。
> 新增约 7 条接缝判据 + 引用 5 条已有件（NOW.md 条目 13 / 11 / version.md §1b BCH / 阶段 C / 阶段 B），不重复定义。

