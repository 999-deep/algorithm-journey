# 188【必备】欧拉路径与欧拉回路

> 视频：[算法讲解188（B站 · 左程云）](https://www.bilibili.com/video/BV1zFryBxEVJ)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：先回答「什么样的图里有欧拉路」——度数条件加连通性；再用同一套 Hierholzer 把路**构造**出来；最后解决它唯一麻烦的地方：怎么让求出的路字典序最小。后面八道题都是把陌生问题翻译成欧拉路：de Bruijn 序列（密码、太鼓）、拆成若干个简单环（垃圾车）、把必须连着走的链压缩成边（邮递员）、补奇点并缝合连通块（丁香之路）。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解056 - 并查集」「讲解059 ~ 讲解065 - 必备阶段的图内容」。对应到笔记：[056 并查集-上](../notes/class056.html)、[059 建图、链式前向星、拓扑排序](../notes/class059.html)。本集所有代码都用链式前向星存边，`cur[u]` 那种「边走边删」的写法完全依赖它。

## 题目目录

- [有向图的欧拉路径（洛谷 P7771）](#p1)
- [无向图的欧拉路径（洛谷 P2731）](#p2)
- [合法排列数对（LeetCode 2097）](#p3)
- [词链（洛谷 P1127）](#p4)
- [无序字母对（洛谷 P1341）](#p5)
- [破解保险箱（LeetCode 753）](#p6)
- [所有可能的密码串（POJ 1780）](#p7)
- [太鼓达人（洛谷 P10950）](#p8)
- [垃圾车（洛谷 P3520）](#p9)
- [邮递员（洛谷 P3443）](#p10)
- [丁香之路（洛谷 P6628）](#p11)

**文件**：每题两个文件——`...1` 是逐行转写版（`main` 调迭代版），`...2` 是原 java 里注释掉的那份参考实现（全局数组 + 自由函数，`main` 调递归版）。两版逻辑等价，本集全部样例都实测输出一致。

| 题 | 文件 |
| --- | --- |
| P7771 | [Code01_DirectedEuler1.cpp](../cpp/class188/Code01_DirectedEuler1.cpp) · [Code01_DirectedEuler2.cpp](../cpp/class188/Code01_DirectedEuler2.cpp) |
| P2731 | [Code02_UndirectedEuler1.cpp](../cpp/class188/Code02_UndirectedEuler1.cpp) · [Code02_UndirectedEuler2.cpp](../cpp/class188/Code02_UndirectedEuler2.cpp) |
| LC 2097 | [Code03_Arrangement1.cpp](../cpp/class188/Code03_Arrangement1.cpp) · [Code03_Arrangement2.cpp](../cpp/class188/Code03_Arrangement2.cpp) |
| P1127 | [Code04_WordChain1.cpp](../cpp/class188/Code04_WordChain1.cpp) · [Code04_WordChain2.cpp](../cpp/class188/Code04_WordChain2.cpp) |
| P1341 | [Code05_LetterPairs1.cpp](../cpp/class188/Code05_LetterPairs1.cpp) · [Code05_LetterPairs2.cpp](../cpp/class188/Code05_LetterPairs2.cpp) |
| LC 753 | [Code06_CrackingTheSafe1.cpp](../cpp/class188/Code06_CrackingTheSafe1.cpp) · [Code06_CrackingTheSafe2.cpp](../cpp/class188/Code06_CrackingTheSafe2.cpp) |
| POJ 1780 | [Code07_Password1.cpp](../cpp/class188/Code07_Password1.cpp) · [Code07_Password2.cpp](../cpp/class188/Code07_Password2.cpp) |
| P10950 | [Code08_Taiko1.cpp](../cpp/class188/Code08_Taiko1.cpp) · [Code08_Taiko2.cpp](../cpp/class188/Code08_Taiko2.cpp) |
| P3520 | [Code09_GarbageTruck1.cpp](../cpp/class188/Code09_GarbageTruck1.cpp) · [Code09_GarbageTruck2.cpp](../cpp/class188/Code09_GarbageTruck2.cpp) |
| P3443 | [Code10_Postman1.cpp](../cpp/class188/Code10_Postman1.cpp) · [Code10_Postman2.cpp](../cpp/class188/Code10_Postman2.cpp) |
| P6628 | [Code11_DingXiangRoad1.cpp](../cpp/class188/Code11_DingXiangRoad1.cpp) · [Code11_DingXiangRoad2.cpp](../cpp/class188/Code11_DingXiangRoad2.cpp) |

---

## 一、Code01：有向图的欧拉路径（洛谷 P7771）

**关键观察**：有向图存在欧拉路，只取决于两件事。一是度数：所有点 `outDeg - inDeg` 只能取 `0 / +1 / -1`，且 `+1` 的点（起点）最多一个、`-1` 的点（终点）最多一个。二是连通性：所有**有边**的点必须同属一个弱连通块——这一条不用先 BFS，走完一看经过的边数是不是 `m` 就够了。

**关键一步**：要求字典序最小，就把「每次先走编号小的出边」翻译成数据结构上的保证。先把边按 `(起点, 终点)` 排序，再**倒着**头插链式前向星：

```cpp
sort(edgeArr + 1, edgeArr + m + 1, EdgeCmp());
for (int l = 1, r = 1; l <= m; l = ++r) {
    while (r + 1 <= m && edgeArr[l][0] == edgeArr[r + 1][0]) r++;
    for (int i = r; i >= l; i--) {          // 倒序插入
        outDeg[edgeArr[i][0]]++; inDeg[edgeArr[i][1]]++;
        addEdge(edgeArr[i][0], edgeArr[i][1]);
    }
}
```

头插天然把顺序反过来，于是倒插之后 `head[u]` 顺着 `nxt` 走就是升序，`cur[u]` 每取一条就往后挪一格，正好是「按字典序消耗出边」。

**状态与不变量**：`cur[u]` 是 `u` 还没用过的出边链头，只会单调后移；`path[]` 是**逆序**收集的顶点，走不动才入栈。于是「先入栈的是路的末端」，最后倒着输出才成正序。

```cpp
static void euler2(int node) {
    top = 0; sta[++top] = node;
    while (top > 0) {
        int u = sta[top--];
        int e = cur[u];
        if (e != 0) {
            cur[u] = nxt[e];
            sta[++top] = u;      // 自己还得回来接着找出边
            sta[++top] = to[e];
        } else {
            path[++cntp] = u;    // 没边了，进答案
        }
    }
}
```

**边界与易错**：

- 起点判定 `directedStart()` 有三层：出现 `|diff|>1` 直接无解；`+1` 点和 `-1` 点一个有一个没有（`(start == -1) ^ (end == -1)`）也无解，因为那是「半条路」；否则有 `+1` 点就从它出发，全 `0` 就从**编号最小且有出边**的点出发。
- 走完必须查 `cntp == m + 1`，少了说明图不弱连通，输出 `No`。
- `path` 逆序，输出从 `cntp` 到 `1`。
- 递归版 `euler1` 在 1e5 深的链上会吃满栈；本次用 `-Wl,--stack,268435456` 实测能过，但正式提交一律用迭代版。
- 排序用 `std::array<int,2>`，不能用 `int[][2]`——后者不可赋值，`std::sort` 的 swap 编译不过。

**自测**：

- `4 4 / 1 2 / 2 3 / 3 4 / 4 1` → 期望 `1 2 3 4 1`（纯回路时从最小点起）。
- `4 4 / 1 2 / 2 3 / 3 1 / 3 4` → 期望 `3 1 2 3 4`（起点是那个 `+1` 点 3）。
- `3 2 / 1 2 / 1 3` → 期望 `No`（两个 `+1` 点，无终点）。
- 1e5 点单链（`n=100000, m=99999`）→ 迭代与递归两版都 exit 0、输出 588897 字节、以 `1 2 3 4 5 …` 开头。本次全部已运行。

**复杂度**：排序 `O(m log m)`，Hierholzer `O(n + m)`，空间 `O(n + m)`。

---

## 二、Code02：无向图的欧拉路径（洛谷 P2731）

**关键观察**：无向图的条件换成「奇度点个数是 0 或 2」。`0` 个就是回路，可以从任意非孤立点出发；`2` 个就必须从其中一个奇点出发、另一个结束，且两者中取编号更小的那个当起点，才能让答案字典序最小。

**关键一步**：无向边拆成两条有向边，但必须共用同一个**边编号**，靠 `vis[edgeId]` 保证一条边只走一次——否则重边会被当成两条不同的边走两遍。迭代版在「这条边已经用过」时不能直接丢，要把 `u` 重新压回去继续看下一条：

```cpp
static void euler2(int node) {
    top = 0; sta[++top] = node;
    while (top > 0) {
        int u = sta[top--];
        int e = cur[u];
        if (e != 0) {
            cur[u] = nxt[e];
            if (!vis[eid[e]]) {          // 真没走过：占住这条边，往下走
                vis[eid[e]] = true;
                sta[++top] = u;
                sta[++top] = to[e];
            } else {                     // 反方向已经走过：只挪游标，u 压回去
                sta[++top] = u;
            }
        } else {
            path[++cntp] = u;
        }
    }
}
```

**边界与易错**：

- 奇点个数为 1 或大于 2 → `No`。
- `splitEdge` 时正反两条边都记 `deg[u]++`，自环会让度数 +2，`undirectedStart` 的奇数计数才不会错。
- 起点的两种取法（奇数起点 / 最小非孤立点）必须分开写，别用同一个分支。
- 输出是逐点一行，不是空格分隔。

**自测**：

- `4 / 1 2 / 2 3 / 3 1 / 1 4` → 期望 `1 / 2 / 3 / 1 / 4`（每点一行，本次已运行）。
- `3 / 1 2 / 3 4 / 5 6` → 期望 `No`（奇点数 6 个）。

**复杂度**：排序 `O(m log m)`（`m ≤ 1024`），Hierholzer `O(n + m)`。

---

## 三、Code03：合法排列数对（LeetCode 2097）

**关键观察**：`pairs[i] = [start_i, end_i]` 要求首尾相接 → 把每个数当点，每个数对当**有向边**，题目就是「求一条经过所有边的有向欧拉路」。数值到 `10^9`，不能拿值当下标，先离散化。

**关键一步**：离散化后直接复用 Code01 的三段：排序建图 → 判起点 → Hierholzer。区别只在输出：答案要的是**边序列**，而 Hierholzer 的栈里存的是点，所以相邻两项逆序配对：

```cpp
static void euler(int u) {          // 栈里是点
    for (int e = cur[u]; e > 0; e = cur[u]) { cur[u] = nxt[e]; euler(to[e]); }
    path[++cntp] = u;
}
for (int i = cntp; i > 1; i--)
    ans.push_back({sortv[path[i]], sortv[path[i - 1]]});
```

**边界与易错**：

- 有重值时，同一个数会出现多次；离散化用 `lower_bound` 映射到同一 rank，不能靠下标猜。
- `path` 长度要是 `n + 1`（点序列），边序列正好 `n` 条。
- 题目保证有解，但模板里 `directedStart()` 的判定不要删。

**自测**：官方样例 `[[5,1],[4,5],[11,9],[9,4]]` → 期望 `[11,9] [9,4] [4,5] [5,1]`（本次已运行，和官方答案一致）。

**复杂度**：离散化加排序 `O((n + m) log n)`，Hierholzer `O(n + m)`。

---

## 四、Code04：词链（洛谷 P1127）

**关键观察**：单词是边、首字母是起点、末字母是终点，**边权就是单词本身**。26 个字母当点，判存在性还看度数。要让词链字典序最小，就等价于让边的访问顺序按 `(首字母, 单词)` 升序。

**关键一步**：边在链式前向星里按 `(u, 单词字符串)` 排序后倒插，保证「同一起点下单词升序」；递归出口时才把单词压栈，所以 `path` 是逆的；`euler(start, "")` 把空串也压了一次，`cntp` 最后是 `m + 1`：

```cpp
static void euler(int u, const string& w) {
    for (int e = cur[u]; e > 0; e = cur[u]) {
        cur[u] = nxt[e];
        euler(to[e], weight[e]);
    }
    path[++cntp] = w;          // 回溯时才入栈 → 逆序
}
// 输出：path[cntp-1] 是第一个词，然后倒着到 path[1]
```

**边界与易错**：

- 空串那条是哨兵，输出要跳过它：从 `cntp - 1` 开始往下。
- `cntp != m + 1` 就是图不连通，输出 `***`。
- 起点：奇点 0 个取最小有出边字母；2 个取较小的奇点。取错只是答案不是最小，不会判错，但会被特殊数据卡。
- 比较字符串的排序开销要算进去，`m ≤ 1000` 无所谓。

**自测**：

- `3 / abc cde efg` → 期望 `abc.cde.efg`。
- `2 / ab cd` → 期望 `***`（`a` 出度 1，`b` 入 1 无出，四个点度数都不平衡，直接无解）。本次均已运行。

**复杂度**：排序 `O(m log m · L)`（`L` 词长），Hierholzer `O(m)`。

---

## 五、Code05：无序字母对（洛谷 P1341）

**关键观察**：和词链同构，但字母对没有顺序，是无向边；点在 `A–Z` 与 `a–z` 共 52 个，邻接矩阵存重边正好，`graph[u][v]` 直接是「还剩几条这样的边」。

**关键一步**：这里的 `cur[u]` 不是边链游标，而是**下一个要检查的邻居编号**，因为矩阵只能按列扫：

```cpp
static void euler(int u) {
    for (int v = cur[u]; v <= n; v = cur[u]) {
        cur[u]++;                 // 邻居编号单调推进
        if (graph[u][v] > 0) {    // 还有这条边
            graph[u][v]--; graph[v][u]--;
            euler(v);
        }
    }
    path[++cntp] = u;
}
```

`cur[u]++` 放在判断之前，所以「这条边用完」和「这条边本来就没有」统一处理，不会卡死。

**边界与易错**：

- `n = 52` 的编号顺序是 `A..Z = 1..26`、`a..z = 27..52`；小写 ASCII 值更大，取最小起点时自然让 `A` 优先，与题目要求的字典序一致。
- 输出长度必须是 `m + 1`（字母数）。
- 无解两种：奇点不是 0/2 个；不连通。

**自测**：

- `4 / ab bc cd da` → 期望 `abcda`（5 个字母，本次已运行）。
- `2 / ab cd` → 期望 `No Solution`。

**复杂度**：`O(V^2 + m)`，`V = 52`，等价线性。

---

## 六、Code06：破解保险箱（LeetCode 753）

**关键观察**：密码是长度 `n` 的 `k` 进制串，要一个长度最短的串让所有密码都出现。把「长度 `n-1` 的串」当点（共 `k^{n-1}` 个），从点 `u` 添一位数字 `d` 得到的 `n` 串就对应一条边 `u → (u*k+d) mod k^{n-1}`。每个点出度、入度都是 `k`，所以**欧拉回路一定存在**，答案长度是 `k^n + n - 1`。

**关键一步**：边权就是那位数字，栈里存数字；先在答案前补 `n-1` 个 `0`（起点串），再把逆序的边标签倒着拼上：

```cpp
static void euler1(int u, int e) {
    while (cur[u] < k) {
        int ne = cur[u]++;
        euler1((u * k + ne) % m, ne);
    }
    path[++cntp] = e;
}
// 输出：n-1 个 '0'，然后 path[cntp-1] .. path[1]
```

`u*k+ne` 之后取模，是因为只保留末 `n-1` 位——这一步就是「窗口右移」。

**边界与易错**：

- `n = 1` 时点是空串，退化成所有 `k` 个一位数，答案是 `k` 位串 `012…`；`main` 里 `n=1,k=2` 单独跑就是查这个。
- 递归深度是 `k^n` 级别，`k^n ≤ 4096`（LeetCode）无所谓；POJ 1780 就必须改迭代（下一题）。
- 输出必须**恰好**长度 `k^n + n - 1`，多一位少一位都算错。

**自测**：`n=1,k=2` → `01`；`n=2,k=2` → `00110`；`n=2,k=1` → `00`。三组均本次已运行。

**复杂度**：时间空间都是 `O(k^n)`。

---

## 七、Code07：所有可能的密码串（POJ 1780）

**关键观察**：和 753 完全同一个 de Bruijn 图，只是规模拉到 `n ≤ 6`，点数 `10^5`、边数 `10^6`——递归版必然爆栈，必须显式栈。

**关键一步**：栈元素是 `(当前点, 走的数字)` 两个值，取代系统递归帧：

```cpp
while (top > 0) {
    int u = sta[top][0], d = sta[top][1];
    if (cur[u] < 10) {
        int ne = cur[u]++;
        sta[++top][0] = (u * 10 + ne) % m;
        sta[++top][1] = ne;
    } else {
        top--;
        path[++cntp] = d;   // 这个点走完了，记下进来的那位数字
    }
}
```

**边界与易错**：

- 多组输入，读到 `n = 0` 结束，每组都要重新清 `cur`、`cntp`。
- 输出长度 `10^n + n - 1`；`n = 6` 是 1000006 位，别用逐字符 `cout <<` 不刷新，最好拼成字符串一次输出。
- 数组按 `10^6 + 10` 开。

**自测**：

- `n = 2` → 期望 `0010203040506070809112131415…88990`（本次已运行）。
- `n = 1` → 期望 `0123456789`。
- `n = 6` → 实测长度 1000005（= `10^6 + 6 - 1`），说明模板在 1e6 边上能跑通、不爆栈。

**复杂度**：`O(10^n)` 时间与空间。

---

## 八、Code08：太鼓达人（洛谷 P10950）

**关键观察**：`0/1` 环上要让每个长度 `n` 的 01 串恰好出现一次，环的长度最少是 `2^n`。这就是 `k=2` 的 de Bruijn 序列：点 = `n-1` 位 01 串（`2^{n-1}` 个），每个点出两条边。环上要「多读 `n-1` 位」才能把环首尾接起来，所以输出串长度是 `2^n + n - 1`。

**关键一步**：与 Code06 同一个 `euler`，差别只在输出格式：第一行是总长，接着是方案；方案 = `n-1` 个 `0` 加 `path[cntp-1]` 一路到 `path[n]`——最后 `n-1` 个数字是开头那段的重复，必须砍掉：

```cpp
cout << (1 << n) + n - 1 << " ";          // 长度
for (int i = 1; i < n; i++) cout << '0';  // 起点串
for (int i = cntp - 1; i >= n; i--) cout << path[i];
```

**边界与易错**：

- `n = 1` 时「`n-1` 位起点串」为空，环长 `2`；`cntp - 1 >= n` 这个循环边界仍然成立。
- 只输出长度不对没用——方案长度也得正好对，砍多砍少都会 OLE/WA。
- 图是 `m = 1 << (n-1)` 个点，`n ≤ 11` 时 `2^10 = 1024` 点、2048 条边，规模很小。

**自测**：`n = 3` → 期望 `8 00010111`（本次已运行，正好 8 位）。

**复杂度**：`O(2^n)`。

---

## 九、Code09：垃圾车（洛谷 P3520）

**关键观察**：每条无向边 `u v` 带一对状态 `s t`（初始 0/1、最终 0/1）：车每通过一次这条边，状态翻转一次。所以一条边被走 1 次就翻、走 0 或 2 次就不变，于是 `s == t` 的边根本不用走，`s != t` 的边走**恰好一次**就够了。问题退化成：在只保留 `s != t` 的边的子图上求欧拉回路，再拆成若干个**简单环**——题目要求「沿途其他点不能重复经过」，一辆车正好对应一个环。

**关键一步**：先按普通 Hierholzer 走出一条完整欧拉回路（`path` 是逆序点列），再用 `popCircle(u)` 从回路上切环：沿 `path` 往前退，退到 `u` 又出现的位置，这一段就是一个简单环：

```cpp
static void popCircle(int u) {
    cnta++; ansl[cnta] = idx;
    while (path[idx] != u) { inpath[path[idx]] = false; idx--; }
    inpath[u] = false;
    ansr[cnta] = idx;
}
```

`inpath[]` 标记「当前还在路上、未成环」的点；如果递归到某个点发现它已经在 `inpath` 里，说明环套环，这条回路不是简单环的并，输出 `NIE`。这是本题唯一的判无解点。

**边界与易错**：

- 输入是 `u v s t` 四个数：`u v` 是端点，`s t` 是初始/最终状态，别当成两条边的端点去理解。
- 只有 `s != t` 的边才 `addEdge` 并计入 `deg`；`s == t` 直接跳过。
- `m ≤ 10^6`，边表开到 `2m`；多连通块要每个未访问点各跑一次 `euler2`（`visNode` 标记）。
- 输出格式特殊：先输出环数，再对每个环输出「边数 + 顶点序列」。
- 环的顶点序列方向任意，但点数要与边数对应。

**自测**：

- 4 点环 `1-2-3-4-1`（全部 `s != t`）→ 期望 `1` 和 `4 1 4 3 2 1`（本次已运行）。
- 把其中一条边改成 `s == t`，度数变奇 → 期望 `NIE`（本次已运行）。

**复杂度**：Hierholzer 加切环 `O(n + m)`，输出 `O(m)`。

---

## 十、Code10：邮递员（洛谷 P3443）

**关键观察**：题目给了若干「必须连续按顺序走完」的点序列（比如一条街上的门牌），所以先把每个序列**压缩成一条边**：序列内部相邻两点对应原图的一条边，串成链 `etoe`，链头记在 `chainHead`。压缩之后在「链图」上求欧拉回路，最后再**展开**每条链。

**关键一步**：三步走。

1. `linkEdge()`：对每个序列，把相邻点对映射到边 id（`pairEdge`），再 `etoe[前] = 后`，并把后者标成非链头。同一个 `a→b` 若已经被别人占用且接的不是同一条，就冲突——这题保证输入合法，模板里仍保留检查。
2. `compress()`：对每条链取首尾 `(x, y)` 作为链图一条有向边；同时检查每个点 `in == out`，不满足就直接 `NIE`（因为欧拉回路要求严格平衡）。
3. `euler2` 在链图上走，答案先放起点 `1`，再倒着展开：`ans[++cnta] = b[e]`，然后 `e = etoe[e]` 顺着链把中间点全补齐。

```cpp
static void decompress() {
    ansArr[1] = 1; ansLen = 1;
    for (int i = cntp - 1; i >= 1; i--) {
        for (int e = chainHead[path[i]]; e != 0; e = etoe[e]) {
            ansArr[++ansLen] = b[e];
        }
    }
}
```

**边界与易错**：

- 序列内部的点度数是 `2` 的倍数倍，压缩后必须 `in == out`；任意一个点不平衡就无解。
- `getLinkEnd` 要防环（`vis` 检查），否则输入里若有首尾相接的链会死循环。
- 展开时从 `cntp - 1` 开始，`cntp` 那位是起点，已经手动放过了。
- 转写注意：原 java 在 `linkEdge` 里用了局部变量 `a, b` 遮蔽同名全局数组，C++ 版保留了这种写法——**能编译但极其容易看错**，读代码时留意作用域。

**自测**：

- `3 3 / 1 2 / 2 3 / 3 1 / 1 / 3 1 2 3` → 期望 `TAK` 和 `1 2 3 1`（本次已运行）。
- `3 2 / 1 2 / 2 3 / 0`（无边被指定序列）→ 期望 `NIE`（点 1 出 1 入 0）。

**复杂度**：压缩与展开 `O(n + m)`。

---

## 十一、Code11：丁香之路（洛谷 P6628）

**关键观察**：完全图，点 `i` 到 `j` 的代价是 `|i - j|`。给定 `m` 条必须走的边，从 `s` 出发、终点取 `1..n` 各求最短路程。**从 `s` 到终点 `t` 的路径补全 = 让奇度点只剩 `s` 和 `t`（`s == t` 时全偶）**，代价最小靠两个经典结论：一维距离下奇点按坐标**排序后相邻两两配对**最优；如果图还不连通，就只在**相邻点之间**连边做 Kruskal，每缝一条边算两遍。

**关键一步**：

```cpp
static long long compute(int start, int end) {
    // 1) 标记边已贡献 sum；这里把 start/end 度数各 +1，等价于加一条虚拟边 (start,end)
    deg2[start]++; deg2[end]++; join(fa2, start, end);
    // 2) 奇点按坐标顺序配对，配对段的每个点并进同一个集合
    for (int i = 1, p = 0; i <= cnt; i++)
        if (deg2[nodeArr[i]] & 1) {
            if (!p) p = i;
            else { ans += dist(nodeArr[p], nodeArr[i]); while (p < i) join(fa2, nodeArr[p++], nodeArr[i]); p = 0; }
        }
    // 3) 剩下候选边只有相邻点，Kruskal 缝连通块，每条算 2 倍
    for (int i = 1; i < cnt; i++) edgeArr[i] = {nodeArr[i], nodeArr[i+1], nodeArr[i+1]-nodeArr[i]};
    return ans + kruskal();
}
```

配对时顺手把「配对路径上经过的所有点」并起来，是因为那一整段路都真的走了，本来就该合并；Kruskal 只用处理还没被合并的块。缝边要 `*2`：进一个块再出来，来回各一次。

**边界与易错**：

- `nodeSet` 必须包含起点 `s` 和所有被标记边的端点；`compute` 里每次都要从 `fa1/deg1` 重建 `fa2/deg2`，别在原数组上累加。
- 输出用 `long long`：`n = 2500`、单次 `O(n^2)` 量级，答案可到 `10^7` 以上，`int` 在 `sum` 累加时容易溢出（这里 `sum ≤ 2500·2500 ≈ 6×10^6`，`int` 勉强够，但 `*2` 和多次相加后建议 `long long`）。
- 对每个终点都跑一遍 `compute`，总复杂度 `O(n^2 log n)`，`n = 2500` 时约 6 百万次操作，能过。

**自测**：`n=5, m=4, s=1`，边 `1-2, 2-3, 3-4, 4-5` → 期望 `8 7 6 5 4`。手验：必须边代价和 4；终点 1 时奇点 `{1,5}` 配对补 4 → 8；终点 2 时加虚拟边 `1-2`，奇点 `{2,5}` 补 3 → 7；终点 3 → 6；终点 4 → 5；终点 5 时奇点正好是 `{1,5}`，不用补 → 4。本次已运行，完全一致。

**复杂度**：单次 `compute` 是 `O(n α(n) + n log n)`，对 `n` 个终点共 `O(n^2 log n)`，空间 `O(n + m)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 输入输出 | java 用 `FastReader`（`InputStream` + 手写 `nextInt`）；C++20 以下 `cin` 关同步即可，本集代码直接用 `cin`/`cout` |
| 二维数组排序 | `int[][]` 不可赋值，`std::sort` 编译不过；换成 `std::array<int,2>` / `array<int,3>` |
| 比较器 | `Comparator<int[]>` → 自定义 `operator()` 结构体或 lambda |
| 有序集合 | java `TreeSet<Integer>` → `std::set<int>`（Code11），遍历顺序一致 |
| 自定义 Pair 做 key | java `HashMap<Pair, Integer>` → 手写哈希表（Code10 的 `PairMap`） |
| 递归栈 | java 默认栈小，1e5 深的 dfs 会 `StackOverflowError`；C++ 用 `-Wl,--stack` 抬栈或改显式栈 |
| 栈容器 | java `ArrayDeque` 当栈 → 全局静态数组 + 游标，避免 `new` 与扩容 |
| 局部遮蔽全局 | Code10 `linkEdge` 里局部 `a, b` 遮蔽同名全局数组，转写时别以为是笔误 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：本集 22 个 cpp 文件，全部 `g++ -std=c++17 -O2 -Wall` 通过，0 error、0 warning。大数组版本加 `-Wl,--stack,268435456`。
- 自测实跑（原样输出）：
  - Code01：`1 2 3 4 1` ／ `3 1 2 3 4` ／ `No` ／ 1e5 链输出 588897 字节，首段 `1 2 3 4 5 …`。
  - Code02：`1 / 2 / 3 / 1 / 4`（每点一行）／ `No`。
  - Code03：`[11,9] [9,4] [4,5] [5,1]`。
  - Code04：`abc.cde.efg` ／ `***`。
  - Code05：`abcda` ／ `No Solution`。
  - Code06：`01` ／ `00110` ／ `00`。
  - Code07：n=2 → `0010203…88990`；n=1 → `0123456789`；n=6 → 长度 1000005。
  - Code08：`8 00010111`。
  - Code09：`1` + `4 1 4 3 2 1` ／ `NIE`。
  - Code10：`TAK` + `1 2 3 1` ／ `NIE`。
  - Code11：`8 7 6 5 4`。
- 全部 11 题的 `...2` 版本在同样输入上与 `...1` 逐行比对一致。
- 未跑：`tests.cpp` 本集不存在；边界压测只做了 1e5 单链（Code01）和 n=6（Code07）。
- 待核实：P6628 的数据范围 `n ≤ 2500`、`m ≤ n(n-1)/2` 取自 cpp 文件头注释，洛谷题面未在本机核对；POJ 1780 题名「所有可能的密码串」为旧稿沿用。

</details>
