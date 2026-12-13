# 100【扩展】KMP算法原理和代码详解

> 视频：[算法讲解100（B站 · 左程云）](https://www.bilibili.com/video/BV19Q4y1c7ko)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 快速幂、逆元容斥、KMP、AC 自动机、Manacher、字符串哈希，蓝桥 A 组国赛和研究生组常见

**本集解决什么**：在 `s1` 里找 `s2` 第一次出现的位置，暴力是每个起点比一遍 O(n·m)。KMP 用 `next` 数组记住「已经比过的部分里，哪一段同时是模式串的前缀」，失配时只退模式串、不退主串，压到 O(n+m)。本集是原理与模版那一期：**next 的定义 → 匹配为什么能加速 → next 怎么快速生成 → 为什么是线性**；下一期 [101](../notes/class101.html) 才是 KMP 相关题目。

**先学什么**：PPT 第 1 页写的前置知识是「**无**」。作者在课上的定位是「**理解 next 数组的定义，定义是一切的关键**」，所以本集不需要别的字符串算法打底。第二题用到二叉树和先序序列化，那块在 [036 二叉树高频题目-上](../notes/class036.html) 里讲过；序列化到底要不要带空标记，是这题唯一真正的坑。

## 题目目录

- [next 数组：定义是一切的关键](#p1)
- [Code01：KMP 模版（LeetCode 28）](#p2)
- [Code02 方法 1：暴力递归判断子树（LeetCode 572）](#p3)
- [Code02 方法 2：先序序列化 + KMP（O(n+m)）](#p4)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_KMP.cpp](../cpp/class100/Code01_KMP.cpp) | [LeetCode 28](https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/) | LeetCode；`strStr` / `kmp` / `nextArray`，补了手测 main |
| [Code02_SubtreeOfAnotherTree.cpp](../cpp/class100/Code02_SubtreeOfAnotherTree.cpp) | [LeetCode 572](https://leetcode.cn/problems/subtree-of-another-tree/) | LeetCode；暴力 O(n·m) 与序列化+KMP O(n+m) 两版 |
| [tests.cpp](../cpp/class100/tests.cpp) | — | `#define NO_MAIN` 后 include 全部，两组对拍 |

---

## 一、next 数组：定义是一切的关键

**关键观察**：`next[i]` 的定义是——模式串长度为 `i` 的前缀 `s[0..i-1]` 的「**最长相等真前缀与真后缀**」的长度（border 长度）。换成动作语言：主串和模式串在 `y` 处失配时，`s[0..y-1]` 这一段已经确认和主串对上，那么把它**往右错开 `y - next[y]` 位**，前缀部分仍然对得上，不用重比。所以失配时令 `y = next[y]` 就够了。

两个哨兵让代码不用特判：`next[0] = -1`（位置 0 没有真前缀，人为标记）、`next[1] = 0`（长度 1 的前缀没有真前缀）。有效信息从下标 2 开始，所以 `m == 1` 必须单独返回 `{-1}`。

**关键一步**：三段代码几乎同构，都是「相等就一起走，不等就用 next 退」：

```
匹配：s1[x] == s2[y]          -> x++, y++
      s1[x] != s2[y]，y > 0   -> y = next[y]
      s1[x] != s2[y]，y == 0  -> x++

求 next：s[i-1] == s[cn]        -> next[i++] = ++cn
        s[i-1] != s[cn]，cn > 0 -> cn = next[cn]
        否则                    -> next[i++] = 0
```

**匹配的两个加速核心**：① `x` 永不回退——暴力在失配后要退回本轮起点下一位，KMP 一次都不退；② 跳的是 `y`，省的是「已确认相等的那段前缀」，`next[y]` 恰好是「既是模式串前缀、又是这段后缀」的最长长度。

**生成的一个核心**：`s[i-1] != s[cn]` 时执行 `cn = next[cn]`，退到**次长 border** 继续试，而不是从 0 重来。这一个动作和主流程的 `y = next[y]` 是同一件事。

**边界与易错**：

- `next[0] = -1` 是哨兵，**不能**在匹配里当下标用；`y == 0` 失配必须单独走 `x++`。
- `m == 1` 的特判不能省，否则 `next[1] = 0` 越界。
- `next[i++] = ++cn` 这一句的求值顺序（先自增 `cn`、赋值、再 `i++`）不能拆开写反。
- 求 next 时比较的是 `s[i-1]` 和 `s[cn]`，写成 `s[i]` 就错一位。
- 返回的是**最左**起点：循环条件是 `x < n && y < m`，必须让 `y` 走满 `m`，答案是 `x - y`。

**自测**：手算 `s2 = "aabaaf"` 的 next 数组应得 `[-1, 0, 1, 0, 1, 2]`（长度 3 的前缀 `aab` 最长相等前后缀是 `a`，长度 5 的 `aabaa` 是 `aa`）；再拿 `s1 = "aabaabaaf"` 去对，第一次命中在 3。**本次已运行**：cpp 手测 main 的第 3 行就是 `3`，tests 里 3937 组穷举对拍独立暴力。

**复杂度**：为什么是 O(n)：`x` 单调增，最多 n 步；`y` 只在 `x++` 时加 1，每次 `y = next[y]` 都严格变小，所以回退总次数不超过 `y` 的增长总量，也就是 O(n)。next 的生成是同一个势能论证，O(m)。合计 O(n+m)，空间 O(m)。

---

## 二、Code01：KMP 模版（LeetCode 28）

**题目**：给主串 `s1`、模式串 `s2`，返回 `s2` 在 `s1` 中第一次出现的起始下标，不存在返回 -1。

**关键观察**：原版 `strStr` 的第一行是注释掉的 `return s1.indexOf(s2);`——那正是暴力解（Java 内部用的是优化过的算法，但语义上是「找子串」）。保留它当对照，本集要写的是 `kmp(char[], char[])`。

**关键一步**：先 `O(m)` 建 `next`，再 `O(n)` 扫一遍主串。C++ 版把 `char[]` 换成 `const string&`，`s1[x]` 语义不变，还省掉每次调用都拷贝字符数组。

**边界与易错**：

- `m == 0` 时原版会写 `next[1]` 越界（Java 抛 `ArrayIndexOutOfBoundsException`，C++ 是 UB）；C++ 版补了 `if (m == 0) return 0;`。LeetCode 保证 `needle` 非空，所以原版没暴露这个隐患。
- 空主串返回 -1，不是 0（除非模式串也空）。
- 模式串比主串长：直接 -1，`while` 条件自然退出。

**自测**（**本次已运行**）：cpp 补的手测 main 打印 `0 / -1 / 3 / -1`，对应 `("sadbutsad","sad")`、`("leetcode","leeto")`、`("aabaabaaf","aabaaf")`、`("aaaaa","bba")`。tests 里与独立暴力实现对拍：`{a,b}` 上长度 0..6 × 0..4 **全穷举**（127 × 31 = 3937 组），再加 30000 组随机（字母表 2/3/26，`len1 ≤ 40`、`len2 ≤ 10`，含空串）；另有大边界：`n = m = 1e4` 全 `a` 对 `9999 个 a + b`（最坏失配，验证 `x` 不回退）、两个相同的 1e4 串、答案在末尾（下标 9998）。

**复杂度**：时间 O(n + m)，空间 O(m)（next 数组）。

---

## 三、Code02 方法 1：暴力递归判断子树（LeetCode 572）

**题目**：给两棵二叉树 `root`、`subRoot`，判断 `root` 中是否有与 `subRoot` 结构和值都相同的子树。`root` 节点数 ≤ 2000，`subRoot` ≤ 1000。

**关键观察**：把「子树」翻译成动作——**枚举 `root` 的每个节点当子树根，和 `subRoot` 整树比一遍**。所以外壳是 `same(t1, t2) || isSubtree(t1.left, t2) || isSubtree(t1.right, t2)`，`same` 是同步递归比较两棵树。

**关键一步**：`same(a, b)` 三分类——都空返回 true，都非空则 `a.val == b.val && same(a.left,b.left) && same(a.right,b.right)`，一空一非空返回 false。外壳开头的 `if (t1 != null && t2 != null) ... return t2 == null;` 是**空树语义兜底**：空树是任何树的子树（true），空主树装不下非空子树（false）。

**边界与易错**：

- LeetCode 保证 `subRoot` 至少 1 个节点，所以 `t2 == null` 这条分支判题时走不到，但保留语义才完整（自测里专门验了）。
- 复杂度是 O(n·m)：主树每个节点都做一次 `same`，最坏（同值树）每次都要比很深。这正是方法 2 存在的理由。
- 递归深度 = 树高。LeetCode 上限 2000 节点，最坏 2000 层，Windows 默认栈够；若节点数开到 1e5 的单链要改迭代。

**自测**（**本次已运行**）：手测 main 前两行 `true / true`（`root = [3,4,5,1,2]`、`subRoot = [4,1,2]`）。tests 里 4000 组随机形状（值域 2~3 种、`n1 ≤ 25`、`n2 ≤ 8`）与独立暴力 `isSubtreeRef` 对拍；每轮再随机取 `t1` 中某节点的深拷贝当 `t2`，必须判 true；空树语义三种情形（两空、空 subRoot、空主树）都查。

**复杂度**：时间 O(n·m)，空间 O(h)（递归栈，h 为树高）。

---

## 四、Code02 方法 2：先序序列化 + KMP（O(n+m)）

**关键观察**：把「树包含」降成「串包含」——对两棵树做**先序遍历序列化**，`t2` 是 `t1` 的子树当且仅当 `t2` 的序列是 `t1` 序列的**连续子串**，于是用上一节的 KMP 在 O(n+m) 里判定。

**关键一步**：**序列化必须把空指针也写进去**。原版 Java 的 `serial` 遇到 `head == null` 时 `path.add(null)`；C++ 的 `vector<string>` 放不了 null，改用哨兵 `"#"`，并单独写 `isEqual`（两个 `"#"` 相等、`"#"` 与任何值不等）。

为什么必须带空标记：只写节点值时，同一段值序列可能对应完全不同的树形，会**假阳性**；带上空标记后，「遇到值就往下递归、遇到空标记就回退」的解析是唯一的，所以「`t2` 的序列在 `t1` 的序列里出现」⟺「`t1` 某个位置恰好长着 `t2` 这棵树」。

反例（tests 固定跑）：`t1 = [1,2,3]`（2 是左孩子、无孩子），`t2 = [2,null,3]`。值序列 `[1,2,3]` 含 `[2,3]`，但 `t1` 里的 2 没有右孩子。带空标记后 `t1 = [1,2,#,#,3,#,#]`、`t2 = [2,#,3,#,#]`，KMP 找不到，正确返回 false。

**边界与易错**：

- 漏空标记 → 假阳性，这是本题唯一真正的坑。
- `m == 1` 的 next 特判同样要保留；`serial` 里节点值用 `to_string` 生成 `"123"`/`"-7"`，永远不等于 `"#"`，哨兵安全——但**若节点值换成字符串**就不能再用 `"#"` 当哨兵。
- `isSubtree2` 的空树早返回要放在序列化之前。
- 序列化用 `int` 值转字符串，连续两个值可能拼出歧义？不会——token 是一个个独立字符串放进 vector，KMP 比的是 token 而不是字符。

**自测**（**本次已运行**）：手测 main 后两行 `false / false`（给 `t1` 的 2 加了左孩子 0 之后 `[4,1,2]` 不再是它的子树）。tests 在方法 1 那批 4000 组随机上用暴力交叉验证 `isSubtree2`，专门覆盖「值相同但结构不同」；另有假阳性陷阱组（`[1,2,3]` vs `[2,null,3]` 必须 false，补上左孩子 4 后必须 true）、2000 节点单链 vs 1000 节点同值链（true）、末位值不同（false）、100 节点同值左斜链 vs 3 节点满二叉树（false，同值不同结构）。

**复杂度**：序列化 O(n + m)，KMP 匹配 O(n + m)，空间 O(n + m)（两条 token 流 + next 数组）。

---

## Java 与 C++ 差异

| 点 | Java 版 | C++ 版 | 说明 |
| --- | --- | --- | --- |
| 字符串入参 | `char[] s1, char[] s2` | `const string& s1, const string& s2` | 避免每次调用拷贝字符数组 |
| 序列容器 | `ArrayList<String>`（能放 null） | `vector<string>` + 哨兵 `"#"` | C++ 容器不能放 null |
| 空指针比较 | `isEqual` 里判 `a == null && b == null` | 判 `a == "#" && b == "#"` | 语义完全复刻 |
| 空模式串 | 未处理（`next[1]` 越界，LeetCode 保证非空） | 补 `if (m == 0) return 0;` | 修正点，原文注释里已标 |
| next 数组 | `new int[m]` | `vector<int>(m)` | `m == 1` 特判两版都留 |
| 常量 | 无 | `inline static const string NIL = "#";` | C++17 静态成员免类外定义 |
| 提交方式 | LeetCode 只留方法，`TreeNode` 用题面给的 | `#ifndef NO_MAIN` 包住手测 main，类名保留，提交时改 `Solution` | — |

<details>
<summary>编译、自测与验证记录（点开）</summary>

**环境**：Windows + w64devkit g++，`-std=c++17 -O2 -Wall`，TMP 指到 `tmpdir/tmp`。

**编译**（2 个实现 + tests，全部 0 错误 0 警告）：

```
OK   Code01_KMP.cpp
OK   Code02_SubtreeOfAnotherTree.cpp
OK   tests.cpp
```

**手测 main 真实输出**（本次已运行）：

```
Code01_KMP：
0        <- strStr("sadbutsad", "sad")
-1       <- strStr("leetcode", "leeto")
3        <- strStr("aabaabaaf", "aabaaf")
-1       <- strStr("aaaaa", "bba")

Code02_SubtreeOfAnotherTree：
true     <- isSubtree([3,4,5,1,2], [4,1,2])
true     <- isSubtree2 同一组
false    <- 给 2 加左孩子 0 之后，isSubtree
false    <- isSubtree2 同一组
```

**tests.cpp 覆盖与结果**（本次已运行）：

```
[Code01_KMP] ok
[Code02_SubtreeOfAnotherTree] ok
all pass
```

| 模块 | 检查内容 |
| --- | --- |
| Code01 全穷举 | `{a,b}` 上长度 0..6 × 0..4 全枚举（3937 组）对拍独立暴力 `naiveStrStr` |
| Code01 随机 | 30000 组随机（字母表 2/3/26，`len1 ≤ 40`、`len2 ≤ 10`，含空串），随机组同时用 `std::string::find` 交叉验证暴力参照本身 |
| Code01 大边界 | `n = m = 1e4` 全 `a` 对 `9999 个 a + b`；两个相同 1e4 串；`5000a+ab` vs `5000a+ac`；模式串比主串长；答案在下标 9998；单字符；空模式串 / 双空串 |
| Code02 方法 1 | 4000 组随机形状（值域 2~3 种、`n1 ≤ 25`、`n2 ≤ 8`）对拍独立暴力 `isSubtreeRef`；随机节点的深拷贝当 `t2` 必须 true |
| Code02 方法 2 | 同一批 4000 组上对拍 `isSubtree2`，覆盖「值相同结构不同」 |
| Code02 空树语义 | 两空 true；空 `subRoot` true；空主树 + 非空 `subRoot` false（两个方法都查） |
| Code02 假阳性陷阱 | `t1=[1,2,3]`、`t2=[2,null,3]` 必须 false；补左孩子 4 后必须 true |
| Code02 大边界 | 2000 节点单链 vs 1000 节点同值链（true）；末位值不同（false）；2000 链自我匹配（true）；100 节点同值左斜链 vs 3 节点满二叉树（false） |

**待核实**：

- `m == 0` 的处理是 C++ 版补的（原版会越界），LeetCode 题面保证 `needle` 非空，不影响判题；是否保留取决于「严格复刻原版」的取舍。
- LeetCode 572 的节点上限（root ≤ 2000、subRoot ≤ 1000）按当前题面，若题面改过需复核。

**是否需改 cpp**：本集 3 个文件全部编译通过、手测 main 输出符合预期、两组对拍全过，**不需要改**。

</details>
