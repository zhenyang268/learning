#pragma once

#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>
#include "core/common.hpp"
#include "core/matrix.hpp"
#include "core/scalar.hpp"
#include "core/complex.hpp"
#include "linalg/inverse.hpp"   // is_symmetric(A, tol) + DefaultTol<T>(n)

// ===========================================================================
// linalg/eigen.hpp —— 特征分解 (对称 / Hermitian)
// ===========================================================================
//
// 【状态】已实现。**仅限对称 / Hermitian**; 非对称走 `eig()` 会明确 throw。
//
// ---------------------------------------------------------------------------
// 一、API 契约
// ---------------------------------------------------------------------------
//   template <typename T> struct Eigendecomposition { Matrix<T> Q, Lamda; };
//   template <CommutativeScalar T> Eigendecomposition<T> eig(const Matrix<T>& A);
//   template <CommutativeScalar T> Eigendecomposition<T> eig_symmetric(const Matrix<T>& A);
//
//   返回: Q 为 nxn, **特征向量按列**存放 (酉/正交); Lamda 为 nxn 对角阵。
//   满足 A = Q·Λ·Q^H (式 E1)。
//
// 形状: A 必须 nxn 非空方阵。
//   · 非方阵 / 空   -> throw std::invalid_argument
//   · 非对称/Hermitian -> `eig` 抛 std::logic_error (提示需 Hessenberg+QR)
//   · Jacobi 超迭代上限 -> throw std::runtime_error
//
// 不变量:
//   · **特征值恒为实数** —— 这是 Hermitian 的结构决定的, 与标量 T 无关。
//     所以 Lamda 的对角元虽然是 Matrix<T> 类型, 实部就是全部信息, 虚部为 0。
//   · Q^H·Q = I (酉/正交)。
//   · **返回顺序**按迭代收敛顺序, **不保证升序或降序** —— 需要有序请自行排序。
//
// 域: CommutativeScalar。
//
// ---------------------------------------------------------------------------
// 二、调用顺序 / 内部机制
// ---------------------------------------------------------------------------
//   `eig(A)` 是**分发器**: 先 is_symmetric(A, DefaultTol) 探测, 对称/Hermitian
//   就走 eig_symmetric, 否则 throw。它不实现算法。
//   `eig_symmetric(A)` 才是本体: cyclic Jacobi 迭代, 反复把最大非对角元
//   旋到 0, 直到整个非对角块 <= tol。
//     · jacobi_rotation: 一次 2x2 Hermitian 子块旋转 (公式见末尾 E3–E5)
//     · 收敛判据: off(A) <= DefaultTol<T>(n) · ||A||_F  (相对, 见末尾 E6)
//
// ---------------------------------------------------------------------------
// 三、数学推导 / 踩坑
// ---------------------------------------------------------------------------
// 【相似变换的直觉 —— 为什么特征分解在几何上是"换坐标系"】
//   左乘矩阵 = 坐标系变换。若 Vy·Py = Vx·Px 且 Vy = Vx·G, 则 Px = G·Py。
//   于是 "在 x 系里算一次 A" 等价于 "在 y 系里算 G^TAG, 再换回来":
//       A_x = G^T · A_y · G
//   Jacobi 就是在反复挑一个 G (只在一个 2x2 平面上转), 让非对角元变小。
//   收敛后 G^TAG 是对角阵 => G 的列就是特征向量, 对角元就是特征值。
//
// 【2x2 子块旋转的要点 (公式见末尾 E3–E5)】
//   复数域比实对称只多一个**相位**: 实对称下 z 为实数, ph = +-1, U 退化成普通实旋转。
//   对角元用解析式写, 而不是 c^2a+s^2b+2cs|z| —— 后者多一次相消。
//   ⚠ a', b' 与 θ 的取法**必须配套**, 否则两个特征值对调 (见实现处说明)。
//
// 【收敛判据必须相对 —— 踩过的坑】
//   绝对阈值在 ||A|| 大时永远不收敛 (非对角元残渣跟着 ||A|| 涨), 在 ||A|| 很小时
//   则过早停。所以用**相对**判据 (式 E6)。见 docs/standard/01-numerics.md §4.1。
//
// 【为什么特征值一定实数 —— 结构决定, 不是算法保证】
//   Hermitian 的定义就是 A^H = A, 于是 x^H·A·x 是实数, 特征值 = 该 Rayleigh 商 (式 E2)。
//   实现里 Lamda 仍存成 Matrix<T> (因为 T 可能是 Complex), 但虚部恒为 0;
//   判据一律走 ScalarTraits<T>::real() 取实部再比。
// ===========================================================================

// ---- 结果 (特征值恒为实数 —— Hermitian 的结构决定, 与标量无关) ----
template <typename T>
struct Eigendecomposition
{
    using real_t = typename ScalarTraits<T>::real_t;
    Matrix<T>           Q;       // 特征向量按列存放, nxn, 酉/正交
    Matrix<T>           Lamda;   // 对角矩阵, 对角元为实 (Hermitian 的结构决定, 与标量无关)
};

// ---- ① 主入口: Q 与 Λ ----
// 仅限对称/Hermitian; 非对称矩阵特征值可能为复数, 需 Hessenberg + QR (未做)。
template <CommutativeScalar T>
Eigendecomposition<T> eig(const Matrix<T>& A)
{
    if (A.Rows() != A.Cols() || A.Rows() == 0)
        throw std::invalid_argument("eig: A 必须是非空方阵");
    if (is_symmetric(A, DefaultTol<T>(A.Rows())))   // 实对称与 Hermitian 统一走这一支
        return eig_symmetric(A);
    throw std::logic_error(
        "eig: 非对称/Hermitian 矩阵的特征值可能为复数, 需 Hessenberg+QR (未实现)");
}

// ---- ② 2x2 Hermitian 子块的一次 Jacobi 旋转 ----
// 公式见末尾 (E3) 子块结构 / (E4) 旋转角 / (E5) 旋转后的对角元。
// ⚠ (E4) 与 (E5) 的取法**必须配套**: 取 θ+π/2 同样能消零, 但会把两个特征值对调。
//   这类"两边都能消零但配错"的错, 看非对角元是否为 0 是抓不到的,
//   只有"对角元和 == tr(A)"这类判据能抓。
template <CommutativeScalar T>
void jacobi_rotation(typename ScalarTraits<T>::real_t a,
                     typename ScalarTraits<T>::real_t b,
                     const T& z,
                     typename ScalarTraits<T>::real_t& c,
                     typename ScalarTraits<T>::real_t& s,
                     T& ph,
                     typename ScalarTraits<T>::real_t& a_new,
                     typename ScalarTraits<T>::real_t& b_new)
{
    using real_t = typename ScalarTraits<T>::real_t;
    const real_t rho = std::sqrt(ScalarTraits<T>::abs2(z));       // |z| >= 0
    const real_t th  = real_t(0.5) * std::atan2(real_t(2) * rho, a - b);
    c = std::cos(th);
    s = std::sin(th);
    ph = (rho > real_t(0)) ? z / ScalarTraits<T>::fromReal(rho)
                           : ScalarTraits<T>::one();              // e^{iφ}
    const real_t half = (a + b) * real_t(0.5);
    const real_t d    = std::hypot(a - b, real_t(2) * rho) * real_t(0.5);
    a_new = half + d;
    b_new = half - d;
}

// ---- ③ 对称/Hermitian 的特征分解: cyclic Jacobi 迭代 ----
// 为什么必须**循环**: 一次旋转只在精确算术下把 A(p,q) 置零, 且后续旋转会往 (p,q) 位置
// 重新灌入非零 (fill-in) —— 所以得一轮轮扫 (sweep) 全部 i<j, 直到整个非对角块足够小。
// 收敛性: 每轮 off(A)^2 = sum_{i!=j}|A(i,j)|^2 单调下降, 渐近二次收敛;
// 实对称与 Hermitian 共用这一份代码 (V1.1)。
// 容差标尺: 酉相似变换保持 Frobenius 范数, 所以 ||A||_F 只需开头算一次 —— 容差相对它取 (D12)。
template <CommutativeScalar T>
Eigendecomposition<T> eig_symmetric(const Matrix<T>& A)
{
    using real_t = typename ScalarTraits<T>::real_t;

    if (A.Rows() != A.Cols())
        throw std::invalid_argument("eig_symmetric: A 必须是方阵");
    const int n = A.Rows();
    if (n == 0)
        throw std::invalid_argument("eig_symmetric: A 不能为空矩阵");

    Eigendecomposition<T> res;
    res.Q     = Matrix<T>::Identity(n);
    res.Lamda = A;                        // 原地相似变换成对角形
    Matrix<T>& L = res.Lamda;

    real_t frob2 = real_t(0);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            frob2 = frob2 + ScalarTraits<T>::abs2(A(i, j));
    if (frob2 == real_t(0)) return res;                  // 零矩阵: 已经是对角形

    const real_t frob  = std::sqrt(frob2);
    const real_t tol   = DefaultTol<T>(n) * frob;        // 总容差: off(A) <= tol
    const real_t tol2  = tol * tol;
    const int    nd    = n * (n - 1);                    // 非对角元个数
    const real_t skip2 = (nd > 0) ? tol2 / real_t(nd) : real_t(0);
    // 单元素跳过阈值取 tol^2/nd: 即使剩余元素全被跳过, 总和也不超过 tol^2。

    const int kMaxSweep = 100;
    for (int sweep = 0; sweep < kMaxSweep; sweep++) {
        for (int p = 0; p < n - 1; p++) {
            for (int q = p + 1; q < n; q++) {
                if (ScalarTraits<T>::abs2(L(p, q)) <= skip2) continue;   // 已够小, 转了只是噪声

                real_t c, s, na, nb;
                T ph;
                jacobi_rotation<T>(ScalarTraits<T>::real(L(p, p)),
                                   ScalarTraits<T>::real(L(q, q)),
                                   L(p, q), c, s, ph, na, nb);
                // real_t 与 T 不能直接相乘: Complex 没有单参构造, real_t*Complex 不会隐式转换,
                // 一律先 fromReal() 折成 T 再乘 (D15 的 traits 化)。
                const T tc = ScalarTraits<T>::fromReal(c);
                const T sc = ScalarTraits<T>::fromReal(s) * ScalarTraits<T>::conj(ph);  // s·e^{-iφ}
                const T sp = ScalarTraits<T>::fromReal(s) * ph;                         // s·e^{iφ}

                // (a) 两行两列之外: (k,p)/(k,q) 用**旧值**同步更新, 再按 Hermitian 补齐对角侧
                for (int k = 0; k < n; k++) {
                    if (k == p || k == q) continue;
                    const T kp = L(k, p);
                    const T kq = L(k, q);
                    const T np = tc * kp + sc * kq;
                    const T nq = tc * kq - sp * kp;
                    L(k, p) = np;
                    L(k, q) = nq;
                    L(p, k) = ScalarTraits<T>::conj(np);
                    L(q, k) = ScalarTraits<T>::conj(nq);
                }

                // (b) 对角 2x2 用解析式, 并把 (p,q) 精确置零 (理论上已为 0)
                L(p, p) = ScalarTraits<T>::fromReal(na);
                L(q, q) = ScalarTraits<T>::fromReal(nb);
                L(p, q) = ScalarTraits<T>::zero();
                L(q, p) = ScalarTraits<T>::zero();

                // (c) 特征向量累积 Q <- Q·U, 只动第 p、q 两列 (U 仅在 (p,q) 子块非平凡)
                for (int k = 0; k < n; k++) {
                    const T kp = res.Q(k, p);
                    const T kq = res.Q(k, q);
                    res.Q(k, p) = tc * kp + sc * kq;
                    res.Q(k, q) = tc * kq - sp * kp;
                }
            }
        }

        // 收敛检查: off(A)^2 <= tol^2
        real_t off2 = real_t(0);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (i != j) off2 = off2 + ScalarTraits<T>::abs2(L(i, j));
        if (off2 <= tol2) return res;
    }

    throw std::runtime_error("eig_symmetric: Jacobi 迭代 " + std::to_string(kMaxSweep)
                             + " 轮仍未收敛 (A 可能不是 Hermitian?)");
}


// ---- ④ 预留 (非对称可能有复特征值), 只声明不实现 ----
// Eigendecomposition<T> eig(const Matrix<T>& A, General);
// std::vector<Complex<real_t>> eigenvalues(const Matrix<T>& A, General);
// ===========================================================================
// 四、数学公式与符号约定
// ===========================================================================
//
// **本文件所有公式集中在这里, 实现处只留"为什么这么写"的工程理由。**
//
// ---------------------------------------------------------------------------
// 符号表 (代码里出现的每个符号都在这里)
// ---------------------------------------------------------------------------
//   A              nxn 对称 / Hermitian 矩阵; A(i,j) 第 i 行第 j 列
//   A^H             A 的共轭转置 (= Adjoint()); 实域退化为 A^T
//   Q              特征向量矩阵, nxn, 列向量即特征向量 (酉/正交)
//   Λ (Lamda)      对角阵, 对角元是特征值 (代码里字段名 Lamda)
//   λ_i            第 i 个特征值
//   tr(A)          迹 = sum A(i,i)
//   off(A)         非对角部分的 Frobenius 范数 = sqrt(sum_{i!=j} |A(i,j)|^2)
//   ||A||_F         Frobenius 范数 = sqrt(sum_{i,j} |A(i,j)|^2)
//   x^HAx           Rayleigh 商 (x != 0)
//   G, U           相似/酉变换矩阵
//   θ              Jacobi 旋转角
//   a, b, z        2x2 子块 A2 = [[a, z], [conj(z), b]] 的三个独立元素
//   c, s           c = cos θ, s = sin θ
//   ph             相位 ph = z/|z| = e^{iφ}
//   ρ              模 ρ = |z|
//   D              hypot(a-b, 2|z|)
//   DefaultTol(n)  容差 = 8·n·eps (见 core/scalar.hpp)
//
// ---------------------------------------------------------------------------
// (E1) 特征分解
// ---------------------------------------------------------------------------
//        A = Q · Λ · Q^H,     Q^HQ = I
//
//      要求 A **Hermitian** (A^H = A)。此时 Q 可以取酉阵, Λ 是实对角阵。
//
// ---------------------------------------------------------------------------
// (E2) 为什么特征值一定是实数 (结构决定, 不是算法保证)
// ---------------------------------------------------------------------------
//        A^H = A  =>  对任意 x != 0,  Rayleigh 商  R(x) = x^HAx / x^Hx  是实数
//        取 x 为特征向量, R(x) = λ  =>  λ 是实数
//
//      实现里 Λ 仍存成 Matrix<T> (T 可能是 Complex), 但虚部恒为 0;
//      判据一律走 ScalarTraits<T>::real() 取实部再比。
//
// ---------------------------------------------------------------------------
// (E3) 2x2 Hermitian 子块
// ---------------------------------------------------------------------------
//                ⎡  a      z    ⎤
//        A2 =    ⎣ conj(z)  b   ⎦        a, b in R,  z in C
//
// ---------------------------------------------------------------------------
// (E4) 一次 Jacobi 旋转 (复数域; 比实对称只多一个相位)
// ---------------------------------------------------------------------------
//        U = ⎡  c        -s·ph  ⎤
//            ⎣  s·conj(ph)   c   ⎦        c = cos θ, s = sin θ, ph = z/|z| = e^{iφ}
//
//        验算 U^H·A2·U 的 (p,q) 元 = e^{iφ}·( ρ cos2θ - (a-b) sin2θ / 2 ),  ρ = |z|
//        令其为零 =>  tan(2θ) = 2|z| / (a - b)
//                  =>  θ = 0.5 · atan2( 2|z| , a - b )
//
//        实对称下 z 为实数, ph = +-1, U 退化成普通实旋转。
//
// ---------------------------------------------------------------------------
// (E5) 旋转后的两个对角元 (就是该子块的两个特征值)
// ---------------------------------------------------------------------------
//        a' = (a + b)/2 + D/2
//        b' = (a + b)/2 - D/2,      D = hypot(a - b, 2|z|)
//
//        ⚠ 写成这个解析式而不是 c^2a + s^2b + 2cs|z|, 是因为后者多一次相消
//          (两个大数相减)。同时 (E5) 与 (E4) 的 θ 取法**必须配套**:
//          取 θ + π/2 也能让非对角元变零, 但会把 a' 和 b' 对调。
//          这类错"看非对角元是否为 0"抓不到, 只有 a' + b' = a + b (迹不变) 能抓。
//
// ---------------------------------------------------------------------------
// (E6) 收敛判据 (必须是相对的)
// ---------------------------------------------------------------------------
//        off(A)  <=  DefaultTol(n) · ||A||_F
//
//        其中  off(A)^2 = sum_{i!=j} |A(i,j)|^2  =  ||A||_F^2 - sum_i |A(i,i)|^2
//
//        为什么不能用绝对阈值: 非对角元残渣按 ||A|| 缩放。
//        ||A|| 大时绝对阈值永远不收敛; ||A|| 很小时则过早停 (还没转干净就退出)。
//
// ---------------------------------------------------------------------------
// (E7) 相似变换的几何意义 (为什么特征分解 = 换坐标系)
// ---------------------------------------------------------------------------
//        若 Vy = Vx·G (坐标变换), 则同一个线性映射在两个坐标系的矩阵满足
//              A_x = G^T · A_y · G
//        Jacobi 就是反复挑一个**只在一个 2x2 平面上转**的 G, 让非对角元变小。
//        收敛后 G^TAG 是对角阵 => G 的列就是特征向量, 对角元就是特征值。
//
// ---------------------------------------------------------------------------
// 实现口径 (跟公式直接相关)
// ---------------------------------------------------------------------------
//   · 特征值顺序**不保证**: 按迭代收敛顺序返回。需要升降序请自行排序,
//     注意排序时要把 Q 的列**同步置换**, 只排 λ 不排 Q 会让 A != QΛQ^H。
//   · 判据用 (E5) 的 a'+b' = a+b 与迹不变性, 不要只看非对角元是否为 0。
// ===========================================================================
