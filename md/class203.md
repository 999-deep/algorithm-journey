# 203【挺难】LCT专题3-LCT维护边权、生成树的题目

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集是 LCT 的「实战收尾」：把边化成点来维护边权，然后用 LCT 在线地维护最小生成树、最大生成树、次小生成树，再配上线段树分治 + 可撤销 LCT 处理「一段时间内才存在的边」。六道题都是洛谷紫题起步，套路高度统一。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 水管局长 | 洛谷 P4172 | [Code01_WaterManager1.cpp](../cpp/class203/Code01_WaterManager1.cpp) / [_2](../cpp/class203/Code01_WaterManager2.cpp) | ACM：`n m q` + `m` 条边 + `q` 条操作，边删边查 |
| 最小差值生成树 | 洛谷 P4234 | [Code02_MinimumDifference1.cpp](../cpp/class203/Code02_MinimumDifference1.cpp) / [_2](../cpp/class203/Code02_MinimumDifference2.cpp) | ACM：`n m` + `m` 条 `u v w`，输出最小边权差 |
| 魔法森林 | 洛谷 P2387 | [Code03_MagicForest1.cpp](../cpp/class203/Code03_MagicForest1.cpp) / [_2](../cpp/class203/Code03_MagicForest2.cpp) | ACM：`n m` + `m` 条 `u v a b`，输出 `min(max a + max b)` |
| 温暖会指引我们前行 | 洛谷 P6664 / UOJ274 | [Code04_Warmth1.cpp](../cpp/class203/Code04_Warmth1.cpp) / [_2](../cpp/class203/Code04_Warmth2.cpp) | 命令式：`find e x y t l` / `change e l` / `move x y` |
| 严格次小生成树 | 洛谷 P4180 | [Code05_StrictSecondMinimum1.cpp](../cpp/class203/Code05_StrictSecondMinimum1.cpp) ~ [_4](../cpp/class203/Code05_StrictSecondMinimum4.cpp) | ACM：`n m` + `m` 条 `u v w`，输出严格次小生成树权值和 |
| 变化的道路 | 洛谷 P4319 | [Code06_ChangingRoads1.cpp](../cpp/class203/Code06_ChangingRoads1.cpp) / [_2](../cpp/class203/Code06_ChangingRoads2.cpp) | ACM：`n` + `n-1` 条常驻边 + `m` 条 `u v w l r`，输出固定 32766 天每天答案 |
| 城市建设 | 洛谷 P3206 | [Code07_CityConstruction1.cpp](../cpp/class203/Code07_CityConstruction1.cpp) / [_2](../cpp/class203/Code07_CityConstruction2.cpp) | ACM：`n m q` + `m` 条边 + `q` 次 `e w` 改边权，每次输出 MST 权和 |

同一个题号的 `_2`（`_4`）文件是原作者附带的 C++ 版，正文整段被 `//` 注释掉了，这里按原文件名把注释剥掉、补上统一的文件头和 `#ifndef NO_MAIN` 保护，逻辑一行没改。

---

## 一、水管局长（Code01_WaterManager1）

**题意**：`n` 个点 `m` 条无向边，`q` 次操作。操作 `1 x y` 查询 `x→y` 所有路径里「最大边权」的最小值（最小瓶颈路）；操作 `2 x y` 删除 `x、y` 之间的那条边。任意时刻图连通、无重边无自环。

**核心思想**：删边不好做，正难则反——**时光倒流**。倒着扫操作序列，删边变成加边，加边时用 LCT 维护最小生成树，查询就是 MST 上 `x→y` 路径的最大边。原图任意时刻连通，所以 MST 一定有解。

**关键代码**（预处理：先标记所有「会被删掉的边」，再把剩下的边 Kruskal 建树）：

```cpp
static void prepare() {
    for (int i = 1; i <= n; i++) father[i] = i;
    sort(1, m);                                   // 边按权值升序，id 跟着换位
    for (int i = 1; i <= m; i++) edgeMap[key(ex[i], ey[i])] = i;   // (u,v) -> 新 id
    for (int i = 1; i <= q; i++)
        if (qop[i] == 2) deleted[edgeMap[key(qx[i], qy[i])]] = true;
    int edgeCnt = 0;
    for (int i = 1; i <= m && edgeCnt != n - 1; i++) {
        if (!deleted[i]) {
            int x = ex[i], y = ey[i], fx = find(x), fy = find(y);
            if (fx != fy) {
                father[fx] = fy;
                link(x, n + i); link(y, n + i);   // 边 i 化成点 n+i
                edgeCnt++;
            }
        }
    }
}
```

倒序主循环：`2` 类型就把这条边 `addEdge` 加回去（成环就踢掉环上最大边），`1` 类型就 `split` 后取 `maxEdge`。

**边权怎么维护**：点没有权，把第 `i` 条边变成点 `n+i`，`ew[n+i] = 边权`；`up(x)` 里让 `maxEdge[x]` 记录 splay 子树里权值最大的那个「边点」的编号，普通点 `x <= n` 时自身权记 0。

**复杂度**：`O((m+q) log(n+m))`。

**易错点**：

- 边按边权排序后 **id 会变**，查询/删除时给的 `(x, y)` 必须通过 `edgeMap` 映射回新 id，不能用原始读入顺序。
- `key(x, y)` 用 `((long long) min << 32) | max` 拼，别用 `x * 1000 + y` 这类会撞的写法。
- `MAXN` 要开到 `2*(n+m)`，因为边化成点后点数是 `n+m`。
- `addEdge` 里先 `split` 再取 `maxEdge[ey[e]]`，路径两端是 `ex[e]`、`ey[e]`，不是新边的 `n+e`。

---

## 二、最小差值生成树（Code02_MinimumDifference1）

**题意**：洛谷 P4234。求所有生成树中「最大边权 − 最小边权」的最小值。

**核心思想**：边按权值升序扫，用 LCT 维护一棵「当前边集合的 MST」——新边成环就把**环上最小的那条边**踢掉。再拿一个指针 `first` 指向当前还在树里的最小边，当树里刚好有 `n-1` 条边时，`ew[i] - ew[first]` 就是一个候选答案。

**关键代码**：

```cpp
static int compute() {
    sort(1, m);
    int edgeCnt = 0, first = 1, ans = INT_MAX;
    for (int i = 1; i <= m; i++) {
        int x = ex[i], y = ey[i];
        if (x == y) {
            removed[i] = true;                    // 自环直接扔
        } else {
            makeroot(x);
            if (findroot(y) != x) {               // 不连通，直接加
                link(x, n + i); link(y, n + i); edgeCnt++;
            } else {                              // 成环，踢掉环上最小边
                split(x, y);
                int pre = minEdge[y];
                cut(ex[pre], n + pre); cut(ey[pre], n + pre);
                link(x, n + i); link(y, n + i);
                removed[pre] = true;
            }
        }
        while (removed[first]) first++;           // 跳过已经被踢掉的边
        if (edgeCnt == n - 1) ans = min(ans, ew[i] - ew[first]);
    }
    return ans;
}
```

**为什么踢最小边**：当前窗口是「最大边固定为 `ew[i]`」，要让差值最小就得让树里的最小边尽量大；成环时踢掉最小的那条，正好保住「最小边最大」这个性质。

**复杂度**：`O(m log(n+m))`。

**易错点**：

- 自环要单独判，否则 `makeroot(x); findroot(y)` 会返回连通，白走一次 splay。
- `first` 指针是单调往右的，不能每轮重扫，否则退化成 `O(m²)`。
- 答案初始化成 `INT_MAX`，输出前不用特判，题目保证有解。

---

## 三、魔法森林（Code03_MagicForest1）

**题意**：洛谷 P2387。每条边有两个权值 `a`、`b`，求一条 `1 → n` 的路径，使路径上 `max(a) + max(b)` 最小。

**核心思想**：把边按 `a` 升序排序，一条一条往里加，LCT 维护「以 `b` 为边权的 MST」。加完第 `i` 条边后，若 `1` 与 `n` 连通，就查 MST 上 `1→n` 路径的 `max b`，用 `ea[i] + maxb` 更新答案。`i` 是当前路径上 `a` 的最大值。

**关键代码**：

```cpp
static int compute() {
    sort(1, m);                                   // 按 a 升序
    int ans = INF;
    for (int i = 1; i <= m; i++) {
        int x = ex[i], y = ey[i];
        if (x != y) {
            makeroot(x);
            if (findroot(y) != x) {
                link(x, n + i); link(y, n + i);
            } else {
                split(x, y);
                int pre = maxbEdge[y];            // 环上 b 最大的边
                if (eb[i] < eb[pre]) {            // 新边 b 更小才替换
                    cut(ex[pre], n + pre); cut(ey[pre], n + pre);
                    link(x, n + i); link(y, n + i);
                }
            }
        }
        makeroot(1);
        if (findroot(n) == 1) {
            split(1, n);
            ans = min(ans, ea[maxaEdge[n]] + eb[maxbEdge[n]]);
        }
    }
    return ans == INF ? -1 : ans;
}
```

**注意这是路径问题不是生成树问题**：答案取的是 `1→n` 这条树上路径的 `max a + max b`，`maxaEdge` 记路径上 `a` 最大的边、`maxbEdge` 记 `b` 最大的边，两者未必是同一条边。

**复杂度**：`O(m log(n+m))`。

**易错点**：

- `ew` 在这题里被拆成 `ea`、`eb` 两个数组，`up()` 要同时维护 `maxaEdge`、`maxbEdge` 两套，别只写一套。
- 替换条件是 `eb[i] < eb[pre]`，不是 `<=`，相等时替换纯属白折腾。
- 当前边集不连通（`1` 与 `n` 不同根）时不能算答案。

---

## 四、温暖会指引我们前行（Code04_Warmth1）

**题意**：洛谷 P6664。三种命令：`find e x y t l` 加入编号 `e` 的边（端点 `x,y`、温度 `t`、长度 `l`）；`change e l` 把边 `e` 的长度改成 `l`；`move x y` 询问当前「按温度最大生成森林」里 `x→y` 路径的长度和，不连通输出 `-1`。

**核心思想**：这是**动态最大生成树**。边权是温度 `t`，维护「温度最大的生成森林」，路径上的长度和跟温度的排序无关，所以长度只在 `up()` 里做加和，温度负责决定谁进树。

**关键代码**：

```cpp
static void addEdge(int e) {
    int x = ex[e], y = ey[e];
    makeroot(x);
    if (findroot(y) != x) {                       // 不连通，直接加
        link(x, n + e); link(y, n + e);
    } else {
        split(x, y);
        int p = mintEdge[y];                      // 环上温度最小的边
        if (et[e] > et[p]) {                      // 新边更暖才替换
            cut(ex[p], n + p); cut(ey[p], n + p);
            link(x, n + e); link(y, n + e);
        }
    }
}

static void change(int e, int l) {                // 只改长度，树结构不动
    splay(n + e);
    el[e] = l;
    up(n + e);
}
```

`query` 就是 `makeroot(x)`、查根、`split(x,y)` 后返回 `sum[y]`。

**复杂度**：每次操作 `O(log(n+m))`。

**易错点**：

- `et[0] = INF` 当哨兵，查询/比较时「没有边」的情况才不会选错。
- `change` 只 `splay(n+e)` 然后 `up`，**不能**重新 `link`，否则树结构被改坏。
- `mintEdge` 维护的是温度最小，`up()` 里比较的是 `et`，长度 `el` 只累加进 `sum`，两套信息别串。
- 输入是字符串命令，C++ 用 `cin >> string` 判首字母即可（`find`/`move`/`change` 首字符不冲突）。

---

## 五、严格次小生成树（Code05，四个版本）

**题意**：洛谷 P4180。求边权和严格大于最小生成树的、最小的那个生成树权和。图可能有自环。

**核心思想**：先 Kruskal 求出 MST，再枚举每条非树边 `(u,v,w)`，把它塞进 MST 形成环，环上必须换掉一条边：如果环上最大边 `< w` 就换最大边；如果最大边 `== w`（说明换掉后权值和不变，不「严格」），就换**严格次大**边。答案 = `MST 权和 + min(w - 被换掉的边)`。

**四个版本的区别只在「怎么判 `u、v` 已连通」**：

- `Code05_StrictSecondMinimum1/2`：用 LCT 的 `findroot` 判连通。LCT 常数大，`m = 3×10^5` 时会卡常，是作者用来对比的版本。
- `Code05_StrictSecondMinimum3/4`：用**并查集**判连通，LCT 只负责维护 `max1`/`max2`。这是正式提交版。

**关键代码**（`up()` 同时维护最大和严格次大，并查集版）：

```cpp
static void up(int x) {
    int l = ls[x], lmax1 = max1[l], lmax2 = max2[l];
    int r = rs[x], rmax1 = max1[r], rmax2 = max2[r];
    if (lmax1 > rmax1) {
        max1[x] = lmax1; max2[x] = max(rmax1, lmax2);
    } else if (rmax1 > lmax1) {
        max1[x] = rmax1; max2[x] = max(lmax1, rmax2);
    } else {
        max1[x] = lmax1; max2[x] = max(lmax2, rmax2);
    }
    int v = x <= n ? -INF : ew[x - n];
    if (v > max1[x]) { max2[x] = max1[x]; max1[x] = v; }
    else if (v < max1[x] && v > max2[x]) max2[x] = v;
}
```

主循环里判连通改成：

```cpp
int fx = find(x), fy = find(y);
if (fx != fy) {
    father[fx] = fy;
    max1[n + i] = w; max2[n + i] = -INF;
    link(x, n + i); link(y, n + i);
    sum += w;
} else {
    split(x, y);
    int v1 = max1[y], v2 = max2[y];
    if (w > v1) minAdd = min(minAdd, w - v1);
    else if (w == v1 && v2 != -INF) minAdd = min(minAdd, w - v2);
}
```

**复杂度**：`O(m log(n+m))`。

**易错点**：

- 「严格次大」必须是**小于**最大值的值，`up()` 里 `v == max1[x]` 时不能更新 `max2`，否则会把相等的边当成次大。
- `max2` 初始化为 `-INF`，当环上所有边都和 `w` 相等时没有合法替换，`v2 == -INF` 要跳过。
- 自环要跳过（`x == y`），否则会在连通性判断里出岔子。
- 并查集版里并查集只用来判「这条边能不能进树」，LCT 的 `link` 仍然要照做——两边状态必须同步。

---

## 六、变化的道路（Code06_ChangingRoads1）

**题意**：洛谷 P4319。`n` 个点先给一棵始终存在的树，另有 `m` 条只在 `[l, r]` 天存在的道路（边权是过路费，同一天只收一次）。求每天从 `1` 号点出发遍历所有点的最小总费用 `+ 1`，天数固定 32766。

**核心思想**：**线段树分治 + 可撤销 LCT**。把每条边的存在区间挂到时间线段树上（一条边会被拆成 `O(log D)` 段），然后 DFS 这棵线段树：进入节点就把挂在这里的边加进 LCT 维护的 MST，出来时按记录**回滚**。走到叶子节点时 LCT 里的 MST 权和就是那一天的答案。

**关键代码**：

```cpp
// 尝试把第 e 条边加入当前最小生成树，并把操作压栈以便回滚
static void addEdge(int e) {
    int x = ex[e], y = ey[e];
    makeroot(x);
    if (findroot(y) != x) {
        link(x, n + e); link(y, n + e);
        backup(e, 1); mstSum += ew[e];
    } else {
        split(x, y);
        int pre = maxEdge[y];                     // 环上最大边
        if (ew[pre] > ew[e]) {
            cut(ex[pre], n + pre); cut(ey[pre], n + pre);
            backup(pre, 2); mstSum -= ew[pre];
            link(x, n + e); link(y, n + e);
            backup(e, 1); mstSum += ew[e];
        }
    }
}

static void dfs(int l, int r, int i) {
    int tmp = opsize;
    for (int k = head[i]; k != 0; k = nxt[k]) addEdge(to[k]);
    if (l == r) ans[l] = mstSum;
    else {
        int mid = (l + r) >> 1;
        dfs(l, mid, i << 1);
        dfs(mid + 1, r, i << 1 | 1);
    }
    while (opsize > tmp) undo();                  // 回溯：把这一段加过的边全撤掉
}
```

**回滚怎么做**：LCT 的 `link`/`cut` 本身是可逆的，但 MST 里「谁替换了谁」会变，所以 `backup(edge, type)` 记下「这次是加了边还是删了边」，`undo` 按 `type` 反向操作，`mstSum` 加减同步。

**复杂度**：`O((n + m log D) log(n + m))`，`D = 32766`。

**易错点**：

- `mstSum` 初值 1（题目要求 `+1`），从 0 开始会整体差 1。
- 天数固定 32766，`MAXD = 32767`，线段树按 `1..32766` 建，别写成按 `m` 建。
- 常驻的 `n-1` 条树边区间是 `[1, 32766]`，要一起挂进线段树，不能想当然直接 `link`。
- 回滚必须回滚到进入时的 `tmp` 位置，不能只撤一条。

---

## 七、城市建设（Code07_CityConstruction1）

**题意**：洛谷 P3206。`n` 个点 `m` 条无向边，`q` 次把第 `e` 条边的边权改成 `w`，每次修改后输出当前最小生成树的边权和。图保证连通。

**核心思想**：和第六题一个模子——**线段树分治 + 可撤销 LCT**，只是把「时间轴」换成「修改序号」。每条边每被改一次就产生一个「版本」，这个版本从「上次修改之后」一直活到「下次修改之前」，于是每条边被拆成若干段挂在修改序号线段树上，DFS 到叶子 `i` 时的 `mstSum` 就是第 `i` 次修改后的答案。

**关键代码**（把第 `i` 个版本的边挂到区间上）：

```cpp
static void rangeAddEdge(int i, int e) {
    if (l[i] > r[i]) return;
    add(l[i], r[i], e, 1, q, 1);                  // 边 e 在 [l[i], r[i]] 这段时间里生效
}

static void add(int jobl, int jobr, int jobe, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {                 // 完全覆盖，挂在这个节点上
        to[++cnt] = jobe; nxt[cnt] = head[i]; head[i] = cnt;
        return;
    }
    int mid = (l + r) >> 1;
    if (jobl <= mid) add(jobl, jobr, jobe, l, mid, i << 1);
    if (jobr > mid) add(jobl, jobr, jobe, mid + 1, r, i << 1 | 1);
}
```

`addEdge`/`undo` 与第六题完全一致，`dfs` 到叶子写 `ans[l] = mstSum`。

**为什么 java 版过不了**：`m、q ≤ 5×10^4`，线段树分治的节点数是 `O(q)`，每个节点都要做几次 LCT 操作，java 的常数直接 TLE；换成 C++ 后同样的逻辑能过。

**复杂度**：`O((m + q log q) log(n + m))`。

**易错点**：

- 修改的边号是**原始 `1..m`**，而 LCT 里用的是新版本号 `n+cnte`，`changeEdge[i]` 存的是原始边号，别混。
- `prepare()` 里要先处理「每个原始边最后一次修改之后」的区间，容易漏掉尾巴。
- 调用 `rangeAddEdge` 时 `l[i] > r[i]` 表示这个版本一天都没活，直接跳过。
- `q` 是修改次数，线段树按 `1..q` 建，不是 `1..m`。

---

## C++ 移植要点

- **类名照留**：`public class Code01_WaterManager1` 原样保留成 `struct Code01_WaterManager1`，方便和 java 一一对照。
- **数组全放全局**：`MAXN` 到 `2*(n+m) ≈ 6×10^5` 级别，`int` 数组动辄几 MB，绝不能放函数栈上；这里用 `inline static int a[MAXN]` 放在类里，等价于全局。
- **`int[]` 一律用裸数组**：题目里全是定长 `MAXN`，用 `vector` 反而要 `resize`、还可能越界，保持 java 的数组写法最稳。
- **`long` 映射**：java 的 `long` 全部转成 `long long`，`key(x,y)` 这种拼 id 的地方必须 `(long long) a << 32`。
- **`>>>` 没用到**：这一集全是正的边权、点号，没有无符号右移；但 `>>` 用在 `(l + r) >> 1` 上都是非负数，安全。
- **手撸快排保留**：`sort(int l, int r)` 是原作者的写法，递归深度 `O(log m)`，不用改迭代。
- **`HashMap<Long,Integer>` → `unordered_map<long long,int>`**：只有第一题用到，键是拼出来的 `(u,v)`，用 `operator[]` 读写即可。
- **输入输出**：原 java 用自定义 `FastReader`，C++ 用 `ios::sync_with_stdio(false)` + `cin` 就够（读入量 `O(m+q)`）。

## 正确性验证

六个题、16 个 cpp 全部 `g++ -std=c++17 -Wall -O2` 编译通过，**0 warning 0 error**。此外写了随机对拍（`test203.py`）：每道题生成小规模随机数据，用暴力解（枚举生成树 / 枚举路径 / 逐天跑 Kruskal / 维护最大生成森林后求路径和）当标准答案，和 16 个可执行文件逐一对比。

- `Code01_*`（水管局长）：200 组，暴力按 Kruskal 求最小瓶颈路
- `Code02_*`（最小差值生成树）：200 组，暴力枚举全部生成树取 `max-min`
- `Code03_*`（魔法森林）：200 组，暴力枚举 `1→n` 所有简单路径
- `Code04_*`（温暖）：200 组，暴力按温度降序重建最大生成森林再求路径和
- `Code05_*`（严格次小生成树）：4 个文件各 200 组，暴力枚举生成树取严格次小
- `Code06_*`（变化的道路）：各 3 组，暴力对 32766 天逐天跑 Kruskal
- `Code07_*`（城市建设）：200 组，暴力每次修改后重跑 Kruskal

全部通过。`_2`/`_4` 的 C++ 版和对应 java 转写版结果完全一致，说明两版逻辑等价。

## 本集小结

LCT 维护边权的唯一法门是「边化成点」：第 `i` 条边变成一个点 `n+i`，点权就是边权，这样 `split(x, y)` 之后路径上的最值、和值就直接可查。剩下的全是套路组合：时光倒流把删边变加边、按权排序维护 MST、`max1/max2` 维护严格次大、线段树分治 + 回滚处理「区间内存在」的边。判连通能用并查集就别用 LCT，常数差得不是一点半点。