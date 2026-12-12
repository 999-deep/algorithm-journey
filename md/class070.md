# 070【必备】子数组最大累加和问题与扩展-上

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 一维到三维 DP、子数组累加和、LIS、背包，机试核心

本集只讲一件事：**「必须以某个位置结尾」的子数组/子序列 DP**。一条主线从一维推到环形，再推到二维，最后变成一个二分答案。

核心模型只有两个：

- **连续**：`dp[i]` = 以 `i` 结尾的最大累加和 → 最大子数组、最大子矩阵。
- **不连续但不相邻**：`dp[i]` = 前 `i` 个数里随便挑、不挑相邻数的最大累加和 → 打家劫舍全家桶。

一句话记法：**连续看「要不要接上前面」，不相邻看「这一间偷不偷」**。剩下的环形、二维、二分答案都是在这个骨架上套壳。

配套 PPT：`算法讲解070【必备】子数组最大累加和问题与扩展-上.pptx`。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 子数组最大累加和（两版 + 附加问题求端点） | LeetCode 53 | [Code01_MaximumSubarray.cpp](../cpp/class070/Code01_MaximumSubarray.cpp) | LeetCode 函数 `maxSubArray1/2(nums)`；`extra(nums)` 填 `left/right/sum`；demo main 读 `n` + n 个数，输出最大和与 `left right sum` |
| 打家劫舍（两版） | LeetCode 198 | [Code02_HouseRobber.cpp](../cpp/class070/Code02_HouseRobber.cpp) | LeetCode 函数 `rob1/rob2(nums)`；demo main 读 `n` + n 个数 |
| 环形子数组的最大和 | LeetCode 918 | [Code03_MaximumSumCircularSubarray.cpp](../cpp/class070/Code03_MaximumSumCircularSubarray.cpp) | LeetCode 函数 `maxSubarraySumCircular(nums)`；demo main 读 `n` + n 个数 |
| 打家劫舍 II（环形） | LeetCode 213 | [Code04_HouseRobberII.cpp](../cpp/class070/Code04_HouseRobberII.cpp) | LeetCode 函数 `rob(nums)`；demo main 读 `n` + n 个数 |
| 打家劫舍 IV（二分答案 + 贪心） | LeetCode 2560 | [Code05_HouseRobberIV.cpp](../cpp/class070/Code05_HouseRobberIV.cpp) | LeetCode 函数 `minCapability(nums, k)`；demo main 读 `n k` + n 个数 |
| 最大子矩阵（子矩阵最大累加和 + 坐标） | 面试题 17.24 | [Code06_MaximumSubmatrix.cpp](../cpp/class070/Code06_MaximumSubmatrix.cpp) | LeetCode 函数 `getMaxMatrix(grid)` 返回 `[a,b,c,d]`；demo main 读 `n m` + 网格 |
| 对拍 / 边界测试 | — | [tests.cpp](../cpp/class070/tests.cpp) | `#define NO_MAIN` 后 include 本集全部 cpp，暴力对拍 + 1e5 / 200×200 边界 |

约定：原 Java 类名一律保留成同名 `struct`（`Code01_MaximumSubarray` 等），LeetCode 题的注释里写明「提交时把 struct 名改成 `Solution`」；本集 6 题全是 LeetCode 模式（原 java 无 main），demo main 是本仓库为本地自测补的，包在 `#ifndef NO_MAIN` 里。

## 题目1：子数组最大累加和（LeetCode 53）

### 题意

给一个整数数组 `nums`（可正可负），返回**非空**连续子数组的最大累加和。

### 思路推导（沿用原作者顺序）

原作者先给状态定义，再一路压缩：

1. 枚举所有子数组是 O(n²)，而「以 i 结尾」这个限制一加上，状态就只跟 i-1 有关，O(n)。
2. `dp[i]`：**子数组必须以 i 位置的数做结尾**，往左能延伸出来的最大累加和。
   - 注意「必须」二字：这样 `dp[i]` 才能只依赖 `dp[i-1]`，答案才是所有 `dp[i]` 取 max。
3. 转移：到了 i 位置，只有两种选择——把 `nums[i]` 接在「以 i-1 结尾的最优子数组」后面，或者从 `nums[i]` 重新开头：
   ```cpp
   dp[i] = max(nums[i], dp[i - 1] + nums[i]);
   ```
   等价写法是 `dp[i] = nums[i] + max(0, dp[i-1])`——**前面那段是负贡献就扔掉**。
4. 答案 `ans = max(dp[0..n-1])`，不是 `dp[n-1]`（子数组可以在任意位置结束）。初值必须取 `nums[0]` 而不是 0，否则全负数会错。

### 空间压缩

`dp[i]` 只依赖 `dp[i-1]`，一个变量 `pre` 即可，`pre` 的语义变成「以当前 i 结尾的最大累加和」：

```cpp
for (int i = 1, pre = nums[0]; i < n; i++) {
    pre = max(nums[i], pre + nums[i]);
    ans = max(ans, pre);
}
```

时间 O(n)，空间 O(1)。

### 附加问题：同时求出子数组的左右端点

只维护 `pre` 会丢掉「从哪开始」的信息，原作者换了一种等价写法（`extra`）：用 `l` 记当前段的开头，`r` 是扫描指针，`pre >= 0` 就吸收前面的和、不换开头，否则从 `nums[r]` 重新开头并把 `l = r`。每当 `pre` 刷新最大值，就同步记下 `left = l, right = r, sum = pre`。

因为 Java 只能返回一个值，原版把结果塞进三个 `public static` 字段（`left`、`right`、`sum`），C++ 里用 `inline static` 保留了这个接口形状，语义完全一致。

关键片段（完整代码见 [Code01_MaximumSubarray.cpp](../cpp/class070/Code01_MaximumSubarray.cpp)）：

```cpp
if (pre >= 0) {
    pre += nums[r];          // 吸收前面的累加和有利可图，不换开头
} else {
    pre = nums[r];           // 无利可图，换开头
    l = r;
}
```

### 易错点

- `ans` 初值写成 0：全负数数组直接错。
- `pre` 初值写成 0：`extra` 里若用 0 起步，第一个元素是负数时会错误地把空段算进去；原版用 `INT_MIN` 起步，配合 `pre >= 0` 判断正好避开。
- 端点：`left/right` 是闭区间下标，不是长度。

## 题目2：打家劫舍（LeetCode 198）

### 题意

数组里随意选数字，**不能选相邻的两个**，返回能得到的最大累加和。

### 思路推导（沿用原作者顺序）

1. 每个位置就是「偷 / 不偷」两选一，相邻不能同时偷 → 线性 DP。
2. `dp[i]`：`nums[0...i]` 范围上可以随意选数字、但不能选相邻数，能得到的最大累加和。
3. 转移：
   ```cpp
   dp[i] = max(dp[i - 1], max(nums[i], dp[i - 2] + nums[i]));
   ```
   - `dp[i-1]`：不偷 i，答案沿用前缀；
   - `dp[i-2] + nums[i]`：偷 i，那 i-1 必须放弃；
   - `nums[i]`：单独偷 i（`dp[i-2]` 为负时 `dp[i-2]+nums[i]` 还不如只拿 `nums[i]`）。
   第三项经常被省掉，因为 LeetCode 数据里 `nums[i] >= 0`，此时 `dp[i-2] >= 0`，`dp[i-2]+nums[i] >= nums[i]` 恒成立，第三项永远不优。原作者保留它是为了让函数对负值也成立（即求「非空」的最大和）。
4. 边界 `n == 1` 返回 `nums[0]`，`n == 2` 返回 `max(nums[0], nums[1])`。

### 空间压缩

只依赖前两项，两个变量 `prepre / pre` 滚动即可，时间 O(n)、空间 O(1)。

### 易错点

- `dp[1] = max(nums[0], nums[1])` 不能写成 `nums[1]`。
- 压缩时更新顺序：先 `prepre = pre`，再 `pre = cur`，别写反。

## 题目3：环形子数组的最大和（LeetCode 918）

### 题意

`nums` 是环形数组（下标 0 和 n-1 相连），返回环形数组中子数组最大累加和。子数组长度不超过 n。

### 思路推导（沿用原作者顺序）

环形子数组只有两类，分类讨论就拆成一维问题：

1. **不跨越首尾**：就是普通的最大子数组 → `maxsum`。
2. **跨越首尾**：由「一段后缀 + 一段前缀」拼成。它等价于**总和减去中间被挖掉的那一段**，被挖掉的那段是普通子数组，要让它尽量小 → `all - minsum`，其中 `minsum` 是最小子数组和。
3. 所以 `return max(maxsum, all - minsum)`。但有一个坑：**如果整个数组全是负数**，`minsum == all`，此时 `all - minsum == 0` 表示「什么都不选」，而题目要求非空，必须退化成 `maxsum`。原作者的写法正是这个判断：
   ```cpp
   return all == minsum ? maxsum : max(maxsum, all - minsum);
   ```
   注意用 `all == minsum` 判「全负」比 `maxsum < 0` 更稳（全 0 时也成立，此时两个分支答案都是 0）。

### 复杂度

一次扫描同时维护 `maxpre / minpre`，时间 O(n)，空间 O(1)。

### 易错点

- 漏掉「全负」特判，答案会变成 0。
- `minsum` 必须是**非空**最小子数组，`all - minsum` 才有意义。
- 环形子数组不能重复绕圈（长度上限 n），所以只能跨一次。

## 题目4：打家劫舍 II（LeetCode 213）

### 题意

`nums` 是环形数组，随意选数字但不能选相邻（0 和 n-1 也算相邻），返回最大累加和。

### 思路推导（沿用原作者顺序）

环形只多了一条约束：**0 和 n-1 不能同时选**。于是按「0 号选不选」分两种情况，两种情况都退化成线性的 `best`：

1. **不选 0**：剩下 `1..n-1` 是一条链 → `best(nums, 1, n-1)`。
2. **选 0**：那 1 和 n-1 都不能选，中间 `2..n-2` 是链 → `nums[0] + best(nums, 2, n-2)`。
3. 答案取二者较大。`n == 1` 时直接返回 `nums[0]`。

`best(l, r)` 就是题目2的线性版，递归出口写得很细：`l > r` 返回 0（空区间）、`l == r` 返回 `nums[l]`、`l+1 == r` 返回 `max`。转移里 `nums[i] + max(0, prepre)` 的 `max(0, ...)` 让「前面一段一个都不选」成为合法选择，这样 `best` 可以返回空集（0），外层 `nums[0] + best(2, n-2)` 才不会因为中间全是负数而变差。

### 复杂度

两遍线性扫描，时间 O(n)，空间 O(1)。

### 易错点

- 情况 2 的区间是 `2..n-2`，写成 `2..n-1` 就会让 n-1 和 0 相邻被同时选。
- `best` 的 `l > r` 必须返回 0 而不是负无穷——它承担了「允许空集」的语义。

## 题目5：打家劫舍 IV（LeetCode 2560）

### 题意

每间房有 `nums[i]` 的钱，不能偷相邻房屋，至少要偷 `k` 间。窃取能力 = 单间偷到的最大金额，求最小能力值。

### 思路推导（沿用原作者顺序）

1. 「最小能力值」+「能力越大越容易偷够 k 间」= **单调性**，直接二分答案：`l = min(nums), r = max(nums)`，二分能力 `m`。
2. 判定函数：能力为 `ability` 时，**最多**能偷几间？因为只能偷 `nums[i] <= ability` 的房屋，且不能相邻——这就是题目2 的计数版：
   ```cpp
   dp[i] = max(dp[i - 1], (nums[i] <= ability ? 1 : 0) + dp[i - 2]);
   ```
   这里权重全是 0/1，求的是「最多间数」而不是「最大金额」。
3. 若 `mostRob(nums, n, m) >= k`，说明 `m` 可行，`ans = m, r = m - 1`；否则 `l = m + 1`。
4. 原作者接着给了两个优化版本，是本集最漂亮的一步：
   - `mostRob2`：把 dp 压成 `prepre / pre` 两个变量。
   - `mostRob3`：**贪心**——从左往右，只要能偷就偷，偷完立刻跳过下一间，`ans++` 后 `i++`。正确性用交换论证：第一个能偷的房屋 `i`，任何最优解若没偷它，都可以把它换成最优解里最靠左的那间而不减少间数；所以「能偷就偷」不会亏。O(n) 且常数极小。

### 复杂度

二分 `log(max-min)` 轮，每轮 O(n)，总 O(n log V)，空间 O(1)（贪心版）/ O(n)（dp 版）。

### 易错点

- 二分的是**能力值**（值域），不是下标。
- `mostRob3` 里 `i++` 之后再被 `for` 的 `i++` 加一次，才实现了「跳过下一间」，别漏。
- 原版用 `(l + r) / 2`；本题 `nums[i] <= 1e9`，`l + r` 不会溢出 int，但如果数据放大到 `INT_MAX` 附近就应该写成 `l + (r - l) / 2`，cpp 里已在注释标注。
- `k` 最大是 `(n+1)/2`，题目保证有解，所以 `ans` 一定会被赋值。

## 题目6：最大子矩阵（面试题 17.24）

### 题意

给二维 `grid`，找子矩阵最大累加和，返回左上角 `(a,b)` 和右下角 `(c,d)`。

### 思路推导（沿用原作者顺序）

这是题目1 附加问题的二维版，核心是**把二维压成一维**：

1. 枚举子矩阵的上边界 `up` 和下边界 `down`（O(n²) 对）。
2. 固定 `up/down` 后，把每一列在 `[up, down]` 行上的和压成一个一维数组 `nums[0..m-1]`（`up` 变化时清空，`down` 往下走时逐行累加，避免每次重算）。
3. 在 `nums` 上跑题目1 的附加问题：一边 Kadane 一边记录这一维上的 `l`（左列）和 `r`（右列），刷新最大值时把 `(up, l, down, r)` 四个坐标一起记下来。
4. 原作者注释写得很明确：**行、列规模都是 n 时 O(n³) 已经是最优解**（子矩阵有 O(n⁴) 个，但不需要逐个枚举）。

行/列不等时复杂度是 O(n²·m)（n 行 m 列），空间 O(m)。

### 易错点

- `up` 每换一次必须把 `nums` 清零（Java 的 `Arrays.fill`，C++ 的 `fill`）。
- `pre` 用 `INT_MIN` 起步，靠 `pre >= 0` 判断换不换开头，逻辑和题目1 完全一致。
- 只有 `pre > max` 时才更新四个坐标，`>=` 也行（题目允许多解），但要保证坐标和值同源。
- LeetCode 的返回是 `[a, b, c, d]`，顺序是左上行列、右下行列，别和 `[a,c,b,d]` 搞混。

## C++ 移植要点

- **类名 / 方法名 / 变量名全保留**：`maxSubArray1`、`extra`、`mostRob3`、`getMaxMatrix` 一个没改，方便和原 java 对照。
- **`Integer.MIN_VALUE` → `INT_MIN`**：`<climits>` 由 `<bits/stdc++.h>` 带进来。注意 `extra` / `getMaxMatrix` 里 `pre` 初值是 `INT_MIN`，第一次循环一定走「换开头」分支，不会发生 `INT_MIN + nums[r]` 的溢出，这点和 Java 行为一致。
- **`int` 宽度一致**：Java `int` 和 C++ `int` 都是 32 位补码，所以「累加和不超过 int」的假设可以直接搬。但**最大子矩阵**在极端数据（200×200 全 1e5）下结果约 4e9，原版用 `int` 会溢出——这是原实现的固有假设，LeetCode 实际数据不会触发；cpp 里保持 `int` 与原版一致，若要用满值域应把 `maxv` 和 `pre` 换成 `long long`。
- **`int[]` 参数 → `vector<int>&`**：LeetCode 的 C++ 签名本来就是 `vector<int>&`，所以直接对齐；不要传值，否则每轮拷贝。
- **`int[][]` → `vector<vector<int>>`**，`grid.size()` / `grid[0].size()` 对应 `grid.length` / `grid[0].length`。
- **`new int[]{a,b,c,d}` → `return { a, b, c, d };`**，`vector<int>` 支持初始化列表。
- **`Arrays.fill(nums, 0)` → `fill(nums.begin(), nums.end(), 0)`**。
- **类内静态字段**（`left/right/sum`）用 `inline static` 定义，C++17 起不需要类外再写一遍定义。
- **方法全部 `static`**：原 java 是 `public static`，C++ 保持静态，LeetCode 提交时把 `struct` 改名 `Solution` 即可（静态成员函数也能被 LeetCode 的调用器直接调用）。
- **每个 cpp 的 `main` 都包在 `#ifndef NO_MAIN` 里**，`tests.cpp` 用 `#define NO_MAIN` 后 include 全部 cpp，不会有多重 `main` 冲突。

## 正确性验证

[tests.cpp](../cpp/class070/tests.cpp) 实际跑了（`g++ -std=c++17 -O2 -Wall` 零 warning，输出 `checks = 20329` / `all pass`）：

1. **最大子数组**：3000 组随机（n ≤ 60，值域 [-20,20]），`maxSubArray1`、`maxSubArray2` 与 O(n²) 暴力三方对齐；每组还验证 `extra` 返回的 `[left,right]` 合法、区间真实和等于 `sum`、且 `sum` 等于暴力最大值。
2. **最大子数组边界**：n = 1e5 交替 ±1e4（答案 1e4）、全 -1e4（答案 -1e4）、全 1e4（答案 1e9，正好卡在 int 内），并检查 `extra` 全正时返回 `[0, 99999]`。
3. **打家劫舍 I**：2000 组随机（n ≤ 12），与「枚举所有非空、不相邻子集」的暴力对齐；1e5 规模两版互相对拍；n = 1、n = 2 单点验证。
4. **环形最大和**：3000 组随机（n ≤ 10，含负数），与「枚举所有起点 × 所有长度」的环形暴力对齐；1e5 随机数据用独立实现（Kadane 求 `maxsub` + 前缀和求非空 `minsub` + `total - minsub` 判定）交叉验证；全正、全负、n = 1 边界。
5. **打家劫舍 II**：2000 组随机（n ∈ [2,12]），与「枚举环形不相邻非空子集」暴力对齐；n = 1/2/3 单点；1e5 个 1 的答案必须是 50000（`ceil(n/2)`）。
6. **打家劫舍 IV**：1500 组随机（n ≤ 11），与「枚举候选能力 + 模板枚举计数」的暴力对齐；1e5 规模用 `mostRob3` 验证 `ans` 可行、用 `mostRob2` 验证贪心与 dp 一致、再用「比 ans 小的最大候选值不可行」验证最小性；n = 1 单点。
7. **最大子矩阵**：800 组随机小网格（≤ 7×7，含负数），与 O(n⁴) 枚举所有子矩阵的暴力对齐，并验证返回坐标合法、坐标对应矩形的和等于暴力最大值；200×200 随机网格与「列前缀 + Kadane」的独立实现交叉验证；全负网格（只有一个 -1）必须返回该单元素。

## 本集小结

| 题 | 状态定义 | 转移要点 | 复杂度 |
| --- | --- | --- | --- |
| 最大子数组 | 以 i 结尾的最大和 | `max(nums[i], dp[i-1]+nums[i])` | O(n) / O(1) |
| 打家劫舍 | 前缀上不相邻的最大和 | `max(dp[i-1], dp[i-2]+nums[i])` | O(n) / O(1) |
| 环形最大和 | 最大子数组 + 最小子数组 | `max(maxsum, all-minsum)`，全负退化 | O(n) / O(1) |
| 打家劫舍 II | 线性 `best(l,r)` | 按「0 选不选」拆两段 | O(n) / O(1) |
| 打家劫舍 IV | 能力二分 + 最多间数 | `dp` 计数，或「能偷就偷」贪心 | O(n log V) / O(1) |
| 最大子矩阵 | 枚举行对压成一维 | 一维最大子数组 + 记端点 | O(n²m) / O(m) |

三条可以带走的经验：

1. **「必须以 i 结尾」是把 O(n²) 枚举压成 O(n) 的钥匙**，代价是答案要单独取 max。
2. **环形的标准套路是「按首元素选不选分类」**，分类后每一类都是线性问题；跨首尾那种则用「总和 - 最小段」。
3. **看到「最小化某个最大/最大值」先想二分答案**，判定函数往往就是这个专题里的朴素 DP，而它常常还能再贪心降一个档次（`mostRob1 → mostRob3`）。