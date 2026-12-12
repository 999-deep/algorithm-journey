# 153【挺难】Splay树

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

有序表专题的第六讲，主角是 **Splay 树**。整个结构的核心只有一个动作：**提根（splay）**——
把任意节点通过一串旋转顶到根（或顶到某个节点下面），全程不破坏搜索二叉树的性质。
提根分三种情况：**zig**（上升一步就到）、**zig-zig**（爷爷、父亲、当前点一字型，父亲先上、当前点再上）、
**zig-zag**（之字型，当前点连上两次）。PPT 用势能分析法（Φ 函数，网上戏称「黑魔法」）证明：
n 次操作总时间 O(n log n)，单次可以看作均摊 O(log n)。

用法分两层。第一层是当**普通有序表**用：Code01 是六种操作的模版题（P3369），FollowUp 是它的
**强制在线加强版**（P6136，参数用 `^ lastAns` 加密，离线做不了）。第二层是当**区间结构**用：
把序列按下标建成平衡树，用「第 k 名」定位区间端点，用懒标记处理翻转/赋值/求和——
Code03 文艺平衡树（区间翻转）、Code04 书架（把元素搬到别的位置）、Code05 维护数列（翻转 + 赋值 +
求和 + 最大子段和，全套懒更新）。ShowDetail 是课上那个实验：造一条 1000 长的链，把最下面节点提根，
看高度掉多少。

PPT 还特意列了注意点，其中三条最实用：**不管插入、删除、查询，都要保证有提根操作**（否则长链不缩）；
**慎用递归**（提根只保证长链变短，不保证没有长链，递归还会爆栈）；**大多数时候 Splay 可以被 FHQ Treap 替代**，
本集所有题都能用 FHQ Treap 做，Splay 真正不可替代的地方是 Link-Cut Tree（【挺难】阶段讲）。

本集所有题都是**洛谷 ACM 模式**（自己读输入），只有 ShowDetail 是自测程序（无输入，打印实验数据）。

## 文件索引

| 题目 | 平台 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| Splay 实现普通有序表（六操作） | 洛谷 P3369 | [Code01_Splay1.cpp](../cpp/class153/Code01_Splay1.cpp)、[Code01_Splay2.cpp](../cpp/class153/Code01_Splay2.cpp) | 首行 `n`；接着 n 行 `op x`（1 加 / 2 删 / 3 查排名 / 4 查第 x 名 / 5 前驱 / 6 后继），3~6 各输出一行 |
| 郁闷的出纳员 | 洛谷 P1486 | [Code02_FrustratedCashier1.cpp](../cpp/class153/Code02_FrustratedCashier1.cpp)、[Code02_FrustratedCashier2.cpp](../cpp/class153/Code02_FrustratedCashier2.cpp) | 首行 `n limit`；接着 n 行 `op x`（I / A / S / F）。F 各输出一行，最后输出一行「离职人数」 |
| 文艺平衡树 | 洛谷 P3391 | [Code03_LiteraryTree1.cpp](../cpp/class153/Code03_LiteraryTree1.cpp)、[Code03_LiteraryTree2.cpp](../cpp/class153/Code03_LiteraryTree2.cpp) | `n m`；接着 m 行 `l r`。输出翻转完的整个序列（空格隔开） |
| 书架 | 洛谷 P2596 | [Code04_Bookcase1.cpp](../cpp/class153/Code04_Bookcase1.cpp)、[Code04_Bookcase2.cpp](../cpp/class153/Code04_Bookcase2.cpp) | 首行 `n m`；第二行 n 个数的排列；接着 m 行 `Top s` / `Bottom s` / `Insert s t` / `Ask s` / `Query s`。Ask、Query 各输出一行 |
| 维护数列 | 洛谷 P2042 | [Code05_MaintainSequence1.cpp](../cpp/class153/Code05_MaintainSequence1.cpp)、[Code05_MaintainSequence2.cpp](../cpp/class153/Code05_MaintainSequence2.cpp) | 首行 `n m`；第二行 n 个数；接着 m 行 `INSERT` / `DELETE` / `MAKE-SAME` / `REVERSE` / `GET-SUM` / `MAX-SUM`。GET-SUM、MAX-SUM 各输出一行 |
| 普通有序表（强制在线加强版） | 洛谷 P6136 | [FollowUp1.cpp](../cpp/class153/FollowUp1.cpp)、[FollowUp2.cpp](../cpp/class153/FollowUp2.cpp) | 首行 `n m`；第二行 n 个数；接着 m 行 `op x`（x 已用 `^ lastAns` 加密）。最后输出所有查询答案的异或和 |
| 提根实验（无 OJ） | 无平台，自测 | [ShowDetail.cpp](../cpp/class153/ShowDetail.cpp) | 无输入。分别造一字型、之字型 1000 长链，打印各自 splay 前后的树高 |

> 每个 `*2.cpp` 对应源 java 里同名的 `*2.java`；那几份 java 全文只有 `package class153;` 和一段
> **被整体注释掉的 C++ 参考实现**，转写时按它恢复成可编译的第二版，并把原文原样留在文件开头的注释里。
> 所以 `*1` 用的是 `father / left / right / size` 原名，`*2` 用的是参考稿的 `fa / ls / rs / siz`。

## 题目1 Splay 实现普通有序表（P3369）

**题意**：维护一个可重集合，六种操作——加 x（重复算多个）、删 x（只删一个）、查 x 的排名（比 x 小的个数 + 1）、
查第 x 名的数、查前驱、查后继。操作数 ≤ 10^5，`|x| ≤ 10^7`。

**思路**：按 key 建搜索树（左 < 头 ≤ 右），**每次插入完把新节点提根，每次查询完把最后访问到的节点提根**。
提根不是装饰：它把刚访问的路径压平，长链才没有机会一直长下去，势能分析才成立。

**关键操作**

- `rotate(i)`：i 上升一步。四种指针改动——父的两个儿子之一被换掉、i 的一个儿子过继给父、
  爷爷的对应儿子改成 i、两个 father 重指；最后 `up(f)`、`up(i)`。
- `splay(i, goal)`：`while (father[i] != goal)`，若 `father[father[i]] != goal` 就看 i 和父是不是同一侧：
  同侧先转父（zig-zig），异侧先转自己（zig-zag），然后再转自己一次；`goal == 0` 时顺手 `head = i`。
- `find(rank)`：按 `size[left[i]]` 找中序第 rank 个节点，**故意不提根**——因为 `remove` 里要用它定位，
  提了根就把后面的结构搞乱了。
- `remove(num)`：巧劲在这两行——`kth = rank(num)`，如果 `kth != rank(num + 1)` 说明 num 在树里
  （排名变了就说明 num+1 的位置被它顶开了）。要删时 `find(kth)` 提根到 i：左空或右空就直接把另一边当头；
  两边都有就 `find(kth + 1)` 找中序后继 j，`splay(j, i)` 让 j 变成 i 的右儿子（此时 j 必无左子树），
  再把 i 的左子树整棵挂到 j 左边。
- 三个查询（rank / pre / post）都用 `last` 记下循环里最后访问的节点，循环结束 `splay(last, 0)`。

**复杂度**：每次操作均摊 O(log n)，空间 O(n)（`MAXN = 100001`）。

**易错点**

- `rotate` 里 `sonf = lr(f)` 必须在动指针**之前**算好；等 `father[f]` 改了再算就判断错边。
- `add` 里比较写的是 `key[i] <= num` 走右边，等号归右，和「左 < 头 ≤ 右」配套；改成 `<` 会让重复值堆在左边，
  和 `find` 的 `size[left]+1` 语义打架。
- `remove` 删完可能是空树（`head == 0`），原 java 还是无条件 `father[head] = 0`，等于把 0 号当普通节点写了一下。
  这次写进去的值恰好也是 0，不会当场炸，但破坏了「0 号永远是空」的约定；C++ 版加了 `head != 0` 的判断。
- `find` 返回 0 表示没找到；调用方（`index`、`remove`）都默认它一定找得到，别在空树上查。

**移植要点**：原 java 的 `left / right / size` 和标准库名字撞，所以这个文件**不写 `using namespace std;`**，
一律显式 `std::`，数组名原样保留。`2` 版换成 `fa / ls / rs / siz`，并把 `rank()` 改名 `getRank()`
（`std::rank` 在 `<type_traits>` 里有同名模板，避开省事）；主循环写成 `for (i = 0; i < n; i++)`。
两个版本逻辑一致，`remove` 都加了 `head != 0` 判空。

## 题目2 郁闷的出纳员（P1486）

**题意**：最低薪水 `limit`。四种操作：`I x` 新人入职（`x < limit` 不入职、也不算离职）、`A x` 全员加薪、
`S x` 全员降薪（降完低于 `limit` 的立刻离职）、`F x` 查第 x 多的工资（人不够打 -1）。
最后输出整个过程中离职了多少人。

**思路**：**树上不存绝对工资，存相对值**。全局偏移 `change` 记「所有人一共加了多少」，
节点里存的是 `真实工资 - change`。于是 `A` / `S` 只改一个数，O(1)：

- `I x`：`x >= limit` 才 `enter++`，然后 `add(x - change)`。
- `A x`：`change += x`；`S x`：`change -= x`，紧接着 `departure()`。
- `departure()`：门槛换算成相对值 `limit - change - 1`，在树上找「大于它的最小节点」ans
  （一路 `key[i] > num ? 记 ans 往左 : 往右`）。`ans == 0` 说明全都不够，`head = 0`；
  否则 `splay(ans, 0)` 把它提根，`left[head] = 0` 一刀切掉整棵左子树，`up(head)`。
- `F x`：第 x 多 = 第 `size - x + 1` 小，`index(k)` 找出来再加 `change`。
- 最后输出 `enter - size[head]`：入职过的人数减去还活着的。

**关键点**：`index(x)` 这里写成了非递归的「边找边记 last」，命中时把 `i` 置 0 退出循环，
最后 `splay(last, 0)`、返回 `key[last]`——和题目1 的 `find + splay` 是同一件事，只是不返回 0 而是直接给值。

**复杂度**：每次操作均摊 O(log n)；`departure` 一次 O(log n)，而每个节点一辈子只会被切掉一次，
整体仍是 O((n + m) log n)。空间 O(n)（`MAXN = 300001`）。

**易错点**

- 门槛必须是 `limit - change - 1`：题面是「低于 limit 就离职」，所以等于 limit 的得留下。
- `S` 之后必须立刻 `departure()`；`A` 之后不用（加薪不可能减员）。
- `F` 判断人数用 `size[head]`（当前人数），不是 `enter`（历史入职数）。
- `I` 的时候 `x < limit` 的人**既不入树也不计入 enter**，否则最后的离职数会多算。

**移植要点**：原 java 用 Kattio 逐 token 读（操作是字符串），C++ 直接 `cin >> string`。
同样不写 `using namespace std;`。`2` 版 `F` 分支写成 `else if (op == "F")` 而不是裸 `else`，
读起来更明确，行为一样。

## 题目3 文艺平衡树（P3391）

**题意**：长度为 n 的序列，初始是 `1..n`；k 次操作，每次把 `[l, r]` 上的数整体翻转；最后输出整个序列。
`1 ≤ n, k ≤ 10^5`。

**思路**：这是「区间操作」的标准起手式——**按下标建树 + 两头各加一个哨兵 + 把区间夹出来**。

- 建树：`add(0)`、`add(1..n)`、`add(0)`。两个 0 是哨兵，永远不参与翻转，作用是把「区间端点的前一个/后一个」
  变成永远存在的节点，`find(l-1)`、`find(r+1)` 就不会越界。
- 翻转 `[l, r]`（传进来的 l、r 已经 +1 映射过）：`i = find(l-1)`，`j = find(r+1)`，`splay(i, 0)`、`splay(j, i)`。
  此时 j 是 i 的右儿子，**`left[right[head]]` 正好就是 [l, r] 这一段**，对它 `rev ^= 1` 就完事，O(1)。
- `down(i)`：翻转懒标记——交换左右儿子、把标记异或给两个孩子、清自己的标记。
- 输出走**迭代中序**（显式栈 `sta[]`），因为一路要 `down` 才能保证顺序对。

**关键点**：这棵树已经**不是按 key 排序**了，是按**位置（中序）**。所以 `find(rank)` 必须一路 `down(i)`，
不然左右儿子是翻转前的旧结构，找出来的「第 rank 个」就是错的。

**复杂度**：每次翻转均摊 O(log n)，输出 O(n)，空间 O(n)（`MAXN = 100005`）。

**易错点**

- `find` 里忘了 `down` 是这个题最典型的错：`size` 不受翻转影响，所以**代码不会崩、排名也不越界**，
  但走到的是反的子树，答案静默错掉。
- 翻转整段只打标记，不要真去递归交换（那是 O(区间长)）。
- 输出要掐掉两个哨兵：main 里从 `ans[2]` 打到 `ans[ai-1]`。
- `add` 是「追加到最右」的写法（`right[head] = cnt` 再 splay），前提是插入顺序就是 1..n，别拿它去乱插。

**移植要点**：原 java 的 `boolean[] reverse` 和同名方法 `reverse` 在 C++ 里不能共存（还和 `std::reverse` 撞名），
数组改名 `rev`、方法名保留；`int[] stack` 和 `std::stack` 撞名，改名 `sta`。原 java 里递归版 `inorder` 被注释掉了，
C++ 版两个都留着（注释写明递归有爆栈风险），main 调迭代版。

## 题目4 书架（P2596）

**题意**：一个 1..n 的排列，五种操作：`Top s` 把 s 挪到最左、`Bottom s` 挪到最右、
`Insert s t` 把 s 挪到 `rank + t` 的位置（t 可正可负）、`Ask s` 问 s 左边有多少个数、`Query s` 问第 s 位是谁。
保证操作合法。`1 ≤ n, m ≤ 80000`。

**思路**：还是按位置建树 + 两头哨兵，但多了一个关键数组 **`pos[s]`：数字 s 在树里的节点编号**。
有了它，所有「以 s 为主体」的操作都不用先查排名，O(1) 就能定位到节点。

- `ask(s)`：`i = pos[s]`，`splay(i, 0)`，返回 `size[left[i]]`——提到根后左子树就是所有「排在它前面」的数字。
- `query(s)`：`find(s)` + splay + 返回 `num`。
- `move(a, b)`：把**位置 a** 的节点搬到**位置 b**（b 是目标位置，不是偏移量）。
  先从原位置夹出来：`find(a-1)`、`find(a+1)`，splay l 到根、r 到 l 下面，`left[r]` 就是 a 那个单节点子树，
  摘下来（`left[r] = 0` 并 `up` 两层）；再到新位置：`find(b-1)`、`find(b)`，splay 之后把它挂成 `left[r]`，
  `father[i] = r`，再 `up` 两层。
- main 里五种操作统一先 `rank = ask(s) + 1`（1-based 位置），然后：
  `Top = move(rank, 2)`（2 是最左的**真实**位置，1 是左哨兵）、`Bottom = move(rank, n-1)`、
  `Insert = move(rank, rank + t)`、`Ask` 输出 `rank - 2`、`Query` 输出 `query(s + 1)`。

**复杂度**：每次 O(log n) 均摊，空间 O(n)（`MAXN = 80005`）。

**易错点**

- `pos[]` 只在 `add` 时写一次就够了：`move` 只改指针、不改节点编号，所以映射一直有效。
- `Ask` 的输出是 `rank - 2`：`rank = ask + 1` 是 1-based 位置，而 1 号位被左哨兵占了，
  所以「左边有几个真实数字」= 位置 - 2，不是 -1。
- `Insert` 的 t 是**偏移**，`Bottom` / `Top` 传的 b 是**绝对位置**，两种语义别混。
- n == 1 时 `Insert s 1` 会让 b 落到哨兵上，`find(b)` 返回 0，`splay(0, ...)` 里 `father[0]` 自成环、
  循环退不出来。题面保证合法，C++ 版还是在 `move` 开头加了 `a/b ∈ [2, total-1]` 的防御（越界就只把 a 提根，
  不搬），java 原版没有这段。

**移植要点**：`move` 和 `std::move` 同名、`left / right / size` 和标准库撞名，所以不写 `using namespace std;`。
`2` 版换成 `fa / ls / rs / siz`，防御那段两版都有。

## 题目5 维护数列（P2042）

**题意**：一个数列，六种操作：`INSERT posi tot ...`（在 posi 后面插 tot 个数）、`DELETE posi tot`、
`MAKE-SAME posi tot c`（区间赋成 c）、`REVERSE posi tot`（区间翻转）、`GET-SUM posi tot`、
`MAX-SUM`（整个数列的**非空**子数组最大和）。任何时刻数列里最多 5×10^5 个数，但插入总数很大，
所以**总空间必须和「当前数量」有关**，不能按插入总数开节点。

**思路**：区间操作的完全体。框架和题目3 一样（按位置建树 + 两头哨兵 + 夹出区间），
多的是**每个节点维护四个区间信息 + 两套懒标记 + 一个回收池**。

**状态定义**

- `sum[i]`：区间和。
- `pre[i]`：前缀最大和（**可以为空**，所以最小是 0）。
- `suf[i]`：后缀最大和（可以为空）。
- `all[i]`：子数组最大和（**不能为空**）。
- `update[i] / change[i]`：区间赋值懒标记；`rev[i]`：区间翻转懒标记。
- `space[] + si`：节点编号池。`si` 从 `MAXN-1` 往下发，删除时把整棵子树的编号还回去。
- `arr[]`：待插入的数先读进来，`build` 再按中位递归建一棵尽量平衡的树。

**关键操作**

```
up(i):
  size[i] = size[l] + size[r] + 1
  sum[i]  = sum[l] + sum[r] + num[i]
  all[i]  = max(all[l], all[r], suf[l] + num[i] + pre[r])
  pre[i]  = max(pre[l], sum[l] + num[i] + pre[r])
  suf[i]  = max(suf[r], suf[l] + num[i] + sum[r])

setValue(i, v):  sum = size*v; all = max(sum, v); pre = suf = max(sum, 0); update = true; change = v
setReverse(i):  交换 pre / suf；rev ^= 1
down(i):        先下发赋值（左右儿子都 setValue），再下发翻转（交换左右儿子 + setReverse 两个孩子）
```

- **夹区间**：`l = find(posi-1)`、`r = find(posi+tot)`，`splay(l, 0)`、`splay(r, l)`，
  此时 `left[r]` 就是 `[posi, posi+tot-1]` 这一段。五种区间操作都套这个壳。
- **INSERT**：把 tot 个数读进 `arr[1..tot]`，`build(1, tot)` 建好整棵子树，直接挂到 `left[r]` 上。
  不要一个一个 `add`——那样是 tot 次 O(log n) 而且可能退化成链。
- **DELETE**：`recycle(left[r])` 把编号全还回 `space`，再 `left[r] = 0`。
- **MAX-SUM**：`all[head]`。
- `all[0] = -INF`（其余数组 0），配合两个 `-INF` 哨兵，才能保证「非空」这个约束在跨区间合并时不出错。

**复杂度**：每次 O(log n) 均摊；`build` O(tot)；`recycle` O(子树大小)，但每个节点只被回收一次，
均摊下来总 O(节点数)。空间 O(5×10^5)（`MAXN = 500005`）。

**易错点**

- `all[0] = -INF` 一定要在初始化里设，否则空子树会贡献 0，`MAX-SUM` 在「全是负数」时错答 0。
- `setValue` 里是 `all = max(sum, v)`（= `max(size*v, v)`），不能只写 `sum`：`v` 为负时整段都选不了，只能选一个。
- 区间赋值会覆盖数值，但**不要顺手把 `rev` 清掉**——结构上还翻着呢；`down` 里赋值在前、翻转在后。
- **翻转不改变 `all`**，只交换 `pre / suf`；顺手把 `all` 也换或重算属于白费。
- `DELETE` 必须回收编号，不然按插入总数开节点会爆内存；`recycle` 原 java 是递归（删长链直接爆栈），
  C++ 改成显式栈 `stk[]`。
- 方法名 `delete` 是 C++ 关键字 → 改名 `remove`。
- main 里 `posi` 要 `+1`（左哨兵偏移），`arr[1]`、`arr[n+2]` 是 `-INF` 哨兵。

**移植要点**：原 java 的 `FastReader / FastWriter` 是纯 IO 包装，C++ 用 `cin / cout` 加解绑代替，没有逐行搬。
`boolean[] reverse` → `rev`，`delete` → `remove`，`recycle` 递归 → 迭代。整套结构的初始化叫 `initAll()`
而不是 `init()`，因为「发一个节点」的方法已经叫 `init(int val)` 了（名字保留原样）；
`initAll` 还要复位 `space`、`si`、`head` 和 `all[0]`，否则 tests 里不能反复跑。

## 题目6 强制在线加强版（P6136）

**题意**：和题目1 一样的六种操作，但输入被异或加密：真实参数是 `x ^ lastAns`（`lastAns` 是上一次查询类操作的答案）。
最后不打印每个答案，而是打印**所有查询答案的异或和**。数据规模更大（`MAXN = 2000001`）。

**思路**：代码就是题目1 的模版，只改两处——读进来先 `x ^= lastAns`；查询时 `lastAns = 答案`，同时 `ans ^= lastAns`。
插入、删除不更新 `lastAns`。

**关键点**：加了这个加密，就**不能离线**了（不能先把所有操作读进来排序、也不能用需要预读的结构），
这也是这道题存在的意义——逼你用真正的在线平衡树。C++ 里 `cin` 直接读就行，原 java 那套 `StreamTokenizer` 不必移植。

**复杂度**：均摊 O(log n) per op，空间 O(n)。

**易错点**

- `x ^ lastAns` 必须在**用之前**做，且只能用上一轮的答案（这一轮的答案算出来之后才更新）。
- 只有 3/4/5/6 更新 `lastAns`；1/2 不是查询。
- 最终输出是异或和，不是最后一个答案。

**移植要点**：`2` 版沿用 `fa / ls / rs / siz`，`rank()` 叫 `getRank()`；两个版本都对 `remove` 加了删空判空。
原注释说「这个文件课上没有讲」，所以它是模版的加强练习，不是新算法。

## 题目7 提根实验（ShowDetail，无 OJ）

**题意**：无输入。造两种 1000 个节点的长链——**一字型**（每个节点只有右儿子）和**之字型**（左右交替往下），
各自把最下方的节点 splay 到根，打印前后的树高。

**思路**：`build1` 顺着编号一路挂右儿子，`size[cnt] = r - i + 1` 直接手算（链上每个节点右边还剩多少个）；
`build2` 递归造之字：当前左端点当根，右端点当根的右儿子，中间的 `[l+1, r-1]` 递归挂到右端点的左边。
`splay(cnt, 0)` 把最后一个节点（也就是最深的那个）提根，`height` 递归量高度。

**复杂度**：构造 O(n)，一次 splay 是 O(n) 次旋转（均摊视角下这种单次操作是 O(log n) 摊还，但单看这一次是 O(n)），
量高度 O(n)。

**实测结果**（本次运行 `ShowDetail.exe`）：一字型 1000 → **502**，之字型 1000 → **501**。正好对上 PPT 那句
「不管什么样的长链，底层节点提根到头节点后，长链高度几乎会减少一半」。

**易错点**：`build2` 里 `up` 的顺序是先子后父（先 `up(c)` 再 `up(h)`）；`splay(cnt, 0)` 依赖「最下方节点是最后分配的编号」，
换成别的构造方式这个前提就没了。

**移植要点**：无输入输出格式；`left / right / size` 撞名，同样不写 `using namespace std;`。

## C++ 移植要点（与原 Java 的关键差异）

- **类内静态数组**统一写成 `static const int MAXN = ...` + `inline static 类型 arr[MAXN]`，不再写类外定义；
  `head / cnt / si / change / enter` 这类全局状态也用 `inline static`，这样 `tests.cpp` 能直接读写 `T::head`、`T::size[i]`
  （原 java 是 `public static`）。
- **`#ifndef NO_MAIN` 包住 main**：13 个文件都要能被 `tests.cpp` 用 `#define NO_MAIN` + `#include` 进来；
  除 ShowDetail 之外的 12 个都保留洛谷 ACM 输入，ShowDetail 保留「跑实验」的 main。
- **名字冲突是本集最大的移植工作量**，一共六处：`left / right / size`（跟 `std::left` 之类以及成员同名）、
  `reverse`（跟 `std::reverse` 撞，而且 java 里 `boolean[] reverse` 和同名方法能共存、C++ 不能）、
  `stack`（跟 `std::stack`）、`move`（跟 `std::move`）、`delete`（C++ 关键字）、`rank`（跟 `std::rank`）。
  处理办法统一是：**不写 `using namespace std;`，数组改名 `rev / sta`，方法改名 `remove / getRank`**。
- **IO**：原 java 的 `Kattio / StreamTokenizer / FastReader + FastWriter` 都是纯包装，C++ 用
  `ios::sync_with_stdio(false); cin.tie(nullptr);` 代替，不逐行移植。
- **递归爆栈**：Code05 的 `recycle`（删长链，深度能到 5×10^5）和 Code03 的 `inorder`（中序输出）都改成
  **显式数组栈迭代**；Code03 的递归版 `inorder` 保留在文件里但 main 不调。
- **顺手修掉的 java bug**：Code01 / FollowUp 的 `remove` 在删空时 `head == 0`，原 java 无条件
  `father[head] = 0` 会把 0 号哨兵写脏，C++ 加了 `if (head != 0)`。
- **防御性代码**：Code04 的 `move` 加了 `a / b` 落在哨兵上的越界判断（n == 1 执行 Insert 会触发），
  java 原版没有，属于「题目保证合法但加上更安心」。
- **可重复运行**：每个文件都有 `init()` / `initAll()`，把数组和 `head / cnt / si` 复位；
  Code05 的 `initAll` 额外复位 `space` 和 `all[0] = -INF`，不然 tests 第二轮就错。

## 正确性验证（如实写）

运行环境：目录里已经有编好的 `tests.exe`（`#define NO_MAIN` 后把 13 个 cpp 全部 `#include` 进来）。
本次直接运行 `.\tests.exe`：输出 `all pass`，退出码 0，耗时约 1.5 秒。它做的 7 组事：

1. Code01 两版六种操作 vs `std::multiset`：200 轮随机 + 样例 + 1e5 全等边界。
2. Code02 两版 vs 暴力 `vector` 模拟：120 轮随机 + 「全员离职」边界。
3. Code03 两版 vs `std::reverse`：150 轮随机 + 样例 + 2e3 + 1e5 边界。
4. Code04 两版五种操作 vs 暴力排列：150 轮随机 + 样例手算。
5. Code05 两版 vs 暴力 `vector` + Kadane：120 轮随机 + 官方样例 + 5e4 规模。
6. FollowUp 两版（含异或加密）vs `std::multiset`：60 轮 + 1e5 全等。
7. ShowDetail 两种长链提根高度实验（断言高度显著变小）。

另外单独跑了 `ShowDetail.exe`，实测 1000 → 502 / 1000 → 501。

**如实说明**：本机 PATH 里没有 `g++`，所以这次**没有重新编译**，跑的是仓库里已有的 `tests.exe`；
「13 个 cpp 都能 `-c` 过、`-Wall` 无警告」这类结论这次没有重新验证，只验证了产物行为和源码内容。
Code01/02/03/04/05/FollowUp 的 `*1` 与 `*2` 逻辑一致，个别写法不同（Code05 的 `splay` 把 `f / g` 挪进循环、
Code02 的 `F` 分支写成 `else if`），不是算法差异。

## 本集小结

- Splay 的全部内容是**提根**：zig / zig-zig / zig-zag 三种情况，加一个 `goal` 参数就能「提到某个节点下面」，
  这也是它后面能撑起 Link-Cut Tree 的原因。
- **每次操作都要提根**，包括查询。这不是优化，是正确性/复杂度的一部分——否则长链不缩，均摊 O(log n) 不成立。
- 当**有序表**用：靠 `key` 排序 + `size` 找第 k 名，删除靠 `rank(num)` 和 `rank(num+1)` 对比判断存在性。
- 当**区间结构**用：靠**位置**（中序）排序，两头加哨兵，`splay(l-1)` + `splay(r+1, l-1)` 夹出区间，
  然后一个懒标记解决翻转（题目3、4），或者四个区间信息 + 赋值/翻转两套标记解决维护数列（题目5）。
- 区间题的懒标记和线段树一个套路，只有一条额外规矩：**`find` 一路都要 `down`**，否则结构是旧的。
- 工程上两个坑：`delete / move / reverse / stack / left / right / size / rank` 一堆名字和 C++ 撞；
  递归在这个结构上不安全（提根只让长链「变短」，没保证「没有长链」），回收和遍历都改迭代。
- 大势上 Splay 可以被 FHQ Treap 替代（本集所有题都能），它的独门价值在 LCT。