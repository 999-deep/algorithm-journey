# 173【挺难】分块专题2-分块的几道好题、树上分块

> 视频：[算法讲解173（B站 · 左程云）](https://www.bilibili.com/video/BV18V38zLEDa)

> **适用范围**：本文件是「按课重写」的笔记，对应当前目录下 `zuo-src/algorithm-journey-main/src/class173/` 的 7 道题、8 组实现（P3603 有「重链剖分」和「随机撒点」两解）与 `cpp/class173/` 的 16 份实现（每组 2 版）。**这节默认你会分块（172）**，另外用到重链剖分（161）、倍增求 LCA（118）和线段树（110）。

**本集解决什么**：172 只讲块状数组、块状链表的结构，这一集把「分块往哪切」这件事拆成四种不同的切法：切值域（第 k 小）、切时间轴（历史计数）、按某个属性排序后再切（磁力块）、切树（王室联邦），最后给出两条能过 2e5 级数据的树上路径查询写法。

**先学什么**：本集 PPT 第 1 页没有「前置知识」这一行，只有专题安排的原话——「分块专题的安排：专题1：块状数组、块状链表，讲解172；专题2：分块的几道好题、树上分块，讲解173；专题3：双层分块、分块结合并查集，讲解174；专题4：根号分治，讲解175。分块专题结束后，开始讲述莫队专题」。

按课的顺序，开这集前至少要能随手写出来的东西：

- [172 分块专题1：块状数组、块状链表](../notes/class172.html)（本集的直接前置，块大小、块内有序、整块懒标记三个套路都从这里来）
- [161 树链剖分-上](../notes/class161.html)（Code05 用 dfn + 重链，Code06 是对它的替代方案）
- [118 树上倍增和 LCA](../notes/class118.html)（Code06 需要 O(log n) 的 LCA，Code08 求 LCA 不靠倍增但对比着看更清楚）
- [110 线段树](../notes/class110.html)（Code04 的 pre/suf/dp 预处理本质是块上的「区间 DP」，跟线段树的 pushup 一个思路）

## 题目目录

- [P5356 由乃打扑克（区间加 + 区间第 k 小）](#p1)
- [P3863 序列（区间加 + 历史计数）](#p2)
- [P10590 磁力块（BFS 的块状加速）](#p3)
- [P5046 区间逆序对（强制在线）](#p4)
- [P3603 雪辉（重链剖分 + bitset）](#p5)
- [P3603 雪辉（随机撒点 + 关键点分块）](#p6)
- [P2325 王室联邦（树上分块）](#p7)
- [CF1491H Yuezheng Ling and Dynamic Tree（区间父变小）](#p8)

**文件**：

- Code01：[Code01_Poker1.cpp](../cpp/class173/Code01_Poker1.cpp) / [Code01_Poker2.cpp](../cpp/class173/Code01_Poker2.cpp)
- Code02：[Code02_Sequence1.cpp](../cpp/class173/Code02_Sequence1.cpp) / [Code02_Sequence2.cpp](../cpp/class173/Code02_Sequence2.cpp)
- Code03：[Code03_Magnet1.cpp](../cpp/class173/Code03_Magnet1.cpp) / [Code03_Magnet2.cpp](../cpp/class173/Code03_Magnet2.cpp)
- Code04：[Code04_Inversion1.cpp](../cpp/class173/Code04_Inversion1.cpp) / [Code04_Inversion2.cpp](../cpp/class173/Code04_Inversion2.cpp)
- Code05：[Code05_HLD1.cpp](../cpp/class173/Code05_HLD1.cpp) / [Code05_HLD2.cpp](../cpp/class173/Code05_HLD2.cpp)
- Code06：[Code06_Random1.cpp](../cpp/class173/Code06_Random1.cpp) / [Code06_Random2.cpp](../cpp/class173/Code06_Random2.cpp)
- Code07：[Code07_Royal1.cpp](../cpp/class173/Code07_Royal1.cpp) / [Code07_Royal2.cpp](../cpp/class173/Code07_Royal2.cpp)
- Code08：[Code08_FatherMinus1.cpp](../cpp/class173/Code08_FatherMinus1.cpp) / [Code08_FatherMinus2.cpp](../cpp/class173/Code08_FatherMinus2.cpp)
- 对拍器：[tests.cpp](../cpp/class173/tests.cpp)

---

## 一、Code01：P5356 由乃打扑克（区间加 + 区间第 k 小）

原题：[P5356 由乃打扑克](https://www.luogu.com.cn/problem/P5356)。`n,m ≤ 1e5`，数组值 `±2e4`；操作 `1 l r k` 问区间第 k 小，操作 `2 l r v` 区间加（v 可负）。

**关键观察**：区间第 k 小没有能直接合并的线段树信息（要合并两个值域分布），但「有多少个数 ≤ mid」是可合并的。于是外层二分答案，内层数数：二分值域 `O(log V)`，数数时每个整块二分、两个残块暴力，单次数数 `O((n/B)·log B + B)`。三个 log 叠起来是 `log V · log B · n/B`，把 B 取到 `√(n/2)` 量级就够。

**状态与不变量**：`arr[]` 是真值；`sortv[bl..br]` 是「抹掉本块 lazy 之后」的排序副本，块内真值 = `sortv[i] + lazy[b]`。只有残块会真的改 `arr` 并把整块 `sortv` 重抄一遍重排（`O(B log B)`）；整块修改只动 `lazy`（`O(1)`）。这条不变量一旦被破坏（比如整块修改顺手改了 `arr`），后面所有二分都错。

**关键一步**：数数的写法可以先判两端再二分，省掉一次越界判断：

```cpp
int blockCnt(int b, int v) { // 块 b 里 <= v 的个数
	v -= lazy[b];
	if (sortv[bl[b]] > v) return 0;
	if (sortv[br[b]] <= v) return br[b] - bl[b] + 1;
	int lo = bl[b], hi = br[b], ans = bl[b] - 1;
	while (lo <= hi) { int mid = lo + ((hi - lo) >> 1);
		if (sortv[mid] <= v) { ans = mid; lo = mid + 1; } else hi = mid - 1; }
	return ans - bl[b] + 1;
}
```

外层是值域二分，`getCnt(l,r,midv) >= k` 就往小走，答案取最后一个可行的 `midv`。

**边界与易错**：

1. 块长必须 `max(1, (int) sqrt(n/2))`。原版直接 `(int) sqrt(n/2)`，`n = 1` 时是 0，Java 抛 `ArithmeticException`，C++ 是未定义行为（可能直接崩）。
2. `k` 越界（`k > r-l+1` 或 `k < 1`）要返回 -1，不能进二分。
3. 二分区间上下界要用 `getMin(l,r)`、`getMax(l,r)`：整块取 `sortv[bl]+lazy` / `sortv[br]+lazy`，残块逐点扫，别拿全局 min/max 凑合。
4. 值域只有 `±2e4`，`arr`、`sortv`、`lazy` 全用 `int` 就够；但二分里的 `midv` 用 `int` 时 `minv + (maxv-minv)/2` 不要写成 `(minv+maxv)/2`。

**自测**：

```
5 4
5 4 3 2 1
1 1 5 1        -> 1
2 1 3 10       -> 数组变 15 14 13 2 1
1 1 5 3        -> 13
1 2 4 2        -> 13
```

已运行，两版输出 `1 / 13 / 13`，与手算一致。

**复杂度**：预处理 `O(n log B)`；单次修改 `O(B log B)`；单次查询 `O(log V · (n/B · log B + B))`；空间 `O(n)`。

**为什么按这几版演进**：两版算法完全一样，1 版逐行贴着 Java 原版（`bl/bi/br` 三张表 + 手写 `FastIO`），2 版按 C++ 习惯重排（结构体风格、`print` 收尾）。C++ 里唯一的实质改动就是那条 `max(1, ...)`。

---

## 二、Code02：P3863 序列（区间加 + 历史计数）

原题：[P3863 序列](https://www.luogu.com.cn/problem/P3863)。`n,m ≤ 1e5`，值 `±1e9`；操作 `1 l r v` 区间加，操作 `2 x v` 问「**不包括当前这一秒**，过去有多少秒 `arr[x] >= v`」。

**关键观察**：问的对象是「时间」不是「位置」，而位置又是逐个来的。把每次区间加拆成两个事件 `(位置 l, 时刻 t, +v)` 和 `(位置 r+1, 时刻 t, -v)`，按 `(位置, 时刻)` 稳定排序后从左到右扫。扫到位置 x 时，把所有落在 x 的事件都执行成「时间轴上的后缀加」`[t, m] += v`——因为一次区间加从时刻 t 开始对后续所有时刻都有效。于是**扫到 x 时，时刻 s 的值就是 `arr[x] + tim[s]`**，其中 `tim[]` 是时间轴上的公共增量；查询 `(x, t)` 就变成「时间轴上 `[1, t-1]` 里有多少个 `tim[s] >= v - arr[x]`」，又回到一个「区间加 + 数个数」的块状数组。

**状态与不变量**：`tim[s]` 只和「当前扫描到的位置」有关，和 `arr[x]` 无关；时刻 1 是初始数组，时刻 `t ≥ 2` 是第 `t-1` 条操作之后的数组。所以第 `t-1` 条操作发生在时刻 t，查询只能数到 `t-1`。

**关键一步**：主循环就三行，事件扫描 + 时间轴操作分开写，逻辑才不容易混：

```cpp
if (op == 1) add(t, m, v);                              // 事件作用在未来所有时刻
else ans[q] = query(1, t - 1, (long long) v - arr[x]);  // 只数到上一秒
```

**边界与易错**：

1. `v - arr[x]` 必须 `long long`：`arr` 本身在 `±1e10` 量级，`v` 是 `±1e9`，用 `int` 直接溢出。
2. 查询区间是 `[1, t-1]`，`t-1 = 1` 时只剩初始时刻；写成 `[1, t]` 就把当前这一秒算进去了。
3. 右端点事件是 `r+1`，位置维要开到 `n+1`，`r = n` 时落在 `n+1`，不要越界。
4. 排序键是 `(x, t)`，且必须稳定：同一个 x 上先发生的事件必须先作用。本题因为「修改只作用后缀、查询只看前缀」，用不稳定排序结果也对，但按原版写成 `stable_sort` 更省心。
5. 时刻总数是 `m+1`（初始 1 秒 + m 条操作各占 1 秒），块长按 `sqrt(m)` 而不是 `sqrt(n)` 取。

**自测**：

```
3 5
1 2 3
2 1 2          -> 0   （过去 0 秒）
1 1 2 5        -> 数组 6 7 3
2 1 3          -> 1   （时刻1:1，时刻2:6）
1 2 3 -10      -> 数组 6 -3 -7
2 2 0          -> 4   （2,2,7,7,-3 里有 4 个 >= 0）
```

已运行，两版输出 `0 / 1 / 4`。

**复杂度**：事件数 `O(m)`，扫描时每次时间轴修改 `O((m/B) log B + B)`；总 `O(m·(m/B·log B + B))`，取 `B = √m` 是 `O(m√m log m)` 量级，空间 `O(n + m)`。

**为什么按这几版演进**：1 版贴原版（`int event[MAXN][5]` 那种平行数组味道），2 版换成 `struct Event` + `vector`。C++ 的 `int[N][5]` 不能被 `std::sort` 交换（数组类型不可赋值），这是从 Java 的 `int[][]` 移植时最容易踩的一脚。

---

## 三、Code03：P10590 磁力块（BFS 的块状加速）

原题：[P10590 磁力块](https://www.luogu.com.cn/problem/P10590)（代码注释同时给了 Codeforces 198E 的链接）。`n ≤ 3e5`，坐标 `±1e9`，质量/磁力/半径 `≤ 1e9`；初始块固定在原点，能把 B 吸过来当且仅当「距离 ≤ 当前块的吸引半径」且「B 的质量 ≤ 当前块的磁力」，吸过来的块可以继续吸，问最多吸几个。

**关键观察**：这就是一个 BFS：能吸就入队，队里的每个块都能继续吸。暴力对每个出队块扫所有点，`O(n²)`。突破点在两个条件里有一个是「阈值 + 排序」友好的：**质量**。按质量升序排好再切块，块内再按距离升序排。于是对当前块：若 `maxm[b] ≤ p[cur]`，这一块的质量全部达标，只用拿指针从块头往右推，距离达标的就吃掉，指针只前进不后退；第一块质量不达标就 `break`——后面块的最大质量只会更大。

**状态与不变量**：块按最大质量升序；`bl[b]` 这个「块内还没被吃过的起点指针」一旦推进就不再回退，所以一整块被吃完以后，后来的块再看它都是 `O(1)`。这是整道题的总复杂度能到 `O(n√n)` 的原因。

**关键一步**：

```cpp
for (int b = 1; b <= bnum; b++) {
	if (maxm[b] <= p[cur]) {                        // 整块质量都够，指针推进
		while (bl[b] <= br[b] && dist[bl[b]] <= range[cur]) {
			int i = bl[b];
			if (!vis[i]) { vis[i] = true; que[r++] = i; ans++; }
			bl[b]++;                                 // 重要剪枝：指针只进不退
		}
	} else {                                         // 这一块质量不够，只能暴力，且后面都不够
		for (int j = bl[b]; j <= br[b]; j++)
			if (dist[j] <= range[cur] && m[j] <= p[cur] && !vis[j]) { vis[j] = true; que[r++] = j; ans++; }
		break;
	}
}
```

**边界与易错**：

1. 距离和半径都比较平方：`dist` 存 `(x-x0)² + (y-y0)²`，`range` 存 `r²`，都要 `long long`——`(2e9)² = 4e18` 已经贴到 `2^63-1` 边上，中间再做加法必须保证不溢出。
2. 排序顺序不能颠倒：**先全局按质量排、再对每一块内部按距离排**。反过来（先按距离排再切块）块内距离有序但块间质量无序，`break` 就失效了。
3. 手写双指针快排最坏 `O(n²)`：原版为了 Java 常数额外手写了 `sortByM`/`sortByDist`，C++ 里换成 `std::sort` 也不会慢，1 版保留原写法只为逐行对应。
4. `n = 0` 要能直接输出 0（读入后马上返回）。

**自测**：

```
0 0 5 10        <- x0 y0 p0 range
2               <- n
3 4 4 1 1       <- x y m p range
5 5 6 5 1
```

已运行，两版输出 `1`：块 1 距离 25 ≤ 100、质量 4 ≤ 5，吸过来；块 2 质量 6 > 5，吸不动。

**复杂度**：排序 `O(n log n)`；BFS 里每块要么被整块吃掉（指针总前进 `O(n)` 次），要么被暴力一次并要求质量阈值，总计 `O(n√n)` 量级；空间 `O(n)`。

---

## 四、Code04：P5046 区间逆序对（强制在线）

原题：[P5046 区间逆序对](https://www.luogu.com.cn/problem/P5046)。`n,m ≤ 1e5`，给的是**排列**；每次询问 `l r` 的逆序对数，输入经过 `l ^ lastAns`、`r ^ lastAns` 编码，强制在线，没有离线算法的空间。

**关键观察**：区间逆序对可以拆成「左残块内部 + 右残块内部 + 左残块与右残块之间 + 左残块对中间整块 + 中间整块对右残块 + 中间整块内部」六块。前三个用块内前缀/后缀和一次双指针算，后三个靠预处理表。因为题目给的是**排列**，值域就是 `1..n`，可以直接拿值当下标做「前 i 块里 ≤ j 的个数」这种二维前缀。

**状态与不变量**：四张表互相咬合，缺一张就退化成 `O(n)` 查询：

- `pre[i]`：块内从块首到 i 的逆序对数；`suf[i]`：i 到块尾的逆序对数。
- `cnt[i][j]`：前 i 块里值 ≤ j 的个数（二维前缀，`cnt[i][j] += cnt[i-1][j]`）。
- `dp[i][j]`：第 i 块到第 j 块整段内部的逆序对数，转移是二维容斥再加两块之间的贡献 `f()`。
- `sortv[块内]`：`(值, 位置)` 对，`f()` 靠它双指针数「左边一段与右边一段之间的逆序对」。

`f(x, xl, xr, y, yl, yr)` 的前提是 `xl..xr` 整体在 `yl..yr` 左边，双指针 `p2` 只在这一段上右移，所以单次 `O(B)`。

**关键一步**：查询主体就是六段拼装，注意 `cnt` 的下标差就是「中间整块」的计数：

```cpp
ans = suf[l] + pre[r] + f(lb, l, br[lb], rb, bl[rb], r);          // 三个残块项
for (int i = l; i <= br[lb]; i++) ans += cnt[rb-1][arr[i]] - cnt[lb][arr[i]];   // 左残块当第一个数
for (int i = bl[rb]; i <= r; i++)                                  // 右残块当第二个数
	ans += br[rb-1] - bl[lb+1] + 1 - (cnt[rb-1][arr[i]] - cnt[lb][arr[i]]);
ans += dp[lb+1][rb-1];                                             // 中间整块内部
```

**边界与易错**：

1. 块长取 `sqrt(n/4)`，`n ≤ 3` 时是 0，`(i-1)/blen` 直接除零；C++ 版加了 `max(1, ...)`。
2. 同块查询要分「l 正好是块首」和「不是块首」两种：`pre[r] - pre[l-1] - f(整块首, l-1, l, r)`，少减一项就多算。
3. 结果最大是 `1e5·1e5/2 ≈ 5e9`，`dp` 和 `ans` 必须 `long long`（`pre/suf/cnt` 可以是 `int`）。
4. 解码：`l' = l ^ lastAns`、`r' = r ^ lastAns` 之后**还要**保证 `l' ≤ r'`，题面保证解码后合法，对拍器里自己造数据时必须按这个规则造。
5. `cnt[MAXB][MAXN]` 很吃内存（`MAXB ≈ 500`，`500 × 1e5 × 4B = 200MB` 量级），实际 1 版按 `sqrt(n/4)` 切出来块数是 `2√n`，别再乘常数。

**自测**：

```
4 2
4 3 2 1
1 4            -> 6
4 5            -> 1   （4^6=2, 5^6=3，问的是 [2,3] = 3 2）
```

已运行，两版输出 `6 / 1`。

**复杂度**：预处理 `O(n√n)`（`cnt` 的二维前缀 + `dp` 的二维容斥 + `f` 的双指针）；单次询问 `O(√n log n + B)`；空间 `O(n√n)`。

**为什么按这几版演进**：Java 版逻辑是对的，但这道题的时限只按 C++ 设，Java 交上去必然 TLE——所以 1 版是「Java 逻辑 + C++ 快读快写」，2 版是纯 C++ 结构体写法。两版算法一字不改，只有 `sortv` 从 `int[MAXN][2]` 变成 `struct Node`。

---

## 五、Code05：P3603 雪辉（重链剖分 + bitset）

原题：[P3603 雪辉](https://www.luogu.com.cn/problem/P3603)。树上每个点有权值，每次给 k 条路径，问这 k 条路径的点权并集「不同个数」和「mex」。`f = 1` 时输入要异或上一次答案。

**关键观察**：点权只有 `3e4` 级别，**去重 + 求 mex 天生适合 bitset**，下标就是颜色，`ans |= 一段`。剩下的问题变成「树上一条路径拆成尽量少的连续 dfn 区间」——这正是重链剖分干的事：路径被拆成 `O(log n)` 条重链前缀，每条是一个连续 dfn 区间。再对 dfn 分块，每块预存「本块所有颜色的 bitset」，一个区间就是「两个残块逐点置位 + 中间整块整块或」。

**状态与不变量**：`bitSet[b]` 覆盖本块全部颜色；查询结束 `ans.count()` 是颜色数，`ans` 里第一个 0 位的下标就是 mex（按本集实现是「最小非负整数」，见文末待核实）。块长取 `max(1, sqrt(n*20))`，让块数落在 400 上下——因为每次或运算的代价是 `30001/64` 个字，块数多了或运算次数就爆炸。

**关键一步**：

```cpp
void query(int l, int r) {            // dfn 区间，不是树上的边
	if (bi[l] == bi[r]) { for (int i = l; i <= r; i++) ans[val[i]] = 1; }
	else {
		for (int i = l; i <= br[bi[l]]; i++) ans[val[i]] = 1;      // 左残块
		for (int i = bl[bi[r]]; i <= r; i++) ans[val[i]] = 1;      // 右残块
		for (int b = bi[l] + 1; b <= bi[r] - 1; b++) ans |= bitSet[b];  // 整块
	}
}
```

`updateAns(x, y)` 就是标准的轻重链跳：`while (top[x] != top[y])` 里每次跳深度大的链，把 `[dfn[top[x]], dfn[x]]` 交给 `query`。

**边界与易错**：

1. 答案 = 颜色数 + mex，**两个都要输出**；`mex` 的扫描范围是 `0..MAXV`，扫到第一个空位就停。
2. `bitset` 的大小是编译期常量，取值域上界 `30001`，不能按 n 来。
3. 链上 1e5 个点递归 dfs 会爆栈：1 版（`Code05_HLD1.cpp`）把 dfs 改成了迭代（栈上模拟 `st` + `pos`），2 版用 `std::bitset` 但仍是递归，本地跑必须加 `-Wl,--stack,268435456`。
4. `std::bitset` 的或运算按 8 字节一个字做，手写 `int[]` 版按 4 字节——2 版常数更小，1 版和 Java 的 `BitSet` 逐字对应。
5. 多组 k 之间 `ans` 要 `reset()`，别在上一组的基础上继续或。

**自测**：

```
3 1 0
1 2 3
1 2
2 3
1
2 3            -> "2 0"
```

已运行，两版输出 `2 0`：路径 2-3 的颜色是 {2,3} 共 2 个，0 没出现过所以 mex = 0。

**复杂度**：预处理 `O(n · V/64)`；单次查询 `O(log n · (B + (n/B) · V/64))`，空间 `O(n + (n/B)·V/64)`。

**为什么按这几版演进**：2 版是「短、直接、`std::bitset`」，1 版是「贴 Java 原版 + 手写位集 + 迭代 dfs」。给出两版的原因是：`std::bitset` 在 `V = 3e4` 时按 8 字节切，比 Java 的 `long[]` 更宽，但 1 版可以顺手把 dfs 改成迭代，两个好处不能同时拿到。

---

## 六、Code06：P3603 雪辉（随机撒点 + 关键点分块）

同一道题，第二种切法：不放重链，改成「在树上随机挑 `O(n/B)` 个关键点，把树切成 `O(n/B)` 条链」。期望复杂度比剖分版低一个 log，而且不需要预处理重链。

**关键观察**：随机选 `markNum = (n+len-1)/len` 个关键点（`len = sqrt(n*10)`），每个关键点向上爬到「最近的关键点祖先」为止，这段路径压成一个 bitset 存起来（`downSet[b]`），同时记 `up[b]` = 上方最近关键点。查询时从两端往上爬：没碰到关键点就逐点置位，碰到关键点就整段 `or` 进来，直到 lca 停下。

**状态与不变量**：

- `kthMark[i]`：i 是关键点则存它的块号，否则 0。
- `up[b]`：关键点 b 上方最近的关键点（没有就是 0）。
- `downSet[b]`：b 到 `up[b]`（不含）这段路径上的颜色。
- `stjump[i][17]`：只为 LCA 服务，和剖分无关。

**关键一步**：

```cpp
void query(int x, int xylca) {                  // x 爬到 lca，沿路取整段或逐点
	while (kthMark[x] == 0 && x != xylca) { ans.setOne(arr[x]); x = stjump[x][0]; }
	while (up[x] > 0 && dep[up[x]] > dep[xylca]) { ans.orSet(downSet[kthMark[x]]); x = up[x]; }
	while (x != xylca) { ans.setOne(arr[x]); x = stjump[x][0]; }
}
```

调用方先 `query(x, lca)`、`query(y, lca)`，最后单独 `ans.setOne(arr[lca])`。

**边界与易错**：

1. 第二个 `while` 的条件是 `dep[up[x]] > dep[lca]`（严格大于），写成 `>=` 会把 lca 上方那一段也算进来。
2. lca 自己不在任何一条「关键点链」里，两个端点走完必须单独置位，否则 lca 的颜色会漏。
3. 随机**不影响正确性**，只影响段数：任何关键点集合都能算出精确并集，撒得不好只是常数变大。所以本地对拍不需要固定种子。
4. MinGW 的 `rand()` 上限是 32767，`rand() % n` 在 `n > 32767` 时只在前 3 万多个点里撒——正确性不受影响，但关键点分布会偏，复杂度分析里的「期望」在实测中要打个折扣。
5. `downSet` 的个数是 `markNum`，`markNum ≈ n/len = √(n/10)`，开 `sqrt(n)` 量级就够；`MAXB = 401` 对应 `n = 1e5`。

**自测**：

```
3 1 0
1 2 3
1 2
2 3
1
2 3            -> "2 0"
```

已运行，两版输出 `2 0`，和 Code05 完全一致（同一题两解，答案必须一样）。

**复杂度**：预处理 `O(n log n)`（倍增 + 每条关键点链）；单次查询期望 `O(√n · V/64)`，没有剖分版的 `log n` 因子。

**为什么按这几版演进**：1 版是 FastIO + 迭代 dfs + 手写位集（追求常数），2 版是 `cin` + 递归 + `std::bitset`（追求短）。两版对拍 25 组随机小树结果一致。

---

## 七、Code07：P2325 王室联邦（树上分块）

原题：[P2325 王室联邦](https://www.luogu.com.cn/problem/P2325)。给一棵 n 个点的树和常数 B，把点分成若干省，每省大小落在 `[B, 3B]`，每省指定一个省会，要求省内任意点到省会的路径上除省会外都在本省（**省会允许在省外**），输出方案（special judge）。

**关键观察**：和序列分块一样，需要一个「回收」动作：dfs 到一个点，对每个儿子先递归；儿子返回后，如果**从进入这个儿子前到现在**攒下的点数 ≥ B，就把这些点打包成一个省，省会取当前点 u。这样每个省都是某个子树里的连续一段，天然连通；而大小上界 3B 来自「每个儿子最多贡献 B-1 个点、再加 u 自己」。

**关键一步**：进儿子前记下当前的栈深 x，回来时按这个深度判断够不够一个省：

```cpp
void dfs(int u, int f) {
	int x = siz;
	for (auto& e : g[u]) if (e.v != f) {
		dfs(e.v, u);
		if (siz - x >= b) {                        // 这个儿子贡献的点够一个省
			capital[++cntb] = u;                   // 省会取当前点，可以在省"外"上方
			while (siz != x) belong[stack[siz--]] = cntb;
		}
	}
	stack[++siz] = u;                              // 自己最后入栈，留给父亲打包
}
```

dfs 结束后剩下的点（`siz > 0`）并进最后一个省；一个省都没成时，把 1 当省会、整棵树算一个省。

**状态与不变量**：栈 `stack[1..siz]` 里永远只有「还没被打包的点」，且这些点一定在当前 dfs 路径的某段子树里——所以打包出来的省一定连通、且不会跨两个不相关子树。

**边界与易错**：

1. 省会可以不属于本省（题面明确允许），所以校验时不能要求 `belong[capital[i]] == i`；正确条件是「省内点 v 到省会的路径上，除省会外都在本省」，必须按 LCA 两侧分别走（省会是省内点的**后代**也合法）。
2. 最后剩下的点并入最后一个省，会让最后一块变大，但仍在 `3B` 以内；`cntb == 0`（B 比整棵树还大）要特判成 1 个省。
3. `b = 1` 时每个点都可能自成省，别把 `siz - x >= b` 写成 `> b`。
4. n 只有 1e5，dfs 递归深度可能 1e5，本地跑要加栈。

**自测**：

```
3 1
1 2
1 3
```

已运行（1 版）输出：`2` / `2 2 1` / `1 1` —— 2 个省：省 1 = {3}，省 2 = {1,2}，省会分别是 1 和 1；大小都在 `[1,3]`，路径条件满足。

**复杂度**：`O(n)`，每个点入栈出栈各一次。

**为什么按这几版演进**：两版算法相同，1 版带 FastIO、2 版用 `cin`。C++ 里没有实质改动点，主要是移植时把 `ArrayList` 换成手写 `head/nxt/to` 或 `vector` 的差别。

---

## 八、Code08：CF1491H Yuezheng Ling and Dynamic Tree（区间父变小）

原题：[CF1491H Yuezheng Ling and Dynamic Tree](https://www.luogu.com.cn/problem/CF1491H)。树以 `fa[i] < i` 的形式给出（`fa[1] = 1`），操作 `1 l r x` 把 `l..r` 每个点的父亲改成 `max(1, fa[i] - x)`，操作 `2 u v` 问 LCA。

**关键观察**：`fa[i] < i` 意味着「祖先链上的点号严格递减」，块号也单调不增——所以「两个点不在同一块时，跳块号大的那个」是安全的。剩下的问题是「区间整体减一」怎么让单点跳变快。分块后每块维护 `out[i]`：从 i 顺着父亲一直跳到**跳出块**之后的落点。整块被减 `x` 只记一个 `lazy`，不立刻重构；但整块修改最多重构 `B` 次——因为每次整块至少把块内所有 `fa` 减 1，`B` 次之后块内所有父亲的落点都 ≤ 块左端，`out[i]` 就等于 `fa[i]` 了，之后 `out` 和 `fa` 同步偏移，再也不用重构。

**状态与不变量**：`out[i]` 必须按 i 递增的顺序算（`fa[i] < i` 保证 `out[fa[i]]` 已经算好）；块内真值 = 存的值 − `lazy[b]`；`minusCnt[b]` 记录整块被改过几次，用它卡住重构次数。

**关键一步**：

```cpp
int jumpFa(int i)  { return std::max(1, fa[i] - lazy[bi[i]]); }
int jumpOut(int i) { return std::max(1, out[i] - lazy[bi[i]]); }

int lca(int x, int y) {
	while (bi[x] != bi[y] || jumpOut(x) != jumpOut(y)) {
		if (bi[x] != bi[y]) { if (bi[x] < bi[y]) std::swap(x, y); x = jumpOut(x); }
		else { x = jumpOut(x); y = jumpOut(y); }
	}
	while (x != y) { if (x < y) std::swap(x, y); x = jumpFa(x); }   // 同块内一层层爬
	return x;
}
```

**边界与易错**：

1. 重构只做 `min(blen, ...)` 次：`if (++minusCnt[b] <= blen) innerUpdate(b);`。少了这个上限就是 `O(m·B)`，多了就白重构。
2. `lazy` 会累加到超过 n：`lazy[b] = min(n, lazy[b] + v)`，否则 `fa[i] - lazy` 会掉到很深的负数区（有 `max(1, ...)` 兜底但语义变味）。
3. `fa[1] = 1`，`jumpFa`/`jumpOut` 都要 `max(1, ...)`，否则 1 号点会减到 0 再越界。
4. 同块时 `jumpOut` 相同不代表已经在同一个点，必须退化成「一层一层爬 `fa`」的那个 `while`。
5. `minusCnt` 是「整块被整块修改」的次数，残块暴力修改不要加它。

**自测**：

```
6 3
1 2 3 4 5        <- fa[2..6]，即 1-2-3-4-5-6 一条链
2 6 5            -> 5
1 3 6 2          -> fa[3..6] 各减 2
2 6 3            -> 3
```

已运行（1 版）输出 `5 / 3`：第一次是链上 6 和 5 的 LCA 为 5；更新后 `fa[3..6] = 1,1,2,3`，链变成 6-3-1、5-2-1、4-1，所以 6 和 3 的 LCA 是 3。

**复杂度**：块长取 `√n`；单次修改 `O(B + n/B)`，单次查询 `O(√n + B)`；总 `O((n+m)√n)`，空间 `O(n)`。

**为什么按这几版演进**：1 版 FastIO、2 版 `cin/cout`，算法完全一致。这道题 `n,m ≤ 1e5`，`cin` 关同步也够，两版对拍 35 组随机数据一致。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 二维数组排序 | Java 可以 `Arrays.sort(int[][2], cmp)` 直接排；C++ 的 `int[N][2]` 不能被 `std::sort` 交换（数组类型不可赋值），必须换 `struct Node { int v, i; }`，否则编译报 `invalid array assignment` |
| 稳定排序 | `Arrays.sort(Object[])` 是稳定排序；`std::sort` 不稳定，需要稳定语义时用 `std::stable_sort`，或者把时刻当第二关键字写进比较器 |
| 除零 | `sqrt(n/2)` 在 `n = 1` 时是 0：Java 的 `(i-1)/0` 抛 `ArithmeticException` 立刻暴露，C++ 是未定义行为，可能静默算错——统一写 `max(1, ...)` |
| 位集 | Java `BitSet` 可以动态 `or`、`cardinality()`、`nextClearBit()`；C++ `std::bitset<V>` 的 V 必须是编译期常量，找最低 0 位要手写 `__builtin_ctz(~word)` |
| popcount | Java 用 `Integer.bitCount`；C++ 用 `__builtin_popcount`，`long long` 用 `__builtin_popcountll` |
| 递归深度 | Java 默认栈小，深链要 `-Xss`；C++ 默认 8MB，1e5 层递归要么改迭代 dfs，要么链接时加 `"-Wl,--stack,268435456"` |
| 随机数 | `new Random().nextInt(n)` 能覆盖整个 int；MinGW 的 `rand()` 上限 `RAND_MAX = 32767`，`rand() % n` 在 n 很大时分布不均匀（不影响随机撒点版的正确性） |
| 溢出 | Java 的 `int` 溢出会默默回绕，C++ 的有符号溢出是 UB（开 `-O2` 后可能被优化掉）；`1e9` 级别的加法、乘法一律先转 `long long` |
| 快读快写 | Java `BufferedReader + StreamTokenizer` / `PrintWriter`；C++ 本集统一写 `fread/fwrite` 的 `FastIO`，2 版用 `cin`（关同步） |
| 数组越界 | Java 抛 `ArrayIndexOutOfBoundsException`；C++ 静默读相邻内存，对拍时表现为「两版结果不同」而不是崩溃，排查更难 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译（16 个实现 + 对拍器，全部 `-std=c++17 -O2 -Wall`）：

```
g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 Code0X_YYYY.cpp -o out\Code0X_YYYY.exe
```

  结果：16 个实现文件 0 error 0 warning；`tests.cpp` 单独编译成 `out\tests173.exe` 也 0 error 0 warning。工具链是 `C:\Users\16581\Desktop\deeoseek\toolchain\w64devkit\bin\g++.exe`（GCC 16.2.0），注意 `../toolchain` 是相对 `cxx-notes/` 的上一级，不是 `cxx-notes/toolchain`。

- 对拍器 `tests.cpp` 是黑盒方式（`system("out\\xxx.exe < tmp_in > tmp_out")`），不 include 题目源码。本次运行输出：

```
======== class173 测试开始 ========
[P5356 由乃打扑克]        42 项（n=1 边界 + 40 组随机 vs nth_element 暴力 + 1e5/2e4 两版一致）
[P3863 序列]              42 项（n=1 边界 + 40 组随机 vs 时刻快照暴力 + 1e5/2e4 两版一致）
[CF10590 磁力块]          42 项（n=0 边界 + 40 组随机 vs 朴素 BFS + 1e5 两版一致）
[P5046 区间逆序对]        43 项（n=1 + 40 组随机 + 800×200 带 lastAns 编码对拍 + 1e5 两版一致）
[P3603 雪辉 重链剖分版]   26 项（25 组随机小树 vs 逐点暴力 + 3e4/300 两版一致）
[P3603 雪辉 随机撒点版]   26 项（同上）
[P2325 王室联邦]          30 组随机树 × 2 版 = 60 个输出，合法性校验全部通过
[CF1491H 区间父变小]      36 项（35 组随机 vs 沿父亲爬的暴力 + 1e5/2e4 两版一致）
======== 结束：PASS 258，FAIL 0 ========
```

- 手搓样例实跑（原样记录）：

```
Code01_Poker1       1 / 13 / 13
Code02_Sequence1    0 / 1 / 4
Code03_Magnet1      1
Code04_Inversion1   6 / 1
Code05_HLD2         2 0
Code06_Random1      2 0
Code07_Royal1       2  /  2 2 1  /  1 1
Code08_FatherMinus1 5 / 3
```

- 对拍器自身修过的 4 处错误（只改 `tests.cpp`，**没有动任何题目实现**）：

  1. `seqBrute` 原来只在「区间加」时推进时间轴，漏掉了查询也占一秒，导致答案偏小；
  2. `testInversion` 里原来既拿解码后的 `(l, r)` 又异或一次 `lastAns`（二次解码），改成只存写进输入的编码值；
  3. `testSnow` 同样有二次解码问题，按 `f` 分支只解码一次；
  4. `royalCheck` 原来要求「省会是省内点的祖先」并沿父亲链上爬，与题面「省会可以在省外、也可以是省内点的后代」冲突，改成按 LCA 两侧分别验证「除省会外路径都在本省」；
  5. 另外把临时文件从固定的 `tmp_in.txt/tmp_out.txt` 改成带唯一后缀，避免多个 `tests.exe` 残留进程互踩（之前出现过同一用例「连续失败两次、输出还重复」的假象）。

- 待核实：

  1. Code03 的题源：代码注释同时给了 `luogu.com.cn/problem/P10590` 和 `codeforces.com/problemset/problem/198/E`，本次只按 P10590 的题面理解，CF 编号对应关系没有站内核对。
  2. Code04 的 Java 版是否真的会 TLE：注释原话是「这道题只考虑 C++ 能通过的时间标准」，本次没有在洛谷提交 Java 验证。
  3. Code05/06 的第二问：实现是「最小未出现非负整数」，而测试数据里点权都 ≥ 1，所以 mex 恒为 0，这一段实际上没有被任何随机样例区分过；如果原题要的是「最小未出现正整数」，两版都要改扫描起点。
  4. Code08 用的是洛谷 CF1491H 镜像链接，题面细节（`fa[1] = 1`、`x` 的范围）按代码注释理解，未站内核对。
  5. 全部结论来自本地对拍与手搓样例，没有在洛谷/CF 提交过（无账号环境）。

</details>
