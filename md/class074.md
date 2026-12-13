# 074【必备】背包dp-分组背包、完全背包

> 视频：[算法讲解074（B站 · 左程云）](https://www.bilibili.com/video/BV1UM411f7YL)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 一维到三维 DP、子数组累加和、LIS、背包，机试核心

**本集解决什么**：在 01 背包上再补两种模型——**分组背包**（同组最多挑一件）和**完全背包**（每件可挑无限次），然后把「分组」搬到 LeetCode 的栈取硬币、把「完全」搬到买干草，中间夹两道字符串匹配（正则、通配符），说明它们本质也是「按位置填表的二维 DP」。

**先学什么**：PPT 列的前置是「讲解067、讲解068 - 二维动态规划及其空间压缩技巧」和「讲解073 - 01背包、有依赖的背包」，另外注明「【必备】课程的动态规划大专题从讲解066开始，建议从头开始学习会比较系统」。01 背包的内层方向没搞清之前，本集的「完全背包为什么正序」一定会记混，先回看 [073 01背包、有依赖的背包](../notes/class073.html)。

## 题目目录

- [Code01 分组背包（P1757 通天之分组背包）](#p1)
- [Code02 从栈中取出 K 个硬币的最大面值和（LeetCode 2218）](#p2)
- [Code03 完全背包（P1616 疯狂的采药）](#p3)
- [Code04 正则表达式匹配（LeetCode 10）](#p4)
- [Code05 通配符匹配（LeetCode 44）](#p5)
- [Code06 购买足量干草的最小花费（USACO Buying Hay / P2918）](#p6)

**文件**：[Code01_PartitionedKnapsack.cpp](../cpp/class074/Code01_PartitionedKnapsack.cpp)、[Code02_MaximumValueOfKcoinsFromPiles.cpp](../cpp/class074/Code02_MaximumValueOfKcoinsFromPiles.cpp)、[Code03_UnboundedKnapsack.cpp](../cpp/class074/Code03_UnboundedKnapsack.cpp)、[Code04_RegularExpressionMatching.cpp](../cpp/class074/Code04_RegularExpressionMatching.cpp)、[Code05_WildcardMatching.cpp](../cpp/class074/Code05_WildcardMatching.cpp)、[Code06_BuyingHayMinimumCost.cpp](../cpp/class074/Code06_BuyingHayMinimumCost.cpp)、[tests.cpp](../cpp/class074/tests.cpp)

---

## 一、Code01：分组背包（P1757）

**关键观察**：同组只能选一件，所以「组」是决策单位：外层枚举组，内层枚举容量，最里层枚举组内的每一件。组与组之间是 01 关系（每组至多贡献一件），所以容量必须倒序；而组内多件共用同一行的旧值，只是互相取 `max`，**不会升阶**——复杂度还是 `O(物品数 × 容量)`，这也是 PPT 那句「时间复杂度不会升阶」的意思。

**关键一步**：

```cpp
for (int j = m; j >= 0; j--) {
    for (int k = start; k < end; k++) {
        if (j - arr[k][0] >= 0)
            dp[j] = max(dp[j], arr[k][1] + dp[j - arr[k][0]]);
    }
}
```

**边界与易错**：`j` 的循环必须在组内物品循环的**外面**；写反（先枚举物品再枚举容量且都倒序）就变成「同组可以拿多件」的普通 01 背包，答案偏大且不报错；容量下界写 0 而不是某件物品的花费，因为组内每件花费不同，装不下的判断放在里层；`teams` 靠「相邻两组组号不同」来数，前提是物品已按组号排好——Java 的 `Arrays.sort` 对对象数组是稳定排序，C++ 用 `stable_sort` 排下标再回填，避免同组顺序被打乱（同组顺序其实不影响答案，但保持和原版一致）。

**自测**：P1757 样例 `10 6 / 1 2 1 / 3 4 1 / 2 3 2 / 4 5 2 / 5 6 3 / 6 7 3` → `13`（取第 2 组的 4 元 5 价值 + 第 3 组的 6 元 7 价值，共 10 元）。本次已运行；能抓「同组拿多件」和「组号排序漏了」两类错。

**复杂度**：时间 `O(n·m)`（常数是组内件数），空间二维 `O(组数·m)`、压缩后 `O(m)`。

---

## 二、Code02：从栈中取出 K 个硬币的最大面值和（LeetCode 2218）

**关键观察**：每个栈只能从栈顶往下**连续**取，所以「第 i 个栈取 k 枚」的收益就是它的前缀和 `preSum[k]`。把每个栈看成一个组，组内「取 0..len 枚」互斥，于是它就是分组背包：一共恰好取 `m` 枚硬币，求最大面值和。

**关键一步**：

```cpp
for (int j = m; j > 0; j--) {
    for (int k = 1; k <= min(t, j); k++) {
        dp[j] = max(dp[j], dp[j - k] + preSum[k]);
    }
}
```

**边界与易错**：每个栈最多只能取 `min(len, m)` 枚，前缀和也只算到 `t = min(team.size(), m)`，多算会浪费还可能越界；`k` 从 1 开始（`k = 0` 对应 `dp[j]` 本身，不用写）；`j` 从 `m` 倒序到 1，`dp[0]` 恒为 0；`j` 的含义是「已经取的枚数」，所以 `dp[m]` 就是恰好取 `m` 枚的答案，不需要再扫一遍；二维版 `maxValueOfCoins1` 里 `piles` 是 0 下标、DP 表是 1 下标，`piles[i-1]` 这一处别写成 `piles[i]`。

**自测**：`3 2 / 3 1 100 10 / 2 8 1 / 3 5 4 6` → `101`（第一个栈取 1 + 100 两枚，正好 2 次）。本次已运行；能抓「栈内不连续取」（会误得 100+8 之类）和「k 从 0 开始导致同一栈取多次」两类错。

**复杂度**：时间 `O(m · Σ min(len_i, m))`，空间 `O(m)`。

---

## 三、Code03：完全背包（P1616）

**关键观察**：每种货物可以取无限次，一维压缩后 `j` **正序**——算 `dp[j]` 时 `dp[j - cost[i]]` 已经是本行（含本物品）的值，等价于「在已选过本物品的基础上再加一个」。这一处正序/倒序的差别就是完全背包和 01 背包的全部区别。

**关键一步**：

```cpp
for (int i = 1; i <= m; i++) {
    for (int j = cost[i]; j <= t; j++) {
        dp[j] = max(dp[j], dp[j - cost[i]] + val[i]);
    }
}
```

**边界与易错**：`j` 必须正序（倒序就退化成 01）；`t` 到 `10^7`、`m` 到 `10^4`，二维版 `compute1` 会直接爆内存（源码注释写的就是「会空间不够，导致无法通过全部测试用例」），所以 `main` 走 `compute2`；`dp` 数组是 `long long`（`t = 10^7`、价值累加会超 `int`），`cost/val` 仍是 `int`；`compute2` 开头 `fill(dp + 1, dp + t + 1, 0)`，从 1 开始清（`dp[0]` 本来就是 0，但和原版 `Arrays.fill(dp, 1, t+1, 0)` 对齐）；`compute1` 里二维表是 `int`、返回值是 `long long`，只在小数据下用过，别拿它做大数验证。

**自测**：P1616 样例 `70 3 / 71 100 / 69 1 / 1 2` → `140`（前两件装不下，第三件 1 元 2 价值可以拿 70 个）。本次已运行；若把内层写成倒序会得到 `3`，一眼能看出来。

**复杂度**：时间 `O(m·t)`，空间 `O(t)`；二维版 `O(m·t)` 空间（本集会 MLE）。

---

## 四、Code04：正则表达式匹配（LeetCode 10）

**关键观察**：`p` 里的 `*` 永远修饰它前一个字符，所以决策时永远往后看一位：`p[j+1]` 不是 `*` 时只有「单字符匹配」一种走法；是 `*` 时有两种——**用 0 次**（跳过 `x*`，即 `dp[i][j+2]`）或**再用一次**（`s` 前进一位，`dp[i+1][j]`）。从 `(n, m)` 往 `(0, 0)` 倒着填表。

**关键一步**：

```cpp
if (j + 1 == m || p[j + 1] != '*') {
    dp[i][j] = (s[i] == p[j] || p[j] == '.') && dp[i + 1][j + 1];
} else {
    dp[i][j] = dp[i][j + 2] || ((s[i] == p[j] || p[j] == '.') && dp[i + 1][j]);
}
```

**边界与易错**：末行（`s` 用完了）只能靠 `x*` 消掉，所以 `dp[n][j] = j + 1 < m && p[j+1] == '*' && dp[n][j+2]`，这个 `j + 1 < m` 不能省；`i`、`j` 都必须倒序，`dp[i+1][j+1]`、`dp[i+1][j]` 才是算好的；记忆化版 `isMatch2` 用 `1 = true、2 = false、0 = 未算`，不能用 `bool` 数组（分不清「没算」和「算出来是 false」）；题目保证 `p` 不以 `*` 开头、没有相邻 `*`，上面 `p[j+1]` 的写法依赖这条。

**自测**：`aab` 对 `c*a*b` → `true`（`c*` 用 0 次，`a*` 吃掉两个 a）。本次已运行；能抓「末行没处理 `x*`」「`j` 正序」两类错。

**复杂度**：时间 `O(n·m)`，空间 `O(n·m)`（记忆化同为 `O(n·m)` 个状态）。

---

## 五、Code05：通配符匹配（LeetCode 44）

**关键观察**：这里的 `*` 独立成符号（不修饰前一个字符），可以吃掉任意长（含 0）。所以 `*` 有两种走法：**不用**（`p` 前进，`dp[i][j+1]`）和**吃掉一个**（`s` 前进，`dp[i+1][j]`）；非 `*` 时只有单字符匹配。`?` 和 `.` 是两种题的两套符号，别混。

**关键一步**：

```cpp
if (p[j] != '*') {
    dp[i][j] = (s[i] == p[j] || p[j] == '?') && dp[i + 1][j + 1];
} else {
    dp[i][j] = dp[i + 1][j] || dp[i][j + 1];
}
```

**边界与易错**：末行（`s` 用完）时，`p` 末尾连续的 `*` 都能匹配空串：`for (int j = m - 1; j >= 0 && p[j] == '*'; j--) dp[n][j] = true;`——条件写在循环里，遇到非 `*` 立刻停，写成「只要有一个 `*` 就整行 true」会错；`i`、`j` 都倒序；这题贪心（双指针 + 回溯）也能过，但回溯点写错就会 TLE，DP 版是稳妥解；tests 里就是用独立写的双指针贪心当对照。

**自测**：`adceb` 对 `*a*b` → `true`（`*` 吃 `ad`，`*` 吃 `ce`）。本次已运行；能抓「末尾连续 `*` 处理错」「`?` 与 `.` 混用」两类错。

**复杂度**：时间 `O(n·m)`，空间 `O(n·m)`。

---

## 六、Code06：购买足量干草的最小花费（P2918）

**关键观察**：要求「至少 `h` 磅」，买多不罚，所以容量不能只开 `h`——最多会多买一包，超出的部分不会超过 `maxv = max(val[i])`，把容量扩到 `h + maxv` 就够，最后在 `dp[h..h+maxv]` 里取最小值。

**关键一步**：

```cpp
m = h + maxv;                                  // main 里算
...
for (int j = val[i]; j <= m; j++)
    if (dp[j - val[i]] != INF) dp[j] = min(dp[j], dp[j - val[i]] + cost[i]);
```

**边界与易错**：`m` 必须是 `h + maxv`，只开 `h` 会漏掉「多买一包反而更便宜」的解；`dp[0] = 0`、其余 `INT_MAX`，转移前要判 `dp[j - val[i]] != INF`，否则 `INF + cost` 溢出成负数；`j` 正序是完全背包；最后扫 `j = h..m` 取最小，**不是** `dp[m]`；输入顺序是 `val cost`（先磅数后花费），读反了答案会很离谱；`main` 里每组数据前要重置 `maxv = 0`。

**自测**：P2918 样例 `3 100 / 50 10 / 30 15 / 20 20`（第一行是 `n h`，之后每行 `磅数 花费`）→ `20`（买 2 包 50 磅的，正好 100 磅只花 20 元，比 50+30+20 凑一单的 45 元便宜）。本次已运行；能抓「容量只开 h」「最后取 dp[m]」两类错。

**复杂度**：时间 `O(n·(h + maxv))`，空间 `O(h + maxv)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类名 | 保留同名 `struct`；LeetCode 模式提交改 `Solution`，洛谷改 `Main` |
| 静态大数组 | `Math.max`/`Arrays.fill` 换成 `max`/`fill`；`t = 10^7` 的 `dp` 用 `inline static long long` |
| 二维表 | `new int[m+1][t+1]` 在 C++ 用 `vector<vector<int>>` 放堆上（栈放不下），Code03 的二维版因此会 MLE |
| 局部 `dp` 遮蔽静态 `dp` | Code01 的二维表改名 `table`（Java 允许遮蔽，C++ 也能编，但极易读错） |
| 排序 | `Arrays.sort(arr, 1, n+1, cmp)` 对 `int[3]` 不能直接照搬，C++ 用 `stable_sort` 排下标再回填 |
| 记忆化标记 | Code04/05 用 `vector<vector<int>> dp`，`1/2` 表示真假、`0` 表示未算，替代 Java 的「`boolean` + `visited`」或 `HashMap` |
| 字符处理 | `str.toCharArray()` → `vector<char> s(str.begin(), str.end())`，下标访问写法不变 |
| 无穷大 | `Integer.MAX_VALUE` → `INT_MAX`，且参与加法前必须判掉 |
| 读入 | `StreamTokenizer` 读到 EOF → `while (cin >> m >> n)`；LeetCode 模式的题在 cpp 里补了最小 `main` |

<details><summary>编译、自测与验证记录（点开）</summary>

- 编译：7 个 cpp（6 题 + tests）逐个 `g++ -std=c++17 -O2 -Wall`，**0 error、0 warning**。
- 各题 main 自测（本次实跑）：Code01 → `13`；Code02 → `101`；Code03 → `140`；Code04 `aab c*a*b` → `true`；Code05 `adceb *a*b` → `true`；Code06 → `20`。
- `tests.cpp`（`#define NO_MAIN` 后 include 六题）实跑输出：

```
Code01 PartitionedKnapsack ok
Code02 MaximumValueOfKcoinsFromPiles ok
Code03 UnboundedKnapsack ok
Code04 RegularExpressionMatching ok
Code05 WildcardMatching ok
Code06 BuyingHayMinimumCost ok
all pass
```

- 对拍方式（逐个题）：
  - Code01：随机数据让「二维版 / 压缩版 / 按组枚举的单独暴力」三方一致；边界测单独一组、组内一件等情形，另在 `m = 1000` 附近比二维与压缩版。
  - Code02：随机数据让「二维版 / 压缩版 / 按每栈枚举取 0..len 的暴力」三方一致；边界测恰好 2000 枚、1000 个栈。
  - Code03：随机小数据让「二维版 / 压缩版 / 递归暴力」三方一致；边界测 `t = 10^7` 单物品的解析解，另查大 `t` 下不溢出。
  - Code04：随机生成合法 `p`，把 `p` 展开成所有可能字符串的集合做语义暴力，三版（递归 / 记忆化 / 严格 DP）全部与它一致；另单测空串、`.*`、`.*c`。
  - Code05：随机生成合法 `p`，用独立写的双指针贪心做对照，三版全部一致；另单测空串对 `***`、`*` 全匹配、`a?c`。
  - Code06：随机数据让「二维版 / 压缩版 / 递归暴力」三方一致；边界测 `h = 50000` 且 `val = cost = 1`（答案 50000）、`val = cost = 5000`（答案 50000），以及大随机数据答案 `小于 INT_MAX`。

</details>
