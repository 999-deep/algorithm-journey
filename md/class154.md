# 154【挺难】左偏树的原理、代码、相关题目

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

左偏树（可并堆）的核心只有一句话：**用并查集找堆顶，用递归 merge 维护“左偏”**。
每个结点记 `left / right / dist`，`dist[0] = -1`、外结点 `dist = 0`；merge 时先按小根堆比较堆顶，
把“较大的堆”递归并到“较小堆”的右儿子上，回来若 `dist[left] < dist[right]` 就交换左右儿子，
最后 `dist[i] = dist[right[i]] + 1`。这样右链长度是 O(log n)，merge 也是 O(log n)。

## 文件索引

| 题目 | 平台 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 左偏树模版1 | 洛谷 P3377 | [Code01_LeftistTree1.cpp](../cpp/class154/Code01_LeftistTree1.cpp)、[Code01_LeftistTree2.cpp](../cpp/class154/Code01_LeftistTree2.cpp) | 读 n m，n 个数；m 条：`1 x y` 合并，`2 x` 输出最小值并删除，已删输出 -1 |
| 左偏树模版2（罗马游戏） | 洛谷 P2713 | [Code01_LeftistTree3.cpp](../cpp/class154/Code01_LeftistTree3.cpp)、[Code01_LeftistTree4.cpp](../cpp/class154/Code01_LeftistTree4.cpp) | 读 n、n 个数、m；`M x y` 合并，`K x` 输出并杀死最小值，已死输出 0 |
| 断罪者 | 洛谷 P4971 | [Code02_Convict1.cpp](../cpp/class154/Code02_Convict1.cpp)、[Code02_Convict2.cpp](../cpp/class154/Code02_Convict2.cpp) | 读 t w k；每人 n m，n 个罪恶值，m 条 `2/3/4` 操作；按 w 输出每人的下场 |
| 猴王 | 洛谷 P1456 | [Code03_MonkeyKing1.cpp](../cpp/class154/Code03_MonkeyKing1.cpp)、[Code03_MonkeyKing2.cpp](../cpp/class154/Code03_MonkeyKing2.cpp) | 多组直到 EOF：n、n 个战斗力、m；每问 x y，输出决斗后两阵营最大值，同阵营 -1 |
| 派遣 | 洛谷 P1552 | [Code04_Dispatch1.cpp](../cpp/class154/Code04_Dispatch1.cpp)、[Code04_Dispatch2.cpp](../cpp/class154/Code04_Dispatch2.cpp) | 读 n m，每人 leader、cost、ability（leader < 本人编号）；输出最大满意度 |
| 数字序列 | 洛谷 P4331 | [Code05_NumberSequence1.cpp](../cpp/class154/Code05_NumberSequence1.cpp)、[Code05_NumberSequence2.cpp](../cpp/class154/Code05_NumberSequence2.cpp) | 读 n、数组 A；输出最小代价与构造出的严格递增 B |
| 可并堆2 | 洛谷 P11266 | [FollowUp1.cpp](../cpp/class154/FollowUp1.cpp)、[FollowUp2.cpp](../cpp/class154/FollowUp2.cpp) | 读 n、n 个数、m；操作 `0 x y` 删 y、`1 x` 查集合最小值、`2 x y` 合并、`3 x y z` 把 y 改小为 z |

## 题目1 左偏树模版1（P3377）

**思路**：最裸的可并堆。`find(i)` 走并查集找堆顶；`merge(i, j)` 递归合并；`pop(i)` 删掉堆顶，
把左右儿子分别设成自己的父亲，再 `father[i] = merge(left[i], right[i])`，返回新堆顶。

**关键点**：

- 值相同时按编号小的做头，保证答案与题目“先输出编号小的”一致。
- `pop` 里必须先复位 `father[left[i]] / father[right[i]]`，再算 `father[i]`，否则路径压缩过的旧结点会指回被删的 i。
- 删除后把 `num[ans] = -1` 当“已死”标记，后续合并/查询都要先判。

**复杂度**：每次 merge / pop 均摊 O(log n)，总 O((n + m) log n)，空间 O(n)。

**两个版本**：`LeftistTree1` 保留 Java 的 `left / right / father` 全名与手写 `tmp` 交换；
`LeftistTree2` 用 `ls / rs / fa` 和 `std::swap`，逻辑逐行一致，是同一份代码的紧凑写法。

## 题目2 左偏树模版2（P2713 罗马游戏）

**思路**：与 P3377 同构，区别是输入操作是字符 `M / K`，死亡标记输出 0。

**实现差异**：

- `LeftistTree3` 带手写 `FastReader / FastWriter`（fread/fwrite 缓冲），适合 1e6 数据；
- `LeftistTree4` 用关闭同步的 `cin / cout`，代码短，同样能过。

**易错点**：`K x` 时 x 可能已经死了，必须先判 `num[x] == -1` 输出 0，不能直接 find。

**复杂度**：O((n + m) log n)。

## 题目3 断罪者（P4971）

**思路**：每个人是一棵左偏树，结点是“罪行”，堆是**大根堆**（集合的罪恶值就是堆顶）。
先算出“所有集合最大值的和” `ans`，再按死亡方式调整：

- `w == 1`：不调整；
- `w == 2`：`ans -= 所有集合最大值中的最大值`；
- `w == 3`：`ans += 所有集合最大值中的最大值`。

操作 `2 a`：把 a 的罪恶值清零（`reduce(a, num[a])`）；
`3 a b`：把 a 所在集合的最大值减 b，减到负数按 0 算（`reduce(find(a), b)`）；
`4 a b`：合并 a、b 所在集合。因为只改小，把结点从原堆“摘下来、改值、再并回去”即可。

**关键操作**：`remove(i)` 支持删除任意结点——先记 `h = find(i)`，把左右儿子各自独立，
`merge` 出一个新堆 s，再把 i 的父亲指向 s。注意若 i 不是堆顶，还要处理 i 原父亲对它的指向，
否则会留下悬空引用。

**易错点**：

- w=2/3 调整时取的是“所有集合最大值里最大的那个”，不是把每个集合的最大值都加/减一遍。
- 多测，每个人都要重新 `prepare()`；答案用 `long long`。
- 原版代码里局部变量叫 `max`，C++ 与 `std::max` 冲突，已改名 `mx` 并在注释说明。

**复杂度**：每人 O((n + m) log n)。

## 题目4 猴王（P1456）

**思路**：每个阵营一棵大根左偏树。决斗 x、y：

1. 同阵营输出 -1；
2. 否则各弹出堆顶（最强），战斗力减半，再分别并回原阵营；
3. 合并两棵树，输出新堆顶。

**易错点**：必须先弹出再减半再并回，不能直接改堆顶值后不调整——减半会破坏堆序。
多组数据读到 EOF，每组都要 `prepare()`。

**复杂度**：每组 O((n + m) log n)。

## 题目5 派遣（P1552）

**思路**：树上每个结点是一棵按工资的**大根**左偏树。自底向上做可并堆：

- 把儿子的堆并进来；
- 若堆内工资和 > m，就不断弹出当前最大工资（大根堆）直到和 ≤ m；
- 此时堆大小就是以该结点为根的子树里能选的最多人数，用 `人数 × ability[u]` 更新答案。

**关键点**：需要同时维护“工资和”和“人数”，每次 pop 从 sum 里减掉堆顶工资。
因为每个结点只会被弹一次，总复杂度 O(n log n)。

**易错点**：leader < 本人编号，可以按编号从 n 到 1 逆序处理，天然保证儿子先算完；
答案和 sum 都要 `long long`。

**两个版本**：`Dispatch1` 按原 Java 的读入顺序（先读完所有点再 prepare），
`Dispatch2` 是同一逻辑的整理版；两者都保留了原注释。

## 题目6 数字序列（P4331）

**思路**：把“严格递增 B”转成“非降”：令 `A'[i] = A[i] - i`，求非降 B' 使绝对差最小。
维护一个**大根**左偏树当“候选斜率集合”：

- 每次把 `A'[i]` 入堆；
- 若堆顶 > 当前值，说明出现下降，弹出堆顶、把当前值入堆（经典保序回归的堆做法）；
- 最后堆中元素即每个平台的高度，从左到右展开成 B'。

**实现**：`ans[i]` 记录每个位置最终取值，输出 `ans[i] + i`；最小代价在合并/弹出时累加。
数据 1e6，`NumberSequence1` 用手写 FastReader/FastWriter，`NumberSequence2` 用 `cin` 关闭同步。

**易错点**：

- 是“大根堆 + 弹最大”，别写成小根；
- `A[i] - i` 可能为负，数组下标和数值分开存，不要拿值当下标；
- 代价与答案都是 `long long`。

**复杂度**：O(n log n)，空间 O(n)。

## 题目7 可并堆2（P11266）

**思路**：比模版多两个操作——删除集合内任意元素、把某元素权值改小。
做法是给左偏树加**父指针 `up`**：

- `remove(i)`：把 i 的左右儿子合并成 s，用 `up` 找到 i 的父亲 f，让 f 的对应儿子指向 s，
  再沿 f 往上修复 `dist` 和左右交换，直到不再变短；
- 改小：先 `remove(y)`，改 `num[y] = z`，再并回集合；
- 查询/合并同模版。

**易错点**：

- 删除后 `up / ls / rs / dist` 要清 0，防止残留指针；
- 向上修复时循环条件是 `dist[f] > d + 1`，只修到高度不再变化为止；
- 修改只可能变小，所以并回去时 y 可以当堆顶候选，无需再下沉。

**复杂度**：O((n + m) log n)。

## C++ 移植要点

- Java 的类全部改成 `struct`，类名不变，字段 public；静态数组用 `static inline`，`prepare()` 承担初始化。
- `long` 一律 `long long`；`BufferedReader` 手写版保留 `FastReader` 名字，底层换成 `fread` 缓冲。
- `main` 统一用 `#ifndef NO_MAIN ... #endif` 包住，`tests.cpp` 先 `#define NO_MAIN` 再 include。
- 静态数组不在算法函数里 `memset`：`prepare()` 只清 `1..n`，`dist[0] = -1` 单独设。
- 与标准名冲突的局部变量改名：`Convict` 的 `max` → `mx`（注释已说明）。
- `Code01_LeftistTree3` 的 `readString` 增加 `cur == -1` 的终止判断（**修正原版 bug**：输入结束时原逻辑会死循环）。
- 结构体名提交洛谷时改成 `Main`，每个文件头注释都写了这句。

## 正确性验证

`tests.cpp` 做了四层验证，全部真实执行：

1. **手算样例**：5 个数 1 5 4 2 3 合并后依次弹出 1 2 3；断罪者单集合、猴王 10/20/30、
   派遣 3 人链、数字序列 2 2 2、可并堆2 的删除/改值。
2. **随机对拍**：左偏树 400 组、断罪者 300 组、猴王 400 组、派遣 400 组、数字序列 300 组、
   可并堆2 400 组，均与小规模暴力（multiset / 枚举 / DSU 模拟）比对。
3. **边界**：空集合、单元素、全等值、连续删空、n = 1e6、n = 2e6、答案 2e15 级别。
4. **端到端**：14 个可执行文件各跑 200–300 组随机输入（含 P2713 的 M/K、P1456 的多组 EOF），
   与 Python 暴力对拍全部通过。

编译命令：

```powershell
g++ -std=c++17 -O2 -Wall tests.cpp -o t154.exe "-Wl,--stack,268435456"
```

结果：14 个实现文件逐个 `-c` 编译 0 warning；`tests.cpp` 输出 `all pass`，exit 0。

## 本集小结

左偏树本身很短，难的是**怎么把它套进题里**：P3377/P2713 练模版，P4971 练“删任意点 + 多测”，
P1456 练“取堆顶再改值再并回”，P1552 练“自底向上可并堆 + 按和弹堆”，
P4331 练“堆维护保序回归的斜率”，P11266 练“父指针 + 沿链修复”。把这七道写顺，
可并堆的常见变形基本就全覆盖了。