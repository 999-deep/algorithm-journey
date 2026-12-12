# 208【挺难】网络最大流系列算法详解（FF、EK、Dinic、ISAP、HLPP）

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集只解一道题——洛谷 P3376 网络最大流，但要把四种算法各写一遍。EK 是 FF 的 BFS 版（FF 只是「随便找一条增广路」）；Dinic 把 EK 的「一次 BFS 只增广一条」改成「分层图 + 阻塞流 + 当前弧」；ISAP 把 Dinic 的「每轮重跑 BFS」换成「一次反向 BFS + 局部重标号 + gap 优化」；HLPP 干脆放弃增广路，改成最高标号预流推进。竞赛里最常用的是 Dinic。

本节要点：

- 残量网络 + 反向边的「反悔」是前三个算法的共同底座，`i ^ 1` 配对让正反边互相找到。
- 四种算法的区别只在「怎么挑增广路 / 还要不要增广路」，最大流最小割定理保证都不改变答案。
- 容量是 `int`，但总流量会超 `int`（实测 200 点 5000 边能到 `1.45e10`），流量表必须 `long long`。
- HLPP 的复杂度 `O(n²√m)` 要靠势能分析证，代码本身只是「推流 + 抬标号 + gap 剪枝」。

## 文件索引

| 算法 | 题目 / 数据范围 | C++ 文件 | 说明 |
| --- | --- | --- | --- |
| EK | 洛谷 P3376，`n≤200 m≤5000` | [Code01_EdmondsKarp1.cpp](../cpp/class208/Code01_EdmondsKarp1.cpp)、[Code01_EdmondsKarp2.cpp](../cpp/class208/Code01_EdmondsKarp2.cpp) | 1 是 Java 直译（struct）；2 是原文件里整段注释的 C++，整理成全局变量风格 |
| Dinic | 洛谷 P3376，`n≤200 m≤5000` | [Code02_Dinic1.cpp](../cpp/class208/Code02_Dinic1.cpp)、[Code02_Dinic2.cpp](../cpp/class208/Code02_Dinic2.cpp) | 同上，两份逻辑一致 |
| ISAP | 洛谷 P3376，`n≤200 m≤5000` | [Code03_ISAP1.cpp](../cpp/class208/Code03_ISAP1.cpp)、[Code03_ISAP2.cpp](../cpp/class208/Code03_ISAP2.cpp) | 同上，含「隐蔽的坑点」注释 |
| HLPP | 洛谷 P4722（加强版），`n≤1200 m≤120000` | [Code04_HLPP1.cpp](../cpp/class208/Code04_HLPP1.cpp)、[Code04_HLPP2.cpp](../cpp/class208/Code04_HLPP2.cpp) | 同上，只有它开到 1200 点 |

输入格式（四份 `main` 都一样）：`n m s t`，接着 `m` 行 `u v w`；输出一个整数最大流。

---

## 一、EK（Edmonds-Karp）

**题意**：`n` 个点、`m` 条有向边，每条边有容量，求 `s` 到 `t` 的最大流。

**核心思想**：每次用 BFS 在残量网络里找一条**边数最少**的增广路，取路上最小剩余容量 `k` 作为本次增广量，沿途正向边减 `k`、反向边加 `k`，直到 BFS 找不到路。

反向边是「反悔」机制：把水从 `v` 推回 `u`，等价于撤销之前 `u→v` 的一部分流量。没有它，贪心地选错一次就再也回不来了（课上 FF 的慢例子就是靠反向边才救回来的）。

**关键代码**（寻路与增广）：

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
            if (lim > 0 && flow[v] == -1) {      // 只走还有剩余容量的边
                flow[v] = min(flow[u], (long long) lim);
                pre[v] = e;                      // 记前驱边，方便回溯
                if (v == t) return;              // 找到一条就收工
                que[++r] = v;
            }
        }
    }
}
```

增广时 `for (int u = t; u != s; u = to[pre[u] ^ 1])`：`pre[u]` 是「父亲 → `u`」的边，`pre[u] ^ 1` 就是「`u` → 父亲」，`to[]` 正好给出父亲，不用再存一个 `from`。

**复杂度**：一次 BFS `O(m)`，增广次数 `O(nm)`，总 `O(nm²)`。

**易错点**：

- 边从 `2` 开始编号（`cntg = 1` 再 `++cntg`），才能用 `e ^ 1` 找反向边；把 0 留作「没有边」的哨兵，循环条件写 `e > 0`。
- `flow` 必须是 `long long`：`INF = 1LL << 60`，容量累加会超 `int`。
- BFS 一找到 `t` 就 `return`，队列里剩下的点不用再搜——EK 每次只增广一条。
- `min(flow[u], (long long) lim)` 的强制转换别省，否则 `int` 与 `long long` 一起进 `min` 会报模板推导失败。
- 每条原图边都要补一条容量 0 的反向边，否则反向边编号错位、`e ^ 1` 全乱。

---

## 二、Dinic

**题意**：同一道 P3376。

**核心思想**：BFS 建分层图（`dis[v] = dis[u] + 1` 才连边），然后沿分层图 dfs 反复增广，直到本轮「阻塞流」形成（再也推不动），再重新 BFS。加**当前弧优化**：`cur[u]` 记住 `u` 已经试到哪条边，本轮不再回头。

一次 BFS 能榨干整层网络，这是它比 EK 快的根本原因——EK 每增广一条就重跑 BFS，Dinic 是「一次 BFS 管一批」。

**关键代码**（dfs 主体）：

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

`rest` 是父节点还能给的量，`flow` 是这棵子树实际推出去的量，两者分开——`rest` 减到 0 就提前退出，`flow` 才是返回值。

**复杂度**：`O(n²m)`。每轮 BFS `O(m)`，最多 `n` 轮；每轮内每条边的当前弧只前进一次。

**易错点**：

- `cur` 必须在**每次 bfs 之后**整体重置成 `head[i]`，不是每个 dfs 重置。
- `dis[v] == n` 当「未访问」哨兵：`n` 个点的分层图深度最多 `n-1`，所以 `n` 安全。
- `dis[t] == n` 就是「汇点不可达」，循环结束条件别写成 `dis[t] == -1`。
- dfs 递归深度 = 分层图长度 ≤ `n = 200`，不会爆栈，按原代码保留递归（不必改迭代）。
- 容量 `int` 减 `long long k`，C++ 里显式写 `(int) k`；虽然 `k ≤ lim`，隐式窄化在别的编译器上会报警。

---

## 三、ISAP

**题意**：同一道 P3376。

**核心思想**：Dinic 每轮都要重跑 BFS，太亏。ISAP 只在开头从**汇点**反向 BFS 一次，得到每个点到汇点的距离标号 `dis[]`；之后增广只走 `dis[u] == dis[v] + 1` 的边。某点推不动了，就**就地抬高它的标号**（`min(可用邻居标号) + 1`），不重跑整张图。

`gap[i]` 记标号恰好为 `i` 的点数。重标号时如果 `--gap[旧标号] == 0`，说明这一层被「挖断」，源点再也到不了汇点（断层之上全是死路），直接 `dis[s] = n` 收工——这就是 gap 优化。

**关键代码**（局部重标号）：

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

**为什么父节点要单独算**：dfs 从父节点 `p` 下来时，`p → u` 这条边被推了 `flow`，它的反向边 `u → p` 的容量要等**回到 `p` 之后**才加上。此刻在 `u` 里看，`u → p` 还是 0 容量，扫边扫不到 `p`；但 `p` 的标号是 `dis[u] + 1`，确实是能回去的邻居。漏了这句，`u` 会被抬得过高，标号体系失真。

**复杂度**：`O(n²m)`。重标号总次数 `O(n²)`，每次扫描 `O(deg)`，加上当前弧推进。

**易错点**：

- 反向 BFS 判断的是 `limit[e ^ 1] > 0`：从 `u` 反向走到 `v`，走的是正向 `v → u`，看反向边剩余容量。
- `dis[s] == n` 的检查要放在**每次推流之后**，不能只在 dfs 开头。
- `--gap[dis[u]]` 是先减再判，别写成 `if (gap[dis[u]]-- == 0)`。
- 重标号后 `cur[u] = head[u]`，否则当前弧还停在死边上。
- 源点标号 `n` 是「无限高」的约定，中途不要动它（只有 gap 优化结束才置 `dis[s] = n`）。
- `gap[0] = 0` 只是清理上次残留，汇点自己会让 `gap[0]` 变 1，不影响正确性。

---

## 四、HLPP（最高标号预流推进）

**题意**：洛谷 P4722，加强版，`n ≤ 1200`、`m ≤ 120000`。

**核心思想**：不要增广路了，改成「预流」：源点先把出边全部灌满，中间点允许**暂时存水**（`excess[u] = 流入 - 流出`）。`excess > 0` 且不是源汇的点叫活跃点。每次挑**标号最高**的活跃点，把它的水沿 `dis[u] == dis[v] + 1` 的边推出去；推不动就抬高标号，直到所有活跃点清零，`excess[t]` 就是最大流。

为什么最高标号优先快：高处的点先处理，水会先在低处汇集再统一往汇点送，避免同一个点被反复「灌满—推空」。

**关键代码**（处理一个活跃点）：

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
            relabel(u);      // 没边可推，抬标号
            e = cur[u];
        }
    }
}
```

`relabel` 里 `gap[h] == 1` 触发 gap 优化：标号在 `[h, n-1]` 的点全部改成 `n+1`（回不到汇点，只能把水退回源点），`cur` 一并重置。

**复杂度**：`O(n²√m)`。课上的势能分析把它拆成：重标号 `O(n²)`、重标号扫描 `O(nm)`、当前弧推进 `O(nm)`、gap 改标号 `O(n²)`、饱和推流 `O(nm)`、非饱和推流 `O(n²√m)`，最后一项用「得分函数 `s(u) = 标号 ≤ u 标号的点数`、势能 `Φ = 活跃点得分之和`、阈值 `x = √m` 分短阶段/长阶段」估出来。

**易错点**：

- 汇点反向 BFS 到不了源点（`dis[s] == n + 1`）说明不连通，直接返回 0，别继续预流。
- 源点标号固定 `dis[s] = n`，比所有中间点高，这样水才能从源点压出去。
- 预流只推 `dis[v] < n` 的边（到不了汇点的邻居不灌，否则水会积在死区）。
- `addActive(v)` 必须在 `excess[v]` **从 0 变正之前**判断，且源汇不入桶；`highest` 只在入桶时抬高。
- `bucket` 大小 `2n+1`、`gap` 大小 `2n+1`：标号会到 `n+1`，`lowest` 的哨兵是 `(n << 1) - 1`。
- `excess` 是 `long long`，容量是 `int`；`limit[e] -= k` 显式转 `(int)`。
- 自环要在抬标号时跳过（`u != v`），否则 `dis[u]` 被自己卡住。
- 这份代码默认**只跑一次**：`gap` 和 `excess` 是全局累积的，多组数据/对拍前要手动清空（tests.cpp 里就是这么做的）。

---

## C++ 移植要点

1. **Java 类 → struct + `inline static`**：`public static int[] head = new int[MAXN]` 写成 `inline static int head[MAXN];`（C++17 inline 变量），不需要类外定义，也不会多重定义。
2. **大数组不放栈**：HLPP 的 `limit[MAXM << 1]` 是 24 万个 `int`（约 1MB），全部做成静态成员；`main` 里的局部变量只有几个。
3. **`int[]` → 定长数组**，不用 `vector`：上限是题目给的常量，链式前向星要的就是连续内存和 `e ^ 1` 的编号。
4. **`FastReader` → `cin`**：`ios::sync_with_stdio(false); cin.tie(nullptr);` 足够，原 Java 的手写字节流读入在 C++ 里没必要。
5. **隐式窄化**：Java 的 `limit[e] -= k`（`k` 是 `long`）会自动转 `int`，C++ 写成 `(int) k`，语义一致且不触发告警。
6. **`1L << 60` → `1LL << 60`**：Java 的 `1L` 是 64 位，C++ 里必须写 `1LL`。
7. **递归深度**：Dinic/ISAP 的 dfs 深度 ≤ 标号 ≤ `n ≤ 200`，安全；HLPP 全程迭代。按要求没有把递归改成迭代。
8. **`_2.java` 的处理**：这四个文件整个是注释掉的 C++（`//#include <bits/stdc++.h>` 起），取消注释、补头文件和 `main`，保留全局变量风格；`_1` 保持 Java 的 struct 风格。两组逻辑逐行对应。
9. **优先级**：原代码 `i <= n << 1` 里 `<<` 优先级高于 `<=`，等价于 `i <= (n << 1)`；C++ 里补上括号，读起来不歧义。
10. **`main` 的保护**：每份都包在 `#ifndef NO_MAIN` 里，tests.cpp 用 `#define NO_MAIN` 一次性引入四个结构体做对拍。

## 正确性验证

[tests.cpp](../cpp/class208/tests.cpp)（`g++ -std=c++17 -O2 -Wall`，0 error 0 warning，运行输出 `all pass`）跑了这些：

- 洛谷 P3376 官方样例 `4 5 4 3 / 4 2 30 / 4 3 20 / 2 3 20 / 2 1 30 / 1 3 40`，四种算法都必须得 `50`。
- 单边 `1→2 cap 7`、零容量边、完全无边、`s` 与 `t` 不连通，四种算法分别验 7 / 0 / 0 / 0。
- **300 组随机小图**（`n ≤ 6`、边 ≤ 12、容量 0..8，允许自环和平行边），标准答案是**暴力枚举所有 s-t 割取最小**（最大流最小割定理），四种算法全部一致。
- **中等规模**：`n = 200`、`m = 5000`、容量随机到 `1e9`，四种算法与独立写的 vector 版 Dinic 全部等于 `7368359660`（已超 `int`，验证 `long long` 必要性）。
- **大图**：`n = 1200` 的链（`i → i+1`，权 `1..3`）HLPP 得 `1`；`n = 1200`、`m = 120000` 随机图 HLPP 与 vector Dinic 都等于 `47862100090`。整轮测试约 0.6 秒。
- 另外拿 `n = 200 / m = 5000` 的随机输入分别喂 8 个可执行文件，输出全部是 `14576808048`——确认 `_1`（struct）与 `_2`（全局）两组版本行为一致。

## 本集小结

- **EK**：BFS 找最短增广路，`O(nm²)`；反向边是反悔，`e ^ 1` 是配对。
- **Dinic**：分层图 + 阻塞流 + 当前弧，`O(n²m)`；一次 BFS 榨一批，是比赛默认选择。
- **ISAP**：一次反向 BFS 定标号，推不动就原地抬高，`gap` 断层即结束，`O(n²m)`；父节点那处坑最容易写漏。
- **HLPP**：不找增广路，预流 + 最高标号 + gap，`O(n²√m)`，适合稠密大图；代码长、状态多，`excess` 必须 `long long`。
- 四份代码回答的是同一个问题，答案必须永远相同——tests.cpp 的互拍就是这句话的机器版本。
