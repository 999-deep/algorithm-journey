# 180【挺难】虚树的原理和相关题目

> 视频：[算法讲解180（B站 · 左程云）](https://www.bilibili.com/video/BV1yYWYzGE38)

> **适用范围**：B · 省选 / 提高偏难 —— 虚树（关键点 + 两两 LCA 压树）的两种建树方式，加六道虚树经典题：CF613D 王国和城市、P4103 大工程、P2495 消耗战、P3233 世界树、CF1320E 树上病毒传播、P3320 寻宝游戏。题 1~3 是虚树模板，题 4~6 是经典应用（题 4 的树型 dp、题 5 的双向连边 + dijkstra、题 6 的 dfn 有序表，各是一个独立难点）。

**本集解决什么**：普通树上 dp 一次要扫全树 O(n)；但这批题都是「q 次查询，每次只给 k 个关键点，所有查询的 k 之和不大」。关键点决定答案，其余点只起「连接」作用，于是只保留「关键点 + 任意两个关键点的 LCA」，把长链压成一条带权边，得到一棵大小 O(k) 的**虚树**，再在虚树上 dp，总复杂度 O((Σk) log n)。虚树**不改变答案**，只改变树上节点数——所以本集的暴力对照都是「同一套 dp 直接在原树上跑」，专门验证这一点。

**先学什么**：PPT 第 1 页原文：「讲解052 - 单调栈；讲解078 - 树型dp基础；讲解079 - 树的dfn序；讲解118 - 树上倍增和LCA；讲解064 - Dijkstra算法　本节课题目5需要」。对应 [052 单调栈](../notes/class052.html)、[078 树型dp基础](../notes/class078.html)、[079 树的dfn序](../notes/class079.html)、[118 树上倍增和LCA](../notes/class118.html)、[064 Dijkstra算法](../notes/class064.html)。本集是「树上倍增 + 树型 dp」的直接组合：LCA 拿祖先关系、dfn 序排序、虚树上跑 dp。

## 题目目录

- [虚树：概念与两种建树方式](#p1)
- [Code01：王国和城市（CF613D）](#p2)
- [Code02：大工程（P4103）](#p3)
- [Code03：消耗战（P2495）](#p4)
- [Code04：世界树（P3233）](#p5)
- [Code05：树上病毒传播（CF1320E）](#p6)
- [Code06：寻宝游戏（P3320）](#p7)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_KingdomAndCities1.cpp](../cpp/class180/Code01_KingdomAndCities1.cpp) / [Code01_KingdomAndCities2.cpp](../cpp/class180/Code01_KingdomAndCities2.cpp) | [CF613D](https://www.luogu.com.cn/problem/CF613D) | ACM；java 版 / 作者课上 C++ 版 |
| [Code02_BigProject1.cpp](../cpp/class180/Code02_BigProject1.cpp) / [Code02_BigProject2.cpp](../cpp/class180/Code02_BigProject2.cpp) | [P4103](https://www.luogu.com.cn/problem/P4103) | ACM |
| [Code03_War1.cpp](../cpp/class180/Code03_War1.cpp) / [Code03_War2.cpp](../cpp/class180/Code03_War2.cpp) | [P2495](https://www.luogu.com.cn/problem/P2495) | ACM |
| [Code04_WorldTree1.cpp](../cpp/class180/Code04_WorldTree1.cpp) / [Code04_WorldTree2.cpp](../cpp/class180/Code04_WorldTree2.cpp) | [P3233](https://www.luogu.com.cn/problem/P3233) | ACM |
| [Code05_TreelandAndViruses1.cpp](../cpp/class180/Code05_TreelandAndViruses1.cpp) / [Code05_TreelandAndViruses2.cpp](../cpp/class180/Code05_TreelandAndViruses2.cpp) | [CF1320E](https://www.luogu.com.cn/problem/CF1320E) | ACM |
| [Code06_TreasureHunt1.cpp](../cpp/class180/Code06_TreasureHunt1.cpp) / [Code06_TreasureHunt2.cpp](../cpp/class180/Code06_TreasureHunt2.cpp) | [P3320](https://www.luogu.com.cn/problem/P3320) | ACM |
| [tests.cpp](../cpp/class180/tests.cpp) | — | `#define NO_MAIN` 后 include 6 个 java 翻译版，6 题随机小树暴力对拍 + 手算样例 |
| [tests-v2.ps1](../cpp/class180/tests-v2.ps1) / [gen.cpp](../cpp/class180/gen.cpp) | — | 同一份输入喂 `*1.exe` / `*2.exe` 再 diff（两版都有 main、全局同名常量，不能同时 include） |
| [samples.ps1](../cpp/class180/samples.ps1) | — | 内嵌 6 题手算样例的输入，直接打印输出 |

---

## 一、虚树：把「整棵树」缩成「关键点 + 它们的 LCA」

**定义（PPT 第 2 页）**：整棵树上只保留关键节点，以及**任意两个关键点之间的最低公共祖先**，形成的树叫虚树。

**使用场景（PPT 第 2 页）**：

1. 每个问题涉及一批关键节点，关键节点决定答案；
2. 单个问题的关键点可能很多，但**所有问题的关键点总量并不巨大**（Σk 与 n 同阶）；
3. 每个问题按关键点建虚树，在虚树上解原问题——虚树规模小，复杂度才降下来。

**为什么 O(k log n)**：虚树节点数 ≤ 2k（k 个关键点 + 至多 k−1 个相邻 LCA），每条虚树边都是原树上的一条**祖先—后代路径**，长度用 `dep` 差（或路径最小边权、路径边权和）带过去。

### 建树方式一：二次排序 + LCA 连边（PPT 推荐，本集全部采用）

1. 关键点按 `dfn` 升序排序；
2. 相邻两项取 LCA，和关键点一起放进 `tmp`；
3. `tmp` 再按 `dfn` 排序，去重；
4. 遍历去重后的 `tmp`，把 `lca(tmp[i], tmp[i+1])` 连到 `tmp[i+1]` 上（此时 `tmp[i]` 一定是祖先，连出来就是虚树的边）；
5. 返回 `tmp[1]`，即虚树的头节点（**不一定是整棵树的头节点**）。

```
sortByDfn(arr, 1, k);
int len = 0;
for (int i = 1; i < k; i++) {
    tmp[++len] = arr[i];
    tmp[++len] = getLca(arr[i], arr[i + 1]);
}
tmp[++len] = arr[k];
sortByDfn(tmp, 1, len);          // 再排一次 + 去重
for (int i = 1; i < unique; i++) {
    addEdgeV(getLca(tmp[i], tmp[i + 1]), tmp[i + 1]);   // 只上连下
}
return tmp[1];
```

### 建树方式二：单调栈

关键点同样先按 `dfn` 排序，然后维护一条**栈里 dfn 递增的链**：

```
stk[++top] = arr[1];
for (int i = 2; i <= k; i++) {
    int x = arr[i], lca = getLca(x, stk[top]);
    while (top > 1 && dfn[stk[top - 1]] >= dfn[lca]) { addEdgeV(stk[top - 1], stk[top]); top--; }
    if (lca != stk[top]) { addEdgeV(lca, stk[top]); stk[top] = lca; }
    stk[++top] = x;
}
while (top > 1) { addEdgeV(stk[top - 1], stk[top]); top--; }
```

流程不如第一种好记（弹栈条件、`lca` 替换栈顶这两处最容易写错），本集每道题都默认用第一种，第二种作为备用实现保留在 `buildVirtualTree2`。

### 三个必须记住的细节（PPT 第 3 页）

1. **头节点不一定是整棵树的头节点**。有时特意把整棵树的头节点（1 号点）也加进虚树，多一个祖先方便求解——本集**题目 3、题目 4** 就这么做（答案要沿着 1 号点所在的链算）。
2. **一般只「上连下」，不需要「下连上」**，除非问题本身要逆向走，比如**题目 5**（病毒感染既能向上也能向下扩散），那里连的是**双向边**。
3. 虚树上跑 dp 之前，`isKey[]` 这些标记要「用完就撤」，否则污染下一个查询。

**边界与易错**：

1. `k = 1` 时虚树只有 1 个点，`buildVirtualTree` 的 `tmp[1]` 就是它本身，别在 `for (int i = 1; i < k; i++)` 里越界。
2. 关键点里出现「a 和 a 的父节点同时是关键点」这类情况，题目 1 直接无解（打印 −1），必须在建树前就判掉。
3. 虚树边权有三种带法，别混：**边数**（`dep[v] - dep[u]`，题目 1/2/4）、**路径最小边权**（题目 3）、**路径边权和**（题目 6）。
4. `dfs` 求 `dfn` / 倍增表是递归的，链状数据会爆 Windows 默认 1MB 栈，编译加 `"-Wl,--stack,268435456"`。

---

## 二、Code01：王国和城市（CF613D）

**题目**：n 个点的树，q 次查询，每次给 k 个**不同的重要点**，其余点是非重要点。可以攻占非重要点（被攻占的点不能通行），要让重要点两两不连通，打印最少攻占数；做不到打印 −1。`1 ≤ n, q ≤ 10⁵`，`Σk ≤ 10⁵`。

**关键观察**：重要点两两不连通 ⇔ 每对「有祖先关系的重要点」之间必须被攻占点隔开。攻占点只能是**非重要点**，所以一旦出现「重要点的父节点也是重要点」，这条路无解，直接 −1。其余情况在虚树上自底向上贪心：子树里还有「没被隔开的重要点」就往上传，一旦某个点下面挂了 ≥ 2 个这样的重要点，就在这个点攻占一次，把它们全隔开。

**关键一步**：`siz[u]` 记「子树里还连通着的重要点个数」（0 或 1 才有意义），`cost[u]` 记攻击数：

```
static void dp(int u) {
    cost[u] = siz[u] = 0;
    for (int e = headv[u]; e > 0; e = nextv[e]) {
        int v = tov[e];
        dp(v);
        cost[u] += cost[v];
        siz[u] += siz[v];
    }
    if (isKey[u]) { cost[u] += siz[u]; siz[u] = 1; }   // 重要点不能自己攻占，只能隔开下面的
    else if (siz[u] > 1) { cost[u]++; siz[u] = 0; }    // 攻占自己，两个以上重要点被切断
}
```

**边界与易错**：

1. −1 的判定是「存在重要点 u，它的**父节点** `stjump[u][0]` 也是重要点」，在 `compute` 里先判、判完先撤 `isKey` 再返回。
2. `dp` 里重要点的 `cost[u] += siz[u]` 是「把下面挂着的重要点全部隔开」的代价，不是 `cost[u]++`——若写成自增，链上会少算。
3. 攻占 **非** 重要点才合法，所以 `else if` 分支必须在 `isKey[u]` 为假时才进。
4. 虚树头节点可能是重要点本身（k = 1 时），`cost[tree]` 直接就是 0。

**自测**：

```
4
1 2
1 3
2 4
3
2 4 3
2 2 4
1 3
```

应输出 `1 -1 0`：攻占 2 号点隔开 4 和 3（1 次）；2 和 4 是父子且都重要（−1）；单个重要点不用攻占（0）（本次已运行）。

**复杂度**：建虚树 `O(k log k + k log n)`，dp `O(k)`；单次查询 `O(k log n)`，总计 `O((Σk) log n + n log n)`。

---

## 三、Code02：大工程（P4103）

**题目**：n 个点的树，每对重要点之间建一条新通道，代价是两点树上距离；每次查询给 k 个点，打印所有新通道的**代价和 / 最小值 / 最大值**。`n ≤ 10⁶`，`q ≤ 5×10⁴`，`Σk ≤ 2n`。

**关键观察**：k 个点的两两距离和、最小距离、最大距离，全都能在虚树上**自底向上合并**出来：一个点 u 的子树里若已有 `siz[u]` 个关键点、到 u 的距离和为 `sum[u]`，那么新并入一个孩子 v（边长 len）时，新增的「跨 u 的点对」贡献是 `(sum[u] + siz[u]·len)·siz[v] + sum[v]·siz[u]`；最小值/最大值则用「u 子树内到 u 最近/最远的距离」`near[u] / far[u]` 两两拼。

**关键一步**：

```
for (int e = headv[u]; e > 0; e = nextv[e]) {
    int v = tov[e];
    long long len = dep[v] - dep[u];
    costSum += (sum[u] + 1LL * siz[u] * len) * siz[v] + sum[v] * siz[u];
    siz[u] += siz[v];
    sum[u] += sum[v] + len * siz[v];
    costMin = min(costMin, near[u] + near[v] + len);
    costMax = max(costMax, far[u] + far[v] + len);
    near[u] = min(near[u], near[v] + len);
    far[u]  = max(far[u],  far[v]  + len);
}
```

**边界与易错**：

1. `costSum` 用 `long long`：`10⁶` 个点、距离 `10⁶`、点对 `10¹²` 量级，`int` 必爆。
2. `near[u]` 初值 `INF`、`far[u]` 初值 `-INF`，只有 `isKey[u]` 时才置 0；否则单关键点查询会把 `INF` 当答案。
3. **最小/最大值只统计「至少两个关键点」的查询**：`k = 1` 时没有任何点对，题面也是无意义输出，实现里 `costMin / costMax` 保持初值即可。
4. `n ≤ 10⁶` 时递归 `dfs` + 递归 `dp` 都会爆栈，作者在 `Code02_*2.cpp` 里写成迭代版（`dfs2 / dp2` 手工栈）；`*1.cpp` 保留了递归版并对齐 java 源码，跑大盘数据记得加 `"-Wl,--stack,268435456"`。
5. 合并时 `len` 用的是 `dep[v] - dep[u]`（虚树边被压成一条链），不是 1。

**自测**：

```
4
1 2
1 3
1 4
1
3 2 3 4
```

应输出 `6 2 2`：菊花图上 2/3/4 两两距离都是 2，和 `2+2+2 = 6`，最小最大都是 2（本次已运行）。

**复杂度**：每查询 `O(k log n)`，总 `O((Σk) log n)`，空间 `O(n log n)`（倍增表）。

---

## 四、Code03：消耗战（P2495）

**题目**：带边权的树，每次给 k 个关键点（**保证不含 1 号点**），可以切断任意边（代价是边权），让所有关键点都到不了 1 号点，打印最小总代价。`1 ≤ n, q ≤ 5×10⁵`，`Σk ≤ 5×10⁵`。

**关键观察**：一个关键点要断开与根的连接，最省的办法是「切它到根这条路径上**最便宜**的那条边」；但若干关键点可能共用同一条便宜边，所以在虚树上自底向上合并：`cost[u]` 表示「u 的子树里所有关键点都断开」的最小代价，孩子 v 要么单独切它（代价 = 虚树边权，即 u→v 这段路径上的最小边权），要么沿用 v 子树内的最优。

**关键一步**：`mindist[u][p]` 是「u 往上跳 2^p 步这段路径的最小边权」，沿 LCA 求 `getDist(u, v)` 时顺手取 min；虚树边权就是它：

```
static void dp(int u) {
    for (int e = headv[u]; e > 0; e = nextv[e]) dp(tov[e]);
    cost[u] = 0;
    for (int e = headv[u], v, w; e > 0; e = nextv[e]) {
        v = tov[e]; w = weightv[e];
        if (isKey[v]) cost[u] += w;                          // 关键点孩子：直接切这条边
        else cost[u] += min(cost[v], (long long) w);         // 非关键点：切边 或 用子树方案
    }
}
```

**边界与易错**：

1. **要把 1 号点加进虚树**（`stk[1] = 1` 起手、`k` 个关键点逐个插栈），否则虚树头节点不是根，答案缺一段；PPT 第 6 页专门强调这一点。
2. 边权可为 0 吗？题面 `1 ≤ w`，但 `cost` 仍要用 `long long`：路径代价可到 `2³¹` 量级。
3. `getDist` 是「路径最小边权」，不是距离和；`mindist` 的倍增转移是 `min`，写成 `+` 就变成求路径和了。
4. `dp` 里 `if (isKey[v]) cost[u] += w` 的分支可以并入 `min(cost[v], w)`——因为关键点 v 的 `cost[v]` 初始为 0，取 min 也是 w；分开写更好读，但别把 `isKey[v]` 写成 `isKey[u]`。
5. 关键点保证不含 1 号点，所以不用处理「根自己是关键点」的情况。

**自测**：

```
4
1 2 5
1 3 1
3 4 7
2
1 4
2 2 4
```

应输出 `1 6`：关键点 4 到根路径最小边权 `min(1, 7) = 1`；关键点 2 与 4 要分别切，`5 + 1 = 6`（本次已运行）。

**复杂度**：`O(n log n)` 预处理，每查询 `O(k log n)`。

---

## 五、Code04：世界树（P3233）

**题目**：树，每次查询给 k 个管理点，每个点归**最近**的管理点管（距离相同取编号小的），打印每个管理点管了多少个点。`1 ≤ n, q ≤ 3×10⁵`，`Σk ≤ 3×10⁵`。

**关键观察**：虚树只保留了「关键点 + LCA」，被压掉的整条链上还有大量普通节点，**它们的归属不能漏**。做法是三遍 dp：

1. `dp1`：预处理原树 `siz[u]`（子树大小）、欧拉 dfn；
2. `dp2`：从虚树头往下传「最近管理点」`manager[u] / dist[u]`（**只看虚树边**）；
3. `dp3`：自底向上数答案，并对每条虚树边 (u → v) 上「被压掉的中间点」做一次 `amend` 修正——在这段链上只有一个分界点：靠近 u 的归 `manager[u]`，靠近 v 的归 `manager[v]`。

**关键一步**：`amend` 用倍增找分界点——x 从 v 往上跳，只要「跳到 x 后归 v 更优（距离更近，或距离相同编号更小）」就继续往上：

```
for (int p = MAXP - 1; p >= 0; p--) {
    int jump = stjump[x][p];
    if (dep[u] < dep[jump]) {
        int tou = dep[jump] - dep[u] + dist[u];    // jump 归 u 的距离
        int tov = dep[v] - dep[jump] + dist[v];    // jump 归 v 的距离
        if (tov < tou || (tov == tou && manager[v] < manager[u])) x = jump;
    }
}
int delta = siz[x] - siz[v];
ans[manager[u]] -= delta;
ans[manager[v]] += delta;
```

**边界与易错**：

1. `dp3` 里 `ans[manager[u]] += siz[u]` 是「先按子树整块分配」，随后每条孩子边 `amend(u, v)` 修正，再 `ans[manager[u]] -= siz[v]` 把子树 v 整块扣掉，最后 `dp3(v)` 递归——三行顺序不能换。
2. `dep[u] < dep[jump]` 这个条件保证 `jump` 落在 u 和 v 之间（不含 u 自己），跳过头会把 u 也划给 v。
3. 距离相同时 `manager[v] < manager[u]` 才算 v 赢；编号比较是「管理点编号」，不是节点编号。
4. 本题递归函数太多（`dp1 / dp2 / amend / dp3`），java 版作者明确说「不改迭代会爆栈，能过的是 `Code04_WorldTree2` 的 C++ 版」；`*1.cpp` 与 java 逐行对齐、仍是递归，交题请用 `*2.cpp`。
5. 答案数组按管理点编号索引，每个查询开头要清零（只清 `arr[1..k]` 对应的位置）。

**自测**：

```
3
1 2
1 3
2
1 2
2 2 3
```

应输出 `3` 与 `2 1`：只有管理点 2 时三个点都归它；管理点 2、3 时 1 号点到两者距离都是 1，取编号小的 2，于是 2 管 `{1,2}`、3 管 `{3}`（本次已运行）。

**复杂度**：`O(n log n)` 预处理；每查询 `O(k log n)`（`dp3` 里每条边一次倍增跳跃）。

---

## 六、Code05：树上病毒传播（CF1320E）

**题目**：k 种病毒各有起始城市 `start[i]` 和速度 `speed[i]`，按轮次轮流扩散；病毒 i 能把已感染的 x 扩散到 y，当且仅当 x→y 路径边数 ≤ `speed[i]` 且路径上除 x 外都没被感染。给 m 个关键城市，打印各自被第几号病毒感染。`1 ≤ n, q, Σk, Σm ≤ 2×10⁵`。

**关键观察**：感染过程就是「多源最短路」——每个点被 `(到达时间, 病毒编号)` 最小的一对占领，时间 = `ceil(沿路径累计边数 / 速度)`。两个病毒抢同一个点时，比较的是二元组，所以 dijkstra 的堆里放的也是 `(time, virus)`。因为感染既能从上往下也能从下往上，虚树的边必须**连双向**（本集唯一一道），边长用 `dep` 差即路径边数。

**关键一步**：

```
int vdist = udist + std::abs(dep[u] - dep[v]);          // 累计边数
int vtime = (vdist + speed[uvirus] - 1) / speed[uvirus]; // ceil，全程整数
if (vtime < minTime[v] || (vtime == minTime[v] && uvirus < findVirus[v])) {
    minTime[v] = vtime;
    findVirus[v] = uvirus;
    heap.push(Node(v, vdist, vtime, uvirus));
}
```

比较器（java 的 `Comparator` 换成 `priority_queue` 的仿函数，语义要**取反**才不会变成大根堆）：

```
if (o1.time != o2.time) return o1.time > o2.time;
return o1.virus > o2.virus;
```

**边界与易错**：

1. 虚树建边时要**双向** `addEdgeV(lca, v)` + `addEdgeV(v, lca)`，否则病毒「往上走」的那一半扩散不到。
2. `ceil` 用 `(a + b - 1) / b` 整数写法；写成浮点会在大数据上丢精度。
3. 每个查询开始把 `minTime[]` 初始化成 `n + 1`、`findVirus[]` 初始化成 `k + 1`，且**只重置虚树里出现的点**（`tmp[1..len]`），全量 memset 会 TLE。
4. 参考实现里 `findVirus[start[i]] = i` 是**按 i 递增直接覆盖**，起点重复时后写的病毒赢；`dijkstra` 弹出节点时也不回写 `findVirus[u]`，只从「弹出的那个病毒」继续扩散。也就是说被别的病毒先占的点会**截断**这条传播路径，这是参考实现的语义（见文末「待核实点」）。
5. `std::abs(dep[u] - dep[v])`——虚树上父子关系已确定，其实 `dep[v] - dep[u]` 也行，但双向边里 u 可能是更深的那个，取绝对值更稳。

**自测**：

```
3
1 2
2 3
2
1 3
1 1 1 2 3
2 2
1 1
3 1
1 2
```

应输出 `1 1 1` 与 `1 1`：第一个查询 1 号病毒速度 3，城市 1/2/3 都归它；第二个查询 1 号与 3 号病毒速度都是 1，城市 2 到两者距离都是 1，编号小的 1 号赢（本次已运行）。

**复杂度**：每查询虚树 `O(k log n)` + dijkstra `O(k log k)`（`k` 含关键点与 LCA）。

---

## 七、Code06：寻宝游戏（P3320）

**题目**：带边权的树，n 个点初始都不刷宝；m 次操作每次翻转一个点的状态。每次操作后，可以瞬移到任意点出发、走完所有刷宝点再回到出发点，打印最小总路程。`1 ≤ n, m ≤ 10⁵`。

**关键观察（PPT 第 9 页）**：k 个刷宝点建立的虚树 = 这 k 个点的**最小连通子树**的压缩树；走完再回来，每条树边至少走两次，最优解就是「最小连通子树的边权和 × 2」。而按 `dfn` 序排成环后，相邻两点的距离和恰好等于「边权和 × 2」——于是只要用一个有序表维护刷宝点的 `dfn`，每次插入/删除只影响**一个点与它前后邻居**的三条距离。

**关键一步**：插入点 x（`dfnId = dfn[x]`）时，损失/增加的量是

```
delta = getDist(x, low) + getDist(x, high) - getDist(low, high);
```

`low / high` 是环上的前后邻居（**严格**小于 / 大于 `dfn[x]`，退不动就环绕到首尾）；插入时 `curAns += delta`，删除时 `curAns -= delta`。

**边界与易错**：

1. java 的 `TreeSet.lower(x)` 是「严格小于 x 的最大值」，`std::set::lower_bound` 是「`>= x` 的最小值」——必须先 `lower_bound` 再**回退一格**；回退不动就取 `*st.rbegin()`（环绕）。`higher(x)` 才等价于 `upper_bound`。
2. 集合里只有 0 或 1 个点时答案是 0，直接 `curAns = 0`，别去算环绕距离（`low == high == x` 会算出负数）。
3. 翻转点之前要先判断它在不在集合里（`treasure[x]` 标记），插入和删除的 `delta` 符号相反。
4. `curAns` 用 `long long`：`10⁵` 条边 × 边权 `10⁹` × 2 会超 `int`。
5. 有序表里存 **dfn**，取节点要 `seg[dfn]` 反查（本集用 `seg[]` 存「dfn → 节点」）。

**自测**：

```
3 3
1 2 1
2 3 1
1
2
1
```

应输出 `0 2 0`：只亮 1 号点不用走路；亮 1、2 号要走 `1→2→1 = 2`；再把 1 号关掉只剩 2 号，回到 0（本次已运行）。另一组 `2 3 / 1 2 5 / 1 2 1` 输出 `0 10 0`（往返 5 × 2）。

**复杂度**：预处理 `O(n log n)`（LCA），每次操作 `O(log k)`，总 `O((n + m) log n)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类内静态数组 | 一律 `inline static int arr[MAXN]`；每个实现包在独立 `struct` 里，`tests.cpp` 才能一次 include 6 个 java 翻译版 |
| 两版不能同时 include | `*2.cpp`（作者 C++ 版）把数组放在**命名空间作用域**，`*1.cpp` 放在 struct 里；同时 include 会 `redefinition of 'const int MAXN'`，所以 v1/v2 的对拍改成「同一份输入喂两个 exe 再 diff」（`tests-v2.ps1`） |
| 有序表 | 题 6 的 `TreeSet.lower/higher` → `std::set::lower_bound/upper_bound`，`lower` 的语义差一格，见上文 |
| 优先队列 | 题 5 的 `PriorityQueue + Comparator` → `priority_queue<Node, vector<Node>, NodeCmp>`，比较器要按「谁排前面」写，返回 `o1.time > o2.time` 才是小根堆 |
| 类名与入口 | `class Xxx` → `struct Xxx`；本集 6 题都是 ACM 模式，保留 `int main()`，提交时把 struct 名改成 `Main`/`Solution` |
| 快读 | java 的 `FastReader`（`readByte / nextInt`）原样翻成 `fread` 64KB 缓冲版，方法从 static 改成成员方法 |
| 递归栈 | 6 题的 `dfs` 都是递归的（题 2/4 还叠了 dp），链状数据必加 `"-Wl,--stack,268435456"`（PowerShell 里整体加引号） |
| Math.random | 实现里没有随机；`tests.cpp` / `gen.cpp` 造数据用 `std::mt19937` + 固定种子复现 |
| 输入格式 | 题 1/2/4/5 是「n、n−1 条边、q、每查询 k + k 个数」；题 3 的边多一个边权；题 5 每查询是 `k m` + k 行 `start speed` + m 个城市；题 6 是「n m、n−1 条带权边、m 个操作」，抄样例前先看 main 的读入顺序 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：12 个文件统一 `g++ -std=c++17 -O2 -Wall`，**0 error 0 warning**，全部产出 exe（`Code05_TreelandAndViruses2.cpp` 一开始有两条 `unused variable` 警告，删掉未用的 `s, v` 局部变量后干净）。
- 手算样例（`samples.ps1` 实跑，`|` 分隔的是多行输出）：

  ```
  Code01  =>  [1 | -1 | 0]
  Code02  =>  [6 2 2]
  Code03  =>  [1 | 6]
  Code04  =>  [3  | 2 1 ]
  Code05  =>  [1  | 1 ]
  Code06  =>  [0 | 2 | 0]
  Code06b =>  [0 | 10 | 0]
  ```

  与手算一致（题 4 一开始我把「只有管理点 2」的答案算成 2，漏了 2 号点自己，实跑是 3）。
- `tests.cpp`（`#define NO_MAIN` + 6 个 java 翻译版）：6 题各 400 轮随机小树（`n ≤ 11`，题 1/2/4/5 的边权固定为 1，题 3/6 带权）与独立暴力对拍，另加上述手算样例。本次实跑：

  ```
  samples done, fails=0
  random done: 01=400 02=400 03=392 04=400 05=400 06=400  fails=0  closedDiff=142
  ALL PASS
  ```

  题 3 少 8 次是「关键点全等于 1 号点」的查询被设计上跳过；`closedDiff` 见下面的待核实点。
- v1（java 翻译）与 v2（作者 C++ 版）对拍：`tests-v2.ps1` 每题 20 组随机数据（`n = 2..11`），同一份输入分别喂 `*1.exe` / `*2.exe` 再 diff 文本。实跑：**6 题全部 20 组中差异 0 组，`ALL SAME`**——两版输出逐字节一致，说明逐行转写没有改变语义。
- 定位过程中修的三处都是**测试脚本自身**的问题，实现未改：题 1 的暴力把关键点自己的 1 先算进了 `cost`；题 6 的暴力遍历子树用了 `order[n]`（有效下标是 `0..ordLen-1`）导致越界崩溃；题 2 的单关键点查询拿 `INF / -INF` 当初值参与比较。
- 脚本自身的两个坑（值得记下来）：PS 5.1 的 `>` 重定向写出的是 **UTF-16LE + BOM**，exe 收到满屏零字节会把 `q` 解析成天文数字然后空转卡死（`tests-v2.ps1` 第一版就这样卡了二十分钟，任务管理器里一串 `Code01_*.exe` 吃满 CPU）；生成数据必须走 `cmd /c "gen.exe ... > in.txt"`。另外 `.ps1` 文件本身要存 **UTF-8 带 BOM**，否则 PS 5.1 按 ANSI 解码中文注释会直接 `The string is missing the terminator`。
- 待核实：
  1. 题 5 的参考实现是「**占领式**」多源 dijkstra：起点按 i 递增覆盖 `findVirus[start[i]]`（起点重复时后写的赢）、弹出时不回写 `findVirus[u]`、被别的病毒先占的点会截断这条传播路径。它与「不看阻挡、直接算 `ceil(真实距离/速度)` 取 (时间, 编号) 最小」的闭式解**不等价**——`tests.cpp` 里两种暴力在 400 轮中有 142 轮结果不同（小树 + 速度 ≤ 10 时 `ceil` 极易撞出同一时间，属预期）。本集按参考实现的语义对照，虚树版与「把同一套 dijkstra 搬到原树上」版本 400 轮完全一致，说明虚树没有改变答案；但**哪一种是题面真实语义**没有洛谷原题面可核，需要真交一次才知道。
  2. 题 1 的 −1 判定「重要点父子同时出现」在建虚树之前做，若某查询只含一个点则永远不是 −1，与题面一致，但没有原题数据可复核。
  3. 题 4 的 `*1.cpp` 是递归版，作者在 java 注释里说会爆栈、能过的是 `*2.cpp`；本集两个版本都编译通过，但只在小数据上跑过，**没有在大数据上验证 `*1.cpp` 会爆栈**。

</details>
