# 089【必备】贪心经典题目专题1

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 贪心六讲和博弈论，蓝桥爱出，机试偶有

> 对应视频：左程云《算法通关》第 089 集（贪心经典题目专题1）
> 原始 Java 源码：`src/class089/`（7 个文件）
> 课件：`算法讲解089【必备】贪心经典题目专题1.pptx`
> 本篇是讲解笔记，**每个题目都有独立的 C++ 文件**，见下面的索引表。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
|---|---|---|---|
| 最大数 | LeetCode 179 | [Code01_LargestNumber.cpp](../cpp/class089/Code01_LargestNumber.cpp) | LeetCode，`largestNumber(nums)`；main 是原版对数器 |
| 两地调度 | LeetCode 1029 | [Code02_TwoCityScheduling.cpp](../cpp/class089/Code02_TwoCityScheduling.cpp) | LeetCode，`twoCitySchedCost(costs)` |
| 吃掉 N 个橘子的最少天数 | LeetCode 1553 | [Code03_MinimumNumberEatOranges.cpp](../cpp/class089/Code03_MinimumNumberEatOranges.cpp) | LeetCode，`minDays(n)` |
| 会议室 II | LeetCode 253（会员题） | [Code04_MeetingRoomsII.cpp](../cpp/class089/Code04_MeetingRoomsII.cpp) | LeetCode，`minMeetingRooms(intervals)` |
| 课程表 III | LeetCode 630 | [Code05_CourseScheduleIII.cpp](../cpp/class089/Code05_CourseScheduleIII.cpp) | LeetCode，`scheduleCourse(courses)` |
| 连接棒材的最低费用（LC 版） | LeetCode 1167（会员题） | [Code06_MinimumCostToConnectSticks1.cpp](../cpp/class089/Code06_MinimumCostToConnectSticks1.cpp) | LeetCode，`connectSticks(sticks)` |
| 合并果子（洛谷版） | 洛谷 P1090 | [Code06_MinimumCostToConnectSticks2.cpp](../cpp/class089/Code06_MinimumCostToConnectSticks2.cpp) | ACM，多组输入，手写小根堆 |

对拍与边界测试单独放在 [tests.cpp](../cpp/class089/tests.cpp)，用 `#define NO_MAIN` 把各题的 `main` 屏蔽掉再逐个 include。

## 编译

```bash
# 单题
g++ -std=c++17 -O2 -Wall Code01_LargestNumber.cpp -o Code01
# 全部对拍（含 2e9、1e4 等边界）
g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
```

---

## 0. 本集思想：贪心，以及用对数器代替严格证明

课件把贪心分成两类：

- **狭义的贪心**：每一步都做出在当前状态下最好或最优的选择，从而希望最终结果最好或最优。
- **广义的贪心**：只要发现能让求解过程加速的结论，都算广义贪心。

课件对贪心的几条现实提醒，值得反复看：

1. 不要纠结严格证明。每个题都追求严格证明，浪费时间、收益很低，而且千题千面。
2. **一定要掌握用对数器验证的技巧**，这是解决贪心问题的关键。
3. 解法几乎只包含贪心思路的题目，代码量都不大。
4. 大量累积经验，重点不是证明，而是**题目的特征**和**贪心方式的特征**。
5. 关注数据量：如果数据量允许，能不用贪心就不用（稳）。
6. 贪心笔试出现概率不低，面试出现概率较低（淘汰率 vs 区分度）。

本集五道题（加上同一题的两个版本共 7 个文件）覆盖了贪心最常用的三种落地方式：

| 落地方式 | 本集题目 |
|---|---|
| 按某个**比较器**排序后直接取 | 最大数、两地调度、会议室 II、课程表 III |
| **按比例缩减** + 记忆化 | 吃掉 N 个橘子的最少天数 |
| **堆**（每次取最小/最大） | 会议室 II、课程表 III、连接棒材 |

代码 01 的 `main` 就是课件说的「对数器」：`way1` 全排列暴力，`way2` 排序贪心，随机生成小数据对拍 2000 组。这个思路在本集 tests.cpp 里被完整继承。

---

## 1. 最大数（Largest Number）

### 题目

给定一组非负整数 `nums`，重新排列每个数的顺序（每个数不可拆分），使之组成一个最大的整数。返回字符串（结果可能很大）。

链接：<https://leetcode.cn/problems/largest-number/>

### 思路推导（保留原作者推导顺序）

原文件里其实写了两件事，注释也分得很清楚：

1. `way1` / `way2` / `f`：把一组**字符串**拼起来，形成**字典序最小**的结果。
   - `way1` 是暴力：递归生成所有排列（原注释指向讲解 038 的全排列），把每种拼接结果收集起来，排序取第一个。
   - `way2` 是正式方法：按 `a + b < b + a` 排序，再顺序拼接。复杂度 `O(n log n)`。
2. `largestNumber`：真正的 LeetCode 最大数，按 `a + b > b + a` 排序。

两者排序方向相反，这是原文件的「坑」，注释原样保留，别混用。

为什么比较器能决定顺序？对两个字符串 `a`、`b`，只有两种拼法 `ab` 和 `ba`。若 `ab > ba`，那么 `a` 放前面更优。把每个串看成无限循环小数 `a∞`、`b∞`，比较 `ab` 与 `ba` 等价于比较 `a∞` 与 `b∞`，所以这个关系是**全序**（可传递），排序结果唯一且最优。

`largestNumber` 的额外处理：排序后如果第一个串是 `"0"`，说明所有数都是 0，直接返回 `"0"`，避免输出 `"000"`。

### 状态定义（贪心视角）

- 已确定的前缀 `path`：已经排好序、将要拼在最前面的那些数。
- 候选集合：还没被选走的数。

### 转移 / 选择规则

- 每次从候选里选一个「放在当前最前面不会变差」的数，即对任意 `b` 都有 `a + b >= b + a` 的 `a`。
- 排序实现等价于一次把所有数的相对次序定死，不需要真的每步扫描。

### 复杂度

- 排序 `O(n log n)`，每次比较是字符串拼接，长度最多 10 位（`nums[i] <= 1e9`），可视为常数。
- 拼接输出 `O(L)`，`L` 为总字符数（`n <= 100`，`L <= 1000`）。
- 空间 `O(n + L)`。

### 易错点

- 不能按数值大小排：`9` 和 `34`，数值 `34 < 9`，但 `934 > 349`。
- 不能按字典序排：`"30" < "3"`，但 `330 > 303`。
- 比较器方向：C++ 的 `sort` 比较器返回 `true` 表示「a 排在 b 前面」，所以最大数是 `a + b > b + a`；最小数才是 `a + b < b + a`。
- 全 0 要返回 `"0"`。

### C++ 移植

- Java 的 `(b + a).compareTo(a + b)` 返回 int，C++ lambda 必须返回 bool，写成 `return a + b > b + a;`。
- Java 的 `Arrays.sort` 会就地修改数组；C++ 的 `way1` 这里按值传 `vector<string>`，避免影响调用方。
- 原 `main` 里的 `Math.random()` 换成固定种子的 `mt19937`（`rnd(bound)`），保证对数器可复现。

完整代码见 [Code01_LargestNumber.cpp](../cpp/class089/Code01_LargestNumber.cpp)。

---

## 2. 两地调度（Two City Scheduling）

### 题目

公司面试 `2n` 个人，`costs[i] = [aCost_i, bCost_i]` 表示第 `i` 人去 a / b 市的费用。每个城市必须正好去 `n` 人，求最低总费用。

链接：<https://leetcode.cn/problems/two-city-scheduling/>

### 思路推导

先假设**所有人都去 a 市**，总费用 `sum = Σ aCost_i`。

现在要把其中 `n/2` 个人改派到 b 市（代码里 `n` 是总人数，`m = n/2`）。第 `i` 个人改派的代价是：

```
delta_i = bCost_i - aCost_i
```

这个值可能是负的（去 b 更便宜），也可能是正的。总费用变成 `sum + Σ(被改派者的 delta)`。

因为必须**正好改派 `n/2` 个人**，要让总费用最小，就选 `delta` 最小的 `n/2` 个。于是：排序取前 `m` 个 `delta` 累加即可。

正确性用交换论证：若最优解选中的集合不是「delta 最小的 m 个」，则存在被选中的 `x` 和没被选中的 `y` 满足 `delta_y < delta_x`，把 `x` 换成 `y` 费用不增，矛盾。

### 状态定义（贪心视角）

- 「基准状态」：全员飞 a，费用 `sum`。
- 待决策：每个人是否改派，改派代价 `delta_i`。

### 转移 / 选择规则

- 排序 `delta` 升序，取前 `m = n/2` 个累加到 `sum`。
- 没有逐项决策的过程，排序一次即完成选择。

### 复杂度

- 时间 `O(n log n)`，空间 `O(n)`。
- 本题 `n <= 200`（总人数），完全够。

### 易错点

- 这里的 `n` 是**总人数**，`m = n/2` 才是每城人数，别把 `m` 写成 `n`。
- `delta` 可能为负，不要以为「改派一定更贵」。
- 返回值可能为负吗？费用非负，不会；但中间 `sum` 用 `int` 足够（`2n <= 200`，单项 <= 1000）。

### C++ 移植

- Java 的 `int[][]` 对应 `vector<vector<int>>`；排序 `int[]` 用 `sort(arr.begin(), arr.end())` 即可，无需比较器。
- 参数用引用避免拷贝；tests.cpp 里传左值。

完整代码见 [Code02_TwoCityScheduling.cpp](../cpp/class089/Code02_TwoCityScheduling.cpp)。

---

## 3. 吃掉 N 个橘子的最少天数（Minimum Number of Days to Eat N Oranges）

### 题目

厨房有 `n` 个橘子，每天选一种吃法：

1. 吃掉 1 个；
2. 若当前橘子数能被 2 整除，吃掉 `n/2` 个（剩一半）；
3. 若当前橘子数能被 3 整除，吃掉 `2*(n/3)` 个（剩三分之一）。

求吃完所有橘子的最少天数。`n` 最大到 `2 * 10^9`。

链接：<https://leetcode.cn/problems/minimum-number-of-days-to-eat-n-oranges/>

### 思路推导（保留原作者推导顺序）

原注释把决策写得很清楚：

- 方法 2、3 是**按比例吃**，所以过程必然非常快；
- 方法 1（一个一个吃）完全是为方法 2、3 服务的——先把橘子数吃成 2 或 3 的整数倍，再用比例吃，显然比一个一个吃快（显而易见的贪心）。

于是只考虑两种可能：

- **可能性 1**：为了用方法 2，先吃 `n % 2` 个把 `n` 变成偶数，再花 1 天吃掉一半，剩下 `n/2` 递归：
  `n % 2 + 1 + minDays(n / 2)`
- **可能性 2**：为了用方法 3，先吃 `n % 3` 个把 `n` 变成 3 的倍数，再花 1 天吃掉三分之二，剩下 `n/3` 递归：
  `n % 3 + 1 + minDays(n / 3)`

两者取 min，就是转移方程。边界 `n <= 1` 时返回 `n`（0 个 0 天，1 个 1 天）。

为什么不用考虑「吃过头」？例如 `n % 2 == 1` 时，可以吃 3 个到下一个偶数，但那要 3 天，而吃 1 个到偶数只要 1 天，多吃的两天纯亏。`n % 3` 同理（吃 `n%3` 个 vs 吃 `n%3+3` 个）。所以「吃到最近的倍数」已经覆盖最优。

为什么 `n % 2 + 1 + f(n/2)` 里的 `+1` 是「吃掉一半」那一天：先把余数吃掉用 `n%2` 天，再用 1 天把剩下的一半吃掉，剩下 `n/2`。

### 状态定义

- `dp[x]`：吃完 `x` 个橘子所需的最少天数。
- 只有递归过程中真正出现的 `x` 才存进 `unordered_map`（记忆化），不预开 `2e9` 的数组。

### 转移

```
f(0) = 0, f(1) = 1
f(n) = min( n % 2 + 1 + f(n / 2),
            n % 3 + 1 + f(n / 3) )     (n >= 2)
```

### 复杂度

- 每层 `n` 至少减半，递归深度 `O(log n)`；每层最多分两支，实际不同状态数是 `log n` 的多项式级别（本集测试中 `minDays(2e9)` 只用到很少的状态）。
- 时间近似 `O(log^2 n)`，空间同阶。
- `n <= 2e9` 时递归深度约 30 层，不会爆栈。

### 易错点

- 不要写 `n/2` 的「吃一半」为 `n - n/2`；题目是吃掉 `n/2`，剩下 `n/2`。
- 方法 3 吃掉的是 `2*(n/3)`，剩下 `n/3`，不是剩下 `2n/3`。
- 记忆化表要**共用**（原注释强调「这个表对所有的过程共用」），否则同一子问题会重复算。
- `n = 0` 要返回 0，别漏边界。
- 递归里对 `n < 2` 提前返回，避免 `n/2 = 0` 时继续展开。

### C++ 移植

- Java 的 `HashMap<Integer,Integer>` 对应 `unordered_map<int,int>`；`containsKey` + `get` 两次查找改成一次 `find`。
- `Math.min` 对应 `min`。
- 本集 tests.cpp 直接 `dp.clear()` 复用同一个表，验证了「共用表」的正确性。

完整代码见 [Code03_MinimumNumberEatOranges.cpp](../cpp/class089/Code03_MinimumNumberEatOranges.cpp)。

---

## 4. 会议室 II（Meeting Rooms II）

### 题目

给定会议时间数组 `intervals`，`intervals[i] = [start_i, end_i]`，返回所需会议室的最小数量。区间按半开 `[start, end)` 理解，`end == start` 可以复用同一间。

链接：<https://leetcode.cn/problems/meeting-rooms-ii/>

课件补充：这题就是讲解 027 的「最多线段重合问题」，牛客链接 <https://www.nowcoder.com/practice/1ae8d0b6bb4e4bcdbf64ec491f63fc37>。

### 思路推导

按**开始时间**排序。维护一个小根堆，堆里存「当前所有正在使用的会议室的结束时间」。

处理每个会议 `[s, e]`：

1. 把所有 `end <= s` 的会议室弹掉——它们在这个会议开始前已经空出来了；
2. 把当前会议的结束时间 `e` 压入堆；
3. 此时堆的大小就是「当前同时开着的会议数」，用它更新答案。

为什么这是最优？任意时刻同时进行的会议数就是所需会议室数的下界；而上面的做法每次都复用已经空出的房间，不会多开，所以达到下界。

### 状态定义（贪心视角）

- 堆：当前仍被占用（未结束）的会议室的结束时间集合。
- 答案 `ans`：历史最大堆大小。

### 转移 / 选择规则

- 对每个按开始时间排好序的会议：先弹出 `top <= start` 的堆顶（复用），再压入自己的结束时间。
- 「能复用就复用」是局部最优，且不影响后续（更早空出的房间更可能被复用）。

### 复杂度

- 排序 `O(n log n)`，每个会议入堆/出堆各一次，`O(n log n)`。
- 空间 `O(n)`。
- 本题 `n <= 1e4`，`0 <= start < end <= 1e6`。

### 易错点

- 堆里存的是**结束时间**，不是开始时间。
- 比较必须是 `heap.top() <= start`（半开区间），写成 `<` 会把首尾相接的会议算成需要两间。
- Java 的 `PriorityQueue<Integer>` 默认小根堆，C++ 的 `priority_queue` 默认**大根堆**，必须写 `greater<int>`。
- `ans` 要在每次 push 之后取，不能只在最后取堆大小。

### C++ 移植

- `priority_queue<int, vector<int>, greater<int>>` 对应 Java 的小根堆。
- 排序 comparator 从 Java 的 `a[0] - b[0]` 改成 `a[0] < b[0]`（避免减法溢出，虽然本题数据小）。
- 注意 `(int)heap.size()` 强转，`size()` 是 `size_t`，直接和 `int` 比较会有符号警告。

完整代码见 [Code04_MeetingRoomsII.cpp](../cpp/class089/Code04_MeetingRoomsII.cpp)。

---

## 5. 课程表 III（Course Schedule III）

### 题目

`courses[i] = [duration_i, lastDay_i]`：第 `i` 门课要连续上 `duration_i` 天，必须在 `lastDay_i` 之前（含）完成。学期从第 1 天开始，不能同时修两门，求最多能修多少门。

链接：<https://leetcode.cn/problems/course-schedule-iii/>

### 思路推导

先按**截止时间**升序排序——截止早的课先考虑，这是所有「带截止时间的调度」问题的通用起手式。

维护：

- `time`：当前已选课程占用的总天数；
- 大根堆：已选课程的时长集合。

对每门课 `[d, last]`：

1. 如果 `time + d <= last`：这门课能塞进去，直接选，`time += d`，入堆。
2. 否则塞不进去。此时如果堆顶（已选课程里**最长**的那门）比 `d` 还长，就用当前课把它换掉：
   `time += d - heap.top()`，弹出堆顶，压入 `d`。
   ——课程数不变，但总用时变短，给后面的课腾出空间。
3. 如果堆顶不比 `d` 长，当前课直接放弃。

最后堆的大小就是答案。

为什么「换掉最长」是对的？在课程数相同的前提下，总用时越短越有利。当前课塞不进去时，任何「不减少课程数」的调整都只能替换；替换掉最长的能让 `time` 降得最多。用归纳法可以证明：处理完前 `i` 门课后，堆是「课程数最多、且在该课程数下总用时最小」的可行子集。

### 状态定义

- `time`：已选课程的总时长（也是当前排课表的最后一天）。
- 大根堆：已选课程的时长，堆顶是最大时长。
- 答案：堆的大小。

### 转移 / 选择规则

```
if time + d <= last:        选它
else if heap.top() > d:     用 d 换掉堆顶
else:                       放弃
```

### 复杂度

- 排序 `O(n log n)`，每门课最多一次入堆/出堆，`O(n log n)`。
- 空间 `O(n)`。
- 本题 `n <= 1e4`，`duration, lastDay <= 1e4`，`time` 最大约 `1e8`，`int` 足够。

### 易错点

- 排序键是**截止时间**，不是时长。
- 第二分支里替换后 `time` 的变化是 `d - 堆顶`（可能为负），不是 `d`。
- 堆是**大根堆**：Java 写 `(a, b) -> b - a`，C++ 直接 `priority_queue<int>`。
- 换课时课程数不变，所以不能 `pop` 之后不 `push`。
- 判断 `heap.top() > d` 用的是严格大于，相等时换不换都一样，不换更省事。

### C++ 移植

- Java 的 `PriorityQueue<>((a, b) -> b - a)` 对应 C++ 默认的 `priority_queue<int>`（大根堆）。
- `for (int[] c : courses)` 对应 `for (const vector<int>& c : courses)`。
- 排序 comparator 用 `a[1] < b[1]`。

完整代码见 [Code05_CourseScheduleIII.cpp](../cpp/class089/Code05_CourseScheduleIII.cpp)。

---

## 6. 连接棒材的最低费用 / 合并果子

### 题目

有 `n` 根长度为正整数的棍子，每次支付 `x + y` 把两根长度 `x`、`y` 的棍子连成一根，直到只剩一根，求最小总费用。

两个版本：

- [Code06_MinimumCostToConnectSticks1.cpp](../cpp/class089/Code06_MinimumCostToConnectSticks1.cpp)：LeetCode 1167 接口版；
- [Code06_MinimumCostToConnectSticks2.cpp](../cpp/class089/Code06_MinimumCostToConnectSticks2.cpp)：洛谷 P1090 的 ACM 版，手写小根堆 + 多组输入。

链接：<https://leetcode.cn/problems/minimum-cost-to-connect-sticks/>、<https://www.luogu.com.cn/problem/P1090>

### 思路推导

这就是哈夫曼（Huffman）合并，也是「合并果子」：

- 越早被合并的棍子，它的长度会在后续每一次合并里被重复累加，所以**短的应该早合并、长的应该晚合并**。
- 贪心规则：每次取当前**最短的两根**合并，把 `x + y` 计入总费用，再把 `x + y` 放回集合。

正确性用交换论证：在最优合并树里，深度最大的两个叶子可以交换成最短的两根而不增加总费用；于是「最短两根先合并」一定包含在某个最优解里，归纳即可。

费用还有一个等价视角：总费用 = 所有**内部节点**权值之和（每个内部节点就是一次合并的结果）。

### 状态定义（贪心视角）

- 小根堆：当前所有还没合并的棍子长度。
- `sum`：已经支付的费用总和。

### 转移 / 选择规则

```
while 堆大小 > 1:
    cur = 弹出最小的两个之和
    sum += cur
    把 cur 压回堆
```

### 复杂度

- 每次合并 `O(log n)`，共 `n - 1` 次，总 `O(n log n)`；空间 `O(n)`。
- 洛谷版 `n <= 10000`，`a_i <= 20000`。

### 易错点（重要）

- **溢出**：P1090 的 `n = 10000`、`a_i = 20000` 时，最坏答案约 `2.67e9`，超过 `int` 上限 `2147483647`。原 Java 用 `int` 存堆和 `sum`，超过就静默回绕；C++ 的有符号溢出更是未定义行为。本移植把堆数组、`nums`、`sum`、`cur`、`minCost()` 返回类型全部改成 `long long`——这是**对原版 bug 的修正**。
- 只剩一根棍子时不需要合并，费用为 0，循环条件必须是 `size > 1`。
- 手写堆的 `pop` 里，`swap(0, --size)` 之后 `size` 已经减 1，下沉循环用新 `size` 判断。
- 洛谷版多组输入要读到 EOF，且每次 `minCost()` 开头把 `size = 0` 重置。

### C++ 移植

- LeetCode 版直接用 `priority_queue<int, vector<int>, greater<int>>`；洛谷版按原样手写堆（课件强调这是「输入输出效率很高的写法」）。
- 输入用 `cin >>`，输出 `cout << ... << "\n"`。
- 两个版本都保留，注释里写明关系：同一个贪心，一个 LeetCode 接口、一个 ACM 接口。

完整代码见 [Code06_MinimumCostToConnectSticks1.cpp](../cpp/class089/Code06_MinimumCostToConnectSticks1.cpp) 和 [Code06_MinimumCostToConnectSticks2.cpp](../cpp/class089/Code06_MinimumCostToConnectSticks2.cpp)。

---

## C++ 移植要点（汇总）

| Java | C++17 | 注意 |
|---|---|---|
| `struct` 不存在，`class` 带静态方法 | `struct CodeXX_Name { static ... }` | 保留原类名，LeetCode 提交时改 `Solution` |
| 类内 `static int[] arr = new int[MAXN]` | `inline static int arr[MAXN];` | C++17 的 `inline static` 免类外定义 |
| `PriorityQueue<Integer>` | `priority_queue<int, vector<int>, greater<int>>` | Java 默认小根堆，C++ 默认大根堆 |
| `PriorityQueue<>((a,b) -> b - a)` | `priority_queue<int>` | 大根堆 |
| `Comparator` 返回 int | lambda 返回 bool | `(a,b) -> a[0]-b[0]` 要改成 `a[0] < b[0]` |
| `String.compareTo` | `std::string` 的 `<` / `>` | 字典序一致 |
| `HashMap<Integer,Integer>` | `unordered_map<int,int>` | `containsKey`+`get` 合成一次 `find` |
| `Math.random()` | `mt19937` + `%` | 对数器要固定种子、可复现 |
| `int` 溢出静默回绕 | 有符号溢出是 UB | P1090 的答案必须 `long long` |
| `StreamTokenizer` | `cin >>` | 本题数据量小，够用 |
| `System.out.println` | `cout << ... << "\n"` | 避免 `endl` 频繁刷新 |

## 正确性验证

[tests.cpp](../cpp/class089/tests.cpp) 实际跑了这些检查（编译 0 warning，运行输出 `all pass`）：

1. **最大数**
   - `way1`（全排列）与 `way2`（排序）在 300 组随机字符串上对拍；
   - `largestNumber` 与「全排列取最大」在 300 组随机小数据上对拍；
   - 固定样例 `{10,2} -> "210"`、`{3,30,34,5,9} -> "9534330"`、`{0,0} -> "0"`；
   - 边界：100 个 `999999999` 拼成 900 位、100 个 `0` 返回 `"0"`。
2. **两地调度**
   - 400 组随机（人数 2~10）与「枚举哪 n/2 人去 a 市」暴力对拍；
   - 样例 `110`；边界 200 人全 0 费用 → 0。
3. **吃橘子**
   - `n = 0..300000` 与线性 dp `dp[i] = min(dp[i-1]+1, dp[i/2]+1, dp[i/3]+1)` **逐个**对拍；
   - 样例 `n=10 -> 4`、`n=6 -> 3`；
   - 边界 `n=2e9` 与 `n=2e9-1`：答案 32，落在理论上下界 `[19, 45]` 内（每天最多吃掉 2/3，至少 `ceil(log3 n)` 天）。
4. **会议室 II**
   - 500 组随机小区间与「每个会议开始时刻被多少区间覆盖」暴力对拍；
   - 样例 `2`；
   - 边界：10000 个完全重合 → 10000；10000 个首尾相接 → 1（验证 `end <= start` 可复用）。
5. **课程表 III**
   - 300 组随机（n <= 10）与「枚举子集 + 按截止排序检查」暴力对拍；
   - 样例 `3`；
   - 边界：10000 门 `[1, i+1]` → 10000；10000 门 `[100, 1]` → 0；10000 门 `[2, 10000]` → 5000。
6. **连接棒材**
   - 500 组随机小数据，LeetCode 版、洛谷版、`multiset` 暴力三方对拍；
   - 样例 `{2,4,3} -> 14`、`{1,8,3,5} -> 30`、单根 → 0；
   - 边界 1：10000 根 `10000`，费用 `1336160000`（`< INT_MAX`，LeetCode 版 `int` 够用）；
   - 边界 2：10000 根 `20000`，费用 `2672320000`（`> INT_MAX`，验证洛谷版必须用 `long long`，也验证了原版 `int` 会溢出）。

另外，7 个实现文件都用 `g++ -std=c++17 -O2 -Wall` 单独编译通过；各 `main` 也用样例手跑过（最大数对数器 2000 组、两地调度 110、吃橘子 4/3/1、会议室 2、课程表 3、棒材 14/15）。

## 本集小结

1. 贪心的代码通常很短，难在**看出来**。本集五道题的选择规则分别是：
   - 最大数：按 `a+b` 与 `b+a` 的大小排序；
   - 两地调度：按「改派代价」排序取前一半；
   - 吃橘子：只考虑「补到最近的 2/3 倍数再按比例吃」；
   - 会议室：按开始时间扫，堆里复用已结束的房间；
   - 课程表：按截止时间扫，超时就换掉最长的那门；
   - 合并果子：每次合并最小的两根（哈夫曼）。
2. 三种常用工具：**比较器排序**、**堆**、**记忆化递归**。
3. 贪心的验证靠**对数器**：小数据全排列/枚举子集暴力，大数据用不变量和上下界。本集 tests.cpp 就是这套方法的完整示范。
4. C++ 移植最容易踩的两个坑：`priority_queue` 默认是大根堆；`int` 溢出在 Java 是回绕、在 C++ 是 UB（P1090 已改为 `long long` 并标注）。