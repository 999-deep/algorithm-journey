# 013【入门】队列和栈-链表、数组实现

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

本集是「手写容器」的第一课：同一个队列、同一个栈，先用语言自带的容器实现一遍（Java 的 `LinkedList` / `Stack`），再用**定长数组 + 下标**实现一遍，最后收在 LeetCode 622「设计循环队列」上。核心不是学新算法，而是把两个结构的**不变式**刻进手里：

- 队列：`[l, r)` 左闭右开，`l` 管出、`r` 管进；数组版要求「加入总次数 ≤ n」，因为两个指针只增不减、空间不复用。
- 栈：`size` 就是「栈顶的下一个空位」，`push` 是 `stack[size++] = x`，`pop` 是 `stack[--size]`；数组版只要求「同时在栈里的元素个数 ≤ n」，弹出后空间立刻可复用。
- 循环队列：多一个 `size` 计数，才能在环形数组上区分「空」和「满」；`r`、`l` 越界时手动跳回 0。

原 java 是**一个文件五个内部类**，本集也只有一个 cpp；文件里没有 `main`（原 java 也没有），C++ 版补了一个仅用于本地演示的 `main`，用 `#ifndef NO_MAIN` 包住。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| Queue1：语言自带容器实现队列 | 课堂演示代码（无题号） | [QueueStackAndCircularQueue.cpp](../cpp/class013/QueueStackAndCircularQueue.cpp) | 无输入，被 tests.cpp include |
| Queue2：定长数组实现队列 | 课堂演示代码（无题号） | [QueueStackAndCircularQueue.cpp](../cpp/class013/QueueStackAndCircularQueue.cpp) | 无输入，被 tests.cpp include |
| Stack1：语言自带容器实现栈 | 课堂演示代码（无题号） | [QueueStackAndCircularQueue.cpp](../cpp/class013/QueueStackAndCircularQueue.cpp) | 无输入，被 tests.cpp include |
| Stack2：定长数组实现栈 | 课堂演示代码（无题号） | [QueueStackAndCircularQueue.cpp](../cpp/class013/QueueStackAndCircularQueue.cpp) | 无输入，被 tests.cpp include |
| MyCircularQueue：设计循环队列 | LeetCode 622 | [QueueStackAndCircularQueue.cpp](../cpp/class013/QueueStackAndCircularQueue.cpp) | 无输入；本地 `main` 跑 LeetCode 示例 1 的演示序列 |
| 本集对拍/边界测试 | — | [tests.cpp](../cpp/class013/tests.cpp) | 无输入，输出 `all pass` |

## 一、Queue1：直接用语言自带的实现

### 题目描述

用 Java 的 `LinkedList` 当作队列，实现 `isEmpty / offer / poll / peek / size` 五个方法。

### 思路推导（保留原作者顺序）

原作者的第一句话就点破了本质：

> 直接用 java 内部的实现，其实内部就是双向链表，常数操作慢。

`LinkedList` 是双向链表，`offer` 挂到尾巴、`poll` 摘掉头部，两者都是 `O(1)`，但每个节点都要单独 `new` 一个对象，指针跳来跳去，**常数时间并不好**。原作者还补了一句关键解释：「单向链表就足够了」——队列只需要「尾进头出」，不需要双向回退，所以即便手写链表，也只用单链表 + 尾指针。

五个方法各自对应一个语义：

1. `isEmpty()`：调用任何方法之前先判断队列里有没有东西，这是原作者反复强调的**使用纪律**。
2. `offer(num)`：加到尾巴。
3. `poll()`：从头拿，拿走。
4. `peek()`：返回队头但**不弹出**。
5. `size()`：目前队列里有几个数。

### 状态定义

- 队列本身（`LinkedList`）是唯一状态，`l`、`r` 这类下标全部由容器内部维护，外面看不见。

### 转移

```
offer(x)  ->  尾巴追加 x
poll()    ->  取头部并删除
peek()    ->  取头部不删除
```

### 复杂度

单次操作均摊 `O(1)`；空间 `O(队列内元素个数)`，每个元素一个链表节点（对象头开销大）。

### 易错点

- 空队列上 `poll` / `peek`：Java 里 `poll()` 返回 `null`，赋给 `int` 会拆箱 NPE；`peek()` 也是 `null`。所以原作者的纪律是「先 `isEmpty` 再调用」，C++ 侧照抄这条纪律（`std::queue::front()` 在空队列上是未定义行为，比 NPE 更危险）。

## 二、Queue2：定长数组实现队列（刷题主力写法）

### 题目描述

给定「加入操作的总次数上限 `n`」，用一个长度 `n` 的数组实现队列的 `isEmpty / offer / poll / head / tail / size`。

### 思路推导（保留原作者顺序）

原作者的定位很清楚：

> 实际刷题时更常见的写法，常数时间好。如果可以确定加入操作的总次数不超过 n，那么可以用。一般笔试、面试都会有一个明确数据量，所以这是最常用的方式。

三个字段：`queue`（数组）、`l`（头指针）、`r`（尾指针，指向**下一个空位**）。原作者在 `poll` 方法旁边留了三行注释，这是整个结构的关键：

```java
// ?
// l...r-1 r
// [l..r)
```

意思是：队列里的有效元素恰好是下标区间 `[l, r)`——**左闭右开**。于是所有方法都能一眼写出来：

1. `isEmpty()`：`l == r`，区间为空。
2. `offer(num)`：`queue[r++] = num`，写到 `r` 这个空位，然后 `r` 后移。
3. `poll()`：`return queue[l++]`，读 `l` 这个队头，然后 `l` 后移。
4. `head()`：`queue[l]`，队头不弹。
5. `tail()`：`queue[r - 1]`，队尾不弹（`r` 是空位，所以减一）。
6. `size()`：`r - l`，区间长度。

**为什么要求「加入总次数 ≤ n」而不是「同时在队列里的个数 ≤ n」？** 因为 `l`、`r` 都只增不减，数组空间不复用。`n` 次 `offer` 之后 `r == n`，数组刚好用满；如果再 `offer` 就越界了。这一点和后面的 Stack2 正好形成对照——这也是原作者把它写在注释里强调「加入操作的总次数上限是多少，一定要明确」的原因。

### 状态定义

- `queue[0..n-1]`：定长数组。
- `l`：队头下标（含）。
- `r`：队尾**下一个空位**下标（不含）。
- 不变式：有效元素 = `queue[l..r-1]`，且 `0 ≤ l ≤ r ≤ n`。

### 转移

```
offer(x)  ->  queue[r++] = x
poll()    ->  return queue[l++]
head()    ->  queue[l]
tail()    ->  queue[r-1]
size()    ->  r - l
```

### 复杂度

每个操作 `O(1)` 时间；空间 `O(n)`，且是**一次性开好、连续内存**，缓存友好，常数远小于链表。

### 易错点

- **数组长度按「加入总次数」开**，不能按「同时存在的个数」开。本集 tests.cpp 最初就踩了这个坑：拿 `n = 1000` 的数组跑 100 万次 `offer`，`r` 直接写穿堆，进程以 `0xC0000374`（heap corruption）退出。改成「总 `offer` 次数 = `n`」后通过。
- `tail()` 是 `queue[r-1]`，不要写成 `queue[r]`（那是空位）。
- `poll` / `head` / `tail` 前必须 `isEmpty` 判断，否则读到脏数据（C++ 里是未定义行为）。
- `l`、`r` 用 `int` 就够：`n` 是数据量，不会超过 `int`。

## 三、Stack1：直接用语言自带的实现

### 题目描述

用 Java 的 `Stack` 实现 `isEmpty / push / pop / peek / size`。

### 思路推导（保留原作者顺序）

> 直接用 java 内部的实现，其实就是动态数组，不过常数时间并不好。

Java 的 `Stack` 继承自 `Vector`，底层是**动态数组**，扩容时要整体拷贝；而且 `Vector` 的每个方法都加 `synchronized`，单线程刷题时这层锁纯属白给。所以原作者对它的评价是「常数时间不好」，后面马上给出数组版 Stack2 作为替代。

五个方法：

1. `isEmpty()`：先判空。
2. `push(num)`：压栈顶。
3. `pop()`：弹出栈顶并返回。
4. `peek()`：看栈顶不弹。
5. `size()`：元素个数。

### 状态定义

- 栈内元素序列由容器维护，后进先出（LIFO）。

### 转移

```
push(x)  ->  放到栈顶
pop()    ->  取栈顶并删除
peek()   ->  取栈顶不删除
```

### 复杂度

`push` / `pop` / `peek` 均摊 `O(1)`，但扩容那一次是 `O(n)` 拷贝；`size()` `O(1)`。

### 易错点

- 空栈 `pop` / `peek`：Java 抛 `EmptyStackException`；C++ 的 `std::stack::top()` 在空栈上是未定义行为。仍然是「先判空」。

## 四、Stack2：定长数组实现栈（刷题主力写法）

### 题目描述

给定「同时在栈里的元素个数上限 `n`」，用长度 `n` 的数组实现栈。

### 思路推导（保留原作者顺序）

原作者特意把它和 Queue2 的适用条件做了对比：

> 实际刷题时更常见的写法，常数时间好。如果可以保证同时在栈里的元素个数不会超过 n，那么可以用。也就是发生弹出操作之后，空间可以复用。

注意这句「**发生弹出操作之后，空间可以复用**」——这是栈和上面那个数组队列最本质的区别。栈只在一端进出，所以数组前 `size` 个位置永远是从底到顶的连续一段，弹出就是把 `size` 减一，下次 `push` 立刻覆盖同一个位置，**不会像 Queue2 那样把空间耗光**。

三个操作就是三个下标动作：

1. `isEmpty()`：`size == 0`。
2. `push(num)`：`stack[size++] = num`，先写到「栈顶的下一个空位」，再把 `size` 加一。
3. `pop()`：`return stack[--size]`，先减一到真正的栈顶，再读。
4. `peek()`：`stack[size - 1]`，只读。
5. `size()`：直接返回 `size`。

`push` 用后置 `++`、`pop` 用前置 `--`，这个对称写法建议背下来：**`size` 永远指向「栈顶的下一个空位」**，也就是「当前元素个数」。

### 状态定义

- `stack[0..n-1]`：定长数组。
- `size`：当前元素个数，同时是栈顶的下一个空位下标。
- 不变式：有效元素 = `stack[0..size-1]`，栈顶 = `stack[size-1]`，且 `0 ≤ size ≤ n`。

### 转移

```
push(x)  ->  stack[size++] = x
pop()    ->  return stack[--size]
peek()   ->  stack[size-1]
size()   ->  size
```

### 复杂度

每个操作严格 `O(1)` 时间；空间 `O(n)`。

### 易错点

- `push` 写成 `stack[++size]` 会跳过 `stack[0]`（而且满栈时越界）；`pop` 写成 `stack[size--]` 会返回空位。记住「`size` 是数量，不是栈顶下标」。
- 满栈 `push`、空栈 `pop` 都会越界，调用方要保证不超过 `n` / 不为空。
- **C++ 特有的坑**：原 java 里字段 `size` 和方法 `size()` 同名是合法的，C++ 不允许同一作用域里数据成员和成员函数同名（`'int Stack2::size' redeclared as different kind of symbol`）。本集保留公开方法名 `size()`，把内部字段改名为 `sz`，并在 cpp 文件头和这里都标注了。

## 五、MyCircularQueue：设计循环队列（LeetCode 622）

### 题目描述

设计你的循环队列实现。循环队列是一种线性数据结构，其操作表现基于 FIFO 原则并且队尾被连接在队首之后以形成一个循环。它也被称为「环形缓冲器」。

实现 `MyCircularQueue` 类：

- `MyCircularQueue(k)`：构造器，设置队列长度为 `k`。
- `Front()`：从队首获取元素。如果队列为空，返回 `-1`。
- `Rear()`：获取队尾元素。如果队列为空，返回 `-1`。
- `enQueue(value)`：向循环队列插入一个元素。如果成功插入则返回真。
- `deQueue()`：从循环队列中删除一个元素。如果成功删除则返回真。
- `isEmpty()`：检查循环队列是否为空。
- `isFull()`：检查循环队列是否已满。

测试链接：<https://leetcode.cn/problems/design-circular-queue/>

### 思路推导（保留原作者顺序）

原作者的顺序是「先解决满/空怎么区分，再解决下标怎么绕回」：

1. **为什么不能只用 `l`、`r` 判断空满？** 环形数组里 `l == r` 既可能是空，也可能是满（转了整圈又追上），二义性。原作者的办法是**额外维护 `size`**：`size == 0` 为空、`size == limit` 为满，一个字都不含糊。另一种常见写法是「牺牲一个位置」，本集不用。
2. **`enQueue`**：先 `isFull()`，满了直接 `false`（原注释：「如果队列满了，什么也不做，返回 false」）；没满就写 `queue[r] = value`，然后 `r` 后移一位，到边界跳回 0：
   ```java
   // r++, 结束了，跳回0
   r = r == limit - 1 ? 0 : (r + 1);
   ```
   最后 `size++`。
3. **`deQueue`**：先 `isEmpty()`，空则 `false`；否则 `l` 用同样的方式绕回 0，`size--`。
4. **`Front`**：空返回 `-1`，否则 `queue[l]`。
5. **`Rear`**：空返回 `-1`；否则 `r` 指向「下一个空位」，队尾在 `r - 1`，但 `r == 0` 时 `r - 1` 会跑到 `-1`，要绕回 `limit - 1`：
   ```java
   int last = r == 0 ? (limit - 1) : (r - 1);
   ```
6. **`isEmpty` / `isFull`**：`size == 0` / `size == limit`。

这里的三元式 `x == limit - 1 ? 0 : x + 1` 也可以写成 `x = (x + 1) % limit`，但取模是除法指令，比一次比较慢，刷题时原作者统一用三元式。

### 状态定义

- `queue[0..limit-1]`：环形数组，逻辑上首尾相接。
- `l`：队首下标。
- `r`：队尾的**下一个空位**下标。
- `size`：当前元素个数。
- `limit`：容量 `k`。
- 不变式：`size == 0` 时 `l == r`；`size > 0` 时队首 = `queue[l]`、队尾 = `queue[(r-1+limit) % limit]`；`0 ≤ size ≤ limit`。

### 转移

```
enQueue(v):  isFull  -> false
             否则     -> queue[r] = v; r = (r == limit-1 ? 0 : r+1); size++; true
deQueue():   isEmpty -> false
             否则     -> l = (l == limit-1 ? 0 : l+1); size--; true
Front():     isEmpty -> -1, 否则 queue[l]
Rear():      isEmpty -> -1, 否则 queue[r == 0 ? limit-1 : r-1]
```

### 复杂度

- 构造 `O(k)`（开数组），其余每个操作严格 `O(1)` 时间、`O(1)` 额外空间，总空间 `O(k)`。
- 相比 Queue2 的「一次性数组」，循环队列**空间可以无限复用**：只要 `size ≤ k`，操作次数不限。

### 易错点

- 只用 `l`、`r` 判空满 → 二义性。必须加 `size`（或牺牲一个格子）。
- `Rear` 忘记 `r == 0` 时绕回 `limit - 1`，返回 `queue[-1]`。
- `enQueue` / `deQueue` 里先判空满再动指针，顺序反了会把 `size` 弄脏。
- `k = 0` 的退化情形：`size == limit == 0`，永远「满」，`enQueue` 直接 `false`，`Front/Rear` 返回 `-1`。本集 tests.cpp 专门跑了 `k = 0`。
- 别把 `r` 理解成「队尾下标」——它是**下一个空位**，这是 `Rear` 要减一的根源。

## C++ 移植要点

1. **嵌套结构**：原 java 的 `Queue1/Queue2/Stack1/Stack2/MyCircularQueue` 都是 `QueueStackAndCircularQueue` 的内部类，C++ 版原样做成外层 `struct QueueStackAndCircularQueue` 的**嵌套 struct**，名字一个不改，测试里用 `QS::Queue2` 这样访问。
2. **容器替换**：`LinkedList` 队列 → `std::queue<int>`（底层 `deque`）；`Stack` → `std::stack<int>`；`int[]` → `vector<int>`。语义一致的，方法名（`isEmpty / offer / poll / peek / size / head / tail / push / pop / enQueue / deQueue / Front / Rear / isFull`）全部保留。
3. **字段与方法同名**：`Stack2` 的字段 `size` 与 `size()` 冲突，C++ 编译不过。保留方法名，字段改 `sz`，cpp 文件头和本节都已标注「原版有 X 问题，这里改成 Y」。这是本集唯一一处改名。
4. **空容器是 UB，不是异常**：Java 空 `poll` 返回 `null`、空 `Stack.pop` 抛异常；C++ 的 `front()/top()` 在空容器上是未定义行为，没有兜底。所以「调用前先 `isEmpty`」这条纪律在 C++ 里更重要。
5. **`int[]` 的容量语义**：Java `new int[n]` 与 `vector<int>(n)` 都是「开 n 个、初始化为 0」，一一对应；不需要 `resize` 或 `push_back`，这是保持「定长 + 下标」写法的前提。
6. **LeetCode 622 的提交形态**：LeetCode 的 C++ 模板类名本来就叫 `MyCircularQueue`，所以把嵌套类单独拎出来即可，**不用改名 `Solution`**（这点和 class006 的 `findPeakElement` 不同）。
7. **`#ifndef NO_MAIN`**：原 java 没有 `main`，C++ 版补的演示 `main`（跑一遍 Queue2/Stack2/循环队列的示例序列）用 `#ifndef NO_MAIN` 包住，`tests.cpp` 里 `#define NO_MAIN` 后 include。

## 正确性验证

`tests.cpp` 用 `#define NO_MAIN` 后 include 本集唯一的 cpp，实际跑了以下检查（`-Wall` 零警告，运行输出 `all pass  (checks = 10407230)`）：

1. **Queue2 随机对拍**：5000 轮，每轮 `n ∈ [1,40]` 的数组、最多 60 次随机操作（`offer` 不超过总上限 `n`，偶尔 `poll`），每一步都和 `std::deque` 比对 `poll / head / tail / isEmpty / size`。
2. **Queue1 随机对拍**：5000 轮，同样和 `std::deque` 比对 `poll / peek / isEmpty / size`。
3. **Stack1 + Stack2 随机对拍**：5000 轮，两套栈同时和 `vector` 比对 `pop / peek / isEmpty / size`，压栈前判容量上限 `n`，顺带验证两个实现的答案完全一致。
4. **循环队列小容量穷举式随机**：`k = 0..8`（含退化的 0），每个 `k` 跑 300 轮、每轮最多 80 次随机操作，六个方法全部和 deque 参考实现比对——重点覆盖「满了再入」「空了再出」「空时 `Front/Rear == -1`」和 `r` 绕回 0。
5. **LeetCode 示例序列**：完整跑示例 1（`enQueue 1,2,3,4` → `Rear=3` → `isFull` → `deQueue` → `enQueue 4` → `Rear=4` → `Front=2`），并用 `k = 1` 反复入队/出队 100 轮验证指针绕环。
6. **最大数据边界**：
   - Queue2，`n = 10^6`：塞满后全部弹出，逐元素校验 FIFO 顺序、`head/tail/size`；再做「边进边出」100 万次（总 `offer` 数正好等于数组容量），校验每一步的 `size = i+1-expect` 与 `head/tail`。
   - Stack2，`n = 10^6`：压满、弹空，逐元素校验 LIFO；再「压满 → 弹光」重复 3 轮，验证弹出后的空间复用。
   - MyCircularQueue，`k = 1000`：20 万次随机操作与参考实现比对；另做 10 万轮「出队一个 + 入队一个」，断言 `Front`/`Rear` 始终精确、`isFull` 恒真——这是对环形下标绕回最强的压力测试。

## 本集小结

- **队列 = 两个指针 `[l, r)`**：`l` 管出、`r` 管进，`size = r - l`。数组版的前提是「**加入总次数** ≤ n」，因为指针只增不减；这跟「同时元素个数」是两回事，弄混就是越界写堆。
- **栈 = 一个 `size` 计数**：`push` 是 `stack[size++] = x`，`pop` 是 `stack[--size]`。前提只是「同时元素个数 ≤ n」，弹出即复用空间，所以栈的数组版比队列的数组版更「耐用」。
- **循环队列 = 队列 + 取模绕回 + `size` 计数**：`size` 用来消除 `l == r` 的空满二义性；`r/l` 到 `limit-1` 后手动跳回 0；`Rear` 要处理 `r == 0` 的绕回。
- 语言自带容器（`LinkedList` / `Stack`）常数差：链表节点分散、`Stack` 有扩容拷贝和同步开销；**刷题时优先定长数组 + 下标**，笔试面试给的数据量就是为这个准备的。
- C++ 侧的唯一改名是 `Stack2.size` 字段 → `sz`（字段与方法不能同名）；空容器上 `front()/top()` 是 UB，所以「先判空」这条纪律必须保留。