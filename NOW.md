# NOW.md — 本期执行单：把 v0.1 闭环跑通

> **读者**：人 + 编码 agent。**本文件是全仓唯一写「本期接下来做什么」的文件**；1–2 个月一版，过期整篇重写。
> **「阶段」= 能力里程碑**（有判据、可打勾、可验收），**不是日历排期**。
> **长期版本 / 候选扩展 / 深浅 → `learning-todo` 仓 `version.md`**；个人能力标尺 → 同仓 `levels.md` §0（软上限）。
> **本文件不重复别处**：判据与场景 → `docs/reference/closure-spec.md`；接口契约 → 各头文件；
> 测试门禁 → `docs/standard/03-test-standard.md`；数值契约 → `01-numerics.md`；实测状态 → `docs/status/progress.md`。

**本期基线（实测 2026-12-14，源码 `df4c8e8`）**：`src/` 34 个头 = ✅ 20 · ◐ 4 · ⬜ 10（`throw("待实现")` 92 处）；
CTest 20 个注册程序 19 通过 / 1 失败（ODE 6 条占位）；`demo/` 缺 13 个专项用例。**树的进度看 §2，设计基线看 [README §目录关系](README.md#目录关系)。**

---

## 0. 先看这张图（看不懂条目就看这里）

### 0.0 目标：v0.1 → V1.0

- **v0.1（本期检查点）**：S1 一维泊松、S2 二维泊松、S3 FFT 滤波三个场景能用库跑通，每个场景能指出**可复用能力、缺口、归属文件、独立验证方法**。只有实际跑通并验证的场景才能标「可演示」。
- **V1.0（面试可用）**：阶段 A–D 汇合 + 三类交付证据（可复用数学库 / 完整仿真案例 / 系统化验证），对照 [岗位职责](docs/career/roles.md) 标明每项证据的适用范围。
- **长期方向**：计算性能优化 + 科学计算；以算法测开、性能测试开发、仿真软件测试为切入点，也考虑匹配的计算开发与应用岗（见 [roles.md](docs/career/roles.md)）。
- **远期（不进本期）**：VR 数学物理科学馆、UE5 桌面原型 —— 只记录在 [设计初衷](docs/design/origin.md#在-vr-里翻阅一座数学物理科学馆) 与 [书柜与观察者](docs/design/ue5-pipeline.md#1-书柜与观察者)，不占本期任务。

### 0.1 阶段（能力里程碑）

| 阶段 | 场景要求 | 完成证据 |
|---|---|---|
| A 拓扑与形式 | 连续侧验证外微分、拉回和积分定理；离散侧用有向网格验证内部抵消 | 连续侧可独立完成；离散侧另列，依赖 B 的网格 |
| B 离散基础 | 泊松从网格、装配、边界、稀疏求解到结果读回 | S1、S2 的独立对照、误差表、边界反例及可复现产物 |
| C 不可压流体 | 压力投影**和时间演化都做**；场位置与边界明确，配对离散梯度与散度，再接对流、黏性扩散和推进 | 投影性质单验；动态案例另验衰减率、网格与时间步无关性（验收条目 16） |
| D 几何基座 | 由度量算曲率，推进测地线 | 平面与球面对照、真空解析量、轨道观测阶与守恒量（验收条目 17） |

**各检查点**：v0.1 见 §0.0；v0.5 = 保留 A 连续侧、B 数值闭环和注入对照（A 离散试验按选做单列）；V1.0 = A–D 汇合 + 三类交付证据。

### 0.1b 用一次变化检验设计

假定一维泊松已经能跑。把零边界换成非零边界时，谁负责给出边界编号，谁负责扣除载荷贡献？从稳态换成热传导时，缺的是质量矩阵、时间推进还是两者的组合？能指出文件、现有契约的边界和一个能抓错的算例，才知道库该怎么扩展。

### 0.2 V1.0 的面试验收（终点判据）

| 面试会问 | 应能展示的材料 |
|---|---|
| 为什么选这个算法 | 问题性质、备选方法、取舍与适用范围 |
| 误差多大、阶对不对 | 分开报告离散误差、求解误差与观测阶 |
| 什么条件下会坏 | 可复现的失败输入、定位过程和恢复证据 |
| 代价是什么 | 同条件下的步数、时间、内存和性能基线 |
| 怎么验证 | 独立真值、故障注入和可重复执行的回归 |

### 0.3 本期要解决的问题

已有的值、代数和微分能力能否组装出可检验的场景？每次卡住，先区分**缺少数学运算、缺少场景组合、缺少独立判据**，避免把三者都变成新接口。

### 0.4 六层（每层一句话）

| 层 | 负责什么 |
|---|---|
| ① 值 | 表示数、矩阵、张量及其形状 |
| ② 稠密代数 | 分解、直接解和独立的小规模参考 |
| ③ 微分 | 方向导数、雅可比和反向传播 |
| ④ 变换与分布 | 频域、卷积、概率和统计 |
| ⑤ 离散化 | 从几何、方程及边界生成离散系统 |
| ⑥ 求解与产物 | 迭代求解、输出与独立读回 |

### 0.5 从值、场和算子看缺口

一个节点上的温度是**值**，同一时刻整个区域的温度分布是**场**，把温度分布映射成扩散项的是**算子**。把场离散为向量后，还要知道每个分量对应哪个自由度、边界如何处理、算子如何作用在这些分量上。

拿到新公式，先辨认它改变了哪一项：改初温通常只动场景，改网格会影响自由度和装配，改时间积分格式才需要看推进算法。只凭公式里多了一个符号，无法判断是否该增加类型。

### 0.6 拿 `-u'' = f` 走一遍

| 动作 | 涉及层 | 改需求时问什么 |
|---|---|---|
| 选网格、编号自由度 | ⑤ | 节点、单元、边界是否都能表示？ |
| 装配刚度与载荷 | ⑤ | 换源项后，现有积分规则还够吗？ |
| 施加边界 | ⑤ | 非零边界是否正确改变内点方程？ |
| 求解 | ②⑥ | 系统满足算法前提吗？小系统能否交叉验证？ |
| 算误差 | 验证 | 测的是节点、单元内部，还是代数方程？ |
| 写出和读回 | ⑥ | 读取者能恢复物理坐标吗？ |

### 0.7 三个自检场景

| 场景 | 用来检验的变化 | 应该能指出的落点 |
|---|---|---|
| S1 一维泊松 | 换非零边界、改变源项、切换直接解与迭代解 | 网格、装配、稀疏乘法、求解器各负责哪一步 |
| S2 二维泊松 | 长宽不等、调整网格密度、读回场数据 | 单元定向与刚度、连续误差、存储轴序分别在哪里处理 |
| S3 FFT 滤波 | 改频率、切换线性与循环卷积、输出频谱 | 变换、补零、频轴及数据交付各归哪里 |

场景可以组合现有能力和独立计算参考值。若求解路径必须现场手写稀疏乘法，就把它记成库缺口。新增一个已知答案的测试用例无需扩展库。三条场景可各自暴露问题；统计推断、Halton、泰勒代数和三维扩展不自动成为 v0.1 的前置。

---

## 1. 当前状态（实测 2026-12-14）

| 类别 | 文件 | 证据 |
|---|---|---|
| ✅ 已实现且专项通过 | `core/` 6 件、`linalg/` 9 件（solve / cholesky / qr / svd / eigen / expm / inverse / operator / so3）、`autodiff/` 3 件（部分）、`quat/`、`tensor`（148 项） | progress.md §0 |
| ◐ 部分实现 | `fourier`（显式实例化仍有标量乘复数、交换只读元素两类编译错误）、`series`（一半，`Reconstruct` 仍 throw）、`ode`（6 入口已实现；demo 仍是 6 条「断言抛异常」的占位判据，故 CTest 失败） | progress.md §0 |
| ⬜ 骨架，头在未验 | `sparse` `cg` `npy` `grid` `assemble` `forms` `taylor` `geom` `special` `prob` | `grep 'logic_error(".*待实现'` 92 处 |
| ❌ 缺 demo | 文件树里 13 个专项用例与 `scripts/quicklook.py`、`demo/apps/poisson1d.cpp` 未建立 | §2.1 标 ★缺 |

**待核的验证缺口**与**场景暴露的契约问题**（sparse 结构校验边界、cg 容差下限、assemble 三维载荷、npy 读回、geom/ode 测地线接口）已登记在 [progress.md](docs/status/progress.md) §3–§4，本文不重复。

---

## 2. 本期执行（纯文件树）

**这一节就是一棵树**：文件是枝，接口是叶，状态标在叶子上。**填它就是改状态**——不写「先做哪个」，顺序由自己定；树长满即本期结束。词汇与符号见 §2.4。状态：✅ 已通过 · ◐ 部分实现 · ⬜ 骨架（头在、全 `throw`） · ❌ 未建；括号里是该文件的公开入口，判据一键跳 [closure-spec](docs/reference/closure-spec.md)。

### 2.1 源码树（`graphics/src/`）

```text
graphics/src/
├── core/                          ① 数据：数、矩阵、张量
│   ├── common.hpp                 ✅  容差常量 / 公共小工具
│   ├── scalar.hpp                 ✅  Scalar 概念 / ScalarTraits / DefaultTol
│   ├── scalar_traits.hpp          ✅  ScalarTraits 前向声明（只一行）
│   ├── complex.hpp                ✅  Complex<T>（自实现，Smith 除法）
│   ├── matrix.hpp                 ✅  Matrix<T> 哑容器
│   └── tensor.hpp                 ✅  Tensor / TensorView（24 入口，148 项）
│
├── linalg/                        ② 稠密代数 · ⑤ 存储 · ⑥ 迭代解
│   ├── solve.hpp                  ✅  LU / Solve / SwapRow / SwapMultipliers
│   ├── cholesky.hpp               ✅  cholesky / cholesky_solve
│   ├── qr.hpp                     ✅  QR_Householder / QR_givens / QR_Shimit
│   ├── svd.hpp                    ✅  svd
│   ├── eigen.hpp                  ✅  eig / eig_symmetric / jacobi_rotation
│   ├── expm.hpp                   ✅  expm / expm_pade
│   ├── inverse.hpp                ✅  Classify / is_* / *_inverse / Inverse
│   ├── operator.hpp               ✅  Dot / Abs2
│   ├── so3.hpp                    ✅  Cross / Hat / Vee
│   ├── sparse.hpp                 ⬜  CSR<T> / FromDense / ToDense / Multiply / NumNonzeros
│   └── cg.hpp                     ⬜  CGResult / CG(apply, b, tol, maxIter)
│
├── autodiff/                      ③ 微分
│   ├── dual.hpp                   ◐  Dual<T> 一阶已实现；Dual<Dual> 二阶入口未加
│   ├── dual_matrix.hpp            ✅  Apply / Derive / LocalDeriv / Jacobian
│   └── grad_graph.hpp             ✅  GradGraph / ComputationGraph / 反向（部分节点未接入）
│
├── math/                          ④ 变换与分布 · ⑤ 离散化 · 阶段 A / D
│   ├── fourier.hpp                ◐  DFT / FFT / IFFT / Frequencies / CircularConvolve /
│   │                              LinearConvolve / NextPowerOfTwo
│   ├── series.hpp                 ◐  FourierCoefficients / Reconstruct
│   ├── special.hpp                ⬜  Erf / Erfc / NormalPdf / NormalCdf / NormalQuantile
│   ├── prob.hpp                   ⬜  GaussianCharacteristicFunction / EmpiricalCharacteristicFunction /
│   │                              CharacteristicFunctionFromPmf / BoxMuller / SampleStatsOf /
│   │                              NormalCI / MonteCarloIntegrate / Coverage
│   ├── ode.hpp                    ◐  EulerStep / RK4Step / Integrate / SymplecticEulerStep /
│   │                              VerletStep / IntegratePhase
│   ├── grid.hpp                   ⬜  Grid1D / Grid2D / Grid3D / DirichletDofs
│   ├── assemble.hpp               ⬜  LaplacianMatrix ×2（3D 另 2）/ AssembleLoad ×2（3D 另 2）/
│   │                              ApplyDirichlet
│   ├── forms.hpp                  ⬜  Form / MakeForm / Binomial / LexIndex / LexUnindex / Wedge /
│   │                              HodgeStar / InteriorProduct / Pullback / ExteriorDerivative
│   ├── taylor.hpp                 ⬜  MakeTaylor / TaylorVariable / 截断加减乘 / Derivative / Evaluate
│   └── geom.hpp                   ⬜  Christoffel / RiemannUp / Ricci / Kretschmann / GeodesicAcceleration
│
├── io/                            ⑥ 末端
│   └── npy.hpp                    ⬜  WriteNpy / WriteMeta
│
└── quat/
    └── quaternion.hpp             ✅  四元数（FromAxisAngle / ToMatrix / Slerp / AngleOf）
```

**状态合计**：✅ 20 文件 · ◐ 4（dual / fourier / series / ode）· ⬜ 10（sparse cg special prob grid assemble forms taylor geom npy）= 34 · `throw("待实现")` 92 处 · ctest 20 注册，19 过 1 败（ode 占位）。

### 2.2 验收树（`graphics/demo/`）

```text
graphics/demo/
├── smoke.cpp                      ◐  EntryTable / GateCount / kEntryCount（现 40 条，入口变化须同步三处）
├── core/                          ✅  matrix · scalar_traits · tensor
├── autodiff/                      ✅  compute_graph · apply · backward · jacobian
├── linalg/                        ✅  solve · inverse · cholesky · eigen · svd · qr · expm · so3 ·
│                                      operator · dual_complex
│   ├── sparse.cpp                 ❌  条目 2
│   └── cg.cpp                     ❌  条目 4
├── math/
│   ├── ode.cpp                    ◐  条目 8（现为 [P] 占位，应从红变绿）
│   └── fourier.cpp series.cpp special.cpp prob.cpp fft_prob.cpp grid.cpp assemble.cpp
│       forms.cpp forms_dec.cpp taylor.cpp geom.cpp      ❌ ×11（条目 6 / 6b / 1 / 3 / 9 / 14 / 11 / 17 / 13）
├── io/npy.cpp                     ❌  条目 5
├── apps/                          附加区，不进 ctest
│   └── poisson1d.cpp              ❌  条目 10（--mode analytic / fem）
└── quat/                          ✅  quaternion
```

### 2.3 外部件

| 文件 | 状态 |
|---|---|
| `graphics/scripts/quicklook.py` | ❌ `.npy + .meta.json` → PNG（Agg 无头，<10 s） |
| `graphics/CMakeLists.txt` | ☆ 加 `src/io`、`demo/io`、新 demo 目标 |
| `graphics/run_tests.sh` · `run_apps.sh` · `scripts/fetch_deps.sh` · `third_party/gtest` | 不动 |

**树长满时**：`src/` 36 个头、`demo/` 33 个 ctest 全绿、92 处占位归零、入口 ≈84；此后与 [README §目录关系](README.md#目录关系) 逐项对照，把实现的版本与设计版本对齐。

---

### 2.4 词汇速查（英语 + 符号；紧凑用）

> 只列本库代码/头文件注释里**反复出现**的词；数学符号按 `docs/standard/01-numerics.md §12` 的写法（Unicode，`^` 上标，字符级禁用见 `01-numerics.md §12`）。

| 英语 / 符号 | 中文 / 读法 | 含义（一句话） |
|---|---|---|
| matrix / tensor / vector | 矩阵 / 张量 / 向量 | 哑容器；运算全是自由函数，不进类 |
| scalar / domain / scalar field | 标量 / 标量域 / 标量场 | 数；可运算的域（实 / 复 / Dual）；每点一个值的场 |
| dense / sparse / CSR | 稠密 / 稀疏 / 压缩稀疏行 | 存法；CSR = `rowPtr` `colIdx` `values` 三个数组 |
| LU / QR / Cholesky / SVD / eig | 分解名 | LU 消元、QR 正交化、Cholesky 正定、SVD 奇异值、eig 特征 |
| Householder / Givens / Gram–Schmidt | 三种 QR 路径 | 反射 / 旋转 / 正交化 |
| tolerance `tol` · residual `r` | 容差 · 残差 | 判停阈值 · `‖Ax−b‖` |
| Jacobian `J`, `dg` / gradient `∇` / Hessian `H` | 雅可比 / 梯度 / 黑塞 | 偏导矩阵 `J_ij = ∂y_i/∂x_j`；`∇` 梯度；`H` 二阶偏导 |
| Dual / Complex | 对偶数 / 复数 | `Dual(v, d)` = `v + d·ε`，`ε^2 = 0` → 值+一阶导 |
| forward / backward / adjoint `x̄` | 前向 / 反向 / 伴随 | 自动微分两方向；伴随 = `∂L/∂x` |
| topo order / ComputationGraph | 拓扑序 / 计算图 | 调度顺序；输入图 + 前向/反向 |
| basis `φ_i` / dual basis `ψ^j` / coefficient `U_i` | 基 / 对偶基 / 系数 | 函数基、对偶余基 (`B J = I`)、展开系数 |
| `g_ij`, `g` · `J` · `Γ^k_ij` | 度量 · 切基 · 联络系数 | 内积矩阵 `g = J^T J`；切基按列拼成 `J`；Christoffel |
| `R^ρ_{σμν}` · `R_μν` · `R` · Kretschmann | 黎曼 · 里奇 · 标量曲率 · 克氏标量 | 曲率张量各级缩并；`R_μν=0` 真空；Kretschmann 是其平方量 |
| `ω` · `dω` · `∧` · `*` · `∂M` | 形式 · 外微分 · 楔积 · Hodge 星 · 边界 | 微分形式体系；`d^2=0`；`*` 对合；Stokes `∫∂M ω = ∫M dω` |
| `∂_t` · `u_t` · `∇·u` · `∇×u` | 偏导 · 对时间导 · 散度 · 旋度 | `∇·u` 散度；`∇×u` 旋度 |
| `h` · `Δt` · `u_h` · `U_h` | 步长 · 时间步 · 离散解 · 离散空间 | `h` 网格/积分步长；`U_h` 有限维空间里的解 |
| `K` · `M` · `b` / `F` | 刚度 · 质量 · 右端 | `K_ij=∫∇φ_i·∇φ_j`；`M_ij=∫φ_iφ_j`；`b_i=∫fφ_i` |
| `ℓ_i` · `DOF Map` · `Dirichlet` | 自由度泛函 · 映射 · 狄利克雷 | `ℓ_i(u)` 取某个自由度；局部→全局；边界固定值 |
| `ODE` / `PDE` / `IVP` / `BVP` | 常/偏微分方程 · 初/边值问题 | 时间推进 / 空间离散 + 时间 |
| `Euler` · `RK4` · `Verlet` · `Symplectic` | 积分器 | 阶：Euler 1 · RK4 4 · Verlet 2 · Symplectic Euler 1（保辛） |
| `FFT` · `DFT` · `Nyquist` · Gibbs | 快速/离散傅里叶 · 奈奎斯特 · 吉布斯 | 变换；频轴上界；方波截断过冲 ≈ 1.0895 |
| `CG` · `SPD` · `preconditioner` | 共轭梯度 · 对称正定 · 预条件 | 迭代法；前提；`M^{-1}A` 加速 |
| `A u = b` · `A^T` · `A^H` · `A^†` | 线性系统 · 转置 · 共轭转置 · 伪逆 | 转置/共轭转置是不同运算；伪逆 |
| `‖·‖_2` · `‖·‖_F` · `⟨·,·⟩` · `ε` · `κ(A)` | 2-范数 · Frobenius 范数 · 内积 · 机器 epsilon · 条件数 | 范数两种口径分开；`⟨a,b⟩` 内积；`κ(A)` 条件数 |
| `e_i` · `δ_ij` · `O(h^p)` | 单位基向量 · 克罗内克 δ · 阶 | 标准基；`δ`=1 当 `i=j` 否则 0；大 O |
| `^T` `^H` | 转置约定 | 文档一律写 `x^2` 形式，不用字符级上标 |
| `simulation` · `scenario` · `closure` | 仿真 · 场景 · 闭环 | 完整问题 / 验收用例 / 端到端可复现 |
| `reproducibility` · `injection` · `baseline` | 可复现 · 注入 · 基线 | 同输入可重跑 / 故意注入故障对拍 / 对照基准 |

## 3. 本期不做（明确挂起）

| 不做 | 理由 |
|---|---|
| 非结构网格 / 自适应 / 高阶单元（P2） | 结构化 P1 足以描述 S1、S2；非结构要半边/邻接结构，是另一个项目 |
| 预条件 CG / GMRES / BiCGStab | 等 1D/2D 泊松闭环先跑通；届时 `LinearOperator` 才该出现（候选 → `version.md` §1b.2） |
| Neumann / Robin / 周期边界 | 本期 S1、S2 限 Dirichlet。C 的压力边界和周期动态案例另定，不能沿用这项限制 |
| 通用 Gauss–Legendre 求积器 / 非多项式载荷 | S1、S2 限定多项式载荷。三维 Q1 单元内部使用固定求积规则可以独立验证，不要求通用求积器 |
| 渲染（BRDF/路径追踪/BVH）、几何（NURBS/半边） | 本期不做；**实时渲染属兴趣线 V2.0**（转正待办 → `version.md` §2），几何处理另一赛道 |
| GR 完整场景（进动 / 场方程演化） | 不在 V1.0。只做 `geom` 基座（曲率 / 测地线接口 + 解析判据）；完整场景属兴趣线（`version.md` §2） |
| `einsum` 薄层 | 无消费者 |
| 工程就绪清单的集中补齐 | 触发 = `v0.1` 可演示落地；此前只登记、不开工 |
| MCMC / 重要性采样 / 核密度 / 假设检验全家桶 / 完整准蒙特卡洛 | 基础统计推断（条目 6b）+ 最小 Halton（条目 15，2026-11-17 已定）已纳入；其余无消费者，且属另一个领域 |
| Thomas 三对角直接解 | 头文件已标「无判据，等 S1 需要再加」；若要，另立判据 |
| UE5 / VR 原型 | 远期（[设计初衷](docs/design/origin.md)），不进本期任务 |
| DOF Map / 隐式函数节点 / 无限项函数封装 的独立类型文件 | 消费者未出现；概念已在[设计通论](docs/design/README.md) §03–04 说明，本期**不建头文件**，按「未定与候选」处理 |

---

## 4. 读进度

[实测状态](docs/status/progress.md) 按能力标明已验证范围和阻塞。**测试程序通过、场景可复现、具备交付证据**三个结论分别判断。交付证据要求见 [readiness](docs/status/readiness.md)。

---

## 5. 「做完」的判据模板（每个交付物都套）

> **条件 + 数字 + 失败模式**，三件缺一不算完。来源：`docs/career/roles.md` §0.2。

- **条件**：机器、编译器与优化级、规模、容差、基线是什么
- **数字**：误差 / 收敛阶 / 迭代数 / 加速比，要能和基线对照
- **失败模式**：什么输入会让它错、错成什么样、你怎么知道的

例如比较预条件前后的 CG：同一矩阵、同一右端、同一真实残差目标下记录步数与总耗时，计入预处理代价。若迭代次数减少而总耗时增加，两项都要报告。

---

## 6. 并行线（不占主线）

### 6.1 测试与验证

按 [追溯规则](docs/standard/05-traceability.md) 检查实例化、独立真值和注入对照。具体覆盖缺口看 [实测记录](docs/status/progress.md)。

### 6.2 微基准仓（`learning/learning-benchmark/`）

独立仓负责微基准和性能归因，具体任务与环境见该仓 `docs/bench-plan.md`。主工程只引用能重跑、能解释测试条件的性能结论。

两条已定案结论（勿再排查）：硬件 PMU 不可用 ⇒ 归因只走**唯一变量对照**；
不绑核 ⇒ `bind.kind` 恒 `none`，多线程数据 `reliable=false` + `caveats` 必填，
**多线程加速比不许写进简历**。

### 6.3 C++ Raft（`learning-408/raft/craft/`）

独立仓，见该仓 `README.md` 与 `docs/raft-core.md`。与 graphics 无代码依赖；不占本期主线。
