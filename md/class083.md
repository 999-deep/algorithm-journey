# 083【必备】动态规划中用观察优化枚举的技巧-下

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 区间 DP、树形 DP、状压 DP、数位 DP、DP 优化枚举，是蓝桥 A 组国赛的门槛，机试很少考这么深

上一集（082）讲的是「用严格位置依赖的动态规划建立空间感，进而观察并优化枚举」。这一集接着讲两条更直接的优化路线（PPT 原话）：

1. **观察并优化转移方程**来优化枚举 —— 对应本集题目 1、2；
2. **观察并设计高效的查询结构**来优化枚举 —— 对应本集题目 3、4。

注意 PPT 的提醒：优化枚举的手段很多（075 的多重背包用二进制分组、单调队列；后面还有单调栈、树状数组、线段树、预处理表、状态设计优化、单调性优化、斜率优化、四边形不等式……），本集只讲「根据观察」这一类，属于笔试面试里最常见的那一档。

四道题的观察点各不相同，可以当成四个模板背：

| 题 | 枚举原来在枚举什么 | 观察之后 |
| --- | --- | --- |
| 1 规划兼职工作 | 枚举「接在前面的哪一份工作」 | 结束时间有序 → 二分找最右的合法前驱 |
| 2 K个逆序对 | 枚举上一行的一段区间和 | 区间端点随 j 平移 → 一个 int 变量维护窗口和 |
| 3 自由之路 | 枚举轮盘上所有等于 key[j] 的位置 | 环上距离取 min → 只需顺时针最近、逆时针最近两个 |
| 4 最长子数组 | 枚举每个左端点能扩到哪 | 预处理「以 i 开头的最小累加和」→ 窗口只进不退 |

配套 PPT：`算法讲解083【必备】动态规划中用观察优化枚举的技巧-下.pptx`。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 规划兼职工作 | LeetCode 1235 | [Code01_MaximumProfitInJobScheduling.cpp](../cpp/class083/Code01_MaximumProfitInJobScheduling.cpp) | LeetCode 函数 `jobScheduling(startTime, endTime, profit)`；demo main 读 `n` + n 行 `start end profit` |
| K个逆序对数组 | LeetCode 629 | [Code02_KInversePairsArray.cpp](../cpp/class083/Code02_KInversePairsArray.cpp) | LeetCode 函数 `kInversePairs1 / kInversePairs2(n, k)`；demo main 读 `n k`，输出两版答案 |
| 自由之路 | LeetCode 514 | [Code03_FreedomTrail.cpp](../cpp/class083/Code03_FreedomTrail.cpp) | LeetCode 函数 `findRotateSteps(ring, key)`；demo main 读两个串 |
| 累加和不大于k的最长子数组 | 牛客（链接见文件头） | [Code04_LongestSubarraySumNoMoreK.cpp](../cpp/class083/Code04_LongestSubarraySumNoMoreK.cpp) | ACM：多组 `n k` + n 个数，读到 EOF，每组输出一行 |
| 对拍 / 边界测试 | — | [tests.cpp](../cpp/class083/tests.cpp) | `#define NO_MAIN` 后 include 本集全部 cpp，暴力对拍 + 穷举 + 最大规模 |

约定：原 Java 类名一律保留成同名 `struct`；四个文件都是 LeetCode 模式（除 Code04 是 ACM），注释里写明「提交时把 struct 名改成 `Solution`」「Code04 改成 `Main`」；所有 `main` 都包在 `#ifndef NO_MAIN` 里。

---

## 题目1 规划兼职工作（LeetCode 1235）

**题目**：n 份兼职，第 i 份从 `startTime[i]` 开始、`endTime[i]` 结束、报酬 `profit[i]`。时间重叠的两份不能同时做，但「在 X 结束」可以立刻接「在 X 开始」的那份。求最大报酬。

**思路推导（按原作者代码顺序）**：

1. 三列塞进一张表 `jobs[i] = {start, end, profit}`，然后**按结束时间从小到大排序**。排序是整个解法的地基：排完之后，「结束时间 ≤ 某个 start 的最右下标」才有单调性，才能二分。
2. 设 `dp[i]` = 只考虑排序后的前 i+1 份工作（下标 0..i）能拿到的最大报酬。初始化 `dp[0] = jobs[0][2]`。
3. 对第 i 份工作，只有两个选择：不做，或者做。做的收益 = `profit[i]` + 「在它开始之前就已经结束的那些工作」的最优解。而那个「最优解」的下标就是**结束时间 ≤ `jobs[i][0]` 的最右下标**，这正是 `find(i - 1, start)`。
4. 关键的一行是加之前的那道守卫：

   ```cpp
   dp[i] = jobs[i][2];
   if (jobs[0][1] <= start) {
       dp[i] += dp[find(i - 1, start)];
   }
   dp[i] = max(dp[i], dp[i - 1]);
   ```

   `find` 在找不到时返回 0，如果连最早结束的那份工作都结束得比 `start` 晚（`jobs[0][1] > start`），说明根本接不上任何工作，此时**不能**加 `dp[0]` —— 所以必须先判 `jobs[0][1] <= start`。这是本题最容易漏的一行。
5. `find(i, start)` 是手写二分：在 `jobs[0..i]` 这个按 end 排好序的区间里，找最后一个 `end <= start` 的下标，找不到返回 0。
6. 最后 `dp[i] = max(dp[i], dp[i-1])` 把「不做第 i 份」的情况补上。答案 `dp[n-1]`。

**状态定义**：`dp[i]` = 排序后前 i+1 份工作（0..i）的最大报酬；`jobs` 按 end 升序。

**转移**：`dp[i] = max(dp[i-1], profit[i] + (能接上 ? dp[find(i-1, start)] : 0))`，其中 `find` 返回 `end <= start` 的最右下标。

**复杂度**：排序 O(n log n)，每个 i 一次二分 O(log n)，总时间 O(n log n)，空间 O(n)。这就是 PPT 说的「利用观察单调性 + 二分搜索的方式优化枚举，最优解 O(n log n)」。

**易错点**：
- 只按 end 排序即可，不用二级关键字；同 end 的先后不影响 dp（dp 是前缀最大值）。
- `find` 找不到返回 0，和「找到下标 0」无法区分，所以要靠外面那道 `jobs[0][1] <= start` 守卫兜住。
- 「X 结束可以接 X 开始」是 `<=`，写成 `<` 会漏掉首尾相接的用例（tests 里专门有一条 `{0,2,4}/{2,4,6}` 必须等于 3）。
- 原 Java 是 `int jobs[MAXN][3]`；C++ 里 `std::sort` 需要元素可赋值，内建数组不可赋值，所以换成 `array<int, 3>`，`jobs[i][j]` 的写法完全不变。

---

## 题目2 K个逆序对数组（LeetCode 629）

**题目**：求 1~n 的所有排列中、恰好有 k 个逆序对的排列个数，对 1e9+7 取模。

**思路推导（按原作者代码顺序）**：

1. 状态：`dp[i][j]` = 用 1..i 这些数字组成的排列里，恰好 j 个逆序对的排列数。
2. 转移的构造来自「插入最大的数 i」：把 i 插进 1..i-1 的任意一个排列中。插在最后 → 新增 0 个逆序对；插在最前 → 新增 i-1 个（i 比所有数都大，和每个数都构成逆序对）。所以

   ```
   dp[i][j] = dp[i-1][j] + dp[i-1][j-1] + ... + dp[i-1][j-(i-1)]
   ```

   只保留上一行里非负的下标，就是原代码的两个分支：

   ```cpp
   if (i > j) {                 // j - i + 1 < 0，窗口左端被 0 截住
       for (int p = 0; p <= j; p++) dp[i][j] += dp[i-1][p];
   } else {                     // i <= j，窗口是 [j-i+1, j]
       for (int p = j - i + 1; p <= j; p++) dp[i][j] += dp[i-1][p];
   }
   ```

   这就是 `kInversePairs1`，O(n·k·min(n,k))，会超时。
3. 观察：内层循环求的是**上一行的一段连续区间和**，而随着 j 从 1 增到 k，这个区间整体右移一格。于是用一个变量 `window` 维护「当前 j 对应的那段窗口和」，进一个、出一个，转移降到 O(1)：

   ```cpp
   if (i > j) {
       window = (window + dp[i - 1][j]) % mod;                               // 只进不出
   } else {
       window = ((window + dp[i - 1][j]) % mod - dp[i - 1][j - i] + mod) % mod;  // 进一个、弹一个
   }
   dp[i][j] = window;
   ```

   注意 `i > j` 的边界：此时窗口左端是 0，没有元素要弹；`i == j` 时左端正好是 `j-i+1 = 1`，要弹的是 `dp[i-1][0]`，所以判断条件必须是严格的 `i > j`。
4. `window` 的初值是 `dp[i-1][0] = 1`（每一行的第 0 列都是 1：只有升序排列，0 个逆序对）。`dp[i][0] = 1` 单独赋值，内层循环从 j = 1 开始。
5. PPT 对这一步的评价很到位：「利用观察 + 构造窗口累加和，已经进入**观察并设计高效的查询结构**的范畴了，只不过这个结构就仅存在于概念，并用一个 int 类型的变量维护而已。」

**状态定义**：`dp[i][j]` = 1..i 的排列中恰有 j 个逆序对的个数。

**转移**：`dp[i][j] = Σ_{p=max(0, j-i+1)}^{j} dp[i-1][p]`，用 `window` 滚动求和。

**复杂度**：`kInversePairs1` 时间 O(n·k·min(n,k))、空间 O(n·k)；`kInversePairs2` 时间 O(n·k)、空间 O(n·k)（原作者注释：还可以进一步压成两行 O(k)，留给读者）。

**易错点**：
- `window` 初值必须是 1 而不是 0，否则整行答案都少 1。
- 弹出时 `(window - dp[i-1][j-i] + mod) % mod`，`+ mod` 不能省（C++ 的 `%` 对负数仍是负的）。
- 判断 `i > j` 还是 `i >= j`：`i == j` 时窗口左端是 1，必须弹 `dp[i-1][0]`，所以要用 `i > j`。
- k 超过 `n(n-1)/2` 时答案天然是 0（窗口里全是越界下标），不用特判。
- 我另外用数学不变量验过：`Σ_j dp[n][j] = n!`，以及 `dp[n][j] == dp[n][n(n-1)/2-j]`（把排列反转，逆序对数变成补数）。

---

## 题目3 自由之路（LeetCode 514）

**题目**：圆盘 `ring` 按圆周顺序刻着字母，指针初始指向 12 点方向（`ring[0]`）。每次可以顺时针/逆时针转一格（代价 1），或按下按钮拼出 `key` 的当前字符（代价 1）。求拼完 `key` 的最小总代价。

**思路推导（按原作者代码顺序）**：

1. 记忆化搜索：`f(i, j)` = 指针当前停在轮盘的 i 位置，要搞定 `key[j..]` 的全部字符，最小代价。
2. 若 `ring[i] == key[j]`，直接按键：`ans = 1 + f(i, j+1)`。
3. 否则要转到某个等于 `key[j]` 的位置。**朴素做法是枚举轮盘上所有该字符的位置**，那样每个状态 O(n) 个候选。原作者的观察（PPT 原话：优化枚举的核心是贪心策略）是：**只需枚举顺时针最近、逆时针最近这两个位置**。
   为什么对：从 i 走到任一目标位置 p 的代价是 `min(顺时针距离, 逆时针距离)`。对 p 取 min 再对两个方向取 min，可以交换顺序：

   ```
   min_p min(cw(i,p), ccw(i,p)) = min( min_p cw(i,p), min_p ccw(i,p) )
                                = min( cw(i, 顺时针最近), ccw(i, 逆时针最近) )
   ```

   所以两个候选就够，枚举量从 O(n) 降到 O(1)。
4. 「最近的位置」用二分查：`where[c]` 收集了字符 c 在轮盘上的**所有下标，天然升序**，`size[c]` 是数量。
   - `clock(i, v)`：找第一个 `> i` 的下标；找不到说明要绕一圈，返回 `sorted[0]`。
   - `counterClock(i, v)`：找最后一个 `< i` 的下标；找不到返回 `sorted[size[v]-1]`。
5. 环上的距离公式（原代码原样保留）：

   ```cpp
   int distance1 = (jump1 > i ? (jump1 - i) : (n - i + jump1));   // 顺时针
   int distance2 = (i > jump2 ? (i - jump2) : (i + n - jump2));   // 逆时针
   ```

   顺时针走 `jump1 > i` 时是 `jump1 - i`，否则要跨过 0 点，是 `n - i + jump1`；逆时针对称。
6. 转移：`ans = min(distance1 + f(jump1, j), distance2 + f(jump2, j))`，注意是 `f(..., j)` 而不是 `j+1` —— 转过去还没按键，下一步才按键（下一层会走 `ring[i]==key[j]` 的分支加 1）。

**状态定义**：`dp[i][j]` = 指针在 i、待拼 `key[j..]` 的最小代价，`-1` 表示没算过（本题是「最小代价」而不是「方案数」，所以用 `-1` 当哨兵而不是 0）。

**转移**：`ring[i]==key[j]` 时 `1 + f(i, j+1)`；否则 `min(d1 + f(jump1, j), d2 + f(jump2, j))`。

**复杂度**：状态 n·m 个，每个状态两次二分 O(log n)，时间 O(n·m·log n)，空间 O(n·m)。n、m ≤ 100，`MAXN = 101`。

**易错点**：
- 两个环形距离公式别写反，`jump1 > i` / `i > jump2` 的分支对应「不跨 0 点」。
- 转过去之后是 `f(jump, j)` 不是 `f(jump, j+1)`，写成 `j+1` 会少算一次按键。
- `dp` 用 `-1` 初始化：本题没有「0 代价」的合法状态（除了 j==m），所以 0 不能当哨兵（不过这里 `dp[i][j] >= 1`，用 0 也可以，但 `-1` 更稳）。
- `clock` 找的是严格 `> i`、`counterClock` 找的是严格 `< i`；因为进入这个分支时已经保证 `ring[i] != key[j]`，所以最近位置一定不是 i 本身，严格不等号是安全的。
- 字符必须出现在 ring 上，否则 `size[v] == 0` 会越界 —— LeetCode 保证 key 的字符都在 ring 上。
- Java 的 `int[] sorted = where[v]` 是引用；C++ 要写成 `int* sorted = where[v];`。

---

## 题目4 累加和不大于k的最长子数组（牛客）

**题目**：无序数组 arr（元素可正、可负、可 0），给定 k，求所有子数组中累加和 ≤ k 的最长长度，要求 O(n)。

**思路推导（按原作者代码顺序）**：

文件里有两版。PPT 明确说：「利用构造单调数组 + 二分搜索的解不是最优解，O(n log n)；最优解中包含的贪心思想（窗口的加速建立、可能性的淘汰）才是重点，O(n)。」

**compute1（O(n log n)，先建立单调数组再二分）**

1. `sums[i]` = 「前 i 个数（可以一个都不取）里，所有前缀和的最大值」，即 `sums[i] = max(sums[i-1], 前 i 个数的和)`。这个数组**单调不减**。
2. 枚举右端点 i，设 `sum` = 前 i+1 个数的和。要找一个最左的 `pre`，使得 `sums[pre] >= sum - k`。因为 `sums` 单调，二分即可。找到之后 `[pre, i]` 这段的和 `≤ k`（`sums[pre]` 是前 pre 个数里最大的前缀和，所以用它减出来的子数组和最小），长度是 `i - pre + 1`。
3. `sums` 单调是二分的前提，这是「构造单调数组」的意义所在。

**compute2（O(n)，最优解）**

1. 从右往左预处理：`minSums[i]` = **以 i 开头**的所有子数组里最小的那个累加和，`minSumEnds[i]` = 取到这个最小和时的右端点。递推只有两句：

   ```cpp
   if (minSums[i + 1] < 0) {          // 后面那段是负贡献，白拿
       minSums[i] = nums[i] + minSums[i + 1];
       minSumEnds[i] = minSumEnds[i + 1];
   } else {                           // 后面那段是正贡献，不如不要
       minSums[i] = nums[i];
       minSumEnds[i] = i;
   }
   ```

2. 然后一趟滑动窗口：`sum` 是窗口 `[i, end)` 的和。只要「把 `end` 开始的这一整段最小累加和也吃进来」还不超过 k，就整段吃进去，`end` 直接跳到 `minSumEnds[end] + 1`：

   ```cpp
   while (end < n && sum + minSums[end] <= k) {
       sum += minSums[end];
       end = minSumEnds[end] + 1;
   }
   ```

   这就是 PPT 说的「窗口的加速建立」：普通滑窗一次只挪一格，这里一次吃掉一整段。
3. 吃不动了，说明 `[i, end)` 已经是最长的合法窗口：**如果连从 end 开始的那段「最小累加和」接上去都超 k，那么接任何更长的段都只会更大**。这就是「可能性的淘汰」。
4. `end > i` 时窗口有效，`ans = max(ans, end - i)`，然后把左端点右移一格：`sum -= nums[i]`。`end == i` 时窗口是空的（当前位置这个数单独都 > k），直接 `end = i + 1` 跳过。

**状态定义**：`dp` 不显式存在 —— `minSums[i]` / `minSumEnds[i]` 是「后缀最小累加和」的预处理表，窗口的 `sum` / `end` 是滚动状态，`ans` 是答案。

**转移**：
- 预处理：`minSums[i] = nums[i] + min(minSums[i+1], 0)`，终点跟着走；
- 窗口：`sum + minSums[end] <= k` 就整段吃，否则停；`i` 前进时 `sum -= nums[i]`，`end` **永不回退**。

**复杂度**：compute1 时间 O(n log n)、空间 O(n)；compute2 时间 O(n)（`end` 单调，两趟线性）、空间 O(n)。n ≤ 1e5。

**易错点**：
- `end` 不回退是 O(n) 的全部理由；写成每个 i 都从头扩就是 O(n²)。
- `end == i` 的分支不能省：此时窗口无效，必须 `end = i + 1`，否则 `end` 卡在原地，`i` 一路超过 `end`，后面 `sum` 就是错的。
- `sum -= nums[i]` 必须和 `end - i` 的统计配对；漏掉这一句窗口和就失真。
- 原 java 用 `int` 存前缀和 / 最小累加和。n = 1e5 且 |nums[i]| 能到 1e9 时，前缀和会到 1e14，`int` 溢出。C++ 版把 `sums`、`minSums`、窗口的 `sum` 换成 `long long`（比较和加减逻辑一字未改），文件头和 md 都标了这一处。
- n = 1 时 `minSums[n-1]` 就是 `minSums[0]`，`compute2` 的递推循环（从 n-2 开始）直接不进，没问题。

---

## C++ 移植要点

| Java | C++17 | 说明 |
| --- | --- | --- |
| `public static int MAXN = 50001` | `static const int MAXN = 50001` | 必须编译期常量才能当数组维度 |
| `public static int[][] jobs = new int[MAXN][3]` | `inline static array<int, 3> jobs[MAXN]` | **内建二维数组不能 `sort`**（元素不可赋值），换 `array<int,3>`，`jobs[i][j]` 用法不变 |
| `new int[n+1][k+1]`（题目2） | `vector<vector<int>> dp(n+1, vector<int>(k+1, 0))` | 规模最大 1001×1001，动态开即可 |
| `public static int[] ring = new int[MAXN]` | `inline static int ring[MAXN]` | 类内静态数组用 `inline static`，免类外定义 |
| `int[] sorted = where[v]` | `int* sorted = where[v]` | Java 数组是引用，C++ 要显式取指针 |
| `s.length()` / `s.charAt(i)` | `(int) s.length()` / `s[i]` | 长度要显式转 `int`，避免 `-Wall` 的有符号/无符号比较告警 |
| `Arrays.sort(jobs, 0, n, (a,b)->a[1]-b[1])` | `sort(jobs, jobs + n, [](const array<int,3>& a, const array<int,3>& b){ return a[1] < b[1]; })` | 比较器用 `<`，不要写减法（防溢出） |
| `Math.max / Math.min` | `max / min` | 直接对应 |
| `StreamTokenizer` + `PrintWriter`（题目4） | `fread` 快读 `readInt(int&)` + `printf` | 保留原作者「高效 IO」的教学意图；`readInt` 返回 `false` 等价于 `TT_EOF` |
| `int` 前缀和（题目4） | `long long` | 见题目4 的易错点；其余三题的数据范围在 `int` 内 |

另外：
1. 四个 cpp 的 `main` 都包在 `#ifndef NO_MAIN` 里；`tests.cpp` 里 `#define NO_MAIN` 后依次 include，既能单独编译成 exe 自测，又能在对拍文件里直接调函数。
2. `Code04` 的 `n`、`k`、`nums` 是 `inline static` 成员，`tests.cpp` 直接给它们赋值再调 `compute1/compute2`，和原 Java 的用法一致。
3. **原版是否有 bug**：四份代码的判断逻辑均未改动。只有两处与原文不同，都已写进注释：
   - `Code01` 的 `jobs` 从 `int[MAXN][3]` 改成 `array<int,3>`，原因是 C++ 的 `sort` 需要可赋值元素（语言差异，不是逻辑修改）；
   - `Code04` 的前缀和 / 最小累加和从 `int` 改成 `long long`，防止大值溢出（硬化，不改变任何比较与转移）。

## 正确性验证

`tests.cpp` 用 `#define NO_MAIN` 后 include 本集全部 4 个 cpp，实际跑通 **13610 条断言 + 2 050 755 组穷举**：

- **Code01（规划兼职工作）**：官方三例（120 / 150 / 6）；首尾相接 `{0,2,4}/{2,4,6}` 必须等于 3；3000 组随机 n ≤ 10 三方对拍 —— 原版 vs 2^n 子集暴力 vs 独立实现（结束时间排序 + `upper_bound` + 前缀最大值）；n = 50000 三个边界：全不重叠链 = 50000、全重叠 = 最大单份报酬、5 组随机大时间与独立实现交叉验证且答案 ≤ 5×10^8。
- **Code02（K个逆序对）**：n = 1..7 全排列暴力（共 5913 个排列）逐 k 对照两版；k = 最大逆序对数 + 1 必须为 0；n ≤ 40 × k ≤ 45 三方对拍（`kInversePairs1` / `kInversePairs2` / 独立的前缀和滚动实现）；n = 12 时 `Σ_k dp = 12! = 479001600` 且关于 `n(n-1)/2` 对称；n = 600, k = 600 两版一致；n = 1000, k = 1000 最优解与独立实现一致；k = 1 的解析值 `n-1`（n = 2..1000 全验）。
- **Code03（自由之路）**：官方 `godding/gd = 4`、`godding/godding = 13`；`a/a = 1`、`abc/abc = 5`；1500 组随机（ring 长 ≤ 12、字母表 ≤ 4 个字符、key 长 ≤ 6、key 的字符都从 ring 里取）对照「枚举该字符在轮盘上的**全部**位置」的记忆化暴力 —— 这条对拍直接验证了「只需顺时针最近 + 逆时针最近」的贪心；n = m = 100 边界；100 个 'a' 的 ring/key 答案 = 100。
- **Code04（最长子数组）**：构造用例 `{4,-3,-2,1,5}, k=2` 答案 4（前四个数 4-3-2+1 = 0）；3000 组随机 n ≤ 40、值 -10..10、k -25..25 对照 O(n²) 暴力（同时断言 `compute1 == compute2`）；**穷举 2 050 755 组**（n ≤ 7、每个数取 -2..2、k 从 -10 到 10）`compute2` 与 `compute1` 完全一致 —— 这是对「窗口只进不退」正确性最狠的检查；n = 1e5 全 -1 / 全 1 的解析值（k = 0、k = n、k = n-1、k = -1 等）；5 组 n = 1e5、|a| ≤ 1e9 的随机大数据（`compute1` vs `compute2`，同时验证 long long 不溢出）；`{1e9,1e9,1e9}` 的溢出用例（k = 1e9→1、2e9→2、0→0）。
- **端到端 IO**：`Code01` 喂 `4 / 1 3 50 / 2 4 10 / 3 6 40 / 3 6 70` 输出 `120`；`Code02` 喂 `3 1` 输出 `2 / 2`；`Code03` 喂 `godding gd` 输出 `4`；`Code04` 喂两组数据 `5 2 / 4 -3 -2 1 5`、`3 1 / 1 1 1` 输出 `4` 和 `1`（验证「多组读到 EOF」的循环）；再用 1e5 个 ±1e9 的数跑 `Code04`，0.07 s 出结果。

编译命令与结果：4 个 cpp 逐个 `g++ -std=c++17 -O2 -Wall` 编译，**0 error、0 warning**；`tests.exe` 输出

```
Code01_MaximumProfitInJobScheduling ... done, checks = 3016
Code02_KInversePairsArray .......... done, checks = 6065
Code03_FreedomTrail ............... done, checks = 7571
  (sub 穷举 2050755 组小数据：n<=7, 值 -2..2, k -10..10)
Code04_LongestSubarraySumNoMoreK .. done, checks = 13610
checks total = 13610
all pass
```

过程中踩到一个自己的坑：`{4,-3,-2,1,5}, k=2` 我第一版断言写的是 2，实际前四个数累加和是 0，正解是 4 —— 说明「看着像 2」的直觉不可靠，还是得老实枚举。

## 本集小结

1. **优化枚举 = 先看清「内层循环在枚举的那一坨东西」有没有结构**。题目1 枚举前驱 → 有单调性 → 二分；题目2 枚举一段区间和 → 端点随 j 平移 → 一个变量滚动；题目3 枚举所有匹配位置 → 环上距离取 min 可交换 → 只留两个候选；题目4 枚举右端点 → 预处理最小后缀和 → 窗口整段跳。
2. **题目1、2 是「优化转移方程」，题目3、4 是「优化查询结构」**。前者改的是 dp 的递推式本身，后者改的是「怎么快速拿到我要的那个值」。
3. **二分要用得上，前提是先把数组变成有序/单调的**：题目1 按 end 排序，题目2 的窗口和随 j 单调平移，题目3 的 `where[c]` 天然升序，题目4 的 `sums` 是前缀最大值。没有单调性就先造一个。
4. **贪心在 dp 里的两种长相**：题目3 是「候选集只留两个」（可证明最优候选一定在这两个里）；题目4 是「窗口只进不退 + 整段吃」（可证明吃不动就是最长）。两者的共同点是都得能说清「为什么淘汰掉的那些不可能更好」。
5. **O(n) 的窗口靠的是 `end` 单调**。任何「每个左端点都从头扩一遍」的写法都是 O(n²)，哪怕它答案是对的。
6. **C++ 三个具体坑**：`sort` 不能作用于内建二维数组（换 `array<int,3>`）；`%` 对负数仍是负的（减法后要 `+mod`）；前缀和在 n·|a| 大时会溢出（本题用 `long long`）。