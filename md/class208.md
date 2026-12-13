# 208【挺难】网络最大流系列算法详解（FF、EK、Dinic、ISAP、HLPP）

> 视频：[算法讲解208（B站 · 左程云）](https://www.bilibili.com/video/BV1WD456UEKd)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：只做一道题——洛谷 P3376 网络最大流，但要把 EK、Dinic、ISAP、HLPP 四种算法各写一遍（HLPP 换到加强版 P4722）。前三个共用「残量网络 + 反向边反悔 + 增广路」这一套底座，区别只在怎么挑增广路、什么时候重跑 BFS；HLPP 干脆不找增广路，改成预流推进。竞赛里默认用 Dinic。

**先学什么**：PPT 第 1 页原话是「讲解059 ~ 讲解065 - 必备阶段的图内容」「讲解153 - Splay树、势能分析法（本节课分析HLPP算法的复杂度，需要势能分析法）」。对应 [059 建图、链式前向星、拓扑排序](../notes/class059.html)、[060 拓扑排序的扩展技巧](../notes/class060.html)、[061 最小生成树](../notes/class061.html)、[062 宽度优先遍历及其扩展](../notes/class062.html)、[063 双向广搜](../notes/class063.html)、[064 Dijkstra算法、分层图最短路](../notes/class064.html)、[065 A星、Floyd、Bellman-Ford与SPFA](../notes/class065.html)，以及 [153 Splay树](../notes/class153.html)。

## 题目目录

- [EK（Edmonds-Karp）](#p1)
- [Dinic](#p2)
- [ISAP](#p3)
- [HLPP（最高标号预流推进）](#p4)

**文件**：

| 算法 | 题目 / 数据范围 | C++ 文件 | 说明 |
| --- | --- | --- | --- |
| EK | [P3376](https://www.luogu.com.cn/problem/P3376)，`n≤200 m≤5000`，`0≤w<2³¹` | [Code01_EdmondsKarp1.cpp](../cpp/class208/Code01_EdmondsKarp1.cpp) / [Code01_EdmondsKarp2.cpp](../cpp/class208/Code01_EdmondsKarp2.cpp) | 1 是 Java 直译（`struct`），2 是原文件里整段注释掉的 C++，整理成全局变量风格 |
| Dinic | 同上 P3376 | [Code02_Dinic1.cpp](../cpp/class208/Code02_Dinic1.cpp) / [Code02_Dinic2.cpp](../cpp/class208/Code02_Dinic2.cpp) | 同上，两份逻辑逐行一致 |
| ISAP | 同上 P3376 | [Code03_ISAP1.cpp](../cpp/class208/Code03_ISAP1.cpp) / [Code03_ISAP2.cpp](../cpp/class208/Code03_ISAP2.cpp) | 同上，含「隐蔽的坑点」注释 |
| HLPP | [P4722](https://www.luogu.com.cn/problem/P4722)（加强版），`n≤1200 m≤120000`，`c≤2³¹-1` | [Code04_HLPP1.cpp](../cpp/class208/Code04_HLPP1.cpp) / [Code04_HLPP2.cpp](../cpp/class208/Code04_HLPP2.cpp) | 同上，只有它开到 1200 点 |
| 对拍 | — | [tests.cpp](../cpp/class208/tests.cpp) | `#define NO_MAIN` 一次 include 四个结构体，5 组对拍 |

输入格式四份 `main` 一样：`n m s t`，接着 `m` 行 `u v w`；输出一个整数最大流。

---

## 一、Code01：EK（Edmonds-Karp）

**题目**：洛谷 P3376，`n` 点 `m` 条有向边，求 `s` 到 `t` 的最大流。`1≤n≤200`、`1≤m≤5000`、`0≤w<2³¹`。FF 是「随便找一条增广路」，EK 只是把「随便」换成 BFS 找边数最少的那条。

**关键观察**：残量网络里每条边记的是「还能推多少」，推 `k` 就把正向边减 `k`、反向边加 `k`——反向边就是反悔位，把水从 `v` 推回 `u` 等价于撤销之前 `u→v` 的一部分流量。没有它，第一次挑错路就再也回不来。正反边用 `e ^ 1` 配对，所以边号从 1 开始、0 号位置留作「没有边」的哨兵。最大流最小割定理保证：增广到 BFS 找不到 `s→t` 的剩余路径时，当前流就是最大流（此时从 `s` 可达的点构成一个割，割容量正好等于当前流量）。另外，EK 每次只增广**一条**路，BFS 一碰到 `t` 就返回，队列里剩下的点不用搜。

**关键一步**：

```cpp
static void bfs(int s, int t) {
    fill(flow + 1, flow + n + 1, -1LL);
    flow[s] = INF;
    int l = 1, r = 0;
    que[++r] = s;
    while (l <= r) {
        int u = que[l++];
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e], lim = limit[e];
            if (lim > 0 && flow[v] == -1) {
                flow[v] = min(flow[u], (long long) lim);
                pre[v] = e;
                if (v == t) return;
                que[++r] = v;
            }
        }
    }
}
```

增广时 `for (int u = t; u != s; u = to[pre[u] ^ 1])`：`pre[u]` 是「父亲 → `u`」的边，`pre[u] ^ 1` 是反向边，`to[]` 正好给出父亲，不必另存 `from`。

**边界与易错**：

1. 反向边一定要加容量：`limit[pre[u] ^ 1] += (int) flow[t];`。删掉这一行，下面的 6 点自测会从 `2` 掉到 `1`（本次已实测）。
2. `flow` 是 `long long`，`INF = 1LL << 60`；`limit` 是 `int` 够用（单边 `w < 2³¹`），但答案可以到 `m × (2³¹-1) ≈ 1e13`，所以 `ans` 必须 `long long`。
3. `min(flow[u], (long long) lim)` 的强制转换别省，`int` 和 `long long` 直接进 `min` 会推导失败。
4. `cntg = 1`，边号 2/3、4/5 一组；循环条件写 `e > 0`，0 是哨兵。
5. 原图每条边都要补一条容量 0 的反向边，否则 `e ^ 1` 全错位。
6. BFS 结束条件写 `flow[t] == -1`（无路），别用 `flow[t] == 0`——有路但容量被算成 0 的情况不存在，这么写是误解。

**自测**（本次已运行）：

1. P3376 官方样例，四个算法 8 个可执行文件都输出 `50`：

```
4 5 4 3
4 2 30
4 3 20
2 3 20
2 1 30
1 3 40
```

2. 专门抓「忘记反向边」的 6 点图：`s=1`、`t=6`，两条 3 段路在中间打架。

```
6 7 1 6
1 2 1
1 3 1
2 4 1
3 5 1
3 4 1
4 6 1
5 6 1
```

正确流是 `1-2-4-6` 与 `1-3-5-6` 各 1，共 `2`；本实现输出 `2`，把反向容量更新删掉后本机实测输出 `1`——它先走了 `1-3-4-6`，`4-6` 被占满，`1-3` 也满了，剩下的水过不去，又不会用 `4→3` 把那一单位退回来。

**复杂度**：每次 BFS `O(n+m)`；不同增广路的长度不超过 `n` 种，每种长度最多 `m` 次增广，总增广次数 `O(nm)`，所以 `O(nm²)`。`n=200, m=5000` 的最坏上界很大，但实际图远跑不到，样例与随机数据都是毫秒级。

---

## 二、Code02：Dinic

**题目**：同一道 P3376。

**关键观察**：EK 一次 BFS 只榨出一条路，太亏。Dinic 先用 BFS 建**分层图**（只给 `dis[v] = dis[u] + 1` 的边分层），再沿分层图 dfs 连续增广，直到这一层网络再也推不动（形成**阻塞流**），才重跑一次 BFS。再加**当前弧优化**：`cur[u]` 记住 `u` 已经试到哪条边，本轮不回头，每条边每轮最多被扫一次。一次 BFS 管一批增广路，这是它比 EK 快的根本原因。`dis[v] == n` 当作「未访问」的哨兵：`n` 个点的分层深度最多 `n-1`，用 `n` 安全；循环结束条件就是 `dis[t] == n`。

**关键一步**：

```cpp
static long long dfs(int u, long long rest, int t) {
    if (u == t) return rest;
    long long flow = 0;
    for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
        cur[u] = e;
        int v = to[e], lim = limit[e];
        if (dis[u] + 1 == dis[v] && lim > 0) {
            long long k = dfs(v, min(rest, (long long) lim), t);
            flow += k;
            rest -= k;
            limit[e] -= (int) k;
            limit[e ^ 1] += (int) k;
        }
    }
    return flow;
}
```

`rest` 是父节点还能给的量，`flow` 是这棵子树实际推出去的量，两者必须分开：`rest` 减到 0 提前退出，`flow` 才是返回值。外层 `maxflow` 是「`bfs(s)`；`while (dis[t] != n) { ans += dfs(s, INF, t); bfs(s); }`」。

**边界与易错**：

1. `cur` 在**每次 bfs 之后**整体重置成 `head[i]`，不是每次 dfs 重置；漏了这步当前弧优化失效，最坏退化。
2. `dis[t] == n` 是结束条件；`dis` 的「未访问」哨兵是 `n`，不是 `-1`。
3. `rest` 和 `flow` 别混：返回值用 `flow`，判断提前退出用 `rest`。
4. dfs 递归深度 = 分层图长度 ≤ `n = 200`，Windows 默认 1MB 栈也够，保留递归即可（本集按要求没改迭代）。
5. `limit[e] -= (int) k` 显式窄化，避免告警；`k ≤ lim` 保证不丢值。
6. 边号仍从 1 开始、`e > 0` 哨兵；`limit[e ^ 1]` 加回退量这一行绝对不能省。

**自测**（本次已运行）：

1. P3376 官方样例 → `50`（与 EK/ISAP/HLPP 一致）。
2. 中等规模 `n=200 m=5000`、容量随机到 `1e9`：Dinic 输出 `7368359660`，和 tests.cpp 里独立写的 vector 版 Dinic 完全一致；这个数已经超过 `2³²`，正好验证 `long long` 是必须的。
3. 300 组随机小图（`n≤6`、边 ≤12、容量 0..8、含自环与平行边）与暴力枚举最小割对拍全部一致（跑在 tests.cpp 里）。

**复杂度**：`O(n²m)`。每轮 BFS `O(m)`，最多 `n` 轮（每轮最短增广路长度至少 +1）；每轮内每个点的当前弧只前进，所有边合计 `O(m)`，所以每轮增广 `O(nm)` 上界，总 `O(n²m)`。随机图上远小于上界。

---

## 三、Code03：ISAP

**题目**：同一道 P3376。

**关键观察**：Dinic 每轮都要重跑 BFS，浪费。ISAP 只在开头从**汇点**反向 BFS 一次（走 `limit[e ^ 1] > 0`，即正向边还有剩余容量），得到每个点到汇点的距离标号 `dis[]`；之后增广只走 `dis[u] == dis[v] + 1` 的合法边。某个点推不动了，就**就地抬标号**：`dis[u] = min{dis[v] : 残量边 u→v 还有容量} + 1`，不重跑整张图。`gap[i]` 记标号恰好为 `i` 的点数，重标号时若 `--gap[旧标号] == 0`，说明这一层被挖断，源点再也到不了汇点，直接 `dis[s] = n` 收工——这就是 gap 优化。结束条件因此是 `while (dis[s] != n)`。

**关键一步**：

```cpp
if (rest > 0) {
    if (--gap[dis[u]] > 0) {
        int lowest = n - 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (u != v && limit[e] > 0) lowest = min(lowest, dis[v]);
        }
        // 隐蔽的坑点：非源点 u 本次推流成功时，父节点也是可用邻居
        if (u != s && flow > 0) lowest = min(lowest, dis[u] + 1);
        dis[u] = lowest + 1;
        gap[dis[u]]++;
        cur[u] = head[u];
    } else {
        dis[s] = n;   // 断层，结束
    }
}
```

父节点那行的道理：dfs 从父节点 `p` 下来时，`p → u` 被推了 `flow`，但它的反向边 `u → p` 要等**回到 `p` 之后**才加上容量。此刻在 `u` 里扫边，`u → p` 还是 0，扫不到 `p`；可 `p` 的标号是 `dis[u] + 1`，确实是能回去的邻居，所以单独补上。

**边界与易错**：

1. 反向 BFS 判的是 `limit[e ^ 1] > 0`：从 `u` 反向走到 `v`，看的是残量网络里 `v → u` 还剩多少。判成 `limit[e] > 0` 就成了沿正向边乱走，标号不再是「到汇点的距离」，增广条件全错。
2. `--gap[dis[u]]` 必须先减再判，别写成 `if (gap[dis[u]]-- == 0)`——那样判断用的是旧值。
3. `cur[u] = head[u]`：重标号后当前弧回到头，否则停在死边上。
4. 源点不参与重标号（`u != s` 才抬），`dis[s] = n` 只在 gap 断层时写。
5. 反向 BFS 时 `dis[v] == n` 才是未访问标记；汇点 `dis[t] = 0`，`gap[0]` 至少是 1。
6. 关于关键一步里那行「父节点」修正：本次把它整行删掉后，随机对拍 20000 组小图 + 3000 组中图 + 5000 组分层图，**答案 0 处不同**——它是标号质量的修正，不是答案正确性的开关（原作者标了「隐蔽的坑点」，保留即可，但别写成「删掉就错」）。

**自测**（本次已运行）：

1. P3376 官方样例 → `50`（8 个可执行文件之一）。
2. 交叉边图 `4 5 1 4 / 1 2 100 / 1 3 100 / 2 3 1 / 2 4 100 / 3 4 100` → `200`（不能把 `2→3` 的 1 算成第三条独立通路）。
3. 300 组随机小图与暴力最小割一致（在 tests.cpp 里）。初始 `bfs(t)` 开头会自己把 `dis/gap/cur` 重建一遍，所以多组数据只要重置 `n/m/cntg` 和 `head` 表；tests.cpp 每次就是 `fill(head, head+n+1, 0)`。

**复杂度**：`O(n²m)`。标号只增不减，单个点最多抬 `n` 次，全图重标号 `O(n²)` 次；每次重标号扫一遍残量出边，配合当前弧，合计 `O(n²m)`。

---

## 四、Code04：HLPP（最高标号预流推进）

**题目**：洛谷 P4722 加强版，`1≤n≤1200`、`1≤m≤120000`、`1≤c≤2³¹-1`，保证答案 ≤ `2³¹-1`（实现里仍用 `long long`）。

**关键观察**：不要增广路了，改成「预流」：源点先把出边全部灌满，中间点允许**暂时存水**，`excess[u] = 流入 - 流出`。`excess > 0` 且不是源汇的点叫活跃点。每次挑**标号最高**的活跃点，把水沿 `dis[u] == dis[v] + 1` 的边推出去；推不动（没有合法出边）就抬高标号到「残量邻居最小标号 + 1」。水最后全部汇到 `t` 或退回 `s`，`excess[t]` 就是最大流。最高标号优先的意义：高处的点先处理，水在低处汇集再统一送汇点，避免同一个点被反复灌满—推空。

初始化：从 `t` 反向 BFS 得到初始标号（`dis` 初值 `n+1` 表示还到不了汇点），然后把 `dis[s] = n`，比所有点都高，水才能从源点压出去。`gap` 剪枝：`relabel` 时如果 `gap[旧标号] == 1`（这一层只剩它自己），把 `[旧标号, n-1]` 层全部改成 `n+1`——这些点回不到汇点，只能把水退回源点，白推。

**关键一步**：

```cpp
static void discharge(int s, int t) {
    int u = bucket[highest];
    bucket[highest] = nextActive[u];
    int e = cur[u];
    while (excess[u] > 0) {
        cur[u] = e;
        if (e > 0) {
            int v = to[e], lim = limit[e];
            if (dis[u] == dis[v] + 1 && lim > 0) {
                if (v != s && v != t && excess[v] == 0) addActive(v);
                pushFlow(u, v, e, min(excess[u], (long long) lim));
            }
            e = nxt[e];
        } else {
            relabel(u);
            e = cur[u];
        }
    }
}
```

**边界与易错**：

1. 反向 BFS 后 `dis[s] == n+1` 说明汇点根本到不了源点，不连通，`maxflow` 直接返回 `0`。
2. `dis[s] = n` 必须写；否则源点不够高，水压不出去。`bucket`、`gap` 都开 `2n+1`：标号会到 `n+1`。
3. 源点预流只推 `dis[v] < n` 的邻居——到不了汇点的死区不灌，否则水积在那里空转。
4. `addActive(v)` 只在 `excess[v] == 0` 时调用，保证一个点同时只进桶一次；源汇不入桶；`highest` 在入桶时抬高、取桶头时 `bucket[highest] = nextActive[u]`。
5. `relabel` 里 gap 分支要把整层改标号并重置 `cur`；非 gap 分支取残量邻居的最小标号，`lowest` 初值用 `(n << 1) - 1` 当哨兵。
6. 自环在抬标号时跳过（`u != v`），否则 `dis[u]` 被自己卡死。
7. `excess` 是 `long long`，`limit` 是 `int`；`limit[e] -= k` 显式写 `(int) k`。
8. 全局状态只保证单次运行：`gap/excess/bucket` 都累积，多组数据或对拍前要手动清空（tests.cpp 里每次 `fill(excess...)`、`fill(gap...)` 并重置 `cntg/highest`）。

**自测**（本次已运行）：

1. `n=1200` 长链（`i → i+1`，容量 `1 + i % 3`，`i % 3 == 0` 的那条最窄为 1）→ 输出 `1`，与参考 Dinic 一致；1200 点的链用来把点数和路径长度同时拉满，确认迭代版推流在这么长的链上不崩、答案不歪。
2. `n=1200 m=120000` 随机图 → 输出 `47862100090`，和 vector 版 Dinic 一致；这个量级已经远超 `int`，确认 `excess` 必须 `long long`。
3. 不连通：`3 1 1 3 / 1 2 5` → 输出 `0`，走的是 `dis[s] == n+1` 的提前返回。
4. P3376 官方样例 → `50`（HLPP 同样能过普通版）。

**复杂度**：`O(n²√m)`。PPT 把证明拆成六项：重标号 `O(n²)`、重标号时扫边 `O(nm)`、当前弧推进 `O(nm)`、gap 改标号 `O(n²)`、饱和推流 `O(nm)`、非饱和推流 `O(n²√m)`。最后一项用势能分析：给点定义得分 `s(u) = ` 标号不超过 `u` 标号的点数，势能 `Φ = ` 活跃点得分之和，取阈值 `x = √m` 把阶段分成「短」（相邻活跃点标号差 ≤ x）和「长」（> x）分别估。课上明确说这一节要用到 153 讲的势能分析法。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类内静态数组 | Java 的 `public static int[] head = new int[MAXN]` 写成 `inline static int head[MAXN];`（C++17 inline 变量），四个 struct 的静态成员互不冲突，能一起 include |
| 大数组位置 | HLPP 的 `limit[MAXM << 1]` 是 24 万个 `int`（约 1MB），全部做成静态成员，别放 `main` 栈上 |
| 隐式窄化 | Java `limit[e] -= k`（`k` 是 `long`）自动转 `int`；C++ 写 `(int) k`，语义一致也不告警 |
| 常量写法 | Java `1L << 60` → C++ `1LL << 60`，写 `1L` 在 LLP64 上只有 32 位 |
| 输入 | Java 手写 `FastReader` 读字节；C++ 用 `ios::sync_with_stdio(false); cin.tie(nullptr);` 足够 |
| 位运算优先级 | 原代码 `i <= n << 1` 等价于 `i <= (n << 1)`，C++ 里补括号，别让读者猜 |
| `main` 保护 | 每份都包在 `#ifndef NO_MAIN` 里，tests.cpp 用 `#define NO_MAIN` 一次引入四个结构体做对拍 |
| `_2` 版本 | 四个 `_2.java` 整个文件是注释掉的 C++（`//#include <bits/stdc++.h>` 起），取消注释、补 `main`，保留全局变量风格；`_1` 保持 struct 风格，两组逐行对应 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：9 个文件（4 组实现 + tests.cpp）用 `..\toolchain\w64devkit\bin\g++.exe -std=c++17 -O2 -Wall` 全部编译通过，0 error、0 warning（本次 2026-12-13 重编）。
- 样例实跑：P3376 官方样例 `4 5 4 3` → 8 个可执行文件全 `50`。
- 交叉边用例实跑：`4 5 1 4 / 1 2 100 / 1 3 100 / 2 3 1 / 2 4 100 / 3 4 100` → 8 个全 `200`（两条两段路 `1-2-4`、`1-3-4` 各 100；`2→3` 那条 1 的窄边不该被算重，算成 201 就说明流的守恒写错了）。
- 边界用例实跑：不连通 `3 1 1 3 / 1 2 5` → 8 个全 `0`；三条平行边 `1→2` 容量 1/2/3 → 8 个全 `6`；自环 `1 1 5` + `1→2` 容量 4 → 8 个全 `4`。
- `tests.exe` 原始输出：`medium n=200 m=5000 -> 7368359660`、`chain n=1200 -> 1`、`big n=1200 m=120000 -> 47862100090`、`all pass`；热缓存下连跑三次 42/43/46 ms（重新编译后的第一次 649 ms，是冷启动读盘，不是算法变慢）。
- 反例探针：删掉 EK 的 `limit[pre[u] ^ 1] += flow[t]` 后，6 点图（见第一节自测 2）从 `2` 变 `1`；删掉 ISAP 的父节点修正行后，20000+3000+5000 组随机对拍答案全部一致。
- 待核实一：PPT 第 1 页只写了「讲解059 ~ 讲解065」和「讲解153」，没单独点名 064 的分层图；正文按原话保留，没有自行补充前置课。
- 待核实二：HLPP 那个 `O(n²√m)` 的势能分析细节来自 PPT 标注与旧稿，视频无字幕未逐句复核。
- 待核实三：EK 自测 2 的 6 点图是按「BFS 邻接表顺序」构造来暴露错误的；换一种邻接顺序可能恰好不出错，结论只针对这份实现。

</details>
