# 026【必备】哈希表、有序表和比较器的用法

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

本集不是算法题，是「语言容器速查课」：哈希表（`HashSet/HashMap`）、有序表（`TreeSet/TreeMap`，底层红黑树）和比较器（`Comparator`）在 C++17 里分别对应谁、语义差在哪、哪些坑必须自己补。
三个文件都是**演示程序**（有 `main`、只往控制台打印、不读输入），所以转写目标不是「算法正确」，而是**输出逐行与 Java 版一致**，并用随机对拍把容器的语义固定下来。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 哈希表 HashSet / HashMap 用法演示 | 无（PPT 配套演示） | [Code01_HashSetAndHashMap.cpp](../cpp/class026/Code01_HashSetAndHashMap.cpp) | 无输入，打印 20 行固定结果 |
| 有序表 TreeMap / TreeSet 与堆的用法演示 | 无（PPT 配套演示） | [Code02_TreeSetAndTreeMap.cpp](../cpp/class026/Code02_TreeSetAndTreeMap.cpp) | 无输入，打印 23 行固定结果 |
| 比较器 Comparator 的用法演示 | 无（PPT 配套演示） | [Code03_Comparator.cpp](../cpp/class026/Code03_Comparator.cpp) | 无输入，打印 33 行固定结果 |
| 本集测试（三个演示的期望输出 + 随机对拍） | — | [tests.cpp](../cpp/class026/tests.cpp) | 打印 `all pass (N checks)` |

> 全集都是「演示模式」：`main` 只调用 `demo(cout)`。为了能测试，我把每段演示拆成了带 `ostream&` 参数的静态函数（打印内容和顺序完全照原 `main`），`demo` 负责按原顺序拼起来。

---

## 一、Code01：哈希表（HashSet / HashMap）

### 题目描述

不做题，演示四件事：`==` 和 `equals` 的区别、`HashSet` 的增删改查、`HashMap` 的增删改查、以及「自定义对象当 key」时的行为。原 Java 的 `main` 就是一条条打印语句。

### 思路推导（按原作者的演示顺序）

1. **先分清 `==` 和 `equals`**。原注释写得很直白：

   ```java
   String str1 = new String("Hello");
   String str2 = new String("Hello");
   // false，因为不同的内存地址
   System.out.println(str1 == str2);
   // true，因为它们的值是相同的
   System.out.println(str1.equals(str2));
   ```

   两个 `new` 出来的对象不是同一个，`==` 比引用所以是 `false`；`equals` 被 `String` 重写成了按内容比，所以是 `true`。作者接着点题：`Integer/Long/Double/Float/Byte/Short/Character/Boolean/String` 这些包装类型和字符串都有这个特征——**值相同就相等，哈希也按值算**。这是它们能直接当哈希表 key 的前提。

2. **`HashSet` 的五个动作**：`add / contains / size / remove / clear`（外加 `isEmpty`）。因为 `str1` 和 `str2` 的哈希与 `equals` 都按值算，所以 `set.add(str1)` 之后 `contains("Hello")`、`contains(str2)` 都是 `true`；再 `add(str2)` 不会加进去，`size()` 仍是 1。这就是「哈希表天然去重」。

3. **`HashMap` 的对应动作**：`put / containsKey / get / remove / clear`。关键细节是原注释里这一行：

   ```java
   System.out.println(map1.get("你好") == null);
   ```

   **取不到时 Java 返回 `null`，而不是抛异常、也不会顺手把 key 塞进去**。这个语义后面移植时是个坑（C++ 的 `operator[]` 会插入）。

4. **「笔试里哈希表常被数组替代」**。作者给 `HashMap<Integer,Integer>` 放了 4 个键值对，然后立刻用 `int[] arr = new int[100]` 做同样的事：

   ```java
   arr[56] = 7285;  // 对应 map2.put(56, 7285)
   ```

   结论（原注释）：*哈希表的增、删、改、查，都可以被数组替代，前提是 key 的范围是固定的、可控的*。key 落在 `[0, 100)` 这种小范围时，数组寻址是 O(1) 且常数极小，比哈希表快得多——这是笔试里的常规操作。

5. **自定义对象当 key**。`Student` 只有 `age` 和 `name`，**没有重写 `equals` / `hashCode`**，于是 `HashMap<Student,String>` 退化成按「对象身份」判等：

   ```java
   map3.put(s1, "这是张三");
   map3.containsKey(s1);  // true
   map3.containsKey(s2);  // false —— 字段一模一样，但不是同一个对象
   map3.put(s2, "这是另一个张三");
   map3.size();           // 2
   ```

   最后 `get(s1)` 拿到「这是张三」，`get(s2)` 拿到「这是另一个张三」，两个 key 互不干扰。这就是「不重写 `equals/hashCode` 就不能按内容查」的经典演示。

### 「状态」与「转移」

本集无 DP。这里的「状态」是容器内部状态，「转移」是四个基本操作对状态的影响：

| 操作 | `HashSet` | `HashMap` | 状态变化 |
| --- | --- | --- | --- |
| 插入 | `add(x)` | `put(k, v)` | key 不存在则 size+1；存在则 Set 不变、Map 覆盖 value |
| 查询 | `contains(x)` | `containsKey(k)` / `get(k)` | 不改状态（`get` 未命中返回 `null`） |
| 删除 | `remove(x)` | `remove(k)` | 存在则 size-1，不存在则无操作 |
| 清空 | `clear()` | `clear()` | size 归 0 |

「转移」的核心不变式：**两个 key 相等（`hashCode` 相同且 `equals` 为真）就落在同一个桶、只保留一份**。所以 `size` 永远等于「不同 key 的个数」，而不是「插入次数」。

### 复杂度

- 哈希表增删改查：平均 O(1)，最坏 O(n)（全部冲突）。
- 数组替代：O(1) 寻址，但空间必须是 key 值域大小。
- 本演示的数据量是常数级，整体 O(1)。

### 易错点

- `==` 比引用、`equals` 比值——包装类型混用会出「明明一样却不相等」的 bug。
- 自定义类当 key 必须同时重写 `equals` 和 `hashCode`（只重写一个等于没写）。
- `get` 未命中的 `null` 语义，在 C++ 里必须用 `find` 模拟。

---

## 二、Code02：有序表（TreeMap / TreeSet）与堆

### 题目描述

演示 `TreeMap` 的 `containsKey / get / put / remove / firstKey / lastKey / floorKey / ceilingKey`，`TreeSet` 的排序去重与 `pollFirst`，以及默认小根堆和用比较器定制的大根堆。

### 思路推导（按原作者的演示顺序）

1. **底层是红黑树**（原注释第一行就写了）。所以它和哈希表的区别不是「能不能查」，而是**key 天然有序**：遍历是升序、能求前驱后继、单次操作 O(log n)。

2. **普通增删改查**：塞 `5,7,1,2,3,4,8` 七个 key，`containsKey(1)=true`、`containsKey(10)=false`、`get(4)="这是4"`；`put(4,"张三是4")` 覆盖旧值；`remove(4)` 之后 `get(4)==null`。这一段和 `HashMap` 用法一致，区别只在有序性。

3. **有序表独有的四个查询**，作者用注释把定义咬得很死：

   ```java
   System.out.println(treeMap.firstKey());    // 最小的 key
   System.out.println(treeMap.lastKey());     // 最大的 key
   // TreeMap中，所有的key，<= 4且最近的key是什么
   System.out.println(treeMap.floorKey(4));
   // TreeMap中，所有的key，>= 4且最近的key是什么
   System.out.println(treeMap.ceilingKey(4));
   ```

   注意此时 4 已经被 `remove` 了，剩下的 key 是 `{1,2,3,5,7,8}`，于是 `floorKey(4)=3`（≤4 中最大）、`ceilingKey(4)=5`（≥4 中最小）。这两个函数是「二分找前驱/后继」的封装，做区间贪心、离散化时极常用。

4. **`TreeSet` 的排序 + 去重**：连续 `add(3), add(3), add(4), add(4)`，`size()` 是 2；然后 `while (!set.isEmpty()) pollFirst()` 依次吐出 3、4。**`TreeSet` 用比较器判等**，比较结果为 0 就视为同一个元素——这一点和 `HashSet` 用哈希判等不同，也是后面 Code03 去重演示的伏笔。

5. **堆**：`PriorityQueue<Integer>` 默认是**小根堆**，`add` 四个数后依次 `poll` 得到 `3 3 4 4`（升序）。要**大根堆就定制比较器**：

   ```java
   PriorityQueue<Integer> heap2 = new PriorityQueue<>((a, b) -> b - a);
   ```

   `poll` 得到 `4 4 3 3`（降序）。作者一句话点透：堆只保证堆顶是「比较器意义下优先级最高」的那个，**不保证整体有序**；`PriorityQueue` 也不去重。

### 「状态」与「转移」

- 有序表的状态 = 一棵平衡 BST，不变式：**中序遍历严格升序**（`TreeMap` 的 key 唯一）。
- 插入/删除的「转移」= 红黑树的旋转与变色，对外表现为 O(log n) 且顺序不变。
- 堆的状态 = 完全二叉树，不变式：**父节点在比较器意义下不劣于子节点**。`push` 上浮、`pop` 把堆顶换到末尾再下沉，都是 O(log n)。
- `floorKey(q)` 的求法：`upper_bound(q)` 的前一个；`ceilingKey(q)`：`lower_bound(q)`。

### 复杂度

| 结构 | 单次操作 | 说明 |
| --- | --- | --- |
| `TreeMap` / `TreeSet` | O(log n) | 红黑树，遍历 O(n) 且有序 |
| `HashMap` / `HashSet` | 平均 O(1) | 无序 |
| `PriorityQueue` push/poll | O(log n) | 只保证堆顶最优 |
| 本演示 | O(1) 级 | 数据量固定为个位数 |

### 易错点

- `floorKey` / `ceilingKey` 在 key 不存在时也合法（这是它们存在的意义），别和 `get` 搞混。
- `TreeSet` 的「相等」由比较器决定，比较器只写一半字段就会误去重。
- 堆遍历（`for (int x : heap)`）**不是有序的**，要得到有序必须反复 `poll`。

---

## 三、Code03：比较器（Comparator）

### 题目描述

用 `Employee{company, age}` 演示：比较器的返回值语义、`Arrays.sort` 的三种写法（具名比较器 / lambda 降序 / 多关键字）、`TreeSet` 用比较器去重与「加比较避免去重」，以及 `String.compareTo` 的字典序。

### 思路推导（按原作者的演示顺序）

1. **先把比较器的语义讲透**（原注释几乎就是定义）：

   ```java
   // 任何比较器都默认
   // 如果返回负数认为o1的优先级更高
   // 如果返回正数认为o2的优先级更高
   // 不再有大小的概念，就是优先级的概念
   return o1.age - o2.age;
   ```

   这句话是本集的核心：比较器不是「返回大小」，而是**返回谁排前面**。返回负 → `o1` 在前；返回正 → `o2` 在前；返回 0 → 视为相等。所以 `o1.age - o2.age` 是年龄升序，`o2.age - o1.age` 是年龄降序。

2. **`Arrays.sort` 三种写法**，结果都打印出来：

   - 具名比较器 `new EmployeeComparator()`：年龄升序 → `19,23,27,35,55,60`；
   - lambda `(a, b) -> b.age - a.age`：年龄降序 → `60,55,35,27,23,19`；
   - 多关键字 `a.company != b.company ? (a.company - b.company) : (a.age - b.age)`：**公司小的在前，公司相同年龄小的在前**。这正是「先按第一关键字，相等再看第二关键字」的标准写法。

3. **`TreeSet` 会按比较器去重**：`treeSet1` 用只比年龄的 `EmployeeComparator`，6 个人年龄各不相同，所以 `size=6`；再 `add(new Employee(2, 27))`，年龄 27 已存在 → 比较结果为 0 → **不去重都难，size 仍是 6**。

4. **不想去重就加比较维度**。原注释：

   ```java
   // 如果不想去重，就需要增加更多的比较
   // 比如对象的内存地址、或者如果对象有数组下标之类的独特信息
   TreeSet<Employee> treeSet2 = new TreeSet<>((a, b) -> a.company != b.company ? (a.company - b.company)
           : a.age != b.age ? (a.age - b.age) : a.toString().compareTo(b.toString()));
   ```

   公司、年龄都比完还相等时，再用 `toString()` 比——而 Java 默认的 `toString()` 带 `identityHashCode`，等于**拿对象身份兜底**。于是同字段的新对象不再被判等，`size` 从 6 变 7。这就是「靠比较器制造唯一性」的技巧。

5. **字典序**：`"abcde".compareTo("ks")` 是 `-10`（`'a'-'k' = 97-107`），反过来是 `10`。Java 的 `compareTo` 返回的是**第一个不同字符的差值**（前缀相同则返回长度差），不只是「负数/正数」——移植时要还原这个数值。

### 「状态」与「转移」

- 比较器本身无状态，它定义的是一个**全序关系**；`sort` / `TreeSet` / `PriorityQueue` 都只依赖这个全序。
- 合法比较器必须满足：自反（`cmp(a,a)=0`）、反对称（`cmp(a,b)` 与 `cmp(b,a)` 异号）、传递。写成 `a.age - b.age` 时要注意**别溢出**（本节年龄最大 60，安全；真实数据要用 `<` 比较）。
- 「去重与否」= 比较器把两个对象判成 0 与否，这是本节唯一的「状态转移」开关。

### 复杂度

- `Arrays.sort`（对象数组，TimSort）：O(n log n)，稳定。
- `TreeSet` 插入：O(log n)，判等 O(1) 次比较。
- `compareTo`：O(min(len1, len2))。
- 本演示 n=6，可视为 O(1)。

### 易错点

- 比较器写成 `return o1.age - o2.age;` 在数值范围大时会整型溢出，导致排序结果错乱（Java 的 `Integer.compare` 和 C++ 的 `<` 没这个问题）。
- `TreeSet` 判等只看比较器，和 `equals` 无关；`HashSet` 判等只看 `hashCode/equals`，和比较器无关。
- 降序不要写反：`(a,b) -> b.age - a.age` 是降序，不是升序。

---

## C++ 移植要点

1. **`==` 的语义反了**。Java 的 `String ==` 比引用，C++ 的 `std::string ==` 比值。为了保住原演示「先打印 `false` 再打印 `true`」的教学效果，C++ 版取两个对象的地址来比引用：

   ```cpp
   const string* ref1 = &str1;
   const string* ref2 = &str2;
   os << (ref1 == ref2) << '\n';   // false，不同的内存地址
   os << (str1 == str2) << '\n';   // true，值相同
   ```

2. **`get` 未命中的 `null`**。C++ 的 `map::operator[]` / `unordered_map::operator[]` **会顺手插入一个默认值**，直接写 `map1["你好"] == null` 既编译不过、又会污染容器。必须用 `find(...) == end()` 判断，取值用 `at()`。

3. **自定义对象当 key**。Java 不重写 `equals/hashCode` 就按对象身份判等；C++ 没有「默认按地址判等」的 map key 语义，所以直接把 key 声明成指针：

   ```cpp
   unordered_map<const Student*, string> map3;
   ```

   `unordered_map` 对指针默认就是按地址哈希、按地址判等，和 Java 的行为一一对应。

4. **`TreeMap` → `std::map`，`TreeSet` → `std::set`**，都是红黑树，`begin()` 最小、`rbegin()` 最大。`floorKey/ceilingKey` 没有现成 API，要自己写：

   ```cpp
   auto it = treeMap.upper_bound(key);
   if (it == treeMap.begin()) return false;
   ans = prev(it)->first;          // floorKey
   ```

   `ceilingKey` 就是 `lower_bound(key)`。返回 `bool` 是为了覆盖「不存在」的情况（Java 返回 `null`，这里用出参 + 返回值表达）。

5. **`TreeSet.pollFirst()` → `*s.begin()` 再 `erase(s.begin())`**。`TreeSet.isEmpty()` → `empty()`，`size()` 同名。

6. **堆的比较器方向要翻符号**。这是最容易错的地方：
   - Java：`comp(a,b) < 0` 表示 `a` 优先级更高、先出。
   - C++：`comp(a,b) == true` 表示 `a` 排在 `b` **后面**（`priority_queue` 的堆顶是「不小于任何元素」的那个）。
   - 所以 Java 的 `(a,b) -> b - a`（大根堆）对应 C++ 的 `return a < b;`（即 `std::less`），而不是 `a > b`。C++ 默认 `priority_queue<int>` 本身就是大根堆，`priority_queue<int, vector<int>, greater<int>>` 才是小根堆（对应 Java 默认）。

7. **`toString()` 兜底 → 对象地址**。Java 默认 `toString()` 含 `identityHashCode`，等价于对象身份；C++ 里用 `std::less<const Employee*>()` 比较地址来模拟。用 `set<const Employee*>` 而不是 `set<Employee>`，否则 set 内部存的是副本，地址会变。

8. **`compareTo` 的返回值**。`std::string::compare` 标准只保证「负/零/正」，不保证等于字符差值（libstdc++ 恰好返回差值，但不可依赖）。所以写了一个 `javaCompareTo`：逐字符比，返回第一个不同字符的 unsigned char 差值，前缀相同返回长度差，数值与 Java 一致（`-10 / 10`）。

9. **`-Wall` 警告**。`int arr[100]` 只赋值不读取会触发 `-Wunused-but-set-variable`；加一句 `(void)arr;` 消掉，并在注释里说明这是 C++ 特有、Java 不需要。

10. **`bool` 的输出**。Java 打印 `true/false`，C++ 的 `ostream << bool` 默认打印 `1/0`，所以每个演示函数开头都 `os << boolalpha;`。

---

## 正确性验证

`tests.cpp` 用 `#define NO_MAIN` 把三个 cpp 全部 include 进来，共跑了 **226339 次断言**，全部通过，输出 `all pass`。具体检查项：

1. **整段输出对齐 Java**：把每个 `demo(os)` 的输出重定向到 `ostringstream`，与手写的「Java 应打印内容」逐字节比较（Code01 20 行、Code02 23 行、Code03 33 行），任何一行不一致都打印 diff 并失败。
2. **哈希表 vs 数组**（随机 500 组）：随机 1~100 个 `(key∈[0,100), value)` 写进 `unordered_map` 和 `int[100]`，逐个 key 核对「是否存在」与「取值」完全一致——验证「key 范围可控时数组可替代哈希表」。
3. **自定义对象当 key**：两个字段相同的 `Student`，一个能查到、一个查不到，各自 `put` 后 `size==2`，覆盖 value 不改 `size`。
4. **`floorKey/ceilingKey` 暴力对拍**（随机 500 张表 × 61 个查询）：表大小 0~19（含空表）、key 取 `[-25,24]` 含负数，用 O(n) 扫全部 key 求「≤q 的最大」「≥q 的最小」，与 `upper_bound/lower_bound` 实现比较存在性和取值；同时校验中序遍历升序。
5. **堆序对拍**（随机 300 组、每组 0~199 个数）：小根堆弹出序列必须等于 `sort` 升序；定制比较器的大根堆弹出序列必须等于降序——覆盖空堆和重复元素。
6. **三种比较器排序**（随机 500 组、每组 1~50 人）：年龄升序、年龄降序、公司升序+年龄升序，分别校验相邻元素满足对应不等式；再核对排序前后元素多重集合不变（不丢不重）。
7. **`TreeSet` 去重**（随机 300 组、0~59 人）：只比年龄时 `size == 不同年龄个数`；塞入同年龄新对象 size 不变；全比较器（公司、年龄、地址）时 `size == n`，塞入同字段新对象 size 变 `n+1`。
8. **字典序**：固定 5 个用例（含前缀、相同串），再随机 5000 对长度 0~5 的小写串，核对 `javaCompareTo` 与 `std::string::compare` 符号一致、不同串不为 0。

边界覆盖：空表/空堆/空集合（n=0）、单元素、全相同元素、负数 key、重复 key 覆盖、超长重复插入。

---

## 本集小结

- 哈希表 O(1) 但无序、按 `hashCode+equals` 判等；有序表 O(log n) 但能求前驱后继（`floorKey/ceilingKey`）、按比较器判等；堆只保证堆顶最优，不去重。
- **判等的规则决定了去重行为**：`HashSet` 看 `equals`，`TreeSet` 看比较器返回 0。想不去重，就得让比较器在所有业务字段相同时仍能区分（Java 用 `toString` 的身份哈希，C++ 用对象地址）。
- **比较器的本质是优先级，不是大小**：返回负数 `o1` 在前。C++ 的 `compare` 谓词方向与 Java 相反（`true` 表示排在后面），移植堆和 `set` 时务必翻符号。
- 笔试里 key 值域固定且小的时候，数组替代哈希表是最常见的手速优化；`floorKey/ceilingKey` 是 C++ 里需要自己用 `upper_bound/lower_bound` 拼出来的两个必备工具。
- C++ 移植最需要小心的是**语义差**而不是语法：`==` 比引用还是比值、`operator[]` 会不会插入、`bool` 打印成 `1/0`、`compareTo` 的返回值不是随便一个负数。