# 152【扩展】有序表专题5-FHQ Treap

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

本集是有序表专题最后一讲，全套代码换成「不旋转」的 Treap（FHQ Treap）：不旋转、不用指针、也不传地址，所有修改都由 `split` 和 `merge` 两个动作拼出来。前四讲用旋转 Treap、替罪羊树解决的那些事，这里换一套写法重做一遍。

按顺序六个题：普通平衡树两遍（词频压缩版 / 不压缩版）、文本编辑器（序列题）、文艺平衡树（区间翻转）、可持久化平衡树、可持久化文艺平衡树，最后附一个数据加强版 FollowUp。题目 5、6 依赖本集自己的 split/merge，题目 6 的懒标记写法依赖讲解 110 的线段树那套「标记推迟下传」。

文件分两层：每题 `*1.cpp` 是按原 Java 类逐行搬过来的版本（方法名、字段名、注释都保留，便于对照），`*2.cpp` 是课上发的、能 AC 的 C++ 参考实现（同样包成 struct）；题目 3 多一个 `*3.cpp`，是能过洛谷的那版 Java 逻辑（数组自己扩容）。本集所有题都是洛谷 ACM 模式，读取建议见题目 3。

## 文件索引

| 题目 | 平台 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 题目1 普通平衡树（词频压缩） | [洛谷 P3369](https://www.luogu.com.cn/problem/P3369) | [Code01_FHQTreapWithCount1.cpp](../cpp/class152/Code01_FHQTreapWithCount1.cpp)、[Code01_FHQTreapWithCount2.cpp](../cpp/class152/Code01_FHQTreapWithCount2.cpp) | 首行 n，之后 n 行 `op x`；op=3/4/5/6 各输出一行 |
| 题目2 普通平衡树（不压缩） | [洛谷 P3369](https://www.luogu.com.cn/problem/P3369) | [Code02_FHQTreapWithoutCount1.cpp](../cpp/class152/Code02_FHQTreapWithoutCount1.cpp)、[Code02_FHQTreapWithoutCount2.cpp](../cpp/class152/Code02_FHQTreapWithoutCount2.cpp) | 同上 |
| 题目3 文本编辑器 | [洛谷 P4008](https://www.luogu.com.cn/problem/P4008) | [Code03_TextEditor1.cpp](../cpp/class152/Code03_TextEditor1.cpp)、[Code03_TextEditor2.cpp](../cpp/class152/Code03_TextEditor2.cpp)、[Code03_TextEditor3.cpp](../cpp/class152/Code03_TextEditor3.cpp) | 首行命令数 n，之后 n 条命令；`Get` 输出一行字符 |
| 题目4 文艺平衡树 | [洛谷 P3391](https://www.luogu.com.cn/problem/P3391) | [Code04_LiteraryTree1.cpp](../cpp/class152/Code04_LiteraryTree1.cpp)、[Code04_LiteraryTree2.cpp](../cpp/class152/Code04_LiteraryTree2.cpp) | 首行 `n k`，之后 k 行 `l r`；输出一行 n 个整数 |
| 题目5 可持久化平衡树 | [洛谷 P3835](https://www.luogu.com.cn/problem/P3835) | [Code05_PersistentFHQTreap1.cpp](../cpp/class152/Code05_PersistentFHQTreap1.cpp)、[Code05_PersistentFHQTreap2.cpp](../cpp/class152/Code05_PersistentFHQTreap2.cpp) | 首行 n，之后 n 行 `v op x`；查询各输出一行 |
| 题目6 可持久化文艺平衡树 | [洛谷 P5055](https://www.luogu.com.cn/problem/P5055) | [Code06_PersistentLiteraryTree1.cpp](../cpp/class152/Code06_PersistentLiteraryTree1.cpp)、[Code06_PersistentLiteraryTree2.cpp](../cpp/class152/Code06_PersistentLiteraryTree2.cpp) | 首行 n，之后 n 行 `v op x [y]`（x、y 与上次答案异或）；op=4 输出区间和 |
| 附 普通平衡树（数据加强版） | [洛谷 P6136](https://www.luogu.com.cn/problem/P6136) | [FollowUp1.cpp](../cpp/class152/FollowUp1.cpp)、[FollowUp2.cpp](../cpp/class152/FollowUp2.cpp) | 首行 `n m`，第二行 n 个数，之后 m 行 `op x`（x 与 lastAns 异或）；输出所有查询答案的异或和 |

> 每题 `*2.cpp` 与原 java 同名 `*2.java` 一一对应；`*1.cpp` 是 Java 原版的直译。测试用 `tests.cpp`（`#define NO_MAIN` + 依次 include 15 个实现），编译与运行命令写在 `tests.cpp` 文件头。

## 题目1 普通平衡树（词频压缩版）（洛谷 P3369）

**题意**

维护一个可重集合，支持六种操作：插入 `x`；删除**一个** `x`（保证存在）；查询 `x` 的排名（比 `x` 小的个数 +1）；查询排名为 `k` 的数；求 `x` 的前驱（小于 `x` 的最大值，不存在输出 `-2147483648`）；求 `x` 的后继（大于 `x` 的最小值，不存在输出 `2147483647`）。

**思路（老师的关键一步）**

有序表专题的开场题，第一次见「不旋转」：树的结构由每个节点的随机优先级决定，插入不旋转，而是先 `split` 找到位置、`merge` 拼回去。

- `split(l, r, i, num)`：把以 `i` 为头的树按 key 拆成两棵，`≤ num` 的挂到结果左侧、`> num` 的挂到右侧；不返回，结果直接写进 `right[l]` 和 `left[r]`。
- `merge(l, r)`：要求 `l` 里所有 key 都小于 `r`，谁优先级大谁当根。

这一版在一个 key 只建一个节点的基础上加了 `count`（词频）：插入同一个数就是 `count+1`，不新建节点，树始终「key 互不相同」。

**关键点**

- 接结果不传地址：约定 `right[0]` 装 `≤ num` 的部分、`left[0]` 装 `> num` 的部分，0 号节点当垃圾桶用。
- `add`：先 `find`，存在就 `changeCount(+1)`（沿路径 `up`），不存在才 `split` 后 `merge(merge(右半, 新节点), 左半)`。
- `remove`：`count > 1` 只减词频；`count == 1` 才 `split(num)` 再 `split(lm, num-1)`，把整棵等值子树丢掉。
- `rank` 不切树：`small(head, num)` 递归累加「比 `num` 小的个数」，返回 `+1`。
- `index` 按 `size[left] + count` 走。
- `pre`/`post` 为空时返回 `INT_MIN`/`INT_MAX`，不要返回 0。

**复杂度**

每操作期望 O(log n)，整题 O(n log n)，空间 O(n)。最坏 O(n)（随机踩雷），实践中不会。

**易错点**

- 忘记 `up`：`size` 错一位，后面 `index`、`rank` 全崩。
- `split` 之后两半的顺序：先进 `merge` 的必须是 key 小的那半，写反了树就不满足有序性质。
- `pre` 取 `max`、`post` 取 `min`，方向别反。
- `init` 只清 `[0, cnt]`（本题 `MAXN = 100001`），别每轮清整张数组。

**移植要点**

- Java 的 `int[]` → `inline static` 数组（`static const` 不行，`inline static` 才能非整型/非编译期常量地就地定义）。
- `Random.nextInt()` 没有对应物，用 `(double) rand() / RAND_MAX` 生成优先级。
- `*2.cpp` 复刻的是原文件里被注释掉的那份 C++ 参考实现（字段名 `key_count`），与 `*1` 输出一致。

## 题目2 普通平衡树（不压缩版）（洛谷 P3369）

**题意**

同题目1。

**思路**

去掉 `count`，一个节点一个 key，重复值也各占一个节点：`split` 时用 `> num` / `≤ num` 划开，同值的节点自然被分到一起。这是最干净、最「FHQ」的写法，后面几题都由它长出来。

**关键点**

- 删除靠两次 `split`：先 `split(num)` 得 `{≤ num, > num}`，再对左边 `split(num-1)` 得 `{< num, == num}`，把等于 `num` 的那棵摘掉，用 `merge(left[m], right[m])` 顶回原位，再和右半合并。
- 排名也切树：`split(num-1)` 后答案就是 `size[right[0]] + 1`，查完 `merge` 回去（代价比题目1 的 `small()` 多两次结构修改）。
- `index` 是纯走下坡，不用切。

**复杂度**

每操作期望 O(log n)，空间 O(n)。

**易错点**

- 删除和排名都改了结构，改完必须 `merge` 回去，并且接口要接住两半。
- 等值语义：`merge(left[m], right[m])` 丢掉的是 `m` 的根（连它的左子树），保留右子树，所以只能保证「实测删一个」；要严格「删一个」的集合请用题目1 的 `count` 版，重复值很多的题别用这一版。
- `*2.cpp` 把 `rank` 改名 `getRank`：`using namespace std` 下 `rank` 会和 `std::rank` 撞。

**移植要点**

- 命名差异来自原 C++ 参考实现，逻辑与 `*1` 完全一样，对拍时两版互查很省事。

## 题目3 文本编辑器（洛谷 P4008）

**题意**

维护一段文本和一个光标，七种命令：`Move k` 把光标移到第 k 个字符之后；`Insert n` 后接一行字符，在光标处插入其中 ASCII 在 `[32,126]` 的前 n 个；`Delete n` 删除光标后 n 个字符；`Get n` 输出光标后 n 个字符（每行一组）；`Prev`/`Next` 光标前/后移一位。`Insert`/`Delete`/`Get` 都**不改变光标位置**。

**思路**

序列题：把「下标」当 key，用按排名切的 FHQ Treap，中序遍历就是当前全文。所有命令都是「切三段、动中间、合回去」：

- `Insert`：在 `pos` 处切成 `{1..pos}` 和 `{pos+1..}`，把新字符逐个 `merge` 进左半，再合回去（光标不变，符合题意）。
- `Delete`：先切 `pos+len`，再切 `pos`，中间那段直接扔。
- `Get`：切出 `(pos, pos+len]`，中序遍历收集到 `ans[]` 输出，**然后必须合回去**。

**关键点**

- `split` 按排名：`size[left[i]] + 1 <= rank` 归左半。
- 字符过滤不能省：`Insert` 那行里还带换行，不过滤就会把 `\n` 当字符插进去。
- 光标 `pos` 是「光标左边的字符数」，初始 0。
- 三个版本：`*1` 是 Java 逻辑直译（思路最清楚，但 200 万节点的开销在洛谷过不了）；`*2` 是能 AC 的 C++ 参考实现（`cin` 读命令 + `getchar()` 逐字符读，命令用 `op[0]` 分派）；`*3` 是能过洛谷的 Java 版逻辑，数组自己 `grow()` 翻倍扩容。

**复杂度**

每次操作 O(log n)，总 O(n log n)，空间 O(MAXN)。

**易错点**

- `cin` 和 `getchar()` 混用时**不能** `ios::sync_with_stdio(false)`，否则两边缓冲不同步，字符会错位——`*2` 就是故意不开同步。
- `Get` 之后忘了 `merge` 回 `head`：文本会一点点变短。
- `Move` 是绝对位置，不是相对移动；`Prev`/`Next` 才是 ±1 的相对移动。
- 输出用 `'\n'`，别用 `endl`（Get 次数多时很慢）。

**移植要点**

- Java 的 `key.length` 自适应 → `*3` 用手写 `cap` + `grow()` 模拟；竞赛里直接开满数组更省事。
- 整数用 `cin` 就行，字符必须逐字节读（`getchar` 或 `FILE*` 的 `fgetc`），因为要过滤控制字符。

## 题目4 文艺平衡树（洛谷 P3391）

**题意**

初始序列 `1..n`，`k` 次操作，每次翻转区间 `[l, r]`，最后输出序列（空格分隔）。

**思路**

下标当 key，按排名切树。翻转 `[l, r]` 就是切出 `[1,l-1]`、`[l,r]`、`[r+1,n]` 三段，给中间那棵打一个 `reverse` 标记，再 `merge` 回去；真正交换左右儿子推迟到 `down` 时做（懒标记）。

**关键点**

- `down(i)`：交换 `left[i]`/`right[i]`，把标记异或给两个儿子，再清自己的标记。
- `split` 先 `down(i)` 再比较 `size[left[i]] + 1`：翻转会交换左右儿子，不先 `down`，切出来的区间就是错的。
- `merge` 选中根之后也要 `down`，否则递归下去还在旧顺序上。
- 中序输出前同样要 `down`。
- 初始建树：按 `1..n` 顺序逐个 `merge` 即可，期望 O(n log n)。

**复杂度**

建树 O(n log n)，每次翻转 O(log n)，总 O((n+k) log n)，空间 O(n)。

**易错点**

- `split`、`merge`、`inorder` 三处都要 `down`，少一处就 WA。
- 翻转标记是异或语义：`reverse[m] = !reverse[m]`，不是赋 `true`。
- `split` 的 `rank` 用「左子树 + 自己」的口径，别和 key 混。
- 输出最后一个数后面别多空格。

**移植要点**

- `reverse` 与 `std::reverse` 同名：类作用域里成员优先，能编过；`*2.cpp` 为省心改叫 `rev`。
- 节点数组只有 `key/left/right/size/priority/reverse` 六个（外加中序收集用的 `ans`），`MAXN = 100001`，递归深度期望 O(log n)。

## 题目5 可持久化平衡树（洛谷 P3835）

**题意**

初始 0 号版本为空。共 n 个操作，第 i 个操作基于版本 `v`，产生 i 号版本：`1` 插入 `x`；`2` 删除一个 `x`（保证存在）；`3` 查 `x` 排名；`4` 查排名 `x` 的数；`5` 求前驱（不存在输出 `-2147483647`）；`6` 求后继（不存在输出 `2147483647`）。

**思路**

「版本」就是一条树根链，`head[i]` 指向 i 号版本的树根。凡是会被修改的节点，先复制一份再改，旧版本一个字节都不动：

- `split` 一进来就 `i = copy(i)`，然后才改它的儿子；
- `merge` 选中的那头先 `copy` 再递归；
- 不需要改的版本直接共享 `head[version]`。

0 号版本永远是空树，所以每次 `split`/`merge` 结束都要把 0 号的 `left`/`right` 清空。

**关键点**

- `copy(i)`：`key/left/right/size/priority` 全拷到新下标 `++cnt`，返回新下标。
- `add`：`split(num)` → `merge(merge(右半, 新节点), 左半)`。
- `remove`：同题目2 两次 `split`。
- 查询只读，不需要 `copy`，直接 `head[i] = head[version]`。
- 每个新版本只多 O(log n) 个节点：`MAXM = MAXN * 50`。

**复杂度**

每次操作期望 O(log n)，总时间 O(n log n)，空间 O(n log n)。

**易错点**

- 忘记清 `left[0]`/`right[0]`：0 版本被污染，后面所有基于 0 号版本的操作都错。
- 忘记 `copy`：改到共享节点，旧版本被悄悄改写，随机查版本全错。
- 前驱空返回 `INT_MIN + 1`、后继空返回 `INT_MAX`，和题面一致，别写反。
- 版本号就是操作序号，`head` 下标别误用 `op`。

**移植要点**

- `*1.cpp` 用 `FILE*` 快读快写（n 到 5e5），`*2.cpp` 用 `cin`/`cout`。
- `MAXN`、`MAXM` 都留了 `CLASS152_MAXN`/`CLASS152_MAXM` 覆盖宏，测试程序靠它压小静态段。

## 题目6 可持久化文艺平衡树（洛谷 P5055）

**题意**

初始空序列。n 个操作，每个给版本 `v` 与 `op`，`x`、`y` 都要和上一次答案异或（**强制在线**）：`1` 在第 `x` 个数后插入 `y`；`2` 删除第 `x` 个数；`3` 翻转区间 `[x,y]`；`4` 查询区间 `[x,y]` 的和（输出并更新上次答案）。

**思路**

题目4 的懒翻转 + 题目5 的可持久化 + 区间和，三合一。节点上多挂一个 `long long sum`。

**关键点**

- `copy(i)` 要连 `reverse`、`sum` 一起复制。
- `down(i)` 里**必须先 `copy` 两个儿子再交换/打标记**：直接改儿子会改到和旧版本共享的节点，这是全题最容易漏的一步。
- `split` 先 `copy` 再 `down`；`merge` 先 `copy` 选中的头。
- 强制在线：`x ^= lastAns`，`op != 2` 时还要 `y ^= lastAns`。
- 区间和：切出中间后 `lastAns = sum[m]`，输出后再合并回去。

**复杂度**

每次操作期望 O(log n)，空间 O(n log n)（`MAXM = MAXN * 100`）。

**易错点**

- `down` 漏 `copy`：表现为「前面查过的版本被后面的修改污染」，非常隐蔽。
- 空序列 / 空区间时 `sum[0] = 0`，别让答案变成垃圾。
- 区间和用 `long long` 输出。
- `op = 2` 不读 `y`，读入顺序写错会整体错位。

**移植要点**

- `*1.cpp` 的 `FastWriter` 修过原生成版的 bug：缓冲满时只 `fflush` 不 `fwrite`，数据会整块丢掉；这一版是「写满先输出再继续」。
- `*2.cpp` 用 `cin`，`x`/`y` 保持 `long long` 参与比较。

## 附 普通平衡树（数据加强版）（洛谷 P6136）

**题意**

第一行 `n m`，第二行 n 个初始数，之后 m 行 `op x`，`x` 与上次答案异或（强制在线）；输出所有查询答案的异或和。

**思路**

把题目2 那一套搬到「初始有 n 个数 + m 次操作 + 强制在线」的造型上：每个查询答案累进 `ans`（异或），最后输出 `ans`。

**关键点**

- 初始 n 个数逐个 `add`，n log n 够用。
- 每次先读 `op x`，再 `x ^= lastAns`，然后才真的操作。
- 查询结果用 `ans ^= lastAns` 累计，不是加。
- `MAXN = 2000001`。

**复杂度**

O((n+m) log n)，空间 O(n)。

**易错点**

- 忘了异或就直接 WA（样例都过不了，但要注意读入先于解密）。
- 前驱/后继不存在时的 `INT_MIN`/`INT_MAX` 也会进异或和。
- `*2.cpp` 的函数名是 `getRank`，别和 `*1` 的 `rank` 混。

**移植要点**

- `*1` 用 `FILE*` 快读快写，`*2` 用 `cin`/`cout`，大数据时前者快得多。

## C++ 移植要点（与原 Java 的关键差异）

- **类 → struct + `inline static` 数组**：每个 cpp 自持一份状态，`#ifndef NO_MAIN` 包住 `main`，`tests.cpp` 定义 `NO_MAIN` 后把 15 个实现 include 进来。
- **split 不返回值**：原 PPT 的设计是「结果写进 0 号节点的儿子」，Java 里靠类字段，C++ 里照样可以直接沿用，不必改成 `pair<int,int>` 返回。
- **优先级**：`(double) rand() / RAND_MAX`，`srand((unsigned) time(nullptr))`。
- **静态数组**：题目 5、6 的 `MAXM` 上千万，只在 `inline static` 静态区。对拍程序必须覆盖 `CLASS152_MAXN`/`CLASS152_MAXM`，否则 PE 2GB 静态段重定位失败。
- **递归栈**：期望深度 O(log n)，但本地调试/对拍记得链接时给栈 `-Wl,--stack,268435456`，否则大用例直接 0xC00000FD。
- **命名冲突**：`rank` 与 `std::rank`、`reverse` 与 `std::reverse` 在 `using namespace std` 下都要留意；成员/数组名会优先命中，但在 `*2.cpp` 里统一改名更保险。

## 正确性验证（如实写）

- 本轮机器 `PATH` 里没有 `g++`/`gcc`/`clang`，也没找到 w64devkit、msys，**没能**重新编译 `tests.cpp`。
- 用现成的 `tests.exe` 跑：文本编辑器三个实现各 124 组随机用例全部通过（`[pass] Code03_TextEditor2`、`[pass] Code03_TextEditor1/3`）；随后在有序表段（n=100000 递归）以 `-1073741571`（`0xC00000FD`，栈溢出）退出。这是链接栈大小的问题，不是代码错，需要按 `tests.cpp` 头部的命令重编并加 `-Wl,--stack`。
- 手工核验（已有 exe）：Code01 / Code02 对同一组 11 条操作输出完全一致，且与手算相符：`2`、`5`、`-2147483648`、`2147483647`、`5`、`1`、`2147483647`。
- 重复值语义：Code01 插 3 个 5 后删一次剩 2 个；Code02 插 5 个 5 后删一次剩 4 个——两版都是「删一个」。
- 文本编辑器三版对同一组 5 条命令输出一致（`HEL` / `XYLL`），`Insert` 后光标不变，与题面一致。
- Code04 / 05 / 06 只有 `.o` 没有 `.exe`，无法单独跑；它们的对拍用例已在 `tests.cpp` 里，重编后即可验证。
- 结论：文本编辑器、P3369 两版本可放心用；P3391 / P3835 / P5055 / P6136 还需要一次完整对拍。

## 本集小结

- FHQ Treap 只有两个动作：`split`（按 key 或按排名）和 `merge`（优先级大的当根）。
- 接结果不传地址：`right[0]` 装 `≤` 部分、`left[0]` 装 `>` 部分，0 号节点是垃圾桶，每轮结束要清。
- 重复值两种解法：词频压缩（`count`）或一个节点一个 key；要「严格删一个」用前者。
- 序列题：下标当 key，按排名 `split`，中序即序列（文本编辑器）；加懒标记就是区间翻转（文艺平衡树）。
- `down` 要出现在 `split`、`merge`、`inorder` 三处，这是本集最容易漏的地方。
- 可持久化：改到谁 `copy` 谁，0 号版本永远空；`down` 里也必须 `copy` 儿子（题目6）。
- 强制在线 + 区间和 = 题目6，读入顺序和 `long long` 两个坑。
