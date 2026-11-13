# linalg 层验收 —— 每个用例对应一个交付判据
# 公共测试工具在 demo/common.hpp
# 框架: gtest (2026-10-30 迁移) —— 判据名保留原样, 走 SCOPED_TRACE
graphics_add_gtest(solve)

# 框架: gtest (2026-10-30 迁移) —— 段号 [A]–[H] 走 SCOPED_TRACE
graphics_add_gtest(inverse)

# 框架: gtest (2026-10-30 迁移) —— 段号 [A]–[I] 走 SCOPED_TRACE
graphics_add_gtest(cholesky)

# 框架: gtest (2026-10-30 迁移) —— 段号 [A]–[E] 走 SCOPED_TRACE
graphics_add_gtest(eigen)

# 框架: gtest (2026-10-30 迁移) —— 段号 [A]–[F] 走 SCOPED_TRACE
graphics_add_gtest(svd)

# 框架: gtest (2026-10-30 迁移) —— 段号 [A]–[E] 走 SCOPED_TRACE
graphics_add_gtest(qr)

# 框架: gtest (2026-10-30 迁移) —— 段号 [A]–[F] 走 SCOPED_TRACE
graphics_add_gtest(dual_complex)

# 指数映射 (expm: exp 非单射 / SU(2) 双覆盖 / BCH 测阶 三刀 + 超强判据)
# 框架: gtest (2026-10-30 迁移) —— 判据编号 [A1]–[E4] 保留, 走 SCOPED_TRACE
graphics_add_gtest(expm)

# so(3) 三维向量算子 (Cross / Hat / Vee) —— A4 李群线载体, 只依赖 core/matrix.hpp
# 框架: gtest (2026-10-30 迁移) —— double/float 双域由 TYPED_TEST_SUITE 保证
graphics_add_gtest(so3)

# Frobenius 内积 / 范数 (Dot / Abs2) —— 契约含形状不匹配的 throw
graphics_add_gtest(operator)
