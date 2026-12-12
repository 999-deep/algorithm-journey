# 189【必备】强连通分量（Tarjan）

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集只干一件事：在有向图里找强连通分量（SCC）。Tarjan 用 `dfn/low` 一个 dfs 把分量切出来，后面九道题都是「切完分量再数点什么」——数出度、数入度、取最小点权、判唯一拓扑层、判两个点是否同分量。顺带把「递归改迭代」的机械写法也过了一遍，因为 `n = 10^5` 的链状图在 java 里会把栈打爆。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 强连通分量模版 1 | 洛谷 B3609 | [Code01_SCC1.cpp](../cpp/class189/Code01_SCC1.cpp)、[Code01_SCC2.cpp](../cpp/class189/Code01_SCC2.cpp) | ACM：`n m` + `m` 条边；输出分量数 + 每个分量（升序，按首个点出现顺序） |
| 强连通分量模版 2 | 洛谷 U224391 | [Code02_SCC1.cpp](../cpp/class189/Code02_SCC1.cpp)、[Code02_SCC2.cpp](../cpp/class189/Code02_SCC2.cpp) | ACM：同上；输出分量数 + 每行「大小 + 点编号」 |
| 上白泽慧音 | 洛谷 P1726 | [Code03_SCC1.cpp](../cpp/class189/Code03_SCC1.cpp)、[Code03_SCC2.cpp](../cpp/class189/Code03_SCC2.cpp) | ACM：`n m` + `m` 行 `a b t`（t=1 单向、t=2 双向） |
| 受欢迎的牛 | 洛谷 P2341 | [Code04_PopularCow1.cpp](../cpp/class189/Code04_PopularCow1.cpp)、[Code04_PopularCow2.cpp](../cpp/class189/Code04_PopularCow2.cpp) | ACM：`n m` + 边表；输出一个数 |
| 消息扩散 | 洛谷 P2002 | [Code05_NewsSpread1.cpp](../cpp/class189/Code05_NewsSpread1.cpp)、[Code05_NewsSpread2.cpp](../cpp/class189/Code05_NewsSpread2.cpp) | ACM：`n m` + 边表；输出一个数 |
| 校园网络 | 洛谷 P2812 | [Code06_NetworkOfSchools1.cpp](../cpp/class189/Code06_NetworkOfSchools1.cpp)、[Code06_NetworkOfSchools2.cpp](../cpp/class189/Code06_NetworkOfSchools2.cpp) | ACM：`n` + 每点一行出边、以 0 结尾；输出两行 |
| 间谍网络 | 洛谷 P1262 | [Code07_Spy1.cpp](../cpp/class189/Code07_Spy1.cpp)、[Code07_Spy2.cpp](../cpp/class189/Code07_Spy2.cpp) | ACM：`n p` + `p` 行「点 价」+ `m` + 边表 |
| 检查站 | CF 427C | [Code08_Checkposts1.cpp](../cpp/class189/Code08_Checkposts1.cpp)、[Code08_Checkposts2.cpp](../cpp/class189/Code08_Checkposts2.cpp) | ACM：`n` + 点权 + `m` + 边表；输出「最小权和 方案数」 |
| 任意两点都有路 | 洛谷 P10944 | [Code09_HasPath1.cpp](../cpp/class189/Code09_HasPath1.cpp)、[Code09_HasPath2.cpp](../cpp/class189/Code09_HasPath2.cpp) | ACM：`t` 组，每组 `n m` + 边表；输出 Yes / No |
| 稳定婚姻 | 洛谷 P1407 | [Code10_SafeMarriage1.cpp](../cpp/class189/Code10_SafeMarriage1.cpp)、[Code10_SafeMarriage2.cpp](../cpp/class189/Code10_SafeMarriage2.cpp) | ACM：`n` + `n` 行夫妻（女 男）+ `m` + `m` 行暧昧（女 男） |

> 每个题目都有两个文件：`*1` 是转写自 java 的版本（含递归 `tarjan1` 和迭代 `tarjan2`，`main` 调迭代版），`*2` 是原 java 里那段整块注释掉的作者 C++ 版（纯递归），保留下来当对照。

---

## 一、强连通分量模版 1（Code01_SCC1 / SCC2）

**题意**：洛谷 B3609。有向图可能有重边和自环，输出 SCC 个数；每个分量占一行，分量内节点按编号升序输出，分量之间按「1 号点所在分量、2 号点所在分量……若已输出则跳过」的顺序。

**核心思想**：一次 dfs 用 `dfn`（时间戳）和 `low`（能绕回的最小时间戳）划分量。`dfn[u] == low[u]` 说明 `u` 是这个分量的「头」，此时把栈里 `u` 以上（含 `u`）的点全弹出来，它们就是同一个分量。

**关键代码**：

```cpp
static void tarjan1(int u) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {                 // 树边
            tarjan1(v);
            low[u] = min(low[u], low[v]);
        } else if (belong[v] == 0) {       // 回边，且 v 还在栈里
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        sccCnt++;
        sccl[sccCnt] = idx + 1;
        int pop;
        do {
            pop = sta[top--];
            belong[pop] = sccCnt;
            sccArr[++idx] = pop;
        } while (pop != u);
        sccr[sccCnt] = idx;
    }
}
```

输出时用 `sccArr + sccl[i]` 到 `sccArr + sccr[i]` 这一段，`sort` 一遍就是分量内部升序；再按 `i = 1..n` 扫 `belong[i]` 首次出现打印，天然满足「分量之间按首点编号」的要求。

**迭代版（`tarjan2`）怎么改**：模拟递归栈，每个栈帧存 `(u, status, e)`。`status = -1` 是刚进点，做初始化和 `e = head[u]`；`status = 0` 表示「儿子刚跑完」，回来合并 `low[v]`；`status = 1` 表示「这个儿子 dfn 不为 0」，直接合并 `dfn[v]`。每个分支做完都把 `e = nxt[e]` 往后挪，`e == 0` 时判头收分量。

**复杂度**：`O(n + m)` 时间，`O(n + m)` 空间（`MAXN = 10001`、`MAXM = 100001`）。

**易错点**：

- 回边判断必须是 `belong[v] == 0`，不是 `dfn[v] != 0`。已经确定了分量的点是「弃边」，拿它更新 `low` 会把分量划小。
- `do-while` 至少弹一次，别写成 `while`，否则 `u` 自己弹不出来。
- 排序要在收完所有分量之后统一做，边收边排下标会乱。

---

## 二、强连通分量模版 2（Code02_SCC1 / SCC2）

**题意**：洛谷 U224391。和上一题同图同算法，只是输出改成「先输出分量数，再每行输出 `大小` 和分量内的点（顺序随意）」。

**核心思想**：多维护一个 `sccSiz[]`，在 `do-while` 里 `sccSiz[sccCnt]++` 即可。转写时直接按 tarjan 的弹出顺序输出，不需要排序。

**关键代码**：

```cpp
if (dfn[u] == low[u]) {
    sccCnt++;
    sccl[sccCnt] = idx + 1;
    int pop;
    do {
        pop = sta[top--];
        belong[pop] = sccCnt;
        sccArr[++idx] = pop;
        sccSiz[sccCnt]++;
    } while (pop != u);
    sccr[sccCnt] = idx;
}
```

**复杂度**：`O(n + m)`；`MAXN = 50001`、`MAXM = 100001`。

**易错点**：

- 这题允许任意顺序，别看到自己输出 `6 5 4` 就以为错了去加排序，加了反而多做活。
- 两题的 `MAXN/MAXM` 不同（1e4/1e5 与 5e4/1e5），换题一定把常量一起改。

---

## 三、上白泽慧音（Code03_SCC1 / SCC2）

**题意**：洛谷 P1726。`n` 个点 `m` 条路，`t = 1` 是单向 `a → b`，`t = 2` 是双向。求最大的绝对连通区域（就是最大的 SCC）：先输出点数，再按编号升序输出这些点；若有多个同样大的，取字典序最小的。

**核心思想**：`t = 2` 就正反各连一条边，把无向化成有向；然后 tarjan 求 `sccSiz`，取 `largest = max sccSiz[i]`。字典序最小不用真的比较集合：从 `i = 1` 往大扫，找到第一个 `sccSiz[belong[i]] == largest` 的分量，它的最小点号就是全局最小，从 `i` 往后把同分量的点输出即可。

**关键代码**：

```cpp
int largest = 0;
for (int i = 1; i <= sccCnt; i++) {
    largest = max(largest, sccSiz[i]);
}
cout << largest << '\n';
for (int i = 1; i <= n; i++) {
    if (sccSiz[belong[i]] == largest) {
        int scc = belong[i];
        for (int j = i; j <= n; j++) {
            if (belong[j] == scc) cout << j << ' ';
        }
        break;
    }
}
```

**复杂度**：`O(n + m)`；`n ≤ 5000`、`m ≤ 5×10^4`。

**易错点**：

- 字典序比较的是「升序排列后的第一个不同元素」，因为从 1 开始扫，谁先撞上最大的分量谁就赢，这个贪心是成立的（后面分量的首点只会更大）。
- 双向边别只加一条，`t == 2` 要 `addEdge(a,b); addEdge(b,a);`。
- 输出末尾多一个空格是允许的，但别漏换行。

---

## 四、受欢迎的牛（Code04_PopularCow1 / PopularCow2）

**题意**：洛谷 P2341。`n` 头牛，`m` 条「A 喜欢 B」，喜欢关系可传递。问有多少头牛被所有牛喜欢（每头牛喜欢自己）。

**核心思想**：缩点后是 DAG。若 DAG 里**恰有一个**出度为 0 的分量，那个分量里的所有牛都能被到达，答案就是它的 `sccSiz`；出度为 0 的分量多于一个，这些分量互相到不了，答案 0。

**关键代码**：

```cpp
for (int i = 1; i <= m; i++) {
    int scc1 = belong[a[i]], scc2 = belong[b[i]];
    if (scc1 != scc2) outdegree[scc1]++;
}
int num = 0, siz = 0;
for (int i = 1; i <= sccCnt; i++) {
    if (outdegree[i] == 0) {
        num++;
        siz = sccSiz[i];
    }
    if (num > 1) { siz = 0; break; }
}
cout << siz << '\n';
```

**复杂度**：`O(n + m)`；`n ≤ 10^4`、`m ≤ 5×10^4`。

**易错点**：

- 重边会让 `outdegree` 重复加，但这里只判「是否为 0」，重复不影响答案，所以作者没去重。
- 别用入度：入度为 0 的分量是「源头」，那是下一题的消息扩散。
- `num > 1` 时直接把 `siz` 清 0 再 break，不能只 break 忘了清零。

---

## 五、消息扩散（Code05_NewsSpread1 / NewsSpread2）

**题意**：洛谷 P2002。`n` 个城市、`m` 条单向消息路径，求最少让几个城市发消息，才能让所有城市都收到。

**核心思想**：同一个 SCC 里信息互通，缩点后是 DAG。DAG 里入度为 0 的分量没有上游，必须自己发一次；其余分量都能从某个入度 0 的分量传过来。所以答案就是**缩点后入度为 0 的分量个数**。

**关键代码**：

```cpp
for (int i = 1; i <= m; i++) {
    int scc1 = belong[a[i]], scc2 = belong[b[i]];
    if (scc1 != scc2) indegree[scc2]++;
}
int ans = 0;
for (int i = 1; i <= sccCnt; i++) {
    if (indegree[i] == 0) ans++;
}
cout << ans << '\n';
```

**复杂度**：`O(n + m)`；`n ≤ 10^5`、`m ≤ 5×10^5`。原 java 这里只留了迭代版 `tarjan2`，注释也写了「链状图递归会爆栈」，C++ 里递归版同样危险（10 万层），所以统一走迭代。

**易错点**：

- `n = 10^5` 时递归深度可能到 10 万，java 直接 `StackOverflowError`，C++ 也会爆栈，必须用迭代 `tarjan2`。
- 缩点统计时先判 `scc1 != scc2`，自环不能让入度变 1。

---

## 六、校园网络（Code06_NetworkOfSchools1 / NetworkOfSchools2）

**题意**：洛谷 P2812。输入按点给邻接表（每行若干出点，以 0 结尾）。两问：① 至少选几个学校放软件，能让所有学校都拿到；② 至少加几条边，能让全图强连通。

**核心思想**：① = 入度 0 的分量数。② = `max(入零数, 出零数)`，把出零连到入零逐个接上即可。特判：图本来就一个分量时答案是 `1` 和 `0`。

**关键代码**：

```cpp
if (sccCnt == 1) {
    cout << "1" << '\n';
    cout << "0" << '\n';
} else {
    for (int i = 1; i <= m; i++) {
        int scc1 = belong[a[i]], scc2 = belong[b[i]];
        if (scc1 != scc2) { outdegree[scc1]++; indegree[scc2]++; }
    }
    int outZero = 0, inZero = 0;
    for (int i = 1; i <= sccCnt; i++) {
        if (outdegree[i] == 0) outZero++;
        if (indegree[i] == 0) inZero++;
    }
    cout << inZero << '\n';
    cout << max(outZero, inZero) << '\n';
}
```

**复杂度**：`O(n + m)`；`n ≤ 10^4`、`m ≤ 5×10^4`。

**易错点**：

- 输入是「按点读，直到 0」，要用 `cin >> x; while (x != 0) {...; cin >> x;}`，别按 `m` 读。
- 唯一分量的特判不能漏：不特判的话 `inZero = outZero = 1`，第二问会错答 1（正解 0）。

---

## 七、间谍网络（Code07_Spy1 / Spy2）

**题意**：洛谷 P1262。`n` 个间谍，能贿赂的给价格，`m` 条单向「A 掌握 B 的证据」。问能否控制所有人：不能则输出 `NO` 和编号最小的失控者；能则输出 `YES` 和最小花费。

**核心思想**：只从**能贿赂的点**出发做 tarjan（不能买的点不可能当扩散源头）。结束后若存在 `belong[i] == 0`，说明这个点从未被任何可买点波及，按编号升序找第一个就是答案。否则每个分量记 `minVal`，缩点后入度为 0 的分量没人能传进来，必须买，求和。

**关键代码**：

```cpp
for (int i = 1; i <= n; i++) {
    if (cost[i] != INF && dfn[i] == 0) tarjan(i);
}
bool check = true;
int ans = 0;
for (int i = 1; i <= n; i++) {
    if (belong[i] == 0) { check = false; ans = i; break; }
}
if (!check) {
    cout << "NO" << '\n' << ans << '\n';
} else {
    for (int i = 1; i <= m; i++) {
        int scc1 = belong[a[i]], scc2 = belong[b[i]];
        if (scc1 != scc2) indegree[scc2]++;
    }
    for (int i = 1; i <= sccCnt; i++) {
        if (indegree[i] == 0) ans += minVal[i];
    }
    cout << "YES" << '\n' << ans << '\n';
}
```

**复杂度**：`O(n + m)`；`n ≤ 3000`、`m ≤ 8000`。

**易错点**：

- `INF` 取 `10^9 + 1` 而不是 `INT_MAX`，因为后面要做 `min` 和加和。
- 不能从所有点起 tarjan：从不可贿赂的点起，会把「够不到源头」的分量也算成已控制，`NO` 就判不出来了。
- 输出 `NO` 时立刻 return 0，别继续算花费。

---

## 八、检查站（Code08_Checkposts1 / Checkposts2）

**题意**：CF 427C。`n` 个点各有花费，`m` 条有向边。每个 SCC 至少要选一个点建检查站（保证任意点都能到本分量的站），求最小总花费、以及取到最小花费的方案数（模 `10^9+7`）。

**核心思想**：分量之间互不影响。每个分量独立取最小点权 `minVal`，方案数是「等于最小值的点数」`minCnt`。总和相加、方案数相乘。

**关键代码**：

```cpp
// tarjan 收分量时顺便更新
if (cost[pop] < minVal[sccCnt]) {
    minVal[sccCnt] = cost[pop];
    minCnt[sccCnt] = 1;
} else if (cost[pop] == minVal[sccCnt]) {
    minCnt[sccCnt]++;
}
...
long long ans1 = 0, ans2 = 1;
for (int i = 1; i <= sccCnt; i++) {
    ans1 += minVal[i];
    ans2 = (ans2 * minCnt[i]) % MOD;
}
cout << ans1 << ' ' << ans2 << '\n';
```

**复杂度**：`O(n + m)`；`n ≤ 10^5`、`m ≤ 3×10^5`。

**易错点**：

- `ans1` 用 `long long`：`n` 个点、点权 `10^9`，int 会溢出。
- 乘法每步取模，别攒到最后。
- `minCnt` 在「严格小于」时重置为 1，等于是加一，别写成 `minCnt[sccCnt] = 1` 覆盖掉。

---

## 九、任意两点都有路（Code09_HasPath1 / HasPath2）

**题意**：洛谷 P10944。多组数据。若任意两点 `u, v` 满足「`u` 能到 `v`」或「`v` 能到 `u`」，称这对点有路。判断整张图任意两点是否都有路。

**核心思想**：缩点后是 DAG，要求 DAG 上**层层只有一个点**——即拓扑序唯一。队列里同一时刻存在两个点，它们互不可达，直接 `No`。

**关键代码**：

```cpp
static void condense() {
    cntg = 0;
    for (int i = 1; i <= sccCnt; i++) head[i] = 0;
    for (int i = 1; i <= m; i++) {
        int scc1 = belong[a[i]], scc2 = belong[b[i]];
        if (scc1 != scc2) { indegree[scc2]++; addEdge(scc1, scc2); }
    }
}
static bool topo() {
    int l = 1, r = 0;
    for (int i = 1; i <= sccCnt; i++) if (indegree[i] == 0) que[++r] = i;
    while (l <= r) {
        if (r - l + 1 > 1) return false;   // 这一层有两个点，互不可达
        int u = que[l++];
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (--indegree[v] == 0) que[++r] = v;
        }
    }
    return true;
}
```

**复杂度**：`O(n + m)` 每组；`n ≤ 1000`、`m ≤ 6000`。

**易错点**：

- `condense()` 里 `cntg` 归零、`head[1..sccCnt]` 清空，但 `head` 只清到新点数，别越界也别漏清。
- 多组数据要重置 `cntg / cntd / sccCnt / top`，以及 `head / dfn / belong / indegree`；漏一个，答案就会串组。
- 「同一层点数 > 1 就 No」等价于拓扑序唯一，用 `r - l + 1` 判，别只看队列总长。

---

## 十、稳定婚姻（Code10_SafeMarriage1 / Marriage2）

**题意**：洛谷 P1407。`n` 对夫妻、`m` 对旧情。若第 `i` 对离婚后，`2n` 个人还能重新配成 `n` 对（每对都可由夫妻或旧情组成），这对婚姻就不安全。逐对输出 `Unsafe` / `Safe`。

**核心思想**：夫妻边连 `女 → 男`，旧情边连 `男 → 女`。一对夫妻不安全 ⇔ 这对夫妻的两个点在同一个 SCC（顺着丈夫去找旧情人、再顺着她的婚姻回去，绕成一圈就能换配偶）。名字用哈希表映射成点号。

**关键代码**：

```cpp
for (int i = 1; i <= n; i++) {
    cin >> girl >> boy;
    a[i] = ++cntn; b[i] = ++cntn;
    nameId[girl] = a[i]; nameId[boy] = b[i];
    addEdge(a[i], b[i]);              // 夫妻：女 → 男
}
cin >> m;
for (int i = 1; i <= m; i++) {
    cin >> girl >> boy;
    addEdge(nameId[boy], nameId[girl]);   // 旧情：男 → 女
}
for (int i = 1; i <= cntn; i++) if (dfn[i] == 0) tarjan(i);
for (int i = 1; i <= n; i++) {
    cout << (belong[a[i]] == belong[b[i]] ? "Unsafe" : "Safe") << '\n';
}
```

**复杂度**：`O(n + m)`；`n ≤ 4000`、`m ≤ 20000`，点数 `2n ≤ 8000`。

**易错点**：

- 边的方向是这题的灵魂：夫妻女→男、旧情男→女，方向反了就判反。
- 名字只含大小写字母、互不相同，`unordered_map<string,int>` 够用；别把 `a` 数组当成点号用。
- `MAXN = 10001` 要覆盖 `2n`（8000），`MAXM = 30001` 要覆盖 `n + m`（24000）。

---

## C++ 移植要点

1. **链式前向星**：原 java 用 `head/nxt/to` 数组，C++ 一一对应；全部 `inline static`，`addEdge(u, v)` 不返回、只管边号自增。
2. **`> > >` 与 `>>>`**：本集没有位运算，`>>>` 的坑不存在；但「无符号」的习惯要留着——点权相加、方案数相乘全用 `long long`。
3. **递归改迭代**：`tarjan2` 用 `(u, status, e)` 三元组栈。`status = -1 / 0 / 1` 分别对应「刚进点 / 儿子回来合并 `low[v]` / 儿子已访问合并 `dfn[v]`」，递归版 `for` 里的两个分支原样搬进状态机即可，逻辑没变。
4. **栈上不要放大数组**：`head/nxt/to/dfn/low/belong/sta` 全部是结构体里的 `inline static`（相当于全局区），`n = 10^5` 也稳。
5. **`HashMap<String,Integer>` → `unordered_map<string,int>`**：稳定婚姻用它把名字映射成 1..2n。
6. **输入输出**：`FastReader` / `StreamTokenizer + PrintWriter` → `ios::sync_with_stdio(false); cin.tie(nullptr);`，`P2002`、`CF427C` 这类 `10^5` 边的题必须加。
7. **多组数据重置**：只有 `Code09` 是多组，`main` 里每组把 `cntg/cntd/sccCnt/top` 归零并清 `head/dfn/belong/indegree`。
8. **每个文件都能单独编译**：`main` 包在 `#ifndef NO_MAIN` 里，方便以后拼 `tests.cpp`；提交时把 `struct` 名改成 `Main`。

## 正确性验证

没有官方样例落在手边，全部用**手算过的自造小数据**跑（不是官方样例），`-std=c++17 -Wall -O2` 编译 0 warning，运行结果与手算一致：

- `Code01/Code02`：6 点 8 边（`1↔3↔2` 环 + `4→5→6→4` 环 + `6→5` 重边）→ 两个分量 `{1,2,3}`、`{4,5,6}`；`Code01` 升序输出 `1 2 3` / `4 5 6`，`Code02` 输出大小 3 加弹出序 `6 5 4` / `2 3 1`。另测 `1 1` 自环 → `1` / `1`，两点单边 → 两个单点分量。
- `Code03`：`6 6`，`1→2→3→4→5→6` 再 `6-4` 双向 → 最大分量 `3` / `4 5 6`。
- `Code04`：`3 3`，`1↔2`、`2→3` → 出度 0 的唯一分量是 `{3}`，答案 `1`。
- `Code05`：`4 3`，`1→2`、`2↔3` → 入度 0 的分量 `{1}`、`{4}`，答案 `2`。
- `Code06`：`3` 行 `2 3 0 / 3 0 / 0` → 非强连通，`1` 和 `1`；`2 0 / 3 0 / 1 0` 成环 → 单分量特判 `1` 和 `0`。
- `Code07`：`3 1`、买 `1` 花 10、边 `1→2→3` → `YES 10`；同样买点、无边 → `NO 2`（点 2 最小失控）。
- `Code08`：`3` 个点权 `1 1 5`、边 `1↔2` → `6 2`（分量 `{1,2}` 取 1 有两种选法，`{3}` 取 5 一种）。
- `Code09`：两组：`1→2→3` 链 → `Yes`；`1→2`、`1→3`（缩点后同一层两点）→ `No`。
- `Code10`：夫妻 `A-B / C-D`，旧情 `C-B / A-D` 成环 → 两对都 `Unsafe`；只加 `A-D` 一条旧情不成环 → 两对都 `Safe`。

## 本集小结

- **Tarjan**：`dfn/low` + 栈，`dfn[u] == low[u]` 时弹栈收分量；回边更新条件里的 `belong[v] == 0` 是这份代码最容易被改错的一行。
- **缩点后的五种问法**：出零唯一 → 受欢迎的牛；入零个数 → 消息扩散；入零/出零取 max → 校园网络；入零分量最小权求和 → 间谍网络；每分量最小权求和 + 方案数相乘 → 检查站。
- **拓扑序唯一** → 任意两点都有路；**同分量判等** → 稳定婚姻。
- 递归深度到 `10^5` 必须换 `tarjan2` 的迭代写法，三元组栈的状态机照抄递归的两个分支就不会错。
- 十道题共用同一套 `head/nxt/to` + `dfn/low/belong/sta`，真正的差别只在「收完分量之后数什么」。