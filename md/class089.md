# 089【必备】贪心经典题目专题1

> 视频：[算法讲解089（B站 · 左程云）](https://www.bilibili.com/video/BV1be41167yw)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 贪心六讲和博弈论，蓝桥爱出，机试偶有

**本集解决什么**：把贪心从「凭感觉」变成「有流程」——先按题目特征猜一个局部最优的选法，再用对数器（小数据全排列/枚举子集暴力）把它验证死。六道题分别落在比较器排序、堆、记忆化递归这三种最常见的贪心落地方式上。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解005、042 - 对数器；讲解025、026、027 - 基础排序、有序表、比较器、堆结构」。对应 [005 对数器](../notes/class005.html)、[042 对数器打表找规律的技巧](../notes/class042.html)、[025 堆结构和堆排序](../notes/class025.html)、[026 哈希表、有序表和比较器的用法](../notes/class026.html)、[027 堆结构常见题](../notes/class027.html)。本集是贪心六讲的第一讲，后面是 [090](../notes/class090.html)~[094](../notes/class094.html)。

## 题目目录

- [先讲清楚：贪心怎么验证](#p1)
- [最大数（LeetCode 179）](#p2)
- [两地调度（LeetCode 1029）](#p3)
- [吃掉 N 个橘子的最少天数（LeetCode 1553）](#p4)
- [会议室 II（LeetCode 253）](#p5)
- [课程表 III（LeetCode 630）](#p6)
- [连接棒材 / 合并果子（LC 1167、P1090）](#p7)

**文件**：本集 7 个实现文件，加一份对拍 [tests.cpp](../cpp/class089/tests.cpp)——它 `#define NO_MAIN` 后把 7 个文件全 include 进来，一份测试覆盖全题。

| 题 | 文件 | 平台 |
| --- | --- | --- |
| 最大数 | [Code01_LargestNumber.cpp](../cpp/class089/Code01_LargestNumber.cpp) | [LeetCode 179](https://leetcode.cn/problems/largest-number/) |
| 两地调度 | [Code02_TwoCityScheduling.cpp](../cpp/class089/Code02_TwoCityScheduling.cpp) | [LeetCode 1029](https://leetcode.cn/problems/two-city-scheduling/) |
| 吃橘子 | [Code03_MinimumNumberEatOranges.cpp](../cpp/class089/Code03_MinimumNumberEatOranges.cpp) | [LeetCode 1553](https://leetcode.cn/problems/minimum-number-of-days-to-eat-n-oranges/) |
| 会议室 II | [Code04_MeetingRoomsII.cpp](../cpp/class089/Code04_MeetingRoomsII.cpp) | [LeetCode 253](https://leetcode.cn/problems/meeting-rooms-ii/) |
| 课程表 III | [Code05_CourseScheduleIII.cpp](../cpp/class089/Code05_CourseScheduleIII.cpp) | [LeetCode 630](https://leetcode.cn/problems/course-schedule-iii/) |
| 连接棒材（LC 版） | [Code06_MinimumCostToConnectSticks1.cpp](../cpp/class089/Code06_MinimumCostToConnectSticks1.cpp) | [LeetCode 1167](https://leetcode.cn/problems/minimum-cost-to-connect-sticks/) |
| 合并果子（ACM 版） | [Code06_MinimumCostToConnectSticks2.cpp](../cpp/class089/Code06_MinimumCostToConnectSticks2.cpp) | [洛谷 P1090](https://www.luogu.com.cn/problem/P1090) |

---

## 一、先讲清楚：贪心怎么验证

**关键观察**：课件把贪心拆成两类——「狭义的贪心：每一步都做出在当前状态下最好或最优的选择」，和「广义的贪心：只要发现让求解答案的过程得到加速的结论，都算」。真正难的从来不是写出那几行，而是证明「局部最优能推出全局最优」。课件的原话是「贪心的题目，千题千面，极难把握，难度在于证明局部最优可以得到全局最优，好在！我们有对数器」。

**关键一步**：本集的验证套路固定成三步——写一个必然正确但很慢的暴力（全排列 / 枚举子集 / 按定义模拟），再写贪心，最后用随机小数据把两者对拍几千组。Code01 的 `main` 就是这套东西的原型：`way1` 全排列出所有拼接再取最小，`way2` 排序贪心，2000 组随机串对拍。

**边界与易错**：课件特意提醒「如果数据量允许，能不用贪心就不用」——贪心是省时间的手段，数据小的时候暴力更稳，别为了秀技巧把正确性赌上去。另外比较器必须满足传递性，才能交给 `sort`；写不出传递性就说明这个「贪心」的选法还没想清楚。

**自测**：直接跑 Code01 的 main，2000 组 `way1` vs `way2` 应全部一致，末尾打印 `测试结束` 和样例答案 `9534330`（本次已运行）。这能抓到比较器方向写反、以及「只看第一个字符」这类假贪心。

**复杂度**：本集贪心本体要么是 `O(n log n)` 的排序，要么是 `O(n log n)` 的堆操作，读入之外没有更高阶的开销——这也是贪心代码普遍很短的原因。

---

## 二、Code01：最大数

**关键观察**：两个数谁在前，只看两种拼法 `ab` 和 `ba` 哪个大。若 `ab > ba` 就把 `a` 放前面。这个关系是**全序**（可传递），所以「两两比较」能直接交给排序，排完顺序唯一且最优。

**关键一步**：

```cpp
sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
    return a + b > b + a;   // 最大数；字典序最小则是 <
});
if (strs[0] == "0") return "0";
```

**为什么按这几版演进**：文件里同时保留了 `way1`（全排列暴力，验证用）和 `way2`（排序，正式方法），而 `largestNumber` 是第三版——方向和 `way2` 相反。`way1/way2` 演示的是「拼出字典序最小」，`largestNumber` 才是 LeetCode 要的「拼出最大整数」，别混用。

**边界与易错**：

- 不能按数值大小排：`9` 和 `34`，`934 > 349`。
- 不能按字典序排：`"30" < "3"`，但 `330 > 303`。
- 比较器返回 `bool`：`a + b > b + a` 才是「a 排前面」；写成 `>=` 在相等元素上会让 `sort` 触发未定义行为。
- 全 0 必须返回 `"0"`，否则输出 `"000"`。

**自测**：`{10,2} → "210"`、`{3,30,34,5,9} → "9534330"`、`{0,0} → "0"`、100 个 `999999999` 拼成 900 位（本次已由 tests 内部逐条断言）。这组能抓到「按数值排」和「前导 0 没处理」两个典型错。

**复杂度**：排序 `O(n log n)` 次比较，每次比较拼两个串、长度 ≤ 10（`nums[i] ≤ 10⁹`），可视为常数；拼接输出 `O(L)`。空间 `O(n + L)`。本题 `n ≤ 100`。

---

## 三、Code02：两地调度

**关键观察**：先假设**所有人全去 a 市**，总费用 `sum = Σ a[i]`。把第 i 个人改派到 b 市，费用变化是 `delta[i] = b[i] - a[i]`。必须正好改派 `m = n/2` 个人，所以要选 `delta` 最小的那 `m` 个。

**关键一步**：

```cpp
arr[i] = costs[i][1] - costs[i][0];
sum += costs[i][0];
sort(arr.begin(), arr.end());
for (int i = 0; i < m; i++) sum += arr[i];
```

**边界与易错**：

- 这里的 `n` 是**总人数**（`2n` 个人在题面里），每城 `n/2` 人，别把 `m` 写成 `n`。
- `delta` 可以为负（去 b 更便宜），别以为「改派一定变贵」。
- 参数用 `vector<vector<int>>&`，tests 里传的是左值；LeetCode 提交时签名是 `vector<vector<int>>& costs`，一致。

**自测**：`[[10,20],[30,200],[400,50],[30,20]] → 110`（本次已运行），200 人全 0 费用 → 0。能抓到「改派人数算错」——写成全改派会得到 `290`，写成不改派会得到 `470`。

**复杂度**：排序 `O(n log n)`、空间 `O(n)`。本题 `2n ≤ 200`、单项费用 `≤ 1000`，`int` 足够。

---

## 四、Code03：吃掉 N 个橘子的最少天数

**关键观察**：三种吃法里只有「吃一半」「吃三分之二」是**按比例**降的，一个一个吃纯粹是为了把橘子数凑成 2 或 3 的倍数。所以决策只有两种：为了用除以 2，先吃 `n%2` 个；为了用除以 3，先吃 `n%3` 个。

**关键一步**：

```cpp
int ans = min(n % 2 + 1 + minDays(n / 2),
              n % 3 + 1 + minDays(n / 3));
```

两个 `+1` 是「执行那次按比例吃」花的一天。

**状态与不变量**：`dp[x]` = 吃完 `x` 个的最少天数，`n ≤ 1` 时返回 `n`；`dp` 表**全局共用**，只存递归里真正出现过的 `x`，不预开 2×10⁹ 的数组。

**边界与易错**：

- 不能「吃过头」凑倍数：`n%2==1` 时吃到下一个偶数要 1 天，吃到再下一个要 3 天，多出的两天纯亏，所以最近倍数就够。
- 除以 3 那一支剩下 `n/3`，不是 `2n/3`。
- `n = 0` 返回 0；`n = 1` 返回 1，都靠 `n <= 1 return n` 兜住。
- 表要共用，否则同一子问题会被反复展开。

**自测**：`10 → 4`、`6 → 3`、`3 → 2`、`0 → 0`（本次已运行）。tests 里还把 `0..300000` 和线性 dp 逐个对拍，`2×10⁹` 得 `32`。能抓到「忘了先吃余数」——只写 `1 + f(n/2)` 会在奇数上算大。

**复杂度**：每次递归至少除 2，深度 `O(log n)`，每层两个分支但状态大量重合，实际状态数是 `log n` 的多项式级；`n ≤ 2×10⁹` 时深度约 30 层，不会爆栈。空间同阶。

---

## 五、Code04：会议室 II

**关键观察**：任意时刻同时开着的会议数，就是所需会议室数的**下界**。按开始时间扫，每个会议开始前把已经结束的房间收回来复用，就正好达到这个下界。

**关键一步**：

```cpp
while (!heap.empty() && heap.top() <= meeting[i][0]) heap.pop();
heap.push(meeting[i][1]);
ans = max(ans, (int)heap.size());
```

堆里存的是**结束时间**，堆的大小就是当前占用中的房间数。

**边界与易错**：

- Java 的 `PriorityQueue<Integer>` 默认小根堆，C++ 的 `priority_queue` 默认**大根堆**，必须写 `greater<int>`。
- 比较用 `<=`（半开区间 `[start, end)`），写成 `<` 会把首尾相接的会议算成两间。
- `ans` 要在每次 push 之后取，不能只在循环结束取堆大小。
- `heap.size()` 是 `size_t`，和 `int` 比要强转，否则 `-Wall` 有符号警告。

**自测**：`[[0,30],[5,10],[15,20]] → 2`（本次已运行）；10000 个完全重合 → 10000、10000 个首尾相接 → 1（tests 已跑）。能抓到「大根堆没换」和「`<` 写成 `<=`」两个错。

**复杂度**：排序 `O(n log n)`，每个会议进出堆各一次，`O(n log n)`；空间 `O(n)`。本题 `n ≤ 10⁴`。

---

## 六、Code05：课程表 III

**关键观察**：按**截止时间**升序处理。维护「已选课程总时长 `time`」和「已选课程时长的大根堆」。在课程数相同的前提下，`time` 越小越有利，所以塞不进去时，用当前课换掉已选里**最长**的那门。

**关键一步**：

```cpp
if (time + c[0] <= c[1]) { heap.push(c[0]); time += c[0]; }
else if (!heap.empty() && heap.top() > c[0]) {
    time += c[0] - heap.top();
    heap.pop(); heap.push(c[0]);
}
```

**状态与不变量**：处理完前 i 门课后，堆是「课程数最多、且该课程数下总用时最小」的可行子集——交换论证：若最优解没选当前这门而选了更长的课，替换后总时长不增、截止仍满足。

**边界与易错**：

- 排序键是 `c[1]`（截止），不是时长。
- 替换时 `time` 的变化是 `d - 堆顶`（可能为负），不是 `d`。
- 换课必须 `pop` 再 `push`，课程数才不变；只 pop 不 push 会少一门。
- 相等时（`heap.top() == d`）换不换都一样，写严格 `>` 更省事。

**自测**：`[[100,200],[200,1300],[1000,1250],[2000,3200]] → 3`（本次已运行）；10000 门 `[1, i+1]` → 10000、`[100,1]` → 0、`[2,10000]` → 5000（tests 已跑）。能抓「按截止排」和「替换后 time 算错」。

**复杂度**：排序 + 每门课至多一次进出堆，`O(n log n)`；空间 `O(n)`。本题 `n ≤ 10⁴`。

---

## 七、Code06：连接棒材 / 合并果子

**关键观察**：这是哈夫曼合并。一根棍子每被合并一次，它的长度就会在总费用里多算一次，所以**短的先合并、长的后合并**——每次取当前最短的两根。

**关键一步**：

```cpp
while (heap.size() > 1) {
    cur = heap.top(); heap.pop();
    cur += heap.top(); heap.pop();
    sum += cur;
    heap.push(cur);
}
```

**为什么按这几版演进**：`...Sticks1` 是 LeetCode 1167 的接口版（`vector<int>` 进、`int` 出，小根堆用 STL）；`...Sticks2` 是洛谷 P1090 的 ACM 版（手写小根堆 + `cin` 多组读到 EOF，课件强调这是输入输出效率高的写法）。同一套贪心，两套壳。

**边界与易错**：

- **溢出**：P1090 的 `n = 10⁴`、`a_i = 2×10⁴` 时答案是 `2672320000 > INT_MAX`。原 Java 用 `int` 存堆和 `sum` 会静默回绕，C++ 有符号溢出是 UB。本移植把堆、`nums`、`sum`、`cur`、返回值全改成 `long long`——这是对原版溢出的修正。
- 只剩一根时不用合并，循环条件必须是 `size > 1`。
- 手写堆 `pop` 里 `swap(0, --size)` 之后 `size` 已减 1，下沉用新 `size` 判断。
- 多组输入每次 `minCost()` 开头要把 `size = 0` 重置。

**自测**：`{2,4,3} → 14`、`{1,8,3,5} → 30`、单根 `{7} → 0`（本次已运行）；10000 根 `10000` → `1336160000`（`int` 内）、10000 根 `20000` → `2672320000`（超 `int`）。最后一组专抓溢出。

**复杂度**：每次合并 `O(log n)`，共 `n-1` 次，`O(n log n)`；空间 `O(n)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类结构 | 原 Java 类改成 `struct CodeNN_Xxx`，`static` 方法直接调；提交 LeetCode 时把类名改成 `Solution` |
| `PriorityQueue` 默认序 | Java 默认小根堆，C++ `priority_queue` 默认**大根堆**；小根堆要 `greater<int>`，大根堆直接写 `priority_queue<int>` |
| `Comparator` | Java 返回 `int`（`a[0]-b[0]`），C++ lambda 必须返回 `bool`（`a[0]<b[0]`），且不能用 `>=` |
| `HashMap` | `unordered_map<int,int>`；`containsKey`+`get` 合成一次 `find` 省一次哈希 |
| `Math.random()` | 换成固定种子的 `mt19937`，对数器才能复现 |
| `int` 溢出 | Java 静默回绕、C++ 是 UB；P1090 的答案必须 `long long` |
| `StreamTokenizer` | 用 `cin >>`（关同步后可接受），P1090 版保留手写堆以贴合课件 |
| 字符串比较 | `String.compareTo` 与 `std::string` 的 `<`/`>` 字典序一致，可直接替换 |

数据范围：最大数 `n ≤ 100`、`0 ≤ nums[i] ≤ 10⁹`；两地调度 `2n ≤ 200`；吃橘子 `n ≤ 2×10⁹`；会议室 `n ≤ 10⁴`；课程表 `n ≤ 10⁴`、`duration,lastDay ≤ 10⁴`；P1090 `n ≤ 10⁴`、`a_i ≤ 2×10⁴`。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：7 个实现 + `tests.cpp` 全部 `g++ -std=c++17 -O2 -Wall`，0 error、0 warning。
- `tests.cpp` 本次实跑输出（原样）：

```
Code01 largestNumber OK（含 100 个 9 位数边界）
Code02 twoCityScheduling OK
  [info] minDays(2e9) = 32，minDays(2e9-1) = 32
Code03 minimumNumberEatOranges OK（0..300000 全对拍 + 2e9 边界）
Code04 meetingRoomsII OK（含 1e4 重合/不重合边界）
Code05 courseScheduleIII OK（含 1e4 边界）
  [info] 1e4 根 10000 的合并费用 = 1336160000
  [info] 1e4 根 20000 的合并费用 = 2672320000（> INT_MAX，原 int 版会溢出）
Code06 connectSticks OK（含 1e4 根 / 超 int 答案边界）
all pass
```

- 各 main 本次实跑：
  - Code01：`测试开始` → 每 100 组一行 → `测试结束`，末行 `9534330`；
  - Code02 样例 `4 / 10 20 / 30 200 / 400 50 / 30 20` → `110`；
  - Code03 输入 `10 6 0 1 3` → `4 / 3 / 0 / 1 / 2`；
  - Code04 样例 `3 / 0 30 / 5 10 / 15 20` → `2`；
  - Code05 样例 → `3`；
  - Code06_1 依次 `14 / 30 / 0`，Code06_2 `14 / 0`。
- 对拍规模：Code01 300 组随机串 + 300 组随机数；Code02 400 组；Code03 `0..300000` 全量；Code04 500 组；Code05 300 组；Code06 500 组三方对拍（两个实现 + `multiset`）。
- 待核实：无。

</details>
