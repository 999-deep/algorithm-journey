# 035【必备】数据结构设计高频题

> 视频：[算法讲解035（B站 · 左程云）](https://www.bilibili.com/video/BV1nF411y7rD)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 哈希表、链表、堆、有序表已经会用了，开始练「自己拼一个结构去满足题目约束」的设计题。这一集的题都不难，难的是把每个结构的**不变量**说清楚。

**本集解决什么**

七道设计题，全部要求单次操作 O(1) 或 O(log n)：全表赋值、LRU、O(1) 随机集合（含重复值版）、数据流中位数、最大频率栈、全 O(1) 的 getMaxKey/getMinKey。

共同套路只有一句话：**用「版本号 / 下标 / 分层 / 分桶」把一次大操作摊到每次小操作上**。想明白每个结构里什么东西必须始终为真，代码就不会写歪。

**先学什么**

PPT 原话：

> 讲解007-动态数组和扩容分析、讲解009~012-链表入门内容
> 讲解025-堆结构、讲解026-哈希表、有序表、比较器的使用

对应到课程：

- [007 时间复杂度和空间复杂度](../notes/class007.html)、[009 单双链表及其反转-堆栈诠释](../notes/class009.html)、[010 链表入门题目-合并两个有序链表](../notes/class010.html)、[011 链表入门题目-两个链表相加](../notes/class011.html)、[012 链表入门题目-划分链表](../notes/class012.html)
- [025 堆结构和堆排序](../notes/class025.html)、[026 哈希表、有序表和比较器的用法](../notes/class026.html)

这一集默认你会：用哈希表做 O(1) 查找、手写双向链表、用 `priority_queue`、知道 `unordered_map` 是期望 O(1)。不会的话先回去补 025/026。

## 题目目录

- [Code01：setAll 的哈希表（牛客）](#p1)
- [Code02：LRU 缓存（LeetCode 146）](#p2)
- [Code03：O(1) 时间插入、删除和获取随机元素（LeetCode 380）](#p3)
- [Code04：允许重复值的随机集合（LeetCode 381）](#p4)
- [Code05：数据流的中位数（LeetCode 295）](#p5)
- [Code06：最大频率栈（LeetCode 895）](#p6)
- [Code07：全 O(1) 的数据结构（LeetCode 432）](#p7)

**文件**

| 题号 | C++ 文件 | 对应 OJ |
| --- | --- | --- |
| Code01 | [Code01_SetAllHashMap.cpp](../cpp/class035/Code01_SetAllHashMap.cpp) | 牛客 `7c4559f138e74ceb9ba57d76fd169967` |
| Code02 | [Code02_LRU.cpp](../cpp/class035/Code02_LRU.cpp) | LeetCode 146 |
| Code03 | [Code03_InsertDeleteRandom.cpp](../cpp/class035/Code03_InsertDeleteRandom.cpp) | LeetCode 380 |
| Code04 | [Code04_InsertDeleteRandomDuplicatesAllowed.cpp](../cpp/class035/Code04_InsertDeleteRandomDuplicatesAllowed.cpp) | LeetCode 381 |
| Code05 | [Code05_MedianFinder.cpp](../cpp/class035/Code05_MedianFinder.cpp) | LeetCode 295 |
| Code06 | [Code06_MaximumFrequencyStack.cpp](../cpp/class035/Code06_MaximumFrequencyStack.cpp) | LeetCode 895 |
| Code07 | [Code07_AllO1.cpp](../cpp/class035/Code07_AllO1.cpp) | LeetCode 432 |

7 道题都写成「题面要求的类名 + 嵌套实现」，提交时提顶层类；Code01 是 ACM 多组输入，其余是 LeetCode 接口题。

---

## 一、Code01：setAll 的哈希表 {#p1}

**关键观察**

`setAll(v)` 如果真去改所有 key，单次就退化成 O(n)。但「全表被赋过值」这件事可以只记一份：每个 key 额外存一个**版本号**，全表赋值也存一个版本号，`get` 时比较谁更新。

**状态与不变量**

- `map: key -> {value, version}`，`version` 是该 key 最后一次**单点 put** 的时钟。
- `setAllValue / setAllTime`：最后一次全表赋的值和它的时钟。
- `cnt`：单调递增的时钟，每次 put/setAll 都 `cnt++`。
- 不变量：key 的当前值 = `key.version > setAllTime ? key.value : setAllValue`；key 不在 map 里才返回 -1。

**关键一步**

```cpp
int get(int key) {
    auto it = map.find(key);
    if (it == map.end()) return -1;
    if (it->second[1] > setAllTime) return it->second[0];
    return setAllValue;
}
```

`put` 命中也要把 version 刷新成新的 `cnt++`，否则这个 key 会被误判成「比 setAll 旧」。

**边界与易错**

- `setAllTime` 初值必须 `-1`。用 0 的话，时钟 0 那次 put 会被判成旧值。
- 多组数据要清 `map`、`setAllValue=0`、`setAllTime=-1`、`cnt=0`，少清一个就串组。
- `setAll` 之后没被单独写过的 key，`get` 返回 setAllValue，不是 -1。
- `setAll` 之后再 put，必须写自己的值；版本号保证这一点。

**自测**

本次跑了样例输入（put 1=1、setAll 5、put 2=7、put 1=9，中间夹 get），输出 `1 5 7 -1 9`；随机对拍见文末，400 轮小数据 + 3000 次操作日志回放 + 40 万次大规模 + 50 key 收尾，`Code01 ok`。

**复杂度**

`put / get / setAll` 期望 O(1)；空间 O(distinct key)。

---

## 二、Code02：LRU 缓存 {#p2}

**关键观察**

哈希表负责 O(1) 找到节点，双向链表负责维护「谁最久没用」。链表头是**最久未使用**，尾是**最近使用**，命中就移到尾，满了就删头。

**状态与不变量**

- `keyNodeMap: key -> Node*`，`Node` 存 key/value 和前后指针。
- `DoubleList` 维护 `head/tail/size`，`head` 最旧、`tail` 最新。
- 不变量：链表长度 = map 大小 ≤ capacity；map 里每个 key 的节点一定在链表上；`tail` 是最近一次 get/put 的 key。

**关键一步**

`get` 命中、`put` 命中，都要 `moveNodeToTail`；`put` 未命中且满了，先 `removeHead()` 拿到被淘汰节点，再 `map.erase(old->key)` 并 `delete old`，最后新建节点挂尾。

```cpp
void moveNodeToTail(Node* node) {
    if (tail == node) return;          // 已经在尾，别把 tail 弄断
    if (head == node) {                // 是头，换头
        head = node->next;
        head->last = nullptr;
    } else {                           // 中间，前后互连
        node->last->next = node->next;
        node->next->last = node->last;
    }
    node->last = tail;
    node->next = nullptr;
    tail->next = node;
    tail = node;
}
```

**边界与易错**

- `capacity = 1`：`removeHead` 时 head 和 tail 是同一个节点，必须同时置空，否则尾指针悬空。
- `moveNodeToTail` 第一句先判 `tail == node`，不判会把 `tail->next` 指回自己。
- 淘汰的节点在 C++ 里必须 `delete`；`keyNodeMap.erase` 只删 map 里的指针。
- 析构函数要遍历链表释放，拷贝构造/赋值直接 `= delete`，避免两个对象共享节点。
- `get` 未命中不能动链表。

**自测**

本次跑了 LeetCode 示例：capacity=2，`put(1,1) put(2,2) get(1) put(3,3) get(2) put(4,4) get(1) get(3) get(4)`，输出 `1 -1 -1 3 4`；随机对拍 200 轮（capacity 1~6，对照 `vector` 手写 LRU），`Code02 ok`。

**复杂度**

`get / put` 期望 O(1)；空间 O(capacity)。

---

## 三、Code03：O(1) 随机集合 {#p3}

**关键观察**

要 O(1) 随机取，元素必须连续放在数组里；要 O(1) 删除，不能搬整段，只能**把末尾元素填到空洞**。再用一个 `值 -> 下标` 的哈希表定位。

**状态与不变量**

- `arr: vector<int>`，所有元素紧凑排列，无空洞。
- `map: value -> index`，`map[v]` 就是 v 在 arr 里的唯一位置。
- 不变量：`map.size() == arr.size()`；arr 里每个值都能在 map 查到，反之亦然。

**关键一步**

```cpp
bool remove(int val) {
    auto it = map.find(val);
    if (it == map.end()) return false;
    int valIndex = it->second;
    int endValue = arr.back();
    map[endValue] = valIndex;   // 末尾值搬到洞的位置
    arr[valIndex] = endValue;
    map.erase(it);              // 再删被删值的记录
    arr.pop_back();
    return true;
}
```

`val == endValue` 时这套顺序也成立：先把自己写回原位，再 erase 自己，最后 pop。

**边界与易错**

- 删除的正好是末尾元素，别先 `pop_back` 再取 `arr.back()`。
- `arr.size()` 是 `size_t`，取随机下标要转 `int`，否则 `rand() % size()` 的类型混用会报警/出错。
- 集合为空时不能调 `getRandom`，题目保证不调，但自己写测试要防。
- `insert` 已存在返回 false，不能重复 push。

**自测**

本次跑了官方示例：`insert(1) remove(2) insert(2) getRandom remove(1) insert(2) getRandom`，输出 `true false true true true 2`（随机值命中 2）；随机对拍 200 轮，每步额外校验 arr 与 map 双向一致，`Code03 ok`。

**复杂度**

`insert / remove / getRandom` 期望 O(1)；空间 O(n)。

---

## 四、Code04：允许重复值的随机集合 {#p4}

**关键观察**

Code03 的 `值 -> 下标` 变成 `值 -> 下标集合`：同一个值出现几次，集合里就有几个下标。删除时从集合里随便拿一个下标，仍然用末尾填洞。

**状态与不变量**

- `arr` 紧凑无空洞；`map: value -> unordered_set<int>` 存该值所有下标。
- 不变量：每个值集合里的每个下标都指向 arr 中该值；`arr.size()` 等于所有集合大小之和。

**关键一步**

删除时要分两种情况，这是本题唯一的坑：

```cpp
int valAnyIndex = *valSet.begin();
int endValue = arr.back();
if (val == endValue) {
    valSet.erase(arr.size() - 1);       // 同一个集合：只删末尾下标
} else {
    auto &endSet = map[endValue];
    endSet.insert(valAnyIndex);         // 末尾值多了一个新位置
    arr[valAnyIndex] = endValue;
    endSet.erase(arr.size() - 1);       // 它原来的末尾位置没了
    valSet.erase(valAnyIndex);          // 被删值少了一个位置
}
arr.pop_back();
if (valSet.empty()) map.erase(val);
```

如果 `val == endValue` 也走 else，会先往同一个集合插入 `valAnyIndex`、再删末尾，集合里可能删错下标。

**边界与易错**

- 删空一个值的集合后要 `map.erase(val)`，否则 `insert` 的返回值判断会错。
- `endSet` 和 `valSet` 可能是同一个 set，分支必须隔开。
- 取 `map[endValue]` 的引用后不要再做可能 rehash 的插入；本写法先取引用再操作同一个 key，安全。
- `insert` 的返回值是「插入后集合大小是否为 1」，不是「arr 是否变长」。

**自测**

本次跑了官方示例，输出与 Code03 相同 `true false true true true 2`；随机对拍 200 轮（对照计数表），每步校验下标集合与 arr 一致，并测了清空后重建，`Code04 ok`。

**复杂度**

三个操作期望 O(1)；空间 O(n)。

---

## 五、Code05：数据流的中位数 {#p5}

**关键观察**

只要能把数据分成「小的一半」和「大的一半」，中位数就只看两个堆顶。大根堆存小半，小根堆存大半。

**状态与不变量**

- `maxHeap`（大根）存较小的一半，`minHeap`（小根）存较大的一半。
- 不变量：`maxHeap.size() == minHeap.size()` 或 `maxHeap.size() == minHeap.size() + 1`；`maxHeap.top() <= minHeap.top()`。

**关键一步**

插入先按堆顶选边，再平衡：

```cpp
if (maxHeap.empty() || maxHeap.top() >= num) maxHeap.push(num);
else minHeap.push(num);
if (maxHeap.size() == minHeap.size() + 2) { minHeap.push(maxHeap.top()); maxHeap.pop(); }
else if (minHeap.size() == maxHeap.size() + 2) { maxHeap.push(minHeap.top()); minHeap.pop(); }
```

中位数：两边一样大取平均，否则取多的那堆的堆顶（规定 maxHeap 多一个）。

**边界与易错**

- 求平均要 `(double)maxHeap.top() + (double)minHeap.top()` 再 `/2`。先 int 相加，两个 INT_MAX 就是有符号溢出（UB），Java 里则会得到负数。
- 平衡判断用 `== size+2`，不要写成 `> 1` 后只搬一次还漏另一边。
- 空堆时 `findMedian` 题目保证不调。
- 全部相同的数、单调递增、INT_MAX 都要能过，随机测试里已覆盖。

**自测**

本次跑了 LeetCode 示例：`addNum(1) addNum(2) findMedian() addNum(3) findMedian()`，输出 `1.5`、`2`；随机对拍 100 轮（对照排序数组），另测全相同、单调、INT_MAX，`Code05 ok`。

**复杂度**

`addNum` O(log n)，`findMedian` O(1)；空间 O(n)。

---

## 六、Code06：最大频率栈 {#p6}

**关键观察**

按「出现次数」分层：出现 1 次的放一层，2 次的放一层……每层内部按 push 顺序放，**层内尾部就是最近 push 的**。`pop` 永远从当前最高层弹。

**状态与不变量**

- `valueTimes: value -> 当前出现次数`。
- `cntValues: 次数 -> vector<value>`，同一层按 push 时间递增。
- `topTimes`：当前最大出现次数（层号）。
- 不变量：`cntValues[f]` 里的元素出现次数都恰好是 f；`topTimes` 是最大的非空层；层内尾部是最近一次达到该次数的元素。

**关键一步**

```cpp
int pop() {
    int val = cntValues[topTimes].back();
    cntValues[topTimes].pop_back();
    if (cntValues[topTimes].empty()) cntValues.erase(topTimes--);  // 先删当前层，再降
    if (--valueTimes[val] == 0) valueTimes.erase(val);
    return val;
}
```

`topTimes--` 是后置自减：`erase(topTimes)` 用的是旧层号，之后 `topTimes` 才减一。

**边界与易错**

- 层内必须是栈序（`vector` 尾部进出），不能用 `set`，否则弹出来的不是最近的。
- 同一次 push 让值从 f-1 层进 f 层，旧层要删掉该值；本写法只往新层 push，旧层在它自己 pop 时自然清空，不会重复。
- `cntValues.erase(topTimes--)` 如果写成 `--topTimes` 再 erase，就删错层。
- `valueTimes[val]` 减到 0 要 erase，否则之后 push 会从 0 开始算错。

**自测**

本次跑了官方示例：`push 5,7,5,7,4,5`，连续 `pop` 输出 `5 7 5 4`；随机对拍 200 轮（对照「扫描最大频率 + 栈」的朴素实现），另跑 20 万次 push/pop 规模测试，`Code06 ok`。

**复杂度**

`push / pop` 均摊 O(1)；空间 O(n)。

---

## 七、Code07：全 O(1) 的数据结构 {#p7}

**关键观察**

把 Code06 的「按次数分层」升级成**按次数排序的双向链表**：每个桶是一个次数，桶内存该次数的所有 key（无序 `unordered_set`）。桶的次数从左到右严格递增，`inc/dec` 只影响相邻桶。

**状态与不变量**

- `Bucket { unordered_set<string> set; int cnt; Bucket *last, *next; }`。
- 两个哨兵：`head`（cnt=0，set 里放一个 `""`）和 `tail`（cnt=INT_MAX，set 里放 `""`），永不删除。
- `map: key -> Bucket*`，每个 key 恰在一个桶里。
- 不变量：桶链按 cnt 严格递增；除哨兵外没有空桶；`head->next` 是最小次数桶，`tail->last` 是最大次数桶。

**关键一步**

`inc(key)`：key 不存在时，看 `head->next` 是不是 1 次桶，是就并入，否则新建 1 次桶插在 head 后；key 存在时，看 `bucket->next` 是不是 `cnt+1` 次桶，是就并入，否则新建插在 bucket 后。然后把 key 从旧桶摘掉，旧桶空了就摘链并 `delete`。`dec` 对称，但 `cnt == 1` 时直接 `map.erase(key)`，**不能**降到 0 次进 `head->next`。

```cpp
string getMaxKey() { return *tail->last->set.begin(); }
string getMinKey() { return *head->next->set.begin(); }
```

空结构时 `head->next == tail`，`tail->set` 里的 `""` 保证 `begin()` 可解引用，返回空串。

**边界与易错**

- `dec` 到 0 要直接删 key，否则会多出一个 0 次桶，`getMinKey` 返回空串。
- 先从旧桶 `set.erase(key)`，再判断空桶删链；顺序反了会访问已释放的桶。
- 新桶的插入位置：`inc` 插在旧桶后面、`dec` 插在旧桶前面（`insert(bucket->last, newBucket)`），插反了链就不递增。
- 桶被删前必须为空；`head/tail` 永远不删。
- C++ 要写析构释放所有桶，拷贝构造/赋值 `= delete`。

**自测**

本次跑了自造样例：`inc a b b c c c` 后 `getMaxKey` 为 `c`，再 `inc b` 后仍返回同桶任意 key（`b` 或 `c`），`dec a` 删除 a，`dec b` 后 `getMinKey` 为 `b`；输出见文末。随机对拍 60 轮（对照 `string -> cnt` 表），每步校验桶链次数严格递增、无空桶、max/min 正确，另跑 20 万次 inc/dec，`Code07 ok`。

**复杂度**

`inc / dec / getMaxKey / getMinKey` 期望 O(1)；空间 O(distinct key)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | Java | C++ |
| --- | --- | --- |
| 查 map 不插入 | `map.get(k)` 返回 `null` 可判空 | `map[k]` 会插入默认值，必须先 `find` |
| map 的 key 为 null | `HashMap` 允许 | `unordered_map` 不允许 |
| 遍历 set 取任意元素 | `set.iterator().next()` | `*set.begin()`，空 set 不能解引用 |
| 保存节点 | GC 自动回收 | `new` 的节点要 `delete`，并禁用拷贝 |
| 堆的默认方向 | `PriorityQueue` 默认小根 | `priority_queue` 默认大根 |
| 两数平均 | int 溢出会回绕，不报错 | 有符号溢出是 UB，先转 `double` |
| 数组下标 | `int` | `vector::size()` 是 `size_t`，混用要转 |
| 删除 map 元素 | `map.remove(k)` | `map.erase(it)` 后迭代器失效，不能再用 |
| 有序结构 | `TreeMap/TreeSet` | `std::map/std::set`（红黑树），`unordered_*` 无序 |

---

<details>
<summary>编译、自测与验证记录（点开）</summary>

编译环境：`../toolchain/w64devkit/bin/g++.exe`，`-std=c++17 -O2 -Wall`，`TMP=tmpdir/tmp`。

```text
$ for f in cpp/class035/*.cpp; do g++ -std=c++17 -O2 -Wall "$f" -o "tmpdir/$(basename "$f" .cpp).exe"; done
=== Code01_SetAllHashMap.cpp   exit=0
=== Code02_LRU.cpp             exit=0
=== Code03_InsertDeleteRandom.cpp  exit=0
=== Code04_InsertDeleteRandomDuplicatesAllowed.cpp  exit=0
=== Code05_MedianFinder.cpp    exit=0
=== Code06_MaximumFrequencyStack.cpp  exit=0
=== Code07_AllO1.cpp           exit=0
=== tests.cpp                  exit=0
```

无 warning 输出。

各 demo 的本次真实输出：

```text
# Code01，输入：9 组操作
1 1 1 / 2 1 / 3 5 / 2 1 / 1 2 7 / 2 2 / 2 3 / 1 1 9 / 2 1
输出：
1
5
7
-1
9

# Code02 LRU(2)
1
-1
-1
3
4

# Code03
true
false
true
true
true
2

# Code04
true
false
true
true
true
2

# Code05
1.5
2

# Code06
5
7
5
4

# Code07（第一行是空结构的 getMaxKey，返回空串所以显示 []）
[]
c
b
b
b
```

`tests.cpp` 是本次自测的主入口，`#define NO_MAIN` 后把 7 个实现全部 include 进来，用固定种子 `mt19937 rng(20261211)` 对拍：

```text
Code01 ok
Code02 ok
Code03 ok
Code04 ok
Code05 ok
Code06 ok
Code07 ok
all pass
exit=0
```

覆盖范围：

- Code01：400 轮 n≤150 的暴力对拍、3000 次操作日志回放、40 万次大规模、收尾 50 key 回放、空表和 setAll 后新 put 边界。
- Code02：200 轮 capacity 1~6 与 `vector` 参照实现对拍、收尾查询、capacity=1、反复覆盖同一个 key。
- Code03 / Code04：各 200 轮与 `unordered_set` / 计数表对拍，每步校验 arr 与 map 双向一致；Code04 另测删空后重建。
- Code05：100 轮与排序数组对拍，另测全相同、单调、INT_MAX。
- Code06：200 轮与「扫描最大频率 + 栈」的朴素实现对拍，官方示例比对。
- Code07：60 轮与 `string -> cnt` 表对拍，每步校验桶链严格递增、无空桶、max/min；收尾全部 dec 到空；20 万次 inc/dec 规模测试。

待核实：

- Code01 的牛客题号 `7c4559f138e74ceb9ba57d76fd169967` 沿用旧稿，未联网复核。
- Code02/03/04 的 demo 是 LeetCode 示例 + 自造操作序列，随机对拍覆盖更强，但没有逐条对照官方全部用例。

</details>
