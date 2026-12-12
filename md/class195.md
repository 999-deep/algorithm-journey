# 195【挺难】线段树优化建图

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集全是「图上边数会爆炸，但边有区间结构」的题：点连区间、区间连点、区间连区间、树上一条路径连另一条路径。套路只有一条——**把区间（或者路径拆出来的 O(log n) 段）先建成线段树，树上的父子边权 0，只用 O(log n) 条边就能表达「点 ↔ 一大片点」**。有向图分「出树」「入树」两棵（子→父、父→子），无向图按需要建一棵。剩下的都是模板拼装：Dijkstra、0-1 BFS、拓扑最长路、tarjan 缩点 + DAG 上 dp、树链剖分、倍增。

## 文件索引

每题两版：`Xxx1` 是按 java 逐行重写的 C++17，`Xxx2` 是原 java 文件里附带的作者 C++ 版（整理成合法 cpp，可独立编译）。

| 题目 | 平台 / 题号 | 重写版 | 作者 C++ 版 | 输入输出 |
| --- | --- | --- | --- | --- |
| 遗产 Legacy | CF 786B | [Code01_Legacy1.cpp](../cpp/class195/Code01_Legacy1.cpp) | [Code01_Legacy2.cpp](../cpp/class195/Code01_Legacy2.cpp) | `n q s`，q 行 3 种操作；输出 s 到 1..n，不连通 -1 |
| 旅程 Journeys | 洛谷 P6348 | [Code02_Journeys1.cpp](../cpp/class195/Code02_Journeys1.cpp) | [Code02_Journeys2.cpp](../cpp/class195/Code02_Journeys2.cpp) | `n m p`，m 行 `a b c d`（无向、代价 1）；输出 p 到各点最少边数 |
| 道路 Road | HDU 5669 | [Code03_Road1.cpp](../cpp/class195/Code03_Road1.cpp) | [Code03_Road2.cpp](../cpp/class195/Code03_Road2.cpp) | `T` 组，每组 `n m k` + m 行 `a b c d w`；输出 1 到 n 最小代价 |
| 沙漠 Desert | 洛谷 P3588 | [Code04_Desert1.cpp](../cpp/class195/Code04_Desert1.cpp) | [Code04_Desert2.cpp](../cpp/class195/Code04_Desert2.cpp) | `n s m`，s 行 `x v`，m 行 `l r k x1..xk`；输出 TAK+方案 或 NIE |
| 炸弹 Bomb | 洛谷 P5025 | [Code05_Bomb1.cpp](../cpp/class195/Code05_Bomb1.cpp) | [Code05_Bomb2.cpp](../cpp/class195/Code05_Bomb2.cpp) | `n` + n 行 `x r`；输出 Σ i·query(i) mod 1e9+7 |
| 美丽的树（树剖版） | CF 1904F | [Code06_BeautifulTreeHLD1.cpp](../cpp/class195/Code06_BeautifulTreeHLD1.cpp) | [Code06_BeautifulTreeHLD2.cpp](../cpp/class195/Code06_BeautifulTreeHLD2.cpp) | `n m`，树 + m 行 `1/2 a b c`；输出一种排列 或 -1 |
| 美丽的树（倍增版） | CF 1904F | [Code07_BeautifulTreeST1.cpp](../cpp/class195/Code07_BeautifulTreeST1.cpp) | [Code07_BeautifulTreeST2.cpp](../cpp/class195/Code07_BeautifulTreeST2.cpp) | 同上，不剖树、用倍增表当线段树 |
| 逛森林 Forest | 洛谷 P5344 | [Code08_Forest1.cpp](../cpp/class195/Code08_Forest1.cpp) | [Code08_Forest2.cpp](../cpp/class195/Code08_Forest2.cpp) | `n m s`，op1 单向传送、op2 加树边；输出 s 到各点花费 |
| 监狱 Jail | 洛谷 P9520 | [Code09_Jail1.cpp](../cpp/class195/Code09_Jail1.cpp) | [Code09_Jail2.cpp](../cpp/class195/Code09_Jail2.cpp) | 多组；树 + m 对 `(x,y)`；输出 Yes / No |

---

## 一、遗产 Legacy（Code01_Legacy）

**题意**：n 个点、起点 s、q 次操作：
1. `1 x y w`：x → y 一条有向边，权 w；
2. `2 x l r w`：x 连向 `[l,r]` 每个点，权 w；
3. `3 x l r w`：`[l,r]` 每个点连向 x，权 w。

求 s 到 1..n 的最短路，不连通输出 -1。`n,q ≤ 1e5`，`w ≤ 1e9`。

**核心思想**：朴素建边一次操作 O(n) 条，总边数 O(nq) 直接爆。把下标 1..n 建成两棵**线段树**，树边权 0，叶子直接复用点编号 1..n（不额外分配节点）：

- **出树**（out）边是**子 → 父**：表示「一个点集能汇到这个区间节点」。区间 → 点（op3）就在出树上挑 O(log n) 个节点，各连一条边到目标点。
- **入树**（in）边是**父 → 子**：表示「从区间节点能分发到区间里每个点」。点 → 区间（op2）就挑 O(log n) 个节点，从 x 各连一条边进去。

一次操作只加 O(log n) 条边，节点 O(n)，总边数 O((n+q)log n)。

**关键代码**（两棵树的建法 + 两个区间函数，重点看边方向）：

```cpp
static int buildOut(int l, int r) {
    int rt;
    if (l == r) { rt = l; }                  // 叶子就是真实点，复用编号
    else {
        rt = ++cntt;
        int mid = (l + r) >> 1;
        ls[rt] = buildOut(l, mid);
        rs[rt] = buildOut(mid + 1, r);
        addEdge(ls[rt], rt, 0);              // 出树：子 -> 父
        addEdge(rs[rt], rt, 0);
    }
    return rt;
}
static int buildIn(int l, int r) { ... addEdge(rt, ls[rt], 0); addEdge(rt, rs[rt], 0); ... }  // 入树：父 -> 子
// 点 -> 区间：在入树上找覆盖 [jobl,jobr] 的节点，jobx -> i
static void xToRange(int jobx, int jobl, int jobr, int jobw, int l, int r, int i) {
    if (jobl <= l && r <= jobr) { addEdge(jobx, i, jobw); return; }
    int mid = (l + r) >> 1;
    if (jobl <= mid) xToRange(jobx, jobl, jobr, jobw, l, mid, ls[i]);
    if (jobr > mid)  xToRange(jobx, jobl, jobr, jobw, mid + 1, r, rs[i]);
}
// 区间 -> 点：在出树上找覆盖节点，i -> jobx
static void rangeToX(int jobl, int jobr, int jobx, int jobw, int l, int r, int i) { ... addEdge(i, jobx, jobw); ... }
```

**复杂度**：节点 `O(n)`，边 `O((n+q) log n)`；Dijkstra 堆优化 `O(E log V)`。`n,q ≤ 1e5` 时节点 ≤ 1e5、边 ≤ 3×10^6。

**易错点**：

- **两棵树的边方向反了**：点 → 区间用入树（父 → 子），区间 → 点用出树（子 → 父）。写反不报错，只是答案全错。
- 叶子复用真实点编号，所以 `cntt` 从 `n` 起；两棵树共用一个 `cntt`、共用 `ls/rs`，但节点不能混用。
- 边权 int，最短路要 `long long`（`1LL << 60`）；`w` 最大 1e9，路径加和会超 int。
- 作者那份 `Code01_Legacy2.cpp` 用 `cin/cout` + `long long`，逻辑一样、对拍更好写。

---

## 二、旅程 Journeys（Code02_Journeys）

**题意**：n 个点排成一行，起点 p，m 次操作 `a b c d`：`[a,b]` 每个点与 `[c,d]` 每个点之间都加一条**无向边**（代价 1 条边）。求 p 到每个点经过的**最少边数**。`n ≤ 5e5`、`m ≤ 1e5`，保证整体连通。

**核心思想**：这是「区间 → 区间」，**两端都要拆**。引入两个中间点 `x, y`：`[a,b]` 每个点汇到 x（出树 `rangeToX`），x → y 连一条权 1 的边（**真实边权只放这一条**），y 在入树上分发到 `[c,d]`（`xToRange`）。题目是无向的，所以正反两次 `rangeToRange`。树边权全是 0、真实边权是 1，整张图**只有 0 和 1 两种边权**，用 0-1 BFS 代替 Dijkstra，省掉一个 log 和堆的开销。

**关键代码**：

```cpp
// 区间 [a,b] <-> 区间 [c,d]，真实边权 w 放在中间那条边上
static void rangeToRange(int a, int b, int c, int d, int w) {
    int x = ++cntt;
    int y = ++cntt;
    rangeToX(a, b, x, 1, n, rootOut);   // [a,b] 每个点 -> x
    xToRange(y, c, d, 1, n, rootIn);    // y -> [c,d] 每个点
    addEdge(x, y, w);
}
static void bfs01() {
    for (int i = 1; i <= cntt; i++) dist[i] = INF;
    dist[p] = 0;
    deq.push_front(p);
    while (!deq.empty()) {
        int u = deq.front(); deq.pop_front();
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e], w = weight[e];
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                if (w == 0) deq.push_front(v); else deq.push_back(v);
            }
        }
    }
}
```

**复杂度**：`O(V + E)`，V ≈ 4n、E 到 1e7 级别；比 Dijkstra 省一个 log，`5e5` 级别才跑得动。

**易错点**：

- 0-1 BFS 的 0 权边**入队首**、1 权边**入队尾**，写反就退化成 BFS 分层，答案错。
- `dist` 用 int，INF 取 `1 << 30`（取 `INT_MAX` 会加法溢出）。
- 一次 `rangeToRange` 新建 **2 个** 节点，`cntt += 2`；别只加一个。
- 题目是**无向**，主函数要正反各调一次 `rangeToRange`，只调一次答案会偏大。

---

## 三、道路 Road（HDU 5669）

**题意**：多组数据。每组 `n m k`：m 次操作 `a b c d w`，`[a,b]` 每个点与 `[c,d]` 每个点之间加一条权 w 的无向边；另有 k 次机会，每次经过一条边可以**免单**。求 1 到 n 的最低代价；不通输出 `CreationAugust is a sb!`。`n ≤ 5e4`、`m ≤ 1e5`、`k ≤ 10`、`w ≤ 1e3`。

**核心思想**：在上一题的图上加一层「**免单次数**」。状态 `(节点, 已用免单数)`，`dist[u][t]`：普通边 `dist[v][t] = dist[u][t] + w`；同一条边也能免单走到 `dist[v][t+1] = dist[u][t] + 0`。k ≤ 10，状态数最多 11 倍，建图仍然是区间 ↔ 区间（层是加在最短路那一层，不是加在建图上）。

**关键代码**：

```cpp
while (!heap.empty()) {
    Node cur = heap.top(); heap.pop();
    int node = cur.node, time = cur.time;
    long long cost = cur.cost;
    if (!vis[node][time]) {
        vis[node][time] = true;
        if (node == target) return (int)cost;        // 第一次弹出终点即最优
        for (int e = head[node]; e > 0; e = nxt[e]) {
            int v = to[e], w = weight[e];
            if (!vis[v][time] && dist[v][time] > cost + w) {              // 正常付费
                dist[v][time] = cost + w;
                heap.push({v, time, dist[v][time]});
            }
            if (time < k && !vis[v][time + 1] && dist[v][time + 1] > cost) { // 免单
                dist[v][time + 1] = cost;
                heap.push({v, time + 1, dist[v][time + 1]});
            }
        }
    }
}
```

**复杂度**：状态 `O((k+1)·V)`、边 `O((k+1)·E)`，`O(k·E log(kV))`。

**易错点**：

- 多组数据必须 `clear()`：`head[1..cntt]`、`cntg = cntt = 0`、清空堆。漏一个就串组。
- 免单只对**真实边**有意义，别在 0 权树边上「免单」，否则可以凭空省出一条真边的钱。
- 终点出堆就能 return，分层图也一样，前提是堆按 `cost` 排序。
- 输出串 `CreationAugust is a sb!` 一个字符都不能错（这题就是靠它整人）。

---

## 四、沙漠 Desert（Code04_Desert）

**题意**：长度 n 的序列，值域 `[1, 1e9]`。s 条 `x v` 表示第 x 个数确定是 v；m 条限制 `l r k x1..xk` 表示区间 `[l,r]` 里这 k 个位置的数**都严格大于**区间里其余位置。构造一组赋值，输出 `TAK` + 序列；矛盾输出 `NIE`。`n,s ≤ 1e5`、`m ≤ 2e5`、`Σk ≤ 3e5`。

**核心思想**：「严格大于」翻译成 `val[特殊] ≥ val[其余] + 1`。只需要**一棵**「父 → 子」的线段树（大区间能分发到每个点）。k 个特殊位置把 `[l,r]` 切成 k+1 段，每段用一个虚拟点 vnode 承接：特殊位置连到 vnode（`x → vnode`，权 0），vnode 再指向这些段（`vnode → 段`，权 **-1**）。边 `u → v, w` 的含义是 `val[u] + w ≤ val[v]`，在 DAG 上按拓扑序推**上界** `atMost[v] = min(atMost[u] + w)`——边权 -1 表示「从大的推到小的」，推出来的就是每个点能取的最大值。

**关键代码**：

```cpp
for (int i = 1; i <= m; i++) {
    int l = in.nextInt(), r = in.nextInt(), k = in.nextInt();
    int vnode = ++cntt;
    for (int j = 1; j <= k; j++) {
        int x = in.nextInt();
        addEdge(x, vnode, 0);                        // 特殊位置 -> 虚拟点
        xToRange(vnode, l, x - 1, -1, 1, n, root);   // 虚拟点 -> 左边那段「其余」
        l = x + 1;                                   // 特殊位置把区间切段
    }
    xToRange(vnode, l, r, -1, 1, n, root);           // 最后一段
}
while (qi <= qsiz) {
    int u = que[qi++];
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e], w = weight[e];
        if (atMost[v] > atMost[u] + w) {
            atMost[v] = atMost[u] + w;
            if ((val[v] != 0 && atMost[v] < val[v]) || atMost[v] < 1) return false;
        }
        if (--indegree[v] == 0) que[++qsiz] = v;
    }
}
return qsiz == cntt;                                  // 有环 = 无解
```

**复杂度**：节点 `O(n + Σk)`，边 `O((n + Σk) log n)`；拓扑 `O(V + E)`。

**易错点**：

- 边权 `-1` 是「严格大于」翻译过来的，写成 0 就变成「大于等于」，性质全变。
- 判环：`qsiz != cntt` 就是无解；光看 `atMost < 1` 不够。
- 已知点的值也参与约束：`atMost[v] < val[v]` 直接失败。
- 初始上界：已知点取 `val`，未知点取 `LIMIT = 1e9`（不是 INF，上限就是 1e9）。

---

## 五、炸弹 Bomb（Code05_Bomb）

**题意**：n 个炸弹在一条直线上，第 i 个坐标 `x_i`、半径 `r_i`（坐标严格递增）。i 爆炸会引爆所有 `|x - x_i| ≤ r_i` 的炸弹并连锁。`query(i)` 是 i 引爆后总共炸掉的个数（含自己），求 `Σ i·query(i) mod 1e9+7`。`n ≤ 5e5`、`|x_i| ≤ 1e18`、`r_i ≤ 2e18`。

**核心思想**：这是纯「点 → 区间」，树边是**子 → 父**（点集汇到区间节点）。每个炸弹从叶子向上走到覆盖 `[x-r, x+r]` 的 O(log n) 个节点，加 `i → 覆盖节点` 的 0 权边，靠树边把「爆炸传播」跑通。整张图是有向图，且相互引爆后可达的炸弹在坐标轴上**一定连续**，所以缩点后每个 SCC 只要 dp 出「能到达的最左 / 最右下标」，`query = mostr - mostl + 1`。

**关键代码**：

```cpp
static void dpOnDAG() {                 // scc 编号从大到小就是逆拓扑序的倒过来 = 拓扑序
    for (int i = sccCnt; i > 0; i--) {
        for (int ee = head[i]; ee > 0; ee = nxt[ee]) {
            int v = to[ee];
            mostl[v] = min(mostl[v], mostl[i]);
            mostr[v] = max(mostr[v], mostr[i]);
        }
    }
}
static int query(int node) {
    int scc = belong[node];
    return mostr[scc] - mostl[scc] + 1;
}
// main
long long ans = 0;
for (int i = 1; i <= n; i++) ans = (ans + 1LL * query(i) * i) % MOD;
```

**复杂度**：建图 `O(n log n)`，tarjan `O(V + E)`，dp `O(V + E)`。

**易错点**：

- 递归版 tarjan 在链状图上深度 O(n)，5e5 必爆栈——两版都保留（`tarjan1` 递归、`tarjan2` 迭代），主函数调**迭代版**。
- `lower()` 二分找第一个 `≥ x` 的下标，右端要用 `x + r + 1` 再减 1，直接用 `x + r` 会漏掉恰好等于边界的炸弹。
- `1LL * query(i) * i`：先乘后取模，`int` 乘会溢出。
- 坐标和半径都要 `long long`，`x - r` 能到 -3e18 级别。

---

## 六、美丽的树（树链剖分版，Code06_BeautifulTreeHLD）

**题意**：n 个点的树（1 为根），给 1..n 的一个排列，满足 m 条关系：`1 a b c` 表示 `a~b` 路径上**最小值**是点 c；`2 a b c` 表示**最大值**是 c（保证 c 在路径上）。输出任一方案，无解输出 -1。`n,m ≤ 2e5`。

**核心思想**：值小 → 值大建有向边，关系图必须无环，拓扑序就是答案。两种关系到边的翻译：

- 最小值是 c ⇒ c 比路径上**其余每个点**都小 ⇒ 路径去掉 c 之后，每个点连 `c → x`；
- 最大值是 c ⇒ 其余每个点连 `x → c`。

树上路径不是区间，但**树链剖分**（dfs1 求重儿子、dfs2 分配 dfs 序）之后，`a~b` 拆成 O(log n) 段连续的 dfs 序区间，问题退化成「点 ↔ 区间」——还是线段树优化建图，只是树建在 dfs 序上：`xToRange` 走**入树**（父→子），`rangeToX` 走**出树**（子→父）。拓扑时只给真实点赋值。

**关键代码**：

```cpp
// op=1：最小值是 z，z -> 其余点（区间被 z 切两半）
static void pathSet(int op, int x, int y, int z) {
    if (op == 1) {
        if (x <= z && z <= y) { xToRange(z, x, z - 1, 1, n, rootIn); xToRange(z, z + 1, y, 1, n, rootIn); }
        else                  { xToRange(z, x, y, 1, n, rootIn); }
    } else {                                            // op=2：最大值是 z，其余点 -> z
        if (x <= z && z <= y) { rangeToX(x, z - 1, z, 1, n, rootOut); rangeToX(z + 1, y, z, 1, n, rootOut); }
        else                  { rangeToX(x, y, z, 1, n, rootOut); }
    }
}
// 树链剖分把 a~b 拆成若干连续区间，c 换成它的 dfs 序
static void link(int op, int a, int b, int c) {
    while (top[a] != top[b]) {
        if (dep[top[a]] < dep[top[b]]) swap(a, b);
        pathSet(op, dfn[top[a]], dfn[a], dfn[c]);
        a = fa[top[a]];
    }
    pathSet(op, min(dfn[a], dfn[b]), max(dfn[a], dfn[b]), dfn[c]);
}
```

**复杂度**：`O((n + m log n) log n)` 建图，拓扑 `O(V+E)`，节点 `O(n)`、边 `O((n + m log n) log n)`。

**易错点**：

- **递归深度**：`dfs1/dfs2` 在链状树上是 O(n) 递归，原 java 就这么写，按要求不擅自改迭代——评测栈小就得自己改。
- 「路径去掉 c」必须是**两段**，c 落在中间时要把区间切成两半，切错了会漏边或多边。
- `pathSet` 接收的是 **dfs 序**，`link` 里必须把 c 换成 `dfn[c]`，别混着用。
- 有环输出 -1。

---

## 七、美丽的树（倍增版，Code07_BeautifulTreeST）

**题意**：同 CF 1904F。

**核心思想**：作者给了第二种拆路径的方式——**不剖树，用倍增表当线段树**。`idx(u, p) = u*MAXP + p` 表示「u 往上跳 2^p 步的这段祖先链」这个区间节点，下标压平省空间：

- 出树：大段指向小段（`(u,p) → (u,p-1)`、`(u,p) → (up(u,p-1), p-1)`），表示「这段路径能分发到更小的段」，给 `rangeToX` 收边；
- 入树：反过来，给 `xToRange` 分发。

拆 `a~b` 的路径就是两侧各做一次倍增跳，每次拆出 O(log n) 个 `(u,p)` 节点；`nearest(x, c)` 求路径上离 c 最近的祖先（即 LCA 那一侧），用来把 c 排除掉。

**关键代码**：

```cpp
// 路径 x -> y（y 是祖先）这段：每个区间节点连向 c
static void pathOut(int x, int y, int c) {
    if (dep[x] < dep[y]) swap(x, y);
    addEdge2(y, c);
    for (int p = MAXP - 1; p >= 0; p--) {
        if (dep[stjump[idx(x, p)]] >= dep[y]) {
            addEdge2(stout[idx(x, p)], c);
            x = stjump[idx(x, p)];
        }
    }
    if (x == y) return;
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[idx(x, p)] != stjump[idx(y, p)]) {
            addEdge2(stout[idx(x, p)], c);
            addEdge2(stout[idx(y, p)], c);
            x = stjump[idx(x, p)];
            y = stjump[idx(y, p)];
        }
    }
}
// 最小值是 c：a、b 两段（都不含 c）到 c
static void pathMin(int a, int b, int c) {
    if (a != c) pathIn(a, nearest(a, c), c);
    if (b != c) pathIn(b, nearest(b, c), c);
}
```

**复杂度**：节点 `O(n log n)`、边 `O(n log n + m log n)`；`n ≤ 2e5` 时节点约 3.4e6，空间比树剖大一截。

**易错点**：

- `idx(u,p) = u*MAXP + p` 会和真实点 1..n **撞号**，必须整体偏移（或统一由 `cntt` 分配）。
- 倍增拆链「先跳大步、跳不过再缩」，写反会拆重或漏段。
- `MAXP` 按 `log2(n)+2` 给（n=2e5 时 18 起），给 17 就是边界 RE。
- 空间：`MAXT = MAXN*41`、`MAXE = MAXN*201`，开小了越界写坏内存，症状是随机 WA。

---

## 八、逛森林 Forest（Code08_Forest）

**题意**：n 个点、起点 s，初始无边，m 条操作：
- `1 a b c d w`：若 a、b 不连通或 c、d 不连通，**忽略**；否则 `a~b` 路径上任一点可花费 w 传送到 `c~d` 路径上任一点（**单向传送，不是加边**）；
- `2 u v w`：u、v 已连通就忽略，否则加一条权 w 的无向边。

操作全部完成后求 s 到各点最小花费，不可达 -1。`n ≤ 5e4`、`m ≤ 1e6`、`w ≤ 100`。**这题卡常，java 版过不了，作者版是 C++。**

**核心思想**：「路径 → 路径」再加**动态连通性**。关键是操作的**语义顺序**：

- 连通性只由 op2 决定，而 op2 只会把两个连通块**合并**，所以已有连通块**内部**的路径永远不变 → 扫操作时**用并查集在线判断** op1 是否有效（两端都在同一个块里）就够了，事后建树不会让它失效。
- 有效 op1 存下来，等所有 op2 收集完，得到一片**森林**；对每棵树做倍增建图（出树 + 入树，`stout/stin` 压平），再把 op1 用「中间点」串起来：起点路径 → 中间点 → 终点路径。
- 最后从 s 跑 Dijkstra（边权正数，w ≤ 100）。

**关键代码**：

```cpp
for (int i = 1; i <= m; i++) {
    op = in.nextInt();
    if (op == 1) {
        a = in.nextInt(); b = in.nextInt(); c = in.nextInt(); d = in.nextInt(); w = in.nextInt();
        if (find(a) == find(b) && find(c) == find(d)) {   // 在线判断：两端都连通才有效
            u1[++cntq] = a; v1[cntq] = b; u2[cntq] = c; v2[cntq] = d; weight[cntq] = w;
        }
    } else {
        u = in.nextInt(); v = in.nextInt(); w = in.nextInt();
        int ufa = find(u), vfa = find(v);
        if (ufa != vfa) { addEdge1(u, v); addEdge1(v, u); addEdge2(u, v, w); addEdge2(v, u, w); father[ufa] = vfa; }
    }
}
// 路径 -> 路径：中间节点收两端
static void pathToPath(int a, int b, int c, int d, int w) {
    int x = ++cntt, y = ++cntt;
    pathOut(a, b, x);      // 起点路径的每个点 -> x
    pathIn(c, d, y);       // y -> 终点路径的每个点
    addEdge2(x, y, w);
}
```

**复杂度**：节点 `O(n log n)`、边 `O((n + m) log n)`；作者给的 `MAXT = 4e6`、`MAXE = 3e7`（3e7 个 int 就是 120MB，先算内存）。

**易错点**：

- op1 是**单向传送**，不是加边，不能反过来建。
- 连通性判断必须只用 op2 的边，且要**在线**判（扫到该操作时连通才算）。
- 每棵树单独建倍增表，dfs 序/深度按树重置，别跨树串。
- 空间和常数都很大：能不开 vector 就别开，`FastReader` 必用。

---

## 九、监狱 Jail（Code09_Jail）

**题意**：n 个房间组成一棵树，m 个囚犯，第 i 个从卧室 `x_i` 走到工作室 `y_i`，只走最短路。每条指令只能让一个囚犯沿一条边移动一步，**任何时刻任何房间不能同时有两个囚犯**。问能否全部送达，输出 `Yes` / `No`。`n,m ≤ 1.2e5`，囚犯的卧室两两不同、工作室两两不同。

**核心思想**：把「占用房间的先后顺序」变成有向图，判有没有环。每个囚犯建一个节点，每个房间建「进入 / 离开」两个标签（`startTag[i] = i`、`endTag[i] = i + n`），囚犯走过的路径用**倍增**拆成 O(log n) 段区间节点（`stout/stin`，压平成线段树结构）。边表示「必须排在前面」：

- `startTag[y] → prisoner`、`prisoner → endTag[y]`：路径上的点，囚犯得先「进」再「出」；
- 路径上每一段的区间节点与囚犯节点互相连边（`stout → prisoner`、`prisoner → stin`），表示那一段的点都要排进这个囚犯的行程里；
- 卧室和工作室相邻时的退化情况由 `link()` 里四条边直接处理。

最后拓扑排序，能排完 = `Yes`，有环 = `No`。

**关键代码**：

```cpp
static void pathSet(int x, int y, int prisoner) {   // 路径 x -> y（y 是祖先）
    if (dep[x] < dep[y]) swap(x, y);
    addEdge2(startTag[y], prisoner);
    addEdge2(prisoner, endTag[y]);
    for (int p = MAXP - 1; p >= 0; p--) {
        if (dep[stjump[x][p]] >= dep[y]) {
            addEdge2(stout[x][p], prisoner);
            addEdge2(prisoner, stin[x][p]);
            x = stjump[x][p];
        }
    }
    if (x == y) return;
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[x][p] != stjump[y][p]) {
            addEdge2(stout[x][p], prisoner); addEdge2(stout[y][p], prisoner);
            addEdge2(prisoner, stin[x][p]);  addEdge2(prisoner, stin[y][p]);
            x = stjump[x][p]; y = stjump[y][p];
        }
    }
}
static void link(int x, int y) {                    // 囚犯 x -> y
    int prisoner = ++cntt;
    addEdge2(prisoner, startTag[x]); addEdge2(prisoner, endTag[x]);
    addEdge2(startTag[y], prisoner); addEdge2(endTag[y], prisoner);
    if (stjump[x][0] != y && stjump[y][0] != x) {    // 不相邻才走路径
        int a = nearest(y, x), b = nearest(x, y);
        pathSet(a, b, prisoner);
    }
}
```

**复杂度**：节点 `O(n log n + m)`、边 `O((n + m) log n)`；`MAXT = MAXN*50`、`MAXE = MAXN*200`。

**易错点**：

- 建树 `build1` 是递归版，链上深度 O(n) 会爆栈，主函数调**迭代版 `build2`**（原 java 也是这么安排的）。
- 多组数据必须 `clear()`：`head1[1..n]`、`head2/indegree[1..cntt]` 清空，`cnt1 = cnt2 = cntt = cntd = 0`，`dep[1] = 0`。
- 囚犯卧室和工作室**相邻**时，路径上没有别的点，只靠 `link` 里那四条边，`pathSet` 不能乱调。
- `Yes/No` 大小写按题目。

---

## 十、测试与对拍

原 java 文件里没有官方样例（作者都是自造数据跑），所以这一节全是**随机对拍**：每个文件单独编译成 exe，Python 生成小数据喂进去，和独立写的暴力比对。

- 覆盖 Code01～Code08 两版（16 个 exe）+ Code09 两版，每轮随机数据都对比「重写版 / 作者版 / 独立暴力」三方。
- Code01/02/03/08：暴力用「每个点单独连边」的朴素 Dijkstra。
- Code04：小规模枚举赋值判可行性（值域压到 1..5）。
- Code05：`n ≤ 6` 时直接模拟连锁引爆（`x±r` 反复扫描），对比每个 `query(i)`。
- Code06/07：`n ≤ 5` 时枚举全排列，检查约束是否满足，并比对两边是否同 Yes/No。
- Code09：暴力用**状态空间 BFS**（每个囚犯在路径上的位置当状态，撞房间就剪枝），判定能否全部走完。
- 结果：seed=20261212 跑 30 轮、seed=777 跑 40 轮，**全部通过**（共 70 轮）。

## 本集小结

- **线段树优化建图**只有一件事：把区间结构（下标区间 / 树链 / 倍增段）建成 O(log n) 个辅助节点，树边 0 权。点 → 区间走「父 → 子」的入树，区间 → 点走「子 → 父」的出树，两棵都建就是通用的区间 ↔ 区间。
- **真实边权放在中间点那条边上**，别摊到树边。
- 选最短路：0/1 权用 0-1 BFS，正权用 Dijkstra，要构造上界用**拓扑最长路**（Code04），要数「能波及多少」用**缩点 + DAG 上 dp**（Code05）。
- 树上路径拆区间：**树链剖分**（Code06）或**倍增**（Code07/08/09），都要处理「去掉特殊点」和「两段拼接」。
- 森林题（Code08）的坑在语义顺序：连通性只能由 op2 决定，op1 必须在线判有效。
- 空间和递归深度是本集最大的敌人：`MAXT/MAXE` 给足（树剖 `n*10`、倍增 `n*40` 往上），tarjan/dfs 都有递归版，按要求保留但别拿链状数据硬跑。

一句话：**线段树不是拿来查区间的，是拿来「把一大片点打包成一个点」的——打包之后，Dijkstra、拓扑、缩点、tarjan 全都能原样套上去。**
