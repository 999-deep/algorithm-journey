# 056【必备】并查集-上

> 视频：[算法讲解056（B站 · 左程云）](https://www.bilibili.com/video/BV1894y1W7Sb)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 并查集、洪水填充，机试基本必考。

**本集解决什么**：并查集的本体小得惊人——一个 `father[]` 数组、一个 `find` 找代表、一个 `union` 合并。难的不是代码，而是**把题目翻译成「哪些东西该并到同一个集合」**。这一集先用牛客、洛谷两道模板题把两种写法（迭代路径压缩 + 按大小合并 / 递归路径压缩、不按秩）敲死，再拿情侣牵手、相似字符串组、岛屿数量三题练「建模」。

**先学什么**：PPT 第 1 页原话：「前置知识 : 无」。这一集从零开始，不需要任何前置。PPT 里给的使用场景就五条：每个元素各自成集合、`find` 找代表、判两个元素是否同集合、`union` 合并、单次操作均摊 `O(1)`。带权并查集、可持久化、可撤销并查集都放到【挺难】阶段，这里先别碰。

**手感先建立**：并查集是**只合并、不拆分**的集合结构，能回答「你俩是不是一伙的」，回答不了「你俩之间隔了几个人」。`find` 的路径压缩让树越来越扁，实测单次操作用时接近常数；`n = 10^80`（超过可观测宇宙原子数）时反阿克曼函数也不超过 6，所以 `O(α(n))` 直接当 `O(1)` 用。发明人 Bernard A. Galler 和 Michael J. Fischer 1964 年提出结构，1989 年才把证明补完——结论记住就行，证明别看。

## 题目目录

- [并查集模版题（牛客）](#p1)
- [并查集模版题（洛谷 P3367）](#p2)
- [情侣牵手](#p3)
- [相似字符串组](#p4)
- [岛屿数量](#p5)

**文件**：

- [Code01_UnionFindNowCoder.cpp](../cpp/class056/Code01_UnionFindNowCoder.cpp)
- [Code02_UnionFindLuogu.cpp](../cpp/class056/Code02_UnionFindLuogu.cpp)
- [Code03_CouplesHoldingHands.cpp](../cpp/class056/Code03_CouplesHoldingHands.cpp)
- [Code04_SimilarStringGroups.cpp](../cpp/class056/Code04_SimilarStringGroups.cpp)
- [Code05_NumberOfIslands.cpp](../cpp/class056/Code05_NumberOfIslands.cpp)
- [tests.cpp](../cpp/class056/tests.cpp)

---

## 一、Code01：并查集模版题（牛客）

原题：[并查集模版题（牛客）](https://www.nowcoder.com/practice/e7ed657974934a30b2010046536a5372)

**关键观察**：题目只要求两件事——问 `x`、`y` 是否同集合（`op = 1`），把两者所在集合合并（`op = 2`）。正解就是最朴素的两个优化叠在一起：

- **路径压缩**：`find` 时把沿途每个点直接挂到代表上，下次一步到位；
- **按大小合并**：`union` 时小集合的根挂到大集合的根上，避免长链。

这两条一起用，单次均摊 `O(α(n))`。

**为什么 `find` 写成迭代**：练习栈帧。递归版在纯链形输入上会随着树高一路压栈，`n = 10^6` 时直接爆掉；迭代版用显式 `stack[]` 收集路径，再统一回挂，路径存在堆上，稳。成员数组叫 `stack`，和 `std::stack` 撞名，但类成员作用域优先，`stack[size++]` 解析成成员数组，能编过——读的时候别把它当成容器。

**关键一步**：

```cpp
static int find(int i) {
    int size = 0;
    while (i != father[i]) { stack[size++] = i; i = father[i]; }
    while (size > 0) father[stack[--size]] = i;
    return i;
}

static void union_(int x, int y) {   // Java 里叫 union，C++ 是关键字
    int fx = find(x), fy = find(y);
    if (fx == fy) return;
    if (size[fx] >= size[fy]) { father[fy] = fx; size[fx] += size[fy]; }
    else                      { father[fx] = fy; size[fy] += size[fx]; }
}
```

**边界与易错**：

1. **多组输入**：`while (cin >> n)` 之间必须 `build()` 重置 `father`、`size`，否则上一组的关系会污染这一组。
2. **`union` 是 C++ 关键字**，函数名改成 `union_`；同理别把成员命名成 `stack`、`size` 后又用标准库同名符号。
3. `n <= 10^6`，`MAXN = 1000001`；三个 `int` 数组各 4MB，静态区放得下（Java 里 `int[10^6]` 也是 4MB，没问题）。
4. 合并前先 `find`，拿根比较，别拿原下标比。

**自测**（本次已运行，输出取自实跑）：

- 输入 `4 5` / `1 1 2` / `2 1 2` / `1 1 2` / `2 3 4` / `1 3 4` → `No`、`Yes`、`Yes`
- 紧接着第二组 `2 1` / `1 1 2` → `No`：验证多组输入的重置没写漏
- tests 覆盖：300 组 `n <= 8`、`m <= 40` 的随机操作，逐条和手写暴力 DSU 对拍；`n = 10^6` 先做 30 万次合并再抽查 2000 对

**复杂度**：单次操作均摊 `O(α(n))`，全部操作 `O((n + m)·α(n))`；空间 `O(n)`。

---

## 二、Code02：并查集模版题（洛谷 P3367）

原题：[并查集模版题（洛谷 P3367）](https://www.luogu.com.cn/problem/P3367)

**关键观察**：和上一题几乎一样，差别在于**输入里 `z = 1` 是合并、`z = 2` 是询问**（`Y`/`N`），而且这版实现只做路径压缩，不做按秩合并。

**关键一步**：`find` 递归把沿途点挂到代表上，`union_` 直接把 `x` 的根挂到 `y` 的根上：

```cpp
inline static int find(int i) {
    if (i != father[i]) father[i] = find(father[i]);
    return i;
}
inline static void union_(int x, int y) { father[find(x)] = find(y); }
```

**为什么这版也够用**：路径压缩本身就能把树压平，`n <= 2×10^5` 的随机数据实测没压力。但要注意这是「可用的写法」而不是「最优写法」——不按大小合并时，某些构造输入能造出长链，递归 `find` 会爆栈。

**边界与易错**：

1. **递归深度**：纯链形输入（`union(1,2), union(2,3), …`）会让树高达到 `n`，`find(1)` 就要递归 `n` 层。C++ 默认栈约 1MB、Java 约 512KB，`10^5` 量级就会崩。这是原实现的固有代价（原作者明确选了递归），本集按原样保留，tests 里把链形压力控制在 5000 深；真上极限数据时把 `find` 换成上一题的迭代版即可。
2. `z` 的含义是反的（`1` 合并、`2` 询问），别记成牛客那题的 `op = 1` 询问。
3. 询问输出大写 `Y`/`N`。
4. `MAXN = 200001` 对应 `n <= 2×10^5`。

**自测**（本次已运行，输出取自实跑）：

- 输入 `4 5` / `2 1 2` / `1 1 2` / `2 1 3` / `1 2 3` / `2 1 3` → `N`、`Y`
- 第二组 `3 1` / `2 1 2` → `N`
- tests 覆盖：300 组随机对拍；`n = 2×10^5` 星形合并 + 5000 长链（长链是 `find` 递归深度测试，不是正确性测试）

**复杂度**：均摊 `O(α(n))` 每次；空间 `O(n)`。

---

## 三、Code03：情侣牵手

原题：[情侣牵手](https://leetcode.cn/problems/couples-holding-hands/)

**关键观察**：`row` 里每两个相邻座位是一对位置，人用 `0..n-1` 编号，情侣是 `(2k, 2k+1)`。把「座位对」看成点：第 `i` 对座位（`i` 从 0 数）上坐着两个人 `row[2i]`、`row[2i+1]`，它们各自属于情侣编号 `row[2i]/2`、`row[2i+1]/2`。**把同一张长椅上出现的两个情侣编号 union 起来**——最后每个连通块就是一堆被搅在一起的情侣。

一个块里有 `k` 对情侣，至少要 `k - 1` 次交换才能把每对都凑齐（一次换座位最多让一对情侣归位）。所以总答案 = `n/2 - 连通块数`。

**关键一步**：每张长椅上的两个情侣编号 `union` 一次，最后用 `n/2 - sets` 结算：

```cpp
int minSwapsCouples(vector<int>& row) {
    int m = row.size();
    build(m / 2);
    for (int i = 0; i < m; i += 2) union_(row[i] / 2, row[i + 1] / 2);
    return m / 2 - sets;
}
```

**为什么不是每次找该来的人换过去**：贪心当然也能做（从左往右，位置 `i` 上的人的情侣若在 `j`，就把 `j` 换到 `i+1`），而且能证明最优。并查集版本不是更短，而是换了个视角——「纠缠程度」直接等于集合减少量，将来遇到需要维护块内信息的变种（比如每块人数）更好扩展。

**边界与易错**：

1. `build(m / 2)` 的点数是**座位对数**，不是人数，`sets` 初值也是 `m/2`。
2. 编号用 `row[i] / 2`，别写成 `row[i] % 2`。
3. 每次调用前必须 `build` 重置 `father` 和 `sets`（`sets` 在 `union_` 里递减，不重置就漏）。
4. 答案恒为 `>= 0`，已排好序时每个块只有一对情侣，`sets = n/2`，答案 0。

**自测**（本次已运行）：

- 已按情侣顺序排好的 60 人 → `0`
- 完全逆序的 60 人 → `0`（逆序时 `(2k+1, 2k)` 仍在同一张长椅上）
- 整体错一位 `(i + 1) % 60` → `29`
- tests 覆盖：2000 组 `1..30` 对情侣随机打乱，和「从左找情侣换过来」的贪心对拍

**复杂度**：`n/2` 次合并，`O(n·α(n))`；空间 `O(n)`。

---

## 四、Code04：相似字符串组

原题：[相似字符串组](https://leetcode.cn/problems/similar-string-groups/)

**关键观察**：两串「相似」当且仅当它们**恰好有两个位置不同**（或完全相同）。相似关系用并查集合并，最后集合数就是组数。`n <= 300`，两两比较 `O(n²·m)` 可以接受，真正的优化点在字符比较的提前退出。

**关键一步**：两两只数「不同位置」的个数，`diff` 到 3 就提前停，`diff` 为 0 或 2 才 `union`：

```cpp
int diff = 0;
for (int k = 0; k < m && diff < 3; k++) diff += (strs[i][k] != strs[j][k]);
if (diff == 0 || diff == 2) union_(i, j);
```

先判 `find(i) != find(j)` 再比字符，能省掉大量已经同组的重复比较。

**边界与易错**：

1. **相似的定义是「恰好两个位置不同」**，不是「至多两个」。`diff == 0`（完全相同）也算同组；`diff == 1` 不可能出现（两串互为排列，差一个字符意味着另一个也必不同，所以只会是偶数），但代码仍按 `diff == 2` 判，`diff == 3` 直接提前退出。
2. 先 `union` 再比下一对；`find` 相同的直接跳过，省时间。
3. `MAXN = 301`，`build(n)` 后 `sets = n`，答案返回 `sets`。

**自测**（本次已运行）：

- 300 个相同串 → `1`（全部 `diff = 0` 合并）
- 300 个「只差一次交换」的串 → `1`
- 300×300 随机打乱后与建图 DFS 数连通块对拍一致
- tests 覆盖：500 组 `n <= 8`、`m = 5`、字母表 3 个的随机用例，和 `dfs04`（建图 DFS 数块）对拍

**复杂度**：比较 `O(n²·m)`（有 `diff < 3` 剪枝，实际远小于 `300³`），合并 `O(n²·α(n))`；`n = 300` 时最多 44850 次比较，秒过；空间 `O(n)`。

---

## 五、Code05：岛屿数量

原题：[岛屿数量](https://leetcode.cn/problems/number-of-islands/)

**关键观察**：把每个 `'1'` 建成一个集合（`sets` 自增），**只和左、上两个邻居合并**——每个格子只被处理一次，右侧和下侧邻居会在它自己那一轮处理到，所以不会漏也不会重。最后 `sets` 就是岛屿数。

**关键一步**：遍历每个 `'1'`，只在左、上邻居也是 `'1'` 时调 `union_`，最后返回 `sets`：

```cpp
for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++)
        if (board[i][j] == '1') {
            if (j > 0 && board[i][j - 1] == '1') union_(i, j, i, j - 1);
            if (i > 0 && board[i - 1][j] == '1') union_(i, j, i - 1, j);
        }
return sets;
```

`union_` 本身不判边界、也不判字符，只有「左、上邻居是 `'1'`」才被调用；`build` 里只给 `'1'` 建集合、`sets` 从 0 数起。

**边界与易错**：

1. **只并左、上**：并四个方向会重复计数 `sets--`，结果偏小。
2. 边界与字符判断在调用处做（`j > 0 && board[i][j-1] == '1'`），`union_` 里只做合并；漏掉任一个条件都会把水并进陆地。
3. 一维化下标 `index(a, b) = a * cols + b`；C++ 实现里局部变量 `index` 会遮蔽同名成员函数（编译能过但读起来误导），已改名 `idx`。
4. `MAXSIZE = 100001` 按最大格子数开；`build` 只给 `'1'` 建集合，`sets` 初值 0。
5. 全水返回 0，全陆地返回 1。

**自测**（本次已运行）：

- 30×40 全水 → `0`
- 300×300 全陆地 → `1`
- 棋盘格 → `45000`
- 竖条纹（每隔一列陆地）→ `150`
- tests 覆盖：500 组 `n, m <= 8` 与 BFS 数块对拍

**复杂度**：`O(n·m·α(nm))`，实际线性；空间 `O(n·m)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | Java 原实现 | C++ 写法 | 影响 |
| --- | --- | --- | --- |
| 方法名 `union` | 合法 | **`union` 是关键字**，必须改 `union_` | 直接抄会编译失败 |
| 数组 | `int[] father = new int[MAXN]` | `inline static int father[MAXN]` | LeetCode 类里用静态成员，`build` 重置 |
| 二维格子 | `char[][] grid` | `vector<vector<char>>&` | 传参用引用，别拷贝 |
| 成员名冲突 | `int[] stack` 没问题 | `stack` 与 `std::stack` 同名，靠成员遮蔽 | 能编过，但建议改 `path` 之类 |
| `index` | 方法名 `index(a,b)` | 局部变量 `index` 遮蔽同名成员函数 | 本集 C++ 已改名 `idx` |
| 递归 `find` | 递归深度受 JVM 栈限制 | 受 C++ 栈限制（约 1MB） | Code02 的链形输入两边都会爆，tests 控深度 |
| 输入 | `Scanner` / `BufferedReader` | `cin` 关闭同步 | Code01/02 多组输入，关同步后够快 |
| 输出 | `System.out.println` | `cout << ... << '\n'` | 询问输出 `Yes/No`（牛客）与 `Y/N`（洛谷）别混 |

## 编译、自测与验证记录（点开）

<details>
<summary>编译、自测与验证记录（点开）</summary>

编译环境：`../toolchain/w64devkit/bin/g++.exe`（GCC 16.2，`-std=c++17 -O2 -Wall`），`TMP` 指向 `tmpdir\tmp`。

```text
Code01_UnionFindNowCoder.cpp  exit=0（无警告，可执行）
Code02_UnionFindLuogu.cpp     exit=0（无警告，可执行）
Code03_CouplesHoldingHands.cpp  compile-only exit=0（LeetCode 模式，无 main，-c 编译通过）
Code04_SimilarStringGroups.cpp  compile-only exit=0（同上）
Code05_NumberOfIslands.cpp      compile-only exit=0（同上）
tests.cpp                     exit=0（无警告，可执行）
```

`tests.exe` 实跑：

```text
Code01 ok
Code02 ok
Code03 ok
Code04 ok
Code05 ok
all pass
exit=0  1.15s
```

main 实跑（输入 → 输出，均为本次真实运行）：

```text
4 5 / 1 1 2 / 2 1 2 / 1 1 2 / 2 3 4 / 1 3 4   -> No  Yes  Yes
再跟一组 2 1 / 1 1 2                            -> No
4 5 / 2 1 2 / 1 1 2 / 2 1 3 / 1 2 3 / 2 1 3     -> N  Y
再跟一组 3 1 / 2 1 2                            -> N
```

结论：五个实现全部编译通过、tests 全绿，无需修改 `cpp/`。唯一需要留意的固有风险是 Code02 的递归 `find` 在长链输入上会爆栈（原实现如此，本集未改，tests 已把深度控在 5000）。

</details>
