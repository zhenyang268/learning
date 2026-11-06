# NOW.md — 近期要做什么（唯一滚动文件）

> **本文件是全仓唯一写「接下来」的文件。**
> **规则**：过期就**整篇重写**，不追加、不归档、不留历史。历史只进 `docs/logs/<YYYY-MM>.md`。
> **不写月份、不写长期目标、不写"阶段 N"** —— 条目编号只是标识，不代表先后。
>
> **本文件不重复别处的规范**：判据方法论 → `docs/standard/04-test-writing.md` §4；
> 数值契约（D7/D12/D19/D20）→ `docs/standard/01-numerics.md`；测试门禁 G1–G8 → `03-test-standard.md`。
> 这里只写**做什么、什么算做完、不做什么、前置是谁**。

**本期起点**：2026-11-02（第六次重写）。
**本版的变化**：不再是一串互不相干的条目，而是**一张闭环图 + 缺口清单**。
条目数多于 1–3 周的量 —— 按「做完一件划掉一件」推进，整版过期就按新缺口重写。

---

## 0. 先看这张图（看不懂条目就看这里）

### 0.1 一句话诊断

**库的两端是齐的，中间是空的。**
公式端有 `autodiff`，值端有 `Matrix` / `linalg`；但**中间没有"离散化"**（连续方程怎么变成线性方程组），
**末端没有"落盘"**（算完的东西怎么变成可检查的产物）。所以现在能做的只有"一次性求值 + 打印数字"。

### 0.2 六层（每层一句话）

| 层 | 干什么（白话） | 现在有什么 | 缺什么 |
|---|---|---|---|
| ① 值 | 存**一点**的数据：数、向量、矩阵、张量 | `core/`（`Matrix`、`Complex`、`ScalarTraits`；`Tensor` 仍是框架） | `Tensor` 实现 |
| ② 稠密代数 | 解方程、分解、特征值、指数 | `linalg/` 齐全（LU / QR / SVD / eigen / cholesky / expm / inverse） | — |
| ③ 微分 | 一个方向上的导数、雅可比、反向图 | `autodiff/` 齐全（`Dual`、`Jacobian`、`grad_graph`） | — |
| ④ 变换与分布 | FFT / 卷积 / 特征函数 / 采样 | `math/` 下 `fourier`、`series`、`special`、`prob` **只有骨架（全 throw）** | 填实现 + ctest |
| ⑤ **离散化** | 把连续的方程变成 `A u = b`：网格、自由度编号、装配、边界 | **完全没有** | `grid.hpp` + `sparse.hpp`(CSR) + `assemble.hpp` |
| ⑥ 求解与产物 | 迭代解、写成文件 | 直接解有（LU/Cholesky）；输出只有**契约**没有代码 | `cg.hpp` + `io/npy.hpp` |

### 0.3 三个词，解释为什么会有割裂感

- **值**：一点上的对象（$x\in R^n$、一个矩阵、一个形式）。→ `Matrix` / `Form`
- **函数 / 场**：随点变化的东西（$u(x)$、$f(t,y)$、温度场）。→ 库里只有 lambda / `std::function`，**没有类型**
- **算子**：作用于函数的东西（$d$、$-\Delta$、$A^{-1}$）。→ 库里**没有类型**，只能"调用一次拿一个值"

所以数学上"$-\Delta u = f$"是一个**算子方程**，库里必然退化成"在离散点上解一个矩阵方程"。
这不是缺陷，是数值库的定义：**库在求值，不在描述**。缺的那一层就叫 ⑤。

### 0.4 拿 `-u'' = f` 走一遍（六层各在哪）

| 步 | 数学 | 对应层 | 现在能做吗 |
|---|---|---|---|
| 1 | 选网格、把 $u$ 换成 $N$ 个未知数 $u_h$ | ⑤ | **不能** |
| 2 | 装配刚度矩阵 $A$ 与载荷 $b$ | ⑤ | **不能** |
| 3 | 处理边界（Dirichlet） | ⑤ | **不能** |
| 4 | 解 $A u_h = b$ | ②⑥（CG 缺） | 直接解能，迭代解不能 |
| 5 | 与解析解比、算收敛阶 | 用例 | 能（`Matrix` 够） |
| 6 | 写成 `.npy` 给 numpy 看 | ⑥ | **不能** |

做完 ⑤⑥，这条链才闭合。**①–④ 再全，也走不到第 6 步。**

### 0.5 三个自检场景（三个都走通 = 闭环完成）

| 场景 | 只准调库，验什么 |
|---|---|
| **S1 1D 泊松** $-u''=2$，Dirichlet 0 | `grid` → `assemble` → `cg` → 解析解 $u=x(1-x)$；**节点值精确到机器精度**（1D P1 的经典性质），L2 误差阶 2（$h$ 减半降 4 倍） |
| **S2 2D 泊松** $-\Delta u=f$，Dirichlet 0 | 解析解 $u=x(1-x)y(1-y)$、$f=2y(1-y)+2x(1-x)$；L2 误差阶 2（2D 节点**不**精确，别拿 S1 的判据套） |
| **S3 FFT 滤波** | `fourier` 正逆 + 卷积 → `.npy`；numpy 读回逐点对拍 |

判据：**任何一个场景里出现"用例自己手写三对角/稀疏乘法"**，就说明那一层还没齐。

> 这三个场景在 `demo/apps/` 里还有一个**手动版**（写 `.npy` + 画 PNG），见第 10 条 ——
> 那条支线不进 ctest，只服务"改一行 → 看见图"的日常回路。

---

## 1. 闭环缺口（本版主体，六件）

`W` 对应（真源在 `docs/reference/capability-coverage.md` §2）：`grid`/`assemble` → `W5a`；
`sparse`/`cg` → `W5b`；第 6 条 → `W3`/`W4`；`npy` 属输出契约（`ue5-pipeline`），不占 `W`。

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

---

## 2. 不在闭环上，但仍在本期（三件 + 一条支线）

### 7. 张量 `Tensor` / `TensorView` 实现

**位置**：① 层。**不在闭环上**（1D/2D 泊松用 `Matrix` 就够），但它是 `W1` 的目标、`IF-C2` 的载体。

- **做什么**：`graphics/src/core/tensor.hpp`（框架：`throw` 语句 35 处）按
  ① 几何工具 → ② 构造与索引 → ③ 视图 → ④ 深拷贝 → ⑤ 逐元素 落地；
  `demo/core/tensor.cpp` 的 `[P1]`–`[P24]` 占位判据逐条换真判据（规格写在同一文件末尾「升级路径」）。
- **算做完**：ctest `tensor` 真判据全绿、`[G]` 契约段打开、从零构建 0 告警、两条注入对照做过。
- **开工前必须定三个待定**（不定就返工）：
  1. `strides_` 单一真源：(a) 不存、每次现算；(b) 存但只有一条写入路径。
  2. 广播：(a) 显式 `BroadcastTo`（stride=0 只读视图）；(b) 进 `operator+`。
  3. `shape_`/`strides_` 是否"内联容量 4 + 溢出才堆"。
- **不做**：收缩 / 乘法 / einsum 进类（都是自由函数）；编译期 rank；并发 / COW / 表达式模板。
- **前置**：无。设计口径真源 = `tensor.hpp` 头注释 + `docs/standard/02-redlines.md` §0。

### 8. `math/ode.hpp` —— Euler / RK4 / Verlet·辛欧拉

**位置**：③ 层的"时间方向"。**不在闭环上**（泊松是稳态问题），但它是 `E-ODE-3` 与保结构判据的出口。

- **做什么**：状态用 `Matrix<T>` 列向量（D19）；`f` 签名 `Matrix<T> f(real_t, const Matrix<T>&)`；
  三入口 `Euler`（一阶对照）/ `RK4`（主力）/ `Verlet`·辛欧拉（保结构）。
- **算做完**：收敛阶测出来（`h` 减半 RK4 误差降约 16 倍、Verlet 约 4 倍）；
  与解析解逐点对拍（谐振子 `y'' = -y`；原 Python 对拍源已移除，自建参考实现）；
  保结构判据：辛格式能量**有界振荡** vs 非辛**单调漂移**，两条曲线同图。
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
  5. Green / 散度 / Stokes 三条数值判据：三次多项式 + 张量积 Simpson（精确），两边 `<= 1e-13`。
- **不做**：流形/图册/坐标卡（只在 `R^n` 单个坐标卡上）、de Rham 上同调、DEC（要网格）、
  通用求积器、非欧度量下的 Hodge。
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

## 3. 本期不做（明确挂起）

| 不做 | 理由 |
|---|---|
| 非结构网格 / 自适应 / 高阶单元（P2） | 结构化 P1 已能喂 `S1` `S2`；非结构要半边/邻接结构，是另一个项目 |
| 预条件 CG / GMRES / BiCGStab | 等 1D/2D 泊松闭环先跑通；届时 `LinearOperator` 才该出现 |
| Neumann / Robin / 周期边界 | 自然边界要改 `b` 与装配接口，本轮只做 Dirichlet |
| Gauss–Legendre 求积 / 非多项式载荷 | P1 刚度是解析式；载荷只吃**多项式 `f`（次数 <= 2）**，用三角形单项式闭式积分精确算。非多项式 `f` 要真求积器 = 不做 |
| 渲染（BRDF/路径追踪/BVH）、几何（NURBS/半边） | 属其它赛道 |
| GR 计算、G 系 C++ 化 | 边界已定：只做固定背景度规，不解场方程 |
| `einsum` 薄层 | 无消费者 |
| 工程规范 / 能力缺口补齐（11 条） | 触发 = 第一版可演示产物落地；此前只登记、不开工 |

---

## 4. 下一期候选（无序，按需挑，不承诺）

| 候选 | 触发条件 | 一次投入喂几条线 |
|---|---|---|
| 预条件 CG（Jacobi/ILU）+ `LinearOperator` | 泊松闭环跑通且迭代数成为瓶颈 | CAE + HPC |
| 2D 热方程时间推进（隐式一步） | `S1` `S2` 通过 | `E-PDE-1` + `S-HEAT` |
| 变系数 / 各向异性扩散 | 需要非均匀介质 | CAE |
| 球谐 `math/sh.hpp`（`W6`） | 要接光照 / 方向基 | 图形 |
| 流形上的微分 `math/geom.hpp`（`W7`） | 有曲面消费者 | 几何 |
| 微基准仓 M2（变体铺开） | 该仓 G1 闸门过后 | HPC 求职主线 |
| 李群刀 4–6（exp 非单射 / SU(2) 双覆盖 / BCH 测阶） | 纯线代，成本最低 | 只在基线里 |

---

## 5. 待你确认（我查得到、但不能替你决定）

1. **岗位抽样**：取 20 个真实 JD，只记三列 ——「学历要求 / 是否明写稀疏·预条件·MPI·GMRES·BRDF·BVH / 是否要求专业对口」。市场事实，agent 判断替代不了。
2. **`Tensor` 三个待定**：`strides_` 单一真源 / 广播是否进 `operator+` / 内联容量 4 —— 见第 7 条。不结清不开工。

---

## 6. 「做完」的判据模板（每个交付物都套）

> **条件 + 数字 + 失败模式**，三件缺一不算完。来源：`docs/reference/eng-competency.md` §0.2。

- **条件**：机器、编译器与优化级、规模、容差、基线是什么
- **数字**：误差 / 收敛阶 / 迭代数 / 加速比，要能和基线对照
- **失败模式**：什么输入会让它错、错成什么样、你怎么知道的

反例：「CG 快 3.2×」→ 噪音。
正例：「N=10^5、float64、-O3、容差 1e-8，对比 Jacobi 预条件，迭代数 812 → 96，预条件耗时占比 7%」。

---

## 7. 并行线（不占主线）

### 7.1 测试框架迁移（已完成，2026-10-30）

依赖脚本 `graphics/scripts/fetch_deps.sh`、gtest 接线、`./graphics/run_tests.sh --coverage`。
**17 个 ctest 里 16 个已是 gtest**；唯一 legacy 是 `core/tensor` —— 迁移与实现合并做，
24 条 `[P]` 是「断言仍 throw」的占位，先迁再实现等于写两遍。

已知契约缺口（要不要补由你定，已登记 `05-traceability.md` §4.3）：
`expm_pade` 的非方阵/空矩阵、`inverse` 的近奇异、`eigen` 的守卫与迭代上限、`svd` 的内部错误、
`jacobian` 3 参数版的两个守卫、`grad_graph` 的 `Cos`/`Log` 局部导数分支。

### 7.2 微基准仓（`learning/learning-benchmark/`）

> 该仓**就在父仓内**，独立 git 仓、父仓不跟踪。真源 = 该仓 `docs/bench-plan.md` + `bench-workflow.md`。
> 本文件只记「它在哪、卡在哪」。

下一步：M1 的 **T1.1–T1.6**（WSL2 `192.168.50.15 -p 2222`）：`harness/env` · `harness/timing` ·
`cases/gemm_ref_f64` + `tolerance` · `cases/gemm_generic` · `harness/main` · `tests/meta_schema`。
**前置阻塞已全部清除。**

两条已定案结论（勿再排查）：硬件 PMU 不可用 ⇒ 归因只走**唯一变量对照**；
不绑核 ⇒ `bind.kind` 恒 `none`，多线程数据 `reliable=false` + `caveats` 必填，
**多线程加速比不许写进简历**。
