# 205【挺难】K-D树

> 视频：[算法讲解205（B站 · 左程云）](https://www.bilibili.com/video/BV1u5Yt6VEwB)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：K-D 树就是「每层换一个维度、按中位数把点集切成两半」的二叉搜索树，每个节点维护子树的包围盒；查询时用包围盒估一个下界/上界，估不过当前答案就整棵剪掉。本集前半解决**静态建树 + 最近/最远/半平面/前缀计数**四类查询，后半解决**动态插点**：给了替罪羊式重建和二进制分组两套实现，最后用三维偏序说明它也能替代一部分 CDQ。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解024 - 随机选择算法、讲解110 - 线段树、讲解150 - 替罪羊树、讲解170 - CDQ分治」。对应 [024 随机选择算法](../notes/class024.html)（`randSelect` 三路划分）、[110 线段树](../notes/class110.html)（区间懒标记的思想）、[150 替罪羊树](../notes/class150.html)（失衡就拍平重建）、[170 CDQ 分治](../notes/class170.html)（P3810 的正解）。

## 题目目录

- [平面最近点对（P1429）](#p1)
- [查询第 k 远（P2093）](#p2)
- [巧克力王国（P4475，半平面点权和）](#p3)
- [简单的题（P4148，动态加点 + 矩形和）](#p4)
- [k 维懒更新（P14312）](#p5)
- [天使玩偶（P4169，动态最近曼哈顿距离）](#p6)
- [三维偏序（P3810）](#p7)

**文件**

| 题目 | C++ 文件 | 实现 |
| --- | --- | --- |
| 平面最近点对 | [Code01_ClosestPair1.cpp](../cpp/class205/Code01_ClosestPair1.cpp) / [2](../cpp/class205/Code01_ClosestPair2.cpp) | `_1` 手写 `randSelect` 建树，`_2` `nth_element` |
| 查询第 k 远 | [Code02_QueryKthFarthest1.cpp](../cpp/class205/Code02_QueryKthFarthest1.cpp) / [2](../cpp/class205/Code02_QueryKthFarthest2.cpp) | 同上 |
| 巧克力王国 | [Code03_ChocolateKingdom1.cpp](../cpp/class205/Code03_ChocolateKingdom1.cpp) / [2](../cpp/class205/Code03_ChocolateKingdom2.cpp) | 同上 |
| 简单的题 | [Code04_SimpleProblem1.cpp](../cpp/class205/Code04_SimpleProblem1.cpp) / [2](../cpp/class205/Code04_SimpleProblem2.cpp) / [3](../cpp/class205/Code04_SimpleProblem3.cpp) / [4](../cpp/class205/Code04_SimpleProblem4.cpp) | 1/2 替罪羊，3/4 二进制分组 |
| k 维懒更新 | [Code05_KdtLazyTag1.cpp](../cpp/class205/Code05_KdtLazyTag1.cpp) / [2](../cpp/class205/Code05_KdtLazyTag2.cpp) / [3](../cpp/class205/Code05_KdtLazyTag3.cpp) / [4](../cpp/class205/Code05_KdtLazyTag4.cpp) | 1/2 替罪羊，3/4 二进制分组 |
| 天使玩偶 | [Code06_AngelDoll1.cpp](../cpp/class205/Code06_AngelDoll1.cpp) / [2](../cpp/class205/Code06_AngelDoll2.cpp) | `randSelect` / `nth_element` |
| 三维偏序 | [Code07_3DPartialOrder1.cpp](../cpp/class205/Code07_3DPartialOrder1.cpp) / [2](../cpp/class205/Code07_3DPartialOrder2.cpp) | 同上 |

编号规律：`*1` / `*3` 是照 Java 逻辑转的（手写三路划分 `randSelect`），`*2` / `*4` 用 `std::nth_element`；两套算法相同，只换「取第 mid 小」这一步。

---

## 一、平面最近点对（Code01_ClosestPair）

**关键观察**：K-D 树把点集按维度切成矩形区域，每个节点维护子树的 `xmin/xmax/ymin/ymax`。查询点 `qi` 到某个子树的**最近可能距离**，就是它到该矩形包围盒的距离平方；如果这个下界都不小于当前最优 `ans`，这棵子树可以整棵跳过。建树时交替用 `x/y` 维（`dimension ^ 1`），也有按方差选维的 `build2`，本集 main 里默认用交替版。

`ans` 存的是**距离平方**，最后才开根；坐标到 `1e9`，平方和到 `2e18`，必须 `long long`。

**关键一步**：先走估计值小的一侧，另一侧只在严格更优时递归。

```cpp
long long guess(int qi, int i) {
    long long dx = qx < xmin[i] ? xmin[i] - qx : (qx > xmax[i] ? qx - xmax[i] : 0);
    long long dy = qy < ymin[i] ? ymin[i] - qy : (qy > ymax[i] ? qy - ymax[i] : 0);
    return dx * dx + dy * dy;
}

void updateAns(int qi, int i) {
    if (i == 0) return;
    if (qi != i) ans = min(ans, dist(qi, i));
    long long gl = guess(qi, ls[i]), gr = guess(qi, rs[i]);
    if (gl < gr) {
        if (gl < ans) updateAns(qi, ls[i]);
        if (gr < ans) updateAns(qi, rs[i]);
    } else {
        if (gr < ans) updateAns(qi, rs[i]);
        if (gl < ans) updateAns(qi, ls[i]);
    }
}
```

**边界与易错**：

- 空节点 0 的包围盒必须是 `xmin=ymin=INF`、`xmax=ymax=-INF`，否则 `maintain` 会把 min/max 算歪。
- 不能拿自己和自己算距离（`qi != i`）；`ans` 初值用 `dist(1,2)`，所以 `n>=2`。
- 一旦 `ans==0` 可以提前结束所有查询（main 里 `break`），但 `updateAns` 内部仍要判 `gl < ans`，不能写 `<=` 造成无意义递归。
- `printf("%.4f")` 前先 `sqrt((double)ans)`；直接对整数开根会丢精度。
- 这是练手解法，最坏可退化成 `O(n^2)`，P1429 的正解是分治。

**自测**：三个点 `(0,0) (1,1) (1,0)`，两份均输出 `1.0000`；两个重合点 `(7,7) (7,7)` 输出 `0.0000`。

```
1.0000
0.0000
```

第一组能抓到「`ans` 没开根就输出」和「忘了跳过自己」；第二组能抓到「`ans` 初值用 INF 后没处理 0」——最近距离为 0 时应直接停。

**复杂度**：建树平均 `O(n log n)`（`nth_element`/随机选择每层线性）；单次查询随机数据上接近 `O(log n)`，最坏 `O(n)`；总期望 `O(n log n)`，空间 `O(n)`。

---

## 二、查询第 k 远（Code02_QueryKthFarthest）

**关键观察**：维护一个大小为 `qk` 的小根堆，堆顶是「当前第 `qk` 远里最差」的点；新点比堆顶更远就替换。题目规定**距离相同编号小的更远**，所以比较器在距离相等时把编号大的判为更差。K-D 树的估计函数换成「点到包围盒的**最大**距离」：矩形最远角。

**关键一步**：比较器写清平局规则，剪枝必须 `>=`。

```cpp
struct HeapCmp {
    bool operator()(const HeapNode& a, const HeapNode& b) const {
        if (a.d != b.d) return a.d > b.d;   // 距离小的在堆顶（先淘汰）
        return a.id < b.id;                 // 同距时编号大的更差，先淘汰
    }
};

long long guess(long long qx, long long qy, int i) {
    long long dx = max(abs(qx - xmin[i]), abs(qx - xmax[i]));
    long long dy = max(abs(qy - ymin[i]), abs(qy - ymax[i]));
    return dx * dx + dy * dy;
}
```

递归时先走 `guess` 大的一侧；剪枝条件是 `heap.size() < qk || guess >= heap.top().d`。`>=` 不能改成 `>`：同距但编号更小的点仍可能把堆顶挤掉。

**边界与易错**：

- 堆没满 `qk` 个时必须无脑递归，不能按堆顶剪。
- 每次查询前清空堆：`priority_queue` 没有 `clear()`，只能 `while (!heap.empty()) heap.pop();`。
- `qk <= 20`，堆很小；但距离平方用 `long long`，坐标差到 `2e9` 时平方和到 `4e18`。
- 多组查询之间 `ans` 不是全局量，靠堆维护，别复用上一问的堆。
- 输入点编号就是读入顺序 `1..n`，输出的是编号不是距离。

**自测**：三个点 `(1,1) (5,5) (2,2)`，查询点 `(0,0)`，`qk=1/2/3`，两份均输出 `2 / 3 / 1`。

```
2
3
1
```

距离分别是 `2 / 50 / 8`，第 1 远是 2 号，第 2 远是 3 号，第 3 远是 1 号。再测两个等距点 `(1,0) (0,1)`，`qk=1/2` 输出 `1 / 2`，验证「同距编号小的更远」。

**复杂度**：建树 `O(n log n)`；单次查询期望 `O(√n + qk log qk)`，最坏 `O(n)`；空间 `O(n + qk)`。

---

## 三、巧克力王国（Code03_ChocolateKingdom）

**关键观察**：查询是半平面 `a·x + b·y < c` 内的点权和。子树包围盒是矩形，线性函数在矩形上的最小/最大值只可能在四个角取到；而且 `a`、`b` 可能为负，不能想当然地拿 `xmin` 配 `a`。正确写法是把 `a*xmin`、`a*xmax` 都算出来取 min/max，`b` 同理再相加。

- 若矩形最小值 `>= c`：整块都不满足，返回 0；
- 若矩形最大值 `< c`：整块都满足，直接返回 `sum[i]`；
- 否则递归，最后加上当前点自己的贡献。

**关键一步**：负系数下的矩形最值。

```cpp
long long ax1 = xmin[i] * a, ax2 = xmax[i] * a;
long long by1 = ymin[i] * b, by2 = ymax[i] * b;
long long minv = min(ax1, ax2) + min(by1, by2);
long long maxv = max(ax1, ax2) + max(by1, by2);
if (minv >= c) return 0;
if (maxv < c) return sum[i];
long long ans = (a * x[i] + b * y[i] < c) ? v[i] : 0;
return ans + query(a, b, c, ls[i]) + query(a, b, c, rs[i]);
```

**边界与易错**：

- `a`、`b` 为负时，`minv` 可能来自 `xmax`，这是本题最容易写错的地方。
- `sum` 是点权和：`n=5e4`、`v` 到 `1e9` 时到 `5e13`，`long long`。
- 判断顺序必须先「整块不满足」再「整块满足」，否则会把空集当全集。
- 乘法的操作数要先转 `long long` 再乘，`int * int` 会先溢出。
- 点权 `v` 可以为负，不能用 0 当「没有贡献」的哨兵。

**自测**：三个点 `(1,1,1) (2,2,2) (3,3,3)`，查询 `(1,1,5) / (1,1,7) / (-1,0,0)`，两份均输出 `3 / 6 / 6`。

```
3
6
6
```

前两问是 `x+y<5` 与 `x+y<7`，分别取前两个和全部；第三问 `-x<0` 即 `x>0`，三个点全要。负系数用例：点 `(-5,-5,100) (2,-3,7) (9,9,500)`，查询 `(0,10,4) / (9,9,0) / (0,0,400) / (-10,0,-20) / (-10,0,-100)`，输出：

```
107
107
607
500
0
```

第三问全取 607；第四问 `-10x<-20` 即 `x>2`，只取 9 号点 500——如果仍拿 `xmin` 当最小值，会算出 50 并整块剪掉，答案变 0；第五问 `x>10` 无人满足。这组专门抓负系数下的矩形最值。

**复杂度**：建树 `O(n log n)`；单次查询期望 `O(√n)`，最坏 `O(n)`；总 `O((n+m)√n)` 量级，空间 `O(n)`。

---

## 四、简单的题（Code04_SimpleProblem）

**关键观察**：这是**动态**二维点集：`1 x y v` 在 `(x,y)` 加点权，`2 x1 y1 x2 y2` 查矩形内点权和，`3` 结束；所有参数都要异或上一次答案。普通 K-D 树插入会越来越偏，所以给了两条路：

1. **替罪羊重建**（`_1/_2`）：节点维护 `siz`，插入回溯时若 `ALPHA*siz[u] < max(siz[ls],siz[rs])` 就不平衡；记下**最靠近根**的不平衡点 `top`，插完把 `top` 子树先序拍平，再按 `topDimension` 重建，接回 `topFather`。`ALPHA=0.7`。
2. **二进制分组**（`_3/_4`）：`root[p]` 是一棵恰好 `2^p` 个点的 K-D 树。新点到来就像二进制进位：把已满的组全部拆掉，再把「后 `2^p` 个点」整体建一棵新树。查询时把 `p=0..18` 的答案累加。

**关键一步**：替罪羊的「覆盖 top」和分组的「进位」。

```cpp
// 替罪羊：回溯时不断覆盖，最后 top 是最靠近根的不平衡点
maintain(u);
if (!balance(u)) {
    top = u; topFather = fa; topSide = side; topDimension = dimension;
}
return u;

// 二进制分组：新点自己是一棵大小 1 的树，然后按 2 的幂进位
arr[cntkdt] = cntkdt;
int p = 0;
while (root[p] != 0) root[p++] = 0;
root[p] = build(cntkdt - (1 << p) + 1, cntkdt, 0);
```

**边界与易错**：

- 异或解码：先 `a ^= lastAns; b ^= lastAns; c ^= lastAns;`，查询还要 `d ^= lastAns`；`lastAns` 只在 `op==2` 时更新。
- 第一行 `n` 是棋盘大小，本题实际不用；操作以 `op=3` 结束。
- 替罪羊的 `top` 会被回溯路上每个不平衡点覆盖，**不能一发现就 return**，否则重构的是最深的小子树，摊还性质没了。
- 重构前 `dfs` 只收集节点、不清空原指针；`build` 会重新写 `ls/rs/fa`，旧结构自然废弃。
- 二进制分组的 `MAXP=19`（`2^18=262144` 覆盖 `2e5`）；`build` 的区间是 `[cnt-2^p+1, cnt]`，不是 `[1,2^p]`。
- 分组版查询要遍历所有 `root[p]`，空树返回 0；不要只查最大那棵。
- P4148 卡空间（约 20MB），Java 版过不去，C++ 版才稳。

**自测**：`2` 个点 `(1,1,2) (2,2,3)`，查询 `[1,1]-[3,3]` 得 5；用 `lastAns=5` 编码第二次查询 `4 4 7 7`，解码仍是 `[1,1]-[2,2]`，再得 5。四个版本均输出：

```
5
5
```

这个用例同时验了 XOR 链路和「矩形完全包含子树时直接返回 `sum`」。如果漏了 `d ^= lastAns`，第二次查询会变成 `[1,1]-[7,7]`，答案仍是 5，所以还要看代码里的解码顺序，不能只靠这组数据。

**复杂度**：替罪羊插入均摊 `O(log n)`（重构势能），查询期望 `O(√n)`；二进制分组插入摊还 `O(log² n)`（每层重建总量按 2 的幂递减），查询把各组合计仍是 `O(√n)` 量级；空间 `O(n)`。

---

## 五、k 维懒更新（Code05_KdtLazyTag）

**关键观察**：把线段树的懒标记搬到 K-D 树上。区域加 `[qx,qy]` 时对子树分三种情况：

- **完全在外**：任一维 `maxv < qx` 或 `qy < minv`，返回；
- **完全被覆盖**：每一维都 `qx <= minv && maxv <= qy`，给整棵子树打 `addTag`，同时 `val += v`、`sum += v*siz`；
- **部分相交**：先判当前中心点是否在区域内，再 `down` 下推标记，递归左右儿子，最后 `maintain`。

`k` 可以是 2 或 3，切维用 `(dimension+1)%k`；`dimension ^ 1` 只对二维成立，抄过来就错。

**关键一步**：懒标记的定义、下推，以及重建前必须 `down`。

```cpp
void lazy(int i, long long v) {
    if (i != 0) {
        val[i] += v;
        sum[i] += v * siz[i];
        addTag[i] += v;
    }
}

// 替罪羊重构：先 down，保证标记不跟着旧结构失踪
void dfs(int i) {
    if (i != 0) {
        down(i);
        arr[++treeSiz] = i;
        dfs(ls[i]);
        dfs(rs[i]);
    }
}
```

分组版合并大组时更直接：`while (root[p]) { dfs(root[p]); root[p++]=0; }`，`dfs` 只做 `down`，把所有标记推到叶子，再整体重建。

**边界与易错**：

- `minv[0][d]=INF`、`maxv[0][d]=-INF` 要对**每一维**都设，只设 `d=0` 会让空儿子污染 `maintain`。
- `sum[i] += v*siz[i]`，不是 `+= v`；`siz` 是子树点数。
- `addValue` / `querySum` 往下走之前必须 `down(i)`；重建 `dfs` 和分组 `dfs` 也必须 `down`。
- `pointIn(i)` 判的是中心点，判完再 `down`，顺序不能反。
- 插入路径上也要 `down(u)`，否则新点会绕过父节点的标记。
- 所有坐标、点权、答案都是 `long long`；XOR 解码用 `lastAns`，`lastAns` 只在查询后更新。
- 分组版 `root[p]` 只装 `2^p` 个点，区域加和查询都要遍历全部组。

**自测**：`k=2`，先插 `(1,1,5) (2,2,7)`，查 `[0,0]-[2,2]` 得 12；整体加 10 后再查单点 `(2,2)` 得 17；查全区域 `[0,0]-[3,3]` 得 32；再插 `(3,3,1)` 后查全区域得 33。四个版本输出一致：

```
12
17
32
33
```

第二组 `k=3`：插 `(1,1,1,2)`，查 `[0,0,0]-[1,1,1]` 得 2，查单点 `(2,2,2)` 得 0，四个版本均输出 `2 / 0`。这组能抓到「维度用 `^1` 写死」——k=3 时第三维根本没被切。

**复杂度**：建树/重构均摊 `O(log n)`（替罪羊）或 `O(log² n)`（分组）；单次区域加/查期望 `O(n^(1-1/k))`，二维约 `O(√n)`，三维约 `O(n^(2/3))`；空间 `O(n)`。

---

## 六、天使玩偶（Code06_AngelDoll）

**关键观察**：和最近点对同构，只是距离从欧氏平方换成曼哈顿距离，且点会动态插入。K-D 树每个节点维护包围盒，查询点到子树的曼哈顿下界 = 到矩形在每一维上的缺口之和：

```cpp
int dx = qx < xmin[i] ? xmin[i] - qx : (qx > xmax[i] ? qx - xmax[i] : 0);
int dy = qy < ymin[i] ? ymin[i] - qy : (qy > ymax[i] ? qy - ymax[i] : 0);
return dx + dy;
```

插入走替罪羊：`ALPHA=0.7`，失衡就拍平整棵子树重建。查询时先更新当前点，再按 `guess` 小的一侧优先递归，只有 `guess < queryAns` 才进。

**关键一步**：允许查询点与已有点重合，答案是 0。

```cpp
void updateAns(int qx, int qy, int i) {
    if (i == 0) return;
    queryAns = min(queryAns, abs(qx - x[i]) + abs(qy - y[i]));
    int gl = guess(qx, qy, ls[i]), gr = guess(qx, qy, rs[i]);
    if (gl < gr) {
        if (gl < queryAns) updateAns(qx, qy, ls[i]);
        if (gr < queryAns) updateAns(qx, qy, rs[i]);
    } else {
        if (gr < queryAns) updateAns(qx, qy, rs[i]);
        if (gl < queryAns) updateAns(qx, qy, ls[i]);
    }
}
```

**边界与易错**：

- 本题**不排除查询点自己**：如果查询坐标已经有点，答案就是 0，不能写 `qi != i`。
- `MAXN=1000001`（`n+m` 的总点数），开小会越界；数组放静态区。
- `queryAns` 每次查询前重置为 `INF`；`INF` 用 `1<<30`，曼哈顿距离最大约 `2e6`。
- 剪枝用严格 `< queryAns`；`guess` 用 `int` 够，但坐标差不要先做 `int` 溢出。
- 动态插入的替罪羊重构与 Code04 同一套，不要重复维护 `siz` 之外的域。

**自测**：两点 `(0,0) (5,5)`，操作 `2 1 1 / 1 3 0 / 2 1 1`，两份均输出 `2 / 2`。

```
2
2
```

`(1,1)` 到 `(0,0)` 的曼哈顿距离是 2；插入 `(3,0)` 后最近仍是 2。能抓到「查询点自己参与时返回 0」——如果把插入点当成查询点，第二问会变 0。

**复杂度**：插入均摊 `O(log n)`，查询期望 `O(√n)`、最坏 `O(n)`；总 `O(m√n)` 量级，空间 `O(n+m)`。

---

## 七、三维偏序（Code07_3DPartialOrder）

**关键观察**：正解是 CDQ 分治，这里用 K-D 树练手。先按第一维 `a` 排序，K-D 树只建在 `(b,c)` 上；然后**按 `a` 分组**：同一组先全部插入，再全部查询。这样树里永远只有 `a <= 当前 a` 的点，同组内的点也能互相计入。

查询是二维前缀计数：`bmin > qb || cmin > qc` 整块剪掉；`bmax <= qb && cmax <= qc` 整块返回 `siz`；否则判当前点再递归。返回值包含自己，所以 `f(i)=query(...) - 1`。

**关键一步**：同组先插完再查，这一条错了，重复 `a` 的点会互相漏算。

```cpp
for (int l = 1, r = 1; l <= n; l = ++r) {
    while (r + 1 <= n && abc[r + 1].a == abc[l].a) r++;
    for (int i = l; i <= r; i++) add(abc[i].b, abc[i].c);
    for (int i = l; i <= r; i++) {
        int fi = query(abc[i].b, abc[i].c, root) - 1;
        ans[fi]++;
    }
}
```

**边界与易错**：

- 必须整组先插再查；边插边查会让同组中先查的点漏掉后插的同伴。
- `-1` 不能忘：树里包含自己。
- `siz[i] = siz[ls] + siz[rs] + 1`，查询整块返回的是 `siz` 不是 `sum`。
- 排序后同 `a` 的组要按 `b,c` 有序；`ACmp` 用 `a,b,c` 三级比较。
- 这解法最坏 `O(n√n)`，P3810 的正解是 `O(n log²n)` 的 CDQ；大数据下可能 TLE，只作演示。
- Java 版在本题数据上过不去，C++ 也需要注意常数和空间。

**自测**：`n=3` 的三元组 `(1,1,1) (2,2,2) (1,1,2)`，两份均输出 `1 / 1 / 1`（`f=0,1,2` 各一个）。再测重复：`(1,1,1) (1,1,1) (1,1,2) (2,2,2)`，输出：

```
0
2
1
1
```

两个 `(1,1,1)` 各有 `f=1`（对方 ≤ 自己，自己不算），`(1,1,2)` 的 `f=2`，`(2,2,2)` 的 `f=3`，所以 `ans[1]=2, ans[2]=1, ans[3]=1`。这组能抓到「同组先查后插」——那样两个重复点都会少算对方。

**复杂度**：排序 `O(n log n)`；插入均摊 `O(log n)`；每次查询期望 `O(√n)`；总 `O(n√n)` 量级，空间 `O(n)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类内静态数组 | 全部塞进同名 `struct`，用 `inline static` 成员；`#ifndef NO_MAIN` 包住 `main`，多份文件可以一起 include |
| 建树取中位数 | Java 手写 `randSelect` 三路划分（等于基准的聚中间）；`_2/_4` 用 `std::nth_element`，比较器是带 `dimension` 的 `Cmp` |
| 随机数 | `Math.random()` → `mt19937`；`mt19937 rng{seed}` 用花括号，避免 most vexing parse |
| 大数组 | 坐标/点权/答案用 `long long`；`MAXT`、`MAXN` 全部静态，不放栈上 |
| 堆 | `priority_queue` 没有 `clear()`，多组查询要循环 `pop()`；比较器写成 `operator()` 的 `struct` |
| 符号比较 | `heap.size() < qk` 在 `-Wall` 下会报 signed/unsigned，统一加 `(int)` |
| 维度切换 | 二维用 `dimension ^ 1`，k 维必须 `(dimension + 1) % k` |
| 递归 | 建树深度等于树高；替罪羊 `ALPHA=0.7` 时高度约 `log(n)/log(1/0.7)`，一般不用改迭代 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：18 个文件统一 `g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456`，本次 **0 error、0 warning**。
- 运行：每题所有版本喂同一组输入，输出逐行一致；共 10 组手工用例（含 XOR 编码、重复点、负系数、k=3），全部通过。
- 逐题实跑结果：
  - P1429：`1.0000`；重合点 `0.0000`
  - P2093：`2 / 3 / 1`；等距 `1 / 2`
  - P4475：`3 / 6 / 6`；负系数 `107 / 107 / 607 / 500 / 0`
  - P4148：四个版本均 `5 / 5`
  - P14312：四个版本均 `12 / 17 / 32 / 33`；k=3 均 `2 / 0`
  - P4169：`2 / 2`
  - P3810：`1 / 1 / 1`；重复点 `0 / 2 / 1 / 1`
- 待核实：以上都是小数据手工构造，未对原题大数据做压力测试；P3810 的 K-D 树解法在 `n=1e5` 下是否 TLE 未实测，按复杂度判断不如 CDQ。

</details>
