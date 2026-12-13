# 103【扩展】Manacher算法、扩展KMP

> 视频：[算法讲解103（B站 · 左程云）](https://www.bilibili.com/video/BV1YH4y1h7MU)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 快速幂、逆元容斥、KMP、AC 自动机、Manacher、字符串哈希，蓝桥 A 组国赛和研究生组常见

**本集解决什么**：两个线性字符串算法。Manacher 求「以每个位置为中心的最长回文半径」，顺手拿到整串的最长回文子串；扩展 KMP（Z 算法）求 `z[i]`（`b` 的 `i` 号后缀与 `b` 的最长公共前缀）和 `e[i]`（`a` 的 `i` 号后缀与 `b` 的最长公共前缀）。两者是**同一个套路**的两个实例：维护一个最靠右的已知匹配区间，区间内直接抄答案，区间外才暴力扩，所以都是 O(n)。

**先学什么**：课件第 1 页原话是「**前置知识：无**」。真正要带进来的是 KMP 的直觉——"已经匹配上的那一段可以复用"；没学过 [100 KMP 算法原理和代码详解](../notes/class100.html) 也能看懂本集，因为 Manacher 的复用是几何对称、Z 函数的复用是前缀传递，都不需要 next 数组。本集之后，[104 Manacher 算法相关题目](../notes/class104.html) 会高频用回文半径数组，[105 字符串哈希](../notes/class105.html) 是子串比对另一条路（课件也这么预告）。

## 题目目录

- [一、Code01：Manacher 模版（洛谷 P3805）](#p1)
- [二、Code02：扩展 KMP / Z 函数模版（洛谷 P5410）](#p2)
- [三、Code03：将单词恢复初始状态所需的最短时间 II（力扣 3031）](#p3)
- [Java 与 C++ 的差异](#java-与-c-的差异)

**文件**：[Code01_Manacher.cpp](../cpp/class103/Code01_Manacher.cpp) · [Code02_ExpandKMP.cpp](../cpp/class103/Code02_ExpandKMP.cpp) · [Code03_MinimumTimeToInitialStateII.cpp](../cpp/class103/Code03_MinimumTimeToInitialStateII.cpp) · 对拍 [tests.cpp](../cpp/class103/tests.cpp)（`#define NO_MAIN` 后逐个 include）

---

## 一、Code01：Manacher 模版（洛谷 P3805）

给定只含小写字母的串 `s`（`|s| ≤ 1.1e7`），输出最长回文子串的长度。

**关键观察**：奇回文和偶回文本来是两套中心（字符 / 空隙），统一的办法是插分隔符，把 `abc` 加工成 `#a#b#c#`。加工串长度 `n = 2m+1`，**所有**回文都变成奇数长度，中心落在某个位置上，于是只写一套循环。加工串里以 `i` 为中心的回文半径记 `p[i]`（含中心本身），它和原串里那个回文的长度差一个：**原串长度 = p[i] - 1**。原因很简单——加工串每两个真字符之间必有一个 `#`，半径每多 1，原串只多 1 个真字符。

**关键一步**：维护 `c`（当前最靠右回文的中心）和 `r`（那个回文右边界**开区间**），于是：

```cpp
len = r > i ? min(p[2 * c - i], r - i) : 1;   // 界内先抄，界外从 1 开始
while (i + len < n && i - len >= 0 && ss[i + len] == ss[i - len]) len++;
if (i + len > r) { r = i + len; c = i; }
p[i] = len;
```

两个 `min` 项缺一不可：`p[2c-i]` 是 `i` 关于 `c` 的镜像点已经算好的半径（对称性给的下界），`r-i` 是"镜像那段可能伸出了当前右边界、伸出去的部分没有任何信息"（只能保证到 `r`）。取小值之后，后面的 `while` 一律从边界外继续暴力扩，**这正是全程 O(n) 的来源**：`r` 只增不减，`while` 里成功比较的总次数不超过 `2n`。

**边界与易错**：

- `r` 是**开区间**右端（`r = i + len`，不是 `i + len - 1`），所以抄的幅度是 `r - i` 而不是 `r - i + 1`。写错一格答案会偶尔偏大，很难 debug。
- 返回值是 `max(p) - 1`，不是 `max(p)`；`p` 是"含中心的半径"，不是"直径"。
- 两套数组要开 `2m+1`：`ss[MAXN << 1]`、`p[MAXN << 1]`，`MAXN` 按原串长度 +1 给。
- `while` 的两个越界条件顺序无所谓，但必须都有；漏掉 `i - len >= 0` 会在左边界外读野内存。
- 空串 / 单字符：`n = 1` 时 `p = [1]`，返回 `1-1 = 0`，符合"最长回文长度 0"；单字符返回 1。
- 加工串必须真的写出来（这里用 `ss` 数组），不要试图在原串上原地双指针——`#` 的占位让下标计算复杂十倍。

**自测**：

```text
babad   -> 3      奇回文中心在 b(ab)a，抓"只处理奇数中心"的错
abba    -> 4      偶回文，抓"忘了插 # 、偶回文只能数到 3"的错
aaaa    -> 4      全等串，抓 r 更新写错导致的提前截断
```

本次三个都跑过，输出 `3 / 4 / 4`（另测 `abacaba -> 7`）。

**复杂度**：加工 O(n)，主循环均摊 O(n)（`r` 单调），空间 O(n) 两个数组。`|s| = 1.1e7` 时 `ss`（2200 万字节）+ `p`（2200 万个 int）约 110 MB，放静态区（BSS）而不是函数栈。

---

## 二、Code02：扩展 KMP / Z 函数模版（洛谷 P5410）

给定两个串 `a`、`b`，求

- `z[i] = LCP(b, b[i..])`，`i = 0..m-1`；
- `e[i] = LCP(b, a[i..])`（即 `a` 的 `i` 号后缀与 `b` 的最长公共前缀），`i = 0..n-1`。

输出两个数组的"权值"：`XOR_{i} (i+1) * (x[i] + 1)`，`i` 从 0 开始（所以 `i+1` 就是 1-based 下标）。

**关键观察**：Z 函数和 Manacher 是同一张图。Manacher 维护"最靠右的回文"，Z 函数维护"最靠右的、从 `b[0]` 起匹配上的段"。落到下标上，就是 `c`（这段的起点）和 `r`（开区间右端）。当 `i < r` 时，`b[i..r)` 等于 `b[i-c..r-c)`，而后者正是 `b` 的一个前缀匹配，长度由 `z[i-c]` 给出——所以 `z[i] ≥ min(z[i-c], r-i)`，界内先抄，界外暴力扩。

**关键一步**：

```cpp
z[0] = n;                                  // 只对 z 数组有这一句
len = r > i ? min(r - i, z[i - c]) : 0;    // 注意初值是 0，不是 1
while (i + len < n && s[i + len] == s[len]) len++;
if (i + len > r) { r = i + len; c = i; }
z[i] = len;
```

`eArray` 和 `zArray` 只差两处：比较的是两个**不同**的串（`a[i+len]` vs `b[len]`），以及多一个 `len < m` 的截断（`b` 比 `a` 短时 `e[i]` 不可能超过 `m`）。因为 `e` 的模板永远是 `b`，所以它复用的正是 `z` 表——**先算 `z`，再用 `z` 算 `e`，这就是"扩展 KMP"名字的来源**。

**边界与易错**：

- `z[0]` 必须手动置 `n`。不置的话 `i = 0` 进循环，`r > i` 为假，`while` 从 0 开始，会拿自己和自己比、得 `n` 没错，但 `c`/`r` 的初值（1, 1）和后续 `z[i-c]` 的下标会错位。
- `len` 的初值是 `0` 不是 `1`（Manacher 用 1，因为半径至少含中心；这里 LCP 可以真为 0）。
- `eArray` 的 `while` 里 `len < m` 不能漏，`a` 比 `b` 长时否则越界。
- **权值必须 64 位**：`(long long)(i+1) * (arr[i]+1)`，`i` 到 2e7、`arr[i]` 也到 2e7，乘起来 4e14，`int` 直接溢出（Java 原文也特意写了 `(long)`）。这是本题唯一"看着对、结果不对"的坑。
- 两个数组各开 `2e7+1`：`z`、`e` 共 160 MB，静态区。
- `z[0] = n` 会参与权值，别漏算也别多算一位。

**自测**：

```text
aaa
aa
-> 7
-> 3
```

`z = [2, 1]`，权值 `1*3 ^ 2*2 = 3 ^ 4 = 7`；`e = [2, 2, 1]`，权值 `1*3 ^ 2*3 ^ 3*2 = 3 ^ 6 ^ 6 = 3`。这是洛谷 P5410 的样例，本次跑出 `7 / 3`。再补一组 `a = "ababab"`, `b = "ab"` 时 `e = [2,0,2,0,2,0]`，可以抓"改了 `c` 却没改 `r`"的错。

**复杂度**：`zArray` O(m)，`eArray` O(n)，权值 O(n+m)；`r` 单调所以 `while` 均摊 O(1)。空间 O(n+m)。

---

## 三、Code03：将单词恢复初始状态所需的最短时间 II（力扣 3031）

每秒必须移走 `word` 的前 `k` 个字符、并在末尾补 `k` 个任意字符（补什么无所谓），问最少几秒后 `word` 能**恢复初始状态**，答案必须 > 0。`n ≤ 1e6`。

**关键观察**：第 `t` 秒之后，留在原位置上的是 `word[t*k .. n-1]`，前面 `t*k` 个字符是从别处补来的、可以随便填。所以"能恢复初始状态"等价于：**这段后缀本身就等于 `word` 的前 `n - t*k` 个字符**（后面缺的部分再补上同样的字符即可）。用 Z 函数一句话：`z[t*k] == n - t*k`，即"从 `t*k` 开始的整个后缀，正好是整串前缀"。

**关键一步**：

```cpp
zArray(word, n);
for (int i = k; i < n; i += k)          // i 从 k 开始，保证答案 > 0
    if (z[i] == n - i) return i / k;    // 第 i/k 秒就对上了
return (n + k - 1) / k;                 // 一次都没对上，只能等整串被换光
```

注意 `z[i] == n - i`（等号），不是 `>=`：`z[i]` 是 LCP，它对上了**整个剩下的后缀**才算恢复；后半句 `(n+k-1)/k` 是向上取整，因为 `n` 不一定是 `k` 的倍数。

**边界与易错**：

- 循环从 `i = k` 起，不能从 `i = 0` 起（`z[0] = n` 恒成立，会直接返回 0，违反"时间必须大于零"）。
- `k ≥ n`：循环体一次都不进，返回 `(n+k-1)/k = 1`，正确（一秒就把整串换掉了）。
- 周期串要能一秒命中：`aaaa` 配 `k = 2`，`z[2] = 2 == n-2` → 返回 1。
- `MAXN` 要 `1e6+1`——这是 LeetCode II 相对 I 加大数据量的地方，按 I 的 `1e5` 开就崩。
- 本题文件是 LeetCode 模式，提交时类名改 `Solution`、删掉 `main`；本地手测 `main` 用 `#ifndef NO_MAIN` 包住即可。

**自测**：

```text
abacaba 3 -> 2     LeetCode 样例1
abacaba 4 -> 1     LeetCode 样例2（一秒就对上）
abcbabcd 2 -> 4    LeetCode 样例3（换到整串都被换掉）
abcd 1 -> 4        无任何周期、k=1，答案必须是 n
```

本次四条都跑过，输出 `2 / 1 / 4 / 4`。

**复杂度**：Z 数组 O(n)，检查至多 `n/k` 个位置，总 O(n) 时间、O(n) 空间。

---

## Java 与 C++ 的差异

| 差异点 | Java 写法 | C++ 写法与坑 |
|---|---|---|
| 大数组 | `new char[MAXN << 1]` 在堆上 | `inline static char ss[MAXN << 1]`（C++17 类内静态，无需类外定义）；**放函数里当局部变量就是栈溢出** |
| 长度比较 | `s.length()` 本来就是 `int` | `str.size()` 是 `size_t`，直接和 `int i` 比会出 `-Wall` 符号告警，统一写 `(int) str.size()` |
| 读入 | `BufferedReader.readLine()` 读整行 | `cin >> str`（本题串内无空格，等价，还省掉 Windows 下 `\r` 的麻烦） |
| 数组权值乘法 | `(long)(i + 1) * (arr[i] + 1)` | 必须 `(long long)(i + 1) * (arr[i] + 1)`，先转再乘，顺序反了就是 int 溢出 |
| 无 main 的 LeetCode 文件 | 原 Java 只有方法 | C++ 文件补一个真 `main` 用 `#ifndef NO_MAIN` 包住，既方便本地跑也能被 tests.cpp include |
| 输出换行 | `println` | `'\n'`，别 `endl`（1e6 行反复 flush 会超时） |

<details><summary>编译、自测与验证记录（点开）</summary>

编译（w64devkit 自带 g++ 16.2.0，`-std=c++17 -O2 -Wall`）：三个文件和 `tests.cpp` 全部 **0 error、0 warning**。

```powershell
$env:TMP="$PWD\tmpdir\tmp"
../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall cpp/class103/Code01_Manacher.cpp -o tmpdir/c103_Code01_Manacher.exe
../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall cpp/class103/tests.cpp -o tmpdir/c103_tests.exe
```

`tests.cpp` 本次实跑输出：

```text
  Code01 Manacher done
  Code02 ExpandKMP done
  Code03 MinimumTimeToInitialStateII done

total checks: 46, failed: 0
all pass
```

覆盖内容：

- **Manacher**：8 个已知小例；750 个随机串（`n ≤ 60` / `n ≤ 300`，二字符表）与 O(n²) 中心扩展暴力逐位对拍；`main` 的读入输出重定向实测；`1e6` 全 `a`、`a^5e5 b a^5e5`、`(ab)^5e5` 三个 1e6 级边界；**`1.1e7` 全 `a`（P3805 上限）**。
- **扩展 KMP**：`z` 数组 500 个随机串与暴力对拍；`e` 数组 500 组随机 `(a,b)`（含 `|a| != |b|` 的 `m` 截断）与暴力对拍；`eor` 权值与暴力定义一致；全 `a` 串用解析解 `z[i] = m-i`、`e[i] = n-i` 在 **2e6** 规模上校验权值；`main` 实测 `"aaa"/"aa" -> 7, 3`。
- **LeetCode 3031**：官方 3 个样例；`n=1`、`k>n`、`k=1` 边界；400 个随机串 × 全部 `k ∈ [1, n+2]` 与"逐秒模拟腾挪"的暴力对拍；`(ab)^5e5` 周期串；`1e6` 全 `a`；以及一个**任何真后缀都匹配不上**的 1e6 串（`b` 的末尾一个 `a`）验证向上取整 `333334`。

`main` 单独跑的真实输出：

```text
babad -> 3     abba -> 4     aaaa -> 4     abacaba -> 7
aaa / aa -> 7 / 3
abacaba 3 -> 2    abacaba 4 -> 1    abcbabcd 2 -> 4    abcd 1 -> 4
```

待核实：`Code01_Manacher.cpp` 头注释把题号写作「洛谷 P3805」，`main` 用 `cin >> str` 读一个 token——若某天课件版输入带空格需改成 `getline`；本题题面保证串内无空格，暂无影响。

</details>
