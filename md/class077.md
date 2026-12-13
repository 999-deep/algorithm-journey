# 077【必备】区间dp-下

> 视频：[算法讲解077（B站 · 左程云）](https://www.bilibili.com/video/BV1du4y1L7gy)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 区间 DP、树形 DP、状压 DP、数位 DP、DP 优化枚举，是蓝桥 A 组国赛的门槛，机试很少考这么深

**本集解决什么**：上一集的六道区间 dp 全靠一张 `dp[l][r]` 吃饭，本集的六道题仍然围着 `[l, r]` 转，但每一题都在上一集的骨架上多拧了一颗螺丝：有的往状态里再挂一维（「哪一端是最后进的」「前面已经跟着几个同色盒子」），有的靠观察把枚举范围从整段砍到带步长的稀疏点，还有的是计数题——两个方向的答案减起来会重复，得用「同字符最近位置」判三种情况。这六道题刷完，区间 dp 这个模型基本就摸到边界了。

**先学什么**：PPT 第 1 页原话是「前置知识: 讲解067、讲解068、讲解076 - 区间dp-上」。也就是说 [067 从递归入手二维动态规划](../notes/class067.html)、[068 见识更多二维动态规划题目](../notes/class068.html) 里的「暴力递归 → 记忆化 → 严格位置依赖」这套动作，[076 区间dp-上](../notes/class076.html) 里的「`dp[l][r]` 依赖更短区间、`l` 从大到小、`r` 从小到大」的填表顺序，本集全都直接复用。

## 题目目录

- [完成配对需要的最少字符数量（牛客网）](#p1)
- [涂色 / 奇怪打印机（洛谷 P4170 / LeetCode 664）](#p2)
- [合唱队（洛谷 P3205）](#p3)
- [移除盒子（LeetCode 546）](#p4)
- [合并石头的最低成本（LeetCode 1000）](#p5)
- [统计不同回文子序列（LeetCode 730）](#p6)

**文件**：六道题各一个实现文件，另有对拍文件 [tests.cpp](../cpp/class077/tests.cpp)：

| 题目 | 文件 |
| --- | --- |
| 括号配对最少插入 | [Code01_MinimumInsertionsToMatch.cpp](../cpp/class077/Code01_MinimumInsertionsToMatch.cpp) |
| 涂色 | [Code02_Coloring.cpp](../cpp/class077/Code02_Coloring.cpp) |
| 合唱队 | [Code03_HeightAndChoir.cpp](../cpp/class077/Code03_HeightAndChoir.cpp) |
| 移除盒子 | [Code04_RemoveBoxes.cpp](../cpp/class077/Code04_RemoveBoxes.cpp) |
| 合并石头 | [Code05_MinimumCostToMergeStones.cpp](../cpp/class077/Code05_MinimumCostToMergeStones.cpp) |
| 不同回文子序列 | [Code06_CountDifferentPalindromicSubsequences.cpp](../cpp/class077/Code06_CountDifferentPalindromicSubsequences.cpp) |

**编译**（在 `cpp/class077` 目录下，单文件建 main）：

```bat
$env:TMP="C:\Users\16581\Desktop\deeoseek\toolchain\tmp"
..\..\..\toolchain\w64devkit\bin\g++.exe -std=c++17 -O2 -Wall Code01_MinimumInsertionsToMatch.cpp -o Code01_MinimumInsertionsToMatch.exe
```

---

## 本集在上一集基础上多了什么

| 增量 | 题目 | 具体是什么 |
| --- | --- | --- |
| 状态再挂一维 | 3、4 | 3 用 0/1 记「区间两端谁是最后进队的」；4 用 `k` 记「左边已经挂了几个同色盒子」 |
| 靠观察砍枚举 | 1、5 | 1 端点天然成对时省掉一侧；5 枚举 `m` 时步长固定 `k-1` |
| 计数要容斥去重 | 6 | 同字符两端之间可能还有同字符，按三种情况加/减 |

还有两个上一集没强调的细节：

- **基例要单独铺**。上一集很多题 `l > r` 或 `l == r` 就能返回，本集第 2、3 题的长度 2 区间答案依赖字符是否相同，必须先把长度 2 的格子铺好，再让 `l` 从 `n - 3` 开始循环。
- **记忆化的「未访问」标记不能随手用 0**。第 4 题的答案恒大于 0，用 0 表示未算是安全的；第 1 题的答案可能是 0，就得用 `-1` 占位（原 Java 就是这么写的）。

---

## 一、Code01：完成配对需要的最少字符数量

**关键观察**：这就是 [076 的 1312 回文最少插入](../notes/class076.html#p1) 换了层皮，但配对条件从「字符相等」变成了「`[` 配 `]`、`(` 配 `)`」——`s[l] == '['` 而 `s[r] == '['` 不叫配对。看区间两端：

- 两端恰好凑成一对（`s[l]` 与 `s[r]` 是 `()` 或 `[]`）：它们可以白赚，问题缩成 `[l+1, r-1]`，不花字符；
- 否则（或即使能配对也不一定最优时）：在某个 `m` 处切成 `[l, m]` 与 `[m+1, r]`，两边各自配好，代价相加。

所以 `f(l, r)` 取「端点配对」和「枚举分割点」两个可能性的较小值。手推 `([[])`：`s[0] = '('`、`s[4] = ')'` 配对，缩成 `[[]]`，`s[1] = '['`、`s[3] = ']'` 又配对，缩成 `[[]` 中间那个 `[`，单字符返回 1 → 答案 1。

**关键一步**：基例 + 两个可能性。

```cpp
static int f(const string& s, int l, int r, vector<vector<int>>& dp) {
    if (l == r) return 1;                                  // 单个括号必须再补一个
    if (l == r - 1) {                                      // 长度 2
        if ((s[l] == '(' && s[r] == ')') || (s[l] == '[' && s[r] == ']')) return 0;
        return 2;
    }
    if (dp[l][r] != -1) return dp[l][r];
    int p1 = INT_MAX;
    if ((s[l] == '(' && s[r] == ')') || (s[l] == '[' && s[r] == ']')) {
        p1 = f(s, l + 1, r - 1, dp);                       // 可能性1：端点本来就配对
    }
    int p2 = INT_MAX;
    for (int m = l; m < r; m++) {                          // 可能性2：枚举划分点
        p2 = min(p2, f(s, l, m, dp) + f(s, m + 1, r, dp));
    }
    int ans = min(p1, p2);
    dp[l][r] = ans;
    return ans;
}
```

**边界与易错**：

- `p1` 的初值是 `INT_MAX`，没配对就一直是无穷大；`p2` 在 `m` 循环里至少跑一次（`l < r` 时必然），所以 `min` 不会落到无穷大。
- **空串**：原 Java 的 `compute` 直接 `f(0, -1)` 会越界，cpp 版补了 `if (n == 0) return 0;`。「最少插入数」对空串来说是 0，补这一行不改变题意。
- 用 `getline` 读串要清掉 Windows 的 `\r`，否则 `s[r]` 可能拿到 `'\r'`，配对判断全错，最后一位永远配不上。
- 插入数量的奇偶性有天然限制：配好之后总长必须是偶数，所以原串长度奇数时插入数就是奇数——用这个可以快速怀疑答案。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `([[])` | 1 | PPT 里的例子，补一个 `]` |
| `))((` | 4 | 4 个字符全反，长度偶数只能补 4 个 |
| `[]` | 0 | 本来就配对 |

**复杂度**：时间 `O(n^3)`（每个区间再枚举一个划分点），空间 `O(n^2)`。

---

## 二、Code02：涂色 / 奇怪打印机

**关键观察**：把涂色顺序倒过来看——**最后一次涂的一定是一段连续的、同色的区间**。于是 `dp[l][r]` 记「把 `[l, r]` 涂成目标花色最少几步」，看两端：

- `s[l] == s[r]`：涂左端点的那一次，可以把右端点顺手一起覆盖掉（因为它们是同一种颜色，涂的时候横跨整段不会多花钱），所以 `dp[l][r] = dp[l][r-1]`。这一步是本集第一个「省掉枚举」的关键：**两端同色时不用为右端额外付一次涂抹**。
- `s[l] != s[r]`：两端不可能被同一次涂色覆盖，枚举分割点 `m`，左边 `[l, m]` 和右边 `[m+1, r]` 各涂各的，代价相加取最小。

长度 1 的区间答案是 1；长度 2 的区间，同色是 1、不同色是 2。

**关键一步**：

```cpp
dp[n - 1][n - 1] = 1;
for (int i = 0; i < n - 1; i++) {
    dp[i][i] = 1;
    dp[i][i + 1] = str[i] == str[i + 1] ? 1 : 2;
}
for (int l = n - 3, ans; l >= 0; l--) {
    for (int r = l + 2; r < n; r++) {
        if (str[l] == str[r]) {
            dp[l][r] = dp[l][r - 1];       // 也能写 dp[l + 1][r]，两者相等
        } else {
            ans = INT_MAX;
            for (int m = l; m < r; m++) {
                ans = min(ans, dp[l][m] + dp[m + 1][r]);
            }
            dp[l][r] = ans;
        }
    }
}
```

**边界与易错**：

- 长度 2 的格子必须在循环外单独铺，循环从 `l = n - 3` 起、`r = l + 2` 起，否则会覆盖掉基例。
- `n == 1` 时只设 `dp[0][0] = 1` 就够，但代码里 `dp[n-1][n-1] = 1` 之后再进 `i < n-1` 循环不会执行，`dp[0][0]` 于是等于 1，路径是通的。
- 原 Java 在 `n == 0` 时会写 `dp[-1][-1]` 越界，cpp 补了 `if (n == 0) return 0;`。
- `s[l] == s[r]` 为什么能只取 `dp[l][r-1]`？因为把「涂右端那次」和「涂左端那次」合并时，覆盖下来的代价就是少一次，`dp[l][r-1]` 恰好是「右端跟着左端一起被覆盖」的最小值。用 `dp[l+1][r]` 结果一样，但不要把两个再 `min` 一遍——那是同一个值，纯属多写。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `RGBGR` | 3 | PPT 例子：`RRRRR` → `RGGGR` → `RGBGR` |
| `abac` | 3 | `aaa` → `aba` → `abac`，不能靠合并两端省步数 |
| `aaabbb` | 2 | 两段同色，各涂一次 |

**复杂度**：时间 `O(n^3)`，空间 `O(n^2)`。

---

## 三、Code03：合唱队（洛谷 P3205）

**关键观察**：这题的重点不是「怎么进队」，而是「进队规则是死的」。题面：`n` 个人按某个顺序进队，第一个人随便站；之后每个人，**比上一个进队的人高就站队尾，比上一个矮就站队首**（注意比较对象是「上一个进队的人」，不是队首或队尾）。给定最终队列的身高序列 `nums[1..n]`，问有多少种进队顺序能拼出它。

倒着推：**最后进队的人一定站在队伍的两端**，因为后面没人再进队了。所以只要给 `[l, r]` 加一维「哪一端是最后进队的」：

- `dp[l][r][0]`：拼出 `nums[l..r]` 这段，且 `l` 位置的人是最后一个进队的；
- `dp[l][r][1]`：同上，但 `r` 位置的人是最后一个进队的。

以 `dp[l][r][0]` 为例：最后进队的是 `l`，它站在队首，所以它比上一个进队的人**矮**。上一个进队的人只能是 `[l+1, r]` 这段的两端之一：

- 若它是 `l+1`（对应 `dp[l+1][r][0]`），要 `nums[l] < nums[l+1]`；
- 若它是 `r`（对应 `dp[l+1][r][1]`），要 `nums[l] < nums[r]`。

`dp[l][r][1]` 对称：最后进队的是 `r`，站在队尾，所以要**高**于上一个进队的人，于是累加 `nums[r] > nums[l]` 时的 `dp[l][r-1][0]`、`nums[r] > nums[r-1]` 时的 `dp[l][r-1][1]`。

长度 2 的基例：只有 `nums[i] < nums[i+1]` 才合法（先 `i+1` 再 `i` 站队首，或先 `i` 再 `i+1` 站队尾，两种都得到 `i, i+1`），此时两个状态都是 1；`nums[i] > nums[i+1]` 时两种顺序都拼不出 `i, i+1`，都是 0。

**关键一步**：两版代码，公式一样，一版存二维、一版压成一维。

```cpp
// compute1：二维，O(n^2) 空间
for (int i = 1; i < n; i++)
    if (nums[i] < nums[i + 1]) { dp[i][i + 1][0] = 1; dp[i][i + 1][1] = 1; }

for (int l = n - 2; l >= 1; l--)
    for (int r = l + 2; r <= n; r++) {
        if (nums[l] < nums[l + 1]) dp[l][r][0] = (dp[l][r][0] + dp[l + 1][r][0]) % MOD;
        if (nums[l] < nums[r])     dp[l][r][0] = (dp[l][r][0] + dp[l + 1][r][1]) % MOD;
        if (nums[r] > nums[l])     dp[l][r][1] = (dp[l][r][1] + dp[l][r - 1][0]) % MOD;
        if (nums[r] > nums[r - 1]) dp[l][r][1] = (dp[l][r][1] + dp[l][r - 1][1]) % MOD;
    }
return (dp[1][n][0] + dp[1][n][1]) % MOD;
```

```cpp
// compute2：一维 dp[r][2]，把 l 这一维滚掉
// 每轮 l：先把 dp[l+1] 两格设成「长度 2 的基例」，再让 r 从 l+2 往上冲
int a = 0, b = 0;
if (nums[l] < nums[l + 1]) a = (a + dp[r][0]) % MOD;
if (nums[l] < nums[r])     a = (a + dp[r][1]) % MOD;
if (nums[r] > nums[l])     b = (b + dp[r - 1][0]) % MOD;
if (nums[r] > nums[r - 1]) b = (b + dp[r - 1][1]) % MOD;
dp[r][0] = a; dp[r][1] = b;
```

**边界与易错**：

- **模数是 19650827**，不是 `1e9+7`，抄错直接 `WA`。
- `n == 1` 时答案是 1（只有一种队形），主函数里单独输出，不能让它掉进 `dp[1][1]` 的未初始化格子。
- 空间压缩版的 `dp` 是静态数组，**同一进程里反复调用会读到上一组数据的残留**。原 Java 没有清零 `dp[n]`，单组数据看不出来；cpp 版补了 `else { dp[n][0] = 0; dp[n][1] = 0; }`，对拍才能过。这是本题唯一需要动原逻辑的地方。
- 两版结论必须一致：`compute1()` 和 `compute2()` 都要在对拍里跑，一版错一版对说明滚动方向写反了。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `4` + `1 2 3 4` | 8 | 严格递增，每步都能从两侧进，`2^(n-1) = 8` |
| `1` + `5` | 1 | 只有一个人 |
| `5` + `1 2 3 4 5` | 16 | 同理 `2^4 = 16` |

**复杂度**：时间 `O(n^2)`，空间从 `O(n^2)` 压到 `O(n)`。`n ≤ 1000` 时两版都能过，压空间只为练手。

---

## 四、Code04：移除盒子（LeetCode 546）

**关键观察**：这题的反直觉之处在于——**不能只按「先消哪一段」来划区间**。消掉中间一段之后，左右两段会接上，原来不相邻的同色盒子可能连成一串，得分是 `k * k`，串越长越赚。所以「左边已经挂了几个同色盒子」必须是状态的一部分：

`f(l, r, k)`：把 `boxes[l..r]` 全消掉，同时 `boxes[l]` 左边已经贴着 `k` 个和它同色的盒子，返回能拿到的最大分。

先让 `s` 一路往右吞掉 `boxes[l]` 的同色连续段，总前缀数 `cnt = k + s - l + 1`。然后两种选择：

- **就地消掉前缀**：得 `cnt * cnt` 分，剩下 `f(s+1, r, 0)`；
- **让前缀留着，跟后面某个同色块一起消**：枚举 `m`，`boxes[l] == boxes[m]` 且 `boxes[m-1] != boxes[m]`（保证 `m` 是该同色块的第一个），先把 `[s+1, m-1]` 单独消干净，再去消 `[m, r]` 并让前缀挂上 `cnt` 个。

**关键一步**：

```cpp
int s = l;
while (s + 1 <= r && boxes[l] == boxes[s + 1]) s++;
int cnt = k + s - l + 1;
int ans = cnt * cnt + f(boxes, s + 1, r, 0, dp);        // 可能性1：前缀先消
for (int m = s + 2; m <= r; m++) {                      // 可能性2：前缀并到后面同色块
    if (boxes[l] == boxes[m] && boxes[m - 1] != boxes[m]) {
        ans = max(ans, f(boxes, s + 1, m - 1, 0, dp) + f(boxes, m, r, cnt, dp));
    }
}
dp[l][r][k] = ans;
```

**边界与易错**：

- `l > r` 返回 0；`dp[l][r][k] > 0` 才当「算过」（答案恒 ≥ 1，所以 0 安全）。
- `m` 从 `s + 2` 开始而不是 `s + 1`：`boxes[s+1]` 和 `boxes[l]` 必然不同色，从它开始枚举毫无意义。
- 剪枝 `boxes[m - 1] != boxes[m]` 是为了让每个同色块只在它的第一个位置被考虑一次；去掉它答案不错，但会多做大量重复枚举。
- 三维表 `dp[n][n][n]`，`n = 100` 时是 1e6 个 `int`（4MB），够用；再大就得另想办法。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `9` + `1 3 2 2 2 3 4 3 1` | 23 | LeetCode 官方例子 |
| `3` + `1 1 1` | 9 | 三个同色一次消，`3 * 3` |

**复杂度**：时间 `O(n^4)`（三层状态再乘一个 `m` 循环，剪枝让它远跑不满），空间 `O(n^3)`。

---

## 五、Code05：合并石头的最低成本（LeetCode 1000）

**关键观察**：正着看是「每次合并连续 `k` 堆」，倒着看就是「把一堆拆成 `k` 堆」。而 `[l, r]` 这段最终能变成几份，**是由长度决定的，改不了**：每次合并让堆数减少 `k - 1`，所以 `(len - 1) % (k - 1) == 0` 时最终是 1 份，否则是 `(len - 1) % (k - 1) + 1` 份。

既然份数固定，那就能倒推出切分方式：若 `[l, r]` 最终是 1 份，那么「最后一次合并」的左半边 `[l, m]` 必然是 1 份、右半边 `[m+1, r]` 必然是 `k - 1` 份；若 `[l, r]` 最终是 `p` 份（`p > 1`），左边 1 份、右边 `p - 1` 份。而「左边 1 份」这个条件，恰好把 `m` 的取值锁成了从 `l` 起、每步跳 `k - 1`：`m = l, l + (k-1), l + 2(k-1), ...`。

于是 `dp[l][r]` = 把 `[l, r]` 合并到不能再合并的最小代价；枚举 `m` 时步长 `k - 1`，并且只有 `(r - l) % (k - 1) == 0` 时（这段最终就是 1 份）才要额外加上「把整段合成 1 份」的代价，也就是这段的和（前缀和 `O(1)` 求）。

**关键一步**：

```cpp
if ((n - 1) % (k - 1) != 0) return -1;          // 整体都合不成一堆
for (int l = n - 2, ans; l >= 0; l--) {
    for (int r = l + 1; r < n; r++) {
        ans = INT_MAX;
        for (int m = l; m < r; m += k - 1) {     // 步长 k-1 是本题的灵魂
            ans = min(ans, dp[l][m] + dp[m + 1][r]);
        }
        if ((r - l) % (k - 1) == 0) {            // 最终还能合成 1 份，再加合并代价
            ans += presum[r + 1] - presum[l];
        }
        dp[l][r] = ans;
    }
}
return dp[0][n - 1];
```

**边界与易错**：

- `k == 1`：原 Java 直接算 `(k - 1)` 的模，除零异常。题目保证 `k ≥ 2`，cpp 版给了 `if (k == 1) return 0;` 的安全出口（不合并，代价本来就是 0）。
- `(n - 1) % (k - 1) != 0` 时整段合成 1 堆不可能，直接返回 -1，不进入填表。
- 前缀和 `presum` 多开一位、从下标 1 开始存，`[l, r]` 的和是 `presum[r + 1] - presum[l]`；写成 `presum[r] - presum[l]` 就少算了 `stones[l]`。
- 别把「加合并代价」放到 `m` 循环里面——整段合成 1 份只发生一次，放在循环外、按 `(r - l)` 判断一次就够。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `4 2` + `3 2 4 1` | 20 | `k = 2`，官方例子 |
| `4 3` + `3 2 4 1` | -1 | `(4-1) % 2 = 1`，合不成一堆 |

**复杂度**：时间 `O(n^3)`（`m` 循环步长 `k-1`，实际约 `n^2 * n/(k-1)`），空间 `O(n^2)`。

---

## 六、Code06：统计不同回文子序列（LeetCode 730）

**关键观察**：计数题的麻烦在**去重**。`dp[i][j]` 记 `s[i..j]` 里不同非空回文子序列的个数。分两种：

- `s[i] != s[j]`：容斥。`dp[i][j] = dp[i][j-1] + dp[i+1][j] - dp[i+1][j-1]`，中间那段被算了两次。
- `s[i] == s[j]`：以 `s[i]` 包住中间所有回文串（再多两个、一个、零个 `s[i]`）。但中间可能本来就出现过 `s[i]`，重复的必须减掉——于是要预处理：

  - `right[i]`：`i` 右边最近的、和 `s[i]` 相同的位置（没有就是 `n`）；
  - `left[j]`：`j` 左边最近的、和 `s[j]` 相同的位置（没有就是 `-1`）。

  设 `l = right[i]`、`r = left[j]`：
  - `l > r`：`(i, j)` 内部没有 `s[i]`，`dp = dp[i+1][j-1] * 2 + 2`（内部每个回文串包上一层，再加单个字符和两个字符）；
  - `l == r`：内部只有一个 `s[i]`，`dp = dp[i+1][j-1] * 2 + 1`（`aa` 这种情况被包一层重复了，少加一个）；
  - `l < r`：内部至少两个 `s[i]`，`dp = dp[i+1][j-1] * 2 - dp[l+1][r-1]`（最外层那批和之前出现过的重了，减掉中间那段）。

**关键一步**：正反扫两遍求 `left` / `right`，再按三种情况填表。

```cpp
vector<int> last(256, -1);
for (int i = 0; i < n; i++) { left[i] = last[(unsigned char)str[i]]; last[(unsigned char)str[i]] = i; }
fill(last.begin(), last.end(), n);
for (int i = n - 1; i >= 0; i--) { right[i] = last[(unsigned char)str[i]]; last[(unsigned char)str[i]] = i; }

for (int i = n - 2, l, r; i >= 0; i--)
    for (int j = i + 1; j < n; j++) {
        if (str[i] != str[j]) {
            dp[i][j] = dp[i][j - 1] + dp[i + 1][j] - dp[i + 1][j - 1] + mod;
        } else {
            l = right[i]; r = left[j];
            if (l > r)      dp[i][j] = dp[i + 1][j - 1] * 2 + 2;
            else if (l == r) dp[i][j] = dp[i + 1][j - 1] * 2 + 1;
            else             dp[i][j] = dp[i + 1][j - 1] * 2 - dp[l + 1][r - 1] + mod;
        }
        dp[i][j] %= mod;
    }
```

**边界与易错**：

- **每个减号后面都要 `+ mod` 再取模**，否则负数取模在 C++ 里还是负数。这就是 [041 同余原理](../notes/class041.html) 那句「只要发生减操作就 + mod」。
- `dp` 用 `long long`：`* 2` 之后有 `1e9+7` 量级，`int` 会溢出，虽然每次 `% mod` 后结果不大，但 `* 2 + 2` 的中间值会越过 `int` 上限。
- `left` / `right` 的初值必须分清楚：`left` 用 `-1` 表示「左边没有」，`right` 用 `n` 表示「右边没有」，两者对称，别混用。
- `dp[i][i] = 1`：单字符本身就是一个回文子序列。
- 空串：原 Java 会访问 `dp[0][-1]` 越界，cpp 补了 `if (str.empty()) return 0;`。

**自测**：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `bccb` | 6 | 官方例子：`b` `c` `bb` `cc` `bcb` `bccb` |
| `aaa` | 3 | `a` `aa` `aaa`，不能算成 7 个 |
| `abcd` | 4 | 四个单字符 |
| `a` | 1 | 单字符 |

**复杂度**：时间 `O(n^2)`，空间 `O(n^2)`。

---

## 自测汇总

在 `cpp/class077` 下逐个编译单文件、逐个喂样例，再编 `tests.cpp` 跑穷举对拍：

| 题目 | 样例（输入 → 输出） | 对拍 |
| --- | --- | --- |
| Code01 | `([[])` → 1；`))((` → 4；`[]` → 0 | 全区间枚举 |
| Code02 | `RGBGR` → 3；`abac` → 3；`aaabbb` → 2 | 枚举涂色序列 |
| Code03 | `4/1 2 3 4` → 8；`1/5` → 1；`5/1 2 3 4 5` → 16 | 全排列模拟进队，两版代码都对 |
| Code04 | `1 3 2 2 2 3 4 3 1` → 23；`1 1 1` → 9 | 记忆化枚举先消哪段 |
| Code05 | `4 2/3 2 4 1` → 20；`4 3/3 2 4 1` → -1 | 小规模区间 dp 直接算 |
| Code06 | `bccb` → 6；`aaa` → 3；`abcd` → 4；`a` → 1 | 枚举所有子序列去重 |

**待核实**：

- 第 3 题的题面规则以 `tests.cpp` 里的暴力为准——「比上一个人高就站队尾、矮就站队首」，比较对象是**上一个进队的人**，不是队首/队尾。博客和题解里有把它讲成「和队首队尾比」的版本，那样推出来的递推式不一样，别混。
- 第 1 题的测试链接已失效与否没验证，代码按「插入最少括号使整串正确配对」实现，样例能对上。

---

<details>
<summary>编译与对拍真实输出</summary>

```
$ g++.exe -std=c++17 -O2 -Wall Code01_MinimumInsertionsToMatch.cpp -o Code01_MinimumInsertionsToMatch.exe
$ g++.exe -std=c++17 -O2 -Wall Code02_Coloring.cpp -o Code02_Coloring.exe
$ g++.exe -std=c++17 -O2 -Wall Code03_HeightAndChoir.cpp -o Code03_HeightAndChoir.exe
$ g++.exe -std=c++17 -O2 -Wall Code04_RemoveBoxes.cpp -o Code04_RemoveBoxes.exe
$ g++.exe -std=c++17 -O2 -Wall Code05_MinimumCostToMergeStones.cpp -o Code05_MinimumCostToMergeStones.exe
$ g++.exe -std=c++17 -O2 -Wall Code06_CountDifferentPalindromicSubsequences.cpp -o Code06_CountDifferentPalindromicSubsequences.exe
# 六个文件全部 exit=0，无 warning

$ "([[])" | Code01_MinimumInsertionsToMatch.exe
1
$ "))((" | Code01_MinimumInsertionsToMatch.exe
4
$ "[]" | Code01_MinimumInsertionsToMatch.exe
0

$ "RGBGR" | Code02_Coloring.exe
3
$ "abac" | Code02_Coloring.exe
3
$ "aaabbb" | Code02_Coloring.exe
2

$ "4`n1 2 3 4" | Code03_HeightAndChoir.exe
8
$ "1`n5" | Code03_HeightAndChoir.exe
1
$ "5`n1 2 3 4 5" | Code03_HeightAndChoir.exe
16

$ "9`n1 3 2 2 2 3 4 3 1" | Code04_RemoveBoxes.exe
23
$ "3`n1 1 1" | Code04_RemoveBoxes.exe
9

$ "4 2`n3 2 4 1" | Code05_MinimumCostToMergeStones.exe
20
$ "4 3`n3 2 4 1" | Code05_MinimumCostToMergeStones.exe
-1

$ "bccb" | Code06_CountDifferentPalindromicSubsequences.exe
6
$ "aaa" | Code06_CountDifferentPalindromicSubsequences.exe
3
$ "abcd" | Code06_CountDifferentPalindromicSubsequences.exe
4
$ "a" | Code06_CountDifferentPalindromicSubsequences.exe
1

$ g++.exe -std=c++17 -O2 -Wall -o tests.exe tests.cpp   # compile-exit=0
$ ./tests.exe
checked 2091 assertions
all pass
```

</details>
