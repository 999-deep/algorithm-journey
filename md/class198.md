# 198【挺难】树状数组 / 主席树 / cdq 分治优化建图

> 视频：[算法讲解198（B站 · 左程云）](https://www.bilibili.com/video/BV15U5x6iECd)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：点权图里「一个点连向值域区间里的所有点」这种边一共 n² 条，直接建图必然爆。这一集用四种容器把边压成 O(n log)：树状数组管前缀、主席树管任意区间和版本、cdq 管二维/三维偏序。最后两题把它接到 2-SAT 上，边数从 1e10 量级降到 1e7。

**先学什么**：本集 PPT 前置知识原话——「讲解108 - 树状数组」「讲解157 - 可持久化线段树，就是主席树」「讲解170 - CDQ分治」「讲解195 - 优化建图的技巧和题目」「讲解196 - 2-SAT与前缀优化建图」。对应 [108 树状数组](../notes/class108.html)、[157 可持久化线段树](../notes/class157.html)、[170 CDQ分治](../notes/class170.html)、[195 优化建图技巧](../notes/class195.html)、[196 2-SAT 与前缀优化建图](../notes/class196.html)。

## 题目目录

- [Code01 树状数组优化建图](#p1)
- [Code02 主席树优化建图](#p2)
- [Code03 cdq 优化建图（二维偏序）](#p3)
- [Code04 cdq 优化建图（三维偏序）](#p4)
- [Code05 洛谷 P7477 划分可重集](#p5)
- [Code06 洛谷 P9139 喵了个喵 II](#p6)

**文件**：

- [Code01_Fenwick_Tree_Optimization.cpp](../cpp/class198/Code01_Fenwick_Tree_Optimization.cpp)
- [Code02_Persistent_Segment_Tree_Optimization.cpp](../cpp/class198/Code02_Persistent_Segment_Tree_Optimization.cpp)
- [Code03_Cdq_Optimization_2D.cpp](../cpp/class198/Code03_Cdq_Optimization_2D.cpp)
- [Code04_Cdq_Optimization_3D.cpp](../cpp/class198/Code04_Cdq_Optimization_3D.cpp)
- [Code05_Partition_Multiset_1.cpp](../cpp/class198/Code05_Partition_Multiset_1.cpp) · [-2](../cpp/class198/Code05_Partition_Multiset_2.cpp) · [-3](../cpp/class198/Code05_Partition_Multiset_3.cpp)
- [Code06_Meow_II_1.cpp](../cpp/class198/Code06_Meow_II_1.cpp) · [-2](../cpp/class198/Code06_Meow_II_2.cpp) · [-3](../cpp/class198/Code06_Meow_II_3.cpp)
- [tests.cpp](../cpp/class198/tests.cpp)

---

## 一、Code01：树状数组优化建图

**关键观察**：先想清楚要支持什么。一个「袋子」，往里丢「编号 x、点权 xv」的点（编号 1~n 不重复，点权 1~v），然后要能：
`add(x, xv)` 入袋；`rangeToX(p, x, w)` 让**袋中所有点权 ≤ p 的点**连向 x；`xToRange(x, p, w)` 反过来；`rangeToRange(p1, p2, w)` 两个区间互相连。朴素一次操作 O(n) 条边，n=2e4、操作 2e4 就直接 4e8 条边。

关键是把「点权」和「操作」分开建两棵形状像树状数组的辅助点树：

- **out 树**（管「点 → 查询」）：点 x 入袋时，沿 `i = xv, xv+lowbit(xv), …` 每条链尾部接一个新节点 `curo`，并且 `x → curo`、老尾 `preo → curo`。这样 `outTree[i]` 的整条链能「从」所有点权落在 i 管辖范围内的点到达。
- **in 树**（管「查询 → 点」）：入袋时同样沿 lowbit 链造新节点，但边反向：`curi → prei`、`curi → x`。这样从「查询」出发能顺着链走到该范围内的每个点。

两棵树的边权都是 0，真正的权 w 挂在查询到端点的最后一步。

**状态与不变量**：每个 `outTree[i]` 指向的是一条「只往后追加」的单链，链尾是最新加入的点。链上每加一个点就多一个辅助节点，所以入袋总共 O(log v) 个节点；查询时只要从当前链尾出发，就自动覆盖了历史上所有落在该范围的点——这正是树状数组「i 管辖 i-lowbit(i)+1..i」的性质。

**关键一步**：

```cpp
void addOut(int x, int xv) {          // out：点 x 顺着 lowbit 链往上挂
    while (xv <= v) {
        int preo = outTree[xv];
        int curo = ++cntt;
        if (preo > 0) addEdge(preo, curo, 0);
        addEdge(x, curo, 0);
        outTree[xv] = curo;
        xv += lowbit(xv);
    }
}
void rangeToX(int p, int x, int w) {  // 前缀 ≤ p：拆成 O(log) 段，每段尾连 x
    while (p > 0) {
        if (outTree[p] > 0) addEdge(outTree[p], x, w);
        p -= lowbit(p);
    }
}
void rangeToRange(int p1, int p2, int w) { // 区间→区间：借两个中转点
    int x = ++cntt, y = ++cntt;
    rangeToX(p1, x, 0);
    xToRange(y, p2, 0);
    addEdge(x, y, w);
}
```

**边界与易错**：①`add` 里要先判重（同一编号重复入袋直接忽略），否则点会被挂两遍；②辅助点的上界是 `MAXT`，n=100、操作 200 时远够，但真实题里要按 `(n+操作数)·log` 估；③`rangeToRange` 的中转点权重必须挂在中转边上，不能摊到两端；④树状数组只能做**前缀** ≤ p，`[l, r]` 必须靠两棵前缀树做差，或者干脆换主席树。

**自测**：模板模式，无输入。`main` 固定 n=100、v=200、每轮 200 次随机操作，共 20 轮，每轮用优化图跑全源 dijkstra、用暴力 O(n) 建图再跑一遍，逐个 (x,y) 比。预期：20 组「第t轮 / 测试开始 / 测试结束」标题，**一行「出错了!」都不出现**。本次已运行（并入 tests.cpp 汇总 `pass = 1528, fail = 0`）。

**复杂度**：入袋建图 O(log v)、单次范围查询 O(log v) 条边（每条边权 0 或 w），图规模 O((n + 操作数) log v)；跑 dijkstra 是 O(E log V)。

---

## 二、Code02：主席树优化建图

**关键观察**：树状数组那套有两个硬伤——只能前缀、没有版本。把辅助结构换成**可持久化线段树**，两个问题一起解决：

- out 树：`buildOut` 建一棵满线段树，边是「孩子 → 父亲」（叶子在底，根在顶），查询区间 `[l,r]` 拆成 O(log v) 个线段树节点，把这些节点连向目标 x。
- in 树：`buildIn` 边反向，「父亲 → 孩子」，从 x 连向这些节点。
- 入袋 = **新版本**：`addOut` 复制根到叶的那一条路径，每个新节点 `i → rt`（旧节点指向新节点，保证老版本还能走），叶子上再 `jobx → rt`；`addIn` 全部反向。

**为什么按这几版演进**：Code01 的树状数组版本是「前缀 + 追加链」，本质上就是一棵只会往右长的偏序结构；Code02 换成持久化线段树后，既支持任意 `[l, r]`（Code02 的接口就从 `p` 变成了 `l, r`），又能用「第几个版本」表示「此刻袋子里有哪些点」——后面 P7477 的 k 二分就是靠这个版本号反复重建的。

**关键一步**：

```cpp
int addOut(int jobx, int jobv, int l, int r, int i) {
    int rt = ++cntt;
    ls[rt] = ls[i]; rs[rt] = rs[i];
    addEdge(i, rt, 0);                    // 旧版本自己能走到新版本
    if (l == r) {
        addEdge(jobx, rt, 0);             // 叶子上挂真正的点
    } else {
        int mid = (l + r) >> 1;
        if (jobv <= mid) {
            ls[rt] = addOut(jobx, jobv, l, mid, ls[rt]);
            addEdge(ls[rt], rt, 0);       // 新孩子 → 新父亲
        } else { /* 对称 */ }
    }
    return rt;
}
void add(int x, int xv) {
    if (!inBag[x]) {
        inBag[x] = true;
        curVersion++;                     // 一个点一个版本
        rootOut[curVersion] = addOut(x, xv, 1, v, rootOut[curVersion - 1]);
        rootIn[curVersion]  = addIn (x, xv, 1, v, rootIn [curVersion - 1]);
    }
}
```

**边界与易错**：①`i` 为 0 时（空版本）不能连边，`ls/rs[0]` 本来就是 0，靠 `buildOut(1, v)` 先建出 `root[0]` 兜住；②查询必须用**当前版本**的根 `rootOut[curVersion]`，用 0 号根等于袋子空了；③每个版本只改 O(log v) 个点，别整棵重建；④主函数对拍要清版本号 `curVersion = 0`，否则上一轮的 root 数组会串。

**自测**：模板模式，`main` 与 Code01 同构（n=100、v=200、20 轮 × 200 操作），区别是接口带 `[l, r]` 和版本。预期同样一行「出错了!」都没有。本次已运行（tests.cpp 汇总通过）。

**复杂度**：单版本 O(log v) 节点、O(log v) 条边；建图 O((n + 操作数) log v)，内存同量级。

---

## 三、Code03：cdq 优化建图（二维偏序）

**关键观察**：这一版换个问法——有 n 个点，每个点带两个属性 `(a, b)`，还有 m 个「操作」挂在某些点上，要连的边是：若 `a_i ≤ a_j` 且 `b_i ≤ b_j`，则 i 能走到 j 上挂的操作（边权是操作自己的 w）。这是**二维偏序**连边，条件是「两个维度都不大于」。

离线做：所有点按 `(a, b)` 排序，那么「a 小」变成了「下标小」，只剩 b 这一维需要比较。接着 cdq 分治：递归左右两半，**只在合并时连「左半 → 右半」的边**（同半内部的边由更下层的递归负责），合并时把左半按 b 扫一遍、右半按 b 扫一遍，用前缀链把「b 也满足」的左半点串起来。

**状态与不变量**：`merge(l, mid, r)` 前的约定是——`arr[l..mid]`、`arr[mid+1..r]` 各自已经按 b 有序（子树合并完就排好了）。合并时 `p1` 在左半从左到右推进，每推进一个点就造一个新节点 `cur`：`arr[p1] → cur`、上一个 `pre → cur`（单链前缀），然后把右半点 p2 上挂的操作从 `cur` 连出去。

**关键一步**：

```cpp
void merge(int l, int mid, int r) {
    int pre = 0, cur = 0;
    for (int p1 = l - 1, p2 = mid + 1; p2 <= r; p2++) {
        cur = ++cntt;
        while (p1 + 1 <= mid && arr[p1 + 1].b <= arr[p2].b) {
            p1++;
            addEdge(arr[p1].i, cur, 0);     // 左半点 → 前缀链
        }
        if (pre > 0) addEdge(pre, cur, 0);  // 前缀链串起来
        for (int e = headp[arr[p2].i]; e > 0; e = nextp[e])
            addEdge(cur, top[e], weightp[e]);   // 链 → 右半挂的操作
        pre = cur;
    }
    /* 再按 b 归并 arr[l..r]，保证上一层拿到的是有序的两半 */
}
```

**边界与易错**：①`(a, b)` 完全相同的点先并成一个辅助点（`buildGraph` 里那段去重），否则自己连自己会建出自环；②辅助点并入时，边要从每个原点连到辅助点，操作也要挂到辅助点上，两边都别漏；③归并排序必须写对，`merge` 结束时 `arr[l..r]` 要按 b 有序，否则上一层的前缀链会断；④建图是「离线一次性」的，别指望边加完还能再插点。

**自测**：模板模式，n=100、m=1000、值域 1..10，20 轮随机，每轮对拍优化图 dijkstra 与暴力 O(n) 建图。预期无「出错了!」。本次已运行（tests.cpp 汇总通过）。

**复杂度**：cdq 每层 O(n) 建边、共 O(log n) 层 → 建图 O(n log n + m)，节点数同量级。

---

## 四、Code04：cdq 优化建图（三维偏序）

**关键观察**：维度加到三个 `(a, b, c)`，条件变成 `a_i ≤ a_j 且 b_i ≤ b_j 且 c_i ≤ c_j`。一个 cdq 只能消掉一维，所以：先按 a 排序（消掉 a 的「≤」，变成下标关系），cdq 分治再按 b 扫（合并时左半 b ≤ 右半 b），剩下 c 这一维交给**树状数组**（值域 c 上的前缀）。

于是合并的写法变成：左半点按 b 推进时，把它的 c 插进树状数组（`add(c, i)`，同样是 lowbit 链式辅助点），右半点查询时从 c 往前缀查（`rangeToX(c, …)`），查完把左半用过的树状数组位置清空。

**状态与不变量**：每次 `merge` 结束时 `arr[l..r]` 按 b 有序（这里是直接 `sort(arr + l, arr + r + 1, CmpB)`，不是归并）；树状数组只在一次 merge 内有效，用完必须 `clear(arr[i].c)` 把链尾置回 0，否则下一层会连到上层的残骸。

**关键一步**：

```cpp
void add(int i, int x) {                 // 把点 x 插到值域 c 的位置 i（lowbit 链）
    while (i <= maxc) {
        int pre = tree[i], cur = ++cntt;
        if (pre != 0) addEdge(pre, cur, 0);
        addEdge(x, cur, 0);
        tree[i] = cur;
        i += lowbit(i);
    }
}
void merge(int l, int m, int r) {
    int p1, p2;
    for (p1 = l - 1, p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && arr[p1 + 1].b <= arr[p2].b) {
            p1++;
            add(arr[p1].c, arr[p1].i);   // 左半：b 满足，按 c 插树状数组
        }
        for (int e = headp[arr[p2].i]; e > 0; e = nextp[e])
            rangeToX(arr[p2].c, top[e], weightp[e]);  // 右半：c 前缀 ≤ 它
    }
    for (int i = l; i <= p1; i++) clear(arr[i].c);    // 只清真正插入过的
    sort(arr + l, arr + r + 1, CmpB);                 // 给上一层留 b 有序
}
```

**边界与易错**：①`clear` 的循环上界是 `p1`（真正插入过的那些），写成 `r` 会把没插过的位置也清掉，虽然不出错但纯浪费；②`maxc` 是 c 的最大值，树状数组开 `MAXV`，c 从 1 起；③三维去重要按 `(a,b,c)` 三元组判；④`rangeToX` 里 `tree[i]` 可能是 0（这一层还没点落进来），要判空。

**自测**：模板模式，n=100、m=1000、值域 1..10，20 轮随机对拍。预期无「出错了!」。本次已运行（tests.cpp 汇总通过）。

**复杂度**：建图 O(n log² n + m log n)，节点 O(n log n)；这一版是四题里常数最大的。

---

## 五、Code05：洛谷 P7477 划分可重集

题目：[P7477](https://www.luogu.com.cn/problem/P7477)。n 个数从左到右分别进可重集 a、b（每个数**至少**进一个），条件：
`arr[i]` 能进 a ⟺ i 左边任何 `≤ arr[i] - k` 的数都没进 a；能进 b ⟺ 左边任何 `≥ arr[i] + k` 的数都没进 b。
另外给 m 组 `x y`，表示这两个位置的数不能进同一个集合。求最小的 k，做不到输出 -1。n、m ≤ 2e4。

**关键观察**：每个位置只有「进 a / 进 b」两种状态，再配上 m 组「不能同集」，这是标准的 2-SAT：位置 i 的字面量 `i` 表示「i 进 a」，`i + n` 表示「i 进 b」，`other(x)` 取反。

约束有两类：

- m 组关系：`x` 与 `y` 不同集 → 加 `x→other(y)`、`y→other(x)`、`other(x)→y`、`other(y)→x` 四条。
- 前缀条件：若存在 `j < i`、`v[j] ≤ v[i] - k` 且 j 进 a，则 i 不能进 a。也就是对所有这样的 j，加 `j → other(i)`；同理「i 进 a」也要能推出「这些 j 进 b」，两个方向都要。

朴素做法是每个 i 检查和它冲突的所有 j（O(n²) 条边）。**这里是优化建图的主场**：按值排序得到 rank，条件 `v[j] ≤ v[i] - k` 就是 rank 落在前缀 `[1, lowCnt]`，`v[j] ≥ v[i] + k` 就是后缀 `[n-highCnt+1, n]`。用「out 树管点→区间、in 树管区间→点」的模板连接这四族边，边数变成 O(n log n)。

**为什么按这几版演进**：三份实现对应三种容器——
`_1` 用树状数组（前缀天然合适，`small`/`big` 二分出前缀长度）；
`_2` 用主席树（区间 `[1, lowCnt]` 也走线段树查询，代码更统一，常数更大）；
`_3` 用 cdq（把点按值排序后 cdq，合并时用两条方向相反的前缀链一次性连出「小值 → 大值」和「大值 → 小值」两组边）。
三份都是先二分的 k（k 越大条件越松，可行性单调），每次 `check(k)` 重建图跑一次 tarjan。

**关键一步**：

```cpp
int small(int num) { /* 值 ≤ num 的个数 = 前缀长度 */ }
int big(int num)   { /* 值 ≥ num 的个数，取后缀长度 */ }

void add(int x, int otherx, int si, int bi) {  // 入袋：两套树都挂一遍
    addOut(outTree1, si, x);          // out 树 1：按 rank si 挂「i 进 a」
    addIn (inTree1,  si, otherx);
    addOut(outTree2, bi, otherx);     // out 树 2：按后缀序 bi 挂「i 进 b」
    addIn (inTree2,  bi, x);
}
void link(int x, int otherx, int lowCnt, int highCnt) {
    xToRange(inTree1, x, lowCnt);       // i 进 a → 前 lowCnt 个 j 进 b
    rangeToX(outTree1, lowCnt, otherx); // 那些 j 进 a → i 进 b
    xToRange(inTree2, otherx, highCnt);
    rangeToX(outTree2, highCnt, x);
}
void buildGraph(int k) {
    cntt = n << 1;
    for (int i = 1; i <= m; i++) { addEdge(x[i], other(y[i])); addEdge(y[i], other(x[i]));
                                   addEdge(other(x[i]), y[i]); addEdge(other(y[i]), x[i]); }
    for (int i = 1; i <= n; i++) {
        link(i, other(i), small(v[i] - k), big(v[i] + k));
        add (i, other(i), rak[i], n - rak[i] + 1);
    }
}
bool check(int k) {
    buildGraph(k);
    for (int i = 1; i <= (n << 1); i++) if (dfn[i] == 0) tarjan2(i);
    for (int i = 1; i <= n; i++) if (belong[i] == belong[i + n]) return false;
    return true;
}
```

**边界与易错**：①`v[i] - k`、`v[i] + k` 可能越界，`small` / `big` 必须能返回 0（没有满足的 j）和 n（全满足）——`big` 的初值 `ans = n + 1` 就是为了「一个都没有」；②`link` 的四条边两两配对：`xToRange` 和 `rangeToX` 必须成对，只写一半 2-SAT 就漏了逆否；③`check` 里 `belong` 大小上界是 `cntt`（辅助点可能到百万），但只需检查前 `2n` 个真实点；④每次 `check` 之后 `clear()` 要把四棵树的链尾、`cntg/cntt/cntd/top/sccCnt` 全清干净；⑤二分区间 `[0, max(v)]`，答案是 -1 时打印 -1。

**自测**（本次已运行，三份实现输出完全一致，并与暴力枚举对照 120 组无差异）：

```
输入 1：
3 1
1 2 3
1 3
输出 1：0            // 1→b、2→a、3→b，k=0 就合法

输入 2：
4 2
5 5 5 5
1 2
3 4
输出 2：1

输入 3：
2 1
7 7
1 2
输出 3：0

输入 4：
5 2
10 20 30 40 50
1 5
2 4
输出 4：11
```

第一组是「最小 k 可以是 0」的样例；第二组所有数相等，k=0 时同集必冲突、只能靠 k=1 把关系拉开；第四组能同时检验 `small` 与 `big` 的边界。

**复杂度**：单次建图 O((n + m) log n)，SCC O(n log n)，二分 O(log V) 次 → 总 O((n + m) log n log V)，辅助点 O((n + m) log n)。

---

## 六、Code06：洛谷 P9139 喵了个喵 II

题目：[P9139](https://www.luogu.com.cn/problem/P9139)。长度 4n 的数组，1..n 每个数字都恰好出现 4 次。把每个位置分进序列 0 或序列 1，要求分出来的两个序列**完全相同**。输出 `Yes` 加每个位置进了哪个序列，不行输出 `No`。n ≤ 5e4。

**关键观察**：先看一个值的四次出现位置 `a < b < c < d`。两个序列要一模一样，这个值在两边都得出现两次，而且相对顺序要一致，实质只有两种合法切法：

- `a, c` 给序列 0、`b, d` 给序列 1（交错型）；
- `a, b` 给序列 0、`c, d` 给序列 1（嵌套型），以及它们整体取反。

所以每个值一个布尔变量：`x` = 走第一种，`x + v` = 走第二种。接下来是「哪些变量互斥」：把每种切法看成一个区间——`[a,c]`、`[b,d]`、`[a,b]`、`[c,d]`，两个切法的区间不能「交叉」（交叉意味着两个序列里的顺序对不上）。于是每个位置产生 4 个 group，每个 group = (l, r, 字面量)，互斥条件就是「与它相交的 group 不能同时取」。

到这里又回到优化建图：按 r 升序扫，前面的 group 全部满足 `r' ≤ r`，还要 `l' ≥ l` —— 这是一维后缀条件，用树状数组/主席树/cdq 任选其一，把「与当前 group 冲突的所有字面量」压成 O(log) 条边。

**为什么按这几版演进**：`_1` 树状数组（把 `l` 反过来记成 `p = n - l + 1`，后缀变前缀）；`_2` 主席树（直接对 `[l, r]` 查询，`rootIn[i-1]` 第 i 个版本）；`_3` cdq（按 r 排序后 cdq，合并时从右往左扫左半、按 l 递减连边）。最后统一跑 tarjan 判同一个值的两个字面量是否同属一个 SCC。

**关键一步**：

```cpp
// 每个值 x 的四次出现 a<b<c<d，四种切法各成一个 group
group[++cntp] = { a, c, x };        // 交错型：a,c 进 0
group[++cntp] = { b, d, x };
group[++cntp] = { a, b, x + v };    // 嵌套型：a,b 进 0
group[++cntp] = { c, d, x + v };

void buildGraph() {                 // 树状数组版：按 r 升序，l 翻转成前缀
    sort(group + 1, group + cntp + 1, GroupCmp);
    cntt = v << 1;
    for (int i = 1; i <= cntp; i++) {
        int l = group[i].l, p = n - l + 1, x = group[i].x;
        xToRange(x, p);              // 当前字面量 → 已扫过且 l' ≥ l 的反面
        rangeToX(p, other(x));       // 已扫过的那些 → 当前的反面
        addIn(p, other(x));          // 再把自己挂进结构，供后面用
        addOut(p, x);
    }
}
// 判完 SCC 后输出方案
if (belong[x] < belong[x + v]) { ans[a] = ans[b] = 0; ans[c] = ans[d] = 1; }
else                          { ans[a] = ans[c] = 0; ans[b] = ans[d] = 1; }
```

**边界与易错**：①`v` 是值的种类数，`n = 4v` 是位置数，两个变量别混（数组上界 `MAXV = 5e4+1`、`MAXN = 2e5+1`）；②每个值的 4 个 group 里，同一个字面量出现两次（`x` 两次、`x+v` 两次），这是正常的，两对区间；③`p = n - l + 1` 的翻转只对「后缀 → 前缀」有效，cdq 版就别翻，直接按 l 降序；④图规模：树状数组 / cdq 版上界 5e6 点、2e7 边，主席树版 1e7 点、5e7 边，开小了会越界写坏内存；⑤tarjan 递归深度可能到百万，必须用迭代版 `tarjan2`。

**自测**（本次已运行，三份实现输出一致，并与 2^(4v) 暴力对照 120 组无差异）：

```
输入 1：  1 / 1 1 1 1
输出 1：  Yes
          0011

输入 2：  2 / 1 1 2 2 1 1 2 2
输出 2：  Yes
          00001111

输入 3：  2 / 1 2 2 1 2 1 1 2
输出 3：  No
```

输入 1 只能「两个 1 进 0、两个 1 进 1」；输入 3 是本次跑出来的反例，用来确认程序真的会判 `No`，而不是永远输出 Yes。

**复杂度**：group 数 4n，建图 O(n log n)（树状数组/主席树）或 O(n log n)（cdq），SCC O(n log n)；空间 O(n log n)。

---

## tarjan 为什么全部写成迭代版

Code05/Code06 的辅助点能到百万级，`tarjan` 的递归深度最坏等于点数，Windows 默认 1MB 栈直接爆。所以两份实现里的强连通分量都是手写栈：

`push(u, status, e)` 把「当前点是 u、走到哪一步 status、下一条边 e」压进三个平行数组，`pop()` 再写回全局的 `u/status/e`；`status == -1` 表示刚进点（打 dfn、low、入栈），`status == 1` 表示从某条边回溯回来（更新 low）。这样栈空间是显式数组，跟递归深度脱钩——代价是状态机得自己写对，`status` 的取值和 `e` 的推进顺序不能错。

Code05/Code06 的六份实现里 `tarjan2` 就是这么来的（`tarjan1` 是递归版，只留作对照，别用）。

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
|---|---|
| 辅助点规模 | 树状数组版 O((n+操作) log v)、cdq 版每层都造新点，`MAXT` 按 log 因子估；Java 里 `int[]` 数组开 5e6 已接近上限，C++ 全局数组更省 |
| 距离与权值 | 边权可到 1e9、20 轮叠加会超 int，`dist` 与 `d + w` 一律 `long long`；`INF` 用 `1000000001` 时要注意别溢出 |
| 递归 | Java 栈也有限，`tarjan` 必须写成迭代；`cdq` 深度 O(log n) 可以递归 |
| 输入 | 两题都是单组数据，`cin >> ` 配 `ios::sync_with_stdio(false)` 够；n=5e4、4n 个位置读入不要用 `getline` |
| 取模 | 本集没有取模，别把 199 的 `+MOD` 习惯带过来 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`cpp/class198` 下 11 个 cpp（Code01~04 各 1、Code05 三份、Code06 三份、tests.cpp）全部用
  `g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456"` 通过，0 error、0 warning。
- tests.cpp：`t198tests.exe --all` 实际输出

  ```
  Code01..04 自带对拍跑完
  pass = 1528, fail = 0
  all pass
  ```

  说明 Code01~04 的「优化建图 dijkstra vs 暴力建图 dijkstra」在 20 轮 × 全点对下没有出现分歧。
- Code05（P7477）实跑手样例，三份实现一致：

  ```
  case1: v1=0  v2=0  v3=0      （3 1 / 1 2 3 / 1 3）
  case2: v1=1  v2=1  v3=1      （4 2 / 5 5 5 5 / 1 2 / 3 4）
  case3: v1=0  v2=0  v3=0      （2 1 / 7 7 / 1 2）
  case4: v1=11 v2=11 v3=11     （5 2 / 10 20 30 40 50 / 1 5 / 2 4）
  case5: v1=2  v2=2  v3=2      （6 3 / 5 3 8 1 9 2 / 1 6 / 2 5 / 3 4）
  ```
- Code06（P9139）实跑手样例，三份实现一致：

  ```
  case1: Yes/0011        （1 / 1 1 1 1）
  case2: Yes/00001111    （2 / 1 1 2 2 1 1 2 2）
  case3: Yes/00001111    （2 / 1 2 1 2 1 2 1 2）
  case4: No              （2 / 1 2 2 1 2 1 1 2）
  ```
- 随机对拍（`tmpdir/brute198.py`，Python 暴力，不进 cpp/）：
  P7477 暴力按题面枚举每个位置进 a / 进 b / 两个都进（3^n），对 k 从 0 递增试；
  P9139 暴力枚举 2^(4v) 种划分判两个子序列是否相等。
  各 120 组随机小数据，三份实现全对，输出 `p7477 rounds done, bad = 0` / `p9139 rounds done, bad = 0`。
- 待核实：Code02 的 `MAXT` 按 n=100、v=200 的对拍上限取 10001，若是原题更大数据需下调 log 因子重估（课程示例数据，不影响对拍结论）。

</details>
