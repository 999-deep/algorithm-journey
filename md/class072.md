# 072【必备】最长递增子序列问题与扩展

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 一维到三维 DP、子数组累加和、LIS、背包，机试核心

本集的主题是**最长递增子序列（LIS）的 O(n log n) 最优解**，以及它在四个方向上的变形。PPT 的定位很清楚：前置知识是讲解 006 的二分搜索和讲解 066 的一维动态规划；本节只讲最优解（时间 O(n log n)、空间 O(n)），线段树解法留到【扩展】阶段。

整集其实只有一张表在反复用：`ends[k]` = **长度为 k+1 的（满足某性质的）子序列里，最小的那个结尾值**。`ends` 天然有序，所以「新来一个数该放哪」可以二分。五道题的差别只在于：`ends` 是严格升序还是非降序、二分找的是 `>=` 还是 `>`、以及「结尾值」到底代表什么（高度、右端点、或者根本没变）。

一句话记法：**LIS 的贪心本质是「同样长度，结尾越小越有前途」；所有变形都是在重新解释「结尾」和「能接上」的条件。**

配套 PPT：`算法讲解072【必备】最长递增子序列问题与扩展.pptx`。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 最长递增子序列 / 最长不下降子序列（两版：O(n²) DP、O(n log n) ends 表） | LeetCode 300 | [Code01_LongestIncreasingSubsequence.cpp](../cpp/class072/Code01_LongestIncreasingSubsequence.cpp) | LeetCode 函数 `lengthOfLIS1/2(nums)`；demo main 读 `n` + n 个数，输出「严格 LIS1、严格 LIS2、不下降 LIS」 |
| 俄罗斯套娃信封 | LeetCode 354 | [Code02_RussianDollEnvelopes.cpp](../cpp/class072/Code02_RussianDollEnvelopes.cpp) | LeetCode 函数 `maxEnvelopes(envelopes)`；demo main 读 `n` + n 行 `w h` |
| 使数组 K 递增的最少操作次数 | LeetCode 2111 | [Code03_MinimumOperationsToMakeArraykIncreasing.cpp](../cpp/class072/Code03_MinimumOperationsToMakeArraykIncreasing.cpp) | LeetCode 函数 `kIncreasing(arr, k)`；demo main 读 `n k` + n 个数 |
| 最长数对链（两版：ends 表、右端点贪心） | LeetCode 646 | [Code04_MaximumLengthOfPairChain.cpp](../cpp/class072/Code04_MaximumLengthOfPairChain.cpp) | LeetCode 函数 `findLongestChain/2(pairs)`；demo main 读 `n` + n 行 `left right` |
| 有一次修改机会的最长不下降子序列 | 洛谷 P8776 | [Code05_LongestNoDecreaseModifyKSubarray.cpp](../cpp/class072/Code05_LongestNoDecreaseModifyKSubarray.cpp) | ACM：多组 `n k` + n 个数，读到 EOF，每组输出一个整数 |
| 对拍 / 边界测试 | — | [tests.cpp](../cpp/class072/tests.cpp) | `#define NO_MAIN` 后 include 本集全部 cpp，跑暴力对拍 + 最大规模 |

约定：原 Java 类名一律保留成同名 `struct`；LeetCode 题的注释里写明「提交时把 struct 名改成 `Solution`」，Code05 写明「改成 `Main`」；每个 cpp 的 `main` 都包在 `#ifndef NO_MAIN` 里，既能单独编译成 exe 自测，又能在 `tests.cpp` 里被屏蔽。

---

## 题目1 最长递增子序列（LeetCode 300）

**题目**：给定整数数组 `nums`，求最长严格递增子序列长度；同一套代码改一下二分策略，就得到最长不下降子序列长度。子序列不要求连续。

**思路推导（按原作者代码顺序）**：

1. 先给最朴素的 DP 做对照：`lengthOfLIS1`。`dp[i]` 表示**必须以 `nums[i]` 结尾**的严格递增子序列最大长度，枚举前面的 `j`，只要 `nums[j] < nums[i]` 就能接上，`dp[i] = max(dp[i], dp[j] + 1)`。答案是所有 `dp[i]` 的最大值。这个写法 O(n²)，LeetCode 上 n = 2500 能过，但再大就超时——它的存在意义是给最优解当对数器。
2. 最优解 `lengthOfLIS2` 换了个状态：不再记「以谁结尾」，而是记 **`ends[k]` = 所有长度为 `k+1` 的递增子序列中，最小的结尾值**。`len` 是 `ends` 的有效区长度，`ends[0..len-1]` 一定**严格升序**（这是可以二分的根据：长度越长，最小结尾必然越大）。
3. 来一个 `nums[i]`，用 `bs1` 在 `ends` 里找**第一个 `>= nums[i]` 的位置**：
   - 找不到（`find == -1`，说明 `nums[i]` 比当前所有结尾都大）→ 它可以接在最长的那条后面，`ends[len++] = nums[i]`，答案加一；
   - 找到了 → 用 `nums[i]` 覆盖 `ends[find]`。含义是：本来「长度 `find+1` 的最小结尾」比 `nums[i]` 大，现在换成一个更小的结尾，**同长度下结尾更小，后面能接的数只会更多，不会更少**，所以这个替换永远不亏。
4. 求**最长不下降**子序列时，唯一的改动是把 `bs1` 换成 `bs2`：`ends` 变成非降序，二分找**第一个 `> nums[i]` 的位置**。因为允许相等，等于 `nums[i]` 的结尾还能继续接 `nums[i]`，只有严格大于的才需要被替换。

**状态定义**：`ends[k]` = 长度 `k+1` 的递增（或不下降）子序列的最小结尾值；`len` = 当前有效长度，也就是「到目前为止的答案」。

**转移**：`find = bs1(ends, len, x)`；`find == -1` 则 `ends[len++] = x`，否则 `ends[find] = x`。

**复杂度**：时间 O(n log n)（每个数一次二分），空间 O(n)。

**易错点**：
- 严格递增用 `>=`（`ends[m] >= num` 就往左收），不下降用 `>`；这两个符号写反，重复元素的答案就错。
- `len == 0` 时 `r = -1`，循环不进，返回 -1，正好走「追加」分支，不要特判成崩溃。
- `ends` 不是任何一条真实的 LIS，只是「各长度的最小结尾」，所以能用它求长度，**不能**直接拿它还原方案。

---

## 题目2 俄罗斯套娃信封（LeetCode 354）

**题目**：`envelopes[i] = [w, h]`，宽和高都严格更大才能套进去，不允许旋转，求最多套几层。

**思路推导（按原作者代码顺序）**：

1. 这是二维的 LIS：要同时满足 `w` 严格增、`h` 严格增。第一反应是按 `w` 排序，然后对 `h` 做 LIS——但**同宽的信封不能互相嵌套**，如果同宽内部按 `h` 升序排，LIS 会把同宽的多个信封串成一条链，答案就大了。
2. 所以排序策略是原作者注释里的两条：**宽度从小到大；宽度一样，高度从大到小**。同宽时 `h` 降序，同宽的信封在 `h` 序列里是**递减**的，严格 LIS 最多只能从中挑一个，正好把「同宽不能套」这个约束消掉。
3. 排完序就退化成一维问题：对 `h` 求严格 LIS，直接搬题目 1 的 `ends` 表 + `bs`（找第一个 `>= num`）。`len` 就是答案。
4. 注意这里没有「不下降」的版本：题目要求宽高都严格大，用 `>=` 的二分才对应严格 LIS。

**状态定义**：`ends[k]` = 长度为 `k+1` 的套娃序列的最小高度；排序后宽度已经保证不降，所以只需盯高度。

**转移**：`find = bs(ends, len, h)`；`-1` 则追加，否则覆盖 `ends[find]`。

**复杂度**：排序 O(n log n) + LIS O(n log n)，总 O(n log n)，空间 O(n)。

**易错点**：
- 同宽必须**高度降序**，这是本题唯一容易写反的地方；写成升序会得到「同宽也能套」的错误答案。
- 原 Java 比较器用 `a[0] - b[0]`、`b[1] - a[1]`，在本题数据范围（≤ 10⁵）内安全；C++ 里改写成 `<` 比较，避免任何溢出隐患。
- `maxEnvelopes` 会**原地排序**传入的数组（和 Java 一样），测试里要传副本。

---

## 题目3 使数组 K 递增的最少操作次数（LeetCode 2111）

**题目**：`arr` 是正整数数组，要求所有 `i >= k` 满足 `arr[i-k] <= arr[i]`；每次操作可以把一个数改成任意正整数，求最少操作次数。

**思路推导（按原作者代码顺序）**：

1. 把下标按模 `k` 分组：第 `r` 组是 `arr[r], arr[r+k], arr[r+2k], ...`。约束 `arr[i-k] <= arr[i]` 恰好只发生在**同一组内相邻两个元素**之间，不同组之间没有任何约束。所以整题拆成 `k` 个互不影响的子问题，答案相加。
2. 每一组要变成**不下降**（注意是 `<=`，不是严格递增）。组内长度记 `size`，最少改几个？留下一个最长的**不下降子序列**不动，其余 `size - LNDS` 个改掉即可——因为剩下的位置总能改成合适的正整数：夹在两个保留下来的数之间时取左边那个值就满足 `<=`，在两端时取端点值即可（题目允许改成任意正整数，这个自由度足够）。
3. 于是 `kIncreasing` 的循环就是：按 `i = 0..k-1` 取组，把组内元素塞进共享的 `nums[0..size-1]`，调 `lengthOfNoDecreasing(size)` 求这组的 LNDS，累加 `size - len`。
4. `lengthOfNoDecreasing` 就是题目 1 的 `ends` 表流程，但二分用 `bs`：`ends` 非降，找**第一个 `> num`** 的位置（`num < ends[m]` 就往左收）。等价于题目 1 的 `bs2`，只是把判断写成了 `num < ends[m]`。

**状态定义**：`ends[k]` = 当前组内长度 `k+1` 的不下降子序列的最小结尾；`nums` 是当前组的临时数组；`size` 是当前组长度。

**转移**：同题目 1 的不下降版本：找不到 `> num` 的位置就追加，否则覆盖。

**复杂度**：每组一次 O(size log size)，所有组合起来 O(n log n)（最坏是 k=1 时一整组）；空间 O(n) 的静态数组。

**易错点**：
- 是**不下降**（`<=`），不是严格递增；用错二分会让「本来就合法的相等元素」被当成要修改。
- `ends` / `nums` 是 `inline static` 的全局复用数组，`size` 每次必须清零，`lengthOfNoDecreasing` 里的 `len` 也必须从 0 开始（原代码就是在函数内重新置 `len = 0`）。
- 组数按 `i < k` 循环，而组内是 `j = i; j < n; j += k`；`k > n` 时后面的组是空的，贡献 0（LeetCode 保证 `k <= n`）。

---

## 题目4 最长数对链（LeetCode 646）

**题目**：`pairs[i] = [left, right]` 且 `left < right`；`b < c` 时 `[c, d]` 能接在 `[a, b]` 后，求最长链长度。

**思路推导（按原作者代码顺序）**：

1. 版本一 `findLongestChain`：**按开始位置 `left` 升序排序**（原注释特意强调「结束位置无所谓」）。排完之后，一个数对只要能接在某个链后面，它的 `left` 一定不小于那条链的结尾，于是又可以用 `ends` 表：`ends[k]` = 长度为 `k+1` 的链的**最小右端点**。
2. 对每个 `pair`，`bs` 找**第一个 `>= pair[0]` 的位置**：找不到（`left` 比所有链的结尾都大）就说明它能接在当前最长链后，`ends[len++] = pair[1]`；找到了则 `ends[find] = min(ends[find], pair[1])`。这里和纯 LIS 的差别是**要取 min**：`ends[find]` 原来那条链的结尾可能比新数对的 `right` 还小，那就保留原来的；新数对的 `right` 更小才替换。
3. 版本二 `findLongestChain2` 是**贪心**：按**右端点**升序排序，`pre` 记录上一条选中链的结尾（初值 `INT_MIN`），只要 `pre < pair[0]` 就选它、更新 `pre = pair[1]`、答案加一。这就是经典的「区间调度 / 最多不相交区间」——右端点越早结束，留给后面的空间越大，所以按右端点排序的贪心最优。
4. 两个版本答案必然相同，一个用来理解「ends 表怎么套」，一个是这道题真正的最优写法（都是 O(n log n)，但贪心常数更小、更好写）。

**状态定义**：版本一 `ends[k]` = 长度 `k+1` 的链的最小右端点；版本二 `pre` = 已选链的最后右端点。

**转移**：版本一 `find == -1 ? 追加 : ends[find] = min(ends[find], right)`；版本二 `pre < left` 时选入并更新 `pre`。

**复杂度**：排序 O(n log n) + 线性扫描，总 O(n log n)；空间 O(n)（版本二可以 O(1) 额外空间）。

**易错点**：
- 版本一排序只看 `left`，不要顺手按 `right` 也排——原注释专门写了「结束位置无所谓」。
- 版本一更新 `ends[find]` 必须取 `min`，直接覆盖会把更优（更小）的结尾弄丢。
- 版本二 `pre` 初值必须是 `INT_MIN`（Java 的 `Integer.MIN_VALUE`），用 0 或 -1 在 `left` 可能为负的样例上会错。
- 两个版本都会原地排序，测试里各传一份副本。

---

## 题目5 有一次修改机会的最长不下降子序列（洛谷 P8776）

**题目**：长度 `n` 的数组 `arr`，只有一次机会把**连续 `k` 个数全改成同一个任意值**（可以不用），求最长不下降子序列长度。`1 <= k, n <= 10^5`，`1 <= arr[i] <= 10^6`。

**思路推导（按原作者代码顺序）**：

1. 先解决「右边」：`right[j]` = **一定以 `arr[j]` 开头**时，`arr[j..]` 上的最长不下降子序列长度。原作者的 key insight 写在注释里：把数组**从右往左**看，「以 `arr[i]` 开头的不下降子序列」就变成了「以 `arr[i]` 结尾的不上升子序列」。于是 `buildRight` 从 `n-1` 往 0 扫，维护一个**降序**的 `ends`，用 `bs1` 找**第一个 `< arr[i]` 的位置**：找不到就追加（`right[i] = len`），找到就覆盖并令 `right[i] = find + 1`（`find+1` 正是「以它为结尾的这条不上升子序列的长度」）。
2. 再从左往右扫修改块的右端点。设块是 `[i, j-1]`，长度 `k`（即 `j = i + k`）。`ends` 里此时装的是前缀 `arr[0..i-1]` 的**升序**表（不下降版本），用 `bs2` 找第一个 `> arr[j]` 的位置：`find == -1` 说明前缀里所有结尾都 `<= arr[j]`，能全接上，`left = len`；否则 `left = find`（`ends[0..find-1]` 都 `<= arr[j]`）。
3. 于是候选答案 `left + k + right[j]`：左边接一条结尾 `<= arr[j]` 的子序列，中间 `k` 个数**全部改成 `arr[j]`**，右边从 `arr[j]` 开始接 `right[j]`。合法性就是「左结尾 <= arr[j] <= 右开头」，而 `right[j]` 本身以 `arr[j]` 开头，所以中间这段一定能无缝接上。
4. 每轮结束把 `arr[i]` 插进 `ends`（不下降版本，`bs2` + 追加/覆盖），窗口整体右移。
5. 循环结束后还要补一次 `ans = max(ans, len + k)`：上面枚举的是「块右边还有元素」的情况（`j < n`），**块一直顶到数组末尾**时右边没有东西可接，只能用左边 `len` 长 + 整块 `k`，这一项不能漏（`tests.cpp` 的 O(n²) 参考解第一版就是因为漏了它而比暴力少 1）。
6. `main` 里 `k >= n` 直接输出 `n`：一次机会就能把整个数组改成同一个值，必然全不下降。

**状态定义**：`right[j]` = 以 `j` 开头的最长不下降子序列长度（等价于反向的「以 `j` 结尾的最长不上升子序列」）；`ends` 在 `buildRight` 里是降序表、在 `compute` 里是升序表，两处含义不同但都是「各长度的最小/最大结尾」。

**转移**：`ans = max(ans, left + k + right[j])`，窗口每步把 `arr[i]` 按不下降规则插入 `ends`。

**复杂度**：`buildRight` O(n log n)，主循环 O(n log n)，总 O(n log n)；空间 O(n)。

**易错点**：
- `right` 的二分方向和数据方向都是反的：表是**降序**、找的是**第一个 `< num`**；写成升序或 `>` 就全错。原作者注释「从 n-1 出发来看，就是以 arr[i] 做结尾的最长不上升子序列」是理解这一步的关键。
- `ends` 在两处复用，`buildRight` 前和 `compute` 里都要靠 `len = 0` 复位，不要清数组（O(n) 清也行但没必要）。
- 末尾的 `len + k` 不能省（见推导第 5 点）。
- 多组数据读到 EOF；`k >= n` 的特判要在调用 `compute` 之前。
- **与 Java 的唯一差异**：Java 允许字段 `int[] right` 和方法 `right()` 同名，C++ 同一作用域不允许，所以方法名改成 `buildRight()`，数组名仍叫 `right`，语义不变。

---

## C++ 移植要点

| Java | C++17 | 说明 |
| --- | --- | --- |
| `int[]` / `int[][]` | `vector<int>` / `vector<vector<int>>` | 一律按引用传，函数会原地排序，调用方要自己留副本 |
| `Arrays.sort(a, (x, y) -> ...)` | `sort(...)` + lambda | 比较器写成 `<`，不要沿用 `a[0]-b[0]` 的减法，避免溢出 |
| `public static int MAXN` | `static const int MAXN` | 编译期常量 |
| `public static int[] arr = new int[MAXN]` | `inline static int arr[MAXN]` | C++17 的类内 inline 静态成员，不用类外定义 |
| `Integer.MIN_VALUE` | `INT_MIN` | Code04 贪心的 `pre` 初值 |
| `StreamTokenizer` + `PrintWriter` | 关同步的 `cin` / `cout` | Code05 用 `ios::sync_with_stdio(false)`，`while (cin >> n)` 等价于 `nextToken != TT_EOF` |
| 手写二分 `l <= r` + `ans = -1` | 原样保留 | 不换成 `std::lower_bound`，方便和原逻辑逐行对照 |

另外两点：
- 类名保留成 `struct`，方法全部 `static`，和 Java 的静态方法一一对应；LeetCode 题提交时把 struct 名改成 `Solution`，Code05 改成 `Main`。
- 二分函数都收 `vector<int>& ends` + `int len`，和 Java 的 `int[] ends, int len` 完全对应；`len == 0` 时 `r = -1` 自然返回 -1，不需要特判。

**原版是否有 bug**：五份代码逻辑均未改动，也没有发现需要修正的 bug；唯一的改动是 Code05 的方法名 `right()` → `buildRight()`（C++ 命名冲突），以及把 Java 比较器的减法写成 `<` 比较。

## 正确性验证

`tests.cpp` 用 `#define NO_MAIN` 后 include 本集全部 5 个 cpp，实际跑通的检查：

- **Code01**：3000 组随机小数组（n ≤ 12，值域 0..5，故意制造重复），和 O(n²) 暴力比「严格 LIS」与「不下降 LIS」；不下降那一项直接用原文件的 `bs2` 复现流程，等于同时验证了 `bs2`。边界：n = 2500 时 `lengthOfLIS1` 与 `lengthOfLIS2` 互拍、全相同（严格 1 / 不下降 n）、严格递增 n、严格递减 1。
- **Code02**：3000 组随机信封（n ≤ 9，w/h ∈ [1,6]）对 O(n²) DP 暴力；同宽同高重复信封答案必须是 1；n = 2000 与 O(n²) 暴力对拍；n = 100000 与独立解（宽升序、同宽高降序 + `lower_bound` 严格 LIS）交叉验证；宽高都严格递增的 10⁵ 组答案必须是 n。
- **Code03**：3000 组随机（n ≤ 12，k ≤ n）对「逐组 O(m²) 求 LNDS」的暴力；边界 n = 100000：k = n 答案 0、k = 1 且递增答案 0、k = 1 且严格递减答案 n-1、k = 1000 时每组只有 100 个数，用逐组暴力（约 10⁷ 次比较）完整对拍。
- **Code04**：3000 组随机数对（n ≤ 10）对 O(n²) 暴力，两个版本都比；边界 n = 1000 同样两版都对拍。
- **Code05**：1200 组随机小数组（n ≤ 9，k ≤ n）对**全暴力**——枚举修改块起点 × 修改值（候选值取所有出现过的值 + min-1 + max+1），每次重算 LNDS，再取最大，这直接验证了「块 + 左右拼接」这个分解本身；300 组中等规模（n ≤ 120）对独立的 O(n²) 参考解（前缀 `dp` + 后缀 `rd`，按块右端点归并，并补上「块顶到末尾」）；边界 n = 100000：递增、全相同、递减配 k = 1（答案 2）、递减配 k = 50000（答案 50001）；再用 n = 2000 的随机数组和 O(n²) 参考解对拍一次。

编译命令与结果：五个 cpp 逐个 `g++ -std=c++17 -O2 -Wall` 编译，0 error、0 warning；`tests.exe` 实际运行输出

```
Code01_LongestIncreasingSubsequence ok
Code02_RussianDollEnvelopes ok
Code03_MinimumOperationsToMakeArraykIncreasing ok
Code04_MaximumLengthOfPairChain ok
Code05_LongestNoDecreaseModifyKSubarray ok
all pass
```

## 本集小结

1. **一个 `ends` 表打五道题**：`ends[k]` = 长度 `k+1` 的最优结尾。严格递增配「第一个 `>=`」，不下降配「第一个 `>`」，反着扫（求以某点开头的子序列）时表变降序、二分变成「第一个 `<`」。
2. **二维 LIS** 的关键不在 LIS，在排序：第一维升序、第二维降序，把「第一维相等时不能叠加」用排序消掉（套娃信封）。
3. **分组后各自 LIS**：约束只作用在同余类内部时（K 递增），答案 = Σ(组长度 − 组内 LNDS)。
4. **区间调度就是右端点贪心**：数对链的第二版说明「按结尾排序 + 能接就接」和 `ends` 表是同一件事的两种写法。
5. **带一次修改的版本**是「前缀 + 块 + 后缀」的拼接：前缀查「结尾 ≤ 当前值」的最长长度，后缀预处理「以当前值开头」的最长长度，中间 `k` 个全填当前值；别忘了块顶到末尾的那一项。
6. 复杂度上，整集除了 Code01 用于对照的 O(n²) DP，其余全部 O(n log n)，空间 O(n)——这正是 PPT 强调的「最优解好写、好理解，线段树只是另一条路」。