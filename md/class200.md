# 200【挺难】仙人掌图和相关题目

> 视频：[算法讲解200（B站 · 左程云）](https://www.bilibili.com/video/BV1EzJs6HE6f)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：仙人掌——每条边最多属于一个简单环的连通图。它比树多出来的只有「环」，所以全部算法都建立在同一个 tarjan 骨架上：用 `low[v]` 和 `dfn[u]` 比一下，把每条树边分成「环还没闭合 / 割边 / 环顶」三种。分出环之后一律**断环成链**，再按题目需要换成单调队列、链上 DP、虚树 DP、树剖。八道题就是同一个骨架的八种填法。

**先学什么**：PPT 第 1 页标注的前置是 讲解078-树型dp、讲解189~194-Tarjan算法（强连通、割边、边双连通、割点、点双连通、圆方树）、讲解194-圆方树、讲解199-基环树、讲解054-单调队列（题目 5、7 用）、讲解161-树链剖分（题目 6、7、8 用）、讲解180-虚树（题目 7 用）——[078](../notes/class078.html)、[189](../notes/class189.html)、[194](../notes/class194.html)、[199](../notes/class199.html)、[054](../notes/class054.html)、[161](../notes/class161.html)、[180](../notes/class180.html)。**tarjan 求割边/点双的那个 `dfn`/`low` 判定是前提**，本集所有代码都是它的改写。

## 题目目录

- [ShowDetail：仙人掌的 tarjan 骨架](#p1)
- [P4129 仙人掌删边方案数（支撑子图计数）](#p2)
- [P3687 仙人掌加边方案数（支路配对）](#p3)
- [P6335 仙人掌最长路线（走遍环再回到 u）](#p4)
- [P4410 无归岛（环上最大独立集）](#p5)
- [P4244 仙人掌直径（断环成链 + 单调队列）](#p6)
- [P5236 静态仙人掌最短路（圆方树 + 树剖）](#p7)
- [UOJ #87 最短路最大值（圆方树 + 虚树）](#p8)
- [UOJ #158 仙人掌路径翻转（圆方树 + 树剖 + 三棵线段树）](#p9)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [ShowDetail1.cpp](../cpp/class200/ShowDetail1.cpp) / [ShowDetail2.cpp](../cpp/class200/ShowDetail2.cpp) | 无（讲课模版） | 补了调试 main |
| [Code01_CactusDeleteEdge1.cpp](../cpp/class200/Code01_CactusDeleteEdge1.cpp) / [Code01_CactusDeleteEdge2.cpp](../cpp/class200/Code01_CactusDeleteEdge2.cpp) | [P4129](https://www.luogu.com.cn/problem/P4129) | ACM；迭代 / 递归 |
| [Code02_CactusAddEdge1.cpp](../cpp/class200/Code02_CactusAddEdge1.cpp) / [Code02_CactusAddEdge2.cpp](../cpp/class200/Code02_CactusAddEdge2.cpp) | [P3687](https://www.luogu.com.cn/problem/P3687) | ACM；迭代 / 递归 |
| [Code03_CactusLongestRoute1.cpp](../cpp/class200/Code03_CactusLongestRoute1.cpp) / [Code03_CactusLongestRoute2.cpp](../cpp/class200/Code03_CactusLongestRoute2.cpp) | [P6335](https://www.luogu.com.cn/problem/P6335) | ACM；两版只差写法 |
| [Code04_CactusIndependentSet1.cpp](../cpp/class200/Code04_CactusIndependentSet1.cpp) / [Code04_CactusIndependentSet2.cpp](../cpp/class200/Code04_CactusIndependentSet2.cpp) | [P4410](https://www.luogu.com.cn/problem/P4410) / [P10779](https://www.luogu.com.cn/problem/P10779) | ACM；迭代 / 递归 |
| [Code05_CactusDiameter1.cpp](../cpp/class200/Code05_CactusDiameter1.cpp) / [Code05_CactusDiameter2.cpp](../cpp/class200/Code05_CactusDiameter2.cpp) | [P4244](https://www.luogu.com.cn/problem/P4244) | ACM；迭代 / 递归 |
| [Code06_CactusShortestPaths1.cpp](../cpp/class200/Code06_CactusShortestPaths1.cpp) / [Code06_CactusShortestPaths2.cpp](../cpp/class200/Code06_CactusShortestPaths2.cpp) | [P5236](https://www.luogu.com.cn/problem/P5236) | ACM；两版只差写法 |
| [Code07_MaximumOfShortestPath1.cpp](../cpp/class200/Code07_MaximumOfShortestPath1.cpp) / [Code07_MaximumOfShortestPath2.cpp](../cpp/class200/Code07_MaximumOfShortestPath2.cpp) | [UOJ #87](https://uoj.ac/problem/87) | ACM；手写快排 / `std::sort` |
| [Code08_CactusPathFlip1.cpp](../cpp/class200/Code08_CactusPathFlip1.cpp) / [Code08_CactusPathFlip2.cpp](../cpp/class200/Code08_CactusPathFlip2.cpp) | [UOJ #158](https://uoj.ac/problem/158) | ACM；两版只差写法 |

`_1` 是照原 `.java` 逐行转写的 C++（`struct` + `inline static` 数组成员、方法名带 `1`/`2` 后缀保留递归版与迭代版两套），`_2` 是作者贴在 `.java` 注释里的 C++（全局数组 + 自由函数，只留递归版）。**01、02、04、05 两版是「迭代 vs 递归」的实质差别**（大 `n` 时迭代不出栈溢出，递归要加 `-Wl,--stack,268435456`）；03、06、07、08 两版逻辑相同，只差写法与排序函数。

---

## 一、ShowDetail：仙人掌的 tarjan 骨架

**关键观察**：仙人掌的 tarjan 和求割边的 tarjan 是同一份代码，只多了一件事——**用栈 `sta[]` 把「当前还没闭合的环」上的点留住**。dfs 进去时压栈，回来时按三种情况决定怎么处理栈：

| 判定 | 含义 | 处理 |
| --- | --- | --- |
| `low[v] < dfn[u]` | v 这边连着 u 的祖先，环顶还在上面 | 只传 `low`，栈**不动**（口袋没扎） |
| `low[v] > dfn[u]` | u-v 是割边，v 那边的环已经全处理完 | `top--`，v 出栈 |
| `low[v] == dfn[u]` | u 就是环顶，v 绕了一圈回到 u | 从栈顶弹到 v，这一串就是整个环 |

```cpp
void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) continue;          // 跳过进来的那条反向边
        int v = to[e], w = weight[e];
        if (dfn[v] == 0) {
            tarjan(v, e);
            fromWeight[v] = w;                      // v 的父边权，环上求和要用
            if (low[v] < dfn[u])      low[u] = min(low[u], low[v]);
            else if (low[v] > dfn[u]) top--;
            else { /* 环顶是 u，弹栈统计 */ }
        } else if (dfn[v] < dfn[u]) {               // 回边（往上指）
            fromWeight[v] = w;
            low[u] = min(low[u], dfn[v]);
        }
        // dfn[v] > dfn[u] 是弃边（往下指），什么也不做
    }
}
```

**状态与不变量**：栈里存的是「从当前 dfs 路径上某个环顶到当前位置」的所有点；一个点进栈后，要么作为割边端点被单独弹掉，要么随整个环一起弹出。环处理完之后，栈里剩下的点恰好是「还没闭合的环」。

**关键一步**：`(e ^ 1) == preEdge`。成对加边（`addEdge(u,v)` 与 `addEdge(v,u)` 紧邻、编号奇偶相邻）才能用异或取反向边，**边编号必须从 2 开始**（1 和 2 是一对，0 当哨兵），否则 `e^1` 会把第 1 条边映射到 0 号无效边。

**边界与易错**：

- 弹栈是弹**到 v 为止**（`do { pop = sta[top--]; } while (pop != v)`），不是弹到 u——u 自己不是环上的点（它是环顶，另算）。
- 环顶 u 可能同时是多个环的顶，所有 `dp[u] += ...` 都是累加，不能赋值。
- `dfn[v] > dfn[u]` 的弃边**不是**「不用管」，而是「这条边在本轮由对方处理」，此处补 `low` 会算错低点。
- 图可能不连通（P4129 允许），要 `for i: if(!dfn[i]) tarjan(i,0)`；本集其他题保证连通，所以都只从 1 出发。

**自测**：

```
3 3
1 2 1
2 3 1
3 1 1
```

（一个三角形，模版把「环处理」留空了。）实跑输出：

```
1 dfn=1 low=1 fromWeight=1
2 dfn=3 low=1 fromWeight=1
3 dfn=2 low=1 fromWeight=1
stack : 1 3 2
```

三点的 `low` 全是 1（都在环顶 1 的环里），栈里剩 `1 3 2` 正是没弹掉的环——这行 `stack` 是判断「你的环处理写对没有」最直接的观测点。本次已运行，`_1`/`_2` 输出一致。

**复杂度**：O(n + m)，每条边访问常数次，每点进出栈一次。

---

## 二、Code01：P4129 仙人掌删边方案数

**关键观察**：删边后剩下的图（所有顶点保留）仍连通，等价于「每个环都还能把环上的点串起来」。一个 k 条边的环，删掉 2 条及以上就会断成两条链、环上点不再互相连通；所以每个环只有两种合法操作：**一条都不删**，或者**恰好删 1 条**（k 种）。桥没有选择。于是

$$
\text{ans}=\prod_{\text{环}}(\,k_i+1\,)
$$

题目给的样例图（6 边形和 4 边形共顶点）答案写的是 `6+4+6×4+1 = 35`，正好等于 `(6+1)(4+1)`，口径就是上式。

**状态与不变量**：`edgeCnt[c]` 存第 c 个环的边数，在环顶出栈时统计——弹到 v 为止，先置 1（u→v 那条边），每弹一个点再 +1（每个点带一条父边）。

**关键一步**：判仙人掌。代码数 `cycleCnt[u]` = 「u **不作为环顶**时，它参与了几个环」，每遇到一次「没扎口袋」或「回边」就给 u 加 1：

```cpp
if (low[v] < dfn[u]) { low[u] = min(low[u], low[v]); cycleCnt[u]++; }
else if (dfn[v] < dfn[u]) { low[u] = min(low[u], dfn[v]); cycleCnt[u]++; }
```

一个点最多参与一个环（且不能当环顶）才可能是仙人掌——超过 1 次说明有两条环共用了一段，同一分支又出现了第二次，输出 0。另外 `dfn[i]==0` 说明不连通，也输出 0。

**边界与易错**：

- 环顶自己**不**计入 `cycleCnt`，所以「一个点是好几个环的顶」不算违规。
- 答案可能极大（每个环贡献可达 1e3+1，环数上千），**必须高精度**；代码用十进制字符串 + 乘小整数（`ans[i] = cur%10`，新进位前插），等价于 Java 的 `BigInteger.multiply`。
- 输入是「路径」形式：每行 `k` 个点，相邻两点之间有边，路径可能重复经过同一个点（`1 2 3 1` 就是三角形），但边不会重复出现。
- 判 0 必须在乘积之前做完，否则乘到一半的数白算。

**自测**：

| 输入 | 含义 | 实跑输出 |
| --- | --- | --- |
| `5 2 / 4 1 2 3 1 / 4 1 4 5 1` | 两个三角形共用顶点 1 | `16`（4×4） |
| `4 1 / 5 1 2 3 4 1` | 单个 4 边形 | `5`（4+1） |
| `4 6` + 六条 `2 u v`（即 K4） | 非仙人掌（每条边在两个三角形里） | `0` |

第一条抓「两个环的方案数要相乘而不是相加」；第三条抓「`cycleCnt>=2` 的判定漏了」——漏了会输出一个非 0 的假答案。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：tarjan O(n+m)，高精度乘法的总代价 O(位数 × 环数)，远小于 O(n+m)。空间 O(n+m)。

---

## 三、Code02：P3687 仙人掌加边方案数（支路配对）

**关键观察**：往仙人掌里加边还想保持仙人掌，加的新边必须是「同一棵子仙人掌里，两条还没配对的支路之间的边」——这样新边自成「支路 + 新边」的一个环，不碰已有的环。于是问题变成：**每个点周围的方向（支路）两两配对，最多配一对**，数方案。

**关键一步**：先算「i 个方向时有多少种配对方案」：

```cpp
f[0] = f[1] = 1;  f[2] = 2;
for (int i = 3; i <= n; i++) f[i] = (f[i-1] + f[i-2] * (i-1)) % MOD;
```

递推的解释：看第 i 个方向——不配对，剩 i−1 个方向随便配（`f[i-1]`）；或者和另外 i−1 个方向中的一个配对，配完剩 i−2 个（`(i-1)·f[i-2]`）。

然后**把所有环边删掉**（`cycleEdge[]` 在环顶出栈时标记），剩下的是一堆森林：

```cpp
void dpOnTree(u, fa) {              // 森林上的树形 dp
    long long ans = 1;
    int direction = (fa == 0 ? 0 : 1);   // 非根有父边这条支路
    for (每条非环边 u->v, v != fa) { dpOnTree(v, u); ans = ans * dp[v] % MOD; direction++; }
    dp[u] = ans * f[direction] % MOD;
}
```

答案 = 每棵树根的 `dp` 相乘。`f[direction]` 管「u 周围这些支路怎么配对」，`∏dp[v]` 管子树的方案。

**状态与不变量**：`dp[u]` = 「以 u 为头的子仙人掌内部全部配对方案数」；方向数 `direction` 只数**非环边**（父边 + 非环儿子），因为环边永远不参与配对——环上加点新边只会让某条旧边落进两个环。

**边界与易错**：

- 多组数据（`t` 组）：`prepare()` 要清 `head/dfn/low/fromEdge/cycleCnt/vis/dp` 和计数器。`cycleEdge` 不用清——`addEdge` 里每次都会写 `false`。
- 判非仙人掌用 `cycleCnt[i] >= 2`，和 Code01 同一套判定。
- 环上取边：`fromEdge[v]` 是 v 的父边，环顶 u 的 `fromEdge[u]` 是 0（根，无害）；弹栈时靠 `fromEdge[pop]` 一路把环边都标掉。
- `f`、`dp` 必须 `long long` 再取模，`f[i-2]*(i-1)` 会到 1e5×1e9 级别。
- 答案为 0 的情况也有意义（不可加边时输出 1，因为「一条不加」算一种）——注意 `dp` 初值 1，别写成 0。

**自测**：

```
3
3 2
1 2
2 3
4 4
1 2
2 3
3 4
4 1
5 6
1 2
2 3
3 1
1 4
4 5
5 1
```

三组分别是：链 1-2-3、4 边形、两个三角形共顶点。预期 `2 / 1 / 1`：链只有「加 1-3 / 不加」两种；4 边形和双三角形再加任何边都会让某条边进两个环。第一组抓递推（`f[2]=2` 的常数项），后两组抓「环边不该参与配对」。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：tarjan O(n+m)，森林 dp O(n)，每组 O(n+m)；`f` 预处理 O(n)。空间 O(n+m)。

---

## 四、Code03：P6335 仙人掌最长路线

**关键观察**：路线可以重复经过点、但每条边最多走一次，起点任意、终点固定为 1。把每个环看成一个「可以从两侧绕过去」的闭合回路，就可以定义两个量：

- `f[u]`：以 u 为头的子仙人掌里，**从 u 出发还要回到 u**、能走过的最多边数（也就是把下方所有环整圈走完）。
- `g[u]`：终点任意时的最大值 = `f[u] + delta`，`delta` 是「最后从某条支路走出去不回来」能多赚的最大边数。

答案是 `g[1]`。

**关键一步**：环上怎么算（`dpOnCycle` 返回 `best - sum`）：

```cpp
int best = 0, sum = 1;                       // sum: 从 u 沿环一侧走到 cycle[i] 已用的边数
for (int i = 1; i <= siz; i++) {
    best = max(best, sum + g[cycle[i]]);     // 走到这里就不回来了，接上它的 g
    sum += f[cycle[i]] + 1;                  // 否则走完它的所有支路，再沿环往前一步
}
f[u] += sum;                                 // 整圈都走完，回到 u
int otherSide = sum;
for (int i = 1; i <= siz; i++) {             // 从另一侧再走一遍
    otherSide -= f[cycle[i]] + 1;
    best = max(best, otherSide + g[cycle[i]]);
}
return best - sum;
```

两侧各扫一遍是关键：从 u 沿环顺时针/逆时针都能到达同一个环点，取更长的那个。`delta = max(delta, ...)` 在 `tarjan` 里对所有儿子统一取最大。

**状态与不变量**：`f[u]` 在 `dpOnCycle` 里是**累加**（u 可能是多个环的环顶）；`g[u] = f[u] + delta` 在 u 的所有儿子处理完之后才成立，所以赋值必须放在 `for` 循环之后。

**边界与易错**：

- 割边的处理是 `delta = max(delta, g[v] + 1)`，同时 `top--` 把 v 弹出栈——**割边不参与 `f[u]`**（走过去就回不来了）。
- `sum` 从 1 开始，因为 `u → cycle[1]` 那条边没算进 `f` 里。
- 起点任意、终点是 1：所以可以「先在别的子树上绕，最后走到 1」，`delta` 就是留给这最后一程的。
- 输出是 `g[1]` 而不是 `f[1]`——`f` 是闭合路线，题目允许最后一程不回来。

**自测**：

| 输入 | 含义 | 实跑输出 |
| --- | --- | --- |
| `5 6 / 1 2 / 2 3 / 3 1 / 1 4 / 4 5 / 5 1` | 两个三角形共用顶点 1 | `6`（1→2→3→1→4→5→1 整圈走完） |
| `3 3 / 1 2 / 2 3 / 3 1` | 单个三角形 | `3` |

第一条最能抓错：只写「环上只能走一侧」的版本会输出 5（2→3→1→5→4→1），漏了「从环顶点出发、把两个环都绕完」的 6。第二条抓「单个环也要能走满」。

**复杂度**：O(n+m)，每个环扫两遍。

---

## 五、Code04：P4410 无归岛（环上最大独立集）

**关键观察**：最大权独立集的标准树形 dp 是 `dp[u][0] += max(dp[v][0],dp[v][1])`、`dp[u][1] += dp[v][0]`。仙人掌多出来的只有环，而环上做线性 dp 就行：**把环拆成「链 + 一条边」**，链上按相邻不能同选的规则推一轮。

**关键一步**：环顶 u 的两种状态各推一遍链：

```cpp
// 不选 u：环上第一个环点选不选都行
pre0 = dp[cycle[1]][0];  pre1 = dp[cycle[1]][1];
for (i = 2..siz) { cur0 = max(pre0,pre1) + dp[x][0]; cur1 = pre0 + dp[x][1]; /* 滚动 */ }
dp[u][0] += max(pre0, pre1);

// 选 u：环上第一个环点必须不选，用 -INF 封死
pre0 = dp[cycle[1]][0];  pre1 = -INF;
for (i = 2..siz) { ... }
dp[u][1] += pre0;
```

`cycle[]` 里**不含 u**，是从 v 一路弹到 u 的子节点的顺序——也就是环上「u 的另一侧」那一串点。

**状态与不变量**：`dp[u][0/1]` 是「以 u 为头的子仙人掌，u 不选/选中」的最大收益。割边直接合并子树；环上则先把整个环的贡献算成 `max(pre0,pre1)` 或 `pre0`，**再累加到 u 的两个状态上**（因为 u 下方可能有多个环）。

**边界与易错**：

- 点权可以为负（P4410 的 `A_i ∈ [-1000,1000]`），所以「不选」的初值是 0、答案是 `max(dp[1][0], dp[1][1])`，不能强行选。
- P10779 是点权全 1 的版本，代码里留了注释开关（`arr[i]=1`）——题目换成它时记得把读点权那段注释掉，别两段都开。
- `-INF` 用来封死「选 u 又选环上第一个点」的非法组合，取 `-1e9` 量级即可，别取 `INT_MIN`（加上正数会溢出）。
- 环上第一个点 `cycle[1]` 是 v（离 u 最近的那个），最后一个才是贴着 u 的另一侧——顺序错了环上相邻关系就错。

**自测**：

| 输入 | 含义 | 实跑输出 |
| --- | --- | --- |
| `3 3 / 1 2 / 2 3 / 3 1` + 点权 `1 2 3` | 三角形，只能选一个 | `3` |
| `5 6` 两三角形共顶点 + 点权 `1 5 5 4 4` | 选 1 只能得 1；不选 1 可以 5+4 | `9` |

第二条抓的是「环顶选/不选要各推一遍」：只推一遍的写法会在 `9` 和 `6` 之间出错。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：O(n+m)，每个环线性推两次。

---

## 六、Code05：P4244 仙人掌直径（断环成链 + 单调队列）

**关键观察**：边权全是 1，所以「两点距离 = 最短路长度」。树上的直径靠 `dist[u]`（u 到子树最远点）合并，仙人掌的环上则需要**在一圈上找两个点，使 `dist[i] + dist[j] + 圈上最短路` 最大**——最短路要取「两侧较近的那条」，这就是滑动窗口限制在**半圈**以内的原因。

**关键一步**：环上做完断环成链（把环上的 `dist` 抄一份接在后面），跑单调队列：

```cpp
for (int i = 2; i <= siz << 1; i++) {
    while (l <= r && (i - que[l]) * 2 > siz) l++;            // 只留不超过半圈的点
    diameter = max(diameter, arr[i] + i + arr[que[l]] - que[l]);
    while (l <= r && arr[que[r]] - que[r] <= arr[i] - i) r--; // 维护 max(arr[j]-j)
    que[++r] = i;
}
for (int i = 2; i <= siz; i++)
    dist[u] = max(dist[u], arr[i] + min(i - 1, siz - (i - 1)));  // 从环顶下去，取近的一侧
```

割边那边是普通树合并：`diameter = max(diameter, dist[u]+dist[v]+1)`，`dist[u] = max(dist[u], dist[v]+1)`。

**状态与不变量**：`dist[u]` 在环处理结束后必须是「u 到子仙人掌里任意点的**最短路**距离的最大值」，所以环上往下走也要 `min(顺时针, 逆时针)`——不是环长减去距离就算完。

**边界与易错**：

- 「半圈」的判定是 `(i - j) * 2 > siz` 才弹，等号保留（正对的两个点距离都是半圈，两条路一样长，留哪条都对）。
- `arr[]`、`que[]` 要开两倍（`MAXN<<1`），因为复制了一份。
- 输入是「路径」格式（`k` 个数），和 P4129 一样；`cntg=1` 保证异或取反向边正确。
- 题面给出 `n ≤ 50000`、`m ≤ 10000` 条路径、每条 `2 ≤ k ≤ 1000`，并保证每条边在输入中只出现一次。这些路径描述的是同一张仙人掌图。若有 `c` 个环，删去每环一条边后得到树，因此边数为 `n − 1 + c`。每个简单环至少贡献两个新点，所以 `c ≤ ⌊(n − 1)/2⌋`，总边数最多 `74998`。本实现的 `MAXM = 1000001` 足够。

**自测**：

| 输入 | 含义 | 实跑输出 |
| --- | --- | --- |
| `7 2 / 7 1 2 3 4 5 6 1 / 2 1 7` | 6 边形在 1 上挂一条尾巴 1-7 | `4`（4 和 7 的距离 3+1） |
| `5 2 / 4 1 2 3 1 / 4 1 4 5 1` | 两个三角形共顶点 | `2` |

第一条抓「最短路走半圈」：把 `min(i-1, siz-(i-1))` 写成 `i-1` 会得到 5；第二条抓「环顶 `dist` 更新」的常数。

**复杂度**：tarjan O(n+m)，每个环的单调队列 O(环长)，总 O(n+m)。空间 O(n+m)。

---

## 七、Code06：P5236 静态仙人掌最短路（圆方树 + 树剖）

**关键观察**：任意两点 u、v 的最短路在圆方树上可以这样拆：**先各自走到它们在圆方树上的 LCA，唯一需要决策的是「如果 LCA 是方点，那么在对应的那个环上怎么走」**。所以把每个环缩成一个方点、方点到环上每个圆点的边权设为「环上的最短距离」，其余照抄树上的「根到点距离之差」。

**关键一步**：建方点（`cycleLink`）——先算整个环的总长，再把方点到每个环点的边权定成 `min(顺时针, 总长 - 顺时针)`：

```cpp
void cycleLink(int u, int v) {
    cntn++;                                  // 新的方点编号，从 n+1 开始
    cycleSum[cntn] = fromWeight[u];          // u 的父边（环的另一侧）先算进去
    addEdge2(u, cntn, 0);                    // 环顶 -> 方点，权 0
    int tmp = stasiz;
    do { pop = sta[tmp--]; cycleLen[pop] = cycleSum[cntn]; cycleSum[cntn] += fromWeight[pop]; } while (pop != v);
    do { pop = sta[stasiz--]; addEdge2(cntn, pop, min(cycleLen[pop], cycleSum[cntn] - cycleLen[pop])); } while (pop != v);
}
```

查询时按 LCA 的类型分两种：

```cpp
if (lca <= n) ans = len[x] + len[y] - (len[lca] << 1);           // 圆点：纯树上距离
else {                                                            // 方点：在环上绕
    int fx = find(x, lca), fy = find(y, lca);                     // 落到环上的两个点
    ans = len[x] + len[y] - len[fx] - len[fy];
    int small = min(cycleLen[fx], cycleLen[fy]), big = max(cycleLen[fx], cycleLen[fy]);
    ans += min(big - small, cycleSum[lca] - (big - small));
}
```

`find(x, square)` 找「x 往上走、正好在方点下面一层」的那个圆点：如果 x 和方点在同一条重链上就直接取重儿子，否则沿重链跳到方点的下一条链。

**状态与不变量**：圆方树的边是**有向**的（父 → 子，`addEdge2` 只加单向），所以 `dfs1/dfs2` 里 `v != f` 的判断其实是冗余的；`len[u]` 是根到 u 的树上距离。

**边界与易错**：

- `dfn` 被用了两次：tarjan 结束后 `dfn` 保留着「dfs 序」，树剖的 `dfs2` **没有**重新编号（它不写 `dfn`），所以 `dfs1` 里直接用 tarjan 的 `dfn` 也没问题——但别在中间清空 `dfn`。
- 多源连通：`for i: if(!dfn[i]) tarjan(i,0)`，题目保证连通。
- `cycleLen[v]` 是「从环顶沿环走到 v 的那一侧长度」，`fromWeight[u]` 参与 `cycleSum` 初值，别漏。
- 权重和答案用 `int`（n·w ≤ 1e4×1e5=1e9）刚好不溢出，但很贴边，改数据范围时要换 `long long`。
- P5236 的时限为 `300 ms`，题面规定 `n, q ≤ 10000`、`m ≤ 20000`，并保证没有重边。链形数据能让 `tarjan`、`dfs1`、`dfs2` 各自达到 `Θ(n)` 递归深度。栈空间与运行时间要按评测环境核验。

**自测**：

```
4 4 3
1 2 1
2 3 1
3 1 1
3 4 2
1 2
1 4
2 4
```

三角形 1-2-3（边长 1）在 3 上挂一条长 2 的边到 4。预期 `1 / 3 / 3`：`1-2` 直连；`1-4` 走 `1-3-4`；`2-4` 走 `2-3-4`。第二条抓「方点边权取 min」——写成顺时针长度会得到 4。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：tarjan + 圆方树 O(n+m)，树剖 O(n)，单次查询 O(log n)；空间 O(n+m)。

---

## 八、Code07：UOJ #87 最短路最大值（圆方树 + 虚树）

**关键观察**：每次询问给一个点集，问「点集里两两最短路距离的最大值」。如果直接在原图上做就是 O(n) 每次；标准做法是**先把仙人掌转成圆方树**（同 Code06，边权也是「环上最短路」），然后在圆方树上建**虚树**，只在虚树上做「直径」dp——因为最远点对一定出现在关键点的 LCA 附近。

**关键一步**：虚树建立只要三步——关键点按 `dfn` 排序、把相邻两点的 LCA 也加进集合、去重后相邻连边：

```cpp
sortByDfn(arr, 1, k);
int len = 0;
for (int i = 1; i < k; i++) { tmp[++len] = arr[i]; tmp[++len] = lca(arr[i], arr[i+1]); }
tmp[++len] = arr[k];
sortByDfn(tmp, 1, len);
// 去重后 for i in 1..unique-1: addEdge3(lca(tmp[i], tmp[i+1]), tmp[i+1])
```

**关键一步（第二处）**：方点上的收集顺序。`idx[]` 是全局数组，若在遍历孩子的同时就写 `idx`，递归进下一个孩子时会被覆盖：

```cpp
for (每条虚树边 u->v) dpOnTree(v);                    // 先全部递归完
for (每条虚树边 u->v) {                               // 再统一收集
    int f = find(v, u);                               // v 在环上对应的圆点
    dist[f] = dist[v] + len[v] - len[f];
    idx[++siz] = f;
}
computeOnCycle(u, siz);                               // 环上单调队列求最大距离
```

`computeOnCycle` 里把环按 `cycleLen` 排序、复制一份、跑单调队列，和 P4244 的写法同构，只是距离换成 `cycleLen` 而不是下标差，半圈判定用 `(pre[i]-pre[j])*2 > cycleSum[u]`。

**状态与不变量**：`dist[u]` 是「u 到虚树子树里关键点的最短路距离最大值」；`diameter` 是全局答案，每次询问前必须清零（`diameter = 0` 在 `solve` 里、`buildVirtualTree` 之前）。

**边界与易错**：

- `cntd` 在 tarjan 之后被 `dfs2` 重新从 0 编号（`cntd = 0` 显式清），所以 `dfn` 最终是树剖序；虚树排序用的是这个序号，两者别混。
- `head3` 只需要清「本轮虚树用到的点」，代码 `for (i=1..unique) head3[tmp[i]]=0`；漏了会把上一轮的边残留。
- `arr[]` 与 `tmp[]` 共用到 2k 级别，数组要按最大 k 开；`k=1` 时 `buildVirtualTree` 里 `i<k` 的循环不执行，单独处理 `arr[k]`。
- 方点被 `find` 到的那一层是**圆点**（`son[square]` 或重链顶），`dist[]` 写在圆点上，不是方点上。
- 排序函数是手写快排（`_1`），`_2` 用 `std::sort` + lambda；两者都按 `dfn`/`cycleLen` 比较索引数组。

**自测**：

```
5 5
1 2 5
2 3 1
3 1 1
3 4 1
4 5 1
3
2 1 2
2 1 5
3 2 4 5
```

注意边 `1-2` 权 5，环上另一侧 `1-3-2` 只有 2，所以 `dist(1,2) = 2`。预期 `2 / 3 / 3`：第一问抓「方点边权取 min」（写成 5 就错）；第二问 `1-5 = 1-3-4-5 = 3`；第三问点集 {2,4,5} 里最远是 `2-5 = 3`。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：预处理 O((n+m) log n)（树剖 LCA）；每次询问 O(k log k)（排序 + 虚树 + 环上排序），总 O(Σk log 总k)。空间 O(n+m)。

---

## 九、Code08：UOJ #158 仙人掌路径翻转（圆方树 + 树剖 + 三棵线段树）

**关键观察**：三个操作分别是「x 到根的最短路翻色」「x 到根的最长路翻色」「查 x 子仙人掌的黑点数」。前两个是**路径翻转**（用树剖 + 线段树懒标记），第三个是**子树查询**（树剖序上是一段连续区间）。

难点在两个地方：

1. **长短路的选择发生在环上**。题意保证每个环边数为奇数，所以到根的最短路、最长路唯一——从环顶 u 到环上点 x，两条路一短一长，长度一定不等。
2. **翻转之后「深度」会变**（黑/白互换只影响颜色，但路径选择依赖 `pos`，与颜色无关），所以翻转不会改变结构——只需要在设计 dfn 时就决定好哪一段属于「短侧」、哪一段属于「长侧」。

**关键一步**：给圆点分三类，三棵线段树分别维护：

| `dfnType` | 含义 | 出现在 |
| --- | --- | --- |
| 1 | 短路径侧 | 翻最短路时要翻 |
| 2 | 长路径侧 | 翻最长路时要翻 |
| 3 | 必经点（重儿子 / 只做环顶 / 不参与环） | 两种都要翻 |

线段树维护 `all`（区间总点数）与 `black`（黑点数），翻转就是 `black = all - black` 加懒标记；一次 `reverse(l, r, type)` 里 `type=1` 只翻 1 号树 + 3 号树，`type=2` 只翻 2 号树 + 3 号树，`type=3` 三棵全翻。

**关键一步（第二处）**：环上的定序 `cycleDfn(u)`——先按「重儿子在环上的位置」判断哪一侧是短侧，然后把除重儿子外的环点按 `pos` 顺序编号成 1/2 类，最后才编重儿子：

```cpp
int h = son[u];
bool near = pos[h] * 2 < cycleSum[u];
cyclel[u] = cntd + 1;
for (v : 方点 u 的环上圆点, v != 重儿子) {
    dfn[v] = ++cntd;
    dfnType[cntd] = ((near && pos[v] < pos[h]) || (!near && pos[v] > pos[h])) ? 1 : 2;
}
cycler[u] = cntd;
dfn[h] = ++cntd;
```

这样「环上除重儿子外的所有点」是 `[cyclel[u], cycler[u]]` 一段，重儿子紧跟在后面。

**关键一步（第三处）**：`flip(x, op)` 沿重链跳，遇到环就交给 `flipCycle`：

```cpp
while (x != 0) {
    int xtop = top[x];
    if (xtop > n || belongCycle[xtop] == 0) { reverse(dfn[xtop], dfn[x], op, ...); x = fa[xtop]; }
    else {
        if (x != xtop) { reverse(dfn[son[xtop]], dfn[x], op, ...); x = xtop; }
        flipCycle(belongCycle[x], x, op);
        x = cycleRoot[belongCycle[x]];
    }
}
```

`flipCycle` 在环内用「整段 + 单点补偿」拼出要翻的区间：按 `op` 和 `near` 判断该翻 `[cyclel, dfn[x]]` 还是 `[dfn[x], cycler]`，再看重儿子是否落在区间里决定要不要单独补翻 `dfn[h]`。

**状态与不变量**：`treel[u]/treer[u]` 是圆点 u 在树剖序上的子树区间（`dfs2` 进入时记 `cntd+1`、退出时记 `cntd`）；方点的环点区间 `[cyclel, cycler]` 也在这段序里。查询 = `query(dfn[x],dfn[x]) + query(treel[x],treer[x])`。

**边界与易错**：

- 初始全黑，所以 `build` 时 `dfnType==1` 的叶子只置 `all1=black1=1`，`dfnType==0`（方点）**三棵树都留 0**——方点不是真正的点，不参与计数。
- `prepare()` 里 tarjan 用来定序的 `dfn` 要清成 0 重来（`cntd = 0; dfn[i] = 0`），否则 `dfs2` 里的 `if (dfn[u] == 0)` 会走不到。
- 最后一步 `if (dfnType[dfn[i]] == 0) dfnType[dfn[i]] = 3`：圆点里没被标 1/2 的都是必经点，漏了这步会导致翻路径时该翻的点没翻。
- `reverse` 里的 `jobl > jobr` 要提前返回（空区间很常见：环上 x 就是 `cyclel` 那头的第一个点时）。
- 每个环边数是奇数（题意保证），所以 `pos[x]*2 == cycleSum` 不会发生，`near` 的二选一才不会歧义。

**自测**：

```
3 3 5
1 2
2 3
3 1
3 1
1 2
3 1
2 3
3 1
```

三角形 1-2-3，初始全黑。预期 `3 / 1 / 2`：先查全是 3；翻「2 到根的最短路」（2-1）→ 1白2白3黑，查得 1；翻「3 到根的最长路」（3-2-1）→ 1黑2黑3白，查得 2。第三个数抓「最长路要翻整条 3-2-1 而不是 3-1」——翻了 3-1 会得到 1。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：tarjan + 树剖 O(n+m)，每次操作 O(log²n)（重链跳 × 线段树），查询 O(log n)。空间 O(n+m)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 位置 | Java 原版 | C++ 转写 | 写错会怎样 |
| --- | --- | --- | --- |
| 大数组 | 类成员 `int[]`，GC 堆 | `inline static`（`_1`）/ 全局（`_2`） | 放局部变量会爆 8MB 栈 |
| 递归深度 | 栈空间由 JVM 给 | n = 5e5 时必加 `-Wl,--stack,268435456`，或改用 `_1` 的迭代 tarjan | 段错误（Windows 上是 0xC00000FD） |
| 高精度 | `BigInteger` | 十进制字符串乘小整数（P4129 的 `multiply`） | 用 `long long` 会溢出 |
| 边编号 | Java 里也可能 1 起 | **必须从 1 起，`cntg=1`** | `e^1` 映射到 0 号边，tarjan 死循环或错判 |
| 乘法取模 | `long` 中间量 | `long long`，`f[i-2]*(i-1)` 可到 1e14 | 用 `int` 溢出成负数 |
| 输入输出 | `Scanner`/`BufferedReader` | `cin/cout` + `ios::sync_with_stdio(false)` | 不加同步开关，1e6 边会 TLE |
| 排序 | `Arrays.sort(Integer[])` | 手写快排比较索引数组的 `dfn`/`cycleLen`（`_2` 用 `std::sort` + lambda） | 直接排值不排索引，链式前向星对不上 |
| 栈（tarjan 的 sta） | `int[] sta` + `top` | 同 | 弹栈写成弹到 u 而不是 v |

<details>
<summary>编译、自测与验证记录（点开）</summary>

**编译**：18 个文件全部通过

```
$env:TMP="$PWD\tmpdir\tmp"
../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall -Wl,--stack,268435456 xxx.cpp -o xxx.exe
```

| 文件 | 结果 |
| --- | --- |
| ShowDetail1 / ShowDetail2 | 通过 |
| Code01_CactusDeleteEdge1 / 2 | 通过 |
| Code02_CactusAddEdge1 / 2 | 通过 |
| Code03_CactusLongestRoute1 / 2 | 通过 |
| Code04_CactusIndependentSet1 / 2 | 通过 |
| Code05_CactusDiameter1 / 2 | 通过 |
| Code06_CactusShortestPaths1 / 2 | 通过 |
| Code07_MaximumOfShortestPath1 / 2 | 通过 |
| Code08_CactusPathFlip1 / 2 | 通过 |

0 error，0 warning。本题集没有 `tests.cpp`，自测是人工构造的小数据，`_1` 与 `_2` 各跑一遍比对。

**实跑输出**（每行「输入 → 输出」，`_1`/`_2` 完全一致）：

| 题 | 输入 | 输出 |
| --- | --- | --- |
| ShowDetail | `3 3 / 1 2 1 / 2 3 1 / 3 1 1` | `1 dfn=1 low=1 fromWeight=1` … `stack : 1 3 2` |
| Code01 | `5 2 / 4 1 2 3 1 / 4 1 4 5 1` | `16` |
| Code01 | `4 1 / 5 1 2 3 4 1` | `5` |
| Code01 | `4 6` + K4 六条边 | `0` |
| Code02 | `3 / 3 2 / 1 2 / 2 3 / 4 4 / 1 2 / 2 3 / 3 4 / 4 1 / 5 6 / 1 2 / 2 3 / 3 1 / 1 4 / 4 5 / 5 1` | `2 / 1 / 1` |
| Code03 | `5 6` 两三角共点 | `6` |
| Code03 | `3 3` 单三角 | `3` |
| Code04 | `3 3` 三角 + 权 `1 2 3` | `3` |
| Code04 | `5 6` 两三角共点 + 权 `1 5 5 4 4` | `9` |
| Code05 | `7 2 / 7 1 2 3 4 5 6 1 / 2 1 7` | `4` |
| Code05 | `5 2 / 4 1 2 3 1 / 4 1 4 5 1` | `2` |
| Code06 | `4 4 3 / 1 2 1 / 2 3 1 / 3 1 1 / 3 4 2 / 1 2 / 1 4 / 2 4` | `1 / 3 / 3` |
| Code07 | `5 5 / 1 2 5 / 2 3 1 / 3 1 1 / 3 4 1 / 4 5 1 / 3 / 2 1 2 / 2 1 5 / 3 2 4 5` | `2 / 3 / 3` |
| Code08 | `3 3 5 / 1 2 / 2 3 / 3 1 / 3 1 / 1 2 / 3 1 / 2 3 / 3 1` | `3 / 1 / 2` |

**待核实**：

1. P4244 数据范围、边只出现一次的条件以及 P5236 的 `300 ms` 时限已按洛谷题面核对。
2. P5236 两份实现能否通过原站的满范围数据，需要原站实测。
3. P4129 的 `∏(环边数+1)` 已用题面样例算术 `6+4+6×4+1 = 35` 核对；其余各题的公式用代码 + 手推小数据交叉验证，未逐题提交原站。

</details>
