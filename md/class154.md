# 154【挺难】左偏树的原理、代码、相关题目

> 视频：[算法讲解154（B站 · 左程云）](https://www.bilibili.com/video/BV11HBFYGEH6)

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

**本集解决什么**：普通堆（`priority_queue`）不能合并，`push_heap`/`merge` 两个堆要 O(n)。左偏树（也叫**可并堆**）把「合并两个堆」做到 O(log n)，顺带支持「删掉堆顶」和「删掉任意编号的节点」。核心只有一句话：**用并查集找堆顶，用递归 `merge` 维护 `dist`**——`merge` 永远只在右链上递归，靠「右儿子的 `dist` 不超过左儿子的 `dist`」把右链压到 O(log n)，所以每次合并走的路是 O(log n)。

**先学什么**：PPT 第 1 页标注的前置是「讲解025 - 堆结构」「讲解052 - 单调栈，本节课题目5需要」「讲解056、讲解057 - 并查集原理 & 给集合打标签的技巧」。PPT 同一页还写明本节讲「左偏树原理、合并、删除堆顶，题目1 左偏树删除任意编号的节点，题目2 左偏树的相关题目，题目3、题目4、题目5」，下节课讲「左偏树结合懒更新操作、可持久化左偏树、k短路问题」——也就是 [155](../notes/class155.html)。

## 题目目录

- [原理：左偏树到底在维护什么](#p1)
- [Code01：左偏树模版1（P3377）](#p2)
- [Code01：左偏树模版2——罗马游戏（P2713）](#p3)
- [Code02：断罪者——删除任意编号节点（P4971）](#p4)
- [Code03：猴王（P1456）](#p5)
- [Code04：派遣（P1552）](#p6)
- [Code05：数字序列（P4331）](#p7)
- [FollowUp：可并堆2（P11266）](#p8)

**文件索引**

| 文件 | 原题 | 说明 |
| --- | --- | --- |
| [Code01_LeftistTree1.cpp](../cpp/class154/Code01_LeftistTree1.cpp) / [Code01_LeftistTree2.cpp](../cpp/class154/Code01_LeftistTree2.cpp) | [P3377](https://www.luogu.com.cn/problem/P3377) | 模版1：合并 + 删堆顶；2 版是原作者的 C++ 版，逻辑完全一致 |
| [Code01_LeftistTree3.cpp](../cpp/class154/Code01_LeftistTree3.cpp) / [Code01_LeftistTree4.cpp](../cpp/class154/Code01_LeftistTree4.cpp) | [P2713](https://www.luogu.com.cn/problem/P2713) | 模版2（罗马游戏）：`M` 合并 / `K` 查询并删除，n 到 10⁶，带快读快写 |
| [Code02_Convict1.cpp](../cpp/class154/Code02_Convict1.cpp) / [Code02_Convict2.cpp](../cpp/class154/Code02_Convict2.cpp) | [P4971](https://www.luogu.com.cn/problem/P4971) | 断罪者：**删除任意编号节点**，维护 `up[]` 修 `dist` |
| [Code03_MonkeyKing1.cpp](../cpp/class154/Code03_MonkeyKing1.cpp) / [Code03_MonkeyKing2.cpp](../cpp/class154/Code03_MonkeyKing2.cpp) | [P1456](https://www.luogu.com.cn/problem/P1456) | 猴王：两个堆顶各减半再重新入堆 |
| [Code04_Dispatch1.cpp](../cpp/class154/Code04_Dispatch1.cpp) / [Code04_Dispatch2.cpp](../cpp/class154/Code04_Dispatch2.cpp) | [P1552](https://www.luogu.com.cn/problem/P1552) | 派遣：自底向上合并 + 超预算弹堆顶 |
| [Code05_NumberSequence1.cpp](../cpp/class154/Code05_NumberSequence1.cpp) / [Code05_NumberSequence2.cpp](../cpp/class154/Code05_NumberSequence2.cpp) | [P4331](https://www.luogu.com.cn/problem/P4331) | 数字序列：非递减最优逼近 = 分块中位数，每块一个左偏树 |
| [FollowUp1.cpp](../cpp/class154/FollowUp1.cpp) / [FollowUp2.cpp](../cpp/class154/FollowUp2.cpp) | [P11266](https://www.luogu.com.cn/problem/P11266) | 可并堆2：删任意元素、改值变小、按集合编号合并 |
| [tests.cpp](../cpp/class154/tests.cpp) | — | `#define NO_MAIN` 后 include 全部 14 个实现，6 组手算 + 对拍 + 大规模冒烟 |

---

## 一、原理：左偏树到底在维护什么

**关键观察**：堆只需要保证「根是最值」，**不要求完全二叉树**。于是有两条自由度可以用：① 树的形状可以随意歪，只要「最值在根」；② 为了让合并快，只需要保证「**右链短**」。左偏树就是拿 `dist` 把右链钉死在 O(log n)：

- `dist[0] = -1`，空节点；叶子 `dist = 0`；
- `dist[i] = dist[right[i]] + 1`（**只由右儿子决定**）；
- 不变量：**`dist[left[i]] >= dist[right[i]]`**（左偏）。

**为什么这样就够**：`merge` 只沿右链递归——「把较大的堆挂到较小堆的右儿子上」，回溯时如果发现 `dist[left] < dist[right]` 就交换左右儿子。既然每层都保证 `dist[右] <= dist[左]`，右链长度就 ≤ log(n+1)，所以合并走的路是 O(log n)。**注意这不是完全二叉树，树上照样可能有很长的链**，所以「找堆顶」不能靠树结构，必须靠并查集。

**为什么还要并查集**：题目给的往往是「编号为 x 的元素在哪个堆里」，而 `x` 可能早就不在堆顶了。约定**并查集的代表节点 = 左偏树的头节点**，`find(x)` 一步到位。代价是：`merge`/`pop` 里凡是换了头，都得同步 `father[]`。

**关键一步**：整个结构只有这三个函数，`merge` 的 12 行就是全部算法：

```cpp
static int merge(int i, int j) {
    if (i == 0 || j == 0) return i + j;
    if (num[i] > num[j]) swap(i, j);           // 小根堆：小的当根
    right[i] = merge(right[i], j);             // 只在右链上递归
    if (dist[left[i]] < dist[right[i]]) swap(left[i], right[i]);   // 左偏不变量
    dist[i] = dist[right[i]] + 1;
    father[left[i]] = father[right[i]] = i;    // 顺带把并查集指向新头
    return i;
}
```

**边界与易错**：
- `dist[0] = -1` 必须在 `prepare()` 里显式写一次；漏了会让「空节点 dist = 0」，左偏不变量当场失效，`merge` 退化成长链。
- 递归深度是 O(log n)，但**常数依赖左偏性质**，数据不干净（比如手写 `build` 忘了 `dist`）就会退化成 O(n) 递归、爆栈。
- 同一个堆被 `merge` 之后，旧头不能再当根用；所有对外接口都必须「先 `find` 再操作」。

**自测**：无输入，见下一节模版题。

**复杂度**：`merge` O(log n)，`pop`（删堆顶）= 两次 `merge`，O(log n)，`find` 均摊 O(α)。空间 O(n)。

---

## 二、Code01：左偏树模版1（P3377）

**关键观察**：这题把「可并堆」的全部对外接口都考了——合并两个元素所在堆、查最小值并删掉、已删的元素不能再出现。三个接口对应三个坑：合并要先 `find` 判重、删除要给元素打标记、删完要把并查集重新指好。

**关键一步**：`pop(i)` 里 `father[i] = merge(left[i], right[i])` 这一句是**不能省的**，注释里写得很清楚：

```cpp
static int pop(int i) {                 // i 一定是堆顶
    father[left[i]] = left[i];
    father[right[i]] = right[i];
    father[i] = merge(left[i], right[i]);   // ← 关键：i 自己也要指向新头
    left[i] = right[i] = dist[i] = 0;
    return father[i];
}
```

因为并查集是**带路径压缩**的，`i` 下方可能有节点 `x` 满足 `father[x] == i`；如果删掉 `i` 之后让 `father[i] = i`，这些 `x` 往上找就会停在一个已经被删掉的节点上。把 `i` 指向新头，`x` 的路径压缩才会绕过去。

**状态与不变量**：`num[i] == -1` 表示「第 i 个元素已经被删掉」。合并、查询前都要先查这个标记；删除后立刻 `num[ans] = -1`，并且 `left/right/dist` 全部清 0（这个节点以后只作为标记位存在）。

**边界与易错**：
- **同值按编号**：`if (num[i] > num[j] || (num[i] == num[j] && i > j))` 交换，让编号小的当根。题目要求「若有多个最小值，优先删除编号小的」，不加这一条对拍必然错。
- `x`、`y` 任一已被删除时，**静默不合并**（不是打印 -1）。
- 查询删除时打印的是 `num[find(x)]`，不是 `num[x]`。
- C++ 版 `merge` 里用 `std::swap`（原 Java 手写 tmp），行为一致。

**自测**：输入

```
3 4
1 2 3
1 1 2
2 1
2 1
2 3
```

手推：合并 {1,2}（值 1,2）→ `2 1` 打印 1 并删掉 1 → `2 1` 时 1 已删，打印 -1 → `2 3` 打印 3。预期 `1`、`-1`、`3`。**本次已运行，输出 `1 -1 3`，两版一致。**

**复杂度**：每次操作 O(log n)，总计 O((n+m) log n)，空间 O(n)。

---

## 三、Code01：左偏树模版2——罗马游戏（P2713）

**关键观察**：和模版1 是同一棵树，差别全在**输入规模与输入格式**：`n` 到 10⁶，操作符是字符 `M`/`K` 而不是数字，死掉的元素查询时输出 `0` 而不是 `-1`。所以这份代码的看点是「左偏树 + 手写快读快写」，而不是算法本身。

**关键一步**：`readString()` 逐字符读操作符，收尾条件必须包含「读不到字符」（返回 -1）：

```cpp
// 修正原版 bug：原 Java 版没有 cur == -1 的判断，读到文件尾会死循环
while (cur != -1 && cur != ' ' && cur != '\n' && cur != '\r' && cur != '\t') {
    builder.push_back((char) cur);
    cur = readByte();
}
```

**边界与易错**：
- `MAXN = 1000001`：n 是 10⁶，开 10⁵ 直接越界。数组全是 `inline static int`，14 个实现同时 include 也不会串（每个 struct 一套）。
- `prepare()` 里 `dist[0] = -1` 和第 1..n 的清零是唯一的重置点，`merge`/`pop` 里不做任何清零。
- `K x` 时 `num[x] == -1` 输出 `0`；`M x y` 时任一已删就不合并。
- 快写用 `fwrite` 缓冲，最后必须 `out.flush()`，否则大规模输出会被截断。

**自测**：输入

```
3
1 2 3
4
M 1 2
K 1
K 3
K 1
```

手推：合并 {1,2} → `K 1` 打印 1 并删掉 → `K 3` 打印 3（3 独立）→ `K 1` 时 1 已删，打印 0。预期 `1`、`3`、`0`。**本次已运行，输出 `1 3 0`，两版一致。**

**复杂度**：每次操作 O(log n)；快读快写让 10⁶ 级别的 IO 不再是瓶颈。

---

## 四、Code02：断罪者——删除任意编号节点（P4971）

**关键观察**：模版题只要求删堆顶，这题要求**删任意编号的节点**，并且删完还要保持左偏性质。堆顶好删（`merge` 两个儿子就完事），任意节点麻烦在：它在树中间，删掉之后**整条向上的 `dist` 链都可能要重算**，甚至要重新交换左右儿子。为此必须额外维护 `up[]`——**左偏树上的真父亲**，它和并查集的 `father[]` 完全是两回事（`father` 指堆顶，`up` 指树上的爹）。

**关键一步**：`remove(i)` 分四段，第四段那个 `for` 是整集最难的 5 行：

```cpp
static int remove(int i) {                  // i 是任意节点
    int h = find(i);                        // 先记住原堆顶
    father[left[i]] = left[i];
    father[right[i]] = right[i];
    int s = merge(left[i], right[i]);        // 把 i 挪走后的新子树头
    int f = up[i];                          // i 在树上的爹
    father[i] = s;
    up[s] = f;
    if (h != i) {                            // 删的不是堆顶
        father[s] = h;
        if (left[f] == i) left[f] = s; else right[f] = s;
        for (int d = dist[s], tmp; dist[f] > d + 1; f = up[f], d++) {
            dist[f] = d + 1;
            if (dist[left[f]] < dist[right[f]]) { tmp = left[f]; left[f] = right[f]; right[f] = tmp; }
        }
    }
    up[i] = left[i] = right[i] = dist[i] = 0;
    return father[s];
}
```

那个 `for` 的意思：**从插入点往上，只要父节点的 `dist` 还能变小（`dist[f] > d+1`），就更新它并重新尝试交换左右儿子；一旦 `dist[f] <= d+1`，上面全都不用改了**——左偏性质保证这个循环是 O(log n) 的。

**关键一步（业务层）**：这道题的操作就是围绕 `remove` 展开的：
- `2 a`：第 a 件错事罪恶值清零 = `reduce(a, num[a])`；
- `3 a b`：集合里**最大值**减 b = `reduce(find(a), b)`，减成负数按 0 算；
- `4 a b`：两个集合合并。
`reduce(i, v)` = `remove(i)` → `num[i] = max(num[i] - v, 0)` → 再 `merge` 回集合。因为值变小了，重新插回去只要当单点堆合并即可，不用调整。

**状态与不变量**：`compute()` 里每个**集合头**（`father[i] == i`）的 `num` 之和 = 这个人的罪恶值；`mx` = 各集合罪恶值的最大值。然后 `w == 2` 减 `mx`、`w == 3` 加 `mx`。最后判定顺序是：**先判 `ans == 0` → `Gensokyo 0`**，再判 `> k` → `Hell`，否则 `Heaven`。

**边界与易错**：
- 三者判定顺序不能改：罪恶值为 0 时无论 k 多少都是 Gensokyo。
- `w == 1` 是「不调整」，别写成 `w != 2 && w != 3` 还漏掉默认分支。
- 局部变量不能叫 `max`：C++ 里 `max` 会遮蔽 `std::max`，所以 C++ 版改成 `mx`（只改名，逻辑不变）。
- n 到 2×10⁶，必须快读；`num` 用 `long long`（「罪恶值可能很大」），`k` 也是 `long long`。
- 同值取编号小的错事 → 仍然是 `merge` 里的 tie-break 保证。

**自测**：输入

```
1 1 10
3 2
100 200 300
4 1 2
3 1 100
```

手推：合并 {1,2} 后该集合罪恶值 200，{3} 是 300；`3 1 100` 把集合最大值 200 减到 100；人的罪恶值 = 100 + 300 = 400 > k = 10 → `Hell 400`。**本次已运行，输出 `Hell 400`，两版一致。**

**复杂度**：每次 `remove` O(log n)，全套 O((n+m) log n)；空间 O(n)。

---

## 五、Code03：猴王（P1456）

**关键观察**：每场决斗的语义是「两个阵营各自最强的猴子打一架，两个最强者战斗力都减半，然后两阵营合并」，问合并后的最大值。用左偏树就是：两个堆各自的**堆顶**减半，然后四个部分（两个新单点 + 两个剩余堆）合并。

**关键一步**：`fight` 一行写完四个头的归并：

```cpp
static int fight(int x, int y) {
    int a = find(x), b = find(y);
    if (a == b) return -1;                       // 同阵营，冲突不发生
    int l = pop(a);                              // a 下面的剩余堆
    int r = pop(b);
    num[a] /= 2; num[b] /= 2;                    // 两个最强者减半
    father[a] = father[b] = father[l] = father[r] = merge(merge(l, a), merge(r, b));
    return num[father[a]];
}
```

`pop(a)` 已经把 `a` 从堆里摘出来、并且把 `a` 的 `father` 指到了新堆头；这里再把四个头统一 `merge`，返回值就是合并后阵营的堆顶。

**边界与易错**：
- **多组数据，读到 EOF 为止**：原 Java 用 `StreamTokenizer` 一直读到 `nextToken() == null`，C++ 用 `while (std::cin >> n)`。
- 每组数据开始必须 `prepare()`：`dist[0] = -1` 只设一次也没问题，但 `left/right/dist/father` 必须按 1..n 重置。
- 整数除法向下取整（`num[a] /= 2`），别写浮点。
- 战斗力可以是 0；减半后两个 0 合并，tie-break 不敏感（值相等时哪个当头都不影响答案）。

**自测**：输入

```
3
10 20 30
2
1 2
1 3
```

手推：1、2 决斗 → 10/2=5、20/2=10，合并后最大 10；然后阵营 {1,2} 与 {3} 决斗 → 10/2=5、30/2=15，合并后最大 15。预期 `10`、`15`。**本次已运行，输出 `10 15`，两版一致。**

**复杂度**：每次决斗 O(log n)，总计 O((n+m) log n)。

---

## 六、Code04：派遣（P1552）

**关键观察**：题目保证「上级编号 < 本人编号」，所以**从 n 倒着扫一遍 = 自底向上的后序**，不用真的建树递归。每个节点维护一个左偏树（它子树里所有忍者的工资，**大根堆**），再配两个聚合量：`size`（人数）和 `sum`（工资和）。若 `sum > m`，就把工资最大的（堆顶）弹掉，直到不超预算——这就是「在这棵子树里挑最省的一批人」。

**关键一步**：`compute()` 的主循环（i 从 n 到 1）：

```cpp
h = find(i); hsize = size[h]; hsum = sum[h];
while (hsum > m) {                    // 超预算 → 弹掉工资最高的
    pop(h); hsize--; hsum -= cost[h]; h = find(i);
}
ans = max(ans, (long long) hsize * ability[i]);   // 以 i 为子树头
if (i > 1) {                          // 再把整堆并进父亲
    p = find(leader[i]); psize = size[p]; psum = sum[p];
    father[p] = father[h] = merge(p, h);
    size[father[p]] = psize + hsize;   // ← 头可能变了，必须写在新头上
    sum[father[p]] = psum + hsum;
}
```

**边界与易错**：
- **`size`/`sum` 一定要写在新头上**（`father[p]` 或 `father[h]`，`merge` 之后才知道是谁）。写成 `size[p]` 是这类题最经典的错。
- 读入顺序：原 Java 是**先把所有 `cost` 读完，再调用 `prepare()`**——因为 `prepare()` 里要 `sum[i] = cost[i]`。C++ 版保持同样顺序，提前调就全 0。
- 弹完之后要重新 `h = find(i)`：`pop(h)` 的返回值是新头，但循环里可能弹了不止一次。
- 答案用 `long long`：`size` 到 10⁵，`ability` 到 10⁹，乘起来 10¹⁴。
- 选中的是「子树 i 里的任意忍者」，不要求含 `i` 本人；收益按**子树头的能力**算。
- 工资上限是 m，所以每个忍者至少能被选入，不会出现永远超预算的死循环。

**自测**：输入

```
3 10
0 4 10
1 3 20
1 2 8
```

手推：i=3 单点工资 2 → 备选 1 人 → `1×8 = 8`；并入 1 号后 {1,3} 工资和 6；i=2 单点 3 → `1×20 = 20`；并入后 {1,2,3} 工资和 9 ≤ 10 → `3×10 = 30`。预期 `30`。**本次已运行，输出 `30`，两版一致。**

**复杂度**：每个节点最多被弹出一次，所以总弹出 O(n log n)；合并 O(n log n)；空间 O(n)。

---

## 七、Code05：数字序列（P4331）

**关键观察**：要求 `B` **严格递增**、最小化 `Σ|A[i]-B[i]|`。先做一步转化：令 `A'[i] = A[i] - i`，则「`B` 严格递增」等价于「`B'[i] = B[i] - i` **非递减**」，且 `|A[i]-B[i]| = |A'[i]-B'[i]|` 不变。于是变成经典问题：**用非递减序列最优逼近 `A'`**。

这个问题的答案是「**分块取中位数**」（保序回归 / PAVA 单调栈）：
- 把 `A'` 从左到右切块，每块的值都取该块的**中位数**；
- 如果新块的「当前中位数」< 前一块的中位数，就把两块合并，重新取中位数；
- 用一个**单调栈**存块，栈里中位数单调不减。

**关键一步**：每块用一个大根左偏树实现「只保留小的那一半」，堆顶就是中位数：

```cpp
while (stackSize > 0) {
    pre = find(stack[stackSize]); cur = find(i);
    if (arr[pre] <= arr[cur]) break;              // 中位数没掉，不用合并
    s = size[pre] + size[cur];
    cur = merge(pre, cur);
    while (s > (i - from[pre] + 1 + 1) / 2) {     // 大根堆只保留到中位数
        cur = pop(cur); s--;
    }
    from[cur] = from[pre]; to[cur] = i; size[cur] = s;
    stackSize--;
}
```

`(len + 1) / 2` 是该块保留的个数：合并后堆里只剩**较小的 ⌈len/2⌉ 个**，大根堆的堆顶就是**第 ⌈len/2⌉ 小的数**（下中位数）。最后每块的堆顶值写回 `from..to` 区间，`B[i] = ans[i] + i`。

**边界与易错**：
- **保留的是较小的一半，不是较大的一半**：`while (s > (len+1)/2) pop(cur)` 里 `pop` 删的是**最大值**，所以剩下的是小的一半，堆顶是下中位数。方向弄反会让整块取到最大值，代价直接错。
- `A[i]` 最大 `2^32-1`，`A[i] - i` 必须用 `long long`；`llabs` 求差。
- 输出两段：先打印最小代价，再打印整个 `B`；`B[i] = ans[i] + i`。
- 洛谷上同逻辑的 Java 版空间不够（原文件注释说明），C++ 版能过；本实现把 `FastReader/FastWriter` 保留为嵌套 struct，底层换 `fread/fwrite`。
- 合并不变量：**栈里的 `from` 是块在原数组里的左端点**，合并后要让 `from[cur] = from[pre]`，否则区间写回会错位。

**自测**：输入

```
4
3 1 4 1
```

手推：`A' = 2, -1, 1, -3`，三块一路合并成一块，中位数 = 第 2 小的 `-1`，代价 `|2+1| + 0 + |1+1| + |-3+1| = 3+0+2+2 = 7`，`B = B'+i = 0 1 2 3`（严格递增）。预期第一行 `7`，第二行 `0 1 2 3`。**本次已运行，输出 `7` 和 `0 1 2 3`，两版一致。**

**复杂度**：每个元素最多被合并一次、弹一次，总计 O(n log n)；空间 O(n)。

---

## 八、FollowUp：可并堆2（P11266）

**关键观察**：这是课上没讲、但完全由课上代码拼出来的模版题。它把「集合」当成**有名字的堆**：`root[x]` 记录集合 `x` 当前的堆头编号，于是「把集合 y 合并到集合 x」不再需要 `find`，直接 `merge(root[x], root[y])`。四种操作里有两种要动树中间（删任意元素 `y`、把 `y` 改小），所以必须用上一题的 `remove` + `up[]`。

**关键一步**：每个操作之后都要**把新堆头的并查集与 `up` 洗干净**：

```cpp
// op 0：集合 x 中删掉元素 y
root[x] = remove(y);
if (root[x] != 0) { father[root[x]] = root[x]; up[root[x]] = 0; }

// op 2：集合 y 并入集合 x
root[x] = merge(root[x], root[y]);
if (root[x] != 0) { father[root[x]] = root[x]; up[root[x]] = 0; }

// op 3：集合 x 中元素 y 改小为 z
int h = remove(y);
num[y] = z;
father[y] = y;                 // y 重新成为单点堆
root[x] = merge(h, y);
if (root[x] != 0) { father[root[x]] = root[x]; up[root[x]] = 0; }
```

**边界与易错**：
- 因为「改值只可能变小」，`y` 改小之后**直接当单点堆合并**就行，不用做「向下调整」。
- `root[]` 是集合编号到堆头的映射，**集合 y 从此作废**（题目保证以后不会再有以 y 做编号的操作）。
- 小根堆的 tie-break 是「值相同按编号小」，和模版1 一致。
- `MAXN = 1000001`（n、m 到 10⁶），必须快读；输出只在 `op 1` 发生。
- `remove` 里的 `for` 修 `dist` 那段和断罪者完全一样，是同一份代码。

**自测**：输入

```
2 3
5 9
1 1
2 1 2
1 1
```

手推：`1 1` 打印集合 1 的最小值 5；`2 1 2` 把集合 2 并入集合 1（最小值仍是 5）；`1 1` 再打印 5。预期 `5`、`5`。**本次已运行，输出 `5 5`，两版一致。**

**复杂度**：每次操作 O(log n)，总计 O((n+m) log n)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类 → struct | 原 Java 类是 `class` + `static` 成员，C++ 用 `struct` + `inline static`；14 个实现能同时 include 进 `tests.cpp` 而不冲突 |
| 数值类型 | 断罪者、派遣、数字序列里的 `long` 全部换 `long long`（派遣答案可达 10¹⁴，数字序列 `A[i]-i` 会超 int） |
| 命名冲突 | 局部变量 `max` 遮蔽 `std::max` → 改名 `mx`；字段 `stack` 与 `std::stack` 同名 → 改名 `sta`（153/155 同样处理） |
| 读入到 EOF | `StreamTokenizer` 读到 `null` → C++ `while (std::cin >> n)`（猴王） |
| 快读快写 | 罗马游戏（n=10⁶）、断罪者（n=2×10⁶）、可并堆2（m=10⁶）保留 `FastReader/FastWriter`，底层 `fread/fwrite`；末尾必须 `flush()` |
| 原版 bug | 罗马游戏的 `readString` 读到文件尾（`readByte() == -1`）会死循环，C++ 版补了 `cur != -1`；模版1 的 `father[head]` 类写入统一加 `if (head != 0)` |
| 2 号文件 | 每题的 `*2.cpp` 是原作者的 C++ 版（整段代码以注释写在 Java 文件里），逻辑与 1 版完全一致，用来对照字段名 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译（先设临时目录）：

```powershell
$env:TMP="$PWD\tmpdir\tmp"; ../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall <file> -o tmpdir\b154\<name>.exe
```
  - 本集 14 个实现文件全部 **0 error、0 warning**。
  - `tests.cpp` 加 `"-Wl,--stack,268435456"` 编译，0 error、0 warning。
- `tests.cpp` 本次实跑（2.8 s）原样输出：
  ```
  class154 tests start
  P3377 / P2713 leftist templates ok
  P4971 convict ok
  P1456 monkey king ok
  P1552 dispatch ok
  P4331 number sequence ok
  P11266 followup ok
  all pass
  ```
  测试分组（从 `tests.cpp` 的 `main` 读出来的实际调用）：`handLeftist` 手算 + `bruteLeftist` 400 轮随机 vs multiset + `edgeLeftist` 边界 + `bigLeftist`（模版1 用 10⁵、模版2 用 10⁶）；`bruteConvict` 300 轮 + `bruteConvictOps` 400 轮 + `bigConvict`；`bruteMonkey` 400 轮 + `bigMonkey`；`bruteDispatch` 400 轮 + `bigDispatch`；`bruteNumberSequence` 300 轮 + `edgeNumberSequence`；`bruteFollowUp` 400 轮 + `bigFollowUp`。
- main 实跑（每题的 1 版与 2 版输出逐字节相同）：
  - `Code01_LeftistTree1`：`1`、`-1`、`3`
  - `Code01_LeftistTree3`：`1`、`3`、`0`
  - `Code02_Convict1`：`Hell 400`
  - `Code03_MonkeyKing1`：`10`、`15`
  - `Code04_Dispatch1`：`30`
  - `Code05_NumberSequence1`：`7` / `0 1 2 3`
  - `FollowUp1`：`5`、`5`
- 待核实：
  - 洛谷 P3377/P2713/P4971/P1456/P1552/P4331/P11266 的链接按旧稿与本集 cpp 文件头注释交叉核对，未逐字打开题面核对。
  - 数字序列的「下中位数」结论由本次实跑反推确认（`4 / 3 1 4 1` 得到 `B = 0 1 2 3`，代价 7），与旧稿「取中位数」的说法一致；写成 ⌈len/2⌉ 小的数是为了让「保留较小一半」这句话可验证。
- 没有改 `cpp/` 下任何文件。

</details>
