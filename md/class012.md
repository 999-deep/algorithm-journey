# 012【入门】链表入门题目-划分链表

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

本集只有一道题：LeetCode 86 分隔链表。它是「链表入门题目」里最典型的**原地重排**练习——
不许新建节点、不许拷贝值，只允许改 `next` 指针。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 分隔链表（Partition List） | LeetCode 86 | [PartitionList.cpp](../cpp/class012/PartitionList.cpp) | LeetCode 模式，直接调 `partition(head, x)`；本地 main 读 `n x` + n 个数，输出重排后的链表 |

原文件：`src/class012/PartitionList.java`，一个 java 对应一个 cpp，没有合并。

## 1. 分隔链表

### 题目描述

给你一个链表的头节点 `head` 和一个特定值 `x`，请你对链表进行分隔，使得所有**小于 `x`** 的节点都出现在
**大于或等于 `x`** 的节点之前。你应当**保留**两个分区中每个节点的初始相对位置。

即：结果 = （原链表中所有 `< x` 的节点，按原顺序）+（原链表中所有 `>= x` 的节点，按原顺序）。

测试链接：<https://leetcode.cn/problems/partition-list/>

### 思路推导（沿用原作者的推导顺序）

原作者没有走「把链表转成数组、stable_partition 再重建」这条偷懒路，因为题目要的是**改指针**，而且数组法要额外 O(n) 空间。
他抓的是这样一个观察：

1. 结果链表天然分成**两段**：一段全 `< x`，一段全 `>= x`。两段内部都保持原来的相对顺序。
2. 那就不需要排序、不需要比较大小以外的事——**遍历一遍，按 `< x` / `>= x` 把节点摘下来，分别往两条临时链表的尾部挂**。
3. 两条临时链表各自维护 `head` 和 `tail`：
   - `head` 用来回答「这条链表第一个节点是谁」，只在第一次插入时赋值；
   - `tail` 用来做尾插，保证**相对顺序**（后摘下来的节点一定挂在后面）。
4. 遍历时先把 `next = head.next` 存下来，再 `head.next = null` 把当前节点**彻底摘干净**。
   这一步是关键：摘干净之后，往哪条链表挂都不会把旧的后继带进去，最后两段拼接也不会成环。
5. 遍历结束：
   - 如果 `leftHead == null`（一个 `< x` 的节点都没有），结果就是 `rightHead`，**直接返回**。
     这里必须先判断再拼，否则 `leftTail` 是 `null`，`leftTail.next = rightHead` 会空指针。
   - 否则 `< x` 的区域有内容，把它和 `>= x` 的区域接起来：`leftTail.next = rightHead`（`rightHead` 可能是 `null`，
     接了也无害，正好是链表结尾），返回 `leftHead`。

一句话概括这个套路：**「两条链、四个指针、边遍历边摘边挂」**，这是链表 partition / 分组类题目的通用骨架
（后面的「链表按值分组」「奇偶链表」都是同一招）。

### 状态定义

| 变量 | 含义 |
| --- | --- |
| `leftHead` / `leftTail` | `< x` 区域的第一个节点 / 最后一个节点，初始都为 `null` |
| `rightHead` / `rightTail` | `>= x` 区域的第一个节点 / 最后一个节点，初始都为 `null` |
| `next` | 暂存当前节点的后继，防止摘节点时断链 |
| `head` | 当前正在处理的节点 |

### 转移

对每个节点 `head`（循环直到 `head == null`）：

```
next = head.next;      // 1. 先记住后面
head.next = null;      // 2. 把当前节点摘成孤立节点
if (head.val < x) {    // 3. 挂到 < x 的尾部
    if (leftHead == null) leftHead = head; else leftTail.next = head;
    leftTail = head;
} else {               //    或挂到 >= x 的尾部
    if (rightHead == null) rightHead = head; else rightTail.next = head;
    rightTail = head;
}
head = next;           // 4. 处理下一个
```

循环结束后 `leftTail.next = rightHead; return leftHead;`（`leftHead` 为空时提前返回 `rightHead`）。

### 复杂度

- 时间 `O(n)`：每个节点恰好被访问一次、挂一次、拼一次，没有嵌套循环。
- 空间 `O(1)`：只用了 4 个头尾指针 + 1 个 `next`，**没有新建节点**，是真正的原地重排。

### 易错点

1. **忘记 `head.next = null`**。如果不摘干净，尾插时旧后继还挂着，最终链表可能出现环或者节点重复。
   本题的测试里专门检查了「节点数不变 + 无环」。
2. **`leftHead == null` 时直接拼**。`leftTail` 是 `null`，`leftTail.next` 直接崩。原作者的 `if (leftHead == null) return rightHead;`
   就是修这个。
3. **`rightHead == null` 时 `leftTail.next = rightHead` 是合法的**（赋 `null` 当结尾），不需要额外判断；但反过来
   `leftHead == null` 时不能去碰 `leftTail`。
4. **相对顺序**。必须用**尾插**。如果图省事用头插（`head.next = leftHead`），顺序会反过来，直接错。
5. **`x` 落在值域外**。`x` 比所有值都大 → 全在左区；`x` 比所有值都小 → 全在右区，走的是提前返回分支。这两种边界都要过。

## 2. C++ 移植要点

- **类结构**：原 java 里 `ListNode` 和 `Solution` 都是 `PartitionList` 的**内部类**，`partition` 是 `Solution` 的静态方法。
  C++ 里把 `ListNode` 保留为 `PartitionList::ListNode`，`partition` 提升为 `PartitionList` 的静态成员函数；
  提交 LeetCode 时把 `struct PartitionList` 改名 `Solution` 即可。**文件里不额外定义 `class Solution`**，
  否则 `tests.cpp` 同时 include 多题时会重名冲突。
- **`null` → `nullptr`**：Java 的引用可以是 `null`，C++ 用 `nullptr`，`head != nullptr` 作为循环条件。
- **`public` 字段 → `struct`**：`struct` 默认 public，`val` / `next` 不需要额外写 `public:`；构造函数用初始化列表
  `ListNode(int val) : val(val), next(nullptr) {}`。
- **内存**：Java 有 GC，C++ 没有。`partition` 本身**不分配也不释放**节点（纯改指针），
  所以调用方负责 `delete`。`tests.cpp` 里每条链表测完都 `destroy()` 逐个释放，并用「节点数一致 + 多重集合一致」
  确认没有丢节点/复制节点。
- **没有 `Math.random` / `BufferedReader`**：本题是 LeetCode 模式，原 java 无输入输出，cpp 的 `main` 只是本地样例入口，
  用 `cin >>`，被 `#ifndef NO_MAIN` 包住。
- **溢出**：本题只有 `int` 比较，没有加减乘，不涉及溢出；`val` 范围 [-100, 100]，`x` 范围 [-200, 200]。
- **空链表**：`head == nullptr` 时循环不执行，`leftHead` 为空 → 返回 `rightHead`（也是 `nullptr`），正确。

## 3. 正确性验证

`cpp/class012/tests.cpp` 用 `#define NO_MAIN` include 了本集全部 cpp，实际跑了：

1. **随机对拍 20 万组**：`n ∈ [0,30]`，值域 `[-100,100]`（大量重复值），`x ∈ [-200,200]`；
   与 `std::stable_partition` 的暴力结果逐元素比较。
2. **独立不变量校验**（每组都查，不只看对拍）：
   - 节点个数不变（`cnt == in.size()`）；
   - 多重集合不变（排序后相等，排除改值/丢节点/复制节点）；
   - 分区性质：出现第一个 `>= x` 之后不允许再出现 `< x`；
   - 稳定性：结果与 `stable_partition` 完全一致。
3. **边界用例**：空链表、单节点（`< x` 和 `>= x` 两种）、全部 `< x`、全部 `>= x`、全部等于 `x`、
   `x` 落在值域外，以及 LeetCode 两个官方样例（`1 4 3 2 5 2, x=3 → 1 2 2 4 3 5`；`2 1, x=2 → 1 2`）。
4. **数据上限**：LeetCode 题面节点数上限 200，随机 2 万组 `n ∈ [0,200]` 全量校验。
5. **压力测试**：100 万节点（奇偶位置分别取 `<100` 和 `>=100` 的值），验证不丢节点、顺序正确、无环、不爆栈；
   另一组 100 万节点全 `< x`，专门验证 `leftTail->next = rightHead`（`rightHead` 为 `nullptr`）的收尾。

编译命令与结果：

```powershell
g++ -std=c++17 -O2 -Wall PartitionList.cpp -o PartitionList
g++ -std=c++17 -O2 -Wall tests.cpp -o tests
.\tests.exe
```

两个文件均 **0 error、0 warning**，运行输出 `all pass`。本地 main 跑官方样例输出
`1 2 2 4 3 5` 和 `1 2`，与题面一致。

## 4. 本集小结

- 链表分组/划分的通用骨架：**两条临时链表 + 各自头尾指针 + 边遍历边摘节点**，时间 `O(n)`、空间 `O(1)`。
- 灵魂动作是 `head.next = null`：先把节点摘成孤点，再决定挂到哪，才能保证拼完不成环。
- 收尾分两种：左区为空直接返回右区；否则 `leftTail.next = rightHead`，右区为空时天然结尾。
- 相对顺序靠**尾插**保证，不能头插。
- 这题是后面「奇偶链表」「按值分组」「复制带随机指针链表」等题的地基，值得手写三遍。