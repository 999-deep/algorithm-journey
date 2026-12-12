# 191【必备】Tarjan：割边与边双连通分量

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集只有一件事：无向图上跑 Tarjan，用 `dfn` / `low` 找**割边**，再用「弹栈」把图切成一堆**边双连通分量**（EBCC）。割边是「删掉就断」的边，边双是「删掉任意一条边都不散」的极大点子集，缩点之后原图就成了一棵树，后面几题全在这棵树上做文章。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 割边模版题1 | 洛谷 U582665 | [Code01_CutEdge1.cpp](../cpp/class191/Code01_CutEdge1.cpp)（递归+迭代）<br>[Code01_CutEdge2.cpp](../cpp/class191/Code01_CutEdge2.cpp) | ACM：`n m` + `m` 条边；输出割边数 + 按编号升序的割边编号 |
| 关键连接 | LeetCode 1192 | [Code02_CutEdge1.cpp](../cpp/class191/Code02_CutEdge1.cpp)<br>[Code02_CutEdge2.cpp](../cpp/class191/Code02_CutEdge2.cpp) | 方法题：`criticalConnections`，点 0 基 |
| Critical Network Lines | 洛谷 P7687 [CEOI2005] | [Code03_CriticalNetworkLines1.cpp](../cpp/class191/Code03_CriticalNetworkLines1.cpp)<br>[Code03_CriticalNetworkLines2.cpp](../cpp/class191/Code03_CriticalNetworkLines2.cpp) | ACM：`n m k l` + A 点 + B 点 + `m` 条边 |
| Bertown roads | 洛谷 CF118E | [Code04_BertownRoads1.cpp](../cpp/class191/Code04_BertownRoads1.cpp)<br>[Code04_BertownRoads2.cpp](../cpp/class191/Code04_BertownRoads2.cpp) | ACM：`n m` + `m` 条边；无解输出 `0` |
| 边双连通分量模版 | 洛谷 P8436 | [Code05_EBCC1.cpp](../cpp/class191/Code05_EBCC1.cpp)<br>[Code05_EBCC2.cpp](../cpp/class191/Code05_EBCC2.cpp) | ACM：`n m` + `m` 条边；输出分量数 + 每个分量 |
| Network | HDU 2460 / POJ 3694 | [Code06_Network1.cpp](../cpp/class191/Code06_Network1.cpp)<br>[Code06_Network2.cpp](../cpp/class191/Code06_Network2.cpp) | ACM：多组，`0 0` 结束；`q` 次加边，每次输出当前割边数 |
| Redundant Paths G | 洛谷 P2860 [USACO06JAN] | [Code07_RedundantPaths1.cpp](../cpp/class191/Code07_RedundantPaths1.cpp)<br>[Code07_RedundantPaths2.cpp](../cpp/class191/Code07_RedundantPaths2.cpp) | ACM：`n m` + `m` 条边，输出最少加边数 |

> 每个题都有两份：`*1` 是原 java 的逐行转写（含递归版 + 迭代版两个 tarjan），`*2` 是原作者在 java 注释里贴的 C++ 版，这里按 C++17 恢复出来。两版答案一致，`*2` 更短。

---

## 一、割边模版（Code01_CutEdge1 / Code01_CutEdge2）

**题意**：洛谷 U582665。无向图，可能有重边、自环、多个连通区。输出割边总数，再按**边编号从小到大**输出每条割边。

**核心思想**：Tarjan 的 `dfn` 是访问时间戳，`low[u]` 是「从 u 出发，只走一条回边（不走来时的那条边），最多能回到多早的祖先」。对树边 `u → v`，如果 `low[v] > dfn[u]`，说明 v 那一侧根本没有边能回到 u 及以上，`u-v` 就是割边。

**关键代码**（递归版，`Code01_CutEdge1.cpp:68`）：

```cpp
static void tarjan1(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) { // 从哪条边来的要忽略
            continue;
        }
        int v = to[e];
        if (dfn[v] == 0) { // 树边
            tarjan1(v, e);
            low[u] = min(low[u], low[v]);
            if (low[v] > dfn[u]) {
                cutEdge[e >> 1] = true;
            }
        } else { // 回边或弃边
            low[u] = min(low[u], dfn[v]);
        }
    }
}
```

**为什么重边不会误判**：`(e ^ 1) == preEdge` 只跳过**来路那一条**，平行的另一条边仍然是「回边」，`low[v]` 会被拉到 `dfn[u]`，不等号不成立。自环同理（`v == u`，`low` 不降）。

**为什么 main 跑迭代版**：`n` 最大 `5 × 10^5`，一条链能把递归深度顶到 50 万，本地 Windows 1MB 栈直接爆。`tarjan2` 用手写栈存 `{u, preEdge, status, e}` 四元组，`status` 三态：

- `-1`：刚进函数，对应递归版第一行（打时间戳）；
- `0`：儿子 `v` 的 `tarjan(v, e)` 已经返回，对应 for 循环里 `dfn[v] == 0` 那个分支（回填 `low`、判割边）；
- `1`：遇到非树边，对应 `else` 分支。

**复杂度**：`O(n + m)`，每条边进出栈各一次。

**易错点**：

- 建边从 `cntg = 1` 开始、成对建，才有 `e ^ 1` 是反向边、`e >> 1` 是边号；从 0 开始就全乱。
- 判断割边用 `low[v] > dfn[u]`，不是 `>=`（`>=` 是割点，也是边双弹栈的条件，别混）。
- 自环会建出两条同向边，`e ^ 1` 指向自环的另一半，不影响正确性；但答案里不会出现自环，输出按边号过滤即可。
- 输出格式是「数量换行 + 编号空格结尾」，原题对行尾空格不敏感，照抄即可。

---

## 二、关键连接（Code02_CutEdge1 / Code02_CutEdge2）

**题意**：LeetCode 1192。`n` 个服务器、`connections` 条无向边（0 基），返回所有**关键连接**——删掉它网络就断开的边，也就是割边。

**核心思想**：和上一题一模一样，只是函数签名是 LeetCode 的：`vector<vector<int>> criticalConnections(int nodeCnt, vector<vector<int>>& connections)`。类里用 `a[]` / `b[]` 存**1 基**端点（建图方便），最后 `a[i] - 1`、`b[i] - 1` 还原成 0 基塞进答案。

**关键代码**（`Code02_CutEdge1.cpp`）：

```cpp
static void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) {
            continue;
        }
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan(v, e);
            low[u] = min(low[u], low[v]);
            // low[v] > dfn[u]：v 这一侧回不到 u 及以上，这条边是割边
            if (low[v] > dfn[u]) {
                cutEdge[e >> 1] = true;
            }
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}
```

**multi 调用**：LeetCode 会在同一个实例上跑多个用例，所以 `prepare()` 必须把 `head[1..n]`、`dfn`、`low`、`cutEdge[1..m]` 全清掉，`cntg = 1`、`cntd = 0`。

**复杂度**：`O(n + m)`，空间 `O(n + m)`。

**易错点**：

- `MAXN = 100001`、`MAXM = 100001` 是题给上限，建图数组要 `MAXM << 1`。
- 不在 `prepare()` 里清 `cutEdge` 的话，上一组用例的割边会漏进下一组。
- 返回的是**边**不是点，`e >> 1` 取的才是题目里的边号。
- 输入是 0 基，建图前统一 `+1`。

---

## 三、Critical Network Lines（Code03_CriticalNetworkLines1 / 2）

**题意**：洛谷 P7687。图里有 `k` 个 A 服务点、`l` 个 B 服务点。一条边「关键」是指：删掉它之后，某个连通块里**没有 A** 或者**没有 B**（也就是有节点再也用不到全部服务）。求所有关键边。

**核心思想**：只有割边才可能是关键边。对割边 `u → v`（`v` 是子树侧），用 `acnt[v]` / `bcnt[v]` 记录**子树里**的 A / B 数量：

- `acnt[v] == 0`：v 侧一个 A 都没有 → 关键；
- `acnt[v] == k`：v 侧包圆了所有 A，u 侧一个没有 → 关键；
- `bcnt` 同理。

**关键代码**（`Code03_CriticalNetworkLines1.cpp:87`）：

```cpp
if (low[v] > dfn[u]) {
    if (acnt[v] == 0 || acnt[v] == k || bcnt[v] == 0 || bcnt[v] == l) {
        cnta++;
        ans1[cnta] = v;   // 子在前
        ans2[cnta] = u;   // 父在后
    }
}
// 子树信息合并回父亲，注意一定在判完割边之后加
acnt[u] += acnt[v];
bcnt[u] += bcnt[v];
```

**顺序为什么不能反**：`acnt[v]` 必须是「v 子树单独的数字」，先把 `acnt[v]` 加进 `acnt[u]` 再判，读到的是合并后的值，条件全错。

**迭代版**：逻辑完全一样，只是把 `stack[MAXN][4]` 换成四个平行数组 `stau/stap/stas/stae`（`Code03_CriticalNetworkLines1.cpp` 里两个版本都留着，main 跑迭代版）。

**复杂度**：`O(n + m)`。

**易错点**：

- `ans1/ans2` 存的是**无向边两端**，题目允许任意顺序、任意方向输出。
- `acnt` 的初值在 `main` 里按服务点下标置 1，别忘了 `n` 个点都要先清零。
- `k` 或 `l` 可能等于 1，这时 `acnt[v] == 0` 和 `acnt[v] == k` 会同时成立，不影响判断。
- 本题 `m` 到 `10^6`，`nxt/to` 要开 `MAXM << 1`。

---

## 四、Bertown roads（Code04_BertownRoads1 / Code04_BertownRoads2）

**题意**：Codeforces 118E。给连通无向图，给每条边定一个方向，使整张图**强连通**；做不到输出 `0`。

**核心思想**：结论——**有割边就一定做不到，没有割边一定做得到**。做法：树上往下走（树边）定成父→子，回边定成深→浅。这样每个点都能顺着树边往下、再顺着回边回到祖先，整个图强连通。

**关键代码**（`Code04_BertownRoads1.cpp:57`）：

```cpp
// 树边：dfn[v] == 0，定成 u -> v
// 回边：dfn[v] < dfn[u]，定成 u -> v（由深指向浅）
// 弃边（dfn[v] > dfn[u]）不处理，它的方向由对面的回边决定
if (dfn[v] == 0 || dfn[v] < dfn[u]) {
    cnta++;
    ans1[cnta] = u;
    ans2[cnta] = v;
}
if (dfn[v] == 0) {
    tarjan(v, e);
    low[u] = min(low[u], low[v]);
    if (low[v] > dfn[u]) {
        check = false; // 割边，定向后不可能强连通
    }
} else {
    low[u] = min(low[u], dfn[v]);
}
```

**为什么「弃边」不用管**：无向边只能定一个方向。同一条边从 u 看是回边（深→浅），从 v 看就是弃边（浅→深），必须跳过，否则同一条边被定两次、方向矛盾。

**复杂度**：`O(n + m)`。

**易错点**：

- `check` 只要被置一次 `false` 就输出 `0`，`main` 里要判在打印之前。
- 输出行数必须恰好 `m`，每条边一次；漏掉或重复都会被判错。
- 判断顺序：先记方向再递归？不行——树边必须 `dfn[v] == 0` 时印，回边必须 `dfn[v] < dfn[u]` 时印，两个条件合在一个 `if` 里，但 `tarjan(v, e)` 只能对树边调。
- 多组/单组都行，本题单组，但 `prepare` 式的清零习惯要保留。

---

## 五、边双连通分量模版（Code05_EBCC1 / Code05_EBCC2）

**题意**：洛谷 P8436。把无向图切成若干个极大边双连通分量，输出分量数 + 每个分量的点。

**核心思想**：Tarjan 时用一个栈 `sta` 存点。`dfn[u] == low[u]` 时，u 是它所在边双的「最高点」，**弹栈直到弹出 u**，弹出的这些点就是同一个边双。

**关键代码**（`Code05_EBCC1.cpp:88`）：

```cpp
// u 的所有边都处理完了，此时 dfn[u] == low[u] 就弹出一个边双连通分量
if (dfn[u] == low[u]) {
    ebccCnt++;
    ebccSiz[ebccCnt] = 0;
    ebccl[ebccCnt] = idx + 1;
    int pop;
    do {
        pop = sta[top--];
        ebccSiz[ebccCnt]++;
        ebccArr[++idx] = pop;
    } while (pop != u);
    ebccr[ebccCnt] = idx;
}
```

**存储方式**：所有分量的点按弹出顺序挤在一个 `ebccArr[]` 里，第 `i` 个分量占 `ebccArr[ebccl[i] .. ebccr[i]]`，`ebccSiz[i]` 是大小。这样输出时不用来回搬数组。

**迭代版的关键差异**：递归版弹栈在函数末尾；迭代版没有「函数末尾」，要放在 `e == 0`（边全处理完）那个分支里——顺序反了就变成「边还没走完就弹栈」。

**复杂度**：`O(n + m)`。

**易错点**：

- `dfn[u] == low[u]` 的 `==` 不是 `>=`；写错会把边双切碎。
- 弹栈必须 `do-while`，先弹再判，否则 `u` 自己弹不出来。
- 迭代版 `ebccl/ebccr` 的 `idx` 是全局累加的，别在每个分量里重置。
- 本题 `n` 到 `5 × 10^5`，`sta`、`dfn`、`low` 都要全局/静态，不能放栈上。

---

## 六、Network（Code06_Network1 / Code06_Network2）

**题意**：HDU 2460 / POJ 3694。连通图，`q` 次加边，每次加完输出**当前**割边数量。多组数据，`0 0` 结束。

**核心思想**：三步走。

1. Tarjan 求边双，`belong[i]` 是点 i 的分量号；
2. 按分量重建图 → 得到一棵树（原图的割边就是树边）；
3. 每次加边 `x-y`，树上 x 到 y 的路径会变成一个边双，路径上每条树边都不再是割边。用**并查集 + 往上爬**：深的那个点并到父亲，`ebccCnt--`，每个点只会被消灭一次。

**关键代码**（`Code06_Network1.cpp:127`）：

```cpp
static void Union(int x, int y) {   // java 里叫 union，C++ 是关键字
    x = find(x);
    y = find(y);
    if (x != y) {
        if (dep[x] < dep[y]) {
            fa[y] = x;
        } else {
            fa[x] = y;
        }
    }
}

static void link(int x, int y) {
    x = find(belong[x]);
    y = find(belong[y]);
    while (x != y) {
        if (dep[x] >= dep[y]) {
            Union(x, up[x]);
            x = find(x);
        } else {
            Union(y, up[y]);
            y = find(y);
        }
        ebccCnt--;
    }
}
```

**输出**：缩点树有 `ebccCnt` 个点，树边 = `ebccCnt - 1`，也就是当前割边数。每组数据先打 `Case k:`，答案之间换行，**最后空一行**。

**复杂度**：建图 + Tarjan `O(n + m)`；每次加边均摊 `O(α(n))`，总 `O((n + m) α(n))`。

**易错点**：

- `union` 是 C++ 关键字，必须改名（原作者 C++ 版就叫 `Union`）。
- `dep[x] >= dep[y]` 用 `>=`，让深度大的先爬；两版都写过 `>`，等深时会多绕一圈但不会错。
- `dfs(1, 0)` 之前 `dep[0] = 0`，根深度是 1，`link` 里比较深度才不会越界。
- `condense()` 必须把 `cntg` 从 0 重开、清 `head[1..ebccCnt]`，否则旧边串进新图。
- 多组数据每组都要 `prepare()`，`t` 是 case 计数器。

---

## 七、Redundant Paths G（Code07_RedundantPaths1 / Code07_RedundantPaths2）

**题意**：洛谷 P2860。至少加几条边，能让图上任意两点之间都有两条**边不相交**的路径（即整张图变成一个边双）。

**核心思想**：Tarjan 缩点成树 → 统计树上的**叶子**（度为 1 的分量）个数 `leaf` → 答案是 `(leaf + 1) / 2`。这是经典结论：每次加边最多消灭两个叶子，`leaf` 个叶子至少要 `ceil(leaf / 2)` 条。

**关键代码**（`Code07_RedundantPaths1.cpp:75`）：

```cpp
static int getLeaf() {
    for (int i = 1; i <= m; i++) {
        int ebcc1 = belong[a[i]];
        int ebcc2 = belong[b[i]];
        if (ebcc1 != ebcc2) {
            degree[ebcc1]++;
            degree[ebcc2]++;
        }
    }
    int ans = 0;
    for (int i = 1; i <= ebccCnt; i++) {
        if (degree[i] == 1) {
            ans++;
        }
    }
    return ans;
}
// main 里：cout << (C::getLeaf() + 1) / 2 << '\n';
```

**为什么 `+1)/2` 不是 `leaf/2`**：`leaf` 是奇数时最后一个叶子没有搭档，得单独加一条。

**复杂度**：`O(n + m)`；`n ≤ 5000`，递归安全，两版都用递归 tarjan。

**易错点**：

- 原图本身就是一个边双时 `leaf == 0`，`(0 + 1) / 2 = 0`，正确。
- 度按**分量**统计，不是按点；重边会让同一条树边被数两次度，但本题数据保证没重边，换题要小心。
- 只有一条边（`n = 2`）时 `leaf = 2`，答案是 1，合理。

---

## C++ 移植要点

1. **大数组一律 `inline static`**：`public static int[] head = new int[MAXN]` → `inline static int head[MAXN];`（C++17 的 inline 变量，类内定义、不用类外再写一遍）。`MAXN = 5e5` 的数组放栈上必炸，全放静态区。
2. **成对建边**：`cntg` 从 1 开始，`2i-1` 与 `2i` 互为反向边 → `e ^ 1` 是反向边、`e >> 1` 是边号。这三处一改，所有代码都得跟着改。
3. **`e ^ 1` 忽略来路的写法**：只跳 `(e ^ 1) == preEdge` 这一条，**不要**写成「跳过所有连回父亲的边」，否则重边被当成割边。
4. **递归 vs 迭代**：`n = 5e5` 的三题（Code01、Code03、Code05）保留递归版 `tarjan1` 只作对照，`main` 跑迭代版 `tarjan2`；`n = 1e5` 的 Code02/04/06 和 `n = 5000` 的 Code07 用递归。改迭代时别硬套模板，先照 `status` 三态一对一翻译。
5. **`union` 是关键字**：Code06 的 `union` 方法改 `Union`，其余命名一律保留原作者写法。
6. **LeetCode 签名**：Code02 的返回类型是 `vector<vector<int>>`，`connections` 是 `vector<vector<int>>&`，类里静态数组照旧，只在入口处转 1 基。
7. **输入输出**：原 java 的 `StreamTokenizer` / 手写 `FastReader` → `ios::sync_with_stdio(false); cin.tie(nullptr);`。P7687 边数 `10^6`，这个开关不能漏。
8. **多组数据清空**：`prepare()` 只清 `1..n` 段（`head/dfn/low` 等），别整个 `memset` 大数组，`5e5` 全清也够慢的。
9. **`>>>` 本节没用上**：边号 `e >> 1` 的下标恒非负，`>>` 与 `>>>` 等价，不用无符号化。

## 正确性验证

对拍脚本 `toolchain/tmp/check191.py`（Python，`seed = 20261211`），标准答案全部**独立暴力实现**：割边 = 逐条删边判连通性；边双 = 删掉所有割边后取连通块；Code04 校验输出的边多重集与原图一致 + Floyd 验证强连通；Code03 按「删边后是否有连通块缺 A 或 B」判关键边；Code06 每次加边后重新暴力数割边；Code07 按割边树的叶子数。

| 题目 | 轮数 | 结论 |
| --- | --- | --- |
| Code01（两版） | 60 组随机小图 | 割边集合完全一致 |
| Code02（两版） | 60 组 0 基随机图 | 端点对完全一致 |
| Code03（两版） | 40 组 | 关键边集合一致 |
| Code04（两版） | 40 组 | 无解判对；有解时边集恰好覆盖 + 强连通 |
| Code05（两版） | 40 组 | 分量划分一致，且每点恰好出现一次 |
| Code06（两版） | 25 组多查询 | 每次加边后的割边数一致 |
| Code07（两版） | 40 组 | 叶子数换算答案一致 |

`FAILS: 0`。另外手跑了题面样例：

- **Code01**：两三角形（1-2-3、4-5-6）用第 7 条边连起来 → `1` / `7 `；4 点链 1-2-3-4 → `3` / `1 2 3 `。
- **Code02**：`[[0,1],[1,2],[2,0],[1,3]]` → 只输出 `1 3`，与官方样例一致。
- **Code03**：链 1-2-3-4、A={1}、B={4} → `3` / `4 3`、`3 2`、`2 1`。
- **Code04**：CF118E 样例（4 点 5 边）→ 5 条有向边，强连通；树（1-2-3）→ `0`。
- **Code05**：两三角形 + 桥 → `2`，分量 `{4,5,6}`、`{1,2,3}`。
- **Code06**：POJ 3694 样例 → `Case 1:` / `1` / `0` / 空行。
- **Code07**：两三角形 + 桥 → `1`。

## 本集小结

- **割边**：`dfn` / `low` 一套搞定，判据 `low[v] > dfn[u]`；`(e ^ 1) == preEdge` 只跳来路，重边自环都不怕。
- **边双**：`dfn[u] == low[u]` 时弹栈到 u，栈里就是同一个分量；缩点后图变成一棵树。
- **树上问题**：Code04 定向、Code06 加边缩路径、Code07 数叶子加边，全是在这棵树上做文章，一次 Tarjan 换三种结论。
- **工程细节**：`5e5` 级的递归必须改迭代，迭代版就用 `status` 三态一一对应；`union` 这类关键字改名；静态数组 `inline static` 放静态区。14 个文件全部 `-Wall -O2` 编译 0 warning。