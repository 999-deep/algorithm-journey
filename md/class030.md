# 030【必备】异或运算的骚操作

> 视频：[算法讲解030（B站 · 左程云）](https://www.bilibili.com/video/BV1LN411z7nu)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：全部 6 题只靠两条性质——`x ^ x = 0`（同一位上的两个 1 抵消）、`x ^ 0 = x`（0 不改变任何位），再加交换律与结合律。PPT 开场的拿球问题就是它的隐喻：每次拿两个球，黑球数量的变化只可能是 0 或 -2，所以**黑球个数的奇偶不变**；最后只剩一个球时，黑球奇数则剩黑、偶数则剩白，与白球数 `a` 无关。把一堆数异或起来，结果正是「每一位上 1 的个数奇偶性」拼成的数——找缺失数、找一个/两个出现奇数次的数，都是这句话的直接推论；最后一道再把它从「模 2」推广到「模 m」。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解003-二进制和位运算」，对应 [003 二进制和位运算](../notes/class003.html)。PPT 还特别提醒，位运算题要自己处理 32 位溢出和符号扩展；C++ 这边同样——本集真正会写错的地方几乎全在符号位，不在算法思路。

## 题目目录

- [用异或交换两数的值（课上演示）](#p1)
- [不用判断求两数的最大值（牛客）](#p2)
- [丢失的数字（LeetCode 268）](#p3)
- [只出现一次的数字（LeetCode 136）](#p4)
- [只出现一次的数字 III（LeetCode 260，两版）](#p5)
- [一种数出现少于 m 次（LeetCode 137 的通用版）](#p6)

**文件**

| 题 | 文件 | 原题 | 本地入口 |
| --- | --- | --- | --- |
| Code01 | [Code01_SwapExclusiveOr.cpp](../cpp/class030/Code01_SwapExclusiveOr.cpp) | 课上演示，原文件无链接 | `main` 直接打印 |
| Code02 | [Code02_GetMaxWithoutJudge.cpp](../cpp/class030/Code02_GetMaxWithoutJudge.cpp) | [牛客·获取最大值](https://www.nowcoder.com/practice/d2707eaf98124f1e8f1d9c18ad487f76) | `main` 打印两版结果 |
| Code03 | [Code03_MissingNumber.cpp](../cpp/class030/Code03_MissingNumber.cpp) | [LeetCode 268](https://leetcode.cn/problems/missing-number/) | 读 `n` 和 `n` 个数 |
| Code04 | [Code04_SingleNumber.cpp](../cpp/class030/Code04_SingleNumber.cpp) | [LeetCode 136](https://leetcode.cn/problems/single-number/) | 读 `n` 和 `n` 个数 |
| Code05 | [Code05_DoubleNumber1.cpp](../cpp/class030/Code05_DoubleNumber1.cpp) / [Code05_DoubleNumber2.cpp](../cpp/class030/Code05_DoubleNumber2.cpp) | [LeetCode 260](https://leetcode.cn/problems/single-number-iii/) | 读 `n` 和 `n` 个数 |
| Code06 | [Code06_OneKindNumberLessMtimes.cpp](../cpp/class030/Code06_OneKindNumberLessMtimes.cpp) | [LeetCode 137](https://leetcode.cn/problems/single-number-ii/) | 读 `n m` 和 `n` 个数 |
| 对拍 | [tests.cpp](../cpp/class030/tests.cpp) | — | 无输入，打印 `all pass` |

---

## 一、Code01：用异或交换两数的值

**关键观察**：异或没有进位，每一位各自做「模 2 加法」。所以同一位上出现两个 1 就归 0（`x ^ x = 0`），出现零个 1 就保持原样（`x ^ 0 = x`）。

**为什么三步能换**：设初始 `a = A`、`b = B`，逐步代入：

- `a = a ^ b` 之后 `a = A ^ B`，`b` 还是 `B`；
- `b = a ^ b` 之后 `b = (A ^ B) ^ B = A`；
- `a = a ^ b` 之后 `a = (A ^ B) ^ A = B`。

全程只用交换律、结合律和上面两条性质，没有用到任何数值大小关系。

**状态与不变量**：任何时刻 `a ^ b` 恒等于 `A ^ B`——第一步把这个异或值存进 `a`，第二、三步各消耗掉一份。`i == j` 时这个不变量退化成 `arr[i] ^ arr[i] = 0`，信息已经丢了，后面怎么算都回不来。

**关键一步**：

```cpp
a = a ^ b;   // a = A^B
b = a ^ b;   // b = (A^B)^B = A
a = a ^ b;   // a = (A^B)^A = B
```

**边界与易错**：

- 数组版 `swap(arr, i, j)` 在 `i == j` 时三条语句落在同一格：第一步就把它变成 0，后两步 `0 ^ 0` 还是 0，原值被彻底抹掉。原注释「当 i==j，会出错」说的就是这个，`tests.cpp` 也专门断言了这一点。
- 标量版只要 `a`、`b` 是两个不同对象就安全；即使值相同（`A == B`）也没问题，那时 `a ^ b = 0`，三步后两边仍是原值。
- 这写法只适合当理解异或的练习，生产代码用 `std::swap`：编译器直接换寄存器，更快，也没有别名下标问题。

**自测**：跑 `main`，依次输出 `10 / -2323 / 5 / 3 / 0`（本次已运行）。前两行是标量交换，中间两行是 `{3,5}` 下标 0、1 交换，最后的 `0` 是 `swap(arr,0,0)` 把自己清零——正好演示 `i == j` 的错误。

**复杂度**：时间 O(1)，额外空间 O(1)。

---

## 二、Code02：不用判断求两数的最大值

**关键观察**：把「谁大」变成一个 0/1 系数 `returnA`，答案写成 `a * returnA + b * returnB`，其中 `returnB = flip(returnA)` 与它互补。整个函数没有一条 `if`、`?:` 或 `max`。

**sign 的约定**：`sign(n) = flip(n >>> 31)`，取出符号位再翻转，于是**非负返回 1、负数返回 0**。这个约定和直觉相反（通常 1 表示负），但后面所有推导都建立在它上面。

**两版的区别**：

1. `getMax1` 只看 `c = a - b` 的符号。小数据全对，但 `a = INT_MIN`、`b = INT_MAX` 时真实差值是 `-4294967295`，32 位里溢出，`sign(c)` 读到的已经不是真实符号，于是可能返回 `a = INT_MIN`——把最小值当成了最大值。
2. `getMax2` 先看 `a`、`b` 是否异号，再决定信不信 `c`：

| 情况 | `diffAB` | `a - b` | `returnA` 取谁 |
| --- | --- | --- | --- |
| 异号且 `a >= 0` | 1 | 可能溢出，但这一支不用它 | `sa = 1`，选 a |
| 异号且 `a < 0` | 1 | 可能溢出，但这一支不用它 | `sa = 0`，选 b |
| 同号 | 0 | 不会溢出 | `sc`，看差值符号 |

关键在于：**异号时根本不需要看差值的符号**——一正一负，谁大由 `a` 的符号就能定；同号时两个数相减的结果一定落在 `int` 范围内，`c` 可靠。两种情况合成 `returnA = diffAB * sa + sameAB * sc`，两项恰好只有一项为 1。

> **注意（旧稿这里写错过）**：异号时 `a - b` 也会溢出，例如 `INT_MAX - (-1) = 2^31` 就超了，不是「绝不溢出」。`getMax2` 的正确性靠的是「异号时不用 `c`」，不是「异号时不溢出」。

**状态与不变量**：状态是三个符号位 `sa / sb / sc` 和由它们推出的 `diffAB / sameAB`；不变量是 `returnA + returnB == 1`——系数互补，所以 `a * returnA + b * returnB` 只有一项生效，不会发生乘法溢出。

**关键一步**：

```cpp
int c = a - b;                  // 可能溢出，但只在同号时被信任
int sa = sign(a), sb = sign(b), sc = sign(c);
int diffAB = sa ^ sb;           // 异号 -> 1
int returnA = diffAB * sa + flip(diffAB) * sc;
return a * returnA + b * flip(returnA);
```

**边界与易错**：

- **C++ 的 `a - b` 溢出是未定义行为**，不是 Java 那样的回绕。`getMax2` 只要不把溢出的 `c` 送去判符号，答案就仍对；但 `int c = a - b` 这一行本身在异号溢出时已经是 UB，严格说不可依赖。文件末尾注释里的提交版正是在这里改成 `uint32_t c = (uint32_t) a - (uint32_t) b`，再用 `flip(c >> 31)`，这才是完全无 UB 的写法。
- `getMax1` 在 C++ 里连「稳定地给出错误答案」都保证不了，所以 `tests.cpp` 只用不溢出的数据测它，极值只测 `getMax2`。
- `sign` 必须按无符号右移：Java 的 `>>>` 对应 `(unsigned int) n >> 31`。用有符号 `>>` 时负数右移 31 位得到 `-1`，`flip` 之后就错了。
- `flip` 的入参必须真的是 0/1；传别的值没有意义。

**自测**：跑 `main`，输出 `-2147483648`（`getMax1` 在 `INT_MIN / INT_MAX` 上的错误结果）和 `2147483647`（`getMax2` 的正确答案）（本次已运行，本机 GCC 16.2 按回绕算出了第一行；因为那是 UB，这一行只作演示，不作依据）。能抓到「以为 `a - b` 永远可信」。

**复杂度**：时间 O(1)，额外空间 O(1)，全程无分支。

---

## 三、Code03：丢失的数字（LeetCode 268）

**关键观察**：完整集合是 `0..n`，实际数组是「完整集合去掉一个数」。两个集合各异或一遍，相同的数成对抵消，只剩缺的那个。

**写法**：一个累加器装 `eorAll`（循环里异或 `i = 0..n-1`，循环后补 `n`），另一个装 `eorHas`（异或数组元素），最后 `eorAll ^ eorHas`。

**为什么不用求和**：`n(n+1)/2` 在 `n` 大时会溢出（本题 `n ≤ 10^4` 还安全，但换一题就未必）；异或只按位翻，不存在溢出，也不依赖数据范围。

**状态与不变量**：扫到第 `i` 个元素后，`eorAll` 是 `0..i` 的异或，`eorHas` 是 `nums[0..i]` 的异或。循环结束再补上 `n`，此时 `eorAll ^ eorHas` 中除缺失数外全部成对，结果就是它。

**关键一步**：

```cpp
int eorAll = 0, eorHas = 0;
for (int i = 0; i < (int) nums.size(); i++) {
    eorAll ^= i;
    eorHas ^= nums[i];
}
eorAll ^= (int) nums.size();    // 补上 n，最容易漏
return eorAll ^ eorHas;
```

**边界与易错**：

- 循环只到 `n-1`，**别忘了循环后补 `n`**；漏了这一步答案必错。
- `nums.size()` 是 `size_t`，和 `int` 的 `i` 混用会有 `-Wall` 的有符号比较警告，统一转 `int`。
- 空数组（`n = 0`）时答案是 0，代码天然正确，不用特判。
- 数据范围（已核对题面）：`1 ≤ n ≤ 10^4`、`0 ≤ nums[i] ≤ n`、元素互不相同。

**自测**：输入 `3` 和 `3 0 1`，应输出 `2`（本次已运行）。`tests.cpp` 另测了 `[0] → 1`、`[1] → 0` 两个最小边界，专门抓「漏补 n」和「空输入」。

**复杂度**：时间 O(n)，额外空间 O(1)（只有两个 `int`）。

---

## 四、Code04：只出现一次的数字（LeetCode 136）

**关键观察**：把全部元素异或起来。出现偶数次的数在异或里两两抵消成 0，最后只剩那个出现奇数次的数，再与一堆 0 异或仍是自己。

**顺带得到的结论**：一堆数异或的结果，就是「每一位上 1 的个数模 2」拼成的数。Code05 用它分组，Code06 把它推广成模 m。

**状态与不变量**：`eor` 是「已扫描前缀的异或和」，可合并：`eor(前缀1 + 前缀2) = eor(前缀1) ^ eor(前缀2)`，所以扫描顺序无关，怎么打乱都一样。

**关键一步**：

```cpp
int eor = 0;
for (int num : nums) eor ^= num;
return eor;
```

**边界与易错**：

- 这个结论只要求「其他数出现偶数次」；题面给的是「其他数恰好出现两次」，是它的特例。
- 如果出现奇数次的数有两个，全部异或只会得到 `a ^ b`，需要 Code05 的分组。
- 数据范围（已核对题面）：`1 ≤ n ≤ 3×10^4`、`-3×10^4 ≤ nums[i] ≤ 3×10^4`，`int` 足够。

**自测**：输入 `5` 和 `4 1 2 1 2`，应输出 `4`（本次已运行）。`tests.cpp` 另测了 `INT_MIN / 0 / INT_MAX` 单元素和 20 万元素的大输入。

**复杂度**：时间 O(n)，额外空间 O(1)。

---

## 五、Code05：只出现一次的数字 III（LeetCode 260，两版）

**关键观察**：数组里有两个数 `a`、`b` 出现奇数次，其余成对。全部异或得到 `eor1 = a ^ b`；因为 `a != b`，`eor1 != 0`，至少有一位是 1。

**为什么能劈成两半**：取 `eor1` 最低位的那个 1，记作 `rightOne = eor1 & -eor1`。`eor1` 在这一位是 1，说明 **`a`、`b` 在这一位上必然不同**——一个在「1 组」，一个在「0 组」。其他数成对出现，同值的两个数该位相同、必落同一组，组内自行抵消。于是只扫一遍「0 组」的异或和 `eor2`，它就是其中一个答案，另一个直接算 `eor1 ^ eor2`。

**两版文件的关系**：

- `Code05_DoubleNumber1.cpp` 是 Java 原版的逐行移植，`rightOne = (unsigned) eor1 & (0u - (unsigned) eor1)`。
- `Code05_DoubleNumber2.cpp` 对应的 Java 文件整体是注释，里面就是原作者写好的 C++ 提交版；这里把它落成可编译实现，写法是 `(unsigned) eor1 & (-(unsigned) eor1)`。两者在无符号域里等价：`-x` 就是 `2^32 - x`，即 `0u - x`。

**关键一步**：

```cpp
unsigned int rightOne = (unsigned int) eor1 & (0u - (unsigned int) eor1);
int eor2 = 0;
for (int num : nums)
    if (((unsigned int) num & rightOne) == 0) eor2 ^= num;
return { eor2, eor1 ^ eor2 };    // 顺序任意，题目接受任意顺序
```

**边界与易错（本集第二个大坑，原作者在 DoubleNumber2 里只留了「自己去查」）**：

- **`rightOne = eor1 & -eor1` 在 C++ 里不能直接写**：`eor1 == INT_MIN` 时 `-eor1` 是有符号溢出（UB）。Java 规定补码回绕，`-Integer.MIN_VALUE` 仍是 `0x80000000`，所以 Java 版没事。规避办法就是把整个式子放到 `unsigned int` 域里算——无符号取负是良好定义的。
- `eor1 == INT_MIN` 不是假想：`a = 0`、`b = INT_MIN` 时 `eor1` 就是 `INT_MIN`。本次额外补跑了 `{0, INT_MIN, 7, 7}`，两版都正确返回 `0 -2147483648`。
- `(unsigned int) num & rightOne` 必须显式转型，否则 `int & unsigned` 的整型提升容易在审阅时看花眼；比较 `== 0` 的结果本身不受影响。
- 数据范围（已核对题面）：`2 ≤ n ≤ 3×10^4`、元素覆盖完整 `int` 范围、其余元素恰好出现两次——所以 `INT_MIN` 这类值是合法输入，符号位处理是刚需。

**自测**：输入 `4` 和 `1 2 1 3`，两版都应输出 `2 3`（本次已运行）。`tests.cpp` 用 3000 组随机两奇数次数交叉验证两版，并覆盖 `{INT_MIN, INT_MAX}` 极值对、只有两个元素、20 万元素。

**复杂度**：时间 O(n)（扫两遍），额外空间 O(1)。

---

## 六、Code06：一种数出现少于 m 次（LeetCode 137 的通用版）

**关键观察**：异或是「每一位模 2 计数」；把模数换成 m，就能处理「其他数都出现 m 次」的整类问题。开 `cnts[32]`，`cnts[i]` 记第 `i` 位上一共有多少个 1。出现 m 次的数，每个为 1 的位贡献恰好 m 个 1，对 m 取模为 0，被完全抹掉；只有目标数贡献的位余数不为 0。

**为什么目标数可以「少于 m 次」而不必恰好 1 次**：取模只看余数。目标数出现 `t < m` 次，某一位上它要么贡献 0、要么贡献 `t`，`t % m = t != 0`，照样能被识别。LeetCode 137 只是 `m = 3`、`t = 1` 的特例——这正是原注释「测试题目只是通用方法的一个特例」的意思。

**关键一步**：

```cpp
for (int num : arr)
    for (int i = 0; i < 32; i++)
        cnts[i] += ((unsigned int) num >> i) & 1;   // 逻辑右移，取第 i 位
int ans = 0;
for (int i = 0; i < 32; i++)
    if (cnts[i] % m != 0) ans |= (int) (1u << i);
```

**边界与易错**：

- **`1 << 31` 是有符号左移溢出（UB）**，必须写 `(int)(1u << 31)`。`int` 装不下 `0x80000000` 的那一步是「无符号转有符号」，GCC 按补码回绕给出 `INT_MIN`；用 `1 << 31` 则连这个结果都不保证。
- **负数的 `>>` 是实现定义行为**，统一转 `unsigned` 再右移，取到的位和 Java 的算术右移结果一致（都是补码位）。
- 目标数的出现次数必须**严格小于 m**；如果恰好 m 次，它会被当成普通数一起消掉，答案是 0。`m = 1` 时 `% 1` 恒为 0，方法失效（题目不会给这种输入）。
- `cnts` 用 `int` 足够：本题 `n ≤ 3×10^4`，单个位上的 1 不会超过 `n`。
- 数据范围（已核对题面）：`1 ≤ n ≤ 3×10^4`、元素覆盖完整 `int` 范围、其余元素恰好出现三次；目标可能是 `INT_MIN`。

**自测**：输入 `4 3` 和 `2 2 3 2`，应输出 `3`（本次已运行）。本次额外补跑了目标为 `INT_MIN` 的 `{INT_MIN, INT_MIN+1, INT_MIN+1, INT_MIN+1}`（m=3），输出 `-2147483648`，第 31 位还原正确。`tests.cpp` 用 `m ∈ {2,3,5,7}` 各 1200 组随机数据，并与独立的 `map` 计数暴力交叉验证。

**复杂度**：时间 O(32n) = O(n)，空间 O(32) = O(1)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `n >>> 31` | → `(unsigned int) n >> 31`；C++ 的 `>>` 对负数是实现定义 |
| `-eor1` 可能等于 `-INT_MIN` | → `0u - (unsigned) eor1` 或 `-(unsigned) eor1`；有符号溢出是 UB |
| `1 << 31` | → `(int)(1u << 31)`；有符号左移溢出是 UB |
| 负数的 `num >> i` | → `((unsigned int) num >> i) & 1`，统一逻辑右移 |
| `int` 溢出 | Java 规定补码回绕；C++ 是 UB，Code02 的提交版因此改用 `uint32_t` 减法 |
| `Integer.MIN_VALUE` | → `INT_MIN`（`bits/stdc++.h` 已带 `<climits>`） |
| `int[]` / `new int[]{a,b}` | → `vector<int>&` 与 `{a, b}` |
| `nums.length` | → `(int) nums.size()`，避免 `size_t` 比较警告 |
| `class X { static ... }` + 类内 `main` | → `struct X { static ... }`，`main` 在类外，调用要写 `X::f(...)` |
| 提交 LeetCode | 把结构体名改成 `Solution`，签名不变 |

## 验证记录

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++ -std=c++17 -O2 -Wall`（本机 w64devkit GCC 16.2.0）逐个编译本集 8 个文件，全部 0 error、0 warning。
- demo main 本次实跑：
  - Code01：`10 / -2323 / 5 / 3 / 0`；
  - Code02：`-2147483648`（getMax1，溢出）、`2147483647`（getMax2）；
  - Code03：输入 `3` + `3 0 1` → `2`；
  - Code04：输入 `5` + `4 1 2 1 2` → `4`；
  - Code05 两版：输入 `4` + `1 2 1 3` → `2 3`；
  - Code06：输入 `4 3` + `2 2 3 2` → `3`。
- `tests.cpp` 本次实跑（约 0.65 s）输出 `all pass`，分组覆盖：Code01 2 万组随机交换 + `i==j` 清零；Code02 33×33 穷举 + 20 万组随机 + 14 组极值（极值只测 getMax2）；Code03 3000 组排列对拍 + n=200000；Code04 3000 组 + 20 万元素；Code05 3000 组两版交叉 + `INT_MIN/INT_MAX` 极值对 + 20 万元素；Code06 `m ∈ {2,3,5,7}` 各 1200 组 + 独立 `map` 暴力交叉 + `INT_MIN/INT_MAX` 目标 + 15 万元素。
- 额外补跑（不属于 `tests.cpp`，用 `tmpdir` 下的临时程序）：getMax2 的 8 组异号溢出输入（`INT_MAX,-1`、`1,INT_MIN`、`INT_MIN,INT_MAX` 等）全部返回正确；Code05 的 `eor1 == INT_MIN` 场景 `{0, INT_MIN, 7, 7}` 两版都出 `0 -2147483648`；Code06 的 `INT_MIN` 目标（m=3）出 `-2147483648`。
- 链接核对：LeetCode 268 / 136 / 260 / 137 与牛客「获取最大值」均实际打开（HTTP 200），题面与数据范围按页面记录。
- 待核实/待补：`getMax2` 的 `int c = a - b` 在异号且溢出时是 C++ UB（本机 GCC 16.2 -O2 实跑正确，但标准不保证），更稳的写法是文件末尾注释里的 `uint32_t` 减法；`tests.cpp` 的随机范围是 `|a|,|b| ≤ 1e9`，未覆盖这类输入，建议补一组，但本次按要求未改 `cpp/`。

</details>
