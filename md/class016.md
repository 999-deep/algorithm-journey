# 016【入门】双端队列-双链表和固定数组实现

> 视频：[算法讲解016（B站 · 左程云）](https://www.bilibili.com/video/BV1PM4y1p7N5)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：双端队列要求"两端都能 O(1) 进出"，双链表天生满足；用固定数组实现则要自己维护一个环形空间。原 Java 给两版：一版把活交给 `LinkedList`（内部就是双向链表），一版用 `数组 + l/r/size` 手工绕环。**重点在第二版**：为什么不能拿 `l == r` 判空满，空插入为什么必须先归位，以及两端下标怎么绕。

**先学什么**：PPT 第 1 页原话是「**前置知识：双链表**」，并注明「建议：用双链表实现双端队列比较初级，会的可以跳过；但是用固定数组的实现双端队列值得听」。双链表在 [009 单双链表及其反转-堆栈诠释](../notes/class009.html)；数组实现栈和队列的底子在 [013 队列和栈-链表、数组实现](../notes/class013.html)；前一集 [015 栈的入门题目-最小栈](../notes/class015.html) 给的是"开辅助结构"的套路，本集换成"不开额外结构，靠下标算"。

## 题目目录

- [设计循环双端队列（LeetCode 641，链表版 / 定长数组版）](#p1)

**文件**：只有一个实现文件 [CircularDeque.cpp](../cpp/class016/CircularDeque.cpp)，内含 `CircularDeque::MyCircularDeque1`（双链表）与 `CircularDeque::MyCircularDeque2`（定长数组）两个嵌套 struct；对拍在 [tests.cpp](../cpp/class016/tests.cpp)。

---

## 一、Code01：设计循环双端队列（LeetCode 641）

**关键观察**：双端队列是队列和栈的合体——队列是"一端进、另一端出"，栈是"同一端进出"，双端队列允许四种组合。要四种全 O(1)，底层必须**两端都能 O(1) 定位**：要么双向链表（有 head/tail），要么环形数组（下标算一下就绕回去）。单链表、普通顺序数组都不行，一个方向 O(n)。

### 版本一：交给双向链表

原文件里的注释一共只有两句，两句都把取舍说透了。链表版这句是：「其实内部就是双向链表。常数操作慢，但是 leetcode 数据量太小了，所以看不出劣势。」

**做法**：`std::deque<int>` + `size` + `limit`，八个接口一行一个：

| 题目接口 | C++ |
| --- | --- |
| `insertFront` / `insertLast` | `push_front` / `push_back` |
| `deleteFront` / `deleteLast` | `pop_front` / `pop_back` |
| `getFront` / `getRear` | `front` / `back` |
| `isEmpty` / `isFull` | `size == 0` / `size == limit` |

**价值**：这版是"接口对照表"，写数组版之前先用它把题意跑通；缺陷是每个元素多两个指针，每次插入都要分配结点。

### 版本二：定长数组 + l / r / size（重点）

**关键观察**：数组长度就是容量 `k`，**一个格子都不多开**；`l` 指队头位置、`r` 指队尾位置、`size` 计数。下标走到头就绕回 0。原作者不写 `%`，改写 `r == limit - 1 ? 0 : (r + 1)`——一次比较换一次取模。

**为什么必须用 `size`，不能拿 `l == r` 判空满**：环上 `l == r` 既可能是空（刚删完）也可能是满（转了一整圈），从下标本身分不出来。要么多一个计数器，要么故意空一格。计数器代价最小，也顺手让 `isEmpty` / `isFull` 变成两次比较。

**关键一步**（四个方向的下标平移 + 空插入归位）：

```cpp
// insertLast
if (isEmpty()) { l = r = 0; deque[0] = value; }
else { r = r == limit - 1 ? 0 : (r + 1); deque[r] = value; }
size++;
// insertFront
if (isEmpty()) { l = r = 0; deque[0] = value; }
else { l = l == 0 ? (limit - 1) : (l - 1); deque[l] = value; }
size++;
// deleteFront
l = (l == limit - 1) ? 0 : (l + 1); size--;
// deleteLast
r = r == 0 ? (limit - 1) : (r - 1); size--;
```

**两个方向不对称**：`l` 增是 `l+1`、`r` 减是 `r-1`，一处抄反整个结构就废，抄的时候别凭手感。

**空插入为什么必须先 `l = r = 0`**：删除只移指针、不清元素，`l` 和 `r` 停在哪里全是插入删除的历史；这时若直接 `r+1` 写进去，`l` 可能还留在别处，`getFront()` 就会去读一个从没写过的格子。本次用 tmpdir 对照程序把重置分支去掉实测（构造后直接插入）：

```
NoReset insertLast(9): true getFront=0 getRear=9 size=1 l=0 r=1
NoReset insertFront(9): true getFront=9 getRear=0 size=1 l=4 r=0
```

两条都是"插入返回 true、但另一端读到脏值"。

**旧稿这里只说对了一半，已核对更正**：从 `size == 1` 删到空，状态必然满足 `l == (r+1) mod k`，此时不重置也会自动对齐（`insertLast` 后 `l == r`，`insertFront` 后 `l == r`）。**真正必错的是刚构造完的第一次插入**——构造时 `l == r == 0`，`insertLast` 若走 `r+1` 就变成 `l=0, r=1`，`getFront()` 读到的是没写过的 `deque[0]`。所以这一行不是"防御性冗余"，而是覆盖构造后首插的必需分支。

**边界与易错**：

1. `l == r` 判空满——物理上不可能区分，必须 `size`。
2. 空插入不归位——构造后第一次插入必错（见上），删空后靠运气。
3. `insertFront` 与 `insertLast`、`deleteFront` 与 `deleteLast` 的下标方向抄反。
4. 空时 `getFront` / `getRear` 返回 `-1` 是**题面要求**，不是"未定义"。
5. 每条删除路径都要 `size--`，漏一条就会永远"看起来不空"。
6. `vector<int> deque; deque.assign(k, 0)` 才把 k 个格子都清成 0（对应 Java `new int[k]` 的自动清零）；换成裸 `new int[k]` 就可能读到未初始化内存。
7. `deque` 这个成员名会遮蔽 `std::deque`：在成员函数里再写 `deque<int> tmp;` 直接编译报错（本次实测 `error: expected primary-expression before 'int'`），要写 `std::deque<int>`。

**自测**：LeetCode 官方样例（`k = 3`）实跑：

```
insertLast(1)=true  insertLast(2)=true  insertFront(3)=true  insertFront(4)=false
getRear()=2  isFull()=true  deleteLast()=true  insertFront(4)=true  getFront()=4
```

（本次已运行，见折叠区）。抓错样例：`k = 1` 时 `insertFront(5)` 之后 `getFront()` 与 `getRear()` 必须都是 5，删空后 `getFront()` 必须是 `-1`（tests 第一组就是它）。

**复杂度**：八个操作全 O(1)；空间 O(k)。数组版严格 k 个 int、内存连续、无结点分配；链表版每元素多两个指针加一次 `new`。原作者的取舍原话：「自己用数组实现，常数操作快，但是 leetcode 数据量太小了，看不出优势」——数据小时两者都过，真到百万次操作数组版通常快一档。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 链表容器 | `Deque<Integer> deque = new LinkedList<>()` → `std::deque<int>`：`offerFirst/offerLast` → `push_front/push_back`，`pollFirst/pollLast` → `pop_front/pop_back`，`peekFirst/peekLast` → `front/back` |
| 定长数组 | `int[] deque = new int[k]`（堆，自动清零）→ `vector<int> deque` + `assign(k, 0)`；C++ 数组版没有长度字段可查，仍要自己存 `limit` |
| 命名冲突 | 成员名 `deque` 遮蔽 `std::deque`，成员函数里要写全 `std::deque<int>`（实测会编译报错） |
| 返回类型 | `boolean` → `bool`，返回值直接写 `true/false`；`size` 与 `limit` 都是 `int`，无 `size_t` 混用 |
| 内部类 | `MyCircularDeque1/2` 原是 `CircularDeque` 的内部类，C++ 保留为嵌套 struct，访问写 `CircularDeque::MyCircularDeque2` |
| 入口 | 原 Java **没有** `main`，cpp 同样没有 main（纯设计题）；编译时用 `-c` 或由 tests.cpp `#include` 后一起链接。因此本文件也没有 `#ifndef NO_MAIN` 包裹 |
| 类名 | 提交 LeetCode 时把 `MyCircularDeque2` 改名 `MyCircularDeque`，构造方法同名 |

数据范围：LeetCode 641 的 `k` 与总操作次数都很小（作者原话"数据量太小"），`value` 为正整数；两个版本在题意内都不会溢出。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++ -std=c++17 -O2 -Wall -c` 编译 `cpp/class016/CircularDeque.cpp`，0 error、0 warning。直接 `-o exe` 会报 `undefined reference to WinMain`——本文件没有 main，属于正常，不是代码问题。
- 编译并运行 `cpp/class016/tests.cpp`：0 error、0 warning，输出 `all pass`，耗时 0.6 s ~ 2.4 s（随机器负载浮动）。
- 官方样例单独打印（tmpdir 下临时程序，不入库）：

```
true true true false
2 true true true 4
```

- tests 检查内容：独立的 `RefDeque` 参考实现（`vector` 头插头删 O(k)）与两个版本三方对拍，每步比返回值，并断言 `size <= limit`、`l / r` 下标合法、底层容器长度仍为 `k`、三方 `size` 一致；排空后再从头取到尾比序列，再塞满 k 个从尾取到头。
- 对拍规模：`k = 1` 手工边界（唯一格子反复插删、空时 `getFront/getRear` 必须是 -1）；LeetCode 官方样例；`k = 1..8` 各 3000 步随机操作；20 轮随机 `k ∈ [1, 60]` 各 5000 步（值池含 0、±1、±2、7、±100、`INT_MAX`、`INT_MIN`、±123456789，专门压环边界）；`k = 1000` 且 500000 步。
- 陷阱对照（tmpdir 临时程序）：去掉空插入的 `l = r = 0` 重置分支后，`insertLast(9)` 得 `getFront=0 / getRear=9`，`insertFront(9)` 得 `getFront=9 / getRear=0`——插入报告成功，另一端读到脏值。
- 待核实：LeetCode 641 现行题面对 `k` 与总操作次数的上限（旧稿写"2000 量级"，未逐字核对题面）。这只影响评测规模，不影响本实现正确性；数组版对任意 `k` 都成立。

</details>
