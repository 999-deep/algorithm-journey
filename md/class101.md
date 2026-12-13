# 101【扩展】KMP算法相关题目

> 视频：[算法讲解101（B站 · 左程云）](https://www.bilibili.com/video/BV13m41197tS)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 快速幂、逆元容斥、KMP、AC 自动机、Manacher、字符串哈希，蓝桥 A 组国赛和研究生组常见

**本集解决什么**：上一集（100）把 KMP 讲完了，这一集不推新算法，只练一件事——**把"已经匹配了 j 个字符，再来一个字符 c 能匹配到多长"这个查询塞进别的过程里**：塞进一条扫描线（题 1、2）、塞进树的 DFS（题 3）、塞进数位 dp 的状态（题 4）。把这件事抽出来就是题 4 里的 `jump(c, j)`，它靠 next 数组在均摊 O(1) 内回答。

**先学什么**：课件第 1 页原话「**前置知识：讲解084、讲解085 - 数位dp，本节课题目4需要；讲解100 - KMP算法原理和代码详解**」，并强调「求 s2 的 next 数组 O(m)，均摊 1 个位置 O(1)；匹配主流程 O(n)，均摊 s1 中 1 个位置的比对/跳转 O(1)」。对应笔记：[100 KMP算法原理和代码详解](../notes/class100.html)、[084 数位 dp - 上](../notes/class084.html)、[085 数位 dp - 下](../notes/class085.html)。题 4 的 dp 骨架就是 084/085 那套「贴着上界 / 已放开」的双状态。

## 题目目录

- [一、Code01：最短循环节的长度（洛谷 P4391）](#p1)
- [二、Code02：不停删除之后剩下的字符串（洛谷 P4824）](#p2)
- [三、Code03：二叉树中的链表（力扣 1367）](#p3)
- [四、Code04：找到所有好字符串（力扣 1397）](#p4)
- [Java 与 C++ 的差异](#java-与-c-的差异)

**文件**：[Code01_RepeatMinimumLength.cpp](../cpp/class101/Code01_RepeatMinimumLength.cpp) · [Code02_DeleteAgainAndAgain.cpp](../cpp/class101/Code02_DeleteAgainAndAgain.cpp) · [Code03_LinkedListInBinaryTree.cpp](../cpp/class101/Code03_LinkedListInBinaryTree.cpp) · [Code04_FindAllGoodStrings.cpp](../cpp/class101/Code04_FindAllGoodStrings.cpp) · 对拍 [tests.cpp](../cpp/class101/tests.cpp)（`#define NO_MAIN` 后逐个 include）

---

## 一、Code01：最短循环节的长度（洛谷 P4391）

给定串 `s`（`|s| ≤ 1e6`），它一定由某个循环节不断自我拼接而成、至少重复两次，但**最后一节可以不完整**。求最短循环节长度。

**关键观察**：循环节长度 `p` 意味着 `s[i] == s[i-p]` 对所有 `i ≥ p` 成立，也就是 `s` 只由前 `p` 个字符决定。KMP 的 `next[n]` 是 `s` 的最长 border（真前缀 = 真后缀）长度，而"最长 border"和"最小周期"是一对反义词：`p = n - next[n]`。直觉是——`next[n]` 越长，说明"后面能白拿的前缀"越多，要新造的东西就越少。

**关键一步**：

```cpp
static int compute() {
    nextArray();          // 求到 next[n]
    return n - next[n];
}
```

`nextArray` 用最朴素的两参数写法，`next[0] = -1; next[1] = 0; i = 2, cn = 0;`，循环条件是 **`i <= n`**——一定要算到 `next[n]` 这一项，这是本题的答案来源，只算到 `n-1` 就白算了。

**边界与易错**：

- 循环 `while (i <= n)` 而不是 `i < n`；`next` 数组至少要开 `n + 1`（代码里 `MAXN = 1000001` 刚好）。
- `n = 1` 时 `next[1] = 0`，返回 `1`，正确（它自己就是循环节）。
- 最后一节不完整**不影响**公式：`abcdabcdabc` 的 `next[11] = 7`（border 是 `abcdabc`），`11 - 7 = 4` 照样对。不要试图用 `n % p == 0` 之类的整除判断去修正。
- `s[i-1]` 和 `s[cn]` 的下标差一位是 KMP 的标准写法，别写成 `s[i]`（会越界读）。
- 题面保证至少重复两次，所以 `next[n] > 0`；如果拿到不重复的串，`n - next[n]` 会退化成 `n`，答案仍然"自洽"但不是本题语义。

**自测**：

```text
3
aba
-> 2        next[3] = 1，3-1 = 2
11
abcdabcdabc
-> 4        next[11] = 7，11-7 = 4（末节只有 3 个字符）
```

本次两组都跑过。第二组专抓"用长度 % 循环节 是否整除来判断"的错——`11 % 4 != 0`，但答案就是 4。

**复杂度**：`nextArray` 均摊 O(n)（`cn` 每次只增 1、失配时严格下降），空间 O(n)。

---

## 二、Code02：不停删除之后剩下的字符串（洛谷 P4824）

给定 `s1`、`s2`，反复"删掉 `s1` 中最左出现的 `s2`"，删完拼接再继续，输出最终剩下的串（`|s1| ≤ 1e6`）。

**关键观察**：删除会让后面的字符"接"到前面，接缝处可能立刻又凑出一个 `s2`，所以不能删一次重扫一遍（那是 O(n²)）。要的是一种**能回退的匹配过程**：把字符一个一个往栈里放，匹配满 `m` 个就把这 `m` 个一起弹掉。关键是弹掉之后，接下来的匹配状态从哪恢复——**从被删段之前那个字符的匹配位置 +1 恢复**，而不是从 0 重来。栈顶恰好就存着那个字符匹配到了 `s2` 的第几位，于是恢复是 O(1)。

**关键一步**：

```cpp
if (s1[x] == s2[y]) { stack1[size] = x; stack2[size] = y; size++; x++; y++; }
else if (y == 0)    { stack1[size] = x; stack2[size] = -1; size++; x++; }
else                  y = next[y];                  // 只退 y，不推进 x

if (y == m) {                                       // 匹配满，整段弹出
    size -= m;
    y = size > 0 ? (stack2[size - 1] + 1) : 0;      // 从栈顶的匹配位置接上
}
```

`stack1` 存"这个字符在原串里的下标"（最后输出就靠它），`stack2` 存"这个字符匹配到 `s2` 的第几位"，`-1` 表示"这个字符连 `s2[0]` 都对不上"。注意失配分支 `y = next[y]` **不推进 `x`**——这个字符还要拿新的 `y` 再比一次。

**边界与易错**：

- `y == m` 的判断要放在 `if/else if/else` **之后**，不能塞进第一个分支里，否则 `size -= m` 时的栈状态不对。
- 恢复 `y` 用 `stack2[size-1] + 1`，写成 `stack2[size-1]` 就少了 1，接缝处会漏配一次。
- `size == 0` 时恢复成 0（`size > 0 ? ... : 0`），少了这个三元判断会读 `stack2[-1]`。
- `s2` 长度 1 时 `nextArray(m)` 里 `i = 2 < 1` 不进循环，只要 `next[0]/next[1]` 对就不会出事；别把 `nextArray` 写成 `while (i <= m)`（`m=1` 时会写 `next[1]` 之外的东西）。
- 读入用 `getline` 两行（`cin >>` 在本机文本模式下也等价，但题面按行给，`getline` 更稳）。
- 输出时遍历的是**栈里的下标**，不是原串——直接 `cout << s1` 会把删掉的字符也打出来。

**自测**：

```text
whatthemomooofun
moo
-> whatthefun
```

要删两次（第一次删掉中间的 `moo`，拼出来的 `moo` 再删一次），专抓"删一次就收工"的错。再来一组 `aabbaa` / `abba` → `aa`：删除发生在中间、两侧都要拼接，专抓"删完不检查接缝"的错。本次两组都跑过。

**复杂度**：每个字符最多进栈一次、出栈一次，`x` 单调，`y` 只沿 next 下降，均摊 O(|s1|)；空间 O(|s1|) 两个栈。

---

## 三、Code03：二叉树中的链表（力扣 1367）

给一棵二叉树和一个链表，问树中是否存在一条**一直向下**的路径，其节点值序列恰好等于整个链表。

**关键观察**：树里每条向下路径都要试，但"每条都从链表头重头比"是 O(树节点 × 链表长)。正确的做法是把链表当成"模式串"、把树当成"文本"，把 KMP 往前推进：走到某个节点时，`i` 表示"链表的第 `i` 位还等着被匹配"，父子之间直接把这个 `i` 传下去，只在当前节点做一次"修正"，修正的均摊代价是 O(1)。

**关键一步**：

```cpp
if (i == (int) s2.size()) return true;   // 整条链表配完了
if (cur == nullptr) return false;
while (i >= 0 && cur->val != s2[i]) i = nxt[i];   // 失配沿 next 回退
return find(s2, nxt, cur->left,  i + 1)
    || find(s2, nxt, cur->right, i + 1);          // 递归两个孩子
```

`while` 出来时 `i` 要么是 -1（当前字符连 `s2[0]` 都不匹配，下一个节点从 0 重来），要么是 `s2[i] == cur->val` 的位置，所以给孩子的下标是 `i + 1`。这里不需要"成功也要跳 next"的复杂逻辑——因为目标是"存在一条完整路径"，任何一次配满就直接 `true` 返回了。

**边界与易错**：

- `i == s2.size()` 的判断要放在 `cur == nullptr` **之前**：路径结束在叶子时 `cur` 还是非空，但配满的那一刻必须立刻返回 true。
- 链表长度 1 时 `nextArray` 直接返回 `{-1}`（`int m == 1` 分支），别让它去写 `nxt[1]`。
- `i + 1` 可能等于 `m`，正好是上一条的出口，不需要额外截断。
- 空树（`root == nullptr`）返回 false；链表非空时不会误判 true。
- 递归深度 = 树高，LeetCode 这题树节点 ≤ 2500，递归没问题；但如果自己在 OJ 上遇到 1e5 深的链，就得改显式栈。
- 提交 LeetCode 时删掉文件里的 `ListNode` / `TreeNode` 定义、类名改 `Solution`，只留 `isSubPath`。

**自测**：

```text
树 [1,4,4,null,2,2,null,1,null,6,8,null,null,null,null,1,3]
链表 4->2->8   -> true      文件里手测 main 就是这个
同一棵树，链表 4->2->9 -> false
```

两个都跑过。第二个专抓"只比对了前缀、没要求整条链表"的错（`4->2` 是能对上的，但 `9` 对不上，答案必须是 false）。

**复杂度**：每个树节点访问一次，`while` 的均摊代价 O(1)（`i` 每层最多加 1，回退总量受限于增量），总 O(树节点数 + 链表长)，空间 O(树高) 递归栈。

---

## 四、Code04：找到所有好字符串（力扣 1397）

给长度都为 `n` 的 `s1`、`s2` 和串 `evil`，好字符串 = 长度为 `n`、字典序 `∈ [s1, s2]`、且**不含** `evil` 作为子串。返回好字符串个数，模 `1e9+7`。

**关键观察**：两个正交的约束——"范围"用数位 dp 的 `free` 位管（贴着上界 / 已放开），"不含 `evil`"用 KMP 的匹配位置 `j` 管。`j` 的含义是"当前已选出的串，其最长后缀恰好是 `evil` 的前 `j` 个字符"。范围是闭区间，用前缀和相减：`f(s2) - f(s1)`，再**把 `s1` 自己补回来**（如果 `s1` 本身不含 `evil`）。

**关键一步**：

```cpp
static int jump(char pick, const char *e, int j) {   // 均摊 O(1)
    while (j >= 0 && pick != e[j]) j = next[j];
    return j;
}
// f 的转移
ans += f(i + 1, jump(pick, e, j) + 1, free == 0 && pick == cur ? 0 : 1);
```

`jump` 返回"接上 `pick` 之后，与原 `evil` 前缀匹配到第几位"（-1 表示一位都不匹配），所以下一层传给 dp 的是 `jump(...) + 1`——`+1` 是因为"当前字符也已经匹配上了"。出口两个：`j == m` 说明整条 `evil` 已经出现，返回 0；`i == n` 且没出现，返回 1（一种合法决策）。

```cpp
int ans = f(s2, ...);        // <= s2 的好串
clear(n, m);                 // 必须重清，两次 f 的 dp 不能混用
ans = (ans - f(s1, ...) + MOD) % MOD;
if (kmp(s1, e, n, m) == -1) ans = (ans + 1) % MOD;   // 把 s1 自己补回来
```

**边界与易错**：

- **两次 `f` 之间必须 `clear`**：`f(s2)` 的记忆化结果依赖"上界是 `s2`"，直接复用给 `f(s1)` 会给出错误答案，而且错得很隐蔽。
- **`+1` 补回 `s1`**：`f(s2) - f(s1)` 把 `s1` 减掉了，`s1` 是闭区间端点；忘了这一步，本题样例 1 会输出 50 而不是 51。
- `m = 1` 时 `next[1] = 0` 需要数组开到 2 以上（代码 `MAXM = 51` 够）；`jump` 里 `j` 从 0 开始，`e[0]` 一定合法。
- `free` 维度不能省：贴着上界的分支和已放开的分支答案不同，合并成一维就串答案。
- 取模：`ans + 子` 都 `< MOD`，相加 `< 2e9` 不溢出 int；相减后 `+ MOD` 再取模，防止负数。
- `j == m` 必须查在 `i == n` **之前**（虽然 dp 记录时已经拦住了，但入口第一次调用时 `j` 可能是 0 而已）。

**自测**：

```text
n=2, s1="aa", s2="da", evil="b"      -> 51
n=8, s1="leetcode", s2="leetgoes", evil="leet" -> 0
n=1, s1="a", s2="c", evil="b"        -> 2
```

第一组可以手算核对：`aa..da` 共 26+26+26+1 = 79 个，含 `b` 的有 26（首位 `b`）+ 1（`ab`）+ 1（`cb`）= 28 个，79-28 = 51——**顺便验证了 `+1` 那一步**（`aa` 本身是好串）。第二组 `s1` 自己就含 `evil`（`leet`），全长范围里一个都不剩。第三组 `a/b/c` 去掉 `b` 剩 2 个。三组本次都跑过；另测 `evil="ab"` 时第一组给 78。

**复杂度**：状态数 `n × m × 2`，每状态最多 26 次转移，总 O(26 n m)；`next` 与两个 `kmp` 检查 O(n + m)；空间 O(n m)（本题 `dp[501][51][2]`，很小）。

---

## Java 与 C++ 的差异

| 差异点 | Java 写法 | C++ 写法与坑 |
|---|---|---|
| 类内静态数组 | `static int[] next = new int[MAXN]` | `inline static int next[MAXN]`（C++17 类内静态，免类外定义） |
| 传串给算法 | 直接用 `String` / `char[]` 下标 | 题 4 为了逐字符快，`c_str()` 存成 `const char *s1/s2/e` 再传；题 1、2 直接用 `string` 下标 |
| 返回数组 | `int[] nextArray(...)` | 题 3 返回 `vector<int>`，长度 1 时 `return {-1}`；别返回局部数组指针 |
| 自带结构体 | `ListNode` / `TreeNode` 由平台提供 | 题 3 自己写两个 `struct`，**提交 LeetCode 时删掉**，只留 `isSubPath` |
| 递归深度 | 题 3 递归 = 树高（≤ 2500），安全 | 同样安全；若换成 1e5 深的链要改显式栈 |
| 读入 | `BufferedReader.readLine()` | 题 2 用 `getline` 两行；题 1 用 `cin >> n >> s`（第二行串内无空格） |
| 取模减法 | `(ans - x + MOD) % MOD` | 一样，别写成 `(ans - x) % MOD`（C++ 负数取模仍为负） |

<details><summary>编译、自测与验证记录（点开）</summary>

编译（w64devkit 自带 g++ 16.2.0，`-std=c++17 -O2 -Wall`）：四个实现 + `tests.cpp` 共 5 个文件全部 **0 error、0 warning**。

```powershell
$env:TMP="$PWD\tmpdir\tmp"
../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall cpp/class101/tests.cpp -o tmpdir/c101_tests.exe
```

`tests.cpp` 本次实跑输出：

```text
[1] Code01_RepeatMinimumLength  pass
[2] Code02_DeleteAgainAndAgain   pass
[3] Code03_LinkedListInBinaryTree  pass
[4] Code04_FindAllGoodStrings    pass
all pass
```

覆盖内容：

- **题 1**：3000 组"构造一个周期串再随机截断"的数据与暴力最小周期对拍；2000 组随机串；`n = 1e6` 与独立 Z 函数实现交叉验证；`n = 1`、`n = 2` 边界。
- **题 2**：4000 组 `|s1| ≤ 40` 与"反复 `find` + `erase` 最左匹配"的暴力对拍；200 组 `|s1| = 2000`；`|s1| = 1e6` 查栈内不变量（`size` 与栈内下标严格递增等）；`|s2| = 1`、`|s2|` 比 `s1` 长、接缝例 `aabbaa`/`abba`。
- **题 3**：3000 组随机二叉树（`n ≤ 12`）+ 随机链表（长 1~4）与"枚举每个节点当起点逐层比对"的暴力对拍；空树、单节点、官方 3 个样例。
- **题 4**：3000 组 `n ≤ 4`、字母表 `a~d` 的全枚举对拍；500 组 `s1 == s2`；官方样例 51 / 0 / 2；`n = 500`、`|evil| = 50` 的大边界。

`main` / 额外检查的真实输出：

```text
3 / aba              -> 2
11 / abcdabcdabc     -> 4
whatthemomooofun/moo -> whatthefun
aabbaa/abba          -> aa
1367 手测树 + 4->2->8 -> true
1397 (2,"aa","da","b") -> 51      (8,"leetcode","leetgoes","leet") -> 0
额外：1367 同树 4->2->9 -> false；1397 n=1 [a,c] evil=b -> 2；1397 (2,"aa","da","ab") -> 78
```

待核实：`Code04_FindAllGoodStrings.cpp` 文件头注释把题号写作「LeetCode 1392. Find All Good Strings」，而题名与链接（`find-all-good-strings`）对应的是 **1397**（1392 是 Longest Happy Prefix）；`jishi/zuo-data2.json` 与旧稿也都记 1397。本文按 1397 写，cpp 未改。

</details>
