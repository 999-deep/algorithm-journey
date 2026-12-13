# 120【扩展】树上问题专题3-树的重心

> 视频：[算法讲解120（B站 · 左程云）](https://www.bilibili.com/video/BV1Pf421m7Ts)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树上差分、LCA、Morris 遍历，A 组国赛偏难部分

**本集解决什么**：树的重心有两条等价判据——「以它为根时最大子树最小」和「删掉它之后每块都不超过 n/2」。本集先用第一种求定点重心，再用第二种一次收全所有重心；然后把「节点数」换成「牛的总数」得到**加权重心**，用它解 P2986；最后反过来玩：重心不唯一时，用一次删边加边把它变成唯一（CF 1406C）。四道题全部 `O(n)`，真正的收获是记住重心那几条性质。

**先学什么**：PPT 第 1 页原话是「讲解059 - 链式前向星建图；讲解078、讲解079 - 树型dp，系统学习动态规划看讲解066~讲解088；讲解118 - 专题1：树上倍增和LCA-上，树上倍增和tarjan解决LCA问题，递归函数改成迭代函数的技巧」。对应 [059 链式前向星](../notes/class059.html)、[078 树型dp-上](../notes/class078.html)、[079 树型dp-下](../notes/class079.html)、[118 树上倍增和LCA-上](../notes/class118.html)。本集是「树上问题专题」第 3 讲，前一讲 [119 倍增和LCA-下](../notes/class119.html)，后一讲 [121 树的直径](../notes/class121.html)。

## 题目目录

- [平衡行为（POJ 1655）](#p1)
- [教父（POJ 3107）](#p2)
- [牛群聚集（洛谷 P2986）](#p3)
- [删增边使其重心唯一（CF 1406C）](#p4)

**文件索引**

| 文件 | 原题 | 说明 |
| --- | --- | --- |
| [Code01_BalancingAct.cpp](../cpp/class120/Code01_BalancingAct.cpp) | [POJ 1655](http://poj.org/problem?id=1655) | 第一种求法，多组数据，`MAXN = 20001` |
| [Code02_Godfather.cpp](../cpp/class120/Code02_Godfather.cpp) | [POJ 3107](http://poj.org/problem?id=3107) | 第二种求法，输出全部重心，`MAXN = 50001` |
| [Code03_GreatCowGathering1.cpp](../cpp/class120/Code03_GreatCowGathering1.cpp) | [P2986](https://www.luogu.com.cn/problem/P2986) | 加权重心，递归版；Java 会爆栈，C++ 能过 |
| [Code03_GreatCowGathering2.cpp](../cpp/class120/Code03_GreatCowGathering2.cpp) | [P2986](https://www.luogu.com.cn/problem/P2986) | 同一题的**迭代版**，`ufe[MAXN][3]` 手写栈 |
| [Code04_LinkCutCentroids.cpp](../cpp/class120/Code04_LinkCutCentroids.cpp) | [CF 1406C](https://codeforces.com/problemset/problem/1406/C) | 删一条边 + 加一条边让重心唯一 |
| [tests.cpp](../cpp/class120/tests.cpp) | — | `#define NO_MAIN` 后 include 全部，4 组、共 4050 次检查 |

提交时把 `struct` 名改成 `Main` 即可，`MAXN` 这些静态常量本来就是仿 Java 写的。

---

## 一、Code01：平衡行为（POJ 1655）

**题目**：t 组数据，每组一棵 n 点的树，求重心（以它为根时最大子树节点数最少），输出重心编号和它的最大子树大小；多重心取编号最小的。`n ≤ 20000`。

**关键观察**：以 1 为根做一次后序 dfs 就能同时拿到 `size[u]` 和「u 作整棵树根时的最大子树」——**子树侧**取 `max(size[v])`，**父亲侧**整整一块是 `n - size[u]`。两者取 max 就是 `maxsub`，全局最小就是重心。

**关键一步**：

```cpp
int maxsub = 0;
for (int e = head[u], v; e != 0; e = next[e]) {
    v = to[e];
    if (v != f) { dfs(v, u); size[u] += size[v]; maxsub = max(maxsub, size[v]); }
}
maxsub = max(maxsub, n - size[u]);          // 父亲那一侧
if (maxsub < best || (maxsub == best && u < center)) { best = maxsub; center = u; }
```

**边界与易错**：

1. **tie-break 必须显式比较编号**。dfs 是从 1 号点出发按邻接表顺序走的，先被访问到的不一定编号更小（链 `1-2-…-n` 里重心是 `n/2` 和 `n/2+1`，先访问的是小的；但换成别的边序就不一定了）。少了 `u < center` 这半句，多重心时会输出 dfs 后到的那个。
2. `build()` 要把 `center` 显式清零。Java 静态字段靠默认值 0，C++ 多组数据复用同一块静态区，不清就是上一组的残留（不过 `best = INT_MAX` 保证第一个点必然覆盖，所以这只是一个防御性写法）。
3. n = 1 没有边，`dfs(1, 0)` 里 `maxsub = max(0, 1-1) = 0`，输出 `1 0`。
4. 数组按 1-based 清：`fill(head + 1, head + n + 1, 0)`，对应 Java 的 `Arrays.fill(head, 1, n+1, 0)`。

**自测**：输入 `2 / 1 / 2 / 1 2` 的第一组是 n=1，第二组是 2 个点，应输出 `1 0` 和 `1 1`（本次已运行）。能抓到「`n - size[u]` 那项忘了加」（两点树会输出 `1 1` 和 `2 0` 之类明显错位）和「多组数据没清 head」。

**复杂度**：每组一次 dfs，`O(n)` 时间、`O(n)` 空间。

---

## 二、Code02：教父（POJ 3107）

**题目**：一棵 n 点的树，按升序输出**所有**重心。`n ≤ 50000`。

**关键观察**：换判据——u 是重心 ⟺ `maxsub[u] ≤ n/2`。这条判据和「最大子树最小」完全等价：若某个点删掉后有一块 > n/2，那么往那块里走一步，新的最大块一定严格变小，所以最小者必然每块都 ≤ n/2；反之若所有块都 ≤ n/2，它就已经是最小了。

**关键一步**：dfs 时把 `maxsub` 存成数组，最后扫一遍收答案。

```cpp
maxsub[u] = max(maxsub[u], n - size[u]);
...
for (int i = 1; i <= n; i++) if (maxsub[i] <= n / 2) centers[m++] = i;
```

**边界与易错**：

1. **重心最多两个**，所以 `centers[2]` 就够；两个重心必然相邻，且此时 n 为偶数、那条边两边各 n/2。测试里 `check(got.size() <= 2)` 就是这个性质。
2. 输出格式按重心个数分支：1 个打一个数，2 个打一行两个数，中间一个空格。POJ 是严格比对。
3. 用 `n / 2` 而不是 `n / 2.0`：整数除法本身就是 `floor(n/2)`，判据要的正是它。
4. 和 Code01 一样别忘 `fill(head + 1, head + n + 1, 0)`。

**自测**：`6 / 1 2 / 2 3 / 2 4 / 4 5 / 4 6` 应输出 `2 4`（本次已运行）：删 2 或 4 都得到 3 和 1+1+... 的最大块 3 = 6/2。能抓到「只收一个重心」（漏 `<=` 的等号会把双重心变单重心）和「升序」问题。

**复杂度**：一次 dfs + 一次扫描，`O(n)`。

---

## 三、Code03：牛群聚集（P2986）

**题目**：n 个农场编号 1~n，`cow[i]` 是 i 号农场的牛数，n-1 条带权边成树；把所有牛赶到同一个点，走过总距离最小。返回最小值。`n ≤ 10⁵`。

**关键观察**：边权都 ≥ 0 时，**所有节点（带牛数加权）走向重心，总距离最小**。证明只需一行：从 u 走到邻居 v（那条边权 w），总距离变化 `= (S - 2·size[v]) · w`，其中 S 是牛总数、`size[v]` 是 v 那一侧的牛数。只要 v 那侧不超过一半，变化就 ≥ 0；重心正是「每侧都 ≤ S/2」的点，所以停在那儿就是最优。

因此本集把 Code01 的模板改两处：`size` 统计**牛的总数**、判据用 `cowSum` 代替 `n`。

**关键一步**：先求加权重心，再从重心出发求距离，最后按牛数加权求和。

```cpp
size[u] = cow[u];                       // 不是 1
...
maxsub = max(maxsub, cowSum - size[u]); // 不是 n - size[u]
...
path[center] = 0; setPath(center, 0);
long long ans = 0;
for (int i = 1; i <= n; i++) ans += (long long) cow[i] * path[i];
```

**边界与易错**：

1. **`size[u] = 1` 写成节点数就全错**。这题是点权图，重心按牛数定义；节点数重心会让大农场那侧越界。
2. `(long long) cow[i] * path[i]`：路径长可到 `10⁵ × 10⁵ = 10¹⁰`，乘上牛数远超 int。Java 里 `long` 是 64 位，C++（Windows/mingw）的 `long` 是 **32 位**，必须 `long long`。
3. `best` 初值 `INT_MAX`，`build()` 每次重置；`cowSum` 也要清零（`compute()` 里累加）。
4. **递归版会爆栈**。n = 10⁵ 的链在 Java 上直接 StackOverflowError（原注释写明「C++ 这么写能通过，Java 会爆栈」）；在 Windows 上 g++ 默认 8MB 栈大约 7 万层就要出事，所以同一个题给了迭代版。
5. 最优解**可能不止一个点**：若某条边的两侧牛数正好各占一半，跨过去增益为 0，cost 不变。程序返回 dfs 里先找到的那个重心，值仍然最优。

**迭代版怎么改**：`findCenter` 里先把「往下递归」和「回来后统计」拆成两段（原注释专门解释了为什么拆：为了改迭代方便），然后用手写栈 `ufe[stackSize][3] = {u, f, e}`：

```cpp
push(root, 0, -1);
while (stackSize > 0) {
    pop();                                  // 取 u, f, e
    if (e == -1) { size[u] = cow[u]; e = head[u]; }   // 第一次来
    else e = next[e];                                 // 回退一格
    if (e != 0) { push(u, f, e); if (to[e] != f) push(to[e], u, -1); }
    else { /* 没有后续边了：做后序统计 */ }
}
```

`e == -1` 当「第一次进入」的哨兵是讲解 118 的标准写法，任何一个用「结点 + 父 + 边游标」三元组入栈的 dfs 都可以这样搬。

**自测**：

```
5
1
1
0
0
2
1 2 3
2 3 4
2 4 1
4 5 2
```

正解是 `9`（本次已运行，递归版与迭代版一致）：手工枚举 5 个汇聚点，最小在 2 号（3 + 6 = 9）或 4 号（4 + 1 + 4 = 9），二者并列——正好是第 5 条说的「增益为 0 的并列」。能抓到「用节点数当 size」（会算成 15）和「ans 用 int」（大权值溢出）。

**复杂度**：两次 dfs，`O(n)` 时间、`O(n)` 空间；迭代版多一个 `3n` 的手写栈。

---

## 四、Code04：删增边使其重心唯一（CF 1406C）

**题目**：t 组，每组一棵树；先删一条边、再加一条边（结果必须还是树），使重心唯一，输出这两条边（先删的、后加的）。

**关键观察**：**重心唯一时**，删掉任意一条与重心相连的边再加回去，重心仍是它——因为形变前后完全一样。**有两个重心时**，它们相邻；把「另一个重心那一侧」的某个叶子摘下来，挂到 `centers[0]` 上，那一侧就少了一个点，两边从 `n/2 : n/2` 变成 `n/2+1 : n/2-1`，重心只剩 `centers[0]`。

**关键一步**：

```cpp
if (centerCnt() == 1) {
    printf("%d %d\n", centers[0], to[head[centers[0]]]);   // 删一条连重心的边
    printf("%d %d\n", centers[0], to[head[centers[0]]]);   // 原样加回来
} else {
    find(centers[1], centers[0]);                          // 在 centers[1] 那侧找叶子
    printf("%d %d\n", leafFather, leaf);                   // 删 (leafFather, leaf)
    printf("%d %d\n", centers[0], leaf);                   // 把 leaf 挂到 centers[0]
}
```

`find` 就是「沿着第一个非父亲的邻居一路走到底」，走到叶子就记下它和它的父亲：

```cpp
static void find(int u, int f) {
    for (int e = head[u]; e != 0; e = next[e]) {
        if (to[e] != f) { find(to[e], u); return; }   // 有路就往下，回来直接 return
    }
    leaf = u; leafFather = f;                          // 走不动了，u 是叶子
}
```

**边界与易错**：

1. `find` 的入口是 `find(centers[1], centers[0])`，把 `centers[0]` 当父亲挡住，否则立刻又走回另一个重心，摘下来的「叶子」就不是叶子了——这一步是本题最容易写错的地方。
2. **单重心也必须输出两行**（删什么就加什么），题目要求「必须做一次删+加」。只输出空或只输出一行会 WA，原注释里那句「否则无法通过已经实测」说的就是这个。
3. `to[head[centers[0]]]` 用的是邻接头指针，取到的就是「某一条与重心相连的边」的另一端，不用管具体是谁；前提是 n ≥ 2。
4. n = 2 时本题无解（删掉唯一的边再加回去还是双重心），原题数据不含这种规模，测试从 n = 3 起。
5. `centerCnt()` 复用 Code02 的判据 `maxsub[i] <= n/2`，扫一遍即可，`centers` 开 2 个就够。

**自测**：输入 `2` 组：

```
4 / 1 2 / 2 3 / 3 4      →  3 4 / 2 4
3 / 1 2 / 1 3            →  1 3 / 1 3
```

第一组是链，双重心 2、3，摘掉 4 挂到 2 → 新树 `4-2,2-1,2-3`，重心只剩 2；第二组是三星形，单重心 1，删一条连 1 的边再加回来（head[1] 指向最后插入的 `1-3`）。本次已运行，输出与 `tests.cpp` 的 `verifyLinkCut`（删边存在、加边不重复、连通性、重心数 == 1）独立校验一致。

**复杂度**：dfs 一次 + 扫一遍 + 找叶子 `O(n)`，`O(n)` 空间。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `(long)` → `long long` | Code03 的 `ans` 是「牛数 × 距离」，Windows 上 `long` 32 位会溢出 |
| `Arrays.fill(head, 1, n+1, 0)` | C++ 写 `fill(head + 1, head + n + 1, 0)` |
| 静态字段 | 收进 `struct`，用 `inline static`（C++17）；`MAXN` 写成 `static const int`，`tests.cpp` 才能重复 include |
| 递归爆栈 | Code03 v1 在 Java 上过不了 10⁵ 链；C++ 默认 8MB 栈约 7 万层，要么用 v2 迭代版，要么 `-Wl,--stack,268435456` |
| `Integer.MAX_VALUE` → `INT_MAX` | `best` 初值 |
| 类名 | `public class X` → `struct X`，提交时再改成 `Main` |
| 输入 | `StreamTokenizer` + `in.nval` → `scanf`（POJ 的题输入格式固定，scanf 够用） |
| `Math.max` | → `max`（`using namespace std` 之后） |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：5 个实现文件 + `tests.cpp`，全部 `g++ -std=c++17 -O2 -Wall`，**0 error、0 warning**。
- demo 本次实跑：
  - POJ 1655 两组数据（n=1；n=2）→ `1 0` / `1 1`；
  - POJ 3107 `6` 点样例 → `2 4`；
  - P2986 → 递归版 `9`、迭代版 `9`（与手工枚举 5 个汇聚点的最小值一致；2 号、4 号并列最优）；
  - CF 1406C 两组（4 点链 / 3 点星）→ `3 4 / 2 4` 和 `1 3 / 1 3`。
- `tests.cpp` 本次实跑输出 `all pass`，`total checks: 4050`，0.26 秒（未加 `--stack` 参数，链长上限 60000 在 8MB 栈下没出事）：
  - [Code01] 400 棵 n ≤ 12 随机树（随机重标号，避免结构偏好）与暴力枚举重心对拍 + n=1 + n=20000 链（重心 10000）/ 星形（重心 1）；
  - [Code02] 400 棵小树比对**重心集合**（不是单点）+ n=50000 链（25000 25001）/ 星形（只有 1，`maxsub[1] = 1`、`maxsub[叶子] = n-1`）；
  - [Code03] 300 棵小树（点权 0~5、边权 1~10）与 `bruteGather`（每个点当汇聚点 O(n²)）对拍，递归版和迭代版**各自**都查；n=1；3000 点两版互查；n=100000 链用闭式解 `Σ|i - n/2|`；n=60000 链两版互查；
  - [Code04] 300 棵 n=3~11 随机树 + 星形/3 点链/完全二叉树/n=100000 随机树/60000 链/100000 星形，全部经 `verifyLinkCut` 校验「删边存在、加边不重复、调整后连通且仍是 n-1 条边、重心数恰为 1」。
- 待核实：P2986 这组 demo 是我按题意手工枚举核对的最小值，不是抄的官方样例；POJ 3107 / CF 1406C 的 demo 同样是手工核算，未联网比对原题样例。
- 是否需要改 `cpp/`：**不需要**，6 个目标全部零告警、4050 项检查全过，未发现实现问题。

</details>
