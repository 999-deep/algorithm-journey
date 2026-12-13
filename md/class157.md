# 157【挺难】可持久化线段树和标记永久化

> 视频：[算法讲解157（B站 · 左程云）](https://www.bilibili.com/video/BV1bSc6eREi4)

> **适用范围**：B · 蓝桥 A 组国赛 / NOI 提高组 — 可持久化数据结构；机试和蓝桥 B 组基本不考，但「历史版本」「区间第 k 小」是它的直接原型

**本集解决什么**：可持久化的核心只有一句：修改时只复制被改动的那条路径，没碰过的子树继续和旧版本共用。于是一次修改只多 `O(log n)` 个节点，任意历史版本都能按根节点编号取回。范围修改有两种做法——经典做法在 `pushdown` 时复制孩子，节点多；标记永久化让标记停在节点上不下传，查询沿途累加，节点少。最后两题把这两套拼起来做成「带时间戳、可回退」的完整结构。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解110 - 线段树的原理；讲解111 - 值域线段树、线段树的离散化」。先看 [110 线段树的原理](../notes/class110.html)、[111 值域线段树、线段树的离散化](../notes/class111.html)。PPT 把本集分成四块：单点修改的可持久化（题 1、2）、范围修改的可持久化（题 3、5）、标记永久化（题 4）。

## 题目目录

- [Code01 单点修改的可持久化数组：只复制一条链](#p1)
- [Code02 区间第 k 小：值域版本相减](#p2)
- [Code03 范围修改的经典持久化：pushdown 前先复制孩子](#p3)
- [Code04 标记永久化：标记不下传](#p4)
- [Code05 标记永久化 + 可持久化：省掉复制孩子](#p5)

**文件**：五个实现各有两个版本（`1` 是 Java 移植版，`2` 是原 C++ 版，逻辑相同）——[Code01_PointPersistent1.cpp](../cpp/class157/Code01_PointPersistent1.cpp) / [Code01_PointPersistent2.cpp](../cpp/class157/Code01_PointPersistent2.cpp)、[Code02_PointPersistent1.cpp](../cpp/class157/Code02_PointPersistent1.cpp) / [Code02_PointPersistent2.cpp](../cpp/class157/Code02_PointPersistent2.cpp)、[Code03_RangePersistentClassic1.cpp](../cpp/class157/Code03_RangePersistentClassic1.cpp) / [Code03_RangePersistentClassic2.cpp](../cpp/class157/Code03_RangePersistentClassic2.cpp)、[Code04_TagPermanentization1.cpp](../cpp/class157/Code04_TagPermanentization1.cpp) / [Code04_TagPermanentization2.cpp](../cpp/class157/Code04_TagPermanentization2.cpp)、[Code05_RangePersistentLessSpace1.cpp](../cpp/class157/Code05_RangePersistentLessSpace1.cpp) / [Code05_RangePersistentLessSpace2.cpp](../cpp/class157/Code05_RangePersistentLessSpace2.cpp)；对拍在 [tests.cpp](../cpp/class157/tests.cpp)。

---

## 一、Code01：单点修改的可持久化数组（洛谷 P3919）

**题目**：长度 n 的数组，`m` 条操作：`v 1 x y` 基于 v 号版本把 x 位置改成 y 并生成新版本；`v 2 x` 基于 v 号版本打印 x 位置的值，新版本与 v 相同。版本号就是操作编号，`n,m ≤ 10^6`。

**关键观察**：一次单点修改只影响「根到叶」这一条链上的 `O(log n)` 个节点。复制链上每个节点，左/右孩子指针照抄，只有走向的那一侧换成递归返回的新节点；没走到的子树直接指向旧版本，旧版本一个字节都不动。所以版本之间是「共享 + 分叉」，不是整棵拷贝。

**关键一步**：

```cpp
int rt = ++cnt;
ls[rt] = ls[i]; rs[rt] = rs[i]; value[rt] = value[i];   // 先克隆
if (l == r) value[rt] = jobv;
else if (jobi <= mid) ls[rt] = update(jobi, jobv, l, mid, ls[rt]);  // 只改一侧
else rs[rt] = update(jobi, jobv, mid + 1, r, rs[rt]);
return rt;
```

查询是只读的：`v 2 x` 那一步 `root[i] = root[version]`，不需要复制任何节点。

**边界与易错**：
- `MAXT = 23n`：`n = m = 10^6` 时每次修改新增约 21 个节点，23n 余量很小。三张 int 数组合计约 276 MB，是本题的主要开销，别按普通线段树的 `4n` 来开。
- 查询操作也必须写 `root[i]`，否则后续以 i 号版本为基准的操作会读到 0。
- 下标 1~n，`build` 建满整棵树；0 号版本就是初始数组。
- 递归深度是 `log n`，这里不用管爆栈。

**自测**（本次已运行）：`5 10 / 59 46 14 87 41 / 0 2 1 / 0 1 1 14 / 0 1 1 57 / 0 1 1 88 / 0 2 4 / 0 2 5 / 0 2 4 / 0 1 4 100 / 1 2 4 / 1 1 4` → `59`、`87`、`41`、`87`、`87`。最后两条基于 1 号版本：8 号版本把位置 4 改成了 100，1 号版本仍是 87。专抓「取错版本根」——把这棵树的版本指针当成全局数组，就会读到 100。

**复杂度**：单次 `O(log n)`，空间 `O(n + m log n)`，`m = 10^6` 时约 2.3×10^7 个节点。

---

## 二、Code02：区间第 k 小（洛谷 P3834，主席树）

**题目**：n 个数，m 次询问 `l r k`，输出 `arr[l..r]` 中第 k 小的数。`n,m ≤ 2×10^5`，`0 ≤ arr[i] ≤ 10^9`。

**关键观察**：把「下标前缀」做成版本：`root[i]` 是插入了 `a[1..i]` 的**值域**线段树，每个节点存该名次区间里出现了几个数。那么 `[l,r]` 的计数分布就是 `root[r] - root[l-1]`——两棵树的对应节点直接相减。求第 k 小时从根往下，先看左子树差值：够 k 就往左，不够就 `k -= 差值` 往右。

**关键一步**：

```cpp
int lsiz = siz[ls[v]] - siz[ls[u]];        // u = root[l-1], v = root[r]
if (lsiz >= jobk) return query(jobk, l, mid, ls[u], ls[v]);
else return query(jobk - lsiz, mid + 1, r, rs[u], rs[v]);
```

插入时 `siz[rt] = siz[i] + 1`，只沿名次所在的一侧递归。

**边界与易错**：
- 值域到 1e9，必须先离散化：排序去重得到 `s` 个名次，查询得到名次后再 `sorted[rank]` 还原成原值。
- 0 号版本是空树（所有 `siz = 0`），`prepare()` 里先 `build(1, s)`。
- 查询用 `root[l-1]` 而不是 `root[l]`；左子树不够时要先减 `lsiz` 再往右。
- 重复数字靠计数自然处理，不需要去重成唯一元素。
- `MAXT = 22n`，插入深度约 `log2(s)+1`。

**自测**（本次已运行）：`5 5 / 25957 6405 15770 26287 26465 / 2 2 1 / 3 4 1 / 4 5 1 / 1 2 2 / 4 4 1` → `6405`、`15770`、`26287`、`25957`、`26287`。专抓「忘了减左子树」：例如 `1 2 2` 应从整段计数里减掉左半再往右，直接拿 k 比会错。

**复杂度**：建树加插入 `O(n log n)`，每次查询 `O(log n)`，空间 `O(n log n)`。

---

## 三、Code03：范围修改的经典持久化（洛谷 SP11470 / SPOJ TTM）

**题目**：初始数组是 0 号版本，时间戳 `t=0`。`C x y z` 在当前版本区间加 z 生成 `t+1` 版本并 `t++`；`Q x y` 查当前版本区间和；`H x y z` 查 z 号版本区间和；`B x` 把时间戳拨回 x。`n,m ≤ 10^5`。

**关键观察**：普通懒标记线段树一旦 `pushdown`，就会修改孩子的 `sum/add`——而孩子可能是旧版本共享的，改它等于篡改历史。所以持久化版在 `down` 里必须**先把两个孩子各复制一份**，再往复制品上下传；更新路径上的节点则由 `addRange` 自己复制。旧的 `add` 标记也不能原地清，清的是新克隆节点上的标记。

**关键一步**：

```cpp
static void down(int i, int ln, int rn) {
    if (add[i] != 0) {
        ls[i] = clone(ls[i]);          // 先复制，再改
        rs[i] = clone(rs[i]);
        lazy(ls[i], add[i], ln);
        lazy(rs[i], add[i], rn);
        add[i] = 0;
    }
}
```

**边界与易错**：
- `clone` 必须把 `sum` 和 `add` 一起复制，只复制孩子指针会丢历史标记。
- `B x` 只改 `t`，不动任何版本，也不新建版本；`Q` 用 `root[t]`，`H` 用 `root[z]`。
- `sum`、`add`、`lazy` 的乘法都要 `long long`：1e5 次加 1e9，和能到 1e14。
- `MAXT = 70n`：每次修改 = 路径节点复制 + `down` 的两孩子复制，常数远大于单点修改，实测 1e5 次操作用掉 471 万节点（约 47n）。
- Java 版逻辑正确但过不了本题时限（通过标准按 C++ 运行时间定），要交 C++。

**自测**（本次已运行）：`5 8 / 1 2 3 4 5 / Q 1 5 / C 2 4 10 / Q 1 5 / H 1 5 0 / B 0 / Q 1 5 / B 1 / Q 2 3` → `15`、`45`、`15`、`15`、`25`。`B 0` 之后必须查到 0 号版本的 15，`B 1` 之后 `Q 2 3` 是 12+13=25。专抓「`down` 不复制孩子」——那样 `H 1 5 0` 会读到被改过的历史。

**复杂度**：单次 `O(log n)`（常数约 4 倍），空间 `O(n + m log n)`。

---

## 四、Code04：标记永久化（洛谷 P3372）

**题目**：普通线段树，区间加、区间求和，但要求用**标记永久化**实现。`n,m ≤ 10^5`。

**关键观察**：标记永久化就是「不下传」：覆盖到整个节点时把标记留在该节点，之后再也不 push。代价是 `sum[i]` 的语义变了——它只统计「来到过本节点或停在本节点」的修改，**不包含**祖先整段覆盖本节点的那些修改。所以查询要带一个 `addHistory`：走到哪，就把沿途祖先的标记累加起来；当查询整段覆盖某节点时，答案 = `sum[i] + addHistory × 区间长度`。

**关键一步**：

```cpp
// 修改：无论是否整段覆盖，都先按交集长度更新 sum
sum[i] += jobv * (min(jobr, r) - max(jobl, l) + 1);
if (jobl <= l && r <= jobr) addTag[i] += jobv;   // 停在这里
else { /* 只往有交集的子树递归 */ }

// 查询：整段覆盖时补上祖先标记；往下时把本节点标记并入 addHistory
if (full) return sum[i] + addHistory * (r - l + 1);
query(..., addHistory + addTag[i], ...);
```

**边界与易错**：
- 整段覆盖返回时**不要**再加 `addTag[i]`：它已经算进 `sum[i]` 了，再加就重复。
- 修改时 `sum` 用的是「任务区间与本节点区间的交集长度」，不是本节点全长。
- `long long` 全程；本题答案可到 1e14。
- `build` 里记得把 `addTag` 清零；永久化没有 `pushdown`，也不需要复制孩子。
- 这题本质是普通线段树，考的是「能不能不 pushdown 也把和算对」。

**自测**（本次已运行）：`5 5 / 1 5 4 2 3 / 2 2 4 / 1 2 3 2 / 2 3 4 / 1 1 5 1 / 2 1 4` → `11`、`8`、`20`。手算：初始 `[1,5,4,2,3]`，`2~4` 和 11；`[2,3]` 各加 2 后 `[1,7,6,2,3]`，`3~4` 和 8；全体加 1 后 `[2,8,7,3,4]`，`1~4` 和 20。专抓「整段覆盖又加了一遍 tag」。

**复杂度**：单次 `O(log n)`，空间 `O(n)`。

---

## 五、Code05：标记永久化 + 可持久化（HDU 4348 To the moon）

**题目**：与题 3 完全相同的四种操作，`n,m ≤ 10^5`，多组数据读到 EOF。

**关键观察**：题 3 的节点大头是 `down` 里复制两个孩子。改用标记永久化后，修改路径上只复制自己，标记停在覆盖节点，**永远不需要 pushdown，也就永远不用复制孩子**：节点上限从 70n 降到 25n。查询是只读的，沿路把祖先 `addTag` 累加进 `addHistory` 即可，不产生任何新节点。

**关键一步**：

```cpp
int rt = ++cnt;
ls[rt] = ls[i]; rs[rt] = rs[i];
sum[rt] = sum[i] + jobv * (min(jobr, r) - max(jobl, l) + 1);
addTag[rt] = addTag[i];
if (jobl <= l && r <= jobr) addTag[rt] += jobv;   // 停住，不 down
else { /* 递归到复制后的孩子 */ }
```

**边界与易错**：
- HDU 4348 是**多组**数据、读到 EOF；`1` 号文件在 `solve()` 外层包了 `while (in.hasNext())`，每组开头 `init()` 清 `cnt` 和 `t`，否则上一组的节点号会串到下一组。
- `query` 的 `addHistory` 初值传 0；整段覆盖时同样不要再加本节点 `addTag`。
- 时间戳回退 `B` 与题 3 一样只改 `t`。
- `sum` 用 `long long`；`jobv` 也可能是负的（HDU 原题有负数），`min/max` 不能手写错。
- `MAXT = 25n`，实测 1e5 次操作只用 282410 个节点，余量很足。

**自测**（本次已运行）：`10 5 / 1 2 3 4 5 6 7 8 9 10 / Q 4 4 / Q 1 10 / Q 2 4 / C 3 6 3 / Q 2 4` → `4`、`55`、`9`、`15`。最后一条：3~6 各加 3 后，2~4 是 2+6+7=15。专抓「多组不清 `cnt`」——把这份输入拼两遍，第二组若不清计数器，版本根会越界或指到上一组节点。

**复杂度**：单次 `O(log n)`，空间 `O(n + m log n)`，常数比题 3 小得多。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `left` / `right` / `size` | 与 `std::left`、`std::right`、`std::size` 重名，统一改 `ls` / `rs` / `siz` |
| 方法名 `add` | Code03 的成员数组也叫 `add`，C++ 不允许同名，方法改 `addRange` |
| 静态数组 | 原 `new int[MAXN]` 收进 `struct` 的 `static` 成员，统一 `init()` 清 `cnt`（Code03/05 还要清 `t`） |
| `long` | `sum`、`add`、`lazy` 的中间量全改 `long long`，输出用 `%lld` |
| 输入 | 1e6 规模用 `fread` 手写读入；普通规模 `cin` 关同步即可 |
| `MAXT` | 23n / 22n / 70n / 25n 是每题的生命线，按 `4n` 开必挂 |
| 多组数据 | HDU 4348 读到 EOF，每组重新 `init()`；题 3 是单组 |
| Java 版过不了 | Code03/05 的 Java 版逻辑对但超时/超空间（标准按 C++ 定），交 C++ 版 |
| 提交 | 结构体名改 `Main`，删掉本地 `main` 或保留 `#ifndef NO_MAIN` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456"` 编译 10 个实现 + `tests.cpp`，**0 error、0 warning**（GCC 16.2.0，w64devkit）。
- `tests.exe` 本次实跑（全量）：

```
class157 可持久化线段树 —— 测试开始
[1] P3919 可持久化数组 ... ok
[2] P3834 静态区间第 k 小 ... ok
[3] SP11470 TTM 区间加/历史版本 ... ok
[4] P3372 线段树区间加/区间和 ... ok
[5] HDU4348 To the moon ... ok
[1] P3919 最大规模 n=m=1e6 ... ok (cnt1=12474171 cnt2=12474171)
[2] P3834 最大规模 n=m=2e5 ... ok (cnt1=3669863 cnt2=3669863)
[3] SP11470 最大规模 n=m=1e5 ... ok (cnt1=4713207 cnt2=4713207)
[4] P3372 最大规模 n=m=1e5 ... ok
[5] HDU4348 最大规模 n=m=1e5 ... ok (cnt1=282410 cnt2=282410)
all pass（共 3652 次端到端比对）
```

- 各实现 main 本次实跑（输入即各题「自测」中的样例）：
  - Code01（P3919）→ `59 / 87 / 41 / 87 / 87`
  - Code02（P3834）→ `6405 / 15770 / 26287 / 25957 / 26287`
  - Code03（SP11470）→ `15 / 45 / 15 / 15 / 25`
  - Code04（P3372）→ `11 / 8 / 20`
  - Code05（HDU4348）→ `4 / 55 / 9 / 15`
- 待核实：本集没有修改 `cpp/`。`Code05_*` 文件头声称「原 Java 版只读一组数据」，本次未对照 `src/class157` 的 Java 原文核实，只确认了 C++ 版确实按多组读到 EOF 处理；`SP11470` 的 Java 版「过不了」也来自源码注释，未实跑 Java。

</details>
