# 194【挺难】圆方树（点双连通分量）

> 视频：[算法讲解194（B站 · 左程云）](https://www.bilibili.com/video/BV16UwczxENb)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：「删掉某个点图还连不连通」「从 x 到 y 有几个点怎么走都绕不开」「两条路径交集里有几条边可以绕」——这类问题的朴素做法是每次查询重跑一遍 tarjan。圆方树把每个点双连通分量缩成一个虚拟的**方点**、原图的点叫**圆点**，连出来是一棵树；于是「删点断不断」「必经点计数」全变成树上的链查询，倍增 LCA、树链剖分、树上差分直接套上去，单次查询 `O(log n)`。

**先学什么**：PPT 第 1 页标注的前置是「讲解078、讲解079 - 树型dp」（对应本集题 4、5）、「讲解118、讲解122 - 树上倍增、树上差分」（题 1、2、6、9、10）、「讲解161 - 树链剖分，查询和修改路径信息」（题 7、8）、「讲解180 - 虚树，题目6，寻宝游戏」（题 9、10）、「讲解193 - 割点和点双连通分量」。已写的笔记：[078](../notes/class078.html)、[079](../notes/class079.html)、[118 树上倍增与 LCA](../notes/class118.html)、[122 树上差分](../notes/class122.html)、[161 树链剖分](../notes/class161.html)、[193 割点与点双](../notes/class193.html)。讲解 180（虚树）的笔记还没有，本集只借它一个结论：**把关键点按 dfn 排序后，相邻两点（首尾相接）距离之和的一半就是虚树边权和**。

## 题目目录

- [道路相遇：圆方树的建法与必经点](#p1)
- [通讯网破坏：删一个点断不断](#p2)
- [路径问题：b 能不能插进 a→c](#p3)
- [城市阻断：删点的有序对计数](#p4)
- [铁人两项：方点权 = 点内点数减 2](#p5)
- [边的查询：方点权 = 点内边数](#p6)
- [警察：删边、删点统一判链](#p7)
- [游客：方点挂有序表 + 树剖线段树](#p8)
- [战略游戏：虚树周长减 s](#p9)
- [国土规划：set 动态维护虚树](#p10)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_RoadsMeet1.cpp](../cpp/class194/Code01_RoadsMeet1.cpp) / [Code01_RoadsMeet2.cpp](../cpp/class194/Code01_RoadsMeet2.cpp) | [P4320](https://www.luogu.com.cn/problem/P4320) | ACM；迭代版 / 递归版 |
| [Code02_NetworkDamage1.cpp](../cpp/class194/Code02_NetworkDamage1.cpp) / [Code02_NetworkDamage2.cpp](../cpp/class194/Code02_NetworkDamage2.cpp) | [P3854](https://www.luogu.com.cn/problem/P3854) | ACM；迭代 / 递归 |
| [Code03_PathProblem1.cpp](../cpp/class194/Code03_PathProblem1.cpp) / [Code03_PathProblem2.cpp](../cpp/class194/Code03_PathProblem2.cpp) | [ABC318 G](https://atcoder.jp/contests/abc318/tasks/abc318_g) | ACM；单次查询、直接爬父亲 |
| [Code04_Blockade1.cpp](../cpp/class194/Code04_Blockade1.cpp) / [Code04_Blockade2.cpp](../cpp/class194/Code04_Blockade2.cpp) | [P3469](https://www.luogu.com.cn/problem/P3469) | ACM；迭代 / 递归 |
| [Code05_Duathlon1.cpp](../cpp/class194/Code05_Duathlon1.cpp) / [Code05_Duathlon2.cpp](../cpp/class194/Code05_Duathlon2.cpp) | [P4630](https://www.luogu.com.cn/problem/P4630) | ACM；迭代 / 递归 |
| [Code06_EdgeQueries1.cpp](../cpp/class194/Code06_EdgeQueries1.cpp) / [Code06_EdgeQueries2.cpp](../cpp/class194/Code06_EdgeQueries2.cpp) | [CF1763F](https://www.luogu.com.cn/problem/CF1763F) | ACM；差分前缀和 |
| [Code07_Policija1.cpp](../cpp/class194/Code07_Policija1.cpp) / [Code07_Policija2.cpp](../cpp/class194/Code07_Policija2.cpp) | [P4334](https://www.luogu.com.cn/problem/P4334) | ACM；树链剖分 + 判链 |
| [Code08_Tourists1.cpp](../cpp/class194/Code08_Tourists1.cpp) / [Code08_Tourists2.cpp](../cpp/class194/Code08_Tourists2.cpp) | [CF487E](https://www.luogu.com.cn/problem/CF487E) | ACM；树剖 + 线段树 + multiset |
| [Code09_StrategyGame1.cpp](../cpp/class194/Code09_StrategyGame1.cpp) / [Code09_StrategyGame2.cpp](../cpp/class194/Code09_StrategyGame2.cpp) | [P4606](https://www.luogu.com.cn/problem/P4606) | ACM；多测 + 虚树周长 |
| [Code10_LandPlanning1.cpp](../cpp/class194/Code10_LandPlanning1.cpp) / [Code10_LandPlanning2.cpp](../cpp/class194/Code10_LandPlanning2.cpp) | [P10517](https://www.luogu.com.cn/problem/P10517) | ACM；set 维护虚树 |

每题两版：尾号 `1` 是按 java 逐行重写的 C++17（`main` 调迭代版），尾号 `2` 是原 java 文件里附带的作者 C++ 版（只有递归版）。两者输出逐字节相同，对照看能省一遍调试。

---

## 一、Code01：道路相遇（圆方树的建法与必经点）

**关键观察**：把点双缩成方点之后，`x` 到 `y` 的「所有简单路径的并」恰好就是圆方树上 `x-y` 的那条树链。链上每个**圆点**都是必经点（它是割点或端点，绕不开）；每个**方点**只是把「这一个点双里的点可以互相绕」这件事打包，踩到方点不代表必须经过某个具体点。圆点、方点在链上严格交替，所以链长 `L` 时圆点数就是 `L/2+1`。

**建树（本集十道题共用这一段）**：tarjan 求点双，`low[v] >= dfn[u]` 时弹边栈，弹出的边就是这个点双，给它开一个新编号 `++cntn`（方点，从 `n+1` 开始），点双里的每个点连一条边到方点：

```cpp
static void tarjan(int u, int fa) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int ei = head1[u]; ei > 0; ei = next1[ei]) {
        int v = to1[ei];
        if (v == fa) continue;
        if (dfn[v] == 0) {
            tarjan(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {          // 等号：u 自己也在块里
                int x = ++cntn;
                do { x = sta[top--]; addEdge2(x, cntn), addEdge2(cntn, x); } while (x != v);
                addEdge2(u, cntn), addEdge2(cntn, u);
            }
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}
```

**`>=` 与 `>` 的分工**：`low[v] > dfn[u]` 是**割边（桥）**的判据，`low[v] >= dfn[u]` 才是**割点/点双**的判据。差的这个等号就是「`u` 本人也属于这个块」，写成 `>` 会把每个割点从他自己的块里踢出去，方点权和后面所有公式全歪。

**关键一步**：树链边数 `L`，答案 `L/2+1`：

```cpp
static int getDist(int x, int y) {          // 圆方树上的边数
    return dep[x] + dep[y] - 2 * dep[getLca(x, y)];
}
// main
cout << (C::getDist(x, y) / 2 + 1) << '\n';
```

**边界与易错**：

1. 圆方树点数最多 `2n-1`，`head2/dep/stjump/stack` 要按 `MAXN<<1` 开；`n = 5e5` 时是 1e6，`MAXP` 至少 20。
2. 递归 tarjan 在链上深度高达 1e6，默认栈必爆——原 java 的 `main` 就是把 `tarjan1/dfs1` 注释掉、改调 `tarjan2/dfs2` 迭代版，C++ 照抄。迭代套路见讲解 118：`stack[][4]` 存「点、状态、父亲、当前边」。
3. `L/2+1` 是**整除**，别写 `/ 2.0`。
4. 原图保证连通，从 1 开始跑一次 tarjan 就够。

**自测**：三角 `1-2-3` 再挂 `3-4`，问 `(1,2) (1,4) (2,4) (1,3)`，答案 `2 3 3 2`（本次已运行）。链 `1..1e5` 问 `(1,100000)` 输出 `100000`、`n = 5e5` 输出 `500000`（本次已运行）。这几个样例能抓到「`L/2` 忘了 +1」（会整体少 1）和「方点也算成必经点」（会偏大）。

**复杂度**：建树 `O(n + m)`，倍增预处理 `O(n log n)`，每次查询 `O(log n)`；空间 `O(n log n)`。

---

## 二、Code02：通讯网破坏（删一个点断不断）

**关键观察**：删掉 `z` 之后 `x`、`y` 断连，当且仅当 `z` 落在 `x-y` 的圆方树链上。`z` 是原图点，所以它在树上是圆点，一定「可删」；树链唯一，于是「点在路径上」可以只用距离判：`dist(x,z) + dist(z,y) == dist(x,y)`。

**关键一步**：一行判据，不用倍增跳链：

```cpp
cin >> x >> y >> z;
if (C::getDist(x, y) == C::getDist(x, z) + C::getDist(y, z)) {
    cout << "yes\n";
} else {
    cout << "no\n";
}
```

**状态与不变量**：`getDist` 是圆方树上的边数。等式的正确性来自「树上三点共线 ⟺ 中间那个点到两端距离之和等于两端距离」，唯一路径保证不会有第二条。

**边界与易错**：

1. 输出是**小写** `yes` / `no`，手滑写成 `YES` 直接 WA。
2. `z == x` 或 `z == y` 按题意 `x`/`y` 已被删，判据自动给 `yes`，不用特判。
3. `n ≤ 2e4`、`m ≤ 1e5` ⇒ 圆方树 ≤ 4e4 点，`MAXP = 18` 够；两个版本给 20/21 也无所谓。
4. 距离最大 `2n`，`int` 够。

**自测**：三角挂尾，问 `(1,4,3)`、`(1,4,2)`、`(2,4,3)` → `yes / no / yes`（本次已运行）。第二个 `z=2` 不在 `1-4` 链上（`1→3→4` 才是链），能抓到「把方点也判成必经」和「判据写成 `<=`」。

**复杂度**：`O(n + m + n log n + q log n)`。

---

## 三、Code03：路径问题（b 能不能插进 a→c）

**关键观察**：存在 `a → b → c` 且不重复点的路径 ⟺ `b` 能挂在 `a-c` 链上，也就是 **`b` 的圆方树邻居里至少有一个在 `a-c` 链上**。为什么看邻居而不是 `b` 自己：`b` 如果就在链上，那它必然有一个邻居也在链上（端点是 `a`、`c` 时另一侧的邻居在链上）；`b` 若在链外，它想接到链上只能走它的某条树边。所以「标记 `b` 的全部邻居 → `a`、`c` 一起往上爬 → 踩到标记就成功」是充要的。

**关键一步**：单次查询 `O(n)`，直接沿父指针爬到 LCA：

```cpp
static bool check() {
    for (int e = head2[b]; e > 0; e = next2[e]) {
        flag[to2[e]] = true;                        // 标记 b 的所有树邻居
    }
    while (a != c) {
        if (dep[a] < dep[c]) {
            swap(a, c);                             // 谁深谁往上爬
        }
        a = fa[a];
        if (flag[a]) {
            return true;
        }
    }
    return false;
}
```

**状态与不变量**：`flag[]` 只标记 `b` 的邻居，不标 `b` 本身（否则 `b` 落在链外但恰好在链旁时会误判成功——反过来说，标 `b` 自己才是错的）；`a`、`c` 是全局变量，爬的过程会被改，所以只查一次。

**边界与易错**：

1. 爬之前要 `swap` 保证从深的往上走，否则两边深度不一样时会有一边提前停下、漏判。
2. 循环条件 `a != c`：两人在 LCA 处相遇，LCA 在 `a = fa[a]` 之后已经被检查过，所以不会漏 LCA 这个点。
3. 题目保证 `a b c` 互不相同；自己造数据时允许相等就要先特判。
4. 这题 `n, m ≤ 2e5` 但只问一次，`O(n)` 爬足够；真要 `q` 次就得换倍增判链。

**自测**：链 `1-2-3-4`，`4 3 1 4 3`（`a=1 b=4 c=3`）→ `No`（`1→4` 必经 3，再回 3 就重复了）；`4 3 1 2 3` → `Yes`（本次已运行）。能抓到「标记的是 `b` 自己」和「没交换、导致浅的一侧提前停」。

**复杂度**：建树 `O(n + m)`；查询 `O(n)`（本题一次）；空间 `O(n + m)`。

---

## 四、Code04：城市阻断（删点的有序对计数）

**关键观察**：删掉与 `u` 相连的所有边（`u` 保留）后，圆方树在 `u` 处被切成 `deg(u)` 块：每棵子树一块，父方向一块。任何两块之间的点对都失去连通，答案就是把这些块两两配对。方点是虚拟点、不参与删，所以答案只对圆点算。

**三部分贡献**（`siz[u]` 只数圆点，方点进 `siz` 不加 1）：

- 子树 `v` 与其它所有点：`siz[v] * (n - siz[v] - 1)`（`-1` 是扣掉 `u` 自己）
- 父方向与其余子树：`(n - siz[u]) * (siz[u] - 1)`
- `u` 与每个其它点：`2 * (n - 1)`——`u` 没被删但成了孤点，`(u,y)` 和 `(y,u)` 都算

**关键一步**：

```cpp
static void dpOnTree1(int u_, int fa_) {
    for (int ei = head2[u_]; ei > 0; ei = next2[ei]) {
        int v = to2[ei];
        if (v != fa_) {
            dpOnTree1(v, u_);
            if (u_ <= n) ans[u_] += 1LL * siz[v] * (n - siz[v] - 1);
            siz[u_] += siz[v];
        }
    }
    siz[u_] += (u_ <= n ? 1 : 0);
    if (u_ <= n) {
        ans[u_] += 1LL * (n - siz[u_]) * (siz[u_] - 1);
        ans[u_] += 2LL * (n - 1);
    }
}
```

**边界与易错**：

1. `ans` 必须 `long long`：`n = 1e5` 时点对数能到 `1e10`。
2. `siz` 只累加圆点；方点也加 1 的话所有公式都变。
3. `(n - siz[v] - 1)` 的 `-1` 是 `u` 自己，漏了就多算。
4. 题面问的是**有序**对，所以最后那条要乘 2，`(u,y)` 与 `(y,u)` 算两次。

**自测**：链 `1-2-3` → `4 / 6 / 4`（本次已运行）。手算：删 1 的邻边只剩 `2-3`，`{1}` 与 `{2,3}` 断 ⇒ 4 个有序对；删 2 的邻边全断 ⇒ `3×2=6`；删 3 同理 4。能抓到「漏乘 2」（会给 2/3/2）和「`siz` 把方点算进去」。

**复杂度**：`O(n + m)`，输出 `n` 行。

---

## 五、Code05：铁人两项（方点权 = 点内点数减 2）

**关键观察**：`a`、`c` 定死之后，能当 `b` 的点 = 圆方树 `a-c` 链上的圆点，加上链上每个**方点**代表的点双里剩下的圆点（同一个点双里任意两点都能绕，所以整块都能进 `b`）。于是给方点配权 `deg[u] - 2`（这个点双的圆点数减 2，因为 `a`、`c` 两头被占掉），圆点权 1，答案就变成「所有有序点对的路径权之和」。

**状态与不变量**：`siz[u]`＝子树里的圆点数；`total`＝当前**连通块**的圆点数（图可能不连通，每块单独跑）；`deg[方点]`＝该方点连出去几个圆点。

**关键一步**：按「边切开的两侧」统计贡献，再补上「`a` 在子树内、`c` 在外」的那一组：

```cpp
dpOnTree1(v, u);
if (u <= n) {                                            // 圆点当 b
    ans += 1LL * siz[v] * (total - siz[v] - 1);          // -1：c 不能是 u 自己
} else {                                                 // 方点当 b：块内 deg-2 个点都能当
    ans += 1LL * siz[v] * (deg[u] - 2) * (total - siz[v]);
}
siz[u] += siz[v];
// 收尾
if (u <= n) ans += 1LL * (siz[u] - 1) * (total - siz[u]);              // a≠u
else        ans += 1LL * siz[u] * (deg[u] - 2) * (total - siz[u]);
```

**为什么圆点要 `-1`、方点不用**：`total - siz[v]` 里含 `u` 自己。`u` 是圆点时它可能正好是 `c`，而 `b` 不能等于 `c`，所以扣 1；`u` 是方点时它是虚拟点，永远不可能是端点，不用扣。

**边界与易错**：

1. 图可能不连通：`main` 里按 `dfn[i] == 0` 找每个连通块的根，`total` 必须在每个块开头重置，否则跨块串数。
2. `ans` 用 `long long`（`n = 1e5` 时三元组能到 `1e15` 量级）。
3. `deg[u]-2` 是这个点双的圆点数减 2，不是度数减 2。
4. 弹栈建方点时 `do-while` 的终止条件别写反，否则方点会连错点。

**自测**：单个三角形 → `6`（本次已运行，`a,b,c` 三选全排列）；两个不相连的三角形（`6 6`，两块各三条边）→ `12`（本次已运行）。这两个能抓到「`total` 没按连通块重置」（会得到比 12 大的数）和「方点权写成 `deg-1`」。

**复杂度**：`O(n + m)`（每块一遍 dfs）。

---

## 六、Code06：边的查询（方点权 = 点内边数）

**关键观察**：一条边「删了 `x`、`y` 还连通」⟺ 它处在某个环里，也就是它所在的点双不止它一条边。而点双里每条边都出现在某条 `x-y` 简单路径上。所以答案 = `x-y` 树链上每个方点的「点内边数」之和，**但只有一条边的点双（那就是桥）贡献 0**。

**关键一步**：先把每条原边记到它所属方点上，桥清零，再变成根到点的前缀和，查询用四项容斥：

```cpp
static void buildEdgeCnt() {
    for (int i = 1; i <= m; i++) {
        int fa = stjump[a[i]][0], fb = stjump[b[i]][0];
        if (fa == fb || stjump[fa][0] == b[i]) edgeCnt[fa]++;   // 这条边的方点就是 fa
        else                                   edgeCnt[fb]++;
    }
    for (int i = n + 1; i <= cntn; i++) {
        if (edgeCnt[i] == 1) edgeCnt[i] = 0;                    // 桥，删了必断
    }
}

static int query(int x, int y) {
    int xylca = getLca(x, y), lcafa = stjump[xylca][0];
    return edgeCnt[x] + edgeCnt[y] - edgeCnt[xylca] - edgeCnt[lcafa];
}
```

**每条原边怎么找它自己的方点**：边 `(a,b)` 在圆方树上一定是 `a - 方 - b`。取 `fa = parent(a)`、`fb = parent(b)`：若两者相同，方点就是它俩；若 `parent(fa) == b`，说明方点是 `fa`（`b` 在方点上面）；剩下的情况方点是 `fb`。

**状态与不变量**：`edgeCnt[u]` 先存「这个方点包住几条原边」，`dfsCnt` 之后变成「根到 `u` 路径上的可删边数」。容斥的第四项 `edgeCnt[parent(lca)]` 不能丢，否则 `lca` 那个方点的权会被多算/漏算。

**边界与易错**：

1. 方点计数 `== 1` 必须清 0；`>= 2` 才是「删一条还能绕」。
2. 纯树（全是桥）时所有答案必须是 0，可以拿它当第一组自测。
3. 重边会让「只有一条边的点双 = 桥」这个判断失真，题目保证无重边——自己造数据要注意。
4. 前缀和是 `dfsCnt(1, 0)` 从根往下累积，别在查询里现算。

**自测**：三角挂尾，问 `(1,2) (1,4) (2,4)` → `3 3 3`（本次已运行；三角那块的 3 条边都是环边，挂尾那条是桥不计）；链 `1-2-3-4` 问 `(1,2) (1,4) (2,3)` → `0 0 0`（本次已运行）。能抓到「桥没清零」（第一个样例会出 4）和「容斥丢第四项」。

**复杂度**：`O(n + m + n log n + q log n)`。

---

## 七、Code07：警察（删边、删点统一判链）

**关键观察**：删边只有一种情况会断——这条边是**桥**。桥在圆方树上对应一个只连两个圆点的方点，所以「删边断不断」和「删点断不断」可以统一成同一个问题：**某个节点在不在 `a-b` 树链上**。删点 `c` 就是把 `c` 直接扔进去判；删边 `(c,d)` 就是先查这张边对应的方点，再判方点。

**关键一步**：树链剖分 + 判链，`O(log n)`：

```cpp
static int getCut(int x, int y) {                 // 桥 (x,y) 对应的方点，不是桥返回 0
    int a = min(x, y), b = max(x, y);
    auto it = cutMap.find(((long long)a << 32) | b);
    return it == cutMap.end() ? 0 : it->second;
}

static bool mustPass(int a, int b, int c) {
    while (top[a] != top[b]) {
        if (dep[top[a]] < dep[top[b]]) swap(a, b);
        if (top[c] == top[a] && dep[c] <= dep[a]) return true;
        a = fa[top[a]];
    }
    if (dep[a] < dep[b]) swap(a, b);
    return top[a] == top[c] && dep[b] <= dep[c] && dep[c] <= dep[a];
}
```

**状态与不变量**：`cutMap` 的键把 `(min,max)` 压成 `long long`（`min<<32 | max`），值是这个桥对应的方点编号；不是桥的边查不到，返回 0，直接判 `yes`（删了也不会断）。`mustPass` 返回 true 表示「删了就断」，输出要反过来。

**边界与易错**：

1. 查 `cutMap` 前必须把 `(c,d)` 规范化成小在前，题目给的顺序不定。
2. 输出映射：`mustPass(...) ? "no" : "yes"`，别写反。
3. 边从 1 编号、`cnt1 = 1` 起步、`e ^ 1` 是反向边，这样 tarjan 递归时靠「不走反向边」防止原路返回；`cnt1` 写 0 会让 `0^1` 指向自己。
4. 原题卡常，`cin/cout` 一定要关同步；这条在不同评测机上到底卡到什么程度没有实测，**待核实**。
5. 方点在 tarjan 里建，`cutMap` 的插入必须在弹栈那一刻做（那时候才知道哪个方点对应哪条边）。

**自测**：链 `1-2-3`，问 `1 1 3 2 3`（删边 `2-3`，`a=1 b=3`）→ `no`；`2 1 3 2`（删点 2）→ `no`；`1 1 2 2 3`（删边 `2-3`，`a=1 b=2`）→ `yes`（本次已运行）。再拿纯三角形（无桥）问 `1 1 2 1 3`、`2 1 2 3` → `yes / yes`（本次已运行）。能抓到「`mustPass` 输出没反过来」和「非桥边没直接判 yes」。

**复杂度**：建树 + 剖分 `O((n + m) log n)`，每次查询 `O(log n)`。

---

## 八、Code08：游客（方点挂有序表 + 树剖线段树）

**关键观察**：查询还是「圆方树链上的最小值」。麻烦在修改：一个圆点属于多个点双，暴力改所有相邻方点会退化。技巧是**每个方点的有序表只存它的圆儿子（不含父亲）**，方点的权就是自己表里的最小值。这样改一个圆点只会影响它父亲那一个方点，`O(log n)`；查询时链上取 `min`，只在**链顶（LCA）恰好是方点**时补一笔它父亲的报价——因为方点的表里没有父亲。

**关键一步**：方点权在剖分时算出，查询末尾单独补 LCA 是方点的情况：

```cpp
static void dfs1(int u, int f) {
    ...
    if (v != f) {
        dfs1(v, u);
        if (u > n) addNum(u, arr[v]);       // 方点只收集圆儿子
    }
}
// dfs2 里：val[nid[u]] = u <= n ? arr[u] : getMin(u);

static int pathMin(int x, int y) {
    int ans = INF;
    while (top[x] != top[y]) { ... ans = min(ans, query(nid[top[x]], nid[x], 1, cnti, 1)); x = fa[top[x]]; }
    if (dep[x] < dep[y]) swap(x, y);
    ans = min(ans, query(nid[y], nid[x], 1, cnti, 1));
    if (y > n) ans = min(ans, arr[fa[y]]);  // LCA 是方点：它父亲的报价不在它表里
    return ans;
}
```

**状态与不变量**：`arr[u]` 圆点是报价、方点是「圆儿子报价的最小值」；`nid[u]` 是剖分后的线段树下标；`cnti` 是圆方树的 dfn 计数（不是 `n`）。修改时 `delNum(fa[x], arr[x])` → 改 `arr[x]` → `addNum(fa[x], arr[x])` → 更新两处线段树（`fa[x]` 的方点值 + `x` 自己的值）。

**边界与易错**：

1. 方点的表**只存儿子**；把父亲也塞进去的话，`C` 操作就得改一整排方点，直接 TLE。
2. 查询末尾的 `if (y > n) ans = min(ans, arr[fa[y]])` 漏了必挂，尤其是 `x`、`y` 恰好是某个方点的两个儿子时。
3. `multiset` 删除要 `find` 到具体迭代器，`erase(值)` 会把同值全删掉。
4. 读入顺序是 `n m q` → `n` 个报价 → `m` 条边，报价在边之前，别按别的题的习惯写。

**自测**：三点三角、报价 `1 2 3`，`A 1 2` → `1`；`C 1 10`；`A 2 3` → `2`（本次已运行）。链 `1..1e5` 报价 `1..1e5`，`A 1 100000` → `1`（本次已运行，104ms）。能抓到「LCA 是方点没补 `arr[fa[y]]`」（第二个样例会漏 `C` 改过的值）和「方点表里塞了父亲」（修改后答案不更新）。

**复杂度**：建树 `O((n + m) log n)`，每次操作 `O(log² n)`。

---

## 九、Code09：战略游戏（虚树周长减 s）

**关键观察**：能被删的点 = 圆方树「以这 `s` 个点为关键点的虚树」上的圆点，再减掉这 `s` 个点自己（它们不许删）。虚树不用真建：把关键点按 dfn 排序，**相邻两点（含首尾）距离之和的一半**就是虚树边数和，而 `dist` 这里定义成「路径上圆点个数之差」——所以 `sumDist/2` 就是虚树上的圆点数减 1（当包住宿主 LCA 时）。

**关键一步**：路径权 = 圆点计数，不是深度：

```cpp
static int getDist(int x, int y) {          // dist[] 只累计圆点
    return dist[x] + dist[y] - 2 * dist[getLca(x, y)];
}

static int compute() {
    sort(arr, 1, s);                        // 按 dfn 排序
    int sumDist = 0;
    for (int i = 1; i < s; i++) sumDist += getDist(arr[i], arr[i + 1]);
    sumDist += getDist(arr[1], arr[s]);     // 首尾相接
    int extra = getLca(arr[1], arr[s]) <= n ? 1 : 0;   // LCA 是圆点才能删
    return sumDist / 2 + extra - s;
}
```

**状态与不变量**：`dist[u] = dist[fa] + (u <= n ? 1 : 0)`，即根到 `u` 路径上的圆点数；`arr[1..s]` 排序后是 dfn 序。首尾那次 `getDist` 让「环」闭合，`/2` 是因为每条虚树边被数了两遍。

**边界与易错**：

1. `extra` 判的是 `arr[1]` 与 `arr[s]` 的 LCA 是不是圆点（`<= n`）；是才 +1，因为虚树最上面的那个圆点没被距离和数两遍。
2. 多测！`prepare()` 要把 `head1[1..n]`、`head2[1..2n]`（方点那半段也要）、`dfn`、各种计数全清，漏了必崩或串组。
3. `dist` 只数圆点，方点不加——这是和「链长 `L/2+1`」那题最大的区别。
4. 结果可能很小（`s` 个点本身就是一条链时为 0 或 1），不要加奇怪的下界。

**自测**：`t=1`，链 `1-2-3-4`，问 `2 1 4` → `2`（可删 2、3）；`3 1 3 4` → `1`（`1`、`3`、`4` 已在 `S` 里，只剩 2 能删）（本次已运行）。能抓到「`dist` 把方点也数了」（会偏大）和「首尾不闭合」（会少一条边）。

**复杂度**：每组 `O((n + m) log n + Σ(k log k + k log n))`。

---

## 十、Code10：国土规划（set 动态维护虚树）

**关键观察**：状态为 1 的点集 `S` 在圆方树上有一棵虚树，虚树上的圆点就是「必须留下」的点（删了 `S` 就断），答案 = `n - 关键点数`。`q` 次翻转如果每次重建虚树是 `O(q·n)`；改成按 dfn 维护 `set<S 里的点>`，每次只在 `x` 的前驱、后继上做**增量**：

```
delta = dist(x, low) + dist(x, high) - dist(low, high)
```

插入 `x` 就 `+delta`，删除就 `-delta`，`sumDist` 始终是 dfn 序环上的距离和。

**关键一步**：`lowerKey/higherKey` 复刻 `TreeSet.lower/higher`，要能绕回首尾；`compute` 返回虚树上的圆点数，答案取 `n - compute(x)`：

```cpp
static int lowerKey(int id) {                 // 小于 id 的最大元素，没有就绕回最后一个
    auto it = st.lower_bound(id);
    if (it == st.begin()) it = st.end();
    --it;
    return *it;
}

static int compute(int u) {
    int id = nid[u];
    if (!arr[u]) { arr[u] = true;  st.insert(id); }
    else         { arr[u] = false; st.erase(id); }
    if (st.size() <= 1) {
        sumDist = 0;                          // 0 个或 1 个点，周长 0
    } else {
        int low = seg[lowerKey(id)], high = seg[higherKey(id)];
        int delta = getDist(u, low) + getDist(u, high) - getDist(low, high);
        if (arr[u]) sumDist += delta; else sumDist -= delta;
    }
    if (st.empty()) return 0;
    int extra = getLca(seg[*st.begin()], seg[*st.rbegin()]) <= n ? 1 : 0;
    return sumDist / 2 + extra;
}
```

**状态与不变量**：`set` 里存的是 dfn（`nid[u]`），`seg[]` 是 dfn 反查点号；`arr[u]` 是 0/1 状态；`sumDist` 是 dfn 环上相邻点距离和。`st.size() <= 1` 时必须把 `sumDist` 归 0，否则前驱后继会指回自己算出负数。

**边界与易错**：

1. 输入是 `n m q` 在**第一行**，然后 `m` 条边，最后 `q` 行各一个 `x`。把 `q` 写到边后面会读错位、只出一行结果（踩过）。
2. `lower_bound` 恰好落在 `begin()` 要绕到 `end()` 再 `--`；`upper_bound` 落到 `end()` 要绕回 `begin()`。写错直接取到非法迭代器。
3. 翻转方向看**翻转之后**的 `arr[u]`：插入加 `delta`、删除减 `delta`。
4. `st` 为空时返回 0（答案 `n`）；只有 1 个点时 `extra` 会给 1，答案 `n-1`——这正确，因为单点集删谁都不影响连通。
5. `dist` 与上一题一样只数圆点。

**自测**：三角 `1-2-3` 挂尾 `3-4`，`n=4 m=4 q=3`，依次翻转 `2 3 4` → `3 / 2 / 1`（本次已运行）。手算：`S={2}` 时删谁都不断（单点恒连通）⇒ 3；`S={2,3}` 时只有 1、4 删了不断 ⇒ 2；`S={2,3,4}` 时剩 `1` 可删 ⇒ 1。能抓到「`|S|<=1` 没把 `sumDist` 归零」（会出负数）和「答案写成 `compute` 而不是 `n - compute`」。

**复杂度**：建树 `O((n + m) log n)`（倍增 + 剖分求 dfn），每次翻转 `O(log n)`（`set` 操作 + 两次 LCA）。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类内静态数组 | `inline static int head[MAXN]`；每个 `struct` 一个命名空间，十个版本能一起 include |
| 圆方树数组开两倍 | `head2/dep/stjump/stack` 按 `MAXN<<1`，`n=5e5` 时是 1e6 个点 |
| 递归改迭代 | 照讲解 118：`stack[][4]` 存「点、状态、父亲、当前边」，`status` 用 -1 刚进 / 0 子节点回来了 / 1 边已走过 |
| `ArrayDeque` | 迭代栈换手写 `int` 数组 + `stacksize` 指针（`push`/`pop` 两个小函数） |
| `TreeMap / 有序表` | Code08 的方点表用 `multiset`；删除要 `find` 到迭代器，不能用 `erase(值)` |
| `TreeSet.lower/higher` | Code10 用 `lower_bound`/`upper_bound` 再手工绕回，见 `lowerKey/higherKey` |
| `HashMap<pair>` | Code07 用 `map<long long,int>`，键把 (min,max) 压成 `min` 左移 32 位再按位或上 `max` |
| 输出 | 全用 `'\n'`，别用 `endl`（Code07 卡常） |
| 栈 | 递归版（`_2` 全文、以及 `_1` 里的 `tarjan1/dfs1`）在链上必爆默认栈，统一加 `-Wl,--stack,268435456` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：20 个 cpp（10 题 × 2 版）全部
  `g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456`，**0 error、0 warning**（`-Wall` 无输出）。
- 自测实跑（`_1` 与 `_2` 输出逐字节相同）：
  - Code01 三角挂尾 `4 4 / 1-2 2-3 1-3 3-4 / 4 问 (1,2)(1,4)(2,4)(1,3)` → `2 3 3 2`
  - Code02 同图 `3 问 (1,4,3)(1,4,2)(2,4,3)` → `yes no yes`
  - Code03 链 `1-2-3-4`：`4 3 1 4 3` → `No`；`4 3 1 2 3` → `Yes`
  - Code04 链 `1-2-3` → `4 6 4`
  - Code05 单三角形 → `6`；两块不相连三角形 `6 6` → `12`
  - Code06 三角挂尾 `3 问 (1,2)(1,4)(2,4)` → `3 3 3`；纯链 `4 3` 三问 → `0 0 0`
  - Code07 链 `1-2-3` 三问 → `no no yes`；三角形（无桥）两问 → `yes yes`
  - Code08 三角、报价 `1 2 3`：`A 1 2` → `1`；`C 1 10`；`A 2 3` → `2`
  - Code09 链 `1-2-3-4`：`2 1 4` → `2`；`3 1 3 4` → `1`
  - Code10 三角挂尾、翻转 `2 3 4` → `3 2 1`
- 随机对拍：120 轮、`n ≤ 7` 的随机连通图（seed 20261213），Code01/02/04 两版 exe 对 Python 暴力（暴力＝逐点删除后 BFS 判连通 / 枚举有序点对），**0 处不一致**。Code03、05~10 本次没做随机对拍，只做了上面列出的手造样例。
- 大规模（干净输入，`cmd` 重定向喂入）：
  - Code01 `n=1e5` 链问 `(1,100000)` → `100000`（86ms）；`n=5e5` 链 → `500000`（271ms）
  - Code08 `n=1e5` 链、报价值 `1..n`、`A 1 100000` → `1`（两版都 104~117ms，递归版靠 256MB 栈才跑得动）
- 待核实：
  - Code07 原题卡常这件事（旧稿写「java 过不去」）没有在洛谷评测机上验证，只确认了 C++ 本地能跑。
  - Code09 的重边处理按题面「可能有重边」写的，没有专门造重边数据测。
- 测试过程中踩过一次跟代码无关的坑：用 PowerShell 管道把生成器输出重定向成 `.in` 会把文件写坏（1.28MB 变 1.08MB），程序读到残缺数据报 `0xC0000005`。换成 `cmd /c "gen.exe > x.in"` 后一切正常——**大输入别走 PowerShell 管道**。

</details>
