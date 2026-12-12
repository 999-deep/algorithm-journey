# 199【必备】基环树

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本节要点**

- *n* 个点、*n* 条边的图，连通块必定「一个环 + 若干棵挂在环上的树」，叫**基环树**（n=1 时是自环）。
- 套路只有两步：**先把环找出来**，再**把环和分树分开处理**。
- 无向图找环：`dfn[u] < dfn[v]` 时认回边，沿 `from[]` 走回入口，环就出来了。
- 有向图找环：反向边不保证存在，改在「环的末尾」认——走到 `state[v] == 1` 的 v 就是入口（见 FollowUp）。
- 环上的问题一律化成**倍长断环成链**：前缀和 + 单调队列 / 前后缀最值。

---

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 说明 |
|---|---|---|---|
| 定向道路 | CF711D | `Code01_DirectedRoads1.cpp` / `...2.cpp` | 计数，2^all 减环 |
| 简单路径数量 | CF1454E | `Code02_NumberOfSimplePaths1.cpp` / `...2.cpp` | 统计贡献 |
| 骑士 | 洛谷 P2607 | `Code03_Knight1.cpp` / `...2.cpp` | 基环树 DP |
| 城市环路 | 洛谷 P1453 | `Code04_RingRoad1.cpp` / `...2.cpp` | 基环树 DP + 手写栈 |
| 树直径最小化 | CF835F / P1399 | `Code05_DiameterMinimize1.cpp` / `...2.cpp` | 断环 + 前后缀最值 |
| 岛屿 | 洛谷 P4381 | `Code06_Island1.cpp` / `...2.cpp` | 基环树直径 + 单调队列 |
| 最短距离 | 洛谷 P4949 | `Code07_ShortestDistance_cpp_1.cpp` / `_cpp_2.cpp` / `_java_1.cpp` / `_java_2.cpp` | 断环 HLD / 环点 HLD |
| 旅行 | 洛谷 P5022 / P5049 | `Code08_Journey1.cpp` / `...2.cpp` | dfs 序贪心 |
| 有向图找环（补充） | 无 | `FollowUp1.cpp` / `FollowUp2.cpp` | 有向基环树 |

后缀 `_1` 是课程里的 Java 实现，`_2` 是作者写在 Java 注释里的 C++ 版，逻辑一致；`Code07` 是 `_cpp_*` / `_java_*` 交叉的两份实现。

---

## 一、定向道路（Code01_DirectedRoads1 / 2）

**题意**：n 个点 n 条无向边，每个连通块是基环树。给每条边定向，要求有向图无环，求方案数 mod 1e9+7。

**核心思想**：每个块独立，答案相乘。块内一共 *all* 条边，随便定向有 2^all 种；会成环当且仅当**环上每条边都顺着同一个方向绕圈**，只有顺、逆 2 种，剩下的树边随便定（2^(all-cycle) 种）。所以贡献 = `2^all - 2^(all-cycle+1)`。`cycle` 同时是环上点数、环上边数。

**关键代码**

```cpp
// 找环：无向边在 dfn 小的一端认一次
for (int e = head[u]; e > 0; e = nxt[e]) {
    int v = to[e];
    if (dfn[v] == 0) { from[v] = u; dfs(v); }
    else if (dfn[u] < dfn[v]) {
        cycle[cntb]++;                       // 回边本身是一条环边
        for (int i = v; i != u; i = from[i]) cycle[cntb]++;
    }
}
// 统计
long long a = power(2, all[cntb]);
long long b = power(2, all[cntb] - cycle[cntb] + 1);
ans = ans * ((a - b + MOD) % MOD) % MOD;
```

**复杂度**：时间 O(n)，空间 O(n)。

**易错点**：减法取模要 `+MOD`；指数是 `all-cycle+1`（回边那条要算进去）；`(e+1)>>1` 才是无向边编号。

---

## 二、简单路径数量（Code02_NumberOfSimplePaths1 / 2）

**题意**：n 点 n 边基环树，无重边自环。数简单路径（点不重复、边数 ≥1，正反向算同一条）。

**核心思想**：路径分两类。**两端在同一棵分树里**：树内路径唯一，`C(siz,2)`。**两端分属不同分树**：必然经过环，而 b 是环上点、往外只挂一棵树，所以只要路径一端落在 b 的分树里、另一端不在，就是一条，贡献 `siz*(n-siz)`。对每个环上点累加即可。

**关键代码**

```cpp
for (int i = 1; i <= n; i++) {
    if (cycle[i]) {
        dpOnTree(i, 0);                       // 环上点当根，求分树大小
        ans += siz[i] * (siz[i] - 1) / 2 + siz[i] * (n - siz[i]);
    }
}
// dpOnTree 只往 !cycle[v] 的分树里走，环不进去
```

**复杂度**：时间 O(n)，空间 O(n)。

**易错点**：`siz` 用 long long（千万级乘法）；只 `dfs(1)`，本题保证单连通；多组数据记得 `prepare()` 清 `head/dfn/cycle/cntg/cntd`。

---

## 三、骑士（Code03_Knight1 / 2）

**题意**：洛谷 P2607。n 点 n 边，点权，相邻两点不能同选，最大权值和。

**核心思想**：把「基环树最大独立集」拆成环边二选一。dfs 找到环上一条边 `x-y`，把它**断掉**就变成树，跑两遍树形 DP：一遍以 x 为根（此时 y 随便，正解必含于 `dp[x][0]` 或 `dp[x][1]`，取 `dp[x][0]` 那侧）、一遍以 y 为根，取 max。因为断开的这条边要求 x、y 不能都选，两个「一端不选」的解合起来正好覆盖全部合法解。

**关键代码**

```cpp
void dpOnTree(int u, int fa) {
    dp[u][0] = 0;  dp[u][1] = arr[u];
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa && (e + 1) >> 1 != skip) {     // skip：断掉的那条环边
            dpOnTree(v, u);
            dp[u][0] += max(dp[v][0], dp[v][1]);
            dp[u][1] += dp[v][0];
        }
    }
}
// 每个连通块
x = y = 0;  dfs(i);
dpOnTree(x, 0);  cur = dp[x][0];
dpOnTree(y, 0);  cur = max(cur, dp[y][0]);
ans += cur;
```

**复杂度**：时间 O(n)，空间 O(n)。

**易错点**：`dp` 必须是 long long；两遍 DP 会覆盖同组数据，第二遍重算没问题，但别漏清 `dp`；每个连通块各自求一遍再累加。

---

## 四、城市环路（Code04_RingRoad1 / 2）

**题意**：洛谷 P1453。单连通基环树，点权，相邻不同选，最大和 × k，保留一位小数。

**核心思想**：和 P2607 完全同一个 DP，差别只有两点：一是输入边是 0 基（要 `u++; v++;`），二是 n=1e5 的链会把递归栈打爆，所以本文件把 `dfs` 和 `dpOnTree` 各写了两份：**递归版**（dfs1 / dpOnTree1）和**手写栈迭代版**（dfs2 / dpOnTree2），`compute()` 调迭代版。这也正是作者留两份代码的用意。

**关键代码**

```cpp
// 迭代 dfs：status == -1 进点；status == 1 表示从这条边回退
while (stacksize > 0) {
    pop();
    if (status == -1) { dfn[u] = ++cntd; e = head[u]; }
    else {
        v = to[e];
        if (status == 1 && dfn[u] < dfn[v]) { x = u; y = v; skip = (e + 1) >> 1; }
        e = nxt[e];
    }
    if (e != 0) {
        v = to[e];
        if (dfn[v] == 0) { push(u, 0, 0, e); push(v, -1, 0, -1); }
        else push(u, 1, 0, e);
    }
}
```

**复杂度**：时间 O(n)，空间 O(n)。

**易错点**：`dpOnTree2` 里 `e == 0` 的分支才是「儿子全处理完、汇总」的时刻，别写成继续找下一条边；全局 `fa` 被 `pop()` 改，push 时要显式带 `fa` 参数。

---

## 五、树直径最小化（Code05_DiameterMinimize1 / 2）

**题意**：CF835F（王国道路）/ 洛谷 P1399（快餐店）。带权基环树，删掉环上一条边变成树，让树直径最小。

**核心思想**：删边后直径只有两种来源。**①在分树内部**：跟删哪条边无关，先求 `ans1 = max(每棵分树的直径)`。**②跨环**：删掉第 i 条环边后，跨环最长的路径 = 环上前后缀拼出来的最大值，用四个数组 `preMax / preDiameter / sufMax / sufDiameter` 扫一遍取 min。答案 `max(ans1, ans2)`。P1399 只要把结果 `/2` 保留一位小数。

**关键代码**

```cpp
// 分树：dist 往下伸的最大深度，顺手更新分树直径
if (v != fa && !cycle[v]) {
    dpOnTree(v, u);
    diameter = max(diameter, dist[u] + dist[v] + w);
    dist[u] = max(dist[u], dist[v] + w);
}
// 环：断第 i 条边后的跨环直径
for (int i = 1; i <= cnta; i++) {
    preMax[i]      = max(preMax[i - 1], height[i] + sum);
    preDiameter[i] = max(preDiameter[i - 1], sum + height[i] + best);
    best = max(best, height[i] - sum);
    sum += val[i];
}
// 答案
ans = min(ans, max(preMax[i] + sufMax[i + 1],
                   max(preDiameter[i], sufDiameter[i + 1])));
```

**复杂度**：时间 O(n)，空间 O(n)。

**易错点**：边权 1e9，`dist/height/sum` 全要 long long，`ans` 初值用 LLONG_MAX；`sum` 是**环上前缀距离**，`preMax` 里存的是 `height[i] + sum`（两种下标口径别混）；`dpOnTree` 递归深度 = 分树深度，长链会爆栈。

---

## 六、岛屿（Code06_Island1 / 2）

**题意**：洛谷 P4381。多连通块基环树，求每块「点不重复路径的最大边权和」（基环树直径）并求和。

**核心思想**：直径 = max(分树内部直径, 跨环最长路)。跨环那条把环**拆成 2 倍长度**，做前缀和 `sum[]`，问题变成在长度 ≤ cnta 的窗口里最大化 `height[i] + height[j] + sum[i] - sum[j]`，单调队列 O(cnta)。

**关键代码**

```cpp
sum[1] = 0;
for (int i = 2, j = 1; j <= cnta; i++, j++) sum[i] = val[j];
for (int i = cnta + 2; i <= cnta * 2; i++) sum[i] = sum[i - cnta];
for (int i = 1; i <= cnta * 2; i++) sum[i] += sum[i - 1];
// 单调队列：队头维护 height - sum 最大
for (int i = 1; i <= cnta * 2; i++) {
    while (ql <= qr && que[ql] <= i - cnta) ql++;
    if (ql <= qr) ans2 = max(ans2, height[i] + height[que[ql]] + sum[i] - sum[que[ql]]);
    while (ql <= qr && height[que[qr]] - sum[que[qr]] <= height[i] - sum[i]) qr--;
    que[++qr] = i;
}
```

**复杂度**：时间 O(n)，空间 O(n)。

**易错点**：`sum/height/que` 都要开 `2*MAXN`（环上点复制一份）；`que` 存的是 **2 倍环上的下标**，不是点号；队列窗口是 `i - cnta`，别写成 `cnta-1`；多块要清 `cnta`。

---

## 七、最短距离（Code07 四份）

**题意**：洛谷 P4949。带权基环树，两种操作：改第 x 条边权、查 x 到 y 的最短路。

**核心思想（巧，`_cpp_1`/`_java_1`）**：只断环上**一条**边 `skipEdge` 变成树，树链剖分 + 树状数组维护「点权 = 到父亲那条边的边权」。x→y 的路径最多三种走法，取最小：不走断边、绕断边从 node1 那一侧、绕断边从 node2 那一侧。

**核心思想（好想，`_cpp_2`/`_java_2`）**：每个环上点带着自己的分树各做一棵 HLD（dfn 占 `1..n`），环上点再额外编号 `n+1..cntd`，环上的边也塞进同一个树状数组。跨分树时：树内两段 + 环上两点间的最短弧（前缀和取 min(p1, 总长-p1)）。

**关键代码（巧解法）**

```cpp
int getDistance(int x, int y) {
    int p1 = jump(x, y);
    int p2 = jump(x, node1) + w[skipEdge] + jump(node2, y);
    int p3 = jump(x, node2) + w[skipEdge] + jump(node1, y);
    return min(p1, min(p2, p3));
}
// 树状数组按「点」存边权：边 i 挂在下标 max(dfn[u[i]], dfn[v[i]])
add(max(dfn[u[i]], dfn[v[i]]), w[i]);
```

**复杂度**：时间 O((n+m) log n)，空间 O(n)。

**易错点**：跳链时 `sum(dfn[top[x]], dfn[x])` 的区间是**闭区间**，最后同链那段要 `+1` 去掉 LCA；改边权只改动**量** `val - w[edge]`；断掉的那条边不加入树状数组，但它的权值查询时要用。

---

## 八、旅行（Code08_Journey1 / 2）

**题意**：洛谷 P5022（n≤5000）/ P5049（n≤5e5）。普通树或基环树，从 1 出发，求字典序最小的 dfs 序列，基环树可删一条环边。

**核心思想**：普通树：**邻接表按点号升序**就得到唯一最优序列（贪心走最小儿子）。实现技巧：把无向边拆成 2m 条 `(u,v)`，按 `u` 升序、同 `u` 按 `v` **降序**排序，再头插建图，出来的邻接表正好升序。基环树：dfs 先标环；`path(u, back)` 在环上做一次「回头」判断——如果最后一个没访问的儿子 `end` 是环点且 `end > back`，就跳过它（留到从环另一侧过来再走），否则老老实实走。

**关键代码**

```cpp
bool EdgeCmp(Edge a, Edge b) {
    if (a.u != b.u) return a.u < b.u;
    return a.v > b.v;              // 降序 + 头插 => 邻接表升序
}
void path(int u, int back) {
    vis[u] = true;  ans[++cnta] = u;
    if (!cycle[u] || turn) { /* 按树走 */ return; }
    int end = 0;
    for (int e = head[u]; e > 0; e = nxt[e])
        if (!vis[to[e]]) end = to[e];             // 最后一个儿子
    turn = cycle[end] && end > back;              // 能不能回头
    ...
}
```

**复杂度**：时间 O(m log m)（排序），空间 O(n)。

**易错点**：`turn` 是全局开关，一旦回头成功后面全按树走；`end` 只有「最后一个未访问儿子」才有意义（邻接表升序）；`next` 要取「下一个未访问兄弟」当新的 back；java 版过不了 P5049 是常数问题，两版逻辑一致。

---

## 九、补充：有向图基环树找环（FollowUp1 / 2）

**题意**：课上没讲，有向版本的基环树找环，无对应题库。

**核心思想**：无向图之所以能在 `dfn[u] < dfn[v]` 认环，是因为边双向、环末尾 d 一定在入口 a 的邻居表里。有向图里 a→d 不一定有边，所以换个时机：**在环末尾认**。`state` 记 0/1/2（未访问 / 在递归路径上 / 递归完成），走到 u→v 且 `state[v] == 1`，v 就是入口、u 就是末尾，沿 `from[]` 往回标一整条环。

**关键代码**

```cpp
bool dfs(int u) {
    state[u] = 1;
    bool find = false;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (state[v] == 0) { from[v] = u; if (dfs(v)) find = true; }
        else if (state[v] == 1) {                 // v 还在递归路径上 => 环
            cycle[v] = true;
            for (int i = u; i != v; i = from[i]) cycle[i] = true;
            find = true;
        }
        if (find) break;
    }
    state[u] = 2;
    return find;
}
```

**复杂度**：时间 O(n+m)，空间 O(n)。

**易错点**：`state = 2` 之后不能再当环（那是横叉边，不是环）；有向图不需要 `dfn[u] < dfn[v]` 这一层判断；原文件没有建边函数和 main，这里补了 `addEdge` 和自测入口。

---

## C++ 移植要点

1. 数组全放 `inline static` 类成员或文件级全局，绝不放进栈（P2607 光 `dp` 就 16MB）。
2. `int[]` → `int[]`，`long[]` → `long long[]`，`boolean[]` → `bool[]`；`Arrays.fill` 用 for 循环代替。
3. `LinkedList/HashSet/HashMap` 本集没出现，链式前向星原样保留（`head/nxt/to/cntg`），没有硬套 vector。
4. `2^(...)` 一律快速幂 + long long 乘，别用 `pow`。
5. `Integer.MAX_VALUE` → `INT_MAX`，`Long.MAX_VALUE` → `LLONG_MAX`。
6. 无向边编号统一 `(e + 1) >> 1`，Java 的 `e / 2`（1 基）等价写法照抄即可。
7. 本集没有 `>>>`；所有移位都是非负整数 `>> 1`，不需要无符号。
8. **递归按原样保留**，没有擅自改迭代。爆栈实测：`Code01` 的 2e5 长链、`Code05` 的 1e5 长链，在默认栈上直接 `0xC00000FD`（栈溢出）退出；作者自己也在 P1453 那题给了手写栈版本（`Code04` 的 `dfs2/dpOnTree2`，1e5 长链 64ms 跑完）。真要在判题机上跑长链，编译加 `-Wl,--stack=268435456`，或照 `Code04` 的写法换成手写栈。
9. `printf("%.1f\n", k * ans)` 保输出格式（P1399 / P1453 都是保留一位小数）。

## 正确性验证

全部 20 个 `.cpp` 用 `g++ -std=c++17 -Wall -O2` 编译，**0 warning 0 error**。

随机对拍（固定种子，每项 30~40 组小数据，n ≤ 10）：
- `Code01` 两版 vs 2^n 枚举定向判环；
- `Code02` 两版 vs 全简单路径枚举；
- `Code03` / `Code04` 两版 vs 2^n 枚举最大独立集；
- `Code05` 两版 vs 枚举删环边 + 树直径；
- `Code06` 两版 vs 全简单路径求每块最大权（含多连通块）；
- `Code07` 四版 vs 每次改权后跑 dijkstra；
- `Code08` 两版 vs 枚举删环边取字典序最小 dfs；
- `FollowUp` 两版 vs 可达性判环点。

小数据手算核对：P2607 三角形 10/20/30 → 30；P1453 四元环 1,2,3,4、k=1 → 6.0；CF711D 三角+尾巴 `4 / 2 3 1 1` → 12；树 `1-2,1-3,2-4,2-5` 最小 dfs 序 → `1 2 4 5 3`。全部一致。

## 本集小结

- 基环树 = 环 + 分树，先把 `cycle[]` 标出来，后面的问题就退回树上问题。
- 无向图在 `dfn[u] < dfn[v]` 认环；有向图在 `state[v] == 1` 认环。
- 环上统计固定套路：断一条环边跑两遍 DP，或者倍长 + 前缀和 + 单调队列。
- 边权 1e9 的题，距离类数组一律 long long，别侥幸。
- 大深度递归是基环树题的隐形坑：要么加栈，要么像 P1453 那样手写栈。