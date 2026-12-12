# 198【挺难】树状数组、主席树、cdq分治优化建图

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集解决一个模型级问题：**点权图里「一个点连向值域区间里所有点」的边太多**，要压成 O(log) 条。四集结构（树状数组 / 主席树 / cdq 二维 / cdq 三维）是同一招的不同容器，最后落地到两道洛谷题 P7477、P9139 的 2-SAT 上。

## 文件索引

| 原文件 | 题目 | 方法 | C++ |
| --- | --- | --- | --- |
| Code01_java / Code01_cpp | 袋子 + 点权前缀连边 | 树状数组优化建图 | [Code01_Fenwick_Tree_Optimization.cpp](../cpp/class198/Code01_Fenwick_Tree_Optimization.cpp) |
| Code02_java / Code02_cpp | 袋子 + 任意区间连边 | 主席树优化建图 | [Code02_Persistent_Segment_Tree_Optimization.cpp](../cpp/class198/Code02_Persistent_Segment_Tree_Optimization.cpp) |
| Code03_java / Code03_cpp | 二维偏序连边 | cdq 二维 | [Code03_Cdq_Optimization_2D.cpp](../cpp/class198/Code03_Cdq_Optimization_2D.cpp) |
| Code04_java / Code04_cpp | 三维偏序连边 | cdq 三维 | [Code04_Cdq_Optimization_3D.cpp](../cpp/class198/Code04_Cdq_Optimization_3D.cpp) |
| Code05_1/2/3 | 洛谷 P7477 划分可重集 | 树状数组 / 主席树 / cdq + 2-SAT | [Code05_Partition_Multiset_1.cpp](../cpp/class198/Code05_Partition_Multiset_1.cpp) · [-2](../cpp/class198/Code05_Partition_Multiset_2.cpp) · [-3](../cpp/class198/Code05_Partition_Multiset_3.cpp) |
| Code06_1/2/3 | 洛谷 P9139 喵了个喵 II | 树状数组 / 主席树 / cdq + 2-SAT | [Code06_Meow_II_1.cpp](../cpp/class198/Code06_Meow_II_1.cpp) · [-2](../cpp/class198/Code06_Meow_II_2.cpp) · [-3](../cpp/class198/Code06_Meow_II_3.cpp) |

原目录每个题都有 `XXX_java.java`（Java 实现）和 `XXX_cpp.java`（同题 C++ 参考）两份；两份合成一个 `XXX.cpp`，不留 java 副本。P7477、P9139 各三套解法（树状数组 / 主席树 / cdq）全部单独成文件。

## 一、模型：袋子 + 点权区间连边

一个「袋子」，往里面扔「编号 x、点权 xv」的点（编号 1~n 不重复，点权 1~v），要支持三种操作：

- `add(x, xv)`：入袋；
- `rangeToX(p, x, w)` / `xToRange(x, p, w)`：点权 ≤ p 的所有点 ↔ 点 x，权 w；
- `rangeToRange(p1, p2, w)`（Code02 起推广成任意区间 `[l, r]`）：一个点权区间 ↔ 另一个点权区间。

朴素做法一次操作 O(n) 条边，n 到 1e5 就爆。**两种结构图分工**：

- **out 结构**：管「点 → 区间」。点挂在结构图的叶子上，结构图内部往上汇，区间查询时把区间切成 O(log) 块，块头连出去。
- **in 结构**：管「区间 → 点」。结构图内部往下分，块的入口连到点上。

两套结构各占一批辅助点，编号不能混。cdq 思路不同：它按「时间维」分治，merge 时把满足条件的点串成前缀链，把「点对点」压成「点到链」。

## 二、树状数组优化建图（Code01）

**题意**：实现上面三种操作，建完图跑 dijkstra 验证。

**建模**：原编号 1~n 是点，辅助点从 n+1 开始。

- `addOut(x, xv)`：沿 `xv, xv+lowbit(xv), ...` 往上，每个位置挂一个辅助点 `curo`，`preo → curo`（0 权）接成链，再把 `x → curo`。
- `addIn(x, xv)`：同样的链，方向反过来：`curi → prei`，且 `curi → x`。
- `rangeToX(p, x, w)`：`p` 按 `p -= lowbit(p)` 降，每段的块头 `outTree[p] → x`，权 w。
- `xToRange(x, p, w)`：`x → inTree[p]`，同样切块。
- `rangeToRange(p1, p2, w)`：造两个中转点 `x, y`，`rangeToX(p1, x, 0)`、`xToRange(y, p2, 0)`，再 `x → y` 权 w。

**关键代码**：

```cpp
void addOut(int x, int xv) {
    while (xv <= v) {
        int preo = outTree[xv], curo = ++cntt;
        if (preo > 0) addEdge(preo, curo, 0);
        addEdge(x, curo, 0);
        outTree[xv] = curo;
        xv += lowbit(xv);
    }
}

void rangeToRange(int p1, int p2, int w) {
    int x = ++cntt, y = ++cntt;
    rangeToX(p1, x, 0);
    xToRange(y, p2, 0);
    addEdge(x, y, w);
}
```

**复杂度**：每次入袋 O(log v) 个点/边，每次区间连边 O(log v) 条边。

**易错点**：`addIn` 的链是「新点指向旧点」，方向抄反整张图失效；同一个编号重复入袋要按 `inBag` 忽略。

## 三、主席树优化建图（Code02）

**题意**：区间从「前缀 ≤ p」推广到任意 `[l, r]`，并且区间连边时要的是「当前版本」（按入袋顺序）。

**建模**：可持久化线段树，每个点入袋 = 在点权路径上新建 O(log v) 个节点，其余指针指向上一版本，`rootOut[0] = rootIn[0] = 0`。

- `buildOut`：空树，边是 **子 → 父**（`ls/rs → rt`），这样叶子（= 点）向上汇到根，`rangeToX` 时区间完全覆盖就 `addEdge(i, x, w)`，i 是树节点，等价于「点权落在这段里的所有点 → x」。
- `buildIn`：空树，边是 **父 → 子**（`rt → ls/rs`），`xToRange` 时覆盖就 `addEdge(x, i, w)`，走进去就散到每个点上。
- `addOut(x, xv, ...)` 递归复制路径；`rootOut[curVersion]` 更新。查询用 `rootOut[curVersion]` / `rootIn[curVersion]`。

**关键代码**：

```cpp
int buildOut(int l, int r) {
    int rt = ++cntt;
    if (l < r) {
        int mid = (l + r) >> 1;
        ls[rt] = buildOut(l, mid);
        rs[rt] = buildOut(mid + 1, r);
        addEdge(ls[rt], rt, 0);
        addEdge(rs[rt], rt, 0);
    }
    return rt;
}

void rangeToX(int jobl, int jobr, int jobx, int jobw, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addEdge(i, jobx, jobw);
    } else {
        int mid = (l + r) >> 1;
        if (jobl <= mid) rangeToX(jobl, jobr, jobx, jobw, l, mid, ls[i]);
        if (jobr > mid) rangeToX(jobl, jobr, jobx, jobw, mid + 1, r, rs[i]);
    }
}
```

**复杂度**：n 次入袋 O(n log v) 点/边，每次区间连边 O(log v)。

**易错点**：out 树和 in 树的边方向相反，写反查询就断成孤岛；`ls/rs` 数组开 `MAXT`（每个版本 log v 个新点）。

## 四、cdq 优化建图：二维偏序（Code03）

**题意**：n 个点带 `(a, b)` 两个点权；m 条操作 `(x, w)`，把**所有** `a[i] <= a[x]` 且 `b[i] <= b[x]` 的点 i 连向 x、权 w（x 自己也算）。建图跑最短路。

**建模**：按 `(a, b)` 排序；相同 (a, b) 的点先合成一个辅助点 x——点 → x 权 0，x 再连回操作边（x → 操作目标，权 w）。然后 cdq 分治处理 (a, b) 的两维：

`merge(l, m, r)` 时左半 a 都更小（已排序），只需要在 b 维上「左半点 b <= 右半点 b」就能连边。做法是**前缀链**：

```cpp
void merge(int l, int mid, int r) {
    int pre = 0, cur = 0;
    for (int p1 = l - 1, p2 = mid + 1; p2 <= r; p2++) {
        cur = ++cntt;
        while (p1 + 1 <= mid && arr[p1 + 1].b <= arr[p2].b) {
            p1++;
            addEdge(arr[p1].i, cur, 0);       // 左半满足的点 → cur
        }
        if (pre > 0) addEdge(pre, cur, 0);    // cur 串成链，前一批的点也通
        for (int e = headp[arr[p2].i]; e > 0; e = nextp[e]) {
            addEdge(cur, top[e], weightp[e]); // cur → 右半点的操作
        }
        pre = cur;
    }
    // 按 b 归并，保持 arr 有序
}
```

**复杂度**：cdq 每层 O(n) 个辅助点和边，总边数 O(n log n)；cdq 本身 O(n log n)。

**易错点**：`p1` 从 `l-1` 起（单调不退）；`pre → cur` 链不能省，否则前面已连好的点进不了后面批次；merge 后必须按 b 归并排序，不然上一层条件不成立。

## 五、cdq 优化建图：三维偏序（Code04）

**题意**：条件再加一维 `c[i] <= c[x]`。

**建模**：前两维照旧 cdq，第三维交给「树状数组形态的辅助点」：左半点 b 条件满足后被 `add(c, 点)`，每层 `tree[i]` 沿 `i += lowbit(i)` 串链；右半点查询时用 `rangeToX(c)` 把 `c <= c[p2]` 的块连向 cur 的操作。

```cpp
void merge(int l, int m, int r) {
    int p1, p2;
    for (p1 = l - 1, p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && arr[p1 + 1].b <= arr[p2].b) {
            p1++;
            add(arr[p1].c, arr[p1].i);          // 左半点进树
        }
        for (int e = headp[arr[p2].i]; e > 0; e = nextp[e]) {
            rangeToX(arr[p2].c, top[e], weightp[e]); // 右半点查 c 前缀
        }
    }
    for (int i = l; i <= p1; i++) clear(arr[i].c); // 每层用完清空
    sort(arr + l, arr + r + 1, CmpB);
}
```

**复杂度**：O(n log² n) 边。

**易错点**：`clear` 只能清 `arr[l..p1]` 里真正加过的 c 位置，沿 `+= lowbit` 清；merge 完的 `sort` 是按 b 排，别再按 (a,b,c)。

## 六、洛谷 P7477 划分可重集（Code05_1 / _2 / _3）

**题意**：n 个数从左到右分进集合 a、b。i 进 a 的条件：左侧没有值 `<= v[i] - k` 的点进 a；i 进 b 的条件：左侧没有值 `>= v[i] + k` 的点进 b。m 条关系 `(x, y)` 要求 x、y 不同集合。求最小的可行 k，无解输出 -1。本集实现按 n, m ≤ 2e4 开数组。

**建模（2-SAT）**：i 与 i+n 表示「进 a」「进 b」，`other(x) = x <= n ? x + n : x - n`。

- 关系边：`x, y` 不同集合 → `addEdge(x, other(y))` 等 4 条。
- 值域边：i 进 a 则左侧值 ≤ v[i]-k 的点不能进 a，这是 O(n) 条 2-SAT 边，用结构图压。Code05_1 的 `link` 一次把「值 ≤ v[i]-k」和「值 ≥ v[i]+k」两类都连上，`add(i, other(i), rak[i], n-rak[i]+1)` 再补「排名前后缀」两类。
- 外层对 k 从 `[0, 最大值]` 二分——k 越大限制越松，`check(k)` 单调。

**check 流程**：`buildGraph(k)` → 对 2n 个点跑 `tarjan2` → 若某 `belong[i] == belong[i+n]` 不可行 → `clear()` 后返回。

```cpp
void link(int x, int otherx, int lowCnt, int highCnt) {
    xToRange(inTree1, x, lowCnt);
    rangeToX(outTree1, lowCnt, otherx);
    xToRange(inTree2, otherx, highCnt);
    rangeToX(outTree2, highCnt, x);
}

void buildGraph(int k) {
    cntt = n << 1;
    for (int i = 1; i <= m; i++) {
        addEdge(x[i], other(y[i]));
        addEdge(y[i], other(x[i]));
        addEdge(other(x[i]), y[i]);
        addEdge(other(y[i]), x[i]);
    }
    for (int i = 1; i <= n; i++) {
        link(i, other(i), small(v[i] - k), big(v[i] + k));
        add(i, other(i), rak[i], n - rak[i] + 1);
    }
}
```

**三个版本**：`_1` 树状数组（`outTree1/inTree1` 放「值」、`outTree2/inTree2` 放「反值」）；`_2` 主席树（`rootOut1/rootIn1/rootOut2/rootIn2` 四棵版本树，区间是任意 `[low, high]` 所以 link 里两层区间都要拆）；`_3` cdq（merge 扫两遍：第一轮 p1 从左往右、条件 `v[arr[p1+1]] <= v[arr[p2]]-k`；第二轮 p1 从右往左、条件 `v[arr[p1-1]] >= v[arr[p2]]+k`。每一轮都给右半点造一对 `curOut/curIn` 辅助点，用 `preOut → curOut`、`curIn → preIn` 串成前缀链，再让链去连左半的点）。

**复杂度**：`_1` 树状数组 O(n log n) 条边 + 每次 check O(n log n)，外层二分 k 再来个 log V；`_2` 主席树同样是 O(n log n) 点/边，只是常数大（MAXT 开 2e6）；`_3` cdq O(n log² n) 点/边。

**易错点**：`small(num)` 返回「值 ≤ num 的最大排名」，`big(num)` 返回「值 ≥ num 在倒序里的排名 = n - ans + 1」；`check` 结束一定 `clear()`，否则上一个 k 的边会污染；二分下界从 0 开始。

## 七、洛谷 P9139 喵了个喵 II（Code06_1 / _2 / _3）

**题意**：长度 4n 的数组，1~n 每个数恰好出现 4 次。把每个位置分进序列 0、序列 1，要求两个序列完全相等；能就输出 `Yes` 和每位的 0/1，不能输出 `No`。

**建模（2-SAT）**：每个数出现位置 a<b<c<d，只有两种分法——

- 分法一：a、c 进同一个序列，b、d 进另一个；
- 分法二：a、b 进同一个序列，c、d 进另一个。

给每个数开两个点：`x` 表示分法一，`x+v` 表示分法二。每个分法写成一个「片段」`(l, r, x)`：位置区间 `[l, r]` 里那两次出现属于 x 代表的那个序列。

接着把「两个序列完全相同」翻译成片段之间的约束：两个片段的区间怎么交叠，决定它们必须同序列、还是必须不同序列，在 2-SAT 里就是 `x → other(y)` 或 `x → y` 一条边。片段一共 4n 个，两两比较 O(n²)，所以按 r 排序后，用树状数组一波压掉「与当前片段有约束」的一整批片段：`xToRange(x, p)` 和 `rangeToX(p, other(x))` 各管一个方向，`p = n - l + 1` 把后缀查询化成前缀。同一套骨架换主席树、换 cdq，就是 `_2`、`_3`。

```cpp
void buildGraph() {
    sort(group + 1, group + cntp + 1, GroupCmp);
    cntt = v << 1;
    for (int i = 1; i <= cntp; i++) {
        int l = group[i].l, p = n - l + 1, x = group[i].x;
        xToRange(x, p);
        rangeToX(p, other(x));
        addIn(p, other(x));
        addOut(p, x);
    }
}
```

**答案还原**：`belong[x] < belong[x+v]` 取 `(a,c)+(b,d)`：输出 `ans[a]=0, ans[b]=0, ans[c]=1, ans[d]=1`；否则 `0,1,0,1`。最后按位置顺序打印 n = 4v 个 0/1。

**复杂度**：O(v log v) 建图，tarjan 同阶。

**易错点**：`group` 一共 4v 个，别漏「同数四个位置的配对」；排序用左端点/右端点都要一致（作者按 `(l, r)` 升序）；输出是**一整串** 0/1，不是空格分隔。

## 八、递归改迭代：tarjan2

原 Java 每个 2-SAT 文件都写了 `tarjan1`（递归）和 `tarjan2`（迭代），`check()` 调 `tarjan2`——注释写「讲解 118 递归改迭代的技巧」。P9139 点数 1e7 级，递归必爆栈。

C++ 版保留 `tarjan1`（加 `[[maybe_unused]]`），实际跑 `tarjan2`：用一个显式栈存 `(u, 状态, 边号)`，状态 -1 = 刚进点、0 = 子过程刚返回、1 = 一条边扫完。

```cpp
void push(int u, int status, int e) { stacku[ss] = u; stacks[ss] = status; stacke[ss] = e; ss++; }
void pop() { ss--; u = stacku[ss]; status = stacks[ss]; e = stacke[ss]; }

void tarjan2(int node) {
    ss = 0; push(node, -1, -1);
    while (ss > 0) {
        pop();
        if (status == -1) { dfn[u] = low[u] = ++cntd; sta[++top] = u; e = head[u]; }
        else {
            int v = to[e];
            if (status == 0) low[u] = min(low[u], low[v]);
            if (status == 1 && belong[v] == 0) low[u] = min(low[u], dfn[v]);
            e = nxt[e];
        }
        if (e != 0) {
            int v = to[e];
            if (dfn[v] == 0) { push(u, 0, e); push(v, -1, -1); }
            else push(u, 1, e);
        } else {
            if (dfn[u] == low[u]) {          // 弹栈染色
                sccCnt++;
                int p;
                do { p = sta[top--]; belong[p] = sccCnt; } while (p != u);
            }
        }
    }
}
```

实测：本机 g++ 默认 2MB 栈，递归版在 P7477 n=2e4、P9139 v=5e3 就 `STATUS_STACK_OVERFLOW`（rc = -1073741571）；换迭代版全部正常出答案。

## 九、C++ 移植要点

1. `LinkedList/HashSet/HashMap` → `deque/unordered_set/unordered_map`；本集用不到，全是静态数组。
2. `int[]` 按作者原样开全局静态数组（MAXT 到 1e7），**不能放栈上**。
3. Java 类方法 → 全局变量 + 自由函数；`this.` 去掉，重载保留（`rangeToX(l,r,x,w)` 与递归版同名不同参）。
4. 原码没有 `>>>` 运算，不涉及符号位补 1 的坑；`>> 1` 只用于正数。
5. 递归深度：cdq 深 O(log n) 没问题；tarjan 改迭代（见第八节）。P9139 的 `buildGraph` 里没有递归。
6. 图用链式前向星（`head/nxt/to/weight`，1-based），不用 `vector<vector<int>>`，省内存也快。
7. 多测要 `clear()`：数组按 `cntt/cntg/cntd/top/sccCnt` 清，别整片 memset 1e7 个 int。
8. 输出统一 `'\n'`，`ios::sync_with_stdio(false); cin.tie(nullptr);`。

## 十、正确性验证

`tests.cpp`（`-std=c++17 -O2 -Wall` 0 warning）。它按裸文件名 `Code05_xxx.exe` 之类调 solver，所以**必须在 exe 同目录下跑**，否则每个用例都报 FAIL（`fail=1522` 那种，不是代码错）。

- **手写样例**：P7477 `n=1` → `0`；`{3,3}` + 关系 (1,2) → `0`；`{1,1,1}` + 三角关系 → `-1`；`{1,1,1}` + 链关系 → `1`。P9139 `1 1 1 1` → `Yes` + `0011`；`1 2 1 2 2 1 2 1` → `Yes` + `00101011`。
- **随机对拍**：P7477 2^n 枚举 300 组 × 3 版本；P9139 2^(4v) 枚举 200 组 × 3 版本，全部一致。
- **Code01~04**：原 java 自带随机对拍 main 直接跑，各约 5 / 5 / 9 / 3 秒，输出无「出错了!」。
- **汇总**：`tests.exe --all` → `pass = 1528, fail = 0`，约 76 秒。
- **规模**（迭代版 tarjan，均 rc=0）：P7477 n=2e4 随机数据 → `-1`（0.3~1.7 秒），单调权值可达数据 → `0`；P9139 v=3000（12000 位）有序四份 → `Yes`，0/1 各 6000、两子序列相等；v=5000（20000 位）随机 → `No`。

## 本集小结

区间连边不要一条条建：树状数组管前缀、主席树管任意区间、cdq 管「偏序点对」，都是造 O(log) 个辅助点把边压下来；条件是「同集合/不同集合」就套 2-SAT；点数上 1e7 时，递归 tarjan 必须改成显式栈的 `tarjan2`。
