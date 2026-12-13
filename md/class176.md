# 176【挺难】普通莫队、带修莫队

> 视频：[算法讲解176（B站 · 左程云）](https://www.bilibili.com/video/BV1XxYQzAEJ8)

> **适用范围**：C · 省选 / NOI — 离线区间查询的莫队家族，纯 ACM 竞赛技巧

**本集解决什么**：有一批**可以离线**的区间查询，答案只跟 `[l, r]` 里的元素有关，并且**窗口左右端点各挪一步、答案能 O(1) 更新**。朴素做法每条查询重扫 O(n)，`m` 条就 O(nm)。莫队把查询按「l 所在块」排序，让窗口在相邻查询之间只小幅度滑动：块长取 √n 时，右端点在一整块内单调右移（O(n)），共 √n 块，左端点每次移动不超过块长，总代价 O((n+m)√n)。带修莫队再把「改过几次」当成第三维，排序键变成 (l 块, r 块, 时间)，块长改成 n^(2/3)，总代价 O(n^(5/3))。

**先学什么**：PPT 第 1 页**没有标注前置知识**。按内容需要：前缀和 / 前缀异或（Code05）、排序与自定义比较器（全部）、离散化（Code04、Code08）、组合数 `C(c,2)`（Code05 的 k=0 分支）。本节是莫队专题第 1 讲：**176 普通莫队、带修莫队（本节）** → 177 回滚莫队、树上莫队 → 178 莫队二次离线 → 179 莫队综合应用。

## 题目目录

- [SP3267 区间不同数个数（普通莫队模版）](#p1)
- [P2709 小B的询问（维护出现次数平方和）](#p2)
- [P1494 小Z的袜子（维护同值对数 + 约分）](#p3)
- [P3709 大爷的字符串题（维护众数次数）](#p4)
- [P4462 异或序列（前缀异或 + 计数配对）](#p5)
- [P1903 带修莫队入门（区间不同数 + 单点改）](#p6)
- [SP30906 ADAUNIQ（带修：出现次数恰为 1 的种类数）](#p7)
- [CF940F 机器学习（带修：出现次数集合的 mex）](#p8)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_MoAlgorithm1.cpp](../cpp/class176/Code01_MoAlgorithm1.cpp) / [Code01_MoAlgorithm2.cpp](../cpp/class176/Code01_MoAlgorithm2.cpp) | [SP3267](https://www.luogu.com.cn/problem/SP3267) / [DQUERY](https://www.spoj.com/problems/DQUERY/) | ACM；fread 快读 / 奇偶排序 + cin |
| [Code02_QueryFromB1.cpp](../cpp/class176/Code02_QueryFromB1.cpp) / [Code02_QueryFromB2.cpp](../cpp/class176/Code02_QueryFromB2.cpp) | [P2709](https://www.luogu.com.cn/problem/P2709) | ACM；fread 快读 / cin |
| [Code03_SockFromZ1.cpp](../cpp/class176/Code03_SockFromZ1.cpp) / [Code03_SockFromZ2.cpp](../cpp/class176/Code03_SockFromZ2.cpp) | [P1494](https://www.luogu.com.cn/problem/P1494) | ACM；fread 快读 / cin（Java 卡常，C++ 才过） |
| [Code04_BloodyString1.cpp](../cpp/class176/Code04_BloodyString1.cpp) / [Code04_BloodyString2.cpp](../cpp/class176/Code04_BloodyString2.cpp) | [P3709](https://www.luogu.com.cn/problem/P3709) | ACM；fread 快读 / cin |
| [Code05_XorSequence1.cpp](../cpp/class176/Code05_XorSequence1.cpp) / [Code05_XorSequence2.cpp](../cpp/class176/Code05_XorSequence2.cpp) | [P4462](https://www.luogu.com.cn/problem/P4462) | ACM；fread 快读 / cin |
| [Code06_MoWithModify1.cpp](../cpp/class176/Code06_MoWithModify1.cpp) / [Code06_MoWithModify2.cpp](../cpp/class176/Code06_MoWithModify2.cpp) | [P1903](https://www.luogu.com.cn/problem/P1903) | ACM；fread 快读（带 nextChar）/ cin |
| [Code07_UniqueNumbers1.cpp](../cpp/class176/Code07_UniqueNumbers1.cpp) / [Code07_UniqueNumbers2.cpp](../cpp/class176/Code07_UniqueNumbers2.cpp) | [SP30906](https://www.spoj.com/problems/ADAUNIQ/) | ACM；fread 快读 / cin（Java 卡常） |
| [Code08_MachineLearning1.cpp](../cpp/class176/Code08_MachineLearning1.cpp) / [Code08_MachineLearning2.cpp](../cpp/class176/Code08_MachineLearning2.cpp) | [CF940F](https://www.luogu.com.cn/problem/CF940F) | ACM；fread 快读 / cin |
| [tests.cpp](../cpp/class176/tests.cpp) | — | `#define NO_MAIN` 后 include 全部，8 题 × 两版 × 100 组对拍 |

---

## 一、Code01：SP3267 区间不同数个数

**题目**：`n ≤ 3×10⁴`，`arr[i] ≤ 10⁶`，`q ≤ 2×10⁵`。每次问 `[l, r]` 里有几种不同的数。

**关键观察**：窗口 `[winl, winr]` 上维护 `cnt[值]` 和 `kind = 不同值的个数`。加一个数时，只有它从 0 次变成 1 次才让 `kind++`；删一个数时，只有它从 1 次变成 0 次才让 `kind--`。所以端点每挪一步都是 O(1)，瓶颈全在「挪多少步」。

**关键一步**：排序。块长 `blen = √n`，`bi[i] = (i-1)/blen + 1`，先按 `bi[l]` 升序，同一块内按 `r` 升序。于是同一块里右指针只往右走，一整块最多走 n 步，√n 块合计 `O(n√n)`；左指针在块内每次至多跳一个块长，m 次合计 `O(m√n)`。总复杂度 `O((n+m)√n)`，比 `O(nm)` 低一个量级。

写第二个比较器（奇偶排序）：偶数块 r 升序、奇数块 r 降序，换块时右指针不用从 n 弹回 1，常数再砍一半。仓库里 `Code01_MoAlgorithm2` 用的就是这版，`QueryCmp1` 保留作对照。

**边界与易错**：

1. 答案要按原输入顺序输出：算的时候 `ans[query[i].id] = kind`，最后 `1..q` 顺序打印，别按排序后的顺序打。
2. `cnt` 开到 `10⁶+1`——多组数据 / 自测循环里必须清掉用过的值域，只清 `0..maxv` 就够。
3. `query` 从下标 1 开始，`std::sort(query + 1, query + q + 1, cmp)`；`winl = 1, winr = 0` 表示空窗口。
4. `arr[i]` 到 `10⁶`，别拿 `n` 当值域。

**自测**（已运行）：`n=5, arr=1 2 1 3 2`，查询 `(1,5) (2,3) (1,1)` → `3 / 2 / 1`。

**复杂度**：`O((n+q)√n + q)`，空间 `O(n + 值域)`。

---

## 二、Code02：P2709 小B的询问

**题目**：`n, m, k ≤ 5×10⁴`，`arr[i] ∈ [1, k]`。每次查询输出 `Σ_{v=1..k} c_v²`，`c_v` 是 v 在区间里的出现次数。

**关键观察**：要维护的是 `sum = Σ c_v²`，它同样能 O(1) 增量更新。加入 x（原次数 c）：`(c+1)² - c² = 2c+1`；删掉 x：`c² - (c-1)² = 2c-1`。实现里写成「先减掉旧的 `c²`，把 `cnt[x]` 加减 1，再加回新的 `c²`」，两种写法等价，但这种写法不用记 `2c±1`，也不容易抄错。

**关键一步**：还是那套排序 + 双指针滑动，`sum` 跟着窗口走。块长 √n，排序键 `(bi[l], r)`。

**边界与易错**：

1. `k` 是值域上界，`cnt` 只开 `k+1`；清数组清 `0..k`。
2. 答案按 `query[i].id` 回填。
3. **`sum` 用 `int`**（原 Java 两版都是 int）。`n = 5×10⁴` 时 `Σ c²` 的理论极值是 `(5×10⁴)² = 2.5×10⁹`，已经超 `int`；洛谷数据没卡到这个上界，所以原实现能过。自己写建议直接 `long long`——这一点在实测记录里标成待核实。

**自测**（已运行）：`n=6, m=4, k=3, arr=1 3 2 2 1 3`，查询 `(1,6)(2,4)(3,5)(1,3)` → `12 / 5 / 5 / 3`。

**复杂度**：`O((n+m)√n)`。

---

## 三、Code03：P1494 小Z的袜子

**题目**：`n, m, arr[i] ≤ 5×10⁴`。区间里随机选两个**不同位置**的数，问数值相同的概率，输出最简分数。

**关键观察**：设区间长度 `len`，颜色 c 出现 `c_v` 次。同色**有序**对数是 `Σ c_v(c_v-1)`，全部有序对数是 `len(len-1)`。而 `Σ c_v²` 正好是 `Σ c_v(c_v-1) + len`，所以

```
ans1 = sum - len            // 分子，sum = Σ c_v²
ans2 = len * (len - 1)      // 分母
```

`sum` 的维护和 Code02 一模一样，只是这里必须用 `long long`（`len²` 到 `2.5×10⁹`）。

**关键一步**：每次查询算完立刻 `gcd(ans1, ans2)` 约分。`len == 1` 时没有「两个不同位置」可选，直接输出 `0/1`——这是唯一会让分母为 0 的情况。

**边界与易错**：

1. 分母是 `len(len-1)`，不是 `len(len-1)/2`：分子按有序对算，分母也得按有序对算，两边同时乘 2 才等价。
2. `sum` 在 `del` 里会先减后加，中间瞬间可能为负，用 `long long` 无所谓，别用无符号。
3. Java 版卡常（原注释明说「本题卡常，无法通过所有测试用例」），C++ 版逻辑完全一样才过；这不是算法错。
4. `gcd(0, x) = x`，`ans1 = 0` 时约分后是 `0/1`。

**自测**（已运行）：`n=4, arr=1 2 1 2`，查询 `(1,4)(1,2)(2,3)` → `1/3 / 0/1 / 0/1`。

**复杂度**：`O((n+m)√n + m log n)`（gcd）。

---

## 四、Code04：P3709 大爷的字符串题

**题目**：`n, m ≤ 2×10⁵`，`arr[i] ≤ 10⁹`。每次查询输出「区间众数出现了几次」的**相反数**。

**关键观察**：维护三样东西：`cnt1[值]` = 该值出现次数；`cnt2[次数]` = 有多少种值恰好出现这么多次；`maxCnt` = 当前众数次数。加入一个数 x 时 `maxCnt = max(maxCnt, cnt1[x])` 天经地义。**删除时不能无脑 `maxCnt--`**：只有「被删的这个值正好是唯一一个达到 maxCnt 的值」时众数次数才真的掉下来，判据是

```
cnt1[num] == maxCnt && cnt2[cnt1[num]] == 1
```

**关键一步**：值域 1e9 装不进数组，先离散化：排序去重得到 `sorted[]`，再用 `kth(len, num)`（左闭右闭二分最后一个 `≤ num` 的位置）把 `arr` 换成 rank。之后一切按 1..len 操作。

**边界与易错**：

1. 输出是 `-ans`（题面要求「相反数」），原两版都在打印时取负。
2. `cnt2` 的下标是「出现次数」，上限是 n，开 `MAXN` 就够；`cnt1` 的下标是离散化后的 rank，也是 `MAXN`。
3. `del` 里先判断再改 `cnt2/cnt1`，顺序反了会把「唯一」判错。
4. 离散化后 `arr` 被原地覆盖，别再多测复用旧数据。

**自测**（已运行）：`n=5, arr=1 1 2 2 3`，查询 `(1,5)(3,5)(5,5)` → `-2 / -2 / -1`。

**复杂度**：离散化 `O(n log n)`，莫队 `O((n+m)√n)`。

---

## 五、Code05：P4462 异或序列

**题目**：`n, m ≤ 10⁵`，`0 ≤ arr[i], k ≤ 10⁵`。每次问 `[l, r]` 里有多少个子数组异或和等于 k。

**关键观察**：子数组异或和用前缀异或表达：`xor(i..j) = pre[j] ^ pre[i-1]`。所以 `xor(i..j) = k` 等价于 `pre[j] ^ pre[i-1] = k`，也就是 `pre[j] = pre[i-1] ^ k`。问题变成：**在窗口（前缀下标 `l-1..r`）里统计异或为 k 的无序对**。

于是窗口维护 `cnt[前缀异或值]` 和总对数 `num`。加入 x：新增 `cnt[x^k]` 对；删除 x：先扣掉 `cnt[x^k]`（此时 x 自己还在里面），再 `cnt[x]--`。

**关键一步**：`k = 0` 必须特判。此时 `x^k == x`，套上面的公式会把「x 和它自己」算成一对。正确写法是组合数 `C(cnt[x], 2) = cnt[x]*(cnt[x]-1)/2`，且增减都换成这个式子。

**边界与易错**：

1. 查询窗口左端点是 `l-1`，可能等于 0；`pre[0] = 0` 要参与计数，所以 `winl` 初始为 1、任务 `jobl = l-1`。
2. `pre` 用 `int`（异或不会溢出），但 `cnt` 和 `num/ans` 用 `long long`：对数最多 `C(10⁵,2) ≈ 5×10⁹`。
3. `MAXS = 1<<20`：`arr[i] ≤ 10⁵ < 2¹⁷`，前缀异或和也 `< 2¹⁷`，取 1<<20 是留足余量；`x^k` 同样落在这个范围，不会越界。
4. 自测循环里 `cnt` 必须清干净（几百 KB 到 8 MB），`num` 归零。

**自测**（已运行）：`n=5, arr=1 2 3 4 5, k=3`，查询 `(1,5)(2,4)(1,1)` → `2 / 1 / 0`（`[1,5]` 里命中 `[1,2]` 和 `[3,3]`）。

**复杂度**：`O((n+m)√n)`，空间 `O(n + 2¹⁷)`。

---

## 六、Code06：P1903 带修莫队入门

**题目**：`n, m` 至 `1.3×10⁵` 量级（洛谷加强版），颜色 `≤ 10⁶`。操作 `Q l r` 问区间不同数个数，操作 `R pos val` 单点改。

**关键观察**：修改会把「历史版本」带进来，但查询仍然可以离线。把每次修改按发生顺序编号，查询建立时记下「此时已经发生过 t 次修改」。窗口从三维空间里的点 `(l, r, t)` 出发，把 `t` 也当成一个可以前后挪的指针：挪一格就是把一次修改「生效」或「撤销」。

**关键一步**：`moveTime(jobl, jobr, tim)` 里用**交换**实现前进和回退共用一套代码——`arr[pos]` 和 `update[tim].val` 互换。前进时把修改值换进数组，回退时换回来，不用分两个函数。只有当 `pos` 落在当前窗口 `[jobl, jobr]` 里，才需要 `del(arr[pos]) + add(val)` 更新 `cnt/kind`。

排序：键是 `(bi[l], bi[r], t)`，块长 `blen = n^(2/3)`（原版 `(int) pow(n, 2.0/3)`），此时总代价 `O(n^(5/3))`。

**边界与易错**：

1. 查询的 `t` 是「建这条查询时已经发生的修改条数」`cntu`，不是最终修改数；`compute` 里从 0 开始推进 `wint`。
2. 先挪 l、r，再挪时间——或者反过来也行，但**必须挪完 l/r 再挪 t**，因为 `moveTime` 要用当前窗口判断 `pos` 在不在里面。
3. `cnt` 大小按颜色上限 1e6 开；多测要清 `cnt/kind/arr`。
4. `kind` 只统计「出现至少一次的种类数」，和 Code01 完全一致。
5. 操作符用字符读入：Java 的 `nextChar` 在 C++ 里对应 `FastReader::nextChar`。

**自测**（已运行）：`n=5, arr=1 2 3 4 5`，操作 `Q 1 5 / R 2 1 / Q 1 5 / Q 2 3 / R 5 3 / Q 1 5` → `5 / 4 / 2 / 3`。

**复杂度**：`O(n^(5/3))`（n、m 同阶），空间 `O(n + 值域)`。

---

## 七、Code07：SP30906 ADAUNIQ

**题目**：`n, m, arr[i], val ≤ 2×10⁵`。操作 `1 pos val` 单点改，操作 `2 l r` 问区间里**出现次数正好为 1 次**的数有几种。**输入下标是 0-based**。

**关键观察**：和 Code06 是同一副带修莫队的骨架，只把「维护量」从 `kind` 换成 `curCnt`（恰好一次的种类数）。加一个数 x：`cnt[x]` 从 0→1 时 `curCnt++`（新冒出一个只出现一次的数），从 1→2 时 `curCnt--`（它不再「只出现一次」）。删一个数镜像：1→0 减一，2→1 加一。

**关键一步**：`add` / `del` 里的判断顺序——先看 `cnt[x]` 的旧值再自增，先自减再判新值。顺序写反，0↔1 和 1↔2 两个分支就会互相污染。

**边界与易错**：

1. 输入 `l r pos` 全是 0-based，建 `query/update` 时统一 `+1` 转成内部 1-based；输出仍按输入顺序。
2. 块长 `n^(2/3)`，排序键 `(bi[l], bi[r], t)`，和 Code06 一致。
3. `curCnt` 初值 0；`moveTime` 里同样用交换。
4. Java 版卡常，C++ 版才能过。

**自测**（已运行）：`n=5, arr=1 2 2 3 1`，操作 `2 0 4 / 1 3 1 / 2 0 4 / 2 2 2` → `1 / 0 / 1`。

**复杂度**：`O(n^(5/3))`。

---

## 八、Code08：CF940F 机器学习

**题目**：`n, m ≤ 10⁵`，`arr[i], val ≤ 10⁹`。操作 `1 l r`（1-based）：看区间内每种数的出现次数，把这些次数当集合，输出**集合里没出现过的最小正数**（mex）；操作 `2 pos val` 单点改。

**关键观察**：需要两套计数：`cnt1[值]` = 出现次数，`cnt2[次数]` = 有多少种值恰好出现这个次数。答案就是最小的 `ret` 使 `cnt2[ret] == 0`：

```
int ret = 1;
while (ret <= n && cnt2[ret] > 0) ret++;
ans[id] = ret;
```

这个 while 看着是 O(n)，但块内 `cnt2` 只会因为 O(1) 个数的增减而变化，均摊下来是 O(√n)——原作者在注释里就是这么写的。

**关键一步**：离散化**必须把修改操作的 val 也收进去**。只对初始 `arr` 做离散化，`update` 里的 `val` 就没有 rank，改完数组直接越界或算错。做法：`sorted` 先放 `arr[1..n]`，再放所有 `update[i].val`，排序去重后用 `kth` 把 `arr` 和 `update[].val` 都换成 rank。

**边界与易错**：

1. 离散化后值域是 `n + 修改条数`，所以 `cnt1` 要开 `2×MAXN`，不是 `MAXN`。
2. `cnt2` 的下标是出现次数，上限 n，开 `MAXN`。
3. 答案可能到 `n+1`（所有次数 1..n 都出现过），`ans` 用 `int` 够。
4. `update` 的 `pos` 是 1-based，不用 +1；和 Code07 相反，别抄串。
5. 排序、块长、`moveTime` 与 Code06 完全相同。

**自测**（已运行）：`n=5, arr=1 2 2 3 3`，操作 `1 1 5 / 1 1 3 / 2 1 2 / 1 1 5` → `3 / 3 / 1`。

**复杂度**：带修莫队 `O(n^(5/3))`，每次查询扫 mex 均摊 `O(√n)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类内静态字段 | Java 的 `public static int[] cnt` 改成 `struct` 里的 `inline static int cnt[MAXN]`，每个 `struct` 是独立作用域，所以 16 个文件能一起 include 进 `tests.cpp` |
| 比较器 | `Comparator<int[]>` / 内部类 → `static bool QueryCmp(const Query&, const Query&)` + `std::sort`；`query` 仍从下标 1 开始 |
| 快读 | `BufferedReader + StringTokenizer` 的 `FastReader` → `fread` 手写 `readByte/nextInt`，Code06 另加 `nextChar`；`*2` 版本保留 `cin/cout` + `sync_with_stdio(false)` |
| 数学函数 | `Math.sqrt` / `Math.pow` → `std::sqrt` / `std::pow`，**必须 `#include <cmath>`**；`Code01_MoAlgorithm1.cpp` 第一版漏了，编译报 `'sqrt' is not a member of 'std'`，加上即修复 |
| 数组默认值 | 静态数组零初始化，但**多次调用要手动清**：`cnt` 清到值域上界、`kind/num/maxCnt/curCnt/cntq/cntu` 归零 |
| 整数类型 | Code03/Code05 的 `sum/cnt/ans` 是 `long long`，输出用 `%lld`；Code02 的 `sum` 保持 `int`（原版如此，理论会溢出，见待核实） |
| 下标换算 | Code07 输入 0-based 要 +1；Code08 与 Code06 是 1-based；Code05 窗口左端点是 `l-1` |
| 交换语义 | `moveTime` 里 `arr[pos]` 与 `update[t].val` 互换，Java 用临时变量，C++ 一样，别写成单向赋值 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：16 个实现全部 `g++ -std=c++17 -O2 -Wall`，0 error、0 warning（`Code01_MoAlgorithm1.cpp` 补 `<cmath>` 后重编通过）。`tests.cpp` 同样 0 warning。本集无深递归、无大栈需求，未加 `-Wl,--stack`。
- `tests.cpp` 本次实跑输出 `all pass`，退出码 0。每个模板对 `*1`、`*2` 两版各跑 100 组随机小数据，与暴力对照：
  - Code01：n、m ≤ 30，值域 ≤ 5，暴力数不同值；
  - Code02：n、m ≤ 30，k ≤ 6，暴力算 `Σ c²`；
  - Code03：n、m ≤ 30，暴力算同色有序对数，按 `ans1*den == num*ans2` 交叉相乘比较；
  - Code04：n、m ≤ 30，暴力扫众数次数；
  - Code05：n、m ≤ 30，值 < 16，k 取 0..15（覆盖 k=0 特判），暴力枚举所有子数组；
  - Code06：n ≤ 20，40 条混合操作，暴力按时间重放数组再数不同值；
  - Code07：n ≤ 20，0-based 生成，暴力数恰好出现一次的种类；
  - Code08：n ≤ 20，暴力算出现次数集合的 mex。
- 16 个 main 也各自实跑了一组样例输入（与上面「自测」逐条一致），输出全部符合预期，两条实现路径（fread 快读 / cin）结果相同。
- 待核实：
  1. Code02 的 `sum` 用 `int`：`n = 5×10⁴` 时 `Σ c²` 理论上界 `2.5×10⁹` 超出 int 范围，洛谷数据未卡；仓库按原 Java 保持 int，未改。
  2. P1903 洛谷加强版题面的精确 `n, m` 上限（代码按 `MAXN = 200001` 开，足够覆盖 1.3×10⁵ 量级）。
  3. Code05 的 `MAXS = 1<<20` 沿用原值；按 `arr[i] ≤ 10⁵ < 2¹⁷` 推，前缀异或值域实际只需 `2¹⁷`，这里属于保守开大。

</details>
