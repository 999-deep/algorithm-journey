# 034【必备】链表高频题目和必备技巧

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

> 这一集是链表题的「收口」：六道题，六个不同的指针技巧，但底层只有一句话——**链表题的难度全在「指针怎么摆」，不在算法本身**。
>
> ① 相交链表：长度差对齐；
> ② K 个一组翻转：分组 + 局部逆序 + 换头；
> ③ 复制随机指针链表：原地交织，用「新老相邻」代替哈希表；
> ④ 回文链表：找中点 + 后半逆序 + 用完还原；
> ⑤ 环形链表 II：快慢指针相遇后，一个回头重走；
> ⑥ 排序链表：自底向上归并，把递归的 O(log n) 栈空间也省掉。
>
> 六道题全部是 O(1) 额外空间的解法，这正是原作者反复强调的点：链表题能用指针就别用容器。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 相交链表 | LeetCode [160](https://leetcode.cn/problems/intersection-of-two-linked-lists/) | [Code01_IntersectionOfTwoLinkedLists.cpp](../cpp/class034/Code01_IntersectionOfTwoLinkedLists.cpp) | 函数题 `ListNode* getIntersectionNode(ListNode*, ListNode*)`；文件内附带本地自测 main（固定例子，打印交点值） |
| K 个一组翻转链表 | LeetCode [25](https://leetcode.cn/problems/reverse-nodes-in-k-group/) | [Code02_ReverseNodesInkGroup.cpp](../cpp/class034/Code02_ReverseNodesInkGroup.cpp) | 函数题 `ListNode* reverseKGroup(ListNode*, int)`；本地 main 读固定 `1..5, k=2` |
| 复制带随机指针的链表 | LeetCode [138](https://leetcode.cn/problems/copy-list-with-random-pointer/) | [Code03_CopyListWithRandomPointer.cpp](../cpp/class034/Code03_CopyListWithRandomPointer.cpp) | 函数题 `Node* copyRandomList(Node*)`；本地 main 打印 `val(random=...)` |
| 回文链表 | LeetCode [234](https://leetcode.cn/problems/palindrome-linked-list/) | [Code04_PalindromeLinkedList.cpp](../cpp/class034/Code04_PalindromeLinkedList.cpp) | 函数题 `bool isPalindrome(ListNode*)`；本地 main 输出 `true/false` |
| 环形链表 II | LeetCode [142](https://leetcode.cn/problems/linked-list-cycle-ii/) | [Code05_LinkedListCycleII.cpp](../cpp/class034/Code05_LinkedListCycleII.cpp) | 函数题 `ListNode* detectCycle(ListNode*)`；本地 main 输出入环节点值 |
| 排序链表 | LeetCode [148](https://leetcode.cn/problems/sort-list/) | [Code06_SortList.cpp](../cpp/class034/Code06_SortList.cpp) | 函数题 `ListNode* sortList(ListNode*)`；本地 main 输出 `1 -> 2 -> 3 -> 4` |
| 对拍 / 边界测试 | — | [tests.cpp](../cpp/class034/tests.cpp) | 无输入，运行输出 `all pass` |

六道题都是 **LeetCode 模式（函数题）**，没有 ACM 输入。每个文件里的 `main` 只是本地自测用，被 `#ifndef NO_MAIN` 包住，提交时删掉即可；`ListNode` 也要用题面自带的那个，别提交。

---

## 1. 相交链表

### 题目描述

两条**无环**单链表 `h1`、`h2`，从某个节点开始共用同一条尾巴（指针地址相同，不是值相同），返回第一个公共节点；完全不相交返回 `null`。要求 O(1) 额外空间。

### 思路推导（保留原作者推导顺序）

**第一步：先判断「到底相不相交」。**

两条无环链表如果相交，那么从交点往后是同一段内存，所以**它们的尾节点必然是同一个节点**。作者让两个指针 `a`、`b` 分别从两个头出发一路走到尾，同时用 `diff` 记账：`a` 走一步 `diff++`，`b` 走一步 `diff--`。走完之后：

- `a != b` → 尾节点都不是同一个，直接返回 `null`；
- `a == b` → 相交，且此时 `diff` 恰好等于「`h1` 长度 − `h2` 长度」。

这里把「判相交」和「求长度差」合并成同一趟遍历，是整个解法里最省事的一步。

**第二步：长度差对齐。**

设长链比短链长 `d` 步。两个人同时从各自的头走，长链那位会一直「领先」`d` 步，永远追不上。所以让长链的指针**先单独走 `d` 步**，两条链剩下的部分就等长了，此时两个指针到交点的距离一定相同。

```cpp
diff = abs(diff);
while (diff-- != 0) {
    a = a->next;
}
```

注意 `while (diff-- != 0)` 这个写法：先用 `diff` 的当前值判断，再自减，走完循环体后 `diff` 会变成 `-1`。所以循环体正好执行 `|diff|` 次——这是原作者的写法，不是笔误。

**第三步：同步前进，第一次相遇即交点。**

对齐之后 `a`、`b` 到交点的步数相同，所以：

```cpp
while (a != b) {
    a = a->next;
    b = b->next;
}
return a;
```

不相交已经被第一步排除，所以这个循环一定会在某个节点停下，不需要再判空。如果两条链交点在第一个节点（`a == b == h1 == h2`），循环一次都不进，直接返回。

### 状态定义

- `a`、`b`：两个游标；
- `diff`：`h1` 长度减 `h2` 长度，遍历完尾巴后才有意义；
- 不变量：进入最后同步循环时，`a` 与 `b` 距交点的步数相等。

### 转移

尾节点相同 → 长链指针前移 `|diff|` 步 → 双指针每轮各前移一步，直到 `a == b`。

### 复杂度

时间 O(n + m)：尾遍历各一趟，对齐最多 O(|n−m|)，同步最多 O(min(n,m))；空间 O(1)。题目进阶要求正是 O(1) 空间 O(n) 时间，达标。

### 易错点

1. **必须比较节点地址而不是 `val`**。两条链完全可能有两个值相同的不同节点，`a->val == b->val` 是错的。
2. `diff` 的符号决定「谁是长链」，代码里用 `if (diff >= 0)` 分支交换 `a`/`b` 的起点，注意交换的是**起点**不是游标。
3. 空链表要提前返回，否则 `a->next` 解引用空指针。

完整代码见 [Code01_IntersectionOfTwoLinkedLists.cpp](../cpp/class034/Code01_IntersectionOfTwoLinkedLists.cpp)。

---

## 2. K 个一组翻转链表

### 题目描述

给定链表和整数 `k`，每 `k` 个节点一组原地逆序；最后不足 `k` 个的尾巴**保持原样**。要求 O(1) 额外空间。

### 思路推导（保留原作者推导顺序）

**第一步：先解决「一组怎么翻」。**

作者把「翻一组」抽成了独立的 `reverse(s, e)`：`s` 是组头，`e` 是组尾，**闭区间**。翻完之后要求 `s` 变成组尾、`e` 变成组头，并且 `s` 的 `next` 要接上「下一组的开头」：

```
s -> a -> b -> c -> e -> 下一组
变成
e -> c -> b -> a -> s -> 下一组
```

实现上用标准三指针迭代，但有一个小技巧：先把闭区间变成**左闭右开**，这样循环条件更干净：

```cpp
e = e->next;                          // 右端点挪到下一组开头
ListNode* pre = nullptr;
ListNode* cur = s;
while (cur != e) {                    // 只翻 [s, e)
    next = cur->next;
    cur->next = pre;
    pre = cur;
    cur = next;
}
s->next = e;                          // 原来的组头现在是组尾，接回后续
```

**第二步：`teamEnd(s, k)` 负责「从 s 数 k 个」。**

```cpp
while (--k != 0 && s != nullptr) {
    s = s->next;
}
return s;
```

`--k` 先减再判断：`k=1` 时立刻退出，返回 `s` 自己（一组只有一个节点）；中途遇到 `null` 就返回 `null`，表示这组不够 `k` 个。

**第三步：第一组要单独处理，因为要换头。**

这是整题唯一的「特殊性」：前面的组翻转后，要靠上一组的组尾把新头接回来；而第一组没有上一组，它的组尾翻转后变成了新的整表头。所以：

```cpp
head = end;               // 第一组的组尾成为新头
reverse(start, end);
ListNode* lastTeamEnd = start;   // 翻转后 start 就是第一组的组尾
```

后面的组就能统一处理了：`start = lastTeamEnd->next` 取下一组，翻完 `lastTeamEnd->next = end` 接上，再 `lastTeamEnd = start`（`start` 又是这一组的组尾）。

**第四步：循环终止条件。**

`while (lastTeamEnd->next != nullptr)`：只要后面还有节点就继续。`teamEnd` 返回 `null` 说明剩余不足 `k` 个，直接 `return head`，尾巴原样保留——这正好满足题目的「不足 k 个不翻」。

### 状态定义

- `start`：当前组第一个节点；
- `end`：当前组第 k 个节点（`teamEnd` 的返回值）；
- `lastTeamEnd`：上一组翻转后的组尾，也是「已处理部分」的最后一个节点；
- 不变量：`lastTeamEnd` 之前的整段已经按规则翻好，`lastTeamEnd->next` 是未处理部分的头。

### 转移

`(start, end) = (lastTeamEnd->next, teamEnd(start, k))` → 若 `end` 为空则结束 → `reverse(start, end)` → `lastTeamEnd->next = end` → `lastTeamEnd = start`。

### 复杂度

每个节点被 `teamEnd` 数一次、被 `reverse` 翻一次，都是常数次指针操作，总时间 O(n)；只用了几个指针变量，空间 O(1)。

### 易错点

1. **`reverse` 里 `e = e->next` 之后，`e` 的语义变了**：不再是组尾，而是「下一组的开头」。后面 `s->next = e` 用的正是这个新语义，别改回去。
2. **第一组不更新 `head` 就会丢头**：翻转后原来的头已经不是头了。
3. **`lastTeamEnd = start` 必须在 `reverse` 之后**，因为 `reverse` 之后 `start` 才变成组尾。
4. `k = 1` 时 `teamEnd` 返回 `s` 本身，`reverse(s, s)` 什么也不做，逻辑自洽，不用特判。

完整代码见 [Code02_ReverseNodesInkGroup.cpp](../cpp/class034/Code02_ReverseNodesInkGroup.cpp)。

---

## 3. 复制带随机指针的链表

### 题目描述

每个节点有 `val`、`next`、`random` 三个域，`random` 可以指向链表中任意节点或为空。深拷贝整条链表，新链表的 `random` 必须指向**新链表**中对应的节点。要求不借助哈希表（O(1) 额外空间）。

### 思路推导（保留原作者推导顺序）

**第一步：难点在哪。**

如果只有 `next`，一遍扫过去 `new` 就行。麻烦的是 `random`：拷贝到某个节点时，它 `random` 指向的节点可能还没被创建；就算创建了，也需要一张「老节点 → 新节点」的映射表才能找到对应物。而哈希表要 O(n) 空间。

**第二步：用「原地交织」把映射关系编码进指针本身。**

作者的做法是：把每个新节点直接插在它对应的老节点后面。

```
1 -> 2 -> 3 -> ...
变成
1 -> 1' -> 2 -> 2' -> 3 -> 3' -> ...
```

这样「老节点 `x` 的拷贝」就是 `x->next`，**映射关系变成了免费的结构信息**，不需要任何容器：

```cpp
while (cur != nullptr) {
    next = cur->next;
    cur->next = new Node(cur->val);
    cur->next->next = next;
    cur = next;
}
```

**第三步：设置 `random`。**

因为 `x' = x->next`，所以老节点 `x` 的 `random` 指向 `y`，它对应的拷贝就应该指向 `y'`，也就是 `y->next`：

```cpp
copy->random = cur->random != nullptr ? cur->random->next : nullptr;
```

注意此时 `cur->next` 已经是拷贝节点，`cur->random->next` 也已经是「`random` 目标的拷贝」——交织结构让这两件事同时成立，这是这个算法最精妙的地方。遍历时 `next = cur->next->next` 跳到下一个老节点。

**第四步：把两条链拆开。**

现在 `1 -> 1' -> 2 -> 2' ...` 交织在一起，要拆成两条独立链表，同时**保持老链表原样**（LeetCode 会检查原链表没被改）：

```cpp
next = cur->next->next;      // 下一个老节点
copy = cur->next;            // 当前老节点的拷贝
cur->next = next;            // 老链表接回自己人
copy->next = next != nullptr ? next->next : nullptr;  // 拷贝接下一个拷贝
cur = next;
```

`ans` 在最开始就存好了 `head->next`，也就是第一个拷贝节点，拆分过程中它不会变。

### 状态定义

- 阶段一结束：链表呈 `x -> x' -> y -> y'` 交织态，`x'` 为 `x` 的拷贝；
- 阶段二：`cur` 指向老节点，`copy = cur->next` 是其拷贝，`copy->random = cur->random->next`；
- 阶段三：两条链各自独立，拷贝链头为 `head->next`。

### 转移

`x'` 的 `next` = `y'`（拆分时由 `next->next` 给出），`x'` 的 `random` = (`x->random` 非空 ? `x->random->next` : 空)。

### 复杂度

三趟线性扫描，时间 O(n)；没有额外容器，只用几个指针，空间 O(1)（新链表本身的 n 个节点不算额外空间）。比哈希表版本省 O(n) 空间，且常数更小、缓存更友好。

### 易错点

1. **阶段二必须用 `cur->next->next` 取下一个老节点**，因为 `cur->next` 已经是拷贝了。
2. `cur->random` 可能为空，`cur->random->next` 会崩，必须判空。
3. **最后一定要把老链表的 `next` 恢复**，否则 LeetCode 报「原链表被修改」。
4. 拷贝链的尾巴 `copy->next` 要判 `next` 是否为空，不然 `next->next` 空指针。

完整代码见 [Code03_CopyListWithRandomPointer.cpp](../cpp/class034/Code03_CopyListWithRandomPointer.cpp)。

---

## 4. 回文链表

### 题目描述

判断单链表是否回文（正读反读一样），要求 O(n) 时间、O(1) 额外空间，**并且判断完把链表还原**（好习惯，也方便对拍）。

### 思路推导（保留原作者推导顺序）

**第一步：回文的判定需要「左右对撞」。**

单链表只能单向走，天然做不到「从后往前」。两条路：把值抄进数组（O(n) 空间，题目不允许），或者**把后半段翻过来**，让指针变成「从两端往中间指」。

**第二步：快慢指针找中点。**

```cpp
while (fast->next != nullptr && fast->next->next != nullptr) {
    slow = slow->next;
    fast = fast->next->next;
}
```

条件写的是 `fast->next` 和 `fast->next->next` 都非空，所以循环停下时 `slow` 落在「前半段的最后一个节点」（偶数长度落在左中点，奇数长度落在正中点）。这个位置正好是翻转后半段的起点。

**第三步：从 `slow` 之后开始逆序。**

```cpp
ListNode* pre = slow;
ListNode* cur = pre->next;
pre->next = nullptr;        // 先断开，把前半段尾巴置空
while (cur != nullptr) {
    next = cur->next;
    cur->next = pre;
    pre = cur;
    cur = next;
}
```

这里 `pre` 初始化为 `slow` 而不是 `nullptr`，翻转完成后 `pre` 就是整条链的**尾节点**，而 `slow` 成了「从中点往左指」的起点：

```
head -> ... -> slow <- ... <- pre
```

`slow` 本身既是前半段的尾，又是后半段（已翻转）的头，因此它在两侧比较时会被访问两次——不影响结论，因为它的值必然等于自己。

**第四步：左右对撞。**

```cpp
ListNode* left = head;
ListNode* right = pre;
while (left != nullptr && right != nullptr) {
    if (left->val != right->val) { ans = false; break; }
    left = left->next;
    right = right->next;
}
```

`left` 往后走、`right` 往前走（其实是被翻转过、`next` 指向左边），两者必然在中点附近交错。用 `&&` 而不是「走到中点为止」，是因为长度奇偶不好统一处理，而多走一步也只是比较 `slow` 与它自己。

**第五步：还原。**

作者特意留了一段「本着不坑的原则」：

```cpp
cur = pre->next;      // pre 是尾节点，pre->next 是它前面那个
pre->next = nullptr;
while (cur != nullptr) { next = cur->next; cur->next = pre; pre = cur; cur = next; }
```

就是把后半段再翻一次，恢复原状。这一段虽然对 LeetCode 判题不是必需，但对「调用者手里的链表不该被破坏」这个约定很重要，也让我们能在 tests 里直接断言「调用后链表等于原数组」。

### 状态定义

- 翻转前：`slow` = 左中点，`slow->next` = 后半段第一个节点；
- 翻转后：`pre` = 原尾节点，沿 `next` 走会回到 `slow`；
- 比较阶段：`left` 从左往右，`right` 从右往左；
- 不变量：已比较过的前缀与后缀值全部相等。

### 转移

`left = left->next`，`right = right->next`；任一对应位置值不等 → `false`。

### 复杂度

找中点 O(n/2)、翻转 O(n/2)、比较 O(n/2)、还原 O(n/2)，总时间 O(n)；只用 5 个指针，空间 O(1)。

### 易错点

1. `pre` 初值必须是 `slow` 而不是 `nullptr`，否则后半段翻转后接不回中点。
2. 找中点的循环条件是 `fast->next && fast->next->next`，写成 `fast && fast->next` 会让 `slow` 落在右中点，后面的边界就变了。
3. 长度 0/1 要提前返回 `true`，否则 `slow->next` 可能空指针。
4. 还原时 `cur = pre->next`：此时 `pre` 是尾节点，`pre->next` 才是「尾的前一个」，别写成 `slow->next`。

完整代码见 [Code04_PalindromeLinkedList.cpp](../cpp/class034/Code04_PalindromeLinkedList.cpp)。

---

## 5. 环形链表 II（入环节点）

### 题目描述

链表可能有环，返回第一个入环节点；无环返回 `null`。要求 O(1) 空间（不能用 `set` 记录走过的节点）。

### 思路推导（保留原作者推导顺序）

**第一步：先判断有没有环——快慢指针。**

`slow` 每次一步、`fast` 每次两步。有环的话 `fast` 会先绕进环里，每轮把与 `slow` 的距离缩小 1，必然追上；无环的话 `fast` 会先撞到 `null`。

原作者的初始化很讲究，把「第一步」直接写死在初值里：

```cpp
if (head == nullptr || head->next == nullptr || head->next->next == nullptr) return nullptr;
ListNode* slow = head->next;
ListNode* fast = head->next->next;
```

这样进循环时 `slow` 已经走了一步、`fast` 走了两步，循环条件可以简单写成 `while (slow != fast)`，省掉一次「先走再判」。

**第二步：相遇之后，一个指针回头。**

这是本题的结论性技巧：相遇后把 `fast` 拨回 `head`，然后两个指针**都每次走一步**，它们再次相遇的位置就是入环点。

```cpp
fast = head;
while (slow != fast) {
    slow = slow->next;
    fast = fast->next;
}
return slow;
```

**第三步：为什么这样是对的（作者讲过的推导）。**

设头到入环点距离为 `a`，入环点到相遇点距离为 `b`，环长为 `c`。

- `slow` 走了 `a + b`；
- `fast` 走了 `a + b + k·c`（可能绕了 k 圈），且 `fast` 路程是 `slow` 的两倍：

```
a + b + k·c = 2(a + b)   =>   a + b = k·c   =>   a = k·c - b = (k-1)·c + (c - b)
```

`c - b` 正是「从相遇点继续往前走、回到入环点」的距离。所以：

- 从头出发走 `a` 步 → 到达入环点；
- 从相遇点出发走 `(k-1)c + (c-b)` 步 → 绕 `k-1` 圈再走 `c-b` 步，也到达入环点。

两个指针同速，路程又相等，必然同时到达、在同一节点相遇。这就是「回头重走」的原理，不是玄学。

**第四步：无环的提前退出。**

循环 `while (slow != fast)` 里，每轮检查 `fast->next` 和 `fast->next->next`，任一为空就说明 `fast` 撞墙了，返回 `null`。

### 状态定义

- 第一阶段的 `slow`、`fast`：速度 1 和 2 的游标；
- 相遇点：环内某节点，满足 `a + b ≡ 0 (mod c)`；
- 第二阶段：`fast` 重置为 `head`，两者速度都为 1；
- 不变量：第二阶段中，两指针到入环点的剩余距离始终相等。

### 转移

第一阶段 `slow += 1, fast += 2`；第二阶段 `slow += 1, fast += 1`，直到相等。

### 复杂度

`slow` 最多走 O(n)，`fast` 最多 O(n)，第二阶段 O(a) ≤ O(n)，总时间 O(n)；只用了两个指针，空间 O(1)。

### 易错点

1. **初值不能都从 `head` 开始再进循环**：`slow == fast` 一开始就成立，循环直接不进。作者的写法用 `head->next` / `head->next->next` 起步，绕开了这个坑。
2. 前置判空看着像「长度 ≤ 2 就当无环」，其实不是：单节点自环时 `head->next == head`（非空），两节点环 `1 -> 2 -> 1` 时 `head->next->next == head`（也非空），都**不会**被前置判断拦下，而是靠后面 `slow == fast` 立刻成立来处理。这两类用例 tests 里都覆盖了，结果正确。
3. 相遇后只重置 `fast`，不要重置 `slow`——`slow` 留在相遇点才是推导的前提。
4. `fast->next` 和 `fast->next->next` 的判空**必须都在循环体内**做：`fast` 每轮跳两步，判空只能跟着它走，放在循环外是判不住的。

完整代码见 [Code05_LinkedListCycleII.cpp](../cpp/class034/Code05_LinkedListCycleII.cpp)。

---

## 6. 排序链表

### 题目描述

把无序单链表排成升序，要求 O(n log n) 时间、**O(1) 额外空间**、**稳定**。

### 思路推导（保留原作者推导顺序）

**第一步：为什么不能用递归归并。**

归并排序是链表排序的标准答案（不需要随机访问，合并只改指针）。但递归版归并的调用栈深度是 O(log n)，这就违反了「额外空间 O(1)」。作者的原话：「注意为了额外空间复杂度O(1)，所以不能使用递归」。于是改成**自底向上**（bottom-up）归并：不切分，直接按 `step = 1, 2, 4, ...` 把链表当成一段段已排好的小区间，两两合并。

**第二步：`findEnd(s, k)` —— 数 k 个。**

```cpp
while (s->next != nullptr && --k != 0) {
    s = s->next;
}
return s;
```

包括 `s` 在内往下数 `k` 个；不够就返回最后一个非空节点。注意顺序：先判 `s->next != nullptr` 再 `--k`，这样 `k` 的递减只发生在「还能往前走」的时候，返回的一定是真实节点。

**第三步：每轮处理「第一组」和「后续组」。**

第一组特殊，因为它决定了整条链表的头：

```cpp
l1 = head;
r1 = findEnd(l1, step);
l2 = r1->next;
r2 = findEnd(l2, step);
next = r2->next;
r1->next = nullptr;      // 切断，让两段各自成链
r2->next = nullptr;
merge(l1, r1, l2, r2);
head = start;            // merge 把新头写进全局 start
lastTeamEnd = end;       // 新尾写进全局 end
```

后续组就统一了：`l1 = next`，`r1 = findEnd(l1, step)`，`l2 = r1->next`。**如果 `l2 == nullptr`，说明只剩一段，直接 `lastTeamEnd->next = l1; break;`**——这一段本来就有序，不用合并。

**第四步：`merge` 用两个「全局变量」返回两个值。**

C++/Java 的方法只能返回一个值，但合并需要同时告诉调用者「合并后的头」和「合并后的尾」。作者的办法是用两个类静态字段 `start` / `end` 当输出参数：

```cpp
if (l1->val <= l2->val) { start = l1; pre = l1; l1 = l1->next; }
else                    { start = l2; pre = l2; l2 = l2->next; }
while (l1 != nullptr && l2 != nullptr) {
    if (l1->val <= l2->val) { pre->next = l1; pre = l1; l1 = l1->next; }
    else                    { pre->next = l2; pre = l2; l2 = l2->next; }
}
if (l1 != nullptr) { pre->next = l1; end = r1; }
else               { pre->next = l2; end = r2; }
```

**`<=` 而不是 `<`** 是稳定性的来源：值相等时优先取左半段，左半段元素原本就在前面。链表的「稳定」在纯 `int` 上看不出来，但如果节点带卫星数据（比如 `(key, 原始下标)`），`<=` 保证相同 key 的相对次序不变。

**第五步：为什么每轮 `step <<= 1` 之后链表又变成「长度 ≤ 2·step 的有序段」。**

初始 `step = 1` 时每条链是长度 1 的有序段。合并相邻两段后，有序段长度变成 2、4、8……直到 `step >= n`，整条链有序。`for (int step = 1; step < n; step <<= 1)` 的循环次数是 ⌈log₂n⌉。

### 状态定义

- `step`：当前每段的最大长度（1, 2, 4, ...）；
- `l1..r1`、`l2..r2`：待合并的两段（各自已有序，`r1->next` / `r2->next` 已被切断）；
- `next`：下一组的第一个节点（在切断前保存）；
- `lastTeamEnd`：已合并部分的最后一个节点；
- `start` / `end`：`merge` 的输出——合并段的头与尾。

### 转移

每轮：把链表按 `step` 切段 → 相邻两段 `merge` → 用 `lastTeamEnd` 串起来 → `step *= 2`。

### 复杂度

每轮线性扫一遍链表，共 ⌈log₂n⌉ 轮，时间 O(n log n)；只用了 6 个指针变量 + 两个类静态字段，空间 O(1)；比较用 `<=`，稳定。

### 易错点

1. **`next` 必须在切断前保存**：`r2->next = nullptr` 之后就找不回下一组了。
2. **`l2 == nullptr` 的 break 分支**：只剩一段时不能进 `merge`，否则 `findEnd(nullptr, step)` 会解引用空指针。
3. `findEnd` 的判断顺序是 `s->next != nullptr && --k != 0`，写反了会让 `k` 多减一次，返回错位的节点。
4. `merge` 结束后 `end` 取 `r1` 还是 `r2` 取决于哪边先空——取的是**非空那一边的原尾巴**，不是 `pre`。
5. 第一组必须更新 `head`，因为合并后头可能来自右半段。

完整代码见 [Code06_SortList.cpp](../cpp/class034/Code06_SortList.cpp)。

---

## C++ 移植要点

| Java | C++17 | 说明 |
| --- | --- | --- |
| `null` | `nullptr` | 统一用 `nullptr`，别用 `NULL`（`-Wall` 下 `NULL` 参与重载会有告警） |
| `boolean` | `bool` | `isPalindrome` 返回 `bool` |
| `Math.abs(diff)` | `abs(diff)` | `<bits/stdc++.h>` 已带入 `<cstdlib>`；对 `int` 无溢出风险 |
| `public static ListNode`（内部类） | `struct ListNode` 嵌套在 `struct Code0X_...` 里 | **必须嵌套**：6 个文件里有 5 个都叫 `ListNode`，放在全局会重定义；嵌套后 tests.cpp 同时 include 六个文件也互不冲突 |
| 类静态字段 `public static ListNode start;` | `inline static ListNode* start = nullptr;` | C++17 的 `inline static` 免去类外定义，`tests.cpp` 同时 include 也不会重复定义 |
| `new Node(cur.val)` | `new Node(cur->val)`，构造器给默认参数 | `Node(int v = 0, ...)`，`build()` 里就能直接 `new N(x)` |
| `while (diff-- != 0)` | 原样保留 | Java 和 C++ 的后缀自减语义一致，走 `|diff|` 次后 `diff == -1` |
| `while (--k != 0 && s != null)` | 原样保留 | 前缀自减先减后判，注意和 `k--` 的区别 |
| `head.next` | `head->next` | 指针访问，全部改成 `->` |
| 方法内 `int n = 0` 计长度 | 一样 | `sortList` 里 `n` 只用于 `step < n`，`int` 足够（n ≤ 5×10⁴，`step` 最大 2¹⁶） |
| `e = e.next` 把闭区间变开区间 | 原样 | 这是算法的一部分，不是笔误 |

补充三点：

- **`#ifndef NO_MAIN`**：六个文件都用它包住自测 `main`，`tests.cpp` 里 `#define NO_MAIN` 后 include，既拿到全部函数又不产生多个 `main`。
- **`inline static` 与头文件式包含**：`tests.cpp` 用 `#include "xxx.cpp"` 的方式把六个实现拖进同一个翻译单元，类内 `inline static` 成员只会有一份定义，链接不会报重复符号。
- **不释放节点**：LeetCode 和本集 tests 都不回收链表节点（进程退出即回收）。如果要在工程里用，`sortList` / `reverseKGroup` 复用原节点，`copyRandomList` 需要自己 `delete` 拷贝链。

## 正确性验证

[tests.cpp](../cpp/class034/tests.cpp) 实际跑了以下检查（`g++ -std=c++17 -O2 -Wall` 编译，6 个实现文件 + tests 全部 0 error、0 warning，运行输出 `all pass`）：

**Code01 相交链表**
- 800 组随机数据（前缀长度 0..8、公共尾巴 0..8，含 `nullptr`、单节点、完全重合）：与「把 B 的所有节点放进 `set`，在 A 上找第一个命中」的暴力比对，比较的是**节点地址**；
- 边界：两条链是同一个单节点（返回它自己）、两个不同单节点（返回空）、两个 `nullptr`（返回空）。

**Code02 K 个一组翻转**
- 800 组随机数据（n ≤ 12，k ∈ [1,5]，含重复值、n < k、n = 0）：与「数组上每 k 个 `reverse`」的暴力比对，同时用步数上限检测结果链没有成环；
- 边界：k = 1（不变）、k = 9 = n（整条翻转）、k = 100 > n（完全不变）；空链表返回空。

**Code03 复制随机指针**
- 500 组随机数据（n ≤ 10，值 −100..100，`random` 随机指向任意节点或为空）：逐项检查 ① 新链长度 = 原链长度；② 每个 `val` 相等；③ 每个新节点地址 ≠ 对应老节点（真深拷贝）；④ `random` 指向的正是「老节点 `random` 目标的拷贝」；⑤ **调用后原链表的 `val` 序列没变**；
- 边界：单节点自指 `random`（`cp->random == cp`）、空链表。

**Code04 回文链表**
- 800 组随机数据（n ≤ 11，值域 0..3，一半特意造成回文、一半随机，重复值极多）：与「拷进数组后 `reverse` 比较」的暴力比对；
- **每次调用后都断言链表 `val` 序列恢复成原样**（验证第五步的还原逻辑）；
- 边界：单节点、`[5,5]`、`[5,6]`。

**Code05 入环节点**
- 800 组随机数据（n ≤ 10，环入口 `pos` 随机取 −1..n−1，−1 表示无环）：与「`set` 记录访问过的节点、第一次重复即入口」的暴力比对；
- 边界：无环纯链、`n = 0`、单节点自环（`1 -> 1`，入环点是它自己）、两节点互指（`1 -> 2 -> 1`，入环点是 `1`）——这三类正好压到前置判空与 `slow == fast` 立即成立的路径。

**Code06 排序链表**
- 400 组随机数据（n ≤ 20，值域 −10..10，重复值很多）：结果必须等于 `std::sort` 后的数组，且长度不变、无环；
- 边界：单节点（返回原指针）、`[2,1]`；
- 大边界：3 组 n = 100000、值域 1000 个整数的随机链表，结果与 `std::sort` 全量比对（同时检测长度与成环）。这一组同时压到了 `step` 最大到 65536、`l2 == nullptr` 的收尾分支。

## 本集小结

六道题看起来各管各的，其实可以按「指针要解决什么问题」归成三类：

1. **两个游标的速度/距离关系**——相交链表（距离差对齐）、环形链表（速度差 + 距离等式 `a = (k-1)c + (c-b)`）、回文链表（快慢找中点）。这一类题的答案全在「设未知数、列等式」上，跟链表本身关系不大。
2. **局部改指针、再缝合**——K 个一组翻转、排序链表。共同点是「先把一段的 `next` 切断，改完再用保存好的 `next` 缝回去」，所以**切断前一定要先把下一段的入口存下来**。
3. **用结构本身代替容器**——复制随机指针链表。哈希表能做的事，交织结构也能做，而且更快更省。

三个反复出现的细节值得单独记住：

- `while (--k != 0)` 和 `while (k-- != 0)` 差一个前/后缀，结果差一次循环，本集里两种都出现了（`teamEnd` 用前缀、`getIntersectionNode` 用后缀），目的都是「正好执行 k 次」；
- 第一组/第一个节点永远特殊：`reverseKGroup` 要换头，`sortList` 要更新 `head`，`merge` 要单独确定 `start`；
- 「不坑」原则：`isPalindrome` 用完把链表翻回去，`copyRandomList` 拆完把老链表接回去——LeetCode 不检查，但这决定了你的函数能不能被安全地复用。