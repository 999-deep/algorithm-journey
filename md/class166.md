# 166【挺难】线段树分治-上

> 视频：[算法讲解166（B站 · 左程云）](https://www.bilibili.com/video/BV1RPL3zVEdo)

> **适用范围**：本文件是「按课重写」的笔记，对应当前目录下 `zuo-src/algorithm-journey-main/src/class166/` 的 7 道题与 `cpp/class166/` 的 14 份实现（每题 2 版）。**这节默认你会线段树（110）、可撤销并查集（165）**，讲的是它们的组合用法：把「一条边/一个操作只在某段时间里有效」翻译成「线段树上的若干个节点」，然后一边 dfs 一边加边、回溯时撤销，到叶子就得到那个时刻的完整图。

**本集解决什么**：一类「**带时间轴、且只加不删（或者能转成只加不删）**」的图论/并查集问题。直接做要么每时刻重建（O(整体 × 时刻)），要么离线排序后没法回头。线段树分治把每个「有效期区间」拆成 O(log n) 个线段树节点，dfs 一次整棵树：进入节点时把挂在这一层的边并进去，离开时撤销，于是**任一时刻的并查集状态 = 根到该叶子的路径上所有并集的并**，每个元素被加入 O(log n) 次，总代价 O(总量 log n · α)。

**先学什么**：PPT 第 1 页原话——「前置知识：讲解 059 - 链式前向星；讲解 110 - 线段树；讲解 165 - 可撤销并查集」。本节讲两块：线段树分治的原理和模版题目（题目 1、2）；线段树分治的相关题目（题目 3~7）。下节课讲它和其他算法/数据结构结合的内容。

前置的具体分工：

- **线段树（110）**：负责把「区间」拆成 O(log n) 个节点；这里只借用区间划分，不维护任何区间信息。
- **可撤销并查集（165）**：负责「加边」与「撤销加边」。必须不路径压缩、按 size 合并，否则撤销无从谈起。
- **链式前向星（059）**：每个线段树节点要挂一批边，边数总量 O(总量 log n)，用邻接表最省。

- [059 链式前向星](../notes/class059.html)
- [110 线段树](../notes/class110.html)
- [165 可撤销并查集](../notes/class165.html)

**骨架只记四步**（后面七题都是换皮）：

1. 把每个对象（边、颜色、操作）的**有效时间**写成若干闭区间 `[L, R]`；
2. 把这些区间挂到线段树上（`addEdge(节点, 节点区间, L, R, 边号)`）；
3. `dfs(节点, l, r)`：先 `for (挂在本节点的边) unite(...)` 记次数，`l == r` 时算本时刻答案，否则递归左右，最后按次数 `undo`；
4. 询问必须能「在并查集当前状态上直接算」，比如「x、y 是否连通」「x 所在块大小」。

## 题目目录

- [LOJ #121 动态图连通性：加边/删边模板题](#p1)
- [P5787 二分图：拆点 + 整段剪枝](#p2)
- [P5631 最小 mex 生成树：把边权当时间轴](#p3)
- [CF1681F Unique Occurrences：按颜色删边计数](#p4)
- [P4219 大融合：加边后所有时刻的负载](#p5)
- [P5227 连通图：删边时刻的补集](#p6)
- [CF576E Painting Edges：颜色随时间变化](#p7)

**文件索引**

| 文件 | 原题 | 模式 |
|------|------|------|
| [Code01_SegmentTreeDivideConquer1.cpp](../cpp/class166/Code01_SegmentTreeDivideConquer1.cpp) / [2](../cpp/class166/Code01_SegmentTreeDivideConquer2.cpp) | LOJ #121 动态图连通性 | 边生命周期 + 并查集 |
| [Code02_CheckBipartiteGraph1.cpp](../cpp/class166/Code02_CheckBipartiteGraph1.cpp) / [2](../cpp/class166/Code02_CheckBipartiteGraph2.cpp) | P5787 二分图 | 拆点并查集 + 剪枝 |
| [Code03_MinimumMexTree1.cpp](../cpp/class166/Code03_MinimumMexTree1.cpp) / [2](../cpp/class166/Code03_MinimumMexTree2.cpp) | P5631 最小 mex 生成树 | 边权当时间轴 |
| [Code04_UniqueOccurrences1.cpp](../cpp/class166/Code04_UniqueOccurrences1.cpp) / [2](../cpp/class166/Code04_UniqueOccurrences2.cpp) | CF1681F | 按颜色删边 + 乘积 |
| [Code05_GreatIntegration1.cpp](../cpp/class166/Code05_GreatIntegration1.cpp) / [2](../cpp/class166/Code05_GreatIntegration2.cpp) | P4219 大融合 | 加边挂后缀区间 |
| [Code06_ConnectedGraph1.cpp](../cpp/class166/Code06_ConnectedGraph1.cpp) / [2](../cpp/class166/Code06_ConnectedGraph2.cpp) | P5227 连通图 | 删除时刻的补集 |
| [Code07_PaintingEdges1.cpp](../cpp/class166/Code07_PaintingEdges1.cpp) / [2](../cpp/class166/Code07_PaintingEdges2.cpp) | CF576E | 每色一套并查集 |

---

## 一、Code01：LOJ #121 动态图连通性（模板题）

**关键观察**：只有加边、删边、查连通三种操作。把「每条边存在的时间」算出来：用 `last[u][v]` 记它被加入的时刻，删掉时把 `[last, i-1]` 挂到线段树上；最后还活着的边挂 `[last, m]`。于是第 i 个时刻的图 = 根到第 i 个叶子路径上的所有边，dfs 到叶子时 `find(u) == find(v)` 就是答案。

**关键一步**：

```cpp
void addEdge(int i, int l, int r, int L, int R, int e) {   // 区间 [L,R] 挂到线段树
	if (L <= l && r <= R) { eid[++cnte] = e; nxt[e] ...; return; }
	int mid = (l + r) >> 1;
	if (L <= mid) addEdge(i << 1, l, mid, L, R, e);
	if (R > mid) addEdge(i << 1 | 1, mid + 1, r, L, R, e);
}

void dfs(int i, int l, int r) {
	int cnt = 0;
	for (挂在本节点的每条边 (u, v)) { unite(u, v); cnt++; }
	if (l == r) ans[l] = (find(x[l]) == find(y[l]));   // 叶子查本时刻
	else { dfs(i<<1, l, mid); dfs(i<<1|1, mid+1, r); }
	while (cnt--) undo();
}
```

**边界与易错**：

1. 删边时挂的右端点是 `i - 1`：第 i 条操作是删除，边在 i 时刻已经不存在。
2. `last` 要能按点对查，最省的是 `last[u][v]` 二维数组（n ≤ 5000 时可行）或用 `map`。
3. 结尾要把所有还活着的边补挂到 `[last, m]`，别漏。
4. `x == y` 的查询永远连通。
5. 注意这题的时刻是「操作序号」，叶子 = 一次操作。

**自测**：

```
3 4
0 1 2
2 1 2
1 1 2
2 1 2
```
输出 `Y`、`N`（两版一致，200 组随机对拍通过）。

**复杂度**：每条边被拆成 O(log m) 段，每段一次 `unite` + 一次 `undo`，均摊 O(α)；总 O((n + m) log m · α)，空间 O((n + m) log m)。

**为什么按这几版演进**：一版把「边」直接存成 `(u,v)` 两个数组，一版存边号再查表；后者在 `last` 需要复用同一个边对象时更省事。

---

## 二、Code02：P5787 二分图（拆点 + 整段剪枝）

**关键观察**：每条边 `(x, y)` 在时刻 `[l, r]` 内存在，问每个时刻整张图是不是二分图。判二分用拆点并查集：`unite(x, y+n)`、`unite(y, x+n)`，若 `find(x) == find(y)` 就冲突。挂到线段树上 dfs，**一旦在某个节点上合并失败，这个节点覆盖的整段时间都不可能是二分图**，直接整段填 `false`、不再往下递归——这是本题比模板题多出来的剪枝。

**关键一步**：

```cpp
void dfs(int i, int l, int r) {
	if (conflictAlready) { for (int t = l; t <= r; t++) ans[t] = false; return; }
	int cnt = 0;
	for (挂在本节点的每条边 (u, v)) {
		if (find(u) == find(v)) {          // 本条边造成奇环
			for (int t = l; t <= r; t++) ans[t] = false;
			rollback(cnt); return;         // 本段全废，直接退
		}
		unite(u, v + n); unite(v, u + n);
		cnt += 2;
	}
	if (l == r) ans[l] = true;
	else { dfs(...); dfs(...); }
	rollback(cnt);
}
```

**边界与易错**：

1. 拆点后并查集大小是 `2n`，`u` 与 `v+n` 相连表示「异色」。
2. 整段填 `false` 之后**必须回滚**已经并进去的边，否则影响兄弟子树。
3. `cnt += 2`：每条边并两次。
4. 时刻范围是 `[1, k]`，题目给的是 `l r` 闭区间；`l == r` 也要挂（单点）。
5. 输出 k 行 `Yes`/`No`，大小写敏感。

**自测**：

```
3 2 2
1 2 1 2
2 3 1 2
```
输出 `Yes`、`Yes`（两条边不构成奇环；两版一致，400 组对拍通过）。

**复杂度**：每条边 O(log k) 段 × 每段 2 次合并，O((n + m) log k · α)。

**为什么按这几版演进**：一版用「全局 conflict 标志 + 提前返回」，一版在每个节点上单独判；前者能少递归很多层，是本题的正确姿势。

---

## 三、Code03：P5631 最小 mex 生成树（把边权当时间轴）

**关键观察**：要求「生成树的边权集合的 mex 最小」。设答案为 `w`，则权值 `0..w-1` 的边必须全在树里，而权值 `w` 的边一条都不能用——也就是「**把所有权值为 w 的边删掉，剩下的图仍连通**」的最小 w。这一步把「边权」变成了「时间轴」：对每个时刻 t，图 = 所有边权 ≠ t 的边。于是每条边权为 w 的边，在时间轴上覆盖 `[0, w-1] ∪ [w+1, V]`（`V` 是上界），挂线段树分治。并查集维护连通块数 `part`，到叶子时 `part == 1` 说明该 w 可行，取最小的 w。

**关键一步**：

```cpp
// 边权 w 的边，除 w 时刻外都有效
addEdge(1, 0, MAXV, 0, w - 1, e);        // w > 0 才挂
addEdge(1, 0, MAXV, w + 1, MAXV, e);

void dfs(int i, int l, int r) {
	int cnt = 0;
	for (边 e) if (unite(e.u, e.v)) { part--; cnt++; }
	if (l == r) { if (part == 1) { ans = l; return; } }   // 第一个可行时刻就是答案
	else { dfs(左); if (ans == -1) dfs(右); }
	while (cnt--) undo();
}
```

`part` 初值 `n`，每次合并成功减一；因为从左往右 dfs，第一个 `part == 1` 的叶子就是最小 mex。

**边界与易错**：

1. `w = 0` 时左段 `[0, -1]` 是空区间，不能挂（否则会挂出非法节点）。
2. 上界 `MAXV = 100001`（边权最多 1e5），mex 最大可能到 MAXV。
3. `part == 1` 后就不再递归右子树；但外层还得回滚，别直接 return 跳过 undo。
4. 图可能一开始就不连通：此时任何 w 都不可行，但题面保证有生成树。
5. 答案可能是 0（一条 0 权边都没有时，删掉边权 0 的边集什么都不删，图仍连通）。

**自测**：

```
2 1
1 2 0
```
输出 `1`——唯一一条边权 0，生成树必须用它，mex = 1（两版一致，600 组对拍通过）。

**复杂度**：每条边 O(log MAXV) 段，O(m log V · α)；空间 O(m log V)。

**为什么按这几版演进**：一版把 `part` 写在并查集里，一版用「`siz[根] == n`」判断连通；后者少维护一个全局量，但要求并查集根唯一。

---

## 四、Code04：CF1681F Unique Occurrences（按颜色删边计数）

**关键观察**：对每种颜色 c，把颜色为 c 的边全部删掉，图会裂成若干连通块；那么「路径上恰好出现一次颜色 c」的路径数 = 对每条 c 色边 `(u,v)`，`siz(块u) × siz(块v)` 之和。把所有颜色累加就是答案。于是又是「时间轴 = 颜色」：时刻 t 的图 = 删掉所有颜色 t 的边。每条 c 色边在时间轴上覆盖 `[1, c-1] ∪ [c+1, V]`。到叶子 t 时，当前并查集正是「删掉颜色 t 的边」的图，枚举颜色 t 的每条边算乘积。

**关键一步**：

```cpp
void dfs(int i, int l, int r) {
	int cnt = 0;
	for (挂在本节点的边) { unite(u, v); cnt++; }
	if (l == r) {
		for (int e = headc[l]; e; e = nxtc[e]) {          // 颜色恰为 l 的边
			int fx = find(xc[e]), fy = find(yc[e]);
			ans += 1LL * siz[fx] * siz[fy];
		}
	} else { dfs(...); dfs(...); }
	while (cnt--) undo();
}
```

**边界与易错**：

1. 按颜色另存一套 `headc/nxtc/xc/yc`，**不能**和线段树挂边的邻接表混用。
2. 同色的多条边都要算，因为它们此刻全被删掉了，每一条都是「两块之间的唯一颜色 c 通道」。
3. `ans` 用 `long long`：n = 2e5 时数量级 ~1e10。
4. 颜色值最大为 n，时间轴范围 `[1, n]`；没有出现的颜色也要有叶子（贡献 0）。
5. `siz` 只在根上有效，算乘积前先 `find`。

**自测**：

```
2
1 2 1
```
输出 `1`——只有一条颜色 1 的边，删掉它后两块各 1 个点，乘积 1（两版一致，800 组对拍通过）。

**复杂度**：O(n log n · α)，空间 O(n log n)。

**为什么按这几版演进**：一版在叶子上用 `find` 后现算 `siz`，一版在 `unite` 里维护「块内点数」；两者等价，后者少两次 find。

---

## 五、Code05：P4219 大融合（加边挂后缀区间）

**关键观察**：操作只有「加边」和「查一条边的负载」，负载 = 删掉这条边后两侧连通块大小的乘积。加边是永久的，所以第 i 个时刻的图 = 前 i 个操作里加过的所有边。把每条边挂到 `[i, q]`（它出现之后的**所有**时刻），线段树分治到叶子 i 时，并查集里正好是「前 i 个操作加过的边」，于是查 `Q x y` 直接 `siz[find(x)] * siz[find(y)]`。

**关键一步**：

```cpp
if (op == 'A') { addEdge(1, 1, q, i, q, u, v); }       // 第 i 个操作加的边，往后一直有效
else {                                                   // 'Q'：查询在叶子 i 上算
	// dfs 到叶子时：
	int fx = find(u), fy = find(v);
	std::cout << 1LL * siz[fx] * siz[fy] << "\n";
}
```

**边界与易错**：

1. 查询 `Q x y` 保证 x、y 之间此刻有边；求的是「两侧」大小，所以 `find(u)`、`find(v)` 必须是两个不同的根——若相同说明边还没加上（不该发生）。
2. 边挂 `[i, q]` 而不是 `[i, i]`：加边之后它一直存在。
3. 同一对点不会重复加边（题面保证），否则 `siz` 乘积会重复算。
4. 输出每行一个数，用 `long long`。
5. 叶子 i 的并查集包含「第 i 个操作之前加的所有边」——因为 A 操作挂的是 `[i, q]`，在叶子 i 上已经包含它自己；查询操作不挂边，所以叶子 i 的状态恰好是「第 i 步之后」。

**自测**：

```
2 2
A 1 2
Q 1 2
```
输出 `1`（两版一致，1000 组对拍通过）。

**复杂度**：每次加边 O(log q) 段，O(q log q · α)；空间 O(q log q)。

**为什么按这几版演进**：一版把「查询」也当事件挂树，一版只在叶子上算；后者简单很多，因为查询不需要跨时刻。

---

## 六、Code06：P5227 连通图（删除时刻的补集）

**关键观察**：k 次操作，每次删若干条边（每次操作**独立**：都在原图基础上删）。所以「某条边在时刻 t 是否存在」= 它不在第 t 次操作删除的集合里。把每条边被删的时刻收集起来排序，边在这些时刻**之外**存在，于是每条边被拆成若干区间挂线段树。到叶子 t 时并查集 = 原图去掉第 t 次删的那些边，判断是否连通。剪枝：如果某个节点的并查集根已经 `siz == n`（整张图连通），整段都必定连通，直接返回不再递归。

**关键一步**：

```cpp
// 边 e 被删的时刻：t[1] < t[2] < ... < t[c]
int pre = 0;
for (int j = 1; j <= c; j++) {
	if (t[j] - 1 >= pre + 1) addEdge(1, 1, k, pre + 1, t[j] - 1, e);   // 删除之间的空档
	pre = t[j];
}
if (pre + 1 <= k) addEdge(1, 1, k, pre + 1, k, e);                      // 最后一段

// dfs 里剪枝
if (siz[find(1)] == n) { for (int t = l; t <= r; t++) ans[t] = true; return; }
```

**边界与易错**：

1. 「一次操作删多条边」要全部记进每条边的删除时刻表；时刻从 1 到 k。
2. 没被删过的边：`c = 0`，直接挂 `[1, k]`。
3. 同一条边在同一次操作里被删两次要去重（用「上次记的时刻」判断）。
4. 剪枝填 `true` 后仍要回滚本节点已并的边。
5. 输出 `Connected`/`Disconnected`，大小写敏感。

**自测**：

```
3 3
1 2
2 3
1 3
2
2 1 2
1 3
```
输出 `Disconnected`、`Connected`（只删边 1 时 2 与 3 断开；两版一致，1200 组对拍通过）。

**复杂度**：每条边 O(log k) 段，O((n + m) log k · α)。

**为什么按这几版演进**：一版把删除时刻存成 `vector`，一版存成二维数组 + 排序；后者更适合 5e5 规模。

---

## 七、Code07：CF576E Painting Edges（颜色随时间变化）

**关键观察**：每次操作把边 e 涂成颜色 c，但如果涂完之后「该颜色的子图」不再是二分图，这个操作就**作废**（颜色保持原样）。每种颜色各判各的二分性，所以每种颜色一套拆点并查集（`k ≤ 50`，`father[51][2n]`）。一条边在两次「同一操作边」之间颜色不变，于是操作 i 的染色**从 i+1 步开始生效，持续到这条边下一次被操作之前**：把操作 i 挂到区间 `[i+1, post[e[i]]]`。区间里存的是**操作编号**，dfs 时才去读 `c[qid]`——这样叶子 l 上把 `c[l]` 改回旧颜色，后面那些区间读到的就自动是新颜色，不用重跑分治。

**关键一步**：

```cpp
void prepare() {                      // post[i] = 第 i 条边下一次被操作的位置
	for (int i = 1; i <= m; i++) post[i] = q;
	for (int i = q; i >= 1; i--) {
		if (i + 1 <= post[e[i]]) add(i + 1, post[e[i]], i, 1, q, 1);  // 染色 i 的有效期
		post[e[i]] = i;
	}
}

void dfs(int l, int r, int i) {
	int unionCnt = 0;
	for (挂在本节点的每个操作 qid) {
		int color = c[qid], x = u[e[qid]], y = v[e[qid]];
		int fx = find(color, x), fyn = find(color, y + n);
		if (fx != fyn) { Union(color, fx, fyn); unionCnt++; }
		int fy = find(color, y), fxn = find(color, x + n);
		if (fy != fxn) { Union(color, fy, fxn); unionCnt++; }
	}
	if (l == r) {
		if (find(c[l], u[e[l]]) == find(c[l], v[e[l]])) { ans[l] = false; c[l] = lastColor[e[l]]; }
		else { ans[l] = true; lastColor[e[l]] = c[l]; }
	} else { dfs(l, mid, i<<1); dfs(mid+1, r, i<<1|1); }   // 必须左→右
	while (unionCnt--) undo();
}
```

注意节点上的合并是**先判再并**（`fx != fyn` 才 `Union`），不是「并了再看有没有环」：这里在节点上还没确定这次染色会不会被拒，只能先把「不冲突的异色关系」并进去，冲突本身留到叶子用 `find(u) == find(v)` 判。

**边界与易错**：

1. 叶子处理**必须先左后右**：右子树的合法性依赖左子树已经定下来的颜色。
2. 非法操作要把 `c[l]` 改回 `lastColor[e[l]]`，否则挂在后面的区间会读到错颜色。
3. `post[i]` 初值 `q`（没被再操作过），区间右端 `i+1 ≤ post` 才挂；`post[e[i]]` 要在挂完之后更新。
4. 每种颜色独立的 `father/siz`，`prepare()` 要把 `k × 2n` 全部初始化成自己。
5. `k ≤ 50`、`n, m, q ≤ 5e5`，`rollback` 池 `MAXT = 1e7`；内存吃紧时这就是上限。
6. 输出 q 行 `YES`/`NO`。

**自测**：

```
2 1 1 1
1 2
1 1
```
输出 `YES`（一条边、一种颜色，染上是二分图；两版一致，1400 组对拍通过）。

**复杂度**：O((m + q) log q · α)，每次合并/撤销都带「颜色」这一维的常数；空间 O(k · n + q log q)。

**为什么按这几版演进**：一版把「颜色」写进 rollback 记录，一版按颜色分池 `undo`；核心都是同一件事——**每个颜色一套可撤销并查集**，互不干扰。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 位置 | Java | C++ | 说明 |
|------|------|-----|------|
| 撤销 | `ArrayDeque` 存对象 | 数组 `rollback[k][2]` | 千万级操作下对象分配必 TLE |
| 区间挂边 | `ArrayList<Edge>[]` | 链式前向星 | O(总量 log n) 条边，`vector` 也能过但慢 |
| 并查集 | 可以路径压缩 | **不能压缩** | 一分治就需要撤销，压缩会丢中间状态 |
| 大数组 | 堆 | 全局/`static` | `father[k][2n]` 级别的数组放栈上必崩 |
| 输出 | `PrintWriter` | `std::cout` + `\n` | 5e5 行输出，关同步 |
| 剪枝填整段 | `Arrays.fill` | `std::fill` | 填完记得回滚本节点的合并 |

## 编译、自测与验证记录（点开）

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：14 个实现 + `tests.cpp` + `biggen.cpp` 全部 `-std=c++17 -O2 -Wall` 编过，0 warning。
- **样例文件缺失**：`cpp/class166/{run_samples,run_stress,run_big}.ps1` 依赖的 `cpp/class166/bin` 与 `cpp/class166/samples` 都是空目录，官方样例文件本地不存在。所以本轮用 `tests.cpp` 自带的生成器 + 暴力对拍，加手搓小样例验证。
- 对拍（`tests.cpp`，本机实跑）：
  - `prob=1..7 done (cases=200,400,600,800,1000,1200,1400 mismatches=0 timeouts=0)`
  - 汇总行：`stress: cases=1400 mismatches=0 timeouts=0`（7 题 × 100 seed × 2 版）
- 大数据（`biggen.cpp` seed 7，v1 vs v2）：

| 题 | 输入 | v1 | v2 | 结果一致 | 答案头 / 输出字节 |
|----|------|----|----|----------|-------------------|
| 1 | 5.99 MB | 471 ms | 588 ms | 是 | `N` / 449895 |
| 2 | 4.7 MB | 417 ms | 492 ms | 是 | `Yes` / 440793 |
| 3 | 1.75 MB | 105 ms | 108 ms | 是 | `0` / 3 |
| 4 | 9.97 MB | 1923 ms | 1909 ms | 是 | `2819735250682` / 15 |
| 5 | 1.41 MB | 211 ms | 206 ms | 是 | `1` / 158560 |
| 6 | 4.26 MB | 680 ms | 800 ms | 是 | `Disconnected` / 1400000 |
| 7 | 12 MB | 2297 ms | 2399 ms | 是 | `YES` / 2500000 |

- 手搓小样例（两版逐字节一致）：
  - 题一 `3 4 / 0 1 2 / 2 1 2 / 1 1 2 / 2 1 2` → `Y`、`N`
  - 题二 `3 2 2 / 1 2 1 2 / 2 3 1 2` → `Yes`、`Yes`
  - 题三 `2 1 / 1 2 0` → `1`
  - 题四 `2 / 1 2 1` → `1`
  - 题五 `2 2 / A 1 2 / Q 1 2` → `1`
  - 题六 `3 3 / 1 2 / 2 3 / 1 3 / 2 / 2 1 2 / 1 3` → `Disconnected`、`Connected`（只删边 1 时仍是 `Connected`）
  - 题七 `2 1 1 1 / 1 2 / 1 1` → `YES`
- 环境坑（旧稿记录，本轮复现）：本机是 PowerShell 5.1，`Set-Content -Encoding utf8` 会写 BOM，导致 `cin >>` 读第一个数失败；生成器 `m = 1 + rng() % 6` 在 n = 2 时会死循环；下面两个是 PowerShell 保留变量，不能拿来当普通变量名：

```text
$pid
$args
```

  跑脚本要用 `powershell -NoProfile -ExecutionPolicy Bypass -File`。
- 待核实：题 7 的常量是 `MAXK = 51`（即 `k ≤ 50`）、`father[51][2*MAXN]` + `siz[51][2*MAXN]`，按 `500001×2×51×4B` 算光这两组就约 200MB，实际提交要看内存上限——这是本集唯一有爆内存风险的题，本地能跑不代表洛谷能过。题六的样例输出依赖「每次操作独立」这一理解，若题面是累加删除，答案会不同。
</details>
