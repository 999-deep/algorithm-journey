# 153【挺难】Splay树

> 视频：[算法讲解153（B站 · 左程云）](https://www.bilibili.com/video/BV1xPioYPEXZ)

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

**本集解决什么**：Splay 树整个结构只有一个动作——**提根（splay）**：把任意节点通过一串旋转顶到根，或顶到某个指定节点下面，全程不破坏搜索二叉树性质。提根分三种情况：**zig**（上升一步就到）、**zig-zig**（爷爷、父亲、当前点一字型，父亲先上、当前点再上）、**zig-zag**（之字型，当前点连上两次），用势能分析证明 n 次操作总时间 O(n log n)。会提根之后，同一套代码能干两件事：当**有序表**用（六种操作模版、强制在线加强版），当**区间结构**用（按下标建树，用「第 k 名」定位区间端点，配懒标记做翻转/赋值/区间和/最大子段和）。

**先学什么**：PPT 第 1 页标注的前置是「讲解044-前缀树」（原话，整个专题的要求）。本集是「有序表专题」第 6 讲：148 AVL、149 跳表、150 替罪羊树、151 笛卡尔树/Treap、[152 FHQ Treap](../notes/class152.html)、**153 Splay 树（本节）**。PPT 原话还写了两句要紧的：竞赛必带模版是「替罪羊树、Treap 树、FHQ Treap 树、Splay 树」；「Splay 树是实现 Link-Cut-Tree 的关键」，LCT 在【挺难】阶段讲。

## 题目目录

- [Code01：Splay 模版——六种操作（P3369）](#p1)
- [Code02：郁闷的出纳员（P1486）](#p2)
- [Code03：文艺平衡树——区间翻转（P3391）](#p3)
- [Code04：书架——按下标搬运（P2596）](#p4)
- [Code05：维护数列——全套懒更新（P2042）](#p5)
- [FollowUp：强制在线的平衡树（P6136）](#p6)
- [ShowDetail：提根到底把长链缩短了多少](#p7)

**文件索引**

| 文件 | 原题 | 说明 |
| --- | --- | --- |
| [Code01_Splay1.cpp](../cpp/class153/Code01_Splay1.cpp) / [Code01_Splay2.cpp](../cpp/class153/Code01_Splay2.cpp) | [P3369](https://www.luogu.com.cn/problem/P3369) | 六种操作模版；两版逻辑完全相同（2 版是原作者的 C++ 版） |
| [Code02_FrustratedCashier1.cpp](../cpp/class153/Code02_FrustratedCashier1.cpp) / [Code02_FrustratedCashier2.cpp](../cpp/class153/Code02_FrustratedCashier2.cpp) | [P1486](https://www.luogu.com.cn/problem/P1486) | 全局懒偏移 + 一次砍掉一整棵左子树 |
| [Code03_LiteraryTree1.cpp](../cpp/class153/Code03_LiteraryTree1.cpp) / [Code03_LiteraryTree2.cpp](../cpp/class153/Code03_LiteraryTree2.cpp) | [P3391](https://www.luogu.com.cn/problem/P3391) | 区间翻转，两个哨兵定区间 |
| [Code04_Bookcase1.cpp](../cpp/class153/Code04_Bookcase1.cpp) / [Code04_Bookcase2.cpp](../cpp/class153/Code04_Bookcase2.cpp) | [P2596](https://www.luogu.com.cn/problem/P2596) | `pos[]` 直接定位节点，摘下再插入 |
| [Code05_MaintainSequence1.cpp](../cpp/class153/Code05_MaintainSequence1.cpp) / [Code05_MaintainSequence2.cpp](../cpp/class153/Code05_MaintainSequence2.cpp) | [P2042](https://www.luogu.com.cn/problem/P2042) | 赋值/翻转/区间和/最大子段和，回收站复用节点 |
| [FollowUp1.cpp](../cpp/class153/FollowUp1.cpp) / [FollowUp2.cpp](../cpp/class153/FollowUp2.cpp) | [P6136](https://www.luogu.com.cn/problem/P6136) | 参数异或上次答案，强制在线 |
| [ShowDetail.cpp](../cpp/class153/ShowDetail.cpp) | 无（自测） | 一字型/之字型长链提根前后高度 |
| [tests.cpp](../cpp/class153/tests.cpp) | — | `#define NO_MAIN` 后 include 全部实现，7 组对拍 |

---

## 一、Code01：Splay 模版——六种操作（P3369）

**关键观察**：Splay 树没有任何平衡因子，**平衡性完全靠「每次操作后提根」这个动作一点点造出来**。所以模版里唯一需要写对的是 `rotate` 和 `splay`，其余操作都是普通 BST 查找 + 收尾时提根。旋转本身只是改几个父子指针再更新 `size`，`up(i) = size[left[i]] + size[right[i]] + 1`。

**为什么 `splay` 要带 `goal` 参数**：`splay(i, 0)` 是提根；`splay(i, goal)` 是把 `i` 顶到 `goal` 的直接儿子位置。现在看起来只是模版里多一个参数，但**后面所有区间题（三、四、五）和 LCT 全靠它**——「把 `l-1` 提到根、把 `r+1` 提到 `l-1` 下面」这个套路没有 `goal` 参数根本写不出来。

**关键一步**：三种情况用「爷爷是否已到目标」统一判断，不用分三种写：

```cpp
// splay(i, goal)：把 i 反复上旋，直到父亲是 goal；goal == 0 即提根
int f = father[i], g = father[f];
while (f != goal) {
    if (g != goal) {
        if (lr(i) == lr(f)) rotate(f);   // zig-zig，父亲先上
        else rotate(i);                  // zig-zag，自己先上
    }
    rotate(i);
    f = father[i]; g = father[f];
}
if (goal == 0) head = i;
```

`rotate(int i)` 里判断方向不要写两套 if，用 `lr(i) = (right[father[i]] == i) ? 1 : 0`：右儿子就 `right[f] = left[i]`、`left[i] = f`，左儿子反过来；再按 `sonf` 把 `i` 挂到爷爷 `g` 上（`g != 0` 才挂），最后 `up(f); up(i);`。

**状态与不变量**：`add` 里相等的数一律往右走（`if (key[i] <= num) i = right[i];`），于是全树满足 **左子树 < 根 ≤ 右子树**；`rank(num)` 用 `if (key[i] >= num) 往左 else 累加 size[left]+1 往右`，两边正好对上。

**边界与易错**：
- **删除前必须先确认这个数存在**：`int kth = rank(num); if (kth != rank(num + 1))` —— `rank(num)` 和 `rank(num+1)` 相等就说明没有 `num`，直接返回。不判这一下会把「排名第 kth 的数」当成 `num` 删掉，模版题以外会静默错。
- **删两个孩子的节点**：先把第 `kth` 名（就是要删的 `num`）提到根 `i`，再把第 `kth+1` 名 `j` 提到 `i` 下面（`splay(j, i)`），于是 `i` 的左子树整块挂到 `left[j]` 上，最后 `head = j`。
- 收尾一定要 `if (head != 0) father[head] = 0;`。原来 Java 版无条件写 `father[head] = 0`，删成空树时写的是 `father[0] = 0`——单次运行无害，但**这是唯一一处会写脏 0 号位的地方**，如果后续代码出现 `splay(0, ...)` 就会死循环。C++ 版加了 `if`。
- `remove` 里必须先 `int i = find(kth)` 再 `splay(i, 0)`：此时 `i` 就是 `num` 的节点，**不要**用 `find(num)` 那种「走到空」的写法。

**自测**：输入

```
6
1 5
1 3
3 5
4 2
5 4
6 4
```

预期 `2 5 3 5`：`rank(5)=2`；第 2 小是 5；4 的前驱 3；4 的后继 5。**本次已运行，输出 `2 5 3 5`，两版一致。** 这组能抓到「相等往左走」的错误（排名会算成 1）和「`splay(last,0)` 写成 `splay(i,0)`」的错误（前驱后继退化成 0）。

**复杂度**：单次操作均摊 O(log n)（势能分析，不是最坏 O(log n)），空间 O(n)。

---

## 二、Code02：郁闷的出纳员（P1486）

**关键观察**：全局加/减**不进树**。用一个 `change` 变量当懒偏移，树里存**相对工资** `工资 - change`；判断「谁该走」也用相对值：`limit - change - 1`，所有相对值 ≤ 它的员工一起离职。

**关键一步**：一次 splay 就能砍掉一整棵子树——因为「离职的人」在有序表里恰好是一段前缀：

```cpp
static void departure() {
    int num = limit - change - 1;          // 相对值 <= num 的都留不住
    int ans = 0;
    for (int i = head; i != 0;) {          // 找「比 num 大的最小值」
        if (key[i] > num) { ans = i; i = left[i]; } else i = right[i];
    }
    if (ans == 0) head = 0;                // 全军覆没
    else { splay(ans, 0); left[head] = 0; up(head); }
}
```

`splay(ans, 0)` 之后，比它小的全在左子树里，把 `left[head]` 置 0 再 `up(head)` 就删完了——**不用一个个删**。

**边界与易错**：
- `I x` 只有 `x >= limit` 才入表，并且 `enter++` 也在这层 if 里面。**入职时就低于下限的人不算员工**，所以最后打印的离职人数是 `enter - size[head]`，不是 `enter` 减去别的什么。
- 树里存相对值，`F x` 必须 `index(...) + change` 还原；`index` 里算的是第 `size[head] - x + 1` 小（第 x 大）。
- `departure` 找的是「**大于** `num` 的最小值」，判断写成 `key[i] > num`。写成 `>=` 会把 `limit - change - 1` 这个恰好留下的人踢掉。
- `index(int x)` 用非递归下降（`size[left[i]] >= x` 往左、`< x` 减去左半边+1 往右、否则 `i = 0`），最后 `splay(last, 0); return key[last];`，这样 `last` 不会变成 0。

**自测**：输入

```
5 30
I 30
I 40
S 10
F 1
F 2
```

预期 `30`、`-1`、`1`：30 入表→40 入表→降 10 后 30 变成相对值 20 但实际 20，低于下限被踢→第 1 大是 30→第 2 大不存在→共入职 2 人、剩 1 人。**本次已运行，输出 `30 -1 1`，两版一致。**

**复杂度**：每次操作 O(log n)，`departure` 一次也是 O(log n)（不管踢掉多少人），总计 O(m log n)。

---

## 三、Code03：文艺平衡树——区间翻转（P3391）

**关键观察**：把序列按下标建成平衡树（中序 = 数组），一个区间的操作就能变成「**子树操作**」。关键是**两个哨兵**：`add(0)` 放一个 0 在头上、`add(0)` 再放一个在尾上（值任意，只用它的位置）。有了哨兵，`[l, r]` 永远对应 `(l-1, r+1)` 这一段中序。

**关键一步**：三步把区间隔离成一棵子树，然后在根上打翻转标记：

```cpp
static void reverse(int l, int r) {          // 序列里的 l..r
    int i = find(l - 1);      // 左哨兵位置
    int j = find(r + 1);
    splay(i, 0); splay(j, i);
    rev[left[right[head]]] ^= 1;             // 隔离出来的正是这棵子树
}
```

`splay(j, i)` 之后，`left[right[head]]` 就是 `(i, j)` 之间全部节点，正好是 `[l, r]`。

**边界与易错**：
- **`find(rank)` 下降前必须 `down(i)`**。翻转不改变 `size`，所以漏掉 `down` 不会崩、也不会算错大小，只是**走进还没交换过的左右子树**——这类 bug 只有小样例对拍才能发现。
- `down(i)` 只做三件事：给两个孩子翻转标记取反、交换自己的左右儿子、清掉自己的标记；**不要**在这里动 `size`。
- `add` 只写「挂到最右边」是刻意的：插入顺序就是 1..n 递增，所以右链插入 + `splay(cnt,0)` 天然合法，省掉了通用插入的分支。
- 输出循环要从 `2` 到 `ai-1`，把首尾两个哨兵跳过（`ai` 是最后输出位置的下标）。

**自测**：输入

```
5 3
1 3
2 4
1 5
```

手推：`12345` → 翻[1,3] `32145` → 翻[2,4] `34125` → 翻[1,5] `52143`。预期 `5 2 1 4 3`。**本次已运行，输出 `5 2 1 4 3`，两版一致。**

**复杂度**：建树 O(n)（右链 + 提根），每次翻转 O(log n)，总计 O((n+m) log n)，空间 O(n)。

---

## 四、Code04：书架——按下标搬运（P2596）

**关键观察**：这题要在「按值/按编号」和「按位置」两种视角之间来回跳。`pos[s]` 存**数字 s 对应的节点编号**（只在 `add` 时写一次，之后永不失效，因为搬动只改指针不改节点编号），于是查询排名变成「拿节点编号 → `splay` 到根 → `size[left[i]]`」。

**关键一步**：`move(a, b)` 就是「先摘下第 a 个，再插到第 b 个位置前」，两次 splay 各做完一件事：

```cpp
// 摘：l=第 a-1 名，r=第 a+1 名，中间那棵就是第 a 个
int l = find(a - 1), r = find(a + 1);
splay(l, 0); splay(r, l); int i = left[r]; left[r] = 0; up(r); up(l);
// 插：l=第 b-1 名，r=第 b 名，中间空位挂上去
l = find(b - 1); r = find(b);
splay(l, 0); splay(r, l); left[r] = i; father[i] = r; up(r); up(l);
```

**边界与易错**：
- `move` 的第二个参数 `b` 是**绝对位置**，不是偏移。`Insert s t` 传的是 `rank + t`，`t` 可以为负（表示往前挪）。
- 因为插了头尾两个哨兵（`add(0)`、`add(n+1)`）并把 `n` 改成 `n+2`，合法位置是 `2 .. n+1`，所以 `move` 里的守卫是 `a < 2 || a > total-1 || b < 2 || b > total-1`。
- 这个守卫不是装饰：`n = 1` 时 `Insert s 1` 会让 `b == total`，`find(b)` 返回 0，接着 `splay(0, ...)` 在 `father[0]` 上**死循环**。守卫里如果 `a` 合法仍然 `splay(find(a),0)`，是为了保持均摊复杂度的摊还记账。
- `Ask` 输出 `rank - 2`、`Query s` 查第 `s+1` 小，都是减掉前面那个哨兵。

**自测**：输入

```
3 5
1 2 3
Ask 2
Top 3
Query 1
Ask 1
Query 3
```

手推：`[1,2,3]` → 2 前面有 1 个数 → 把 3 提到最前 `[3,1,2]` → 第 1 个是 3 → 1 前面有 1 个数 → 第 3 个是 2。预期 `1 3 1 2`。**本次已运行，输出 `1 3 1 2`，两版一致。**

**复杂度**：每次操作两次 splay，均摊 O(log n)，总计 O((n+m) log n)。

---

## 五、Code05：维护数列——全套懒更新（P2042）

**关键观察**：这是 Splay 当区间结构的「满配」形态——一个节点同时维护 **5 个聚合量**和 **2 个懒标记**：

| 量 | 含义 | 合并（`up`） |
| --- | --- | --- |
| `size` | 子树大小 | `size[l]+size[r]+1` |
| `sum` | 子树和 | `sum[l]+sum[r]+num[i]` |
| `pre` | 最大前缀和（可为空） | `max(pre[l], sum[l]+num[i]+pre[r])` |
| `suf` | 最大后缀和（可为空） | `max(suf[r], suf[l]+num[i]+sum[r])` |
| `all` | 最大子段和（不可空） | `max({all[l], all[r], suf[l]+num[i]+pre[r]})` |

`pre/suf` 允许空所以和 0 取 max，`all` 不允许空所以 `all[0] = -INF`。**最大子段和 = 左儿子 / 右儿子 / 跨根** 三选一，这就是全部。

**关键一步**：赋值标记能**覆盖**一切，所以它必须能一次性重算全部量；翻转只交换 `pre/suf`：

```cpp
static void setValue(int i, int val) {
    update[i] = true; change[i] = val; num[i] = val;
    sum[i] = size[i] * val;
    all[i] = max(sum[i], val);              // 不能写成 max(sum[i], 0)
    pre[i] = suf[i] = max(sum[i], 0);
}
static void setReverse(int i) { swap(pre[i], suf[i]); rev[i] ^= 1; }   // all、sum 不变
static void down(int i) {                    // 先推赋值，再推翻转
    if (update[i]) { setValue(left[i], change[i]); setValue(right[i], change[i]); update[i] = false; }
    if (rev[i]) { setReverse(left[i]); setReverse(right[i]); swap(left[i], right[i]); rev[i] = false; }
}
```

**边界与易错**：
- `setValue` 里 `all[i] = max(sum[i], val)` 是**必须的**：全负时最大子段和就是最大的那个单点，不能是 `0`。
- 回收站：`MAXN = 500005`，`space[]` 从 `MAXN-1` 往下降。原 Java 的 `recycle` 用递归前序，5×10⁵ 会爆栈，C++ 版改成显式栈迭代。删掉的节点必须全部回收，否则多次 `DELETE`/`INSERT` 会把池子用光。
- `insert(rank, n)` 里 `rank == 0` 要特判成 `head = build(1, n)`，否则 `find(0)` 拿到 0。
- `remove/reset/reverse/querySum` 共用同一个壳：`l = find(rank-1); r = find(rank+n); splay(l,0); splay(r,l);` 中间那棵就是 `[rank, rank+n-1]`。
- 本集 C++ 版把「整体重置」命名成 `initAll()`，与建单点的 `init(int val)` 区分开。
- `MAX-SUM` 直接打印 `all[head]`；哨兵 `-INF` 参与不了 `all` 的 max（`-INF` 够小），但 `pre/suf` 会被 `max(...,0)` 抹平。
- `posi+1` 的偏移：所有操作给的 `posi` 都是相对真实序列，树里多了头哨兵，所以调用前统一 `+1`。

**自测**：洛谷 P2042 官方样例（9 个数、8 次操作）：

```
9 8
2 -6 3 5 1 -5 -3 6 3
GET-SUM 5 4
MAX-SUM
INSERT 8 3 -5 7 2
DELETE 12 1
MAKE-SAME 3 3 2
REVERSE 3 6
GET-SUM 5 4
MAX-SUM
```

**本次已运行，输出 `-1 / 10 / 1 / 10`，两版一致**，与官方答案相同。这组样例同时压到赋值（`MAKE-SAME` 后全段变 2）、翻转、以及全负数段的最大子段和。

**复杂度**：单次 O(log n)，`INSERT` 的 `build` 是 O(tot)，`MAX-SUM` 是 O(1)；空间与「当前序列长度 + 池子」有关，题目要求用总空间与该数量有关，因此必须回收。

---

## 六、FollowUp：强制在线的平衡树（P6136）

**关键观察**：和 Code01 是同一棵 Splay，差别只在输入被加密：**只有会产生答案的四种操作**（排名、第 k 小、前驱、后继）把参数按 `^ lastAns` 解密，插入和删除的参数仍然以加密形式给出——也就是说加解密规则是「每个参数都有自己的含义」，不能一刀切。

**关键一步**：

```cpp
int lastAns = 0, ans = 0;
// 3/4/5/6：x ^= lastAns; 算出答案 → lastAns = 答案; ans ^= lastAns;
// 1/2  ：x ^= lastAns;（只解密，不更新 lastAns）
// 最后打印 ans
```

**边界与易错**：
- 题目要求输出**所有答案的异或和**（不是每个答案），所以 `ans` 要一路异或下来。
- `x ^ lastAns` 必须在**用之前**做，且 `lastAns` 用的是「上一个查询的答案」，不是「当前这次」。
- `MAXN` 取 2000001（沿用原作者写法），实际 n、m ≤ 10⁵，多开的代价只是静态内存。
- 因为离线做法完全失效（答案依赖前一个答案），这题是「Splay 必须在线的能力」的直接考点。

**自测**：`n=1, m=2`，数组 `{5}`，两次 `3 5`：第一次 `rank(5)=1` → `lastAns=1, ans=1`；第二次输入解密成 `5^1=4` → `rank(4)=1` → `lastAns=1, ans=1^1=0`。预期 `0`。**本次已运行，输出 `0`，两版一致。**

**复杂度**：O((n+m) log n)。

---

## 七、ShowDetail：提根到底把长链缩短了多少

**关键观察**：这是课上那个实验，回答「**为什么每次操作都要 splay**」。造两条 1000 个节点的病态树——**一字型**（纯左链 / 纯右链）和**之字型**（一路锯齿），把最底下的节点提根，量提根前后的高度。

**关键一步**：`build1(l, r)` 造一字型（顺便手写 `size[cnt] = r - i + 1`，因为链的子树大小可以直接算）；`build2(l, r, fa)` 造之字型（以 `l` 为根、`r` 为它的右儿子，递归 `[l+1, r-1]` 挂到右儿子的左儿子上，递归回来 `up` 两次）。

**边界与易错**：
- 这只是实验程序，`height` 用递归没问题（深度 1000）。但真实数据 10⁵ 的链上，**递归建树/递归 `splay` 会爆栈**，所以模版里 `splay` 写的是循环。
- 实验结论要读对：提根之后高度从 1000 降到约 500，只是**掉到 O(log n) 量级的一半左右**，不是变成完全平衡树。所以「Splay 单次最坏仍然 O(n)」这个事实成立，靠的是**均摊**。

**自测**：无输入。**本次已运行**，实际输出：一字型链长 1000 → 提根后高度 **502**；之字型链长 1000 → 提根后高度 **501**。

**复杂度**：实验本身 O(n log n)；单次提根最坏 O(n)，n 次操作均摊 O(n log n)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 静态数组 | 每个 `struct` 一套 `inline static int key[MAXN]`，7 个版本能在同一个 `tests.cpp` 里一起 include |
| 字段重命名 | 原 Java 的 `boolean[] reverse` → `rev[]`、`int[] stack` → `sta[]`（避开 `std::reverse` / `std::stack`）；`insert`/`delete` 是 C++ 关键字，方法名改成 `insert`/`remove`（`insert` 作成员函数名合法） |
| 重载 | `Code05` 里「重置」改名 `initAll()`，和建单点的 `init(int val)` 并存 |
| 0 号位 | 原 Java 无条件 `father[head] = 0`，C++ 版统一加 `if (head != 0)`，不写脏 0 号位 |
| 递归改迭代 | `recycle`（回收 5×10⁵ 节点）、`inorder`、`index` 全部改显式栈或循环，Windows 1MB 栈顶不住 |
| 数组大小 | 全部沿用原值（100001 / 300001 / 100005 / 80005 / 500005 / 2000001），1-based |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译（先设临时目录）：

```powershell
$env:TMP="$PWD\tmpdir\tmp"; ../toolchain/w64devkit/bin/g++.exe -std=c++17 -O2 -Wall <file> -o tmpdir\b153\<name>.exe
```
  - 本集 13 个实现文件全部 **0 error、0 warning**（`Code01_Splay1/2`、`Code02_FrustratedCashier1/2`、`Code03_LiteraryTree1/2`、`Code04_Bookcase1/2`、`Code05_MaintainSequence1/2`、`FollowUp1/2`、`ShowDetail`）。
  - `tests.cpp` 需要 `"-Wl,--stack,268435456"` 才能跑（里面 include 了递归版 `inorder`/`height`），编译 0 error、0 warning。
- `tests.cpp` 本次实跑（3.2 s）原样输出：
  ```
  class153 Splay 树全家桶：开始对拍
  [1] Code01_Splay1/2 六种操作 vs multiset（200 轮随机 + 样例 + 1e5 全等边界） ok
  [2] Code02_FrustratedCashier1/2 出纳员 vs 暴力（120 轮随机 + 全员离职边界） ok
  [3] Code03_LiteraryTree1/2 区间翻转 vs std::reverse（150 轮 + 样例 + 2e3 + 1e5 边界） ok
  [4] Code04_Bookcase1/2 书架五种操作 vs 暴力排列（150 轮随机 + 样例手算） ok
  [5] Code05_MaintainSequence1/2 维护数列 vs 暴力（120 轮 + 官方样例 + 5e4 规模） ok
  [6] FollowUp1/2 强制在线六操作 vs multiset（60 轮 + 1e5 全等边界） ok
  [7] ShowDetail 一字型 / 之字型长链提根高度实验 ok
  all pass
  ```
- main 实跑（每个都跑 1 版和 2 版，两次输出逐字节相同）：
  - `Code01`：`2 5 3 5`
  - `Code02`：`30`、`-1`、`1`
  - `Code03`：`5 2 1 4 3`
  - `Code04`：`1`、`3`、`1`、`2`
  - `Code05`（P2042 官方样例）：`-1`、`10`、`1`、`10`
  - `FollowUp1`：`0`
  - `ShowDetail`：一字型 1000 → `502`；之字型 1000 → `501`（提根前均为 1000）
- 待核实：
  - 洛谷 P3369/P1486/P3391/P2596/P2042/P6136 的链接按旧稿与本集 cpp 文件头注释交叉核对过，未打开网页逐字核对题面。
  - `Code05` 的 `MAXN = 500005` 是按「任一时刻序列最多 5×10⁵ 个数」定的，若题面实际是 `5*10^5` 恰好取满，回收站下界仍够（`space` 池与序列长度同阶）。
- 没有改 `cpp/` 下任何文件。

</details>
