# 202【挺难】动态树 LCT：加乘、染色、三叉、涂色、边双缩点

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集 7 道题全是 LCT（动态树），而且不是重复刷模板：每道题都在模板上加一样东西——双标记、颜色段、传导状态、树剖+线段树、边双缩点、离线倒序。先把共用的 splay 骨架吃透，剩下七题就是「在 `up` / `down` / `effect` 里各写各的」。

## 文件索引

每道题两份 C++：`1` 是 java 版逐行转写（手写 FastReader、递归 dfs 全部保留原逻辑），`2` 是作者在 .java 里注释掉的 C++ 版整理出来的。两份逻辑等价，用来互相拍。

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 动态树的加和乘 | 洛谷 P1501 | [Code01_DynamicAddMul1.cpp](../cpp/class202/Code01_DynamicAddMul1.cpp) / [2](../cpp/class202/Code01_DynamicAddMul2.cpp) | ACM：`n q` / `n-1` 条边 / q 条 `+ * - /` 操作 |
| 染色 | 洛谷 P2486 | [Code02_Coloring1.cpp](../cpp/class202/Code02_Coloring1.cpp) / [2](../cpp/class202/Code02_Coloring2.cpp) | ACM：`n m` / n 个初始颜色 / `n-1` 条边 / m 条 `C`、`Q` |
| 三叉神经树 | 洛谷 P4332 | [Code03_TrigeminalTree1.cpp](../cpp/class202/Code03_TrigeminalTree1.cpp) / [2](../cpp/class202/Code03_TrigeminalTree2.cpp) | ACM：`n` / 每行 3 个儿子 / `2n+1` 个叶子值 / q 次翻转 |
| 树点涂色 | 洛谷 P3703 | [Code04_TreeDyeing1.cpp](../cpp/class202/Code04_TreeDyeing1.cpp) / [2](../cpp/class202/Code04_TreeDyeing2.cpp) | ACM：`n m` / `n-1` 条边 / m 条 `1 x`、`2 x y`、`3 x` |
| 星球联盟 | 洛谷 P10657 | [Code05_Alliance1.cpp](../cpp/class202/Code05_Alliance1.cpp) / [2](../cpp/class202/Code05_Alliance2.cpp) | ACM：`n m p` / m 条边 / p 条询问边 |
| 长跑 | 洛谷 P10658 | [Code06_Running1.cpp](../cpp/class202/Code06_Running1.cpp) / [2](../cpp/class202/Code06_Running2.cpp) | ACM：`n m` / n 个点权 / m 条 `1`、`2`、`3` |
| 航线规划 | 洛谷 P2542 | [Code07_Flight1.cpp](../cpp/class202/Code07_Flight1.cpp) / [2](../cpp/class202/Code07_Flight2.cpp) | ACM：`n m` / m 条边 / 若干操作 / `-1` 结束 |

---

## 零、七题共用的 LCT 骨架

**一句话**：把每条「实链」摊成一棵 splay，中序就是从上到下（从根到叶子）的顺序；`access(x)` 把 x 到根的路径变成一条实链，`makeroot` 用翻转标记把 x 顶上根，于是「路径操作」变成「一棵 splay 的整体操作」。

关键代码（以 P1501 的版本为例，其余六题只改 `up` / `effect` / `down`）：

```cpp
void up(int x) {                      // 子树的聚合信息
    siz[x] = siz[ls[x]] + siz[rs[x]] + 1;
    sum[x] = (sum[ls[x]] + sum[rs[x]] + arr[x]) % MOD;
}
bool isroot(int x) {                  // 认父不认子的那条虚边
    return ls[fa[x]] != x && rs[fa[x]] != x;
}
void rotate(int x) { /* 6 个指针 + 两次 up，注意换根前先接好 g 的儿子 */ }
void splay(int x) {
    int siz = 0; sta[++siz] = x;      // 先自底向上收好整条链
    for (int y = x; !isroot(y); y = fa[y]) sta[++siz] = fa[y];
    while (siz != 0) down(sta[siz--]);  // 再从上往下推干净标记
    while (!isroot(x)) {              // 三种 zig-zig / zig-zag
        int f = fa[x];
        if (!isroot(f)) { if (lr(x) == lr(f)) rotate(f); else rotate(x); }
        rotate(x);
    }
}
void access(int x) {                  // 核心：一层层换 preferred child
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x); rs[x] = y; up(x);
    }
}
void makeroot(int x) { access(x); splay(x); reverse(x); }
int findroot(int x) {                 // 找原树的根，顺便判连通
    access(x); splay(x); down(x);
    while (ls[x] != 0) { x = ls[x]; down(x); }
    splay(x); return x;
}
void split(int x, int y) { makeroot(x); access(y); splay(y); }   // y 的 splay = 路径 x~y
```

**易错点**：

- `splay` 必须先把**整条祖先链**的标记从上往下推完再旋转，只 `down(x)` 是不够的；这就是 `sta[]` 存在的唯一理由。忘了推标记，`rev` 会让左右儿子错位，答案看起来「随机」。
- `isroot` 判的是「不是父亲的孩子」，而不是「fa[x] == 0」。虚边的父亲指针还在，只是不作为儿子出现。
- `findroot` 往下走的时候每步都要 `down`，否则翻转标记没生效，会走到错误的叶子。
- `link` 之前一定要 `findroot` 判连通，`cut` 之后一定要 `up`。`cut` 的四条件（`findroot(y)==x && fa[y]==x && ls[y]==0 && rs[x]==y`）少一个就会误断别的边。

---

## 一、动态树的加和乘（Code01_DynamicAddMul1 / 2）

**题意**：洛谷 P1501。n 个点、点权初始全 1。`+ x y z` 路径加、`* x y z` 路径乘、`- x y a b` 断边再连边（保证之后还是树）、`/ x y` 查路径和 mod 51061。

**核心思想**：LCT 维护路径，每个 splay 节点带两个懒标记 `mulTag`、`addTag`，约定「标记的含义是：子树里的点先乘 mul 再加 add」。

```cpp
// 先乘后加，顺序不能反：乘法必须能吃进已有的加法标记
static void effect(int x, long long mul, long long add) {
    if (x != 0) {
        arr[x] = (arr[x] * mul + add) % MOD;
        sum[x] = (sum[x] * mul + siz[x] * add) % MOD;   // 关键：siz 是点数
        mulTag[x] = mulTag[x] * mul % MOD;
        addTag[x] = (addTag[x] * mul + add) % MOD;
    }
}
static void down(int x) {
    if (rev[x]) { reverse(ls[x]); reverse(rs[x]); rev[x] = false; }
    if (mulTag[x] != 1 || addTag[x] != 0) {
        effect(ls[x], mulTag[x], addTag[x]);
        effect(rs[x], mulTag[x], addTag[x]);
        mulTag[x] = 1; addTag[x] = 0;
    }
}
```

**复杂度**：每次操作摊还 `O(log n)`，总 `O((n+q) log n)`。

**易错点**：

- `sum[x] = sum[x]*mul + siz[x]*add` —— 加减的是 `siz[x]` 份，不是 1 份。这里最容易写成 `+add`。
- `addTag` 的更新顺序：`addTag = addTag*mul + add`，因为旧的加法标记要先被新乘法放大。
- `(siz[x] * add)` 里 `siz` 是 `int`、`add` 是 `long long`，C++ 里会自动提升为 long long，但如果你把 `add` 写成 `int` 就会溢出。
- `-` 操作直接 `cut(x,y); link(a,b)`，不要自己判断「先连后断还是先断后连」——`cut` 自带四条件判断，顺序错了会把树连成环。
- splay 里那个 `int siz = 0` 是**局部变量**（栈顶指针），和全局的 `siz[]` 同名不同物，原作者就这么写的，别顺手改名改错。

---

## 二、染色（Code02_Coloring1 / 2）

**题意**：洛谷 P2486。树上有颜色，连续同色算一段。`C x y z` 把路径染成 z，`Q x y` 问路径上有几段颜色。

**核心思想**：每个 splay 子树维护 `lcolor`（最左/最上端点的颜色）、`rcolor`（最右/最下端点的颜色）、`colorAns`（段数）。合并时只看两处接缝：左子树的右端 vs 本点、本点 vs 右子树的左端。

```cpp
static void up(int x) {
    lcolor[x] = ls[x] == 0 ? arr[x] : lcolor[ls[x]];
    rcolor[x] = rs[x] == 0 ? arr[x] : rcolor[rs[x]];
    colorAns[x] = colorAns[ls[x]] + colorAns[rs[x]] + 1;
    if (ls[x] != 0 && rcolor[ls[x]] == arr[x]) colorAns[x]--;   // 接缝 1
    if (rs[x] != 0 && arr[x] == lcolor[rs[x]]) colorAns[x]--;   // 接缝 2
}
static void reverse(int x) {          // 翻转后左右端互换，端色必须一起换
    if (x != 0) {
        int tmp = ls[x]; ls[x] = rs[x]; rs[x] = tmp;
        tmp = lcolor[x]; lcolor[x] = rcolor[x]; rcolor[x] = tmp;
        rev[x] = !rev[x];
    }
}
```

**复杂度**：`O((n+m) log n)`。

**易错点**：

- `reverse` 里**必须**交换 `lcolor/rcolor`。只调换左右儿子，`Q` 出来的段数就偏大——这是本题第一大坑。
- 染色标记用 `colorTag[x] == 0` 表示「没有标记」，所以颜色值从 1 开始。若题目颜色可能为 0，得换一个独立的 `bool`。
- 整段染成 z 之后，`colorAns = 1`、`lcolor = rcolor = z` 三件事要一起改。
- 查询 `split(x,y)` 之后直接读 `colorAns[y]`，不要再手动拼两端（y 的 splay 已经是整条路径）。

---

## 三、三叉神经树（Code03_TrigeminalTree1 / 2）

**题意**：洛谷 P4332。细胞点 1..n，每个固定 3 个儿子；信号点是叶子（编号 n+1..3n+1，共 2n+1 个），自带 0/1。细胞点的输出 = 三个儿子里占多数者。每次翻一个信号点，输出根的新输出。

**核心思想**：`cnt[x]` = 细胞 x 的儿子里输出为 1 的个数（0~3）。翻转一个叶子，只会让父链上一段「连续的 `cnt==1`（或 `cnt==2`）」整体平移一格，终点是第一个 `cnt != 1`（或 `!= 2`）的点。于是用 LCT 维护「从下往上第一个不等于 1 / 不等于 2 的位置」，一次翻转 `O(log n)`。

```cpp
static void up(int x) {                 // 从右到左找第一个不满足条件的点
    stop1[x] = stop1[rs[x]];
    if (stop1[x] == 0 && cnt[x] != 1) stop1[x] = x;
    if (stop1[x] == 0) stop1[x] = stop1[ls[x]];
    stop2[x] = stop2[rs[x]];
    if (stop2[x] == 0 && cnt[x] != 2) stop2[x] = x;
    if (stop2[x] == 0) stop2[x] = stop2[ls[x]];
}
static void effect(int x) {             // 只可能是 1<->2 互换
    if (x != 0) { cnt[x] ^= 3; int t = stop1[x]; stop1[x] = stop2[x]; stop2[x] = t; tag[x] = !tag[x]; }
}
static void change(int x) {
    sig[x] ^= 1;
    int delta = sig[x] == 1 ? 1 : -1;
    x = parent[x]; access(x); splay(x);
    int stop = delta == 1 ? stop1[x] : stop2[x];
    if (stop != 0) { splay(stop); effect(rs[stop]); cnt[stop] += delta; up(stop); }
    else { effect(x); ans ^= 1; }       // 整条实链都在传导，根的输出翻面
}
```

**复杂度**：建树拓扑排序 `O(n)`，每次翻转摊还 `O(log n)`。

**易错点**：

- `cnt[a] ^ 3` 只在「值域就是 {1,2}」时成立（`1^3=2`、`2^3=1`）。别把它当成通用取反。
- 有 `stop` 时做的是 `effect(rs[stop])` + `cnt[stop] += delta`，**不是** `effect(stop)`。后者会把翻转标记推给 stop 的左儿子（在 stop 上方的点），传导就串了。
- `change` 里 `x = parent[x]` 用的是**原树的父亲**，不是 splay 的 `fa[]`。这两个数组本题是分开的。
- 拓扑排序里只有细胞点才 `up(x)`；信号点没有 splay 儿子。
- 建树时只有细胞儿子才 `fa[x] = i`；信号叶子只挂 `parent[]`，不进辅助 splay。

---

## 四、树点涂色（Code04_TreeDyeing1 / 2）

**题意**：洛谷 P3703。初始所有点颜色互不相同，路径权值 = 路径上的颜色段数。`1 x` 把根到 x 染成一种新颜色、`2 x y` 查路径权值、`3 x` 查 x 子树里到根权值的最大值。

**核心思想**：同色段就是 LCT 的实链。`access(x)` 每次把某个 preferred child 换掉，等于「断掉一截同色段、接上一截」：旧的那截子树里所有点「到根的颜色数」+1，新接上的 −1。把这些加减丢到**树剖 + 线段树**上做区间加，点权 `val[u]` = u 到根的颜色数，则路径答案 `= val[x] + val[y] - 2*val[lca] + 1`。

```cpp
static void access(int x) {
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x);
        if (rs[x] != 0) add(mostl[rs[x]], 1);    // 被断掉的旧实链：+1
        if (y != 0)     add(mostl[y], -1);       // 新接上的实链：-1
        rs[x] = y; up(x);
    }
}
static int pathQuery(int x, int y) {
    int c = lca(x, y);
    int a = query(dfn[x], dfn[x], 1, n, 1);
    int b = query(dfn[y], dfn[y], 1, n, 1);
    int d = query(dfn[c], dfn[c], 1, n, 1);
    return a + b - (2 * d) + 1;
}
```

**复杂度**：`O((n+m) log² n)`（每次 access 摊还 O(log n) 次区间加，每次区间加 O(log n)）。

**易错点**：

- `add` 作用在**整棵子树**上（`dfn[x] .. dfn[x]+siz[x]-1`），不是单点；`mostl` 找的是 splay 子树里最靠上（dfn 最小）的点，因为一截实链的同色段在 dfs 序里不一定连续，但它的「最高点」的子树包含了整段。
- `1 x` 是「涂新颜色」，新颜色值要递增，不要写死某个常量。
- `up` 只维护 `mostl`，没有别的聚合量——所以这里 `access` 里不用 `up` 之外的东西。
- 树高 1e5 时 `dfs1/dfs2` 递归会爆栈：1 号文件换成了迭代的 `dfs3/dfs4`（用 `stau/staf/stat/stae` 模拟），2 号文件保留递归并已注明需要调大栈。
- `mostl[x] = ls[x] == 0 ? x : mostl[ls[x]]`：初始时每个点单独成 splay，`mostl` 就是自己。

---

## 五、星球联盟（Code05_Alliance1 / 2）

**题意**：洛谷 P10657。n 点 m 边，再依次加 p 条边。两点「同一联盟」⇔ 存在经过它们的环 ⇔ 同属一个边双连通分量。每次加边：不连通输出 `No`，连通输出该边双的点数。

**核心思想**：LCT 只管**森林**，边双用一个并查集 `father[]` 缩点：一个边双只留一个代表点，`nodeCnt[]` 记这个边双有几个原点。加边时如果两点已连通，说明成环，把 `x` 的 splay 右子树整段 `condense` 到 `x` 上。

```cpp
static void condense(int x, int root) {      // 递归遍历 splay，全并到 root
    if (x != 0) {
        father[x] = root;
        nodeCnt[root] += nodeCnt[x];
        condense(ls[x], root);
        condense(rs[x], root);
    }
}
static int link(int x, int y) {
    x = find(x); y = find(y);
    if (x == y) return nodeCnt[x];
    makeroot(x);
    if (findroot(y) != x) { fa[x] = y; return -1; }
    else { condense(rs[x], x); rs[x] = 0; return nodeCnt[x]; }
}
```

**复杂度**：每个点一生只会被 `condense` 一次，总摊还 `O((n+m+p) log n)`。

**易错点**：

- `access` 里 `x = find(x)`、`fa[x] = find(fa[x])` 两处都要跳并查集，否则会停在已经被缩掉的死点上。
- 已经同属一个边双（`find(x) == find(y)`）时直接返回 `nodeCnt[x]`，不要再去 `makeroot`。
- `condense` 是递归的，深度 = 当前 splay 的树高，摊还 O(log n) 级别；不要为了「保险」改成迭代，改了反而容易漏右子树。
- 本题没有聚合量（`siz`/`sum`），所以 `rotate` 里不写 `up`，`access` 里只改指针，别多写。

---

## 六、长跑（Code06_Running1 / 2）

**题意**：洛谷 P10658。初始 n 个孤立点带点权。`1 x y` 加边、`2 x y` 改点权、`3 x y` 给所有边临时定向，问 x 走到 y 最多收多少点权（重复经过只算一次）。

**核心思想**：边双内的点在环上，怎么定向都能走遍，所以边双可以缩成一个点，权值是点权和；缩完是森林，答案就是路径上所有「边双点」的权值和。比 05 多维护两个量：`sum[x]`（x 代表边双的点权和）、`sumOfSum[x]`（splay 子树的权和）。

```cpp
static void up(int x) {
    sumOfSum[x] = sumOfSum[ls[x]] + sumOfSum[rs[x]] + sum[x];
}
static void update(int x, int y) {           // 改点权：只改它所在的边双
    long long delta = y - arr[x];
    arr[x] = y;
    x = find(x);
    makeroot(x);
    sum[x] += delta;
    up(x);
}
static long long query(int x, int y) {
    x = find(x); y = find(y);
    if (findroot(x) != findroot(y)) return -1;
    split(x, y);
    return sumOfSum[y];
}
```

**复杂度**：`O((n+m) log n)`。

**易错点**：

- `link` 成环之后 `condense` 要把 `sum[root] += sum[x]` 累进去，然后 `rs[x] = 0; up(x);`——05 没有 `up`，本题必须有。
- `update` 用**增量** `delta`，而不是把 `sum[x]` 直接设成 y：边双里还有别的点。
- `query(x,x)` 要能返回单点点权（`split(x,x)` 后 `sumOfSum[x] = sum[x]`），这也是我测试里的一个用例。
- 「不连通输出 -1」要真的输出 `-1`，不是 `No`（05 是 `No`，别串题）。

---

## 七、航线规划（Code07_Flight1 / 2）

**题意**：洛谷 P2542。n 点 m 边，任何时刻图连通、无重边。`0 x y` 删边、`1 x y` 问 x~y 之间有多少条必经边（桥）。以 `-1` 结束操作。

**核心思想**：只删不加，倒着做就是只加边。先按「删到最后」的图建森林（边双缩点），再倒序处理：遇到删边就当加边（成环就缩），遇到查询就记答案（倒着填，最后正序输出）。答案 = 路径上边双个数 − 1。

```cpp
static void prepare() {                       // 离线：标出会被删的边
    for (int i = 1; i <= n; i++) { father[i] = i; ebcc[i] = 1; }
    for (int i = 1; i <= m; i++) edgeMap[key(ex[i], ey[i])] = i;
    for (int i = 1; i <= q; i++) {
        if (qop[i] == 0) deleted[edgeMap[key(qx[i], qy[i])]] = true;
        else queryCnt++;
    }
    for (int i = 1; i <= m; i++) if (!deleted[i]) link(ex[i], ey[i]);
}
// 倒序主循环
for (int i = q, j = queryCnt; i >= 1; i--) {
    int x = find(qx[i]), y = find(qy[i]);
    if (qop[i] == 0) link(x, y);
    else if (x == y) queryAns[j--] = 0;
    else { split(x, y); queryAns[j--] = ebcc[y] - 1; }
}
```

**复杂度**：`O((n+m+q) log n)`，外加一次 `map`/`unordered_map` 建表。

**易错点**：

- 输入是「若干条操作，最后单独一个 -1」，读法是 `while (op != -1) { 读 x y; cin >> op; }`，别写成先读条数。
- 边的哈希必须 `min/max` 归一化，否则 `(1,3)` 和 `(3,1)` 对不上：`key(x,y) = ((long long)min(x,y) << 32) | max(x,y)`。
- `queryAns` 是**倒着填**的，`j` 从 `queryCnt` 开始递减，最后正序输出。
- 两份的区别只有哈希容器：1 号 `unordered_map<long long,int>`，2 号 `map<pair<int,int>,int>`（作者原版）。
- 删边只在 `prepare` 里做一次；倒序循环里 `0` 操作是**加边**，别又删一遍。

---

## C++ 移植要点

1. **类字段 → `inline static`**：java 的 `public static int[] fa` 对应 `struct` 里的 `inline static int fa[MAXN];`，`MAXN` 用 `static constexpr`。成员函数保持 `static`，这样 `main` 里 `using C = Code01_...; C::link(x, y);` 就能直接调。
2. **FastReader → 关同步 cin**：原 java 每题都手写 `FastReader/PrintWriter`，C++ 侧统一 `ios::sync_with_stdio(false); cin.tie(nullptr);`，输出用 `'\n'` 不用 `endl`。
3. **数组不能放栈上**：LCT 动辄 `MAXN = 2e5`、三叉神经树开到 `1500003`，java 的 `int[]` 是堆上的；C++ 里必须写成全局或 `inline static` 成员，写进函数体会直接爆栈。
4. **`sta[]` 复用**：`splay` 里的祖先栈和全局的 `sta` 是同一个数组，只要不嵌套 splay 就是安全的。原作者这么省内存，照抄即可。
5. **局部 `int siz = 0`**：和全局 `siz[]` 同名，C++ 里内层遮蔽外层，合法但容易看晕；`-Wall` 不会报，注释里已标明。
6. **`boolean[]` → `bool[]`**：默认 false，和 java 一致；`rev`、`tag`、`deleted` 都靠这个默认值。
7. **哈希容器**：`HashMap<Long,Integer>` → `unordered_map<long long,int>`；`key` 里的 `((long)a << 32) | b` 要写 `static_cast<long long>(a) << 32`，否则 int 左移 32 位是未定义行为。
8. **递归**：`condense`（05/06/07）是递归，深度 = splay 树高，摊还 O(log n)，没有改迭代；04 的 `dfs1/dfs2` 是**原树**递归，1e5 链在 Windows 默认 1MB 栈上必爆，所以 1 号文件改成迭代 `dfs3/dfs4`，2 号保留递归并注明。
9. **C++ 重载**：04 里有 `add(int,int,int,int,int)`（线段树）和 `add(int,int)`（子树加）两个同名函数，靠参数个数区分，别改成一个名字。
10. **编译**：14 个文件全部 `g++ -std=c++17 -Wall -O2`，0 error 0 warning。题目链接写在文件头注释里，ACM 题提交时改类名 `Main`。

## 正确性验证

先按题意手算 7 组小数据（每组都独立推过答案，不是跑出来反填的）：

| 题 | 输入要点 | 期望输出 | 两版实测 |
| --- | --- | --- | --- |
| 01 | 2 点一树，点权全 1：`/ 1 2` → `+ 1 2 3` → `* 1 2 2` → `/ 1 2` | `2`、`16` | 一致 |
| 02 | 链 1-2-3，色 `1 1 2`；`Q 1 3`，`C 1 3 5`，`Q 1 3` | `2`、`1` | 一致 |
| 03 | n=2，细胞2 三个儿子全 1（输出 1），细胞1 = 1+1+0 → 输出 1；翻 3 号 → 0，再翻 4 号 → 1 | `0`、`1` | 一致 |
| 04 | 链 1-2-3：`3 1`=3，`2 2 3`=2，涂根到 3 后 `2 1 3`=1、`3 1`=1 | `3`、`2`、`1`、`1` | 一致 |
| 05 | 初始 1-2、3-4；问 (1,3)=No、(3,4)=2（重边成环）、(2,3)=4（三角形把全图并成一个边双） | `No`、`2`、`4` | 一致 |
| 06 | 点权 1 2 3，连成 1-2-3：`3 1 3`=6，点 2 改 10 后 =14；另一个用例不连通 → `-1` | `6`、`14`、`-1` | 一致 |
| 07 | 4 点成环，删 4-1 后是链 1-2-3-4：`1 1 3`=2 条桥；不删边时 =0 | `2`、`0` | 一致 |

再跑随机对拍：7 道题各写了一份**独立暴力**（01 用 BFS 找路径后逐点加乘、02 逐点染色数段、03 递归求多数、04 逐点改色后暴力数段、05/06 用「删一条边看还连不连通」判边双、07 对路径上每条边试删），两个版本各跑 25 轮（seed 2026）+ 40 轮（seed 777），随机 `n ≤ 8`，全部一致，没有一例分歧。

## 本集小结

- **LCT 的套路只有一套**：`isroot/lr/rotate/splay/access/makeroot/findroot/split/link/cut`，七道题都是在这套骨架上改 `up`、`effect`、`down`。先背骨架，再逐题看改了什么。
- **路径操作** = `split(x,y)` 之后对 `y` 的整棵 splay 打标记；**子树操作**（04）做不到，必须换成树剖 + 线段树，LCT 只负责「维护同色段」这件事。
- **边双缩点**（05/06/07）是三个字：`condense`。加边成环就把整条路径的 splay 并成一个点，每个点一生只被并一次，所以总复杂度还是 `O(n log n)`。
- **只删不加就离线倒着做**（07）；**只加不删就直接加**（05/06）。
- 细节坑集中在三处：`splay` 前有没有把整条链的标记推干净、`up` 里合并接缝时用子树端色还是自身色、`effect` 的先后顺序（先乘后加、先缩点后改指针）。
- 代码侧统一 `inline static` 静态数组 + 关同步 `cin/cout`，大数组一律不落栈；14 个文件 0 warning 0 error，两个版本互为对照。
