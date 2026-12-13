# 051【必备】二分答案法与相关题目

> 视频：[算法讲解051（B站 · 左程云）](https://www.bilibili.com/video/BV1Mh4y1P7qE)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：PPT 第 1 页给的是四步套路——① 把答案的可能范围估计出来（粗略就行，反正二分不了几次）；② 分析「答案」和「给定条件」之间的**单调性**，多数时候靠自然智慧；③ 建一个 `f` 函数，**答案固定时**判断条件是否达标；④ 在这个范围上二分，每次用 `f` 判一次，直到逼出最合适的答案。核心就两句：**分析单调性、建立 f 函数**。七道题里 `f` 的形状各不相同（一次扫描、排序后双指针、贪心数段、贪心搬电池、能量递推），骨架却完全一样，本集真正要带走的是「上界怎么定、判定用 `>=` 还是 `<=`、答案往哪边收」。

**先学什么**：PPT 第 1 页原话是「前置知识 : 讲解005-对数器、讲解006-基本二分搜索、讲解042-进一步了解对数器」。也就是 [`005 对数器`](../notes/class005.html) 里那套随机对拍要会写（Code06、Code07 两个文件本身就是对数器）、[`006 基本二分搜索`](../notes/class006.html) 的 `while (l <= r)` 与 `l + ((r - l) >> 1)` 要熟、[`042 进一步了解对数器`](../notes/class042.html) 里「用暴力验证最优解」的姿势要顺手——本集每道题的 `f` 都得先有一个可信的「标准答案」来对照。

## 题目目录

- [Code01：爱吃香蕉的珂珂（LeetCode 875）](#p1)
- [Code02：分割数组的最大值（LeetCode 410）](#p2)
- [Code03：机器人跳跃问题（牛客 ACM）](#p3)
- [Code04：找出第 K 小的数对距离（LeetCode 719）](#p4)
- [Code05：同时运行 N 台电脑的最长时间（LeetCode 2141）](#p5)
- [Code06：计算等位时间（无链接，对数器）](#p6)
- [Code06_2：完成旅途的最少时间（LeetCode 2187）](#p7)
- [Code07：刀砍毒杀（无链接，对数器）](#p8)

**文件**

| 题 | 文件 | 本地 `main` 读什么 |
| --- | --- | --- |
| 875 | [Code01_KokoEatingBananas.cpp](../cpp/class051/Code01_KokoEatingBananas.cpp) | `n h` + `n` 堆香蕉 |
| 410 | [Code02_SplitArrayLargestSum.cpp](../cpp/class051/Code02_SplitArrayLargestSum.cpp) | `n k` + `n` 个数 |
| 牛客 | [Code03_RobotPassThroughBuilding.cpp](../cpp/class051/Code03_RobotPassThroughBuilding.cpp) | 多组读到 EOF，每组 `n` + `n` 个高度 |
| 719 | [Code04_FindKthSmallestPairDistance.cpp](../cpp/class051/Code04_FindKthSmallestPairDistance.cpp) | `n k` + `n` 个数 |
| 2141 | [Code05_MaximumRunningTimeOfNComputers.cpp](../cpp/class051/Code05_MaximumRunningTimeOfNComputers.cpp) | `num n` + `n` 块电池，两个版本都打印 |
| — | [Code06_WaitingTime.cpp](../cpp/class051/Code06_WaitingTime.cpp) | 无输入，2 万轮堆模拟 vs 二分对拍 |
| 2187 | [Code06_WaitingTime2.cpp](../cpp/class051/Code06_WaitingTime2.cpp) | `n w` + `n` 个发车时间 |
| — | [Code07_CutOrPoison.cpp](../cpp/class051/Code07_CutOrPoison.cpp) | 无输入，1 万轮 DP vs 二分对拍 |
| — | [tests.cpp](../cpp/class051/tests.cpp) | 无输入，全部对拍，输出 `all pass` |

对拍在 [tests.cpp](../cpp/class051/tests.cpp)：`#define NO_MAIN` 后 include 八个文件，八道各一组暴力/独立实现对照 + 题目最大数据边界。

---

## 一、Code01：爱吃香蕉的珂珂

**题目**：`n` 堆香蕉，第 `i` 堆 `piles[i]` 根。珂珂每小时选**一堆**吃掉 `k` 根；这堆不足 `k` 根就吃完这堆，这一小时不再吃别的。求 `h` 小时内吃完所有香蕉的**最小**整数速度 `k`。[LeetCode 875](https://leetcode.cn/problems/koko-eating-bananas/)

**关键观察**：答案 `k` 单调得很直白——速度越快，用时越少。所以 `f(k) = 吃完的总小时数` 关于 `k` 单调不增，「`f(k) <= h`」这个集合是一段后缀 `[ans, +∞)`，要的就是这段后缀的左端点。答案范围：最小 1 根/小时，最大取 `max(piles)`——再快也不能更省，因为一堆香蕉一小时只能被吃一次。

**状态与不变量**：`[l, r]` 是「还没被排除的答案区间」，`ans` 记录最近一次达标的值。达标就往左收（`r = m - 1`），不达标就往右收（`l = m + 1`）。

**关键一步**：

```cpp
while (l <= r) {
    int m = l + ((r - l) >> 1);
    if (f(piles, m) <= h) { ans = m; r = m - 1; }   // 达标，记下，去左边找更小的
    else                  { l = m + 1; }            // 不达标，必须更快
}
// f : 每堆耗时 = ceil(pile / speed)
```

**边界与易错**：

1. `f` 里的向上取整只能写 `(pile + speed - 1) / speed`，不能写 `pile / speed`。本次错解变体用 `p / speed`，对 `3 6 7 11`、`h = 8` 输出 **3**，正确答案是 4——少算的那一小时把边界直接压到上界外。
2. `(pile + speed - 1)` 在 `pile = speed = 1e9` 时是 `2e9 - 1`，`int` 刚好没爆但只差 1.5 亿，写成 `long long` 更安全；返回类型本来就得是 `long long`（最坏 `n = 1e9` 堆 × 1 小时）。
3. `r` 取 `max(piles)` 而不是 `sum`：速度超过最大堆重没有意义，区间小 30 倍，二分次数也跟着少。
4. `l = 1` 不能是 0，否则 `f` 里除零。
5. 这是「命中即记答案 + 找左边界」的模板，和 `006` 里找 `>= k` 的第一位置是同一个骨架，只是判定换成了 `f`。

**自测**：`4 8 / 3 6 7 11` → `4`；`5 5 / 30 11 23 4 20` → `30`（本次已运行）。对拍 2 万组随机数据，并用「逐小时模拟」的独立实现交叉验证 `f` 的耗时；`h = 6` 时 LC 样例给 23；边界跑到 `n = 1e4`、每堆 `1e9`。

**复杂度**：`O(n · log max(piles))` 时间（每次判定 `O(n)`，二分 `log 1e9 ≈ 30` 次）、`O(1)` 额外空间。

---

## 二、Code02：分割数组的最大值（画匠问题）

**题目**：非负整数数组 `nums` 和整数 `k`，把它切成 `k` 个非空**连续**子数组，使「各段和的最大值」最小，返回这个最小值。[LeetCode 410](https://leetcode.cn/problems/split-array-largest-sum/)

**关键观察**：把 `f(limit)` 定义成「每段和都不超过 `limit` 时，最少要切几段」。`limit` 越大越省事，`f` 单调不增；「`f(limit) <= k`」同样是后缀，求左端点。答案范围 `[0, sum]`——注意这里**不能**用 `[max(nums), sum]` 偷懒，`f` 里已经用 `num > limit` 把一个元素就超限的 `limit` 直接判死，二分自然会把下界推上去。

**状态与不变量**：`f` 的贪心是「能塞就塞，塞不下才开新段」——这是这道题的经典结论：段和上界固定时，贪心切出的段数最少。`parts` 初值 1（至少一段），`sum` 是当前段的累加和。

**关键一步**：

```cpp
// f : 每段和 <= limit，最少切几段
int parts = 1, sum = 0;
for (int num : nums) {
    if (num > limit) return INT_MAX;      // 单个元素就超限，这个 limit 不可能
    if (sum + num > limit) { parts++; sum = num; }   // 开新段
    else sum += num;                      // 并进当前段
}
// 主函数：[0, sum] 上二分，f(m) <= k 就 ans = m、r = m - 1
```

**边界与易错**：

1. `sum + num` 要用 `long long` 累计（数组长度 1000、值域 1e6，和到 1e9 也算贴边），`f` 的 `limit` 参数同理用 `long long`。
2. 判定方向别搞反：是「段数**少**于等于 `k` 说明 `limit` 够宽」，不是 `parts == k`。贪心切出的段数可以小于 `k`（多切几刀不改变最大值），`< k` 同样达标。
3. `f` 返回 `INT_MAX` 而不是 `-1` 之类：它只要比 `k` 大就能触发「往右收」，用最大值最省心。
4. 一开始把 `l` 设成 `max(nums)` 也能过，但那样 `num > limit` 这个分支永远不触发，等于少写了一层保险；面试里写 `[0, sum]` + 提前判死更能说明你懂为什么。
5. 二分用 `for (long long l = 0, r = sum, m, need; l <= r;)`，`m` 也得是 `long long`，`int` 版在 `sum` 接近 `INT_MAX` 时中点会溢出。

**自测**：`5 2 / 7 2 5 10 8` → `18`；`6 5 / 2 3 1 2 4 3` → `4`（本次已运行）。对拍 8000 组小数据，暴力是 `DFS` 枚举所有 `k - 1` 个切点；另有全部元素 1e9 的边界。

**复杂度**：`O(n · log sum)` 时间（`log 1e9 ≈ 30` 次判定）、`O(1)` 额外空间。

---

## 三、Code03：机器人跳跃问题

**题目**：`N + 1` 座建筑，编号 0..N，0 号高度 0，第 `i` 座高 `H(i)`。机器人从 0 号出发，能量 `E` 跳到下一座：`H(k+1) > E` 就失去 `H(k+1) - E`，否则得到 `E - H(k+1)`。全程能量不能为负，求能通关的**最小**初始能量。[牛客练习](https://www.nowcoder.com/practice/7037a3d57bbd4336856b8e16a9cafd71)

**关键观察**：初始能量越大越容易通关，单调。范围取 `[0, max(H)]`——为什么上界是最大高度就够了？因为**一旦能量 `>= max`，后面每跳都是加能量**（`E >= H` 走的是 `E += E - H >= E`），只会越滚越大，所以 `max` 一定够。这个观察还顺手救了溢出：`f` 里必须写 `if (energy >= max) return true;` 提前收工。

**状态与不变量**：`f(energy)` 从头扫到尾，`energy` 是「跳完当前这座后剩下的能量」；`energy < 0` 立刻失败。

**关键一步**：

```cpp
static bool f(long long energy, int max) {
    for (int i = 1; i <= n; i++) {
        if (energy <= arr[i]) energy -= arr[i] - energy;   // 失去
        else                  energy += energy - arr[i];   // 得到
        if (energy >= max) return true;   // ★ 关键：越界前必须收手
        if (energy < 0) return false;
    }
    return true;
}
```

**边界与易错**：

1. `energy >= max` 这一行不是优化，是**正确性**。能量按 `2E - H` 增长是指数的，`1e5` 座建筑的能量能到 `2^100000`，`long long` 也装不下，溢出成负数后 `f` 会谎报失败。原 java 注释里特地写了「这里很阴」。
2. 用 `energy <= arr[i]` 而不是 `<`：相等时 `else` 分支算出来是 `energy += 0`，结果一样，但写成 `<=` 语义更清楚（「不大于」就是失去）。
3. ACM 模式：`MAXN = 100001` 的全局数组 + 快速读入，多组数据 `while (cin >> n)` 处理到 EOF；提交牛客时把类名/结构体名改成 `Main`，别抄 `main` 里的注释。
4. `r` 取 `max(arr[1..n])`，别用 `sum`：能量到 `max` 就通关了，区间小一大截。
5. `compute` 的 `ans` 初值写 -1，正常数据必有解（`max` 本身一定通关），-1 只是兜底。

**自测**：`5 / 3 4 3 2 4` → `4`；`1 / 100` → `50`（本次已运行）。对拍 2 万组小数据，暴力是枚举 `0..max` 逐个试；特值 `{4,4}` → 3、`{1,100}` → 26、`{100,1}` → 51，另有 `n = 1e5` 交替高度（专门压 `energy >= max` 这行）的边界。

**复杂度**：`O(n · log max)` 时间、`O(1)` 额外空间（不算读入数组）。

---

## 四、Code04：找出第 K 小的数对距离

**题目**：整数数组 `nums`，下标对 `(i, j)` 的距离是 `|nums[i] - nums[j]|`，求所有 `i < j` 的数对中第 `k` 小的距离。[LeetCode 719](https://leetcode.cn/problems/find-k-th-smallest-pair-distance/)

**关键观察**：距离值本身单调——`f(d) = 距离 <= d 的数对个数` 关于 `d` 单调不减，于是「`f(d) >= k`」是后缀，左端点就是第 `k` 小距离。判定怎么做到 `O(n)`？排序后差值随下标单调，用**同向双指针**：固定 `l`，把 `r` 推到满足 `nums[r] - nums[l] <= d` 的最远处，中间那 `r - l` 对数全部达标。

**状态与不变量**：`r` 只增不减——`l` 往右走时 `nums[l]` 变大，`nums[r] - nums[l]` 变小，所以原来的 `r` 永远合法，不需要回退。

**关键一步**：

```cpp
int countLE(const vector<int>& arr, int limit) {
    int ans = 0, n = (int)arr.size();
    for (int l = 0, r = 0; l < n; l++) {
        while (r + 1 < n && arr[r + 1] - arr[l] <= limit) r++;
        ans += r - l;                       // [l+1, r] 都达标
    }
    return ans;
}
// 主函数：[0, max - min] 上二分，countLE(m) >= k 就 ans = m、r = m - 1
```

**边界与易错**：

1. 判定必须是 `cnt >= k`，写成 `> k` 就永远等不到「恰好第 k 个」，答案往上漂。本次错解变体写成 `> k`，对 `1 3 1`、`k = 1` 输出 **2**（真实只有 `(1,1)` 一对，答案 0）。
2. `while (r + 1 < n && ...)` 和 `for (l = 0, r = 0; ...)` 的初值：`r` 从 0 起步、且 `r` 永远 `>= l`，`ans += r - l` 才是 `[l+1, r]` 的长度。
3. 上界 `nums[n-1] - nums[0]` 就是最大可能距离，够了；`nums` 先排序，`max - min` 才有意义。
4. `k` 可能等于 `n(n-1)/2`（最大那个），计数会超过 `int`（`n = 1e4` 时 5e7 还在 `int` 内，`n = 1e5` 就到 5e9），用 `long long` 更稳。
5. 排序是必须的：不排序的话「差值随下标单调」不成立，双指针失效。

**自测**：`3 1 / 1 3 1` → `0`；`3 3 / 1 6 1` → `5`（本次已运行）。对拍 8000 组小数据（`n <= 30`，暴力枚举所有数对排序取第 `k` 个），另有 `k = 1` 与 `k = 全部` 两端边界、`1e4` 组随机交叉。

**复杂度**：`O(n log n + n log(max - min))` 时间（排序 + `log 1e9 ≈ 30` 次 `O(n)` 判定）、`O(1)` 额外空间。

---

## 五、Code05：同时运行 N 台电脑的最长时间

**题目**：`n` 块电池，`batteries[i]` 是第 `i` 块的电量；`num` 台电脑同时运行，每块电池同时只能供一台电脑，电池可以随时插拔换电脑。求所有电脑能同时运行的**最长**分钟数。[LeetCode 2141](https://leetcode.cn/problems/maximum-running-time-of-n-computers/)

**关键观察**：二分的答案 `time` 就是「每台电脑至少能跑到 `time`」。判定很巧——电量 `x > time` 的电池一次只能服务一台电脑跑完整个 `time`（多出来的电在当时用不上，但换台电脑时还能接着用），所以它只能兑现「一台机器的一个 `time`」；电量 `x <= time` 的电池则是**碎片**，全部电量都能被拼起来。于是 `num` 先减掉「大电池」的块数，剩下的碎片总电量够不够 `num × time` 就行。

**状态与不变量**：`f1` 里边扫边扣 `num`：`x > time` 就 `num--`（吃掉一台电脑的额度），否则 `sum += x`（进碎片池）；扫完 `sum >= num × time` 即达标。`f2` 先做一个贪心：若碎片总量 `sum > max × num`，直接返回 `sum / num`——此时电池比需求多，答案不用二分。

**关键一步**：

```cpp
static bool f1(const vector<int>& arr, int num, long long time) {
    long long sum = 0;
    for (int x : arr) {
        if (x > time) num--;        // 这块电池单独扛一台
        else sum += x;              // 碎片，攒起来
    }
    return sum >= (long long)num * time;
}
// 主函数：v1 在 [0, sum] 上二分；v2 先判 sum > max*num 直接开方，否则 [0, max] 上二分
```

**边界与易错**：

1. `num * time` 必须转 `long long` 再乘：`num = 1e5`、`time = 1e9` 时是 1e14，`int` 直接溢出成负数，判定恒真。
2. 返回值是 `long long`。`num = 1` 时答案能到 `sum = 1e14`（`tests.cpp` 里专门用「1 台 + 1e5 块 1e9」压这条）。
3. `x > time` 的严格大于别丢：`x == time` 走哪边都对（当碎片也正好够，当整块也正好够），但漏掉 `num--` 会变成「一块大电池同时喂多台」，答案偏大。
4. 上界 `[0, sum]` 对 v1 是最松的写法；v2 的 `[0, max]` 更紧，前提是先处理「电多到用不完」的分支，别在 `max` 上界下漏算。
5. 两个版本答案必然一致，`main` 一行打 `v1 v2` 就是最省事的自检。

**自测**：`2 3 / 3 3 3` → `4 4`；`1 4 / 1 1 1 1` → `4 4`（本次已运行）。对拍 8000 组小数据，独立判定用「`Σ min(b, t) >= n·t`」；边界 `num = 1` 全 1e9 → `1e14`、`num = 1e5` 各 1e9。

**复杂度**：`O(n · log sum)` 时间（v1；v2 是 `O(n log max)`）、`O(1)` 额外空间。

---

## 六、Code06：计算等位时间

**题目**：`n` 个服务窗口，第 `i` 个窗口每人服务 `arr[i]` 分钟、开始服务时刻 `arr[i]`；一共 `w` 个人排队，每人挑最早空出来的窗口。求第 `w` 个人开始服务的时刻（`w >= 1`）。这是谷歌面试题风格的原题，没有站内链接，用对数器验证。

**关键观察**：两种完全不同的解法，正好互相兜底。`waitingTime1` 是**堆模拟**：把窗口按「下次空出时间」丢进小根堆，模拟 `w` 个人，时间复杂度 `O(w log n)`，数据大就废了。`waitingTime2` 是**二分**：直接猜答案 `time`，数一数 `time` 之前（含）能开始服务多少人——第 `i` 个窗口在 `time` 内能开 `time / arr[i] + 1` 个人（`+1` 是「0 时刻本来就有一个人在服务」），总数 `>= w + 1` 就说明第 `w` 个人已经能开始（下标从 0 起，所以是 `w + 1`）。

**状态与不变量**：二分的 `f(time) = Σ(time / arr[i] + 1)` 关于 `time` 单调不减；判定用 `>= w + 1`，命中就往左收。

**关键一步**：

```cpp
static long long f(const vector<int>& arr, long long time) {
    long long ans = 0;
    for (int num : arr) ans += (time / num) + 1;   // 含 0 时刻那一位，所以是 +1
    return ans;
}
// 主函数：[0, min(arr) * w] 上二分，f(m) >= w + 1 就 ans = m、r = m - 1
```

**边界与易错**：

1. `w = 0` 返回 0（本题 `w >= 1` 但模板要挡），`arr` 空返回 0。
2. 上界 `min(arr) * w` 得用 `long long`：`w = 1e9`、`min = 1e6` 时 `1e15`，`int` 乘出来是垃圾。原 java 那行就是 `int` 相乘，是这题最大的坑。
3. `+1` 千万不能丢，也别把判定写成 `>= w`：这两处一起错会「负负得正」骗过一部分数据，但单独错一处就偏一个窗口。这正是 `Code06_WaitingTime2` 与它的唯一差别（见下一节）。
4. 堆模拟版要存「下一次空出时间 + 服务时长」两元组，弹出后 `now = max(now, top.time)` 再累加；只存空出时间的话，模拟会算成「窗口按原节奏服务」，对不上题意。
5. 这是本集唯一「`f` 里带常数 +1」的题：`f` 数的不是「服务完几个人」，而是「第几个人能开始」，两种事件的计数差一位。

**自测**：本次直接跑文件里的对数器，2 万轮 `n <= 50`、`arr[i] <= 30`、`m <= 3000`，堆模拟与二分答案全等，1721 ms 打完「测试开始 / 测试结束」（本次已运行）。`tests.cpp` 里另有 8000 组独立对拍、`m = 0` 与单人两组边界、1000 个窗口 `m = 1e9`（答案 1e6）。

**复杂度**：模拟版 `O(w log n)` 时间 / `O(n)` 空间；二分版 `O(n · log(min·w))` 时间 / `O(1)` 额外空间。

---

## 七、Code06_2：完成旅途的最少时间

**题目**：`n` 辆公交车，第 `i` 辆每 `time[i]` 分钟跑一趟，每趟载 1 人；求载完 `totalTrips` 人最少要多少分钟。[LeetCode 2187](https://leetcode.cn/problems/minimum-time-to-complete-trips/)

**关键观察**：和上一节是同一道题的在线版，骨架一模一样，只有两处常数不同：`f(time) = Σ time / time[i]`（数的是**完成**的趟数，没有 `+1`），判定用 `f(time) >= totalTrips`（不是 `+1`）。上界 `min(time) * totalTrips`——全用最快那辆车，一定够。

**状态与不变量**：`f` 单调不减，命中往左收；`ans` 初值 0 只在「`totalTrips = 0`」时被用到，正常数据必有解。

**关键一步**：

```cpp
static long long f(const vector<int>& arr, long long time) {
    long long ans = 0;
    for (int x : arr) ans += time / x;
    return ans;
}
// 主函数：[0, min(arr) * totalTrips] 上二分，f(m) >= w 就 ans = m、r = m - 1
```

**边界与易错**：

1. 判定写成 `>= w` 而不是 `> w`。本次错解变体写成 `> w`，对 `1 2 3`、`w = 5` 输出 **4**，正确答案 3。
2. 上界乘法依然要 `long long`：`totalTrips = 1e7`、`min = 1e7` 时 `1e14`。
3. `totalTrips = 0` 返回 0，别让二分从 `l = 0` 一路收到 -1。
4. 这题和 `Code06_WaitingTime` 摆在一起看最值：`+1` 与 `w+1` 是成对出现的，改一处必须改另一处，否则差一个窗口/一趟车。
5. `time[i]` 可能为 0 吗？题目保证 `>= 1`，但真遇上 0 会除零——写题解时把这条当成隐含前提记下来。

**自测**：`3 5 / 1 2 3` → `3`；`1 1 / 2` → `2`（本次已运行）。对拍 8000 组小数据，暴力是逐分钟累加（数据小才敢这么干），另有 `totalTrips = 1`、单辆车 `1e9 × 1e9` 的边界。

**复杂度**：`O(n · log(min · totalTrips))` 时间、`O(1)` 额外空间。

---

## 八、Code07：刀砍毒杀

**题目**：怪兽 `hp` 点血。你有一排技能：第 `i` 个技能造成 `cuts[i]` 点直接伤害，并让怪兽从**下一回合起**每回合掉 `poisons[i]` 点血（毒可以叠加，每回合都结算）。每回合你必须选一个技能用，回合数不限，求打死怪兽的**最少回合数**（`n <= 1e5`，`hp, cuts, poisons <= 1e9`）。无站内链接，用对数器验证。

**关键观察**：回合数越少越难，单调。猜答案「用 `limit` 回合」，问题是：这 `limit` 回合怎么排技能？经典结论——**每回合的收益独立可加**，第 `i` 回合用技能 `j`，它贡献 `max(cuts[j], (limit - i - 1) * poisons[j])`；而且技能可以被反复使用（没有冷却），所以只需在「按剩余回合数从大到小」的顺序上贪心取最大的那一个。`fast1` 是三维 DP 做精确解（只在小数据上跑，当标准答案），`fast2` 就是二分 + 这个贪心。

**状态与不变量**：`f(limit)` 里把技能按下标走、剩余回合 `limit - j` 递减，逐个扣血；一旦 `hp <= 0` 立刻返回 true。因为贪心结论保证「每回合选当前最优」就是最优，所以 `f` 是精确判定，不是近似。

**关键一步**：

```cpp
static bool f(const vector<int>& cuts, const vector<int>& poisons, long long hp, long long limit) {
    int n = (int)min(cuts.size(), (size_t)limit);       // 最多用 limit 个技能
    for (int i = 0, j = 1; i < n; i++, j++) {
        hp -= max((long long)cuts[i], (long long)(limit - j) * (long long)poisons[i]);
        if (hp <= 0) return true;
    }
    return false;
}
// 主函数：[1, hp + 1] 上二分，f(m) 成立就 ans = m、r = m - 1
```

**边界与易错**：

1. `limit - j` 是「这一刀之后还能毒几回合」，写成 `limit - i` 会整体多毒一回合，小数据看不出来，大数据直接偏小。
2. 上界 `hp + 1`：`hp` 点血用刀砍（`cuts >= 1`）最多 `hp` 回合；`+1` 是为了让二分有一个必然不可行的右端，收敛更快也更干净。
3. `f` 的乘法是 `1e9 × 1e9` 量级，`(long long)` 强转必须写在乘法**之前**，转结果没用。
4. `n = min(len, limit)`：回合数少于技能数时，只用前 `limit` 个技能；`limit` 是 `long long`，取 `min` 要转类型，否则 `size_t` 混比出警告。
5. `fast1` 别拿去做大数据：三维 DP 的状态数是 `O(n · hp)` 级，注释里写得很清楚「数据量大了 fast1 超时，只在小数据验证 fast2」。

**自测**：本次跑文件里的对数器，1 万轮 `n <= 30`、`cuts/poisons <= 20`、`hp <= 300`，三维 DP 与二分答案全等，3714 ms 打完「测试开始 / 测试结束」（本次已运行）。`tests.cpp` 里另有 4000 组 `2^n` 枚举动作序列的暴力对拍，边界：全 1e9、`hp = 1e9` → 1；`cuts = 1`、`poisons = 1e9`、`hp = 1e9` → 2。

**复杂度**：`O(n · log hp)` 时间（`log 1e9 ≈ 30` 次判定）、`O(1)` 额外空间。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `long` 宽度 | Java 的 `long` 是 64 位，C++ 在 Windows 上 `long` 只有 32 位——所有 Java `long` 全部换成 `long long`（`f` 的返回、`time` 参数、`ans`） |
| `Integer.MAX_VALUE` | 用 `<climits>` 的 `INT_MAX`，`bits/stdc++.h` 已带 |
| `Math.max/min` | 混 `long long` 时要显式转，`max(a, (long long)b)`；`max` 两个参数类型不同会推导失败 |
| `PriorityQueue<int[]>` | 换成 `priority_queue<pair<long long,long long>, vector<...>, greater<...>>`，`pair` 默认按第一关键字比较，正好对标 `[空出时间, 服务时长]` |
| `(int) arr.length` | `(int)arr.size()`，先转 `int` 再进下标运算，避免 `size_t` 回绕 |
| ACM 模式 | Code03 原 java 用 `StreamTokenizer` 快读，C++ 版写了 `readInt` 快读 + 全局 `arr`，提交牛客改 `Main` |
| `Arrays.sort` | `sort(nums.begin(), nums.end())`，原地升序 |
| 两版并存 | Code05 的 `maxRunTime1/2`、Code06 的 `waitingTime1/2`、Code07 的 `fast1/fast2` 都保留，`main` 打两行做交叉验证 |
| 对数器 | Code06、Code07 的 `main` 原样就是对数器（`srand(12345)`、2 万 / 1 万轮），跑一行看「测试开始 / 测试结束」即可 |
| 提交方式 | LeetCode 题改结构体名为 `Solution`；`main` 被 `#ifndef NO_MAIN` 包住，`tests.cpp` 用 `#define NO_MAIN` 全部 include |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：八个 `Code0X*.cpp` 逐个 `g++ -std=c++17 -O2 -Wall`，全部 0 error、0 warning；`tests.cpp` 同样 0 error、0 warning。
- `tests.cpp` 本次实跑（1315 ms）输出：

```
all pass
```

- 覆盖内容：Code01 随机两万组 + `f` 与逐小时模拟交叉 + LC 两样例（`h = 5` → 30、`h = 6` → 23）+ `n = 1e4`、每堆 1e9；Code02 八千组 DFS 暴力 + 样例 + 全 1e9 边界；Code03 两万组枚举暴力 + 特值 `{3,4,3,2,4}`→4、`{4,4}`→3、`{100}`→50、`{1,100}`→26、`{100,1}`→51 + `n = 1e5` 交替高度；Code04 八千组暴力 + 一万组随机交叉 + `k = 1` / `k = 全部`；Code05 八千组 vs「`Σ min(b,t) >= n·t`」独立判定 + `num = 1` 全 1e9 → `1e14`；Code06 八千组堆 vs 二分 + `m = 0`、单人 + 1000 窗口 `m = 1e9` → 1e6；Code06_2 八千组递增暴力 + 样例 `{1,2,3}`、`w = 5` → 3；Code07 四千组 `2^n` 枚举动作序列 + 边界（全 1e9、`hp = 1e9` → 1；`cuts = 1`、`poisons = 1e9` → 2）。
- 各题 `main` 本次实跑：`4 8 / 3 6 7 11` → `4`、`5 5 / 30 11 23 4 20` → `30`；`5 2 / 7 2 5 10 8` → `18`、`6 5 / 2 3 1 2 4 3` → `4`；`5 / 3 4 3 2 4` → `4`、`1 / 100` → `50`；`3 1 / 1 3 1` → `0`、`3 3 / 1 6 1` → `5`；`2 3 / 3 3 3` → `4 4`、`1 4 / 1 1 1 1` → `4 4`；`3 5 / 1 2 3` → `3`、`1 1 / 2` → `2`；Code06 对数器（2 万轮）1721 ms 打完「测试开始 / 测试结束」；Code07 对数器（1 万轮）3714 ms 打完「测试开始 / 测试结束」。
- 三个错误变体在 `tmpdir\c051\scratch_bug.cpp` 单独编译运行（未进 `cpp/`），真实输出：珂珂 `f` 用向下取整 `p / speed` → **3**（正确 4）；第 K 小数对距离判定写 `cnt > k` → **2**（正确 0）；完成旅途判定写 `> w` → **4**（正确 3）。三条「自测/易错」里的数字就是这里跑出来的。
- 待核实：Code06 与 Code07 无公开题号（前者是谷歌面试题，后者是大厂笔试题），只能靠对数器验证；链接只写原 java/cpp 注释里给出的那些。另：`cpp/class051/*.cpp` 是 **GBK 编码**（含中文注释和「测试开始」等中文字符串），改动这些文件必须按 GBK 保存，否则注释和输出会乱码——本集只写 `md/`，没有触碰源码。

</details>
