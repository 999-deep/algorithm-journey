# 158【挺难】可持久化线段树（主席树）五连

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

本集五道题全部是可持久化线段树，但**版本轴各不相同**，这才是这集的真价值：
同一套「建版本 + 两版本相减」的骨架，换一个轴就变成完全不同的题。

1. **位置轴**（Code01、Code02）——版本是「前缀 / 后缀」，下标是数组位置或数值。
   Code01 倒着建（`root[i]` 依赖 `root[i+1]`，每个数只保留最右一次出现），
   Code02 正着建（`root[r]` 记每个数最后一次出现的位置，下标是值）。
2. **权值轴**（Code03）——版本按「值从小到大」推进，同一套线段树被当成
   「≥ v 记 +1、< v 记 -1」的判定器，外面套二分答案。
3. **树上路径轴**（Code04）——`root[u] = root[fa[u]] + 1(arr[u])`，
   路径拆成 `root[u] + root[v] - root[lca] - root[fa[lca]]` 四个版本一起下降。
4. **dfn + 深度轴**（Code05）——先把子树变成 dfn 上的连续区间，再对深度建版本，
   于是「子树内某深度范围的权值和」= 两个 dfn 版本相减。

每题都给了两版实现：一版是老师原始写法（手写 `ReaderWriter` 或数组 + `qsort`），
另一版是把原 Java 里那段被注释掉的 C++ 放开、再按规范整理的写法（`cin`/`cout`、`vector<pair>`、迭代 dfs）。

## 文件索引

| 题目 | 平台 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 第一次出现位置的序列 | HDU 5919 | [Code01_FirstTimeSequence1.cpp](../cpp/class158/Code01_FirstTimeSequence1.cpp)、[Code01_FirstTimeSequence2.cpp](../cpp/class158/Code01_FirstTimeSequence2.cpp) | 第一行 `t`；每组 `n m` + `n` 个数 + `m` 行 `l r`（给定量，要按 lastAns 解码）；每组输出 `Case #i:` 后跟 m 个答案 |
| 区间 mex | 洛谷 P4137 | [Code02_MissingSmallest1.cpp](../cpp/class158/Code02_MissingSmallest1.cpp)、[Code02_MissingSmallest2.cpp](../cpp/class158/Code02_MissingSmallest2.cpp) | 单组：`n m` + `n` 个数 + `m` 行 `l r`；输出 m 行，每行一个 mex |
| 浮动区间最大中位数 | 洛谷 P2839 | [Code03_LargestUpMedian1.cpp](../cpp/class158/Code03_LargestUpMedian1.cpp)、[Code03_LargestUpMedian2.cpp](../cpp/class158/Code03_LargestUpMedian2.cpp) | 单组：`n` + `n` 个数 + `m` + `m` 行 `a b c d`（0 基给定量，要按 lastAns 解码再排序）；输出 m 行答案 |
| 树上路径第 k 小 | 洛谷 P2633 | [Code04_CountOnTree1.cpp](../cpp/class158/Code04_CountOnTree1.cpp)、[Code04_CountOnTree2.cpp](../cpp/class158/Code04_CountOnTree2.cpp) | 单组：`n m` + `n` 个点权 + `n-1` 行边 + `m` 行 `u v k`（u 要异或 lastAns）；输出 m 行 |
| 更为厉害 | 洛谷 P3899 | [Code05_MoreImpressive1.cpp](../cpp/class158/Code05_MoreImpressive1.cpp)、[Code05_MoreImpressive2.cpp](../cpp/class158/Code05_MoreImpressive2.cpp) | 单组：`n m` + `n-1` 行边 + `m` 行 `a k`；输出 m 行，每行一个三元组个数 |

不带 main 的只有 LeetCode 风格的题才需要；本集五题都是 ACM 模式，10 个文件都带 main（用 `#ifndef NO_MAIN` 包住）。

## 题目1 第一次出现位置的序列（HDU 5919）

**老师的思路**：强制在线 + 「区间里每个数第一次出现的位置」。
关键观察：对后缀 `i..n`，每个数**最后一次**出现（从右往左第一次碰到）的位置恰好只有一个，
于是 `root[i]` 里值为 `1` 的位置集合 = 「后缀 `i..n` 中每个数的第一次出现位置」。
而 `[l,r]` 中每个数的第一次出现位置，就等于 `root[l]` 里落在 `[l,r]`（实际只需 `[1,r]`）的 1 的个数
——因为 `root[l]` 的 1 全部 ≥ l。

**数据结构**：可持久化线段树，下标是**数组位置** `1..n`，每个节点存「1 的个数」。
`pos[v]` 记数值 `v` 上次出现的位置。

**转移 / 关键操作**：

- 建版本：`i` 从 `n` 倒着扫到 `1`，`root[i] = update(i, +1, root[i+1])`；
  若 `pos[arr[i]] != 0`，再 `update(pos[arr[i]], -1, ...)` 把旧的 1 删掉。`root[n+1]` 是空树。
- `querySize(l, r, ...)`：前缀和，得到 `s` = `[l,r]` 里不同数的个数。
- `queryKth(k, ...)`：线段树上找第 `k` 个 1 的位置，`k = (s + 1) / 2`（向上取整）。

**复杂度**：`O((n + m) log n)`，节点数 `O(n log n)`。

**易错点**：

- 必须**倒着**建，`root[i]` 依赖 `root[i+1]`；正着建得不到「第一次出现」。
- 每个数要两次 update（除了 `i = n`），所以 `MAXT` 特别大。这是本集唯一**修正原版 bug** 的地方：
  原版 `MAXT = MAXN * 37`，实测 `n = m = 2e5` 且整个数组只有一种数时需要 `7875692` 个节点，
  比 `37 × 200002 = 7400074` 还多，Java 版会抛 `ArrayIndexOutOfBounds`；这里放大到 `41` 倍。
- 解码方式是 `(给定 + lastAns) % n + 1`，两个端点解出来后再取 `min / max`。

**两版本**：`Code01_FirstTimeSequence1.cpp` 是老师原始写法（手写 `ReaderWriter` 用 `fread`/`fwrite`，
输出 `Case #i:` 后每个答案前一个空格）；`...2.cpp` 是原 Java 里被注释的 C++ 段放开后整理的版本（`cin`/`cout`），逻辑完全一致。

## 题目2 区间 mex（洛谷 P4137）

**老师的思路**：强制在线问「区间内没出现过的最小自然数」。
把「某个值 `v` 在 `[l,r]` 里出现过」翻译成「`v` 最后一次出现的位置 `lastPos[v] >= l`」，
于是对每个右端点 `r` 建一个版本，版本里下标是**值**，存 `lastPos[v]`。

**数据结构**：可持久化线段树，值域 `[0, n]`（`mex` 最大就是 `n`，`0..n-1` 的排列答案是 `n`），
每个节点维护**该段内 `lastPos` 的最小值**。`root[0]` 建一棵全 `0` 的树（0 表示「从没出现过」）。

**转移 / 关键操作**：

- 建版本：`root[i] = update(arr[i], i, root[i-1])`（把 `arr[i]` 这个值的位置更新成 `i`）；
  `arr[i] > n` 或 `arr[i] < 0` 时 `root[i] = root[i-1]`（这些值不可能成为 mex 的答案，直接跳过）。
- 查询：从根出发单侧下降——左子树最小值 `< l` 就说明左边有值没在 `[l,r]` 出现，进左；否则进右。
  走到叶子就是答案。

**复杂度**：`O((n + m) log n)`。

**易错点**：

- 值域必须包含 `n`，否则「`0..n-1` 的排列」会答错（会返回 `0` 而不是 `n`）。
- 查询是**单侧下降**，不是普通区间查询：靠的是「最小值 < l」的单调性，别写成两侧都递归。
- `arr[i] > n` 必须跳过，否则把值域撑爆。

**两版本**：同一套代码，`...1.cpp` 与 `...2.cpp` 只差命名与输入方式（都是 `cin`），
`...2.cpp` 是原 Java 里注释的 C++ 段放开版。

## 题目3 浮动区间的最大中位数（洛谷 P2839）

**老师的思路**：区间 `[l,r]` 里 `l ∈ [a,b]`、`r ∈ [c,d]` 浮动，求这些区间中位数的最大值。
二分答案 `v`，「中位数 ≥ v」转成「`≥ v` 记 `+1`、`< v` 记 `-1`，区间和 `≥ 0`」。
一个区间 `[l,r]` 拆成三段：`[l,b]` 的后缀最大 + `[b+1,c-1]` 的整段和 + `[c,r]` 的前缀最大，
三段都用版本 `v` 的线段树回答，能拼出 ≥ 0 就说明答案 ≥ v。

**数据结构**：可持久化线段树按**权值从小到大**建版本：先把 `(位置, 值)` 按值排序，
版本 `v` 就是「把值 `= v-1` 的那些位置从 `+1` 改成 `-1`」之后的样子，`root[v]` 对应阈值 `v`。
每个节点维护 `sum`、`pre`（最大前缀和）、`suf`（最大后缀和）。
（注意这里的「上中位数」= 升序后第 `length/2 + 1` 个，才和 `sum >= 0` 的判定等价。）

**转移 / 关键操作**：

- `up(i)`：`sum/pre/suf` 由左右儿子合并，`pre = max(ls.pre, ls.sum + rs.pre)`。
- `query` 是**收集器式**写法：没有返回值，把 `(sum, pre, suf)` 三段信息依次并进全局 `info[3]`
  （`initInfo()` 把 `pre/suf` 置 `-INF`、`sum` 置 0，`mergeRight()` 负责合并）。
- `check(a,b,c,d,v)`：`info[1]`（`[a,b]` 的后缀最大）+ `info[2]`（中间整段）+ `info[0]`（`[c,d]` 的前缀最大）`>= 0`。
- `compute`：在 `v ∈ [1, n]` 上二分最后一个 `check` 成立的 `v`，答案就是 `arr[v].值`。

**复杂度**：`O(m log^2 n)`（二分 × 线段树 `log`）。

**易错点**：

- 中间段可能是空段（`b + 1 > c - 1`），合并时要让空段不影响结果（`sum = 0`、`pre = suf = -INF`）。
- 给定量是 **0 基**：`(给定 + lastAns) % n + 1` 之后统一 `sort` 成 `a ≤ b ≤ c ≤ d`，再 `compute`。
- 二分的判定必须单调（版本越大 `-1` 越多），所以「最后一个成立」而不是「第一个成立」。

**两版本**：`...1.cpp` 保留 Java 的 `int arr[n][2]` 二维结构（`arr[i][0]` 位置、`arr[i][1]` 值），
但 C++ 的 `std::sort` 不能排 `int[2]`（数组类型不可整体赋值，g++ 直接报
`array must be initialized with a brace-enclosed initializer`），所以改用 `std::qsort` + 比较器；
`...2.cpp` 用 `std::vector<std::pair<int,int>>` + `std::sort`，语义一模一样。

## 题目4 树上路径第 k 小（洛谷 P2633）

**老师的思路**：点权离散化，按「根到点」的路径建版本：`root[u] = root[fa[u]] + 1(离散化后的 arr[u])`。
那么 `u` 到 `v` 路径上的权值分布就是
`root[u] + root[v] - root[lca] - root[fa[lca]]`（加加减减后恰好只剩路径上的点）。
在这四个版本上同步下降，用左子树的大小差取第 `k` 小。

**数据结构**：可持久化线段树（下标是离散化后的值域 `1..s`）+ 倍增 LCA（`stjump[u][p]`，`MAXP = 20`）。
离散化靠 `kth(long long num)` 在去重排序后的数组上二分。

**转移 / 关键操作**：

- `prepare()`：收集权值、排序去重得 `s`、`root[0] = build(1, s)`。
- `insert(jobi, ...)`：树上每个点插入一次，`root[u] = insert(kth(arr[u]), root[fa[u]])`。
- `query(k, ..., u, v, lca, lcafa)`：`lsize = siz[ls[u]] + siz[ls[v]] - siz[ls[lca]] - siz[ls[lcafa]]`，
  `k <= lsize` 走左，否则 `k -= lsize` 走右。
- `kth(u, v, k)`：`lcaNode = lca(u, v)`，`i = query(k, 1, s, root[u], root[v], root[lcaNode], root[stjump[lcaNode][0]])`，返回 `sorted[i]`。

**复杂度**：`O(n log n + m log n)`（离散化 + 倍增预处理 + 每次查询 `log`）。

**易错点**：

- 题面点权上限是 `2^32 - 1`，**Java 用 `int` 装不下**（`StreamTokenizer` 读到 `nval` 再 `(int)` 会截断），
  这是本集第二处**修正原版 bug**：C++ 里点权数组、答案都用 `long long`。
- 读取时 `u = 给定u ^ lastAns`，**没有** `% n`；`v`、`k` 是明文。
- `int lca = lca(u, v)` 在 Java 里合法（方法调用不被变量遮蔽），C++ 里编译不过，
  所以局部变量改名 `lcaNode`——这是**移植改名**，不是原版 bug。
- 递归 `dfs` 在 `n = 1e5` 的链上会爆栈：`...1.cpp` 给了「手写栈的迭代版 `dfs1`/`dfs2`」并在 main 里用，
  同时保留递归版作对照；`...2.cpp` 只有递归版（靠 `-Wl,--stack,268435456` 跑）。

**两版本**：`...1.cpp` 迭代 dfs（`ufe[MAXN][3]` 当栈，`push/pop`）+ `fread` 风格的 `cin`；
`...2.cpp` 递归 `dfs(u, f)`，深度数组叫 `dep`。

## 题目5 更为厉害（洛谷 P3899）

**老师的思路**：查询固定 `a`、`k`，数三元组 `(a, b, c)`：`a`、`b` 都是 `c` 的祖先且 `a ≠ b ≠ c`，
`dist(a, b) ≤ k`。既然 `a、b` 都在根到 `c` 的链上，它们必然有祖孙关系，于是按 `b` 的位置分两类：

1. **`b` 是 `a` 的真祖先**：`c` 可以是 `a` 的任意真后代 → 贡献 `(siz[a] - 1) * min(k, dep[a] - 1)`。
2. **`b` 是 `a` 的真后代**：要求 `dep[b] - dep[a] ≤ k`，`c` 是 `b` 的任意真后代
   → 贡献 `Σ (siz[b] - 1)`，求和范围是「子树 `a` 内、深度在 `[dep[a]+1, dep[a]+k]` 的点」。

第二类是二维偏序：子树 = dfn 上连续一段，深度又是一维 → 对**深度**建可持久化线段树，
按 dfn 顺序推进版本：`root[dfn[u]] = root[dfn[u]-1] + (下标 dep[u], 值 siz[u]-1)`。
查询 `[dfn[a]-1, dfn[a]+siz[a]-1]` 两个版本的差，在深度轴上查 `[dep[a]+1, dep[a]+k]` 的和。

**数据结构**：链式前向星 + 可持久化线段树（`ls/rs/sum`，`sum` 是 `long long`），
外加 `dep`、`siz`、`dfn` 三个 dfs 数组。

**转移 / 关键操作**：

- `dfs1(u, f)`：求 `dep`、`depth`（最大深度）、`siz`、`dfn`（`dfn` 只给进入时刻，子树是 `[dfn[u], dfn[u]+siz[u]-1]`）。
- `prepare()`：`dfs1` → `root[0] = build(1, depth)` → `dfs2` 按 dfn 建版本。
- `compute(a, k)`：`ans = (siz[a] - 1) * min(k, dep[a] - 1) + query(dep[a]+1, dep[a]+k, root[dfn[a]-1], root[dfn[a]+siz[a]-1])`。

**复杂度**：`O((n + m) log n)`。

**易错点**：

- `dep` 从 **1** 开始（第一项里的 `min(k, dep[a]-1)` 才不会算错）。
- `query` 没有写「区间越界返回 0」的剪枝，看起来危险，其实是**安全的**：
  只有 `dep[a] == depth` 时 `jobl = depth + 1`，此时区间退化成 `[depth+1, depth]`，
  第一句 `jobl <= l && r <= jobr` 直接成立，返回的是「该 dfn 段全量」= `siz[a] - 1`，
  而 `a` 在最大深度 ⇒ `siz[a] = 1` ⇒ 返回 `0`，正好是正确答案。**不需要改，也不是原版 bug。**
- 深链 `n = 3e5` 时递归 dfs 必爆栈：`...1.cpp` 用迭代版 `dfs3`/`dfs4`，`...2.cpp` 是递归版。

**两版本**：`...1.cpp` 迭代 dfs（`ufe` + `push/pop`）并在 main 里用；`...2.cpp` 只有递归 dfs，
头部注释写明「本机跑深链要加 `-Wl,--stack,268435456`」。

## C++ 移植要点

1. **命名冲突改名**：`left`/`right`/`next`/`size` → `ls`/`rs`/`nxt`/`siz`（与 `std::` 同名的四个）；
   `int lca = lca(u,v)` → 局部变量 `lcaNode`。都在源码注释里写明原因。
2. **类全部写成 `struct`**，字段 `public`，类名/方法名/变量名/中文注释/题目链接/多版本实现全部保留。
3. **静态数组不 `memset`**：所有清空动作（`cnt`、`head`、`pos`）集中到 `init()`，`main` 和 `tests.cpp` 显式调用；
   BSS 静态数组本来就零初始化，不需要额外清零。
4. **不用万能头**，显式 `#include <iostream>/<cstdio>/<algorithm>/<cstdlib>`；
   Java 的 `long` 一律 `long long`（P2633 的点权与答案、P3899 的 `sum`）。
5. **ACM 输入照原样实现**：P5919 有 `t` 组（`for t`），其余单组；P2633 的 `u` 要异或 `lastAns`；
   P5919 与 P2839 的给定量都要按 `lastAns` 解码。
6. **两处真 bug 修正**：P5919 的 `MAXT` 从 37 倍放大到 41 倍（实测 7875692 > 7400074）；
   P2633 的点权/答案从 `int` 改 `long long`（题面上限 `2^32 - 1`）。
7. **`std::sort` 排不了 `int[2]`**：`...03...1.cpp` 保留二维数组结构，改用 `std::qsort` + 比较器。

## 正确性验证

- 10 个实现文件逐个
  `g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456`：**0 error、0 warning**。
  （本机 `%TEMP%` 不可写，编译前要把 `$env:TMP` / `$env:TEMP` 指到工作目录。）
- [tests.cpp](../cpp/class158/tests.cpp)：`#define NO_MAIN` 后把 10 个文件分别包进 `namespace` 引入，
  覆盖四层——手算样例（01~05 各一个人工可核对的小例子，两版各跑一遍）、
  每题 500 组小规模随机对拍（暴力 = 朴素算法，含全等值 / 值域越界 / `k = 0` / `k` 极大）、
  边界（`n = 1`、排列整段 mex、`2^32 - 1`、最深节点查询）、
  最大规模（01/02 的 `n = m = 2e5`，03 的 `n = 2e4, m = 2.5e4`，04 的 `n = m = 1e5` 链，
  05 的 `n = m = 3e5` 随机树与 3e5 链），结果 `all pass`，耗时 3.42 s。
- 节点池实测（都断言 `cnt < MAXT`）：
  01 `7875692 / 8200082`、02 `4137705 / 4400022`、03 `347216 / 400020`、
  04 `1911782 / 2000020`、05 `1800063 / 6600022`。
  其中 04 最紧（余量约 4%），01 次之（约 4%）。
- 另有端到端 I/O 验证：用暴力算好标准答案，按各题**原始输入格式**（含 P5919 的多测、P2633 的异或解码、
  P2839 的 0 基解码后排序）生成输入喂给 10 个编译好的可执行文件，30 组 × 10 个文件全部一致。

## 本集小结

- 主席树本身不难，难在**认出「版本轴」**：位置轴（01 倒序 / 02 正序）、权值轴（03）、
  树根路径（04）、dfn + 深度（05）。认出轴之后，剩下的都是「两个版本相减」。
- 两个「看起来像 bug 但不是」的地方值得记住：P3899 的越界分支靠 `siz[a] = 1` 自洽；
  P2633 的 `int lca = lca(...)` 是 Java/C++ 语义差异，不是 Java 的错。
- 两个「真 bug」：P5919 节点池 37 倍不够（实测差 47 万），P2633 用 `int` 装不下 `2^32 - 1`。
- 深链 + 递归 dfs 是 C++ 移植的固定坑：本集两份代码里各给了一个「手写栈迭代版」做对照。