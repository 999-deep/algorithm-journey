# 207【挺难】Johnson 全源最短路、传递闭包与图上应用

> 视频：[算法讲解207（B站 · 左程云）](https://www.bilibili.com/video/BV1fca56DETs)

> **适用范围**：C · ACM 省选 / 金牌 —— 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：上半场解决负权图的**全源最短路**——先用 SPFA 求势能 `h[]` 把负边重标号成非负，再对每个源点跑 Dijkstra，这就是 Johnson 算法；下半场把 Floyd 的「行或」用 bitset 压成 `O(n³/64)`，拿它一次性解掉一串图论判断题：连通数、名次是否确定、还差多少条关系、路径最小瓶颈、拓扑序最早确定时刻。

**先学什么**：PPT 前置知识原话：`讲解064 - Dijkstra算法，普通堆的实现，反向索引堆的实现`、`讲解065 - Floyd算法`、`讲解065 - Bellman-Ford算法和SPFA算法`。
对应前置课：[064 Dijkstra](../notes/class064.html)、[065 Floyd / Bellman-Ford / SPFA](../notes/class065.html)。

## 题目目录

- [Code01：Johnson 全源最短路（P5905）](#p1)
- [Code02：传递闭包（B3611）](#p2)
- [Code03：连通数（P4306）](#p3)
- [Code04：确定名次（P2419）](#p4)
- [Code05：需要关系（P2881）](#p5)
- [Code06：有向图与查询（ABC287 H）](#p6)
- [Code07：排序（P1347）](#p7)

**文件**：

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| Johnson | 洛谷 P5905 | [Code01_JohnsonAlgorithm1.cpp](../cpp/class207/Code01_JohnsonAlgorithm1.cpp)、[Code01_JohnsonAlgorithm2.cpp](../cpp/class207/Code01_JohnsonAlgorithm2.cpp) | `n m` + `m` 条 `u v w`；负环输出 `-1`，否则 `n` 行 `Σ j·dist(i,j)` |
| 传递闭包 | 洛谷 B3611 | [Code02_TransitiveClosure1.cpp](../cpp/class207/Code02_TransitiveClosure1.cpp)、[Code02_TransitiveClosure2.cpp](../cpp/class207/Code02_TransitiveClosure2.cpp) | `n` + `n×n` 的 0/1 矩阵；输出关系矩阵 |
| 连通数 | 洛谷 P4306 | [Code03_Connectivity1.cpp](../cpp/class207/Code03_Connectivity1.cpp)、[Code03_Connectivity2.cpp](../cpp/class207/Code03_Connectivity2.cpp) | `n` + `n` 行 01 串；输出可达有序点对数（含自己到自己） |
| 确定名次 | 洛谷 P2419 | [Code04_Contest1.cpp](../cpp/class207/Code04_Contest1.cpp)、[Code04_Contest2.cpp](../cpp/class207/Code04_Contest2.cpp) | `n m` + `m` 条 `a b`；输出名次已确定的牛数 |
| 需要关系 | 洛谷 P2881 | [Code05_Ranking1.cpp](../cpp/class207/Code05_Ranking1.cpp)、[Code05_Ranking2.cpp](../cpp/class207/Code05_Ranking2.cpp) | `n m` + `m` 条 `a b`；输出还要补的关系数 |
| 有向图与查询 | AtCoder ABC287 H | [Code06_DirectedGraphAndQuery1.cpp](../cpp/class207/Code06_DirectedGraphAndQuery1.cpp)、[Code06_DirectedGraphAndQuery2.cpp](../cpp/class207/Code06_DirectedGraphAndQuery2.cpp) | `n m` + `m` 条 + `q` + `q` 条 `s t`；每行输出最小瓶颈 |
| 排序 | 洛谷 P1347 | [Code07_Sorting1.cpp](../cpp/class207/Code07_Sorting1.cpp)、[Code07_Sorting2.cpp](../cpp/class207/Code07_Sorting2.cpp) | `n m` + `m` 条 `A<B`；三选一输出 |

另有 [tests.cpp](../cpp/class207/tests.cpp)：14 个实现逐题对拍，`all pass`。

---

## 一、Code01：Johnson 全源最短路（P5905）

**题目**：有向图，可能有负边、重边、自环。若有负环输出 `-1`；否则对每个源点 i 输出 `Σ j·dist(i,j)`，不可达按 `10⁹` 计，`dist(i,i)=0`。

**关键观察**：负权图不能直接 Dijkstra，但可以「重标号」：加超级源点 0 向每个点连 0 权边，SPFA 求出的 `h[v]` 就是每个点的势能。把边 `(u,v,w)` 改成 `w' = w + h[u] - h[v]`，则任意路径的 `w'` 和 = 原路径长度 + `h[起点] - h[终点]`，**路径之间的大小关系不变**，而每条边都满足 `w' ≥ 0`。于是每个源点跑一遍非负权 Dijkstra，最后用 `dist'[j] - h[i] + h[j]` 还原真实距离。

**状态与不变量**：
- `h[]`：超级源点到各点的最短路；SPFA 里 `update[v]` 是入队次数，`> n` 即有负环。
- `where[v]`：反向索引堆里的位置，`-1` 从未进堆、`-2` 已弹出、`≥0` 在堆上的下标。
- 重标号后所有边 `w' ≥ 0`，Dijkstra 的正确性由这个不变量保证。
- 两份实现的算法完全一致，只差堆：`_1` 手写反向索引堆，`_2` 用 `std::priority_queue` 懒删除。

**关键一步**：

```cpp
for (int u = 1; u <= n; u++)
    for (int e = head[u]; e > 0; e = nxt[e])
        weight[e] += h[u] - h[to[e]];          // 重标号，边权变成非负
// 每个源点：
dijkstra(i);
ans += 1LL * j * (dist[j] - h[i] + h[j]);       // 还原
```

SPFA 判负环：

```cpp
if (++update[v] > n) return true;               // 某个点第 n+1 次入队
```

**边界与易错**：
- 超级源点 0 的 `h[0] = 0`，但它**不参与**重标号和答案计算，只用来求势能。
- `h[]` 用 `int` 存；若边权绝对值很大（比如 `10⁹` 且路径很长），`h[u]+w` 会溢出 `int`，这时必须换 `long long`。P5905 的实际边权范围待核实，代码按 `int` 写。
- 重标号要遍历**所有边**，包括重边和自环；自环 `w' = w ≥ 0` 不会破坏非负性。
- 不可达判断用 `dist[j] == INF`，但重标号后可达距离也可能等于 `INF` 吗？不会，`INF = 10⁹` 远大于任何真实最短路；如果数据更大要同步放大 `INF`。
- 答案里 `j * dist` 必须 `1LL *`，`n=3000` 时总和能到 `10¹³` 量级。
- 有负环时**只输出一行 `-1`**，不要继续跑 Dijkstra。
- 反向索引堆版：`addOrUpdateOrIgnore` 里 `where[v] == -2`（已确定）直接返回，别再更新；`pop()` 里先 `swap(0, --heapSize)` 再 `heapify(0)`，最后标 `-2`。
- `_2` 的 `priority_queue` 用 `operator<` 反向定义成小根堆；`heap` 是 `static`，多源循环时上一轮必须已经弹空。
- SPFA 队列在 `n=3000` 时入队总次数可达 `(n+1)² ≈ 9×10⁶`；Java 原版写死 5000001 有越界风险，C++ 版改成按 `n` 动态扩容的 `vector`（这属于移植修正，不改算法）。

**自测**：

```
3 3
1 2 -1
2 3 -2
1 3 5
```

本次已运行，两版输出一致：

```
-11
999999994
3000000000
```

负环用例 `2 2 / 1 2 1 / 2 1 -3`，两版都输出 `-1`。第一条能抓「重标号后忘记还原」，第二条能抓「负环没判/判错」。

**复杂度**：SPFA 最坏 O(nm)，n 次 Dijkstra O(n·m log n)，总 O(nm log n)；空间 O(n+m)。

---

## 二、Code02：传递闭包（B3611）

**题目**：给 `n` 个点的有向图邻接矩阵，求关系矩阵 `b`：`i` 经过**至少一条边**能到 `j` 则 `b[i][j]=1`。

**关键观察**：Floyd 求传递闭包的本质是「枚举中转点 k，若 i 能到 k，则 k 能到的点 i 也都能到」。把「行」压成 bitset，这一句就是一次按位或：`dp[i] |= dp[k]`。`n ≤ 100`，`O(n³/64)` 秒过。

**关键一步**：

```cpp
for (int bridge = 1; bridge <= n; bridge++)
    for (int i = 1; i <= n; i++)
        if (dp[i][bridge])
            dp[i] |= dp[bridge];     // i→bridge 且 bridge→* ⇒ i→*
```

**为什么按这几版演进**：`_1` 读 `int s`，再 `dp[i][j] = (s == 1)`，只认空格分隔的 `0 1 0`；`_2` 直接读 `char`，`dp[i][j] = s`（`'0'/'1'` 的 ASCII 非零即真），`010` 这种连写的行也吃。两版闭包逻辑一样，差别只在读入。

**边界与易错**：
- 这题**不预置对角线**：`b[i][i]=0` 表示「i 不能经过至少一条边回到自己」。如果先 `dp[i][i]=true`，环上的点会全部变成自达，输出就错了。
- 输入矩阵若是空格分隔的 `0 1 0`，两版都能吃；若是连写的 `010`，只有 `_2`（`cin >> char`）对，`_1` 会把 `010` 读成十进制 10，`(10 == 1)` 为假，整行作废。
- `_1` 的 `s == 1` 是整数比较，写 `s == '1'`（`49`）就全错；`_2` 的 `dp[i][j] = s` 依赖 `'0'` 的 ASCII 值为 48、非零即真。
- `dp[i].reset()` 只为稳妥，`static` 数组本来全 0。
- `bridge` 必须在最外层，`i` 在内层；顺序反了会少传一层。
- 输出每个格子后面带空格（`"1 "` / `"0 "`），行末有空格也能过，但别漏换行。

**自测**：三点链 `1→2→3`：

```
3
0 1 0
0 0 1
0 0 0
```

本次已运行，两版输出（注意行末空格）：

```
0 1 1 
0 0 1 
0 0 0 
```

若预置了对角线，第一行会变成 `1 1 1`，这条能抓住。

**复杂度**：O(n³/64)，空间 O(n²/64)。

---

## 三、Code03：连通数（P4306）

**题目**：`n` 个点的有向图，统计所有可达有序点对 `(i,j)` 的个数，**自己到自己也算**，即 `(i,i)` 计入答案。`n ≤ 2000`。

**关键观察**：和上一题同一份闭包，但这里对角线要算：先 `dp[i][i] = true`，再跑闭包，最后 `Σ dp[i].count()`。`n=2000` 时 bitset 是 `2001²/8 ≈ 500KB`，闭包约 `2000³/64 ≈ 1.25×10⁸` 次按位或，能过。

**关键一步**：

```cpp
for (int i = 1; i <= n; i++) dp[i][i] = true;   // 自己到自己可达
floyd();
int ans = 0;
for (int i = 1; i <= n; i++) ans += (int) dp[i].count();
```

**为什么按这几版演进**：`_1` 读入时做 `s == '1'` 转换并把矩阵清零；`_2` 直接 `dp[i][j] = s=='1'`，省掉 `reset()`。逻辑一致。

**边界与易错**：
- 对角线**必须主动置 true**，这题和 B3611 的区别就在这。
- `dp[i].count()` 返回 `size_t`，累加到 `int` 要显式转换；`n=2000` 时答案最大 `4×10⁶`，`int` 够。
- 输入是 `n` 行 01 串（无空格），用 `char` 读，别用 `int`（`cin >> int` 会把 `010` 读成 10）。
- `bitset<MAXN>` 的 `MAXN=2001`，下标只能用 `1..n`；`bitset` 的 `[0]` 位空着不管。
- 复杂度卡得紧，`-O2` 必须开；`std::bitset` 的 `|=` 是整字搬运，比手写循环快几十倍。

**自测**：同上三点链：

```
3
010
001
000
```

本次已运行，两版输出 `6`（3 条边可达 + 3 个自达）。

**复杂度**：O(n³/64 + n²)，空间 O(n²/64)。

---

## 四、Code04：确定名次（P2419）

**题目**：`n` 头牛，给 `m` 条「a 强于 b」的关系，问有多少头牛的名次**已经完全确定**。`n ≤ 100`。

**关键观察**：一头牛 i 的名次确定 ⇔ 它和其余 `n-1` 头牛**两两都能比出强弱**（要么 i 能到 j，要么 j 能到 i）。闭包后枚举无序对 `(i,j)`，只要能分胜负就给两边的计数各 +1，最后数 `cnt[i] == n-1` 的个数。

**关键一步**：

```cpp
for (int i = 1; i <= n; i++)
    for (int j = i + 1; j <= n; j++)
        if (dp[i][j] || dp[j][i]) { cnt[i]++; cnt[j]++; }
```

**为什么按这几版演进**：`_1` 读入前 `reset()`，`_2` 不 reset（`static` 全 0 且每个格子都会覆盖）。算法一致。

**边界与易错**：
- 只枚举 `j > i`，每对只处理一次，`cnt` 两边都加；写成双重全枚举会重复计数。
- 不要预置对角线：这里要的是**严格强弱**，`dp[i][i]` 参与比较会把「自己」算成一条关系。
- `cnt[i] == n-1` 用等号，不是 `>=`；`n=1` 时答案为 1，但题面 `n ≥ 2` 待核实。
- 关系可能有重复或成环；成环时环上的点互相可达，但不满足「和所有人都可比」就不算确定，闭包本身不受影响。
- `_2` 不 `reset()` 依赖「全局零初始化 + 每格都写」，如果把它塞进多组测试的循环里就会串数据。

**自测**：四人全序 `1<2<3<4`：

```
4 3
1 2
2 3
3 4
```

本次已运行，两版输出 `4`。若把传递性做漏（只连直接边），会输出 2，这条能抓闭包没跑对。

**复杂度**：O(n³/64 + n²)，空间 O(n²/64)。

---

## 五、Code05：需要关系（P2881）

**题目**：已知 `m` 条强弱关系，问**还要预先准备多少次询问**才能保证排出完整名次——也就是统计「无法互相判定强弱」的无序点对个数。`n ≤ 1000`。

**关键观察**：和上一题互补：那边数「已确定」的牛，这边数「还不确定」的对。闭包后对每个 `i<j`，若 `!dp[i][j] && !dp[j][i]` 就说明这一对还缺一条关系，答案 +1。

**关键一步**：

```cpp
int need = 0;
for (int i = 1; i <= n; i++)
    for (int j = i + 1; j <= n; j++)
        if (!dp[i][j] && !dp[j][i]) need++;
```

**为什么按这几版演进**：`_1` 显式 `reset()`，`_2` 依赖全局零初始化；其余一致。

**边界与易错**：
- 两个条件都要 `!`，写成 `||` 就把「单向可达」也算成不可比了。
- 对角线不能置 true，否则每对判断不受影响，但语义上别混。
- `n=1000` 时 `bitset<1001>` 约 125KB，闭包 `1000³/64 ≈ 1.5×10⁷`，很快。
- 答案最大 `C(1000,2) ≈ 5×10⁵`，`int` 够。
- 输入边可能重复，闭包不受影响。

**自测**：`n=4` 只给一条 `1<2`：

```
4 1
1 2
```

本次已运行，两版输出 `5`（6 对里只有 `(1,2)` 可比）。

**复杂度**：O(n³/64 + n²)，空间 O(n²/64)。

---

## 六、Code06：有向图与查询（ABC287 H）

**题目**：路径的代价定义为**路径上所有点编号的最大值**（含起点、终点）。`q` 次询问 `s t`，求最小代价，不可达输出 `-1`。`n ≤ 2000`、`q ≤ 10⁴`。

**关键观察**：Floyd 按 `bridge` 从 1 到 n 递增枚举中转点。当处理完 `bridge = k` 时，`dp[s][t]` 为真 ⇔ 存在一条**只用编号 ≤ k 的点**作为中转的路径。所以 `dp[s][t]` **第一次**变真的那个 k，就是最小瓶颈；如果路径端点编号比 k 大，代价要取 `max(k, s, t)`。

**关键一步**：边做闭包边回答，答案只填一次：

```cpp
for (int bridge = 1; bridge <= n; bridge++) {
    for (int i = 1; i <= n; i++)
        if (dp[i][bridge]) dp[i] |= dp[bridge];
    for (int i = 1; i <= q; i++)
        if (ans[i] == -1 && dp[s[i]][t[i]])
            ans[i] = max(bridge, max(s[i], t[i]));
}
```

**为什么按这几版演进**：`_1` 读入时 `reset()`，`_2` 不 reset；算法一致。

**边界与易错**：
- `ans` 初值 `-1`，只填一次（`ans[i] == -1` 才填），否则会被后面更大的 bridge 覆盖。
- 答案不是 `bridge`，是 `max(bridge, s, t)`；漏掉端点会在 `s > bridge` 时出错。
- `s == t` 时：路径只有起点一个点，代价是 `s`。代码里 `dp[s][s]` 不预置，所以 `s==t` 的询问会一直 `-1`——这是**潜在 bug**，题面若允许 `s==t` 需要特判。待核实：ABC287H 是否保证 `s ≠ t`。
- `q` 次扫描放在 bridge 循环里是 O(nq)，`2000×10⁴ = 2×10⁷`，可以接受；别写成每次询问重跑闭包。
- 边可能有自环/重边，`dp[a][b] = true` 不受影响。
- `n=2000` 的 bitset 约 500KB，`dp` 要全局。

**自测**：`1→2`、`3→4`，问 `1 4` 与 `1 2`：

```
4 2
1 2
3 4
2
1 4
1 2
```

本次已运行，两版输出：

```
-1
2
```

若答案错写成 `bridge`，第二行仍是 2；把查询改成 `2 4`（路径 `2→?` 不可达）或 `1 3` 才能抓端点；`1 2` 这条主要抓「不可达没输出 -1」。

**复杂度**：O(n³/64 + nq)，空间 O(n²/64)。

---

## 七、Code07：排序（P1347）

**题目**：逐条加入 `A<B` 形式的关系，判断三件事之一：首次能唯一确定完整排名 → `Sorted sequence determined after k relations: xxx.`；首次出现矛盾 → `Inconsistency found after k relations.`；加完仍不确定 → `Sorted sequence cannot be determined.`。`n ≤ 26`、`m ≤ 600`。

**关键观察**：`n` 只有 26，每加一条边就重跑一次 bitset 闭包，然后用 `check()` 三态判断：有 `dp[i][i]`（成环）返回 2；存在不可比点对返回 0；否则返回 1（全序）。**一旦判出 1 或 2 立即停**，因为要的是「首次」。确定顺序后，`dp[i]` 里全是比 i 大的点，个数 `c`，则 i 的名次是 `n-c`（0 起），直接 `order[n-c] = 'A'+i-1`。

**关键一步**：

```cpp
static int check() {
    for (int i = 1; i <= n; i++) if (dp[i][i]) return 2;          // 环
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (!dp[i][j] && !dp[j][i]) return 0;                  // 还不唯一
    return 1;                                                      // 全序
}
// 确定顺序：
order[n - (int) dp[i].count()] = (char) ('A' + i - 1);
```

**为什么按这几版演进**：`_1` 读入前 `reset()`，`_2` 不 reset；两版都是「每加一条边重跑闭包」，没有二分。

**边界与易错**：
- 三种输出的**英文原句和标点**必须一字不差，尤其是 `determined after k relations: ABC.` 里冒号后空格、序列后的句点。
- `check()` 必须先判环再判全序：成环时所有点对也可能「可比」，先返回 1 就错了。
- 一旦 `ans == 1 || ans == 2` 要 `break`，`kth` 记的是**当前**关系条数。
- 全部加完仍 `ans == 0` 才输出 cannot be determined。
- `order` 下标从 1 到 n；`count()` 是「比 i 大的点的个数」，所以名次索引是 `n - count`（最小的点 count=n-1 → 下标 1）。
- 输入格式是 `A<B`，用 `cin >> char >> char >> char` 吃掉 `<`。
- 旧稿把这题说成「位运算传递闭包 + 二分答案」，**与代码不符**：代码是每条边重跑闭包，没有二分。`Code07_Sorting1.cpp` 文件头注释里也还留着「二分答案」这句，是注释残留，以代码为准。
- `n=1` 时没有任何关系也能「确定」，但代码 `ans` 保持 0 会输出 cannot be determined；题面 `n ≥ 2` 待核实。

**自测**：三点链，两条关系就够：

```
3 2
A<B
B<C
```

本次已运行，两版输出：

```
Sorted sequence determined after 2 relations: ABC.
```

矛盾用例（三点，`A<B`、`B<A`）：

```
3 2
A<B
B<A
```

两版输出 `Inconsistency found after 2 relations.`。另注意到 `n=2` 时 `A<B` 一条关系就已经全序，会先输出 determined——说明「确定」优先于后面才出现的矛盾，这符合逐条判断的语义。

**复杂度**：每条关系重跑一次闭包 O(n³/64) 加 check O(n²)，总 O(m·n³/64)，`n=26` 时约 `600×275 ≈ 1.6×10⁵`，可忽略；空间 O(n²/64)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 位集 | Java `BitSet` 动态、`or()`；C++ `std::bitset<MAXN>` 定长、用「或等于」，`count()` 返回 `size_t` 要转 `int` |
| 字符输入 | Java 读 `String` 再 `charAt`；C++ 的 `_2` 用 `cin >> char`（`010` 与 `0 1 0` 都吃），`_1` 用 `cin >> int`（只吃空格分隔，连写会读成十进制） |
| 堆 | Java `PriorityQueue<int[]>` + 比较器；C++ `priority_queue<HeapNode>` 把 `operator<` 反向写成小根堆，或 `greater<pair>` |
| 反向索引堆 | 两边都是 `where[]` 三态（-1 未进 / -2 已弹 / ≥0 位置），C++ 版数组名 `heap` 与 `std::heap` 无冲突 |
| SPFA 队列 | Java 写死 `que[5000001]`，`n=3000` 时理论入队 `(n+1)²` 会越界；C++ 版改 `vector` 按 `n` 扩容 |
| 累加 | Java `long ans`；C++ 必须 `1LL * j * dist`，否则 `int` 溢出 |
| INF | 两边都用 `10⁹`；`dist == INF` 判不可达，若数据更大要同步放大 |
| 输出 | C++ 用 `'\n'`，不要 `endl`（`q` 次刷缓冲会慢） |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译命令（先设临时目录）：

```powershell
$env:TMP="$PWD\tmpdir\tmp"; ../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" <file>.cpp -o <exe>
```
- 编译结果：本集 14 个实现 + `tests.cpp` 共 15 个文件，**0 error、0 warning**（GCC 16.2）。
- `tests.cpp` 实跑（0.52s）：`all pass (24223 checks)`。
- 手算用例实跑（每题 `_1` 与 `_2` 输出逐字节一致）：
  - Code01：`-11 / 999999994 / 3000000000`；负环 `-1`。
  - Code02：`0 1 1 / 0 0 1 / 0 0 0`（行末带空格）。
  - Code03：`6`。
  - Code04：`4`。
  - Code05：`5`。
  - Code06：`-1 / 2`。
  - Code07：`Sorted sequence determined after 2 relations: ABC.`；矛盾 `Inconsistency found after 2 relations.`。
- 待核实：P5905 边权范围（`h[]` 用 `int` 是否安全）；P2419/P2881 的 `m` 上限；ABC287H 是否允许 `s == t`；P1347 是否有 `n=1`；Code01 的 `INF` 在更大数据下是否需要放大。

</details>
