# 188【必备】欧拉路径与欧拉回路

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

这一集讲的是欧拉路：什么样的图有解（度数条件 + 连通性），怎么在 `O(n+m)` 里把路求出来（Hierholzer 算法），以及最麻烦的一步——**怎么让求出来的路字典序最小**。后半集全是「把别的题目翻译成欧拉路」的实战：de Bruijn 序列（密码串、太鼓达人）、垃圾车拆环、邮递员压缩链、丁香之路补奇点。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 有向图的欧拉路径 | 洛谷 P7771 | [Code01_DirectedEuler1.cpp](../cpp/class188/Code01_DirectedEuler1.cpp) · [Code01_DirectedEuler2.cpp](../cpp/class188/Code01_DirectedEuler2.cpp) | ACM：`n m` + `m` 条 `u v`；无解输出 `No` |
| 无向图的欧拉路径 | 洛谷 P2731 | [Code02_UndirectedEuler1.cpp](../cpp/class188/Code02_UndirectedEuler1.cpp) · [Code02_UndirectedEuler2.cpp](../cpp/class188/Code02_UndirectedEuler2.cpp) | ACM：`m` + `m` 条 `u v`（点 1..500）；无解输出 `No` |
| 合法排列数对 | LeetCode 2097 | [Code03_Arrangement1.cpp](../cpp/class188/Code03_Arrangement1.cpp) · [Code03_Arrangement2.cpp](../cpp/class188/Code03_Arrangement2.cpp) | 方法题：`validArrangement`；`main` 跑官方样例 |
| 词链 | 洛谷 P1127 | [Code04_WordChain1.cpp](../cpp/class188/Code04_WordChain1.cpp) · [Code04_WordChain2.cpp](../cpp/class188/Code04_WordChain2.cpp) | ACM：`m` + `m` 个单词；用 `.` 连接，无解输出 `***` |
| 无序字母对 | 洛谷 P1341 | [Code05_LetterPairs1.cpp](../cpp/class188/Code05_LetterPairs1.cpp) · [Code05_LetterPairs2.cpp](../cpp/class188/Code05_LetterPairs2.cpp) | ACM：`m` + `m` 个字母对；无解输出 `No Solution` |
| 破解保险箱 | LeetCode 753 | [Code06_CrackingTheSafe1.cpp](../cpp/class188/Code06_CrackingTheSafe1.cpp) · [Code06_CrackingTheSafe2.cpp](../cpp/class188/Code06_CrackingTheSafe2.cpp) | 方法题：`crackSafe(n, k)`；`main` 跑样例 |
| 所有可能的密码串 | POJ 1780 | [Code07_Password1.cpp](../cpp/class188/Code07_Password1.cpp) · [Code07_Password2.cpp](../cpp/class188/Code07_Password2.cpp) | ACM：多组 `n`，读到 `0` 结束 |
| 太鼓达人 | 洛谷 P10950 / LOJ 10110 | [Code08_Taiko1.cpp](../cpp/class188/Code08_Taiko1.cpp) · [Code08_Taiko2.cpp](../cpp/class188/Code08_Taiko2.cpp) | ACM：`n`；输出「长度 + 方案」 |
| 垃圾车 | 洛谷 P3520 | [Code09_GarbageTruck1.cpp](../cpp/class188/Code09_GarbageTruck1.cpp) · [Code09_GarbageTruck2.cpp](../cpp/class188/Code09_GarbageTruck2.cpp) | ACM：`n m` + `m` 条 `u v s t`；无解输出 `NIE` |
| 邮递员 | 洛谷 P3443 | [Code10_Postman1.cpp](../cpp/class188/Code10_Postman1.cpp) · [Code10_Postman2.cpp](../cpp/class188/Code10_Postman2.cpp) | ACM：`n m` + `m` 条有向边 + `t` 个序列；无解输出 `NIE` |
| 丁香之路 | 洛谷 P6628 | [Code11_DingXiangRoad1.cpp](../cpp/class188/Code11_DingXiangRoad1.cpp) · [Code11_DingXiangRoad2.cpp](../cpp/class188/Code11_DingXiangRoad2.cpp) | ACM：`n m s` + `m` 条 `u v`；输出 `n` 个答案 |

> 每题两个文件：`...1` 是从 java 逐行转写的版本（`main` 调迭代版 `euler2`），`...2` 是原 java 里注释掉的那份 C++ 参考实现（全局数组 + 自由函数，`main` 调递归版 `euler`）。两者逻辑等价，方便对照。

---

## 一、有向图的欧拉路径（Code01）

**题意**：`n` 个点 `m` 条有向边，判断是否存在欧拉路径，存在则输出**字典序最小**的一条点序列，否则输出 `No`。

**思路推导**：有向图有欧拉路的条件是：把边按起点分组后，`outDeg - inDeg` 只有 0、+1、-1 三种值，且最多一个 +1（起点）、最多一个 -1（终点），并且所有非孤立点要连在一个弱连通块里。

求路用 Hierholzer：从起点出发，每走到一个点就把它的边一条条"消耗"掉，走不动了就把当前点压进答案栈、回溯。因为**回溯顺序是逆序的**，最后倒着输出就是答案。

要让字典序最小，关键是让每次「先走字典序小的边」。做法是先把所有边按 `(起点, 终点)` 排序，再**倒着**头插进链式前向星——头插会把顺序反过来，倒着插正好让出边表变成升序：

```cpp
sort(edgeArr + 1, edgeArr + m + 1, EdgeCmp());
for (int l = 1, r = 1; l <= m; l = ++r) {
    while (r + 1 <= m && edgeArr[l][0] == edgeArr[r + 1][0]) r++;
    for (int i = r, u, v; i >= l; i--) {   // 倒序插入
        u = edgeArr[i][0]; v = edgeArr[i][1];
        outDeg[u]++; inDeg[v]++; addEdge(u, v);
    }
}
```

**迭代版 Hierholzer**（`euler2`，`main` 默认用它，递归版在 2e5 边时会爆栈）：

```cpp
static void euler2(int node) {
    top = 0; sta[++top] = node;
    while (top > 0) {
        int u = sta[top--];
        int e = cur[u];
        if (e != 0) {
            cur[u] = nxt[e];
            sta[++top] = u;          // 自己还得回来继续找出边
            sta[++top] = to[e];
        } else {
            path[++cntp] = u;        // 没边了，进答案栈
        }
    }
}
```

**复杂度**：建图与排序 `O(m log m)`，Hierholzer `O(n + m)`，空间 `O(n + m)`。

**易错点**：

- **字典序最小的起点**：有回路时必须从**编号最小且有出边**的点出发，不能随便挑一个。`directedStart` 的最后一段就是在干这件事。
- 判定 `(start == -1) ^ (end == -1)` ——「只有起点没有终点」这种半截情况也是无解。
- 求完后要检查 `cntp == m + 1`，否则说明图不连通（有边走不到）。
- 递归版和迭代版压栈顺序不同，别混着改；`path` 都是逆序存，输出要倒着走。
- 逐行转写时 `Comparator<int[]>` 要换成 `std::array<int,2>` 才能被 `std::sort` 交换，`int[][2]` 是不可赋值的。

---

## 二、无向图的欧拉路径（Code02）

**题意**：`m` 条无向边（点编号 1..500），有解输出字典序最小的点序列（每行一个点），否则输出 `No`。

**思路推导**：无向图条件是**奇度点个数为 0 或 2**；为 0 时从最小的有边点出发（欧拉回路），为 2 时从较小的那个奇点出发。无向边拆成两条有向边，但两条边共用一个 `id`，用 `visEdge[id]` 保证一条边只走一次——**不能**用「点是否访问过」代替，否则会漏边走不完。

```cpp
static void euler2(int node) {
    top = 0; sta[++top] = node;
    while (top > 0) {
        int u = sta[top--];
        int e = cur[u];
        if (e != 0) {
            cur[u] = nxt[e];
            if (!vis[eid[e]]) {
                vis[eid[e]] = true;
                sta[++top] = u;
                sta[++top] = to[e];
            } else {
                sta[++top] = u;      // 反向边走过了，把 u 塞回去继续找
            }
        } else {
            path[++cntp] = u;
        }
    }
}
```

**复杂度**：排序 `O(m log m)`，遍历 `O(n + m)`。

**易错点**：

- 边去重按 `id`，不按点。
- 一条无向边拆成两条弧但**共用一个 id**，`deg` 是在遍历这 `2m` 条弧时给弧尾 `+1`，每个端点正好各加一次；别在 `addEdge` 里再手动加一遍。
- `vis` 数组要开到 `m + 1`（按边 id 索引），不是 `2m`。
- 起点：奇点存在时取**第一个**奇点（编号最小的），这一步决定字典序。

---

## 三、合法排列数对（Code03）

**题意**：LeetCode 2097。`n` 个数对 `(a, b)` 首尾相接排一列，每个数对用一次，返回任一合法排列。

**思路推导**：数对就是有向边，题目就是要一条**经过所有边的路径**——欧拉路径。数值范围到 `1e9`，先离散化：把所有出现的数排序去重，用二分 `kth()` 查排名，把图压到 `2n` 个点内。

```cpp
static int kth(int num) {          // 离散化后找排名（1 基）
    int l = 1, r = n, ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;    // java 的 (l+r)>>>1，非负区间等价
        if (sortv[mid] >= num) { ans = mid; r = mid - 1; }
        else l = mid + 1;
    }
    return ans;
}
```

求完路径后，因为 `path` 是**逆序的点序列**，输出边的顺序刚好是「相邻两点配对、从后往前」：

```cpp
vector<vector<int>> ans(m, vector<int>(2));
for (int i = 0, j = cntp; i < m; i++, j--) {
    ans[i][0] = sortv[path[j]];
    ans[i][1] = sortv[path[j - 1]];
}
```

**复杂度**：离散化 `O(m log m)`，建图与欧拉 `O(m)`，空间 `O(m)`。

**易错点**：

- 这题**不要求字典序**，所以链式前向星不用排序，转写时保留了原样。
- `path[cntp]` 是哨兵，配对从 `j = cntp` 开始正好跳过它；若从 `cntp-1` 开始会少一条边。
- C++ 版数组是 `Solution` 的普通成员（9 个 20 万数组约 7MB），`main` 里必须 `new` 到堆上；1 号文件按 java 的做法改成 `inline static` 放静态区。
- `(l + r) >>> 1` 在 C++ 写成 `(l + r) >> 1` 时要注意区间必须非负，否则会变成算术右移。

---

## 四、词链（Code04）

**题意**：洛谷 P1127。`m` 个单词排成链，前一个的尾字母等于后一个的首字母，每个词用一次，输出字典序最小的链（`.` 连接），无解输出 `***`。

**思路推导**：26 个字母当点，每个单词是一条**带权（单词本身）的有向边**。字典序最小要求同一个点的出边按单词字典序排序——原代码先按 `(首字母, 单词)` 排序，再倒插链式前向星。

边权就是答案本身，所以回溯时把「进入这个点的单词」压栈：

```cpp
static void euler(int u, const string& w) {
    for (int e = cur[u]; e > 0; e = cur[u]) {
        cur[u] = nxt[e];
        euler(to[e], weight[e]);
    }
    path[++cntp] = w;
}
```

输出时 `path[cntp-1]` 才是第一个词（`path[cntp]` 是空串哨兵），之后从 `cntp-2` 一路倒着 `"." + path[i]`。

**复杂度**：排序 `O(m log m · L)`（字符串比较），欧拉 `O(m)`，空间 `O(m · L)`。

**易错点**：

- 起点规则和 Code01 一样；另外 `.` 的 ASCII 比字母小，所以「先输出第一个词、其余前面加 `.`」天然是字典序最小的拼法。
- `directedStart` 里「有回路时从最小的有出边点出发」不能漏，否则样例就过不了。
- `path` 是 `string` 数组，不能和 `int` 版的输出下标混用。
- 排序比较器要按 `eidArr` 里的下标去比 `a[]` 和 `str[]`，别直接排字符串数组，那样会丢掉边编号的对应关系。

---

## 五、无序字母对（Code05）

**题意**：洛谷 P1341。`m` 个字母对（`A~Z`、`a~z`，对内无序），构造长度 `m+1` 的串让每对字母相邻出现，输出字典序最小的方案，无解输出 `No Solution`。

**思路推导**：字母当点（`A~Z → 1..26`，`a~z → 27..52`），字母对是无向边，跑无向欧拉路。点数只有 52，用**邻接矩阵**（`graph[u][v]` 记剩余边数）比链式前向星更省事，`cur[u]` 单调右移，总代价 `O(52²)`：

```cpp
static void euler(int u) {
    for (int v = cur[u]; v <= n; v = cur[u]) {
        cur[u]++;
        if (graph[u][v] > 0) {
            graph[u][v]--;
            graph[v][u]--;
            euler(v);
        }
    }
    path[++cntp] = u;
}
```

**复杂度**：建图 `O(m)`，欧拉 `O(52² + m)`。

**易错点**：

- 状态是**边数不是布尔值**：同一个字母对可能出现多次，`graph[u][v]--` 而不是置 0。
- 判断连通同样要靠 `cntp == m + 1`；孤立点（`deg == 0`）不参与选起点。
- `getChar` 里两组区间是 `1..26` 和 `27..52`，别把偏移写成 `+26`。
- 递归深度最大 1327，安全。

---

## 六、破解保险箱 / 所有可能的密码串（Code06、Code07）

**题意**：`n` 位密码、每位 `k` 种取值（Code07 固定 `k = 10`，多组数据读到 0），构造**最短**字符串使所有密码都作为连续子串出现，且字典序最小。

**思路推导**：这是 **de Bruijn 序列**，把问题翻译成有向欧拉回路：

- 点 = 长度为 `n-1` 的串（共 `k^(n-1)` 个），用 `0..m-1` 的 `k` 进制数编号；
- 边 = 「在末尾追加一位」，从 `u` 追加 `ne` 走到 `(u*k + ne) % m`，边权就是 `ne`；
- 每个点入度 = 出度 = `k`，必然存在欧拉回路，回路长度 `k^n`，所以最短长度是 `k^n`（答案串长 `k^n + n - 1`）。

```cpp
static void euler1(int u, int e) {
    while (cur[u] < k) {
        int ne = cur[u]++;
        euler1((u * k + ne) % m, ne);
    }
    path[++cntp] = e;
}
```

答案 = `n-1` 个 `'0'` + 倒序的 `path[cntp-1 .. 1]`（`path[cntp]` 是 `-1` 哨兵）。

**复杂度**：点数 `k^(n-1)`、边数 `k^n`，时间空间都是 `O(k^n)`；`n ≤ 4, k ≤ 10` 时点最多 1000。

**易错点**：

- `path` 存的是**边权**（追加的那一位），不是点编号，输出前要转成字符。
- `k = 1` 是合法边界（只有全 0 一种密码，答案 `"00"` 这种），`m = 1` 时取模不会出错，但循环里 `m` 别用 0。
- 多组数据（Code07）每组都要 `prepare` 重新清 `cur[0..m-1]`，`cntp` 归零。
- Code07 的递归深度是 `10^n` 级别（n=6 时百万），**只能用迭代版** `euler2`——原作者在注释里专门标了这句。
- 递归版 Code06 深度最多 1000，安全。

---

## 七、太鼓达人（Code08）

**题意**：洛谷 P10950。`n` 位二进制串共 `2^n` 个，构造**循环**串（末尾可接回开头）包含全部状态，求最小长度和字典序最小的方案。`n=3` 时长度 8，方案 `00010111`。

**思路推导**：和 Code06 是同一套 de Bruijn 思路，只是把 `k` 参数化（`num = 2`），并且因为串是**循环**的，答案长度恰好 `m * k = 2^n`，不用再补 `n-1` 个 0。

```cpp
static void euler(int u, int e) {
    while (cur[u] < k) {
        int ne = cur[u]++;
        euler((u * k + ne) % m, ne);
    }
    path[++cntp] = e;
}
```

输出：先打长度 `m * k`，再打 `n-1` 个 `'0'`，最后倒序打 `path[cntp-1 .. n]`（跳过最后 `n` 个元素，因为它们是被循环"省掉"的）。

**复杂度**：`O(2^n)`，`n ≤ 11` 时 2048 条边。

**易错点**：

- 倒序输出的边界是 `i >= n`，不是 `i >= 1`——循环串最后 `n-1` 位由开头补上，多输就重了。
- 长度是 `m * k` 不是 `m`（点数是 `m`，边数是 `m*k`）。
- 递归深度 `2^n = 2048`，安全；`n` 再大就得改迭代。

---

## 八、垃圾车（Code09）

**题意**：洛谷 P3520。`n` 点 `m` 条无向边，每条边有初始状态 `s` 和最终状态 `t`（0/1），车过边则翻转。每辆车从起点回到起点、路上点不重复（即若干个简单环）。求最少车数并给方案；有奇度点输出 `NIE`。

**思路推导**：

1. 只有 `s != t` 的边需要走，且走一次就够（走两次等于没走），所以只把 `s != t` 的边建图。
2. 全部点度数为偶 ⇒ 图能拆成若干个简单环 ⇒ 有解。
3. 关键技巧是 `popCircle`：跑欧拉回路时，一旦在栈里遇到**已经走过的点** `u`，就把 `path` 从栈顶弹到 `u`，中间这一段就是**一个环**，直接作为一辆车的路线切出去。

```cpp
static void popCircle(int u) {
    cnta++;
    ansArr[++idx] = u;
    ansl[cnta] = idx;
    for (int pop = path[cntp--]; pop != u; pop = path[cntp--]) {
        inpath[pop] = false;
        ansArr[++idx] = pop;
    }
    inpath[u] = false;
    ansArr[++idx] = u;
    ansr[cnta] = idx;
}
```

迭代版 `euler2` 把「递归位置 + 当前边」压进数组栈，避免 `m = 1e6` 时爆栈。

**复杂度**：`O(n + m)`，空间 `O(n + m)`。

**易错点**：

- 只对 `s != t` 的边加度数，否则奇偶判定全错。
- `visEdge` 按**边 id** 标记，无向边有两条有向弧。
- `popCircle` 弹出的段是**倒序**的（栈顶先出），所以答案里环的方向和正向欧拉路相反，题目只要求给出任一方案，不用管方向。
- 输出第一个数是「边数」`ansr - ansl`，不是点数。
- 递归版在 `n=1e5` 时 C++ 也可能爆栈，`...2` 文件里已注明请改调迭代版。

---

## 九、邮递员（Code10）

**题意**：洛谷 P3443。`m` 条有向边（无重边无自环），从 1 号点出发回到 1 号点、每边走一次；给定 `t` 个序列，要求每个序列都是这条路径的**连续子段**。有解输出 `TAK` + 点序列，否则 `NIE`。

**思路推导**：分三步。

1. **串链**（`linkEdge`）：每个序列内部前后相邻的边 `(seq[i], seq[i+1])` 在边表里查出来，令 `etoe[前] = 后`。若同一个前驱要接两个不同的后继，或者沿链走成环，无解。
2. **压缩**（`compress`）：每条链（`isHead` 为真的边开头）压成一条**新边**：起点是链头起点、终点是链尾终点，新图上跑欧拉回路，跑不动就无解。
3. **展开**（`decompress`）：新图的欧拉路径是链的序列，顺着 `etoe` 把每条链展开成原始点序列。

```cpp
static void decompress() {
    ans[++cnta] = 1;
    for (int i = cntp - 1; i >= 1; i--) {
        int e = path[i];
        while (e > 0) {
            ans[++cnta] = b[e];
            e = etoe[e];
        }
    }
}
```

**复杂度**：串链 `O(总序列长度 · log m)`（`std::map`）或期望 `O(1)`（`unordered_map` 版），压缩与欧拉 `O(n + m)`，展开 `O(m)`。

**易错点**：

- `path[cntp]` 是 `-1` 哨兵，展开必须从 `cntp-1` 开始。
- `getLinkEnd` 里的 `vis` 是**判链成环**用的，不能和边表去重混在一起。
- 压缩后必须检查每个点入度 = 出度，否则 `NIE`。
- 最后还要验 `cnta == m + 1`，防止有些边没被串进任何链（图不连通）。
- 原代码里 `linkEdge` 内层又声明了局部 `a`、`b` 遮蔽全局数组——C++ 作用域从声明点才开始，前面的 `a[i]` 用的还是全局数组，抄的时候别把局部声明挪到前面去。

---

## 十、丁香之路（Code11）

**题意**：洛谷 P6628。`n` 个点，点 `i` 到 `j` 的距离 `|i-j|`（完全图），给定 `m` 条被标记的无向边。起点固定 `s`，终点取 `i = 1..n`，各求「走遍所有标记边至少一次」的最短路程。

**思路推导**：这是**中国邮递员问题**的变体，三个部分相加：

1. 标记边必须各走一次，代价 `sum = Σ|u-v|`；
2. 起终点会额外贡献两个奇度点，把图里所有奇点按**坐标升序两两配对**（相邻配对最省），每对补上 `|x-y|`；
3. 补完奇点后图可能还是几个连通块，用 **Kruskal** 在「相邻点之间的边」上把块缝起来，每条缝边要走**两遍**（来 + 回），所以 `cost += w * 2`。

```cpp
for (int i = 1, p = 0; i <= cnt; i++) {
    if ((deg2[nodeArr[i]] & 1) == 1) {
        if (p == 0) {
            p = i;
        } else {
            ans += dist(nodeArr[p], nodeArr[i]);
            while (p < i) join(fa2, nodeArr[p++], nodeArr[i]);
            p = 0;
        }
    }
}
```

对每个终点都重算一遍：`deg2` 从 `deg1` 复制、`fa2` 从 `fa1` 复制，所以 `compute` 之间互不影响。

**复杂度**：单个终点 `O(n log n)`（排序 + Kruskal），全部 `n` 个终点 `O(n² log n)`；`n ≤ 2500` 约 6e7，能过。

**易错点**：

- java 的 `union` 方法在 C++ 是**关键字**，1 号文件改名 `join`，2 号文件用原作者的 `Union`。
- 奇点配对**必须按坐标顺序**，不是按编号最近；`while (p < i)` 顺手把这段并查集连起来，不然 Kruskal 会重复加边。
- 缝边代价乘 2，这条最容易漏。
- 每次 `compute` 都要把 `fa2`、`deg2` 从 `fa1`、`deg1` 重新复制，不能在上一次的结果上改。
- 主循环里「终点 `i` 不是标记点时要临时插进 `nodeSet`、算完再删掉」这个套路不能省，否则 `i` 不会被当作候选点。

---

## 自测记录

编译环境：`w64devkit` 的 `g++`，`-std=c++17 -Wall -O2`，22 个文件**全部 0 warning 0 error**。（注意 gcc 在 Windows 下读 `TMP` 而不是 `TEMP`，不设 `$env:TMP` 会报 `Cannot create temporary file`。）

已跑过的核对（全部都人工验过答案，不是「跑通就算」）：

- **Code01**：`4 4 / 1 2 / 2 3 / 3 1 / 3 4` → `3 1 2 3 4`（起点是出度比入度大 1 的 3 号点）；拆成两个连通块的 `2 2 / 1 2 / 3 4` → `No`。
- **Code02**：`5` 条边 `1-2,2-3,3-4,4-2,2-5` → `1 2 3 4 2 5`（奇点是 1 和 5，从 1 出发）。
- **Code03**：官方样例 `[[5,1],[4,5],[11,9],[9,4]]` → `[11,9] [9,4] [4,5] [5,1]`。
- **Code04**：`aloha arachnid dog gopher rat tiger` → `aloha.arachnid.dog.gopher.rat.tiger`（洛谷原样例）。
- **Code05**：`ab bc cd da` → `abcda`；`ab cd`（不连通、四个奇点）→ `No Solution`。
- **Code06**：`n=1,k=2` → `01`；`n=2,k=2` → `00110`；`n=2,k=1` → `00`。
- **Code07**：`n=1` → `0123456789`（长度 10）；`n=2` → 长度 101，`00102030405060708091121314151617181922324252627282933435363738394454647484955657585966768697787988990`。
- **Code08**：`n=3` → `8 00010111`；`n=1` → `2 01`；`n=2` → `4 0011`。
- **Code09**：三角形 `1-2,2-3,3-1` 全 `s=0,t=1` → `1` / `3 1 3 2 1`（一辆车一个环）；只有一条 `1-2` → `NIE`（两个奇点）。
- **Code10**：`n=2,m=2` 边 `1→2,2→1`，序列 `1 2 1` → `TAK / 1 / 2 / 1`；`n=3,m=2` 边 `1→2,2→3` 无序列（`t=0`）→ `NIE`（入出度不相等）。
- **Code11**：`n=3,m=1` 边 `(1,2)`，`s=1` → `2 1 2`（到 1 要往返共 2，到 2 只需 1，到 3 要 1+1=2，与手算一致）；`n=4,m=2` 边 `(1,2),(3,4)`，`s=2` → `5 6 5 4`（对 `i=1` 手算：`sum=2`，补奇点 `dist(3,4)=1`，再补连通块之间的边 `2-3` 乘 2 得 2，合计 5；四个终点逐个验过）。

---

## 本集小结

- **判定**：有向看 `outDeg - inDeg ∈ {-1, 0, 1}` 且 ±1 各最多一个；无向看奇点个数 0 或 2。判定只保证「可能」，**最后一定要用 `cntp == m + 1` 验连通**。
- **求路**：Hierholzer 的核心是「走不通才入栈、答案逆序」。迭代版就是手动模拟递归位置 + 当前边指针，别指望深递归。
- **字典序最小**：把边按起点、再按终点（或边权）排序后**倒插**链式前向星；无回路时起点必须是唯一的 `+1` 点，有回路时必须是最小的有边点。
- **翻译套路**：de Bruijn（密码串、太鼓）、带权边（词链）、边去重按 id（无向欧拉）、栈上切环（垃圾车）、链压缩（邮递员）、奇点配对 + Kruskal（丁香之路）——都是同一个欧拉框架换皮。
- **C++ 转写注意**：`array<int,2>` 代替 `int[][2]`（要能 sort）、`union` 是关键字、`>>>` 在非负区间退化成 `>>`、大数组进静态区、Windows 下 gcc 读的是 `TMP`。