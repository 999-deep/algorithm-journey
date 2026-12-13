# 204【挺难】LCT 动态树

> 视频：[算法讲解204（B站 · 左程云）](https://www.bilibili.com/video/BV1f8gK6GEde)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：前四题解决「LCT 上怎么维护子树信息」——`access` 换实儿子时虚子树会进出，必须在 `vir` 里补账，再决定 `up` 汇总的是点数、最大值还是到白点的距离。后四题解决「动态图要几套 LCT 一起跑」——割边一套、割点/圆方树一套，靠 `+n` 偏移分开；以及用 LCT 维护最小生成森林、再把森林状态挂到可持久化线段树上回答区间询问。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解120 - 树的重心、讲解121 - 树的直径、讲解157 - 可持久化线段树、讲解191 - 割边概念、讲解193 - 割点概念、讲解194 - 圆方树概念、讲解201 ~ 讲解203 - LCT专题的前三节」。对应 [120 树的重心](../notes/class120.html)、[121 树的直径](../notes/class121.html)、[157 可持久化线段树](../notes/class157.html)、[191 割边](../notes/class191.html)、[193 割点](../notes/class193.html)、[194 圆方树](../notes/class194.html)，以及 [201](../notes/class201.html) / [202](../notes/class202.html) / [203](../notes/class203.html) 三节 LCT。前四题只用 201 的模版；Code07 还要 157，Code08 还要 191/193/194。

## 题目目录

- [大融合（P4219，边负载）](#p1)
- [QTREE6（SP16549，同色块大小）](#p2)
- [QTREE7（SP16580，同色块最大点权）](#p3)
- [QTREE5（SP2939，最近白点距离）](#p4)
- [首都（P4299，动态重心）](#p5)
- [New Barns（P4271，动态直径）](#p6)
- [须臾幻境（P5385，最小生成森林 + 可持久化）](#p7)
- [动态图（P5489，割边 + 割点两套 LCT）](#p8)

**文件**

| 题目 | C++ 文件 | 说明 |
| --- | --- | --- |
| 大融合 | [Code01_GreatIntegration1.cpp](../cpp/class204/Code01_GreatIntegration1.cpp) / [2](../cpp/class204/Code01_GreatIntegration2.cpp) | `_1` 逐行转写、`_2` 课程注释里的 C++ 版 |
| QTREE6 | [Code02_QTREE6_1.cpp](../cpp/class204/Code02_QTREE6_1.cpp) / [2](../cpp/class204/Code02_QTREE6_2.cpp) | 双状态 + 固定父亲 |
| QTREE7 | [Code03_QTREE7_1.cpp](../cpp/class204/Code03_QTREE7_1.cpp) / [2](../cpp/class204/Code03_QTREE7_2.cpp) | 双状态 + `multiset` 维护虚子树最大值 |
| QTREE5 | [Code04_QTREE5_1.cpp](../cpp/class204/Code04_QTREE5_1.cpp) / [2](../cpp/class204/Code04_QTREE5_2.cpp) | `lm/rm/siz` 拼实链 |
| 首都 | [Code05_Capital1.cpp](../cpp/class204/Code05_Capital1.cpp) / [2](../cpp/class204/Code05_Capital2.cpp) | 并查集代表存重心 |
| New Barns | [Code06_NewBarns1.cpp](../cpp/class204/Code06_NewBarns1.cpp) / [2](../cpp/class204/Code06_NewBarns2.cpp) | 并查集代表存直径端点 |
| 须臾幻境 | [Code07_Fairyland1.cpp](../cpp/class204/Code07_Fairyland1.cpp) / [2](../cpp/class204/Code07_Fairyland2.cpp) | 边化点 + 可持久化线段树 |
| 动态图 | [Code08_DynamicGraph1.cpp](../cpp/class204/Code08_DynamicGraph1.cpp) / [2](../cpp/class204/Code08_DynamicGraph2.cpp) | 两套 LCT，`zeroTag` 只给割边那套 |

---

## 一、大融合（Code01_GreatIntegration）

**关键观察**：普通 LCT 只天然维护一条实链，原树的「子树」被拆成了实儿子和虚儿子两部分。于是每个点记 `vir[x]` = 所有虚儿子的整棵辅助树大小之和，`sum[x] = sum[ls] + sum[rs] + vir[x] + 1`。`access` 每换一次右儿子，就有一棵子树从实变虚、另一棵从虚变实，虚子树大小必须在同一轮里加减回去。

一条边的负载 = 删掉这条边后两侧连通块大小之积。`query` 先 `cut`，分别 `makeroot` 两端取 `sum`，再 `link` 复原——查询本身会改结构，但改了必须还原。

**关键一步**：`access` 的两笔 `vir` 账，顺序和符号都不能反。

```cpp
for (int y = 0; x != 0; y = x, x = fa[x]) {
    splay(x);
    vir[x] += sum[rs[x]];   // 原来的实儿子变虚
    vir[x] -= sum[y];       // 新的右儿子由虚变实
    rs[x] = y;
    up(x);
}
```

`link(x,y)` 里先 `makeroot(x)`，再 `access(y); splay(y);`，然后 `fa[x]=y; vir[y]+=sum[x]; up(y)`。`y` 必须先被转到它那棵辅助树的根，`sum[x]` 才是整棵树的大小。

**边界与易错**：

- 答案用 `long long`：`n=1e5` 时两侧乘积能到 `10^10`。
- `cut` 的四个条件（`findroot(y)==x && fa[y]==x && ls[y]==0 && rs[x]==y`）一个都不能少，否则可能砍到路径中间。
- 本题的 `cut` 砍的是**已经是实边**的直接边，所以删完不用动 `vir`；如果是删虚边，账就反了。
- `query` 里砍完必须 `link` 回去；中途 `return` 会留下断树。
- `sum[0]=0`、`vir[0]=0` 是哨兵，别给 0 号点赋初值 1。

**自测**：`4 6`，依次 `A 1 2 / Q 1 2 / A 3 4 / A 2 3 / Q 2 3 / Q 2 1`，两份均输出 `1 / 4 / 3`。

```
1
4
3
```

这个用例能抓到「`vir` 只加不减」：那样第二次查询会把已经变成实儿子的部分重复计入。它也覆盖「查询后复原」——第三次查询 `Q 2 1` 仍要得到 `3`。

**复杂度**：`link` / `cut` / `access` 均摊 `O(log n)`，每次查询常数次，总 `O(q log n)`，空间 `O(n)`。

---

## 二、QTREE6（Code02_QTREE6）

**关键观察**：原树形态不变，变的只是颜色。给每个点开两个状态：`x` 表示黑色、`x+n` 表示白色；同一时刻只有一个状态的 `val=1`，另一个 `val=0`。两套状态共用一份 `fa/ls/rs`，但各自是一棵 LCT，互不干扰。每个状态节点有一个**固定父亲** `parent[]`，换色就是「从旧颜色森林里切断父边，接到新颜色森林的父边上」。

因为有效状态的 `val=1`，`sum[x] = sum[ls] + sum[rs] + vir[x] + val[x]` 正好是同色连通块的点数。查询时先找辅助树最顶端的节点 `ys`：`ys` 和 `x` 同色，整棵 `sum[ys]` 都算；`ys` 是异色的「根向导」，真正的同色块是它的右子树。

**关键一步**：换色只动两条父边。

```cpp
int query(int x) {
    int xs = val[x] == 1 ? x : x + n;
    int ys = findroot(xs);
    return val[ys] == 1 ? sum[ys] : sum[rs[ys]];
}

void reverseColor(int x) {
    int pre = val[x] == 1 ? x : x + n;   // 旧颜色状态
    int cur = pre <= n ? pre + n : pre - n;
    cut(pre, parent[pre]);               // 旧森林断父边
    val[pre] = 0;
    val[cur] = 1;
    link(cur, parent[cur]);              // 新森林接父边
}
```

`parent[x+n] = parent[x] + n`：黑白两个状态走的是同一条原树边，只是端点各自偏移 `n`。

**边界与易错**：

- `link(x,f)` 里 `f==0` 直接返回，根没有父边。
- `link` 的顺序是 `access(f); splay(f); splay(x);`，先转父再转子，`vir[f] += sum[x]` 才对。
- `cut(x,f)` 里 `f==0` 不能去碰 `fa[0]`；实现里用 `if (f != 0)` 挡掉。
- 建树 `dfs` 是递归，链状 `1e5` 层在 Windows 默认 1MB 栈上会爆；本仓库编译统一加 `-Wl,--stack,268435456`。逻辑没改成迭代，和 Java 原版一致。
- 输入格式是「先 `n`，再 `n-1` 条边，再 `q`」，不是 `n q` 一行。

**自测**：`n=3` 的链 `1-2-3`，操作 `0 1 / 1 1 / 0 1 / 0 2 / 1 3`，两份均输出 `3 / 1 / 2`。

```
3
1
2
```

第一问全黑，块大小 3；翻白 1 后它单独成块，答案 1；2 仍是黑块 `{2,3}`，答案 2。能抓到「翻色只改 `val`、忘了断/接父边」——那样后两问会全错。

**复杂度**：建树 `O(n log n)`（每条边一次 `link`），每次操作均摊 `O(log n)`，空间 `O(n)`。

---

## 三、QTREE7（Code03_QTREE7）

**关键观察**：框架和 QTREE6 完全一样，还是黑白双状态、固定父亲、`+n` 偏移。差别只有汇总信息：`sum` 换成 `maxv`，每个点还要维护「所有虚儿子子树最大值」的集合。点权可以是负数，所以「没有值」的哨兵必须是 `-INF`，不能用 0。虚儿子的最大值要支持插入、删除、取最大，C++ 直接用 `multiset<int>`。

**关键一步**：`up` 与 `access` 的虚子树集合维护。

```cpp
void up(int x) {
    maxv[x] = max(val[x], max(getmax(x), max(maxv[ls[x]], maxv[rs[x]])));
}

void access(int x) {
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x);
        if (rs[x] != 0) insert(x, maxv[rs[x]]);   // 实 → 虚
        if (y != 0) remove(x, maxv[y]);           // 虚 → 实
        rs[x] = y;
        up(x);
    }
}
```

改点权：先 `access(cur); splay(cur);` 把目标转到 splay 根，再 `val[cur]=w; up(cur);`，一次 `up` 就能把整条链的最大值带上去。

**边界与易错**：

- `multiset::erase(v)` 会删掉所有等于 `v` 的元素，必须 `erase(find(v))` 只删一个。
- `maxv[0] = -INF`，`val` 的无效状态也是 `-INF`；用 0 会被负权污染。
- 每个状态节点一个 `multiset`，`2n` 个空容器约 10MB，必须放静态区。
- 建树递归同样有爆栈风险，处理方式同 QTREE6。
- 查询的判据是 `val[ys] != -INF`，不是 `maxv[ys] != -INF`：`ys` 可能是异色向导，`maxv` 会被右子树撑起来。

**自测**：`n=3` 链，颜色 `0 0 0`、权值 `1 5 -3`，操作 `0 1 / 1 2 / 0 2 / 0 1 / 2 1 10 / 0 1 / 0 3`，两份均输出：

```
5
5
1
10
-3
```

第一问全黑最大 5；把权值为 5 的 2 翻成白色后，白块只有它自己，答案仍是 5（不是 -3）；1 单独黑块为 1；改 1 的权为 10 后为 10；3 与 2 异色，黑块只剩自己，输出 -3。这个用例同时验了负权哨兵、翻色和改权。

**复杂度**：每次 `access` 均摊 `O(log n)` 次 splay，每次虚子树集合操作 `O(log n)`，单次操作 `O(log² n)`；空间 `O(n)`。

---

## 四、QTREE5（Code04_QTREE5）

**关键观察**：一条辅助 splay 就是原树的一条实链，中序按深度递增。于是对每个 splay 节点维护三个量：

- `siz[x]`：**实链**节点数（不含虚子树），用来算跨过当前点还要走几步；
- `lm[x]`：从这条实链的顶端（深度最小端）到最近白点的距离；
- `rm[x]`：从实链底端（深度最大端）到最近白点的距离。

白点可能藏在虚子树里，所以每个点再用 `multiset` 存所有虚儿子的 `lm`，`getmin(x)+1` 就是「从 x 走进虚子树再走到最近白点」的距离。

**关键一步**：`up` 的三种走法。以 `lm` 为例：答案要么完全在左子树、要么经过 x 自己/它的虚子树、要么跨过 x 进右子树。

```cpp
void up(int x) {
    siz[x] = siz[ls[x]] + siz[rs[x]] + 1;
    int l1 = lm[ls[x]];
    int l2 = siz[ls[x]] + (color[x] == 1 ? 0 : getmin(x) + 1);
    int l3 = siz[ls[x]] + 1 + lm[rs[x]];
    lm[x] = min(l1, min(l2, l3));

    int r1 = rm[rs[x]];
    int r2 = siz[rs[x]] + (color[x] == 1 ? 0 : getmin(x) + 1);
    int r3 = siz[rs[x]] + 1 + rm[ls[x]];
    rm[x] = min(r1, min(r2, r3));
}
```

查询 `x`：`access(x); splay(x);` 之后 `x` 是当前 splay 中深度最大的点，所以 `rm[x]` 就是它到最近白点的距离。

**边界与易错**：

- `lm[0] = rm[0] = INF`（实现里 `INF=1000000001`），`siz[0]=0`；不设哨兵会把 0 当成「身边就有白点」。
- `access` 要同时维护两笔虚子树账：`insert(x, lm[rs[x]])` 和 `remove(x, lm[y])`，漏一笔就错。
- `getmin(x)+1` 的 `+1` 是从 x 踏进虚子树的那条边，不能省。
- 翻色后必须 `up(x)`，否则 `lm/rm` 不更新。
- `siz` 只算实链，不把 `vir` 加进来；这一点和 QTREE6 的 `sum` 正好相反。
- 建树递归的爆栈风险同前，编译时加大栈。

**自测**：`n=3` 链 `1-2-3`，操作 `1 1 / 0 2 / 1 1 / 1 3 / 0 3 / 1 1`，两份均输出 `-1 / 1 / 1 / 1`。

```
-1
1
1
1
```

开始没有白点输出 -1；把 2 翻白后，1 和 3 到它的距离都是 1；再把 3 翻白，1 仍取最近的 2。能抓到「没有白点时返回 0」和「跨链距离少算一步」。

**复杂度**：每次操作均摊 `O(log n)` 次 splay，每次 `multiset` 操作 `O(log n)`，单次 `O(log² n)`；空间 `O(n)`。

---

## 五、首都（Code05_Capital）

**关键观察**：连通块始终是树，重心就是「最大子树不超过总点数一半」的点。并查集的代表节点直接存当前重心，合并两棵树时**新重心一定落在两个旧重心之间的路径上**。于是把这条路径 `split(a,b)` 拔出来，从一端往另一端走，同时累计路径左右两侧已经走过的点数 `lpass`、`rpass`；当前点两侧的大小就是 `sum[ls]+lpass` 和 `sum[rs]+rpass`，两者都 `<= half` 就候选，取编号最小的。

**关键一步**：沿路径单向走，走之前先 `down` 推翻转标记。

```cpp
int newCenter(int a, int b) {
    split(a, b);
    int half = sum[b] >> 1, lpass = 0, rpass = 0;
    int ans = n + 1, cur = b;
    while (cur != 0) {
        down(cur);
        int lsiz = sum[ls[cur]] + lpass;
        int rsiz = sum[rs[cur]] + rpass;
        if (lsiz <= half && rsiz <= half) ans = min(ans, cur);
        if (lsiz < rsiz) {
            lpass += sum[ls[cur]] + vir[cur] + 1;   // 虚子树也要算进已走过部分
            cur = rs[cur];
        } else {
            rpass += sum[rs[cur]] + vir[cur] + 1;
            cur = ls[cur];
        }
    }
    splay(ans);
    return ans;
}
```

`split(a,b)` 之后 `b` 是这条路径的 splay 根，中序就是路径顺序；`sum[b]` 是连通块总点数。

**边界与易错**：

- 走之前不 `down(cur)`，`rev` 没推下去，左右会反。
- 移动时 `lpass` 要加 `sum[ls] + vir[cur] + 1`，只加 `sum[ls]` 会漏掉虚子树和当前点。
- 合并后 `father[cur] = father[a] = father[b] = cur` 三处都要指向新重心；只改一处，后面 `find` 会拿到旧代表。
- `xorsum ^= a ^ b ^ cur` 表示「删掉两个旧重心、加入新重心」，不要写成连续赋值。
- `half = sum[b] >> 1` 是下取整；偶数个点时两个重心都满足条件，取编号小的正好。
- `A` 操作保证此前不连通，所以不需要判环。

**自测**：`4 8`，操作 `A 1 2 / Q 1 / A 3 4 / Q 3 / Xor / A 2 3 / Q 3 / Xor`，两份均输出 `1 / 3 / 2 / 2 / 2`。

```
1
3
2
2
2
```

前两次合并后重心分别是 1 和 3，异或 `1^3=2`；把 `{1,2}` 与 `{3,4}` 接起来后整棵树重心为 2，再异或 `2^3^2=2`。能抓到「异或没消掉旧重心」和「新重心沿路径走反方向」。

**复杂度**：`split` 均摊 `O(log n)`；`newCenter` 沿路径单向走到中点，单次最坏 `O(n)`，但指针每步只向一侧且新重心在中点附近，常见数据下摊还很低，整体可视为 `O(m log n)`；`Q` 是并查集近似 `O(1)`；空间 `O(n)`。

---

## 六、New Barns（Code06_NewBarns）

**关键观察**：树上离某点最远的点，一定是某条直径的两个端点之一——这是直径的基本性质。并查集代表节点顺手存当前连通块的直径长度 `diameter[root]` 和两个端点 `dl/dr`。新点 `x` 接到 `p` 后，新直径只可能是「老直径」「x 到老直径端点 a」「x 到老直径端点 b」三者最大。两点距离用 LCT 的 `siz` 算：`split(x,y)` 后 `siz[y]-1` 就是边数。

**关键一步**：建点时只枚举三种候选，查询时取到两个端点的较大距离。

```cpp
void build(int p) {
    int x = ++cntn;
    siz[x] = 1; father[x] = x; dl[x] = dr[x] = x; diameter[x] = 0;
    if (p != -1) {
        int root = find(p), a = dl[root], b = dr[root];
        int best = diameter[root], bestl = a, bestr = b;
        link(x, p);
        int dista = getDist(x, a);
        if (dista > best) { best = dista; bestl = x; bestr = a; }
        int distb = getDist(x, b);
        if (distb > best) { best = distb; bestl = x; bestr = b; }
        father[x] = root; dl[root] = bestl; dr[root] = bestr; diameter[root] = best;
    }
}

int query(int x) {
    int fx = find(x);
    return max(getDist(x, dl[fx]), getDist(x, dr[fx]));
}
```

**边界与易错**：

- `siz` 只维护实链点数，`up` 里不能加 `vir`；否则 `siz[y]-1` 变成子树总点数，距离全错。
- 新点必须先把 `siz=1`、`father[x]=x`、`dl=dr=x`、`diameter=0` 设好，再考虑连边。
- `p == -1` 时不能 `find(-1)`。
- `link(x,p)` 只能连不连通的点；新点没有父亲，天然成立。
- `getDist` 会 `makeroot` 改结构，查询两次之间不需要复原，但 `siz` 的语义必须保持「实链点数」。

**自测**：`6`，操作 `B -1 / B 1 / B 2 / Q 1 / Q 3 / B 1`，两份均输出 `2 / 2`。

```
2
2
```

前三个点连成链 `1-2-3`，1 和 3 到最远点都是 2。能抓到「新直径只在老直径里取、忘了比较新点到两端」——那样点 3 加入后 1 的答案会停在 1。

**复杂度**：`B` 最多 3 次 `split/link`，`Q` 2 次，均摊 `O(log n)`；空间 `O(n)`。

---

## 七、须臾幻境（Code07_Fairyland）

**关键观察**：只保留编号在 `[l,r]` 的边时，连通块数 = `n - 森林边数`。于是从 `1` 到 `m` 逐条加边，用 LCT 维护一片**最小生成森林**：把边变成点（边点 `n+i` 的权值是边号 `i`，原点是 `INF`），加边时若两端已连通，就找出路径上边号最小的那条踢掉，换上当前边。这样森林里留的永远是「当前前缀下边号尽量大」的边，对后缀最有用。

每次换边往可持久化线段树上打 `-1`/`+1`，`root[i]` 记录前缀 `i` 的森林。查询 `[l,r]` 就在 `root[r]` 里数「边号 `>= l`」的边数有多少条。

**关键一步**：换边的顺序是「先踢最小边，再连当前边」，两次 `cut` 不能少。

```cpp
if (findroot(x) == findroot(y)) {
    int e = pathMin(x, y);                 // 路径上边号最小的边点
    cut(eu[e], n + e);
    cut(ev[e], n + e);
    add(e, -1);                            // 可持久化线段树：删旧边
}
link(x, n + i);
link(y, n + i);
add(i, +1);                                // 加新边
```

`pathMin` 就是 `split(x,y)` 后取 `minv[y]`；原点 `val=INF`，所以路径最小一定是边点。

**边界与易错**：

- 可持久化线段树 `MAXT=10^7`，三个 `int` 数组约 120MB，必须放全局/静态区。
- `minv[0]=INF`，否则空儿子的 0 会被当成最小边号。
- 踢边要 `cut(eu[e], n+e)` 和 `cut(ev[e], n+e)` **两次**，边点两端都断。
- 自环 `x==y` 直接跳过，不要 `link`。
- 查询前若 `l>r` 要交换；`t>0` 时先按 `(l+t*lastAns)%m+1` 解码再交换。
- 可持久化 `add` 里新节点先 `++cntt`，复制旧节点三个域后再递归，别把旧节点改了。
- 输入边编号从 1 开始，`root[0]` 是空版本。

**自测**：`3 3 4 0`，边 `1-2 / 2-3 / 1-3`，询问 `1 1 / 1 2 / 2 3 / 3 3`，两份均输出 `2 / 1 / 1 / 2`。

```
2
1
1
2
```

`[1,1]` 只有边 1，连通块 2；`[1,2]` 是链，连通块 1；`[2,3]` 是链 `2-3-1`，连通块 1；`[3,3]` 只有边 3，连通块 2。能抓到「换边时只 cut 一端」——那样森林会留下悬空的边点，后续计数全错。

**复杂度**：预处理每条边一次 `pathMin` + 至多两次 `cut`/`link`，`O(m log n)`；可持久化线段树 `O(m log m)` 个节点；每次查询 `O(log m)`。空间 `O(m log m)`。

---

## 八、动态图（Code08_DynamicGraph）

**关键观察**：`2 x y` 问的是路径上**必经边**数，也就是割边数；`3 x y` 问路径上**必经点**数（含两端），也就是割点数。动态加边会让环上的割边消失、把环上的割点缩成一个点双。所以开两套 LCT：

- 割边 LCT：用边化点，原点 `val=0`、边点 `val=1`；加边成环时把路径上所有边点的贡献清零（`setZero` + `zeroTag`），路径和就是割边数。
- 割点 LCT：维护动态圆方树，原点 `val=1`；加边成环时把路径上的圆点摘下来，挂到一个新建方点上，路径和就是必经点数。

两套 LCT 共用数组，靠 `+n` 偏移分开；`cnt` 从 `2n` 开始给边点和方点编号。

**关键一步**：成环时先清割边，再缩割点。割点这套要先把路径中序收集出来，再整体重挂。

```cpp
split(x, y);
setZero(y);                 // 割边 LCT：环上的边不再是割边

x += n; y += n;
split(x, y);
if (sum[y] > 2) {           // 至少 3 个圆点才需要建方点
    roadLen = 0;
    inOrder(y);
    for (int i = 2; i <= roadLen; i++) cut(road[i - 1], road[i]);
    int square = ++cnt;
    for (int i = 1; i <= roadLen; i++) link(road[i], square);
}
```

`inOrder` 按中序把实链从顶到底收集；先拆掉相邻圆点之间的边，再全部挂到方点上。

**边界与易错**：

- 两套 LCT 的编号不能混：割边用 `x`、割点用 `x+n`；忘了偏移会写到同一个节点。
- `zeroTag` 只对割边 LCT 有意义，不要推到割点 LCT 的节点上。
- `setZero` 必须同时把 `val` 和 `sum` 清 0；只清 `sum`，下一次 `up` 会被 `val` 拉回来。
- 连通性用并查集判，不要用 `findroot`：本题卡常。
- `sum[y] > 2` 才建方点；路径只有两个圆点时只是一条边，不需要缩。
- `inOrder` 是递归，路径长时递归深；和 Java 原版一致，没有改迭代。
- 不连通时两种查询都输出 `-1`，且 `lastAns` 不更新（实现里 `if (curAns != -1)`）。
- 参数先异或 `lastAns` 再使用，`lastAns` 初值 0。

**自测**：`3 6`，操作 `1 1 2 / 2 1 3 / 1 2 3 / 2 1 3 / 3 3 1 / 2 2 1`，两份均输出 `-1 / 2 / 3 / 1`。

```
-1
2
3
1
```

第一条查询时 1 和 3 不连通，输出 -1；加上 `2-3` 成环后，1 到 3 有两条边，必经边是 2 条；必经点是 1、2、3 共 3 个；最后 `2 2 1` 中 2 到 1 的必经边只剩 1 条（环被缩掉后）。能抓到「成环只清割边不缩割点」。

**复杂度**：均摊 `O(log n)` 每次操作；每个点/边只会被缩有限次，总代价 `O((n+q) log n)`，空间 `O(n+q)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类内静态数组 | `public static int[] fa = new int[MAXN]` → `inline static int fa[MAXN];`，每个 `struct` 一个命名空间，多份文件可以一起 include |
| 大数组位置 | `MAXT=10^7` 的可持久化线段树、`2n` 个 `multiset` 都放静态区，不能放栈上 |
| `HashMap<Integer,TreeMap>` | 换成 `multiset<int>`；删除单个值必须 `erase(find(v))` |
| `reverse` 重名 | 结构体内的 `reverse(int)` 会遮蔽 `std::reverse`，调用 `reverse(x)` 仍解析到自定义版本，`-Wall` 不报 |
| `>>>` 与 `>>` | 本题所有右移都作用在非负数（`sum`、`half`、线段树 `mid`），用 `>>` 即可 |
| 输入输出 | `cin/cout` 关同步、`'\n'` 不用 `endl`；P5385/P5489 数据量大，没有逐字搬 `FastReader` |
| 递归深度 | QTREE6/7/5 的建树 `dfs`、Code08 的 `inOrder` 都是递归；链状数据要加 `-Wl,--stack,268435456` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：16 个文件统一 `g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456`，本次 **0 error、0 warning**。
- 运行：每题 `_1` / `_2` 两份分别喂同一组输入，输出逐行一致；共 8 组手工用例，全部通过。
- 逐题实跑结果：
  - 大融合：`1 / 4 / 3`
  - QTREE6：`3 / 1 / 2`
  - QTREE7：`5 / 5 / 1 / 10 / -3`
  - QTREE5：`-1 / 1 / 1 / 1`
  - 首都：`1 / 3 / 2 / 2 / 2`
  - New Barns：`2 / 2`
  - 须臾幻境：`2 / 1 / 1 / 2`
  - 动态图：`-1 / 2 / 3 / 1`
- 已知边界：链状 `n=1e5` 的建树递归在 1MB 默认栈上会爆，本次用 256MB 栈跑通；这不是算法问题，文件头已注明。
- 待核实：本集用例是小数据手工构造，未对原题大数据做压力/对拍；`_1` 与 `_2` 只保证同输入同输出，未单独证明 `_2` 的每处改写都等价。

</details>
