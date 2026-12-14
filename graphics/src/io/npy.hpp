#pragma once

// ===========================================================================
// io/npy.hpp —— 产物落盘: .npy (v1.0) + 同名 .meta.json
//               ⑥ 层的末端。没有它, 前面所有层只能靠 printf 验收。
// ===========================================================================
//
// 【状态】框架 (2026-11-16): 签名与三段注释已定, 函数体全部 throw。
//   本文件**即规格**: 契约在「一」, 文件格式与取舍在「二」, 字节布局与符号表在末尾「三」。
//   实现到位后删掉本状态行与各入口处的 throw。
//
// ---------------------------------------------------------------------------
// 一、API 契约
// ---------------------------------------------------------------------------
//
//   template <std::floating_point T>
//   void WriteNpy(const std::string& path, const Matrix<T>& m);
//
//       .npy **格式版本 1.0**, C-order, shape = (m.Rows(), m.Cols())。
//       dtype: T = double -> "<f8"; T = float -> "<f4"。
//       · 空矩阵 (0x0) 合法 —— 要能写能读 (shape 写成 (0, 0))
//       · 路径原样使用, **不自动加扩展名**, 不建目录
//       · 打开失败 / 写失败                -> std::runtime_error (带路径与 errno)
//       · T **只接受 float / double**: long double 没有对应的 npy dtype
//         (`<f16` 不是标准 descr), 所以用 std::same_as 挡在编译期, 而不是
//         用 std::floating_point 放过它、运行期再猜。
//     ⚠ 只在 **little-endian** 主机上逐字节正确; 大端主机本期不做字节交换
//       (本机是小端, 且没有第二个平台要做对拍)。
//
//   using MetaValue  = std::variant<std::string, bool, double,
//                                   std::vector<double>, std::vector<int>>;
//   using MetaParams = std::map<std::string, MetaValue>;
//
//   void WriteMeta(const std::string& path, const std::string& kind,
//                  const std::vector<int>& shape, const std::string& dtype,
//                  const MetaParams& params);
//
//       手写 JSON (**不引第三方**)。`shape` / `dtype` / `order` / `param` 与
//       `kind` 由本函数写出; 其余字段全部从 `params` **平铺**到顶层。
//
//       kind 必须是下表 7 个之一 (否则 std::invalid_argument):
//           trajectory / scalar_field / vector_field / points / surface /
//           matrix / spectrum
//       dtype 必须是 "<f8" 或 "<f4" (否则 std::invalid_argument —— meta 与实际
//       .npy 的 dtype 必须一致, 写错会让下游按错类型 reinterpret)。
//       params 必须含 5 个必填键 (否则 std::invalid_argument, 消息列出缺哪些):
//           units / coord_system / source / approximation / degraded
//         - source in {"realtime", "offline"}
//         - approximation 是自由文本 (本期写 "none" 或说明)
//         - degraded 是 bool
//       order 固定写 "C"; param 固定写 {} (无模型参数表的消费者, 见「二」)。
//
//       ⚠ rank 不校验: kind 对 shape 的维数要求 (表 2) 与实际 .npy 必须由
//         **调用方**保持一致 —— 本函数读不到 .npy, 没有能力验证。
//
// 返回: 都是 void; 入参 const&; 已存在文件**覆盖**(不追加)。
// 容差: 不接收容差参数。本层不做任何数值判断, 只做字节。
// 误差来源: **无** —— 写出去的就是 IEEE 字节, 读回逐位相等。唯一的"失真"
//   发生在 meta 的数字格式化上: double 必须写满 17 位有效数字
//   (std::numeric_limits<double>::max_digits10), 否则 json.load 读回的值
//   与写出去的不再是同一个 double。
//
// 判据来源: docs/reference/closure-spec.md §5 (numpy 读回 shape/dtype/逐点相等;
//   1x1 / 1xN / Nx1 / 0x0 四种形状; 头部总长 64 的倍数)。
//   契约真源: docs/design/ue5-pipeline.md 表 2 (kind 枚举与 meta 必填项)。
// ===========================================================================

#include <concepts>
#include <cstdint>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

#include "core/matrix.hpp"

using MetaValue = std::variant<std::string, bool, double,
                               std::vector<double>, std::vector<int>>;
using MetaParams = std::map<std::string, MetaValue>;

// 写 .npy v1.0 (小端, C-order)。见「三」(NP1)-(NP2) 的字节布局。
template <typename T>
requires (std::same_as<T, float> || std::same_as<T, double>)
void WriteNpy(const std::string& path, const Matrix<T>& m)
{
    (void)path; (void)m;
    throw std::logic_error("WriteNpy: 待实现 (io/npy.hpp ①)");
}

// 写 .meta.json。kind 枚举与必填键见「一」; 序列化规则见「三」(NP3)。
void WriteMeta(const std::string& path, const std::string& kind,
               const std::vector<int>& shape, const std::string& dtype,
               const MetaParams& params)
{
    (void)path; (void)kind; (void)shape; (void)dtype; (void)params;
    throw std::logic_error("WriteMeta: 待实现 (io/npy.hpp ②)");
}

// ===========================================================================
// 二、文件格式与内部机制
// ===========================================================================
//
// 【为什么手写 npy 而不是引第三方】
//   .npy 的头部就是「魔术串 + 版本 + 2 字节头长 + 一段 Python 字典字面量 + 数据」,
//   写它不需要任何库; 引一个库反而把"零依赖"这条 (C++ 侧只依赖 gtest) 破掉。
//   读者只有 numpy 一个, 所以**不写读路径** —— 没有第二个读者时, 读回来的代码
//   永远得不到执行, 也就永远不知道自己错了。
//
// 【头部对齐为什么是 64 的倍数】
//   numpy 约定: 10 字节前缀 (magic+version+len) + header 的总长是 64 的倍数,
//   这样 mmap 后数据起始地址仍然对齐。做法是把字典用**空格**填充到
//   10 + len == 0 (mod 64), 最后补一个 '\n'。填充只能加在字典**末尾**,
//   不能动字段顺序。
//
// 【小端 + C-order 写死的理由】
//   本项目唯一的读者是 numpy, 而且本机与后续 CI 都是 little-endian; 大端要
//   逐元素 bswap (或整块), 那份代码在现平台**一次都不会执行** —— 同"不写读路径"
//   的理由。所以: 契约里写明限制, 而不是写一段没人跑过的分支。
//
// 【meta 为什么用 variant 而不是 map<string,string>】
//   JSON 里 `spacing: [0.1, 0.1]` 是数组、`dt: 0.01` 是数字、`degraded: false`
//   是布尔。全用字符串会逼调用方自己拼 JSON 片段 (转义、引号、合法数字格式),
//   于是**同一个键在不同 app 里写法不同** —— 下游按 JSON 解析就炸。
//   variant 让四种形态各走一条序列化路径, 拼错的可能是编译期错, 不是运行期错。
//
// 【param 固定写 {} (本期)】
//   模型参数 (Poisson 的 f、网格 n) 现在都是 app 里的常量, 没有"参数表"这个
//   类型; 造一个空的嵌套对象能让契约先合法, 等并行支线 (poisson1d) 需要
//   "这次跑的 n / iters" 时再加一个 map 入口。**不预先造消费者**。
//
// 【失败为什么是 runtime_error 而不是 invalid_argument】
//   路径打不开 / 磁盘满 = 输入合法但外部条件做不到 —— D12 的第二类。
//   而 kind 不在枚举、缺必填键 = 调用方写错, 是第一类 (invalid_argument)。
//   别把 fopen 失败报成 invalid_argument, 那会让"参数对但目录不存在"看起来
//   像代码 bug。
// ===========================================================================

// ===========================================================================
// 三、字节布局 / 数学约定 / 符号表
// ===========================================================================
//
// ---------------------------------------------------------------------------
// (NP1) .npy v1.0 布局
// ---------------------------------------------------------------------------
//   偏移  长度  内容
//   0     6     魔术串 "\x93NUMPY"
//   6     1     主版本 0x01
//   7     1     次版本 0x00
//   8     2     header 长度 L (uint16, little-endian)
//   10    L     ASCII 字典 + 空格填充 + '\n'
//   10+L  8*rows*cols   数据 (行主序)
//
//   L 的取值: 使 10 + L 是 64 的倍数, 且字典以 '\n' 结尾。
//
// ---------------------------------------------------------------------------
// (NP2) 字典字面量
// ---------------------------------------------------------------------------
//   {'descr': '<f8', 'fortran_order': False, 'shape': (rows, cols), }
//     · 键的顺序必须与 numpy 的写法一致 (descr / fortran_order / shape)
//     · Python 元组单元素要写 (n,) 的逗号; 这里 rows 与 cols **总是两个**,
//       所以 (rows, cols) 一定带逗号分隔 —— 但 0x0 要写成 (0, 0), 不是 ()
//     · fortran_order 必须写 False (我们只写 C-order)
//
//   读回校验: np.load(path) 后 a.shape == (rows, cols), a.dtype == float64/float32,
//   且 a 与写入的 m 逐元素**相等** (不是近似 —— 同一份 IEEE 字节, 没有任何运算)。
//
// ---------------------------------------------------------------------------
// (NP3) meta.json 序列化
// ---------------------------------------------------------------------------
//   固定写出的键:
//     "kind": <string>       "shape": [<int>, ...]     "dtype": <string>
//     "order": "C"           "param": {}
//   从 params 平铺的键 (必填 5 个 + 任意可选):
//     "units" / "coord_system" / "source" / "approximation" / "degraded"
//   值按 variant 的真实类型写出:
//     string -> 带引号, 转义 " \ 与 < 0x20 的控制字符
//     bool   -> true / false (不带引号)
//     double -> 十进制, 至少 17 位有效数字 (max_digits10, 保证 round-trip)
//     vector -> JSON 数组, 逐元素同规则
//
//   ⚠ 不做数字格式化以外的"美化": 一个键一行会让 diff 好看, 但 meta 的读者是
//     json.load, 不是人。
//
// ---------------------------------------------------------------------------
// (NP4) 为什么 dtype / kind 要在这里校验
// ---------------------------------------------------------------------------
//   kind 是**三端分派的键** (C++ 决定, viz 与 UE 按它分派)。拼错一个字母
//   (scalar_feild) 在 C++ 侧没有任何症状, 到 viz 侧才变成"这个文件被跳过" ——
//   那时已经离写入点很远了。所以错误必须在写入点抛。
//
//   同理 dtype: meta 写 "<f8" 而实际写成 float32 时, numpy 读 np.load 得到的是
//   float32, 下游按 meta 的 f8 reinterpret 就得到**一半长度的垃圾**。两侧都是
//   合法字符串, 没有任何一方会怀疑自己 —— 所以只允许两个值。
//
// ---------------------------------------------------------------------------
// 符号表
// ---------------------------------------------------------------------------
//   rows, cols   矩阵形状; shape 数组 = {rows, cols}
//   L            header 长度 (uint16)
//   i, j         元素下标 (行优先, 用于确认写入顺序)
//   n            元素个数 = rows*cols
//   T            浮点元素类型 (float / double)
//   dtype        字符串 "<f4" / "<f8"
//   kind         meta 的枚举键 (7 个)
//   params       meta 的其余字段 (顶层平铺)
//   MetaValue    一个 meta 字段的取值形态 (string / bool / double / 数组)
//
// ---------------------------------------------------------------------------
// 踩坑 (症状 -> 原因)
// ---------------------------------------------------------------------------
//   · numpy 报 "Cannot load file containing pickled data" -> 字典前少了空格
//     或魔术串错 (必须正好 6 字节)
//   · 读回来的 shape 是 (n,) 而不是 (n,1)               -> 把列数 1 省了
//   · 0x0 能写但读回是 1 元素                          -> shape 写成 () 
//   · 数据整体错位几个字节                              -> header 长度没按 64 对齐
//   · 下游按 f8 读但数据是 float                        -> meta.dtype 与 .npy 不同步
//   · 中文路径打不开                                    -> 用 std::ofstream 的窄字符
//     重载在 Windows 上会按 ANSI 解释; 本仓只跑 macOS/Linux, 契约里不覆盖
//   · 写入成功但内容截断                                -> 没有查 flush/close 的失败
// ===========================================================================