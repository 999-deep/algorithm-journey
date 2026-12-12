# 044【必备】前缀树原理和代码详解

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

本集两个文件，讲的是同一个结构的两条实现路线：

- `Code01_TrieTree`：**用类描述**的前缀树，LeetCode 1804（实现前缀树 II）。里面又分两版——`Trie1` 的路是 `TrieNode[26]` 数组，`Trie2` 的路是 `HashMap`。作者的评语是「不推荐！」。
- `Code02_TrieTree`：**固定数组**实现的前缀树，牛客 ACM 模式，`tree[MAXN][26]` 静态分配、节点用 `int` 编号。作者的评语是「空间使用是静态的。推荐！」。

两个文件用的计数方式完全一样：每个节点挂 `pass` 和 `end` 两个数，靠这两个数回答「这个单词出现了几次」和「多少单词以它做前缀」。差别只在「路」怎么存、节点怎么分配。

题目标题取自 PPT 文件名 `算法讲解044【必备】前缀树原理和代码详解.pptx`。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 实现前缀树 II（插入/删除/查词/查前缀，两版：数组路、哈希路） | LeetCode 1804 | [Code01_TrieTree.cpp](../cpp/class044/Code01_TrieTree.cpp) | LeetCode 接口类（无输入）；cpp 里保留一个最小自测 `main`，打印 8 行计数 |
| 前缀树（插入/删除/查词/查前缀） | 牛客 `7f8a8553ddbf4eaab749ec988726702b` | [Code02_TrieTree.cpp](../cpp/class044/Code02_TrieTree.cpp) | 多组：第一行 `m`，随后 `m` 行 `op word`；`op=3` 输出 `YES`/`NO`，`op=4` 输出前缀单词数 |
| 本集对拍/边界测试 | — | [tests.cpp](../cpp/class044/tests.cpp) | 随机对拍 + 穷举 + 15 万长度边界，输出 `all pass` |

类名 `Code01_TrieTree` / `Code02_TrieTree`，内部类 `Trie1` / `Trie2` / `TrieNode`，方法名 `insert` / `erase` / `countWordsEqualTo` / `countWordsStartingWith` / `build` / `search` / `prefixNumber` / `clear`，字段名 `pass` / `end` / `nexts` / `root` / `tree` / `cnt` / `MAXN`，以及全部中文注释都按原 java 保留。

**LeetCode 模式**：提交时把 `Trie1`（或 `Trie2`）改名为 `Trie` 即可，构造方法对应 `Trie()`。原注释已写明。文件里同时存在两版，是因为本集要对比，不是为了交同一道题。

---

## 一、前缀树到底在存什么

### 题目描述

维护一个字符串集合，支持四种操作：

| 操作 | 含义 |
| --- | --- |
| `insert(word)` | 插入一次 `word`（可重复插入同一个词） |
| `erase(word)` | 如果 `word` 在集合里，删掉**一次**；不在就什么也不做 |
| `countWordsEqualTo(word)` | 返回 `word` 出现了几次 |
| `countWordsStartingWith(pre)` | 返回有多少单词以 `pre` 为前缀 |

LeetCode 1804 的范围：`1 <= word.length, prefix.length <= 2000`，只含小写字母，调用次数至多 `3 * 10^4`——单次操作 `O(L)` 绰绰有余，重点在结构而不是常数。

### 思路推导（保留原作者顺序）

#### 第一步：把「前缀」变成「路径」

前缀树的核心观察只有一句：**两个单词共享前缀，就共享从根出发的那一段路**。

- 每条边代表一个字符，从根走到某个节点，路上经过的字符拼起来就是一个前缀；
- 节点不代表字符，代表「走到这里为止的那个前缀」；
- 于是「多少单词以 `pre` 为前缀」= 从根沿 `pre` 走到底，看那个节点上挂了多少个单词。

原作者先用 `class TrieNode { int pass; int end; TrieNode[] nexts; }` 把这件事写出来，`nexts` 就是「26 条可能的出路」。

#### 第二步：`pass` 和 `end` 各管一件事

```cpp
// insert 的骨架
TrieNode* node = root;
node->pass++;
for (int i = 0, path; i < (int) word.length(); i++) {
    path = word[i] - 'a';              // 由字符，对应成走向哪条路
    if (node->nexts[path] == nullptr) node->nexts[path] = new TrieNode();
    node = node->nexts[path];
    node->pass++;
}
node->end++;
```

- `end`：有多少个单词**恰好在这里结束**。走到 `word` 末尾返回 `end`，就是 `countWordsEqualTo`。
- `pass`：有多少个单词**经过这里**，也就是有多少单词以「根到这里的路径」为前缀。走到 `pre` 末尾返回 `pass`，就是 `countWordsStartingWith`。

两者都不是「子树里有多少节点」，而是「有多少个单词的插入经过了它」——所以重复插入同一个词会让沿路 `pass` 和叶子的 `end` 一起加，这正是「出现次数」的语义。

`insert` 要先把 `root.pass++` 再进循环，是因为空串也算「经过根」，这样 `countWordsStartingWith("")` 天然返回集合总单词数，是个很好用的不变量（tests.cpp 里专门核对了它）。

#### 第三步：`erase` 的剪枝为什么看 `pass` 而不是 `end`

```cpp
if (countWordsEqualTo(word) > 0) {     // 没插过就什么也不做
    TrieNode* node = root;
    node->pass--;
    for (int i = 0, path; i < (int) word.length(); i++) {
        path = word[i] - 'a';
        if (--node->nexts[path]->pass == 0) {   // 这条边下面再没有单词了
            destroy(node->nexts[path]);
            node->nexts[path] = nullptr;
            return;                              // 整棵子树废弃，提前返回
        }
        node = node->nexts[path];
    }
    node->end--;                                 // 走完全程才减 end
}
```

要点：沿路 `pass--`，**某个节点 `pass` 归零，说明它的子树里一个单词都不剩了**，整棵砍掉直接返回；只有一路都没归零，才说明 `word` 的叶子还在，最后补一个 `node->end--`。

这里不能用 `end == 0` 当剪枝条件：`app` 和 `apple` 同时存在时，`app` 节点的 `pass = 2`、`end = 1`。删掉 `apple`，沿路 `pass` 各减 1，`app` 节点变成 `pass = 1, end = 1`，不该砍；再删 `app`，`app` 节点 `--pass` 后是 1（`apple` 仍然经过它），也不该砍，最后只做 `end--` 变成 0。只有当某个节点的 `pass` 归零，才说明**它下面一个单词都不剩了**，砍掉才是安全的——剪枝看的是「还有没有单词经过」，不是「这里是不是词尾」。

Java 版这一行是 `if (--node.nexts[path].pass == 0) { node.nexts[path] = null; return; }`，先自减再判空，Java 的引用语义允许它直接丢掉子树。C++ 里不能一丢了之（会泄漏），所以移植时先 `destroy` 再置 `nullptr`，删除语义完全一致，只是多了一步回收。

#### 第四步：数组路 vs 哈希路，以及作者为什么说「不推荐」

`Trie1` 每个节点固定 `TrieNode* nexts[26]`：`path = c - 'a'`，`O(1)` 直达，但每个节点白占 26 个指针，字符集稀疏时浪费；`Trie2` 用 `unordered_map<int, TrieNode*>`，只存真实存在的边，适合字符集大的场景，代价是哈希常数和每个节点一个容器对象。

两版逻辑逐行对应，唯一区别是 `nexts[path]` 换成了 `nexts.find(path)` / `nexts[path]` / `nexts.erase(path)`。`Trie2` 的 key 用字符码（原 java 是 `word.charAt(i)` 的 `int` 值），C++ 里写成 `(unsigned char) word[i]`，避免 `char` 有符号时中文/高位字节变成负数键。

作者给「用类描述」打上「不推荐」，理由不是这两版的逻辑错，而是**每个节点都要 `new` 一次**：节点分散在堆上，指针跳转的 cache 命中率差，还要额外承担对象头和分配器开销。这就是 `Code02` 存在的理由。

---

## 二、固定数组版：把节点摊平成下标

### 题目描述

牛客那道题就是前缀树的裸题，读入 `m` 条操作（`1` 插入、`2` 删除、`3` 查是否存在、`4` 查前缀数），按格式输出。原 java 顶部注释强调「这是输入输出处理效率很高的写法」，并说明「提交时请把类名改成 `Main`」。

### 思路推导

#### 第一步：`tree[cur][path]` 代替 `nexts[path]`

```cpp
static const int MAXN = 150001;
inline static int tree[MAXN][26];   // 0 表示没有这条边，否则存孩子节点编号
inline static int end[MAXN];
inline static int pass[MAXN];
inline static int cnt;              // 已用节点编号，根固定为 1
```

- 节点不再是一个对象，而是一个**下标** `1..cnt`；
- `tree[cur][path] == 0` 等价于 java 的 `nexts[path] == null`；
- 新节点就是 `tree[cur][path] = ++cnt`，一次自增代替一次 `new`；
- 根固定 `cur = 1`，`build()` 只把 `cnt = 1`，于是「清空整棵树」变成「把计数器拨回 1」。

`insert` / `search` / `prefixNumber` 与类描述版逐行同构，只是 `node->pass` 变成 `pass[cur]`、`node->nexts[path]` 变成 `tree[cur][path]`。

#### 第二步：`delete` 把「置 null」变成「置 0」

```cpp
if (--pass[tree[cur][path]] == 0) {
    tree[cur][path] = 0;   // 断开这条边，子树里的编号以后被 ++cnt 复用
    return;
}
```

因为节点是连续编号、只靠父边可达，断开父边就等于整棵子树作废，不需要真的回收内存——下一次 `++cnt` 会重新覆盖这些槽位。这是静态数组版比指针版省事的地方。

原注释里还有一句关键的自我修正：

```cpp
// 下面这一行代码，讲课的时候没加
// 本题不会用到pass[1]的信息，所以加不加都可以，不过正确的写法是加上
pass[cur]--;
```

`pass[1]`（根的 `pass`）就是集合总单词数。不加的话 `countWordsStartingWith("")` 会偏大，虽然本题不查空前缀，但作为结构的一部分应当维护正确——这里保留了这行。

#### 第三步：多组数据的 `build` / `clear`

原 `main` 是「读到 EOF 为止，每组先 `build()`、跑完 `clear()`」。`clear()` 只清 `1..cnt` 的槽位（不是整个 `MAXN`），因为只有这些被用过：

```cpp
for (int i = 1; i <= cnt; i++) {
    memset(tree[i], 0, sizeof(tree[i]));
    end[i] = 0;
    pass[i] = 0;
}
```

`build()` 把 `cnt` 拨回 1，但不清数组，所以**必须 `clear()` 之后再 `build()` 下一组**，否则上一组的边还挂在 `tree[1]` 上。原 java 的顺序正是「`build()` → 处理 → `clear()`」，下一轮 `build()` 时数组已经是干净的。

### 复杂度

| 版本 | 单次操作时间 | 空间 |
| --- | --- | --- |
| `Trie1`（26 指针/节点） | `O(L)` | 节点数 × (26 指针 + 2 int) |
| `Trie2`（哈希边） | `O(L)` 平均 | 节点数 × (实际边数 + 2 int) |
| `Code02` 静态数组 | `O(L)` | `MAXN × 26 × 4B ≈ 15.6 MB` 固定 |

`L` 是单词长度。空间上静态数组是**一次性买断**：不管实际用了几个节点，15.6 MB 都在那里，换来的是零分配、连续内存、编号即索引。`MAXN = 150001` 的来源是原注释「如果将来增加了数据量，就改大这个值」——节点总数上限，根占 1 个，所以能容纳 15 万个字符的插入总量。

---

## 三、C++ 移植要点

1. **`delete` 是关键字**：原方法名 `delete` 不能直接用，改成 `deleteWord`，文件里已注释说明。调用处（`main` 和 `tests.cpp`）同步改名。
2. **`MAXN` 必须是编译期常量**：Java 的 `public static int MAXN = 150001;` 可以运行期改，C++ 要用它做数组维度，所以写成 `static const int MAXN = 150001;`。改数据量时改这一处即可。
3. **大数组只能放静态区**：`int tree[150001][26]` 约 15.6 MB，作为 `inline static` 成员在静态存储区，不要写成局部变量（栈会爆）。
4. **`end` 这个字段名能用**：类成员 `end` 在成员函数里优先于 `std::end`，不会歧义；但外部写 `Code02_TrieTree::end` 时也别加 `using namespace std` 的干扰写法。
5. **手动释放**：`Trie1` / `Trie2` 用 `new` 建节点，Java 有 GC、C++ 没有，所以两版都补了析构 + 递归 `destroy`；`erase` 剪枝处也先 `destroy` 再置 `nullptr`（原 java 直接置 `null`，语义等价）。
6. **输入输出**：原 java 用 `BufferedReader.readLine()` 循环到 `null`、按空格 `split`。C++ 用 `getline` + `istringstream`，保留「多组直到 EOF」的语义。注意 Windows 文本的 `\r` 要剥掉，空行跳过（原 java 遇到空行会 `NumberFormatException`，这里做了防御），`cin/cout` 关同步提速。
7. **LeetCode 模式**：`Code01` 没有标准输入，`main` 只是自测；提交时把 `Trie1` 或 `Trie2` 改名 `Trie`。`Code02` 是 ACM 模式，提交时类名改 `Main`。

---

## 四、正确性验证

`tests.cpp` 用 `#define NO_MAIN` 同时 include 两个 cpp，跑了五组检查：

1. **Code01 三方随机对拍**：`Trie1`、`Trie2` 与暴力 `map<string,int>` 对拍 20000 次随机操作（插入、删除、查词、查前缀，另加 1/4 概率查空前缀）。每步都核 `countWordsEqualTo` 和 `countWordsStartingWith`，最后核 `countWordsStartingWith("") == 剩余单词总数`。
2. **Code01 穷举**：`{a,b}` 上长度 1..4 的全部 30 个单词，每个插两次，然后对每个单词的**每一个前缀**核前缀数、核单词数；最后全部删两遍，确认三方的总数都回 0。
3. **Code02 随机对拍**：静态数组版与暴力 map 对拍 30000 次随机操作（含重复插入、删除不存在的词），并核对 `prefixNumber("")` 与 `clear()` 之后能继续复用。
4. **Code02 最大边界**：插入一条长度 150000 的全 `a` 单词，断言 `cnt == MAXN`（1 个根 + 150000 个字符节点，正好顶满）；查全串、查短一、查长一、删后查，全部正确；再 `clear()`。
5. **重复单词语义**：`ab` 插两次、`abc` 插一次，`end(ab)=2`、`prefix(ab)=3`；删一次 `ab` 后变 1/2；删掉 `abc` 再删 `ab`，前缀归 0。

编译命令与运行结果（w64devkit g++，`-std=c++17 -O2 -Wall`）：

```
g++ -std=c++17 -O2 -Wall Code01_TrieTree.cpp -o Code01_TrieTree   # 0 error 0 warning
g++ -std=c++17 -O2 -Wall Code02_TrieTree.cpp -o Code02_TrieTree   # 0 error 0 warning
g++ -std=c++17 -O2 -Wall tests.cpp -o tests                       # 0 error 0 warning
.\tests.exe
Code01 随机对拍 ok (20000 ops, 剩余单词总数 6465)
Code01 穷举 30 个单词 ok
Code02 随机对拍 ok (30000 ops)
Code02 最大边界 150000 长度 ok
Code02 重复单词 ok
all pass
```

另外单独跑了 `Code02` 的样例输入（`1 abc / 3 abc / 4 ab / 2 abc / 3 abc`）得到 `YES / 1 / NO`，与题意一致。

## 五、本集小结

前缀树只做一件事：**把「前缀相同」变成「路径相同」**，于是「查前缀」从遍历集合降到沿树走 `L` 步。它没有排序、没有哈希，靠的是共享前缀的节点复用。

两个计数器的分工值得记牢：

- `pass` 记「多少个单词经过这里」→ 回答前缀数，也是删除时剪枝的依据；
- `end` 记「多少个单词在这里结束」→ 回答单词出现次数。

实现层面，`Code01` 的类描述版是「教科书模型」：逻辑最清楚，但节点散在堆上、每个节点 26 个指针或一个哈希表。`Code02` 把节点压成下标、边压成 `tree[MAXN][26]` 的二维数组，用「0 表示无边」代替 `null`、用 `++cnt` 代替 `new`、用「父边置 0」代替 GC——这就是作者说「推荐」的原因：同样的 `O(L)`，常数小一个档，且没有内存管理负担。

代价是空间买断（15.6 MB 起）和数据量上限写死，改大小时要同时盯着 `MAXN` 和「节点总数 ≤ MAXN」这个约束。