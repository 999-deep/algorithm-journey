# 016【入门】双端队列-双链表和固定数组实现

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

本集只有一道设计题：用两种底层结构实现容量固定的循环双端队列。原作者给的是「双向链表版」和「环形数组版」两份实现，用来体会同一组接口在不同常数下的差别。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 设计循环双端队列 | LeetCode 641 | [CircularDeque.cpp](../cpp/class016/CircularDeque.cpp) | 无 main，LeetCode 接口题（构造函数 + 8 个方法） |
| 本集对拍/边界测试 | — | [tests.cpp](../cpp/class016/tests.cpp) | 随机操作对拍，输出 `all pass` |

---

## 一、设计循环双端队列（LeetCode 641）

### 题目描述

设计一个容量为 `k` 的循环双端队列，支持以下操作：

- `insertFront(value)`：向队头插入，成功返回 `true`
- `insertLast(value)`：向队尾插入，成功返回 `true`
- `deleteFront()`：删除队头元素，成功返回 `true`
- `deleteLast()`：删除队尾元素，成功返回 `true`
- `getFront()` / `getRear()`：取队头 / 队尾元素，空时返回 `-1`
- `isEmpty()` / `isFull()`：判空 / 判满

队列满时插入返回 `false`，队列空时删除返回 `false`。

### 思路推导（保留原作者顺序）

原作者在同一个类里写了两版，并明确说了取舍：

> 其实内部就是双向链表。常数操作慢，但是 leetcode 数据量太小了，所以看不出劣势。

> 自己用数组实现，常数操作快，但是 leetcode 数据量太小了，看不出优势。

这里「双端队列」和「双向链表」不是巧合：双端队列要求两端都能 O(1) 进、O(1) 出，而单链表只能在一端 O(1)；双向链表（带 head/tail 两个指针，或者干脆用现成的 `std::deque`）刚好满足。所以第一版直接把活交给语言标准库的 deque —— 它的典型实现就是一串固定大小的块 + 中控数组，本质仍然是「双向」。

第二版是重点，作者用**固定长度数组 + 两个下标 l、r** 手工模拟环形空间：

- 数组长度就是容量 `k`，不开额外空间；
- `l` 指向当前队头元素所在下标，`r` 指向当前队尾元素所在下标；
- 下标超过 `k-1` 就绕回 0，也就是取模。作者没有写 `%`，而是写成 `r == limit - 1 ? 0 : r + 1`，因为对 2 的幂之外的数取模比一次比较慢，而这里比较的代价是常数且可预测；
- 再用一个 `size` 记录元素个数。**没有用 `l == r` 判空或判满** —— 这是环形队列的经典坑：`l == r` 既可能是空也可能是满，必须额外一个计数器（或者刻意空一格）才能区分。作者选的是计数器，代价最小。

有了 `size`，判空判满就退化成两个比较，插入删除只需要维护 `l`、`r`、`size` 三个量：

- `insertFront`：`l` 往前挪一格（`0` 绕到 `k-1`），写入；
- `insertLast`：`r` 往后挪一格（`k-1` 绕到 `0`），写入；
- `deleteFront`：`l` 往后挪一格，`size--`；
- `deleteLast`：`r` 往前挪一格，`size--`。

还有一个容易漏的分支：**在空队列里插入**。此时 `l` 和 `r` 可能因为之前的删除操作停在任何位置（删除只动指针不清元素），必须先 `l = r = 0` 把两个指针拉回同一点，再写 `deque[0]`。原作者在 `insertFront` 和 `insertLast` 里都显式写了这个分支，不能省 —— 省了就会出现「空队列插入后 getFront 拿到旧值」的 bug。

### 状态定义

数组版的状态是四元组 `(deque, l, r, size)`：

| 变量 | 含义 |
| --- | --- |
| `deque[0..k-1]` | 环形缓冲区，有效元素只在 `[l..r]` 沿环走 `size` 步的范围内 |
| `l` | 队头下标 |
| `r` | 队尾下标 |
| `size` | 当前元素个数，`0 <= size <= k` |
| `limit` | 容量 `k` |

不变量：`size == 0` 时 `l`、`r` 无意义（下次插入时重置为 0）；`size > 0` 时，从 `l` 沿正方向走 `size-1` 步恰好到 `r`，且 `0 <= l, r < k`。

链表版的状态更简单：`deque`（双端队列本身） + `size` + `limit`，容器自己管头尾。

### 状态转移

| 操作 | 链表版 | 数组版 |
| --- | --- | --- |
| `insertFront(x)` | 满则 false；否则 `push_front(x)`，`size++` | 满则 false；空则 `l=r=0, deque[0]=x`；否则 `l = (l==0 ? k-1 : l-1), deque[l]=x`；`size++` |
| `insertLast(x)` | 满则 false；否则 `push_back(x)`，`size++` | 满则 false；空则 `l=r=0, deque[0]=x`；否则 `r = (r==k-1 ? 0 : r+1), deque[r]=x`；`size++` |
| `deleteFront()` | 空则 false；否则 `pop_front()`，`size--` | 空则 false；否则 `l = (l==k-1 ? 0 : l+1)`，`size--` |
| `deleteLast()` | 空则 false；否则 `pop_back()`，`size--` | 空则 false；否则 `r = (r==0 ? k-1 : r-1)`，`size--` |
| `getFront()` | 空返 -1，否则 `front()` | 空返 -1，否则 `deque[l]` |
| `getRear()` | 空返 -1，否则 `back()` | 空返 -1，否则 `deque[r]` |
| `isEmpty()` | `size == 0` | `size == 0` |
| `isFull()` | `size == limit` | `size == limit` |

### 复杂度

- 时间：8 个操作全部 O(1)。链表版是若干次指针操作；数组版每次只是几次比较 + 一次下标赋值。
- 空间：O(k)。链表版除 k 个元素外还有每个结点的指针开销（实际常数更大），数组版严格 `k` 个 int。

原作者强调「数据量太小看不出差别」，指的是 LeetCode 641 的操作次数上限只有 2000 量级、k 也很小，链表多出来的常数被完全稀释。真到百万次操作的场景，数组版因为内存连续、无结点分配，通常会快一个档次。

### 易错点

1. **用 `l == r` 判空/判满**。环形缓冲区里两者无法区分，必须额外维护 `size`（本题采用）或故意留一个空位。
2. **空队列插入不重置指针**。`l`、`r` 在删空后是「脏」的，直接 `l-1` 写入会让 `getFront`/`getRear` 读到错误位置；必须先 `l = r = 0`。
3. **取模写错方向**。`insertFront` 是 `l` 减一绕回 `k-1`，`insertLast` 是 `r` 加一绕回 `0`，两者不对称，很容易抄反。
4. **删除后没有把 `size` 减到 0 就继续删**。判空只看 `size`，所以 `size` 必须先减、且每一路都要减到，漏一处就会让空队列「看起来不空」。
5. **Java 的 `new int[k]` 默认全 0**：C++ 用 `vector<int>(k)` 也是全 0，这点一致；但如果换成 `new int[k]` 裸数组就要注意别读未初始化内存。

---

## C++ 移植要点

1. **内部类 → 嵌套 struct**。原 Java 是 `public class CircularDeque` 里套两个 `class MyCircularDeque1/2`，C++ 里写成 `struct CircularDeque { struct MyCircularDeque1 {...}; struct MyCircularDeque2 {...}; };`，类名、方法名、字段名（`size`、`limit`、`l`、`r`、`deque`）逐一保留。
2. **`Deque<Integer>` → `std::deque<int>`**。`offerFirst/offerLast/pollFirst/pollLast/peekFirst/peekLast` 分别对应 `push_front/push_back/pop_front/pop_back/front/back`。Java 的 `pollFirst` 空时返 null、`peekFirst` 空时返 null，这里因为外层已经用 `size` 判过空，语义等价。
3. **`int[] deque = new int[k]` → `vector<int> deque` + `assign(k, 0)`**。`assign` 保证长度恰为 k 且元素为 0，和 Java 默认值一致；不写成 `resize`，避免容器被复用后残留旧长度。
4. **没有 `null`**，所以空队列的「取不到」只能用 `-1` 表达 —— 这正是题面要求，和 Java 版一致。
5. **无需 `#ifndef NO_MAIN` 之外的输入输出**：本题是 LeetCode 接口题，原 java 没有 main，C++ 也不写 main，只留 `#ifndef NO_MAIN` 兼容 tests.cpp 的 include。
6. **提交方式**：LeetCode 只认 `MyCircularDeque` 这一个类。提交时把 `MyCircularDeque2`（或 1）从 `CircularDeque` 里摘出来、改名 `Solution`（或按题目要求 `MyCircularDeque`），构造函数同名即可。文件头注释已写明。
7. **常量折叠**：`limit` 是运行期构造参数，不能写 `constexpr`；`deque` 长度固定后不再变化，所以数组版不需要扩容逻辑，也就没有 `vector` 的 reallocation 风险。

## 正确性验证

[tests.cpp](../cpp/class016/tests.cpp) 实际执行了以下检查，运行输出 `all pass`：

1. **手工边界**：`k = 1` 时判空、判满、空取头尾（`-1`）、空删除（`false`）、插满后两端插入都失败、删空再插的顺序全过。
2. **LeetCode 官方样例**：`k = 3`，依次 `insertLast(1) / insertLast(2) / insertFront(3) / insertFront(4)=false / getRear()==2 / isFull / deleteLast / insertFront(4) / getFront()==4`。
3. **随机对拍**：`MyCircularDeque1`、`MyCircularDeque2` 与一份独立实现 `RefDeque`（用 `vector` 头插头删，O(k)，和两版写法都不同）三方比对。每次操作比对返回值，并断言 `size<=limit`、`l/r` 下标合法、`b.deque.size()==k`、`a.size==b.size==c.v.size()`。
4. **排空比对**：对拍结束后从头反复 `getFront + deleteFront` 直到空，检查三份实现取出的序列完全相同；再塞满、确认 `isFull` 与插入失败，然后从尾取到头，检查反向序列也相同。
5. **规模覆盖**：`k = 1..8` 各 3000 次操作；随机容量 1..60 共 20 轮、每轮 5000 次；**大边界 `k = 1000`、500000 次操作**，值域覆盖 `0, ±1, ±2, 7, ±100, INT_MAX, INT_MIN, ±123456789`。
6. **编译**：`g++ -std=c++17 -O2 -Wall` 编译 `CircularDeque.cpp`（`-c`）与 `tests.cpp` 均 0 error 0 warning。

## 本集小结

- 双端队列的本质要求是「两端都能 O(1) 进出」，双向链表天然满足；`std::deque` 是它的工程版实现。
- 环形数组版的关键三件套：**固定长度数组 + 取模绕回 + 独立 size 计数器**。`size` 是区分「空」和「满」的唯一可靠依据。
- 空队列插入必须先 `l = r = 0`，这是本题数组版唯一真正需要「想一下」的地方，其余都是机械的下标平移。
- 两版接口完全一致，性能差异只在常数；原作者特意保留两版，是为了让人看清「接口相同、底层不同」时该怎么选 —— 数据量小选好写的，数据量大选数组。