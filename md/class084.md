# 084【必备】数位 dp - 上

> 视频：[算法讲解084（B站 · 左程云）](https://www.bilibili.com/video/BV1cC4y1Q7r3)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 区间 DP、树形 DP、状压 DP、数位 DP、DP 优化枚举，是蓝桥 A 组国赛的门槛，机试很少考这么深

**本集解决什么**：数位 dp 这一套，说白了就两件事——**贴着 num 走的那条前缀链**，和**松绑之后自由位的批量算**。PPT 第 2 页的原话是「尝试的方式就是线性展开，在每一位上，可能性的整理、排列组合」，第 3 页又说「推荐记忆化搜索的方式，位数一多就挂缓存」。这一集四道题，前两题把「自由位怎么批量算」讲透（一个是纯排列组合，一个是把「前导零」这一维摘掉），后两题上「贴着走」的链，其中第 4 题顺带把「用了哪些数字」做成位图状态。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解003、030、031、032、033 - 位运算基础；讲解066、067、068、069 - 动态规划基础」。位运算那条线只用到最基础的三样：[003](../notes/class003.html) 的二进制、[030](../notes/class030.html) 的位图表示集合、[033](../notes/class033.html) 的 `1 << i`；dp 那条线看 [066](../notes/class066.html) 记忆化搜索、[069](../notes/class069.html) 状态设计。数位 dp 只是把 dp 的「位置」换成了「第几位」。

## 题目目录

- [统计各位数字都不同的数字个数（LeetCode 357）](#p1)
- [最大为 N 的数字组合（LeetCode 902）](#p2)
- [统计整数数目（LeetCode 2719）](#p3)
- [完全没有重复的数字个数（LeetCode 2376）](#p4)
- [至少有 1 位重复的数字（LeetCode 1012）](#p5)

**文件**：前四节各一文件 [Code01_CountNumbersWithUniqueDigits.cpp](../cpp/class084/Code01_CountNumbersWithUniqueDigits.cpp)、[Code02_NumbersAtMostGivenDigitSet.cpp](../cpp/class084/Code02_NumbersAtMostGivenDigitSet.cpp)、[Code03_CountOfIntegers.cpp](../cpp/class084/Code03_CountOfIntegers.cpp)、[Code04_CountSpecialIntegers.cpp](../cpp/class084/Code04_CountSpecialIntegers.cpp)；第 4 题的补集版另存 [Code04_NumbersWithRepeatedDigits.cpp](../cpp/class084/Code04_NumbersWithRepeatedDigits.cpp)（对应 LeetCode 1012，逻辑是同一份）；对拍在 [tests.cpp](../cpp/class084/tests.cpp)。

---

## 一、统计各位数字都不同的数字个数（LeetCode 357）

**关键观察**：这题不用数位 dp，因为「≤ n 位」这个条件比「≤ 某个数」松得多，答案只跟位数有关。长度 k 的合法数 = 首位 9 种（1~9）× 第二位 9 种（0~9 去掉首位）× 第三位 8 种 × ……，是标准的**排列组合批量算**。

**关键一步**：从 k = 2 起，第 k 位能选的数字个数是 11 - k，所以用一个滚动变量 `s` 记录「长度恰为 k 的个数」，边乘边累加。

```cpp
int ans = 10;                                   // 1 位：0~9 共 10 个
for (int s = 9, i = 9, k = 2; k <= n; i--, k++) {
    s *= i;                                     // 第 k 位剩 i 个可选
    ans += s;
}
```

**边界与易错**：
- `n == 0` 要单独返回 1（0 这个数本身），别落进循环。
- 首位不能是 0，所以 1 位是 10 种，2 位是 9×9 而不是 10×9。
- n 很大时 s 会一路乘到 0，再加就都是 0，自然收敛——不用特判。
- 题目 n ≤ 8，`int` 够；n 若是 10 以上，答案早就到 8877691 封顶了。

**自测**：n = 0 → 1，n = 1 → 10，n = 2 → 91，n = 3 → 739，n = 8 → 2345851。

**复杂度**：O(n) 时间、O(1) 空间。

---

## 二、最大为 N 的数字组合（LeetCode 902）

**关键观察**：标准数位 dp 只讲「贴着 num 走 / 已松绑」两态不够——还得知道**前面到底有没有真的放过数字**，否则前导零会被当成一个用过的 0 参与判断。这就是 `fix` 这一维的来历。原始版 f1 三个状态 `free`、`fix`、`len` 一起上，正确但重复。

**关键一步**：把 f1 拆成两半——「位数不足的全靠批量算」+「位数相等的只沿一条链走」。位数不足的：`cnt[k] = m^k`（m 是可选数字个数），k = 1..len-1 全累加；等长的用 f2，只保留「前面和 num 完全一样」这一种状态，遇到 `i < cur` 就直接加 `cnt[len-1]`，遇到 `i == cur` 才递归，`i > cur` 直接断。

```cpp
int ans = 0;
for (int i = m, k = 1; k < len; k++, i *= m) { ans += i; }   // 位数不足的
return ans + f2(digits, cnt, num, offset, len);              // 等长的贴着走

static int f2(...) {
    if (len == 0) return 1;                    // num 自己
    int cur = (num / offset) % 10;
    int ans = 0;
    for (int i : digits) {
        if (i < cur)       ans += cnt[len - 1];
        else if (i == cur) ans += f2(...);
        else               break;
    }
}
```

`cnt[0] = 1` 和 f2 的 `len == 0 → 1` 必须是同一个含义（前缀定了、后面没了，算 1 种），两处对不上就少 1 或多 1。

**边界与易错**：
- 原题的 `num` 自己也要算进去，f2 里靠 `len == 0 → 1` 兜住。
- 不能有前导零：digits 里没有 `0`，所以位数不足的部分只能用「m^k」算，不能从 nums 里挑。
- `cnt[len-1]` 的下标：这一位确定了、剩 len-1 位自由，正好是 cnt[len-1]。
- `i > cur` 必须 `break`（digits 升序），别 continue。
- num 可以是 1e9，`offset` 用 int 够。

**自测**：`digits = {1,3,5,7}, num = 100` → 20（1 位 4 个 + 2 位 16 个，3 位最小 111 已超）。`num = 1` → 1，`num = 9` → 4。`digits = {9}, num = 1e9` → 9（9, 99, …, 999999999）。

**复杂度**：位数不足部分 O(len)，链上每层 O(m) → O(m·len) 时间，O(len) 空间。

---

## 三、统计整数数目（LeetCode 2719）

**关键观察**：`[num1, num2]` 转成 `f(num2) - f(num1) + check(num1)`——f(x) 数的是「所有位数 ≤ len(x) 且数位和达标」的串，前导零把它自动扩展成了「0 ~ x 全体」。剩下就是 `f(i, sum, free)` 的标准三层：走到第 i 位、已累加 sum、是否已松绑。

**关键一步**：两条剪枝，没有它们记忆化等于白挂。一条向上：`sum > max` 直接 0；一条向下：`sum + (len-i)*9 < min` 也直接 0（后面全填 9 都追不上）。有了这两条，`dp[i][sum][free]` 的 sum 永远落在 `[0, max]`，所以 `build()` 清表也只清这一段。

```cpp
static int f(int i, int sum, int free) {
    if (sum > max) return 0;
    if (sum + (len - i) * 9 < min) return 0;
    if (i == len) return 1;
    if (dp[i][sum][free] != -1) return dp[i][sum][free];
    int cur = num[i] - '0', ans = 0;
    if (free == 0) {
        for (int pick = 0; pick < cur; pick++) ans = (ans + f(i+1, sum+pick, 1)) % MOD;
        ans = (ans + f(i+1, sum+cur, 0)) % MOD;
    } else {
        for (int pick = 0; pick <= 9; pick++) ans = (ans + f(i+1, sum+pick, 1)) % MOD;
    }
    return dp[i][sum][free] = ans;
}
```

**边界与易错**：
- 换 `num` 之后必须重新 `build()`，否则上一轮的缓存串味（这是最容易漏的一句）。
- `min` / `max` 这两个全局变量会和 `std::min` / `std::max` 重名，函数里别再用 `min(...)`。
- 反正要减，先 `+ MOD` 再取模。
- `num1` 本身要单独 `check()` 加回来，不然 `[num1, num2]` 少一头。
- 0 这个数会被 f 算进「全前导零」那条路，但它同时出现在 f(num2) 和 f(num1) 里，相减就抵掉了，不用特判。

**自测**：`num1 = "1", num2 = "12", min = 1, max = 8` → 11。`"1","5",1,5` → 5。`"1","1",1,1` → 1。`"1","1000",1,9` → 220。

**复杂度**：状态 `len × max_sum × 2` ≤ 23×401×2，每状态 10 次转移 → 常数级；空间同阶。

---

## 四、完全没有重复的数字个数（LeetCode 2376）

**关键观察**：要求和 357、902 一样，「位数少的」批量算，「等长的」贴一条链。多了个 `status` 位图（10 个数字），记哪些数字已经被用过——这是「每一位不同」这个约束唯一需要的额外状态。

**关键一步**：`cnt[i]` 的含义要抠准：**前缀非空、一共 len 位、还剩 i 位没定**，可填的数字从 `10 - (len - i)` 起连乘。所以 len = 4 时 `cnt[3] = 9*8*7`、`cnt[1] = 7`、`cnt[0] = 1`。等长部分最高位单独处理：`first - 1` 是因为首位不能取 0，`1 << first` 是最高位已占用。

```cpp
vector<int> cnt(len); cnt[0] = 1;
for (int i = 1, k = 10 - len + 1; i < len; i++, k++) cnt[i] = cnt[i-1] * k;
int ans = 0;
if (len >= 2) { ans = 9; for (int i = 2, a = 9, b = 9; i < len; i++, b--) { a *= b; ans += a; } }
int first = n / offset;
ans += (first - 1) * cnt[len - 1];              // 最高位取 1..first-1
ans += f(cnt, n, len - 1, offset / 10, 1 << first);   // 最高位取 first，继续贴
```

**边界与易错**：
- 最高位那段是 `first - 1`，写成 `first` 就把 0 开头的数算进来了。
- `cnt` 的下标从 `len-1` 起，`cnt[len]` 不参与计算。
- f 里 `len == 0` 返回 1 代表 n 自己；n 的各位不同它才该被加，靠链上「status 已占用就断」自动保证。
- 位图用 `1 << cur`，cur ≤ 9，int 够；别写成 `1 << status`。
- 1012 是它的补集：`n - countSpecialNumbers(n)`，实现文件里那份复制逻辑就是为了单独提交。

**自测**：n = 1 → 1，n = 9 → 9，n = 10 → 10，n = 20 → 19（排除 11），n = 999999999 → 5611770。补集版：n = 1 → 0，n = 11 → 1，n = 100 → 10（11~99 九个 + 100）。

**复杂度**：链长 len ≤ 10，每层最多 10 个分支、状态含 2^10 位图 → 时间 O(len × 2^10)，空间 O(len × 2^10)（本实现是纯递归，没挂缓存，常数极小）。

---

## 五、至少有 1 位重复的数字（LeetCode 1012）

**关键观察**：正面数「至少一位重复」要追「重复是从哪一位开始出现的」，多出一大堆没用的状态；它的补集恰恰是上一题的「每一位都不同」。所以 `答案 = n - countSpecialNumbers(n)`，一行都不新想。

**关键一步**：原 Java 就是在 LeetCode 提交时把上一题的实现整段复制过来、返回值改成 `n - 结果`。本仓库保留了这个形态：[Code04_NumbersWithRepeatedDigits.cpp](../cpp/class084/Code04_NumbersWithRepeatedDigits.cpp) 里是同一份 `cnt` / `first` / `f` 的复制，只换了最后一行。

```cpp
int numbersWithRepeatedDigits(int n) {
    return n - countSpecialNumbers(n);      // 补集，其余逻辑原样复制
}
```

**边界与易错**：
- 区间是 `[1, n]`，不含 0；`countSpecialNumbers` 数的就是 1~n，别把 0 当成一位数加进去。
- n = 1 时答案是 0（单个数字不会重复），别指望代码抛异常。
- 因为 `countSpecialNumbers(n) ≤ n`，减法不会为负，不用 `+MOD`。
- 两份逻辑必须是同一份——改其中一份忘了另一份，两个题就对不上了。
- 提交 LeetCode 1012 时类名要改 `Solution`，方法名是 `numDupDigitsAtMostN`（本仓库保留原名便于对拍）。

**自测**：n = 100 → 10（11~99 九个 + 100 里的两个 0），n = 11 → 1，n = 1 → 0。

**复杂度**：同上一题，O(len × 2^10)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 全局静态变量 | 原 Java 的 `static int min, max, len;` 在 C++ 里必须写 `inline static`（C++17），否则多处引用报 undefined reference |
| 字符串按下标取字符 | Java `num.charAt(i) - '0'` ↔ C++ `num[i] - '0'`，`string` 别混成 `char[]` |
| 变量名遮蔽 | `min` / `max` 当变量名会挡住 `std::min` / `std::max`，本文件里没调用所以编译过 |
| 位图 | 两边都是 int + `1 << i`；Java 的 `1 << 31` 是负数，C++ 里同样别越界 |
| main | 原 Java 没有 main，C++ 版加了 `#ifndef NO_MAIN` 包住的 main，提交 LeetCode 时用 `-DNO_MAIN` 或删掉 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：五个实现文件 + `tests.cpp` 逐个 `g++ -std=c++17 -O2 -Wall`，全部 0 error、0 warning。
- main 本次实跑输出：
  - Code01：`0,1,2,3,8` → `1 / 10 / 91 / 739 / 2345851`。
  - Code02：`{1,3,5,7}, 100` → `20`；`num=1` → `1`；`num=9` → `4`；`{9}, 1e9` → `9`。
  - Code03：`"1","12",1,8` → `11`；`"1","5",1,5` → `5`；`"1","1",1,1` → `1`；`"1","1000",1,9` → `220`。
  - Code04（2376）：`1 / 9 / 10 / 20 / 999999999` → `1 / 9 / 10 / 19 / 5611770`。
  - Code04（1012）：`100 / 11 / 1` → `10 / 1 / 0`。
- `tests.cpp` 本次实跑：`all pass`（小数据穷举对数位 dp 的每个状态，含 1e9 量级边界）。
- 待核实：无。LC 2719 的 `max_sum ≤ 400`、LC 2376 的 `n ≤ 1e9`（10 位）都按题面复核过，数组开够了。

</details>
