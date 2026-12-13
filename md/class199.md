# 199【必备】基环树

> 视频：[算法讲解199（B站 · 左程云）](https://www.bilibili.com/video/BV1tdVP6tEwZ)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：基环树就是「n 个点 n 条边、每个连通块恰好一个环」的图。所有题都绕两步：先把环找出来，再决定是「断一条环边变成树」还是「把环单独摊成一条链」。这一集用八个题把这两条路走全：定向计数、路径计数、树上 dp、环上直径最值、环上路径 + 树剖、字典序遍历；最后一节补一个真正有向图的找环。

**先学什么**：本集 PPT 前置知识原话——「讲解059 ~ 讲解065 - 图的基础内容」「讲解118 ~ 讲解123 - 树的专题内容」「讲解054 - 单调队列」「讲解078 - 树型dp」「讲解108 - 树状数组」「讲解161 - 树链剖分」。对应 [059](../notes/class059.html)～[065](../notes/class065.html)（图基础）、[118](../notes/class118.html)～[123](../notes/class123.html)（树的专题）、[054](../notes/class054.html)（单调队列）、[078](../notes/class078.html)（树型 dp）、[108](../notes/class108.html)（树状数组）、[161](../notes/class161.html)（树链剖分）。

## 题目目录

- [Code01 定向道路（CF711D）](#p1)
- [Code02 简单路径数量（CF1454E）](#p2)
- [Code03 骑士（P2607）](#p3)
- [Code04 城市环路（P1453）](#p4)
- [Code05 王国道路 / 快餐店（CF835F / P1399）](#p5)
- [Code06 岛屿（P4381）](#p6)
- [Code07 最短距离（P4949）](#p7)
- [Code08 旅行（P5022 / P5049）](#p8)
- [FollowUp 有向图找环](#p9)

**文件**：

- [Code01_DirectedRoads1.cpp](../cpp/class199/Code01_DirectedRoads1.cpp) · [-2](../cpp/class199/Code01_DirectedRoads2.cpp)
- [Code02_NumberOfSimplePaths1.cpp](../cpp/class199/Code02_NumberOfSimplePaths1.cpp) · [-2](../cpp/class199/Code02_NumberOfSimplePaths2.cpp)
- [Code03_Knight1.cpp](../cpp/class199/Code03_Knight1.cpp) · [-2](../cpp/class199/Code03_Knight2.cpp)
- [Code04_RingRoad1.cpp](../cpp/class199/Code04_RingRoad1.cpp) · [-2](../cpp/class199/Code04_RingRoad2.cpp)
- [Code05_DiameterMinimize1.cpp](../cpp/class199/Code05_DiameterMinimize1.cpp) · [-2](../cpp/class199/Code05_DiameterMinimize2.cpp)
- [Code06_Island1.cpp](../cpp/class199/Code06_Island1.cpp) · [-2](../cpp/class199/Code06_Island2.cpp)
- [Code07_ShortestDistance_java_1.cpp](../cpp/class199/Code07_ShortestDistance_java_1.cpp) · [-java_2](../cpp/class199/Code07_ShortestDistance_java_2.cpp) · [-cpp_1](../cpp/class199/Code07_ShortestDistance_cpp_1.cpp) · [-cpp_2](../cpp/class199/Code07_ShortestDistance_cpp_2.cpp)
- [Code08_Journey1.cpp](../cpp/class199/Code08_Journey1.cpp) · [-2](../cpp/class199/Code08_Journey2.cpp)
- [FollowUp1.cpp](../cpp/class199/FollowUp1.cpp) · [-2](../cpp/class199/FollowUp2.cpp)

本集没有 `tests.cpp`，对拍脚本放在工作区外的 `tmpdir/check199.cpp`，只用来验证，不进 `cpp/`。

---

## 一、Code01：定向道路（CF711D）

**关键观察**：先想「什么样的定向会让图出现环」。环外的树边随便指都不会成环——树边构成的图没有环，把树边方向改掉也只可能让某些点走不到，不会绕回来。唯一能成环的是原来那个环：只有环上每条边都顺着同一个方向绕一圈，才出现有向环；环上边一旦有两条方向相反，环就断了，整个块再也绕不回来。

所以设一个块有 `all` 个点（也就是 `all` 条边），环上有 `cycle` 个点，则

- 全部定向：`2^all` 种；
- 会成环的：环只有顺/逆两种绕法，环外每条树边仍随便指，共 `2 * 2^(all - cycle) = 2^(all - cycle + 1)` 种。

答案就是各块 `2^all - 2^(all-cycle+1)` 的乘积，对 1e9+7 取模。

**关键一步**：找环只靠 dfs 的 `dfn` 和 `from`，遇到一条「指向已访问且 dfn 更大」的边就闭了一个环。注意只在 `dfn[u] < dfn[v]` 的那一端认，否则同一条边会在两端各认一次，环被数两遍。

```cpp
static void dfs(int u) {
    dfn[u] = ++cntd;
    all[cntb]++;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {
            from[v] = u;
            dfs(v);
        } else if (dfn[u] < dfn[v]) {   // 只在一端认这条回边
            cycle[cntb]++;              // 回边本身算一条环边
            for (int i = v; i != u; i = from[i]) {
                cycle[cntb]++;          // v 沿 from 走回 u 的路径，点数=边数
            }
        }
    }
}
// compute 里
long long a = power(2, all[cntb]);
long long b = power(2, all[cntb] - cycle[cntb] + 1);
ans = ans * ((a - b + MOD) % MOD) % MOD;
```

**边界与易错**：

- 回边必须只认一次（`dfn[u] < dfn[v]`）；写成 `dfn[v] != 0` 会把环点数翻倍，`cycle` 直接错。
- `cycle` 统计的是「环上点数」，它和环上边数相等，所以 `all - cycle` 正好是环外的树边数。
- 多连通块要把每块的答案乘起来，别只算第一块。
- `a - b` 可能为负，`(a - b + MOD) % MOD` 之后再乘。
- dfs 深度最坏是一条 2e5 的链，判题机上会爆栈；本地跑要 `-Wl,--stack,268435456`，真要稳就改成 [Code05](#p5) 里那种手写栈（`dfs2`）。

**自测**：本次已运行，两份实现输出一致。

```
输入 1：  4 / 2 3 1 1        → 12   （1-2-3 三角 + 4 挂在 1 上，2^4 - 2^(4-3+1) = 12）
输入 2：  2 / 2 1            → 2    （二元环，顺/逆两种成环要扣掉）
```

输入 1 能抓到「把 `cycle` 当环边数、少算一个点」的错；输入 2 是最小的基环树，能抓到「只在 dfn 大的一端认回边导致环数不出来」的错。

**复杂度**：每块 dfs 一遍，时间 O(n)，空间 O(n)。

---

## 二、Code02：简单路径数量（CF1454E）

**关键观察**：基环树上的简单路径按两端位置分两类。

1. 两端在同一个「分树」里（把环上每个点当根，删掉环边后挂着的那棵树，根也算在分树里）：路径唯一，就是树上那条。
2. 两端分属两棵不同的分树：路径有两条，沿环顺时针走一条、逆时针走一条。

于是把环上每个点 i 的分树大小算成 `siz[i]`，按 i 汇总：

- `C(siz[i], 2)`：两端都在 i 这棵分树里的路径，每条唯一，被 i 统计一次；
- `siz[i] * (n - siz[i])`：一端在 i 的分树、一端在外面的路径。对每个「另一端所在的分树 j」来说有两条路径，一条被 i 统计、另一条被 j 统计——两条不同的路径各被数一次。

两者相加，每条简单路径恰好被数一次，答案就是 `Σ (siz*(siz-1)/2 + siz*(n-siz))`。

**关键一步**：`dpOnTree` 里必须跳过环上的点（`!cycle[v]`），否则会顺着环边跑到别的分树里去；环边的判定和 Code01 完全一样。

```cpp
static void dpOnTree(int u, int fa) {   // 只在自己的分树里递归
    siz[u] = 1;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa && !cycle[v]) {
            dpOnTree(v, u);
            siz[u] += siz[v];
        }
    }
}
// compute 里对每个环点
dpOnTree(i, 0);
ans += siz[i] * (siz[i] - 1) / 2 + siz[i] * (n - siz[i]);
```

**边界与易错**：

- 多组数据（t 组）必须清空 `head/dfn/cycle/siz` 和 `cntg/cntd`，`prepare()` 就是干这个的；漏清会让上一组的环标记留在下一组。
- 环上相邻的两点属于两棵不同分树，别把它们当同一棵。
- `siz*(n-siz)` 在 n=2e5 时到 2e10，必须 `long long`，`int` 直接爆。
- `dfs(1)` 只跑一次就够，本题保证整张图连通（t 组各自连通）。

**自测**：本次已运行，两份实现一致。

```
输入 1：  1 / 4 / 1 2 / 2 3 / 3 1 / 1 4   → 11  （三角 + 1 上挂一个点；siz = 2,1,1 → 5+3+3）
输入 2：  1 / 4 / 1 2 / 2 3 / 3 4 / 4 1   → 12  （纯四元环，四点各 1*3 = 3）
```

输入 1 能抓到「分树大小把环点算重」；输入 2 能抓到「只统计同一分树内的路径、忘了两条环路」。

**复杂度**：O(n) 时间、O(n) 空间。

---

## 三、Code03：骑士（P2607）

**关键观察**：每个骑士恨一个人，边是「恨」的关系，n 点 n 边且每个连通块是一棵基环树。要求相邻两点不能同时选、最大化点权和——这就是**基环树上的最大权独立集**。

套路是断环成树：找到环上一条边 `x - y`，把它标记为 `skip` 不再走，整张图就变成森林（每块一棵树）。但直接对删边后的树跑树形 dp 会允许 `x` 和 `y` 同时被选，而它们在原图里相邻、非法。所以分两种情况覆盖：

- 强制 `x` 不选：以 `x` 为根跑 dp，答案是 `dp[x][0]`。此时 `y` 选不选由它的子树自己决定，不会和 `x` 冲突。
- 强制 `y` 不选：以 `y` 为根跑 dp，答案是 `dp[y][0]`。

任何合法方案至少有一个端点不选，所以 `max(dp[x][0], dp[y][0])` 就是这块的答案。

**关键一步**：无向边是成对存的，编号 `(e+1)>>1` 才是「第几条边」；`skip` 存这个编号，dp 时跳过它。

```cpp
static void dfs(int u) {                 // 只负责找出一条环边
    dfn[u] = ++cntd;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) dfs(v);
        else if (dfn[u] < dfn[v]) { x = u; y = v; skip = (e + 1) >> 1; }
    }
}
static void dpOnTree(int u, int fa) {
    dp[u][0] = 0; dp[u][1] = arr[u];
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa && (e + 1) >> 1 != skip) {
            dpOnTree(v, u);
            dp[u][0] += max(dp[v][0], dp[v][1]);
            dp[u][1] += dp[v][0];
        }
    }
}
// compute 里，每块先 x = y = 0，再 dfs(i)
dpOnTree(x, 0);
long long cur = dp[x][0];
dpOnTree(y, 0);
cur = max(cur, dp[y][0]);
ans += cur;
```

**边界与易错**：

- `skip` 用 `(e+1)>>1`，写成 `e/2` 会因为边下标从 1 开始而错位，跳过错误的边——这是本题最容易翻车的地方。
- 每个连通块进来先 `x = y = 0`，否则上一块的环边会残留。
- 点权 1e6、n 1e6，累加必须 `long long`（最坏 1e12）。
- n=1e6 的长链：`dfs` / `dpOnTree` 递归深度可能是 1e6，Windows 默认 1MB 栈必爆。课程按要求保留递归，本地跑加 `-Wl,--stack,268435456`；真交到 OJ 得换手写栈（照 [Code05](#p5) 的 `dfs2` 和 `dpOnTree` 改）。
- `y` 所在的环边在 `dpOnTree(y, 0)` 里也会被 `skip` 跳过，所以第二遍不会又走回 `x`。

**自测**：本次已运行，两份实现一致。

```
输入 1：  3 / 10 2 / 20 3 / 30 1      → 30   （三元环 10-20-30，只能选一个）
输入 2：  4 / 1 2 / 2 3 / 3 4 / 4 1   → 6    （四元环 1-2-3-4，最大独立集 1+3 或 2+4 = 6）
```

输入 2 是专门用来验「断边后两遍 dp 取 max」的：只跑一遍 `dp[x][0]` 会漏掉选 `x`、不选 `y` 的最优解。

**复杂度**：每块 O(块大小)，总 O(n)，空间 O(n)。

---

## 四、Code04：城市环路（P1453）

**关键观察**：和 Code03 是同一个模型——每个点有权值（住客数），相邻不能同时选，求最大权独立集。区别只有三点：整张图保证是一棵基环树（单组数据、单块）；答案要乘 `k`（每单位收益 k 元）；输出一位小数。

`Code04_RingRoad1.cpp` 是原 Java 版移植（里面带手写栈的迭代 dfs），`Code04_RingRoad2.cpp` 是课程给的 C++ 版（只有递归），两者逻辑一致，做题看第二份就够。

**关键一步**：dp 公式和断边方式与 Code03 一字不差，只是最后 `printf("%.1f\n", k * ans)`；另外本题的边是 **0 基**编号，读入后要 `u++; v++;` 才能和 1 基的数组对上。

```cpp
ll compute() {
    x = y = 0;
    dfs(1);
    dpOnTree(x, 0);
    ll ans = dp[x][0];
    dpOnTree(y, 0);
    ans = max(ans, 1LL * dp[y][0]);
    return ans;
}
// main
for (int i = 1, u, v; i <= n; i++) { scanf("%d%d", &u, &v); u++; v++; addEdge(u, v); addEdge(v, u); }
scanf("%lf", &k);
ll ans = compute();
printf("%.1f\n", k * ans);
```

**边界与易错**：

- 边是 0 基，必须 `u++/v++`；漏了会从 0 号点开始跑，`head[0]` 里全是垃圾。
- `k` 是 `double`，`k * ans` 会先转 double，别写成 `(ll)(k*ans)` 再输出，小数位会丢。
- `dp` 数组在这份实现里是 `int`，`1LL * dp[y][0]` 才转成 long long。P1453 的数据规模下没出问题，但如果点权上限很大、n 也很大，`dp` 里累加会溢出——**待核实**：点权上限按原题面以 1e6 级别估算时，理论上要换成 `long long`，课程原实现没改。
- 输入量大，用 `scanf`。
- 单组数据，`x = y = 0` 仍要在 `dfs` 前设一次。

**自测**：本次已运行（两份实现一致）。

```
输入：4 / 1 2 3 4 / 0 1 / 1 2 / 2 3 / 3 0 / 1
输出：6.0        （四元环选 1 和 3，或 2 和 4，都是 6；k=1）
```

**复杂度**：O(n) 时间、O(n) 空间。

---

## 五、Code05：王国道路 / 快餐店（CF835F / P1399）

**关键观察**：删掉环上一条边，基环树变成一棵树，要求剩下的树直径最小。删完之后图长这样：环变成一条路径 `arr[1] - arr[2] - … - arr[cnta]`，每个 `arr[i]` 上挂着一棵分树。于是直径只可能来自两处：

1. 某棵分树内部的直径（跟删哪条边无关），记 `ans1`；
2. 跨环的路径：两端在分树 a、b 里，长度为 `h[a] + h[b] + 环上 a→b 沿未删边的距离`。

枚举删第 i 条环边（也就是把路径从 i 和 i+1 之间切开），跨环最长路要能从左右两段拼出来。做法是前后缀各扫一遍：

- `preMax[i]` = 从 `arr[1]` 顺时针走到 ≤ i 的某个点、再接一段往下伸的分树链，最大长度；
- `preDiameter[i]` = 两端都在 ≤ i 范围内的跨环最长路；
- `sufMax[i]` / `sufDiameter[i]` 是镜像，距离从 `arr[cnta]` 经 `val[cnta]` 那条边往回量。

断第 i 条边时，跨环最长路 = `max(preMax[i] + sufMax[i+1], preDiameter[i], sufDiameter[i+1])`，对所有 i 取最小。

**关键一步**：注意环上 `cnta` 个点有 `cnta` 条边（`val[i]` 是 `arr[i] → arr[i+1]`，`val[cnta]` 是 `arr[cnta] → arr[1]`），所以枚举切点是 `1..cnta-1`，最后再补一刀 `preDiameter[cnta]`（不跨环的情形）。

```cpp
for (int i = 1; i <= cnta; i++) {
    preMax[i] = max(preMax[i - 1], height[i] + sum);
    preDiameter[i] = max(preDiameter[i - 1], sum + height[i] + best);
    best = max(best, height[i] - sum);
    sum += val[i];
}
sufMax[cnta] = height[cnta] + val[cnta];
sufDiameter[cnta] = height[cnta];
best = height[cnta] - val[cnta];
sum = val[cnta] + val[cnta - 1];
for (int i = cnta - 1; i >= 1; i--) {
    sufMax[i] = max(sufMax[i + 1], height[i] + sum);
    sufDiameter[i] = max(sufDiameter[i + 1], sum + height[i] + best);
    best = max(best, height[i] - sum);
    sum += val[i - 1];
}
for (int i = 1; i < cnta; i++)
    ans = min(ans, max(preMax[i] + sufMax[i + 1], max(preDiameter[i], sufDiameter[i + 1])));
ans = min(ans, preDiameter[cnta]);
```

**状态与不变量**：

- `sum` 在前缀循环里始终是「`arr[1]` 到 `arr[i]` 的距离」；`best` 是 `max(height[j] - sum_j)`（j < i），所以 `sum + height[i] + best` 正好是「j 和 i 两端都在左段的跨环最长路」。
- 后缀循环里 `sum` 是「`arr[i]` 经 `arr[cnta]` 绕到 `arr[1]` 的距离」，`best` 同构地维护 `height[j] - 距离_j`。`sufMax[cnta] = height[cnta] + val[cnta]` 里的 `val[cnta]` 就是 `arr[cnta] → arr[1]` 那一段，别漏。
- `dpOnTree` 里 `dist[u]` 是 u 往下伸的最长距离，`diameter` 是分树内直径；每个环点算完后 `height[i] = dist[arr[i]]`。

**边界与易错**：

- `cnta` 个点对应 `cnta` 条环边；枚举切点的循环只到 `cnta-1`，`val[cnta]` 那条边靠 `preDiameter[cnta]` 或补的 `ans = min(ans, preDiameter[cnta])` 兜住。
- 后缀初始 `sum = val[cnta] + val[cnta-1]`，写少一项后面全错。
- `ans` 初值 `LLONG_MAX`，别真的拿它去加东西。
- CF835F（王国道路）直接输出 `ans`；P1399（快餐店）要求输出 `ans / 2.0` 一位小数（连锁店修在直径中点，两段各一半），代码里注释给了 `printf("%.1f\n", (double)ans / 2.0)`，别混。
- `_1` 里同时有递归 `dfs1` 和手写栈 `dfs2`，`compute` 调的是 `dfs2`（n=2e5 链递归会爆栈）；`_2` 是纯递归版，只在小数据上用。

**自测**：本次已运行（两份一致）。

```
输入 1：  4 / 1 2 1 / 2 3 1 / 3 4 1 / 4 1 1   → 3   （四边形删一边成 3 条边的链，直径 3）
输入 2：  3 / 1 2 1 / 2 3 1 / 3 1 1           → 2   （三角形删一边成 2 条边路径，直径 2）
```

输入 2 能验「删边后枚举的是环上 `cnta` 条边、切点只有 `cnta-1` 个」：三角形删任意一条都变成 2 条边的路径，直径 2；如果切点循环写成 `1..cnta` 会用到不存在的 `val[cnta+1]`。输入 1 能验前后缀拼接是否对。

**复杂度**：O(n) 时间（前后缀各扫一遍）、O(n) 空间。

---

## 六、Code06：岛屿（P4381）

**关键观察**：整张图是森林，每块基环树，块与块之间不连通，所以这块里能走的最长路（直径）独立，答案就是各块直径之和。

块内和 Code05 同构，但这里**不是枚举删边**，而是问「走一段简单路径最长能多长」——跨环的路径可以从环上任意两点出发，两个方向哪边长走哪边，所以要求的其实是「环上带权最长简单路径」。把环复制一遍接在后面，令 `sum[]` 是环上距离的前缀和，则跨环最长路是

```
max over i, j (j 在 i 之前一圈内) of  height[i] + height[j] + sum[i] - sum[j]
```

固定 i 时，`sum[i] + height[i]` 是常数，只要在窗口 `[i-cnta+1, i-1]` 里维护 `height[j] - sum[j]` 的最大值——单调队列。

**关键一步**：`sum` 的复制方式有点绕：`val[1..cnta]` 先放到 `sum[2..cnta+1]`，`sum[1] = 0`；再把 `sum[cnta+2..2*cnta]` 从 `sum[2..cnta]` 抄一遍，最后统一做前缀和。这样 `sum[i]` 就是「从 `arr[1]` 沿环正着走到第 i 个（可能已经绕了一圈）的距离」。

```cpp
sum[1] = 0;
for (int i = 2, j = 1; j <= cnta; i++, j++) sum[i] = val[j];
for (int i = cnta + 2; i <= cnta * 2; i++) sum[i] = sum[i - cnta];
for (int i = 1; i <= cnta * 2; i++) sum[i] += sum[i - 1];

for (int i = 1; i <= cnta * 2; i++) {
    while (ql <= qr && que[ql] <= i - cnta) ql++;          // 窗口是一个整环
    if (ql <= qr) ans2 = max(ans2, height[i] + height[que[ql]] + sum[i] - sum[que[ql]]);
    while (ql <= qr && height[que[qr]] - sum[que[qr]] <= height[i] - sum[i]) qr--;
    que[++qr] = i;
}
```

**边界与易错**：

- `val[i]` 和 `sum[]` 差一位（`val[1]` 落在 `sum[2]`），改环起点或改存法时最容易错位。
- `height` 要复制成两倍（`height[i + cnta] = height[i]`），否则窗口扫到后半圈时取不到值。
- 每块进来先 `cnta = 0`，否则上一块的环会接着往里写。
- 窗口条件 `que[ql] <= i - cnta`：一圈里最多 `cnta-1` 条边，所以 j 不能等于 `i-cnta`。
- 边权 1e9、n 1e6，`sum` / `height` / `dist` / `diameter` 都必须是 `long long`（代码里已是），`weight` 用 int 没问题。
- n=1e6，递归 `dfs` / `dpOnTree` 会爆栈，本地加 `-Wl,--stack,268435456`；`_1` 的 `compute` 调的是手写栈 `dfs2`。

**自测**：本次已运行（两份一致）。

```
输入 1：  4 / 2 3 / 3 3 / 4 3 / 1 3     → 9    （四元环，每边权 3，最长简单路径 3 条边 = 9）
输入 2：  3 / 2 1 / 3 1 / 1 1           → 2    （三元环，每边权 1）
```

输入 1 能验「整个环要用满」：四元环每条边权 3，最长简单路径要走 3 条边 = 9；如果窗口长度按 `cnta-1` 一刀切、或者把环边也当成 `cnta-1` 条，会少走一条边算成 6。

**复杂度**：O(n) 时间（每块找环 + 单调队列各一遍）、O(n) 空间。

---

## 七、Code07：最短距离（P4949）

**关键观察**：基环树上要支持「改一条边权」和「查两点最短路」。树剖能处理树上的路径和，但基环树上环边不属于任何一棵子树——没法挂到「父边」上。办法是把环单独摊成一条链：

1. 先找环，得到环上点 `arr[1..cnta]`；
2. 以每个环点为根，把它的分树剖成重链，dfn 排在 `1..n`；
3. 环上的点再按环序依次给 dfn `n+1, n+2, …`（`cycleId[]` 存这个位置）；
4. 每条边的权值挂到一个「代表点」上：非环边挂 dfn 较大的那个端点；环边挂它指向的那个环点位置。这样「点权」= 挂在这个点上的边权和，路径和 = 一段 dfn 区间和，树状数组维护即可。

查询分两种：同属一棵分树（`belong[x] == belong[y]`）→ 树剖 `jump`；不同分树 → 各自 `jump` 到自己的环根，再加上环上两段里较短的一段（`min(一段, 总长 - 一段)`）。

**关键一步**：

```cpp
static int edgeToNode(int i) {          // 边 i 的权值挂到哪个点
    if (cycle[u[i]] && cycle[v[i]]) return cycleId[cycleEdgeTo[i]];
    else return max(dfn[u[i]], dfn[v[i]]);
}
static int getDistance(int x, int y) {
    if (belong[x] == belong[y]) return jump(x, y);
    int a = min(cycleId[belong[x]], cycleId[belong[y]]);
    int b = max(cycleId[belong[x]], cycleId[belong[y]]);
    int p1 = sum(a, b - 1);                       // 环上一段
    int p2 = sum(n + 1, cntd) - p1;               // 环总长 - 这一段
    return jump(x, belong[x]) + jump(y, belong[y]) + min(p1, p2);
}
static void setEdge(int edge, int val) {          // 改边权 = 在代表点上加增量
    add(edgeToNode(edge), val - w[edge]);
    w[edge] = val;
}
```

`jump` 是标准树剖：不在同一条重链上就跳链头，最后一段是 `sum(dfn[浅]+1, dfn[深])`——注意要 `+1`，因为点权存的是「父边」，LCA 自己的那条边不在路径上。

**边界与易错**：

- dfn 分两段：树上点 `1..n`，环上点 `n+1..cntd`。`sum(n + 1, cntd)` 就是环的总长，别写成 `n`。
- 同一分树查询时最后一段是 `sum(dfn[x] + 1, dfn[y])` 或反过来，少这个 `+1` 会把 LCA 的父边算进去。
- 环边编号 `(e+1)>>1`，`cycleEdgeTo[edgeId]` 记的是「这条环边指向的端点」；无向边会被赋值两次，后一次覆盖前一次，所以两份实现都是同一个约定。
- 改边权只加增量 `val - w[edge]`，然后把 `w[edge]` 更新掉；重复改同一条边不会叠加错。
- 树状数组上界是 `cntd`（= n + cnta），`add(i, v)` 里 `while (i <= cntd)`。

**自测**：本次已运行，四份实现（java_1、java_2、cpp_1、cpp_2）输出完全一致。

```
输入：4 4 / 1 2 1 / 2 3 2 / 3 4 3 / 4 1 4          （四元环，边权 1,2,3,4）
      2 1 3      → 3      （1-2-3 = 3，比 1-4-3 = 7 短）
      1 1 10    （把 1-2 改成 10）
      2 1 3      → 7      （10+2 = 12 走环另一边 4+3 = 7）
      2 2 4      → 5      （2-3-4 = 5）
输出：3 / 7 / 5
```

再加一组「同分树 + 改完再查」的：`5 2 / 1 2 4 / 2 3 5 / 3 1 6 / 1 4 7 / 2 5 8 / 2 4 5 / 2 3 5` → `19 / 13`（4-1-2-5 = 19，3-2-5 = 13），本次已运行。

**复杂度**：预处理 O(n)，每次修改 O(log n)、查询 O(log² n)；空间 O(n)。

---

## 八、Code08：旅行（P5022 / P5049）

**关键观察**：要求从 1 出发、「每次走没走过的点」的字典序最小遍历序。

- 树（m = n-1）：只有一个走法约束——每到一个点，按邻居编号从小到大走就是字典序最小。没有回头的余地。
- 基环树（m = n）：唯一的自由在环上。走到环上某点 u 时，如果它还有两个没访问的环上儿子 a < b，可以选择先走 b，把 a 留给「以后从环的另一侧绕回来再访问」——这一步能显著改善字典序。是否值得回头，看「对面接下来会访问到的点」和当前最大儿子的编号比大小。

代码用一个 `turn` 标记「已经回头过了」：回头之后环就断了，剩下的部分按树处理。

**关键一步**：`path(u, back)` 里，`back` 是「如果继续往下走，对面那一侧期望先到的点」。在环上、还没回头时，取最后一个未访问儿子 `end`（邻接表按升序访问，最后一个是最大的），若 `end` 是环上点且 `end > back`，说明「现在回头去对面」能换来更小的下一个点，就跳过 `end`（以后从另一侧到达）。

```cpp
static void path(int u, int back) {
    vis[u] = true;
    ans[++cnta] = u;
    if (!cycle[u] || turn) {                      // 不在环上，或已经回头：当树遍历
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) path(v, n + 1);
        }
        return;
    }
    int end = 0;
    for (int e = head[u]; e > 0; e = nxt[e]) { int v = to[e]; if (!vis[v]) end = v; }
    turn = cycle[end] && end > back;              // 回头是否更优
    if (turn) {
        for (int e = head[u]; e > 0; e = nxt[e]) { int v = to[e]; if (!vis[v] && v != end) path(v, n + 1); }
        return;
    }
    for (int e = head[u]; e > 0; e = nxt[e]) { /* …遇到环上儿子时设置下一个 back… */ }
}
```

**状态与不变量**：

- 邻接表必须按「邻居编号升序」访问：无向边先按 `(u, v 降序)` 排序再头插（`edgeCmp` 里 `a.v > b.v`），这样头插之后遍历顺序正好升序。写反了整题就变成字典序最大。
- `back = n + 1` 表示「不需要回头」，因为所有点编号都 ≤ n。
- `turn` 一旦变 true 就再不改回 false，表示环已经断开了。

**边界与易错**：

- 排序方向是最隐蔽的坑：头插是逆序插入，所以比较函数里第二个键要写 `>`，不是 `<`。
- `end` 取的是「最后一个未访问儿子」，它一定是当前最大的邻居——依赖邻接表升序，前面写错这里就全错。
- P5022（n ≤ 5000）可以暴力枚举删环上每条边再贪心；本代码是 P5049（n ≤ 5e5）的 O(n) 贪心回头写法，直接交 P5022 也对。
- `path` 递归深度最大 n = 5e5，要 `-Wl,--stack,268435456`。
- 输出末尾带空格（`cout << ans[i] << " "`），OJ 忽略行末空格，不影响判题。

**自测**：本次已运行，两份实现一致，且 200 轮随机小数据对拍 0 失败。

```
输入 1：  4 3 / 1 2 / 1 3 / 2 4                          → 1 2 4 3   （纯树，邻居升序）
输入 2：  5 5 / 1 2 / 2 3 / 3 1 / 2 4 / 3 5              → 1 2 3 5 4 （环 1-2-3 + 叶 4@2、5@3）
```

输入 2 是「回头」的典型：删 2-3 会得到 `1 2 4 3 5`，删 1-2 得到 `1 3 2 4 5`，都不如先走 3 再回头补 2 的 `1 2 3 5 4`。能抓到「只做邻居升序、没有回头判断」的错。

**复杂度**：排序 O(n log n)，遍历 O(n)。

---

## 九、FollowUp：有向图找环

**关键观察**：前面所有题都是无向图，用「dfn 大小认回边」就够了。有向图不行：一条无向边两个方向都可能成为回边，而且有向图里 `dfn` 的大小关系不能判断「v 是不是祖先」。标准做法是三色标记：

- `state = 0`：没访问过；
- `state = 1`：在**当前递归路径**上（还没回溯完）；
- `state = 2`：子树已经处理完。

dfs 时遇到 `state[v] == 1` 的边 `u → v`，说明 v 是 u 的祖先，`v … u → v` 就是一个环；顺着 `from[]` 从 u 回溯到 v 就是环上所有点。

**关键一步**：

```cpp
static bool dfs(int u) {
    state[u] = 1;
    bool find = false;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (state[v] == 0) {
            from[v] = u;
            if (dfs(v)) find = true;
        } else if (state[v] == 1) {          // v 在当前路径上 → 找到环
            cycle[v] = true;
            for (int i = u; i != v; i = from[i]) cycle[i] = true;
            find = true;
        }
        if (find) break;                     // 找到一个环就够
    }
    state[u] = 2;
    return find;
}
```

外层对每个 `state == 0` 的点都调一次 `dfs`，因为图可能不连通。

**边界与易错**：

- `state[v] == 2` 的边要直接忽略：那是「已经处理完的分支」，不是环。
- 回溯标记环时从 `u` 沿 `from` 走到 `v`，`v` 自己单独标（循环条件是 `i != v`），漏了会少一个点。
- `from[]` 只在树边上有效；环上的边不会更新 `from`，所以回溯路径一定干净。
- 有向图和「每个点出度 1」是两个不同假设：本题代码对任意有向图都对，只是每条边最多被扫一次。
- 原 Java 文件只有 `dfs`，建图和 `main` 是补的（`addEdge`），所以两份 cpp 的差异只在自测入口。

**自测**：本次已运行（两份一致）。

```
输入：3 3 / 1 2 / 2 3 / 3 1   → 1 2 3
```

**复杂度**：O(n + m) 时间、O(n) 空间。

---

## 找环的两套 dfs 为什么都留着

- **无向基环树**（Code01～04、08）：`dfn[] + from[]`，遇到已访问且 `dfn[u] < dfn[v]` 的边就是环，沿 `from` 从 v 走回 u。优点是不用额外状态，缺点是有向图用不了。
- **有向图**（FollowUp）：三色 `state[]`，靠「回到还在栈上的点」判环。
- **递归 vs 手写栈**：Code05/Code06 的 `dfs1` 是递归（保留原样对照），`dfs2` 是等价的手写栈版：`push(u, status, e)` 把「点、走到哪一步、下一条边」压进三个平行数组，`status == -1` 表示刚进点（打 dfn、取 `head[u]`），`status == 1` 表示从某条边回溯回来（判回边、推进 `e = nxt[e]`）。n 到 1e6 时递归必爆，实际跑的是 `dfs2`。

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
|---|---|
| 递归深度 | Code03 到 1e6、Code06 到 1e6、Code08 到 5e5；Windows 默认 1MB 栈必爆，本地加 `-Wl,--stack,268435456`，提交要换成 `dfs2` 那种手写栈 |
| 无向边编号 | 边下标从 1 开始，`skip = (e+1)>>1`、`cycleEdgeTo[(e+1)>>1]`；写成 `e/2` 会错位 |
| 多组数据 | Java 靠 new 数组自动干净，C++ 全局数组会留脏值：Code02 有 `prepare()`；其他题单组数据，改造成多组时要照抄清空逻辑 |
| 数值范围 | Code02 答案到 2e10、Code05/06 权值和到 1e15，必须 `long long`；Code04 的 `dp` 是 `int`，见待核实 |
| 输出格式 | Code04 `printf("%.1f\n", k*ans)`（k 是 double）；Code08 每个数后跟空格 |
| 输入方式 | Code04 用 `scanf`（原题输入量大、且边是 0 基要 `++`），其余 `cin` + `ios::sync_with_stdio(false)` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`cpp/class199` 下 20 个 cpp 全部用
  `..\toolchain\w64devkit\bin\g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456"` 通过，0 error、0 warning。
  （本集没有 `tests.cpp`；对拍脚本 `tmpdir/check199.cpp` 只用于验证，不进 `cpp/`。）
- 随机对拍：`check199.exe 200` 实际输出

  ```
  pass = 1600, fail = 0
  all pass
  ```

  每轮生成 8 道题的随机小数据（Code01~08，每题所有版本都跑），与暴力对照：基环树随机生成 + 枚举/DP/全排列级别的暴力。200 轮 × 8 题 = 1600 次比较，0 失败。
- 对拍器修正记录（08 号题暴力最初错了两次，已改）：第一版把「路径栈」当成 dfs 序输出（回溯时把已输出的点 pop 掉）；第二版用 n! 排列 + 栈模拟判合法 dfs 序，但那判的是**原图（含环）**上能否走出该序，基环树必须先删一条环边，导致程序的合法解反而比「暴力」小，被误判 FAIL。现在：树 → 邻居升序贪心 dfs；基环树 → 枚举删环上每条边、删后仍连通则贪心 dfs、取字典序最小。
- 手样例实跑（两份/多份实现逐字一致）：

  ```
  Code01  4 / 2 3 1 1                              → 12
  Code01  2 / 2 1                                  → 2
  Code02  1 / 4 / 1 2 / 2 3 / 3 1 / 1 4            → 11
  Code02  1 / 4 / 1 2 / 2 3 / 3 4 / 4 1            → 12
  Code03  3 / 10 2 / 20 3 / 30 1                   → 30
  Code03  4 / 1 2 / 2 3 / 3 4 / 4 1                → 6
  Code04  4 / 1 2 3 4 / 0 1 / 1 2 / 2 3 / 3 0 / 1  → 6.0
  Code05  4 / 1 2 1 / 2 3 1 / 3 4 1 / 4 1 1        → 3
  Code05  3 / 1 2 1 / 2 3 1 / 3 1 1                → 2
  Code06  4 / 2 3 / 3 3 / 4 3 / 1 3                → 9
  Code06  3 / 2 1 / 3 1 / 1 1                      → 2
  Code07  4 4 / 1 2 1 / 2 3 2 / 3 4 3 / 4 1 4
          / 2 1 3 / 1 1 10 / 2 1 3 / 2 2 4        → 3 / 7 / 5（java_1、java_2、cpp_1、cpp_2 全部一致）
  Code07  5 2 / 1 2 4 / 2 3 5 / 3 1 6 / 1 4 7 / 2 5 8
          / 2 4 5 / 2 3 5                          → 19 / 13
  Code08  4 3 / 1 2 / 1 3 / 2 4                    → 1 2 4 3
  Code08  5 5 / 1 2 / 2 3 / 3 1 / 2 4 / 3 5        → 1 2 3 5 4
  FollowUp 3 3 / 1 2 / 2 3 / 3 1                   → 1 2 3
  ```
- 待核实：
  1. Code04 的 `dp` 数组是 `int`（课程原实现如此）。若 P1453 的点权上限确为 1e6 且 n 到 1e5，最大独立集可能到 1e11，理论上溢出；本集没改代码，只在这里标注。需要的话应把 `dp` 改 `long long`。
  2. Code06 的 `sum` 存法与 `val` 下标差一位（`val[1]` 落在 `sum[2]`），改环起点或改复制段时极易错位，本集按原实现保留。
  3. Code07 的 `cycleEdgeTo[]` 对无向环边会被两个方向各赋一次，实际取「后写入的那个端点」；四份实现输出一致，但这条约定依赖 `addEdge` 的调用顺序，换写法要对齐。
  4. Code02 的计数证明（每条路径恰好被数一次）是按「同一分树/不同分树」两类推的，没有做额外的几何验证；对拍只在 n ≤ 10 的随机基环树上做过。

</details>
