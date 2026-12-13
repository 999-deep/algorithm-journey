# 085【必备】数位 dp - 下

> 视频：[算法讲解085（B站 · 左程云）](https://www.bilibili.com/video/BV1uC4y1Q72c)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 区间 DP、树形 DP、状压 DP、数位 DP、DP 优化枚举，是蓝桥 A 组国赛的门槛，机试很少考这么深

**本集解决什么**：上集把「贴边链 + 自由位批量算」的骨架立起来了，这一集往骨架上挂**约束**。挂法只有三种：windy 数要记住「前一位是谁」（多一个 pre 维，还得处理前导零）；萌数要记住「前前一位和前一位」（约束变成「不许和这两位相等」，顺手学到「数反面」）；LC600 把数域搬到二进制，约束只剩「上一位是不是 1」，于是能压成 Fibonacci。最后三节换个思路——不挂状态，逐位算贡献，这是数位计数最省事的一招。

**先学什么**：PPT 第 1 页原话是「前置知识：位运算系列：003、030、031、032、033；动态规划系列：066、067、068、069；讲解084 - 数位dp-上」。位运算这里只用到 `1 << i` 和「取出第 i 位」这类基本操作（[030](../notes/class030.html) 位图、[033](../notes/class033.html) `1 << i`）；dp 那条线见 [066](../notes/class066.html) 记忆化搜索和 [069](../notes/class069.html) 状态设计。上集 [084](../notes/class084.html) 是硬前置，本集的 `free` / `pre` 语义全从那里来。

## 题目目录

- [windy 数（洛谷 P2657）](#p1)
- [萌数（洛谷 P3413）](#p2)
- [不含连续 1 的非负整数（LeetCode 600）](#p3)
- [范围内的数字计数（LeetCode 1067）](#p4)
- [每个数码各出现了多少次（洛谷 P2602）](#p5)
- [数字 1 的个数（LeetCode 233）](#p6)
- [windy 数加强版（洛谷 P13085）](#p7)

**文件**：七个实现文件 [Code01_WindyNumber.cpp](../cpp/class085/Code01_WindyNumber.cpp)、[Code02_MengNumber.cpp](../cpp/class085/Code02_MengNumber.cpp)、[Code03_IntegersWithoutConsecutiveOnes.cpp](../cpp/class085/Code03_IntegersWithoutConsecutiveOnes.cpp)、[Code04_DigitCount1.cpp](../cpp/class085/Code04_DigitCount1.cpp)、[Code04_DigitCount2.cpp](../cpp/class085/Code04_DigitCount2.cpp)、[Code04_DigitCount3.cpp](../cpp/class085/Code04_DigitCount3.cpp)、[FollowUpWindy.cpp](../cpp/class085/FollowUpWindy.cpp)；对拍在 [tests.cpp](../cpp/class085/tests.cpp)。

---

## 一、windy 数（洛谷 P2657）

**关键观察**：约束只看相邻两位，所以状态就三样：还剩几位、**前一位是谁**、是否已经松绑。麻烦的是前导零——最高位前面那几位「没放数字」的位置不能当成 0 参与 `Δ ≥ 2` 的判断，否则 `07` 就被当成 `0` 和 `7` 相邻了。解法是用哨兵 10 表示「还没放过数字」。

**关键一步**：哨兵把「一个数字也不放」和「真的放了 0」拆成两条完全不相交的路径，顺带解决了「最高位不能取 0」。它最后走到 `len == 0` 的那一条，代表的就是数字 0 本身——所以 `cnt(0)` 返回 1，`cnt(num)` 把 0 也算了一个，靠区间相减抵消。

```cpp
static int f(int num, int offset, int len, int pre, int free) {
    if (len == 0) return 1;
    if (dp[len][pre][free] != -1) return dp[len][pre][free];
    int cur = num / offset % 10, ans = 0;
    if (free == 0 && pre == 10) {                 // 正在 num 的最高位
        ans += f(num, offset / 10, len - 1, 10, 1);      // 一个数字也不放
        for (int i = 1; i < cur; i++) ans += f(num, offset / 10, len - 1, i, 1);
        ans += f(num, offset / 10, len - 1, cur, 0);     // 贴住最高位
    }
    // free == 0 && pre != 10：i 满足 i <= pre-2 || i >= pre+2 才走
    // free == 1：同上，但不用和 cur 比大小
    return dp[len][pre][free] = ans;
}
```

**边界与易错**：
- 最高位那一支从 `i = 1` 起，0 不能当首位。
- 相邻判断写 `i <= pre - 2 || i >= pre + 2`，改成「差 ≤ 2」就反了。
- `build(len)` 要清 `[0, len] × [0, 10]`，pre 的 10 这一格别漏。
- `[1, 10]` 的答案是 9：1~9 都是，**10 不是**（|1-0| = 1）。旧笔记把这个例子写错了。
- `num == 0` 提前 return 1，否则 len 算出来是 1、offset 是 1，也能跑但别绕这个弯。

**自测**：`[1,10]` → 9，`[25,50]` → 20，`[1,1]` → 1，`[10,10]` → 0。

**复杂度**：状态 `len × 11 × 2`，每状态 10 次转移 → O(len × 11 × 2 × 10)，`len ≤ 10`，常数级。

---

## 二、萌数（洛谷 P3413）

**关键观察**：回文长度 ≥ 4 一定内含长度 2 或 3 的回文（一层层剥中心），所以「有没有回文子串」等价于「有没有相邻两位相等，或隔一位相等」。于是状态只要记前一位 p 和前前一位 pp，判断 `cur != pp && cur != p`。

**关键一步**：正面数「萌数」要处理「第一次变萌」的分支，很别扭；反过来数**非萌数**（一路都不踩相等），然后拿总数减掉。非萌数正好等于 `f(...)` 的结果，它在 `len == 0` 时返回 1（这个数本身不萌）——这 1 就是干净的那一截。

```cpp
int all = 0;                                  // 这里放的是 num 本身，不是 num+1
for (int i = n - 1, base = 1; i >= 0; i--) { all = (all + base * (num[i]-'0')) % MOD; base = base*10 % MOD; }
build(n);
return (all - f(num, 0, 10, 10, 0) + MOD) % MOD;   // f 数的是非萌数

// f 里唯一的新条件
if (pp != cur && p != cur) ans = (ans + f(num, i+1, p, cur, 1)) % MOD;
```

**关键一步里的坑**：`all` 用的是 `num` 而不是 `num + 1`，所以 `cnt(num)` 实际数的是 **[0, num) 的萌数**，差一个端点。区间答案靠 `cnt(r) - cnt(l) + check(l)` 把这个端点补回来——`check(l)` 单独判断 l 自己萌不萌。这不是笔误，`cntFixed` 就是把它改成从 1 起算的对照版，单看 `cnt` 时用 `cntFixed`。

**边界与易错**：
- `l` 可能写成 `"0"` 这种带前导零的形式，`num[0] == '0'` 直接返回 0。
- `all` 的累乘、减法都要先 `+ MOD` 再取模。
- `build(n)` 里的 n 是字符串长度，dp 只清到 `n-1`。
- `check` 既查「隔一位」也查「相邻」，两处都要，别只扫一种。
- l、r 长度到 1000，只能读成 string，别想把它们转成整数。

**自测**：`[1,10]` → 0，`[1,9]` → 0（全是单个数字），`[1,20]` → 1（只有 11），`[1,100]` → 10（11~99 九个 + 100 里的 `00`）。

**复杂度**：状态 `n × 11 × 11 × 2`，每状态 10 次转移 → O(n × 11 × 11 × 2 × 10)，n ≤ 1001，记忆化后很快。

---

## 三、不含连续 1 的非负整数（LeetCode 600）

**关键观察**：把数域搬到二进制，约束只剩「不能出现相邻的两个 1」。于是「剩下的 len 位随便填、不许连续 1」的种类数只跟 len 有关，而且是 Fibonacci：`cnt[len] = cnt[len-1] + cnt[len-2]`（这一位填 0、或者填 1 则下一位必须 0）。

**关键一步**：贴着 num 的二进制从高位往下走。遇到 num 第 i 位是 1，就说明「这一位取 0、后面自由」的那些数全部 ≤ num，一口气记上 `cnt[i]`；然后还要检查 num 自己的上一位是不是也是 1——是的话，贴着走的路立刻断，直接返回；不是就继续往下。

```cpp
int f(int cnt[], int num, int i) {
    if (i == -1) return 1;                        // num 自身合法
    int ans = 0;
    if ((num >> i) & 1) {
        ans += cnt[i];                            // 这一位取 0，后面 i 位自由
        if (((unsigned)num >> (i + 1)) & 1) return ans;   // 贴着走已经 11，断了
    }
    return ans + f(cnt, num, i - 1);
}
```

**边界与易错**：
- 原 Java 写 `1 << (i+1)`，i 到 30 时 `1 << 31` 在 C++17 是未定义行为，统一改成右移取位。
- `cnt[0] = 1`（没有位可填，算 1 种）、`cnt[1] = 2`（填 0 或 1）。
- n = 0 要返回 1（0 自己合法），别让 i 从 -2 起。
- 从第 30 位开始扫，1e9 只用到 30 位，多扫几位不影响。
- 迭代版 `findIntegers2` 是同一件事：`i == -1` 时 `ans++` 再 break——那个 `++` 就是递归里的 `return 1`。

**自测**：5 → 5（0,1,2,4,5），3 → 3（0,1,2），0 → 1，1 → 2，1e9 → 2178309。

**复杂度**：O(31) 时间、O(31) 空间，与 n 的大小无关。

---

## 四、范围内的数字计数（LeetCode 1067）

**关键观察**：这一问完全不用挂状态，逐位算贡献更快：把 num 拆成 `left | cur | right` 三段，这一位上数码 d 出现 `left × right` 次，再根据 cur 和 d 的大小补一截尾巴。

**关键一步**：三种情况一次说清——`cur > d` 时高位可以取满，额外加 `right`；`cur == d` 时高位只有一部分能取到 d，额外加 `num % right + 1`；`cur < d` 时这一位根本到不了 d，不加。`d == 0` 时左边不能全取（前导零不算数），`left--` 一下。

```cpp
for (long long right = 1, tmp = num, left, cur; tmp != 0; right *= 10, tmp /= 10) {
    left = tmp / 10;
    cur = tmp % 10;
    if (d == 0) left--;                       // 扣掉前导零
    ans += left * right;
    if (cur > d)        ans += right;
    else if (cur == d)  ans += num % right + 1;
}
```

**边界与易错**：
- 全部用 long long：`left × right` 在 1e9 量级就出 int 范围。
- `count` 数的是 `[1, num]`，区间靠 `count(b) - count(a-1)`；`a - 1` 可能是 0，`count(0, d)` 自然返回 0。
- `d == 0` 时 `left` 会减到 -1（num 只有一位时），后面靠 `cur > d` 那支补回来，别看成 bug。
- 前导零的处理只在这一处：`d == 0` 才减，`d != 0` 千万别减。
- `d` 可以取 0~9 任意值，别默认非零。

**自测**：`d=1, a=1, b=13` → 6（1,10,11,12,13 里的 1 共 6 个）；`d=0, a=1, b=10` → 1（只有 10 里那个 0）。

**复杂度**：O(log num) 时间、O(1) 空间。

---

## 五、每个数码各出现了多少次（洛谷 P2602）

**关键观察**：和上一题是同一套逐位贡献，区别只有两个：要 0~9 各跑一遍，以及 `a, b` 上到 1e12。

**关键一步**：把参数一路提到 long long：`count(long long num, int d)`，主程序 `for d = 0..9` 输出 `count(b, d) - count(a - 1, d)`。逻辑一个字不改。

```cpp
static long long count(long long num, int d) {
    long long ans = 0;
    for (long long right = 1, tmp = num, left, cur; tmp != 0; right *= 10, tmp /= 10) {
        left = tmp / 10;
        cur = tmp % 10;
        if (d == 0) left--;
        ans += left * right;
        if (cur > d)       ans += right;
        else if (cur == d) ans += num % right + 1;
    }
    return ans;
}
```

**边界与易错**：
- 1e12 时 `left × right` 到 1e11，`ans` 累计到 1e12 量级，全程 long long。
- `a = 1` 时 `a - 1 = 0`，`count(0, d)` 返回 0，别特判。
- 输出十个数字，空格分隔、末尾别多一个空格。
- 数码 0 的那一路仍然要 `left--`，减了才对。

**自测**：`[1,1000]` → `192 301 300 300 300 300 300 300 300 300`（0 出现 192 次，1 出现 301 次，2~9 各 300 次）。

**复杂度**：O(10 log b) 时间、O(1) 空间。

---

## 六、数字 1 的个数（LeetCode 233）

**关键观察**：d 固定为 1，是上一题的退化版，一行就调通。

**关键一步**：`countDigitOne(n) = count(n, 1)`。唯一要改的是类型：原 Java 用 int 的 `right`，循环最后一步 `right *= 10` 在 1e9 时会越界（Java 靠回绕碰巧对，C++ 是 UB），所以 right 也提成 long long。

```cpp
int countDigitOne(int n) {
    return (int)count(n, 1);        // count 内部全 long long
}
```

**边界与易错**：
- n = 0 → 0（`count` 的循环一次都不进）。
- `right *= 10` 必须 long long，否则 1e9 那一轮就炸。
- 返回值收窄回 int 是安全的：1e9 以内的答案 ≤ 9e8。
- 别把 `num % right + 1` 写成 `num % right`，差 1。

**自测**：13 → 6，0 → 0，1e9 → 900000001。

**复杂度**：O(log n) 时间、O(1) 空间。

---

## 七、windy 数加强版（洛谷 P13085）

**关键观察**：约束一个字都没变，只是范围从 1e9 抬到 1e18。这种题就考一件事——**你上一题的类型选对没有**。

**关键一步**：`num`、`offset`、`dp` 的值、`ans` 全换 long long，`MAXLEN` 从 11 提到 21，逻辑逐行照抄。

```cpp
static const int MAXLEN = 21;
inline static long long dp[MAXLEN][11][2];

static long long cnt(long long num) {
    if (num == 0) return 1;
    long long len = 1, offset = 1, tmp = num / 10;
    while (tmp > 0) { len++; offset *= 10; tmp /= 10; }
    build((int)len);
    return f(num, offset, (int)len, 10, 0);
}
```

**边界与易错**：
- 1e18 是 19 位，MAXLEN = 21 才有余量；照抄 11 会越界。
- 计数结果可能接近 1e18，`int` 直接崩，`long long` 够（windy 数个数不超过总数）。
- `build(len)` 里的 int / long long 混用不报错，但别再拿 len 当 int 用去乘 offset。
- 别顺手改 `i <= pre - 2 || i >= pre + 2`，改了答案就变。

**自测**：`[1,10]` → 9，`[1,1]` → 1，和大范围版对同一区间答案必须一致。

**复杂度**：同 windy，O(19 × 11 × 2 × 10)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| int 溢出 | Java 的 int 乘法是定义好的回绕，C++ 有符号溢出是 UB。LC233 的 `right *= 10`、数码计数的 `left * right` 必须 long long |
| `1 << 31` | Java 里是负数（有符号），C++17 里直接未定义；二进制那题统一用 `(num >> i) & 1` 取位 |
| 大数 | P3413 的 l、r 长度到 1000，只能 string；long long 顶到 1e18 就不够了 |
| 全局静态 dp | `inline static`（C++17）才有定义，否则多处引用 undefined reference |
| 字符串取字符 | Java `num.charAt(i)` ↔ C++ `num[i]` |
| main | Java 无 main，C++ 用 `#ifndef NO_MAIN` 包住，提交 LeetCode 时整段删掉 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：七个实现文件 + `tests.cpp` 逐个 `g++ -std=c++17 -O2 -Wall`，全部 0 error、0 warning。
- main 本次实跑输出：
  - Code01 windy：`1 10` → `9`；`25 50` → `20`；`1 1` → `1`；`10 10` → `0`。
  - Code02 萌数：`1 10` → `0`；`1 9` → `0`；`1 20` → `1`；`1 100` → `10`。
  - Code03 LC600：`5` → `5`；`3` → `3`；`0` → `1`；`1` → `2`；`1000000000` → `2178309`。
  - Code04_1 LC1067：`1 1 13` → `6`；`0 1 10` → `1`。
  - Code04_2 P2602：`1 1000` → `192 301 300 300 300 300 300 300 300 300`。
  - Code04_3 LC233：`13` → `6`；`0` → `0`；`1000000000` → `900000001`。
  - FollowUpWindy：`1 10` → `9`；`1 1` → `1`。
- `tests.cpp` 本次实跑：七项全部 OK（含 LC233 的 1e9 边界、P2602 的 1e12 边界、FollowUp 的 1e18 边界），末尾 `all pass`。
- 待核实：P13085 的 a、b 上界按代码注释取 1e18；若题面上界更大，`MAXLEN` 还要跟着加。

</details>
