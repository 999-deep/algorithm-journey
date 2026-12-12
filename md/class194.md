# 194【挺难】圆方树（点双连通分量）

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集十道题全是圆方树：tarjan 求出点双连通分量，每个点双拆成一个「方点」、原图的点叫「圆点」，圆点连它所属的方点，得到的是一棵树。之后「删掉一个点会不会断」「哪些点是必经点」这类问题，全部变成圆方树上的树上路径问题——用倍增 LCA、树链剖分或树上前缀和就能答。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 道路相遇 | 洛谷 P4320 | [Code01_RoadsMeet1.cpp](../cpp/class194/Code01_RoadsMeet1.cpp) / [Code01_RoadsMeet2.cpp](../cpp/class194/Code01_RoadsMeet2.cpp) | ACM：`n m` / `m` 条边 / `q` / `q` 行 `x y` |
| 通讯网破坏 | 洛谷 P3854 | [Code02_NetworkDamage1.cpp](../cpp/class194/Code02_NetworkDamage1.cpp) / [Code02_NetworkDamage2.cpp](../cpp/class194/Code02_NetworkDamage2.cpp) | ACM：`n m` / `m` 条边 / `q` / `q` 行 `x y z` |
| 路径问题 | AtCoder ABC318 G | [Code03_PathProblem1.cpp](../cpp/class194/Code03_PathProblem1.cpp) / [Code03_PathProblem2.cpp](../cpp/class194/Code03_PathProblem2.cpp) | ACM：`n m a b c` / `m` 条边 |
| 城市阻断 | 洛谷 P3469 | [Code04_Blockade1.cpp](../cpp/class194/Code04_Blockade1.cpp) / [Code04_Blockade2.cpp](../cpp/class194/Code04_Blockade2.cpp) | ACM：`n m` / `m` 条边；输出 `n` 行 |
| 铁人两项 | 洛谷 P4630 | [Code05_Duathlon1.cpp](../cpp/class194/Code05_Duathlon1.cpp) / [Code05_Duathlon2.cpp](../cpp/class194/Code05_Duathlon2.cpp) | ACM：`n m` / `m` 条边 |
| 边的查询 | CF 1763F | [Code06_EdgeQueries1.cpp](../cpp/class194/Code06_EdgeQueries1.cpp) / [Code06_EdgeQueries2.cpp](../cpp/class194/Code06_EdgeQueries2.cpp) | ACM：`n m` / `m` 条边 / `q` / `q` 行 `x y` |
| 警察 | 洛谷 P4334 | [Code07_Policija1.cpp](../cpp/class194/Code07_Policija1.cpp) / [Code07_Policija2.cpp](../cpp/class194/Code07_Policija2.cpp) | ACM：`n m` / `m` 条边 / `q` / `q` 行查询 |
| 游客 | CF 487E | [Code08_Tourists1.cpp](../cpp/class194/Code08_Tourists1.cpp) / [Code08_Tourists2.cpp](../cpp/class194/Code08_Tourists2.cpp) | ACM：`n m q` / `n` 个报价 / `m` 条边 / `q` 行 `C x y` 或 `A x y` |
| 战略游戏 | 洛谷 P4606 | [Code09_StrategyGame1.cpp](../cpp/class194/Code09_StrategyGame1.cpp) / [Code09_StrategyGame2.cpp](../cpp/class194/Code09_StrategyGame2.cpp) | ACM：`T` 组，每组 `n m` + 边 + `q` + `q` 行 `k ...` |
| 国土规划 | 洛谷 P10517 | [Code10_LandPlanning1.cpp](../cpp/class194/Code10_LandPlanning1.cpp) / [Code10_LandPlanning2.cpp](../cpp/class194/Code10_LandPlanning2.cpp) | ACM：`n m q` / `m` 条边 / `q` 行 `x` |

尾号 `2` 的十个原文件（`Code01_RoadsMeet2.java` 之类）本身就是**注释掉的 C++ 版**，里面只有递归写法；这里把注释剥掉、整理成能编译的 cpp，和尾号 `1` 的迭代版对照着看。

---

## 一、道路相遇（Code01_RoadsMeet）

**题意**：给无向连通图，`q` 次询问 `x y`，问从 `x` 走到 `y`，不管怎么走都必定经过多少个点（`x`、`y` 本身也算）。

**思路推导（保留原作者思路）**：`x` 到 `y` 的所有简单路径的并，在圆方树上就是 `x-y` 的那条树链。链上每个圆点都不绕开（因为它是链上的割点或端点），每个方点代表一段「任意走都能连回去」的点双，不算必经点。所以答案 = 链上的圆点个数。

圆方树上圆点、方点严格交替，链长（边数）为 `L` 时圆点个数就是 `L/2 + 1`：

```cpp
// 圆方树上，x 到 y 路径上的边数
static int getDist(int x, int y) {
    return dep[x] + dep[y] - 2 * dep[getLca(x, y)];
}

// main 里，每问一次
cout << (C::getDist(x, y) / 2 + 1) << '\n';
```

**状态定义**：`dfn/low` 求点双；`sta` 是 tarjan 的边栈，弹到 `v` 为止连出一个方点 `++cntn`；`head2/to2/next2` 是圆方树的链式前向星；`dep` 是树上深度，`stjump[u][j]` 是 `u` 的 `2^j` 级祖先。

**建树**：`low[v] >= dfn[u]` 就是「`u` 和 `v` 之间这段边栈构成一个点双」，弹栈连方点。注意这里用的是 `>=`，不是求桥的 `>`。

**复杂度**：`O(n + m + q log n)`，预处理 `O(n log n)` 的倍增表。

**易错点**：

- `L/2 + 1` 里的除是整除，别写成 `/2.0`。
- 倍增表 `MAXP` 要按「圆方树点数 ≤ 2n」开，本节 `n ≤ 5e5` 时 `2n = 1e6`，`MAXP = 21` 起步。
- 求点双时 `low[v] >= dfn[u]`，求桥才是 `low[v] > dfn[u]`，两者别混。
- 原 java 的 `main` 把递归版 `tarjan1/dfs1` 注释掉、改调 `tarjan2/dfs2` 迭代版，C++ 照抄——1e6 个点的递归深度必然爆默认栈。

---

## 二、通讯网破坏（Code02_NetworkDamage）

**题意**：无向连通图，`q` 次询问 `x y z`：只删掉点 `z` 之后，`x` 和 `y` 还连通吗？断连输出 `yes`，仍连通输出 `no`。

**思路推导（保留原作者思路）**：只有 `z` 落在 `x-y` 的圆方树链上（且 `z` 是圆点）时，删 `z` 才会把 `x`、`y` 分到两边。树上的「点在路径上」用距离一判就出来：`dist(x,z) + dist(z,y) == dist(x,y)`。这里 `dist` 是边数，树上是唯一路径，等式成立等价于 `z` 在路径上。

```cpp
for (int i = 1, x, y, z; i <= C::q; i++) {
    cin >> x >> y >> z;
    // z 在圆方树的 x-y 路径上 ⇒ 删掉 z 之后 x 和 y 断连
    if (C::getDist(x, y) == C::getDist(x, z) + C::getDist(y, z)) {
        cout << "yes\n";
    } else {
        cout << "no\n";
    }
}
```

**状态定义**：和上一题同一个圆方树，`getDist` 是树上的边数距离，`getLca` 是倍增 LCA。

**复杂度**：`O(n + m + q log n)`。

**易错点**：

- 输出是小写 `yes` / `no`，别手滑写成 `YES` / `NO`。
- `z == x`（或 `z == y`）时按题意 `x` 都被删了，判据自动给 `yes`，不用特判。
- `n ≤ 2e4`、`m ≤ 1e5` → 圆方树最多 `4e4` 点，`MAXP = 18` 够；C++ 版写 21 也无所谓。
- 距离用 `int` 就行，路径长度最多 `2n`。

---

## 三、路径问题（Code03_PathProblem）

**题意**：无向连通图（无重边无自环），给三个互不相同的点 `a b c`，问是否有一条从 `a` 出发、经过 `b`、到 `c` 结束且不重复经过点的路径。

**思路推导（保留原作者思路）**：存在这种路径 ⟺ `b` 所在的点双（在圆方树上是 `b` 的某个邻居或 `b` 自己）落在 `a-c` 的树上路径上。实现上把 `b` 的所有邻点打上标记，然后让 `a` 和 `c` 同时往上爬（谁浅谁先不动，靠交换保证从深的那个爬），谁先踩到标记谁就赢。

```cpp
static bool check() {
    for (int ei = head2[b]; ei > 0; ei = next2[ei]) {
        flag[to2[ei]] = true;           // 标记 b 的全部邻点
    }
    while (a != c) {
        if (dep[a] < dep[c]) {          // 谁深谁往上爬
            int tmp = a; a = c; c = tmp;
        }
        a = fa[a];
        if (flag[a]) return true;        // 踩到 b 的邻点 → b 在 a-c 链上
    }
    return false;
}
```

**状态定义**：`flag[]` 只在这一题用，标记 `b` 的全部邻点（圆点邻居和方点邻居都算）；`a`、`c` 是全局变量，爬的过程会改它们。

**复杂度**：建树 `O(n + m)`，查询 `O(n)`，本题只问一次，够用。

**易错点**：

- 标记的是 `b` 的**邻点**而不是 `b` 自己，因为 `b` 算不算「在链上」要由它的邻居来代理。
- 循环条件 `while (a != c)` 靠交换把深的往上提，两人最终停在 LCA，LCA 本身也会在 `a = fa[a]` 之后被检查到。
- 题目保证 `a b c` 互不相同；如果自己出题允许相同，要先特判。
- 原 java 这题把递归 tarjan 直接留着（`n` 小），C++ 版照抄，没改迭代。

---

## 四、城市阻断（Code04_Blockade）

**题意**：对每个点 `i`，只删掉与 `i` 相连的所有边（`i` 保留），问图里有多少个**有序**点对 `(x, y)`（`x ≠ y`）会失去连通，`(x,y)` 和 `(y,x)` 算两个。

**思路推导（保留原作者思路）**：先建圆方树，然后一遍树上 DP 统计。对圆点 `u`，删掉它的邻边会把树切成若干块：每棵子树一块，剩下「父方向」一块。任意两块之间的点对都会断，于是：

- 子树 `v` 与其它所有点：`siz[v] * (n - siz[v] - 1)`；
- 父方向与子树（除 `u`）：`(n - siz[u]) * (siz[u] - 1)`；
- `u` 自己与任意点（`u` 没被删，但它成了孤点）：`2 * (n - 1)`，有序对要乘 2。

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
    siz[u_] += u_ <= n ? 1 : 0;      // 方点不计大小
    if (u_ <= n) {
        ans[u_] += 1LL * (n - siz[u_]) * (siz[u_] - 1);
        ans[u_] += 2LL * (n - 1);
    }
}
```

**状态定义**：`siz[u]` 是圆方树子树里的**圆点**个数（方点自己不加）；`ans[u]` 是 `long long` 的答案。

**复杂度**：`O(n + m)`，输出 `n` 行。

**易错点**：

- 答案必须 `long long`：`n = 1e5` 时点对能到 `1e10`。
- `siz` 只累加圆点，方点进去不加 1，否则公式全歪。
- `(n - siz[u] - 1)` 里的 `-1` 是扣掉 `u` 自己，别漏。
- 图是连通图（题目保证），只从 1 开始 tarjan 就行。

---

## 五、铁人两项（Code05_Duathlon）

**题意**：无向图（可能不连通），数三元组 `(a, b, c)`：三点互不相同，且存在从 `a` 出发、经过 `b`、到 `c` 结束、沿途不重复点的路径。

**思路推导（保留原作者思路）**：`a`、`c` 固定后，能当选 `b` 的点 = 圆方树上 `a-c` 路径上的圆点，再加上路径上每个方点代表的点双里其余的圆点（因为方点内部的点互相都能绕）。于是把方点的权记成 `deg - 2`（这个点双的圆点数减 2，`a`、`c` 的位置已经占掉），圆点权记 1，问题变成「树上所有点对的路径权和」。

树上 DP：每条边 `u → v` 的贡献是 `siz[v] * (total - siz[v]) * 边权`，`total` 是当前连通块的圆点数。

```cpp
if (u_ <= n) {
    ans += 1LL * siz[v] * (total - siz[v] - 1);              // 圆点当 b 时要在对面扣掉自己
} else {
    ans += 1LL * siz[v] * (deg[u_] - 2) * (total - siz[v]);  // 方点整块都要算
}
siz[u_] += siz[v];
```

**状态定义**：`deg[方点]` = 这个点双里的圆点数（等于它连出去的边数）；`total` 是当前连通块里圆点总数，`main` 里**每个连通块都要先清 0**。

**复杂度**：`O(n + m)`。

**易错点**：

- 图可能不连通，`main` 里按 `dfn[i] == 0` 找根，每个根单独 `tarjan + dpOnTree`，`total = 0` 要写在循环里。
- 圆点那条贡献里的 `-1` 是扣掉 `u` 自己（`b` 不能等于 `a`/`c` 已由 `total - siz[v]` 体现，这里再扣的是 `u`）。
- `ans` 用 `long long`（`n = 1e5` 时能到 `1e10`）。
- 建树时点双弹栈要注意 `popNode`，`do-while` 写法别写错。

---

## 六、边的查询（Code06_EdgeQueries）

**题意**：无向连通图，`q` 次询问 `x y`：从 `x` 到 `y` 的所有简单路径上出现过的边里，有多少条边满足「删掉它，`x` 和 `y` 仍连通」。

**思路推导（保留原作者思路）**：目标边就是落在某个点双内部的边——点双里删一条边，两点还绕得回去；桥删了就断。先把每条原边记到它所属点双对应的方点上（`edgeCnt[方点]++`），此时方点计数为 1 的说明这个点双只有一条边，就是桥，置 0 踢掉。之后在圆方树上做前缀和，查询用四项容斥。

```cpp
static void buildEdgeCnt() {
    for (int i = 1; i <= m; i++) {
        int fa = stjump[a[i]][0], fb = stjump[b[i]][0];
        if (fa == fb || stjump[fa][0] == b[i]) edgeCnt[fa]++;
        else edgeCnt[fb]++;
    }
    for (int i = n + 1; i <= cntn; i++)
        if (edgeCnt[i] == 1) edgeCnt[i] = 0;   // 桥，删了必断
    dfsCnt(1, 0);                              // 变成根到 u 的前缀和
}

static int query(int x, int y) {
    int xylca = getLca(x, y), lcafa = stjump[xylca][0];
    return edgeCnt[x] + edgeCnt[y] - edgeCnt[xylca] - edgeCnt[lcafa];
}
```

**状态定义**：`edgeCnt[u]` 先存「`u` 这个方点包住几条原边」，`dfsCnt` 之后变成「根到 `u` 路径上的边权和」。

**复杂度**：`O((n + m) + n log n + q log n)`。

**易错点**：

- 方点计数 `== 1` 说明是桥，必须清 0；`== 2` 及以上才是「删一条还能绕」。
- 容斥是 `cnt[x] + cnt[y] - cnt[lca] - cnt[fa[lca]]`，`fa[lca]` 那一项别丢。
- 每条原边只归属一个方点：`stjump` 里挑「哪一端的父亲就是方点」的那个，逻辑照抄，别自己重写。
- 重边会让「点双里只有一条边就是桥」这个判断失真，题目保证无重边。

---

## 七、警察（Code07_Policija）

**题意**：无向连通图（无重边），`q` 条查询，两种：`1 a b c d` 删掉边 `(c,d)` 后 `a b` 是否仍连通；`2 a b c` 删掉点 `c` 后 `a b` 是否仍连通。都回答 `yes` / `no`。

**思路推导（保留原作者思路）**：

- 删边：`(c,d)` 只有是桥时才可能断。tarjan 时 `low[v] > dfn[u]` 就是桥，顺手记下这条边对应的方点 `cutMap[(c,d)] = 方点`。之后看这个方点是否落在 `a-b` 的树链上（重链剖分 + `mustPass`）。
- 删点：直接判 `c` 是否在 `a-b` 的树链上，同一个 `mustPass`。

```cpp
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

**状态定义**：`top/fa/dep` 是重链剖分的三个数组；`cutMap` 是 `map<pair<int,int>, int>`（桥 → 方点编号），因为要按边查。

**复杂度**：建树 + 剖分 `O(n + m)`，每次查询 `O(log n)`。

**易错点**：

- 查询 `1` 给的 `(c,d)` 顺序不定，查 `cutMap` 前要按小在前规范化；查不到说明不是桥，直接 `yes`。
- `mustPass` 返回 true 表示「删了就断」，输出要反过来：`mustPass ? "no" : "yes"`。
- 题目卡常（原 java 都过不去），C++ 用 `cin` 记得关同步；递归函数照原作者的意思没改成迭代。
- 边从 1 编号、`i` 与 `i ^ 1` 成对，`cnt1` 从 1 起步。

---

## 八、游客（Code08_Tourists）

**题意**：`n` 个城市、`m` 条双向道路的连通图，每个城市有报价。`q` 条操作：`C x y` 把 `x` 的报价改成 `y`；`A x y` 问从 `x` 到 `y` 自由选路（不重复经过城市）能遇到的最低价。

**思路推导（保留原作者思路）**：还是「方点代表整块」，所以查询就是圆方树链上的最小值。但 `C` 修改报价时，一个圆点属于多个点双，暴力改所有方点会炸。技巧：**每个方点的 multiset 只存它的儿子（圆点）的报价**，方点的值算「除父亲以外的最小值」；这样改一个圆点只动它父亲那一个方点，`O(log n)`。查询时如果 LCA 是方点，它父亲的报价没被它存，要单独补一笔。

```cpp
// 树链剖分 + 线段树求链上最小
static int pathMin(int x, int y) {
    int ans = INF;
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]]) swap(x, y);
        ans = min(ans, query(nid[top[x]], nid[x], 1, cnti, 1));
        x = fa[top[x]];
    }
    if (dep[x] < dep[y]) swap(x, y);
    ans = min(ans, query(nid[y], nid[x], 1, cnti, 1));
    // y 是方点时，方点里没存父亲（圆点）的报价，补上
    if (y > n) ans = min(ans, arr[fa[y]]);
    return ans;
}
```

**状态定义**：`arr[u]` 圆点存报价、方点存它儿子 multiset 的 `min`；`nid[u]` 是剖分后的线段树下标；`query(l, r, 1, cnti, 1)` 是线段树区间最小值。

**复杂度**：建树 `O((n + m) log n)`，每次操作 `O(log^2 n)`。

**易错点**：

- 方点的 multiset 只存**儿子**，修改一个圆点只更新它父方点，别把父方点也塞进去，否则 `C` 操作要改一堆。
- 查询完记得判链顶（循环结束后那个 `y`）是不是方点，是就补 `arr[fa[y]]`，漏了会挂。
- 遍历树建 multiset 时用 BFS/DFS 的父子关系，别把父亲塞进去。
- 初始报价读 `n` 个数，注意是在边之前读。

---

## 九、战略游戏（Code09_StrategyGame）

**题意**：多组数据。无向连通图，每次给一个点集 `S`，问至少删掉多少个点（不能删 `S` 里的点）能让 `S` 里的点两两不连通。

**思路推导（保留原作者思路）**：答案 = 圆方树「以 `S` 为关键点的虚树」上圆点个数减去 `|S|`（因为 `S` 自己不能被删）。虚树不用真的建出来：把 `S` 按 dfn 排序，相邻两点距离累加，再加上首尾的距离，总和除以 2 就是虚树的边数；每条虚树边每跨过一个圆点就贡献一个可删点，端点 `S` 那几个要扣掉。

```cpp
static int compute() {
    sort(arr, 1, s);
    int sumDist = 0;
    for (int i = 1; i < s; i++) sumDist += getDist(arr[i], arr[i + 1]);
    sumDist += getDist(arr[1], arr[s]);
    // 首尾两点的 LCA 如果是圆点，它没被 dist 统计两遍，要补 1
    int extra = getLca(arr[1], arr[s]) <= n ? 1 : 0;
    return sumDist / 2 + extra - s;
}
```

**状态定义**：`dist[u]` 只累计**圆点**个数（不是深度），所以 `getDist` 是「路径上圆点数之差」；`arr[1..s]` 是排好序的关键点。

**复杂度**：每组 `O((n + m) + Σ(k log k + k log n))`。

**易错点**：

- 多测！`prepare()` 要清 `head1/head2/dfn`，还有 `head2[n+1 .. 2n]` 那半段方点的边表，漏清必崩。
- `dist` 只数圆点，`extra` 那个 `+1` 补的是 LCA 本身（若它是圆点）。
- 相邻求和用的是 dfn 序，排序前要是按点号排的，答案会错。
- 结果可能为 0（`S` 里点本身就是一条链），别加奇怪的下界。

---

## 十、国土规划（Code10_LandPlanning）

**题意**：无向连通图，`q` 次操作，每次给一个点 `x`：翻转它的状态（0/1）。每次翻转后输出「有多少个点，删掉它会让所有状态为 1 的点不再连通」。

**思路推导（保留原作者思路）**：状态为 1 的点集 `S` 在圆方树上的虚树，其上的圆点就是「关键点」（删了会断开 `S`）。答案 = `n - 关键点数`。

`q` 次翻转如果每次重建虚树太慢，于是用 `set` 按 dfn 维护 `S`，类似「动态维护虚树周长」：只更新 `x` 在 `set` 里的前驱、后继，`delta = dist(x,low) + dist(x,high) - dist(low,high)`，随翻转加减。

```cpp
int delta = getDist(u_, low) + getDist(u_, high) - getDist(low, high);
if (arr[u_]) sumDist += delta; else sumDist -= delta;
...
// 虚树边数 = sumDist/2，虚树上的圆点数 = 边数 + 1 当 LCA 是圆点
int extra = getLca(seg[*st.begin()], seg[*st.rbegin()]) <= n ? 1 : 0;
return sumDist / 2 + extra;
```

**状态定义**：`arr[i]` 是状态；`st` 是存 dfn 的 `set<int>`；`sumDist` 是 `S` 在 dfn 序上相邻两点（首尾相接）距离之和；`nid[u]` 把点映射成 dfn。

**复杂度**：建树 `O((n + m) log n)`，每次翻转 `O(log n)`（set 操作 + LCA）。

**易错点**：

- 输入格式：第一行 `n m q`，然后 `m` 条边，最后 `q` 个 `x`（不是先边后 `q`）。
- `st.lower_bound(id)` 严格小于，`upper_bound(id)` 严格大于，没有就环绕到头/尾。
- 翻转的两个方向：插入要 `+delta`，删除要 `-delta`，判断看翻转**之后**的 `arr[u_]`。
- `|S| ≤ 1` 时 `sumDist` 归 0，否则前驱后继会指到自己。
- 最后如果 `st` 空，关键点数为 0，答案 `n`。

---

## C++ 移植要点

1. **静态数组**：原 java 的 `public static int[] head = new int[MAXN]` 一律写 `inline static int head[MAXN];`，C++17 的 inline 变量不用类外定义，也不会多重定义。
2. **大数组不放栈上**：所有 `MAXN` 级别的数组都做成结构体的 inline static 成员（等价于全局），`MAXN` 按「圆点 + 方点」开成两倍。
3. **递归改迭代**：`tarjan`、`dfs`（求深度和倍增表）、`dpOnTree` 原作者都给了递归和迭代两份。`main` 里调的是迭代版，因为 `n` 到 `5e5`/`1e6` 时递归深度必然爆栈。迭代写法照讲解 118 的套路：`stack[][3]`（或 `4`）存 `{点, 状态, 父亲/边}`，弹栈时按状态决定「进」还是「出」。尾号 `2` 的文件只留递归版，方便对照。
4. **`>>>` 本节一次都没用**：没有位运算取符号的写法，倍增表的下标全非负，`>>` 等价；真遇到负数右移要按规则 9 换无符号。
5. **`LinkedList / HashMap / TreeMap`**：`ArrayDeque` 当队列的地方换手写 `int` 数组 + 两指针；`TreeMap<值, 次数>` 换 `multiset`；`HashMap` 换 `unordered_map`，但 Code07 的 `cutMap` 要按 `pair` 查，用 `map<pair<int,int>, int>` 更省事。
6. **`StringBuilder`**：本节没有；多行输出直接 `cout`。
7. **输入输出**：`StreamTokenizer` / `BufferedReader` → `ios::sync_with_stdio(false); cin.tie(nullptr);`；多测要 `prepare()` 清场。
8. **类名**：`struct` 名保留原 `Code01_RoadsMeet` 等，提交时改 `Main`；每个文件末尾的 `main` 包在 `#ifndef NO_MAIN` 里，方便测试程序 `#define NO_MAIN` 后直接 `#include`。
9. **栈**：递归版文件（尾号 `2`，以及 Code08 的两个版本）在 `n` 大的链上要加 `-Wl,--stack=268435456` 编译，否则栈溢出；默认栈只够小数据。

## 正确性验证

二十个 cpp（10 题 × 2 版）全部用 `g++ -std=c++17 -Wall -O2` 编译，0 error 0 warning。每题把 `_1`/`_2` 两个 exe 同时拉去和 Python 暴力对拍（`n ≤ 7` 的随机连通小图，暴力枚举所有简单路径 / 逐点逐边删掉跑 BFS 当标准答案），各 10~25 组，0 处不一致。另外做了这些手造边界：

**Code01_RoadsMeet**：5 万点长链，答案必须是 `|x-y| + 1`，抽查 `1 50000` → 50000、`2 2` → 1、`1 2` → 2，全对。

**Code02_NetworkDamage**：2 万点长链，问 `1 20000 z`。`z` 在中间 → `yes`；`z` 是端点 → `yes`（端点被删了自然不连通）；迭代版和递归版（加大栈）答案逐字相同。

**Code03_PathProblem**：8 点随机图与暴力枚举对拍；`b` 在 `a-c` 链外、`b` 恰在链上两类都覆盖到。

**Code04_Blockade**：2 万点长链，逐个 `i` 和手推公式 `n^2 - ((i-1)^2 + (n-i)^2 + 1)` 逐行比对，20000 个答案全部相同。

**Code05_Duathlon**：不连通图（两块各一个三角形）分别统计，与暴力三元组枚举一致。

**Code06_EdgeQueries**：纯树（全是桥，答案恒 0）和带环图各测；容斥的四项在 `x == y`、`x` 是 `y` 祖先两种形态下都对。

**Code07_Policija**：两类查询都覆盖，非桥的边查询直接 `yes`。

**Code08_Tourists**：1e5 点长链 + 300 条操作（177 个 `A` 查询），答案与「区间最小值」逐条吻合；这条链默认栈直接 `STATUS_STACK_OVERFLOW`（实测退出码 0xC00000FD），加 `-Wl,--stack=268435456` 重编后两版都过。

**Code09_StrategyGame**：两组数据连着跑（链 1-2-3 和链 1-2-3-4），验证 `prepare()` 清场没漏；答案 1 和 1，与暴力删点枚举一致。

**Code10_LandPlanning**：单点翻转 → `n-1`；翻转两次回到空集 → `n`；1e5 长链上三个点，删除中间任意点都断，答案 0。

## 本集小结

- **圆方树**：`low[v] >= dfn[u]` 弹边栈建方点，圆点连方点。它把「点双」压成一个点，于是「删点断不断」「必经点有几个」全变成树上路径问题。
- **必经点**：`x-y` 链上的圆点。链长 `L` 时圆点数是 `L/2 + 1`（圆点方点严格交替）。
- **删点判定**：`z` 在 `x-y` 链上就断，用 `dist(x,z) + dist(z,y) == dist(x,y)` 判，`O(log n)`。
- **删边判定**：桥才可能断；tarjan 时 `low[v] > dfn[u]` 记下桥对应的方点，再判它在不在链上。
- **统计类**（Blockade / Duathlon / EdgeQueries）都是「方点带权 + 树上 DFS 汇总」：方点权是 `deg-2`（点双内圆点数减 2）或包住的边数，圆点权是 1。
- **动态类**（Tourists / StrategyGame / LandPlanning）把圆方树和线段树、`set` 维护的虚树拼起来，核心公式都是「链上 / 虚树上的圆点计数」。
- 十道题两个版本，递归版只用于对照（`n` 大时要 `-Wl,--stack=268435456`），正式提交用迭代版。