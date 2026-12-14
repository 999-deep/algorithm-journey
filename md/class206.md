# 206【挺难】K-D 树的删除操作、树套树、优化建图

> 视频：[算法讲解206（B站 · 左程云）](https://www.bilibili.com/video/BV1TXeu6tEtW)

> **适用范围**：C · ACM 省选 / 金牌 —— 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：把 K-D 树从「离线建树 + 矩形查询」推到实战里最难的四种形态——**带删除**（射击场）、**带修改**（摄像头）、**当树状数组 / 线段树的内层树**（四维偏序、矩形第 k 大），以及一个完全不同的用法：**借 K-D 树的树形结构优化建图**（弹跳）。套路是统一的：每个子树维护包围盒和一份聚合信息（编号最小值 / 最大 dp / 点数），查询靠包围盒剪枝，整块被包含时直接取聚合值。

**先学什么**：PPT 前置知识原话：`讲解064 - dijkstra算法`、`讲解109 - 树状数组`、`讲解114 - 开点线段树`、`讲解150 - 替罪羊树`、`讲解160 - 树套树`、`讲解195 - 优化建图`、`讲解205 - K-D树的原理、代码、常见题目`。
对应前置课：[064 Dijkstra](../notes/class064.html)、[109 树状数组](../notes/class109.html)、[114 开点线段树](../notes/class114.html)、[150 替罪羊树](../notes/class150.html)、[160 树套树](../notes/class160.html)、[195 优化建图](../notes/class195.html)、[205 K-D 树](../notes/class205.html)。

## 题目目录

- [Code01：射击场（CF44G）](#p1)
- [Code02：摄像头的修改和查询（P11716）](#p2)
- [Code03：四维偏序最长链（P3769）](#p3)
- [Code04：崂山白花蛇草水（LOJ 6016 / P4848）](#p4)
- [Code05：弹跳（P5471）](#p5)

**文件**：

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 射击场 | CF44G（洛谷） | [Code01_ShootingGallery1.cpp](../cpp/class206/Code01_ShootingGallery1.cpp)、[Code01_ShootingGallery2.cpp](../cpp/class206/Code01_ShootingGallery2.cpp) | `n`；`n` 行 `l r d u z`；`m`；`m` 行 `x y`；输出每发子弹命中的靶号，没中输出 0 |
| 摄像头 | 洛谷 P11716 | [Code02_CameraRelocationAndQueries1.cpp](../cpp/class206/Code02_CameraRelocationAndQueries1.cpp)、[Code02_CameraRelocationAndQueries2.cpp](../cpp/class206/Code02_CameraRelocationAndQueries2.cpp) | `n m a b`；`n` 行坐标；`m` 行操作，参数用上一问答案加密 |
| 四维偏序 | 洛谷 P3769 | [Code03_4DPartialOrder1.cpp](../cpp/class206/Code03_4DPartialOrder1.cpp)、[Code03_4DPartialOrder2.cpp](../cpp/class206/Code03_4DPartialOrder2.cpp) | `n`；`n` 行 `a b c d`；输出最长链长度 |
| 崂山白花蛇草水 | LOJ 6016 / 洛谷 P4848 | [Code04_LaoshanBaihua1.cpp](../cpp/class206/Code04_LaoshanBaihua1.cpp)、[Code04_LaoshanBaihua2.cpp](../cpp/class206/Code04_LaoshanBaihua2.cpp) | `n q`；`1 a b v` 加点、`2 a b c d k` 查矩形第 k 大；参数全 `^ lastAns` |
| 弹跳 | 洛谷 P5471 | [Code05_Jump1.cpp](../cpp/class206/Code05_Jump1.cpp)、[Code05_Jump2.cpp](../cpp/class206/Code05_Jump2.cpp) | `n m w h`；`n` 行坐标；`m` 行 `p t l r d u` |

另有 [tests.cpp](../cpp/class206/tests.cpp)：把五个 `_1` 实现和暴力对拍，`all pass`。

---

## 一、Code01：射击场（CF44G）

**题目**：有 `n` 个靶子，第 i 个是矩形 `[l,r]×[d,u]`、深度 `z`；有 `m` 发子弹，每发是一个坐标 `(x,y)`。子弹沿深度方向飞，**命中 z 最小（离镜头最近）的、还活着的、包含它的靶子**，命中后该靶子消失。按输入顺序输出每发子弹命中的靶号，没命中输出 `0`。

**关键观察**：这题最自然的想法是「把子弹挂到靶子上」，但靶子是矩形，子弹是点，只能反过来做——**在子弹集合上建 K-D 树**，按 `z` 从小到大处理靶子，每次问「这个矩形里编号最小的活子弹是谁」。编号最小很重要：靶子先被处理，就说明它更近，谁先抢到子弹谁赢。于是问题变成二维矩形里的**动态最小值 + 删除**。

**状态与不变量**：
- `alive[i]` 标记子弹是否还在；`aliveSiz[i]` 是子树里活子弹个数（**不是**总结点数）。
- `idmin[i]` 是子树里活子弹的最小编号，空树为 `INF`。
- 删除只在叶子路径上把 `alive` 置 false，再 `maintain` 上去；不真正摘除节点。
- 平衡判据用 `aliveSiz`：`ALPHA * aliveSiz[i] >= max(aliveSiz[ls], aliveSiz[rs])`，`ALPHA = 0.7`。失衡时从 `top` 子树收集**活节点**重建，死节点直接丢弃。

**关键一步**：查询时先看聚合值再决定走不走：

```cpp
if (i == 0 || aliveSiz[i] == 0 || idmin[i] >= bullet) return;   // 已有更小答案，整棵剪掉
if (xmax[i] < ql || qr < xmin[i] || ymax[i] < qd || qu < ymin[i]) return;
if (ql <= xmin[i] && xmax[i] <= qr && qd <= ymin[i] && ymax[i] <= qu) {
    bullet = min(bullet, idmin[i]);   // 整块被包含，一次拿完
    return;
}
if (alive[i] && ql <= x[i] && x[i] <= qr && qd <= y[i] && y[i] <= qu)
    bullet = min(bullet, i);
```

**为什么按这几版演进**：
- `Code01_ShootingGallery1`：手写 `partition + randSelect` 选中间点建树，靶子用 `qsort` 按 `(z, 编号)` 排，等价于 Java 的「按 z 稳定排序」。
- `Code01_ShootingGallery2`：建树换成 `std::nth_element`，代码短一截，平均复杂度同样是线性选择；但 `std::sort` 的比较器 `ZCmp` **只比 z**，`z` 相同的靶子先后顺序不再有保证，见下面的待核实。

**边界与易错**：
- `idmin[0]` 必须置 `INF`，`aliveSiz[0] = 0`，否则空树的聚合值会把答案压成 0。
- 查询里的 `idmin[i] >= bullet` 是**必要剪枝**，去掉它答案仍对，但会被卡成暴力。
- `maintain` 里先算 `siz/aliveSiz` 再算包围盒，包围盒要用 `min(x[i], min(xmin[l], xmin[r]))` 的写法；`x[0] = y[0] = 0` 不能参与。
- 删除后必须 `rebuild()`，否则反复删同一侧会让树退化成链。
- 输出按**子弹**顺序，不是命中顺序；`ans` 数组初值 0。
- `z` 相同的两个靶子若矩形有交，谁先处理会改变某发子弹的归属；题面是否保证 `z` 互不相同待核实。`_1` 用 `(z,编号)` 保证稳定，`_2` 不保证，两版在这种数据上可能给出不同答案（两者各自都符合「同一深度谁先打」的未定义约定）。

**自测**：两个靶子矩形完全相同 `[0,2]×[0,2]`，`z` 分别为 5、1，一发子弹 `(1,1)`：

```
2
0 2 0 2 5
0 2 0 2 1
1
1 1
```

预期 `2`。本次已运行，两版都输出 `2`；如果按 `z` 从大到小处理会输出 `1`，这条能抓住深度顺序写反。

**复杂度**：建树 O(m log m)（随机选择第 k 小是期望线性，但逐层是 O(m log m)）；每个靶子一次矩形最小值查询，期望 O(√m)；每次删除后的重构均摊 O(log m)。总 O(n√m + m log m)，空间 O(m)。

---

## 二、Code02：摄像头的修改和查询（P11716）

**题目**：三维空间里有 `n` 个摄像头，`m` 次操作：`0 id x y z` 把 `id` 号摄像头挪到 `(x,y,z)`；`1 x y z r` 查询**到 `(x,y,z)` 距离恰为 `r` 的球面**上的那个摄像头，输出编号。所有参数都按上一问答案 `lastAns` 加密，`lastAns` 初值 `0.1`，加密函数 `f(x)=a*x-b*sin(x)`。

**关键观察**：球面查询不是「半径 r 的球内」，而是**距离落在 `[r-ε, r+ε]` 的一层壳**。K-D 树剪枝要同时用两个量：球心到包围盒的**最近距离**和**最远距离**，`mindist > high` 或 `maxdist < low` 才整棵剪掉。因为题目保证答案唯一，找到一个就可以一路返回，不用把整棵树搜完。

**关键一步**：

```cpp
double low = max(0.0, qr - EPS); low = low * low;
double high = qr + EPS;          high = high * high;
// 剪枝：整个包围盒都在壳外
if (mindist(qx,qy,qz,i) > high || maxdist(qx,qy,qz,i) < low) return 0;
// 命中就返回，不再看另一侧
int ans = query(..., ls[i]);
return ans != 0 ? ans : query(..., rs[i]);
```

解密也不能省：`decode` 在 `[lastAns*l+1, lastAns*r+1]` 上二分 60 次，`f(mid) <= encrypt` 就往右收；坐标范围 `[-100,100]`、编号 `[1,n]`、半径 `[0,400]`（三维每维差最多 200，欧氏距离 < 347）。

**为什么按这几版演进**：`_1` 用随机选择第 k 小建树；`_2` 换 `nth_element`，其余一字不差。改动只影响建树，不影响查询。

**边界与易错**：
- `EPS = 1e-8`：太小会被浮点误差骗，太大可能把壳外的点也框进来。
- `low` 要 `max(0, r-EPS)` 再平方；不取 0 的话负半径平方又变正，逻辑就错了。
- `Math.round(x)` 在 Java 是 `floor(x+0.5)`，C++ 里写 `(int)floor(x + 0.5)`，直接 `round` 对负数语义不同。
- 移动操作是**先删后加**：`remove(cameraToKdt[camera])` 之后 `add(...)` 新节点，`cameraToKdt` 要同步更新；`kdtToCamera` 是反查表，两个名字别写反。
- 逐维轮换用 `(d + 1) % 3`，三维不能写成 `d ^ 1`。
- 查询的 `aliveSiz[i] == 0` 也要剪，删除后的空壳子树不该再进。
- 递归深度：替罪羊重构保证 O(log n)，不会爆栈。

**自测**：两个摄像头 `(0,0,0)`、`(1,0,0)`，从 `(0,0,0)` 查半径 1 的球面：

```
2 1 1 0
0 0 0
1 0 0
1 1 1 1 1.1
```

预期 `2`（密文 1.1 解出半径 1，壳上是 2 号）。本次已运行，两版都输出 `2`；如果把球面退化成「球内」，会输出 1，这条能抓住 `low` 没用上。

**复杂度**：建树 O(n log n)；每次操作期望 O(√n)（三维 K-D 树矩形/球壳查询的实际访问量），加 60 次二分；总 O(m√n)，空间 O(n)。

---

## 三、Code03：四维偏序最长链（P3769）

**题目**：给 `n` 个四元组 `(a,b,c,d)`，求最长的链，链上相邻两个满足四个维度都**不超过**（`<=`，允许相等）。`n ≤ 5×10⁴`。

**关键观察**：四维没法直接上 K-D 树，先把第一维「拍平」：按 `(a,b,c,d)` 字典序排序，则 `a` 天然有序，且 `a` 相同的点里 `b` 也非降。剩下的三维里，`b` 用**树状数组**做前缀，`(c,d)` 两维交给**每个树状数组节点挂一棵 K-D 树**。查询「`b` 排名 ≤ rank、`c ≤ qc、d ≤ qd 的最大 dp」，就是树状数组的 `i -= lowbit` 链上每棵 K-D 树各查一次，取 max。

**关键一步**：`(c,d)` 的二维前缀最大值，靠 `maxdp` 剪枝 + 整块取用：

```cpp
if (cmin[i] > qc || dmin[i] > qd) return;          // 整块在查询区域外
if (maxdp[i] <= queryAns) return;                  // 不可能更优
if (cmax[i] <= qc && dmax[i] <= qd) {              // 整块被包含
    queryAns = max(queryAns, maxdp[i]); return;
}
if (c[i] <= qc && d[i] <= qd) queryAns = max(queryAns, dp[i]);
```

主循环是 `cur = query(ranking[i], c, d) + 1; add(ranking[i], c, d, cur);`——**先查后插**，保证不会用自己更新自己。

**为什么按这几版演进**：`_1` 手写随机选择建树；`_2` 用 `nth_element`。两版的 `prepare()` 完全一样：`qsort` 四维字典序 → 取 `b` 做离散化排名，`b` 相同则按排序后的下标给不同排名（因为允许 `<=`，相同 `b` 要能互相接）。

**边界与易错**：
- `cmin[0] = dmin[0] = INF`、`cmax[0] = dmax[0] = -INF`、`maxdp[0] = 0`，三个哨兵缺一不可。
- 排序必须**四维全比**，只比 `a` 会让 `a` 相同、`b` 更大的点排到前面，链就接反了。
- `b` 的排名要在排序后按数组下标离散化，不能直接拿 `b` 的值当下标（`b` 可能是 1e9）。
- `MAXT = 500001` 是按 `n log n / 2` 估的节点上限，必须开全局；开在栈上直接崩。
- 相等元素的处理：`a` 相同也能接（题目允许 `<=`），但字典序排序后同 `a` 的点按 `b,c,d` 递增，配合 `b` 的同值排名，刚好不漏。若题目改成严格小于，这套写法要重排/去重。
- `qsort` 比较函数返回值必须是负数/0/正数，别写 `bool`。

**自测**：两个点，第二个 `d` 更小，不构成链：

```
2
1 1 1 5
2 1 1 1
```

预期 `1`。本次已运行，两版都输出 `1`；若查询时漏掉 `d` 维，会误判成 `2`，这条正好抓这个错。

**复杂度**：排序 O(n log n)；每个点做 O(log n) 次树状数组查询，每次在 K-D 树上期望 O(√n)，总 O(n log n √n) 的上界、实际远小于它；节点数 O(n log n)，空间 O(n log n)。

---

## 四、Code04：崂山白花蛇草水（LOJ 6016 / P4848）

**题目**：`n×n` 网格，`q` 次操作：`1 a b v` 在 `(a,b)` 加一个权值 `v` 的点；`2 a b c d k` 问左下 `(a,b)`、右上 `(c,d)` 矩形内第 `k` 大的权值。点数不足 `k` 输出 `NAIVE!ORZzyz.`。**强制在线**：所有参数（包括 `k`）先和 `lastAns` 异或；输出 NAIVE 时 `lastAns = 0`，否则 `lastAns` 是答案。

**关键观察**：第 k 大可以二分权值，但那样每次查询多一个 log 且要可持久化；正解是**值域线段树套 K-D 树**：外层线段树按权值 `[1,10⁹]` 动态开点，每个节点挂一棵 K-D 树，存「权值落在这一段里的所有点」的坐标。查询第 k 大时从根往下走：先数右半边（大权值）矩形里的点数 `cnt`，`cnt >= k` 就往右，否则 `k -= cnt` 往左。

**关键一步**：

```cpp
int cnt = queryCount(a, b, c, d, rootkdt[rseg[i]]);
if (cnt >= k) return query(a, b, c, d, k, mid + 1, r, rseg[i]);
else          return query(a, b, c, d, k - cnt, l, mid, lseg[i]);
```

插入时沿值域边走边 `addKdt`，每个外层节点里的 K-D 树都要插这个点；`queryCount` 用包围盒：完全在外返回 0、完全在内返回 `siz[i]`、否则看自己再递归两侧。

**为什么按这几版演进**：`_1` 手写随机选择建树；`_2` 用 `nth_element`（并通过 `Cmp` 比较 `(x,y)`），两版查询/插入逻辑完全一样。

**边界与易错**：
- 所有参数都要 `^ lastAns`，**`k` 也要**；漏掉 `k` 是最常见 WA。
- 查询前先判 `queryCount(rect, rootkdt[rootseg]) >= k`，不足直接输出 `NAIVE!ORZzyz.` 并把 `lastAns` 置 0；直接进 `query` 会走到空分支或返回错值。
- 输出串必须精确：`NAIVE!ORZzyz.` 结尾有英文句点。
- `MAXT = 3100001`，12 个 `int` 数组一起约 **150MB**，必须全局/静态；开在函数里必爆栈。
- `xmin[0]=ymin[0]=INF`、`xmax[0]=ymax[0]=-INF`、`siz[0]=0`；K-D 树的 `rootkdt[0]=0`。
- 权值范围固定 `1..10⁹`，不要按读入的最大值开线段树。
- 删除操作没有，但重构（`top`/`topFather`/`topSide`/`topDimension`）在插入时仍要清零，否则会拿上一次的脏 `top` 去重建。
- 坐标范围：代码只把 `n` 读进来没有使用，点的坐标由数据保证在网格内；`n` 的具体上限待核实。

**自测**：先加 `(1,1,7)`、查 `(1,1)-(1,1)` 第 1 大得 7；再用 `lastAns=7` 加密加点 `(2,2,10)`、加密查询得 10；最后用 `lastAns=10` 加密查第 5 大，点数不足：

```
5 5
1 1 1 7
2 1 1 1 1 1
1 5 5 13
2 6 6 5 5 6
2 11 11 8 8 15
```

本次已运行，两版输出都是：

```
7
10
NAIVE!ORZzyz.
```

这条同时抓「忘异或 k」和「NAIVE 后没把 lastAns 清 0」。

**复杂度**：每次插入沿值域 O(log 10⁹) 个节点、每个节点 K-D 插入均摊 O(log q)，共 O(log V log q)；每次查询 O(log V) 个外层节点，每个节点矩形计数期望 O(√q)，总 O(log V √q)；空间 O(q log V)，卡在 `MAXT` 附近。

---

## 五、Code05：弹跳（P5471）

**题目**：`n` 个点（坐标 `(x,y)`）、`m` 个弹跳装置，装置 `j` 在 `p` 号点，花 `t` 时间能跳到矩形 `[l,r]×[d,u]` 内任意点。从 1 号点出发，装置可重复用、起点可重复当落点，保证能到所有点，求到 2..n 的最短时间。

**关键观察**：直接建图是「每个装置向矩形内所有点连边」，边数 O(nm)。利用**静态 K-D 树的子树就是若干个矩形块**这一性质做优化建图：为每个 K-D 树节点 `i` 建一个虚点 `n+i`，虚点向「自己这个真实点」和「左右儿子虚点」连 0 权边。于是「跳到矩形内所有点」只需向 O(√n) 个**被矩形完整包含的子树虚点**连 `t` 权边，再在这 2n 个点上跑 Dijkstra。真实点没有出边（只有挂着的装置），虚点没有装置（只有树边），天然分层。

**关键一步**：边递归边收紧 `dist`，三个剪枝缺一不可：

```cpp
if (dist[n + i] <= jdist) return;                       // 这个整块已经有更优到达方式
if (xmax[i] < jl || jr < xmin[i] || ymax[i] < jd || ju < ymin[i]) return;  // 整块在矩形外
if (jl <= xmin[i] && xmax[i] <= jr && jd <= ymin[i] && ymax[i] <= ju) {
    heapAdd(jdist, n + i);                              // 整块被包含，连虚点
    return;
}
if (jl <= x[i] && x[i] <= jr && jd <= y[i] && y[i] <= ju) heapAdd(jdist, i);  // 单点命中
```

`heapAdd` 里 `!vis[i] && dist[i] > d` 才入堆；Dijkstra 弹出真实点时枚举它的装置、弹出虚点时沿建好的树边松弛。

**为什么按这几版演进**：`_1` 手写 `randSelect` 建树，`_2` 用 `nth_element`；两版都保留「虚点 n+i」和三个剪枝。

**边界与易错**：
- 虚点编号是 `n+i`，数组要开到 `2n`；`dist` 初始化到 `2n`，只初始化 `n` 会读到脏值。
- `xmin[0]=ymin[0]=INF`、`xmax[0]=ymax[0]=-INF`，建树前设好。
- `dist[n+i] <= jdist` 这个剪枝依赖「虚点的 dist 只会被更小的 jdist 刷新」，必须在 `heapAdd` 之前判。
- 装置列表用链式前向星挂在真实点上，`headj` 要给 0；`headg` 同理。
- 同一装置可以被同一真实点多次触发，靠 `vis` 和 `dist` 去重，不要额外加「装置用过」标记。
- 两版的 `dist` 都是 `int`（`INF = 1<<30`），C++ 版**没有**用 `long long` 存距离；路径和可能逼近 `2³⁰`，若题目数据更大要换成 `long long` 并同步改 `heapAdd`。旧稿说 `_2` 用 `long long` 累计，与代码不符，已按代码改正。
- `m` 的上限与 `t` 的范围待核实（代码只按 `MAXN=200001` 开）。

**自测**：两点 `(1,1)`、`(2,2)`，1 号点的装置花 3 能跳到 `[1,2]×[1,2]`：

```
2 1 10 10
1 1
2 2
1 3 1 2 1 2
```

预期 `3`。本次已运行，两版都输出 `3`；若把「整块包含」的 `heapAdd(n+i)` 误写成 `heapAdd(i)`，会少掉子树里其他点，大数据才炸，小数据仍过——所以这条只能验证主路径。

**复杂度**：建树 O(n log n)、虚边 O(n)；每个装置查询摊到 O(√n) 个块，Dijkstra 的堆操作 O((n+m) log n) 次，总上界 O(m√n + (n+m) log n)，空间 O(n+m)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 选第 k 小 | Java 用 `Random` 手写 `partition/randSelect`；C++ `_1` 用 `mt19937` 复刻，`_2` 直接用 `nth_element`（平均线性，但相同元素的分组不保证和随机版一致） |
| 排靶子 | Java 按 `z` 稳定排序；C++ `_1` 用 `qsort` 按 `(z,编号)` 手动补稳定，`_2` 的 `std::sort` 只比 `z`，`z` 相同不保证顺序 |
| 排数组行 | Java 比较器排 `int[]`；C++ 里 `int[4]/int[6]` 不可赋值，不能 `std::sort`，要用 `qsort` 整行搬 |
| 大数组 | Java 都在堆上；C++ 必须全局/静态，Code04 约 150MB，Code03 节点数 5×10⁵ |
| 三维轮换 | Java `d == 0 ? 1 : d == 1 ? 2 : 0`；C++ 写 `(d + 1) % 3` |
| 四舍五入 | Java `Math.round` = `floor(x+0.5)`；C++ 要显式 `floor(x+0.5)`，`round` 对负数不同 |
| 输入 | Java `FastReader`；C++ 关同步 `cin`，输出 `'\n'` 不用 `endl` |
| 递归深度 | 替罪羊重构保证 O(log n)，两种语言都不用担心爆栈；但 K-D 树的 `build` 是递归的，节点数大时要确认栈够 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译命令（先设临时目录；本集数组全是静态/全局，栈参数只是保险）：

```powershell
$env:TMP="$PWD\tmpdir\tmp"; ../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" <file>.cpp -o <exe>
```
- 编译结果：本集 10 个实现 + `tests.cpp` 共 11 个文件，**0 error、0 warning**（GCC 16.2）。
- `tests.cpp` 实跑（1.66s）：

```
===== class206 暴力对拍 =====
Code01_ShootingGallery1 : 300 组随机小数据 对拍通过
Code02_CameraRelocationAndQueries1 : 1541 次合法球面查询 对拍通过
Code03_4DPartialOrder1 : 300 组随机小数据 对拍通过
Code04_LaoshanBaihua1 : 60 组随机小数据（含加密）对拍通过
Code05_Jump1 : 200 组随机小数据 对拍通过
===== 全部通过 =====
```

- 手算用例实跑（每题的 `_1` 与 `_2` 输出逐字节一致）：
  - Code01：`1 / 0`（一个靶矩形覆盖 `(1,1)` 那一发、另一个只覆盖 `x=0,y=10`）；另跑 `2`（两靶同矩形、深度 5 与 1）。
  - Code02：`1`（单个摄像头，半径 0 的壳）；另跑 `2`（两摄像头、半径 1 的壳）。
  - Code03：`4`（四点链）；另跑 `1`（`d` 维断链）。
  - Code04：`7 / 10 / NAIVE!ORZzyz.`。
  - Code05：`3`。
- 待核实：`z` 相同靶子的处理约定；Code02 的 `n,m` 上限；Code04 的 `n` 上限与内存限制；P3769 相等元素能否成链；P5471 的 `m`、`t` 范围；两版在 `z` 并列的射击场数据上是否真的一致。

</details>
