# 150【扩展】有序表专题3-替罪羊树

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

本集是「有序表」专题的第三讲，主角是**替罪羊树（Scapegoat Tree）**。PPT 给它的定位很直接：理解难度低、
代码容易写、常数时间好，实现常用功能的有序表非常推荐，**但扩展性相对较弱**。作为竞赛模版，它是
「必带四件套」之一（替罪羊树、Treap、FHQ Treap、Splay）。

整个专题的安排：AVL（148）→ 跳表（149）→ 替罪羊树（150，本节）→ 笛卡尔树/Treap（151）→
FHQ Treap（152）→ Splay（153）。Splay 是 Link-Cut-Tree 的基础，放到【挺难】阶段。

本集最特殊的地方是 PPT 第 4 页那句「重要更新！重要补充！」：前一版讲的**并没有错**，但要补上
「我实现的替罪羊树 vs 经典替罪羊树」的对比，并且补一份**不做词频压缩**的实现。于是原仓库 4 个文件：

- `Code01_ShowDetails.java`：课上实验代码，无输入，打印「平衡因子 = 0.7 时插 1~10000 的树高与重构节点数」；
- `Code02_ScapeGoat1.java`：替罪羊树**词频压缩版**，过洛谷 P3369；
- `Code02_ScapeGoat2.java`：同一套逻辑的 C++ 注释稿（原文件整体被 `//` 注释掉），转写时还原成可编译的 `struct`；
- `Better1.java` / `Better2.java`：**不压缩**版（删除只打死亡标记），过洛谷 P6136（强制在线加强版），
  同样是一份 Java、一份注释稿 C++。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 平衡因子实验：树高与重构节点数 | —（课上实验） | [Code01_ShowDetails.cpp](../cpp/class150/Code01_ShowDetails.cpp) | 无输入；输出 5 行统计 |
| 普通平衡树（词频压缩版，Java 转写） | [洛谷 P3369](https://www.luogu.com.cn/problem/P3369) | [Code02_ScapeGoat1.cpp](../cpp/class150/Code02_ScapeGoat1.cpp) | ACM：`n`，之后 `n` 行 `op x`；`op=3/4/5/6` 每行一个答案 |
| 普通平衡树（原 C++ 注释稿启用） | [洛谷 P3369](https://www.luogu.com.cn/problem/P3369) | [Code02_ScapeGoat2.cpp](../cpp/class150/Code02_ScapeGoat2.cpp) | 同上 |
| 普通平衡树（加强版，不压缩，Java 转写） | [洛谷 P6136](https://www.luogu.com.cn/problem/P6136) | [Better1.cpp](../cpp/class150/Better1.cpp) | ACM：`n m`，`n` 个数的初始序列，`m` 行 `op x`（**强制在线** `x ^= lastAns`），输出所有答案的异或和 |
| 普通平衡树（加强版，原注释稿启用） | [洛谷 P6136](https://www.luogu.com.cn/problem/P6136) | [Better2.cpp](../cpp/class150/Better2.cpp) | 同上 |
| 全题对拍 / 边界 / 不变量 | — | [tests.cpp](../cpp/class150/tests.cpp) | 暴力对拍 + 最大数据，输出 `all pass` |

六种操作（原题面，也是四个 java 顶部注释的原文）：

1. 增加 `x`，重复加入算多个词频；
2. 删除 `x`，如果有多个只删一个；
3. 查询 `x` 的排名 = 比 `x` 小的数的个数 + 1；
4. 查询排名为 `x` 的数；
5. 查询 `x` 的前驱 = 小于 `x` 的数中最大的，不存在返回整数最小值；
6. 查询 `x` 的后继 = 大于 `x` 的数中最小的，不存在返回整数最大值。

P3369：操作次数 `<= 10^5`，`-10^7 <= x <= 10^7`。P6136 在此基础上要求在线，答案用异或和输出。

---

## 一、平衡因子实验：0.7 是怎么来的（Code01_ShowDetails）

### 题目描述

没有输入。用 `ALPHA = 0.7` 的替罪羊树，依次插入 `1 ~ 10000`，打印**树的高度**和**累计重构节点数**，
让「平衡因子影响查询 / 重构两个代价」这件事变成可看的数字。

### 思路推导

PPT 第 3 页先说清平衡因子的定义：**以 `h` 为头的树，节点总数为 `n`，一旦左子树或右子树的节点数
`> α * n`，就认为树不平衡**；不平衡时中序收集树上所有节点，再用二分的方式重构整棵树，使其变成
标准的平衡树。

于是树上有两笔账：

- **查询代价**由树高决定 —— 树矮就快；
- **重构代价**由重构的节点总数决定 —— 重构得少就快。

平衡因子就是这两笔账的旋钮，原注释把两端讲得很清楚：

> 平衡因子范围是 (0.5, 1.0)，否则无意义
> 平衡因子等于 0.5 时，树高很小，查询效率高，但是重构发生很频繁
> 平衡因子等于 1.0 时，重构完全不发生，但是树高很大，查询效率低
> 保证查询效率、同时保证重构的节点总数不多，0.7 为最常用的平衡因子

`α` 与树高的关系可以这样估：允许的最坏情况是每次不平衡时「长子树」恰好是 `α·n`，也就是每层至少
按 `α` 的比率缩水，树高 `O(log_{1/α} n)`。`α` 越接近 0.5，树越矮但重构越勤；越接近 1，重构越少
但树可能退化成链。取 0.7，`1/α ≈ 1.43`，树高常数大概是 `log2 n / log2 1.43 ≈ 1.94 log2 n` 量级，
而重构频率被压到「`Ω(n)` 次插入才轮到一次大重构」，两边都不吃亏。

实验代码就多了一个 `cost` 累加器，在 `rebuild()` 里 `if (ci > 0) { cost += ci; ... }`，其它部分与
`Code02_ScapeGoat1` 一模一样；`deep(i)` 递归求树高。

实测（`1~10000` 顺序插入，`ALPHA = 0.7`）：

```
测试开始
插入数字 : 1~10000
平衡因子 : 0.7
树的高度 : 19
重构节点 : 181368
测试结束
```

`10000` 个节点的完美平衡树高是 `⌈log2 10001⌉ = 14`，实际 19 层，说明 `0.7` 允许的「胖瘦」差确实
存在；累计重构了 181368 个节点，平均每个数字被重构约 18 次 —— 但注意这是**总量**，单次 `add` 的
均摊代价仍然是 `O(log n)`，这个「总量除以操作数」正是均摊分析的直观证据。

### 状态定义

| 数组 | 含义 |
| --- | --- |
| `key[i]` | 节点 `i` 的 key |
| `count[i]` | 节点 `i` 的词频（重复 key 累加，删除减 1，减到 0 视为死亡） |
| `left[i] / right[i]` | 左右孩子编号，`0` 表示空 |
| `size[i]` | 子树里**数字总数**（含重复） |
| `diff[i]` | 子树里**不同 key 的个数**（`count > 0` 的节点数），**平衡判据用它** |
| `collect[] / ci` | 中序收集节点编号的数组与计数 |
| `top / father / side` | 本次操作中**最上方**的不平衡节点、它的父亲、它是父亲的左(1)还是右(2)孩子 |
| `cost` | 实验用：累计重构节点数 |
| `head / cnt` | 头节点编号、已用空间编号 |

### 转移（各操作的递推关系）

**`up(i)`（自底向上修正）**：

```
size[i] = size[left[i]] + size[right[i]] + count[i];
diff[i] = diff[left[i]] + diff[right[i]] + (count[i] > 0 ? 1 : 0);
```

**`balance(i)`（平衡判据）**：

```
return ALPHA * diff[i] >= max(diff[left[i]], diff[right[i]]);
```

注意判据里的 `n` 用的是 `diff`（不同 key 数），不是 `size`（数字总数）—— 这一选择直接决定了
`Code01 / Code02` 这套写法「同一 key 的重复副本不会触发重构」，是词频压缩版能成立的前提。

**重构（`rebuild`）**：`inorder(top)` 中序收集**只收 `count > 0` 的节点**，再 `build(1, ci)` 二分
重建；若 `father == 0` 说明 `top` 原来是整棵树的头，直接改 `head`，否则按 `side` 改父节点的左/右孩子。

**插入（`add`）**：沿 key 下降；`key[i] == num` 就 `count[i]++`；否则往左/右递归。**递归回来每层都
`up(i)`，并且只要 `!balance(i)` 就记下 `top/father/side`** —— 因为回溯是从下往上走的，最后一次
写入 `top` 的必然是最靠上的不平衡节点，这就是 PPT 说的

> 每次进行增加操作、删除操作后，只需找到最上方不平衡的位置，重构一次即可

**删除（`remove`）**：沿 key 下降找到 `key[i] == num` 就 `count[i]--`，回溯时同样 `up` + 记 `top`。
入口先判存在性：`rank(num) != rank(num + 1)` 才真的删（等价于「`num` 在集合里」）。

**查询**：`small(i, num)` 沿路径累加「比 `num` 小的数字个数」，`rank = small + 1`；
`index(i, x)` 按 `size[left] + count[i]` 与 `x` 比较决定往左 / 往右 / 命中；
`pre`、`post` 都转成 `rank` + `index`（`post` 用 `rank(num + 1)`）。

### 复杂度

单次 `add / remove`：下降 `O(树高)` + 可能一次重构。重构代价 = 被重构子树的节点数，而「触发重构的
子树至少长了一大截」，均摊到这次插入上是 `O(log n)`（与 PPT 第 3 页「单次查询代价 O(log n)、单次
调整的均摊代价为 O(log n)」一致）。空间 `O(MAXN)`。

### 易错点

- 判据里的 `n` 必须是 `diff`，写 `size` 会让重复 key 撑大分母，该重构时不重构；
- `balance` 的等号：写成 `>` 会让「恰好 α 倍」也重构，虽然正确但会多触发；与原文保持一致用 `>=`；
- `top/father/side` 每次操作前必须清零（`add` 里 `top = father = side = 0;`），否则会拿上一次的
  `top` 重构一棵不相干的子树；
- 重构只做一次，且必须用**最上方**的那个（`top` 被后写的覆盖）。

---

## 二、词频压缩版：一棵 key 唯一的树（Code02_ScapeGoat1 / Code02_ScapeGoat2）

### 题目描述

洛谷 P3369。PPT 第 3 页的原话给出了设计动因：

> 平衡树上最好没有重复的key，所以如果同一个key需要收集多次，需要增加词频信息，count数组
> 为了判断平衡，需要记录树上收集了多少个不同的key，diff数组
> 为了实现查询，需要记录树上一共收集了多少个数字，size数组

所以这版树的性质是：**一个 key 只占一个节点，重复出现记在 `count[i]` 上**。`diff` 记不同 key
个数（平衡判据），`size` 记数字总数（排名与第 k 小要用）。删除只是 `count--`，`count` 减到 0 的
节点变成「死亡节点」，留在树上不摘，等下一次重构时被 `inorder` 过滤掉。

### 思路推导

**为什么一定要 `diff` 和 `size` 两个量？** 因为这两类问题问的东西不一样：

- 「排名 / 第 k 小」问的是**数字**的序，重复算多个 → 靠 `size`（含重复）；
- 「树平不平衡」问的是**树形**，重复 key 挤在一个节点上并不增加树高 → 靠 `diff`。

这也是 PPT 反复强调的那条分界线：只看 `size` 能做排名，但用 `size` 判平衡会被重复 key 误导。

**为什么死亡节点可以留着不管？** `up` 里 `diff` 用 `count > 0 ? 1 : 0` 算，`inorder` 里
`if (count[i] > 0)` 才收集 —— 也就是说**所有逻辑都已经把 `count == 0` 的节点当空气**。它占着
一个左右指针的位置，仅此而已；重构时自然消失。省掉了「摘除节点、接孩子」这类最容易写错的代码，
这就是替罪羊树「代码容易写」的来源。唯一的代价是空间：`cnt` 只增不减，所以 `MAXN` 要留够
（`10^5` 次操作 → `MAXN = 100001`）。

**「最上方不平衡」为什么能一次搞定？** 设本次插入让 `top` 变胖，路径上所有祖先都可能因此失衡，
但**祖先的子树包含了 `top` 的子树**，把 `top` 整棵重构平衡后，祖先那侧的「胖孩子」尺寸只会变小、
不会变大，而它自身的 `diff` 没变 —— 所以祖先一定重新平衡。这就是「只重构最上方一次」的正确性，
PPT 用一句话概括：每次增删后只需找到最上方不平衡的位置，重构一次即可。

### 状态定义

与 Code01 完全相同，只是去掉了实验用的 `cost` 与 `deep`：

| 数组 | 含义 |
| --- | --- |
| `key[i]` | key（全树唯一） |
| `count[i]` | 词频；`0` 表示死亡 |
| `left[i] / right[i]` | 左右孩子 |
| `size[i]` | 子树数字总数（含重复） |
| `diff[i]` | 子树存活 key 数 |
| `collect[] / ci` | 中序收集 |
| `top / father / side` | 最上方不平衡位置及其父、方向 |
| `head / cnt` | 头节点、空间计数 |

### 转移

`up / balance / inorder / build / rebuild / add / remove` 与 Code01 的递推式一模一样（Code01 就是
从这份代码里长出实验的），差别只在查询函数与删除入口：

```
size[i] = size[left[i]] + size[right[i]] + count[i];
diff[i] = diff[left[i]] + diff[right[i]] + (count[i] > 0 ? 1 : 0);
balance(i): return ALPHA * diff[i] >= max(diff[left[i]], diff[right[i]]);
```

```
static int small(int i, int num) {          // 比 num 小的数字个数
    if (i == 0) return 0;
    if (key[i] >= num) return small(left[i], num);
    return size[left[i]] + count[i] + small(right[i], num);
}
static int rank(int num) { return small(head, num) + 1; }

static int index(int i, int x) {            // 第 x 小
    if (size[left[i]] >= x) return index(left[i], x);
    else if (size[left[i]] + count[i] < x) return index(right[i], x - size[left[i]] - count[i]);
    return key[i];
}
```

```
static void remove(int num) {
    if (rank(num) != rank(num + 1)) {   // 存在性判断：num 在集合里
        top = father = side = 0;
        remove(head, 0, 0, num);
        rebuild();
    }
}
```

`pre(num)`：`rank(num) == 1` 说明没有比它小的，返回 `INT_MIN`，否则 `index(rank(num) - 1)`。
`post(num)`：`kth = rank(num + 1)`，若 `kth == size[head] + 1` 说明没有比它大的，返回 `INT_MAX`，
否则 `index(kth)`。

### 复杂度

单次均摊 `O(log n)`，空间 `O(MAXN)`。PPT 强调替罪羊的「常数时间好」：没有旋转、没有随机数、
没有指针追逐的复杂分支，全部是数组下标，所以常数比 AVL 小（这也是 class148 里 AVL 需要 `-Wl,--stack`
调大栈的原因 —— 递归深度）；这里的递归深度是树高 `O(log n)`，很浅。

### 易错点

- `index` 里 `x` 减的是 `size[left[i]] + count[i]`，少了 `count[i]` 就会在重复 key 处错位；
- `post` 必须用 `rank(num + 1)`，用 `rank(num)` 会把等于 `num` 的自己算成后继；
- 删除入口的存在性判断不能省：`remove(i, ...)` 假设路径上一定能走到 `key == num`，否则会一路走到
  `i == 0` 然后访问 `key[0]`（虽然本题保证「删的数一定存在」，但 `tests.cpp` 里专门测了「删不存在
  的数不崩」，靠的就是这个入口判断）；
- `count` 减到 0 后不要试图「顺手摘掉节点」，摘节点要处理两孩子，是替罪羊树里最容易写出 bug 的地方，
  留着等重构更划算。

---

## 三、不压缩版：删除只打死亡标记（Better1 / Better2，P6136）

### 题目描述

洛谷 P6136，六种操作与 P3369 相同，但**强制在线**：每行读入的 `x` 要 `x ^= lastAns` 之后才是真正
的参数；最后输出**所有查询答案的异或和**。数据加强，`n, m <= 10^5`，需要 `FastReader` 级别的读入。

这一版的意义在 PPT 第 4、5、8 页：补充「我实现的替罪羊树 vs 经典替罪羊树」，并且给出**不做词频
压缩**的写法 —— 同一个值插入多次就占多个节点，删除只把 `alive[i] = false`，一个都不摘。

### 思路推导

**先说清「经典」和「我的」差在哪。** PPT 第 5 页把两条设计并排列出（原文列的 5 条对照）：

> 经典替罪羊树的设计
> 1，allSiz代表总节点数，aliveSiz代表存活节点数
> 2，某节点的左子树或右子树大小高于平衡因子，触发重构
> 3，某节点的子树中，存活节点的比例低于设定阈值，触发重构
> 4，重构时，去掉不平衡子树的所有死亡节点，留下存活节点
> 5，节点的allSiz需要维护，所以重构发生后，不平衡子树的上方祖先，需要重新遍历，修正allSiz
>
> 我的设计
> 1，只维护aliveSiz，不维护allSiz，新增节点时，aliveSiz + 1，删除节点时，aliveSiz - 1
> 2，某节点的左子树或右子树，只关注存活节点数，一旦高于平衡因子，触发重构
> 3，新增和删除之后，都可能触发重构，重构时，去掉不平衡子树的所有死亡节点，留下存活节点
> 4，新增和删除时，节点的aliveSiz可以正确更新，重构发生后，不用再次遍历上方祖先
> 5，重要剪枝：某棵子树的存活节点数是0，查询时直接无视，新增时该子树直接被新增节点替换

最实用的两条差异：

- **省掉 `allSiz`** → 重构之后不需要再沿着祖先链修正一遍尺寸（经典写法里这是必须的，因为
  `allSiz` 会因为「死节点被物理摘掉」而变）；只要 `aliveSiz` 在增删回溯时算对，重构后它本来就对。
- **重构成触发条件的一项** → 不做词频压缩时，删除会积累死节点，如果不主动清，死节点可能一直挂到
  整棵树重来。这份实现干脆让「失衡」同时承担「清理死节点」的职责：删除后也会走一遍
  `up + balance`，一旦某个祖先不满足 `α·aliveSiz >= max(aliveSiz[ls], aliveSiz[rs])` 就重构一次，
  顺手把死节点全扔掉。

**会不会残留一堆死节点，把重构拖慢 / 把查询拖成链？** PPT 第 6 页把担心的问题摆出来，第 7 页用
11 条把复杂度论证补齐（下面直接抄下来，这是本集最该背的部分）：

> 1，如果某棵子树中已经没有存活节点了，这样的子树完全不用触碰
> 2，我设计的替罪羊树中，不用触碰的子树直接无视，如下分析认为这些子树就是空树
> 3，因为每次新增/删除操作后，所有子树只关注存活节点的数量，并且满足平衡条件
> 4，`ALPHA * aliveSiz[i] >= max(aliveSiz[ls[i]], aliveSiz[rs[i]])`
> 5，假设树的存活节点数量是k，因为满足平衡条件，一条从上到下的路径中，存活节点数量是O(log k)
> 6，死亡节点必须有两个包含存活节点的儿子，否则一定会失衡并触发重构
> 7，如果树中有k个存活节点，那么提供连接作用的死亡节点最多有k-1个
> 8，死亡节点的连接方式，必然也是近乎平衡的，不会形成较长的链，不然也会触发重构
> 9，所以一棵子树中，存活节点数量O(k)，死亡节点数量O(k)，节点总量O(k)
> 10，所以一条从上到下的路径中，存活数量O(log k)，死亡数量O(log k)，节点总量O(log k)
> 11，所以我设计的替罪羊树和经典替罪羊树，复杂度一致，单次均摊O(log n)

第 6 条是整段论证的核心，值得展开：一个 `alive == false` 的节点，如果它的某一侧（比如左）**没有**
存活的孙子，那么左子树的 `aliveSiz` 就是 0，而它自己也不存活，于是它这棵子树的 `aliveSiz` 恰好等于
右子树的 `aliveSiz` —— 除非右侧也为 0，否则**它自己就失衡了**（`α·n >= n` 要求 `α >= 1`，不成立），
下一次回溯必然把这里当 `top` 重构掉。所以死节点要「活得久」，必须两侧都挂着活节点，它只能起
**连接**作用；而 `k` 个活节点之间的连接最多只有 `k-1` 条，死节点总量也就 `O(k)`。第 7 条就是这个
计数。第 8 条补上「连接不能连成链」：若某段死节点路径很长，说明某棵子树的活节点特别偏一侧，
同样会先触发重构。三条合起来就是「路径上活 `O(log k)`、死 `O(log k)`」，总 `O(log k)`。

**删的时候为什么要按排名删，而不是按 key 删？** 这是本文件注释里最值钱的一段（原文保留）：

> 因为替罪羊树会重构，所以值相同的一批节点，重构时假设选出的头为h
> 那么这批节点，有可能在h的左侧，也有可能在h的右侧
> 所以删除时，如果h已经被删，还要继续寻找其他key值相同的节点
> 此时只根据key值的大小关系，方向无法确定是左还是右
> 所以先求出目标的排名，再按排名删除，这样移动方向是确定的

换成代码就是：先算 `rank1 = rank(num)`、`rank2 = rank(num + 1)`，`rank1 != rank2` 才说明 `num`
存在；然后 `remove(root, 0, 0, rank1)` —— **按排名 `rank1` 这条路往下走**，第 `rank1` 个活节点就是
要删的那个 `num`。因为「排名」是按中序顺序数的，第 `rank1` 个活节点必然就是 `num`（无论它和同 key
的其他副本谁左谁右），方向完全确定。

### 状态定义

| 数组 | 含义 |
| --- | --- |
| `key[i]` | 节点 `i` 的 key（**可以重复**） |
| `ls[i] / rs[i]` | 左右孩子 |
| `alive[i]` | 是否存活；删除只置 `false`，不摘节点 |
| `aliveSiz[i]` | 子树存活节点数（**唯一的尺寸信息，没有 `allSiz`**） |
| `collect[] / collectSiz` | 重构时的中序收集 |
| `top / father / side` | 最上方不平衡位置及父、方向 |
| `root / cntn` | 头节点、空间计数（`MAXN = 2000001`） |

### 转移

```
static void up(int i) {
    aliveSiz[i] = (alive[i] ? 1 : 0) + aliveSiz[ls[i]] + aliveSiz[rs[i]];
}
static bool balance(int i) {
    return ALPHA * aliveSiz[i] >= std::max(aliveSiz[ls[i]], aliveSiz[rs[i]]);
}
```

**增加**：三处「空树剪枝」，把 `aliveSiz == 0` 的子树当空树处理（这就是 PPT 第 5 条第 5 点）：

```
static int add(int i, int f, int s, int num) {
    if (i == 0 || aliveSiz[i] == 0) return init(num);   // 整棵子树没活节点 → 直接替换
    if (num <= key[i]) ls[i] = add(ls[i], i, 1, num);
    else rs[i] = add(rs[i], i, 2, num);
    up(i);
    if (!balance(i)) { top = i; father = f; side = s; }
    return i;
}
```

注意 `init(num)` 返回新节点编号，父边由调用方 `ls[i] = ...` 接上 —— 所以 `add` 要返回「这条边
接完之后的新子树根」。同一套剪枝在 `inorder`、`small` 里各写一次（`i != 0 && aliveSiz[i] != 0`、
`i == 0 || aliveSiz[i] == 0`）。

**删除（按排名）**：

```
static void remove(int i, int f, int s, int rank) {
    int lsiz = aliveSiz[ls[i]];
    if (rank <= lsiz) remove(ls[i], i, 1, rank);
    else {
        int cur = alive[i] ? 1 : 0;
        if (alive[i] && rank == lsiz + cur) alive[i] = false;   // 命中
        else remove(rs[i], i, 2, rank - lsiz - cur);
    }
    up(i);
    if (!balance(i)) { top = i; father = f; side = s; }
}
```

**查询**与词频版同形，只是把 `count[i]` 换成 `(alive[i] ? 1 : 0)`、`size` 换成 `aliveSiz`：

```
static int small(int i, int num) {
    if (i == 0 || aliveSiz[i] == 0) return 0;
    if (num <= key[i]) return small(ls[i], num);
    return aliveSiz[ls[i]] + (alive[i] ? 1 : 0) + small(rs[i], num);
}
static int index(int i, int x) {
    if (x <= aliveSiz[ls[i]]) return index(ls[i], x);
    int less = aliveSiz[ls[i]] + (alive[i] ? 1 : 0);
    if (less < x) return index(rs[i], x - less);
    return key[i];
}
```

`index` 里 `aliveSiz[ls[i]]` 为 0 时不会往左走（`x >= 1`），所以「整棵子树全死」的中间节点天然不会
被 `index` 访问到 —— 这正是剪枝成立的原因；`post` 的边界也从 `size[head] + 1` 换成
`aliveSiz[root] + 1`。

### 复杂度

单次均摊 `O(log n)`（PPT 第 7 页 11 条），空间 `O(n + m)`：每个插入最多分配 1 个新节点（`init`），
删除不释放，所以 `cntn <= n + m`，`MAXN = 2000001` 留了充足余量。重构会把死节点物理丢弃，所以
真实占用一直压在 `O(活节点数)` 量级。

### 易错点

- `add` 的返回值是「接好之后的子树根」，忘了 `return i` 或忘了 `ls[i] = add(...)` 会让父边断开；
- `num <= key[i]` 走左（允许重复 key 落在左树），与词频版 `key[i] > num` 走左方向相反 —— 两份代码
  不要互相抄错；
- `index` 的第二个分支 `less < x` 用 `if` 而不是 `else if`，命中时直接落到最后一行 `return key[i]`；
  改成 `else return index(rs[i], ...)` 会在 `less == x` 时错误地往右走；
- 按排名删，`rank` 是**全局排名**，递归往右时必须减 `lsiz + cur`；
- 在线异或：`x ^= lastAns` 只对读入值做一次，`lastAns` 只被 3/4/5/6 更新（增删不更新），`ans` 是
  所有查询答案的**异或和**，不是求和；
- `aliveSiz` 只有在 `up` 时更新，所以**重构完不需要再修正祖先**（这是与经典设计最大的不同点）。

---

## C++ 移植要点

1. **Java 类 → `struct`，`static` 成员 → `inline static`。** 原 Java 里全是 `static int` 数组和
   `static` 方法，C++ 里在结构体内声明 `inline static int key[MAXN];`（C++17 的 inline 变量，免去
   类外定义），方法保持 `static`，调用写成 `Code02_ScapeGoat1::add(x)`。数组容量用
   `static const int MAXN`，与 Java 的 `static final int MAXN` 对应。
2. **命名冲突（真实踩坑）。** `Code01_ShowDetails` 里有个成员叫 `max`（插入上限），它会**遮蔽
   `std::max`**，`balance` 里 `max(diff[left[i]], diff[right[i]])` 直接编译不过（解析成那个 int）。
   我加了一个私有包装 `static int max_(int a, int b) { return a > b ? a : b; }`，`balance` 与
   `deep` 都改用它，并在代码里注释了原因。`Code02 / Better` 没有叫 `max` 的成员，直接用 `std::max`。
3. **`byte` 不是关键字（真实踩坑）。** `Better1` 的 `FastReader` 原本是 `byte[] buffer = new byte[1<<16]`，
   照抄成 `byte buffer[1<<16]` 会报 `error: cannot convert 'std::byte' to 'int' in return`
   —— C++17 有 `std::byte` 这个类型（其实是个 enum class）。改成 `unsigned char buffer[1<<16]`，
   `readByte()` 里 `return (int) buffer[ptr++];`。
4. **输入输出。** P3369 的 `Code02_*` 用 `cin`（`ios::sync_with_stdio(false)`）；P6136 的 `Better1`
   用 `FastReader`（`fread` 1<<16 缓冲，逐字节等价搬 Java 版逻辑）配 `printf`，`Better2` 用 `cin/cout`
   —— 两份都过了对拍，说明在线逻辑一样，只有常数差别。输出统一 `"\n"`（不用 `endl`，避免 flush）。
5. **整数与溢出。** Java 的 `int` 与 C++ 的 `int` 都是 32 位补码，`x ^ lastAns`、`count++`、`rank + 1`
   行为一致；但 `post(num)` 内部用 `rank(num + 1)`，`num == INT_MAX` 时 `num + 1` 会溢出（UB），
   原 Java 同样存在，题面 `|x| <= 10^7` 所以安全，`tests.cpp` 也只用 `±10^7` 和哨兵值
   `INT_MIN/INT_MAX` 做**返回值**校验，不拿它们当查询参数。`ans` 用 `int` 异或累加即可（异或不会越界）。
6. **递归深度。** 树高 `O(log n)`，但 `ALPHA = 0.7` 的实际树高有常数（1 万节点时 19 层），
   `tests.cpp` 里 `10^5` 规模仍然很浅；为了保险，测试编译加了 `-Wl,--stack,268435456`
   （PowerShell 里必须写成 `"-Wl,--stack,268435456"`，否则 `--stack` 被当成 cmdlet 参数解析报错）。
7. **`clear()`。** 原 Java 用 `Arrays.fill`，C++ 用 `fill(key + 1, key + cnt + 1, 0)` 一类写法
   （从 1 开始用，所以区间要 `+1`），最后 `cnt = 0; head = 0;`（`Better` 里是 `cntn = 0; root = 0;`）。
   每个 `main` 末尾都调用一次，模拟 Java 版的行为，也方便 `tests.cpp` 反复复用同一份静态空间。

## 正确性验证

`tests.cpp` 用 `#define NO_MAIN` 一次 include 五个 cpp（`g++ -std=c++17 -O2 -Wall
"-Wl,--stack,268435456" tests.cpp -o tests.exe`，**0 error、0 warning**），输出 `all pass`。逐个
cpp 也单独编译过（5 个文件各 0 error 0 warning）。实际跑过的检查：

1. **小值域随机对拍**：值域 `[-6, 6]`（重复极多）各 4000 次操作，再 `[-8, 8]` 各 2000 次，与
   `pb_ds` 红黑树（`tree_order_statistics_node_update`）写的 `Brute` 逐条比对
   `rank / index / pre / post`；四个实现 `Sg1 / Sg2 / B1 / B2` 各跑一遍。
2. **最大数据**：值域 `[-10^7, 10^7]`、`10^5` 次操作，四个实现各一遍（替罪羊树在这个规模下
   不超时、不爆栈）。
3. **单调插入 / 删除**：`Sg1` 升序插 50000 个数（最坏情况：一直往右长，必须靠重构压树高），
   校验 `size == 50000`、抽样 `index(k) == k`、`rank(1) == 1`、`rank(N) == N`、
   `pre(1) == INT_MIN`、`post(N) == INT_MAX`，再删掉全部奇数、抽样对拍；`B1` 用降序插 50000。
4. **同一 key 插 30000 次**：`Sg1` 检查 `count == 30000`、`diff == 1`、`rank == 1`、
   `pre == INT_MIN`、`post == INT_MAX`、全删后 `size == 0` —— 专门压「词频压缩 + 死亡节点」；
   `B1` 检查 `aliveSiz`、树高 `<= 100`、全删后 `add(7)` 靠剪枝把死子树整棵替换掉。
5. **P6136 在线流程**：`n = 2000` 个初始元素 + `m = 10^5` 次操作，先把 `plain` 用
   `x = plain ^ lastAns` 编码成输入，`Brute` 记下每次的期望答案，再用 `Better1` 重放同一串编码
   输入（每次解码 `plain = x ^ la`），**逐步**比对答案与最终异或和。这一步专门验证「按排名删除」在
   重构后仍然正确（同一 key 被分到两侧的情况一定会在 10 万次里出现）。
6. **实验代码自检**：`Code01` 插入 1~10000 后 `size == diff == 10000`、`deep <= 32`、`cost > 0`、
   抽样 `index(i) == i`（注意 `index` 返回的是 **key**，不是节点编号）、再插 5000 个 `777777`
   后 `count[p] == 5000`、`rank == 10001`、`size == 15000`，`clear()` 后 `cnt == 0 && head == 0`。
7. **空树边界**：`rank == 1`、`pre == INT_MIN`、`post == INT_MAX`，以及「删一个不存在的数」不崩
   （靠 `remove` 入口的 `rank(num) != rank(num + 1)`）。
8. **结构不变量**（每轮大规模测试后检查）：`Sg1/Sg2` 校验 `size = size[l] + size[r] + count`、
   `diff = diff[l] + diff[r] + (count>0)`、左 key `<` 本 key `<` 右 key（词频版 key 唯一）、
   `α·diff >= max(diff[l], diff[r])`；`B1/B2` 校验 `aliveSiz = alive + aliveSiz[l] + aliveSiz[r]`、
   左 key `<=` 本 key、**右 key `>=` 本 key**（重构会把同 key 分到两侧，右树只能保证 key 不减，
   这一点是第一次写 checker 时想当然写成严格递增而误报的）。

样例对拍：P3369 官方样例（10 次操作）两份输出 `106465 / 84185 / 492737`；P6136 用
`bisect` 写的 Python 参考解做差分测试（3 组 `n=1000, m=20000` 随机数据），`Better1 / Better2`
的异或和与参考解完全一致。

## 本集小结

- 替罪羊树的核心只有一句话：**「不满足 `α·n >= max(左, 右)` 就中序拍平、二分重建」**。没有旋转、
  没有随机数、没有颜色标记，全靠一次重构，所以它「理解难度低、代码容易写、常数时间好」。
- 平衡因子 `α` 是查询与重构两笔账的旋钮，`0.7` 是经验最优：实验代码给出的 `1~10000` 顺序插入是
  **树高 19、累计重构 181368 个节点**，正是「树不算矮、但重构总量被均摊摊薄」的样子。
- 必背的两个数组分工：`size` 管「数字」的排名（重复算多个），`diff` 管「key」的平衡（重复只算一个）。
  想要「一个 key 一个节点」就必须加 `count`，这是词频压缩版的全部秘密。
- 「只重构**最上方**的不平衡位置一次」不是优化技巧而是正确性结论：重构 `top` 只会让祖先那侧的
  子树变瘦，不会变胖。
- 不压缩版把删除简化成 `alive = false`，换来「省掉 `allSiz`、重构后不用修正祖先」这两个大便利；
  代价是要论证「死节点不会残留成链」—— PPT 第 7 页那 11 条里，第 6、7 条就是整套复杂度的地基：
  死节点必须两侧都挂着活节点才能不被重构掉，所以它只能做「连接」，总量 `O(k)`。
- 最后一条最有用的工程经验：**不压缩 + 重复 key 时，删除要按排名走，不能按 key 走**，因为重构会把
  同一批 key 分到两侧，单看 key 的大小关系已经判断不出方向。
- 下一集（151）换笛卡尔树 / Treap，开始进入「靠随机 / 单调栈」维持平衡的世界，替罪羊这套「拍平重建」
  的思路正好做对照。