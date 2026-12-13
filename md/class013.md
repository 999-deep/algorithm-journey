# 013【入门】队列和栈-链表、数组实现

> 视频：[算法讲解013（B站 · 左程云）](https://www.bilibili.com/video/BV18X4y177vA)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：把队列和栈各写两遍——先直接用语言自带容器，再用定长数组加下标；最后是 LeetCode 622 循环队列。真正要带走的是三个不变式：队列区间 `[l, r)`、栈的 `size` 是元素个数而不是栈顶下标、循环队列的 `size` 用来消除 `l == r` 的二义性。数组版的容量前提还各不相同：队列按「加入总次数」开，栈按「同时元素个数」开。

**先学什么**：PPT 第 1 页原话是「前置知识：链表」，后一句是「建议：比较初级，会的可以跳过，但是要注意环形队列用数组实现这个高频考点」。链表基础见 [009 单双链表及其反转-堆栈诠释](../notes/class009.html)；下一集 [014 队列和栈入门题目-栈和队列相互实现](../notes/class014.html) 会拿这两个结构互相模拟，所以这里要写得能直接复用。

## 题目目录

- [Queue1：语言自带容器实现队列](#p1)
- [Queue2：定长数组实现队列](#p2)
- [Stack1：语言自带容器实现栈](#p3)
- [Stack2：定长数组实现栈](#p4)
- [MyCircularQueue：设计循环队列（LeetCode 622）](#p5)

**文件**：五个结构都在 [QueueStackAndCircularQueue.cpp](../cpp/class013/QueueStackAndCircularQueue.cpp)（原 java 一个文件五个内部类，一 java 一 cpp）；对拍在 [tests.cpp](../cpp/class013/tests.cpp)。

---

## 一、Queue1：语言自带容器

**关键观察**：作者原话「其实内部就是双向链表，常数操作慢」「单向链表就足够了」。队列只要尾进头出，不需要往回走，双向链表是过度配置。C++ 这边 `std::queue` 默认底层是 `deque`，分段连续的动态结构，不是链表，但同样带常数开销。

**状态与不变量**：队列内容全由容器维护，FIFO；`isEmpty` 是唯一要调用方自己守的纪律——任何取头操作之前先判空。

**关键一步**：`poll` 必须「先取 front 再 pop」，因为 `pop()` 不返回值：

```cpp
int poll() {
    int num = queue.front();
    queue.pop();
    return num;
}
```

**边界与易错**：Java 的 `LinkedList.poll()` 在空时返回 null，拆箱成 `int` 会 NPE；C++ 的 `std::queue::front()` 在空时是未定义行为，没有异常也没有兜底。所以在 C++ 里「先 isEmpty」不是风格，是正确性。

**自测**：`tests.cpp` 用 `std::deque` 做参考，5000 轮随机操作逐次对拍 `poll` / `peek` / `isEmpty` / `size`（本次已运行，计入 `all pass (checks = 10407230)`）。

**复杂度**：单次均摊 `O(1)`；空间 `O(队列元素个数)`，每个元素多一层节点/块，常数比数组大。

## 二、Queue2：定长数组加 `[l, r)`

**关键观察**：`l` 管出、`r` 管进，有效区间是**左闭右开** `[l, r)`——原作者在 `poll` 旁边留的 `// l...r-1 r`、`// [l..r)` 就是这个意思。定了这个约定，六个方法全是一行：入队写 `queue[r++]`，出队读 `queue[l++]`。

**状态与不变量**：底层 `queue[0..n-1]`；`0 ≤ l ≤ r ≤ n`；有效元素是 `queue[l..r-1]`；`size = r - l`；队尾元素是 `queue[r-1]`。

**关键一步**：

```cpp
void offer(int num) { queue[r++] = num; }
int poll()          { return queue[l++]; }
int head()          { return queue[l]; }
int tail()          { return queue[r - 1]; }
bool isEmpty()      { return l == r; }
int size()          { return r - l; }
```

**边界与易错**：

- **数组长度要按「加入总次数」开，不是「同时元素个数」**。`l`、`r` 只增不减，做 n 次 offer 后 `r == n`，第 n+1 次就写穿数组。tests 里专门有一组「总 offer 数 = n、边进边出」来验证这条——旧稿记录过早期按同时个数开、`r` 写穿堆、进程 `0xC0000374` 退出的教训。
- `tail()` 是 `queue[r - 1]` 不是 `queue[r]`：`r` 指向的是下一个空位，不指向元素。
- 空队列上调 `poll` / `head` / `tail` 是未定义行为，调用方先判 `l == r`。
- 别把 `[l, r)` 写成 `[l, r]`，否则 `isEmpty`、`size`、`tail` 三处会同时错。

**自测**：tests 5000 轮随机，每轮 n∈[1,40]、最多 60 次操作（offer 总数不超过 n），与 deque 对拍；另有 n = 10^6 塞满再弹空、以及总 offer = 10^6 的边进边出（本次已运行）。

**复杂度**：每操作 `O(1)`；空间 `O(n)` 连续内存，缓存友好。

## 三、Stack1：语言自带容器

**关键观察**：作者原话「其实就是动态数组，不过常数时间并不好」。Java 的 `Stack` 继承 `Vector`，扩容要整体拷贝，方法还带 `synchronized`——刷题单线程，这层锁纯属白给。C++ 的 `std::stack` 默认底层是 `deque`。

**状态与不变量**：LIFO，栈顶是唯一出入口。

**关键一步**：和 Queue1 一样，`pop` 先取 `top` 再 `pop`：

```cpp
int pop() {
    int num = stack.top();
    stack.pop();
    return num;
}
```

**边界与易错**：空栈 `pop`，Java 抛 `EmptyStackException`，C++ 的 `top()` 是未定义行为；`peek` 也一样，先判空。

**自测**：与 Stack2 一起，5000 轮随机操作同时和 `vector` 参考实现逐次对拍（本次已运行）。

**复杂度**：均摊 `O(1)`，扩容那一次 `O(n)`；空间 `O(元素个数)`。

## 四、Stack2：定长数组加 `size`

**关键观察**：和 Queue2 的对照是作者特意点出来的：Queue2 要求「加入总次数 ≤ n」，Stack2 只要求「**同时待在栈里的元素个数 ≤ n**」，因为「发生弹出操作之后，空间可以复用」。原因很简单——栈只在一端进出，前 `size` 个位置永远是从栈底到栈顶的连续一段，弹出去的位置马上能被下一次 push 覆盖。

**状态与不变量**：底层 `stack[0..n-1]`；`size` 既是元素个数，也是「栈顶的下一个空位」；有效元素 `stack[0..size-1]`，栈顶是 `stack[size-1]`；`0 ≤ size ≤ n`。

**关键一步**：

```cpp
void push(int num) { stack[sz++] = num; }   // 先写空位，再 ++
int pop()          { return stack[--sz]; }  // 先 -- 到栈顶，再读
int peek()         { return stack[sz - 1]; }
```

`push` 用后置 ++，`pop` 用前置 --，这对写法建议背下来：`size` 永远是数量，不是栈顶下标。

**边界与易错**：

- `push` 写成 `stack[++size]` 会跳过 `stack[0]`，满栈时还越界；`pop` 写成 `stack[size--]` 会返回空位上的垃圾值。
- 满栈 push、空栈 pop 越界，由调用方保证不越界。
- **字段与方法同名**：Java 里 `int size` 字段和 `int size()` 方法可以共存，C++ 同一作用域不行（`'int Stack2::size' redeclared as different kind of symbol`）。本集保留方法名 `size()`，字段改名 `sz`——这是全班唯一一处「为了能编译而改名」，读代码时要对上。
- 空间复用只在「弹过」之后成立；从没弹过的满栈再 push 一定越界，这跟 Queue2 的教训是两回事。

**自测**：tests 5000 轮随机 + n = 10^6 压满再弹空 + 「压满→弹光」连做 3 轮验证空间复用（本次已运行）。

**复杂度**：严格 `O(1)`；空间 `O(n)`。

## 五、MyCircularQueue：设计循环队列（LeetCode 622）

**关键观察**：环形数组里 `l == r` 既可能是空（刚初始化或刚弹空），也可能是满（`r` 转了整圈追上 `l`），这就是**二义性**。作者用额外的 `size` 消掉它：`size == 0` 为空、`size == limit` 为满。另一种常见写法是牺牲一个格子判断空满，本集不用，因为带 `size` 的写法在「随时取个数」时更顺手。

**状态与不变量**：底层 `queue[0..limit-1]` 环形使用；`l` 指向队首、`r` 指向队尾的**下一个空位**、`size` 是当前元素个数；`0 ≤ size ≤ limit`；`size > 0` 时队首是 `queue[l]`，队尾是 `queue[(r - 1 + limit) % limit]`。

**关键一步**：两个下标都手动绕回，`Rear` 还要单独处理 `r == 0`：

```cpp
r = r == limit - 1 ? 0 : (r + 1);            // enQueue 后，r 后移
l = l == limit - 1 ? 0 : (l + 1);            // deQueue 后，l 后移
// Rear：
int last = r == 0 ? (limit - 1) : (r - 1);   // 队尾下标
```

用三元式而不是 `% limit`：取模是除法指令，比较更便宜；原作者在这一课的循环队列里统一这么写。注意 `limit` 是构造参数 `k` 存下来的值，整个类没变过。

**边界与易错**：

- **只靠 `l`、`r` 判空满** → 二义性，必须有 `size`（或牺牲一格）。
- **`Rear` 忘记 `r == 0` 绕回** → 读 `queue[-1]`，典型越界。
- **`enQueue` / `deQueue` 先判满/空再动指针**：顺序反了，`size` 和下标就不同步了；`enQueue` 满时直接返回 false，不写不移动。
- **`k = 0` 退化**：`size == limit == 0` 恒「满」，`enQueue` 直接 false，`Front` / `Rear` 返回 -1。但 LeetCode 622 的合法输入是 `1 ≤ k`（本次抓取页面未显示 k 的上下界，见文末待核实），`k = 0` 只是 tests 额外覆盖的退化，别当成题面要求。
- **`r` 是「下一个空位」不是队尾**——这是 `Rear` 必须减一的根源，也是 `isFull` 要写 `size == limit` 而不是 `l == r` 的原因。
- 循环队列的空间可以无限复用（只要同时元素 ≤ k），这是它和 Queue2 的本质区别。

**自测**：

- 本地 main 跑题面示例操作序列，本次实跑输出：`enQueue(1)=1` 起、`enQueue(4)=0`（满时拒绝）、`Rear=3`、`isFull=1`、`deQueue=1`、`enQueue(4)=1`、`Rear=4`、`Front=2`（`bool` 用 `cout` 打印显示为 1/0，不是 true/false）。
- `tests.cpp` 本次实跑 `all pass  (checks = 10407230)`：`k = 0..8` 每个 300 轮随机对 deque 参考实现；`k = 1` 反复入出 100 轮；`k = 1000` 20 万次随机 + 10 万轮「出队一个再入队一个」始终保持 `isFull`。

**复杂度**：构造 `O(k)`，其余每操作 `O(1)`；空间 `O(k)`。

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `LinkedList` → `std::queue` | Java 队列用 `LinkedList`；C++ 用 `std::queue`（底层 `deque`），`offer/poll/peek` 对应 `push` / `front+pop` / `front` |
| `Stack` → `std::stack` | Java `Stack` 底层动态数组；C++ `std::stack` 底层 `deque`，`pop` 不返回值 |
| `int[]` → `vector<int>` | 构造时一次开 n 个并置 0，保持「定长 + 下标」写法，不用 `push_back` |
| 字段与方法同名 | `Stack2.size` → `sz`，方法 `size()` 保留 |
| 空容器 | Java 返回 null / 抛异常；C++ `front()` / `top()` 是未定义行为，必须先 `isEmpty` |
| 嵌套类 | 五个结构都嵌套在 `struct QueueStackAndCircularQueue` 里，测试里用 `QS::Queue2` 这种路径 |
| 提交 622 | LeetCode C++ 模板的类名本来就是 `MyCircularQueue`，单拎出来即可，不用改 `Solution` |
| demo main | 原 java 无 main；cpp 补的演示 main 用 `#ifndef NO_MAIN` 包住，tests 里 `#define NO_MAIN` |

数据范围：LeetCode 622 已核对题面——所有值 `0~1000`、操作数 `1~1000`、禁止用内置队列库。`k` 的上下界本次抓取页面没有显示，旧稿按 `k ≤ 1000` 压测，**待核实**。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++.exe (GCC) 16.2.0`（`..\toolchain\w64devkit\bin\g++.exe`），`QueueStackAndCircularQueue.cpp`、`tests.cpp` 均 `-std=c++17 -O2 -Wall`，exit 0、0 warning。
- demo main 本次实跑原样输出：
  - `Queue2 head=1 tail=3 size=3 poll=1 head=2 size=2`
  - `Stack2 peek=3 size=3 pop=3 peek=2 size=2`
  - `enQueue(1)=1` … `enQueue(4)=0`，`Rear=3`
  - `isFull=1`，`deQueue=1`
  - `enQueue(4)=1`，`Rear=4`
  - `Front=2`
- `tests.cpp` 本次实跑 → `all pass  (checks = 10407230)`。
- 说明：tests 里的 `k = 0` 是题面之外的退化覆盖；Queue2 的「按加入总次数开数组」用 n = 10^6 的边界用例单独验证。
- 待核实：LeetCode 622 的 `k` 范围（抓取到的题面只给了值域和操作数，未显示 k 上限）。

</details>
