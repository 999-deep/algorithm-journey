# 164【挺难】Kruskal 重构树的原理和相关题目

> **适用范围**：C · ACM 省选 / 金牌 — 可持久化、树套树、树链剖分、整体二分、CDQ、分块、莫队、点分治，纯 ACM 省选内容

> 对应 PPT：算法讲解164【挺难】Kruskal重构树的原理和相关题目（左程云）
> 前置：056 并查集、061 Kruskal、118 树上倍增与 LCA（含 dfs 迭代化）、064 Dijkstra、117 倍增/ST 表、110 线段树、157/158 可持久化线段树。

这一集只有一个中心技巧：**Kruskal 重构树**。做法不复杂——按边权顺序做 Kruskal，每次要把两个连通块合并时，不把它们直接连边，而是新建一个点，让两个块的根都挂到新点下面，新点的点权就等于这次合并所用的边权。做完以后原来的森林变成了一棵二叉树（叶子里是原图的点，内部点是一次次合并）。

这个结构的好处全在“子树”两个字上：因为沿根方向的点权是单调的（升序建就单调不降，降序建就单调不增），“只走边权 ≥/≤ 某个阈值的边能到达哪些点”这句话，被翻译成了“从某个点往上爬，爬到点权还满足条件的最高祖先，取这个祖先的子树”。子树在 dfs 序上是一段连续的区间，于是树上问题立刻变成区间问题，"区间最值"、"区间最大点权"、"区间第 k 大"这些现成工具全部可以直接接上去。

所以这一集的排法是一条“模版 → 组合”的线：题目 1、2、3 是纯模版，分别演示“升序建树求最小瓶颈”“降序建树 + 树上爬 + 挂起修改”“升序建树 + 二分答案”；题目 4、5、6、7 则是重构树分别和 Dijkstra、ST 表求 LCA、线段树、可持久化线段树拼起来。这也正是 PPT 里把 064/117/110/157/158 列为前置的原因——重构树本身十几行，难的是它后面挂的那个东西。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 星际导航 | 洛谷 P2245 | [Code01_KruskalRebuild1.cpp](../cpp/class164/Code01_KruskalRebuild1.cpp)、[Code01_KruskalRebuild2.cpp](../cpp/class164/Code01_KruskalRebuild2.cpp) | 读 n m + m 条边 + q 组询问；输出最小瓶颈值或 impossible |
| youyou的军训 | 洛谷 P9638 | [Code02_Training1.cpp](../cpp/class164/Code02_Training1.cpp)、[Code02_Training2.cpp](../cpp/class164/Code02_Training2.cpp) | 读 n m q + m 条边 + q 个操作；输出操作 2 的可达点数 |
| Stamp Rally | AtCoder AGC002 D / 洛谷 AT_agc002_d | [Code03_StampRally1.cpp](../cpp/class164/Code03_StampRally1.cpp)、[Code03_StampRally2.cpp](../cpp/class164/Code03_StampRally2.cpp) | 读 n m + m 条边 + q 组询问；输出每组的最小最大编号 |
| 归程 | 洛谷 P4768 | [Code04_Journey1.cpp](../cpp/class164/Code04_Journey1.cpp)、[Code04_Journey2.cpp](../cpp/class164/Code04_Journey2.cpp) | 多组：n m + m 条带 l a 的边 + q 组强制在线询问 |
| Qpwoeirut and Vertices | Codeforces CF1706E / 洛谷 CF1706E | [Code05_UntilConnect1.cpp](../cpp/class164/Code05_UntilConnect1.cpp)、[Code05_UntilConnect2.cpp](../cpp/class164/Code05_UntilConnect2.cpp) | 多组：n m + m 条边 + q 组 [l,r]；输出最小 k |
| Graph and Queries | Codeforces CF1416D | [Code06_GraphQueries1.cpp](../cpp/class164/Code06_GraphQueries1.cpp)、[Code06_GraphQueries2.cpp](../cpp/class164/Code06_GraphQueries2.cpp) | 读 n m q + 点权 + m 条边 + q 个操作；输出每次查询的答案 |
| Peaks | 洛谷 P7834 | [Code07_Peaks1.cpp](../cpp/class164/Code07_Peaks1.cpp)、[Code07_Peaks2.cpp](../cpp/class164/Code07_Peaks2.cpp) | 读 n m q + 点权 + m 条边 + q 组强制在线询问；输出第 k 大或 -1 |
| 对拍/自测 | — | [tests.cpp](../cpp/class164/tests.cpp) | 把 14 个文件以命名空间形式包含进来，跑样例 + 边界 + 随机对拍 + 大样例互拍 |

每一题都有两个 Java 文件，C++ 里一一对应翻译成两个 cpp：1 版沿用 `int[][]` 存边、顺手用 `qsort`（04 的边是 4 个字段，同样按数组排），2 版换成 `Edge` 结构体 + `std::sort`。两版逻辑一致，都保留、都编译、都参与互拍。

## 题目1 洛谷 P2245 星际导航

**老师的思路**：按边权**升序**做 Kruskal，边权当作新内部点的点权建重构树。升序保证根方向点权单调不降，那么 x、y 的 LCA 就是“第一次把这两块连起来的边”，它的点权就是答案（minimax 路径 = 最小瓶颈路）。不连通就输出 `impossible`。

**数据结构**：`nodeKey[]`（内部点权）+ `stjump[][]`/`dep[]` 倍增 LCA + 双并查集（`father[]` 给建树用，`head/nxt/to` 链式前向星存重构树）。叶子点权记 0，`stjump[root][*] = 0`、`dep[0] = 0`。

**关键代码**：

```cpp
father[fx] = father[fy] = ++cntu;
nodeKey[cntu] = edge[i][2];
addEdge(cntu, fx);
addEdge(cntu, fy);
```

```cpp
if (stjump[a][p] != 0 && dep[stjump[a][p]] >= dep[b]) a = stjump[a][p];
```

**边界**：x == y 时 LCA 就是自己，原点点权 0，答案 0；图可以不连通，重构出来是森林，要对每个根都做一次 dfs 求倍增表；`MAXK` 只开到 2n+1，内部点最多 n-1 个，别写 `2*n+2` 越界。

**易错点**：LCA 的 `>=` 依赖 `dep[stjump[a][p]]` 在 a 爬到根时读 `dep[0] = 0`，所以 0 号点必须清零；递归 dfs 在 n = 1e5 的链上会爆栈（1 版里额外写了个迭代的 `dfs2`，用显式栈算 dep 和倍增表）。

**复杂度**：建树 O(m log m)，每次询问 O(log n)，总 O(m log m + q log n)。

## 题目2 洛谷 P9638 youyou的军训

**老师的思路**：把“只走边权 ≥ limit 的边”变成“按边权**降序**建树 + 往上爬到最后一个点权 ≥ limit 的祖先”，答案是这个祖先子树里原点的个数（`leafsiz`）。重点是修改：题面保证任何时刻边权互不相同且**排名不变**，所以最小生成树的结构永远不变，改一条边的权值等价于改它在树上对应内部点的 `nodeKey`，不需要重建。

**数据结构**：降序重构树 + 倍增 + `leafsiz`（dfs 时累加）；`edgeToTree[x]` 记录第 x 条边对应哪个内部点（被 Kruskal 跳过的边是 0，不用改）；两个“挂起”数组 `pendEdge/pendVal`。

**关键代码**：

```cpp
if (stjump[u][p] != 0 && nodeKey[stjump[u][p]] >= limit) u = stjump[u][p];
```

```cpp
// 操作 1：先把收集到的修改刷进 nodeKey，再更新 limit
for (int k = 1; k <= cntp; k++) {
    nodeKey[edgeToTree[pendEdge[k]]] = pendVal[k];
}
cntp = 0;
std::cin >> limit;
```

**边界**：limit 可以大到超过所有边权，此时只有 x 自己，答案 1；limit 可以为 0（样例 2 里就有 `1 30` 和 `1 280` 两头）。

**易错点**：降序树爬树条件是 `>=`，方向搞反答案直接变成 1 或者整棵树；操作 3 必须挂起到**下一次操作 1** 才生效，不能立刻改；`edgeToTree` 为 0 的边（被跳过的重边）改了对结果没有影响，但不能去改 nodeKey[0]。

**复杂度**：O(m log m + (q + 修改次数) log n)。

## 题目3 AtCoder AGC002 D Stamp Rally

**老师的思路**：边按输入顺序编号，编号就是权。升序建重构树后，“只走编号 ≤ limit 的边，从 x 能到多少点” = 爬到点权 ≤ limit 的最高祖先，取 `leafsiz`；x、y 爬到同一个祖先就取一份，否则两份相加。答案对 limit 单调，二分 [1, m]。

**数据结构**：升序重构树 + 倍增 + `leafsiz`，`check(x, y, z, limit)` 返回并集大小。

**关键代码**：

```cpp
if (stjump[a][p] != 0 && nodeKey[stjump[a][p]] <= limit) a = stjump[a][p];
...
return x == y ? leafsiz[x] : leafsiz[x] + leafsiz[y];
```

**边界**：`3 ≤ z ≤ n`，全图连通所以 limit = m 一定有解；x == y 时并集只算一份（模版要能处理这种情况）。

**易错点**：两个点都要先各自爬到顶再判相等，不能爬一个判一个；二分写闭区间 [1, m] 且 `check(mid)` 为真则 `right = mid`。

**复杂度**：O(m log m + q log m log n)。

## 题目4 洛谷 P4768 归程

**老师的思路**：把一次行程拆成两段。开车段只能走海拔 > p 的边，用**降序**重构树（点权 = 海拔）爬到最后一个点权 > p 的祖先，得到“能开车到达的点集”；步行段是这些点到 1 号点的最短路，先在原图上从 1 跑 Dijkstra 得到 `dist`，再在建树时把 `mindist[u] = min(mindist[子]) ` 预处理到每个内部点上。答案就是那个祖先的 `mindist`。题目强制在线，必须按 `lastAns` 解码。

**数据结构**：邻接表（原图）+ Dijkstra 堆 + 降序重构树 + 倍增 + `mindist[]`。

**关键代码**：

```cpp
if (stjump[node][p] != 0 && nodeKey[stjump[node][p]] > line) node = stjump[node][p];
...
x = (inX + k * lastAns - 1) % n + 1;
y = (inY + k * lastAns) % (s + 1);
```

**边界**：p ≥ 所有海拔时一条边都开不了，答案就是 `dist[v]`；p = 0 时所有边都能开，答案 0；多测，每组的 `clear()` 要把 `headg/headk/dist/visit/nodeKey/mindist/stjump` 和 `cntg/cntk` 全部清空。

**易错点**：条件是**严格大于** p（`> line`），写成 `>=` 会让“海拔恰好等于 p 的边”被当成能开；`dist` 最大约 2e5 × 1e4 = 2e9，Java 用 `int` 刚好够，C++ 也照用 `int`，但千万别再拿它做加法；多测不清空会在第二组直接错或者挂。

**复杂度**：Dijkstra O(m log n) + 建树 O(m log m) + 每组询问 O(log n)。

## 题目5 CF1706E Qpwoeirut and Vertices

**老师的思路**：编号当权，升序建重构树。区间 [l, r] 在“只用编号 ≤ k 的边”下全部连通，等价于这些点在树上爬到点权 ≤ k 的某个祖先时落在同一个点——而**一个点集的 LCA 等于其中 dfs 序最小和最大两点的 LCA**。所以答案 = `nodeKey[lca(区间内 dfn 最小的点, 区间内 dfn 最大的点)]`，dfn 的区间极值用 ST 表 O(1) 取。

**数据结构**：升序重构树 + 倍增 LCA + 对 dfn 数组的 ST 表（min 和 max 各一张）。

**关键代码**：

```cpp
int x = seg[dfnmin(l, r)];
int y = seg[dfnmax(l, r)];
return nodeKey[lca(x, y)];
```

**边界**：l == r 答案 0（不需要任何边）；多测要清 `cntg/cntk/cntd/cntu/dfn/lg2` 和 ST 表；题目保证 m 条边把 n 个点连通，所以一定有解。

**易错点**：极值取的是 **dfn** 的极值，再去查对应**点**，不是对点编号取极值；ST 表 `lg2[0]` 的边界；区间长度 1 时 `dfnmin` 要能返回自己。

**复杂度**：建树 O(m log m)，ST 表 O(n log n)，每组询问 O(log n)（LCA）。

## 题目6 CF1416D Graph and Queries

**老师的思路**：删边没法增量维护，反过来做。先给每条边赋“删除时间”当权：没被删的边按出现顺序给 1..，被删的边按被删的先后**倒着**给更大的权（越早删权越大）；然后升序 Kruskal 建树。这样“当前还没被删的边”正好是权 ≤ limit 的边，`limit` 从 m 开始，每遇到一次删边操作减一。查询时从 x 爬到点权 ≤ limit 的最高祖先，子树在 dfs 序上是区间，用线段树维护“区间点权最大值的 dfn”，取出来输出并单点置 0。

**数据结构**：prepare 赋权 + 升序重构树 + 倍增 + 按 dfn 的线段树（维护最大值）。

**关键代码**：

```cpp
void prepare() {
    for (int i = 1; i <= q; i++) if (ques[i][0] == 2) edge[ques[i][1]][2] = -1;
    int weight = 0;
    for (int i = 1; i <= m; i++) if (edge[i][2] != -1) edge[i][2] = ++weight;
    for (int i = q; i >= 1; i--) if (ques[i][0] == 2) edge[ques[i][1]][2] = ++weight;
}
```

```cpp
int anc = getAncestor(x, limit);
int dfn = query(leafDfnMin[anc], leafDfnMin[anc] + leafsiz[anc] - 1, 1, n, 1);
int ans = node[leafseg[dfn]];
update(dfn, 0, 1, n, 1);
```

**边界**：可以没有任何操作 1（不输出）；点权取走就变 0，后面查不到；`limit` 初值 m，每删一条边减一，删到最后一次操作时 limit 可能已经是 0。

**易错点**：权值方向（越早删的边权越大，这样倒序 Kruskal 才等价于正序恢复）；prepare 里必须先把被删边标 -1 再赋权，否则会重复赋；必须先读完所有操作才能赋权；线段树下标是 dfn，不是点编号。

**复杂度**：O((n + m + q) log n)，空间 O(n + m)。

## 题目7 洛谷 P7834 Peaks

**老师的思路**：按边权（海拔）**升序**建树，“只走海拔 ≤ x 的边”就是爬到点权 ≤ x 的最高祖先，取它的子树区间；然后在这段 dfn 上求**第 k 大点权**——点权先离散化，对 dfn 建可持久化线段树，第 k 大就是两个版本相减后在线段树上走。查不到（子树点数 < k）返回 0，输出 -1。

**数据结构**：升序重构树 + 倍增 + 离散化 + 可持久化线段树（前缀版本 `root[i]`）。`MAXT = n * 40` 够用（实际约 n log n 个节点）。

**关键代码**：

```cpp
root[i] = insert(node[leafseg[i]], 1, s, root[i - 1]);
```

```cpp
if (leafsiz[u] < k) return 0;
int idx = query(k, 1, s, root[leafDfnMin[u] - 1], root[leafDfnMin[u] + leafsiz[u] - 1]);
return sorted[idx];
```

```cpp
u = (u ^ lastAns) % n + 1;
x = x ^ lastAns;
k = (k ^ lastAns) % n + 1;
```

**边界**：k 大于连通块点数 → 输出 -1，此时 `lastAns` 必须记 **0**（不是 -1），否则后面所有解码全错；m 可以为 0；权值到 1e9，必须离散化；重构出来可能有多棵树。

**易错点**：`lastAns` 的语义（0 表示没查到，-1 只是输出）；版本前缀的边界 `root[leafDfnMin[u] - 1]`；`k` 解码用的是 `% n + 1` 而不是 `% (n+1)`。原 Java 注释里说明这道题 Java 版过不了（运行空间依据按 C++ 算），所以 `Code07_Peaks2` 本来就是 C++ 实现，这一集的两个 cpp 逻辑相同。

**复杂度**：O((n + m) log n + q log n)，空间 O(n log n + m)。

## C++ 移植要点

1. **命名空间包裹**：每个 cpp 整段放进 `namespace c164_06a { ... }` 这种命名空间，`main()` 外面加 `#ifndef NO_MAIN`，这样 `tests.cpp` 可以 `#define NO_MAIN` 后把 14 个文件全部 `#include` 进来在同进程里对拍。14 个文件都加了初始化入口：04/05 沿用 Java 多测本来就有的 `clear()`，其余题目新增 `initAll()`，把静态数组清零，让 `solve()` 能被连续调用（评测时只跑一次，多清一遍无害）。清零的上界用 `2 * n`，正好卡住 `MAXK = 2n + 1`，写大了反而越界。

2. **`int[][]` 边数组**：Java 用 `int[][] edge` 存边，C++ 里不能 `std::sort` 一个 `int[3]` 的数组（元素不可赋值），所以 1 版用 `qsort` + `int (*)[3]` 转换的写法，2 版用 `Edge` 结构体 + `std::sort`。两版比较器方向逐个核对过和 Java 完全一致：`(x[2] > y[2]) - (x[2] < y[2])` 是升序，反过来是降序，别想当然。

3. **递归改迭代**：`dfs` 递归深度能到 n（1e5），C++ 默认栈 8MB 会爆。1 版里对 01/02/04 额外写了显式栈的 `dfs2`；其余题保持递归，但编译和测试都要加 `-Wl,--stack,268435456`。

4. **INT 与溢出**：P4768 的 `dist` 上限 2e9 用 `int` 刚好，沿用 Java 的 `int`；其余题权值最大 1e9、答案最大 1e9，都不需要 `long long`。

5. **输入输出**：Java 的 `FastIO` 换成 `std::cin/cout`，`tests.cpp` 里做了一次 `cin.rdbuf(cinbuf)`/`cout.rdbuf(coutbuf)` 的流交换——**必须在 `sync_with_stdio(false)` 之前**取 `rdbuf`，否则拿到的是空指针，一跑就崩。

6. **多测与在线**：04/05 多组数据，每组都调各自的 `clear()`；04/07 强制在线，`lastAns` 必须严格按“输出值”更新（07 里查不到是 0，不是 -1）。

## 完整测试与对拍

**编译**：14 个 cpp 逐个用 `g++ -std=c++17 -O2 -Wall -Wextra` 编译，全部 0 error、0 warning（实测输出"文件数: 14"、`error 文件数=0, warning 文件数=0`）。

**官方样例**（本地跑，`p9638` 有两个样例）：

| 题 | 文件 | 期望 | 结果 |
| --- | --- | --- | --- |
| P2245 | p2245.in | `5 4 5` | 两个版本都通过 |
| P9638 样例1 | p9638_1.in | `1` | 通过 |
| P9638 样例2 | p9638_2.in | `6 2`（换行） | 通过 |
| AGC002 D | agc002d.in | `1 2 3 1 5 5` | 通过 |
| P4768 样例1 | p4768_1.in | `0 50 200 50 150` | 通过 |
| P4768 样例2 | p4768_2.in | `0 2 3 1` | 通过 |
| CF1706E | cf1706e.in | `0 1` / `3 3 0 5 5` / `2` | 通过 |
| CF1416D | cf1416d.in | `5 1 2 0` | 通过 |
| P7834 | p7834.in | `1 -1 8` | 通过 |

**随机对拍**：`tests.cpp` 用 `std::mt19937` 造小数据（n ≤ 8，m、q ≤ 12），每题 300 组，把两个版本和暴力放同一个进程里比输出。暴力分别是：01 最小瓶颈的 Floyd（`d[i][j] = min(d[i][j], max(d[i][k], d[k][j]))`）、02 每次重建邻接表后 DFS 数连通块、03 和 05 枚举 limit 用并查集、04 Bellman-Ford 求最短路 + 并查集枚举能开车的点、06 正序模拟每次查询、07 正序按边权过滤后把点权排序取第 k 大。300 轮失败 0 组。

**边界用例**：01 的 `n = 1, m = 0` 与不连通（输出 impossible）、02 的 `limit = 0` / `limit = 5`（两条边仍都可用）、05 的 `l == r`（输出 0）以及 [1,2]、[2,3] 需要前 1/前 2 条边、06 的“一个操作 1 都没有”（无输出）、07 的 `k` 超过连通块点数（输出 -1 且 lastAns 归 0，期望值交给暴力现算）都单独构造跑过，全部符合预期。

**大样例互拍**：7 道题各自构造最大规模数据（P2245 1e5/3e5、P9638 4e5、AGC002 1e5、P4768 2e5/4e5、CF1706E 1e5、CF1416D 2e5/3e5、P7834 1e5/4e5），两个版本输出逐字节相同，耗时分别为 0.27/0.26s、0.76/0.68s、0.03/0.03s、0.84/0.78s、0.62/0.59s、0.73/0.70s、1.29/1.24s。

**调试中修掉的三处测试代码错误**（都是测试本身写错，翻译文件没问题）：07 的暴力原本把“查不到”的 lastAns 记成 -1，导致后续 xor 解码错位；02 的暴力原本让操作 3 立即生效，而题面要求挂起到下一次操作 1；02 的数据生成器原本随机改边权破坏了“边权排名不变”的题目保证。

**未做的验证**：没有在洛谷/AtCoder/Codeforces 上实际提交（本地没有评测机账号环境），所以“通过 OJ 评测”未验证，以上是本地样例、对拍、大样例的结论。

## 本集小结

1. Kruskal 重构树的骨架就三件事：升序/降序排序、合并时新建点并挂两个块根、`nodeKey[新点] = 当前边权`。建完是二叉树，叶子是原点。
2. 沿根方向点权单调，所以“边权阈值可达点集”= “往上爬到最后一个满足条件的祖先，取子树”，子树 = dfn 上的一段区间，这是所有题目的共同起手式。
3. 升序建树配“≤ 阈值 / 最小瓶颈 / 最小编号”，降序建树配“≥ 阈值 / 最大海拔 / 最大删除时间”——方向反了答案就反，06 的赋权方向尤其容易错。
4. 重构树自己不解决任何事，题目 4~7 分别靠 Dijkstra、ST 表、线段树、可持久化线段树收尾，所以要先把 110/117/157/158 那几件工具写熟。
5. 树上倍增的 LCA 要记住 `stjump[root][*] = 0`、`dep[0] = 0` 这个约定；递归 dfs 在 1e5 链上会爆栈，要么改迭代要么开大栈。
6. 下一集是 165，讲可持久化并查集和可撤销并查集——和这一集共用的还是“并查集 + 历史版本”的思路。
