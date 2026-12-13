# 158【挺难】可持久化线段树解决区间查询问题

> 视频：[算法讲解158（B站 · 左程云）](https://www.bilibili.com/video/BV1puw7emEVu)

> **适用范围**：B · 蓝桥 A 组国赛 / NOI 提高组 — 主席树（可持久化权值线段树）的经典应用；机试偶尔以「区间第 k 小」出现，其余题目多为竞赛向

**本集解决什么**：上一集讲的是「怎么持久化」，这一集全是「拿它去查什么」。五个题的套路可以归成三类：把「第一次出现」变成位置上的 0/1（题 1）；把「最近一次出现」压成最小值（题 2）；把「路径 / 区间」的计数拆成几棵版本树相减（题 3、4、5）。共同点是要先想清楚**版本代表什么、节点维护什么、查询时拿哪几个根相减**，代码本身和上一集的模版几乎一样。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解051 - 二分答案法，本节课题目3；讲解079 - 树型dp-下，dfn序的内容，本节课题目5；讲解118 - 树上倍增和LCA，本节课题目4；讲解118 - 树上dfs从递归版改成迭代版，本节课题目4、题目5；讲解157 - 可持久化线段树和标记永久化」。对应笔记：[051 二分答案法](../notes/class051.html)、[079 树型dp-下](../notes/class079.html)、[118 树上倍增和LCA](../notes/class118.html)、[157 可持久化线段树和标记永久化](../notes/class157.html)。特别提醒：题 4、题 5 在 Java 里必须把 dfs 改成迭代版，C++ 递归能过但深链同样危险。

## 题目目录

- [Code01 第一次出现位置的序列：从右往左建版本](#p1)
- [Code02 区间 mex：维护「最近一次出现位置」的最小值](#p2)
- [Code03 浮动区间的最大上中位数：二分答案 + 最大前后缀](#p3)
- [Code04 树上路径第 k 小：四个根相减](#p4)
- [Code05 更为厉害：dfn 序 + 按深度查询](#p5)

**文件**：每个实现有两个版本（`1` 是 Java 移植版，`2` 是原 C++ 版）——[Code01_FirstTimeSequence1.cpp](../cpp/class158/Code01_FirstTimeSequence1.cpp) / [Code01_FirstTimeSequence2.cpp](../cpp/class158/Code01_FirstTimeSequence2.cpp)、[Code02_MissingSmallest1.cpp](../cpp/class158/Code02_MissingSmallest1.cpp) / [Code02_MissingSmallest2.cpp](../cpp/class158/Code02_MissingSmallest2.cpp)、[Code03_LargestUpMedian1.cpp](../cpp/class158/Code03_LargestUpMedian1.cpp) / [Code03_LargestUpMedian2.cpp](../cpp/class158/Code03_LargestUpMedian2.cpp)、[Code04_CountOnTree1.cpp](../cpp/class158/Code04_CountOnTree1.cpp) / [Code04_CountOnTree2.cpp](../cpp/class158/Code04_CountOnTree2.cpp)、[Code05_MoreImpressive1.cpp](../cpp/class158/Code05_MoreImpressive1.cpp) / [Code05_MoreImpressive2.cpp](../cpp/class158/Code05_MoreImpressive2.cpp)；对拍在 [tests.cpp](../cpp/class158/tests.cpp)。

---

## 一、Code01：第一次出现位置的序列（HDU 5919）

**题目**：n 个数，m 次查询 `l r`：把 `arr[l..r]` 中每个数**第一次出现**的位置按位置排成序列，长度记为 s，输出序列里第 `s/2`（向上取整）个位置。强制在线：`a=(给定l+lastAns)%n+1`，`b=(给定r+lastAns)%n+1`，真实 `l=min(a,b)`、`r=max(a,b)`。`n,m ≤ 2×10^5`，多组数据。

**关键观察**：**从右往左**建版本。`root[i]` 只保留「每个数在 `[i..n]` 中第一次出现的位置」，一个位置有标记记 1，否则 0。走到 i 时，如果 `arr[i]` 以前出现过（位置 `pos`），就先把 `pos` 的 1 减掉，再把 i 加 1——这样版本里每个值永远只有一个标记，且是最靠左的那个。于是 `root[l]` 在 `[l,r]` 内的标记数，恰好就是 `arr[l..r]` 的不同值个数 s；第 k 个 1 的位置就是第 k 个「首次出现位置」。

**关键一步**：

```cpp
if (pos[arr[i]] == 0) root[i] = update(i, 1, 1, n, root[i + 1]);
else {
    root[i] = update(pos[arr[i]], -1, 1, n, root[i + 1]);  // 旧位置消掉
    root[i] = update(i, 1, 1, n, root[i]);                 // 新位置记上
}
pos[arr[i]] = i;
```

查询：`s = querySize(l, r, root[l])`，`k = (s + 1) / 2`，再 `queryKth`。

**边界与易错**：
- 节点池按 `41n` 开：最坏整个数组同一种数时，除 i=n 外每个位置都要两次 `update`，实测 `n = m = 2×10^5` 用了 7,875,692 个节点，原来的 `37n`（7,400,074）装不下。
- 解码后必须先取 `min/max`，否则 l 可能大于 r。
- `s/2` 向上取整写成 `(s+1)/2`，不是 `s/2`。
- 多组数据每次 `init()` 清 `cnt` 和 `pos[]`；输出格式是 `Case #t:` 后每个答案前一个空格。
- `arr[i]` 值域到 2e5，`pos` 按值下标开。

**自测**（本次已运行）：`1 / 5 2 / 1 2 1 3 2 / 0 4 / 0 0` → `Case #1: 2 3`。第一条：解码得 `[1,5]`，不同值首次出现在位置 1、2、4，s=3，第 2 个是 2。第二条带着 `lastAns=2` 解码成 `[3,3]`，答案是 3。专抓「忘了带 lastAns 解码」和「没有取 min/max」。

**复杂度**：建树 `O(n log n)`，单次查询 `O(log n)`，空间 `O(n log n)`（常数约 2 次 update/位置）。

---

## 二、Code02：区间 mex（洛谷 P4137）

**题目**：n 个数，m 次查询 `l r`，输出 `arr[l..r]` 里没有出现的最小自然数（0 算自然数）。要求在线。`n,m ≤ 2×10^5`，`0 ≤ arr[i] ≤ 2×10^5`。

**关键观察**：对每个前缀 r 建版本，节点维护「该值域区间内，每个数字**最近一次出现位置**的最小值」`lateLeft`。查询 `[l,r]` 用 `root[r]`：如果左半的 `lateLeft < l`，说明左半至少有一个数字最近一次出现早于 l（也就是在 `[l,r]` 里没出现），缺失的一定在左半；否则左半全都出现过，缺失的在右半。一路走到叶，就是最小的缺失值。

**关键一步**：

```cpp
// update 到叶：lateLeft[rt] = i；回溯：lateLeft[rt] = min(lateLeft[ls], lateLeft[rs])
if (lateLeft[ls[i]] < pos) return query(pos, l, mid, ls[i]);
else return query(pos, mid + 1, r, rs[i]);
```

**边界与易错**：
- 值域取 `0..n`：区间长度最多 n+1 个位置，mex 不会超过 n。
- `arr[i] > n` 或 `< 0` 时**不能** update，直接 `root[i] = root[i-1]`，否则越界或破坏下标语义。
- `lateLeft` 初值 0 表示「从没出现过」，而查询参数 l ≥ 1，所以 0 < l 恒成立，缺失值总会被找到。
- 查询传的是 `root[r]` 和参数 `l`，别把两者写反。
- `MAXT = 22n`。

**自测**（本次已运行）：`5 5 / 2 1 0 2 1 / 1 2 / 2 3 / 2 4 / 3 5 / 4 5` → `0`、`2`、`3`、`3`、`0`。逐个手算：`[2,1]→0`，`[1,0]→2`，`[1,0,2]→3`，`[0,2,1]→3`，`[2,1]→0`。专抓「拿 root[l] 查」——那样会把 l 之前的位置也算进来。

**复杂度**：`O((n+m) log n)`，空间 `O(n log n)`。

---

## 三、Code03：浮动区间的最大上中位数（洛谷 P2839）

**题目**：n 个数，m 次查询 `a b c d`（保证 a<b<c<d）：左端点在 `[a,b]`、右端点在 `[c,d]` 之间任选，问哪个区间的**上中位数**最大，输出这个最大值。强制在线，四个参数都要先 `(x+lastAns)%n+1` 再排序。`n ≤ 20000`，`m ≤ 25000`。

**关键观察**：中位数可以二分。对阈值 v，把 `< v` 记 -1、`≥ v` 记 +1，则「区间和 ≥ 0」等价于「上中位数 ≥ v」。固定 v 后，左端点落在 `[a,b]`、右端点落在 `[c,d]`，最优区间一定形如：`[a..b]` 的**最大后缀**（非空）+ `[b+1..c-1]` 整段 + `[c..d]` 的**最大前缀**（非空）。把值从小到大排序，`root[v]` 表示「前 v-1 小的位置已置 -1」的版本，于是每个 v 的判定都是 `O(log n)`，外层再二分 v。

**关键一步**：

```cpp
initInfo(); query(a, b, 1, n, root[v]); best = info[1];          // 最大后缀
initInfo(); query(c, d, 1, n, root[v]); best += info[0];         // 最大前缀
if (b + 1 <= c - 1) { initInfo(); query(b+1, c-1, ...); best += info[2]; }
return best >= 0;
```

`mergeRight` 合并区间信息：`pre = max(pre, sum + pre右)`，`suf = max(suf右, suf + sum右)`，`sum` 累加。

**边界与易错**：
- 前后缀**不能为空**，所以 `info` 初值是 `-INF`、`sum=0`；`INF` 取得比 n 大即可（这里 1e7）。
- 中间段 `b+1..c-1` 可能为空，要判 `b+1 <= c-1` 再查。
- `arr` 是 `int[n][2]`（位置、值），C++ 的 `std::sort` 不能整体赋值数组元素，按值排序要用 `qsort`。
- 值相等不影响正确性：二分最后取 `arr[mid][1]`，同一数值段内答案相同。
- `root[1]` 是全 +1 的树，`root[i]` 是把第 i-1 小的位置改成 -1。
- 节点池 `20n`，实测 347,216 / 400,020。

**自测**（本次已运行）：`4 / 1 2 3 4 / 1 / 0 1 2 3` → `3`。解码后 a=1,b=2,c=3,d=4；可选区间里 `[1,4]` 上中位数是第 3 小 = 3，`[2,3]` 是两者较大 = 3，最大为 3。专抓「前后缀允许为空」——那会把答案抬到 4。

**复杂度**：建树 `O(n log n)`，单次判定 `O(log n)`，二分 `O(log n)`，总 `O(n log n + m log² n)`。

---

## 四、Code04：树上路径第 k 小（洛谷 P2633 Count on a tree）

**题目**：n 个点的树，点权，m 次查询 `u v k`：路径 u~v 上第 k 小的点权。强制在线：真实 `u = 给定u ^ lastAns`，v、k 不变。点权到 `2^32-1`。`n,m ≤ 10^5`。

**关键观察**：把「根到 u 的路径」当成一个版本：`root[u]` 是在 `root[father[u]]` 上插入 `arr[u]` 得到的权值线段树。那么路径 u~v 的计数 = `root[u] + root[v] - root[lca] - root[father(lca)]`——lca 被多算一次、它的父亲被多减一次，正好抵消。求第 k 小和主席树完全一样，只是每个节点要拿四个根一起走。

**关键一步**：

```cpp
int lsize = siz[ls[u]] + siz[ls[v]] - siz[ls[lca]] - siz[ls[lcafa]];
if (lsize >= jobk) 走左，四个根都换成 ls；
else jobk -= lsize，走右，四个根都换成 rs；
```

**边界与易错**：
- 点权上限 `2^32-1`，必须 `long long` 存和输出，`int` 会截断。
- 局部变量不能叫 `lca`：会遮蔽同名函数，C++ 直接编译不过，代码里叫 `lcaNode`。
- `u` 要异或 `lastAns`，`v`、`k` 不加密；`lastAns` 初值 0。
- 递归 dfs 在 1e5 的链上会爆栈，文件里另给了迭代版 `dfs2`；Java 必须用迭代版。
- `MAXT = 20n`，实测 1,911,782 / 2,000,020，余量不大。
- lca 用倍增，根的父亲是 0，`deep[0]=0`，`root[0]` 是空树。

**自测**（本次已运行）：`4 3 / 10 20 30 40 / 1 2 / 2 3 / 2 4 / 2 3 1 / 21 4 3 / 43 4 2` → `20`、`40`、`30`。第一条路径 2~3 是 {20,30}，第 1 小 20；第二条 `21^20=1`，路径 1~4 是 {10,20,40}，第 3 小 40；第三条 `43^40=3`，路径 3~4 是 {30,20,40}，第 2 小 30。专抓「忘减 father(lca)」（路径会少一个点）和「u 没异或」。

**复杂度**：建树 `O(n log n)`，每次查询 `O(log n + log n)`（lca + 主席树），空间 `O(n log n)`。

---

## 五、Code05：更为厉害（洛谷 P3899）

**题目**：n 个点的有根树（1 为根），m 次查询 `a k`：数三元组 `(a,b,c)`，要求 a、b、c 互不相同，a、b 都是 c 的祖先，且 a、b 距离 ≤ k。`n,m ≤ 3×10^5`。

**关键观察**：c 同时在 `subtree(a)` 和 `subtree(b)` 里，所以 a、b 必有祖孙关系。固定查询点 a，分两类：
1. **b 是 a 的祖先**：b 有 `min(k, deep[a]-1)` 种选法；c 可以是 `subtree(a)` 里除 a 外的任意点，`siz[a]-1` 种。
2. **b 是 a 的后代**：只有距离 ≤ k 的后代才行；每个这样的 b 贡献 `siz[b]-1` 个 c（c 在 `subtree(b)` 里且不等于 b）。

第二类用 dfn 序：按 dfn 建版本，每个点在自己的深度上贡献 `siz-1`；查询 `subtree(a)` 的 dfn 区间 `[dfn[a], dfn[a]+siz[a]-1]` 内、深度在 `(deep[a], deep[a]+k]` 的贡献和。

**关键一步**：

```cpp
long long ans = (long long)(siz[a]-1) * min(k, deep[a]-1);
ans += query(deep[a]+1, deep[a]+k, 1, depth,
             root[dfn[a]-1], root[dfn[a]+siz[a]-1]);
```

**边界与易错**：
- 答案用 `long long`：`siz` 最多 3e5，乘积能到 9e10。
- `k` 可能为 0，第二类区间为空；`k` 也可能远大于树深，查询区间右端超出 `depth` 时不会访问非法节点，但别自己把下标算出界。
- 必须先 `dfs3` 求出 `deep/siz/dfn` 和整棵树的 `depth`，`build(1, depth)`，再 `dfs4` 建版本；顺序反了 `root[dfn[a]-1]` 还没建。
- 深链 3e5 时递归 dfs 必爆，用文件里的迭代版 `dfs3/dfs4`（栈里存 u、f、e 三个量）。
- `MAXT = 22n`，实测 1,800,063 / 6,600,022。

**自测**（本次已运行）：`5 2 / 1 2 / 1 3 / 2 4 / 2 5 / 2 2 / 4 1` → `2`、`0`。第一问 a=2：b 只能是 1（祖先，距离 1≤2），c 取 4 或 5，共 2；第二问 a=4、k=1：祖先 b=2 但 subtree(4) 除 4 外为空，后代也没有，答案 0。专抓「把 b 是后代那一类漏掉」和「siz 没减 1 导致 c=b」。

**复杂度**：`O(n log n)` 建树，单次查询 `O(log n)`，空间 `O(n log n)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `left` / `right` / `next` / `size` | 与 `std::left`、`std::right`、`std::next`、`std::size` 重名，统一改 `ls` / `rs` / `nxt` / `siz` |
| 局部变量 `lca` | 会遮蔽同名函数 `lca(...)`，C++ 编译不过，改 `lcaNode` |
| 点权范围 | 题 4 点权到 `2^32-1`，`int` 装不下，`arr`、答案全用 `long long` |
| 二维数组排序 | 题 3 的 `int arr[n][2]` 不能用 `std::sort` 整体交换，按值排序用 `qsort` |
| 静态数组 | 原 `new` 数组收进全局/`static`，统一 `init()` 清 `cnt`、`pos`、`head`、`t` |
| dfs 爆栈 | 题 4、5 的链状数据递归 dfs 会爆栈，Java 必须改迭代版；C++ 文件里也备了迭代版 |
| 节点池 | 41n / 22n / 20n / 20n / 22n 是每题的硬上限，实测最紧的是题 1（7.87M / 8.2M） |
| 强制在线 | 解码顺序：先 `(给定值 + lastAns) % n + 1`（题 1、3），或 `给定u ^ lastAns`（题 4），再更新 `lastAns` |
| 多组数据 | 题 1 有 `cases` 组，每次 `init()`；输出 `Case #t:` |
| 提交 | 结构体/类名改 `Main` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456"` 编译 10 个实现 + `tests.cpp`，**0 error、0 warning**（GCC 16.2.0，w64devkit）。
- `tests.exe` 本次实跑（全量）：

```
class158 验证开始
[ok] 手算样例（01~05，两版各一遍）
[ok] 01 随机对拍 500 组（n <= 12，值域 0~3，含大量重复）
[ok] 02 随机对拍 500 组（n <= 12，值域故意越过 n）
[ok] 03 随机对拍 500 组（n <= 10，值域 1~5，大量相等值）
[ok] 04 随机对拍 500 组（n <= 10，含重复点权与 2^32 - 1）
[ok] 05 随机对拍 500 组（随机树 + 链，含 k = 0 与 k 极大）
[ok] 边界：n=1、全等值、值域越界、排列整段、相邻 a b c d、2^32-1、k=0、k 极大、最深节点
     01 节点池：v1 cnt=7875692 / MAXT=8200082
     01 节点池：v2 cnt=7875692 / MAXT=8200082
     02 节点池：v1 cnt=4137705 / MAXT=4400022
     02 节点池：v2 cnt=4137705 / MAXT=4400022
     03 节点池：v1 cnt=347216 / MAXT=400020
     03 节点池：v2 cnt=347216 / MAXT=400020
     04 节点池：v1 cnt=1911782 / MAXT=2000020
     04 v2（递归 dfs）cnt=1911782 / MAXT=2000020
     05 节点池：v1 cnt=1800063 / MAXT=6600022
     05 v2（递归 dfs）cnt=1800063 / MAXT=6600022
[ok] 最大规模（01/02 2e5、03 2e4+2.5e4、04 1e5、05 3e5，节点池均未溢出），耗时 3.84 s
all pass
```

- 各实现 main 本次实跑（输入见各题「自测」）：
  - Code01（HDU5919）→ `Case #1: 2 3`
  - Code02（P4137）→ `0 / 2 / 3 / 3 / 0`
  - Code03（P2839）→ `3`
  - Code04（P2633）→ `20 / 40 / 30`
  - Code05（P3899）→ `2 / 0`
- 待核实：本集没有修改 `cpp/`。题 1 的 `41n`、题 4 的 `long long` 都是源码注释里声明的「修正原版 bug」，本次只在 C++ 侧验证了结果与节点池，未对照 Java 原文件复现原问题。

</details>
