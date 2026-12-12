# 197【挺难】2-SAT与优化建图的更多题目

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

左程云《算法通关》第 197 集。这一集是 2-SAT 的"收尾专场"：五道题都不再是裸 2-SAT，而是先想办法把条件翻译成"选了 a 就必须选 b"，再解决"边太多"的问题——`前后缀优化建图`、`线段树优化建图`、`Trie 优化建图` 三种压边手段各来一遍，最后一题换成"带撤销并查集 + 整体二分"判可行性。

2-SAT 的标准框架没变：每个变量拆成 `i`（真）和 `i+n`（假），`a -> b` 表示"a 成立则 b 必须成立"，跑 tarjan 求 SCC，同一变量的两个点同 SCC 就无解，否则按 `belong[i] < belong[i+n]` 取一组解（tarjan 的 SCC 编号是逆拓扑序，编号小的在拓扑序后面，取它更安全）。本集真正的难点全在**建图规模**上：条件本身是"一堆点里至多选一个""点能到一段区间"，朴素连边是平方级，必须用辅助点压成线性或 log。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| Duff in Mafia | Codeforces 587D | [Code01_Mafia1.cpp](../cpp/class197/Code01_Mafia1.cpp) / [Code01_Mafia2.cpp](../cpp/class197/Code01_Mafia2.cpp) | 读 n,m 与 m 条边；输出 Yes/No、最小耗时、方案 |
| Flags | AtCoder ARC069 D | [Code02_Flags1.cpp](../cpp/class197/Code02_Flags1.cpp) / [Code02_Flags2.cpp](../cpp/class197/Code02_Flags2.cpp) | 读 n 与 n 对坐标；输出最大化的最小距离 |
| Binary Code | 洛谷 P6965（NEERC2016） | [Code03_BinaryCode1.cpp](../cpp/class197/Code03_BinaryCode1.cpp) / [Code03_BinaryCode2.cpp](../cpp/class197/Code03_BinaryCode2.cpp) | 读 n 与 n 个带 `?` 的串；输出 YES+方案 或 NO |
| 游戏 | 洛谷 P3825（NOI2017） | [Code04_Game1.cpp](../cpp/class197/Code04_Game1.cpp) / [Code04_Game2.cpp](../cpp/class197/Code04_Game2.cpp) | 读 n,d、地面串、m 条限制；输出方案串或 -1 |
| Boolean | 洛谷 P7843 | [Code05_Boolean1.cpp](../cpp/class197/Code05_Boolean1.cpp) / [Code05_Boolean2.cpp](../cpp/class197/Code05_Boolean2.cpp) | 读 n,m,q 与 m 条等价限制、q 个区间；每行一个答案 |

> 命名说明：原目录里 `Code0X_Xxx1.java` 是 Java 版（带 FastReader），`Code0X_Xxx2.java` 是**整段注释掉的官方 C++ 版**，两边逻辑一一对应，所以每道题都产出了两个 cpp。`*1` 保留"递归 tarjan1 + 迭代 tarjan2"两份实现（main 里按注释切换），`*2` 只留递归版，方便对比；文件名沿用原 Java 名，只把后缀换成 `.cpp`。

## 一、Duff in Mafia（CF587D）

**题意**：n 个点 m 条无向边，每条边有颜色 c 和摧毁耗时 t。选一个边集当"摧毁边"，它必须是匹配（任意两条没有公共端点）；剩下的边要构成 proper coloring（同色的边不能有公共端点）。摧毁并行进行，总耗时是被摧毁边里最大的 t。求最小耗时，并输出任意一组方案；无解输出 No。

**核心思想**：把"第 i 条边被摧毁"当成布尔变量 x[i]。二分 limit，把"t[i] > limit 的边不许摧毁"写成 `x[i] -> !x[i]`。剩下两类"至多选一个"的约束：

- 同一个点上所有边：匹配约束 ⇒ 摧毁边至多一条 ⇒ `在 {x[e]} 里至多选一个`；
- 同一个点上同色的所有边：这些边不能同时"幸存" ⇒ 其中至多一条**不被摧毁** ⇒ 对 `{!x[e]}` 做同样的"至多选一个"。

"一组点里至多选一个"如果暴力两两连边是 O(siz²)。用**前后缀优化建图**：新建两条链，`x[i] -> 后缀辅助点 j` 表示"选了 x[i] 后，j 之后的所有点都必须取反"，于是每组的边数从平方降到线性，总边数 O(m)。

```cpp
// 一组点里「至多选一个」：x -> 其它所有点取反，用前后缀链把 O(siz^2) 条边压成 O(siz) 条
static void groupLink() {
    if (gsiz > 1) {
        cntt++;
        addEdge(cntt, other(group[1]));
        for (int i = 2; i <= gsiz; i++) {
            cntt++;
            addEdge(cntt, other(group[i]));
            addEdge(group[i], cntt - 1);
            addEdge(cntt, cntt - 1);
        }
        cntt++;
        addEdge(cntt, other(group[gsiz]));
        for (int i = gsiz - 1; i >= 1; i--) {
            cntt++;
            addEdge(cntt, other(group[i]));
            addEdge(group[i], cntt - 1);
            addEdge(cntt, cntt - 1);
        }
    }
}
```

建图时用排序后的 `(点, 颜色, 边号)` 数组滑窗分组：

```cpp
// 同一个点上同色的所有边：幸存边两两不相邻 => 同色里最多留一条幸存 => 最多一条不被摧毁
for (int l = 1, r = 1; l <= k; l = ++r) {
    int curx = arr[l].nid;
    int curc = arr[l].color;
    while (r + 1 <= k && curx == arr[r + 1].nid && curc == arr[r + 1].color) {
        r++;
    }
    gsiz = 0;
    for (int i = l; i <= r; i++) {
        group[++gsiz] = other(arr[i].eid);   // 注意是取反后的点
    }
    groupLink();
}
```

**复杂度**：建图 O(m)，tarjan O(m)，外层二分 log(1e9) ≈ 30，总计 O(m log maxT)，m ≤ 5×10⁴。

**易错点**：
- 第二类约束差点写错：不是"同色边至多选一条摧毁"，而是"同色边至多一条**幸存**"，所以 group 里放的是 `other(eid)`。
- tarjan 得到的 SCC 编号是逆拓扑序，取解用 `belong[i] < belong[i+m]`（编号小 = 拓扑序靠后 = 可以选真）。
- 作者二分的区间是 `l = 1, r = maxt`，**不从 0 开始**：如果原图本来就是 proper coloring，"一条都不炸"的耗时 0 不在搜索范围内，个别数据下会输出偏大。这是原代码的取舍，转写时照抄没改（对拍时把这类退化用例单独跳过了）。
- 边只有 5×10⁴ 条但点对是 2m 个，`arr` 要开 2m；`head/nxt/to` 按优化后的总边数开到 5×10⁵ 级别。

## 二、Flags（ARC069 D）

**题意**：n 面旗，第 i 面要立在 a[i] 或 b[i] 中的一个位置（1..1e9 的数轴上）。求所有合法摆法里"最近两面旗距离"的最大值。

**核心思想**：最大值二分。判定 `距离 >= d` 是否可行：变量 x[i] 表示"第 i 面旗放在 a[i]"，`!x[i]` 表示放 b[i]。把所有 2n 个候选位置排序，若某个候选位置 p（属于决定 xid）被选中，则所有与它距离 < d 的位置都不能被选，也就是一段**连续区间**里的决定全部为假：`xid -> (区间内每个决定取反)`。

点向区间连边是线段树优化建图的标准场景：

- `build(l, r)` 建树，内部节点 `i -> ls[i]、i -> rs[i]`。**叶子节点的编号不是新建的，而是 `other(arr[l].xid)`**——它代表"这个位置对应的决定为假"。
- `xToRange(xid, jobl, jobr, ...)` 把 xid 连到覆盖 [jobl, jobr] 的 O(log n) 个树节点。
- 每个决定 x 找"距离 < d"的左右边界：`l = kth(pos - d + 1)`，`r = kth(pos + d) - 1`，再把 `[l, i-1]` 和 `[i+1, r]` 两段连边（要排除它自己）。

```cpp
static int build(int l, int r) {
    int rt;
    if (l == r) {
        // 叶子是「某个位置被选中」这个决定的反面
        rt = other(arr[l].xid);
    } else {
        rt = ++cntt;
        int mid = (l + r) >> 1;
        ls[rt] = build(l, mid);
        rs[rt] = build(mid + 1, r);
        addEdge(rt, ls[rt]);
        addEdge(rt, rs[rt]);
    }
    return rt;
}
```

```cpp
static void buildGraph(int d) {
    cntt = k;
    root = build(1, k);
    for (int i = 1; i <= k; i++) {
        int pos = arr[i].pos;
        // 距离 < d 的左边界：pos - d + 1，右边界：pos + d - 1
        int l = kth(pos - d + 1);
        int r = kth(pos + d) - 1;
        int x = arr[i].xid;
        xToRange(x, l, i - 1, 1, k, root);
        xToRange(x, i + 1, r, 1, k, root);
    }
}
```

**复杂度**：判定一次点数 O(n)、边数 O(n log n)，二分 O(log 1e9)，总计 O(n log n log V)，n ≤ 10⁴。

**易错点**：
- 叶子返回 `other(xid)` 而不是 `xid`：我们要连的是"区间内这些位置**不能出现**"，即决定取假。
- `kth(num)` 是 `{pos >= num}` 的升序位置，右边界要用 `kth(pos + d) - 1`，不能写成 `kth(pos + d - 1)`。
- 左右两段都要排除自己（`i-1` 和 `i+1`），否则同一面旗的两个决定被自己连死。
- 树节点是**新建编号**，`cntt` 从 `k` 开始，`MAXT` 要按 2n + 4 * 2n 预留；tarjan 只从 `1..2n` 出发就够了，辅助点没有别的入边、只能被决定点走到，走不到的辅助点本来也构不成回路。
- 递归 tarjan 会走很深：n = 10⁴ 时实测最深 **29227 层**（决定点 → 线段树 → 叶子 = 另一个决定点，一路串下去）。Linux 评测机 8MB 栈够；Windows 默认栈 1MB 会崩在 `0xC00000FD`，本地压测要加 `-Wl,--stack,268435456`。两个版本代码一样，Flags2 的栈帧略大，所以只有它先炸——不是逻辑错。

## 三、Binary Code（P6965）

**题意**：n 个只含 0/1/? 的串，每个 `?` 填 0 或 1。要求填完后任意两个串互不为前缀（前缀无关）。输出方案或 NO。

**核心思想**：变量 x[i] 表示"第 i 个串的第一个 `?` 填 1"（没有 `?` 的串强制选一个方向）。把每个变量对应的两个决定串都插进 Trie。前缀无关要求：某个串被选中，则它在 Trie 上的**所有祖先节点上的其它串都必须被替换**，且它自己所在的这个节点不能再选别的串。

Trie 优化建图的三板斧：

- `up[u]`：从 u 往根的方向"祖先上的串都要取反"，`up[child] -> up[fa]`；
- `down[u]`：从根往 u 的方向，`down[fa] -> down[child]`；
- 每个 Trie 节点上挂一个决定串集合，用 groupLink 保证"至多选一个"。

`insert(x)` 里的四条边是本题最浓缩的地方；`addString` 处理无 `?` 的强制边（首字符是 `'0'` 则 `i+n -> i`，即只能取"填 1"那份）。

```cpp
static void insert(int x) {
    string str = arr[x];
    int cur = 1;
    for (int si = 0; si < (int)str.length(); si++) {
        int path = str[si] == '0' ? 0 : 1;
        if (tree[cur][path] == 0) {
            tree[cur][path] = ++cntp;
            fa[cntp] = cur;
            up[cntp] = ++cntt;
            down[cntp] = ++cntt;
            addEdge(up[cntp], up[cur]);     // 祖先链：向根方向
            addEdge(down[cur], down[cntp]); // 前缀链：向叶子方向
        }
        cur = tree[cur][path];
    }
    // 若 x 成立：祖先链上的串都必须被替换掉（取反），自己这一支也不能再留别的串
    addEdge(x, up[fa[cur]]);
    addEdge(up[cur], other(x));
    addEdge(x, down[cur]);
    addEdge(down[fa[cur]], other(x));
    addGroup(cur, x);
}
```

```cpp
static void addString(int i, string s) {
    int mark = -1;
    for (int si = 0; si < (int)s.length(); si++) {
        if (s[si] == '?') { mark = si; break; }
    }
    if (mark == -1) {
        // 已经确定：若首字符是 '0'，说明 i 必真，边 i+n -> i（选 1 就矛盾）
        if (s[0] == '0') addEdge(i + n, i);
        else             addEdge(i, i + n);
        mark = 0;
    }
    s[mark] = '0';
    arr[i] = s;
    s[mark] = '1';
    arr[i + n] = s;
}
```

**复杂度**：设总字符数 L，Trie 点数 O(L)，辅助点数 O(L)，总边数 O(L)，tarjan O(L)，整体 O(L α)，L ≤ 5×10⁵（点上限开 5×10⁶）。

**易错点**：
- 无 `?` 的串把 `mark` 强制设 0，生成的两份决定串只在**首字符**上不同：必须靠一条强制边保证取到真正那一份（首字符 '0' 取 i，'1' 取 i+n）。
- 四条边缺一条都会漏解：`x -> up[fa]` 管祖先，`up[cur] -> !x` 管"自己这条路径上重复的串"，`x -> down[cur]` 与 `down[fa] -> !x` 管后代。
- 结点数到 5×10⁶，递归 tarjan 会爆栈，所以 main 用**迭代版 tarjan2**（自己压栈模拟），`*1` 里两份实现都留着，注释一行即可切换。
- `arr` 只存 2n 个字符串（每个变量两份），不要按 Trie 结点数开。

## 四、游戏（P3825）

**题意**：n 个点要办比赛，每块地能用的车型由地面类型决定：a 不能用 A、b 不能用 B、c 不能用 C、x 三辆都行（x 地不超过 8 块）。给 m 条限制 `pos1 car1 pos2 car2`，含义是"若 pos1 用 car1，则 pos2 必须用 car2"。求一组可行指派，或 -1。

**核心思想**：x 地只有 8 块，枚举每块 x 当 'a' 还是 'b'（当 'a' 就等价于"禁 A"，当 'b' 等价于"禁 B"，两者合起来覆盖三辆车，所以 2^d 种枚举就够，不必枚举 'c'）。每种枚举下建 2-SAT：

- 变量 `p` = "p 用这种地面的第一辆车（first[ground]）"，`p+n` = 第二辆（second）。
- 限制 `pos1 car1 -> pos2 car2`：`ban[g1] == car1` 时前提永假，直接跳过；`ban[g2] == car2` 时结论永假，加 `id1 -> !id1`；否则加蕴含和它的逆否 `!id2 -> !id1`。

```cpp
for (int i = 1; i <= m; i++) {
    int p1 = pos1[i];
    char g1 = groundType[p1];
    char c1 = car1[i];
    // 前提本身就不可能成立，这条限制自动满足
    if (ban[(int)g1] == c1) continue;
    int id1 = c1 == first[(int)g1] ? p1 : p1 + n;
    int p2 = pos2[i];
    char g2 = groundType[p2];
    char c2 = car2[i];
    if (ban[(int)g2] == c2) {
        // 结论不可能成立 => 前提也不能成立
        addEdge(id1, other(id1));
    } else {
        int id2 = c2 == first[(int)g2] ? p2 : p2 + n;
        addEdge(id1, id2);
        addEdge(other(id2), other(id1));   // 逆否边不能省
    }
}
```

**复杂度**：2^d 次建图 + tarjan，每次 O(n + m)，总计 O(2^d (n+m))，d ≤ 8。

**易错点**：
- 只加 `id1 -> id2` 不加逆否边，2-SAT 会漏判——蕴含在 2-SAT 里是双向的对称边。
- 枚举 `stax` 时用地 `posx[idx]` 的映射每次重设 `groundType`，最后输出方案要用**当前这轮**的 `groundType`（代码里就是直接 return，不要再被后续 clear 弄乱）。
- `ban/first/second` 用 `char` 当下标会触发 `-Wchar-subscripts`，转写时统一写 `ban[(int)g1]`，12 处警告全清掉。
- 孤立点直接单独分配 SCC 是 Java 版的常数优化，C++ 里可有可无，保留但注明。

## 五、Boolean（P7843）

**题意**：n 个布尔变量，m 条限制，每条形如 `(u = x) <=> (v = y)` 的等价关系（两边同真同假）。一个区间 [l, r] 合法指存在一组变量赋值同时满足这 r-l+1 条限制。q 次询问，每次给 [l, r]，求把区间切成最少几段使每段都合法；若某单条限制自己就自相矛盾则输出 -1。

**核心思想**：两条完全相反的结论——"整体二分 + 带撤销并查集"求每个位置 i 的 `first[i]`（以 i 开头往右最多能延伸到哪），再"倍增"跳段。

- 并查集维护 `u 与 v 同真同假`：加一条限制就是 `Union(u, v)` 和 `Union(!u, !v)`；新限制和已有集合冲突当且仅当 `find(u) == find(!u)`。
- 整体二分：`compute(ql, qr, vl, vr)` 表示 `first[ql..qr]` 落在 `[vl, vr]` 里。先一口气把 `[qr+1, mid]` 加进去，不爆就直接收窄右半；爆了就从右往左加，找到分界点 `split`，再递归左半。每次递归用 `rollback` 数组撤销，复杂度 O((m log m) α)。
- `st[i][p]`：从 i 走 2^p 段能到的最远位置，`st[i][p] = st[st[i][p-1]][p-1]`，`st[m+1][*] = m+1`。
- 询问时先查 `error` 前缀和（单条自相矛盾），再从大到小按二进制跳。

```cpp
static void undo(int oldsiz) {
    while (opsize > oldsiz) {
        int fx = rollback[opsize][0];
        int fy = rollback[opsize--][1];
        fa[fy] = fy;
        siz[fx] -= siz[fy];
    }
}
```

```cpp
int mid = (vl + vr) >> 1;
int backup1 = opsize;
bool bad = false;
for (int i = max(qr + 1, vl); i <= mid; i++) {   // 先把 [qr+1, mid] 全加上
    Union(u[i], v[i]);
    Union(other(u[i]), other(v[i]));
    if (conflict(u[i])) { bad = true; break; }
}
if (bad) {
    undo(backup1);
    compute(ql, qr, vl, mid);
} else {
    int backup2 = opsize;
    int split = min(qr, mid);
    for (; split >= ql; split--) {              // 从右往左找第一个矛盾点
        Union(u[split], v[split]);
        Union(other(u[split]), other(v[split]));
        if (conflict(u[split])) break;
    }
    ...
}
```

**复杂度**：整体二分 O((m log m) α(n))，建倍增表 O(m log m)，每次询问 O(log m)，m ≤ 6×10⁵，q ≤ 10⁶。

**易错点**：
- Java 的方法名 `union` 在 C++ 是关键字，只能改名 `Union`（原作者 C++ 版也是这么改的），调用点全跟着改。
- `other(x)` = `x <= n ? x + n : x - n`，加限制时**两条**都要并（`u,v` 和 `!u,!v`），只并一条等于只加单向蕴含。
- 整体二分里撤销必须精确到每一次 `Union` 的栈位置，`backup1/backup2` 位置算错就会把上一层的数据撤掉。
- 倍增表初值 `st[m+1][p] = m+1`，`first[i]` 的哨兵是 `m+1`（表示"整段都不矛盾"），所以 `MAXP` 取 20（2^20 > 6×10⁵）。
- 题目输入里 `u v x y` 的顺序是 `(变量, 取值, 变量, 取值)`，`x==0` 表示"取假"，代码把点编号转成 `u + n` 表示"u 取真"。转写时这个映射最容易写反。

## C++ 移植要点

- 所有文件都是"原类名 = 结构体名"，静态成员 + 静态方法，`#ifndef NO_MAIN` 包住 main，方便拼在一个编译单元里。
- Java 的 `int[][] arr`（存 `[边号, 点号, 颜色]` 这类三元组）不能照搬成 `int[][3]` 的裸数组：`std::sort` 对 C 数组元素做 `swap` 是不安全的，统一改成 `struct Node` + `NodeCmp` 比较函数，字段名沿用作者 C++ 版（`eid/nid/color`、`pos/xid`）。
- 大数组全部放 `inline static`（不占栈），只有 `first[][]` 这种小表放成员也行；本集 N 最大 6×10⁵，别在栈上开。
- 迭代 tarjan（`tarjan2`）用 `stau/stas/stae` 三元组显式栈模拟，递归版保留但不用；`*1` 的 main 里用注释标明哪个是当前启用版本。
- 本集无 `>>>`，无需 `unsigned` 处理；`(l + r) >> 1` 在 a[i] ≤ 1e9 时不会溢出，照抄即可。
- 无 `LinkedList/HashSet/StringBuilder` 之类的容器用法，主要是数组 + 手写邻接表，移植时不用换容器。

## 正确性验证

- 编译：`w64devkit` 的 g++，`-std=c++17 -Wall -O2`，10 个文件逐个单独编译 **全部 0 warning 0 error**。
- CF587D 官方样例（出自课程配套数据，本轮**未**重新跑）：样例 1 输出 `Yes / 3 2 / 4 5`，样例 2 输出 `No`。
- 随机对拍（`*1`、`*2` 两种写法各自都跑一遍，加起来 10 个可执行文件，程序输出还做合法性校验）：
  - Mafia：每个版本 60 组随机小图，与暴力枚举摧毁边集（n ≤ 6, m ≤ 6）比最小耗时，方案逐条验"匹配 + 同色不共点 + 耗时 = max t + 最优性"；
  - Flags：每个版本 60 组随机（n ≤ 8），与 2^n 暴力比答案；
  - Binary Code：每个版本 50 组随机（n ≤ 5, 串长 ≤ 3），与暴力枚举 `?` 比 YES/NO，YES 时验前缀无关；
  - 游戏：每个版本 40 组随机（n ≤ 5, d ≤ 2, m ≤ 6），与 3^n 暴力比存在性，有解时验地面约束与每条限制；
  - Boolean：每个版本 50 组随机（n ≤ 5, m ≤ 8），与"枚举赋值 + 贪心分段"暴力比每个询问的最少段数；
  - 结论：`ALL PASS`，0 失败。
- 满数据冒烟（验不崩、不越界、两种写法答案一致）：
  - Flags n = 10⁴：两版都输出 `24706`。注意 Flags2 在 Windows 默认 1MB 栈下会 `0xC00000FD`，加 `-Wl,--stack,268435456` 后正常（见上面易错点）；
  - Boolean n = 10⁵, m = 6×10⁵, q = 10⁶：1.6s 出 10⁶ 行，两版逐行完全相同；
  - Mafia m = 5×10⁴：0.3s 左右，两版答案与方案完全一致；
  - 游戏 n = 5×10⁴, d = 8, m = 10⁵：2.3s / 2.5s，两版都是 `-1`（随机数据大概率无解，属预期）。
- 手写小样例：n=1 的 Flags 退化、`0?` 与 `1`、单串 `?`、`a` 地面的 2-循环矛盾、`x` 地面强制 -1、自相矛盾限制 → -1、2-循环矛盾只能切两段 → 2，全部与手算一致。

## 本集小结

2-SAT 的题面千变万化，套路只有三步：**找布尔变量、把条件翻成蕴含、把边数压下去**。压边三件套要背下来——"组内至多选一个"用前后缀链，"点能到一段区间"用线段树，"前缀关系/共同前缀"用 Trie 加 up/down 双链。什么时候该用哪种，看条件里出现的是"集合"、"区间"还是"字符串前缀"。最后一题反过来提醒一件事：判可解不一定要建图，带撤销的并查集 + 整体二分能在"离线区间询问"里替代 2-SAT，而且常数小得多。