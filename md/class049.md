# 049【必备】滑动窗口技巧与相关题目

> 视频：[算法讲解049（B站 · 左程云）](https://www.bilibili.com/video/BV1DG411d7fh)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：七道题共用一条前提——右边界 `r` 只右移、左边界 `l` 也只右移，于是每个位置最多进窗口一次、出窗口一次，`O(n²)` 的枚举被摊还成 `O(n)`。按目标分三组：最短达标窗口（和、覆盖、缺口）、最长合法窗口（无重复、种类数、每种至少 k 次）、环形窗口（加油站）。其中两道「恰好/至少」类目标本身不单调，各用一招把它变单调：差分、枚举种类数。

**先学什么**：PPT 第 1 页原话是「前置知识 : 无」。它只补了一句：需要**维持最大/最小值的更新结构**时，那部分放在【单调队列】[054](../notes/class054.html)、[055](../notes/class055.html) 讲，本集七题都不需要。

## 题目目录

- [Code01：长度最小的子数组（LeetCode 209）](#p1)
- [Code02：无重复字符的最长子串（LeetCode 3）](#p2)
- [Code03：最小覆盖子串（LeetCode 76）](#p3)
- [Code04：加油站（LeetCode 134）](#p4)
- [Code05：替换子串得到平衡字符串（LeetCode 1234）](#p5)
- [Code06：K 个不同整数的子数组（LeetCode 992）](#p6)
- [Code07：至少有 K 个重复字符的最长子串（LeetCode 395）](#p7)

**文件**

| 题 | 文件 | 本地 `main` 读什么 |
| --- | --- | --- |
| 209 | [Code01_MinimumSizeSubarraySum.cpp](../cpp/class049/Code01_MinimumSizeSubarraySum.cpp) | `target n` + `n` 个数 |
| 3 | [Code02_LongestSubstringWithoutRepeatingCharacters.cpp](../cpp/class049/Code02_LongestSubstringWithoutRepeatingCharacters.cpp) | 一个串 |
| 76 | [Code03_MinimumWindowSubstring.cpp](../cpp/class049/Code03_MinimumWindowSubstring.cpp) | `s t` |
| 134 | [Code04_GasStation.cpp](../cpp/class049/Code04_GasStation.cpp) | `n` + `n` 个 gas + `n` 个 cost |
| 1234 | [Code05_ReplaceTheSubstringForBalancedString.cpp](../cpp/class049/Code05_ReplaceTheSubstringForBalancedString.cpp) | 一个只含 `QWER` 的串 |
| 992 | [Code06_SubarraysWithKDifferentIntegers.cpp](../cpp/class049/Code06_SubarraysWithKDifferentIntegers.cpp) | `n k` + `n` 个数 |
| 395 | [Code07_LongestSubstringWithAtLeastKRepeating.cpp](../cpp/class049/Code07_LongestSubstringWithAtLeastKRepeating.cpp) | `s k` |

对拍在 [tests.cpp](../cpp/class049/tests.cpp)：`#define NO_MAIN` 后 include 七个文件，七题各一组随机对拍 + 最大数据边界。

---

## 一、Code01：长度最小的子数组

**题目**：`nums` 全是正整数，求和 `>= target` 的最短连续子数组长度，不存在返回 0。[LeetCode 209](https://leetcode.cn/problems/minimum-size-subarray-sum/)

**关键观察**：全正数 ⇒ `r` 右移和只增、`l` 右移和只减，两个边界都不回退。固定 `r` 时，「以 `r` 结尾且和 `>= target`」的左端点是一个后缀区间，最优解是最靠右的那个 `l`，所以每个 `r` 只需要算一次。

**状态与不变量**：窗口 `[l, r]`，`sum` 是区间和。`while` 结束时 `[l, r]` 是**以 `r` 结尾的最短达标窗口**；`sum < target` 时不存在这样的窗口，不更新答案。

**关键一步**：

```cpp
sum += nums[r];
while (sum - nums[l] >= target) sum -= nums[l++];  // 踢掉 nums[l] 仍达标，就踢
if (sum >= target) ans = min(ans, r - l + 1);
```

收缩条件写 `sum - nums[l] >= target` 而不是 `sum >= target`：它问的是「踢完还达标吗」，所以循环一停，窗口就已经缩到最短，答案只更新一次。

**边界与易错**：

1. `if (sum >= target)` 不能省。省掉后不达标的窗口也会按 `r - l + 1` 记账，`target = 7`、`2 3 1 2 4 3` 会输出 `1`（本次实测），正确是 `2`。
2. `ans` 初值 `INT_MAX`，返回前判 `== INT_MAX` 换成 0，别把哨兵当答案返回。
3. 依赖「全是正整数」：有负数时「踢掉还达标」不再成立，滑窗直接失效。

**自测**：`7 / 2 3 1 2 4 3` → `2`（本次已运行）。同一条样例顺手能抓上面第 1 条。

**复杂度**：`O(n)` 时间（`r` 走 n 步、`l` 最多走 n 步），`O(1)` 额外空间。

---

## 二、Code02：无重复字符的最长子串

**题目**：求不含重复字符的最长连续子串长度。[LeetCode 3](https://leetcode.cn/problems/longest-substring-without-repeating-characters/)

**关键观察**：窗口内无重复时，每种字符最多一个，所以新进来的 `s[r]` 若和窗口内某处冲突，冲突点只能是它上一次出现的位置 `last[s[r]]`。左边界可以**一步跳**到 `last + 1`，不用一格一格吐。

**状态与不变量**：`last[c]` = 字符 `c` 上次出现的下标（`-1` 表示没出现过）；不变量：`[l, r]` 始终无重复，且 `l` 只会变大。

**关键一步**：

```cpp
l = max(l, last[c] + 1);   // 上次出现在窗口左边时，l 不能回退
ans = max(ans, r - l + 1);
last[c] = r;
```

**边界与易错**：

1. 必须取 `max`。`last[c] + 1` 可能比当前 `l` 小，直接赋值会让 `l` 回退、窗口里冒出重复。`abba` 的裸赋值变体本次实测输出 `3`，正确是 `2`。
2. `last` 要初始化 `-1`。默认 0 会把没出现过的字符当成出现在 0 号位，`l` 被错误推到 1。
3. 空串返回 0；C++ 里下标要转 `unsigned char`，否则高位字节成负下标（见差异表）。

**自测**：`abcabcbb` → `3`，`bbbbb` → `1`，`abba` → `2`（本次已运行）。`abba` 专抓「忘取 max」。

**复杂度**：`O(n)` 时间、`O(256)` 空间。

---

## 三、Code03：最小覆盖子串

**题目**：返回 `s` 中涵盖 `t` 全部字符（重复字符个数也要够）的最短子串，不存在返回空串。[LeetCode 76](https://leetcode.cn/problems/minimum-window-substring/)

**关键观察**：把「窗口是否覆盖 `t`」压成一个整数 `debt`——`t` 里每个字符先记一笔债（`cnts` 变负），右边界每进一个字符就还一笔；`debt == 0` 就说明覆盖了。此时再让左边界吐掉所有「盈余」字符，剩下就是以 `r` 结尾的最短覆盖窗口。

**状态与不变量**：`cnts[c]` 负 = 还欠、正 = 盈余、0 = 刚好；`debt` = 还欠的字符个数（带重复）。不变量：`debt == 0` ⟺ 当前窗口覆盖 `t`。

**关键一步**：

```cpp
if (cnts[s[r]]++ < 0) debt--;        // 自增之前是负数，才叫还上一笔
if (debt == 0) {
    while (cnts[s[l]] > 0) cnts[s[l++]]--;   // 只吐盈余的
    if (r - l + 1 < len) { len = r - l + 1; start = l; }
}
```

**边界与易错**：

1. 判定用的是自增前的值：`cnts[s[r]]++ < 0`。写成 `<= 0` 会在本来刚好为 0 的字符上多减一笔债。
2. 吐的条件是 `> 0`（有盈余）；写 `>= 0` 会把「刚好用完」的字符也吐掉，窗口立刻不覆盖。
3. 无解时 `len` 仍是 `INT_MAX`，要返回 `""`；`substr` 只在有解时调用。
4. 答案存 `(start, len)` 而不是现取 `l`：`l` 在后面的循环里还会动。

**自测**：`ADOBECODEBANC ABC` → `BANC`；`a aa` → 空行（本次已运行）。后者抓「无解时没判哨兵」。

**复杂度**：`O(|s| + |t|)` 时间、`O(256)` 空间。

---

## 四、Code04：加油站

**题目**：环路上 n 个站，`gas[i]` 是油、`cost[i]` 是到下一站的耗油；空箱从某站出发能否绕一周，能则返回编号，否则 -1（有解唯一）。[LeetCode 134](https://leetcode.cn/problems/gas-station/)

**关键观察**：从 `l` 出发能连续开到 `r-1`，说明 `d[l..r-1]` 的每个前缀和都非负（`d[i] = gas[i] - cost[i]`）。那么 `l..r-1` 之间任何起点都开不到 `r+1`——换起点等于丢掉 `l..k-1` 这段正贡献，只会更早断油。所以失败时 `l` 可以整段跳到 `r+1`。

**状态与不变量**：数组逻辑上接到 `2n`，窗口 `[l, r)` 左闭右开，`sum = d[l..r-1]` 之和。不变量：窗口内所有前缀和 `>= 0`（从 `l` 出发不断油），`r` 是第一个开不到的位置。

**关键一步**：

```cpp
for (int l = 0, r = 0, sum; l < n; l = r + 1, r = l) {
    sum = 0;
    while (sum + gas[r % n] - cost[r % n] >= 0) {
        if (r - l + 1 == n) return l;   // 再进这一站就凑满 n 站，绕完了
        sum += gas[r % n] - cost[r % n];
        r++;
    }
}
```

**边界与易错**：

1. 转完一周的判定必须在累加、自增**之前**：`r - l + 1 == n` 说的是「把 `r` 这一站也算上正好 n 站」。放到后面会多算一站、多耗一格油。
2. 取模只用在 `gas/cost` 的下标上，`r` 本身不能取模，否则 `r - l + 1 == n` 失真。
3. `for` 第三段是逗号表达式：先 `l = r + 1`，再 `r = l`。想成「两个都加一」在本例恰好也对，但换写法就会错。
4. 总油量不足时自然走到返回 -1，不用特判；**总油量相等也不能直接返回 0**——本次自测 `gas = 1 2 3 4 5`、`cost = 3 4 5 1 2` 两边总和都是 15，答案却是 3。

**自测**：上面那组 → `3`；`3 / 2 3 4 / 3 4 3` → `-1`（本次已运行）。

**复杂度**：`O(n)` 时间（`r` 单调增，最多到 `2n`）、`O(1)` 空间。

---

## 五、Code05：替换子串得到平衡字符串

**题目**：长度 n 的 `QWER` 串，四种字符各出现 `n/4` 次即平衡；可替换任意一个子串（换成长度相同的任意字符），求最短替换长度，本身平衡返回 0。[LeetCode 1234](https://leetcode.cn/problems/replace-the-substring-for-balanced-string/)

**关键观察**：反着想——没被替换的部分一个字符都改不了，所以**窗口外**每种字符的个数必须 `<= n/4`，缺的由窗口内补。于是问题变成：找最短窗口，使窗口外不超标。

**状态与不变量**：字符映射成 `0..3`；`cnts[4]` 记「窗口还要吃掉多少」：总量超标的字符记成负缺口，没超标的置 0（它不是约束）；`debt` = 总缺口。`debt == 0` 时窗口外已合法。

**关键一步**：

```cpp
if (cnts[i] < n / 4) cnts[i] = 0;
else { cnts[i] = n / 4 - cnts[i]; debt -= cnts[i]; }   // 负数缺口，debt 累加
if (debt == 0) return 0;
// 之后完全是 Code03 的欠债表模板
if (cnts[s[r]]++ < 0) debt--;
if (debt == 0) { while (cnts[s[l]] > 0) cnts[s[l++]]--; ans = min(ans, r - l + 1); }
```

**边界与易错**：

1. 没超标的字符必须置 0，不能留负值——它不该被窗口吃掉，留着就把债务算多了。
2. `debt == 0` 要先判并直接返回 0，否则会去找一个非零长度的窗口。
3. n 一定是 4 的倍数，`n/4` 是整除，别写浮点。
4. 替换整串一定可行（窗口外为空，全 0），所以 `ans` 不会停在 `INT_MAX`，不必特判无解。

**自测**：`QWER` → `0`、`QQWE` → `1`、`QQQQ` → `3`（本次已运行）。`QWER` 抓「忘了先判本身平衡」。

**复杂度**：`O(n)` 时间、`O(n)` 空间（存映射后的数组；也可每次现查 `str`，降到 `O(1)`）。

---

## 六、Code06：K 个不同整数的子数组

**题目**：统计「不同整数个数恰好为 k」的连续子数组个数；`1 <= nums[i] <= nums.length`，`1 <= k <= nums.length`，`n <= 2×10⁴`。[LeetCode 992](https://leetcode.cn/problems/subarrays-with-k-different-integers/)

**关键观察**：「恰好 k 种」不单调——扩窗种类只增，但一越过 k 就断；缩窗又可能掉到 k-1，左右都反复。改成两个「至多」做差分：**恰好 k = 至多 k − 至多 k−1**。

**状态与不变量**：`numsOfMostKinds(arr, k)` 里 `cnts[v]` 是窗口内 v 的次数、`collect` 是种类数；`while` 把 `collect` 压到 `<= k`。固定 `r` 时合法的左端点是一个后缀 `[l, r]`，共 `r - l + 1` 个，直接累加。

**关键一步**：

```cpp
return numsOfMostKinds(arr, k) - numsOfMostKinds(arr, k - 1);
// 里面：
if (++cnts[arr[r]] == 1) collect++;
while (collect > k) { if (--cnts[arr[l++]] == 0) collect--; }
ans += r - l + 1;
```

**边界与易错**：

1. `k = 1` 时第二次调用传 0：窗口被缩成空、返回 0，差分正好剩下「恰好 1 种」。
2. `cnts` 是静态数组，每次调用只清 `1..n`（对应原 java 的 `Arrays.fill(cnts, 1, n+1, 0)`）。值域保证 `1..n`，0 号和 `n` 以后的槽读不到。
3. `ans` 用 `int`：`n = 2×10⁴` 时最大 `n(n+1)/2 = 200010000`，不溢出；n 再放大就得换 `long long`。
4. 两次调用共用 `cnts`，第二次会重新清表，别假设它保留上次状态。

**自测**：`5 2 / 1 2 1 2 3` → `7`；`5 1 / 1 2 1 2 3` → `5`（本次已运行）。`k=1` 这条能抓「第二次调用少传 k-1」。

**复杂度**：`O(n)`（两次滑动）、空间 `O(MAXN)`，`MAXN = 20001`。

---

## 七、Code07：至少有 K 个重复字符的最长子串

**题目**：求 `s` 的最长子串，使其中每个出现过的字符都至少出现 k 次；不存在返回 0。[LeetCode 395](https://leetcode.cn/problems/longest-substring-with-at-least-k-repeating-characters/)

**关键观察**：「每种字符 >= k 次」不单调：某字符从 `k-1` 次变 `k` 次是变好，缩窗又变坏。破局点是**外层枚举窗口的种类数** `require`（1..26）。固定 `require` 后，伸缩依据只剩 `collect <= require`，单调性回来了。

**状态与不变量**：`collect` = 窗口内种类数（被压在 `<= require`），`satisfy` = 其中出现次数 `>= k` 的种类数。因为 `satisfy <= collect <= require`，所以 `satisfy == require` 就等价于「窗口恰好 `require` 种、每种都够 k 次」。

**关键一步**：

```cpp
cnts[c]++;
if (cnts[c] == 1) collect++;     // 0 -> 1，多了一种
if (cnts[c] == k) satisfy++;     // k-1 -> k，这种刚达标
while (collect > require) {
    if (cnts[d] == 1) collect--;  // 吐掉就消失
    if (cnts[d] == k) satisfy--;  // 吐掉就不达标
    cnts[d]--; l++;
}
if (satisfy == require) ans = max(ans, r - l + 1);
```

**边界与易错**：

1. 吐左边界时两个判定都要用**吐之前**的计数：`== 1` 才会让种类消失，`== k` 才会让达标数减少；顺序颠倒就漏减。
2. 只判 `satisfy == require` 是安全的，不用再判 `collect == require`（理由见上）。
3. 26 是小写字母的假设；字符集更大时要把上限改成实际种类数，否则漏解。
4. `k > n` 时没有任何合法子串，代码自然返回 0，不用特判。

**自测**：`aaabb 3` → `3`；`ababbc 2` → `5`；`aaabb 4` → `0`（本次已运行）。最后一条抓 `k > n` 的边界。

**复杂度**：`O(26n) = O(n)` 时间（26 是常数）、`O(256)` 空间。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `char` 下标 | 原 java 的 `char` 无符号，`int[256]` 按 `0..255` 取槽；C++ 的 `char` 带符号，统一写 `(unsigned char)s[r]`，否则高位字节变负下标（UB） |
| `length` vs `size()` | `size()` 是 `size_t`，先 `int n = (int)nums.size();`，否则 `int`/`size_t` 混比警告、减法还会无符号回绕 |
| `Arrays.fill` | 区间版 `Arrays.fill(cnts, 1, n+1, 0)` → `fill(cnts + 1, cnts + n + 1, 0)`；整表 `Arrays.fill(cnts, 0)` → `fill(cnts, cnts + 256, 0)`；`Arrays.fill(last, -1)` → `memset(last, -1, sizeof(last))` |
| 类内静态字段 | `Code06` 的 `MAXN`、`cnts` 换成 `static const int MAXN = 20001;` + `inline static int cnts[MAXN];`（C++17 免类外定义） |
| `substring` | java 的 `substring(start, start + len)` 在 C++ 是 `substr(start, len)`，第二个参数是**长度**，别顺手多写 `start +` |
| 哨兵 | `Integer.MAX_VALUE` → `INT_MAX`，返回前判等换 0 / 空串，别把哨兵当答案 |
| 环形下标 | `Code04` 只对 `gas/cost` 取模，`r` 跑到 `2n` 但本身不取模 |
| 提交方式 | 七题都是 LeetCode 模式，结构体名改 `Solution`；文件里的 `main` 被 `#ifndef NO_MAIN` 包住，`tests.cpp` 用 `#define NO_MAIN` 全部 include |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：七个 `Code0X*.cpp` 逐个 `g++ -std=c++17 -O2 -Wall`，全部 0 error、0 warning；`tests.cpp` 同样 0 error、0 warning。
- `tests.cpp` 本次实跑（74 ms）输出：

```
Code01 ok
Code02 ok
Code03 ok
Code04 ok
Code05 ok
Code06 ok
Code07 ok
all pass
```

- 覆盖内容：七题各 400~600 组随机小数据暴力对拍；边界含 209 的 `n=1e5` 全 1 / 全 1e4、3 的 5e4 同字符、76 的 1e5 个 `a` 配 5e4 个 `a`、134 的 `n=1e5` 四种构造、1234 的 1e5 全 `Q`（75000）、992 的 `n=2e4` 全不同与全相同（`200010000`）、395 的 1e4 同字符与分治版交叉验证。
- 各题 `main` 本次实跑：`7 / 2 3 1 2 4 3` → `2`；`abcabcbb` → `3`、`bbbbb` → `1`、`abba` → `2`；`ADOBECODEBANC ABC` → `BANC`、`a aa` → 空行；`gas 1 2 3 4 5 / cost 3 4 5 1 2` → `3`、`2 3 4 / 3 4 3` → `-1`；`QWER` → `0`、`QQWE` → `1`、`QQQQ` → `3`；`1 2 1 2 3` 取 `k=2` → `7`、`k=1` → `5`；`aaabb 3` → `3`、`ababbc 2` → `5`、`aaabb 4` → `0`。
- 两个错误变体在 `tmpdir` 里单独编译验证（未进 `cpp/`）：Code01 漏 `if (sum >= target)` 时 `target=7` 输出 `1`；Code02 的 `l = last[c] + 1` 不取 `max` 时 `abba` 输出 `3`。笔记里「能抓到什么错」就是按这两个实测写的。
- 待核实：无。七题链接均取自原 java 注释里的测试链接，已逐个核对为 LeetCode 中文站同一题。

</details>
