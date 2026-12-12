# 014【入门】队列和栈入门题目-栈和队列相互实现

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

本集只有一道文件（两个 LeetCode 设计题合在一个 Java 文件里），题目不需要读输入，是纯结构设计题。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 用栈实现队列 | LeetCode 232 `implement-queue-using-stacks` | [ConvertQueueAndStack.cpp](../cpp/class014/ConvertQueueAndStack.cpp) 中的 `MyQueue` | 无输入；`push / pop / peek / empty` 四个接口 |
| 用队列实现栈 | LeetCode 225 `implement-stack-using-queues` | [ConvertQueueAndStack.cpp](../cpp/class014/ConvertQueueAndStack.cpp) 中的 `MyStack` | 无输入；`push / pop / top / empty` 四个接口 |

对应测试文件：[tests.cpp](../cpp/class014/tests.cpp)。

---

## 一、用栈实现队列（MyQueue）

### 题目描述

只允许使用两个栈，实现一个先入先出队列，支持 `push(x)`、`pop()`、`peek()`、`empty()`。
其中 `pop` 和 `peek` 调用时保证队列非空。

### 思路推导

栈是「后进先出」，队列是「先进先出」，两者的差别只在**取出的那一端**。一个栈单独用永远做不到队头先出，
所以必须准备两个栈：`in` 负责收，`out` 负责发。

- 新元素一律压进 `in`。
- 要取队头时，把 `in` 里的元素**全部**倒进 `out`。倒的过程本身就是一次逆序：`in` 栈顶是最后进来的，
  它第一个被压到 `out` 的栈底，于是最早进来的元素反而跑到了 `out` 的栈顶，正好就是队头。

原作者在 `inToOut()` 里写了两条必须遵守的规则，这两条是这个结构正确的全部原因：

1. **`out` 空了，才能倒数据。**
   如果 `out` 里还留着老元素，它们是更早进队的，必须先把它们取完；此时再倒数据会把新的元素压到
   `out` 的栈顶，直接插到老元素前面，顺序就乱了。
2. **如果倒数据，`in` 必须倒完。**
   `in` 里剩下的元素比 `out` 里的都新，但彼此之间仍是「越靠栈顶越新」。只倒一半的话，剩下那半会被
   后来的倒数据操作切成两段，段与段之间的先后关系就丢了。

### 状态定义与转移

| 状态 | 含义 |
| --- | --- |
| `in` | 新进来、尚未倒过去的元素，栈顶最新 |
| `out` | 已经逆序好的元素，栈顶就是队头 |

- `push(x)`：`in.push(x)`，随后调用 `inToOut()`（原作者的写法：`out` 若为空就顺手倒过去）。
- `pop()`：先 `inToOut()`，再 `out.pop()`。
- `peek()`：先 `inToOut()`，再 `out.top()`。
- `empty()`：`in.empty() && out.empty()`。

`push` 里也调 `inToOut()` 看起来是多做的，但它只在 `out` 为空时触发：此时队列里要么没有元素，
要么元素全在 `in` 里，先倒过去不违反上面两条规则，所以是安全的提前量，不改变正确性。

### 复杂度

- 空间：O(n)。
- `push / pop / peek / empty`：单次最坏 O(n)（那一次倒数据），但**每个元素一生只被倒一次**，
  从 `in` 搬到 `out` 之后就不会再回 `in`，所以 n 次操作总计 O(n)，**均摊 O(1)**。

### 易错点

- 在 `out` 非空时倒数据 —— 顺序直接错乱。
- 倒一半就把 `in` 留下 —— 同上。
- `empty()` 只看 `in` 或只看 `out` —— 必须两个都空才算空。

---

## 二、用队列实现栈（MyStack）

### 题目描述

只允许使用一个队列（标准队列接口：入队、出队、取队头、判空），实现一个后进先出栈，
支持 `push(x)`、`pop()`、`top()`、`empty()`。

### 思路推导

队列只能从队头出、队尾进，栈要的却是「最后进来的那个先出」。既然不能改队列的出入口，
那就**改元素在队列里的位置**：让栈顶元素永远待在队头。

做法只有一步「转圈」：新元素 `x` 先正常入队，落在队尾；然后把排在它前面的那 n 个老元素
依次「出队再入队」。转完一圈之后，老元素的相对顺序没变，但它们全体被挪到了 `x` 的后面，
`x` 自然就坐上了队头。

```
队列 [a, b, c]，push(d):
  offer(d)          -> [a, b, c, d]
  轮转 3 次（n = 3）
    poll a, offer a -> [b, c, d, a]
    poll b, offer b -> [c, d, a, b]
    poll c, offer c -> [d, a, b, c]
  队头 = d = 新的栈顶
```

于是：

- `pop()` 就是 `poll()`（取队头）。
- `top()` 就是 `peek()`（看队头）。
- `empty()` 就是队列判空。

整个设计里只有 `push` 是重的，其余全是队列原生的 O(1) 操作。

### 状态定义与转移

| 状态 | 含义 |
| --- | --- |
| `que` | 队列内部按「栈底 → 栈顶」排列，队头是栈顶 |

- `push(x)`：记 `n = que.size()`；`que.push(x)`；再循环 n 次 `{ que.push(que.front()); que.pop(); }`。
  注意 n 必须在入队**之前**取，否则会把新元素自己也转一遍（虽然结果碰巧也对，但多转一轮，且逻辑上说不清）。
- `pop()` / `top()` / `empty()`：直接映射到 `front` / `front` / `empty`。

### 复杂度

- 空间：O(n)。
- `push`：O(n)。`pop / top / empty`：O(1)。

### 易错点

- `n` 在 `offer(x)` 之后才取，循环次数多 1。
- 用「两个队列倒来倒去」也能做，但本题要求的是更省的**一个队列 + 轮转**；两种写法都符合题意，
  这里保留原作者的 O(n) 轮转版。
- 中文注释里的 `O(n)` 标的是 `push` 的代价，不是整个结构。

---

## C++ 移植要点

- **容器对应**：Java 的 `Stack<Integer>` → `std::stack<int>`；`LinkedList<Integer>` 当队列用 →
  `std::queue<int>`（底层默认 `deque`）。C++ 的 `stack` / `queue` 都是容器适配器，默认构造即空，
  不需要 Java 里的 `new`。
- **取栈顶**：Java 是 `peek()`，C++ 是 `top()`；`pop()` 在 C++ 里**只删除不返回**，所以
  `pop` 必须写成「先取 `top()` 存下来、再 `pop()`」，不能像 Java 那样 `return out.pop()`。
  这是本集最容易踩的坑。
- **类名保留**：原 Java 的 `MyQueue` / `MyStack` 是 `ConvertQueueAndStack` 的内部类，C++ 里写成
  同名的嵌套 `struct`，通过 `ConvertQueueAndStack::MyQueue` 访问。提交 LeetCode 时把对应内层
  struct 提成顶层、名字保持 `MyQueue` / `MyStack`（这两题 LeetCode 要求的类名就是它们，不是 `Solution`）。
- **访问控制**：原 Java 的 `inToOut()` 是 `private`，C++ 里用 `private:` 段保留，其余接口放回 `public:`。
- **字符/整数范围**：全程只有 `int`，没有溢出风险；`size()` 返回 `size_t`，赋给 `int n` 时显式
  `(int)` 转换，避免 `-Wall` 的符号比较告警。
- **入口**：原 Java 没有 `main`（纯设计题）。cpp 里补了一个最小自测 `main`，并用
  `#ifndef NO_MAIN` 包住，供 `tests.cpp` 以 `#define NO_MAIN` + include 的方式复用。

## 正确性验证

[tests.cpp](../cpp/class014/tests.cpp) 实际跑了四组检查：

1. **MyQueue 随机对拍**：200 轮 × 每轮 60 步随机操作（push / pop / peek / empty 四种），
   与 `std::queue` 逐操作比较返回值与空状态，最后把剩余元素全部弹出比对顺序。
2. **MyStack 随机对拍**：同样规模，与 `std::stack` 逐操作比对。
3. **互逆验证**：1000 个元素先入 `MyQueue`、按队列顺序弹出压入 `MyStack`，再出栈，结果必须是
   `999 … 0` 的严格逆序。
4. **最大数据边界**：各 10 万次 `push` 后逐次 `peek`+`pop`，检查顺序与空状态；MyStack 检查
   反序弹出。

编译（`-std=c++17 -O2 -Wall`）0 error 0 warning，运行输出 `all pass`。

## 本集小结

两道题是同一件事的两个方向：**结构的差别只在「谁先出」，那就用中转把该先出的元素挪到出口**。

- 栈 → 队列：两个栈，`out` 空才倒、倒就倒完；单次最坏 O(n)，均摊 O(1)。
- 队列 → 栈：一个队列，`push` 时把新元素转到队头；`push` O(n)，其余 O(1)。

真正要记的是那两条倒数据规则的**理由**，而不是代码本身 —— 记住理由，写的时候就不会在 `out` 非空
时手滑去倒。