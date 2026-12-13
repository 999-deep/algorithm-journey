# 190【挺难】强连通分量和缩点-下

> 视频：[算法讲解190（B站 · 左程云）](https://www.bilibili.com/video/BV1wc6hBsEBw)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：上一集学会了用 Tarjan 求强连通分量，这一集回答「求出来之后干什么」。有向图里一旦缩点就变成 DAG，DAG 上没有回头路，很多看起来要搜索的问题立刻退化成一遍线性 DP：最长点权路、最大化收益、最长链计数、最短路、树上背包、差分约束、以及只看入度的分析题。本集九道题就是这么一条线，每道题都只多一个「缩点之后该怎么写转移」的小花样。

**先学什么**：本节直接建立在缩点之上，前置是 [189 强连通分量和缩点-上](../notes/class189.html)（Tarjan 求 SCC 的写法）。转移部分用到 [060 利用拓扑排序完成 DAG 的动态规划](../notes/class060.html)（SCC 编号本身就是反拓扑序，这集的 dp 全靠这一点）、[064 dijkstra 算法](../notes/class064.html)（Code06 缩点后跑最短路）、[079 题目 5，树上背包的最优解](../notes/class079.html)（Code07 直接搬过来）、[142 差分约束](../notes/class142.html)（Code08 是它的 0/1 边权特例）。递归改迭代的写法在 [118 树上 dfs 从递归版改迭代版](../notes/class118.html)，本集 Code02 起都在用它。

## 题目目录

- [缩点 + 拓扑序 DP 模版：P3387](#p1)
- [采蘑菇：P2656（SCC 内的等比收益）](#p2)
- [劫掠计划：P3627（点权最长路 + 指定终点）](#p3)
- [最优贸易：P1073（前缀最低价 + 最大差价）](#p4)
- [最大半连通子图：P2272（最长链 + 方案数 + 重边去重）](#p5)
- [正则表达式：P2169（SCC 内代价 0 + 最短路）](#p6)
- [软件安装：P2515（循环依赖缩点 + 树上背包）](#p7)
- [糖果：P3275（差分约束的 0/1 边权特例）](#p8)
- [杀人游戏：P4819（只看入度的分析题）](#p9)

> 每个题都有两份文件：`*1` 是原 Java 的逐行转写（Code02 起的 `*1` 里同时留着递归 `tarjan1` 和迭代 `tarjan2`，main 跑迭代版），`*2` 是原作者在 Java 注释里贴的 C++ 版恢复出来的（一律递归 tarjan，更短）。两份答案一致，差别只在跑法。

---

## 一、Code01：缩点 + 拓扑序 DP 模版（P3387）

**文件**：[Code01_CondenseTopo1.cpp](../cpp/class190/Code01_CondenseTopo1.cpp)、[Code01_CondenseTopo2.cpp](../cpp/class190/Code01_CondenseTopo2.cpp)

**关键观察**：走过一个 SCC 之后，里面每个点的权都能被拿走——因为从环上任意一点出发都能绕回来，把没拿的点依次补上。而且拿了之后没必要再进这个环第二次。所以 SCC 内部的点权必然「要么全拿、要么没到过」，可以直接压成一个点，权值是这个点的点权和。压完之后图是 DAG，题目就变成：在 DAG 求一条路径，使点权和最大。

**关键一步**：三件事一次做完——tarjan 弹栈时顺手把 `arr[pop]` 累加到 `sum[sccCnt]`（不用再遍历一遍原图）；重建图时只连 `scc1 != scc2` 的边；最后利用「tarjan 给出的 SCC 编号是逆拓扑序」这个性质，从 `sccCnt` 倒着枚举一遍就能转移，不必真的排队拓扑排序：

```cpp
for (int u = sccCnt; u > 0; u--) {          // 编号大的先算 = 拓扑序倒着走
    if (indegree[u] == 0) dp[u] = sum[u];    // 只有无入边的 SCC 能当起点
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        dp[v] = max(dp[v], dp[u] + sum[v]);
    }
}
```

`Code01_CondenseTopo1.cpp` 里还留着真正的拓扑排序版 `topo()`（入度 0 进队、边出队边转移），两份答案一样，可以对照着看「为什么倒着枚举等价」。注意 `condense()` 里统计的 `indegree` 就是给 `topo()` 用的，main 用 `dpOnDAG()` 时它退化成了「谁是起点」的判据。

**边界与易错**：

- `dp` 初值问题：点权非负，所以 `dp` 全 0 起步没问题；但起点必须限定为入度 0 的 SCC，否则一个「半路被走到」的 SCC 会被当成从自己开始的路径。
- `condense()` 一定要先把 `cntg` 归 0、把 `head[1..sccCnt]` 清空，否则原图的边会串进新图。这是本集所有题的公共坑。
- `indegree` 只在 `condense()` 里统计，跳过了内部边，所以它数的是「SCC 之间的入边」，这一点在 Code08 会变成判无解的依据，别在这里就数错。
- 点权是「只算一次」，不是边权——`sum[v]` 在转移里加一次就够，`dp[u]` 里已经含过 `sum[u]`。

**自测**：`6 6` + 点权 `1 2 3 4 5 6` + 边 `1→2, 2→3, 3→1, 3→4, 4→5, 5→6`。`{1,2,3}` 是一个 SCC（和 6），后面挂一条 4→5→6 的链，走 `1→2→3→1→4→5→6` 拿满 21。程序输出 `21`，两版一致（本次已运行）。抓的是「内部边没跳过」和「倒序枚举写反」两类错。

**复杂度**：tarjan `O(n + m)`，缩点 `O(m)`，DP `O(sccCnt + m)`；整体时间 `O(n + m)`，空间 `O(n + m)`。

---

## 二、Code02：采蘑菇（P2656）

**文件**：[Code02_PickMushroom1.cpp](../cpp/class190/Code02_PickMushroom1.cpp)、[Code02_PickMushroom2.cpp](../cpp/class190/Code02_PickMushroom2.cpp)

**关键观察**：题面说「重复走一条边收益按 `init`、`init*rec`、`init*rec²` 递减」，看起来像无限问题，但 `rec ≤ 0.8`，而且代码里 `val = val * rec / 10` 是整数除法，最多十几轮就归 0。于是：**在一个 SCC 内部，每条边都能被走任意多次**（强连通保证走得回来），把这条边的整段等比和全部吃掉；**跨越 SCC 的边只能穿一次**，因为 DAG 回不了头。

这一条观察把「路径收益最大」拆成了两部分：SCC 内部是「必然能拿满的固定收益」，SCC 之间是「选一条路，每条边只付一次 `init`」。

**关键一步**：缩点时对每条原边分情况，同一 SCC 的边不进新图、而是把等比和加进 `sum[scc]`；跨 SCC 的边保留 `init` 当边权：

```cpp
if (scc1 == scc2) {
    while (val > 0) {           // 10, 6, 3, 1, 0 … 整数除法天然对上题面
        sum[scc1] += val;
        val = val * rec / 10;
    }
} else {
    addEdge(scc1, scc2, val);   // 跨 SCC 只值一次 init
}
```

然后是 DAG 上带边权 + 点权的 DP：`dp[v] = max(dp[v], dp[u] + w + sum[v])`，`dp` 初值 `-INF`，只有 `belong[s]` 初始化为 `sum[belong[s]]`。

**边界与易错**：

- `recover[i] = (int)(rec * 10)` 靠浮点乘法取整。本机实测 `0.7` 恰好得到 `7`（`0.7*10` 的 double 结果舍入到 7.0），但这属于「运气好」，换成 `(int)(rec * 10 + 0.5)` 或读字符串更稳。待核实：其他编译器/优化级别下是否也稳定。
- `val * rec` 用 `int` 存就够了（`init ≤ 2×10^9`？不，本题 `init` 是小整数），但 `sum` 与 `dp` 的累加上限要照题意估；本实现用 `int`，`INF` 取 `1000000001`。
- 一条边 `init = 0` 时 `while (val > 0)` 直接不进，收益 0，别写成 `do-while`。
- `dp` 只从起点 `s` 的 SCC 起步，其余 `-INF`，最后取所有 SCC 的 max——路径可以在任意点结束。
- `n ≤ 8×10⁴` 的深链递归 tarjan 在 Windows 默认 1MB 栈上会崩，`*1` 的 main 走迭代版。

**自测**：两节点、两条反向边各 `init = 10, rec = 0.6` → 两条边都在同一 SCC，各拿 `10+6+3+1 = 20`，共 40，输出 `40`（本次已运行）。再跑 `rec = 0.7` 的两点图，应得 `24`（`10+7+4+2+1`），确认浮点转整没掉位；`rec = 0` 时只剩 `init`，输出 `7`。

**复杂度**：tarjan 与缩点都是 `O(n + m)`；每条边的等比和最多 `log` 轮（`rec ≤ 0.8`，实际常数十几）；DP `O(m + sccCnt)`。总时间 `O(n + m)`，空间 `O(n + m)`。

---

## 三、Code03：劫掠计划（P3627）

**文件**：[Code03_RobberyPlan1.cpp](../cpp/class190/Code03_RobberyPlan1.cpp)、[Code03_RobberyPlan2.cpp](../cpp/class190/Code03_RobberyPlan2.cpp)

**关键观察**：和上一题同源，只是把「边收益」换成「城市里的钱」——同一 SCC 里所有城市的钱都能拿全（走一圈环即可），跨 SCC 只能走一次。区别在于**终点被限制**：必须在某个有酒吧的 SCC 结束。所以 DP 转移和 Code01 一样（点权最长路），只是最后取答案时只在 `hasBar` 的 SCC 上取 max。

**关键一步**：把两样信息在弹栈时一起算掉——`sum[scc]` 累加钱、`hasBar[scc]` 做或运算。缩点后从 `belong[s]` 出发，`dp[v] = max(dp[v], dp[u] + sum[v])`：

```cpp
for (int uu = sccCnt; uu > 0; uu--) {
    for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
        int v = to[ee];
        dp[v] = max(dp[v], dp[uu] + sum[v]);
    }
}
int ans = 0;
for (int uu = 1; uu <= sccCnt; uu++)
    if (hasBar[uu]) ans = max(ans, dp[uu]);   // 终点必须是酒吧
```

**边界与易错**：

- **只从 `s` 出发**：tarjan 只从 `s` 起跑，其他连通区的点 `belong == 0`。因此 `condense()` 必须判 `scc1 > 0 && scc2 > 0`，否则 `belong = 0` 的边会把 `head[0]` 写脏。
- `n, m` 到 `5×10⁵`，递归 tarjan 的深度就是链长。本机实测：`n = 10⁵` 的长链，递归版不加栈参数直接 `0xC00000FD`（STATUS_STACK_OVERFLOW），加 `-Wl,--stack,268435456` 后输出正确。所以 `*1` 的 main 跑迭代版 `tarjan2`。
- `dp` 初值 `-INF`，只有 `belong[s]` 是 `sum[belong[s]]`。用 0 起步会把「到不了的酒吧」算成答案。
- 题目保证「存在这样的路线」，所以不用处理无解。

**自测**：`4 4`，边 `1→2, 2→3, 3→1, 3→4`，钱 `1 2 3 4`，`s = 1`、酒吧 `{4}`。`{1,2,3}` 缩成 6 分，加 4 号城的 4 分，输出 `10`（本次已运行）。另跑 `n = 10⁵` 的长链（每人 1 块、酒吧在末尾）：迭代版 `100000`、递归版 + 256MB 栈也是 `100000`，递归版去掉栈参数崩在 `0xC00000FD`——这就是本集所有题都要加大栈的实证。

**复杂度**：`O(n + m)` 时间与空间。

---

## 四、Code04：最优贸易（P1073）

**文件**：[Code04_OptimalTrade1.cpp](../cpp/class190/Code04_OptimalTrade1.cpp)、[Code04_OptimalTrade2.cpp](../cpp/class190/Code04_OptimalTrade2.cpp)

**关键观察**：这题要的不是「一条路的权值和」，而是「路上先买后卖的最大差价」，所以 DP 要同时带两个量。缩点的作用是：同一 SCC 内可以任意来回，于是「该 SCC 的最低价」和「最高价」都能在同一次经过里实现——`sccMin` 一定可以在到达时买，`sccMax` 一定可以在离开前卖。买卖顺序（先买后卖）由路径方向保证，不需要额外约束。

**关键一步**：两个量一起在 DAG 上松弛，**顺序不能反**——先算出「到 v 为止的最低买入价」，再用它算 v 处能拿到的最大差价：

```cpp
premin[v] = min(premin[v], min(premin[uu], sccMin[v]));
dp[v]    = max(dp[v],    max(dp[uu],    sccMax[v] - premin[v]));
```

`dp` 存的是「到 v 为止的最大差价」，`premin` 存的是「到 v 为止见过的最低价」。注意 `premin[v]` 里要并进 `sccMin[v]`（可以在 v 这个 SCC 里买），`dp[v]` 里要继承 `dp[uu]`（也可以在 v 之前就卖掉）。

**边界与易错**：

- **到不了就输出 0**：`belong[n] == 0` 时直接打印 0 并结束，别去跑 `condense()` —— 那时新图根本没建。
- 双向边（`op == 2`）要 `addEdge` 两次，所以 `nxt/to` 开 `MAXM << 1`，否则越界。
- `dp` 初值 `-INF`、`premin` 初值 `INF`；`dp[st] = sccMax[st] - sccMin[st]` 保证起点 SCC 内也能买卖（至少是 0，不是 `-INF`）。
- 用 `-INF + 1` 这种哨兵时注意 `sccMax[v] - INF` 会下溢成很大的负数，`max` 之后仍然是垃圾值——所以只在 `premin != INF` 时有意义，本实现的写法靠「起点可达」保证不踩，改结构要重新检查。
- 起点固定是 1 号城市（题目规定），不是任意点。

**自测**：`3 3`，价格 `4 2 6`，边 `1→2, 2→3, 1→3`：在 2 号买 2、3 号卖 6，输出 `4`（本次已运行）。再跑两点无边图，输出 `0`，确认不可达分支。

**复杂度**：`O(n + m)`；空间 `O(n + m)`（双向边要 `2m`）。

---

## 五、Code05：最大半连通子图（P2272）

**文件**：[Code05_MaximumSemi1.cpp](../cpp/class190/Code05_MaximumSemi1.cpp)、[Code05_MaximumSemi2.cpp](../cpp/class190/Code05_MaximumSemi2.cpp)

**关键观察**：先想清楚「DAG 上的半连通子图长什么样」。如果子图里有 u、v 互不可达，就不满足半连通；而在 DAG 上，任意一条链上取任意两点，顺着链走总有路径。所以 **DAG 上的半连通子图恰好就是一条链**。再往前一步：SCC 内部本身半连通，所以一个 SCC 要么整个进、要么整个不进，链上每个「点」的权重是 `sccSiz`。问题变成「DAG 上按 SCC 大小加权的最长链 + 这样的链有多少条」。

**关键一步**：缩点必须先**去重边**。原图里 `1→2` 有两条平行边时，缩点后就是两条 `SCC1→SCC2`，DP 会被同一个转移数两次，方案数直接翻倍。做法是把 `(scc1, scc2)` 打包成一个 `long long`（高 32 位放 `scc1`、低 32 位放 `scc2`），排序后相邻比较去重：

```cpp
edgeArr[++cnte] = ((long long) scc1 << 32) | (unsigned int) scc2;
sort(edgeArr + 1, edgeArr + cnte + 1);
for (...) if (cur != pre) { indegree[scc2]++; addEdge(scc1, scc2); pre = cur; }
```

DP 是标准的「最长链 + 计数」：`dpSum[v] < dpSum[u] + sccSiz[v]` 时覆盖，`==` 时把方案数相加（取模 `x`）。

**边界与易错**：

- **必须对每个点都跑一遍 tarjan**（`if (dfn[i] == 0) tarjan(i)`），图不保证连通；只从 1 号点跑会漏 SCC，后面的 `belong` 全是 0。
- 打包用 `long long`，不能写成 `(long) scc1 << 32` —— Java 的 `long` 是 64 位，C++ 的 `long` 在 Windows 上只有 32 位，移位直接溢出。
- 低 32 位取出来要强转 `unsigned int` 再拼，或者取完 `& 0xffffffffLL` 再转 `int`，免得符号位把 `scc2` 搞成负数。
- 去重发生在建图**之前**，`indegree` 统计的必须是去重后的边。
- 答案要是「所有最长链的方案数之和」，所以最后扫一遍所有 SCC，`dpSum == ans1` 的都累加。两行输出，第一行点数、第二行方案数。

**自测**：`4 4 100`，边 `1→2, 2→1, 2→3, 3→4`。`{1,2}` 缩成 2 个点，接 3、接 4，最长链 4 个点，方案 1 条，输出 `4` 换行 `1`（本次已运行）。把 `2→1` 再复制一条成重边，答案应仍是 `4 / 1`——这是去重那一步的自测。

**复杂度**：tarjan `O(n + m)`；排序去重 `O(m log m)`；DP `O(sccCnt + m)`。总 `O(m log m)`，空间 `O(n + m)`。

---

## 六、Code06：正则表达式（P2169）

**文件**：[Code06_MinimumTime1.cpp](../cpp/class190/Code06_MinimumTime1.cpp)、[Code06_MinimumTime2.cpp](../cpp/class190/Code06_MinimumTime2.cpp)

**关键观察**：题面给了个特别的条件——同一个 SCC 内互相到达的代价视为 0。这句话在缩点的同时就被消化掉了：SCC 内部的边根本不进新图，等于免费；跨 SCC 的边保留原边权。缩完之后是 DAG，边权非负，最短路用堆优化 Dijkstra。

**关键一步**：`condense()` 里把跨 SCC 边的 `val[i]` 搬进新图，然后从 `belong[1]` 出发跑 Dijkstra，答案是 `dist[belong[n]]`：

```cpp
dist[belong[1]] = 0;
heap.push(Node{belong[1], 0});
while (!heap.empty()) {
    Node cur = heap.top(); heap.pop();
    if (vis[cur.x]) continue;               // 懒删除，弹出的旧条目直接扔
    vis[cur.x] = true;
    for (int e = head[cur.x]; e > 0; e = nxt[e]) { ... }
}
```

**边界与易错**：

- `belong[n] == 0` 说明 1 号点根本走不到 n 号点，输出 `-1`，别去建图。
- C++ 的 `priority_queue` 默认是**大**根堆，所以 `Node::operator<` 要反着写（`return cost > other.cost;`），或者改用 `greater<Node>`。写成正序就成了最短路跑成最长路。
- 懒删除里 `if (!vis[u])` 和 `if (vis[u]) continue;` 两种写法等价，但 `vis` 必须在入堆时/出堆时统一，混用会漏松弛。
- 叠加距离用 `int` 在这里够用（`INF = 1000000001`，路径和远小于它）；换题目时要看清边权上限，`n × maxw` 超 `2^31` 就得换 `long long`。
- 其实 DAG 上最短路可以按拓扑序一趟 `O(n + m)` 扫完，用 Dijkstra 只是省去证明 SCC 编号顺序，别以为必须用堆。

**自测**：`3 3`，边 `1→2 (4), 2→3 (5), 1→3 (100)`，输出 `9`（本次已运行）。再跑 `2 1` + 边 `2→1 (5)`：1 到不了 2，输出 `-1`。第二组抓的是「不可达分支」。

**复杂度**：tarjan + 缩点 `O(n + m)`，Dijkstra `O((n + m) log n)`；空间 `O(n + m)`。

---

## 七、Code07：软件安装（P2515）

**文件**：[Code07_SoftwareInstallation1.cpp](../cpp/class190/Code07_SoftwareInstallation1.cpp)、[Code07_SoftwareInstallation2.cpp](../cpp/class190/Code07_SoftwareInstallation2.cpp)

**关键观察**：先看依赖图的结构——每个物品**最多依赖一个**物品，所以每个点出度 ≤ 1（边从「被依赖者」指向「依赖者」）。出度 ≤ 1 的图，环只能是简单环，而且环上任意一个装不上就全装不上，所以**循环依赖的一批物品必须打包成一件**：重量相加、收益相加。缩点之后每个 SCC 仍然只有一个父亲，剩下的是一片森林；挂一个虚拟根 0 就变成一棵树，题目成了「树上的依赖背包」。

**关键一步**：树上背包如果按「子树合并」写是 `O(n·m²)`，这里用 **dfs 序 + 连续区间**压到 `O(n·m)`。先对缩点后的树做一次 dfs，把每个节点重编成 1..k 的序，同时记 `siz[i]`；这样 `i` 的子树恰好是 `[i, i+siz[i]-1]` 一段连续区间。于是 `dp[i][j]` = 「从序 `i` 开始、容量 `j` 的最大收益」，有两条转移：

```cpp
dp[i][j] = dp[i + siz[i]][j];                       // 不选 i：整棵子树跳过
if (j - weight[i] >= 0)
    dp[i][j] = max(dp[i][j], value[i] + dp[i + 1][j - weight[i]]);  // 选 i
```

「选 i」之后儿子们是「可选的」，正好由 `dp[i+1]` 接管，依赖关系自动满足。

**边界与易错**：

- 缩点时 `depend[i]` 在自己 SCC 内部的边要跳过（`scc1 != scc2` 才连），否则树上出环。
- 入度为 0 的 SCC 挂到虚拟根 0 上；`condense()` 要把 `head[0]` 也清掉（`*2` 里写的是 `i <= sccCnt` 带上 0，更稳）。
- `dfs()` 里用**新编号**下标存 `weight/value/siz`，不要和原图的点号混用。
- `dp[i + siz[i]][j]` 会读到 `dfnCnt + 1`，数组要多留一位且初值为 0；`i` 从 `dfnCnt` 倒着枚举保证右边先算好。
- 答案取 `dp[2][m]`：序 1 是虚拟根，序 2 才是第一个真节点；根不占容量。
- 容量 `m ≤ 500`、`n ≤ 100`，`dp[301][601]` 直接开成静态数组，别放栈上。

**自测**：`3 10`，重量 `5 5 5`，收益 `1 2 100`，依赖 `3 3 0`（1、2 依赖 3，3 无依赖）。装 3（5, 100）再装 2（5, 2）得 102，输出 `102`（本次已运行）。再跑循环依赖 `2 5` + 重量 `3 3` + 依赖 `2 1`：两件必须一起装，总重 6 > 5，输出 `0`。

**复杂度**：tarjan `O(n + m)`；树上背包 `O(sccCnt · m)`，这里 `m` 是背包容量；空间 `O(sccCnt · m)`。

---

## 八、Code08：糖果（P3275）

**文件**：[Code08_Candy1.cpp](../cpp/class190/Code08_Candy1.cpp)、[Code08_Candy2.cpp](../cpp/class190/Code08_Candy2.cpp)

**关键观察**：五种约束都能写成 `x[u] ≥ x[v] + w`，`w` 只取 0 或 1——这是差分约束，但边权只有两种值，于是最短路/最长路那套完全可以用缩点替掉。**同一 SCC 内所有点的值必须相等**（互相约束），只要 SCC 里出现一条权 1 的边，就要求 `x ≥ x + 1`，直接无解。没有这种边的话，缩点后的 DAG 上按拓扑序取最长路，得到的就是「每个人都取到的最小值」。

**关键一步**：先把 5 种约束统一成边，方向是最容易写反的地方：

| 输入 | 含义 | 加的边 |
| --- | --- | --- |
| `1 u v` | `x[u] == x[v]` | `u→v (0)` 和 `v→u (0)` 两条 |
| `2 u v` | `x[u] < x[v]` | `v→u (1)` |
| `3 u v` | `x[u] ≥ x[v]` | `v→u (0)` |
| `4 u v` | `x[u] > x[v]` | `v→u (1)` |
| `5 u v` | `x[u] ≤ x[v]` | `u→v (0)` |

然后 `condense()` 顺手判无解，再在 DAG 上 `dp[v] = max(dp[v], dp[u] + w)`，入度 0 的 SCC 取 1（每人至少一颗）。答案不是 `max(dp)`，而是 `Σ dp[scc] × sccSiz[scc]`——同一个 SCC 里所有人的糖数一样。

**边界与易错**：

- 判无解放在 `condense()` 里：`scc1 == scc2 && w > 0` 直接 `return false`，main 打印 `-1`。这时候缩点其实只做了一半，但答案已经确定，不用管新图。
- 答案要 `long long`：`n = 10⁵` 而 `dp` 最坏能到 `10⁵`（一条长链上的严格递增约束），乘积到 `10¹⁰`。
- 不用 SPFA 的原因：`P3275` 的边权非负且只有 0/1，拓扑序 DP 是确定性的 `O(n + m)`；SPFA 在正环判定上还要额外处理，慢且不稳。
- `op == 2` 与 `op == 4` 都是权 1，但方向相反（严格小于要反过来加边），这两个是最容易抄错的。
- 缩点前图可能不连通，tarjan 要对每个点都起一次。

**自测**：`3 3` + `1 1 2`（1 和 2 相等）、`2 2 3`（2 < 3）、`4 3 1`（3 > 1）。取 `x1 = x2 = 1, x3 = 2`，总计 4，输出 `4`（本次已运行）。再跑 `2 1` + `2 1 1`（要求 `x1 < x1`），输出 `-1`。

**复杂度**：建边 `O(k)`，tarjan + 缩点 `O(n + k)`，DP `O(n + k)`。总 `O(n + k)`，空间 `O(n + k)`（一次约束最多加两条边，所以数组开 `2k`）。

---

## 九、Code09：杀人游戏（P4819）

**文件**：[Code09_KillingGame1.cpp](../cpp/class190/Code09_KillingGame1.cpp)、[Code09_KillingGame2.cpp](../cpp/class190/Code09_KillingGame2.cpp)

**关键观察**：这题不问路径，只问「最少要问多少次」。问一个 SCC 里任意一个人，就能顺着他知道的人把整个 SCC 推出来（SCC 内部互达、信息可传递），所以**只有入度为 0 的 SCC 需要主动开口**——入度非 0 的 SCC 一定有别人能推出它。设入度 0 的 SCC 有 `z` 个，那最坏情况下要问 `z` 次，概率就是 `1 - z/n`。

再想一步：能不能少问一次？可以，当存在一个「孤立」的入度 0 的 SCC——大小为 1、且它的**每个**后继 SCC 入度都 > 1。这样别的 SCC 问下来就能把它推出来，于是最后剩下它自己不用问。只可能省一次，因为「最后没被推出的那个」只有一个。

**关键一步**：把「孤立」写成三条判断，全满足才减一：

```cpp
static bool isolated(int i) {
    if (indegree[i] > 0 || sccSiz[i] > 1) return false;  // 必须是单点、无入边
    if (head[i] == 0) return true;                       // 出度为 0，天然孤立
    for (int e = head[i]; e > 0; e = nxt[e])
        if (indegree[to[e]] == 1) return false;          // 有唯一的爹，删了它就没了
    return true;
}
```

缩点同样要**去重边**（`(scc1, scc2)` 打包排序），否则重边会让 `indegree` 虚高，一个本来入度 1 的 SCC 被当成入度 2，孤立判定就错了。

**边界与易错**：

- `indegree` 必须数去重后的边，这是本题最容易埋的坑，因为判定用了 `indegree[v] == 1` 这种精确比较。
- 孤立判定里 `sccSiz[i] > 1` 就不行：大小 > 1 的 SCC 问一个人问不全（虽然强连通，但你不知道问到的这个人是不是杀手，题目的爆炸条件让他不敢多问）。
- 概率用 `double` 算再 `printf("%.6f")`：`1 - z/n` 直接算会有精度抖动，`0.6666666...` 打出来是 `0.666667`。
- 至少要保证 `z ≥ 0`：孤立的那个本来就计入 `z`，减一是安全的。
- `n = 1` 时 `z = 1`，孤立判定（单点、无入边、无出边）成立，`z` 减成 0，输出 `1.000000`——「只有一个人，肯定是杀手」，符合直觉。

**自测**：`3 2` + 边 `1→2, 2→3`：三个单点 SCC，入度 0 的只有 `{1}`，但它后继 2 的入度是 1，不是孤立，所以 `z = 1`，输出 `0.666667`（本次已运行）。再跑 `4 2` + 边 `1→2, 3→2`：入度 0 的是 `{1}、{3}、{4}`（`z = 3`），`{1}` 的后继 2 入度为 2 且 `{1}` 是单点 → 孤立成立，`z` 减到 2，输出 `0.500000`。

**复杂度**：tarjan `O(n + m)`，排序去重 `O(m log m)`，统计 `O(n + m)`。空间 `O(n + m)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 数组定义 | `public static int[] a = new int[MAXN]` → `inline static int a[MAXN];`。C++17 的 inline 变量可以在类内定义，不用类外再写一遍；`5×10⁵` 级的数组必须放静态区，放栈上必炸。 |
| `long` 的宽度 | Java 的 `long` 是 64 位，C++ 在 Windows/MSVC/MinGW 上 `long` 只有 32 位。Code05/Code09 的 `(long) scc1 << 32` 必须写成 `(long long) scc1 << 32`。 |
| 无符号右移 | Java 的 `>>>` 没有直接对应物。打包 `(scc1, scc2)` 时把低 32 位强转 `(unsigned int)` 再按位或，取出来用 `& 0xffffffffLL`。 |
| 递归深度 | Java 默认线程栈 512KB~1MB，C++ 在 Windows 上默认 1MB，`10⁵` 级深链都会崩。本集两个出路：改成迭代 `tarjan2`，或加 `-Wl,--stack,268435456`。 |
| 堆 | Java 用 `PriorityQueue<>(comparator)`，C++ 用 `priority_queue<T>` 并给 `T` 写 `operator<`；注意 C++ 默认是**大**根堆，比较符要反着写。 |
| 迭代 tarjan 的栈 | Java 里 `int[][] stack = new int[MAXN][3]`，C++ 直接 `int stackArr[MAXN][3]`，或者拆成几个平行数组。 |
| 输入 | Java 的手写 `FastReader` / `StreamTokenizer` → `ios::sync_with_stdio(false); cin.tie(nullptr);`，Code09 的 `*2` 用的是 `scanf`。 |
| 关键字 | `union`、`new`、`delete`、`template` 在 C++ 是关键字做不了方法名——本集没有 `union`，但下一集 Code06 就有，要改名。 |
| 布尔数组 | Java `boolean[] isBar` 默认 `false`，C++ `static bool isBar[MAXN]` 也是零初始化，行为一致。 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 环境：Windows，`../toolchain/w64devkit/bin/g++.exe`，参数 `-std=c++17 -O2 -Wall -Wl,--stack,268435456`，`TMP` 指到 `./tmpdir/tmp`（w64devkit 的 cc1plus 要在 `TMP` 下建临时文件，默认的 `%TEMP%` 可能没权限）。
- 编译：`cpp/class190/` 下 18 个文件全部 `0 warning`、`exit 0`：
  `Code01_CondenseTopo1/2`、`Code02_PickMushroom1/2`、`Code03_RobberyPlan1/2`、`Code04_OptimalTrade1/2`、`Code05_MaximumSemi1/2`、`Code06_MinimumTime1/2`、`Code07_SoftwareInstallation1/2`、`Code08_Candy1/2`、`Code09_KillingGame1/2`。
- 本集没有 `tests.cpp`，自测一律喂 stdin 跑各自的 `main`，`*1` 与 `*2` 喂同一份输入对比。

| 题 | 输入 | `*1` 输出 | `*2` 输出 | 手算 |
| --- | --- | --- | --- | --- |
| Code01 | 6 点 6 边，权 1..6，`1→2,2→3,3→1,3→4,4→5,5→6` | 21 | 21 | 21 |
| Code02 | 2 点 2 边，`init=10, rec=0.6` 互指 | 40 | 40 | 40（每边 20） |
| Code02 | `rec=0.7` 的两点图 | 24 | 24 | 24（10+7+4+2+1） |
| Code02 | 单边 `init=7, rec=0` | 7 | — | 7 |
| Code03 | 4 点，钱 1..4，`1→2→3→1`、`3→4`，酒吧 {4} | 10 | 10 | 10 |
| Code04 | 3 点，价 4 2 6，`1→2,2→3,1→3` | 4 | 4 | 4 |
| Code04 | 2 点 0 边 | 0 | — | 0（不可达） |
| Code05 | 4 点 4 边 `1→2,2→1,2→3,3→4`，x=100 | 4 / 1 | 4 / 1 | 4 / 1 |
| Code06 | 3 点，`1→2(4),2→3(5),1→3(100)` | 9 | 9 | 9 |
| Code06 | `2 1` + `2→1(5)` | -1 | — | -1（不可达） |
| Code07 | 3 件，w=5,5,5，v=1,2,100，dep=3,3,0，m=10 | 102 | 102 | 102（3+2 号） |
| Code07 | 循环依赖 1↔2，w=3+3，m=5 | 0 | — | 0（装不下） |
| Code08 | 3 人，`1 1 2`、`2 2 3`、`4 3 1` | 4 | 4 | 4 |
| Code08 | `2 1` + `2 1 1` | -1 | — | -1（x1<x1） |
| Code09 | 3 点 `1→2→3` | 0.666667 | 0.666667 | 1-1/3 |
| Code09 | 4 点 `1→2,3→2` | 0.500000 | — | 1-2/4 |

- 深链压测（`n = 10⁵` 的单链，每人 1 块、酒吧在最末）：`Code03_RobberyPlan1`（迭代）输出 `100000`；`Code03_RobberyPlan2`（递归）加 `-Wl,--stack,268435456` 也输出 `100000`。把 `Code03_RobberyPlan2` 单独用**不带**栈参数的命令重新编译再跑同一份输入，进程退出码 `-1073741571`（即 `0xC00000FD`，STATUS_STACK_OVERFLOW）——这就是本集统一加大栈的原因。
- 未跑到的部分：`*1` 里保留的递归 `tarjan1` 没有被 main 调用（`*1` 走 `tarjan2`，`*2` 走递归版），两条路径合起来是全覆盖的，但「同一文件里两份 tarjan 互相对拍」这件事没做，只做了 `*1` 与 `*2` 之间的结果对比。
- 待核实：Code02 的 `(int)(rec * 10)` 依赖浮点乘法的舍入，本机 `0.7` 得到 `7`、`0.6` 得到 `6`，但没在多编译器/多优化级别下验证；稳妥写法是读字符串或 `(int)(rec * 10 + 0.5)`。

</details>
