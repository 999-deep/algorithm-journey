# 114【扩展】线段树专题5-开点线段树、区间最值和历史最值

> 视频：[算法讲解114（B站 · 左程云）](https://www.bilibili.com/video/BV1HK421a75t)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树状数组、线段树、倍增 ST 表，A 组国赛用得上，机试基本不考

**本集解决什么**：两条主线。第一条是**开点（动态开点）线段树**：值域大得建不起树时，不预分配，走到哪儿才申请到哪儿，用 `left[]`/`right[]` 现记孩子编号。第二条是**吉如一线段树（Segment Tree Beats）**：线段树要支持「区间 `chmin` / `chmax`」这种**不是所有元素一起变**的修改，靠「最大值、最大值个数、严格次大值」三件套把修改剪下去，再用势能分析说明它够快；再往上叠「区间加」「历史最值」，把懒标记拆成「最大值那批的增量」和「其他值的增量」。

**先学什么**：PPT 第 1 页标注的前置原话是「**讲解110 - 线段树原理和代码详解   讲解111 - 线段树特别修改操作的势能分析，题目3、题目4**」，即 [110 线段树原理和代码详解](../notes/class110.html) 与 [111 线段树的特别修改](../notes/class111.html)（题目 3、题目 4 是势能分析的入门题）。PPT 第 6 页又补了一句「**学前建议：先理解讲解111 - 线段树的特别修改，这一节的题目3、题目4，势能分析入门题目**」。本节是「线段树专题」第 5 讲：110 原理 → 111 离散化/二分搜索/特别修改 → 112 维护更多类型信息 → 113 区间合并 → **114 开点线段树/区间最值与历史最值（本节）** → 115 线段树与扫描线。

## 题目目录

- [开点线段树：不预先建满](#p1)
- [Code01：动态开点线段树（洛谷 P2781）](#p2)
- [Code02：统计区间中的整数数目（LeetCode 2276）](#p3)
- [Code03：线段树的区间最值操作（吉如一线段树）](#p4)
- [Code04：区间加 + 区间最值操作](#p5)
- [Code05：区间最值和历史最值（洛谷 P6242）](#p6)
- [Code06：最假女选手（LOJ #6565 / 洛谷 P10639）](#p7)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_DynamicSegmentTree.cpp](../cpp/class114/Code01_DynamicSegmentTree.cpp) | [P2781 动态开点线段树](https://www.luogu.com.cn/problem/P2781) | ACM |
| [Code02_CountIntervals.cpp](../cpp/class114/Code02_CountIntervals.cpp) | [LeetCode 2276 统计区间中的整数数目](https://leetcode.cn/problems/count-integers-in-intervals/) | LeetCode（类接口） |
| [Code03_SegmentTreeSetminQueryMaxSum1.cpp](../cpp/class114/Code03_SegmentTreeSetminQueryMaxSum1.cpp) / [..2.cpp](../cpp/class114/Code03_SegmentTreeSetminQueryMaxSum2.cpp) | 课上题目 3 / [HDU 5306 Gorgeous Sequence](https://acm.hdu.edu.cn/showproblem.php?pid=5306) | 对数器版 / ACM |
| [Code04_SegmentTreeAddSetminQueryMaxSum.cpp](../cpp/class114/Code04_SegmentTreeAddSetminQueryMaxSum.cpp) | 课上题目 4（无对应题号） | 对数器版 |
| [Code05_MaximumMinimumHistory1.cpp](../cpp/class114/Code05_MaximumMinimumHistory1.cpp) / [..2.cpp](../cpp/class114/Code05_MaximumMinimumHistory2.cpp) | [P6242 【模板】线段树 3](https://www.luogu.com.cn/problem/P6242) | ACM；Java 直译版 / 原作者手写 C++ 版 |
| [Code06_FakestPlayer1.cpp](../cpp/class114/Code06_FakestPlayer1.cpp) / [..2.cpp](../cpp/class114/Code06_FakestPlayer2.cpp) | [LOJ #6565](https://loj.ac/p/6565) / [P10639 最假女选手](https://www.luogu.com.cn/problem/P10639) | ACM；Java 直译版 / 原作者手写 C++ 版 |
| [tests.cpp](../cpp/class114/tests.cpp) | — | `#define NO_MAIN` 后 include 全部 9 个，含独立暴力与两版交叉比对 |

---

## 一、开点线段树：不预先建满

**关键观察**：题 1 的值域是 `1 ≤ n ≤ 10^9`，可操作次数只有 `m ≤ 10^3`。按老办法开 `4n` 个节点要 40 亿，建不起来——但**真正会被碰到的区间只有 O(m log n) 个**。开点线段树（动态开点）就是：一开始只有根节点（编号 1），只有「确定非要往某一边走」的时候，才 `left[i] = ++cnt` 现场申请一个编号。PPT 原话：「**可以支持很大的范围，一开始不为每个范围都分配空间；当真的需要开辟左侧、右侧的空间时，再临时申请；父范围的空间编号 i，利用 cnt 自增给左右两侧申请的空间，记录在 left[i] 和 right[i] 里；除此之外和线段树再无区别**」。

**为什么按这几版演进**：PPT 把适用范围说得很直白——「需要支持的范围很大，但实际操作数量并不大，此时用开点线段树试试，俗称**莽一把**，使用空间约等于：**操作数量 × 树高 × 2**」。它的劣势也在 PPT 里：「常数时间不好，相比其他方法还是比较浪费空间」「大多数情况下都可以被其他方式替代，比如离散化、有序表结构（平衡树）、堆结构等等」；真正不可替代的用法是**线段树的合并与分裂**（和树链剖分绑在一起，属于【挺难】）。所以本集只拿它打两枪：一道值域 1e9 的区间加，一道值域 1e9 的区间置 1 计数。

**状态与不变量**：`cnt` 是已分配的节点个数（编号 1..cnt），`left[i] == 0` 表示左孩子还没被申请过。不变量：**没申请过的孩子，对应的那一段在原题里一定是「初始值」**（题 1 是 0，题 2 是「没有 1」）。

**关键一步**：申请必须放在「不得不走这一边」的分支里，而不是进函数就申请：

```cpp
down(i, ln, rn);                  // 先把懒标记发下去
if (jobl <= mid) {
    if (left_[i] == 0) left_[i] = ++cnt;   // 只在这时才开
    add(jobl, jobr, jobv, l, mid, left_[i]);
}
```

查询同理，`if (left_[i] != 0)` 才递归——否则会顺着 0 号节点把整棵树写坏。

**边界与易错**：①空间开多少：`LIMIT = 80001`（题 1，`m ≤ 1e3`、树高约 30、每次操作至多新开两个节点，余量很足），`LIMIT = 700001`（题 2，值域 1e9、操作 1e5 次）；②**多轮调用要复位**：题 2 在 LeetCode 上是「每个测试用例 new 一个对象」，C++ 版没有构造器帮你清，题 1 因此提供了 `clear()`，对拍时每次都要 `clear()` + `cnt = 1`；③`sum` 必须 `long long`（题 1 的 v 和次数都能把 int 打爆）；④PPT 提醒：「测试通过的标准稍严，开点线段树很容易被卡，不过只有比赛才可能会卡，笔试一般不会卡」。

**自测**：见下面两题。

**复杂度**：单次操作 O(log n)，空间 O(m log n)（节点数 ≈ 操作数 × 树高 × 2）。相对地，普通线段树是 O(n) 时间建树 + O(4n) 空间。

---

## 二、Code01：动态开点线段树（洛谷 P2781）

**关键观察**：值域 `1 ≤ n ≤ 10^9`、操作 `1 ≤ m ≤ 10^3`，两种操作：区间加 `v`、查区间和。标准开点线段树 + 普通懒标记（`addv`），每个节点存 `sum`（区间和，`long long`）与 `addv`（待下发的加量）。

**状态与不变量**：`left_[]`/`right_[]` 是孩子编号，`0` 表示未申请；`sum[i]` 只统计已申请部分，未申请的段隐含全 0。`down` 只在 `addv[i] != 0` 时动作，并且**先申请孩子再下发**。

**关键一步**：

```cpp
static void lazy(int i, long long v, int n) { sum[i] += v * n; addv[i] += v; }
static void down(int i, int ln, int rn) {
    if (addv[i] != 0) {
        if (left_[i] == 0) left_[i] = ++cnt;
        if (right_[i] == 0) right_[i] = ++cnt;
        lazy(left_[i], addv[i], ln);
        lazy(right_[i], addv[i], rn);
        addv[i] = 0;
    }
}
```

注意 `down` 里是**无条件申请两个孩子**（因为懒标记要同时发下去），这跟查询路径上的「用到才申请」是两种场合，不要混。

**边界与易错**：①`n` 会到 1e9，但区间长度 `n` 要按 `long long` 传，`v * n` 在 int 上会溢出；②查询命中的段如果孩子从未申请，说明那一段从建树到现在一直是 0，直接跳过、不递归；③`cnt` 是每轮重置的（`clear()` 后 `cnt = 1`，根固定是 1 号）；④根节点本身也要在 `main` 里「当作已申请」。

**自测**（本次已运行）：

```
输入：
5 4
1 1 3 3      -> 区间 [1,3] 各 +3，数组变 3 3 3 0 0
2 1 5        -> 9
1 2 4 2      -> 数组变 3 5 5 2 0
2 3 5        -> 7
```

能抓到：`down` 里「先申请再 lazy」写反（会往 0 号节点写数据）；`sum` 用 int（大数据会错，本题不会，但移植到别的题会）。

**复杂度**：O(m log n) 时间，O(m log n) 空间。

---

## 三、Code02：统计区间中的整数数目（LeetCode 2276）

**关键观察**：值域 `1 ~ 10^9`，`add(l, r)` 把区间置 1，`count()` 返回全局 1 的个数，总共 10^5 次调用。PPT 特意点出「**本题特殊之处在于，无需建立懒更新机制**」。两个原因：① 只有「置 1」没有「置 0」，一个位置一旦变成 1 就永远是 1；② 查询永远查整个范围，只需要根节点的 `sum`。

**状态与不变量**：`sum[i]` 表示这段里 1 的个数。不变量：**`sum[i] == r - l + 1` 等价于「这段已经全 1，以后不会再变」**，于是它可以同时当剪枝条件和懒标记——不用另开 `lazy` 数组。

**关键一步**：

```cpp
static void setOne(int jobl, int jobr, int l, int r, int i) {
    if (sum[i] == r - l + 1) return;              // 已经全 1，直接走
    if (jobl <= l && r <= jobr) {
        sum[i] = r - l + 1;
    } else {
        int mid = (l + r) >> 1;
        if (left_[i] == 0) left_[i] = ++cnt;
        if (right_[i] == 0) right_[i] = ++cnt;
        if (jobl <= mid) setOne(jobl, jobr, l, mid, left_[i]);
        if (jobr > mid) setOne(jobl, jobr, mid + 1, r, right_[i]);
        sum[i] = sum[left_[i]] + sum[right_[i]];   // 这就是 up
    }
}
```

**边界与易错**：①`n` 是**值域上界** 10^9，不是数组长度，`LIMIT` 按「操作次数 × 树高 × 2」给到 `700001`；②LeetCode 每次 `new` 一个 `CountIntervals`，C++ 版把 `cnt` 复位成 1、`n` 固定 10^9，本地跑时要注意每个用例之间复位；③`sum` 虽然最大 1e9 也放得下 int，但接 `count()` 返回值时别用 short/char 之类；④区间置 1 只需要 `up`，不需要 `down`（没有需要下发的历史状态）。

**自测**（本次已运行，本地 `main` 读 `q`，`1 l r` 表示 add、`2` 表示 count）：

```
输入：
6
1 1 3   -> count = 3
2
1 2 5   -> count = 5
2
1 4 4   -> count = 5（4 已经在里面了）
2
```

能抓到：`sum[i] == r-l+1` 剪枝漏写时，`add` 会一直往下递归到叶子（复杂度退化成 O(区间长度)）；未申请孩子当成「有值」会算错和。

**复杂度**：单次 `add` 均摊 O(log n)（全 1 段被剪掉），空间 O(操作数 × log 值域)。

---

## 四、Code03：线段树的区间最值操作（吉如一线段树）

**关键观察**：题目要求支持「`arr[l..r]` 每个数变成 `min(v, x)`」——一次修改只影响段内**大于 x 的那部分**，所以普通懒标记没法打（它会让整段一起变）。吉如一的做法是给每个节点加两件信息：`maxv`（最大值）、`cnt`（最大值个数）、`sem`（**严格**次大值）。于是「chmin 到 x」这件事只有三种情况：`x >= maxv` → 什么都不用做；`sem < x < maxv` → **只有最大值那一批被改**，可以整段懒更新（`maxv = x`，`sum -= (maxv - x) * cnt`）；否则（`x <= sem`）压不住，只能往下递归。这就是所谓「三件套剪枝」。PPT 原话：「**核心剪枝策略：最大值、最大值个数、严格次大值的配合**」「**时间复杂度分析：标签回收模型 + 势能分析**」「发明者**吉如一**，也叫吉如一线段树」。注意这里的 `maxv` **既是查询信息也是懒更新信息**（源码注释原话）。

**为什么按这几版演进**：两版是同一份逻辑的两种宿主。1 号是**对数器版**：`n ≤ 2000`、值域 ±5000、自带 1e6 次随机对拍的 `main`，`LOWEST = -100001`，方便验证；2 号是 **HDU 5306 提交版**：`n, m ≤ 10^6`，值域非负所以 `LOWEST = -1`，而且**不在 `main` 里存原始数组**——`build` 时直接从输入流读出叶子，源码注释的理由是「本题空间非常极限，先生成原始数组再 build 会超限」。

**状态与不变量**：`maxv[i]` 段内最大值、`cnt[i]` 最大值个数、`sem[i]` **严格**次大值（段内全相等时是哨兵 `LOWEST`）、`sum[i]` 区间和（`long long`）。不变量：`sem[i] < maxv[i]`，且 `x <= sem` 时一定不能用懒更新压。

**关键一步**：

```cpp
static void lazy(int i, int v) {                 // 只对「最大值那一批」生效
    if (v < maxv[i]) { sum[i] -= (long long)(maxv[i] - v) * cnt[i]; maxv[i] = v; }
}
static void setMin(int jobl, int jobr, int jobv, int l, int r, int i) {
    if (jobv >= maxv[i]) return;                              // 压不动
    if (jobl <= l && r <= jobr && sem[i] < jobv) lazy(i, jobv); // 三件套放行
    else { down(i); ...递归...; up(i); }
}
static void down(int i) { lazy(i << 1, maxv[i]); lazy(i << 1 | 1, maxv[i]); }
```

`up` 里 `sem` 的三种情况（左大 / 右大 / 相等）都要写对：相等时 `sem = max(sem[左], sem[右])`，`cnt` 相加。

**边界与易错**：①**哨兵必须和值域匹配**，这是本集最坑的一处：如果 `LOWEST` 取 `-1` 而值可以更小，叶子节点上 `jobv >= maxv[i]` 可能永远不成立、`sem[i] < jobv` 也不成立，就一路 `down` 下去——死递归。所以：对数器版（值域 ±5000）用 `-100001`，HDU 版（值域非负）用 `-1`，更大的值域用 `LLONG_MIN`；②`MAXN` 是数组维度，合法上限是 `MAXN - 1`（`n = MAXN` 会越界）；③`cnt` 用 int 就够（≤ n），`sum` 必须 64 位；④HDU 版 `build` 读流，所以**每组数据都要重新读 n 个叶子**，不能复用上一组。

**自测**（本次已运行，HDU 5306 格式：`T` 组，每组 `n m` + 数组 + `m` 行操作，`0 x y t` 是 chmin、`1 x y` 求 max、`2 x y` 求和）：

```
输入：
1
5 7
1 2 3 4 5
1 1 5        -> 5
2 1 5        -> 15
0 1 5 3      -> 数组变 1 2 3 3 3
2 1 5        -> 12
1 1 5        -> 3
0 2 4 2      -> 数组变 1 2 2 2 3
2 1 3        -> 5
```

能抓到：只维护 `maxv` 不维护 `sem`（`x` 卡在次大值和最大值之间时会整段错误地压平）；哨兵取值不匹配（换小值域数据就死循环）。

**复杂度**：势能分析给出**总** O((n + m) log n)，单次均摊 O(log n)；空间 O(n)。

---

## 五、Code04：区间加 + 区间最值操作

**关键观察**：在上一题基础上加「区间加」。`add` 会让整段一起抬高，`chmin` 只削弱最大值那一批——两种修改的「作用对象」不同，所以懒标记必须拆成两个：`maxAdd`（最大值那一批要加的量）与 `otherAdd`（其他值要加的量）。为什么两个就够？因为段内的值只分「等于最大值」和「小于最大值」两类，任何一次操作都只可能对这两类分别产生一个统一增量。PPT 原话：「**每个数字都增加的范围修改操作发生后，setMin 暴力执行的势能增加多少？增加幅度不超过 (log n) 平方规模，这个量很小**」「`setMin` 的懒更新只会削弱最大值，需要实现 `setMinLazy` 函数；`add` 的懒更新会增加所有数字的值，需要实现 `addLazy` 函数」，并给了个代码层小优化：「可以只实现一个 `lazy` 函数，设计**最大值增加幅度、其他值增加幅度**两个入参即可」——C++ 版就是后者。

**状态与不变量**：`maxv`、`cnt`、`sem`、`sum` 同上一题；再加 `maxAdd`、`otherAdd`。不变量：`maxAdd[i]` 只作用于「当前最大值那一批」，`otherAdd[i]` 作用于其余；`sem` 收到 `otherAdd` 时要跟着加，而收到 `maxAdd` 时**不加**（次大值不属于最大值那一批）。

**关键一步**：`down` 里判断「孩子的最大值是不是父亲懒更新之前的那一批」，**必须比较两个孩子的 `maxv`，不能读父亲的 `maxv`**：

```cpp
static void down(int i, int ln, int rn) {
    long long tmp = max(maxv[i << 1], maxv[i << 1 | 1]);   // 不能写 maxv[i]
    if (maxv[i << 1] == tmp) lazy(i << 1, ln, maxAdd[i], otherAdd[i]);
    else                     lazy(i << 1, ln, otherAdd[i], otherAdd[i]);
    if (maxv[i << 1 | 1] == tmp) lazy(i << 1 | 1, rn, maxAdd[i], otherAdd[i]);
    else                         lazy(i << 1 | 1, rn, otherAdd[i], otherAdd[i]);
    maxAdd[i] = otherAdd[i] = 0;
}
```

原因（源码注释原话）：「**不能写 `max[i]`，因为父亲 `max` 可能已被懒更新改过，要的是懒更新之前的最大值**」。同一个道理也解释了 `add` 命中整段时为什么是 `lazy(i, len, v, v)`，而 `setMin` 命中整段时是 `lazy(i, len, jobv - maxv[i], 0)`。

**边界与易错**：①`lazy` 里 `sem[i] += sem[i] == LOWEST ? 0 : otherAddv`——哨兵不能参与加法，否则 `LLONG_MIN` 会溢出；②`sum[i] += maxAddv * cnt[i] + otherAddv * (n - cnt[i])`，`n` 要用 `long long` 乘；③`setMin` 的剪枝是 `jobv >= maxv[i]` 直接返回，`jobv <= sem[i]` 时只能递归，别再套一层懒更新；④本题（课上题目 4）**没有官方题号**，PPT 只给了操作定义，验证只能靠 `tests.cpp` 的对拍。

**自测**：本题 `main` 是内置对数器（`n = 2000`、值域 ±5000、1e6 次随机操作），跑起来只输出两行（见文末记录，1.29 s）。真正能抓错的是 `tests.cpp` 里的 `[ok] Code04 small` 与 `[ok] Code04 n=500000` 两组：小数据抓 `down` 里 `tmp` 写错，大数据抓 64 位溢出。

**复杂度**：加了 `add` 之后均摊 O((n + m) log² n)（PPT 的「(log n) 平方」），空间 O(n)。

---

## 六、Code05：区间最值和历史最值（洛谷 P6242）

**关键观察**：操作是「区间加 / 区间 chmin / 求和 / 求最大值 / 求**历史**最大值」，其中历史最大值指「每个位置在**所有时刻**取过的最大值」。前四个量在 Code04 里都有了，历史最大值要在懒标记里再带一层：`maxHistory`（区间历史最大）、`maxAddTop`（最大值那批「增量」的历史最大前缀和）、`otherAddTop`（其他值那批增量同）。直观理解：一个位置的历史最大 = 它被施加过的所有增量的**最大前缀和**——所以「历史最值」本质是在懒标记上加一个「前缀和的历史最大」。

**为什么按这几版演进**：1 号是 Java 直译版，自带 `FastReader`（byte 缓冲、`nextInt` 支持负数），适合大输入；2 号是原 `.java` 文件里**被整段注释掉的作者手写 C++ 版**，启用后按本仓库惯例套了同名 struct，用 `cin/cout` 读入。两版逻辑完全一致，`tests.cpp` 里逐操作交叉比对（`[ok] Code05 cross`）。留着 2 号的价值是：能看到作者自己写 C++ 时的命名与风格，且它证明「两套独立实现给出同一答案」。

**状态与不变量**：`sum`、`maxv`、`cnt`、`sem`、`maxHistory` + 四个标记 `maxAdd`、`otherAdd`、`maxAddTop`、`otherAddTop`。不变量：`maxHistory[i] >= maxv[i]`，且历史量只在懒更新里「被推高」，从不回退。

**关键一步**：**先更新历史量，再更新当前量**，顺序反了就漏掉「这一发增量本身」：

```cpp
static void lazy(int i, int n, long long maxAddv, long long otherAddv, long long maxUpv, long long otherUpv) {
    maxHistory[i] = max(maxHistory[i], maxv[i] + maxUpv);          // 用旧的 maxv
    maxAddTop[i]  = max(maxAddTop[i],  maxAdd[i] + maxUpv);
    otherAddTop[i]= max(otherAddTop[i], otherAdd[i] + otherUpv);
    sum[i] += maxAddv * cnt[i] + otherAddv * (n - cnt[i]);
    maxv[i] += maxAddv;
    sem[i] += sem[i] == LOWEST ? 0 : otherAddv;
    maxAdd[i] += maxAddv;
    otherAdd[i] += otherAddv;
}
```

`down` 的结构和 Code04 完全一样（比较两个孩子 `maxv` 得到 `tmp`，再决定给孩子传「(maxAdd, otherAdd)」还是「(otherAdd, otherAdd)」，同时把 top 量按同一套规则传下去），最后四个标记清零。

**边界与易错**：①`1 ≤ n, m ≤ 5 × 10^5`，数组要开到 `500001`，`MAXN << 2` 就是 200 万量级，别再多乘；②`maxHistory` 的初值 = 该位置原值（`build` 里叶子三个量都给 `arr[l]`）；③查询（求和/最大值/历史最大值）**都要先 `down`**，否则读到的可能是没下发的旧值；④`sum` 用 `long long`（5e5 个数、每次加 1e9 级，能到 5e14）；⑤`LOWEST = LLONG_MIN` 只用于比较，不要拿去加减。

**自测**（本次已运行）：

```
输入：
5 10
1 2 3 4 5
1 1 5 2      -> 数组 3 4 5 6 7，B 同步 3 4 5 6 7
3 1 5        -> 25
2 1 4 4      -> chmin 4：3 4 4 4 7；B 仍 3 4 5 6 7
4 1 5        -> 7
5 1 4        -> 6    (B[1..4] 的历史最大)
1 3 5 -10    -> 3 4 -6 -6 -3
3 1 5        -> -8
5 1 5        -> 7    (历史最大还是 7)
4 1 5        -> 4
2 1 5 0      -> 0 0 -6 -6 -3
3 1 5        -> -15
```

能抓到：`lazy` 里历史量在当前量之后更新（`5 1 4` 会输出 5 而不是 6）；四个标记漏清一个（后续操作会重复叠加）。**交叉验证**：`Code05_MaximumMinimumHistory2`（作者手写 C++ 版）对同一输入输出逐行相同（本次已运行）。

**复杂度**：均摊 O((n + m) log² n)，空间 O(n)。

---

## 七、Code06：最假女选手（LOJ #6565 / 洛谷 P10639）

**关键观察**：这是「区间加 + `chmax` + `chmin` + 求和 + 求最大 + 求最小」六合一，`n, m ≤ 5 × 10^5`。`chmin` 要最大侧三件套（`maxv`、`cntMax`、`sem`），`chmax` 要**最小侧**三件套（`minv`、`cntMin`、`sim`），两边各一套剪枝；区间加用**一个** `addTag` 就够。PPT 里没有这道题（课上没讲），它是同一模型的加长版：源码注释说「如果理解了题目5，完全可以看懂如下代码」。

**为什么按这几版演进**：1 号是 Java 直译（`max`/`min` 撞名 → `maxv`/`minv`，`INF = 1000000001`），2 号是注释掉的作者手写 C++ 版启用（`cin/cout`、`using ll = long long`）。同样由 `tests.cpp` 的 `[ok] Code06 cross` 交叉比对。

**状态与不变量**：`sum`（`long long`）、`maxv/cntMax/sem`、`minv/cntMin/sim`、`addTag`。不变量：`sem < maxv`、`sim > minv`；`minv <= maxv`，只有当 `minv == maxv`（段内全相等）时两侧才共用同一批元素。

**关键一步**：`chmin` 的懒更新**同时要维护最小侧的哨兵**，`chmax` 对称：

```cpp
static void lazySetMin(int i, int v) {          // 前提：sem < v < maxv
    sum[i] += 1LL * (v - maxv[i]) * cntMax[i];
    if (minv[i] == maxv[i]) minv[i] = v;        // 全相等：最小侧跟着变
    else if (sim[i] == maxv[i]) sim[i] = v;     // 次小值正卡在最大值上
    maxv[i] = v;
}
```

`down` 的顺序是：先 `addTag` 下发（两侧都 `lazyAdd`），再**往两个方向各收紧一次**：

```cpp
if (maxv[i << 1] > maxv[i]) lazySetMin(i << 1, maxv[i]);
if (minv[i << 1] < minv[i]) lazySetMax(i << 1, minv[i]);
// 右孩子同样两条
```

**边界与易错**：①`sum` 到 5e5 × 1e9 = 5e14，必须 `long long`；②`INF` 取 1e9 + 1：要比任何可能的值大，但又不能大到「加上若干次 ±1e6 的 add 后溢出 int」；③`sem`/`sim` 的哨兵 `-INF`/`+INF` 参与加法要跳过（`sem == -INF ? 0 : v`）；④`lazySetMin` 的第二、三行容易漏——漏了之后 `chmin` 再 `chmax` 会算错；⑤`down` 里两个方向的收紧都要做，只做一侧时「先 chmax 再 chmin」的数据会错。

**自测**（本次已运行，操作 `1` 加 / `2` chmax / `3` chmin / `4` 和 / `5` max / `6` min）：

```
输入：
5
1 2 3 4 5
9
2 1 5 3      -> chmax 3：3 3 3 4 5
3 1 5 4      -> chmin 4：3 3 3 4 4
4 1 5        -> 17
5 1 5        -> 4
6 1 5        -> 3
1 2 4 10     -> 3 13 13 14 4
5 1 5        -> 14
6 1 5        -> 3
4 1 5        -> 47
```

能抓到：`lazySetMin` 漏维护 `minv/sim`（第 6 行之后 `6 1 5` 会输出 4 而不是 3）；`down` 只收紧一侧（第 2 行之后 `3 1 5` 会把最小值也压错）。

**复杂度**：均摊 O((n + m) log² n)，空间 O(n)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 成员与方法同名 | Java 原版字段叫 `max`/`min`/`add`/`left`/`right`，和同名方法冲突，`max`/`min` 还撞 `std::max`；C++ 版改 `maxv`/`minv`/`addv`/`left_`/`right_`，逻辑不变 |
| `long` 的宽度 | **Windows 上 `long` 是 32 位**，Java 的 `long` 必须换 `long long`，`Long.MIN_VALUE` → `LLONG_MIN`（`LLONG_MAX` 同理） |
| 静态数组 | `static int[] a = new int[MAXN << 2]` → struct 里 `inline static int a[MAXN << 2]`；`static const int MAXN = 500001` 可直接当数组维度 |
| 构造器 vs 显式复位 | LeetCode 那种「每次 new 一个对象」的写法在 C++ 里没有构造器帮忙清数组：Code01 提供 `clear()`，Code02 要手工把 `cnt` 复位成 1，对拍时每组都要做 |
| 输入效率 | Java 手写 `FastReader`（byte 缓冲 + `nextInt` 支持负数）→ C++ `ios::sync_with_stdio(false); cin.tie(nullptr);` 或 `scanf`；HDU 版 `build` 直接从流里读叶子以省内存 |
| 对数器 | Java `Math.random()` → C++ `mt19937_64` + 固定种子（本仓库固定 20251211），保证失败可复现 |
| 编译 | 需 C++17（`inline static` 成员 + `LLONG_MIN`），统一 `-std=c++17 -O2 -Wall` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

编译环境：`..\toolchain\w64devkit\bin\g++.exe`（GCC 16.2），`-std=c++17 -O2 -Wall`。编译前先设临时目录：

```powershell
$env:TMP="$PWD\tmpdir\tmp"
```

9 个实现文件逐个编译，退出码均 0，无任何 warning：

```
BUILD Code01_DynamicSegmentTree exit=0
BUILD Code02_CountIntervals exit=0
BUILD Code03_SegmentTreeSetminQueryMaxSum1 exit=0
BUILD Code03_SegmentTreeSetminQueryMaxSum2 exit=0
BUILD Code04_SegmentTreeAddSetminQueryMaxSum exit=0
BUILD Code05_MaximumMinimumHistory1 exit=0
BUILD Code05_MaximumMinimumHistory2 exit=0
BUILD Code06_FakestPlayer1 exit=0
BUILD Code06_FakestPlayer2 exit=0
```

各题自测实跑（输入/输出原样）：

```
### P2781（Code01）输入 5 4 / 1 1 3 3 / 2 1 5 / 1 2 4 2 / 2 3 5
9
7

### LeetCode 2276（Code02，本地 main：q 后 1 l r 为 add、2 为 count）
6 / 1 1 3 / 2 / 1 2 5 / 2 / 1 4 4 / 2
3
5
5

### HDU 5306（Code03_2）输入 1 / 5 7 / 1 2 3 4 5 / 1 1 5 / 2 1 5 / 0 1 5 3 / 2 1 5 / 1 1 5 / 0 2 4 2 / 2 1 3
5
15
12
3
5

### P6242（Code05_1）输入 5 10 / 1 2 3 4 5 / 1 1 5 2 / 3 1 5 / 2 1 4 4 / 4 1 5 / 5 1 4 / 1 3 5 -10 / 3 1 5 / 5 1 5 / 4 1 5 / 2 1 5 0 / 3 1 5
25
7
6
-8
7
4

### P6242（Code05_2，作者手写 C++ 版，同一输入，用于交叉验证）
25
7
6
-8
7
4

### LOJ #6565（Code06_1）输入 5 / 1 2 3 4 5 / 9 / 2 1 5 3 / 3 1 5 4 / 4 1 5 / 5 1 5 / 6 1 5 / 1 2 4 10 / 5 1 5 / 6 1 5 / 4 1 5
17
4
3
14
3
47

### LOJ #6565（Code06_2，作者手写 C++ 版，同一输入）
17
4
3
14
3
47
```

内置对数器（题目 3 / 题目 4 的 `main` 就是随机对拍，只有两行输出）：

```
### Code03_SegmentTreeSetminQueryMaxSum1（n=2000, 值域 ±5000, 1e6 次操作）
测试开始
测试结束
elapsed=0.96s

### Code04_SegmentTreeAddSetminQueryMaxSum（同上，四种操作）
测试开始
测试结束
elapsed=1.29s
```

全量对拍（`tests.cpp`：`#define NO_MAIN` 后 include 全部 9 个 cpp，独立暴力 + 两版交叉比对；进程退出码 0，耗时 17.69 s）：

```
start tests
  Code01 small ok
  Code01 n=1e9 ok
  Code02 small ok
  Code02 n=1e9 ok
  Code03_1 small ok
  Code03_1 n=100000 ok
  Code03_2 small + n=1000000 ok
  Code04 small ok
  Code04 n=500000 ok
  Code05 small ok
  Code05 cross ok
  Code05 n=500000 ok
  Code06 small ok
  Code06 cross ok
  Code06 n=500000 ok
all pass
```

（`tests.cpp` 编译退出码 0、0 warning。）

待核实：
- **题目 4（区间加 + 区间最值操作）没有官方题号**：PPT 只给了操作定义与势能结论，洛谷/LeetCode 上没有对应的单一题面，所以本笔记不给链接，验证只靠 `tests.cpp` 的对拍。
- **题目 3 的对数器版不对应具体题号**：PPT 第 6 页只写「测试链接」缺席，C++ 目录里以 `Code03_...1`（对数器）与 `Code03_...2`（HDU 5306）区分。
- PPT 第 6 页提到「代码中附上了原论文（吉如一）」，本仓库 `cpp/` 下没有该论文文件，正文的势能结论按 PPT 与源码注释转述，未复现论文推导。
- `Code03_SegmentTreeSetminQueryMaxSum2` 的 `LOWEST = -1` 只在「值域非负」的 HDU 5306 成立；若拿这份代码去跑含负数的数据会死递归（文末「边界与易错」已写明，不是 bug）。

</details>
