# 075【必备】背包dp-多重背包、混合背包

> 视频：[算法讲解075（B站 · 左程云）](https://www.bilibili.com/video/BV1Nz4y1c71M)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 一维到三维 DP、子数组累加和、LIS、背包，机试核心

**本集解决什么**：多重背包的两种标准解法——**二进制分组**（把「最多 c 件」拆成 `1,2,4,…` 个 01 背包物品，好写、够快，最常用）和**单调队列按余数分组**（把内层枚举件数的 `O(c)` 压成 `O(1)`，是真正的 `O(n·t)` 最优解）；末尾把 01、完全、多重三种模型拼成混合背包（POJ 1742 硬币凑数）。

**先学什么**：PPT 列的前置是「讲解071、讲解072、讲解073、讲解074 - 01背包、有依赖的背包、分组背包、完全背包」。本集三种转移分别复用它们：`c = 1` 就是 01 背包，`c` 足够大就是完全背包，二进制分组后还是 01 背包。上一集在这里 [074 分组背包、完全背包](../notes/class074.html)。

## 题目目录

- [Code01 多重背包（P1776 宝物筛选，暴力枚举版）](#p1)
- [Code02 多重背包：二进制分组优化（P1776）](#p2)
- [Code03 观赏樱花（P1833，混合背包 + 时间容量）](#p3)
- [Code04 多重背包：单调队列优化（P1776）](#p4)
- [Code05 混合背包 / 硬币凑数（POJ 1742 Coins）](#p5)

**文件**：[Code01_BoundedKnapsack.cpp](../cpp/class075/Code01_BoundedKnapsack.cpp)、[Code02_BoundedKnapsackWithBinarySplitting.cpp](../cpp/class075/Code02_BoundedKnapsackWithBinarySplitting.cpp)、[Code03_CherryBlossomViewing.cpp](../cpp/class075/Code03_CherryBlossomViewing.cpp)、[Code04_BoundedKnapsackWithMonotonicQueue.cpp](../cpp/class075/Code04_BoundedKnapsackWithMonotonicQueue.cpp)、[Code05_MixedKnapsack.cpp](../cpp/class075/Code05_MixedKnapsack.cpp)、[tests.cpp](../cpp/class075/tests.cpp)

---

## 一、Code01：多重背包（P1776，暴力枚举版）

**关键观察**：`dp[i][j]` 表示「前 i 种货物、容量 j 的最大价值」，第 i 种取 `k` 件（`0 ≤ k ≤ c[i]` 且 `k·w[i] ≤ j`），就是最朴素的三层循环；空间压缩后 `j` **倒序**——因为转移用的是 `dp[i-1]` 那一行，倒序保证 `dp[j - k·w[i]]` 还没被本种货物更新过。

**关键一步**：

```cpp
for (int j = t; j >= 0; j--) {
    for (int k = 1; k <= c[i] && w[i] * k <= j; k++) {
        dp[j] = max(dp[j], dp[j - k * w[i]] + k * v[i]);
    }
}
```

**边界与易错**：`j` 必须从 `t` 倒着走到 0（写成 `>= 0` 是因为里层还有 `w[i]*k <= j` 判断，不是从 `w[i]` 起）；`k` 的上界同时受 `c[i]` 和 `w[i]*k <= j` 约束；读入顺序是 `v[i] w[i] c[i]`（价值在前），和 P1776 的题面一致，读反了答案会很离谱；`dp` 是全局数组，**`compute2` 自己不负责清空**，一组数据没问题，多组数据必须由调用方清零（tests 里就是先 `clear01dp()`）；这个版本复杂度 `O(n·t·c)`，P1776 上部分测试点会 TLE，它是「正确但慢」的基准，不是最终提交版本。

**自测**：`4 20 / 3 9 3 / 5 9 1 / 9 4 2 / 8 1 3` → `47`。本次已运行；和 Code02、Code04 对同一输入必须都等于 47，三方不一致就说明某处的枚举范围写错了。

**复杂度**：时间 `O(n·t·max c)`，空间 `O(t)`（二维版 `O(n·t)`）。

---

## 二、Code02：多重背包：二进制分组优化（P1776）

**关键观察**：`c` 件同种货物，任何 `0..c` 的取法都能用 `1,2,4,…,2^k, 剩下的` 这些「打包后的物品」拼出来（本质是二进制表示），所以拆成 `O(log c)` 个 01 背包物品就等价。这是比赛里最常用的写法：好写、不依赖特殊结构、复杂度已经够。

**关键一步**：

```cpp
for (int k = 1; k <= cnt; k <<= 1) {
    v[++m] = k * value;
    w[m] = k * weight;
    cnt -= k;
}
if (cnt > 0) { v[++m] = cnt * value; w[m] = cnt * weight; }
```

**边界与易错**：循环条件 `k <= cnt` 里的 `cnt` 是**边拆边减**的（`cnt -= k` 写在循环体里），所以最后一组会自动是「余数」而不是又一个 2 的幂；拆完 `cnt > 0` 还要补一组；`v`、`w` 数组必须按分组后的上界开——原 Java 是 `MAXN = 1001`，P1776 中 `n ≤ 100`、个数可达 `10^5`，最坏分组数约 `100 × 17 = 1700`，会越界，cpp 里已放大到 2001；每处理完一种货物，`m` 要接着往下加（`m` 是全局的衍生物品计数），一组数据开始前 `m = 0`；分组完走的是 01 背包的**倒序**模板。

**自测**：同一组输入 `4 20 / 3 9 3 / 5 9 1 / 9 4 2 / 8 1 3` → `47`，与 Code01、Code04 一致。本次已运行；若拆分的 `cnt` 没同步递减，会拆出多余的组，答案偏大。

**复杂度**：时间 `O(t · Σ log c_i)`，空间 `O(t + Σ log c_i)`。

---

## 三、Code03：观赏樱花（P1833）

**关键观察**：容量是「从 `hh:mm` 到 `hh:mm` 的分钟数」，物品是混合的——`cnt = 0` 表示可以看无限次（完全背包），否则是 `cnt` 次（多重背包）。统一做法：把 `cnt = 0` 改成一个足够大的数 `ENOUGH`，然后所有物品都做二进制分组，最后跑 01 背包模板，一份代码吃掉混合模型。

**关键一步**：

```cpp
if (cnt == 0) cnt = ENOUGH;                       // 完全背包 → 假装有 ENOUGH 个
for (int k = 1; k <= cnt; k <<= 1) { v[++m] = k * val; w[m] = k * cost; cnt -= k; }
if (cnt > 0) { v[++m] = cnt * val; w[m] = cnt * cost; }
...
for (int j = t; j >= w[i]; j--) dp[j] = max(dp[j], dp[j - w[i]] + v[i]);
```

**边界与易错**：算分钟数时如果 `minute1 > minute2` 要**借位**：`hour2--; minute2 += 60;`，这一步漏了 `08:50 → 09:20` 会算成负数；`ENOUGH` 取 1001（`MAXW = 1001`，任何物品都不可能被选超过容量次），取太小会漏解、取太大数组又得跟着放大；`t` 单位是分钟，别把小时当容量；`dp` 是 `fill(dp, dp + t + 1, 0)` 后从 `w[i]` 倒序；`cnt = 0` 的改写在读入时做，别留到分组里再判。

**自测**：`07:30 08:00 / 3 / 10 5 1 / 3 1 0 / 5 3 2` → `14`（`5 分钟 / 3 价值` 那件拿 2 次得 6，`10 分钟 / 5 价值` 那件拿 1 次得 5，再用 `3 分钟 / 1 价值` 那件填 3 次得 3，一共 29 分钟）。本次已运行；另测跨小时借位 `08:50 09:20` → 36、容量到 1000 的边界，都在 tests 里。

**复杂度**：时间 `O(t · Σ log c_i)`，空间 `O(t + Σ log c_i)`。

---

## 四、Code04：多重背包：单调队列优化（P1776）

**关键观察**：把容量按 `j mod w[i]` 分成若干组，组内 `j` 是等差数列，转移变成「在长度 `c[i]+1` 的滑动窗口里取最大指标 `dp[i-1][j] - (j/w[i])·v[i]`」——窗口最大值用单调队列 `O(1)` 摊还，于是内层的 `O(c)` 枚举被彻底消掉，整题 `O(n·t)`。

**关键一步**：

```cpp
for (int mod = 0; mod <= min(t, w[i] - 1); mod++) {
    l = r = 0;
    for (int j = mod; j <= t; j += w[i]) {
        while (l < r && value1(dp, i, queue[r - 1]) <= value1(dp, i, j)) r--;
        queue[r++] = j;
        if (queue[l] == j - w[i] * (c[i] + 1)) l++;
        dp[i][j] = value1(dp, i, queue[l]) + j / w[i] * v[i];
    }
}
```

**边界与易错**：`mod` 的上界是 `min(t, w[i] - 1)`，`w[i] > t` 时只需跑 `mod = 0..t`；窗口失效条件写 `queue[l] == j - w[i]*(c[i]+1)`（恰好等于窗口左端外一格），不是 `<=`，因为队列里的值都落在窗口内；`value1 = dp[i-1][j] - j/w[i]*v[i]` 里的 `j/w[i]` 是整除，必须和 `j` 同余才有意义；空间压缩版 `compute2` 因为要读「上一行左侧」的格子，**每一行必须从右往左**求，并且先要把 `c[i]` 个指标**预推进队列**再滑动；`compute2` 也**不清空 `dp`**，复用前必须手动清；成员数组叫 `queue`，会和 `std::queue` 重名但类作用域优先，`queue[l]` 仍是成员数组——改名字更安全；`l`、`r` 是全局变量，每组 `mod` 开始都要重置。

**自测**：同一组输入 `4 20 / 3 9 3 / 5 9 1 / 9 4 2 / 8 1 3` → `47`，与 Code01、Code02 一致；`compute1`（严格二维）与 `compute2`（压缩）必须同时对上。本次已运行。tests 里还有 `n = 100, t = 40000, c = 10^5` 的大数据让 Code02 与 Code04 互证。

**复杂度**：时间 `O(n·t)`，空间 `O(t)`（二维版 `O(n·t)`）。

---

## 五、Code05：混合背包 / 硬币凑数（POJ 1742）

**关键观察**：问的不是最大价值而是「`1..m` 里有多少个面值能被凑出来」，所以 DP 存 `bool`：`dp[j]` 表示 `j` 元能否凑出。每种硬币按数量分三种情形走不同方向——`c = 1` 用 01（**倒序**）、`c` 足够大用完全（**正序**）、其余用多重（按余数分组，**从右往左**，用窗口内的 `trueCnt` 记录「前面还剩几个能用的」）。

**关键一步**：

```cpp
if (cnt[i] == 1) {
    for (int j = m; j >= val[i]; j--) if (dp[j - val[i]]) dp[j] = true;
} else if (val[i] * cnt[i] > m) {
    for (int j = val[i]; j <= m; j++) if (dp[j - val[i]]) dp[j] = true;
} else {
    for (int mod = 0; mod < val[i]; mod++) {
        int trueCnt = 0;
        for (int j = m - mod, size = 0; j >= 0 && size <= cnt[i]; j -= val[i], size++)
            trueCnt += dp[j] ? 1 : 0;
        for (int j = m - mod, l = j - val[i] * (cnt[i] + 1); j >= 1; j -= val[i], l -= val[i]) {
            if (dp[j]) trueCnt--; else if (trueCnt != 0) dp[j] = true;
            if (l >= 0) trueCnt += dp[l] ? 1 : 0;
        }
    }
}
```

**边界与易错**：判断「数量够多等价于完全背包」的条件是 `val[i] * cnt[i] > m`（`long long` 无所谓，`int` 内 `10^5 × 10^5` 会溢出，注意用 `long long` 或先除）；多重那一支的 `trueCnt` 初值只统计窗口内（`size <= cnt[i]`）的 `true` 个数，`j` 从 `m - mod` 开始、`j >= 1`（**不包括 0**，`dp[0]` 恒为 `true` 且不参与计数）；窗口左端 `l` 每步减 `val[i]`，`l >= 0` 才把它的 `true` 加回来；`dp[0] = true` 且开头只清 `1..m`（`fill(dp + 1, dp + m + 1, false)`）；多组数据以 `0 0` 结束，读入时先判 `n != 0 || m != 0` 再读 `n` 个面值和 `n` 个数量；最后统计 `i = 1..m` 里 `dp[i]` 为真的个数。

**自测**：POJ 1742 样例 `3 10 / 1 2 4 2 1 1` → `8`（面值总和是 `1×2 + 2 + 4 = 8`，1..8 全都能凑出，共 8 个，9、10 超过总和）。本次已运行；另测多组首组 `5 张 3 元 → 3`、第二组 `1 张 3 元 → 1`、单种面值 100000 张 → `m/val`，都在 tests 里。

**复杂度**：时间 `O(n·m)`，空间 `O(m)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类名 | 保留同名 `struct`；提交洛谷把名字改成 `Main` |
| 静态大数组 | `inline static int v[MAXN]` 等；`Arrays.fill` → `fill` |
| 输入效率 | `StreamTokenizer` 或 `BufferedReader` → `ios::sync_with_stdio(false)`，`run(istream&, ostream&)` 便于 tests 喂字符串 |
| 数组上界 | Code02 的 `MAXN` 由 Java 的 1001 放大到 2001（二进制分组最坏 1700 个衍生物品），别照抄原值 |
| `queue` 重名 | Code04 成员数组 `queue` 与 `std::queue` 同名，类作用域查找优先；函数内若用 `queue` 又会遮蔽，建议改名 |
| 全局状态 | `dp`、`l`、`r`、`m` 都是静态/全局，多组数据或多次调用必须由调用方清零（`compute2` 内部不清） |
| 溢出 | Code05 的 `val[i] * cnt[i]` 在 `int` 上可能溢出，判断「够不够用完全背包」时要小心 |
| 读入格式 | Code03 是 `hh:mm hh:mm`，要自己切 `:`（cpp 用 `char colon` 吃掉冒号） |

<details><summary>编译、自测与验证记录（点开）</summary>

- 编译：5 个题目 cpp + `tests.cpp` 全部用 `g++ -std=c++17 -O2 -Wall` 编译，**0 error、0 warning**；`tests.exe` 在前一节课已叫 `tests.exe`，本集编成 `tmpdir\t075.exe` 避免覆盖。
- 各题 main 自测（本次实跑）：Code01 / Code02 / Code04 同一输入 `4 20 / 3 9 3 / 5 9 1 / 9 4 2 / 8 1 3` → 全部 `47`；Code03 `07:30 08:00 / 3 / 10 5 1 / 3 1 0 / 5 3 2` → `14`；Code05 POJ 1742 样例 `3 10 / 1 2 4 2 1 1` → `8`。
- `tests.cpp`（`#define NO_MAIN` 后 include 五题）实跑输出：

```
testBoundedSmall done
testBoundedMedium done
testBoundedMax done
testCherry done
testCoins done
all pass  (checks = 3899)
```

- 对拍方式（逐个题）：
  - Code01 / Code02 / Code04：小数据上让「暴力 dfs 枚举每种取几件」「Code01.compute1/compute2」「Code02.run」「Code04.compute1/compute2」六路一致（`testBoundedSmall`）；中等数据上四路一致（`testBoundedMedium`）。
  - Code04 满规模：`n = 100, t = 40000, c = 10^5` 时 Code02 与 Code04 互证；`c ≤ 10` 时 Code01 与 Code02、Code04 互证；另测「`w > t` 的货物一件都不能选」三版都为 0。
  - Code03：随机时间与物品，与「枚举每种拿几件的 dfs 完全暴力」比 `run`；边界测 `08:50 09:20` 的分钟借位（36 分钟）与容量 1000。
  - Code05：随机数据与「枚举每种拿几件的暴力」和一份「按面值做多重背包的参考解」互证；边界测多组数据（5 张 3 元 → 3，1 张 3 元 → 1）、单种面值 100000 张 → `m / val`、答案落在 `[0, m]`。
  - 计数：本次 `tests.cpp` 共跑 3899 个断言，全过。

</details>
