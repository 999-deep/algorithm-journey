# 073【必备】背包dp-01背包、有依赖的背包

> 视频：[算法讲解073（B站 · 左程云）](https://www.bilibili.com/video/BV1NN41137jF)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 一维到三维 DP、子数组累加和、LIS、背包，机试核心

**本集解决什么**：把 01 背包的「每个物品展开要/不要」写透，再用它对付三道变形题（夏季特惠、目标和、最后一块石头的重量 II），然后处理「主件带附件」的有依赖背包，最后用一道与背包无关的题说明：**不能用 01 背包硬解的时候，堆才是正解**。

**先学什么**：PPT 写得明确——「讲解067、讲解068 - 二维动态规划及其空间压缩技巧」；「【必备】课程的动态规划大专题从讲解066开始，建议从头开始学习会比较系统」。本集所有题都是「二维 DP 拍成一维」这一条线的延伸，先看 [068【必备】动态规划-空间压缩](../notes/class068.html) 再来。

## 题目目录

- [Code01 01背包（P1048 采药）](#p1)
- [Code02 夏季特惠（LeetCode tJau2o）](#p2)
- [Code03 目标和（LeetCode 494）](#p3)
- [Code04 最后一块石头的重量 II（LeetCode 1049）](#p4)
- [Code05 有依赖的背包（P1064 金明的预算方案）](#p5)
- [Code06 非负数组前 k 个最小的子序列和](#p6)
- [Code07 找出数组的第 K 大和（LeetCode 2386）](#p7)

**文件**：[Code01_01Knapsack.cpp](../cpp/class073/Code01_01Knapsack.cpp)、[Code02_BuyGoodsHaveDiscount.cpp](../cpp/class073/Code02_BuyGoodsHaveDiscount.cpp)、[Code03_TargetSum.cpp](../cpp/class073/Code03_TargetSum.cpp)、[Code04_LastStoneWeightII.cpp](../cpp/class073/Code04_LastStoneWeightII.cpp)、[Code05_DependentKnapsack.cpp](../cpp/class073/Code05_DependentKnapsack.cpp)、[Code06_TopKMinimumSubsequenceSum.cpp](../cpp/class073/Code06_TopKMinimumSubsequenceSum.cpp)、[Code07_FindKthSum.cpp](../cpp/class073/Code07_FindKthSum.cpp)、[tests.cpp](../cpp/class073/tests.cpp)

---

## 一、Code01：01背包（P1048 采药）

**关键观察**：每件物品只有「拿」和「不拿」两种可能，`dp[i][j]` 只依赖第 `i-1` 行，所以第一维可以拍掉；拍掉以后，只要保证「读到的还是上一行」，内层 `j` 就必须倒序——`j - cost[i]` 比 `j` 小，倒着走时它尚未被本行更新，正好是旧值。

**关键一步**：

```cpp
for (int j = t; j >= cost[i]; j--) {
    dp[j] = max(dp[j], dp[j - cost[i]] + val[i]);
}
```

**边界与易错**：`j` 写成正序就静默退化为完全背包（答案偏大，不报错）；二维版 `compute1` 里用 `if (j - cost[i] >= 0)` 挡负下标，一维版靠 `j >= cost[i]` 当前提；`compute2` 开头 `fill(dp, dp + t + 1, 0)` 不能省，`dp` 是复用的静态数组；价值是 `int`，原题（`t ≤ 1000`、价值 ≤ 100）不会溢出，换大数据要改 `long long`。

**自测**：P1048 样例 `70 3 / 71 100 / 69 1 / 1 2`，前两件都装不下（71 > 70），答案是 `3`（69 + 1 恰好 70）。本次已运行，输出 `3`；能抓出「`j` 正序」「`cost/val` 读反」两类错。

**复杂度**：时间 `O(n·t)`，空间 `O(t)`（二维版 `O(n·t)`）。

---

## 二、Code02：夏季特惠（LeetCode tJau2o）

**关键观察**：把「心理上不吃亏」翻译成钱。买一件商品，实际支出是现价 `cur`，得到的优惠是 `pre - cur`，所以它的净收益（好处）是 `well = (pre - cur) - cur = pre - 2·cur`。`well ≥ 0` 的商品**一定买**，等价于把预算 `x` 增加 `well`、快乐值直接累加；`well < 0` 的商品才是真背包物品，花费 `-well`、价值为快乐值。

**关键一步**：

```cpp
long long well = pre - cur - cur;
if (well >= 0) { x += (int)well; ans += happy; }
else { cost[m] = (int)(-well); val[m++] = happy; }
```

**边界与易错**：`well` 是 `pre - cur - cur`，少减一次 `cur` 就会把「需要花钱」的商品误判成「一定买」；`x` 会被必买商品抬大，所以 `dp` 必须按当前 `x + 1` 动态开（原版固定长度 `MAXX` 数组有越界隐患，C++ 版已改成 `vector<long long> dp(x + 1, 0)`）；商品下标是 `1..m-1`，背包循环要写 `i < m`——原 Java 写的是 `i <= m`，首组数据 `cost[m]` 恰好为 0 所以看不出来，多组数据会把上一组残留当成一件便宜商品，C++ 版已改为 `i < m` 并在源码里标了【修正原版 bug】。

**自测**：`3 100 / 10 3 5 / 10 8 10 / 100 80 100` → `115`（第一件必买：`x` 变 104、快乐 5；剩两件花费 6 和 60，装得下，快乐 110）。边界单测 `1 5 / 10 9 3` → `0`：优惠只有 1 元、超预算 4 元，不该买；若把 `well` 写成 `pre - cur` 会错输出 `3`。两组本次都已运行。

**复杂度**：时间 `O(n·x')`（`x'` 是抬高后的预算），空间 `O(x')`。

---

## 三、Code03：目标和（LeetCode 494）

**关键观察**：每个位置填 `+` 或 `-`，等价于把数组分成正集合 `A` 和负集合 `B`，要求 `sum(A) - sum(B) = target`。两边同时加上 `sum(A) + sum(B)`（也就是总和 `sum`），得到 `2·sum(A) = target + sum`——于是「凑出 target 的表达式个数」= 「子集累加和恰好是 `(target+sum)/2` 的子集个数」，成了一道士气的 01 背包**计数**题。

**关键一步**：

```cpp
if (sum < target || ((target & 1) ^ (sum & 1)) == 1) return 0;
return subsets(nums, (target + sum) >> 1);
// subsets 里：
dp[0] = 1;
for (int num : nums) for (int j = t; j >= num; j--) dp[j] += dp[j - num];
```

**边界与易错**：两个前置判断缺一不可——`sum < target` 直接 0，奇偶不同也直接 0（`(target&1) ^ (sum&1)` 为 1）；`subsets` 里 `t < 0` 要返回 0（`target` 为负时 `>> 1` 可能落到负数）；这是计数不是最大值，`dp[0] = 1`、其余初值 0，且 `j` 必须倒序（否则同一元素被重复计数）；四版是递进的——`findTargetSumWays1` 纯递归 `O(2^n)`、`2` 记忆化（`i` 与 `sum` 打包成一个 `long long` 当 key）、`3` 把 `sum` 平移成下标做二维 DP、`4` 就是上面的背包转化。

**自测**：`nums = [1,1,1,1,1]`、`target = 3`，四版各输出 `5`（本次已运行，main 连打四行 `5`）；这个样例同时校验「计数不重不漏」和「奇偶剪枝不误杀」。

**复杂度**：暴力 `O(2^n)`；记忆化与二维 DP `O(n·sum)`；背包版 `O(n·sum/2)` 时间、`O(sum/2)` 空间。

---

## 四、Code04：最后一块石头的重量 II（LeetCode 1049）

**关键观察**：每次粉碎 `x ≤ y` 剩 `y - x`，整个过程等价于把石头分成两堆、用大减小，最后剩的就是 `|sum(A) - sum(B)|`。要它最小，就让一堆尽量贴近 `sum/2` 但不超过——于是是「子集累加和不超过 `sum/2` 且尽量大」的 01 背包。

**关键一步**：

```cpp
int best = near(nums, sum / 2);
return sum - best - best;
// near：dp[j] = max(dp[j], dp[j - num] + num)，j 从 t 倒序
```

**边界与易错**：返回 `sum - 2*best`，不是 `sum - best`；`dp[j]` 存的是「不超过 `j` 的最大子集和」（初值全 0），和 01 背包的「最大价值」写法同形但初值/转移里的项都换成 `num`；原 Java 写 `int near = near(nums, sum / 2);` 在 C++ 里初始化式中的 `near` 会解析成刚声明的变量，编译不过，所以 C++ 版把局部变量改名 `best`、方法名 `near` 保留；空数组时 `sum = 0`、`t = 0`，返回 0。

**自测**：`stones = [2,7,4,1,8,1]` → `1`（本次已运行）。这个样例能抓「返回 `sum - best`」「`dp` 初值写成负无穷」两类错。

**复杂度**：时间 `O(n·sum/2)`，空间 `O(sum/2)`。

---

## 五、Code05：有依赖的背包（P1064 金明的预算方案）

**关键观察**：每个主件最多带 2 个附件、附件不能单独买，所以「主件 + 它的附件」必须整体决策。一个复合物品只有 5 种买法：不买 / 只主 / 主+附1 / 主+附2 / 主+附1+附2。对**复合物品**做 01 背包，枚举这 5 种可能，复杂度仍是 `O(件数 × 容量)`，不会因为附件升阶。

**关键一步**：

```cpp
dp2[i][j] = dp2[p][j];                                  // p = 上一个主件所在行
if (j - cost[i] >= 0) ...                               // 只要主件
if (fan1 != -1 && j - cost[i] - cost[fan1] >= 0) ...    // 主 + 附1
if (fan2 != -1 && j - cost[i] - cost[fan2] >= 0) ...    // 主 + 附2
if (fan1 != -1 && fan2 != -1 && 三者都装得下) ...        // 主 + 附1 + 附2
```

**边界与易错**：`p` 记录上一个主件的行号，附件行不写表（`king[i]` 为假直接跳过），所以第 `i` 行只在它是主件时有意义；收益是 `价格 × 重要度`（`v*p`），不是重要度本身；每种组合的**总花费要连附件一起算**，任一组合下标为负就整支跳过；`fan1/fan2` 用 `-1` 表示不存在，判断顺序别写成 `fans[i] >= 1 && ...` 之外的花样；空间压缩版开头 `fill(dp, dp + n + 1, 0)`，主件循环里 `j` 从 `n` 递减（组内 5 种是互斥的，都从旧行取值）。

**自测**：P1064 样例 `1000 5 / 800 2 0 / 400 5 1 / 300 5 1 / 400 3 0 / 500 2 0` → `2200`（本次已运行）。这一组主件带两个附件，能抓「附件当主件单独买」「组合花费漏加附件」两类错。

**复杂度**：时间 `O(m·n)`（常数 5），空间压缩后 `O(n)`。

---

## 六、Code06：非负数组前 k 个最小的子序列和

**关键观察**：`n` 和 `k` 都到 `10^5`、`nums[i]` 到 `10^6`，累加和能到 `10^11`——按「和」开数组的 01 背包解法直接出局（原注释就写「用 01 背包的解法是不行的」）。正解是堆：数组排序后，一个子序列由「最右下标 `right` + 累加和 `sum`」唯一确定，从最小的状态出发，每次扩展出两个新状态即可不重不漏地按和递增枚举。

**关键一步**：

```cpp
heap.push({(long long)nums[0], 0});
for (int i = 1; i < k; i++) {
    auto [sum, right] = heap.top(); heap.pop();
    ans[i] = sum;
    if (right + 1 < n) {
        heap.push({sum - nums[right] + nums[right + 1], right + 1});  // 换掉最右元素
        heap.push({sum + nums[right + 1], right + 1});                // 再加上下一个
    }
}
```

**边界与易错**：`ans[0] = 0` 是空集，堆里第一项是 `nums[0]`（第 2 小）；`k = 1` 时循环不进，直接返回全 0；两个扩展缺一不可——只推「加」会漏掉「换」，只推「换」会漏掉「连续取」；原 Java 用 `int` 存累加和（`10^5 × 10^6` 会溢出），C++ 版 `topKSum3` 改成 `long long`、`equals` 也补了 `long long` 重载；`topKSum1`（`2^n` 全枚举排序）和 `topKSum2`（按和开数组的 01 背包计数）都只配当对数器。

**自测**：main 自带 5000 轮对数器（`len ≤ 15`、值 ≤ 40，三份实现互拍），本次已运行，输出「测试开始 / 测试结束」、无「出错了！」；`tests.cpp` 里另做了 `k = 100000` 的边界，第 100000 小 = `554`。

**复杂度**：时间 `O(n log n + k log k)`，空间 `O(n + k)`。

---

## 七、Code07：找出数组的第 K 大和（LeetCode 2386）

**关键观察**：第 k 大不好直接求，转成第 k 小。先把所有正数加起来得 `sum`，这就是最大子序列和（对应「绝对值数组取空集」）；再把每个数取绝对值记为 `a`，则 **nums 的第 k 大子序列和 = `sum` 减去 a 的第 k 小子序列和**。于是问题变成 Code06 同款的「第 k 小子序列和」，堆结构一模一样。

**关键一步**：

```cpp
if (nums[i] > 0) sum += nums[i]; else nums[i] = -nums[i];
sort(nums.begin(), nums.end());
heap.push(Node(-1, 0LL));                 // 空集 = a 的第 1 小
for (int i = 1; i < k; i++) { /* 弹最小，推 idx+1 与「换掉最右」 */ }
return sum - heap.top().val;
```

**边界与易错**：负数必须先取绝对值再排序，否则堆的扩展顺序不再单调，答案会乱；空集的下标记 `-1`，所以「换掉最右」那支要判 `idx >= 0`；`k = 1` 时循环不进，答案就是 `sum`；`Node` 比较器必须按 `val` 升序（`greater` 语义）；`sum` 与堆里的 `val` 用 `long long`；这是「允许重复的子序列和」题，不要和「不同子序列」混淆。

**自测**：`nums = [2,4,-2]`、`k = 5` → `2`（本次已运行）。手算：全部子序列和降序为 6、4、4、2、2…，第 5 个是 2，正好卡在「取绝对值后转第 k 小」这条链路上。

**复杂度**：时间 `O(n log n + k log k)`，空间 `O(k)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类名 | 原 Java 类名保留成同名 `struct`；LeetCode 模式提交时改 `Solution`，洛谷改 `Main` |
| 静态成员 | `public static int[] cost = new int[MAXM]` → `inline static int cost[MAXM]`，C++17 类内初始化即可 |
| `int near = near(...)` | C++ 里初始化式会解析成刚声明的变量，编译不过；Code04 把局部变量改名 `best` |
| 局部 `dp` 遮蔽静态 `dp` | Code05 的二维表改名 `dp2`（Java 允许遮蔽，C++ 也能编，但很容易读错） |
| 累加和溢出 | Code06 原版 `int` 存累加和会溢出（`1e5 × 1e6`），C++ 版 `topKSum3` 改 `long long` |
| 动态开表 | Code02 的 `dp` 依赖被抬高后的 `x`，C++ 用 `vector<long long> dp(x + 1, 0)`，不再用固定 `MAXX` |
| 记忆化 key | Code03 把 `(i, sum)` 打包成一个 `long long` 放进 `unordered_map`，替代 Java 的 `HashMap<Long,Integer>` |
| 读入 | `StreamTokenizer` 读到 EOF → `while (cin >> t >> n)`；LeetCode 模式的题在 cpp 里补了最小 `main` |
| 输出 | `PrintWriter.println` → `cout << x << '\n'`，关同步后足够快 |

<details><summary>编译、自测与验证记录（点开）</summary>

- 编译：8 个 cpp（7 题 + tests）逐个 `g++ -std=c++17 -O2 -Wall`，**0 error、0 warning**。
- 各题 main 自测（本次实跑）：Code01 P1048 样例 → `3`；Code02 → `115`，边界 `1 5 / 10 9 3` → `0`，两组数据 `2 100 / ...` → `15`；Code03 四版 → `5 5 5 5`；Code04 → `1`；Code05 → `2200`；Code06 对数器 → `测试开始 / 测试结束`；Code07 → `2`。
- `tests.cpp`（`-DNO_MAIN` 后 include 七个 cpp）实跑输出：

```
Code01 ok, 边界答案 = 34224
Code02 ok, 边界答案 = 2428978
Code03 ok
Code04 ok, 边界答案 = 1
Code05 ok, 边界答案 = 99305
Code06 中等数据 sum = 51561
Code06 ok, 第 100000 小 = 554
Code07 ok
all pass
```

- 对拍方式（逐个题）：
  - Code01：300 组随机（`t ≤ 40`、`n ≤ 8`）与 `2^n` 枚举互拍；再在 `n = 100、t = 1000`（P1048 上限）上让 `compute1` 与 `compute2` 互相验证。
  - Code02：400 组随机与「枚举子集、判 `优惠和 + x ≥ 支出`」暴力互拍；再在 `n = 500、x = 100000` 上与测试里独立写的二维背包交叉验证。
  - Code03：250 组随机让四版互拍；边界 `n = 20` 全 1000（`sum = 20000`）用平移 DP 与背包版互证，并检查非法 target 必须为 0；全 0 数组答案 = `2^10`。
  - Code04：300 组随机与 `2^n` 枚举（`|s - 2·part|` 最小）互拍；`n = 30` 用独立的可达性布尔数组交叉验证。
  - Code05：300 组随机（`m ≤ 9`）与「枚举子集、附件必须带主件」暴力互拍（`run` 和 `compute1` 都比）；边界 `m = 60、n = 33000` 上二维与压缩版互证。
  - Code06：400 组小数据三方互拍（暴力 `2^n` / 01 背包计数版 / 堆版），`n = 100` 时背包版与堆版互证，`n = k = 100000` 只查不变量（首项为 0、单调、不超总和）。
  - Code07：300 组（`n ≤ 8`、含负数）与「枚举全部子序列和降序排序」互拍；`n = 100000` 检查 `k = 1..10` 单调不增且第 1 大 = 正数之和；另测全 0（第 32 大 = 0）、全负（第 1 大 = 0、第 8 大 = -6）。

</details>
