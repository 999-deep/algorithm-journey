# 110【扩展】线段树专题1-线段树原理和代码详解

> 视频：[算法讲解110（B站 · 左程云）](https://www.bilibili.com/video/BV12i421X76h)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树状数组、线段树、倍增 ST 表，A 组国赛用得上，机试基本不考

**本集解决什么**：把线段树这一套骨架一次钉死——区间固定二分、堆式下标、`up / down / lazy` 三个函数——然后只换两样东西：维护什么信息（和 / 最大值）、支持什么修改（范围加 / 范围重置），排出六道题。练完这六道，写线段树就是填空。

**先学什么**：PPT 第 1 页原话是「讲解020、讲解021、讲解022 - 递归、归并排序、归并分治，有助于理解线段树的代码」，即 [020 递归](../notes/class020.html)、[021 归并排序](../notes/class021.html)、[022 归并分治](../notes/class022.html)。线段树就是"把归并分治的切法固化下来"，递归参数的传递方式与这三节完全一致。专题顺序：110（本节，原理）→ [111 离散化、二分搜索、特别修改](../notes/class111.html) → [112 维护更多类型的信息](../notes/class112.html) → 113 区间合并 → 114 开点/历史最值 → 115 扫描线。

## 题目目录

- [线段树怎么摆、为什么开 4n（HowManySpace）](#p1)
- [Code01 范围加 + 范围求和（洛谷 P3372）](#p2)
- [Code02 范围重置 + 范围求和](#p3)
- [Code03 范围加 + 查询最大值](#p4)
- [Code04 范围重置 + 查询最大值](#p5)
- [Code05 重置 + 增加 + 求和（两种修改并存）](#p6)
- [Code06 重置 + 增加 + 查询最大值（洛谷 P1253）](#p7)

**文件**

| 文件 | 对应题 | 模式 |
| --- | --- | --- |
| [HowManySpace.cpp](../cpp/class110/HowManySpace.cpp) | 4n 空间实测（教学程序） | 无输入 |
| [Code01_SegmentTreeAddQuerySum.cpp](../cpp/class110/Code01_SegmentTreeAddQuerySum.cpp) | [P3372](https://www.luogu.com.cn/problem/P3372) | ACM |
| [Code02_SegmentTreeUpdateQuerySum.cpp](../cpp/class110/Code02_SegmentTreeUpdateQuerySum.cpp) | 无（对数器验证） | 无输入 |
| [Code03_SegmentTreeAddQueryMax.cpp](../cpp/class110/Code03_SegmentTreeAddQueryMax.cpp) | 无（对数器验证） | 无输入 |
| [Code04_SegmentTreeUpdateQueryMax.cpp](../cpp/class110/Code04_SegmentTreeUpdateQueryMax.cpp) | 无（对数器验证） | 无输入 |
| [Code05_SegmentTreeUpdateAddQuerySum.cpp](../cpp/class110/Code05_SegmentTreeUpdateAddQuerySum.cpp) | 无（对数器验证） | 无输入 |
| [Code06_SegmentTreeUpdateAddQueryMax.cpp](../cpp/class110/Code06_SegmentTreeUpdateAddQueryMax.cpp) | [P1253](https://www.luogu.com.cn/problem/P1253) | ACM |
| [tests.cpp](../cpp/class110/tests.cpp) | 全集对拍 | `#define NO_MAIN` 后 include 全部 |

---

## 一、线段树怎么摆、为什么开 4n

**关键观察**：线段树的「摆法」是六条死规定，与题目无关——① 下标从 1 开始；② 规模 `[1, n]` 建树时固定，之后不能改；③ 任何区间一律从中点切成 `[l, mid]`、`[mid+1, r]`，`mid = (l+r)>>1`，不做任何平衡优化；④ 区间信息存在连续数组里，根是下标 1；⑤ 左子 `i<<1`、右子 `i<<1|1`；⑥ 区间 `[l, r]` 与下标 `i` 的对应关系由递归参数 `l, r, i` 一路带着走，不用额外数组记录。第 ⑥ 条是关键——三个参数永远同进同出，就不会错位。

**状态与不变量**：整棵树建好后，"一个节点对应哪个区间"永不改变。任意一次范围修改/查询，递归到节点 `i` 时只有三种关系：任务是它的超集（整段命中，走 lazy 后直接返回）、与它无交（不进入）、部分相交（`down` 下发懒标记后往两边递归，回来 `up` 合并）。三件套的职责就是：`up` 用子节点拼父节点，`down` 把父的懒标记传给子，`lazy` 把"整段被统一修改"这件事 O(1) 记在节点上。

**关键一步**：节点编号是纯算术，没有指针也没有存边。

```cpp
int mid = (l + r) >> 1;
build(l, mid, i << 1);
build(mid + 1, r, i << 1 | 1);
up(i);                       // 父 = 左右合并
```

**边界与易错**：

- **4n 是宽松上界，不是紧的**。`HowManySpace.cpp` 逐个 `n` 递归求出真正用到的最大下标：实测最大倍数出现在 **`n = 8256`，需要 32513 个位置，倍数 3.93811**；`n = 10000` 只要 32753 个位置（3.2753 倍）。下限是 `2n-1`（满二叉树取到）。所以 `MAXN << 2` 一定够，但别以为"刚好 4n"。
- 信息数组按 `i << 2` 开（`4 * MAXN`），`i` 最大能到 `4n` 量级，开成 `MAXN` 会越界。
- `n = 1` 时整棵树只有一个下标 1，`build(1,1,1)` 不进入分叉，所有 `down` 都不会被触发。

**自测**：直接跑 `HowManySpace.exe`，末尾三行应为 `范围[1~9999]，需要空间32753，倍数=3.27563` / `范围[1~10000]，需要空间32753，倍数=3.2753` / `其中的最大倍数，范围[1~8256]，需要空间32513，倍数=3.93811`（本次已运行）。另外 `tests.cpp` 用一份 BFS 逐层展开的独立实现把 `n = 1..10000` 全部交叉验证了一遍，并断言 `2n-1 ≤ maxi ≤ 4n`、`2^k` 时正好 `2n-1`——能把"4n 够不够"从背结论变成可验证的事实。

**复杂度**：建树 O(n)，单次修改/查询 O(log n)，空间 4n。

## 二、Code01：范围加 + 范围求和（洛谷 P3372）

**关键观察**：维护累加和时，"整段每个数加 v"可以直接算出新和——`sum += v * 区间长度`；同时记下"这一段整体还欠 v"的懒标记 `addTag`，留给以后再下发。这就是懒标记的全部含义：**我已经替你把整段改对了，但没往下改；等我需要走进去的时候，再把欠的补给你的孩子。**

**状态与不变量**：

| 数组 | 含义 |
| --- | --- |
| `sum[i]` | 节点 `i` 区间的**真实**和（已经把 `addTag[i]` 的贡献算进去了） |
| `addTag[i]` | 节点 `i` 整段待下发给子节点的加量；`0` 表示没有欠账 |

不变量：任一时刻 `sum[i]` 对得起自己这一段；`addTag[i] == 0` 时两个子节点的 `sum` 也是最新的（没有欠账）。

**关键一步**：三个函数的顺序不能乱——命中整段就 `lazy` 后返回；否则先 `down`，再往两边递归，最后 `up`。

```cpp
static void lazy(int i, long long v, int n) { sum[i] += v * n; addTag[i] += v; }
static void down(int i, int ln, int rn) {
    if (addTag[i] != 0) {
        lazy(i << 1, addTag[i], ln);
        lazy(i << 1 | 1, addTag[i], rn);
        addTag[i] = 0;                     // 发完必须清零
    }
}
```

`ln = mid - l + 1`、`rn = r - mid` 是两个子区间各自的长度，**不能都用 `n/2`**：`n` 为奇数时左右不等长，`sum += v * n` 会算错。

**边界与易错**：

1. `down` 只发一次，且必须清零；漏清零会让同一笔加被反复叠加。
2. 查询也要 `down`：`query` 部分命中时必须把欠账推给子节点，否则读到的是旧 `sum`。
3. 往两边递归的两个判断是 `jobl <= mid` 和 `jobr > mid`，**互相独立**，不能写成 `else if`。
4. `jobl <= l && r <= jobr` 是"整段被任务包住"，顺序不能反（写成 `l <= jobl && jobr <= r` 就成了"任务被整段包住"，只在单点时成立）。
5. 原实现 `MAXN = 100001`，对应 `n ≤ 10⁵`；`sum` 与懒标记都用 `long long`（题面保证任意时刻区间和在 64 位内，范围据洛谷题面**待核实**到具体条目）。

**自测**：洛谷 P3372 样例，输入

```
5 5
1 5 4 2 3
2 2 4
1 2 3 2
2 3 4
1 1 5 1
2 1 4
```

应输出 `11 / 8 / 20`（本次已运行）。这条能抓到"查询没 down"（第二问会输出 6 而不是 8）和"`ln/rn` 用错"（第三问对不上）。

**复杂度**：建树 O(n)，单次操作 O(log n)，总 O((n+m) log n)；空间 O(n)（常数 4）。

## 三、Code02：范围重置 + 范围求和

**关键观察**：重置不是加法的特例——把一段全改成 `v` 之后，这一段**之前的所有加量都作废**，所以不能靠"加一个补偿值"实现，必须整段赋值：`sum = v * 长度`。

**状态与不变量**：需要一对标记——`change[i]`（要重置成的值）和 `hasUpdate[i]`（这段到底有没有待下发的重置）。**不能拿 `change[i] == 0` 当"没有重置"**，因为 0 是合法的重置值。

**关键一步**：

```cpp
static void lazy(int i, long long v, int n) {
    sum[i] = v * n;          // 赋值，不是 +=
    change[i] = v;
    hasUpdate[i] = true;
}
```

`build` 结束时也要把 `change[i] = 0; hasUpdate[i] = false;` 清掉，否则那些从没被重置过的节点会被当成"有标记"，把 0 当成真实值下发。

**边界与易错**：

1. `hasUpdate` 必须和 `change` 成对设置、成对清除；只清一个，下一次 `down` 会把过期值再发一遍。
2. `build` 里那段清零不能省（原 java 也是这么写的）——它是唯一保证"未访问节点无标记"的地方。
3. 只有重置没有加，所以 `down` 里不需要长度之外的任何信息；但 `lazy` 仍要长度算 `sum`。
4. 本题无提交链接，靠对数器验证，不要把 `main` 当成题目输入格式。

**自测**：`main` 是原 java 的对数器（`n=1000`、`v=2000`、`t=5×10⁶` 次随机"重置/查询"，`srand(110)` 固定种子），输出 `测试开始` / `测试结束`，中间一旦不一致就打印 `出错了!`（本次已运行，无 `出错了!`）。`tests.cpp` 另外用暴力数组和分块两份独立实现，在 `n ∈ {1,2,3,5,8,17,60}` 上各跑 200 轮、再加 `n = 10⁵` 跑 3000 轮对拍。能抓到"`hasUpdate` 与 `change` 不同步"和"`build` 忘了清标记"。

**复杂度**：单次 O(log n)，空间 O(n)。

## 四、Code03：范围加 + 查询最大值

**关键观察**：整段加 `v` 之后，"这一段的最大值"就是"原来的最大值 + v"——不需要长度，也不关心里面谁最大。这是最大值比累加和更好写的地方：`lazy` 连区间长度都不用传。

**关键一步**：

```cpp
static void lazy(int i, long long v) { max[i] += v; addTag[i] += v; }
static void down(int i) { if (addTag[i] != 0) { lazy(i<<1, addTag[i]); lazy(i<<1|1, addTag[i]); addTag[i] = 0; } }
```

**边界与易错**：

1. `query` 里合并答案是取 max，初值必须是 `LLONG_MIN`，**不能写 0**：数组全负时 0 会冒充答案。
2. C++ 里成员数组叫 `max` 会遮蔽 `std::max`，类内调用必须写 `std::max(...)`（本实现就是这么处理的）；否则编译期报"no matching function"。
3. 两个分支是"取 max"，不是"相加"，别从 Code01 复制过来忘了改。

**自测**：对数器 `main`（`n=1000`、`5×10⁶` 次随机加/查最大）输出 `测试开始` / `测试结束`，无 `出错了!`（本次已运行）。能抓到"查询初值写成 0"（全负数据立刻暴露）和"加完忘了 `up`"。

**复杂度**：单次 O(log n)，空间 O(n)。

## 五、Code04：范围重置 + 查询最大值

**关键观察**：整段重置成 `v` 后，这一段的最大值**就是 v**——连 `up` 都不用算，直接赋值。这是四种基础组合里 `lazy` 最短的一个。

**关键一步**：

```cpp
static void lazy(int i, long long v) { max[i] = v; change[i] = v; hasUpdate[i] = true; }
```

**边界与易错**：

1. 仍然必须用 `hasUpdate` 区分"没重置"和"重置成 0"——重置值可以为负、可以为 0。
2. `max[i] = v` 是赋值；写成 `+=` 就是把重置当加，逻辑全错。
3. `down` 里发的是 `change[i]`（目标值），不是 `max[i] - 旧值` 之类的差值。

**自测**：对数器 `main`（重置/查最大，`5×10⁶` 次）输出 `测试开始` / `测试结束`，无 `出错了!`（本次已运行）。这条专抓"把重置写成加"：连续两次重置同一段后，加法的写法会把两次的值叠起来。

**复杂度**：单次 O(log n)，空间 O(n)。

## 六、Code05：重置 + 增加 + 求和（两种修改并存）

**关键观察**：一旦两种懒标记同时存在，就出现了**顺序问题**。节点上可能同时欠着"重置成 c"和"加 a"两笔账，它们不满足交换律：先重置再加 = `c + a`，先加再重置 = `c`。所以必须约定一个固定顺序，并且所有函数都遵守它——本实现约定：**节点状态 = 先把整段重置成 `change`（若 `hasUpdate`），再整段加 `addTag`**。

**状态与不变量**：

| 标记 | 含义 |
| --- | --- |
| `hasUpdate[i]` + `change[i]` | 这段最早欠的一笔"重置成 change" |
| `addTag[i]` | 在重置之后叠加的加量 |

不变量：`sum[i]` 与这三者一致；子节点收到 `down` 后，状态也变成同一套语义（先 reset 后 add）。

**关键一步**：`down` 里**先发重置，再发加**；`updateLazy` 必须把 `addTag` 清零，`addLazy` 必须保留重置标记。

```cpp
static void down(int i, int ln, int rn) {
    if (hasUpdate[i]) { updateLazy(i<<1, change[i], ln); updateLazy(i<<1|1, change[i], rn); hasUpdate[i] = false; }
    if (addTag[i] != 0) { addLazy(i<<1, addTag[i], ln); addLazy(i<<1|1, addTag[i], rn); addTag[i] = 0; }
}
static void updateLazy(int i, long long v, int n) { sum[i] = v*n; addTag[i] = 0; change[i] = v; hasUpdate[i] = true; }
static void addLazy(int i, long long v, int n) { sum[i] += v*n; addTag[i] += v; }
```

三句"必须"的理由：① 先 add 后 reset 会让刚加的值被 reset 整个盖掉；② `updateLazy` 不清 `addTag`，旧的加量会在下一次 `down` 里再叠一遍；③ `addLazy` 不清 `change/hasUpdate`，因为"这段重置成 c"这个事实还在，加只是在它上面叠加。

**边界与易错**：

1. 这是本集最容易写错的一道：单测"只有加"或"只有重置"都对，混着跑几轮就崩。必须用对数器。
2. `MAXN = 1000001`，`arr / sum / addTag / change` 四个 `long long` 数组 + 一个 `bool`，约 **108 MB**；洛谷内存限制**待核实**。空间紧的话可以把 `hasUpdate` 换成 `change` 的哨兵值（但要想清楚哨兵是否合法）。
3. `build` 里三个标记都要清（`addTag/change/hasUpdate`）。

**自测**：对数器 `main`（`n=1000`，`5×10⁶` 次随机"加/重置/查询"，`op = rand()%3`）输出 `测试开始` / `测试结束`，无 `出错了!`（本次已运行，2.75 s）。`tests.cpp` 再用分块结构对拍：`n ∈ {1,2,3,5,8,17,60}` 各 300 轮 + `n = 10⁶` 跑 2000 轮，最后加整段不变量——全段重置 3 后整段和 = `3×10⁶`，再全段加 4 后 = `7×10⁶`，单点重置成 -5 后该点为 -5。

**复杂度**：单次 O(log n)；建树 O(n)。

## 七、Code06：重置 + 增加 + 查询最大值（洛谷 P1253）

**关键观察**：双标记协议与 Code05 完全同构，只把 `up` 换成取 max、`lazy` 去掉长度参数。**协议（先 reset 后 add）不变**——这是它能同时支持两种修改的根本。

**关键一步**：

```cpp
static void updateLazy(int i, long long v) { max[i] = v; addTag[i] = 0; change[i] = v; hasUpdate[i] = true; }
static void addLazy(int i, long long v) { max[i] += v; addTag[i] += v; }
```

`down` 依旧是先 `updateLazy` 后 `addLazy`。输入格式：`1 l r v` 重置、`2 l r v` 区间加、`3 l r` 查最大值。

**边界与易错**：

1. 操作码的映射别弄反：洛谷 P1253 是 1=重置、2=加、3=查询（与原 java 一致）。
2. 查询初值 `LLONG_MIN`，重置值可为负。
3. `MAXN = 1000001`，对应 `n, m ≤ 10⁶`；四个 `long long` 数组同样约 108 MB。
4. n=10⁶ 的递归深度只有 20 层左右，栈不会爆；爆栈风险在"递归建图"那类题，不在线段树。

**自测**：手算样例——`5 5` / `1 2 3 4 5` / `3 1 5`（→5）/ `1 1 3 10`（前三个变 10）/ `3 1 5`（→10）/ `2 2 4 -5` / `3 2 3`（→5），实跑输出 `5 / 10 / 5`（本次已运行）。洛谷 P1253 的**官方样例未在本地留存比对，待核实**；正确性由 `tests.cpp` 的分块对拍兜底（`n=10⁶`、2000 轮 + 整段不变量：全重置 3 → 最大值 3，全加 4 → 7，`[10,20]` 加 -100 后整段最大仍是 7、单点 15 为 -93）。

**复杂度**：单次 O(log n)，总 O((n+m) log n)；空间 16n 字节量级（四个 long long + 一个 bool）。

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 字段与方法同名 | Java 允许 `long[] add` 和 `void add(...)` 并存，C++ 不允许 → 懒数组改名 `addTag`、`hasUpdate`，方法名保留 |
| `max` 遮蔽 | 成员数组叫 `max` 会挡住 `std::max`，类内必须写 `std::max(a, b)` |
| 成员数组声明 | `inline static long long sum[MAXN << 2];` —— 每个 `struct` 一套独立静态数组，`tests.cpp` 才能把 7 个实现一起 include |
| 整数宽度 | 原 java 全用 `long`，C++ 对应 `long long`（Windows 上 `long` 只有 32 位，写 `long` 会静默溢出） |
| 随机数 | `Math.random()` → `rand()`，固定 `srand(110)` 保证对数器可复现 |
| 输入输出 | `BufferedReader + StreamTokenizer + PrintWriter` → 关同步的 `cin/cout`；`main` 用 `#ifndef NO_MAIN` 包住，供 `tests.cpp` 复用 |
| 递归传参 | 全部 `static` 函数 + 三元组 `(l, r, i)`，与 java 的写法一一对应，不做任何"对象封装"改造 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++ -std=c++17 -O2 -Wall` 逐个编译 `cpp/class110` 下 8 个 `.cpp`，全部 0 error、0 warning。`Code01` 与 `tests.cpp` 额外加 `-Wl,--stack,268435456` 再编一次，同样 0 error、0 warning。
- `Code01` 跑洛谷 P3372 样例（`5 5 / 1 5 4 2 3 / 2 2 4 / 1 2 3 2 / 2 3 4 / 1 1 5 1 / 2 1 4`），本次实跑输出：`11` `8` `20`。
- `Code06` 跑手算样例，本次实跑输出：`5` `10` `5`。
- `Code02 / Code03 / Code04 / Code05` 的对数器 main 本次实跑：均只打印 `测试开始`、`测试结束`，无 `出错了!`（耗时分别 2.29 s / 2.48 s / 2.46 s / 2.75 s）。
- `HowManySpace` 本次实跑末尾三行：`范围[1~9999]，需要空间32753，倍数=3.27563`、`范围[1~10000]，需要空间32753，倍数=3.2753`、`其中的最大倍数，范围[1~8256]，需要空间32513，倍数=3.93811`。
- `tests.cpp` 本次实跑输出 `all pass`（7.10 s）：P3372 官方样例三点；`n ∈ {1,2,3,5,8,17,60}` 六道各 200~300 轮暴力+分块对拍；`n=10⁵` 四道各 3000 轮；`n=10⁶` 两道各 2000 轮；`n=10⁶` 整段不变量；HowManySpace 的 BFS 交叉验证与 `2n-1 ≤ maxi ≤ 4n` 断言。
- 待核实：① 洛谷 P1253 官方样例未在本地比对（用自造手算样例代替）；② P3372 的数据范围按原实现 `MAXN = 100001` 反推为 `n ≤ 10⁵`，未逐条核对题面；③ `Code05/Code06` 在 `MAXN = 10⁶` 时静态数组约 108 MB，洛谷内存限制未核对。
- 未改 `cpp/` 下任何实现。

</details>
