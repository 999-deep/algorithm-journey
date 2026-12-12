# 062【必备】宽度优先遍历及其扩展

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 建图、拓扑、最小生成树、BFS/最短路，机试和蓝桥都考

本集一条主线：**BFS 不只是「边权全为 1 的最短路」**，把边权、源点、建图方式换一换，就长出五种变体。这一集正好把这五种全摆出来：

| 变体 | 边权 / 源点 | 数据结构 | 本集题目 |
| --- | --- | --- | --- |
| 多源 BFS | 全 1，多个源点 | 普通队列 | Code01 地图分析 |
| 状态图 BFS | 全 1，状态是字符串 | 普通队列 + 哈希表 | Code02 贴纸拼词 |
| 0-1 BFS | 只有 0 和 1 | 双端队列 | Code03、Code04 |
| 堆优化（Dijkstra 思想） | 任意非负 | 小根堆 | Code05 接雨水 II |
| 分层 BFS + 反向图 | 全 1，但要**枚举所有**最短路 | 队列 + 反向图 + DFS | Code06 单词接龙 II |

配套 PPT：`算法讲解062【必备】宽度优先遍历及其扩展.pptx`。

一句话记法：**边权全 1 用队；边权只有 0/1 用双端队；边权任意非负用小根堆；要枚举全部最短路就得先分层建图再 DFS。**

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 地图分析 | LeetCode 1162 | [Code01_AsFarFromLandAsPossible.cpp](../cpp/class062/Code01_AsFarFromLandAsPossible.cpp) | LeetCode 函数 `maxDistance(grid)`；demo main 读 `n m` + 网格 |
| 贴纸拼词 | LeetCode 691 | [Code02_StickersToSpellWord.cpp](../cpp/class062/Code02_StickersToSpellWord.cpp) | LeetCode 函数 `minStickers(stickers, target)`；demo main 读 `n` + n 个单词 + target |
| 到达角落需要移除障碍物的最小数目 | LeetCode 2290 | [Code03_MinimumObstacleRemovalToReachCorner.cpp](../cpp/class062/Code03_MinimumObstacleRemovalToReachCorner.cpp) | LeetCode 函数 `minimumObstacles(grid)`；demo main 读 `m n` + 网格 |
| 使网格图至少有一条有效路径的最小代价 | LeetCode 1368 | [Code04_MinimumCostToMakeAtLeastOneValidPath.cpp](../cpp/class062/Code04_MinimumCostToMakeAtLeastOneValidPath.cpp) | LeetCode 函数 `minCost(grid)`；demo main 读 `m n` + 网格 |
| 接雨水 II | LeetCode 407 | [Code05_TrappingRainWaterII.cpp](../cpp/class062/Code05_TrappingRainWaterII.cpp) | LeetCode 函数 `trapRainWater(height)`；demo main 读 `m n` + 高度矩阵 |
| 单词接龙 II | LeetCode 126 | [Code06_WordLadderII.cpp](../cpp/class062/Code06_WordLadderII.cpp) | LeetCode 函数 `findLadders(beginWord, endWord, wordList)`；demo main 读 `n` + n 个单词 + 起止词 |
| 对拍 / 边界测试 | — | [tests.cpp](../cpp/class062/tests.cpp) | `#define NO_MAIN` 后 include 本集全部 cpp |

六题原 Java 都只有 LeetCode 方法、没有 `main`，所以每个 cpp 都按同一套约定处理：保留原类名成 `struct`，提交时改名 `Solution`；文件末尾补一个 `#ifndef NO_MAIN` 包住的 ACM 风格 demo main，既能单独编译成 exe，也能被 `tests.cpp` 用 `NO_MAIN` 屏蔽。

---

## 题目1 地图分析

**题目**：`n x m` 的网格，`1` 是陆地、`0` 是海洋。找出一个**海洋**格子，使「它到最近陆地的曼哈顿距离」最大，返回这个最大距离；全是陆地或全是海洋返回 `-1`。

**思路推导（按原作者代码顺序）**：

如果对每个海洋格子单独做一次 BFS 求最近陆地，是 `O((nm)^2)`。反过来想：**距离所有陆地的最近距离**，等价于「从所有陆地同时出发，第几层能扩到这个格子」。于是把 BFS 的「一个源点」换成「所有陆地一起当第 0 层」——这就是多源 BFS。

原作者的四步，顺序不能颠倒：

1. 双重循环里：遇到 `1` 就 `visited[i][j] = true` 并入队；遇到 `0` 就 `visited[i][j] = false`，同时 `seas++`。**`visited` 只在这一处初始化**，因为它是静态数组，多次调用之间必须每个格子都重置一遍（这一步顺手做了）。
2. 特判：`seas == 0`（全陆地）或 `seas == n * m`（全海洋）直接返回 `-1`——题面要求的两种退化情况。
3. 整层弹出：`level++` 之后取 `size = r - l`，这一层的 `size` 个点全部弹出、四个方向扩下一层。写成「整层」而不是「一个个弹」，是因为答案要的是层数而不是单点距离。
4. 返回 `level - 1`。注意 `level` 的初值是 0，而第一轮 `while` 里先 `level++` 再扩，所以最后一层扩完 `level` 多算了 1——减掉。以 `3x3` 只有中心一块陆地为例：中心是第 0 层，四个邻居第 1 层，四个角第 2 层，循环里 `level` 会走到 3，返回 2，正好是角上到中心的曼哈顿距离。

**状态定义**：`(x, y)` 与「它到最近陆地的曼哈顿距离」`level`。
**转移**：`(x, y)` 四个方向 `(x + move[i], y + move[i + 1])`，`i = 0..3`，越界或已访问则跳过，否则标访问、入队。
**复杂度**：每个格子入队出队一次，`O(nm)` 时间、`O(nm)` 空间（`queue` 开 `MAXN * MAXM`）。

关键片段（`level` 的算法，完整代码见 [Code01_AsFarFromLandAsPossible.cpp](../cpp/class062/Code01_AsFarFromLandAsPossible.cpp)）：

```cpp
int level = 0;
while (l < r) {
    level++;
    int size = r - l;
    for (int k = 0; k < size; k++) { /* 弹出本层、扩四方向 */ }
}
return level - 1;
```

**易错点**：
- `move` 数组写成 `{-1, 0, 1, 0, -1}`，用 `move[i] / move[i + 1]` 取一对，比写四个 `if` 短，也不会漏方向；注释里原作者的坐标推演要跟着看一遍，否则 `i` 和 `i + 1` 容易写反。
- 千万别返回 `level`：多算了一层。
- 空网格（`n == 0`）会崩在 `grid[0]`，但题面 `n >= 1`，不额外处理。

---

## 题目2 贴纸拼词

**题目**：`n` 种贴纸，每种无限张，每张可以剪成单个字母任意排列；给 `target`，求拼出它的最少贴纸数，拼不出返回 `-1`。

**思路推导（按原作者代码顺序）**：

这题的关键不是 BFS 本身，而是**状态怎么设计**。贴纸字母可以任意重排，所以「还差哪些字母」只跟**每种字母剩几个**有关，跟顺序无关。于是把状态压成一个**升序字符串**：`"aab"` 表示还差 2 个 `a`、1 个 `b`。这样同一个多重集只有一种写法，可以直接丢进 `HashSet` 去重。

BFS 从 `target` 出发**倒着拼**：每次用一张贴纸，把状态里这张贴纸能覆盖的字符消掉，状态串变短；消成空串就拼完了，此时层数就是贴纸数。为什么倒着做？因为正向「从空串开始加字母」的状态空间会爆（不知道加多少、加到哪），而倒着做每次状态严格变短，天然收敛。

原作者的三个部件：

1. `sort(str)`：贴纸和 `target` 都排成升序。只有两边都有序，`next()` 才能用双指针一次扫完。
2. `graph`：**按首字母分桶**。`graph[c]` 里放「包含字母 c」的所有（已排序）贴纸。扩展状态 `cur` 时只从 `graph[cur[0] - 'a']` 里取贴纸——因为一个最优解里，覆盖当前剩余最小字母的那张贴纸可以挪到第一步用（贴纸无限且顺序无关），所以只考虑「能覆盖 `cur[0]` 的贴纸」不会丢最优解，反而砍掉了大量无效扩展。
3. `next(t, s)`：`t`、`s` 都升序，双指针归并式扫描，`t[i] > s[j]` 说明 `s[j]` 这个字母在 `t` 里用不上、`j++`；相等则两边同时前进（消耗掉）；`t[i] < s[j]` 说明 `s` 里已经没有能匹配 `t[i]` 的字母了，`t[i]` 必须留下。

**状态定义**：升序串 `t` = 还没拼出来的字符多重集；`visited` 记录到过哪些状态。
**转移**：`t --(贴纸 s)--> next(t, s)`，边权 1（用掉一张贴纸）。
**终止**：`next` 返回空串，返回当前 `level`；队列空了还没到，返回 `-1`。
**复杂度**：设状态数 `S`（题面保证所有单词来自 1000 个常用词、`target` 是两个随机单词的拼接，`S` 不会超过 400），每状态枚举贴纸、每张贴纸扫一遍串，约 `O(S · n · L)`。

关键片段（`level` 从 1 开始，命中即返回，完整代码见 [Code02_StickersToSpellWord.cpp](../cpp/class062/Code02_StickersToSpellWord.cpp)）：

```cpp
int level = 1;
while (l < r) {
    int size = r - l;
    for (int i = 0; i < size; i++) {
        string cur = queue[l++];
        for (const string& s : graph[cur[0] - 'a']) {
            string nxt = next(cur, s);
            if (nxt.empty()) return level;
            else if (!visited.count(nxt)) { visited.insert(nxt); queue.push_back(nxt); }
        }
    }
    level++;
}
```

**易错点**：
- `cur[0]` 的取值：队列里的状态一定非空（空串在入队前就已经 `return` 了），所以 `cur[0]` 不会越界。
- 原版 `queue` 是定长 `String[MAXN]`（`MAXN = 401`），靠题面约定保证状态数不超。C++ 这边换成了 `vector`（语义一样，但状态数变多时不会写越界）——这是移植时唯一动过的地方，算法逻辑没改。
- `level` 初值是 1 而不是 0，因为「用第一张贴纸」就计 1 张，跟 Code01 的层数口径不同，别混。

---

## 题目3 到达角落需要移除障碍物的最小数目

**题目**：`m x n` 网格，`0` 空格子、`1` 可移除障碍物。从 `(0,0)` 走到 `(m-1,n-1)`，求最少移除几个障碍物。

**思路推导（按原作者代码顺序）**：

把「移除障碍物」翻译成边权：**进入一个格子要付 `grid[nx][ny]` 的代价**（空格子 0，障碍物 1）。于是这是一张边权只有 `0` 和 `1` 的最短路图，用不上堆——用**双端队列（0-1 BFS）**：代价 0 的转移压队头，代价 1 的压队尾。这样队列里的 `distance` 始终非降，出队即定型。

原作者的顺序：

1. `distance` 全填 `MAX_VALUE`，`distance[0][0] = 0`，起点压队头。
2. 每轮弹队头 `(x, y)`；**如果已经是终点，直接返回 `distance[x][y]`**——0-1 BFS 出队即最优，不用等队列排空。
3. 四个方向，松弛条件 `distance[x][y] + grid[nx][ny] < distance[nx][ny]`；松弛成功后再按代价决定压队头还是队尾。

**状态定义**：`distance[x][y]` = 走到 `(x,y)` 最少移除的障碍物数。
**转移**：`distance[nx][ny] = min(distance[nx][ny], distance[x][y] + grid[nx][ny])`。
**复杂度**：每个点最多被松弛若干次但总入队 `O(mn)` 级别（0-1 BFS 的经典结论），时间 `O(mn)`、空间 `O(mn)`。

**易错点**：
- 代价算在**进入的格子**上，不是出发的格子；所以 `grid[0][0]` 如果是 1 也不计入（起点永远免费）。这也是为什么返回 `distance[0][0] = 0` 是对的。
- `distance[x][y] + grid[nx][ny]` 里 `distance[x][y]` 一定已定型（有限），不会和 `INT_MAX` 相加溢出。
- Java 的 `ArrayDeque<int[]>` 在 C++ 换成 `deque<pair<int,int>>`；`pollFirst / addFirst / addLast` 对应 `pop_front / push_front / push_back`。

---

## 题目4 使网格图至少有一条有效路径的最小代价

**题目**：`grid[i][j] ∈ {1,2,3,4}` 表示该格箭头指向（右/左/下/上）。花 1 的代价可以改一个格子的箭头（每格只能改一次），求让 `(0,0)` 到 `(m-1,n-1)` 存在一条「顺着箭头走」的路径的最小代价。

**思路推导（按原作者代码顺序）**：

跟 Code03 是同一套骨架，只换了**边权的来源**：从 `(x,y)` 往方向 `i` 走，如果 `grid[x][y] == i`（箭头本来就指这边）代价 0，否则要花 1 把它改过来。所以

```
weight = grid[x][y] != i ? 1 : 0
```

边权还是只有 0 和 1 → 还是 0-1 BFS，`weight == 0` 压队头，`weight == 1` 压队尾。

原作者有个很省的写法：`move` 表做成 `int[5][2] = { {}, {0,1}, {0,-1}, {1,0}, {-1,0} }`，**下标就是方向编号 1..4**，于是 `nx = x + move[i][0]`、`ny = y + move[i][1]`，连 `if-else` 分支都省了，`grid[x][y] != i` 直接就是权重。

**状态定义**：`distance[x][y]` = 走到 `(x,y)` 的最小修改代价。
**转移**：`distance[nx][ny] = min(..., distance[x][y] + (grid[x][y] != i))`。
**复杂度**：`O(mn)` 时间、`O(mn)` 空间。

**易错点**：
- 权重看的是**当前格子的箭头**，不是目标格子的——因为「改这个格子」改的是它自己的出口方向。这一点和 Code03（代价算在进入的格子）正好相反，两题对照着看最不容易混。
- 题面说「网格中可能有无效数字（指向 grid 以外）」，但代码里 `nx/ny` 都做了边界检查，所以无效数字自动表现为「走了就出界、这条路不通」，不用特判。
- 终点判断放在弹出时做（和 Code03 一致），不要在松弛时判断，否则会提前返回一个还没定型的值。

---

## 题目5 接雨水 II

**题目**：`m x n` 的非负高度矩阵，求这个二维地形最多能接多少体积的雨水。

**思路推导（按原作者代码顺序）**：

一维接雨水是「左右两边最高柱子的较小值」；二维没有「左边右边」，取而代之的是**「从当前格子走到边界，所有路径上最高格子的最小值」**——也就是木桶的短板。水线一旦被某条路径上的高墙顶住，就再也降不下来了。

原作者用的不是「对每个格子求一次」，而是**从边界往里剥**：

1. 一圈边界格子先入小根堆，堆里存三元组 `(行, 列, 水线)`，边界格子的水线就是它自己的高度；`visited` 标好。
2. 每次弹出**水线最低**的格子 `(r, c, w)`：
   - 答案累加 `w - height[r][c]`（`w` 是它最终的水线，减掉自身高度就是这一格存的水；边界格 `w == height`，贡献 0）；
   - 看它的四个邻居，没访问过的：把邻居的水线设为 `max(height[nr][nc], w)` 入堆，并标访问。
3. 堆空，返回答案。

**为什么按水线从小到大剥是对的**：小根堆保证每次取出的都是「当前已知水线最低」的格子，而一个格子的真实水线是所有路径短板的**最小值**，比它更低的水线只可能来自还没定型的路径——但那些路径的水线只会更高（因为要经过已弹出的、水线更低的格子）。这就是 Dijkstra 的「出堆即定型」在极小极大问题上的版本。

**状态定义**：`w` = 该格子能承受的水线高度（≥ 自身高度）。
**转移**：邻居水线 `= max(height[邻居], 当前水线 w)`，只降不升的反向不成立——水线只能被地形抬高，不能被拉低。
**复杂度**：每个格子入堆一次、出堆一次，`O(mn log(mn))`；空间 `O(mn)`。

**易错点**：
- 邻居的水线一定要取 `max(height[邻居], w)`，直接写 `w` 会让水下地形穿帮（矮格子被算成能托住更高的水）。
- `ans += w - height[r][c]` 里 `w >= height` 恒成立，不会出负数；边界格贡献 0 属于正常，不用跳过。
- Java 的比较器 `(a, b) -> a[2] - b[2]` 在 C++ 里用 `tuple` 时**要把水线放第 0 位**再配 `greater`，因为 `greater` 是按第 0 个元素比的（原版按第 2 个元素比）。这是移植时最容易写反的一处。
- `m == 1` 或 `n == 1` 时没有内部格子，答案 0，代码天然正确（没有内层循环）。

---

## 题目6 单词接龙 II

**题目**：给 `beginWord`、`endWord` 和字典 `wordList`，每次只改一个字母，求**所有**从 `beginWord` 到 `endWord` 的最短转换序列。

**思路推导（按原作者代码顺序）**：

这题和前面五题的区别在于：**要的是所有最短路，不是最短距离**。如果 BFS 一边走一边记路径，同一个词会被不同路径重复展开，复杂度直接炸。所以拆成两步：**先只建「最短路上的边」，再在反向图上 DFS 枚举**。

原作者的做法：

1. `build()`：`wordList` 转 `HashSet`，清空 `graph / ans / curLevel / nextLevel`。
2. `findLadders()`：`endWord` 不在字典里直接返回空；否则 `bfs()` 建图，成功再 `dfs()` 收路径。
3. `bfs(begin, end)`——**按层扩，只连上一层**：
   - 进入一层之前，先把 `curLevel` 里的词从 `dict` 删掉（`dict.removeAll(curLevel)`）。这一步是整题的核心：保证每个词只在「第一次被访问到的那一层」出现，于是它只会连向真正的最短前驱，不会连出同一层或更远层的边。
   - 对 `curLevel` 里每个词，逐位换 `a..z`，若替换后的词还在 `dict` 里，就加一条**反向边** `graph[新词].add(当前词)`，并把新词放进 `nextLevel`。反向存是为了最后能从 `endWord` 顺着前驱一路倒推回 `beginWord`。
   - 本层如果扩到了 `end`，把 `find` 置真，**本层处理完立刻返回**——不能继续往下扩，否则会混进更长路径；也不能提前 break，否则会漏掉同层的其它前驱。
   - 没找到就 `curLevel = nextLevel`，换层继续。
4. `dfs(word, aim)`：从 `endWord` 出发，`path.addFirst(word)`，遇到 `aim` 就把 `path` 拷贝进 `ans`（此时 `path` 已经是正序）；否则沿 `graph[word]` 的前驱递归。回溯时 `removeFirst`。

**状态定义**：`graph[词] = 它在最短路上的所有直接前驱`；`path` 是当前倒推路径（用 `addFirst` 维护成正序）。
**转移**：`bfs` 里 `word --(改一个字母)--> 新词`，只保留 `新词` 在 `dict` 中的边；`dfs` 里沿反向边回溯。
**复杂度**：BFS 每层 `26 · L · |层|` 次字符串比较，总 `O(26 · L · V)`；DFS 输出敏感，`O(路径数 · 路径长度)`。

**易错点**：
- `dict` 是**消耗品**：BFS 过程中被删得七零八落，所以 `findLadders()` 每次都必须先 `build()` 重建，不能连着调两次。
- 反向边是 `graph[新词].add(当前词)`（key 是下一层，value 是上一层），写反了 DFS 就走不下去。
- `dfs` 里 `path.addFirst` / `removeFirst` 必须成对，`ans` 里存的是**拷贝**而不是 `path` 的引用（Java 的 `new ArrayList<>(path)`，C++ 的 `vector<string>(path.begin(), path.end())`）。
- `!str.equals(word)` 这个判断在 `dict` 已经删掉当前层词之后其实是冗余的（自己不会还在字典里），但原作者留着，语义上更稳，保留。
- 题面保证 `beginWord != endWord`；若两者相等，这版代码会返回空（BFS 认为「没有一步转换」），不在题面范围内。

---

## C++ 移植要点

1. **类内静态成员**：全部改成 `inline static`（C++17），免去类外定义。`static const int MAXN = 101;` 直接当数组维度用没问题。
2. **`queue` 撞名**：`using namespace std;` 之后 `queue` 是 `std::queue`。作为 struct 的成员名是合法的（成员查找优先），但要清楚：Code01 里那 2 万个 `int` 的二维数组仍是定长，Code02 则换成了 `vector<string>` 动态扩容（原版 401 的定长数组靠题面约定兜底，C++ 这边不想赌）。
3. **`ArrayDeque<int[]>`** → `deque<pair<int,int>>`，`pollFirst/addFirst/addLast` → `pop_front/push_front/push_back`。
4. **`PriorityQueue` 比较器**：Code05 原版按 `a[2] - b[2]` 排序，C++ 用 `tuple<int,int,int>` 时把水线放到第 0 位再配 `greater<>`，语义才对得上。
5. **`Integer.MAX_VALUE`** → `INT_MAX`；`distance[x][y] + weight` 这类加法都是「已定型的有限值 + 0/1」，不会溢出。
6. **Java `String` 不可变，C++ `string` 可变**：Code06 里 `String.valueOf(w)` 是快照，C++ 必须显式 `string str = w;` 拷一份，否则 `graph` 的 key 会被后面 `w[i] = old` 改掉。
7. **`Arrays.sort(char[])`** → `std::sort(str.begin(), str.end())`；注意 `minStickers` 里调用的 `sort` 是**成员函数**，代码里用 `std::sort` 全限定，避免和成员名打架。
8. **容器映射**：`HashSet` → `unordered_set`，`HashMap` → `unordered_map`，`LinkedList`（`addFirst/removeFirst`）→ `std::list`（`push_front/pop_front`）。
9. **LeetCode 模式**：保留原类名为 `struct`，文件头注明「提交时改 `Solution`」；不在同一文件里另写 `class Solution`，否则和 `tests.cpp` 里其它题的同名类冲突。
10. **输入输出**：原 Java 六题都没有 `main`，这里每个文件补一个 ACM 风格 demo main（`#ifndef NO_MAIN` 包住），`tests.cpp` 用 `#define NO_MAIN` 后 include 全部 cpp，互不干扰。

## 正确性验证

[tests.cpp](../cpp/class062/tests.cpp) 用六份**独立实现**做对拍，跑完打印 `all pass`：

| 题目 | 对拍对象 | 随机规模 | 边界检查 |
| --- | --- | --- | --- |
| Code01 | 逐格暴力：每个海洋格扫全图求最近陆地曼哈顿距离 | 400 组，`1..6 × 1..6`，陆地概率约 1/3 | `100×100` 单块陆地 → 198；全陆地 / 全海洋 → -1；`100×100` 棋盘 → 1 |
| Code02 | 记忆化 DP（`next` 用「26 个字母计数相减」独立实现，不是双指针） | 400 组，字母表 `a..c`，`target` 长 1..6，贴纸 1..4 张 | 15 个不同字母各一张贴纸 → 15；一张贴纸全覆盖 → 1；官方样例 `thehat` → 3、`basicbasic` → -1 |
| Code03 | 堆 Dijkstra（边权 = 进入格子的 `grid` 值） | 400 组，`1..5 × 1..6` | `100×100` 全障碍 → 198；`100×100` 全空 → 0 |
| Code04 | 堆 Dijkstra（边权 = `grid[x][y] != i`） | 400 组，`1..5 × 1..6`，取值 1..4 | `100×100` 全右 → 99；全下 → 99；`1×100` 全右 → 0 |
| Code05 | 极小极大不动点松弛（`lv[c] = min(lv[c], max(h[c], min lv[邻居]))`，从边界向内收敛） | 300 组，`1..6 × 1..6`，高度 0..5 | `200×200` 全等高 → 0；`200×200` 随机高度（0..20000）交叉验证 |
| Code06 | 距离 BFS + 枚举所有 `dist` 递增的边（两套独立代码） | 300 组，长度 2..3、字母表 `a..c`、字典 2..7 个词 | 官方样例（2 条最短路 / 无解）；7 位超立方 128 个词 → 恰好 5040 条（`7!`），且长度、端点、无重复全部校验 |

几个刻意的设计：

- 随机对拍全部**复用了同一份静态数组/哈希表**（函数是被反复调用的），这正好把「静态状态有没有清干净」这个最容易翻车的点压进了测试里。Code02 的 `graph/visited/queue`、Code06 的 `dict/graph/path/ans` 都是这样验的。
- Code06 的超立方用例是**可解析的边界**：从全 `a` 到全 `b`，最短路必是 7 步，每步翻一位，共 `7! = 5040` 条，比「能跑通不崩」强得多。
- Code01 的 `100×100` 单块陆地同时验证了队列容量（`MAXN * MAXM = 10201`）和 `level - 1` 的口径。

## 本集小结

- **先看边权再选数据结构**：全 1 → 普通队列；只有 0/1 → 双端队列（0 压前、1 压后，出队即定型）；任意非负 → 小根堆。三者骨架完全一样，只有「怎么把新点放进容器」这一行不同。
- **多源 BFS 是「把所有源点当第 0 层」**，省掉对每个源点各跑一遍的 `O(k · nm)`。Code01 的答案口径是「最后一层的层号 - 1」。
- **状态图 BFS 的胜负手是状态设计**。Code02 把「还差哪些字母」压成排序串，同一个多重集只有一种表示，哈希去重才有意义；再配「只从首字母的桶里取贴纸」这个剪枝，状态空间才压得住。
- **0-1 BFS 的两个代价位置要分清**：Code03 的代价算在「进入的格子」，Code04 的代价算在「当前格子的箭头」——两题代码几乎一样，只有一行权重不同，这是本集最容易混淆的地方。
- **接雨水 II 是 Dijkstra 的极小极大版**：状态不是「累计代价」而是「路径上的最大高度」，松弛从 `+` 换成 `max`，其余「出堆即定型」的逻辑一模一样。
- **要枚举所有最短路，就必须先分层建图**。BFS 时把每层词从字典里删掉，只留「上一层 → 这一层」的反向边，再 DFS 倒推；否则同一层之间会互相连边，枚举出不是最短的路径。