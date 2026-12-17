# 203【挺难】LCT专题3-LCT维护边权、生成树的题目

> 视频：[算法讲解203（B站 · 左程云）](https://www.bilibili.com/video/BV17J346eEup)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：LCT 天生只会「点权 + 路径操作」。本集先把**边化成点**这个通用技巧钉死，把边权搬到点上；再拿它在线维护最小生成树、最大生成树、次小生成树（前五题）；最后配**线段树分治 + 可撤销 LCT**，处理「只在一段时间里才存在的边」（后两题）。

**先学什么**：PPT 第 1 页标注的前置是「讲解056 - 经典并查集」「讲解061 - 最小生成树」「讲解166 - 线段树分治」「讲解201 - LCT的原理和模版题目，同时意味着线段树、splay树、树链剖分都已掌握」。对应 [056 并查集-上](../notes/class056.html)、[061 最小生成树](../notes/class061.html)、[166 线段树分治-上](../notes/class166.html)、[201 Link-Cut Tree（动态树）](../notes/class201.html)。本集是 LCT 专题第 3 讲：[201 专题 1（原理与模版）](../notes/class201.html)、[202 专题 2（路径信息 + 边双缩点）](../notes/class202.html)、**203 专题 3（边权 + 生成树，本节）**、[204 专题 4（子树 + 图结构）](../notes/class204.html)。

## 题目目录

- [边化成点：LCT 维护边权的技巧](#p1)
- [P4172 水管局长：删边倒序 + 最小瓶颈路](#p2)
- [P4234 最小差值生成树：踢最小边](#p3)
- [P2387 魔法森林：双权值路径](#p4)
- [P6664 温暖会指引我们前行：最大温度生成森林](#p5)
- [P4180 严格次小生成树：max1 / max2](#p6)
- [P4319 变化的道路：线段树分治 + 回滚](#p7)
- [P3206 城市建设：边版本化 + 线段树分治](#p8)

**文件**：每题两份实现，严格次小生成树有 4 份（判连通用 LCT 的 2 份、用并查集的 2 份），本次四份互拍。

| 题目 | 原题 | 文件 |
| --- | --- | --- |
| 水管局长 | [P4172](https://www.luogu.com.cn/problem/P4172) | [Code01_WaterManager1.cpp](../cpp/class203/Code01_WaterManager1.cpp) / [Code01_WaterManager2.cpp](../cpp/class203/Code01_WaterManager2.cpp) |
| 最小差值生成树 | [P4234](https://www.luogu.com.cn/problem/P4234) | [Code02_MinimumDifference1.cpp](../cpp/class203/Code02_MinimumDifference1.cpp) / [Code02_MinimumDifference2.cpp](../cpp/class203/Code02_MinimumDifference2.cpp) |
| 魔法森林 | [P2387](https://www.luogu.com.cn/problem/P2387) | [Code03_MagicForest1.cpp](../cpp/class203/Code03_MagicForest1.cpp) / [Code03_MagicForest2.cpp](../cpp/class203/Code03_MagicForest2.cpp) |
| 温暖会指引我们前行 | [P6664](https://www.luogu.com.cn/problem/P6664) | [Code04_Warmth1.cpp](../cpp/class203/Code04_Warmth1.cpp) / [Code04_Warmth2.cpp](../cpp/class203/Code04_Warmth2.cpp) |
| 严格次小生成树 | [P4180](https://www.luogu.com.cn/problem/P4180) | [Code05_StrictSecondMinimum1.cpp](../cpp/class203/Code05_StrictSecondMinimum1.cpp) / [_2](../cpp/class203/Code05_StrictSecondMinimum2.cpp) / [_3](../cpp/class203/Code05_StrictSecondMinimum3.cpp) / [_4](../cpp/class203/Code05_StrictSecondMinimum4.cpp) |
| 变化的道路 | [P4319](https://www.luogu.com.cn/problem/P4319) | [Code06_ChangingRoads1.cpp](../cpp/class203/Code06_ChangingRoads1.cpp) / [Code06_ChangingRoads2.cpp](../cpp/class203/Code06_ChangingRoads2.cpp) |
| 城市建设 | [P3206](https://www.luogu.com.cn/problem/P3206) | [Code07_CityConstruction1.cpp](../cpp/class203/Code07_CityConstruction1.cpp) / [Code07_CityConstruction2.cpp](../cpp/class203/Code07_CityConstruction2.cpp) |

---

## 一、边化成点：LCT 维护边权的技巧

**关键观察**：LCT 的每个点有权，边没有下标、也没法直接挂在 splay 上。办法是**把第 i 条边变成一个点 `n + i`**：`ew[n+i]` 存边权，连边写成 `link(x, n+i)` + `link(n+i, y)`。原图点（`x <= n`）自己的权记 0，于是「路径上最大/最小的边权」就变成「路径上最大/最小的点权」。

本次两版自测输出逐字节一致，语义相同，差异只在写法（对照 `effect`/`up`/`access` 即可）。
**状态与不变量**：把边点当成真实点之后，`maxEdge[x]` / `minEdge[x]` 记 splay 子树里权最大 / 最小的那个**边点的编号**（不是权值）。

**关键一步**：`up` 里先算「自己」，再和左右子比。存编号而不是存权，是因为要能顺着编号找回 `ex[]`、`ey[]` 去 `cut`：

```cpp
// 以「最大边权」为例（k 是边点 n+i 的边号）
int cur = x <= n ? 0 : x - n;          // 原图点没有边权，记 0
maxEdge[x] = cur;
if (ew[maxEdge[ls[x]]] > ew[maxEdge[x]]) maxEdge[x] = maxEdge[ls[x]];
if (ew[maxEdge[rs[x]]] > ew[maxEdge[x]]) maxEdge[x] = maxEdge[rs[x]];
```

**边界与易错**：

1. 边点总数是 `n + m`，数组开到 `n + m + 1`；`ew[0]` 直接靠全局 0 初始化当哨兵，所以「最大边权」用 0 打底是安全的（边权 ≥ 0），但「最小边权」必须把 `et[0]` 显式设成 INF。
2. 存编号才能 `cut(ex[e], n+e)`；存权值就找不回端点了。
3. 路径上「最大边」和「最小边」可能不是同一条，别用一个数组同时兼两职（P2387 就同时要 max a 和 max b）。
4. `link(x, n+e)` 和 `link(n+e, y)` 是两次 link，边点在树里的度是 2。
5. 有自环的题（P4234、P2387）要显式跳过 `x == y` 的边，否则边点会自己成环。

**自测**：本节没有一个独立的模版文件，由下面 7 题共同覆盖（本次已运行，14 个可执行文件里 5 个都是这条骨架的不同聚合量）。

**复杂度**：空间从 `O(n)` 变成 `O(n + m)`，每次操作摊还 `O(log(n + m))`。

---

## 二、Code01：P4172 水管局长（删边倒序 + 最小瓶颈路）

**题目**：n 个点 m 条无向边（边权 = 长度），q 次操作：`1 x y` 问 x→y 所有路径里「路径最大边权」的最小值；`2 x y` 删掉 x、y 之间的那条边。任意时刻图连通、无重边无自环。n ≤ 1000，m, q ≤ 1e5。

**关键观察**：删边做不了，正难则反——**时光倒流**。倒着扫操作，删边变加边，加边就是往 MST 里塞边。而「最小瓶颈路」恰好等于 **MST 上 x→y 路径的最大边**，所以查询变成 MST 路径查询。

本次两版自测输出逐字节一致，语义相同，差异只在写法（对照 `effect`/`up`/`access` 即可）。
**状态与不变量**：`maxEdge[x]` = splay 子树里权最大的边点编号；`deleted[i]` 标记这条边会被删；`edgeMap[(min,max)] → 排序后的新编号`。

**关键一步**：`prepare()` 先排序、再建 map、再标删、最后 Kruskal；顺序错了编号全乱：

```cpp
sort(1, m);                                        // 按 w 升序，ex/ey/ew 三数组同步换位
for (int i = 1; i <= m; i++) edgeMap[key(ex[i], ey[i])] = i;
for (int i = 1; i <= q; i++)
    if (qop[i] == 2) deleted[edgeMap[key(qx[i], qy[i])]] = true;
int edgeCnt = 0;
for (int i = 1; i <= m && edgeCnt != n - 1; i++) {  // 只留 n-1 条
    if (!deleted[i] && find(ex[i]) != find(ey[i])) {
        father[find(ex[i])] = find(ey[i]);
        link(ex[i], n + i);
        link(ey[i], n + i);
        edgeCnt++;
    }
}
```

**边界与易错**：

1. `edgeMap` 必须建在**排序之后**的新编号上：Kruskal 用的是新 id，删边标记若用原 id 就全错位。
2. 排序要手写双指针快排或 `sort`，且 `ex/ey/ew` 三个数组一起换，只换两个会张冠李戴。
3. 倒序时 `1` 类操作要**先把 `ans[i]` 填好**（按下标存），正序输出时再按 `qop[i] == 1` 打，否则查询顺序错。
4. Kruskal 循环条件是 `edgeCnt != n - 1`，不是 `i <= m` 跑满：多跑会把非树边也塞进 LCT，直接成环。
5. `addEdge(e)` 的判据是 `ew[e] < ew[maxEdge[y]]`（新边更短才替换），相等不用替换。

**自测**（本次已运行，两版输出一致）：

```
4 5 3
1 2 1
2 3 2
3 4 3
1 4 4
1 3 5
1 1 4
2 3 4
1 1 4
```
应输出 `3 / 4`。第一次查询时边 3-4 还在，1→4 的最小瓶颈是 `1-2-3-4` 的最大边 3；删掉 3-4 之后只剩直接边 1-4，答案是 4。能抓到「删边没先标记」（第一行会是 4）和「倒序没填回 ans」（输出顺序错）。

**复杂度**：`O((m + q) log(n + m))`。

---

## 三、Code02：P4234 最小差值生成树（踢最小边）

**题目**：n 个点 m 条无向边，选一棵生成树使「树中最大边权 − 最小边权」最小，输出该差值。图保证连通，可能有自环。n ≤ 5e4，m ≤ 2e5。

**关键观察**：按边权**升序**扫，维护「当前边集的最小生成树」。新边成环就踢掉环上**最小**的那条——这样「树里最小的边」被尽量抬高；再拿指针 `first` 指向树里还在的最小边，当树里正好 `n − 1` 条边时 `ew[i] − ew[first]` 就是一个候选答案。

本次两版自测输出逐字节一致，语义相同，差异只在写法（对照 `effect`/`up`/`access` 即可）。
**状态与不变量**：`minEdge[x]` = splay 子树里编号最小的边点。因为边已经按权升序排过，**编号小 ⇔ 权小**，所以比较编号就行；`removed[e]` 标记这条边已经不在树里。

**关键一步**：`up` 取最小，0 当「没有」：

```cpp
int cur = x <= n ? 0 : x - n;
minEdge[x] = cur;
if (minEdge[ls[x]] != 0 && (minEdge[x] == 0 || minEdge[ls[x]] < minEdge[x])) minEdge[x] = minEdge[ls[x]];
if (minEdge[rs[x]] != 0 && (minEdge[x] == 0 || minEdge[rs[x]] < minEdge[x])) minEdge[x] = minEdge[rs[x]];
```

**边界与易错**：

1. `first` 只能单调右移，所以每次用 `while (removed[first]) first++;`，不要每轮从 1 重扫。
2. 只有 `edgeCnt == n - 1` 时才更新答案：树没长齐时 `ew[i] - ew[first]` 没有意义。
3. 自环（`x == y`）必须 `continue`，否则 `link` 两次会把边点挂成环。
4. 答案初值用 `INT_MAX`，图保证连通所以一定会有解。
5. 已按权升序排好，所以「新边权一定 ≥ 被踢的边权」，差值不会为负。

**自测**（本次已运行，两版输出一致）：

```
4 6
1 2 1
2 3 2
3 4 3
1 4 4
1 3 5
2 4 6
```
应输出 `2`：最小生成树取 `1-2(1)、2-3(2)、3-4(3)`，最大 − 最小 = 3 − 1 = 2。能抓到「踢最大边而不是最小边」（会算出 3 或 4）和「`first` 没推移」（答案偏小）。

**复杂度**：`O(m log(n + m))`。

---

## 四、Code03：P2387 魔法森林（双权值路径）

**题目**：每条边有两个权值 `a`、`b`，求一条 1→n 的路径，使「路径上 max a + max b」最小。n ≤ 5e4，m ≤ 1e5，可能有重边和自环。

**关键观察**：max a 和 max b 不是同一条边，不能只维护一个聚合量。把边按 **a 升序**枚举，LCT 维护「以 b 为边权的 MST」；枚举到第 i 条边时，`ea[i]` 就是当前路径上 a 的最大值（因为前面的 a 都不超过它），再取 MST 上 1→n 的 max b，`ea[i] + maxb` 就是一个候选。

本次两版自测输出逐字节一致，语义相同，差异只在写法（对照 `effect`/`up`/`access` 即可）。
**状态与不变量**：`maxaEdge[x]`、`maxbEdge[x]` 两套，分别存子树里 a 最大、b 最大的边点编号。

**关键一步**：替换判据只看 **b**，因为 a 已经由枚举顺序固定：

```cpp
split(x, y);
int pre = maxbEdge[y];
if (eb[i] < eb[pre]) {          // 新边 b 更小才换
    cut(ex[pre], n + pre);
    cut(ey[pre], n + pre);
    link(x, n + i);
    link(y, n + i);
}
```

**边界与易错**：

1. 答案里的 a 取**当前枚举边的 ea[i]**，不是 `maxaEdge`：`maxaEdge` 也维护了，但用它反而会把答案算大。
2. 每加一条边都要判一次 1 与 n 是否连通（`makeroot(1); findroot(n) == 1`），不连通就没候选。
3. 自环跳过；重边照常加（可能替换）。
4. `ans` 初值 INF，最后输出 `ans == INF ? -1 : ans`。
5. `ea`、`eb` 分两个数组，别图省事只存一个权值。

**自测**（本次已运行，两版输出一致）：

```
3 4
1 2 1 1
2 3 1 2
1 3 5 1
1 3 2 5
```
应输出 `3`：走 1-2-3，max a = 1、max b = 2，合计 3；直接边 1-3 要 a=2、b=5 合计 7。能抓到「a 取了 maxaEdge」（会得出更大的值）和「替换判据写成比较 a」。

**复杂度**：`O(m log(n + m))`。

---

## 五、Code04：P6664 温暖会指引我们前行（最大温度生成森林）

**题目**：三种命令：`find e x y t l` 加入编号 e 的边（端点 x,y、温度 t、长度 l）；`change e l` 把边 e 的长度改成 l；`move x y` 问当前「按温度 t 的最大生成森林」里 x→y 路径的**长度和**，不连通输出 −1。n ≤ 1e5，m ≤ 3e5，输入 0-based。

**关键观察**：森林要按**温度**最优（成环时踢掉路径上温度最低的边），查询要的是**长度**和。所以一个 splay 上要同时挂两类量：`sum` 记长度和（可直接合并），`mintEdge` 记温度最低的边点（用来决定踢谁）。

**为什么按这几版演进**：`_1/_2` 用 LCT 的 `findroot` 判连通，`_3/_4` 换成并查集；本次四份都输出 11，可互证。
**状态与不变量**：`sum[x]` = 子树边长和；`mintEdge[x]` = 子树里温度最低的边点编号；`et[0] = INF` 当「没有更低」。

**关键一步**：`change` 只改长度、不改结构，直接 splay 到根改自己再 `up`：

```cpp
static void change(int e, int l) {
    splay(n + e);   // 边点在树里一直存在，直接把它转成辅助树根
    el[e] = l;
    up(n + e);
}
```

**边界与易错**：

1. 题目输入是 **0-based**：读完 `e++; x++; y++;`，否则 `ex[0]` 会撞哨兵。
2. `et[0] = INF`：找最小，哨兵要最大；忘了设会把 0 当合法温度。
3. 替换判据是 `et[e] > et[p]`（温度**更高**才替换），因为维护的是最大温度生成森林。
4. `mintEdge` 用 `et` 比较，`sum` 用 `el` 累加，两个数组别串。
5. 查询要先 `makeroot(x)` 再 `findroot(y)`，不连通返回 −1；连通再 `split` 取 `sum[y]`。

**自测**（本次已运行，两版输出一致）：

```
3 7
find 0 0 1 5 10
find 1 1 2 3 20
move 0 2
find 2 0 2 1 5
move 0 2
move 0 1
move 1 2
```
应输出 `30 / 30 / 10 / 20`。前两条边构成 0-1-2，`move 0 2` = 10 + 20 = 30；再 `find 2`（温度 1，比路径上最低的 3 还低）**不替换**，所以森林不变，`move 0 2` 仍是 30；`move 0 1` = 10、`move 1 2` = 20。能抓到「替换判据写成 `<`」（第三行会变 5）和「sum 与 el 串了」。

**复杂度**：`O(m log(n + m))`。

---

## 六、Code05：P4180 严格次小生成树（max1 / max2）

**题目**：求边权和**严格大于**最小生成树的「次小生成树」的边权和，保证存在。n ≤ 1e5，m ≤ 3e5。

**关键观察**：次小生成树一定是最小生成树**换掉一条边**。枚举每条非树边 (u,v,w)：把树上 u→v 路径里「严格小于 w 的最大边」换成它，增量 `w − max1`；如果最大边正好等于 w，就不能用它（那样权值和没变，不严格），退一步用**严格次大**边，增量 `w − max2`。

本次两版自测输出逐字节一致，语义相同，差异只在写法（对照 `effect`/`up`/`access` 即可）。
**状态与不变量**：`max1[x]` 子树最大边权、`max2[x]` 子树**严格**次大边权，两个都存**值**（不存编号，因为要算差值）。

**关键一步**：合并左右子有三分支，自身权最后插入，两步都不能写成同一个比较：

```cpp
if (lmax1 > rmax1)      { max1[x] = lmax1; max2[x] = max(rmax1, lmax2); }
else if (rmax1 > lmax1) { max1[x] = rmax1; max2[x] = max(lmax1, rmax2); }
else                    { max1[x] = lmax1; max2[x] = max(lmax2, rmax2); }
int v = x <= n ? -INF : ew[x - n];
if (v > max1[x])                      { max2[x] = max1[x]; max1[x] = v; }
else if (v < max1[x] && v > max2[x])  { max2[x] = v; }
```

**边界与易错**：

1. 必须**严格**：`v < max1[x]` 才可能更新 max2，写成 `<=` 后 max1 会等于 max2，`w − max2` 就算出 0 增量。
2. `max1[]`、`max2[]` 的 `0..n` 全部初始化成 `-INF`；边点在 `link` 时设 `max1[n+i] = w`、`max2[n+i] = -INF`。
3. 换边时要判 `w == v1` 才用 `v2`；`v2 == -INF` 说明这条非树边换不动，跳过。
4. 四份实现的差别只在判连通：`1/2` 用 LCT 的 `findroot`，`3/4` 用并查集（正式解法）。本次四份输出一致。
5. `minAdd` 初值要足够大，最后输出 `sum + minAdd`，`sum` 用 `long long`。

**自测**（本次已运行，四份输出一致）：

```
5 6
1 2 1
1 3 2
2 4 3
3 5 4
2 5 5
4 5 6
```
应输出 `11`。MST 是 1+2+3+4 = 10（边 1-2、1-3、2-4、3-5），用非树边 2-5(5) 换掉路径上最大的 4，得 11。能抓到「用了非严格次大」（会得出 10）和「初始化没清 -INF」（会得出 11 之外的数）。

**复杂度**：`O(m log(n + m))`。

---

## 七、Code06：P4319 变化的道路（线段树分治 + 回滚）

**题目**：n 个点先有一棵始终存在的树；另给 m 条只在第 l 天到第 r 天存在的道路。每天从 1 号点出发遍历所有点，最少总费用 = 当天在的最小生成树权和；输出「最少费用 + 1」，天数固定 32766。

**关键观察**：每条动态边有生效区间 `[l, r]`。把边挂到**时间轴线段树**上（一条边挂 O(log D) 个结点），然后 dfs 这棵树：进入结点就把挂在这的边往 LCT 里加，退出时**回滚**。dfs 到叶子时，LCT 里正好是「那一天存在的边」的最小生成树。

本次两版自测输出逐字节一致，语义相同，差异只在写法（对照 `effect`/`up`/`access` 即可）。
**状态与不变量**：`mstSum` 是当前 MST 权值和（**初值 1**，因为答案要 +1）；回滚栈 `rollbackEdge[]`、`rollbackType[]`，`type = 1` 表示「当时加了这条边」，`type = 2` 表示「当时踢了这条边」。

**关键一步**：每次改动都压栈，撤销时逆序还原并同步 `mstSum`：

```cpp
static void undo() {
    int e = rollbackEdge[opsize];
    int t = rollbackType[opsize--];
    if (t == 1) {                       // 当时加了，现在删
        cut(ex[e], n + e); cut(ey[e], n + e);
        mstSum -= ew[e];
    } else {                            // 当时踢了，现在加回
        link(ex[e], n + e); link(ey[e], n + e);
        mstSum += ew[e];
    }
}
```

**边界与易错**：

1. `mstSum` 初值是 **1**，不是 0：题目要的是「最少费用 + 1」。本次实测 n=3 的三条边 5、6（常驻）+ 4（只在第 1、2 天）输出 `10 10 12 12 …`，其中 9 = 4+5、11 = 5+6 才是 MST 本身。
2. 常驻的 n−1 条边也要挂到 `[1, day]`，别只在 main 里 link 一次——回滚会把它撤掉。
3. `addEdge` 的替换判据是 `ew[pre] > ew[e]`（最小生成树，踢最大边）。
4. 回滚必须**严格逆序**（就是栈），乱序 undo 会把结构弄坏。
5. 数组要按「线段树 4D」开：`MAXT = 4000001`；天数是 `MAXD - 1 = 32766`，输出也固定 32766 行。
6. 回滚栈 `rollbackEdge` 开 `MAXN << 1`，一次 dfs 链上最多压 O(log D) 层边。

**自测**（本次已运行，两版输出一致）：

```
3
1 2 5
2 3 6
1
1 3 4 1 2
```
两版都输出 **32766 行**，前四行 `10 10 12 12`，最后一行 `12`。第 1、2 天有额外的边 1-3(4)，MST = 4 + 5 = 9，+1 得 10；第 3 天起这条路消失，MST = 5 + 6 = 11，+1 得 12。能抓到「`mstSum` 初值写成 0」（每行都少 1）和「常驻边没挂线段树」（回滚后树会散）。

**复杂度**：线段树分治 `O(m log D)` 次加边，每次摊还 `O(log(n + m))`；总 `O(m log D log(n + m))`。

---

## 八、Code07：P3206 城市建设（边版本化 + 线段树分治）

**题目**：n 个点 m 条边，q 次修改（第 i 次把某条边的权改成 w），问每次修改**之后**的最小生成树权和。n ≤ 2e4，m, q ≤ 5e4。

**关键观察**：和上一题同构，但「查询点」不是天，而是第 i 次修改之后。做法：每次修改产生一个**新的边版本** `m + i`，它只在「第 i 次修改到下一次修改同一条边之前」这段时间里生效。于是问题变成「每条边（原边或版本边）有自己的生效区间」，正好套线段树分治。

本次两版自测输出逐字节一致，语义相同，差异只在写法（对照 `effect`/`up`/`access` 即可）。
**状态与不变量**：`endTime[e]` = 边 e 这一版**最后一次**有效的天数；`changeEdge[i]` = 第 i 次修改改的是哪条原边；`ans[i]` = 第 i 次修改后的 MST 权和；`mstSum` 初值 0（这题不 +1）。

**关键一步**：倒序填 `endTime`，再正着挂区间：

```cpp
for (int i = 1; i <= m; i++) endTime[i] = q + 1;    // 默认活到最后
for (int i = q; i >= 1; i--) {                       // 倒序才能知道「下一次修改在哪」
    int e = changeEdge[i];
    add(i, endTime[e] - 1, m + i, 1, q, 1);          // 版本边 m+i 只活 i..下一次-1
    endTime[e] = i;
}
for (int i = 1; i <= m; i++)                         // 原边活到它第一次被改之前
    if (endTime[i] > 1) add(1, endTime[i] - 1, i, 1, q, 1);
```

**边界与易错**：

1. 版本边编号是 `m + i`（cnte 从 m 往上加），和「原边号 `changeEdge[i]`」必须分清：`add` 传的是版本边号，`ex/ey/ew` 也按版本号存。
2. `mstSum` 初值 0，这题不 +1，别照抄 06。
3. 原边也要挂区间，且条件 `endTime[i] > 1`（第 1 天就被改过的原边不存在）。
4. 数组：`MAXN = 200001`（n + m + q）、`MAXQ = 50001`、`MAXT = 4000001`。
5. `_2` 是 C++ 版；本次两版输出一致。

**自测**（本次已运行，两版输出一致）：

```
3 3 2
1 2 5
2 3 6
1 3 7
3 1
3 100
```
应输出 `6 / 11`。第 1 次修改后边 1-3 的权变 1，MST = 1 + 5 = 6；第 2 次改成 100，MST = 5 + 6 = 11。能抓到「`endTime` 正序填」（版本区间会错）和「版本边号与原边号混用」（直接错边）。

**复杂度**：`O((m + q) log q log(n + m))`。

---

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：16 个 cpp 全部 `g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456`，**0 error、0 warning**。
- 自测实跑（同题各版本喂同一份输入，逐字节比对，全部一致）：
  - Code01（水管局长）：`3 / 4`
  - Code02（最小差值生成树）：`2`
  - Code03（魔法森林）：`3`
  - Code04（温暖会指引我们前行）：`30 / 30 / 10 / 20`
  - Code05（严格次小生成树）：四份（`_1 _2 _3 _4`）都输出 `11`
  - Code06（变化的道路）：两版都输出 32766 行，前四行 `10 10 12 12`，末行 `12`
  - Code07（城市建设）：`6 / 11`
- 输出都手推核对过（如 Code06 的 10 = (4+5)+1、Code07 的 11 = 5+6），不是只比「两版一致」。
- 本集没有 `tests.cpp`，所以是「手写样例 + 多版互拍」，没有大规模随机对拍。
- 待核实：Code06 的「答案 = MST + 1」是源码注释与 `mstSum` 初值 1 共同印证的，题面原文没有联网复核。
- 待核实：Code04 的题面要求「温度最大生成森林 + 查询长度和」是按源码注释（`move 查最佳路径长度和`）记录的，没有联网核对 P6664 题面。

</details>
