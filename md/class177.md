# 177【挺难】莫队专题2-回滚莫队、树上莫队

> 视频：[算法讲解177（B站 · 左程云）](https://www.bilibili.com/video/BV1Kvapz6EdZ)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 回滚莫队（只增 / 只删）、树上莫队、树上带修莫队，A 组国赛偏难部分

**本集解决什么**：普通莫队在「加减都能 O(1) 更新答案」时才成立。但有些题的答案**只能加、不能减**（如最大重要度、最远距离），有些**只能减、不能加**（如 mex、有序双链表上的相邻距离和）。回滚莫队用「把窗口拆成不动的右段 + 临时左段，临时段整段撤销」绕开难删的一侧；树上莫队再把「路径」变成括号序上的一段连续区间，交给莫队。题目 8 把两者叠加成「树上带修莫队」。

**先学什么**：PPT 第 2 页原话：「讲解176 - 普通莫队　本节课所有内容都需要；讲解118 - 树上倍增和LCA、树上dfs递归改迭代　本节课讲解树上莫队需要；讲解161 - 树链剖分中的重链剖分　本节课讲解树上莫队需要；讲解176 - 带修莫队　本节课题目8需要」。对应 [176 普通莫队、带修莫队](../notes/class176.html)、[118 树上倍增和 LCA-上](../notes/class118.html)、[161 树链剖分-重链剖分](../notes/class161.html)。本集是莫队专题第 2 讲：176 普通莫队·带修莫队 → **177 回滚莫队·树上莫队（本节）** → 178 莫队二次离线 → 179 莫队综合应用。

## 题目目录

- [回滚莫队与树上莫队的骨架](#p1)
- [Code01：最大重要度（JOISC2014 C）](#p2)
- [Code02：LeetCode 3636 达到阈值的最小众数](#p3)
- [Code03：P5906 相同数的最远距离](#p4)
- [Code04：SP20644 累加和为 0 的最长子数组](#p5)
- [Code05：P4137 区间 mex（只删回滚）](#p6)
- [Code06：P8078 秃子酋长](#p7)
- [Code07：SP10707 树上路径不同颜色数](#p8)
- [Code08：P4074 糖果公园（树上带修莫队）](#p9)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_MoAddUndo1.cpp](../cpp/class177/Code01_MoAddUndo1.cpp) / [Code01_MoAddUndo2.cpp](../cpp/class177/Code01_MoAddUndo2.cpp) | [AT_joisc2014_c](https://atcoder.jp/contests/joisc2014/tasks/joisc2014_c) | ACM；java 版 / 作者课上 C++ 版 |
| [Code02_ThresholdMajority1.cpp](../cpp/class177/Code02_ThresholdMajority1.cpp) / [Code02_ThresholdMajority2.cpp](../cpp/class177/Code02_ThresholdMajority2.cpp) | [LeetCode 3636](https://leetcode.cn/problems/threshold-majority-queries/) | LeetCode；无 main |
| [Code03_SameNumberMaxDist1.cpp](../cpp/class177/Code03_SameNumberMaxDist1.cpp) / [Code03_SameNumberMaxDist2.cpp](../cpp/class177/Code03_SameNumberMaxDist2.cpp) | [P5906](https://www.luogu.com.cn/problem/P5906) | ACM |
| [Code04_ZeroQuery1.cpp](../cpp/class177/Code04_ZeroQuery1.cpp) / [Code04_ZeroQuery2.cpp](../cpp/class177/Code04_ZeroQuery2.cpp) | [SP20644](https://www.luogu.com.cn/problem/SP20644)（[SPOJ ZQUERY](https://www.spoj.com/problems/ZQUERY/)） | ACM |
| [Code05_MoDelUndo1.cpp](../cpp/class177/Code05_MoDelUndo1.cpp) / [Code05_MoDelUndo2.cpp](../cpp/class177/Code05_MoDelUndo2.cpp) | [P4137](https://www.luogu.com.cn/problem/P4137) | ACM |
| [Code06_BaldChief1.cpp](../cpp/class177/Code06_BaldChief1.cpp) / [Code06_BaldChief2.cpp](../cpp/class177/Code06_BaldChief2.cpp) | [P8078](https://www.luogu.com.cn/problem/P8078) | ACM |
| [Code07_MoOnTree1.cpp](../cpp/class177/Code07_MoOnTree1.cpp) / [Code07_MoOnTree2.cpp](../cpp/class177/Code07_MoOnTree2.cpp) | [SP10707](https://www.luogu.com.cn/problem/SP10707) | ACM |
| [Code08_CandyPark1.cpp](../cpp/class177/Code08_CandyPark1.cpp) / [Code08_CandyPark2.cpp](../cpp/class177/Code08_CandyPark2.cpp) | [P4074](https://www.luogu.com.cn/problem/P4074) | ACM |
| [tests.cpp](../cpp/class177/tests.cpp) | — | `#define NO_MAIN` 后 include 全部 16 个实现，8 题随机对拍 + 题面样例 |

---

## 一、回滚莫队与树上莫队的骨架

**为什么需要回滚**：莫队窗口是靠「增删两端」滑动的。若只有「加」能更新答案、删不好更新，就在同一组里让右端只增、左端临时伸出再整段撤销；若只有「删」好更新，就反过来。撤销期间**只还原计数，不还原答案**——答案在伸出前备份，撤销后直接写回备份。

**只增回滚（PPT 第 3 页）**：

1. 排序：先按 `jobl` 所在块号升序，再按 `jobr` 升序。
2. 每组开始：清空计数与答案。设本组 `jobl` 所在块的右边界 `br`。
3. 组内 `jobr <= br` 的任务：直接暴力扫 `jobl..jobr` 求答案。
4. 组内 `jobr > br` 的任务：窗口初始 `winl = br + 1, winr = br`。
   - `jobr` 组内不降：先把 `winr` 推到 `jobr`（只加），此时备份 `backup`；
   - 再把 `winl` 推到 `jobl`（只加），记录答案；
   - 最后把 `winl` 退回 `br + 1`（只删，不更新答案），`答案 = backup`。
5. 一组完成进入下一组，重复 2。

**只删回滚（PPT 第 8 页）**：

1. 排序：块号升序，`jobr` **降序**。
2. 初始窗口 `winl = 1, winr = n`；每组的 `winl` 只会向右挪，`winr` 恒为 `n`。
3. 进组先把 `winl` 挪到块的左边界 `bl`（只删），备份 `beforeJob`。
4. 组内 `jobr` 不升：先 `winr` 退到 `jobr`（只删），备份 `backup`；再 `winl` 退到 `jobl`（只删）记录答案；然后 `winl` 加回 `bl`（只加，不更新答案），`答案 = backup`。
5. 一组结束，`winr` 加回 `n`（只加），`答案 = beforeJob`。

**树上莫队（PPT 第 11 页）**：生成**括号序** `seg`（不是欧拉序），每个节点 x 在 `seg` 里出现两次，位置 `st[x]`、`ed[x]`。设 `st[u] < st[v]`，`lca = LCA(u,v)`：

- `u` 是 `lca`：路径 = `seg[st[u] .. st[v]]`；
- 否则：路径 = `seg[ed[u] .. st[v]]`，再加回 `lca` 这个点。

序列里某节点**出现一次算生效、出现两次算失效**，莫队滑动时对每个位置做一次 `invert` 即可。路径问题（数颜色、树上带修）就这样变成区间问题。

**复杂度**：只增 / 只删都是右端每组单向移动 O(n)、左端每次 O(√n)，合计 `O((n + m)√n)`；树上莫队 `O((2n + m)√(2n))`。

**边界与易错**：

1. 备份的是**答案**，计数靠「撤销操作」自己还回去；撤销用的 `del` 里绝不能顺手更新答案。
2. `jobr <= br` 的暴力段与主窗口共用同一个计数数组，暴力结束必须清干净（本集用「加多少就减多少」配对还原）。
3. 块长取 `sqrt(n)`；`n = 1` 时 `blen = 1`，别让 `blen = 0` 出现除零。

---

## 二、Code01：最大重要度（JOISC2014 C）

**题目**：长度 n 的数组，m 条查询 `l r`。区间里数字 x 出现 c 次，重要度为 `x * c`，求区间最大重要度。`n, m ≤ 10⁵`，`arr[i] ≤ 10⁹`。

**关键观察**：加入一个数只会让它的重要度变大，删掉一个数却可能让「刚才的最大值」失效（因为别的数次数没变）。这正是「只加好更新、只减难更新」，用只增回滚。

**关键一步**：离散化后值域只有 O(n) 个，`cnt[rank]` 记词频，`curAns = max(curAns, 1LL * cnt[num] * sorted[num])`；回滚时只 `cnt--`：

```
while (winr < jobr) add(arr[++winr]);   // 右段只加
long long backup = curAns;
while (winl > jobl) add(arr[--winl]);   // 左段临时加
ans[id] = curAns;
curAns = backup;                        // 答案回滚
while (winl <= br[block]) del(arr[winl++]); // 只还原计数
```

**边界与易错**：

1. 重要度要 `long long`：`10⁹ × 10⁵ = 10¹⁴`，`int` 必爆。
2. `sorted[]` 存的是离散化前的原值，算重要度要乘它，不是乘 rank。
3. `force` 里 `cnt` 要按「加进来多少、减回去多少」清空，不能只 `memset` 区间（会把主窗口的计数一并抹掉）。

**自测**：

```
6 3
1 2 3 3 2 1
1 6
2 5
3 3
```

应输出 `6 6 3`：`[1..6]` 中 3 出现 2 次 → 6；`[2..5]` 中 3 两次 → 6；`[3,3]` → 3（本次已运行）。

**复杂度**：`O((n + m)√n)` 时间，`O(n)` 空间。

---

## 三、Code02：LeetCode 3636 达到阈值的最小众数

**题目**：`n` 长度数组，查询 `[l, r, k]`：在 `nums[l..r]` 中出现**至少** k 次的元素里，取**出现次数最多**的；次数相同取**数值最小**的；没有返回 `-1`。`n ≤ 10⁴`，`m ≤ 5×10⁴`。

**关键观察**：答案就是「整个区间的众数（并列取小）」，前提是它的次数 `>= k`；否则无解。所以只需维护 `(maxCnt, minMode)` 两个量，加数字时 O(1) 更新，回滚时备份 / 恢复这两个量。

**关键一步**：`add` 只在「次数超过 maxCnt」或「追平 maxCnt 且数值更小」时改：

```
cnt[num]++;
if (cnt[num] > maxCnt || (cnt[num] == maxCnt && num < minMode)) {
    maxCnt = cnt[num];
    minMode = num;
}
```

查询时 `maxCnt >= k ? sorted[minMode] : -1`；`jobr <= br` 的暴力段用 O(len²) 的 `force` 直接统计。

**边界与易错**：

1. **题意不是「≥k 里数值最小的」**。PPT 写「打印其中的最小众数」，容易被读成「满足阈值的数值最小值」；3636 原文是「频率最高、并列取最小」，两者在 `{2:3, 9:5}, k=3` 这类输入上答案不同（应为 9 不是 2）。笔记按 3636 原文核对。
2. `force` 复用 `cnt`，统计完要把这段的 `cnt` 清零，否则污染右段计数。
3. LeetCode 输入 0-based，转 1-based 时 `l+1、r+1`；`k` 原样。
4. 值域 `10⁹`，必须先离散化再用 `cnt[rank]`。

**自测**：题面样例 1 `nums=[1,1,2,2,1,1]`、`queries=[[0,5,4],[0,3,3],[2,3,2]]` → `[1,-1,2]`；样例 2 `nums=[3,2,3,2,3,2,3]`、`queries=[[0,6,4],[1,5,2],[2,4,1],[3,3,1]]` → `[3,2,3,2]`（本次由 tests 内部验证通过）。

**复杂度**：`O((n + m)√n + n²/B)` 量级，按作者实现取块长 `sqrt(n)`；空间 `O(n)`。

---

## 四、Code03：P5906 相同数的最远距离

**题目**：长度 n 的数组，m 条查询 `l r`，求区间内相同数字的最远下标距离（`|i - j|`），没有相同数字输出 `0`。`n, m ≤ 2×10⁵`，`arr[i] ≤ 2×10⁹`。

**关键观察**：距离 = 同一数字「最右出现位置 − 最左出现位置」。窗口右扩时新加入的 idx 一定是该数字当前最右，用 `first[x]`（右扩阶段首次出现位置）就能算增量；左扩时新加入的 idx 一定是当前最左，用 `mostRight[x]` 算增量。两个方向各自有「现成的另一端」，所以左右扩都能 O(1)。

**关键一步**：

```
static void addRight(int idx) { mostRight[num]=idx; if(first[num]==0) first[num]=idx; maxDist=max(maxDist, idx-first[num]); }
static void addLeft (int idx) { if(mostRight[num]==0) mostRight[num]=idx; else maxDist=max(maxDist, mostRight[num]-idx); }
static void delLeft (int idx) { if(mostRight[num]==idx) mostRight[num]=0; }
```

**边界与易错**：

1. `addLeft` 不改 `first`，`delLeft` 只清「退到最左的那个」`mostRight`；顺序错了会把右段的 `mostRight` 抹掉。
2. `force` 直接复用 `first`，结束时必须清零。
3. 回滚只恢复 `maxDist = backup`，`delLeft` 里不许再动答案。
4. **输入格式是 `n`、`n` 个数、`m`、`m` 行查询**（不是第一行 `n m`）；喂错格式会读串（本次实测喂成 `n m` 时输出 `3`，改成正确格式后 `2 2`）。

**自测**：

```
4
2 1 2 1
2
1 4
2 4
```

应输出 `2 2`：`[1..4]` 两个 2 相距 2、两个 1 相距 2；`[2..4]` 的两个 1 相距 2（本次已运行）。

**复杂度**：`O((n + m)√n)`，空间 `O(n)`。

---

## 五、Code04：SP20644 累加和为 0 的最长子数组

**题目**：长度 n 的数组只含 `1` / `-1`，m 条查询 `l r`，求 `arr[l..r]` 内累加和为 0 的最长子数组长度。`n, m ≤ 5×10⁴`。

**关键观察**：前缀和 `p[0]=0, p[i]=p[i-1]+arr[i]`，子数组 `(i, j]` 和为 0 ⇔ `p[i] == p[j]`，长度 `j - i`。于是「和为 0 的最长子数组」= 「前缀和数组里相同数字的最远距离」——和上一题一模一样。

**关键一步**：先求前缀和，再整体**右移一位**变成 1-based 的「前缀数组」，把查询区间从 `[l, r]` 换成 `[l, r+1]`，就能原封不动复用语题目 3 的 `first / mostRight / maxDist`：

```
for (int i = 1; i <= n; i++) arr[i] += arr[i-1];
for (int i = n; i >= 0; i--) arr[i+1] = arr[i];
n++;
for (int i = 1; i <= m; i++) query[i].r++;
```

**边界与易错**：

1. 平移后 `0` 号位是「空前缀」，`arr[1] = 0` 必须保留，否则单元素 `[1,-1]` 这类区间算错。
2. 查询右端统一 `+1` 后再离散化、排序；`n++` 之后的 `sqrt(n)` 才是真实块长。
3. 答案是最长**长度**，不是下标差——平移已经让两者相等，别再 `+1`。

**自测**：

```
4 2
1 -1 1 -1
1 4
2 3
```

应输出 `4 2`：`[1..4]` 全取和为 0；`[2..3]` 为 `-1,1` 长 2（本次已运行）。

**复杂度**：`O((n + m)√n)`，空间 `O(n)`。

---

## 六、Code05：P4137 区间 mex（只删回滚）

**题目**：长度 n 的数组，m 条查询 `l r`，求 `arr[l..r]` 里没出现过的最小自然数（0 算自然数）。`n, m ≤ 2×10⁵`。

**关键观察**：mex 只会因为「某个数被删到 0 次」而**变小**。初始窗口取 `1..n`（全数组），之后只删不加：删到 `cnt[x]` 归零时 `mex = min(mex, x)`，这个更新是单调的、可备份的。

**关键一步**：每组先把 `winl` 挪到块左边界 `bl` 并备份 `beforeJob`；组内 `jobr` 降序，先退 `winr`、备份 `backup`，再退 `winl` 出答案，然后 `winl` 加回 `bl`、答案写回 `backup`；整组结束 `winr` 加回 `n`、答案写回 `beforeJob`：

```
static void del(int num) { if (--cnt[num] == 0) mex = min(mex, num); }
static void add(int num) { cnt[num]++; }   // 只还原计数，不动 mex
```

**边界与易错**：

1. `mex` 初始从 0 起扫全数组得到，不是 1。
2. 回滚用的 `add` 绝不重算 mex；答案靠备份。
3. 题面 PPT 写 `0 <= n`，但 `prepare` 里 `blen = sqrt(n)` 在 `n = 0` 时会为 0 并除零；洛谷题面实际 `n ≥ 1`，真遇到 `n = 0` 要特判（待核实：洛谷是否允许 n=0）。
4. 值域是 `arr[i] ≤ 2×10⁵`，`cnt` 直接开 2×10⁵ 即可，不用离散化。

**自测**：

```
5 3
0 1 2 0 3
1 3
2 5
1 5
```

应输出 `3 4 4`：`[0,1,2]` 缺 3；`[1,2,0,3]` 缺 4；全数组缺 4（本次已运行）。

**复杂度**：`O((n + m)√n)`，空间 `O(n)`。

---

## 七、Code06：P8078 秃子酋长

**题目**：`arr` 是 1..n 的排列，m 条查询 `l r`：把 `arr[l..r]` 里的数排序，求相邻两数在**原序列中下标的差的绝对值之和**。`n, m ≤ 5×10⁵`。

**关键观察**：值域 1..n 每个数只出现一次，所以可以把「值」组织成一个有序双向链表：`last[v]` / `next_[v]` 是值域上的前驱后继。删掉值 x 时，`sum` 变化只涉及 x 与前后两个邻居：

```
sum -= |pos[x] - pos[less]|      (less != 0)
sum -= |pos[more] - pos[x]|      (more != n+1)
sum += |pos[more] - pos[less]|   (两边都在)
```

而加回 x 时**不需要重算 sum**——因为只删回滚的加入顺序正好是删除的逆序，把 x 挂回 `last[x]` / `next_[x]` 之间即可。

**关键一步**：`add(int num)` 只挂链、不改 `sum`：

```
static void add(int num) {
    next_[last[num]] = num;
    last[next_[num]] = num;
}
```

**边界与易错**：

1. 元素 `next` 与 `std::next` 同名冲突，C++ 版改名 `next_`。
2. 删除是「从窗口里删值」，判定邻居要用 `last[num]` / `next_[num]`，不是原序列相邻。
3. `sum` 用 `long long`：最坏相邻距离总和可到 `n²` 量级（n = 5×10⁵ → 2.5×10¹¹）。
4. 本题即使只删，`add` 的挂链顺序也必须严格逆序；`compute` 里 `winl` 回退与 `winr` 回退的先后不能换。
5. Java 版逻辑正确但过不了题（作者原话），C++ 版是同一套逻辑换语言。

**自测**：

```
5 2
3 1 5 2 4
1 5
2 4
```

应输出 `11 3`：全排列排序后 1..5 位置为 `2,4,1,5,3`，相邻距离 `2+3+4+2 = 11`；`[2..4] = 1,5,2` 排序 1,2,5 距离 `2+1 = 3`（本次已运行）。

**复杂度**：`O((n + m)√n)`，空间 `O(n)`。

---

## 八、Code07：SP10707 树上路径不同颜色数

**题目**：n 个节点的树，每点一个颜色；m 条查询 `u v`，求 u 到 v 简单路径上有几种不同颜色。`n ≤ 4×10⁴`，`m ≤ 10⁵`，颜色值 `≤ 2×10⁹`。

**关键观察**：路径信息不适合树链剖分 + 线段树直接合并，但路径可以转成括号序上连续一段：`u == lca` 时取 `st[u]..st[v]`，否则取 `ed[u]..st[v]` 再补 `lca`。序列里每个点出现两次，出现一次表示「在路径上」，两次表示「不在」，于是滑窗时对每个位置 `invert` 一次就能维护颜色种类数 `kind`。

**关键一步**：

```
static void invert(int node) {
    if (++cnt[color[node]] == 1) kind++;
    else if (cnt[color[node]] == 2) kind--, cnt[color[node]] = 0;
    // 生效/失效交替
}
```

查询时若 `lca` 非空，`invert(lca)` 计入答案、记录后再 `invert(lca)` 撤掉。

**边界与易错**：

1. 颜色值 `2×10⁹` 必须先离散化，`cnt` 大小按不同颜色数开。
2. 路径转换前要保证 `st[u] < st[v]`，交换的是节点不是位置。
3. `ed[u]` 的语义是「u 第二次出现的位置」，不是子树右端点。
4. `dfs` 递归深度可达 `4×10⁴`，Windows 1MB 栈可能爆，编译加 `-Wl,--stack,268435456`。
5. `lca` 单独补点时，答案取完必须撤销，否则污染下一个查询的窗口。

**自测**：5 个点的链，颜色 `1 2 1 3 2`，边 `1-2-3-4-5`：

```
5 3
1 2 1 3 2
1 2
2 3
3 4
4 5
1 3
2 5
1 5
```

应输出 `2 3 3`：`1→3` 颜色 {1,2}；`2→5` 颜色 {2,1,3}；`1→5` 颜色 {1,2,3}（本次已运行）。

**复杂度**：`O((2n + m)√(2n) log n)`（离散化与 LCA 预处理另算），空间 `O(n log n)`。

---

## 九、Code08：P4074 糖果公园（树上带修莫队）

**题目**：n 个公园连成树，`c[i]` 是 i 号公园的糖果型号；m 种糖果，`v[y]` 美味指数，`w[x]` 是「第 x 次遇到同种糖果」的权值，第 x 次遇到 y 号糖果时愉悦值 `+ v[y] * w[x]`。q 条操作：`0 x y` 把 x 的糖果改成 y；`1 x y` 问从 x 走到 y 的愉悦值。`n, m, q ≤ 10⁵`，`v, w ≤ 10⁶`。

**关键观察**：路径 → 括号序区间（题目 7），再加上「时间维」：把修改操作按下标当第三维，块长取 `cntd^(2/3)`，三维莫队。`invert(node)` 同时负责「节点进出集合」和「糖果次数变化」：进入时 `happy += v[c]*w[++cnt[c]]`，退出时 `happy -= v[c]*w[cnt[c]--]`。

**关键一步**：`moveTime(tim)` 用「把 `update[tim].val` 换成旧值」实现可逆的修改——节点在窗口内就先 `invert` 掉旧糖果、换型号、再 `invert` 加回新糖果；不在窗口内只换型号：

```
if (vis[pos]) { invert(pos); c[pos] = newVal; update[tim].val = oldVal; invert(pos); }
else          { c[pos] = newVal; update[tim].val = oldVal; }
```

**边界与易错**：

1. `happy` 用 `long long`：`v·w ≤ 10¹²`，次数累加后更大。
2. `inv` 里的 `cnt[candy]` 是「第几次遇到」，减到 0 之前取 `w[cnt]`，顺序写反会串味。
3. 修改的 `val` 被交换过，后续撤销靠这个「反向值」，所以 `update[tim]` 会被原地改，不能再拿它当原始输入。
4. `prapare`（作者原拼写）里块长 `pow(cntd, 2.0/3.0)`，`cntd = 2n`。
5. 树上 dfs 用迭代版 `dfs2`（java 会爆栈），C++ 虽可递归也保留了迭代写法。
6. 初始 `c[]` 要在建图之后、处理操作之前读入，`cnt` 全 0。

**自测**：

```
2 3 5
2 5 2
6 3
1 2
3 1
0 2 3
0 1 1
1 1 2
1 2 2
1 1 2
```

应输出 `24 12 24`：两次改色后 1 号公园糖 1、2 号公园糖 3，路径 {1,2} 各一次 → `2×6 + 2×6 = 24`；第三次查询前 2 号改回 3 前的状态？按操作序列，`1 2 2` 时 2 号糖仍为 3，输出 12 后再查又是 24（本次已运行，输出与手算一致）。

**复杂度**：`O(n^(5/3))` 量级（带修莫队），空间 `O(n log n)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类内静态数组 | 一律 `inline static int cnt[MAXN]`；每个实现包在独立 `struct` 里，16 个文件才能一起 include 进 tests |
| 查询排序 | Java 的 `int[][] query` 不能直接 `Arrays.sort`（比较器要按 `a[0]` 取值），C++ 改 `struct Query{l,r,id}` + `QueryCmp`，四道题各一套字段 |
| 类名与入口 | `class Xxx` → `struct Xxx`；ACM 题补 `int main()`，LeetCode 题不补 main，提交时把 struct 名改成 `Solution` |
| 快读 | Java `FastReader` 手写 `readByte/nextInt`，C++ 原样翻译成 `fread` 的 64KB 缓冲版，`static` 方法变成员方法 |
| 同名冲突 | 题 6/7 的数组字段 `next` 与 `std::next` 冲突，统一改 `next_` |
| 递归栈 | 题 7 的 `dfs`、题 8 的 `dfs1/dfs2` 深链会爆 1MB 栈，编译加 `"-Wl,--stack,268435456"`（PowerShell 里整体加引号） |
| Math.random | 本集实现里没有随机；`tests.cpp` 造数据用 `std::mt19937` + 固定种子复现 |
| 输入格式 | 题 3 是「n、n 个数、m、查询」，题 1/4/5/6/7/8 是「首行 n m（题 8 是 n m q）」，抄样例前先看 main 的读入顺序 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：16 个实现统一 `g++ -std=c++17 -O2 -Wall`，14 个带 main 的 0 error、0 warning 并产出 exe；`Code02_ThresholdMajority1/2` 是 LeetCode 模式（无 main），直接链接会报 `undefined reference to 'WinMain'`，改用 `-c` 编译目标文件通过（预期行为）。
- `tests.cpp`：`#define NO_MAIN` + 16 个 namespace 各 include 一个实现；题 1~8 全部随机小数据与暴力对拍（题 1/2/3/4/5 各 200 轮、题 6/7/8 各 100 轮，且每题同时比对 `*1` 与 `*2` 两版），另加 LeetCode 3636 两组题面样例。本次实跑输出：

  ```
  =================================
  PASS=2604  FAIL=0
  all pass
  ```

- 定位过程中修的三处都是**测试脚本自身**的问题，实现未改：题 2 的暴力一开始按「≥k 里数值最小」写（3636 实为「频率最高、并列最小」，对照题面后改正）；题 5/6/8 的静态数组与 `sum` 跨轮未清空。
- 各题 main 本次实跑（手算样例，输出与预期一致）：

  ```
  Code01  6 3 / 1 2 3 3 2 1 / 1 6 2 5 3 3        => 6 6 3
  Code03  4 / 2 1 2 1 / 2 / 1 4 2 4               => 2 2
  Code04  4 2 / 1 -1 1 -1 / 1 4 2 3               => 4 2
  Code05  5 3 / 0 1 2 0 3 / 1 3 2 5 1 5           => 3 4 4
  Code06  5 2 / 3 1 5 2 4 / 1 5 2 4               => 11 3
  Code07  5 3 / 1 2 1 3 2 / 1-2 2-3 3-4 4-5 / 1 3 2 5 1 5 => 2 3 3
  Code08  2 3 5 / v 2 5 2 / w 6 3 / 1-2 / c 3 1 / 5 条操作 => 24 12 24
  ```

- 待核实：题 5 题面 PPT 标 `0 <= n`，但实现 `prepare` 在 `n = 0` 时 `sqrt(n) = 0` 会除零；洛谷题面按 `n ≥ 1` 处理。

</details>
