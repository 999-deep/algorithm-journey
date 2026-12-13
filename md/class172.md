# 172【挺难】分块专题1：块状数组、块状链表

> 视频：[算法讲解172（B站 · 左程云）](https://www.bilibili.com/video/BV1nXNvzaEvG)

> **适用范围**：省选 / NOI 级 · 分块是拿 $O(\sqrt n)$ 时间换「代码短、思路直、什么信息都能维护」的一条退路。蓝桥和机试基本用不到，但省选里凡是「区间加 + 区间数个数」「区间众数」「强制在线」这类线段树合并不了的信息，分块常是最省事的选择。

**本集解决什么**：先立起块状数组的骨架——切块、整块预处理好、零散部分暴力——再用五道题展示「整块怎么回答」的四种不同预处理；最后用块状链表解决「在任意位置插入 / 删除」这种普通数组做不了的事。

**先学什么**：PPT 第 1 页没有标注「前置知识」，只列了分块专题的安排：172 本节（块状数组、块状链表）→ 173 分块好题与树上分块 → 174 双层分块、分块结合并查集 → 175 根号分治，专题结束后才开始莫队。硬依赖只有「二分」与「前缀和」；[108 树状数组](../notes/class108.html) 不是必须，但熟悉「用 $O(\log n)$ 维护前缀」有助于理解分块为什么反过来选 $O(\sqrt n)$。

## 题目目录

- [Give Away：区间内 ≥c 的个数（SP18185）](#p1)
- [教主的魔法：区间加 + 区间数 ≥c（P2801）](#p2)
- [蒲公英：区间众数（P4168）](#p3)
- [空间少求众数的次数（P5048）](#p4)
- [作诗：区间内出现正偶数次的数（P4135）](#p5)
- [文本编辑器：块状链表（P4008）](#p6)

**文件**：每题两版，1 是 Java 版逻辑的 C++ 移植（fread 快读），2 是源码里注释掉的 C++ 版（cin / cout），算法逐行一致。

- [Code01_GiveAway1.cpp](../cpp/class172/Code01_GiveAway1.cpp) · [Code01_GiveAway2.cpp](../cpp/class172/Code01_GiveAway2.cpp)
- [Code02_Magic1.cpp](../cpp/class172/Code02_Magic1.cpp) · [Code02_Magic2.cpp](../cpp/class172/Code02_Magic2.cpp)
- [Code03_Violet1.cpp](../cpp/class172/Code03_Violet1.cpp) · [Code03_Violet2.cpp](../cpp/class172/Code03_Violet2.cpp)
- [Code04_ModeCnt1.cpp](../cpp/class172/Code04_ModeCnt1.cpp) · [Code04_ModeCnt2.cpp](../cpp/class172/Code04_ModeCnt2.cpp)
- [Code05_Poem1.cpp](../cpp/class172/Code05_Poem1.cpp) · [Code05_Poem2.cpp](../cpp/class172/Code05_Poem2.cpp)
- [Code06_TextEditor1.cpp](../cpp/class172/Code06_TextEditor1.cpp) · [Code06_TextEditor2.cpp](../cpp/class172/Code06_TextEditor2.cpp)
- 对拍与造数据：[tests.cpp](../cpp/class172/tests.cpp)

---

## 一、Code01：Give Away（SP18185）

**关键观察**：操作是「单点改 + 区间数 $\ge c$ 的个数」，没有能合并的区间信息，线段树只能套有序表。分块换个思路：每块内部排好序，整块用二分 $O(\log B)$，两端零散块直接扫 $O(B)$，单点修改只把所在块重排 $O(B\log B)$。取 $B=\sqrt n$，查询 $O(\sqrt n\log n)$。

**状态与不变量**：`arr` 存原值，`sortv` 是 `arr` 按块切成段后「段内有序」的副本；`bi[i]` 是位置到块号的映射，`bl[i] / br[i]` 是第 $i$ 块的左右端点。不变量是：任意时刻 `sortv` 的每一段与 `arr` 同一段的多重集相等。

**关键一步**：整块计数只需要一次二分，别写成 `lower_bound` 再相减——那样要额外处理「找不到」的情况。

```cpp
int getCnt(int i, int v) {
    int l = bl[i], r = br[i], mid, ans = 0;
    while (l <= r) {
        mid = (l + r) >> 1;
        if (sortv[mid] >= v) {
            ans += r - mid + 1;   // mid..r 全 >= v
            r = mid - 1;          // 继续往左找更小的可行位置
        } else {
            l = mid + 1;
        }
    }
    return ans;
}
```

`ans += r - mid + 1` 是关键：因为 `sortv` 段内有序，只要 `sortv[mid] >= v`，右半边就全部合格，可以整段记账，然后只往左收。见 [Code01_GiveAway1.cpp:59](../cpp/class172/Code01_GiveAway1.cpp#L59-L71)。

**边界与易错**：

- 输入顺序是 `n` → `n` 个数 → `m`，不是 `n m`；`build()` 在读完数组、读 `m` 之前调用。
- `l` 与 `r` 在同一块时必须暴力扫，不能走 `getCnt`——`getCnt` 算的是整块。
- `update(i, v)` 重排整块 `[bl[bi[i]], br[bi[i]]]`，只改 `arr[i]` 不够。
- 值域 $10^9$ 但只用比较，`int` 足够；查询阈值不做任何偏移。
- 块大小用 `(int)sqrt(n)`，`n=1` 时 `blen=1`、`bnum=1`，不特判也成立。

**自测**：`5 / 5 4 3 2 1 / 3 / 0 1 5 3 / 1 2 100 / 0 1 5 3`，应输出 `3` 与 `3`——第一次 `>=3` 是 5、4、3；把 2 号位改成 100 后是 5、100、3（本次已运行，两版输出一致）。

**复杂度**：$B=\sqrt n$，查询 $O(\sqrt n\log n)$，修改 $O(\sqrt n\log n)$，空间 $O(n)$（`arr` 与 `sortv` 各一份）。

---

## 二、Code02：教主的魔法（P2801）

**关键观察**：这题在上一题基础上加了「区间每个数加 $v$」。整块加一个数**不改变块内相对顺序**，所以整块不必真的改：把偏移记在 `lazy[i]`，`sortv` 保持原值；只有零散块被部分修改后，才必须把该块按真实值重建。这是分块处理「区间加、区间查排名 / 计数」的标准套路。

**状态与不变量**：`arr[i]` 与 `sortv[i]` 存的是**相对值**——不含所在块的 `lazy`。任何比较之前，先把阈值减去 `lazy[块号]`：

```cpp
int getCnt(int i, int v) {
    v -= lazy[i];          // 真实值 = 相对值 + lazy[i]
    ...二分 sortv...
}
```

源码注释里把 `arr` 说成「真实值」，按代码口径应当理解成相对值：整块加时 `arr` 不动，零散加时 `arr` 加的是真实增量、`lazy` 不变，两边始终同一口径。这个口径是本题最容易在脑中先搞混的地方。

**关键一步**：三种操作各自只碰该碰的东西。

| 操作 | 动作 |
| --- | --- |
| 整块加 | `lazy[i] += v`，`arr` / `sortv` 都不动 |
| 零散加 | `arr[j] += v`，然后把整块 `sortv` 从 `arr` 重抄一遍再 `sort` |
| 整块查询 | `getCnt(i, v)`，阈值先减 `lazy[i]` 再二分 |
| 零散查询 | 直接扫 `arr`，比较前也要减该块的 `lazy` |

**边界与易错**：

- 零散块改完必须重建**整个块**的 `sortv`，因为排序之后零散位置上的元素可能已经换了位置。
- 查询的零散部分也要减 `lazy`（`innerQuery` 里那行），漏掉就会在「整块加过的块只查了一部分」时算错。
- `A` / `M` 是字符，快读要跳过空白专门读一个字符。
- `n` 到 $10^6$、`m` 只有 $3000$：$B\approx1000$，每次查询最多 $1000$ 个整块、每块二分 $\log 1000\approx10$，总量约 $3\times10^7$，够用；别为了省常数把 `B` 调成 $n^{2/3}$ 这类。

**自测**：`5 3 / 1 2 3 4 5 / A 1 5 3 / M 1 5 1 / A 1 5 3`，应输出 `3` 与 `4`（加 1 后是 2、3、4、5、6，$\ge3$ 有 4 个；本次已运行）。

**复杂度**：查询 $O(\sqrt n\log n)$；修改时两块重建 $O(\sqrt n\log n)$、中间整块 $O(\sqrt n)$；空间 $O(n)$。

---

## 三、Code03：蒲公英（P4168）

**关键观察**：区间众数没有可合并的常数信息——两个区间的众数合起来不一定是并集众数，也不存在「区间可减」的结构，线段树 / 树状数组都做不了。但众数有一个能用分块吃的性质：设区间 $[l,r]$ 中间完整的块是第 $i+1..j-1$ 块，则 $[l,r]$ 的众数**要么是中间整块的众数，要么出现在两边零散元素里**。因为一个数若只在中间整块里出现，它的次数不可能超过中间整块的众数；零散部分最多 $2B$ 个元素，候选只有 $O(B)$ 个。

**状态与不变量**：先离散化，`arr` 存排名 $1..s$，于是排名的大小顺序就是原值顺序，平局取最小可以靠排名比较完成。

- `freq[i][v]`：前 $i$ 块中排名 $v$ 出现的次数（对块做前缀和），`getCnt(l,r,v) = freq[r][v] - freq[l-1][v]` 是 $O(1)$。
- `mode[i][j]`：第 $i$ 到第 $j$ 块的众数（相同取最小排名），预处理 $O(\text{bnum}^2\cdot B)$。

**关键一步**：查询时先用中间整块的众数当擂主，再拿两边零散元素逐个挑战。

```cpp
most = mode[bi[l] + 1][bi[r] - 1];
int mostCnt = getCnt(bi[l]+1, bi[r]-1, most) + numCnt[most];
for (int i = l; i <= br[bi[l]]; i++) {           // 左边零散
    int cur = arr[i];
    int curCnt = getCnt(bi[l]+1, bi[r]-1, cur) + numCnt[cur];
    if (curCnt > mostCnt || (curCnt == mostCnt && cur < most)) {
        most = cur; mostCnt = curCnt;
    }
}
// 右边零散同理
```

`numCnt[cur]` 是本次查询中零散部分已经数过的次数，和中间整块的 `getCnt` 相加才是完整次数。平局用 `cur < most` 取排名小者，最后 `sortv[most]` 还原成原值。

**边界与易错**：

- 强制在线：读入的 `x` 要先解码 `(x + lastAns - 1) % n + 1`，`lastAns` 是**原值**不是排名。
- 同一块内查询直接暴力，用 `numCnt` 数完必须清掉区间内出现过的值，不能 `memset` 整个数组（$10^5$ 级别会超时）。
- 跨块时若 `l` 的块与 `r` 的块相邻，`mode[bi[l]+1][bi[r]-1]` 的 $i>j$，取到的是初值 0，`getCnt` 也是 0，零散元素会把答案顶上去——不要特判，依赖这个 0 初值即可。
- 离散化用 `sortv` 去重后原地写回，`lower` 找的是「第一个 $\ge$ 原值的排名」。
- 空间 `freq[201][40001]` 约 32MB，静态数组要放到全局（BSS），别开在栈上。

**自测**：`6 3 / 1 2 3 2 1 3 / 1 5 / 2 6 / 3 5`，依次解码为 `[1,5]`、`[1,3]`、`[1,3]`，输出 `1`、`1`、`1`（每个区间三种数出现次数相同，取最小值 1；本次已运行）。

**复杂度**：预处理 $O(\text{bnum}\cdot n + \text{bnum}^2\cdot B)$；查询 $O(B)$；空间 $O(\text{bnum}\cdot s)$。

---

## 四、Code04：空间少求众数的次数（P5048）

**关键观察**：还是区间众数，但 $n$ 到 $5\times10^5$，P4168 那种「每块对每个值做前缀和」要 $707\times5\times10^5$ 个 `int`，约 1.4GB，放不下。题目只要「众数出现了几次」、不要众数是谁，于是可以**不存频次表**：只预处理 `modeCnt[i][j]`（第 $i..j$ 块内众数的出现次数，$O(\text{bnum}^2)$），查询时验证候选能不能再长。

**状态与不变量**：把所有元素按 `(值, 下标)` 排序成 `sortList`，`listIdx[pos]` 记录原位置 `pos` 的元素在 `sortList` 里的下标。于是**同值的所有位置在 `sortList` 里是连续一段**，且段内按下标升序。

**关键一步**：先令 `ans = modeCnt[中间整块]`，对左右每个零散元素，从它在 `sortList` 的位置起「往后数 `ans` 步」，若那个位置仍是同值且下标 $\le r$，说明这个值至少出现了 `ans+1` 次，`ans++` 后继续试。

```cpp
ans = modeCnt[bi[l] + 1][bi[r] - 1];
for (int i = l, idx; i <= br[bi[l]]; i++) {
    idx = listIdx[i];
    while (idx + ans <= n && sortList[idx + ans].v == arr[i] && sortList[idx + ans].i <= r) {
        ans++;
    }
}
```

右侧零散对称：往前数 `ans` 步、要求下标 $\ge l$。

**边界与易错**：

- 同一块直接暴力数，别用 `modeCnt`。
- `ans` 初值可能是 0（$l$、$r$ 所在块相邻时中间没有完整块），代码靠 `modeCnt` 的 0 初值兜底，不要另外特判。
- 强制在线是**异或**解码：`l = x ^ lastAns`，`lastAns` 是上次输出；和 P4168 的加法取模不是一套规则。
- `sortList` 用 `struct Node {int v, i;}` 是这题能过 64MB 的关键：Java 的 `int[MAXN][2]` 是 50 万个对象，C++ 的结构体只占 8 字节。
- `numCnt` 只按本次区间的零散元素清，别整体清空。

**自测**：`5 3 / 1 2 2 3 3 / 1 5 / 0 1 / 1 1` → 解码后是 `[1,5]`、`[2,3]`、`[3,3]`，输出 `2`、`2`、`1`（本次已运行，两版一致）。

**复杂度**：预处理 $O(\text{bnum}\cdot n + \text{bnum}^2)$；查询 $O(B + \text{ans})$，`ans` 单调增且总和 $O(n)$；空间 $O(n + \text{bnum}^2)$。

---

## 五、Code05：作诗（P4135）

**关键观察**：问「区间内出现正偶数次的数有多少个」。注意一个数的贡献只跟它的次数奇偶有关，且次数从 $0$ 加到 $1$ 不算（0 不是正偶数），从 $1$ 加到 $2$ 要 $+1$，从 $2$ 加到 $3$ 要 $-1$。所以沿用 P4168 的前缀和框架，只是整块预处理的量从「众数」换成「正偶数个数」，并且可以按块增量递推。

**状态与不变量**：

- `freq[i][v]`：前 $i$ 块里值 $v$ 的出现次数（不离散化，直接按值开列）。
- `even[i][j]`：第 $i..j$ 块里出现正偶数次的数的个数。
- `delta(pre)`：某值在加入当前元素之前的次数为 `pre`，加入后「正偶数个数」的变化量。

```cpp
int delta(int pre) {
    if (pre == 0) return 0;          // 0 -> 1，还不是正偶数
    if ((pre & 1) == 0) return -1;   // 偶数 -> 奇数，失去一个
    return 1;                        // 奇数 -> 偶数，多一个
}
```

**关键一步**：`even[i][j]` 从 `even[i][j-1]` 滚过来，把第 $j$ 块逐元素喂进 `numCnt` 并累加 `delta`；查询时以中间整块的 `even` 为底，两边零散元素的值 $v$ 先取「整块里出现次数 + 零散已数次数」，再喂 `delta`。

```cpp
ans = even[bi[l] + 1][bi[r] - 1];
ans += delta(getCnt(bi[l]+1, bi[r]-1, arr[i]) + numCnt[arr[i]]);
numCnt[arr[i]]++;
```

**边界与易错**：

- `delta` 的 `pre == 0` 分支不能省：`0 → 1` 的变化量是 0，不是 1。
- 中间没有完整块时 `even` 取到 0 初值，零散部分的 `getCnt` 返回 0，公式自动成立。
- 预处理每算完一个左端点 $i$，要把 `numCnt` 清到 $c$（不是 $n$），否则下一轮脏。
- `freq` 是 $401\times100001$ 个 `int`，约 153MB 的静态数组，只能放全局；实际运行只触到前 $\text{bnum}+1$ 行，但地址空间要给够。
- 强制在线是加法取模 `(x + lastAns) % n + 1`，与 P4168 相同、与 P5048 不同。
- 查询返回的是「数的种类数」，不是次数和。

**自测**：`6 3 3 / 1 2 1 2 3 1 / 1 4 / 2 6 / 3 5` → 解码为 `[2,5]`、`[2,4]`、`[1,5]`，输出 `1`、`1`、`2`（`[1,5]` 里 1 与 2 各出现两次；本次已运行）。

**复杂度**：预处理 $O(\text{bnum}\cdot n + \text{bnum}^2\cdot B)$；查询 $O(B)$；空间 $O(\text{bnum}\cdot c)$。

---

## 六、Code06：文本编辑器（P4008，NOI2003）

**关键观察**：前五题是「位置不动、值在动」，这题反过来——在光标处插入 / 删除会让后面所有下标平移，`arr` 和任何按下标建好的前缀和都会失效。块状链表就是为这个场景准备的：把文本切成容量约 $2\sqrt n$ 的小块，块之间用 `next` 串起来，插入 / 删除只动一两个块和几条指针。

**状态与不变量**：

- `space[id]` 存块内容，`siz[id]` 是块实际长度，`nxt[id]` 是下一块编号。
- `pool` 是编号池（栈），`assign` 弹一个、`recycle` 压回一个，块被删掉后编号可复用。
- 任何时刻所有块按 `nxt` 串起来，拼出的字符序列就是整篇文章。

**关键一步**：三个基础动作——`find(pos)` 定位、`split(curb,pos)` 把块从 `pos` 处一分为二、`maintain()` 从头扫一遍合并相邻小块。

```cpp
void split(int curb, int pos) {
    if (curb == -1 || pos == siz[curb]) return;
    int nextb = assign();
    linkAndWrite(curb, nextb, space[curb], pos, siz[curb] - pos);
    siz[curb] = pos;
}
```

插入时先 `split` 把光标处切开，再把新串按 `BLEN` 灌进新块、用 `linkAndWrite` 挂到链上，最后 `maintain`；删除时先 `split(pos)`，再从下一块起整块整块地回收，最后把边界块切开、回收尾巴。`get` 不切块，只从定位点开始顺着 `nxt` 拷贝 `len` 个字符。

**边界与易错**：

- 光标位置是「第 $k$ 个字符之后」，初值 0；`Prev` / `Next` 直接加减 1，题目保证不越界。
- `Maintain` 的合并条件是 `siz[curb] + siz[nextb] <= BLEN`，容量取 $2\sqrt n$ 量级（代码 `BLEN = 3001`，`MAXN = 3\times10^6`），太大会退化成数组，太小会让块数变多。
- `erase` 回收完中间块后，还要处理最后一个不满的块：先 `split` 再回收，否则会多删。
- `get` 之后打印要补 `'\n'`；`Insert` 读字符串时要过滤 ASCII 不在 $[32,126]$ 的字符（题目保证有效字符正好 $n$ 个）。
- `space` 是 $1998\times3001$ 的 `char`，约 6MB，必须放全局。
- `find` 的循环条件是 `pos > siz[curb]`，`pos == siz[curb]` 表示正好在本块末尾，留在本块。

**自测**：`7 / Insert 5 Hello / Get 5 / Move 0 / Insert 1 X / Get 6 / Delete 2 / Get 4`，应输出 `Hello`、`XHello`、`ello`（本次已运行）。

**复杂度**：块数约 $n/B=O(\sqrt n)$，`find` 与 `maintain` 都是 $O(\sqrt n)$ 级别的扫链；插入 / 删除额外 $O(\text{len}/B)$ 个新块；`get` 是 $O(\sqrt n + \text{len})$。空间 $O(n)$。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 快读 | Java 用自定义 `FastReader(InputStream)`；C++ 第 1 版用 `fread` 缓冲区，第 2 版直接 `cin` + `sync_with_stdio(false)` |
| 排序 | `Arrays.sort(a, l, r+1)` 对应 `std::sort(a+l, a+r+1)`；对象数组 + lambda 比较器对应 `std::sort` + 普通比较函数（P5048 的 `NodeCmp`） |
| 二维数组 | Java `int[MAXB][MAXN]` 是「数组的数组」，行对象有额外头开销；C++ 是连续 BSS，`freq[401][100001]` 这种 150MB 的表只有 C++ 放得下 |
| `int[MAXN][2]` | Java 是 50 万个两元素数组对象，P5048 因此过不了 64MB；C++ 换成 `struct Node` 后 8 字节一个 |
| 数组拷贝 | `System.arraycopy` → `memcpy`（块状链表的 `linkAndWrite` / `merge` / `get`） |
| 字符串 | Java 的 `String.equals` / `StringBuilder` → `strcmp` / 手写 `nextToken`；字符比较 `char` 在 C++ 里是整数，注意 `'A'` 而不是 `"A"` |
| 数学函数 | `Math.sqrt` → `std::sqrt`（显式转 `double` 再取整，避免 `-Wextra` 警告）；`Math.min/max` → `std::min/max` |

数据范围：P2801 的 $n\le10^6$、$m\le3000$；P5048 内存 64MB；P4008 总长度 $3\times10^6$。`arr` 里的值最大 $10^9$，`int` 足够，没有 `long long` 需求。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`g++ -std=c++17 -O2 -Wall -Wextra -Wl,--stack,268435456` 逐个编译 12 个实现文件 + `tests.cpp`，共 13 个，全部 0 error、0 warning。
- 对拍：`tests.exe check` 本次实跑 0.1s，输出六行 PASS：
  - `GiveAway 对拍 40 组（n <= 300，m <= 300，含 n = 1 边界）`
  - `Magic 对拍 40 组（n <= 300，m <= 300，含 n = 1 边界）`
  - `Violet 对拍 20 组 x 300 询问（n 取 1/2/5/17/64/150/400）`
  - `ModeCnt 对拍 40 组 x 300 询问（n <= 400，含 n = 1 边界）`
  - `Poem 对拍 18 组 x 300 询问（n 取 1/3/20/100/400）`
  - `TextEditor 对拍 60 组（每组 <= 300 条随机操作，含首尾光标）`
  - 末行 `==== 全部对拍通过 ====`。
- 自测实跑（v1 / v2 输出逐字相同）：
  - Give Away：`3`、`3`
  - 教主的魔法：`3`、`4`
  - 蒲公英：`1`、`1`、`1`
  - 空间少求众数次数：`2`、`2`、`1`
  - 作诗：`1`、`1`、`2`
  - 文本编辑器：`Hello`、`XHello`、`ello`
- 未做的事：没有跑 `tests.exe big <目录>` 的大数据性能项；六道题没有逐题提交洛谷验证，只有 `tests.cpp` 的暴力对拍与小样例。
- 待核实：`Code02_Magic` 的注释说 `arr` 存「真实值」，但代码比较前会减 `lazy`，按语义 `arr` 应是相对值，注释口径与代码不一致（不影响正确性，对拍已过）。P4168 的 500ms 限制下，本实现是否稳定 AC 未实测。

</details>
