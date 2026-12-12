# 119【扩展】树上问题专题2-树上倍增和LCA-下

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树上差分、LCA、Morris 遍历，A 组国赛偏难部分

本集是「树上问题专题2」的下半场：把倍增从「求 LCA」推广成「在路径上维护可合并的信息」。
五个题目都是在同一套骨架上换信息：`jump`（跳到哪里）+ 一个路径信息（最小值 / 词频前缀 / 权和 / 正反哈希）。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 紧急集合（Java 版） | 洛谷 P4281 | [Code01_EmergencyAssembly1.cpp](../cpp/class119/Code01_EmergencyAssembly1.cpp) | ACM：`n m`，n-1 行边，m 行 `a b c`；输出 `集合点 花费` |
| 紧急集合（C++ 版） | 洛谷 P4281 | [Code01_EmergencyAssembly2.cpp](../cpp/class119/Code01_EmergencyAssembly2.cpp) | 同上（原文件正文就是注释掉的 C++，这里还原为可编译实现） |
| 货车运输 | 洛谷 P1967 | [Code02_Trucking.cpp](../cpp/class119/Code02_Trucking.cpp) | ACM：`n m`，m 行 `u v w`，`q`，q 行 `a b`；输出最大载重或 -1 |
| 边权相等的最小修改次数 | LeetCode 2846 | [Code03_QueryPathMinimumChangesToSame.cpp](../cpp/class119/Code03_QueryPathMinimumChangesToSame.cpp) | 函数 `minOperationsQueries(n, edges, queries)` |
| 在传球游戏中最大化函数值 | LeetCode 2836 | [Code04_PassingBallMaximizeValue.cpp](../cpp/class119/Code04_PassingBallMaximizeValue.cpp) | 函数 `getMaxFunctionValue(receiver, k)` |
| 检查树上路径是否回文 | 牛客 78807 G | [Code05_PathPalindrome.cpp](../cpp/class119/Code05_PathPalindrome.cpp) | ACM：`n`，字符串 s，n 行 parent，`m`，m 行 `a b`；输出 YES/NO |

两个 LeetCode 题目的结构体名保留了原名（`Code03_...` / `Code04_...`），提交时改成 `Solution` 即可，文件头注释里也写了这一句。

---

## 一、紧急集合（洛谷 P4281）

### 题目
n 个点的树，m 次询问 `(a,b,c)`：三个人分别站在 a、b、c，走到树上同一点集合，每走一条边花 1 金币，求**花费最少的集合点**和**最少总花费**。`n, m ≤ 5*10^5`。

### 思路推导（保留原作者的路线：先算三个 LCA，再做结构分析）
原 java 在 `compute` 里只留了一句注释「来自对结构关系的深入分析，课上重点解释」，落地的三行就是结论。这里把结论还原成推导：

1. 先求 `h1 = lca(a,b)`、`h2 = lca(a,c)`、`h3 = lca(b,c)`。
2. 三个两两 LCA 里**必定有两个相等**。原因：设三条路径的交点为 v，则 v 是三者共同的祖先，它一定是深度最大的那个公共祖先，于是两条经过 v 的路径的 LCA 都等于 v；剩下那对点的 LCA 在 v 之上（或就是 v）。
3. 记 `high` 为三者**共同**的祖先（最浅的那个 LCA），`low` 为三条路径真正的分叉点（最深的那个 LCA，也就是三个点的「中位数」）。原码的写法正好把这两种情况合并：
   - `h1 != h2` 时：`high` 取 h1、h2 里浅的，`low` 取深的；
   - `h1 == h2` 时：`high = h1`，`low = h3`。
4. 集合点就是 `low`（树上三人中位数点，唯一最优），花费是

```cpp
int h1 = lca(a, b), h2 = lca(a, c), h3 = lca(b, c);
int high = h1 != h2 ? (deep[h1] < deep[h2] ? h1 : h2) : h1;
int low  = h1 != h2 ? (deep[h1] > deep[h2] ? h1 : h2) : h3;
cost = (long long) deep[a] + deep[b] + deep[c] - deep[high] * 2 - deep[low];
```

5. 这条式子的含义拆开看就很好懂：`(deep[a]-deep[high]) + (deep[b]-deep[high]) + (deep[c]-deep[low])`，前两项是 a、b 走到共同祖先 high 的距离（各自少算了 high 那一层，所以减两个 `deep[high]`），第三项是 c 越过 high 再下到 low 的距离。

### 状态定义
- `deep[i]`：i 的层数（根 1 的 `deep = 1`，`deep[0] = 0`，用来让越界的祖先自然停下）。
- `stjump[i][p]`：i 往上跳 2^p 步到达的节点，根节点往上全是 0。

### 转移
```
stjump[u][0] = f
stjump[u][p] = stjump[ stjump[u][p-1] ][p-1]
```
`dfs` 顺序：先填自己的 `deep` 和整行 jump，再递归子树——保证父亲的 jump 行已经就绪。

### LCA 的两段式
1. 让深的先爬到同层：`p` 从 `power` 到 0，只要 `deep[stjump[a][p]] >= deep[b]` 就跳。
2. 同层后一起往上：`p` 从大到小，只要两者 2^p 祖先不同就一起跳；最后 `stjump[a][0]` 就是 LCA。

### 复杂度
预处理 O(n log n)，单次询问 3 次 LCA = O(log n)，总计 O((n+m) log n)，空间 O(n log n)。

### 易错点
- `cost` 必须 64 位（最大约 3×5×10^5，虽然装得下 int，但原作者统一用 long）。
- `power = log2(n)` 的写法是 `while ((1 << ans) <= (n >> 1)) ans++`，对 n = 5×10^5 得到 18，`LIMIT = 19` 刚好够（最大可跳 2^19-1 > 5×10^5）。
- 洛谷对空间卡得很死：原 java 的 `int[MAXN][LIMIT]` 在 JVM 里开销更大，所以本题的 Java 版会 MLE，只有 C++ 版全过——这也是本集保留两个文件的原因，逻辑完全一样。

---

## 二、货车运输（洛谷 P1967）

### 题目
n 个城市、m 条带限重 w 的双向道路，q 次询问 `(a,b)`：从 a 到 b 的路线中汽车允许的最大载重（路径上最小限重的最大值），不可达输出 -1。`n ≤ 10^4, m ≤ 5*10^4, q ≤ 3*10^4, 0 ≤ w ≤ 10^5`。

### 思路推导
1. 一条路径的「可载重」= 路径上所有边权的**最小值**，要求这个最小值最大 → 这是典型的**最大瓶颈路径**，答案一定落在**最大生成树**上。理由：Kruskal 按边权从大到小加边时，任意两点第一次连通用的那条边就是它们之间瓶颈值最大的时刻，之后再加入的边只会更小。
2. 所以先跑 Kruskal 建最大生成树，再在树上做倍增，顺手把「路径最小边」也倍增维护起来。
3. 询问时在 LCA 的两段爬升里同步取 `min`，爬到 LCA 就得到整条路径的最小边权。
4. 给出的图可能不连通 → 生成出来是**森林**，需要对每个未访问点各跑一次 dfs；询问先 `find(a) != find(b)` 判连通，不连通直接 -1。

### 状态定义
- `stjump[u][p]`：u 往上跳 2^p 步到的点。
- `stmin[u][p]`：u 往上跳 2^p 步这 2^p 条边里的最小权值。
- 根节点特殊：`stjump[root][0] = root`（自环，防止跳到 0 越界），`stmin[root][0] = INT_MAX`（不参与取 min）。

### 转移
```
stjump[u][p] = stjump[stjump[u][p-1]][p-1]
stmin[u][p]  = min(stmin[u][p-1], stmin[stjump[u][p-1]][p-1])
```
含义：跳 2^p 步 = 先跳 2^(p-1) 步，再从落点跳 2^(p-1) 步，最小值把两段一起 min。

### 复杂度
Kruskal O(m log m)，建倍增 O(n log n)，每次询问 O(log n)。总 O(m log m + (n+q) log n)。

### 易错点
- `w` 可以是 0，所以**不能用 0 当「没有答案」**的哨兵，必须用 -1 / `INT_MAX` 区分。
- 森林：`dfs(i, 0, 0)` 外面套一层 `if (!visited[i])`；`visited` 不能在 `build` 里漏清。
- `lca` 里判断连通用的是并查集 `find`，而 Kruskal 之后并查集并没有路径压缩到「树根」，`find` 依旧能给出连通块代表，够用。
- 查询 `a == b` 时答案为 `INT_MAX`（原版行为，等价于「原地不动，载重不受限」）。

---

## 三、边权相等的最小修改次数（LeetCode 2846）

### 题目
n 个点的树（编号 0~n-1），边权 1~26；m 次询问 `(a,b)`，把 a 到 b 路径上所有边改成同一个值，最少改几条。

### 思路推导（保留原作者的推导顺序）
1. 路径长度记为 `all`。如果最后统一成权值 w，那么**不用改**的就是路径上本来权值等于 w 的那些边，条数为 `cnt[w]`。
2. 所以改的次数 = `all - cnt[w]`，要让次数最少就要让 `cnt[w]` 最大 → 答案 = `all - max(cnt[1..26])`。
3. 问题变成「怎么快速拿到一条路径上每种权值的边数」。树上路径可以拆成「根到 a」+「根到 b」- 2×「根到 lca」，于是维护**根路径前缀词频**：`weightCnt[u][w]` = 根到 u 的路径上权值为 w 的边数。
4. 前缀词频的转移是逐层复制再自增：走到 u 时把父亲的 26 个数整行抄过来，若 `f→u` 的权是 w 就 `weightCnt[u][w]++`。
5. LCA 用**离线 Tarjan**：一次 dfs 把 m 个询问的 LCA 全求出来，比逐条倍增更省。

### 状态定义
- `weightCnt[u][1..26]`：根到 u 的路径上各权值的边数（下标 0 空着不用）。
- `father[i]`：Tarjan 的并查集，回溯时把 u 并到父亲上。
- `lca[i]`：第 i 个询问的 LCA。

### 转移
```
weightCnt[u][i] = weightCnt[f][i]   (i = 1..26)
weightCnt[u][w]++                    // w 是 f→u 的边权
```
路径词频：
```
pathCnt[w] = weightCnt[a][w] + weightCnt[b][w] - 2 * weightCnt[lca][w]
```
Tarjan 的核心两行：子树全部递归完后，`father[u] = f`（并到父亲），此时若查询的另一端已访问，`find(v)` 就是 LCA。

### 复杂度
建图 + 前缀 O(26n)，Tarjan 近似 O(n + m α)，统计答案 O(26m)。总 O(26(n+m))。

### 易错点
- `weightCnt` 是 `n × 27` 的表，`build` 只清 `head` / `visited` / `father`，不清整张表（靠 dfs 覆盖），所以 `dfs` 必须从 0 号点开始且 `weightCnt[0]` 整行清零。
- 查询要**双向加边**（`addQuery(a,b,i)` 和 `addQuery(b,a,i)`），否则 Tarjan 只有一半能回答。
- Tarjan 里 `visited` 是「子树已递归完」的标记，`find` 必须在 `father[u] = f` **之前**回答查询，顺序错了答案就错。

---

## 四、在传球游戏中最大化函数值（LeetCode 2836）

### 题目
n 名玩家（0~n-1），`receiver[i]` 是 i 传球的对象，球恰好传 k 次。选起点 x，`f(x) = x + receiver[x] + receiver[receiver[x]] + …`（共 k+1 项），最大化 `f(x)`。

### 思路推导（保留原作者的评价）
原注释写得很直接：「该方法是树上倍增的解法，打败比例很一般但是非常好想；这个题最优解来自对基环树的分析，后面的课会安排基环树的内容」。也就是说这里**不去找环**，而是把每个点看成一条长度 k 的链，用倍增一次跳一大段。

1. 单看一个人要跳 k 步，逐步走是 O(nk)，k 可到 10^10，必须跳着走。
2. 倍增维护两样东西：`stjump[i][p]` = i 走 2^p 步之后到谁；`stsum[i][p]` = i 走 2^p 步**踩过的这 2^p 个点的编号和**（注意：不含起点 i，因为起点是单独加的）。
3. 转移就是「前半段 + 后半段」：
```
stjump[i][p] = stjump[ stjump[i][p-1] ][p-1]
stsum[i][p]  = stsum[i][p-1] + stsum[ stjump[i][p-1] ][p-1]
```
4. 把 k 拆成二进制位（`kbits`），对每个起点从高位到低位把对应长度的和加起来、位置跳过去；起点本身单独 `sum = i` 起步。

### 状态定义
- `power`：k 的最高二进制位，`kbits[0..m-1]` 是 k 的 1 位列表（降序）。
- `stjump[i][p]`、`stsum[i][p]` 如上。

### 复杂度
预处理 O(n log k)，每个起点 O(log k)，总 O(n log k)，k ≤ 10^10 时 log k ≤ 34。

### 易错点
- `stsum` 的和最大约 `10^5 × 10^10 = 10^15`，必须 `long long`（原 java 是 `long`）。
- `f(x)` 含起点，所以初始 `sum = i`；`stsum[i][0] = receiver[i]` 对应「走 1 步踩到的点」，别写成 `i + receiver[i]`，否则会重复计算。
- `k == 0` 时 `kbits` 为空、答案就是最大的 `i = n-1`（原码天然正确，但测试里要覆盖）。

---

## 五、检查树上两节点间的路径是否是回文（牛客 78807 G）

### 题目
n 个点的树（1~n，`parent[1] = 0`），每个点一个小写字母，m 次询问 `(a,b)`：a 到 b 的路径字符串是否回文。`n, m ≤ 10^5`。

### 思路推导
1. 直接取路径是 O(路径长)，最坏 O(n) 每次，必须 O(log n) 比较。
2. 用**字符串哈希**：路径 a → lca → b 分成「上坡」和「下坡」两段，分别用倍增维护哈希。
   - `stup[u][p]`：从 u 往上 2^p 步这一段，按**从下往上**的顺序拼出来的哈希；
   - `stdown[u][p]`：同一段，但按**从上往下**的顺序拼出来的哈希。
3. 正向哈希 `hash(a, lca, b)` = 上坡段（a 到 lca）+ 下坡段（lca 到 b，从 b 往上取再反转，用 `stdown` 正好给出从上往下的顺序）。
4. 反向哈希 `hash(b, lca, a)` 同理。两者相等即回文（哈希碰撞概率可忽略，本题数据不会构造）。

### 状态定义
- `kpow[i] = K^i`，K = 499（原版取的底数）。
- `stup[u][p]` / `stdown[u][p]`：长度 2^p 段的两个方向哈希。

### 转移
```
v = jump[u][p-1];
jump[u][p]   = jump[v][p-1];
stup[u][p]   = stup[u][p-1]   * kpow[1<<(p-1)] + stup[v][p-1];
stdown[u][p] = stdown[v][p-1] * kpow[1<<(p-1)] + stdown[u][p-1];
```
`stup` 是「先上段、再上段」，直接左移拼接；`stdown` 是「先远段、再近段」，所以两段前后顺序反过来。

下坡合并（`hash` 里那段）注意 `height` 是**当前已拼出的下坡长度**，每拼一次都要用 `kpow[height]` 左移已有的 `down`：
```cpp
long long down = s[to];
int height = 1;
for (int p = power; p >= 0; p--) {
    if (deep[jump[to][p]] > deep[lca]) {
        down = stdown[to][p] * kpow[height] + down;
        height += 1 << p;
        to = jump[to][p];
    }
}
return up * kpow[height] + down;
```

### 复杂度
预处理 O(n log n)，单次询问两次哈希各 O(log n)。总 O((n+m) log n)。

### 易错点
- 上坡条件的边界是 `deep[jump[from][p]] >= deep[lca]`（可以停在 lca），下坡条件是 `> deep[lca]`（不能把 lca 再算一遍），两个不等号是本题最容易错的地方。
- `1 << p` 在 p 到 16 时不会溢出，但 `kpow` 的下标是 `1<<p`，数组要开 `n+1`，`n = 10^5` 时 `kpow[65536]` 合法。
- 哈希不取模，靠 `long long` 自然溢出（原 java 的 `long` 同样溢出）；比较时两个方向必须用**同一套**拼接规则，否则「回文」会误判。
- 根节点字符 `s[0] = 0`，`stup[root][0] = s[0] = 0`，这样根节点不会污染哈希。

---

## C++ 移植要点

1. **`(long)` 必须改成 `(long long)`**。原 java 里 `(long)` 是 64 位，但 C++ 在 Windows（mingw/LLVM）上 `long` 是 **32 位**，直接照抄会在 `cost`、`stsum`、`hash` 上溢出。本集所有 64 位量都用 `long long` 并加了显式强转。
2. **`int edges[MAXM][3]` 不能直接 `std::sort`**。裸二维数组的元素类型是 `int[3]`，不可赋值、`std::swap` 也不成立，编译直接失败。改为 `array<int,3> edges[MAXM]`，比较器写成 `a[2] > b[2]`（原 java 的 `b[2] - a[2]` 是同一含义，写成 `>` 还能避免减法溢出）。
3. **局部变量不能和函数同名**。原 `isPalindrome` 里是 `int lca = lca(a, b);`，java 合法，C++ 里局部变量从声明处就遮蔽函数，会报「called object type 'int' is not a function」。本集把这个方法改名为 `lcaOf`，`hash` 的形参仍叫 `lca`，逻辑一行未改。
4. **全局数组收进 struct 用 `inline static`**（C++17），避免类外定义，也让 6 个文件能被 `tests.cpp` 一起 include 而不冲突。
5. **输入输出**：`StreamTokenizer` / `Kattio` 一律换成解绑的 `cin`（或 `scanf`）。洛谷/牛客的 10^5~10^6 级输入，解绑 `cin` 足够。
6. **`boolean` → `bool`，`Integer.MAX_VALUE` → `INT_MAX`，`Math.min/max` → `min/max`**。
7. **递归栈**：五个 dfs 全是递归（原版如此）。Linux 上 8MB 栈跑 n = 5×10^5 的链会吃紧，Windows 的 mingw 默认只有 2MB，链状数据会直接爆栈；本集测试用 `-Wl,--stack,268435456` 放开栈来验证最大 n。真正提交时若遇到链数据爆栈，把 dfs 改成显式栈即可（不在本集改动范围内）。

## 正确性验证

`tests.cpp` 共 11 组检查，全部跑通并输出 `all pass`：

1. **紧急集合小树暴力**：40 棵随机小树（n ≤ 12）× 40 组询问，三次 BFS 求距离后枚举所有集合点取最小值，核对 `cost` 与 `togather` 都是最优（两个版本都查）。
2. **紧急集合 n = 5×10^5 边界**：完全二叉树形状（深度 19），用独立公式 `cost = (d(a,b)+d(a,c)+d(b,c))/2` 核对 2000 组，并验证集合点到三人的距离和确实等于 cost。
3. **紧急集合链 n = 2×10^5**：链上距离 = 编号差，期望 `cost = max-min`、`togather = 中位数`，同时验证深递归不炸。
4. **货车运输小图 Floyd 对拍**：200 张随机小图（n ≤ 9，含重边、自环、w = 0），用 Floyd 的 max-min 闭包求「最小边最大」，与 `lca` 逐对比较（含不可达 -1）。
5. **货车运输边界**：n = 10^4、m = 5×10^4、q = 3×10^4，检查对称性、值域、`lca(a,a) == INT_MAX`。
6. **最小修改次数小树暴力**：60 棵随机小树，把路径上的边权拔出来数词频，`len - maxFreq` 与函数返回值逐条比较。
7. **最小修改次数边界**：n = 10^4 的链 + 2×10^4 次询问，答案用「区间词频」直接算，逐条比较。
8. **传球游戏小数据暴力**：300 组（n ≤ 8、k ≤ 20）逐步模拟求和，与倍增结果比较。
9. **传球游戏边界**：n = 10^5、k = 10^10。自环用解析式 `(n-1)(k+1)` 核对；纯环用「整轮 + 最大尾段」的等差公式独立算，两组都对上。
10. **路径回文小树暴力**：60 棵随机标号树（字符表只取 3 个字母，保证能撞出回文），对全部 (a,b) 用「拔路径再判回文」对比。
11. **路径回文边界**：n = 10^5（深度 17 的完全二叉树）+ 2×10^4 次询问，逐条与暴力路径比对。

另有 4 个 ACM 模式程序的样例手跑验证：
- 紧急集合 `6 1 / 链 1-2,1-3,2-4,2-5,3-6 / 4 5 6` → `2 5`（手算：集合点 2，花费 1+1+3 = 5）；
- 货车运输 4 点 5 边样例 → `3 / 3 / 3`（2 到 4 的最优路径是 2-1-3-4，瓶颈 3）；
- 路径回文 `abc` 链上查 `1 3` → `NO`，`1 1` → `YES`。

## 本集小结

- 倍增的骨架只有一句：`stjump[u][p] = stjump[stjump[u][p-1]][p-1]`。真正决定题目难度的是**跟着跳的那份信息**——本集依次是「路径最小边」（货车运输）、「根路径词频前缀」（最小修改次数）、「路径权和」（传球游戏）、「正反双向哈希」（路径回文）。
- LCA 有两种求法：在线倍增（前两题、回文题）和离线 Tarjan（最小修改次数）。Tarjan 用并查集在回溯时把子树并到父亲，代价是必须离线。
- 距离/花费类问题优先想「树上前缀和」：`deep[a] + deep[b] - 2*deep[lca]`，紧急集合那条三段式公式就是它的三变量版。
- 三个点的「集合点」= 三个 pair LCA 里最深的那个，这个结论直接决定了 P4281 的写法。
- 移植时最致命的两个坑：`(long)` 在 Windows 是 32 位、`int[][3]` 不能排序；其次是 `int lca = lca(a,b)` 在 C++ 里非法。这三处都在对应 cpp 的注释里标了出来。