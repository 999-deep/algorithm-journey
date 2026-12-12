# 027【必备】堆结构常见题

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

> 本集三道题把「堆」的三种典型用法凑齐了：
> ① k 路归并——堆里存 k 个**候选头**，每次取最小；
> ② 扫描线——堆里存**还没结束的右端点**，堆的大小就是当前重合数；
> ③ 贪心——每次砍**当前最大值**，大根堆让「当前最大值」始终在堆顶。
> 三道题的代码量都不大，难点全在「堆里到底该放什么」和「什么时候弹」这两句话上。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 合并K个有序链表 | 牛客 [65cfde9e5b9b4cf2b6bafa5f3ef33fa6](https://www.nowcoder.com/practice/65cfde9e5b9b4cf2b6bafa5f3ef33fa6) | [Code01_MergeKSortedLists.cpp](../cpp/class027/Code01_MergeKSortedLists.cpp) | 函数题 `ListNode* mergeKLists(vector<ListNode*>&)`；文件内附带本地自测 main（`k` + 每条链表长度与元素） |
| 最多线段重合问题 | 牛客 [1ae8d0b6bb4e4bcdbf64ec491f63fc37](https://www.nowcoder.com/practice/1ae8d0b6bb4e4bcdbf64ec491f63fc37)；LeetCode 253 会员题 [meeting-rooms-ii](https://leetcode.cn/problems/meeting-rooms-ii/)；同型非会员题 [divide-intervals-into-minimum-number-of-groups](https://leetcode.cn/problems/divide-intervals-into-minimum-number-of-groups/) | [Code02_MaxCover.cpp](../cpp/class027/Code02_MaxCover.cpp) | ACM 模式：多组数据读到 EOF，每组先 `n`，再 `n` 行 `l r`，输出最多重合数 |
| 将数组和减半的最少操作次数 | LeetCode [2208](https://leetcode.cn/problems/minimum-operations-to-halve-array-sum/) | [Code03_MinimumOperationsToHalveArraySum.cpp](../cpp/class027/Code03_MinimumOperationsToHalveArraySum.cpp) | 函数题 `int halveArray(vector<int>&)`（两个版本 `halveArray1` / `halveArray2`）；文件内附带本地自测 main（`n` + 数组） |
| 对拍 / 边界测试 | — | [tests.cpp](../cpp/class027/tests.cpp) | 无输入，运行输出 `all pass` |

---

## 1. 合并K个有序链表

### 题目描述

给定 `k` 条各自**升序**的单链表（可能有空链表），把它们合并成一条升序链表，返回合并后的头节点。要求不额外复制节点，只改 `next` 指针。

### 思路推导（保留原作者推导顺序）

**第一步：先想清楚「候选」是什么。**

k 条链表各自已经有序，所以任意时刻，整个答案的下一节点**只可能**是这 k 条链表「当前还没被接走的那一段的头」之一。也就是说，候选集合大小恒为 k，而不是全部 N 个节点。

**第二步：候选集合要反复取最小 → 小根堆。**

把 k 个候选头全部压进小根堆，堆顶就是全局最小的那个节点。取走它之后，它所在的链表会露出新的头（`cur.next`），把这个新头再压进堆，候选集合又恢复成 k 个。于是每一步都是「弹堆顶 → 接到答案尾部 → 把它的 next 压回去」。

**第三步：第一个节点的特殊处理。**

原作者先单独 `poll()` 出一个节点当总头部 `h`，用 `pre` 指向答案链表的尾：

```cpp
ListNode* h = heap.top(); heap.pop();
ListNode* pre = h;
if (pre->next != nullptr) heap.push(pre->next);
```

这样 `pre` 一开始就有实体，后面循环里就能统一写成 `pre->next = cur; pre = cur;`，不必在循环里判断「答案链表是不是还空着」。这是很典型的哑头节点替代技巧——只是这里没用哑节点，而是用「先取一个真节点」达到同样效果。

**第四步：主循环。**

```cpp
while (!heap.empty()) {
    ListNode* cur = heap.top(); heap.pop();
    pre->next = cur;
    pre = cur;
    if (cur->next != nullptr) heap.push(cur->next);
}
```

注意顺序：**先接上 `cur`，再把 `cur->next` 压堆**。如果先压堆再接，堆里会混进一个「还被挂在原链表上」的节点，虽然本题不会出错，但语义上容易把自己绕进去。

### 状态定义

- 堆内元素：k 条链表「当前未合并部分的头节点」；
- 已确定部分：从 `h` 到 `pre` 的一条链，是全体已弹出节点的升序排列；
- 不变量：堆中节点值 ≥ `pre->val`（因为每次弹的都是最小候选）。

### 转移

`pre` 的下一节点 = 堆中最小候选 = `heap.top()`；弹出后把该候选的后继压堆。

### 复杂度

设节点总数为 N、链表条数为 k：每个节点进堆一次、出堆一次，每次 O(log k)，总计 **O(N log k)**；堆空间 O(k)，答案复用原节点，额外空间 O(k)。

### 易错点

1. **空链表不能入堆**。`arr` 里可能有 `nullptr`，直接压进去比较器会解引用空指针。
2. **全空要返回 `nullptr`**，原代码用 `if (heap.isEmpty()) return null;` 兜住。
3. **C++ 的比较器方向和 Java 相反**。Java 写 `(a, b) -> a.val - b.val` 得到小根堆；C++ 的 `priority_queue` 默认是**大根堆**，所以要写 `a->val > b->val`。另外用 `>` 而不是做减法，避免 `a.val - b.val` 在极端取值下溢出（Java 里其实也有这个隐患）。
4. **弹出后取 `next` 的时机**：必须在把 `cur` 接进答案之后，且压堆前判空。

完整代码见 [Code01_MergeKSortedLists.cpp](../cpp/class027/Code01_MergeKSortedLists.cpp)。

---

## 2. 最多线段重合问题

### 题目描述

给 `n` 条线段 `[l, r]`，求「被最多条线段同时覆盖的点」上的覆盖条数。

本题有三个链接，语义上有一处**细微但致命**的区别，原作者专门写在了注释里：

- 课上 / 牛客 / LeetCode 253（会议室 II）：认为 `[1,4]` 和 `[4,5]` 可以**严丝合缝接在一起**，端点相接**不算**重合，即半开区间 `[l, r)`；
- LeetCode 2580（分成最少数量的组）：认为 `[1,4]` 和 `[4,5]` 在 `4` 这一点上**重合**，即闭区间 `[l, r]`。

体现在代码里就是一行：`heap[0] <= line[i][0]` 还是 `heap[0] < line[i][0]`。

> **注意**：原 Java 注释写「左闭右闭」，但 `compute()` 里用的是 `heap[0] <= line[i][0]`，实际执行的是**半开语义**，与后面「课上认为 [1,4]、[4,5] 不算重合」的注释一致。注释与代码不一致，这里**以代码行为为准**（转写不改行为），md 里据实说明。

### 思路推导（保留原作者推导顺序）

**第一步：按开始位置排序。**

所有线段按 `line[i][0]` 升序排，结束位置无所谓。排序之后，「当前处理到的这条线段的左端点」就是一条**从左往右推进的扫描线**，之前处理过的线段全都满足 `l ≤ 当前 l`。

**第二步：堆里装什么？**

装「已经开始的线段中，还没结束的那些的右端点」。因为扫描线只会往右走，当前考察的点就是 `line[i][0]`：

- 若堆顶（最小的右端点）`<= line[i][0]`，说明这条线段在当前点已经结束了（半开语义下右端点本身不算覆盖），**它以后也不可能再覆盖任何点**，可以永久弹出；
- 弹到堆顶 `> line[i][0]` 为止，此时堆里剩下的每一条，都满足 `l ≤ 当前点 < r`，也就是**全部覆盖当前点**。

于是 `size` 就是当前点的重合数。

**第三步：为什么最大值一定在某个左端点取到？**

重合数只在线段端点处发生变化：跨过某个 `r` 就少一条，跨过某个 `l` 就多一条。而我们是「先弹掉结束的，再加入当前这条」，得到的 `size` 正是**刚加入这条线段之后、在其左端点处**的重合数。任意一个内部点的重合数，等于它左侧最近的那个左端点处的重合数（中间没有线段开始或结束），所以扫完所有左端点取 max 就够了。

**第四步：手写堆。**

原作者没有用 `PriorityQueue`，而是自己写了 `add` / `pop` / `swap` 三个函数，堆顶在 0 位置：

- `add(x)`：放到 `size` 位置，然后一路和 `(i-1)/2` 比较上浮；
- `pop()`：把堆顶和 `--size` 位置交换（把最后一个元素挪到根），然后下沉：先选左右孩子里较小的 `best`，若 `best` 比 `i` 小就交换，直到叶子或不再变小。

这样做的原因是：`PriorityQueue<Integer>` 装箱开销大，10^4 级别反复 add/pop 时手写数组堆常数小很多。这也正是本集的主题——**堆结构本身很简单，手写一遍才知道每个下标在干什么**。

### 状态定义

- `line[0..n-1][2]`：按左端点升序排好的线段；
- `heap[0..size-1]`：小根堆，存「尚未结束的线段的右端点」；
- `ans`：扫描过程中出现过的最大 `size`。

### 转移

对每条线段 `i`：
`while (size > 0 && heap[0] <= line[i][0]) pop();` → `add(line[i][1]);` → `ans = max(ans, size);`

`pop()` 内部：`swap(0, --size)` 后从根下沉；`add()` 内部：放末尾后上浮。

### 复杂度

排序 O(n log n)，每条线段至多进堆一次、出堆一次，每次 O(log n)，总计 **O(n log n)**；`line` 与 `heap` 都是长度 10001 的静态数组，空间 O(n)。

### 易错点

1. **`<=` 与 `<` 决定题目语义**，抄错一个符号就是另一个题（253 vs 2580）。
2. **排序比较器只比 `a[0]`**，必须满足严格弱序，不能写 `a[0] - b[0]` 之外的乱七八糟条件；C++ 的 `sort` 对不满足严格弱序的比较器会越界崩溃（Java 的 `TimSort` 会直接抛 `IllegalArgumentException`）。
3. **`int[][]` 在 C++ 里不能直接 `sort` 行**。转写时把 `int line[MAXN][2]` 换成 `array<int,2> line[MAXN]`，这样 `sort(line, line + n, cmp)` 排的是「整行」，`line[i][0]` 的写法完全不变。
4. **堆的清空**：`compute()` 一进来就 `size = 0`，多组数据复用时必须重置，否则上一组残留会串到下一组。
5. **零长度线段 `[l,l]`**：半开语义下它不覆盖任何点，但本算法在它自己的那一轮会把它算进 `size`（因为它是「刚加入的」）。正常题面数据都满足 `l < r`，测试里也据此生成；若真出现 `l == r`，需要单独考虑——这是原算法的一个边界瑕疵，转写保留原行为，未改动。
6. **手写堆的 `pop()` 在 `size` 变成 0 时**：`swap(0, --size)` 会变成 `swap(0, 0)`，无害；但不能在 `size == 0` 时调用。

关键片段（`compute()` 主循环）：

```cpp
for (int i = 0; i < n; i++) {
    while (size > 0 && heap[0] <= line[i][0]) pop();
    add(line[i][1]);
    ans = max(ans, size);
}
```

完整代码见 [Code02_MaxCover.cpp](../cpp/class027/Code02_MaxCover.cpp)。

### 同一份思路的另外两个函数

- `minMeetingRooms`：把「按 `l` 排序 + 小根堆存 `r` + `heap.top() <= l` 就弹」原样用 `priority_queue<int, vector<int>, greater<int>>` 再写一遍，对应 LeetCode 253；
- `minGroups`：唯一区别是把 `<=` 改成 `<`，即端点相接算重合，对应 LeetCode 2580。

三个函数放同一个文件里，正好把「语义差异只在一个比较符号」这件事摆在明面上。

---

## 3. 将数组和减半的最少操作次数

### 题目描述

给定正整数数组 `nums`，每次操作可以任选一个数把它**减半**（变成原来的一半，允许小数），问最少多少次操作能让数组总和**至少减少一半**。数据范围：`1 <= nums.length <= 10^5`，`1 <= nums[i] <= 10^7`。

### 思路推导（保留原作者推导顺序）

**第一步：贪心结论——每次砍当前最大的数。**

设当前总和为 `S`，目标是让「减少量」达到 `S/2`。每次操作减少的量恰好是「被砍的那个数的一半」，所以要让减少量尽可能大，就应该砍当前最大的数。交换论证：如果某一步砍的不是最大值 `M` 而是 `x < M`，把这一步换成砍 `M`，减少量不会变小，且 `M` 砍完变成 `M/2` 后仍然是「更大的那个」，后续只会更有利。所以「每步砍最大值」不会比任何方案差。

结论：**贪心，大根堆维护当前最大值**。

**第二步：版本一，`double` 大根堆（对应 Java 的 `PriorityQueue<Double>`）。**

```cpp
priority_queue<double> heap;           // C++ 默认就是大根堆
double sum = 0;
for (int num : nums) { heap.push(num); sum += num; }
sum /= 2;                              // sum 变成「要减少的目标」
for (double minus = 0, cur; minus < sum; ans++, minus += cur) {
    cur = heap.top() / 2; heap.pop(); heap.push(cur);
}
```

注意原作者那个 `for` 循环把「取堆顶、除二、压回、累加减少量、ans++」全塞进了循环头，读起来绕，但语义就是「只要还没减够一半就再来一次」。

**第三步：版本二，手写大根堆 + 定点数。**

`double` 版本的常数大（堆里存 8 字节浮点 + `priority_queue` 的间接层），而且浮点累加有误差风险。原作者改成：

- 每个数先 **左移 20 位**存进 `long long`：`heap[i] = (long long) nums[i] << 20;`
- 之后「减半」就是 `heap[0] /= 2`，整数右移，完全避开浮点；
- `sum` 也是同一套定点数，`sum /= 2` 之后直接和 `minus` 比较；
- 手写 `heapify` 维护大根堆。

为什么是 20 位：`nums[i] ≤ 10^7` 只占 24 个二进制位，左移 20 位后是 44 位；`n ≤ 10^5`，总和最多 `10^5 × 10^7 × 2^20 ≈ 1.05 × 10^18`，`long long` 上限 `9.22 × 10^18`，放得下。而 20 位小数精度是 `2^-20 ≈ 9.5 × 10^-7`，相对每个数本身小到可以忽略，除不尽时截断带来的偏差远小于 1，不会影响「是否已经减半」的判断（这也是原作者这份代码能 AC 的原因）。

**第四步：为什么 `halveArray2` 的循环里先除再累加。**

```cpp
for (long long minus = 0; minus < sum; ans++) {
    heap[0] /= 2;
    minus += heap[0];
    heapify(0);
}
```

`heap[0] /= 2` 之后再累加，累加的是「这次实际减少的量」（砍掉的那一半），和版本一里 `cur = heap.top()/2; minus += cur` 完全对应。顺序不能反：先累加再除，累加的就成了整个数。

### 状态定义

- 大根堆：当前所有数的（定点）值；
- `sum`：目标减少量 = 初始总和 / 2；
- `minus`：已经减少的总量；
- `ans`：操作次数。

### 转移

每轮：取堆顶（当前最大值）→ 除以 2 → 压回堆 → `minus += 新值` → `ans++`，直到 `minus >= sum`。

### 复杂度

设答案为 `ans`：每次操作是一次 `pop` + 一次 `push`（或一次 `heapify`），O(log n)，总计 **O((n + ans) log n)**，其中 `ans` 的量级约为「让总和减半所需的砍次数」，最坏不超过 `n · log2(max)` 这个量级。空间 O(n)。

### 易错点

1. **`sum` 必须用 `long long`**。`10^5 × 10^7 = 10^12`，`int` 直接溢出；版本二再左移 20 位后到 `10^18`，更只能用 64 位。
2. **左移要强转**：`(long long) nums[i] << 20`。若写成 `nums[i] << 20`，`int` 左移 20 位在 `nums[i] > 2047` 时就溢出（C++ 里有符号左移溢出是 UB）。
3. **`heap[0] /= 2` 是整除截断**，这正是定点数的设计：小数部分被丢掉的量 ≤ `2^-20`，可以接受。
4. **两个版本都要保留**：`halveArray1`（`double`）直观、`halveArray2`（定点 + 手写堆）快且稳；提交 LeetCode 时任选一个改名为 `halveArray` 即可。
5. **`MAXN = 100001`** 对应 `n ≤ 10^5`，`size = nums.length` 直接当堆大小用，不能再多放。

关键片段（`halveArray2` 的建堆与主循环）：

```cpp
size = nums.size();
long long sum = 0;
for (int i = size - 1; i >= 0; i--) {
    heap[i] = (long long) nums[i] << 20;
    sum += heap[i];
    heapify(i);              // 从后往前 heapify，等价于 O(n) 建堆
}
sum /= 2;
for (long long minus = 0; minus < sum; ans++) {
    heap[0] /= 2;
    minus += heap[0];
    heapify(0);
}
```

完整代码见 [Code03_MinimumOperationsToHalveArraySum.cpp](../cpp/class027/Code03_MinimumOperationsToHalveArraySum.cpp)。

---

## C++ 移植要点

| Java | C++17 | 说明 |
| --- | --- | --- |
| `PriorityQueue<ListNode>((a,b)->a.val-b.val)` | `priority_queue<ListNode*, vector<ListNode*>, Cmp>`，`Cmp` 写 `a->val > b->val` | Java 的小根堆比较器在 C++ 里要**反向**写，因为 `priority_queue` 默认大根堆 |
| `PriorityQueue<Integer>`（默认小根堆） | `priority_queue<int, vector<int>, greater<int>>` | 加 `greater<int>` 才是小根堆 |
| `PriorityQueue<Double>((a,b)->b.compareTo(a))` | `priority_queue<double>` | 默认即大根堆，不用自定义比较器 |
| `Arrays.sort(line, 0, n, (a,b)->a[0]-b[0])` | `array<int,2> line[MAXN]` + `sort(line, line+n, λ)` | C++ 的二维原生数组不能按行排序，换 `std::array` 后 `line[i][0]` 写法不变 |
| `Arrays.sort(meeting, (a,b)->a[0]-b[0])` | `sort(meeting.begin(), meeting.end(), λ)` | 传入引用，和 Java 原地排序一致 |
| `StreamTokenizer` + `PrintWriter` | `cin` / `cout` + `ios::sync_with_stdio(false)` | 多组数据用 `while (cin >> n)` 读到 EOF |
| 类内 `static int[] heap` | `inline static int heap[MAXN]`（C++17） | 免去类外定义，多个 cpp 一起 include 也不会重复定义 |
| `long`（64 位） | `long long` | Java 的 `long` 是 64 位，C++ 的 `long` 在 Windows 上只有 32 位，必须用 `long long` |
| `swap(i, j)` 成员方法 | 同名静态成员函数 | 类内调用会优先解析到成员，遮蔽 `std::swap`，行为符合预期（不要写 `using namespace std;` 后直接调 `swap(a,b)` 混淆） |

另外两点：

- **类内静态数组的初始化**：`inline static` 保证每个数组只有一份定义，`tests.cpp` 同时 include 三个 cpp 也不会链接冲突（三个类的数组成员名都叫 `heap` / `size`，但属于不同类，不冲突）。
- **`#ifndef NO_MAIN`**：三份实现文件都用它包住 `main`，`tests.cpp` 里 `#define NO_MAIN` 后 include 即可拿到全部函数，不会出现多个 `main`。

## 正确性验证

[tests.cpp](../cpp/class027/tests.cpp) 实际跑了以下检查（编译 0 error、0 warning，运行输出 `all pass`）：

**Code01 合并K个有序链表**
- 400 组随机小数据（k ≤ 6，每条长度 ≤ 6，含空链表、重复值、负数值）：与「两两归并」的独立实现比对，同时验证结果等于全体元素排序后的序列；
- 全空输入 → 必须返回 `nullptr`；
- k = 1 → 原样返回；
- 大边界：1000 条链表、共 100000 个节点，结果与排序后的全量序列一致，并用步数上限检测链表是否成环。

**Code02 最多线段重合**
- 500 组随机小数据（n ≤ 12，坐标 0..12，保证 `l < r`）：`compute()` 与「枚举左端点 O(n²) 暴力」比对（半开语义）；`minMeetingRooms` 与同一暴力比对；`minGroups` 与**闭区间**暴力比对（验证 `<=` / `<` 的语义差异确实被正确实现）；
- 大边界：n = 10000（`MAXN = 10001`），与「扫描线 + map 差分」的独立实现交叉验证；
- 极端形状：10000 条完全相同的线段 → 答案必须是 10000；10000 条互不相交的线段 → 答案必须是 1。

**Code03 数组和减半**
- 500 组随机数据（值 ≤ 1024，保证 `double` 全程精确）：`halveArray1`、`halveArray2`、`multiset` 模拟三者结果必须完全一致；
- 200 组小数据（n ≤ 5，值 ≤ 32）：用 **BFS 真暴力**（不假设「一定砍最大值」，搜所有分支）验证贪心确实是最少操作次数；
- 大边界：n = 100000、每个数都是 1e7，`halveArray2` 与 `multiset` 模拟一致（结果为 100000）；
- 边界：n = 1 时 `[1]` 与 `[10^7]` 都应返回 1。

## 本集小结

三道题其实是同一个套路的三种外衣：**先想清楚「候选集合」是什么，再想清楚「什么时候它过期」，剩下的交给堆**。

- 合并 k 条链表：候选是 k 个链表头，过期条件是「被取走」——取走一个就补一个，堆大小恒为 k；
- 线段重合：候选是「还没结束的右端点」，过期条件是「右端点 ≤ 当前左端点」——堆大小就是答案；
- 数组减半：候选是「当前所有数」，过期条件是「它不再最大」——所以用大根堆，每次砍堆顶。

三个易错点集中记一下：比较器方向（C++ 的 `priority_queue` 默认大根堆）、`<=` 与 `<` 的语义、以及 Java `long` 到 C++ 必须写 `long long`。剩下的就是手写堆的下标细节——`(i-1)/2` 上浮、`2i+1` / `2i+2` 下沉，多写两遍就成肌肉记忆了。