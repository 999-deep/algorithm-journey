# 087【必备】动态规划中根据数据量猜解法的技巧

> 视频：[算法讲解087（B站 · 左程云）](https://www.bilibili.com/video/BV1ba4y1673e)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 区间 DP、树形 DP、状压 DP、数位 DP、DP 优化枚举，是蓝桥 A 组国赛的门槛，机试很少考这么深

**本集解决什么**：先看数据范围再想解法。一个具体题目里，方法运行的指令条数不能超过 `10^7 ~ 10^8` 这个规模，否则必超时；反过来，这个约束就是解题的筛子——先用它判断「哪种状态设计能活」，再动手实现；也是判断「优化要做到什么程度」的依据。四道题分别对应：同一题按 `a` 大还是 `b` 大挑状态维度、数据量大到 DP 完全不可行只能构造、`O(n²)` 换成 `O(n log n)`、以及把状态压到一维后 `O(n²)` 正好能过。

**先学什么**：PPT 第 1 页原话：「前置知识: 讲解043 - 根据数据量猜解法的技巧；讲解066、067、068、069 - 动态规划基础；讲解072 - 最长递增子序列；讲解073 - 01背包」。对应 [043 根据数据量猜解法的技巧-天字第一号重要技巧](../notes/class043.html)、[066 从递归入手一维动态规划](../notes/class066.html)、[067 从递归入手二维动态规划](../notes/class067.html)、[068 见识更多二维动态规划题目](../notes/class068.html)、[069 从递归入手三维动态规划](../notes/class069.html)、[072 最长递增子序列问题与扩展](../notes/class072.html)、[073 背包dp-01背包、有依赖的背包](../notes/class073.html)。

## 题目目录

- [贿赂怪兽（牛客，四版：两种状态设计 × 是否压缩）](#p1)
- [选 k 个数使两集合累加和相差不超过 1（大厂笔试，构造法）](#p2)
- [两个排列的最长公共子序列长度（洛谷 P1439）](#p3)
- [使数组严格递增的最小操作数（LeetCode 1187，两版）](#p4)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_BuyMonster.cpp](../cpp/class087/Code01_BuyMonster.cpp) | [牛客](https://www.nowcoder.com/practice/736e12861f9746ab8ae064d4aae2d5a9) | ACM，`while (cin >> n)` 多组，`compute1..4` |
| [Code02_PickNumbersClosedSum.cpp](../cpp/class087/Code02_PickNumbersClosedSum.cpp) | 大厂笔试题，无链接 | 无标准输入，`main` 是对数器 |
| [Code03_PermutationLCS.cpp](../cpp/class087/Code03_PermutationLCS.cpp) | [洛谷 P1439](https://www.luogu.com.cn/problem/P1439) | ACM，`while (cin >> n)` 多组 |
| [Code04_MakeArrayStrictlyIncreasing.cpp](../cpp/class087/Code04_MakeArrayStrictlyIncreasing.cpp) | [LeetCode 1187](https://leetcode.cn/problems/make-array-strictly-increasing/) | LeetCode 接口，`makeArrayIncreasing1/2` |
| [tests.cpp](../cpp/class087/tests.cpp) | — | `#define NO_MAIN` 后 include 全部，5037 项断言 |

---

## 一、Code01：贿赂怪兽（牛客）

**关键观察**：这题是「钱」和「能力」互为代价的背包——花 `b[i]` 买 `a[i]` 点能力，能力又决定下一只怪兽能不能白过。两个量都能当 dp 维度，选哪个只看**哪个的累加和小**：`b` 的范围小就用「钱」进状态（`dp[i][j]` = 花钱不超过 `j` 通过前 `i` 只怪兽时的最大能力），`a` 的范围小就用「能力」进状态（`dp[i][j]` = 能力正好 `j` 时通过前 `i` 只怪兽的最少花费）。两个复杂度分别是 `O(n·Σb)` 和 `O(n·Σa)`，题目一定保证其中一个落在可过规模内——这就是本集标题的意思。

**为什么按这四版演进**：`compute1`（钱进状态）→ `compute2` 是它的一维滚动版；`compute3`（能力进状态）→ `compute4` 是它的一维滚动版。四种写法的转移完全对应，只是「哪个量做维度」和「有没有压掉物品维」。

**关键一步**：

```cpp
// compute1：dp[i][j] 越大越好（能力），所以是 max
dp[i][j] = NEG;                                   // NEG = INT_MIN
if (dp[i-1][j] >= a[i]) dp[i][j] = dp[i-1][j];    // 能力够，白过
if (j - b[i] >= 0 && dp[i-1][j-b[i]] != NEG)      // 贿赂：钱换能力
    dp[i][j] = max(dp[i][j], dp[i-1][j-b[i]] + a[i]);

// compute3：dp[i][j] 越小越好（钱），所以是 min，且要求能力“正好”是 j
dp[i][j] = POS;                                   // POS = INT_MAX
if (j >= a[i] && dp[i-1][j] != POS) dp[i][j] = dp[i-1][j];
if (j - a[i] >= 0 && dp[i-1][j-a[i]] != POS)
    dp[i][j] = min(dp[i][j], dp[i-1][j-a[i]] + b[i]);
```

答案：`compute1/2` 扫第一个 `dp[n][j] != NEG` 的 `j`（因为语义是「不超过 j」）；`compute3/4` 取 `min(dp[n][0..Σa])`。

**状态与不变量**：`compute1` 的 `dp[i][j]` 只留「最大能力」——同一笔钱下能力越大越占优，被支配的状态可以丢。`compute3` 的 `dp[i][j]` 只留「最少花费」，同理。`j` 的语义在两组里不同：一个是「不超过」，一个是「正好」，这决定了答案怎么扫。

**边界与易错**：

- `NEG = INT_MIN` 虽然和 `a[i]` 比较时天然为假（`a[i] >= 0`），但**绝不能参与加法**：`dp[i-1][j-b[i]] + a[i]` 必须先判 `!= NEG`，否则 `INT_MIN + a` 是有符号溢出（UB）。
- 每格开头要显式赋哨兵，不能靠 `vector` 的 0 初值，否则「到不了」会被当成「能力 0」。
- `a[i] == 0` 的怪兽：`dp[i-1][j] >= 0` 成立时白过，贿赂它只花钱不涨能力，天然不会被选，逻辑不用特判。
- 两个压缩版（`compute2`、`compute4`）的 `j` 都必须**倒序**从 `Σ` 扫到 0，否则同一只怪兽能重复贿赂。
- 输入从 `i = 1` 开始存，`a`、`b` 都开 `n+1`。

**自测**：

- `3` + `0 2` / `1 3` / `2 1` → 期望 `4`（本次已运行，输出 `4`）。手推：怪兽 1 能力 0，`0 >= 0` 白过；怪兽 2 能力 1，`0 < 1` 只能付 3 得能力 1；怪兽 3 能力 2，`1 < 2` 付 1，合计 4。若在怪兽 1 就贿赂（付 2）反而总花 5。这组能抓「`>=` 写成 `>`」和「答案扫 `min` 而不是扫第一个有效 `j`」。
- `1` + `0 5` → 期望 `0`（本次已运行，输出 `0`）。抓「忘记 `>=` 可以白过、见怪就付钱」。
- `tests.cpp` 里对 4 个版本都与指数暴力（能过则「过/贿赂」两分支、不能过强制贿赂）对拍，并分「a、b 都不大 / a 很大 / b 很大」三组数据专门压两种状态设计。

**复杂度**：`compute1/2` 时间 `O(n·Σb)`、空间 `O(Σb)`（二维版 `O(n·Σb)`）；`compute3/4` 时间 `O(n·Σa)`、空间 `O(Σa)`。

---

## 二、Code02：选 k 个数使两集合累加和相差不超过 1

**关键观察**：数据量先把 DP 判死——`n ≤ 10^6`，`k` 也能到 `10^6`，总和是 `10^12` 量级，「和」当维度要 `10^12` 个格子，「个数 + 和」更不可能。所以这题不是 DP 题，是**构造**题：从 `1..n` 里选 `k` 个，能取到的和是一个连续区间 `[minKSum, minKSum + (n-k)·k]`（最小是 `1..k`，最大是 `(n-k+1)..n`，中间每个值都能踩到），只要目标 `sum ≤ 总和/2` 且落在区间里，就按公式直接拼一组，`O(k)` 完事。

**关键一步**：先把「尽量接近一半」的目标定下来，再算「比最小值多出来的 `need`」按什么方式摊到右边和中间。

```cpp
long long sum = (long long) (n + 1) * n / 2;        // n=1e6 时约 5.0e11，必须 long long
vector<int> ans = generate(sum / 2, n, k);
if (ans.empty() && (sum & 1) == 1) {                // 一半是向下取整，奇数时再试 +1
    ans = generate(sum / 2 + 1, n, k);
}

long long minKSum = (long long) (k + 1) * k / 2;
int range = n - k;                                  // 每个数最多能比“最小方案”大多少
if (sum < minKSum || sum > minKSum + (long long) range * k) return {};   // 区间外无解
long long need = sum - minKSum;
int rightSize = (int) (need / range);               // 右侧取最大的 rightSize 个数
int midIndex  = (k - rightSize) + (int) (need % range);                  // 余数用一个中间数补
int leftSize  = k - rightSize - (need % range == 0 ? 0 : 1);
```

拼法：`ans[0..leftSize-1]` 放 `1,2,...,leftSize`；有余数就在 `leftSize` 位放 `midIndex`；最后 `rightSize` 个从 `n` 倒着填。

**边界与易错**：

- **`int` 溢出**：`(n+1)*n` 在 `n = 10^6` 时约 `10^12`。原 Java 写的是 `long sum = (n + 1) * n / 2`，右边先按 `int` 乘再赋给 `long`，早就回绕了；C++ 版已改成 `(long long)(n+1)*n/2`，`pass` 与 `canSplit` 里的 `sum` 也一并改成 `long long`。这是本集唯一一处对原实现的修正（cpp 里已有注释）。
- **`range == 0` 除零**：`k == n` 时 `range = n - k = 0`，`need / range` 直接崩。C++ 版补了 `range == 0` 直接返回 `1..k` 的分支（只有全选这一种方案）。
- 先试 `sum/2` 再试 `sum/2+1`：总和为奇数时一半取整可能刚好踩不到区间里，两次都要试。
- 判「真做不到」不能靠构造法自己：用记忆化 `f(i, k, s)` 穷举确认（对数器里 `n ≤ 60` 才敢跑）。
- 返回空 `vector` 表示无解，长度 0 与「有解但方案为空」不会混淆（`k >= 1`）。

**自测**：

- `main` 本身就是对数器：5000 轮随机 `n ≤ 61`，每轮用 `pass()` 校验（有解则校验长度与 `|sumA-sumB| ≤ 1`，无解则用 `canSplit` 确认真的不行）。本次已运行，输出
  ```
  测试开始
  测试结束
  ```
  没有「出错了!」。
- `tests.cpp` 里另有「枚举所有 k 元子集求最小差」的对拍和 `n = 10^6` 的边界用例，能抓「`range` 算成 `n-k+1`」「`leftSize` 少减了 1」这两类下标错位。

**复杂度**：时间 `O(k)`，空间 `O(k)`（只有答案数组）。

---

## 三、Code03：两个排列的最长公共子序列长度（洛谷 P1439）

**关键观察**：`n ≤ 10^5` 时 `O(n²)` 的 LCS 是 `10^10` 条指令，超时两个数量级。但两个序列都是 `1..n` 的**排列**——每个值在 `a` 里的位置唯一。把 `b` 的每个数换成它在 `a` 里的下标，得到一串下标；「`a`、`b` 的公共子序列」和「这串下标的递增子序列」是**一一对应**的（值相同 + 顺序在两边都递增）。于是 LCS 变成 LIS，`O(n log n)` 通过。

**关键一步**：先在 `where` 里记下 `a` 的每个值在哪，再原地把 `b` 翻译成下标，最后跑 LIS。

```cpp
for (int i = 0; i < n; i++) where[a[i]] = i;
for (int i = 0; i < n; i++) b[i] = where[b[i]];     // b 变成“每个元素在 a 中的位置”

// LIS：ends 递增，找 >= num 的最左位置替换它
if (ends[m] >= num) { ans = m; r = m - 1; } else { l = m + 1; }
```

`find == -1` 说明 `num` 比 `ends` 里所有的都大，`ends[len++] = num`，长度 +1。

**状态与不变量**：`ends[k]` 是「所有长度为 `k+1` 的递增子序列里，结尾最小的那个结尾值」；所以 `ends` 严格递增，二分找第一个 `>= num` 的位置并替换它，替换后 `ends` 仍然递增。

**边界与易错**：

- **两个 LIS 写法的方向是反的**：这里从左往右扫、`ends` 递增、找 `>= num` 的最左；[086 的 Code03](../notes/class086.html) 是「以 `i` 开头」从右往左扫、`ends` 递减、找 `<= num`。混着抄必然错。
- 这里只要长度，所以不需要 `dp` 数组，`O(n)` 空间就够。
- `where` 按值域开 `n+1`，值从 1 开始，别用 `where[i]` 的 0 下标。
- 排列无重复值，所以找 `>= num` 与找 `> num` 等价；写成 `>` 也不会错，但和 086 的写法不对称，容易看晕。

**自测**：

- `5` + `3 2 1 4 5` / `1 2 3 4 5` → 期望 `3`（本次已运行，输出 `3`）。翻译后是 `2 1 0 3 4`，LIS 长 3（如 `0,3,4`）。
- `3` + `1 2 3` / `3 2 1` → 期望 `1`（本次已运行，输出 `1`）。完全逆序，抓「翻译反了（用 b 的位置去查 a）会得到 3」。
- `tests.cpp` 里用小 `n` 与 `O(n²)` LCS 对拍，另有 `n = 10^5` 边界。

**复杂度**：时间 `O(n log n)`，空间 `O(n)`。

---

## 四、Code04：使数组严格递增的最小操作数（LeetCode 1187）

**关键观察**：`n ≤ 2000`，`O(n²·log m)` 大约 `4×10^7` 条指令，正好卡在可过范围内——这是「数据量决定解法」的正面例子。更关键的是状态能压成一维：`f(i)` = 让 `arr1[i..]` 严格递增还需要几次替换，**前提是 `arr1[0..i-1]` 已经严格递增且 `arr1[i-1]` 一定没被替换**。有了这条前提，「前一个数是谁」就恒等于 `arr1[i-1]`，不需要额外参数。

**关键一步**：枚举「`i..j-1` 全被替换、`j` 是下一处不替换的位置」，替换用的数从 `arr2` 里取刚刚大于 `pre` 的连续若干个。

```cpp
int pre  = i == 0 ? INT_MIN : arr1[i - 1];
int find = bs(arr2, m, pre);                  // 第一个 > pre 的位置
for (int j = i, k = 0, next; j <= n; j++, k++) {
    if (j == n) {
        ans = min(ans, k);                    // 后面全部替换掉
    } else {
        if (pre < arr1[j]) {                  // j 不替换，继续递归
            next = f1(arr1, arr2, n, m, j + 1, dp);
            if (next != INT_MAX) ans = min(ans, k + next);
        }
        if (find != -1 && find < m) pre = arr2[find++];   // 否则这一位被替换，pre 跟着变
        else break;
    }
}
```

**状态与不变量**：`dp[i]` 一维记忆化即可，因为 `i` 单独就确定了 `pre`。转移中 `pre` 会随「第 `j` 位被替换」而变成 `arr2` 里的值，这是整段代码的核心——替换后前驱就不再是 `arr1[j-1]`。

**为什么按这两版演进**：`makeArrayIncreasing1` 是记忆化递归，`makeArrayIncreasing2` 是严格位置依赖版——因为 `f(i)` 只依赖 `f(j+1)`（`j >= i`），从后往前填 `dp[i]` 就够，填充逻辑与递归完全一致，没有第二套推导。

**边界与易错**：

- `arr2` 必须先排序再**去重**（原地压成前 `m` 个）：替换值要严格递增，重复值只会让 `bs` 的结果多走一步、白白浪费。
- 严格递增用 `pre < arr1[j]`，不能写成 `<=`。
- `find < m` 这个上界不能漏，`arr2` 用完后必须 `break`，否则越界读。
- `INT_MAX` 只能比较不能加：`next != INT_MAX` 先判，再 `k + next`。
- `i == 0` 时 `pre = INT_MIN`，表示首位没有前驱约束；`INT_MIN` 只参与比较，不参与运算。
- 返回时 `dp[0] == INT_MAX` 要翻译成 `-1`（无解）。

**自测**：

- `5` + `1 5 3 6 7`，`4` + `1 3 2 4` → 期望 `1 1`（本次已运行，输出 `1 1`，两版一致）。把 5 换成 2 即可。
- `5` + `1 5 3 6 7`，`3` + `4 3 1` → 期望 `2 2`（本次已运行，输出 `2 2`）。这组 arr2 只有三个值且互不相同，能抓「`pre` 忘了随替换更新」。
- `tests.cpp` 里用带记忆的暴力搜索对拍并跑 `n = m = 2000` 边界。

**复杂度**：记忆化与位置依赖都是时间 `O(n² log m)`、空间 `O(n)`（不含 `arr2` 的 `O(m)`）。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `long sum = (n+1)*n/2` | 右边先按 `int` 算再赋给 `long`，`n = 10^6` 时早已溢出；C++ 要写 `(long long)(n+1)*n/2`（Code02） |
| 类内静态数组 | Java `static int[] a = new int[MAXN]`；C++ 用 `inline static int a[MAXN]`（C++17） |
| 大表分配 | Java `new int[n+1][m+1]` 在堆上；C++ 用 `vector<vector<int>>`，别写成语义相同的局部裸数组（爆栈） |
| `Integer.MIN_VALUE/MAX_VALUE` | 换成 `INT_MIN/INT_MAX`，两边都不能参与加法，必须先判哨兵 |
| `Arrays.sort` + 双指针去重 | C++ 是 `sort` + 原地压 `arr2[m++] = arr2[i]` |
| 返回 `int[]` / `null` | Java 里「无解」可能返回 `null`；C++ 用 `vector<int>()`（空）表示，调用处判 `empty()` |
| `String.compareTo`（086 对照） | 与 `std::string::operator<` 同义，都是字典序 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译（`toolchain/w64devkit/bin/g++.exe`，GCC 16.2，`$env:TMP` 指向 `cxx-notes/tmpdir/tmp`）：4 个实现文件与 `tests.cpp` 全部 `-std=c++17 -O2 -Wall` 通过，0 error 0 warning（`tests.cpp` 另加 `"-Wl,--stack,268435456"`）。
- 自测实跑：
  - `Code01_BuyMonster`：`3` + `0 2`/`1 3`/`2 1` → `4`；`1` + `0 5` → `0`。
  - `Code02_PickNumbersClosedSum`：`测试开始` / `测试结束`（5000 轮对数器无失败）。
  - `Code03_PermutationLCS`：`5` + `3 2 1 4 5`/`1 2 3 4 5` → `3`；`3` + `1 2 3`/`3 2 1` → `1`。
  - `Code04_MakeArrayStrictlyIncreasing`：`1 5 3 6 7` + `1 3 2 4` → `1 1`；`1 5 3 6 7` + `4 3 1` → `2 2`。
  - `tests.exe`：输出
    ```
    测试开始
      [1/4] BuyMonster ok
      [2/4] PickNumbersClosedSum ok
      [3/4] PermutationLCS ok
      [4/4] MakeArrayStrictlyIncreasing ok
    测试结束，共 5037 项检查，用时 145.207 ms
    all pass
    ```
    进程总用时约 0.76s（含 10^5 / 2000 / 10^6 边界用例）。
- 待核实：
  - 牛客「贿赂怪兽」题面里 `a[i]`、`b[i]` 的具体范围未逐条核对；本实现把两种状态设计都写了（`compute1/2` 按 `Σb`，`compute3/4` 按 `Σa`），但 `main` 只输出 `compute1`。若评测数据的 `Σb` 偏大而 `Σa` 偏小，提交时应换 `compute3`。
  - 洛谷 P1439 的 `n` 上限按 cpp 头注释写的 `10^5` 处理，题面原文未核对。
  - Code02 的构造法依赖「`k` 个数的和能取遍 `[minKSum, maxKSum]`」，`tests.cpp` 在小规模上用子集枚举验证过，`n = 10^6` 只校验了输出合法性（长度、和差 ≤ 1），没有独立求最优反例。

</details>
