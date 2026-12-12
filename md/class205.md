# 205【挺难】K-D树

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集是「K-D 树专题」：一棵二叉树，每个节点存一个 k 维点，每层轮流拿一个维度 `mid = (l+r)/2` 把点集切成两半，顺便维护子树的包围盒（每维的 min/max）。查询时用包围盒算出「这棵子树最可能贡献的答案」，比不过当前最优就整棵剪掉——本质是「带几何估计的二分搜索树」。

难点不在建树，而在**动态**：插点会让树失衡，所以本集给了两套解法，每套都有 java 版和课程自带的 C++ 版：

- **替罪羊重建**（Code01/02/03/06/07 的主解法、Code04/05 的 1、2 号文件）：记 `ALPHA = 0.7`，某个子树太偏就把整棵拍平成数组重建。
- **二进制分组**（Code04/05 的 3、4 号文件）：维护 `root[19]`，第 p 组恰好装 2^p 个点，新来一个点就像二进制进位一样合并。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 平面最近点对 | 洛谷 P1429 | [Code01_ClosestPair1.cpp](../cpp/class205/Code01_ClosestPair1.cpp) / [2](../cpp/class205/Code01_ClosestPair2.cpp) | `n` / n 行 `x y` → 最近距离（4 位小数） |
| 查询第 k 远 | 洛谷 P2093 | [Code02_QueryKthFarthest1.cpp](../cpp/class205/Code02_QueryKthFarthest1.cpp) / [2](../cpp/class205/Code02_QueryKthFarthest2.cpp) | `n` / n 个点 / `m` / m 行 `qx qy qk` → 点编号 |
| 巧克力王国 | 洛谷 P4475 | [Code03_ChocolateKingdom1.cpp](../cpp/class205/Code03_ChocolateKingdom1.cpp) / [2](../cpp/class205/Code03_ChocolateKingdom2.cpp) | `n m` / n 行 `x y v` / m 行 `a b c` → 点权和 |
| 简单的题 | 洛谷 P4148 | [Code04_SimpleProblem1.cpp](../cpp/class205/Code04_SimpleProblem1.cpp) / [2](../cpp/class205/Code04_SimpleProblem2.cpp) / [3](../cpp/class205/Code04_SimpleProblem3.cpp) / [4](../cpp/class205/Code04_SimpleProblem4.cpp) | `n` 起，`1 x y v`、`2 x1 y1 x2 y2`、`3` 结束，全部异或 lastAns |
| k 维懒更新 | 洛谷 P14312 | [Code05_KdtLazyTag1.cpp](../cpp/class205/Code05_KdtLazyTag1.cpp) / [2](../cpp/class205/Code05_KdtLazyTag2.cpp) / [3](../cpp/class205/Code05_KdtLazyTag3.cpp) / [4](../cpp/class205/Code05_KdtLazyTag4.cpp) | `k m`，`1 qx qv`、`2 qx qy qv`、`3 qx qy`，全部异或 lastAns |
| 天使玩偶 | 洛谷 P4169 | [Code06_AngelDoll1.cpp](../cpp/class205/Code06_AngelDoll1.cpp) / [2](../cpp/class205/Code06_AngelDoll2.cpp) | `n m` / n 个点 / m 行 `op x y` → 曼哈顿最近距离 |
| 三维偏序 | 洛谷 P3810 | [Code07_3DPartialOrder1.cpp](../cpp/class205/Code07_3DPartialOrder1.cpp) / [2](../cpp/class205/Code07_3DPartialOrder2.cpp) | `n k` / n 行 `a b c` → n 行，个数为 0..n-1 的点各有几个 |

编号规律：`*1` / `*3` 是照 java 逻辑转的（手写 `partition` + `randSelect`），`*2` / `*4` 是课程注释里的 C++ 逻辑（`std::nth_element`），两组算法完全相同，只有「取第 mid 小」那一步不同。Code04、Code05 的 1、2 是替罪羊，3、4 是二进制分组。

`randSelect`（讲解 024 的随机选择算法）是关键零件：三路划分，等于基准的点全部聚到中间，返回区间 `[first, last]`；`i` 落在中间就直接命中，落在左边就缩小右端点，落在右边就缩小左端点。期望 O(n)，比直接 `sort` 的 O(n log n) 省一个 log。

## 一、平面最近点对（Code01_ClosestPair1 / 2）

**题意**：洛谷 P1429。`n` 个点，输出最近两点的欧氏距离，保留四位小数。`2 ≤ n ≤ 2×10^5`。

**核心思想**：正解是计算几何的分治，这里用 K-D 树练手。建树时交替用 x、y 维切（也可以按方差选维度，`variance` 就是算两个维度的方差、挑大的那个）。查询每个点时，用「点到子树包围盒的距离平方」做下界估计：

```cpp
static long long guess(int qi, int i) {
    if (i == 0) return INF;
    long long qx = x[qi], qy = y[qi];
    long long dx = qx < xmin[i] ? (xmin[i] - qx) : (qx > xmax[i] ? (qx - xmax[i]) : 0);
    long long dy = qy < ymin[i] ? (ymin[i] - qy) : (qy > ymax[i] ? (qy - ymax[i]) : 0);
    return dx * dx + dy * dy;   // 点落在盒子里就是 0
}
```

`updateAns` 先走估计值小的那一侧（更可能有最近点），两侧都只在 `gl < ans` 时才递归——`ans` 一旦变成 0 就可以整个退出，所以 `main` 里加了 `if (ans == 0) break`。另一个坑是 `qi != i`：不能拿自己和自己算距离。

**复杂度**：建树 O(n log n)；每个点查询期望 O(log n)，最坏 O(n)，总期望 O(n log n)。空间 O(n)。

**易错点**：
- `ans` 存的是**距离平方**，最后才 `sqrt`，用 `long long`；坐标 1e9 时平方和到 2×10^18，`int` 直接爆。
- 空节点 `0` 的包围盒要设成 `xmin[0]=ymin[0]=INF`、`xmax[0]=ymax[0]=-INF`，否则 `maintain` 会把 min/max 算歪。
- 初始化 `ans = dist(1, 2)`，别用 INF 起手后再忘了检查 n ≥ 2。

## 二、查询第 k 远（Code02_QueryKthFarthest1 / 2）

**题意**：洛谷 P2093。`n` 个点带编号 1~n，`m` 条查询 `qx qy qk`，输出距离 `(qx,qy)` 第 `qk` 远的点编号。**距离相同则编号小的更远**。`1 ≤ qk ≤ 20`，`n ≤ 10^5`，`m ≤ 10^4`。

**核心思想**：堆 + 最大距离估计。维护一个大小为 `qk` 的小根堆，堆顶是「当前第 qk 远」，比它更近的点就该被淘汰。比较器要把题目的「编号小的更远」写进去：

```cpp
struct HeapNode { long long d; int id; };
struct HeapCmp {
    bool operator()(const HeapNode& a, const HeapNode& b) const {
        if (a.d != b.d) return a.d > b.d;  // 距离小的先被淘汰
        return a.id < b.id;                // 距离一样，编号大的先被淘汰
    }
};
```

估计函数换成「点到包围盒的**最大**距离」（最远角落）：

```cpp
long long dx = max(abs(qx - xmin[i]), abs(qx - xmax[i]));
long long dy = max(abs(qy - ymin[i]), abs(qy - ymax[i]));
return dx * dx + dy * dy;
```

**复杂度**：建树 O(n log n)，单次查询期望 O(qk · n^(1/2)) 级别，实测能过。

**易错点**：
- 剪枝必须是 `gl >= heap.top().d`，写成 `>` 就漏掉「距离相同、编号更小」的点，这是本题唯一的坑，原作者特意在注释里标了「注意判断必须是 >=」。
- 堆还没满 `qk` 个时必须无脑递归，不能剪。
- 距离用 `long long`；`qx - xmin[i]` 可能到 ±1e9，`int` 够但平方和不够。

## 三、巧克力王国（Code03_ChocolateKingdom1 / 2）

**题意**：洛谷 P4475。`n` 个点带点权 `v`，`m` 条查询 `a b c`，求所有满足 `a·x + b·y < c` 的点的点权和。`n, m ≤ 5×10^4`，坐标和 `a`、`b` 都在 ±1e9。

**核心思想**：半平面查询。子树包围盒是矩形，`a·x + b·y` 在矩形上的最值只可能在四个角取到，所以：

```cpp
long long ax1 = xmin[i] * a, ax2 = xmax[i] * a;
long long by1 = ymin[i] * b, by2 = ymax[i] * b;
long long minv = min(ax1, ax2) + min(by1, by2);
long long maxv = max(ax1, ax2) + max(by1, by2);
if (minv >= c) return 0;       // 整块都不满足
if (maxv < c) return sum[i];   // 整块都满足，直接拿子树点权和
```

`a`、`b` 可能是负数，所以 `min/max` 不能想当然地取 `xmin` 那一侧——必须把两个乘法的结果都取 min/max。`sum[i]` 在 `maintain` 里维护成 `v[i] + sum[ls] + sum[rs]`。

**复杂度**：建树 O(n log n)，单次查询期望 O(n^(1/2))，总 O(n√n) 级别。

**易错点**：
- 负系数那一条，是最容易写错的地方。
- 点权之和会到 5×10^4 × 1e9 = 5×10^13，`long long`。
- 判断顺序要先「无交集」再「全包含」，全包含时直接返回 `sum[i]` 才能省时间。

## 四、简单的题（Code04_SimpleProblem1~4）

**题意**：洛谷 P4148。动态加点 `1 x y v`、矩形点权和 `2 x1 y1 x2 y2`、`3` 结束，**所有参数都要异或上一次的答案**（lastAns 初值 0）。

**核心思想（1、2：替罪羊重建）**。插入走普通 BST 路线，回到栈时自底向上检查平衡，`top` 会被**最上方**那个不平衡点覆盖：

```cpp
static int add(int insertNode, int u, int fa, int side, int dimension) {
    if (u == 0) return insertNode;
    if (compareNode(insertNode, u, dimension) <= 0)
        ls[u] = add(insertNode, ls[u], u, 1, dimension ^ 1);
    else
        rs[u] = add(insertNode, rs[u], u, 2, dimension ^ 1);
    maintain(u);
    if (!balance(u)) {              // ALPHA * siz[i] >= max(siz[l], siz[r])
        top = u; topFather = fa; topSide = side; topDimension = dimension;
    }
    return u;
}
```

插入完调用 `rebuild()`：`dfs(top)` 先序拍平成 `arr`，`build(1, treeSiz, topDimension)` 重建，再按 `topFather / topSide` 接回原树（`topFather == 0` 说明是整棵树的根）。

**核心思想（3、4：二进制分组）**。不要 `siz`、不要 `ALPHA`、不要 `rebuild`，`root[p]` 里的树恰好 2^p 个点：

```cpp
static void add(int qx, int qy, int qv) {
    init(qx, qy, qv);
    arr[cntkdt] = cntkdt;      // 新点自己是一棵大小 1 的树
    int p = 0;
    while (root[p] != 0) root[p++] = 0;   // 二进制进位：装满的组全部拆掉
    root[p] = build(cntkdt - (1 << p) + 1, cntkdt, 0);  // 后 2^p 个点重建
}
```

查询时把所有 p 的答案加起来。摊还 O(log n) 次重建，而每次重建的点数按 2 的幂递减，总代价 O(n log²n)。

**复杂度**：替罪羊均摊 O(log n) 插入、O(n^(1/2)) 查询；二进制分组同样的渐进，但常数更小、实现更短（没有 `dfs`/`rebuild` 那套父子指针）。

**易错点**：
- 异或解码顺序别弄反：先 `a ^= lastAns`，再拿去计算，`lastAns` 只在 `op == 2` 时更新。
- 题目读入的第一行 `n` 只是棋盘大小，本题实际不用。
- P4148 卡空间（约 20MB），java 版过不去，C++ 版才过——这也是本集要转 C++ 的原因之一。

## 五、k 维懒更新（Code05_KdtLazyTag1~4）

**题意**：洛谷 P14312。`k` 维空间（2 ≤ k ≤ 3），点有坐标和点权。`1 qx qv` 加点、`2 qx qy qv` 让区域 `[qx, qy]`（两个对角点）内所有点点权 `+= qv`、`3 qx qy` 问区域点权和。全部异或 lastAns。

**核心思想**：把线段树的懒标记搬到 K-D 树上。三种判定缺一不可：

```cpp
static void lazy(int i, long long v) {
    if (i != 0) { val[i] += v; sum[i] += v * siz[i]; addTag[i] += v; }
}
static void addValue(int i) {
    if (i == 0) return;
    if (outside(i)) return;            // 任一维 maxv < qx 或 qy < minv
    if (covered(i)) { lazy(i, qv); return; }   // 每维都 qx <= minv 且 maxv <= qy
    if (pointIn(i)) val[i] += qv;      // 只覆盖到中心点本身
    down(i);                           // 往下走之前必须下发
    addValue(ls[i]); addValue(rs[i]);
    maintain(i);
}
```

**重建前必须先 `down`**，这是本集最容易漏的一步。`dfs` 拍平会把节点重新挂到别的位置，挂之前必须把身上的 `addTag` 推给两个儿子，否则标记会跟着老结构失踪：

```cpp
static void dfs(int i) {   // 替罪羊版
    if (i != 0) { down(i); arr[++treeSiz] = i; dfs(ls[i]); dfs(rs[i]); }
}
```

二进制分组版更明显：合并大组之前要把每个被拆掉的组的懒标记推到叶子：

```cpp
while (root[p] != 0) {
    dfs(root[p]);      // 只做 down，全部推到底
    root[p++] = 0;
}
root[p] = build(cntkdt - (1 << p) + 1, cntkdt, 0);
```

**复杂度**：建树 O(n log n)，单次操作期望 O(n^(1-1/k))，k=3 时约 n^(2/3)。

**易错点**：
- 维度轮换取模：`(dimension + 1) % k`，二维版里的 `dimension ^ 1` 换成 k 维就错了。
- `minv[0][d] = INF`、`maxv[0][d] = -INF` 要对**每一维**都设，只设 `d = 0` 会让空儿子的包围盒污染 `maintain`。
- `sum[i] += v * siz[i]`，不是 `+= v`。
- 又卡空间又卡常数，java 版过不去。

## 六、天使玩偶（Code06_AngelDoll1 / 2）

**题意**：洛谷 P4169。`1 x y` 加点，`2 x y` 问已有点里到 `(x,y)` 的**曼哈顿**距离最小值。`n, m ≤ 3×10^5`，坐标 ≤ 1e6。

**核心思想**：和最近点对同构，只把「欧氏距离平方」换成「曼哈顿距离」。估计函数是点到矩形的曼哈顿下界：

```cpp
static int guess(int qx, int qy, int i) {
    if (i == 0) return INF;
    int dx = qx < xmin[i] ? xmin[i] - qx : (qx > xmax[i] ? qx - xmax[i] : 0);
    int dy = qy < ymin[i] ? ymin[i] - qy : (qy > ymax[i] ? qy - ymax[i] : 0);
    return dx + dy;    // 曼哈顿直接相加，不用平方
}
```

`queryAns` 是全局变量（原 java 也是 `static int queryAns`），每次查询前重置成 `INF`。

**复杂度**：插入均摊 O(log n)，查询期望 O(n^(1/2))，总 O(m√n)。

**易错点**：
- 这里要允许「查询点本身就是已有点」，答案是 0，所以 `updateAns` 里**不要**加 `qi != i` 那种判断（和 Code01 相反）。
- `MAXN = 1000001`（n + m 的总点数），开小了会越界。
- 剪枝用 `< queryAns`，因为是求最小；`guess` 返回 `int` 就够，曼哈顿距离最大 2e6。

## 七、三维偏序（Code07_3DPartialOrder1 / 2）

**题意**：洛谷 P3810。`n` 个三元组，对每个点求「三维都 ≤ 它」的点数 `fi`，最后输出 `ans[0..n-1]`，`ans[d]` = 有多少个点的 `fi = d`。正解是 CDQ 分治，这里是 K-D 树练手。

**核心思想**：先按第一维 `a` 排序，K-D 树只建在 `(b, c)` 上；然后**按 a 分组**，同一组先全部插入、再全部查询，这样树里永远只有 `a ≤ 当前 a` 的点：

```cpp
for (int l = 1, r = 1; l <= n; l = ++r) {
    while (r + 1 <= n && abc[r + 1].a == abc[l].a) r++;   // 找到 a 相同的整组
    for (int i = l; i <= r; i++) add(abc[i].b, abc[i].c); // 先一起插入
    for (int i = l; i <= r; i++) {
        int fi = query(abc[i].b, abc[i].c, root) - 1;    // 减掉自己
        ans[fi]++;
    }
}
```

`query` 是标准的二维前缀计数：`bmin[i] > qb || cmin[i] > qc` 整块剪掉；`bmax[i] <= qb && cmax[i] <= qc` 整块返回 `siz[i]`。

**复杂度**：排序 O(n log n)，插入均摊 O(log n)，查询期望 O(n^(1/2))，总 O(n√n)。CDQ 是 O(n log²n)，所以这解法只能当「偏序也能用 K-D 树」的演示。

**易错点**：
- 必须「同 a 整组先插完再查」，否则同组内先查的点会漏掉后插的同组点。
- `-1` 不能忘：树里含自己。
- `siz` 在 `maintain` 里是 `siz[ls] + siz[rs] + 1`。
- 这题 java 过不去，C++ 也要注意常数。

## C++ 移植要点

- 所有文件统一 `#include <bits/stdc++.h>` + `using namespace std;`，`g++ -std=c++17 -O2 -Wall` 零警告。
- 数据结构和数组全部放进同名 `struct`，用 `inline static` 成员：这样 `tests.cpp` 可以 `#define NO_MAIN` 后把 18 个文件全部 `#include` 进同一个编译单元做对拍，`main` 用 `#ifndef NO_MAIN` 包住。
- `Math.random()` 换成 `mt19937`，随机选择写成 `arr[l + (int)(rng() % (unsigned)(r - l + 1))]`。注意 `mt19937 rng((unsigned) ...)` 会被编译器当成函数声明（most vexing parse），必须写成 `mt19937 rng{...}`。
- `Math.min/Math.abs` 直接用 `min`/`abs`；`int[]` 一律 `vector` 之外的定长数组（本集全是全局数组，不放栈上，避免 1e6 级别的栈溢出）。
- `priority_queue` 没有 `clear()`，多组查询时要 `while (!heap.empty()) heap.pop();`；比较器写成 `operator()` 的 `struct`，别用 `operator<` 的 `less` 默认行为去碰运气。
- `heap.size() < qk` 这种比较在 `-Wall` 下会报 signed/unsigned 比较，统一加 `(int)` 强转。
- 递归都没有改迭代：本集所有递归深度等于树高，替罪羊的 `ALPHA = 0.7` 保证高度上界约 `log(n)/log(1/0.7) ≈ 39`（n = 1e6），远远不到爆栈的程度，不需要手写栈。
- 二维版的 `dimension ^ 1` 在 k 维版里必须换成 `(dimension + 1) % k`，两组文件别互相抄错。

## 正确性验证

- 7 道题各随机生成 12 组小数据，用暴力程序核对：`tests` 里 Code01 用 O(n²) 枚举点对、Code02 用排序取第 k 个、Code03/04/05 直接扫点集、Code06 扫全部点到查询点的曼哈顿距离、Code07 用 O(n²) 三维比较。18 个可执行文件全部一致，0 例不符。
- 强制在线题（P4148、P14312）的做法：先用暴力模拟出每一步的真实答案，再把参数写成 `真值 ^ lastAns` 喂给程序——这样 XOR 解码链路也被一起验证了。
- 手算样例：P1429 取 `(0,0) (1,1) (1,0)` → `1.0000`；P4148 两个点权 2、3 落在矩形 `[1,1]-[3,3]` → `5`；P14312 k=2、点 (1,1) 权 5 与 (2,2) 权 7，区域 `[0,0]-[2,2]` 先查得 `12`，整体 `+10` 后再查得 `32`；P4169 点 (0,0)(5,5) 查 (1,1) 得 `2`，插入 (3,0) 再查仍为 `2`；P2093 三点查 `qk=1` 得编号 `3`、`qk=3` 得编号 `1`。
- 编译：18 个文件逐个 `g++ -std=c++17 -Wall -O2`，0 error 0 warning。

## 本集小结

K-D 树就三个动作：**交替维度切中点建树**、**维护每维包围盒**、**用包围盒算估计值剪枝**。剩下的全是工程：

| 问题 | 解法 |
| --- | --- |
| 插入导致失衡 | 替罪羊重建（`ALPHA = 0.7`，拍平再建）或二进制分组（`root[19]`，按 2 的幂进位） |
| 区域整体加 | 懒标记 + `down`，重建 / 合并前必须先推到底 |
| 查询是最近 / 最远 / 半平面 / 前缀计数 | 换估计函数：矩形距离、矩形最远角、线性组合 min/max、二维前缀 |

一句话：**K-D 树的正确性靠剪枝条件，稳定性靠重建时机，性能靠估计函数写得多紧**。
