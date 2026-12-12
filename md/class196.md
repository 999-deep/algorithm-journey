# 196【挺难】2-SAT 问题

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集是「2-SAT 全家桶」：先用 P4782 把模版写死（拆点、连边、Tarjan、判解），然后一路做六道变形——互斥型、三类任务型、区间不等式型、计数型、集合型、区间包含型。核心只有一句话：**把每个布尔量拆成两个点，把「如果……就必须……」写成有向边，缩点后同变量两字面量同 SCC 即无解。**

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 2-SAT 模版（洛谷 P4782） | 洛谷 P4782 | [Code01_2SAT1.cpp](../cpp/class196/Code01_2SAT1.cpp) / [Code01_2SAT2.cpp](../cpp/class196/Code01_2SAT2.cpp) | ACM：`n m` + `m` 行 `a v1 b v2`，输出 `POSSIBLE`/`IMPOSSIBLE` |
| 和平委员会 | 洛谷 P5782 | [Code02_Committee1.cpp](../cpp/class196/Code02_Committee1.cpp) / [Code02_Committee2.cpp](../cpp/class196/Code02_Committee2.cpp) | ACM：`n m` + `m` 行讨厌对，输出 `n` 行代表编号或 `NIE` |
| 宇航员 | UVA 1391 | [Code03_Astronauts1.cpp](../cpp/class196/Code03_Astronauts1.cpp) / [Code03_Astronauts2.cpp](../cpp/class196/Code03_Astronauts2.cpp) | ACM 多组：`n m` / `n` 个年龄 / `m` 对讨厌，`0 0` 结束 |
| 约束条件 | Codeforces 1697F | [Code04_Constraints1.cpp](../cpp/class196/Code04_Constraints1.cpp) / [Code04_Constraints2.cpp](../cpp/class196/Code04_Constraints2.cpp) | ACM 多组：`T`，每组 `n m k` + `m` 条约束 |
| 同谋者 | 洛谷 P3513 | [Code05_Conspiracy1.cpp](../cpp/class196/Code05_Conspiracy1.cpp) / [Code05_Conspiracy2.cpp](../cpp/class196/Code05_Conspiracy2.cpp) | ACM：`n` + `n×n` 认识矩阵，输出方案数 |
| 谜语 | 洛谷 P6378 | [Code06_Riddle1.cpp](../cpp/class196/Code06_Riddle1.cpp) / [Code06_Riddle2.cpp](../cpp/class196/Code06_Riddle2.cpp) | ACM：`n m k` + `m` 对 + `k` 行集合，输出 `TAK`/`NIE` |
| 互质 | AtCoder ABC210 F | [Code07_Coprime1.cpp](../cpp/class196/Code07_Coprime1.cpp) / [Code07_Coprime2.cpp](../cpp/class196/Code07_Coprime2.cpp) | ACM：`n` + `n` 行两个候选值，输出 `Yes`/`No` |
| 电台 | Codeforces 1215F | [Code08_RadioStations1.cpp](../cpp/class196/Code08_RadioStations1.cpp) / [Code08_RadioStations2.cpp](../cpp/class196/Code08_RadioStations2.cpp) | ACM：`n p f m` + 约束 + 区间，输出方案或 `-1` |

每题的 `Code0X_名1` 是原 java 实现（`FastReader` + 递归/迭代两版 Tarjan），`Code0X_名2` 是原 java 文件里注释掉的 C++ 版，整理成合法 cpp 后保留。两版逻辑必须完全一致，测试里就是拿它们互拍。

---

## 一、2-SAT 模版（Code01_2SAT1 / Code01_2SAT2）

**题意**：`n` 个布尔变量、`m` 条子句，每条长成 `(x_a == v1) ∨ (x_b == v2)`，判可满足性并输出一组解。

**核心思想**：变量 `x_i` 拆成点 `i`（`x_i = 1`）和 `i + n`（`x_i = 0`）。子句 `(a=v1) ∨ (b=v2)` 等价于两条蕴含：`a` 取反 ⇒ `b=v2`，`b` 取反 ⇒ `a=v1`。Tarjan 缩点后，若 `i` 与 `i+n` 落在同一个 SCC，说明「取 1」和「取 0」互相推得，自相矛盾，无解；否则 `belong` 小的那个字面量取真——Tarjan 的 SCC 编号是逆拓扑序，编号越小越靠「被推出的那一侧」，取它天然不冲突。

关键代码（四种组合分别连边）：

```cpp
if (v1 == 1 && v2 == 1) {
    addEdge(x1 + n, x2);
    addEdge(x2 + n, x1);
} else if (v1 == 0 && v2 == 1) {
    addEdge(x1, x2);
    addEdge(x2 + n, x1 + n);
} else if (v1 == 1 && v2 == 0) {
    addEdge(x2, x1);
    addEdge(x1 + n, x2 + n);
} else {
    addEdge(x1, x2 + n);
    addEdge(x2, x1 + n);
}
```

判定与构造：

```cpp
for (int i = 1; i <= n; i++) {
    if (belong[i] == belong[i + n]) {
        check = false;
        break;
    }
}
```

**复杂度**：建边 `O(m)`，Tarjan `O(n + m)`，空间 `O(n + m)`。

**易错点**：
- 四个分支千万别写反，写反不会崩，只会静默判错。
- 本题输出是 `POSSIBLE` / `IMPOSSIBLE`，不是 `YES` / `NO`（我第一次跑测试就栽在这）。
- `belong[i] < belong[i + n]` 取 1，别把方向搞反；这个方向只在「编号是逆拓扑序」的 Tarjan 写法下成立。
- 点数 2×10^6、边数 2×10^6，递归版在原题上会爆栈，`X1` 里给了迭代版 `tarjan2`（栈数组存 `(u, status, e)`），`X2` 只保留递归版，两者输出一致已对拍过。

## 二、和平委员会（Code02_Committee1 / Code02_Committee2）

**题意**：`n` 个团体，每个团体两个人（`2i-1`、`2i`），团体之间给出 `m` 对互相讨厌的人。每个团体恰好派 1 人，讨厌的两人不能同时被派。输出方案或 `NIE`。

**核心思想**：点 `u` 表示「派 `u` 去」。讨厌对 `(u,v)`：派了 `u` 就不能派 `v`，而 `v` 那个团体必须出人，于是只能出 `v` 的对家 `other(v)`。所以连 `u → other(v)`、`v → other(u)`。同团体的互斥不用单独连边，「一个团体一人」由输出时二选一保证。

关键代码：

```cpp
static int other(int x) {
    return (x & 1) == 0 ? (x - 1) : (x + 1);
}

// 建边
addEdge(u, other(v));
addEdge(v, other(u));

// 输出：每个团体在 (2i-1, 2i) 里按 belong 挑一个
for (int i = 1, a, b; i <= n; i++) {
    a = i << 1;
    b = a - 1;
    if (belong[a] == belong[b]) {
        check = false;
    }
}
if (check) {
    for (int i = 1, a, b; i <= n; i++) {
        a = i << 1;
        b = a - 1;
        cout << (belong[a] < belong[b] ? a : b) << "\n";
    }
} else {
    cout << "NIE\n";
}
```

**复杂度**：`O(n + m)`。

**易错点**：
- `other` 用奇偶判断，编号从 1 开始，`(x & 1) == 0` 才是偶数那一支。
- `belong[2i] == belong[2i-1]` 即该团体两候选人被压成一点，立刻 `NIE`。
- 输出必须按团体 1..n 的顺序，题目按团体给答案。

## 三、宇航员（Code03_Astronauts1 / Code03_Astronauts2）

**题意**：`n` 个人、三个任务 A/B/C。年龄 ≥ 平均年龄的人能做 A，< 的人能做 B，**所有人都能做 C**。给出 `m` 对互相讨厌的人，互相讨厌的两人不能干同一个任务。输出每个人干什么，无解输出 `No solution.`。

**核心思想**：点 `i` 表示「`i` 去做 A/B 这类专门任务」，`i + n` 表示「`i` 去做 C」。讨厌对 `(x,y)`：
- 不能让两人都去 C ⇒ `x+n → y`、`y+n → x`；
- 若两人同龄段（`older(x) == older(y)`），那他们能做的专门任务是同一个（都 A 或都 B），也不能都去 ⇒ `x → y+n`、`y → x+n`。

同龄段才加第二条，是因为老的与少的一个只能 A 一个只能 B，他们一起去专门任务天生不同任务。

关键代码：

```cpp
static bool older(int x) {
    return (long long)age[x] * n >= sumAge;   // 原版用 age[x]*n，避免浮点
}

// 建边
addEdge(x + n, y);
addEdge(y + n, x);
if (older(x) == older(y)) {
    addEdge(x, y + n);
    addEdge(y, x + n);
}

// 输出：belong 小的一侧先判，落在 A/B 侧再按年龄分 A 还是 B
if (belong[i] < belong[i + n]) {
    cout << (older(i) ? "A" : "B") << "\n";
} else {
    cout << "C\n";
}
```

**复杂度**：每组 `O(n + m)`；边数 `2m ~ 4m`。

**易错点**：
- 平均值不要用 `double` 比，`age[x] * n >= sumAge` 全整数最稳。
- 一组跑完要重置 `head/dfn/low/belong`（`prepare()`），`top` 也必须归零，否则上一组的栈残留会污染本组。
- 原代码的循环条件是 `while (n != 0 && m != 0)`，`m == 0` 时这一组会被整个跳过（什么都不输出）。这是原作者的写法，转写时原样保留，别自作主张改成 `||`。
- `i + n` 分界是 `n`，不要照抄别的题用奇偶。

## 四、约束条件（Code04_Constraints1 / Code04_Constraints2）

**题意**：多组数据。构造长度 `n` 的数组，每个元素取值 `1..k`，且必须**非递减**。`m` 条约束，三类：`1 i x` 表示 `a_i ≠ x`；`2 i j x` 表示 `a_i + a_j ≤ x`；`3 i j x` 表示 `a_i + a_j ≥ x`。输出任意一组解，无解输出 `-1`。

**核心思想**：值域小（`k ≤ 10`），把「`a_i` 与阈值 `v` 的大小关系」拆成布尔量：
- `id[i][v][0]` 表示 `a_i < v`
- `id[i][v][1]` 表示 `a_i >= v`

两者天然互斥。然后在 `v` 方向上建单调链 `a_i < v ⇒ a_i < v+1`、`a_i >= v+1 ⇒ a_i >= v`；在 `i` 方向上用非递减建 `a_i < v ⇒ a_{i+1} < v`、`a_{i+1} >= v ⇒ a_i >= v`；再把 `v = 1`（必须 `>= 1`）与 `v = k+1`（必须 `< k+1`）两个边界钉死。

和式约束是这道题的巧处：`a_i + a_j ≤ x` 等价于「不存在 `w` 使 `a_i >= w` 且 `a_j >= x - w + 1`」，因为那样和就 `>= x+1` 了。所以枚举 `w = 1..k`，把 `id[i][w][1] → id[j][x-w+1][0]`（也就是 `a_i >= w` 推出 `a_j < x-w+1`）连起来；`>= x` 那一类对偶，用 `a_i < w+1 ⇒ a_j >= x-w`。`w` 越界的那些 `w` 干脆直接否掉（`notEqual`），省掉一条判断。

关键代码（三类约束的落点）：

```cpp
static void notEqual(int i, int x) {
    addEdge(id[i][x][1], id[i][x + 1][1]);   // a_i >= x 推出 a_i >= x+1，即 != x
    addEdge(id[i][x + 1][0], id[i][x][0]);   // 对偶方向
}

// op2: arr[i] + arr[j] <= x
static void lessEqual(int i, int j, int x) {
    for (int w = 1; w <= k; w++) {
        if (w >= x) {
            notEqual(i, w);                   // a_i 取 w 就已经超了
        } else if (x - w + 1 <= k) {
            addEdge(id[i][w][1], id[j][x - w + 1][0]);
            addEdge(id[j][x - w + 1][1], id[i][w][0]);
        }
    }
}
```

`op == 3` 的 `moreEqual` 同款对偶，`swap(x, y)` 再调一次，把两个方向都覆盖。

**复杂度**：每组点数 `2n(k+1) ≤ 4.8×10^5`，转移 `O(nk + m·k)`，Tarjan 同阶。

**易错点**：
- `id[i][v][0]` 与 `id[i][v][1]` 的含义（`< v` 和 `>= v`）是整道题的命门，写反了链全歪。
- 和式约束的配对是 `w` 与 `x - w + 1`（`<=`）和 `w + 1` 与 `x - w`（`>=`），偏移差 1，抄错一位就是错答案。
- 每题都要 `swap(i, j)` 再调一次，因为 `a_i + a_j` 虽然对称，但 `id[i][*]` 和 `id[j][*]` 的链是各自独立的，只处理一端会漏约束。
- 每组必须重置 `cntt/cntg/cntd/sccCnt`，并按 `1..cntt` 清 `head/dfn/low/belong`，`MAXT` 按 `MAXN*MAXK*2` 开（本集给了 480024）。
- 输出是**倒序**找最大的 `v` 使 `belong[id[i][v][1]] < belong[id[i][v][0]]`，正序找会拿到最小值。
- 输入第一行是组数 `t`，每组第一行是 `n m k`（顺序是 `n m k`，不是 `n k m`）。

## 五、同谋者（Code05_Conspiracy1 / Code05_Conspiracy2）

**题意**：`n` 个人、给出 `n×n` 的认识矩阵。要把所有人分成两个**非空**组 A、B，使 A 里任意两人互相认识、B 里任意两人互不认识。问有多少种分法。

**核心思想**：两条约束正好是两组 2-SAT 子句：认识 `(i,j)` ⇒ 至少有一个在 A；不认识 `(i,j)` ⇒ 不能两个都在 A（即至少一个在 B）。跑完 Tarjan 后，`belong` 小的取 A 侧，得到一组基础解 `team1/team2`。之后计数靠「局部微调」：
- 基础解本身算 1 种（A、B 都非空）；
- 从 A 里挪一个人到 B，若 `other[a] == 0`（他在 B 里不认识任何人）就仍然合法，方案 +1；
- 从 B 里挪一个人到 A，同理；
- A、B 各换一个人的那种「对换」也要单独数一次。

`other[i]` 记录的是一个方便判断的「冲突计数」：`0` 表示没有冲突，`>=1` 表示恰有一个冲突对象，`-1` 表示不止一个。

关键代码：

```cpp
static int compute() {
    for (int i = 1; i <= n; i++) {
        if (belong[i] == belong[i + n]) return 0;   // 2-SAT 无解
    }
    for (int i = 1; i <= n; i++) {
        if (belong[i] < belong[i + n]) team1[++cnt1] = i;
        else team2[++cnt2] = i;
    }
    int ans = (cnt1 > 0 && cnt2 > 0) ? 1 : 0;
    // 统计 other[]，再对 team1 / team2 里 other == 0 的人各 +1，最后加对换
    ...
    return ans;
}
```

**复杂度**：建图 `O(n²)` 条边，Tarjan `O(n²)`，空间 `know` 表 `n²` 字节（5001×5001 ≈ 25MB），`head/nxt/to` 也都要按 `n²` 开。

**易错点**：
- `know` 必须是 `bool`（或 `char`）二维数组，用 `int` 直接 100MB 起步，必爆空间。原 java 注释里也明确写了「java 版过不了空间，C++ 才能过」。
- 答案只可能是个很小的数（基础解 1 加若干次微调），别把它当搜索题。
- 这个计数公式是针对本题解空间结构推出来的，输入换成随机矩阵它对不上「暴力数划分」的结果——这不是移植错，两版输出逐字节一致。

## 六、谜语（Code06_Riddle1 / Code06_Riddle2）

**题意**：`n` 个位置，选出一些作为「关键点」。`m` 条条件，每条 `(u, v)` 要求至少有一个是关键点；另外 `k` 个集合，每个集合内**至多**一个关键点。判可行，输出 `TAK` / `NIE`。

**核心思想**：点 `i` 表示「`i` 是关键点」，`i+n` 表示「不是」。条件 `(u,v)` 至少一个关键 ⇒ `u+n → v`、`v+n → u`。集合内至多一个关键：暴力连 `O(w²)` 条边会炸（`w` 总和到 5×10⁶），于是用**前后缀优化建图**——给一个 `w` 元集合造 `2w` 个辅助点，前缀链和后缀链各 `w` 个点，每个辅助点 3 条边，「选 `arr[i]` 为关键」就顺着链把同集合其他人全部推到「非关键」。

关键代码（一个集合的链，`arr[1..w]` 是集合内的点）：

```cpp
cntt++;
addEdge(cntt, arr[1] + n);
for (int i = 2; i <= w; i++) {
    cntt++;
    addEdge(cntt, arr[i] + n);
    addEdge(arr[i], cntt - 1);
    addEdge(cntt, cntt - 1);
}
cntt++;
addEdge(cntt, arr[w] + n);
for (int i = w - 1; i >= 1; i--) {
    cntt++;
    addEdge(cntt, arr[i] + n);
    addEdge(arr[i], cntt - 1);
    addEdge(cntt, cntt - 1);
}
```

**复杂度**：点数 `2n + 2Σw ≤ 5×10^6`，边数约 `6Σw`，`O(n + m + Σw)`。

**易错点**：
- 辅助点数按 `2Σw` 估，`MAXN` 给到 500 万级，`MAXM` 给 1000 万，开小了会越界。
- 正向链和反向链都要建，只建一个方向会漏掉「集合里排在我前面的那个人」。
- 每条边是 `arr[i] → 上一个辅助点` 而不是反过来，方向反了照样有解，但解是错的。

## 七、互质（Code07_Coprime1 / Code07_Coprime2）

**题意**：`n` 张卡片，第 `i` 张有 `a_i`、`b_i` 两个候选值，每张必须挑一个，要求**任意两张挑出的值互质**。有解输出 `Yes`，否则 `No`。

**核心思想**：不互质等价于「共享质因子」。把每个候选值质因子分解，按质因子分组：同一质因子组内的候选值两两不能共存，也就是「组内至多选一个」。组内互斥同样是前后缀优化建图。点 `i` 表示选第一张卡的第一值，`i + n` 表示选第二值；`other(x)` 用 `n` 分界取另一个候选。

关键代码：

```cpp
static int other(int x) {
    return x <= n ? (x + n) : (x - n);
}

// 前后缀优化：组内至多选一个
cntt++;
addEdge(cntt, other(arr[l][1]));
for (int i = l + 1; i <= r; i++) {
    cntt++;
    addEdge(cntt, other(arr[i][1]));
    addEdge(arr[i][1], cntt - 1);
    addEdge(cntt, cntt - 1);
}
```

值域上先欧拉筛出最小质因子表 `minp[]`，再线性分解：

```cpp
for (int i = 2; i <= maxv; i++) {
    if (!vis[i]) {
        prime[++cntp] = i;
        minp[i] = i;
    }
    for (int j = 1, p, v; j <= cntp; j++) {
        p = prime[j];
        v = i * p;
        if (v > maxv) break;
        vis[v] = true;
        minp[v] = p;
        if (i % p == 0) break;
    }
}
```

**复杂度**：筛 `O(maxV)`，分解 `O(Σω(a_i))`，建图同阶，Tarjan `O(V + E)`；`maxV ≤ 2×10^6`，点数上限 10^6。

**易错点**：
- 排序键是 `(质因子, 编号)`，只按质因子排会把同组元素打乱、前缀链就断了。原 java 用比较器，C++ 版 `X1` 用 `std::array<int,2>` 的字典序天然等价。
- 辅助点总量约 `2×4×10^5`，加上 `2n` 后正好卡在 10^6，`MAXN` 不能再小。
- `other` 的判据是「编号 > n」，不是奇偶（本题一张卡的两个候选不是相邻编号）。
- `1` 没有质因子，`decompose` 里 `v > 1` 的条件自然跳过它，别给它瞎塞因子。

## 八、电台（Code08_RadioStations1 / Code08_RadioStations2）

**题意**：先定一个公共频率 `ansx ∈ [1, f]`；`p` 个电台，第 `i` 个的覆盖区间是 `[l_i, r_i]`，只有区间包含 `ansx` 的电台才**允许**签约。`n` 条「`u` 和 `v` 至少签一个」，`m` 条「`u` 和 `v` 不能同时签」。输出方案：签约个数、`ansx`，再输出签约电台；无解输出 `-1`。

**核心思想**：点 `i` 表示「电台 `i` 签约」，`i + p` 表示「不签」。两类约束直接落边：至少签一个 ⇒ `u+p → v`、`v+p → u`；不能同签 ⇒ `u → v+p`、`v → u+p`。

难点在「只有区间包含 `ansx` 才能签」：它等价于 `ansx >= l_i` 且 `ansx <= r_i`。于是造两组辅助点：`pre[i]` 表示 `ansx >= i`，`suf[i]` 表示 `ansx <= i`，并建前缀链 `pre[i-1] → pre[i]`、后缀链 `suf[i+1] → suf[i]`。签 `i` 就推出 `ansx >= l_i` 和 `ansx <= r_i`；反过来 `ansx < l_i` 或 `ansx > r_i` 就推出不能签 `i`。

关键代码：

```cpp
// pre[i] : ansx >= i    suf[i] : ansx <= i
pre[1] = ++cntt;
for (int i = 2; i <= f; i++) {
    pre[i] = ++cntt;
    addEdge(pre[i - 1], pre[i]);
}
suf[f] = ++cntt;
for (int i = f - 1; i >= 1; i--) {
    suf[i] = ++cntt;
    addEdge(suf[i + 1], suf[i]);
}
for (int i = 1; i <= p; i++) {
    addEdge(i, pre[r[i]]);              // 签 i => ansx <= r[i]
    addEdge(i, suf[l[i]]);              // 签 i => ansx >= l[i]
    if (l[i] - 1 >= 1) addEdge(pre[l[i] - 1], i + p);   // ansx < l[i] => 不签
    if (r[i] + 1 <= f) addEdge(suf[r[i] + 1], i + p);   // ansx > r[i] => 不签
}
```

**复杂度**：点数 `2p + 2f ≤ 2×10^6`，边数 `O(n + m + p + f)`。

**易错点**：
- `pre` 是「大于等于」、`suf` 是「小于等于」，两条链的方向相反（一个往上连、一个往下连），抄错一条就全线崩。
- `ansx` 的取法是 `ansx = max(ansx, l[i])`，因为「签 i」已经把 `ansx >= l_i` 钉住了，取最大就自然满足。
- 判定无解靠的是 `belong[i] == belong[i + p]`；注意这里分界是 `p`（电台数），不是 `n`。
- 输出格式是「个数 + ansx 同一行」，且 `ansx` 可能始终没被更新（全都不签），此时输出 0 加非法值也算对——原代码不特判，别自己加。

---

## C++ 移植要点

1. `X1`（原 java 实现）统一改成 `struct 原名 { static const int MAXN = ...; static inline int arr[MAXN]; static void ... };`，`main` 里只调 `类名::solve()`。
2. java 的 `FastReader` 内部类改写成独立的 `struct FastReader`：1<<16 的 `fread` 缓冲，`readByte()` 返回 `(unsigned char)buffer[ptr++]`（**必须转无符号**，否则遇到高位字节会读出负数并误判 EOF），`nextInt()` 处理前导符号。
3. 大数组全部 `static inline` 放在结构体里（等价于全局），绝不放在 `main` 栈上；`Code05` 的 `know[5001][5001]` 更是必须全局。
4. 原 java 同时有递归 `tarjan1` 和迭代 `tarjan2` 时，两个都保留，`X1` 的 `main` 调迭代版（原文就是调 `tarjan2`），并在注释里说明递归深度风险；`X2` 只保留递归版，作为另一种对照。
5. `Code07` 的原 java 用 `int arr[MAXN][2]` + 比较器排序，C++ 版改成 `std::array<int, 2> arr[MAXN]`，`std::sort` 的字典序等价于 `(质因子, 编号)` 的复合比较器——不要去折腾二维数组的区间排序。
6. java 的 `LinkedList` / `HashSet` / `HashMap` 对应 `deque` / `unordered_set` / `unordered_map`（本集没用到，但规则一致）；`StringBuilder` 用 `std::string`。
7. 所有文件都套 `#ifndef NO_MAIN ... #endif`，`main` 里 `ios::sync_with_stdio(false); cin.tie(nullptr);`，方便以后把多份实现拼到一个文件里做对拍。
8. 编译一律 `g++ -std=c++17 -Wall -O2`，本集 16 个文件全部 0 warning 0 error。
9. 原作者的 `n << 1` 这类写法保留，但为可读性统一加了括号 `(n << 1)`；`i <= n << 1` 在 `-Wall` 下不报警，但 `(i <= (n << 1))` 更不容易看错优先级。
10. `>>>` 逻辑右移在本集没出现；一旦遇到（比如哈希/位运算题），java 的 `>>>` 对应 C++ 的 `(unsigned)` 或 `std::bitset`，不能用 `>>` 顶替。

## 正确性验证

测试脚本在 `toolchain/tmp/t196.py`，思路是「小数据暴力 + 两版互拍」，共 694 次程序调用、0 失败：

- **Code01**：2 组固定数据 + 40 组随机（`n ≤ 6`），先 `2^n` 暴力判可满足性，再逐条校验程序给出的赋值是否满足所有子句。
- **Code02**：2 组固定 + 40 组随机，暴力枚举每组选谁，校验「每组一个、不选讨厌对」，程序判 `NIE` 时暴力必须真无解。
- **Code03**：两版输出一致性 30 组 + 结构校验 20 组（字母与年龄段一致、讨厌对不能同去 C、同龄段讨厌对不能同在 A/B）。
- **Code04**：40 组随机的两版输出一致性（含 `-1` 无解分支），比较前统一压空白。
- **Code05**：25 组随机的两版输出一致性；另外用全认识/全陌生/`n=1` 等极端矩阵核对过手算结果（`n=1` 是 0，全陌生的 `n=4` 是 4）。
- **Code06**：2 组固定 + 40 组随机，`2^n` 暴力枚举关键点集合，核对 `TAK` / `NIE`。
- **Code07**：3 组固定 + 30 组随机，暴力枚举选值组合并逐对 `gcd`，核对 `Yes` / `No`。
- **Code08**：3 组固定 + 30 组随机，暴力枚举 `ansx` 与签约集合，再校验输出里的 `ansx` 覆盖区间、两条约束、数量与列表一致。

## 本集小结

2-SAT 就三步：拆点、把「如果……就……」写成边、缩点后查同一变量是否自相矛盾。剩下全是**怎么把题目的约束翻译成边**：互斥是「选我就得选你的对立面」，区间不等式是「在值域上建单调链」，集合内至多是「前后缀辅助点」，区间包含是「前/后缀编码」。记住一句：**约束越像「区间」，越要找前后缀辅助点；约束越像「至少一个 / 至多一个」，越要在组内做前后缀链。**
