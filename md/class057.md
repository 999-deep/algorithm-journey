# 057【必备】并查集-下

> 视频：[算法讲解057（B站 · 左程云）](https://www.bilibili.com/video/BV1Ny4y1F71J)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 并查集、洪水填充，机试基本必考。

**本集解决什么**：上一集只会「把两个东西并起来，最后数集合」。这一集给并查集加**标签**：Code01 只用集合数（删石头 = `n - 块数`）；Code02 给集合打「有没有秘密」的标签，还要在批次之间做一点小撤销；Code03 要求集合代表必须是**最大值**，顺带在代表上挂「最大值出现次数」；Code04 给集合记「被哪几个病毒源感染」。四题的共同套路是：**先排序（或按时间分批），让合并顺序和「值/时间」的单调性对齐**，这样合并时集合的含义就永远是干净的。

**先学什么**：PPT 第 1 页原话：「前置知识 : 讲解056-并查集-上」。这一集全部建在上一集的 `find` / `union` 上，只是 `union` 多了返回值或副作用。先回 [056 并查集-上](../notes/class056.html) 把「路径压缩 + 按大小合并」写熟，再来加标签。

PPT 里还有一句总纲：并查集的小扩展，一是能随时回答「目前有多少个集合」（就是维护一个 `sets` 变量），二是能给集合打标签（在代表节点上挂信息）。本集四题正好把这俩扩展全用了一遍。

## 题目目录

- [移除最多的同行或同列石头](#p1)
- [找出知晓秘密的所有专家](#p2)
- [好路径的数目](#p3)
- [尽量减少恶意软件的传播 II](#p4)

**文件**：

- [Code01_MostStonesRemovedWithSameRowOrColumn.cpp](../cpp/class057/Code01_MostStonesRemovedWithSameRowOrColumn.cpp)
- [Code02_FindAllPeopleWithSecret.cpp](../cpp/class057/Code02_FindAllPeopleWithSecret.cpp)
- [Code03_NumberOfGoodPaths.cpp](../cpp/class057/Code03_NumberOfGoodPaths.cpp)
- [Code04_MinimizeMalwareSpreadII.cpp](../cpp/class057/Code04_MinimizeMalwareSpreadII.cpp)
- [tests.cpp](../cpp/class057/tests.cpp)

---

## 一、Code01：移除最多的同行或同列石头

原题：[移除最多的同行或同列石头](https://leetcode.cn/problems/most-stones-removed-with-same-row-or-column/)

**关键观察**：石头之间「同行或同列」是连通关系。一个连通块里如果有 `k` 块石头，总能一块一块删到只剩 1 块（每块被删时都和剩下的某块同行或同列），所以答案就是 `n - 连通块数`。

不需要真的建图：用两张表记「这一行/这一列**第一次**出现的石头编号」，后面遇到同一行/同一列的石头，就和第一次那块 `union` 一下。`sets` 初值 `n`，每成功合并一次减一，答案 `n - sets`。

```cpp
for (int i = 0; i < n; i++) {
    int x = stones[i][0], y = stones[i][1];
    if (rowFirst.count(x)) union_(rowFirst[x], i);
    else rowFirst[x] = i;
    if (colFirst.count(y)) union_(colFirst[y], i);
    else colFirst[y] = i;
}
return n - sets;
```

**关键一步**：把「这一行/这一列**第一次**出现的石头编号」当并查集的入口——同一行/同一列的后续石头都只跟第一块 `union`，传递性交给 `find`。`sets` 从 `n` 起步，每次合并成功减一，答案就是 `n - sets`。

**为什么不需要建图**：`n <= 1000` 时两两判同行同列是 `10^6` 也能过，但哈希表把「同行的石头自然串成一条链」这件事直接交给了并查集——同一行的所有石头最终都会并到第一次出现的那块上，传递性由 `find` 完成。

**边界与易错**：

1. **坐标可能是 0 或很大**（`0 <= xi, yi <= 10^4`），不能拿坐标当下标开数组，必须 `unordered_map` / `HashMap`。
2. 一块石头会同时触发行、列两条 union，重复合并由 `find` 判同根兜住，不需要额外去重。
3. `sets` 是 `union_` 的副作用，在类里是静态成员，`build` 里重置为 `n`。
4. `MAXN = 1001` 对应 `stones.length <= 1000`。

**自测**（本次已运行）：

- 官方示例 `[[0,0],[0,1],[1,0],[1,2],[2,1],[2,2]]` → `5`
- 1000 块全部在对角线（`x = i, y = i + 500`）→ `0`：互相都不同行不同列
- 1000 块全在同一行 → `999`：全部连通
- tests 覆盖：3000 组随机石头（`0 <= x, y <= 40`），与 `O(n²)` 建图数连通块的暴力对拍

**复杂度**：时间 `O(n·α(n))`，空间 `O(n)`。

---

## 二、Code02：找出知晓秘密的所有专家

原题：[找出知晓秘密的所有专家](https://leetcode.cn/problems/find-all-people-with-secret/)

**关键观察**：秘密沿会议按时间传播，**同一时刻的会议必须整批处理**——同一时刻谁先谁后没有意义，如果边排边并、边判，结果会依赖会议顺序。做法：按时间排序，取出时间相同的一段 `[l, r]`，先把这一段里所有会议的两端全部 `union`，让这一批人连成块；块里只要有一个知道秘密的人，整块就都知道（`union` 时把 `secret` 做 OR）。

**关键一步**：一批并完之后，**把这一批里还不知道秘密的人拆回独立**（`father[a] = a`）。他们只是「这一批里间接连上的人」，并没有真的通过会议拿到秘密，不能继续参与后面的传播。

```cpp
// 同批全部并完
for (int i = l; i <= r; i++) union_(meetings[i][0], meetings[i][1]);
// 同批里没有秘密的人拆回独立
for (int i = l; i <= r; i++) {
    int a = meetings[i][0], b = meetings[i][1];
    if (!secret[find(a)]) father[a] = a;
    if (!secret[find(b)]) father[b] = b;
}
```

注意这个 `father[a] = a` 不是「可撤销并查集」，它只拆了会议端点这一层，是本题语义下的等价处理——原作者的注释也这么写。

**边界与易错**：

1. **先把整批并完，再判、再拆**。边并边拆会让批内先出现的会议把后面的人错误地「传」到秘密。
2. 0 号专家天然知道秘密，`first` 也要并到 0 上（`father[first] = 0; secret[0] = true;`），所以最终结果一定包含 0。
3. 排序键是时间 `a[2]`，不是端点。
4. `secret[]` 跟着 `union_` 走：`secret[fy] |= secret[fx]`。合并方向不同，不能只更新一边。
5. `n, m <= 10^5`，`MAXN = 100001`；集合里的 `secret` 是布尔数组，别用 int。

**自测**（本次已运行）：

- 官方示例 `n = 6, meetings = [[1,2,5],[2,3,8],[1,5,10]], first = 1` → `0 1 2 3 5`
- 只有 `first` 知道（会议 `{2,3,1}, {4,5,1}, {3,4,2}`，`first = 1`）→ `{0, 1}`：时间对不上就传不过去
- 同一时刻的链 0-1-2-3（全在时刻 1）→ 四个人都拿到
- tests 覆盖：3000 组 `n <= 8`、`m <= 9`、时间 `0..2` 的随机用例，与「每个时刻把秘密反复传播到不动点」的暴力对拍；`n = 10^5` 的链形递增时间

**复杂度**：排序 `O(m log m)`，合并与拆 `O(m·α(n))`，收集答案 `O(n·α(n))`；空间 `O(n)`。

---

## 三、Code03：好路径的数目

原题：[好路径的数目](https://leetcode.cn/problems/number-of-good-paths/)

**关键观察**：好路径 `u → v` 要求路径上所有节点的值都不超过 `vals[u]`，且 `vals[u] = vals[v]`（`u <= v` 只是为了去重）。把边按 `max(vals[a], vals[b])` **从小到大**加进去：处理到值 `v` 的边时，两侧集合里的点都 `<= v`，集合代表自然就是集合里的最大值。

`union_(x, y)` 按两端集合最大值分三种情况：

- 两边最大值不同：**大的一侧当代表**，小的挂过去，没有新增好路径；
- 两边最大值相等：跨集合的好路径有 `maxcnt[x] * maxcnt[y]` 条（左边所有取到最大值的点 × 右边所有取到最大值的点，路径上的值都不超过这个最大值），合并后 `maxcnt` 相加；
- 同根：什么也不做。

答案从 `n` 起步（每个点自己是一条长 0 的好路径）。

```cpp
static int union_(int x, int y, vector<int>& vals) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return 0;
    int path = 0;
    if (vals[fx] > vals[fy]) { father[fy] = fx; }
    else if (vals[fx] < vals[fy]) { father[fx] = fy; }
    else {
        path = maxcnt[fx] * maxcnt[fy];
        father[fy] = fx;
        maxcnt[fx] += maxcnt[fy];
    }
    return path;
}
```

**关键一步**：`union_` 按「两端集合的最大值」分三种情况——不等就让大的一侧当代表、不产生新路径；相等才用 `maxcnt[fx] * maxcnt[fy]` 累加跨集合好路径，并把计数合并到新代表上。答案从 `n` 起步。

**为什么代表必须取大的**：后续所有边的值都不小于当前值，集合代表代表「这个块的门槛」，必须是最高的那个点，否则 `vals[find(x)]` 不再是块内最大值，等值判断就废了。

**边界与易错**：

1. **代表取大的一侧**，别为了平衡树高乱挂。
2. 等值合并时 `maxcnt` 相加，`path` 用两块计数相乘；乘法两边都可能是 `1`（块里只有一个最大值点）。
3. 边排序的键是 `max(vals[e[0]], vals[e[1]])`，不是其中某个端点。
4. 答案上限：`n = 3·10^4` 全等值时是 `C(n, 2) + n ≈ 4.5·10^8`，`int` 装得下，但 buffer 用 `long long` 更稳。
5. `MAXN = 30001`，`build` 里 `maxcnt[i] = 1`。

**自测**（本次已运行）：

- 官方示例 1 `vals = [1,3,2,1,3]`、`edges = [[0,1],[0,2],[2,3],[2,4]]` → `6`
- 课上例子 1（8 点，`vals = {2,1,1,2,2,1,1,2}`）→ `17`；例子 2（13 点）→ `27`：本次都用独立暴力核对过，一致
- 30000 点全等值的链 → `450015000`；链严格递增 → `30000`；菊花（中心 1、叶子 2）→ `n + C(n-1, 2)`
- tests 覆盖：3000 组 `n <= 9`、`vals ∈ 1..3`、随机树打乱边序，与「每个点起 DFS 数可达的同值点」暴力对拍

**复杂度**：边排序 `O(n log n)`，并查集 `O(n·α(n))`；空间 `O(n)`。

---

## 四、Code04：尽量减少恶意软件的传播 II

原题：[尽量减少恶意软件的传播 II](https://leetcode.cn/problems/minimize-malware-spread-ii/)

**关键观察**：和姊妹题 924 不同，本题删掉的**节点本身也消失**（连同它的所有边），所以病毒源之间不能并在一起——否则删掉一个源，另一个源会被一起「带走」，统计全乱。做法：

1. 只把**普通点**（非源点）两两合并，源点根本不进并查集；
2. 对每个源点，看它的普通邻居所属的集合，给集合打上「感染源」标签：`-1` 表示没被感染，`s` 表示只被 `s` 感染，`-2` 表示被多个源感染；
3. 只有标签是唯一源 `s` 的集合，删掉 `s` 才能救，累加这些集合的大小到 `cnts[s]`；
4. 选 `cnts` 最大、并列取编号最小的源。

```cpp
for (int sick : initial)
    for (int j = 0; j < n; j++)
        if (!virus[j] && graph[sick][j]) {
            int root = find(j);
            if (infect[root] == -1) infect[root] = sick;
            else if (infect[root] != sick) infect[root] = -2;
        }
```

**关键一步**：源点根本不进并查集，只合并普通点；然后对每个源点扫一遍它的普通邻居，把「感染源标签」打在邻居所属集合的**根**上（`-1` 未感染 / 唯一源 / `-2` 多源）。只有标签是唯一源 `s` 的集合才计入 `cnts[s]`——删掉 `s` 才能救下这一块。

**边界与易错**：

1. **源点不进集合**：`if (!virus[i] && !virus[j])` 才合并，否则大小统计会混进源点。
2. `-2` 一旦打上就保持 `-2`，后面的 `sick` 不能把它改回去（所以判断里要排除 `== sick` 的情况，否则同一源重复访问会误判）。
3. 统计时只对根节点累加：`for (i) if (find(i) == i && infect[i] >= 0) cnts[infect[i]] += size[i];`。
4. **并列取编号最小**：`sort(initial)` 后从第一个开始，只有 `cnts` **严格大于**当前最优才替换。
5. 单源时答案就是那个源；多源共享同一块时，删哪个都没用，`cnts` 为 0，自然回到最小编号。
6. `n <= 300`，`MAXN = 301`；`size` 初值 1。

**自测**（本次已运行）：

- 官方示例 1 `graph = [[1,1,0],[1,1,0],[0,0,1]]`、`initial = [0,1]` → `0`：两源互相连接，删谁都一样，取小
- 官方示例 2 `graph = [[1,1,0],[1,1,1],[0,1,1]]`、`initial = [0,1]` → `1`：删 1 能救节点 2
- 300 点完全图、3 个源 → `0`；300 点星形（1 连 2..299）、`initial = {0,1}` → `1`；单源 0 的星形 → `0`
- tests 覆盖：3000 组 `n <= 7`、边概率 35% 的随机图，与「枚举删每个源再 BFS 数感染」暴力对拍

**复杂度**：建集合 `O(n²)`，统计 `O(n²)`；空间 `O(n)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | Java 原实现 | C++ 写法 | 影响 |
| --- | --- | --- | --- |
| 行/列索引表 | `HashMap<Integer,Integer>` | `unordered_map<int,int>` | 用 `count()` 判存在、`[]` 取值 |
| 会议结构 | `int[][] meetings` | `vector<array<int,3>>&` | 排序 lambda 里按 `e[2]` 比 |
| 布尔标签 | `boolean[] secret` | `inline static bool secret[MAXN]` | `union_` 里 `secret[fy] \|= secret[fx]` |
| 排序 | `Arrays.sort(meetings, (a,b) -> a[2]-b[2])` | `sort(meetings.begin(), meetings.end(), cmp)` | 别用相减冒充比较器 |
| 集合计数 | `int sets` | `inline static int sets` | Code01 里 `union_` 负责 `sets--` |
| 成员名 `size` | 与 `size()` 无冲突 | 和 `std::size` 同名，靠成员遮蔽 | 能编过，建议叫 `sz` |
| 答案类型 | `int` | `int`，Code03 内部计数用 `long long` | `C(30000,2)+30000` 接近 `int` 上限但未超 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

编译环境：`../toolchain/w64devkit/bin/g++.exe`（GCC 16.2，`-std=c++17 -O2 -Wall`），`TMP` 指向 `tmpdir\tmp`。

```text
Code01_MostStonesRemovedWithSameRowOrColumn.cpp  exit=0（无警告）
Code02_FindAllPeopleWithSecret.cpp               exit=0（无警告）
Code03_NumberOfGoodPaths.cpp                     exit=0（无警告）
Code04_MinimizeMalwareSpreadII.cpp               exit=0（无警告）
tests.cpp                                        exit=0（无警告）
```

`tests.exe` 实跑：

```text
Code01 pass
Code02 pass
Code03 pass
Code04 pass
all pass
exit=0  0.67s
```

四个 main 都是空壳（LeetCode 模式），Code03 例外，它的 `demo()` 会打印课上两个例子：

```text
Code03 demo -> 17
Code03 demo -> 27
```

另外在 `tmpdir/` 写了一个临时对拍程序（include 四个 cpp、`#define NO_MAIN`，未改动 `cpp/`），跑官方示例：

```text
947  : 5
2092 : 0 1 2 3 5
2421 : 6
928-1: 0
928-2: 1
```

全部与 LeetCode 官方示例一致；2421 的两个课上例子 `17`、`27` 另用独立暴力（枚举起点 DFS）核对过，结果相同。

结论：四个实现与 tests 全部通过，无需修改 `cpp/`。

</details>
