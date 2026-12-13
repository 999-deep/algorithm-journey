# 181【挺难】线段树的合并与分裂-上

> 视频：[算法讲解181（B站 · 左程云）](https://www.bilibili.com/video/BV1zRspz3EMF)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 动态开点线段树的「合并」：把若干棵同值域的权值线段树按位合并成一棵，以及「在树上自底向上合并」的整套套路

**本集解决什么**：一堆各自独立、但值域相同的小线段树（每个点一棵、每个连通块一棵），要反复查询「某个集合里第 k 小 / 某个区间有多少数 / 哪个数出现最多」。如果每次查询都扫一遍集合就是 O(n)，本集用「合并」把两棵线段树在 O(重合节点数) 内并成一棵：`t1` 空返回 `t2`，`t2` 空返回 `t1`，都不空就递归合左右孩子。配合树上自底向上合并，就能在 `O((n+m) log n)` 内处理子树权值统计、路径上的差分计数、交换子树最小化逆序对这类题。分裂与合并加速 dp 转移是下一集。

**先学什么**：PPT 第 1 页原话：「讲解110 - 线段树基础；讲解114 - 开点线段树；讲解157 - 可持久化线段树；讲解056 - 并查集-上　本节课题目2需要；讲解118 - 树上倍增和LCA & 树上dfs改迭代　本节课题目3、题目4需要；讲解122 - 树上差分　本节课题目3、题目4需要」。对应 [110 线段树基础](../notes/class110.html)、[114 开点线段树](../notes/class114.html)、[157 可持久化线段树](../notes/class157.html)、[056 并查集-上](../notes/class056.html)、[118 树上倍增和LCA-上](../notes/class118.html)、[122 树上差分](../notes/class122.html)。本集是「线段树合并」两讲的上篇：本集讲合并 + 五道经典题，下集讲分裂与合并加速 dp。

## 题目目录

- [线段树合并的骨架](#p1)
- [Code01：P3605 [USACO17JAN] Promotion Counting 晋升者计数](#p2)
- [Code02：P3224 [HNOI2012] 永无乡](#p3)
- [Code03：P4556 [Vani有约会] 雨天的尾巴](#p4)
- [Code04：P1600 [NOIP2016] 天天爱跑步](#p5)
- [Code05：P3521 [POI2011] ROT-Tree Rotations](#p6)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_PromotionCounting1.cpp](../cpp/class181/Code01_PromotionCounting1.cpp) / [Code01_PromotionCounting2.cpp](../cpp/class181/Code01_PromotionCounting2.cpp) | [P3605](https://www.luogu.com.cn/problem/P3605) | ACM；java 版 / 作者课上 C++ 版 |
| [Code02_NeverLand1.cpp](../cpp/class181/Code02_NeverLand1.cpp) / [Code02_NeverLand2.cpp](../cpp/class181/Code02_NeverLand2.cpp) | [P3224](https://www.luogu.com.cn/problem/P3224) | ACM；并查集 + 合并 |
| [Code03_RainyDayTail1.cpp](../cpp/class181/Code03_RainyDayTail1.cpp) / [Code03_RainyDayTail2.cpp](../cpp/class181/Code03_RainyDayTail2.cpp) | [P4556](https://www.luogu.com.cn/problem/P4556) | ACM；树上差分 + 合并 |
| [Code04_LoveRunning1.cpp](../cpp/class181/Code04_LoveRunning1.cpp) / [Code04_LoveRunning2.cpp](../cpp/class181/Code04_LoveRunning2.cpp) | [P1600](https://www.luogu.com.cn/problem/P1600) | ACM；相向差分 + 两棵树 |
| [Code05_MinimizeInversion1.cpp](../cpp/class181/Code05_MinimizeInversion1.cpp) / [Code05_MinimizeInversion2.cpp](../cpp/class181/Code05_MinimizeInversion2.cpp) | [P3521](https://www.luogu.com.cn/problem/P3521) | ACM；按先序建树后自底向上合并累加 |
| [tests.cpp](../cpp/class181/tests.cpp) | — | `#define NO_MAIN` 后 include 全部 10 个实现，5 题随机对拍 + 题面样例 |

---

## 一、线段树合并的骨架

**为什么需要它**：树上每个点都有自己的「东西」（子树里的权值、路径上的差分标记），单独查询是 O(子树大小)。若每个点开一棵**动态开点权值线段树**，父亲的信息 = 自己 + 所有孩子，那就自底向上把孩子的树**合并**进父亲，合并总代价只与「两棵树重合的节点数」有关。

**合并过程（PPT 第 2 页图示，按经典实现复述）**：

1. 若 `t1 == 0`，返回 `t2`；若 `t2 == 0`，返回 `t1`（一棵空树直接嫁接，不新建节点）；
2. 两棵都非空：以 `t1` 为根，把 `t2` 的信息并上来（本集全是求和 → `siz[t1] += siz[t2]`）；
3. 递归 `ls[t1] = merge(ls[t1], ls[t2])`；
4. 递归 `rs[t1] = merge(rs[t1], rs[t2])`；
5. 返回 `t1`。

**为什么总复杂度是 `O(总点数 · log 值域)`**：合并时只要两棵树在某位置都有节点，就有一个节点被「吸收」掉（`t2` 的这个节点此后再不会被单独用到）。全过程中被吸收的节点数不超过所有树建出来的节点总数 `O(n log 值域)`，所以**均摊**下来每次合并是 O(1) 级别，全部合完仍是 `O(n log 值域)`。这就是「势能分析」在这里的用法：不要按单次最坏估复杂度。

**边界与易错**：

1. 空树必须直接返回另一棵，**不能**习惯性地 `newNode()` 造个空节点，否则节点数会被空合并撑爆；
2. 合并会**破坏** `t2`（它的节点被挂进 `t1` 或丢弃），所以同一棵树只能被合并一次，不能既合并进父亲、又留着单独查询；
3. 建树用 `add(位置, 次数, l, r, 0)` 动态开点，值域大小决定树高，别用 `n` 当值域。

---

## 二、Code01：P3605 [USACO17JAN] Promotion Counting 晋升者计数

**题目**：n 头奶牛构成一棵以 1 为根的树（输入给出每头牛的父亲），每头牛有能力值 `p[i]`。对每头牛 i，数出**它的子树里**能力值**严格大于** `p[i]` 的牛有多少头。`n ≤ 10⁵`，`p[i] ≤ 10⁹`。

**关键观察**：问题是「子树内权值大于某值的个数」——子树是树上的连续区间，但这里不用 dfs 序，而是让每个点带一棵**权值线段树**，然后自底向上把孩子的树合并进父亲；合并完，`root[u]` 里就是 u 整棵子树的权值分布。答案 = 在 `root[u]` 里查 `(rank(p[u]) + 1) .. 值域` 的计数。

**为什么按这几版演进**：两版只差读入与建树风格（java 版用 `FastReader`，作者 C++ 版用 `cin`），合并、查询逻辑完全一致，转写也一一对应。

**状态与不变量**：`root[u]` 是 u 子树的权值线段树根；`siz[i]` 是该节点区间内的个数。合并后每个权值位置的计数 = 子树内该权值出现次数。

**关键一步**：

```cpp
// 先离散化，把 1e9 压到 cntv 个名次
root[u] = add(arr[u], 1, 1, cntv, root[u]);          // 自己的权值进树
for (int v : children[u]) {
    dfs(v);                                           // 先合并所有孩子
    root[u] = merge(1, cntv, root[u], root[v]);
}
query(arr[u] + 1, cntv, 1, cntv, root[u]);            // 子树里比自己大的
```

**边界与易错**：

1. 权值是 1e9，**必须离散化**；`sort` 后要去重，`cntv` 是名次上界；
2. 查询区间是 `arr[u] + 1` 到 `cntv`，不是 `arr[u]`——题目要严格大于；
3. 合并必须在「所有孩子都算完、答案已取」之后，别在合并前查（那时子树还不全）；
4. 答案按节点编号 1..n 依次输出，每个一行。

**自测**（8 个点的树，权值 1 5 4 1 3 7 2 6，父亲依次 1 1 2 2 3 3 4）：

```text
8
1 5 4 1 3 7 2 6
1 1 2 2 3 3 4
```

应输出 `6 1 1 1 0 0 0 0`（每个一行）。（本次已运行，两版同上）

**复杂度**：建树 `O(n log n)`，每棵树 `log n` 个节点，合并总均摊 `O(n log n)`，单次查询 `O(log n)`；空间 `O(n log n)`。

---

## 三、Code02：P3224 [HNOI2012] 永无乡

**题目**：n 座岛各有重要度 `p[i]`，m 条已有桥，q 次操作：`B x y` 建桥使两岛连通，`Q x k` 问与 x 连通的岛里重要度第 k 小的是哪座岛（不存在输出 -1）。`n ≤ 10⁵`，`m, q ≤ 3×10⁵`。

**关键观察**：连通块在合并——这正是**并查集 + 线段树合并**：每个连通块维护一棵权值线段树，建桥时若两块不连通，就把两棵线段树 `merge` 成一棵，并查集合并代表元。查询第 k 小在合并后的线段树上二分：`siz[左孩子] >= k` 走左，否则 `k -= siz[左孩子]` 走右。

**为什么按这几版演进**：两版逻辑一致，差别是 java 用 `FastReader`、C++ 版用 `cin`；另外 java 的 `union` 是关键字，C++ 里方法名改成 `Union`，其余逐行对应。

**状态与不变量**：`root[代表元]` 是该连通块的权值线段树；`siz` 是块内某权值的出现次数；`ff(ind)` 是并查集找根。

**关键一步**：

```cpp
void Union(int x, int y) {
    int xfa = ff(x), yfa = ff(y);
    if (xfa != yfa) {                       // 已经连通就什么都不做
        f[xfa] = yfa;
        root[yfa] = merge(1, n, root[yfa], root[xfa]);   // 树并到新代表元上
    }
}

// Q x k：在 root[ff(x)] 上二分找第 k 小
int kth = query(k, 1, n, root[ff(x)]);
// 权值名次 -> 岛屿编号（需要一张 名次->编号 的反表，或直接在叶子上存编号）
```

**边界与易错**：

1. 建桥后**不能**再查旧代表元的树——它已经被合并破坏，必须 `ff(x)` 找当前的根；
2. `k` 大于块大小要输出 -1，二分到底会越界；
3. 第 k 小返回的是**权值名次**，题目要的是**岛屿编号**，中间要映射（本集实现用名次表 + 反表，别只输出名次）；
4. 并查集合并时树的归属要跟着代表元走，否则 `root` 会指向被拆掉的树。

**自测**（6 座岛、2 条已有桥，4 次操作）：

```text
6 2
2 4 1 6 3 5
1 2
3 5
6
Q 1 1
B 4 6
Q 6 1
B 2 5
Q 1 4
Q 3 2
```

应输出 `1 6 2 1`（每个一行）。（本次已运行，两版同上）

**复杂度**：建树 `O(n log n)`；每次建桥的合并均摊 `O(log n)`；每次查询 `O(log n)`；空间 `O(n log n + n)`。

---

## 四、Code03：P4556 [Vani有约会] 雨天的尾巴

**题目**：n 个点的树，m 次操作，每次在 `x` 到 `y` 的路径上每个点放一个种类为 `z` 的救济粮。最后对每个点，输出它身上**数量最多**的救济粮种类（并列取种类编号最小），没有输出 0。`n, m ≤ 10⁵`，`z ≤ 10⁵`。

**关键观察**：路径加、单点查 → **树上差分**：`x` 处 `+1`、`y` 处 `+1`、`lca` 处 `-1`、`lca 的父亲` 处 `-1`。把每个点上的差分标记存成**一棵权值线段树**（值域就是种类 1..1e5），然后自底向上把所有孩子的树合并进父亲；合并完 `root[u]` 里就是 u 身上的完整分布，答案是这棵树里**计数最大的位置**（并列取最小位置）。

**为什么按这几版演进**：java 版用迭代 dfs（`ufe` 三元组模拟栈）避免递归深度过大；作者 C++ 版直接递归。两版的差分标记、合并、取最大值逻辑一致，转写时保留了各自的 dfs 风格。

**状态与不变量**：`root[u]` 是 u 处差分标记合并后的权值线段树；`maxCnt[i]` / `maxIdx[i]` 维护区间最大计数与对应位置，合并时一起更新；`ans[u]` 是 `root[u]` 的最大值位置。

**关键一步**：

```cpp
// 树上差分：路径 x-y 加 z
int lca = t.lca(x, y);
root[x] = add(z, 1, root[x]);
root[y] = add(z, 1, root[y]);
root[lca] = add(z, -1, root[lca]);
if (fa[lca]) root[fa[lca]] = add(z, -1, root[fa[lca]]);

// 自底向上合并，边合并边取最大值
for (int v : children[u]) {
    dfs(v);
    root[u] = merge(1, MAXV, root[u], root[v]);
}
ans[u] = query(1, MAXV, root[u]);       // 返回计数最大、并列最小的位置
```

**边界与易错**：

1. `lca` 的父亲可能是 0（根），必须判 `if (fa[lca])` 再减，否则越界；
2. 减标记会出现在同一位置，`add` 要把计数减到 0 也要能处理，别写 `if (cnt == 0) return` 提前退出；
3. 并列取**编号最小**：合并/查询时 `>` 才更新，`==` 时保留更小的位置；
4. 没有任何救济粮的点输出 0（此时树为空，`query` 要返回 0）。

**自测**（6 个点的树，4 条路径）：

```text
6 4
1 2
1 3
2 4
2 5
3 6
4 5 1
6 6 2
3 4 2
1 1 1
```

应输出 `1 1 2 1 1 2`（一行）。（本次已运行，两版同上）

**复杂度**：每次操作 `O(log n)`（LCA + 两次开点），合并总均摊 `O((n + m) log MAXV)`；空间 `O((n + m) log MAXV)`。

---

## 五、Code04：P1600 [NOIP2016] 天天爱跑步

**题目**：n 个点的树，第 i 个点上有观察员，在时刻 `w[i]` 观察一次；m 个玩家从 `s` 跑到 `t`（每秒走一条边，路径唯一）。问每个观察员能看到多少玩家。`n, m ≤ 3×10⁵`。

**关键观察**：把路径拆成 **s → lca（上行）** 和 **lca → t（下行）** 两段。玩家 x 在时刻 `dep[x] - dep[s]` 到达点 x：
- 上行段：观察员 u 能看到它 ⟺ `dep[u] + w[u] == dep[s]`——和自己无关的量是 `dep[s]`，按它计数；
- 下行段：`dist(s,t) - (dep[t] - dep[x]) = w[u]`，整理得 `dep[u] - w[u] == 2·dep[lca] - dep[s]`——按右端这个常数计数。

于是开**两棵**权值线段树：`rtUp` 存上行段在 `dep[s]` 上的差分，`rtDown` 存下行段在 `2·dep[lca] - dep[s]` 上的差分；树上差分后自底向上合并，最后每个点查自己对应的那个位置。

**为什么按这几版演进**：同上，`*1` 用迭代 dfs + `FastReader`，`*2` 用作者递归版 + `cin`；两棵树的差分与合并逻辑逐行对应。

**状态与不变量**：`rtUp[u]` 按 `dep[s]` 计数，`rtDown[u]` 按 `2·dep[lca]-dep[s]` 计数（可能为负，所以 `rtDown` 值域取 `[-n, n]`）；合并后两者都是 u 子树的全量差分。

**关键一步**：

```cpp
// 上行段：s 处 +1，lca 的父亲处 -1
rtUp[s] = add(dep[s], 1, rtUp[s]);
if (fa[lca]) rtUp[fa[lca]] = add(dep[s], -1, rtUp[fa[lca]]);

// 下行段：t 处 +1，lca 处 -1（注意是 lca 不是父亲）
int key = 2 * dep[lca] - dep[s];
rtDown[t] = add(key, 1, rtDown[t]);
rtDown[lca] = add(key, -1, rtDown[lca]);

// 合并后，u 能看到的 = 上行里 dep[u]+w[u] 的个数 + 下行里 dep[u]-w[u] 的个数
ans[u] = query(dep[u] + w[u], 1, n, rtUp[u]) +
         query(dep[u] - w[u], -n, n, rtDown[u]);
```

**边界与易错**：

1. 上行段减在 `lca` 的**父亲**，下行段减在 `lca` **自己**——两段在 lca 处正好各算一次、不重不漏，写反是最常见的错；
2. `dep[u] + w[u]` 可能超过 n，`dep[u] - w[u]` 可能为负，查询前要判断在值域内，否则越界；
3. `rtDown` 的值域必须覆盖负数，本集用 `[-n, n]`，偏移或负下标要统一；
4. 观察员时刻 `w[i]` 可以为 0（玩家起点就在自己身上），别当成无效；
5. 玩家路径的 lca 用倍增求，`n = 3×10⁵` 时 dfs 要迭代或开大栈（转写时 `*2` 保留递归，跑测加 `-Wl,--stack,268435456`）。

**自测**（6 个点的树，3 个玩家，w = 0 1 0 2 1 1）：

```text
6 3
1 2
1 3
2 4
2 5
3 6
0 1 0 2 1 1
4 5
6 1
1 4
```

应输出 `1 2 0 1 0 0`（一行，空格分隔）。（本次已运行，两版同上）

**复杂度**：每次玩家 `O(log n)` 次开点 + 一次 LCA；合并总均摊 `O((n + m) log n)`；空间 `O((n + m) log n)`（两棵树）。

---

## 六、Code05：P3521 [POI2011] ROT-Tree Rotations

**题目**：给一棵二叉树的中序遍历对应的**先序**输入（0 表示空节点，正数表示叶子权值），你可以在任意内部节点**交换左右子树**，问整棵树最少有多少对逆序对（`i < j` 且 `a[i] > a[j]`）。叶子数 `n ≤ 2×10⁵`。

**关键观察**：交换某个内部节点的左右子树，只改变「跨左右子树」的逆序对数，**子树内部**的逆序对不受影响。所以自底向上，对每个内部节点只需比较两种选择：不交换时跨树逆序对数 `no`，交换后 `yes`，取 `min(no, yes)` 累加。跨树逆序对数在**合并两棵权值线段树**时顺便统计：递归合并时，`t1` 左孩子里的数都在 `t2` 右孩子里的数之前（先序），所以

- `no += siz[rs[t1]] * siz[ls[t2]]`（t1 右 × t2 左，构成逆序）
- `yes += siz[rs[t2]] * siz[ls[t1]]`（交换后 t2 右跑到前面）

**为什么按这几版演进**：`*1` 是 java 版逐行转写（`no`、`yes` 用成员变量，每次合并前清 0）；`*2` 是作者课上 C++ 版（`no`、`yes` 用引用参数随递归走，天然不串味）。语义相同，后者更适合直接背。

**状态与不变量**：每个叶子建一棵只有自己权值的线段树；内部节点 = 左右子树合并的结果；合并过程中累加的 `no / yes` 就是该节点两种选择的跨树逆序对数。

**关键一步**：

```cpp
int merge(int l, int r, int t1, int t2, long long& no, long long& yes) {
    if (!t1 || !t2) return t1 + t2;                 // 空树直接嫁接，不参与跨树统计
    if (l == r) { siz[t1] += siz[t2]; return t1; }  // 叶子：同权值相加
    no  += (long long)siz[rs[t1]] * siz[ls[t2]];
    yes += (long long)siz[rs[t2]] * siz[ls[t1]];
    ls[t1] = merge(l, mid, ls[t1], ls[t2], no, yes);
    rs[t1] = merge(mid + 1, r, rs[t1], rs[t2], no, yes);
    siz[t1] = siz[ls[t1]] + siz[rs[t1]];
    return t1;
}
// 自底向上：每个内部节点 merge 后 ans += min(no, yes)
```

**边界与易错**：

1. `no / yes` 必须**每个内部节点各自清 0**（`*2` 的引用参数天然满足），否则上一题的计数会污染下一题；
2. 乘法要开 `long long`：`siz` 到 2e5，乘积到 4e10；
3. 空树 `if (!t1 || !t2) return t1 + t2;` 要放在统计之前——空树不产生跨树对；
4. 输入是**先序 + 0 表示空**，递归建树时左右孩子的读取顺序不能反（先左后右），否则整棵树结构错位；
5. 值域是叶子权值，可以直接用 `1..n` 或离散化；本集实现按值域建，权值范围要与线段树边界一致。

**自测**（先序 `0 0 3 0 1 5 0 2 4`，即根左右各一棵子树）：

```text
5
0
0
3
0
1
5
0
2
4
```

应输出 `4`。（本次已运行，两版同上）

**复杂度**：建树 `O(n log n)` 个节点；合并总均摊 `O(n log n)`；空间 `O(n log n)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类内静态数组 | java 的 `public static int[] ls = new int[MAXT]` 在 C++ 里写成 `inline static int ls[MAXT]`（C++17），不要放栈上——`MAXT` 到 `MAXN*50` 就是百万级 |
| 类名与入口 | 原 java 的 `public class Solution_xxx { main }` 在 C++ 里保留同名 `struct`，把 `main` 放进去或提到外面；两版都保留 `#ifndef NO_MAIN` 方便 tests 复用（本集 `tests.cpp` 就是这么 include 的） |
| 方法名冲突 | `union` 是 C++ 关键字，java 里的 `union(int x, int y)` 必须改名（本集改 `Union`）；`merge`、`add`、`query` 不冲突 |
| 快读 | java `StreamTokenizer` 把所有 token 当 `double` 再 `(int)`，值超过 2^53 会丢精度；C++ 版手写逐字符整数读，注意负数与 EOF |
| 大数组清零 | java 每次 `new` 都是零；C++ 静态数组只初始化一次，多组数据或多轮测试要**只清上一轮用到的前缀**（`for (i = 1; i <= cntt; i++)`），全量 `memset` 会超时 |
| 递归深度 | 作者 C++ 版保留递归，`n = 3×10⁵` 的链会爆默认 1MB 栈，编译时加 `"-Wl,--stack,268435456"`（PowerShell 里整体加引号）；`*1` 版用迭代栈绕开 |
| 随机数 | 本集实现不用随机；测试生成器里 java 的 `Math.random()` 在 C++ 换成 `std::mt19937` + `uniform_int_distribution`，别用 `rand()`（Windows 上 RAND_MAX 只有 32767） |
| 输出格式 | P3605 / P3224 / P4556 每行一个，P1600 / P3521 一行空格分隔；本集 C++ 版按原题格式输出，P1600 末尾带一个空格（洛谷接受） |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译（全部 0 error / 0 warning）：

```text
$env:TMP="$PWD\tmpdir\tmp"; $env:TEMP=$env:TMP
../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" cpp/class181/CodeXX.cpp -o cpp/class181/CodeXX.exe
```

10 个实现单独编译均通过；`tests.cpp` 同命令编译通过。

- tests.cpp（`#define NO_MAIN` include 全部 10 个实现，`DIR = tmpdir/tmp/c181`）：小样例随机对拍 + 3000 节点级中样例对拍，输出原文：

```text
tests.exe 01 → SUMMARY PASS=12828 FAIL=0
tests.exe 02 → SUMMARY PASS=400 FAIL=0
tests.exe 03 → SUMMARY PASS=9776 FAIL=0
tests.exe 04 → SUMMARY PASS=10270 FAIL=0
tests.exe 05 → SUMMARY PASS=240 FAIL=0
tests.exe big → SUMMARY PASS=3250 FAIL=0
```

- 定位过程中修掉的三处都是**测试脚本自身的问题**，实现文件未改：① 暴力建树时用 `val != 0` 判断叶子，但叶子权值在 `build` 里才赋，导致 `collectLeaves` 递归进 `id = 0` 死循环（用 gdb attach 查看栈发现的）；改成结构判断 `l == 0 && r == 0`。② P3224 暴力返回了权值名次，题目要岛屿编号，补了一张名次 → 编号的反表。③ P3605 暴力把条件写成「子树大小更大」，题目是「权值更大」，改成 `w[v] > w[u]`。

- 各题 main 本次实跑（输入 → 输出，与上面自测一致）：

```text
m01.in → 6 1 1 1 0 0 0 0        （Code01 两版 MATCH）
m02.in → 1 6 2 1                （Code02 两版 MATCH）
m03.in → 1 1 2 1 1 2            （Code03 两版 MATCH）
m04.in → 1 2 0 1 0 0            （Code04 两版 MATCH）
m05.in → 4                      （Code05 两版 MATCH）
```

- 待核实：
  1. 洛谷题号链接（P3605 / P3224 / P4556 / P1600 / P3521）按题号拼的，本次没有网络，未逐页打开核对题目名与数据范围；
  2. `MAXT` 上限（Code01/02 取 `MAXN*40`，Code03/04/05 取 `MAXN*50`）在 n 取满时的开点数未做极限实测，本集对拍只到 3000 节点、200 次操作；
  3. P4556 的 `z` 上界按题面 `≤ 1e5` 直接当值域、没做离散化，若 OJ 数据越界需要加离散化；
  4. PPT 只取了第 1 页「前置知识」原话，第 2 页合并过程是图示、无文字，上面「合并过程」按经典实现补写（编号 1~5 与 PPT 图一致，但措辞非原话）。

</details>
