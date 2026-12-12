# 201【挺难】Link-Cut Tree（动态树）

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

七道洛谷题，一套 LCT 板子反复改汇总信息、改操作语义。前四题练板子和它的简化变体，后三题练"换维护值"。

## 文件索引

| 文件 | 题目 | 考点 |
| --- | --- | --- |
| Code01_LCT1.cpp / Code01_LCT2.cpp | 洛谷 P3690 动态树 | 标准 LCT：连边、删边、改点权、路径异或和 |
| Code02_DynamicLCA1.cpp / Code02_DynamicLCA2.cpp | 洛谷 SP8791 Dynamic LCA | 简化版 LCT：单根树，无 rev，access 返回最后接上的点 |
| Code03_CaveSurvey1.cpp / Code03_CaveSurvey2.cpp | 洛谷 P2147 洞穴勘测 | 只维护连通性，Connect / Destroy / Query |
| Code04_Conflict1.cpp / Code04_Conflict2.cpp | 洛谷 P3950 部落冲突 | 断边、恢复边，判断两点连通 |
| Code05_OTOCI1.cpp / Code05_OTOCI2.cpp | 洛谷 P4312 OTOCI | 点权和，bridge / penguins / excursion |
| Code06_Bounce1.cpp / Code06_Bounce2.cpp | 洛谷 P3206 弹飞绵羊 | 哨兵点 + 子树节点数，改边前先 cut |
| Code07_Network1.cpp / Code07_Network2.cpp | 洛谷 P2173 Network | C 张 LCT 分颜色，节点重编号，最大点权 |

每题的 `_1` 和 `_2` 是同一份代码的两种形态：`_1` 是 Java 版，`_2` 是作者贴在 `.java` 里的 C++ 版。两者逻辑完全一致，转写后两个文件都是独立的 C++17 程序，都能单独编译运行。

## Code01 LCT1 / LCT2 —— 洛谷 P3690

### 题意

n 个点，每点有权值。m 条操作：0 x y 求 x 到 y 路径上的点权异或和；1 x y 连边；2 x y 删边；3 x v 把 x 的点权改成 v。保证任何时候边都是森林。

### 核心思想

就是 LCT 板子。`split(x, y)` 先 `makeroot(x)` 再 `access(y)`，最后把 y 转到它所在辅助树根，此时 y 的辅助树刚好是 x 到 y 的整条路径，`xorsum[y]` 就是答案。

两类基本操作：

- `makeroot(x)`：`access(x)` 之后 x 到根的路径全在一棵辅助树里，给 x 打上翻转标记，x 变成根。
- `link(x, y)`：先 `makeroot(x)` 再判 `findroot(y) != x`；`cut(x, y)`：先 `makeroot(x)`，再判 `findroot(y) == x && fa[y] == x && !ls[y]`，满足才是直连边。

### 关键代码

```cpp
inline void up(int x) { xorsum[x] = xorsum[ls[x]] ^ xorsum[rs[x]] ^ arr[x]; }

inline void access(int x) {
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x, 0);
        rs[x] = y;
        up(x);
    }
}
inline void makeroot(int x) { access(x); splay(x, 0); reverse(x); }
inline void split(int x, int y) { makeroot(x); access(y); splay(y, 0); }

inline void link(int x, int y) { makeroot(x); if (findroot(y) != x) fa[x] = y; }
inline void cut(int x, int y) {
    makeroot(x);
    if (findroot(y) == x && fa[y] == x && ls[y] == 0) { fa[y] = rs[x] = 0; up(x); }
}
```

### 复杂度

单次操作均摊 O(log n)，总 O(m log n)。空间 O(n)。

### 易错点

- `cut` 必须先 `makeroot(x)`，然后靠 `fa[y] == x && ls[y] == 0` 确认是直连边，否则会把不该断的边断掉。
- 改点权要先 `splay(x)` 让 x 到辅助树根，改完 `up(x)`，否则路径上的汇总值是旧的。
- 本题的 op0 没有判是否连通，直接 `split` 后输出 `xorsum[y]`，因为题目保证查询时两点连通。
- `splay(x, 0)` 的第二个参数是目标父亲，别写成 `splay(x, fa[x])`；先把 x 到根的整条右链压进栈再一路 down，不然翻转标记会错序。

## Code02 DynamicLCA1 / DynamicLCA2 —— 洛谷 SP8791

### 题意

初始 n 个孤立点。m 条操作：link x y 把 x 变成 y 的儿子（保证 x 是所在树根且两棵树不同）；cut x 砍掉 x 和它父亲之间的边；lca x y 求 x、y 的最近公共祖先。

### 核心思想

这题不需要换根，因为树是带方向长下去的，`makeroot` 会破坏"谁是父亲"的结构，所以整份代码里**没有 rev**，也**没有 up**。

关键在 `access` 返回值：从 x 一路上跳，每次把 x 所在的辅助树 splay 上来，接上上一轮的那棵，循环结束时 `ans` 保存的是"最后一个被接上的点"，也就是 x 原树上到根路径的顶端。第一次 `access(x)` 把 x 的路径摊开，第二次 `access(y)` 返回的就是两条路径第一次重合的点，即 LCA。

### 关键代码

```cpp
inline int access(int x) {
    int ans = 0;
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x);
        rs[x] = y;
        ans = x;
    }
    return ans;
}
// 让 x 成为 y 的孩子，保证 x 是所在树的根且两树不连通
inline void makeson(int x, int y) { access(x); splay(x); fa[x] = y; }
// 切断 x 和原树父亲之间的边，保证 x 不是根
inline void cutfa(int x) { access(x); splay(x); fa[ls[x]] = 0; ls[x] = 0; }
// 第二次 access 的返回值就是 lca
inline int lca(int x, int y) { if (x == y) return x; access(x); return access(y); }
```

### 复杂度

单次操作均摊 O(log n)，总 O(m log n)。

### 易错点

- 必须特判 `x == y`，否则 `access(x)` 之后再 `access(y)` 已经把 y 到根的路径改过，答案不对。
- `cutfa` 里要 `fa[ls[x]] = 0; ls[x] = 0;`，漏掉第二句 x 还挂着一个假儿子。
- `makeson` 不能写成标准的 `makeroot(x); fa[x] = y;`——这里树有父子方向，翻转了就全乱。
- 因为没打 rev，splay 时也就不需要 down 翻转标记，但 rotate 里 `lr` 的判断（是左儿子还是右儿子）不能省。

## Code03 CaveSurvey1 / CaveSurvey2 —— 洛谷 P2147

### 题意

n 个点，m 条操作：Connect x y 连边；Destroy x y 删边；Query x y 问是否连通，输出 Yes / No。

### 核心思想

把 LCT 当并查集用，但不支持回退的双向断边，并查集做不到。`Connect` 就是 `link`，`Destroy` 就是 `cut`，`Query` 比较 `findroot(x)` 和 `findroot(y)`。

这题有 rev（因为要 `makeroot`），但没有汇总信息，所以 `up` 可以留空或者只做翻转标记相关的事。

### 关键代码

```cpp
inline void link(int x, int y) { makeroot(x); if (findroot(y) != x) fa[x] = y; }

inline void cut(int x, int y) {
    makeroot(x);
    if (findroot(y) == x && fa[y] == x && ls[y] == 0) { fa[y] = rs[x] = 0; up(x); }
}

inline int findroot(int x) {
    access(x); splay(x, 0); down(x);
    while (ls[x]) { x = ls[x]; down(x); }
    splay(x, 0);
    return x;
}
```

### 复杂度

单次操作均摊 O(log n)，总 O(m log n)。

### 易错点

- `findroot` 里一路向左走之前必须 `down(x)` 把翻转标记推下去，否则走的是翻转前的旧结构。
- 找到根后要把它 splay 上去，保证均摊复杂度，不然退化。
- `Destroy` 给的边一定存在，但为了稳还是在 `cut` 里做三件事的判定。

## Code04 Conflict1 / Conflict2 —— 洛谷 P3950

### 题意

n 个点给定 n−1 条边，是一棵树。m 条操作：C x y 表示 x 与 y 之间开战（这条边不能走）；U x 表示第 x 场战争结束（边恢复通行）；Q x y 问 x 到 y 是否可达，输出 Yes / No。

### 核心思想

既然断边、恢复边都是"整条边"，那就干脆把森林交给 LCT：开战时 `cut(x, y)`，结束时再 `link(x, y)` 回来，查询就是 `findroot` 是否相同。

为了 U 操作能找回边，用一个计数器 `cutc` 顺序记录每次 C 的 (x, y)：`cutx[++cutc] = x; cuty[cutc] = y;`。事件编号从 1 开始，U x 直接取第 x 条。

### 关键代码

```cpp
for (int i = 1, x, y; i <= m; i++) {
    string op = ...;
    if (op == "C") {
        x = read(), y = read();
        cut(x, y);
        cutx[++cutc] = x;
        cuty[cutc] = y;
    } else if (op == "U") {
        x = read();
        link(cutx[x], cuty[x]);
    } else {
        x = read(), y = read();
        cout << (findroot(x) == findroot(y) ? "Yes" : "No") << '\n';
    }
}
```

### 复杂度

单次操作均摊 O(log n)。n、m 到 3×10^5，总 O(m log n)。数组开到 300001。

### 易错点

- MAXN 是 300001 而不是常用的 100001，开小了直接越界。
- 事件编号从 1 开始自增，`++cutc` 放在赋值之前。
- 开战不会重复（题面给定），所以不用判重；U 也只对应一次恢复。
- 树边是 n−1 条，先 `link` 建树再处理操作。

## Code05 OTOCI1 / OTOCI2 —— 洛谷 P4312

### 题意

n 个点带点权。三种操作：bridge a b 若 a、b 不连通输出 yes 并连边，否则输出 no；penguins a x 把 a 的点权改成 x（**不输出**）；excursion a b 输出 a 到 b 路径的点权和，不连通输出 impossible。

### 核心思想

标准 LCT，只是把汇总量从异或换成加法：`sum[x] = sum[ls] + sum[rs] + arr[x]`。查询 `split(a, b)` 之后取 `sum[b]`。

这题的坑不在 LCT，在输出格式：`penguins` 是静默改权，`bridge` 输出小写 yes/no，`excursion` 不连通输出 impossible。

### 关键代码

```cpp
inline void up(int x) { sum[x] = sum[ls[x]] + sum[rs[x]] + arr[x]; }

// bridge
if (findroot(x) == findroot(y)) cout << "no" << '\n';
else { cout << "yes" << '\n'; link(x, y); }
// penguins：只改权，不输出
else if (op == "penguins") { splay(x); arr[x] = y; up(x); }
// excursion
else {
    if (findroot(x) != findroot(y)) cout << "impossible" << '\n';
    else { split(x, y); cout << sum[y] << '\n'; }
}
```

### 复杂度

单次操作均摊 O(log n)。点权非负，答案可能超过 int，用 long long 存 `sum` 更稳。

### 易错点

- `penguins` 不打印任何东西，多打一行全盘错。
- `bridge` 只在真正连上时输出 yes，不连通才连。
- `excursion` 走 `findroot` 判连通，别直接 `split` 就输出（不连通时 `sum[y]` 是 y 自己那棵子树的怪值）。
- 把 `up` 里的异或换成加法时，别忘了 `arr[x]` 也要算进去，只写 `sum[ls] + sum[rs]` 会漏掉自己。

## Code06 Bounce1 / Bounce2 —— 洛谷 P3206

### 题意

n 只绵羊排成一排，第 i 只羊会把来客弹到 i + force[i] 的位置，越界表示弹飞。m 条操作：1 x 问从 x 出发弹多少次会被弹飞；2 x y 把第 x 只羊的弹力改成 y。**输入里羊的下标是 0 基**。

### 核心思想

加一个虚拟点 n+1 代表"被弹飞"，每只羊向 `min(i + force[i], n+1)` 连一条有向边，整张图是一片森林且每条边都指向远处。

`up` 维护的是子树节点数 `siz[x] = siz[ls] + siz[rs] + 1`。查询时 `split(x, n+1)`，x 到 n+1 的路径节点数减 1 就是弹跳次数。

改弹力时，先 `cut(x, min(x + force[x], n+1))` 断开旧边，再改 `force[x]`，再 `link` 新边。

### 关键代码

```cpp
for (int x = 1; x <= n + 1; x++) siz[x] = 1;
for (int x = 1; x <= n; x++) {
    force[x] = read();
    link(x, min(x + force[x], n + 1));
}
for (int i = 1; i <= m; i++) {
    int op = read(), x = read() + 1;   // 输入 0 基，节点 1 基
    if (op == 1) {
        split(x, n + 1);
        cout << siz[n + 1] - 1 << '\n';
    } else {
        int y = read();
        cut(x, min(x + force[x], n + 1));
        force[x] = y;
        link(x, min(x + force[x], n + 1));
    }
}
```

### 复杂度

单次操作均摊 O(log n)。n、m 到 2×10^5，数组开 200002。

### 易错点

- 输入下标 0 基，读进来要 `+1`；建边时用的是 `x + force[x]`，别把加过的 x 再套一遍。
- `min(..., n + 1)` 一定不能省，越界会访问到数组外。
- 答案要减 1：`siz[n+1]` 把哨兵点自己也数进去了。
- 改弹力必须"先 cut 旧边、再改 force、再 link 新边"，顺序反了就断错边。
- 节点编号到 n+1，所有数组和循环上界都要跟着到 n+1。

## Code07 Network1 / Network2 —— 洛谷 P2173

### 题意

n 个点、m 条边，每个点有点权，边有颜色（颜色 0 到 C−1，C ≤ 10）。q 条操作：0 x v 把 x 的点权改成 v（所有颜色上同步改）；1 x y c 尝试把 x-y 这条边的颜色改成 c；2 c x y 在颜色 c 的子图里求 x 到 y 路径上的最大点权，不连通输出 −1。改色有四种结果，分别对应四种输出。

### 核心思想

每种颜色各有一张 LCT，节点重编号成 `node(c, x) = c * n + x`，于是最多 10n 个点，一次 `splay` 只影响一种颜色，互不干扰。

三块辅助信息：

- 边色表 `edgeColor`，键用 `edge(x, y) = min << 32 | max` 把无序点对压成一个 long long，查一条边当前是什么颜色。
- `nodeDegree` 记录每个点在该颜色下的度数，用来判"换色后度数超 2"。
- `maxv` 汇总路径最大点权。

改色流程按题面顺序判：没有这条边 → "No such edge."；已经是这个颜色 → "Success."（不重复连）；某端点在该色下已度 2 → "Error 1."；同色里 x、y 已经连通（换色会成环）→ "Error 2."；否则先 `disconnect(p, x, y)` 再 `connect(c, x, y)` 并输出 "Success."。

### 关键代码

```cpp
inline int node(int c, int x) { return c * n + x; }
inline long long edge(int x, int y) {
    int a = std::min(x, y), b = std::max(x, y);
    return (1LL * a) << 32 | b;
}
inline void up(int x) { maxv[x] = std::max(std::max(maxv[ls[x]], maxv[rs[x]]), arr[x]); }

inline int updateEdge(int x, int y, int c) {
    auto it = edgeColor.find(edge(x, y));
    if (it == edgeColor.end()) return 3;          // No such edge.
    int p = it->second;
    if (p == c) return 4;                        // Success.
    if (nodeDegree[node(c, x)] >= 2 || nodeDegree[node(c, y)] >= 2) return 1;  // Error 1.
    if (findroot(node(c, x)) == findroot(node(c, y))) return 2;               // Error 2.
    disconnect(p, x, y);
    connect(c, x, y);
    return 4;                                    // Success.
}
```

### 复杂度

点数是 C·n（C ≤ 10），单次操作仍均摊 O(log(Cn))，总 O(q log n) 带个常数 10。

### 易错点

- `node(c, x)` 里 c 从 0 开始，别写成 `(c+1)*n`，否则越界。
- `edge` 的键必须用 `1LL << 32`，用 int 移位会溢出；两条边颜色表共用一张表，键冲突就全乱。
- 改点权要遍历全部 C 种颜色同步改，只改一种会得到错的最大值。
- 四种返回值的顺序就是题面的判定顺序，特别是"已经是 c 色"要排在"度 ≥ 2"前面，否则会误报 Error 1。
- 查询不连通返回 −1，不是 0。
- `maxv` 是"路径上点的最大值"，`arr` 是点权本身，`up` 里两者都要参与，初始化时两张表都要赋成点权。

## C++ 移植要点

- Java 的 `int[] fa = new int[MAXN]` 全改成定长数组；LCT 的六七个数组都是百万级，一律放全局（本集用 `struct 类名` 包 `inline static` 成员），不放栈上。
- `FastReader` / `PrintWriter` 换成 `cin` + `ios::sync_with_stdio(false); cin.tie(nullptr);`，输出统一 `'\n'`，不用 `endl`。
- `boolean[] rev` → `bool rev` 数组；`HashMap<Long,Integer>` → `unordered_map<long long, int>`。
- `splay(x, 0)` 的第二个参数是目标父亲，0 表示转到根，别丢参数。
- 全部是迭代写法，没有递归，不存在爆栈问题。
- 保留了原作者的命名：`lr`、`isroot`、`makeson`、`cutfa`、`nodeDegree`、`cutx/cuty/cutc` 都按原样。

## 正确性验证

- 14 个文件全部 `g++ -std=c++17 -Wall -O2` 编译通过，0 warning 0 error。
- 每道题用独立暴力（BFS 模拟森林 + 直接算路径）做对拍，7 题 × 60 组随机数据，`_1` 与 `_2` 两个版本输出都与暴力一致。
- 手工小数据抽查：
  - Code01：权值 1 2 4，连边、查询、改权 8、删边后，输出 3 / 7 / 13 / 9。
  - Code03：连 1-2、查、断、再查、查 1 1，输出 Yes / No / Yes。
  - Code05：权值 1 2 3，bridge 后 excursion 输出 6，改权 5、连 3 后输出 9；不连通查询输出 impossible。
  - Code06：n=4 弹力 1 1 1 4，查询 0 号羊输出 4，查询 1 号输出 3，把 3 号羊弹力改成 4 后输出 1。

## 本集小结

LCT 就一套板子，题目差别只在三处：汇总信息写什么（异或 / 和 / 最大值 / 节点数）、是否需要 rev（单根有向树不要）、以及"边"怎么映射成"点"（多颜色重编号、哨兵点、long long 边键）。把这三点换对，剩下的都是抄。