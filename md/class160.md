# 160【挺难】树套树的原理、优化、相关题目

> **适用范围**：C · ACM 省选 / 金牌 — 可持久化、树套树、树链剖分、整体二分、CDQ、分块、莫队、点分治，纯 ACM 省选内容

树套树不是一种数据结构，而是「**一种数据结构里再塞一种数据结构**」的通用套路。这一集左程云用七道题把这个套路拆成两半讲：
**外层管一个维度、内层管另一个维度**。外层是位置（集合编号 / 数组下标 / dfn 序）时，内层就管值域；外层是值域（离散化后的数字排名）时，内层就管位置。

七道题按「内层是什么」排成了三组：题目 1、2 是**线段树套线段树**（外层位置、内层权值，题目 1 只要最大值所以内层可以不带标记，题目 2 要区间加区间求和所以内层必须带惰性标记）；
题目 3 是**线段树套平衡树**（外层位置、内层替罪羊树）；题目 4、5、6、7 是**树状数组套权值线段树**（外层换成 BIT，靠「前缀和相减」白拿区间）。

为什么把 4~7 放后面？因为树状数组套权值线段树是这一族里**最好写、常数最小、最能打**的形态：
外层 BIT 的前缀天然可减，于是「区间 [l, r]」就是 `root[r] - root[l-1]`，一下省掉了外层线段树的区间分解。题目 3 的线段树套替罪羊之所以是「非正解」，就是因为外层不能减、内层还得再做一次顺序统计，复杂度掉到 `O(log^3 n)`。

和前后集的关系：前面 157、158 讲可持久化线段树（版本轴、标记永久化），那边是**离线 + 只加不改**的「版本相减」；
这一集是**在线 + 带修改**的对应物——不能靠建版本了，只能把两层结构叠起来。PPT 里列的前置是 108 树状数组、110 线段树、111 权值线段树与离散化、114 开点线段树、150 替罪羊树，题目 7 还要 047/079/118/122 的差分、dfn 序、树上倍增 LCA 与树上差分。

## 文件索引

| 题目 | 平台 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 题目1 二维区间最大缘分（线段树套线段树） | HDU 1823 | [Code01_SegmentWithSegment1.cpp](../cpp/class160/Code01_SegmentWithSegment1.cpp)、[Code01_SegmentWithSegment2.cpp](../cpp/class160/Code01_SegmentWithSegment2.cpp) | 多组，每组第一行 `q`，随后 `q` 行：`I a b c`（插入，身高 a、活泼度 b、缘分 c）或 `Q a b c d`（查询身高 ∈[a,b]、活泼度 ∈[c,d] 的最大缘分）；`q = 0` 结束。每个 `Q` 输出一行，无答案为 `-1`，有答案保留一位小数 |
| 题目2 区间加 + 区间第 k 大 | 洛谷 P3332 | [Code02_QueryKthMaximum1.cpp](../cpp/class160/Code02_QueryKthMaximum1.cpp)、[Code02_QueryKthMaximum2.cpp](../cpp/class160/Code02_QueryKthMaximum2.cpp) | 单组：`n m`，随后 m 行 `1 l r c`（把 c 加进 [l,r] 每个集合）或 `2 l r c`（并集第 c 大）；每个 `2` 输出一行 |
| 题目3 二逼平衡树（线段树套替罪羊树，非正解） | 洛谷 P3380 | [Code03_SegmentWithBalanced1.cpp](../cpp/class160/Code03_SegmentWithBalanced1.cpp)、[Code03_SegmentWithBalanced2.cpp](../cpp/class160/Code03_SegmentWithBalanced2.cpp) | 单组：`n m` + n 个数 + m 行五类操作（见下）；按操作输出 |
| 题目4 二逼平衡树（树状数组套权值线段树，正解） | 洛谷 P3380 | [Code04_IndexWithSegment1.cpp](../cpp/class160/Code04_IndexWithSegment1.cpp)、[Code04_IndexWithSegment2.cpp](../cpp/class160/Code04_IndexWithSegment2.cpp) | 同上 |
| 题目5 动态排名 | 洛谷 P2617 | [Code05_DynamicRankings1.cpp](../cpp/class160/Code05_DynamicRankings1.cpp)、[Code05_DynamicRankings2.cpp](../cpp/class160/Code05_DynamicRankings2.cpp) | 单组：`n m` + n 个数 + m 行 `Q x y z`（[x,y] 第 z 小）或 `C x y`（把第 x 个数改成 y）；每个 `Q` 输出一行 |
| 题目6 排队 | 洛谷 P1975 | [Code06_LineUp1.cpp](../cpp/class160/Code06_LineUp1.cpp)、[Code06_LineUp2.cpp](../cpp/class160/Code06_LineUp2.cpp) | 单组：`n` + n 个数 + `m` + m 行 `a b`；先输出初始逆序对数，之后每次交换输出一行 |
| 题目7 网络管理 | 洛谷 P4175 | [Code07_NetworkManagement1.cpp](../cpp/class160/Code07_NetworkManagement1.cpp)、[Code07_NetworkManagement2.cpp](../cpp/class160/Code07_NetworkManagement2.cpp) | 单组：`n m` + n 个点权 + n-1 行边 + m 行 `0 x y`（x 点权改成 y）或 `k x y`（路径上第 k 大）；路径点数不足 k 个时输出 `invalid request!` |

七个题全部是 ACM 模式，14 个文件都带 `main`（用 `#ifndef NO_MAIN` 包住，方便测试程序按需引入）。
每题的 `...1.cpp` 是**忠实翻译 Java 原版**（手写 `fread` 读入器、数组版本），`...2.cpp` 是把原 Java 里被注释掉的 C++ 段放开、按 C++ 习惯整理的版本（`cin`/`cout`、`vector`），两版逻辑一致。

## 逐题讲解

### 题目1 线段树套线段树：二维区间最大值（HDU 1823）

**问题**：每个人有三个属性——身高（整数 100~200）、活泼度、缘分（都用一位小数表示）。`I a b c` 插入，`Q a b c d` 问「身高在 [a,b]、活泼度在 [c,d] 里所有人的最大缘分」，没有人则输出 `-1`。注意 `Q` 的 `a > b`、`c > d` 都要先交换。

**思路**：两位小数不好办，先把活泼度乘 10 变成 `0..1000` 的整数。外层线段树按**身高** `[100, 200]` 分，每个外层节点挂一棵按**活泼度** `[0, 1000]` 的线段树，节点里只存「这段里的最大缘分」。插入就是沿身高路径的每个外层节点做一次内层单点 max；查询就是外层区间分解，每段做一次内层区间 max。

**关键代码行**：

```cpp
// 内层全部置 -1：BSS 静态数组是 0，而「缘分 0」是合法值，必须用 -1 表示"没人"
void innerBuild(int yl, int yr, int xi, int yi) {
	tree[xi][yi] = -1;
	if (yl < yr) { ... }
}
void outerUpdate(int jobx, int joby, int jobv, int xl, int xr, int xi) {
	innerUpdate(joby, jobv, MINY, MAXY, xi, 1);
	if (xl < xr) { ... 递归左右儿子 ... }
}
```

**边界**：

- `-1` 是「没人」的哨兵，所以查询结果 `== -1` 时直接输出 `-1`；而缘分真的是 0 时输出 `0.0`，两者不能混。
- 浮点一位小数用 `(int)(nextDouble() * 10)` 转整数，全程整数比较，最后 `printf("%.1f", ans / 10.0)`，避免浮点相等判断。
- 多组数据：每组都要重新 `outerBuild(MINX, MAXX, 1)`（`innerBuild` 会把 `404 × 4004 ≈ 162 万` 个格子重新写成 -1）。

**易错点**：内层忘记 `innerBuild` 就会出现「答案 0 被当成有效缘分」；外层按身高建树但查询区间可能越界（题目保证 100~200），所以不用写越界剪枝。

**复杂度**：每次操作 `O(log 101 · log 1001)` ≈ 70 次访问，`q` 次操作总共 `O(q log C log V)`。

### 题目2 线段树套线段树：区间加 + 区间第 k 大（洛谷 P3332）

**问题**：n 个初始为空的集合，`1 l r c` 把 c 加进 [l,r] 的每个集合，`2 l r c` 问 [l,r] 这些集合的**可重并集**里第 c 大是多少（`c < 2^63`，所以 `c` 必须 `long long`）。

**思路**：这是「权值线段树（外层）套位置线段树（内层）」。外层按**离散化后的数字排名**建树，每个外层节点挂一棵按**集合编号**的开点线段树，内层支持区间加、区间求和（带惰性标记）。查第 k 大时从外层根出发，先问右子树（更大的那半边）在 [l,r] 里的总数，够就往右走，不够就 `k -= 右半边总数` 往左走。

**关键代码行**：

```cpp
int outerQuery(int jobl, int jobr, long long jobk, int l, int r, int i) {
	int mid = (l + r) >> 1;
	long long rightsum = innerQuery(jobl, jobr, mid + 1, r, rs[i]); // 只查右边
	if (jobk <= rightsum) {
		return outerQuery(jobl, jobr, jobk, mid + 1, r, rs[i]);
	} else {
		return outerQuery(jobl, jobr, jobk - rightsum, l, mid, ls[i]);
	}
}
```

**边界**：

- `k` 用 `long long`：题面 `c < 2^63`，实际能到 `2.5e9` 量级（测试里 `maxK = 384465907`，满数据 `n = m = 5e4` 时更大），`int` 直接挂。
- 值域是 `-n..n`，离散化后只有 `O(m)` 个不同数字，`prepare()` 要把所有 `1` 操作的 `c` 都收集进去再去重。
- 题面保证第 k 大一定存在，所以 `outerQuery` 走到叶子就能返回，不用写「查不到」。

**易错点**：

- **外层按值建、内层按位置建**，写反了第 k 大就没法单侧下降。
- 节点池：`innerQuery` 里的 `down()` 会把惰性标记推下去并**新建两个儿子**，也就是说「查询」同样消耗节点。原版 `MAXT = MAXM * 230` 实测不够（见文末「节点池实测」），这里放大到 `MAXM * 400` 并在源码里注释了依据——这是本集唯一改动了原版常量的地方，逻辑一行没动。

**复杂度**：每次操作 `O(log^2 m)`，节点数也是 `O(m log^2 m)`，满数据 `n = m = 5e4` 实测 2.2 s。

### 题目3 线段树套替罪羊树（洛谷 P3380，非正解）

**问题**：单点修改 + 五个查询：`1 x y z` 求 z 在 [x,y] 中的排名；`2 x y z` 求 [x,y] 中第 z 小；`3 x y` 把 x 位置改成 y；`4 x y z` 求前驱；`5 x y z` 求后继。

**思路**：外层按**位置**建线段树，每个节点挂一棵**替罪羊树**（有序集合，带子树 size）。区间拆成 `O(log n)` 段后：

- 排名 = 每段里「`< z` 的个数」求和，再 `+1`；
- 第 z 小 = 在**值域上二分答案**，每次用排名判断；
- 前驱 = 每段各自求 `< z` 的最大值，取 max；后继同理取 min；
- 修改 = 删旧值、插新值。

**关键代码行**：

```cpp
// 替罪羊：拍平中序 → 重建，失衡比例控制在 4 倍以内
void rebuild(int version) { ... inorder(head[version]); ... build(...); }
int small(int jobl, int jobr, int jobv, int l, int r, int i) {   // 区间内 < jobv 的个数
	int ans = 0;
	if (jobl <= l && r <= jobr) {
		ans = innerRank(i, jobv);
	} else { ... 左右递归 ... }
	return ans;
}
int number(int jobl, int jobr, int jobk) { /* 值域二分 + small */ }
```

**边界**：前驱不存在返回 `-2147483647`，后继不存在返回 `2147483647`（题面要求）；`number` 的二分上下界是离散化后的值域，不是 `[0, 1e8]`。

**易错点**：这是**非正解**。操作 2 的复杂度是 `O(log^3 n)`（二分 × 线段树分解 × 树内 rank），Java 版常数大过不了；C++ 版（`...2.cpp`）能跑到 16 s 左右（`n = m = 2e5`，本机），洛谷上能否过时限**未验证**。另外替罪羊的节点池 `MAXT = MAXN * 40` 靠「删除的节点进回收栈、rebuild 时复用」，`init()` 里要清干净。

### 题目4 树状数组套权值线段树（洛谷 P3380，正解）

**问题**：和题目 3 同一道题、同样五种操作。

**思路**：外层换成**树状数组**（下标是数组位置），每个 BIT 节点挂一棵**动态开点的权值线段树**（下标是离散化后的数字排名）。因为 BIT 的前缀和天然可减，「位置区间 [l, r]」就等于同时拿 `r` 和 `l-1` 两条 BIT 路径上的根做差——代码里用全局的 `addTree[]` / `minusTree[]` 两组指针实现。

**关键代码行**：

```cpp
// 两组根一起往下走，一边累加「减」那边、一边累加「加」那边
int innerSmall(int jobi, int l, int r) {
	int mid = (l + r) >> 1;
	if (jobi <= mid) {
		... addTree/minusTree 换成 ls ...
	} else {
		int ans = addTree[ls[i]] - minusTree[ls[i]];   // 左半边整段都 < jobi
		... 换 rs 继续 ...
	}
}
void add(int i, int cnt) {          // 沿 BIT 往上
	for (; i <= n; i += lowbit(i)) { innerAdd(kth(v), cnt, 1, s, root[i]); }
}
int small(int l, int r, int v) {    // < v 的个数：位置前缀相减
	// 先沿 r 和 l-1 两条 BIT 路径灌好 addTree / minusTree，再调 innerSmall
}
```

**边界**：

- `innerSmall` 是**破坏性的**：它会把全局的 `addTree` / `minusTree` 指针往下挪，所以每次调用前必须重新灌好两组根（`add` 与 `minus` 各走一遍 BIT 路径）。这是这一族最容易被写错的地方。
- 前驱/后继不存在时返回 `±INF`；值域离散化后 `[1, s]`，`small` 的结果是严格小于。

**易错点**：外层是 BIT 不是线段树，所以第 z 小不需要外层递归，直接 `innerQuery` 在权值树上一路二分；两版区别只在 I/O 与风格（`...1.cpp` 手写 `fread`，`...2.cpp` 用 `cin/cout`）。

**复杂度**：每次操作 `O(log^2 n)`。满数据 `n = m = 2e5` 实测 4.3 s / 5.2 s，比题目 3 的替罪羊快 3~4 倍。

### 题目5 动态排名（洛谷 P2617）

**问题**：单点修改 + 区间第 z 小，只有两种操作。

**思路**：就是题目 4 去掉排名/前驱/后继，只留 `number(l, r, k)`。骨架完全相同：BIT 按位置、权值线段树按离散化数字，`prepare()` 收集初始数组 + 所有修改的新值再离散化。

**关键代码行**：

```cpp
int number(int l, int r, int k) {   // 位置上 [l,r] 的第 k 小
	// 灌好 addTree(r) / minusTree(l-1)，然后在权值树上单侧下降
}
```

**边界**：`Q` / `C` 是**字母**操作符，`nextToken()` 取到 token 后看首字符；`C x y` 的 `y` 也要进离散化。

**易错点**：节点池 `MAXT = MAXN * 130` 的余量只有 2.6%（实测 `12665088 / 13000130`），是全集中最紧的。想稳妥可以自己放大到 150 倍，多花约 30 MB。

**复杂度**：`O((n + m) log^2 n)`，`n = m = 1e5` 实测 2.2 s。

### 题目6 排队（洛谷 P1975）

**问题**：给定序列，先输出逆序对数；之后 m 次交换两个位置，每次交换后输出新的逆序对数。

**思路**：逆序对可以「一次算好、之后增量维护」。交换 `a < b` 两个位置时，只有「a 与中间元素」「b 与中间元素」的贡献会变，中间元素之间的相对顺序不变。所以只需要一个能回答「位置区间 [al, ar] 里值落在 [numl, numr] 的个数」的结构——还是 BIT 套权值线段树，只是这次内层要做**区间求和**（`innerQuery` 带 `jobl` / `jobr` 两个参数做区间分解）。

**关键代码行**：

```cpp
int innerQuery(int jobl, int jobr, int l, int r, int i) {   // 值域 [jobl,jobr] 的个数
	if (jobl <= l && r <= jobr) {
		return sum[i];
	}
	int mid = (l + r) >> 1, ans = 0;
	if (jobl <= mid) { ans += innerQuery(jobl, jobr, l, mid, ls[i]); }
	if (jobr > mid) { ans += innerQuery(jobl, jobr, mid + 1, r, rs[i]); }
	return ans;
}
int query(int al, int ar, int numl, int numr) {             // = 前缀(ar) - 前缀(al-1)
	if (al > ar || numl > numr) { return 0; }
	return prefix(ar, numl, numr) - prefix(al - 1, numl, numr);
}
```

**边界**：

- 值域要额外补两个哨兵 `-INF` 和 `+INF`（构造 `sorted` 时手动塞进去），否则 `numl > numr` 的空区间会递归到叶子之外。
- `a > b` 先交换；`a == b` 时答案不变；`b == a + 1` 时中间区间为空，`query` 返回 0，四个加减正好抵消。
- 答案最大约 `n(n-1)/2 = 2e8`，`int` 装得下（`n ≤ 2e4`），不需要 `long long`。

**易错点**：先把 a、b 与中间元素的贡献 `-1` 掉，**再**交换 `arr[a]` / `arr[b]` 并做 BIT 上的删旧插新，**最后**把新贡献 `+1` 回来；顺序写反会出现「自己和自己比」导致答案漂移。

**复杂度**：初始逆序对 `O(n log n)`，每次交换 `O(log^2 n)`。`n = 2e4, m = 2e3` 实测 0.3 s。

### 题目7 网络管理（洛谷 P4175）

**问题**：n 个点的树，每点有权值。`0 x y` 改点权，`k x y` 问 x 到 y 路径上第 k 大的权值；路径点数不足 k 个输出 `invalid request!`。

**思路**：先用 dfn 序把「子树」变成连续区间，再套树上差分。「x 到 y 路径上的点权」可以写成四个 BIT 前缀的差：

```
dfn[x] + dfn[y] - dfn[lca(x,y)] - dfn[father(lca(x,y))]
```

每个 BIT 节点挂一棵权值线段树，于是路径第 k 大就是这四个根一起下降。点权修改不能真的在树上做差分，而是在 dfn 上做**区间加**：`add(dfn[x], 旧值, -1)` + `add(dfn[x] + siz[x], 旧值, +1)`，这样「某个点的当前权值」正好是覆盖它的那些位置的 BIT 前缀和。

**关键代码行**：

```cpp
int query(int x, int y, int k) {
	int xylca = lca(x, y), lcafa = stjump[xylca][0];
	int num = deep[x] + deep[y] - deep[xylca] - deep[lcafa];   // 路径点数
	if (num < k) { return -1; }
	// 四个根灌进 addTree(两正) / minusTree(两负)，查第 (num - k + 1) 小 == 第 k 大
	return innerQuery(num - k + 1, 1, s);
}
void update(int i, int v) {          // 点 i 的权值改成 v
	add(dfn[i], arr[i], -1);
	add(dfn[i] + siz[i], arr[i], +1);
	arr[i] = v;
	add(dfn[i], v, 1);
	add(dfn[i] + siz[i], v, -1);
}
```

**边界**：

- 第 k 大换成第 `num - k + 1` 小，别写反。
- `num < k` 时返回 -1，主函数打印 `invalid request!`。
- `MAXP = 18`：`2^18 > 8e4`，倍增表够用；`deep` 从 1 开始（`dfn[fa[lca]]` 在 `lca` 是根时是 0，前缀和正好为 0）。

**易错点**：dfs 深度能到 8e4，递归版在 C++ 里会爆栈，所以 `prepare()` 用的是**手写栈的迭代版**（`push`/`pop` + `ufe` 栈帧），递归版 `dfs1`/`dfs2` 留着做对照。另外 `update` 里「先减旧值、再改 `arr[i]`、再加新值」的顺序不能动。

**复杂度**：`O((n + m) log^2 n)`，`n = m = 8e4` 实测 2.6 s / 2.8 s。

## C++ 移植要点

1. **改名避开 `std`**：`left` / `right` → `ls` / `rs`（`std::left`、`std::right` 是 `<ios>` 里的操纵符，`using namespace std` 之后会撞名），`next` → `nxt`，`size` → `siz`。全部在源码注释里写明「这是移植改名、不是逻辑改动」。
2. **类写成 `struct`**，字段全 `public`，类名 / 方法名 / 变量名 / 中文注释 / 题目链接 / 多版本实现照原样保留。
3. **静态数组靠 BSS 零初始化，不写 `memset`**；但题目 1 必须 `innerBuild` 把内层全置 `-1`，因为「缘分 0」是合法值——这正是「零初始化」最典型的坑。
4. **不用万能头**，显式 `#include <cstdio> / <iostream> / <algorithm> / <cstdlib> / <climits>`；Java 的 `long` 一律 `long long`（P3332 的 `k`、答案与节点 `sum`）。
5. **两版 I/O**：`...1.cpp` 全部照原版手写 `fread` 读入器（`rbuf` / `rtoken` / `readByte` / `nextToken` / `nextInt` / `nextLong` / `nextDouble`）；`...2.cpp` 用 `cin` / `cout`。功能等价，随机对拍下两版输出逐字节相同。
6. **两处「原版常量估小」按实测放大**（逻辑一行没改，都在源码里写了依据）：
   - P3332：`MAXT` 从 `MAXM * 230` 放大到 `MAXM * 400`。原因是 `innerQuery` 里的 `down()` 会新建节点，查询也吃节点池；实测满数据要 `14580667` 个，`230` 倍只有 `11500230`。
   - P4175：`MAXT` 从 `MAXN * 110` 放大到 `MAXN * 200`，实测要 `12275860` 个，`110` 倍只有 `8800110`。
7. **判题器层面的两个坑**（写测试时才暴露）：mingw 的 stdout 是文本模式，`printf("\n")` 实际输出 `\r\n`，比对前必须剔掉 `\r`；把 14 个源文件 `#include` 进同一个 exe 会让 BSS 涨到 2.1 GB，Windows 直接拒绝加载（`not a valid Win32 application` / `Access is denied`），所以测试程序改成「生成数据 → 起子进程 → 读输出比对」的黑盒判题器。

## 完整测试与对拍

**编译**：14 个实现文件逐个用

```
g++ -std=c++17 -O2 -Wall -Wextra -o <名字>.exe <名字>.cpp
```

全部 **0 error、0 warning**（GCC 16.2.0，w64devkit；编译前把 `TEMP`/`TMP` 指到 `toolchain\tmp`，本机 `%TEMP%` 不可写）。

**样例（手写用例 + 暴力算期望）**：[tests.cpp](../cpp/class160/tests.cpp) 的 `sample` 模式，七道题各一组可手工核对的小用例，期望答案由测试程序里的暴力解算出，然后两个版本各跑一遍：

| 用例 | 覆盖点 | 结果 |
| --- | --- | --- |
| 1823 | 3 组 test case：有答案 / 无答案输出 `-1` / `a>b`、`c>d` 要交换 | 两版都过 |
| 3332 | 重复数字、负数、k 取到 1 和最大值 | 两版都过 |
| 3380 | 五种操作全打一遍（含前驱/后继不存在） | 四个版本都过 |
| 2617 | `Q` / `C` 交替、改到相同值 | 两版都过 |
| 1975 | 相邻交换、自己和自己交换 | 两版都过 |
| 4175 | 链 1-2-3-4、改一次点权、`k` 超过路径点数 | 两版都过 |

`sample: pass=14 fail=0`。

**P3332 题面样例**：从题面「样例说明」反推的输入（`3 5` + 两次 `1 1 2 x` + 三次查询）跑两个版本，输出都是 `1 / 2 / 1`，与说明里的答案一致。**洛谷官方样例未能取到**（本机 `curl` 拿题面只返回反爬页，取不到样例数据块），所以其余各题只跑了上述手写用例，这一项记作「官方样例未跑」。

**随机对拍**：`rand` 模式 60 轮，每轮七道题各生成一组小规模随机数据（1823 是 1~3 个 test case × 40 次操作；3332/3380/2617 是 `n ≤ 10`、`m ≤ 30`；1975 是 `n ≤ 12`、`m ≤ 8`；4175 是 `n ≤ 12`、`m ≤ 30`），用暴力解算期望，`14` 个 exe × `60` 轮 = **840 组全部一致**（日志里 `rand: pass=854` 是计数器没清零、把前一段 sample 的 14 组累加进去了）。

**大数据**：`big` 模式只验证「两版输出一致 + 不崩」（正确性已由随机对拍保证）：

| 题目 | 数据 | 结果 |
| --- | --- | --- |
| 1823 | `q = 1e5`，混合 I/Q，最后 `0` | 0.42 s / 0.93 s，191613 字节相同 |
| 3332 | `n = m = 5e4`，`maxK = 384465907`（验 `long long`） | 2.17 s / 2.25 s，157419 字节相同 |
| 3380 | `n = m = 2e5`，五类操作混合 | 16.72 s / 16.22 s（替罪羊）、4.28 s / 5.16 s（BIT 版），1297195 字节相同 |
| 2617 | `n = m = 1e5` | 2.24 s / 2.33 s，493541 字节相同 |
| 1975 | `n = 2e4, m = 2e3` | 0.31 s / 0.46 s，18684 字节相同 |
| 4175 | `n = m = 8e4` 随机树 | 2.58 s / 2.79 s，414441 字节相同 |

`big: fail=0`。

**节点池实测**（只 include 单个源文件的独立小驱动，满数据跑完打印 `cnt` 与 `MAXT`）：

| 题目 | 实测节点数 / MAXT | 占用 |
| --- | --- | --- |
| 3380 替罪羊版 | 4670198 / 8000040 | 58% |
| 3380 BIT 版 | 23824814 / 32000160 | 74% |
| 2617 | 12665088 / 13000130 | **97.4%** |
| 1975 | 1498681 / 1600080 | 94% |
| 3332 | 14580667 / 20000400（放大后） | 73% |
| 4175 | 12275860 / 16000200（放大后） | 77% |

3332 和 4175 最初就是**在这里崩的**：`exit=-1073741819`（`0xC0000005`），跑 7~8 s 后挂掉。根因不是移植错，而是原版节点池估小（查询路径上 `down()` 也会建节点），实测数据如上表，放大后 `big` 全过。

## 本集小结

- 树套树的核心是「**外层管一个维度、内层管另一个维度**」，七个题只有三种组合：位置 × 权值（1、2）、位置 × 有序集合（3）、位置 × 权值 + 树上差分（7）。
- 树状数组套权值线段树是这一族里**性价比最高**的形态：BIT 前缀天然可减，「区间」不用再分解，所以题目 4/5/6/7 都是同一套骨架，只换「问什么」。
- 复杂度差一档就是生死线：题目 3 的替罪羊版因为要「二分 + 分解 + 树内 rank」掉到 `O(log^3 n)`，2e5 实测 16 s；换 BIT 版立刻变 4~5 s。
- 节点池是树套树的隐形主角：**查询也会建节点**，原版两个 `MAXT` 都估小了（P3332 差 27%、P4175 差 39%），这是本集唯一动过原版常量的地方。
- 移植细节里最值钱的两条：`left/right` 必须改名 `ls/rs`；BSS 零初始化不等于「语义上的空」，题目 1 必须 `innerBuild` 置 `-1`，否则「缘分 0」会被当成没人。
- 下一集 161 换赛道讲**树链剖分（上）**：这集的题目 7 用 dfn + 树上差分把「路径第 k 大」压成四个 BIT 前缀，而树链剖分是处理路径问题的另一条主线，两套东西正好对照看。