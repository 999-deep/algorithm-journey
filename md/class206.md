# 206【挺难】K-D树的删除操作、树套树、优化建图

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集把 K-D 树从「离线建树 + 矩形查询」推到实战里最难的三件事：**带删除**（射击场）、**带修改**（摄像头）、**当树的子树用**（树套树、值域线段树套 K-D 树），最后还有一个完全不同的用法——**用 K-D 树的树形结构来优化建图**（弹跳）。

五道题难度都在「挺难」这档，模板代码长、常数敏感，但套路是统一的：维护每个子树的**包围盒**和**聚合信息**（编号最小值 / 最大 dp / 点数），查询时用包围盒剪枝，遇到"整个子树都在矩形里"就整块取用。

---

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 射击场（替罪羊重构版） | 洛谷 CF44G | [Code01_ShootingGallery1.cpp](../cpp/class206/Code01_ShootingGallery1.cpp) | ACM：`n` / `n` 行 `l r d u z` / `m` / `m` 行 `x y` |
| 射击场（原 C++ 版） | 洛谷 CF44G | [Code01_ShootingGallery2.cpp](../cpp/class206/Code01_ShootingGallery2.cpp) | 同上（`nth_element` 建树，其余逻辑一致） |
| 摄像头的修改和查询（Java 翻译） | 洛谷 P11716 | [Code02_CameraRelocationAndQueries1.cpp](../cpp/class206/Code02_CameraRelocationAndQueries1.cpp) | ACM：`n m a b` / `n` 行 `x y z` / `m` 行操作 |
| 摄像头的修改和查询（原 C++ 版） | 洛谷 P11716 | [Code02_CameraRelocationAndQueries2.cpp](../cpp/class206/Code02_CameraRelocationAndQueries2.cpp) | 同上 |
| 四维偏序最长链（Java 翻译） | 洛谷 P3769 | [Code03_4DPartialOrder1.cpp](../cpp/class206/Code03_4DPartialOrder1.cpp) | ACM：`n` / `n` 行 `a b c d` → 最长链长度 |
| 四维偏序最长链（原 C++ 版） | 洛谷 P3769 | [Code03_4DPartialOrder2.cpp](../cpp/class206/Code03_4DPartialOrder2.cpp) | 同上 |
| 崂山白花蛇草水（Java 翻译） | LOJ 6016 / 洛谷 P4848 | [Code04_LaoshanBaihua1.cpp](../cpp/class206/Code04_LaoshanBaihua1.cpp) | ACM：`n q` / `1 a b v`、`2 a b c d k`（参数全部 `^ lastAns`） |
| 崂山白花蛇草水（原 C++ 版） | LOJ 6016 / 洛谷 P4848 | [Code04_LaoshanBaihua2.cpp](../cpp/class206/Code04_LaoshanBaihua2.cpp) | 同上 |
| 弹跳（Java 翻译） | 洛谷 P5471 | [Code05_Jump1.cpp](../cpp/class206/Code05_Jump1.cpp) | ACM：`n m w h` / `n` 行坐标 / `m` 行 `p t l r d u` |
| 弹跳（原 C++ 版） | 洛谷 P5471 | [Code05_Jump2.cpp](../cpp/class206/Code05_Jump2.cpp) | 同上 |

---

## 一、射击场（Code01_ShootingGallery）

**题意**：`n` 个靶子是矩形（`x∈[l,r]`、`y∈[d,u]`），另有深度 `z`。`m` 发子弹给坐标 `(x,y)`，沿 z 轴向前飞，击中路上**第一个还活着**的靶子，然后子弹和靶子一起消失。按子弹编号输出它打掉的靶子编号，没打到输出 `0`。

**思路推导（保留原作者思路）**：反着建——不是把靶子建成树，而是把**子弹**建成 K-D 树，靶子按 `z` 从小到大枚举。对当前靶子，去树里找"矩形内编号最小的存活子弹"，这颗子弹就归它。

关键在于**删除**：K-D 树删点不真摘节点（摘了要重构整条路径），而是打一个 `alive` 标记，同时把 `aliveSiz[i]` 减一、回溯时 `maintain` 重新合并包围盒。这样树形永远不变，删除是 `O(高度)`。长期只用不重构，树会退化成链，所以配一个**替罪羊式重构**：插入路径上发现 `aliveSiz` 失衡（某个儿子超过 `ALPHA=0.7`），就把最深的那棵失衡子树拍平、重建。

**状态定义**：每个节点存 `x,y`（子弹坐标）、`alive`、`aliveSiz`（子树存活数）、`xmin/xmax/ymin/ymax`（子树包围盒）、`idmin`（子树存活点的最小编号）、`ls/rs`。全局 `bullet` 是本次查询当前最优（最小）编号，查询过程中不断收紧。

**转移（查询）**：拿矩形去树里找最小编号。

```cpp
static void query(int ql, int qr, int qd, int qu, int i) {
    if (i == 0 || aliveSiz[i] == 0 || idmin[i] >= bullet) {
        return;                                    // 空树 / 全删光 / 编号不可能更优
    }
    if (xmax[i] < ql || qr < xmin[i] || ymax[i] < qd || qu < ymin[i]) {
        return;                                    // 包围盒与矩形不相交
    }
    if (ql <= xmin[i] && xmax[i] <= qr && qd <= ymin[i] && ymax[i] <= qu) {
        bullet = min(bullet, idmin[i]);            // 整棵子树都在矩形内，整块取用
        return;
    }
    if (alive[i] && ql <= x[i] && x[i] <= qr && qd <= y[i] && y[i] <= qu) {
        bullet = min(bullet, i);
    }
    int l = ls[i], r = rs[i];
    if (idmin[l] < idmin[r]) { query(ql, qr, qd, qu, l); query(ql, qr, qd, qu, r); }
    else                     { query(ql, qr, qd, qu, r); query(ql, qr, qd, qu, l); }
}
```

第二个剪枝 `idmin[i] >= bullet` 是这题的灵魂：因为要的是**最小**编号，一旦子树能提供的最小编号都不比当前答案小，整棵子树可以扔掉。配合"先走 idmin 小的那半边"，均摊很快。

**易错点**：

- 靶子按 `z` 排序必须带编号做 tie-break。C++ 的 `qsort` 不稳定，`std::sort` 又不能排序 `int[N]` 行，必须自己写比较函数把 `z` 相等时比编号，否则两版结果对不上。
- 删点是懒删：只把 `alive` 置 `false`，别真摘节点，否则 `idmin` 剪枝全部失效。
- `aliveSiz[0] = 0`、`idmin[0] = INF`，空节点要被所有剪枝正确吞掉。
- 重构时 `top / topFather / topSide / topDimension` 四个量必须一起记下来，重建后接回原位。
- 子弹没打中输出 `0`，不是 `-1`。

**复杂度**：建树 `O(m log m)`；每发子弹一次"矩形查最小编号"，替罪羊保证均摊 `O(√m)`；总 `O(n√m + m log m)`，空间 `O(m)`（`MAXN = 100001`）。

---

## 二、摄像头的修改和查询（Code02_CameraRelocationAndQueries）

**题意**：`n` 个摄像头在三维空间，`m` 次操作：

- `0 i x y z`：把 `i` 号摄像头挪到 `(x,y,z)`；
- `1 x y z r`：出现一个球心 `(x,y,z)`、半径 `r` 的球，**球面**恰好碰到一个摄像头（球里面的点不算），输出它的编号。

所有参数都加密了，要从上一个答案 `lastAns` 反解出来。

**思路推导（保留原作者思路）**：三维 K-D 树，支持删点（懒删）和插点。查询的本质是"到球心的距离落在 `[r-EPS, r+EPS]` 里的点"——这是**球壳**，既不是一个球体也不是一个立方体，正好用 K-D 树的 `mindist`/`maxdist` 卡：包围盒到球心的**最近距离**平方 `> high` 就整棵剪，**最远距离**平方 `< low` 也整棵剪。两个都夹住才继续往下走。

**状态定义**：节点存 `(x,y,z)`、`alive`、`aliveSiz`、`xmin/xmax/ymin/zmin/zmax`（三维包围盒）、`kdtToCamera`（这个 K-D 节点对应几号摄像头）。另有 `cameraToKdt[i]` 反查，挪动时用它找到旧节点先删。

```cpp
static int query(double qx, double qy, double qz, double low, double high, int i) {
    if (i == 0 || aliveSiz[i] == 0) {
        return 0;
    }
    if (mindist(qx, qy, qz, i) > high || maxdist(qx, qy, qz, i) < low) {
        return 0;                       // 球壳碰不到这个包围盒
    }
    if (alive[i]) {
        double d = dist(qx, qy, qz, i);
        if (low <= d && d <= high) {
            return kdtToCamera[i];
        }
    }
    int ans = query(qx, qy, qz, low, high, ls[i]);
    if (ans != 0) {
        return ans;                     // 题目保证球面只碰一个，找到就能立刻返回
    }
    return query(qx, qy, qz, low, high, rs[i]);
}
```

**加密的反解**：`decode(x, l, r)` 用 60 步二分。函数是 `f(mid) = a*mid - b*sin(mid)`，其中 `a = lastAns*l + 1`、`b = lastAns*r`，在 `[l, r]` 上单调（`a` 够大），二分开区间直到收敛。`lastAns` 初值是 `0.1`，不是 `0`。

**易错点**：

- 球是**面**不是**体**：`low = max(0, r-EPS)²`、`high = (r+EPS)²`，`EPS = 1e-8`。把球体当答案会多出一堆内部点。
- 挪动 = 先 `remove(cameraToKdt[i])` 再 `add(...)` 插一个新节点，一个摄像头永远只有一个活节点。
- `Math.round(double)` 在 C++ 是 `floor(x + 0.5)`，不是 `(int)x`。
- 三个维度轮换是 `(dimension + 1) % 3`，不是 `^ 1`（二进制那套只对二维）。
- 浮点比较全部带 `EPS`，别写 `==`。

**复杂度**：三维 K-D 树均摊每次操作 `O(n^{2/3})`，总 `O(m·n^{2/3})`，空间 `O(n)`（`MAXN = 200001`）。

---

## 三、四维偏序最长链（Code03_4DPartialOrder）

**题意**：`n` 个四维点 `(a,b,c,d)`，可以任意排列顺序，每个点最多用一次，`x` 后面能接 `y` 当且仅当每一维都 `<=`。求最多能选几个点。`n ≤ 5·10⁴`。

**思路推导（保留原作者思路）**：先按 `(a,b,c,d)` 字典序排好——这样 `j < i` 就保证了前三层偏序关系已经满足，只剩 `d` 要在数据结构里查。再对 `b` 离散化成 `rank`，用树状数组管 `b` 这一维：查 `rank <= r` 的最大 `dp`。但树状数组每个位置还要判 `c` 和 `d` 两维，于是**树状数组的每个节点挂一棵 `(c,d)` 的 K-D 树**，树里维护 `dp` 和子树 `maxdp`/`cmin,cmax,dmin,dmax`。

`dp[i] = 1 + max{ dp[j] : j<i, c_j<=c_i, d_j<=d_i }`，边算边插。

**转移（查询）**：

```cpp
static void updateAns(int qc, int qd, int i) {
    if (i == 0) {
        return;
    }
    if (cmin[i] > qc || dmin[i] > qd) {
        return;                                  // 整个包围盒都在查询范围外
    }
    if (maxdp[i] <= queryAns) {
        return;                                  // 子树最大 dp 都不优于当前答案
    }
    if (cmax[i] <= qc && dmax[i] <= qd) {
        queryAns = max(queryAns, maxdp[i]);       // 整个包围盒被包含，整块取用
        return;
    }
    if (c[i] <= qc && d[i] <= qd) {
        queryAns = max(queryAns, dp[i]);
    }
    updateAns(qc, qd, ls[i]);
    updateAns(qc, qd, rs[i]);
}
```

外层 `query(rank, qc, qd)` 走树状数组前缀：`for (int i = rank; i > 0; i -= lowbit(i)) updateAns(qc, qd, rootkdt[i]);`

**易错点**：

- `b` 必须离散化成 `rank` 再用树状数组，直接拿 `-10⁹` 级的坐标当下标会炸。
- 排序的四维 tie-break 让"同一个 a"的点也能正常接上（题目允许相等），所以逐点 `query + add` 而不是按 `a` 分批。
- 重构时 `top / topFather / topSide / topDimension` 四件套一起记，`topFather == 0` 说明 subtree 就是整棵树的根。
- 0 号空节点要初始化成 `cmin[0] = dmin[0] = INF`、`cmax[0] = dmax[0] = -INF`，被 `min/max` 合并时才不会污染包围盒。
- 这题的点数到 `5·10⁴`，K-D 树节点开 `MAXT = 500001`；`std::sort` 排不了 `int[4]` 行，用 `qsort` + 四维字典序比较函数。

**复杂度**：每个点插进 `O(log n)` 棵 K-D 树，单棵均摊 `O(√)`，总 `O(n log n √n)` 量级；空间 `O(n log n)`。

---

## 四、崂山白花蛇草水（Code04_LaoshanBaihua）

**题意**：`n q`，两种操作：

- `1 a b v`：在 `(a,b)` 加一个权值 `v` 的点；
- `2 a b c d k`：问左下 `(a,b)`、右上 `(c,d)` 的矩形里第 `k` 大的点权；不足 `k` 个输出 `NAIVE!ORZzyz.`。

所有参数（**包括 k**）都要 `^ lastAns`，`lastAns` 是上一次查询的答案。

**思路推导（保留原作者思路）**：第 k 大 → **值域线段树**（动态开点，值域 `[1, 10⁹]` 不离散化），线段树每个节点挂一棵 `(x,y)` 的 K-D 树，存落在该权值区间里的点，用来**数矩形内的点数**。查询从根开始：先数右半边（权值大的一侧）在矩形里有 `cnt` 个点，`cnt >= k` 就往右走，否则 `k -= cnt` 往左走，走到叶子就是答案。

```cpp
static int query(int a, int b, int c, int d, int k, int l, int r, int i) {
    if (l == r) {
        return l;                                            // 到叶子，权值就是它
    }
    int mid = (l + r) >> 1;
    int cnt = queryCount(a, b, c, d, rootkdt[rseg[i]]);       // 右半边矩形内点数
    if (cnt >= k) {
        return query(a, b, c, d, k, mid + 1, r, rseg[i]);     // 第 k 大在右边
    } else {
        return query(a, b, c, d, k - cnt, l, mid, lseg[i]);   // 右边不够，去左边找第 k-cnt 大
    }
}
```

**易错点**：

- 所有参数都要异或解密，`k` 也是；输出后 `lastAns` 更新成答案，`NAIVE` 时归 `0`。
- `NAIVE` 的输出是 `NAIVE!ORZzyz.`（带感叹号和点），一个字都不能差，且此时 `lastAns = 0`。
- 值域 `[1, 10⁹]` 直接当线段树区间，**不要离散化**——第 k 大问的是真实权值。
- 内存是大坑：`MAXT = 3100001`，每个 K-D 节点占 12 个 `int`（`x,y,ls,rs,siz,xmin,xmax,ymin,ymax` + `lseg,rseg,rootkdt`），约 150 MB，**必须放全局/静态**，放栈上直接爆。
- `queryCount` 数的是"矩形内点的个数"，不是"权值"，别混。

**复杂度**：每次操作 `O(log V)` 层 × 每层 K-D 树 `O(√n)`，总 `O(q log V √n)`；空间 `O(n log V)`。

---

## 五、弹跳（Code05_Jump）

**题意**：`n` 个点、`m` 个弹跳装置（在 `p` 号点，花 `t` 时间可跳到矩形 `[l,r]×[d,u]` 内任意点）。从 1 号点出发，输出到 `2..n` 的最短时间。

**思路推导（保留原作者思路）**：最短路，但"从点到矩形内所有点连边"会有 `O(nm)` 条边，直接炸。**优化建图**：把点建成 K-D 树，另开 `n` 个**虚点** `n + i`（`i` 是 K-D 树节点），虚点向下连自己的点和两个儿子，边权 `0`（`O(n)` 条边）。然后 Dijkstra 时，遇到装置就从整棵树的根开始"把矩形塞进去"：

- 当前子树最短距离 `dist[n+i] <= jdist`，这条路不更优，剪；
- 包围盒和矩形不相交，剪；
- 包围盒**被矩形完全包含**：直接 `heapAdd(jdist, n + i)`，整块拿下，不再往下；
- 只包含当前点：`heapAdd(jdist, i)`；
- 否则递归两个儿子。

```cpp
static void jumpToRectangle(int jl, int jr, int jd, int ju, int jdist, int i) {
    if (i == 0) {
        return;
    }
    if (dist[n + i] <= jdist) {
        return;                       // 虚点已经更优，后面整块都不用再更新
    }
    if (xmax[i] < jl || jr < xmin[i] || ymax[i] < jd || ju < ymin[i]) {
        return;                       // 不相交
    }
    if (jl <= xmin[i] && xmax[i] <= jr && jd <= ymin[i] && ymax[i] <= ju) {
        heapAdd(jdist, n + i);        // 整个区域都在矩形容器内
        return;
    }
    if (jl <= x[i] && x[i] <= jr && jd <= y[i] && y[i] <= ju) {
        heapAdd(jdist, i);            // 只框住了自己这个点
    }
    jumpToRectangle(jl, jr, jd, ju, jdist, ls[i]);
    jumpToRectangle(jl, jr, jd, ju, jdist, rs[i]);
}
```

**易错点**：

- 虚点编号是 `n + i`，真实点 `1..n` 和虚点 `n+1..2n` 两套编号别撞。
- `heapAdd` 必须判 `!vis[i] && dist[i] > d`，否则同一个区域会被反复入堆，Dijkstra 退化成指数级。
- 装置挂在**点**上（`headj[p]`），真实点出堆时枚举它的装置，虚点出堆时走建图的出边，两条路分开。
- `dist[n+i] <= jdist` 这个剪枝是整棵子树的最优松弛，少了它复杂度崩。
- C++ 版（`Code05_Jump2`）用 `ll` 累计距离，Java 版是 `int` + `INF = 1 << 30`；数据极限下 `int` 会溢出，写 C++ 时照原版用 `long long` 更稳。

**复杂度**：建 K-D 树 `O(n log n)`，建图 `O(n)` 条边；每个虚点只入堆一次，每个装置在树上更新 `O(log n)` 段，总 `O((n+m) log² n)` 量级，空间 `O(n)`。

---

## C++ 移植要点

1. **`int[N]` 行数组不能 `std::sort`**。Java 的 `Arrays.sort(int[][], cmp)` 在 C++ 没有等价物——`int[5]` / `int[4]` / `int[2]` 不能赋值，报 `array must be initialized with a brace-enclosed initializer`。改用 `qsort(arr + 1, n, sizeof(arr[0]), cmp)`，并自己补 tie-break（`z` 相同比编号等），否则不稳定排序会让两版答案分叉。
2. **对象数组排序**用 `std::sort` + `bool cmp`；K-D 树建树的"按第几维排"用函数对象 `struct Cmp { int dimension; bool operator()(int a, int b) const; }`，配 `nth_element`。
3. **大数组一律全局/静态**。`Code04` 的 `MAXT = 3100001` 乘 12 个 `int` 约 150 MB，放栈上必崩；`Code02` 的坐标是 `double`，`Code03` 的 `MAXT = 500001`，同理。
4. **`LinkedList` / `HashSet` / `HashMap` 这里用不上**；题里是数组模拟的链式前向星（`headg / nextg / tog`、`headj / nextj / toj`），比 STL 容器快。
5. **`Math.round(double)` → `floor(x + 0.5)`**；`EPS = 1e-8` 照抄别改。
6. **没有 `>>>` 的场景**：这几题只有 `>> 1`、`^ 1`、`(dimension + 1) % 3` 这类非负运算，不涉及 `>>>` 与 `>>` 的差别。真遇到无符号右移要用 `(unsigned)` 强转再 `>>`。
7. **`FastReader` → `ios::sync_with_stdio(false); cin.tie(nullptr);`**，输出直接 `cout`（这几题没有用 `StringBuilder`）。
8. **类方法照留**：Java 的 `public static` 方法在 C++ 里变成 `struct CodeXX { static ... }`，静态数组也放这个 `struct` 里（`inline static`），`main` 用 `#ifndef NO_MAIN` 包住，这样 `tests.cpp` 能 `#define NO_MAIN` 后一起编译做对拍。
9. **递归深度**：`build` / `addKdt` / `dfs` 都是递归，深度是树高 `O(log n)`（替罪羊重构保证），`5·10⁴` 级数据完全安全，所以按原作者的递归写，**没有改写成迭代**。

---

## 正确性验证

`tests.cpp` 里每个文件都写了独立的暴力实现做随机对拍（`solve()` 走真实输入输出，`cin/cout` 重定向到字符串），另外把 `_1`（Java 翻译）和 `_2`（原 C++ 版）两个可执行文件对着同一批随机输入做差分。

| 检查项 | 规模 | 结果 |
| --- | --- | --- |
| Code01 vs 逐子弹扫靶子 | 300 组随机小数据 | 通过 |
| Code02 vs 暴力算球面距离 | 1541 次合法球面查询 | 通过 |
| Code03 vs `O(n²)` dp | 300 组随机小数据 | 通过 |
| Code04 vs 收集点权排序取第 k 大 | 60 组含加密的随机数据 | 通过 |
| Code05 vs 展开点对边跑朴素 Dijkstra | 200 组随机小数据 | 通过 |
| Code01 / 02 / 03 / 04 / 05 两版差分 | 25 / 15 / 30 / 12 / 20 组 | 全部一致 |

手算用例（已实际跑出）：

- **Code01**：两个靶子 `[1,3]×[1,3]`(z=5)、`[2,4]×[2,4]`(z=2)，子弹 `(2,2)`、`(4,4)`。z 小的靶子先吃 `(2,2)`；剩下的靶子吃不到 `(4,4)`。两版都输出 `2` `0`。
- **Code04**：先加 `(1,1)=5`、`(2,2)=7`，再查 `[1,2]×[1,2]` 第 1 大 → `7`，两版一致。
- **Code05**：点在 `(1,1) (5,5) (10,10)`，1 号点有个 `t=2` 覆盖全场的装置 → `2 2`，两版一致。

---

## 本集小结

K-D 树这一集的核心就一句话：**包围盒 + 子树聚合量，能整块用就整块用**。删除靠懒标记加替罪羊重构，修改靠删旧插新，检索靠"最小编号 / 最大 dp / 点数"这三类聚合量剪枝。

真正难的是把它塞进别的结构里：树状数组的每个节点挂一棵（四维偏序），值域线段树的每个节点挂一棵（第 k 大）。这时 K-D 树不再是主角，只是"两维矩形查询"的零件——想清楚外层结构管哪几维、K-D 树管哪两维，题就通了一半。

弹跳是另一种用法：不拿 K-D 树查东西，而是拿它的**树形**当一张"点到矩形"的压缩图，`O(n)` 条虚边就把 `O(nm)` 条边吃掉了。