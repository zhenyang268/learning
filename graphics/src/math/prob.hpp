#pragma once

// ===========================================================================
// math/prob.hpp —— 复值概率域: 特征函数 / PMF 接缝 / Box–Muller 采样
// ===========================================================================
//
// 【状态】框架 (2026-11-02): 签名与三段注释已定, 函数体全部 throw。
//   本文件**即规格**: 契约在「一」, 算法选择在「二」, 公式与符号表在末尾「三」。
//
// ---------------------------------------------------------------------------
// 一、API 契约
// ---------------------------------------------------------------------------
//
// 定位: 本文件是"概率 x 傅里叶"的唯一交界。按**复值 vs 实值**切, 不按主题切:
//   · special.hpp  实值纯函数 (erf / pdf / cdf / 分位数) —— 零复依赖
//   · prob.hpp     一切取值在 Complex 域的东西 (特征函数 / 接缝 / 采样)
//   这样"实数域也要能编过"这条约束不会被特征函数搞脏。
//
// 元素类型: 标量 T 满足 Scalar (float / double / Dual<double> …)。
//   特征函数的自变量 t **允许是 Dual**: 那是矩的交叉验证所需
//   (φ^{(k)}(0) = i^k E[X^k]), 见「三」(PR4)。mu / sigma 一律 real_t。
//
// 形状: 序列/样本一律 n x 1 列向量 (D19); Cols() != 1 抛 invalid_argument。
//
// 异常 (D12 三分, 只用第一种):
//   std::invalid_argument  空输入 / 非列向量 / sigma <= 0 / 长度不是 2 的幂 (接缝) /
//                          n <= 0 (采样)
//   没有 runtime_error: 没有奇异、没有迭代收敛。
//
// 容差: 不接收容差参数。经验特征函数是 Monte Carlo 量, 误差由样本数决定,
//   判据在用例侧 (3/sqrt(n) 量级), 不在库内判。
//
// 入口:
//   GaussianCharacteristicFunction(mu, sigma, t)   N(mu, sigma^2) 的 φ,      O(1)
//   EmpiricalCharacteristicFunction(xs, t)         (1/n) sum exp(i*t*x_j),   O(n)
//   CharacteristicFunctionFromPmf(pmf)             D20 接缝: φ 在 t_k=2*pi*k/n, O(n log n)
//   BoxMuller(n, seed)                             n 个标准正态样本,          O(n)
//
// 用法:
//   auto z  = BoxMuller(1000, 42u);                    // 1000 x 1
//   auto e  = EmpiricalCharacteristicFunction(z, 0.5); // 与 φ(0.5) 比 (MC 误差)
//   auto ph = GaussianCharacteristicFunction<double>(0.0, 1.0, 0.5);
//
// 依赖: fourier.hpp 只被 CharacteristicFunctionFromPmf 用到一处 (接缝本身)。
//   **不依赖 autodiff** —— 矩的交叉验证放在用例里 (用例同时 include dual.hpp
//   与本文件), 库际零依赖, 验证力一点不减。
//
// 判据来源: D7/D12/D19/D20 (docs/standard/01-numerics.md §11);
//   门禁 G1–G8 (03-test-standard.md); 判据边界表 (04-test-writing.md §4.3.1)。
// ===========================================================================

#include <random>
#include <stdexcept>
#include <type_traits>

#include "core/complex.hpp"
#include "core/matrix.hpp"
#include "core/scalar.hpp"
#include "math/fourier.hpp"

// N(mu, sigma^2) 的特征函数: phi(t) = exp(i*mu*t - sigma^2*t^2/2)。
//
// 前置: sigma > 0 且有限 (在 **real 域**比较 —— ScalarTraits<T>::real(t) 之外
//   不需要动 t)。抛 invalid_argument。
// t 允许是 Dual<double>: 实现里 mu/sigma 必须经 fromReal 进入 T 域,
// **不许** 写 `mu * t` (double * Dual 编不过), 见「二」。
//
// 【待实现 ①】
template <typename T>
requires Scalar<T>
Complex<T> GaussianCharacteristicFunction(typename ScalarTraits<T>::real_t mu,
                                          typename ScalarTraits<T>::real_t sigma,
                                          T t)
{
    (void)mu; (void)sigma; (void)t;
    throw std::logic_error("GaussianCharacteristicFunction: 待实现 (math/prob.hpp ①)");
}

// 经验特征函数: phi_hat(t) = (1/n) * sum_j exp(i*t*x_j)。  O(n)。
//
// 前置: xs 为 n x 1, n >= 1。抛 invalid_argument。
// 不做去均值/标准化 —— 那是调用方的事 (φ 定义在原始 X 上)。
//
// 【待实现 ②】
template <typename T>
requires Scalar<T>
Complex<T> EmpiricalCharacteristicFunction(const Matrix<T>& xs, T t)
{
    (void)xs; (void)t;
    throw std::logic_error("EmpiricalCharacteristicFunction: 待实现 (math/prob.hpp ②)");
}

// D20 接缝: 由 PMF 直接给特征函数在 t_k = 2*pi*k/n 上的值。
//
//   phi_X(2*pi*k/N) = FFT[p]_{(N-k) mod N}
//
// 前置: pmf 为 n x 1 且 n = 2^k。抛 invalid_argument。
// **只翻频轴, 不共轭** —— 这是全库唯一实现这条接缝的地方。
// pmf 允许是复值 (判据要用它抓"顺手共轭", 实 pmf 下共轭恰好成立, 测不出来)。
// 不检查归一化: "和为 1" 是数学前提, 用容差判定就得引入一个魔数;
//   判据侧直接与解析 φ 对拍, 归一化错了会当场红。
//
// 【待实现 ③】
template <typename T>
requires Scalar<T>
Matrix<Complex<T>> CharacteristicFunctionFromPmf(const Matrix<Complex<T>>& pmf)
{
    (void)pmf;
    throw std::logic_error("CharacteristicFunctionFromPmf: 待实现 (math/prob.hpp ③)");
}

// Box–Muller: 返回 n 个独立标准正态样本 (n x 1)。
//
// 前置: n >= 1。抛 invalid_argument。seed 由调用方给 (默认值刻意不给 ——
//   可复现的种子必须显式出现在调用点, 不能靠"默认 0"蒙过去)。
//
// 可复现性口径: **同一工具链 + 同一 seed 逐位可复现**; 跨标准库不保证
//   (标准未规定 uniform_real_distribution 的映射)。判据只测同进程内
//   两次调用逐位相等, 不跨编译器比序列。
//
// 【待实现 ④】
template <typename Real = double>
requires std::is_floating_point_v<Real>
Matrix<Real> BoxMuller(int n, unsigned seed)
{
    (void)n; (void)seed;
    throw std::logic_error("BoxMuller: 待实现 (math/prob.hpp ④)");
}

// ===========================================================================
// 二、内部机制
// ===========================================================================
//
// 【调用顺序 (依赖序)】
//   ① GaussianCharacteristicFunction   零依赖, 可最先做
//   ② BoxMuller                        零依赖
//   ③ EmpiricalCharacteristicFunction  零依赖 (与 ① 同形, 可直接互拍)
//   ④ CharacteristicFunctionFromPmf    依赖 fourier.hpp 的 FFT (唯一跨文件点)
//
// 【GaussianCharacteristicFunction 的字面量纪律】
//   phi = exp(i*mu*t - sigma^2*t^2/2) 里 mu/sigma 是 real_t, t 是 T。
//   T = Dual<double> 时 `mu * t` 编不过 (没有 double*Dual 的重载),
//   正确写法是 `ScalarTraits<T>::fromReal(mu) * t` —— fromReal 把 derive 置 0,
//   即"常数对微分变量没有导数"。这不是风格问题: 写错时要么编不过,
//   要么在 Complex<Dual> 嵌套下静默丢掉 epsilon 分量。
//
// 【为什么要让 t 是 T 而不是 real_t】
//   矩的交叉验证 = 对 φ 在 t=0 求导。若 t 只能是 double, 就只能用差分
//   (误差 ~h^2 且要选 h), 而 Dual 给的是**解析导数**, 判据能严到 1e-14。
//   mu/sigma 保持 real_t: 我们只对 t 求导, 不对参数求导。
//
// 【经验特征函数为什么直接双循环】
//   每个 t 一次 O(n) 求和, 没有可复用的中间量。要同时算很多 t, 调用方自己
//   循环 —— 本文件不提供批量接口 (加一个矩阵版就多一套形状契约)。
//
// 【接缝为什么只有一行翻转, 却要单独一个入口】
//   因为它是**最容易写错的一行**, 而且写错了不会报错:
//   `phi(k) = FFT[p][(N-k) % N]`, 把 (N-k)%N 写成 k 就在实 pmf 上完全
//   看不出 (P(N-k) = conj(P(k))), 复 pmf 上才错。单独入口 = 单独判据 = 
//   单独注入对照。放在 fourier.hpp 里会被当成"又一个工具函数"。
//
// 【Box–Muller: u1 必须落在 (0,1]】
//   ln(0) = -inf => r = inf => 样本作废且污染均值。标准库的
//   uniform_real_distribution(0,1) 可以返回 0 (闭区间), 所以要么取
//   (1 - u), 要么 u1 == 0 时重抽。重抽写法更清楚, 且不影响分布 (概率 0 事件)。
//
// 【两个输出都要用】
//   z0 = r*cos(theta), z1 = r*sin(theta) 是两个**独立**标准正态。
//   只取 z0 丢掉 z1 会白扔一半随机数, 并让"两通道独立"这条判据无从谈起。
// ===========================================================================

// ===========================================================================
// 三、数学公式与符号约定
// ===========================================================================
//
// ---------------------------------------------------------------------------
// (PR1) 特征函数定义 (D20: 是 +i, 不是 -i)
// ---------------------------------------------------------------------------
//   phi_X(t) = E[exp(i*t*X)] = int exp(i*t*x) * p(x) dx        (连续)
//                            = sum_k p_k * exp(i*t*x_k)       (离散)
//
//   与傅里叶变换的 -i **方向相反**。这是概率论的固定写法, 不许为了"统一"
//   翻号: 翻了之后 phi'(0) 从 +i*E[X] 变成 -i*E[X], 只看模长的判据完全看不见
//   (所有矩都会变成共轭)。方向由 D20 定案, 本文件不再讨论。
//
// ---------------------------------------------------------------------------
// (PR2) 高斯的特征函数
// ---------------------------------------------------------------------------
//   X ~ N(mu, sigma^2)  =>  phi(t) = exp(i*mu*t - sigma^2*t^2/2)
//
//   两个特例值得记住: mu=0 时 phi(t) = exp(-sigma^2*t^2/2) 是实偶函数;
//   sigma=1, mu=0 时 phi(t) = exp(-t^2/2) —— **它就是标准正态的密度**
//   (对称性使密度自己就是自己的特征函数)。
//
// ---------------------------------------------------------------------------
// (PR3) 卷积定理 (概率版) —— 与 fourier.hpp 的唯一接口
// ---------------------------------------------------------------------------
//   X, Y 独立  =>  phi_{X+Y}(t) = phi_X(t) * phi_Y(t)
//   等价地: 密度卷积 p_{X+Y} = p_X * p_Y  <->  特征函数相乘。
//   这就是"为什么正态分布那套和 FFT 是同一件事"。
//
// ---------------------------------------------------------------------------
// (PR4) 矩
// ---------------------------------------------------------------------------
//   phi^{(k)}(0) = i^k * E[X^k]
//     k=1: phi'(0)  = i*mu                        (实部 0, 虚部 mu)
//     k=2: phi''(0) = -(mu^2 + sigma^2)           (纯实)
//   => 判据必须**分槽**比 (实部、虚部分别判)。判 |phi'| 时 +-i 互换不可见。
//
// ---------------------------------------------------------------------------
// (PR5) 接缝 (D20 §11.3, 只翻频轴不共轭)
// ---------------------------------------------------------------------------
//   连续: phi_X(2*pi*xi) = P(-xi),   P = 密度的傅里叶变换
//   离散: phi_X(2*pi*k/N) = FFT[p]_{(N-k) mod N}
//
//   "顺手共轭"在实 pmf 下**数值恰好相同** (P(-xi) = conj(P(xi)) 对实密度成立),
//   所以实 pmf 的用例测不出这个错 —— 判据必须含一条**复值 pmf**。
//
// ---------------------------------------------------------------------------
// (PR6) 经验特征函数
// ---------------------------------------------------------------------------
//   phi_hat(t) = (1/n) * sum_{j=1}^{n} exp(i*t*x_j)
//   大数律: phi_hat(t) -> phi_X(t), 误差 ~ O(1/sqrt(n))。
//   它是"从样本验证卷积定理"的工具, 也是 CLT 演示的入口。
//
// ---------------------------------------------------------------------------
// (PR7) Box–Muller
// ---------------------------------------------------------------------------
//   u1 ~ U(0,1], u2 ~ U(0,1] 独立
//   r     = sqrt(-2 * ln(u1))
//   theta = 2*pi*u2
//   z0 = r*cos(theta),  z1 = r*sin(theta)      两者独立, 均 ~ N(0,1)
//
//   为什么对: 若 (z0,z1) 是二维标准正态, 则 R^2 = z0^2+z1^2 ~ Exp(1/2)
//   (即 chi^2_2), 而 theta 均匀 => R = sqrt(-2 ln u1) 正是 Exp(1/2) 的逆变换;
//   极坐标逆映射即上式。
//
// ---------------------------------------------------------------------------
// 符号表
// ---------------------------------------------------------------------------
//   t        特征函数的自变量 (频率, 不是概率)
//   X, Y     随机变量
//   x, x_j   样本值
//   mu       均值
//   sigma    标准差 (> 0)
//   p(x)     密度;   p_k  PMF
//   P        p 的傅里叶变换 (DFT)
//   phi_X    特征函数
//   phi_hat  经验特征函数
//   xi       频率 (cycles per unit), 与 (FT5) 同一口径
//   k        频点下标;   K 无关
//   n        样本数 / 序列长度
//   j        样本下标 (求和哑标)
//   i        虚数单位, i^2 = -1
//   E[·]     期望
//   u1, u2   U(0,1] 均匀数
//   r, theta 极坐标半径与角
//   z0, z1   标准正态样本
//   T        基域类型;   Real 实数类型
//
// ---------------------------------------------------------------------------
// 踩坑 (症状 -> 原因)
// ---------------------------------------------------------------------------
//   · 所有矩变成共轭 (均值符号反)  -> 特征函数用了 -i; 只看模长的判据看不见
//   · 接缝仅在复 pmf 上错          -> 顺手 conj 了 (实 pmf 下恰好成立)
//   · phi(k) 与解析值差一个下标移位 -> (N-k)%N 写成 k 或 N-1-k
//   · Box–Muller 偶发 inf/nan       -> u1 取到了 0, 没重抽
//   · 样本均值对但方差偏一半        -> 只用了 z0 或 z1, 或两通道复用同一个 u
//   · Dual 求导出错 (导数恒 0)      -> mu/sigma 直接乘进 T 域, 没走 fromReal
// ===========================================================================
