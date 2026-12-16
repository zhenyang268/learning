# learning · graphics 数学库与仿真验证

`graphics/` 是主工程。用泊松、频谱分析、流体和几何场景发现数学库缺少的能力。交付物包括 **C++ 数学库、能复现的仿真案例、能识别错误的验证体系**。

| 想做什么 | 从这里进入 |
|---|---|
| 区分计划和已验证的功能 | [本期目标](NOW.md) · [实测结果与阻塞](docs/status/progress.md) |
| 理解库的设计哲学与取舍（完整版大 README） | [数学库设计通论](docs/design/README.md) · [设计初衷](#设计初衷) |
| 看四个算例的中间量与调用关系 | [计算案例](docs/design/scenarios.md) |
| 选算法或接入新公式 | [方法选择](docs/reference/method-selection.md) · [按场景定位](docs/reference/math-to-code.md#6-从场景定位文件) · [头文件目录](#目录关系) |
| 写代码、测试或排查失败 | [开发手册](docs/standard/README.md) · [运行与排障](docs/standard/04-test-writing.md) · [贡献流程](CONTRIBUTING.md) |
| 判断成果能支持哪些岗位要求 | [岗位与工程证据](docs/career/roles.md) · [交付条件](docs/status/readiness.md) · [面试追问](docs/career/interview.md) |
| 找数学与工程的软上限、长期规划和其他项目 | [仓库职责](#仓库职责) · [主仓文档索引](docs/INDEX.md) |

## 设计初衷

### 在 VR 里翻阅一座数学物理科学馆

最初的愿望是做一款自己愿意反复回去玩的 VR 游戏。把一生学过的数学和物理收藏在一座馆里，每次回来，既能重做当年困住自己的实验，也能带着新学的东西往下追问。

**翻阅**意味着可以跳读、并排看、进入其中，再回到原处。比如我从书柜里抽出一层正弦波，看到合成曲线少了几道起伏。一根热棒冷却时，温度曲线为什么也会先丢掉这些细节？我把抽屉推回去，把完整曲线带到热传导展柜，作为初始温度分布，看刚才那一层怎样随时间变化。

**值得收藏的内容是一个能重做的问题。** 一种候选设计是给实验夹上书签，留下一次猜错的预测、当时的参数、模型版本和观察位置，以及能推翻猜测的对照。初次来访的人只需看懂眼前能动什么，想深究时再展开公式、算法、误差和验证依据。两种读法共用同一份实验。

**也可以只为看一场奇观而来。** 书签还可以收藏一个瞬间，比如从月面看地球遮住太阳。玩家合上书柜，封面就停在自己选的那一刻。再次进入，可以留在原地看完，也可以换个位置追究它是怎样发生的。

馆里可以同时有科学实验和大胆的幻想。具体画风交给资产制作，创作时保留一个选择给作者——这个世界里，玩家亲手做的哪件事，能让眼前的景象发生意想不到却可以重现的变化？例如把柜外的一次触碰，变成[缸内横贯星空的波纹](docs/design/ue5-pipeline.md#17-地月鱼缸与星空涟漪)。

**这座馆可以怎样逛**。数学馆收藏函数和几何，自然馆收藏海洋与风暴，天文馆收藏星系，时空馆探索不同观察者的世界。[幻想馆](docs/design/ue5-pipeline.md#18-幻想馆的候选世界)允许自定义规则。个人收藏室陈列自己留下的瞬间，实验室保留尚未想明白的世界。它们可以共用同一个鱼缸，例如从数学馆拆开一座建筑的频率分量，再到幻想馆里看穹顶随之改变。

判断一个展品有没有讲清楚，可以换一组没见过的条件，看看玩家能否预判变化、设计对照，并说出原来的解释在哪些条件下会失效。自由探索时允许直接动手，猜想和复盘都可以跳过。具体例子见[书柜与观察者](docs/design/ue5-pipeline.md#1-书柜与观察者)。

**为什么值得做成 VR**。拿掉头显以后，哪些问题会变得更难理解？观察空间方向、用双手拆开叠层、从物体内部辨认参照物，都值得尝试。读误差表、对照公式可以留在平面上。[Parong 与 Mayer 的生物课实验](https://doi.org/10.1037/edu0000241)中，兴趣和测验成绩并未同步提高，分段并自行总结的 VR 组比连续观看组测验成绩更好。科学馆的教学效果仍需用展品自己的问题来检验。

### 数学库承担的工作

**矩阵、张量、网格用来承重（存储），float / double / complex / dual 负责数据的数学辨识，剩下的算法是一点点填补数学书到计算机之间的空白。**

真实场景决定接口。遇到一个新问题，要能指出缺哪种数学能力、在哪个文件扩展、如何独立验证。主仓的交付分为三部分。

| 部分 | 作用 |
|---|---|
| 可复用的数学库 | 存什么、怎么表达、用什么算 |
| 完整可复现的仿真案例 | 把能力组合起来走通一条链路 |
| 系统化的数值验证体系 | 说明凭什么相信算对了 |

工程协作边界：实现代码由用户完成；agent 负责设计拆解、数学契约、验收依据、代码审查和文档。除非当次明确要求，不代写实现。

---

---

## 读法

**按任务打开文档，不必按目录通读。** 顺序是：先「是什么」（design / reference），再「怎么做」（standard），最后「到哪了」（NOW / progress）。只在任务需要时才打开对应那份，其余不碰。

| 你要做什么 | 走这条 |
|---|---|
| 拿到一个新公式，该进哪个文件 | [场景定位](docs/reference/math-to-code.md#6-从场景定位文件) → [头文件目录](#目录关系) → 文件头契约 |
| 理解库为什么拆成这样 | [设计通论](docs/design/README.md) · [设计初衷](#设计初衷) |
| 看算例的中间量与调用关系 | [计算案例](docs/design/scenarios.md) |
| 定实现能不能改、选哪种算法 | [方法选择](docs/reference/method-selection.md) → [架构红线](docs/standard/02-redlines.md) §0 |
| 写一个场景的验收 | [场景验收](docs/reference/closure-spec.md) 条目 N |
| 写/改测试，怀疑漏检 | [开发手册](docs/standard/README.md) · [03 测试标准](docs/standard/03-test-standard.md) → [04 排障](docs/standard/04-test-writing.md) §5.4 → [05 追溯](docs/standard/05-traceability.md) |
| 现在做什么、做到哪 | [本期目标](NOW.md) → [实测结果](docs/status/progress.md) |
| 判断成果能不能支持岗位 | [岗位证据](docs/career/roles.md) → [面试追问](docs/career/interview.md) |
| 结果怎么交给别人（.npy / UE5 / viz） | [结果交换](docs/design/ue5-pipeline.md) · [交付条件](docs/status/readiness.md) |
| 构建、编译、git 出事 | [排障](docs/standard/04-test-writing.md) · [环境与 Git](docs/runbook/env-git.md) · [协作规约](AGENTS.md) §二 |

**冲突时谁说了算**：红线 > 数值契约 > 测试标准 > 格式与登记 > 状态台账 > 日志（口诀：红线说「不许」，契约说「必须」，标准说「够不够」，格式说「怎么写」，台账说「到哪了」）。

**同一条事实只有一个家**；某个事实的真源具体在哪，查[文档索引 §4](docs/INDEX.md)；文档的维护职责与触发条件见[文档索引 §1](docs/INDEX.md)。维护文档时，增删改名要同步更新本节的入口名。

## 快速开始

```bash
./graphics/scripts/fetch_deps.sh  # 首次准备 GoogleTest 和覆盖率工具
uv sync                 # Python 依赖
./graphics/run_tests.sh # C++ 构建 + ctest 一键（-d 明细 / -c 从零 / -w 全告警）
```

> **完整命令表在 `AGENTS.md` §二**（含 `cmake` 分步、覆盖率、脚本）—— 本文不重复。

> **笔记编译不在本仓**：`notebook/` 是独立仓，LaTeX 引擎坑（必须 `-pdfxe`）见该仓文档。

> **六个独立仓（`learning-todo/`、`learning-viz/`、`learning-web/`、`learning-408/`、`notebook/`、`learning-benchmark/`）
> 不在本仓跟踪范围内**（无 `.gitmodules`、无 gitlink），新 clone 或 `git worktree` 里都不会出现。
> 绝对路径通常是 `~/develop/learning/<仓名>/`，**必须按绝对路径访问，改动在各自仓内提交**。
> `notebook/` 是单一仓：`math/` `kaoyan/` `projects/` 共用一个 `.git`。

---

## 仓库职责

| 仓库 | 职责 |
|---|---|
| [`learning`](https://github.com/zhenyang268/learning) | 主仓（镜像 `git@gitee.com:we_we_we/learning.git`）。维护 `graphics`、验收依据和工程状态 |
| [`learning-todo`](https://github.com/zhenyang268/learning-todo) | 跨仓规划、版本取舍与学习日志 |
| [`learning-viz`](https://github.com/zhenyang268/learning-viz) | 消费数组与元数据，做几何处理和资产导出 |
| [`learning-web`](https://github.com/zhenyang268/learning-web) | 学习内容及阅读、交互演示，独立于计算管线 |
| `learning-408` | 计算机基础实践 |
| `learning-benchmark` | 微基准和性能归因 |
| `notebook` | 历史笔记、学习方法及题库 |

## 项目设计

**两条线，互不依赖**（2026-11-02 起；依据 `docs/standard/02-redlines.md` §0.1 A1–A9）：

```
计算线  graphics (C++ header-only)
          ├─ 离线档: .npy + meta.json ──▶ viz (vtk) ──▶ glTF / .vtp ──▶ UE5 / ParaView
          └─ 实时档: UE Plugin 直接 #include（无文件、无中间层）

展示线  web ── 笔记展示（与计算链路无关）
```

- **`graphics` 只产原始数据**（A4）：`.npy` + `meta.json`，不产任何几何格式；
- **几何算子全在 `viz`**（A5），vtk 只准出现在这里（A6）；
- **计算链不做 IPC / 服务端 / Web**（A3）：结果的 3D 展示归 UE5；
- **交付不构建 `.so`、不做 Python 绑定**（A2）：`graphics` 是 header-only，UE 直接 include；
  **测试侧**可选 pybind11 进程内对拍（精度 / 性能），不进交付产物、不进 `src/`。

**原则**：单一实现、不重复实现（Python 只在测试层允许朴素对拍）；
时间轴 = 渲染层、物理参数 = 计算层；每功能一份数据契约 + version。

---

## 目录关系

按**数学职责**定位。下面是**完成版（100%）的文件树**：目录与文件职责的完整清单，取代散落在头文件里的入口说明。它是 `NOW.md §2` 这棵树长满后要对照的基准——**实时状态看 [NOW §2](NOW.md#2-本期执行纯文件树)，能否用于计算以 [实测状态](docs/status/progress.md) 为准**。

```text
graphics/
├── CMakeLists.txt                 构建入口（gtest、demo 目标、IO 模块）
├── deps.manifest                  依赖版本清单
├── run_tests.sh · run_apps.sh     一键测试 / 附加区演示
│
├── scripts/
│   ├── fetch_deps.sh              依赖预下载（gtest + gcovr）
│   └── quicklook.py               .npy + .meta.json → PNG 预览
│
├── src/
│   ├── core/                      ① 数据：数、矩阵、张量
│   │   ├── common.hpp             容差常量 / 公共小工具
│   │   ├── scalar.hpp             Scalar 概念、ScalarTraits、默认容差
│   │   ├── scalar_traits.hpp      ScalarTraits 前向声明（只一行）
│   │   ├── complex.hpp            复数（自实现，Smith 除法）
│   │   ├── matrix.hpp             矩阵哑容器
│   │   └── tensor.hpp             张量 / 张量视图
│   │
│   ├── linalg/                    ② 稠密代数 · ⑤ 存储 · ⑥ 迭代解
│   │   ├── solve.hpp              LU 分解与线性求解
│   │   ├── cholesky.hpp           正定 Cholesky 分解与求解
│   │   ├── qr.hpp                 QR 分解（Householder / Givens / Gram–Schmidt）
│   │   ├── svd.hpp                奇异值分解
│   │   ├── eigen.hpp              对称 / Hermitian 特征分解
│   │   ├── expm.hpp               矩阵指数（Taylor / Padé）
│   │   ├── inverse.hpp            结构判别与按结构求逆
│   │   ├── operator.hpp           内积 / 范数基础
│   │   ├── so3.hpp                so(3) 旋转代数
│   │   ├── sparse.hpp             稀疏存储与矩阵乘向量
│   │   └── cg.hpp                 共轭梯度迭代
│   │
│   ├── autodiff/                  ③ 微分
│   │   ├── dual.hpp               对偶数（值 + 一阶导；二阶入口待加）
│   │   ├── dual_matrix.hpp        矩阵微分与雅可比
│   │   └── grad_graph.hpp         计算图、反向传播
│   │
│   ├── math/                      ④ 变换与分布 · ⑤ 离散化 · 阶段 A / D
│   │   ├── fourier.hpp            DFT / FFT / 卷积 / 频轴
│   │   ├── series.hpp             傅里叶级数系数与重构
│   │   ├── special.hpp            特殊函数（erf、正态分布）
│   │   ├── prob.hpp               特征函数、抽样、统计推断
│   │   ├── ode.hpp                常微分方程积分器（Euler / RK4 / Verlet）
│   │   ├── grid.hpp               结构化网格（1D / 2D / 3D）
│   │   ├── assemble.hpp           有限元装配（拉普拉斯 / 载荷 / 边界）
│   │   ├── forms.hpp              微分形式、外微分、拉回、Hodge 星
│   │   ├── taylor.hpp             多元截断泰勒代数
│   │   └── geom.hpp               曲率与测地线（Christoffel / Riemann / Ricci）
│   │
│   ├── io/                        ⑥ 末端
│   │   └── npy.hpp                .npy 与元数据写出
│   │
│   └── quat/
│       └── quaternion.hpp         四元数（旋转、插值）
│
├── demo/                          一 src 头 ↔ 一个 ctest 用例
│   ├── smoke.cpp                  入口实例化闸门
│   ├── core/                      matrix · scalar_traits · tensor
│   ├── autodiff/                  compute_graph · apply · backward · jacobian
│   ├── linalg/                    solve · inverse · cholesky · eigen · svd · qr · expm · so3 ·
│   │                              operator · dual_complex · sparse · cg
│   ├── math/                      ode · fourier · series · special · prob · fft_prob · grid ·
│   │                              assemble · forms · forms_dec · taylor · geom
│   ├── io/                        npy
│   ├── apps/                      附加区，不进 ctest（现 string_modes；待加 poisson1d）
│   └── quat/                      quaternion
│
├── test/erf_taylor.cpp            独立实验（不进 ctest）
└── third_party/gtest              依赖（fetch_deps.sh 校验）
```

**职责速查**（按数学意义分组，非目录顺序）：

| 需要扩展的能力 | 文件 |
|---|---|
| 通用数值约定、标量域、实复分流 | [`core/common.hpp`](graphics/src/core/common.hpp) · [`core/scalar.hpp`](graphics/src/core/scalar.hpp) · [`core/scalar_traits.hpp`](graphics/src/core/scalar_traits.hpp) |
| 复数、矩阵、张量与视图 | [`core/complex.hpp`](graphics/src/core/complex.hpp) · [`core/matrix.hpp`](graphics/src/core/matrix.hpp) · [`core/tensor.hpp`](graphics/src/core/tensor.hpp) |
| 直接解、正定分解、按结构求逆 | [`linalg/solve.hpp`](graphics/src/linalg/solve.hpp) · [`linalg/cholesky.hpp`](graphics/src/linalg/cholesky.hpp) · [`linalg/inverse.hpp`](graphics/src/linalg/inverse.hpp) |
| 正交分解、奇异值、对称或 Hermitian 特征问题 | [`linalg/qr.hpp`](graphics/src/linalg/qr.hpp) · [`linalg/svd.hpp`](graphics/src/linalg/svd.hpp) · [`linalg/eigen.hpp`](graphics/src/linalg/eigen.hpp) |
| 矩阵指数、内积与算子基础 | [`linalg/expm.hpp`](graphics/src/linalg/expm.hpp) · [`linalg/operator.hpp`](graphics/src/linalg/operator.hpp) |
| 旋转代数、四元数 | [`linalg/so3.hpp`](graphics/src/linalg/so3.hpp) · [`quat/quaternion.hpp`](graphics/src/quat/quaternion.hpp) |
| 稀疏表示与乘法、共轭梯度 | [`linalg/sparse.hpp`](graphics/src/linalg/sparse.hpp) · [`linalg/cg.hpp`](graphics/src/linalg/cg.hpp) |
| 前向微分、矩阵微分与雅可比、反向图 | [`autodiff/dual.hpp`](graphics/src/autodiff/dual.hpp) · [`autodiff/dual_matrix.hpp`](graphics/src/autodiff/dual_matrix.hpp) · [`autodiff/grad_graph.hpp`](graphics/src/autodiff/grad_graph.hpp) |
| 频域变换与卷积、级数重构 | [`math/fourier.hpp`](graphics/src/math/fourier.hpp) · [`math/series.hpp`](graphics/src/math/series.hpp) |
| 特殊函数、概率与统计 | [`math/special.hpp`](graphics/src/math/special.hpp) · [`math/prob.hpp`](graphics/src/math/prob.hpp) |
| 网格和连接、有限元装配与边界、时间推进 | [`math/grid.hpp`](graphics/src/math/grid.hpp) · [`math/assemble.hpp`](graphics/src/math/assemble.hpp) · [`math/ode.hpp`](graphics/src/math/ode.hpp) |
| 微分形式、截断泰勒代数、曲率与测地线 | [`math/forms.hpp`](graphics/src/math/forms.hpp) · [`math/taylor.hpp`](graphics/src/math/taylor.hpp) · [`math/geom.hpp`](graphics/src/math/geom.hpp) |
| 数组与元数据写出 | [`io/npy.hpp`](graphics/src/io/npy.hpp) |

### 词汇速查

| 英语 / 符号 | 中文 | 含义 |
|---|---|---|
| matrix / tensor / vector | 矩阵 / 张量 / 向量 | 哑容器；运算全是自由函数 |
| scalar / domain / scalar field | 标量 / 标量域 / 标量场 | 数；实/复/Dual 域；每点一个值的场 |
| dense / sparse / CSR | 稠密 / 稀疏 / 压缩稀疏行 | CSR = `rowPtr` `colIdx` `values` |
| LU / QR / Cholesky / SVD / eig | 分解 | 消元 / 正交化 / 正定 / 奇异值 / 特征 |
| Householder / Givens / Gram–Schmidt | 三种 QR 路径 | 反射 / 旋转 / 正交化 |
| tolerance `tol` · residual `r` | 容差 · 残差 | 判停阈值 · `‖Ax−b‖` |
| Jacobian `J` / gradient `∇` / Hessian `H` | 雅可比 / 梯度 / 黑塞 | `J_ij = ∂y_i/∂x_j` |
| Dual / Complex | 对偶数 / 复数 | `Dual(v, d) = v + d·ε`, `ε^2 = 0` |
| forward / backward / adjoint `x̄` | 前向 / 反向 / 伴随 | 自动微分两方向；`∂L/∂x` |
| topo order / ComputationGraph | 拓扑序 / 计算图 | 调度顺序；图结构 + 前向/反向 |
| basis `φ_i` / dual `ψ^j` / coeff `U_i` | 基 / 对偶基 / 系数 | `B J = I`；展开系数 |
| `g_ij` · `J` · `Γ^k_ij` | 度量 · 切基 · 联络 | `g = J^T J`；切基按列；Christoffel |
| `R^ρ_{σμν}` · `R_μν` · `R` · Kretschmann | 黎曼 · 里奇 · 标量曲率 | 曲率各级缩并；`R_μν=0` 真空 |
| `ω` · `dω` · `∧` · `*` · `∂M` | 形式 · 外微分 · 楔积 · Hodge 星 · 边界 | `d^2=0`；Stokes `∫∂M ω = ∫M dω` |
| `∂_t` · `u_t` · `∇·u` · `∇×u` | 偏导 · 散度 · 旋度 | `∇·u` 散度；`∇×u` 旋度 |
| `h` · `Δt` · `u_h` · `U_h` | 步长 · 时间步 · 离散解 · 离散空间 | `h` 网格/积分步长 |
| `K` · `M` · `b` / `F` | 刚度 · 质量 · 右端 | `K_ij=∫∇φ_i·∇φ_j`；`M_ij=∫φ_iφ_j`；`b_i=∫fφ_i` |
| `ℓ_i` · `DOF Map` · `Dirichlet` | 自由度泛函 · 映射 · 狄利克雷 | `ℓ_i(u)` 取自由度；局部→全局；边界固定值 |
| `ODE` / `PDE` / `IVP` / `BVP` | 常/偏微分方程 · 初/边值问题 | 时间推进 / 空间离散 + 时间 |
| `Euler` · `RK4` · `Verlet` · `Symplectic` | 积分器 | 阶：1 · 4 · 2 · 1（保辛） |
| `FFT` · `DFT` · `Nyquist` · Gibbs | 快速/离散傅里叶 · 奈奎斯特 · 吉布斯 | 方波截断过冲 ≈ 1.0895 |
| `CG` · `SPD` · `preconditioner` | 共轭梯度 · 对称正定 · 预条件 | 迭代法；前提；`M^{-1}A` |
| `A u = b` · `A^T` · `A^H` · `A^†` | 线性系统 · 转置 · 共轭转置 · 伪逆 | 转置与共轭转置不同 |
| `‖·‖_2` `‖·‖_F` `⟨·,·⟩` `ε` `κ(A)` | 2-范数 · Frobenius · 内积 · 机器 epsilon · 条件数 | 范数两种口径分开 |
| `e_i` · `δ_ij` · `O(h^p)` | 单位基向量 · 克罗内克 δ · 阶 | `δ`=1 当 `i=j` 否则 0 |
| `simulation` · `scenario` · `closure` | 仿真 · 场景 · 闭环 | 完整问题 / 验收用例 / 端到端 |
| `reproducibility` · `injection` · `baseline` | 可复现 · 注入 · 基线 | 同输入可重跑 / 故障对拍 / 基准 |

[验收用例](graphics/demo/)由 [CMake](graphics/demo/CMakeLists.txt) 注册。[现象演示](graphics/demo/apps/)用 [run_apps.sh](graphics/run_apps.sh) 运行，[独立实验](graphics/test/)另列。运行演示或实验不能代替通过相应验收。

## 许可

本仓代码采用 **GPL-3.0-or-later**（全文见 `LICENSE`）。

- 允许商用，但**禁止闭源分发**衍生作品：分发时必须同时提供源码。
- 第三方组件与许可清单见 `THIRD_PARTY.md`（全部为 GPL 兼容许可）。
- **已知约束**：`graphics` 采用 GPL 后，**不得被链进 UE5 产物对外分发**（GPL 与 Epic EULA 冲突）；
  自用或本机开发不受限制。要发布 UE 版时，需走"双许可"或"独立进程交付"二选一。
