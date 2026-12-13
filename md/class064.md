# 064【必备】Dijkstra算法、分层图最短路

> 视频：[算法讲解064（B站 · 左程云）](https://www.bilibili.com/video/BV1Cm4y1g77W)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 建图、拓扑、最小生成树、BFS/最短路，机试和蓝桥都考

**本集解决什么**：把 Dijkstra 从「一个模版」讲到「一类套路」。前半段是模版本身：普通堆版和反向索引堆版，再把「路径代价是加法」换成「代价是最大值」得到瓶颈最短路；后半段是分层图——把电量、免费次数、钥匙掩码这类附加信息塞进状态里，图变成 `原图 × 状态`，跑的仍是同一个 Dijkstra / BFS。

**先学什么**：PPT 第 1 页原话：「讲解025、026、027-堆结构」「讲解032-位图，用一个整型变量最多可以表示32个状态，并且非常方便、快速」「讲解059-建图、链式前向星」「讲解061-最小生成树 prim算法利用反向索引堆做的优化 强烈推荐看一下」「讲解062-宽度优先遍历及其扩展」，并注明「讲解059~讲解065都是【必备】课程有关图的内容，建议从头开始学习」。对应 [025 堆结构和堆排序](../notes/class025.html)、[026 哈希表、有序表和比较器的用法](../notes/class026.html)、[027 堆结构常见题](../notes/class027.html)、[032 位图](../notes/class032.html)、[059 建图、链式前向星、拓扑排序](../notes/class059.html)、[061 最小生成树](../notes/class061.html)、[062 宽度优先遍历及其扩展](../notes/class062.html)。

## 题目目录

- [Dijkstra 骨架：网络延迟时间（LeetCode 743）](#p1)
- [模版搬到 ACM：单源最短路（P4779）](#p2)
- [把加法换成 max：最小体力消耗路径（1631）](#p3)
- [同款瓶颈最短路：水位上升的泳池（778）](#p4)
- [状态 BFS：获取所有钥匙（864）](#p5)
- [分层图：电动车游城市](#p6)
- [分层图：飞行路线（P4568）的两版堆](#p7)

**文件**：[Code01_DijkstraLeetcode.cpp](../cpp/class064/Code01_DijkstraLeetcode.cpp)、[Code01_DijkstraLuogu.cpp](../cpp/class064/Code01_DijkstraLuogu.cpp)、[Code02_PathWithMinimumEffort.cpp](../cpp/class064/Code02_PathWithMinimumEffort.cpp)、[Code03_SwimInRisingWater.cpp](../cpp/class064/Code03_SwimInRisingWater.cpp)、[Code04_ShortestPathToGetAllKeys.cpp](../cpp/class064/Code04_ShortestPathToGetAllKeys.cpp)、[Code05_VisitCityMinCost.cpp](../cpp/class064/Code05_VisitCityMinCost.cpp)、[Code06_FlightPath1.cpp](../cpp/class064/Code06_FlightPath1.cpp)、[Code06_FlightPath2.cpp](../cpp/class064/Code06_FlightPath2.cpp)；对拍在 [tests.cpp](../cpp/class064/tests.cpp)。

---

## 一、Code01：Dijkstra 骨架——网络延迟时间（LeetCode 743）

**题目**：`n` 个节点标 1..n，`times[i] = (u, v, w)` 是有向边；从 `s` 发信号，求所有节点都收到信号的最短时间，有节点收不到返回 `-1`。`n ≤ 100`，边数 ≤ 6000，`w ≤ 100`。

**关键观察**：同一份算法给了两版，差别只在「图怎么存、堆怎么写」，而 Dijkstra 本体一行没变：每次从堆里弹出当前距离最小的点，它的距离就已定局，然后拿它松弛出边。两版的取舍是：
- `networkDelayTime1`：现场建 `vector<vector<array<int,2>>>`，用 `priority_queue`，堆里存 `{点, 距离}`。**同一个点会反复入堆**，靠 `visited` 在第一次弹出时定终局。
- `networkDelayTime2`：链式前向星 + **反向索引堆**，堆里只存点编号。`where[v]` 三态——`-1` 从没进过堆、`-2` 已弹出（定局）、`>= 0` 此刻在堆上的下标。**堆里永远没有重复点**。

**为什么反向索引堆只需要上浮**：被更新的点一定是「在堆上且新距离更小」，值只会变小，所以 `heapInsert` 往上爬就够，不需要 `heapify` 下沉。

**关键一步**：

```cpp
static void addOrUpdateOrIgnore(int v, int w) {
    if (where[v] == -1) {            // 新点，插入
        heap[heapSize] = v; where[v] = heapSize++; distance[v] = w; heapInsert(where[v]);
    } else if (where[v] >= 0) {      // 在堆上，改小后上浮
        distance[v] = min(distance[v], w); heapInsert(where[v]);
    }                                 // where[v] == -2：已定局，忽略
}
```

`swap(i, j)` 里必须同时维护 `where`：换完位置，两个点的新下标要写回去，否则 `where` 与 `heap` 脱节，`addOrUpdateOrIgnore` 会改错格子。

**边界与易错**：

- 答案是 `distance[1..n]` 的**最大值**，不是某个点的值；只要有一个 `distance[i] == INT_MAX` 就返回 `-1`（旧稿写的「`visited == false`」不对——反转/不可达两种判断在这版里用的是距离哨兵）。
- `build(n)` 只重置 `1..n`（原 Java 就是 `Arrays.fill(head, 1, n + 1, 0)`），多组调用时别只清 0 号位。
- `MAXN = 101`、`MAXM = 6001` 正好卡题面上限；`networkDelayTime2` 里 `cnt` 从 1 开始，`head` 初值 0 是「没有边」的哨兵。

**自测**：`n=4, m=4, s=2`，边 `2→1(1) 2→3(1) 3→4(1) 2→4(4)`，两版都应输出 `2`（本次已运行）。这条能抓到「答案取最后一个点」和「忘了跳过重复入堆」。再补 `n=2, m=1, s=1`，边 `1→2(1)`：输出 `1`；若把不可达判断写成 `visited` 就会漏掉真正的孤点。

**复杂度**：`O((n + m) log n)` 时间；反向索引堆版额外 `O(n)` 的 `where`/`heap`，普通堆版堆里最多 `m` 条记录。

---

## 二、Code01：模版搬到 ACM——单源最短路（洛谷 P4779）

**题目**：`n` 个点、`m` 条**有向**非负边、源点 `s`，输出 `s` 到每个点的距离。`n ≤ 10⁵`，`m ≤ 2×10⁵`，`0 ≤ w_i ≤ 10⁹`，且 `Σw_i ≤ 10⁹`、保证 `s` 可达所有点。

**关键观察**：这就是上一节 `networkDelayTime2` 的静态数组版，一行算法没改，只把「一次调用」扩成「多组数据读到 EOF」。

**为什么 `int` 够用**：题面给的是 `0 ≤ Σw_i ≤ 10⁹`，任何一条最短路的长度都不超过全体边权和，所以不会越过 `INT_MAX = 2147483647`。换成只给 `w_i ≤ 10⁹` 的题（比如某些加强版），就得把 `distance` 换 `long long`。**待核实：若题目数据更新后放宽了 Σw，本实现会溢出。**

**关键一步**：链式前向星三件套，`cnt` 从 1 起，`head` 的 0 是哨兵：

```cpp
static void addEdge(int u, int v, int w) {
    next[cnt] = head[u]; to[cnt] = v; weight[cnt] = w; head[u] = cnt++;
}
for (int ei = head[v]; ei > 0; ei = next[ei]) { ... }
```

**边界与易错**：

- `while (cin >> C::n)` 吃到 EOF，等价原 Java 的 `StreamTokenizer` + `nextToken != TT_EOF`；输出 `distance[1]` 后逐个补空格。
- 不可达时直接打印 `INT_MAX`（2147483647）。P4779 本身保证可达，这个约定是给 P3371 那类「不可达输出 2³¹−1」的题准备的，模版留着不碍事。
- 静态数组不自动清零：`build()` 必须把 `cnt / heapSize / head[1..n] / where[1..n] / distance[1..n]` 全重置，`next/to/weight` 不用清（每次 `cnt` 从 1 重写，没写的格不会被访问）。
- 松弛写成 `distance[v] > distance[u] + w`，左边是已弹出的有限值；反过来先算 `INT_MAX + w` 在 C++ 是有符号溢出（UB），Java 只是回绕。

**自测**：`4 6 1` + 边 `1 2 2 / 2 3 2 / 2 4 1 / 1 3 5 / 3 4 3 / 1 4 4`，应输出 `0 2 4 3`（本次已运行）。这条能抓到「忘了 `build` 清零」——第二组数据会带上一组的残留距离。

**复杂度**：`O((n + m) log n)`；`n=10⁵, m=2×10⁵` 在 2s 内很宽裕。

---

## 三、Code02：把加法换成 max——最小体力消耗路径（LeetCode 1631）

**题目**：`rows × columns` 的高度表，四方向移动，路径代价是「相邻格子高度差绝对值的最大值」，求左上到右下的最小代价。尺寸 ≤ 100×100。

**关键观察**：代价不是求和而是取 `max`，但 Dijkstra 依然成立。原因有两条：每条边权（高度差）非负；`max` 对「取更小」是单调的——把前缀代价换小，往后接任何边得到的 `max` 只会更小或不变。所以「弹出的第一个值就是最终值」这个论证一字不改。

**转移**：`nc = max(c, |heights[x][y] - heights[nx][ny]|)`，`nc < distance[nx][ny]` 才更新入堆。

**关键一步**：起点 `distance[0][0] = 0`，其余 `INT_MAX`；弹出终点立刻返回：

```cpp
if (visited[x][y]) continue;
if (x == n - 1 && y == m - 1) return c;   // 弹出即答案，不用等堆空
visited[x][y] = true;
```

**边界与易错**：

- 1×1 网格不需要特判：弹出 `(0,0)` 时行列都是终点，直接返回 0（旧稿说「先判 1×1 返回 0」是记错了，当前代码里没有这个分支）。
- `distance` 初值必须是 `INT_MAX`，不能沿用加法型的 0——这题代价越小越好，0 是「白送」。
- 方向数组 `move[5] = {-1,0,1,0,-1}`，取 `(move[i], move[i+1])` 是一对；`i` 和 `i+1` 别写反。
- `visited` 在弹出时标记，入堆时只用 `nc < distance` 去重，同一格可能入堆多次——无害。

**自测**：样例 `[[1,2,2],[3,8,2],[5,3,5]]` 应输出 `2`；`1×1` 高度 5 应输出 `0`；`100×100` 全平应输出 `0`（三条本次都跑过，见文末）。样例那条能抓到「取了差值的和」或「没按 `max` 松弛」。

**复杂度**：`O(nm log(nm))`；每格最多入堆 4 次。

---

## 四、Code03：同款瓶颈最短路——水位上升的泳池（LeetCode 778）

**题目**：`n × n` 的 `grid[i][j]` 是平台高度，`t` 时刻水位为 `t`；水位要**同时淹没两个平台**才能通过，从 `(0,0)` 游到 `(n-1,n-1)`，求最少时间。`n ≤ 50`，高度是 `0..n²-1` 的一个排列。

**关键观察**：边权定义成 `max(grid[x][y], grid[nx][ny])`，就是「过这条边至少要等到的水位」，于是又是瓶颈最短路。

**为什么转移只写 `max(c, grid[nx][ny])`**：`c` 是能站在 `(x,y)` 上的最小水位，必然已有 `c ≥ grid[x][y]`，所以 `max(c, grid[x][y], grid[nx][ny])` 里的 `grid[x][y]` 是多余的。

**关键一步**：起点初值是自己的高度，不是 0——站在 `(0,0)` 上就已经要求水淹过它：

```cpp
distance[0][0] = grid[0][0];
heap.push({0, 0, grid[0][0]});
```

**边界与易错**：

- 1×1 时答案是 `grid[0][0]`（弹出即返回），不是 0。对拍时参考实现最容易漏这一条：二分 + BFS 的版本必须写「起点高度 > 水位就直接不可达」。
- 弹出终点返回 `c`；本题保证连通，`return -1` 只是兜底。
- 和 Code02 的区别：那题边权是**差值**（可以下坡），这题边权是**绝对高度**（只升不降），所以两题的 `nc` 公式不能互换。

**自测**：`[[0,2],[1,3]]` 应输出 `3`（本次已运行）；`[[0]]` 应输出 `0`（本次已运行）。前者能抓到「起点高度没算进去」（会输出 2）。

**复杂度**：`O(n² log n²)`。

---

## 五、Code04：状态 BFS——获取所有钥匙（LeetCode 864）

**题目**：网格里 `.` 空、`#` 墙、`@` 起点、小写是钥匙、大写是对应的锁；没钥匙不能过锁，求拿齐前 `k` 把钥匙（`1 ≤ k ≤ 6`）的最少步数，拿不到返回 `-1`。

**关键观察**：每步代价都是 1，本该是 BFS；但**不能只用 `(x,y)` 标访问**——拿着 1 把钥匙和拿着 3 把钥匙，同一格能走的路完全不同。所以状态是 `(x, y, 掩码)`，等于把图分成 `2^k` 层，层内走、捡钥匙时往上跳一层。

**掩码怎么算**：扫全图，遇到 `a..f` 就 `key |= 1 << (c - 'a')`；题面保证钥匙恰好是字母表前 `k` 个，所以 `key` 就是全集，`ns == key` 即通关。

**关键一步**：两条门槛 + 一次合并：

```cpp
if (grid[nx][ny] == '#') continue;
if (grid[nx][ny] >= 'A' && grid[nx][ny] <= 'F' &&
    ((ns & (1 << (grid[nx][ny] - 'A'))) == 0)) continue;   // 锁没钥匙
if (grid[nx][ny] >= 'a' && grid[nx][ny] <= 'f') ns |= 1 << (grid[nx][ny] - 'a');
if (ns == key) return level;
```

`level` 从 1 开始，每处理完一整层 `+1`；返回 `level` 时正好是「走到这个邻居的步数」。

**边界与易错**：

- 起点 `@` 入队时**没有**标 `visited`，所以它可能被邻居再引回来入队一次；不会死循环（第二次展开时邻居都已访问），这是原版行为，别当 bug「修」。
- 队列开 `MAXN*MAXM*(1<<MAXK) = 31*31*64 = 61504` 行；`30×30` 六把钥匙满状态是 `900×64 = 57600`，塞得下。再多一格就爆，改状态压缩前先算容量。
- `visited` 只清 `0..key` 层：掩码只可能是 `key` 的子集，更高的位永远不会出现。
- 成员名 `queue`、`build` 在类作用域内遮蔽 `std::queue`，`queue[r][0]` 指的是成员数组；`-Wall` 下无警告。

**自测**：样例 `["@.a..","###.#","b.A.B"]` 应输出 `8`；`["@..aA","..B#.","....b"]` 应输出 `6`；`["@#","#a"]`（墙围死）应输出 `-1`（三个本次都跑过）。第三条专抓「拿不到钥匙时返回 0」。

**复杂度**：`O(nm·2^k)`，`k ≤ 6` 时状态数 ≤ 5.8 万。

---

## 六、Code05：分层图——电动车游城市

**题目**：`N` 个城市 0..N-1，`paths[i] = {A,B,距离}` 是双向路；满电跑 `cnt`，每走 1 单位耗 1 电、花 1 时间；初始电量 0，每城可充电，`charge[i]` 是每充 1 单位电的时间。求 `start → end` 的最少时间。

**关键观察**：只看城市不够——同样在城市 `u`，电量 2 和电量 5 能走的路不同。所以**把 `(城市, 电量)` 当成图上的一个点**，`cnt+1` 层，每层是一张原图。

**两类边**：

| 动作 | 状态转移 | 代价 | 存在条件 |
| --- | --- | --- | --- |
| 充电 | `(u, p) → (u, p+1)` | `charge[u]` | `p < cnt` |
| 行驶 | `(u, p) → (v, p−w)` | `w` | `p ≥ w` |

**关键一步**：起点是 `(start, 0)`；弹出 `cur == end` 就返回，**不管电量多少**——答案只问时间，Dijkstra 保证第一次弹出 `end` 的代价最小：

```cpp
if (visited[cur][power]) continue;
if (cur == end) return cost;
```

**边界与易错**：

- 电量维度是 `cnt + 1` 个值（0..cnt），开成 `cnt` 会漏掉满电状态。
- `paths` 是无向边，建图两个方向都要加。
- `start == end` 时弹出第一个状态就返回 0，不用特判。
- 充电和行驶都写了 `!visited[...]` 预判，只是省一次堆操作；真正的正确性靠 `distance` 比较。

**自测**：`n=3, cnt=2, start=0, end=2`，`charge = 1 1 1`，两条路 `0-1(1)`、`1-2(1)`：应输出 `4`（在 0 号城充满 2 格电花 2 时间，再走两段花 2）——本次已运行；`start == end` 输出 `0`。第一条能抓到「充电边写成 `power+1 ≤ cnt` 但代价用了 `charge[next]`」。

**复杂度**：`O((n(c+1) + m(c+1)) log(n(c+1)))`，`c = cnt`。

---

## 七、Code06：分层图——飞行路线（洛谷 P4568）的两版堆

**题目**：`n` 个城市 0..n-1，`m` 条**双向**航线带价格，最多免费坐 `k` 条，求 `s → t` 最小花费。`n ≤ 10⁴`，`m ≤ 5×10⁴`，`0 ≤ k ≤ 10`，`0 ≤ c ≤ 10³`（价格可以为 0）。

**关键观察**：和上一题同构，状态换成 `(城市, 已用免费次数)`，`use ∈ [0,k]`，共 `k+1` 层。两条转移：

**关键一步**：免费的那次跨层、代价 `+0`；照付的那次留在本层、代价 `+w`，其余交给堆里的 Dijkstra：

```cpp
if (use < k && distance[v][use + 1] > distance[u][use]) {   // 这条免费：跨层，代价 +0
    distance[v][use + 1] = distance[u][use];
    push(v, use + 1, distance[v][use + 1]);
}
if (distance[v][use] > distance[u][use] + w) {              // 这条照付：层内，代价 +w
    distance[v][use] = distance[u][use] + w;
    push(v, use, distance[v][use]);
}
```

**为什么这题用手写普通堆而不是反向索引堆**：原作者的注释说得直白——`(点编号, 免费次数)` 这个组合才是图上的点，用索引堆得先把二维压成一维下标，代码里到处是「这是第几个点」的换算，容易写错；普通堆靠 `visited[u][use]` 挡重复，代价只是堆里记录多一点。两版 `FlightPath1`（`priority_queue<array<int,3>>`）和 `FlightPath2`（静态 `heap[MAXM*MAXK][3]`）算法完全一致，只有堆不同。

**边界与易错**：

- `MAXM = 100001`，而无向边要加两次，所以输入的 `m` 最多用到 `50000`（2m = 100000 条有向边）。
- 手写堆的 `swap` 必须**逐元素**拷三个 `int`：原 Java 的 `int[] tmp = heap[i]` 只是换了引用，照抄到 C++ 会变成把整个三元组拷走/覆盖。
- `pop()` 用成员变量 `u/use/cost` 回传三个值（C++ 不能像 Java 那样返回数组又不想分配）；`heapify` 用 `best == i` 提前退出。
- 价格可以为 0，`k` 又可能大于路径边数——最贵的那条直接免费时答案是 0，不是 bug。
- `build()` 要清 `head[0..n-1]`、`distance[i][0..k]`、`visited[i][0..k]`、`heapSize`、`cnt`；`FlightPath1` 还要重置整个堆（`priority_queue` 没有 `clear()`，赋一个空堆）。

**自测**：洛谷样例 `5 6 1 0 4` + `0 1 5 / 1 2 5 / 2 3 5 / 3 4 5 / 0 3 10 / 1 4 10`，两版都应输出 `5`（本次已运行）。这条能抓到「免费边写成双向都免费却改错层」和「`k=0` 时仍去访问 `distance[v][1]`」。

**复杂度**：`O(k(n + m) log(kn))` 时间，`O(k(n + m))` 空间。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 静态数组不复位 | Java `new int[n]` 每次清零，C++ `inline static` 跨调用保留旧值；每个 `build()` 必须显式重置 |
| `Integer.MAX_VALUE` | 换 `INT_MAX`；且禁止写 `distance[u] + w` 时不判 `INT_MAX`，C++ 有符号溢出是 UB（Java 只是回绕） |
| `PriorityQueue` + lambda | 翻成嵌套 `struct Cmp { bool operator()(...) const { return a[2] > b[2]; } }`，C++ 里「大于」才得到小根堆 |
| `int[]` 当堆记录 | `array<int,3>`；`int[] tmp = heap[i]` 在 Java 是引用别名，C++ 必须逐元素拷贝 |
| `char[][]` 网格 | `vector<string>` + `grid.assign(g.begin(), g.end())`，`grid[i][j]` 写法不变 |
| `StreamTokenizer` | 关同步的 `cin` + `while (cin >> n)` 吃多组数据 |
| 类作用域遮蔽 | 成员 `next`、`queue`、`move`、`distance`、`swap`、`build` 会遮蔽 `std` 同名符号，类内写法无需改名，实测 `-Wall` 零警告 |
| LeetCode 提交 | 保留 `struct` 外壳，提交时改名 `Solution`（LC743 那版改名 `networkDelayTime`） |

数据范围（已核对题面）：P4779 `n≤10⁵, m≤2×10⁵, 0≤w≤10⁹, Σw≤10⁹`；P4568 `n≤10⁴, m≤5×10⁴, k≤10, c≤10³`；LC743 `n≤100, 边≤6000`；LC1631 `≤100×100`；LC778 `n≤50`；LC864 `≤30×30, k≤6`。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：8 个实现文件 + `tests.cpp` 全部 `g++ -std=c++17 -O2 -Wall` 通过，0 error、0 warning（`tests.cpp` 另加 `-Wl,--stack,268435456`）。
- demo main 本次实跑：
  - P4779 样例 → `0 2 4 3`
  - LC743 样例（n=4, s=2）→ `networkDelayTime1 = 2` / `networkDelayTime2 = 2`
  - LC1631 样例 → `2`；1×1（高 5）→ `0`；100×100 全平 → `0`
  - LC778 样例 → `3`；1×1（`[[0]]`）→ `0`
  - LC864 三例 → `8` / `6` / `-1`
  - LC743 补充：`n=2, s=1` 单边 → `1 / 1`；`n=3` 有孤立点 → `-1 / -1`
  - Code05 自造小例 → `4`；`start == end` → `0`
  - P4568 样例 → `5` / `5`（两版一致）
- `tests.cpp` 本次实跑输出（耗时约 0.24s）：
  ```
  Code01_DijkstraLeetcode  ok
  Code01_DijkstraLuogu     ok
  Code02_PathWithMinimumEffort ok
  Code03_SwimInRisingWater  ok
  Code04_ShortestPathToGetAllKeys ok
  Code05_VisitCityMinCost  ok
  Code06_FlightPath1/2     ok
  all pass
  ```
  对拍方式：LC743/P4779 用独立 Floyd 小图 + 独立堆 Dijkstra 大图；LC1631/LC778 用「二分答案 + BFS」；LC864 用独立三维 BFS；Code05/Code06 用分层 Bellman-Ford 和扁平化独立 Dijkstra 双向交叉；另外各题都压了题面最大规模。

</details>
