# 149【扩展】有序表专题2-跳表

> 视频：[算法讲解149（B站 · 左程云）](https://www.bilibili.com/video/BV1HZ1jYMEt3)

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到
>
> **前置知识**：044 前缀树。节点池、`cnt` 递增分配、编号 0 表示空 —— 这套空间管理和前缀树同源；跳表在此之上多了一层「每个节点有 `MAXL` 条指针」的二维数组。

## 这集在讲什么

有序表能用平衡树实现，但 AVL / 红黑树的调整逻辑又长又容易写错。跳表换了个思路：**底层一条有序链表，上面叠几层随机稀疏的索引，用随机性代替旋转**，六种操作全部期望 `O(log n)`，代码只有平衡树的一小半。

本集只有一道题：洛谷 P3369 普通平衡树。两份文件是同一套逻辑的两种写法 —— `SkipList1.cpp` 是作者主推版本（原 java 转写），`SkipList2.cpp` 的原 java 文件整个是**被注释掉的 C++ 参考实现**，这里原样启用、收进 `struct SkipList2`，用两份互为交叉验证。

## 题目目录

- [跳表为什么能 O(log n)：结构与六种操作](#p1)
- [跨度 len：addNode / removeNode 的维护](#p2)
- [P3369 的两份实现与两处修正](#p3)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [SkipList1.cpp](../cpp/class149/SkipList1.cpp) | 洛谷 P3369 | ACM，`n` 行 `op x`，查询类逐行输出 |
| [SkipList2.cpp](../cpp/class149/SkipList2.cpp) | 洛谷 P3369 | 同上（数组名 `key_count / next_node`，函数 `getRank / randomLevel`） |
| [tests.cpp](../cpp/class149/tests.cpp) | — | `#define NO_MAIN` 后 include 两份实现，multiset + 树状数组双参照、不变量检查 |

六种操作：增 `x`（重复算多个词频）、删 `x`（只删一个）、查 `x` 排名（比 `x` 小的个数 + 1）、查第 `k` 小、查前驱（不存在返回 `INT_MIN`）、查后继（不存在返回 `INT_MAX`）。操作 ≤ 10^5，`|x| ≤ 10^7`。

## 一、跳表为什么能 O(log n)：结构与六种操作

### 题目

维护可重集合，支持上面六种操作，单次期望 `O(log n)`。

### 关键观察

**结构三层意思。** 所有 key 按升序挂在第 1 层（最底层）的链表上，一个 key 只占一个节点，重复靠 `count` 记词频；每个节点额外向上长若干层指针，第 `h` 层链表是第 `h-1` 层的子集，等于给下层做稀疏索引；节点长几层由掷骰子决定 —— 从第 1 层开始每层以 1/2 概率继续长，封顶 `MAXL = 20`。

于是第 `h` 层期望剩 `n / 2^(h-1)` 个节点，最高层期望 `O(log n)`，而 `log2(10^5) ≈ 16.6 < 20`，`MAXL = 20` 够用。

**头节点是哨兵。** 空间编号恒为 1，`key = INT_MIN`，层数直接给满 `MAXL`。所有查找从「(1, MAXL)」出发，这样每层都有一个确定的起点，不用特判空链表。

**所有操作是同一个动作的变体。** 从 `(1, MAXL)` 开始：右边还有节点且右边 key 更小就往右，否则下降一层，重复到第 1 层。每个函数只是在这条路径上「顺手记什么」不同：

| 函数 | 顺手记什么 |
| --- | --- |
| `find` | 到底层看右边的 key 是否等于目标 |
| `small` | 往右走时累加 `len`，得到「比 num 小的元素个数」 |
| `index` | 记已跨过的名次 `c`，`c + len[i][h] < x` 就跳；下降时传 `x - c` |
| `pre` | 走到「小于 num 的最后一个节点」，停在头节点就返回 `INT_MIN` |
| `post` | 底层右边若 key 已 > num 直接返回；若相等再右移一格，没有就是 `INT_MAX` |

### 关键一步

**光有 `next` 只能做前驱后继，「排名 / 第 k 小」必须再加一个字段。** 这就是 `len[i][h]`（跨度）：

```
len[i][h] = 底层上落在区间 (i, next[i][h]] 里的元素个数（含重复）
```

左开右闭。由此直接得到两条：底层 `len[i][1] = count[next[i][1]]`（区间里只有下一个 key 的若干副本），以及「往右走一步就 `rightCnt += len[i][h]`」，这正是排名能算出来的原因。

有了跨度，六种操作全部落地：

```cpp
// rank = small + 1；small 沿路径累加跨度
int small(int i, int h, int num) {
    int rightCnt = 0;
    while (next[i][h] && key[next[i][h]] < num) { rightCnt += len[i][h]; i = next[i][h]; }
    return h == 1 ? rightCnt : rightCnt + small(i, h - 1, num);
}

// 第 x 小：c 是已跨过多少个，下降时把剩下的 x - c 传下去
int index(int i, int h, int x) {
    int c = 0;
    while (next[i][h] && c + len[i][h] < x) { c += len[i][h]; i = next[i][h]; }
    return h == 1 ? key[next[i][h]] : index(i, h - 1, x - c);
}
```

插入分两段：先 `find` 判在不在。在 → `addCount`，沿路径每层 `len++`、底层 `count++`；不在 → 新节点 `j`（`key = num, count = 1, level = random()`），再 `addNode` 接进各层。删除对称：`count > 1` 走 `removeCount`（每层 `len--`、底层 `count--`），`count == 1` 走 `removeNode`（逐层绕过 `j`）。

### 边界与易错

- `clear()` 只负责把 `[1, cnt]` 清干净并把 `cnt` 归 0，**之后必须再 `build()`** 才有头节点。测试里 `reset()` 就是 `clear() + build()` 两步；少了 `build()` 直接查会读到 `key[0]`。
- `MAXL` 的语义是「最大层数」，数组开 `MAXL + 1` 是为了用下标 `1..MAXL`，别把 `next[i][0]` 当成第 0 层。
- `index(x)` 要求 `1 ≤ x ≤ 元素总个数`；越界会读到 `key[0]` 或空指针。题目保证合法，自己造数据时别乱传。
- 哨兵协议：空表 `rank` = 1、`pre` = `INT_MIN`、`post` = `INT_MAX`，三条都要和题面一致（`post` 的实现是「底层停位右边若 key 相等，再右移一格」，写错了容易在「等于表尾」时返回 `INT_MAX` 而不是下一个）。
- 头节点 `key = INT_MIN`，所以任何 `≥ INT_MIN` 的值都插得进去；`x` 在 `±10^7`，不会撞哨兵。

### 自测

- 手算小样例（`tests.cpp` 第 2 节）：`add(7)` 后 `rank(7)=1 / index(1)=7 / pre(7)=INT_MIN / post(7)=INT_MAX`；再 `add(7)` 后 `index(2)=7` 而 `rank(7)` 仍为 1；连删两次回到空表。这条用例专门压「词频」与「跨度」的交互。
- 空表边界：`rank(0)=1`、`pre(0)=INT_MIN`、`post(0)=INT_MAX`，两份实现都查。
- 小值域随机对拍：12 组 × 3000 次操作，值域 `[-8, 8]`（大量重复），与 `multiset` 暴力逐条比对四种查询。
- 中等值域：5 组 × 6000 次，`[-2000, 2000]`。
- 大规模：10^5 次操作、值域 `±10^7`，与树状数组（值域压缩 + 倍增第 k 小）对拍 —— 数据结构完全不同，属于真交叉验证。

### 复杂度

单次期望 `O(log n)`：每层节点数期望减半，下降层数期望 `O(1)`，最高层 `O(log n)`。两份实现各占 2 个 `int[MAXN][MAXL+1]`（`next` 与 `len`），`100005 × 21 × 4 × 2 ≈ 16.8 MB`，加一维数组约 17.6 MB。递归深度最多 `MAXL = 20`，不会爆栈。

## 二、跨度 len：addNode / removeNode 的维护

### 题目

把「新节点插进各层」「删掉一个节点」这两个修改动作写对，并且保证所有受影响的 `len` 都跟着变 —— 这是整集唯一真正难的地方。

### 关键观察

**上层需要下层的信息。** 新节点 `j` 要插进第 `h` 层时，得知道「`(i, j]` 里底层有多少个元素」，而这个数只有在底层插完之后才确定。所以 `addNode` 让**下层把答案 return 上来**：

> 返回值：从 `i` 号节点出发，把 `j` 插入之后，底层一共有多少个数字比 `key[j]` 小。

这个数就是上层要的 `downCnt`。

**为什么必须是「比 key[j] 小的个数」而不是「跳过的跨度之和」。** 因为上层指针的区间是「左开右闭」，`(i, j]` 里除了 `j` 自己还有它的 `count` 个副本（新节点 `count` 恒为 1，但公式写通用形式更稳），所以 `(i, j] = downCnt + count[j]`。

**同一层指针不需要「重算」，只需要「挪」。** 旧指针 `i → oldNext` 的跨度覆盖 `(i, oldNext]`；插入 `j` 后它断开成 `i → j` 和 `j → oldNext` 两段，两段的元素个数之和比原来多 1（多了 `j` 自己这一个元素）。于是旧跨度 + 1 = 新两段之和，这就是 `len[j][h] = len[i][h] + 1 - downCnt - count[j]` 里那个 `+1` 的来源。

### 关键一步

底层单独算，高层统一用 `downCnt`：

```cpp
int addNode(int i, int h, int j) {
    int rightCnt = 0;
    while (next[i][h] && key[next[i][h]] < key[j]) { rightCnt += len[i][h]; i = next[i][h]; }
    if (h == 1) {                                   // 底层：两段各自重算，最简单
        next[j][h] = next[i][h];
        next[i][h] = j;
        len[j][h] = count[next[j][h]];
        len[i][h] = count[next[i][h]];
        return rightCnt;
    }
    int downCnt = addNode(i, h - 1, j);             // 先让下层插好并把答案传上来
    if (h > level[j]) {
        len[i][h]++;                                // j 没有这一层指针，只是区间里多了一个元素
    } else {
        next[j][h] = next[i][h];
        next[i][h] = j;
        len[j][h] = len[i][h] + 1 - downCnt - count[j];   // 先算 j，再改 i！
        len[i][h] = downCnt + count[j];
    }
    return rightCnt + downCnt;
}
```

**两句赋值的顺序不能换。** `len[j][h]` 的公式读的是「旧的 `len[i][h]`」，如果先把 `len[i][h]` 改成 `downCnt + count[j]`，第二句读到的就是新值，跨度直接错。这是这套实现里最容易写反的一处。

删除对称，但有两个细节：

```cpp
void removeNode(int i, int h, int j) {
    if (h < 1) return;
    while (next[i][h] && key[next[i][h]] < key[j]) i = next[i][h];   // 每层重新找 i
    if (h > level[j]) {
        len[i][h]--;                                  // j 没这一层，区间少一个元素
    } else {
        next[i][h] = next[j][h];
        len[i][h] += len[j][h] - 1;                   // 两段合成一段，j 自己消失
    }
    removeNode(i, h - 1, j);
}
```

1. **每层都要重新 `while` 找 `i`。** 上层绕过 `j` 之后，下层路径上 `j` 前面的节点可能已经不是同一个了，不能沿用上层的 `i`。
2. **`+ len[j][h] - 1` 的那个 `-1`** 是 `j` 自己的一个副本随节点消失；若 `j` 在这一层只有它自己（`len[j][h] == 1`），合并后跨度不变，逻辑自洽。

`removeCount` 更简单：沿路径每层 `len--`，底层 `count--`，因为「词频减一」只影响计数不影响指针。

### 边界与易错

- `len[j][h] = len[i][h] + 1 - downCnt - count[j]` 与 `len[i][h] = downCnt + count[j]` 的赋值顺序（先写 `j`）。
- `addCount` / `removeCount` 要在**每一层**都改 `len`，包括那些「词频变了但指针没变」的层 —— 多出来的那个元素落在所有这些层的区间里。
- `removeNode` 每层重新找 `i`，别图省事把上层的 `i` 传下来直接用。
- `addNode` 的返回值必须是 `rightCnt + downCnt`，只返回 `downCnt` 会把本层往右走的跨度漏掉，上层跨度就偏小。
- 自检口子：底层 `len[i][1] == count[next[i][1]]`。`tests.cpp` 里每次大规模测试后都查这一条，加「底层 key 严格递增」和「底层 `len` 之和 = 元素总数」。

### 自测

- `tests.cpp` 第 7 节：「反复横跳」—— 只对一个值 `add/remove/add` 循环 2000 轮（6000 次操作），专门压词频在 1 附近来回时 `len` 有没有漂移。
- 第 8 节：边界值混插 `-10^7 / 0 / +10^7`，查询值故意取 `±(10^7+1)`，把前驱后继的哨兵分支全部走到。
- 不变量检查（两份实现各查一遍、全插入与全删空后各一次）：
  - 底层 `len[i][1] == count[next[i][1]]`；
  - 底层链上 key 严格递增；
  - 底层所有 `len` 之和 == 元素总个数，`count` 之和 == 元素总个数。

### 复杂度

`addNode` / `removeNode` 各层一次下降、`MAXL` 次递归 ⇒ `O(MAXL) = O(log n)` 期望；每次操作不改动其它节点的任何字段。

## 三、P3369 的两份实现与两处修正

### 题目

把上面这套结构落成可提交的代码，跑 P3369。两份实现：`SkipList1`（主推，命名 `key/count/level/next/len`）与 `SkipList2`（原 C++ 参考版，命名 `key/key_count/level/next_node/len`，函数 `getRank/randomLevel`）。

### 关键观察

**两份实现逻辑逐行对应，只差命名。** `SkipList2` 的原 java 文件里除开头注释外整段都是被 `//` 注释掉的 C++ 代码，转写时取消注释收进 `struct`，一行逻辑没改。这让两份可以互为对照：同一串操作喂进去，答案必须完全一样。

**原版有两处必须修，不然是定时炸弹。**

1. **`MAXN` off-by-one。** 原版 `MAXN = 100001`，合法下标 `0..100000`，而头节点占了 1 号槽，每插入一个新 key 就 `++cnt`。当 10^5 次操作**全是插入互不相同的数**时，`cnt` 会走到 `100001` —— Java 里 `key[100001]` 直接 `ArrayIndexOutOfBoundsException`，C++ 里直接越界写。洛谷数据里既有删除又未必卡满，所以原版侥幸能过。这里两份都改成 `MAXN = 100005`，并在 `tests.cpp` 第 6 节用「10^5 次全插入 1..10^5」专门回归它。
2. **随机源不可复现。** 原 java 用 `Math.random()`、原 C++ 注释版用 `srand(time(0)) + rand()`，对拍时每次运行层数分布不同，失败用例无法复现。换成固定种子的移位版 xorshift：

```cpp
inline static uint64_t seed = 0x9E3779B97F4A7C15ULL;
static uint64_t nextRand() { seed ^= seed << 7; seed ^= seed >> 9; return seed; }
static int random() {
    int ans = 1;
    while (ans < MAXL && (nextRand() & 1) == 0) ans++;   // 每层 1/2 上浮，封顶 MAXL
    return ans;
}
```

分布和原版一致（每层 1/2 概率上升），但有两点好处：可复现，而且比 `rand() % 2` 快。两份实现各用了不同种子（`0x9E37...` / `0x2545...`），层数分布不同，`tests.cpp` 用「两份都能过同一批数据」来保证正确性不依赖某一条随机序列。

### 关键一步

`add` 的两段式判断就一句：

```cpp
void add(int num) {
    if (find(1, MAXL, num) != 0) {
        addCount(1, MAXL, num);          // 已存在：词频 +1，每层 len++
    } else {
        key[++cnt] = num;
        count[cnt] = 1;
        level[cnt] = random();
        addNode(1, MAXL, cnt);           // 新节点：插指针、拆跨度
    }
}
```

`find` 必须从最高层开始，否则复杂度退化成 `O(n)`。`remove` 同样先用 `find` 拿到节点编号，再看 `count[j] > 1` 决定走 `removeCount` 还是 `removeNode` —— 这样删除不存在的值时整棵树不动。

`main` 就是六路 `if`。`ios::sync_with_stdio(false)` 关同步，查询类逐行 `cout << ... << '\n'`（不要 `endl`）。

### 边界与易错

- `MAXN` 要留出头节点那 1 个槽：`n` 次全插入需要 `1 + n` 个编号。改成 `100005` 是照着 `10^5` 留的余量，换成 `2×10^5` 的操作数要同步放大。
- `build()` 之后再 `add`，`clear()` 之后必须重新 `build()`（见第一节）。
- `level[cnt]` 要在 `addNode` 之前设好，因为 `addNode` 里用 `h > level[j]` 判断这一层要不要插指针。
- 两份实现的种子不同，但 `tests.cpp` 对两份都做全量比对；换成自己的随机源时要保证「每层 1/2」这个分布，否则期望复杂度会变（比如每层 3/4 概率上升，最高层期望就变成 `O(log_{4/3} n)`，`MAXL = 20` 可能不够）。
- `len` 与 `count` 都是 `int`：`len` 最大就是元素总数 10^5，`rank` 最大 10^5 + 1，不会溢出。

### 自测

- P3369 官方样例（10 条操作）：`SkipList1` 与 `SkipList2` 都输出 `106465 / 84185 / 492737`，与手算一致。
- `tests.cpp` 全量：空表边界、单元素/词频/删空、12 组小值域 + 5 组中值域 multiset 对拍、10^5 次操作对树状数组、10^5 次全插入（回归 `MAXN`）后全删空、反复横跳、边界值 —— 输出 `all pass`。
- 跨集交叉验证：同一份 10^5 次混合操作（66410 行答案）分别喂 `SkipList1` 和 148 集的 AVL `Code01_AVL1`，输出逐行相同 —— 两种完全不同的结构互相印证。
- 单次运行耗时（含读入、输出 66410 行，`-O2`，只作量级参考）：`SkipList1` 0.166 秒，`SkipList2` 0.100 秒，AVL `Code01_AVL1` 0.129 秒。

### 复杂度

期望 `O(log n)` 单次、`O(n·MAXL)` 空间。跳表的常数比 AVL 略大（每层都要走指针、`len` 也要读），但代码量和「不会因为写错旋转而整棵树崩掉」的收益更大 —— 这也正是它在笔试里性价比高的原因。

## 编译与自测记录

<details>
<summary>编译命令、运行输出、覆盖范围（点开）</summary>

**编译**（w64devkit g++ 16.2，工作目录 `cxx-notes`）：

```powershell
$env:TMP="$PWD\tmpdir\tmp"
$g = '..\toolchain\w64devkit\bin\g++.exe'
$flags = @('-std=c++17','-O2','-Wall','-Wl,--stack,268435456')

& $g @flags cpp\class149\SkipList1.cpp -o tmpdir\149_SkipList1.exe
& $g @flags cpp\class149\SkipList2.cpp -o tmpdir\149_SkipList2.exe
& $g @flags cpp\class149\tests.cpp   -o tmpdir\149_tests.exe
```

`-Wl,--stack,268435456` 在 PowerShell 里必须写成数组元素，直接写会因为逗号被当成参数分隔符报 `Missing argument in parameter list`。

**结果**：两个实现 0 error 0 warning；`tests.cpp` 编译通过，运行输出 `all pass`。

**运行输出**：

| 程序 | 输入 | 输出 |
| --- | --- | --- |
| `SkipList1` | P3369 官方样例 | `106465` / `84185` / `492737` |
| `SkipList2` | 同上 | 同上 |
| `SkipList1` | 10^5 次混合操作 | 66410 行答案，与 `SkipList2`、AVL `Code01_AVL1` 逐行相同 |

**耗时**（`Start-Process` 直接重定向，排除 PowerShell 管道开销）：`SkipList1` 0.166 s、`SkipList2` 0.100 s、AVL1 0.129 s。用 PowerShell 管道 `Get-Content | exe` 喂 10 万行会测出 4 秒，那是管道本身的成本，不是程序慢。

`tests.cpp` 覆盖：空表边界；单元素/重复词频/删空；12 组 × 3000 次小值域 + 5 组 × 6000 次中值域 multiset 对拍；10^5 次操作对树状数组；10^5 次全插入（回归 `MAXN`）后检查 6 个查询再全删空；单值反复增删 2000 轮；`±10^7` 与哨兵边界；底层 `len/count` 不变量与键递增。

**待核实点**：

- 两份实现的随机种子是随手取的常数，只验证了「层数分布是每层 1/2、封顶 20」，没有做分布统计；如果实测某些数据下退化，优先怀疑随机源而不是 `len` 公式。
- `MAXL = 20` 对 `n = 10^5` 够（`log2(10^5) ≈ 16.6`），但若挪去做 `n = 10^6` 的题，`MAXL` 应放到 24~25，`MAXN` 也要同步放大 —— 这两点没实测。
- `clear()` 是逐行 `fill` 二维数组（`O(cnt·MAXL)`），测试里调用几百次没问题；如果要在多组数据间复用，注意这个成本比 `memset` 整个数组小，但不是 O(1)。

</details>

## 本集收尾

跳表的复杂度来自随机：每层 1/2 概率长高，索引层层稀疏，下降 `O(log n)` 次到底。真正的难点不是「跳」，而是 **`len` 跨度的维护** —— 想清楚 `len[i][h] = #(i, next[i][h]]`、以及 `addNode` 为什么要把 `downCnt` 往上传、为什么 `len[j][h]` 必须先于 `len[i][h]` 赋值，六种操作就都变成同一套下降动作的副产品。

一句经验：`len[i][1] == count[next[i][1]]` 能查出九成的跨度写错；静态数组要给头节点留出那 1 个槽。下一集（150 替罪羊树）换一种平衡方式做同一批操作，把「子树大小」和这里的「跨度」对着看，会发现是同一件事的两种说法。
