# 046【必备】构建前缀信息的技巧-解决子数组相关问题

> 视频：[算法讲解046（B站 · 左程云）](https://www.bilibili.com/video/BV1Sj411q7fi)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：把「子数组和」类问题统一成一个动作——先写 `P[r+1] - P[l] = 目标`，再把右端当已知、左端当未知，问题就退化成「在前面出现过的前缀信息里查一个值」。七个文件只差一件事：**前缀信息里存什么、查什么**（存位置还是次数、存最早还是最晚）。

**先学什么**：PPT 第 1 页原话是「前置知识 : 讲解026-哈希表的用法」，对应 [026 哈希表、有序表和比较器的用法](../notes/class026.html)。本集七题里有五题靠哈希表把 `O(n²)` 压成 `O(n)`，所以哈希表的增删查代价要先心里有数。

**PPT 压成的一句话**：构建某个前缀信息**最早出现、最晚出现、出现次数**等，是很常见的技巧——本集七题就是这句话的七个实例：

| PPT 原话（题目几） | 对应的前缀信息 |
| --- | --- |
| 题目1：构建前缀和数组，快速解决子数组范围求和 | `sum[i]` 数组本体 |
| 题目2：构建前缀和最早出现的位置，求最长子数组 | 值 → 最早下标 |
| 题目3：构建前缀和出现的次数，求子数组数量 | 值 → 计数 |
| 题目4：前缀和最早出现的位置，正负数个数相等的最长子数组 | 值 → 最早下标（数组先编码成 ±1/0） |
| 题目5：前缀和最早出现的位置，表现良好的最长时间段 | 值 → 最早下标（±1 步长） |
| 题目6：前缀和余数最晚出现的位置，移除最短子数组使剩余和能被 p 整除 | 余数 → 最晚下标（求最短！） |
| 题目7：前缀奇偶状态最早出现的位置，每个元音偶数次的最长子串 | 状态 → 最早下标 |

## 题目目录

- [区域和检索 - 数组不可变（LeetCode 303）](#p1)
- [累加和为 aim 的最长子数组（牛客）](#p2)
- [和为 K 的子数组（LeetCode 560）](#p3)
- [正数与负数个数相等的最长子数组（牛客）](#p4)
- [表现良好的最长时间段（LeetCode 1124）](#p5)
- [使数组和能被 P 整除（LeetCode 1590）](#p6)
- [每个元音包含偶数次的最长子字符串（LeetCode 1371）](#p7)

**文件**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_PrefixSumArray.cpp](../cpp/class046/Code01_PrefixSumArray.cpp) | [LeetCode 303](https://leetcode.cn/problems/range-sum-query-immutable/) | LeetCode；类 `NumArray`（构造 + `sumRange`） |
| [Code02_LongestSubarraySumEqualsAim.cpp](../cpp/class046/Code02_LongestSubarraySumEqualsAim.cpp) | [牛客](https://www.nowcoder.com/practice/36fb0fd3c656480c92b569258a1223d5) | ACM，循环读 `n aim` + `n` 个数到 EOF |
| [Code03_NumberOfSubarraySumEqualsAim.cpp](../cpp/class046/Code03_NumberOfSubarraySumEqualsAim.cpp) | [LeetCode 560](https://leetcode.cn/problems/subarray-sum-equals-k/) | LeetCode `subarraySum(nums, aim)` |
| [Code04_PositivesEqualsNegtivesLongestSubarray.cpp](../cpp/class046/Code04_PositivesEqualsNegtivesLongestSubarray.cpp) | [牛客](https://www.nowcoder.com/practice/545544c060804eceaed0bb84fcd992fb) | ACM，读 `n` + `n` 个数到 EOF |
| [Code05_LongestWellPerformingInterval.cpp](../cpp/class046/Code05_LongestWellPerformingInterval.cpp) | [LeetCode 1124](https://leetcode.cn/problems/longest-well-performing-interval/) | LeetCode `longestWPI(hours)` |
| [Code06_MakeSumDivisibleByP.cpp](../cpp/class046/Code06_MakeSumDivisibleByP.cpp) | [LeetCode 1590](https://leetcode.cn/problems/make-sum-divisible-by-p/) | LeetCode `minSubarray(nums, p)` |
| [Code07_EvenCountsLongestSubarray.cpp](../cpp/class046/Code07_EvenCountsLongestSubarray.cpp) | [LeetCode 1371](https://leetcode.cn/problems/find-the-longest-substring-containing-vowels-in-even-counts/) | LeetCode `findTheLongestSubstring(s)` |
| [tests.cpp](../cpp/class046/tests.cpp) | — | `#define NO_MAIN` 后 include 全部，七题各自对拍 |

---

## 一、Code01：区域和检索 - 数组不可变（LeetCode 303）

**关键观察**：数组构造后不再变、查询却很多，这就是「预处理一次、查询无数次」的典型场景。预处理只需一次 `O(n)` 的累加。

**状态与不变量**：`sum[i]` = **前 `i` 个**元素的和（`nums[0..i-1]`），`i` 取 `0..n`，`sum[0] = 0` 代表空前缀。表长 `n+1` 不是 `n`。

**关键一步**：

```cpp
sum[i] = sum[i - 1] + nums[i - 1];   // 构造，注意右边是 nums[i-1]
return sum[right + 1] - sum[left];   // 查询
```

多存一个 0 位的唯一目的，是让 `left == 0` 时上式照样成立、查询里零分支。**后面六题每个 map 初始化塞进去的那个 `0`，都是这个 `sum[0]` 换了个壳。**

**边界与易错**：两个下标别写反，也别漏 `+1`；`sum` 用 `int` 时要求 `n × max|nums[i]| < 2³¹`，换题必须重新算这个上界。

**自测**：`nums = {1,2,3,4,5}`，`sumRange(0,2) = 6`、`sumRange(1,3) = 9`、`sumRange(4,4) = 5`（本次已运行）。`sumRange` 少了 `+1` 会得到 `3 / 6 / 1`，一眼能看出来。

**复杂度**：构造 `O(n)`，单次查询 `O(1)`，空间 `O(n)`。

---

## 二、Code02：累加和为 aim 的最长子数组（牛客）

**关键观察**：元素**可正、可负、可 0**，所以滑动窗口直接失效——右指针右移窗口和不一定变大，左指针右移也不一定变小，单调性没了。**这题只能靠前缀信息，不能靠窗口。**

**状态与不变量**：`P[i]` = 前 `i` 项和；`map[值] = 该前缀值最早出现的下标`。扫描到 `i` 时，map 里只装 `P[0..i]`（也就是「已经处理完的」前缀）。

**关键一步**：

```
P[r+1] - P[l] = aim   ⟺   P[l] = P[r+1] - aim
```

固定右端 `r`，问题从「枚举左右端点」变成「查一个特定前缀值在不在 map 里」。要最长就得 `l` 最小，所以 map 里同一前缀值只留**最早**那一次。

**为什么是这两行顺序**：

```cpp
sum += arr[i];
if (map.count(sum - aim)) ans = max(ans, i - map[sum - aim]);  // ① 先查
if (!map.count(sum)) map[sum] = i;                             // ② 后放，且不覆盖
```

①必须先于②：否则 `aim == 0` 时会查到自己的位置，把空子数组算成长度 0 的候选，还会污染「最早位置」。

**`map[0] = -1` 的作用**：空前缀记为位置 `-1`，于是子数组正好从下标 0 开始时 `i - (-1) = i+1`，不用特判。漏了这一行，所有「从头开始」的答案全丢。

**边界与易错**：

- 多组数据的 `map.clear()` 必须放在 `compute()` 第一行（原 java 就是），漏了会串组。
- 「最早出现」写成「最新出现」，最长直接退化成最短。
- `sum` 沿用 `int`，需要元素量级保证总和不出 `2³¹`。

**自测**：`5 3 / 1 2 3 4 5` → `2`（只有 `3` 或 `1 2`）；`3 0 / 0 0 0` → `3`（本次均已运行）。第二组专抓「先放后查」：先放的话 `aim=0` 每步都查到自身，答案是 0。

**复杂度**：时间 `O(n)`，空间 `O(不同前缀和个数) ≤ O(n)`。

---

## 三、Code03：和为 K 的子数组（LeetCode 560）

**关键观察**：模型和 Code02 一模一样，只是问的东西从「最长」变成「有几个」——于是每个满足条件的 `l` 都要计数，map 的值从「最早位置」换成「出现次数」。

**关键一步**：

```cpp
map[0] = 1;                                  // 空前缀已经出现过 1 次
sum += nums[i];
ans += map.count(sum - aim) ? map[sum - aim] : 0;   // 先查
map[sum] = (map.count(sum) ? map[sum] : 0) + 1;     // 后加
```

**为什么 `map[0] = 1` 而不是 `-1`**：这里要的是次数不是位置，`sum == aim` 时需要「`P[l] = 0` 出现过 1 次」来贡献这一个答案。

**为什么仍然先查后加**：`aim == 0` 时先加会把当前位置自己算进去，等于把空子数组当合法答案，每个位置多算 1。**这和 Code02 是同一条纪律：map 里只能有 `i` 之前的前缀。**

**边界与易错**：

- 答案规模：`n = 2×10⁴` 时最坏 `n(n+1)/2 ≈ 2×10⁸`，仍在 `int` 内（LeetCode 560 保证答案在 `int` 范围）；数据放大就得换 `long long`。
- 全 0 数组配 `aim = 0`，答案是 `n(n+1)/2`，是个很好用的自检点。

**自测**：`{1,1,1}, aim=2` → `2`；`{1,2,3}, aim=3` → `2`（本次均已运行）。`tests.cpp` 里 2000 个 0 配 `aim=0` 得 `2001000`，专门验证计数不丢不重。

**复杂度**：时间 `O(n)`，空间 `O(不同前缀和个数)`。

---

## 四、Code04：正数与负数个数相等的最长子数组（牛客）

**关键观察**：直接在原值上数正负个数很别扭（元素大小任意）。作者在读入时就把数组改写成符号：

```cpp
arr[i] = num != 0 ? (num > 0 ? 1 : -1) : 0;
```

改写后子数组里正数 `p` 个、负数 `q` 个、0 有 `z` 个，区间和 `= p - q`，于是

```
p == q   ⟺   区间和 == 0
```

0 乘 0 天然不参与等式，正好对上「0 既不是正数也不是负数」。**这一步是本题全部难点，剩下就是 `aim = 0` 的 Code02。**

**状态与不变量**：`map[前缀和] = 最早位置`；前缀和落在 `[-n, n]`，最多 `2n+1` 种取值。

**关键一步**：`P[r+1] - P[l] = 0 ⟺ P[l] = P[r+1]`，即「同一个前缀和出现两次，中间那段和为 0」。原 java 写成 `if/else`：

```cpp
if (map.count(sum)) ans = max(ans, i - map[sum]);  // 见过就更新，不覆盖位置
else map[sum] = i;                                 // 没见过才记
```

这与 Code02 的「先查后放」等价，只是把两个 `if` 合并成了一个 `if/else`。

**边界与易错**：0 必须映射成 0（写成 `num > 0 ? 1 : -1` 就把 0 当负数了，答案直接错）；`map[0] = -1` 同样不能少；全 0 数组任意区间都满足，答案是 `n`。

**自测**：`6 / 1 -1 0 2 -3 4` → `5`（编码后为 `1 -1 0 1 -1 1`，去掉首位后 `-1 0 1 -1 1` 正负各 2）；`4 / 0 0 0 0` → `4`（本次均已运行）。后者专抓「0 被当成负数」。

**复杂度**：时间 `O(n)`，空间 `O(n)`。

---

## 五、Code05：表现良好的最长时间段（LeetCode 1124）

**关键观察**：`hours[i] > 8` 记 `+1`，否则记 `-1`。于是「劳累天数严格多于不劳累」= 区间和 `> 0`：

```
区间 (l, r] 合法  ⟺  P[r] - P[l] > 0  ⟺  P[l] < P[r]
```

**关键一步**（为什么只查 `P[r] - 1`）：

- `P[r] > 0`：取 `l = -1`（空前缀）就合法，且长度 `i+1` 是以 `i` 结尾能取到的最长，直接 `ans = i + 1` 覆盖。
- `P[r] ≤ 0`：要找最小的 `l` 使 `P[l] < P[r]`。**因为前缀每次只变 ±1**，值 `P[r]-1` 在 `0..r` 之间一定出现过，而「`P[r]-1` 第一次出现的位置」就是那个最小 `l`——假设存在更靠左的 `l'` 也满足 `P[l'] ≤ P[r]-1`，从 `l'` 走到 `r` 必然首次抵达 `P[r]-1`，那个位置只能等于首次出现位置，且不小于 `l'`，于是 `l'` 并不更靠左。所以查一个值就够，不用查「所有更小的前缀」。

```cpp
if (sum > 0) ans = i + 1;
else if (map.count(sum - 1)) ans = max(ans, i - map[sum - 1]);
if (!map.count(sum)) map[sum] = i;   // 仍只记最早
```

**边界与易错**：

- 判据是 `> 8`，8 小时算「不劳累」。`{8,9}` 答案是 1，不是 2。
- `sum > 0` 分支不能删掉只留 `sum-1`：`sum-1` 有可能从未出现过（前缀一路涨的时候），删了就漏掉整段答案。
- 查询仍在插入之前，map 仍只记首次。

**自测**：`{9,9,6,0,6,6,9}` → `3`（本次已运行）；`{8,9}` → `1`、`{9,9}` → `2`（`tests.cpp` 内验证）。第一组专抓把 `> 8` 写成 `>= 8`：那样答案是 4。

**复杂度**：时间 `O(n)`，空间 `O(不同前缀和)`。

---

## 六、Code06：使数组和能被 P 整除（LeetCode 1590）

**关键观察**：设总和余数 `mod = (∑nums) % p`。移除 `[l, r]` 后要求

```
(total - sum(l..r)) % p == 0   ⟺   sum(l..r) % p == mod
```

于是问题变成「找最短的子数组，其和对 `p` 的余数等于 `mod`」。`mod == 0` 时不用移除，直接返回 0。

**关键一步**：求**最短**就要 `l` 尽量靠右，所以 map 存每个余数**最晚**出现的位置（和 Code02 正好相反），并且**无条件覆盖**成最新位置：

```cpp
cur = (cur + nums[i]) % p;
find = cur >= mod ? (cur - mod) : (cur + p - mod);  // 等价 (cur - mod + p) % p，少一次除法
if (map.count(find)) ans = min(ans, i - map[find]);
map[cur] = i;      // 注意：没有 if，直接覆盖
```

`find` 用三元式而不是 `%`，是因为 `cur - mod` 可能为负，C++/Java 的 `%` 都向零截断、负余数还是负的。

**一个能省掉判空的不变式**：最后一次循环 `i = n-1` 时 `cur == mod`，于是 `find == 0`；而 `0` 一定在 map 里（初始的 `-1`，或被某个余数为 0 的前缀覆盖）。所以 `ans` **一定被赋过值**，不会留着 `INT_MAX` 出去。判定只需 `ans == n ? -1 : ans`。

**边界与易错**：

- `mod == 0` 必须提前返回 0。
- 移掉整段不允许，所以 `ans == n` 要返回 `-1`。
- `ans` 初值是 `INT_MAX`（求最小），不是 0。
- map 必须**无条件覆盖**；写成 `if (!map.count(cur)) map[cur] = i;` 就变成「最早位置」，最短退化成最长。
- `cur + nums[i]` 的中间值上界 `p + 10⁹ < 2³¹`（按原题 `nums[i], p ≤ 10⁹`），`int` 刚好够；放宽 `p` 就得换 `long long`。

**自测**：`{3,1,4,2}, p=6` → `1`（删掉 4）；`{6,3,5,2}, p=9` → `2`（删 `6 3` 或 `5 2`）；`{1,2,3}, p=3` → `0`（本次均已运行）。第二组专抓「存最早 vs 存最晚」：存最早会得 3。

**复杂度**：时间 `O(n)`，空间 `O(min(n, p))`。

---

## 七、Code07：每个元音包含偶数次的最长子字符串（LeetCode 1371）

**关键观察**：只关心每个元音的**奇偶**，不关心次数。五个元音各占一位：

```
bit0=a, bit1=e, bit2=i, bit3=o, bit4=u    1 表示奇数次，0 表示偶数次
```

状态只有 `2⁵ = 32` 种，所以这里不用哈希表，直接用 `int map[32]`。

**状态与不变量**：`status` = 扫到当前位置为止各元音的奇偶性。子串 `s[l..r]` 里某元音出现偶数次 ⟺ `r` 时刻与 `l-1` 时刻该位相同。五个元音同时满足就是 `status[r] == status[l-1]`——**又是一次「同一个前缀值出现两次」，同一状态最早出现位置到当前的距离就是以当前位置结尾的最长合法子串。**

**关键一步**：

```cpp
m = move(s[i]);
if (m != -1) status ^= 1 << m;          // 元音：翻转对应位；非元音：状态不变
if (map[status] != -2) ans = max(ans, i - map[status]);
else map[status] = i;
```

**`-2` 与 `-1` 为什么要分开**：`-1` 是空前缀（状态 0）的位置，`-2` 才是「这个状态从没出现过」。混用 `-1` 会让 `i - (-1) = i+1` 变成一个凭空的答案。

**边界与易错**：

- 非元音字符不能 `continue`：状态不变，但答案该更新还得更新（这一位字符本身可以延长子串）。
- 数组大小 32，不是 26。
- 只认小写 `aeiou`，大写元音不算（`move` 的 `default` 返回 `-1`）。
- 返回的是差值 `i - map[status]`，天然就是长度（map 存的是 `l-1` 的位置）。

**自测**：`"eleetminicoworoep"` → `13`，`"leetcodeisgreat"` → `5`，`"bcbcbc"` → `6`（本次均已运行）。再补 `"aeiou"` → `0`、`"AAEE"` → `4`（`tests.cpp` 内），后者专抓「把大写当元音」。

**复杂度**：时间 `O(n)`，空间 `O(2⁵) = O(1)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `HashMap` → `unordered_map` | `containsKey(k)` 用 `find(k) != end()` 或 `count(k)`；`getOrDefault(k, 0)` 拆成 `count` 判断再取值；`put` 就是 `m[k] = v` |
| 定长数组 | `Code07` 的 `int[32]` 直接 `int map[32]` + 循环填 `-2`，比 Java 的 `Arrays.fill` 更直白 |
| 静态成员 | 原 `static int[] arr` / `static HashMap` 写成 `inline static`（C++17）；`MAXN` 用 `static const int` 才能当数组长度 |
| `int` 溢出 | `Code02`/`Code03` 的 `sum`、`Code06` 的 `cur + nums[i]` 都保持 `int`，和原 java 一致；这两处离上界都不远，改数据范围要重算 |
| 负数取模 | C++ 与 Java 的 `%` 都是向零截断，所以 `Code06` 的三元式两边行为相同；换 Python 就不成立 |
| `move` 遮蔽 `std::move` | 类作用域优先于命名空间作用域，成员函数里写 `move(s[i])` 调到的就是返回 `0~4` 的那个，和原 java 一致 |
| 输入输出 | ACM 两题用 `ios::sync_with_stdio(false); cin.tie(nullptr);`，多组数据 `while (cin >> n)` 等价于原 `StreamTokenizer` 读到 EOF |
| 嵌套类 | `Code01` 的题面类是内部类 `NumArray`，C++ 保留为 `Code01_PrefixSumArray::NumArray`，避免在 `tests.cpp` 里撞名 |
| 演示 main | 五个 LeetCode 文件原本没有 `main`，cpp 里补了最小演示，外面套 `#ifndef NO_MAIN`，`tests.cpp` 用 `#define NO_MAIN` 全部屏蔽 |
| 提交改名 | 牛客两题把 `struct` 名改成 `Main`；LeetCode 五题改成 `Solution`（`Code01` 改内层 `NumArray`） |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：七个实现文件 + `tests.cpp` 全部用 `g++ -std=c++17 -O2 -Wall` 单独编译，**0 error、0 warning**，无栈溢出风险，未加 `-Wl,--stack`。
- 各文件 demo main 本次实跑输出：
  ```
  Code01: sumRange(0,2) = 6 / sumRange(1,3) = 9 / sumRange(4,4) = 5   （全部命中期望）
  Code02: 输入 "5 3 / 1 2 3 4 5" -> 2 ; "3 0 / 0 0 0" -> 3
  Code03: subarraySum({1,1,1}, 2) = 2 ; subarraySum({1,2,3}, 3) = 2
  Code04: 输入 "6 / 1 -1 0 2 -3 4" -> 5 ; "4 / 0 0 0 0" -> 4
  Code05: longestWPI({9,9,6,0,6,6,9}) = 3 ; longestWPI({6,6,6}) = 0
  Code06: minSubarray({3,1,4,2},6)=1 ; ({6,3,5,2},9)=2 ; ({1,2,3},3)=0
  Code07: "eleetminicoworoep"=13 ; "leetcodeisgreat"=5 ; "bcbcbc"=6
  ```
- `tests.cpp` 本次实跑：逐题打印 `Code01 ok` … `Code07 ok`，最后 `all pass`。对拍方式：
  - Code01：200 组随机（`n ≤ 40`，`|nums[i]| ≤ 10⁴`），**所有** `(l,r)` 区间与逐项累加对拍；再 `n = 10⁴` 的 `±10⁴` 交替。
  - Code02：400 组（`n ≤ 60`，值域 `±5`）对 `O(n²)`；边界 `n = 100000`：全 1 `aim=50000`→50000、全 0 `aim=0`→100000、`aim` 超总和→0、全 -1 `aim=-1`→1、空数组→0。
  - Code03：400 组对拍；2000 个 0 配 `aim=0` → 2001000；单元素命中/不命中。
  - Code04：400 组对拍，**暴力直接在原值上数正负个数**，因此同时验证了「正→1、负→-1、零→0」的编码；边界 `n=100000` 的交替 / 全 0 / 前正后负都是 100000。
  - Code05：400 组（`hours ∈ [0,17]`）对拍；`10⁴` 个 9→10000、`10⁴` 个 8→0、`{8,9}`→1、`{9,9}`→2。
  - Code06：500 组（`n ≤ 12`，`p ∈ [1,12]`）对「枚举删除区间」暴力，暴力里显式实现了「可以为空」和「不允许移除整个数组」；边界 `n=100000`：全 1 `p=3`→1、全 `10⁹` `p=10⁹`→0、全 `10⁹` `p=10⁹-1`→-1、`p=1`→0。
  - Code07：500 组（`n ≤ 40`，字母表含 5 元音 + `bcxyz` + 大写 `A`/`E`）对拍；`5×10⁴` 个 `a`→50000、`5×10⁴` 个 `b`→50000、`"aeiou"`→0、`"AAEE"`→4。
- 数据范围：LeetCode 303 `n ≤ 10⁴`、560 `n ≤ 2×10⁴`、1124 `n ≤ 10⁴`、1590 `n ≤ 10⁵`、1371 `n ≤ 5×10⁴`；牛客两题由实现里 `MAXN = 100001` 推得 `n ≤ 10⁵`。
- 待核实：LeetCode 303 题面给的元素范围在本机无法离线核对，笔记里只写了「必须保证 `n × max|nums[i]| < 2³¹`」这个不会错的判据；牛客两题的具体 `n` 上限同理。

</details>
