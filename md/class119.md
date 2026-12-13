# 119【扩展】树上问题专题2-树上倍增和LCA-下

> 视频：[算法讲解119（B站 · 左程云）](https://www.bilibili.com/video/BV1Yi421k7cL)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树上差分、LCA、Morris 遍历，A 组国赛偏难部分

**本集解决什么**：上一集（118）把倍增用来求 LCA，这一集把同一套骨架推广成「在路径上维护可合并的信息」。五道题共用一句转移 `stjump[u][p] = stjump[stjump[u][p-1]][p-1]`，真正换的是跟着跳的那份东西：路径最小边、根路径词频、路径权和、正反双向哈希。学完本集，拿到「路径上问某个可合并量」的题应该能自己往里填一个数组。

**先学什么**：PPT 第 1 页原话是「讲解061 - 最小生成树Kruskal算法，本节课题目2需要；讲解105 - 字符串哈希，本节课题目5需要；讲解118 - 专题1：树上倍增和LCA-上」。对应 [061 最小生成树Kruskal算法](../notes/class061.html)、[105 字符串哈希](../notes/class105.html)、[118 树上倍增和LCA-上](../notes/class118.html)。本集是「树上问题专题」第 2 讲，后面依次是 120 重心、121 直径、122 差分、123 换根 dp。

## 题目目录

- [紧急集合（洛谷 P4281）](#p1)
- [货车运输（洛谷 P1967）](#p2)
- [边权相等的最小修改次数（LeetCode 2846）](#p3)
- [在传球游戏中最大化函数值（LeetCode 2836）](#p4)
- [检查树上路径是否回文（牛客 78807 G）](#p5)

**文件索引**

| 文件 | 原题 | 说明 |
| --- | --- | --- |
| [Code01_EmergencyAssembly1.cpp](../cpp/class119/Code01_EmergencyAssembly1.cpp) | [P4281](https://www.luogu.com.cn/problem/P4281) | Java 版逻辑，`cin` 读入 |
| [Code01_EmergencyAssembly2.cpp](../cpp/class119/Code01_EmergencyAssembly2.cpp) | [P4281](https://www.luogu.com.cn/problem/P4281) | 原作者给的 C++ 版，`scanf` 读入；原 `.java` 文件正文就是这段被注释掉的 C++ |
| [Code02_Trucking.cpp](../cpp/class119/Code02_Trucking.cpp) | [P1967](https://www.luogu.com.cn/problem/P1967) | ACM |
| [Code03_QueryPathMinimumChangesToSame.cpp](../cpp/class119/Code03_QueryPathMinimumChangesToSame.cpp) | [LeetCode 2846](https://leetcode.cn/problems/minimum-edge-weight-equilibrium-queries-in-a-tree/) | LeetCode，无 main |
| [Code04_PassingBallMaximizeValue.cpp](../cpp/class119/Code04_PassingBallMaximizeValue.cpp) | [LeetCode 2836](https://leetcode.cn/problems/maximize-value-of-function-in-a-ball-passing-game/) | LeetCode，无 main |
| [Code05_PathPalindrome.cpp](../cpp/class119/Code05_PathPalindrome.cpp) | [牛客 78807 G](https://ac.nowcoder.com/acm/contest/78807/G) | ACM |
| [tests.cpp](../cpp/class119/tests.cpp) | — | `#define NO_MAIN` 后 include 全部，11 组检查 |

两个 LeetCode 文件提交时把结构体名改成 `Solution`，`static` 成员一并保留即可。

---

## 一、Code01：紧急集合（P4281）

**题目**：n 个点的树，m 次询问 `(a,b,c)`，三个人走到同一点集合，每条边 1 金币，求集合点与最少总花费。`n, m ≤ 5×10⁵`。

**关键观察**：三个两两 LCA 里**必有两个相等**。设三人路径的交汇点（也就是最深的公共祖先）为 v，则经过 v 的两对 LCA 都等于 v，剩下那对的 LCA 在 v 之上或就是 v。于是三个 LCA 里 `high` 是最浅的共同祖先、`low` 是最深的那个，**`low` 就是三人中位数点，也是唯一最优集合点**。

**为什么花费是那条式子**：把 `(deep[a]-deep[high]) + (deep[b]-deep[high]) + (deep[c]-deep[low])` 展开，就是 a、b 各走到 high 再加 c 越过 high 下到 low。写成代码恰好是「三个 deep 相加，减去两个 high、一个 low」。它和 `(d(a,b)+d(a,c)+d(b,c))/2` 恒等，测试里两种算法互相对拍。

**关键一步**：

```cpp
int h1 = lca(a, b), h2 = lca(a, c), h3 = lca(b, c);
int high = h1 != h2 ? (deep[h1] < deep[h2] ? h1 : h2) : h1;
int low  = h1 != h2 ? (deep[h1] > deep[h2] ? h1 : h2) : h3;
cost = (long long) deep[a] + deep[b] + deep[c] - deep[high] * 2 - deep[low];
```

`h1 == h2` 时三个 LCA 必有 `h1 == h2 != h3`（或全等），此时 high 取 h1、low 取 h3——这就是「相等那对是高」的分支。**不需要真的排序三个 LCA**，两两比较就够。

**边界与易错**：

1. `cost` 用 `long long`：链上取三点最大约 `3×5×10⁵`，int 勉强够但别赌，原版就是 long。
2. `power = log2(n)` 的实现是 `while ((1<<ans) <= (n>>1)) ans++;`，n = 5×10⁵ 时得 18，`LIMIT = 19` 正好（最大可跳 2¹⁹-1 > 5×10⁵）。
3. 洛谷对空间卡得死：同样的逻辑 Java 版会 MLE，只有 C++ 版全过。这不是算法错，原注释专门写了这一点，所以本集保留两个文件。
4. `deep[0] = 0` 是哨兵，LCA 里 `deep[stjump[a][p]] >= deep[b]` 靠它自然停下。

**自测**：

```
6 1
1 2
1 3
2 4
2 5
3 6
4 5 6
```

应输出 `2 5`（本次已运行，两个版本一致）：集合点在 2，花费 1+1+3 = 5。这条能抓到「取最浅 LCA 当集合点」（会输出 `1 6`）和「忘记减 father 那层」的变体错误。

**复杂度**：预处理 `O(n log n)`，每次询问 3 次 LCA 共 `O(log n)`；总 `O((n+m) log n)`，空间 `O(n log n)`。

---

## 二、Code02：货车运输（P1967）

**题目**：n 个城市、m 条双向道路，每条限重 w；q 次询问 `(a,b)` 问从 a 到 b 允许的最大载重（路径最小边权尽量大），不可达输出 -1。`n ≤ 10⁴, m ≤ 5×10⁴, q ≤ 3×10⁴, 0 ≤ w ≤ 10⁵`。

**关键观察**：一条路线的可载重 = 路径上边权的最小值，要让这个最小值最大 → **最大瓶颈路径**，答案一定落在**最大生成树**上。Kruskal 从大到小加边时，两点第一次被连通用的那条边就是它们瓶颈值的上界，而后加入的边只会更小。

**状态与不变量**：

| 数组 | 含义 |
| --- | --- |
| `stjump[u][p]` | u 往上跳 2^p 步到的点 |
| `stmin[u][p]` | u 往上跳 2^p 步这 2^p 条边的最小权值 |
| `stjump[root][0] = root` | 根自环，防止跳到 0 |
| `stmin[root][0] = INT_MAX` | 根不贡献最小值 |

**关键一步**：LCA 两段爬升里**边爬边取 min**，最后再补一级。

```cpp
for (int p = power; p >= 0; p--)
    if (deep[stjump[a][p]] >= deep[b]) { ans = min(ans, stmin[a][p]); a = stjump[a][p]; }
...
ans = min(ans, min(stmin[a][0], stmin[b][0]));   // 同层后最后一步必须补
```

同层后一起跳的那段之所以还要补 `stmin[*][0]`，是因为循环停在「两者父亲相同」的位置，那两条父边本身还没被算进去。

**边界与易错**：

1. `w` 可以是 0，**不能用 0 当「没有答案」**，不可达一律用 -1，根用 `INT_MAX`。
2. 图可能不连通 → 生成出来是森林，外层套 `if (!visited[i]) dfs(i, 0, 0)`。
3. 判连通用并查集 `find(a) != find(b)`；Kruskal 之后并查集没有压缩到树根也不影响，`find` 给出连通块代表即可。
4. 查询 `a == b` 返回 `INT_MAX`（原地不动、载重不受限），这是原版行为，测试里作为断言写死了。

**自测**：

```
4 5
1 2 4
2 3 3
3 4 5
4 1 2
1 3 6
3
1 3
2 4
1 4
```

应输出 `6 / 4 / 5`（本次已运行）：1-3 直连边 6 最优；2-4 走 2-1-3-4 得 min(4,6,5)=4；1-4 走 1-3-4 得 min(6,5)=5。能抓到「只在最后一步取 min、漏掉爬升段」和「把 0 当不可达」。

**复杂度**：Kruskal `O(m log m)`，建倍增 `O(n log n)`，每次询问 `O(log n)`；总 `O(m log m + (n+q) log n)`。

---

## 三、Code03：边权相等的最小修改次数（LeetCode 2846）

**题目**：n 点树（0-based），边权 1~26；m 次询问 `(a,b)`，把 a 到 b 路径上所有边改成同一个值，最少改几条。`n ≤ 10⁴, m ≤ 2×10⁴`。

**关键观察**：路径长度记为 `all`。若最后统一成权值 w，不用改的就是本来等于 w 的 `cnt[w]` 条，所以答案 = `all - max(cnt[1..26])`。问题变成「一条路径上每种权值的边各几条」，而树上路径可以拆成两条根路径减两倍 LCA 根路径：

```
pathCnt[w] = weightCnt[a][w] + weightCnt[b][w] - 2 * weightCnt[c][w]
```

**关键一步**：`weightCnt` 是「根到 u 的词频前缀」，dfs 时整行复制父亲再自增，O(26) 一层；LCA 用离线 tarjan 一次批量求完。

```cpp
for (int i = 1; i <= MAXW; i++) weightCnt[u][i] = weightCnt[f][i];
weightCnt[u][w]++;
```

**边界与易错**：

1. 查询必须**双向加边**：`addQuery(a,b,i)` 和 `addQuery(b,a,i)`。只加一边时，先回溯的那一端查不到另一端。
2. `father[u] = f` 必须放在「回答完本节点的所有查询」之后——tarjan 的正确性靠「子树已并到 u」这个时刻。
3. 0 号点是根，`weightCnt[0]` 整行清零；`build` 只清 `0..n-1` 范围，其余靠 dfs 覆盖。
4. 节点编号是 0-based，`visited`/`father`/`headEdge` 都按 `[0, n)` 清，别照 1-based 模板清 `1..n`。

**自测**：树 `0-1(1) / 1-2(2) / 2-3(2)`，询问 `(0,3) (0,2) (1,3)`，应输出 `1 1 0`（本次已运行）：(0,3) 权值 `1,2,2` → 改 1 条；(1,3) 是 `2,2` → 0 条。能抓到「忘记减 2×LCA 那段」（(1,3) 会算成 2）和「all 与 max 取反」。

**复杂度**：建图 + 前缀 `O(26n)`，tarjan 近 `O(n + m α(n))`，统计答案 `O(26m)`；总 `O(26(n+m))`、空间 `O(26n)`。

---

## 四、Code04：在传球游戏中最大化函数值（LeetCode 2836）

**题目**：n 名玩家，`receiver[i]` 是 i 传球的对象（可传给自己），球恰好传 k 次；`f(x) = x + receiver[x] + …`（共 k+1 项，重复触球重复累加），最大化 `f(x)`。`n ≤ 10⁵, k ≤ 10¹⁰`。

**关键观察**：原注释说得很直白——「该方法是树上倍增的解法，打败比例很一般但是非常好想；这个题最优解来自对基环树的分析，后面的课会安排基环树的内容」。所以这里**不找环**，把每个点看成一条长链，用倍增一次跳一大段。

**状态与不变量**：`stjump[i][p]` = i 走 2^p 步之后到谁；`stsum[i][p]` = 这 2^p 步**踩过的点的编号和**——注意**不含起点 i**，因为起点单独加。

```
stjump[i][p] = stjump[stjump[i][p-1]][p-1]
stsum[i][p]  = stsum[i][p-1] + stsum[stjump[i][p-1]][p-1]
```

**关键一步**：把 k 拆成二进制位，从高位到低位「加一段和、跳过去」，起点先入账。

```cpp
long long sum = i; int cur = i;
for (int j = 0; j < m; j++) { sum += stsum[cur][kbits[j]]; cur = stjump[cur][kbits[j]]; }
```

**边界与易错**：

1. `stsum` 最大约 `10⁵ × 10¹⁰ = 10¹⁵`，必须 `long long`（原 java 是 `long`，C++ 在 Windows 上 `long` 是 32 位）。
2. `stsum[i][0] = receiver[i]`，别写成 `i + receiver[i]`，否则起点被算两次。
3. `k = 0` 时 `kbits` 为空，答案退化成 `max(i) = n-1`，这是对的，测试里专门覆盖。
4. `build` 用 `while ((1LL << power) <= (k >> 1))` 求最高位，`k = 10¹⁰` 得 33，`LIMIT = 34` 刚好；用 `k >> 1` 而不是 `k` 是为了让 2^power 严格小于 k。

**自测**：`receiver = [2,0,1]`（三元环），k 取 0~4，应输出 `2 / 3 / 3 / 5 / 6`（本次已运行）。k = 4 时从 2 出发：2+1+0+2+1 = 6。能抓到「起点重复计入」（k=0 会对成 4）和「k 的二进制位从低位往上拼导致顺序错」。

**复杂度**：预处理 `O(n log k)`，每个起点 `O(log k)`；总 `O(n log k)`，k ≤ 10¹⁰ 时 log k ≤ 34。

---

## 五、Code05：检查树上路径是否回文（牛客 78807 G）

**题目**：n 个点的树（1~n，`parent[1] = 0`），每点一个小写字母，m 次询问 `(a,b)` 问 a 到 b 的路径字符串是否回文。`n, m ≤ 10⁵`。

**关键观察**：路径 a → lca → b 分「上坡」「下坡」两段。直接取路径是 O(路径长)，但**哈希可以倍增合并**：给每一段同时维护「从下往上」和「从上往下」两个方向的哈希，就能在 O(log n) 内拼出整条路径的正向与反向串，比较两者是否相等。

**状态与不变量**：

| 数组 | 含义 |
| --- | --- |
| `stup[u][p]` | 从 u 往上 2^p 步这一段，按**从下往上**拼的哈希 |
| `stdown[u][p]` | 同一段，按**从上往下**拼的哈希 |
| `kpow[i]` | 底数 K = 499 的 i 次幂，`long long` 自然溢出 |

`stup[u][0] = stdown[u][0] = s[父]`——跳一步踩到的是父亲那个字符（起点字符由调用方先放进去）。

**关键一步**：两段方向相反，拼接顺序也相反。

```cpp
v = jump[u][p-1];
stup[u][p]   = stup[u][p-1]   * kpow[1 << (p-1)] + stup[v][p-1];
stdown[u][p] = stdown[v][p-1] * kpow[1 << (p-1)] + stdown[u][p-1];
```

下坡段在 `hash` 里是「一段一段往已有串的前面接」，所以每次都要用**当前已拼长度** `height` 左移：

```cpp
down = stdown[to][p] * kpow[height] + down;
height += 1 << p;
```

**边界与易错**：

1. 上坡条件是 `deep[jump[from][p]] >= deep[lca]`（可以停在 lca），下坡条件是 `> deep[lca]`（不能再把 lca 算一遍）。这两个不等号是本题最容易写错的地方。
2. `s[0] = 0`，根往上跳的哈希是 0，不污染结果。
3. `lca` 在 C++ 里当局部变量名会遮蔽同名函数（原 java 的 `int lca = lca(a,b)` 合法），所以方法改名 `lcaOf`，逻辑一行未改。
4. 哈希不取模，靠 `long long` 溢出；两个方向必须用**同一套**拼接规则，否则「回文」会误判。

**自测**：`n=3`、字符串 `abc`、父指针 `0 1 2`（链 1-2-3），询问 `(1,3) (1,1) (2,2) (1,2)`，应输出 `NO / YES / YES / NO`（本次已运行）。能抓到「下坡段把 lca 重复算一次」（(1,3) 的 `abc` 会误判成 YES）。

**复杂度**：预处理 `O(n log n)`，每次询问两次哈希各 `O(log n)`；总 `O((n+m) log n)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `(long)` → `long long` | 原 java 的 long 是 64 位，C++（Windows/mingw）的 `long` 是 **32 位**，`cost`、`stsum`、哈希全部要用 `long long` |
| 二维数组排序 | `int edges[MAXM][3]` 不能直接 `std::sort`（元素是 `int[3]`，不可赋值），改成 `array<int,3>`，比较器写 `a[2] > b[2]` |
| 局部变量遮蔽函数 | `int lca = lca(a,b);` 在 C++ 非法，方法改名 `lcaOf` |
| 全局数组 | 收进 struct 用 `inline static`（C++17），6 个文件才能被 `tests.cpp` 一起 include |
| 输入 | `StreamTokenizer` / `Kattio` 换成解绑 `cin` 或 `scanf`；10⁵~10⁶ 级输入足够 |
| 递归深度 | 五个 dfs 都是递归；n = 5×10⁵ 的链在 Windows 2MB 栈上会爆，测试统一加 `-Wl,--stack,268435456` |
| 布尔与常量 | `boolean` → `bool`，`Integer.MAX_VALUE` → `INT_MAX`，`Math.min/max` → `min/max` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：7 个文件全部 `g++ -std=c++17 -O2 -Wall`，**0 error、0 warning**。Code03 / Code04 是 LeetCode 模式无 main，用 `-c` 单独编译通过；其余 5 个（含 tests）链接成 exe 通过。
- demo 本次实跑：
  - P4281 六点样例 → `2 5`（v1、v2 一致）；
  - P1967 四点五边样例 → `6 / 4 / 5`；
  - 牛客 G `abc` 链 → `NO / YES / YES / NO`；
  - LC2846 三点树三询问 → `1 1 0`；
  - LC2836 三元环 k=0..4 → `2 3 3 5 6`。
- `tests.cpp` 本次实跑输出 `all pass`（11 组，约 2.4 秒）：
  - [1] 紧急集合 40 棵 n ≤ 12 随机树 × 40 询问，三次 BFS 枚举集合点对拍（两个版本都查）；
  - [2] 紧急集合 n = 5×10⁵ 完全二叉树，用 `(dab+dac+dbc)/2` 独立核对 2000 组 + 验证集合点确实最优；
  - [3] 紧急集合 n = 2×10⁵ 链（递归深度 = n），期望 `cost = max-min`、`togather = 中位数`；
  - [4] 货车运输 200 张 n ≤ 9 随机图（含重边、自环、w = 0），Floyd 的 max-min 闭包逐对比较（含 -1）；
  - [5] 货车运输 n=10⁴/m=5×10⁴/q=3×10⁴ 边界：对称性、值域、`lca(a,a) == INT_MAX`；
  - [6] 最小修改次数 60 棵 n ≤ 12 随机树，拔路径数词频对拍；
  - [7] 最小修改次数 n=10⁴ 链 + 2×10⁴ 询问，区间词频直接算；
  - [8] 传球游戏 300 组 n ≤ 8、k ≤ 20 逐步模拟对拍；
  - [9] 传球游戏 n=10⁵、k=10¹⁰：全自环用 `(n-1)(k+1)`、全环用「整轮 + 最大尾段」解析式；
  - [10]/[11] 路径回文：60 棵 n ≤ 12 小树全点对暴力 + n=10⁵ 完全二叉树 2×10⁴ 询问逐条比对（输出顺序 11 在 10 前，是 main 里的调用顺序）。
- 待核实：牛客 78807 G 的题号与链接来自原 java 注释，未在浏览器复核比赛页；P1967 为单组输入，未做多测清理验证（原题单测）。

</details>
