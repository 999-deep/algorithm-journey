# 113【扩展】线段树专题4-线段树解决区间合并的问题

> 视频：[算法讲解113（B站 · 左程云）](https://www.bilibili.com/video/BV1Gz421y7YX)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树状数组、线段树、倍增 ST 表，A 组国赛用得上，机试基本不考

**本集解决什么**：这一集只讲一个模型——**区间合并**，也就是「一个区间的最优答案可能横跨中点，光靠左右孩子的答案拼不出来」。解法是给每个节点多记两个边角信息：**贴左边界的最长前缀 `pre`、贴右边界的最长后缀 `suf`**，合并时 `pre/suf` 负责把左右两侧「接」起来。四道题（序列操作、最长交替子串、地道战、旅馆）都是这一套皮，差别只在「什么算合法」「修改是置位还是取反」「查询要不要带回三段结果」。

**先学什么**：PPT 第 1 页标注的前置原话是「**讲解110 - 线段树原理和代码详解，一定要掌握了再看这节课，理解会非常顺利**」，即 [110 线段树原理和代码详解](../notes/class110.html)。本集是「线段树专题」第 4 讲：110 原理 → 111 离散化/二分搜索/特别修改 → 112 维护更多类型信息 → **113 区间合并（本节）** → 114 开点线段树/区间最值与历史最值 → 115 线段树与扫描线。PPT 还预告「讲解116会讲述摩尔投票系列问题」，其中第 4 题同样属于区间合并类。

## 题目目录

- [区间合并模型：len / pre / suf 三件套](#p1)
- [Code01：序列操作（洛谷 P2572）](#p2)
- [Code02：最长 LR 交替子串（洛谷 P6492）](#p3)
- [Code03：地道相连的房子（洛谷 P1503）](#p4)
- [Code04：旅馆（洛谷 P2894）](#p5)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_SequenceOperation.cpp](../cpp/class113/Code01_SequenceOperation.cpp) | [P2572 [SCOI2010] 序列操作](https://www.luogu.com.cn/problem/P2572) | ACM |
| [Code02_LongestAlternateSubstring.cpp](../cpp/class113/Code02_LongestAlternateSubstring.cpp) | [P6492 [COCI2010-2011#6] STEP](https://www.luogu.com.cn/problem/P6492) | ACM |
| [Code03_TunnelWarfare.cpp](../cpp/class113/Code03_TunnelWarfare.cpp) | [P1503 鬼子进村](https://www.luogu.com.cn/problem/P1503) | ACM；多组数据读到 EOF |
| [Code04_Hotel.cpp](../cpp/class113/Code04_Hotel.cpp) | [P2894 [USACO08FEB] Hotel G](https://www.luogu.com.cn/problem/P2894) | ACM |
| [tests.cpp](../cpp/class113/tests.cpp) | — | `#define NO_MAIN` 后 include 上面 4 个，再配独立暴力对拍 |

---

## 一、区间合并模型：len / pre / suf 三件套

**关键观察**：课件的原话是「区间合并类问题最经典的模型 —— 连续 1 的最长子串长度」。线段树每个节点维护三个量：`len`（区间内连续 1 的最长子串长度）、`pre`（连续 1 的最长**前缀**长度）、`suf`（连续 1 的最长**后缀**长度）。只维护 `len` 是不够的：`len` 只告诉你「某一段里最长的一坨有多长」，却不告诉你「这一坨有没有顶到区间边界」。而横跨左右两个孩子的那一坨，恰好等于「左孩子的 `suf` + 右孩子的 `pre`」——想知道它有多长，必须同时知道 `suf(左)` 和 `pre(右)`。

**为什么必须三个**：

```
len(父) = max( len(左), len(右), suf(左) + pre(右) )
pre(父) = pre(左) 整段都满 ? len(左) + pre(右) : pre(左)
suf(父) = suf(右) 整段都满 ? len(右) + suf(左) : suf(右)
```

`pre`/`suf` 的延伸条件是「左孩子整段都是 1」（即 `len(左) == 左段长度`）——这是唯一容易漏的判断。

**关键一步**：**查询必须返回三元组，不能只返回一个数**。因为查询区间会被切成若干个不连续的段，把这些段拼起来时，跨界的候选值要靠相邻两段的 `suf`/`pre` 现算。本集 Code01 的做法是让 `queryLongest` 返回 `array<int,3>`（依次是 `len/pre/suf`），拼接时按实际覆盖长度累加：

```cpp
// 任务实际影响了左侧范围的几个点 -> mid - max(jobl, l) + 1
// 任务实际影响了右侧范围的几个点 -> min(r, jobr) - mid
```

**边界与易错**：①拼接时用的是「被任务实际覆盖到的长度」，不是整段长度，拿整段长度去判断「左段是否全 1」会算出根本不存在的合并；②单点/叶子节点的 `len/pre/suf` 都给 1（合法的长度至少是 1，给 0 会让父节点少算）；③`pre`/`suf` 的延伸必须同时判「整段满足」和「跨中点的两个位置满足」，缺一不可。

**自测**：模型本身没有独立可执行程序，它的正确性由下面四题的 `tests.cpp` 对拍覆盖（本次已运行，见文末）。

**复杂度**：单点/区间修改与查询均 O(log n)，建树 O(n)，总空间 O(n)。

---

## 二、Code01：序列操作（洛谷 P2572）

**关键观察**：`01` 序列上三种修改（区间置 0、区间置 1、区间取反）与两种查询（区间 1 的个数、区间最长连续 1）。既然是「连续 1 最长」，就套区间合并模型；麻烦在于**取反**——取反后「连续 1 最长」会变成「连续 0 最长」，所以节点不能只存一套 1 的信息。解法：**同时维护两套**，`len0/pre0/suf0` 与 `len1/pre1/suf1`，外加 `sum`（1 的个数，用来回答操作 3）。

**状态与不变量**：节点上除了两套合并信息 + `sum`，还有两种懒标记：`change`（这个区间被整体重置成了 0 还是 1，配 `updFlag` 表示有没有重置任务）与 `revFlag`（有没有取反任务）。不变量是：**任何时刻一个节点上不会同时「挂着待下发的重置」和「待下发的取反」**——取反会先被吸收进重置值里。

**关键一步**：取反不是重算，而是两套信息整体对调：

```cpp
static void reverseLazy(int i, int n) {
    swap(len0[i], len1[i]); swap(pre0[i], pre1[i]); swap(suf0[i], suf1[i]);
    sum[i] = n - sum[i];
    if (updFlag[i]) change[i] ^= 1;   // 有重置任务：直接改重置值，不挂 revFlag
    else revFlag[i] = !revFlag[i];
}
```

`down` 里必须**先下发重置、再下发取反**（重置会把区间抹成同一状态，取反在它之后才有意义）。

**边界与易错**：①题面**下标从 0 开始**，C++ 版统一 `jobl + 1 / jobr + 1` 转成 1-based（`main` 里就是这么做的）；②`queryLongest` 拼接时用「实际覆盖长度」算 `pre/suf`（上一节已强调），否则 `[l,r]` 只被部分命中时会多接一段；③全 0 段的 `len0/pre0/suf0` 应等于段长，写 0 会让父节点永远接不上；④区间置 0/置 1 命中整段时直接 `lazy` 返回，别再递归下去。

**自测**（本次已运行）：

```
输入：
4 7
1 0 1 1
3 0 3        -> 3    ([0,3] 里 1 的个数)
4 0 3        -> 2    ([0,3] 里最长连续 1)
2 1 1              (下标 1 取反，序列变 1111)
3 0 3        -> 4
4 0 3        -> 4
0 0 2              ([0,2] 置 0，序列变 0001)
4 0 3        -> 1
```

能抓到两类错：把 0-based 当 1-based（第二次查询就偏）；取反只换 `len` 不换 `pre/suf`（第三次查询对、第四次错）。

**复杂度**：O((n+m) log n)，空间 O(n)；`inline static int a[MAXN << 2]` 四倍空间。

---

## 三、Code02：最长 LR 交替子串（洛谷 P6492）

**关键观察**：交替子串的定义是「相邻两个字符都不同」。所以真正决定答案的只有**相邻字符是否相同**这件事。节点维护 `len/pre/suf`（口径改成「交替」），而「两个孩子的边界能不能接上」这一判断，直接读原始数组的 `arr[mid]` 与 `arr[mid+1]`——这也正是这个版本的 `up` 要传 `(l, r)` 而不是只传长度的原因。修改只有单点，所以**没有懒标记**，一路递归到叶子把 `arr[jobi]` 取反，回溯时 `up` 即可。

**关键一步**：

```cpp
static void up(int l, int r, int i) {
    len[i] = max(len[i << 1], len[i << 1 | 1]);
    pre[i] = pre[i << 1];
    suf[i] = suf[i << 1 | 1];
    int mid = (l + r) >> 1, ln = mid - l + 1, rn = r - mid;
    if (arr[mid] != arr[mid + 1]) {          // 只有边界两位不同，才允许跨界拼
        len[i] = max(len[i], suf[i << 1] + pre[i << 1 | 1]);
        if (len[i << 1] == ln) pre[i] = ln + pre[i << 1 | 1];
        if (len[i << 1 | 1] == rn) suf[i] = rn + suf[i << 1];
    }
}
```

**状态与不变量**：`arr[]` 存 0/1（L/R），叶子的 `len=pre=suf=1`；对任意节点，`pre` 一定等于「贴着左边界的那一段最长交替前缀」，`len` 一定 ≥ `max(pre, suf)`。

**边界与易错**：①`pre`/`suf` 的延伸必须以「左孩子整段都交替」（`len(左) == 左段长`）为前提，漏了这个判断会把断点当成连续；②叶子给 1 而不是 0，`n = 1` 时答案是 1；③每次修改后**只查根** `len[1]`，不要再去查区间——题目问的是整个字符串。

**自测**（本次已运行）：

```
输入：
5 2
3            -> 3    (LLRLL：第 2~4 位 LRL 长 3)
4            -> 2    (LLRRL：只有 L R / R L 这种长 2 的)
```

能抓到：`pre` 延伸漏判「整段交替」时，第二个查询会给出 3 或 4。

**复杂度**：O((n+q) log n)；单点修改 O(log n)，整体查询 O(1)（读根）。

---

## 四、Code03：地道相连的房子（洛谷 P1503）

**关键观察**：「x 号房子能到达几座房子」= **包含 x 的那一段连续存活房子的长度**。注意这**不是**「区间内最长连续 1」（那是 `len`），所以这一版干脆不维护 `len`，只维护 `pre` 和 `suf`。摧毁/恢复都是**单点**置 0 / 置 1，恢复用栈记录上次摧毁的编号。

**状态与不变量**：`pre[i]` / `suf[i]` 是该段内连续存活的最长前缀 / 后缀；`stack[]` 是「被摧毁房子的编号栈」，`R` 就弹出栈顶把那一间恢复。不变量：`stack` 里存的永远是还处于摧毁状态的房子，按摧毁时间倒序。

**关键一步**：查询是一条**带着「潜台词」的下沉**——「从 `jobi` 向两侧扩展，一定不会越出当前 `l..r` 范围」。于是：

```cpp
if (jobi <= mid) {
    if (jobi > mid - suf[i << 1]) return suf[i << 1] + pre[i << 1 | 1]; // 已吃满左孩子后缀
    else return query(jobi, l, mid, i << 1);
} else {
    if (mid + pre[i << 1 | 1] >= jobi) return suf[i << 1] + pre[i << 1 | 1]; // 对称
    else return query(jobi, mid + 1, r, i << 1 | 1);
}
```

`jobi > mid - suf[左]` 的意思是：从 `jobi` 一路向右，已经顶到了左孩子的右边界，那这一段就得跨到右孩子的 `pre` 上去，答案不再是「某个孩子里的长度」而是两者之和。

**边界与易错**：①更新用 `update(jobi, jobv, ...)`，叶子写 `pre[i] = suf[i] = jobv`，`jobv=0` 摧毁、`jobv=1` 恢复；②`R` 在栈空时什么都不做（本题不保证 `R` 一定有房子可恢复，别弹空栈）；③这是**多组数据读到文件尾**的题，`main` 用 `while (cin >> n >> m)`，每组开头都要重新 `build(1, n, 1)`；④查询的剪枝条件写反（比如把 `>=` 写成 `>`）就会永远进不到「跨界合并」那一支，答案偏小。

**自测**（本次已运行）：

```
输入：
7 9
D 3   -> 摧毁 3
Q 3   -> 0
D 5   -> 摧毁 5
Q 4   -> 1    (4 号孤立，3 和 5 都断了)
Q 5   -> 0
R     -> 恢复 5
Q 5   -> 4    (4,5,6,7)
R     -> 恢复 3
Q 3   -> 7    (全通)
```

能抓到：`R` 不弹栈 / 弹错顺序；以及 `Q x` 当 x 已被摧毁时没返回 0。

**复杂度**：O((n+m) log n)；空间 O(n)。

---

## 五、Code04：旅馆（洛谷 P2894）

**关键观察**：操作 1 要「找出至少连续 x 间空房，且**最左**的起点」。这不是区间最大值查询，而是一次**有方向的下降**：先看左孩子里够不够，再看「跨中点那一段」（`suf(左) + pre(右)`）够不够，最后才去右孩子。三者的顺序天然保证了「最左」。

**状态与不变量**：`len/pre/suf` 全部用**空房**口径；懒标记 `change`（这段被整体重置成 0=全空 / 1=全满）+ `updFlag`。`lazy(i, v, n)` 里 `len = pre = suf = (v == 0 ? n : 0)`，即置空时三项都吃满段长、置满时三项都归零。

**关键一步**：

```cpp
static int queryLeft(int x, int l, int r, int i) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    if (len[i << 1] >= x) return queryLeft(x, l, mid, i << 1);       // 最先查左边
    if (suf[i << 1] + pre[i << 1 | 1] >= x) return mid - suf[i << 1] + 1;  // 再查跨界
    return queryLeft(x, mid + 1, r, i << 1 | 1);                     // 最后查右边
}
```

调用前先判 `len[1] < x` → 输出 `0` 且**不办入住**（不修改），找到之后才把 `[left, left+x-1]` 置满（`jobv = 1`）。

**边界与易错**：①入住只标 `x` 间，不是整段，别把 `queryLeft` 的返回区间的「整个父节点」都置满；②`up(i, ln, rn)` 这里传的是**长度**而不是 `l, r`，`pre = (len[左] < ln ? pre[左] : pre[左] + pre[右])`——用 `len[左] < ln` 判「左段没全空」，别写成 `pre[左] < ln`；③`down` 只在 `updFlag[i]` 为真时下发，下发后要清标记；④操作 2 从 `x` 起清空 `y` 间，按题面 `x + y - 1 ≤ n`，自己造数据时别越界。

**自测**（本次已运行）：

```
输入：
10 6
1 3   -> 1    (入住 1~3)
1 3   -> 4    (入住 4~6)
1 3   -> 7    (入住 7~9)
1 3   -> 0    (只剩 10 号一间，不够 3 间)
2 4 3        (清空 4~6)
1 3   -> 4
```

能抓到：跨界那一条漏判时，第二次查询会输出 `10` 或 `0`；`up` 用 `pre[左] < ln` 判断时，第三、五次查询会错。

**复杂度**：O((n+m) log n)；空间 O(n)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 成员与方法同名 | Java 原版懒标记数组就叫 `update`、`reverse`，C++ 里和成员函数同名不合法，故改名 `updFlag`、`revFlag`，逻辑不变 |
| 静态数组 | Java `static int[] a = new int[MAXN << 2]` → C++ 在 struct 里写 `inline static int a[MAXN << 2]`；`MAXN` 用 `static const int`，且数组开 `MAXN << 2` |
| 下标基准 | P2572 题面 0-based，C++ 版在 `main` 里 `jobl+1 / jobr+1` 转 1-based；其余三题本身 1-based |
| 返回三元组 | Java 返回 `int[]`，C++ 用 `std::array<int, 3>`（Code01 的 `queryLongest`） |
| 输入输出 | Java 的 `StreamTokenizer`/`FastReader` → `ios::sync_with_stdio(false); cin.tie(nullptr);`；P1503 是多组数据到 EOF，用 `while (cin >> n >> m)` |
| 同名成员 `stack` | Code03 的栈数组成员就叫 `stack`，类内裸写 `stack[stackSize]` 访问的是成员不是 `std::stack`，别加 `std::` |
| 编译 | 需 C++17（`std::array` 返回 + `inline static` 成员），本仓库统一 `-std=c++17 -O2 -Wall` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

编译环境：`..\toolchain\w64devkit\bin\g++.exe`（GCC 16.2），`-std=c++17 -O2 -Wall`。编译前先设临时目录：

```powershell
$env:TMP="$PWD\tmpdir\tmp"
```

单题编译（4 个文件，退出码均 0，0 error 0 warning）：

```
BUILD Code01_SequenceOperation exit=0
BUILD Code02_LongestAlternateSubstring exit=0
BUILD Code03_TunnelWarfare exit=0
BUILD Code04_Hotel exit=0
```

四题自测实跑（输入/输出原样）：

```
### P2572  输入 4 7 / 1 0 1 1 / 3 0 3 / 4 0 3 / 2 1 1 / 3 0 3 / 4 0 3 / 0 0 2 / 4 0 3
3
2
4
4
1

### P6492  输入 5 2 / 3 / 4
3
2

### P1503  输入 7 9 / D 3 / Q 3 / D 5 / Q 4 / Q 5 / R / Q 5 / R / Q 3
0
1
0
4
7

### P2894  输入 10 6 / 1 3 / 1 3 / 1 3 / 1 3 / 2 4 3 / 1 3
1
4
7
0
4
```

对拍（`tests.cpp`，`#define NO_MAIN` 后 include 全部 4 个 cpp，自带独立暴力）：

```
[ok] Code01 small random (400 x 60 ops)
[ok] Code01 max n = 100000 (deep recursion + 整段操作)
[ok] Code02 small random (400 x 120 toggles)
[ok] Code02 max n = 200000, q = 200000
[ok] Code03 small random (300 x 100 ops)
[ok] Code03 max n = 50000, m = 50000 (暴力核对 118 次)
[ok] Code04 small random (300 x 60 ops)
[ok] Code04 max n = 50000, m = 50000 (暴力核对 136 次)
耗时 674 ms
all pass
```

（`tests.cpp` 的编译退出码 0，进程退出码 0；上述 15 行是完整输出。）

待核实：
- PPT 只给了 4 道题的测试链接，本集没有额外补充题；`tests.cpp` 是仓库自建对拍，不属于原题。
- Code03 的「多组数据读到文件尾」来自原 Java 的 `while (nextToken != TT_EOF)`，洛谷题面本身是按单组描述的——两种写法在洛谷都能过（多组读法在单组输入下等价），保留原写法。

</details>
