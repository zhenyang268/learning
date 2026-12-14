#pragma once

// ===========================================================================
// math/taylor.hpp —— 多变元**截断**泰勒代数 (在原点处展开到 order 阶)
//                    多项式系数 + 加减乘 (截断) + 求导取值 + 求值
// ===========================================================================
//
// 【状态】框架 (2026-11-16): 签名与三段注释已定, 函数体全部 throw。
//   本文件**即规格**: 契约在「一」, 表示与取舍在「二」, 公式与符号表在末尾「三」。
//   实现到位后删掉本状态行与各入口处的 throw。
//   ⚠ NOW.md §2 条目 11 把它排在 **v0.5 之后**; 骨架先立在这里是为了先定契约。
//
// ---------------------------------------------------------------------------
// 一、API 契约
// ---------------------------------------------------------------------------
//
// 域: T 满足 Scalar (只做加法与乘法, 不排序、不比大小 —— 与 forms 同口径)。
//
// 表示 (哑容器):
//   template <Scalar T> struct Taylor {
//       int dims; int order; std::vector<T> coeff; };   // 长度 NumMonomials(dims, order)
//     · coeff 按 **grlex** 顺序存放: 先按总次数 |α| 升序, 同阶内按字典序
//       (见「三」(TY1)); 这就是 Dual 逐阶扫掠的自然输出顺序。
//     · 字段公开 (与 CSR / Form 一致); 直接改 dims/order 是契约违反。
//
//   Taylor<T> MakeTaylor(int dims, int order)     唯一推荐构造: 校验 + 零初始化
//     前置: dims >= 1; 0 <= order <= 18;
//           系数表大小 C(dims+order, order) 必须能用 int 表示
//     dims < 1 / order not in [0,18] / 表大小溢出 int  -> std::invalid_argument
//     (dims 没有业务上限, 但 order=18 时 dims=16 就溢出 int: C(34,18) ~= 2.2e9 > 2^31
//      —— 早抛, 不要静默回绕成一个小的表长度。)
//
// 入口 (自由函数 / 运算符; 运算符不进 detail, 靠 ADL 生效):
//
//   NumMonomials(dims, order)            C(dims+order, order); 参数越界 -> invalid_argument
//   MonomialIndex(dims, order, alpha)    alpha (长度 dims, 全非负, |alpha| <= order)
//                                        -> 压缩下标; 违约 -> invalid_argument
//   MonomialExponents(dims, order, p)    压缩下标 -> alpha; p 越界 -> out_of_range
//
//   TaylorVariable(dims, order, i)       第 i 个自变量 (系数表里只有一个 1)
//                                        i not in [0,dims) -> out_of_range
//
//   operator+(a, b) / operator-(a, b)    要求 dims 与 order 都相等, 否则 invalid_argument
//   operator*(a, b)                      同上; 结果**截断**到 order (丢掉 |α| > order 项)
//   operator*(s, a) / operator*(a, s)    s 是标量 T
//
//   Derivative(f, alpha)                 ∂^α f 在**原点**的取值 = alpha! * coeff[alpha]
//                                        (见 (TY3); alpha 违约 -> invalid_argument)
//   Evaluate(f, dx)                      代入增量 dx (dims x 1): sum_α coeff_α dx^α
//                                        dx 形状不符 -> invalid_argument
//
// 返回: 运算按值返回新 Taylor; 入参 const&。运算符不改入参。
// 容差: 不接收容差参数 (本层是精确代数; 判据的误差来自浮点舍入, 归用例侧)。
// 误差来源: ① **截断** —— 这不是误差, 是定义 (丢掉的是整个高阶项, 不是近似);
//   ② α! 的精确性 (order > 18 时 α! 不再是精确整数, 见 (TY5));
//   ③ 系数乘加的舍入 (dims=4/order=3 时每项最多 35 次乘加)。
//   => "判据 <= 1e-14" 验的是路径差异, 不是截断误差。
//
// 约定: 一切展开都在**原点**。要做"在 x0 处展开", 调用方自己平移 (传入的
//   多项式系数就按 x - x0 写) —— 库不提供 shift, 因为没有消费者。
//
// 判据来源: NOW.md §2 条目 11 的判据行 (三方对拍: 手算表 / Dual 逐阶 /
//   符号展开, 差 <= 1e-14; 截断阶数对得上)。
// ===========================================================================

#include <cstddef>
#include <stdexcept>
#include <vector>

#include "core/matrix.hpp"
#include "core/scalar.hpp"

// ===========================================================================
// 单项式的编号
// ===========================================================================

// |α| <= order 的单项式个数 = C(dims+order, order), 见「三」(TY1)
inline int NumMonomials(int dims, int order)
{
    (void)dims; (void)order;
    throw std::logic_error("NumMonomials: 待实现 (math/taylor.hpp ⓪)");
}

// alpha -> grlex 压缩下标; alpha 违约抛 invalid_argument
inline int MonomialIndex(int dims, int order, const std::vector<int>& alpha)
{
    (void)dims; (void)order; (void)alpha;
    throw std::logic_error("MonomialIndex: 待实现 (math/taylor.hpp ⓪)");
}

// 压缩下标 -> alpha; p 越界抛 out_of_range
inline std::vector<int> MonomialExponents(int dims, int order, int p)
{
    (void)dims; (void)order; (void)p;
    throw std::logic_error("MonomialExponents: 待实现 (math/taylor.hpp ⓪)");
}

// ===========================================================================
// 容器与构造
// ===========================================================================

template <Scalar T>
struct Taylor
{
    int dims = 0;
    int order = 0;
    std::vector<T> coeff;   // 长度必须 == NumMonomials(dims, order)
};

// 校验 (dims >= 1, 0 <= order <= 18) + 零初始化
template <Scalar T>
Taylor<T> MakeTaylor(int dims, int order)
{
    (void)dims; (void)order;
    throw std::logic_error("MakeTaylor: 待实现 (math/taylor.hpp ①)");
}

// 第 i 个自变量: coeff[alpha] = 1 当 alpha == e_i, 其余 0
template <Scalar T>
Taylor<T> TaylorVariable(int dims, int order, int i)
{
    (void)dims; (void)order; (void)i;
    throw std::logic_error("TaylorVariable: 待实现 (math/taylor.hpp ②)");
}

// ===========================================================================
// 截断代数
// ===========================================================================

// 逐系数相加 (dims / order 必须相同)
template <Scalar T>
Taylor<T> operator+(const Taylor<T>& a, const Taylor<T>& b)
{
    (void)a; (void)b;
    throw std::logic_error("Taylor operator+: 待实现 (math/taylor.hpp ③)");
}

// 逐系数相减
template <Scalar T>
Taylor<T> operator-(const Taylor<T>& a, const Taylor<T>& b)
{
    (void)a; (void)b;
    throw std::logic_error("Taylor operator-: 待实现 (math/taylor.hpp ④)");
}

// 截断乘法: 只保留 |alpha + beta| <= order 的项, 见「三」(TY2)
template <Scalar T>
Taylor<T> operator*(const Taylor<T>& a, const Taylor<T>& b)
{
    (void)a; (void)b;
    throw std::logic_error("Taylor operator*: 待实现 (math/taylor.hpp ⑤)");
}

// 标量乘
template <Scalar T>
Taylor<T> operator*(const T& s, const Taylor<T>& a)
{
    (void)s; (void)a;
    throw std::logic_error("Taylor operator*(scalar): 待实现 (math/taylor.hpp ⑥)");
}

template <Scalar T>
Taylor<T> operator*(const Taylor<T>& a, const T& s)
{
    (void)a; (void)s;
    throw std::logic_error("Taylor operator*(scalar): 待实现 (math/taylor.hpp ⑦)");
}

// ===========================================================================
// 取值
// ===========================================================================

// ∂^alpha f(0) = alpha! * coeff[alpha], 见「三」(TY3)
template <Scalar T>
T Derivative(const Taylor<T>& f, const std::vector<int>& alpha)
{
    (void)f; (void)alpha;
    throw std::logic_error("Derivative: 待实现 (math/taylor.hpp ⑧)");
}

// 代入增量: f(dx) = sum_alpha coeff[alpha] * dx^alpha, 见「三」(TY3)
template <Scalar T>
T Evaluate(const Taylor<T>& f, const Matrix<T>& dx)
{
    (void)f; (void)dx;
    throw std::logic_error("Evaluate: 待实现 (math/taylor.hpp ⑨)");
}

// ===========================================================================
// 二、表示与取舍
// ===========================================================================
//
// 【为什么是"截断环"而不是"带阶数标签的稀疏表"】
//   截断到 order 的多项式构成商环 R[dx]/(dx)^{order+1}: 加法与乘法对它封闭,
//   乘法的**结合律仍然成立** (商环继承结合律)。这条很重要 —— 它保证
//   "先乘 a*b 再乘 c" 与 "先乘 b*c 再乘 a" 给出**逐位相同**的结果, 于是判据
//   可以用结合律当独立恒等式 (三相乘积的三条路径对拍)。
//   稀疏表 (只存非零项) 也能算, 但要一个"插入 / 合并同类项"的容器, 而本层的
//   消费者 (Hessian、判据 11) 都是小 dims 小 order (dims <= 4, order <= 3),
//   稠密表的 C(d+order, order) 项 (最多 35) 比任何稀疏结构都快。
//
// 【为什么系数是**单项式系数**而不是"导数/阶乘归一化后的系数"】
//   数学上 Taylor 系数常写成 f^{(α)}(0)/α!, 那样乘法不用乘阶乘、更"漂亮"。
//   但本层的第一判据是**与 Dual 逐阶对拍**, 而 Dual (autodiff/dual.hpp) 直接
//   给的就是 ∂^α f, 不是 ∂^α f / α!。
//   => 若这里存归一化系数, 每阶都要在判据里补一个 α! 因子, 而"漏乘阶乘"与
//     "Dual 实现错"在数值上是同一种症状 —— 判据就失去了区分能力。
//     存单项式系数, 则两边的转换只发生在**一个**已知位置 (Derivative 的 α!)。
//
// 【为什么没有 exp / log / sin 重载 (本期)】
//   没有消费者。Hessian (条目 12) 的判据是 x^2 (多项式); 判据 11 的三方对拍
//   用手算的多项式。给一个没有用例覆盖的 exp 级数, 就是把"看起来对"的东西
//   放进库里 —— 与 forms 不做 DEC 主件同一个理由。要加的时候, 加的是
//   "已知导数的复合" (chain rule), 不是逐项展开。
//
// 【为什么 order <= 18 是硬上限】
//   Derivative 要乘 α!, 而阶乘用 double 表示时只在 18! 以内**精确**
//   (18! = 6.40e15 < 2^53 ~= 9.01e15 < 19! = 1.22e17, 见 (TY5))。
//   超过它, α! 本身就已经不是精确整数, 判据的 1e-14 失去意义。
//   这个上限只对 double 成立; float 域上更早就失精确 —— 所以判据在 double 上做,
//   与 D7「判据只在实数域发生」一致。
//
// 【为什么按 grlex 而不是纯字典序】
//   纯字典序把 (order,0,0) 排在 (0,1,0) 前面, 于是"截断到 order 阶"在系数表里
//   不是**连续的一段前缀** —— 乘法截断时要逐个判 |α|, 且"取第 r 阶"不能切片。
//   grlex 下每个次数是一段连续区间, 截断 = 截断数组尾部, Dual 逐阶对拍也能
//   按区间取。代价是编号公式多一层 (先算 |α| 再算同阶内的字典序), 见 (TY1)。
// ===========================================================================

// ===========================================================================
// 三、数学公式与符号约定
// ===========================================================================
//
// ---------------------------------------------------------------------------
// (TY1) 单项式编号 (grlex) 与计数
// ---------------------------------------------------------------------------
//   多重指标 alpha = (a_1, ..., a_d), a_i >= 0, |alpha| = sum a_i。
//   全集 M(order) = { alpha : |alpha| <= order }。
//   计数 (stars and bars):
//       |M(order)| = C(d + order, order) = C(d + order, d)
//   编号: 先按 r = |alpha| 升序 (r = 0..order), 同 r 内按 alpha 的字典序。
//   各阶起点: off(r) = sum_{r' < r} C(d-1+r', r'),  off(0) = 0。
//
//   校核: d=2, order=2 -> 6 项: (0,0) | (1,0),(0,1) | (2,0),(1,1),(0,2)
//         d=3, order=2 -> 10 项;  d=1, order=3 -> 4 项
//
//   ⚠ MonomialIndex 与 MonomialExponents 必须互为逆 (判据之一), 且
//     |alpha| > order 的 alpha **不是**"越界", 是"不属于这个截断环" -> invalid_argument。
//
// ---------------------------------------------------------------------------
// (TY2) 截断乘法
// ---------------------------------------------------------------------------
//   (a*b)_gamma = sum_{alpha + beta = gamma, |gamma| <= order} a_alpha b_beta
//   即完整卷积后把 |gamma| > order 的项丢掉 (不是"置零保留" —— 它们在表里
//   根本没有位置)。
//   复杂度: 朴素 O(|M|^2) (dims<=4, order<=3 时 |M| <= 35, 约 1200 次乘加)。
//   不做 FFT / Karatsuba: 这是 35 项的表, 不是 10^5 项的多项式。
//
//   ⚠ 丢项发生在**每次乘法**, 不是最后统一截断。后一种写法在多次相乘后会把
//     中间高阶项再乘低阶项**回流**到低阶 (数学上那些项本来就该被截掉),
//     症状是低阶系数偏大, 而阶数看着"对"。
//
// ---------------------------------------------------------------------------
// (TY3) 导数与求值
// ---------------------------------------------------------------------------
//   f(dx) = sum_{|alpha| <= order} c_alpha dx^alpha,   dx^alpha = Π_i dx_i^{a_i}
//   ∂^alpha f(0) = alpha! * c_alpha,                alpha! = Π_i a_i!
//
//   => Derivative 只做一次查表 + 一次阶乘乘; Evaluate 是 sum 项的 Horner 式累加
//     (逐项算 dx^alpha 会重复乘方, 判据不敏感但白花时间)。
//   ⚠ 一阶: ∂_i f(0) = c_{e_i} (1! = 1); 二阶混合 ∂_i∂_j f(0) = c_{e_i+e_j}
//     (1!1! = 1) —— 只有**同变量**的高阶才真的乘出因子 (∂_i^2 -> 2 c_{2e_i})。
//     这就是"漏乘阶乘"只在纯高阶项上暴露的原因: 二阶混合的判据抓不到它。
//
// ---------------------------------------------------------------------------
// (TY4) 三方对拍 (条目 11 的判据形状)
// ---------------------------------------------------------------------------
//   同一份函数 f 用三条**实现路径完全不同**的方式取同阶系数:
//     ① 手算表: 直接写出 c_alpha (或 ∂^alpha f(0)), 人工可核对
//     ② Dual 逐阶: 用 n(n+1)/2 次扫掠取二阶 (见 autodiff/dual.hpp)
//     ③ 符号展开: 用例里显式写出 (x+y)^k 之类, 不经过本文件
//   三条互相差 <= 1e-14 (纯代数, 没有离散化误差); 且**截断阶数**必须一致
//   (order=2 的表里不能出现三阶项)。
//   ⚠ ② 一次 Dual<Dual> 只带两个方向, 全 Hessian 要 n(n+1)/2 次扫掠 ——
//     拿一次扫掠当全 Hessian 是本条最容易犯的错 (NOW.md §2 的三处提醒之一)。
//
// ---------------------------------------------------------------------------
// (TY5) 18 的来历
// ---------------------------------------------------------------------------
//   double 的尾数 53 位 => 精确表示的整数上限 2^53 = 9007199254740992。
//   18! = 6402373705728000  < 2^53   ✓
//   19! = 121645100408832000 > 2^53   ✗
//   => order <= 18 时 alpha! (<= 18!) 精确; 再高就只能"近似", 判据的 1e-14
//     变成"看运气"。float 域 (24 位) 更早失精确, 故判据固定在 double 上。
//
// ---------------------------------------------------------------------------
// 符号表
// ---------------------------------------------------------------------------
//   d, dims      变元个数 (>= 1)
//   order        截断阶数 p (0 <= p <= 18)
//   i, j         变元下标 (0..dims-1)
//   alpha, beta  多重指标 (长度 dims 的非负整数向量)
//   a_i          alpha 的第 i 个分量
//   |alpha|      sum_i a_i (总次数)
//   r             次数层号 (r = |alpha|, 0..order)
//   e_i          第 i 个单位多重指标 (只有一个 1)
//   c_alpha      coeff 里 alpha 对应的**单项式系数**
//   alpha!       Π_i a_i! (见 (TY3), (TY5))
//   dx           增量向量 (dims x 1)
//   dx^alpha     Π_i dx_i^{a_i}
//   off(r)       第 r 阶在 coeff 里的起始下标
//   M(order)     { alpha : |alpha| <= order }, 大小 C(d+order, order)
//   T            标量域 (Scalar)
//
// ---------------------------------------------------------------------------
// 踩坑 (症状 -> 原因)
// ---------------------------------------------------------------------------
//   · 低阶系数偏大                            -> 只在最后截断, 高阶项回流 (TY2)
//   · 二阶混合导对、纯二阶导差 2 倍            -> Derivative 漏乘 (2e_i)! (TY3)
//   · order=2 的表里出现三阶项                 -> 乘法没截断 / 编号溢出
//   · Dual 对拍只对了一阶                      -> 把一次 Dual 扫掠当成完整展开 (TY4)
//   · float 上 1e-14 判据假红                  -> 阶乘在 float 上早已不精确 (TY5)
//   · alpha 带负分量时静默给出 0               -> 没校验非负 (必须是 invalid_argument)
// ===========================================================================