# 131【扩展】动态规划优化专题5-树状数组和线段树优化

> **适用范围**：C · ACM 省选 / 金牌 — 轮廓线 DP、三进制状压、高斯消元、线性基，省选和 ACM 才考

本集是「动态规划优化」专题的第五讲，主题是把 DP 转移里「在一个范围上求最值 / 求个数」的部分交给**树状数组**或**线段树**，从而把 O(n) 的枚举转移降到 O(log n)。前四讲分别是：127 优化尝试和状态设计-上、128 优化尝试和状态设计-下、129 倍增优化、130 单调队列/单调栈优化；后面 132 讲预处理数组优化。讲解 066~088（动态规划专题）、讲解 108~109（树状数组）、讲解 110（线段树）是本节前置知识。斜率优化、四边形不等式优化留到【挺难】阶段。

本节六道题的共同套路：先写出朴素的 `dp[i] = k + max/min{ dp[j] + 代价 }`，观察 `j` 的合法范围是一个**随 i 单调移动的区间**，或者转移里的「代价」可以拆成对一段下标的**区间加**，于是用树状数组维护前缀最值/个数、用线段树维护区间加 + 区间最大值。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 达标子数组的个数（归并分治版） | [LeetCode 327](https://leetcode.cn/problems/count-of-range-sum/) | [Code01_CountOfRangeSum1.cpp](../cpp/class131/Code01_CountOfRangeSum1.cpp) | LeetCode 接口 `countRangeSum(nums, lower, upper)` 返回 int；本地 main 读 `n` + n 个数 + `lower upper` |
| 达标子数组的个数（树状数组 + 离散化版） | [LeetCode 327](https://leetcode.cn/problems/count-of-range-sum/) | [Code01_CountOfRangeSum2.cpp](../cpp/class131/Code01_CountOfRangeSum2.cpp) | 同上，接口与 main 输入一致 |
| 平衡子序列的最大和 | [LeetCode 2926](https://leetcode.cn/problems/maximum-balanced-subsequence-sum/) | [Code02_MaximumBalancedSubsequence.cpp](../cpp/class131/Code02_MaximumBalancedSubsequence.cpp) | LeetCode 接口 `maxBalancedSubsequenceSum(nums)` 返回 long long；本地 main 读 `n` + n 个数 |
| 方伯伯的玉米田 | [洛谷 P3287](https://www.luogu.com.cn/problem/P3287) | [Code03_CornField.cpp](../cpp/class131/Code03_CornField.cpp) | ACM：`n k` + n 个数，输出最长不下降子序列长度 |
| 最长理想子序列 | [LeetCode 2370](https://leetcode.cn/problems/longest-ideal-subsequence/) | [Code04_LongestIdealSubsequence.cpp](../cpp/class131/Code04_LongestIdealSubsequence.cpp) | LeetCode 接口 `longestIdealString(s, k)`；本地 main 读 `s k` |
| 划分 k 段的最大得分 | [洛谷 CF833B](https://www.luogu.com.cn/problem/CF833B) / [Codeforces 833B](https://codeforces.com/problemset/problem/833/B) | [Code05_TheBakery.cpp](../cpp/class131/Code05_TheBakery.cpp) | ACM：`n k` + n 个数，输出最大总分 |
| 基站选址 | [洛谷 P2605](https://www.luogu.com.cn/problem/P2605) | [Code06_StationLocation.cpp](../cpp/class131/Code06_StationLocation.cpp) | ACM：`n k` + n-1 个 dist + n 个 fix + n 个 range + n 个 warranty，输出最小总花费 |

> 说明：C01 给了两个版本，分别是归并分治和树状数组+离散化（原课解法1、解法2）；其余五题是本节新内容。本集最难的题是 C06 基站选址，实现时用到链式前向星（讲解 059）。

---

## 1. 达标子数组的个数（Code01_CountOfRangeSum）

### 题目

给定长度 n 的整数数组 nums，给定 lower、upper，子数组累加和在 [lower, upper] 上即为达标，返回达标子数组个数。n ≤ 10^5，nums[i] 任意整数（可负），-10^5 ≤ lower ≤ upper ≤ 10^5。

### 思路推导

子数组和用前缀和差分表示：设 `S[0]=0, S[k]=nums[1]+...+nums[k]`，则子数组 `(i..j]` 的和是 `S[j]-S[i]`，下标满足 `0 ≤ i < j ≤ n`。达标条件

```
lower ≤ S[j] - S[i] ≤ upper
⟺ S[j] - upper ≤ S[i] ≤ S[j] - lower
```

也就是：**对每个 j，统计它左边有多少个 S[i] 落在区间 `[S[j]-upper, S[j]-lower]` 里**。这样原问题就变成了一个「一边扫、一边查前缀值域区间内有多少个数」的问题，自然想到树状数组；数组里的数可能很大、也可能为负，所以先把所有前缀和离散化。

**解法1：归并分治。** 归并排序分治的过程中，左右两半各自已经有序（排序按前缀和值），此时跨越中点的那些 `(i,j)` 对可以在线性时间内统计：对左半每个 `S[i]`，在右半找 `S[j] ∈ [S[i]+lower, S[i]+upper]`，即右半上的 `S[j] ≤ S[i]+upper` 的个数减去 `S[j] < S[i]+lower` 的个数。两个窗口指针都只单调右移，`merge(l,m,r)` 里一边扫右半、一边推进两个指针，统计完再正常归并。分治内部递归后左右有序，所以整体 O(n log n)，且常数比树状数组小。

**解法2：树状数组 + 离散化。** 把 `S[0..n]` 排序去重，得到 m 个不同的值；树状数组按「排名」计数。从左往右扫：对当前 `S[j]`，用 `rank(S[j]-lower) - rank(S[j]-upper-1)` 查出合法左端点个数，再 `add(rank(S[j]), 1)` 把自己插进去；另外 `S[0]=0` 也要在最开始插入一次（否则会漏掉以 1 为左端点的子数组）。原始代码里 `sum` 有一个特殊处理：如果 `lower ≤ S[j] ≤ upper`，说明以 0 为左端点（空前缀）的整个前缀和达标，`ans++` 一次。

### 状态与转移

- 解法1：`f(l, r)` 返回区间 `[l, r]` 内部的达标对数；`ans += f(l, m) + f(m+1, r) + 跨中点统计`。跨中点统计不递归，只靠 `sum[]` 已排序。
- 解法2：树状数组 `tree[1..m]` 存「已经出现过的前缀和按排名计数」；对每个 j，`ans += query(rank(S[j]-lower)) - query(rank(S[j]-upper-1))`。

### 复杂度

- 解法1：时间 O(n log n)，空间 O(n)。
- 解法2：时间 O(n log n)（离散化排序 O(n log n)、每次两次查询一次更新），空间 O(n)。

### 易错点

- 前缀和 `S[0] = 0` 必须参与统计；解法2 里把 `S[0]` 放进离散化数组一起排序，`sort[0]=0`。
- 解法2 的 `rank(v)` 求的是「值 ≤ v 的最大排名」，所以 `S[j]-upper-1` 可能落到 0 以下，`rank` 返回 0，`query(0)=0`，正好把「小于下界的」全部排除。
- `ans` 用 int 就够了（子数组个数 ≤ n(n+1)/2 ≈ 5e9 超 int：**注意**，n=1e5 时最大 5e9 会溢出 int；原 Java 返回 int 是受 LeetCode 题面约束（答案保证在 int 内），C++ 移植时同样返回 int，但内部窗口计数用 `int` 也是安全的，因为单步 `wr-wl ≤ m+1`，累加 `ans` 是 int——如果自己扩展数据范围要把 `ans` 换 `long long`）。
- 归并分治里两个指针 `wl`（`S[wl] < S[i]-upper` 的最右位置 +1）、`wr`（`S[wr] ≤ S[i]-lower` 的最右位置 +1）都是左闭右开窗口，`ans += wr - wl`。

### C++ 移植要点

- 原 Java 类是 `Solution`，C++ 保留原名 → `struct Code01_CountOfRangeSum1` / `Code01_CountOfRangeSum2`，LeetCode 提交时把类名改回 `Solution`（注释已注明）。
- 类内静态数组 `static long long sum[]` 在 C++ 里要写 `inline static`（C++17），否则只有声明没有定义；放在 struct 里用 `MAXN = 100001`。
- 解法2 的 Java 代码里局部变量叫 `sum`（前缀和），又有一个静态方法 `sum(int i)`（BIT 查询），Java 两个命名空间互不干扰；**C++ 不允许**（局部变量会遮蔽成员函数名，调用失败），所以把局部变量改成 `preSum`，并保留原注释说明原因。
- 解法2 的静态数组 `sort` 会遮蔽 `std::sort`，必须写 `std::sort`。

---

## 2. 平衡子序列的最大和（Code02_MaximumBalancedSubsequence）

### 题目

长度 n 的数组 nums，子序列平衡的条件：对子序列中任意两个下标 i < j，都有 `nums[j] - nums[i] ≥ j - i`。返回所有平衡子序列中最大的累加和。n ≤ 10^5，-10^9 ≤ nums[i] ≤ 10^9。

### 思路推导

把条件移项：

```
nums[j] - nums[i] ≥ j - i
⟺ nums[j] - j ≥ nums[i] - i
```

也就是说，定义变换 `t[k] = nums[k] - k`，**平衡子序列等价于 t 的非降子序列**（等号允许）。于是问题变成：在 t 上选一个非降子序列，使原 nums 的累加和最大。这就完全变成了「带权最长非降子序列」，可以用树状数组维护前缀最大值。

朴素 DP：`dp[i] = nums[i] + max{ dp[j] : j < i 且 t[j] ≤ t[i] }`，再加一个「不选任何前面元素」的基线 0（即 `dp[i] = nums[i] + max(0, ...)`，因为 nums[i] 可能为负，前面全弃掉更优）。`max{...}` 是在「t 值 ≤ t[i]」上的前缀最大值 → 树状数组按 t 的排名维护前缀最大。先查询、再更新，等号允许保证了 `t[j] = t[i]` 也能接上（查询条件 ≤）。

### 状态与转移

- 状态：`dp[i]` 以 i 结尾的平衡子序列最大和；`tree` 是树状数组（存的是 `dp` 的最大值，初值 `LLONG_MIN` 表示没有元素）。
- 转移：`dp[i] = nums[i] + max(0, query(rank(t[i])))`，然后 `update(rank(t[i]), dp[i])`。
- 答案：`max(query(m))`，即整个值域上的最大值。

### 复杂度

时间 O(n log n)（离散化排序 + n 次一次查询一次更新），空间 O(n)。

### 易错点

- 易错核心是符号方向：条件是 `t[j] ≤ t[i]`（j 更早、t 更小或相等），写成 `t[j] ≥ t[i]` 就变成非升子序列，答案完全错。
- `nums[i]` 可以是负的，必须给「只选自己」留一个 0 基线；否则负元素开头会被误判成很差的答案而丢失更优解。
- 树状数组初值不能是 0（0 会被当成合法 dp 值），必须用 `LLONG_MIN` 之类的极小值，查询到极小值说明前面没有可接的元素。
- 答案可能超过 int：n=1e5、nums[i]=1e9 时到 1e14，必须 `long long`。

### C++ 移植要点

- 保留 `struct Code02_MaximumBalancedSubsequence`（原 `Solution`），`long long maximumBalancedSubsequence(vector<int>& nums)`。
- 静态数组 `sort` 遮蔽 `std::sort` → 写 `std::sort`；成员函数 `max(int i)` 与 `std::max` 冲突（且和 `max(0, ...)` 冲突）→ 到处写 `std::max`，已加注释。

---

## 3. 方伯伯的玉米田（Code03_CornField）

### 题目

长度 n 的数组 arr，每次可选一个区间 [l, r] 全部 +1，最多 k 次。返回操作后最长不下降子序列长度。n ≤ 10^4，arr[i] ≤ 5000，k ≤ 500。

### 思路推导

第一步是本题最关键的观察：**把区间操作全部推成右端点 n 的后缀操作**。若某次操作选 [l, r] 且 r < n，把右端点延伸到 n，只会让 r+1..n 的数都变大，不会让原来 [l, r] 内任何数变小；而「不下降」只跟相邻/相对大小有关，后缀整体同加不破坏任何不等式。因此存在最优方案使每次操作都是后缀 `[l, n]`。

于是每个位置 i 被加的次数 `c_i` 满足：`c_1 ≥ c_2 ≥ ... ≥ c_n`（前缀包含关系：越靠左的村庄被越多的后缀覆盖），且 `c_n ≤ k`。反过来，任意一列单调不增、`0 ≤ c_i ≤ k` 的次数也能用 k 次后缀操作实现。

所以问题变成：给每个位置 i 选一个 `c_i ∈ [0, k]`，`c_i` 不增，最大化序号 i 满足 `arr[i] + c_i` 不下降的最长子序列。这就是二维限制的最长不下降子序列。

DP：`dp(i, j)` = 以 i 结尾、i 被加 j 次时的最长长度。找前驱 p < i、加 q 次，要求 `q ≤ j`（因为 `c_p ≥ c_i`，注意这里是从右往左看；由于序列从左往右取，`c` 不增意味着后面的位置次数不会超过前面的位置，即 q ≥ j 才对吧——原课的处理是把状态记为「以 i 结尾且 i 加了 j 次」，前驱 p 的加次数 `q ≥ j`，同时数值 `arr[p]+q ≤ arr[i]+j` 才能接上。原代码在二维树状数组上做前缀最大值查询，坐标是 `(值, 次数)`，实际等价于把 `j` 当作一维、`arr[i]+j` 当作另一维，按 j 从 k 到 0 倒序更新，保证同一个 i 内部不互相污染）。

简化后的转移：`dp(i,j) = 1 + max{ dp(p,q) : p < i, q ≥ j, arr[p]+q ≤ arr[i]+j }`。用二维树状数组，第一维是数值 `arr[i]+j`（上限 5000+500），第二维是「次数」按 `k+1-j` 或类似单调方向维护前缀最大，每次 `query(arr[i]+j, j+1)`（按代码里第二维用 j+1 的偏移，查询前缀），再 `update(arr[i]+j, j+1, dp)`。

原代码的具体写法：外层 i，内层 `j = k down to 0`（倒序，防止同一个 i 生成的多个 dp 互相引用，因为 c_i 只能有一个值，同一个 i 不能在树状数组里被自己查询到），`v = arr[i] + j`，`dp = max(v, j + 1) + 1`——这里 `max(v, j+1)` 是压缩表示：树状数组第二维存的是「j+1 的前缀最大」，`v` 是值坐标；最后在 `max(MAXH, k+1)` 上查全局答案。

### 状态与转移

- 状态：`dp(i, j)` 以 i 结尾且 i 被加 j 次的最长不下降子序列长度。
- 转移：`dp(i,j) = 1 + max{ dp(p,q) : p<i, q≥j, arr[p]+q ≤ arr[i]+j }`。
- 答案：所有 `dp(i,j)` 的最大值。

### 复杂度

时间 O(n·k·log H·log k)（H = 5000 + 500），空间 O(H·k) ≈ 11MB 的二维树状数组。

### 易错点

- 「区间操作可推成后缀」这一步必须想到，否则无从下手。
- 内层 j 必须倒序枚举，否则同一个 i 的多个 j 会在树状数组里互相可见，等于让一个位置被加了多次，答案偏大。
- 第二维下标用 `j + 1`，因为树状数组下标从 1 开始；查询的是「次数 ≥ j」的方向，注意前缀/后缀与前缀最大值函数的对应关系。
- 递归式写成 `max(v, j+1)+1` 是依赖树状数组「前缀最大」语义的等价变形，照抄 Java 时不能随手改成 `max(arr[i], j)+1`。

### C++ 移植要点

- 保留 `struct Code03_CornField`（原 `Main`，ACM 模式），main 读 n、k 和 n 个 arr。
- 二维静态数组 `tree[MAXH+1][MAXK+1]` 用 `inline static`；MAXH=5500、MAXK=501 保证不越界（值最大 5000+500=5500）。
- `std::max` 显式写，避免和成员函数 `max(x, y)` 冲突（query 方法名就叫 `max`）。

---

## 4. 最长理想子序列（Code04_LongestIdealSubsequence）

### 题目

长 n 的小写字母串 s，k ≥ 0。理想子序列：任意相邻两字符在字母表中位次差的绝对值 ≤ k。返回最长长度。n ≤ 10^5，0 ≤ k ≤ 25。

### 思路推导

字母只有 26 个，值域极小的 DP 最友好。`dp[c]` = 以字符 c 结尾的最长理想子序列长度。扫到字符 x（位次 v = x-'a'+1）时：

```
dp[v] = 1 + max{ dp[u] : |u - v| ≤ k }
```

由于 26 很小，理论上 O(26n) 直接枚举就行；原课用线段树维护这 26 个值上的区间最大值，`query(max(1, v-k), min(26, v+k))`，单点 `update(v, dp[v])`，单点更新不需要 `down`，`up` 即可。这正好演示了「值域小时线段树也能替代循环」的写法。

### 状态与转移

- 状态：`mx` 线段树在叶子 u 存 `dp[u]`。
- 转移：`p = query([max(1,v-k), min(26,v+k)])`，`dp[v] = p + 1`，`ans = max(ans, dp[v])`，`update(v, dp[v])`。
- 答案：过程中维护的全局 max。

### 复杂度

时间 O(n log 26)（常数极小，甚至与 O(26n) 同量级），空间 O(26)。

### 易错点

- 位次用 1..26（不是 0..25），区间下界 `max(v-k, 1)`、上界 `min(v+k, 26)`，否则越界。
- 单点更新后要沿路 `up`（取子节点 max），漏了就会用到旧值。
- 多次调用同一个对象时（测试里会连续调用），线段树数组要清空——Java 每次 new 一个 Solution 自然干净，C++ 里 static 数组要 `std::fill` 置零，已在代码里处理。

### C++ 移植要点

- 保留 `struct Code04_LongestIdealSubsequence`（原 `Solution`），`int longestIdealString(string s, int k)`（参数按值传，和 Java 一致）。
- 原 Java 静态数组叫 `max`，与查询方法 `max(...)` 同名冲突 → C++ 改名 `mx`，注释已写原因。
- 用 `static const int n = 26` 做类内常量。

---

## 5. 划分 k 段的最大得分（Code05_TheBakery，CF833B）

### 题目

长 n 的数组 arr，最多分成 k 段不重合子数组，每段得分是段内不同数字个数，返回最大总分。n ≤ 35000，k ≤ 50，arr[i] ≤ n。

### 思路推导

分段 DP 经典骨架：`dp[t][i]` = 前 i 个数分成不超过 t 段的最大得分。朴素转移枚举最后一段起点 j：

```
dp[t][i] = max{ dp[t-1][j] + distinct(j+1 .. i) : j < i }
```

这是 O(n²k)，n=35000、k=50 过不去。优化点在于 `distinct(j+1..i)` 随 i 增加时的变化结构：固定 i-1 时，每个 j 对应的「不同数字个数」已知；把 i 从 i-1 推进到 i 时，只有那些「最后一个相同数字在 j 之后」的 j 会新增 1 个不同数字。令 `pre[x]` 为上一次 x 出现的位置，则 i 出现时，**j ∈ [pre[arr[i]], i-1] 的 distinct 值整体 +1**，其它 j 不变。

于是把「候选值」`val[j] = dp[t-1][j] + distinct(j+1..i)` 放在线段树下标 j（j 从 0 开始，0 表示空），扫 i 时：先对区间 `[pre[arr[i]], i-1]` 做区间加 1，然后 `dp[t][i] = query(0, i-1)` 的最大值，最后 `pre[arr[i]] = i`。每层 t 重建整棵树（build 时叶子 j 放 `dp[t-1][j]`，都按 0 初始化——注意 `dp[t][i]` 里允许「不足 t 段」，`dp[t-1][i]` 由上一层继承，所以每层开始把 `dp[1..n]` 全填 0、`pre` 清空），扫一遍 O(n log n)，总 O(k·n·log n)。

### 状态与转移

- 状态：`dp[t][i]` 前 i 个数分 ≤ t 段的最大得分。
- 转移：线段树 `max` 维护 `dp[t-1][j] + distinct(j+1..i)`；扫 i 时区间加、区间查最大。
- 答案：`dp[k][n]`。

### 复杂度

时间 O(k · n log n)，空间 O(n)。

### 易错点

- 线段树下标 0 必须存在（j=0 代表「整段作为第一段」），所以建树范围是 0~n 而不是 1~n。
- 每层开始 `build` 之后，`dp[i]` 要能吸收「不足 t 段」的情况：代码里 `dp[i] = max(dp[i], query(...))`（dp 数组跨层复用，先 `fill(dp+1, dp+n+1, 0)` 再查最大值，相当于保留上一层已经算好的 dp）。
- `pre` 每层都要清空（记录本层扫描中上一次出现位置）。
- 区间加要在查询之前做，且查询右端点是 `i-1` 不是 `i`（最后一段至少含 i）。

### C++ 移植要点

- 保留 `struct Code05_TheBakery`（原 `Main`，ACM 模式），main 读 n、k、arr。
- 原 Java 懒更新数组叫 `add`，与区间加方法 `add(...)` 同名 → C++ 改名 `addTag`，注释已说明。
- 静态数组 `max[MAXN<<2]` 与 `std::max` 显式区分（到处写 `std::max`）。

---

## 6. 基站选址（Code06_StationLocation）

### 题目

n 个村庄排成一排，dist[i] 是到 1 号村距离（严格递增），fix[i] 建基站费用，range[i] 服务半径，warranty[i] 未被服务赔偿。最多建 k 个基站，最小化总花费（安装 + 赔偿）。n ≤ 20000，k ≤ 100，dist/range ≤ 1e9，fix/warranty ≤ 1e4。

### 思路推导

先处理「覆盖区间」：`left[i]` 是最左的能服务到 i 的基站位置（dist 上第一个 ≥ dist[i]-range[i]），`right[i]` 同理（最后一个 ≤ dist[i]+range[i]）。对每个村庄 i，**在 `[left[i], right[i]]` 内建任意一个基站都能服务到它**。于是「i 不被服务」等价于「所有基站都不在 `[left[i], right[i]]` 里」。

DP：`dp[t][i]` = 恰好建 t 个基站、最右一个在 i、覆盖 1..i 的最小花费。转移枚举前一个基站在 j：

```
dp[t][i] = fix[i] + min{ dp[t-1][j] + cost(j, i) }
```

`cost(j,i)` 是「在 j 和 i 之间（不含）没有基站」时，那些 right ≤ j 或 left ≥ i 的村庄里实际没被覆盖的赔偿；更实用的写法是：**固定前一个基站 j=i-1 逐步左移时统一处理**。为了把 `cost` 拆成区间加，采用「扫 i 时，把当前线段树上每个 j 位置对应的值视为 `dp[t-1][j] + 当前已知赔偿`」，当最右基站从 i-1 移到 i 时，所有 `right[x] = i-1` 的村庄 x 从此失去最后一个可能的服务基站（因为 j 只能 ≤ i-2 了），于是给所有 `j ≤ left[x]-1` 的候选位置加上 `warranty[x]`。用预警链表（链式前向星：对每个位置 p 存所有 `right[x] = p` 的 x）在 i 推进时批量做区间加。

另外，「最多 k 个」不好直接写，标准技巧是**补一个无穷远的村庄 n+1**（dist=∞，fix/range/warranty=0），强制最后一个基站落在它上面，这样「最多 k」变成「恰好 k+1」个，`dp[k+1][n+1]` 即答案。

t=1 时没有前驱，`dp[1][i] = w + fix[i]`，其中 `w` 是「在 i 之前（1..i-1）被基站 i 覆盖不到的村庄的赔偿和」：扫 i 时把 `right[x] < i`（即 x 已经不可能被 i 服务）的赔偿累加进 `w`。

### 状态与转移

- 状态：`dp[t][i]` 建 t 个基站、最右在 i、覆盖 1..i 的最小花费；线段树存 `dp[t-1][j] + 已确定赔偿`。
- 转移：`dp[t][i] = fix[i] + min{ query(1, i-1) }`；随后对每个 `right[x] = i-1` 的 x，`add(1, left[x]-1, warranty[x])`（把「再往左建基站就救不回 x」的赔偿加上）。
- 答案：补无穷远村庄后，`dp[k+1][n+1]`。

### 复杂度

时间 O(k · n log n)，空间 O(n)。

### 易错点

- `left[i]` 用 `search(dist[i]-range[i])`（第一个 ≥），`right[i]` 用 `search(dist[i]+range[i])`（最后一个 ≤），`search` 是 `lower_bound`/`upper_bound` 手写。右端点注意 `dist[right[i]] > dist[i]+range[i]` 时要回退一位（右边界取最后一个满足 ≤ 的位置）。
- 补无穷远村庄后 n 变成 n+1，所有数组、建树范围都按新 n；`dist[n] = INT_MAX` 注意不要溢出（用 int 最大即可，二分里 `dist[mid] ≤ v` 比较安全）。
- 预警链表的区间加要在「查询之后、处理下一个 i 之前」做——实际上代码里是先算 `dp[i]`（用 j ≤ i-1 的树），再对 `right[x] = i-1` 的村庄加赔偿，表示「下一个基站 i+1 时，这些 x 只能指望 j ≤ left[x]-1 的基站」，顺序错了会多算/少算赔偿。
- `dp[1][i]` 的 `w` 累加依赖「扫到 i 时，right[x] = i-1 的 x 已无法被 i 服务」，即 `w += warranty[x]` 要在计算 `dp[i]` 之前完成。
- k 可能大于 n，循环上界取 `k+1` 但注意 `t ≤ n`（代码里 t 最多到 k+1，而基站数不会超过村庄数，多余状态自然无效/不会更优，用 INF 兜住）。

### C++ 移植要点

- 保留 `struct Code06_StationLocation`（原 `Main`，ACM 模式），main 读 n、k → dist[2..n]（dist[1]=0 隐含）→ fix → range → warranty，再 `dist[++n] = INT_MAX` 补齐，然后 `prepare()`、`compute()`。
- 静态成员很多（`dist/fix/range/warranty/left/right/head/next/to/cnt`），全部 `inline static`；main 里用 `using S = Code06_StationLocation;` 别名避免 `Code06_..::n` 到处写长前缀。
- 原 Java 懒更新数组叫 `add`，与区间加方法 `add(...)` 冲突 → 改名 `addTag`，注释已说明（和 Code05 同一处理）。
- 链式前向星：`head[MAXN]` 初值 -1，`cnt` 从 1 开始（0 当空指针），`next[ei]`、`to[ei]`。

---

## C++ 移植要点（本集合计）

1. **类名与 main**：Java 里 LeetCode 题（327、2926、2370）类名都是 `Solution`，C++ 全部改成 `Code0x_题目名` 的 struct，原结构体/注释说明「提交时改回 Solution」。ACM 题（P3287、CF833B、P2605）保留 `Main` 的角色，改成同名 struct + `main`，main 被 `#ifndef NO_MAIN` 包住，便于 tests.cpp `#define NO_MAIN` 整体 include。
2. **静态数组**：Java 的 `static int[] t = new int[MAXN]` 在 C++ 用 `inline static int t[MAXN]`（C++17 内联静态成员），值初始化自动置零；需要清空时用 `std::fill`。
3. **三处被迫改名（C++ 命名空间规则，不是笔误）**：
   - `Code01_CountOfRangeSum2`：Java 里局部变量 `sum` 与静态方法 `sum(int)` 不同命名空间可共存，C++ 局部变量会遮蔽成员函数 → 局部前缀和改 `preSum`。
   - `Code04_LongestIdealSubsequence`：静态数组 `max` 与查询方法 `max(...)` 冲突 → 数组改 `mx`。
   - `Code02`/`Code05`/`Code06`：`sort` 遮蔽 `std::sort`、`max`/`min` 成员方法与 `std::max`/`std::min` 冲突 → 显式写 `std::sort`/`std::max`/`std::min`；`add` 数组与区间加方法同名 → 改 `addTag`。
4. **数组上限**：以 Java 里的 MAXN/MAXH/MAXK 为准，树状数组/线段树开 4 倍（`MAXN << 2`）；C06 的 dist 是 1e9 级，用 int（1e9 不溢出），比较时不要中间运算溢出。
5. **返回类型**：C02 必须 `long long`（答案可达 1e14）；C01 返回 int（LeetCode 题面保证）。
6. **main 格式**：每题手工 main 用 cin/cout（批量输出可关同步），输入格式按原题（P3287：n k + n 个数；CF833B：n k + arr；P2605：n k + dist[2..n] + fix + range + warranty）。

## 正确性验证

- 编译：7 个 cpp 和 tests.cpp 全部 `g++ -std=c++17 -O2 -Wall` 通过，无 warning。
- 对拍（tests.cpp，`#define NO_MAIN` 后 include 本集全部 cpp）：
  - C01：随机小数据 vs O(n²) 暴力 400 组；C01 两版本互相校验；边界 n=1、全 0、全正、全负、n=2000 暴力、n=1e5 随机游走。
  - C02：随机 vs O(n²) 暴力 400 组；全负（答案取最大单元素）、n=3000 暴力、n=1e5 且 `nums[i]=i` 时答案应为 `n(n-1)/2`、全 1e9。
  - C03：区间枚举暴力与次数向量暴力自洽；两种暴力 vs 正解（n≤8,k≤3）；n=1；全 5000/k=500 时应为 n；n=1e4/k=500 时答案不小于「不修改时的 LNDS」。
  - C04：随机 vs O(n²) 暴力 500 组；k=0、k=25、n=1e5 与 26 数组 DP 互校。
  - C05：随机 vs O(n³k) 暴力 200 组；k=n 时答案 = n；全相同数字；n=35000/k=50 下界检查；k=1 时答案 = 全数组 distinct 数。
  - C06：n≤9 随机子集枚举 vs DP 300 组；n=1、全覆盖、n=12 全排列枚举；n=20000/k=100 且 dist 到 1e9 的边界（答案非负且不超过总 fix/总 warranty）。
- 运行结果：全部 `ok`，最后打印 `all pass`，exit code 0（约 4 秒）。
- 手工样例：C01 `3 / -2 5 1 / -2 3` → 3；C02 `3 / 1 3 2` → 4；C03 `1 2 3` → 1；C04 `abc 2` → 3；C05 `1 1` → 1；C06 `2 1 / 100 / 5 3 / 200 200 / 7 7` → 3。

## 本集小结

本节六道题是同一个思想的六种变体：**DP 的转移集合是「值域区间内的前缀最值」时，把查询/更新交给树状数组（一维/二维）或线段树（单点更新、区间加 + 区间最值）**。

- 题 1 是「计数」：前缀和差分 → 区间内个数 → 树状数组 + 离散化（或归并分治）。
- 题 2 是「值域前缀最大」：条件移项成非降子序列 → 一维树状数组存最大值。
- 题 3 是「二维限制」：区间操作归约成后缀 → 值域 × 次数的二维树状数组。
- 题 4 是「小值域」：26 个字符上直接开线段树。
- 题 5 是「区间加 + 区间最大」：拆成「每新增一个不同数字给一段 j 区间 +1」。
- 题 6 是本节综合：区间覆盖 + 赔偿的区间加 + 线段树取 min，配合「补无穷远村庄把 ≤k 变恰好 k+1」的经典技巧。

真正的难点不在数据结构，而在**把题目的操作/条件转换成「坐标轴上的区间操作」**——这五题每一题的推导重心都在这里；数据结构只是最后一步实现。
