# 015【入门】栈的入门题目-最小栈

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

本集在 `src/class015` 下只有 **1 个** java 文件 `GetMinStack.java`，对应 PPT《算法讲解015【入门】栈的入门题目-最小栈》。题目是 LeetCode 155，属于「设计题」：不是给一组输入算一个答案，而是让你实现一个数据结构，判题机按操作序列调用你的方法。

原 java 里给了**两个版本**：`MinStack1` 用两个 `java.util.Stack` 同步压弹，`MinStack2` 用两个定长数组 + 一个 `size` 手写栈。两版思路同源，区别只在容器。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 最小栈（MinStack1：双 Stack 版） | LeetCode 155 | [GetMinStack.cpp](../cpp/class015/GetMinStack.cpp) | 设计题，无传统输入；文件内附调试用交互 main |
| 最小栈（MinStack2：双数组手写栈版） | LeetCode 155 | [GetMinStack.cpp](../cpp/class015/GetMinStack.cpp) | 同上 |

测试文件：[tests.cpp](../cpp/class015/tests.cpp)（`#define NO_MAIN` 后 include，随机对拍 + 撑满 `MAXN` 的边界）。

两个版本放在同一个 java 文件里（都是 `GetMinStack` 的内部类），所以 C++ 也只出一个 `GetMinStack.cpp`，保留为 `GetMinStack::MinStack1` / `GetMinStack::MinStack2` 两个内部 struct，**没有拆成两个 cpp**。

## 一、题目与朴素解法的瓶颈

要求：`push(x)`、`pop()`、`top()`、`getMin()` 四个操作全部 **O(1)**。

只用**一个**栈的话，`push / pop / top` 天然 O(1)，卡在 `getMin`：

- 想 O(1) 拿到最小值，最直觉的是维护一个 `minValue` 变量，`push` 时 `minValue = min(minValue, x)`；
- 但 `pop` 弹出当前最小值之后，**上一个最小值是多少已经丢了**。除非把栈扫一遍，那就 O(N)。

所以问题不是"怎么求最小值"，而是"**弹出最小值之后怎么还原出上一个最小值**"。这就是本集的核心。

## 二、双栈同步法（MinStack1）

### 思路推导

原作者的做法是再开一个"最小值栈"，让它在**每一个高度**上都记录"从栈底到这一层的最小值"：

- `data` 栈：正常存数据，压弹完全照旧；
- `min` 栈：**高度永远和 `data` 一致**，`min[i]` 表示 `data[0..i]` 这段的最小值。

`push(val)` 时，`min` 栈压入的是 `min(栈里原有的最小值, val)`：

```cpp
data.push_back(val);
if (min.empty() || val <= min.back()) {
    min.push_back(val);
} else { // !min.isEmpty() && val > min.peek()
    min.push_back(min.back());
}
```

注意 else 分支**不是不压**，而是把当前最小值**再压一份**。这一点是最容易写错的地方：如果只在 `val <= min.peek()` 时才压 `min`，两栈高度就会错位，`pop` 一次之后 `min` 栈顶对应的就不是当前栈的最小值了。

`pop()` 时两栈一起弹，`getMin()` 直接读 `min` 栈顶。因为 `min` 栈是"每个高度一份快照"，弹出最小值后，露出来的那一层天然就是"去掉这个最小值之后的最小值"——**还原问题被"多存一份历史"解决了**。

### 状态定义与转移

把整个栈看成一个状态 `S = (data[0..size-1], min[0..size-1])`：

- 初始状态：`size = 0`，两栈皆空。
- 转移 `push(x)`：`data' = data + [x]`，`min' = min + [min(min.top, x)]`（空栈时就是 `x`）。
- 转移 `pop()`：两个序列同时去掉末尾一个元素。
- 不变量：对任意 `0 <= i < size`，`min[i] == min(data[0..i])`。`push` 时由定义直接成立，`pop` 只是截断前缀，不变量保持。**归纳法一步就能证完**。

### 复杂度

- 时间：四个操作都是常数次 `push_back / pop_back / back`，**O(1)**。
- 空间：`min` 栈和数据栈等高，**O(N)**，比"只存一个 minValue"多一倍空间，换来 O(1) 的还原。

### 易错点

1. 比较用 `<=` 而不是 `<`。用 `<` 时，重复的最小值只有第一份进 `min` 栈，弹掉它之后 `min` 栈顶就变成更大的值，`getMin` 直接错。测试里专门有 `push 0, push 1, push 0` 再连弹两次的用例。
2. `min` 栈必须**每层都压**，不能"只在更小时压"。
3. `top()` 读的是 `data`，不是 `min`。

## 三、双数组手写栈（MinStack2）

### 思路推导

`MinStack1` 的容器换成了 `java.util.Stack`（底层是 `Vector`，有扩容和同步开销）。原作者的第二版把容器换成**两个定长数组 + 一个 `size` 指针**：

```java
public final int MAXN = 8001;

public int[] data;
public int[] min;
int size;
```

`push` 的判定逻辑和第一版逐字对应，只是 `min.isEmpty()` 变成 `size == 0`，`min.peek()` 变成 `min[size - 1]`：

```cpp
data[size] = val;
if (size == 0 || val <= min[size - 1]) {
    min[size] = val;
} else {
    min[size] = min[size - 1];
}
size++;
```

`pop()` 直接把 `size--`（不真的清数据，靠 `size` 逻辑删除），`top()` 读 `data[size-1]`，`getMin()` 读 `min[size-1]`。

原作者留了注释说明 `MAXN = 8001` 的来历：**这是几次提交实验出来的**——LeetCode 的测试数据中，同一时刻栈内元素不超过这个量。他还提醒"如果 leetcode 补测试数据了，超过这个量导致出错，就调大"。这句话要照抄进笔记，因为它是一个**实测出来的经验值，不是题目保证**。

### 状态定义与转移

状态就是 `(size, data[0..size-1], min[0..size-1])`，和第一版完全同构，只是用**连续数组 + 栈顶下标**代替了动态容器。不变量同样是 `min[i] == min(data[0..i])`。

### 复杂度

- 时间：四操作 O(1)，且没有 `vector` 扩容的均摊成本。
- 空间：固定 `2 * MAXN * 4B ≈ 64KB`，是**用固定上限换掉动态扩容**。代价是超过 `MAXN` 会越界（java 是 `ArrayIndexOutOfBounds`，C++ 是 UB），所以这个版本只在你确认过数据规模时才能用。

### 易错点

1. `size == 0` 的判断必须在读 `min[size - 1]` **之前**，`||` 的短路顺序不能反。
2. `pop` 只减 `size`，不要试图把 `data[size]` 清零——多此一举，而且 `size` 复位后新 `push` 会直接覆盖。
3. 数组开在对象里而不是方法里，否则每次操作都要重新分配。

## 四、C++ 移植要点

1. **类名与内部类**：原 java 的 `GetMinStack` 是空壳外层类，`MinStack1 / MinStack2` 是它的内部类。C++ 里保留成 `struct GetMinStack { struct MinStack1 {...}; struct MinStack2 {...}; };`，调用处写 `GetMinStack::MinStack1`。内部类在 C++ 里**不能**像 java 那样直接互相访问对方的实例字段，但这两版本来就互不依赖，没影响。
2. **`Stack<Integer>` → `vector<int>`**：`push` → `push_back`，`pop`（java 的 `pop` 返回并删除）→ `pop_back`（C++ 的 `pop_back` 返回 `void`，**不返回值**），`peek` → `back`，`isEmpty` → `empty`。java 的 `Stack.pop()` 有返回值，这点 C++ 没有对应物，别指望 `st.pop()` 拿到值。
3. **`MAXN` 的写法**：java 的 `public final int MAXN = 8001;` 是实例常量；C++ 里改成 `static const int MAXN = 8001;`，这样测试里能写 `GetMinStack::MinStack2::MAXN`。`static const int` 在类内初始化、不需要类外定义（C++17 起 `inline static` 也行，这里用 `static const int` 更贴近原意）。
4. **定长数组作成员**：`int data[MAXN];` 直接作成员，`sizeof(MinStack2)` 约 64KB，别把它放到栈上递归里。原 java 是 `new int[MAXN]` 堆分配，语义上等价。
5. **没有 main**：原 java 是 LeetCode 设计题，没有 `main`。为了满足"每个 cpp 必须能单独编译链接"的要求，文件末尾补了一个 `#ifndef NO_MAIN` 包住的交互式 `main`（读 `push x / pop / top / getMin`），**只用于本地验证，不是题目的一部分**，提交 LeetCode 时整个 `main` 块删掉即可，同时把 `MinStack1` 或 `MinStack2` 改名为 `MinStack`（原注释：「提交时把类名、构造方法改成 MinStack」）。
6. **整数范围**：`getMin` 返回 `int`，测试里用了 `INT_MIN / INT_MAX`，`<=` 比较不需要任何特殊处理；如果按 java 的 `Integer` 装箱思路写成 `int`，空栈的 `null` 语义就没了，C++ 里空栈调用 `top/getMin` 是 UB，题目保证不会这么调。
7. **`-Wall` 下的零警告**：`MinStack2` 的 `data/min` 数组未初始化，但只在 `size` 范围内读写，`-Wall` 不会报；`MinStack1` 的 `clear()` 在构造里其实多余（`vector` 默认就是空的），保留只是为了对应 java 构造方法里显式 `new` 的语义。

## 五、正确性验证

[tests.cpp](../cpp/class015/tests.cpp) 实际跑了这些检查：

1. **随机对拍（200 轮 × 500 步，两档值域）**：值域分别取 `[-10,10]` 和 `[-10^6,10^6]`，用 `mt19937` 生成 `push / pop / top` 三种操作（空栈时强制 `push`，避免 pop 空栈）。每一步之后同时比对 `MinStack1`、`MinStack2` 与暴力栈（`getMin` 直接把 `vector` 扫一遍取最小）的 `top` 和 `getMin`。小值域是为了撞出大量重复值和"最小值被弹走"的场景。
2. **撑满边界**：往 `MinStack2` 里连续压 `MAXN = 8001` 个**单调递减**的数，每压一个就比对 `top/getMin`（此时最小值一直在变），确认下标 `0..8000` 全部可用、`getMin() == 1`；再逐个弹到空，边弹边比对，确认 `size` 递减过程中 `min[size-1]` 始终正确。
3. **复位后再用**：弹空后重新 `push(-7)`，确认 `size` 归零后能正常复用。
4. **重复最小值**：`push 0, push 1, push 0`，弹两次，`getMin` 始终为 `0`——这正是 `<=` 与 `<` 的分水岭。
5. **两极值**：`INT_MAX, INT_MIN, 0` 依次入栈再弹，确认没有溢出/比较错误。

运行结果：`tests.exe` 打印 `all pass`；两个 cpp 与 `tests.cpp` 均以 `g++ -std=c++17 -O2 -Wall` 编译，0 error、0 warning。

## 六、本集小结

1. 最小栈的关键不是"记录最小值"，而是"**弹出后能还原上一个最小值**"。解法是让辅助栈在**每个高度**都留一份快照，空间换时间。
2. 辅助栈必须和数据栈**等高**、同步压弹，比较用 `<=`——这两条是这题全部的坑。
3. 同一个思路可以换容器：`Stack` 版通用、`数组 + size` 版更快但要预先知道上限。原作者用 `MAXN = 8001` 是实测出来的，不是题面保证，属于"能用但要知道它为什么能用"的写法。
4. 设计题在 C++ 里要注意 `pop_back()` 不返回值、`static const` 成员的写法，以及"原题没有 main"时如何补一个只用于本地验证的入口。