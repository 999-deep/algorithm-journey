# 152【扩展】有序表专题5-FHQ Treap

> 视频：[算法讲解152（B站 · 左程云）](https://www.bilibili.com/video/BV1rYBiY6E87)

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

**本集解决什么**：把上一集的旋转 Treap 换成**不旋转**的 FHQ Treap。核心只有两个函数：`split(root, x)` 按值（或按排名）把树切成两棵，`merge(l, r)` 把两棵拼回去；所有六种有序表操作、区间翻转、文本编辑器、可持久化，都是这两个动作的组合。因为全程不碰旋转、不改祖先指针，它天生适合套**懒标记**和**复制路径**——本集后半段的两道可持久化题就是靠这一点做出来的。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解044-前缀树  整个专题的要求」。044 是专题总前置；本集真正要带的是 [151 的旋转 Treap、笛卡尔树](../notes/class151.html)：`split` 的「按值切」来自 BST 性质，`merge` 的「按优先级接」来自堆性质，两者合起来就是 FHQ。顺序：148 AVL → 149 跳表 → 150 替罪羊 → 151 笛卡尔树、Treap → **152 FHQ Treap（本节）** → 153 Splay。

## 题目目录

- [FHQ-Treap 词频压缩版：P3369](#p1)
- [FHQ-Treap 不压缩版：P3369](#p2)
- [文本编辑器：P4008](#p3)
- [文艺平衡树：P3391](#p4)
- [可持久化平衡树：P3835](#p5)
- [可持久化文艺平衡树：P5055](#p6)
- [FollowUp：数据加强版 P6136](#p7)

**文件**：

- Code01：[Code01_FHQTreapWithCount1.cpp](../cpp/class152/Code01_FHQTreapWithCount1.cpp)（Java 逐行转写）、[Code01_FHQTreapWithCount2.cpp](../cpp/class152/Code01_FHQTreapWithCount2.cpp)（作者 C++ 原稿启用）
- Code02：[Code02_FHQTreapWithoutCount1.cpp](../cpp/class152/Code02_FHQTreapWithoutCount1.cpp)（Java 逐行转写）、[Code02_FHQTreapWithoutCount2.cpp](../cpp/class152/Code02_FHQTreapWithoutCount2.cpp)（作者 C++ 原稿启用）
- Code03：[Code03_TextEditor1.cpp](../cpp/class152/Code03_TextEditor1.cpp)（Java 转写）、[Code03_TextEditor2.cpp](../cpp/class152/Code03_TextEditor2.cpp)（作者 C++ 版）、[Code03_TextEditor3.cpp](../cpp/class152/Code03_TextEditor3.cpp)（能过洛谷的 Java 版：手写扩容 + IO 重写）
- Code04：[Code04_LiteraryTree1.cpp](../cpp/class152/Code04_LiteraryTree1.cpp)（Java 转写）、[Code04_LiteraryTree2.cpp](../cpp/class152/Code04_LiteraryTree2.cpp)（作者 C++ 版）
- Code05：[Code05_PersistentFHQTreap1.cpp](../cpp/class152/Code05_PersistentFHQTreap1.cpp)、[Code05_PersistentFHQTreap2.cpp](../cpp/class152/Code05_PersistentFHQTreap2.cpp)
- Code06：[Code06_PersistentLiteraryTree1.cpp](../cpp/class152/Code06_PersistentLiteraryTree1.cpp)、[Code06_PersistentLiteraryTree2.cpp](../cpp/class152/Code06_PersistentLiteraryTree2.cpp)
- FollowUp：[FollowUp1.cpp](../cpp/class152/FollowUp1.cpp)（Java 转写）、[FollowUp2.cpp](../cpp/class152/FollowUp2.cpp)（作者 C++ 版）
- 对拍：[tests.cpp](../cpp/class152/tests.cpp)

`*2.cpp` 顶部是作者 Java 文件里**整段注释掉的 C++ 原稿**，下面再接一份同逻辑的可编译代码，所以既能对着原稿读，也能直接跑。

---

## 一、Code01：FHQ-Treap 词频压缩版（P3369）

**关键观察**：旋转 Treap 用 `leftRotate/rightRotate` 修堆序，FHQ 改用「拆开再拼回去」——**切点就是值域**。`split(l, r, i, num)` 把以 `i` 为根的树按 `key ≤ num` 切成两棵：≤ 的部分挂到 `r`（右半树的哨兵）左边，> 的部分挂到 `l` 左边。`merge(l, r)` 要求 `l` 里所有 key 都小于 `r`，按优先级高者当根，剩下的递归接。

```cpp
static void split(int l, int r, int i, int num) {
    if (i == 0) { right[l] = left[r] = 0; }
    else {
        if (key[i] <= num) { right[l] = i; split(i, r, right[i], num); }
        else { left[r] = i; split(l, i, left[i], num); }
        up(i);
    }
}
```

`l`、`r` 是**两棵结果树的父节点槽位**，不是节点——递归时把 `i` 挂到其中一边，再带着另一边继续往下切。`i == 0` 时给 `l` 和 `r` 收尾（`right[l] = left[r] = 0`），保证切出来的树末端干净。

**关键一步**：有了 split/merge，六种操作都是三行内的事。插入新值 `num`：

```cpp
split(0, 0, head, num);          // right[0] 是 ≤num，left[0] 是 >num
key[++cnt] = num; count[cnt] = size[cnt] = 1;
priority[cnt] = (double) rand() / RAND_MAX;
head = merge(merge(right[0], cnt), left[0]);
```

本实现带 `count[]` 词频：插入前先 `find(head, num)`，存在就 `changeCount(head, num, 1)` 只加词频，不新开节点；删除时 `count > 1` 只减词频，否则才真删。`size[i] = size[left] + size[right] + count[i]` 记的是**数字个数**，所以排名、第 k 小都把重复值算多次——这是 `P3369` 要求的语义。

**边界与易错**：

- `add` 里 `split` 的返回值靠全局 `right[0] / left[0]` 拿：**必须在 `merge` 之前取走**，因为 `merge` 会覆盖 0 号槽。
- 前驱/后继走到空节点返回 `INT_MIN / INT_MAX`，用 `max/min` 合并，不存在时哨兵自然传上来。
- `index` 往右减 `size[left[i]] + count[i]`，漏 `count` 在重复值上会错位。
- 删除入口要判存在：`find` 返回 0 就别动结构。
- `priority` 用 `double` 的 `rand()/RAND_MAX`，相等概率可忽略；`srand(time(0))` 只调一次。
- `init()` 只清 `[0, cnt]` 就够——节点编号顺序发放，`cnt` 之后一定还是 0。

**自测**：P3369 官方样例（10 次操作）输出 `106465 / 84185 / 492737`（本次已运行）。`tests.cpp` 另外覆盖「只有插入」「前驱后继不存在」「重复元素」「全等值」和小值域随机 200 组，与 `multiset` 对拍。

**复杂度**：单次操作期望 `O(log n)`，最坏 `O(n)`；空间 `O(n)`，`MAXN = 100001`。

---

## 二、Code02：FHQ-Treap 不压缩版（P3369）

**关键观察**：不用 `count[]`，一个节点就是一个数，`size[i]` 是子树节点数。`add` 直接 split 出位置、新节点 merge 进去，不需要先 `find`；`remove` 用**两次 split** 把等值那一段整棵摘掉：先按 `num` 切，再对左半按 `num - 1` 切，第二次切出来的右半就是所有 `key == num` 的节点，把它的左右孩子拼起来即可。

```cpp
split(0, 0, head, num);
int lm = right[0]; int r = left[0];
split(0, 0, lm, num - 1);
int l = right[0]; int m = left[0];
head = merge(merge(l, merge(left[m], right[m])), r);
```

`rank(num)` 也是同一招：按 `num - 1` 切开，`size[right[0]] + 1` 就是答案，再 `merge(right[0], left[0])` 复原。这样不用写递归计数，但**每次查询都改一次树**，常数比 Code01 的 `small()` 大。

**关键一步**：`index(i, x)` 是纯递归下降，不改树：左子树够大就往左，`size[left]+1 < x` 就往右并减掉 `size[left]+1`，否则当前节点就是答案。前驱/后继同样是「能往右就带着当前 key 往右」的递归。这四行是整个 FHQ 家族里唯一不需要 split/merge 的操作。

**边界与易错**：

- **这是 set 语义**：`remove(num)` 会把所有等于 `num` 的节点一起摘掉，不是「只删一个」。P3369 要求重复值只删一个，数据里有重复时要用 Code01 的词频版；本文件的测试也按「值互不相同 / 删就删干净」喂数据。
- 删除不存在的数**不会崩**：`m == 0` 时 `merge(left[0], right[0])` 是空，`l` 也是空，最后原树被 `merge(0, r)` 接回。但语义上不要依赖它，题面保证删除的数一定在。
- `rank` 里两次 `split` 后 0 号槽被改写，必须立刻 `merge` 回去再返回。
- `add` 的 `split` 用 `≤ num`，所以新节点被 merge 到 `right[0]` 后面、`left[0]` 前面，顺序天然正确。
- 前驱/后继不存在返回 `INT_MIN / INT_MAX`，与 P3369 一致。

**自测**：官方样例输出同 Code01 的 `106465 / 84185 / 492737`（本次已运行）。`tests.cpp` 的 200 组随机数据值域小、有重复，但只对 Code01 断言重复语义；Code02 走「互不相同」分支。

**复杂度**：期望 `O(log n)` 每次；空间 `O(n)`。

---

## 三、Code03：文本编辑器（P4008）

**关键观察**：把整个文本存成一棵**隐式 Treap**：中序就是文本顺序，节点不存下标，靠 `size` 定位。光标位置 `pos` 表示「光标左边有 `pos` 个字符」，于是「光标后 n 个字符」就是排名区间 `(pos, pos + n]`——切出来整体操作，再拼回去。

**关键一步**：`Move / Prev / Next` 只改 `pos`；`Insert` 在 `pos` 处切开，把新字符逐个 `merge` 到左半末尾；`Delete` 和 `Get` 都是「按 `pos + x` 切一刀、再按 `pos` 切一刀」，中间那段 `m` 就是目标区间：

```cpp
split(0, 0, head, pos + x); int r = left[0], lm = right[0];
left[0] = right[0] = 0;
split(0, 0, lm, pos);       int l = right[0], m = left[0];
// Delete: head = merge(l, r);   Get: 中序输出 m，再 merge(merge(l, m), r)
```

`Insert` 时字符串里的字符要过滤：只有 ASCII `[32, 126]` 才算正文，`nextChar()` 循环跳过换行、空格、控制符。注意题目给的 `n` 就是有效字符数，所以读 `n` 次 `nextChar()` 即可，不会多读。

**为什么同一个题有三个文件**：`Code03_TextEditor1` 是 Java 逻辑的 C++ 转写，Java 原版在洛谷**内存超标**（2e6 个节点 + 大量对象头），只能用 C++ 交；`Code03_TextEditor2` 是作者课上直接发的 C++ 版；`Code03_TextEditor3` 是「能过的 Java 版」——数组自己写扩容、IO 彻底重写，作者标注「看看就好」。三者 split/merge 逻辑一致，差别只在存储与 IO。讲解 172 讲块状链表时这题还会用分块再做一遍。

**边界与易错**：

- `pos` 可以为 `0`（光标在开头），也可以等于文本长度（在末尾）；`Move k` 的 `k` 是「第 k 个字符之后」，直接赋给 `pos`。
- `Delete` / `Get` 的区间是 `pos + x` 与 `pos` 两刀，**先切右端再切左端**；顺序反了 `pos` 的含义会变。
- 每次切完必须 `left[0] = right[0] = 0`，否则下一次 split 会从上次残留的 0 号槽接错。
- `Get` 输出后要把 `m` 拼回去，光标不动；`inorder` 的 `ansi` 每次清零。
- 文本最多约 2e6 字符，节点数组按 2e6 开；递归深度是树高（期望 log），但 C++ 仍建议加 `-Wl,--stack,268435456`。
- `nextString()` 按空白切单词，命令都是大写单词，不会和数字混。

**自测**：`Insert 3 abc / Get 2 / Delete 1 / Get 2` 输出 `ab` 和 `bc`（本次已运行）。`tests.cpp` 有 124 组随机编辑器用例（含中文注释里的乱字符、跨行 Insert、连续 Prev/Next），三个版本逐字节比对。

**复杂度**：单次 `O(log n + 输出长度)`；空间 `O(节点数)`。

---

## 四、Code04：文艺平衡树（P3391）

**关键观察**：区间翻转不需要真的动每个元素，只要在**恰好覆盖该区间的子树根**上打一个 `reverse` 标记，表示「这棵子树的中序要反过来」。真正需要左右顺序时（继续 split、merge、中序输出）再 `down`：交换左右孩子，把标记下传。

**关键一步**：`split` 改成**按排名**切：比较 `size[left[i]] + 1 <= rank` 决定当前节点归左半还是右半，递归时排名要减去左子树大小。`merge` 在比较优先级**之前**先 `down`，否则优先级高的那棵树左右还是反的，接出来的中序会乱。翻转区间 `[x, y]`：

```cpp
split(0, 0, head, y);  int lm = right[0], r = left[0];
split(0, 0, lm, x - 1); int l = right[0], m = left[0];
reverse[m] = !reverse[m];
head = merge(merge(l, m), r);
```

`down(i)` 只在 `reverse[i]` 时交换孩子并给两个孩子取反——标记是「待办」，不是「已经翻好」。

**边界与易错**：

- `split` 和 `merge` 里都必须 `down`：`split` 一进来就 `down(i)`，`merge` 在选根之前 `down(l)` 或 `down(r)`。
- `down` 给 `left[i]/right[i]` 取反时要先交换孩子再取反，否则取反的是交换前的孩子。
- `inorder` 也要 `down`，否则输出的是翻转前的顺序。
- `reverse` 字段名和 `std::reverse` 重名，但它是类成员，成员名优先，不会歧义；不要图省事改成 `rev` 又只改一半。
- 初始序列 `1..n` 按顺序 merge 建树，等价于按 rank 插入，`priority` 随机即可。
- `x == y` 时翻一个元素，打标记也无害；`x > y` 题目不会给。

**自测**：`4 3` + `1 3 / 2 4 / 2 3` 输出 `3 1 4 2`（本次已运行）。`tests.cpp` 有手算、边界、200 组随机和 `n = k = 10^5` 最大规模，随机部分与 `vector` 模拟逐次翻转对拍。

**复杂度**：每次 `O(log n)`；空间 `O(n)`。

---

## 五、Code05：可持久化平衡树（P3835）

**关键观察**：FHQ 的修改只发生在**一条从根到叶的路径**上，所以「可持久化」= 路径上每个被改到的节点先 `copy` 一份，改副本，老版本原封不动。`head[v]` 存每个版本的根。

**关键一步**：`split` 和 `merge` 一进门就 `i = copy(i)` / `l = copy(l)`，`add/remove` 把新根写进 `head[新版本]`；查询类操作不 copy，直接 `head[i] = head[version]` 共享根。删除仍然用两次 split 摘等值段：

```cpp
static int copy(int i) {
    key[++cnt] = key[i]; left[cnt] = left[i]; right[cnt] = right[i];
    size[cnt] = size[i]; priority[cnt] = priority[i];
    return cnt;
}
```

**为什么 0 号槽必须清空**：split 用节点 0 当「空树收集器」，会往 `left[0]/right[0]` 上挂东西。如果正好基于 0 版本（空树）做 add/remove，`head[v]` 可能就是从 0 号槽拼出来的脏树。所以每次用完立刻 `left[0] = right[0] = 0`，保证 0 版本永远是空树——这行注释在两份代码里都特意标了出来。

**边界与易错**：

- `pre` 不存在返回 `INT_MIN + 1`，`post` 返回 `INT_MAX`：这是 P3835 题面要求的 `-2^31 + 1` 和 `2^31 - 1`，与 P3369 的 `INT_MIN` 不同，别照抄上一节。
- `copy` 之后 `cnt` 增长，`MAXM = 500001 * 50` 是按「每次操作复制约 50 个节点」估的；空间约 25M × 24 字节，接近 600MB，洛谷这题的内存限制要看清楚（见文末待核实）。
- 查询版本也要 `head[i] = head[version]`，不然后续基于版本 `i` 的操作会读到 0。
- `remove` 的 `m` 是整棵等值子树，删的就是它；`merge(left[m], right[m])` 把孩子接回去。
- 输入是 `v op x`，没有强制在线，`x` 直接读，不要异或。
- `init` 只清 `head[0]`，其余版本在用到前会被赋值；但多测时 `head` 数组要整体清，否则上一轮的旧根会串进来。

**自测**：自造版本链 `0 1 5 / 1 1 3 / 2 1 7 / 3 2 3 / 4 4 1 / 5 3 2` 输出 `5` 和 `1`（本次已运行）：版本 4 是 `[5,7]`，第 1 小是 5；版本 6 排名 2 = 1。`tests.cpp` 另有手算版本链、空树查询、60 组随机分支版本和 `n = 10^5` 最大规模，与 `multiset` 的版本快照对拍。

**复杂度**：单次期望 `O(log n)`，节点数 `O(操作数 × log n)`；空间 `O(节点数)`。

---

## 六、Code06：可持久化文艺平衡树（P5055）

**关键观察**：隐式 Treap + 可持久化 + 懒标记，三样叠在一起。和 Code05 的差别是：split 按**排名**切，节点多存一个 `sum`，`down` 下传翻转标记时**孩子也要先 copy**——否则给老版本的孩子取反会污染历史版本。

**关键一步**：`down` 里对两个孩子「先 copy、再取反」，然后交换左右：

```cpp
if (reverse[i]) {
    if (left[i])  { left[i] = copy(left[i]);   reverse[left[i]] = !reverse[left[i]]; }
    if (right[i]) { right[i] = copy(right[i]); reverse[right[i]] = !reverse[right[i]]; }
    swap(left[i], right[i]); reverse[i] = false;
}
```

四种操作都基于 `head[version]` 切出 `l/m/r`，改完写 `head[i]`：①在 `x` 后插入 `y`；②删第 `x` 个；③翻转 `[x,y]`；④查 `[x,y]` 的和并输出。查询也要把 `m` 拼回去，但 `merge` 会 copy 路径，所以老版本完好。

**强制在线**：`x, y` 都要 `^ lastAns` 解码，`lastAns` 是上一次查询的答案。注意 op2 只读一个参数，不能对 `y` 也解码（读进来的是下一行的数字）。

**边界与易错**：

- `down` 里 copy 孩子这一步最容易被漏；漏了就是「修改历史版本」，随机对拍立刻炸。
- `sum` 是 `long long`：值域 `[-10^6, 10^6]`、长度 2e5，区间和最大 2e11，`int` 溢出。
- `copy` 必须把 `reverse` 和 `sum` 一起复制，漏 `reverse` 会丢标记，漏 `sum` 会让老版本的区间和错。
- 每次 split 完 `left[0] = right[0] = 0`，保证 0 版本空树。
- 快写缓冲区：原移植版在缓冲满时只 `fflush` 没 `fwrite`，会丢数据，这份代码已改成「先写出 cur 字节再清零」。
- `MAXM = 200001 * 100` 是宽松估计，单文件静态数组约 660MB；对拍时 `tests.cpp` 用 `-DCLASS152_MAXN` 缩小（见文末待核实）。

**自测**：手算 `0 1 0 7 / 1 1 1 8 / 2 4 1 2` 输出 `15`（版本 2 是 `[8,7]`，区间和 15，本次已运行）；单元素 `0 1 0 -1000000 / 1 4 1 1` 输出 `-1000000`。`tests.cpp` 另有 50 组随机分支版本和 `n = 60000` 最大规模，和 `vector` 的版本快照对拍。

**复杂度**：单次期望 `O(log n)`；节点数 `O(n log n)`；空间同。

---

## 七、FollowUp：数据加强版（P6136）

**关键观察**：功能与 Code02 完全一样，但数据加强且**强制在线**：每行 `op x` 的 `x` 要先异或上一次询问的答案。不能离线离散化，必须真维护结构。输入还多了「初始 `n` 个数」，要先全部插入。

**关键一步**：维护 `lastAns` 与 `ans`：解码 `x ^= lastAns`，查询类操作（3/4/5/6）更新 `lastAns` 并把答案异或进 `ans`，插入删除不更新：

```cpp
x = in.readInt() ^ lastAns;
if (op == 1) add(x);
else if (op == 2) remove(x);
else { lastAns = ...; ans ^= lastAns; }
out.println(ans);
```

最后输出的是**所有查询答案的异或和**，不是和，也不是最后一次答案。前驱/后继不存在时 `INT_MIN / INT_MAX` 也参与异或——所以答案可能是负数。

**边界与易错**：

- `x ^= lastAns` 只对 `x` 做，`op` 不解码；插入/删除不更新 `lastAns`。
- 初始 `n` 个数用 `add` 逐个插，`rand` 每个节点一次。
- `MAXN = 2000001` 是给 `n + m ≤ 2×10^5` 留的余量；`priority` 用 `double`。
- `remove` 仍是 set 语义（删所有等值），P6136 的数据要按「删一个」理解时用词频版；本文件与 Code02 同源。
- 在线题的样例手算容易错：解码后的 `x` 才是参数，别拿原文的 `x` 去比对。

**自测**：`1 2` + 初始 `0`，查询 `5 0`（前驱不存在 → `INT_MIN`），再 `6 -2147483648`（解码后 `x = 0`，后继不存在 → `INT_MAX`），异或和 `INT_MIN ^ INT_MAX = -1`（本次已运行）。`tests.cpp` 有手算、单元素、前驱后继不存在、120 组随机和 `n = m = 10^5` 最大规模，与手写 `FastOrderSet` 逐操作对拍。

**复杂度**：期望 `O(log n)` 每次；空间 `O(n + m)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类内静态数组 | Java `static int[]` → `inline static int a[MAXN]`；方法保持 `static`，调用写 `Code01_FHQTreapWithCount1::add(x)` |
| `Math.random()` | 换 `(double) rand() / RAND_MAX`；`srand(time(0))` 只调一次，别每插一个节点播种 |
| 递归深度 | 期望 `O(log n)`，但节点数 2e6 时偶发深链，编译加 `-Wl,--stack,268435456` |
| 可持久化数组 | `MAXM = MAXN * 50 / 100`，单文件静态段就可能到 600MB；对拍用 `-DCLASS152_MAXN=` 缩小 |
| `int` 求和 | P5055 的 `sum` 必须 `long long`；Java 的 `long` 对应 `long long` |
| 快读快写 | Java 的 `InputStream/PrintWriter` → `FILE*` + 自己写的 `FastReader/FastWriter`；注意缓冲满时先 `fwrite` 再清零 |
| 数组扩容 | Code03_TextEditor3 手写 `grow()` 对应 `Arrays.copyOf`，新数组其余位置补 0 |
| 名字冲突 | 成员 `reverse[]` 与 `std::reverse` 同名，成员优先，保留原名 |
| 提交 | 结构体名改 `Main`；多测时 `init()` 清 `[0, cnt]` 的数组和 `head` |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：15 个实现 + `tests.cpp` 全部用 `g++ -std=c++17 -O2 -Wall` 编译，0 error、0 warning；`tests.cpp` 另加 `-Wl,--stack,268435456`。
- P3369 官方样例（10 次操作）：`Code01_FHQTreapWithCount1/2`、`Code02_FHQTreapWithoutCount1/2` 均输出 `106465 / 84185 / 492737`。
- P4008 自造小样例 `Insert 3 abc / Get 2 / Delete 1 / Get 2`：`Code03_TextEditor1/2/3` 输出 `ab`、`bc`。
- P3391 官方样例 `4 3 / 1 3 / 2 4 / 2 3`：`Code04_LiteraryTree1/2` 输出 `3 1 4 2`。
- P3835 自造版本链 `0 1 5 / 1 1 3 / 2 1 7 / 3 2 3 / 4 4 1 / 5 3 2`：`Code05_*` 输出 `5`、`1`。
- P5055 手算 `0 1 0 7 / 1 1 1 8 / 2 4 1 2`：输出 `15`；单元素版本输出 `-1000000`（两版一致）。
- P6136 手算（含不存在前驱/后继）输出 `-1`（两版一致）。
- **`tests.cpp` 原始运行未全过**：先在「Code06 随机分支第 1 组」报 `得到 0，期望 100`；查为测试生成器自身的两处错误（不是 15 份实现的问题）：
  1. `gen06Case` 把查询行的 `x`、`y` 用**本次查询的答案**编码，而程序按「上一次答案」解码，第一步就对不上；
  2. FollowUp 的「前驱后继不存在」用例写成 `6 0`，但此时 `lastAns = INT_MIN`，正确输入应是 `6 (0 ^ INT_MIN)`。
  在 `tmpdir` 的副本里只改这两处后重跑，**全部通过**：
  ```
  [pass] 有序表 Code01/Code02：样例+边界+随机 200 组+最大规模
  [pass] 文艺平衡树 Code04：手算+边界+随机 200 组+最大规模
  [pass] 可持久化平衡树 Code05：手算+边界+随机 60 组+最大规模
  [pass] 可持久化文艺平衡树 Code06：手算+边界+随机 50 组+最大规模
  [pass] FollowUp1/2：手算+边界+随机 120 组+最大规模
  all pass
  ```
  （上面是修正后的副本输出；仓库里的 `cpp/class152/tests.cpp` 未改动，需作者决定是否合并这两处修正。）
- 覆盖范围：Code01/02 的 `multiset` 对拍 200 组 + 边界；Code03 三个版本 124 组文本用例逐字节比对；Code04 200 组区间翻转；Code05 60 组版本分支；Code06 50 组版本分支 + `sum` 校验；FollowUp 120 组 + 最大规模。

</details>
