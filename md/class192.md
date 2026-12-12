# 192【挺难】边双缩点的更多题

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集是**边双连通分量（桥双）**的成套练习。核心套路只有一套：

1. `tarjan` 求桥，同时用栈弹出边双，记 `belong[u]`；
2. 按 `belong` 重连边，得到一棵树（若是原图有多个连通区，就是森林）；
3. 剩下的都在这棵树上做：树的直径、倍增 LCA、树上差分、树上依赖 DP。

七道题分别把第 3 步换成不同的树算法，所以真正的考点是"缩点之后变成什么问题"。另外注意两个写法细节：`cntg` 从 1 开始、正反边成对存，判父边用 `(e ^ 1) == preEdge`；原图有重边时不能按点判父，否则重边会被误当回边，桥就判丢了。

## 文件索引

| 题 | 文件 | 做法 |
| --- | --- | --- |
| 追寻文物 | `Code01_PursuitArtifacts1/2.cpp` | 边双缩点 + 树上带权路径 |
| 最多的桥 | `Code02_MostBridges1/2.cpp` | 边双缩点 + 树的直径 |
| 越狱老虎桥 | `Code03_PrisonBreak1/2.cpp` | 边双缩点 + 二分 + 直径判可行 |
| 神会作弊 | `Code04_GodCheat1/2.cpp` | 边双（先去重边）+ 倍增 LCA |
| 旅行家 | `Code05_Traveler1/2.cpp` | 边双 + RMQ 求 LCA + 树上差分 |
| 只能一个方向 | `Code06_OneDirection1/2.cpp` | 边双 + 倍增 LCA + 上下方向标记 |
| 建造军营 | `Code07_MilitaryCamp1/2.cpp` | 边双 + 树上依赖 DP |

`*1` 是 Java 版转写（`struct` 包 `static` 成员），`*2` 是原文件里注释掉的 C++ 版整理，两份逻辑等价。

## 一、追寻文物（Code01）

**题意**：无向连通图，`n, m ≤ 3e5`，每条边有个 0/1 属性表示有没有文物。从 `s` 走到 `t`，每条边最多走一次，问能不能经过文物。输出 `YES` / `NO`。

**思路**：一条边最多走一次，走进一个边双之后就能在里面随便绕出来，所以边双内部的所有边都"可去可不去"。于是把点缩到边双，边双之间只剩桥，桥是必走的。

- 边双内部有任意一条 1 边 → `val[ebcc] = 1`；
- 跨边双的边就是桥，带着自己的 `c[i]` 建新图；
- 新图是树，从 `s` 沿唯一路径 dfs 到 `t`，只要路上任意一个 `val` 为 1，或任意一条桥权为 1，就是 `YES`。

```cpp
void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) continue;
        int v = to[e];
        if (dfn[v] == 0) { tarjan(v, e); low[u] = min(low[u], low[v]); }
        else low[u] = min(low[u], dfn[v]);
    }
    if (dfn[u] == low[u]) {
        ebccCnt++;
        int pop;
        do { pop = sta[top--]; belong[pop] = ebccCnt; } while (pop != u);
    }
}

// 树上找 s -> t 的路，ok 表示「到目前为止遇见过 1」
static bool check(int u, int fa, bool ok) {
    ok |= val[u] > 0;
    if (u == t) return ok;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        int w = weight[e];
        if (v != fa && check(v, u, ok || w > 0)) return true;   // 桥权为 1 也算
    }
    return false;
}
```

**复杂度**：`O(n + m)`。

**易错点**：缩点时边双内部的 `c[i] = 1` 要汇总到 `val` 上，只统计桥会漏；`check` 的 `ok` 要往下传（用返回值合并，别用全局变量回滚）。

## 二、最多的桥（Code02）

**题意**：`n, m ≤ 3e5`，边上走一次，问一条路径最多经过多少条桥。

**思路**：桥就是缩点后树上的边，走过一条路径最大化桥数 = 树上直径。缩点后跑两遍 dfs，或者一遍树形 dp 求"往下最长的两条链之和"。

```cpp
// 边双缩点后是树，答案就是树的直径
static void dpOnTree(int u, int fa) {
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dpOnTree(v, u);
        // 用「当前的 dist[u]」当另一条链，跟 v 这条链拼一次直径
        diameter = max(diameter, dist[u] + dist[v] + 1);
        dist[u] = max(dist[u], dist[v] + 1);
    }
}
```

**复杂度**：`O(n + m)`。

**易错点**：直径是 `first + second`，不是 `first + 1`；缩点后可能不连通，要对每个根都跑一遍。

## 三、越狱老虎桥（Code03）

**题意**：`n ≤ 5e5, m ≤ 1e6`，每条边有代价。敌人会凭空加一条不可破坏的边（相当于在树上圈出一条路径，路径上的桥都拆不动了），你要**只拆一条**边，把图切成两个连通区，且拆得动。求最少花多少钱才能保证无论敌人怎么加边都成功，无解输出 `-1`。

**思路**：二分答案 `limit`，只把代价 `≤ limit` 的桥当成"可拆边"。设可拆边数为 `edgeCnt`，这些边在原树上构成的直径是 `diameter`。

- `diameter < edgeCnt` → 敌人加的边最多覆盖一条链上的边，剩下的可拆边不在同一条路径上，必有一条能拆 → 可行；
- 否则敌人可以把所有可拆边串在一条链上，一条边全废掉 → 不可行。

```cpp
// limit 是准备的钱：花费 <= limit 的割边算「可拆」记 1，否则记 0
// 敌人新增一条边 = 在树上圈出一条路径，路径上的割边都拆不动了
static void dpOnTree(int u, int fa, int limit) {
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dpOnTree(v, u, limit);
        int w = weight[e] <= limit ? 1 : 0;
        edgeCnt += w;                                    // 可拆边的总数
        diameter = max(diameter, dist[u] + dist[v] + w); // 可拆边的「最长链」
        dist[u] = max(dist[u], dist[v] + w);
    }
}

static bool check(int limit) {
    for (int i = 1; i <= ebccCnt; i++) dist[i] = 0;
    diameter = edgeCnt = 0;
    dpOnTree(1, 0, limit);
    return diameter < edgeCnt;   // 可拆边不全在同一条路径上，才稳赢
}
```

**复杂度**：`O((n + m) log C)`。

**易错点**：不可拆的边不能计入 `edgeCnt`，但它两边的可拆边仍可能被串起来，所以 `dist` 要能跨过不可拆边继续累加；二分的下界是 1、上界是最大边权，找不到就是 `-1`。

## 四、神会作弊（Code04）

**题意**：`n ≤ 1e4, m ≤ 5e4`，无向图有重边但**重边只算一次**。同一边双内两点距离记 1，否则是树上路径点数。`q` 次询问，答案要打成二进制输出。

**思路**：先把重边去重（按 `(min, max)` 排序后跳掉相同对），因为不去重的话 `tarjan` 会把重边当成环，桥就判错了。然后边双缩点 → 树 → 倍增 LCA。答案点数 = `dep[x] + dep[y] - 2 * dep[lca] + 1`，再转二进制。

```cpp
static int getLca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int p = MAXP - 1; p >= 0; p--)
        if (dep[stjump[x][p]] >= dep[y]) x = stjump[x][p];
    if (x == y) return x;
    for (int p = MAXP - 1; p >= 0; p--)
        if (stjump[x][p] != stjump[y][p]) { x = stjump[x][p]; y = stjump[y][p]; }
    return stjump[x][0];
}

static string toBinaryString(int x) {   // 等价 Integer.toBinaryString
    if (x == 0) return "0";
    string s;
    while (x > 0) { s.push_back((x & 1) ? '1' : '0'); x >>= 1; }
    reverse(s.begin(), s.end());
    return s;
}
```

**复杂度**：`O(m log m + q log n)`。

**易错点**：`x & 1` 用的是 int，没有 `>>>` 的问题；但 Java 里 `x >>= 1` 对正数等价，C++ 直接 `>>` 就行。别忘 `+1`（点数不是边数）。

## 五、旅行家（Code05）

**题意**：`n ≤ 5e5, m ≤ 2e6, q ≤ 1e6`，点权。`q` 次 `(x, y)`，把 `x→y` 的所有路径都走一遍，同一个点只算一次，求走过的点权总和。

**思路**：边双内部的点只要路径碰到一次就全算，所以先把点权按边双求 `sum[ebcc]`。缩点后是树，一次询问等价于 `x` 到 `y` 路径上的点，用树上差分标记，最后自底向上合并，标记 `> 0` 的边双累加 `sum`。

LCA 这里用了**欧拉序 + RMQ**（比倍增快，扛 1e6 次询问）：`dfn` 记第一次访问的时间，区间长度取 `lg2[y - x + 1]`。

```cpp
static int getLCA(int x, int y) {
    if (x == y) return x;
    x = dfn[x]; y = dfn[y];
    if (x > y) swap(x, y);
    x++;                                   // 区间是 (dfn[x], dfn[y]]
    int k = lg2[y - x + 1];
    return getUp(rmq[x][k], rmq[y - (1 << k) + 1][k]);   // 取 dep 小的
}

// 树上差分：路径 (x, y) 上的点各加 1
xylca = getLCA(x, y);
lcafa = getFather(xylca);
useCnt[x]++; useCnt[y]++; useCnt[xylca]--; useCnt[lcafa]--;

static void dfsOnTree(int u, int fa) {    // 自底向上合并标记
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa) { dfsOnTree(v, u); useCnt[u] += useCnt[v]; }
    }
}

for (int i = 1; i <= ebccCnt; i++)
    if (useCnt[i] > 0) ans += sum[i];
```

**复杂度**：`O(n + m + q)`（预处理 RMQ `O(n log n)`）。

**易错点**：欧拉序区间要 `x++`（去掉重复的左端点）；`useCnt[lca]--` 后还要 `useCnt[father(lca)]--`，标准差分两减。原 java 用 int 累加，点权很大时可能溢出，C++ 版保留 `int` 原样并在注释里说明（要保险改 `long long` 即可）。另外别被"迭代版 tarjan2"骗了——建欧拉序的 `dfs` 和最后的 `dfsOnTree` 还是递归，深度到 `5e5`，本地不加大栈 200000 点链就崩（`0xC00000FD`），原代码没改迭代，只在注释里写明。

## 六、只能一个方向（Code06）

**题意**：`n, m ≤ 2e5`，图可以不连通。每条无向边必须定一个方向，`q` 条 `x → y` 要求全部满足。问有没有方案。

**思路**：边双内部是个环系，任意方向都能绕出来，所以只看缩点后的树。对每条要求 `x → y`，树上 `x` 到 `y` 的每一段都必须"顺着走"：从 `x` 往上到 `lca` 是**向上**，从 `lca` 往下到 `y` 是**向下**。一条树边如果同时被要求向上和向下，就冲突。

用两个标记：`upCnt` 记"要求这条边方向朝父"，`downCnt` 记"朝子"。

```cpp
// 每条要求拆成两段，各打一个标记
xylca = getLca(x, y);
upCnt[x]++;      upCnt[xylca]--;
downCnt[y]++;    downCnt[xylca]--;

static bool check(int u, int fa) {
    vis[u] = true;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa) {
            if (!check(v, u)) return false;
            upCnt[u] += upCnt[v];
            downCnt[u] += downCnt[v];
        }
    }
    return upCnt[u] == 0 || downCnt[u] == 0;   // 同时非 0 就冲突
}
```

**复杂度**：`O(n + m + q log n)`。

**易错点**：`block[x] != block[y]` 直接 `No`（不连通永远走不到）；缩点后森林要按连通块各建一次倍增表。

## 七、建造军营（Code07）

**题意**：洛谷 P8867 [NOIP2022]。`n ≤ 5e5, m ≤ 1e6`，选至少一座城建军营、选一些路派兵。敌人炸掉任意一条**没兵**的路后，任意两座军营仍要连通。求方案数 mod 1e9+7。

**思路**：边双内部的边炸了不影响连通，所以只有桥需要考虑。缩点成树后：

- 军营所在的分量里，选点方案 `2^size - 1`；
- 子树内的桥，要么全派兵，要么全不选点；
- 树上依赖 DP，`dp[u]` = 子树 `u` 至少造一个军营，且"军营到 `u` 的桥全派兵"的方案数。

```cpp
dp[u] = power2[ebccSiz[u]] - 1;
bridge[u] = 0;
for (每个儿子 v) {
    dpOnTree(v, u);
    // 只选 v 侧 / 只选之前侧 / 两侧都选
    dp[u] = (dp[u] * power2[bridge[v]] * 2 % MOD
           + power2[bridge[u]] * dp[v] % MOD
           + dp[u] * dp[v] % MOD) % MOD;
    bridge[u] += bridge[v] + 1;
}

// 军营最高点是 1 号分量，上面的桥都自由
ans = dp[1];
// 军营最高点在 i 号分量：它上面的桥必须派兵
for (int i = 2; i <= ebccCnt; i++)
    ans = (ans + dp[i] * power2[total - bridge[i] - 1]) % MOD;
// 树外的边（边双内部的边）全部随意
ans = ans * power2[m - total] % MOD;
```

**复杂度**：`O(n + m)`。

**易错点**：`power2` 要开到 `m` 而不是 `n`；`dp[u] * power2[bridge[v]] * 2` 里的 `*2` 是 `u-v` 这条桥的两个方向；`5e5` 的递归会爆栈，原码另写了迭代版 `tarjan2 / dpOnTree2`，本集 cpp 两套都保留。

## C++ 移植要点

1. `int[]` 全部换 `vector<int>` 或全局静态数组；`n、m` 到 `1e6` 级别的数组一律放全局，别放栈上。
2. `LinkedList` → `deque`，`HashSet` → `unordered_set`，`HashMap` → `unordered_map`；本集实际只用到数组。
3. `StringBuilder` → `std::string`，`Integer.toBinaryString` → 手写 `toBinary`。
4. Java 里 `>>>`（逻辑右移）只在处理负数时才有区别，本集没有用到无符号语义，直接 `>>` 即可。
5. 类方法按原名照留：`*1` 用 `struct` + `static` 成员，`*2` 用原作者的全局数组版。
6. `static const int MAXN` 在 C++17 里配合 `inline static` 使用，避免链接错误。
7. 递归深度到 `5e5` 时本地测试要加 `-Wl,--stack=268435456`，在线评测机的栈一般够。
8. 原 java 里被整块注释掉的 C++（`*2` 文件）要整理成可编译代码，别原样保留注释。

## 正确性验证

编译全部 14 个文件，`-std=c++17 -Wall -O2`，**0 warning 0 error**。手推小数据核对：

| 文件 | 输入 | 期望 | 实际 |
| --- | --- | --- | --- |
| Code01 | 2 点 1 条权 1 的边，s=1 t=2 | YES | YES |
| Code01 | 同上但边权 0 | NO | NO |
| Code01 | 3 点三角形，1-2 权 1，s=1 t=3 | YES | YES |
| Code02 | 3 点链 | 2 | 2 |
| Code02 | 2 点 1 边 | 1 | 1 |
| Code03 | 2 点 1 边（敌人加平行边，拆不动） | -1 | -1 |
| Code03 | 4 点星，1-2/1-3 权 5、1-4 权 7 | 7 | 7 |
| Code04 | 3 点三角形，问 1→2 | 1 | 1 |
| Code04 | 4 点链，问 1→4 | 100 | 100 |
| Code05 | 2 点点权 5/7，问 1→2 | 12 | 12 |
| Code05 | 三角形点权 1/2/4，问 1→2 | 7 | 7 |
| Code06 | 2 点 1 边，要求 1→2 | Yes | Yes |
| Code06 | 3 点链，同时要求 1→3 和 3→1 | No | No |
| Code07 | n=2, m=1 | 5 | 5 |
| Code07 | 三角形 | 56 | 56 |

15 组小数据两份实现（`*1` / `*2`）输出全部一致，且与手算相符。手推两例：

- `Code07` n=2：`{1}` 2 种、`{2}` 2 种、`{1,2}` 必须选那条路 1 种，共 5；
- `Code07` 三角形：`(2^3-1) * 2^3 = 56`（先选军营集合，再决定三条边派不派兵）。

再拿随机中图对拍（`System.Random` 固定种子，树 + 随机补边、含重边）：

| 用例 | 规模 | `*1` | `*2` |
| --- | --- | --- | --- |
| Code01 | 150 点 220 边 | YES | YES |
| Code02 | 200 点 260 边 | 4 | 4 |
| Code03 | 150 点 220 边 | 1 | 1 |
| Code04 | 150 点 260 边（含 40 条重边），60 次询问 | 60 行逐条相同 | 同左 |
| Code05 | 300 点 420 边 120 询问 | 127290 | 127290 |
| Code06 | 150 点 200 边 60 询问 | No | No |
| Code07 | 200 点 260 边 | 741613680 | 741613680 |

深链栈测试：`Code05_1` 跑 200000 点链（全 1 权，问 1→n）默认栈崩在 `0xC00000FD`，加 `-Wl,--stack=268435456` 后输出 200000（正确）；`Code07_1`（迭代版）跑 400000 点链默认栈直接输出 961119710，与递归版加大栈的结果相同。

## 本集小结

边双缩点是"把环压掉、只留桥"的标准动作。缩完图一定变成树（或森林），后面全是树上算法：直径、LCA、差分、DP。

判桥记住 `(e ^ 1) == preEdge` 而不是 `v == fa`，重边才不会被误判回边。七道题分别对应七种树上的收尾算法，写熟这套模板，剩下的就是读题把"要求"翻译成树上的条件。
