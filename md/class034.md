# 034【必备】链表高频题目和必备技巧

> 视频：[算法讲解034（B站 · 左程云）](https://www.bilibili.com/video/BV1A14y1i7GY)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：六道链表题，六个不同的指针摆法，算法本身都不难——**难的是「改链的顺序」和「边界节点谁是谁」**。交集靠长度差对齐，K 组翻转靠分组 + 局部逆序，随机指针靠「新老节点交织」省掉哈希表，回文靠中点 + 后半逆序 + 用完还原，入环靠快慢指针相遇后一个回头，排序靠自底向上归并。六道题的指针操作全部 `O(1)` 额外空间。

**先学什么**：PPT 第 1 页原话「前置知识：讲解009~012-链表入门内容、讲解021-归并排序」「讲解026-哈希表的使用、讲解029-排序算法的稳定性」。对应 [009 单双链表及其反转](../notes/class009.html)、[012](../notes/class012.html)、[021 归并分治](../notes/class021.html)、[026 哈希表的使用](../notes/class026.html)、[029 排序算法的稳定性](../notes/class029.html)。

同一页还写了五条练题建议，本集六题正好是它的例证：

| PPT 原话 | 在本集的体现 |
| --- | --- |
| 笔试空间不严格就直接用容器 | Code03 用哈希表也能过，但课上讲的是 O(1) 版 |
| 空间严格 / 面试强调优化时用 O(1) 方法 | Code04、Code06 都是 O(1) 额外空间 |
| 最常用的技巧——快慢指针 | Code04 找中点、Code05 判环都靠它 |
| 核心考察点不是算法设计，是 coding 能力 | 六道题没有一道需要新算法 |
| 除了多写多练没有别的应对方法 | 所以本集的重点全在「指针顺序」上 |

## 题目目录

- [相交链表（LeetCode 160）](#p1)
- [K 个一组翻转链表（LeetCode 25）](#p2)
- [复制带随机指针的链表（LeetCode 138）](#p3)
- [回文链表（LeetCode 234）](#p4)
- [环形链表 II（LeetCode 142）](#p5)
- [排序链表（LeetCode 148）](#p6)

**文件索引**

| 文件 | 原题 | 入口 |
| --- | --- | --- |
| [Code01_IntersectionOfTwoLinkedLists.cpp](../cpp/class034/Code01_IntersectionOfTwoLinkedLists.cpp) | [LeetCode 160](https://leetcode.cn/problems/intersection-of-two-linked-lists/) | `getIntersectionNode(h1, h2)` |
| [Code02_ReverseNodesInkGroup.cpp](../cpp/class034/Code02_ReverseNodesInkGroup.cpp) | [LeetCode 25](https://leetcode.cn/problems/reverse-nodes-in-k-group/) | `reverseKGroup(head, k)` |
| [Code03_CopyListWithRandomPointer.cpp](../cpp/class034/Code03_CopyListWithRandomPointer.cpp) | [LeetCode 138](https://leetcode.cn/problems/copy-list-with-random-pointer/) | `copyRandomList(head)` |
| [Code04_PalindromeLinkedList.cpp](../cpp/class034/Code04_PalindromeLinkedList.cpp) | [LeetCode 234](https://leetcode.cn/problems/palindrome-linked-list/) | `isPalindrome(head)` |
| [Code05_LinkedListCycleII.cpp](../cpp/class034/Code05_LinkedListCycleII.cpp) | [LeetCode 142](https://leetcode.cn/problems/linked-list-cycle-ii/) | `detectCycle(head)` |
| [Code06_SortList.cpp](../cpp/class034/Code06_SortList.cpp) | [LeetCode 148](https://leetcode.cn/problems/sort-list/) | `sortList(head)` |
| [tests.cpp](../cpp/class034/tests.cpp) | — | `#define NO_MAIN` 后 include 全部，输出 `all pass` |

六道题都是 LeetCode 函数题，文件里的 `main` 只是本地自测，被 `#ifndef NO_MAIN` 包住；提交时把 struct 名改成 `Solution`，`ListNode` / `Node` 用题面自带的。

---

## 一、Code01：相交链表（LeetCode 160）

**题目**：两条无环单链表在某个节点之后共用同一段尾巴（**节点地址相同**，不是值相同），返回第一个公共节点；不相交返回空。

**关键观察**：两条无环链表若相交，尾巴必然是**同一个节点**。所以「判相交」和「求长度差」可以并成一趟走：`a` 从 `h1` 走到尾、每步 `diff++`，`b` 从 `h2` 走到尾、每步 `diff--`。走完若 `a != b` 直接返回空；相等则 `diff` 恰好是「h1 长度 − h2 长度」。

**关键一步**：让长的那个指针先单独走 `|diff|` 步，两条链剩下的长度就一样了，此后一起走，第一次相遇即交点。

```cpp
diff = abs(diff);
while (diff-- != 0) a = a->next;   // 长链先走 |diff| 步
while (a != b) { a = a->next; b = b->next; }
```

`while (diff-- != 0)` 是先用当前值判断再自减，循环体正好执行 `|diff|` 次，跑完 `diff == -1`——原作者的写法，不是笔误。

**边界与易错**：

- 判相交用**节点地址**，不能比值。
- 任一头为空先返回空。
- 用 `diff >= 0` 选长短链时，`diff == 0` 归到第一支即可，两条等长不会走错。

**自测**：本次已运行 main，公共尾巴 `8 → 9 → 10`、A 为 `1 → 2 → 8 → 9 → 10`、B 为 `3 → 8 → 9 → 10`，输出 `8`。不相交时 main 会打印 `-1`；tests 用 800 组随机覆盖了这条路径（含单节点、空指针）。

**复杂度**：`O(n + m)` 时间，`O(1)` 空间。

---

## 二、Code02：K 个一组翻转链表（LeetCode 25）

**题目**：每 `k` 个节点一组原地逆序，不足 `k` 个的尾巴保持原样。

**关键观察**：把「翻转」从「走」里拆出来——先数出这一组的尾 `end`（`teamEnd(start, k)`），够 `k` 个才翻；翻完 `start` 自动变成这一组的**新尾**，正好当下一组的「前驱」。

**为什么第一组要单独处理**：其他组翻完只要把上一组的新尾接到本组新头，**只有第一组会改整个链表的头**，所以先 `head = end` 再翻，之后进循环。

**关键一步**（`reverse` 里 `e` 被重新赋值，这是全题最容易看错的一行）：

```cpp
static void reverse(ListNode* s, ListNode* e) {
    e = e->next;                    // 参数是按值传的，只改本函数里的 e
    ListNode* pre = nullptr;
    ListNode* cur = s;
    while (cur != e) {              // 逆序 [s, e)
        ListNode* next = cur->next;
        cur->next = pre;
        pre = cur;
        cur = next;
    }
    s->next = e;                    // 原来的组头现在是组尾，接到下一组
}
```

`e` 是按值传的指针，函数里重新赋值不影响调用方的 `end`。所以 `reverse(start, end)` 之后：新头是 `end`，新尾是 `start`，且 `start->next` 已经指向下一组的开头——**这一步直接把两段接上了**。回到主循环再补 `lastTeamEnd->next = end`，接的是「上一组」和「本组新头」。

**边界与易错**：

1. `teamEnd` 里 `while (--k != 0 && s != nullptr)`：先减再判，数的是 `k-1` 步，返回第 `k` 个节点；不足 `k` 个返回空，主循环靠 `if (end == nullptr) return head;` 把尾巴原样留着。
2. 第一组的 `head = end` 取的是**翻完后的新头**；因为 `end` 是按值传进 `reverse` 的，翻完它还是原来那个节点，所以先存后翻、先翻后存都对，但先存更清楚。
3. 循环条件 `while (lastTeamEnd->next != nullptr)`，不是 `start != nullptr`。

**自测**：本次已运行 main，`1 → 2 → 3 → 4 → 5`、`k = 2`，输出 `2 -> 1 -> 4 -> 3 -> 5`。再试 `k = 3` 应得 `3 -> 2 -> 1 -> 4 -> 5`——最后两个不足 `k` 个必须原样不动，专抓「尾巴也被翻了」。

**复杂度**：`O(n)` 时间（每个节点被数一次、翻一次），`O(1)` 空间。

---

## 三、Code03：复制带随机指针的链表（LeetCode 138）

**题目**：每个节点有 `val / next / random`，深拷贝一条新链表，新节点的 `random` 要指向**新链表**里对应的节点。

**关键观察**：难点只有一个——`random` 可能指向还没创建的节点。用哈希表存「老节点 → 新节点」当然能过，但用不上额外空间的办法是**把新节点直接插在老节点后面**：`1 → 1' → 2 → 2' → …`。

**为什么这样就不用哈希表**：因为新节点永远紧跟在它的原节点后面，所以「老节点 `x` 的 `random` 指向 `r`」时，`r` 的副本就是 `r->next`。一句 `cur->random->next` 就够，不需要查表。

**三趟扫描，各管一件事**：

| 趟 | 干什么 | 关键行 |
| --- | --- | --- |
| 1 | 交织 | `cur->next = new Node(cur->val); cur->next->next = next;` |
| 2 | 设 `random` | `copy->random = cur->random ? cur->random->next : nullptr;` |
| 3 | 拆开 | `cur->next = next; copy->next = next ? next->next : nullptr;` |

**关键一步**：第 2 趟的 `next` 要取 `cur->next->next`（跳过副本，到下一个老节点）；第 3 趟拆完，老链表恢复原样、新链表首尾相连。新头是 `ans = head->next`，它在第 2 趟之后、拆链之前取（拆完之后 `head->next` 已经被还原成老链表第二个节点了）。

**边界与易错**：

- `random` 为空的节点，副本的 `random` 也必须是空——三元表达式两边都要判。
- 第 3 趟不能先改 `cur->next` 再去取 `copy->next`，否则新链断开。
- 返回的是 `head->next`，不是 `head`；空表直接返回空。

**自测**：本次已运行 main，`7 → 13 → 11`（`random` 分别指 11、7、空），输出 `7(random=11) 13(random=7) 11(random=-1)`。tests 另查两件事：原链表必须**没有被改动**、新节点地址必须与老节点**全不相同**（防「假深拷贝」）。

**复杂度**：`O(n)` 时间，`O(1)` 额外空间（新链表本身不算额外空间）。

---

## 四、Code04：回文链表（LeetCode 234）

**题目**：判断单链表是否左右对称，要求 `O(1)` 额外空间。

**关键观察**：单链表不能倒着走，那就**把后半段翻过来**，就能从两头往中间对。

**为什么中点这样找**：`while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }` 停下来时，偶数长度 `slow` 落在**左中**（如 `1 2 2 1` 停在第二个节点），奇数长度落在**正中**。所以后半段统一从 `slow->next` 开始翻，中点自己留在左半段尾巴上。

**关键一步**：翻之前必须 `pre->next = nullptr`（`pre` 就是 `slow`），把两半**切断**——不切的话左指针会顺着原链走进右半段，比较就变成自己跟自己比。

```cpp
ListNode* pre = slow;
ListNode* cur = pre->next;
pre->next = nullptr;              // 切断
while (cur) { next = cur->next; cur->next = pre; pre = cur; cur = next; }
```

翻完 `pre` 是右半段的新头（原尾），`head` 是左半段头；两个指针同步走，值不等就 `ans = false` 并 break。

**还原**：原注释叫「本着不坑的原则」——比完再把右半段翻回去。第二段代码是镜像写法：`cur = pre->next; pre->next = nullptr;` 然后同样的三行循环，最后链表和进去时一模一样。

**边界与易错**：

1. 空表、单节点直接返回 `true`。
2. 比较循环写成 `while (left && right)`：两半在中点处自然收尾，谁先到空都算走完；不能写成 `while (left != right)`，非回文时两边永远不会相等。
3. 还原要在 `return` 之前做，`break` 出来的路径也要经过——所以 `ans` 用变量存，别在循环里 `return false`。

**自测**：本次已运行 main，`1 → 2 → 2 → 1` 输出 `true`。tests 里 800 组随机会在判完后**再读一遍链表**，检查是否还原；专抓「判对了但没还原」和「没切断导致自己跟自己比」。

**复杂度**：`O(n)` 时间（走四趟：找中点、翻转、比较、还原），`O(1)` 空间。

---

## 五、Code05：环形链表 II（LeetCode 142）

**题目**：链表可能有环，返回第一个入环节点；无环返回空。

**关键观察**：快慢指针必在环内相遇；相遇后把快指针挪回头，两个都改成每次走一步，再相遇处就是入环点。这是纯数学结论，不用记证明也能写对：设头到环入口 `a`、入口到相遇点 `b`、环长 `c`，相遇时慢的走了 `a+b`、快的走了 `a+b+kc`，而快的路程是慢的两倍，化简得 `a = (k-1)c + (c-b)`——从相遇点再走 `c-b` 步正好回到入口，从头部走 `a` 步也到入口。

**为什么慢指针初始是 `head->next`、快是 `head->next->next`**：先把第一步迈出去，循环里就只写「判空 + 前进」，不用在循环开头特判。代价是入口处必须先挡掉长度 < 3 的链表。

**关键一步**：

```cpp
fast = head;
while (slow != fast) { slow = slow->next; fast = fast->next; }  // 同速再走
return slow;
```

**边界与易错**：

1. 判空要三层：`head == nullptr || head->next == nullptr || head->next->next == nullptr`——因为快指针已经预走了两步。
2. 循环里的判空是 `fast->next == nullptr || fast->next->next == nullptr`，两个都要判，少一个就会在偶数长度无环链上崩。
3. 第二阶段两个指针都走一步，快指针不再走两步。

**自测**：本次已运行 main，`3 → 2 → 0 → -4`、尾巴指回 `2`，输出 `2`。再试单节点自环（`a->next = a`）应返回 `a` 本身——专抓「预走两步后小链表直接崩」。

**复杂度**：`O(n)` 时间（慢指针进环后一圈内必相遇），`O(1)` 空间。

---

## 六、Code06：排序链表（LeetCode 148）

**题目**：升序排序单链表，要求 `O(n log n)` 时间、`O(1)` 额外空间、**稳定**。

**关键观察**：数组排序做不到 `O(1)` 额外空间，链表可以——因为归并的「合并」阶段只需要改指针。但**递归版归并**会吃掉 `O(log n)` 的栈空间，所以原注释明确写了「为了额外空间复杂度 O(1)，所以不能使用递归」，改用**自底向上**：从 `step = 1` 开始，每轮把相邻两段长度 `step` 的有序段合并，`step <<= 1` 直到覆盖全长。

**状态与不变量**：每轮开始前，链表被切成若干段、每段长度 `step` 且**内部有序**。`l1..r1` 是左段、`l2..r2` 是右段、`next` 是下一组的开头、`lastTeamEnd` 是上一组合并后的尾巴。合并前先把 `r1->next`、`r2->next` 置空，让两段变成两条独立的链，`merge` 才不用管尾巴。

**关键一步**：第一组必须单独写，因为它决定整个链表的头。

```cpp
merge(l1, r1, l2, r2);   // 结果由 start / end 两个类静态字段带回来
head = start;            // 只有第一组会改 head
lastTeamEnd = end;
```

之后每组都是 `lastTeamEnd->next = start; lastTeamEnd = end;`。当 `l2 == nullptr`（右段不存在），把剩下的整段直接挂上再 `break`——它是排好序的，不用合并。

**边界与易错**：

1. `findEnd` 用的是「不够就返回最后一个非空节点」，所以 `l2` 可能是空、`r2` 也可能是空，主循环里必须判 `l2 == nullptr`。
2. `merge` 里比较写 `<=` 才稳定（相等时取左段的先）。
3. `start` / `end` 原 Java 是类静态字段，C++ 写成 `inline static`；它们只是 `merge` 的两个输出（C++ 不能多返回值，就靠这两个字段转交），不是真正的全局状态。
4. 长度 0 或 1 时 `for (step = 1; step < n; ...)` 一次都不进，直接返回。

**自测**：本次已运行 main，`4 → 2 → 1 → 3` 输出 `1 -> 2 -> 3 -> 4`。tests 里有 400 组 `n ≤ 20`、值域只有 `[-10,10]` 的随机（大量重复值，专抓稳定性与相等处理），外加 3 组 `n = 100000` 大表检查长度、有序、元素多重集不变。

**复杂度**：`O(n log n)` 时间（`log n` 轮 × 每轮 `O(n)`），`O(1)` 额外空间。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `null` | → `nullptr`，别写 `NULL` |
| 静态字段 | `public static ListNode start` → `inline static ListNode* start = nullptr;`（C++17 类内定义） |
| 同名类冲突 | 六个文件各有一个 `ListNode`，C++ 里都嵌在各自 struct 内，`tests.cpp` 用 `using N1 = ...::ListNode` 区分 |
| 内存 | 实现里不 `delete`（和 LeetCode 一致，节点归调用方）；tests 也不回收，进程结束即释放 |
| `Math.abs` | → `std::abs`（`<cstdlib>` / `bits/stdc++.h` 里都有） |
| `boolean` | → `bool`，输出用 `"true"` / `"false"` 字符串 |

数据范围：160 节点数 `[1, 3×10⁴]`；25 为 `1 ≤ k ≤ n ≤ 5000`；138 `0 ≤ n ≤ 1000`、`val ∈ [-10⁴, 10⁴]`；234 `[1, 10⁵]`；142 `[0, 10⁴]`；148 `[0, 5×10⁴]`、`val ∈ [-10⁵, 10⁵]`。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：六个文件逐个 `g++ -std=c++17 -O2 -Wall` 单独编译，全部 0 error、0 warning；`tests.cpp` 同样 0 error、0 warning。
- demo main 本次实跑：
  - Code01 输出 `8`；
  - Code02 输出 `2 -> 1 -> 4 -> 3 -> 5`；
  - Code03 输出 `7(random=11) 13(random=7) 11(random=-1)`；
  - Code04 输出 `true`；
  - Code05 输出 `2`；
  - Code06 输出 `1 -> 2 -> 3 -> 4`。
- `tests.cpp` 本次实跑输出 `all pass`。分组：Code01 800 组随机（A/B 前缀各 0~8、公共尾 0~8）+ 单节点/空指针边界，暴力用 `set` 求第一个命中；Code02 800 组随机 `n ≤ 12` 与数组暴力对拍 + `k = 1/9/100` 边界；Code03 500 组随机 `n ≤ 10`，查新老 `val`、`random` 指向、地址不同、原链表未变 + 单节点自指；Code04 800 组随机（一半造回文）与反转数组对拍，判完复查原链表；Code05 800 组随机 `n ≤ 10`、入环位置 `-1 ~ n-1`，与 `set` 暴力对拍 + 单节点自环/两节点互指；Code06 400 组 `n ≤ 20` 小数据 + 3 组 `n = 100000` 大数据。
- 六题都无递归，不需要加大栈（Code06 是迭代归并，`tests.cpp` 也用默认栈跑通）。

</details>
