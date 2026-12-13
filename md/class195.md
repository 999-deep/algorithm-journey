# 195【挺难】优化建图的技巧和题目

> 视频：[算法讲解195（B站 · 左程云）](https://www.bilibili.com/video/BV1Bs9cBYEMe)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：图里点只有 `n` 个，但要连的边是「每个点连向右边的**一整段点**」，直接建图就是 `O(n²)` 条边，`n = 1e5` 时开不下也跑不动。优化建图的思路是**造辅助点和辅助边**：用线段树、树剖的 dfn、倍增表把「点 ↔ 区间」「路径 ↔ 路径」这种批量约束拆成 `O(log n)` 条单点边，新图规模 `O(n log n)`，然后在上面照常跑 Dijkstra、拓扑排序、缩点 DP。五次「不建全图」的技巧一次讲完。

**先学什么**：PPT 第 1 页标注的前置是「讲解110 - 线段树」（题 1~5 全靠它）、「讲解118 - 树上倍增」（题 7~9）、「讲解157 - 主席树」、「讲解161 - 树链剖分」（题 6）、「讲解059 - 拓扑排序判环」（题 4、6、7、9）、「讲解062 - 01bfs」（题 2）、「讲解064 - dijkstra 算法、分层图最短路」（题 1、3、8）、「讲解189、讲解190 - 强连通分量与缩点后 dp」（题 5）。已写的笔记：[059 拓扑排序](../notes/class059.html)、[062 01bfs](../notes/class062.html)、[064 Dijkstra 与分层图](../notes/class064.html)、[110 线段树](../notes/class110.html)、[118 树上倍增](../notes/class118.html)、[157 主席树](../notes/class157.html)、[161 树链剖分](../notes/class161.html)、[189 强连通分量](../notes/class189.html)、[190 缩点后 dp](../notes/class190.html)。讲解 157 在本集只是「同类技巧」，没有直接用主席树写题。

## 题目目录

- [遗产 Legacy：点连区间、区间连点](#p1)
- [旅程 Journeys：区间连区间](#p2)
- [道路 Road：免单 k 次的分层图](#p3)
- [沙漠 Desert：区间内每个数都大于 a](#p4)
- [炸弹 Bomb：点连区间 + 缩点 DP](#p5)
- [美丽的树（树剖优化建图）](#p6)
- [美丽的树（倍增优化建图）](#p7)
- [逛森林 Forest：树上路径连路径](#p8)
- [监狱 Jail：路径连路径 + 拓扑判环](#p9)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_Legacy1.cpp](../cpp/class195/Code01_Legacy1.cpp) / [Code01_Legacy2.cpp](../cpp/class195/Code01_Legacy2.cpp) | [CF786B](https://codeforces.com/problemset/problem/786/B) | ACM；两棵线段树 + Dijkstra |
| [Code02_Journeys1.cpp](../cpp/class195/Code02_Journeys1.cpp) / [Code02_Journeys2.cpp](../cpp/class195/Code02_Journeys2.cpp) | [P6348](https://www.luogu.com.cn/problem/P6348) | ACM；区间连区间 + 0-1 BFS |
| [Code03_Road1.cpp](../cpp/class195/Code03_Road1.cpp) / [Code03_Road2.cpp](../cpp/class195/Code03_Road2.cpp) | [HDU 5669](https://acm.hdu.edu.cn/showproblem.php?pid=5669) | ACM；分层图（免单 k 次） |
| [Code04_Desert1.cpp](../cpp/class195/Code04_Desert1.cpp) / [Code04_Desert2.cpp](../cpp/class195/Code04_Desert2.cpp) | [P3588](https://www.luogu.com.cn/problem/P3588) | ACM；线段树建图 + 拓扑上界 |
| [Code05_Bomb1.cpp](../cpp/class195/Code05_Bomb1.cpp) / [Code05_Bomb2.cpp](../cpp/class195/Code05_Bomb2.cpp) | [P5025](https://www.luogu.com.cn/problem/P5025) | ACM；点连区间 + tarjan 缩点 DP |
| [Code06_BeautifulTreeHLD1.cpp](../cpp/class195/Code06_BeautifulTreeHLD1.cpp) / [Code06_BeautifulTreeHLD2.cpp](../cpp/class195/Code06_BeautifulTreeHLD2.cpp) | [CF1904F](https://codeforces.com/problemset/problem/1904/F) | ACM；树剖 + 两棵树 + 拓扑 |
| [Code07_BeautifulTreeST1.cpp](../cpp/class195/Code07_BeautifulTreeST1.cpp) / [Code07_BeautifulTreeST2.cpp](../cpp/class195/Code07_BeautifulTreeST2.cpp) | [CF1904F](https://codeforces.com/problemset/problem/1904/F) | ACM；倍增表当线段树 |
| [Code08_Forest1.cpp](../cpp/class195/Code08_Forest1.cpp) / [Code08_Forest2.cpp](../cpp/class195/Code08_Forest2.cpp) | [P5344](https://www.luogu.com.cn/problem/P5344) | ACM；树上路径连路径 + Dijkstra |
| [Code09_Jail1.cpp](../cpp/class195/Code09_Jail1.cpp) / [Code09_Jail2.cpp](../cpp/class195/Code09_Jail2.cpp) | [P9520](https://www.luogu.com.cn/problem/P9520) | ACM；路径连路径 + 拓扑判环 |

每题两版：尾号 `1` 是按 java 逐行重写的 C++17，尾号 `2` 是原 java 文件里附带的作者 C++ 版。两者输出逐字节相同。题 6、7 是同一道题（CF1904F）的两种建图，**放在一起看最能体会「树剖拆链」和「倍增跳链」的取舍**：树剖版常数小但要多跑一遍剖分，倍增版省内存但要 `O(n log n)` 个辅助点。

---

## 一、Code01：遗产 Legacy（点连区间、区间连点）

**关键观察**：「点 `v` 连向 `[l,r]` 每个点」和「`[l,r]` 每个点连向 `v`」必须用**两棵方向相反**的辅助树。出树（`rootOut`）的边是**子 → 父**：从叶子上来能到达代表整个区间的祖先节点，于是「点 → 区间」只要连到区间对应的那 `O(log n)` 个祖先；入树（`rootIn`）的边是**父 → 子**：从区间节点下去能走到任何一个叶子，于是「区间 → 点」从区间节点往下走。方向反了会出现「点能沿父边爬到别处再下来」，把不相邻的点连成一片。

**关键一步**：两棵树共用一个 `cntt`，**叶子复用 `1..n`**，所以 `cntt` 从 `n` 起、辅助点从 `n+1` 开始：

```cpp
static int buildOut(int l, int r) {          // 子 → 父
    int rt;
    if (l == r) { rt = l; }
    else {
        rt = ++cntt;
        int mid = (l + r) >> 1;
        ls[rt] = buildOut(l, mid);
        rs[rt] = buildOut(mid + 1, r);
        addEdge(ls[rt], rt, 0);
        addEdge(rs[rt], rt, 0);
    }
    return rt;
}
// buildIn 同构，只是 addEdge(rt, ls[rt], 0)、addEdge(rt, rs[rt], 0)
// 点 → 区间：xToRange(v, l, r, 1, n, rootIn)
// 区间 → 点：rangeToX(l, r, v, 1, n, rootOut)
```

**状态与不变量**：辅助边全是 0 权，真正的边权只挂在「点 ↔ 线段树节点」那一步上（操作 1 是 `v→u` 权 `w`，操作 2/3 的 `w` 挂在连到区间的边上）。这样新图里任何一条原始路径的长度和原图完全一致。

**边界与易错**：

1. 读入是 `n q s`，然后 `q` 行，三种形态：`1 v u w`（单点边）、`2 v l r w`（点连区间）、`3 v l r w`（区间连点）。**操作 3 的 `v` 在区间之后**，别和操作 2 读成一个顺序。
2. 不连通输出 `-1`，`dist` 和 `INF` 都用 `long long`（`w ≤ 1e9`、点数 `1e5`，路径和会超 `int`）。
3. 输出是空格分隔、行尾带一个空格、不换行收尾——原题这么要求，别顺手改成 `'\n'`。
4. `buildOut`/`buildIn` 各建一次，`ls/rs` 两棵树共用一份数组，靠 `rootOut`/`rootIn` 区分。

**自测**：`5 5 1` 加五条操作 → `0 3 3 3 2`（本次已运行）。手算 `1→2` 走操作 2 那一层的 `2 1 2 4 3` 得 3；`1→5` 走 `[1,3]→5` 得 2。这组能抓到「两棵树方向写反」（`1→2` 会变 1 或不可达）和「`INF` 没换 `-1`」。

**复杂度**：辅助点 `O(n)`，辅助边 `O((n+q) log n)`；Dijkstra 每次 `O(E' log V')`。

---

## 二、Code02：旅程 Journeys（区间连区间）

**关键观察**：这条路是「从 `[a,b]` 里任一点直接飞到 `[c,d]` 里任一点，代价 1」。用法和上一题一样，但两端都是区间，所以要**两个中间节点**：`x` 接出侧（`rangeToX` 把 `[a,b]` 都连到 `x`，0 权），`y` 接入侧（`xToRange` 让 `y` 连满 `[c,d]`），`x -1-> y` 就是那次飞行的代价。

**关键一步**：

```cpp
static void rangeToRange(int a, int b, int c, int d) {
    int x = ++cntt; int y = ++cntt;
    rangeToX(a, b, x, 1, n, rootOut);       // [a,b] -> x，0 权
    xToRange(y, c, d, 1, n, rootIn);        // y -> [c,d]，0 权
    addEdge(x, y, 1);                       // 飞行代价 1
}
// main 里：rangeToRange(a, b, c, d); rangeToRange(c, d, a, b);   // 无向
```

**状态与不变量**：整张新图边权只有 0 和 1，所以不用堆 Dijkstra，用 0-1 BFS（`deque`，0 权进队头、1 权进队尾）。`dist` 初值 `INF`，从 1 号点出发。

**边界与易错**：

1. 因为边权只有 0/1，才敢用 0-1 BFS；要是加了别的权值就必须换堆。
2. **不连通的点会输出 `1073741824`**（`INF = 1<<30`）而不是 `-1`——这份代码没判 `INF`。题目保证整图连通所以不触发，但自己造数据对拍时看到这个数字别以为程序坏了。
3. `q ≤ 1e5`、每次区间操作 `O(log n)` 个区间节点，`O(n log n)` 规模的辅助点，`deque` 够用。
4. 无向靠「对调再调一次」，别在函数里写两遍。

**自测**：`5 2 1` 加 `1 2 3 4`、`3 4 5 5` → `0 2 1 1 2`（本次已运行）。1 和 2 都在 `[1,2]` 里但没有直接的边，所以 `dist[2]=2`——能抓到「同区间内默认互相可达」这个误解。

**复杂度**：`O((n+q) log n)` 建图，0-1 BFS `O(V' + E')`。

---

## 三、Code03：道路 Road（免单 k 次的分层图）

**关键观察**：「最多免单 `k` 次」是维度，不是一维图能表达的——把状态扩成 `(点, 用了几次免单)`，边分两种：正常走 `dist[v][t] = cost + w`，免单走 `dist[v][t+1] = cost`（**不加 `w`**，只多用一个名额）。这是分层图最标准的写法，本题的特殊之处是边用「点 → 区间」批发给出，所以先线段树建图、再在新图上跑分层 Dijkstra。

**关键一步**：免单转移的那三行：

```cpp
if (time < k && !vis[v][time + 1] && dist[v][time + 1] > cost) {
    dist[v][time + 1] = cost;
    heap.push({v, time + 1, dist[v][time + 1]});
}
```

**状态与不变量**：`dist[MAXT][MAXK]`、`vis[MAXT][MAXK]` 两维；`MAXK = 11`（`k ≤ 10`）；堆里存 `(点, 已免次数, 距离)`。答案取 `dist[n][0..k]` 的最小值——因为「最多 k 次」意味着不一定要用满。

**边界与易错**：

1. 免单的松弛是 `cost` 不是 `cost + w`，这行抄错就退化成普通最短路。
2. 到终点点的距离要扫 `0..k` 取 `min`，只看 `dist[n][0]` 会漏掉「免费反而更短」的情况。
3. 多测（`T` 组）：`prepare()` 只清 `head[1..cntt]`，`memset` 整个数组会 TLE。
4. `MAXE = MAXN*20` 是「线段树辅助边 + 原边」的余量，`k` 维不额外乘边（状态在点里），别手贱乘 `k`。
5. 无解输出固定英文串（本题 `"CreationAugust is a sb!"`），照抄别改大小写。

**自测**：`3` 组：`4 1 0` 全价 → `5`；`4 1 1` 免一次 → `0`（首尾直连，免单后免费）；`3 1 0` 无路 → `CreationAugust is a sb!`（本次已运行）。第二组能抓到「免单后还加了 `w`」（会给 5 而不是 0）。

**复杂度**：辅助点 `O(n)`、边 `O((n+q) log n)`；分层 Dijkstra `O(k · E' log(k · V'))`。

---

## 四、Code04：沙漠 Desert（区间内每个数都大于 a）

**关键观察**：每条约束是「`[l,r]` 里的每个数都 `> a_s`」，即 `pos_x > a_s`（整数 ⇒ `≥ a_s + 1`）。把「区间每个点都大于 `z`」建成：虚拟点 `z`（真实位置）`-(-1)-> 区间节点`，区间节点再 `0->` 每个子节点——**这样 `z` 的值一旦确定，能给区间内每个点一个「`z + 1` 的”下界」而不用逐点连边**。`-1` 边权就是「严格大于」的 +1。最后要求每个数取正整数且尽量小，所以一遍拓扑序往上递推上界。

**关键一步**：上界递推 + 立刻判死 + 判环：

```cpp
static void build(int rt, int l, int r) {          // 只建父 → 子树
    if (l == r) { rt = l; }
    else {
        int mid = (l + r) >> 1;
        ls[rt] = build(l, mid);
        rs[rt] = build(mid + 1, r);
        addEdge(rt, ls[rt], 0);   addEdge(rt, rs[rt], 0);
    }
}
static bool topo() {
    // qsiz 入度（含从 z 来的 -1 边）
    ...
    atMost[v] = atMost[u] + w;                     // w 是 0 或 -1
    if ((val[v] != 0 && atMost[v] < val[v]) || atMost[v] < 1) return false;
    ...
    return qsiz == cntt;                            // 有环 = 自相矛盾
}
```

**状态与不变量**：`atMost[i]` 初值是「题目给死位置 `val[i]`」或 `LIMIT`（`1e9`），每被一条约束覆盖就取 `min`；最终答案直接输出 `atMost[真实点]`。**拓扑序保证递推是「从已知到未知」**，所以一条松弛完就能立刻判「上界掉到 1 以下」或「比题目钉死的值还小」，不必等全部算完。

**边界与易错**：

1. `xToRange` 开头必须 `if (jobl > jobr) return;`——切段后会出现空区间（比如 `[l,r]` 只含 `s` 一个位置时）。
2. 建树只有一棵（父 → 子），叶子 `rt = l` 复用真实点号；`cntt` 从 `n` 起。
3. 输出 `TAK` / `NIE`，`TAK` 后面跟 `n` 个数、空格分隔、行尾也带空格（原题）。
4. 判环用 `qsiz == cntt`：`qsiz` 是出队次数，有环时环上的点入度永远清不到 0。
5. `val` 里已经给出的位置也要参与上界比较，别单独跳过去。

**自测**：`2 1 1` + `2 5` + `1 2 1 1` → `TAK` + `1000000000 5`（此处约束没真正收紧，只验格式）；`2 1 1` + `1 1` + `1 2 1 1` → `NIE`（要求 `val[1]=1` 又要求 `val[1] > val[2] ≥ 1`，矛盾）；`3 1 1` + `1 5` + `1 3 1 1` → `TAK 5 4 4`（`-1` 边把 `[2,3]` 压到 4）（后两组本次已运行）。这三组能抓到「`-1` 写成 0」（第三组会给 `5 5 5`）和「不立即判死」（第二组会错判 `TAK`）。

**复杂度**：辅助边 `O((n + Σk) log n)`，拓扑 `O(V' + E')`。

---

## 五、Code05：炸弹 Bomb（点连区间 + 缩点 DP）

**关键观察**：`i` 号炸弹引爆后能炸到哪些炸弹？落点是区间 `[x-r, x+r]`，所以 **点 → 区间**，只要一棵出树（子 → 父）就够，没有「区间 → 点」的需求。连锁引爆的可达集一定是连续的**一段区间**（半径单调，炸到最左/最右就包住了中间所有），所以对每个点求「可达的最左、最右」，可达个数就是 `mostr - mostl + 1`。图里成环（互相能引爆）时直接缩点，在 DAG 上推最左最右。

**关键一步**：tarjan 缩点后，SCC 编号**倒序就是拓扑序**，一遍 dp：

```cpp
for (int i = sccCnt; i > 0; i--) {                 // 倒序 = 拓扑序
    for (int ei = headScc[i]; ei > 0; ei = nextScc[ei]) {
        int v = toScc[ei];
        mostl[v] = min(mostl[v], mostl[i]);
        mostr[v] = max(mostr[v], mostr[i]);
    }
}
// 查询
static int query(int node) {
    int scc = belong[node];
    int num = mostr[scc] - mostl[scc] + 1;
    return num;
}
// main
ans = (ans + 1LL * C::query(i) * i) % C::MOD;      // MOD = 1e9+7
```

**状态与不变量**：`belong[]` 是 tarjan 的 SCC 编号（**按出栈顺序逆序递增**，所以编号大的先被处理，这就是倒序即拓扑）；`mostl/mostr` 初值对圆点（真实点）是自己，对方点/辅助点取 `+∞/-∞` 或跳过；`query` 只查真实点。

**边界与易错**：

1. `ans` 必须 `long long` 再取模：`i` 到 `5e5`、`num` 到 `5e5`，乘积会溢出 `int`。
2. 辅助点没有「自己的位置」，`mostl/mostr` 初始化要区分真实点和辅助点；辅助点参与 dp 只能靠 SCC 里的真实点贡献。
3. tarjan 递归深度可达 `O(n log n)`，本题 `n = 5e5`，`main` 调的是迭代版；递归版一定要 `-Wl,--stack,268435456`。
4. 多测清空 `head[1..cntt]`，别 `memset` 全数组。
5. `x - r`、`x + r` 可能出界，`xToRange` 前要 clamp 到 `[1, n]`。

**自测**：`3` + `1 4` / `5 4` / `10 1` → `9`（本次已运行）。手算：1 炸到 `[-3,5]` ⇒ 连 2；2 炸到 `[1,9]` ⇒ 只连 1（`9` 差一格够不到 10）；3 炸到 `[9,11]` ⇒ 只自己。所以 `num = 2, 2, 1`，加权 `1×2 + 2×2 + 3×1 = 9`。这组的关键就是**差一格**：能抓到「区间端点算成开区间」（1 就炸不到 2）和「用 BFS 数可达」（`n = 5e5` 时必 TLE）。

**复杂度**：辅助边 `O(n log n)`，tarjan + dp `O(V' + E')`。

---

## 六、Code06：美丽的树（树剖优化建图）

**关键观察**：约束是「树上 `u-v` 路径的最小值是 `z`」或「最大值是 `z`」，等价于「路径上除 `z` 外的每个点都 `≥ z`（或 `≤ z`）」。树上路径不是区间，但**树剖把它拆成 `O(log n)` 段连续 dfn**，于是「路径 → 点」和「点 → 路径」都退化成上一节的区间问题，直接套两棵线段树。要求最小值那类用「其余点 → `z`」的入树（`rootIn`），要求最大值那类用「`z` → 其余点」的出树（`rootOut`）。

**关键一步**：`link` 里把路径拆成两段（跳过 `z` 自己），再按 op 选方向：

```cpp
static void pathSet(int op, int x, int y, int z) {
    if (op == 1) {                                    // 最小值 = z ⇒ 其余点 ≥ z
        if (x <= z && z <= y) { xToRange(z, x, z - 1, 1, n, rootIn); xToRange(z, z + 1, y, 1, n, rootIn); }
        else { xToRange(z, x, y, 1, n, rootIn); }
    } else {                                          // 最大值 = z ⇒ 其余点 ≤ z
        if (x <= z && z <= y) { rangeToX(x, z - 1, z, 1, n, rootOut); rangeToX(z + 1, y, z, 1, n, rootOut); }
        else { rangeToX(x, y, z, 1, n, rootOut); }
    }
}
// link(op, a, b, c)：树剖把 a-b 拆成若干 [l,r]（dfn），每段调 pathSet(op, l, r, dfn[c])
```

**状态与不变量**：**树剖之后所有区间都吃 dfn**，所以 `pathSet` 的 `x/y/z` 都是 dfn 值，`link` 里传的是 `dfn[c]`；题目钉死的点 `val[dfn]` 已经给定，拓扑时不再覆盖。`op == 1` 且 `x == y` 时 `z` 就是唯一一点，`min = max`，两段都为空，什么都不建——正确。

**边界与易错**：

1. `z` 不一定在 `x-y` 路径上吗？题目保证在；不在的话这条约束应该被忽略（原题没有这种数据）。
2. 输出是 `1..n` 的排列，但 `ans` 已经按**点号**存好（拓扑赋值时写 `ans[真实点]`），直接 `for (i = 1..n) cout << ans[i] << " "`，行尾带一个空格；有矛盾时单行输出 `-1`。
3. 拓扑时每个区间虚拟点也要出队计数，`qsiz == cntt` 才无环。
4. 树剖的 `dfn` 从 1 开始、`nid` 与 `seg` 互为反查，两棵树都用同一套 dfn。
5. `m, n ≤ 2e5`，边量 `MAXE = MAXN*50`，别按 `MAXN*20` 估。

**自测**：`3 1` + `1 2` / `2 3` + `2 1 3 3`（最大值是 3）→ `2 1 3`（本次已运行，合法排列，且 3 确实在最大位置）。能抓到「分段时没跳过 `z` 自己」（会让 `z` 既当约束又当被约束，出现自环）和「op 1/op 2 的树用反」。

**复杂度**：树剖拆链每条约 `O(log n)` 段，每段 `O(log n)`，总边 `O((n + m) log² n)`；拓扑 `O(V' + E')`。

---

## 七、Code07：美丽的树（倍增优化建图）

**关键观察**：同一道题，换个「区间」载体。倍增表本身就是 `O(n log n)` 个「长度 2^p 的倍增长链」，天然能把树上一条路径拆成 `O(log n)` 个倍增长链段。给每条倍增边开一个节点：`idx(u, p) = u * MAXP + p`，出树（`stout`，子 → 父）和入树（`stin`，父 → 子）各一份。树上路径拆两半、各自向上跳，得到 `O(log n)` 个 `(点, 层)` 区间。

**关键一步**：建边与「路径 → 点」：

```cpp
static int idx(int u, int p) { return u * C::MAXP + p; }
// 建树：stout[idx(u,p)] -> stout[idx(u,p-1)]、stout[idx(u,p)] -> stout[idx(stjump[u][p-1],p-1)]
//       stin[idx(u,p-1)] -> stin[idx(u,p)]、stin[idx(stjump[u][p-1],p-1)] -> stin[idx(u,p)]
static void pathOut(int u, int v, int x) {        // u-v 路径上所有点 -> x
    // 先把 u、v 跳到同一深度，再两段一起往上跳，每段一个倍增长链
}
static int nearest(int u, int v) { /* 路径上离 v 一步的点，用来跳过 v */ }
```

**状态与不变量**：`MAXK = MAXN * MAXP`（`MAXN=2e5, MAXP=17` ⇒ 3.4e6，边 `MAXN*201`）；辅助点编号从 `n+1` 起，真实点 `1..n`；拓扑后 `ans[nid] = ++val` 得到排列。

**边界与易错**：

1. `MAXK = MAXN * MAXP` 这种乘法上限一定要按最大 `n` 算，写小了直接 RE。
2. `nearest(v, u)` 是「从 `u` 往 `v` 的方向走一步」的点，用来把 `v` 自己排除在区间外；写反方向会把 `v` 也算进去。
3. 两个方向（出/入）的建边方向别抄错，出树是 `p → p-1` 两个分支，入树是反的。
4. `-1` 输出条件：拓扑有环或上界矛盾。
5. 内存是本题最大敌人：`MAXN*201` 条边 × 两个方向 ≈ 千万级 `int`，开 `inline static` 全局数组、别用 `vector`。

**自测**：`3 1` + `1 2`/`2 3` + `2 1 3 3` → `1 2 3`（本次已运行，与树剖版的 `2 1 3` 不同但都合法）。两个版本输出不必相同——**只要满足约束**，所以对拍时只能验「满足每条约束」+「是排列」，不能比字符串。

**复杂度**：辅助点 `O(n log n)`，边 `O((n + m) log n)`；拓扑 `O(V' + E')`。

---

## 八、Code08：逛森林 Forest（树上路径连路径）

**关键观察**：最一般的形式：每次给「树上 `a-b` 路径 → `c-d` 路径」，带权 `w`，边是**单向的**（`op 1`）。直接建也是 `O(n²)`。做法和 Code02 一样用两个中间点：`pathOut(a,b,x)`（路径上所有点 → `x`，0 权）、`pathIn(c,d,y)`（`y` → 路径上所有点，0 权）、`x -w-> y`。两条路径都在树上，所以还是用倍增拆段，两棵树各建一份。

**关键一步**：

```cpp
static void pathToPath(int a, int b, int c, int d, int w) {
    int x = ++cntt;
    int y = ++cntt;
    pathOut(a, b, x);         // a-b 路径 -> x
    pathIn(c, d, y);          // y -> c-d 路径
    addEdge2(x, y, w);        // 这条「飞行」的代价
}
static void dijkstra() { /* 从 1 出发，普通堆 Dijkstra */ }
```

**状态与不变量**：这张图分两批输入——`op 2` 是**加一条树边**（`u-v` 带权 `w`，用并查集保证每次加完还是森林，所以加边是「只加不回退」的在线过程），`op 1` 才是「路径 → 路径」的跳转约束，而且只有当 `a-b` 两端已连通、`c-d` 两端已连通时才收下（否则那条路径根本不存在）。第一批边决定树结构，第二批约束等树建完再统一 `pathToPath` 挂上去，最后从 1 号点跑 Dijkstra。

**边界与易错**：

1. `op 2` 是 `u v w`（加树边，三个数），`op 1` 是 `a b c d w`（五个数），两者行宽不同，别按同一个格式读。
2. 第一行是 `n m s`，其中 `s` 读进来**没用到**（代码里只读不存），换题目时要留意这个位置原本是什么。
3. 距离用 `long long`（`w ≤ 1e9`，路径长可累加）。
4. 不连通输出 `-1`。
5. `a-b` 与 `c-d` 可能重叠，重叠点会同时被「出」和「入」接上——这在有向图里是对的（路径上任何一个点都能作为出发点或到达点），别去重。
6. `MAXN = 5e4`、`MAXE = 3e7`：倍增建图边多，数组按题面给的上限开。

**自测**：`4 3 1` + `2 1 2 1` / `2 2 3 1` / `1 1 1 3 3 5` → `0 1 2 -1`（本次已运行：前两条建出链 `1-2-3`，`op 1` 再挂一条 `1-1 → 3-3` 的跳转，4 号点孤立所以是 `-1`）。能抓到「`pathOut`/`pathIn` 用反」（会给出 `-1 0 1` 之类）和「距离没用 `long long`」。

**复杂度**：边 `O((n + m) log n)`，Dijkstra `O(E' log V')`。

---

## 九、Code09：监狱 Jail（路径连路径 + 拓扑判环）

**关键观察**：要求「按顺序走完 `m` 条路径，任何一条边都不能走两次」。这等价于：对相邻两条路径 `P_i`、`P_{i+1}`，**必须存在一个点，它同时属于 `P_i` 的末尾和 `P_{i+1}` 的开头**，于是能「连着走」；把每条路径建成一个点，`P_i → P_{i+1}` 连边，最后判这张图有没有环（环 = 走回头路 = 重复边）。每条路径进来靠它的两个端点「标签点」，出去靠两个端点标签点。

**关键一步**：`m` 条路径各开一个「囚犯节点」，路径 `x-y` 靠 `startTag[x]/endTag[x]` 两个标签点接入，标签点本身由倍增树连到路径上所有点：

```cpp
static void link(int x, int y) {
    int prisoner = ++cntt;
    addEdge2(prisoner, startTag[x]);          // 从 x 出发
    addEdge2(prisoner, endTag[x]);
    addEdge2(startTag[y], prisoner);          // 走到 y
    addEdge2(endTag[y], prisoner);
    if (stjump[x][0] != y && stjump[y][0] != x) {   // x、y 不相邻才需要建中间段
        int a = nearest(y, x); int b = nearest(x, y);
        pathSet(a, b, prisoner);              // 路径上「除两端外」的点 → prisoner
    }
}
```

**状态与不变量**：`startTag[i] = i`、`endTag[i] = i + n`，`cntt` 从 `n << 1` 起（`2n` 个标签点 + 倍增辅助点 + `m` 个囚犯点）；`pathSet` 建 4 条边把路径段接进倍增树。拓扑判环：每个节点（含辅助点）入度清到 0 才合法。

**边界与易错**：

1. `if (stjump[x][0] != y && stjump[y][0] != x)` 这个特判不能删：`x`、`y` 直接相邻时，中间段为空，硬建会造出多余的边甚至自环。
2. `cntt = n << 1` 起步，`startTag` 和 `endTag` 两套标签分开用，别都用 `i`。
3. 多测，`prepare()` 清 `head[1..cntt]` 与 `MAXK` 那份倍增节点。
4. 输出 `Yes` / `No`，大小写按题面。
5. 路径长度 1（`x == y`）时 `a`、`b` 会算成自己，`pathSet` 段为空，正好不建——别特判反而加出环。

**自测**：`3` 组：`n=2` 边 `1-2`、一条路径 `1 2` → `Yes`；`n=3` 链、路径 `1 3` 与 `3 1` → `No`（走回头必然重复边）；`n=4` 链、路径 `1 2` 与 `3 4` → `Yes`（两段不重叠）（本次已运行）。第二组能抓到「没判环」和「特判写错」。

**复杂度**：辅助点 `O((n + m) log n)`，拓扑 `O(V' + E')`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 快读 | 每个文件自带 `struct FastReader`（`fread` 缓冲 + 手写整数解析），多测和大输入必须用它，`cin` 会超时 |
| 下标压平 | 倍增建图把 `(点, 层)` 压成 `u * MAXP + p`，`MAXK = MAXN * MAXP`；`MAXP = 17/18` 按 `n` 的最大值定 |
| 线段树叶子复用 | `build` 碰到 `l == r` 直接 `rt = l` 返回真实点号，`cntt` 从 `n` 起（不是从 1 起） |
| 树剖区间吃 dfn | 树剖版的区间函数收的是 dfn，`link` 里传 `dfn[c]`；`nid/seg` 互为反查 |
| 两棵树共数组 | 出树、入树共用 `ls/rs` 和 `cntt`，只靠 `rootOut/rootIn` 区分，别开两份 |
| `deque` | 0-1 BFS 用 `deque<int>`，0 权 `push_front`、1 权 `push_back` |
| 递归深度 | 本题递归都在 `O(log n)` 深度（建线段树、树剖），安全；只有 tarjan 需要用迭代版 |
| 多测清空 | 只清 `head[1..cntt]`；`memset` 整个大数组会 TLE |
| 输出格式 | Desert 的行尾带空格、Legacy 的以空格收尾不换行、Road 的首组无解串固定，全部照抄 |
| 栈 | 194 的递归版要 `-Wl,--stack,268435456`；195 只有迭代 tarjan，一般不需要，但递归写 `build` 时加上更保险 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：18 个 cpp（9 题 × 2 版）全部 `g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456`，**0 error、0 warning**。
- 自测实跑（`_1` 与 `_2` 逐字节一致）：
  - Code01 `5 5 1`（五条操作）→ `0 3 3 3 2`
  - Code02 `5 2 1` + `1 2 3 4` / `3 4 5 5` → `0 2 1 1 2`
  - Code03 `3` 组 → `5` / `0` / `CreationAugust is a sb!`
  - Code04 `2 1 1`+`2 5`+`1 2 1 1` → `TAK` + `1000000000 5 `；`2 1 1`+`1 1`+`1 2 1 1` → `NIE`；`3 1 1`+`1 5`+`1 3 1 1` → `TAK` + `5 4 4 `
  - Code05 `3` + `1 4` / `5 4` / `10 1` → `9`
  - Code06 `3 1` + `1 2`/`2 3` + `2 1 3 3` → `2 1 3`；Code07 同输入 → `1 2 3`（两者都合法，不要求相同）
  - Code08 `4 3 1` + 三条操作 → `0 1 2 -1`
  - Code09 `3` 组 → `Yes` / `No` / `Yes`
- 随机对拍（Python 3.14.3，`tmpdir/xcheck195.py`）：
  - Code01 两版 vs 「把区间操作暴力展开成边再跑堆 Dijkstra」，100 轮 `n ≤ 6`，**0 处不一致**
  - Code05 两版 vs 暴力模拟连锁引爆，100 轮 `n ≤ 6`，**0 处不一致**
  - Code02 两版 vs 暴力 0-1 BFS，120 轮，唯一差异是不连通点输出 `1073741824`（`1<<30`）而非 `-1`；题目保证整图连通，不触发
- 大规模：Code05 `n = 2e5`（`x = 100i`、`r = 150`）→ `971999867`，两版相同，103ms / 142ms。
- 待核实：
  - HDU 5669（Code03）的原题链接现在是否还能打开没有验证（只按题号给链接）。
  - Code03 的 `MAXK = 11` 是按 `k ≤ 10` 定的，题面若允许更大的 `k` 需要改（代码里有 `time < k` 的保护，但数组会越界）。
  - Code06/07 的输出不唯一，所以没做字符串对拍，只验证了「是排列 + 满足每条约束」这一层。
  - 194 那篇里提到 Code07（P4334）卡常，本集没有同类问题，未验证。
- 踩坑记录：PowerShell 管道重定向写 `.in` 会把大文件写坏（1.28MB → 1.08MB），程序读残缺数据报 `0xC0000005`；改用 `cmd /c "gen.exe > x.in"` 正常。

</details>
