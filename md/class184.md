# 184【挺难】静态点分治-下

> 视频：[算法讲解184（B站 · 左程云）](https://www.bilibili.com/video/BV1EhSvBXE4r)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 静态点分治（下）：点分治套树形背包、按颜色分段 + 线段树、单调队列、支配点对、字符串哈希，A 组国赛偏难部分

**本集解决什么**：183 把点分治的骨架讲完了——每层只统计「跨过分治中心」的路径／点集，落在同一子树里的用容斥剔掉。184 不动这个骨架，换的是「跨中心这一步怎么合并」：颜色闭包用 BFS 生长、路径权按颜色分段用两棵线段树、快递员只往一棵子树下降、树上购物把块拉平成树上依赖背包、最大中位数先二分再上单调队列、支配点对先把候选裁到 $O(n\log n)$ 再离线、模式字符串用哈希 + 按模 $m$ 余数计数。另外两条工程习惯反复出现：递归改迭代（$n=2\times10^5$ 必爆栈）、按秩处理（不排序合并那一步就退化）。

**先学什么**：PPT 第 1 页原文：「上节课讲述 静态点分治的原理、模版题目、容斥题型；本节课讲述 静态点分治的更多题目，结合很多算法和数据结构；下节课讲述 点分树、动态点分治」。本集 PPT 没写「前置知识」行，按上节课的表述前置就是 [183 静态点分治-上](../notes/class183.html)。题内还用 [110 线段树专题1-线段树原理和代码详解](../notes/class110.html)（Code02 的区间最值）、多重背包二进制分组（Code04）、单调队列（Code05）。

## 题目目录

- [Code01：首都（JOI2020）](#p1)
- [Code02：树的难题（BJOI2017）](#p2)
- [Code03：快递员](#p3)
- [Code04：树上购物](#p4)
- [Code05：最大中位数路径（CF150E）](#p5)
- [Code06：支配点对距离](#p6)
- [Code07：模式字符串（SDOI2016）](#p7)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_Capital1.cpp](../cpp/class184/Code01_Capital1.cpp) / [Code01_Capital2.cpp](../cpp/class184/Code01_Capital2.cpp) | [P7215](https://www.luogu.com.cn/problem/P7215) | ACM；java 版 / 作者 C++ 版 |
| [Code02_Difficult1.cpp](../cpp/class184/Code02_Difficult1.cpp) / [Code02_Difficult2.cpp](../cpp/class184/Code02_Difficult2.cpp) | [P3714](https://www.luogu.com.cn/problem/P3714) | ACM |
| [Code03_Courier1.cpp](../cpp/class184/Code03_Courier1.cpp) / [Code03_Courier2.cpp](../cpp/class184/Code03_Courier2.cpp) | [P4886](https://www.luogu.com.cn/problem/P4886) | ACM |
| [Code04_Shopping1.cpp](../cpp/class184/Code04_Shopping1.cpp) / [Code04_Shopping2.cpp](../cpp/class184/Code04_Shopping2.cpp) | [P6326](https://www.luogu.com.cn/problem/P6326) | ACM |
| [Code05_Freezing1.cpp](../cpp/class184/Code05_Freezing1.cpp) / [Code05_Freezing2.cpp](../cpp/class184/Code05_Freezing2.cpp) | [CF150E](https://www.luogu.com.cn/problem/CF150E)（[CF 原站](https://codeforces.com/problemset/problem/150/E)） | ACM |
| [Code06_TreeDistance1.cpp](../cpp/class184/Code06_TreeDistance1.cpp) / [Code06_TreeDistance2.cpp](../cpp/class184/Code06_TreeDistance2.cpp) | [P9678](https://www.luogu.com.cn/problem/P9678) | ACM；$m$ 到 $10^6$，$n=2\times10^5$，要加栈 |
| [Code07_ModeString1.cpp](../cpp/class184/Code07_ModeString1.cpp) / [Code07_ModeString2.cpp](../cpp/class184/Code07_ModeString2.cpp) | [P4075](https://www.luogu.com.cn/problem/P4075) | ACM；多组数据 |
| [tests.cpp](../cpp/class184/tests.cpp) | — | `#define NO_MAIN` 后 include 全部 14 份实现，7 题随机对拍 |

每题的 `*2.cpp` 都是原 java 文件里被注释掉的那段作者 C++ 代码，还原成可编译版本；逻辑与 `*1` 相同，差别只在写法（迭代栈 / 结构体 / 手写快排），正文里只在有影响的地方点一句。

---

## 一、Code01：首都（JOI2020）

**关键观察**：合法的连通区有一个强性质——**颜色成组出现**。区内出现颜色 $c$，那么颜色 $c$ 的所有点在区内必须一个不少（否则区外还有 $c$，违规）。于是「包含点 $u$ 的最小合法连通区」是唯一确定的：从 $u$ 出发，把「已出现颜色的全部点」拉进来，再把这些点之间树上路径上的点也拉进来，新点带来新颜色，反复直到不动。

**关键一步**：分治中心 $u$ 的块内用 BFS 生长这个闭包。

```cpp
if (!colorVis[color[cur]]) {
    colorVis[color[cur]] = true;
    ans++;
    for (int e = headc[color[cur]]; e > 0; e = nextc[e]) {
        int v = toc[e];
        if (nodeRoot[v] != u) return INF;   // 颜色有点在块外 → 这层无解
        if (!nodeVis[v]) { que[++r] = v; nodeVis[v] = true; }
    }
}
```

`nodeRoot[v]` 是块根标记：颜色 $c$ 有任何一点不在当前块里，说明含 $u$ 的闭包要跨出块，这层直接判无解，答案留给上层分治。

**状态与不变量**：`father[]` 是块内 BFS 的父指针；`nodeVis[]` 标记点已进闭包；`colorVis[]` 标记颜色已展开；`nodeRoot[x]==u` 表示 $x$ 在中心 $u$ 的块里。`calc(u)` 返回的是 $u$ 所在块内的最少颜色数。

**边界与易错**：答案至少 1 种颜色，输出是「颜色数 $-1$」；每层算出的 `INF` 不能参与 `min` 的初值混淆（初值本身取 `INF`）；单点、同一颜色铺满整棵树都是合法答案。

**自测**：`2 1 / 1 2 / 1 1`（两个点同色，选整棵树只有 1 种颜色）→ 输出 `0`。本次已运行。

**复杂度**：每层遍历块内点，展开颜色时对每种颜色只扫一次它的点，单层 $O(\text{块大小})$，总 $O(n\log n)$。

## 二、Code02：树的难题（BJOI2017）

**关键观察**：路径权 = 每个**极大同色段**只计一次颜色权。跨中心的路径 = 中心出发的两条半路径拼起来；若两条半路径的**第一条边同色**，两个段会并成一段，颜色权要减掉一次 `val[c]`。所以合并信息必须按「首边颜色」分组。

**关键一步**：子树按首边颜色排序，同色组的「跨组」用 `curTree`（当前颜色），不同色的「跨颜色」用 `preTree`（之前所有颜色）。换颜色组时把本组并进 `preTree`：

```cpp
if (k > 1 && edgeArr[k - 1].color != c) {
    clear(curTree, 0, n, 1);
    for (int i = 1; i <= cntc; i++) update(preTree, edgeCnt[colorNode[i]], pathSum[colorNode[i]], 0, n, 1);
    cntc = 0;
}
...
ans = max(ans, query(preTree, l, r, 0, n, 1) + pathSum[node]);              // 不同首色：直接拼
ans = max(ans, query(curTree, l, r, 0, n, 1) + pathSum[node] - val[c]);    // 同首色：并段，减一次
```

**状态与不变量**：线段树的下标是「边数」，值是「该边数下的最大路径权」；`preTree` 起始放的是中心自己（0 边、权 0）；`edgeCnt[]/pathSum[]` 是半路径的边数与权。

**边界与易错**：颜色权值可能为负，线段树初值必须是 `-INF` 而不是 0；`limitl` 可能是 0，查询左端要 `max(0, limitl - edgeCnt)`；`limitl/limitr` 卡的是边数不是点数；题目保证存在解，但空查询（`l > r`）仍要能正确处理。

**自测**：`3 1 1 2 / 5 / 1 2 1 / 2 3 1`（两种颜色权 5，单种颜色的边在 1 条到 2 条之间）→ 输出 `5`。本次已运行。

**复杂度**：每层 $O(\text{块大小}\cdot \log n)$ 次线段树单点改／区间查，总 $O(n\log^2 n)$。

## 三、Code03：快递员

**关键观察**：不用枚举中心，有「下山」性质。在块内取中心 $x$，算每个给定点对的 $d(a,x)+d(b,x)$，取最大者。若**所有**取到最大值的点对都落在 $x$ 的同一棵子树里，那么最优点一定在那棵子树里（往那边走，最大距离只会变小或不变）；否则 $x$ 本身就是最优，停。

**关键一步**：

```cpp
int maxDist = 0, son = 0;
for (int i = 1; i <= m; i++) {
    int curDist = dist[a[i]] + dist[b[i]];
    int t1 = tree[a[i]], t2 = tree[b[i]];
    if (maxDist < curDist) { maxDist = curDist; son = t1 == t2 ? t1 : 0; }
    else if (maxDist == curDist && (t1 != t2 || t1 != son)) son = 0;
}
ans = min(ans, maxDist);
if (son == 0) break;
u = getCentroid(son, u);
```

`t1 == t2` 说明这条最大点对两个端点在同一子树，`son` 记下这棵子树；出现并列且分属不同子树，或者落在中心自己身上，`son` 就清零，说明再往哪边走都不划算。

**状态与不变量**：`tree[x]` 是 $x$ 属于中心哪棵子树（中心从自己出发的那条边编号），`dist[x]` 是 $x$ 到当前中心的距离；`vis[]` 只用来防止走回已处理的分治块。

**边界与易错**：`son` 用子树的第一条边编号表示，别和节点编号混；`ans` 初值给得够大；`while (!vis[u])` 里的 `u` 是「块内重心」，不是任意点（否则每步不减半）；点对可能重合（$a=b$）。

**自测**：`3 1 / 1 2 1 / 2 3 1 / 1 3`（中心取 2，距离 $1+1=2$；取 1 或 3 是 $0+2=2$）→ 输出 `2`。本次已运行。

**复杂度**：每步块大小至少减半，总 $O(n\log n)$ 次距离计算，加上每步扫 $m$ 个点对，$O(n\log n + m\log n)$。

**待核实**：`dist[]` 用的是 `int`，题面没给边权上限；边权若到 $10^9$ 级、路径累加会溢出。

## 四、Code04：树上购物

**关键观察**：买过的商店在树上必须连通 ⇒ 在中心 $u$ 的块里，被选集合的「最高点」就是 $u$（否则整棵子树跳过）。把块按 dfs 前序拉平成数组后，「选 `cur` 必须先选它的祖先」变成**树上依赖背包**：不选 `cur` 就整棵子树一起跳过，`dp` 直接跳到 `endDfn[cur]+1`。又因为选中集合连通，一旦某个点被选，它到中心的路径上所有点也都被选，所以课程里把状态写成「**每个被选商店至少买一件**」。

**关键一步**：倒序扫 dfs 序，先强制买一件，再二进制分组加量，最后允许整棵子树不选。

```cpp
for (int j = m; j >= c[cur]; j--) dp[i][j] = dp[i + 1][j - c[cur]] + v[cur];   // 必选一件
for (int k = 1; k <= num; k++)                                                 // 再加量
    for (int j = m; j >= cost[k]; j--) dp[i][j] = max(dp[i][j], dp[i][j - cost[k]] + val[k]);
for (int j = 0; j <= m; j++) dp[i][j] = max(dp[i][j], dp[endDfn[cur] + 1][j]);  // 不选 cur
```

**状态与不变量**：`nodeArr[]` 是块内 dfs 前序，`endDfn[x]` 是子树最后位置；`dp[i][j]` = 从第 $i$ 个点起、花 $j$ 元的最大价值；每层算完只清 `cntd` 行。

**边界与易错**：分组前要 `d[cur] - 1`（一件已经强制买了）；`dp` 第二维开到 $m$，转移下界是 `c[cur]`／`cost[k]`；不清理 `dp` 会把上一层的值带进来；`n\le 500` 才允许这种 $O(nm\log d)$ 的写法。

**自测**：`1 / 2 5 / 3 4 / 2 2 / 2 2 / 1 2`（两家商店，$m=5$，各自单价 2、数量 2；买第二家 2 件得 $4\times2=8$）→ 输出 `8`。本次已运行。

**复杂度**：每个块 $O(\text{块大小}\cdot m\log d)$，所有层加起来 $O(nm\log d\log n)$。

## 五、Code05：最大中位数路径（CF150E）

**关键观察**：二分答案 + 点分治判定。设阈值为 $x$：边权 $\ge x$ 记 $+1$，否则记 $-1$；边数在 $[L,R]$ 内的路径符号和 $\ge 0$ ⟺ 该路径的「中位数」$\ge x$。判定在中心处做：每个子树先算出「按深度 $k$ 走的最大前缀和」，再把子树按高度（大小）**升序**处理，用单调队列维护前面子树里「深度落在窗口内」的最大值。

**关键一步**：窗口是随当前深度平移的双指针，队尾按值单调入队，队头出队：

```cpp
for (int i = 1; i <= curLen; i++) {
    up--;                                    // 窗口左端随深度左移
    if (up >= 0 && up <= preLen) { while (ql <= qr && preVal[que[qr]] <= preVal[up]) qr--; que[++qr] = up; }
    if (ql <= qr && que[ql] == down) ql++;    // 窗口右端滑出
    down--;
    if (ql <= qr && preVal[que[ql]] + curVal[i] >= 0) { /* 记录答案端点后 return true */ }
}
```

`calc` 里先 `sort(edgeArr+1, edgeArr+cnte+1, EdgeCmp)` 按子树大小排序——注释写得很重：「如果不按秩处理，建立窗口阶段复杂度会炸」：建窗口是 $O(\min(preLen, R))$，按秩能保证这个和是收着的。

**状态与不变量**：`preVal[k]` = 前面子树合并后深度 $k$ 的最大前缀和，`preNode[k]` 记对应点；`curVal/curNode` 是当前子树的；`ans` 记「最大可行阈值排名」，`ansu/ansv` 记端点。边权在输入时就按大小压成排名，所以 `check` 里的 `w >= limit` 比的是排名。

**边界与易错**：`ans` 初值 0，且二分里 `if (r <= ans) break;` 是剪枝（后面不可能更好）；`ansu/ansv` 要随最优解一起更新，否则端点对不上；`curVal` 每棵子树要重置；深度窗口下界 `limitl` 可能等于 0。

**自测**：`3 1 2 / 1 2 5 / 2 3 9`（两条边都可用，取中位数 9 的那条）→ 输出 `3 2`（答案路径的两个端点）。本次已运行。

**待核实**：题面／java 注释写「下中位数」，而判定式等价于「排序后 0 起下标 $\lfloor k/2\rfloor$」，即偶数长度取偏大的那个。本次对拍按代码口径对齐（240 组随机全过），题面字面口径存疑。

**复杂度**：二分 $O(\log V)$ 次，每次点分治 $O(n\log n)$，总 $O(n\log n\log V)$。

## 六、Code06：支配点对距离

**关键观察**：$m$ 到 $10^6$，不可能每问现算。先承认一个结论：对固定分治中心，跨子树的点对里只需要保留「按距离做单调栈」时被弹掉的那批——这就是**支配点对**，总数只有 $O(n\log n)$ 个。把它们全收集起来，剩下是纯离线：查询按右端点 $y$ 排序，点对按 $b$ 排序，扫到 $b\le y$ 就在位置 $a$ 上更新一次最小值，查询 $[x,y]$ 的区间最小值。

**关键一步**：单调栈产生候选点对（左右各扫一遍）。

```cpp
static void stackAdd(int cur) {
    while (top > 0 && dist[sta[top]] >= dist[cur]) {
        pa[++cntp] = min(sta[top], cur);  pb[cntp] = max(sta[top], cur);
        pdist[cntp] = dist[sta[top]] + dist[cur];
        top--;
    }
    sta[++top] = cur;
}
```

**关键一步**：离线回答。

```cpp
for (int i = 1, j = 1; i <= m; i++) {
    for (; j <= cntp && pb[j] <= qy[i]; j++) update(pa[j], pdist[j], 1, n, 1);
    ansArr[qid[i]] = qx[i] == qy[i] ? -1 : query(qx[i], qy[i], 1, n, 1);
}
```

**状态与不变量**：`nodeArr` 是块内点按编号排序后的序列；`sta/pdist` 是单调栈；`pa<pb` 且 `pdist` 是这对点的树距；线段树维护区间最小值，叶子初值 `INF`。

**边界与易错**：`x == y` 直接输出 `-1`（没有点对）；点对必须 `pa < pb`，否则区间条件会错；`sortPair/sortQuery` 用双指针快排是因为 $m$ 到 $10^6$；`cntp` 会到 $O(n\log n)$ 级，数组要留够；$n=2\times10^5$ 的 dfs 要加栈。

**自测**：`3 / 1 2 1 / 2 3 1 / 2 / 1 2 / 1 3`（区间 $[1,2]$ 只有点对 $(1,2)$ 距 1；$[1,3]$ 最小值仍是 1）→ 输出 `1` `1`。本次已运行。

**复杂度**：生成点对 $O(n\log n)$，每个点对一次线段树更新 $O(\log n)$，总 $O(n\log^2 n + m\log n)$。

## 七、Code07：模式字符串（SDOI2016）

**关键观察**：一条路径是 $s$ 循环重复，当且仅当从中心往两边各读一段，两段正好在 $s$ 的循环节上「接上」。所以中心处理时，把每个半路径的哈希与 `pre[dep]`（$s$ 循环重复的前 $dep$ 个字符）和 `suf[dep]`（反向的同长度串）比对，命中就按 $dep \bmod m$ 计数，另一侧取互补余数的计数累加。

**关键一步**：

```cpp
hashv = hashv * BASE + val[u] - 'A' + 1;
if (hashv == pre[dep]) { curp[(dep - 1) % m + 1]++; ans += alls[m - (dep - 1) % m]; }
if (hashv == suf[dep]) { curs[(dep - 1) % m + 1]++; ans += allp[m - (dep - 1) % m]; }
```

`pre[i]/suf[i]` 在 `prepare` 里按 `tmp *= BASE` 逐位加权预先算好，`dep` 可以超过 $m$，所以下标用 `(i-1)%m+1` 取循环位。

**状态与不变量**：`alls/curp` 一族按「路径长度 mod $m$」分桶；`allp[1]=alls[1]=1` 预置中心自己；`deep[u]` 是子树内最大深度，用来限制回扫范围。

**边界与易错**：**单点不成对**，`dep` 从 2 起算；$m$ 可能大于路径深度，`pre[dep]` 照样按循环取；答案是有序点对，每对在两个方向上各被数到一次；哈希是 `long long` 自然溢出（见差异表）。

**自测**：`1 / 3 1 / A B A / 1 2 / 2 3 / A`（要求整条路径都是 `A`；`1-2-3` 中间夹了 `B`，只剩单点，凑不成对）→ 输出 `0`。本次已运行。

**复杂度**：每层 $O(\text{块大小})$，总 $O(n\log n)$；多组数据各自重算 `prepare`。

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 递归深度 | $n=2\times10^5$ 的 `dfs/getSize`，java 版在课上就改成了迭代栈；C++ 里 `*1.cpp` 保留迭代版，`*2.cpp`（作者 C++ 版）是纯递归，靠 `-Wl,--stack,268435456` 才稳 |
| 哈希自然溢出 | java 的 `long` 溢出按 $2^{64}$ 取模；C++ 的 `long long` 有符号溢出是 UB。Code07 两版都靠自然溢出，GCC 16.2 `-O2` 实测正常，严格写法该换 `unsigned long long`（本次未改，保持逐行对应） |
| 数组与清零 | java 的 `int[]` 默认 0 且每组 new；C++ 全局数组虽然也是 0，但多组数据要显式 `prepare()`（Code04 的 `dp` 只清 `cntd` 行，不是整张表） |
| 排序 | java `Arrays.sort` 基本类型是快排，$m=10^6$ 的查询课上直接手写双指针快排（Code06 `*1`）；C++ 用 `std::sort` + 比较函数 |
| 结构体 | java 的 `int[][]` 在 C++ 用 `struct Edge{int node,color;}` 或一维数组平铺；二维 `dp` 用 `int dp[n+1][m+1]` |
| 类与 static | java 的 `public class CodeXX { static int[] ... }` 在 C++ 用 `struct` + `inline static`；`tests.cpp` 里用 `namespace` 把 7 题各自包起来，避免同名 |
| main 的入口 | java 一个类一个 main；C++ 用 `#ifndef NO_MAIN` 包住 `main`，这样才能在 `tests.cpp` 里 include 实现 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：14 份实现全部通过（`g++ 16.2 -std=c++17 -O2 -Wall`，0 error / 0 warning；Code06、Code07 加了 `"-Wl,--stack,268435456"`）。
- 对拍：`tests.cpp` 把 7 题的两版各自包进 namespace，与暴力随机对拍，输出：

```
[T7] got==有序:126  got==无序:0  有序=无序(两边都对):114
=================================
PASS=1960  FAIL=0
all pass
```

- 7 个 main 的输入输出实跑（`*1` 与 `*2` 输出完全一致）：

| 题 | 输入 | 输出 |
| --- | --- | --- |
| Code01 | `2 1 / 1 2 / 1 1` | `0` |
| Code02 | `3 1 1 2 / 5 / 1 2 1 / 2 3 1` | `5` |
| Code03 | `3 1 / 1 2 1 / 2 3 1 / 1 3` | `2` |
| Code04 | `1 / 2 5 / 3 4 / 2 2 / 2 2 / 1 2` | `8` |
| Code05 | `3 1 2 / 1 2 5 / 2 3 9` | `3 2` |
| Code06 | `3 / 1 2 1 / 2 3 1 / 2 / 1 2 / 1 3` | `1` `1` |
| Code07 | `1 / 3 1 / A B A / 1 2 / 2 3 / A` | `0` |

- 对拍时踩到的坑（都已修）：子集枚举里 `__builtin_ctz(mask)` 给的是位下标，节点号要 `+1`；T4 的暴力背包必须取「不超过 $m$ 的最大值」，只取 `dp[m]` 会漏解；T5 的暴力中位数要按代码口径取 0 起下标 $\lfloor k/2\rfloor$。
- 待核实：① Code05 的「下中位数」字面口径（见正文）；② Code03 的 `dist[]` 用 `int`，题面边权上限未写；③ Code07 的 `long long` 溢出依赖编译器实现（未改代码，仅记录）。

</details>
