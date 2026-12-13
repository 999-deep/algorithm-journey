# 118【扩展】树上问题专题1-树上倍增和LCA-上

> 视频：[算法讲解118（B站 · 左程云）](https://www.bilibili.com/video/BV1DZ421J7Uc)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树上差分、LCA、Morris 遍历，A 组国赛偏难部分

**本集解决什么**：把 117 那套「跳 `2^p` 步」从线段搬到树上，一次解决两个问题——任意节点的第 k 个祖先（`O(log n)` 一次），以及任意两点的最近公共祖先 LCA（倍增在线版、tarjan 离线版各一套）。树上必须先有 `deep`（根在第几层）和父亲链，跳的方向从「往右」变成「往上」，其余递推一字不改。

**先学什么**：PPT 第 1 页原话是「前置知识 讲解056、讲解057 - 并查集；讲解059 - 链式前向星建图；讲解078、讲解079 - 树型dp，想系统学习动态规划看讲解066~讲解088；讲解117 - 倍增算法和ST表」。对应 [056 并查集](../notes/class056.html)、[057 并查集](../notes/class057.html)、[059 链式前向星建图](../notes/class059.html)、[078 树型dp](../notes/class078.html)、[079 树型dp](../notes/class079.html)、[117 倍增算法和ST表](../notes/class117.html)。同页还写明树上问题专题的顺序：专题1 树上倍增和 LCA-上（118，本节）→ 专题2（119）→ 专题3 树的重心（120）→ 专题4 树的直径（121）→ 专题5 树上差分（122）→ 专题6 换根 dp（123 及以后）。

## 题目目录

- [原理：deep、父亲链与往上跳的倍增表](#p1)
- [Code01：树节点的第 K 个祖先（LeetCode 1483）](#p2)
- [Code02：树上倍增求 LCA（两版）](#p3)
- [Code03：tarjan 求 LCA（两版）](#p4)

**文件**：[Code01_KthAncestor.cpp](../cpp/class118/Code01_KthAncestor.cpp)、[Code02_Multiply1.cpp](../cpp/class118/Code02_Multiply1.cpp)、[Code02_Multiply2.cpp](../cpp/class118/Code02_Multiply2.cpp)、[Code03_Tarjan1.cpp](../cpp/class118/Code03_Tarjan1.cpp)、[Code03_Tarjan2.cpp](../cpp/class118/Code03_Tarjan2.cpp)；对拍在 [tests.cpp](../cpp/class118/tests.cpp)。

---

## 一、原理：deep、父亲链与往上跳的倍增表

**关键观察**：树上每个点只有一条通到根的父亲链，长度最多 n。把「父亲」看成 0 号节点，并令 `deep[0] = 0`（其余点从 1 开始数），这一条哨兵同时干掉了两件麻烦事：根的父节点是 0 而不是空，以及「跳过头」时自然跳不动——因为 0 的深度比任何目标的深度都小。整棵树只用 `deep[]` 和 `stjump[][]` 两张表就够本集所有题，父亲链本身已经存在 `stjump[u][0]` 里。

**关键一步**：树上版本和 117 的线段版本是同一条递推：

```cpp
stjump[u][0] = f;                                  // 往上跳 1 步 = 父节点
for (int p = 1; p <= power; p++)
    stjump[u][p] = stjump[stjump[u][p-1]][p-1];    // 往上跳 2^p 步
```

建表必须**从上往下**做 dfs（父先算完，子才能引用父的整行），这正好是「dfs 入口处填表」的自然位置。

**边界与易错**：

1. `power = log2(n)`，`log2` 用位运算 `while ((1 << ans) <= (n >> 1)) ans++;`，别用浮点。
2. `n = 5×10⁵` 时 `power = 18`，表要开到 20 列，`stjump` 静态数组 `500001 × 20 × 4B ≈ 40MB`。
3. 链式前向星下标从 1 开始（0 当链尾），`cnt` 置 1。
4. 无向边存两遍，数组开 `MAXN << 1`；Code01 那种只往下走的树边存一遍就够。
5. 递归 dfs 在 50 万点的长链上会爆栈（w64devkit 默认线程栈 2MB），要迭代版或 `-Wl,--stack,268435456`。
6. `deep[0] = 0` 是全局零初始化给的，别手写 `deep[root] = deep[0] + 1` 之外的花样。

**自测**：本集 `tests.cpp` 里每条路径都先用 BFS 暴力建出 `par / dep`，再与倍增表的 `deep / stjump` 对拍（300 组随机树），建表这一层已经全绿（本次已运行）。

**复杂度**：建表 `O(n log n)` 时间、`O(n log n)` 空间；此后一次「爬 `2^p` 步」是 `O(log n)`。

---

## 二、Code01：树节点的第 K 个祖先

**关键观察**：`getKthAncestor(i, k)` 就是「从 i 往上走 k 步」。k 拆成二进制，正好对上预处理的 `2^p` 步表——**目标不是「走 k 步」，而是「走到第 `deep[i] - k` 层」**，用层号当判据省掉一次减法。

**关键一步**：

```cpp
if (deep[i] <= k) return -1;          // k 步会走出根，直接判死
int s = deep[i] - k;                  // 目标层数
for (int p = power; p >= 0; p--) {
    if (deep[stjump[i][p]] >= s) i = stjump[i][p];
}
return i;
```

`>= s` 而不是 `> s`：跳到 s 层就停，再往上就过了。`stjump[i][p]` 若已经是 0，`deep[0] = 0 < s`（s ≥ 1），条件不成立，所以永远跳不出根。

**边界与易错**：

1. 先判 `deep[i] <= k` 返回 -1，而不是靠循环兜底：k 可能比 `2^power` 还大，循环里根本走不到。
2. `k = 0` 时 `s = deep[i]`，没有任何跳能让 `deep` 变大，返回 i 本身。
3. LeetCode 会**反复 new TreeAncestor**（一堆测试共用静态数组），所以 `fill(head, head + n, 0)` 必须按当前 `n` 清，不能只清一次。
4. 节点编号 0-based，`head` 要从 0 开始清、`for (i = 1; i < n; i++) addEdge(parent[i], i)`，根 0 没有入边。
5. `deep[0] = 0` 保证了「目标层」判断不会误伤 0 号哨兵。
6. 这份实现是 `static` 成员 + 内层类，Java 里内层类带静态成员要 Java 16+，LeetCode 现在默认够；C++ 无此限制。

**自测**：树上 0-1、0-2、1-3、1-4、2-5、2-6（`parent = [-1,0,0,1,1,2,2]`），查 `(3,1) (5,2) (6,3) (2,0)` 应得 `1 / 0 / -1 / 2`（本次已运行）。第三问专抓「跳出头没判 -1」：6 的深度是 3，往上 3 步正好出根。`tests.cpp` 另有 200 组随机树逐点暴力对拍、10000 点链的 k=0 / k=deep-1 / k=deep 三连、50000 点菊花与随机树边界。

**复杂度**：建表 `O(n log n)`；单次查询 `O(log n)`；空间 `O(n log n)`。

---

## 三、Code02：树上倍增求 LCA（两版）

**关键观察**：LCA 的两步都靠「深度」和「`2^p` 跳」。第一步把深的那个提到与浅的同深，第二步**不看深度、只看「跳完是否还不同」**：从大往小试，只要 `stjump[a][p] != stjump[b][p]` 就同时跳，跳到最后停在 LCA 的两个不同儿子上，再往上一步就是答案。

**为什么按这几版演进**：逻辑上只有一份（`Multiply1` 的递归 dfs）；`Multiply2` 把 dfs 改成显式栈 `ufe[][]` 存 `(u, f, e)` 三元组。原因在注释里写得很直白——洛谷这道题的数据很毒，50 万点长链会让 Java 递归爆栈，C++ 虽然常能过，但本地 w64devkit 的 2MB 线程栈同样会爆。两版**倍增部分一字不差**，只换了 dfs 的写法。

**状态与不变量**：`deep[u]` 是 u 在第几层（根为 1，`deep[0] = 0`）；`stjump[u][p]` 是 u 往上 `2^p` 步的点（越过根就是 0）。不变量是「表在 dfs 入口就填满，任何时刻查询都只读已经填好的行」。

**关键一步**：

```cpp
// 1) 提到同深
for (int p = power; p >= 0; p--)
    if (deep[stjump[a][p]] >= deep[b]) a = stjump[a][p];
if (a == b) return a;
// 2) 一起往上跳，停在 LCA 的两个儿子
for (int p = power; p >= 0; p--)
    if (stjump[a][p] != stjump[b][p]) { a = stjump[a][p]; b = stjump[b][p]; }
return stjump[a][0];
```

**边界与易错**：

1. 第一步判据是 `deep[...] >= deep[b]`；写成 `>` 会永远差一层。第二步判据是「不相等」，写反就跳过头。
2. a、b 一开始就相同时（一个是另一个的祖先）必须提前返回，否则第二步会把两者一起推到根以上。
3. `stjump[a][p] = 0` 时 `deep[0] = 0`，第一步自然不跳；第二步里两者都为 0 时相等，也不跳——这两处都靠 0 号哨兵兜住，**不需要额外判空**。
4. 邻接表要 `MAXN << 1`：无向边双存，`n = 5×10⁵` 时 100 万条。
5. dfs 里 `if (to[e] != f)` 防回头；不能只判「没访问过」，树上有环时会漏。
6. `power` 用 `log2(n)`（n=500000 时 18），不要拍到 20 跑满，多出来的高位会白跳。
7. 迭代版 `ufe` 栈大小 `MAXN` 够用：每点最多一帧；`e == -1` 表示首次进入，`e == 0` 表示边处理完。

**自测**：洛谷 P3379 样例 `5 5 4`，边 `3-1 2-4 5-1 1-4`，询问 `(2,4) (3,2) (3,5) (1,2) (4,5)`，两版都应输出 `4 / 4 / 1 / 4 / 4`（本次已运行，两版输出逐个一致）。第一问专抓「提到同深后忘了再判相等」：2 的父就是 4，第一步结束 a 已等于 4。`tests.cpp` 里 300 组随机树 × 100 次询问与 BFS 暴力对拍，500000 点菊花（递归版）与 500000 点长链（迭代版）跑边界。

**复杂度**：建表 `O(n log n)`；单次查询 `O(log n)`（两段扫 `power`）；空间 `O(n log n)`。

---

## 四、Code03：tarjan 求 LCA（两版）

**关键观察**：询问可以离线。把每条询问挂到**两个端点**上，一次 dfs：进入 u 时 `visited[u] = true`；u 的子树全部处理完、从子节点回溯上来时，把子节点的并查集头并到 u 上。**当 u 处理自己的询问 `(u, v)` 时，若 v 已访问，则 `find(v)` 就是 LCA**——因为 v 所在集合已经并到了「v 与 u 的 LCA」那一层，而 u 自己还没并上去。

**为什么按这几版演进**：`Tarjan1` 是标准递归版（`find` + `tarjan` 两个递归）；`Tarjan2` 为了改迭代版，先对递归版做了一次等价变形——注释掉子节点回溯后的 `father[v] = u`，改在 u 自己处理完询问之后写 `father[u] = f`，然后照着这个形状摊平成显式栈，`find` 也改成用数组当栈的两段式（先一路压，再统一挂到根）。两版的**答案与询问顺序完全一致**，只是谁在什么时候合并父亲。

**状态与不变量**：`visited[u]` = u 已进 dfs；`father[u]` 是并查集代表（初始 `father[i] = i`）。不变量：任一时刻，**已访问点的集合里，每个并查集恰好是一片已经回溯完的子树**，其代表是该子树在 dfs 树上的最高点。

**关键一步**：

```cpp
// 递归版：子节点回溯后才并上来
tarjan(v, u); father[v] = u;

// 迭代版必须换写法：u 的询问先答，再并给父亲
for (q = headQuery[u]; q != 0; q = queryNext[q])
    if (visited[queryTo[q]]) ans[queryIndex[q]] = find(queryTo[q]);
father[u] = f;
```

顺序是命门：`find(v)` 必须在 `father[u] = f` **之前**。反过来的话 u 已经被并进父亲，`find(v)` 会把 LCA 抬到 u 的祖先，答案整体偏上。

**边界与易错**：

1. 询问要**双挂**（`addQuery(u,v,i)` 和 `addQuery(v,u,i)`），否则从后处理的那端点看不到对方，答案空缺为 0。
2. `visited[v]` 判的是对方**是否已进 dfs**，不是「是否回溯完」——回溯完的点仍在集合里，照样是有效信息。
3. 递归版 `father[v] = u` 的位置在递归调用返回之后；迭代版对应的是 `e == 0` 分支——**两个位置其实等价**，因为迭代栈在子帧结束时才轮到 u 帧继续。
4. `qcnt` 和 `tcnt` 都从 1 开始，`head` 数组 1~n 清零，`visited` 也要（多组数据时必需）。
5. `find` 的迭代版只用 `father` 一个数组，第二段循环就是在做路径压缩，别写成只挂第一层。
6. `ans` 按 `queryIndex` 回填，所以同一对点问两次也能各答各的。
7. 根节点的 `f = 0`，会把 `father[root]` 写成 0；`0` 号从未 `visited`，不影响判断。

**自测**：同一份 P3379 样例，两版都应输出 `4 / 4 / 1 / 4 / 4`（本次已运行）。第三问 `(3,5)` 的答案是 1，专抓「询问只挂一头」——只挂一头时这条会输出 0。`tests.cpp` 里 300 组随机树 × 60 询问对拍，500000 点菊花 + 200000 询问、500000 点长链 + 200000 询问跑边界。

**复杂度**：`O((n + m) · α(n))` 时间（并查集近 O(1)），空间 `O(n + m)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 内层类带 `static` | Java 里 inner class 有静态成员要 Java 16+，LeetCode 默认满足；C++ 内层 `struct` 随便写，统一用 `inline static` 省掉定义 |
| 数组叫 `next` / `stack` | Java 写在类里无所谓；C++ 若挪成全局会跟 `std::next`、`std::stack` 撞名，所以全部留在 `struct` 里当静态成员 |
| `Arrays.fill(arr, lo, hi, v)` | C++ 是左闭右开 `fill(arr + lo, arr + hi, v)`，**`hi` 也要照抄**：Code01 清 `0..n-1`，Code02/03 清 `1..n` |
| `new int[MAXN]` 静态 | `inline static int arr[MAXN]`；40MB 的 `stjump` 必须放静态区，别放函数栈 |
| `StreamTokenizer` + `PrintWriter` | `cin` / `cout` 加 `ios::sync_with_stdio(false)`，`endl` 一律 `'\n'` |
| 递归的栈 | Java 默认栈深约几千，50 万链直接 `StackOverflowError`；C++ 本地 w64devkit 默认线程栈 2MB 同样爆，测试时加 `-Wl,--stack,268435456`，或用 `Multiply2` / `Tarjan2` 的迭代版 |
| `boolean[]` | `bool visited[MAXN]`，`fill(visited + 1, visited + n + 1, false)` |
| `Objects` 比较 | 全是 `int`，无装箱；C++ 直接用 `==`，别手滑写 `strcmp` 之类 |
| `TreeAncestor(int n, int[] parent)` | C++ 用 `const vector<int>&`，`parent.size()` 取长度；LeetCode 提交时把内层 `struct` 提出来改名即可 |

数据范围：Code01（LeetCode 1483）`n ≤ 5×10⁴`，`MAXN = 50001`、`LIMIT = 16`；Code02/Code03（P3379）`n, m ≤ 5×10⁵`，`MAXN = 500001`、`LIMIT = 20`。全部用 `int` 足够。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：5 个实现 + `tests.cpp`，统一
  `g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456`，6 个目标全部 0 error、0 warning（本次实跑）。
  加栈参数是因为 `tests.cpp` 会在 50000 点链上跑递归，默认 2MB 线程栈不够。
- Code01 本次实跑（输入 `7 / -1 0 0 1 1 2 2 / 4 / (3,1) (5,2) (6,3) (2,0)`）：
  ```
  1
  0
  -1
  2
  ```
- 四个 LCA 实现跑同一份 P3379 样例（`5 5 4`，边 `3 1 / 2 4 / 5 1 / 1 4`，询问 `2 4 / 3 2 / 3 5 / 1 2 / 4 5`），`Multiply1 / Multiply2 / Tarjan1 / Tarjan2` 输出全为：
  ```
  4
  4
  1
  4
  4
  ```
- `tests.cpp` 本次实跑输出：
  ```
  Code01_KthAncestor ok
  Code02 小数据对拍 ok
  Code02 最大边界 ok
  Code03 小数据对拍 ok
  Code03 最大边界 ok
  耗时 421 ms
  all pass
  ```
- 对拍口径：`BruteTree` 用 BFS 求 `par / dep`，再逐层爬到同深、一起爬到相等；随机树按 `节点 i 随机挂到 [1, i-1]` 生成，根随机、询问随机（可重复）。最大边界里递归版跑菊花图（深度 2）验证 `MAXN` 边界，50 万长链交给迭代版验证栈与正确性（长链 LCA = `min(a,b)`，可闭式核对）。
- 待核实：课件第 1 页只写了专题顺序与前置，未给出 P3379 的数据范围数字；本文 `n, m ≤ 5×10⁵` 来自洛谷题面，非 PPT。

</details>
