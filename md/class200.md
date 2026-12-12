# 200【挺难】仙人掌图和相关题目

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集只讲一件事：**仙人掌**（每条边最多属于一个简单环的连通图）。全部算法都建立在同一个 tarjan 骨架上——`low[v]` 和 `dfn[u]` 比一下，分出「没扎口袋 / 割边 / 环」三种情况。环上一律「断环成链」，再按需求换成单调队列、链上 DP、虚树 DP。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 仙人掌删边方案数 | 洛谷 P4129 | [Code01_CactusDeleteEdge1.cpp](../cpp/class200/Code01_CactusDeleteEdge1.cpp) · [Code01_CactusDeleteEdge2.cpp](../cpp/class200/Code01_CactusDeleteEdge2.cpp) | ACM：`n m` / `m` 条路径（每条 `k x1..xk`） |
| 加边方案数 | 洛谷 P3687 | [Code02_CactusAddEdge1.cpp](../cpp/class200/Code02_CactusAddEdge1.cpp) · [Code02_CactusAddEdge2.cpp](../cpp/class200/Code02_CactusAddEdge2.cpp) | ACM：`T` 组，每组 `n m` + `m` 条 `u v` |
| 仙人掌最长路线 | 洛谷 P6335 | [Code03_CactusLongestRoute1.cpp](../cpp/class200/Code03_CactusLongestRoute1.cpp) · [Code03_CactusLongestRoute2.cpp](../cpp/class200/Code03_CactusLongestRoute2.cpp) | ACM：`n m` + `m` 条 `u v` |
| 仙人掌最大独立集 | 洛谷 P4410 / P10779 | [Code04_CactusIndependentSet1.cpp](../cpp/class200/Code04_CactusIndependentSet1.cpp) · [Code04_CactusIndependentSet2.cpp](../cpp/class200/Code04_CactusIndependentSet2.cpp) | ACM：`n m` + `m` 条边 + `n` 个点权 |
| 仙人掌直径 | 洛谷 P4244 | [Code05_CactusDiameter1.cpp](../cpp/class200/Code05_CactusDiameter1.cpp) · [Code05_CactusDiameter2.cpp](../cpp/class200/Code05_CactusDiameter2.cpp) | ACM：格式同 P4129（路径） |
| 仙人掌最短路 | 洛谷 P5236 | [Code06_CactusShortestPaths1.cpp](../cpp/class200/Code06_CactusShortestPaths1.cpp) · [Code06_CactusShortestPaths2.cpp](../cpp/class200/Code06_CactusShortestPaths2.cpp) | ACM：`n m q` + `m` 条 `u v w` + `q` 条 `x y` |
| 最短路最大值 | UOJ #87 | [Code07_MaximumOfShortestPath1.cpp](../cpp/class200/Code07_MaximumOfShortestPath1.cpp) · [Code07_MaximumOfShortestPath2.cpp](../cpp/class200/Code07_MaximumOfShortestPath2.cpp) | ACM：`n m` + 边 + `q` 组 `k a1..ak` |
| 仙人掌路径翻转 | UOJ #158 | [Code08_CactusPathFlip1.cpp](../cpp/class200/Code08_CactusPathFlip1.cpp) · [Code08_CactusPathFlip2.cpp](../cpp/class200/Code08_CactusPathFlip2.cpp) | ACM：`n m q` + 边 + `q` 条 `op x` |
| 遍历找环模版 | 课堂模版 | [ShowDetail1.cpp](../cpp/class200/ShowDetail1.cpp) · [ShowDetail2.cpp](../cpp/class200/ShowDetail2.cpp) | 无原题；补了调试 `main`（读 `n m` + 边，打印 dfn/low） |

> 每题的 `_1` 是原 java 的「类结构 + 手写栈迭代 tarjan」写法，`_2` 是原 java 注释里附的 C++ 参考写法（全局数组 + 递归 tarjan）。**两份逻辑完全一样，只是风格不同。**

---

## 一、仙人掌删边方案数（Code01）

**题意**：`m` 条路径描述一个无向图。删掉若干条边、剩下的图仍然连通（允许一条不删），求方案数；图不是仙人掌输出 0。答案很大，要高精度。

**核心思想**：仙人掌删边后还连通，等价于**每个环至少删一条边**。环与环之间只在环顶相交、边不共用，所以各环独立：

```
答案 = Π (环边数 + 1)
```

「环边数 + 1」是这条环上「删 1 条、删 2 条……」的选择数，+1 是「这条环一条都不删」。判定仙人掌靠一个计数：**环顶节点可以当多个环的环顶，非环顶节点最多属于一个环**，所以 `cycleCnt[i] >= 2` 或者有 `dfn[i] == 0`（不连通）就不是仙人掌。

**关键代码**（环的统计 + 高精度）：

```cpp
} else {                       // low[v] == dfn[u]：u 是环顶，出栈就是一个完整环
    cntc++;
    edgeCnt[cntc] = 1;
    int pop;
    do {
        pop = sta[top--];
        edgeCnt[cntc]++;
    } while (pop != v);
}
// 答案：java 是 BigInteger，这里改成十进制字符串乘小整数
static void multiply(int x) {
    int carry = 0;
    for (int i = (int) ans.size() - 1; i >= 0; i--) {
        int cur = (ans[i] - '0') * x + carry;
        ans[i] = (char) (cur % 10 + '0');
        carry = cur / 10;
    }
    ...
}
```

**复杂度**：tarjan `O(n + m)`；方案数部分 `O(环数 × 答案位数)`。

**易错点**：

- 边编号必须从 **2** 开始（`cntg = 1` 再 `nxt[++cntg]`），`(e ^ 1) == preEdge` 里的 `preEdge = 0` 才能当「没有父边」的哨兵。
- 不是仙人掌、或者图不连通，都要输出 0，两件事分开判。
- 高精度乘小整数要从**低位**开始乘、进位往高位补，别写成从高位扫。

---

## 二、加边方案数（Code02）

**题意**：给一个无向连通图，加若干条新边后仍是仙人掌（不许自环、不许重边），允许一条不加，求方案数 mod 998244353，多组数据。

**核心思想**：先 tarjan，把**所有环上的边标记出来**，顺便判仙人掌。然后把这些环边删掉——剩下的是一片森林。森林上每个点会伸出若干条「支路」（未标记的边 + 子树），加边只能在**不同支路之间**连（同一支路连了就成环上环）。

于是纯计数问题：`k` 个方向里两两配对（配对后不可再用），也可以有方向不配对。

```
f[0] = f[1] = 1, f[2] = 2
f[i] = f[i-1] + (i-1) * f[i-2]        // 第 i 个方向不配对 + 和前 i-1 个中的某一个配对
```

```cpp
static void dpOnTree1(int u, int fa) {
    vis[u] = true;
    long long ans = 1;
    int direction = fa == 0 ? 0 : 1;   // 根没有上方支路
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa && !cycleEdge[e]) {
            dpOnTree1(v, u);
            ans = ans * dp[v] % MOD;
            direction++;
        }
    }
    dp[u] = ans * f[direction] % MOD;
}
```

**复杂度**：`O(n + m)` 每组。

**易错点**：

- 标记环边时，环顶 `u` 的 `fromEdge[u]` 也要标（那是环的入口边），漏了就多算一条支路。
- 多组数据必须清 `head / dfn / low / fromEdge / cycleCnt / vis / dp`，`cntg` 重置成 1。
- 迭代版 `dpOnTree2` 的收尾分支里，`for (int e = head[u]; ...)` 会遮蔽成员 `e`——原 java 就这样写，语义没错，但读的时候别以为是同一个变量。

---

## 三、仙人掌最长路线（Code03）

**题意**：仙人掌，路线可以任选起点，但必须在 1 号点结束；点可重复经过、边不能重复，求最长路线的边数。

**核心思想**：tarjan 的同时做 dp。

- `f[u]`：以 `u` 为头的子仙人掌里，从 `u` 出发并**回到** `u` 的最大边数——每条割边子树都能出去再回来，所以直接累加。
- `g[u] = f[u] + delta`：`delta` 是「最后挑一条路走一半、不回来」能多赚的最大增量。

环上要正反各扫一遍，因为从环顶到环上某点可以走两侧之一：

```cpp
int best = 0, sum = 1;
for (int i = 1; i <= siz; i++) {          // 正向绕
    best = max(best, sum + g[cycle[i]]);
    sum += f[cycle[i]] + 1;
}
f[u] += sum;
int otherSide = sum;
for (int i = 1; i <= siz; i++) {          // 反向绕
    otherSide -= f[cycle[i]] + 1;
    best = max(best, otherSide + g[cycle[i]]);
}
return best - sum;                        // 返回的是增量 delta
```

**复杂度**：`O(n + m)`。

**易错点**：

- `dpOnCycle` 返回的是 `best - sum`（增量），不是 `best`。
- 环顶可能挂着多个环，`f[u] += sum` 是累加，别写成赋值。
- 割边分支里 `delta = max(delta, g[v] + 1)`，那个 `+1` 是跨过去的这条边。

---

## 四、仙人掌最大独立集（Code04）

**题意**：仙人掌上选点，相邻不能同选，最大化点权和（P10779 是点权全 1 的版本，`main` 里改一行即可）。

**核心思想**：`dp[u][0/1]` 表示选 / 不选 `u` 的最大收益。

- 割边：`dp[u][0] += max(dp[v][0], dp[v][1])`，`dp[u][1] += dp[v][0]`。
- 环：把环顶 `u` 以外的点组成一条链，链上跑两遍 DP——**不选 `u`** 时链首选不选都行；**选 `u`** 时链首必须不选，用 `pre1 = -INF` 封死。

```cpp
pre0 = dp[cycle[1]][0]; pre1 = dp[cycle[1]][1];
for (int i = 2; i <= siz; i++) {
    int x = cycle[i];
    cur0 = max(pre0, pre1) + dp[x][0];
    cur1 = pre0 + dp[x][1];
    pre0 = cur0; pre1 = cur1;
}
dp[u][0] += max(pre0, pre1);
pre0 = dp[cycle[1]][0]; pre1 = -INF;      // 选 u，链首强制不选
for (int i = 2; i <= siz; i++) { /* 同上 */ }
dp[u][1] += pre0;
```

**复杂度**：`O(n + m)`。

**易错点**：

- 负无穷别用 `INT_MIN`，加法会溢出，用 `-1e9`。
- 环上第一圈必须在**进来时**就把 `dp[u][0] = 0, dp[u][1] = arr[u]` 初始化好，环处理是在 `dp[u]` 的基础上累加。
- 点权在 P4410 和 P10779 之间切换，只动读入那一行。

---

## 五、仙人掌直径（Code05）

**题意**：两点距离是「最短路径上的边数」，求任意两点距离的最大值。

**核心思想**：`dist[u]` = 以 `u` 为头的子仙人掌里，`u` 到任意点的**最短路**距离的最大值。

- 割边：`diameter = max(diameter, dist[u] + dist[v] + 1)`，然后 `dist[u] = max(dist[u], dist[v] + 1)`。
- 环：把 `dist[u]` 和环上各点 `dist` 排成 `arr[1..siz]`，复制一份接在后面（断环成链），用单调队列求 `arr[i] + i + arr[j] - j` 的最大值，队列里只留「沿环走不超过半圈」的点。

```cpp
int l = 1, r = 0;
que[++r] = 1;
for (int i = 2; i <= siz << 1; i++) {
    while (l <= r && (i - que[l]) * 2 > siz) l++;                  // 只走最短路那半圈
    diameter = max(diameter, arr[i] + i + arr[que[l]] - que[l]);
    while (l <= r && arr[que[r]] - que[r] <= arr[i] - i) r--;      // 维护最大
    que[++r] = i;
}
for (int i = 2; i <= siz; i++)
    dist[u] = max(dist[u], arr[i] + min(i - 1, siz - (i - 1)));     // 环顶往外：取近侧
```

**复杂度**：`O(n + m)`（每个环只扫线性长度，均摊）。

**易错点**：

- `(i - que[l]) * 2 > siz` 是「走远路了」的判定，写成 `>=` 会在偶数环上错。
- 断环成链必须复制一份 `arr[i + siz] = arr[i]`。
- 环顶自身的 `dist[u]` 是 `arr[1]`，最后那行 `for` 从 2 开始。
- `arr / que` 要开 `MAXN << 1`，环是「双倍」用的。

---

## 六、仙人掌最短路（Code06）

**题意**：带权仙人掌，`q` 次询问两点的最短路。

**核心思想**：**圆方树** + 树链剖分。tarjan 每发现一个环，就新建一个方点，边权这样定：

- 方点 → 环顶：0
- 方点 → 环上其他圆点：`min(cycleLen[pop], cycleSum - cycleLen[pop])`，即沿环走较短的一侧。

查询时分两种情况：

```cpp
int xylca = lca(x, y);
if (xylca <= n) {                       // LCA 是圆点，直接树上距离
    ans = len[x] + len[y] - (len[xylca] << 1);
} else {                                // LCA 是方点，落在同一个环上
    int fx = find(x, xylca), fy = find(y, xylca);
    ans = len[x] + len[y] - len[fx] - len[fy];
    int small = min(cycleLen[fx], cycleLen[fy]);
    int big   = max(cycleLen[fx], cycleLen[fy]);
    ans += min(big - small, cycleSum[xylca] - (big - small));
}
```

**复杂度**：建树 `O(n + m)`，每次询问 `O(log n)`。

**易错点**：

- `cycleLen[x]` 是「从环顶沿环走到 x」的距离，`big - small` 才是两点在环上的那段弧。
- `find(x, square)` 返回的是「x 往上走到方点下面一层的那个儿子」，别和 `lca` 混。
- 原图链式前向星只要 `MAXN` 大小（`m <= 2*10^4`），开成 `MAXM << 1` 是浪费。
- 图可能不连通，tarjan 要外层 `for` 每个点。

---

## 七、最短路最大值（UOJ #87）

**题意**：每次给 `k` 个点，任选两个（可以同点），求它们之间最短路距离的最大值。`n`、所有询问的 `k` 之和 `<= 3*10^5`。

**核心思想**：圆方树 + **虚树** + 环上单调队列。每次询问只保留这 `k` 个点和它们的 LCA 建虚树（`O(k log k)`），在虚树上做「带环的树形 dp」。

建虚树：关键点按 `dfn` 排序，插入相邻关键点的 `lca`，再排序去重，相邻两点连边。

```cpp
sort(arr + 1, arr + k + 1, [](int a, int b) { return dfn[a] < dfn[b]; });
for (int i = 1; i < k; i++) {
    tmp[++len] = arr[i];
    tmp[++len] = lca(arr[i], arr[i + 1]);
}
```

方点上的处理，原作者特意写了一段注释：**先把所有孩子递归完，再收集环上的点**：

```cpp
for (int e = head3[u]; e > 0; e = next3[e]) dpOnTree(to3[e]);   // 先全递归
int siz = 0;
for (int e = head3[u]; e > 0; e = next3[e]) {
    int v = to3[e], f = find(v, u);
    dist[f] = dist[v] + len[v] - len[f];
    idx[++siz] = f;
    dist[u] = max(dist[u], dist[v] + len[v] - len[u]);
}
computeOnCycle(u, siz);
```

**复杂度**：建树 `O((n+m) log n)`，每次询问 `O(k log k)`，总 `O((n + Σk) log n)`。

**易错点**：

- 方点的两个 `for` **不能合并**：`idx` 是全局数组，边递归边收集会被孩子的递归覆盖成脏数据。
- 虚树每次都要把用到的 `head3[tmp[i]] = 0` 清掉，不能全量 `memset`（会超时）。
- `dfn` 在 tarjan 里用过一次，`dfs2` 里要重新编号（`cntd = 0` 之后），排序用的是第二种。
- `computeOnCycle` 里先把 `idx` 按 `cycleLen` 排序，才能断环成链。

---

## 八、仙人掌路径翻转（UOJ #158）

**题意**：环长都是奇数（所以到根的**最短路、最长路都唯一**）。点初始全黑，三种操作：翻转 x 到根的最短路 / 最长路 / 查询以 x 为头的子仙人掌里黑点数。

**核心思想**：还是圆方树 + 树链剖分，但要把点**分成三类**，用三棵线段树分别维护：

- `dfnType = 1`：圆点，位于「环顶 → 环中重儿子」的**短**路径侧
- `dfnType = 2`：圆点，位于**长**路径侧
- `dfnType = 3`：必经点（环中重儿子、只当环顶、不参与任何环的普通点）

这样「短 / 长 / 必经」三条路上的点分别落在三棵树里，翻转时按 `op` 选树，`jobt = 3` 就是三棵一起翻。

```cpp
static void flipCycle(int u, int x, int op) {
    int h = son[u];
    bool near = pos[x] * 2 < cycleSum[u];       // x 在离重儿子近的一侧吗
    if ((near && op == 1) || (!near && op == 2)) {
        reverse(cyclel[u], dfn[x], 3, 1, cntn, 1);
        if (pos[h] < pos[x]) reverse(dfn[h], dfn[h], 3, 1, cntn, 1);
    } else {
        reverse(dfn[x], cycler[u], 3, 1, cntn, 1);
        if (pos[h] > pos[x]) reverse(dfn[h], dfn[h], 3, 1, cntn, 1);
    }
}
```

**复杂度**：预处理 `O(n + m)`，每次操作 `O(log² n)`。

**易错点**：

- 环长是奇数，所以 `pos[x] * 2 < cycleSum` 一定能分出「近 / 远」，不会出现两边一样近。
- `cycleDfn` 里先排非重儿子的点、最后才排重儿子 `h`，这样重儿子的 dfn 在环区间末尾，子树的 dfn 区间才连续。
- 建完树要把「还是 0」的圆点补成 3 类：`if (dfnType[dfn[i]] == 0) dfnType[dfn[i]] = 3;`
- 查询答案 = 「自己这一个点」+「子树的 dfn 区间」，两段都要查。

---

## 九、遍历找环模版（ShowDetail1 / ShowDetail2）

**内容**：整集的骨架。tarjan 走到儿子 `v` 回来，按 `low[v]` 与 `dfn[u]` 的关系分三种：

```cpp
if (dfn[v] == 0) {
    tarjan(v, e);
    fromWeight[v] = w;                    // v 的 from 信息
    if (low[v] < dfn[u]) {                // 没扎起口袋，继续往上递
        low[u] = min(low[u], low[v]);
    } else if (low[v] > dfn[u]) {         // 割边
        top--;
    } else {                              // low[v] == dfn[u]：u 是环顶，发现了环
        // 从栈里 u..v 这一段就是一个环
    }
} else if (dfn[v] < dfn[u]) {             // 回边，闭合边的信息给入环节点
    fromWeight[v] = w;
    low[u] = min(low[u], dfn[v]);
}
// dfn[v] > dfn[u] 是弃边，什么也不做
```

**易错点**：

- 原模版没写 `cntg = 1`，全局变量默认 0，第一条边编号就成了 1，`(e ^ 1) == preEdge` 里的 `0` 哨兵立刻撞车、根一个邻居都走不出去。**用之前必须 `cntg = 1`**，C++ 版里已补上并注明。
- 必须判 `(e ^ 1) == preEdge` 跳过反向边，否则父子边会被当成回边。
- 弃边（`dfn[v] > dfn[u]`）不用 `low` 更新，否则环会被算两遍。

调试 `main` 跑 4 个点的样例（`1-2, 2-3, 3-1, 3-4`）输出：

```
1 dfn=1 low=1 fromWeight=1
2 dfn=4 low=1 fromWeight=2
3 dfn=2 low=1 fromWeight=3
4 dfn=3 low=3 fromWeight=5
stack : 1 3 2
```

栈里剩下 `1 3 2` 正是那个 3 环——因为模版里环处理是空的，没有出栈；割边 `3-4` 已经 `top--` 掉了。

---

## C++ 移植要点

1. **类内静态数组**：`public static int[] head = new int[MAXN]` → `inline static int head[MAXN];`，C++17 的 inline 变量不需要类外再定义。
2. **递归改迭代**：原 java 的 `tarjan2 / dpOnTree2` 用手写栈 + `push/pop` 存 `(u, preEdge, status, e[, fa])`，搬过来就是五个平行数组加一个 `stacksiz`；`status = -1` 是刚进点，`0` 是儿子收尾，`1` 是处理回边。**没有擅自把递归版改成迭代**，两版都保留，`_1 / _2` 各一份。
3. **递归深度**：`Code02`（n = 5e5）、`Code07`（3e5）、`Code08`（5e4 的链）递归版都会爆 C++ 默认栈，文件头已注明；这类规模要用 `_1` 的迭代版。
4. **`long` → `long long`**：Code02 的 `f / dp`、Code07 的 `len / dist / cycleLen`、Code08 的 `weight2` 都是 java `long`，C++ 一律 `long long`。
5. **`BigInteger` → 字符串**：Code01 只用到「乘小整数」，写个 `multiply(int x)` 就够，不必上高精度库。
6. **`FastReader` → 关同步**：`ios::sync_with_stdio(false); cin.tie(nullptr);`，这几题都是百万级边，开关不能漏。
7. **链式前向星**：`next1 / to1` 与 `std::next` 不冲突（成员 / 全局作用域优先），保持原名不改。
8. **大数组**：全部放全局 / `inline static`，100 万级边表 16 MB 也在 BSS 里，不进栈。
9. **同名遮蔽**：`cycleLink` 里 `int tmp = stasiz;` 遮蔽全局 `tmp[]`、`buildVirtualTree` 里 `int len = 0;` 遮蔽全局 `len[]`——原 java 就这么写，C++ 语义一致，加了注释免得读者误会。

## 正确性验证

编译：18 个文件全部 `g++ -std=c++17 -Wall -O2`，**0 error 0 warning**。

对拍：把原 java 编成 `class200.*`（javac 21），和 C++ 版喂同一份输入比输出（`_2` 的 java 文件里其实只有注释掉的 C++ 代码、没有类，所以以 `_1` 的 java 为准，两份 C++ 同时比）。

手工小数据（自己构造，非官方样例）：

- 3 点三角环 `3 2 / 3 1 2 3 / 2 3 1`：Code01 输出 `4`（环 3 条边 → 3+1），Code05 输出 `1`（三点两两相邻）。
- 5 点五元环 `5 2 / 5 1 2 3 4 5 / 2 5 1`：Code05 输出 `2`，验证了「只走半圈」的队列弹出逻辑。
- 三角环 + 3-4 一条边：Code05 输出 `2`。
- 三角环 + 4-5、4-6 两条边（6 点）：Code03 输出 `4`（`5-4-3-2-1`），Code04 输出 `32`（选 5、6、3，`11+12+9`），手算一致。
- 两个三角环 `1-2-3` 与 `4-5-6`、中间连 `3-4`：Code06 四次询问输出 `4 / 3 / 3 / 2`，Code07 三组询问输出 `4 / 2 / 1`，Code08 六次操作输出 `6 / 2 / 4 / 0`。
- Code02 两组（三角环 / 6 点链）输出 `1 / 16`：三角环连一条新边都不行，只剩「不加」这一种。

随机对拍：脚本生成 6 个随机仙人掌（9~13 点，35% 概率挂 3~5 元的环），Code01/Code05 输出 `100 / 5 / 5 / 20 / 20 / 20` 和 `4 / 6 / 6 / 6 / 4 / 6`，Code06 在另一组 6 个带权随机仙人掌上 30 个询问全部一致，**java 与两份 C++ 输出完全吻合**。

## 本集小结

- **骨架只有一套**：`low[v]` 对 `dfn[u]` 三分（小于 / 大于 / 等于），分别对应「环没闭合 / 割边 / u 是环顶」。所有题都是在三个分支里填不同的处理。
- **环上一律断环成链**：复制一份数组接在后面，然后单调队列（直径、最短路最大值）或链上 DP（独立集、最长路线）。判定「别绕远路」的统一写法是 `(i - j) * 2 > siz`。
- **圆方树**是最值/查询类问题的通用解法：环缩成方点，方点到圆点的边权取环上较短一侧，剩下的就是树剖 + LCA 的活；查询挂在方点时再单独算一次环上的那段弧。
- **虚树**负责「每次只给 k 个点」的询问：关键点按 dfn 排序、插入相邻 LCA、去重、相邻连边；方点上必须先递归完所有孩子再收集环上节点，否则全局 `idx` 被覆盖。
- **边编号从 2 开始**是这一集所有代码的隐含前提（`cntg = 1`），模版 `ShowDetail` 漏了这一句，是唯一的坑。
