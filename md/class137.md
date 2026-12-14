# 137【扩展】线性基-下

> 视频：[算法讲解137（B站 · 左程云）](https://www.bilibili.com/video/BV1yS421X7n1)

> **适用范围**：C · ACM 省选 / 金牌 — 线性基合并、树的路径、图的环空间，省选和 ACM 才考

**本集解决什么**：上一集只会「一个数组的线性基」，这一集给它接上三种真实结构——**实数域**（物品属性是浮点向量，靠消元判线性相关）、**线段树**（每个节点存一份基，区间查询时把 `O(log n)` 份基合并）、**树和图**（树上路径用「带深度的基」，图上路径用「所有环的异或和建基」）。四条主线各一道题，前两条是数据结构，后两条是图论建模。

**先学什么**：PPT 第 1 页「前置知识」原话是「讲解110 - 线段树原理和代码详解，本节课题目2需要」「讲解118 - 树上倍增和LCA-上 + dfs递归版改成迭代版，本节课题目3、题目4需要」「讲解136 - 异或空间线性基-上」。对应 [110 线段树](../notes/class110.html)、[118 树上倍增与 LCA](../notes/class118.html)、[136 线性基-上](../notes/class136.html)。本集是「线性基」专题第 2 节，上集讲原理，本集讲**合并**和**结合其它结构**。

**一句总纲**：线性基之间可以**合并**——把一个基的每个非零元插到另一个基里，就得到两个张成空间之和的基。本节四个题全都是「合并在不同结构上的落地」。

## 题目目录

- [实数域线性基：装备购买（Code01）](#p1)
- [线段树维护线性基：P哥的桶（Code02）](#p2)
- [树上路径：幸运数字（Code03 递归版 / 迭代版）](#p3)
- [图的环空间：路径最大异或和（Code04 递归版 / 迭代版）](#p4)

**文件**：[Code01_BuyEquipment.cpp](../cpp/class137/Code01_BuyEquipment.cpp)、[Code02_BucketMaximumXor.cpp](../cpp/class137/Code02_BucketMaximumXor.cpp)、[Code03_LuckyNumber1.cpp](../cpp/class137/Code03_LuckyNumber1.cpp)、[Code03_LuckyNumber2.cpp](../cpp/class137/Code03_LuckyNumber2.cpp)、[Code04_MaximumXorOfPath1.cpp](../cpp/class137/Code04_MaximumXorOfPath1.cpp)、[Code04_MaximumXorOfPath2.cpp](../cpp/class137/Code04_MaximumXorOfPath2.cpp)、[tests.cpp](../cpp/class137/tests.cpp)

---

## 一、实数域线性基：装备购买（Code01）

**关键观察**：题面那个「a×0.5 + b×2 = c 就说明 c 不必要」说的就是**线性相关**：每个物品是 `m` 维向量，一组物品「都没有不必要的」= 这组向量线性无关。于是问题变成「在向量组里选一个**极大无关组**，且总价格最小」——这是拟阵上的最小权基，**按价格从小到大贪心、能插就插**就是最优。注意这里所有运算都在实数域，不能再用异或，只能用高斯消元。

**关键一步**：把每个物品当成一行，前 `m` 列是属性、第 `m+1` 列是价格；按价格升序排，逐行 `insert` 做实数版高斯消元：

```cpp
static bool insert(int i) {
    for (int j = 1; j <= m; j++) {
        if (fabs(row[i][j]) >= sml) {        // 这一列还有东西
            if (basis[j] == 0) { basis[j] = i; return true; }   // 占主元
            double rate = row[i][j] / row[basis[j]][j];
            for (int k = j; k <= m; k++) {
                row[i][k] -= rate * row[basis[j]][k];           // 消掉第 j 列
            }
        }
    }
    return false;                            // 消成全 0：不必要
}
```

`basis[j]` 存的是**行号**而不是数值——因为消元时要用 `row[basis[j]]` 那一整行当主元行。

**状态与不变量**：`basis[j] != 0` 表示第 `j` 列已有主元行；`cnt` 是最终秩（= 最多能买几件），`cost` 是这些主元行原价之和。价格列**不参与消元**，所以 `k` 只到 `m`。

**边界与易错**：

- 容差 `sml = 1e-5`：属性值 ≤ 1000，消元产生的分数在这个量级下 `1e-5` 够用；取 `1e-9` 会把浮点残渣当非零，取 `1e-2` 会把真实的小主元吃掉。这是**唯一**需要拍脑袋的参数，写题解时要说清。
- 排序比较器不能写成 `a[m+1] <= b[m+1] ? -1 : 1`：价格相等时正反都返回 -1，违反严格弱序，Java 对长度 > 32 的数组会抛 `Comparison method violates its general contract!`，`std::sort` 是未定义行为。C++ 版改成行指针 + `a[m+1] < b[m+1]`（[Code01_BuyEquipment.cpp:61](../cpp/class137/Code01_BuyEquipment.cpp#L61)）。
- C++ 里 `double[502]` 不能直接 `sort`，所以用 `row[i]` 指针数组指向排序后的行，之后一律写 `row[i][k]`；漏改一处就会读到没排序的 `mat[i]`。
- 价格是 double，累加后 `(int) price` 安全（题面价格是整数）；但别拿 `fabs(cost - round(cost))` 这类花活。
- `cnt` 一定要靠 `insert` 的返回值累加，不能写 `min(n, m)`——秩可能更小。

**自测**（本次已运行）：`3 3` / `1 2 3` / `3 4 5` / `2 6 4` / 价格 `8 9 10` → **`3 27`**。三行按价格 8、9、10 依次插：第 1 行占第 1 列，第 2 行消完得 `(0,-2,-4)` 占第 2 列，第 3 行消完剩 `(0,0,2)` 占第 3 列，秩 3，全买，`8+9+10 = 27`。`tests.cpp` 用「子集全枚举 + 独立秩判定」对拍（805 checks）。

**复杂度**：每行最多 `m` 次主元，每次消 `m` 列，`O(nm^2)`，`n, m ≤ 500` 约 `1.25×10^8` 次浮点运算；空间 `502×502` 的 `double` 约 2 MB。

---

## 二、线段树维护线性基：P哥的桶（Code02）

**关键观察**：单点插入 + 区间查询最大异或和，是「可合并信息」的标准线段树形状：**线性基可合并**（插基即合并），所以每个节点存自己区间的基；插入只影响根到叶的一条链（`O(log n)` 个节点），查询把 `O(log n)` 个整覆盖节点的基**并进一个临时基**，再贪心求最大。

**关键一步**：

```cpp
static void add(int jobi, int jobv, int l, int r, int i) {
    insert(treeBasis[i], jobv);              // 每个经过的节点都插一次
    if (l < r) { int mid = (l + r) >> 1; ... 往一边递归 ... }
}

static void merge(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        for (int j = BIT; j >= 0; j--)       // 把这份基整体并进 basis
            if (treeBasis[i][j] != 0) insert(basis, treeBasis[i][j]);
    } else { ... 两侧分别 merge ... }
}

static int query(int jobl, int jobr, int m) {
    fill(basis, basis + BIT + 1, 0);         // 先清空，别带上次的残留
    merge(jobl, jobr, 1, m, 1);
    int ans = 0;
    for (int j = BIT; j >= 0; j--) ans = max(ans, ans ^ basis[j]);
    return ans;
}
```

**为什么合并是对的**：`basis` 里装的是「已经收下的节点」的基，把新节点每个基元再 `insert` 一遍，等于把它的张成空间并进来；线性基对「加法/并」封闭，所以最终 `basis` 就是整个区间所有数字的基，最大异或和用 136 的老贪心即可。

**边界与易错**：

- `BIT = 30`：`v ≤ 2^31 - 1`，最高位是 30。写成 `31` 会多扫一位（不影响正确性但慢），写成 `29` 会漏位。
- 节点数 `4m`，每个节点 `BIT+1 = 31` 个 `int`：`4×5×10^4×31×4B ≈ 24.8 MB`。Java 写成 `int[][] treeBasis = new int[MAXN<<2][BIT+1]` 是 20 万个独立数组对象，内存和 GC 都很难看；C++ 是一整块连续内存，没有这个问题。
- `insert(int* basis, int num)` 传的是「某一个节点的基」，C++ 用指针区分「哪个基」，Java 靠对象变量（引用）传参，语义一样。
- `merge` 的递归条件：`jobl <= mid` 走左、`jobr > mid` 走右，两个 `if` 不是互斥的。
- `query` 里 `fill` 不能省：`basis` 是全局的，不清空会把上次查询的空间带进来（会变大，答案错）。
- 插入时把 `jobv` 插到 `O(log m)` 个节点上，一个数字被存了多份——这是空间换时间，别忘了它是「每个节点都插」，不是只插叶子。

**自测**（本次已运行）：`4 3`（4 次操作、3 个桶）/ `1 1 5` / `1 2 3` / `2 1 2` / `2 2 2` → **`6`**、**`3`**。查询 `[1,2]` 拿到 `{5,3}`，`5^3=6`；查询桶 2 只有 `{3}`，答案 3。`tests.cpp` 用「区间数字 2^k 全枚举」对拍，并跑到 `n = m = 5×10^4` 边界（2417 checks）。

**复杂度**：单次插入 `O(B log m)`，`B = 31`；单次查询同样量级（`O(B · log m)` 次插入 + `O(B)` 贪心）；总操作数约 `5×10^4 × 31 × 16 ≈ 2.5×10^7`，空间 `O(mB)`。

---

## 三、树上路径：幸运数字（Code03 递归版 / 迭代版）

**关键观察**：路径 `x → y` 上的数 = `root→x` 的前缀 ∪ `root→y` 的前缀 减去 `lca` 以上那段。可「前缀的线性基」不能直接相减，解法是给基元**打深度标记**：`levels[u][i]` 记录「`u` 的前缀基里第 `i` 位这个基元来自多深」，插入时**深度大的顶替深度小的**。这样对任意阈值 `L`，`u` 前缀基里所有 `level ≥ L` 的基元，张成的正好是「`u` 前缀上深度 ≥ L 的那些数」的空间——于是 `L = deep[lca]` 就切出了 `lca → u` 这一段。

**关键一步**：

```cpp
static bool insertReplace(long long curv, int curl, long long* basis, int* level) {
    for (int i = BIT; i >= 0; i--) {
        if ((curv >> i) == 1) {
            if (basis[i] == 0) { basis[i] = curv; level[i] = curl; return true; }
            if (curl > level[i]) {           // 更深的数顶掉更浅的基元
                swap(curv, basis[i]);
                swap(curl, level[i]);
            }
            curv ^= basis[i];                // 顶下来的数继续往下消
        }
    }
    return false;
}
```

`dfs` 里先把父亲的 `bases[f]`、`levels[f]` 整份复制下来，再把自己插进去；查询时：

```cpp
int lca = lca(x, y);
fill(basis, 0);
for (int i = BIT; i >= 0; i--)                                    // x 侧：直接拷
    if (levelx[i] >= deep[lca] && basisx[i] != 0) basis[i] = basisx[i];
for (int i = BIT; i >= 0; i--)                                    // y 侧：逐个插进来
    if (levely[i] >= deep[lca] && basisy[i] != 0) { 从高位往下消着插入 basis }
ans = 贪心(basis);
```

`x` 侧能直接拷贝，是因为 `bases[x]` 本身就是一份「每位一个主元」的标准基；`y` 侧必须**重新插入**，否则两份基在同一个位上会打架。

**边界与易错**：

- **递归版会爆 Java 栈**：`n = 2×10^4` 的链递归 2 万层，Java 默认栈（约 1 MB）必崩，所以课上给了 `Code03_LuckyNumber2` 的迭代 `dfs`（[Code03_LuckyNumber2.cpp:100](../cpp/class137/Code03_LuckyNumber2.cpp#L100)）。C++ 配 268 MB 栈时递归版能过，两个版本输出必须一致（`tests.cpp` 互相对拍）。
- 迭代 `dfs` 的写法：栈里存 `(u, f, e)`，`e == -1` 表示「首次进入这个点」（此时才算深度、抄父亲基、插自己），否则是「回到这个点继续下一条边」。这套写法来自 118，别自己瞎改。
- 阈值判断是 `>= deep[lca]`，**带等号**——`lca` 自己的值也要算进路径。
- `lca` 的倍增表：`power = log2(n)`，`LIMIT = 16` 够 `2^15 = 32768 ≥ 20000`；`deep[0] = 0`，`stjump[1][p] = 0` 一路指到 0，边界自然收敛。
- `BIT = 60`（点权 ≤ 2^60），`1LL << 60` 是合法正数；写成 `1L` 在 Windows 下直接错。
- 复制父亲基是 `O(B)`，每个点一次 → 预处理 `O(nB)`，别写成每点重扫整条链。

**自测**（本次已运行）：`3 2` / 点权 `1 2 3` / 边 `1-2`、`2-3` / 查询 `2 1`、`1 3` → **`3`**、**`3`**（递归版、迭代版输出完全一致）。路径 `1-2` 是 `{1,2}`，`1^2=3`；`1-2-3` 是 `{1,2,3}`，`3 = 1^2` 已被张成，最大仍是 3。`tests.cpp` 对随机小树做「路径点权 2^k 全枚举」对拍 + 递归/迭代互拍 + 2 万层深链边界（4849 checks）。

**复杂度**：预处理 `O(nB + n log n)`；单次查询 `O(log n + B^2)`（`lca` 倍增 + 两轮 `B` 位消元），`q ≤ 2×10^5`、`B = 61`，实测 `tests` 全过；空间 `O(nB)`（`bases` 约 9.8 MB + `levels` 约 4.9 MB）。

---

## 四、图的环空间：路径最大异或和（Code04 递归版 / 迭代版）

**关键观察**：允许重复经过点和边，所以「从 1 到 n 的走法」比简单路径多得多。但任意两条 1→n 走法的异或和之差，恰好是一堆**环**的异或：把两条路叠起来，重复的边消掉，剩下的每个连通块都是欧拉回路 → 分解成环。所以

> 答案 = (任意一条基准路径的异或和) ⊕ (所有环的异或和能张成的空间) 里取最大。

基准路径取 DFS 树的 `1 → n` 路径；环也只要**基本环**：DFS 时遇到已访问的 `v`，`path[u] ^ w(u,v) ^ path[v]` 就是一个环的 xor（`path` 是根到点的前缀异或）。所有基本环的基张成所有环的空间。

**关键一步**：

```cpp
static void dfs(int u, int f, long long p) {
    path[u] = p;
    visited[u] = true;
    for (int e = head[u]; e != 0; e = next[e]) {
        int v = to[e];
        if (v != f) {
            long long xr = p ^ weight[e];
            if (visited[v]) insert(xr ^ path[v]);   // 找到一个环
            else dfs(v, u, xr);                     // 继续往下建树
        }
    }
}
...
dfs(1, 0, 0);
cout << query(path[n]) << "\n";
```

**边界与易错**：

- `xor` 在 C++ 里是 `^` 的替代记号，**不能当变量名**。Java 里叫 `xor`，移植时必须改名（本仓库改成 `xr`）。
- `BIT = 60`：边权 ≤ `10^18 < 2^60`；`MAXM = 200002`，无向边要存正反两份。
- **这条 DFS 用 `v != f` 跳过父亲，因此「平行边」形成的 2-环会被漏掉**（两条 `u-v` 边不同权，`u→v→u` 是一个合法环）。P4151 数据没有重边/自环，所以没事；如果换到允许重边的题，必须改成「按边编号判父亲」。自环（`v == u`）能正常处理，因为它不等于 `f`。
- 递归版 `n = 5×10^4` 的链在 Java 必爆栈（同 03），迭代版（[Code04_MaximumXorOfPath2.cpp:113](../cpp/class137/Code04_MaximumXorOfPath2.cpp#L113)）用 `pstack[]` 额外存前缀异或，`ufs` 栈结构同 118。
- 图保证连通，所以 `visited` 不需要多重连通块处理；`dfs(1, 0, 0)` 一次到顶。
- `query(path[n])` 是「基准 ⊕ 基里的任意组合取最大」，和 136 的最大异或和贪心完全一样。

**自测**（本次已运行）：`3 3` / `1 2 1` / `2 3 2` / `1 3 3` → **`3`**（递归版、迭代版一致）。`path[3] = 1^2 = 3`；三角形环 `1^2^3 = 0`，基空，答案就是 3。`tests.cpp` 用「(点, 当前异或值) 状态全搜索」对拍 + 两版互拍 + `5×10^4` 点 `10^5` 边边界（5272 checks）。

**复杂度**：建基 `O((n + m)B)`，`B = 60`，`m ≤ 10^5` → 约 `1.2×10^7`；查询 `O(B)`；空间 `O(n + m)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 二维数组排序 | `Arrays.sort(mat, 1, n+1, cmp)` 直接排整行；C++ 用 `double* row[]` 行指针 + `sort(row+1, row+n+1, ...)`，之后统一写 `row[i][k]` |
| 比较器严格弱序 | 原 Java 比较器 `<=` 写法违反 contract；C++ 必须写严格 `<`，否则 `std::sort` UB |
| `xor` 关键字 | C++ 的 `xor`/`and`/`or`/`not` 是替代记号，原 Java 变量名 `xor` 必须改名（`xr`） |
| `int[][ ]` 与连续内存 | `new int[MAXN<<2][BIT+1]` 是 20 万个数组对象；C++ `inline static int treeBasis[..][..]` 是一整块，缓存更友好 |
| 栈深度 | Java 递归 2 万层必崩，所以题目 3、4 各给递归/迭代两版；C++ 递归配 `-Wl,--stack,268435456` |
| 指针传基 | C++ `insert(int* basis, int num)` 要指明往哪个基里插；Java 传数组引用即可 |
| 位常量 | `1L << 60` → `1LL << 60`（Windows 下 `long` 是 32 位） |
| 浮点 | 实数消元的 `fabs` + `1e-5`；Java `Math.abs`，C++ `fabs`（`#include <cmath>` 已由万能头带上） |
| 读入 | 三个 Kattio（`Code01` 用 `StreamTokenizer`）→ `cin`；属性值是整数，读进 `double` 无精度问题；边权 `10^18` 直接 `cin >> long long` |
| 类名 | `public class Code03_LuckyNumber1` → `struct Code03_LuckyNumber1`，`main` 里 `using T = ...`；提交时改 `Main` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译（本次重跑）：`g++ -std=c++17 -O2 -Wall`，六个源文件全部 exit=0，无 error、无 warning；`tests.cpp` 加 `-Wl,--stack,268435456` 编译 exit=0，无 warning。
- 手写样例实跑：

```
=== Code01_BuyEquipment ===
输入：3 3 / 1 2 3 / 3 4 5 / 2 6 4 / 8 9 10
输出：3 27

=== Code02_BucketMaximumXor ===
输入：4 3 / 1 1 5 / 1 2 3 / 2 1 2 / 2 2 2
输出：
6
3

=== Code03_LuckyNumber1 / Code03_LuckyNumber2 ===
输入：3 2 / 1 2 3 / 1 2 / 2 3 / 2 1 / 1 3
输出（两版一致）：
3
3

=== Code04_MaximumXorOfPath1 / Code04_MaximumXorOfPath2 ===
输入：3 3 / 1 2 1 / 2 3 2 / 1 3 3
输出（两版一致）：3
```

- `tests.exe` 全量输出（原文）：

```
class137 tests start
  [1/4] Code01 装备购买 ok (805 checks)
  [2/4] Code02 P哥的桶 ok (2417 checks)
  [3/4] Code03 幸运数字 ok (4849 checks)
  [4/4] Code04 路径最大异或和 ok (5272 checks)
all pass (5272 checks)
```

  `tests.cpp` 覆盖：装备购买「子集全枚举 + 独立秩判定」对拍；P哥的桶「区间数字 2^k 全枚举」对拍 + `5×10^4` 桶边界；幸运数字「路径点权全枚举」对拍 + 递归/迭代互拍 + 2 万层深链；路径最大异或和「(点, 异或值) 状态全搜索」对拍 + 两版互拍 + `5×10^4` 点 `10^5` 边边界。
- 待核实：
  1. 手边无网络，四道题（P3265 / P4839 / P3292 / P4151）的 OJ 官方样例未逐一对跑，正确性以 `tests.cpp` 的暴力对拍为准；提交前最好再贴一遍官方样例。
  2. `Code04` 的 DFS 用 `v != f` 判父，**平行边形成的 2-环会漏**（P4151 无重边，不影响）；若推广到有重边的题需按边编号判父——属原题假设，cpp 未改动。
  3. `Code01` 的 `1e-5` 容差是经验值，极端数据（属性值 1000、消元产生接近 0 的主元）下的稳定性取决于测试数据；本地对拍用的是小数据 + 独立秩实现。
  4. `Code03` 的 `LIMIT = 16`：`power = log2(20000) = 14`（`2^13 = 8192 ≤ 10000 < 16384`），倍增表用到下标 14，`LIMIT = 16` 有余量，安全。

</details>
