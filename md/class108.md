# 108【扩展】树状数组原理、扩展、代码详解

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树状数组、线段树、倍增 ST 表，A 组国赛用得上，机试基本不考

> 对应视频：左程云《算法通关》第 108 集（树状数组原理、扩展、代码详解）
> 原始 Java 源码：`src/class108/`（6 个文件，对应 5 道题，其中第 5 题给了 Java、C++ 两个版本）
> 课件：`算法讲解108【扩展】树状数组原理、扩展、代码详解.pptx`（7 页）
> 前置：047（一维差分与等差数列差分）、048（二维前缀和、二维差分、离散化）；课件的原话是「理解题目 2、3 要先掌握 047 的前 13 分钟，理解题目 4、5 要先掌握 048 的前 1 小时 06 分」。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
|---|---|---|---|
| 题目 1：树状数组单点增加、范围查询 | 洛谷 [P3374](https://www.luogu.com.cn/problem/P3374) | [Code01_IndexTreeSingleAddIntervalQuery.cpp](../cpp/class108/Code01_IndexTreeSingleAddIntervalQuery.cpp) | ACM：`n m`，第二行 `n` 个数，之后 `m` 行；`1 i v` 单点加，`2 l r` 区间和 |
| 题目 2：树状数组范围增加、单点查询 | 洛谷 [P3368](https://www.luogu.com.cn/problem/P3368) | [Code02_IndexTreeIntervalAddSingleQuery.cpp](../cpp/class108/Code02_IndexTreeIntervalAddSingleQuery.cpp) | ACM：`n m`，第二行 `n` 个数，之后 `m` 行；`1 l r v` 区间加，`2 i` 查单点 |
| 题目 3：树状数组范围增加、范围查询 | 洛谷 [P3372](https://www.luogu.com.cn/problem/P3372) | [Code03_IndexTreeIntervalAddIntervalQuery.cpp](../cpp/class108/Code03_IndexTreeIntervalAddIntervalQuery.cpp) | ACM：`n m`，第二行 `n` 个数，之后 `m` 行；`1 l r v` 区间加，`2 l r` 区间和 |
| 题目 4：二维区域和检索 - 可变 | 力扣 [308（会员题）](https://leetcode.cn/problems/range-sum-query-2d-mutable/) | [Code04_TwoDimensionSingleAddIntervalQuery.cpp](../cpp/class108/Code04_TwoDimensionSingleAddIntervalQuery.cpp) | `NumMatrix(matrix)` + `update(x,y,v)` + `sumRegion(a,b,c,d)`；补了手测 main |
| 题目 5（Java 版）：二维范围增加、范围查询 | 洛谷 [P4514](https://www.luogu.com.cn/problem/P4514) | [Code05_TwoDimensionIntervalAddIntervalQuery1.cpp](../cpp/class108/Code05_TwoDimensionIntervalAddIntervalQuery1.cpp) | ACM：`X n m` 建矩阵，`L a b c d v` 子矩阵加，`k a b c d` 子矩阵和 |
| 题目 5（原 C++ 版）：同上 | 洛谷 [P4514](https://www.luogu.com.cn/problem/P4514) | [Code05_TwoDimensionIntervalAddIntervalQuery2.cpp](../cpp/class108/Code05_TwoDimensionIntervalAddIntervalQuery2.cpp) | 同上；原文件整篇是注释掉的 C++ 代码，注释原样保留，逻辑另写成可编译的 `struct` |

对拍与边界测试单独放在 [tests.cpp](../cpp/class108/tests.cpp)，用 `#define NO_MAIN` 屏蔽 6 个文件的 `main` 后逐个 include。

## 编译

```bash
# 单题（以题目 1 为例）
g++ -std=c++17 -O2 -Wall Code01_IndexTreeSingleAddIntervalQuery.cpp -o Code01
# 全量对拍（5 题 + 两版交叉验证，跑完打印 all pass）
g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
```

---

## 0. 树状数组维护什么、和线段树怎么选（课件第 2 页）

课件第一句就把边界划清楚了：**树状数组一般用来维护可差分的信息**，比如累加和、累乘积，或者出题人现造出来的某个可差分信息。

「可差分」的意思是：一段整体的信息，能通过「两个前缀的信息」减出来。前缀和 `sum[1..r] - sum[1..l-1]` 就是最典型的差分；累乘积同理（前缀积相除）。而最大值、最小值这类信息**不可差分**——`max[1..r]` 和 `max[1..l-1]` 减不出 `max[l..r]`，所以它们一般不用树状数组，改投线段树，因为线段树维护不可差分信息的思考难度更低。

两者的对比，课件给得很干脆：

| | 线段树 | 树状数组 |
|---|---|---|
| 单次复杂度 | O(log n) | O(log n) |
| 优势 | 用法全面、思考难度低、什么信息都能维护 | 代码量少、空间少、常数优异 |
| 劣势 | 代码多、空间大、常数稍差 | 能维护的信息类型少，硬维护不可差分信息时很难写 |

一句话记：**能差分就用树状数组，不能差分或者要想半天就用线段树**。线段树从第 110 集开始讲。

这一集的 5 道题，本质是同一套 `lowbit` 组织方式在不同维度、不同维护信息上的展开：

1. 一维：单点加 + 范围查（维护原数组）
2. 一维：范围加 + 单点查（维护差分数组）
3. 一维：范围加 + 范围查（维护差分数组 + 差分乘下标）
4. 二维：单点加 + 范围查（维护原矩阵）
5. 二维：范围加 + 范围查（维护四棵二维树：`d`、`d*i`、`d*j`、`d*i*j`）

---

## 1. 题目 1：单点增加、范围查询（P3374）

### 题目描述

给定长度为 `n` 的数列，做 `m` 次操作：`1 i v` 表示第 `i` 个数加上 `v`；`2 l r` 表示询问 `[l, r]` 的区间和。`n, m ≤ 5×10^5`。

### 思路推导（课件第 3 页的顺序）

课件说这是「使用树状数组最常见的方式，笔试、比赛中都大量出现」，并且把**信息的组织方式**放在课上重点图解。组织方式只有两句话：

- 当 `i` 位置增加 `v` 时，如下位置都获得该值：`i += i & -i`
- 当计算 `[1..i]` 范围的累加和时，把如下位置的值都加上：`i -= i & -i`

为什么这两句话成立？关键在于 `lowbit(i) = i & -i`，它取出 `i` 的二进制里**最右侧的那个 1**。树状数组里 `tree[i]` 管辖的区间是

```
tree[i] 管辖 (i - lowbit(i), i]
```

举例：`tree[6]`，`lowbit(6) = 2`，管 `(4, 6]` 即 `a[5] + a[6]`；`tree[8]`，`lowbit(8) = 8`，管 `(0, 8]` 即 `a[1..8]`。于是：

- 单点加 `a[i] += v` 时，所有「管辖区间包含 `i`」的 `tree` 节点都要加 `v`。这些节点的下标正是 `i, i + lowbit(i), i + lowbit(i) + lowbit(...), ...`，一路跳到超过 `n` 为止——这就是 `i += i & -i` 的来源。
- 求前缀和 `sum(1..i)` 时，把 `i` 管辖的那一段整个端走，剩下的是 `i - lowbit(i)` 的前缀，于是 `i -= i & -i` 一路剥到 0，剥下来的恰好是不重不漏的若干段。

举 `i = 6` 求前缀和：`tree[6]` 管 `(4,6]`，跳到 4；`tree[4]` 管 `(0,4]`，跳到 0，结束。两段拼起来正好是 `[1..6]`。树高是 `log n`，所以单次 `O(log n)`。

### 状态定义

`tree[i]`（1-based）= 原数组在区间 `(i - lowbit(i), i]` 上的累加和。`tree[0]` 不用。

### 转移

```
add(i, v):  while (i <= n) { tree[i] += v; i += lowbit(i); }
sum(i):     while (i > 0)  { ans += tree[i]; i -= lowbit(i); }
range(l,r) = sum(r) - sum(l-1)
```

建树时不必特殊处理，把 `a[i]` 逐個 `add(i, a[i])` 即可，`O(n log n)`；想更快可以 `O(n)` 递推建树，本集按原版写法直接用 `add`。

### 复杂度

建树 `O(n log n)`，每次操作 `O(log n)`，空间 `O(n)`。

### 易错点

- **下标一定从 1 开始**。原 java 注释特意强调「注意下标一定从1开始，不从0开始」，因为 `lowbit(0) = 0` 会死循环。
- `MAXN = 500001`，`n` 最大 5×10^5，数组要开到 `n+1`。
- `int` 存答案要留意：本题单点值在 `int` 内、`n = 5×10^5`，极限 `5×10^14` 会爆 `int`；但原 java 用的是 `int[]`，说明本题数据落在 `int` 内。移植时按要求保持原样，不擅自改类型。

完整代码见 [Code01_IndexTreeSingleAddIntervalQuery.cpp](../cpp/class108/Code01_IndexTreeSingleAddIntervalQuery.cpp)。

---

## 2. 题目 2：范围增加、单点查询（P3368）

### 题目描述

长度为 `n` 的数列，`m` 次操作：`1 l r v` 表示 `[l, r]` 每个数加 `v`；`2 i` 表示查询第 `i` 个数的值。

### 思路推导（课件第 4 页）

课件的原话是：**理解这个用法需要先理解一维差分**。道理很直白——区间加在差分数组上只是两个单点加：

设 `d[i] = a[i] - a[i-1]`（`a[0] = 0`），那么

- `a[l..r]` 全体加 `v` ⇔ `d[l] += v`、`d[r+1] -= v`；
- 查 `a[i]` ⇔ 求 `d[1..i]` 的前缀和。

于是「范围加 + 单点查」被翻译成了题目 1 的「单点加 + 前缀和」：树状数组**不维护原数组，维护原数组的差分信息**（原 java 注释原话）。建树时也照这个翻译来：读入 `a[i]` 后做 `add(i, a[i])` 和 `add(i+1, -a[i])`，等价于把 `d[i]` 直接写进去。

课件补了一句实话：这种用法往往会被线段树替代，不过树状数组代码极少，很容易写。

### 状态定义

`tree[i]`（1-based）= 差分数组 `d` 在区间 `(i - lowbit(i), i]` 上的累加和。

### 转移

```
区间加 [l,r] += v:  add(l, v); add(r+1, -v);
单点查 i:           sum(i);
```

注意 `r = n` 时 `add(n+1, -v)` 会访问 `n+1`，循环条件 `i <= n` 直接不进，天然安全；但数组本身要留出这一格，所以原版 `MAXN = 500002`（比题目 1 多开一位）。

### 复杂度

每次操作 `O(log n)`，空间 `O(n)`。

### 易错点

- 建树时写 `add(i, v); add(i+1, -v);` 是「把差分逐位铺进去」，语义上等价于 `d[i] = a[i] - a[i-1]`，别误以为是对原数组做了两次区间加。
- `MAXN` 必须比 `n` 的最大值多 1，否则 `add(n+1, ...)` 那一步虽然不进循环，但有的写法会先访问 `tree[n+1]`。
- 单点查返回的是差分前缀和，不是 `tree[i]` 本身。

完整代码见 [Code02_IndexTreeIntervalAddSingleQuery.cpp](../cpp/class108/Code02_IndexTreeIntervalAddSingleQuery.cpp)。

---

## 3. 题目 3：范围增加、范围查询（P3372）

### 题目描述

长度为 `n` 的数列，`m` 次操作：`1 l r v` 区间加；`2 l r` 区间和。这是线段树的模板题，树状数组也能做。

### 思路推导（课件第 5 页）

课件说：理解了差分之后，这个用法**需要进一步分解一维差分**。分解过程如下。

区间加仍然落到差分上：`d[l] += v`、`d[r+1] -= v`。要求的是原数组的前缀和

```
S(x) = a[1] + ... + a[x] = Σ_{j=1..x} d[j] * (x - j + 1)
```

因为 `d[j]` 对 `a[j], a[j+1], ..., a[x]` 这 `x - j + 1` 项各贡献一次。把括号拆开：

```
S(x) = (x + 1) * Σ d[j] - Σ j * d[j]
     = x * Σ d[j] - Σ (j - 1) * d[j]
```

两种写法等价。原 java 选的是后一种：`info1` 维护 `d[i]`，`info2` 维护 `(i-1) * d[i]`，于是

```
S(x) = x * sum(info1, x) - sum(info2, x)
range(l, r) = S(r) - S(l-1)
```

这就是原代码那一行长表达式的来历：

```cpp
return sum(info1, r) * r - sum(info2, r)
     - sum(info1, l - 1) * (l - 1) + sum(info2, l - 1);
```

（`- S(l-1)` 展开就是 `- sum(info1,l-1)*(l-1) + sum(info2,l-1)`。）

区间加 `[l, r] += v` 时，两棵树上各做两次单点加：

```
info1: add(l, v),      add(r+1, -v)        // d 的变化
info2: add(l, (l-1)v), add(r+1, -r*v)      // (i-1)d 的变化：l 处 + (l-1)v，r+1 处 + (r+1-1)(-v) = -r*v
```

这两个系数 `(l-1)*v` 和 `-(r*v)` 就是原代码 `add(info2, l, (l - 1) * v)` 与 `add(info2, r + 1, -(r * v))` 的来源，容易抄错的地方也在这里。

### 状态定义

- `info1[i]`：`d` 在 `(i - lowbit(i), i]` 的累加和；
- `info2[i]`：`(j-1) * d[j]` 在同一区间上的累加和。

### 转移

```
区间加: info1 上 add(l, v) / add(r+1, -v)
        info2 上 add(l, (l-1)v) / add(r+1, -r*v)
前缀和: S(x) = x * sum(info1, x) - sum(info2, x)
区间和: S(r) - S(l-1)
```

### 复杂度

每次操作 `O(log n)`，空间 `O(n)`（两个树状数组）。

### 易错点

- `info2` 在 `r+1` 处的增量是 `-(r * v)`，不是 `-((r+1-1) * v)` 写完却算成 `-(r+1)*v`——`(i-1)` 里 `i = r+1`，所以是 `r`。
- 答案用 `long long`。原 java 就是 `long[]`，因为 `n = 10^5`、值域 `10^9` 级别时前缀和到 `10^14`。C++ 移植必须跟着用 `long long`，这是本集最容易踩的溢出处。
- 建树时用 `add(i, i, cur)`（区间 `[i,i]` 加），比手动算差分更省事，也和原版一致。

完整代码见 [Code03_IndexTreeIntervalAddIntervalQuery.cpp](../cpp/class108/Code03_IndexTreeIntervalAddIntervalQuery.cpp)。

---

## 4. 题目 4：二维单点增加、范围查询（LeetCode 308）

### 题目描述

维护一个二维矩阵，支持 `update(x, y, v)` 把某个位置**改成** `v`，以及 `sumRegion(a, b, c, d)` 查询子矩阵和。矩阵下标从 0 开始。

### 思路推导（课件第 6 页）

课件说：这个用法和题目 1 类似，**一维数组上构建树状数组只在一个维度展开，这里在两个维度上展开即可**；证明比较复杂，记住即可，好在非常好记忆、代码也简单。

「两个维度展开」就是双重循环，两重 `lowbit` 跳法互不干扰：

```
add(x, y, v):  for (i = x; i <= n; i += lowbit(i))
                 for (j = y; j <= m; j += lowbit(j))
                   tree[i][j] += v;
sum(x, y):     同理，两重都 -= lowbit
```

正确性直觉：二维前缀和本身是可差分的（容斥），把一维的「管辖区间」直积成矩形 `(i-lowbit(i), i] × (j-lowbit(j), j]`，一维的两条性质逐维成立，于是二维也成立。

查询子矩阵用二维容斥（原代码注释里写得很清楚）：

```
sumRegion(a,b,c,d) = sum(c+1, d+1) - sum(a, d+1) - sum(c+1, b) + sum(a, b)
```

这里的 `+1` 是**下标平移**：题目坐标 0-based，树状数组必须 1-based，所以实际位置 `(x, y)` 对应树上的 `(x+1, y+1)`。平移后 `sum(x, y)` 的含义是「题目坐标里左上角 `(0,0)`、右下角 `(x-1, y-1)` 的和」，容斥时四个角分别取 `(c+1,d+1)`、`(a,d+1)`、`(c+1,b)`、`(a,b)`。

「单点更新」在树状数组里只能做「增加」，所以先算差值：`add(x+1, y+1, v - nums[x+1][y+1])`，再把 `nums` 里的老值改成新值（原代码注释：不要忘了在 nums 中把老值改成新值）。忘了同步 `nums`，第二次更新就会用到过期的老值。

### 状态定义

`tree[i][j]` = 原矩阵在矩形 `(i-lowbit(i), i] × (j-lowbit(j), j]` 上的和；`nums[i][j]` 存题目矩阵（也平移成 1-based），用于算「新值 - 老值」。

### 转移

```
update(x,y,v):  add(x+1, y+1, v - nums[x+1][y+1]); nums[x+1][y+1] = v;
sumRegion:      二维容斥（四个 sum 相加减）
```

### 复杂度

`update` 与 `sumRegion` 都是 `O(log n · log m)`，空间 `O(nm)`。

### 易错点

- 0-based → 1-based 的 `+1` 一共出现在三处：`update` 里的 `add` 与 `nums` 访问、`sumRegion` 的四个角。漏一处就对不上。
- 原 java 里 `NumMatrix` 是内部类，能直接读外部类的 `n`、`m`；C++ 的嵌套类没有外部实例，所以移植时把 `n, m, tree, nums` 都搬进 `NumMatrix` 自己持有——这是本集唯一的「结构性」移植改动。
- 原版矩阵用 `int[][]`，`sumRegion` 返回 `int`；本题数据保证在 `int` 内，保持一致。

完整代码见 [Code04_TwoDimensionSingleAddIntervalQuery.cpp](../cpp/class108/Code04_TwoDimensionSingleAddIntervalQuery.cpp)。

---

## 5. 题目 5：二维范围增加、范围查询（P4514）

### 题目描述

维护 `n × m` 矩阵，操作以字母开头：`X n m` 给出矩阵大小；`L a b c d v` 表示子矩阵 `[a..c] × [b..d]` 每个数加 `v`；`k a b c d` 查询子矩阵和。`n, m ≤ 2048`。

### 思路推导（课件第 7 页）

课件说：需要进一步拆解二维差分，课上图解；单次 `O(log n · log m)`；并且这个用法也可以用线段树的树套树替代，但空间更大、代码更多、更难理解。

推导分两步。

**第一步，二维差分。** 设 `d[i][j]` 满足

```
a[i][j] = Σ_{p≤i, q≤j} d[p][q]
```

子矩阵加 `v` 就落到差分矩阵的四个角上（和二维差分的标准写法一致）：

```
d[a][b] += v;  d[a][d+1] -= v;  d[c+1][b] -= v;  d[c+1][d+1] += v;
```

**第二步，把前缀和展开成四棵树。** 要求

```
S(x, y) = Σ_{i≤x, j≤y} a[i][j] = Σ_{p≤x, q≤y} d[p][q] * (x - p + 1) * (y - q + 1)
```

把两个括号乘开，按 `d[p][q]`、`p·d`、`q·d`、`p·q·d` 分组：

```
S(x,y) = (x+1)(y+1) * Σd − (y+1) * Σp·d − (x+1) * Σq·d + Σp·q·d
```

于是维护四棵树：`info1 = d`、`info2 = d*i`、`info3 = d*j`、`info4 = d*i*j`，查询时按上式加权求和——这正是原代码 `sum` 里那一行：

```cpp
ans += (x + 1) * (y + 1) * info1[i][j] - (y + 1) * info2[i][j]
     - (x + 1) * info3[i][j] + info4[i][j];
```

注意系数里的 `x+1`、`y+1` 取自**查询的右下角**（外层循环变量），与内层 `i, j` 无关，所以可以提到双重循环里当常数理解，但原版写在最里层，逻辑一样。

`add(x, y, v)` 里四个增量 `v, x*v, y*v, x*y*v` 就是这四棵树各自的「被加项」；`add(a,b,c,d,v)` 用四个角调用它，得到二维差分。

### 状态定义

四棵二维树，`info_k[i][j]` 分别是 `d`、`i·d`、`j·d`、`i·j·d` 在矩形 `(i-lowbit(i), i] × (j-lowbit(j), j]` 上的和。

### 转移

```
add(x,y,v):  四棵树同时加 v, x*v, y*v, x*y*v，双重 +lowbit
add(a,b,c,d,v): add(a,b,v); add(a,d+1,-v); add(c+1,b,-v); add(c+1,d+1,v)
sum(x,y):    双重 -lowbit，累加 (x+1)(y+1)info1 - (y+1)info2 - (x+1)info3 + info4
range:       二维容斥 sum(c,d) - sum(a-1,d) - sum(c,b-1) + sum(a-1,b-1)
```

### 复杂度

每次操作 `O(log n · log m)`，空间 `O(nm)`（四棵 `2050 × 2050` 的 `int` 树，约 67 MB）。

### 易错点

- 四个角的符号顺序：`+v, -v, -v, +v`，和二维差分完全一致；抄成三个负号就全错。
- `c+1`、`d+1` 可能等于 `n+1`、`m+1`，循环条件 `i <= n` 会自然挡住，但数组要按 `n+1` 开的习惯写法反而容易越界——原版直接开到 `2050`，安全。
- 原 java 的 `main` 用 `StreamTokenizer` 读 token，`op = in.sval` 直接比较字符串 `"X"`、`"L"`；C++ 版用 `cin >> string` 对比，语义一致。
- 原文件 `Code05_...2.java` 整篇是**注释掉的 C++ 代码**，其中 `scanf("%s", &op)` 用 `char` 接字符串、`op == 'X'` 又按字符比较，本身就是翻译得很糙的样例。移植时按规范原样保留这段注释，另外写了一份可编译、与 Java 版逐行对应的实现，两版在 tests 里交叉验证。
- 原版四棵树是 `int`：`(x+1)(y+1)·info1` 这类乘积在本集数据下没有溢出，按原版保持一致。若换更大的数据，这四处要改 `long long`。

完整代码见 [Code05_TwoDimensionIntervalAddIntervalQuery1.cpp](../cpp/class108/Code05_TwoDimensionIntervalAddIntervalQuery1.cpp) 与 [Code05_TwoDimensionIntervalAddIntervalQuery2.cpp](../cpp/class108/Code05_TwoDimensionIntervalAddIntervalQuery2.cpp)。

---

## C++ 移植要点

1. **类内静态数组用 `inline static`**。原 java 的 `public static int[] tree = new int[MAXN]` 在 C++ 里写成 `inline static int tree[MAXN];`（C++17），不需要类外定义，避免 `tests.cpp` 同时 include 六个文件时出现重定义 —— 每个类名不同，数组各自独立。
2. **`int` 与 `long long` 照抄原版**。题目 1、2、4、5 原版是 `int`，题目 3 原版是 `long`（Java 的 64 位）→ C++ 用 `long long`。`info2` 里 `(l - 1) * v` 必须在 `long long` 上算，否则 `10^5 × 10^9` 中途就溢出。
3. **`lowbit` 用 `i & -i`**，`int` 负数按补码解释，和 Java 完全一致；注意 `i` 必须 ≥ 1。
4. **输入输出**。原 java 用 `StreamTokenizer`（读 token，跳过空白）；C++ 用 `cin >>` 配合 `ios::sync_with_stdio(false)`，行为等价且够快。题目 5 的指令是字母，Java 用 `in.sval`，C++ 读 `string`。
5. **嵌套类**。`NumMatrix` 原本是 Java 内部类、隐式持有外部实例，C++ 里没有这层关系，改成自带 `n, m, tree, nums` 的独立嵌套 `struct`；对外方法名、语义不变。
6. **`#ifndef NO_MAIN`** 包住每个文件的 `main`，这样 `tests.cpp` 一个 `#define NO_MAIN` 就能把六份实现全部 include 进来做对拍；单独编译时 `main` 正常生效。
7. **多版本文件**。`Code05_...1` 与 `Code05_...2` 是同一题的 Java 版与「注释里的 C++ 版」，两个文件都保留、都能单独编译，绝不合并。

## 正确性验证

[tests.cpp](../cpp/class108/tests.cpp) 用 `#define NO_MAIN` include 全部六个实现，实际跑了 **70230 次断言**，输出 `all pass`：

1. **题目 1（300 组随机）**：随机 `n ≤ 60`、数值 `±100`，随机 100 次操作，区间和与暴力前缀和逐次比对；再做最大边界 `n = 500000`，每个位置 `+1`，验证 `range(1,n) = n`、两端单点、`sum(n)`。
2. **题目 2（300 组随机）**：按原版 main 的写法用 `add(i,v) + add(i+1,-v)` 建树，随机区间加后用暴力数组比对单点查询；边界 `n = 500000` 做一次 `[1,n] += 1`，验证首、中、尾三处查询都为 1。
3. **题目 3（200 组随机）**：随机 `n ≤ 80`、数值 `±1000`，区间加与区间和都和暴力比对；边界 `n = 100000`、每个 `10^9`，验证全区间和 `10^14`、再加 `10^9` 后 `2×10^14`、末位单点 `2×10^9`，确认 `long long` 路径没溢出。
4. **题目 4（200 组随机）**：随机 `n, m ≤ 12` 矩阵，随机 `update` 与 `sumRegion`（含乱序坐标取 min/max 后查询），与暴力四重循环比对。
5. **题目 5（150 组随机 + 交叉验证）**：随机 `n, m ≤ 10`，同一串操作同时喂给 `Code05_...1`、`Code05_...2` 与暴力矩阵，三者结果必须两两相等（既验正确性，也验两版实现一致）；边界 `n = m = 2048` 整块 `+1`，验证全图和 `2048² = 4194304`、单格为 1。
6. 另外对 6 个 `main` 各喂了一组手写样例（题目 1 得 `6 / 7`、题目 2 得 `3 / 4`、题目 3 得 `9 / 7`、题目 4 得 `8 / 5`、题目 5 两版都得 `4`），确认 ACM 输入输出接线正确。

编译：六个单文件 + `tests.cpp` 全部 `g++ -std=c++17 -O2 -Wall` 通过，0 error、0 warning。

## 本集小结

- 树状数组只吃**可差分**的信息；两个动作就是 `i += lowbit(i)`（向上覆盖）和 `i -= lowbit(i)`（向下剥离），其余全是这两个动作的展开。
- 一维的三种用法是递进的：维护原数组 → 维护差分（范围加变单点加）→ 维护「差分 + 差分乘下标」（区间和变两个前缀和）。
- 二维的两种用法是同一种直积：一维的每个式子多套一层 `lowbit` 循环；范围加要落到二维差分的四个角。
- 什么时候不用树状数组：维护最大值/最小值，或者要同时维护多种难差分的信息——直接上第 110 集开始的线段树。
- 移植上真正要盯的只有三件事：`inline static` 的类内数组、`long long` 的位置、0-based 与 1-based 的 `+1`。