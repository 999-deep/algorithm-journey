# 104【扩展】 Manacher算法相关题目

> 视频：[算法讲解104（B站 · 左程云）](https://www.bilibili.com/video/BV1LC41147Lh)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 快速幂、逆元容斥、KMP、AC 自动机、Manacher、字符串哈希，蓝桥 A 组国赛和研究生组常见

**本集解决什么**：103 集把 Manacher 的**回文半径数组 `p`** 算出来就结束了，本集全部是「拿 `p` 去解题」。五个题目对应 `p` 的五种读法：长度（题 1）、中心数（题 2）、贪心切段（题 3）、按长度做后缀和再快速幂（题 4）、把半径摊到断点上拼两段（题 5）。一条主线要建立起来：**`p[i]` 一个数同时携带了长度、中心个数、覆盖范围三种信息，题目不同只是把它换个方向读一遍**。

**先学什么**：PPT 第 1 页原话：「前置知识：讲解098 - 乘法快速幂，本节课题目4需要；讲解103 - Manacher算法」，对应 [098 快速幂、矩阵快速幂与两类问题](../notes/class098.html)、[103 Manacher算法、扩展KMP](../notes/class103.html)。同页还写明本集定位：「上期视频讲了Manacher算法、扩展KMP，本期视频讲述Manacher算法相关题目，利用回文半径数组来解决问题」。所以题 4 的 `len^k mod 19930726` 必须会写快速幂，其余四题只要 103 的 `manacherss` + `manacher` 模版就够了。

## 题目目录

- [最长回文子串（LeetCode 5）](#p1)
- [回文子串数量（LeetCode 647）](#p2)
- [不重叠回文子串的最大数目（LeetCode 2472）](#p3)
- [拉拉队排练（洛谷 P1659，快速幂）](#p4)
- [最长双回文串（洛谷 P4555）](#p5)

**文件**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_LongestPalindromeSubstring.cpp](../cpp/class104/Code01_LongestPalindromeSubstring.cpp) | [LeetCode 5](https://leetcode.cn/problems/longest-palindromic-substring/) | LeetCode 接口 `longestPalindrome` + 手测 main（循环读串） |
| [Code02_NumberOfPalindromeSubstrings.cpp](../cpp/class104/Code02_NumberOfPalindromeSubstrings.cpp) | [LeetCode 647](https://leetcode.cn/problems/palindromic-substrings/) | LeetCode 接口 `countSubstrings` + 手测 main |
| [Code03_SplitMaximumPalindromes.cpp](../cpp/class104/Code03_SplitMaximumPalindromes.cpp) | [LeetCode 2472](https://leetcode.cn/problems/maximum-number-of-non-overlapping-palindrome-substrings/) | LeetCode 接口 `maxPalindromes` + 手测 main（读 `s k`） |
| [Code04_TopKOddLengthProduct.cpp](../cpp/class104/Code04_TopKOddLengthProduct.cpp) | [洛谷 P1659](https://www.luogu.com.cn/problem/P1659) | ACM，`n k` + 一行字符串 |
| [Code05_LongestDoublePalindrome.cpp](../cpp/class104/Code05_LongestDoublePalindrome.cpp) | [洛谷 P4555](https://www.luogu.com.cn/problem/P4555) | ACM，一行字符串 |
| [tests.cpp](../cpp/class104/tests.cpp) | — | `#define NO_MAIN` 后 include 全部，五题各自对拍 |

五个实现共用一个模版：`manacherss` 造扩展串（偶数位 `'#'`、奇数位原字符），`manacher` 里 `len = r > i ? min(p[2*c-i], r-i) : 1` 起步、`while` 往两边扩、`if (i+len > r) { r = i+len; c = i; }`、`p[i] = len`。`r` 是**开区间**右端点，所以 `i+len > r` 和 `i-len >= 0` 这两处界都不能写 `>=` / `>` 搞混。

---

## 一、Code01：最长回文子串（LeetCode 5）

**关键观察**：`p[i] - 1` 就是以 `i` 为中心的真实回文长度（`p` 是在带 `#` 的 `ss` 上含中心算的半径）。但 `substr` 要的是**起点和长度**，所以除了长度还得记住「这个最长回文串的右端点在原串的哪里」。第二个公式：真实回文右端点 `= (i + p[i] - 1) / 2`。

**关键一步**：在 Manacher 的循环里顺手把两个量一起更新，别返回长度而是让成员变量记状态：

```cpp
if (len > max) {
    max = len - 1;                 // 真实长度
    end = (i + len - 1) / 2;       // 真实回文串的右端点（含）
}
```

然后 `longestPalindrome` 里 `return s.substr(end - max, max);`。`end - max` 是起点，`max` 是长度——**这两者都是从 `p` 换出来的，不能直接拿 `i` 当中心用**，因为中心对应的是 `ss` 坐标，映射回原串要除以 2。

**边界与易错**：

- `max`、`end` 是成员变量，正好和 `std::max`、`std::end` **撞名**，函数体里凡是调用标准库都要写 `std::max` 全名，本文件就是这么处理的。
- 只在 `len > max` 时更新，**等长不换**。所以 `babad` 输出 `aba` 而不是 `bab`——取的是先遇到的；想改并列规则就改这一行。
- 空串 `m = 0` 时 `manacherss` 造出长度 1 的 `"#"`，`max` 停在 0，`substr(0,0)` 返回空串，不用特判。
- `end` 不是右开边界，是含在内的右端点；写成 `substr(end - max + 1, max)` 就整体右移一位。

**自测**：`babad` → `aba`，`cbbd` → `bb`，`a` → `a`（本次已运行，输出与 LeetCode 样例一致；三组都验过）。`cbbd` 专抓偶数长度回文——只处理奇中心会输出 `b`。

**复杂度**：Manacher `O(n)` 时间、`O(n)` 空间（`ss` 和 `p` 都是 `2n+1`）；取子串 `O(n)`，可忽略。

---

## 二、Code02：回文子串数量（LeetCode 647）

**关键观察**：以 `i` 为中心、**互不相同**的回文串个数恰好是 `p[i] / 2`。因为以 `i` 为中心能取到的长度是 `1, 3, 5, …, 2p[i]-1` 这些「在 `ss` 上的奇数长度」，映射回原串就是一系列「以同一点为一侧中心的偶数长度」或「以同一字符为中心的奇数长度」，个数正好一半半径。

**关键一步**：整个函数就是一行累加，`i` 从 0 走到 `n-1`（`n = 2m+1`，`i` 为偶是 `'#'` 中心出偶数长度，`i` 为奇是字符中心出奇数长度，两种中心一个不漏）：

```cpp
for (int i = 0; i < n; i++) {
    ans += p[i] / 2;
}
```

**边界与易错**：

- 别写成 `(p[i] - 1) / 2` 或直接 `p[i] - 1`：`p[i]/2` 是**个数**，`p[i]-1` 是长度，两者只在 `p[i] = 2` 时巧合相等。
- `i` 必须扫满 0..n-1，包括首尾两个 `'#'`（它们各自 `p = 1`，除法后贡献 0，无害）。
- 答案规模：`n=1000` 最多 `500500`，`int` 够；但 1e5 长度的全 a 串约 5e9，**必须用 `long long`**，本实现返回 `int`，是照抄 LeetCode 的原签名（力扣约束 `n ≤ 1000`），拿去打 1e5 的题要先改返回类型。

**自测**：`aaa` → `6`，`abc` → `3`，`abba` → `6`（本次已运行）。`abba` 专抓偶数回文：只看奇中心会得 4。

**复杂度**：`O(n)` 时间、`O(n)` 空间，`n = 2m+1`。

---

## 三、Code03：不重叠回文子串的最大数目（LeetCode 2472）

**关键观察**：这是一道贪心题，贪心点在于「**在某个左端点 `l` 上，只要存在长度 ≥ k 的回文，就一定取其中最短的那一个**」。因为取更短的只会给后面留更多空间，不会减少答案数。于是问题变成：从当前 `l` 出发，找**最短**的、长度 ≥ k 的回文，答案 +1，然后把 `l` 移到这个回文的后面继续。

**关键一步**：把 Manacher 的左边界从 `0` 换成 `l`，一次 `find(l, k)` 就能找全「起点 ≥ l」的所有回文里最短的那个：

```cpp
int find(int l, int k) {
    for (int i = l, c = l, r = l, len; i < n; i++) {
        len = r > i ? min(p[2 * c - i], r - i) : 1;
        while (i + len < n && i - len >= l && ss[i + len] == ss[i - len]) len++;
        if (i + len > r) { r = i + len; c = i; }
        p[i] = len;
        if (++len > k) return i + k + (ss[i + k] != '#' ? 1 : 0);
    }
    return -1;
}
```

三个细节：

1. `i - len >= l` 是核心，它保证算出的 `p[i]` 是「在 `[l, n)` 内」的长度下界。
2. `if (++len > k)` 里的 `++len` 是**真实长度**（`len` 本身是半径，半径 -1 = 真实长度，所以先加 1 再比 `k`）。
3. 返回值是**下一次的起点在 `ss` 上的坐标**：`k` 为偶数时 `i+k` 是 `'#'` 位，直接可用；`k` 为奇数时 `i+k` 是字符位，要 `+1` 跳到后面的 `'#'`，这就是 `(ss[i+k] != '#')` 那个三元的作用。

**边界与易错**：

- `p` 数组**跨多次 `find` 复用、不用清空**：`l` 单调右移，同一个 `i` 在更小的左界下算出的 `p[i]` 只可能偏小，绝不会比真实值大，所以是安全下界。这一点是整套贪心能跑到 `O(n)` 的关键。
- `k == 1` 时答案就是 `|s|`，因为每个单字符都是回文；可以当作 sanity check。
- `find` 返回 `-1` 表示后面再也找不到，主循环立刻结束（`while ((next = find(next, k)) != -1) ans++;`）。
- `next` 的初值是 0，也就是从原串开头找；`l` 传的是 `ss` 坐标而不是原串下标，混用会整体错位。

**自测**：`abaccdbbd 3` → `2`，`adbcda 2` → `0`，`aab 1` → `3`（本次已运行，与 LeetCode 样例一致）。`adbcda 2` 专抓「误以为 `ad`、`bc` 之类算回文」；`aab 1` 专抓 `k=1` 的退化。

**复杂度**：`find` 里的 `i` 从 `l` 单调前进，各次 `find` 的扫描区间不重叠，`while` 因 `p` 复用而摊还 `O(1)`，所以整体 `O(n)` 时间、`O(n)` 空间（旧稿写的「`O(n^2/k)` 量级」是按「每轮都从 `l` 重扫」估计的上界，实际这个实现是摊还线性的）。

---

## 四、Code04：拉拉队排练（洛谷 P1659，快速幂）

**关键观察**：题目要的是「长度前 `k` 大的奇数回文子串长度之积」，而 Manacher 给的是**每个中心的最长半径**。`cnt[L]++`（`i` 取奇数位、`L = p[i]-1`）统计的是「最长奇数回文长度恰好为 `L` 的中心有几个」。但「长度 ≥ L 的奇数回文有多少个」还要**后缀和**：一个长度 `L+2` 的回文，内部天然含一个同中心的长度 `L` 的回文。所以 `cnt` 必须从长到短累加成 `sum`。

**关键一步**：从最长奇数长度往下，每层用 `min(k, sum)` 次要这个长度，然后扣掉 `sum`：

```cpp
long long sum = 0, ans = 1;
for (int len = (m & 1) ? m : m - 1; len >= 1 && k > 0; len -= 2) {
    sum += cnt[len];                 // 长度 >= len 的奇数回文个数
    ans = ans * power(len, min(k, sum)) % MOD;
    k -= sum;
}
return k > 0 ? -1 : (int)ans;
```

`min(k, sum)` 是必须的：同长度的 `sum` 个回文可能用不完（`k` 更小），只取 `k` 个。而 `k -= sum` 而不是 `k -= min(k,sum)`——`k` 是 `long long`，被扣成负数正好当退出条件用，语义更清楚。

**边界与易错**：

- `k`、`sum`、`ans` 都是 `long long`：P1659 的 `K` 能到 `1e12`，`sum` 最坏是全部中心数。
- 起点必须是**奇数**长度：`(m & 1) ? m : m - 1`。串长是偶数时没有长度等于 `m` 的奇回文。
- 只统计 `i` 为奇数的位置（字符中心），`i` 偶数是 `'#'` 中心，只出偶数长度回文，本题不要。
- 静态表约 140MB（`p` 80MB + `cnt` 40MB + `ss` 20MB）。洛谷上 P1659 内存卡 128MB，**要把 `MAXN` 改成 `1000002`**，逻辑完全不变；本机按原 Java 的 `10000001` 保留。
- **`compute` 不清 `cnt`**：同一进程里连调两次，`cnt` 会叠加，答案必错。`tests.cpp` 里专门包了一层 `compute04` 每次 `fill(cnt, cnt + |s| + 2, 0)`；ACM 单次运行不受影响。
- 快速幂的指数最大 `1e12`，循环里 `e >>= 1`，别写成 `int` 指数。
- `power` 底数用 `long long` 传（`power(len, take)`），`len*len` 在 `int` 里会溢出。

**自测**：`5 3` + `ababa` → `45`（本次已运行）。手验：`ababa` 的奇数回文长度是 5、3、3、1、1、1，取前三大 `5×3×3 = 45`。tests 里还验了 1e6 全 a 的 `k=1 → 999999`、`k=总数+1 → -1`。

**复杂度**：Manacher `O(n)`，后缀和 `O(n)`，每个长度一次快速幂 `O(log K)`，共 `O(n/2)` 次，整体 `O(n log K)` 时间、`O(n)` 空间。

---

## 五、Code05：最长双回文串（洛谷 P4555）

**关键观察**：双回文串 = 在某两个字符之间切一刀，左边那段以切点为终点且是回文、右边那段以切点为起点且是回文。所以对**每个可能的切点**求两个量——「以它结尾的最长回文长度」`left[j]` 和「以它开头的最长回文长度」`right[j]`——答案就是 `max(left[j] + right[j])`。

**关键一步**：Manacher 之后不做逐点暴力，而是用「区间覆盖」把每个中心的半径摊到它的端点上。`j` 只朝一个方向走，遇到更长就覆盖、否则跳过，整体线性：

```cpp
// left[j]：以 ss[j] 结尾的最长回文长度（j 为 '#' 位，即真实字符之间的断点）
for (int i = 0, j = 0; i < n; i++)
    while (i + p[i] > j) { left[j] = j - i; j += 2; }

// right[j]：以 ss[j] 开头的最长回文长度
for (int i = n - 1, j = n - 1; i >= 0; i--)
    while (i - p[i] < j) { right[j] = i - j; j -= 2; }
```

`left[j] = j - i` 的含义：中心在 `i`、右端点在 `j`，半径就是 `j - i`，而半径 -1 是真实长度——这里存的是 `ss` 上的半径，跟答案的求和单位一致，所以后面直接相加不用换算。

**边界与易错**：

- `j` 只能取**偶数位**（`'#'`），因为断点必须落在两个真实字符之间；`left`/`right` 的循环步长是 `2`。
- 左右断点不能重合，所以求和范围是 `i = 2` 到 `i <= n - 3`，两端各留至少一个真实字符。
- **整串是回文不算双回文串**：`abcba` 的两段必须都非空，答案 `4`（`bcb + a` 或 `a + bcb` 一类），不是 5。这是本题最容易写成 5 的地方。
- `left`、`right` 是成员名，和 `std::left`、`std::right` 撞名，调用标准库要写全名；本文件只在 `std::max` 处需要。
- 答案一定 `≤ |s|`，测试里有这条断言兜底。

**自测**：`aacaabbacabb` → `12`（本次已运行，与洛谷样例一致）。tests 里另有 `aabb → 4`、`abb → 3`、`a → 0`、`aa → 2`、`ab → 2`、`abcd → 2`、`abcba → 4`、`aabbaa → 5`；`abcba` 专抓「整串回文当双回文」的错误。

**复杂度**：Manacher `O(n)` + 两趟线性覆盖 `O(n)`，总 `O(n)` 时间、`O(n)` 空间。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | Java 写法 | C++ 写法 | 写错的后果 |
| --- | --- | --- | --- |
| 参数类型 | `char[] s` + `s.length` | `const string& s` + `s.size()` | 忘了 `+ sizeof(char)` 之类的思维惯性，长度算错 |
| 全局表 | `char[] ss = new char[MAXN]` 堆上开 | `inline static char ss[MAXN << 1]` 在 BSS | 局部开 1e7 的 `int[2e7]` 直接爆栈 |
| `max`/`end`/`left`/`right` | 与 `Math.max` 不冲突 | 成员变量遮蔽 `std::max` 等同名 | 编译不过，或误调到成员 |
| 多组数据 | `new` 自动清零 | 静态数组只清一次 | Code04 的 `cnt` 不 `fill` 会叠加 |
| 取子串 | `s.substring(l, r)` 左闭右开 | `s.substr(l, len)` 第二参数是**长度** | 把右端点当长度传 |
| 大数乘法 | `long` 溢出回绕（有定义） | 有符号溢出是 UB，必须先转 `long long` | `power` 里 `len*len` 用 `int` 得负数 |

---

<details>
<summary>编译、自测与验证记录（点开）</summary>

编译环境：`w64devkit g++ (GCC 13/14) -std=c++17 -O2 -Wall`，`TMP` 指向本地 `tmpdir/tmp`。

单题编译：

```text
Code01_LongestPalindromeSubstring.cpp        exit=0
Code02_NumberOfPalindromeSubstrings.cpp      exit=0
Code03_SplitMaximumPalindromes.cpp           exit=0
Code04_TopKOddLengthProduct.cpp              exit=0
Code05_LongestDoublePalindrome.cpp           exit=0
```

无 warning（`-Wall` 全开，五个文件都没有输出）。

单题手测（真实输出）：

```text
# Code01
输入: babad / cbbd / a
输出: aba / bb / a

# Code02
输入: aaa / abc / abba
输出: 6 / 3 / 6

# Code03
输入: abaccdbbd 3 / adbcda 2 / aab 1
输出: 2 / 0 / 3

# Code04
输入: 5 3  然后  ababa
输出: 45

# Code05
输入: aacaabbacabb
输出: 12
```

`Code05` 的 main 只读**一个**字符串（与洛谷 P4555 的输入格式一致），所以一行里喂多个串只有第一个会被处理。

对拍 `tests.cpp`（`#define NO_MAIN` 后 include 五个实现）：

```text
题目1 最长回文子串 ok
题目2 回文子串数量 ok
题目3 不重叠回文最多数目 ok
题目4 前 k 奇数回文长度乘积 ok
题目5 最长双回文串 ok
all pass
```

运行 `exit=0`，耗时约 5.4s。覆盖：

- 题 1：8 个样例 + 3000 组随机（长度 0~39，字母表 2~3）只比长度并**验证结果是回文子串** + 长度 1000 随机 5 组 + 全 a 1000。
- 题 2：6 个样例 + 3000 组随机 + 全 a 1000 应为 `500500` + 长度 1000 随机 5 组。
- 题 3：6 个样例 + 2000 组随机与 `O(n^2)` 区间 DP 暴力比 + 长度 2000 随机 6 组 + 全 a 2000 且 `k=1` 应 `2000`。
- 题 4：官方样例 + 800 组随机与「枚举全部奇数回文长度排序取前 k」比 + 1e6 全 a 的 `k=1`、`k=3`、`k=1e12`、`k=总数`、`k=总数+1` 五个边界。
- 题 5：8 个固定样例 + 官方样例 + 3000 组随机（长度 1~16）与 `O(n^3)` 暴力比 + 1e5 全 a 应 `100000` + 1e5 交替串应 `100000` + 随机 1e5 只检查 `0 ≤ ans ≤ n`。

**待核实**：Code03 的 `find` 复用 `p[]`，本实现是摊还线性；旧稿「`O(n^2/k)`」是按上界估的，两者不矛盾，文档里已注明口径。Code04 的 `MAXN=10000001` 在洛谷 128MB 限制下会超，提交前需改 `1000002`（文档已提示，代码未改）。

</details>
