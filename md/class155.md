# 155【挺难】左偏树和懒更新、可持久化左偏树、k短路问题

> 视频：[算法讲解155（B站 · 左程云）](https://www.bilibili.com/video/BV1BCCAYpEmH)

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

**本集解决什么**：154 集把左偏树的 `merge` 讲完了，这一集在它上面加三样东西。① **懒更新**：整棵树要改值时不真的改，只在堆头记「乘多少、加多少」，等 `merge`/`pop` 把这条路走开时再往下发——思路和线段树的懒标记完全一样。② **可持久化**：`merge`/`pop` 沿途的节点全部 clone 一份再改，旧版本一个指针都不动，于是「历史版本」变成一个可以随便回看的堆。③ **k 短路**：用②维护「每条最短路树路径上所有可换的非树边」，把「枚举所有路径」变成「在一棵堆上按代价有序展开」。

**先学什么**：PPT 第 1 页标注的前置是「讲解025 - 堆结构」「讲解059 - 链式前向星建图」「讲解064 - dijkstra算法，本节课题目5需要」「讲解110 - 线段树，理解线段树的懒更新机制，本节课题目1、题目2需要」「讲解154 - 左偏树基础，理解左偏树删除任意编号节点的复杂度分析，本节课题目2需要」。PPT 第 2 页把懒更新写成三条：「1，整棵树如果想更新，只在头节点设置懒更新信息；2，merge、pop或者其他任务到来时，再把懒更新信息下发到左右子树；3，左偏树上的懒更新，依然是能懒则懒的机制，与线段树的懒更新没有区别」。上一集是 [154 左偏树的原理、代码、相关题目](../notes/class154.html)。

## 题目目录

- [Code01：城池攻占——加/乘懒标记 + 自底向上合并（P3261）](#p1)
- [Code02：棘手的操作——懒标记 + 并查集 + 全局标记（P3273）](#p2)
- [Code03：可持久化左偏树（对数器）](#p3)
- [Code04：Y的积木——可持久化左偏树枚举前 k 小（P2409）](#p4)
- [Code05：k短路 / 魔法猪学院——可持久化左偏树最优解（P2483）](#p5)

**文件索引**

| 文件 | 原题 | 说明 |
| --- | --- | --- |
| [Code01_CityCapture1.cpp](../cpp/class155/Code01_CityCapture1.cpp) / [Code01_CityCapture2.cpp](../cpp/class155/Code01_CityCapture2.cpp) | [P3261](https://www.luogu.com.cn/problem/P3261) | 每个城市一个小根堆，`(mul, add)` 懒标记；2 版是原作者 C++ 版，逻辑一致 |
| [Code02_TrickyOperation1.cpp](../cpp/class155/Code02_TrickyOperation1.cpp) / [Code02_TrickyOperation2.cpp](../cpp/class155/Code02_TrickyOperation2.cpp) | [P3273](https://www.luogu.com.cn/problem/P3273) | 大根左偏树 + 每集合 `add` + 全局 `addAll` + 头节点有序表 |
| [Code03_PersistentLeftistTree1.cpp](../cpp/class155/Code03_PersistentLeftistTree1.cpp) / [Code03_PersistentLeftistTree2.cpp](../cpp/class155/Code03_PersistentLeftistTree2.cpp) | 无（自测） | 可持久化裸模版，内部用 `priority_queue` 做对数器 |
| [Code04_Blocks1.cpp](../cpp/class155/Code04_Blocks1.cpp) / [Code04_Blocks2.cpp](../cpp/class155/Code04_Blocks2.cpp) | [P2409](https://www.luogu.com.cn/problem/P2409) | 「一堆可持久化堆」压小根堆，展开前 k 小方案 |
| [Code05_KShortestPath1.cpp](../cpp/class155/Code05_KShortestPath1.cpp) / [Code05_KShortestPath2.cpp](../cpp/class155/Code05_KShortestPath2.cpp) | [P2483](https://www.luogu.com.cn/problem/P2483) | 反图 dijkstra + 可持久化左偏树维护非树边，按代价展开 |
| [tests.cpp](../cpp/class155/tests.cpp) | — | `#define NO_MAIN` 后 include 全部 10 个实现，5 组手算 + 随机 + 规模冒烟 |

---

## 一、Code01：城池攻占——加/乘懒标记 + 自底向上合并（P3261）

**关键观察**：每个城市一个**小根堆**装「停在这里的骑士」，按攻击力组织；骑士攻城成功就整堆并到父城市，失败就 pop（牺牲）。因为题目保证「任何城市的上级编号 < 这座城市编号」，**从 n 倒着扫到 1 就是自底向上的后序**，不需要真的递归整棵树——这和 154 派遣的套路一模一样。

每个城市对骑士的攻击力做 `× gain` 或 `+ gain`，逐个改会退化成 O(nm)，所以在**堆头**记一对懒标记 `(mul, add)`：表示这棵堆里所有攻击力还要 `× mul` 再加 `add`。**标记没下发的节点的 `attack` 值已经包含它自己的标记**，只是它的孩子还没吃到——所以 `merge` 里比较 `attack` 之前必须 `down(i)`，把标记发给孩子。

**关键一步**：乘法标记会把加法标记一起放大，这是唯一的坑点：

```cpp
static void upgrade(int i, int t, long long v) {
    if (t == 0) { attack[i] += v; add[i] += v; }
    else { attack[i] *= v; mul[i] *= v; add[i] *= v; }   // ← add 也要乘
}
static void down(int i) {                    // 把 i 的标记发给两个孩子，然后清空
    if (mul[i] != 1 || add[i] != 0) {
        // attack[孩子] = attack[孩子] * mul[i] + add[i]
        // mul[孩子] = mul[孩子] * mul[i]
        // add[孩子] = add[孩子] * mul[i] + add[i]
        mul[i] = 1; add[i] = 0;
    }
}
```

`merge` 里是 `if (attack[i] > attack[j]) swap` 之后紧接 `down(i)`——只 down 堆头那个，因为递归下去每层拿到的都是「当前子树头」，标记会一层层自然下发。

**边界与易错**：
- **`0` 号城市必须清干净**。存活骑士最终会被并进 `top[belong[1]] = top[0]`，所以 `prepare()` 要从 `i = 0` 开始清 `sacrifice[i] = top[i] = 0`。单次运行这只是垃圾堆，但 `tests.cpp` 在同一进程里跑几百轮时，上一轮留在 `top[0]` 的旧左偏树会被并进下一轮的新堆、指针成环，`while (attack[top[i]] < defend[i])` 就永远退不出来（C++ 版注释里记了「曾卡死在第 207 轮」）。
- `die[]` 按**骑士编号** 1..m 清，`deep[]` 按**城市编号** 1..n 清，两个范围不同，别写成一个循环。
- 输出：每个城市牺牲人数 `sacrifice[i]`；每个骑士攻占的城市数 = `deep[first[i]] - deep[die[i]]`（死在首城就是 0）。所以 `deep[1] = 1`，`deep[i] = deep[belong[i]] + 1` 必须先算好。
- 攻击值可能乘到很大，`defend`/`attack`/`gain`/`mul`/`add` 全部 `long long`。
- 1 号城市没有上级、没有奖励，`main` 从 2 号开始读 `belong/type/gain`，所以 `type[1] = gain[1] = 0`，`upgrade(head, 0, 0)` 无副作用。

**自测**：输入

```
2 3
5 3
1 0 2
1 2
3 2
10 2
```

手推：2 号城防御 3，堆 {1,3,10} 的堆顶 1 < 3 → 1 号骑士牺牲（`sacrifice[2] = 1`）；剩下 {3,10} 全部 `+2` 变 {5,12}，并到 1 号城，5 ≥ 5 都活下来并到 `top[0]`。输出 2 行城市牺牲数 `0 1`，3 行骑士战绩 `0 2 2`。**本次已运行，输出 `0 1 0 2 2`，两版一致。**

**复杂度**：每个骑士最多被 pop 一次，合并 O(m log m)，总计 O((n+m) log m)。

---

## 二、Code02：棘手的操作——懒标记 + 并查集 + 全局标记（P3273）

**关键观察**：七种操作分别对应三层标记。**单点**改（A1）→ 必须把节点从堆里摘出来（删任意节点），结清它头上的标记，改完再合并回去；**集合整体**改（A2）→ 只动集合头的 `add[]`，O(1)；**全局**改（A3）→ 一个变量 `addAll`，O(1)。

还有一个「所有节点最大值」（F3）必须 O(log n) 回答：维护一个有序表 `heads`，里面放**所有左偏树头节点的当前值** `num[头] + add[头]`。合并、单点加、集合加三种操作之后都要同步增删这个有序表（`minusHead`/`addHead`），F3 就是 `*heads.rbegin() + addAll`。

**关键一步**：合并两个集合时，把**小集合整棵树 down 到大队列的标记上**，这是复杂度分析的关键：

```cpp
static void u(int i, int j) {
    int l = find(i), r = find(j);
    if (l == r) return;
    int lsize = size[l]; minusHead(l);
    int rsize = size[r]; minusHead(r);
    int addTag;
    if (lsize <= rsize) { down(l, add[l] - add[r]); addTag = add[r]; }   // 小的整体摊平
    else { down(r, add[r] - add[l]); addTag = add[l]; }
    int h = merge(l, r);
    size[h] = lsize + rsize;
    add[h] = addTag;
    addHead(h);
}
```

`down(i, v)` 是「把以 i 为头的整棵树每个节点的 `num` 加 v，并把 i 的标记清零」，用**显式栈做先序遍历**（原 Java 递归版在 3×10⁵ 的链上会爆栈）。因为总是摊平较小的集合，每个节点被摊平的次数是 O(log n)，总复杂度 O(n log n)。

**边界与易错**：
- `a1(i, v)` 的顺序不能乱：`remove(i)` → `num[i] = num[i] + add[h] + v`（**先把原集合的标记结清**）→ `father[i] = i; size[i] = 1; add[i] = 0` → `addHead(i)` → `u(l, i)` 合并回去。
- `remove(i)` 要返回整棵树的头；删的若是堆头，直接用 `merge(left, right)`；否则要沿 `up[]` 往上修 `dist` 并重试交换左右儿子（与 154 断罪者同一段代码）。
- `heads` 是**可重复**的（不同集合可能堆头值相同），原 Java 用 `TreeMap<Integer,Integer>` 记重数，C++ 用 `multiset` 天然共存；`minusHead` 要 `find` 到那份再 `erase(it)`，不能 `erase(值)`（会删光所有相同值）。
- `size[]` 只在 `u`/`a1` 里维护，`merge` 本身不碰它；`a1` 里拆出来的那半棵树 `size[l] = size[h] - 1`，而 `size[h]` 要在 `remove` 之前读。
- `f1(i) = num[i] + add[find(i)] + addAll`；`f2(i) = num[h] + add[h] + addAll`（h 是集合头，即集合最大值）。

**自测**：输入

```
3
1 2 3
6
F3
A1 1 10
F1 1
A2 2 5
F2 2
F3
```

手推：初始最大 3；1 号单点 +10 变 11；打印 1 号 = 11；2 号所在集合整体 +5，集合最大值 2+5 = 7；最后全局最大 11。预期 `3`、`11`、`7`、`11`。**本次已运行，输出 `3 11 7 11`，两版一致。**

**复杂度**：A1/A2/U/F1/F2 均摊 O(log n)（`u` 靠摊平小集合摊到 O(log n)），A3 与 F3 的取最大值 O(log n)（multiset），总 O((n+m) log n)。

---

## 三、Code03：可持久化左偏树（对数器）

**关键观察**：普通左偏树的 `merge` 会**改**沿途节点的 `right` 和 `dist`；可持久化就是「**要改谁就先 clone 谁**」，原来的节点原封不动。因为 `merge` 只沿右链递归，一次 `merge` 只 clone O(log n) 个节点，空间换版本。

**关键一步**：`merge` 里 `clone(i)` 之后，所有写操作都写在新节点 `h` 上：

```cpp
static int merge(int i, int j) {
    if (i == 0 || j == 0) return i + j;
    if (num[i] > num[j]) swap(i, j);
    int h = clone(i);                 // ← 只改这个副本
    right[h] = merge(right[h], j);
    if (dist[left[h]] < dist[right[h]]) swap(left[h], right[h]);
    dist[h] = dist[right[h]] + 1;
    return h;
}
```

`pop` 也同理：两个孩子都在就 `merge(left, right)`；只有一个孩子时 `clone(left + right)`（不能直接把孩子返回来当新堆头，否则新版本往孩子上写标记就污染旧版本）。

**关键一步（版本管理）**：三个对外接口都只写 `rt[i]` 和 `size[rt[i]]`：

```cpp
treeAdd(x, y, i)   : rt[i] = merge(rt[x], init(y));        size[rt[i]] = size[rt[x]] + 1;
treeMerge(x, y, i) : rt[i] = merge(rt[x], rt[y]);          size[rt[i]] = size[rt[x]] + size[rt[y]];
treePop(x, i)      : rt[i] = pop(rt[x]);                   size[rt[i]] = size[rt[x]] - 1;
```

`size` 单独存而不是从节点算，是因为 clone 出来的节点 `size` 没有意义——`clone` 里统一把 `size[cnt] = 0`，由上面三行显式写。

**边界与易错**：
- **节点池会爆**：`MAXT = 2000001`，每次 `merge` clone O(log n)，一万个版本会很吃节点。代码里有 `if (cnt > MAXT - 100000)` 的提前报警，比越界好定位。
- `init`/`clone` 里 `size = 0`、`pre = 0` 这类清零必须显式写。原 Java 靠「数组全新」隐式保证，C++ 版在同一个进程里反复跑（`run(seed)`）就会串。
- `treePop` 前要判 `size[rt[x]] == 0`，空堆 pop 后还是空。
- 对数器用 `vector<priority_queue<int, vector<int>, greater<int>>>` 存每个版本的暴力答案：每步生成新版本后比对**这一个版本**，全部生成完再回扫**所有版本**——两段都要有，只比最新版本抓不到「污染旧版本」的错。

**自测**：无输入。**本次已运行**，输出 `测试开始` / `测试结束`，退出码 0（两版一致，2 版是英文 `test begin` / `test finish`）。它内部做了三件事：随机生成 `MAXN-1 = 9999` 个版本（`treeAdd`/`treeMerge`/`treePop` 随机挑）、每步和 `priority_queue` 暴力比对、全版本回扫。

**复杂度**：单次 `merge`/`pop` O(log n) 时间 + O(log n) 新节点；空间 O(版本数 × log n)。

---

## 四、Code04：Y的积木——可持久化左偏树枚举前 k 小（P2409）

**关键观察**：每个数组必须选一个数，求和。先把每个数组排序，**基准方案 = 每个数组都取第一个**（和最小）。对第 i 个数组来说，它的「备选行动」只有一种方向：从第 j 个换到第 j+1 个，代价 `arr[j+1] - arr[j]`。于是「换方案」就是「在若干数组上各点几次『下一项』」。

把 n 个数组的**当前第一步行动**放进一棵小根左偏树，堆顶就是「最便宜的那次推进」。每取出一个方案，就在它的行动集合上生成两个后继：①不要这个行动（换次便宜的）；②要这个行动，并把同一数组的下一步行动加进集合。这就是经典的「前 k 小组合」展开，`pre[]` 记住当前方案的累加和。

**关键一步**：外层再用一个手写小根堆存「各版本左偏树的头」，按 `pre[head] + cost[head]` 排序；取出的那一步展开两条分支：

```cpp
head = heapPop();
ans[ansi] = pre[head] + cost[head];
h1 = pop(head);                                  // ① 这个行动不选，选集合里第二便宜的
if (h1 != 0) { pre[h1] = pre[head]; heapAdd(h1); }
if (jdx[head] + 1 < boundary[idx[head]]) {        // ② 选它，并把同一数组的下一步也加进来
    h2 = merge(h1, init(idx[head], jdx[head] + 1));
    pre[h2] = ans[ansi];
    heapAdd(h2);
}
```

`pop(head)` 会 clone 整条右链，所以 ① 里的 `h1` 是**新版本的堆头**，不会破坏 `head` 代表的那个方案——这正是「可持久化」在这里的用处。

**边界与易错**：
- `init(i, j)` 里 `cost = j+1 < boundary[i] ? arr[j+1]-arr[j] : INF`：**最后一个位置没有下一步**，用 `INF` 占位而不是 0，否则会展开出不存在的方案。
- `k` 可能等于方案总数（题目保证不超过），代码里仍留了 `if (heapSize == 0) break;` 的防御，空堆时 `heapPop` 会读到残留的 `heap[1]`。
- `pre[]`（当前方案累加和）和 `cost[]`（这次行动的增量）必须分开存：同一个 `head` 节点在不同版本里 `pre` 不同（不变量是 `pre` 属于「版本」，不属于「节点」），所以 `heapAdd` 比较时用 `pre[i] + cost[i]`，把 `pre` 写在堆头节点上就够。
- `MAXT = 1000001` 是节点池：k = 10⁴、每步 clone O(log n)，够用但不多。
- `reset()` 只清 `cnt`/`heapSize`/`ans`，`arr/start/boundary` 由 `main` 填。

**自测**：输入

```
2 4
2 1 3
2 2 4
```

手推：数组 1 排序 `{1,3}`、数组 2 排序 `{2,4}`；基准和 `1+2 = 3`；四个方案和分别是 3、5（换第 1 个数组）、5（换第 2 个）、7。预期 `3 5 5 7`。**本次已运行，输出 `3 5 5 7`，两版一致。**

**复杂度**：建树 + 排序 O(n m log m)，展开 O(k log k) 次堆操作、每次 O(log k)，总 O(k log k)；空间 O(k log n) 节点。

---

## 五、Code05：k短路 / 魔法猪学院——可持久化左偏树最优解（P2483）

**关键观察**：先看反图跑 dijkstra，得到每个点到 n 的最短距离 `dis[]` 和一棵**最短路树**（每个点记住「到 n 的最短路上第一条边」`path[]`）。然后给每条正图边 `e: u→v` 定义**替换代价** `w + dis[v] - dis[u]`——最短路树上的边代价恰好是 0，非树边一定 ≥ 0（三角不等式）。于是「任意一条 1→n 的路径」= 最短路 + 一串「把某条树边换成非树边」的替换，路费 = `dis[1] + Σ 替换代价`。

**为什么用可持久化左偏树**：每个节点 `u` 需要「从 u 出发、沿最短路树往下走时能换的所有非树边」的集合，即 `rt[u] = 自己的非树出边 + rt[u 的下一个树节点]`。这个并集沿树自底向上做，用**可持久化 merge** 就能保证「父亲版本包含儿子版本，但儿子版本不被父亲改动」。

**关键一步**：把「当前选了哪些非树边」当成一个堆状态，展开三个后继：

```cpp
// 取出堆顶非树边 h，当前路费 w
if (left[h] != 0)  heapAdd(left[h],  w - cost[h] + cost[left[h]]);    // 换成左儿子
if (right[h] != 0) heapAdd(right[h], w - cost[h] + cost[right[h]]);   // 换成右儿子
if (to[h] != 0 && rt[to[h]] != 0) heapAdd(rt[to[h]], w + cost[rt[to[h]]]);  // 走到这条边的终点继续换
```

前两支是「在这棵堆里换一条更贵的非树边」，第三支是「这条非树边落到了 `to[h]`，从那里继续往下换」。三条支路保证不重不漏地枚举所有路径。

**边界与易错**：
- **正反图边编号必须一致**：`addEdgeG(u,v,w)` 和 `addEdgeR(v,u,w)` 同步调用，共用一个自增编号。于是 `path[u]` 一个变量同时能当「正图里那条树边的编号」（判断 `e != path[u]` 跳过树边）和「反图里的边号」（`tog[path[u]]` 拿到树上父亲）。这是本集最容易读的地方，注释里专门写了。
- **从 n 出发的边一律不建**：到达 n 旅行立刻停止，n 的出边没用，建了还会造出不存在的路径。
- `dijkstra` 里 `fill(dis + 1, dis + n, INF)` 只填到 `dis[n-1]`，然后 `dis[n] = 0`，正好补齐；`vis[]` 要在 `reset()` 里清，否则同进程第二轮全被当成已访问。
- `money` 是 **double**（边权是实数），先 `money -= dis[1]`，够付才算第一次旅行；后续每次 `money -= w` 不够就 break。
- 非树边代价按 `double` 存，堆比较用 `val[]`；浮点误差靠「答案只问次数」消化。
- `reset()` 要从 `0` 到 `n` 清 `headg/headr/rt/vis/path/dis`，`dist[0] = -1` 也要设。

**自测**：输入

```
3 3 10
1 2 1
2 3 1
1 3 5
```

手推：最短路 `1→2→3` 路费 2；第二条路径 `1→3` 路费 5。10 元够走 2 + 5，第三次没钱。预期 `2`。**本次已运行，输出 `2`，两版一致。**

**复杂度**：dijkstra O((n+m) log n)，建可持久化左偏树 O(m log m)，展开 O(k log k)，总 O((n+m) log n + k log k)，k 是能负担的旅行次数。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类 → struct | 每个文件一个 `struct` + `inline static` 数组，10 个实现能同时 include 进 `tests.cpp` |
| 数值类型 | 城池攻占、棘手的操作的权值全部 `long long`（攻击力会乘爆 int）；k短路的边权 `double`，`INF = 1e18` |
| 有序表 | 棘手的操作原 Java 用 `TreeMap<Integer,Integer>` 计重，C++ 改 `multiset<int>`；`erase` 必须传迭代器 |
| 递归 → 迭代 | 棘手的操作的 `down`（整棵树摊平）原 Java 递归先序，3×10⁵ 链会爆栈 → C++ 改显式栈；`recycle` 同理 |
| 命名冲突 | 局部变量 `max` 遮蔽 `std::max` → `mx`；字段 `stack` 与 `std::stack` → `sta` |
| 0 号位 | 城池攻占的 `prepare()` 必须清 `0..n`（存活骑士会并进 `top[0]`），C++ 版注释记录了「同一进程多轮 → 指针成环 → 死循环」的坑 |
| 2 号文件 | 每题的 `*2.cpp` 是原作者的 C++ 版（整段代码以注释写在 Java 文件里），逻辑与 1 版完全一致 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译（先设临时目录）：

```powershell
$env:TMP="$PWD\tmpdir\tmp"; ../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall <file> -o tmpdir\b155\<name>.exe
```
  - 本集 10 个实现文件全部 **0 error、0 warning**。
  - `tests.cpp` 加 `"-Wl,--stack,268435456"` 编译，0 error、0 warning。
- `tests.cpp` 本次实跑（4.2 s）原样输出：
  ```
  ==== class155 tests begin ====
    [01-1] 手算
    [01-2] 随机 400
    [01-3] 边界
    [01-4] 规模生成
  01 CityCapture      pass（手算 1 + 随机 400 + 边界 3 + 规模 300000）
  02 TrickyOperation  pass（手算 1 + 随机 300 + 边界 2 + 规模 300000 冒烟）
  03 PersistentLeftistTree  pass（独立对拍 60x40 + 边界 + 原对数器 10000 版本）
  04 Blocks           pass（手算 1 + 随机 300 + 边界 2 + 规模 n=100/k=10000）
  05 KShortestPath    pass（手算 4 组 + 随机 300 + 规模 n=5000/m=200000 冒烟）
  all pass
  ```
- main 实跑（每题 1 版与 2 版输出逐字节相同）：
  - `Code01_CityCapture1`：`0 1 0 2 2`
  - `Code02_TrickyOperation1`：`3 11 7 11`
  - `Code03_PersistentLeftistTree1`：`测试开始` / `测试结束`，退出码 0（2 版输出 `test begin` / `test finish`）
  - `Code04_Blocks1`：`3 5 5 7`
  - `Code05_KShortestPath1`：`2`
- 待核实：
  - 洛谷 P3261/P3273/P2409/P2483 的链接按旧稿与本集 cpp 文件头注释交叉核对，未逐字打开题面核对；P2483 原题「最多能旅行几次」的题意按旧稿与代码注释（总钱数 money、边权实数、边序列不同即不同方案）描述。
  - 城池攻占「1 号城市没有奖励」是本实现的前提（`main` 只从 2 号读 `belong/type/gain`），题面是否有例外未逐字核对。
- 没有改 `cpp/` 下任何文件。

</details>
