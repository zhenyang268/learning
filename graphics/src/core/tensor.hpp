#pragma once

// ===========================================================================
// core/tensor.hpp —— Tensor<T> (占有) + TensorView<T> (非占有)
// ===========================================================================
//
// 【状态】24 个入口全部实现, 无 `throw("待实现")` 残留。
//   ⚠ `demo/core/tensor.cpp` 的 [P1]–[P24] 是「断言它仍 throw」的占位判据,
//     现在**全部失效** —— 按该文件末尾「升级路径」换成 [A]–[G] 的真判据。
//
// 实现顺序 (依赖序): ① 几何工具 -> ② Tensor -> ③ 视图 -> ④ 深拷贝 -> ⑤ 逐元素。
// 契约真源: `docs/standard/02-redlines.md` 红线 #4 + 本文件末尾「三」。
//
// ---------------------------------------------------------------------------
// 红线口径 (改之前先读这条, 它决定这个文件里"不该有什么")
// ---------------------------------------------------------------------------
//   · 容器**只准哑**: 存 (data) + 索引 (operator()) + 形状查询 (Shape/Strides/Size)。
//   · **一切指标收缩 / 乘法 / 求逆 / einsum 一律是自由函数**, 绝不进这两个类。
//     (§3.7: 能力用自由函数表达, 容器保持哑的; 与 Multiply(A,B,hint) 同性质)
//   · 不进 Matrix: 这是**独立类型**, 不是 Matrix 的 N 维版, 也不与它隐式互转。
//
// 为什么现在放行 (2026-10-23 用户定案, 理由见 docs/standard/02-redlines.md 红线 #4):
//   上一版结论是"存储层免费 —— 张量的价值全在运算层"。用户据此指出:
//   **这个理由恰恰支持写容器** —— 存储层既然只有 ~100 行且无数学内容, 那它
//   不值得写"完整容器类"(容器+算子+结构标签+表达式模板), 但值得写"哑容器"。
//   放行的是容器那一半; 运算那一半的红线一字未动。
//
// ---------------------------------------------------------------------------
// 单线程, 最简单版本 —— 这是**设计目标**, 不是待补的欠债
// ---------------------------------------------------------------------------
// 明确不做 (写下来防范围蠕变):
//   · 并发读写 / 原子引用计数 / 写时复制 (COW)
//   · 表达式模板 —— 先要正确, 再谈少一次临时对象
//   · 运行期结构标签 (MatrixKind 那种) —— §3.7 已判过: 缓存标签必然过期
//   · 稀疏存储 / SIMD 对齐 / 非行主序布局
//   · 编译期 rank (Tensor<T,rank>) —— 运行期 shape_ 就够; 把 rank 写成模板参数
//     会把"不同 rank 的 view 互转"这条最常用的路径堵死 (Slice 掉一维就变 rank-1)
//
// ---------------------------------------------------------------------------
// 布局: 行主序 (C order), strides_ 以"元素个数"计
// ---------------------------------------------------------------------------
//   shape   {2, 3, 4}          -> Size() = 24
//   strides {12, 4, 1}         -> strides[d] = prod(shape[d+1 ..])
//   (i,j,k) 的扁平下标 = i*12 + j*4 + k
//
// 为什么存 strides 而不是每次乘出来: 这是 TensorView **存在的前提** ——
//   Slice / Permute 只改 shape 与 strides, **一个字节都不搬**。
//   若只存 shape 而每次现算 strides, 就只能表达"稠密行主序"一种布局,
//   view 立刻退化成"拷贝一份", 那就白造了。
//
// ---------------------------------------------------------------------------
// 两个类的关系
// ---------------------------------------------------------------------------
//   Tensor<T>      占有 (vector<T>), 拷贝 = 深拷贝
//   TensorView<T>  非占有 (T* + shape + strides), 拷贝 = 浅拷贝, 不可 resize
//
//   Tensor::View()         整块 view (不复制)
//   View.Slice(axis,b,e)   沿一轴取 [b,e), 指针偏移 b*strides[axis]
//   View.Permute(axes)     换轴 (只重排 shape/strides)
//   View.Reshape(...)      **仅当 IsContiguous()**, 否则 throw
//
// **生命周期契约**: view 不得长于其宿主。与 std::string_view 同款风险 ——
//   文档写清, **不做运行期检查** (检查要引用计数, 与"单线程最简单"冲突)。
//   特别注意: 不要把临时 Tensor 的 View() 存下来用:
//       auto v = MakeTensor().View();   // <- 悬空!
//
// **Reshape 在非连续 view 上 throw, 而不是偷偷拷贝**:
//   numpy 的 reshape 需要时静默复制, 于是 `a.T.reshape(...)` 与 `a.reshape(...)`
//   一个是视图一个是拷贝, 性能与别名语义全不同却不报错。本项目纪律
//   「宁可明确报错, 也不要静默算错」=> 要复制请显式写 `Tensor<T>(view)`。
//
// ---------------------------------------------------------------------------
// 实现顺序 (依赖序, 单线程最简单版; 与 demo/core/tensor.cpp 编号对齐)
// ---------------------------------------------------------------------------
//   ① 几何工具  ComputeStrides / ShapeSize / TensorOffset / CheckBoundsAt   <-> 全员依赖
//   ② Tensor    构造 / Rank / Size / Shape / Strides / IsContiguous /
//               operator() / at                                          <-> [A][B]
//   ③ 视图与索引 View / operator() / Slice / Permute / Transpose /
//               Reshape / Flatten                                        <-> [C][D]
//   ④ 深拷贝    Tensor(const TensorView<U>&)                             <-> [E]
//   ⑤ 逐元素    + - 一元- 标量乘 += / CheckSameShape                     <-> [F]
//   ⑥ 契约      throw 的位置与类型 (§G 用例已写好, 实现完自然通过)
//
// 【状态】①–⑥ 全部落地。判据见 demo/core/tensor.cpp 的 [A]–[G] 七组
//   (分域: double 与 float 各跑一遍)。改实现后务必做一遍那文件末尾的三条
//   注入对照 —— 不做就不知道判据有没有牙。
// ===========================================================================

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <typename T> class TensorView;

// ===========================================================================
// ① 几何工具 —— 两个类共用, 保证索引算术只有**一处**实现
// ===========================================================================
//
// 为什么抽成自由函数而不是两个类各写一遍: 索引算术只准有一处实现, 否则
// Tensor 与 TensorView 迟早算得不一样 (这正是 3.3 第 2 条「判据独立于实现路径」
// 要防的东西 —— 两处实现会互相掩护对方的错)。

// 行主序 strides: strides[rank-1] = 1, strides[d] = strides[d+1] * shape[d+1]
//
// 例: {2,3,4} -> {12,4,1}。注意从**后往前**算。
inline std::vector<std::size_t> ComputeStrides(const std::vector<std::size_t>& shape)
{
    if (shape.empty()) {
        return {};
    }
    std::vector<std::size_t> strides(shape.size());
    strides[shape.size() - 1] = 1;
    for (size_t i = shape.size() - 1; i-- > 0; ) {
        strides[i] = strides[i + 1] * shape[i + 1];
    }

    return strides;
}

// 元素个数 = prod(shape)。任一维为 0 => 0 (合法的空张量)
// 注意: 秩 0 的 prod 是 **1** (空乘积约定), 不是 0 —— 那是"标量有一个元素"。
//
//
inline std::size_t ShapeSize(const std::vector<std::size_t>& shape)
{
    std::size_t size = 1;
    for (auto s: shape) {
        size *= s;
    }

    return size;
}

// 扁平下标 = sum idxs[d] * strides[d]
//
//
inline std::size_t TensorOffset(const std::size_t* idxs,
                                const std::size_t* strides,
                                std::size_t n)
{
    std::size_t offset = 0;
    for (std::size_t i = 0; i < n; i++) {
        offset += idxs[i] * strides[i];
    }

    return offset;
}

// 形状校验: 下标个数必须与秩一致。
//
// ⚠ 这条**不是可选优化**: 个数少给时 TensorOffset 会读超 strides_ 尾部 (越界读),
//   个数多给时多余下标被静默丢掉 (静默算错)。两者都是本项目明令禁止的。
//   而个数检查是 O(1)、不进内层循环, 不影响性能 —— 所以 operator() 也要查。
//
// 【已实现, 不用你改】
inline void CheckIndexCount(std::size_t got, std::size_t want, const char* who)
{
    if (got != want) {
        throw std::invalid_argument(
            std::string(who) + ": 下标个数 (" + std::to_string(got) +
            ") 与秩 (" + std::to_string(want) +
            ") 不一致 —— 多余下标会被静默忽略、缺少下标会越界读, 所以直接报错");
    }
}

// 逐维越界检查 (只给 at() 用; operator() 故意不查 —— 与 Matrix 同口径)
//
// 抛 std::out_of_range, 消息里带上"第几维、下标值、该维长度"。
inline void CheckBoundsAt(const std::size_t* i, const std::size_t* shape,
                          std::size_t n, const char* who)
{
    for (std::size_t d = 0; d < n; d++) {
        if (i[d] >= shape[d]) {
            throw std::out_of_range(
                std::string(who) + ": 越界访问 (第" + std::to_string(d) + "维, 下标" +
                std::to_string(i[d]) + ", 该维长度" + std::to_string(shape[d]) + ")");
        }
    }
}

// ===========================================================================
// ② Tensor<T> —— 占有内存的哑容器
// ===========================================================================
template <typename T>
class Tensor
{
public:
    // 默认构造 = **秩 0 的标量张量**: Rank()==0, Size()==1, strides 空。
    // 不是空张量 —— 秩 0 是合法张量 (标量); 要真空张量让某一维为 0:
    //   Tensor<double>({0})  -> Size()==0
    //
    // 提示: data_ 要有 1 个元素 (值 T{}), shape_/strides_ 都空。
    Tensor() : data_({T{}}), shape_(), strides_() {}

    // 按形状构造, 元素零初始化 (用 T{} —— 对 Dual / Complex 也成立)
    //
    // 注意初始化列表顺序要与**成员声明顺序**一致, 否则 -Wreorder 告警。
    explicit Tensor(std::vector<std::size_t> shape) :
        data_(ShapeSize(shape)), shape_(shape), strides_(ComputeStrides(shape)) {}

    // 委托给上面那个: 这里只做**类型适配**, 不重复初始化逻辑。
    //   ⚠ 不能写 `: Tensor(shape)` —— shape 本身就是 initializer_list, 会精确匹配
    //     到自己 => 自委托 (编译器报 "constructor delegates to itself" / 无限递归)。
    //     必须显式转成 vector, 才能强制解析到上面那个版本。
    Tensor(std::initializer_list<std::size_t> shape)
        : Tensor(std::vector<std::size_t>(shape)) {}

    // 按形状 + 现成数据构造; **个数必须等于 prod(shape)**, 否则 throw。
    //
    // ⚠ 校验必须查**成员**, 不能查形参 `values`: 它在成员初始化里已经被 move 掉了
    //   (moved-from 的 vector 是空的), 拿 `values.size()` 比会让**合法输入也抛异常**。
    //   这是"move 掉还要用的值"那一类坑, 与 Reshape 的实参求值顺序坑同源。
    Tensor(std::vector<std::size_t> shape, std::vector<T> values) :
        data_(std::move(values)), shape_(shape), strides_(ComputeStrides(shape))
    {
        if (data_.size() != ShapeSize(shape_)) {
            throw std::invalid_argument(
                "Tensor::Tensor(shape, values): values 个数 (" +
                std::to_string(data_.size()) + ") 与 prod(shape) (" +
                std::to_string(ShapeSize(shape_)) + ") 不相等");
        }
    }

    // 委托; values 是 by-value 形参, move 进去省一次整块拷贝
    Tensor(std::initializer_list<std::size_t> shape, std::vector<T> values)
        : Tensor(std::vector<std::size_t>(shape), std::move(values)) {}

    // 从 view 深拷贝 —— 唯一合法的"非连续 -> 稠密"通道, 且必须**显式**调用。
    // 用 U 而不是 const T: 非 const 宿主的 View() 给的是 TensorView<T>,
    // 两者都要能吃 (否则 Tensor<double>(t.View()) 编不过)。
    //
    // 三件事, 缺一不可:
    //   ① 按 view 的**逻辑行主序**取元素 (里程表 odometer), 不是按地址线性扫;
    //   ② 写进连续的 data_;
    //   ③ **重算 strides_** —— 结果恒为稠密行主序, 绝不拷 v.Strides()。
    //     拷 strides 会造出"shape 自洽、但可达偏移超出 data_ 长度"的对象,
    //     之后 operator() 静默越界读 (Shape/Size/Rank 全都正常)。
    template <typename U>
    explicit Tensor(const TensorView<U>& v)
    {
        shape_   = v.Shape();
        strides_ = ComputeStrides(shape_);
        data_.assign(ShapeSize(shape_), T{});

        // 秩 0 时 idx 为空、Size()==1, 循环恰好跑一次、偏移为 0, 无需特判
        std::vector<std::size_t> idx(shape_.size(), 0);
        for (std::size_t n = 0; n < data_.size(); ++n) {
            data_[n] = v.Data()[TensorOffset(idx.data(), v.Strides().data(), idx.size())];
            // 里程表进位: 从**最后一维**开始; 换成从第 0 维进位会得到转置过的结果
            for (std::size_t d = shape_.size(); d-- > 0; ) {
                if (++idx[d] < shape_[d]) { break; }
                idx[d] = 0;
            }
        }
    }

    // ---- 形状查询 --------------------------------------------------------
    // 这五个是**一行 getter**, 已经实现 (它们没有可错的逻辑)

    std::size_t Rank() const { return shape_.size(); }
    std::size_t Size() const { return data_.size(); }
    const std::vector<std::size_t>& Shape() const { return shape_; }
    const std::vector<std::size_t>& Strides() const { return strides_; }

    // 稠密行主序 <=> strides_ 等于"按 shape 现算"的结果
    //
    // 一行: return strides_ == ComputeStrides(shape_);
    //   (注意: 连续性是**布局**性质, 与指针无关。Slice 出来的 view 可能连续
    //    也可能不连续, 见 demo [D6][D7] —— 别去检查内存地址。)
    bool IsContiguous() const
    {
        return strides_ == ComputeStrides(shape_);
    }

    // ---- 元素访问 --------------------------------------------------------
    //
    // 口径 (与 Matrix 一致, 但 operator() **更严一档**):
    //   operator()  只查**下标个数** (O(1)), 不查每维越界
    //   at()        查个数 + 每次越界
    //
    // 写法:
    //     CheckIndexCount(sizeof...(Idx), shape_.size(), "Tensor::operator()");
    //     const std::size_t i[] = { static_cast<std::size_t>(idx)... };
    //     return data_[TensorOffset(i, strides_.data(), sizeof...(Idx))];
    //   ⚠ 秩 0 时 sizeof...(Idx)==0, `const std::size_t i[] = {}` 是零长数组
    //   —— **GNU 扩展**, -Wpedantic 会告警。用 if constexpr 把 0 参单独分出来。

    template <typename... Idx>
    T& operator()(Idx... idx)
    {
        CheckIndexCount(sizeof...(Idx), shape_.size(), "Tensor::operator()");
        if constexpr (sizeof...(Idx) == 0) {
            return data_[0];
        } else {
            const std::size_t i[] = { static_cast<std::size_t>(idx)... };
            return data_[TensorOffset(i, strides_.data(), sizeof...(Idx))];
        }
    }

    template <typename... Idx>
    const T& operator()(Idx... idx) const
    {
        CheckIndexCount(sizeof...(Idx), shape_.size(), "Tensor::operator()");
        if constexpr (sizeof...(Idx) == 0) {
            return data_[0];
        } else {
            const std::size_t i[] = { static_cast<std::size_t>(idx)... };
            return data_[TensorOffset(i, strides_.data(), sizeof...(Idx))];
        }
    }

    // 同 operator(), 但多一次 CheckBoundsAt
    template <typename... Idx>
    T& at(Idx... idx)
    {
        CheckIndexCount(sizeof...(Idx), shape_.size(), "Tensor::at()");
        if constexpr (sizeof...(Idx) == 0) {
            return data_[0];
        } else {
            const std::size_t i[] = { static_cast<std::size_t>(idx)... };
            CheckBoundsAt(i, shape_.data(), sizeof...(Idx), "Tensor::at()");
            return data_[TensorOffset(i, strides_.data(), sizeof...(Idx))];
        }
    }

    template <typename... Idx>
    const T& at(Idx... idx) const
    {
        CheckIndexCount(sizeof...(Idx), shape_.size(), "Tensor::at()");
        if constexpr (sizeof...(Idx) == 0) {
            return data_[0];
        } else {
            const std::size_t i[] = { static_cast<std::size_t>(idx)... };
            CheckBoundsAt(i, shape_.data(), sizeof...(Idx), "Tensor::at()");
            return data_[TensorOffset(i, strides_.data(), sizeof...(Idx))];
        }
    }

    // 裸数据出口 (行主序一维连续) —— 已实现
    T*       Data()       { return data_.data(); }
    const T* Data() const { return data_.data(); }

    // ---- 视图 (定义在文件末尾, 需要 TensorView 完整) ----------------------
    TensorView<T>       View();
    TensorView<const T> View() const;

    // ---- 逐元素运算 ------------------------------------------------------
    //
    // **不给 operator***: 张量乘法的语义太多 (缩并哪两个指标? 外积? Hadamard?),
    // 一个 operator* 装不下。全部走自由函数 (einsum 那条线)。
    //
    // 形状不一致必须 throw, **不静默广播** (广播是另一层语义,
    //   要的话做成显式函数, 别藏在 + 里)。

    Tensor operator+(const Tensor& o) const
    {
        CheckSameShape(o, "Tensor::operator+");
        Tensor r(shape_);
        for (std::size_t n = 0; n < Size(); n++) {
            r.data_[n] = data_[n] + o.data_[n];
        }
        return r;
    }

    Tensor operator-(const Tensor& o) const
    {
        CheckSameShape(o, "Tensor::operator-");
        Tensor r(shape_);
        for (std::size_t n = 0; n < Size(); n++) {
            r.data_[n] = data_[n] - o.data_[n];
        }
        return r;
    }

    // 注意用 T(0) - x 而不是 -x: 一元负不在 Scalar concept 里保证
    //   (Dual 有, 但不是所有 T 都有) —— 用减法更稳。
    Tensor operator-() const
    {
        Tensor r(shape_);
        for (std::size_t n = 0; n < Size(); n++) {
            r.data_[n] = T(0) - data_[n];
        }
        return r;
    }

    Tensor operator*(const T& s) const
    {
        Tensor r(shape_);
        for (std::size_t n = 0; n < Size(); n++) {
            r.data_[n] = data_[n] * s;
        }
        return r;
    }

    // 【已实现】左标量乘走 friend, 转发给成员版; 不用你改
    friend Tensor operator*(const T& s, const Tensor& t) { return t * s; }

    Tensor& operator+=(const Tensor& o)
    {
        CheckSameShape(o, "Tensor::operator+=");
        for (std::size_t n = 0; n < Size(); n++) {
            data_[n] += o.data_[n];
        }
        return *this;
    }

private:
    // 形状一致性检查 (给 + - += 用)
    //
    // **逐维比**, 不比元素总数: {2,3} 与 {3,2} 都是 6, 只比 Size 会放过它们,
    // 于是"形状不同的张量相加"静默变成一次线性拼接。
    void CheckSameShape(const Tensor& o, const char* who) const
    {
        if (shape_ != o.shape_) {
            throw std::invalid_argument(
                std::string(who) + ": 形状不一致 —— 秩与每一维长度都必须相同 (不做广播)");
        }
    }

    std::vector<T>           data_;     // 一维连续存储, 行主序
    std::vector<std::size_t> shape_;    // 各维长度, 如 {2,3,4}
    std::vector<std::size_t> strides_;  // 各维步长, 单位是"元素个数"
};

// ===========================================================================
// ③ TensorView<T> —— 非占有视图
// ===========================================================================
//
// 拷贝 view **不复制数据**, 只是再指一次同一块内存 (与 std::string_view 同)。
// 宿主销毁后 view 悬空 —— 见头注释的生命周期契约。
//
// T 可以是 const T (来自 const Tensor 的 View()): 此时只能读不能写,
// 由**编译器**保证, 不额外做运行期检查。
template <typename T>
class TensorView
{
public:
    // 默认构造: 空 view。ptr_ 必须**显式**置空 —— 不能 = default:
    //   裸指针不初始化, 读它就是 UB (而 view 的成员全是指针/vector, 没有可依赖的默认值)。
    TensorView() : ptr_(nullptr), shape_(), strides_() {}

    // 存下 ptr/shape/strides; **shape 与 strides 长度不等必须 throw**。
    //   (长度不等 = 布局自相矛盾, 之后所有索引都会错)
    //   校验查**成员**而非形参: 形参已 move 进成员, 查形参等于查空 vector。
    TensorView(T* ptr, std::vector<std::size_t> shape, std::vector<std::size_t> strides)
        : ptr_(ptr), shape_(std::move(shape)), strides_(std::move(strides))
    {
        if (shape_.size() != strides_.size()) {
            throw std::invalid_argument(
                "TensorView(ptr, shape, strides): shape 与 strides 长度不等 (" +
                std::to_string(shape_.size()) + " vs " +
                std::to_string(strides_.size()) + ") —— 布局自相矛盾");
        }
    }

    // ---- 形状查询: 与 Tensor 完全同口径 --------------------------------
    // 一行 getter 已实现

    std::size_t Rank() const { return shape_.size(); }
    std::size_t Size() const { return ShapeSize(shape_); }
    const std::vector<std::size_t>& Shape() const { return shape_; }
    const std::vector<std::size_t>& Strides() const { return strides_; }

    // 一行
    bool IsContiguous() const
    {
        return strides_ == ComputeStrides(shape_);
    }

    // ---- 元素访问: 与 Tensor 同口径 (operator() 查个数, at() 再查越界) ----

    template <typename... Idx>
    T& operator()(Idx... idx)
    {
        CheckIndexCount(sizeof...(Idx), shape_.size(), "TensorView::operator()");
        return ptr_[OffsetOf(idx...)];
    }

    template <typename... Idx>
    const T& operator()(Idx... idx) const
    {
        CheckIndexCount(sizeof...(Idx), shape_.size(), "TensorView::operator()");
        return ptr_[OffsetOf(idx...)];
    }

    template <typename... Idx>
    T& at(Idx... idx)
    {
        CheckIndexCount(sizeof...(Idx), shape_.size(), "TensorView::at()");
        if constexpr (sizeof...(Idx) != 0) {
            const std::size_t i[] = { static_cast<std::size_t>(idx)... };
            CheckBoundsAt(i, shape_.data(), sizeof...(Idx), "TensorView::at()");
        }
        return ptr_[OffsetOf(idx...)];
    }

    template <typename... Idx>
    const T& at(Idx... idx) const
    {
        CheckIndexCount(sizeof...(Idx), shape_.size(), "TensorView::at()");
        if constexpr (sizeof...(Idx) != 0) {
            const std::size_t i[] = { static_cast<std::size_t>(idx)... };
            CheckBoundsAt(i, shape_.data(), sizeof...(Idx), "TensorView::at()");
        }
        return ptr_[OffsetOf(idx...)];
    }

    T*       Data()       { return ptr_; }
    const T* Data() const { return ptr_; }

    // ---- 切片: 沿 axis 取 [begin, end), **只改指针偏移与 shape, 不搬数据** ---
    //
    // 契约: 0 <= begin <= end <= shape[axis], 否则 throw。
    // 新指针 = ptr_ + begin * strides_[axis]; 新 shape 只改第 axis 维。
    //   ⚠ strides **不变** —— 切一维不会改变剩下各维的步长。
    TensorView Slice(std::size_t axis, std::size_t begin, std::size_t end) const
    {
        if (axis >= shape_.size()) {
            throw std::invalid_argument("TensorView::Slice: 轴越界");
        }
        if (begin > end || end > shape_[axis]) {
            throw std::invalid_argument("TensorView::Slice: 范围越界");
        }
        TensorView r(*this);
        r.ptr_ = ptr_ + begin * strides_[axis];
        r.shape_[axis] = end - begin;
        return r;
    }

    // ---- 换轴: 只重排 shape/strides 的顺序, **不搬数据** -------------------
    //
    // axes[d] = "新第 d 轴取原第几轴"。
    // 必须是 0..rank-1 的**排列**, 否则 throw —— 重复或缺失会让
    //   Size() 与真实内存对不上, 是静默越界的源头。
    //   提示: 用 vector<bool> seen 查重; 新 shape[d] = 旧 shape[axes[d]]。
    TensorView Permute(const std::vector<std::size_t>& axes) const
    {
        TensorView r(*this);
        if (axes.size() != shape_.size()) {
            throw std::invalid_argument("TensorView::Permute: 秩不对");
        }
        std::vector<int> visit(shape_.size(), 0);
        for (size_t i = 0; i < axes.size(); i++) {
            if (axes[i] >= shape_.size()) {
                throw std::invalid_argument("TensorView::Permute: 轴越界");
            }
            if (visit[axes[i]]) {
                throw std::invalid_argument("TensorView::Permute: 重复轴");
            }
            r.shape_[i] = shape_[axes[i]];
            r.strides_[i] = strides_[axes[i]];
            visit[axes[i]] = 1;
        }
        r.ptr_ = ptr_;
        return r;
    }

    // 便捷: 转置 (仅秩 2)
    //
    // 为什么只做秩 2: numpy 的 `.T` 对 >=3 阶是**全轴反转**而不是转置前两轴,
    // 那个歧义本项目不复制。一般换轴请用 Permute。
    //
    // 秩 != 2 就 throw, 否则 return Permute({1, 0});
    TensorView Transpose() const
    {
        if (shape_.size() != 2) {
            throw std::invalid_argument("TensorView::Transpose: 秩不对");
        }
        return Permute({1, 0});
    }

    // ---- 变形: **仅当连续**, 否则 throw (不偷偷拷贝) -----------------------
    //
    // 顺序很关键:
    //   1. !IsContiguous() -> throw std::logic_error (不是 invalid_argument:
    //      入参本身没错, 是"这个 view 做不到这个操作")
    //   2. ShapeSize(newShape) != Size() -> throw std::invalid_argument
    //   3. 重算 strides 后再构造。⚠ **先把 strides 算成局部变量再 move newShape**:
    //        TensorView(ptr_, std::move(newShape), ComputeStrides(newShape))
    //      是错的 —— 函数实参求值顺序**未指定**, std::move 若先绑到形参就把
    //      newShape 搬空了, ComputeStrides 于是算一个空 vector。
    //      (2026-10-23 实测就是这么 SIGABRT 的。)
    TensorView Reshape(std::vector<std::size_t> newShape) const
    {
        if (!IsContiguous()) {
            throw std::logic_error("TensorView::Reshape: 不是连续的");
        }
        if (ShapeSize(newShape) != Size()) {
            throw std::invalid_argument("TensorView::Reshape: 形状不对");
        }
        auto strides = ComputeStrides(newShape);    
        return TensorView(ptr_, std::move(newShape), std::move(strides));
    }

    // 一行: return Reshape({Size()});
    TensorView Flatten() const
    {
        return Reshape({Size()});
    }

private:
    // 下标 -> 偏移; 口径与 Tensor 同 (个数由调用方查, 这里不查越界)
    //   ⚠ 索引算术仍只走 TensorOffset (一处实现);
    //   ⚠ 秩 0 必须单独分支: `const std::size_t i[] = {}` 是零长数组 (GNU 扩展),
    //     -Wpedantic 会告警。秩 0 的偏移恒为 0, 用不着算。
    template <typename... Idx>
    std::size_t OffsetOf(Idx... idx) const
    {
        if constexpr (sizeof...(Idx) == 0) {
            return 0;
        } else {
            const std::size_t i[] = { static_cast<std::size_t>(idx)... };
            return TensorOffset(i, strides_.data(), sizeof...(Idx));
        }
    }

    T*                       ptr_;
    std::vector<std::size_t> shape_;
    std::vector<std::size_t> strides_;
};

// ===========================================================================
// 依赖 TensorView 的成员, 定义放最后 (此时 TensorView 才完整)
// ===========================================================================

// 一行: return TensorView<T>(data_.data(), shape_, strides_);
template <typename T>
TensorView<T> Tensor<T>::View()
{
    return TensorView<T>(data_.data(), shape_, strides_);
}

template <typename T>
TensorView<const T> Tensor<T>::View() const
{
    return TensorView<const T>(data_.data(), shape_, strides_);
}
// ===========================================================================
// 数学公式与符号约定
// ===========================================================================
//
// ⚠ 本文件是**框架** (实现体全 throw), 所以这一节写的不是"已实现的公式",
//    而是**必须遵守的形状代数** —— 它定义了"下标怎么换成内存偏移",
//    实现时按这个来, 判据也按这个验。
//
// ---------------------------------------------------------------------------
// 符号表 (代码里出现的每个符号都在这里)
// ---------------------------------------------------------------------------
//   rank           秩 = 轴数 = shape_.size()
//   shape[d]       第 d 轴的长度 (从 0 数)
//   strides[d]     第 d 轴的步长, 单位是**元素个数** (不是字节)
//   idxs[d]        第 d 个下标, 0 <= idxs[d] < shape[d]
//   Size()         元素总数 = prod(shape)
//   offset         扁平下标 (进 data_ 的位置)
//   data_          一维连续存储 (行主序)
//   ptr_           视图指向的裸指针
//   IsContiguous() 是否为稠密行主序布局
//   d, i, j        轴下标 (不是元素下标)
//
// ---------------------------------------------------------------------------
// (T1) 行主序步长公式
// ---------------------------------------------------------------------------
//        strides[rank-1] = 1
//        strides[d]      = strides[d+1] · shape[d+1]      (d 从 rank-2 往 0)
//
//      也就是 strides[d] = prod( shape[d+1 .. rank-1] )
//
//        例: shape = {2, 3, 4}
//            strides[2] = 1
//            strides[1] = 1 · 4 = 4
//            strides[0] = 4 · 3 = 12
//            => strides = {12, 4, 1}
//
// ---------------------------------------------------------------------------
// (T2) 下标 -> 扁平偏移 (整个文件的核心公式)
// ---------------------------------------------------------------------------
//        offset = sum_{d=0}^{rank-1}  idxs[d] · strides[d]
//
//      这是**唯一**的索引公式。Tensor 与 TensorView 共用它 (抽成
//      TensorOffset 自由函数), 因为两处各写一遍必然漂移。
//
//        例: shape={2,3,4}, strides={12,4,1}, 下标 (1,2,3)
//            offset = 1·12 + 2·4 + 3·1 = 23     <- 最后一个元素
//
// ---------------------------------------------------------------------------
// (T3) 元素总数与空张量
// ---------------------------------------------------------------------------
//        Size() = prod_{d} shape[d]
//
//        · **秩 0 的空乘积约定: Size() = 1** (标量也有一个元素, 不是 0)
//        · 任一维为 0 => Size() = 0 (合法的空张量, 不报错)
//        · 含 0 维时 rank 仍算数 (例如 shape {2,0,3} 的 rank 是 3, Size 是 0)
//
// ---------------------------------------------------------------------------
// (T4) 连续性的定义 (为什么是"比 strides"而不是"看指针")
// ---------------------------------------------------------------------------
//        IsContiguous()  <=>  strides == ComputeStrides(shape)
//
//      也就是"当前布局恰好等于按行主序现算出来的那一组步长"。
//
//        ⚠ 连续性是**布局性质, 与指针无关**。不能靠"挨着不挨着"判断 ——
//          一个非连续 view 的相邻元素在内存里可能隔很远 (Permute 之后),
//          也可能恰好挨着 (某些特殊情况), 两种都不能靠指针判断。
//
// ---------------------------------------------------------------------------
// (T5) 切片与换轴怎么只改元数据 (零拷贝的原因)
// ---------------------------------------------------------------------------
//        切片 (沿轴 a 取 [b, e)):
//              ptr'      = ptr + b · strides[a]
//              shape'[a] = e - b
//              strides'  = strides          <- **不变**
//
//        换轴 (axes 是新轴顺序):
//              shape'[d]   = shape[axes[d]]
//              strides'[d] = strides[axes[d]]
//              ptr'        = ptr            <- **不变**
//
//        => 两者都**一个字节都不搬**。这就是 view 存在的全部理由。
//          也是为什么一旦 Permute 过, IsContiguous() 通常就变 false:
//          shape 与 strides 的顺序被打乱, 不再等于 ComputeStrides(shape)。
//
// ---------------------------------------------------------------------------
// (T6) Reshape 在什么条件下合法 (为什么非连续要 throw)
// ---------------------------------------------------------------------------
//        Reshape 到 newShape 合法的**充要条件**:
//              ① IsContiguous()                      (当前连续)
//              ② prod(newShape) == Size()            (元素总数不变)
//
//        ① 为什么必要: 非连续时"元素的内存顺序"与"新 shape 的行主序顺序"
//        不一致, 直接改 strides 会让 idx -> offset 的映射错位 (静默读到错元素)。
//        numpy 的做法是需要时**静默复制一份**, 于是 `a.T.reshape(...)` 与
//        `a.reshape(...)` 一个是视图一个是拷贝, 语义完全不同却不报错。
//        本项目纪律「宁可明确报错」=> 非连续一律 throw, 要拷贝请显式
//        `Tensor<T>(view)`。
//
// ---------------------------------------------------------------------------
// (T7) 深拷贝的遍历顺序 (odometer 递增)
// ---------------------------------------------------------------------------
//        从 view 拷成稠密 Tensor 时, 按下标**从最后一维进位**递增:
//
//              idx = {0, 0, ..., 0}
//              for n in [0, Size()):
//                  out[n] = ptr[TensorOffset(idx, srcStrides, rank)]
//                  for d from rank-1 downto 0:
//                      if ++idx[d] < shape[d]: break
//                      idx[d] = 0
//
//        这是"行主序里程表", 保证 out 的下标顺序与它的存储顺序一致。
//        ⚠ 换成从第 0 维进位会得到**转置过的**结果, 且形状仍对 —— 静默错。
//          判据: 把 view 与其转置各拷贝一次, 对比 (E4)。
//
// ---------------------------------------------------------------------------
// (T8) 为什么存 strides 而不是每次现算 (存 strides 的全部价值)
// ---------------------------------------------------------------------------
//        若只存 shape, 则 strides 恒等于 ComputeStrides(shape),
//        于是**只能表达稠密行主序一种布局** —— 切片/换轴都必须复制数据,
//        view 就退化成"拷贝"。
//
//        存 strides 后, 任意"规则采样"的布局都能用 5 个数描述:
//              访问哪些元素由 (ptr, shape, strides) 完全决定
//        => 零拷贝视图成为可能。
//
// ---------------------------------------------------------------------------
// 实现口径 (跟公式直接相关)
// ---------------------------------------------------------------------------
//   · **索引算术只准有一处实现** (TensorOffset), Tensor 与 TensorView 共用。
//   · `operator()` 查**下标个数** (T2 的 rank 必须对上), 不查每维越界;
//     `at()` 再查每维越界。个数错会让 T2 的 sum 越界读或丢下标 —— 静默错。
//   · 秩 0 时 `const std::size_t i[] = {}` 是零长数组 (GNU 扩展),
//     `-Wpedantic` 会告警 => 必须 `if constexpr` 把 0 参单独分出来。
// ===========================================================================
