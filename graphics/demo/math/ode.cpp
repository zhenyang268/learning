// ode.cpp -- ODE 积分器验收 (math/ode.hpp)
//
// ---------------------------------------------------------------------------
// 本文件现在是**骨架**, 不是验收
// ---------------------------------------------------------------------------
// math/ode.hpp 的六个入口全是 throw 占位。对每个入口都写「断言它仍然 throw」
// 的用例 —— 与 core/tensor、quat/quaternion 的骨架期同一纪律:
//   **不假装它可用, 而是如实钉住"它现在不可用"**。
// 实现掉一个入口, 对应的 [P] 就变红 —— 红就是提醒你把占位换成真判据。
//
// ---------------------------------------------------------------------------
// 接口框架 (2026-11-02 定; 契约全文见 math/ode.hpp 头注释)
// ---------------------------------------------------------------------------
//   一阶系统 y' = f(t, y):
//     EulerStep(f, t, y, h)              -> Matrix<T>
//     RK4Step(f, t, y, h)                -> Matrix<T>
//     Integrate(step, f, y0, t0, h, n)   -> std::vector<Matrix<T>>
//   二阶保守系统 q'' = a(q):
//     SymplecticEulerStep(a, s, h)       -> PhaseState<T>  { q, v }
//     VerletStep(a, s, h)                -> PhaseState<T>
//     IntegratePhase(step, a, s0, h, n)  -> std::vector<PhaseState<T>>
//
// 二阶**单独一套接口**不复用一阶 f: Verlet 需要的是 a(q) 而不是 f(t,y),
// 硬套 f 要每步白算一次才拿到 a。Accel 不含 t 本身就是"只接受保守系统"的声明。
//
// ---------------------------------------------------------------------------
// 判据规划 (实现到位后按段替换 [P])
// ---------------------------------------------------------------------------
//   [A] Euler 阶数      Integrate(EulerStep,..) 斜率 -1              <- P1 / P3
//   [B] RK4 阶数        斜率 -4 (h 减半误差降 16 倍)                <- P2
//   [C] 保结构          SymplecticEuler / Verlet 能量包络不增长     <- P4 / P5 / P6
//   [D] 对拍            与 pyapps/sphere/_core.py 手写 RK4 逐点      <- P2
//   [E] 契约            六个入口的前置检查 -> **精确**异常类型       <- P1..P6
//
// 阈值来历 (实现之后补上实测值, 现在只占位):
//   · 阶数判据用**谐振子** y'' = -y: 解析解 cos/sin, 能量恒定, 无奇点。
//   · **固定终点 T 变 h**, 不是固定步数变 h —— 否则测的是不同长度的轨迹。
//   · [C] 段两条曲线同图, 判据是"包络不增长", **不是"误差小"**:
//     RK4 单步误差远小于 Verlet, 但长期行为更差, 拿误差替代会得出反的结论。
//   · [C] 段只在**实数域**做: 复值系统的"能量"要重新定义(模平方 + 厄米性),
//     那是 Complex 域的额外工作, 不在本轮范围。
//
// ---------------------------------------------------------------------------
// 判据边界表 (格式: docs/standard/04-test-writing.md §4.3.1)
// ---------------------------------------------------------------------------
//   段 | 阈值                 | 边界 / 病态输入              | 专抓什么错
//  ----|---------------------|-----------------------------|---------------------------
//   A  | 斜率 -1 +- 0.15      | h -> T/2^10; 大步长失稳      | Euler 写成了 RK2
//   B  | 斜率 -4 +- 0.2       | 同上 + 刚性问题              | 少用/多用 k 项
//   C  | 能量包络增长 < 1e-3  | h 过大(辛格式也会爆)         | 用旧速度更新位置(退化成显式 Euler)
//   D  | 逐点 1e-12 (double) | 步数边界 = 1 / 2             | 步长时间语义(第 n 步落在哪个 t)
//   E  | 异常类型精确到子类   | h<=0 / 空 f / 非列向量 / 形状不符 | 判基类 logic_error 会假绿
//
// ---------------------------------------------------------------------------
// 分域纪律
// ---------------------------------------------------------------------------
// 一阶三个入口 T = double 与 T = Complex<double> 各跑一遍
// (模板 bug 只在实例化时暴露)。
// Complex 域不是为了物理, 而是为了**逼出 double 字面量**: 一旦代码里写 0.5
// 而不是 ScalarTraits<T>::fromReal(0.5), Matrix<Complex> 立刻编不过。
//
// ---------------------------------------------------------------------------
// 运行:
//   ./graphics/run_tests.sh                    # 全量 (注册名: ode)
//   ./graphics/build/demo/math/ode             # 单跑
//   ./graphics/run_tests.sh -w                 # 顺带 -Wall -Wextra
// ---------------------------------------------------------------------------

#include "gtest_common.hpp"
#include "math/ode.hpp"

#include <functional>
#include <stdexcept>
#include <vector>

namespace
{

// 六个入口共用的哑输入: 只要能构造出来就够, 不参与任何计算。
// 集中在这里是为了让每条 [P] 只表达"哪个入口还是占位", 不夹带构造细节。
Matrix<double> Vec2()
{
    return Matrix<double>(2, 1);
}

RHS<double> ZeroRHS()
{
    return [](double, const Matrix<double>& y) { return y; };
}

Accel<double> ZeroAccel()
{
    return [](const Matrix<double>& q) { return q; };
}

PhaseState<double> Phase0()
{
    return PhaseState<double>{ Vec2(), Vec2() };
}

}  // namespace

// ---------------------------------------------------------------------------
// [P] 六个入口: 如实断言它们仍然 throw
// ---------------------------------------------------------------------------

// [P1] 一阶单步 (Euler) —— 待 ①
TEST(OdeSkeleton, P1_EulerStepStillThrows)
{
    EXPECT_EXACT_THROW((void)EulerStep<double>(ZeroRHS(), 0.0, Vec2(), 0.1),
                       std::logic_error);
}

// [P2] 一阶单步 (RK4) —— 待 ②
TEST(OdeSkeleton, P2_RK4StepStillThrows)
{
    EXPECT_EXACT_THROW((void)RK4Step<double>(ZeroRHS(), 0.0, Vec2(), 0.1),
                       std::logic_error);
}

// [P3] 一阶轨迹驱动 —— 待 ①(循环与 Euler 同批)
// 这条同时验证了"单步函数能隐式转成 Stepper<T>", 即接口框架自洽。
TEST(OdeSkeleton, P3_IntegrateStillThrows)
{
    EXPECT_EXACT_THROW(
        (void)Integrate<double>(EulerStep<double>, ZeroRHS(), Vec2(), 0.0, 0.1, 10),
        std::logic_error);
}

// [P4] 二阶单步 (辛欧拉) —— 待 ③
TEST(OdeSkeleton, P4_SymplecticEulerStepStillThrows)
{
    EXPECT_EXACT_THROW((void)SymplecticEulerStep<double>(ZeroAccel(), Phase0(), 0.1),
                       std::logic_error);
}

// [P5] 二阶单步 (velocity Verlet) —— 待 ③
TEST(OdeSkeleton, P5_VerletStepStillThrows)
{
    EXPECT_EXACT_THROW((void)VerletStep<double>(ZeroAccel(), Phase0(), 0.1),
                       std::logic_error);
}

// [P6] 二阶轨迹驱动 —— 待 ③
TEST(OdeSkeleton, P6_IntegratePhaseStillThrows)
{
    EXPECT_EXACT_THROW(
        (void)IntegratePhase<double>(VerletStep<double>, ZeroAccel(), Phase0(), 0.1, 10),
        std::logic_error);
}