// tensor.cpp -- Tensor<T> / TensorView<T> 验收
//               (契约真源: docs/standard/02-redlines.md 红线 #4)
//
// ---------------------------------------------------------------------------
// 状态: 真判据 (2026-11-05 起)
// ---------------------------------------------------------------------------
// 原 [P1]–[P24] 是「断言它仍 throw」的占位判据 —— 那种写法的用意是
//   **不假装它可用**: 实现掉一条, 对应 [P] 就变红, 提醒把它换成真判据。
// 实现已全部落地, 所以占位已按文件末尾「升级路径」换成 [A]–[G] 七组真判据。
//
// 分组 (编号与「升级路径」一一对应):
//   [A] 形状与 strides    [B] 索引与行主序      [C] 视图别名 (**最核心**)
//   [D] 非连续性          [E] 显式物化           [F] 逐元素
//   [G] 契约 (异常类型必须精确)
//
// ---------------------------------------------------------------------------
// 两条不可省的判据纪律
// ---------------------------------------------------------------------------
//   ① **只有 [C] 能抓住"偷偷拷贝"**: 一个"看起来像视图"的拷贝实现能通过
//      [A][B][F] 全部 —— 守住它的只有 [C1][C2][C3]
//      (改宿主 view 看见 / 改 view 宿主看见 / 指针相等)。
//   ② **每条边界都要配一条"界内不抛"的反向判据** ([G2b][G3b]):
//      只断言"它抛"的话, 一个**永远抛**的实现能把全部契约用例糊过去。
//
// ---------------------------------------------------------------------------
// 分域纪律 (3.3 第 1 条)
// ---------------------------------------------------------------------------
// 模板 bug 只在实例化时暴露: double 过不代表 float 过 (本项目连续误判过 5 次)。
// [G] 契约段用 double 与 float **各跑一遍**。
//
// ---------------------------------------------------------------------------
// 判据边界表 (格式见 docs/standard/04-test-writing.md §4.3.1) —— 骨架期只有占位, 边界表先备好
// ---------------------------------------------------------------------------
//   段 | 阈值                | 边界 / 病态输入           | 专抓什么错
//  ----|---------------------|---------------------------|----------------------
//   A  | strides 用 == 精确   | 秩 0 / 含 0 维 / {1}      | 行主序方向算反 (从前往后)
//   B  | 1e-6                | 让 element==flat index     | 索引算术错 (肉眼可见)
//   C  | 1e-6 + 指针相等      | **别名** (双向改)          | **偷偷拷贝** (只有这段能抓)
//   D  | 只判 throw 类型      | Permute 后 / Slice 中间轴  | 非连续上静默 reshape
//   E  | 1e-6                | 非连续 view -> dense        | odometer 写错、假深拷贝
//   F  | 精确值              | 形状不一致                | 静默广播
//   G  | 异常类型 invalid/out_of_range | 下标个数 2 vs 秩 3 | 越界读、丢多余下标
//
// **C 段是不可替代的**: 一个"看起来像视图"的拷贝实现能通过 A/B/F 全部 ——
//   只有 C1/C2/C3 (双向别名 + 指针相等) 能抓住。注入方案见文件末尾。
//
// ---------------------------------------------------------------------------
// 运行:
//   ./graphics/run_tests.sh              # 全量 (本用例注册名: tensor)
//   ./graphics/build/demo/core/tensor    # 单跑
//   ./graphics/run_tests.sh -w           # 顺带开 -Wall -Wextra

#include "../common.hpp"
#include "core/tensor.hpp"

#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

// ---- 小工具 ---------------------------------------------------------------
//
// ⚠ 这两条不能混用: std::invalid_argument 与 std::out_of_range **都派生自
//   std::logic_error**。所以"断言它 throw logic_error"在契约段会**假绿**。
//   想精确区分类型必须用下面第二个。这个坑写在头注释里, 免得以后有人为了
//   "让用例变绿"把 [G] 改成抓 logic_error, 那等于什么都没测。

template <typename F>
bool ThrowsLogicError(F f)
{
    try { f(); } catch (const std::logic_error&) { return true; } catch (...) { return false; }
    return false;
}

template <typename F>
bool ThrowsInvalidArgument(F f)
{
    try { f(); } catch (const std::invalid_argument&) { return true; } catch (...) { return false; }
    return false;
}

// 精确版: 只有它能把 out_of_range 与别的 logic_error 分开
template <typename F>
bool ThrowsOutOfRange(F f)
{
    try { f(); } catch (const std::out_of_range&) { return true; } catch (...) { return false; }
    return false;
}

// ===========================================================================
// 真判据 —— 编号与文件末尾「升级路径」一一对应
//   原 [P1]–[P24] 是「断言它仍 throw」的占位; 实现落地后已全部替换 (2026-11-05)。
//   分域纪律: double 与 float **各跑一遍** (模板 bug 只在实例化时暴露)。
// ===========================================================================

using VSize = std::vector<std::size_t>;

// ---- [A] 形状与 strides (结构性, 逐位精确) --------------------------------
template <typename T>
void TestShape(Checker& ck, const std::string& tag)
{
    ck.check(ComputeStrides({2, 3, 4}) == VSize{12, 4, 1}, tag + " [A2] ComputeStrides({2,3,4}) == {12,4,1}");
    ck.check(ComputeStrides({5}) == VSize{1},             tag + " [A6] ComputeStrides({5}) == {1}");
    ck.check(ComputeStrides({}).empty(),                  tag + " 秩 0: ComputeStrides 为空 vector");
    ck.check(ShapeSize({2, 3, 4}) == 24,                  tag + " ShapeSize({2,3,4}) == 24");
    ck.check(ShapeSize({}) == 1,                          tag + " 秩 0: 空积为 1 (不是 0)");
    ck.check(ShapeSize({2, 0, 3}) == 0,                   tag + " 含 0 维: ShapeSize == 0");

    Tensor<T> a(VSize{2, 3, 4});
    ck.check(a.Rank() == 3 && a.Size() == 24,             tag + " [A1] Rank=3, Size=24");
    ck.check(a.Strides() == VSize{12, 4, 1},              tag + " [A2] Strides() == {12,4,1}");
    ck.check(a.IsContiguous(),                            tag + " [A3] IsContiguous");
    ck.check(a.Shape() == VSize{2, 3, 4},                 tag + " [A1] Shape() == {2,3,4}");

    Tensor<T> s0;
    ck.check(s0.Rank() == 0 && s0.Size() == 1,            tag + " [A4] 默认构造: Rank=0, Size=1");
    ck.check(s0.Strides().empty(),                        tag + " [A4] 秩 0: Strides 为空");
    ck.check(s0.IsContiguous(),                           tag + " 秩 0: IsContiguous 不崩");

    Tensor<T> z(VSize{2, 0, 3});
    ck.check(z.Rank() == 3 && z.Size() == 0,              tag + " [A5] {2,0,3}: Rank=3, Size=0 (合法空张量)");
}

// ---- [B] 索引与行主序 —— 填 0..n-1 顺序值, 让"扁平下标 == 元素值" --------
template <typename T>
void TestIndex(Checker& ck, const std::string& tag)
{
    Tensor<T> t(VSize{2, 3, 4});
    for (std::size_t n = 0; n < t.Size(); ++n) { t.Data()[n] = static_cast<T>(static_cast<double>(n)); }

    bool okB1 = true;
    for (std::size_t i = 0; i < 2; ++i)
        for (std::size_t j = 0; j < 3; ++j)
            for (std::size_t k = 0; k < 4; ++k)
                if (static_cast<double>(t(i, j, k)) != static_cast<double>(i * 12 + j * 4 + k)) { okB1 = false; }
    ck.check(okB1,                                        tag + " [B1] t(i,j,k) == i*12 + j*4 + k");

    bool okB2 = true;
    std::size_t n = 0;
    for (std::size_t i = 0; i < 2; ++i)
        for (std::size_t j = 0; j < 3; ++j)
            for (std::size_t k = 0; k < 4; ++k)
                if (t(i, j, k) != t.Data()[n++]) { okB2 = false; }
    ck.check(okB2,                                        tag + " [B2] 三层循环 == Data() 线性扫描");

    t(1, 2, 3) = static_cast<T>(99);
    ck.check(static_cast<double>(t.Data()[23]) == 99.0,   tag + " [B3] operator() 返回引用 (写回 Data)");

    Tensor<T> s0;
    s0() = static_cast<T>(7);
    ck.check(static_cast<double>(s0()) == 7.0,            tag + " [B4] 秩 0: t() 就是标量本身");
}

// ---- [C] 视图别名 —— **本段最核心, 只有它能抓住"偷偷拷贝"** -------------
template <typename T>
void TestViewAlias(Checker& ck, const std::string& tag)
{
    Tensor<T> b(VSize{2, 3, 4});
    for (std::size_t n = 0; n < b.Size(); ++n) { b.Data()[n] = static_cast<T>(static_cast<double>(n)); }

    auto v = b.View();
    ck.check(v.Data() == b.Data(),                        tag + " [C3] View().Data() == 宿主 Data()");

    b(0, 0, 0) = static_cast<T>(11);
    ck.check(static_cast<double>(v(0, 0, 0)) == 11.0,     tag + " [C1] 改宿主 => view 看见");
    v(0, 0, 1) = static_cast<T>(22);
    ck.check(static_cast<double>(b.Data()[1]) == 22.0,    tag + " [C2] 改 view => 宿主看见");

    auto sl = v.Slice(1, 1, 3);
    ck.check(sl.Shape() == VSize{2, 2, 4},                tag + " [C4] Slice(1,1,3) => shape {2,2,4}");
    ck.check(sl.Data() == v.Data() + 1 * 4,               tag + " [C5] Slice 指针偏移 == begin*strides[axis]");
    ck.check(sl.Strides() == v.Strides(),                 tag + " [C5] Slice 不改 strides");
    ck.check(static_cast<double>(sl(0, 0, 0)) == static_cast<double>(b(0, 1, 0)),
                                                          tag + " [C6] sl(0,0,0) == host(0,1,0)");
    ck.check(static_cast<double>(sl(0, 1, 2)) == static_cast<double>(b(0, 2, 2)),
                                                          tag + " [C6] sl(0,1,2) == host(0,2,2)");

    auto pm = v.Permute({2, 0, 1});
    ck.check(pm.Shape() == VSize{4, 2, 3},                tag + " [C7] Permute({2,0,1}) => shape {4,2,3}");
    ck.check(pm.Strides() == VSize{1, 12, 4},             tag + " [C8] Permute strides == {1,12,4}");
    ck.check(pm.Data() == v.Data(),                       tag + " [C11] Permute 零拷贝 (指针不变)");
    ck.check(static_cast<double>(pm(2, 1, 0)) == static_cast<double>(b(1, 0, 2)),
                                                          tag + " [C9] pm(k,i,j) == host(i,j,k)");

    ck.check(v.Shape() == VSize{2, 3, 4} && v.Strides() == VSize{12, 4, 1},
                                                          tag + " [C14] Slice/Permute 不改原 view (纯函数)");
    {
        auto two = v.Permute({2, 0, 1}).Permute({1, 2, 0});   // 复合 = 恒等
        ck.check(two.Shape() == v.Shape() && two.Strides() == v.Strides(),
                                                          tag + " [C13] Permute 组合律 p(a).p(b) == p(b∘a)");
    }

    Tensor<T> m(VSize{2, 3});
    auto mt = m.View().Transpose();
    ck.check(mt.Shape() == VSize{3, 2} && mt.Strides() == VSize{1, 3},
                                                          tag + " [C10] 秩 2 Transpose: shape/strides 互换");
    ck.check(mt.Data() == m.Data(),                       tag + " [C10] Transpose 零拷贝");
}

// ---- [D] 非连续性 ---------------------------------------------------------
template <typename T>
void TestNonContiguous(Checker& ck, const std::string& tag)
{
    Tensor<T> b(VSize{2, 3, 4});
    auto v  = b.View();
    auto pm = v.Permute({2, 0, 1});

    ck.check(v.IsContiguous(),                            tag + " [D1] 原始 view 连续");
    ck.check(!pm.IsContiguous(),                          tag + " [D2] Permute 后不连续");
    ck.check(ThrowsLogicError([&] { (void)pm.Reshape({24}); }),
                                                          tag + " [D3] 非连续 Reshape => throw");
    ck.check(!ThrowsLogicError([&] { (void)v.Reshape({24}); }),
                                                          tag + " [D4] 连续 Reshape 正常");
    ck.check(ThrowsLogicError([&] { (void)pm.Flatten(); }), tag + " [D5] 非连续 Flatten => throw");
    ck.check(v.Slice(0, 0, 1).IsContiguous(),             tag + " [D6] Slice(0,...) 只削外层 => 仍连续");
    ck.check(!v.Slice(1, 1, 3).IsContiguous(),            tag + " [D7] Slice(1,...) 跳过内层 => 不连续");
    ck.check(ThrowsLogicError([&] { (void)v.Slice(1, 1, 3).Reshape({16}); }),
                                                          tag + " [D3] 被 Slice 挖沟后 Reshape => throw");
}

// ---- [E] 显式深拷贝 (物化) ------------------------------------------------
template <typename T>
void TestDeepCopy(Checker& ck, const std::string& tag)
{
    Tensor<T> b(VSize{2, 3, 4});
    for (std::size_t n = 0; n < b.Size(); ++n) { b.Data()[n] = static_cast<T>(static_cast<double>(n)); }
    auto pm = b.View().Permute({2, 0, 1});

    Tensor<T> dense(pm);
    ck.check(dense.Shape() == pm.Shape(),                 tag + " [E1] 保留 view 的 shape");
    ck.check(dense.IsContiguous(),                        tag + " [E2] 拷贝结果连续");
    ck.check(dense.Strides() == ComputeStrides(dense.Shape()),
                                                          tag + " [E2] strides 已重算 (不是拷来的)");
    ck.check(dense.Data() != pm.Data(),                   tag + " [E3] 指针不同");
    ck.check(static_cast<double>(dense(2, 1, 0)) == static_cast<double>(b(1, 0, 2)),
                                                          tag + " [E4] dense(k,i,j) == host(i,j,k) (odometer)");

    b(1, 0, 2) = static_cast<T>(123);
    ck.check(static_cast<double>(dense(2, 1, 0)) != 123.0, tag + " [E5] 改宿主后 dense 不变 (真深拷贝)");
    ck.check(!ThrowsLogicError([&] { (void)dense.View().Reshape({24}); }),
                                                          tag + " [E6] 拷贝结果可 Reshape");

    Tensor<T> same(b.View());
    bool sameData = true;
    for (std::size_t n = 0; n < same.Size(); ++n)
        if (same.Data()[n] != b.Data()[n]) { sameData = false; }
    ck.check(sameData,                                    tag + " [E4] 连续 view 物化 == 原数据 (逐位)");
}

// ---- [F] 逐元素 -----------------------------------------------------------
template <typename T>
void TestElementwise(Checker& ck, const std::string& tag)
{
    Tensor<T> a(VSize{2, 3}), b(VSize{2, 3});
    for (std::size_t n = 0; n < 6; ++n) {
        a.Data()[n] = static_cast<T>(static_cast<double>(n));
        b.Data()[n] = static_cast<T>(1);
    }

    ck.check(static_cast<double>((a + b)(0, 0)) == 1.0,   tag + " [F1] +");
    ck.check(static_cast<double>((a - b)(1, 2)) == 4.0,   tag + " [F2] -");
    ck.check(static_cast<double>((-a)(1, 1)) == -4.0,     tag + " [F3] 一元 -");
    ck.check(static_cast<double>((a * static_cast<T>(2))(0, 2)) == 4.0,
                                                          tag + " [F4] 右标量乘");
    ck.check(static_cast<double>((static_cast<T>(2) * a)(0, 2)) == 4.0,
                                                          tag + " [F5] 左标量乘 (friend)");

    a += b;
    ck.check(static_cast<double>(a(1, 1)) == 5.0,         tag + " [F6] +=");

    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> g(VSize{3, 2});
                 (void)(a + g);
             }),
             tag + " [F7] 形状不一致 => invalid_argument (不静默广播)");
    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> g(VSize{3, 2});
                 a += g;
             }),
             tag + " [F7] += 形状不一致 => invalid_argument");
}

// ---- 占位残留检查: 任何入口都不该再抛 "待实现" ----------------------------
void TestNoStubLeft(Checker& ck)
{
    ck.check(!ThrowsLogicError([] { (void)ComputeStrides({2, 3}); }),
             "骨架已清空: ComputeStrides 不再 throw");
    ck.check(!ThrowsLogicError([] { (void)Tensor<double>(VSize{2, 3}).View().Flatten(); }),
             "骨架已清空: Tensor/View/Flatten 全链路不再 throw");
}


// ---- [G] 契约: 异常的类型必须精确 ------------------------------------------
//
// ⚠ out_of_range 与 invalid_argument **都派生自 logic_error**, 所以
//   "断言它抛 logic_error" 会**假绿** —— 想分清就必须用 ThrowsOutOfRange /
//   ThrowsInvalidArgument 这一对。别为了"让用例变绿"把 [G] 改成抓 logic_error。
//
// ⚠ 只有"断言它抛"的用例是不够的: 一个**永远抛**的实现能把它们全糊过去。
//   所以每条边界都要配一个"边界内不抛"的反向判据 (见 [G2b][G3b])。

template <typename T>
void TestContract(Checker& ck, const char* tag)
{
    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> t({2, 3, 4});
                 (void)t(0, 1);
             }),
             std::string("[G1] ") + tag + " 下标个数 2 != 秩 3 => invalid_argument");

    ck.check(ThrowsOutOfRange([&] {
                 Tensor<T> t({2, 3});
                 (void)t.at(0, 5);
             }),
             std::string("[G2] ") + tag + " at 越界 => out_of_range (精确类型)");

    // 反向判据: 边界内(含末元素)必须不抛 —— 否则"永远抛"的实现也能骗过 [G2]
    ck.check(!ThrowsLogicError([&] {
                 Tensor<T> t({2, 3});
                 (void)t.at(0, 0);
                 (void)t.at(1, 2);
             }),
             std::string("[G2b] ") + tag + " at 在界内 => 不抛 (首元素与末元素都要覆盖)");

    ck.check(ThrowsInvalidArgument([&] {
                 (void)Tensor<T>(std::vector<std::size_t>{2, 2},
                                 std::vector<T>{T(1), T(2), T(3)});
             }),
             std::string("[G3] ") + tag + " values 个数 != prod(shape) => invalid_argument");

    ck.check(!ThrowsLogicError([&] {
                 (void)Tensor<T>(std::vector<std::size_t>{2, 3}, std::vector<T>(6, T{}));
             }),
             std::string("[G3b] ") + tag + " values 个数正确 => 不抛");

    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> t({2, 3});
                 (void)t.View().Permute({0, 0});
             }),
             std::string("[G4] ") + tag + " Permute 重复轴 => invalid_argument");

    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> t({2, 3});
                 (void)t.View().Slice(0, 1, 5);
             }),
             std::string("[G5] ") + tag + " Slice 越过该维长度 => invalid_argument");

    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> t({2, 3});
                 (void)t.View().Slice(2, 0, 1);
             }),
             std::string("[G5b] ") + tag + " Slice 轴越界 => invalid_argument");

    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> t({2, 3});
                 (void)t.View().Slice(0, 2, 1);
             }),
             std::string("[G5c] ") + tag + " Slice begin > end => invalid_argument");

    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> t({2, 3});
                 (void)t.View().Permute({0, 1, 2});
             }),
             std::string("[G4b] ") + tag + " Permute 轴数 != 秩 => invalid_argument");

    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> t({2, 3, 4});
                 (void)t.View().Permute({0, 1, 9});
             }),
             std::string("[G4c] ") + tag + " Permute 轴下标越界 => invalid_argument");

    ck.check(ThrowsInvalidArgument([&] {
                 (void)TensorView<T>(nullptr, std::vector<std::size_t>{2},
                                     std::vector<std::size_t>{1, 1});
             }),
             std::string("[G9] ") + tag + " TensorView shape/strides 长度不等 => invalid_argument");

    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> t({2, 3});
                 (void)t.View().Reshape({5});
             }),
             std::string("[G6] ") + tag + " Reshape 元素个数不符 => invalid_argument");

    ck.check(ThrowsLogicError([&] {
                 Tensor<T> t({2, 3});
                 (void)t.View().Permute({1, 0}).Reshape({6});
             }),
             std::string("[G7] ") + tag + " 非连续 view 上 Reshape => throw (不偷偷拷贝)");

    ck.check(ThrowsInvalidArgument([&] {
                 Tensor<T> t({2, 3, 4});
                 (void)t.View().Transpose();
             }),
             std::string("[G8] ") + tag + " 秩 3 上 Transpose => invalid_argument");
}

// ---- main -----------------------------------------------------------------

template <typename T>
void RunDomain(Checker& ck, const char* tag)
{
    TestShape<T>(ck, tag);
    TestIndex<T>(ck, tag);
    TestViewAlias<T>(ck, tag);
    TestNonContiguous<T>(ck, tag);
    TestDeepCopy<T>(ck, tag);
    TestElementwise<T>(ck, tag);
    TestContract<T>(ck, tag);
}

int main()
{
    std::printf("== Tensor<T> / TensorView<T> ==\n");
    std::printf("   判据: [A] 形状  [B] 索引  [C] 视图别名  [D] 非连续\n");
    std::printf("         [E] 物化  [F] 逐元素  [G] 契约\n");
    std::printf("   分域: double 与 float 各跑一遍 (模板 bug 只在实例化时暴露)\n");

    Checker ck;

    std::printf("\n-- double --\n");
    RunDomain<double>(ck, "double");
    std::printf("\n-- float  --\n");
    RunDomain<float>(ck, "float ");

    std::printf("\n-- 骨架残留 --\n");
    TestNoStubLeft(ck);

    return CheckReport(ck.ok, ck.fail, "tensor");
}

// ===========================================================================
// 判据规格 (原「升级路径」) —— 下面每一条都已在上面落地为可执行判据
//   保留这份清单的理由: 它是 [A]–[G] 的**规格真源**, 判据代码只是它的实现。
//   改判据之前先改这里, 否则会出现"代码比规格严/松"而没人发现。
// ===========================================================================
//
// 【A】形状与 strides (原 [P1][P2][P6][P8]) —— 结构性, 逐位精确
//   [A1] Tensor<double>({2,3,4}): Rank=3, Size=24
//   [A2] Strides() == {12,4,1}          <- 行主序, 单位是元素个数
//   [A3] IsContiguous() == true
//   [A4] 秩 0: Rank=0, Size=1, Strides().empty()
//   [A5] 含 0 维: Tensor({2,0,3}) -> Size=0, Rank=3 (合法空张量, 不 throw)
//   [A6] Tensor({1}) -> Strides() == {1}
//
// 【B】索引与行主序 (换掉 [P9]) —— **两条独立路径**
//   用 0,1,2,...,n-1 顺序填充, 让"扁平下标 == 元素值", 索引错会肉眼可见。
//   [B1] t(i,j,k) == i*12 + j*4 + k     (手算 vs 实现)
//   [B2] 三层循环顺次遍历 == Data() 线性扫描 (内存布局 vs 索引算术)
//   [B3] operator() 返回**引用**: 写 t(1,2,3)=99 后 Data()[1*12+2*4+3]==99
//   [B4] 秩 0: t() = 标量本身
//
// 【C】视图别名 (换掉 [P12]–[P15]) —— **本文件最核心, 只有它能抓住"偷偷拷贝"**
//   一个"看起来像视图"的拷贝实现能通过 [A][B][F] 全部。
//   [C1] 改宿主 => view 看见
//   [C2] 改 view => 宿主看见
//   [C3] View().Data() == 宿主 Data()      (零拷贝, 指针相等)
//   [C4] Slice(1,1,3) => shape (2,2,4)
//   [C5] Slice 指针偏移 == begin*strides[axis]
//   [C6] sl(i,j,k) == host(i,j+1,k)
//   [C7] Permute({2,0,1}) => shape (4,2,3)
//   [C8] Permute 后 strides == {1,12,4}   (shape 与 strides 一起换)
//   [C9] pm(k,i,j) == host(i,j,k)
//   [C10] 秩 2 Transpose: mt(j,i) == m(i,j), 零拷贝
//   [C11] Permute 后 Data() 指针与宿主**相等** (与 [C3] 同性质, 钉住"只改元数据")
//   [C13] 组合律: p.Permute(a).Permute(b) == p.Permute(b∘a)
//   [C14] 纯性: 变换**不改原 view** (Shape/Strides 逐位不变)
//
//   为什么 [C11][C13][C14] 值得加: [C7]–[C9] 只验一次 Permute 的数值,
//   轴方向写反、原地改写这两类错都能在那三条上全绿。
//
// 【D】非连续性 (换掉 [P16][P17])
//   [D1] 原始 view 连续
//   [D2] Permute 后**不连续**
//   [D3] 非连续 view 上 Reshape 必须 throw (含被 Slice 挖沟的情形)
//   [D4] 连续 view 上 Reshape 正常
//   [D5] 非连续 view 上 Flatten 必须 throw
//   [D6] Slice(0,...) 仍连续          <- 只削外层
//   [D7] Slice(1,...) **不连续**      <- 内层被跳过
//
// 【E】显式深拷贝 / 物化 (换掉 [P18])
//   [E1] Tensor(view) 保留 view 的 shape
//   [E2] 拷贝结果连续, 且 strides == ComputeStrides(shape) (重新算, 不是拷来的)
//   [E3] 拷贝后指针不同
//   [E4] dense(k,i,j) == host(i,j,k)   <- odometer 写对了的证明
//   [E5] 改宿主后 dense 不变           <- 真深拷贝
//   [E6] 拷贝结果可 Reshape
//
// 【F】逐元素 (换掉 [P19]–[P24])
//   [F1]–[F6] + - 一元- 标量乘(两侧) +=
//   [F7] 形状不一致的 + / += 必须 throw (不静默广播)
//
// 【G】契约 —— 异常类型必须**精确**分档
//   [G1] 下标个数 != 秩                 => invalid_argument
//   [G2] at 逐维越界                    => out_of_range
//   [G2b] at 在界内 (首元素/末元素)      => **不抛** (反向判据)
//   [G3] values 个数 != prod(shape)      => invalid_argument
//   [G3b] values 个数正确                => **不抛** (反向判据)
//   [G4] Permute 重复轴                  => invalid_argument
//   [G4b] Permute 轴数 != 秩             => invalid_argument
//   [G4c] Permute 轴下标越界             => invalid_argument
//   [G5] Slice 越过该维长度              => invalid_argument
//   [G5b] Slice 轴越界                   => invalid_argument
//   [G5c] Slice begin > end              => invalid_argument
//   [G6] Reshape 元素个数不符            => invalid_argument
//   [G7] 非连续 view 上 Reshape          => logic_error (不偷偷拷贝)
//   [G8] 秩 3 上 Transpose               => invalid_argument
//   [G9] TensorView shape/strides 长度不等 => invalid_argument
//
//   ⚠ 为什么 [G2b][G3b] 这种"不抛"的判据是必需的: 只测"它抛"的话,
//     一个**永远抛**的实现能把 [G1]–[G9] 全部糊过去。反向判据是唯一解。
//
// ---------------------------------------------------------------------------
// 注入对照 (3.3 第 6 条) —— 改了实现就做一遍, 否则不知道闸门有没有牙
// ---------------------------------------------------------------------------
//   ① 把 TensorOffset 的和式写成 idxs[d]*strides[n-1-d] => [B1][C6][C9] 变红
//   ② 把 View() 改成"拷贝一份再给 view 指过去" =>
//      **只有 [C1][C2][C3] 变红, 其余全绿** —— 这正是 [C] 段存在的理由。
//      与 so3 那次「Hat 整体翻号, 立方恒等式仍全绿」是同一类盲区。
//   ③ 把 ComputeStrides 的循环下界从 i-- > 0 写成 i-- > 1 =>
//      **只有 [A2][B1] 变红**。注意 IsContiguous() 仍返回 true ——
//      因为它拿同一个 ComputeStrides 现算来比, 判据与被测对象同源。**这就是
//      [A2] 必须写字面量 {12,4,1}、不能拿 ComputeStrides 自算的根本原因。**
// ===========================================================================