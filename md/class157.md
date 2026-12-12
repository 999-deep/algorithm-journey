# 157【挺难】可持久化线段树和标记永久化

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

本集讲一件事：**怎么让线段树「记住历史」**。核心只有两招——「改哪条链就复制哪条链」（路径复制），
以及「不下传懒标记，改成把标记永久挂在节点上」（标记永久化）。十份代码就是这两招的排列组合：

1. **单点可持久化**（Code01/02）——只复制根到叶的一条链，查询顺着版本根走，P3919 与 P3834 是同一套模板的
   两种用法（存值 vs 存「每个名次出现了几次」）。
2. **区间修改的经典做法**（Code03）——带懒标记的可持久化，`pushdown` 的时候必须**先克隆左右儿子**再往下传，
   否则会把老版本改脏；代价是空间常数大（`70n`），好处是查询/修改都还是普通线段树的写法。
3. **标记永久化**（Code04）——先在最普通的 P3372 上把「不下传、沿路累加 `addHistory`」练熟。
4. **标记永久化 + 可持久化**（Code05）——把 3 和 4 合起来：每次修改只克隆路径上的节点、标记留在原地，
   空间从 `70n` 降到 `25n`，这就是 HDU 4348 能过的写法。

## 文件索引

| 题目 | 平台 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 单点修改的可持久化线段树模版题1（Java 直译版） | 洛谷 P3919 | [Code01_PointPersistent1.cpp](../cpp/class157/Code01_PointPersistent1.cpp) | `n m`；n 个数；m 行 `v op x [y]`；`op=2` 时输出 `a[x]` |
| 单点修改的可持久化线段树模版题1（C++ 稿还原版） | 洛谷 P3919 | [Code01_PointPersistent2.cpp](../cpp/class157/Code01_PointPersistent2.cpp) | 同上（原 java 文件里就是一整段注释掉的 C++） |
| 单点修改的可持久化线段树模版题2 / 区间第 k 小 | 洛谷 P3834 | [Code02_PointPersistent1.cpp](../cpp/class157/Code02_PointPersistent1.cpp) | `n m`；n 个数；m 行 `l r k`；输出区间第 k 小 |
| 单点修改的可持久化线段树模版题2（C++ 稿还原版） | 洛谷 P3834 | [Code02_PointPersistent2.cpp](../cpp/class157/Code02_PointPersistent2.cpp) | 同上 |
| 区间修改的可持久化线段树，经典方式（Java 直译版） | 洛谷 SP11470 / SPOJ TTM | [Code03_RangePersistentClassic1.cpp](../cpp/class157/Code03_RangePersistentClassic1.cpp) | `n m`；n 个数；m 行 `C x y z` / `Q x y` / `H x y z` / `B x`；`Q`、`H` 输出区间和 |
| 区间修改的可持久化线段树，经典方式（C++ 稿还原版） | 洛谷 SP11470 / SPOJ TTM | [Code03_RangePersistentClassic2.cpp](../cpp/class157/Code03_RangePersistentClassic2.cpp) | 同上 |
| 标记永久化：区间加 + 区间和（Java 直译版） | 洛谷 P3372 | [Code04_TagPermanentization1.cpp](../cpp/class157/Code04_TagPermanentization1.cpp) | `n m`；n 个数；m 行 `1 x y k` / `2 x y`；`2` 输出区间和 |
| 标记永久化：区间加 + 区间和（C++ 稿还原版） | 洛谷 P3372 | [Code04_TagPermanentization2.cpp](../cpp/class157/Code04_TagPermanentization2.cpp) | 同上 |
| 可持久化 + 标记永久化省空间（Java 直译版） | HDU 4348 | [Code05_RangePersistentLessSpace1.cpp](../cpp/class157/Code05_RangePersistentLessSpace1.cpp) | 多组读到 EOF：`n m`；n 个数；m 行同上；每组 `Q`/`H` 输出区间和 |
| 可持久化 + 标记永久化省空间（C++ 稿还原版） | HDU 4348 | [Code05_RangePersistentLessSpace2.cpp](../cpp/class157/Code05_RangePersistentLessSpace2.cpp) | 同上（`while (cin >> n >> m)` 多组） |

> 每道题都有两份：`...1.cpp` 是 Java 源码逐行直译（IO 换成 `fread`/`getchar`），
> `...2.cpp` 是把原 java 文件里那段**注释掉的 C++ 稿**还原成真代码（IO 用 `cin`/`cout`）。
> 两份算法完全一致，`tests.cpp` 对每个输入都要求两份输出逐字节相同。

## 题目1 单点修改的可持久化线段树模版题1

**老师的思路**：可持久化不是「给每个版本存一棵树」，而是「只存这次修改真正变了的节点」。
单点修改只会影响根到叶的一条链（约 `log n` 个节点），其余子树全部与老版本共用。

**数据结构**：

- `root[i]`：第 i 号版本的头节点编号，0 号版本由原数组 `build` 出来；
- `ls[] / rs[]`：左右儿子（原 Java 叫 `left/right`，C++ 里与 `std::left / std::right` 撞名，见移植要点）；
- `value[]`：只有叶节点有值，内部节点这个字段没用；
- `cnt`：节点池指针，`MAXT = 23n`（`n = 10^6` 时 2300 万）。

**关键操作**：

- `build(l, r)`：正常递归建树，叶子写 `arr[l]`，返回新编号；
- `update(jobi, jobv, l, r, i)`：先 `++cnt` 造一个新节点，**三个字段全部从老节点 i 拷贝**，
  再只往「jobi 落在的那一侧」递归，回来的新儿子接上；
- `query(jobi, l, r, i)`：一点不复制，沿版本根一路向下走到叶子取 `value`。

**复杂度**：时间每次 `O(log n)`，空间 `O(n + m log n)`。实测 `n = m = 10^6`（一半查询）时
节点数 1247 万，离 2300 万上限还有富余。

**易错点**：

- 拷贝必须在「递归之前」做，否则新节点的儿子指向的是老版本；
- `op == 2` 时也要 `root[i] = root[version]` 占住版本号，否则后面按操作计数取版本会错位；
- `MAXT` 别按 `n log n` 卡死，`23n` 是老师给的安全系数（每次修改深度最多 20 层 + 建树的 2n）。

## 题目2 单点修改的可持久化线段树模版题2

**老师的思路**：区间第 k 小 = 「前缀版本的权值计数树相减」。把 `arr[1..i]` 建成第 i 号版本，
每个节点存「这个名次区间里出现了几个数」，于是 `[l, r]` 的计数就是 `root[r] - root[l-1]`。

**数据结构**：先离散化（`sorted[]` 排序去重，`s` 为不同值个数），`root[0] = build(1, s)` 全 0；
`insert(jobi, ...)` 与题目1的 `update` 同构，只是叶子不加值、沿路 `siz[rt] = siz[i] + 1`。

**关键操作**：

- `kth(num)`：二分找 `num` 在 `sorted` 里的排名（`sorted[mid] <= num` 取最右）；
- `query(jobk, l, r, u, v)`：`lsize = siz[ls[v]] - siz[ls[u]]`，`lsize >= k` 走左，否则 `k -= lsize` 走右，
  到叶子返回名次 `l`，外面再用 `sorted[rank]` 还原成原值。

**复杂度**：建树 + n 次插入 `O(n log n)`，每次查询 `O(log n)`；空间 `22n`。
实测 `n = m = 2·10^5` 时 367 万节点（`s` 最大 2e5，每个版本约 18 层）。

**易错点**：

- 是 `root[l-1]` 与 `root[r]` 相减，不是 `root[l]`；
- 递归里 `k` 要减掉左子树的差，减完再进右子树；
- 值域有 0 和负数，离散化后一切按排名走，别再拿原值当下标。

## 题目3 区间修改的可持久化线段树，经典的方式

**老师的思路**：区间加会同时碰到多个节点，光复制一条链不够，于是沿用普通线段树的懒标记，
**但每次下传前先把左右儿子各克隆一份**——`down(i)` 里 `ls[i] = clone(ls[i])`、`rs[i] = clone(rs[i])`。
这样老版本的儿子不被改，新版本拿到了自己的副本。

**数据结构**：`root[t]` 为时间戳 t 的版本；`sum[]` 区间和（`long long`）、`add[]` 懒标记（`long long`）；
`clone(i)` 复制节点的四个字段；`MAXT = 70n`。

**关键操作**：

- `addRange(...)`：先 `clone(i)` 得到 `rt`，整段覆盖就 `lazy(rt, v, len)`；否则 `down(rt, ...)` 后
  只往有交集的一侧递归，最后 `up(rt)`；
- `query(...)`：**也要 `down(i, ...)`**，因为标记可能压在当前节点上、答案要靠子节点算；
- 四个操作：`C` 区间加并 `t++`、`Q` 查当前版本、`H` 查指定版本、`B` 只是把 `t` 改回去
  （新分支会覆盖 `root[t+1]`，老版本数组不用清）。

**复杂度**：单次 `O(log n)`，空间 `O((n + m log n))`，常数按 `70n` 开。

**易错点**：

- `query` 看起来是只读，但它会 `down` → 会 `clone` → **会消耗节点**，所以空间不是 `25n` 而是 `70n`；
- `down` 里的 `ln / rn` 是左右子树的长度，不是左右端点；
- `B` 之后再做 `C`，是覆盖 `root[t+1]`，不是追加；
- 这题 Java 逻辑正确但过不了（出题方按 C++ 时限卡），所以有 `...2.cpp` 的 C++ 稿。

## 题目4 标记永久化：区间加 + 区间和

**老师的思路**：懒标记不下传，直接「永久」挂在节点上；查询时把一路遇到的标记累加成 `addHistory`，
走到被完全覆盖的节点时用 `sum[i] + addHistory * len` 还原真实和。

**数据结构**：`sum[i]` 的定义要改——**不是真实区间和**，而是「只考虑来到本节点或继续往下走的任务，
被上方范围截住的任务不算」；`addTag[i]` 是永久标记；数组开 `4n`。

**关键操作**：

- `add(jobl, jobr, v, l, r, i)`：先算交集长度 `b - a + 1`（`a = max(jobl,l)`、`b = min(jobr,r)`），
  `sum[i] += v * 长度`；整段覆盖就 `addTag[i] += v`，否则只往有交集的一侧递归，**没有 `up`**；
- `query(jobl, jobr, addHistory, l, r, i)`：整段覆盖返回 `sum[i] + addHistory * (r-l+1)`；
  否则带 `addHistory + addTag[i]` 往两侧递归。

**复杂度**：`O(log n)` 单次，空间 `O(n)`（`4n` 就够），常数比带 lazy 的版本小。

**易错点**：

- `sum` 的语义变了，`add` 里不能再 `up`，也不能写成「子树和相加」；
- `addHistory` 只能往下加、不能回退，递归分叉时要各带一份（值传递，别写成员变量）；
- 交集长度算错是这题最常见的 WA，`b - a + 1` 在 `l..r` 完全被包含时就是 `r - l + 1`。

## 题目5 标记永久化减少空间 + 可持久化

**老师的思路**：把题目3的「经典方式」换成题目4的「标记永久化」——修改时只克隆路径上的节点、
标记留在节点里、不下传也不克隆儿子，于是空间立刻从 `70n` 掉到 `25n`。

**数据结构**：`root[]`、`ls/rs`、`sum[]`、`addTag[]`，`MAXT = 25n`。

**关键操作**：

- `add(...)`：`clone` 出新节点后 `sum[rt] = sum[i] + jobv * 交集长度`、`addTag[rt] = addTag[i]`，
  整段覆盖就 `addTag[rt] += jobv`，否则只改有交集的一侧；
- `query(...)`：与题目4完全一样，`sum[i] + addHistory * len`。

**复杂度**：时间 `O(log n)`，空间 `O(n + m log n)`，`25n` 的常数。

**易错点**：

- `sum[rt]` 一定要写成 `sum[i] + jobv * 交集长度`，而不是从子节点 `up`（子节点根本没被改）；
- `clone` 之后**先继承 `addTag[i]` 再判断是否整段加**，顺序反了标记会丢；
- HDU 4348 是**多组数据读到 EOF**，原 Java 版只读一组就结束，交到 HDU 上多组会 WA（移植时已修正，
  见文件头注释：`while (in.hasNext())` / `while (std::cin >> n >> m)`，每组开头 `init()`）。

## C++ 移植要点

- **类 → `struct` + `static` 成员**：原 Java 的 `public static` 字段/方法整体收进同名 `struct`，
  方法仍是 `static`，数组用 `static inline`（C++17 的 inline 变量，避免每个 TU 一份定义）。
- **`left / right / size` 必须改名**：C++ 里与 `std::left`、`std::right`、`std::size` 同名，
  `using namespace std` 时会直接编译错，改成 `ls / rs / siz`（各文件注释里都写明了）。
- **`add[]` 数组 vs `add()` 方法**：Code03 原 Java 两者同名，C++ 不允许成员变量和成员函数同名，
  方法改名 `addRange(...)`；Cod04/05 的数组叫 `addTag`，与方法 `add` 不冲突，保持原名。
- **`long` → `long long`**：区间和、懒标记、`addHistory` 全部 64 位；Code04 的 `readLong` 单独抽出来，
  避免 `readInt` 把 1e9 量级的加数截断。
- **参数名遮蔽成员**：`lazy(int i, long long v, int n)` 的 `n` 是「区间长度」，遮蔽了全局的 `n`，
  原 Java 就是这样，C++ 原样保留并在注释里标注，别顺手「修」成 `len`（一改就要连带 4 处调用）。
- **IO 两套**：直译版保留 `FastIO/FastReader`（`fread` 缓冲 + `printf`，1e6 规模必须），
  还原版用 `ios::sync_with_stdio(false)` + `cin/cout`；`nextInt()` 在 EOF 时返回 0（原 Java 抛异常），
  只影响畸形输入。
- **`main` 用 `#ifndef NO_MAIN` 包住**：`tests.cpp` 里 `#define NO_MAIN` 后 include 十份实现，
  每份包一层 `init() + solve()` 直接跑原 main 逻辑；`init()` 只清 `cnt` / `t`，数组不清（用到才写）。
- **`tests.cpp` 的 e2e 重定向要用文件描述符**：直译版走 `fread`/`getchar`（stdio 缓冲），
  只改 `std::cin.rdbuf` 是无效的，必须 `_dup2` 到 fd 0/1，跑完还要把 `cin` 和 `getchar` 两级缓冲
  抽干到 EOF，否则上一条用例的残留字节会喂给下一条（这个坑在测试里已经处理）。

## 正确性验证

- **逐文件编译**：10 个 cpp 全部 `g++ -std=c++17 -O2 -Wall -c`，GCC 16.2.0（w64devkit），
  **0 error、0 warning**；`tests.cpp` 同样 `-Wall` 0 warning，链接时带 `"-Wl,--stack,268435456"`。
- **端到端对拍**：`tests.cpp` 用 `#define NO_MAIN` include 十份实现，
  **3652 次端到端比对全部通过**（同一份输入喂给两道题的 Java 直译版 / C++ 还原版，逐行比对输出）：
  1. **手算样例**：P3919 官方样例、P3834 官方样例、TTM 的「C 加 10 后和 45」、P3372 样例、
     HDU4348 的 `Q 4 4 / Q 1 10 / ...`，外加回退后开新分支、多组数据拼接、`3 个 1e9 加 1e9 = 6e9` 溢出用例；
  2. **随机对拍**：每题 300~400 组，`n, m ≤ 8`，参考解就是「每个版本存一整份数组」的暴力
     （P3834 的参考解是 `nth_element`），覆盖负值、全相等、`n = 1`、`±10^9` 边界；
  3. **最大规模**：P3919 `n = m = 10^6`（节点 1247 万）、P3834 `n = m = 2·10^5`（367 万）、
     TTM / P3372 / HDU4348 各 `n = m = 10^5`（TTM 471 万、HDU4348 28 万），
     并在跑完后断言节点数没有越过各自的 `MAXT`；
  4. **HDU4348 多组数据**：两组拼在一个输入里，验证 `while (读到 EOF)` 的版本切换与 `init()` 复位。
- 对拍过程中修掉的问题（都在测试代码或移植层，算法本身没动）：
  - `tests.cpp` 里 `g_trace` 漏了声明（编译不过）；
  - HDU4348「回退后开新分支」那条手写用例 `m` 写成 8，实际只有 7 条操作，
    多出来的一次读不到输入，`cin` 版会把上一个 `op` 重放、多打一行；
  - Code05 的 Java 原版只读一组数据，与 HDU4348 的「多组读到 EOF」不符，移植时补成循环并在文件头注明。
- 跑完已删除本目录下所有 `.exe` / `.o`。

## 本集小结

- 可持久化的本质是**路径复制**：单点改复制一条链，区间改复制「被懒标记波及的那部分」，
  没碰过的子树永远共用。空间估算就看「每次操作最多新建多少节点」。
- 带懒标记的可持久化有两条路：
  - **经典方式**（Code03）：保留 `pushdown`，但 `down` 前先 `clone` 儿子，查询也会写内存，空间 `70n`；
  - **标记永久化**（Code05）：不 `down`、标记留原地，查询沿途累加，空间 `25n`。
  两者时间都是 `O(log n)`，区别只在「谁承担标记的传递」。
- 标记永久化的 `sum` 语义是这集最容易写错的地方：它**不是**真实区间和，而是「不考虑被上方截住的任务」的和，
  所以 `add` 里没有 `up`，查询必须把 `addHistory` 一路带下去。
- 工程上三件事必做：`left/right/size` 改名、`long` 升 `long long`、`main` 用 `NO_MAIN` 包住；
  测试上两件事必做：stdio 缓冲要按 fd 重定向并抽干、多组数据的题要真的喂多组。