# 027【必备】堆结构常见题

> 视频：[算法讲解027（B站 · 左程云）](https://www.bilibili.com/video/BV1Gm4y1p7UE)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：三道题把堆的三种用法凑齐了——k 路归并（堆里存 k 个候选头，每次取最小）、扫描线（堆里存还没结束的右端点，堆大小就是当前重合数）、贪心（每次砍当前最大值，大根堆让最大值永远在堆顶）。代码都不长，难点只在两句话：**堆里放什么、什么时候弹**。

**先学什么**：PPT 第 1 页原话「前置知识：讲解025-堆结构和堆排序、讲解026-比较器」，对应 [025 堆结构和堆排序](../notes/class025.html) 和 [026 比较器](../notes/class026.html)。手写堆的 `add`/`pop`/上浮下沉在本集是直接用到的，比较器方向（谁小谁在堆顶）在 026 里讲清。

## 题目目录

- [合并 K 个有序链表](#p1)
- [最多线段重合问题](#p2)
- [将数组和减半的最少操作次数](#p3)

**文件**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_MergeKSortedLists.cpp](../cpp/class027/Code01_MergeKSortedLists.cpp) | [牛客 65cfde9e5b9b4cf2b6bafa5f3ef33fa6](https://www.nowcoder.com/practice/65cfde9e5b9b4cf2b6bafa5f3ef33fa6) | 函数题 `mergeKLists(vector<ListNode*>&)`；文件内带本地 main（`k` + 每条长度与元素） |
| [Code02_MaxCover.cpp](../cpp/class027/Code02_MaxCover.cpp) | [牛客 1ae8d0b6bb4e4bcdbf64ec491f63fc37](https://www.nowcoder.com/practice/1ae8d0b6bb4e4bcdbf64ec491f63fc37) / [LeetCode 253](https://leetcode.cn/problems/meeting-rooms-ii/)（会员题）/ [LeetCode 2580](https://leetcode.cn/problems/divide-intervals-into-minimum-number-of-groups/) | ACM 多组读到 EOF；另含 `minMeetingRooms`、`minGroups` 两个 LeetCode 函数 |
| [Code03_MinimumOperationsToHalveArraySum.cpp](../cpp/class027/Code03_MinimumOperationsToHalveArraySum.cpp) | [LeetCode 2208](https://leetcode.cn/problems/minimum-operations-to-halve-array-sum/) | 函数题两版 `halveArray1`（double 堆）/ `halveArray2`（定点 + 手写堆）；带本地 main |
| [tests.cpp](../cpp/class027/tests.cpp) | — | `#define NO_MAIN` 后 include 三份实现，对拍 + 暴力 |

---

## 一、Code01：合并 K 个有序链表

**关键观察**：k 条链表各自有序，所以任意时刻答案的下一个节点**只可能**是这 k 条链表「还没被接走那一段的头」之一。候选集大小恒为 k，不是全部 N 个节点——这就是要用堆而不是排序的理由。

**关键一步**：先把非空头全部入堆；单独弹出第一个节点当总头 `h`，`pre` 指向答案尾，于是主循环里 `pre->next = cur; pre = cur;` 不用再判「答案是不是还空着」。

```cpp
ListNode* h = heap.top(); heap.pop();
ListNode* pre = h;
if (pre->next) heap.push(pre->next);
while (!heap.empty()) {
    ListNode* cur = heap.top(); heap.pop();
    pre->next = cur;  pre = cur;          // 先接上
    if (cur->next) heap.push(cur->next);  // 再把它的后继补进候选集
}
```

**状态与不变量**：堆内是各链表当前头；`h..pre` 是全体已弹出节点的升序链；堆中每个值都 ≥ `pre->val`（每步弹的都是最小候选）。每弹一个补一个，堆大小恒为「还没走完的链表数」。

**边界与易错**：

1. **空链表不能入堆**，`arr` 里可能有空头，压进去比较器会解引用空指针；全空时 `heap.empty()` 直接返回 `nullptr`。
2. **C++ 的比较器方向和 Java 相反**：Java 写 `(a,b)->a.val-b.val` 得到小根堆；`priority_queue` 默认大根堆，所以要写 `a->val > b->val`。
3. 比较用 `>` 而不是做减法——减法在极端取值下会溢出（Java 那版其实也有这个隐患）。
4. **顺序**：先接上 `cur`，再压 `cur->next`；压堆前要判空。

**自测**：三条链表 `1 4 5`、`1 3 4`、`2 6`，输入
```
3
3 1 4 5
3 1 3 4
2 2 6
```
应输出 `1 1 2 3 4 4 5 6`（本次已运行）。能抓到「空链表入堆」和「比较器方向写反」（写反会输出降序或直接错位）。

**复杂度**：N 个节点、k 条链表，每节点进出堆各一次：`O(N log k)` 时间；堆和指针 `O(k)` 额外空间，答案复用原节点。

---

## 二、Code02：最多线段重合问题

**关键观察**：按左端点排序后，「当前线的左端点」就是一条从左往右推的扫描线。堆里装「已经开始、还没结束的右端点」：堆顶是最小右端点，它一旦 `≤` 当前左端点，这条线段以后不可能再覆盖任何点，永久弹出；弹到堆顶 `>` 当前左端点为止，堆里剩下的每条都满足 `l ≤ 当前点 < r`，**堆大小就是当前重合数**。

**为什么最大值一定在某个左端点取到**：重合数只在线段端点变化——跨过 `r` 少一条、跨过 `l` 多一条。而每轮的 `size` 正是「刚加入这条之后、在它左端点处」的重合数；两个左端点之间的内部点，重合数与左边最近那个左端点相同，所以扫完所有左端点取 max 就够。

**关键一步**：

```cpp
while (size > 0 && heap[0] <= line[i][0]) pop();  // 已经结束的，永久清掉
add(line[i][1]);
ans = max(ans, size);
```

**一行决定是哪个题**：`<=` 是半开语义（`[1,4]` 和 `[4,5]` 端点相接不算重合，对应牛客原题和 LeetCode 253）；改成 `<` 就是闭语义（`4` 这一点也算重合，对应 LeetCode 2580）。同一个文件里 `compute`/`minMeetingRooms` 用 `<=`，`minGroups` 用 `<`，把差别摆在明面上。

> **注释与代码不一致**：原 Java 第 50 行注释写「左闭右闭」，但 `compute()` 用的是 `heap[0] <= line[i][0]`，实际是**半开**语义，与后面「课上认为 [1,4]、[4,5] 不算重合」的注释一致。**以代码行为为准**，转写未改行为。

**边界与易错**：

1. **零长度线段 `[l,l]`**：半开语义下它不覆盖任何点，但算法在它自己那一轮会把它算进 `size`。实测输入 `1 / 5 5` 输出 `1`——这是原算法的边界瑕疵，正常题面数据 `l < r`，转写保留原行为。
2. **多组数据必须清堆**：`compute()` 一进来 `size = 0`，否则上一组残留串到下一组。
3. **`int line[MAXN][2]` 在 C++ 里不能整行排序**，C++ 版换成 `array<int,2> line[MAXN]`，`line[i][0]` 写法不变。
4. 排序比较器只比 `a[0]`，要满足严格弱序；不满足时 `std::sort` 会越界崩（Java 的 TimSort 会抛异常）。
5. `pop()` 里 `swap(0, --size)` 在 `size` 变 0 时是 `swap(0,0)`，无害，但不能在 `size == 0` 时调用。

**自测**：三条线段 `[1,4] [2,5] [3,6]` → `3`；`[1,4] [4,5]` → `1`（端点相接不重合，抓 `<=` 写成 `<`）；`[5,5]` 单条 → `1`（上面那条边界瑕疵）。本次已运行，输出依次为 `3`、`1`、`1`。

**复杂度**：排序 `O(n log n)`，每条至多进堆、出堆各一次 `O(log n)`，总计 `O(n log n)`；`line`、`heap` 是长度 10001 的静态数组（原 Java `MAXN = 10001`），空间 `O(n)`。

---

## 三、Code03：将数组和减半的最少操作次数

**关键观察**：每次操作减少的量恰好是「被砍那个数的一半」，所以要减少得快就该砍当前最大的数。交换论证：若某步砍的是 `x < M`，换成砍 `M` 减少量不会变小，且砍完 `M/2` 仍是较大的那个，后续只会更有利——所以「每步砍最大值」不劣于任何方案，贪心成立。

**为什么两版**：

1. `halveArray1`：`priority_queue<double>` 大根堆，直观对应 Java 的 `PriorityQueue<Double>`，`cur = heap.top()/2` 后压回、累加。缺点是有浮点，且常数大。
2. `halveArray2`：每个数先 `<< 20` 变成定点整数存 `long long`，减半就是 `/2`，全程整数运算，手写 `heapify` 维护大根堆。**20 位怎么来的**：`nums[i] ≤ 10^7` 占 24 位，左移 20 位后 44 位；`n ≤ 10^5`，总和最多 `10^5 × 10^7 × 2^20 ≈ 1.05×10^18`，`long long` 上限 `9.22×10^18` 放得下；截断误差 `2^-20 ≈ 9.5×10^-7`，对判断「减没减够一半」无影响。

**关键一步**（顺序不能反）：

```cpp
heap[0] /= 2;        // 先减半
minus += heap[0];    // 累加的是「这次实际减少的量」
heapify(0);
```

先累加再除，累加的就成了整个数。建堆那侧是 `for (i = size-1; i>=0; i--) { heap[i] = ...; sum += heap[i]; heapify(i); }`，从后往前 `heapify` 等价 `O(n)` 建堆。

**边界与易错**：

1. **`sum` 必须 64 位**：`10^5 × 10^7 = 10^12`，`int` 直接溢出；左移 20 位后到 `10^18`，更只能用 `long long`。
2. **左移前必须强转**：`(long long)nums[i] << 20`。写成 `nums[i] << 20`，`nums[i] > 2047` 就溢出了（有符号左移溢出是 UB）。
3. `/2` 是整除截断，这正是定点数的设计，误差上限 `2^-20`。
4. `MAXN = 100001` 对应 `n ≤ 10^5`，`size = nums.size()` 直接当堆大小。
5. 两版都要会：`halveArray1` 直观、`halveArray2` 稳且快；提交 LeetCode 时任选一个改名为 `halveArray`。

**自测**：`[5,19,8,1]` 与 `[3,8,20]` 都是 LeetCode 样例，应输出 `3`；本次已运行，输出 `3`、`3`。手推第一组：sum=33，目标 16.5；砍 19→9.5（减 9.5）；砍 9.5→4.75（累计 14.25）；砍 8→4（累计 18.25 ≥ 16.5），共 3 次。这组能抓到「先累加再除」（会算成 1 次）和「砍完没压回堆」。

**复杂度**：设答案为 `ans`：建堆 `O(n)`，每次一次 `heapify` `O(log n)`，总 `O(n + ans·log n)` 时间、`O(n)` 空间。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 比较器方向 | Java `(a,b)->a.val-b.val` 是小根堆；C++ `priority_queue` 默认大根堆，要写 `a->val > b->val` |
| 默认最小堆 | `PriorityQueue<Integer>` 默认小根堆 → `priority_queue<int, vector<int>, greater<int>>` |
| 大根堆 double | `PriorityQueue<Double>((a,b)->b.compareTo(a))` → `priority_queue<double>`，默认即大根堆 |
| `int[][]` 排序 | `int line[MAXN][2]` 不能整行 `sort`，改 `array<int,2> line[MAXN]` |
| `long` | Java `long` 64 位；C++ `long` 在 Windows 只有 32 位，一律 `long long` |
| 类内静态数组 | `inline static int heap[MAXN]`（C++17），三份实现里数组成员同名但属于不同 struct，不冲突 |
| 手写 `swap` | 成员静态函数会遮蔽 `std::swap`，行为符合预期 |
| 多组输入 | `StreamTokenizer` 读到 EOF → `while (cin >> n)` |
| 多 `main` | 三份实现用 `#ifndef NO_MAIN` 包 `main`，`tests.cpp` 里 `#define NO_MAIN` 再 include |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`Code01_MergeKSortedLists.cpp`、`Code02_MaxCover.cpp`、`Code03_MinimumOperationsToHalveArraySum.cpp`、`tests.cpp` 四个文件各用 `g++ -std=c++17 -O2 -Wall` 单独编译，均 0 error、0 warning（无需加大栈）。
- demo main 本次实跑：Code01 输入 `3 / 3 1 4 5 / 3 1 3 4 / 2 2 6` 输出 `1 1 2 3 4 4 5 6`；Code02 输入 `3 / 1 4 / 2 5 / 3 6` 输出 `3`，`2 / 1 4 / 4 5` 输出 `1`，`1 / 5 5` 输出 `1`；Code03 输入 `4 / 5 19 8 1` 输出 `3`，`3 / 3 8 20` 输出 `3`。
- `tests.cpp` 本次实跑输出五行 `ok` 加最后一行 `all pass`，其中两行带数值：`Code02 maxCover(n=10000) ...... ok (16)`、`Code03 halveArray(n=100000) .... ok (100000)`。
- 覆盖：Code01 400 组随机（含空链表、重复值、负值）与两两归并 + 全量排序三方比对、全空、k=1、1000 条共 100000 节点大边界（带成环检测）；Code02 500 组 n≤12 与半开暴力 / 闭区间暴力分别对拍 `compute`、`minMeetingRooms`、`minGroups`、n=10000 与扫描线差分交叉验证、全相同线段（应为 N）、互不相交（应为 1）；Code03 500 组两版互拍 + `multiset` 模拟、200 组 n≤5 的 BFS 真暴力（不假设砍最大值）、n=100000 全 1e7 大边界、n=1 边界。
- 额外实测（临时探针，未改 cpp）：n = 100000、全 1e7 时 `halveArray1`（double）与 `halveArray2`（定点）都给 `100000`，另一组 1e5 个近似 1e7 的随机值也给 `100000`，两版一致——说明 double 版在题面上限下没有出现「差一次」的误差。
- 待核实：牛客两道题的具体数据范围没有在线核对题面，文中 `n ≤ 10000` 是由原 Java `MAXN = 10001` 反推的，Code01 只按「N 个节点 / k 条链」给复杂度；LeetCode 253 为会员题，链接沿用旧稿未验证可访问性。
- 未改任何 cpp 文件，未发现需要改的地方。

</details>
