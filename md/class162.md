# 162【挺难】树链剖分-下

> **适用范围**：C · ACM 省选 / 金牌 — 可持久化、树套树、树链剖分、整体二分、CDQ、分块、莫队、点分治，纯 ACM 省选内容

> 本集对应左程云《算法通关》讲解 162，前置是 110（线段树）、118（树上倍增和 LCA、dfs 递归改迭代）、161（树链剖分-上）。

161 把重链剖分讲完了：`dfs1` 求子树大小并选重儿子，`dfs2` 拉出 `dfn`，于是树上一条路径被切成 `O(log n)` 段连续区间，交给线段树。本集是它的下半场，一条线拆成两条：

1. **边权转点权**（题目 1、2、3）——线段树的骨架完全不动，只在「边上存的东西怎么落到点上」这一层做文章。把边权挂到**深度更大**的那个端点，路径查询就变成「点权区间操作 + 最后一段要扣掉 LCA」。三题的难度是递进的：题目 1 只会加、只查单点；题目 2 出现负数和整段取反；题目 3 是「重置 + 增加」两种懒标记叠在一起，发送顺序错了就废。
2. **长链剖分**（题目 4、5、6、7）——换一种「重儿子」的定义：不比子树大小，比**子树深度**。得到的好处是链长总和是 `O(n)`，而且每条链的深度是连续的，于是能支撑两件重链剖分做不到的事：**按深度差 O(1) 跳祖先**（题目 4），和**按深度分层、多个点共用一段 dp 数组**（题目 6、7）。题目 5 是长链剖分最朴素的用法：每条链的「链和」本身就是最优收益。

本集和 163（树上启发式合并）是配套的：都是「借重儿子的结构让总代价降下来」，长链剖分靠的是数组共享的指针偏移，dsu on tree 靠的是保留重儿子的答案表。学完这两集，「重儿子」这个词才算真正用透。

七道题在 `zuo-src` 里都是 Java 双版本：`...1.java` 是老师带手工栈迭代 dfs（`stacksize`/`fse`）和 `StreamTokenizer` 快读的原始版，`...2.java` 换成递归 dfs + `BufferedReader` 的清爽版；**算法本身一致，差在 dfs 和读写的实现方式**。C++ 也照这个分工双版本保留。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 题目1 种草 | 洛谷 P3038 [USACO11DEC] Grass Planting G | [Code01_GrassPlanting1.cpp](../cpp/class162/Code01_GrassPlanting1.cpp)、[Code01_GrassPlanting2.cpp](../cpp/class162/Code01_GrassPlanting2.cpp) | `n m` + `n-1` 行 `u v` 建树 + `m` 行 `P u v`（路径边权 +1）/ `Q u v`（查相邻两点那条边）；每个 Q 输出一行 |
| 题目2 旅游 | 洛谷 P1505 [国家集训队] 旅游 | [Code02_NationalTour1.cpp](../cpp/class162/Code02_NationalTour1.cpp)、[Code02_NationalTour2.cpp](../cpp/class162/Code02_NationalTour2.cpp) | `n` + `n-1` 行 `u v w`（**0 基编号**）+ `m` + `m` 行 `C i w`（第 i 条边改权）/ `N u v`（路径取反）/ `SUM`、`MAX`、`MIN u v`；每条查询一行 |
| 题目3 月下“毛景树” | 洛谷 P4315 | [Code03_UnderMoon1.cpp](../cpp/class162/Code03_UnderMoon1.cpp)、[Code03_UnderMoon2.cpp](../cpp/class162/Code03_UnderMoon2.cpp) | `n` + `n-1` 行 `u v w` + 若干行 `Change k w` / `Cover u v w` / `Add u v w` / `Max u v`，以 `Stop` 结束；每个 Max 一行 |
| 题目4 树上 k 级祖先 | 洛谷 P5903 【模板】树上 k 级祖先 | [Code04_TreeKthAncestor1.cpp](../cpp/class162/Code04_TreeKthAncestor1.cpp)、[Code04_TreeKthAncestor2.cpp](../cpp/class162/Code04_TreeKthAncestor2.cpp) | `n m s` + `n` 个 `father[i]`（0 表示根）+ 由 `s` 现场生成的 `m` 次查询（强制在线）；输出 `xor(i * ans_i)` |
| 题目5 攻略 | 洛谷 P10641 | [Code05_Walkthrough1.cpp](../cpp/class162/Code05_Walkthrough1.cpp)、[Code05_Walkthrough2.cpp](../cpp/class162/Code05_Walkthrough2.cpp) | `n k` + `n` 个点权 + `n-1` 行边；输出选 `k` 条「根到叶」路径并集的最大点权和 |
| 题目6 Dominant Indices | Codeforces 1009F | [Code06_DominantIndices1.cpp](../cpp/class162/Code06_DominantIndices1.cpp)、[Code06_DominantIndices2.cpp](../cpp/class162/Code06_DominantIndices2.cpp) | `n` + `n-1` 行边；输出 `n` 行，第 i 行是「子树 i 内出现次数最多的深度」里最小的那个偏移 |
| 题目7 火热旅馆 | 洛谷 P5904 [POI2014] HOT-Hotels 加强版 | [Code07_HotHotels1.cpp](../cpp/class162/Code07_HotHotels1.cpp)、[Code07_HotHotels2.cpp](../cpp/class162/Code07_HotHotels2.cpp) | `n` + `n-1` 行边；输出两两距离相等的三点组个数 |

七道题都是 ACM 模式、都带 `main`（`int main` 外面包 `#ifndef NO_MAIN`），方便 [tests.cpp](../cpp/class162/tests.cpp) 用 `#define NO_MAIN` 直接调用里面的函数做对拍。

两版的约定是固定的：**`...1.cpp` 忠实转写 Java 原始版**——保留 `ReaderWriter` 手写快读，01–05 还保留 Java 那套 `fse[][0..2]` 手工栈迭代 dfs，06 的 `1` 版同样用显式栈，所以 `n = 10⁶` 的长链也不爆栈；**`...2.cpp` 换 `std::cin`/`std::cout` + 递归 dfs**，算法、数组布局、输出一字不改（07 两版都是递归，`n` 只有 `10⁵`）。想对照「老师怎么写的」看 `1`，想抄成自己的板子看 `2`。

## 逐题讲解

### 题目1 种草（洛谷 P3038）

**问题**：树边权初始全 0。`P u v` 把 `u→v` 路径上每条边 +1，`Q u v` 查 `u,v` 之间那条边的边权（题面保证 u、v 相邻）。

**思路**：边权转点权的标准做法——把边 `(u, fa[u])` 的权记在 `u` 这个点上。于是路径 `u→v` 上所有边的权 = 路径上除 LCA 之外所有点的点权。所以：

- 路径加：`while (top[x] != top[y])` 一段段加，最后 `x,y` 在同一链上时，加 `[min(dfn[x],dfn[y]) + 1, max(...)]` —— 那个 `+1` 就是跳过 LCA，因为 LCA 对应的边不在路径上。
- 单点查：`Q u v` 直接查 `max(dfn[u], dfn[v])` 那个点（深的那个），不用跳链。

**关键代码**（[Code01_GrassPlanting1.cpp](../cpp/class162/Code01_GrassPlanting1.cpp)）：

```cpp
void pathAdd(int x, int y, int v) {
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			add(dfn[top[y]], dfn[y], v, 1, n, 1);
			y = fa[top[y]];
		} else {
			add(dfn[top[x]], dfn[x], v, 1, n, 1);
			x = fa[top[x]];
		}
	}
	// x和y的最低公共祖先，点权不增加！
	add(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), v, 1, n, 1);
}

// 返回x和y之间这条边的边权
int edgeQuery(int x, int y) {
	int downv = std::max(dfn[x], dfn[y]);
	return query(downv, 1, n, 1);
}
```

线段树只有 `sum[]` + `addTag[]`：`lazy(i, v, len)` 里 `sum[i] += v * len`，`down` 时把父标记按左右区间长度推下去，`query` 走单点、沿途 `down` 即可。

**边界/易错点**：
- 最后一段的 `+1` 最常漏。漏了就会把 LCA 的点权也加上，等于凭空给「LCA 到父亲那条边」加了权。
- `Q` 不用线段树区间查，直接单点查；写成 `query(dfn[u], dfn[v])` 也对但慢。
- `dep[top[x]] <= dep[top[y]]` 用 `<=`，两边深度相同时往 y 走；只要每次都让较浅的链顶那一侧上跳就不会死循环。

**复杂度**：每次操作 `O(log²n)`，总 `O(m log²n)`，空间 `O(n)`。

### 题目2 旅游（洛谷 P1505）

**问题**：边权可正可负。`C i w` 改第 i 条边，`N u v` 把路径上所有边取反，`SUM/MAX/MIN u v` 查路径和/最大/最小。

**思路**：还是边权转点权，只是线段树要多维护一个「取反」标记。取反对三个信息的作用是：

```
sum   → -sum
max   → -min(旧)
min   → -max(旧)
```

这三个值必须**同时**用旧值算，所以要先存 `tmp = maxv[i]`。标记是可叠加的：再来一次取反就抵消（`negativeTag[i] = !negativeTag[i]`），不需要 `max` 之类的复合。

**关键代码**（[Code02_NationalTour1.cpp](../cpp/class162/Code02_NationalTour1.cpp)）：

```cpp
void lazy(int i) {
	sumv[i] = -sumv[i];
	int tmp = maxv[i];
	maxv[i] = -minv[i];
	minv[i] = -tmp;
	negativeTag[i] = !negativeTag[i];
}

void down(int i) {
	if (negativeTag[i]) {
		lazy(i << 1);
		lazy(i << 1 | 1);
		negativeTag[i] = false;
	}
}
```

路径查询 `pathSum/pathMax/pathMin` 与题目 1 的 `pathAdd` 同构，最后一段同样是 `min(dfn)+1` 起跳掉 LCA。

**边界/易错点**：
- **题面是 0 基编号**：`main` 里读边端点要 `+1`，`C i w` 的 `i` 是边的输入顺序（1 基），不要 `+1`。我第一次手写样例就踩了这个坑：树只有 4 个点却查 `SUM 2 4`（0 基的 4 号点不存在），程序在 `query(0,0)` 上无限递归直接 `0xC0000005`。**评测数据不会给你越界点，但自己构造样例时一定要按 0..n-1 来**。
- 这份实现里 `init` 把 `maxv/minv` 直接清 0 是安全的：`prepare` 会把每条边的权写进它深端点那个叶子，根那一格（`dfn = 1`）永远是 0，而路径查询的最后一段从 `min(dfn)+1` 开始、永远碰不到它。但一旦你把某段查询的范围扩到包含根，就必须改成 `maxv = -INF`、`minv = +INF`。
- `lazy` 里三个赋值有顺序依赖，写成 `maxv[i] = -minv[i]; minv[i] = -maxv[i];` 就全错了。
- C++ 里 `next` 是 `std::next`，边数组名改成 `nxt`，`max/min` 改成 `maxv/minv`。

**复杂度**：`O((n + m) log²n)`。

### 题目3 月下“毛景树”（洛谷 P4315）

**问题**：边权，四种操作：`Change k w` 单边改权、`Cover u v w` 路径赋值、`Add u v w` 路径加、`Max u v` 路径最大值。以 `Stop` 结束。

**思路**：在题目 2 的骨架上去掉「取反」，换成「赋值 + 加」两种懒标记。关键是 `down` 的发送顺序：**先发重置，再发增加**。因为一次重置会作废之前所有的加法，如果先加后重置，加法白做且语义错乱。`updateLazy`（重置）里要顺手把 `addTag[i]` 清零，`change[i]` 存重置的值。

**关键代码**（[Code03_UnderMoon1.cpp](../cpp/class162/Code03_UnderMoon1.cpp)）：

```cpp
void addLazy(int i, int v) {
	maxv[i] += v;
	addTag[i] += v;
}

void updateLazy(int i, int v) {
	maxv[i] = v;
	addTag[i] = 0;
	updateTag[i] = true;
	change[i] = v;
}

void down(int i) {
	// 注意！重置的懒标记一定要在，增加的懒标记之前发送
	// 因为重置操作会取消掉之前所有的增加操作
	if (updateTag[i]) {
		updateLazy(i << 1, change[i]);
		updateLazy(i << 1 | 1, change[i]);
		updateTag[i] = false;
	}
	if (addTag[i] != 0) {
		addLazy(i << 1, addTag[i]);
		addLazy(i << 1 | 1, addTag[i]);
		addTag[i] = 0;
	}
}
```

`Change k w` 是单点重置：`update(dfn[深端点], dfn[深端点], w)`，走一遍 `down` 落到叶子。

**边界/易错点**：
- `down` 顺序反了（先 add 后 cover）会在「先加后覆盖」的操作序列上出错，对拍很容易抓出来。
- `Change` 用的是**边的输入顺序**，不是点编号；要找这条边更深的端点：`downv = dep[arr[k][0]] > dep[arr[k][1]] ? arr[k][0] : arr[k][1]`。
- 只维护 `maxv`，所以 `up` 只有一个 `max`，比题目 2 轻。
- `Stop` 要单独判，用 `while (std::cin >> op && op != "Stop")` 或者读到 `Stop` 就 `break`。

**复杂度**：`O((n + 操作数) log²n)`。

### 题目4 树上 k 级祖先（洛谷 P5903）

**问题**：`n ≤ 5×10⁵`，`m ≤ 5×10⁶`，强制在线，每次问点 `x` 的 `k` 级祖先（`k ≤ dep[x]`）。

**思路**：长链剖分的招牌应用——**O(1) 单次查询**。要点有三层：

1. 长链剖分：重儿子取「子树深度最大」的儿子，`len[u] = len[son[u]] + 1`。每条链的链顶 `u` 额外存两份表：`upArr[dfn[u] + i]` = 沿链顶往上第 i 级祖先（顺着 `stjump` 跳），`downArr[dfn[u] + i]` = 沿重儿子往下第 i 级（顺着 `son` 走）。因为所有链的 `len` 加总是 `O(n)`，两份表合起来 `O(n)`。
2. 树上倍增求 `stjump[x][j]`，再用 `high[k] = floor(log2(k))` 做第一步大跳。
3. 查询 `query(x, k)`：先跳 `2^high[k]` 级，剩下 `k' < 2^high[k]`；再跳到 `x` 所在链的链顶 `top[x]`，把链表转成「链顶的上表/下表偏移」查一次，`O(1)`。

**关键代码**（[Code04_TreeKthAncestor1.cpp](../cpp/class162/Code04_TreeKthAncestor1.cpp)）：

```cpp
int query(int x, int k) {
	if (k == 0) {
		return x;
	}
	if (k == (1 << high[k])) {
		return stjump[x][high[k]];
	}
	x = stjump[x][high[k]];
	k -= 1 << high[k];
	k -= dep[x] - dep[top[x]];
	x = top[x];
	return (k >= 0) ? getUp(x, k) : getDown(x, -k);
}
```

为什么 `O(1)`：跳完 `2^high[k]` 后剩下的 `k` 小于这个 2 的幂，而 `x` 所在链的链长 `len[top[x]] ≥ 2^high[k] > k`，所以链顶的上/下表足够覆盖，一次下标就够。

**边界/易错点**：
- 查询是**现场生成**的：`x = (get(s) ^ lastAns) % n + 1`，`k = (get(s) ^ lastAns) % dep[x]`，其中 `get()` 是 `x ^= x<<13; x ^= x>>17; x ^= x<<5;`。Java 用 `long` + `& 0xffffffffL` 模拟无符号 32 位，C++ 直接 `unsigned int`。
- `high[]` 要预处理到 `n`：`high[i] = high[i >> 1] + 1` 或 `31 - __builtin_clz(i)`。
- `stjump` 的空间是 `n × log n`，`5×10⁵ × 19` 的 `int` 约 38 MB，得开静态数组。
- `getUp`/`getDown` 用链顶的 `dfn` 做基准，所以 `dfs2` 里必须让重儿子**连续**分配 `dfn`。
- 答案用 `ans ^= 1LL * i * lastAns` 累加，`long long`。

**复杂度**：预处理 `O(n log n)`，每次查询 `O(1)`，空间 `O(n log n)`。

### 题目5 攻略（洛谷 P10641）

**问题**：点权为正，从根 1 出发走 `k` 条到叶子的路径，求这些路径**并集**的最大点权和。

**思路**：贪心 + 长链剖分。关键观察：每条「根到叶」的路径可以按长链拆开，任何一条路径的权值恰好等于它覆盖的那些链的「链和」之和。于是最优解就是**把链和从大到小取前 k 个**——因为链和为正，取前 k 大不会亏，而且任意 k 个链顶互不相同的链都能拼出 k 条路径。

实现上 `money[u] = money[son[u]] + arr[u]`（沿链往下累），选重儿子时直接比 `money` 而不是比深度。最后把所有满足 `top[i] == i` 的 `money[i]` 排序取最大的 `k` 个。

**关键代码**（[Code05_Walkthrough2.cpp](../cpp/class162/Code05_Walkthrough2.cpp)）：

```cpp
for (int e = head[u]; e > 0; e = nxt[e]) {
	int v = to[e];
	if (v != f) {
		if (son[u] == 0 || money[son[u]] < money[v]) {
			son[u] = v;
		}
	}
}
fa[u] = f;
money[u] = money[son[u]] + arr[u];
```

```cpp
long long compute() {
	int len = 0;
	for (int i = 1; i <= n; i++) {
		if (top[i] == i) {
			sorted[++len] = money[i];
		}
	}
	std::sort(sorted + 1, sorted + len + 1);
	long long ans = 0;
	for (int i = 1, j = len; i <= k; i++, j--) {
		if (j < 1) break;
		ans += sorted[j];
	}
	return ans;
}
```

**边界/易错点**：
- `k` 可能大于链的条数（叶子比 k 少）。老师的 Java 里这里会越界，C++ 版加了 `if (j < 1) break;`，此时答案就是全树点权和——因为所有链都被取了。
- `money` 和答案用 `long long`（`2×10⁵ × 权值`）。
- 必须是**正权**这个贪心才成立，负数就不能取前 k 大了。
- 递归深度可达 `2×10⁵`，跑的时候要加大栈（`-Wl,--stack,268435456`）。

**复杂度**：`O(n log n)`（排序），空间 `O(n)`。

### 题目6 Dominant Indices（Codeforces 1009F）

**问题**：`n ≤ 10⁶`，对每个点 `u` 求最小的 `d`，使「子树 `u` 内深度为 `dep[u]+d` 的点数」最多。

**思路**：长链剖分优化树上 dp。设 `dp[u][i]` = 子树 `u` 中深度为 `dep[u]+i` 的点数。暴力合并是 `O(n²)`（每个点都要开一层数组、还要合并）。长链剖分把 `dp[u]` 直接放在重儿子的数组上：`dp[u]` 就是 `dp[son[u]]` 前面加一格——用一个**全局一维数组 + dfn 偏移**实现，`dp[dfn[u] + i]`。

于是：先递归重儿子（`dp` 直接继承，`ansx[u] = ansx[son[u]] + 1`），再对每个轻儿子 `v`，只把 `v` 的 `len[v]` 个位置并进来，并就地更新答案。所有轻儿子的 `len` 之和是 `O(n)`，所以总复杂度 `O(n)`。

**关键代码**（[Code06_DominantIndices2.cpp](../cpp/class162/Code06_DominantIndices2.cpp)）：

```cpp
void dfs2(int u, int fa) {
	dfn[u] = ++cntd;
	setdp(u, 0, 1);
	ansx[u] = 0;
	if (son[u] == 0) return;
	dfs2(son[u], u);
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != fa && v != son[u]) dfs2(v, u);
	}
	ansx[u] = ansx[son[u]] + 1;          // 继承重儿子的答案，整体下移一格
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != fa && v != son[u]) {
			for (int i = 1; i <= len[v]; i++) {
				setdp(u, i, getdp(u, i) + getdp(v, i - 1));
				if (getdp(u, i) > getdp(u, ansx[u]) ||
				    (getdp(u, i) == getdp(u, ansx[u]) && i < ansx[u])) {
					ansx[u] = i;
				}
			}
		}
	}
	if (getdp(u, ansx[u]) == 1) ansx[u] = 0;   // 只有自己 → 答案是 0
}
```

**边界/易错点**：
- **任何循环都不能是「长链长度」规模**。合并轻儿子时只能循环 `i ≤ len[v]`（轻链长），如果写成 `i ≤ len[u]` 就退化成 `O(n²)`——这题 `n = 10⁶`，正是拿这个卡人。
- 「最小值优先」：值相同时要取更小的 `i`，判断里那个 `== && i < ansx[u]` 不能少。
- 最后 `if (getdp(u, ansx[u]) == 1) ansx[u] = 0;`：当所有深度都只有 1 个点时（比如一条长链），答案应为 0。
- `dfs2` 里轻儿子的递归必须**放在**重儿子之后，否则数组偏移全乱。
- 答案要按 1..n 输出，别按 dfn 顺序。

**复杂度**：`O(n)`，空间 `O(n)`。

### 题目7 火热旅馆（洛谷 P5904）

**问题**：`n ≤ 10⁵`，统计三元组 `(x,y,z)`（无序）使两两距离相等。

**思路**：长链剖分 + 双数组 dp，这题的 `g` 是关键。树上三点两两等距，等价于存在中心 `p`，三点在 `p` 的三个**不同**子树里、到 `p` 的距离都是 `d`（或一条长臂上两点 + 另一侧一点）。做法是树上合并时一边合并一边计数：

- `f[u][i]`：子树 `u` 中到 `u` 距离为 `i` 的点数。
- `g[u][i]`：子树 `u` 中**已经配好两个点**、还需要一个点来 `u` 的方向、距离 `u` 为 `i` 的「半成品三元组」数（即这两点到 `u` 的距离差，使得第三个点取 `u` 上方距离 `i` 的位置时三点等距）。

合并轻儿子 `v` 时分**三个循环**，顺序不能换：先统计答案（用的都是「合并前」的 `g[u]`、`f[u]`），再更新 `g`，最后更新 `f`。挤成一个循环的话，`v` 自己贡献的数据会立刻混进 `u`，答案就重复计数了：

```cpp
for (int i = 0; i <= len[v]; i++) {          // 1. 先统计
	if (i < len[u] && i - 1 >= 0) ans += getg(u, i) * getf(v, i - 1);
	if (i > 0 && i + 1 < len[v])  ans += getf(u, i) * getg(v, i + 1);
}
for (int i = 0; i <= len[v]; i++) {          // 2. 再更新 g
	if (i + 1 < len[v]) setg(u, i, getg(u, i) + getg(v, i + 1));
	if (i - 1 >= 0)     setg(u, i, getg(u, i) + getf(u, i) * getf(v, i - 1));
}
for (int i = 0; i <= len[v]; i++) {          // 3. 最后更新 f
	if (i - 1 >= 0) setf(u, i, getf(u, i) + getf(v, i - 1));
}
```

- `ans += getg(u, i) * getf(v, i - 1)`：`u` 这边已经配好两点、只差一个距离 `i` 的点；`v` 这边正好有 `getf(v, i-1)` 个点到 `v` 距离 `i-1`，也就是到 `u` 距离 `i`。
- `ans += getf(u, i) * getg(v, i + 1)`：反过来，`u` 这边提供第三个点，`v` 那边是半成品。

**关键代码**（[Code07_HotHotels2.cpp](../cpp/class162/Code07_HotHotels2.cpp)）：两个数组都用链顶偏移共享，`f` 每个点一格，`g` 每个链要 2 倍链长（因为要往父节点方向推一格）：

```cpp
void dfs2(int u, int top) {
	fid[u] = cntd++;
	if (son[u] == 0) {
		gid[u] = fid[top] * 2;
		return;
	}
	dfs2(son[u], top);
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != son[u] && v != fa[u]) dfs2(v, v);
	}
	gid[u] = gid[son[u]] + 1;
}
```

**边界/易错点**：
- `g` 的下标会**负向**使用（`i + 1` 越界到链顶之上），所以 `g` 的空间要是 `f` 的两倍，且 `gid[叶] = fid[top] * 2`——这是左神代码里最容易看漏的一行。
- `setf(u, 0, 1)` 必须在 `dfs3` 一开始就做（自己这个点，即「到 u 距离 0 的点有 1 个」）。
- 合并循环里 `i - 1 >= 0`、`i + 1 < len[v]`、`i < len[u]` 的越界判断都要有，少一个就 RE。
- `ans += getg(u, 0)` 写在 `dfs3(u)` 的**结尾**，每个点加一次（以 `u` 为最高点的三元组在这里结账），不是全局只加一次。
- 答案是 `long long`（`n = 10⁵` 时菊花图是 `C(99999,3) ≈ 1.7×10¹⁴`）。

**复杂度**：`O(n)`，空间 `O(n)`。

## 完整测试与对拍

**编译**：`g++ -std=c++17 -O2 -Wall -Wextra`，14 个 cpp + `tests.cpp` 共 15 个可执行文件全部零 warning。`TEMP`/`TMP` 先指到 `toolchain\tmp`。05/06/07 的递归版和 `tests.exe` 要额外加 `-Wl,--stack,268435456`——不加我实测直接 `0xC00000FD` 栈溢出（`tests.exe` 里有 10⁶ 点长链用例，链长等于递归深度）。

**1）`tests.cpp` 对拍（真实跑过，15 组全部通过，`cases=15 fail=0`）**

做法是 `#define NO_MAIN` 后把 14 个 cpp 包进命名空间 `#include` 进来，直接调函数（namespace 名不能当模板参数传，所以用宏 `RUN01(M,START,OUT)`…`RUN07(M,BUILD,START,OUT)` 展开）。测试逻辑：

- `Code01`：随机树 + 随机 `P/Q`，暴力用 BFS 求路径边，300 组。
- `Code02`：随机树 + 随机 `C/N/SUM/MAX/MIN`，暴力 BFS 求路径边；300 组；加 20 万点长链整段取反后求和。
- `Code03`：随机 `Change/Cover/Add/Max`，暴力 BFS；300 组；加 10 万点长链 `Cover 7` 再 `Add 3`，期望 `Max = 10`。
- `Code04`：随机树随机 `(x,k)`，暴力逐级跳父亲；300 组；加 10 万点 1 万次查询（`k ≤ 50`）。
- `Code05`：随机树 + 随机 `k`（含 `k` 大于叶子数），暴力枚举叶子子集、按 2-进制取并集点权和；300 组；加菊花图 10 万点（`k=1` 得 2，`k=10⁵` 得全树权和）。
- `Code06`：随机树，`O(n²)` 逐点 BFS 同时用 parent 判祖先求每个点的答案；200 组；加 10⁶ 长链（答案必须全 0）。
- `Code07`：随机树，`O(n³)` 枚举三点 + BFS 判是否两两等距；200 组；加菊花图 10 万点（`C(99999,3)`）、10 万点长链（必为 0）、`n=1`（必为 0）。

**2）各 `main` 的手搓样例（真实跑过）**

- 题目 1：`4 点链` + `P 1 4 / Q 2 3 / P 1 2 / Q 1 2` → 两版都输出 `1`、`2`。
- 题目 2（0 基编号）：`n=4`，边 `0-1(1) 1-2(2) 2-3(3)`，操作 `SUM 1 3 / MAX 1 3 / MIN 1 3 / N 1 3 / SUM 1 3` → 两版都是 `5 3 2 -5`。
- 题目 3：`4 点链` 权 `1,2,3`，`Max 1 4 / Add 2 3 1 / Max 1 4 / Cover 1 4 5 / Max 2 3 / Change 2 9 / Max 1 4 / Stop` → 两版都是 `3 3 5 9`。
- 题目 4：输入 `5 3 12345` + 父亲 `0 1 2 3 4`（一条链），两版输出一致。
- 题目 5：`5 2` + 权 `1 2 3 4 5` + 边 `1-2 1-3 2-4 2-5` → 两版都输出 `12`（链 `1-2-5` 权 8 + 叶子 4 的权 4）。
- 题目 6：`4 点链` → 两版都输出 `0 0 0 0`。
- 题目 7：菊花图 `n=4` → 两版都输出 `1`；`4 点链` 情形在随机对拍里覆盖。

**3）已知未验证项**：题目 4、7 **没跑洛谷原题样例**（手上没有题面样例数据），只做了上面的一致性检查和随机对拍；题目 5、6 同样只有手搓样例 + 对拍。所有题目都没在洛谷上提交过。

## 本集小结

1. **边权转点权是「一次减法」**：边权挂深端点，路径查询拆链后最后一段从 `min(dfn)+1` 开始，那个 `+1` 就是扣掉 LCA。三个边权题共用这一个骨架，区别只在线段树维护什么信息、懒标记怎么叠。
2. **多标记的发送顺序是硬约束**：题目 2 的「取反」可以自抵消，只要三个值同步改；题目 3 的「重置」必须早于「增加」发送，且重置时清空 `addTag`——顺序错了在「先加后覆盖」的序列上必炸。
3. **长链剖分的重儿子按「子树深度」选**，好处是链长总和 `O(n)`、每条链深度连续。这带来两个能力：题目 4 的 `O(1)` k 级祖先（链顶的上/下表 + 一次倍增大跳），和题目 6/7 的 dp 数组共享（`dfn` 偏移 + 重儿子继承）。
4. **抖机灵的两个边界**：题目 5 的 `k` 可能超过链数（答案退化成全树和），题目 6 的合并循环只能是轻链长度（写成链长就 `O(n²)`，`n=10⁶` 直接 TLE）。
5. **题目 7 的 `g` 数组是「半成品」**：记录「已选两点、还差一个」的组合数，`g` 要往父方向推一格，所以空间翻倍、`gid[叶] = fid[top] * 2`；这是整集里最需要画图才能看懂的一段。
6. 下一集是 163：**树上启发式合并（dsu on tree）**——同样围绕「重儿子」做文章，但换成了「保留重儿子的答案表、暴力清空轻儿子」的思路，正好和本集的长链剖分互补。