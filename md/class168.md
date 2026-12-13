# 168【挺难】整体二分（上）

> 视频：[算法讲解168（B站 · 左程云）](https://www.bilibili.com/video/BV1FXEbzLEZH)

> **适用范围**：省选 / NOI 级 · 整体二分是「离线 + 二分答案」的批量版，蓝桥和机试基本用不到，但省选里凡是「第 k 小」「第几次能满足」这类**带修改 / 带时间轴**的题，它是最省事的一条路。

**本集解决什么**：一堆互相独立的二分答案，如果它们在「猜答案 mid」这一步要做的数据状况是一样的，就没必要每个问题各二分一次，而是把**所有问题一起**在答案域上分治——每层只扫一遍数据、一遍问题，每个问题顺着「`satisfy ≥ k` 走左、否则走右」被分到两堆里。本集用三道模版题把「数据状况」的三种形态走一遍：一维单点（区间第 k 小）→ 二维单点（子矩形第 k 小）→ 区间加 + 差分（环形区间陨石雨）。骨架一个字没变，变的只是「往树状数组里加什么」和「怎么查」。

**先学什么**：PPT 第 1 页原话是「讲解051 - 二分答案法；讲解108 - 树状数组，一维(单修区查)、一维(区修单查)、二维(单修区查)」。二分答案见 [051 二分答案法与相关题目](../notes/class051.html)，三种树状数组见 [108 树状数组](../notes/class108.html)；静态区间第 k 小的主席树解法在 [157 可持久化线段树](../notes/class157.html)，本集题目 1 就是它的模版题，可以对照着看「离线批量化」和「可持久化」各自的代价。

## 题目目录

- [区间第 k 小：排名当答案域（P3834）](#p1)
- [矩阵乘法：二维树状数组（P1527）](#p2)
- [陨石雨：环形区间 + 差分 + 链式前向星（P3527）](#p3)

**文件**：每题 4 个实现——`1/2` 是 Java 两种写法的 C++ 移植，`3/4` 是同一个 java 文件里**被整段注释掉的 C++ 实现**（原注释写明「C++ 版本和 java 版本逻辑完全一样」）。`1/3` 是第一种写法（每层撤回），`2/4` 是第二种写法（全局游标）。13 个实现都用 `#ifndef NO_MAIN` 包住 `main`，供 [tests.cpp](../cpp/class168/tests.cpp) 复用。

- [Code01_RangeKth1.cpp](../cpp/class168/Code01_RangeKth1.cpp) · [Code01_RangeKth2.cpp](../cpp/class168/Code01_RangeKth2.cpp) · [Code01_RangeKth3.cpp](../cpp/class168/Code01_RangeKth3.cpp) · [Code01_RangeKth4.cpp](../cpp/class168/Code01_RangeKth4.cpp)
- [Code02_MatrixKth1.cpp](../cpp/class168/Code02_MatrixKth1.cpp) · [Code02_MatrixKth2.cpp](../cpp/class168/Code02_MatrixKth2.cpp) · [Code02_MatrixKth3.cpp](../cpp/class168/Code02_MatrixKth3.cpp) · [Code02_MatrixKth4.cpp](../cpp/class168/Code02_MatrixKth4.cpp)
- [Code03_Meteors1.cpp](../cpp/class168/Code03_Meteors1.cpp) · [Code03_Meteors2.cpp](../cpp/class168/Code03_Meteors2.cpp) · [Code03_Meteors3.cpp](../cpp/class168/Code03_Meteors3.cpp) · [Code03_Meteors4.cpp](../cpp/class168/Code03_Meteors4.cpp)
- 对拍：[tests.cpp](../cpp/class168/tests.cpp)；最大规模压测数据生成器：[biggen.cpp](../cpp/class168/biggen.cpp)

---

## 一、Code01：区间第 k 小（P3834）

**关键观察**：静态区间第 k 小，主席树的做法是「每个前缀建一棵值域线段树，两棵相减」。整体二分换了个方向：答案域不取 `[1,1e9]`，而是取**排名** `[1,n]`。把数组按值排序得到 `arr[1..n]`（`arr[i].v` 是值、`arr[i].i` 是原下标），下标天然就是排名；「数据状况」= 把排名在 `[vl,mid]` 的那些数按**原下标**插进树状数组。于是对问题 `[l,r,k]`，`query(l,r)` 就是「`[l,r]` 里排名 ≤ mid 的个数」，即 `satisfy`。

**关键一步**：判定与分堆。`satisfy ≥ k` 说明答案排名在左半，问题进左堆；否则答案在右半，`k -= satisfy` 后进右堆。（第一种写法，每层结束撤回）

```cpp
int mid = (vl + vr) / 2;
for (int i = vl; i <= mid; i++) add(arr[i].i, 1);
for (int i = ql; i <= qr; i++) {
    int id = qid[i];
    int satisfy = query(l[id], r[id]);
    if (satisfy >= k[id]) lset[++lsiz] = id;
    else { k[id] -= satisfy; rset[++rsiz] = id; }
}
for (int i = vl; i <= mid; i++) add(arr[i].i, -1);
compute(ql, ql + lsiz - 1, vl, mid);
compute(ql + lsiz, qr, mid + 1, vr);
```

第二种写法（`2/4`）不撤回，用全局游标 `used` 表示「树里已经有排名 `1..used` 的数」，每层只做增量/撤销，树里始终是累计的排名 ≤ mid：

```cpp
while (used < mid) { used++; add(arr[used].i, 1); }
while (used > mid) { add(arr[used].i, -1); used--; }
...
if (satisfy >= k[id]) lset[++lsiz] = id;
else rset[++rsiz] = id;      // 这里不减 k：树里的数是累计的
```

两种写法等价：写法二里 `satisfy2 - satisfy` 正是排名 `(mid, mid2]` 的个数，所以 `satisfy2 ≥ k` 等价于 `satisfy + (satisfy2 - satisfy) ≥ k`，而写法一维护的正是 `k - satisfy`。

**状态与不变量**：`arr` 按值升序、下标即排名；`qid[ql..qr]` 是当前问题集合；树状数组里恰好是排名 `[vl, mid]` 的点（写法一）或 `[1, mid]` 的点（写法二）；`vl == vr` 时这一堆问题的答案就是 `arr[vl].v`。

**边界与易错**：

- `arr` 必须按**值**排序；忘排序等于拿原下标当排名，全错。
- 第一种写法插入的是 `arr[i].i`（原下标），不是循环变量 `i`。
- `k` 跟着问题走：划分时改 `k[id]`，不是改数组下标。
- 答案给的是 `arr[vl].v`（值），不是 `vl`（排名）——值域到 `1e9`，两者差得远。
- **两种写法混抄是最隐蔽的错误**：游标式里再写 `k -= satisfy` 会多减一次，答案系统性偏小；`tests.cpp` 的 4 版同数据对拍就是为了抓这个。
- `vl == vr` 要在此之前返回；`ql > qr` 也直接返回（题面保证 `l ≤ r`，但递归会造出空堆）。

**自测**：

```
5 5
25957 6405 15770 26287 26465
2 2 1
3 4 1
4 5 1
1 2 2
4 4 1
```

应输出 `6405` `15770` `26287` `25957` `26287`（本次已运行，4 版逐字相同）。

**复杂度**：每层问题总数 `m`、数据总插入量 `n`，层数 `log n`，每次操作 `log n` 的树状数组；总 $O((n+m)\log^2 n)$，空间 $O(n+m)$。

---

## 二、Code02：矩阵乘法（P1527）

**关键观察**：`n × n` 矩阵（`n ≤ 500`）里问子矩形的第 k 小，骨架和题目 1 完全一样，只是「数据状况」从一维下标换成二维坐标：排序后的元素带 `(x,y,v)`，树状数组换成**二维树状数组**（单点加、矩形求和），答案域是 `n²` 个点的排名。

**关键一步**：二维前缀和容斥就是 `satisfy`。

```cpp
int satisfy = query(a[id], b[id], c[id], d[id]);
// query = sum(jc,jd) - sum(ja-1,jd) - sum(jc,jb-1) + sum(ja-1,jb-1)
if (satisfy >= k[id]) lset[++lsiz] = id;
else { k[id] -= satisfy; rset[++rsiz] = id; }
```

**状态与不变量**：二维树状数组下标是原坐标 `1..n`（不是排名），所以插入用 `xyv[i].x, xyv[i].y`；`n ≤ 500` 让 `500 × 500` 的树足够，排序后最多 25 万个点、约 18 层。

**边界与易错**：

- 二维树状数组两层循环都上界 `n`，别把外层写成查询个数 `q`。
- Java 的 `int[][]` 在 C++ 里不能整体排序，换 `struct Number { int x, y, v; }` + 比较器——这是移植时唯一的结构改动，逻辑没动。
- 矩阵值可以全是 `0`：命中 `vl == vr` 时答案取 `xyv[vl].v` 仍是 0，别用「值 +1」之类的技巧。
- `x1 ≤ x2, y1 ≤ y2` 题面保证，不需要自己交换。
- 答案按问题编号存，输出顺序不能乱。
- 复杂度是 `log(n²)` 层 × 每层 `n²` 次插入，常数比题目 1 大，`n=500, q=6e4` 时 C++ 约 0.3 s，Java 版要留意。

**自测**：

```
2 2
2 1
3 4
1 1 2 2 1
1 1 2 2 2
```

应输出 `1` 与 `2`（`[[2,1],[3,4]]` 排序后第 1 小是 1、第 2 小是 2；本次已运行，4 版相同）。

**复杂度**：层数 $\log(n^2)$，每层插入 $n^2$ 个点、每点 $O(\log^2 n)$，查询 $O(q\log^2 n)$；总 $O((n^2+q)\log^3 n)$ 量级，空间 $O(n^2+q)$。

---

## 三、Code03：陨石雨（P3527）

**关键观察**：`m` 段轨道围成一圈，第 `i` 段归国家 `o_i`；`k` 场陨石雨，每场给环形区间 `[l,r]` 上每段加 `a`；问每个国家**第几场之后**累计拿到 ≥ `p_i`，拿不到输出 `NIE`。把「国家」当问题、「第几场」当答案域，判定从「第 k 小」换成 `satisfy ≥ need[id]`（`satisfy` 是这个国家前 mid 场收到的陨石总数）。

**关键一步**：三个新东西拼在一起——环形区间拆成 `[l, r+m]`；区间加用差分 + 树状数组（`add(l,v); add(r+1,-v)`，单点查询 `query(i)`）；国家 → 太空站用链式前向星串起来，查的时候把 `query(pos)` 与 `query(pos+m)` 都取上，环形就自动对齐。

```cpp
for (int i = vl; i <= mid; i++) addRange(rainl[i], rainr[i], num[i]);
long long satisfy = 0;
for (int e = head[id]; e > 0; e = nxt[e]) {
    satisfy += query(to[e]) + query(to[e] + m);
    if (satisfy >= need[id]) break;     // 提前刹车
}
if (satisfy >= need[id]) lset[++lsiz] = id;
else { need[id] -= (int) satisfy; rset[++rsiz] = id; }
```

**状态与不变量**：树状数组是**差分数组**的树状数组，`query(i)` 返回位置 `i` 当前累计；`rainr[i]` 预处理时已加上 `m`（若 `r < l`），数组与树都开 `2m`；答案域取 `[1, k+1]`，第 `k+1` 场当「永远满足不了」，最后等于 `k+1` 的输出 `NIE`。

**边界与易错**：

- **`tree` 必须是 `long long`**：全国累计到 `3e5 × 1e9 = 3e14`，`int` 直接爆。
- `need` 可以留 `int`：只有 `satisfy < need` 时才 `need -= satisfy`，此时差值 < `1e9`，强转安全；但 `satisfy` 本身必须是 `long long`。
- 答案域是 `[1, k+1]` 而不是 `[1, k]`，否则「不够」的国家会拿到假的 `k`。
- `rainr[i] += m` 后所有下标到 `2m`；`tree` 开两倍大小。
- 源文件 `add` 没防 `i ≤ 0`（`lowbit(0) = 0` 死循环）；本集 4 份 C++ 都补了 `if (i <= 0) return;`，正常数据不会触发，补丁前后大数据输出逐字节相同。
- Java 版注释自己写了「逻辑正确但内存过大过不了，C++ 版能过」——`3e5` 规模下链式前向星 + 两堆 + 树状数组约 10 MB，C++ 没问题。
- 第 `k+1` 场本身不产生陨石，`vl == vr == k+1` 时直接落答案，不要真去加。

**自测**：

```
3 5
1 3 2 3 1
10 5 7
3
4 2 4
1 3 1
3 5 2
```

应输出 `3`、`NIE`、`1`。手算：国家 1 分到第 1、5 段，三场后依次 8/9/11，第 3 场才 ≥ 10；国家 2 只有第 3 段，三场共 1+2=3 < 5；国家 3 有第 2、4 段，第 1 场就 4+4=8 ≥ 7。（本次已运行，4 版相同。）

**复杂度**：$O((n+m+k)\log k\log m)$ 量级——`log k` 层，每层插入 `k` 场、每个国家查一遍自己的太空站；`n=m=k=3e5` 实测 0.36~0.39 s。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 两个版本 | `1/2` 是 Java 逻辑的 C++ 移植（`FastReader` 移植成 `fread` 快读）；`3/4` 是源码注释里的 C++ 原版（`cin` + `sync_with_stdio(false)`）。算法逐行相同，只差读入风格 |
| 二维数组排序 | Java 的 `int[][]` 在 C++ 里不能整体排序，P1527 换成 `struct Number` 数组 |
| 快读 | 移植版自己写 `read()`；原版用 `cin`，`n=2e5` 下关闭同步后也够快 |
| 名字冲突 | Java 的 `next` 数组在 C++ 里改名 `nxt`（P3527 链式前向星） |
| 内存 | Java 对象数组开销大，P3527 的 Java 版过不了；C++ 用连续数组 + 手写链式前向星 |
| 递归 | `compute` 递归 `log` 层，栈上只放少量变量；`tests.cpp` 的暴力递归才需要 `-Wl,--stack` |
| 整数 | `satisfy`/`tree` 在 P3527 用 `long long`；P3834/P1527 的计数只用 `int` 也够 |

数据范围：P3834 `n,m ≤ 2e5`，值到 `1e9`；P1527 `n ≤ 500`，`q ≤ 6e4`；P3527 `n,m,k ≤ 3e5`，单场加数到 `1e9`。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：12 个实现 + [tests.cpp](../cpp/class168/tests.cpp) + [biggen.cpp](../cpp/class168/biggen.cpp) 共 14 个，`g++ -std=c++17 -O2 -Wall -Wextra -Wl,--stack,268435456`，全部 **0 error、0 warning**。
- 样例本次实跑（`cmd /c "exe < in"` 真正喂 stdin），4 版逐字相同：
  - P3834：`6405 15770 26287 25957 26287`
  - P1527：`1` 与 `2`
  - P3527：`3`、`NIE`、`1`
- [tests.cpp](../cpp/class168/tests.cpp)：12 个实现分别包进 `namespace`，同一批数据 4 个解全跑、结果必须一致，再与暴力比；本次实跑 **`all pass`，退出码 0，用时 1.70 s**（300 组随机数据 + 边界，三题各一套）。
- 最大规模压测（[biggen.cpp](../cpp/class168/biggen.cpp) 固定种子，本次重新生成并重跑，取单次耗时，单位 ms）：

| 题 | 规模 | v1 | v2 | v3 | v4 | 4 版 md5（前 8 位） |
| --- | --- | --- | --- | --- | --- | --- |
| P3834 | `n=m=200000`，值域 1e9 | 292 | 245 | 272 | 247 | `3B1B5053` 全同 |
| P1527 | `n=500`，`q=60000` | 281 | 237 | 282 | 238 | `04EED82B` 全同 |
| P3527 | `n=m=k=300000`（一半跨环） | 376 | 366 | 386 | 361 | `D8B83002` 全同 |

- 待核实：
  - P3527 的 4 份 C++ 都在 `add` 里补了 `if (i <= 0) return;`，属于防御性补丁，未构造能触发 `lowbit(0)` 的合法输入（题面 `l,r ≥ 1`，触发不了）。
  - P1527 的复杂度写成 $O((n^2+q)\log^3 n)$ 是量级估计；精确地说是 `log(n²)` 层 ×（插入 $n^2$ 次 + 查询 `q` 次）× 每次 $O(\log^2 n)$。
  - `biggen.cpp` 生成的 P3527 数据有「一半区间跨环」，但没覆盖「所有国家都 NIE」的极端规模；该情形由 `tests.cpp` 的小数据边界覆盖。

</details>
