# 190【必备】缩点与 DAG 上的动态规划

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

本集 9 道题，一条主线：**先用 Tarjan 把有向图缩成 DAG，再在 DAG 上做 DP / 最短路 / 背包**。
缩点之后「环上可以白嫖」的性质全变成「一个点可以重复拿」，DAG 上就不再有后效性，DP 就能顺着拓扑序推。
另外每个原文件都给了两套 Tarjan：`tarjan1`（递归）和 `tarjan2`（手写栈迭代，讲解 118 的技巧），java 版 main 里实际调的是迭代版。

---

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 备注 |
|---|---|---|---|
| 缩点 + DAG 上 DP 模版 | 洛谷 P3387 | [Code01_CondenseTopo1.cpp](../cpp/class190/Code01_CondenseTopo1.cpp) / [2](../cpp/class190/Code01_CondenseTopo2.cpp) | 1 版含 topo() 与 dpOnDAG() 两种写法 |
| 采蘑菇 | 洛谷 P2656 | [Code02_PickMushroom1.cpp](../cpp/class190/Code02_PickMushroom1.cpp) / [2](../cpp/class190/Code02_PickMushroom2.cpp) | SCC 内部边收等比数列 |
| 抢掠计划 | 洛谷 P3627 | [Code03_RobberyPlan1.cpp](../cpp/class190/Code03_RobberyPlan1.cpp) / [2](../cpp/class190/Code03_RobberyPlan2.cpp) | 点权缩点 + 终点是酒吧 |
| 最优贸易 | 洛谷 P1073 | [Code04_OptimalTrade1.cpp](../cpp/class190/Code04_OptimalTrade1.cpp) / [2](../cpp/class190/Code04_OptimalTrade2.cpp) | SCC 内最低买最高卖 |
| 最大半连通子图 | 洛谷 P2272 | [Code05_MaximumSemi1.cpp](../cpp/class190/Code05_MaximumSemi1.cpp) / [2](../cpp/class190/Code05_MaximumSemi2.cpp) | 缩点后求最长链 + 方案数，要边去重 |
| 缩点最短路 | 洛谷 P2169 | [Code06_MinimumTime1.cpp](../cpp/class190/Code06_MinimumTime1.cpp) / [2](../cpp/class190/Code06_MinimumTime2.cpp) | 缩点后 Dijkstra |
| 软件安装 | 洛谷 P2515 | [Code07_SoftwareInstallation1.cpp](../cpp/class190/Code07_SoftwareInstallation1.cpp) / [2](../cpp/class190/Code07_SoftwareInstallation2.cpp) | 缩点成树 + 树上背包 |
| 糖果 | 洛谷 P3275 | [Code08_Candy1.cpp](../cpp/class190/Code08_Candy1.cpp) / [2](../cpp/class190/Code08_Candy2.cpp) | 差分约束转 DAG 上 DP |
| 杀人游戏 | 洛谷 P4819 | [Code09_KillingGame1.cpp](../cpp/class190/Code09_KillingGame1.cpp) / [2](../cpp/class190/Code09_KillingGame2.cpp) | 入度为 0 的 SCC 数，孤立点减一 |

文件命名规则：`1` = Java 版（含递归 + 迭代两套 tarjan），`2` = 原 java 文件里那份被注释掉的 C++ 提交版（只有递归 tarjan），都还原成了可编译的 .cpp。

---

## 本节要点

**一、Tarjan 的骨架（所有题共用）**

```
dfn[u] = low[u] = ++cntd;
sta[++top] = u;
遍历 u 的边 u->v：
  v 没访问过：tarjan(v); low[u] = min(low[u], low[v]);
  v 访问过但 belong[v] == 0（还在栈里）：low[u] = min(low[u], dfn[v]);
dfn[u] == low[u] 时弹栈，弹到 u 为止，这一批属于同一个 SCC。
```

- **必须有 `belong[v] == 0` 这个判断**：已经出栈的点属于别的 SCC，不能再拿它的 dfn 更新 low。
- **SCC 编号天然是反拓扑序**：sink 先出栈，编号小。所以后面 `for (u = sccCnt; u >= 1; u--)` 就是拓扑序，不需要再排一次。这是本集所有 DP 都不用拓扑排序的根本原因。

**二、缩点的固定动作**

```
cntg = 0;                        // 边表清零
for (i = 1..sccCnt) head[i] = 0; // 只清 1..sccCnt（还有虚拟根 0 的题要清到 0）
for 每条原边 (a[i] -> b[i]) {
    s1 = belong[a[i]], s2 = belong[b[i]];
    if (s1 != s2) addEdge(s1, s2);
}
```

**三、手写栈迭代版 tarjan 的三状态**

`status = -1` 刚进点（初始化 dfn/low、入栈、取第一条边）；`status = 0` 从儿子回来（用 low[儿子] 更新 low[u]）；`status = 1` 走的是一条已访问过的边（用 dfn[v] 更新 low[u]，且要求 belong[v] == 0）。出边遍历完后判 `dfn[u] == low[u]` 弹栈。

**四、为什么本集要这么多次提到「C++ 递归能过」**

java 默认栈很小，深链直接 StackOverflowError；C++ 在 Luogu（Linux，栈 8MB+）能过，但 **Windows 默认只有 1MB**。
实测：`Code09_KillingGame2`（递归版）跑 10^5 长链，本机直接 `STATUS_STACK_OVERFLOW (0xC00000FD)`；加 `-Wl,--stack,67108864` 后输出正确。
所以本地测深链数据，要么加链接参数，要么直接用 `1` 版的迭代 tarjan。

---

## 一、缩点 + DAG 上 DP 模版（Code01_CondenseTopo）

**题意**：n 点 m 边有向图，每点非负点权。一条路径上重复经过的点只算一次权，求最大点权和。

**核心思想**：同一个 SCC 里的点互相可达，走进去可以全部拿完，所以先把 SCC 内的点权加成 `sum[scc]`，缩成 DAG，问题变成「DAG 上最大权路径」。DAG 上按拓扑序转移即可。

**状态定义**：`dp[scc]` = 以某个入度 0 的 SCC 为起点走到 scc 时的最大点权和（含 scc 自身的 sum）。

**转移**：
- 入度 0 的 SCC：`dp[u] = sum[u]`
- 对边 u -> v：`dp[v] = max(dp[v], dp[u] + sum[v])`

原文件给了两种写法，答案一样：`topo()` 用队列真拓扑排序；`dpOnDAG()` 直接 `for (u = sccCnt; u >= 1; u--)`，借 SCC 编号的反拓扑序。

```cpp
static int dpOnDAG() {
    for (int u = sccCnt; u > 0; u--) {
        if (indegree[u] == 0) dp[u] = sum[u];
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            dp[v] = max(dp[v], dp[u] + sum[v]);
        }
    }
    int ans = 0;
    for (int u = 1; u <= sccCnt; u++) ans = max(ans, dp[u]);
    return ans;
}
```

**复杂度**：O(n + m)。

**易错点**：
- `belong[v] == 0` 判「在栈里」，漏了就错。
- 缩点后 DP 的初始值只在**入度 0**的 SCC 上设，别全设 0 后再加，会重复加。
- `dp` 数组在两种写法里都要重新清零 / 重新初始化（topo 会改 indegree）。

---

## 二、采蘑菇（Code02_PickMushroom）

**题意**：每条边有 (初始收益 init, 恢复系数 rec, 一位小数)。重复走同一条边，收益按 init、init·rec、init·rec² … 递减到 0。从 s 出发，求最大总收益。

**核心思想**：
- 同一个 SCC 内，边可以**无限绕**，所以这条边的全部收益是一个等比数列，一次收干净：`while (val > 0) { sum[scc] += val; val = val * rec / 10; }`
- SCC 之间的边只走一次，直接挂初始收益做边权。

**状态定义**：`dp[scc]` = 从 s 所在 SCC 走到 scc 的最大收益；`sum[scc]` = 该 SCC 内所有边能榨出的收益总和。

**转移**：`dp[v] = max(dp[v], dp[u] + w(u,v) + sum[v])`，反拓扑序推；答案取所有 dp 的最大值（可以在任意点停）。

```cpp
for (int i = 1; i <= m; i++) {
    int scc1 = belong[a[i]], scc2 = belong[b[i]];
    if (scc1 > 0 && scc2 > 0) {
        int val = init[i], rec = recover[i];
        if (scc1 == scc2) {                       // SCC 内部边：无限绕
            while (val > 0) { sum[scc1] += val; val = val * rec / 10; }
        } else {
            addEdge(scc1, scc2, val);             // 跨 SCC：只走一次
        }
    }
}
```

**复杂度**：O(n + m)，等比求和最多几次就归零（rec ≤ 0.8）。

**易错点**：
- `recover` 读成 double 再 `(int)(rec*10)` 存整数，别当成整数读。
- dp 初值必须是 -INF，不能是 0，否则到不了的 SCC 会被当成 0 收益参与取 max。
- tarjan 只从 s 出发，别的分量 `belong == 0`，缩点时要判掉，否则 head[0] 会被污染。

---

## 三、抢掠计划（Code03_RobberyPlan）

**题意**：n 城 m 条**有向**路，每城有钱数。从 s 出发，在任意一个「有酒吧」的城市结束，重复经过只收一次钱，求最大收益（保证有解）。

**核心思想**：SCC 内所有城市都能走到，钱全收；缩点后在 DAG 上求「从 s 出发的最大点权和路径」，终点限制在有酒吧的 SCC。

**状态定义**：`sum[scc]` 钱总和，`hasBar[scc]` 该 SCC 里有没有酒吧；`dp[scc]` 到达 scc 的最大收益。

**转移**：`dp[belong[s]] = sum[belong[s]]`，其余 -INF；`dp[v] = max(dp[v], dp[u] + sum[v])`；答案只在 `hasBar` 的 SCC 上取 max。

```cpp
dp[belong[s]] = sum[belong[s]];
for (int u = sccCnt; u > 0; u--) {
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        dp[v] = max(dp[v], dp[u] + sum[v]);
    }
}
int ans = 0;
for (int u = 1; u <= sccCnt; u++)
    if (hasBar[u]) ans = max(ans, dp[u]);
```

**复杂度**：O(n + m)，n、m ≤ 5·10^5，必须用迭代 tarjan 或加大栈。

**易错点**：
- `sum` / `hasBar` 每开一个新 SCC 都要先清零，别在弹栈循环里累加到上一个分量上。
- 起点 s 可能不在 1 号点，缩点后要从 `belong[s]` 起。
- 5·10^5 的 `int stack[MAXN][3]` 约 6MB，必须放静态区，放栈上必崩。

---

## 四、最优贸易（Code04_OptimalTrade）

**题意**：n 城各有水晶球价格，m 条路（op=1 单向，op=2 双向）。从 1 号城走到 n 号城，途中买入一次、之后卖出一次，求最大差价；1 到不了 n 输出 0。

**核心思想**：同一个 SCC 内可以随便逛，所以「在这个 SCC 内买」一定是买最便宜的，「卖」一定是卖最贵的。缩点后 DAG 上同时维护两个量：走到当前 SCC 为止的**最低买入价** `premin`，和**最大差价** `dp`。

**状态定义**：`sccMin[scc]`、`sccMax[scc]`；`premin[scc]` = 从起点到 scc 沿途见过的最低买入价；`dp[scc]` = 在 scc 卖出的最大差价。

**转移**（注意顺序：先更新 premin，再用它算 dp）：
```
premin[v] = min(premin[v], min(premin[u], sccMin[v]));
dp[v]     = max(dp[v], max(dp[u], sccMax[v] - premin[v]));
```

```cpp
int st = belong[1];
premin[st] = sccMin[st];
dp[st] = sccMax[st] - sccMin[st];
for (int u = sccCnt; u > 0; u--) {
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        premin[v] = min(premin[v], min(premin[u], sccMin[v]));
        dp[v] = max(dp[v], max(dp[u], sccMax[v] - premin[v]));
    }
}
```

**复杂度**：O(n + m)。

**易错点**：
- **顺序不能反**：先算 `sccMax[v] - premin[v]` 必须用更新后的 premin，反了会漏掉「在 v 里买、v 里卖」。
- 双向边是 2m 条，链式前向星的 `nxt`/`to` 要开 `MAXM << 1`。
- 先判 `belong[n] == 0`（1 到不了 n）直接输出 0，不要进缩点和 DP。
- tarjan 从 1 出发，别从 1..n 全跑，那样 `belong[n] != 0` 判断就失效了。

---

## 五、最大半连通子图（Code05_MaximumSemi）

**题意**：两点 u、v 只要一方能到另一方就叫半连通；任意两点半连通的子图是半连通图。求最大半连通子图的点数，以及这样的子图个数（对 x 取余）。

**核心思想**：缩点后 DAG 上的半连通子图就是**一条链**（链上任两点都单向可达），链上每个 SCC 的所有点都要算进去。所以在 DAG 上求「最大点权和的最长链」+「方案数」。**重边必须去重**，否则同一对 SCC 之间的多条边会把方案数重复累加。

**状态定义**：`dpSum[scc]` = 以 scc 结尾的最长链点数；`dpCnt[scc]` = 达到该点数的方案数。

**转移**：入度 0 时 `dpSum = sccSiz, dpCnt = 1`；边 u -> v：
- `dpSum[v] < dpSum[u] + sccSiz[v]` → 覆盖
- 相等 → `dpCnt[v] += dpCnt[u]`

```cpp
edgeArr[++cnte] = ((long long) scc1 << 32) | (unsigned int) scc2;
sort(edgeArr + 1, edgeArr + cnte + 1);
long long pre = 0, cur;
for (int i = 1; i <= cnte; i++) {
    cur = edgeArr[i];
    if (cur != pre) {
        int s1 = (int)(cur >> 32), s2 = (int)(cur & 0xffffffffLL);
        indegree[s2]++; addEdge(s1, s2); pre = cur;
    }
}
```

**复杂度**：O(n + m log m)，瓶颈是给缩点后的边排序。

**易错点**：
- 去重：把 `(s1, s2)` 压成 `s1 << 32 | s2` 排一遍，`pre` 初值取 0（SCC 编号从 1 起，安全）。
- `>>> 32` 在 C++ 里就是 `>> 32`，但低 32 位要强转 `unsigned int` 再或，否则高位可能带符号；取 s2 时用 `& 0xffffffffLL`。
- java 版 `condense()` 没重置 `cnte`（静态初值 0，只跑一组没事），C++ 版补了 `cnte = 0`，多次调用更安全。
- 最后统计答案时，点数相等要 `ans2 = (ans2 + dpCnt[i]) % x`，别覆盖。

---

## 六、缩点最短路（Code06_MinimumTime）

**题意**：n 点 m 边非负边权有向图，同一个 SCC 内两点互相到达的代价视为 0。求 1 到 n 的最小边权和，不可达输出 -1。

**核心思想**：SCC 内部代价 0 这个条件，在缩点时自动消化掉了 —— 内部边根本不进新图。缩点建 DAG 后跑堆优化 Dijkstra。

**状态定义**：`dist[scc]` = 从 1 所在 SCC 到该 SCC 的最短路。

```cpp
struct Node { int x, cost; bool operator<(const Node &o) const { return cost > o.cost; } };
// 小根堆：把比较符反过来写
dist[belong[1]] = 0; heap.push({belong[1], 0});
while (!heap.empty()) {
    Node cur = heap.top(); heap.pop();
    int u = cur.x, d = cur.cost;
    if (!vis[u]) {
        vis[u] = true;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e], w = weight[e];
            if (!vis[v] && dist[v] > d + w) { dist[v] = d + w; heap.push({v, dist[v]}); }
        }
    }
}
```

**复杂度**：O((n + m) log n)。

**易错点**：
- `priority_queue` 默认大根堆，`operator<` 里要写成 `cost > other.cost` 才是小根堆（或者用 `greater<>` 配 pair）。
- `Node` 结构体要定义在承载 `priority_queue` 的 struct 之外，否则 `inline static priority_queue<Node>` 找不到类型。
- 只从 1 跑 tarjan，`belong[n] == 0` 就输出 -1，别去缩点。

---

## 七、软件安装（Code07_SoftwareInstallation）

**题意**：n 个物品，背包容量 m，每个物品有重量 w、收益 v、至多一个依赖 depend（不装依赖不能装它）。**循环依赖**的一批物品必须一起装或一起不装。求最大收益。0 ≤ n ≤ 100，0 ≤ m ≤ 500。

**核心思想**：每个点最多一条依赖边 → 缩点后是**森林**。SCC 内整批当一个大物品（重量、收益都相加）。缩点后把入度 0 的 SCC 挂到虚拟根 0 上变成一棵树，跑讲解 079 的「树上背包最优解」：按先根遍历编号，子树是一段连续区间，`dp[i][j]` 表示从 dfs 序 i 号点开始的子树、容量 j 的最大收益。

**状态定义**：`dp[i][j]`，i 是 dfs 序编号。

**转移**：
```
不选 i：dp[i][j] = dp[i + siz[i]][j]        // 整棵子树跳过
选 i  ：dp[i][j] = max(dp[i][j], value[i] + dp[i + 1][j - weight[i]])
```

```cpp
int dfs(int u) {
    int i = ++dfnCnt;
    siz[i] = 1; weight[i] = wsum[u]; value[i] = vsum[u];
    for (int e = head[u]; e > 0; e = nxt[e]) siz[i] += dfs(to[e]);
    return siz[i];
}
// 倒序推：dp[i] 依赖 dp[i+1] 和 dp[i+siz[i]]
for (int i = dfnCnt; i >= 2; i--)
    for (int j = 1; j <= m; j++) {
        dp[i][j] = dp[i + siz[i]][j];
        if (j - weight[i] >= 0)
            dp[i][j] = max(dp[i][j], value[i] + dp[i + 1][j - weight[i]]);
    }
return dp[2][m];
```

**复杂度**：O(nm)。

**易错点**：
- 虚拟根 0 也占一个 dfs 序号，所以答案取 `dp[2][m]`（1 号是虚拟根）。
- `dp[i + siz[i]]` 是「跳过整棵子树」的下标，别写成 `dp[i+1]`。
- 缩点后一定要清 `head[0]`（C++ 版清 0..sccCnt），虚拟根会挂很多孩子。
- 依赖成环时缩点把环消掉了，所以不会出现「图里有环还当树做」的错。

---

## 八、糖果（Code08_Candy）

**题意**：n 个人每人至少 1 颗糖，k 条约束，5 种：`=`、`<`、`>=`、`>`、`<=`。无解输出 -1，否则输出最少糖果总数。n、k ≤ 10^5。

**核心思想**：这是差分约束（求最长路），但边权只有 0/1，**缩点后在 DAG 上直接 DP 比 SPFA 稳**（不会 TLE，也不需要判正环）。判无解的方式变成：同一个 SCC 里出现「严格大于」的边 → 矛盾。建图对应关系：
- `u == v`：两条 0 权边
- `u < v`：v -> u 权 1
- `u >= v`：v -> u 权 0
- `u > v`：v -> u 权 1
- `u <= v`：v -> u 权 0

**状态定义**：`dp[scc]` = 该 SCC 里每人至少多少颗糖。

**转移**：入度 0 的 SCC `dp = 1`；边 u -> v 权 w：`dp[v] = max(dp[v], dp[u] + w)`。答案 `Σ dp[scc] · sccSiz[scc]`，用 long long。

```cpp
for (int i = 1; i <= m; i++) {
    int s1 = belong[a[i]], s2 = belong[b[i]], w = c[i];
    if (s1 == s2 && w > 0) return false;   // SCC 内必须相等，出现 > 就无解
    if (s1 != s2) { indegree[s2]++; addEdge(s1, s2, w); }
}
for (int u = sccCnt; u > 0; u--) {
    if (indegree[u] == 0) dp[u] = 1;
    for (int e = head[u]; e > 0; e = nxt[e])
        dp[v] = max(dp[v], dp[u] + weight[e]);
}
```

**复杂度**：O(n + m)。

**易错点**：
- `u < v` 的方向是 **v -> u**（v 至少比 u 多 1），方向反了答案全错。
- SCC 内出现 1 权边直接 -1，这就是「正环」的等价判法。
- 答案是 `dp[i] * sccSiz[i]` 求和，int 会溢出（n、k = 10^5 时总量上 10^10 级别）。
- 5 种 op 里 op==1 要建两条边。

---

## 九、杀人游戏（Code09_KillingGame）

**题意**：n 人里恰好一个杀手。m 条单向「知晓」关系，可传递。盘问一个人能得到他的身份和他知晓的所有人；盘问到杀手就炸。用最优策略，求「杀手不爆炸还被揪出来」的概率，保留 6 位小数。

**核心思想**：
- 一个 SCC 问一个人就全知道，所以只需盘问每个**入度 0** 的 SCC：`inZero` 个。
- 最优策略会**最后一个**才去问某个「孤立」的 SCC —— 如果前面的都不是杀手，那最后一个必然是杀手，不用问就能确定。
- 「孤立」的定义：单点、入度 0、并且它的所有直接后继入度都 > 1（这样后继会被别的分量问出来）。
- 答案 = `1 - (inZero - 有孤立点 ? 1 : 0) / n`。

```cpp
static bool isolated(int i) {
    if (indegree[i] > 0 || sccSiz[i] > 1) return false;
    if (head[i] == 0) return true;
    for (int e = head[i]; e > 0; e = nxt[e])
        if (indegree[to[e]] == 1) return false;
    return true;
}
```

**复杂度**：O(n + m)，另加一次边排序去重。

**易错点**：
- 缩点后的边要去重（`edgeArr` 排序 + `pre` 比对），重边会让 `indegree` 虚高，影响「孤立」判定。
- `isolated` 只看**一个**就够，找到就 `break`，最多减 1。
- n = 1、m = 0 时概率是 1.000000，别把 `inZero` 减成负数。
- 输出用 `printf("%.6f\n")`，别用 cout 默认精度。

---

## 正确性验证

本机（g++ 16.2.0，w64devkit，`-std=c++17 -Wall -O2`）做了三组验证：

1. **随机对拍**（`tests/tests.cpp`，暴力 vs 正解）
   - Code01：300 组随机小图（n ≤ 6，m ≤ 10），暴力在 `(mask, last)` 状态上做 BF 松弛；`dpOnDAG()` 与 `topo()` 都 PASS。
   - Code05：300 组随机图（n ≤ 5，m ≤ 12），暴力枚举子集 + Floyd 可达性判半连通；PASS。
   - Code08：200 组随机约束（n ≤ 3），暴力枚举每人 1..6 颗糖；PASS。
2. **手造用例**（1 版与 2 版输出逐一对齐，共 29 条）
   - Code02：单边 10、双向环 36、rec=0 时 7；Code03：30+70=100；Code04：5 / 97 / 不可达 0；
   - Code06：7 / 不可达 -1；Code07：7 / 循环依赖 3；Code09：0.500000 / 1.000000 / 0.666667。
3. **深链压测**
   - Code01：10000 长链 → 10000（递归 tarjan 在 1MB 栈下刚好扛住）。
   - Code03：200000 长链 → 200000（迭代 tarjan，稳）。
   - Code09：100000 长链 → 0.999990（迭代版 PASS；递归版 2 号文件在默认 1MB 栈上 0xC00000FD，加 `-Wl,--stack,67108864` 后 PASS）。

---

## 本集小结

- 缩点题的通用套路：**tarjan 求 SCC → 内部信息（点权和 / 边收益 / 最大最小值）先合并到一个点上 → 只保留跨 SCC 的边 → DAG 上按 SCC 编号倒序 DP**。
- SCC 编号就是反拓扑序，省掉一次拓扑排序，这是本集 9 道题里 7 道题都能「一遍 for 推完」的原因。
- 卡在「有环」上的最优化问题，先想能不能缩点：环里能白嫖的东西（重复走的收益、任意买卖、免费互通）缩成一个点之后就没了后效性。
- 差分约束也不一定非要 SPFA：边权只有 0/1 时，缩点 + DAG 上 DP 又稳又快，判环就是看「SCC 内有没有正权边」。
- 缩点后可能出现重边，凡是需要数方案数、判入度的题（P2272、P4819），都要先去重。
- 递归 tarjan 在 Windows 默认 1MB 栈上靠不住，深链一律用 `tarjan2` 迭代版，或者链接时加 `-Wl,--stack,67108864`。