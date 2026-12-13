# 026【必备】哈希表、有序表和比较器的用法

> 视频：[算法讲解026（B站 · 左程云）](https://www.bilibili.com/video/BV13m4y1p7VB)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：这一集不解题，只把三个「容器/工具」的语义钉死——哈希表按什么判等（值还是身份）、有序表在哈希表之上多出哪些能力（floor/ceiling 与去重）、比较器到底在定义什么（优先级方向）。三份文件都是**演示程序**：有 `main`、只打印、不读输入，所以转写目标不是算法正确，而是**输出逐行与 Java 版一致**，再用随机对拍把容器语义固定住。

**先学什么**：PPT 第 1 页原话是「前置知识：无」，同页还有两句提醒：「讲解虽然用的java语言，但是任何语言都有对等的概念」「后续有专门的章节来详解哈希函数、有序表，这节课就是常规用法展示」。所以本集没有硬前置，属于 [001 学习算法的语言问题](../notes/class001.html) 之后的容器速查课；原理（哈希函数、红黑树）留到后续章节，这里只管怎么用。

## 题目目录

- [哈希表：== 与 equals、HashSet / HashMap、数组替代、身份 key](#p1)
- [有序表：TreeMap / TreeSet 与堆](#p2)
- [比较器：排序优先级、去重、字典序](#p3)

**文件**

| 文件 | 内容 | 输出 |
| --- | --- | --- |
| [Code01_HashSetAndHashMap.cpp](../cpp/class026/Code01_HashSetAndHashMap.cpp) | 哈希表四段演示 | 21 行固定输出 |
| [Code02_TreeSetAndTreeMap.cpp](../cpp/class026/Code02_TreeSetAndTreeMap.cpp) | 有序表 + 堆演示 | 23 行固定输出 |
| [Code03_Comparator.cpp](../cpp/class026/Code03_Comparator.cpp) | 比较器演示 | 28 行固定输出 |
| [tests.cpp](../cpp/class026/tests.cpp) | 三段输出的逐字节比对 + 随机对拍 | `all pass` |

三个实现都把原 `main` 里的一段段演示拆成了带 `ostream&` 的静态函数（`demo(os)` 按原顺序拼回来），这样 `tests.cpp` 能 `#define NO_MAIN` 后 include 进来，把输出重定向到字符串比对。

---

## 一、Code01：哈希表（HashSet / HashMap）

**关键观察**：四段演示其实只回答一个问题——**key 的「相等」由谁定义**。`==` 只比引用，`equals`/`hashCode` 才比值；而 `HashMap` 的整个行为（去重、`contains`、`size`）都由这两者决定。自定义类不重写它们，就自动退化成「按对象身份判等」，这是本集最容易被忽略的一句。

**为什么先讲 `==` 和 `equals`**：`new` 两个内容相同的 `String`，`str1 == str2` 是 `false`（两块内存），`str1.equals(str2)` 是 `true`（内容一样）。作者用这一对先立规矩，后面所有容器行为都是它的推论：`set.add(str1)` 之后 `contains("Hello")`、`contains(str2)` 都是 `true`，再 `add(str2)` 不会变大——`size` 数的是**不同 key 的个数**，不是插入次数。

**关键一步**：C++ 里有两处语义是反的，必须手写还原。

```cpp
// Java 的 str1 == str2 比引用；C++ 的 std::string == 比值，只能用地址还原
const string* ref1 = &str1;
const string* ref2 = &str2;
os << (ref1 == ref2) << '\n';   // false，不同对象
os << (str1 == str2) << '\n';   // true，值相同

// Java 的 get 未命中返回 null；C++ 的 operator[] 会顺手插入，必须用 find
os << (map1.find("你好") == map1.end()) << '\n';
```

**身份 key 怎么落**：Java 的 `Student` 只有 `age`/`name`、没重写 `equals`/`hashCode`，于是 `containsKey(s2)` 是 `false`（字段一样但不是同一个对象），两个对象占两个 key。C++ 直接拿指针当 key 就同构——`unordered_map` 对指针默认按地址哈希、按地址判等。

**边界与易错**：

1. `operator[]` 会插入。`map1["你好"]` 一旦执行，`size` 就从 0 变 1，后面 `isEmpty` 立刻错（实测见文末）。
2. `at()` 未命中抛 `out_of_range`，`find` 不抛；查存在性一律用 `count`/`find`。
3. 自己写的类当 key，`unordered_map` 需要**哈希仿函数 + `operator==`** 两样，缺一个就编译不过；用指针则天然按地址。
4. 拿 `vector<Employee>` 里元素的地址当 key 时，`vector` 扩容会搬走对象、地址失效——`tests.cpp` 里是先 `reserve` 再取地址。
5. `unordered_set`/`unordered_map` 的遍历顺序不确定（Java 的 `HashMap` 也一样），演示输出不能靠遍历顺序，只能按固定语句打印。
6. 打印 `bool` 前要 `os << boolalpha`，否则 Java 的 `true/false` 会变成 `1/0`。

**自测**：直接跑 main，应输出 21 行（本次已运行）。前六行是

```
false
true
true
true
1
true
```

第 5 行那个 `1` 是关键：它证明 `add(str2)` 没加进去。这条能抓两类错——把 `equals` 写成 `==`（第 3、4 行会变 `false`），以及拿 `operator[]` 当 `get` 用（第 12 行的 `0` 会变 `1`）。

**复杂度**：哈希表增删改查平均 O(1)、最坏 O(n)（全部冲突）；数组替代是 O(1) 寻址但空间必须等于 key 值域（这里是 `int[100]`）。本演示数据量是常数级。

---

## 二、Code02：有序表（TreeMap / TreeSet）与堆

**关键观察**：有序表 = 哈希表 + **顺序**。增删改查的用法完全一样，多出来的全是「和序有关」的操作：`firstKey`/`lastKey`/`floorKey`/`ceilingKey`。而它的判等规则换成了**比较器**——比较结果为 0 就视为同一个元素，所以有序表天然去重；堆则只保证堆顶最优，既不去重也不保证遍历有序。

**状态与不变量**：

| 结构 | 不变式 |
| --- | --- |
| `map` / `set` | 中序遍历严格升序，key 唯一 |
| `priority_queue` | 完全二叉树，任意父节点在比较器意义下不劣于子节点 |

**关键一步**：`floorKey` 和 `ceilingKey` 在 C++ 里没有现成 API，两个边界函数必须分清——

```cpp
// floor：<= key 中最大的 -> 先 upper_bound 再回退一格
auto it = treeMap.upper_bound(key);
if (it == treeMap.begin()) return false;   // 空表或没有更小的
ans = prev(it)->first;

// ceiling：>= key 中最小的 -> lower_bound
auto it2 = treeMap.lower_bound(key);
if (it2 == treeMap.end()) return false;
ans = it2->first;
```

**堆的方向要翻符号**：Java 的 `PriorityQueue` **默认小根堆**，C++ 的 `priority_queue` **默认大根堆**，直接照抄就反了。

```cpp
priority_queue<int, vector<int>, greater<int>> heap1;   // 对应 Java 默认的小根堆
struct DescComparator {                                 // 对应 Java 的 (a,b) -> b - a
    bool operator()(int a, int b) const { return a < b; }
};
```

**边界与易错**：

1. 堆的默认方向（上面那条）是本集第一号坑，测试里两段输出 `3 3 4 4` 与 `4 4 3 3` 就是给它留的。
2. `floorKey` 用 `lower_bound` 会答成 `ceilingKey`——`4` 被删掉后两者恰好一个 `3` 一个 `5`，写错立刻能看出来。
3. 空表时 `prev(begin())` 是 UB，必须先判 `it == begin()`。
4. C++ 的 `*set.begin()` 不删除元素，要照 Java 的 `pollFirst` 写就得配一句 `erase(begin())`，否则死循环。
5. 堆用 `for (int x : heap)` 遍历是**无序**的，要升/降序只能反复 `pop`。
6. `map`/`set` 底层是红黑树只是 libstdc++ 的实现细节，标准只保证平衡 BST 的复杂度——依赖「有序」和 O(log n) 可以，依赖具体旋转/节点形态不行。

**自测**：跑 main 应输出 23 行（本次已运行）。两个关键位置：`4` 删掉之后 `floorKey(4)` 打印 `3`、`ceilingKey(4)` 打印 `5`；两段堆分别打印 `3 3 4 4` 和 `4 4 3 3`。前者抓 `floor` 写错，后者抓堆方向反了。

**复杂度**：有序表单次 O(log n)，完整遍历 O(n) 且天然升序；堆 `push`/`pop` O(log n)、`top` O(1)、建堆 O(n)。

---

## 三、Code03：比较器（Comparator）

**关键观察**：比较器定义的不是「大小」，是**谁排在前面**。Java 的比较器返回 `int`：负数 → `o1` 优先级更高，正数 → `o2` 更高，0 → 视为相等。C++ 里 `sort`/`set` 要的是 `<` 谓词，返回 `bool`，`true` 表示 `a` 排在 `b` 前面。**同一个「降序」，Java 写 `b - a`，C++ 写 `a > b`（或 `return b < a;`）**——注意 `priority_queue` 又是反的：`comp(a,b) == true` 表示 `a` 排在 `b` 后面（往下沉）。

| 用在哪儿 | Java 的写法 | C++ 的写法 | 「a 在前」的条件 |
| --- | --- | --- | --- |
| 排序 | `compare(a,b) < 0` | `comp(a,b)` 为 `true` | 谓词为真 |
| 有序表 | `compare(a,b) < 0` 表示 a 更小 | `comp(a,b)` 为 `true` | 谓词为真 |
| 堆顶 | `compare(a,b) < 0` 表示 a 先出 | `comp(a,b)` 为 `true` 表示 a 更靠后 | **反过来** |

**三段排序演示在讲同一件事**：具名比较器（年龄升序）、lambda（年龄降序）、多关键字（公司升序，公司相同再看年龄）。第三段就是「先第一关键字，相等再看第二关键字」的标准写法：

```cpp
sort(arr.begin(), arr.end(), [](const Employee* a, const Employee* b) {
    return a->company != b->company ? (a->company < b->company)
                                    : (a->age < b->age);
});
```

**关键一步**：去重与否，全看比较链走到最后是否判成 0。只想按年龄比，`TreeSet` 就把同年龄的人当同一个；想不去重，就得再加维度，最后用「身份」兜底：

```cpp
bool operator()(const Employee* a, const Employee* b) const {
    if (a->company != b->company) return a->company < b->company;
    if (a->age != b->age) return a->age < b->age;
    return less<const Employee*>()(a, b);   // 对应 Java 里 toString 的 identityHashCode
}
```

Java 默认 `toString()` 是 `类名@identityHashCode`，所以 `a.toString().compareTo(b.toString())` 实际是在比对象身份；C++ 用地址等价替换。

**字典序**：`"abcde".compareTo("ks")` 是 `-10`（`'a'-'k' = 97-107`），反过来是 `10`。Java 返回的是**第一个不同字符的差值**，前缀相同时返回长度差——不是「随便一个负数」。`std::string::compare` 标准只保证符号，libstdc++ 恰好也给 `-10`，但不可依赖，所以实现里手写了 `javaCompareTo`。

**边界与易错**：

1. `o1.age - o2.age` 会整型溢出（Java 同样错），只是本集年龄 ≤ 60 才没炸；真实数据一律写 `<`。
2. `std::sort` **不稳定**，Java 的 `Arrays.sort(Object[])` 是稳定的 TimSort；需要保住相等元素的相对顺序就换 `stable_sort`。本演示三段排序的 key 都不重复，所以看不出差别。
3. 谓词必须满足严格弱序：写成 `<=` 会让 `sort` 越界（UB），`set` 会认为两个相等的元素谁都不小于谁之外的怪状态。
4. 用 `set<Employee>`（存副本）就没有「身份」了，兜底比较失效——必须 `set<指针>` 或存下标。
5. `TreeSet` 判等只看比较器，和 `equals` 无关；`HashSet` 判等只看 `hashCode`/`equals`，和比较器无关。两套规则互不相干。
6. 待核实（理论上）：Java 的 `identityHashCode` 允许两个不同对象相同，此时 `treeSet2` 会误去重；实践概率可忽略，C++ 用地址不存在这个问题。

**自测**：跑 main 应输出 28 行（本次已运行）。第一段是年龄升序 `19,23,27,35,55,60` 而公司跟着乱序；第三段公司升序后 `1 , 35` 排在 `1 , 60` 之前；两个 `size` 分别是 `6 → 6`（按年龄判等，拒绝同年龄新对象）和 `6 → 7`（地址兜底，不拒绝）；末两行 `-10` / `10`。前两组数字能抓「该去重没去重」，最后两行能抓「把 compareTo 写成只返回 ±1」。

**复杂度**：`sort` O(n log n)；`set` 单次插入 O(log n)；`compareTo` O(min(len1,len2))。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `HashSet`/`HashMap` → `unordered_set`/`unordered_map` | 判等 = 哈希 + `==`；`std::string` 天然按值，所以本节能直接对上 Java 的 `equals` |
| `==` | Java 比引用，`std::string ==` 比值 → 想还原 Java 的教学效果只能拿指针地址比 |
| `get` 未命中 | Java 返回 `null`；C++ 的 `operator[]` 会插入，必须 `find(...) == end()`，取值用 `at()` |
| `TreeMap`/`TreeSet` → `map`/`set` | `floorKey`/`ceilingKey` 没有 API，用 `upper_bound` + `prev` / `lower_bound` 自己拼，且要处理空表 |
| `pollFirst` | C++ 是 `*s.begin()` 取值 + `erase(s.begin())` 删除，两句缺一不可 |
| 堆默认方向 | Java `PriorityQueue` 默认小根堆；C++ `priority_queue` 默认大根堆 → 小根堆要显式写 `greater<int>` |
| 比较器 | Java 返回 `int`（负 = o1 优先）；C++ 是 `bool` 谓词（true = a 在前），堆里再反一次 |
| 稳定排序 | `Arrays.sort(Object[])` 稳定；`std::sort` 不稳定 → 需要时用 `stable_sort` |
| 自定义 key | Java 重写 `equals`/`hashCode`；C++ 要哈希仿函数 + `operator==`，或直接用指针 |
| 身份 key | Java 不重写 `equals` 就是身份；C++ 用指针，但别对 `vector` 元素取址后扩容 |
| `bool` 输出 | Java 印 `true/false`，C++ 默认 `1/0` → 每个演示函数开头 `boolalpha` |
| 未使用变量 | `int arr[100]` 只赋值不读会触发 `-Wunused-but-set-variable`，加 `(void)arr;` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：三个实现与 `tests.cpp` 都用 `../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall` 单独编译，全部 0 error、0 warning（GCC 16.2，Windows）。
- demo 实跑行数：Code01 `21` 行、Code02 `23` 行、Code03 `28` 行（用 `Measure-Object -Line` 数的）。
- Code02 实跑关键行：`containsKey(1)=true`、`containsKey(10)=false`、`get(4)` 覆盖成 `张三是4`、删后 `get(4)==null` 为 `true`、`first=1`、`last=8`、`floorKey(4)=3`、`ceilingKey(4)=5`、`有序表大小 : 2` 后吐出 `3 4`、两个堆分别 `3 3 4 4` 与 `4 4 3 3`。
- Code03 实跑关键行：三段排序依次为年龄升序、年龄降序、公司升序+年龄升序；`treeSet1` 的 `6 → 6`，`treeSet2` 的 `6 → 7`；末两行 `-10` 与 `10`。
- `tests.cpp` 实跑：`all pass (226339 checks)`。检查项：三段输出的逐字节比对（期望串就是按 Java `main` 打印顺序手写的）、哈希表与 `int[100]` 的 500 组随机互证、身份 key 的四条断言、`floorKey/ceilingKey` 500 张表 × 61 个查询的暴力对拍（含空表与负数 key）、小根堆/大根堆弹出序列 300 组对拍、三种比较器 500 组排序校验 + 多重集合不变、`TreeSet` 去重 300 组、`javaCompareTo` 5 个定点 + 5000 对随机串。
- 补跑小实验（临时文件 `tmpdir/exp026.cpp`，没进 `cpp/`）：`find("你好")==end()` 得到 `true size=0`，换成 `map["你好"]` 后 `size=1` —— 实测坐实「`operator[]` 会插入」这条坑。
- PPT：`算法讲解026【必备】哈希表、有序表和比较器的用法.pptx` 解压后只有 `slide1.xml`、`slide2.xml` 两页，两页都写「前置知识：无」。
- 旧稿数字更正：旧稿写 Code01「20 行」、Code03「33 行」，实测分别是 **21 行**和 **28 行**；旧稿的「226339 次断言」与本次实跑一致。
- 原题链接：本集三份文件都是 PPT 配套演示代码，**没有**对应的 LeetCode / 洛谷 / 牛客题，所以不写链接；旧稿也没有，保持一致。

Code01 的 main 逐行实跑输出（原样，21 行）：

```
false
true
true
true
1
true
===========
true
true
World
true
0
true
===========
在笔试场合中哈希表往往会被数组替代
===========
true
false
2
这是张三
这是另一个张三
```

</details>
