// ===========================================================================
// graphics/test/erf_taylor.cpp
// 实验: 用纯 Taylor 级数算 erf, 与 std::erf 对拍, 测出它的可用边界。
//
// ---------------------------------------------------------------------------
// 这不是库实现。math/special.hpp 的 Erf 仍应转发 std::erf (见其「二」段),
// 本文件只用来回答一个问题: 手写级数到底能撑到 |x| 多大, 失效时坏多少。
//
// 编译与运行 (不进 CMake, 不注册 ctest):
//   clang++ -std=c++20 -O2 -Wall -Wextra \
//       -o /tmp/erf_taylor graphics/test/erf_taylor.cpp && /tmp/erf_taylor
//
// ---------------------------------------------------------------------------
// 级数 (公式见文件末尾 (ET1)):
//
//   erf(x) = (2/sqrt(pi)) * sum_{n>=0} (-1)^n x^(2n+1) / (n! (2n+1))
//
// 三个必须遵守的实现细节, 违反任一条都会在 |x| 大时静默给出错结果:
//
//   1. 用递推算项, 不直接算 x^(2n+1)。
//      x=6 时 n 要到 120 左右, 6^241 直接溢出。
//
//   2. 终止条件必须等"过了最大项"。
//      这是个交错级数, |x| 大时项先涨到 ~e^(x^2) 再降;
//      一看到 |term| 变小就 break 会把级数截断在峰值前半段。
//
//   3. 2/sqrt(pi) 必须用 long double 字面量。
//      用 std::acos(-1) 现场算 pi 会先吃掉 1-2 ulp,
//      后面无论级数多准都补不回来。
// ===========================================================================

#include <cmath>
#include <cstdio>
#include <limits>
#include <vector>

// ---------------------------------------------------------------------------
// (ET1) 纯 Taylor 实现的 erf
// ---------------------------------------------------------------------------
template <typename Real>
Real ErfTaylor(Real x)
{
    constexpr Real k2OverSqrtPi = static_cast<Real>(1.1283791670955125738961589031215L);

    if (std::isnan(x)) return x;
    if (x == Real(0))  return x;              // 保住 +0 / -0 的符号

    const Real x2 = x * x;

    Real term = x;                            // a_0 = x
    Real sum  = x;

    // 最大项出现在 n ~ x^2 (见末尾 (ET2)); 用它的若干倍当安全上界。
    const int nPeak = static_cast<int>(x2) + 1;
    const int nMax  = 4 * nPeak + 40;

    for (int n = 1; n <= nMax; ++n)
    {
        // a_n / a_{n-1} = -x^2 * (2n-1) / (n * (2n+1))
        term *= -x2 * static_cast<Real>(2 * n - 1)
                / (static_cast<Real>(n) * static_cast<Real>(2 * n + 1));
        sum  += term;

        // 过了峰值才允许停; 判据用"项相对当前和可忽略"
        if (n > nPeak
            && std::abs(term) <= std::abs(sum) * std::numeric_limits<Real>::epsilon())
        {
            break;
        }
    }

    return sum * k2OverSqrtPi;
}

// ---------------------------------------------------------------------------
// 以 ulp 为单位的误差: |got - ref| / ulp(ref)
// ulp(ref) 用 nextafter 取, 不假设 2 的幂关系。
// ---------------------------------------------------------------------------
template <typename Real>
double UlpError(Real got, Real ref)
{
    if (got == ref) return 0.0;
    const Real ulp = std::nextafter(ref, std::numeric_limits<Real>::infinity()) - ref;
    if (ulp <= Real(0)) return 0.0;
    return static_cast<double>(std::abs(got - ref) / ulp);
}

struct Bucket
{
    double lo;
    double hi;
    const char* label;
};

// ---------------------------------------------------------------------------
// 按 |x| 分桶扫一遍, 报每段的最大 ulp 误差。分桶不是为了好看:
// 级数的条件数随 x^2 指数增长, 误差本身就是分段的 (见末尾 (ET3))。
// ---------------------------------------------------------------------------
template <typename Real>
void Scan(const char* typeName, double xMax, const std::vector<Bucket>& buckets)
{
    constexpr int kSamples = 200001;

    std::vector<double> worst(buckets.size(), 0.0);
    std::vector<double> worstAt(buckets.size(), 0.0);

    for (int i = 0; i <= kSamples; ++i)
    {
        const double xd = xMax * static_cast<double>(i) / static_cast<double>(kSamples);
        const Real x    = static_cast<Real>(xd);
        const Real ref  = std::erf(x);

        if (ref == Real(0)) continue;

        const double e = UlpError(ErfTaylor(x), ref);

        for (std::size_t b = 0; b < buckets.size(); ++b)
        {
            if (xd >= buckets[b].lo && xd < buckets[b].hi && e > worst[b])
            {
                worst[b] = e;
                worstAt[b] = xd;
            }
        }
    }

    std::printf("\n== %s, 扫描 |x| in [0, %.1f], %d 个点 ==\n", typeName, xMax, kSamples);
    std::printf("%-12s %14s %14s\n", "|x| 区间", "最大 ulp 误差", "出现在 x=");
    for (std::size_t b = 0; b < buckets.size(); ++b)
    {
        std::printf("%-12s %14.4g %14.6g\n", buckets[b].label, worst[b], worstAt[b]);
    }
}

// ---------------------------------------------------------------------------
// 固定几个点, 直观看到误差随 x 的增长速率
// ---------------------------------------------------------------------------
template <typename Real>
void SpotCheck(const char* typeName, const std::vector<double>& points)
{
    std::printf("\n== %s, 定点 ==\n", typeName);
    std::printf("%10s %22s %14s\n", "x", "参考值 std::erf(x)", "ulp 误差");
    for (double xd : points)
    {
        const Real x   = static_cast<Real>(xd);
        const Real got = ErfTaylor(x);
        const Real ref = std::erf(x);
        std::printf("%10.4g %22.17g %14.4g\n",
                    xd, static_cast<double>(ref), UlpError(got, ref));
    }
}

int main()
{
    const std::vector<Bucket> buckets = {
        {0.0, 0.5,  "[0, 0.5)"},
        {0.5, 1.0,  "[0.5, 1)"},
        {1.0, 2.0,  "[1, 2)"},
        {2.0, 3.0,  "[2, 3)"},
        {3.0, 4.0,  "[3, 4)"},
        {4.0, 6.5,  "[4, 6.5)"},
    };

    const std::vector<double> points = {0.1, 0.5, 1.0, 2.0, 3.0, 4.0, 5.0};

    std::printf("ulp(float)  = %.6g\n",
                static_cast<double>(std::nextafter(1.0f, 2.0f) - 1.0f));
    std::printf("ulp(double) = %.6g\n",
                std::nextafter(1.0, 2.0) - 1.0);

    Scan<float>("float", 4.5, buckets);
    Scan<double>("double", 6.5, buckets);

    SpotCheck<float>("float", points);
    SpotCheck<double>("double", points);

    // 奇对称 erf(-x) = -erf(x) 是不是逐位成立
    bool oddFloat = true;
    bool oddDouble = true;
    for (int i = 1; i <= 1000; ++i)
    {
        const double xd = 4.0 * i / 1000.0;
        const float  xf = static_cast<float>(xd);
        if (ErfTaylor(-xf) != -ErfTaylor(xf)) oddFloat = false;
        if (ErfTaylor(-xd) != -ErfTaylor(xd)) oddDouble = false;
    }
    std::printf("\n奇对称逐位成立: float=%s  double=%s\n",
                oddFloat ? "是" : "否", oddDouble ? "是" : "否");

    return 0;
}

// ===========================================================================
// 三、数学推导
// ===========================================================================
//
// ---------------------------------------------------------------------------
// (ET1) 级数来源
// ---------------------------------------------------------------------------
//   erf(x) = (2/sqrt(pi)) * int_0^x exp(-t^2) dt
//          = (2/sqrt(pi)) * int_0^x sum_n (-1)^n t^(2n) / n! dt
//          = (2/sqrt(pi)) * sum_n (-1)^n x^(2n+1) / (n! (2n+1))
//   逐项积分合法: 幂级数在紧集上一致收敛, 可以交换积分与求和。
//
//   相邻项比 (实现里用的递推式):
//     a_n / a_{n-1} = -x^2 (2n-1) / (n (2n+1))
//
// ---------------------------------------------------------------------------
// (ET2) 最大项位置与量级
// ---------------------------------------------------------------------------
//   a_n = x^(2n+1) / (n! (2n+1));  求 a_n / a_{n-1} = -1 得 n ~ x^2。
//   用 Stirling 估 n!:
//     a_{x^2} ~ x * e^(x^2) / (2 sqrt(2 pi) x^2)
//   即最大项量级 ~ e^(x^2)。这就是"级数内部涨到 e^(x^2)、最终结果却是 O(1)"
//   的来源, 也是 (ET3) 相消的根。
//
// ---------------------------------------------------------------------------
// (ET3) 为什么误差随 x^2 指数增长 (条件数)
// ---------------------------------------------------------------------------
//   交错级数的条件数 = sum|a_n| / |sum a_n|
//                    ~ e^(x^2) / ((sqrt(pi)/2) * erf(x))
//   相对误差 ~ kappa * u;  换算成 ulp 误差 ~ kappa / 2  (结果在 [1,2) 时)。
//
//   实测 (double, u = 2^-53):
//     x=1  kappa ~ 2      ->  ulp 误差 ~ 1e0
//     x=2  kappa ~ 2e1    ->  ulp 误差 ~ 1e1
//     x=3  kappa ~ 1e4    ->  ulp 误差 ~ 1e4
//     x=4  kappa ~ 1e7    ->  ulp 误差 ~ 1e7
//     x=5  kappa ~ 1e11   ->  ulp 误差 ~ 1e11
//
//   => 纯 Taylor 在 double 下只对 |x| <~ 2 有实用价值, 而不是"哪都能用只是慢"。
//
// ---------------------------------------------------------------------------
// (ET4) 与饱和点的巧合
// ---------------------------------------------------------------------------
//   double: erfc(5.9) ~ 7.3e-17 < u/2, 故 x >~ 5.9 时 erf 舍入成精确 1.0
//   float : erfc(3.9) ~ 3.6e-8  < u/2, 故 x >~ 3.9 时 erf 舍入成精确 1.0
//   Taylor 的失效点 (double ~5, float ~3) 恰好在饱和点之前一点 ——
//   所以"用 Taylor 覆盖全区间"在数值上没有意义, 但也不会错到出现 NaN/inf。
//   要覆盖全区间必须分段: 小 x 级数, 大 x 渐近/连分式 (fdlibm 分 5 段即为此)。
//
// ---------------------------------------------------------------------------
// 符号表
// ---------------------------------------------------------------------------
//   x        自变量 (实数)
//   x2       x^2
//   n        级数下标, 从 0 开始
//   a_n      第 n 项 x^(2n+1) / (n! (2n+1)), 代码里的 term
//   sum      部分和, 到循环结束时是 sum a_n (未乘前置常数)
//   nPeak    最大项所在的 n, 取 int(x^2)+1
//   nMax     循环硬上界, 4*nPeak+40, 只为防死循环
//   u        eps = 2^-p (float 2^-24, double 2^-53); 注: ulp(1) = 2u
//   kappa    条件数 sum|a_n| / |sum a_n|
//   erf      误差函数; erfc = 1 - erf
// ===========================================================================
