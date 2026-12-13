# 161【挺难】树链剖分-上：重链剖分模版 + 七道结合线段树的题

> 视频：[算法讲解161（B站 · 左程云）](https://www.bilibili.com/video/BV11w9nY6EKq)

> **适用范围**：C · ACM 省选 / 金牌 — 可持久化、树套树、树链剖分、整体二分、CDQ、分块、莫队、点分治，纯 ACM 省选内容

**本集解决什么**：把「树上路径」和「树上子树」两类操作，一次性翻译成线段树上的区间操作。办法只有一条——按**重儿子**把树剖成若干条链，再按「先重儿子」的 dfs 序重新编号（`dfn`），于是两条性质同时成立：每条重链在 `dfn` 上连续，每棵子树也在 `dfn` 上连续。路径被切成 `O(log n)` 段链、每段是一段连续区间；子树干脆就是一段连续区间。七道题都在这个骨架上，逐题只多加一样东西：加一个赋值标记、多维护两个字段、多一个方向、多一个换根判断。

**先学什么**：PPT 第 1 页原话是「讲解110 - 线段树」「讲解118 - 树上倍增和LCA、dfs递归函数改迭代的技巧」「讲解123 - 换根dp」，并注明「本节课题目7需要」。对应 [110 线段树专题1-线段树原理和代码详解](../notes/class110.html)、[118 树上问题专题1-树上倍增和LCA-上](../notes/class118.html)、[123 树上问题专题6-换根dp](../notes/class123.html)。110 提供「区间加 / 区间查」这个底座；118 给两样东西——往上跳的直觉（树剖求 LCA 就是它的简化版）和**把递归 dfs 改写成手写栈**的通用套路（本集版本 1 的 `dfs3/dfs4` 全是这个套路）；123 是题目 7 换根查询的思想来源。

## 题目目录

- [Code01 重链剖分模版（P3384）](#p1)
- [Code02 求 LCA（P3379）](#p2)
- [Code03 树的统计（P2590）](#p3)
- [Code04 软件包管理器（P2146）](#p4)
- [Code05 染色（P2486）](#p5)
- [Code06 旅游（P3976）](#p6)
- [Code07 遥远的国度（P3979）](#p7)

**文件**：每题两版，`...1.cpp` 是**保留手写栈**的版本（`fse[MAXN][3]` 当栈、`dfs3/dfs4`，对应原 Java 版 `main` 的调用方式，递归版 `dfs1/dfs2` 留在文件里当对照）；`...2.cpp` 是**只留递归**的版本（C++ 的栈够深，递归版更短，逻辑与版本 1 逐行对应）。两版的线段树、路径操作、子树操作完全一致，区别只在两遍 dfs 怎么写，输出逐字节相同。对拍脚本是 [tests.cpp](../cpp/class161/tests.cpp)（只测 Code01 的结构不变量 + 暴力）和 [tests.py](../cpp/class161/tests.py)（七题全部对拍 + 大数据互拍）。

| 题 | 文件 | 原题 |
| --- | --- | --- |
| 01 | [Code01_HLD1.cpp](../cpp/class161/Code01_HLD1.cpp) / [Code01_HLD2.cpp](../cpp/class161/Code01_HLD2.cpp) | [P3384](https://www.luogu.com.cn/problem/P3384) |
| 02 | [Code02_LCA1.cpp](../cpp/class161/Code02_LCA1.cpp) / [Code02_LCA2.cpp](../cpp/class161/Code02_LCA2.cpp) | [P3379](https://www.luogu.com.cn/problem/P3379) |
| 03 | [Code03_PathMaxAndSum1.cpp](../cpp/class161/Code03_PathMaxAndSum1.cpp) / [...2.cpp](../cpp/class161/Code03_PathMaxAndSum2.cpp) | [P2590](https://www.luogu.com.cn/problem/P2590) |
| 04 | [Code04_PackageManager1.cpp](../cpp/class161/Code04_PackageManager1.cpp) / [...2.cpp](../cpp/class161/Code04_PackageManager2.cpp) | [P2146](https://www.luogu.com.cn/problem/P2146) |
| 05 | [Code05_Coloring1.cpp](../cpp/class161/Code05_Coloring1.cpp) / [...2.cpp](../cpp/class161/Code05_Coloring2.cpp) | [P2486](https://www.luogu.com.cn/problem/P2486) |
| 06 | [Code06_Tourism1.cpp](../cpp/class161/Code06_Tourism1.cpp) / [...2.cpp](../cpp/class161/Code06_Tourism2.cpp) | [P3976](https://www.luogu.com.cn/problem/P3976) |
| 07 | [Code07_FarAway1.cpp](../cpp/class161/Code07_FarAway1.cpp) / [...2.cpp](../cpp/class161/Code07_FarAway2.cpp) | [P3979](https://www.luogu.com.cn/problem/P3979) |

---

## 一、Code01：重链剖分模版（P3384）

**关键观察**：`siz` 最大的儿子叫重儿子，重儿子接起来叫重链，链头记 `top`。按「先走重儿子」的 dfs 序给点上号，得到两条正好互补的性质：**重链连续**（`top` 相同的点 `dfn` 连续），**子树连续**（子树是 `[dfn[u], dfn[u]+siz[u]-1]`）。路径能切段，是因为每跳一次链头，所在子树的规模至少翻倍，所以最多跳 `O(log n)` 次。

**状态与不变量**：`dfn` 必须是 `1..n` 的排列；`seg[dfn[u]] == u`；`top[u]` 必须是 `u` 的祖先；`son[u]` 必须是 `siz` 最大的那个儿子；子树区间是闭区间 `[dfn[u], dfn[u]+siz[u]-1]`。这五条被 `tests.cpp` 单独当不变量测，任何一条破了后面全错。

**关键一步**：迭代版 `dfs4` 用 `edge == -1 / -2 / 其他` 三态区分「刚进节点」「重儿子回来了」「继续扫轻边」，靠 `push` 顺序保证重儿子**先进先出**：

```cpp
		if (son[first] == 0) continue;
		push(first, second, -2);       // 先压「回来处理轻儿子」
		push(son[first], second, -1);  // 再压「立刻去重儿子」→ 它先出栈，dfn 接着排
```

路径操作的最后一段，`x`、`y` 已同链，但谁在上面取决于 `dep`，所以端点必须 `min/max`：

```cpp
	add(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), v, 1, n, 1);
```

**边界与易错**：

1. `MOD` 从输入读（可以小到 1），所有 `sum`、`addTag` 都要 `% MOD`，`up` 也要。
2. `lazy` 的增量和长度必须是 `long long`：`v * len` 最大到 `1e14`，C++ 版签名写的就是 `lazy(int i, long long v, int len)`，少了这个 `long long` 直接溢出。
3. 建树叶子用 `arr[seg[l]]`，不是 `arr[l]`——`dfn` 是重排后的编号，忘了反查是最常见的错。
4. `root` 由输入给出，不一定是 1；`dfs3()` 从 `root` 入栈、`dfs4()` 以 `(root, root)` 起手。版本 2 的递归入口同理传 `root`。
5. `n = 1` 时没有边，`dfs3/dfs4` 仍要正确设好 `fa/dep/siz/top/dfn`；`pathAdd(1,1)`、`subtreeSum(1)` 都得对。
6. 迭代 `dfs4` 的 `-2` 阶段要 `edge = head[first]` 重新从第一条边扫，不能接着用旧游标。

**自测**：

```
5 6 1 1000
1 2 3 4 5
1 2
1 3
3 4
3 5
1 4 5 10
2 4 5
3 3 1
4 3
1 1 2 7
2 1 5
```

输出 `42 / 45 / 38`（本次已运行，两版一致）。手推：路径 4-3-**5 含节点 3**，加 10 后 3、4、5 变 `13,14,15`，和是 42；子树 3 加 1 后为 `14,15,16`，和 45；最后 `1-3-5` 是 `8+14+16=38`。这组专抓「忘了路径中间点」和「`dfn` 没反查」——把 3 漏掉就是 32/35/28。

**复杂度**：预处理 `O(n)`；每次路径操作 `O(log² n)`（`O(log n)` 段 × 每段 `O(log n)`），每次子树操作 `O(log n)`；空间 `O(n)`。

---

## 二、Code02：求 LCA（P3379）

**关键观察**：求 LCA 只要剖分的一半——`fa / dep / top`，**根本不需要 `dfn` 和 `seg`**。`top` 不同时让「链头更深」的那个点上跳到 `fa[top]`；`top` 相同时 `dep` 小的就是 LCA。因为每跳一次链头规模至少翻倍，单次 `O(log n)`。

**关键一步**：

```cpp
	while (top[a] != top[b]) {
		if (dep[top[a]] <= dep[top[b]]) b = fa[top[b]];
		else                            a = fa[top[a]];
	}
	return dep[a] <= dep[b] ? a : b;
```

**边界与易错**：

1. 跳的是 `a = fa[top[a]]`，不是 `a = top[a]`；写完忘了把 `a` 抬到链头的父亲就会死循环。
2. `n = 5×10⁵` 的**链**上递归 `dfs` 深 5e5 层：版本 1 用 `dfs3/dfs4` 手写栈，版本 2 用递归但**必须**带 `-Wl,--stack,268435456`（本仓库编译命令统一带了）。两个版本都别把 `fse` 开小：`fse[MAXN][3]` 约 6 MB。
3. 头节点按输入给的 `root` 走，不要写死 1。
4. 乘 2 的邻接数组要 `MAXN << 1`，`cnt` 从 1 开始（`head` 用 0 当空）。

**自测**：

```
5 4 1
1 2
1 3
3 4
3 5
4 5
2 3
4 4
5 1
```

输出 `3 / 1 / 4 / 1`（本次已运行，两版一致）。第 3 行 `4 4` 抓「同点询问」——若先跳再判会返回父节点；第 4 行抓「`root` 参与询问」。

**复杂度**：预处理 `O(n)`，单次询问 `O(log n)`，空间 `O(n)`。

---

## 三、Code03：树的统计（P2590）

**关键观察**：点权是**输入给的初值**、只有单点改，所以线段树**不需要任何懒标记**；但要在同一棵树上同时维护 `max` 和 `sum` 两份信息。`CHANGE` 是「把点权改成 y」，不是加；`QMAX / QSUM` 走路径。

**关键一步**：`up` 同时合并两份，路径查询各自累加：

```cpp
void up(int i) {
	sumv[i] = sumv[i << 1] + sumv[i << 1 | 1];
	maxv[i] = std::max(maxv[i << 1], maxv[i << 1 | 1]);
}
```

路径上同链的收尾段同样要 `min/max`；`queryMax` 的初值用 `-INF`（本文件 `INF = 10000001`，点权下限 `-30000`，够）。

**边界与易错**：

1. Java 里字段能叫 `max` / `sum`，C++ 里 `max` 撞 `std::max`，所以改叫 `maxv` / `sumv`；调用处别漏改。
2. `m = 0` 是合法的：读完 `m` 直接结束，不要假设至少有一次操作。
3. 输入顺序是「先 `n`、再 `n-1` 条边、**再** `n` 个点权、再 `m`」，和常见的「先点权后边」相反。
4. `CHANGE x y` 里 `y` 可正可负，`update` 是覆盖不是累加。
5. `sumv` 用 `int` 够（`3×10⁴ × 3×10⁴ = 9×10⁸ < 2³¹`），但别把它和 Code01 的 `long long` 混着记。

**自测**：

```
5
1 2
1 3
3 4
3 5
-2 7 5 3 -4
7
QMAX 4 5
QSUM 1 4
CHANGE 3 10
QMAX 1 4
QSUM 2 5
CHANGE 5 0
QSUM 4 5
```

输出 `5 / 6 / 10 / 11 / 13`（本次已运行，两版一致）。路径 4-3-5 是 `3,5,-4` → max 5；`1-3-4` 是 `-2+5+3=6`；改 3 号点为 10 后 `1-3-4` 的 max 变 10；`2-1-3-5` 是 `7-2+10-4=11`；5 号点改 0 后 `4-3-5` 是 `3+10+0=13`。这组专抓**负数点权**：`queryMax` 初值若写 0，`QMAX 4 5` 不会错（有正数），但把点权全设负就会错成 0。

**复杂度**：预处理 `O(n)`；`CHANGE` `O(log n)`，`QMAX / QSUM` `O(log² n)`；空间 `O(n)`。

---

## 四、Code04：软件包管理器（P2146）

**关键观察**：依赖关系是一棵**以 0 号包为根**的树（每个包只依赖一个，所以是树不是图）。「安装 x」= 把**根到 x 的整条路径**置 1（依赖链全装上）；「卸载 x」= 把 **x 的整棵子树**置 0（依赖它的全卸掉）。问「改变了几个包」不需要额外统计，**只要记录操作前后 `sum[1]` 的差**。

**关键一步**：一次操作 = 一次区间赋值 + 一次全局读：

```cpp
int install(int x) {
	int pre = sum[1];
	pathUpdate(x, 1);            // 根到 x 全置 1
	int post = sum[1];
	return post > pre ? post - pre : pre - post;
}
```

`uninstall` 换成 `update(dfn[x], dfn[x] + siz[x] - 1, 0, ...)`。因为置 1 / 置 0 是**幂等**的，重复安装时 `pre == post`，自然返回 0，不用特判「已安装」。

**边界与易错**：

1. 输入是 **0 基编号**，读入后统一 `+1`（边、操作参数都要加），根固定为 1（原 0 号包）。
2. 赋值懒标记要**两个字段**：`bool updateTag` 表「有没有待下推的赋值」、`change` 存赋的值。只用一个 `change!=0` 当标记不行——这里恰好值只有 0/1，用 0 当「无标记」也会把「置 0」和「没标记」混起来，所以原版才额外用 `updateTag`。
3. Java 里字段和方法同名 `update` 合法，C++ 不行，字段改叫 `updateTag`。
4. 注释写「`n、m ≤ 10⁶`」但数组是 `MAXN = 100001`。P2146 题面实际是 `n, q ≤ 10⁵`（已核对官方题面数据范围表：测试点最大 `n = q = 100000`，时间 1 s、内存 128 MB），所以 100001 够用；**这条注释与题面不符，按 1e5 理解**。
5. `install` 的路径更新使用 `y = 1` 固定根，别写成 `pathUpdate(x, x)`。

**自测**：

```
6
0
0
1
3
0
6
install 0
install 4
install 4
uninstall 3
install 4
uninstall 0
```

输出 `1 / 3 / 0 / 2 / 2 / 4`（本次已运行，两版一致）。依赖链：`1←0`、`2←0`、`3←1`、`4←3`、`5←0`。装 0 改 1 个；装 4 要连带 0-1-3-4 里没装的 1、3、4 共 3 个；再装 4 是 0；卸 3 连子树 `{3,4}` 共 2 个；再装 4 又补 2 个；卸 0 连全树已装的 `{0,1,3,4}` 共 4 个。第 3 行专抓「重复安装返回 0」，最后一行专抓「`uninstall` 用的是子树不是路径」。

**复杂度**：预处理 `O(n)`；`install` `O(log² n)`，`uninstall` `O(log n)`；空间 `O(n)`。

---

## 五、Code05：染色（P2486）

**关键观察**：颜色段是**可合并的信息**，但合并规则不是加法：左右两段拼起来，若 `rcolor[左] == lcolor[右]`，接缝处两段并成一段，段数要 **减 1**。所以线段树每个节点要维护三元组 `(sum, lcolor, rcolor)`。路径查询也因此不能用「区间求和」的写法，必须按顺序一段段合并。

**关键一步**：两处 `ans--`，一处在线段树内、一处在线段树外（跨链）。线段树内：

```cpp
	int ans = query(jobl, jobr, l, mid, i << 1) + query(jobl, jobr, mid + 1, r, i << 1 | 1);
	if (rcolor[i << 1] == lcolor[i << 1 | 1]) ans--;
```

跨链时，当前链的**链头颜色**要和**它父节点的颜色**比：

```cpp
	sonc = pointColor(dfn[top[x]], 1, n, 1);
	fac  = pointColor(dfn[fa[top[x]]], 1, n, 1);
	if (sonc == fac) ans--;
```

`pointColor` 就是一路 `down` 到叶子取 `lcolor`，`O(log n)`。

**边界与易错**：

1. `change[i] == 0` 被当作「没有赋值标记」，依赖题面**颜色 ≥ 1**。这条是隐含约定，颜色为 0 的数据会直接错。
2. `lazy` 里 `sum[i] = 1`（整段一个颜色就是一段），`lcolor = rcolor = v`，三件事一起改。
3. `query` 里命中的是线段树节点（可能跨 `jobl/jobr` 的边界），所以返回的段数只在本节点内部有效；跨 `mid` 分支时才需要 `ans--`，写在最后。
4. 路径查询是**对称**的，从 `x` 往 `y` 和从 `y` 往 `x` 段数相同，所以两个分支写法一样，不需要方向信息。
5. `pathColors` 里 `fac` 是对 `fa[top[x]]` 取色，`fa[top[x]]` 一定存在（`top != root` 时才有跨链），不会越界到 0。
6. 最后同链一段仍然 `min/max` 收口。

**自测**：

```
5 5
1 2 1 2 1
1 2
1 3
3 4
3 5
Q 2 4
Q 4 5
C 2 4 7
Q 2 4
Q 4 5
```

输出 `3 / 2 / 1 / 2`（本次已运行，两版一致）。路径 2-1-3-4 颜色是 `2,1,1,2` → `[2][1,1][2]` 三段；4-3-5 是 `2,1,1` → 两段；把 2-1-3-4 全染 7 后该路径只剩 1 段；4-3-5 变 `7,7,1` → 两段。第 4 行专抓「跨链接缝没减」——漏了会得 2。

**复杂度**：预处理 `O(n)`；路径赋值 `O(log² n)`；路径查询 `O(log² n)` 再乘常数（每段一次 `query` + 最多两次 `pointColor`，所以是 `3 log²` 量级）。

---

## 六、Code06：旅游（P3976）

**关键观察**：一次旅途 = 路径上「先买后卖」的最大差价，卖点必须买点之后（按行进方向）。这信息**可合并**，但要带方向：每个节点维护四元组 `(max, min, lprofit, rprofit)`——`lprofit` 是**从左往右**先买后卖的最大收益，`rprofit` 是**从右往左**的最大收益。合并 `A + B` 时：

```
lprofit = max(A.lprofit, B.lprofit, B.max - A.min)
rprofit = max(A.rprofit, B.rprofit, A.max - B.min)
```

**关键一步**：路径查询**不能递归返回四元组再拼**，因为命中节点的访问顺序必须是 dfn 从小到大；所以用一个 `ans[4]` 当累加器，按中序把每个命中节点 `merge` 进去：

```cpp
void merge(int* ans, int rmax, int rmin, int rlpro, int rrpro) {
	int lmax = ans[0], lmin = ans[1], llpro = ans[2], lrpro = ans[3];
	ans[0] = std::max(lmax, rmax);
	ans[1] = std::min(lmin, rmin);
	ans[2] = std::max(std::max(llpro, rlpro), rmax - lmin);
	ans[3] = std::max(std::max(lrpro, rrpro), lmax - rmin);
}
```

拼两条链时方向要注意：`xpath` 是 `lca → x` 方向（dfn 从小到大），但从 `x` 走到 `lca` 是**逆行**，所以答案是 `xpath` 的 `rprofit`；`ypath` 是 `lca → y`，用的是 `lprofit`；跨 `lca` 的一笔买卖是 `ypath.max - xpath.min`：

```cpp
	int ans = std::max(std::max(xpath[3], ypath[2]), ypath[0] - xpath[1]);
```

**边界与易错**：

1. 累加器初值必须是 `(-INF, INF, 0, 0)`，单位元才对；`ans[2]/ans[3]` 初值写 `-INF` 会在单点路径上错。
2. 查询完之后要**再做一遍路径加**，用的是最初的 `tmpx/tmpy`（循环里 `x`、`y` 已经被改成 lca 了），不恢复原点就是错路径。本文件开头 `int tmpx = x, tmpy = y;` 就是为了这个。
3. `x == y` 时路径就一个点，`lprofit = rprofit = 0`，输出 0。
4. `maxv - minv` 与加法都在 `int` 内：题面保证价格始终在 `[0, 1e9]`，`v` 也是有限增量，所以不用 `long long`；但别把这条当成普遍的，换题要重算。
5. `max` / `min` 改名为 `maxv` / `minv` 避开 `std::max` / `std::min`。
6. `merge` 里必须先存下 `lmax/lmin/llpro/lrpro`，一边算一边覆盖 `ans` 会读到新值。

**自测**：

```
4
10 20 5 30
1 2
2 3
3 4
4
1 4 0
2 3 0
4 1 0
1 2 10
```

输出 `25 / 0 / 15 / 10`（本次已运行，两版一致）。链 `1-2-3-4` 价格 `10,20,5,30`：`1→4` 在 3 号点买 5、4 号点卖 30 得 25；`2→3` 是 `20→5` 一路跌，收益 0（不是 -15）；`4→1` 逆行是 `30,5,20,10`，买 5 卖 20 得 15；最后 `1→2` 是 `10→20` 得 10，随后两点各加 10。第 2 行专抓「负收益要 clamp 到 0」，第 3 行专抓**方向**（`rprofit` 用错会得 10）。

**复杂度**：预处理 `O(n)`；每次 `O(log² n)`（查询 + 更新各一遍）；空间 `O(n)`。

---

## 七、Code07：遥远的国度（P3979）

**关键观察**：换根之后，「`u` 的子树」的定义变了，但**不需要重建剖分**——`dfn / siz / top` 全按 1 号点为根算好，换根只改变 `root` 这个变量。查询 `u` 的当前子树分三种情况：

1. `root == u`：整棵树都是 `u` 的子树 → 全局最小值 `minv[1]`；
2. `root` **不在** `u` 的原子树里（`dfn[root]` 落在 `[dfn[u], dfn[u]+siz[u]-1]` 之外）：子树没变 → 查 `[dfn[u], dfn[u]+siz[u]-1]`；
3. `root` **在** `u` 的原子树里：整棵树挖掉「装着 `root` 的那个儿子」的子树，剩下两段 `[1, dfn[son]-1]` 和 `[dfn[son]+siz[son], n]`。

**关键一步**：第三种情况要先找出「`u` 的哪个儿子是 `root` 的祖先」。沿重链往上跳，`root` 和 `u` 不在同一条链时，若 `root` 的链头的父亲正好是 `u`，那个链头就是答案；同链时答案就是 `son[u]`（同一条重链必然一路走重儿子）：

```cpp
int findSon(int root, int u) {
	while (top[root] != top[u]) {
		if (fa[top[root]] == u) return top[root];
		root = fa[top[root]];
	}
	return son[u];
}
```

**边界与易错**：

1. 第三种情况挖掉中间那段后，**右段可能为空**（`dfn[son] + siz[son] > n`），要判 `if (dfn[uson] + siz[uson] <= n)` 再查；左段 `[1, dfn[son]-1]` 永不为空（`son` 是 `u` 的儿子，`dfn[son] ≥ dfn[u]+1 ≥ 2`）。
2. 判定「`root` 在 `u` 原子树里」用 `dfn[u] <= dfn[root] < dfn[u] + siz[u]`；本文件把它写成等价的否定式 `dfn[root] < dfn[u] || dfn[u] + siz[u] <= dfn[root]`，注意右边是 `<=` 不是 `<`。
3. `change[i] == 0` 仍被当作「无赋值标记」，依赖题面**节点值恒为正**。
4. 换根只改 `root`，**不要**重跑 `dfs3/dfs4`（重跑就白忙了）。
5. 路径赋值走 `pathUpdate`，它不知道 `root` 是谁——路径与根无关，所以直接可用；只有子树查询才需要 `root`。
6. 输入顺序：`n m` → `n-1` 条边 → `n` 个点权 → **初始 `root`** → 操作。`root` 在点权之后读，很容易漏。

**自测**：

```
5 6
1 2
1 3
3 4
3 5
5 1 9 3 7
1
3 3
1 4
3 3
2 2 5 100
3 4
3 1
```

输出 `3 / 1 / 3 / 100`（本次已运行，两版一致）。链式手推：初始根 1，子树 3 = `{3,4,5}` 值 `9,3,7` → min 3；换根到 4 后查 3，4 在 3 的原子树里，挖掉「含 4 的儿子」即 4 本身，剩 `{1,2,3,5}` 值 `5,1,9,7` → min 1；`2 2 5 100` 把路径 2-1-3-5 全置 100，此时 4 号点仍是 3；查 4 —— `root == 4`，走第一种情况，全局 min 是 3；再查 1，`root = 4` 在 1 的原子树里，挖掉儿子 3 的整棵子树 `{3,4,5}`，剩 `{1,2}` 都是 100 → 100。第 5 行专抓「`root == u` 走全局」，最后一行专抓第三种情况的两段拼合。

**复杂度**：预处理 `O(n)`；`findSon` `O(log n)`；子树查询 `O(log n)`（第三种是两次 `O(log n)`）；路径赋值 `O(log² n)`；空间 `O(n)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `next` 数组 | 撞 `std::next`，统一改成 `nxt` |
| `max` / `min` 字段 | 撞 `std::max` / `std::min`，题 3、6、7 改叫 `maxv` / `minv`；题 1 的 `sum` 不撞，保留 |
| 字段与方法同名 `update` | Java 允许，C++ 不允许；题 4 的字段改叫 `updateTag`，方法仍叫 `update` |
| 递归 dfs | Java 在 `1e5~5e5` 深链上必爆栈，所以原版写了手写栈 `dfs3/dfs4`；C++ 用 `-Wl,--stack,268435456` 就能递归，所以 `...2.cpp` 只留 `dfs1/dfs2`，`...1.cpp` 保留迭代版 |
| 四元组 `int[] ans` | Java 的数组是引用类型，`merge(ans, ...)` 直接改；C++ 用 `int ans[4]` 按指针传，语义一致 |
| 输出 | `println` → `"\n"`（别用 `endl`，会强制 flush） |
| 读入 | Java 的 `StreamTokenizer`/`Scanner` → `std::cin` + `sync_with_stdio(false)` + `tie(nullptr)` |
| 0 基编号 | 题 4 输入是 0 基，读完全部 `+1` 转 1 基；其余题本来就是 1 基 |
| `Integer.MAX_VALUE` | 题 7 用 `INT_MAX`（`<climits>`）；题 3 用自定义 `-INF`，别混 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：14 个实现 + `tests.cpp` 共 15 个，全部 `g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456`，**0 error、0 warning**。exe 落在 `tmpdir\c161\`，没有往 `cpp/` 里写任何东西（`$env:TMP` 指到 `tmpdir\tmp`）。
- `tests.exe`（Code01 两版的结构不变量 + 暴力对拍，120 轮随机树 ×4 种形状 × 每轮 40 次操作，外加 `n = 1` 边界）：

  ```
  v1(Code01_HLD1 迭代版) 失败 0
  v2(Code01_HLD2 递归版) 失败 0
  TESTS PASS
  ```

- **官方样例（`cpp/class161/samples/` 里 7 题的 `P*.json`）**：从 `data.problem.samples` 读出 9 组输入/期望输出，两版各跑一遍，**18 次运行全部与期望输出逐字一致**：

  ```
  P3384 sample1 v1 PASS   v2 PASS
  P3379 sample1 v1 PASS   v2 PASS
  P2590 sample1 v1 PASS   v2 PASS
  P2146 sample1/2 v1 PASS v2 PASS
  P2486 sample1 v1 PASS   v2 PASS
  P3976 sample1/2 v1 PASS v2 PASS
  P3979 sample1 v1 PASS   v2 PASS
  official samples: total=18 fail=0
  ```

  这一层同时验证了输入格式说明（尤其 P2590 的「边在点权之前」、P3979 的「`n m` 后先边后点权再根」）与代码读入完全对得上。

- `tests.py brute`（七题全部，每题 60 轮 × 两版，暴力用独立的父指针/路径枚举，不复用被测代码的 `fa/dep/siz`）：

  ```
  P3384: 60 轮 x2 版本, 失败 0
  P3379: 60 轮 x2 版本, 失败 0
  P2590: 60 轮 x2 版本, 失败 0
  P2146: 60 轮 x2 版本, 失败 0
  P2486: 60 轮 x2 版本, 失败 0
  P3976: 60 轮 x2 版本, 失败 0
  P3979: 60 轮 x2 版本, 失败 0
  对拍总计 840 次运行, 失败 0
  RESULT: ALL PASS
  ```

- `tests.py big`（七题满数据，两版输出逐字节比对，**输出行数完全相同**）：

  | 题 | 数据 | 版1 | 版2 | 输出行数 |
  | --- | --- | --- | --- | --- |
  | P3384 | `n=m=1e5` 链，MOD=2³⁰ | 0.12 s | 0.13 s | 49914 |
  | P3379 | `n=m=5e5` 链 | 0.41 s | 0.53 s | 500000 |
  | P2590 | `n=3e4, m=2e5` 随机树 | 0.15 s | 0.16 s | 140029 |
  | P2146 | `n=m=1e5` 链式依赖 | 0.06 s | 0.07 s | 100000 |
  | P2486 | `n=m=1e5` 随机树 | 0.30 s | 0.30 s | 49977 |
  | P3976 | `n=m=5e4` 链 | 0.06 s | 0.07 s | 50000 |
  | P3979 | `n=m=1e5` 随机树 | 0.13 s | 0.14 s | 49706 |

  七题全部 `OK 两版本一致`，`RESULT: ALL PASS`。P3379 的 5e5 长链两版都跑过（版 1 手写栈、版 2 递归 + 256 MB 栈），说明递归版在本题规模下确实不需要手写栈。
- demo 手推样例实跑（每题各喂给 `...1.cpp` 与 `...2.cpp`，输出完全相同）：01 → `42 / 45 / 38`；02 → `3 / 1 / 4 / 1`；03 → `5 / 6 / 10 / 11 / 13`；04 → `1 / 3 / 0 / 2 / 2 / 4`；05 → `3 / 2 / 1 / 2`；06 → `25 / 0 / 15 / 10`；07 → `3 / 1 / 3 / 100`。每题的自测小节里都写了手推过程。
- 待核实 / 只报告不改：
  1. `Code04` 的文件头注释写「`1 <= n、m <= 10^6`」，而数组是 `MAXN = 100001`。P2146 题面实际是 `n, q ≤ 10^5`，所以代码是够的，但**注释与题面的数字不一致**，属文档问题，不改实现。
  2. `Code05`、`Code07` 用 `change[i] == 0` 当「无标记」哨兵，依赖「颜色 ≥ 1」「节点值恒为正」这两条题面保证。若哪天真出现 0，这两题会静默出错——这是设计上的隐含约定，不是 bug，但值得记住。
  3. 未改任何 `cpp/` 文件；本次只写 `md/class161.md` 并重建 `notes/class161.html`。

</details>
