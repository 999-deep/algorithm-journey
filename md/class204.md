# 204【挺难】LCT 动态树

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集全是 LCT（Link-Cut Tree）。前四题是「树上维护颜色 / 子树信息」，后四题是「动态图 + 多套 LCT 并存」。套路就那几块：`access` 打通到根的偏序链、`splay` 转上去、旋转标记 `rev` 维护、虚子树 `vir` 单独记账。真正难的是每题要往 `up()` 里塞什么汇总信息，以及什么时候该在 `access` 里补一笔 `vir` 的加减。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 大融合 | 洛谷 P4219 | [Code01_GreatIntegration1.cpp](../cpp/class204/Code01_GreatIntegration1.cpp) / [2](../cpp/class204/Code01_GreatIntegration2.cpp) | ACM：`n q`，`A x y` 加边、`Q x y` 查边负载 |
| QTREE6 - Query on a tree VI | 洛谷 SP16549 / SPOJ QTREE6 | [Code02_QTREE6_1.cpp](../cpp/class204/Code02_QTREE6_1.cpp) / [2](../cpp/class204/Code02_QTREE6_2.cpp) | ACM：`n` + 边表 + `q`，`0 x` 查同色块大小、`1 x` 换色 |
| QTREE7 - Query on a tree VII | 洛谷 SP16580 / SPOJ QTREE7 | [Code03_QTREE7_1.cpp](../cpp/class204/Code03_QTREE7_1.cpp) / [2](../cpp/class204/Code03_QTREE7_2.cpp) | ACM：`n` + 边表 + 颜色行 + 权值行 + `q` |
| QTREE5 - Query on a tree V | 洛谷 SP2939 / SPOJ QTREE5 | [Code04_QTREE5_1.cpp](../cpp/class204/Code04_QTREE5_1.cpp) / [2](../cpp/class204/Code04_QTREE5_2.cpp) | ACM：`n` + 边表 + `q`，`0 x` 换色、`1 x` 查最近白点距离 |
| 首都 | 洛谷 P4299 | [Code05_Capital1.cpp](../cpp/class204/Code05_Capital1.cpp) / [2](../cpp/class204/Code05_Capital2.cpp) | ACM：`n m`，`A x y` / `Q x` / `Xor` |
| New Barns | 洛谷 P4271 | [Code06_NewBarns1.cpp](../cpp/class204/Code06_NewBarns1.cpp) / [2](../cpp/class204/Code06_NewBarns2.cpp) | ACM：`q`，`B p` 建点、`Q x` 查最远距离 |
| 须臾幻境 | 洛谷 P5385（强制在线） | [Code07_Fairyland1.cpp](../cpp/class204/Code07_Fairyland1.cpp) / [2](../cpp/class204/Code07_Fairyland2.cpp) | ACM：`n m q t` + 边表 + `q` 次 `l r` |
| 动态图 | 洛谷 P5489（强制在线） | [Code08_DynamicGraph1.cpp](../cpp/class204/Code08_DynamicGraph1.cpp) / [2](../cpp/class204/Code08_DynamicGraph2.cpp) | ACM：`n q`，`1/2/3 x y`，参数要异或上次答案 |

> 每题两份：`_1` 是原 java 版的逐行转写（结构体成员 + 静态函数），`_2` 是原 java 文件里被注释掉的 C++ 版，去注释整理后编译通过。两份逻辑完全一致，压测对拍输出也一致。

---

## 一、大融合（Code01_GreatIntegration）

**题意**：P4219。`n` 个孤立点，`A x y` 连边（保证此前不连通，所以全程是森林）、`Q x y` 问这条边的负载 = 两侧连通块大小之积。

**思路推导（保留原作者思路）**：LCT 只能天然维护「一条实链」上的信息，子树大小的信息要靠虚子树单独记。于是 `sum[x] = sum[ls] + sum[rs] + vir[x] + 1`，`vir[x]` 记 x 所有虚儿子的 `sum` 之和。`access` 过程中父亲的右儿子会换人，这时要补账：

```cpp
for (int y = 0; x != 0; y = x, x = fa[x]) {
    splay(x);
    vir[x] += sum[rs[x]];   // 原实儿子变虚 → 计入
    vir[x] -= sum[y];       // 新右儿子由虚变实 → 扣掉
    rs[x] = y;
    up(x);
}
```

求一条边的负载就是「把这条边砍掉，再分别取两边的连通块大小」。所以 `query` 里 `cut(x,y)` → `makeroot(x)` 取 `sum[x]` → `makeroot(y)` 取 `sum[y]` → 再 `link(x,y)` 复原，返回两者相乘（`long long`）。

**复杂度**：`link` / `query` 都是均摊 `O(log n)`，总 `O(q log n)`。

**易错点**：

- 乘积一定用 `long long`，`10^5 × 10^5 = 10^10` 早就爆 `int`。
- `link` 里必须 `access(y); splay(y);` 之后才能 `vir[y] += sum[x]`，否则 `sum[x]` 可能还不是整棵树的大小。
- `cut` 判合法四条件不能少（`findroot(y)==x`、`fa[y]==x`、`ls[y]==0`、`rs[x]==y`），少一条就可能把非直接边砍掉。
- `query` 里砍完必须复原，否则后面的操作全乱。

---

## 二、QTREE6（Code02_QTREE6）

**题意**：SPOJ QTREE6。`n` 点树，初始全黑。`0 x` 输出 x 所在同色连通块点数，`1 x` 翻转 x 的颜色。

**思路推导（保留原作者思路）**：给每个点开两个状态：`x` 表示黑、`x+n` 表示白。两套颜色共用同一份 LCT 数组，但彼此独立；同一时刻只有一个状态是「有效」的（`val` 为 1，另一个为 0）。原树的形态不动，所以每个状态节点有一个**固定父亲** `parent[]`，换色就是「从旧颜色的森林里断掉父边、接到新颜色的森林里」。

有效状态的 `val=1`，于是 `sum[x] = sum[ls] + sum[rs] + vir[x] + val[x]` 正好是这块连通块的点数。查询时先找到所在辅助树的最顶节点 `ys`：如果 `ys` 和 x 同色，整棵树都算；否则 `ys` 是异色的「根向导」，答案取 `sum[rs[ys]]`。

**关键代码**：

```cpp
int query(int x) {
    int xs = val[x] == 1 ? x : x + n;
    int ys = findroot(xs);
    return val[ys] == 1 ? sum[ys] : sum[rs[ys]];
}

void reverseColor(int x) {
    int pre = val[x] == 1 ? x : x + n;
    int cur = pre <= n ? pre + n : pre - n;
    cut(pre, parent[pre]);     // 旧颜色断父边
    val[pre] = 0;
    val[cur] = 1;
    link(cur, parent[cur]);    // 新颜色接父边
}
```

**复杂度**：建树 `O(n log n)`，每次操作均摊 `O(log n)`。

**易错点**：

- `link(x, f)` 里先 `access(f); splay(f); splay(x);` 再 `vir[f] += sum[x]`，顺序反了 `vir` 就记错。
- `parent[x+n] = parent[x] + n`，一个点的黑白两状态父边是同一条原树边。
- `cut(x, f)` 里 `f==0` 时不能真去 `fa[0]`，要判掉。
- **深坑**：`dfs` 递归建树，链状数据递归 `1e5` 层会爆栈（本机 Windows 默认 1MB 栈、`n=20000` 的链就崩了）；原 java 也是递归，按约定没改成迭代，若换环境请在文件头注释处改手写栈。
- 本题输入第一行是 `n`，之后 `n-1` 条边，再一行 `q`；不是 `n q`。

---

## 三、QTREE7（Code03_QTREE7）

**题意**：SPOJ QTREE7。给出每个点的初始颜色和点权。`0 x` 输出同色连通块最大点权，`1 x` 翻转颜色，`2 x w` 改点权。

**思路推导（保留原作者思路）**：和 QTREE6 同一套「双状态」框架，只是汇总信息从「点数」换成「最大值」。点权可能是负数，所以「无值」的哨兵用 `-INF`（`maxv[0] = -INF`），不能用 0。

虚儿子的子树最大值要支持「加入 / 删除 / 取最大」，java 用 `TreeMap<值, 次数>` 计数；C++ 里就是 `multiset<int>`：

```cpp
void up(int x) {
    maxv[x] = max(val[x], max(getmax(x), max(maxv[ls[x]], maxv[rs[x]])));
}
void access(int x) {
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x);
        if (rs[x] != 0) vir[x].insert(maxv[rs[x]]);  // 实 → 虚
        if (y != 0) vir[x].erase(vir[x].find(maxv[y])); // 虚 → 实
        rs[x] = y;
        up(x);
    }
}
```

改点权：`access(cur); splay(cur); val[cur] = w; up(cur);`——把目标转到 splay 根上再改，一次 `up` 就能沿路更新。

**复杂度**：`O(log n)` 均摊，`multiset` 每次 `O(log n)`。

**易错点**：

- `multiset::erase(v)` 会删掉**所有**等于 v 的元素，必须 `erase(find(v))` 只删一个。
- 哨兵必须 `-INF`，若用 0 且点权可为负，答案会被 0 污染。
- 每个状态节点一个 `multiset`，`200001` 个空 `multiset` 约 `9.6 MB` 静态区，别放栈上。
- 递归建树同样有爆栈风险（同 QTREE6）。

---

## 四、QTREE5（Code04_QTREE5）

**题意**：SPOJ QTREE5。初始全黑。`0 x` 翻转颜色，`1 x` 输出 x 到最近白点的距离，没有白点输出 -1。原题卡常数，作者明说 java 版过不去、C++ 版能过。

**思路推导（保留原作者思路）**：一条辅助 splay 就是一条实链，链上节点深度递增。于是维护两个值：`lm[x]` = 从实链**顶点**（深度最小端）出发到最近白点的距离；`rm[x]` = 从**底点**（深度最大端）出发到最近白点的距离。`siz[x]` 是实链节点数（不含虚子树），用来把「跳到另一半」的步数算进去。

`up` 是整题核心，课上重点图解了决策过程——答案只可能来自三种走法：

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

`vir[x]` 是 `multiset<int>`，装每个虚儿子子树的 `lm`；`getmin(x)+1` 就是从 x 钻进虚子树后的距离。查询：`access(x); splay(x);` 之后 x 是当前 splay 里深度最大的点，所以答案就是 `rm[x]`。

**复杂度**：`O(log n)` 均摊（带 `multiset` 额外一个 log）。

**易错点**：

- `lm[0] = rm[0] = INF`（`INF = 1000000001`），`siz[0]=0`；哨兵不给对，`min` 会取到 0 得出「白点在身边」。
- `access` 里要同时管两笔账：新变虚的 `insert(x, lm[rs[x]])`、新变实的 `remove(x, lm[y])`，漏一个就错。
- 翻转颜色后必须 `up(x)`，否则 `lm/rm` 不更新。
- `getmin(x)+1` 的 `+1` 是「从 x 走进虚子树的那条边」，别漏。
- **深坑**：`dfs` 递归深度 = 树高，链状数据会爆栈（本机 `n=20000` 的链能过、`1e5` 悬）。

---

## 五、首都（Code05_Capital）

**题意**：P4299。`n` 个孤立点。`A x y` 连边（保证不连通）、`Q x` 输出 x 所在连通块的重心、`Xor` 输出所有连通块重心编号的异或和。多个重心取编号最小的。

**思路推导（保留原作者思路）**：连通块是树，重心就是那个「最大子树不超过一半」的点。并查集的代表节点直接存重心，合并时**新重心一定落在两个旧重心之间的路径上**，所以 `split(a, b)` 把这条路径拔出来后，从一端往另一端走，边走边记「左边已经走过多少点 `lpass`、右边 `rpass`」，当前位置 `cur` 的两侧大小就是 `sum[ls[cur]] + lpass` 和 `sum[rs[cur]] + rpass`；两者都 `<= half` 就候选，取编号最小。

```cpp
int newCenter(int a, int b) {
    split(a, b);
    int half = sum[b] >> 1, lpass = 0, rpass = 0, ans = n + 1, cur = b;
    while (cur != 0) {
        down(cur);
        int lsiz = sum[ls[cur]] + lpass;
        int rsiz = sum[rs[cur]] + rpass;
        if (lsiz <= half && rsiz <= half) ans = min(ans, cur);
        if (lsiz < rsiz) { lpass += sum[ls[cur]] + vir[cur] + 1; cur = rs[cur]; }
        else             { rpass += sum[rs[cur]] + vir[cur] + 1; cur = ls[cur]; }
    }
    splay(ans);   // 新重心转上去，保平衡
    return ans;
}
```

**复杂度**：`A` 操作 `O(log n)`（`newCenter` 是沿路径走一次的单调过程），`Q` 是并查集近似 `O(1)`。

**易错点**：

- 走之前必须 `down(cur)`，把翻转标记推下去，否则左右搞反。
- 移动时 `lpass` 加的是 `sum[ls] + vir[cur] + 1`——**虚子树也算**，只加 `sum[ls]` 会漏。
- `father[cur] = father[a] = father[b] = cur` 三个都要指到新重心，只改一个会导致后续 `find` 拿到旧重心。
- `xorsum ^= a ^ b ^ cur` 是「删掉两个旧重心、加上新重心」，别写成交替赋值。
- `ans` 初值 `n+1`、`half` 用 `>>1`（偶数点时两个重心都满足条件，取小正好）。

---

## 六、查询最远距离（Code06_NewBarns）

**题意**：P4271。初始没有点。`B p` 新建一个点连到 p（`p=-1` 表示独立点），`Q x` 输出 x 到所在连通块最远点的距离。

**思路推导（保留原作者思路）**：树上「某点最远点」一定是直径两端之一，经典结论。所以并查集上顺手维护每个连通块的直径 `diameter[root]` 和两个端点 `dl/dr`。新点 x 接到 p 以后，新直径只可能是「老直径」或「x 到 a」「x 到 b」——枚举三种取最大即可。两点距离靠 LCT 维护的 `siz`（实链点数）算：`split(x,y)` 后 `siz[y]-1` 就是边数。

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

**复杂度**：每次建点 3 次 `split`，`O(log n)`；每次查询 2 次 `split`。

**易错点**：

- `siz` 只用「实链点数」，`up` 里**不能**加 `vir`，否则 `siz[y]-1` 算出来的是子树总点数，距离全错。这和前一题正好相反。
- 新点必须先把 `siz[x]=1`、`father[x]=x`、`dl=dr=x`、`diameter=0` 设好，再考虑连边。
- `p == -1` 时不要 `find(-1)`。
- `link` 只能连不连通的点，这里天然成立（新点没有父亲）。

---

## 七、须臾幻境（Code07_Fairyland）

**题意**：P5385，强制在线。`n` 点 `m` 边（编号 1..m），每次问 `l r`：只保留编号在 `[l, r]` 里的边时，图有几个连通块。参数要用上次答案按题面规则解码。

**思路推导（保留原作者思路）**：连通块数 = `n - 保留下来的边数`（保留的边若成环不增加连通块，所以真正要统计的是「生成森林里留下的边」）。做法：从左到右逐条加边，用 LCT 维护**最小生成森林**——把边变成点（`n+i`，权值是边号 `i`，原点是 `INF`），加边时若两端已连通，就找出路径上**边号最小**的那条踢掉，这样森林里永远保留「当前前缀下尽量大的边号」，也就是对后缀最有用的一批。每次加边 / 删边都往可持久化线段树上打一个 ±1，版本 `root[i]` 记录前缀 i 的森林。

查询 `[l, r]` 就在 `root[r]` 版本里数「边号 `>= l` 的边」有多少条：

```cpp
int query(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) return num[i];
    int ans = 0, mid = (l + r) >> 1;
    if (jobl <= mid) ans += query(jobl, jobr, l, mid, tl[i]);
    if (jobr > mid)  ans += query(jobl, jobr, mid + 1, r, tr[i]);
    return ans;
}
```

**复杂度**：预处理每条边一次 `pathMin` + 两次 `cut`/`link`，`O(m log n)`；可持久化线段树 `O(m log m)` 个节点；每次查询 `O(log m)`。空间 `O(m log m)`。

**易错点**：

- `MAXT = 10^7`（三条 `int` 数组 = 120MB），必须放全局/静态区，放栈上直接崩。
- 原点是 `INF`（无效值），边点是边号；`up` 取 `min` 时 `minv[0]` 也要是 `INF`。
- 踢边要 `cut(eu[e], n+e)` 和 `cut(ev[e], n+e)` **两次**，边点两侧都断。
- 两个端点相同（`x == y`）的自环直接跳过，不要 `link`。
- `l > r` 要交换；`t > 0` 时先按 `(l + t*lastAns) % m + 1` 解码再交换。
- 可持久化线段树 `add` 里的 `i` 是旧版本编号，新节点 `rt = ++cntt` 后先复制三个域再递归。

---

## 八、LCT 与动态图（Code08_DynamicGraph）

**题意**：P5489，强制在线。`1 x y` 加无向边（可能已连通），`2 x y` 输出 x 到 y 路径上**必经边**数量，`3 x y` 输出**必经点**数量（含两端），不连通输出 -1。参数异或上次答案。

**思路推导（保留原作者思路）**：必经边 = 路径上的割边个数，必经点 = 路径上的割点个数（两端必算）。动态加边下割边会「被环吃掉」，割点则会把一个环缩成一个点双。所以开两套 LCT：割边 LCT 用边化点维护割边数，割点 LCT 维护动态圆方树。

- 加边且原来不连通：割边 LCT 建边点（`val=1`）分别连两端；割点 LCT 直接圆点连圆点。
- 加边且已连通：先 `split(x,y); setZero(y);` 把路径上所有边点贡献清零（`zeroTag` 懒标记），这一步「吃掉」了环上所有割边；再在割点 LCT 里把路径上的点收集中序出来，全部摘下来挂到一个新方点上。

```cpp
void inOrder(int x) {          // 中序 = 实链从顶到底
    if (x != 0) {
        down(x);
        inOrder(ls[x]);
        road[++roadLen] = x;
        inOrder(rs[x]);
    }
}

void addEdge(int x, int y) {
    /* ... 不连通：建边点、连两边、割点LCT连圆点 ... */
    split(x, y); setZero(y);           // 割边LCT：环上的边不再是割边
    x += n; y += n;
    split(x, y);
    if (sum[y] > 2) {                  // 路径上至少 3 个点才需要缩
        roadLen = 0; inOrder(y);
        for (int i = 2; i <= roadLen; i++) cut(road[i - 1], road[i]);
        int square = ++cnt;
        for (int i = 1; i <= roadLen; i++) link(road[i], square);
    }
}
```

`sum[y]` 在割点 LCT 里就是「路径上必经点数量」，`sum[y]` 在割边 LCT 里就是「路径上必经边数量」（非割边贡献已被清零）。

**复杂度**：均摊 `O(log n)` 每次操作；缩点时每个点/边只会被缩有限次，总代价仍是 `O((n+q) log n)`。

**易错点**：

- 两套 LCT 共用数组：割边 LCT 用 `x`，割点 LCT 用 `x+n`，`cnt` 从 `2n` 开始给边点和方点编号；忘记 `+n` 就会写到同一个节点上。
- `zeroTag` 只对割边 LCT 有意义，别把它推到割点 LCT 的节点上（两套数组共用，但落点不同）。
- `setZero` 必须把 `val` 和 `sum` 一起清 0，只清 `sum` 会在后续 `up` 里被 `val` 拉回来。
- 连通性用**并查集**判，别用 `findroot`——本题卡常，用 LCT 判会超时。
- `sum[y] > 2` 的判定：路径只有两个圆点时（单纯一条边）不需要建方点。
- `inOrder` 是递归，路径很长时递归深，与 java 一致，没改迭代。

---

## C++ 移植要点

1. **类内静态数组**：`public static int[] fa = new int[MAXN]` → `inline static int fa[MAXN];`（C++17 inline 变量），既不用类外定义也不会重定义。
2. **大数组一律静态**：`MAXT = 10^7` 的可持久化线段树（120MB）、`200001` 个 `multiset`（约 10MB）都放全局/静态区，栈上放不下。
3. **`HashMap<Integer, TreeMap<>>` → `multiset<int>`**：原 java 用「值 → 次数」的有序表，C++ 直接用 `multiset`；删除单个元素必须 `erase(find(v))`，`erase(v)` 会全删。
4. **`reverse` 重名**：结构体里 `reverse(int)` 会遮蔽 `std::reverse`，没问题；但 `_2` 全局版里 `reverse` 是重载，调用 `reverse(x)` 仍解析到自定义版本（`std::reverse` 要两个参数，不参与竞争），所以两种写法都能过 `-Wall`。
5. **`>>>` 与 `>>`**：本题集里所有 `>>` 都作用在非负数上（`sum`、`half = sum[b] >> 1`、线段树 `mid`），没有无符号需求的点；`int` 足够，无溢出。
6. **`PrintWriter` → `cout`**：`ios::sync_with_stdio(false); cin.tie(nullptr);`；`'\n'` 不用 `endl`（P5385、P5489 数据量大）。
7. **`FastReader` 手写快读**：没有逐字搬，改用关同步的 `cin`；P5385 的 `MAXT` 数组是瓶颈不是 IO。
8. **`boolean[] rev` → `bool rev[]`**：其余数组统一 `int`；`sta[]`（splay 的 pushdown 栈）保留原名。
9. **`main`**：每一份 `_1` / `_2` 都自带 `main` 读题目数据，`_1` 用 `#ifndef NO_MAIN` 包起来，方便 `#define NO_MAIN` 引入做多文件测试。
10. **递归不改迭代**：QTREE6 / QTREE7 / QTREE5 的建树 `dfs`、以及 Code08 的 `inOrder` 都是递归，文件头都写了注释；链状数据在栈小的环境下（比如 Windows 默认 1MB）会崩，换环境改手写栈即可，算法逻辑不动。

## 正确性验证

编译：`g++ -std=c++17 -Wall -O2`，16 个文件全部 **0 error 0 warning**。测试用两组脚本：手工小数据 + 随机对拍（Python 独立暴力），`_1` 与 `_2` 两份都必须过。

**手工用例（逐题手算核对）**

- 大融合：`4 6 / A 1 2, Q 1 2, A 3 4, A 2 3, Q 2 3, Q 2 1` → `1 4 3`。
- QTREE6：`n=3` 链，`0 1, 1 1, 0 1, 0 2, 1 3` → `3 1 2`。
- QTREE5：`n=3` 链，`1 1, 0 2, 1 1, 1 3, 0 3, 1 1` → `-1 1 1 1`。
- 首都：`4 8`，`A 1 2 / Q 1 / A 3 4 / Q 3 / Xor / A 2 3 / Q 3 / Xor` → `1 3 2 2 2`。
- NewBarns：`B -1 / B 1 / B 2 / Q 1 / Q 3 / B 1` → `2 2`。
- 须臾幻境（`t=0`）：`n=3,m=3` 边 `1-2,2-3,1-3`，询问 `[1,1] [1,2] [2,3] [3,3]` → `2 1 1 2`。
- 动态图：`3 6`，`1 1 2 / 2 1 3 / 1 2 3 / 2 1 3 / 3 3 1 / 2 2 1` → `-1 2 3 1`（含异或解码）。

**随机对拍**（每题 40–60 组，`n ≤ 8`，两份实现都比）

- QTREE6 / QTREE5：随机树 + 随机换色/查询，BFS 暴力算同色块大小、最近白点距离。
- QTREE7：随机颜色与点权（含负权），暴力扫同色块取最大值；含 `2 x w` 改权。
- 大融合：随机连边 + 随机查询树边，删边后两侧 BFS 数点数相乘。
- 首都：随机合并 + `Q`/`Xor`，暴力枚举连通块内每个点算距离和取最小（编号小优先）。
- NewBarns：随机构造森林，BFS 求最远距离。
- 须臾幻境：`t=0` 时随机小图，对每个询问暴力并查集只并 `[l,r]` 的边再数连通块。
- 动态图：随机加边 + 两种询问，暴力枚举「删掉每条边看 x、y 是否断开」数割边、枚举删点看是否断开数割点（`x==y` 时点答案记 1、边答案记 0）。

**边界**

- 大融合 `n=2` 单边反复查询 → 负载恒为 `1`。
- 动态图 `3 x x` 自查询 → 输出 `1`，`lastAns` 随之更新，后续解码仍正确。
- 链状树 `n=20000`（QTREE6）在本机 Windows 默认栈上爆栈（`0xC00000FD`），QTREE5 同规模能过；这是递归深度问题，不是算法错误，已在文件头与上文注明。

## 本集小结

- **虚子树要单独记账**：`sum[x]` 里加不加 `vir[x]`、`access` 里那两笔 `vir` 的加减，是全集的命门；QTREE5 反而用的是「实链点数」`siz`，别混。
- **双状态技巧**：一个点开黑白两份（`x` / `x+n`），共用一套 LCT 数组、固定父亲 `parent`，换色就是断旧边接新边——QTREE6/7 的骨架。
- **汇总信息的三种形态**：点数（大小）、最大值（可负，哨兵 `-INF`）、距离（`lm/rm` + `siz` 拼接）。改题只是换 `up()`。
- **重心 / 直径都是「合并时只用两个旧代表」**：重心在两旧重心路径上二分，直径只在「老直径」和「新点到两端」里取。并查集代表节点顺手存这些附加信息，省掉一整套数据结构。
- **多套 LCT 共用数组**：靠 `+n` 偏移分离（Code08），`cnt` 统一分配边点/方点编号；`zeroTag` 只对其中一套生效。
- **可持久化 + LCT**：Code07 用「最小生成森林」的思路把「区间内边数」变成「版本内前缀和」，是 LCT 少见的离线化用法。
- 16 份代码全部 `-Wall` 零警告，随机对拍与手算用例一致。