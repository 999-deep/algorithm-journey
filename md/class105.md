# 105【扩展】字符串哈希原理、代码、题目详解

> 视频：[算法讲解105（B站 · 左程云）](https://www.bilibili.com/video/BV1hu4m1A7AF)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 快速幂、逆元容斥、KMP、AC 自动机、Manacher、字符串哈希，蓝桥 A 组国赛和研究生组常见

**本集解决什么**：把「用一个 64 位整数代表一个字符串」这件事讲透，后面六题全是这条公式的应用。三条要背下来的式子：

```cpp
// 1) 整串哈希：从左往右，每次乘 base 再加当前字符值
h[0] = v(s[0]);
h[i] = h[i-1] * base + v(s[i]);

// 2) 前缀哈希与幂：pow[0] = 1，pow[i] = pow[i-1] * base
// 3) 任意子串哈希（闭区间 s[l..r]）：O(1)
hash(l, r) = h[r] - (l == 0 ? 0 : h[l-1] * pow[r-l+1]);
```

为什么这能成立：`h[r]` 是 `s[0..r]` 的哈希，`h[l-1] * pow[r-l+1]` 恰好是把前缀 `s[0..l-1]` 右移到与 `s[l..r]` 对齐后的值，两者相减，高位部分全被消掉，剩下的正好是 `s[l..r]`。减法用 `unsigned long long` 做，**溢出回绕等价于模 2^64**，这是白拿的取模，不需要写 `%`。碰撞概率约 `比较次数² / 2^65`，实际比赛放心用。

本集的接口不统一，要注意：`Code03`、`Code04`、`Code06` 的 `hash(l, r)` 是**闭区间**（上面这条式子），只有 `Code05` 写成了**左闭右开** `hash(l, r) = h[r-1] - h[l-1]*pow[r-l]`。抄公式前先看那一行函数签名，差一位就是整体错位。

**先学什么**：PPT 第 1 页原话：「前置知识：讲解003 - 二进制基础；讲解041 - 同余原理」，对应 [003 二进制与位运算](../notes/class003.html)、[041 同余原理](../notes/class041.html)。同页列出本集四块内容：哈希函数特征、如何得到整个字符串的哈希值、如何快速得到任意子串的哈希值、字符串哈希实战题目。041 的同余运算律（加、乘、幂都能先取模）是「溢出即取模」的理论依据；003 的位运算会在 `base` 选值、`pow` 倍增时反复用到。哈希函数本身的四条性质（一定散、不可逆、抗碰撞、均匀）留到 106 集展开。

## 题目目录

- [统计有多少个不同的字符串（洛谷 P3370）](#p1)
- [每个数字的频率都相同的不同子字符串数量（LeetCode 2168，Plus 会员题）](#p2)
- [找出字符串中第一个匹配项的下标（LeetCode 28，哈希替代 KMP）](#p3)
- [重复叠加字符串匹配（LeetCode 686）](#p4)
- [串联所有单词的子串（LeetCode 30）](#p5)
- [DNA（洛谷 P3763 [TJOI2017]）](#p6)

**文件**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_DifferentStrings.cpp](../cpp/class105/Code01_DifferentStrings.cpp) | [洛谷 P3370](https://www.luogu.com.cn/problem/P3370) | ACM，`n` + n 行字符串 |
| [Code02_NumberOfUniqueString.cpp](../cpp/class105/Code02_NumberOfUniqueString.cpp) | [LeetCode 2168](https://leetcode.cn/problems/unique-substrings-with-equal-digit-frequency/) | LeetCode 接口 `equalDigitFrequency` + 手测 main |
| [Code03_SubstringHash.cpp](../cpp/class105/Code03_SubstringHash.cpp) | [LeetCode 28](https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/) | LeetCode 接口 `strStr` + 手测 main |
| [Code04_RepeatedStringMatch.cpp](../cpp/class105/Code04_RepeatedStringMatch.cpp) | [LeetCode 686](https://leetcode.cn/problems/repeated-string-match/) | LeetCode 接口 `repeatedStringMatch` + 手测 main |
| [Code05_ConcatenationAllWords.cpp](../cpp/class105/Code05_ConcatenationAllWords.cpp) | [LeetCode 30](https://leetcode.cn/problems/substring-with-concatenation-of-all-words/) | LeetCode 接口 `findSubstring` + 手测 main |
| [Code06_DNA.cpp](../cpp/class105/Code06_DNA.cpp) | [洛谷 P3763](https://www.luogu.com.cn/problem/P3763) | ACM，组数 + 每组 `s p`，固定 `k = 3` |
| [tests.cpp](../cpp/class105/tests.cpp) | — | `#define NO_MAIN` 后 include 全部，六题各自对拍 |

---

## 一、Code01：统计有多少个不同的字符串（洛谷 P3370）

**关键观察**：题目只要「不同串的个数」，不需要字典树——把每个串压成一个 64 位整数，**排序后数相邻不同**即可。前提是哈希把不同串映射得够散：桶的个数是 2^64，n 只有 1e4，冲突概率可以忽略。

**关键一步**：字符值映射从 **1** 开始排（`0-9→1..10`、`A-Z→11..36`、`a-z→37..62`），然后递推求和、排序、扫一遍：

```cpp
for (int j = 0; j < m; j++) {
    ans = ans * base + v(c[j]);
}
```

```cpp
sort(nums, nums + n);
int ans = 1;
for (int i = 1; i < n; i++) {
    if (nums[i] != nums[i - 1]) ans++;
}
```

**边界与易错**：

- **字符值不能从 0 开始**。若 `'a'` 映射成 0，则 `h("a") = 0`、`h("aa") = 0*base+0 = 0`，两个不同串撞成一个——这是字符串哈希最经典的低级错。
- 三组字符的映射区间不能重叠，否则 `"1"` 和某个字母会撞。
- `base` 取 499 这类「大于字符种类数、且和 2^64 无明显结构关系」的值；取 2 的幂（如 256）会让高位信息在模 2^64 下直接丢失。
- `cnt()` 里 `ans = 1` 的初值假设 `n ≥ 1`；`n = 0` 时它返回 1。这是照抄原 Java 的行为，题目保证 `n ≥ 1`，没改。
- 排序用 `unsigned long long` 数组，不要用 `long long`（负数排序顺序不影响正确性，但比较语义容易看懵）。

**自测**：洛谷样例 `5 / abc / aaaa / abc / abcc / 12345` → `4`（本次已运行；5 个串里 `abc` 出现两次，故不同串 4 个）。

**复杂度**：`O(总字符数 + n log n)` 时间、`O(n)` 空间（只存 n 个 64 位哈希）。

---

## 二、Code02：每个数字的频率都相同的不同子串数量（LeetCode 2168）

**关键观察**：判定「子串里每个出现的数字频率都相同」不需要比较 10 个计数，只要维护三个量——`maxCnt`（最大频率）、`maxCntKinds`（频率等于 `maxCnt` 的数字种数）、`allKinds`（出现过的数字种数）。判定条件就是 `maxCntKinds == allKinds`：所有出现过的数字都达到了最大频率。

**关键一步**：枚举左端点，右端点边走边**递推**算哈希（不用重算子串），命中就把哈希塞进 `set` 去重：

```cpp
for (int i = 0; i < n; i++) {
    memset(cnt, 0, sizeof cnt);
    int maxCnt = 0, maxCntKinds = 0, allKinds = 0;
    unsigned long long hashCode = 0;
    for (int j = i; j < n; j++) {
        int curVal = s[j] - '0';
        hashCode = hashCode * base + (curVal + 1);   // +1：给「空」留出 0
        // 维护 cnt / maxCnt / maxCntKinds / allKinds ...
        if (maxCntKinds == allKinds) {
            set.insert(hashCode);
        }
    }
}
```

**边界与易错**：

- 字符值同样要 `+1`，理由和题 1 一样：`"0"` 和 `"00"` 在 0 映射下会撞。
- 答案是**不同**子串的个数，所以用 `set` 存哈希去重；换成累加计数会把重复子串算多次。
- `cnt` 每换一个左端点必须清零（`memset`），否则频率是上一轮的残留。
- 两个循环变量都从 0 起，`i` 换轮时 `hashCode` 也要重置为 0，不能沿用。
- 复杂度是 `O(n²)`，力扣这题 `n` 很小；别把这个写法拿去打 `n = 1e5`。

**自测**：`1212` → `5`（本次已运行，与官方样例一致）。手验：合法子串只有 `"1"`、`"2"`、`"12"`、`"21"`、`"1212"` 这 5 个不同串；`"121"`、`"212"` 否决，因为 1 出现 2 次、2 只出现 1 次。

**复杂度**：`O(n²)` 时间（每个左端点扫到底）、`O(n²)` 空间（`set` 最坏存 `n²` 个哈希）。

---

## 三、Code03：找出字符串中第一个匹配项的下标（LeetCode 28）

**关键观察**：有了子串哈希，`strStr` 就退化成「长度固定为 m 的窗口逐个比哈希」，`O(n + m)`，而且代码比 KMP 短一半。哈希能替代 KMP 的根本原因：KMP 花大力气算 `next`，就是为了避免重复比较字符；哈希直接把「比较 m 个字符」压成「比较 1 个整数」。

**关键一步**：先算模式的整串哈希，再滚窗口比：

```cpp
unsigned long long h2 = 0;
for (char c : s2) h2 = h2 * base + (c - 'a' + 1);
for (int i = 0; i + m <= n; i++) {
    if (hash(i, i + m - 1) == h2) return i;
}
return -1;
```

**边界与易错**：

- **成员变量与成员函数不能同名**：Java 里可以同时有 `long[] hash` 和 `int hash(int,int)`，C++ 不行。本实现把数组改名 `hashv`，函数 `hash(int,int)` 保留原名——这是移植时唯一必须动的地方。
- 减法必须用 `unsigned long long`：`h[r-1] - h[l-1]*pow[...]` 在 `unsigned` 下自然回绕成正确的模值；换成 `long long` 会得到负数，比较永远不等。
- `needle` 为空返回 0；`needle` 比 `haystack` 长时循环一次都不进，返回 -1，不用特判。
- `pow` 要预计算到 `n` 以上（本实现一次算到 `MAXN`），不要在窗口循环里现乘。
- 本文件的 `hash(l, r)` 是**闭区间** `s[l..r]`，窗口右端写 `i + m - 1`；同一集的 `Code05` 却用**左闭右开**。两套接口并存，抄之前先看函数签名。

**自测**：`sadbutsad sad` → `0`（本次已运行，官方样例）。tests 里另验了「模式串更长 → -1」「完全相等 → 0」「n=100000 全 a 末尾命中 99900」等。

**复杂度**：`O(n + m)` 时间、`O(n)` 空间（`hashv` 与 `pow`）。

---

## 四、Code04：重复叠加字符串匹配（LeetCode 686）

**关键观察**：设 `a` 长 `n`、`b` 长 `m`，令 `k = ceil(m/n)`。只需拼 `k+1` 份 `a`：任何能出现的 `b`，起点一定落在前 `k` 份的范围内（再往右就是同一套循环节，重复了），而 `b` 可能从第 `k` 份尾部跨进第 `k+1` 份，所以要多拼一份兜住跨界的尾巴。

**关键一步**：拼一次、算一次哈希、扫一遍窗口，靠命中位置判断该报 `k` 还是 `k+1`：

```cpp
int k = (m + n - 1) / n;            // ceil(m / n)
// 把 k+1 份 a 拼进静态 buffer，总长 len = (k+1) * n
for (int i = 0; i + m <= len; i++) {
    if (hash(i, i + m - 1) == h2) {
        return i < n * k ? k : k + 1;
    }
}
return -1;
```

`i < n*k`：起点还在「前 k 份」的范围内，k 份就够；否则必须再补一份。

**边界与易错**：

- **必须拼 `k+1` 份**，只拼 `k` 份是本题最常见的错——`a = "abcd"`、`b = "cdabcdab"` 时 `b` 正是跨在边界上的。
- `m <= n` 且 `b` 是 `a` 的子串时应返回 1：上式 `k = 1`，命中位置 `i < n` 成立，自然得 1，不用特判。
- `MAXN = 30001` 是这个题的量级（`a`、`b` ≤ 1e4）；换成更大的输入要同步改 `MAXN`。
- `k+1` 份拼完后 `len` 可能超过 `MAXN`，越界是静默的灾难，改表时要一起算。

**自测**：`abcd cdabcdab` → `3`（本次已运行，官方样例）；`abc abc` → `1`；`a 10个a` → `10`。

**复杂度**：`O(n + m)` 时间（拼接 + 一次窗口扫描）、`O(n·k + m)` 空间（拼出来的 buffer）。

---

## 五、Code05：串联所有单词的子串（LeetCode 30）

**关键观察**：所有单词等长 `L`，所以任何串联子串的起点必然落在「模 `L` 同余」的某一类里——一共只有 `L` 类。对每一类，把 `s` 按 `L` 切成词块，问题立刻退化成「**定长数组上找长度 wordNum 的连续段，其多重集恰好等于 words**」，标准滑动窗口 + 词频表。

**关键一步**：不要每次滑动都去比两个 map（那是 `O(词数)` 的），而是维护一个「欠账数」`debt`：

```cpp
// 窗口进一个词 v
window[v]++;
if (window[v] <= map[v]) debt--;
// 窗口出一个词 v
window[v]--;
if (window[v] < map[v]) debt++;
// debt == 0 时，窗口里的多重集正好等于 words
```

`debt` 的初值是 `wordNum`（全欠）；每进一个「还没被满足的词」就抵掉一笔账，每出一个「本来已经被满足的词」就重新欠一笔。`debt == 0` 即命中。

**边界与易错**：

- 两个不等号方向相反：**进**词判 `<=`，**出**词判 `<`。写反就是把「恰好满足」当成「超额」或者反过来，答案会多算/漏算。
- 每个同余类跑完必须 `window.clear()`，否则上一类的词频污染下一类。
- 外层循环条件 `init + allLen <= n`：剩余长度不足一个串联串时直接跳过，省掉大量无用类。
- 空 `s`、空 `words` 都直接返回空数组。
- `hash(l, r)` 是左闭右开，窗口 `l..r` 的边界靠 `r = l + wordLen` 推进，别写成闭区间。

**自测**：`barfoothefoobarman` + `["foo","bar"]` → `0 9`（本次已运行，官方样例）。tests 里另验了重复单词、n=10000 的两组、以及 400 组随机与「逐段 map 计数」的暴力对拍。

**复杂度**：外层 `L` 类、每类 `O(n/L)`，合计 `O(n)`；建词频表 `O(wordNum·L)`。作者注释称整体 `O(n + m)`，**与单词个数、单词长度无关**——这就是「按同余分组」带来的收益。

---

## 六、Code06：DNA（洛谷 P3763 [TJOI2017]）

**关键观察**：允许最多 `k` 个位置不同，而 `k ≤ 3` 极小。于是可以贪心：每次用哈希**二分出当前能匹配的最长相同前缀**，整段跳过，然后容忍一个失配、指针一起 `+1`，重复到失配数超过 `k` 为止。跳过的段越长，比较次数越少。

**关键一步**：二分最长公共前缀 + 失配计数：

```cpp
int len = 0, low = 0, high = r1 - l1 + 1;
while (low <= high) {
    int mid = (low + high) / 2;
    if (same(l1, l2, mid)) { len = mid; low = mid + 1; }
    else high = mid - 1;
}
if (l1 + len <= r1) diff++;   // 还剩下字符没比完 → 这里算一个失配
l1 += len + 1;
l2 += len + 1;
```

`same(l1, l2, len)` 就是 `hash(hashs, l1, l1+len-1) == hash(hashp, l2, l2+len-1)`，一次整数比较。

**边界与易错**：

- `l1 + len <= r1` 不能省：整段都相同时（`len` 等于剩余长度）不加 `diff`，否则会把「完全匹配」误判成「多一个失配」。
- `+ (len + 1)` 跳过的是「len 个相同字符 + 1 个被容忍的失配」；整段相同时会越界，靠 `l1 <= r1` 退出，别自己加额外判断。
- 每组数据都要重建 `hashs`、`hashp`（本实现每次 `build`），跨组残留会直接错。
- `hash` 用 `c - 'a' + 1`，只支持小写字母；DNA 只有 ACGT，落在这个范围内没问题。
- 复杂度 `O(n·k·log m)`，`n = 1e5`、`k = 3` 时约 7e6 次比较，够快；把 `k` 加大到 `n` 量级就会退化。

**自测**：本次输入两组 `ATCGATACGA/ATCG`、`ATCGATACGA/ATCA`，输出 `4` 和 `6`（本次已运行）。这两组是我自己的构造，**不是**洛谷官方样例；tests 里另有 400 组随机与逐字符暴力对拍，以及 `p` 比 `s` 长应得 0。

**复杂度**：`O(n · k · log m)` 时间、`O(n + m)` 空间。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | Java 写法 | C++ 写法 | 写错的后果 |
| --- | --- | --- | --- |
| 溢出取模 | `long` 溢出回绕**有定义**，直接当模 2^64 用 | 有符号溢出是 UB，必须换 `unsigned long long` | `-O2` 下优化器可能删掉或算错减法 |
| 同名成员 | `long[] hash` 与 `int hash(int,int)` 可以共存 | 成员变量与成员函数不能同名 | 编译不过，得把数组改 `hashv` |
| 字符取值 | `s.charAt(i)` | `s[i]` | 无 |
| 词频表 | `HashMap<Long,Integer>`，`getOrDefault` 现成 | `unordered_map<ull,int>` + 自写 `getOrDefault` | 直接用 `mp[v]` 读会插入 0、污染 `size()` |
| 数组位置 | `new int[MAXN]` 在堆上 | 静态/全局数组进 BSS | 在函数里开 `int[1e5]` 反复调用会爆栈 |
| 数组清零 | `new` 天然清零 | 静态数组只清一次 | `cnt`/`window` 忘记重置，跨轮污染 |

---

<details>
<summary>编译、自测与验证记录（点开）</summary>

编译：`w64devkit g++ -std=c++17 -O2 -Wall`，`TMP` 指向本地 `tmpdir/tmp`。

单题编译（`-Wall` 无任何输出）：

```text
Code01_DifferentStrings.cpp        exit=0
Code02_NumberOfUniqueString.cpp    exit=0
Code03_SubstringHash.cpp           exit=0
Code04_RepeatedStringMatch.cpp     exit=0
Code05_ConcatenationAllWords.cpp   exit=0
Code06_DNA.cpp                     exit=0
```

对拍 `tests.cpp`：

```text
[1] DifferentStrings ok
[2] NumberOfUniqueString ok
[3] SubstringHash ok
[4] RepeatedStringMatch ok
[5] ConcatenationAllWords ok
[6] DNA ok
all pass
```

`exit=0`，耗时约 0.8s。覆盖范围：

- 题 1：400 组随机与 `set<string>` 对拍 + 全相同串 + 只差末位 + `n=10000`、串长 1500 的最大边界。
- 题 2：300 组随机与「直接比子串字符频率」暴力对拍 + 1000 个 `'1'` 应得 1000 + 长度 300 随机串。
- 题 3：500 组随机与 `find` 对拍 + 模式串更长 → -1 + 完全相等 → 0 + `n=100000` 全 a / 末尾 b / 长模式串末尾命中 99900。
- 题 4：500 组随机与暴力重复对拍 + `abc/abc → 1` + `cabcab → 3` + `abcd → -1` + a 重复两次得 2。
- 题 5：400 组随机与逐段 map 计数暴力对拍 + 官方样例 + 重复单词 + n=10000 两组。
- 题 6：400 组随机与逐字符对拍 + `p` 比 `s` 长 → 0 + `ACGT/ACGT`、`k=0` → 2 + `n=1e5` 随机 + `n=m=1e5` 改 3 个位置 `k=3 → 1`、`k=2 → 0`。

单题手测（真实输出）：

```text
# Code01  P3370 样例
5 abc aaaa abc abcc 12345   ->  4
# Code02
1212                        ->  5
# Code03
sadbutsad sad               ->  0
# Code04
abcd cdabcdab               ->  3
# Code05
barfoothefoobarman 2 foo bar ->  0 9
# Code06
2 组 ATCGATACGA/ATCG、ATCGATACGA/ATCA  ->  4 / 6
```

注意每个 `main` 都是单次读取（题 6 除外，它按组数循环），一行里喂多组只有第一组生效。

**待核实**：

1. `Code02_NumberOfUniqueString.cpp` 头注释写「LeetCode 2981 会员题」，但题目 slug `unique-substrings-with-equal-digit-frequency` 实际对应 **2168**（已核对力扣页面标题为「2168. 每个数字的频率都相同的不同子字符串的数量」）。属注释笔误，本文按 2168 写，cpp 未改。
2. 题 6 的两个输出是本次构造输入的实测值，未与洛谷官方样例比对（没有官方样例数据在手）。

</details>
