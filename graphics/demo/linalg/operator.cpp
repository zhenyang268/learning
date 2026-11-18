// operator.cpp -- linalg/operator.hpp 验收 (Frobenius 内积 Dot / 范数 Abs2)
//
// 判据清单 (判据先行):
//   ① Dot(a,b) = sum conj(a_i)·b_i, 与手算一致 (实/复各一遍)
//   ② Abs2(m) = ||m||_F^2, 且 Dot(m,m) 的实部 = Abs2(m)、虚部 = 0
//   ③ 形状不匹配 -> std::invalid_argument (精确类型)
//
// ---------------------------------------------------------------------------
// 判据边界表 (格式见 docs/standard/04-test-writing.md §4.3.1)
// ---------------------------------------------------------------------------
//   段 | 阈值     | 边界 / 病态输入              | 专抓什么错
//  ----|----------|------------------------------|-----------------------------
//   A  | 1e-14    | 2x2 / 3x4 非方阵             | 求和顺序、漏元素
//   B  | 1e-14    | 复矩阵 (conj 只在第一个参数)  | conj 漏写 / 写错一侧
//   C  | 精确     | 零矩阵 / 1x1 / 1x4           | 空和、退化形状
//   G  | 精确类型 | 2x2 vs 3x3；2x2 vs 1x4       | 只比元素个数、不比行列
//
// 为什么 G 的第二条必须测: 2x2 与 1x4 的 Size() 都是 4,
// 只查 size 的实现会静默通过, 而 Dot 的契约要求形状也相同。

#include "gtest_common.hpp"

#include "linalg/operator.hpp"

#include <stdexcept>

namespace
{

using Mat = Matrix<double>;
using CMat = Matrix<Complex<double>>;

// [A] 实域：内积与范数
TEST(Operator, A_RealDotAndAbs2)
{
    const Mat a = {{1.0, 2.0}, {3.0, 4.0}};
    const Mat b = {{5.0, 6.0}, {7.0, 8.0}};

    // 手算: 1*5 + 2*6 + 3*7 + 4*8 = 70
    EXPECT_NEAR(Dot(a, b), 70.0, 1e-14);
    // ||a||_F^2 = 1 + 4 + 9 + 16 = 30
    EXPECT_NEAR(Abs2(a), 30.0, 1e-14);
    EXPECT_NEAR(Dot(a, a), Abs2(a), 1e-14);

    // 非方阵: 元素按扁平行主序累加, 与行列无关
    const Mat r = {{1.0, 2.0, 3.0, 4.0}};
    const Mat s = {{4.0, 3.0, 2.0, 1.0}};
    EXPECT_NEAR(Dot(r, s), 20.0, 1e-14);
}

// [B] 复域：共轭只作用在第一个参数
TEST(Operator, B_ComplexDotConjugatesFirstArg)
{
    // a = [1+i, 2], b = [1-i, 3]
    // Dot = conj(1+i)*(1-i) + conj(2)*3 = (1-i)(1-i) + 6 = -2i + 6
    // 取 a 与自身: Dot(a,a) = |1+i|^2 + |2|^2 = 2 + 4 = 6, 虚部 0
    const CMat a = {{Complex<double>(1.0, 1.0), Complex<double>(2.0, 0.0)}};

    const auto self = Dot(a, a);
    EXPECT_NEAR(self.real, 6.0, 1e-14);
    EXPECT_NEAR(self.imag, 0.0, 1e-14);
    EXPECT_NEAR(Abs2(a), 6.0, 1e-14);

    // 非对称性: Dot(a,b) != Dot(b,a) 的虚部符号相反
    const CMat b = {{Complex<double>(1.0, -1.0), Complex<double>(3.0, 0.0)}};
    const auto ab = Dot(a, b);
    const auto ba = Dot(b, a);
    EXPECT_NEAR(ab.real, ba.real, 1e-14);
    EXPECT_NEAR(ab.imag, -ba.imag, 1e-14);
}

// [C] 退化与病态形状
TEST(Operator, C_DegenerateShapes)
{
    const Mat z = Mat::Zero(3, 4);
    EXPECT_EQ(Abs2(z), 0.0);
    EXPECT_EQ(Dot(z, z), 0.0);

    const Mat one = {{2.5}};
    EXPECT_NEAR(Abs2(one), 6.25, 1e-14);

    const Mat col = {{1.0}, {2.0}, {3.0}};
    EXPECT_NEAR(Abs2(col), 14.0, 1e-14);
}

// [G] 契约：形状不匹配抛精确类型
TEST(Operator, G_ShapeMismatchThrows)
{
    const Mat a = {{1.0, 2.0}, {3.0, 4.0}};
    const Mat b = {{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}, {7.0, 8.0, 9.0}};
    EXPECT_EXACT_THROW((void)Dot(a, b), std::invalid_argument);

    // 元素个数相同但形状不同 (2x2 vs 1x4): 契约要求形状也相同, 必须抛
    const Mat c = {{1.0, 2.0, 3.0, 4.0}};
    EXPECT_EXACT_THROW((void)Dot(a, c), std::invalid_argument);
}

}  // namespace
