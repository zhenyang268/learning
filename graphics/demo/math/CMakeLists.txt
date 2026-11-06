# math 层验收 —— 判据真源: docs/standard/03-test-standard.md
# 骨架期: 三个入口全是 throw 占位, 本用例只有一条 [P1]「断言它仍然 throw」。
# 框架: gtest (与 quat 同) —— 不写 main, GTest::gtest_main 提供。
graphics_add_gtest(ode)