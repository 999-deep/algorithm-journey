# 014【入门】队列和栈入门题目-栈和队列相互实现

> 视频：[算法讲解014（B站 · 左程云）](https://www.bilibili.com/video/BV1E14y1B7j4)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：两道 LeetCode 设计题，是同一件事的两个方向——栈和队列存的元素完全一样，**唯一差别是"谁先出"，那就用一次中转把该先出的元素挪到出口**。用两个栈拼队列（均摊 O(1)），用一个队列拼栈（push O(n)）。顺手把 C++ 容器适配器 `top()` / `pop()`（只删不返）的语义钉死。

**先学什么**：PPT 第 1 页没有「前置知识：」标注，页面上直接是 LeetCode 232 的题面原话（「请你仅使用两个栈实现先入先出队列……你只能使用标准的栈操作」）。按教程顺序，前一集是 [013 队列和栈-链表、数组实现](../notes/class013.html)，本集默认你已经会写 push / pop；更早的 [009 单双链表及其反转-堆栈诠释](../notes/class009.html) 给了"只改指针、不搬数据"的底子，本节只借用结论。

## 题目目录

- [用两个栈实现队列（LeetCode 232）](#p1)
- [用一个队列实现栈（LeetCode 225）](#p2)

**文件**：两题合在一个实现文件里 [ConvertQueueAndStack.cpp](../cpp/class014/ConvertQueueAndStack.cpp)，对应 `ConvertQueueAndStack::MyQueue` 和 `ConvertQueueAndStack::MyStack` 两个嵌套 struct；对拍在 [tests.cpp](../cpp/class014/tests.cpp)。

---

## 一、用两个栈实现队列（LeetCode 232）

**关键观察**：一个栈只有一个口，怎么摆都变不出第二个口，所以至少要两个——`in` 只管收，`out` 只管发。倒一次就反转一次序，队头自然被翻到出口。

**手推 1 → 2 → 3**：三个全 push 进 `in`，`in` 从底到顶是 `1 2 3`。要取队头时把 `in` 全倒进 `out`：先弹 3 压进去，再 2、再 1，`out` 从底到顶变成 `3 2 1`，**栈顶是 1，正好是最早进来的那个**。

**两条规则（原注释，也是这个结构正确的全部理由）**：

1. **`out` 空了才能倒**：`out` 里剩的都是更早进队的，还没出完；这时倒进来，新元素会直接压在 `out` 栈顶，插到老元素前面。
2. **倒就倒完**：`in` 的栈顶最新、栈底最老；倒一半停下，留在 `in` 里的是**最老的几个**，它们得等 `out` 排空才能再倒，等于排到了更新的一批后面。

**状态与不变量**：`out` 里的元素全部比 `in` 里的老；`out` 栈顶就是下一个该出的队头，`pop` / `peek` 只看它。

**关键一步**：

```cpp
private:
	void inToOut() {
		if (out.empty()) {
			while (!in.empty()) { out.push(in.top()); in.pop(); }
		}
	}
```

`push` 里也调一次 `inToOut()`：此时要么队列空、要么元素全在 `in`，倒过去不违反上面任何一条，是安全的提前量。

**边界与易错**：

- `empty()` 必须两栈都看：`in.empty() && out.empty()`。只看 `in`，刚倒完数据的那一刻会误判为空。
- `pop` / `peek` 进门第一件事就是 `inToOut()`，否则 `out` 空时无元素可取。
- C++ 的 `stack::pop()` 返回 `void`：必须 `int x = out.top(); out.pop();` 两步；Java 的 `out.pop()` 直接返回值。
- 漏掉 `out.empty()` 守卫不会崩，但顺序会错——见下面的自测。

**自测**：main 里 `push(1) push(2)` 后 `peek / pop / empty`，实跑输出 `1 1 0`（本次已运行）。

更能抓错的是 `push 1, push 2, pop, push 3, pop, pop`，正确应得 `1 2 3`；把守卫去掉（`inToOut` 无条件倒）后同一序列实测得 `2 3 1`（本次用 tmpdir 下的对照程序跑过）。**这条专抓"`out` 非空还倒数据"**。

**复杂度**：空间 O(n)。单次 `pop` / `peek` 最坏 O(n)（那一次要把 `in` 倒空），但每个元素一生最多从 `in` 搬到 `out` 一次、搬过去就不会再回来，n 次操作总搬运量 ≤ n，所以**均摊 O(1)**；`push` / `empty` 严格 O(1)。

---

## 二、用一个队列实现栈（LeetCode 225）

**关键观察**：队列只能队头出、队尾进，想让"最后进来的先出"只剩一条路——**让栈顶永远坐在队头**。插入是唯一会破坏这一点的操作，所以代价全压在 `push` 上，之后 `pop` / `top` / `empty` 全是队列原生的 O(1)。

**手推 `[a,b,c]` push(d)**：入队后 `[a,b,c,d]`，再轮转 n = 3 次（n 是入队前的元素数）：

```
[a,b,c,d] --poll a,offer a--> [b,c,d,a] --poll b--> [c,d,a,b] --poll c--> [d,a,b,c]
```

老元素的相对顺序没变，只是整体后移一格，`d` 坐上了队头。

**关键一步**：

```cpp
int n = (int) que.size();   // 必须在 push 之前取
que.push(x);
for (int i = 0; i < n; i++) { que.push(que.front()); que.pop(); }
```

`n` 若在 `push` **之后**取，就会多转一轮：转 `n+1` 次等于转满一圈回到原样，队头退回最老的 `a`。这**不是"多转一轮也无所谓"，是直接错**——旧稿此处写"结果碰巧也对"，已核对为错：对照程序 `push(1) push(2)` 后 `top()` 返回 `1` 而不是 `2`。

**边界与易错**：

- `n` 取在 `push` 之前（或者取在之后、循环 `n-1` 次），两写法只差这一行，结果完全不同。
- `pop()` = `front()` + `pop()`（`queue::pop()` 同样不返回值），`top()` = `front()`。
- 两个队列倒来倒去也能做，但要多一个容器、常数更大；本题保留一个队列的轮转版。
- `size()` 返回 `size_t`：赋给 `int` 时显式 `(int)`，循环里写成 `i < (int) que.size()`，否则有符号 / 无符号比较会吃 `-Wall` 的告警。

**自测**：main 里 `push(1) push(2)` 后 `top / pop / empty`，实跑输出 `2 2 0`（本次已运行）。抓错样例：`push 1, push 2, top` 必须是 `2`，`n` 取晚了的版本给 `1`（本次对照跑过）。

**复杂度**：空间 O(n)；`push` O(n)（要轮转当前全部元素），`pop` / `top` / `empty` O(1)。连续 n 次 push 总计 O(n²)——拿 push 换其余操作的 O(1)，和上一题正好相反。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 容器对应 | `Stack<Integer>` → `std::stack<int>`；`LinkedList` 当队列用 → `std::queue<int>`。C++ 的适配器默认构造即空，没有 Java 的 `new` |
| `pop` 语义 | Java 的 `pop()` 删除并返回；C++ 的 `pop()` 只删、返回 `void`，必须先 `top()` 再 `pop()`。本集最容易踩的坑 |
| 取栈顶 | Java `peek()` → C++ `top()`；队列侧 Java `poll/peek` → C++ `front()+pop()` / `front()` |
| 内部类 | 原 Java 的 `MyQueue` / `MyStack` 是 `ConvertQueueAndStack` 的内部类，C++ 写成同名嵌套 struct，访问写 `ConvertQueueAndStack::MyQueue` |
| 访问控制 | 原 `inToOut()` 是 `private`，C++ 用 `private:` 段保留，其余接口放回 `public:` |
| 提交类名 | 这两题 LeetCode 要的类名就是 `MyQueue` / `MyStack`（不是 `Solution`），提交时把内层 struct 提成顶层即可 |
| 入口 | 原 Java 没有 `main`（纯设计题），cpp 补了一个最小自测 `main`，用 `#ifndef NO_MAIN` 包住供 tests 复用 |

数据范围：LeetCode 232 / 225 都只保证"调用合法"（不空取），元素是 `int`，全程无溢出风险。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++ -std=c++17 -O2 -Wall` 分别编译 `cpp/class014/ConvertQueueAndStack.cpp` 与 `cpp/class014/tests.cpp`，均 0 error、0 warning。
- demo main 本次实跑输出 `1 1 0` 和 `2 2 0`（MyQueue / MyStack 各一行）。
- `tests.cpp` 本次实跑输出 `all pass`，耗时约 8 秒（两次运行 7.96 s / 8.30 s）。检查内容：MyQueue 用 200 轮 × 60 步随机操作对拍 `std::queue`（逐操作比返回值与空状态，最后把剩余元素全部弹出比顺序）；MyStack 用 200 轮 × 60 步对拍 `std::stack`；互逆验证 1000 个元素先进 MyQueue、按队列顺序弹出压入 MyStack，出栈必须是严格逆序；大边界各 10 万次 push 后逐个 `peek`+`pop`。
- 这 8 秒里绝大部分是 MyStack 的 10 万次 push——每次 O(n)，合计约 5×10⁹ 次轮转，是这题 push 天生 O(n)，不是实现慢。
- 陷阱对照（tmpdir 下临时程序，不入库）：无条件倒数据的 MyQueue 在同一序列上给 `2 3 1`；`n` 取晚的 MyStack 在 `push(1) push(2)` 后 `top()` 给 `1`。
- 待核实：无。两题题面、类名、复杂度都已按原文核对。

</details>
