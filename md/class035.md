# 035【必备】数据结构设计高频题

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

> 这一集是「设计题」专场：七道题，七种「用两个结构互相打配合」的套路，算法本身都不难，难在**想清楚每个结构负责什么、什么时候同步**。
>
> ① setAll 哈希表：给每个 key 打时间戳，跟 `setAll` 的时间比大小；
> ② LRU：哈希表负责 O(1) 找节点，双向链表负责 O(1) 摘挂，链表尾 = 最近使用；
> ③ O(1) 随机集合：数组存值 + 哈希表存下标，删除时拿最后一个元素填洞；
> ④ 允许重复的随机集合：值 → **下标集合**，删的时候要同时维护两边的下标；
> ⑤ 数据流中位数：大根堆存小半、小根堆存大半，只允许两者相差 1；
> ⑥ 最大频率栈：按「出现次数」分层，每层是一个栈，`topTimes` 指向最高层；
> ⑦ 全 O(1)：按次数把 key 串成双向链表，每个节点是一「桶」，桶里放同次数的所有 key。
>
> 七道题有个共同点：**没有任何一道需要复杂算法，全部是「结构选对 + 边界写对」**。原作者在这一集反复强调的就是这句话——设计题考的是工程感，不是推导。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| setAll 功能的哈希表 | 牛客 [7c4559f138e74ceb9ba57d76fd169967](https://www.nowcoder.com/practice/7c4559f138e74ceb9ba57d76fd169967) | [Code01_SetAllHashMap.cpp](../cpp/class035/Code01_SetAllHashMap.cpp) | **ACM 模式**：多组数据读到 EOF。每组先读 `n`，随后 `n` 行操作：`1 k v` 插入/覆盖、`2 k` 查询（不存在输出 `-1`）、`3 v` 全体置为 `v` |
| LRU 缓存 | LeetCode [146](https://leetcode.cn/problems/lru-cache/) | [Code02_LRU.cpp](../cpp/class035/Code02_LRU.cpp) | 结构题 `LRUCache(capacity)` + `get(key)` / `put(key,value)`；本地 main 跑官方示例 |
| O(1) 插入删除随机元素 | LeetCode [380](https://leetcode.cn/problems/insert-delete-getrandom-o1/) | [Code03_InsertDeleteRandom.cpp](../cpp/class035/Code03_InsertDeleteRandom.cpp) | 结构题 `insert` / `remove` / `getRandom`；本地 main 打印 `true/false` 与随机值 |
| 允许重复的 O(1) 随机集合 | LeetCode [381](https://leetcode.cn/problems/insert-delete-getrandom-o1-duplicates-allowed/) | [Code04_InsertDeleteRandomDuplicatesAllowed.cpp](../cpp/class035/Code04_InsertDeleteRandomDuplicatesAllowed.cpp) | 结构题，同上，但允许重复值 |
| 数据流的中位数 | LeetCode [295](https://leetcode.cn/problems/find-median-from-data-stream/) | [Code05_MedianFinder.cpp](../cpp/class035/Code05_MedianFinder.cpp) | 结构题 `addNum(x)` / `findMedian()`；本地 main 输出 `1.5`、`2` |
| 最大频率栈 | LeetCode [895](https://leetcode.cn/problems/maximum-frequency-stack/) | [Code06_MaximumFrequencyStack.cpp](../cpp/class035/Code06_MaximumFrequencyStack.cpp) | 结构题 `push(val)` / `pop()`；本地 main 跑官方示例 `5 7 5 4` |
| 全 O(1) 的数据结构 | LeetCode [432](https://leetcode.cn/problems/all-oone-data-structure/) | [Code07_AllO1.cpp](../cpp/class035/Code07_AllO1.cpp) | 结构题 `inc` / `dec` / `getMaxKey` / `getMinKey`；本地 main 打印空串与 `c b b b` |
| 对拍 / 边界测试 | — | [tests.cpp](../cpp/class035/tests.cpp) | 无输入，运行输出 `all pass` |

除第 1 题是 ACM 模式外，其余六题都是 **LeetCode 模式（结构题）**。原 Java 里这些结构是 `CodeXX` 的**内部类**，C++ 里照搬成嵌套 `struct`（`Code02_LRU::LRUCache` 这种），文件名和顶层类名保持原样；**提交 LeetCode 时把内层结构提到顶层，类名保留题面要求的那个**（`LRUCache`/`RandomizedSet`/`MedianFinder` 等）。注意结构题是按类名 + 方法签名判题的，**不能**改成 `Solution`；仓库里「改成 Solution」的约定只适用于普通函数题。每个文件里的 `main` 只是本地自测，被 `#ifndef NO_MAIN` 包住。

---

## 1. setAll 功能的哈希表（牛客）

### 题目描述

维护一个整数哈希表，支持三种操作：

- `put(k, v)`：把 key `k` 的值设为 `v`（不存在就插入）；
- `get(k)`：返回 `k` 的值，**不存在返回 `-1`**；
- `setAll(v)`：把**当前已经存在**的所有 key 的值统一改成 `v`，之后再 `put` 进来的 key 不受影响。

要求每次操作 O(1)。多组数据，读到文件末尾。

### 思路推导（保留原作者推导顺序）

**第一步：暴力为什么不行。**

`setAll` 最直觉的做法是遍历整张表把每个 value 改掉，单次 O(n)。而题目里 `setAll` 可以穿插在任意位置出现，n 次操作就是 O(n²)。所以必须让 `setAll` 变成「只改一个变量」。

**第二步：只记「最近一次 setAll 的值 + 时间」。**

作者用两个全局变量 `setAllValue`、`setAllTime` 表示「最近一次整体赋值赋了什么值、发生在第几刻」，再用一个只增不减的计数器 `cnt` 当逻辑时钟。于是 `setAll(v)` 就是两行赋值：

```cpp
static void setAll(int v) {
    setAllValue = v;
    setAllTime = cnt++;
}
```

**第三步：每个 key 自己记「最后一次被单独赋值的时间」。**

原版是 `HashMap<Integer, int[]>`，`int[0]` 存值、`int[1]` 存该 key 最后一次 `put` 的时间戳。查询时两者一比：

- key 的时间戳 **大于** `setAllTime` → 说明它在 `setAll` 之后被单独改过，返回自己的值；
- 否则 → 它最后一次改动就来自那次 `setAll`，返回 `setAllValue`。

```cpp
if (it->second[1] > setAllTime) {
    return it->second[0];
} else {
    return setAllValue;
}
```

**第四步：为什么「不存在返回 -1」不会和 setAll 打架。**

`setAll` 不往表里插 key，所以 `map.find(k) == map.end()` 时直接 `-1`，永远走不到时间戳比较。这也是题目语义的关键：`setAll` 只影响「已经存在」的 key。

### 状态定义

| 名字 | 含义 |
| --- | --- |
| `map[k] = {val, t}` | key `k` 当前的值，以及它最后一次被单独 `put` 的时钟 |
| `setAllValue` | 最近一次 `setAll` 的值 |
| `setAllTime` | 最近一次 `setAll` 的时钟，初值 `-1` |
| `cnt` | 全局单调时钟，每次 `put`/`setAll` 后自增 |

`setAllTime` 初值必须是 `-1`：这样任何 key 的时间戳（≥ 0）都严格大于它，不会把「从没 setAll 过」误判成「被 setAll 覆盖」。

### 操作与转移

- `put(k,v)`：`map[k] = {v, cnt++}`；key 已存在就覆盖。
- `setAll(v)`：`setAllValue = v; setAllTime = cnt++;`
- `get(k)`：不存在 → `-1`；存在 → `map[k].t > setAllTime ? map[k].val : setAllValue`。

每次操作 O(1)，空间 O(不同 key 数)。

### 易错点

1. **`setAllTime` 初值写成 0**：所有 key 的时间戳从 0 开始，`0 > 0` 为假，第一次 `put` 后立刻 `get` 就会错拿 `setAllValue`（0）。原版就是 `-1`。
2. **`setAll` 后新 put 的 key**：新 key 的时间戳更大，所以取自己的值——这正好是题目要的「不受影响」。
3. **多组数据要清干净**：`map.clear()`、`setAllValue = 0`、`setAllTime = -1`、`cnt = 0` 四件套，少一个都会串组。
4. 原题数据范围未在原 Java 注释里给出（本仓库没抓牛客题面），所以实现按「每操作 O(1)」写并配了 fread 快读 + 批量输出，不依赖具体上限。

---

## 2. LRU 缓存（LeetCode 146）

### 题目描述

设计 `LRUCache(capacity)`：`get(key)` 命中返回 value 并把它标成「最近使用」，未命中返回 `-1`；`put(key,value)` 插入或更新，容量满时淘汰**最久未使用**的 key。两个操作都要 O(1)。

### 思路推导（保留原作者推导顺序）

**第一步：拆成两个需求。**

- 「O(1) 找到 key 对应的节点」→ 哈希表 `key -> 节点`；
- 「O(1) 把某个节点摘下来、再挂到最新位置」→ **双向**链表（单链表摘不掉前驱）。

所以标准答案是「哈希表 + 双向链表」，哈希表管索引，链表管顺序。

**第二步：谁在头、谁在尾。**

作者的约定是：**链表头 = 最久未使用，链表尾 = 最近使用**。`get` 命中就 `moveNodeToTail`；`put` 命中就改值 + `moveNodeToTail`；`put` 未命中且满了，就 `removeHead()`，再在尾部加新节点。

**第三步：三个链表操作手写清楚。**

- `addNode`：空链表时头尾都指向它；否则 `tail.next = newNode; newNode.last = tail; tail = newNode;`
- `moveNodeToTail`：已经在尾部直接返回；是头节点就换头；否则 `node.last.next = node.next; node.next.last = node.last;`；最后挂到尾部。
- `removeHead`：只有一个节点时头尾同时置空；否则换头并断开 `ans.next`。

```cpp
if (head == node) {
    head = node->next;
    head->last = nullptr;
} else {
    node->last->next = node->next;
    node->next->last = node->last;
}
```

**第四步：淘汰时 key 从哪来。**

节点里必须**同时存 key 和 value**。因为 `removeHead()` 只拿得到节点，要把它的 key 从哈希表里删掉，就得靠节点自带的 `key` 字段——这也是为什么 `DoubleNode` 有 `key` 这个看起来「多余」的成员。

### 状态定义

| 名字 | 含义 |
| --- | --- |
| `keyNodeMap` | key → 双向链表节点指针 |
| `nodeList.head` | 最久未使用的节点 |
| `nodeList.tail` | 最近使用的节点 |
| `capacity` | 容量，构造后不变 |

### 操作与转移

- `get(key)`：查不到 → `-1`；查到 → 节点移到尾部，返回 `val`。
- `put(key,value)`：已存在 → 改值 + 移到尾部；不存在 → 若 `size == capacity` 先摘头并 `erase` 其 key，再新建节点挂尾、写哈希表。

单次 O(1)，空间 O(capacity)。

### 易错点

1. **`moveNodeToTail` 里先判断「是不是 tail」**，否则 `node.next` 为空会解引用空指针。
2. **`removeHead` 之后 `ans.next` 要置空**，不然这个节点还挂着链表指针，C++ 里释放时容易顺手把别人也删了。
3. **C++ 没有 GC**：被淘汰的节点必须 `delete`，否则每次淘汰都漏一块内存；同时结构一旦禁拷贝（`= delete`），就不会出现两个对象删同一批节点。
4. `capacity = 1` 时 `removeHead` 会把头尾同时置空，别写成只动 head。

---

## 3. O(1) 插入、删除、获取随机元素（LeetCode 380）

### 题目描述

设计 `RandomizedSet`：`insert(val)` 不存在才插入并返回 `true`；`remove(val)` 存在才删除并返回 `true`；`getRandom()` 等概率返回一个现有元素。三者平均 O(1)。

### 思路推导（保留原作者推导顺序）

**第一步：随机要求「连续存储」。**

等概率随机只能靠下标：一个紧凑数组 `arr`，`getRandom` 就是 `arr[rand() % arr.size()]`。但数组删除是 O(n)，所以还需要第二个结构——哈希表 `值 -> 下标`，让「找」变 O(1)。

**第二步：删除用「末尾填洞」。**

要删 `val`，先查表拿到它的下标 `valIndex`，再把数组**最后一个元素**搬到 `valIndex` 上，最后 `pop_back`。这样数组始终紧凑、没有空洞，删除也是 O(1)。

```cpp
int valIndex = it->second;
int endValue = arr.back();
map[endValue] = valIndex;   // 末尾元素的新下标
arr[valIndex] = endValue;
map.erase(it);
arr.pop_back();
```

**第三步：顺序不能反。**

必须**先**把 `map[endValue]` 改成 `valIndex`，**再** `erase(val)`。如果先删 `val` 再改末尾元素的下标，中间不会出错；但若 `val` 恰好就是末尾元素本身，`map[endValue] = valIndex` 相当于给它自己重写一遍，然后 `erase(val)` 再删掉——逻辑依然自洽。原作者这个顺序对两种情况都成立，不用特判。

### 状态定义

| 名字 | 含义 |
| --- | --- |
| `arr` | 所有元素，紧凑排列，下标连续 |
| `map` | 值 → 它在 `arr` 中的下标 |

不变式：`arr.size() == map.size()`，且对每个 `i` 都有 `map[arr[i]] == i`。

### 操作与转移

- `insert`：表里已有 → `false`；否则 `map[val] = arr.size()`，`push_back`，`true`。
- `remove`：表里没有 → `false`；否则末尾填洞 + `pop_back`，`true`。
- `getRandom`：`arr[rand() % size]`。

单次 O(1)（哈希表平均），空间 O(n)。

### 易错点

1. **空集合调 `getRandom`** 会除零，题面保证不会这么调，但测试里要自己防。
2. `arr.size()` 是 `size_t`，取模前转 `int`，避免有符号/无符号混用的隐蔽问题。
3. 末尾填洞时**不要忘记更新 `map`**，只改数组不改表，后面 `remove` 就会删错位置。

---

## 4. 允许重复的 O(1) 随机集合（LeetCode 381）

### 题目描述

和上一题一样，但**允许重复值**：`insert(val)` 在该值**首次出现**时返回 `true`；`remove(val)` 删掉任意一个 `val`，不存在返回 `false`；`getRandom` 按**元素个数**等概率（重复值占多个名额）。

### 思路推导（保留原作者推导顺序）

**第一步：一个值对应多个下标，所以表要存集合。**

`map` 从 `值 -> 下标` 升级成 `值 -> HashSet<下标>`。`insert` 把新下标塞进对应集合，返回「集合大小是否为 1」（即是不是首次出现）。

**第二步：删除分两种情况。**

设 `valSet` 是 `val` 的下标集合，`valAnyIndex` 是其中任意一个下标（作者取迭代器第一个），`endValue = arr.back()`：

- **`val == endValue`**：末尾就是它自己，只需要把「末尾下标」从 `valSet` 里去掉；
- **`val != endValue`**：把末尾元素搬到 `valAnyIndex` 这个洞上——`endValueSet` 加上 `valAnyIndex`、`arr[valAnyIndex] = endValue`、`endValueSet` 去掉末尾下标、`valSet` 去掉 `valAnyIndex`。

最后统一 `pop_back`，`valSet` 空了就把 key 从 `map` 里删掉。

**第三步：为什么必须用集合而不是单个下标。**

删掉一个 `val` 之后，它可能还有别的副本留在数组里。如果只记一个下标，删完就丢了其余副本的位置，后续再删就找不到洞了。集合里每个下标都精确对应数组里的一个位置，删一个删一个，天然一致。

### 状态定义

| 名字 | 含义 |
| --- | --- |
| `arr` | 所有元素（含重复），紧凑排列 |
| `map` | 值 → 该值在 `arr` 中所有下标的集合 |

不变式：`map` 中所有集合大小之和 == `arr.size()`；对每个 `i`，`map[arr[i]]` 必含 `i`；`map` 的 key 集合 == 当前出现过的不同值。

### 操作与转移

- `insert(val)`：`arr.push_back(val)`，下标 `size-1` 加入 `map[val]`，返回集合大小是否为 1。
- `remove(val)`：不存在 → `false`；否则按上面两种情况搬移，`pop_back`，集合空则 `erase`，返回 `true`。
- `getRandom()`：`arr[rand() % size]`。

单次 O(1) 平均，空间 O(n)。

### 易错点

1. **`val == endValue` 分支不能省**：如果硬走通用流程，`endValueSet` 和 `valSet` 是同一个集合，先 `add(valAnyIndex)` 再 `erase(末尾)` 会把刚加的又删掉。
2. 通用分支里，**先取 `map[endValue]` 再改数组**；`endValue` 一定存在于 `map`（它就在数组末尾）。
3. 删完要判断 `valSet.empty()` 并 `erase`，否则 `map.size()` 与「不同值个数」对不上，测试里的不变式会立刻炸。
4. 引用失效：`unordered_map` 在**不插入新 key** 时引用稳定，所以把 `valSet` 取成引用再操作是安全的；但别在中间 `map[...]` 一个不存在的 key（会插入、可能 rehash）。

---

## 5. 数据流的中位数（LeetCode 295）

### 题目描述

不断 `addNum(num)` 往数据流里加数，随时 `findMedian()` 返回中位数：奇数个取中间那个，偶数个取中间两个的平均（返回 `double`）。

### 思路推导（保留原作者推导顺序）

**第一步：中位数只关心「中间那个」，不关心整体有序。**

把所有数按大小劈成两半：**小的一半**放一个堆，**大的一半**放另一个堆。这样两个堆顶就是「中间的那一两个数」。

**第二步：小的一半用大根堆，大的一半用小根堆。**

`maxHeap` 存较小的一半，堆顶是这半边的最大值；`minHeap` 存较大的一半，堆顶是这半边的最小值。于是：

- 两边一样多 → 中位数 = `(maxHeap.top() + minHeap.top()) / 2`；
- 差一个 → 中位数 = 元素多的那边的堆顶。

**第三步：插入时只跟一个堆顶比。**

作者的做法很省：`num <= maxHeap.top()`（或 `maxHeap` 为空）就进大根堆，否则进小根堆。这样**不用比较两个堆顶**，也天然保证了「大根堆的所有元素 ≤ 小根堆的所有元素」——因为新元素只可能落在它该在的那一半。

**第四步：`balance` 把差距拉回 ≤ 1。**

每次插入后最多差 2，从多的那边弹一个给少的：

```cpp
if (std::abs((int) maxHeap.size() - (int) minHeap.size()) == 2) {
    if (maxHeap.size() > minHeap.size()) {
        minHeap.push(maxHeap.top()); maxHeap.pop();
    } else {
        maxHeap.push(minHeap.top()); minHeap.pop();
    }
}
```

### 状态定义

| 名字 | 含义 |
| --- | --- |
| `maxHeap` | 较小的一半，大根堆，堆顶是这半边的最大值 |
| `minHeap` | 较大的一半，小根堆，堆顶是这半边的最小值 |

不变式：`maxHeap` 的任意元素 ≤ `minHeap` 的任意元素；两者大小差 ≤ 1。

### 操作与转移

- `addNum(num)`：空或 `num <= maxHeap.top()` → 进 `maxHeap`；否则进 `minHeap`；然后 `balance()`。
- `findMedian()`：大小相等 → 两堆顶平均；否则返回大的那堆的堆顶。

单次 O(log n)，`findMedian` O(1)，空间 O(n)。

### 易错点

1. **比较用的是 `>=`**：`maxHeap.top() >= num` 时才进大根堆，保证相等元素偏向小半边，两个堆的划分才稳定。
2. **偶数个时两个堆顶相加**：原 Java 是 `(double)(a + b) / 2`，`int` 相加可能溢出；C++ 里先转 `double` 再加（`INT_MAX` 边界测试就是专门验这个）。
3. `findMedian` 在空结构上会 `top()` 空堆，题面保证至少加过一个数。
4. `priority_queue<int>` 默认是大根堆，小根堆要写全 `priority_queue<int, vector<int>, greater<int>>`。

---

## 6. 最大频率栈（LeetCode 895）

### 题目描述

`push(val)` 压栈；`pop()` 弹出**出现次数最多**的元素，次数相同则弹**最靠近栈顶**的那个。`pop` 只在非空时调用。

### 思路推导（保留原作者推导顺序）

**第一步：按「次数」分层。**

一个元素第 1 次出现时属于第 1 层，第 2 次出现时属于第 2 层……作者用 `cntValues: 次数 -> 该层的元素栈`。同一层里的元素按 `push` 顺序排列，所以**层内从尾部弹，天然满足「同次数弹最近压入的」**。

**第二步：`topTimes` 指向最高层。**

`push` 时算出这个值的新次数 `curTopTimes`，把它追加到第 `curTopTimes` 层，并 `topTimes = max(topTimes, curTopTimes)`。`pop` 直接取第 `topTimes` 层的栈顶。

**第三步：弹空一层就降层。**

```cpp
int ans = topTimeValues.back();
topTimeValues.pop_back();
if (topTimeValues.empty()) {
    cntValues.erase(topTimes--);
}
```

层空了说明这一层没有任何元素还有这么高的频率，最高层自然降到 `topTimes - 1`。**这里 `topTimes--` 是后置自减，先 `erase(topTimes)` 再降**，写反就会删错层。

**第四步：弹完之后要更新 `valueTimes`。**

弹出的 `ans` 次数减 1，减到 0 就从 `valueTimes` 里删掉。注意：**不需要**把 `ans` 再塞回第 `times-1` 层——因为它本来就在下面每一层里各有一份历史记录（第 1 次、第 2 次……都压过），减 1 之后「第 times-1 层」里那个位置仍然有效。

### 状态定义

| 名字 | 含义 |
| --- | --- |
| `cntValues[t]` | 出现过 `t` 次的元素栈（按 push 顺序） |
| `valueTimes[v]` | 值 `v` 当前出现次数 |
| `topTimes` | 当前最大出现次数，也是 `cntValues` 的最大 key |

### 操作与转移

- `push(val)`：`valueTimes[val]++` 得 `t`，`cntValues[t].push_back(val)`，`topTimes = max(topTimes, t)`。
- `pop()`：从 `cntValues[topTimes]` 尾部弹；层空则删层并 `topTimes--`；`valueTimes[ans]` 减 1，减到 0 删除。

单次 O(1)，空间 O(总 push 次数)。

### 易错点

1. **`topTimes--` 的位置**：必须 `erase(topTimes--)`，靠后置自减做到「先删当前层再降」。
2. **层内顺序就是答案**：同一层用栈（`vector` 尾部）而不是队列，否则同频次弹出的就不是「最近压入」的。
3. `pop` 里取 `cntValues[topTimes]` 的引用后，`erase` 会让引用失效——所以 `erase` 之后不要再碰 `topTimeValues`。
4. `topTimes` 只在 `push` 里增大、`pop` 里减小，不能每轮重算（那就 O(n) 了）。

---

## 7. 全 O(1) 的数据结构（LeetCode 432）

### 题目描述

维护若干字符串 key 的出现次数，支持 `inc(key)`、`dec(key)`、`getMaxKey()`、`getMinKey()`，全部 O(1)。`inc` 时 key 不存在就插入（次数变 1）；`dec` 只在 key 存在时调用，减到 0 就删除。结构为空时 `getMaxKey`/`getMinKey` 返回空串。

### 思路推导（保留原作者推导顺序）

**第一步：次数是「连续变化」的，适合做链表。**

`inc` 让一个 key 的次数 +1，`dec` 让次数 -1。如果按次数从小到大把 key 分组，每组是一个「桶」（`Bucket`：一个 `HashSet<String>` + 一个 `cnt`），那么：

- `inc`：key 从桶 `c` 挪到桶 `c+1`；
- `dec`：key 从桶 `c` 挪到桶 `c-1`。

**第二步：桶按 cnt 递增串成双向链表，头尾加哨兵。**

`head`（cnt = 0）和 `tail`（cnt = `Integer.MAX_VALUE`）是两个哨兵，永远不删。真正的桶夹在中间，`cnt` 严格递增。于是：

- `getMaxKey` = `tail.last` 这个桶里随便一个 key；
- `getMinKey` = `head.next` 这个桶里随便一个 key。

**第三步：目标桶不存在才新建。**

`inc` 时如果 `bucket.next.cnt == bucket.cnt + 1`，直接把 key 塞进下一个桶；否则新建一个 `cnt+1` 的桶插在 `bucket` 后面。`dec` 对称：看 `bucket.last.cnt == bucket.cnt - 1`，否则在 `bucket.last` 后面插一个 `cnt-1` 的桶。

```cpp
Bucket *newBucket = new Bucket(key, bucket->cnt + 1);
map[key] = newBucket;
insert(bucket, newBucket);
```

**第四步：原来的桶空了要删掉。**

每个操作把 key 从旧桶 `erase` 之后，如果旧桶空了就 `remove(bucket)`（摘链）并 `delete`。这也是为什么 `head`/`tail` 的 set 里各塞了一个 `""`：**它们永远不会空，永远不会被删**，而且结构为空时 `getMaxKey` 返回 `tail.last`（就是 `head`）里的那个 `""`——正好是题面要求的空串，原版不用特判。

### 状态定义

| 名字 | 含义 |
| --- | --- |
| `Bucket.set` | 当前次数恰好为 `cnt` 的所有 key |
| `Bucket.cnt` | 这个桶代表的出现次数 |
| `head` / `tail` | 哨兵桶，cnt 分别为 0 和 `INT_MAX`，set 里各含一个 `""` |
| `map` | key → 它所在的桶 |

不变式：链表上 `cnt` 严格递增；非哨兵桶的 set 非空；`map[k]->set` 里一定有 `k`，且 `map[k]->cnt` 就是 `k` 的真实次数。

### 操作与转移

- `inc(key)`：不存在 → 看 `head.next.cnt` 是不是 1，是就并入，否则新建 cnt=1 桶；存在 → 看 `next.cnt` 是不是 `cnt+1`，是就并入，否则新建；然后把 key 从旧桶删掉，旧桶空了就摘链 + `delete`。
- `dec(key)`：次数为 1 → 直接从 `map` 删；否则看 `last.cnt` 是不是 `cnt-1`，是就并入，否则新建；同样清理旧桶。
- `getMaxKey` / `getMinKey`：`*(tail->last->set.begin())` / `*(head->next->set.begin())`。

单次 O(1)（哈希平均 + 链表摘挂），空间 O(不同 key 数)。

### 易错点

1. **`dec` 的 `cnt == 1` 必须单独处理**：这时 `last` 是 `head`（cnt=0），如果走「并入 `last`」就会把 key 塞进哨兵，结构彻底乱掉。
2. **先改 `map` 再删旧桶**：`map[key] = newBucket` 必须在 `bucket->set.erase(key)` 之前，否则中间态查询会拿到旧桶。
3. **C++ 要手动 `delete` 被删的桶**，并且只能在「set 已空」时删；`remove(bucket)` 只摘链不释放。
4. `getMaxKey` 返回 `tail->last`：若全表为空，`tail->last` 是 `head`，`head->set` 里是 `""`，返回空串——这不是巧合，是哨兵里塞 `""` 的原因。
5. 桶的 `insert` / `remove` 是**私有双向链表操作**，`insert(cur, pos)` 把 `pos` 插到 `cur` 后面，别把参数顺序写反。

---

## C++ 移植要点

| 主题 | Java 原版 | C++ 版处理 |
| --- | --- | --- |
| 哈希表 | `HashMap<Integer,int[]>` / `HashMap<K,V>` | `unordered_map`；`int[]` 换成 `std::array<int,2>`，值语义更直接 |
| 值 → 下标集合 | `HashMap<Integer, HashSet<Integer>>` + `getOrDefault` | `unordered_map<int, unordered_set<int>>`，用 `find` + `emplace` 手动实现 `getOrDefault` |
| 双向链表节点 | 内部类 + 引用，GC 回收 | 指针 + `new/delete`；`DoubleList`/`AllOne` 的析构函数负责回收，且都 `= delete` 了拷贝构造，防止二次释放 |
| 删除被淘汰节点 | 不用管 | `LRUCache::put` 里摘头后立刻 `delete`；`AllOne` 删空桶时 `delete`。**这是最容易漏的内存点** |
| 堆 | `PriorityQueue` + 比较器 | `priority_queue<int>`（大根堆）/ `priority_queue<int, vector<int>, greater<int>>`（小根堆） |
| 随机 | `Math.random()` | `std::rand() % n`，取模前把 `size()` 转 `int` |
| `int` 溢出 | `(double)(a + b) / 2` 先加后转，Java 溢出会回绕 | 先转 `double` 再加，避免 C++ 的有符号溢出 UB（`tests.cpp` 用 `INT_MAX` 专门验） |
| `abs(size 差)` | `Math.abs(a - b)` | `std::abs((int)a - (int)b)`，两个 `size_t` 直接相减会下溢成巨大正数 |
| 输入输出 | `BufferedReader` + `StreamTokenizer` + `PrintWriter` | `fread` 手写整数扫描 + `string` 批量拼输出，一次 `fwrite`；等价于原版的高效写法 |
| 类名 | `CodeXX` 内含内部类 | 顶层保留 `struct CodeXX`，内部类照搬成嵌套 `struct`，访问写作 `CodeXX::LRUCache` |

另外几个细节：

- 每个 `.cpp` 的 `main` 都在 `#ifndef NO_MAIN` 里，`tests.cpp` 用 `#define NO_MAIN` 后 `#include` 全部实现文件，避免符号冲突。
- 单文件编译时直接 `g++ ... CodeXX.cpp -o CodeXX`；`tests.cpp` 单独编一次。
- 提交 LeetCode 结构题时，把内层结构提到顶层并**保留题面的类名**（`LRUCache`、`RandomizedSet` 等），删掉本地 `main`。结构题按类名判题，不要套用函数题的「改名 Solution」约定。

## 正确性验证

`tests.cpp` 里 7 组检查全部通过，运行输出 `all pass`：

1. **01 setAll**：400 轮小数据（n ≤ 150，key ≤ 20）与「真的把每个 key 都改掉」的暴力表逐操作对拍；3000 次中等规模每次 `get` 都用日志完整回放核对；40 万次大规模只验性能/崩溃 + 收尾抽 50 个 key 逐条回放；另外单测「空表 get = -1」「setAll 后新 put 的 key 用自己的值」「已存在 key 被 setAll 覆盖」。
2. **02 LRU**：200 轮、每轮 50~400 次操作，与「线性表 + 尾部为最近使用」的独立参照实现逐次对比 `get` 返回值，收尾对 0~9 全量再比一遍；另测 `capacity = 1` 的淘汰、反复 `put` 同一 key 不误淘汰。
3. **03 RandomizedSet**：200 轮随机操作，`insert`/`remove` 返回值与 `unordered_set` 对比，`getRandom` 结果必须在集合内；每步检查 `arr.size()==map.size()` 且 `map[arr[i]]==i`。
4. **04 RandomizedCollection**：同样的对拍，`insert` 首次出现才返回 `true`；每步检查「各值下标集合大小之和 == `arr.size()`」「`arr[i]` 的下标集合必含 `i`」「每个值的出现次数与计数表一致」；最后把结构清空到 `arr`/`map` 全空。
5. **05 MedianFinder**：100 轮与 `lower_bound` 维护的有序数组逐次比较中位数（误差 < 1e-9）；另测全相同元素、单调递增/递减序列、`INT_MAX` 两数平均（验不溢出）。
6. **06 FreqStack**：200 轮与「每次 `pop` 先扫一遍求最大频率、再从后往前找第一个」的朴素实现逐次对拍，最后清空到底；另跑官方示例 `5 7 5 7 4 5 → 5 7 5 4`。
7. **07 AllOne**：60 轮，每步检查「桶 cnt 严格递增」「没有空桶」「桶里 key 的次数与参照表一致」「key 总数一致」「`getMaxKey`/`getMinKey` 确实是最大/最小值」；收尾全部 `dec` 到空，验证桶能正确合并与删除；另跑 20 万次 inc/dec 的规模测试，并验证空结构返回 `""`。

编译验证（全部 0 error 0 warning，`-Wall`）：7 个 `.cpp` 逐个 `g++ -std=c++17 -O2 -Wall` 编成 `.exe` 并各自运行示例输出正确；`tests.cpp` 编译后运行打印 `all pass`。第 1 题另外用样例输入跑过 `Code01.exe`，输出 `100 / 999 / -1 / 8` 与手算一致。

## 本集小结

七道题，其实是三组套路：

1. **「时间戳」代替「真改」**（第 1 题）：整体赋值只记一个变量 + 一个时刻，单个 key 用自己的时刻去比。凡是「批量改、但要求 O(1)」的题，第一反应就该是这个。
2. **「索引结构 + 顺序结构」配对**（第 2、3、4 题）：哈希表管「找得到」，数组/链表管「排得开」。删除永远用「末尾填洞」，因为只有末尾删除是 O(1)；允许重复时索引要从「一个下标」升级成「下标集合」，洞的两边都要同步。
3. **「按频率/大小分层」**（第 5、6、7 题）：中位数按大小劈两半用两个堆；最大频率栈按次数分层，层内是栈；全 O(1) 按次数分桶串成链表，桶的 `cnt` 严格递增。分层的共同好处是——极值（中位数、最大频率、最大/最小 key）永远在**两端**，取它就是 O(1)。

最后记住原作者在这一集反复念的两句话：**设计题的复杂度是「每个操作」的复杂度，不是总复杂度**；以及**哨兵节点和「空结构也要能答」是最容易翻车的地方**（`head`/`tail` 里塞 `""`、`setAllTime` 初值 `-1`、`capacity = 1` 的链表，都是同一类坑）。