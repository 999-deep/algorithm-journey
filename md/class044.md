# 044【必备】前缀树原理和代码详解

> 视频：[算法讲解044（B站 · 左程云）](https://www.bilibili.com/video/BV1Yu4y1Q7vR)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：把前缀树从头讲一遍，并用两种方式各写一份——**类描述（动态结构，不推荐）**和**静态数组（推荐，比赛也能用）**。代码就两个文件，但五个接口（`insert / search / prefixNumber / delete`）里的 `pass`、`end` 两个计数器和「删除时什么时候能砍枝」是全集的重点。

**先学什么**：PPT 第 1 页原话是「前置知识 : 知道什么是树结构，比如二叉树。讲解008-数据结构分类，讲解017-二叉树基本概念 / 知道为什么推荐静态数组的方式实现各种结构。讲解019-处理输入和输出-推荐静态空间的实现 / 知道哈希表怎么用。讲解026-哈希表的使用」。对应 [008 算法和数据结构简介](../notes/class008.html)、[017 二叉树及其三种序的递归实现](../notes/class017.html)、[019 算法笔试中处理输入和输出](../notes/class019.html)、[026 哈希表、有序表和比较器的用法](../notes/class026.html)。前两个给「树」，中间那个给「静态数组为什么快」，最后一个给 Code01 里 Trie2 那条哈希表路。

## 题目目录

- [前缀树的原理：一棵复用前缀的树](#p1)
- [Code01：用类描述实现前缀树（LeetCode「实现 Trie II」）](#p2)
- [Code02：用静态数组实现前缀树（牛客）](#p3)

**文件**：本集 2 个实现文件 + 1 个对拍文件。

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_TrieTree.cpp](../cpp/class044/Code01_TrieTree.cpp) | [LeetCode「实现 Trie II」](https://leetcode.cn/problems/implement-trie-ii-prefix-tree/) | LeetCode，`Trie1` 数组路 / `Trie2` 哈希路 |
| [Code02_TrieTree.cpp](../cpp/class044/Code02_TrieTree.cpp) | [牛客·前缀树](https://www.nowcoder.com/practice/7f8a8553ddbf4eaab749ec988726702b) | ACM，`1 插入 / 2 删除 / 3 查单词 / 4 查前缀` |
| [tests.cpp](../cpp/class044/tests.cpp) | — | `#define NO_MAIN` 后 include 两个实现，与暴力 `map` 对拍 |

---

## 一、前缀树的原理：一棵复用前缀的树

**关键观察**：PPT 第 1 页把定义写在了一句话里——「每个样本都从头节点开始，根据前缀字符或者前缀数字建出来的一棵大树，就是前缀树」；构造规则同样一句：「**没有路就新建节点；已经有路了，就复用节点**」。所以前缀树不是新数据结构，只是「把一批字符串的公共前缀折叠成同一段路径」的树。

PPT 给的四点评语（原话）：

- **使用场景**：需要根据**前缀信息**来查询的场景；
- **优点**：根据前缀信息选择树上的分支，可以节省大量的时间；
- **缺点**：比较浪费空间，和**总字符数量**有关，和**字符的种类**有关；
- **定制**：`pass`、`end` 等信息。

「字符种类」这一条是空间代价的来源：26 个小写字母，每个节点就要按 26 条路预留；换成中文或 Unicode，同一个节点立刻膨胀。

**两个计数器各管什么**（PPT 只写了「定制 pass、end」，这是笔记补充的语义）：

| 计数器 | 含义 | 谁查它 |
| --- | --- | --- |
| `pass` | 有多少个单词**经过**这个节点（含停在这里的） | `prefixNumber`：以该路径为前缀的单词数 |
| `end` | 有多少个单词**恰好停**在这个节点 | `search`：该单词出现几次 |

于是有个很好用的不变量：**根节点的 `pass` = 树里单词总数**，`prefixNumber("")` 就该等于它。全集所有实现对拍都用这条当总闸。

PPT 第 2 页要实现的接口（原话）：

1. `Trie()` 初始化前缀树对象。
2. `void insert(String word)` 将字符串 word 插入前缀树中。
3. `int search(String word)` 返回前缀树中字符串 word 的实例个数。
4. `int prefixNumber(String prefix)` 返回前缀树中以 prefix 为前缀的字符串个数
5. `void delete(String word)` 从前缀树中移除字符串 word。

「分别用 类描述的方式、静态数组的方式 实现」——这就是下面的 Code01 和 Code02。

**关键一步**：把「建树」和「记数」压进同一个循环——每读一个字符先看有没有路（没有就新建节点、有就复用），落到节点上 `pass++`；整个单词走完，再给最后那个节点 `end++`。建完树，`prefixNumber` 就是走到目标节点读 `pass`、`search` 就是读 `end`，不用再遍历子树。

**边界与易错**：两条都藏在 PPT 那句「缺点」里。一是空间按「总字符数量」和「字符种类」双向膨胀——每个节点要按字符种类预留路（26 个小写字母就是 26 条），换成中文或 Unicode 同一个节点立刻变大。二是 `pass` 和 `end` 别用反：`prefixNumber` 读 `pass`、`search` 读 `end`，反了就是「前缀数」和「单词数」互换；根节点 `pass` = 树里单词总数这条不变量正好拿来验。

---

## 二、Code01：用类描述实现前缀树（LeetCode「实现 Trie II」）

**题目**：实现上面五个接口，要求支持重复单词（同一个词插两次，`search` 返回 2）。原文件链接是 LeetCode 的 `implement-trie-ii-prefix-tree`。

**关键观察**：同一个结构，只差「路怎么存」。PPT 第 3 页原话：「路的可能性范围较小，用**固定数组**实现路；路的可能性范围较大，用**哈希表**实现路」。所以一份代码给出两个版本：

- `Trie1`：`TrieNode* nexts[26]`，字符 `- 'a'` 当下标，`nullptr` 表示没路。
- `Trie2`：`unordered_map<int, TrieNode*> nexts`，字符**码值**当 key，`find` 不到表示没路。

两者的 `pass / end` 逻辑一模一样。

**为什么类描述「不推荐」**：每个节点一次 `new`，指针跳一次就是一次缓存缺失，而且节点散在堆上；写得再对，常数也比静态数组大一个档次。PPT 原话就是「不推荐！虽然最常用」。

**状态与不变量**：从根走到某个节点的路径拼起来，就是这条路径代表的字符串前缀；沿路 `pass` 单调反映「有多少词共享这段前缀」。

`insert` 是唯一会 `pass++` 加到底的：**根先加，每走一步给新节点加，末尾给 `end` 加**。

**关键一步**：`erase` 里「砍枝」的判断。

```cpp
node = root;
node->pass--;
for (int i = 0, path; i < (int) word.length(); i++) {
    path = word[i] - 'a';
    if (--node->nexts[path]->pass == 0) {   // 先减，再看是不是 0
        destroy(node->nexts[path]);         // 整棵子树没了，直接回收
        node->nexts[path] = nullptr;
        return;                             // 注意：这里不执行 end--
    }
    node = node->nexts[path];
}
node->end--;
```

`pass` 减到 0 表示**这条分支下面再也没有任何单词**，整枝可以摘掉，且摘掉时不必再动 `end`——分支都没了，计数随节点一起消失。`pass` 没到 0 说明还有更长的词共享这条前缀（比如删 `apple` 时 `app` 还在），只能继续往下走、最后 `end--`。

**边界与易错**：

1. **删之前必须先查**：`if (countWordsEqualTo(word) > 0)`。没有这一句，删一个不存在的词会把沿路 `pass` 减成负数；之后真插入这个词时 `pass` 只是「减回 0」，判断分支时就会提前认为还有词，计数永久错乱。
2. `Trie2` 的 key 用**字符码值**，C++ 的 `char` 在 x86 上有符号，遇到高位字符会变负数当 key，所以统一转 `(unsigned char)`（原 java 是 `charAt(i)` 的 0..65535 码值）。
3. 空串查询：`countWordsEqualTo("")` 返回 `root->end`（应为 0），`countWordsStartingWith("")` 返回 `root->pass`（= 总数），不要特判成 0。
4. **内存管理是 C++ 补的活**：原 java 把引用置 `null` 交给 GC，C++ 必须自己 `destroy` 子树，否则每个被删的词都泄漏一截；对象析构时也要把整棵树释放掉。`tests.cpp` 里 `Trie1/Trie2` 建了两万次操作还能正常结束，靠的就是这两处。
5. `TrieNode` 的构造函数里要把 26 个指针全部置 `nullptr`（java 的 `new TrieNode[26]` 默认就是 null）。

**自测**：`insert("apple")` 两次 + `insert("app")` 一次后，`countWordsEqualTo("apple")` 应为 `2`、`countWordsStartingWith("app")` 应为 `3`；`erase("apple")` 一次后变 `1` 和 `2`。本次已运行，`Trie1`、`Trie2` 输出完全一致（`2 3 1 2` / `2 3 1 2`）。`tests.cpp` 里另有一组「删一个从没插过的词，计数不变」的随机覆盖。

**复杂度**：`insert / erase / search / prefixNumber` 都是 `O(L)`，`L` 为单词长度；`Trie1` 每节点 `O(26)` 指针（大而快），`Trie2` 每节点按实际分支数存（省空间但哈希开销大）。

---

## 三、Code02：用静态数组实现前缀树（牛客）

**题目**：ACM 模式。第一行 `m` 表示操作数，之后每行 `op word`：`1` 插入、`2` 删除、`3` 查该单词是否存在（输出 `YES/NO`）、`4` 查有多少单词以 `word` 为前缀。

**关键观察**：PPT 第 3 页原话——「静态数组的实现方式。**推荐！**不仅笔试，就连比赛也能保证使用。一切都是静态数组来实现，提交准备好够用的空间」。具体就是把「指针」换成「数组下标」：

| 动态版 | 静态版 |
| --- | --- |
| `TrieNode* nexts[26]` | `int tree[MAXN][26]`，`0` 表示没路 |
| `new TrieNode()` | `++cnt` 分配一个新下标 |
| `nullptr` | `0` |

节点 `1` 是根，`0` 恒表示「空」。全表只有三块：`tree[MAXN][26]`、`pass[MAXN]`、`end[MAXN]`。

**关键一步**：新节点分配就是一句自增。

```cpp
int cur = 1;
pass[cur]++;
for (int i = 0, path; i < (int) word.length(); i++) {
    path = word[i] - 'a';
    if (tree[cur][path] == 0) {        // 没有路
        tree[cur][path] = ++cnt;       // 当场发一个新节点号
    }
    cur = tree[cur][path];
    pass[cur]++;
}
end[cur]++;
```

**删除**和 Code01 同理砍枝，但「砍」只是把下标置 0，**节点本身不回收**：

```cpp
if (--pass[tree[cur][path]] == 0) {
    tree[cur][path] = 0;   // 断开这条路，节点号永久作废
    return;
}
```

这就是静态数组的代价：**空间按「曾经插入过的所有字符数」算，不按「当前剩多少」算**。所以 `MAXN` 必须按最坏情况（所有操作都是插入）预留，本题原常量是 `150001`。数组大小 `150001 × 26 × 4B ≈ 14.9 MB`，是 `.bss` 静态区，不进栈。

**边界与易错**：

1. `MAXN` 要够：节点数 = `1`（根）+ 所有插入单词的长度和。`tests.cpp` 里插了一条 15 万长的单词，`cnt` 正好顶到 `150001`，再多一个字符就越界。
2. 原 java 方法名是 `delete`，**C++ 里 `delete` 是关键字**，不能当函数名 → 改叫 `deleteWord`（提交时类名改 `Main`）。
3. 多测必须 `clear()`：遍历 `1..cnt` 把 26 个格子 `memset` 成 0、`pass/end` 置 0，再 `build()` 把 `cnt` 重置为 1。漏掉它，上一组数据会串到下一组。
4. `pass[1]--` 这一行「讲课的时候没加」——本题不会查空前缀，所以加不加都能过；但正确写法要加，否则 `prefixNumber("")` 会漂。
5. 路只认小写字母（`- 'a'`）。要支持大写、数字或更大的字符集，PPT 说「如果路的可能性范围较大，就用**每一位的信息**建树」——把字符映射成编号再建，下一集题目里会见到数字串的前缀树。
6. `search` 返回的是 `end[cur]`（出现次数），`prefixNumber` 返回的是 `pass[cur]`，两者别写反。

**自测**：输入

```
6
1 abc
1 abc
2 abc
3 abc
4 ab
3 abd
```

`abc` 插两次删一次 → 输出 `YES`、`1`、`NO`。本次已运行，输出与预期一致（第 2 行是「以 `ab` 为前缀的单词数 = 1」，第 3 行查不存在的 `abd`）。`tests.cpp` 另有 3 万次随机操作对拍 + 15 万长度边界 + 重复单词只删一次的场景。

**复杂度**：单次操作 `O(L)`；预处理时间 `O(1)`，空间 `O(MAXN × 26)`，`MAXN ≈ 总字符数 + 1`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 路的存储 | 原 java `TrieNode[] nexts = new TrieNode[26]`（元素默认 null）；C++ 指针数组必须在构造函数里显式全置 `nullptr` |
| 空指针 | `null` → `nullptr`；静态数组版统一用 `0` 当「空节点号」 |
| 哈希路 | `HashMap<Integer, TrieNode>` → `unordered_map<int, TrieNode*>`；`containsKey` → `find(...) == end()`，`remove` → `erase` |
| 字符码值 | java `char` 是无符号 16 位，`charAt(i)` 直接当 key 安全；C++ `char` 有符号，转 `(unsigned char)` 再当 key |
| 删除关键字 | 原 java `public void delete(String word)`；C++ `delete` 是关键字，改名 `deleteWord` |
| 内存回收 | java 置 `null` 交给 GC；C++ 必须手写 `destroy` 递归释放，析构里整棵释放 |
| 静态常量 | 原 java `public static int MAXN`（运行期可改）；C++ 当数组维度必须 `static const int MAXN`，而 `inline static int tree[MAXN][26]` 是 C++17 写法，不用类外定义 |
| 数组放哪 | 静态数组版必须写在类里当 `inline static`（或全局），写成函数局部变量 `int tree[150001][26]` 会直接上栈、当场爆栈 |
| 输入 | 原 java `BufferedReader` 逐行 + `PrintWriter`；C++ 用 `getline` + `istringstream`，注意 OJ 的 `\r\n` 要手动剥 `\r`，多组数据靠 `while (getline(...))` |
| 提交形态 | LeetCode 题把 struct 名改成 `Trie`；牛客题改成 `Main` |

数据范围：Code01 单词只含小写字母、单次操作 `O(L)`；Code02 由牛客题面给操作数 `m`，本集实现的节点上限 `MAXN = 150001`（原 java 常量，按最长 15 万字符预留）。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`Code01_TrieTree.cpp`、`Code02_TrieTree.cpp`、`tests.cpp` 逐个 `g++ -std=c++17 -O2 -Wall`，全部 0 error、0 warning。`Code02` 的 `tree[150001][26]` 是静态数组，约 14.9 MB，不进栈，**不需要** `-Wl,--stack` 参数。
- `Code01_TrieTree` main 实跑（`Trie1` 四行 + `Trie2` 四行）：

```
2
3
1
2
2
3
1
2
```

- `Code02_TrieTree` main 实跑（上面那段 6 行操作）→ `YES` / `1` / `NO`。
- `tests.cpp` 实跑：

```
Code01 随机对拍 ok (20000 ops, 剩余单词总数 6465)
Code01 穷举 30 个单词 ok
Code02 随机对拍 ok (30000 ops)
Code02 最大边界 150000 长度 ok
Code02 重复单词 ok
all pass
```

- 对拍方式：
  - Code01 用 `map<string,int>` 暴力存次数、前缀数遍历全表，和 `Trie1`、`Trie2` **三方**对拍 2 万次随机操作（含删不存在的词、空串前缀）；
  - 穷举 `{a,b}` 长度 1~4 的 30 个单词，每个插两次，再逐个前缀核对，最后全部删掉验证 `root->pass` 归 0；
  - Code02 同样与暴力对拍 3 万次，额外验证「`clear()` 之后还能继续用」；
  - 边界：一条 15 万字符的单词把 `cnt` 顶到 `MAXN`，再查、再删、再查，最后 `clear()` 复用；
  - 重复单词：`ab` 插两次、`abc` 插一次，验证 `end(ab)=2`、`prefix(ab)=3`，逐次删到 `prefix(ab)=0`。

</details>
