# 063【必备】双向广搜

> 视频：[算法讲解063（B站 · 左程云）](https://www.bilibili.com/video/BV11w411y79P)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 建图、拓扑、最小生成树、BFS/最短路，机试和蓝桥都考

**本集解决什么**：「双向广搜」这个名字其实管着两件事。第一件是**搜索图上的双向**：从起点和终点同时扩展，每次只扩数量少的那一侧，把 `O(b^d)` 压成 `O(b^(d/2))`——Code01 单词接龙。第二件（本集重点）是**枚举上的折半**：全量样本递归展开不了，一半就可以，于是左右各展开一份，再设计两半结果的整合逻辑——Code02/03/04 三题都是 `2^40` 量级变成 `2 × 2^20`，即 meet in the middle。PPT 第 1 页把这两条并列写出来，且注明「半量可以展开」这个前提才是这套技巧能用的判据。

**先学什么**：PPT 第 1 页原话是「前置知识: 讲解038-经典递归过程解析；讲解043-根据数据量猜解法；讲解062-宽度优先遍历及其扩展；讲解059~讲解065都是【必备】课程有关图的内容，建议从头开始学习」。对应本仓库 [038 常见经典递归过程解析](../notes/class038.html)、[043 根据数据量猜解法的技巧-天字第一号重要技巧](../notes/class043.html)、[062 宽度优先遍历及其扩展](../notes/class062.html)。**043 是这一集的开关**：看到 `n ≤ 40` 就该反射出折半，看到 `n ≤ 20` 才是纯暴力。

## 题目目录

- [单词接龙：双向 BFS（LC 127）](#p1)
- [牛牛的背包问题 / 世界冰球锦标赛：折半枚举计数](#p2)
- [最接近目标值的子序列和（LC 1755）](#p3)
- [分成两个数组并最小化和的差（LC 2035，课下题）](#p4)

**文件**：本集 4 组 Code、4 个实现文件——[Code01_WordLadder.cpp](../cpp/class063/Code01_WordLadder.cpp)、[Code02_SnacksWaysBuyTickets.cpp](../cpp/class063/Code02_SnacksWaysBuyTickets.cpp)、[Code03_ClosestSubsequenceSum.cpp](../cpp/class063/Code03_ClosestSubsequenceSum.cpp)、[Code04_PartitionMinimizeDifference.cpp](../cpp/class063/Code04_PartitionMinimizeDifference.cpp)；对拍在 [tests.cpp](../cpp/class063/tests.cpp)。

---

## 一、Code01：单词接龙（双向 BFS，LC 127）

**题目**：`beginWord → endWord`，每次只改一个字母且中间词必须在 `wordList` 里；返回最短转换序列的**单词数目**，不存在返回 `0`。原题链接 [LC 127](https://leetcode.cn/problems/word-ladder/)。

**关键观察**：单词图的点数是字典大小、边是「差一个字母」，单向 BFS 的搜索树会按分支因子疯狂长。双向 BFS 从两端同时扩，两边各走 `d/2` 步就在中间相遇——这是**相遇**关系，不是简单的一侧减半。而每次只扩**数量少**的那一侧，能让每层的扩展代价被小的一侧压住。

**状态与不变量**：

- `dict` 是「还没被任何一侧访问过的词」；一旦入 `nextLevel` 就从 `dict` 里删掉，保证每个词只被访问一次。
- `smallLevel` / `bigLevel` 是两侧的**当前层**；不变量：`smallLevel.size() <= bigLevel.size()`。
- `len` 是「两端各算在内」的累计词数，从 `2` 起（`begin` + `end`），扩张一层 `len++`。

**关键一步**：命中判定必须**先查 bigLevel，再查 dict**：

```cpp
word[j] = change;
if (bigLevel.count(word)) return len;      // 和对面这一层撞上了，接上了
if (dict.count(word)) { dict.erase(word); nextLevel.insert(word); }
```

**边界与易错**：

- **顺序不能换**。先 `dict.erase` 再查 `bigLevel`，那个「两侧都可达」的交点词就被吃进 `nextLevel` 了，`bigLevel.count` 永远查不到——答案直接变 0。
- `change != old` 要跳过自己；否则会把原词塞进 dict 查询，虽然被 `dict.count` 挡住，但等于白跑。
- `word[j] = old` 必须在 `for change` 循环**外**回退，写在里面会让后续换位从被改过的字符出发。
- 换侧逻辑别抄错：
  ```cpp
  if (nextLevel.size() <= bigLevel.size()) { smallLevel = nextLevel; /* bigLevel 不动 */ }
  else { /* smallLevel ↔ bigLevel，再把 nextLevel 指回旧 smallLevel */ }
  nextLevel.clear();
  ```
  只有「新一层比对面还小」时才只换小侧；否则小侧要整体让位。
- 返回的是**单词数**（`hit → hot → dot → dog → cog` 是 5），不是边数；无解返回 0。
- `endWord` 不在字典里直接返回 0。

**自测**：`hit / cog / ["hot","dot","dog","lot","log","cog"]` 应输出 `5`；去掉 `cog` 的字典应输出 `0`。（本次均已运行。）

**复杂度**：时间 `O(26 · L · (b^(d/2)))` 量级（分支被小侧压住），空间 `O(b^(d/2))`。

---

## 二、Code02：牛牛的背包问题 / 世界冰球锦标赛（折半枚举计数）

**题目**：`n` 袋零食体积 `v[i]`、背包容量 `w`，求总体积不超过 `w` 的放法数（空集也算）。
- 牛客版：[牛牛的背包问题](https://www.nowcoder.com/practice/d94bb2fa461d42bcb4c0f2b94f5d4281)，`1 ≤ n ≤ 30`，`w ≤ 2×10^9`，`v[i] ≤ 10^9`。
- 洛谷版：[P4799 世界冰球锦标赛](https://www.luogu.com.cn/problem/P4799)，`n ≤ 40`，`m ≤ 10^9`，票价 `≤ 10^9`。

**关键观察**：`2^40` 展开不了，`2^20 ≈ 10^6` 可以——这就是「全量不行、半量行」。把数组切成前后两半，各自枚举出所有「不超过 `w` 的子集和」，得到两个**升序**数组 `lsum / rsum`，再数有多少对 `(i, j)` 满足 `lsum[i] + rsum[j] <= w`。

**状态与不变量**：递归 `f(i, e, s, w, ans, j)`——`[i, e)` 范围内决策、当前和 `s`、写到 `ans` 的第 `j` 位，返回填到哪。两条剪枝/终止：`s > w` 直接返回（后面只会更大），`i == e` 才写一个解。

**关键一步**：整合用**一增一减的双指针**，不做二分：

```cpp
for (int i = lsize - 1, j = 0; i >= 0; i--) {        // lsum 从大到小
    while (j < rsize && lsum[i] + rsum[j] <= w) j++;  // 阈值随 lsum[i] 变小而放宽
    ans += j;
}
```

`i` 减小 → `lsum[i]` 变小 → 还能配得上的 `rsum` 只会更多，所以 `j` 单调不减，总代价 `O(lsize + rsize)`。

**边界与易错**：

- `s`、`w`、`lsum/rsum` 必须是 `long long`：`20 × 10^9 = 2×10^10` 已经溢出 `int`。
- `MAXM = 1 << 20` 是按**洛谷版 `n ≤ 40`**（半量 `2^20`）定的；牛客版 `n ≤ 30` 只需 `2^15`。数组刚好卡满，别改成 `1 << 19`。
- 剪枝条件 `s > w` 要在**进入递归时**判，不能只在写答案时判，否则会多展开一整棵子树。
- 两半的切点 `n >> 1`，`f(0, n>>1)` 与 `f(n>>1, n)` 必须首尾相接，漏一个下标会少算一半方案。
- 双指针方向：`i` 从大往小、`j` 只增。若反过来（`i` 小到大、`j` 从头开始），`j` 需要回退，复杂度退化成平方。
- 多组数据读到 EOF（原 Java `while (in.nextToken() != TT_EOF)`），C++ 用 `while (cin >> n)`。

**自测**：P4799 样例 `n=5, m=1000, 价格 100 1500 500 500 1000` 应输出 `8`；`n=2, w=10, [5,6]` 应输出 `3`（`{}`、`{5}`、`{6}`，`{5,6}=11` 超了）。（本次均已运行。）

**复杂度**：时间 `O(2^(n/2) · n)`（排序主导），空间 `O(2^(n/2))`。

---

## 三、Code03：最接近目标值的子序列和（折半 + 双指针）

**题目**：`nums`（`1 ≤ n ≤ 40`，`|nums[i]| ≤ 10^7`）选子序列（可含负数），求 `|sum - goal|` 的最小值，`|goal| ≤ 10^9`。原题链接 [LC 1755](https://leetcode.cn/problems/closest-subsequence-sum/)。

**关键观察**：又是 `n ≤ 40`，又是折半。但这次不是计数，而是**找最接近**——把两半各自的所有子集和排好序，枚举左半的和 `x`，在右半里找最接近 `goal - x` 的那个值。右半有序，所以用「随 `x` 增大而单向下移」的双指针，避免每个 `x` 都二分。

**关键一步（含两个剪枝）**：

```cpp
// 剪枝：全取正数已是最大值、全取负数已是最小值，超出 goal 直接就是答案
if (max < goal) return (int)llabs(max - goal);
if (min > goal) return (int)llabs(min - goal);

// 整合：i 递增，j 只减
for (int i = 0, j = rsize - 1; i < lsize; i++) {
    while (j > 0 && llabs((long long)goal - lsum[i] - rsum[j - 1])
                  <= llabs((long long)goal - lsum[i] - rsum[j])) j--;
    ans = min(ans, (int)llabs((long long)goal - lsum[i] - rsum[j]));
}
```

`collect` 里把**相同数字合并**：`nums` 排序后，一段连续的相同值只需枚举「选 0 个、1 个、…、k 个」，相同的数字选几个和都是同一个值，压缩掉的分支不影响结果集。

**边界与易错**：

- `ans` 初值取 `|goal|`（空集），不是 `INT_MAX`——空集永远可行，直接给个已知可行值更省事，也避免后面写 `min` 时初值不合法。
- 剪枝里的 `max` 是**正数之和**、`min` 是**负数之和**：`max < goal` 说明再加负数只会离 goal 更远，直接返回。判反方向就漏了解。
- `collect` 必须按 `n >> 1` 切成 `[0, n/2)` 与 `[n/2, n)`，两段的和都是 `2^20` 级，`MAXN = 1 << 20` 刚好够。
- `llabs` 而不是 `abs`：`goal - lsum[i] - rsum[j]` 最大可到 `10^9 + 2×10^8`，`int` 勉强放得下但中间运算容易踩线，统一转 `long long` 最稳。
- C++ 版按值传 `vector<int> nums`：原 Java 会原地 `Arrays.sort(nums)` 改掉调用方数组，C++ 按值传参没这个副作用，逻辑一样。
- 双指针方向必须与排序方向配套：`lsum[i]` 递增 → `goal - lsum[i]` 递减 → `j` 只能从大到小。

**自测**：`[5,-7,3,5], goal=6` 应输出 `0`；`[7,-9,15,-2], goal=-5` 应输出 `1`；`[1,2,3], goal=-7` 应输出 `7`。（本次均已运行。）

**复杂度**：时间 `O(2^(n/2) · n)`，空间 `O(2^(n/2))`。

---

## 四、Code04：分成两个数组并最小化和的差（LC 2035，课下题）

**题目**：`m` 个整数（`2 ≤ m ≤ 30`，`m` 为偶数），分成两个各 `m/2` 个元素的数组，求两数组和的差的最小值。原题链接 [LC 2035](https://leetcode.cn/problems/partition-array-into-two-arrays-to-minimize-sum-difference/)。

**关键观察**：课上没讲，作者注释写得很直白——「其实就是题目3加上了选取数字个数的限制」。总和固定为 `sum`，选出的那一组和为 `x`，差就是 `|sum - 2x|`，所以要找最接近 `sum/2` 的 `x`，**且这一组必须恰好 `m/2` 个数**。

**为什么要在 Code03 的基础上加一层分桶**：Code03 只按「和」整合；这里每个和还带着「选了几个数」的标签。于是把两半的枚举结果按**个数**分桶：`lsum[k][...]` 存「前半选 `k` 个」的所有和，`rsum[c][...]` 同理。配对时只要 `k + c = m/2`，即 `c = n - k`（`n = m/2`）。

**关键一步**：

```cpp
for (int k = 0; k <= n; k++) {
    int need = n - k;                                  // 后半必须选 need 个
    for (int i = 0, j = rsiz[need] - 1; i < lsiz[k]; i++) {
        while (j > 0 && llabs((long long)sum - 2LL * (lsum[k][i] + rsum[need][j-1]))
                      <= llabs((long long)sum - 2LL * (lsum[k][i] + rsum[need][j]))) j--;
        ans = min(ans, llabs((long long)sum - 2LL * (lsum[k][i] + rsum[need][j])));
    }
}
```

**边界与易错**：

- 配对是 `rsum[n - k]`，不是 `rsum[k]`。写成 `k` 等于要求两边选一样多——恰好在这里也成立（各半长相同）但语义错了，若两半长度不等立刻错。
- `collect` 比 Code03 多一个参数 `c`（已选个数），写答案时落到 `sum[c][siz[c]++]`。
- 每个 `k` 的桶都要单独排序；`lsiz/rsiz` 每次调用前 `fill(0)`。
- `ans` 用 `long long` + `LLONG_MAX`，`2LL * (...)` 强制提升，`sum ≤ 3×10^8` 时 `2*sum` 仍安全，但别用 `int` 乘。
- `MAXS = 1 << 15` 对应半长 15、`C(15,7) = 6435`；`MAXK = 16` 是半长上限 +1。
- `m` 为奇数不在题面范围内，`m >> 1` 会丢掉中间那个数。

**自测**：`[3,9,7,3]` 应输出 `2`；`[-36,36]` 应输出 `72`；`[2,-1,0,4,-2,-9]` 应输出 `0`。（本次均已运行。）

**复杂度**：时间 `O(2^(m/2) · m)`，空间 `O(2^(m/2))`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `Math.abs(long)` | → `llabs`（`<cmath>` 里的 `abs` 重载也能用，但混合 `int/long long` 时容易悄悄截断，统一写 `llabs`） |
| `Arrays.sort(a, 0, len)` | → `std::sort(a, a + len)`，**终点是 `a+len` 不是 `a+len-1`** |
| `int[] lsum` 作参数 / `int[][] sum` | → `long long* ans` 与 `int sum[][MAXS]`；二维数组按行传参要写全列宽，否则编译器推不出步长 |
| `long` 与 `int` | Java `long` 组数据在 C++ 里要显式 `long long`（Code02 的 `s/w/arr/lsum/rsum`），少一个就是溢出 |
| `StreamTokenizer` 读 EOF | → `ios::sync_with_stdio(false)` + `while (cin >> n)` |
| `Arrays.sort(nums)` 原地改 | → C++ 按值传 `vector<int>`，不污染调用方；但 `tests.cpp` 里如果按引用传就要自己备份 |
| `HashSet<String>` | → `unordered_set<string>`；`contains` → `count`，`removeAll` → 逐个 `erase` |
| 交换两侧集合 | Java 直接换引用；C++ 里 `smallLevel = bigLevel` 是**深拷贝**，想省拷贝得用 `swap`，注意换完 `nextLevel` 指向谁（本实现用临时 `tmp` 三次赋值，语义与 Java 完全一致） |
| 内嵌 `class Solution` | Code04 原 Java 是 `Code04_PartitionMinimizeDifference` 里再嵌 `Solution`，C++ 平铺成一个同名 `struct`，提交时改名 `Solution` |
| `main` | 四个文件都带本地手测 `main`（Code01/03/04 是 LeetCode 模式原本没有的），用 `#ifndef NO_MAIN` 包住，`tests.cpp` 定义 `NO_MAIN` 后同时 include 四个 cpp |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++ -std=c++17 -O2 -Wall`，4 个实现 + `tests.cpp` 全部 0 error、0 warning。
- `tests.cpp` 本次实跑：只打印一行 `all pass`（此文件不做分模块打印）。对拍口径：
  1. Code01 vs **单向 BFS** 独立实现（双向广搜最直观的正确性来源）；
  2. Code02 vs 小 `n` 的 `2^n` 子集枚举；
  3. Code03 vs 两套独立实现——小 `n` 枚举 `2^n`、大 `n` 左右各朴素展开 + **二分**（不带相同数字压缩，路径与正式实现不同）；
  4. Code04 vs 三套独立实现——小 `m` 枚举「选 `m/2` 个」、`m=30` 的 bitset DP（`dp[k][s]`）、折半枚举 + 二分整合。
- 手工实跑（真输出）：
  - LC127 `hit/cog/["hot","dot","dog","lot","log","cog"]` → `5`；字典缺 `cog` → `0`；
  - P4799 样例 `5 1000 / 100 1500 500 500 1000` → `8`；`2 10 / 5 6` → `3`；
  - LC1755 三组样例 → `0`、`1`、`7`；
  - LC2035 `[3,9,7,3]` → `2`；`[-36,36]` → `72`；`[2,-1,0,4,-2,-9]` → `0`。
- 未改 `cpp/`，四题移植无阻塞问题；**不需要改 cpp**。
- 待核实：Code02 两版题面参数（牛客 `n ≤ 30` / 洛谷 `n ≤ 40`）按文件头注释与洛谷题面记录，本次未联网复核洛谷当前的时空限制。

</details>
