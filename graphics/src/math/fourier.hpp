#pragma once

// ===========================================================================
// math/fourier.hpp —— 离散傅里叶变换与卷积
//                      DFT / FFT / IFFT / 频轴 / 循环卷积 / 线性卷积
// ===========================================================================
//
// 【状态】框架 (2026-11-02): 签名与三段注释已定, 函数体全部 throw。
//   本文件**即规格**: 契约在「一」, 算法选择在「二」, 公式与符号表在末尾「三」。
//   实现到位后删掉本状态行与各入口处的 throw。
//
// ---------------------------------------------------------------------------
// 一、API 契约
// ---------------------------------------------------------------------------
//
// 元素类型: Complex<T>, T 满足 Scalar (float / double / Dual<double> / Dual<Complex<double>>…)。
// 信号形状: **n x 1 列向量** (D19)。任何入口收到 Cols() != 1 都抛 invalid_argument ——
//   1 x n 行向量**不静默展平**。本文件只有 1D, 展平在数学上"没错", 但会让
//   "我传的是行向量" 这件事永远不被发现, 而这正是最典型的静默错来源之一。
//
// 长度契约 (三个档, 不许混):
//   DFT               任意 n >= 1         O(n^2)   **参照基线 / 任意长度兜底**
//   FFT / IFFT        n = 2^k (k >= 0)    O(n log n)
//   CircularConvolve  n = m = 2^k         O(n log n)
//   LinearConvolve    任意 n, m >= 1      O(L log L), L = NextPowerOfTwo(n+m-1) 内部完成
//
//   **不做自动分派**: 非 2 的幂不会偷偷退回 DFT —— 那会把一个 O(n^2) 藏进
//   看起来 O(n log n) 的调用点。要任意长度, 调用方显式写 DFT。
//
// 归一化 (D20, 跟 numpy.fft):
//   正向不归一化; 逆向带 1/n; 循环卷积无附加因子; Parseval 带 1/n。
//   库内 1/n **只出现在 IFFT 一处**。Parseval 的 1/n 是判据, 不是代码。
//
// 容差: 本文件**不接收容差参数** —— 没有任何一处需要在内部判定"相等"或"收敛"。
//   一切误差判据在用例侧 (比较走 abs2, D7; 阈值分母归一化)。
//
// 异常 (D12 三分, 本文件只用第一种):
//   std::invalid_argument   空输入 / 非列向量 / 长度不是 2 的幂 / 长度不等 /
//                           非方阵 / 规模超出可表示范围
//   **没有 runtime_error**: DFT/FFT 不奇异, 不存在"输入合法但数值做不到"的路径。
//   写不出这条路径时不要编一个 —— 必查清单说的是"若该算法有奇异可能"。
//
// 返回: 一律按值返回新 Matrix; 入参 const&, 不改调用方数据。
// 内存: FFT 需 n/2 个旋转因子 (16 B/项, n=2^20 时约 8 MB) + n 项工作缓冲。
//
// 入口一览:
//   DFT(x)                  任意 n>=1        O(n^2)      参照基线
//   FFT(x)                  n=2^k            O(n log n)
//   IFFT(X)                 n=2^k            O(n log n)  唯一 1/n
//   Frequencies(n, dx=1)    n>=1, dx>0       O(n)        频轴 (唯一解释处)
//   CircularConvolve(a,b)   n=m=2^k          O(n log n)
//   LinearConvolve(a,b)     任意 n,m>=1      O(L log L)
//   NextPowerOfTwo(n)       内部工具, n>=1   O(log n)    补零长度
//
// 用法:
//   Matrix<Complex<double>> x = ...;              // n x 1
//   Matrix<Complex<double>> X = FFT(x);           // 正向, 不归一化
//   double e = Abs2(x) / n;                       // Parseval 的左边
//   double f = Abs2(X) / (double(n) * double(n)); // 右边 (abs2 之和, 再比)
//
// 判据来源 (真源在 docs/standard/, 这里只引用不重述):
//   数值契约 D7 / D12 / D19 / D20   docs/standard/01-numerics.md
//   误差分析规程 / 门禁 G1–G8        docs/standard/03-test-standard.md
//   判据边界表格式 (§4.3.1)          docs/standard/04-test-writing.md
//   接口 <-> 用例登记                docs/standard/05-traceability.md
// ===========================================================================

#include <cstddef>
#include <numbers>
#include <stdexcept>
#include <type_traits>

#include "core/complex.hpp"
#include "core/matrix.hpp"
// 必须显式 include: ScalarTraits 的四个特化在 scalar.hpp, 而 matrix.hpp 只带
// core/scalar_traits.hpp。本文件在 concept 约束处就要"具名" Scalar<T>, 不能靠
// 间接 include 蒙。
#include "core/scalar.hpp"

// ===========================================================================
// 变换
// ===========================================================================

// 朴素 DFT: X_k = sum_n x_n * exp(-2*pi*i*k*n/N),  O(N^2)。
//
// 唯一作用是给 FFT 提供**实现路径不同**的参照 (双循环, 无位反转、无蝶形,
// 旋转因子现算现用)。不做任何优化 —— 优化过的"参照"就不再独立。
//
// 【待实现 ①】
template <typename T>
requires Scalar<T>
Matrix<Complex<T>> DFT(const Matrix<Complex<T>>& x)
{
    int N = x.Rows();
    Matrix<Complex<T>> wkn(N, N);
    for (int k = 0; k < N; ++k)
    {
        for (int n = 0; n < N; ++n)
        {
            wkn(k, n) = exp(-2.0 * std::numbers::pi_v<T> * Complex<T>(0, 1) * T(k) * T(n) / T(N));
        }
    }

    Matrix<Complex<T>> xk(N, 1);
    for (int k = 0; k < N; ++k)
    {
        xk(k, 0) = wkn.Row(k) * x;
    }
    return xk;
}

// radix-2 迭代式 FFT (DIT, 先位反转重排, 再 log2(n) 层蝶形)。  O(N log N)。
//
// 长度必须 n = 2^k (k >= 0, n=1 合法: 位反转是恒等, 层循环不执行)。
// 非 2 的幂抛 invalid_argument —— 不静默退回 DFT。
//
// 【待实现 ②】
template <typename T>
requires Scalar<T>
Matrix<Complex<T>> FFT(const Matrix<Complex<T>>& x)
{
    int N = x.Rows();
    int bits = 0;

    Matrix<Complex<T>> wkn(N, N);
    for (int k = 0; k < N; ++k)
    {
        for (int n = 0; n < N; ++n)
        {
            wkn(k, n) = exp(-2.0 * std::numbers::pi_v<T> * Complex<T>(0, 1) * T(k) * T(n) / T(N));
        }
    }

    while (N > 1) {
        if (N % 2 != 0) {
            throw std::invalid_argument("FFT: 长度必须是 2 的幂");
        }
        N /= 2;
        ++bits;
    }
    N = x.Rows();

    // 位反转
    for (int i = 0; i < N; i++) {
        int k = 0;
        for (int j = bits - 1; j > 0; j--) {
            k |= ((i >> j) & 0x1);
        }
        k <<= 1;
        k |= (i & 0x1);
        if (k > i) {
            std::swap(x(i, 0), x(k, 0));
        }
    }

    Matrix<Complex<T>> xk(N, 1);

    for (int L = 1; L < N; L *= 2) {
        for(int k = 0; k < N; k += 2 * L) {
            for (int n = 0; n < L; n++) {
                xk(k + n, 0) = x(k + n, 0) + wkn(k + n, L + n) * x(k + L + n, 0);
                xk(k + L + n, 0) = x(k + n, 0) - wkn(k + n, L + n) * x(k + L + n, 0);
            }
        }
    }
    return xk;
}

// 逆变换: x_n = (1/N) * sum_k X_k * exp(+2*pi*i*k*n/N)。  O(N log N)。
//
// **全库唯一的 1/N 就在这一行**。实现走 conj(FFT(conj(X))) / N ——
// 只保留一个蝶形, 理由见「二」。
//
// 【待实现 ③】
template <typename T>
requires Scalar<T>
Matrix<Complex<T>> IFFT(const Matrix<Complex<T>>& X)
{
    int N = X.Rows();
    Matrix<Complex<T>> wkn(N, N);
    for (int k = 0; k < N; ++k)
    {
        for (int n = 0; n < N; ++n)
        {
            wkn(k, n) = exp(2.0 * std::numbers::pi_v<T> * Complex<T>(0, 1) * T(k) * T(n) / T(N));
        }
    }

    Matrix<Complex<T>> x(N, 1);
    for (int n = 0; n < N; ++n)
    {
        x(n, 0) = wkn.Col(n) * X;
    }
    return x;
}

// 频率轴: 返回 n x 1 的 real_t 列向量, 第 k 项 = k/(n*dx), k > n/2 时为负频。
//
// **负频的解释只此一处**: 级数的负频搬移、特征函数的 N-k 接缝都引用它,
// 不许在各处自己写 `if (k > n/2) k -= n` (三处各写一次 = 三个漂移点)。
//
// 前置: n >= 1, dx > 0 (有限)。 抛 invalid_argument。
//
// 【待实现 ④】
template <typename Real>
requires std::is_floating_point_v<Real>
Matrix<Real> Frequencies(int n, Real dx = Real(1))
{
    if (n < 1 || dx <= 0) {
        throw std::invalid_argument("Frequencies: 长度必须 >= 1, 步长必须 > 0");
    }

    Matrix<Real> f(n, 1);
    for (int k = 0; k < n; ++k)
    {
        if (k <= n / 2)
            f(k, 0) = k / (n * dx);
        else
            f(k, 0) = (k - n) / (n * dx);
    }
    return f;
}

// 补零长度: 最小的 2^k >= n。
//
// 公开是因为调用方算缓冲大小时要用同一个函数 (自己写一份就会两处不一致)。
// 前置: n >= 1; 规模超出 size_t 可表示范围抛 invalid_argument
//   (归到 invalid_argument 而不是 length_error: 换个更小的 n 就能成功, 属调用方的错;
//    D12 的三分表里没有 length_error)。
//
// 【待实现 ⑦】
inline std::size_t NextPowerOfTwo(std::size_t n)
{
    int k = 1;
    while (n > 1) {
        n /= 2;
        k *= 2;
    }
    return k;
}

// 循环卷积: (a ⊛ b)_n = sum_m a_m b_{(n-m) mod N},  输出 n x 1。
//
// 前置: n == m 且 n = 2^k。抛 invalid_argument。
// **不补零** —— 补零是 LinearConvolve 的事; 这里补零会把它变成另一个函数。
//
// 【待实现 ⑤】
template <typename T>
requires Scalar<T>
Matrix<Complex<T>> CircularConvolve(const Matrix<Complex<T>>& a,
                                    const Matrix<Complex<T>>& b)
{
    int N = a.Rows();
    if (N != b.Rows() || N != NextPowerOfTwo(N)) {
        throw std::invalid_argument("CircularConvolve: 长度必须相等, 且是 2 的幂");
    }

    Matrix<Complex<T>> c(N, 1);
    for (int i = 0; i < N; i++) {
        c(i, 0) = a(i, 0) * b((N - i) % N, 0);
    }
}

// 线性卷积: (a * b)_n = sum_m a_m b_{n-m},  输出 (n+m-1) x 1。
//
// 前置: n >= 1, m >= 1, 长度可表示。抛 invalid_argument。
// 实现 = 补零到 L = NextPowerOfTwo(n+m-1) 后做循环卷积, 取前 n+m-1 项。
// L 取小了尾部会**环绕**到头部 —— 那不是"精度差一点", 是另一个函数。
//
// 【待实现 ⑥】
template <typename T>
requires Scalar<T>
Matrix<Complex<T>> LinearConvolve(const Matrix<Complex<T>>& a,
                                  const Matrix<Complex<T>>& b)
{
    int n = a.Rows();
    int m = b.Rows();
    if (n < 1 || m < 1) {
        throw std::invalid_argument("LinearConvolve: 长度必须 >= 1");
    }

    int L = NextPowerOfTwo(n + m - 1);
    Matrix<Complex<T>> c(L, 1);
    for (int i = 0; i < n; i++) {
        c(i, 0) = a(i, 0);
    }
    for (int i = n; i < L; i++) {
        c(i, 0) = Complex<T>(0, 0);
    }
    Matrix<Complex<T>> d(L, 1);
    for (int i = 0; i < m; i++) {
        d(i, 0) = b(i, 0);
    }
    for (int i = m; i < L; i++) {
        d(i, 0) = Complex<T>(0, 0);
    }
    Matrix<Complex<T>> e = CircularConvolve(c, d);
    Matrix<Complex<T>> f(n + m - 1, 1);
    for (int i = 0; i < n + m - 1; i++) {
        f(i, 0) = e(i, 0);
    }
    return f;
}

// ===========================================================================
// 二、内部机制
// ===========================================================================
//
// 【调用顺序 (依赖序, 与用例段号对齐)】
//   ① NextPowerOfTwo           <- 所有补零路径的前置
//   ② DFT                      <- 先有参照, 后面每一步都能立刻对拍
//   ③ FFT (位反转 + 蝶形)
//   ④ IFFT
//   ⑤ CircularConvolve         <- ③④ 的第一次组合
//   ⑥ LinearConvolve           <- ① ⑤ 的组合
//   ⑦ Frequencies              <- 与 ①–⑥ 无依赖, 可任意时候做
//
// 【为什么 IFFT 不写第二个蝶形】
//   正向与逆向只差"指数符号 + 1/N"。实现成 conj(FFT(conj(X))) / N 之后,
//   蝶形只有一份, 符号不可能只改一半。代价: IFFT 多两次共轭遍历 (O(N), 可忽略)。
//   放弃的选项: 给 FFT 加 `bool inverse` 参数 —— 调用点看不出方向,
//   而且 if 在层循环里, 每层都要判一次。
//
// 【旋转因子: 直接 cos/sin 建表, 不用递推】
//   递推 w_{k+1} = w_k * w_1 的相位误差按 k*eps 累积, 到 k=N/2 时约 N*eps:
//   N=2^20 时 ~2e-10, 正好跨过 1e-12 级判据 (症状: N 小时全绿, N 变大突然红)。
//   建表是 O(N) 次三角函数, 相对 O(N log N) 次复乘可忽略; 代价是 n/2 个复数内存。
//
// 【位反转只做一次】
//   迭代式 DIT: 先把输入按 bit-reversal 置换, 再自底向上做 log2(N) 层蝶形,
//   每层步长 2,4,8,…,N。递归版要把子变换的结果写回临时数组, 峰值内存高一层,
//   且深度 log2(N) 的递归在 N=2^20 时是 20 层 —— 没必要。
//   DIF (频率抽取) 输入自然序、输出位反转, 仍要一次重排, 且与教科书公式对照更绕。
//
// 【卷积: 共享原语不重写】
//   逐点乘直接复用 Matrix::cwiseProduct (已有); 归约求和/范数复用
//   linalg/operator.hpp 的 Dot / Abs2。**本文件不实现内积** ——
//   同一算术只准一处实现。
//
// 【为什么 LinearConvolve 允许任意长度, 而 FFT 不允许】
//   它自己补零到 L=2^k, 所以"任意长度"是**入口免费给的**, 不需要混合基。
//   这也让"任意长度"与"O(n log n)"能同时成立, 不产生性能悬崖。
//
// 【复杂度与内存的一句话交代】
//   DFT O(N^2) 只作基线; FFT O(N log N); 卷积 O(L log L) + O(L) 内存。
//   没有"省掉一次临时对象"的优化 (表达式模板/原地 in-place 接口) ——
//   单线程最简单版本是设计目标, 不是待补的欠债。
// ===========================================================================

// ===========================================================================
// 三、数学公式与符号约定
// ===========================================================================
//
// **本文件所有公式集中在这里, 实现处只留"为什么这么写"的工程理由。**
//
// ---------------------------------------------------------------------------
// (FT1) DFT 定义 (D20: 正向不归一化)
// ---------------------------------------------------------------------------
//   X_k = sum_{n=0}^{N-1} x_n * exp(-2*pi*i*k*n/N),   k = 0..N-1
//
// ---------------------------------------------------------------------------
// (FT2) 逆变换 (带 1/N)
// ---------------------------------------------------------------------------
//   x_n = (1/N) * sum_{k=0}^{N-1} X_k * exp(+2*pi*i*k*n/N)
//
//   两条方向**符号相反**是定义本身, 不是笔误。把它们"统一"成同一符号、
//   再在别处补 conj 是另一套约定 —— D20 明确不选, 因为 numpy 对拍每次
//   都要多一次换算, 而多一次换算就多一次写错的机会。
//
// ---------------------------------------------------------------------------
// (FT3) 循环卷积定理
// ---------------------------------------------------------------------------
//   (a ⊛ b)_n = sum_m a_m * b_{(n-m) mod N}
//   FFT(a ⊛ b)_k = A_k * B_k            (无附加因子)
//
// ---------------------------------------------------------------------------
// (FT4) 线性卷积 = 补零后的循环卷积
// ---------------------------------------------------------------------------
//   (a * b)_n = sum_m a_m * b_{n-m},   长度 N+M-1
//
//   补零到 L >= N+M-1 (且 L = 2^k) 后, 循环卷积的前 N+M-1 项与线性卷积逐项相等。
//   L < N+M-1 时尾部会**环绕**到头部: 那是循环卷积的定义, 不是精度问题。
//
// ---------------------------------------------------------------------------
// (FT5) 频率轴
// ---------------------------------------------------------------------------
//   xi_k = k / (N*dx)               k = 0 .. N/2
//   xi_k = (k-N) / (N*dx)           k = N/2+1 .. N-1      (负频)
//
//   采样率 f_s = 1/dx; 可无歧义表示的最高频率是 f_s/2 (Nyquist)。
//   k = N/2 这一点落在 Nyquist 上, 只算正频一半 —— 实信号的谱在那里是实数。
//
// ---------------------------------------------------------------------------
// (FT6) 复杂度 (这是 FFT 存在的唯一理由)
// ---------------------------------------------------------------------------
//   DFT: O(N^2)     N=2^20 时约 1e12 次复乘 (分钟到小时量级)
//   FFT: O(N log N) 同规模约 2e7 次 (几十毫秒)
//   => 量级差 ~1e4。判据报"FFT 比 DFT 快"没有意义, 要报**这个比值随 N 的变化**。
//
// ---------------------------------------------------------------------------
// 符号表 (代码里出现的每个符号都在这里)
// ---------------------------------------------------------------------------
//   N        序列长度 (FFT 要求 N = 2^k)
//   M        第二个序列的长度 (卷积)
//   n        时域下标
//   k, j     频域下标 / 循环变量 (j 用作 General 循环变量)
//   m        卷积求和哑标
//   x_n      输入序列, 元素类型 Complex<T>
//   X_k      频谱
//   A_k, B_k 两序列的频谱
//   a ⊛ b    循环卷积;   a * b   线性卷积
//   L        补零后的长度, L = NextPowerOfTwo(N+M-1)
//   dx       采样间距 (Frequencies 参数, 默认 1)
//   f_s      采样率 = 1/dx
//   xi       频率 (cycles per unit length), 不是角频率
//   i        虚数单位, i^2 = -1
//   T        基域类型 (float / double / Dual / …)
//   w_N      N 次单位根 exp(-2*pi*i/N)
//   eps      机器精度 (numeric_limits<real_t>::epsilon())
//
// ---------------------------------------------------------------------------
// 踩坑 (症状 -> 原因)
// ---------------------------------------------------------------------------
//   · 结果差整数倍 N            -> 1/N 放错 (IFFT 里放两次 / 一次都没放)
//   · 结果"顺序乱了", N=8 起现形 -> 位反转漏了, 或只反转了一半
//   · N 小时 1e-15, N 变大跳 1e-10 -> 旋转因子用了递推而不是直接 cos/sin
//   · 卷积尾部少一项            -> 补零到 N 而不是 N+M-1, 或结果截成 N 项
//   · 小 N 全绿、大 N 红         -> 阈值写成绝对误差 (应相对 + 分母归一化)
//   · 实信号全对、复信号错       -> 只在实域测过; 共轭/相位问题实域免疫 (D7)
// ===========================================================================
