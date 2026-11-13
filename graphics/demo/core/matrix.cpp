// matrix.cpp -- core/matrix.hpp 验收 (哑容器: 构造 / 访问 / 白名单运算 / 契约)
//
// 判据清单 (判据先行):
//   ① 五个工厂 + initializer_list 的形状与元素正确
//   ② operator[](i) 给出行首指针且与 (i,j) 读写一致; at 越界抛 out_of_range
//   ③ 白名单运算 (+ - 标量乘 矩阵乘 Transpose Adjoint cwise*) 数值正确
//   ④ 不变量 Size() == Rows()*Cols(); 拷贝独立
//   ⑤ 契约: 尺寸不符 / 空 initializer / 行不等长 -> invalid_argument
//
// ---------------------------------------------------------------------------
// 判据边界表 (格式见 docs/standard/04-test-writing.md §4.3.1)
// ---------------------------------------------------------------------------
//   段 | 阈值     | 边界 / 病态输入                | 专抓什么错
//  ----|----------|--------------------------------|-----------------------------
//   A  | 精确     | 0x0 / 1x1 / 2x3 / Identity(0)  | 空矩阵分支、零维特判
//   B  | 精确     | 首行 / 末行 / 越界 i 与 j       | 行指针偏移算错 (i*cols)
//   C  | 1e-14    | 非方阵 / 标量 0 / 复域 Adjoint | 矩阵乘与逐元素混用、漏 conj
//   D  | 精确     | 大矩阵 / 拷贝后修改            | Size 与 rows*cols 脱节、浅拷贝
//   G  | 精确类型 | 2x2 vs 3x3 / 空 list / 行不等长 | 只比元素个数、不比行列
//
// 为什么 B 段必须测指针偏移: `operator[]` 返回 data + i*cols (即时派生),
// 若误写成 data + i (按行号而非元素数), 方阵下前两行仍可能"看起来对"。

#include "gtest_common.hpp"

#include "core/matrix.hpp"

#include <stdexcept>
#include <vector>

namespace
{

using Mat = Matrix<double>;
using CMat = Matrix<Complex<double>>;

// [A] 工厂与初始化列表
TEST(Matrix, A_Construction)
{
    const Mat z = Mat::Zero(2, 3);
    EXPECT_EQ(z.Rows(), 2);
    EXPECT_EQ(z.Cols(), 3);
    EXPECT_EQ(z.Size(), 6);
    for (int i = 0; i < z.Size(); ++i) EXPECT_EQ(z.Data()[i], 0.0);

    const Mat o = Mat::Ones(2, 2);
    for (int i = 0; i < o.Size(); ++i) EXPECT_EQ(o.Data()[i], 1.0);

    const Mat id = Mat::Identity(3);
    EXPECT_EQ(id.Rows(), 3);
    EXPECT_EQ(id.Cols(), 3);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) EXPECT_EQ(id(i, j), (i == j) ? 1.0 : 0.0);

    const Mat d = Mat::Diagonal(std::vector<double>{2.0, 3.0, 4.0});
    EXPECT_EQ(d(0, 0), 2.0);
    EXPECT_EQ(d(1, 1), 3.0);
    EXPECT_EQ(d(2, 2), 4.0);
    EXPECT_EQ(d(0, 1), 0.0);

    const Mat li = {{1.0, 2.0}, {3.0, 4.0}};
    EXPECT_EQ(li.Rows(), 2);
    EXPECT_EQ(li.Cols(), 2);
    EXPECT_EQ(li(0, 1), 2.0);
    EXPECT_EQ(li(1, 0), 3.0);

    // 空矩阵: 0x0, Size 为 0
    const Mat empty;
    EXPECT_EQ(empty.Rows(), 0);
    EXPECT_EQ(empty.Cols(), 0);
    EXPECT_EQ(empty.Size(), 0);
}

// [B] 访问: 行指针与越界
TEST(Matrix, B_AccessAndBounds)
{
    Mat a = {{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}};

    // (i,j) 与行指针必须一致 —— 抓 i*cols 偏移错误
    EXPECT_EQ(a(1, 0), 4.0);
    EXPECT_EQ(a[1][0], 4.0);
    EXPECT_EQ(a[1][2], 6.0);
    EXPECT_EQ(a[0][2], 3.0);

    a(0, 1) = 9.0;
    EXPECT_EQ(a[0][1], 9.0);

    EXPECT_EQ(a.at(1, 2), 6.0);
    EXPECT_EXACT_THROW((void)a.at(2, 0), std::out_of_range);
    EXPECT_EXACT_THROW((void)a.at(0, 3), std::out_of_range);
}

// [C] 白名单运算
TEST(Matrix, C_WhitelistedOps)
{
    const Mat a = {{1.0, 2.0}, {3.0, 4.0}};
    const Mat b = {{5.0, 6.0}, {7.0, 8.0}};

    const Mat sum = a + b;
    EXPECT_EQ(sum(0, 0), 6.0);
    EXPECT_EQ(sum(1, 1), 12.0);

    const Mat diff = b - a;
    EXPECT_EQ(diff(0, 0), 4.0);
    EXPECT_EQ(diff(1, 1), 4.0);

    const Mat scaled = a * 2.0;
    EXPECT_EQ(scaled(0, 1), 4.0);

    // operator* 是矩阵乘, 不是逐元素
    const Mat prod = a * b;
    EXPECT_NEAR(prod(0, 0), 19.0, 1e-14);   // 1*5 + 2*7
    EXPECT_NEAR(prod(0, 1), 22.0, 1e-14);   // 1*6 + 2*8

    const Mat t = a.Transpose();
    EXPECT_EQ(t(0, 1), 3.0);
    EXPECT_EQ(t(1, 0), 2.0);

    const Mat cw = a.cwiseProduct(b);
    EXPECT_EQ(cw(0, 0), 5.0);
    EXPECT_EQ(cw(1, 1), 32.0);

    // 复域: Adjoint 必须共轭转置, 不是单纯转置
    const CMat c = {{Complex<double>(1.0, 1.0), Complex<double>(2.0, 0.0)}};
    const CMat ch = c.Adjoint();
    EXPECT_EQ(ch.Rows(), 2);
    EXPECT_EQ(ch.Cols(), 1);
    EXPECT_NEAR(ch(0, 0).real, 1.0, 1e-14);
    EXPECT_NEAR(ch(0, 0).imag, -1.0, 1e-14);   // 漏 conj 会得到 +1
}

// [D] 不变量与深拷贝
TEST(Matrix, D_Invariants)
{
    const Mat big = Mat::Ones(17, 23);
    EXPECT_EQ(big.Size(), 17 * 23);
    EXPECT_EQ(big.Rows() * big.Cols(), big.Size());

    // 拷贝后修改互不影响
    Mat src = {{1.0, 2.0}, {3.0, 4.0}};
    Mat copy = src;
    copy(0, 0) = 99.0;
    EXPECT_EQ(src(0, 0), 1.0);
    EXPECT_EQ(copy(0, 0), 99.0);
}

// [G] 契约: 四类非法构造 / 运算
TEST(Matrix, G_ContractThrows)
{
    // 1. vector 尺寸与 m*n 不符
    EXPECT_EXACT_THROW((void)Mat(2, 3, std::vector<double>{1.0, 2.0}), std::invalid_argument);

    // 2. 空 initializer_list
    const std::initializer_list<std::initializer_list<double>> empty{};
    EXPECT_EXACT_THROW((void)Mat(empty), std::invalid_argument);

    // 3. 行不等长
    EXPECT_EXACT_THROW((void)Mat({{1.0, 2.0}, {3.0}}), std::invalid_argument);

    // 4. 逐元素运算形状不符
    const Mat a = {{1.0, 2.0}, {3.0, 4.0}};
    const Mat b = {{1.0, 2.0, 3.0}};
    EXPECT_EXACT_THROW((void)(a + b), std::invalid_argument);

    // 5. 矩阵乘维度不符
    EXPECT_EXACT_THROW((void)(a * b), std::invalid_argument);
}

}  // namespace
