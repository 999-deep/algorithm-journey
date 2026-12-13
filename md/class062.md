# 062【必备】宽度优先遍历及其扩展

> 视频：[算法讲解062（B站 · 左程云）](https://www.bilibili.com/video/BV1Dw411w7P5)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 建图、拓扑、最小生成树、BFS/最短路，机试和蓝桥都考

**本集解决什么**：BFS 的骨架只有一句「按层扩、先到先得」，真正决定它是哪一类算法的是三样东西——**源点有几个、每步代价是不是都一样、扩出来的是状态还是格子**。PPT 第 1 页把这节课拆成四块：单源/多源基本过程、01BFS、与优先级队列结合、与深度优先遍历结合生成路径。下面六题正好一题一块：地图分析（多源）、贴纸拼词（状态图）、移除障碍物与有效路径（01BFS，代价记的方向不同）、接雨水 II（堆版 BFS）、单词接龙 II（BFS 建图 + DFS 收路径）。

**先学什么**：PPT 第 1 页原话是「前置知识: 会使用队列、双端队列、优先级队列（堆）；讲解036-二叉树上的宽度优先遍历；讲解038-经典递归过程解析；讲解059~讲解065都是【必备】课程有关图的内容，建议从头开始学习」。对应本仓库 [036 二叉树高频题目-上-不含树型dp](../notes/class036.html)、[038 常见经典递归过程解析](../notes/class038.html)、[059 建图、链式前向星、拓扑排序](../notes/class059.html)。这里真正用到的只有队列/双端队列/小根堆三件工具，以及「递归回溯」这个老动作（Code06）。

## 题目目录

- [地图分析：多源 BFS（LC 1162）](#p1)
- [贴纸拼词：状态图 BFS（LC 691）](#p2)
- [移除障碍物：0-1 BFS（LC 2290）](#p3)
- [至少一条有效路径的最小代价：0-1 BFS（LC 1368）](#p4)
- [接雨水 II：小根堆 BFS（LC 407）](#p5)
- [单词接龙 II：BFS 建图 + DFS 收路径（LC 126）](#p6)

**文件**：本集 6 组 Code、6 个实现文件——[Code01_AsFarFromLandAsPossible.cpp](../cpp/class062/Code01_AsFarFromLandAsPossible.cpp)、[Code02_StickersToSpellWord.cpp](../cpp/class062/Code02_StickersToSpellWord.cpp)、[Code03_MinimumObstacleRemovalToReachCorner.cpp](../cpp/class062/Code03_MinimumObstacleRemovalToReachCorner.cpp)、[Code04_MinimumCostToMakeAtLeastOneValidPath.cpp](../cpp/class062/Code04_MinimumCostToMakeAtLeastOneValidPath.cpp)、[Code05_TrappingRainWaterII.cpp](../cpp/class062/Code05_TrappingRainWaterII.cpp)、[Code06_WordLadderII.cpp](../cpp/class062/Code06_WordLadderII.cpp)；对拍在 [tests.cpp](../cpp/class062/tests.cpp)。

---

## 一、Code01：地图分析（多源 BFS，LC 1162）

**题目**：`n × n` 的 `grid`，`1` 是陆地、`0` 是海洋，求「到最近陆地的曼哈顿距离」最大的那个海洋格子的距离；全是陆地或全是海洋返回 `-1`。原题链接 [LC 1162](https://leetcode.cn/problems/as-far-from-land-as-possible/)。

**关键观察**：对每个海洋格子单独做一次 BFS 是 `O((nm)²)`；反过来看——距离的定义对**所有**陆地一视同仁，那就把**全部陆地同时压进队列**当作第 0 层，BFS 第 `k` 层扩到的格子，其最近陆地距离恰好是 `k`。多源 BFS = 把超级源点拆成多个起点，一次遍历同时算完所有源的最短路。

**状态与不变量**：

- `visited[i][j]`：该格已被某层覆盖，兼作「距离已确定」；陆地在入队时即置 `true`。
- `queue` 里同一时刻最多装 `n·m` 个格子，`l/r` 是手写队列的头尾。
- 不变量：进入第 `k` 层循环时，队列里只剩距离为 `k-1` 的格子。

**关键一步**：`level` 从 0 起、每层先 `level++`，循环结束返回 `level - 1`。

```cpp
int level = 0;
while (l < r) {
    level++;
    int size = r - l;          // 必须先把本层长度定下来，层内再入队的属于下一层
    for (int k = 0; k < size; k++) { /* 弹出并扩展 */ }
}
return level - 1;
```

**边界与易错**：

- 只有陆地（`seas == 0`）或只有海洋（`seas == n*m`）返回 `-1`，这一步在 BFS 前就要判，否则 level 会算出一个假的答案。
- `size = r - l` 必须写在 `for` 之前；写成 `for (k = 0; k < r - l; k++)` 会边扩边算，一层被拉成多层。
- `visited` 是静态数组，每轮必须按 `grid` 重新赋值 `true/false`，不能只置 `true`——上一组数据的陆地点会残留。
- 100×100 时最远距离 198，`queue` 要开 `101×101` 行。

**自测**：`[[1,0,1],[0,0,0],[1,0,1]]` 应输出 `2`；全陆地 `2×2` 应输出 `-1`。（本次均已运行。）

**复杂度**：时间 `O(nm)`（每格入队一次），空间 `O(nm)`。

---

## 二、Code02：贴纸拼词（状态图 BFS，LC 691）

**题目**：`stickers` 里每种贴纸无限张，每张可切成任意字母重排，求拼出 `target` 的最少贴纸数，拼不出返回 `-1`。原题链接 [LC 691](https://leetcode.cn/problems/stickers-to-spell-word/)。

**关键观察**：别把「拼」当成逐字母决策——把**还没拼出来的字母集合**当成一个状态：`target` 的字符顺序无关紧要，排序后就是一个状态；用掉一张贴纸 = 从状态里减掉若干字符，得到下一个状态。于是题目变成「在状态图上从 `target` 走到空串的最少步数」，边权全是 1，BFS 第一次到达空串就是答案。

**为什么按这个思路演进（而不是 DP）**：状态无环（每步至少消掉一个字符），BFS 的「首次到达即最短」直接成立，不需要枚举什么；换成记忆化 DP 也能做（`tests.cpp` 的暴力就是记忆化），但 BFS 更贴近「层数 = 贴纸张数」这个直觉，也好写。

**关键一步**：按首字母分桶。任何一次有效转移都必须消掉 `cur` 的首字母（不消它，这步就白做，深度只会更大），所以只需枚举「含这个字母」的贴纸：

```cpp
for (const string& s : graph[cur[0] - 'a']) {
    string nxt = next(cur, s);
    if (nxt.empty()) return level;              // 当前层就是答案
    else if (!visited.count(nxt)) { visited.insert(nxt); queue.push_back(nxt); }
}
```

`next(t, s)` 是两个**已升序**串的归并双指针：`t[i] < s[j]` 留下 `t[i]`，`>` 跳过 `s[j]`，`==` 两边同时吃掉。

**边界与易错**：

- 新串必须先排序再当状态，否则同一个「剩余字母集合」会分裂成几十种排列，状态爆炸。
- 同一张贴纸可能有重复字母（`"abcabc"`），入桶时要 `i == 0 || str[i] != str[i-1]` 去重，同一桶里同一张贴纸只放一次。
- `graph` 与 `visited` 每组数据前必须 `clear()`（LeetCode 会连调）。
- `level` 从 **1** 开始，因为第一次成功转移就用掉了第 1 张贴纸。
- C++ 版把原 Java 的 `String queue[MAXN]`（`MAXN = 401`）换成 `vector<string>`：常用词测试分布无法推出固定的 400 状态上限。动态队列按实际访问状态扩容。

**自测**：`stickers = ["with","example","science"], target = "thehat"` 应输出 `3`（本次已运行）。

**复杂度**：目标词长为 `T`，贴纸数为 `N`，贴纸最大长度为 `L`。若目标词中第 i 种字母出现 `c_i` 次，剩余状态数 `S ≤ ∏(c_i + 1) ≤ 2^T`。每个状态最多尝试 `N` 张贴纸，每次双指针消去字母耗时 `O(T + L)`，BFS 部分时间为 `O(S × N × (T + L))`（哈希按期望计）。

---

## 三、Code03：移除障碍物（0-1 BFS，LC 2290）

**题目**：`m × n` 的 `grid`，`0` 空格子、`1` 可移除障碍物，求从 `(0,0)` 走到 `(m-1,n-1)` 最少移除几个障碍物。原题链接 [LC 2290](https://leetcode.cn/problems/minimum-obstacle-removal-to-reach-corner/)。

**关键观察**：把「移除障碍物个数」当成路径长度，每条边权只有 `0`（走进空格）和 `1`（走进障碍物）。**边权只有 0/1 时不需要堆**：用双端队列，权 0 的边把新状态压队头，权 1 的压队尾，队列里的距离值就始终单调不减，出队即最终答案——这就是 0-1 BFS，也叫双端队列 BFS。

**状态与不变量**：`distance[x][y]` = 从起点到该格的最少移除数；不变量是「队首的 `distance` 是当前队列最小值」，所以弹出 `(m-1,n-1)` 的那一刻可以立刻返回。

**关键一步**：代价记在**进入的格子**上：

```cpp
if (distance[x][y] + grid[nx][ny] < distance[nx][ny]) {   // 进入 nx,ny 的代价
    distance[nx][ny] = distance[x][y] + grid[nx][ny];
    grid[nx][ny] == 0 ? dq.push_front({nx, ny}) : dq.push_back({nx, ny});
}
```

**边界与易错**：

- 判重用**松弛**（`< distance[nx][ny]`）而不是 `visited`：0-1 BFS 里一个点可能被以更小的距离二次入队，标 `visited` 会错过更优路径。
- 起点 `(0,0)` 的代价是 `0`（`grid[0][0]` 是出发格，不需要移除），`distance[0][0] = 0` 手动给。
- 到终点要在**弹出时**判，而不是在入队时判——入队时它的 `distance` 还不是最小值。
- `distance` 初始化 `INT_MAX`；`distance[x][y] + grid[nx][ny]` 不会溢出，因为出队的 `distance[x][y]` 都是真实值。

**自测**：`[[0,1,1],[1,1,0],[1,1,0]]` 应输出 `2`；`[[0,1,0,0,0],[0,1,0,1,0],[0,0,0,1,0]]` 应输出 `0`。（本次均已运行。）

**复杂度**：时间 `O(mn)`（每点最多松弛常数次），空间 `O(mn)`。

---

## 四、Code04：至少一条有效路径的最小代价（0-1 BFS，LC 1368）

**题目**：`grid[i][j] ∈ {1,2,3,4}` 表示该格箭头指向右/左/下/上；花 `1` 可把一个格子的方向改成任意方向（每格只改一次）。求让 `(0,0) → (m-1,n-1)` 存在有效路径的最小代价。原题链接 [LC 1368](https://leetcode.cn/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/)。

**关键观察**：结构和上一题完全一样，只是「代价」换了个含义：从一个格子往某个方向走，方向与该格箭头一致代价 `0`，不一致说明得改它，代价 `1`。于是又是 0-1 BFS。

**关键一步**：注意代价记在**出发的格子**上——要和上一题对比着记：

```cpp
for (int i = 1; i <= 4; i++) {
    int weight = grid[x][y] != i ? 1 : 0;     // 改的是「当前格」的方向
    ...
    weight == 0 ? q.push_front({nx, ny}) : q.push_back({nx, ny});
}
```

方向编号直接当 `move` 表的下标：`1→(0,1)`、`2→(0,-1)`、`3→(1,0)`、`4→(-1,0)`，`move[0]` 留空，循环从 1 开始。

**边界与易错**：

- 方向编号和 `move` 表**必须对齐**：写反一个方向，0 代价的边就通向了错误邻居，答案会偏大。
- 一个格子的方向只影响「离开它」的边，改它不会影响「进入它」——所以权重取自 `grid[x][y]`，不是 `grid[nx][ny]`。
- 箭头可能指向网格外，`nx/ny` 越界直接跳过。
- 其余与 Code03 相同：松弛判重、弹出终点即返回。

**自测**：`[[1,1,1,1],[2,2,2,2],[1,1,1,1],[2,2,2,2]]` 应输出 `3`；`[[1,2],[4,3]]` 应输出 `1`。（本次均已运行。）

**复杂度**：时间 `O(mn)`，空间 `O(mn)`。

---

## 五、Code05：接雨水 II（小根堆 BFS，LC 407）

**题目**：`m × n` 非负高度矩阵，求这个二维地形最多能接多少体积雨水。原题链接 [LC 407](https://leetcode.cn/problems/trapping-rain-water-ii/)。

**关键观察**：一维接雨水看的是「左右最高」；二维里决定一个格子能装多高水位的，是「从该格走出去、沿任意路径的**最大高度**的最小值」——木桶原理：水只能从最矮的那个缺口流走。所以从**边界**开始向内扩：边界格子的水位就是它自己的高度，每次从堆里取**当前水位最低**的格子往外扩，邻格水位 = `max(邻格高度, 当前水位)`。堆保证「水位低的先扩」，相当于一次多源的 Dijkstra。

**为什么这一版就够（不用再演进）**：可以把它理解成「在 `max` 上做最短路」的 Dijkstra——`distance[v] = min over paths max(height)`，这个松弛对 `max` 满足结合律，所以小根堆直接可用，不需要别的版本。

**关键一步**：

```cpp
ans += w - height[r][c];                                  // 这一格上方存下的水量
heap.push({ max(height[nr][nc], w), nr, nc });            // 水位只能被地形顶高
```

**边界与易错**：

- 边界格子**全部**入堆并置 `visited = true`（它们的水位就是自身高度，且不能存水）。
- 水位是 `max` 不是 `min`：写成 `min` 等于让水从地形下方渗走，答案会变成负数或 0。
- `ans += w - height[r][c]`，展开时 `w ≥ height[r][c]` 恒成立，不用取 `max(0, ...)`。
- `n < 3 || m < 3` 时没有内部格子，堆里只有边界，答案自然是 0。
- **移植坑**：Java 的元组是 `{行, 列, 水位}`，按 `a[2] - b[2]` 排序；C++ 要把水位挪到第 0 位写成 `tuple<int,int,int>{w, r, c}` 才能配 `greater<>`。照抄 Java 顺序会变成按行号的堆。

**自测**：`[[1,4,3,1,3,2],[3,2,1,3,2,4],[2,3,3,2,3,1]]` 应输出 `4`（本次已运行）。

**复杂度**：时间 `O(mn log(mn))`，空间 `O(mn)`。

---

## 六、Code06：单词接龙 II（LC 126）

**题目**：`beginWord`、`endWord`、`wordList`，每次只改一个字母且中间词必须在字典里，求**所有**最短转换序列。注意 `beginWord` 不必在字典里；没有路径返回空列表。原题链接 [LC 126](https://leetcode.cn/problems/word-ladder-ii/)。

**关键观察**：要「所有最短路」，就不能只记距离——得让 BFS 把**最短路图的边**留下来，最后在图上 DFS 收路径。做法是分层 BFS + 反向图：

1. `dict` 兼作「尚未访问集合」。每层开始先 `dict.removeAll(curLevel)`，本层词全部从字典里删掉。
2. 本层每个词换每一位成 `a~z` 去字典里查，命中就 `graph[str].push_back(word)`（**反向边**：`str` 由 `word` 一步变来）并入 `nextLevel`。
3. 某层出现过 `endWord` 就 `find = true`，但**仍然把这一层扩完**才返回——同层别的词也可能连到 `endWord`，漏了就少路径。
4. DFS 从 `endWord` 沿反向边倒着走到 `beginWord`，`addFirst` 保证输出正序。

**为什么这样保证「最短」且「不重不漏」**：`dict` 里的词一旦被某层删掉，就再也不会被更深的层访问到，所以每个词只归入**最浅**的那一层，`graph` 中的边全部连接相邻两层——任一路径长度都等于层数，自然最短；而所有相邻层之间的一步变换都被枚举到了，所以所有最短路都在图里。

**关键一步**：

```cpp
for (const string& word : curLevel) { dict.erase(word); }   // 先删整层
for (const string& word : curLevel) { /* 逐位换成 a~z，命中的连反向边 */ }
if (find) return true;
else { swap(curLevel, nextLevel); nextLevel.clear(); }       // 换层，清空的复用
```

**边界与易错**：

- 一定要**先删本层再扩展**。边删边扩会让同层词互相连边（`graph` 里出现同层边），路径长度就乱了。
- 改一个字符时要排除「改出自己」：`str != word`。
- `swap` 后清的是**新的** `nextLevel`（也就是旧的 `curLevel`），这个顺序反了会死循环。
- `findLadders` 开头必须 `build()` 清空 `dict/graph/ans/curLevel/nextLevel`，静态容器在 LeetCode 多组用例间会残留。
- `find = true` 时**不能**把 `endWord` 放进 `nextLevel` 继续扩展——它是终点层，只用来收集路径（本实现里 `endWord` 虽被 `nextLevel.insert`，但因为 `find` 立刻返回，不会真的再扩一轮，属于「写对了但很险」的地方）。
- 输出规模自身是指数级的，复杂度分析只针对建图：`O(26 · L · N)`，`L` 为单词长度、`N` 为字典大小。

**自测**：`begin = "hit", end = "cog", wordList = ["hot","dot","dog","lot","log","cog"]` 应输出 2 条路径 `hit hot dot dog cog` / `hit hot lot log cog`（本次已运行）。

**复杂度**：建图 `O(26·L·N)`；收集路径与输出条数成正比。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `HashSet/HashMap` | → `unordered_set/unordered_map`；`graph.putIfAbsent` 在 C++ 里靠 `graph[str]` 自动建桶，但**判存在**仍要 `count()`，否则 `dfs` 里会误建空桶 |
| `ArrayDeque<int[]>` | → `deque<pair<int,int>>`，`addFirst/pollFirst` → `push_front/pop_front`，`addLast` → `push_back` |
| `PriorityQueue<int[]>` | → `priority_queue<tuple<int,int,int>, vector<...>, greater<>>`；**元组字段顺序要翻成 `{权值, 坐标}`**，照抄 Java 的 `{坐标, 权值}` 会变成按坐标排 |
| `String.valueOf(char[])` | → 直接构造 `std::string`；`charAt` → `[]`，`toCharArray` 不需要，`string` 本身可写 |
| `LinkedList.addFirst/removeFirst` | → `list<string>` 的 `push_front/pop_front`（`list` 才有前端 O(1)） |
| `static {}` 代码块 | → 首次调用时 `graph.assign(26, ...)` 兜底 |
| `String[] queue = new String[MAXN]` | → `vector<string>` 动态扩容，可随状态数扩容 |
| `int[][] distance` 双重循环填 `MAX_VALUE` | → `vector<vector<int>>(m, vector<int>(n, INT_MAX))` 一步到位 |
| 静态成员 | `public static int[] move` → `inline static int move[5]`（`tests.cpp` 同时 include 六个 cpp，非 `inline` 会重复定义） |
| 没有 `main` 的题 | 提交 LeetCode 时结构体名改 `Solution`，`tests.cpp` 用 `#ifndef NO_MAIN` 包住 `main` 才不冲突 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++ -std=c++17 -O2 -Wall`，6 个实现 + `tests.cpp` 全部 0 error、0 warning。
- `tests.cpp` 本次实跑：输出六个模块标题 `[Code01] 地图分析` … `[Code06] 单词接龙 II` 与 `all pass`。对拍口径：
  1. Code01 vs 逐格暴力曼哈顿；边界含 100×100 单点陆地（答案 198）、全陆地/全海洋（-1）、棋盘（1）；
  2. Code02 vs 记忆化 DP（`next` 用「计数相减」独立实现）；边界含 15 个全不同字符、单张贴纸覆盖全串；
  3. Code03 vs 堆 Dijkstra；
  4. Code04 vs 堆 Dijkstra；
  5. Code05 vs 极小极大不动点松弛；
  6. Code06 vs 距离 BFS + 枚举最短路。
- 手工实跑（真输出）：
  - LC1162 `[[1,0,1],[0,0,0],[1,0,1]]` → `2`；全陆地 → `-1`；
  - LC691 `["with","example","science"]` / `"thehat"` → `3`；
  - LC2290 `[[0,1,1],[1,1,0],[1,1,0]]` → `2`；第二组样例 → `0`；
  - LC1368 第一组样例 → `3`；`[[1,2],[4,3]]` → `1`；
  - LC407 官方样例 → `4`；
  - LC126 官方样例 → 输出 `2`，路径 `hit hot dot dog cog` / `hit hot lot log cog`。
- 未改 `cpp/`，六题移植无阻塞问题。


</details>
