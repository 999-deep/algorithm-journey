# 012【入门】链表入门题目-划分链表

> 视频：[算法讲解012（B站 · 左程云）](https://www.bilibili.com/video/BV1SV4y1i76r)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：LeetCode 86。把一条链表按 `x` 分成「小于 x」和「大于等于 x」两段，**段内保持原来的相对顺序**，只改 `next`、不新建节点。练的是链表重排的通用骨架：两条临时链 + 各自头尾指针 + 边遍历边摘。

**先学什么**：PPT 第 1 页原话是「前置知识：理解链表及其基本调整」，后面跟着「建议：做过这个题的同学跳过」。链表指针怎么改看 [009 单双链表及其反转-堆栈诠释](../notes/class009.html)；上一集 [010 链表入门题目-合并两个有序链表](../notes/class010.html) 是两条链归并，本集是「一条链拆成两条、再拼回去」。不依赖后续课程。

## 题目目录

- [分隔链表（LeetCode 86）](#p1)

**文件**：[PartitionList.cpp](../cpp/class012/PartitionList.cpp)，对拍在 [tests.cpp](../cpp/class012/tests.cpp)。

---

## 一、Code01：分隔链表（LeetCode 86）

**关键观察**：答案的形状是固定的——`（<x 的节点，按原序）+（>=x 的节点，按原序）`。所以既不用排序，也不用比较除 `<x` 以外的任何东西：扫一遍，把每个节点从原链上摘下来挂到两条临时链的尾部，最后首尾相接。**相对顺序靠尾插保证，不是靠排序保证**——tail 指针往哪挪，节点就按什么顺序排队。

**为什么这么写而不是转数组**：转数组 + `stable_partition` + 重建是 O(n) 额外空间，而且违背题目「调整指针」的本意；四个头尾指针的写法额外空间 O(1)，每个节点只碰常数次。唯一代价是「摘干净」这个细节不能省，见下面的易错。

**状态与不变量**：

| 变量 | 含义 |
| --- | --- |
| `leftHead` / `leftTail` | `<x` 这一段的头 / 尾 |
| `rightHead` / `rightTail` | `>=x` 这一段的头 / 尾 |
| `next` | 当前节点的后继，摘链之前先存下来 |
| `head` | 当前正在分类的原链节点 |

每轮开始时的两条不变量：left 链和 right 链**各自内部保持原相对顺序**；两链的尾节点 `next` 都是 `nullptr`（每摘一个就置空）。`head` 起是尚未分类的原链剩余段。第二条件就是最后拼接不成环的关键。

**关键一步**：先存后路、先摘干净、再挂。

```cpp
while (head != nullptr) {
    next = head->next;       // ① 先记住剩下的
    head->next = nullptr;    // ② 把当前节点摘成孤立节点
    if (head->val < x) {
        if (leftHead == nullptr) leftHead = head; else leftTail->next = head;
        leftTail = head;
    } else {
        if (rightHead == nullptr) rightHead = head; else rightTail->next = head;
        rightTail = head;
    }
    head = next;             // ③ 继续
}
if (leftHead == nullptr) return rightHead;   // ④ 左段空，直接返回右段
leftTail->next = rightHead;                  // ⑤ 右段空时这里正好是结尾
return leftHead;
```

② 不是可选项。反例 `1 → 3 → 2`、`x = 3`：处理 3 时它的 `next` 还指着 2，等 2 被挂进左段后，右段的 3 仍然指着 2，拼接后会得到 `1 → 2 → 3 → 2 …` 的环。先置空再挂，每条链的尾永远是干净的。

**边界与易错**：

- **左段为空**（所有节点都 `>= x`）时不能碰 `leftTail`，必须用 ④ 提前返回；否则是往空指针上写 `next`。
- **右段为空**时 ⑤ 把 `leftTail->next` 赋成 `nullptr`，合法，不用特判。
- **用尾插，别头插**：`head->next = leftHead` 会让顺序整体反过来，等于不满足「保持相对顺序」。
- **空链表**：循环一次不执行，`leftHead == nullptr`，返回 `rightHead`（也是 `nullptr`）。
- **不 new 不 delete**：函数只改指针，节点所有权仍在调用方；`tests.cpp` 里逐条释放。别在函数里 delete，那是双重释放。
- **`x` 落在值域外**：比所有值大都全部进左段，比所有值小都全部进右段，两条退化路径都要过。

**自测**：

- `6 3` + `1 4 3 2 5 2` → `1 2 2 4 3 5`（本次已运行，题面样例 1）。
- `2 2` + `2 1` → `1 2`（本次已运行，样例 2：x 正好等于所有值，全进右段）。
- `4 100` + `4 1 2 3` → `4 1 2 3`（本次已运行：x 大于所有值，全进左段，左链整条直接返回）。
- `tests.cpp` 本次实跑 `all pass`：20 万组随机（n≤30、值域 [-100,100] 大量重复值、x∈[-200,200]）与 `std::stable_partition` 对拍，并逐组验四条不变量（节点数、多重集合、分区正确、稳定序）；另有 2 万组 n≤200 和 100 万节点压力（含「全部 <x」的收尾路径）。

**复杂度**：时间 `O(n)`，每个节点访问一次；额外空间 `O(1)`（四个头尾指针 + 一个 `next`），结果复用原节点。

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `null` | C++ 用 `nullptr`，`head != nullptr` 判空 |
| 成员访问 | `head.val` → `head->val`，`head.next` → `head->next` |
| 类结构 | Java 里 `Solution.partition` 是静态方法；C++ 提升为 `PartitionList::partition`，提交时 `struct PartitionList` 改名 `Solution` |
| 不分配内存 | 函数里没有 `new` / `delete`，纯改指针；释放交给 `tests.cpp` |
| 输入 | 原题是 LeetCode 模式无 IO；cpp 的 `main` 读 `n x` + n 个数，仅本地演示，用 `#ifndef NO_MAIN` 包住 |
| `stable_partition` | 只在测试里当参考实现，解法本身不许用 |

数据范围（已核对 LeetCode 86 题面）：节点数 `[0, 200]`，`-100 ≤ Node.val ≤ 100`，`-200 ≤ x ≤ 200`。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++.exe (GCC) 16.2.0`，`-std=c++17 -O2 -Wall` 分别编译 `PartitionList.cpp`、`tests.cpp`，均 exit 0、0 warning。
- demo main 本次实跑（输入 `n x` 后跟 n 个节点值）：
  - `6 3` / `1 4 3 2 5 2` → `1 2 2 4 3 5`
  - `2 2` / `2 1` → `1 2`
  - `4 100` / `4 1 2 3` → `4 1 2 3`
- `tests.cpp` 本次实跑 → `all pass`（对拍 `stable_partition` + 四条不变量逐项检查）。
- 题面数据范围已打开 leetcode.cn 题目页核对。

</details>
