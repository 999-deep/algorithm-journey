# 201【挺难】Link-Cut Tree（动态树）

> 视频：[算法讲解201（B站 · 左程云）](https://www.bilibili.com/video/BV1HL7V6HEsP)

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

**本集解决什么**：树在不停变。连边、断边、换根、改点权，每一步之后还要立刻回答「x 到 y 这条路径上的异或和 / 权值和 / 最大点权」。倍增 LCA 和树剖都建立在「树的形状固定」上，断一条边就得重建整张表。LCT 换了个思路：把树拆成一堆**实链**，每条实链用一棵 splay 维护，`access` 负责把任意一条根到点的路径拼成一条实链。所有操作均摊 O(log n)，树怎么改都行。

**先学什么**：PPT 第 1 页标注的前置是 讲解110-线段树、讲解153-Splay树、讲解161-树链剖分——[110](../notes/class110.html)、[153](../notes/class153.html)、[161](../notes/class161.html)。其中 splay 是必需的（LCT 的辅助树就是 splay，旋转、提根、懒标记全照搬），树剖负责提供直觉：**LCT 就是「实链可以随时改」的树剖**，线段树换成了 splay。本节是 LCT 专题第 1 讲：201 原理和模版题目（本节）、202 维护路径与边双连通分量、203 维护边权与生成树、204 维护子树与图结构。

## 题目目录

- [LCT 的原理：把树拆成一堆 splay](#p1)
- [P3690 动态树（模版）](#p2)
- [SP8791 Dynamic LCA（砍掉维护信息的 LCT）](#p3)
- [P2147 洞穴勘测（只维护连通性）](#p4)
- [P3950 部落冲突（断边 + 恢复边）](#p5)
- [P4312 OTOCI（路径点权和）](#p6)
- [P3203 弹飞绵羊（哨兵点 + 路径长度）](#p7)
- [P2173 Network（C 张 LCT 分颜色）](#p8)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_LCT1.cpp](../cpp/class201/Code01_LCT1.cpp) / [Code01_LCT2.cpp](../cpp/class201/Code01_LCT2.cpp) | [P3690](https://www.luogu.com.cn/problem/P3690) | ACM；Java 转写 / 作者 C++ 版 |
| [Code02_DynamicLCA1.cpp](../cpp/class201/Code02_DynamicLCA1.cpp) / [Code02_DynamicLCA2.cpp](../cpp/class201/Code02_DynamicLCA2.cpp) | [SP8791](https://www.luogu.com.cn/problem/SP8791) | ACM；同上 |
| [Code03_CaveSurvey1.cpp](../cpp/class201/Code03_CaveSurvey1.cpp) / [Code03_CaveSurvey2.cpp](../cpp/class201/Code03_CaveSurvey2.cpp) | [P2147](https://www.luogu.com.cn/problem/P2147) | ACM；同上 |
| [Code04_Conflict1.cpp](../cpp/class201/Code04_Conflict1.cpp) / [Code04_Conflict2.cpp](../cpp/class201/Code04_Conflict2.cpp) | [P3950](https://www.luogu.com.cn/problem/P3950) | ACM；同上 |
| [Code05_OTOCI1.cpp](../cpp/class201/Code05_OTOCI1.cpp) / [Code05_OTOCI2.cpp](../cpp/class201/Code05_OTOCI2.cpp) | [P4312](https://www.luogu.com.cn/problem/P4312) | ACM；同上 |
| [Code06_Bounce1.cpp](../cpp/class201/Code06_Bounce1.cpp) / [Code06_Bounce2.cpp](../cpp/class201/Code06_Bounce2.cpp) | [P3203](https://www.luogu.com.cn/problem/P3203) | ACM；同上 |
| [Code07_Network1.cpp](../cpp/class201/Code07_Network1.cpp) / [Code07_Network2.cpp](../cpp/class201/Code07_Network2.cpp) | [P2173](https://www.luogu.com.cn/problem/P2173) | ACM；同上 |

每题的 `_1` 是照着原 `.java` 逐行转写的 C++（`struct` + `inline static` 数组成员，方法名照抄），`_2` 是作者贴在 `.java` 注释里的那版 C++（全局数组 + 自由函数）。**两张表逻辑逐行一致**，差别只在写法：`_2` 少了 `C::` 前缀、数组在全局。七道题共用一套板子，只用 `up()` 装不同的汇总信息、用 `main()` 换操作的语义。另有 [brute_test.py](../cpp/class201/brute_test.py) 对这 7 题做随机小数据对拍。

---

## 一、LCT 的原理：把树拆成一堆 splay

**关键观察**：树剖把「每条重链」用线段树维护，链是固定的。LCT 把「每条**实链**」用一棵 splay 维护，而实链是**动态**的：`access(x)` 可以把从根到 x 的路径重新划分成一条实链，代价只是改若干个 splay 的根。

规则只有三条：

1. 原树的边分成**实边**和**虚边**。实边连成若干条**实链**，每条实链内部按原树深度递增串联，用一棵 splay 维护（中序遍历 = 深度顺序）。
2. splay 里 `ls`/`rs` 是辅助树内的左右儿子；`fa` 同时兼两个身份：**在 splay 内部**是正常父节点，**在 splay 顶部**则指向这条实链顶端节点在原树里的父亲（虚边），也就是「认父不认子」。
3. 于是「x 是不是辅助 splay 的根」不能看 `fa[x]==0`，得看它是不是父节点的某个儿子：

```cpp
bool isroot(int x) { return ls[fa[x]] != x && rs[fa[x]] != x; }
```

**状态与不变量**：

- 一棵辅助 splay 的中序遍历 = 一条实链，且深度严格递增。
- 每个点的 `fa` 唯一；若 `x` 是 splay 顶（`isroot(x)`），`fa[x]` 是虚边父节点，此时 `x` 在父的 splay 里**不是**儿子。
- `rev[x]` 表示「以 x 为根的整棵 splay 需要左右翻转」，翻转是为了让 x 变成原树根（深度顺序整体倒过来）。

**核心操作 `access(x)`**：把「原树根 → x」变成一条实链，且 x 是这条链的末端。

```cpp
void access(int x) {
    for (int y = 0; x; y = x, x = fa[x]) {
        splay(x);      // 把 x 转到它这棵辅助树的根
        rs[x] = y;     // 右儿子比 x 深：把上一次处理的更深那段接上来
        up(x);         // 汇总信息跟着变
    }
}
```

每次循环都做三件事：`splay(x)` 把 x 提到本段顶端 → 原来的右儿子被踢掉（那条实链从此变成虚边，`fa` 还指着 x，正好符合「认父不认子」）→ 接上 `y`（上一轮更深的那段）。循环沿 `fa` 往上爬，爬到 `fa==0` 为止，此时 x 已经是真正的树根。

**关键一步**：`makeroot(x)` 与 `split(x, y)`。

```cpp
void makeroot(int x) { access(x); splay(x); reverse(x); }   // x 变成原树根
void split(int x, int y) { makeroot(x); access(y); splay(y); } // y 的 splay = x→y 整条路径
```

`access(x)` 之后 x 是深度最大的点，它到根的路径全在 x 这棵 splay 里。**整条路径翻转（打 rev）后，x 的深度变成最小，就成了原树的根**，树的连通关系一点没变。`split` 则是把 x 提成根以后，`access(y)` 让 y 到根（= x）的路径成为一条实链，此时 y 的 splay 里恰好就是这条路径的全部点，**`up` 维护的信息就长在 y 上**。

**边界与易错**：

- **`splay` 之前必须先把 x 到根的标记下传完**，否则旋转的是没翻转的树。做法是压栈收集路径、从顶往下 `down`（见 Code01 的 `splay`）。这是 LCT 最常见的一处重写错误。
- `rotate` 里只有 `if (!isroot(f))` 才需要改 `g` 的儿子——因为 f 可能是 splay 顶，`fa[f]` 是虚边父节点，不能动它。
- `findroot(x)` 找的是**原树根**：`access(x); splay(x);` 之后一路往左走（中序最小 = 深度最小），每步都要 `down`；走到底再 `splay` 回去，摊还复杂度才成立。
- `link` 前要 `makeroot(x)`（否则 x 不一定是自己那棵树的根，`fa[x]=y` 就把整棵树挂歪了），还要判 `findroot(y) != x` 防止成环。
- `cut(x, y)` 的判据要写全：`makeroot(x)` 后 `x` 是根，若 `x-y` 直接相连，则 y 一定在 x 的右子树上且 `y` 没有左儿子（深度只差 1）。

**复杂度**：单次 `access` 是若干次 splay，splay 的摊还分析给出**均摊 O(log n)**；任何 LCT 操作（`makeroot` / `split` / `link` / `cut` / `findroot`）都是常数次 `access`，同样均摊 O(log n)。空间 O(n)。

---

## 二、Code01：P3690 动态树（模版）

**关键观察**：题目要的是「路径异或和」，这是个可合并的信息——只要三个数摞起来：`xor(左子树) ^ xor(右子树) ^ 自己的权值`。所以 `up` 只有一行，`split(x, y)` 之后 `xorsum[y]` 就是答案。

```cpp
void up(int x) { xorsum[x] = xorsum[ls[x]] ^ xorsum[rs[x]] ^ arr[x]; }
```

**状态与不变量**：`xorsum[x]` 是 x 这棵**辅助 splay 子树**的异或和（不是原树子树）。所有 `ls`/`rs` 改动之后都得 `up`，否则汇总值会和结构脱节。

**关键一步**：四个操作的落点。

| 操作 | 写法 | 说明 |
| --- | --- | --- |
| `0 x y` | `split(x, y); cout << xorsum[y]` | y 的 splay 就是整条路径 |
| `1 x y` | `makeroot(x); if (findroot(y) != x) fa[x] = y;` | 判重连通 |
| `2 x y` | `makeroot(x); if (findroot(y) == x && fa[y] == x && !ls[y]) fa[y] = rs[x] = 0, up(x);` | 直连才砍 |
| `3 x v` | `splay(x); arr[x] = v; up(x);` | 改完立刻 `up` |

`cut` 的判据逐条对上「x-y 是一条边」：`findroot(y)==x` 保证相连；`fa[y]==x && !ls[y]` 保证 y 是 x 的右儿子且深度只差 1（若 y 还有左儿子，说明 x 与 y 之间还夹着点）。

**边界与易错**：

- `isroot` 不能用 `fa[x]==0` 代替——虚边父节点也让 `fa[x]!=0`，用错会死循环在旋转里。
- `splay` 里压栈收集的是 `x, fa[x], fa[fa[x]]...` 直到 `isroot`，之后**从栈顶（最靠根）往下** `down`，顺序反了等于没下传。
- `access` 里踢掉的旧右儿子不置 `fa=0`：它要留着 `fa` 指 x，才能靠它往上爬（这正是「认父不认子」）。
- 题目保证 `0` 查询时 x、y 连通，所以 `solve` 里 `split` 前不再判连通；`2` 删除的边也保证存在。
- `op3` 是「改点权」不是「加」，先 `splay` 再赋值再 `up`。

**自测**：

```
3 7
1 2 4
1 1 2
1 2 3
0 1 3
3 2 8
0 1 3
2 2 3
0 1 2
```

预期 `7 / 13 / 9`：`7 = 1^2^4`；`13 = 1^8^4`；最后一条砍掉 `2-3` 后 `1-2` 只剩两点，`9 = 1^8`。第三行专抓「改点权后 `up` 漏了」和「删边后汇总值没更新」两种错——如果 `op3` 不 `up`，第二个答案会错。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：每次操作均摊 O(log n)，总 O((n+m) log n)，空间 O(n)。

---

## 三、Code02：SP8791 Dynamic LCA（砍掉维护信息的 LCT）

**关键观察**：这道题只要「谁是 LCA」，不维护任何汇总信息，而且**树根始终是 1、不用换根**——于是整套 LCT 退化成最薄的形态：

```cpp
void up(int x) { }      // 没有信息要合并
void splay(int x) { /* 不提根时不用 down，因为没有 rev */ }
```

`rev` 和 `down` 全部消失，`splay` 只剩双旋。**能省的东西都是「维护值」和「换根」带来的**，这是理解 LCT 各部分职责最直接的样例。

**关键一步**：`access` 的返回值。

```cpp
int access(int x) {
    int ans = 0;
    for (int y = 0; x; y = x, x = fa[x]) {
        splay(x);
        rs[x] = y;
        ans = x;      // 最后一次循环的 x
    }
    return ans;
}
int lca(int x, int y) { if (x == y) return x; access(x); return access(y); }
```

`access(x)` 之后，x 到根的路径是一条实链。再 `access(y)` 时，循环从 y 一路往上爬，每段都接到已存在的那条链上；**最后被访问（`ans` 记下）的那个 x，就是 y 向上的路径第一次撞进旧实链的位置**——也就是 lca。所以 `lca = access(y)` 的返回值，`access(x)` 只是铺垫。

另外两个操作靠「谁是谁的孩子」而不是「谁是根」：

```cpp
void makeson(int x, int y) { access(x); splay(x); fa[x] = y; } // x 成为 y 的孩子
void cutfa(int x) { access(x); splay(x); fa[ls[x]] = 0; ls[x] = 0; } // 砍 x 与父亲的边
```

`cutfa` 里：`access(x); splay(x)` 后 x 的左子树就是「根 → x 的父亲」这条链，链的**最右端**（深度最大）正是 x 的父节点，而它是 x 的直接左儿子——所以 `fa[ls[x]] = 0; ls[x] = 0` 就把这条边切了，整棵左子树一起脱出去。

**边界与易错**：

- `lca(x, x)` 必须特判：两次 `access` 同一节点时第二次循环第一次迭代 `ans` 就会是 x 自身，但顺序不同会拿到别的东西，老实特判最省心。
- `makeson` 要求 x 是所在树的**根**、且 x、y 不连通（题目保证）；少了 `makeroot` 这题不需要，但 `access(x); splay(x)` 这两步不能省，否则 x 不是 splay 顶，`fa[x]=y` 会把一棵 splay 从中间挂走。
- `cutfa` 要求 x 不是根（题目保证）。
- 没有 `rev` 就**绝不能**有 `makeroot`，也不能在 `splay` 里 `down`——`down` 是空实现，写了也没用，但会让人误以为有翻转。

**自测**：

```
5 8
link 1 2
link 3 2
link 4 3
link 5 4
lca 3 5
cut 4
lca 4 5
lca 2 3
```

预期 `3 / 4 / 2`：树是 `1-2-3-4-5` 一条链，`lca(3,5)=3`；砍掉 4 的父边后 4-5 单独成树，`lca(4,5)=4`；`lca(2,3)=2`。最后一条最难：若 `lca` 写成「先 access(x) 再取 x」，结果会是 2 也可能对，但换组数据必错——真正区分点在 `cut` 之后 `fa` 是否被清干净。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：每次操作均摊 O(log n)，总 O((n+m) log n)，空间 O(n)。

---

## 四、Code03：P2147 洞穴勘测（只维护连通性）

**关键观察**：Connect / Destroy / Query 全部可以归结为一件事——`findroot(x) == findroot(y)`。没有路径信息，所以 `up` 是空函数：

```cpp
void up(int x) { }
```

但**`rev` 一个都不能少**：Connect 时不知道谁该当父亲，标准做法是 `makeroot(x)` 再 `fa[x] = y`；Destroy 时更要 `makeroot(x)` 才能把 x 顶成根再用 `cut` 判据。所以这题的 `splay` 仍然要带 `down`。

**关键一步**：

```cpp
void connect(int x, int y) { makeroot(x); if (findroot(y) != x) fa[x] = y; }
void destroy(int x, int y) { makeroot(x); if (findroot(y) == x && fa[y] == x && !ls[y]) fa[y] = rs[x] = 0, up(x); }
bool query(int x, int y) { return findroot(x) == findroot(y); }
```

`findroot` 结尾那次 `splay(x)` 不是装饰：把刚走到的最左点转回根，均摊 O(log n) 才成立；不转的话连续 `findroot` 会退化。

**边界与易错**：

- 题目保证 Destroy 的边存在，`n` 只有 1e4，但操作有 2e5，`MAXN=10001`。
- 输出是大写 `Yes` / `No`。
- `Connect` 不会连已连通的点（题目保证），但板子里 `findroot(y) != x` 判一下更稳。
- `query` 里两次 `findroot` 都会改辅助树结构，结果不影响正确性，只影响常数。

**自测**：

```
4 6
Connect 1 2
Connect 2 3
Query 1 3
Destroy 2 3
Query 1 3
Query 1 1
```

预期 `Yes / No / Yes`。第二条 `Query` 抓「Destroy 只清了 `fa` 没清 `ls`」的错（那样 2 仍能走到 3）；最后一条抓「自己和自己算不算连通」的边界。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：每次操作均摊 O(log n)，总 O(m log n)，空间 O(n)。

---

## 五、Code04：P3950 部落冲突（断边 + 恢复边）

**关键观察**：题目问「x 与 y 之间有没有断掉的边」，等价于**问 x、y 现在连不连通**——因为原图是一棵树，两点间路径唯一，路径上有一条断边就不连通。于是和 P2147 是同一件事，只是多了一步「记住断的是哪条边，之后按编号恢复」：

```cpp
int cutx[MAXN], cuty[MAXN], cutc;      // 第 i 次开战断的边
// C x y :  cut(x, y); cutx[++cutc] = x; cuty[cutc] = y;
// U x  :  cutc 不变（题目保证不会撤销同一个），link(cutx[x], cuty[x]);
// Q x y:  cout << (findroot(x) == findroot(y) ? "Yes" : "No");
```

**关键一步**：`U` 的参数是「第几次 `C` 操作」，不是查询编号——所以要用一个独立计数器 `cutc` 顺序给断边编号；恢复时 `link` 原来的两个端点，**不需要**先判断重连顺序，因为断开后两点必然分属两棵树。

**边界与易错**：

- n、m 都到 3e5，`MAXN = 300001`；一开始要把题目给的 n-1 条树边全 `link` 起来，别漏。
- `U` 恢复的边之后还可能再次被 `C` 断掉（新编号），所以 `cutx/cuty` 只做追加，不回收。
- `Q` 输出大写 `Yes`/`No`；`C`/`U` 不输出。
- 这题 `up` 也是空函数，一样不能省 `rev`。

**自测**：

```
4 5
1 2
2 3
3 4
Q 1 4
C 2 3
Q 1 4
U 1
Q 1 4
```

预期 `Yes / No / Yes`。`C 2 3` 是第一次开战（编号 1），所以 `U 1` 恢复的正是它；若把 `U` 的编号当成查询序号，就会断错边。本次已运行，`_1`/`_2` 输出与预期一致（`m` 一定要写成 5，多写会让最后一条读空，输出多一行）。

**复杂度**：建树的 n-1 次 `link` 加 m 次操作，均摊 O((n+m) log n)，空间 O(n)。

---

## 六、Code05：P4312 OTOCI（路径点权和）

**关键观察**：和 Code01 一模一样的板子，只把 `up` 从异或换成加法：

```cpp
void up(int x) { sum[x] = sum[ls[x]] + sum[rs[x]] + arr[x]; }
```

三种操作：`bridge x y` 判连通（不连通才连，输出小写 `yes`/`no`）、`penguins x y` 把 x 的点权**改成** y（不输出）、`excursion x y` 求路径点权和（不连通输出 `impossible`）。

**关键一步**：`split(x, y)` 之后直接读 `sum[y]`：

```cpp
void excursion(int x, int y) {
    if (findroot(x) != findroot(y)) { cout << "impossible\n"; return; }
    split(x, y);
    cout << sum[y] << '\n';
}
```

`int` 够用：点权 ≤ 1e4、点数 ≤ 3e4，`3e8` 不溢出，不用开 `long long`。

**边界与易错**：

- `bridge` 已连通必须输出 `no` **且不能连边**，否则 LCT 里出现环，后面全乱。
- 输出是小写 `yes`/`no`（和 P2147 的大写 `Yes`/`No` 不同），`impossible` 全小写。
- `penguins` 是「赋值」不是「加」：`splay(x); arr[x] = y; up(x);`，且**不输出任何东西**。
- 代码里留了 `cut`，但这题不会删边，没用上。

**自测**：

```
3
1 2 3
5
bridge 1 2
excursion 1 2
penguins 1 10
excursion 1 2
excursion 1 3
```

预期 `yes / 3 / 12 / impossible`。第三行抓「penguins 漏了 `up`」（会输出 3）；最后一行抓「不连通没判」（会输出 10 或乱数）。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：每次操作均摊 O(log n)，总 O((n+m) log n)，空间 O(n)。

---

## 七、Code06：P3203 弹飞绵羊（哨兵点 + 路径长度）

**关键观察**：每个点 `i` 固定往 `i + f[i]` 跳，这是一片**森林**（每个点出度 1，跳出去就没边了）。问题「跳几次被弹飞」= 从 x 沿边走直到越界，走的边数。加一个**虚拟点 `n+1`**，把所有「会跳出去」的边指向它，森林就变成一棵以 `n+1` 为根的树；答案 = x 到 n+1 路径上的**边数 = 点数 − 1**。

**关键一步**：`up` 维护 splay 子树大小，查询就是「路径点数减一」：

```cpp
void up(int x) { siz[x] = siz[ls[x]] + siz[rs[x]] + 1; }

// 建边：i -> min(i + f[i], n+1)
// 查询 1 x：split(x, n+1); cout << siz[n+1] - 1;
// 修改 2 x y：
cut(x, min(x + f[x], n + 1));
f[x] = y;
link(x, min(x + f[x], n + 1));
```

**`cut` 必须在改 `f[x]` 之前调用**——`cut` 的目标点是从旧 `f[x]` 算出来的，顺序反了就砍错边、留下一条孤儿边。

**边界与易错**：

- 输入是 **0 基**（装置编号 0~n-1）！代码里读进来立刻 `x++`，转成 1 基后再进 LCT。
- 虚拟点编号 `n+1`（不是 `n`），`MAXN = 200002`，`siz[1..n+1]` 初值全 1。
- 跳出去写成 `min(x + f[x], n + 1)`：可能一步就飞出界，也可能落在 n+1 上，都归到虚拟点。
- 查询必须用 `split(x, n+1)`（`makeroot(x)` + `access(n+1)`），`siz[n+1]` 才是 x 到根的整棵子树大小。

**自测**：

```
5
1 2 2 3 1
5
1 0
1 3
2 2 1
1 2
1 0
```

`f = [1,2,2,3,1]`。预期 `3 / 1 / 2 / 3`：0 号跳 `0→1→3→4` 再一步飞出去，3 步；3 号一步飞出去；改 f[2]=1 后 2 号跳 `2→3→4→` 飞，2 步；0 号不受影响仍 3 步。最后一行专抓「改边时先改 f 再 cut」和「虚拟点没更新」的错。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：建树 O(n log n)，每次操作均摊 O(log n)，总 O((n+m) log n)，空间 O(n)。

---

## 八、Code07：P2173 Network（C 张 LCT 分颜色）

**关键观察**：颜色数 `C ≤ 10`，边只在同色内成环才有意义。于是**每种颜色开一张 LCT**，点重编号成 `c * n + x`：颜色 `c` 里的点 x 就是编号 `c*n + x`。这样一张 LCT 里永远只有同色边，「同色路径最大点权」就是普通 LCT 查询。

**关键一步**：改边颜色要判四个条件，返回码是这题的骨架。

```cpp
int updateEdge(int x, int y, int c) {
    long long key = (long long) min(x, y) << 32 | max(x, y);
    int p = edgeColor[key];              // 当前颜色，0 表示这条边不存在
    if (p == c) return 4;                // 已经是这个颜色：算成功
    if (nodeDegree[c][x] >= 2 || nodeDegree[c][y] >= 2) return 1;  // Error 1.
    if (findroot(node(c, x)) == findroot(node(c, y))) return 2;    // Error 2.
    disconnect(p); connect(c);
    return 4;                            // Success.
}
```

判定顺序不能换：先查 map（没有这条边直接 `No such edge.`），再看是不是同色（同色要算成功），然后才判度数、判成环。`nodeDegree[c][x]` 记的是颜色 c 下 x 的度数，只增不减之外还要在 `disconnect` 里减——漏了会导致之后误报 Error 1。

**状态与不变量**：每种颜色 c 下的边集必须始终是**森林**（无环），这就是 Error 2 的含义；`arr[node(c,x)]` 存 x 在颜色 c 里的点权，`maxv` 维护 splay 子树最大点权。

**边界与易错**：

- `MAXN = 100001` 正好等于 `C * n` 的上界 `10 * 1e4`，节点编号从 `0*n+x` 起，注意 `x` 是 1 基。
- `op0 x val` 改点权要对**所有颜色**都改：`for c in [0, C): splay(node(c,x)); arr=val; up(...)`。
- `op2 c x y` 不连通（或 x、y 不同树）输出 `-1`；同色路径最大点权读 `maxv[node(c,y)]`。
- `maxv` 初值是 0，依赖点权非负；若题目允许负权，初值应改成 `-INF`（**待核实**：P2173 的点权范围）。
- 边的键 `(min<<32)|max` 要求 x、y ≤ 1e4，`int` 移位到 `long long` 前先强转。

**自测**：

```
3 2 2 5
10 20 30
1 2 0
2 3 1
2 0 1 2
0 1 5
2 0 1 2
1 1 2 1
2 1 1 2
```

预期 `20 / 20 / Success. / 20`：颜色 0 只有边 1-2，`max(5,20)=20`；把边 2-3 从颜色 1 改到颜色 1 是「同色」→ `Success.`；颜色 1 下 1 与 2 不相连，但 `1 1 2 1` 真的把 1-2 加进颜色 1，于是 `max(5,20)=20`。第三条抓「同色没直接返回 4 而是去走度数判断」。本次已运行，`_1`/`_2` 输出与预期一致。

**复杂度**：每种操作 O(log n)（`op0` 是 C 次），总 O(C·(n+m) log n)，空间 O(C·n)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 位置 | Java 原版 | C++ 转写 | 写错会怎样 |
| --- | --- | --- | --- |
| 数组位置 | 类成员 `int[] fa` | `struct` + `inline static`（`_1`）或全局 `int fa[]`（`_2`） | 放栈上会爆（单个数组成员 1e5 级、7 个数组） |
| 数组大小 | `new int[MAXN]`，0 号也占位 | 1 基，`MAXN` 要比上界多 1 | 少 1 就踩到 `arr[0]` 之外的死区 |
| 递归/迭代 | 全部迭代（LCT 本身无递归） | 同样迭代，splay 用 `sta[]` 存路径 | 若把 `down` 改成递归下传，深链会爆栈 |
| `boolean` 翻转标记 | `boolean rev[]` | `bool rev[]`，`!rev[x]` | 用 `int` 存要记得初始化 0 |
| 输出 | `System.out.println` | `cout << ... << '\n'` + `ios::sync_with_stdio(false)` | 用 `endl` 刷 3e5 行会 TLE |
| 键值 | `HashMap<Pair,Integer>` | `(long long)min<<32 \| max` 塞进 `unordered_map<long long,int>` | 用 `x*n+y` 在 n=1e4 时也够，但移位写法更省 |
| 哨兵 | Java 版也建虚拟点 `n+1` | 同 | `siz` 初值漏了虚拟点，答案会少 1 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

**编译**：14 个文件全部通过 `g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456`，0 error，0 warning。

| 文件 | 结果 |
| --- | --- |
| Code01_LCT1 / Code01_LCT2 | 通过 |
| Code02_DynamicLCA1 / Code02_DynamicLCA2 | 通过 |
| Code03_CaveSurvey1 / Code03_CaveSurvey2 | 通过 |
| Code04_Conflict1 / Code04_Conflict2 | 通过 |
| Code05_OTOCI1 / Code05_OTOCI2 | 通过 |
| Code06_Bounce1 / Code06_Bounce2 | 通过 |
| Code07_Network1 / Code07_Network2 | 通过 |

**随机对拍**：[brute_test.py](../cpp/class201/brute_test.py) 对 7 题各造 120 组小数据（点数、操作数都很小），用独立暴力（邻接表 + BFS / 直接模拟）跑出答案，再和 `_1`、`_2` 两个可执行文件比对：

```
[ok] Code01_LCT 120 组
[ok] Code02_DynamicLCA 120 组
[ok] Code03_CaveSurvey 120 组
[ok] Code04_Conflict 120 组
[ok] Code05_OTOCI 120 组
[ok] Code06_Bounce 120 组
[ok] Code07_Network 120 组
all pass
```

**手工自测**（每题都实跑过 `_1` 与 `_2`，两者输出完全一致）：

| 题 | 输入 | 实跑输出 |
| --- | --- | --- |
| Code01 | `3 7 / 1 2 4 / 1 1 2 / 1 2 3 / 0 1 3 / 3 2 8 / 0 1 3 / 2 2 3 / 0 1 2` | `7 / 13 / 9` |
| Code02 | `5 8 / link 1 2 / link 3 2 / link 4 3 / link 5 4 / lca 3 5 / cut 4 / lca 4 5 / lca 2 3` | `3 / 4 / 2` |
| Code03 | `4 6 / Connect 1 2 / Connect 2 3 / Query 1 3 / Destroy 2 3 / Query 1 3 / Query 1 1` | `Yes / No / Yes` |
| Code04 | `4 5 / 1 2 / 2 3 / 3 4 / Q 1 4 / C 2 3 / Q 1 4 / U 1 / Q 1 4` | `Yes / No / Yes` |
| Code05 | `3 / 1 2 3 / 5 / bridge 1 2 / excursion 1 2 / penguins 1 10 / excursion 1 2 / excursion 1 3` | `yes / 3 / 12 / impossible` |
| Code06 | `5 / 1 2 2 3 1 / 5 / 1 0 / 1 3 / 2 2 1 / 1 2 / 1 0` | `3 / 1 / 2 / 3` |
| Code07 | `3 2 2 5 / 10 20 30 / 1 2 0 / 2 3 1 / 2 0 1 2 / 0 1 5 / 2 0 1 2 / 1 1 2 1 / 2 1 1 2` | `20 / 20 / Success. / 20` |

**待核实**：P2173 的点权是否可能为负（`maxv` 初值 0 是否安全）；其余各题的点权、边权范围按代码头注释的 `1e4`/`1e5` 标注，未逐题回原站核对。

</details>
