# 064【必备】Dijkstra算法、分层图最短路

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 建图、拓扑、最小生成树、BFS/最短路，机试和蓝桥都考

本集是「最短路」这一块的地基，一条主线：**Dijkstra 本身**，以及它最重要的一种题目变形——**分层图**。

| 层次 | 边权 | 状态是什么 | 本集题目 |
| --- | --- | --- | --- |
| 原生 Dijkstra | 任意非负 | 点 | Code01 网络延迟时间 / P4779 单源最短路 |
| 瓶颈最短路（Dijkstra 变体） | 非负，取 `max` | 格子 | Code02 最小体力消耗、Code03 水位上升 |
| 状态图 BFS | 全 1 | (格子, 钥匙掩码) | Code04 获取所有钥匙 |
| 分层图（状态扩展） | 非负 | (点, 电量) / (点, 免费次数) | Code05 电动车游城市、Code06 飞行路线 |

一句话记法：**Dijkstra 只要求边权非负；把「附加信息」塞进点里，跑的还是 Dijkstra，这就是分层图。** 同一套堆、同一套 `visited`，只是状态的第二维多了一格。

配套 PPT：`算法讲解064【必备】Dijkstra算法、分层图最短路.pptx`。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 网络延迟时间（两个版本：动态建图+普通堆 / 链式前向星+反向索引堆） | LeetCode 743 | [Code01_DijkstraLeetcode.cpp](../cpp/class064/Code01_DijkstraLeetcode.cpp) | LeetCode 函数 `networkDelayTime1/2(times, n, s)`；demo main 读 `n m s` + m 行 `u v w` |
| 单源最短路（标准版） | 洛谷 P4779 | [Code01_DijkstraLuogu.cpp](../cpp/class064/Code01_DijkstraLuogu.cpp) | ACM：多组 `n m s` + m 行 `u v w`，输出 `distance[1..n]`，不可达打印 `2147483647` |
| 最小体力消耗路径 | LeetCode 1631 | [Code02_PathWithMinimumEffort.cpp](../cpp/class064/Code02_PathWithMinimumEffort.cpp) | LeetCode 函数 `minimumEffortPath(heights)`；demo main 读 `n m` + 网格 |
| 水位上升的泳池中游泳 | LeetCode 778 | [Code03_SwimInRisingWater.cpp](../cpp/class064/Code03_SwimInRisingWater.cpp) | LeetCode 函数 `swimInWater(grid)`；demo main 读 `n` + n×n 网格 |
| 获取所有钥匙的最短路径 | LeetCode 864 | [Code04_ShortestPathToGetAllKeys.cpp](../cpp/class064/Code04_ShortestPathToGetAllKeys.cpp) | LeetCode 函数 `shortestPathAllKeys(grid)`；demo main 读 `n` + n 行字符串 |
| 电动车游城市 | LeetCode LCP「DFPeFJ」 | [Code05_VisitCityMinCost.cpp](../cpp/class064/Code05_VisitCityMinCost.cpp) | LeetCode 函数 `electricCarPlan(paths, cnt, start, end, charge)`；demo main 读 `n cnt start end` + n 个 charge + 边数 + 边 |
| 飞行路线（两个版本：语言堆 / 手写堆） | 洛谷 P4568 | [Code06_FlightPath1.cpp](../cpp/class064/Code06_FlightPath1.cpp)、[Code06_FlightPath2.cpp](../cpp/class064/Code06_FlightPath2.cpp) | ACM：多组 `n m k s t` + m 行 `a b c`（双向），输出一个整数 |
| 对拍 / 边界测试 | — | [tests.cpp](../cpp/class064/tests.cpp) | `#define NO_MAIN` 后 include 本集全部 cpp，跑暴力对拍 + 最大规模 |

约定：原 Java 类名一律保留成同名 `struct`；LeetCode 题注释里写明「提交时把 struct 名改成 `Solution`（Code01 是改成 `networkDelayTime`）」，ACM 题写明「改成 `Main`」；每个 cpp 的 `main` 都包在 `#ifndef NO_MAIN` 里，所以既能单独编译成 exe 自测，又能在 `tests.cpp` 里被屏蔽。

---

## 题目1 网络延迟时间（LeetCode 743）

**题目**：`n` 个节点标 1..n，`times[i] = (ui, vi, wi)` 是有向边。从 `s` 发信号，求所有节点都收到信号的最短时间，收不到返回 `-1`。

**思路推导（按原作者代码顺序）**：

这一题给了两份实现，用途不同：`networkDelayTime1` 是「面试写法」，`networkDelayTime2` 是「比赛写法」，两者都是 Dijkstra，区别只在堆和图怎么存。

1. `networkDelayTime1` 每次调用现场建邻接表 `vector<vector<array<int, 2>>> graph(n + 1)`，堆里存 `{点, 源点到这个点的距离}`，比较器只比下标 1。弹出时若 `visited[cur]` 就跳过，否则标记并松弛所有邻居：`distance[to] > distance[cur] + w` 才更新入堆。**核心是「同一个点可能被反复入堆，靠 `visited` 在第一次弹出时定终局」**，因为 Dijkstra 的性质是：堆里最小的那个距离一定是最终答案。
2. `networkDelayTime2` 把「堆里那张记录表」换成了 **反向索引堆**：堆里只存**点编号**，配一个 `where[]` 记录每个点此刻在哪。`where[v]` 有三种值——`-1` 从没进过堆、`-2` 已经弹出（距离已确定）、`>= 0` 正在堆上的下标。于是「更新一个点的距离」变成 `addOrUpdateOrIgnore` 一个函数：已弹出的直接忽略，没进过的插堆，在堆上的改小后**只上浮不下沉**（值只会变小，往下挪没有意义）。这样堆里永远不会有重复点，堆大小严格不超过 `n`。
3. 最后答案取 `distance[1..n]` 的最大值；只要有一个点 `visited == false` 就返回 `-1`。

**状态定义**：点 `v` 与「源点到 `v` 的当前最短距离」`distance[v]`。
**转移**：`distance[to] = min(distance[to], distance[from] + w)`，边权非负。
**复杂度**：`O((n + m) log n)`；建图 `O(n + m)`，每点入堆一次、每条边松弛一次。

关键片段（反向索引堆的三个操作，完整代码见 [Code01_DijkstraLeetcode.cpp](../cpp/class064/Code01_DijkstraLeetcode.cpp)）：

```cpp
static void addOrUpdateOrIgnore(int v, int d) {
    if (where[v] == -1) {                       // 从没进过堆
        distance[v] = d; heapInsert(v);
    } else if (where[v] >= 0 && d < distance[v]) {   // 在堆上且能改小
        distance[v] = d; heapInsert(v);         // 只上浮
    }                                           // where[v] == -2：已定局，忽略
}
```

**易错点**：
- 索引堆 `pop` 之后要把 `where[v]` 置 `-2`，不然同一个点会二次处理。
- `build` 只重置 `1..n`，是因为原 Java 用 `Arrays.fill(head, 1, n + 1, 0)`；`MAXN` 固定，超出 `n` 的部分不影响本题，但 `tests.cpp` 里我确实按「只清用到的范围」去测了。
- 本题边权 `1 <= wi <= 100`，不会出现 0 权边，但 P4779 允许 0 权，模版必须两题通吃。

---

## 题目2 单源最短路（洛谷 P4779）

**题目**：`n` 个点、`m` 条**有向**非负边、源点 `s`，输出 `s` 到每个点的最短路，不可达输出 `2147483647`。

**思路推导（按原作者代码顺序）**：

1. 这题就是 `networkDelayTime2` 的 **ACM 版模版**：静态数组 + 链式前向星 + 反向索引堆，一点没改，只是把「一张图一次」换成「多组数据反复跑」。
2. 链式前向星三件套：`head[u]` 是 `u` 的第一条边下标，`next[i]` 是下一条，`to[i] / weight[i]` 是这条边的终点与权。`cnt` 从 1 开始，所以 `head` 初始化为 0 就天然表示「没有边」，`ei > 0` 是遍历终止条件——**这里的 `0` 是哨兵不是下标**。
3. `build()` 里把 `cnt = 1`、`heapSize = 0`、`distance[1..n] = INT_MAX`、`where[1..n] = -1`、`visited` 一并重置。C++ 的静态数组**不会**像 Java 的 `new int[]` 那样每次清零，这一步是必须的。
4. `main` 用 `while (cin >> C::n)` 支持多组，等价于原 Java 的 `StreamTokenizer` + `while (nextToken != TT_EOF)`；输出 `distance[1]` 后逐个补空格输出。

**状态定义**：`distance[v]`，`where[v] ∈ {-1, -2, >=0}`。
**转移**：同题目1。**复杂度**：`O((n + m) log n)`，`n, m ≤ 2×10^5`。

**易错点**：
- **不可达必须输出 `INT_MAX` 本身**，不是 `-1`。`distance` 初值就是 `INT_MAX`，`dijkstra` 结束后直接输出即可，不要再做转换。
- 模版里 `distance[v] > distance[u] + w` 这种写法，左边不可能溢出（只对已弹出的有限距离做加法），但如果反过来先算 `distance[u] + w` 再比较、而 `distance[u]` 是 `INT_MAX`，C++ 的有符号溢出是 UB，比 Java 回绕更危险。
- `MAXM = 200001` 是**边数**的容量，不是「双向变两倍」的容量——本题是有向图。

---

## 题目3 最小体力消耗路径（LeetCode 1631）

**题目**：`rows × columns` 的高度表，从左上走到右下，四方向移动，路径的代价是**相邻格子高度差绝对值的最大值**，求最小代价。

**思路推导（按原作者代码顺序）**：

1. 这题的「路径代价」不是加法，是 `max`。但它依然能用 Dijkstra：把每条边的权定义成 `|heights 差|`，把「路径长度」定义成「路径上最大边权」，那么 Dijkstra 的松弛从 `dist + w` 换成 `max(dist, w)` 即可。**原因**：`max` 对 `min` 仍然满足最优子结构，且每条边权重非负、`max` 单调不减，所以「先定终局的最小值」这个性质还在。
2. 原作者先判 `1×1` 直接返回 0（没有边，最大值为空集，约定为 0）。然后 `distance[0][0] = 0` 入堆。
3. 堆里存 `{行, 列, 到这里的最大高度差}`，比较器比第三个值。弹出时跳过 `visited`，标记，四个方向 `(x + move[i], y + move[i + 1])`。
4. **终点剪枝**：一弹出 `(n-1, m-1)` 就 `return c`，不用等整个堆清空——因为它是当前堆里最小的，后面的都不可能更小。

**状态定义**：格子 `(x, y)`，`dist[x][y]` = 从起点到它的最小「路径最大高度差」。
**转移**：`nc = max(c, |heights[x][y] - heights[nx][ny]|)`，若 `nc < dist[nx][ny]` 则更新入堆。
**复杂度**：`O(nm log(nm))`。

关键片段（`max` 型松弛，完整代码见 [Code02_PathWithMinimumEffort.cpp](../cpp/class064/Code02_PathWithMinimumEffort.cpp)）：

```cpp
for (int i = 0; i < 4; i++) {
    int nx = x + move[i], ny = y + move[i + 1];
    if (nx < 0 || nx == n || ny < 0 || ny == m || visited[nx][ny]) continue;
    int nc = max(c, abs(heights[x][y] - heights[nx][ny]));
    if (nc < distance[nx][ny]) { distance[nx][ny] = nc; heap.push(...); }
}
```

**易错点**：
- `move[5] = {-1, 0, 1, 0, -1}` 用 `move[i]` 和 `move[i+1]` 取一对，比写四个 `if` 短，但 `i` 和 `i+1` 别写反。
- 别把 `distance` 初值写成 0：这题求最小 `max`，初值必须是「无穷大」，只有起点是 0。
- 这题也可以用「二分答案 + BFS 判断连通」做，`tests.cpp` 里就是用二分版本对拍的——两条路都通。

---

## 题目4 水位上升的泳池中游泳（LeetCode 778）

**题目**：`n × n` 的 `grid[i][j]` 是平台高度，`t` 时刻水位为 `t`；只有水位**同时淹没两个平台**才能通过，从 `(0,0)` 到 `(n-1,n-1)`，求最少时间。

**思路推导（按原作者代码顺序）**：

1. 和题目3是同一个「瓶颈最短路」，只是边权换了个定义：能从 `(x,y)` 走到 `(nx,ny)` 的条件是 `t >= max(grid[x][y], grid[nx][ny])`，也就是说这条边的代价是 `max(grid[x][y], grid[nx][ny])`。
2. 于是转移写成 `nc = max(c, grid[nx][ny])`。为什么不是 `max(c, max(grid[x][y], grid[nx][ny]))`？因为 `c` 已经是能站在 `(x,y)` 上的最小水位，必有 `c >= grid[x][y]`，所以起点那半边已经被 `c` 吃掉了。
3. 弹出终点直接返回 `c`；堆空还没到就是无解（本题保证有解）。
4. 注意跟题目3的差别：题目3的边权是**差值**，可以是从高往低；题目4的边权是**绝对水位**，只升不降。

**状态定义**：`dist[x][y]` = 能到达 `(x,y)` 的最小水位。
**转移**：`nc = max(c, grid[nx][ny])`。**复杂度**：`O(n² log n²)`。

**易错点**：
- 起点自己的高度也要算进答案：`1×1` 时答案是 `grid[0][0]`，不是 0。对拍时我的第一版参考实现（二分 + BFS）就漏了这一条，`1×1` 的用例直接报 `want=0 got=16`，把 BFS 的起点判掉就好了。
- `visited` 判断放在 `max` 之后还是之前无所谓，但必须在入堆前判，避免重复入堆。

---

## 题目5 获取所有钥匙的最短路径（LeetCode 864）

**题目**：网格里 `.` 空、`#` 墙、`@` 起点、小写字母是钥匙、大写字母是锁；没钥匙不能过锁；拿到前 `k` 把钥匙（`1 ≤ k ≤ 6`）的最少步数，拿不到返回 `-1`。

**思路推导（按原作者代码顺序）**：

1. 这题每次移动代价都是 1，理论上普通 BFS 就够，但**不能只用 `(x, y)` 标访问**：同一个格子，拿了 1 把钥匙和拿了 3 把钥匙能走的路完全不同。所以要给每个格子开 `2^k` 层，状态是 `(x, y, 钥匙掩码)`。
2. `key` 是全集掩码：扫一遍网格，遇到 `a..f` 就 `key |= 1 << (字母 - 'a')`。`1 ≤ k ≤ 6` 保证 `1 << k <= 64`。
3. `visited[x][y][s]` 三维；队列数组开 `MAXN * MAXM * 64` 行、3 列（行、列、掩码），用 `l`、`r` 双指针手动当队列——比 `std::queue` 快，也是原作者一贯的写法。
4. 转移时两条门槛：撞墙 `continue`；是锁且 `(s >> (字母 - 'A')) & 1 == 0` 也 `continue`。是钥匙就把那一位并进 `ns`。
5. `ns == key` 就 `return level`，`level` 从 1 开始、每弹完一层加一。
6. `build` 里只把 `visited[..][0..key]` 清掉，而不是清满 64 层——**这是有意为之**：本用例只可能产生 `key` 的子集状态，超过 `key` 的位永远不会被访问。

**状态定义**：`(x, y, s)`，`s` 是已拿钥匙掩码。
**转移**：四方向，判墙、判锁、捡钥匙，`visited` 去重。**复杂度**：`O(nm·2^k)`。

**易错点**：
- 起点 `@` 入队时**没**标 `visited`（原版如此），所以起点可能被邻居再引回来入队一次；不会死循环（第二次弹出时邻居都已访问），但别以为是 bug 就去「修」它。
- 队列容量：`31 × 31 × 64 = 61504` 行，恰好等于 `MAXN*MAXM*(1<<MAXK)`，`30×30 + 6` 把钥匙那是 `900×64 = 57600`，刚好塞得下。再大就爆。
- 成员名 `queue` 与 `std::queue` 同名，类作用域内 `queue[r][0]` 一律指成员数组，`tests.cpp` 里也没冲突；这是实测过的，不用改名。

---

## 题目6 电动车游城市（LeetCode LCP「DFPeFJ」）

**题目**：`N` 个城市 0..N-1，`paths[i] = {A, B, 距离}` 是双向路；满电可跑 `cnt`，每走 1 单位耗 1 电、花 1 时间；初始电量 0，每个城市能充电，`charge[i]` 是每充 1 单位电的时间。求 `start → end` 最少时间。

**思路推导（按原作者代码顺序）**：

1. 光看城市不够：同样的城市，电量 2 和电量 5 能走的路不一样。所以把 **`(城市, 电量)` 当成图上的一个点**——这就是「分层图」，`cnt + 1` 层，每层是一张原图。
2. 两类边：
   - **充电**：`(cur, p) → (cur, p+1)`，代价 `charge[cur]`。这是「层内原地上升一层」，只在 `p < cnt` 时存在。
   - **行驶**：`(cur, p) → (next, p - w)`，代价 `w`。这是「跨层横着走」，只在 `p >= w`（够电）时存在。
3. 起点是 `(start, 0)`，`distance[start][0] = 0`；堆里存 `{城市, 电量, 时间}`，比较器比第三个。
4. 弹出 `cur == end` 就 `return cost`——注意**不管电量是多少**，因为答案只问时间，而 Dijkstra 保证了第一次弹出 `end` 的代价就是最小。
5. 中间加了 `!visited[cur][power + 1]` 之类的预判，是省一次堆操作的小优化，逻辑上 `distance` 的比较已经足够。

**状态定义**：`(city, power)`，`power ∈ [0, cnt]`。
**转移**：充电 `(city, power+1)` 代价 `charge[city]`；行驶 `(next, power-w)` 代价 `w`。
**复杂度**：`O((n·(cnt+1) + m·(cnt+1)) log(n·(cnt+1)))`。

**易错点**：
- 电量维度是 `cnt + 1` 个值（0..cnt），别开成 `cnt`。
- 行驶边是双向的，建图时两个方向都要加；`paths` 里给的是一条无向边。
- 回到起点不算失败，`(start, p)` 也可能被更新；不要特判「回到 start 就跳过」。

---

## 题目7 飞行路线（洛谷 P4568）

**题目**：`n` 个城市 0..n-1，`m` 条**双向**航线带价格，最多可以**免费** `k` 条航线，求 `s → t` 最小花费。

**思路推导（按原作者代码顺序）**：

1. 和题目6完全同构：状态是 `(城市, 已用免费次数)`，`use ∈ [0, k]`，共 `(k+1)` 层。
2. 两类转移：
   - **不免费**：`(v, use)`，代价 `+w`。
   - **免费**：`(v, use+1)`，代价 `+0`，只在 `use < k` 时存在。
3. 所以 `distance[v][use+1] > distance[u][use]` 就更新成 `distance[u][use]`（加 0 就是不加）。
4. 答案取 `distance[t][0..k]` 的最小值；一个都到不了就是 `-1`。
5. 两份实现只差堆：`FlightPath1` 用 `priority_queue<array<int,3>, vector<...>, Cmp>`，`FlightPath2` **手写静态普通堆**（`heap[MAXM*MAXK][3]`、`heapSize`、`push/pop/heapify/swap`）。原作者在注释里解释了为什么手写普通堆而不是反向索引堆：**(点编号, 使用免费路线的次数) 两个参数的组合才是图上的点**，索引堆要把二维压成一维，写出来到处是「这到底是第几个点」的换算，索性用普通堆，反正 `visited` 能挡住重复点。

**状态定义**：`(u, use)`，`use` = 已用掉的免费次数。
**转移**：`distance[v][use] = min(., distance[u][use] + w)`；`distance[v][use+1] = min(., distance[u][use])`。
**复杂度**：`O((n + m)·k·log(n·k))`。

关键片段（两条转移，完整代码见 [Code06_FlightPath1.cpp](../cpp/class064/Code06_FlightPath1.cpp)）：

```cpp
if (use < k && distance[v][use + 1] > distance[u][use]) {   // 这条航线免费
    distance[v][use + 1] = distance[u][use];
    heap.push({ v, use + 1, distance[v][use + 1] });
}
if (distance[v][use] > distance[u][use] + w) {              // 这条航线照付
    distance[v][use] = distance[u][use] + w;
    heap.push({ v, use, distance[v][use] });
}
```

**易错点**：
- `MAXM = 100001` 配的是「每条无向边加两次」，所以输入 `m ≤ 50000` 就用满了；`MAXK = 11` 对应 `k ≤ 10`，`distance[MAXN][MAXK]` 的第二维恰好够。
- 手写堆的 `swap` 不能整体赋值 `int[]`，必须逐元素拷三个 `int`（原 Java 的 `int[] tmp = heap[i]` 是引用交换，照抄会错）。
- `k` 足够大时答案可以是 0——`tests.cpp` 里那个「含 0→4 权 100 的边、k=1」的用例返回 0，正是因为这条最贵的边可以直接免费，不是 bug。

---

## C++ 移植要点

- **静态数组不复位**：Java 的 `new int[n]` 每次都清零，C++ 的 `static` 数组跨调用保留旧值，所以每个 `build()` 必须显式重置 `cnt / heapSize / head[..] / distance[..] / visited[..] / where[..]`。这是本集 8 个文件里最容易出错的地方。
- **`int` 溢出是 UB**：Java 的 `Integer.MAX_VALUE + w` 会回绕成负数（有确定行为，虽然错）；C++ 的有符号溢出是未定义行为。所有松弛都写成 `distance[v] > distance[u] + w`，保证加法左边是已确定的有限值。
- **类作用域可以遮蔽 std**：成员名 `queue`、`move`、`distance`、`next`、`swap` 在 C++ 类作用域内都会遮蔽同名 `std` 符号，`swap(0, --heapSize)` 也能正确解析到成员 `swap`。实测 8 个 cpp `-Wall` 零警告，所以原样保留，没改名。
- **`PriorityQueue` → `priority_queue` + 比较器**：Java 的 lambda `(a, b) -> a[1] - b[1]` 要翻成嵌套 `struct Cmp { bool operator()(const array<int,2>&, ...) const { return a[1] > b[1]; } }`，注意 C++ 的比较器是「大于」表示小根堆。
- **`char[][]` → `vector<string>`**：`grid[i][j]` 的写法完全不变，`grid.assign(g.begin(), g.end())` 一次拷贝。
- **`StreamTokenizer` → 关同步的 `cin`**：`ios::sync_with_stdio(false); cin.tie(nullptr);` + `while (cin >> n)` 就能吃到「多组数据直到 EOF」。
- **链式前向星容量**：`addEdge` 一条无向边写两次，`MAXM` 必须容下「有向边总条数」。本集 Code01Luogu 的 `MAXM = 200001` 对应有向边 `m`；Code06 的 `MAXM = 100001` 对应无向边 `m ≤ 50000`。写边界测试时超了会直接踩坏 `next[]`——我第一版把 6099 条边塞进 Code01_DijkstraLeetcode 的 `MAXM = 6001`，`networkDelayTime2` 当场返回 `-1`，查了半天才发现是容量问题。
- **`max` 型 Dijkstra 的初值**：不能沿用「加法型」的 0 或 1，必须是「无穷大」，只有起点是 0；终点判断用「弹出即返回」，不要等堆空。

## 正确性验证

全部验证都在 [tests.cpp](../cpp/class064/tests.cpp) 里，`#define NO_MAIN` 后 include 本集 8 个 cpp：

| 被测文件 | 参考实现 | 用例 |
| --- | --- | --- |
| Code01_DijkstraLeetcode | 独立 `floydAll`（小图） + 独立堆 Dijkstra（大图） | 400 组随机小图（n ≤ 8，含 s 不可达）；边界 n=100、5999 条边 |
| Code01_DijkstraLuogu | 独立 `floydAll` + 独立堆 Dijkstra | 400 组随机小图（含 0 权边，逐个点比 `INT_MAX`）；纯链 n=10^5 比 `dist[i]=i-1`；随机稠密图 n=10^5、m=200000 逐点比对；单点 n=1 |
| Code02 | 二分答案 + BFS | 400 组随机网格 + 官方样例 + 100×100 随机高度 + 100×100 全平（必须为 0） |
| Code03 | 二分答案 + BFS（起点也要淹） | 400 组随机网格 + 官方样例 + n=50 的随机排列（0..2499） |
| Code04 | 独立三维 BFS | 3 个官方样例 + 600 组随机 1..2 把钥匙的网格 + 30×30 六把钥匙 + 全墙无解 |
| Code05 | 分层 Bellman-Ford + 独立扁平 Dijkstra | 400 组随机小图 + n=100、cnt=100、300 条路的大图 + `start == end` |
| Code06_FlightPath1/2 | 分层 Bellman-Ford + 独立扁平 Dijkstra + 两版互拍 | 400 组随机小图（k=0..3、含 s==t、含不可达）+ n=10^4、m=50000、k=10 的大图 |

实测结果（`w64devkit` 的 g++ 16.2.0，`-std=c++17 -O2 -Wall`）：8 个 cpp 逐个编译 exit=0、零 warning；`tests.cpp` 编译 zero warning，运行输出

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

耗时约 1.2 秒。另外单独用官方样例冒烟过：P4779 样例输出 `0 2 4 3`、LC743 两版都是 `1`、LC1631 是 `2`、LC778 是 `3`、LC864 是 `8`。

## 本集小结

1. **Dijkstra 的全部前提只有一条：边权非负。** 剩下的都是工程问题——堆怎么写（普通堆 / 反向索引堆）、图怎么存（邻接表 / 链式前向星）。
2. **反向索引堆的价值是「堆里没有重复点」**，`where[]` 的三态 `-1 / -2 / >=0` 是它的灵魂；代价是所有更新都要走 `addOrUpdateOrIgnore`。
3. **分层图 = 把附加信息塞进点里**。电量、免费次数、钥匙掩码，都是「同一张原图复制若干层，层间加边」，跑的还是同一个 Dijkstra / BFS，只是 `distance` 多一维。
4. **瓶颈最短路**（最大边权最小）把松弛的 `+` 换成 `max` 就成立，因为 `max` 也是单调的；LC1631 和 LC778 是同一个模版换边权定义。
5. **终点弹出即返回**到处都能用，但前提是「弹出时的代价已经是最终代价」——Dijkstra 和 BFS 都满足，所以题目3/5/6/7 全用了。
6. 写边界测试前先算清楚数组容量：`MAXM` 是按**有向边**算的，无向图要 ×2；本集两次踩坑（6099 条边塞 `MAXM=6001`、随机长边破坏「纯链距离」假设）都是这么来的。