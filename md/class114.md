# 114【扩展】线段树专题5-开点线段树、区间最值和历史最值

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树状数组、线段树、倍增 ST 表，A 组国赛用得上，机试基本不考

> 对应视频：左程云《算法通关》第 114 集《【扩展】线段树专题5-开点线段树、区间最值和历史最值》
> 原始 Java 源码：`src/class114/`（9 个文件）
> 课件：`算法讲解114【扩展】线段树专题5-开点线段树、区间最值和历史最值.pptx`（8 页）
> 前置：110（线段树原理和代码详解）、111（线段树特别修改操作的势能分析，题目 3、题目 4）
> 本集在专题里的位置：专题1 原理(110) → 专题2 离散化/二分/特别修改(111) → 专题3 维护更多信息(112) → 专题4 区间合并(113) → **专题5 开点线段树、区间最值、历史最值(114，本节)** → 专题6 与扫描线结合(115)

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 题目1 动态开点线段树 | [洛谷 P2781](https://www.luogu.com.cn/problem/P2781) | [Code01_DynamicSegmentTree.cpp](../cpp/class114/Code01_DynamicSegmentTree.cpp) | 读 `n m`，之后 m 行 `1 l r v`（区间加）或 `2 l r`（区间和），操作 2 输出一行 |
| 题目2 统计区间中的整数数目 | [LeetCode 2276](https://leetcode.cn/problems/count-integers-in-intervals/) | [Code02_CountIntervals.cpp](../cpp/class114/Code02_CountIntervals.cpp) | 无输入输出，main 里是示例调用；**提交时把类名改成 `Solution`** |
| 题目3 线段树的区间最值操作（对数器版） | 无题号（视频里的自测程序） | [Code03_SegmentTreeSetminQueryMaxSum1.cpp](../cpp/class114/Code03_SegmentTreeSetminQueryMaxSum1.cpp) | 无输入，main 是自带对数器，打印「测试开始/测试结束」 |
| 题目3 Gorgeous Sequence | [HDU 5306](https://acm.hdu.edu.cn/showproblem.php?pid=5306) | [Code03_SegmentTreeSetminQueryMaxSum2.cpp](../cpp/class114/Code03_SegmentTreeSetminQueryMaxSum2.cpp) | 读 T，每组 `n m`、n 个数、m 行 `0 x y t` / `1 x y` / `2 x y` |
| 题目4 范围增加 + 区间最值操作（对数器版） | 无题号（视频里的自测程序） | [Code04_SegmentTreeAddSetminQueryMaxSum.cpp](../cpp/class114/Code04_SegmentTreeAddSetminQueryMaxSum.cpp) | 无输入，main 是自带对数器 |
| 题目5 区间最值和历史最值 | [洛谷 P6242](https://www.luogu.com.cn/problem/P6242) | [Code05_MaximumMinimumHistory1.cpp](../cpp/class114/Code05_MaximumMinimumHistory1.cpp) | 读 `n m`、n 个数、m 行 `1 l r v`/`2 l r v`/`3 l r`/`4 l r`/`5 l r` |
| 题目5 同上（作者手写 C++ 版） | [洛谷 P6242](https://www.luogu.com.cn/problem/P6242) | [Code05_MaximumMinimumHistory2.cpp](../cpp/class114/Code05_MaximumMinimumHistory2.cpp) | 同上 |
| 题目6 最假女选手 | [LOJ #6565](https://loj.ac/p/6565) / [洛谷 P10639](https://www.luogu.com.cn/problem/P10639) | [Code06_FakestPlayer1.cpp](../cpp/class114/Code06_FakestPlayer1.cpp) | 读 `n m`、n 个数、m 行 `1 l r v`(加)/`2 l r v`(chmax)/`3 l r v`(chmin)/`4 l r`(和)/`5 l r`(max)/`6 l r`(min) |
| 题目6 同上（作者手写 C++ 版） | [LOJ #6565](https://loj.ac/p/6565) / [洛谷 P10639](https://www.luogu.com.cn/problem/P10639) | [Code06_FakestPlayer2.cpp](../cpp/class114/Code06_FakestPlayer2.cpp) | 同上 |

对拍与边界测试单独放在 [tests.cpp](../cpp/class114/tests.cpp)，用 `#define NO_MAIN` 把 9 个文件的 `main` 屏蔽掉后逐个 include。

## 编译

```bash
export PATH="/c/Users/16581/Desktop/deeoseek/toolchain/w64devkit/bin:$PATH"
cd /c/Users/16581/Desktop/deeoseek/cxx-notes/cpp/class114

g++ -std=c++17 -O2 -Wall Code01_DynamicSegmentTree.cpp -o Code01_DynamicSegmentTree.exe
g++ -std=c++17 -O2 -Wall Code05_MaximumMinimumHistory1.cpp -o Code05_MaximumMinimumHistory1.exe

g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests.exe   # 打印 all pass
```

---

## 0. 本集的两条主线（课件第 2~3 页、第 6 页）

**主线一：开点线段树（动态开点）。** 普通线段树在 `build` 时就把 `4n` 个结点全分配出来，`n` 上界 1e9 时直接炸。开点线段树的思路是：**一开始不为任何范围分配空间，只在真的需要开辟左侧、右侧空间时才临时申请**。父范围的编号 `i` 在需要时用 `cnt++` 给两个孩子申请编号，记在 `left_[i]` 和 `right_[i]` 里 —— 除此之外和普通线段树再无区别。没申请过编号的孩子等价于「这一整段全 0」，所以在 `query` 和 `down` 里看到孩子编号为 0 就有两种处理：查询直接跳过（结果是 0），修改则先申请再进去。它适用的场景是「**需要支持的范围很大，但实际操作数量并不大**」，课件原话是「俗称莽一把」，空间约等于 `操作数量 × 树高 × 2`，适量调大即可。课件也强调了它的劣势：常数不好、相比离散化/平衡树/堆还是浪费空间，大多数时候可以被别的结构替代；唯一不可替代的用法是「线段树的合并与分裂」，那属于【挺难】的内容。

**主线二：吉如一线段树。** `chmin(l, r, x)` 这种「只把一部分数压小」的修改，普通懒标记压不下 —— 因为它对区间内每个数的影响不一致（大于 `x` 的变 `x`，其余不变），一个 `setMin` 标记无法描述。吉如一（高中时国家集训队论文）的做法是：**同时维护最大值 `maxv`、最大值个数 `cnt`、严格次大值 `sem`**。当任务区间被完全覆盖且 `sem < x < maxv` 时，只会把「最大值那 `cnt` 个数」压成 `x`，其余数字不变，一次 `lazy` 就能描述；当 `x >= maxv` 时整段无影响直接返回；否则必须递归。复杂度不是靠单次操作保证的，而是靠**势能分析**：每个结点维护的「不同数值档位」是单调不增的脆弱量，一次暴力递归至少把某个结点的档位砍掉一层，总摊还次数 `O(n log n)`；结合标签回收模型可以证明总复杂度 `O((n + m) log n)`（题目 4 加了 add 之后是加 `(log n)^2` 的势能增量，仍是同一量级）。

| 题 | 维护什么 | 修改是什么 | 查询怎么用 |
| --- | --- | --- | --- |
| 1 | 和 + 懒加 + 左右孩子编号 | 区间加（要开点） | 和 |
| 2 | 和 + 左右孩子编号（**没有懒标记**） | 区间置 1（要开点） | 全局和 = `sum[1]` |
| 3 | 和、`maxv`、`cnt`、`sem` | `chmin` | 区间 max / 区间和 |
| 4 | 同 3，但多两个懒标记 `maxAdd`/`otherAdd` | `chmin` + 区间加 | 区间 max / 区间和 |
| 5 | 同 4，再多 `maxHistory` 和两个「历史最大提升幅度」 | `chmin` + 区间加（B 数组自动取历史 max） | A 的和、A 的 max、B 的 max |
| 6 | 同 4 的 max 侧，再对称维护一整套 min 侧 | `chmin` + `chmax` + 区间加 | 和、max、min |

下面五节按「开点 → 只 chmin → 加 + chmin → 历史最值 → chmax 与 chmin 共存」的顺序展开，因为这正是课件五道题的递进顺序。

---

## 1. 题目 1：动态开点线段树（P2781）

### 1.1 题意

`n` 个位置编号 `1 ~ n`，初始全 0（`1 <= n <= 10^9`，`1 <= m <= 10^3`）。两种操作共 m 次：`1 l r v` 把 `l~r` 每个数加 `v`，`2 l r` 返回 `l~r` 的累加和。课件对这道题的评价是「看过代码就学会了开点线段树，相当简单，核心就是除非不得不去申请空间的时候才会申请」。

### 1.2 状态定义

```cpp
static const int LIMIT = 80001;        // 空间：m × 树高 × 2 ≈ 1000 × 30 × 2 = 60000
inline static int cnt = 0;             // 已用编号，根固定为 1
inline static int left_[LIMIT], right_[LIMIT];   // 左右孩子的编号，0 表示没申请过
inline static long long sum[LIMIT];    // 区间和
inline static long long addv[LIMIT];   // 懒加的标记（原 Java 叫 add，和 add 方法重名）
```

`left_`/`right_` 就是普通线段树里固定的 `2i` / `2i+1` 的替代品：编号不再由下标算出，而是由 `cnt++` 现场分配。「孩子编号为 0」这条隐含信息就是「整段全 0、从没被改过」。

### 1.3 转移

- `up(i)`：`sum[i] = sum[left_[i]] + sum[right_[i]]`。0 号孩子 `sum[0] = 0`，所以不需要特判。
- `lazy(i, v, n)`：`sum[i] += v * n; addv[i] += v;` —— 和普通线段树一样。
- `down(i, ln, rn)`：只有 `addv[i] != 0` 时才干活，而且**下发之前先把两个孩子申请出来**（`if (left_[i] == 0) left_[i] = ++cnt;`），再 `lazy` 到孩子身上、清空 `addv[i]`。这就是「不得不去左右才申请」的落点。
- `add(jobl, jobr, jobv, l, r, i)`：全包 → `lazy(i, jobv, r - l + 1)`；否则先 `down`（分左右长度 `ln = mid - l + 1`、`rn = r - mid`），再对相交的一侧**先申请编号再递归**，最后 `up`。
- `query`：全包返回 `sum[i]`；否则 `down` 之后分左右找，**只有孩子编号非 0 才进去**，0 号孩子那侧的贡献就是 0（源码注释原话：「发现左侧申请过空间才有必要去查询，如果左侧从来没有申请过空间那查询结果就是 0」）。

关键点：`down` 里申请孩子、`add` 里申请孩子，两处都不能省。漏掉任一处的后果是「曾经被整段加的懒标记下发时找不到孩子」，或者「边缘结点没有编号直接进不去了」。

### 1.4 复杂度

一次操作最多沿着树高 30 走，每层最多新申请 2 个孩子，所以单次操作新增结点 `O(log n)`，m 次总共 `O(m log n)` 个结点（课件给的 60000 就是这个数的估算）；时间 `O(m log n)`。这里 `n` 只出现在「树的深度」里，从不参与内存分配，这正是开点线段的本质：**内存与操作数成正比，与值域无关**。

### 1.5 易错点

- `cnt` 必须从 1 开始（根占 1 号），`clear()` 只清 `1 ~ cnt`，多组数据必须 reset（见 Code01 的 `clear()`）。
- 数组名叫 `add` 会和方法 `add` 同名 —— Java 允许字段与方法同名，C++ 不行，所以改成了 `addv`。
- `LIMIT` 是按 `m ≤ 1000` 估的；如果自己加大 `m`，这个常量要同步放大，否则越界（这题 p2781 的官方数据下 80001 够用）。

---

## 2. 题目 2：统计区间中的整数数目（LeetCode 2276）

### 2.1 题意

`CountIntervals` 支持三种方法：构造、`add(l, r)` 把 `[l, r]` 的数字都置成 1、`count()` 返回整个 `1 ~ 10^9` 里有多少个 1。`add` 和 `count` 一共调用 `10^5` 次。课件点出它的特殊性：**无需建立懒更新机制**。

### 2.2 状态定义

```cpp
static const int LIMIT = 700001;      // 课件注释：空间大小定成这个值是实验的结果
inline static int left_[LIMIT], right_[LIMIT];
inline static int sum[LIMIT];         // 这一段里 1 的个数（和普通线段树一样，用来求 sum[1]）
inline static int cnt = 1;
```

只有 `sum` + 两个孩子的编号，没有 `lazy` 也没有 `build`（初始全 0，等价于所有孩子编号为 0 的全 0 树）。

### 2.3 转移

`setOne(jobl, jobr, l, r, i)`：

```cpp
if (sum[i] == r - l + 1) return;          // 已经是全 1，这棵子树以后再也不会变
if (jobl <= l && r <= jobr) sum[i] = r - l + 1;   // 全包：直接改，等于打了标记
else { /* 申请孩子 → 递归 → up(i, left_[i], right_[i]) */ }
```

`up(i)` 就是 `sum[i] = sum[l] + sum[r]`，0 号孩子的 `sum` 是 0。`add` 调 `setOne(l, r, 1, n, 1)`，`count` 直接 `return sum[1]`。

### 2.4 为什么可以不要懒标记（课件结论，源码注释也写了）

两个理由，缺一不可：① 查询**永远查整个范围**，就是 `sum[1]`，不会有小范围查询，所以只要 `up` 能把根更新对就行，不需要把信息下传；② 一旦某个范围全是 1，它以后永远都是 1（只有置 1 的操作，没有置 0 的操作），所以「全是 1」这个状态本身就可以当标记永久保留，不必清掉。换句话说，`sum[i] == r - l + 1` 既是查询信息也是懒标记；`if (sum[i] == r - l + 1) return;` 这个剪枝让「重复整段置 1」这种最坏情况直接变成 O(1)。

### 2.5 复杂度

每次 `add` 走到 O(log 值域) 个结点，新申请 O(log) 个，总空间 O(调用次数 × log 值域)，时间同阶。值域 1e9 下树高 30，`10^5 × 60 = 6×10^6` 量级，所以 `LIMIT = 700001` 是「实验出来的、够用且不至于 TLE 内存超限」的值 —— 课件特意提了一句「本方法的打败比例不高但是非常好想」。

### 2.6 易错点

- Java 原版参数就叫 `left`、`right`，把静态数组 `left[]`/`right[]` 遮住了；C++ 里数组改成 `left_`/`right_`（也避免和 `std::left` 撞名），参数名保持 `left`/`right`。
- 构造函数里要清 `1 ~ cnt` 再 `cnt = 1`，LeetCode 会多次实例化同一个类（多组测试共用静态数组）。
- 提交 LeetCode 时把 `struct CountIntervals` 改名成 `Solution`，`main` 靠 `#ifndef NO_MAIN` 屏蔽。

---

## 3. 题目 3：线段树的区间最值操作（HDU 5306 / 对数器版）

### 3.1 题意

长度 n 的数组，三种操作：`0 l r x` 把 `arr[l..r]` 每个数 `v` 变成 `min(v, x)`；`1 l r` 查区间最大值；`2 l r` 查区间和。要求 `chmin` + 查询都是 `O(log n)` 摊还。课件强调学前建议是先吃透 111 里题目 3、题目 4 的势能分析；核心剪枝策略是「**最大值、最大值个数、严格次大值**的配合」，时间复杂度分析用「**标签回收模型 + 势能分析**」，作者是吉如一，代码旁附了原论文。

### 3.2 状态定义

```cpp
inline static long long sum[MAXN << 2];   // 区间和
inline static int maxv[MAXN << 2];        // 区间最大值（既是查询信息，也是懒更新信息）
inline static int cnt[MAXN << 2];         // 最大值的个数
inline static int sem[MAXN << 2];         // 严格次大值（second max）
```

`sem` 在叶子上的取值是哨兵 `LOWEST`（对数器版 `-100001`，HDU 版 `-1`）。为什么 `maxv` 本身就能当懒标记？因为「把区间里的最大值压到 `v`」这条任务只依赖 `maxv` 和 `cnt` 两个数就能算清它对 `sum` 的影响：只影响那 `cnt` 个数，每个减少 `maxv - v`。

### 3.3 转移

`up(i)` 分三种情况（这是全篇最容易写错的地方）：

```cpp
if (maxv[l] > maxv[r])      { cnt[i] = cnt[l];           sem[i] = max(sem[l], maxv[r]); }
else if (maxv[l] < maxv[r]) { cnt[i] = cnt[r];           sem[i] = max(maxv[l], sem[r]); }
else                        { cnt[i] = cnt[l] + cnt[r];  sem[i] = max(sem[l], sem[r]); }
```

即「最大值较大那侧的最大值个数」就是整体的最大值个数，而整体的严格次大值 = 两侧所有「小于整体最大值」的数里最大的那个 —— 落败侧的最大值也要参与比较，这是 `sem[i] = max(sem[l], maxv[r])` 的含义。两侧最大值相等时，次大值只能从两侧的 `sem` 里取。

`lazy(i, v)`（注释：**一定是没有颠覆掉次大值的懒更新信息下发**，即 `sem[i] < v < maxv[i]`）：

```cpp
if (v < maxv[i]) { sum[i] -= (long long)(maxv[i] - v) * cnt[i]; maxv[i] = v; }
```

`down(i)` 就是 `lazy(左, maxv[i]); lazy(右, maxv[i]);` —— 父亲的最大值信息对两个孩子都成立（父亲的最大值 = 两侧最大值的较大者，所以「压到父亲的 maxv」对两侧都不构成越界）。

`setMin(jobl, jobr, jobv, l, r, i)` 有两处终止：

1. `if (jobv >= maxv[i]) return;` —— 最大值都没超过 `x`，整段无影响；
2. 若区间被任务完全覆盖且 `sem[i] < jobv`，则打 `lazy(i, jobv)` 返回 —— 只有最大值那 `cnt` 个数被压，次大值不受影响。

其余情况必须递归：`down` → 两侧递归 → `up`。递归的代价由势能摊还，不是单次 `O(log n)`。

### 3.4 复杂度：标签回收模型为什么成立

把每个结点想象成维护了一串「标签」（它内部出现的不同数值），初始时一棵子树最多有 `n` 个不同值（实际是 `O(子树大小)` 的量级）。一次「暴力递归」意味着条件 2 不成立，也就是 `jobv <= sem[i]`：新值 `x` 会把最大值那批数压到 `sem` 及以下，等于**至少合并掉了一个标签档位**，势能严格下降。而每次「成功打标记」的操作只会让势能不变或轻微变化；`add` 操作虽然会让数字整体移动，但档位结构不变（这是题目 4 需要额外论证的地方）。于是所有暴力递归的总次数被势能上界 `O(n log n)` 卡死，加上每次 `O(log n)` 的正常代价，总复杂度 `O((n + m) log n)`。

### 3.5 两个版本的区别

- `Code03_SegmentTreeSetminQueryMaxSum1.cpp`：无题号的对数器版，自己生成随机数组 + 暴力数组对拍，`MAXN = 100001`、`LOWEST = -100001`，值域 ±1000。
- `Code03_SegmentTreeSetminQueryMaxSum2.cpp`：HDU 5306 提交版，`MAXN = 1000001`、`LOWEST = -1`，多组数据、最大的坑是**内存**：不能先把原始数组存下来再 `build`（`sum`/`maxv`/`cnt`/`sem` 各 `4×10^6`，再加一个 `arr` 就紧了），所以 `build` 直接从输入流里读叶子结点。

### 3.6 易错点

- `LOWEST` 是哨兵，含义是「这个位置上不存在比 `LOWEST` 更小的值」。HDU 5306 的数据是 `0 <= a_i < 2^31`、`0 <= t < 2^31`（已核对题面），所以 `LOWEST = -1` 合法。**如果值域里有小于 `LOWEST` 的数，或者 `jobv <= LOWEST`，就会在叶子结点出现 `sem[i] < jobv` 不成立、又必须递归的死循环** —— 本集测试时真踩到了这个无限递归（backtrace 是 `setMin → down → setMin` 停在 `l == r`），所以源码注释才专门写了两行「假设初始数组中的值和 jobv 都不会比 LOWEST 小」。对数器版测试只能用 ±100000，就是因为 `LOWEST = -100001`。
- `up` 的三分支漏一种（比如漏掉「相等」分支）会算出错的 `cnt`，表现为「答案偶尔差一点点」。
- 题目 3 的 `maxv` 是 `int`，`sum` 是 `long long`；`(long long)(maxv - v) * cnt` 的强制转换不能省，`n = 10^6`、值域 2^31 时 `int` 乘法必溢出。

---

## 4. 题目 4：范围增加操作 + 区间最值操作

### 4.1 题意

四种操作：`0 l r x` 区间加 `x`、`1 l r x` 区间 `chmin(x)`、`2 l r` 区间 max、`3 l r` 区间和。课件抛出的问题是：「每个数字都增加的范围修改操作发生后，setMin 暴力执行的势能增加多少？」答案是**增加幅度不超过 `(log n)^2`**，因为 add 只会让「不同数值都加上同一个数」，档位结构不变，但 add 之后的 chmin 可能要多压几层 —— 总势能上界变成 `O(n log^2 n)` 量级，仍然远小于操作数。

### 4.2 状态定义（懒标记从 1 个变 2 个）

```cpp
inline static long long sum[MAXN << 2];
inline static long long maxv[MAXN << 2];   // 只是查询信息了，懒更新功能被 maxAdd 替代
inline static int cnt[MAXN << 2];
inline static long long sem[MAXN << 2];
inline static long long maxAdd[MAXN << 2];    // 最大值的增加幅度
inline static long long otherAdd[MAXN << 2];  // 除最大值以外其他数字的增加幅度
```

课件说的「代码层次的小优化：可以只实现一个 `lazy` 函数，设计『最大值增加幅度、其他值增加幅度』两个入参即可」，就是这么做的：

```cpp
static void lazy(int i, int n, long long maxAddv, long long otherAddv) {
    sum[i] += maxAddv * cnt[i] + otherAddv * (n - cnt[i]);
    maxv[i] += maxAddv;
    sem[i] += sem[i] == LOWEST ? 0 : otherAddv;   // 次大值属于「其他值」
    maxAdd[i] += maxAddv;  otherAdd[i] += otherAddv;
}
```

`setMin` 的懒更新只削弱最大值，所以是 `lazy(i, 长度, jobv - maxv[i], 0)`（其他值不动）；`add` 的懒更新对所有值都生效，所以是 `lazy(i, 长度, x, x)`。注意 `sem == LOWEST` 时不能加 `otherAddv`，否则哨兵会被推高，退化成一个「假次大值」。

### 4.3 转移与 `down` 的关键技巧

`down(i, ln, rn)` 要决定「把父亲的 `maxAdd`/`otherAdd` 分别下发给哪个孩子」：**只有当时那个孩子贡献了父亲的最大值，它才拿 `maxAdd`，否则拿 `otherAdd`**。而判断的依据不能是父亲现在的 `maxv[i]`：

```cpp
// 为什么拿全局最大值不写成 : tmp = maxv[i]
// 因为父亲范围的最大值可能已经被懒更新任务修改过了
// 现在希望拿的是懒更新之前的最大值
// 子范围的 max 值没有修改过，所以写成 : tmp = max(maxv[l], maxv[r])
long long tmp = std::max(maxv[l], maxv[r]);
if (maxv[l] == tmp) lazy(l, ln, maxAdd[i], otherAdd[i]);
else                lazy(l, ln, otherAdd[i], otherAdd[i]);
```

这段源码注释值得原样记住：父亲的 `maxv` 已经被 `setMin` 改小过，但子孩子记录的是「父亲收下这条消息之前」的值，所以用两侧较大的那个 `maxv` 反推「谁曾经是最大值」。两个孩子的 `maxv` 相等时，两边都按「最大值」处理，这是安全的（`maxAdd` 会先让它们同步变动，仍然维持相等关系）。

### 4.4 复杂度与易错点

- 时间摊还 `O((n + m) log n)`（含 `(log n)^2` 势能），`MAXN = 500001`、`SEM` 用 `LLONG_MIN` 哨兵（数值是 `long long`）。
- `setMin` 里 `jobv >= maxv[i]` 的剪枝必须在递归前判断，否则空转。
- `arr` 是 `int`，`sum/maxv/sem/maxAdd/otherAdd` 全是 `long long`；测试时值域要算清，本集测试用「加 ±1e9、chmin ±3e9」，`int` 会把 `1e9 + 1e9` 溢出。
- 双版本（对数器版 / 提交版）问题 4 只有一个文件，它的对数器 main 就是 111 里「势能分析入门题」的直接延续。

---

## 5. 题目 5：区间最值和历史最值（洛谷 P6242）

### 5.1 题意

两个长度都为 n 的数组 `A`、`B`，初始完全相同；**任何操作做完都更新 B**：`B[i] = max(B[i], A[i])`。五种操作：`1 l r v` A 区间加、`2 l r v` A 的 `chmin`、`3 l r` A 的区间和、`4 l r` A 的区间 max、`5 l r` B 的区间 max（即「历史最值」）。`n, m <= 5×10^5`。

### 5.2 状态定义（在题目 4 的三个标记上再加三个）

```cpp
inline static long long maxHistory[MAXN << 2];   // B 数组在这个区间上的最大值
inline static long long maxAddTop[MAXN << 2];    // 最大值「达到过的最大提升幅度」
inline static long long otherAddTop[MAXN << 2];  // 其他数字「达到过的最大提升幅度」
```

`maxAdd`/`otherAdd` 是「**当前**待下发的增量」（`lazy` 累加，`down` 清零），而 `maxAddTop`/`otherAddTop` 是「**历史上**这些增量达到过的最大值」（只取 max，从不减少）。两者配合才能回答 B 的查询：B 的最大值 = 历史上的 A 的最大值 = `maxv + maxAddTop`（在这段区间内取最大）。

课件对这两组标记的解释恰好是「B 数组」定义的翻译：B 不关心 A 现在是多少，只关心 A 曾经到过多高，所以历史提升幅度必须是单调的 `max`。

### 5.3 转移

`lazy(i, n, maxAddv, otherAddv, maxUpv, otherUpv)` 一次吃四个参数（最大值增加多少、其他值增加多少、最大值历史最大提升、其他值历史最大提升）：

```cpp
maxHistory[i] = std::max(maxHistory[i], maxv[i] + maxUpv);
maxAddTop[i] = std::max(maxAddTop[i], maxAdd[i] + maxUpv);
otherAddTop[i] = std::max(otherAddTop[i], otherAdd[i] + otherUpv);
sum[i] += maxAddv * cnt[i] + otherAddv * (n - cnt[i]);
maxv[i] += maxAddv;
sem[i] += sem[i] == LOWEST ? 0 : otherAddv;
maxAdd[i] += maxAddv;  otherAdd[i] += otherAddv;
```

顺序很重要：`maxHistory` 和两个 Top 都要用**更新前的 `maxv`/`maxAdd`/`otherAdd`** 来算，所以必须写在 `maxv += maxAddv` 之前。

- `add` 全包时：`lazy(i, 长度, x, x, x, x)`（四个参数都是 x，因为所有数都平等地涨了 x）。
- `setMin` 全包且 `sem[i] < jobv < maxv[i]` 时：`lazy(i, 长度, jobv - maxv[i], 0, jobv - maxv[i], 0)` —— 只有最大值被压，其他值不动，历史提升幅度也只对最大值有意义（压小不会创造新的历史最大，但 `maxv + maxUpv = jobv` 可能比当前 `maxHistory` 小，取 max 自然无害）。
- `down` 与题目 4 完全同构：用 `tmp = max(maxv[l], maxv[r])` 判断哪个孩子拿 `maxAdd*` 那一组，另一个拿 `otherAdd*` 那一组，最后把四个标记全部清零。

### 5.4 复杂度

仍是吉司机线段树的摊还上界：`O((n + m) log n)`，`(log n)^2` 的势能增量来自「add 之后 chmin 需要多压」以及历史标记的常数倍。实测量级：`n = m = 5×10^5` 时 `Code05_MaximumMinimumHistory1` 跑 **1.21 s**，输出约 30 万行。

### 5.5 两个版本

`Code05_MaximumMinimumHistory1.cpp`（1 号）是 Java 直译 + 手写 `FastReader`（`fread` 缓冲 `1 << 16`），`Code05_MaximumMinimumHistory2.cpp`（2 号）是**作者自己写的 C++ 版本**（`using ll`、`cin/cout`、命名 `maxv`）。原 Java 文件里 2 号整体被注释掉了，本集把它启用并套上同名 struct —— 好处是可以两版互相对拍（tests.cpp 里就做了「两版跑同样数据、逐行比输出」）。

### 5.6 易错点

- B 数组的更新时机是「**每次操作之后**」，包括查询操作之后（查询不改 A，所以 B 不变，等价于不更新）；双版本实现里都不需要显式写这一行，靠 `maxHistory` 的 `max` 语义天然成立。
- 四个标记的清零必须一起做：`maxAdd = otherAdd = maxAddTop = otherAddTop = 0;`，漏一个会让下一次 `down` 重复叠加历史。
- `setMin` 的懒调用里 `maxAddv` 可能是负数（`jobv < maxv[i]`），`maxAddTop` 取 max 后不会变负，这是对的：**历史最大值不会因为现在的压低而消失**。

---

## 6. 题目 6：最假女选手（LOJ #6565 / 洛谷 P10639）

### 6.1 题意

六种操作：`1 l r v` 区间加、`2 l r v` 区间 `chmax(v)`、`3 l r v` 区间 `chmin(v)`、`4 l r` 区间和、`5 l r` 区间 max、`6 l r` 区间 min。`n, m <= 5×10^5`，累加和要 `long long`。课件说这道题**课上没讲**，是「吉司机线段树的经典模板题，不涉及历史最值，所以比题目 5 简单」。

### 6.2 状态定义（max 侧和 min 侧各一套）

```cpp
inline static int maxv, cntMax, sem;   // 最大值、最大值个数、严格次大值
inline static int minv, cntMin, sim;   // 最小值、最小值个数、严格次小值
inline static long long sum;
inline static int addTag;              // 整个区间统一加的标记
```

`sem` 的哨兵是 `-INF`、`sim` 的哨兵是 `+INF`（`INF = 1000000001`）。`addTag` 只有一个，因为区间加对所有数一视同仁 —— 这是它比题目 4 省事的地方：不需要区分「最大值加多少、其他加多少」，chmax/chmin 各自单独处理。

### 6.3 转移

`up` 里 max 侧和 min 侧各写一遍三分支（对称的），min 侧的 `sim` 用 `min` 合并：

```cpp
if (minv[l] < minv[r])      { minv[i] = minv[l]; cntMin[i] = cntMin[l];              sim[i] = min(sim[l], minv[r]); }
else if (minv[l] > minv[r]) { minv[i] = minv[r]; cntMin[i] = cntMin[r];              sim[i] = min(minv[l], sim[r]); }
else                        { minv[i] = minv[l]; cntMin[i] = cntMin[l] + cntMin[r];  sim[i] = min(sim[l], sim[r]); }
```

三个懒函数：

- `lazyAdd(i, n, v)`：`sum += 1LL*v*n`；`maxv += v`；`sem += (sem == -INF ? 0 : v)`；`minv += v`；`sim += (sim == INF ? 0 : v)`；`addTag += v`。
- `lazySetMin(i, v)`（把最大值压到 v，要求 `sem < v < maxv`）：

```cpp
sum[i] += 1LL * (v - maxv[i]) * cntMax[i];
if (minv[i] == maxv[i]) minv[i] = v;        // 整个区间只有一种值，最小值跟着变
else if (sim[i] == maxv[i]) sim[i] = v;     // 被压掉的正好是次小值
maxv[i] = v;
```

- `lazySetMax(i, v)`（把最小值抬到 v，要求 `minv < v < sim`）：对称，`sum += 1LL*(v-minv)*cntMin`，若 `maxv == minv` 则 `maxv = v`，否则若 `sem == minv` 则 `sem = v`，最后 `minv = v`。

这两处 `if (minv[i] == maxv[i])` / `if (sim[i] == maxv[i])` 是本题最容易漏的细节：当区间的 max 和 min 重合（或 max 恰好等于次小值）时，改动一侧必须同步另一侧，否则 max 侧和 min 侧的数据会互相矛盾。

`down(i, ln, rn)` 的顺序是固定的三步：**先 `addTag`（`lazyAdd` 到两个孩子），再用父亲的 `maxv` 对「孩子最大值超过父亲最大值」的一侧做 `lazySetMin`，最后用父亲的 `minv` 对「孩子最小值小于父亲最小值」的一侧做 `lazySetMax`**。因为父亲的 `maxv/minv` 是「所有懒任务都已经作用在父亲身上之后」的状态，孩子只需要补上差额。

### 6.4 复杂度

吉司机线段树的经典摊还：`O((n + m) log n)`。实测量级：`n = m = 5×10^5` 下 `Code06_FakestPlayer1` 跑 **0.84 s**，输出约 30 万行。

### 6.5 易错点

- **`int` 溢出**：`maxv/minv` 是 `int`，`INF = 1e9 + 1`，说明值域必须留在 `±1e9` 以内。本集测试一开始用 `±1e9` 的 add 幅度，`1e9 + 1e9` 直接溢出，导致暴力端算错、`sum` 对不上（表现为「FAIL at t=14/22/23」）。正确做法是值域 `±1e9`、`add` 幅度 `±1e6`。
- 两套极值信息的维护是双倍的代码量，对称位置漏改一处（比如只改 max 侧没改 min 侧）对拍时会稳定地在小数据上炸掉。
- 双版本：`Code06_FakestPlayer1.cpp` 是 Java 直译（带手写 `FastReader`），`Code06_FakestPlayer2.cpp` 是作者手写 C++ 版，同样在 tests.cpp 里互相比对。

---

## 7. C++ 移植要点（相对 Java 的差异）

1. **命名撞车**：Java 允许字段和方法同名，C++ 不行。`max[]`/`min[]` 遮住 `std::max`/`std::min`，所以一律改名 `maxv`/`minv`（作者自己的 C++ 版本来就叫这个，命名统一了）；数组 `add[]` 和方法 `add()` 冲突，数组改 `addv`；`left[]`/`right[]` 和参数 `left`/`right` 冲突，数组改 `left_`/`right_`。类名、方法名、变量名、全部中文注释、题目链接、多版本实现都按原样保留。
2. **`inline static` 数组成员**：Java 的 `static int[]` 相当于 C++17 的 `inline static int arr[MAXN];`（类内定义即分配，头文件 include 到多个 TU 不会重定义）。
3. **默认成员初始化器的坑**：写 `inline static FastIn in;` 而 `FastIn` 的成员有 `= ...` 默认初始化器时，会报 `error: default member initializer for '...::ptr' required before the end of its enclosing class`。解决办法是给 `FastIn` 写个构造函数把成员初始化掉（本集 4 个读入类都这么改，编译才过）。
4. **`static` 常量当数组维度**：`static const int MAXN = 500001;` 在类内可以先定义再用（整型常量表达式），`MAXN << 2` 作维度没问题。
5. **哨兵值**：`Code03_1` 用 `-100001`、`Code03_2` 用 `-1`、`Code04` 用 `LLONG_MIN`（`long long` 版本）、`Code06` 用 `±INF`。这决定了**测试数据能取多大**，不是随便选的（见 3.6 的死递归）。
6. **溢出**：Java 的 `long` 对应 `long long`，但 Java 里 `int * int` 是 `int` 运算、C++ 一样，所以 `v * n`、`(v - maxv) * cnt` 这类必须显式转 `long long`；`sum` 一律 `long long`。
7. **输入输出**：`Cin/cout` 要 `ios::sync_with_stdio(false)`；大输入用 `fread` 手写快读（Java 那份叫 `FastReader`，缓冲 `1 << 16`）；HDU 5306 的题面 Hint 就是「Please use efficient IO method」。
8. **随机**：`Math.random()` 换成 `mt19937_64`（本集 tests 用固定种子 `20251211ULL`，保证失败可复现）。
9. **多组数据**：Java 的静态数组靠 JVM 每次跑测试都清零；C++ 里是全局/静态存储，多组数据必须显式 `clear()` 或重新 `build`（Code01 的 `clear()`、Code02 构造函数的清零）。
10. **字节序/字符集**：源码全部 UTF-8 无 BOM。Windows 上用 PowerShell 的 `Get-Content/Set-Content` 改中文源文件极易变乱码，本集一次误操作把 tests.cpp 中文全毁掉，最后是整文件重写修好的 —— 改文件一律用编辑工具，不要用 shell 文本命令。

## 8. 正确性验证（tests.cpp 实际跑了什么）

`tests.cpp` 用 `#define NO_MAIN` 把 9 个文件的 `main` 屏蔽掉后逐个 include，统一 `mt19937_64` 随机，`check()` 累计失败（超过 20 条直接 `exit(1)`），stdout 设成无缓冲方便定位崩溃。跑完打印 `all pass`。

- **Code01**：小数据 300 轮（`n ≤ 40`、60 次操作，与 `vector` 暴力比）＋ `n = 10^9` 时用独立实现的 `PieceTable`（`map` 维护分段常数表，区间加/区间和）对拍 400 次操作 ＋ 全范围再校一遍；每组前 `resetCode01()`。
- **Code02**：小数据 120 轮（`n ≤ 60`，同时校验 `count()` 与暴力集合大小）＋ 覆盖全段后校验 `count() == 60` ＋ `IntervalUnion`（`std::set` 合并已置 1 区间 + 累计 total）对拍 4000 次 `add`（值域 1e9）＋ 全置 1 后校验 `count() == 10^9`。
- **Code03_1**：200 轮（`n ≤ 30`、80 次操作、值与 `x` 都在 ±1500）＋ `n = 100000` 边界 60 次操作（值/`x` 限在 ±100000，`LOWEST = -100001` 之上）＋ 整段总和复核。
- **Code03_2**：`freopen` 一个临时文件喂 stdin，30 轮（`n ≤ 25`，只喂非负数，`LOWEST = -1`）＋ `n = 1000000` 的满规模 12 次操作。每次调用前重置 `S32::in.ptr = S32::in.len = 0`，测完 `freopen("CON", "r", stdin)` 恢复。
- **Code04**：250 轮（`n ≤ 30`、80 次操作，加值 ±1000、`chmin` 值 ±1500）＋ `n = 500000` 边界 30 次操作（加 ±1e9、`chmin` ±3e9）。
- **Code05**：两版都对暴力（`n ≤ 25`，每步操作后**全量**执行 `b[i] = max(b[i], a[i])`）各 150 轮；两版之间交叉 4 轮 × 3000 次操作（`n = 150 ~ 300`、值/add ±1e9）逐行比输出；`n = 500000` 边界 24 次操作（含历史 B 查询）。
- **Code06**：两版对暴力各 150 轮（`n ≤ 25`）；两版交叉 4 轮 × 4000 次操作；`n = 500000` 边界 24 次操作（值域 ±1e9、`add` 幅度 ±1e6，避免 `int` 溢出）。
- **编译**：9 个 cpp 逐个 `g++ -std=c++17 -O2 -Wall` 全部 **0 error / 0 warning**（其中一处 `-Waggressive-loop-optimizations` 是因为测试拿 `n = MAXN` 越界，改成 `MAXN - 1` 后消掉 —— 类内数组 `arr[MAXN]` 的最大合法 `n` 就是 `MAXN - 1`）。
- **端到端**：另用 Python 暴力生成输入 → 跑真 exe → 比输出，覆盖 Code01（30 组）、Code02（20 组）、Code03_2（4 组）、Code05/06 双版本互比与对暴力（各 20 组、3×3000 次交叉），以及 Code05_1/Code06_1 的满规模性能测试，结果全部 PASS。
- **满规模实测**：`Code05_MaximumMinimumHistory1` 在 `n = m = 5×10^5` 下 1.21 s；`Code06_FakestPlayer1` 同规模 0.84 s；内置对数器 main（Code03_1 0.96 s、Code04 1.33 s）也都能跑通并打印「测试结束」。

## 9. 本集小结

- **开点线段树**：结点编号由 `cnt++` 现场分配，`left_[i]`/`right_[i]` 取代 `2i`/`2i+1`，编号 0 = 「这段从没被碰过、全 0」。空间 = 操作数 × 树高 × 2，适用于「值域巨大但操作很少」。优势是思路暴力、分析容易，劣势是常数和空间都不优，可被离散化/平衡树/堆替代（除线段树合并分裂外）。
- **吉司机线段树**：`chmin`/`chmax` 这类「按值过滤」的修改，靠 `maxv` + `cnt` + `sem`（min 侧对称）实现「只改最大值那批数」的懒更新，靠势能分析证明暴力递归的总次数有界。**难点全在 `down`**：父亲的信息是「父子合并后」的状态，孩子的信息是「合并前」的状态，所以要靠 `max(maxv[l], maxv[r])` 反推谁曾经是最大值。
- **题目递进很清晰**：只 `chmin`（题目 3）→ 加 + `chmin`（题目 4，一个 `lazy` 两个入参吃掉两种标记）→ 再加历史最值（题目 5，四个入参 + 两个 Top 标记）→ `chmax` 与 `chmin` 共存（题目 6，max/min 两套对称信息 + 一个统一 `addTag`）。
- **踩过的真坑**：`jobv <= LOWEST` 时叶子上的 `setMin` 会无限递归（所以哨兵和值域必须匹配）；`n = MAXN` 越界触发 `-Waggressive-loop-optimizations`；`int` 值域算错导致暴力端溢出；PowerShell 改 UTF-8 中文源文件变乱码。这些都写进了「移植要点」和「易错点」。