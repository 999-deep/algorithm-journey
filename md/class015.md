# 015【入门】栈的入门题目-最小栈

> 视频：[算法讲解015（B站 · 左程云）](https://www.bilibili.com/video/BV15X4y177cM)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：把"求最小值"换成"**弹出最小值之后怎么还原上一个最小值**"。一个 `minValue` 变量在 pop 时必死，解法是让辅助栈在**每个高度**留一份快照（`min[i] = min(data[0..i])`），四个操作全 O(1)。原 Java 给两版：双 `Stack` 和双定长数组 + `size`，判定逻辑逐字对应，只换容器。

**先学什么**：PPT 第 1 页没有「前置知识：」标注，页面上直接是 LeetCode 155 的题面原话（「设计一个支持 push，pop，top 操作，并能在常数时间内检索到最小元素的栈」）。前一集 [014 队列和栈入门题目-栈和队列相互实现](../notes/class014.html) 在用两个栈拼结构，本集继续"开个辅助结构"这个套路；栈本身的链表/数组实现在 [013 队列和栈-链表、数组实现](../notes/class013.html)。

## 题目目录

- [最小栈（LeetCode 155，双栈版 / 双数组版）](#p1)

**文件**：只有一个实现文件 [GetMinStack.cpp](../cpp/class015/GetMinStack.cpp)，内含 `GetMinStack::MinStack1`（双栈）与 `GetMinStack::MinStack2`（双定长数组）两个嵌套 struct；对拍在 [tests.cpp](../cpp/class015/tests.cpp)。

---

## 一、Code01：最小栈（LeetCode 155，两版）

**关键观察**：`push` / `pop` / `top` 天生 O(1)，卡点只有 `getMin`。维护一个 `minValue` 能 O(1) 读到，但 `pop` 恰好弹掉当前最小值时，**上一个最小值已经没人记得了**。所以真正的问题不是"怎么求最小"，而是"**怎么在弹出后还原**"。还原只有两条路：把历史另外存一份（辅助栈），或把历史压进数据本身（差值栈/编码栈，本节不讲）。原作者走的是第一条。

### 版本一：双栈等高快照

**做法**：两个栈，`min` 栈和数据栈**高度永远相同**，`min[i]` 记 `data[0..i]` 的最小值。

**关键一步**：

```cpp
data.push_back(val);
if (min.empty() || val <= min.back()) min.push_back(val);
else                                  min.push_back(min.back());  // 不是不压，是再压一份
```

else 分支**必须压**，压的是"当前最小值的副本"。这一步是整题唯一容易写反的地方。

**为什么 pop 一次就能还原**：`min` 栈是"每个高度一份快照"，弹掉栈顶后露出来的那层，正好是"去掉刚弹掉的元素之后"的最小值，不需要任何重扫。

**不变量与归纳**：对任意 `0 ≤ i < size`，恒有 `min[i] = min(data[0..i])`。

- `push`：`min[size] = min(min[size-1], val)`，正是定义；
- `pop`：两个序列同时截断一位，前缀的最小值不受影响。

一步归纳就证完，不用分情况。

**关于 `<=` 和 `<`（旧稿这里说得不准，已核对）**：这一版两栈等高，写成 `<` **也能过**——没触发时 else 照样补了一份当前最小值，每层依然有快照。`<=` 只在**压缩写法**里才是必须的：那种写法是"只有出现新最小值才压 min 栈"（`if (min.empty() || val <= min.top()) min.push(val)`），`pop` 时再判断 `data.top() == min.top()` 才弹 min。此时用 `<` 就会出事：`push 0, push 1, push 0` 只留一份 0，弹掉后 `min` 栈空，下一次 `getMin` 直接崩。**记住区分：等高快照版无所谓，压缩版必须 `<=`。**

**复杂度**：四操作 O(1)；空间 O(n)，`min` 栈与数据栈等高，是用一倍空间换 O(1) 还原。

### 版本二：双定长数组 + size

**做法**：把两个 `Stack<Integer>` 换成 `int data[MAXN]` / `int min[MAXN]` + `int size`。`min.isEmpty()` 变 `size == 0`，`min.peek()` 变 `min[size-1]`，其余逐字对应。

**关键一步**：

```cpp
data[size] = val;
if (size == 0 || val <= min[size - 1]) min[size] = val;
else                                   min[size] = min[size - 1];
size++;
```

`pop()` 只 `size--`，不清数据——逻辑删除，下次 push 直接覆盖。

**`MAXN = 8001` 的来历**：原注释写明这是"几次提交实验出来的"，LeetCode 当时的测试数据里同一时刻栈内元素不超过这个量，并留话"如果补测试数据了，超过这个量导致出错，就调大"。**它是实测值，不是题面保证**：C++ 越界是 UB（Java 抛数组越界），所以这版只在你确认过规模时用。

**代价**：省掉动态容器的扩容与均摊，换来固定 `2 × 8001 × 4B ≈ 64KB` 的上限；这个 struct 当局部变量就占 64KB 栈，别放进深递归。

**边界与易错**：

- `size == 0 || val <= min[size - 1]` 的短路顺序不能反，否则空栈先读 `min[-1]`。
- `pop` 不要试图清零 `data[size]`，`size--` 就够。
- `top()` 读 `data`，`getMin()` 读 `min`，别读串。
- `MAXN` 要写成 `static const int`（测试里要 `MinStack2::MAXN`），写成普通成员就取不到类名限定。
- 空栈调 `top` / `getMin` 是 UB，题目保证不会这么调；C++ 没有 Java 的 `null` 兜底。

**自测**：LeetCode 样例（`push -2, push 0, push -3, getMin, pop, top, getMin`）实跑输出 `-3 / 0 / -2`（本次已运行，对应官方输出里的 `-3, 0, -2`）。

两个抓错样例（都本次实跑）：

- `push 2, push 5, push 1, getMin, pop, getMin` 应得 `1 / 2`。**专抓"只用一个 minValue 变量"**：弹掉 1 之后它拿不出 2。
- `push 0, push 1, push 0, getMin, pop, getMin` 应得 `0 / 0`。专盯压缩写法"弹掉唯一一份最小值"的错。

**复杂度**：四操作 O(1)；空间 O(n)（版本一）/ 固定 O(MAXN)（版本二）。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 容器 | `Stack<Integer>` → `std::vector<int>` 当栈用：`push_back` / `pop_back` / `back` / `empty` |
| `pop` 语义 | Java `Stack.pop()` 删除并返回；C++ `pop_back()` 返回 `void`，只删不返 |
| 内部类 | `MinStack1` / `MinStack2` 原是 `GetMinStack` 的内部类，C++ 保留为嵌套 struct，调用写 `GetMinStack::MinStack1` |
| 常量 | `public final int MAXN = 8001` 是实例常量；C++ 改 `static const int MAXN = 8001`，类内初始化即可，无需类外定义 |
| 定长数组 | `int[] data = new int[MAXN]`（堆）→ `int data[MAXN]` 作成员（随对象走）；别当深递归里的局部变量 |
| 命名冲突 | 成员名叫 `min`，会遮蔽 `std::min`：成员函数里写 `min(a, b)` 调不到标准库，要写 `std::min(a, b)`（cpp 用 if/else 绕开了） |
| 类名 | 提交 LeetCode 时把 `MinStack1` 或 `MinStack2` 改名 `MinStack`，构造方法同名 |
| 入口 | 原 Java 没有 `main`；cpp 补了一个读 `push x / pop / top / getMin` 的交互 `main`，用 `#ifndef NO_MAIN` 包住，只供本地验证 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++ -std=c++17 -O2 -Wall` 分别编译 `cpp/class015/GetMinStack.cpp` 与 `cpp/class015/tests.cpp`，均 0 error、0 warning。
- demo main 本次实跑（喂 LeetCode 样例 7 条操作）：

```
-3
0
-2
```

- 补充样例本次实跑：`2 / 5 / 1 → getMin=1, pop, getMin=2` 输出 `1` `2`；`0 / 1 / 0 → getMin=0, pop, getMin=0` 输出 `0` `0`。
- `tests.cpp` 本次实跑输出 `all pass`（1.1 s ~ 3.2 s，随机器负载浮动）。检查内容：200 轮 × 500 步随机操作、两档值域（`±10` 与 `±10⁶`），每步比对 MinStack1 / MinStack2 / 暴力栈（`getMin` 全扫）的 `top` 与 `getMin`；随后撑满 `MAXN = 8001`（单调递减压入，逐层比 `getMin`，弹空后再复用）、重复最小值、`INT_MIN / INT_MAX` 两极值。
- 待核实：LeetCode 155 现行题面只限制总调用次数，**没有**"同一时刻栈内元素 ≤ 8001"的承诺（8001 是原作者当年的实测值）。这不影响版本一的正确性，只影响版本二会不会越界；若真出现更大的栈深，把 `MAXN` 调大或改用版本一。

</details>
