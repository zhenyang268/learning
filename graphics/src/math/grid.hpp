#pragma once

// ===========================================================================
// math/grid.hpp —— 结构化网格 (1D 节点链 / 2D 矩形切三角形)
//                  只存**几何** (坐标、间距) 与**连接** (三角形表、边界自由度)
// ===========================================================================
//
// 【状态】框架 (2026-11-16): 签名与三段注释已定, 函数体全部 throw。
//   本文件**即规格**: 契约在「一」, 算法与取舍在「二」, 公式与符号表在末尾「三」。
//   实现到位后删掉本状态行与各入口处的 throw。
//
// ---------------------------------------------------------------------------
// 一、API 契约
// ---------------------------------------------------------------------------
//
// 域: 坐标一律 **double**。本层只做几何 (差 / 积 / 符号), 不产生任何数值命题
//   (误差与收敛阶属于 assemble 与用例侧), 因此**不模板化**: 没有 Dual / Complex
//   的消费者。要换域就改这一处, 不要在每个入口加模板参数。
//
// 两个类都是**只读几何容器**: 存坐标与连接, **不存值** —— 值 (u_h / b) 是 Matrix,
//   由 math/assemble.hpp 产出。类里不做装配、不做边界处理 (同 core/ 的哑容器口径)。
//
// class Grid1D
//   Grid1D(double a, double b, int n)
//       [a,b] 上 n 个**节点**、n-1 个**单元**, 间距 H() = (b-a)/(n-1)。
//   前置: n >= 2, b > a, 且 a / b 有限     -> 否则 std::invalid_argument
//   不变量: H() > 0; NodeX(i) 随 i 严格递增; 节点号即自由度号
//   入口: A() / B() / H() / NumNodes() / NumCells() / NodeX(i) / DirichletDofs()
//   NodeX(i): i not in [0, n)                  -> std::out_of_range
//   DirichletDofs(): {0, n-1} 升序; n == 2 时两者都在
//
// class Grid2D
//   Grid2D(double x0, double x1, double y0, double y1, int nx, int ny)
//   前置: nx,ny >= 2; x1 > x0; y1 > y0; 四个界有限 -> 否则 std::invalid_argument
//   节点 **行主序**: p = j*nx + i, i in [0,nx) 是 x 方向, j in [0,ny) 是 y 方向。
//   单元: (nx-1)(ny-1) 个矩形, 每个切**两个三角形**, 对角线**固定** (见「三」(GD3))。
//   入口: Nx() / Ny() / NumNodes() / NumCells() / NumTriangles() / Hx() / Hy() /
//         NodeX(p) / NodeY(p) / NodeIndex(i,j) / Triangles() / DirichletDofs()
//   NodeIndex(i,j): i 或 j 越界             -> std::out_of_range
//   Triangles(): const& 返回固定顺序的三角形表, 元素是 3 个**全局节点号**,
//      按**逆时针**顺序列出 (不是升序; 升序会破坏定向)。表构造时一次建好, 之后只读。
//   不变量:
//     · Triangles().size() == 2*(nx-1)*(ny-1)
//     · 每个三角形三个顶点互异、**逆时针** (有向面积 > 0)、面积 == Hx()*Hy()/2
//     · DirichletDofs() 升序去重, 数量 == 2*nx + 2*ny - 4
//
// class Grid3D  —— **一个类、两张连接表** (四面体 P1 与六面体 Q1 共用节点)
//   Grid3D(x0,x1,y0,y1,z0,z1, nx,ny,nz)
//   前置: nx,ny,nz >= 2; x1>x0; y1>y0; z1>z0; 六界有限 -> 否则 std::invalid_argument
//   节点 **行主序三维**: p = k*nx*ny + j*nx + i  (i 沿 x, j 沿 y, k 沿 z)
//   单元: (nx-1)(ny-1)(nz-1) 个立方体 cell, 每个 cell 同时给出
//         · 6 个四面体 (Freudenthal 分解, 见 (GD7))  -> Tets()
//         · 1 个六面体 (8 顶点, VTK 序, 见 (GD8))    -> Hexes()
//   入口: Nx/Ny/Nz/NumNodes/NumCells/NumTets/NumHexes/Hx/Hy/Hz/
//         NodeX(p)/NodeY(p)/NodeZ(p)/NodeIndex(i,j,k)/Tets()/Hexes()/DirichletDofs()
//   NodeIndex(i,j,k): 任一下标越界        -> std::out_of_range
//   不变量:
//     · Tets().size()  == 6*(nx-1)*(ny-1)*(nz-1);  Hexes().size() == NumCells()
//     · 每个 tet 四顶点互异、**正定向** (有向体积 == Hx*Hy*Hz/6 > 0)
//     · 每个 hex 八顶点互异、按 VTK 序 (底面逆时针 + 顶面同序), 轴对齐盒的
//       三线性映射 det J == Hx*Hy*Hz/8 > 0
//     · **面协调**: 相邻 cell 共享面上的三角形集合完全相同 (整数判据, 见 (GD7))
//     · DirichletDofs() 升序去重, 数量 == 2(nx*ny + ny*nz + nz*nx) - 4(nx+ny+nz) + 8
//   ⚠ 两张表**不许混用**: 同一个 A 里混 P1 与 Q1 单元 = 重复计数 + 非协调。
//     选哪一族由 assemble 的入口决定 (LaplacianMatrix / LaplacianMatrixHex)。
//
// 返回: 全部按值或 const& 返回, 不改调用方数据; 不写文件、不做 I/O。
//
// 容差与误差来源: 本层**不接收容差**, 也没有累计误差 —— 每条入口是一次减法 +
//   一次除法 (或一次乘法加法), 结果各差 <= 1 ulp。所以判据侧不要给"容差"参数,
//   要判就判**逐项精确** (手算表) 或机器精度。
//
// 判据来源 (真源在 docs/, 这里只引用不重述):
//   手算表 / 边界数量 / 三角形数        docs/reference/closure-spec.md §1
//   「算做完」的判据口径 (手算表对拍)   docs/standard/04-test-writing.md §4
// ===========================================================================

#include <array>
#include <stdexcept>
#include <vector>

// ===========================================================================
// Grid1D: [a,b] 上均匀节点链
// ===========================================================================

class Grid1D
{
public:
    Grid1D(double a, double b, int n);

    double A() const;
    double B() const;
    double H() const;
    int NumNodes() const;
    int NumCells() const;

    // 第 i 个节点的坐标; 越界抛 out_of_range (与 Matrix::at 同口径)
    double NodeX(int i) const;

    // 边界节点号, 升序; 1D 只有两个端点
    std::vector<int> DirichletDofs() const;

private:
    double a_ = 0.0;
    double b_ = 0.0;
    int n_ = 0;
};

// 【待实现 ①】前置: n >= 2, b > a, a/b 有限
inline Grid1D::Grid1D(double a, double b, int n)
{
    (void)a; (void)b; (void)n;
    throw std::logic_error("Grid1D::Grid1D: 待实现 (math/grid.hpp ①)");
}

// 【待实现 ②】
inline double Grid1D::A() const
{
    throw std::logic_error("Grid1D::A: 待实现 (math/grid.hpp ②)");
}

// 【待实现 ③】
inline double Grid1D::B() const
{
    throw std::logic_error("Grid1D::B: 待实现 (math/grid.hpp ③)");
}

// 【待实现 ④】h = (b-a)/(n-1), 见「三」(GD1)
inline double Grid1D::H() const
{
    throw std::logic_error("Grid1D::H: 待实现 (math/grid.hpp ④)");
}

// 【待实现 ⑤】
inline int Grid1D::NumNodes() const
{
    throw std::logic_error("Grid1D::NumNodes: 待实现 (math/grid.hpp ⑤)");
}

// 【待实现 ⑥】单元数 = 节点数 - 1
inline int Grid1D::NumCells() const
{
    throw std::logic_error("Grid1D::NumCells: 待实现 (math/grid.hpp ⑥)");
}

// 【待实现 ⑦】x_i = a + i*h, 见「三」(GD1)
inline double Grid1D::NodeX(int i) const
{
    (void)i;
    throw std::logic_error("Grid1D::NodeX: 待实现 (math/grid.hpp ⑦)");
}

// 【待实现 ⑧】返回 {0, n-1}
inline std::vector<int> Grid1D::DirichletDofs() const
{
    throw std::logic_error("Grid1D::DirichletDofs: 待实现 (math/grid.hpp ⑧)");
}

// ===========================================================================
// Grid2D: 矩形域上的 nx x ny 节点、矩形切两三角形
// ===========================================================================

class Grid2D
{
public:
    Grid2D(double x0, double x1, double y0, double y1, int nx, int ny);

    int Nx() const;
    int Ny() const;
    int NumNodes() const;
    int NumCells() const;        // 矩形单元数 (不是三角形数)
    int NumTriangles() const;
    double Hx() const;
    double Hy() const;

    // 全局节点号 p 的坐标; p 越界抛 out_of_range
    double NodeX(int p) const;
    double NodeY(int p) const;

    // (i,j) -> 全局节点号 p = j*nx + i; i / j 越界抛 out_of_range
    int NodeIndex(int i, int j) const;

    // 三角形表: 每个元素是 3 个全局节点号, 按逆时针顺序
    const std::vector<std::array<int, 3>>& Triangles() const;

    // 四条边上的节点号, 升序去重
    std::vector<int> DirichletDofs() const;

private:
    double x0_ = 0.0;
    double x1_ = 0.0;
    double y0_ = 0.0;
    double y1_ = 0.0;
    int nx_ = 0;
    int ny_ = 0;
    std::vector<std::array<int, 3>> tri_;
};

// 【待实现 ⑨】前置: nx,ny >= 2; x1>x0; y1>y0; 四界有限
inline Grid2D::Grid2D(double x0, double x1, double y0, double y1, int nx, int ny)
{
    (void)x0; (void)x1; (void)y0; (void)y1; (void)nx; (void)ny;
    throw std::logic_error("Grid2D::Grid2D: 待实现 (math/grid.hpp ⑨)");
}

// 【待实现 ⑩】
inline int Grid2D::Nx() const
{
    throw std::logic_error("Grid2D::Nx: 待实现 (math/grid.hpp ⑩)");
}

// 【待实现 ⑪】
inline int Grid2D::Ny() const
{
    throw std::logic_error("Grid2D::Ny: 待实现 (math/grid.hpp ⑪)");
}

// 【待实现 ⑫】
inline int Grid2D::NumNodes() const
{
    throw std::logic_error("Grid2D::NumNodes: 待实现 (math/grid.hpp ⑫)");
}

// 【待实现 ⑬】(nx-1)*(ny-1)
inline int Grid2D::NumCells() const
{
    throw std::logic_error("Grid2D::NumCells: 待实现 (math/grid.hpp ⑬)");
}

// 【待实现 ⑭】2*(nx-1)*(ny-1)
inline int Grid2D::NumTriangles() const
{
    throw std::logic_error("Grid2D::NumTriangles: 待实现 (math/grid.hpp ⑭)");
}

// 【待实现 ⑮】hx = (x1-x0)/(nx-1)
inline double Grid2D::Hx() const
{
    throw std::logic_error("Grid2D::Hx: 待实现 (math/grid.hpp ⑮)");
}

// 【待实现 ⑯】hy = (y1-y0)/(ny-1)
inline double Grid2D::Hy() const
{
    throw std::logic_error("Grid2D::Hy: 待实现 (math/grid.hpp ⑯)");
}

// 【待实现 ⑰】
inline double Grid2D::NodeX(int p) const
{
    (void)p;
    throw std::logic_error("Grid2D::NodeX: 待实现 (math/grid.hpp ⑰)");
}

// 【待实现 ⑱】
inline double Grid2D::NodeY(int p) const
{
    (void)p;
    throw std::logic_error("Grid2D::NodeY: 待实现 (math/grid.hpp ⑱)");
}

// 【待实现 ⑲】
inline int Grid2D::NodeIndex(int i, int j) const
{
    (void)i; (void)j;
    throw std::logic_error("Grid2D::NodeIndex: 待实现 (math/grid.hpp ⑲)");
}

// 【待实现 ⑳】固定对角线 p00-p11, 见「三」(GD3)
inline const std::vector<std::array<int, 3>>& Grid2D::Triangles() const
{
    throw std::logic_error("Grid2D::Triangles: 待实现 (math/grid.hpp ⑳)");
}

// 【待实现 ㉑】四条边: i==0 / i==nx-1 / j==0 / j==ny-1, 见「三」(GD4)
inline std::vector<int> Grid2D::DirichletDofs() const
{
    throw std::logic_error("Grid2D::DirichletDofs: 待实现 (math/grid.hpp ㉑)");
}

// ===========================================================================
// Grid3D: 长方体域上的 nx x ny x nz 节点
//         **同一套节点、两张连接表**: 6-tet (给 P1) 与 hex (给 Q1)
// ===========================================================================

class Grid3D
{
public:
    Grid3D(double x0, double x1, double y0, double y1, double z0, double z1,
           int nx, int ny, int nz);

    int Nx() const;
    int Ny() const;
    int Nz() const;
    int NumNodes() const;
    int NumCells() const;        // 立方体单元数 (不是 tet 数)
    int NumTets() const;         // 6 * NumCells
    int NumHexes() const;        // == NumCells
    double Hx() const;
    double Hy() const;
    double Hz() const;

    // 全局节点号 p 的坐标; p 越界抛 out_of_range
    double NodeX(int p) const;
    double NodeY(int p) const;
    double NodeZ(int p) const;

    // (i,j,k) -> p = k*nx*ny + j*nx + i; 任一下标越界抛 out_of_range
    int NodeIndex(int i, int j, int k) const;

    // P1 四面体表: 每 cell 6 个, 4 个全局节点号, **正定向** (有向体积 > 0)
    const std::vector<std::array<int, 4>>& Tets() const;

    // Q1 六面体表: 每 cell 1 个, 8 个全局节点号, **VTK 顺序** (见「三」(GD8))
    const std::vector<std::array<int, 8>>& Hexes() const;

    // 六个面上的节点号, 升序去重 (两种单元族共用同一张边界表)
    std::vector<int> DirichletDofs() const;

private:
    double x0_ = 0.0;
    double x1_ = 0.0;
    double y0_ = 0.0;
    double y1_ = 0.0;
    double z0_ = 0.0;
    double z1_ = 0.0;
    int nx_ = 0;
    int ny_ = 0;
    int nz_ = 0;
    std::vector<std::array<int, 4>> tet_;
    std::vector<std::array<int, 8>> hex_;
};

// 【待实现 ㉒】前置: nx,ny,nz >= 2; x1>x0; y1>y0; z1>z0; 六界有限
inline Grid3D::Grid3D(double x0, double x1, double y0, double y1, double z0, double z1,
                      int nx, int ny, int nz)
{
    (void)x0; (void)x1; (void)y0; (void)y1; (void)z0; (void)z1;
    (void)nx; (void)ny; (void)nz;
    throw std::logic_error("Grid3D::Grid3D: 待实现 (math/grid.hpp ㉒)");
}

// 【待实现 ㉓】
inline int Grid3D::Nx() const
{
    throw std::logic_error("Grid3D::Nx: 待实现 (math/grid.hpp ㉓)");
}

// 【待实现 ㉔】
inline int Grid3D::Ny() const
{
    throw std::logic_error("Grid3D::Ny: 待实现 (math/grid.hpp ㉔)");
}

// 【待实现 ㉕】
inline int Grid3D::Nz() const
{
    throw std::logic_error("Grid3D::Nz: 待实现 (math/grid.hpp ㉕)");
}

// 【待实现 ㉖】nx*ny*nz
inline int Grid3D::NumNodes() const
{
    throw std::logic_error("Grid3D::NumNodes: 待实现 (math/grid.hpp ㉖)");
}

// 【待实现 ㉗】(nx-1)*(ny-1)*(nz-1)
inline int Grid3D::NumCells() const
{
    throw std::logic_error("Grid3D::NumCells: 待实现 (math/grid.hpp ㉗)");
}

// 【待实现 ㉘】6*(nx-1)*(ny-1)*(nz-1), 见「三」(GD7)
inline int Grid3D::NumTets() const
{
    throw std::logic_error("Grid3D::NumTets: 待实现 (math/grid.hpp ㉘)");
}

// 【待实现 ㉙】== NumCells()
inline int Grid3D::NumHexes() const
{
    throw std::logic_error("Grid3D::NumHexes: 待实现 (math/grid.hpp ㉙)");
}

// 【待实现 ㉚】
inline double Grid3D::Hx() const
{
    throw std::logic_error("Grid3D::Hx: 待实现 (math/grid.hpp ㉚)");
}

// 【待实现 ㉛】
inline double Grid3D::Hy() const
{
    throw std::logic_error("Grid3D::Hy: 待实现 (math/grid.hpp ㉛)");
}

// 【待实现 ㉜】
inline double Grid3D::Hz() const
{
    throw std::logic_error("Grid3D::Hz: 待实现 (math/grid.hpp ㉜)");
}

// 【待实现 ㉝】
inline double Grid3D::NodeX(int p) const
{
    (void)p;
    throw std::logic_error("Grid3D::NodeX: 待实现 (math/grid.hpp ㉝)");
}

// 【待实现 ㉞】
inline double Grid3D::NodeY(int p) const
{
    (void)p;
    throw std::logic_error("Grid3D::NodeY: 待实现 (math/grid.hpp ㉞)");
}

// 【待实现 ㉟】
inline double Grid3D::NodeZ(int p) const
{
    (void)p;
    throw std::logic_error("Grid3D::NodeZ: 待实现 (math/grid.hpp ㉟)");
}

// 【待实现 ㊱】p = k*nx*ny + j*nx + i, 见「三」(GD6)
inline int Grid3D::NodeIndex(int i, int j, int k) const
{
    (void)i; (void)j; (void)k;
    throw std::logic_error("Grid3D::NodeIndex: 待实现 (math/grid.hpp ㊱)");
}

// 【待实现 ㊲】Freudenthal 6-tet + 定向规范化, 见「三」(GD7)
inline const std::vector<std::array<int, 4>>& Grid3D::Tets() const
{
    throw std::logic_error("Grid3D::Tets: 待实现 (math/grid.hpp ㊲)");
}

// 【待实现 ㊳】VTK 顶点序, 见「三」(GD8)
inline const std::vector<std::array<int, 8>>& Grid3D::Hexes() const
{
    throw std::logic_error("Grid3D::Hexes: 待实现 (math/grid.hpp ㊳)");
}

// 【待实现 ㊴】六个面, 见「三」(GD9)
inline std::vector<int> Grid3D::DirichletDofs() const
{
    throw std::logic_error("Grid3D::DirichletDofs: 待实现 (math/grid.hpp ㊴)");
}

// ===========================================================================
// 二、调用顺序 / 内部机制
// ===========================================================================
//
// 【1D 只有一层: 节点号 = 自由度号】
//   1D P1 的未知数就是节点值, 不需要映射表。H() 每次现算 (一次减法一次除法),
//   不缓存 —— 缓存会多一个"改参数忘更新"的失效点, 而它不在内层循环里。
//   节点坐标同样现算: 存 vector<double> 要多一份与 (a,b,n) 不同步的状态。
//
// 【2D 必须存三角形表, 不能每次现推】
//   assemble 要按单元循环、grid 又要给 forms/DEC 用同一张表 (条目 14)。
//   两份各自"现推"的三角形表一旦方向或编号不同, 两边都不会报错, 只是判据
//   对不上 —— 这正是「索引算术只准有一处实现」(core/tensor.hpp ①) 的同款理由。
//   所以表在构造时建好, 之后**只读**, Triangles() 返回 const&。
//
// 【2D 的节点行主序 + 固定对角线, 是为了让装配能写成局部->全局映射】
//   每个矩形单元 (i,j) 的 4 个节点是 p00/p10/p01/p11 (见 (GD3))。固定对角线
//   p00-p11 (而不是按长短边切换) 让单元刚度只依赖 hx、hy 两个数, 不依赖
//   "这个格子朝哪边" —— 一旦对角线按几何选, 同一个网格在 float 与 double 下
//   可能选到不同对角线, 那 A 就不能逐位复现。
//
// 【为什么不模板化、不存值】
//   本层没有任何"数值命题": 它不判容差、不算误差。值属于 Matrix, 装配属于
//   assemble。判据: 加一个新方程 (热方程) 需要改 grid 吗? 不需要 = 分层对了。
//
// 【边界自由度为什么返回 vector<int> 而不是迭代器 / 谓词】
//   assemble 的 ApplyDirichlet 要吃一张**具体**的自由度表 (它要按下标写 b 与
//   对角)。返回谓词会把"哪些是边界"的判断分散到两个文件里, 而它只有一个
//   正确答案 (由网格决定)。vector 的一次分配在装配之外, 不进内层循环。
//
// 【3D 为什么是"一个类两张表", 而不是 Grid3DTet / Grid3DHex 两个类】
//   两种单元族用的是**同一套节点**: 同样的 nx*ny*nz 个自由度、同样的编号、
//   同样的边界表。差别只在"一个 cell 由哪些节点组成"。拆成两个类会让
//   坐标 / 编号 / 边界这三段逻辑各写一遍 —— 而它们必须逐位一致 (否则同一个
//   问题在两种离散下连 b 都对不上, 没法做对照)。
//   => 几何与编号只有一份, 连接表有两份; 选哪一族是 **assemble 的入口**决定的,
//     不是网格的属性。判据: 加第三种单元 (棱柱) 只需要加第三张表。
//
// 【3D 的 tet 分解必须用**全局** Freudenthal 规则】
//   每个 cell 的 6 个 tet 对应 (x,y,z) 的 6 个置换: 从角点 000 出发, 按置换
//   依次 +x/+y/+z 走到 111, 路径上的 4 个角点就是一个 tet。
//   关键是这个排序比的是**全局坐标方向**, 不是 cell 内部的局部编号 ——
//   于是相邻 cell 在共享面上切出的对角线**必然相同** (面协调)。
//   ⚠ 若改成"每个 cell 自己选**体对角线**"(例如按 cell 奇偶镜像一个方向),
//     共享面两侧会切出不同的两个三角形: P1 基函数在面上不连续, 装配照样能解、
//     收敛阶看着还像 2, 但解是错的。只能用**整数判据**抓 (见 (GD7) 的分组键)。
//
// 【2D 与 3D 的"不匹配"不是同一件事 —— 别混】
//   2D 相邻 cell 共享的是一条**完整的边**: 对角线在 cell 内部, 不切共享边,
//   所以**无论对角线怎么选, 2D 都天然协调**。2D 固定对角线的理由是**逐位复现**
//   (见上一段), 不是协调性。
//   3D 相邻 cell 共享的是一个**正方形面**, 而每个 cell 都要把这个面切成两个
//   三角形 —— 两侧切法必须一致, 这才有了"面协调"这条约束。
//   => "三角形不匹配"在 2D 指的是**局部序查表错** (assemble 的 (AS2)),
//     在 3D 指的是**面不协调** (本段) 与**定向符号** ((GD7)(GD8))。三件事, 三个判据。
//
// 【tet 的定向要规范化, hex 的定向靠顶点序约定】
//   6 个置换里 3 个偶 3 个奇 => 按置换顺序排出来的 tet 有 3 个正定向 3 个负定向
//   (有向体积 +-hx*hy*hz/6)。装配用 |V| 不受影响, 但 forms/DEC 要正定向。
//   规范化规则 (确定性、不改 tet 集合): 4 个全局节点号**升序**排; 若有向体积 < 0,
//   交换最后两个。实测 3x3x3: 规范化后全部 +1/6, tet 集合不变。
//   hex 没有"一个有向体积"可言 (它是三线性映射), 所以定向由**顶点序**表达:
//   取 VTK_HEXAHEDRON 的顺序 (底面 z 小的一侧逆时针 v0..v3, 顶面同序 v4..v7)。
//   选 VTK 序而不是自创, 是为了将来落盘 / 可视化能直接对拍, 不用写转换层。
//
// 【为什么 hex 表也要存, 而不是"要用时从 cell 现推"】
//   同 2D 的理由: 索引算术只准一处。而且 hex 的 8 顶点序是**约定**, 现推等于
//   把约定复制到每个消费者里 —— 那正是 VTK 序最容易写反的地方 (v2/v3 互换)。
// ===========================================================================

// ===========================================================================
// 三、数学公式与符号约定
// ===========================================================================
//
// ---------------------------------------------------------------------------
// (GD1) 1D 均匀网格
// ---------------------------------------------------------------------------
//   h = (b - a) / (n - 1)          x_i = a + i*h,        i = 0..n-1
//   单元 e 连接节点 (e, e+1), 长 h, e = 0..n-2
//
//   ⚠ n=5, [0,1] -> {0, .25, .5, .75, 1} (手算表口径, closure-spec §1)
//
// ---------------------------------------------------------------------------
// (GD2) 2D 行主序编号
// ---------------------------------------------------------------------------
//   p(i,j) = j*nx + i               i = 0..nx-1 (x 方向),  j = 0..ny-1 (y 方向)
//   x_p = x0 + (p mod nx)*hx        y_p = y0 + floor(p / nx)*hy
//   节点总数 = nx*ny, 矩形单元数 = (nx-1)(ny-1), 三角形数 = 2*(nx-1)(ny-1)
//
//   ⚠ 行主序是**约定**, 不是最优: 沿 i 走是连续内存, 沿 j 走跨 nx 个元素。
//     CG / SpMV 的顺序由 CSR 决定 (见 sparse), 网格只负责"编号是什么"。
//
// ---------------------------------------------------------------------------
// (GD3) 矩形切两个三角形 (固定对角线)
// ---------------------------------------------------------------------------
//   单元 (i,j) 的四个角:
//     p00 = p(i,  j  )    p10 = p(i+1, j  )
//     p01 = p(i,  j+1)    p11 = p(i+1, j+1)
//
//   两个三角形 (逆时针, 有向面积 > 0):
//     T1 = (p00, p10, p11)          T2 = (p00, p11, p01)
//
//   有向面积 = 0.5 * ((x1-x0)(y2-y0) - (x2-x0)(y1-y0)) = hx*hy/2 > 0
//
//   ⚠ T2 若写成 (p00, p01, p11) 就成了顺时针, 有向面积为负。这条错**不会**
//     让刚度矩阵变奇异, 只会让 forms/DEC 的 incidence 符号整体翻转 —— 2D DEC
//     判据 (条目 14) 才会红, 而 2D 泊松 (S2) 照样过。所以方向由三角形表统一保证。
//
// ---------------------------------------------------------------------------
// (GD4) 边界自由度
// ---------------------------------------------------------------------------
//   1D: {0, n-1}
//   2D: 四条边 i==0 / i==nx-1 / j==0 / j==ny-1 的并, 升序去重
//       数量 = 2*nx + 2*ny - 4        (四条边各加, 四个角重复算两次)
//       内部 = (nx-2)(ny-2)
//       nx=4, ny=3 -> 节点 12, 边界 10, 内部 2, 三角形 12  (手算表, closure-spec §1)
//
// ---------------------------------------------------------------------------
// (GD5) 间距与坐标的浮点口径
// ---------------------------------------------------------------------------
//   hx / hy / hz 各算一次除法; NodeX / NodeY / NodeZ **不用间距累加**,
//   用 x0 + i*hx (y、z 同理)。
//   原因: 累加 i 次的坐标与 x0 + i*hx 会差几个 ulp; 边界节点坐标要进 A 与 b 的
//   装配, 这点差异会变成解的舍入级噪声, 吃掉 S1「节点值精确到**机器精度**」的
//   余量。(S1 的判据是机器精度, 不是逐位相等 —— 两者别混成一条判据。)
//
// ---------------------------------------------------------------------------
// (GD6) 3D 行主序编号与间距
// ---------------------------------------------------------------------------
//   p(i,j,k) = k*nx*ny + j*nx + i        i=0..nx-1 (x), j=0..ny-1 (y), k=0..nz-1 (z)
//   x_p = x0 + (p mod nx)*hx
//   y_p = y0 + ((p / nx) mod ny)*hy
//   z_p = z0 + floor(p / (nx*ny))*hz
//   节点数 = nx*ny*nz;  cell 数 = (nx-1)(ny-1)(nz-1)
//   tet 数 = 6*cell 数;  hex 数 = cell 数
//
// ---------------------------------------------------------------------------
// (GD7) Freudenthal 6-tet 分解 (全局规则) + 定向规范化
// ---------------------------------------------------------------------------
//   cell (i,j,k) 的 8 个角记 v_{abc}, a,b,c in {0,1}, 全局号 p(i+a, j+b, k+c)。
//   对 (x,y,z) 的每个置换 σ (共 6 个), 从 000 出发按 σ 依次 +x/+y/+z 走到 111,
//   路径上的 4 个角点就是一个 tet:
//       σ = (x,y,z):  {000, 100, 110, 111}
//       σ = (x,z,y):  {000, 100, 101, 111}      ... 共 6 个
//
//   有向体积 = +-hx*hy*hz/6 (偶置换 +, 奇置换 -; 6 个里 3 正 3 负)。
//   **规范化**: 4 个全局号升序排; 若有向体积 < 0 则交换最后两个
//   => 全部 +hx*hy*hz/6, 且 tet 的**顶点集合不变** (只是列出顺序变了)。
//
//   **面协调**: 相邻 cell 共享面上切出的三角形集合必须完全相同。
//   全局规则保证这一点 (面上的对角线只由该面两个自由方向的"从小到大"决定)。
//
//   判据是**整数**的, 分组键必须是**几何面**而不是三角形自己:
//       key = (法向轴, 该轴坐标, 另两轴的 cell 下标 min)
//   每个 key 下**恰好 2 个不同的三角形** (一个正方形面被切成两半)。
//   出现 3 或 4 个 = 两侧 cell 切法不一致 = 非协调。
//   ⚠ 别按"三角形顶点在另两轴上的取值"分组: 那样两侧切法不同时会落进**不同的组**,
//     每组看着都"唯一", 判据恒绿 —— 这个错版判据在本文件起草时写过一次, 已废。
//
//   ⚠ 不是所有"每 cell 自己选"都会破坏协调: 把 6 个置换**整体反序** (xyz -> zyx)
//     得到的仍是同一批 6 个 tet (置换集合对反序封闭), 面协调不变。
//     真正会破坏的是**换体对角线** (000->111 换成 100->011, 例如按 cell 奇偶镜像 x)。
//
//   实测 (2026-11-16, 3x3x3): cell 8, tet 48, **几何面 36 个, 每面恰好 2 个三角形**;
//   规范化后体积全为 +1/6, tet 集合与规范化前相同。
//   反例 (同网格, 按 cell 奇偶镜像 x 换体对角线): **8 个面出现 4 个不同三角形**
//   => 非协调, 判据立刻红。
//
// ---------------------------------------------------------------------------
// (GD8) hex 顶点序 = VTK_HEXAHEDRON
// ---------------------------------------------------------------------------
//   底面 (z 小的一侧, 从 +z 看逆时针):
//       v0 = (0,0,0)   v1 = (1,0,0)   v2 = (1,1,0)   v3 = (0,1,0)
//   顶面 (同序):
//       v4 = (0,0,1)   v5 = (1,0,1)   v6 = (1,1,1)   v7 = (0,1,1)
//   (括号里是 cell 内的 0/1 角标, 全局号 = p(i+a, j+b, k+c))
//
//   三线性映射 x(ξ,η,ζ) = sum_a N_a(ξ,η,ζ) x_a,  N_a = (1+ξ_a ξ)(1+η_a η)(1+ζ_a ζ)/8
//   轴对齐盒上 det J = hx*hy*hz/8 > 0 (实测 0.3x0.7x0.5 -> 21/1600)。
//
//   ⚠ v2 与 v3 互换 = 底面顺时针 => det J < 0 => Q1 刚度**整体反号**, 而 A 仍然
//     对称、仍然"能解"。这条错只有靠 det J 的符号判据 (或手算一个单元) 抓。
//   ⚠ 选 VTK 序是为了将来落盘/可视化直接对拍, 不自创顺序 (少一层转换 = 少一处错)。
//
// ---------------------------------------------------------------------------
// (GD9) 3D 边界自由度 (六个面)
// ---------------------------------------------------------------------------
//   i in {0, nx-1} 或 j in {0, ny-1} 或 k in {0, nz-1} 的节点并, 升序去重
//   数量 = 2*(nx*ny + ny*nz + nz*nx) - 4*(nx + ny + nz) + 8
//   内部 = (nx-2)(ny-2)(nz-2)
//   实测: 2x2x2 -> 8;  3x3x3 -> 26;  4x3x5 -> 54   (三例与公式一致)
//   两种单元族**共用**这张边界表 (自由度集合相同)。
//
// ---------------------------------------------------------------------------
// (GD10) 行宽预期 (给 sparse / cg 的规模判断, 不是判据)
// ---------------------------------------------------------------------------
//   P1 tet: Freudenthal 的边方向只有 {0,1}^3\{0} 的 7 个方向及其反向
//           => 内部节点 14 个邻居 => CSR 行宽 <= 15 (实测 3x3x3 最大邻居数 14)
//   Q1 hex: 一个节点属于 8 个 hex, 它们的节点并是 3x3x3 stencil
//           => 26 个邻居 => CSR 行宽 <= 27
//   => 同一个网格上 hex 的 nnz 约为 tet 的 1.8 倍, 但单元数只有 1/6。
//     报性能时必须同时报 nnz 与单元数, 只报耗时没有意义。
//
// ---------------------------------------------------------------------------
// 符号表
// ---------------------------------------------------------------------------
//   a, b        1D 区间端点
//   x0,x1 / y0,y1 / z0,z1   三个方向的端点
//   n           1D 节点数 (>= 2)
//   nx,ny,nz    三个方向的节点数 (>= 2; 2D 只用 nx,ny)
//   h           1D 间距, h = (b-a)/(n-1)
//   hx,hy,hz    三个方向的间距, hx = (x1-x0)/(nx-1) 等
//   i, j, k     三个方向的下标 (i 沿 x, j 沿 y, k 沿 z); 2D 只用 i,j
//   c           cell (矩形 / 立方体) 的编号 (内部循环变量)
//   e           1D 单元号, e = 0..n-2
//   p           全局节点号: 2D p = j*nx+i; 3D p = k*nx*ny + j*nx + i
//   p00,p10,p01,p11   2D 矩形单元四个角的全局节点号 (见 (GD3))
//   v_{abc}     3D cell 的 8 个角, a,b,c in {0,1} (见 (GD7)(GD8))
//   σ           (x,y,z) 的一个置换, 共 6 个 (见 (GD7))
//   V           tet 的有向体积 = +-hx*hy*hz/6
//   ξ,η,ζ       hex 的参考坐标 in [-1,1] (见 (GD8), 装配在 assemble.hpp)
//
// ---------------------------------------------------------------------------
// 踩坑 (症状 -> 原因)
// ---------------------------------------------------------------------------
//   · 2D 有向面积为负 / DEC 符号整体反 -> T2 顶点顺序写成顺时针 (GD3)
//   · 边界节点数比手算少 4                     -> 四个角在四条边里各算了一次 (GD4)
//   · S1 的"节点逐点精确"假红                  -> NodeX 用累加而不是 x0+i*hx (GD5)
//   · 换 nx 后三角形表与坐标不同步              -> 表没在构造时一次建好, 或存了两份
//   · 传 n=1 进来得到 h=inf                     -> 前置没挡 n>=2 (会变成 1/0)
//   · 3D 解错但收敛阶看着还是 2                 -> 每个 cell 自选**体对角线**, 面不协调 (GD7)
//   · 面协调判据恒绿                            -> 分组键用了三角形自己的顶点取值,
//     两侧切法不同落进不同组 (GD7 的 ⚠)
//   · tet 有向体积有正有负被当成 bug            -> 6 置换 3 奇 3 偶, 规范化后才全正 (GD7)
//   · Q1 刚度整体反号但 A 仍对称                -> hex 底面 v2/v3 写反 (GD8)
//   · 3D 边界数差 4 或 8                        -> 六个面的容斥没算对 (GD9)
//   · 同一个 A 里混了 tet 与 hex 单元           -> 重复计数 + 非协调 (① 的警告)
// ===========================================================================