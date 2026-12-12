# 210【挺难】费用流：建模与最小费用最大流

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集是「费用流建模」专题：九道题全是把题目的约束翻译成容量、把收益或花费翻译成费用，然后跑一遍最小费用最大流（Min-Cost Max-Flow）。真正难的不是模板，是**看见一道题就知道流量代表什么、容量卡住的是什么、费用从哪来**。

## 本节要点

- 费用流解决的是「在满足流量守恒与容量限制的前提下，让总费用最小」。建模三问：**流是什么、容量卡什么、费用给谁**。
- 本题集九道题覆盖了六类常见套路：
  1. **拆点限次**：一个点只能用一次 / 第一次有收益（方格取数、航空路线）。
  2. **01 分数规划 + 费用流**：二分答案 `x`，把 `a - x*b` 当费用，判最大贡献和是否 `>= 0`（新生舞会）。
  3. **平方代价差分**：第 k 次选同一条边，费用取增量 `2k-1`（近似排列）。
  4. **倒数第 k 个位置**：排队等待的总时间 = 每个任务的时间 × 它后面排了几个（修车）。
  5. **双排点（干净 / 脏）**：同一实体有两个状态，各排一份点（餐巾计划）。
  6. **必要流量等于常量**：最大流恰好为 `k`，把「选 k 条互不重叠的路线」变成 `k` 单位流（最长 k 可重区间集、通信）。
- **原始对偶（势能）**：费用有负数时不能直接 Dijkstra。先用一次 SPFA / 拓扑序求出初始势能 `h[]`，之后每条边的边权换成 `cost + h[u] - h[v]` 就恒 `>= 0`。每轮再把 `h[i] += dist[i]`。
- 数据量大（`m = 2*10^5`）时**禁止 SPFA**，必须利用「初始残量网络是 DAG」这一性质，用拓扑序 O(V+E) 求初始势能（收集、通信两题都是这么干的）。

## 费用流模板（九题共用，下面不再重复）

```cpp
// 链式前向星，cntg 从 1 开始，0 是"没有边"的哨兵；正反边成对，e ^ 1 互取
static bool spfa(int s) {          // 只用于第一轮：求初始势能，顺带判负环
    for (int i = 1; i <= n; i++) { h[i] = INF; update[i] = 0; enter[i] = false; }
    h[s] = 0; update[s] = 1; enter[s] = true; que.push(s);
    while (!que.empty()) {
        int u = que.front(); que.pop(); enter[u] = false;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e]; ll w = weight[e], c = cost[e];
            if (w > 0 && h[v] > h[u] + c) {          // 只走还有残余容量的边
                h[v] = h[u] + c;
                if (!enter[v]) { if (++update[v] > n) return true; que.push(v); enter[v] = true; }
            }
        }
    }
    return false;
}

static bool ssp(int s, int t) {    // 逐次增广，每次走当前费用最短的增广路
    if (spfa(s)) return true;      // 有负环，无意义
    maxflow = mincost = 0;
    dijkstra(s);
    while (flow[t] != -1) {        // flow[t] == -1 表示汇点不可达，结束
        maxflow += flow[t];
        for (int u = t; u != s; u = to[pre[u] ^ 1]) {     // 沿前驱边回退，改流量
            weight[pre[u]] -= flow[t];
            weight[pre[u] ^ 1] += flow[t];
            mincost += flow[t] * cost[pre[u]];
        }
        for (int i = 1; i <= n; i++) if (dist[i] != INF) h[i] += dist[i];   // 更新势能
        dijkstra(s);
    }
    return false;
}
```

`dijkstra` 里唯一的改动是松弛用的边权：`ll c = cost[e] + h[u] - h[v];`，其余和普通堆优化 Dijkstra 一样。

## 文件索引

| 题目 | 平台 / 题号 | java 转写版 | 原 C++ 版 | 输入输出 |
| --- | --- | --- | --- | --- |
| 方格取数加强版 | 洛谷 P2045 | [Code01_GridNumberTaking1.cpp](../cpp/class210/Code01_GridNumberTaking1.cpp) | [Code01_GridNumberTaking2.cpp](../cpp/class210/Code01_GridNumberTaking2.cpp) | ACM：`n k` + `n×n` 矩阵 |
| 近似排列 | CF 863F | [Code02_AlmostPermutation1.cpp](../cpp/class210/Code02_AlmostPermutation1.cpp) | [Code02_AlmostPermutation2.cpp](../cpp/class210/Code02_AlmostPermutation2.cpp) | ACM：`n q` + `q` 条 `op l r v` |
| 修车 | 洛谷 P2053 | [Code03_RepairCar1.cpp](../cpp/class210/Code03_RepairCar1.cpp) | [Code03_RepairCar2.cpp](../cpp/class210/Code03_RepairCar2.cpp) | ACM：`a b` + `b×a` 时间矩阵 |
| 航空路线 | 洛谷 P2770 | [Code04_AirRoute1.cpp](../cpp/class210/Code04_AirRoute1.cpp) | [Code04_AirRoute2.cpp](../cpp/class210/Code04_AirRoute2.cpp) | ACM：`c f` + `c` 个城市名 + `f` 条航线 |
| 餐巾计划 | 洛谷 P1251 | [Code05_NapkinPlan1.cpp](../cpp/class210/Code05_NapkinPlan1.cpp) | [Code05_NapkinPlan2.cpp](../cpp/class210/Code05_NapkinPlan2.cpp) | ACM：`N` / `need[]` / 买价 快洗天数 快洗价 慢洗天数 慢洗价 |
| 最长 k 可重区间集 | 洛谷 P3358 | [Code06_ChooseIntervals1.cpp](../cpp/class210/Code06_ChooseIntervals1.cpp) | [Code06_ChooseIntervals2.cpp](../cpp/class210/Code06_ChooseIntervals2.cpp) | ACM：`a k` + `a` 行 `l r` |
| 新生舞会 | 洛谷 P3705 | [Code07_Prom1.cpp](../cpp/class210/Code07_Prom1.cpp) | [Code07_Prom2.cpp](../cpp/class210/Code07_Prom2.cpp) | ACM：`k` + `a` 矩阵 + `b` 矩阵，输出 6 位小数 |
| 收集 | AtCoder ABC214 H | [Code08_Collecting1.cpp](../cpp/class210/Code08_Collecting1.cpp) | [Code08_Collecting2.cpp](../cpp/class210/Code08_Collecting2.cpp) | ACM：`n m k` + `m` 条 `a b` + `arr[]` |
| 通信 | 洛谷 P5331 | [Code09_Communication1.cpp](../cpp/class210/Code09_Communication1.cpp) | [Code09_Communication2.cpp](../cpp/class210/Code09_Communication2.cpp) | ACM：`k w` + `k` 个频段 |

> 每个题目都有两份：`Xxx1` 是我从 java 版逐行转写的（保留原 `struct` 里的类方法划分），`Xxx2` 是原课里自带的 C++ 版（原文件里被整段 `//` 注释掉了，我解注释并整理成合法 cpp）。两份逻辑完全一致，互为对照。

---

## 一、方格取数加强版（Code01）

**题意**：`n×n` 非负矩阵，从 `(1,1)` 到 `(n,n)` 走 `k` 次，每步只能向右或向下；同一个格子的收益只在**第一次**经过时获得，求最大总收益。`n ≤ 50`、`k ≤ 10`。

**核心思想**：把「走 `k` 次、格子收益只算一次」翻译成「从源点送 `k` 单位流到汇点，每单位流是一条路径，每条路径每步只能向右或向下」。格子拆成入点 `u` 和出点 `v`：`u → v` 建两条边，一条容量 1、费用 `-mat`（第一个经过的人拿走收益），一条容量 `k-1`、费用 0（后面的人白走）。出点向右、向下连下一格的入点，容量 `k`、费用 0。求最小费用，答案取相反数。

**关键代码**：

```cpp
int u = (i - 1) * side + j;     // 入点
int v = cells + u;              // 出点
int c = mat[i][j];
addEdge(u, v, 1, -c);   addEdge(v, u, 0, c);      // 只有第一次经过能拿收益
addEdge(u, v, k - 1, 0); addEdge(v, u, 0, 0);     // 剩下 k-1 次白走
if (j < side) { addEdge(v, u + 1, k, 0);    addEdge(u + 1, v, 0, 0); }
if (i < side) { addEdge(v, u + side, k, 0); addEdge(u + side, v, 0, 0); }
```

**复杂度**：点数 `2n²+2 ≤ 5002`，边数 `O(n²)`，流量 `≤ k = 10`，`O(k · E log V)`，远小于限制。

**易错点**：

- `k = 0` 时一次都不走，答案直接是 0，别去建图。
- 同一对 `(u,v)` 的两条边**都要建**，容量 `k-1` 那条不能省，否则第 2 次经过直接无路可走。
- 汇点是 `2*cells`，不是 `n`；这道题里 `n` 是边长。
- 费用取负求最小，最后 `ans = -mincost`。

---

## 二、近似排列（Code02）

**题意**：长度 `n` 的数组，每个元素是 `1..n` 的整数、可以重复；`q` 条限制，`op=1` 要求 `[l,r]` 每个数 `>= v`，`op=2` 要求 `<= v`。代价是各数字出现次数的平方和，求最小代价，无解输出 `-1`。

**核心思想**：先把每条位置 `i` 的取值收缩成区间 `[low[i], high[i]]`（初值 `[1,n]`，逐条限制收紧）。建二分图：源点 → 位置（容量 1，表示该位置必须放一个数），位置 → 它可取的数字（容量 1），数字 → 汇点。平方代价用**差分**处理：数字 `v` 出现 `x` 次，代价 `x²`，而 `x² - (x-1)² = 2x-1`，所以从数字点向汇点连 `n` 条容量 1、费用 `1,3,5,...` 的平行边，费用流自然挑最便宜的 `x` 条，加起来正好 `x²`。

**关键代码**：

```cpp
for (int i = 1; i <= len; i++) {
    addEdge(s, i, 1, 0); addEdge(i, s, 0, 0);            // 每个位置必须放一个数
    for (int v = low[i]; v <= high[i]; v++) {            // 只能放在合法区间内
        addEdge(i, len + v, 1, 0); addEdge(len + v, i, 0, 0);
    }
}
for (int v = 1; v <= len; v++)                            // 平方代价的差分边
    for (int k = 1, c = 1; k <= len; k++, c += 2) {
        addEdge(len + v, t, 1, c); addEdge(t, len + v, 0, -c);
    }
ssp(s, t);
cout << (maxflow == len ? mincost : -1) << '\n';
```

**复杂度**：点数 `2n+2 ≤ 102`，边数 `O(n²)`，流量 `n ≤ 50`，`O(n · E log V)`，非常宽裕。

**易错点**：

- 差分费用必须是 `1,3,5,...`，写成 `1,2,3` 就把代价算成三角数了。
- 无解判据是 `maxflow != len`，不是 `mincost == 0`。
- 区间被限制收到 `low > high` 时自然一条边都不建，程序会自己走出无解，不用特判。
- 数字点和位置点编号别搞混：位置 `1..n`，数字 `n+1..2n`。

---

## 三、修车（Code03）

**题意**：`a` 个技师同时开工、`b` 辆车，`mat[i][j]` 是 `j` 号技师修 `i` 号车的时间。求所有车主的**平均等待时间**最小值，保留两位小数。

**核心思想**：等待时间的总和不是简单的 `sum(mat)`，而是「每辆车修好时，排在它后面的车（含自己）都在等」。所以把每个技师拆成 `b` 个「倒数第 `k` 个修车位」，车 `i` 如果安排在技师 `j` 的倒数第 `k` 位，它对总等待时间的贡献就是 `mat[i][j] * k`。建图：源点 → 车（容量 1），车 → 每个修车位（容量 1，费用 `mat*k`），修车位 → 汇点（容量 1，费用 0）。求最小费用，再除以 `b`。

**关键代码**：

```cpp
for (int i = 1; i <= b; i++) {
    addEdge(s, i, 1, 0);
    for (int j = 1, time; j <= a; j++) {
        cin >> time;
        for (int k = 1; k <= b; k++) {                  // k = 倒数第 k 个修车位
            int u = j * b + k;                          // 技师 j 的第 k 个位置
            addEdge(i, u, 1, time * k);                 // 它让后面 k 辆车都在等
            addEdge(u, i, 0, -time * k);
        }
    }
}
for (int u = b + 1; u < s; u++) { addEdge(u, t, 1, 0); addEdge(t, u, 0, 0); }
ssp(s, t);
cout << fixed << setprecision(2) << (double) mincost / b << '\n';
```

**复杂度**：点数 `b + a*b + 2 ≤ 602`，边数 `O(a·b²) ≈ 3.2*10^4`，流量 `b ≤ 60`。

**易错点**：

- 是车 → 位置，不是位置 → 车；反了费用就加错方向。
- 权重是 `k`（倒数第几个）而不是「第几个」，从后往前数才对。
- 位置节点的编号是 `j*b + k`，`k` 从 1 到 `b`，注意别和 `j` 的区间重叠（`j` 从 1 开始，所以 `j*b+k` 恒 `> b`）。
- 答案要除以 `b`（车数），不是 `a`（技师数）。

---

## 四、航空路线（Code04）

**题意**：`c` 个城市从西到东排列。去程只能向东飞到最东城市，返程只能向西飞回最西城市；除最西城市外每城最多访问一次。求最多经过多少城市并输出路线，无解输出 `No Solution!`。

**核心思想**：一次往返 = 从 1 号城市到 `c` 号城市的**两条不相交路径**（把返程倒过来看，也是一条从西到东的路径）。城市拆点，入点 → 出点容量 1（只准过一次），但起点和终点要过两次，容量给 2。航线 `u → v`（只保留西向东）从 `u` 的出点连到 `v` 的入点，容量 1、费用 `-1`（经过一个城市记 1）。跑流量 2 的最小费用流：`maxflow != 2` 即无解，`-mincost` 就是最多城市数。最后沿「用了的边」把两条路线抠出来，第二条逆序接到第一条后面。

**关键代码**：

```cpp
for (int i = 1; i <= cities; i++) {
    cin >> name[i]; id[name[i]] = i;
    if (i == 1 || i == cities) { addEdge(i, cities + i, 2, 0); }   // 起终点过两次
    else                       { addEdge(i, cities + i, 1, 0); }   // 中间城市只准一次
    addEdge(cities + i, i, 0, 0);
}
// 航线只保留西 -> 东；起终点之间的直达航线容量 2（去程返程各一次）
u = min(a, b); v = max(a, b);
addEdge(u + cities, v, 2, -1);
ssp(1, cities << 1);
if (maxflow != 2) cout << "No Solution!" << '\n';
```

**复杂度**：点数 `2c+2 < 202`，边数 `O(c+f)`，流量恒为 2，基本是两次 Dijkstra。

**易错点**：

- 起终点拆点边容量必须是 2，否则去程返程各用一次后就断了。
- `getRoute` 找边时判据是 `cost[e] == -1 && weight[e ^ 1] > 0`：既要是航线边，又要还有反向残余容量（说明这条边被流过）。
- 多解输出任意一种即可，别去和某个"标准答案"比字符串。
- 输出的城市序列首尾都是起点城市，长度是 `城市数 + 1`。

---

## 五、餐巾计划（Code05）

**题意**：连续营业 `N` 天，第 `i` 天需要 `need[i]` 条干净餐巾；每天可买新的（`buyCost`）；用完变脏，可以留到以后，也可以快洗（`fastDays` 天后可用，`fastCost`）或慢洗（`slowDays` 天后可用，`slowCost`）。求满足所有需求的最小总花费。

**核心思想**：一天有两种状态，所以**双排点**：`clean(i)` 是第 `i` 天干净餐巾的拿取点，`dirty(i)` 是脏餐巾的处理点。四条边：① 源点 → `clean(i)` 容量 `need[i]` 费用 `buyCost`（买）；② `clean(i)` → 汇点 容量 `need[i]` 费用 0（当天要吃下这么多）；③ 源点 → `dirty(i)` 容量 `need[i]` 费用 0（当天产生这么多脏的）；④ `dirty(i)` → `dirty(i+1)`、`dirty(i)` → `clean(i+fastDays)`、`dirty(i)` → `clean(i+slowDays)`，后面两条容量无穷、费用是洗价。最大流必然把每天的需求都填满，此时 `mincost` 就是答案。

**关键代码**：

```cpp
int clean = i, dirty = i + openDays;
addEdge(s, clean, need[i], buyCost);   addEdge(clean, s, 0, -buyCost);   // 买
addEdge(s, dirty, need[i], 0);         addEdge(dirty, s, 0, 0);           // 产生脏的
addEdge(clean, t, need[i], 0);         addEdge(t, clean, 0, 0);           // 当天用掉
if (i < openDays) { addEdge(dirty, dirty + 1, INF, 0); addEdge(dirty + 1, dirty, 0, 0); }
if (i + fastDays <= openDays) { addEdge(dirty, i + fastDays, INF, fastCost); }
if (i + slowDays <= openDays) { addEdge(dirty, i + slowDays, INF, slowCost); }
```

**复杂度**：点数 `2N+2 ≤ 4002`，边数 `O(N)`，每次增广至少压满一条边，增广次数 `O(E)`。

**易错点**：

- 容量和费用都是 `long long`：`need` 到 `10^7`、天数 2000，总量级 `2*10^10`，`int` 直接爆。
- 三种去向（留脏 / 快洗 / 慢洗）都要建，「留到以后」这条链是能不能推迟洗的关键，漏了就只能当天洗。
- 洗的起点是 `dirty(i)`（当天的脏餐巾），不是 `clean(i)`。
- 最大流不用检查，因为它一定等于 `sum(need)`；直接输出 `mincost`。

---

## 六、最长 k 可重区间集（Code06）

**题意**：`a` 个开区间 `(l[i], r[i])`，选出若干个，使数轴上任意一点最多被 `k` 个选中区间覆盖（端点相接不算重叠），求选中区间长度之和的最大值。

**核心思想**：经典的「区间选 `k` 层」模型。把 `2a` 个端点离散化，编号 `1..cntv`；相邻端点之间连容量 `k`、费用 0 的链边（表示"这一层还能往后走"）。源点连 1 号端点、`cntv` 连汇点，容量都是 `k`。每个区间从左端点向右端点连一条容量 1、费用 `-(r-l)` 的边。这样 `k` 单位流最多覆盖每段 `k` 次，一个区间被选就贡献它的长度（取负求最小）。

**关键代码**：

```cpp
addEdge(s, 1, k, 0);            addEdge(cntv, t, k, 0);
for (int i = 1; i < cntv; i++) { addEdge(i, i + 1, k, 0); addEdge(i + 1, i, 0, 0); }
for (int i = 1; i <= a; i++) {
    int u = kth(l[i]), v = kth(r[i]);          // 离散化后二分找编号
    addEdge(u, v, 1, -(r[i] - l[i]));          // 选这个区间，赚一段长度
    addEdge(v, u, 0, r[i] - l[i]);
}
ssp(s, t);
cout << -mincost << '\n';
```

**复杂度**：点数 `≤ 1002`，边数 `O(a)`，流量 `k ≤ 3`。

**易错点**：

- 开区间：`[1,3]` 和 `[3,5]` 端点相接不算重叠，所以判断覆盖时用「段」而不是「点」。
- 离散化后一定要**去重**，否则同一个端点变成两个节点，链就断了。
- 区间边容量是 1（每个区间只能用一次），链边容量是 `k`（最多 `k` 层重叠）。
- 端点在下标 `1..cntv`，`sort` 的区间是 `sortv+1 .. sortv+cntv+1`（对照 java 的 `Arrays.sort(sortv,1,cntv+1)`）。

---

## 七、新生舞会（Code07）

**题意**：`k` 男 `k` 女配成 `k` 对，`a[i][j]` 是喜爱值、`b[i][j]` 是讨厌值；方案得分 = 喜爱值之和 / 讨厌值之和，求最大得分，四舍五入保留 6 位小数。

**核心思想**：01 分数规划。二分答案 `x`，问「是否存在配对使 `sum(a - x*b) >= 0`」。把每对男女生连边，费用 = `-(a[i][j] - x*b[i][j])`，容量 1；源点连男生、女生连汇点，容量 1。跑费用流拿到最大贡献和 `-mincost`，`>= 0` 就说明答案 `>= x`，往大二分；否则往小二分。60 次二分足够到 1e-18。

**关键代码**：

```cpp
static bool check(double x) {
    for (int i = 1; i <= n; i++) head[i] = 0;      // 清图重建
    cntg = 1;
    for (int i = 1; i <= k; i++) {                 // 男生 i，女生 k + i
        addEdge(s, i, 1, 0);          addEdge(k + i, t, 1, 0);
    }
    for (int i = 1; i <= k; i++)
        for (int j = 1; j <= k; j++) {
            double c = a[i][j] - x * b[i][j];      // 贡献值
            addEdge(i, k + j, 1, -c);              // 取负，求最大贡献和
            addEdge(k + j, i, 0, c);
        }
    ssp(s, t);
    return -mincost >= 0;
}
```

**复杂度**：每次 check 点数 `2k+2 ≤ 202`、边数 `O(k²) ≤ 2*10^4`、流量 `k`；总共 60 次，完全可以接受。

**易错点**：

- 费用是 `double`，势能 `h[]`、`dist[]` 全部要用 `double`，`INF` 也别用整型。
- 每次 check 都要清空 `head` 并重置 `cntg = 1`，否则上一次的边还在。
- 二分的判据是 `>= 0`，不要写 `> 0`（相等时 `l = x` 才能收敛到正确值）。
- 输出用 `fixed << setprecision(6)`，不要自己写 `printf("%.6lf")` 混着来。

---

## 八、收集（Code08）

**题意**：`n` 点 `m` 边有向图（无自环无重边），第 `i` 点有 `arr[i]` 件物品；`k` 个人依次从 1 号点出发沿边前进、可随时停下，点可反复访问，第一个到的人拿走全部物品。求最多收集多少。

**核心思想**：强连通分量里的物品，谁先到谁全拿，所以先 **tarjan 缩点**，点权变成 `sum[]`；缩完是 DAG。然后建费用流：分量拆成入点 `i` 和出点 `i+sccCnt`，两点之间两条边——容量 1、费用 `-sum[i]`（第一个人清空这个分量），容量 `k-1`、费用 0（后面的人白过）；出点连汇点容量 `k`（可以随时结束行程）；DAG 边从 `u+sccCnt` 到 `v`，容量 `k`、费用 0。源点连 1 号点所在分量，容量 `k`。

关键改动：**初始势能不用 SPFA**，因为初始残量网络是 DAG，按分量编号从大到小（就是拓扑序）直接递推：`h[out] = h[i] - sum[i]`，再沿容量 `>0` 的边取 `min`。这题 `SPFA` 会被数据卡死。

**关键代码**：

```cpp
static void init(int s) {                       // 用拓扑序求初始势能，替代 spfa
    for (int i = 1; i <= n; i++) h[i] = INF;
    h[s] = h[belong[1]] = 0;
    for (int i = sccCnt, out = i + sccCnt; i >= 1; i--, out--) {
        if (h[i] != INF) {
            h[out] = h[i] - sum[i];             // 收集物品那条边，费用 -sum[i]
            for (int e = head[out]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (weight[e] > 0) h[v] = min(h[v], h[out]);
            }
        }
    }
}
```

**复杂度**：tarjan `O(n+m)`；费用流点数 `2·SCC+2`、边数 `O(m+SCC)`、流量 `k ≤ 10`。

**易错点**：

- `SPFA` 必须换掉，`m = 2*10^5` 会被卡。改用拓扑序初始化势能。
- 缩点后**只有 `u != v` 的边才连**，分量内部的路已经被"点权"吸收了。
- `sum[]` 是 `long long`（`2*10^5 * 10^9` 会爆 `int`）。
- `tarjan` 是递归的，最坏是一条长链，递归深度 `O(n) = 2*10^5`；这里**保留递归不改成迭代**（改迭代要手写栈，容易出错），linux 提交没问题，本地 Windows 跑长链可能爆栈。

---

## 九、通信（Code09）

**题意**：`k` 个哨站从左到右，第 `i` 个频段 `arr[i]`。每个哨站二选一：① 直连控制中心，花费 `w`；② 连到左侧某个哨站 `j < i`，花费 `|arr[i]-arr[j]|`。控制中心可被任意多个哨站直连，但每个哨站最多接受一个右侧哨站的直连。求最小总花费。

**核心思想**：每个哨站必须"选一次连接方式"，所以源点 → 哨站 `i` 容量 1、费用 0，最大流恰好为 `k`。选择 ①：`i → 汇点` 容量 1、费用 `w`。选择 ②：`i → j+k`（`j+k` 是"被连"事件点，容量 1 到汇点，保证每个哨站只被连一次），费用 `|arr[i]-arr[j]|`。难点是 ② 的边数 `O(k²)` 太大，用 **CDQ 分治 + 虚点** 优化到 `O(k log k)`：分治合并时按频段把左半边排好序，扫出一个"阶梯"，相邻虚点之间连费用差值的边，右半边只连到当前阶梯的顶点，路径代价正好等于频段差。

**关键代码**：

```cpp
static void merge(int l, int mid, int r) {
    ll preVal = 0; int preNode = ++n;                  // 阶梯顶端虚点
    for (int p1 = l, p2 = mid + 1; p2 <= r; p2++) {
        while (p1 <= mid && arr[idx[p1]] <= arr[idx[p2]]) {     // 左侧从左往右滑
            ll curVal = arr[idx[p1]]; int curNode = ++n;
            ll c = curVal - preVal;                     // 只付"增量"，累加就是差值
            addEdge(curNode, preNode, INF, c);  addEdge(preNode, curNode, 0, -c);
            addEdge(curNode, idx[p1] + k, INF, 0);      // 落到"被连"事件点
            preVal = curVal; preNode = curNode; p1++;
        }
        if (p1 > l) {                                   // 右侧接当前阶梯顶
            ll c = arr[idx[p2]] - preVal;
            addEdge(idx[p2], preNode, INF, c); addEdge(preNode, idx[p2], 0, -c);
        }
    }
    // 再对称做一遍：左侧频段 > 右侧频段，从右往左滑
}
```

**复杂度**：虚点 `O(k log k)`，边数 `O(k log k)`，点数上限 `2k + 2k log k + 2 ≈ 2*10^4`（对应 `MAXN = 20001`），流量 `k ≤ 1000`。

**易错点**：

- 必须做**两遍**：左侧频段 `<=` 右侧、左侧频段 `>` 右侧，合并起来才能覆盖 `|arr[i]-arr[j]|` 的所有情况。
- 虚点是动态 `++n` 增长的，`MAXN` 要按 `2k + 2k log k` 算够，`k = 1000` 时留 20000 刚好。
- 阶梯边的费用是**相邻两档的差值**，不是绝对频段值，这样路径累加才等于 `|差值|`。
- 虚点边的费用可正可负，所以必须靠势能，`h[]` 用 `long long`。

---

## C++ 移植要点

1. **`long` → `long long`**。Windows 的 MinGW-w64 上 `long` 只有 32 位，java 的 `long` 是 64 位。java 里的 `1L << 60` 必须写 `1LL << 60`，否则直接溢出成负数。涉及 Code05 / 07 / 08 / 09。
2. **堆**：java 的 `PriorityQueue<int[]>` / `PriorityQueue<long[]>` 按 `a[0]` 比较，C++ 用 `priority_queue<pair<dist, 点>, vector<...>, greater<...>>` 就是小根堆（先比第一关键字，正好对齐）。`heap.clear()` 换成 `heap = decltype(heap)();`。
3. **队列**：`LinkedList` 当队列用 → `std::queue<int>`；`que.clear()` 换成 `que = queue<int>();`（重新赋值比一个个 `pop` 干净）。
4. **`Arrays.fill(arr, 1, n + 1, v)`** 没有直接对应，写成 `for (int i = 1; i <= n; i++) arr[i] = v;`。注意右端是开区间，转换时别多填一个。
5. **`Arrays.sort(a, 1, cnt+1)`** → `sort(a + 1, a + cnt + 1)`，同样是左闭右开。
6. **`HashMap<String,Integer>`** → `unordered_map<string,int>`（Code04 的城市名映射），`id.get(x)` → `id[x]`。
7. **手写 `FastReader` 不需要了**：`ios::sync_with_stdio(false); cin.tie(nullptr);` 之后 `cin` 的速度已经够用，本题集九题全部换成 `cin`。
8. **类方法照留**：java 的 `public class Xxx` 和它的一堆 `public static` 方法，转成 `struct Xxx { static ... };`，成员用 `inline static`（C++17 起可以在类内初始化静态成员），`main` 里 `using C = Xxx;` 之后照原样调 `C::ssp(...)`。
9. **大数组一律静态**：`MAXN = 5*10^5`、边数 `2*10^6` 这种，全部放 `inline static`（静态存储区），绝不放在 `main` 或函数里，否则栈直接爆（Windows 默认栈只有 1~8 MB）。
10. **原 `Xxx2.java` 的处理**：这些文件里的 C++ 代码被整段 `//` 注释掉了，我按行去掉前导 `//` 解注释、整理缩进，写成同名 `Xxx2.cpp`，并把文件头的说明改成合法的 C++ 注释横幅。

## 正确性验证

测试脚本 `tests.py` 与 cpp 文件同目录，直接 `python tests.py` 跑，**68 项全部通过**（两份实现各跑一遍）：

- **Code01**：6 组数据，其中 `k = 1` 与「网格最大路径和」的独立实现对齐；`k = 2` 用「枚举全部单调路径、两两组合取格子并集」的暴力对齐；另含 `k = 0`、`1×1` 边界。
- **Code02**：5 组，`n ≤ 4` 时**枚举所有 `n^n` 个数组**，逐条校验限制并算平方代价，与费用流结果比对（含无解必须输出 `-1` 的两组）。
- **Code03**：3 组，`a ≤ 3, b ≤ 3` 时**枚举「车 → 技师」分配 × 每技师内部顺序**，按 `时间 × 后面还有几辆` 直接算总等待时间，与费用流结果比对。
- **Code04**：用校验器而不是死字符串——检查首尾同为起点、中间城市不重复、相邻两城有航线、路线先单调向东再单调向西；另测 2 城、最东城市不可达（`No Solution!`）。多解允许任意一种，所以不能硬比字符串。
- **Code05**：洛谷 P1251 的官方样例 `3 / 1 7 5 / 11 2 2 3 1` → `134`（手工核算过：买 1 + 买 7 + 快洗 1 条 2 + 买 4 = 134）；另一组「只营业 1 天，必须全买」的构造数据。
- **Code06**：6 组随机数据（`a ≤ 7, k ≤ 3`），用**枚举所有子集 + 按"段"判覆盖**的暴力对齐，端点相接不算重叠。
- **Code07**：`k = 1` 时答案就是 `a/b`（`5/3 = 1.666667`）；`k = 2` 时两种配对的比值手工算出来取最大（`7/5`）。
- **Code08**：链 `1→2→3`（`k = 2` 拿 6）、分叉 `1→2` 与 `1→3`（两人分走两支拿 10），都手工推导过。
- **Code09**：5 组（`k ≤ 5`），用**枚举每个哨站"连中心 / 连左侧某个哨站"的全部组合**、并检查"每个哨站最多被连一次"的暴力对齐。

编译：18 个文件全部 `g++ -std=c++17 -Wall -O2` 通过，**0 warning 0 error**。

## 本集小结

费用流的题，写模板是十分钟的事，剩下的时间全在建模上——先问「流量代表什么」，再问「容量卡住哪条约束」，最后问「费用该记在哪个动作上」；三问清楚了，代码只是把数字填进 `addEdge`。数据量大时别忘了把 SPFA 换成拓扑序求势能。

一句话总结：**费用流建模 = 用流量数次数，用容量卡限制，用费用算收益**。