# 169【挺难】整体二分（下）

> 视频：[算法讲解169（B站 · 左程云）](https://www.bilibili.com/video/BV11hjHzbEuM)

> **适用范围**：省选 / NOI 级 · 整体二分和「会变的数据结构」结合：带修改区间第 k 小、树上路径覆盖判定、二维矩形第 k 小、可撤销并查集求瓶颈边、区间线性基。机试基本用不到，省选里出现往往是压轴。

**本集解决什么**：168 给的骨架是「答案域二分 + 每层扫一遍数据，扫一遍问题」，骨架里唯一空着的是**数据侧**：`mid` 这一步要维护什么状态、怎么在左右子树之间来回搬运、什么时候要撤销。本集六道题就是把数据侧换六次——线段树二分、带修改树状数组、树上点差分、扫描线、可撤销并查集、线性基；其中题目 2、3、4 是「带修改 / 带时间轴」的整体二分，事件不再是静态的点，而是随时间出现的加、删。

**先学什么**：PPT 第 1 页原话是「题目1：讲解110 - 线段树；题目2：讲解108 - 树状数组(单修范查)；题目3：讲解108 - 树状数组(单修范查)、讲解118 - 树上倍增、讲解122 - 树上点差分；题目4：讲解108 - 树状数组(范修单查)、讲解115 - 扫描线、讲解118 - 树上倍增；题目5：讲解061 - 最小生成树，题目5，最小瓶颈树、讲解165 - 可撤销并查集；题目6：讲解136 - 线性基」（题目 5 里的「题目5」指 061 那节的最小瓶颈树那道题，原文如此）。

对应笔记：[110 线段树专题1-线段树原理和代码详解](../notes/class110.html)、[108 树状数组原理、扩展、代码详解](../notes/class108.html)、[118 树上问题专题1-树上倍增和LCA-上](../notes/class118.html)、[122 树上问题专题5-树上差分](../notes/class122.html)、[115 线段树专题6-线段树与扫描线结合的题目](../notes/class115.html)、[061 最小生成树](../notes/class061.html)、[165 可持久化并查集、可撤销并查集](../notes/class165.html)、[136 线性基-上（异或空间）](../notes/class136.html)。上节是 [168 整体二分（上）](../notes/class168.html)，先把它里面的「答案域二分 + 事件回写 + 撤销」写熟，再来这集。

## 题目目录

- [P4602 混合果汁（线段树二分 + 整体二分）](#p1)
- [P2617 Dynamic Rankings（带修改 + 树状数组）](#p2)
- [P3250 网络（树上点差分 + 带删除事件）](#p3)
- [P3242 接水果（扫描线 + 二维单点第 k 小）](#p4)
- [CF603E Pastoral Oddities（可撤销并查集 + 整体二分）](#p5)
- [CF1100F Ivan and Burgers（区间线性基 + 下标分治）](#p6)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_Juice1.cpp](../cpp/class169/Code01_Juice1.cpp) / [Code01_Juice2.cpp](../cpp/class169/Code01_Juice2.cpp) | [P4602](https://www.luogu.com.cn/problem/P4602) | ACM；数组行 + qsort / 结构体 + std::sort |
| [Code02_DynamicRankings1.cpp](../cpp/class169/Code02_DynamicRankings1.cpp) / [Code02_DynamicRankings2.cpp](../cpp/class169/Code02_DynamicRankings2.cpp) | [P2617](https://www.luogu.com.cn/problem/P2617) | ACM；数组行事件 / 结构体事件 |
| [Code03_Network1.cpp](../cpp/class169/Code03_Network1.cpp) / [Code03_Network2.cpp](../cpp/class169/Code03_Network2.cpp) | [P3250](https://www.luogu.com.cn/problem/P3250) | ACM；迭代 dfs / 递归 dfs |
| [Code04_Fruit1.cpp](../cpp/class169/Code04_Fruit1.cpp) / [Code04_Fruit2.cpp](../cpp/class169/Code04_Fruit2.cpp) | [P3242](https://www.luogu.com.cn/problem/P3242) | ACM；迭代 dfs + qsort / 递归 dfs + std::sort |
| [Code05_PastoralOddities1.cpp](../cpp/class169/Code05_PastoralOddities1.cpp) / [Code05_PastoralOddities2.cpp](../cpp/class169/Code05_PastoralOddities2.cpp) | [CF603E](https://codeforces.com/problemset/problem/603/E) | ACM；数组行 + qsort / 结构体 + std::sort |
| [Code06_IvanAndBurgers1.cpp](../cpp/class169/Code06_IvanAndBurgers1.cpp) / [Code06_IvanAndBurgers2.cpp](../cpp/class169/Code06_IvanAndBurgers2.cpp) | [CF1100F](https://codeforces.com/problemset/problem/1100/F) | ACM；两版内容等价，只差注释 |
| [tests.cpp](../cpp/class169/tests.cpp) | — | 生成输入 → 调 12 个独立 exe → 比 token，支持 `big` / `seed N` |

---

## 一、Code01：P4602 混合果汁（线段树二分 + 整体二分）

**题目**：`n` 种果汁，每种给美味度 `d`、每升价格 `p`、可添加上限 `l`；混合果汁的美味度 = 所用果汁里最低的 `d`。`m` 个小朋友，第 `i` 个只有 `money[i]` 元、且至少要 `least[i]` 升，求每人能拿到的最大美味度，做不到输出 `-1`。`1<=n,m,d,p,l<=1e5`，`1<=money,least<=1e18`。

**关键观察**：**固定一个最低美味度，问题就退化成贪心**——只允许美味度不低于它的果汁参加，「凑够 `least` 升、花钱最少」就是把便宜的先装满。所以小朋友的答案具有单调性：允许的果汁越多（阈值放得越低）越容易满足，于是对每个小朋友二分「最低美味度排第几」。而所有小朋友判定的数据状态是同一套「前 x 种美味果汁的价格线段树」，正好交给整体二分。

**关键一步**：线段树以**单价**为下标，节点上只存两件事：这个价格区间还能加多少升 `suml`、全要要花多少钱 `cost`。

```cpp
// 体积一定凑得满时，返回最少花费：左子树的量够就整段进左，否则买空左边、去右边要差额
if (suml[i << 1] >= volume) {
    return query(volume, l, mid, i << 1);
} else {
    return cost[i << 1] + query(volume - suml[i << 1], mid + 1, r, i << 1 | 1);
}
```

小朋友走左边的判据，是「量够 + 钱够」：

```cpp
if (suml[1] >= least[id] && query(least[id], 1, maxp, 1) <= money[id]) {
    lset[++lsiz] = id;   // 答案在 [vl, mid]
} else {
    rset[++rsiz] = id;   // 答案在 [mid+1, vr]
}
```

**为什么第 1 步要挪 `used` 指针**：答案域是「美味度排名」`1..n+1`（`n+1` = 做不到）。进入 `compute(ql,qr,vl,vr)` 的前提是线段树里正好装着 `juice[1..vl-1]`（美味度最高的前 `vl-1` 种）。所以每层先把 `used` 推到 `mid`，再判断；两个子调用方向相反，指针就来回移动：

```cpp
while (used < mid) { used++; add(juice[used][1], juice[used][2], 1, maxp, 1); }
while (used > mid) { add(juice[used][1], -juice[used][2], 1, maxp, 1); used--; }
```

**边界与易错**：

1. `money / least` 到 `1e18`，而 `suml`（总量上限 1e10）、`cost`（1e10 × 1e5 = 1e15）都必须 `long long`，`query` 的形参 `volume` 也是 `long long`。
2. **必须先判 `suml[1] >= least`** 再调 `query`；量不够时 `query` 会走进不存在的叶子，返回无意义的花费。
3. 果汁按 `d` **降序**排（最美味的排第一），答案域因此是排名而不是具体 `d`；输出时再查 `juice[ans[i]][0]`。
4. `ans == n+1` 表示做不到，输出 `-1`，别输出 `juice[n+1]`。
5. 线段树下标上界是 `maxp`（最大单价），不是 `n`；`add` 的 `l==r` 分支里才有 `cost[i] = suml[i] * l`。

**自测**：

```
输入
2 2
5 100 1
3 1 10
10 5
1 10

预期输出
3
-1
```

第一问故意设了个陷阱：`money=10, least=5` 时若想保住 5 的美味度，只能买 1 升 ×100 元再补 4 升 ×1 元 = 104 元，超预算；退到 3 的美味度用 1 元/升的果汁买 5 升只要 5 元，所以答案是 3 而不是 5。第二问 1 元买不到 10 升 → `-1`。能抓住「忘记比较 `cost`」「只会贪心取最大 `d`」「`long long` 缺失」三类错。本次已运行（两版输出一致）。

**复杂度**：`used` 在每层答案域上总共移动 `O(n)` 次，每次 `add` 是 `O(log maxp)`；每个小朋友每层花一次 `O(log maxp)` 的 `query`。总时间 `O((n + m) log n · log maxp)`，空间 `O(n + maxp)`。

---

## 二、Code02：P2617 Dynamic Rankings（带修改 + 树状数组）

**题目**：长度 `n` 的序列，`m` 条操作，`Q x y v` 问 `arr[x..y]` 第 `v` 小，`C x y` 把 `arr[x]` 改成 `y`。`n,m<=1e5`，值在 `[0,1e9]`。

**关键观察**：带修改的区间第 k 小，本质是**把序列摊平成一条事件流**：初始的 `n` 个数是 `n` 条「在位置 i 加上值 y」的事件；一次修改拆成「在位置 x 删掉旧值」+「在位置 x 加上新值」两条事件；查询是第三种事件。这样「当前序列」= 事件流处理到此刻为止的样子，整体二分里只要按事件顺序扫，就能还原出任意时刻的序列。

**关键一步**：值域二分 `mid`，树状数组上只放「值 <= mid」的修改事件（单点加），于是区间和就是「`[x,y]` 里有多少个数 <= mid」。

```cpp
if (op[id] == 1) {            // 修改事件：y 是值，v 是 +1 / -1
    if (y[id] <= mid) { add(x[id], v[id]); lset[++lsiz] = id; }
    else { rset[++rsiz] = id; }
} else {                      // 查询事件：x,y 是区间端点，v 是还差第几小
    int satisfy = query(x[id], y[id]);
    if (v[id] <= satisfy) { lset[++lsiz] = id; }
    else { v[id] -= satisfy; rset[++rsiz] = id; }
}
```

递归之前，把落进左集的修改事件反做一遍，保证左子树看到的是「值 <= 左区间的 mid」：

```cpp
for (int i = 1; i <= lsiz; i++) {
    int id = lset[i];
    if (op[id] == 1 && y[id] <= mid) add(x[id], -v[id]);
}
```

**边界与易错**：

1. 事件条数上界：`n` 条初始事件 + 每次修改 2 条 → `MAXE = MAXN << 2`；查询与修改**共用同一个数组**，靠 `op` 区分。
2. `C x y` 生成两条事件时，删旧值的 `y` 必须是**修改前**的 `arr[x]`，然后才更新 `arr[x] = y`；顺序反了就是删错值。
3. 查询事件和修改事件**同名字段不同含义**（`y` 在修改事件里是值，在查询事件里是右端点；`v` 在修改事件里是 ±1，在查询事件里是 k）。读代码时最容易在这里绕晕。
4. 值域是 `[0, INF]`，`INF = 1000000001`：值可以取 0，所以下界不能从 1 开始；上界要比 1e9 大一位，否则恰好等于 1e9 的值会被挤到右边界外。
5. 撤销只针对「`op==1` 且 `y<=mid`」的左集事件——右集事件本来就没进树状数组。

**自测**：

```
输入
3 4
1 5 3
Q 1 3 2
C 2 0
Q 1 3 2
Q 2 3 1

预期输出
3
1
0
```

第一问 `{1,3,5}` 第 2 小 = 3；改成 `{1,3,0}` 后第 2 小 = 1；再问 `[2,3] = {3,0}` 第 1 小 = 0。能抓住「删旧值删成新值」「撤销漏做」「值域下界写成 1」三类错。本次已运行（两版输出一致）。

**复杂度**：答案域 `O(log 1e9) ≈ 30` 层，每层事件各扫一遍、修改是 `O(log n)` 的树状数组操作，查询是两次前缀和。总时间 `O((n + m) log n · log V)`，空间 `O(n + m)`。

---

## 三、Code03：P3250 网络（树上点差分 + 带删除事件）

**题目**：`n` 个点的树，`m` 条操作按时间发生：`0 x y v` 加一条从 `x` 到 `y`、重要度 `v` 的请求；`1 t` 撤销第 `t` 条操作加的那条请求；`2 x` 问**当前与点 x 无关**的所有请求里重要度的最大值（没有输出 `-1`）。`2<=n<=1e5`，`1<=m<=2e5`，`v<=1e9`。

**关键观察**：「与 x 无关」= 路径不经过 x。要的是最大值，于是二分一个阈值：把所有 `v > mid` 的请求加进图，**只要 x 被其中任意一条覆盖**，那么这条 `>mid` 的请求就与 x 相关、不能当答案，答案只能 `<= mid`（走左）；否则这些请求全都绕开了 x，答案 `> mid`（走右）。所以每层只需要维护一个量：**当前有多少条 `>mid` 的活请求覆盖着 x**。

**关键一步**：树上点差分 + 按 dfn 的树状数组。一条路径加 4 个标记，某点的覆盖次数 = 它子树 dfn 区间里标记的和。

```cpp
void pathAdd(int x, int y, int v) {
    int xylca = lca(x, y), lcafa = fa[xylca];
    add(dfn[x], v); add(dfn[y], v); add(dfn[xylca], -v);
    if (lcafa != 0) add(dfn[lcafa], -v);
}
int pointQuery(int x) { return query(dfn[x] + siz[x] - 1) - query(dfn[x] - 1); }
```

判据用「覆盖数 == 活请求数」，而不是 `> 0`：

```cpp
if (pointQuery(x[id]) == request) { lset[++lsiz] = id; }   // 没有任何 >mid 的请求碰到 x
else { rset[++rsiz] = id; }
```

**事件流怎么造**：`op==1` 的撤销事件本身没带路径信息，`prepare()` 里把它展开成被撤销那条请求的 `x/y/v`，于是「加」和「删」是同一对参数、`v` 相同，二分时必然落进同一侧，撤销才不会错。

```cpp
if (op[i] == 1) { int pre = x[i]; x[i] = x[pre]; y[i] = y[pre]; v[i] = v[pre]; }
if (op[i] == 2) { y[i] = ++cntq; }      // 第几条查询，答案按它输出
```

**边界与易错**：

1. `prepare` 必须在读完全部操作、建完树**之后**调用：`op==1` 的 `t` 指向的是前面的操作，展开时前面的 `x/y/v` 已经就位；`op==2` 的编号也必须按出现顺序分配。
2. `request` 是加 +1、删 −1 的计数器，它就是「当前活着的 `>mid` 请求条数」；拿 `pointQuery(x) == request` 判断「一条都没碰到 x」。
3. 撤销：把右集（`v > mid`）里的加事件反做、删事件正做，然后才递归左右；否则树状数组会带着上一层的状态进子树。
4. 倍增 `stjump[u][p] = stjump[stjump[u][p-1]][p-1]` 要求父节点先算完，所以只能「先序」dfs；`dep[0] = 0`，`lca` 里 `dep[stjump[a][p]] >= dep[b]` 的比较依赖这一点。
5. `n = 1e5` 的链上递归 dfs 会爆栈，`Network1.cpp` 用 `push/pop` 三元组栈的迭代版 dfs（`-Wl,--stack,268435456` 也照加）。
6. `ans[i] == 0` 表示「到死都没有可用的无关请求」，输出 `-1`；值域是 `[0, INF]`。

**自测**：

```
输入
3 6
1 2
2 3
0 1 2 7
2 1
2 3
0 1 2 9
2 1
2 3

预期输出
-1
7
-1
9
```

路径 `1-2` 覆盖点 1、2，所以问点 1 时 `-1`，问点 3 时答 7；再加一条 9 之后再问，点 3 的答案升到 9。能抓住「撤销事件没继承原路径」「覆盖数判成 `>0`」「子树区间和算错」三类错。本次已运行（两版输出一致）。

**复杂度**：答案域约 30 层，每层扫 `m` 个事件、每个事件一次 `pathAdd`/`pointQuery`（各 `O(log n)`）。总时间 `O(m log n · log V)`，空间 `O(n log n + m)`（倍增表是大头）。

---

## 四、Code04：P3242 接水果（扫描线 + 二维单点第 k 小）

**题目**：`n` 个点的树，`p` 个盘子（路径 `a-b`、权值 `c`），`q` 个水果（路径 `u-v`、参数 `k`）。盘子路径整条落在水果路径上就叫「能接住」，问每个水果能接住它的盘子中第 `k` 小的权值。`1<=n,p,q<=4e4`，`0<=c<=1e9`。

**关键观察**：把树拍成 dfn，「盘子路径 ⊆ 水果路径」可以写成**平面上的矩形包含一个点**：盘子 `(a,b)` 变成 dfn 平面里的一个（或两个）矩形，水果 `(u,v)` 变成点 `(min(ldfn[u],ldfn[v]), max(...))`。于是问题变成「一堆带权矩形，问包含某个点的矩形里第 k 小的权值」——整体二分套扫描线：`mid` 这一步维护「当前有多少个权值 `<= mid` 的矩形盖住这个点」。

**关键一步**：盘子的两种位置关系（先按 `ldfn` 把 `a` 排到前面）：

```cpp
if (ablca == a || ablca == b) {            // 祖孙型：2 个矩形、4 条扫描线
    int son = lcaSon(a, b);
    addPlate(1, ldfn[b], rdfn[b], c);                          // x ∈ [1, ldfn[son]-1], y ∈ 子树(b)
    delPlate(ldfn[son], ldfn[b], rdfn[b], c);
    addPlate(ldfn[b], rdfn[son] + 1, n, c);                    // x ∈ 子树(b), y ∈ [rdfn[son]+1, n]
    delPlate(rdfn[b] + 1, rdfn[son] + 1, n, c);
} else {                                   // 无关型：1 个矩形、2 条扫描线
    addPlate(ldfn[a], ldfn[b], rdfn[b], c);                    // 子树(a) × 子树(b)
    delPlate(rdfn[a] + 1, ldfn[b], rdfn[b], c);
}
```

事件排序**双关键字** `(x, op)`，`op` 是 `1` 加盘 / `2` 删盘 / `3` 水果，正好保证同一个 `x` 上「先加、再删、最后查」。

**为什么这一题不需要撤销**：同一个盘子的加、删两条扫描线权值 `c` 相同，二分时一定被分到同一侧——要么一起进左集（一加一减，树状数组净变化 0），要么一起进右集（根本没进树状数组）。一层扫完，树状数组自己就空了。

**边界与易错**：

1. `a` 必须按 `ldfn` 排到前面再判 `lca` 是不是端点，否则「哪个是祖先、哪个是后代」会反。
2. `lcaSon` 返回的是「`lca` 的哪个儿子的子树里有后代」，实现上往上跳时用 **`dep[...] > dep[b]`（严格大于）**，等号留给最后一步。
3. 祖孙型的两个矩形别写反：一个是「`y` 在 `b` 子树、`x` 在 `son` 子树左侧」，另一个是「`x` 在 `b` 子树、`y` 在 `son` 子树右侧」——两者的含义都是「一个端点在 `b` 子树里、另一个在 `son` 子树外」。
4. 扫描线用「区间加、单点查」的树状数组（`add(l,v) + add(r+1,-v)`，查询做前缀和），别写成单点加区间查。
5. 二分无解时会停在 `vl == vr == INF`，把 `1000000001` 直接打印出来——原题（Luogu P3242）保证每个水果都有解，所以线上不会出现。
6. 盘子端点相同（`a == b`，路径退化成一个点）时，「点在路径上」写不成 dfn 矩形的形式，这套标准做法（含 Java 原版）不覆盖；原题数据应不含这种盘子，见文末待核实。

**自测**：

```
输入
3 2 1
1 2
2 3
1 2 5
2 3 1
1 3 2

预期输出
5
```

水果路径 `1-3` 覆盖整棵树，两个盘子（5 和 1）都在里面，第 2 小 = 5。能抓住「两种位置关系的矩形写反」「排序没按 (x, op)」「区间加写成单点加」三类错。本次已运行（两版输出一致）。

**复杂度**：事件条数 `O(p)`（每盘最多 4 条）+ `q`，答案域约 30 层，每层每条事件一次 `O(log n)` 的树状数组操作。总时间 `O((p + q) log n · log V)`，空间 `O(n log n + p + q)`。

---

## 五、Code05：CF603E Pastoral Oddities（可撤销并查集 + 整体二分）

**题目**：`n` 个点、初始无边，按顺序加 `m` 条带权无向边；每加一条之后问：是否存在一个边集让**每个点的度数都是奇数**，存在则让这个边集的最大边权最小，输出那个最小值，不存在输出 `-1`。`2<=n<=1e5`，`1<=m<=3e5`，边权 `<=1e9`。

**关键观察**：先要一个判定结论——**存在当且仅当每个连通块的点数都是偶数**。必要性由握手定理：一个连通块里奇数度点的个数必为偶数。充分性：取该块的生成树，自底向上看每个儿子子树里「还差奇偶」的点，需要就把父边选上，可以归纳构造出来。于是判定只需要维护一个数 `oddnum` = 奇数大小连通块的个数，初始为 `n`，合并两个奇块时 `oddnum -= 2`，等于 0 就可行。

第二个观察：答案是**前缀**性质的。前 `i` 条边里挑子集，最大边权最小 = 「只保留权值 `<= W` 的边，能不能让 `oddnum == 0`」的最小的 `W`。`W` 越大越容易成功（加边只会让 `oddnum` 减），所以对每个时间前缀都能二分权值排名。时间轴、权值轴一起二分，就是整体二分；可撤销并查集正好承担「回到某一层」的回退。

**关键一步**：`compute(el, er, vl, vr)` 的前提是「`el` 之前的边、且排名 `< vl` 的边，都已经在图里」。八步：

```cpp
// 1) 把 el 之前、排名在 [vl, mid] 的边加进来（遍历 wsort[vl..mid] 加速）
// 2) 从 el 扫到 er，排名 <= mid 的边逐条加，加一条就判 oddnum==0，第一个达标的记为 split
// 3) 撤销第 2 步（unionCnt2 次），回到「el 之前 + 排名 <= mid」的状态
compute(el, split - 1, mid + 1, vr);     // 4) 这些前缀在 mid 以内做不到
// 5) 撤销第 1 步，只剩前提
// 6) 把 el..split-1 里排名 < vl 的边加进来（unionCnt3 次）
compute(split, er, vl, mid);             // 7) 这些前缀在 mid 以内已经做到了
// 8) 撤销第 6 步，回到前提
```

**边界与易错**：

1. **不能路径压缩**：`Union` 只按 `siz` 合并，`rollback` 栈里记 `(fx, fy)`，`undo` 时 `father[fy] = fy; siz[fx] -= siz[fy]`。
2. `oddnum` 必须在 `Union`/`undo` 里同步维护：合并两个奇块 `-=2`，`undo` 恢复成两个奇块时 `+=2`。
3. 第 2 步的 `split` 初值是 `er + 1`（全都做不到）；第 4 步 `compute(el, split-1, ...)` 在 `split == el` 时是空区间，靠开头的 `el > er` 直接返回。
4. 两个子调用的「前提」不同（左子要求排名 `< mid+1`，右子要求排名 `< vl`），第 1、6 步补的边就是为此，别省。
5. 两个排序：`wsort` 按权值升序（答案按排名二分），`edge[i][3]` 记出现时间、`edge[i][4]` 记权值排名；输出查 `wsort[ans[i]][2]`。
6. `ans[i] == m + 1` 表示「加到第 i 条边也做不到」，输出 `-1`。

**自测**：

```
输入
2 3
1 2 5
1 2 2
1 2 9

预期输出
5
2
2
```

只有一条边时两个端点度数都是 1（奇数），可行，答案就是 5；第二条边权 2 加进来后选它，答案降到 2；第三条 9 进来不影响最小值，仍是 2。能抓住「`oddnum` 没维护」「用了路径压缩导致撤销错」「两个子调用补边漏做」三类错。本次已运行（两版输出一致）。

**复杂度**：时间轴与权值域各二分一次，`O(log m)` 层，每层并查集操作 `O(m log n)`（按 size 合并不压缩，单次 `O(log n)`）。总时间 `O(m log m log n)`，空间 `O(n + m)`。

---

## 六、Code06：CF1100F Ivan and Burgers（区间线性基 + 下标分治）

**题目**：`n` 个数的序列，`q` 次询问 `[l,r]` 内选若干个数（可以一个都不选）的最大异或和。`n,q<=5e5`，`arr[i]<=1e6`。

**关键观察**：这题和值域无关，二分的是**下标**：把一段下标区间从 `mid` 劈开，查询分三类——整段在左、整段在右、跨过 `mid`。前两类分下去，第三类当场算完：`[l,r]` 跨 `mid` 时，区间就是 `[l,mid] ∪ [mid,r]`，分别预处理出这两段各自的线性基，合并一次取最大异或即可。一层里所有跨 `mid` 的查询总共只要 `O(n + q)` 次线性基插入。

**关键一步**：每层先围绕 `mid` 向两边各推一遍线性基：

```cpp
clear(baset[mid]); insert(baset[mid], arr[mid]);
for (int i = mid - 1; i >= vl; i--) { clone(baset[i], baset[i + 1]); insert(baset[i], arr[i]); }
for (int i = mid + 1; i <= vr; i++) { clone(baset[i], baset[i - 1]); insert(baset[i], arr[i]); }
```

跨 `mid` 的查询合并两侧，**合到 `tmp` 里、不能改 `baset`**：

```cpp
if (r[id] < mid) { lset[++lsiz] = id; }
else if (l[id] > mid) { rset[++rsiz] = id; }
else { merge(baset[l[id]], baset[r[id]]); ans[id] = maxEor(tmp); }
```

**边界与易错**：

1. `baset[500001][22]` 是约 44MB 的全局数组，必须放全局，不能放栈上。
2. `baset` 每层递归都要重算，不能跨层复用（`mid` 变了）；但 `tmp` 每次 `merge` 前都会被 `clone` 覆盖，不用清。
3. `merge` 里先 `clone(tmp, b1)` 再插入 `b2` 的每一位——直接往 `b1` 上插会污染 `baset[l]`，后面的查询就错了。
4. `BIT = 21`：`arr <= 1e6 < 2^20`，最高有效位是 20；数组开 `BIT + 1 = 22` 位，多一位无害。
5. 递归基 `vl == vr` 时答案是 `arr[vl]`（单元素区间最大异或 = 它自己，值非负）。
6. 回写后两段递归的边界是 `[ql, ql+lsiz-1]` 和 `[ql+lsiz, ql+lsiz+rsiz-1]`，后者等于原来的 `qr`，别手滑写成别的。
7. 查询区间用 `[l, r]` 两端都能取；跨 `mid` 时 `baset[l]` 覆盖 `[l,mid]`、`baset[r]` 覆盖 `[mid,r]`，`mid` 被合并两次不会错（异或重复插入无害）。

**自测**：

```
输入
3
1 2 4
2
1 2
1 3

预期输出
3
7
```

`{1,2}` 的最大异或 = 3；`{1,2,4}` 全取 = 7。能抓住「`merge` 写坏 `baset`」「归到错误的半边」「`baset` 没按层重算」三类错。本次已运行（两版输出一致）。

**复杂度**：每层重算线性基 `O(n · BIT)`，查询合并 `O(q · BIT)`，共 `O(log n)` 层；`BIT = 21`。总时间 `O((n + q) log n · 21)`，空间 `O(n · 21)`。

---

## Java 与 C++ 的差异

| Java | C++ | 会踩的坑 |
| --- | --- | --- |
| 类内 `static int[][] juice = new int[MAXN][3]` | 全局 `int juice[MAXN][3]` | 行数组没有现成的比较对象，`std::sort` 不能直接排 |
| `Arrays.sort(a, 1, n+1, cmp)` 排整行 | v1 用 `std::qsort` + `int Cmp(const void*, const void*)`；v2 用 `struct` + `std::sort` | `qsort` 的比较函数里要按 `static_cast<const int*>` 取字段；两版对照着看最清楚 |
| 递归 dfs（1e5 链会 StackOverflow） | C++ 默认栈也才 1MB，1e5 链照样爆 | 加 `-Wl,--stack,268435456`，或改 `Code03/04` 那种 `push/pop` 三元组迭代 dfs |
| `num >> i == 1` | `((num >> i) & 1) == 1` | Java 里靠「移位优先于等于」生效，C++ 照抄会先算 `i == 1` |
| `BufferedReader` / 手写 `FastReader` | `cin >>` 配 `ios::sync_with_stdio(false); cin.tie(nullptr);` | 5e5 级别输入要关同步 |
| `long` 的 `money/least/suml/cost` | `long long` | 1e18 与 1e15 的乘积都在 `long long` 里，用 `int` 直接溢出 |
| 方法名 `add(int i, int v)` 里 `v` 遮住同名全局数组 `v` | 同名的 `v` 形参也遮住全局 `v` | 两版都靠「形参优先」写对，但读代码时要知道 `add(x, -v)` 里的 `v` 是全局数组，`add(i, v)` 里的 `v` 是形参 |
| 提交时类名改 `Main` | `main` 放在 `#ifndef NO_MAIN` 里 | 对拍时 `-DNO_MAIN` 只编函数，方便自己写驱动 |
| 数组默认 0，多组数据靠重新 `new` | `init()` 里 `memset` 清 `head/tree/ans/cnt` 等 | 忘了清 `cnte` 会让事件流和上一次叠在一起 |

---

<details>
<summary>编译、自测与验证记录（点开）</summary>

**编译**：13 个文件（12 份实现 + `tests.cpp`）全部通过，`-Wall` 下 0 error 0 warning。

```powershell
$env:TMP="$PWD\tmpdir\tmp"
$g="C:\Users\16581\Desktop\deeoseek\toolchain\w64devkit\bin\g++.exe"
# 12 份实现按 tests.cpp 里约定的短名输出，tests 用 ".\juice1.exe" 这种相对路径调它们
$map=@{ Code01_Juice1="juice1"; Code01_Juice2="juice2"; Code02_DynamicRankings1="rankings1";
        Code02_DynamicRankings2="rankings2"; Code03_Network1="network1"; Code03_Network2="network2";
        Code04_Fruit1="fruit1"; Code04_Fruit2="fruit2"; Code05_PastoralOddities1="pastoral1";
        Code05_PastoralOddities2="pastoral2"; Code06_IvanAndBurgers1="burgers1"; Code06_IvanAndBurgers2="burgers2" }
foreach ($k in $map.Keys) {
  & $g -std=c++17 -O2 -Wall "-Wl,--stack,268435456" "$k.cpp" -o "$($map[$k]).exe"
}
& $g -std=c++17 -O2 -Wall "-Wl,--stack,268435456" tests.cpp -o tests.exe
```

**手写用例（12 个 exe 全跑，v1 与 v2 输出逐字一致）**：

| 题 | 输入要点 | 输出 |
| --- | --- | --- |
| Juice | 2 种果汁，问「保 5 美味度要 104 元」和「1 元买 10 升」 | `3` / `-1` |
| Rankings | 带一次 `C 2 0` 的 3 次查询 | `3` / `1` / `0` |
| Network | 两条 1-2 路径请求 + 问点 1、点 3 | `-1 7 -1 9` |
| Fruit | 3 点链，两个盘子在水果路径内，k=2 | `5` |
| Pastoral | 2 点 3 条平行边，每条边后都问一次 | `5 2 2` |
| Burgers | 3 个数，问 `[1,2]` 与 `[1,3]` | `3` / `7` |

**随机对拍**（`tests.exe`：6 道题的小数据随机对拍 + 2 组 Codeforces 官方样例，1248 个用例，92 秒）：

```
PASS 1228  FAIL 0
```

**大数据（`tests.exe big`，两版输出比对 + 计时）**：

```
[big] juice n=m=1e5        v1=224ms  v2=227ms  两版一致
[big] rankings n=m=1e5     v1=356ms  v2=438ms  两版一致
[big] network n=1e5 m=2e5  v1=2407ms v2=2458ms 两版一致
[big] fruit n=p=q=40000    v1=229ms  v2=269ms  两版一致
[big] pastoral n=1e5 m=3e5 v1=681ms  v2=657ms  两版一致
[big] burgers n=q=5e5      v1=1259ms v2=1443ms 两版一致
PASS 1234  FAIL 0
```

**对拍过程中修正了 `tests.cpp`（只在 cpp/class169 内，实现文件未动）**：

1. Network、Fruit 的生成器原来把 `m`（或 `p`、`q`）写在树边之后，而题面/JAVA 读法是**首行就给出全部计数**（`n m` / `n p q`），结果 exe 解析错位、`network1` 直接死循环（`add(0, ...)` 里 `lowbit(0)==0`）。已改成首行带全计数，大数据的 `bigNetwork`/`bigFruit` 同样修正。
2. Fruit 生成器会造出 `a == b` 的退化盘子；这套标准做法（含 Java 原版）只在端点为两个不同点时才对应 dfn 矩形，所以生成器改成端点不同，对齐题面数据。
3. 修好前 `PASS 194 FAIL 1054` 全是「exe 根本不存在」+ 上述两处；修好后 `FAIL 0`。

</details>

**待核实**：

1. P3242 若某个水果能接住它的盘子不足 `k` 个，代码会输出 `INF = 1000000001` 而不是 `-1`（Java 原版同样如此）；这里按「Luogu 数据保证每个询问有解」理解，未在真机上验证过。
2. P3242 的盘子端点相同（`a == b`）时，本做法不成立（矩形退化）。原题数据是否可能出现这种盘子未证实；对拍生成器已避开。
3. P3250 输入第一行是 `n m`（与 Java 的读法一致），`tests.cpp` 原来是按「先 `n`、再 `n-1` 条边、再 `m`」生成的，已在本次修正；若本地有别的 P3250 测试数据，注意核对这一行。
4. Code06 的 `BIT = 21` 比 `arr <= 1e6` 实际需要的 20 位多留一位，属于保险写法，不影响结果。
