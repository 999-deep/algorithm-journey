# 061【必备】最小生成树

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 建图、拓扑、最小生成树、BFS/最短路，机试和蓝桥都考

第 061 集是图论里最"顺手"的一集：**最小生成树（MST）**。它不再需要拓扑序那种"前驱算完"的约束，只要会两件事——**排序边**和**判连通**——就能把整张图的答案凑出来。本集的骨架只有一条：

> 按边权从小到大扫，能连就连（并查集不连通就合并），直到连出 `n - 1` 条边。

Kruskal 就是这个骨架的直接实现；Prim 是它的"换视角"版本（从点出发，每次扩一条最便宜的边）；后面的水井、限长路径、繁忙都市，都是把问题**翻译成 MST**，或者**借用 MST 的单调性**。

题目标题取自 PPT 文件名 `算法讲解061【必备】最小生成树.pptx`。

本集五个 java 文件、七份 cpp（P3366 的 Prim 有动态/静态两个版本，水井有 LeetCode / 洛谷两个版本）：

- **Code01 Kruskal**：排序 + 并查集，最标准的最小生成树写法，不连通输出 `orz`。
- **Code02 Prim（动态 / 静态）**：动态版用邻接表 + `PriorityQueue`，静态版用链式前向星 + 手写"点堆"，用 `where[]` 实现"懒删除 + 原地改权值"。
- **Code03 水井**：加一个**虚拟水源节点 0**，把"打井"变成"连到 0 的边"，问题直接变成 MST。
- **Code04 限长路径**：**离线**把边和查询都按权值升序，扫一遍并查集回答所有查询。
- **Code05 繁忙的都市**：MST 的**瓶颈性质**——最大边权最小的那棵生成树就是 MST。

目录里 5 个 `.java` 全部有对应 `.cpp`，一 Java 一 CPP，类名（改成 `struct` 同名）、方法名、变量名、中文注释、题目链接全部保留。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| Kruskal 算法模版 | 洛谷 P3366 | [Code01_Kruskal.cpp](../cpp/class061/Code01_Kruskal.cpp) | **ACM 模式**；读 `n m` 与 `m` 行 `u v w`，输出 MST 权值和，不连通输出 `orz`；支持多组直到 EOF |
| Prim 算法模版（动态空间） | 洛谷 P3366 | [Code02_PrimDynamic.cpp](../cpp/class061/Code02_PrimDynamic.cpp) | **ACM 模式**；同上输入输出 |
| Prim 算法优化（静态空间） | 洛谷 P3366 | [Code02_PrimStatic.cpp](../cpp/class061/Code02_PrimStatic.cpp) | **ACM 模式**；链式前向星 + 手写堆，同上输入输出 |
| 水资源分配优化（水井） | LeetCode 1168（会员题） | [Code03_Water_Leetcode.cpp](../cpp/class061/Code03_Water_Leetcode.cpp) | 函数题 `minCostToSupplyWater(n, wells, pipes)`；本集没写本地 main，靠 tests.cpp 调用 |
| 水井 | 洛谷 P1550 | [Code03_Water_Luogu.cpp](../cpp/class061/Code03_Water_Luogu.cpp) | **ACM 模式**；读 `n`、`n` 个 `cost`、`n×n` 矩阵，输出最小花费 |
| 检查边长度限制的路径是否存在 | LeetCode 1697 | [Code04_CheckingExistenceOfEdgeLengthLimit.cpp](../cpp/class061/Code04_CheckingExistenceOfEdgeLengthLimit.cpp) | 函数题 `distanceLimitedPathsExist(n, edges, queries)`；本集没写本地 main，靠 tests.cpp 调用 |
| 繁忙的都市 | 洛谷 P2330 | [Code05_BusyCities.cpp](../cpp/class061/Code05_BusyCities.cpp) | **ACM 模式**；读 `n m` 与 `m` 行 `u v w`，输出 `n-1 最大边权`；支持多组直到 EOF |
| 本集对拍 / 边界测试 | — | [tests.cpp](../cpp/class061/tests.cpp) | 三实现交叉 + 子集暴力 + 最大数据边界，输出 `all pass` |

**模式说明**：洛谷三题（Code01、Code02 两个版本、Code05、Code03_Water_Luogu）保留完整 `main`，提交时把结构体名改成 `Main`。LeetCode 两题（Code03_Water_Leetcode、Code04）原 java 只有方法没有 `main`，cpp 保留同名结构体，提交时把结构体名改成 `Solution`。

**关于下文代码片段**：各节只引用 3~10 行的关键片段，完整代码见文件索引里对应的 `.cpp`（链接已指向 `../cpp/class061/` 下的真实文件）。

---

## 一、Kruskal 算法模版：`Code01_Kruskal`

### 题目描述

`n` 个点、`m` 条无向边（`1 ≤ n ≤ 5000`，`1 ≤ m ≤ 2×10^5`，**图可能不连通**），求最小生成树的权值和；图不连通时输出 `orz`。原作者的 IO 模板写成"多组数据读到 EOF"（洛谷本题实测只有一组输入，多组写法不影响单组结果）。

### 思路推导（保留原作者的顺序）

原作者先把复杂度写在注释最上面：`O(m * log m) + O(n + m)`，然后才是并查集。这意味着排序是主项，并查集近似线性。

**第一步：建并查集。** `father[i] = i`，`find` 带路径压缩（`father[i] = find(father[i])`），`merge(x, y)` 返回"这次合并是否真的发生了"：

```cpp
static bool merge(int x, int y) {
    int fx = find(x);
    int fy = find(y);
    if (fx != fy) {
        father[fx] = fy;
        return true;   // 两个集合本来不通，这条边被选中
    } else {
        return false;  // 已经连通，这条边会成环，跳过
    }
}
```

`merge` 的返回值就是 Kruskal 的判断条件：**返回 `true` 的边构成生成树**。

**第二步：边按权值升序。** 排序是贪心的全部合法性来源。为什么升序贪心对？因为"把边按权值从小到大考虑，只要它连接两个不同连通块就必须选"——若最优解不选这条边，可以用它替换掉最优解里某条更贵的边，答案不变差（cut property / 交换论证）。

```cpp
static bool cmp(const array<int, 3>& a, const array<int, 3>& b) {
    return a[2] < b[2];
}
sort(edges, edges + m, cmp);
```

**第三步：扫边，累加，数边。** `edgeCnt` 记录已选边数，`ans` 累加权值：

```cpp
for (int i = 0; i < m; i++) {
    if (merge(edges[i][0], edges[i][1])) {
        edgeCnt++;
        ans += edges[i][2];
    }
}
return edgeCnt == n - 1 ? to_string(ans) : string("orz");
```

`n` 个点的生成树恰好 `n - 1` 条边，所以 `edgeCnt == n - 1` 就是"连通"的判据；否则图不连通，输 `orz`。原作者的 `main` 就是这段核心过程，本集把它抽成了 `compute()` 方便 `tests.cpp` 调用，逻辑一字未改。

### 状态定义

| 符号 | 含义 |
| --- | --- |
| `father[i]` | 并查集父指针（路径压缩后是代表元） |
| `edges[i] = {u, v, w}` | 第 `i` 条边的两个端点与权值 |
| `edgeCnt` | 已被选进生成树的边数 |
| `ans` | 已选边权值和 |

### 转移

1. `build()`：`father[i] = i`。
2. `sort(edges, edges + m, cmp)`：按 `edges[i][2]` 升序。
3. 对每条边：`merge(u, v)` 为真则 `edgeCnt++, ans += w`。
4. `edgeCnt == n - 1` 输出 `ans`，否则输出 `orz`。

### 复杂度

时间 `O(m log m)`（排序主导，并查集 `O(m α(n))`）；空间 `O(n + m)`。

### 易错点

- 排序键是 `edges[i][2]`（权值），不是端点；写成 `a[0] < b[0]` 会得到一堆乱序。
- **必须用 `merge` 的返回值判断**，不能先 `find` 再无条件合并——否则重边、自环会把 `edgeCnt` 算多。
- 多组数据要重置 `father`（`build()`），漏了就串数据。
- 递归 `find` 在 `n = 5000` 没问题；`n` 上到 10 万时要注意递归深度。
- 本集 cpp 把 `union` 改名为 `merge`（`union` 是 C++ 关键字），另把 `edges` 从 `int[3]` 改成 `std::array<int,3>`（见「C++ 移植要点」）。

---

## 二、Prim 算法模版（动态空间）：`Code02_PrimDynamic`

### 题目描述

同 P3366：`n` 点 `m` 边，求 MST 权值和，不连通输出 `orz`。

### 思路推导（保留原作者的顺序）

Kruskal 从**边**出发，Prim 从**点**出发：维护一个"已进入生成树的点集"，每次挑一条**一个端点在集合内、另一个在集合外**的最便宜的边，把外面的点拉进来。原 java 用 `ArrayList<ArrayList<int[]>> graph` 存邻接表、`PriorityQueue<int[]>` 存候选边（`int[]` 是 `{到达点, 花费}`，比较器按花费）。

**第一步：从 1 号点出发。** 把 1 号点的所有出边塞进堆，`set[1] = true`，`nodeCnt = 1`。

**第二步：弹堆，惰性跳过。** 弹出的记录如果是"已经进过集合的点"就丢掉——这是 Prim 的**懒删除**：同一个点可能被多条边反复塞进堆，但只有第一次弹出时它才真正被加入。

```cpp
while (!heap.empty()) {
    auto [cost, next] = heap.top();
    heap.pop();
    if (!set[next]) {
        nodeCnt++;
        set[next] = true;
        ans += cost;
        for (const auto& e : graph[next]) {
            heap.push({e.second, e.first});
        }
    }
}
```

**第三步：判连通。** 弹空后 `nodeCnt == n` 说明所有点都进了树，否则图不连通。

### 状态定义

| 符号 | 含义 |
| --- | --- |
| `graph[u]` | `u` 的邻接表，元素是 `{v, w}` |
| `heap` | 小根堆，元素是 `{花费, 到达点}` |
| `set[v]` | `v` 是否已进入生成树 |
| `nodeCnt` / `ans` | 已入树点数 / 当前权值和 |

### 转移

1. 1 号点入集合，其所有邻居入堆。
2. 循环：弹堆顶 `(cost, v)`；若 `set[v]` 已真则跳过；否则 `set[v] = true, ans += cost, nodeCnt++`，把 `v` 的所有邻居入堆。
3. 堆空后 `nodeCnt == n` 输出 `ans`，否则 `orz`。

### 复杂度

时间 `O(m log m)`（每条边进出堆一次）；空间 `O(n + m)`。

### 易错点

- 忘记 `if (!set[next])` 会重复加点，答案偏大。
- 小根堆要按**花费**排，不是按点编号（原 java 的比较器就是 `a[1] - b[1]`）。
- 弹堆时 `ans += cost` 必须在"确认是新点"之后。
- 图不连通时 `nodeCnt < n`，别直接输出 `ans`。

---

## 三、Prim 算法优化（静态空间）：`Code02_PrimStatic`

### 题目描述

同 P3366。区别只在**空间实现**：不用 `ArrayList`，改成链式前向星 + 手写堆，把 Prim 做到 `O((n + m) log n)` 且没有动态分配。

### 思路推导（保留原作者的顺序）

原作者注释先摆出三块静态空间：

```cpp
// 建图用链式前向星
inline static int head[MAXN];
inline static int next[MAXM];
inline static int to[MAXM];
inline static int weight[MAXM];
// 手写堆，heap[i] = {节点, 到节点的花费}
inline static int heap[MAXN][2];
// where[v] = -1 从未进过堆；-2 已经弹出；i >= 0 在堆上的 i 位置
inline static int where[MAXN];
```

**`where` 是这个版本的全部精髓**：普通 Prim 是"懒删除"（一个点被反复塞进堆，弹出时再判重），这里反过来——**每个点最多在堆里出现一次**，当发现一条到 `v` 的更便宜的边时，直接改 `heap[where[v]][1]` 然后上浮。所以堆的大小永远不超过 `n`，而"是否已经在树里"用 `where[v] == -2` 表示。

**第一步：`addOrUpdateOrIgnore`。** 对边 `ei = (u -> v, w)`：

- `where[v] == -1`：`v` 从没进过堆 → 放在堆尾 `heap[heapSize++]`，`where[v]` 记位置，`heapInsert` 上浮。
- `where[v] >= 0`：`v` 已在堆上 → `heap[where[v]][1] = min(heap[where[v]][1], w)`，然后从该位置上浮。
- `where[v] == -2`：`v` 已经进树 → 忽略这条边。

**第二步：`pop()`。** 堆顶就是当前最便宜的跨界边：

```cpp
static void pop() {
    u = heap[0][0];
    w = heap[0][1];
    swaps(0, --heapSize);
    heapify(0);
    where[u] = -2;
    nodeCnt++;
}
```

`u`、`w` 做成类内静态变量，避免返回 `int[]`——这是"静态空间"的代价：拿全局变量代替返回值。

**第三步：从 1 号点起，重复"弹 + 扩"。** `where[1] = -2` 表示起点已在树里，然后把它所有邻居 `addOrUpdateOrIgnore`；之后每次 `pop` 出 `u`，累加 `w`，再扩 `u` 的邻居。

**第四步：`swaps` 要同步 `where`。** 堆元素搬家时，`where` 必须跟着改，否则"原地改权值"会改错位置：

```cpp
static void swaps(int i, int j) {
    int a = heap[i][0], b = heap[j][0];
    where[a] = j;
    where[b] = i;
    // 再交换 heap[i] 与 heap[j] 的元素
}
```

### 状态定义

| 符号 | 含义 |
| --- | --- |
| `head/next/to/weight` | 链式前向星（`cnt` 从 1 开始，`head[u] == 0` 表示无边） |
| `heap[i][0..1]` | 堆上第 `i` 项的 `{节点, 最小候选花费}` |
| `where[v]` | `-1` 未进堆 / `-2` 已弹出（在树里）/ `i` 在堆上第 `i` 位 |
| `heapSize` / `nodeCnt` | 堆大小 / 已入树点数 |
| `u`、`w` | 最近一次 `pop` 出的节点和花费（代替返回 `int[]`） |

### 转移

1. `build()`：`cnt = 1`，`head[] = 0`，`where[] = -1`，`heapSize = nodeCnt = 0`。
2. 起点 1：`where[1] = -2`，`nodeCnt = 1`，遍历 `head[1]` 链把邻居 `addOrUpdateOrIgnore`。
3. `while (!isEmpty()) { pop(); ans += w; 扩展 u 的邻居 }`。
4. `nodeCnt == n` 输出 `ans`，否则 `orz`。

### 复杂度

时间 `O((n + m) log n)`，空间 `O(n + m)`。因为堆里最多 `n` 个点、每条边只触发一次"更新或忽略"。

### 易错点

- `swaps` 里只换数组、忘了换 `where` → 后续"改权值"改到别的点上，答案随机偏大偏小。
- `heapInsert` 的入口是 `where[v]`（堆上的位置），不是 `v`。
- `pop()` 的顺序：先读堆顶到 `u/w`，再 `--heapSize` 并 `heapify`，最后才 `where[u] = -2`。
- `heap` 大小只开了 `MAXN`：因为每个点最多进堆一次，别按边数开（那是懒删除版才需要的）。
- 原方法名 `swap` 与 `std::swap` 同名，cpp 里改名 `swaps`，逻辑不变。
- `next` 这个成员名会遮蔽 `std::next`，但成员优先，编译无警告，为保留原变量名故意不改。

---

## 四、水资源分配优化（水井 · LeetCode 1168）：`Code03_Water_Leetcode`

### 题目描述

`n` 栋房子，每栋可以直接打井（花费 `wells[i-1]`），或在两栋房子之间铺管道（`pipes[j] = {house1, house2, cost}`，双向）。求让所有房子都有水的最小总花费。`1 ≤ n ≤ 10^4`，`wells.length == n`，`0 ≤ pipes.length ≤ 10^4`。

原作者在注释里特别说明：**本题现在是 LeetCode 会员题**，不想充会员可以去洛谷交 P1550（就是本集 `Code03_Water_Luogu`）。

### 思路推导（保留原作者的顺序）

这题的"翻译"只有一句话：**加一个虚拟节点 `0` 表示"水源"**。

- 在 `i` 号房打井 ⟺ 有一条边 `(0, i, wells[i-1])`。
- 在 `i`、`j` 之间铺管道 ⟺ 边 `(i, j, cost)`。
- "所有房子都有水" ⟺ 在加了 0 号点的图里，`0` 和每个房子都连通。

于是问题变成：**在这个 `n + 1` 个点的图上求最小生成树**。为什么是 MST 而不是最短路？因为"每栋房子有水"是**连通性**要求，选中的边只要能连通就够，不需要指定路径来源；而"最小总花费"正是 MST 的目标函数。选中的边数恰好 `n` 条（`n + 1` 个点的树）。

代码就是 Kruskal：

```cpp
static int minCostToSupplyWater(int n, const vector<int>& wells, const vector<vector<int>>& pipes) {
    build(n);
    for (int i = 0; i < n; i++, cnt++) {   // 打井边：0 -> i+1
        edges[cnt][0] = 0;
        edges[cnt][1] = i + 1;
        edges[cnt][2] = wells[i];
    }
    for (size_t i = 0; i < pipes.size(); i++, cnt++) {  // 管道边
        edges[cnt][0] = pipes[i][0];
        edges[cnt][1] = pipes[i][1];
        edges[cnt][2] = pipes[i][2];
    }
    sort(edges, edges + cnt, cmp);
    int ans = 0;
    for (int i = 0; i < cnt; i++) {
        if (merge(edges[i][0], edges[i][1])) ans += edges[i][2];
    }
    return ans;
}
```

注意 `wells` 是 **0 基**、房子是 **1 基**，所以第 `i` 栋（0 基）对应 `i + 1` 号点。

### 状态定义

| 符号 | 含义 |
| --- | --- |
| `edges[cnt] = {u, v, w}` | 打井边 `(0, i, wells[i-1])` + 全部管道边 |
| `father[i]` | 并查集，`0..n` 共 `n+1` 个点 |
| `ans` | MST 权值和 |

### 转移

1. `build(n)`：`cnt = 0`，`father[0..n] = 自身`。
2. 生成 `n` 条打井边 + `pipes` 条管道边。
3. 全体边按权值升序。
4. 依次 `merge`，成功的边累加进 `ans`，最后返回 `ans`。

### 复杂度

时间 `O((n + |pipes|) log(n + |pipes|))`，空间 `O(n + |pipes|)`。

### 易错点

- 虚拟节点编号选 `0`，房子用 `1..n`——如果房子也用 `0..n-1`，`father` 会撞车。
- 别忘了**打井边也要进边集**，只放管道边会漏掉"自己打井最便宜"的情况。
- `sort(edges, edges + cnt, cmp)` 的第二个参数是 `edges + cnt`，不是 `edges + MAXN`（否则把未初始化的 0 权边排进来）。
- 答案不需要判连通：加打井边后图必然连通。

---

## 五、水井（洛谷 P1550）：`Code03_Water_Luogu`

### 题目描述

`n` 块田（`1 ≤ n ≤ 300`），`cost[i]` 是在 `i` 号田打井的花费（`0 ≤ 花费 ≤ 10^5`），`mat[i][j]`（保证对称）是 `i`、`j` 连边的花费。某块田打了井，或与有水的田连通，就算有水。求所有田都有水的最小花费。

### 思路推导（保留原作者的顺序）

和 LeetCode 版**完全同一个模型**，原作者注释就写着"本题就是题目3，题意是一样的，来自洛谷的测试"。区别只在输入格式（这里是 `n×n` 矩阵，没有边表）和规模（`n ≤ 300`，边数 `n + n(n-1)/2 ≤ 45150`，所以 `MAXM = 100001` 绰绰有余）。

`compute()` 分四步：

1. **并查集初始化 `0..n`**（0 是虚拟水源）。
2. **打井边**：`(0, i, cost[i])`，`i = 1..n`。
3. **管道边**：只取 `i < j` 的上三角 `(i, j, mat[i][j])`，避免重复。
4. 排序 + Kruskal，累加 `ans`。

```cpp
for (int i = 1; i <= n; i++) {
    edges[++cnt][0] = 0;
    edges[cnt][1] = i;
    edges[cnt][2] = cost[i];
}
for (int i = 1; i <= n; i++)
    for (int j = i + 1; j <= n; j++) {
        edges[++cnt][0] = i;
        edges[cnt][1] = j;
        edges[cnt][2] = mat[i][j];
    }
sort(edges + 1, edges + cnt + 1, cmp);
```

注意这里的边下标从 **1** 开始（`++cnt` 预增），所以 `sort` 是 `edges + 1` 到 `edges + cnt + 1`。和 Code01 的 0 基写法不同，这是原作者两段代码各自的习惯，各自内部自洽，移植时没有统一。

输入用原作者手写的 `FastReader`（对应 java 的 `DataInputStream` + `read()`），本集完整保留。

### 状态定义

| 符号 | 含义 |
| --- | --- |
| `cost[i]` | `i` 号田打井花费 |
| `mat[i][j]` | `i`、`j` 连边花费（对称） |
| `edges[1..cnt]` | 打井边 + 上三角管道边 |
| `father[0..n]` | 并查集（0 = 虚拟水源） |
| `ans` | 最小总花费 |

### 转移

1. `father[i] = i`（`0..n`）。
2. 生成 `n` 条打井边 + `n(n-1)/2` 条管道边。
3. 按 `edges[i][2]` 升序排序。
4. 逐边 `merge`，成功则 `ans += w`，返回 `ans`。

### 复杂度

时间 `O(n^2 log n)`（边数 `O(n^2)`，排序主导）；空间 `O(n^2)`（矩阵 + 边表）。

### 易错点

- 只读上三角：`j` 从 `i + 1` 开始，否则每条管道算两遍，MST 里会被 `merge` 过滤掉（结果不会错，但边表翻倍）。
- 边下标 1 基时 `sort` 要配 `edges + 1`；混用 0 基会把 `edges[0]`（全 0）排到最前面，`merge(0,0)` 返回 false 所以结果仍然对，但属于"侥幸对"，不如写对。
- `n = 1` 时边集只有一条打井边，答案就是 `cost[1]`。
- **`FastReader` 的缓冲必须是 `char`**：原 java 的 `read()` 每次读 1 字节，若 C++ 用 `int buffer[]` 接 `fread`，`buffer[ptr++]` 会一次取走 4 字节，整数全部错乱（本集第一版就是这个 bug，样例输出 3、`n` 解析成几百万，已修）。

---

## 六、检查边长度限制的路径是否存在（LeetCode 1697）：`Code04_CheckingExistenceOfEdgeLengthLimit`

### 题目描述

`n` 个点的无向图，`edges[i] = {u, v, dis}`（两点间可能有多条边）；`queries[j] = {p, q, limit}`。对每个查询回答：是否存在一条从 `p` 到 `q` 的路径，使**每条边都严格小于 `limit`**。返回布尔数组，顺序与输入一致。`n ≤ 10^5`，边数与查询数都是 `10^5` 级别。

### 思路推导（保留原作者的顺序）

朴素做法是每个查询做一次"只走 `w < limit` 的边"的 DFS，`O(k·(n+m))` 会超时。关键观察是：

> 对固定的 `limit`，"只走 `< limit` 的边"能到达谁，完全由**这些边构成的并查集**决定；而 `limit` 增大时，并查集只会越并越大 —— 具备**单调性**。

于是把 `limit` 离线排序，从小到大把边加进去：

**第一步：边按权值升序、查询按 `limit` 升序。** 查询要记住原始下标，所以打包成 4 列 `{p, q, limit, 原下标}`。

**第二步：双指针扫。** `j` 指向下一条待加的边，`i` 指向当前查询：

```cpp
for (int i = 0, j = 0; i < k; i++) {
    for (; j < m && edges[j][2] < questions[i][2]; j++) {
        merge(edges[j][0], edges[j][1]);
    }
    ans[questions[i][3]] = isSameSet(questions[i][0], questions[i][1]);
}
```

`j` 只增不减，所以总代价是 `O(m α + k α)`。注意判断条件是 **`<`**（严格小于），不是 `<=`。

**第三步：为什么"同集合"就是答案？** 因为加进并查集的边恰好是"权值 `< limit`"的全部边，若 `p`、`q` 同集合，说明存在一条只由这些边组成的路径 —— 每条边都 `< limit`；反之若存在这样的路径，它的每条边都已被加入，两端必然同集合。**充要**，所以并查集查询等价于原问题。

原作者在 java 里用类内静态 `questions[MAXN][4]`，cpp 改成函数内 `vector<array<int,4>>`：一是避免多次调用时残留上一次的数据（LeetCode 会连续调用同一个方法很多次），二是 `vector` 排序更省心。排序和访问方式与原版一致。

### 状态定义

| 符号 | 含义 |
| --- | --- |
| `edges[i] = {u, v, w}` | 按 `w` 升序后的边 |
| `questions[i] = {p, q, limit, idx}` | 按 `limit` 升序后的查询（`idx` 是原下标） |
| `father[]` | 并查集，只合并 `w < 当前 limit` 的边 |
| `ans[idx]` | 第 `idx` 个查询的答案 |

### 转移

1. `edges` 按 `w` 升序；`questions` 按 `limit` 升序并记录原下标。
2. `build(n)`，双指针 `i`（查询）、`j`（边）清零。
3. 对每个查询：把所有 `edges[j][2] < questions[i][2]` 的边 `merge` 进来，然后 `ans[原下标] = isSameSet(p, q)`。
4. 返回 `ans`。

### 复杂度

时间 `O(m log m + k log k + (m + k) α(n))`；空间 `O(n + m + k)`。

### 易错点

- **严格小于**：`edges[j][2] < questions[i][2]`，写成 `<=` 会把"恰好等于 limit"的边也加进去，答案偏多 `true`。
- 查询必须带上原下标回填，否则返回顺序错。
- `queries` 里的 `p`、`q` 可能相同（`p == q`），此时路径长度为 0，答案恒为 `true`——并查集自然给出 `find(p) == find(p)`。
- 双指针是"不回头"的：外层按 `limit` 升序保证 `j` 单调，若 `limit` 乱序就会漏边。
- 原方法名 `union` 改名 `merge`。

---

## 七、繁忙的都市（洛谷 P2330）：`Code05_BusyCities`

### 题目描述

`n` 个路口、`m` 条双向道路（`1 ≤ n ≤ 300`，`1 ≤ m ≤ 8000`），图保证连通。每条路有一个"繁忙度"分值，越小越该改造。要在满足：

1. 改造的路能把所有路口直接或间接连通；
2. 在 1 的前提下改造的路尽量少；
3. 在 1、2 的前提下，改造的路中**分值最大的那条分值尽量小**；

的条件下，输出**改造的道路条数**和**其中最大分值**。

### 思路推导（保留原作者的顺序）

条件 1、2 直接锁定"生成树"：连通且边数最少 ⟺ `n - 1` 条边、无环。条件 3 是"最大边权最小"，这正是**最小瓶颈生成树**的定义。

关键定理（也是本集的收尾重点）：

> **最小生成树一定是最小瓶颈生成树。**

证明很轻：Kruskal 按权值升序加边，第一条让图"从 n 个连通块变成全连通"的边，其权值就是任何生成树都必须承受的瓶颈下界——比它小的边全加上也不够连通；而 MST 的最后一条边正好是这个值，所以 MST 的瓶颈达到了理论下界。

所以算法就是 Kruskal，然后取"最后一条被选中的边的权值"，也就是全部选中边的最大权：

```cpp
for (int i = 0; i < m; i++) {
    if (merge(edges[i][0], edges[i][1])) {
        edgeCnt++;
        ans = max(ans, edges[i][2]);
    }
    if (edgeCnt == n - 1) break;
}
return to_string(n - 1) + " " + to_string(ans);
```

因为边已升序，`ans` 其实等于"最后一次合并用的那条边的权值"；写成 `max` 更直观，也顺手防了排序不稳。注意输出是 `n - 1` 而不是 `edgeCnt`——两者相等，写 `n - 1` 更贴合题意（改造条数最少即 `n - 1`）。原 java 会把整个 `edges` 数组扫完，cpp 在集齐 `n - 1` 条边后提前 `break`，结果完全相同。

### 状态定义

| 符号 | 含义 |
| --- | --- |
| `edges[i] = {u, v, w}` | 按 `w` 升序后的道路 |
| `father[]` | 并查集（`1..n`） |
| `edgeCnt` | 已选边数，达到 `n - 1` 即完成 |
| `ans` | 已选边中的最大权（瓶颈） |

### 转移

1. `build()`：`father[1..n] = 自身`。
2. `sort(edges, edges + m, cmp)`。
3. 逐边 `merge`：成功则 `edgeCnt++`，`ans = max(ans, w)`；`edgeCnt == n - 1` 时 `break`。
4. 输出 `"n-1 ans"`。

### 复杂度

时间 `O(m log m)`，空间 `O(n + m)`。

### 易错点

- 输出是**两个数**：`n - 1` 和瓶颈值，中间空格，行末换行。
- `ans` 初值 0 是对的（分值非负）；若权值可能为负，初值要给 `INT_MIN`。
- `break` 条件放在"累加之后"，否则会漏掉最后一条边。
- 图保证连通，所以不用判 `orz`；但仍要保证 `build()` 在每组数据里都重置。

---

## C++ 移植要点

1. **类内静态成员改 `inline static`**：七个文件都有大量 `public static` 数组（`father/edges/head/next/to/weight/where/heap/cost/mat`）。Java 类内定义即全局唯一；C++17 用 `inline static` 才能在 `struct` 内定义且不产生多重定义符号——`tests.cpp` 里 include 七个 cpp 才不会链接冲突。`static const int MAXN/MAXM` 保持不变（编译期常量，`constexpr` 亦可）。
2. **`union` 一律改名 `merge`**：Code01/03/05 都有 `public static boolean union(int x, int y)`，`union` 是 C++ 关键字。返回值语义（合并成功返回 `true`）完全保留，注释里也标注了改名原因。
3. **`edges` 从 `int[3]` 改成 `std::array<int,3>`**：Java 的 `int[][]` 一行是对象引用，`Arrays.sort(edges, cmp)` 交换引用即可；C++ 里 `int edges[MAXM][3]` 的行类型是 `int[3]`，不可赋值，`std::sort` 直接编译失败（`invalid array assignment`）。改成 `std::array<int,3>` 后既可整体搬移，下标写法 `edges[i][0]` 也一字不改。**这是本集唯一一处不逐字对应的地方，必须改才能编译。**
4. **比较器**：Java 的 `(a, b) -> a[2] - b[2]` 改成静态 `cmp`（Code01/03/05）或 lambda（Code04 用 `vector` 那题），返回值是 `bool` 而不是 `int`。
5. **`PriorityQueue<int[]>` → `priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>>`**：堆元素从 `{节点, 花费}` 换成 `{花费, 节点}`（`pair` 默认按第一键比较，正好让小根堆按花费排），出堆时用结构化绑定 `auto [cost, next] = heap.top()`。
6. **手写堆原样保留**：Code02_PrimStatic 的 `heapInsert/heapify/pop/swaps/where` 一行逻辑都没动，只有 `swap` 因与 `std::swap` 同名改叫 `swaps`，以及原 java"交换两个 `int[]` 引用"改成"逐元素交换"（结果相同，注释已标注）。
7. **`Arrays.fill(arr, 0, n + 1, 0)` → `fill(begin, begin + n + 1, 0)`**：保持"只清有效区间"的语义，多组数据时不做全数组 `memset`。
8. **输入输出**：洛谷题的 `BufferedReader + StreamTokenizer` 统一换成关闭同步的 `cin`（`ios::sync_with_stdio(false); cin.tie(nullptr);`），多组数据用 `while (cin >> n >> m)` 对应 java 的 `while (in.hasNext())`；`out.println` 换成 `cout << ... << '\n'`。Code03_Water_Luogu 保留了原作者手写的 `FastReader`，但**缓冲类型必须是 `char`**，`readByte()` 要 `(int)(unsigned char)buffer[ptr++]` 才能得到 0~255，否则 `int` 缓冲会一次吞 4 字节导致全部解析错乱（本集第一版踩过这个坑，修复后样例 `9` 通过）。
9. **LeetCode 两题的函数签名**：`int minCostToSupplyWater(int n, const vector<int>& wells, const vector<vector<int>>& pipes)`、`vector<bool> distanceLimitedPathsExist(int n, vector<vector<int>>& edges, vector<vector<int>>& queries)`，提交时结构体名改成 `Solution`，`edges` 因为要原地排序所以保持非 `const` 引用。
10. **抽出 `compute()` 供对拍**：Code01/02_PrimStatic/05 的 `main` 里原本是"读入 + 核心逻辑 + 打印"三段，本集把核心逻辑抽成 `compute()`（返回 `string`，让 `orz` 判断也在里面），`main` 只负责读入与打印，`tests.cpp` 直接调 `compute()`。逻辑与原 `main` 完全一致，注释里已说明。
11. **未发现原版 Java 逻辑 bug**：七个文件都是逐行对应移植，唯一的行为差异是 Code01/Code05 的 `for` 只扫有效 `m` 条边（原 java 会扫完整个 `edges` 数组，但空位是 `(0,0,0)`，`union(0,0)` 恒为 `false`，结果不受影响）；这点在两处注释里都写明了。

## 正确性验证

`tests.cpp` 真编译、真运行（`g++ -std=c++17 -O2 -Wall`，0 error、0 warning），输出：

```
all pass
```

覆盖情况：

**Code01 / Code02_PrimDynamic / Code02_PrimStatic（P3366）**
- 400 组随机小图：`n ∈ [1,5]`，每对 `<u,v>` 以 60% 概率连边、权 `1..20`，边序打乱。与**子集枚举**暴力对拍：枚举所有 `n-1` 条边的组合，判连通后取最小权值和（组合过多、边数 > 20 的样本按"不适用"跳过）。
- 600 组随机图（`n ∈ [1,8]`，50% 概率连边、权 `1..100`），三个实现**互相交叉验证**（Kruskal vs PrimDynamic vs PrimStatic）。
- 极端小数据：`n = 1` 无边 → `0`；3 点只有 1 条边 → `orz`；重边 + 大量同权边（含 `1-2` 权 5 和 3 两条重边）→ 期望 `6`，三实现一致。
- 最大规模：`n = 5000, m = 200000` 的随机连通图，验证数组容量与性能，并交叉验证三实现答案一致。

**Code03_Water_Leetcode（LC1168）与 Code03_Water_Luogu（P1550）**
- P1550 300 组随机小规模：`n ∈ [1,5]`、`cost` 与 `mat` 取 `0..49`，与**子集枚举 MST**（含虚拟节点 0）暴力对拍。
- P1550 最大 `n = 300`（`n` 条打井边 + 44850 条上三角边），用一份**独立实现的通用 Prim**（0 基下标）交叉验证。
- LC1168 300 组随机小规模：`n ∈ [1,4]`、`wells` 取 `0..49`、随机 6 条管道，同样与子集枚举暴力对拍。
- LC1168 最大 `n = 10000`、`|pipes| = 10000`，用独立 Prim 交叉验证。
- 已手工跑通官方样例：P1550 → `9`；`n = 1` → `7`；`n = 2` → `8`；`n = 3` 全打井 10、管道 1 → `12`。

**Code04（LC1697）**
- 300 组随机小图：`n ∈ [1,6]`、`m ∈ [0,9]` 条边（权 `0..9`）、每组 `k ∈ [1,8]` 个查询（`limit` 取 `0..11`），与**每个查询独立 DFS** 的暴力对拍（只走 `w < limit` 的边），并断言确实跑满 300 组。
- 最大边界 `n = 100000` 的链（边 `(i, i+1)` 权 `i+1`，共 99999 条）+ 10 万个随机查询，期望值 `max(p,q) < limit` 用公式直接算出，与并查集结果一致（**这一项曾抓到本集测试 oracle 自己的错**：最初链边写成 `(i, i+1)` 却从 `i = 1` 起，节点越界，修正后通过）。
- 两点之间多条边：`{0,1,5}`、`{0,1,2}`、`{1,2,2}` 下"紧边 `limit=3`"、"松边 `limit=6`"、"自查询 `p == q`"三种情况的期望逐一验证。

**Code05（P2330）**
- 200 组随机小图：`n ∈ [2,6]`，先造一棵随机树保证连通，再加 4 条随机边，权 `1..30`；与**枚举全部生成树、取最小瓶颈**的暴力对拍（返回 `max` 边权最小的那棵），期望串为 `"n-1 瓶颈"`。
- 最大规模 `n = 300, m = 8000`（先造随机树，再随机补到 8000 条，权 `1..100000`）：用独立验证器（把边升序加、首次全连通时的边权即最小瓶颈）比对。
- 官方样例已跑：`4 5 / 1 2 1 / 1 3 2 / 2 3 2 / 2 4 3 / 3 4 3` → `3 3`。

## 本集小结

最小生成树这一集，值得记住的是**"问题的形状"**，而不是某一份代码：

- **Kruskal 的形状是"排边 + 判环"**：排序给出贪心顺序，并查集回答"这条边会不会成环"。`n - 1` 条边即连通，这是唯一需要的判据。
- **Prim 的形状是"扩点 + 取最便宜跨界边"**：动态版靠堆的懒删除，静态版靠 `where[]` 实现"一个点最多进堆一次 + 原地改权值"。两者答案一定相同——它们求的是同一个贪心的不同视角。
- **水井的形状是"虚拟源点"**：一旦"在某个地方建源"能写成"连到虚拟节点的边"，问题立刻退化成 MST。这个技巧在"发电站 / 仓库 / 补给点"类题目里反复出现。
- **限长路径的形状是"离线 + 单调性"**：`limit` 升序让并查集只增不减，`O(k·(n+m))` 直接降到 `O((m+k) α)`。凡是"查询带上一个阈值、阈值越大答案越松"的题，都可以想这条。
- **繁忙都市的形状是"瓶颈 = MST"**：MST 的最大边就是所有生成树里最大边的最小值。这条性质省掉了"最小瓶颈生成树"这个独立算法的存在必要。

一句话收尾：**MST 的三件套是排序、并查集、`n - 1`；难度不在算法，在把题面翻译成"连通"**。想清楚"哪些东西必须连在一起"，剩下的就是二十行模板。