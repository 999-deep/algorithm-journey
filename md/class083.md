# 083【必备】动态规划中用观察优化枚举的技巧-下

> 视频：[算法讲解083（B站 · 左程云）](https://www.bilibili.com/video/BV1pN41157uX)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 区间 DP、树形 DP、状压 DP、数位 DP、DP 优化枚举，是蓝桥 A 组国赛的门槛，机试很少考这么深

**本集解决什么**：上一集（082）靠「严格位置依赖」的空间感把枚举砍掉一维；这一集砍的是**转移方程里那层循环**。PPT 把它分成两条线：题目 1、2 是**观察并优化转移方程**（把求和递推成滚动窗口），题目 3、4 是**观察并设计高效的查询结构**（把「找最后一个兼容位置」「转向最近同字符」预存成有序表再二分）。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解066 ~ 讲解081 - 动态规划基础；讲解082 - 动态规划中用观察优化枚举的技巧-上」。066~081 那条线是 dp 地基（记忆化搜索 → 从暴力递归推转移方程 → 空间压缩 → 单调性优化），[082 上集](../notes/class082.html) 立的是「先有严格位置依赖、再观察优化」的套路。本集套路完全一样，只是被优化的对象从「枚举的层数」换成了「求和的代价」和「找位置的代价」。

## 题目目录

- [规划兼职工作（LeetCode 1235）](#p1)
- [K 个逆序对数组（LeetCode 629）](#p2)
- [自由之路（LeetCode 514）](#p3)
- [子数组累加和 ≤ K 的最长长度（牛客）](#p4)

**文件**：四题各一个实现文件 [Code01_MaximumProfitInJobScheduling.cpp](../cpp/class083/Code01_MaximumProfitInJobScheduling.cpp)、[Code02_KInversePairsArray.cpp](../cpp/class083/Code02_KInversePairsArray.cpp)、[Code03_FreedomTrail.cpp](../cpp/class083/Code03_FreedomTrail.cpp)、[Code04_LongestSubarraySumNoMoreK.cpp](../cpp/class083/Code04_LongestSubarraySumNoMoreK.cpp)；对拍在 [tests.cpp](../cpp/class083/tests.cpp)。

---

## 一、规划兼职工作（LeetCode 1235）

**关键观察**：把工作按结束时间升序排，第 i 个工作能接的只有「结束时间 ≤ 它开始时间」的那一批——排序之后这批人一定是**一段前缀**。于是 dp[i]（前 i+1 个工作的最大收益）只有两条来源：不选第 i 个，抄 dp[i-1]；选第 i 个，在它前面接上「兼容前缀」的最优值。

**关键一步**：`find(i, start)` 二分出兼容前缀的最右下标，转移就变成 O(1)。能只取最右那一个，靠的是 dp **单调不降**（`dp[i] = max(选, dp[i-1])`），所以不必回头枚举每一个兼容的 j。

```cpp
dp[0] = jobs[0][2];
for (int i = 1; i < n; i++) {
    int start = jobs[i][0];
    dp[i] = jobs[i][2];
    if (jobs[0][1] <= start)              // 先确认「至少有一个能接」
        dp[i] += dp[find(i - 1, start)];
    dp[i] = max(dp[i], dp[i - 1]);
}
```

`find` 返回「结束时间 ≤ start 的最右下标」，一个都没有时返回 0——所以外面那句 `jobs[0][1] <= start` 不能省，否则会把不兼容的 dp[0] 白加进来。

**边界与易错**：
- `find` 返回下标、找不到返回 0，不是返回 -1，少判一次就把第一个工作算进去了。
- 排序改变了下标含义，别拿原始输入顺序去索引。
- C++ 的 `int jobs[MAXN][3]` 不能直接 `sort`（内建数组不可赋值），要换 `array<int, 3>` + lambda；移植时第一个撞的就是这里。
- 收益和最大 5×10^4 × 10^4 = 5×10^8，`int` 够；但别把时间戳乘起来。

**自测**：LC 示例 `[1,3,50] [2,4,10] [3,5,40] [3,6,70]` 应得 120（1-3 和 3-6）。首尾相接的 `{0,2,4}`、`{2,4,6}` 应得 10——`end == start` 允许衔接，是「≤」不是「<」的分水岭。

**复杂度**：排序 O(n log n)，每个 i 一次二分 → 时间 O(n log n)，空间 O(n)。暴力枚举兼容项是 O(n²)，n = 5×10^4 直接超时。

---

## 二、K 个逆序对数组（LeetCode 629）

**关键观察**：从 1..i-1 的排列造 1..i 的排列，只要把 i 插进去。插在倒数第 p 个位置，恰好新增 p 个逆序对（i 比它后面每个数都大）。所以

```cpp
dp[i][j] = sum(dp[i-1][j-p]),  p = 0 .. min(i-1, j)
```

——右边是一个**窗口求和**。

**关键一步**：dp[i][j] 和 dp[i][j-1] 的窗口只差进出一个元素，于是一个 `window` 变量随 j 滚动就能把内层求和整个压掉：j 变大时加进 dp[i-1][j]，j ≥ i 时把滑出去的 dp[i-1][j-i] 减掉。

```cpp
long long window = 1;                    // j = 0 时窗口里只有 dp[i-1][0] = 1
for (int j = 0; j < k; j++) {
    if (i > j) window = (window + dp[i-1][j]) % MOD;                      // 窗口还没满
    else       window = ((window + dp[i-1][j]) % MOD - dp[i-1][j-i] + MOD) % MOD;
    dp[i][j] = window;
}
```

**边界与易错**：
- 减法必须 `+ MOD` 再取模，否则中间值变负，后面全错。
- `dp[i][0] = 1`、`dp[0][0] = 1`（逆序对为 0 只有升序一种）。
- 窗口初值 1 对应 dp[i-1][0]，不是 dp[i][0]。
- k 超过 i(i-1)/2 时答案是 0，递推会自动归零，不用特判。
- `window` 用 long long 存中间值，别在 int 上连加连减。

**自测**：n = 3 的 6 个排列逆序对数是 0,1,1,2,2,3，所以 k=0 → 1、k=1 → 2、k=2 → 2、k=3 → 1；n=1、k=3 → 0。

**复杂度**：优化后 O(nk) 时间、O(nk) 空间（滚动可降到 O(k)）；朴素三重循环是 O(n·k·min(n,k))。

---

## 三、自由之路（LeetCode 514）

**关键观察**：人停在环上某处，下一步要按的字符是固定的。状态就是（钥匙串扫到 j，环上站在 i）：ring[i] 正好是 key[j] 时白给一步；否则只有「转」这个动作，转完再看要不要按。

**关键一步**：把每个字符在环上的位置预存成升序表 `where[c]`。于是「顺时针最近的 c」= 表里第一个 > i（`upper_bound`），「逆时针最近的 c」= 表里最后一个 < i（`lower_bound` 退一格）。距离按环算，不是 `abs`。

```cpp
int clock(int i, char c)        { /* where[c] 里第一个 > i，找不到回 where[c][0] */ }
int counterClock(int i, char c) { /* where[c] 里最后一个 < i，找不到回 where[c][size-1] */ }

int f(int i, int j) {
    if (j == m) return 0;
    if (ring[i] == key[j]) return 1 + f(i, j + 1);
    int j1 = clock(i, key[j]), j2 = counterClock(i, key[j]);
    int d1 = j1 > i ? j1 - i : n - i + j1;      // 顺时针绕过去
    int d2 = i > j2 ? i - j2 : i + n - j2;      // 逆时针绕过去
    return min(d1 + f(j1, j), d2 + f(j2, j));   // 转到位置，键还没按
}
```

递归传 `(jump, j)` 而不是 `(jump, j+1)`：人转过去了，这个键还没按。

**边界与易错**：
- 转完还是 j——写成 j+1 就少算一次按键，答案偏小。
- 相等分支要放在转向之前，否则会白绕一圈。
- 题目保证 key 的字符都在 ring 里，所以二分找不到时回绕到首/尾是对的，不是越界。
- 环的距离别写成 `abs(i - jump)`，那是直线距离。
- 记忆化按 (i, j) 开，n·m ≤ 100×100。

**自测**：`ring = "godding", key = "gd"` 应得 4（按 g 一步，从 g 顺时针两格到 d，再按一步）。`ring = "abc", key = "abc"` 应得 5。

**复杂度**：状态 n·m 个，每个一次二分 O(log n) → 时间 O(n·m·log n)，空间 O(n·m)。

---

## 四、子数组累加和 ≤ K 的最长长度（牛客）

**关键观察**：数组有负数，窗口和不单调，双指针**不成立**——左边缩一格，右边可能得退好几格。但可以从右往左预处理：`minSums[i]` 是从 i 出发一段「最小和」的贪心段（只要下一段的 minSums 是负的就并进来），`minSumEnds[i]` 记它的终点。

**关键一步**：把「以 i 开头、和 ≤ K 的最长段」拆成两半——前面是若干整段 minSums 拼起来（每段都取最小和，拼上去只会更小，所以拼得动），最后再拼一节不超 K 的残段。i 右移一位时整段减掉 nums[i]，于是总代价 O(n)。

```cpp
for (int i = 0, end = 0; i < n; i++) {
    long long sum = 0;                                  // 注意：这一轮从头拼
    while (end < n && sum + minSums[end] <= k) {
        sum += minSums[end];
        end = minSumEnds[end] + 1;                       // 整段跨过去
    }
    if (end > i) { ans = max(ans, end - i); sum -= nums[i]; }
    else end = i + 1;                                    // 连自己都超 K
}
```

同一观察的另一版查询结构是 `compute1`：前缀和单调不减化后二分第一个 ≥ `sum - k` 的位置，O(n log n)，专门用来对拍。

**边界与易错**：
- 数组长度到 1e5（MAXN = 100001）、元素是 int 范围，累加和必然溢出 int，一律 long long（原 Java 用 int 只是碰巧没炸）。
- k 可以是任意整数（含负），别默认 ≥ 0。
- 连「i 自己一段」都超 K 时 `end` 停在原地，必须手动拖到 i+1，否则死循环。
- `sum` 是 while 里真拼出来的和，跳出后减 nums[i] 是给下一轮用的，别在外面重新置 0 又忘了对齐。

**自测**：`{4, -3, -2, 1, 5}, k = 2` 应得 4（4-3-2+1 = 0）。`{1}, k = 1` 应得 1。全正 `{1,2,3,4,5}, k = 6` 应得 3。`{1, -1}, k = 0` 应得 2。

**复杂度**：`compute2` 均摊 O(n)（end 只前进不后退），`compute1` O(n log n)；空间 O(n)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 二维内建数组排序 | Java 的 `int[][]` 能塞进 `Arrays.sort` 配比较器，C++ 的 `int[N][3]` 不能 sort，换 `array<int,3>` + lambda |
| 比较器写法 | Java 里 `x[1] - y[1]` 靠 int，别指望它不溢出；C++ 直接用 `a < b` 更稳 |
| 大数组声明 | 用 `inline static` 全局，避免每轮构造；LeetCode 多测时尤其省 |
| 溢出 | 题目 2 的窗口、题目 4 的累加和都必须 long long |
| 快读 | 题目 4 数据量大用 fread 快读；搬到 LeetCode 版可删 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：四题 + `tests.cpp` 逐个 `g++ -std=c++17 -O2 -Wall`，全部 0 error、0 warning。
- main 本次实跑输出：
  - Code01：LC 示例 → `120`；`{0,2,4}/{2,4,6}` → `10`。
  - Code02：`n=3,k=1` → `2` / `2`（两版一致）；`n=3,k=0` → `1`；`n=3,k=2` → `2`；`n=3,k=3` → `1`；`n=1,k=3` → `0`。
  - Code03：`godding gd` → `4`；`abc abc` → `5`。
  - Code04：`{4,-3,-2,1,5}, k=2` → `4`；`{1}, k=1` → `1`；`{1,2,3,4,5}, k=6` → `3`；`{1,-1}, k=0` → `2`。
- `tests.cpp` 本次实跑：`checks total = 13610`，`all pass`（Code01 3016 项、Code02 6065 项、Code03 7571 项，其中 Code03 有 2050755 组小数据穷举；Code04 走 compute1/compute2 互相对拍）。
- 记录：旧版笔记里说 `{0,2,4}/{2,4,6}` 必须等于 3，实测是 10——两段首尾相接可以同时选，笔记已按「≤」改正。

</details>
