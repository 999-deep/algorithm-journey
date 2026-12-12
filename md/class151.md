# 151【扩展】有序表专题4-笛卡尔树、Treap树

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

本集是「有序表」专题的第四讲，两条主线：

1. **笛卡尔树**——把「数组 + 单调栈」直接变成一棵树，`O(n)` 建树，之后所有子树信息
   （区间最值、区间划分、树形 DP）都能在树上做。本集用四道题展示它当工具的四条路子：
   求树的校验和、还原插入序、按「最左最大值」做树形计数、按柱高分块做组合 DP。
2. **Treap 树**——`key` 满足 BST、`priority` 满足大根堆的随机平衡树，六种有序表操作
   （增、删、排名、第 k 小、前驱、后继）期望 `O(log n)`。

最后还带了一道线性求期望的补充题（砖块消除），是同一集里「用逆元把期望摊到每个位置上」的典型写法。

原仓库本集共 10 个文件，其中 `Code01_DescartesTree2`、`Code02_Treap2`、`FollowUp2` 三个
**整个文件就是被 `//` 注释掉的 C++ 参考实现**。转写时按规范把这三段原文**原样保留**在 cpp 注释里，
再把同一套逻辑写成可编译的 `struct` 版本，所以每个文件既能对着作者原稿看，也能直接编译运行。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 笛卡尔树（Java 版转写） | [洛谷 P5854](https://www.luogu.com.cn/problem/P5854) | [Code01_DescartesTree1.cpp](../cpp/class151/Code01_DescartesTree1.cpp) | ACM：第一行 `n`，第二行 `n` 个数；输出两个异或校验和 `ans1 ans2` |
| 笛卡尔树（原 C++ 参考版启用） | [洛谷 P5854](https://www.luogu.com.cn/problem/P5854) | [Code01_DescartesTree2.cpp](../cpp/class151/Code01_DescartesTree2.cpp) | 同上 |
| 普通平衡树（Treap Java 版） | [洛谷 P3369](https://www.luogu.com.cn/problem/P3369) | [Code02_Treap1.cpp](../cpp/class151/Code02_Treap1.cpp) | ACM：第一行 `n`，之后 `n` 行 `op x`；`op=3/4/5/6` 时输出答案 |
| 普通平衡树（原 C++ 参考版启用） | [洛谷 P3369](https://www.luogu.com.cn/problem/P3369) | [Code02_Treap2.cpp](../cpp/class151/Code02_Treap2.cpp) | 同上 |
| 树的序 | [洛谷 P1377](https://www.luogu.com.cn/problem/P1377) | [Code03_TreeOrder.cpp](../cpp/class151/Code03_TreeOrder.cpp) | ACM：`n` 与一个排列；输出字典序最小的插入序（空格分隔） |
| 序列计数 | [洛谷 CF1748E](https://www.luogu.com.cn/problem/CF1748E) | [Code04_CountingProblem.cpp](../cpp/class151/Code04_CountingProblem.cpp) | ACM：`t` 组，每组 `n m` 与数组 `A`；每组输出方案数 |
| 表格填数 | [洛谷 P6453](https://www.luogu.com.cn/problem/P6453) | [Code05_Periodni.cpp](../cpp/class151/Code05_Periodni.cpp) | ACM：`n k` 与 `n` 个柱高；输出方案数 |
| 砖块消除 | [洛谷 AT_agc028_b](https://atcoder.jp/contests/agc028/tasks/agc028_b) | [Code06_RemovingBlocks.cpp](../cpp/class151/Code06_RemovingBlocks.cpp) | ACM：`n` 与 `n` 个重量；输出所有方案收益和 `% 1e9+7` |
| Treap 加强版（强制在线） | [洛谷 P6136](https://www.luogu.com.cn/problem/P6136) | [FollowUp1.cpp](../cpp/class151/FollowUp1.cpp) | ACM：`n m`、`n` 个初始值、`m` 行 `op x`（`x` 需异或上次答案），最后输出答案异或和 |
| Treap 加强版（原 C++ 参考版启用） | [洛谷 P6136](https://www.luogu.com.cn/problem/P6136) | [FollowUp2.cpp](../cpp/class151/FollowUp2.cpp) | 同上 |
| 全题对拍 / 边界 | — | [tests.cpp](../cpp/class151/tests.cpp) | 暴力对拍 + 最大数据边界，输出 `all pass` |

---

## 1. 笛卡尔树（P5854，Code01_DescartesTree1 / Tree2）

### 题目描述

给一个长度 `n` 的数组，建**小根**笛卡尔树：中序是原数组下标顺序，堆序是「父节点的值小于子节点」。
`n <= 10^7`，输出两个校验和
`ans1 = xor(i * (left[i]+1))`、`ans2 = xor(i * (right[i]+1))`（用异或和代替输出整棵树）。

### 思路推导（作者原推导）

笛卡尔树的键值对是 `(下标, 值)`，**下标定中序、值定堆序**，所以树形被数组唯一确定。
关键观察是：**树的「右链」恰好就是单调栈里的内容**。于是 `O(n)` 一次扫描：

```
for (int i = 1, top = 0, pos = 0; i <= n; i++) {
    pos = top;
    while (pos > 0 && arr[stack[pos]] > arr[i]) pos--;   // 找到第一个 <= arr[i] 的位置
    if (pos > 0) right[stack[pos]] = i;                  // arr[stack[pos]] 的右孩子改成 i
    if (pos < top) left[i] = stack[pos + 1];             // 被弹掉的那棵子树，挂成 i 的左孩子
    stack[++pos] = i;
    top = pos;
}
```

第 2 步和第 3 步是同一个动作的两半：`i` 插入后，原来挂在 `stack[pos]` 右孩子上的那一整棵子树，
中序位置全都落在 `i` 的左边、且它们的值都比 `arr[i]` 大，所以整棵挂到 `i` 的左孩子上是合法的；
而 `i` 本身成了 `stack[pos]` 的右孩子，`i` 的右子树留给后面更大的下标去填。

**相等值怎么办？** 条件是 `arr[stack[pos]] > arr[i]` 才弹栈，也就是「相等的值不弹」。
效果是：一段区间里有多棵树能当根时，**最左边那个相等值成为祖先**。这一点是后面 P1377、CF1748E
两题正确性的前提，不能改成 `>=`。

### 状态定义 / 复杂度

没有 DP 状态，只有三个数组：`arr`（原数组）、`left / right`（孩子的下标）、`stack`（单调栈）。
时间 `O(n)`（每个下标进栈出栈各一次），空间 `O(n)` 三个 `int` 数组。

### 易错点

- `left[i]` 只能从「被弹掉的第一个元素」`stack[pos+1]` 取，不能取 `stack[top]`；
- `stack` 数组同时承担「单调栈」和「右链」两个角色，不复位也没关系（`top` 会覆盖），
  但**多组数据/多轮测试时 `left/right` 必须清空**，否则没被赋值的下标会留着上一轮的孩子；
- 校验和要用 `long long`：`i * (left[i]+1)` 在 `i = 10^7` 时已经超过 `int`。

### C++ 移植要点

| Java | C++ | 说明 |
| --- | --- | --- |
| `public class Code01_DescartesTree1` + `public static int[]` | `struct Code01_DescartesTree1` + `inline static int arr[MAXN]` | 类名照原文件保留，C++17 静态成员可类内定义 |
| `new int[MAXN]`（`MAXN = 10000001`） | `inline static int arr[MAXN]` | 落在 BSS，1e7 规模 4 个数组共 160MB |
| `ans1 ^= (long) i * (left[i]+1)` | `ans1 ^= (long long) i * (left[i] + 1)` | 同上，必须 64 位 |
| `main` 直接读 `n`、`arr` | `cin >> T::n` 后循环 `cin >> T::arr[i]` | `sync_with_stdio(false)` 之后 1e7 级读入够用 |

`Code01_DescartesTree2.cpp` 的结构与 Tree1 逐行一致，只是原文件里这份 C++ 参考实现被整体注释掉了，
转写时把注释原文保留、再启用成 `struct Code01_DescartesTree2`，两份实现用同一串输入交叉验证。

> 作者在 Tree1 顶部注释里提到：这题 Java 版**过不了全部测试点**，原因是洛谷对 1e7 数据的判定
> 没有照顾 Java 的常数。C++ 版 `O(n)` 可以通过。

---

## 2. Treap 树（P3369，Code02_Treap1 / Treap2）

### 题目描述

维护可重集合，支持六种操作：插入（重复算词频）、删除（只删一个）、查排名、查第 k 小、
查前驱、查后继。操作数 `<= 10^5`，`-10^7 <= x <= 10^7`，单次要求 `O(log n)`。

### 思路推导（作者原推导）

Treap = BST 的 key + 大根堆的 priority。插入时先按 BST 的规则走到空位，新建节点时**随机**给一个
`priority`（`(double) rand() / RAND_MAX`），然后回溯路上检查堆序：如果孩子比自己大就旋转上去。

```
add(i, num):
  走到空位 -> 新节点
  沿路 up(i) 更新 size
  若 priority[左孩子] > priority[i] -> rightRotate(i)
  若 priority[右孩子] > priority[i] -> leftRotate(i)
```

由于 `priority` 随机且互不相同（忽略相等的极小概率），树的期望高度是 `O(log n)`，
随机性替代了 AVL 的平衡因子与旋转规则，代码短一半。

六种操作全部是「沿 BST 下降」的不同副产品：

- `small(i, num)`：当 `key[i] >= num` 往左走；否则累加 `size[左] + count[i]` 再往右走。
  排名 = `small(root, num) + 1`。
- `index(i, x)`：左边够 `x` 就往左；左边加自己还不够就往右，`x` 减去 `size[左] + count[i]`。
- `pre`：`key[i] >= num` 往左；否则 `max(key[i], pre(右))`，空节点返回 `INT_MIN`。
- `post`：对称，空节点返回 `INT_MAX`。
- `remove`：词频 `> 1` 就减一；叶子直接返回 0；只有一个孩子就用孩子顶上；
  两个孩子时**先按优先级旋转**，把目标转到叶子再删 —— 这样删完仍然满足堆序。

删除入口有个细节：`if (rank(num) != rank(num + 1))` 才真正删。因为「`num` 存在」等价于
「`rank(num) != rank(num+1)`」（存在时两者相差 `count[num]`），这样删不存在的值时不会破坏树。

### 状态定义 / 复杂度

单节点上存 `key`（键）、`count`（词频）、`size`（子树元素总数）、`priority`（堆权），
另有 `left / right` 两个孩子指针。时间期望 `O(log n)` 每次操作，空间 `O(n)`。

### 易错点

- `size` 的定义是**元素总数**（含重复），不是节点数，`up` 里要加 `count[i]`；
- 旋转后两端的 `size` 都要重算（先转下去的点，再转上来的点）；
- `remove` 里「两个孩子」的分支：`priority[left] >= priority[right]` 时 `rightRotate` 把左孩子提上来，
  然后**去右子树里继续删** `num`，顺序不能反；
- 递归深度期望 `O(log n)`，但极端测试下偶尔较深，C++ 侧建议测试时开大栈。

### C++ 移植要点

| Java | C++ | 说明 |
| --- | --- | --- |
| `Math.random()` | `(double) rand() / RAND_MAX` | 原 C++ 参考版就是这么写的；`srand(time(0))` 放在 `main` |
| `Integer.MIN_VALUE / MAX_VALUE` | `INT_MIN / INT_MAX` | 前驱/后继的哨兵 |
| `Arrays.fill(key, 1, cnt+1, 0)` | `fill(key + 1, key + cnt + 1, 0)` | 左闭右开 |
| `double[] priority` | `inline static double priority[MAXN]` | 与 Java 的 double 同精度 |

`Code02_Treap2.cpp` 同样先保留原文件里被注释的 C++ 参考实现（那段用的是 `key_count / ls / rs / siz`
命名），再启用成 `struct Code02_Treap2`（变量名沿用 Java 版的 `count / left / right / size`）。

> **测试里发现的坑**：静态数组在**多轮测试**之间不会自动归零，而 `add` 新建节点时不会重写
> `left / right`，所以 `tests.cpp` 每轮开头都调用 `clear()`（或手动 `fill` 1..n）。
> 原 `main` 只有一轮数据，所以 Java 版结尾那个 `clear()` 在正式提交时可有可无，但对拍时必须有。

---

## 3. 树的序（P1377，Code03_TreeOrder）

### 题目描述

给一个 `1..n` 的排列 `arr`，表示**依次插入**这些数字后得到一棵搜索二叉树。同一形态的 BST
可以对应很多插入序列，返回**字典序最小**的那个。`n <= 10^5`。

### 思路推导（作者原推导）

设 `arr[值] = 插入时刻`。注意 BST 里「值的大小」决定左右，「插入的先后」决定谁是父亲：
后插入的节点一定是先插入的节点的后代。

于是把**值当下标**、**插入时刻当权值**建一棵**小根**笛卡尔树：中序是值的升序（正好是 BST 的中序），
堆序是「父亲先插入」。这棵笛卡尔树**就是**那棵搜索二叉树，唯一确定。

接下来最小字典序：先序（父、左、右）是字典序最小的合法插入序，因为任何合法的插入序都必须
父亲在儿子之前（拓扑序），而左子树所有值都比右子树小，所以「父亲 → 左子树 → 右子树」
每一步都取了当前可选的最小值。所以答案 = 笛卡尔树的先序。

作者用一个细节：`pre()` 写成**迭代**（栈里先压右孩子再压左孩子），因为 `n = 10^5` 的链状树
（正序或逆序插入会退化成链）递归先序会爆栈：

```
int size = 1, i = 0, cur;
while (size > 0) {
    cur = stack[size--];
    arr[++i] = cur;              // 复用了 arr：原来的 arr 已经用完了
    if (right[cur] != 0) stack[++size] = right[cur];
    if (left[cur] != 0) stack[++size] = left[cur];
}
```

### 状态定义 / 复杂度

`arr[值] = 时刻`，`left/right` 是孩子下标，`stack` 既是建树的单调栈、又是先序遍历的栈。
时间 `O(n)`，空间 `O(n)`。

### 易错点

- 输入是「插入顺序」，**必须先转成 `arr[值] = 时刻`** 再建小根笛卡尔树，直接用插入顺序建是错的；
- 先序必须「先右后左」压栈（栈是反序的）；
- `pre()` 会把 `arr` 覆盖成答案，所以只能调用一次；
- 极端链状数据必须用迭代，别改成递归。

### C++ 移植要点

| Java | C++ | 说明 |
| --- | --- | --- |
| `arr[(int) in.nval] = i` | `cin >> v; T::arr[v] = i;` | 读一个值立刻转成「时刻」 |
| `System.out.print(arr[i] + " ")` | `cout << T::arr[i] << " "` | 结尾补换行 |

---

## 4. 序列计数（CF1748E，Code04_CountingProblem）

### 题目描述

定义「最左端最大值位置」：一段范围上若有多个最大值，取**最左**那个。给长度 `n` 的数组 `A`，
统计长度 `n`、每个值在 `[1, m]` 内的数组 `B` 的个数，使得**任意子范围**上 `A`、`B` 的最左端最大值
位置都相同。答案 `% 1e9+7`。`2 <= n, m <= 2*10^5`，`n*m <= 10^6`。

### 思路推导（作者原推导）

「任意子范围的最左端最大值位置都相同」等价于**两棵「最左最大笛卡尔树」完全相同**。
所以对 `A` 建**大根**笛卡尔树（相等值不弹栈，让最左的最大值当祖先），然后在这棵树上数：

- 每个节点 `u` 代表一段连续区间，`u` 的值是这段区间的最大值；
- 树形定了以后，`B` 只要满足「父亲的键不小于所有后代」即可（大根堆序），且同值时的「左优先」
  规则自动由树形保证。

**状态**：`dp[u][j]` = 子树 `u` 里每个位置的值都 `<= j`、且保持同一棵树的方案数。

**转移**（`u` 的值取 `v`，左边全部 `<= v-1`，右边全部 `<= v`）：

```
dp[u][j] = dp[u][j-1] + dp[left[u]][j-1] * dp[right[u]][j]
dp[0][j] = 1（空子树）
```

第二维做前缀和，所以每个节点只花 `O(m)`，总复杂度 `O(n*m)`。最后答案是 `dp[root][m]`。

### 状态定义 / 复杂度

- `dp[u][j]`：子树 `u` 全部 `<= j` 的方案数，`1 <= j <= m`；
- `tmp[j] = dp[left][j-1] * dp[right][j]`：`u` 恰好取 `j` 时的方案数；
- 时间 `O(n*m)`（建树 `O(n)`），空间 `O(n*m)`，正好被 `n*m <= 10^6` 卡住 ——
  所以**不能开 `[2*10^5][2*10^5]` 的静态表**，必须按当前 `n、m` 现开二维表。

### 易错点

- 相等值必须用 `while (arr[stack[pos]] < arr[i])`（不是 `<=`），否则最左最大值的规则会被破坏；
- `dp[u][0] = 0`（一个值都放不下，除非子树为空）；
- `dp[0][j] = 1` 对**所有** `j`，包括 `j = 0`；
- 两次取模都要在 `long long` 里做。

### C++ 移植要点

| Java | C++ | 说明 |
| --- | --- | --- |
| `int[][] dp = new int[n+1][m+1]` | `vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0))` | 按需申请，避免 4TB 静态表 |
| `dfs(u, dp)` 传二维数组 | `dfs(int u, vector<vector<int>>& dp)` | 引用传参，避免拷贝 |
| `(int)((long)dp[..] * dp[..] % MOD)` | `(long long) dp[..] * dp[..] % MOD` | 乘之前先转 64 位 |

> `dfs` 递归深度最坏是 `n = 2*10^5`（单调数组），`tests.cpp` 里用
> `-Wl,--stack,268435456` 开 256MB 栈跑通；正式提交洛谷的 C++ 环境栈也是够的。

---

## 5. 表格填数（P6453，Code05_Periodni）

### 题目描述

`arr[i]` 表示第 `i` 列上方的方格数，所有列紧靠成柱状图。往里放 `k` 个相同数字，要求
**任意两个数字不在同一行、同一列**；但某一行中间断开（两格之间某一列高度不够）时，
这两个格子不算同一行。求方案数 `% 1e9+7`。`1 <= n, k <= 500`，`0 <= arr[i] <= 10^6`。

### 思路推导（作者原推导）

按高度分层看。对柱高建**小根**笛卡尔树：根是整个区间最低的柱子，`[arr[fa]+1, arr[u]]` 这几行
在 `u` 的区间上是**整段连通**的（中间所有列都至少这么高），再往上的行就被左右子树切成两段。

**状态**：`dp[u][i]` = 在 `u` 的区间里放 `i` 个数字（只考虑 `arr[fa]+1` 及以上的行）的方案数。

**转移**分两步：

1. 先把左右子树的方案按「共放几个」合并：

```
tmp[p] = sum_{l+r=p} dp[left[u]][l] * dp[right[u]][r]      // p = 0..k
```

2. 再决定 `u` 这一层「整段连通」的 `h = arr[u] - arr[fa]` 行里放几个 `t = i - p` 个：
   这 `t` 个数字要占 `t` 个不同的行、`t` 个不同的列，且不能落在子树已经占掉的列上：

```
dp[u][i] = sum_{p=0..i} C(size[u]-p, i-p) * C(h, i-p) * (i-p)! * tmp[p]
```

其中 `C(size[u]-p, i-p)` 是从「子树没占用的列」里挑，`C(h, i-p)` 是从这 `h` 行里挑，
`(i-p)!` 是行与列配对。

**组合数**用阶乘表 + 阶乘逆元：`fac[0..10^6]`、`inv[10^6] = power(fac[10^6], MOD-2)`、
再逆推 `inv[i] = inv[i+1] * (i+1)`。因为「可用空间很少」，最终答案和中间量都在 `int` 范围，
作者特意用 `int` 数组省内存。

### 状态定义 / 复杂度

- `dp[u][i]`：子树 `u` 里放 `i` 个数，`0 <= i <= min(k, size[u])`；
- `tmp[p]`：只合并左右子树时的临时结果；
- 复杂度：合并部分总 `O(n^2)`（每个点对左右大小做卷积，树形背包均摊），
  第二层循环总 `O(min(n^3, n*k^2))`，本集数据 `n, k <= 500` 完全够用。

### 易错点

- 树的根是**最低**的柱子（小根），因为「整段连通的行」从最低柱子的高度开始往上数；
- `dp[0][0] = 1`（空树放 0 个有 1 种），`dp[0][i>0] = 0`；
- `tmp` 每层都要清零，只清 `0..k`；
- `arr[u] - arr[fa]` 可能是 0（并列的柱子），此时 `C(0, 0)=1` 不影响；
- 多轮测试时 `dp / tmp / size / left / right` 都要自己清（原题只有一组数据，作者没写 `clear`）。

### C++ 移植要点

| Java | C++ | 说明 |
| --- | --- | --- |
| `int[][] dp = new int[MAXN][MAXN]`（501×501） | `inline static int dp[MAXN][MAXN]` | 1MB，静态表够用 |
| `Arrays.fill(tmp, 0, k+1, 0)` | `fill(tmp, tmp + k + 1, 0)` | 注意只清到 `k` |
| `power(long x, long p)` | `power(long long x, long long p)` | 快速幂 |
| `(int)((long)a * b % MOD)` | `(int)((long long) a * b % MOD)` | 乘法前转 64 位 |

---

## 6. 砖块消除（AGC028 B，Code06_RemovingBlocks）

### 题目描述

`n` 个砖块重量 `arr[i]`。每次选一个还没消除的砖块删掉，收益是它所在**连通段**的重量和
（连通段 = 被删除砖块隔开的极大连续段）。求全部 `n!` 种消除顺序的收益总和 `% 1e9+7`。
`1 <= n <= 10^5`，`arr[i] <= 10^9`。

### 思路推导（作者原推导）

枚举「哪块砖在哪一步被删」是不可能的，改成**按位置算贡献**。

固定位置 `i`，考察砖块 `i` 在什么时刻被算进某次收益：删除它左边第 `l` 个仍然存活的砖块时，
`i` 会被算进去；右边同理。换个角度，把 `i` 左边连续的「比 `i` 后删除」的砖块数记为 `L`，
右边记为 `R`，那么 `i` 在「`i` 自己或它左右极大存活段里任何一块被删」时被算一次，
摊到全体排列上，`i` 被算的期望次数是

```
H_L + H_R - 1，其中 H_x = 1 + 1/2 + ... + 1/x（调和数），减 1 是因为「i 自己被删」那一次被两边重复算了
```

把期望乘上 `n!`，就是 `i` 在所有方案里被累加的总次数。于是

```
ans = n! * sum_i (H_i + H_{n-i+1} - 1) * arr[i]
```

（左右两侧的长度分别就是 `i` 和 `n-i+1`，因为「左边比我后删的连续段」长度期望就是这个位置的
「存活段」长度，按位置对称得到调和数。）逆元用线性递推：
`inv[1] = 1`，`inv[i] = MOD - (MOD/i) * inv[MOD % i] % MOD`。

### 状态定义 / 复杂度

没有 DP 状态：`inv[i]` 是 `i` 的逆元，`sum[i] = H_i`（模意义下），两边都是 `O(n)` 预处理。
时间 `O(n)`，空间 `O(n)`。

### 易错点

- `H_i + H_{n-i+1} - 1` 里的 `1` 是去重（`i` 自己那次被左右两段各算了一遍）；
- 求和前必须 `long long`，`(H_i + H_{n-i+1} - 1)` 接近 `2e9`，乘 `arr[i]` 直接爆 `int`；
- 最后再乘 `n!`，而不是每项各乘一次。

### C++ 移植要点

| Java | C++ | 说明 |
| --- | --- | --- |
| `(long)(sum[i] + sum[n-i+1] - 1) * arr[i]` | `((long long) sum[i] + sum[n - i + 1] - 1) * arr[i]` | 先转 64 位再加，避免 `int` 相加溢出 |
| `StreamTokenizer` | `cin >>` | 1e5 级够用 |

---

## 7. Treap 加强版 / 强制在线（P6136，FollowUp1 / FollowUp2）

### 题目描述

和 P3369 同样的六种操作，但 `n, m <= 10^5` 且**强制在线**：每行的 `x` 要先异或上一次询问的答案；
所有查询答案再异或起来输出。

### 思路推导

数据结构本身一字不改，只是把「读入 → 解码 → 操作」串起来：

```
for (int i = 1, op, x; i <= m; i++) {
    cin >> op >> x;
    x ^= lastAns;            // 解码
    if (op == 1) add(x);
    else if (op == 2) remove(x);
    else if (op == 3) { lastAns = rank(x);  ans ^= lastAns; }
    else if (op == 4) { lastAns = index(x); ans ^= lastAns; }
    else if (op == 5) { lastAns = pre(x);   ans ^= lastAns; }
    else              { lastAns = post(x);  ans ^= lastAns; }
}
```

只有查询类操作（`op >= 3`）才产生 `lastAns`，插入/删除不改变它 —— 这一点必须和题面一致，
否则整个输入流的解码都是错的。

### 状态定义 / 复杂度

与 Code02 完全相同（`key / count / left / right / size / priority`），只是 `MAXN` 从 `100001`
抬到 `2000001`（初始 `n` 个 + 最多 `m` 次插入 = 最多 `2*10^5` 个节点，原文件的 2e6 更保险）。
时间期望 `O((n + m) log n)`，空间 `O(MAXN)`。

### 易错点

- `x ^= lastAns` 必须在**读入之后、所有分支之前**做；
- 插入、删除**不更新** `lastAns`；
- `ans` 是对每次查询的答案做异或，不是求和。

### C++ 移植要点

`FollowUp1.cpp` 逐行对应 Java 版；`FollowUp2.cpp` 先原样保留被注释的 C++ 参考实现
（命名 `key_count / ls / rs / siz`），再启用成 `struct FollowUp2`。两份实现喂同一串**编码后**
的输入，`ans` 必须相同，且都等于暴力模拟的结果（`tests.cpp` 就是这么比的）。

---

## 8. 正确性验证

`tests.cpp` 用 `#define NO_MAIN` 同时 include 本集全部 10 个 cpp，编译命令：

```powershell
g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" tests.cpp -o tests.exe
.\tests.exe
```

编译 0 error、0 warning，运行输出：

```
class151 tests start
  descartes small: ok
  descartes 1e6 cross-check: ok
  descartes 1e7 build: ok
  Code02_Treap1: ok
  Code02_Treap2: ok
  FollowUp1: ok
  FollowUp2: ok
  FollowUp: online ok
  treeorder: ok
  counting 2e5*5 = 30416619
  counting: ok
  periodni 200x200 = 721877639
  periodni: ok
  removing 1e5 = 147341599
  removing: ok
all pass
```

实际跑过的检查：

1. **笛卡尔树小规模对拍**：300 组，`n <= 12`，值域分别取 `{1}`、`[1,4]`、`[1,10^6]`，
   用「区间最左最小值递归建树」的暴力实现逐点比对 `left / right` 与两个异或和；
   `Tree1`、`Tree2` 两份实现都查。
2. **笛卡尔树 1e6 交叉验证**：同一组随机数据喂 `Tree1`、`Tree2`，逐点比对孩子指针和校验和。
3. **笛卡尔树 1e7 边界**：题目上限规模建树，检查每条边的合法性（左孩子下标更小且值严格更大、
   右孩子下标更大且值不小于父）、以及**中序遍历恰好是 `1..n`**（保证结构唯一）。
4. **Treap 家族对拍**：`Code02_Treap1 / Treap2`、`FollowUp1 / FollowUp2` 各 30 轮、每轮 400 次操作，
   值域 `[-30, 30]`（重复极多），与 `std::multiset` 逐条比对六种操作，并检查
   `size[root] == multiset.size()`；每轮再做 1e5 次插入的规模检查。
5. **强制在线回放**：用暴力模拟生成「编码后」的操作流（`target ^ lastAns`），让两份实现各自解码执行，
   `ans` 必须都等于暴力算出的异或和。
6. **树的序**：200 组随机排列，`n <= 10`，用「按插入顺序建 BST → 先序」的暴力答案比对；
   再把产出的先序**重新插入**一棵 BST，形态必须和原来一样（自洽性）；另跑 `n = 1e5` 的正序/逆序
   链状数据（验证迭代先序不爆栈）。
7. **序列计数**：40 组，`n <= 5`、`m <= 4`，枚举全部 `m^n` 个 `B`，用递归「最左最大值」结构串比对，
   计数必须等于 `compute()`；另跑 `n = 2*10^5, m = 5` 的最大边界。
8. **表格填数**：40 组，`n <= 5`、柱高 `<= 3`、`k <= 3`，枚举「每一列选不选格子、选哪一行」，
   用「同行且中间所有列都够高 ⇒ 连通 ⇒ 违规」的规则暴力计数；另跑 `n = k = 200` 的规模检查。
9. **砖块消除**：40 组，`n <= 6`，枚举全部 `n!` 种消除顺序模拟收益求和（含 `arr[i] = 10^9` 的大值），
   与公式比对；另跑 `n = 1e5` 检查结果落在 `[0, MOD)`。

另外逐个跑了各可执行文件的小样例（P3369 的五条操作、P1377 的 `5 4 1 3 2`、P6453 的
`3 2 / 1 2 1` 等），输出与手算一致，例如 P5854 输入 `1 2 3` 输出 `0 8`、
P6453 输入 `3 2 / 1 2 1` 输出 `2`。

**测试过程中踩到并写进注释的两个坑**（都已在 `tests.cpp` 里处理）：

- 静态数组跨轮次不归零：`left / right / dp / tmp / size` 必须每轮自己清，否则上一轮的孩子指针会
  被当成这一轮的（`tests.cpp` 第一版在 `n = 1e7` 检查里就是这样误报的，不是实现的问题）；
- `-Wl,--stack,268435456` 在 PowerShell 里必须**加引号**，否则 `-Wl,--stack,268435456` 会被当成
  逗号分隔的参数列表解析失败。

---

## 9. 本集小结

- **笛卡尔树是「单调栈的可视化」**。`O(n)` 建树的三个动作值得记住：弹掉更大（小根）/更小（大根）的，
  被弹掉的第一个成为新点的左孩子，新点成为栈底剩余元素的右孩子。「相等值弹不弹」由题意决定，
  本集两道题都要求**不弹**（最左相等值当祖先），这是正确性的关键，不能随手改成 `>=`。
- **树形 DP 的三道题都是「按树分块」**：P1377 把「插入时刻」当堆权还原形状；
  CF1748E 用「最左最大」把「任意子区间」约束压缩成树形约束；P6453 按柱高把行分层、
  在每层整段连通的区间里做组合数挑选。三题套路一致：**先建树把「区间」变成「子树」，再在子树上背包**。
- **Treap 的性价比**在于随机优先级：省掉了平衡因子和四种旋转判断，六种操作全是一次下降的副产品。
  写的时候盯住三件事：`size` 含词频、旋转后两个点都 `up`、删两孩子时先按优先级转再递归。
- **强制在线只改外壳**：数据结构不动，`x ^= lastAns` 放在读入之后、分支之前，
  且只有查询操作更新 `lastAns`。
- 工程细节：`1e7` 规模的数组只能 `inline static`；`i * (left[i]+1)` 这类必须 `long long`；
  链状树形（P1377）与深递归（CF1748E）分别用**迭代先序**和**开大栈**解决。