# 079【必备】树型dp-下

> 视频：[算法讲解079（B站 · 左程云）](https://www.bilibili.com/video/BV1ae411f7AC)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 区间 DP、树形 DP、状压 DP、数位 DP、DP 优化枚举，是蓝桥 A 组国赛的门槛，机试很少考这么深

**本集解决什么**：上一集（[078 树型dp-上](../notes/class078.html)）练的是「子树合并」这个套路——自底向上把孩子的信息合成自己的。本集前两题继续这条线（一题只用 `size`，一题要带一个 `Info` 返回值和「最长 + 次长」），后三题换了一把新刀：**dfn 序**。把树按先序遍历拍成一维数组之后，子树变成连续区间，于是「删掉一棵子树后全局最大值」「删两条边分成三块」「在树上选一片连通的点」全都能翻译成数组上的区间/背包问题。

**先学什么**：PPT 第 1 页原话是「前置知识: 讲解059 - 链式前向星建图；讲解073 - 01背包，本节课题目5需要；讲解078 - 树型dp-上」，还说本集是「见识更多树型dp问题（题目1、2）+ 树上 dfn 序和相关题目（题目3、4、5）」，并且「题目5，树上 01 背包，推荐掌握最优解」。所以 [059 建图、链式前向星、拓扑排序](../notes/class059.html)、[073 背包dp-01背包、有依赖的背包](../notes/class073.html) 和 [078 树型dp-上](../notes/class078.html) 是前置。

## 题目目录

- [到达首都的最少油耗（LeetCode 2477）](#p1)
- [相邻字符不同的最长路径（LeetCode 2246）](#p2)
- [移除子树后的二叉树高度（LeetCode 2458）](#p3)
- [从树中删除边的最小分数（LeetCode 2538）](#p4)
- [选课（洛谷 P2014）· 普通解](#p5)
- [选课（洛谷 P2014）· 最优解](#p6)

**文件**：六道题各一个实现文件（第 5 题两版），另有对拍文件 [tests.cpp](../cpp/class079/tests.cpp)：

| 题目 | 文件 |
| --- | --- |
| 最少油耗 | [Code01_MinimumFuelCost.cpp](../cpp/class079/Code01_MinimumFuelCost.cpp) |
| 相邻字符不同最长路径 | [Code02_LongestPathWithDifferentAdjacent.cpp](../cpp/class079/Code02_LongestPathWithDifferentAdjacent.cpp) |
| 移除子树高度 | [Code03_HeightRemovalQueries.cpp](../cpp/class079/Code03_HeightRemovalQueries.cpp) |
| 删边最小分数 | [Code04_MinimumScoreAfterRemovals.cpp](../cpp/class079/Code04_MinimumScoreAfterRemovals.cpp) |
| 选课（普通解） | [Code05_CourseSelection1.cpp](../cpp/class079/Code05_CourseSelection1.cpp) |
| 选课（最优解） | [Code05_CourseSelection2.cpp](../cpp/class079/Code05_CourseSelection2.cpp) |

**编译**（在 `cpp/class079` 目录下；本集递归按树高走，链状树能到 1e5 层，一律加上大栈参数）：

```bat
$env:TMP="C:\Users\16581\Desktop\deeoseek\toolchain\tmp"
..\..\..\toolchain\w64devkit\bin\g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code03_HeightRemovalQueries.cpp -o Code03_HeightRemovalQueries.exe
```

---

## dfn 序这把刀

对树做一次先序遍历（进节点时分配序号），记：

- `dfn[u]`：`u` 是第几个被访问的节点（从 1 开始）；
- `size[u]`：`u` 这棵子树的节点数。

那么 **`u` 的子树在 dfn 序上就是连续区间 `[dfn[u], dfn[u] + size[u] - 1]`**。本集后三题全靠这一条：

| 题目 | dfn 序拿来做什么 |
| --- | --- |
| 3 | 删掉子树 = 挖掉一段，答案 = 剩余部分的最大深度 = `max(前缀最大, 后缀最大)` |
| 4 | 每条边用它 dfn 较大的端点代表，判「一条边在不在另一条边的子树里」就是判区间包含 |
| 5 | 按 dfn 倒序做 01 背包，`dp[i][j]` 里的 `i` 就是 dfn 位置，子树连续让「跳过整棵子树」变成一次跳 `size[i]` 步 |

**最容易混的一点**：`dfn` 序号和节点原始编号是两套编号。题目查询给你的、`nums[]` 里存的是原始编号，查表前要先 `dfn[原编号]` 翻译过去。第 3、4 题都踩在这上面。

---

## 一、Code01：到达首都的最少油耗

**关键观察**：每个城市有一个代表、一辆车（`seats` 个座位），车可以拼。焦点放在**每一条边**上：边 `u → 父(u)` 上有多少个代表必须经过？正好是 `u` 子树里的人数 `size[u]`。这些人要过这条边，需要的车次数就是 `ceil(size[u] / seats)`，每辆车过这条边烧 1 升油。所以这条边的油耗是 `ceil(size[u] / seats)`，和车里坐了几个人无关——只要还有代表没运完，就得多开一辆车。

于是自底向上两件事：`size[u] = 1 + Σ size[v]`；`cost[u] = Σ (cost[v] + ceil(size[v] / seats))`。根的 `cost[0]` 就是答案。

**关键一步**：

```cpp
size[u] = 1;
for (int v : graph[u]) {
    if (v != p) {
        f(graph, seats, v, u, size, cost);
        size[u] += size[v];
        cost[u] += cost[v];
        // a/b 向上取整写成 (a + b - 1) / b
        cost[u] += (size[v] + seats - 1) / seats;
    }
}
```

**边界与易错**：

- `cost` 必须是 `long long`：`n` 个代表 × 每条边 1 升，最坏到 `1e5 × 1e5` 量级，`int` 直接溢出。
- 向上取整别写成 `size[v] / seats`：`seats = 5`、`size[v] = 1` 时前者是 1、后者是 0，差的就是那辆必须开的车。
- 树是无向图，递归时要传父节点 `p` 防止走回头路，否则无限递归。
- 递归深度等于树高，链状树 `n = 1e5` 会爆 Windows 默认的 1MB 栈，编译时要加 `-Wl,--stack,268435456`。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `4` / `0 1` `0 2` `0 3` / `5` | 3 | 三辆车各接一个孩子，三座城市各 1 升 |
| `3` / `0 1` `1 2` / `1` | 3 | `2→1` 只有代表 2，1 辆烧 1 升；`1→0` 要过代表 1、2 两个人，只有 1 个座位得开 2 辆，烧 2 升，合计 3 |

**复杂度**：时间 `O(n)`，空间 `O(n)`。

---

## 二、Code02：相邻字符不同的最长路径

**关键观察**：路径的最高点（LCA）设为 `u`，那么这条路径要么只往下走一条链，要么从 `u` 的两个不同孩子各走一条链、在 `u` 处拐弯。两种情况都需要知道「每个孩子在**满足相邻字符不同**的前提下，往下最多能延伸多长」——这是孩子能提供的信息，`u` 汇总之后才知道答案。

所以返回值要同时带两样东西：

- `maxPathFromHead`：**必须从 `u` 出发**往下走，最长能走多少个节点；
- `maxPath`：`u` 这棵子树里、任意路径的最长长度。

汇总时，只有当 `s[u] != s[v]` 时孩子 `v` 的 `maxPathFromHead` 才有资格接到 `u` 下面，于是维护「最长 `max1`」和「次长 `max2`」两条链：`maxPathFromHead = max1 + 1`，拐弯路径是 `max1 + max2 + 1`。

**关键一步**：

```cpp
if (graph[u].empty()) return Info(1, 1);        // 叶子：一个节点
int max1 = 0, max2 = 0, maxPath = 1;
for (int v : graph[u]) {
    Info nextInfo = f(s, graph, v);
    maxPath = max(maxPath, nextInfo.maxPath);
    if (s[u] != s[v]) {                         // 只有字符不同才能接上
        if (nextInfo.maxPathFromHead > max1) { max2 = max1; max1 = nextInfo.maxPathFromHead; }
        else if (nextInfo.maxPathFromHead > max2) { max2 = nextInfo.maxPathFromHead; }
    }
}
int maxPathFromHead = max1 + 1;
maxPath = max(maxPath, max1 + max2 + 1);
return Info(maxPathFromHead, maxPath);
```

**边界与易错**：

- `max1`、`max2` 初值都是 0，别初始化成 `INT_MIN`：叶子或所有孩子都不合法时，「从自己出发只有自己一个节点」，长度是 1。
- `maxPath` 要先收所有孩子的 `nextInfo.maxPath`（路径可能完全落在某个孩子子树里，根本不经过 `u`），再和自己拐弯的 `max1 + max2 + 1` 取大。漏掉前半句，遇到「答案在深处」的树就错。
- 判断用字符 `s[u] != s[v]`，不是节点编号；`s` 传的是 `char` 数组/字符串，注意下标类型。
- 相邻字符可以相同（题意只要求路径上相邻不同），别顺手去重。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `6` / `-1 0 0 1 1 2` / `abacbe` | 3 | `a-b-c` 这条链 |

**复杂度**：时间 `O(n)`，空间 `O(n)`（递归栈）。

---

## 三、Code03：移除子树后的二叉树高度

**关键观察**：每次查询要删掉以某个节点为根的整棵子树，剩下的树的高度 = 所有「没被删的节点」深度最大值。暴力每次重算 `O(nm)`，但借助 dfn 序可以一次预处理、`O(1)` 回答。

先序遍历二叉树：节点 `u` 拿到 `dfn[u]`，记录 `deep[dfn[u]]`（根到它的边数）、`size[dfn[u]]`。删掉 `u` 的子树，等于在 dfn 序上挖掉区间 `[L, R] = [dfn[u], dfn[u] + size[u] - 1]`，剩下的深度最大值就是：

```
max( maxl[L - 1], maxr[R + 1] )
```

其中 `maxl[i]` 是前缀最大深度、`maxr[i]` 是后缀最大深度。

**关键一步**：

```cpp
// 建 dfn：进节点分配序号，回来时累加子树大小
int i = ++dfnCnt;
dfn[x->val] = i;
deep[i] = k;          // k = 根到 x 经过的边数
size[i] = 1;
if (x->left)  { f(x->left,  k + 1); size[i] += size[dfn[x->left->val]]; }
if (x->right) { f(x->right, k + 1); size[i] += size[dfn[x->right->val]]; }

// 前后缀最值 + O(1) 回答
for (int i = 1; i <= dfnCnt; i++)  maxl[i] = max(maxl[i - 1], deep[i]);
maxr[dfnCnt + 1] = 0;
for (int i = dfnCnt; i >= 1; i--)  maxr[i] = max(maxr[i + 1], deep[i]);
int L = dfn[queries[i]], R = L + size[L] - 1;
ans = max(maxl[L - 1], maxr[R + 1]);
```

**边界与易错**：

- **高度按边数算**，根深度是 0，不是 1。叶子深度 0。
- `maxr[dfnCnt + 1] = 0`：后缀表的哨兵，删的是最深的那棵子树、右边空了，就靠这个 0 兜住。
- 删根时 `L = 1, R = n`，两边都是空区间，返回 0（空树高度）。
- `MAXN = 100010` 的静态数组 + 递归 `f`：链状二叉树深 1e5，必须加 `-Wl,--stack,268435456`。
- 查询给的是**节点值**，进表前必须 `dfn[val]`；直接拿 `val` 当初值会全错。
- 输入约定：本文件的 `main` 按 val 升序读 `n` 行 `val left right`，并把**第一行当根**，所以测试数据要把根摆在 val = 1。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| 树 `1(2,3)`、`2(4,5)`，查询 `2 3 4` | `1 2 2` | 删 2 → 只剩 `1-3` 高 1；删 3 → `1-2-4` 高 2；删 4 → 高 2 |
| 链 `1-2-3`，查询 `2 3` | `1 1` | 删中间/删尾巴，剩下的都只剩一条边 |

**复杂度**：预处理 `O(n)`，每次查询 `O(1)`，总 `O(n + m)`。

---

## 四、Code04：从树中删除边的最小分数

**关键观察**：删两条边会把树分成三块，分数 = 三块异或值的 `max - min`，要枚举所有删法。直接做要判断三块的连通性，用 dfn 序就省事了：

- 每条边 `(父, 子)` 用**子**代表，而子在 dfn 序里更大的那个端点就是子，所以 `a = max(dfn[x], dfn[y])` 就是这条边对应的子节点；
- 三块异或和用「dfn 区间异或」求：`xor[i]` 记以 dfn 位置 `i` 为根的子树异或和（进节点时赋 `nums`，回溯时异或上孩子的）。

两条子节点 `pre`、`pos`（`pre` 是 dfn 较小的那个）只有两种关系：

- **`pos < pre + size[pre]`**：`pos` 落在 `pre` 的子树里。此时里层是 `xor[pos]`，中间层是 `xor[pre] ^ xor[pos]`，外层是 `xor[1] ^ xor[pre]`；
- **否则**：两棵子树不相交。三块就是 `xor[pre]`、`xor[pos]`、`xor[1] ^ xor[pre] ^ xor[pos]`。

枚举两条边 `O(m^2)`，`m = n - 1`。

**关键一步**：

```cpp
a = max(dfn[edges[i][0]], dfn[edges[i][1]]);
for (int j = i + 1, b, pre, pos, sum1, sum2, sum3; j < m; j++) {
    b = max(dfn[edges[j][0]], dfn[edges[j][1]]);
    if (a < b) { pre = a; pos = b; } else { pre = b; pos = a; }
    sum1 = xr[pos];
    if (pos < pre + size[pre]) {            // 一条边在另一条的子树里
        sum2 = xr[pre] ^ xr[pos];
        sum3 = xr[1] ^ xr[pre];             // xr[1] 是整棵树的异或和
    } else {
        sum2 = xr[pre];
        sum3 = xr[1] ^ sum1 ^ sum2;
    }
    ans = min(ans, max(max(sum1, sum2), sum3) - min(min(sum1, sum2), sum3));
}
```

**边界与易错**：

- 包含判断是 `pos < pre + size[pre]`（左闭右开），写成 `<=` 就把「`pos` 是 `pre` 的兄弟」也误判成包含。
- 两条边不能是同一条，所以内层 `j` 从 `i + 1` 开始；`i`、`j` 枚举的是边下标，不是节点。
- `xor` 在 C++ 里是 `^` 的替代拼写（宏），**不能当变量名**，cpp 版统一改名 `xr`，语义不变。这是把 Java 代码翻译过来时最容易卡的一处编译错误。
- `size[]` 的下标是 dfn 序号（`size[dfn[u]]`），不是原始编号。
- 根固定为 0，`dfn[0] = 1`，所以 `xr[1]` 就是全树异或；`dfn` 初值 0、用 `dfn[v] == 0` 判断未访问。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `nums = 1 5 5 4 11`，边 `0-1` `1-2` `1-3` `3-4` | 9 | LeetCode 官方例子 |

**复杂度**：时间 `O(n^2)`（枚举两条边），空间 `O(n)`。

---

## 五、Code05：选课（普通解）

**关键观察**：每门课最多一个直接先修课，所以这是一片森林。加一个**假想节点 0** 当所有「没有先修课」的课的父亲，森林就变成一棵树，问题变成：在 `0` 的子树里选 `m + 1` 个节点（含 `0`），选出来的点必须**连成一片**（选了孩子就必须选父亲），学分最大。

普通解直接按「子树 + 前几个孩子」展开：`dp(i, j, k)` = 在 `i` 的子树里、只看 `i` 的前 `j` 个孩子、一共选 `k` 个节点（且一定包含 `i`）的最大累加和。转移枚举分给第 `j` 个孩子 `s` 个节点：

- 不选第 `j` 个孩子：`f(i, j - 1, k)`；
- 选：`f(i, j - 1, k - s) + f(v, v的孩子数, s)`，`s` 从 1 到 `k - 1`。

**关键一步**：

```cpp
if (k == 0) return 0;
if (j == 0 || k == 1) return nums[i];       // 只选自己
if (dp[i][j][k] != -1) return dp[i][j][k];
int ans = f(i, j - 1, k);                   // 不选第 j 棵子树
int v = graph[i][j - 1];
for (int s = 1; s < k; s++) {
    ans = max(ans, f(i, j - 1, k - s) + f(v, (int)graph[v].size(), s));
}
dp[i][j][k] = ans;
```

**边界与易错**：

- `k == 0` 返回 0；`j == 0 || k == 1` 返回 `nums[i]`（只能选 `i` 自己，没有别的选择）。
- `dp` 三维：`dp[i]` 的大小是 `孩子数 + 1`，`m` 维是「选课数 + 1」（因为假想节点也算一个），主函数里 `m = 输入 + 1`。
- `pre` 为 0 的课要挂到 0 号节点下，`0` 号节点的 `nums[0]` 是 0，不影响答案。
- 每次多组输入都要重建 `dp`（`assign` + 清 `graph`），否则上一组的残留会污染。
- 复杂度是 `O(n * m^2)`，`n, m` 上千就危险——这正是第 6 题存在的理由。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| P2014 样例 `7 4` + `2 2 / 0 1 / 0 4 / 2 1 / 7 1 / 7 6 / 2 2` | 13 | 官方样例 |

**复杂度**：时间 `O(n * m^2)`，空间 `O(n * m)`。

---

## 六、Code05：选课（最优解 · 树上 01 背包）

**关键观察**：普通解的 `m^2` 来自「枚举分给孩子几个」。dfn 序能把它压成 `O(n * m)`——**因为子树在 dfn 序上是连续的，`i` 这个位置只有两种命运：跳过整棵子树，或者选它并继续看下一个位置。**

先把每个节点按 dfn 序编号：`val[dfn[u]] = nums[u]`、`size[dfn[u]]` = 子树大小。然后 `dp[i][j]` 的定义要读三遍：

> `dp[i][j]`：在 dfn 位置 `i .. n+1` 这段上，选 `j` 个节点，并且选出来的结构在「假设这整段的上方还挂着一个总头节点」的前提下是**有效结构**（连成一片、没有断开）时的最大累加和。

转移：

- **跳过 `i` 这棵子树**：`dp[i + size[i]][j]`；
- **选 `i`**：`val[i] + dp[i + 1][j - 1]`，因为选了 `i` 之后，`i` 的子树自然可以接着选（`i+1` 就是它的第一个孩子）。

最后答案是 `nums[0] + dp[2][m]`：假想根 `0` 的 dfn 是 1，它一定被选，剩下的在 `2..n+1` 里选 `m` 个。

**关键一步**：

```cpp
for (int i = n + 1; i >= 2; i--)
    for (int j = 1; j <= m; j++)
        dp[i][j] = max(dp[i + size[i]][j], val[i] + dp[i + 1][j - 1]);
return nums[0] + dp[2][m];
```

**边界与易错**：

- `dp` 的下标会冲到 `i + size[i] > n + 1`，所以要多开两行并把 `dp[n + 2][j] = 0` 全部置 0（越界即「没有节点可选」，贡献 0）。
- `i` 从 `n + 1` 倒着走到 `2`：dfn 为 1 的是假想根，最后单独加。
- 为什么「有效结构」这个定义是对的：dfn 序里子树连续，`dp[i + size[i]]` 这一步跳过的正好是一整棵子树，不会漏选到子树的某个后代；而「上方有总头」保证选出来的每一块都挂在同一个父节点下，不存在两个互不相连的部分拼在一起。
- `m` 这里是**直接传的选课数**（不含假想根），和普通解差 1，别看串。
- 链式前向星：`head` 下标 0..n，边从 `eid = 1` 开始（`head[u] = 0` 表示没有边），`addEdge` 里 `to[eid] = v; next[eid] = head[u]; head[u] = eid++;`。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| P2014 样例（同第 5 题） | 13 | 与普通解一致 |
| 与普通解随机对拍 | 全一致 | `tests.cpp` 里对拍 |

**复杂度**：时间 `O(n * m)`，空间 `O(n * m)`。

---

## 自测汇总

在 `cpp/class079` 下逐个编译单文件、逐个喂样例，再编 `tests.cpp` 跑对拍：

| 题目 | 样例（输入 → 输出） | 对拍 |
| --- | --- | --- |
| Code01 | `4/0 1,0 2,0 3/5` → 3；`3/0 1,1 2/1` → 3 | 逐代表模拟拼车 |
| Code02 | `6/-1 0 0 1 1 2/abacbe` → 3 | 枚举点对拼路径 |
| Code03 | 树 `1(2,3)`,`2(4,5)` 查 `2 3 4` → `1 2 2` | 每次删完重算深度 |
| Code04 | `1 5 5 4 11`，边 `0-1,1-2,1-3,3-4` → 9 | 并查集 + 前缀异或 |
| Code05 ×2 | P2014 样例 → 13 | 两版互相 + 暴力枚举子集 |

**待核实**：

- 本集 PPT 的前置里写的是「讲解078 - 树型dp-上」，仓库里 [078 的笔记](../notes/class078.html) 是存在的，所以链接指向它。
- Code03 的 `main` 把输入第一行当根、孩子用 `val - 1` 当下标，所以喂数据时根必须是 `val = 1`；官方样例的根是 5，照抄会得到全 0。这是测试驱动的输入约定，不是算法问题。
- 原 Java 的 `xor` 数组名和 C++ 的 `xor` 关键字冲突，cpp 版改成了 `xr`，其余语义一一对应。

---

<details>
<summary>编译与对拍真实输出</summary>

```
$ g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code01_MinimumFuelCost.cpp -o Code01_MinimumFuelCost.exe
$ g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code02_LongestPathWithDifferentAdjacent.cpp -o Code02_LongestPathWithDifferentAdjacent.exe
$ g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code03_HeightRemovalQueries.cpp -o Code03_HeightRemovalQueries.exe
$ g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code04_MinimumScoreAfterRemovals.cpp -o Code04_MinimumScoreAfterRemovals.exe
$ g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code05_CourseSelection1.cpp -o Code05_CourseSelection1.exe
$ g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code05_CourseSelection2.cpp -o Code05_CourseSelection2.exe
# 六个文件全部 exit=0，无 warning

$ "4`n0 1`n0 2`n0 3`n5" | Code01_MinimumFuelCost.exe
3
$ "3`n0 1`n1 2`n1" | Code01_MinimumFuelCost.exe
3

$ "6`n-1 0 0 1 1 2`nabacbe" | Code02_LongestPathWithDifferentAdjacent.exe
3

$ "5`n1 2 3`n2 4 5`n3 -1 -1`n4 -1 -1`n5 -1 -1`n3`n2 3 4" | Code03_HeightRemovalQueries.exe
1 2 2
$ "3`n1 2 3`n2 -1 -1`n3 -1 -1`n2`n2 3" | Code03_HeightRemovalQueries.exe
1 1

$ "5`n1 5 5 4 11`n0 1`n1 2`n1 3`n3 4" | Code04_MinimumScoreAfterRemovals.exe
9

$ "7 4`n2 2`n0 1`n0 4`n2 1`n7 1`n7 6`n2 2" | Code05_CourseSelection1.exe
13
$ "7 4`n2 2`n0 1`n0 4`n2 1`n7 1`n7 6`n2 2" | Code05_CourseSelection2.exe
13

$ g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" -o tests.exe tests.cpp   # tests-compile=0
$ ./tests.exe
fuel ok
longest path ok
height removal ok
minimum score ok
course selection ok
all pass
```

</details>
