# 207【挺难】Johnson全源最短路、传递闭包与图上应用

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集分两块。前半是 **Johnson 算法**：负权图的全源最短路，先 SPFA 求一遍势能 `h[]` 把负边重标号成非负，再对每个源跑 Dijkstra。后半是 **传递闭包**：用 bitset 把 Floyd 的「行或」压进 64 位，`O(n^3/64)`，然后拿它去解一整串图论判断题——连通数、名次是否确定、还差多少条关系、路径最小瓶颈、拓扑序最早确定时刻。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| Johnson 全源最短路（反向索引堆版） | 洛谷 P5905 | [Code01_JohnsonAlgorithm1.cpp](../cpp/class207/Code01_JohnsonAlgorithm1.cpp) | ACM：`n m` + `m` 条 `u v w`；负环输出 `-1`，否则 `n` 行 `Σ j·dist(i,j)` |
| Johnson 全源最短路（priority_queue 版） | 洛谷 P5905 | [Code01_JohnsonAlgorithm2.cpp](../cpp/class207/Code01_JohnsonAlgorithm2.cpp) | 同上，只换堆实现 |
| 传递闭包 | 洛谷 B3611 | [Code02_TransitiveClosure1.cpp](../cpp/class207/Code02_TransitiveClosure1.cpp) | `n` + `n×n` 的 0/1 矩阵；输出关系矩阵（空格分隔） |
| 传递闭包（注释版整理） | 洛谷 B3611 | [Code02_TransitiveClosure2.cpp](../cpp/class207/Code02_TransitiveClosure2.cpp) | 同上 |
| 连通数 [JSOI2010] | 洛谷 P4306 | [Code03_Connectivity1.cpp](../cpp/class207/Code03_Connectivity1.cpp) | `n` + `n` 行 01 串；输出可达有序点对个数（含自己到自己） |
| 连通数（注释版整理） | 洛谷 P4306 | [Code03_Connectivity2.cpp](../cpp/class207/Code03_Connectivity2.cpp) | 同上 |
| 确定名次 Cow Contest | 洛谷 P2419 | [Code04_Contest1.cpp](../cpp/class207/Code04_Contest1.cpp) | `n m` + `m` 条 `a b`；输出名次已确定的牛数 |
| 确定名次（注释版整理） | 洛谷 P2419 | [Code04_Contest2.cpp](../cpp/class207/Code04_Contest2.cpp) | 同上 |
| 需要关系 Ranking the Cows | 洛谷 P2881 | [Code05_Ranking1.cpp](../cpp/class207/Code05_Ranking1.cpp) | `n m` + `m` 条 `a b`；输出还需补的关系数 |
| 需要关系（注释版整理） | 洛谷 P2881 | [Code05_Ranking2.cpp](../cpp/class207/Code05_Ranking2.cpp) | 同上 |
| 有向图与查询 | AtCoder ABC287 H | [Code06_DirectedGraphAndQuery1.cpp](../cpp/class207/Code06_DirectedGraphAndQuery1.cpp) | `n m` + `m` 条 + `q` + `q` 条 `s t`；每行输出最小路径瓶颈 |
| 有向图与查询（注释版整理） | AtCoder ABC287 H | [Code06_DirectedGraphAndQuery2.cpp](../cpp/class207/Code06_DirectedGraphAndQuery2.cpp) | 同上 |
| 排序 Sorting It All Out | 洛谷 P1347 | [Code07_Sorting1.cpp](../cpp/class207/Code07_Sorting1.cpp) | `n m` + `m` 条 `A<B`；三选一输出 |
| 排序（注释版整理） | 洛谷 P1347 | [Code07_Sorting2.cpp](../cpp/class207/Code07_Sorting2.cpp) | 同上 |
| 随机对拍 + 手算样例 | 无 | [tests.cpp](../cpp/class207/tests.cpp) | 无输入，跑完打 `all pass (N checks)` |

> `Code01~Code07` 里每个 `_2` 版本，原 java 文件的正文都被整段注释掉了（里面贴的是 C++ 代码），这里整理成合法、可编译的 cpp，算法与 `_1` 完全同源，只换实现载体（`priority_queue` / `std::bitset` / 相同的 `check()`）。两版都保留，因为课上老师就是这么对比的。

---

## 一、Johnson 全源最短路（Code01_JohnsonAlgorithm1 / 2）

**题意**：有向图 `n ≤ 3000`、`m ≤ 6000`，边权可能为负。有负环输出 `-1`；否则对每个源点 `i` 输出 `Σ j × dist(i,j)`，不可达按 `1e9` 计，自己到自己记 `0`。

**核心思想**：全源最短路的两种做法各自残缺——`n` 次 Dijkstra 处理不了负边，`n` 次 SPFA 在稠密图上会被卡成 `O(nm)` 的平方级。Johnson 把两者拼起来：

1. 造一个超级源点 `0`，向每个点连一条 `0` 权边。跑一遍 SPFA 求出 `h[v] = dist(0, v)`。若某点入队次数超过 `n`，说明有负环，直接输出 `-1`。
2. 把所有边重标号：`w'(u,v) = w(u,v) + h[u] - h[v]`。由三角不等式 `h[v] ≤ h[u] + w` 得 `w' ≥ 0`，负边全被推平。
3. 对每个源跑 Dijkstra（这里用 064 的反向索引堆），真实距离用 `真实 = dist' - h[s] + h[v]` 还原。

**关键代码**：

```cpp
// 超级源点 0 向所有点连 0 权边，SPFA 求势能 h[]，顺便判负环
if (C::spfa(virtualNode)) {
    cout << "-1" << '\n';
} else {
    // 重标号：w' = w + h[u] - h[v] >= 0
    for (int u = 1; u <= C::n; u++) {
        for (int e = C::head[u]; e > 0; e = C::nxt[e]) {
            int v = C::to[e];
            C::weight[e] += C::h[u] - C::h[v];
        }
    }
    for (int i = 1; i <= C::n; i++) {
        C::dijkstra(i);
        long long ans = 0;
        for (int j = 1; j <= C::n; j++) {
            // 还原：dist'(i,j) - h[i] + h[j]
            ans += 1LL * j * (C::dist[j] - C::h[i] + C::h[j]);
        }
        cout << ans << '\n';
    }
}
```

`spfa` 里的负环判定就是最朴素的一句：某点**入队次数** `++update[v] > n` 就返回 true（`h[v]` 每被松弛成功才可能再次入队，被松弛超过 `n` 次必然绕了环）。

**为什么重标号能消掉负权**：对任意边 `(u,v)`，`h` 是超级源点的最短路，所以 `h[v] ≤ h[u] + w(u,v)`，移项就是 `w + h[u] - h[v] ≥ 0`。同时任意一条 `s→t` 路径的权值只整体平移了 `h[s] - h[t]`（中间点全抵消），所以最短路结构不变，比例不变，只差一个常数。

**复杂度**：SPFA `O(nm)` 最坏，`n` 次 Dijkstra `O(n·m·log n)`。实测 `n=3000, m=6000` 随机负权图约 **230 ms**（两版都在这个量级）。

**易错点**：

- 还原公式方向别写反，是 `dist' - h[i] + h[j]`，不是 `+ h[i] - h[j]`。
- `ans` 必须 `long long`，`j × dist` 在 `n=3000`、`dist≈1e9` 时会爆 int，答案最大到 `3e12` 级。
- 重标号只改 `weight[]`，`dist` 还是「重标号后」的距离，别拿去直接当答案。
- 超级源点的 `0` 号下标要独占一格，所以 `head/to/nxt/weight` 数组开 `10001`，建图时 `++cntg` 从 1 开始，`0` 当每条链的终止标记。
- 反向索引堆里 `where[v]` 有三种状态：`-1` 没进过堆、`-2` 已经出堆定型、`>=0` 在堆上的位置，`addOrUpdateOrIgnore` 就靠它分流。

---

## 二、传递闭包（Code02_TransitiveClosure1 / 2）

**题意**：给 `n ≤ 100` 个点的有向图邻接矩阵，求关系矩阵：`i` 经过**至少一条边**能到 `j` 则 `b[i][j]=1`（注意是至少一条，所以先不置对角线）。

**核心思想**：Floyd 的「或」版本，又叫 Warshall。把 `dp[i]` 存成 `bitset<101>`，三重循环最内层从 `O(n)` 个点变成一次 64 位 `|`。

**关键代码**：

```cpp
static void floyd() {
    for (int bridge = 1; bridge <= n; bridge++) {
        for (int i = 1; i <= n; i++) {
            // i 能到 bridge，那么 bridge 能到的点 i 也都能到
            if (dp[i][bridge]) {
                dp[i] |= dp[bridge];
            }
        }
    }
}
```

**复杂度**：`O(n^3/64)`，`n=100` 时基本是常数级。

**易错点**：

- 循环顺序必须是 `bridge` 在外、`i` 在内，而且判断的是 `dp[i][bridge]`（`i` 到中点），不是 `dp[bridge][i]`。
- 因为「至少一条边」，B3611 不能预置 `dp[i][i]=1`，否则自环被凭空造出来。反向的 P4306 就必须预置，见下一题。
- 输出每个格子后带一个空格，行末也要换行，评测按格式比。

---

## 三、连通数（Code03_Connectivity1 / 2）

**题意**：`n ≤ 2000` 的有向图邻接矩阵（按字符读），统计满足 `i` 可达 `j` 的有序对个数，自己到自己算可达。

**核心思想**：同一套 bitset 闭包，但**先手动把对角线置 1**，之后 `ans = Σ dp[i].count()`，一行就能数完。

**关键代码**：

```cpp
// 主动设置对角线：每个点都能到达自己
for (int i = 1; i <= C::n; i++) {
    C::dp[i][i] = true;
}
C::floyd();
int ans = 0;
for (int i = 1; i <= C::n; i++) {
    ans += (int)C::dp[i].count();
}
cout << ans << '\n';
```

**复杂度**：`O(n^3/64)`，`n=2000` 时实测 **约 0.35 s**（4 MB 输入的稠密度）。

**易错点**：

- 输入是字符 `'0'/'1'` 一整行连着，要用 `char` 读，别当整数读。
- `count()` 返回 `size_t`，累加到 `int` 时要强转，不然 `-Wall` 会报符号比较。
- 对角线必须在 `floyd` **之前**置，置晚了闭包已经算完，自己到自己永远是 0。
- 这题的「含自己」和 B3611 的「不含自己」是一对，别把两题的初始化写成一样的。

---

## 四、确定名次（Code04_Contest1 / 2）

**题意**：`n ≤ 100` 头牛，给 `m` 条 `a` 强于 `b`，问有多少头牛的名次已经完全确定。

**核心思想**：名次确定 ⟺ 它和其余 `n-1` 头牛**每一对**都能分出强弱。所以闭包之后，对每个无序对 `(i,j)`，只要 `dp[i][j] || dp[j][i]` 就给两边的计数各加 1，最后数 `cnt[i] == n-1`。

**关键代码**：

```cpp
C::floyd();
// 每对 (i, j) 只要能分出强弱，两边各记一次
for (int i = 1; i <= C::n; i++) {
    for (int j = i + 1; j <= C::n; j++) {
        if (C::dp[i][j] || C::dp[j][i]) {
            C::cnt[i]++;
            C::cnt[j]++;
        }
    }
}
int ans = 0;
for (int i = 1; i <= C::n; i++) {
    if (C::cnt[i] == C::n - 1) {
        ans++;
    }
}
```

**复杂度**：`O(n^3/64 + n^2)`。

**易错点**：

- 不能只数 `dp[i].count() + dp[j][i]` 那种「自己到别人的行数 + 别人到自己」——必须是无序对逐个判，因为一个点既可能赢别人也可能输别人，两边都要算。
- `cnt` 数组记得清零（静态数组默认是 0，但如果一个 main 里跑多组就要重置）。
- 闭包用的 `i` 和 `n-1` 都是 1-indexed，别拿 `dp` 从 0 开始。

---

## 五、需要关系（Code05_Ranking1 / 2）

**题意**：`n ≤ 1000`，已知 `m` 条强弱关系，问还要再问多少次（每条一次 `a>b` 的询问）才能保证排出完整名次。

**核心思想**：完整名次要求任意两点可比。闭包之后，还「互不可比」的无序点对就必须问一次，所以答案就是这类点对的数量。这题是 P2419 的补集视角：一个数「能比的」，一个数「不能比的」。

**关键代码**：

```cpp
C::floyd();
int need = 0;
for (int i = 1; i <= C::n; i++) {
    for (int j = i + 1; j <= C::n; j++) {
        if (!C::dp[i][j] && !C::dp[j][i]) {
            need++;
        }
    }
}
cout << need << '\n';
```

**复杂度**：`O(n^3/64)`，`n=1000` 时 `bitset` 版很快。

**易错点**：

- 只遍历 `j > i`，一对只算一次，别写成双重全循环。
- 「互补」的那个条件要两个都是假：`!dp[i][j] && !dp[j][i]`，写成一个 `!` 就错了。
- 这题没预置对角线，也没必要——`i==j` 时本来就不会进循环。

---

## 六、有向图与查询（Code06_DirectedGraphAndQuery1 / 2）

**题意**：`n ≤ 2000` 的有向图，一条路径的「代价」定义为路径上**点的最大编号**（含起点终点）。`q` 条询问 `(s,t)`，求最小代价，不可达输出 `-1`。

**核心思想**：把「按编号从小到大加点」的过程和 Floyd 的三重循环对齐。`bridge` 从 1 扫到 `n`，每扫完一轮，`dp` 里就是「只允许用 `≤ bridge` 的点当中转」的闭包。第 `bridge` 轮结束后，如果 `dp[s][t]` 第一次为真，就说明最优路径的最大编号正好是 `bridge`，答案取 `max(bridge, s, t)`（起点终点本身也算进代价）。

**关键代码**：

```cpp
static void floyd() {
    for (int i = 1; i <= q; i++) {
        ans[i] = -1;
    }
    // bridge 从小到大，第一次连通的时刻，最大编号就是答案
    for (int bridge = 1; bridge <= n; bridge++) {
        for (int i = 1; i <= n; i++) {
            if (dp[i][bridge]) {
                dp[i] |= dp[bridge];
            }
        }
        for (int i = 1; i <= q; i++) {
            if (ans[i] == -1 && dp[s[i]][t[i]]) {
                ans[i] = max(bridge, max(s[i], t[i]));
            }
        }
    }
}
```

**复杂度**：`O(n^3/64 + qn)`。

**易错点**：

- 边做边回答，查询扫描必须放在每轮 `bridge` 的闭包**之后**，放前面就漏掉「以 `bridge` 为中转」的新增可达。
- 答案的下界是 `max(s,t)`，光用 `bridge` 会在 `s=t=2000` 但直连边很早就存在时答错（`bridge` 可能只有 5）。
- `ans` 初值 `-1` 兼作「还没答」的标记，所以有 `ans[i] == -1` 这个守卫。
- 自环、重边不用特殊处理，`dp[a][b]=1` 直接覆盖。

---

## 七、排序（Code07_Sorting1 / 2）

**题意**：`n ≤ 26` 个字母，按顺序给 `m` 条 `A<B`。求：第几条关系后能唯一确定完整顺序 → 输出 `Sorted sequence determined after k relations: xxx.`；第几条关系后出现矛盾 → `Inconsistency found after k relations.`；全部加完仍不确定 → `Sorted sequence cannot be determined.`

**核心思想**：每加一条边就重跑一次闭包，然后 `check()` 三态判定：`dp[i][i]` 为真说明有环（矛盾）；存在 `i,j` 互不可达说明顺序不唯一；两者都不犯就是定序。一旦拿到 1 或 2 立刻停，记下这是第几条。最后按 `order[n - dp[i].count()] = 'A'+i-1` 还原序列。

**关键代码**：

```cpp
// 顺序未确定返回 0，顺序确定返回 1，出现矛盾返回 2
static int check() {
    for (int i = 1; i <= n; i++) {
        if (dp[i][i]) {
            return 2;            // 自己可达自己 = 有环
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (!dp[i][j] && !dp[j][i]) {
                return 0;        // 有不可比的点对
            }
        }
    }
    return 1;
}
```

定序之后的名次公式：`dp[i]` 里装的全是「`i` 能到的点」，也就是比 `i` 大的字母，个数记为 `c`，那么 `i` 排第 `n-c` 位（1-indexed）。

**复杂度**：每加一条边一次 `O(n^3/64)`，总共 `O(m·n^3/64)`，`n ≤ 26` 完全是常数。

**易错点**：

- 「先矛盾还是先定序」：必须每加一条边就判，且**一旦确定就 break**——后面的边即使会造成矛盾也不能再改答案，题目要的是「首次」。
- 输出格式里有句号：`Sorted sequence determined after 4 relations: ABCD.`，冒号后空格、末尾点号，一个字符都别漏。
- `order` 下标是 `n - count()`，用 `(int)` 转一下；`count()` 是 `size_t`。
- 边存成 `a[i], b[i]` 而不是在 main 里边读边建，因为 `compute()` 要能重放前 `k` 条。

---

## C++ 移植要点

1. **`BitSet[]` → `bitset<MAXN>`**：Java 的 `new BitSet[n+1]` 换成 `inline static bitset<MAXN> dp[MAXN]`，`dp[i].or(dp[j])` 换成 `dp[i] |= dp[j]`，`cardinality()` 换成 `count()`。
2. **`count()` 返回 `size_t`**：`ans += (int)dp[i].count()`、`order[n - (int)dp[i].count()]`，不加 `(int)` 在 `-Wall` 下会有符号转换警告。
3. **大数组全部静态/全局**：`dp[2001]` 的 bitset 数组、链式前向星、`dist/heap/h/que` 都放 `inline static`，绝不落栈——`n=2000` 的 bitset 数组就有 500 KB，栈上必炸。
4. **链式前向星**：Java 的 `int[] head, next, to, weight` 平移到 C++ 静态数组，`cntg` 从 1 开始，`0` 作链尾标记，遍历写 `for (int e = head[u]; e > 0; e = nxt[e])`。
5. **`FastReader` / `PrintWriter` → 快读快写**：Java 内部类全部删掉，`ios::sync_with_stdio(false); cin.tie(nullptr);` 就够快，实测 4 MB 输入没有压力。
6. **类名保留**：每个 `public class CodeXX_Xxx` 变成 `struct CodeXX_Xxx`，方法一律 `static`，最后 `#ifndef NO_MAIN` 包住 `main`，这样 `tests.cpp` 可以 `#define NO_MAIN` 后整包 include 做对拍。
7. **堆的两版**：`Code01_..._1` 是 064 课手写的反向索引堆（`heap/where/heapSize` + `heapInsert/heapify/addOrUpdateOrIgnore/pop`）；`_2` 换成 `std::priority_queue<HeapNode>`，靠 `operator<` 里写 `dist > other.dist` 掰成小根堆，再配 `vis[]` 跳过过期项。
8. **SPFA 队列扩容**：原 Java 写死 `que[5000001]`，但单点入队上限是 `n+1`、总量上限是 `(n+1)^2`，`n=3000` 时约 9.0e6 已经越过 5e6。官方数据碰不到，随机重负环会踩到（实测 `0xC0000005` 访问越界）。这里改成 `vector<int> que`，在 `spfa()` 开头按 `(n+1)*(n+2)` 一次 `assign`，下标写法 `que[++qr]` 一点没动。
9. **`>>>` 与 `>>`**：本集没有用到无符号右移（没有哈希、没有状压位序运算），全部是有符号下标运算，按原样写 `>>` 即可，无需留意差异。
10. **输出格式**：B3611 每个数后面带空格；P5905 每个源点一行；P1347 三种句子里的空格、冒号、句号照抄。

---

## 正确性验证

`cpp/class207/tests.cpp` 用 `#define NO_MAIN` + include 全部 14 个 cpp，逐个跟暴力对拍：

| 组 | 对拍方式 | 组数 |
| --- | --- | --- |
| 传递闭包 | DFS 求可达矩阵 vs `dp` | 300 |
| 连通数 | 逐点 DFS 求可达集合再数 | 300 |
| 确定名次 | 闭包暴力 vs `cnt` | 300 |
| 需要关系 | 闭包暴力数不可比对 | 300 |
| 有向图查询 | 按阈值 `k` 建子图 BFS 当 oracle | 200 |
| 排序 | 每条边重跑 DFS 闭包 + 三态判定 | 400 |
| Johnson | 每源 Bellman-Ford 判负环 + 求最短路 | 600 |

跑完输出 `all pass (24223 checks)`，全部通过（两张表 + 手算样例一并计入）。

手算样例（都在 `main` 里跑过，两版结果一致）：

- B3611：4 点环 `1→2→3→4→1`，输出 4×4 全 1。
- P4306：同一个环，`n=4`，答案 `16`（4 个点各能到 4 个点，含自己）。
- P2419：`1>2>3>4` 全序，答案 `4`。
- P2881：只有 `1>2`、`3>4` 两条独立关系，`need = 4`。
- ABC287H：`n=5`、边 `1→2,1→3,2→4,3→4,4→5`，问 `(1,5)` 答 `5`、`(2,5)` 答 `5`、`(1,3)` 答 `3`。
- P1347：经典三组，分别输出 `Sorted sequence determined after 4 relations: ABCD.`、`Inconsistency found after 2 relations.`、`Sorted sequence cannot be determined.`。
- Johnson：`n=3`、边 `1→2 (-1), 2→3 (-2), 1→3 (5)`，输出 `-11 / 999999994 / 3000000000`；`n=2` 带 `1→2 (1), 2→1 (-3)` 的负环，输出 `-1`。

性能实测（含进程启动开销）：P4306 `n=2000` 约 0.35 s；Johnson `n=3000, m=6000` 随机负权约 0.23 s。

---

## 本集小结

Johnson = 「SPFA 求势能 + 重标号 + n 次 Dijkstra」，一句话把负权变非负；传递闭包 = 「bitset 把 Floyd 的行或压成 64 位」，`O(n^3/64)` 之后，名次、连通、最小瓶颈这些「可达性判断题」全变成 `dp` 上数格子。

**一句话记住**：负权全源用 Johnson，可达关系用 bitset 闭包——闭包算完，答案基本就是数格子的活。