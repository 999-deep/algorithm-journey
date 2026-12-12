# 049【必备】滑动窗口技巧与相关题目

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

这一集是滑动窗口的「题型总览」。七个文件背后只有一条共同前提：**右边界 `r` 单调右移时，左边界 `l` 也只会单调右移、绝不回退**。有了这条单调性，每个元素最多进窗口一次、出窗口一次，`O(n^2)` 的枚举就被摊还成 `O(n)`。

按窗口要优化的目标，这七题可以分三组：

- **最短达标窗口**（窗口越大越容易达标）：`Code01_MinimumSizeSubarraySum`（和 `>= target`）、`Code03_MinimumWindowSubstring`（覆盖 `t`）、`Code05_ReplaceTheSubstringForBalancedString`（吃掉所有超出 `n/4` 的字符）。
- **最长合法窗口**（窗口越大越容易违规）：`Code02_LongestSubstringWithoutRepeatingCharacters`（无重复）、`Code06_SubarraysWithKDifferentIntegers`（不同种类数，用「至多 k − 至多 k−1」拆）、`Code07_LongestSubstringWithAtLeastKRepeating`（枚举种类数后才有单调性）。
- **环形窗口**：`Code04_GasStation`（把数组接到 `2n`，窗口是「从 `l` 出发能开到的范围」，失败时 `l` 直接跳到 `r+1`）。

题目标题取自 PPT 文件名 `算法讲解049【必备】滑动窗口技巧与相关题目.pptx`。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 长度最小的子数组 | LeetCode 209 | [Code01_MinimumSizeSubarraySum.cpp](../cpp/class049/Code01_MinimumSizeSubarraySum.cpp) | 函数题；本地 `main` 读 `target n` 与 `n` 个数，输出最短长度 |
| 无重复字符的最长子串 | LeetCode 3 | [Code02_LongestSubstringWithoutRepeatingCharacters.cpp](../cpp/class049/Code02_LongestSubstringWithoutRepeatingCharacters.cpp) | 函数题；本地 `main` 读一个串，输出最长长度 |
| 最小覆盖子串 | LeetCode 76 | [Code03_MinimumWindowSubstring.cpp](../cpp/class049/Code03_MinimumWindowSubstring.cpp) | 函数题；本地 `main` 读 `s t`，输出最短覆盖子串（无解输出空行） |
| 加油站 | LeetCode 134 | [Code04_GasStation.cpp](../cpp/class049/Code04_GasStation.cpp) | 函数题；本地 `main` 读 `n`、`n` 个 `gas`、`n` 个 `cost`，输出起点或 `-1` |
| 替换子串得到平衡字符串 | LeetCode 1234 | [Code05_ReplaceTheSubstringForBalancedString.cpp](../cpp/class049/Code05_ReplaceTheSubstringForBalancedString.cpp) | 函数题；本地 `main` 读一个只含 `QWER` 的串，输出最小替换长度 |
| K 个不同整数的子数组 | LeetCode 992 | [Code06_SubarraysWithKDifferentIntegers.cpp](../cpp/class049/Code06_SubarraysWithKDifferentIntegers.cpp) | 函数题；本地 `main` 读 `n k` 与 `n` 个数（值 `1..n`），输出子数组个数 |
| 至少有 K 个重复字符的最长子串 | LeetCode 395 | [Code07_LongestSubstringWithAtLeastKRepeating.cpp](../cpp/class049/Code07_LongestSubstringWithAtLeastKRepeating.cpp) | 函数题；本地 `main` 读 `s k`，输出最长长度 |
| 本集对拍/边界测试 | — | [tests.cpp](../cpp/class049/tests.cpp) | 七题暴力对拍 + 最大数据边界 + 两份独立实现交叉验证，输出 `all pass` |

类名（`Code01_MinimumSizeSubarraySum` … `Code07_LongestSubstringWithAtLeastKRepeating`）、方法名（`minSubArrayLen` / `lengthOfLongestSubstring` / `minWindow` / `canCompleteCircuit` / `balancedString` / `subarraysWithKDistinct` / `numsOfMostKinds` / `longestSubstring`）、变量名（`l r sum ans start len debt cnts collect satisfy require last`）与**全部中文注释、题目链接**均按原 java 保留。七题都是 **LeetCode 模式**：提交时把结构体名改成 `Solution`；文件里的 `main` 只是本地自测入口，全部被 `#ifndef NO_MAIN` 包住，`tests.cpp` 用 `#define NO_MAIN` 包含它们。

---

## 一、长度最小的子数组：`Code01_MinimumSizeSubarraySum`

### 题目描述

给定全是正整数的数组 `nums` 和正整数 `target`，求「元素和 `>= target`」的最短连续子数组长度，不存在返回 `0`。

### 思路推导（保留原作者顺序）

原作者没有写「`sum >= target` 就记答案、再缩左边界」的常见写法，而是**先把窗口缩到不能再缩，再记答案**：

```java
sum += nums[r];
while (sum - nums[l] >= target) {
    // sum : nums[l....r]
    // 如果l位置的数从窗口出去，还能继续达标，那就出去
    sum -= nums[l++];
}
if (sum >= target) {
    ans = Math.min(ans, r - l + 1);
}
```

`while` 的条件是 `sum - nums[l] >= target`，意思是「把 `nums[l]` 踢出去之后仍然达标」。只要这个条件成立，`nums[l]` 就是多余的，踢掉一定让窗口更短，所以放心踢。循环停下来时，`[l..r]` 就是以 `r` 结尾的**最短达标窗口**——再踢一个就不达标了。

这样写的好处是每个 `r` 只更新一次答案，不用在收缩过程中反复取 `min`；两种写法的结果完全一致，但这一版把「最短」这个不变量摆在了明面上。

### 状态定义

- 窗口 `[l, r]`，`sum = nums[l] + ... + nums[r]`。
- 不变量：循环结束时，`[l, r]` 是以 `r` 结尾的、和 `>= target` 的最短窗口（若 `sum < target` 则不存在这样的窗口）。

### 转移

每步 `r++` 把 `nums[r]` 并进来，`sum` 只增；`while` 里的 `l++` 让窗口只减。两者都不回退，所以总操作次数 `O(n)`。

### 复杂度

时间 `O(n)`（`r` 走 `n` 步、`l` 最多走 `n` 步），空间 `O(1)`。

### 易错点

- `ans` 初值 `Integer.MAX_VALUE`，最后要判 `== MAX_VALUE` 返回 `0`，不能直接返回 `MAX_VALUE`。
- 收缩条件写 `sum >= target` 再 `sum -= nums[l++]` 会缩过头，虽然答案长度仍可能对，但「以 `r` 结尾最短」的不变量被破坏，容易在后续逻辑里出错；照原作者的 `sum - nums[l] >= target` 写最稳。
- 依赖「全是正整数」：有负数时 `sum - nums[l] >= target` 不再意味着可以踢，滑动窗口失效。

---

## 二、无重复字符的最长子串：`Code02_LongestSubstringWithoutRepeatingCharacters`

### 题目描述

给定字符串 `s`，求不含重复字符的最长连续子串长度。

### 思路推导（保留原作者顺序）

原注释把关键事实写在数组声明上：

```java
// char -> int -> 0 ~ 255
// 每一种字符上次出现的位置
int[] last = new int[256];
Arrays.fill(last, -1);
```

`last[c]` 记录字符 `c` 上一次出现的下标。当 `r` 扫到字符 `c` 时，如果窗口 `[l, r-1]` 里已经有 `c`，那么冲突点就是 `last[c]`，左边界必须跳到 `last[c] + 1`；如果 `last[c] < l`（`c` 上次出现在窗口外），则窗口里其实没有 `c`，`l` 不用动。两者取大：

```java
l = Math.max(l, last[s[r]] + 1);
ans = Math.max(ans, r - l + 1);
last[s[r]] = r;
```

这里 `l` **一步跳到冲突字符的下一位**，而不是像常见模板那样 `while (窗口内有重复) l++` 一格一格吐。因为窗口里同一个字符最多出现一次，冲突字符只可能是 `s[r]`，跳过去是精确的，常数更小。

### 状态定义

- `l`：以 `r` 结尾的无重复窗口的最左合法起点。
- `last[c]`：字符 `c` 最近一次出现的下标（`-1` 表示没出现过）。

### 转移

`l = max(l, last[s[r]] + 1)`；答案取 `r - l + 1`；最后把 `last[s[r]]` 更新成 `r`。

### 复杂度

时间 `O(n)`，空间 `O(256)`。

### 易错点

- `last` 必须初始化为 `-1`，否则 `last[c] + 1` 会变成 `1`，把窗口起点错误地推到 1。
- 必须取 `max`：`last[c] + 1` 可能比当前 `l` 小（`c` 在窗口左边出现过），直接赋值会让 `l` 回退，窗口失效。
- 原 java 注释说 `char -> int -> 0 ~ 255`，这是作者对输入范围的假设（ASCII）。C++ 里 `char` 可能带符号，下标要转 `unsigned char`，见「C++ 移植要点」。

---

## 三、最小覆盖子串：`Code03_MinimumWindowSubstring`

### 题目描述

给定 `s` 和 `t`，返回 `s` 中涵盖 `t` 全部字符（重复字符的个数也要够）的最短子串；不存在返回 `""`。

### 思路推导（保留原作者顺序）

作者用「欠债表」把「窗口是否覆盖 `t`」压缩成一个整数 `debt`：

```java
// 每种字符的欠债情况
// cnts[i] = 负数，代表字符i有负债
// cnts[i] = 正数，代表字符i有盈余
int[] cnts = new int[256];
for (char cha : t) {
    cnts[cha]--;
}
// 总债务
int debt = t.length;
```

`t` 里每出现一个字符就欠一个。右边界扩进来一个字符：

```java
if (cnts[s[r]]++ < 0) {
    debt--;
}
```

注意判断用的是**自增之前**的值（`cnts[s[r]]++ < 0`）。自增前是负数，说明这个字符之前还欠着，现在正好还上一笔，`debt--`；自增前 `>= 0` 说明是盈余字符，还不了债。

`debt == 0` 时窗口已经覆盖 `t`，接下来是左边界「吐字符」：

```java
while (cnts[s[l]] > 0) {
    cnts[s[l++]]--;
}
```

`cnts[s[l]] > 0` 表示 `s[l]` 是盈余的，吐掉不影响覆盖；吐到 `cnts[s[l]] == 0` 就停——再吐就欠债了。此时 `[l, r]` 是以 `r` 结尾的最短覆盖窗口，更新 `len` 和 `start`。

### 状态定义

- `cnts[256]`：窗口相对 `t` 的欠/余表，负数是欠、正数是余、`0` 是刚好。
- `debt`：还欠的字符总个数（不是种类数）。
- `len / start`：目前最优解的长度与起点。

### 转移

每步 `r++` 入窗并可能 `debt--`；`debt == 0` 时缩 `l` 到刚好覆盖，再更新答案。`l`、`r` 都单调，总 `O(|s| + |t|)`。

### 复杂度

时间 `O(|s| + |t|)`，空间 `O(256)`。

### 易错点

- `debt` 减少的条件必须是「自增前 `cnts < 0`」，写成 `cnts[..] <= 0` 会多减。
- 缩左边界的条件是 `cnts[s[l]] > 0`（有盈余），写 `>= 0` 会把「刚好用完」的字符也吐掉，窗口立刻不覆盖。
- 无解时 `len` 仍是 `INT_MAX`，要返回 `""`，并且 `substr` 只在有解时调用。
- 答案取 `str.substr(start, len)` 而不是从 `l` 现取——`l` 在后续循环里还在动。

---

## 四、加油站：`Code04_GasStation`

### 题目描述

环路上 `n` 个加油站，`gas[i]` 是第 `i` 站的油，`cost[i]` 是从 `i` 开到 `i+1` 的耗油。从某站空箱出发，能绕环路一周则返回该站编号，否则 `-1`；有解则唯一。

### 思路推导（保留原作者顺序）

作者把「窗口」定义成「从 `l` 出发、已经连续开过的路段」，并把数组逻辑上接到 `2n`：

```java
// 本来下标是0..n-1，但是扩充到0..2*n-1，i位置的余量信息在(r%n)位置
// 窗口范围是[l, r)，左闭右开，也就是说窗口是[l..r-1]，r是到不了的位置
for (int l = 0, r = 0, sum; l < n; l = r + 1, r = l) {
    sum = 0;
    while (sum + gas[r % n] - cost[r % n] >= 0) {
        if (r - l + 1 == n) { // 此时检查是否已经转了一圈
            return l;
        }
        sum += gas[r % n] - cost[r % n];
        r++;
    }
}
```

两个关键点：

1. **`while` 的条件是「加上 `r` 这一站之后余量仍非负」**，所以窗口内任何前缀的余量都 `>= 0`，也就是从 `l` 出发一路上都不会断油。窗口长度到 `n` 就是绕完一圈，返回 `l`。
2. **失败时 `l` 直接跳到 `r + 1`**，这就是 `for` 自增部分 `l = r + 1, r = l` 的含义（逗号从左到右：先把 `l` 设成 `r+1`，再把 `r` 设成新的 `l`）。为什么能一次跳过 `l..r` 所有起点？因为从 `l` 出发开到 `r` 都不断油，说明 `l..r` 之间每一段的前缀余量都非负；而从中间某点 `k` 出发，等于把 `l..k-1` 这段的「正贡献」丢掉，到 `r+1` 只会更早断油。所以这些起点全部不可能，直接跳过。

### 状态定义

- 逻辑下标 `0..2n-1`，真实余量 `d[i] = gas[i%n] - cost[i%n]`。
- 窗口 `[l, r)`：从 `l` 出发能连续开到的范围（`r` 是第一个开不到的位置）。
- `sum = d[l] + ... + d[r-1]`，且窗口内所有前缀和 `>= 0`。

### 转移

`l` 从 0 开始；每次成功扩张 `r++`（`sum += d[r]`），失败则 `l = r + 1` 重新开始。任何时刻 `r - l + 1 == n` 即成功。

### 复杂度

时间 `O(n)`：`r` 只增不减，最多走到 `2n`；每个 `l` 只被访问一次。空间 `O(1)`。

### 易错点

- `for` 的第三段 `l = r + 1, r = l` 不能理解成「`l` 和 `r` 都变成 `r+1`」以外的意思——先算 `l`，再让 `r` 等于新 `l`，等价于 `l = r + 1; r = r + 1`。
- 取模只用在 `gas/cost` 的下标上，`r` 本身一直增长，不要对 `r` 取模（否则 `r - l + 1 == n` 的判定就错了）。
- 判断顺序：先查「是否已转完一圈」再累加，否则会在第 `n+1` 步取到重复的站。
- 总油量小于总耗油时无解，这个算法会自然走到 `-1`，不需要特判。

---

## 五、替换子串得到平衡字符串：`Code05_ReplaceTheSubstringForBalancedString`

### 题目描述

只含 `Q W E R`、长度为 `n` 的字符串，四种字符各出现 `n/4` 次即平衡。可以替换任意一个子串（换成等长的任意字符），求最小替换长度；已经平衡返回 `0`。

### 思路推导（保留原作者顺序）

正着不好想，反过来看：**没被替换的部分（窗口外面）保留原字符**，替换只影响窗口内部。所以窗口合法 ⟺ 窗口外每种字符的个数 `<= n/4`（不够的由窗口里补）。

于是把字符映射成 `0..3`，先统计总量，再把表改成「缺口表」：

```java
for (int i = 0; i < 4; i++) {
    if (cnts[i] < n / 4) {
        cnts[i] = 0;
    } else {
        cnts[i] = n / 4 - cnts[i];
        debt -= cnts[i];
    }
}
```

- 总数 `<= n/4` 的字符：窗口外最多也就这么多，天然满足，记 `0`（不构成约束）。
- 总数 `> n/4` 的字符：窗口里至少要吃掉 `总数 - n/4` 个，记成负数「欠债」，`debt` 累加总缺口。

`debt == 0` 就提前返回 `0`（本来就平衡）。之后完全是 `Code03` 的欠债表模板：右边界入窗、`debt--`；`debt == 0` 时左边界吐掉盈余字符，`ans = min(ans, r - l + 1)`。

### 状态定义

- `cnts[4]`：窗口相对「需要吃掉的数量」的欠/余表，负数欠、正数余。
- `debt`：还需要吃掉的字符总数。

### 转移

与 `Code03` 一致，只是字符集从 256 缩到 4，且初始表是「按总量算出的缺口」而不是「`t` 的计数」。

### 复杂度

时间 `O(n)`，空间 `O(n)`（存映射后的 `s`；也可以不存，直接每次查 `str`）。

### 易错点

- `debt == 0` 必须在滑动之前判断并返回 `0`，否则窗口会去找一个非零长度。
- 缺口只能靠「窗口吃掉多余字符」解决，所以 `cnts[i] < n/4` 时要置 `0` 而不是留负值——那种字符不是约束。
- 替换整串一定可行（窗口外为空，全 `0 <= n/4`），所以一定有解；但代码里 `ans` 仍从 `INT_MAX` 起，逻辑上不必特判。
- `n` 一定是 4 的倍数，`n/4` 是整除，别写成浮点。

---

## 六、K 个不同整数的子数组：`Code06_SubarraysWithKDifferentIntegers`

### 题目描述

统计 `nums` 中「不同整数个数恰好为 `k`」的连续子数组个数。`nums[i]` 在 `1..n` 之间。

### 思路推导（保留原作者顺序）

「恰好 `k` 种」不满足滑动窗口要的单调性：窗口扩张时种类数只增，但「恰好 `k`」在种类数从 `k` 变 `k+1` 时答案就断了，而缩左边界又可能让种类数掉到 `k-1`。作者的解法是拆成两个「至多」：

```java
public static int subarraysWithKDistinct(int[] arr, int k) {
    return numsOfMostKinds(arr, k) - numsOfMostKinds(arr, k - 1);
}
```

`numsOfMostKinds(arr, k)` 数「种类数不超过 `k`」的子数组。它对 `r` 是单调的：`r` 固定时，合法的左端点构成一个后缀 `[l, r]`，所以以 `r` 结尾的合法子数组正好 `r - l + 1` 个：

```java
if (++cnts[arr[r]] == 1) {
    collect++;
}
while (collect > k) {
    if (--cnts[arr[l++]] == 0) {
        collect--;
    }
}
ans += r - l + 1;
```

「恰好 `k` 种」= 「至多 `k` 种」−「至多 `k−1` 种」，是因为每个子数组的种类数非负，按种类数做差分即可。`k = 1` 时 `numsOfMostKinds(arr, 0)` 会把窗口缩成空，返回 `0`，差分后正好是「恰好 1 种」。

### 状态定义

- `cnts[v]`：值 `v` 在当前窗口出现的次数。
- `collect`：窗口内的不同值个数。
- `l`：使 `collect <= k` 的最左端点（最小合法左端点）。

### 转移

入窗：`cnts` 从 0 变 1 时 `collect++`；超了就缩左边界，某值的计数减到 0 时 `collect--`；每个 `r` 累加 `r - l + 1`。两次调用分别用 `k` 和 `k-1`。

### 复杂度

时间 `O(n)`（两次滑动），空间 `O(MAXN)`，`MAXN = 20001`。

### 易错点

- `cnts` 是静态数组，每次调用只清 `1..n`（`Arrays.fill(cnts, 1, arr.length + 1, 0)`）。原 java 故意不清 `0` 号和 `n` 以后的槽，因为题目保证值域 `1..n`，这样比清整个 `20001` 便宜。C++ 用 `fill(cnts + 1, cnts + n + 1, 0)` 一一对应。
- `ans` 是 `int`：`n <= 2e4` 时最多 `n(n+1)/2 ≈ 2.0e8`，不溢出；但如果题目把 `n` 放大到 `1e5` 就必须换 `long long`。
- 两次调用共用一个静态 `cnts`，所以第二次调用会重新清表，不要假设它保留上次状态。
- `k` 必须 `>= 1`；`k = 0` 时 `k-1 = -1` 会越界语义（本题不会出现）。

---

## 七、至少有 K 个重复字符的最长子串：`Code07_LongestSubstringWithAtLeastKRepeating`

### 题目描述

给定 `s` 和 `k`，求最长的子串，使其中每个出现过的字符都至少出现 `k` 次；不存在返回 `0`。

### 思路推导（保留原作者顺序）

「每种字符 `>= k` 次」不是单调条件：窗口扩张时某字符从 `k-1` 次变 `k` 次是「变好」，缩窗口时又可能「变坏」，左右边界都会反复。作者的破局点是**外层枚举窗口的种类数 `require`**：

```java
// 每次要求子串必须含有require种字符，每种字符都必须>=k次，这样的最长子串是多长
for (int require = 1; require <= 26; require++) {
    Arrays.fill(cnts, 0);
    // collect : 窗口中一共收集到的种类数
    // satisfy : 窗口中达标的种类数(次数>=k)
    for (int l = 0, r = 0, collect = 0, satisfy = 0; r < n; r++) {
        ...
    }
}
```

固定 `require` 之后，「种类数」就变成了唯一的伸缩依据：`collect > require` 就吐左边界，`collect <= require` 时窗口尽量长。此时再叠加 `satisfy`（出现次数 `>= k` 的种类数），当 `satisfy == require` 且 `collect == require`，窗口里恰好 `require` 种、每种都够 `k` 次，就是合法子串。

维护两个计数：

```java
cnts[s[r]]++;
if (cnts[s[r]] == 1) collect++;
if (cnts[s[r]] == k) satisfy++;
```

入窗时「从 0 到 1」说明多了一种，「从 `k-1` 到 `k`」说明这种字符刚好达标。吐左边界时是对称的：`cnts == 1` 说明这种字符要消失了，`collect--`；`cnts == k` 说明吐掉这一个就不达标了，`satisfy--`。

为什么枚举 26 种就够了：任何合法子串都有自己的种类数 `require ∈ [1, 26]`，枚举到它时窗口的伸缩条件正好允许这个子串出现，于是被统计到；而 `satisfy == require` 这个判定不会误收——`collect <= require` 时 `satisfy <= collect <= require`，取等必然 `collect == require`。

### 状态定义

- `require`：本轮要求窗口恰好包含的字符种类数。
- `collect`：窗口内实际种类数（被 `while` 压在 `<= require`）。
- `satisfy`：窗口内出现次数 `>= k` 的种类数。
- `cnts[256]`：每种字符在窗口内的出现次数。

### 转移

`r++` 入窗更新 `collect / satisfy`；`collect > require` 时循环吐左边界并对称更新；然后若 `satisfy == require`，用 `r - l + 1` 更新答案。

### 复杂度

时间 `O(26n) = O(n)`（26 是常数），空间 `O(256)`。

### 易错点

- `k` 可能大于 `n`，此时没有任何合法子串，答案 `0`；代码不需要特判，循环里 `satisfy` 永远到不了 `require`。
- 吐左边界的两个判断用的是**吐之前**的计数：`cnts == 1` 才会让种类消失，`cnts == k` 才会让达标数减少；顺序不能颠倒（先判断再 `cnts--`）。
- 只判断 `satisfy == require`、不判断 `collect == require` 是安全的，理由见上（`satisfy <= collect <= require`）。
- 26 是「小写字母」的假设；若字符集更大，要把外层上限改成实际种类数，否则会漏解。

---

## C++ 移植要点

1. **`char` 下标必须转 `unsigned char`**。原 java 的 `char` 是无符号 16 位，`int[256]` 按 `0..255` 取槽；C++ 的 `char` 在 x86 上带符号，`s[r]` 若是 `>= 0x80` 的字节会变成负下标，直接 UB。移植时统一写 `(unsigned char)s[r]`，例如 `last[(unsigned char)s[r]]`、`cnts[(unsigned char)cha]--`。ASCII 输入下与原 java 完全等价。
2. **`Arrays.fill` 的区间语义**。`Arrays.fill(cnts, 1, arr.length + 1, 0)` 是「下标 `[1, n]` 清 0」，C++ 写 `fill(cnts + 1, cnts + n + 1, 0)`；`Arrays.fill(last, -1)` 写 `memset(last, -1, sizeof(last))`（`-1` 的补码全 1，对 `int` 成立）；`Arrays.fill(cnts, 0)` 写 `fill(cnts, cnts + 256, 0)`。
3. **`length` 是 `int`，`size()` 是 `size_t`**。原 java 的 `nums.length`、`s.length` 都当 `int` 用（参与 `r - l + 1`、做数组下标），C++ 里先 `int n = (int)nums.size();`，否则 `int` 与 `size_t` 混比会触发 `-Wsign-compare`，减法还会无符号回绕。
4. **静态数组用 `inline static`**。`Code06` 的 `MAXN`、`cnts` 是类内静态成员，C++17 下写 `static const int MAXN = 20001;` 和 `inline static int cnts[MAXN];`，不需要类外定义；`Code06` 的两个方法都直接访问 `cnts`，与原 java 的 `public static int[] cnts` 语义一致。
5. **返回 `""` 与 `substr`**。`Code03` 无解返回 `string("")`，有解返回 `str.substr(start, len)`；`len` 是 `int`，`substr` 的第二个参数是长度（不是结束下标），和 java 的 `substring(start, start + len)` 差一个加法，移植时容易多写一个 `start +`。
6. **`INT_MAX` 做哨兵**。`Code01` 的 `ans`、`Code03/05` 的 `len/ans` 都用 `INT_MAX` 当「没有答案」，返回前判等；不要用 `-1` 混着当哨兵。
7. **环形下标**。`Code04` 里 `gas[r % n]`、`cost[r % n]` 只对数据下标取模，`r` 本身跑到 `2n`；`sum` 用 `int` 足够（`|gas - cost| <= 1e4`，累加不超过 `2e4 * 1e4 = 2e8`，仍在 `int` 内，但保留 `long long` 也不亏）。
8. **多版本 / 多方法都保留**：`Code06` 的 `subarraysWithKDistinct` 与 `numsOfMostKinds` 的调用关系、`Code07` 外层 `require` 循环都按原样保留，没有合并或改写。

## 正确性验证

`tests.cpp` 用 `#define NO_MAIN` 包含七个 cpp，实际跑了这些检查（运行输出 `all pass`）：

- **Code01**：400 组随机小数组（`n <= 12`，值 `1..10`）对 `O(n^2)` 暴力；边界 `n = 1e5` 全 1（`target = n` 得 `n`、`target = n+1` 得 `0`、`target = 1` 得 `1`）；`n = 1e5` 全 `1e4`、`target` 取总和（得 `n`）与总和 `+1`（得 `0`）。
- **Code02**：500 组随机小串（字母表 `abc`）对暴力枚举所有子串查重；边界长度 `5e4` 的全同字符（答 `1`）、26 字母循环（答 `26`）、随机串与「窗口内有重复就缩左边界」的**另一份独立实现**交叉验证。
- **Code03**：400 组随机小串对暴力（枚举所有子串判覆盖），比较最小长度并校验返回的子串真的覆盖 `t`；边界 `s = 1e5` 个 `a`、`t = 5e4` 个 `a`（答 `50000`），`"ab"` 重复 `5e4` 次配 `t = "ab"`（答 `"ab"`），以及无解情形返回空串。
- **Code04**：600 组随机 `gas/cost`（值 `0..6`）对暴力逐起点模拟，`-1` 情形与有解情形都比对，且用独立模拟校验返回起点真的能绕一圈；边界 `n = 1e5` 的四种构造：全 1（答 `0`）、只有 0 号站有油（答 `0`）、总油量不足（答 `-1`）、只有最后一站有油（答 `n-1`）。
- **Code05**：400 组随机 `QWER` 串（长度 `4/8/12`）对暴力（枚举长度与起点、检查窗口外各字符 `<= n/4`）；边界 `1e5` 个 `Q`（答 `75000`）、已平衡（答 `0`）、`Q` 多 15000（答 `15000`）。
- **Code06**：400 组随机小数组对暴力（`set` 统计每种左端点下恰好 `k` 种的右端点）；边界 `n = 20000` 全不同（`k=1` 答 `20000`、`k=n` 答 `1`、`k=n-1` 答 `2`）、全相同（`k=1` 答 `n(n+1)/2 = 200010000`、`k=2` 答 `0`）。
- **Code07**：400 组随机小串对暴力枚举子串；边界 `n = 1e4` 全 `a`（`k=10000` 答 `10000`、`k=10001` 答 `0`）、`"ab"` 重复 `5000` 次（`k=2` 答 `10000`、`k=3` 答 `10000`、`k=5001` 答 `0`），并用**分治版**（按出现次数不足 `k` 的字符切开递归）在 20 组 `1e4` 长随机串上交叉验证 `k = 1..4`。

## 本集小结

这一集真正要带走的是「窗口为什么单调」和「怎么把不单调的目标变成单调的」：

- 最短类（01/03/05）都是「`r` 扩张直到达标，`l` 尽量缩」，区别只在「达标」的判定——和、欠债表、缺口表。
- 最长类（02/06/07）都是「`r` 扩张直到违规，`l` 缩到合法」，区别在违规的判定——重复字符、种类数超 `k`、种类数超 `require`。
- 遇到「恰好 `k`」这种非单调目标（06），用「至多 `k` − 至多 `k−1`」做差分；遇到「每种至少 `k` 次」这种非单调约束（07），外层枚举种类数把它变成单调的。
- 环形（04）不真的复制数组，用 `% n` 取模 + `l` 跳过整段不可行区间，仍然保持每个位置只被访问一次。

七个文件共用同一套 `l / r / 计数数组 / 答案` 骨架，把「谁在单调、谁在计数」分清楚，这七题其实就是三类题。