# 193【必备】割点与点双连通分量

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集把 Tarjan 的三种问法讲完：割点（删掉这个点图就不连通）、删点后连通块最多（电力的变形）、以及点双连通分量本身。后面三道是应用：必经点（嗅探器）、救援点放置（夺回据点 / 矿场搭建）、补图上的奇环（圆桌骑士）。所有题都靠同一份 `dfn / low` 骨架，区别只在「什么时候收块、收什么、拿块干什么」。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 割点（迭代版） | 洛谷 P3388 | [Code01_CutVertex1.cpp](../cpp/class193/Code01_CutVertex1.cpp) | ACM：`n m` + `m` 条边（1 基），输出割点个数 + 升序编号 |
| 割点（递归版） | 洛谷 P3388 | [Code01_CutVertex2.cpp](../cpp/class193/Code01_CutVertex2.cpp) | 同上 |
| 电力（迭代版） | LOJ 10103（一本通 3.2 例 3） | [Code02_Electricity1.cpp](../cpp/class193/Code02_Electricity1.cpp) | 多组：`n m`（0 基点）+ `m` 条边，`0 0` 结束 |
| 电力（递归版） | 同上 | [Code02_Electricity2.cpp](../cpp/class193/Code02_Electricity2.cpp) | 同上 |
| 嗅探器（迭代版） | 洛谷 P5058 | [Code03_Sniffer1.cpp](../cpp/class193/Code03_Sniffer1.cpp) | `n` + 边表以 `0 0` 结束 + `a b` |
| 嗅探器（递归版） | 洛谷 P5058 | [Code03_Sniffer2.cpp](../cpp/class193/Code03_Sniffer2.cpp) | 同上 |
| 点双模版 1（迭代版） | 洛谷 P8435 | [Code04_VBCC1.cpp](../cpp/class193/Code04_VBCC1.cpp) | `n m` + `m` 条边，块内节点任意序 |
| 点双模版 1（递归版） | 洛谷 P8435 | [Code04_VBCC2.cpp](../cpp/class193/Code04_VBCC2.cpp) | 同上 |
| 点双模版 2（迭代版） | 洛谷 B3610 | [Code05_VBCC1.cpp](../cpp/class193/Code05_VBCC1.cpp) | 块内升序、块间字典序，孤立点不输出 |
| 点双模版 2（递归版） | 洛谷 B3610 | [Code05_VBCC2.cpp](../cpp/class193/Code05_VBCC2.cpp) | 同上 |
| 夺回据点 | LeetCode s5kipK（2024 春赛） | [Code06_Recapture1.cpp](../cpp/class193/Code06_Recapture1.cpp) | 方法题 `minimumCost`；本地读 `n m / 点权 / 0 基边` |
| 夺回据点（作者 C++ 版） | 同上 | [Code06_Recapture2.cpp](../cpp/class193/Code06_Recapture2.cpp) | 同上 |
| 矿场搭建（递归版） | 洛谷 P3225 | [Code07_MiningFarm1.cpp](../cpp/class193/Code07_MiningFarm1.cpp) | 多组：`m` + `m` 条边，`m = 0` 结束，输出 `Case k: 最少点数 方案数` |
| 矿场搭建（作者 C++ 版） | 同上 | [Code07_MiningFarm2.cpp](../cpp/class193/Code07_MiningFarm2.cpp) | 同上 |
| 圆桌骑士（递归版） | SP2878 KNIGHTS | [Code08_RoundTable1.cpp](../cpp/class193/Code08_RoundTable1.cpp) | 多组：`n m` + 厌恶边，`0 0` 结束 |
| 圆桌骑士（作者 C++ 版） | 同上 | [Code08_RoundTable2.cpp](../cpp/class193/Code08_RoundTable2.cpp) | 同上 |

---

## 一、割点（Code01_CutVertex1 / Code01_CutVertex2）

**题意**：洛谷 P3388。无向图可能不连通，求所有割点，先输出个数，再按编号升序输出割点。

**思路推导**：Tarjan 从某个点出发做 DFS，`dfn[u]` 是访问时间戳，`low[u]` 是「u 的子树里，能通过一条返祖边回到的最早时间戳」。对树边 `u → v`，如果 `low[v] >= dfn[u]`，说明 `v` 的子树没有任何一条边能绕开 `u` 回到 `u` 的祖先——删掉 `u`，`v` 那棵子树就掉出去了，所以 `u` 是割点。有一个例外：DFS 的根没有祖先，删掉它不会让它掉出去，只有当它有 **两棵及以上子树** 时才算割点，所以条件是 `root == 0 || son >= 2`。

**状态定义**：`dfn[u]` 时间戳（0 表示未访问）、`low[u]` 最早可达戳、`cutVertex[u]` 是否割点、`son` 当前根已完成的子树数。

**核心代码（迭代版）**：把递归的三件事拆成栈帧 `{u, root, son, status, e}`，`status = -1` 刚进点、`0` 从子节点返回、`1` 枚举到一条已访问的边。

```cpp
while (stacksize > 0) {
    pop();                       // 取栈顶 {u, root, son, status, e}
    if (status == -1) {          // 刚进这个点
        dfn[u] = low[u] = ++cntd;
        e = head[u];
    } else {
        v = to[e];
        if (status == 0) {       // 子树算完了
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u] && (root == 0 || son >= 2)) {
                cutVertex[u] = true;
            }
        } else {                 // 返祖边，用时间戳更新
            low[u] = min(low[u], dfn[v]);
        }
        e = nxt[e];
    }
    if (e != 0) {
        v = to[e];
        if (dfn[v] == 0) { son++; push(u, root, son, 0, e); push(v, 0, 0, -1, -1); }
        else             { push(u, root, son, 1, e); }
    }
}
```

**复杂度**：`O(n + m)`，每个点每条边只走一次；空间 `O(n + m)`。

**易错点**：

- 根不能只看 `low[v] >= dfn[u]`，必须配 `son >= 2`，否则一条链的链头会被误判。
- 双向边要加两条，链式前向星数组开 `2m`；重边不影响正确性（第二条会被当成返祖边 `low[u] = min(low[u], dfn[v])`，正好把 low 压下去）。
- 图不连通，主循环要对每个 `dfn == 0` 的点起一次 DFS；孤立点 `head == 0` 也走一遍，不会出错。
- 迭代版每一帧都必须把 `son` 存回栈里，只靠一个全局 `son` 会串味。

---

## 二、电力（Code02_Electricity1 / Code02_Electricity2）

**题意**：LOJ 10103。多组数据，点编号 `0..n-1`，问「只删掉一个点，剩下的图最多有几个连通块」。

**思路推导**：原图本来有 `block` 个连通块。删掉点 `u` 后新增的块数，等于 `u` 在 DFS 树里「`low[v] >= dfn[u]` 的子树个数」：每个这样的子树在删掉 `u` 后独立成一个块。叶子块之外，`u` 自己原来所在的那块还要算一块，所以

- 非根：新增 `cut + 1` 块（`cut` 是满足条件的子树数，`+1` 是 u 的父方向那块）；
- 根：没有父方向，新增 `son` 块。

取所有点的最大值记为 `ans`，答案是 `block + (ans - 1)`——原图已经算过一块，要减 1。

**核心代码**：

```cpp
if (status == 0) {
    low[u] = min(low[u], low[v]);
    if (low[v] >= dfn[u] && root == 0) cut++;   // 非根：每棵这样的子树是一个新块
} else {
    low[u] = min(low[u], dfn[v]);
}
...
if (e == 0) {                                  // 这个点枚举完
    if (root == 1) ans = max(ans, son);
    else           ans = max(ans, cut + 1);
}
```

**复杂度**：每组 `O(n + m)`。

**易错点**：

- 输入是 0 基，读入后统一 `++u; ++v` 转 1 基，否则 `head[0]` 越界。
- 多组数据要清 `head / dfn / low / cntd / cntg / block / ans`，只清 `1..n`。
- 孤立点 `son = 0`，`ans` 取到 0，公式给出 `block - 1`，正好是删掉它之后少一块，不要额外特判。
- `0 0` 才结束，`n = 0, m > 0` 这种非法数据不用管。

---

## 三、嗅探器（Code03_Sniffer1 / Code03_Sniffer2）

**题意**：洛谷 P5058。给一张无向图和 `a, b`，问从 `a` 走到 `b` 的所有路径都必须经过的点里，编号最小的是谁；不存在输出 `No solution`。

**思路推导**：唯一的区别是 **DFS 从 `a` 出发**（不是从 1），这样 `a` 是根、`b` 一定在它的 DFS 树里。对树边 `u → v`，若 `low[v] >= dfn[u]` 且 `dfn[b] >= dfn[v]`（`b` 在 `v` 的子树里），说明 `b` 被 `u` 卡在子树里、绕不出去，`u` 就是必经点。再排除 `u == a` 和 `u == b` 本身。

**核心代码**：

```cpp
if (status == 0) {
    low[u] = min(low[u], low[v]);
    if (low[v] >= dfn[u] && u != a && u != b && dfn[b] >= dfn[v]) {
        isKey[u] = true;
    }
} else {
    low[u] = min(low[u], dfn[v]);
}
```

**复杂度**：`O(n + m)`。

**易错点**：

- 从 `a` 起搜，不是从 1；`dfn[b]` 在 `a` 搜不到 `b` 时是 0，`dfn[b] >= dfn[v]` 自然不成立。
- 编号从 1 开始；最后按 1..n 找第一个 `isKey` 就是最小。
- 输入格式特殊：先读 `n`，边表用 `0 0` 结束，**之后**才读 `a b`，别把 `a b` 当边。
- P5058 的 `n` 到 2e5，递归版深度可能 2e5，本地能跑但交题建议用 `Code03_Sniffer1`（迭代版）。
- 输出没有关键点时是 `No solution`，两个词，别写成 `No Solution`。

---

## 四、点双模版 1（Code04_VBCC1 / Code04_VBCC2）

**题意**：洛谷 P8435。输出所有点双连通分量，每个块先输出点数再输出点（顺序任意）；**孤立点单独算一个点双**；自环忽略。

**思路推导**：开一个点栈，DFS 进点时把 `u` 压栈；对树边 `u → v` 回溯时若 `low[v] >= dfn[u]`，说明以 `v` 为顶的子树已经封闭成一个块，弹栈直到弹出 `v`，这些点加上 `u` 就是一块。割点 `u` 会被多个块共用，所以每个块都要手动把 `u` 补进去（弹到 `v` 为止，`u` 不弹）。

**核心代码**：

```cpp
if (status == 0) {
    low[u] = min(low[u], low[v]);
    if (low[v] >= dfn[u]) {
        vbccCnt++;
        vbccSiz[vbccCnt] = 1;
        vbccArr[++idx] = u;              // 割点 u 归入每一块
        vbccl[vbccCnt] = idx;
        int pv;
        do {
            pv = sta[top--];
            vbccSiz[vbccCnt]++;
            vbccArr[++idx] = pv;
        } while (pv != v);               // 弹到 v 为止，u 留在栈里
        vbccr[vbccCnt] = idx;
    }
} else {
    low[u] = min(low[u], dfn[v]);
}
```

**复杂度**：`O(n + m)`；`vbccArr` 要开到 `n + m` 级别（割点会被重复塞进多块）。

**易错点**：

- 孤立点 `head[i] == 0` 时不会进 Tarjan，要在主循环里单独造一个 size = 1 的块。
- 自环 `u == v` 必须跳过，否则建边把 `dfn[v] == dfn[u]` 当返祖边，块结构就乱了。
- 弹栈的终止条件是「弹出 `v`」，不是「弹出 `u`」；把 `u` 弹掉会让下一个共用它的块少点。
- 数组按 P8435 上限：`n ≤ 5e5, m ≤ 2e6`，`vbccSiz` 也开到 `n + m`（单个点的块数最多 n，但每块要存点数）。

---

## 五、点双模版 2（Code05_VBCC1 / Code05_VBCC2）

**题意**：洛谷 B3610。同样是点双，但要求 **每块内节点升序**、**块之间按字典序** 输出；孤立点不输出。

**思路推导**：Tarjan 骨架和上一题一样，只是收块判断写成 `low[v] == dfn[u]`，并且块存进 `vector<vector<int>>`，最后每块排序、整体按自定义比较器排序。`==` 和 `>=` 在这里等价：因为 DFS 不跳过父边，子节点 `v` 一定会用 `dfn[u]` 更新一次 `low[v]`，所以恒有 `low[v] <= dfn[u]`，`>=` 成立时只能是等于。

**核心代码**：

```cpp
struct VbccCmp {                       // 先逐位比，前缀相同时短的在前
    bool operator()(const vector<int>& o1, const vector<int>& o2) const {
        int size = (int) min(o1.size(), o2.size());
        for (int i = 0; i < size; i++) {
            if (o1[i] != o2[i]) return o1[i] < o2[i];
        }
        return o1.size() < o2.size();
    }
};
...
sort(C::vbccArr[i].begin(), C::vbccArr[i].end());   // 块内升序
sort(C::vbccArr.begin(), C::vbccArr.end(), C::VbccCmp()); // 块间字典序
```

**复杂度**：`O(n + m + 总排序)`。

**易错点**：

- 孤立点（`dfn == 0 && head == 0`）直接跳过，别像 P8435 那样补单点块。
- 字典序是「逐位比较 + 短前缀在前」，不能只按 `size` 或只按首元素排。
- B3610 的 `n` 到 5e4、`m` 到 3e5，递归版能过但别赌，迭代版更稳。
- 两版输出必须完全一致，写完记得拿同一组数据跑一遍对比。

---

## 六、夺回据点（Code06_Recapture1 / Code06_Recapture2）

**题意**：LeetCode s5kipK。连通无向图，`cost[i]` 是夺取据点 `i` 的花费；夺取一个点后，再夺取与它相邻的点免费；任何时刻尚未夺取的点必须保持连通。求最小总花费。

**思路推导**：求点双。整张图只有一个点双（没有割点）时，随便挑最便宜的点先手，答案就是 `min(cost)`。否则看「叶子块」——恰好含 **一个割点** 的点双。这样的块是挂在割点上的一条死胡同：外侧的点想进来必须先拿下那个割点，而割点已经在别的块里被付过钱，所以每个叶子块都必须自己先掏钱拿一个 **非割点** 进去，选块内非割点里最便宜的。

所有叶子块都要付一次，但最后一个叶子块可以在前面的点都到手之后白嫖（割点已经夺取，相邻点免费），所以总额减去「叶子块最小花费里的最大值」。

**核心代码**：

```cpp
if (vbccArr.size() == 1) {          // 整张图一个点双
    ans = LLONG_MAX;
    for (int i = 0; i < n; i++) ans = min(ans, (long long) cost[i]);
} else {
    int maxVal = INT_MIN;
    for (vector<int>& vbcc : vbccArr) {
        int cut = 0, val = INT_MAX;
        for (int cur : vbcc) {
            if (cutVertex[cur]) cut++;
            else val = min(val, cost[cur - 1]);   // 块内最便宜的非割点
        }
        if (cut == 1) { ans += val; maxVal = max(maxVal, val); }
    }
    ans -= maxVal;                  // 最后一块白嫖
}
```

**复杂度**：`O(n + m)`。

**易错点**：

- 只统计 `cut == 1` 的块；`cut >= 2` 的块不用放人，靠别的块兜底。
- `cost` 是 0 基，Tarjan 里点编号 1 基，访问时要 `cost[cur - 1]`。
- `maxVal` 初值不能写 0，要 `INT_MIN`，否则全图没有叶子块时会减错（正常数据不会出现）。
- 答案用 `long long`；`n = 1` 是退化情况，作者的算法不处理（`vbccArr` 为空会减 `INT_MIN` 爆掉），本地 `main` 已单独兜底。
- 原题保证图连通；不连通要先分块再各自算，本集没做。

---

## 七、矿场搭建（Code07_MiningFarm1 / Code07_MiningFarm2）

**题意**：洛谷 P3225。多组数据，给若干条边（点数由最大编号决定），可以选若干个点建救援出口；任何一个点塌掉后，其余每个连通块里都必须有出口。求「最少出口数」和「出口数最小时的方案数」。

**思路推导**：求点双。分类讨论：

- 整张图只有一个点双（无割点）：塌掉任意一点，图还是连通的，所以随便放两个出口都能兜住（只放一个的话，那个点自己被埋就全完了）。答案 `2` 个，方案 `C(n, 2)`。
- 否则看叶子块（恰好含 1 个割点）：割点塌了，这个块就完全隔离，必须块内自己有一个出口。块内任选一个 **非割点** 都行，方案数乘 `(siz - 1)`。
- 含 2 个及以上割点的块：塌掉其中一个割点，它还能靠另一个割点连出去，不用放。

**核心代码**：

```cpp
if (vbccCnt == 1) {
    ans1 = 2;
    ans2 = (long long) n * (n - 1) / 2;
} else {
    ans1 = 0;
    ans2 = 1;
    for (int i = 1; i <= vbccCnt; i++) {
        int siz = vbccSiz[i], cut = 0;
        for (int j = vbccl[i]; j <= vbccr[i]; j++) {
            if (cutVertex[vbccArr[j]]) cut++;
        }
        if (cut == 1) { ans1 += 1; ans2 = ans2 * (siz - 1); }
    }
}
```

**复杂度**：每组 `O(n + m)`。

**易错点**：

- `n` 不是输入的，是边里出现过的最大编号，读边时要 `n = max(n, u)`；下一组前把 `n` 清零。
- 方案数是乘积，必须 `long long`；`C(n,2)` 也要先转 `long long` 再乘。
- `vbccCnt == 1` 的分支别漏，这是最容易错的边界（一条链、一棵树都不是一个点双）。
- 输出格式是 `Case 1: 2 4`，冒号后面空格，`Case` 首字母大写。
- 多组数据 `prepare()` 要把 `n / cntg / cntd / top / vbccCnt / idx / cutVertex / vbccSiz` 全清掉。

---

## 八、圆桌骑士（Code08_RoundTable1 / Code08_RoundTable2）

**题意**：SP2878 KNIGHTS。骑士之间互相厌恶，围圆桌坐，要求相邻两人不厌恶（圆桌首尾也算相邻），人数必须是 **奇数** 且 ≥ 3。问最多有多少骑士不能参加任何满足条件的圆桌。

**思路推导**：把「互相厌恶」建成图 `hate`，在它的 **补图** 里，两个人之间连边表示「可以相邻」。圆桌就是补图里的一个简单环，奇数人数就是 **奇环**。补图上一个点能上桌 ⇔ 该点属于某个奇环 ⇔ 该点所在的点双里存在奇环（同一块里的点都在同一个极大 2-连通结构里，奇环一定能带上它）。二分图染色判定奇环：染色冲突就有奇环。

**核心代码**：

```cpp
static bool oddLoop(int u, int c) {          // 在纯补图诱导的块上二染色
    color[u] = c;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (curVbcc[v]) {
            if (color[v] == c) return true;             // 冲突 => 奇环
            if (color[v] == 0 && oddLoop(v, c == 1 ? 2 : 1)) return true;
        }
    }
    return false;
}
...
for (int i = 1; i <= vbccCnt; i++) {         // 逐块染色
    for (j) { curVbcc[点] = true; color[点] = 0; }
    bool check = oddLoop(vbccArr[vbccl[i]], 1);
    for (j) { curVbcc[点] = false; ok[点] |= check; }
}
```

**复杂度**：补图边数 `O(n^2)`，每组 `O(n^2)`；`n ≤ 1000` 时约 5e5 条边，能过。

**易错点**：

- 建的是 **补图**：只有 `!hate[u][v]` 才连边，别建反。
- `hate` 是 `n × n` 的 `bool`，多组数据要清 `1..n` 段；`n = 1000` 时别开 `int`。
- 判定奇环必须只在「当前块内的点」上染色（`curVbcc`），拿全图的染色状态会串块。
- 一个人可能在多个点双里，`ok[u] |= check` 要累积，不能覆盖。
- 答案输出的是 **不能上桌的人数**（`!ok` 的个数），不是能上桌的。
- 补图里可能有点度数为 0，Tarjan 不会给它们建块，`ok` 保持 false，正好计入答案。

---

## C++ 移植要点

1. **类内静态数组**：原 java 的 `public static int[] head = new int[MAXN]` 写成 `inline static int head[MAXN];`（C++17 inline 变量），类外不用再定义。
2. **递归 → 显式栈**：P8435 的 `n = 5e5`、P5058 的 `n = 2e5`，W64Devkit 的默认栈只有几 MB，递归必爆。作者给的两套代码（`Code0x_xxx1` 迭代版 / `Code0x_xxx2` 递归版）都保留了，交题用 1 号。
3. **迭代栈帧**：`push(u, root, son, status, e)` 把递归函数里「接下来要用的局部变量」全存下来；`status` 取 `-1 / 0 / 1` 三态，对应「刚进点 / 子树返回 / 枚举到已访问边」。
4. **`low[v] == dfn[u]` 与 `>=`**：因为不跳过父边，`low[v] <= dfn[u]` 恒成立，两者等价；`Code04` 用 `>=` 是标准写法，`Code05` 用 `==` 是作者习惯，结果一样。
5. **点双的存储**：`Code04` 用一维数组 + `vbccl/vbccr` 区间（省内存），`Code05` 用 `vector<vector<int>>`（好排序）。`vbccArr` 要按 `n + m` 开，割点会重复出现。
6. **链式前向星**：`head / nxt / to`，`cntg` 从 1 开始，0 当哨兵；双向边加两次，数组开 `2m`。
7. **`int` 溢出**：`Code07` 的方案数、`Code06` 的答案都用 `long long`；`Code06` 里 `INT_MIN` 参与减法会爆，已单独兜底。
8. **输入输出**：`cin/cout` + `ios::sync_with_stdio(false); cin.tie(nullptr);`；多组数据用 `while (cin >> n >> m && (n || m))` 或 `while (cin >> n)` 形态，各题原样保留。
9. **自环与孤立点**：P8435 忽略自环、孤立点算一块；B3610 忽略孤立点；这两条规则在各题 `main` 里显式写了，换题时要重新确认。
10. **方法题**：`Code06` 保留 `Solution::minimumCost` 签名，`n / m / head...` 全做成 `inline static`，LeetCode 提交时只贴这个结构体。

## 正确性验证

[tests.py](../cpp/class193/tests.py)（先按各文件头注释的命令把 16 个 exe 编到 `build/`，再本机 Python 3 直接跑；标准答案全部在 Python 里独立实现，不复用 cpp 逻辑）。8 道题的两套版本都各跑一遍：

**Code01 割点**：构造图（两三角形 + 叶子，唯一割点 5）比对；80 组随机图（`n ≤ 7`，边概率 0.35，允许不连通），暴力「删掉 v 后连通块数是否变多」定割点。

**Code02 电力**：4 组手算数据（单边、链、三角形、全孤立点，分别是 2/3/3/3）；80 组随机图，暴力 `max` 删一个点后的连通块数。

**Code03 嗅探器**：3 组构造数据（含 `a=6,b=7`、`a=1,b=5`、两点一条边无解）；70 组随机连通图（生成树 + 随机加边，随机挑 `a,b`），暴力枚举删点判连通。

**Code04 / Code05 点双**：同构两三角形共点、孤立点、自环、`n=2` 一条边；各 60 组随机图（`n ≤ 7`）。暴力做法：枚举所有简单环，把「同处一个环」的边并查集合并，得到边块再取点集——bridge 自然成为单独一块。`Code04` 比对集合（顺序无关，含孤立点）；`Code05` 逐行比对（块内升序 + 块间字典序）。

**Code06 夺回据点**：4 组构造（链、带叶子的三角形、两点、一个五边形）+ 60 组随机连通图（`n ≤ 6`），暴力全排列 `n!` 模拟：每步检查剩余点连通、按「有无已夺邻居」计费，取最小。

**Code07 矿场搭建**：3 组构造（链、三角形、树）+ 60 组随机连通图（`n ≤ 6`），暴力枚举救援点集合，逐个「地震点」检查 `G - q` 的每个连通块里都有存活出口，取最小点数与方案数。

**Code08 圆桌骑士**：1 组构造 + 60 组随机 `hate` 集合（`n ≤ 6`，其余全连边），暴力在补图上枚举所有简单环，奇数长度的环标记环上所有点。

结果：`全部通过`（551 组随机/构造用例，每题两个版本各跑一遍，共 1102 次进程对拍）。16 个 cpp 用 `g++ -std=c++17 -Wall -O2` 编译全部 0 error 0 warning。

## 本集小结

- **割点**：`low[v] >= dfn[u]`，根再配 `son >= 2`；迭代版把「子树返回」和「返祖边」拆成两个 status，是后面所有点双代码的骨架。
- **删点后块数**：非根新增 `cut + 1`、根新增 `son`，答案别忘了减掉本来就有的那 1 块。
- **点双**：点栈 + `low[v] >= dfn[u]` 收块，弹出到 `v` 为止、`u` 手工补进每块；孤立点、自环、`u == v` 三个特判各题不同，抄模板时必须逐条确认。
- **必经点**：从 `a` 起搜，再要求 `dfn[b] >= dfn[v]`，把「b 在子树里」翻译成时间戳比较，不用额外判重。
- **应用题的套路**：先求点双，再数每个块的割点个数——`0` 个是整图一个块（特殊结论）、`1` 个是叶子块（必须自付）、`2` 个及以上不用管；`Code06`（最小花费，最后一块白嫖）和 `Code07`（救援点，乘积计数）是同一条思路的两个方向。
- **圆桌骑士**：补图 + 点双 + 二分染色判奇环，三步各错一点就全错，`curVbcc` 的「块内染色」是重点。
- 递归深度是这一集唯一的工程坑：所有 DFS 都能改写成 `status` 三态显式栈，模板已经备好，别等爆栈再改。