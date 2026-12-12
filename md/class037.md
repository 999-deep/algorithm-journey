# 037【必备】二叉树高频题目-下-不含树型dp

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

本集是二叉树递归套路的「下集」，7 道题全是 LeetCode 原题，没有一道要自己读输入。它们的共同点是：**在递归函数的返回值（或全局变量）里，携带「子树给出的结论」**，父节点只负责把左右子树的两个结论拼起来。

按套路分三组看：

- **一次递归找答案**：`Code01`（普通树 LCA）、`Code02`（搜索树 LCA，改成迭代更短）；
- **递归过程带参数 / 带全局标记**：`Code03`（路径回溯）、`Code04`（全局 `balance` 提前短路）、`Code05`（全局 `min/max` 汇总子树范围）；
- **递归改结构或带两个状态返回**：`Code06`（修剪搜索树，节点可能被整个换掉）、`Code07`（打家劫舍 III，`yes/no` 两个全局量）。

题目标题取自 PPT 文件名 `算法讲解037【必备】二叉树高频题目-下-不含树型dp.pptx`。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 二叉树的最近公共祖先 | LeetCode 236 | [Code01_LowestCommonAncestor.cpp](../cpp/class037/Code01_LowestCommonAncestor.cpp) | LeetCode 接口（返回 `TreeNode*`），无输入输出；cpp 补了最小演示 main |
| 二叉搜索树的最近公共祖先 | LeetCode 235 | [Code02_LowestCommonAncestorBinarySearch.cpp](../cpp/class037/Code02_LowestCommonAncestorBinarySearch.cpp) | LeetCode 接口；cpp 补了最小演示 main |
| 路径总和 II | LeetCode 113 | [Code03_PathSumII.cpp](../cpp/class037/Code03_PathSumII.cpp) | LeetCode 接口（返回 `vector<vector<int>>`）；cpp 补了演示 main |
| 平衡二叉树 | LeetCode 110 | [Code04_BalancedBinaryTree.cpp](../cpp/class037/Code04_BalancedBinaryTree.cpp) | LeetCode 接口（返回 `bool`）；cpp 补了演示 main |
| 验证二叉搜索树 | LeetCode 98 | [Code05_ValidateBinarySearchTree.cpp](../cpp/class037/Code05_ValidateBinarySearchTree.cpp) | LeetCode 接口，两个版本 `isValidBST1/2`；cpp 补了演示 main |
| 修剪二叉搜索树 | LeetCode 669 | [Code06_TrimBinarySearchTree.cpp](../cpp/class037/Code06_TrimBinarySearchTree.cpp) | LeetCode 接口（返回新根）；cpp 补了演示 main |
| 打家劫舍 III | LeetCode 337 | [Code07_HouseRobberIII.cpp](../cpp/class037/Code07_HouseRobberIII.cpp) | LeetCode 接口（返回 `int`）；cpp 补了演示 main |
| 本集对拍/边界测试 | — | [tests.cpp](../cpp/class037/tests.cpp) | 暴力对拍 + 大边界，输出 `all pass` |

七个文件都是 **LeetCode 模式**：类名保留原名（`Code01_LowestCommonAncestor` 等），文件头注释写明「提交时把外层类名改成 Solution」。原 java 的 `TreeNode` 是 `public static class`，这里嵌进各自的外层 struct（全名 `Code01_LowestCommonAncestor::TreeNode`），这样 `tests.cpp` 一次 include 七个 cpp 时不会撞名。

---

## 一、Code01：普通二叉树的最近公共祖先

### 题目描述

给一棵普通二叉树（无任何有序性）和树上的两个节点 `p`、`q`，返回它们的最近公共祖先。题目保证 `p != q` 且都在树上。

注意这题的「最近公共祖先」可以就是 `p` 或 `q` 本身——当一个是另一个的祖先时，答案是上面那个。

### 思路推导（保留原作者顺序）

原作者的注释把递归出口和三种情况写得很直白，一条条对应代码：

> 遇到空，或者p，或者q，直接返回

这一步是整个方法的核心。遇到 `null` 返回 `null` 表示「这棵子树里没有 p 也没有 q」；遇到 `p`（或 `q`）就直接返回它自己——**不是**因为它一定是答案，而是「这棵子树里找到了 p，且 p 的子树还没往下查也无关紧要」，祖先信息交给上层去拼。

> 左树也搜到，右树也搜到，返回root

左右两边都非空，说明 p 和 q 分居两侧，`root` 就是分叉点，也就是最近公共祖先。这里能直接返回 `root` 而不用比较深度，是因为递归是从根往下走的，**第一个能同时看到两边的节点必然最浅**。

> 都没搜到返回空

两边都是 `null`，说明这棵子树里一个都没找到。

> l和r一个为空，一个不为空，返回不空的那个

只剩一种情况：只在一侧找到。此时「不空的那个」可能是：
1. 那一侧的 LCA 已经算好了（两边都找到的情况在更深层返回了）；
2. 或者就是 p/q 本身，且另一个还没出现，得继续往上交。

这两种情况都统一返回非空的那个，上层自然能处理。

### 状态定义

`lowestCommonAncestor(root, p, q)` 的返回值定义为：

> 在以 `root` 为根的子树中，若 p、q 都存在，返回它们的 LCA；若只存在一个，返回那一个；若都不存在，返回 `nullptr`。

这个定义是自洽的：一份返回值同时编码了「找到了几个」和「找到了谁」。

### 转移

$$
f(u)=\begin{cases}
u, & u=\text{null} \lor u=p \lor u=q\\
u, & f(u_L)\ne\varnothing \land f(u_R)\ne\varnothing\\
f(u_L)\ne\varnothing ? f(u_L) : f(u_R), & \text{otherwise}
\end{cases}
$$

### 复杂度

每个节点进一次递归，`O(n)` 时间；递归深度等于树高，`O(h)` 栈空间，最坏 `O(n)`。

### 易错点

- 把 `root == p || root == q` 的返回值理解错：它返回的是「找到了一个」，不是「这就是答案」。
- 用「p、q 的路径求最后一个公共前缀」也能做，但要额外存父指针/路径，本题不需要。
- 值相等不代表同一个节点，Java/C++ 里比较的都是**引用/指针**，不是 `val`。

---

## 二、Code02：搜索二叉树的最近公共祖先

### 题目描述

把上一题换成 BST（左子树全部小于根、右子树全部大于根、无重复值），要求同样返回 `p`、`q` 的 LCA。

### 思路推导（保留原作者顺序）

BST 的有序性让这题从「整棵树都要搜」退化成「只走一条路」。原作者的四句话就是全部逻辑：

> root从上到下
> 如果先遇到了p，说明p是答案
> 如果先遇到了q，说明q是答案

从根往下走，第一个撞到的 p 或 q 就是答案——因为另一个必然在它的子树里（否则更早就会在分叉处停下）。

> 如果root在p~q的值之间，不用管p和q谁大谁小，只要root在中间，那么此时的root就是答案

`min(p,q) < root < max(p,q)`：两个节点一左一右，`root` 是分叉点。

> 如果root在p~q的值的左侧，那么root往右移动
> 如果root在p~q的值的右侧，那么root往左移动

`root < min(p,q)` 说明两个都在右边，往右走；否则（只可能是 `root > max`）往左走。

所以 while 的循环条件写成 `root.val != p.val && root.val != q.val`，循环体里先判「夹在中间就 break」，再按大小决定方向。**没有递归，也没有栈**。

### 状态定义

当前走到的节点 `root`。不变式：答案一定在 `root` 的子树里（含 `root`）。

### 转移

$$
\text{root} \leftarrow
\begin{cases}
\text{停}, & \text{root}=p \lor \text{root}=q \lor \min(p,q)<\text{root}<\max(p,q)\\
\text{root}.right, & \text{root}<\min(p,q)\\
\text{root}.left, & \text{root}>\max(p,q)
\end{cases}
$$

### 复杂度

只沿一条链走，`O(h)` 时间、`O(1)` 额外空间。BST 退化成链时是 `O(n)`。

### 易错点

- 循环条件写成 `root.val < min || root.val > max` 会漏掉「正好等于 p 或 q」的出口，走进空指针。
- 严格不等号：本题无重复值，用 `<`/`>` 就够；若允许重复值，得改成 `<=`/`>=` 并想清楚谁是答案。
- 别忘了 `min/max` 要在循环里每次重算（本题 p、q 固定，其实可以提到循环外，原 java 写在里面只是图省事）。

---

## 三、Code03：路径总和 II

### 题目描述

给二叉树根节点和目标和 `aim`，找出**所有从根到叶**路径，使路径上节点值之和等于 `aim`。返回这些路径（顺序任意）。

路径必须从根出发、到叶子结束，不能中途停。

### 思路推导（保留原作者顺序）

原作者用「带路径的深度优先 + 回溯」：

> 叶节点：`if (cur.val + sum == aim)` → `path.add(cur.val)`，copy 一份进答案，再把 `cur.val` 删掉

关键点：`sum` 传进来时是**不含当前节点**的前缀和，所以判断时要用 `cur.val + sum == aim`。命中后先把当前值放进 `path` 再复制，复制完立刻 `remove` 掉——因为这条路径还要退回父节点去试另一支。

> 不是叶节点：`path.add(cur.val)`，有左孩子就往左递归、有右孩子就往右递归，递归时把 `sum + cur.val` 传下去，最后 `path.remove(path.size()-1)`

`path` 是全局共享的一个 `ArrayList`（C++ 里是 `vector<int>&`），递归进出时成对地 `add/remove`，这就是回溯。**只在一处 add、一处在出口 remove**，不会漏也不会多。

`copy` 单独抽成一个方法，是因为答案需要的是「当时那一刻的快照」；如果直接把 `path` 的引用塞进 `ans`，后面回溯全改没了。

### 状态定义

`f(cur, aim, sum, path, ans)`：
- `cur`：当前节点；
- `sum`：从根到 `cur` 的父节点这一段的路径和（不含 `cur`）；
- `path`：从根到 `cur` 的父节点的节点序列（不含 `cur`）。

### 转移

叶子：`sum + cur.val == aim` 则把 `path + [cur.val]` 的一份拷贝加入 `ans`。
非叶子：`path.push(cur.val)`，对存在的每个孩子递归 `f(child, aim, sum + cur.val, ...)`，最后 `path.pop()`。

### 复杂度

每个节点访问一次，`O(n)`；但每条命中路径都要复制一份长度 `O(h)` 的数组，答案条数最多 `O(n)` 量级，总代价 `O(n·h)`，最坏 `O(n²)`。额外空间 `O(h)`（不算答案）。

### 易错点

- `sum` 的含义搞混：传的是「不含当前节点」，判断时才加 `cur.val`。
- 忘了 `pop_back`，`path` 会一路膨胀。
- 只在叶子判断，不能在中间节点判断（例如 `aim = 0` 时中间节点也可能凑出 0，但那不是合法路径）。
- `copy` 必须先复制再返回；C++ 里 `ans.push_back(path)` 天然是值拷贝，但别写成 `ans.push_back(std::move(path))`。

---

## 四、Code04：平衡二叉树

### 题目描述

判断一棵树是否「每个节点的左右子树高度差都不超过 1」（本题的平衡定义就是这一条，不要求 AVL 那种严格平衡因子）。

### 思路推导（保留原作者顺序）

原作者的写法是「高度函数 + 全局标记」：

> balance是全局变量，所有调用过程共享
> 所以每次判断开始时，设置为true

因为 `isBalanced` 可能被多次调用，全局 `balance` 必须在入口重置，否则上一次的 `false` 会污染这一次。

> 一旦发现不平衡，返回什么高度已经不重要了

`height` 的第一行是 `if (!balance || cur == null) return 0;`——一旦标记为假，整棵子树直接返回 0，不再往下算。这是**提前短路**：答案已经确定为 `false`，剩下的高度没有任何意义。

正常路径上，`lh = height(left)`、`rh = height(right)`，若 `|lh - rh| > 1` 就把 `balance` 置假，然后返回 `max(lh, rh) + 1`。

为什么「返回错误的高度」不影响正确性：因为一旦 `balance = false`，所有上层调用都会在入口直接返回 0，不会再拿这些高度去比较；而唯一的出口 `isBalanced` 只看 `balance` 这个布尔值。**用全局标记把「提前失败」和「算高度」两件事解耦**，是这题最省事的写法。

对比常见的两种做法：
1. 先写 `height` 再对每个节点调一次 `height`：`O(n²)`；
2. 返回 `-1` 表示不平衡、否则返回高度：`O(n)`，但要处理返回值的歧义。

原作者的全局变量写法也是 `O(n)`，而且不用区分「0 是空树还是失败」。

### 状态定义

`height(cur)` 返回以 `cur` 为根的子树高度；全局 `balance` 表示「到目前为止是否仍然平衡」。

### 转移

```
height(null) = 0
height(cur): 若 !balance 立即返回 0
             lh = height(left), rh = height(right)
             若 |lh-rh| > 1 → balance = false
             return max(lh, rh) + 1
```

### 复杂度

每个节点至多真正计算一次高度，`O(n)`；递归栈 `O(h)`。

### 易错点

- 忘记在 `isBalanced` 开头重置 `balance`。
- 判据写成 `>= 1` 而不是 `> 1`（差 1 是允许的）。
- 用 `Math.abs(lh - rh)`，不要自己写 `lh - rh > 1 || rh - lh > 1` 时漏一边。
- 空树算平衡。

---

## 五、Code05：验证二叉搜索树

### 题目描述

判断一棵树是否为 BST（左子树所有值严格小于根，右子树所有值严格大于根，即中序严格递增）。允许节点值为 `int` 范围，包括 `INT_MIN` / `INT_MAX`。

### 思路推导（保留原作者顺序）

原作者给了两个版本，注释里都写着「提交时改名为 isValidBST」。

**版本一：中序遍历的迭代写法**

用显式栈做「左 → 根 → 右」的中序，落一个 `pre` 记住上一个弹出来的节点：

```
if (pre != null && pre.val >= head.val) return false;
pre = head;
```

BST 的中序序列严格递增，所以只要出现 `pre.val >= head.val` 就说明不是 BST。用 `>=` 而不是 `>` 是因为重复值也不允许（本题定义是严格的）。

迭代写法的好处是**不用传上下界参数**，也不会踩 `int` 边界；坏处是要自己维护栈，`MAXN = 10001` 是题目数据范围（10^4 个节点）给的。

**版本二：递归汇总子树的 min / max**

递归函数返回「这棵子树是否合法」，同时把子树的 `min`、`max` 写到两个全局变量里：

```java
boolean lok = isValidBST2(head.left);
long lmin = min;
long lmax = max;
boolean rok = isValidBST2(head.right);
long rmin = min;
long rmax = max;
min = Math.min(Math.min(lmin, rmin), head.val);
max = Math.max(Math.max(lmax, rmax), head.val);
return lok && rok && lmax < head.val && head.val < rmin;
```

这里有两个必须讲清的点：

1. **为什么要把 `lmin/lmax` 先存下来**：左递归返回后，`min/max` 描述的是左子树；右递归一跑，全局变量就被右子树覆盖了。所以必须在两次递归之间把左子树的结论抄走，右子树返回后再抄一次。
2. **空树时把 `min` 设成 `Long.MAX_VALUE`、`max` 设成 `Long.MIN_VALUE`**：这样空子树在比较 `lmax < head.val`（左空）或 `head.val < rmin`（右空）时永远成立，不需要额外判空。这也是**必须用 `long` 而不是 `int`** 的原因——`int` 没有比 `INT_MIN` 更小的哨兵。

判据 `lmax < head.val && head.val < rmin` 的意思是：左子树的最大值小于根、右子树的最小值大于根。配合 `lok && rok`，等价于整棵树的中序严格递增。

### 状态定义

- 版本一：`pre` = 中序前一个节点，栈存「还没访问根的左链」。
- 版本二：`isValidBST2(head)` 返回子树是否合法；全局 `min/max` = 该子树的**最小值/最大值**。

### 转移

版本一（中序）：
```
head 非空 → 压栈，head = head.left
head 为空 → 弹栈得 head，与 pre 比较，pre = head，head = head.right
```

版本二：
```
空树 → min=+∞, max=-∞, 返回 true
否则 → 左递归取 lmin/lmax，右递归取 rmin/rmax，
       min = min(lmin, rmin, head.val), max = max(lmax, rmax, head.val)
       返回 lok && rok && lmax < head.val && head.val < rmin
```

### 复杂度

两版都是 `O(n)` 时间；版本一额外栈 `O(h)`，版本二递归栈 `O(h)`。数据范围 10^4，链状树最深 10^4 层，C++ 侧实测（见验证小节）不爆栈。

### 易错点

- **只比较父子**（`left.val < root.val < right.val`）是错的：反例 `[5,1,4,null,null,3,6]` 中 3 在 5 的左子树的右边，父子都满足但整体不合法。
- 版本二里 `lmin/lmax` 不先存下来，直接读全局 `min/max`，结果会被右子树污染。
- 用 `int` 存哨兵，`INT_MIN` 节点会被误判。
- 严格不等号：`pre.val >= head.val` 就非法（重复值也不行）。

---

## 六、Code06：修剪二叉搜索树

### 题目描述

给 BST 和区间 `[low, high]`，只保留值在区间内的节点，返回修剪后的新根。要求结果仍然是合法 BST。

### 思路推导（保留原作者顺序）

原作者的注释只有 4 行，但每一行都对应一种结构性的判断：

> `if (cur.val < low) return trimBST(cur.right, low, high);`

`cur` 太小，**整棵左子树都更小**（BST 性质），所以左子树可以整个扔掉，答案只可能在右子树里。注意这里是 `return`，不是 `cur.right = ...`——因为 `cur` 自己也不要了，它原来的位置会被右子树修剪后的根顶替。

> `if (cur.val > high) return trimBST(cur.left, low, high);`

对称：`cur` 太大，右子树全废，只剩左子树。

> `// cur在范围中` → 两边都递归修，`return cur`

`cur` 自己要保留，只需要把左右孩子换成「修剪后的孩子」。

这三条分支的差别，就是**「当前节点被删掉时，它的位置由谁顶替」**：删掉时由某一侧子树的根顶替（整棵子树提升一层），保留时结构不动。

### 状态定义

`trimBST(cur, low, high)` 返回「以 `cur` 为根的子树修剪后的新根」，返回 `nullptr` 表示这棵子树被剪空。

### 转移

$$
\text{trim}(u)=
\begin{cases}
\varnothing, & u=\varnothing\\
\text{trim}(u_R), & u.val<low\\
\text{trim}(u_L), & u.val>high\\
u\ (u_L\leftarrow\text{trim}(u_L),\ u_R\leftarrow\text{trim}(u_R)), & \text{otherwise}
\end{cases}
$$

### 复杂度

每个节点访问一次，`O(n)`；递归栈 `O(h)`。

### 易错点

- 前两种分支写成 `cur.right = trimBST(...); return cur;` —— 那样 `cur` 会留在树上，违反「值必须落在区间内」。
- 前两种分支只往下走一侧，不要两边都递归（另一侧必然全越界）。
- 修剪后的树可能为空（区间和所有值都不相交），要能正确返回 `nullptr`。
- 返回值是「新根」，不能假设还是原来的 `root`。

---

## 七、Code07：打家劫舍 III

### 题目描述

二叉树上的打家劫舍：每个节点有一定金额，**偷了某个节点就不能偷它的直接父子**，求能偷到的最大总额。

### 思路推导（保留原作者顺序）

原作者的注释点明了两个全局量的语义：

> 全局变量，完成了X子树的遍历，返回之后
> yes变成，X子树在偷头节点的情况下，最大的收益

> 全局变量，完成了X子树的遍历，返回之后
> no变成，X子树在不偷头节点的情况下，最大的收益

`f(root)` 不返回值，靠全局 `yes/no` 把两个状态带出来。核心代码：

```java
int y = root.val;
int n = 0;
f(root.left);
y += no;                 // 偷了 root，左孩子一定不能偷
n += Math.max(yes, no);  // 不偷 root，左孩子偷不偷都行
f(root.right);
y += no;
n += Math.max(yes, no);
yes = y;
no = n;
```

为什么两行 `y += no` 能合在一起：`f(root.left)` 返回后 `no` 是左子树「不偷左孩子」的收益，加进 `y`；`f(root.right)` 返回后 `no` 又变成右子树的，再加一次。`y` 的初值是 `root.val`，所以 `y` 最终 = 偷 `root` + 左右孩子都不偷。全程没有引入临时变量，靠「用完立刻加」省掉两个中间量。

`n` 则是「不偷 `root`」：每个孩子可以偷也可以不偷，取 `max(yes, no)` 后累加。

空节点是递归出口：`yes = 0; no = 0;`——空树偷不偷都是 0。

最后 `return Math.max(yes, no)`，根节点偷与不偷取大者。

### 状态定义

`f(u)` 处理完 `u` 子树后：
- `yes` = `u` 子树在**偷 `u`** 的前提下的最大收益；
- `no` = `u` 子树在**不偷 `u`** 的前提下的最大收益。

### 转移

$$
\begin{aligned}
yes(u) &= u.val + no(u_L) + no(u_R)\\
no(u) &= \max(yes(u_L),no(u_L)) + \max(yes(u_R),no(u_R))\\
yes(\varnothing) &= no(\varnothing) = 0
\end{aligned}
$$

### 复杂度

每个节点一次，`O(n)`；递归栈 `O(h)`。

### 易错点

- `y += no` 写成 `y += Math.max(yes, no)`：偷了 `root` 就绝对不能偷孩子。
- 两次 `f(child)` 之间没有及时把 `no` 累加，会被后一次覆盖。
- 递归函数「不返回值、只用全局」的写法要求**不能中途 return**（除了空节点），否则 `yes/no` 会是脏值。
- 金额是正数时答案至少为 0；若题目允许负数，`no` 的初值 0 仍正确（不偷就是 0）。

---

## C++ 移植要点

1. **`long` 不是 64 位**。`Code05` 的 `min/max` 在原 java 里是 `long`（64 位），MinGW 的 `long` 只有 32 位，直接照抄会让 `Long.MIN_VALUE` 变成 0 附近的数、哨兵失效。C++ 里必须用 `long long` + `LLONG_MIN/LLONG_MAX`，这一点在文件里有注释标注。
2. **类内静态变量用 `inline static`**（C++17）。`balance`、`min`、`max`、`r`、`stack`、`yes`、`no` 原来是 `public static` 字段，C++ 里若写成普通 `static` 成员要在类外再定义一次，用 `inline static` 可以直接在类内初始化，不需要额外定义。
3. **`TreeNode` 嵌套进外层 struct**。原 java 每个文件都有个同名 `public static class TreeNode`；C++ 里如果都放全局，`tests.cpp` 一次 include 七个文件就会重定义。嵌进各自的 struct 后全名唯一，方法签名里写 `TreeNode*` 也不变。
4. **`null` → `nullptr`**，`Math.abs/min/max` → `std::abs/std::min/std::max`。注意 `Code05` 的成员变量就叫 `min`、`max`，函数内必须写 `std::min` 限定，否则会被成员名挡住（本文件已全部限定）。
5. **`ArrayList` → `vector`**。`path.remove(path.size()-1)` 对应 `path.pop_back()`；`copy` 里手写的 for 循环复制，在 C++ 里 `ans.push_back(path)` 就是值拷贝，语义一致。
6. **`List<List<Integer>>` → `vector<vector<int>>`**，判等/排序直接用 `==` 和 `sort`（`vector` 有字典序比较）。
7. **递归深度**。数据范围 10^4，链状树递归 10^4 层。MinGW 默认栈下实测两个 `isValidBST` 版本、LCA、打家劫舍都能跑 10^4 深度不崩（见下节），但再大就得改迭代。
8. **main 用 `#ifndef NO_MAIN` 包住**。原题没有 main，这里补的只是演示；`tests.cpp` 用 `#define NO_MAIN` 关掉，避免多重定义。

## 正确性验证

`tests.cpp` 里 7 组测试都跑通了，输出 `all pass`：

| 测试 | 对拍方式 | 规模 |
| --- | --- | --- |
| Code01 LCA | 建父指针表，分别收集 p 的祖先集合，从 q 往上走第一个命中者即期望值 | 2000 组随机树（n≤9）+ 5000 深单链 |
| Code02 BST-LCA | 同上（父指针暴力），树用随机插入顺序建 BST | 1500 组（n≤30）+ 5000 深单链 |
| Code03 PathSumII | 独立 DFS 收集所有根到叶路径，直接比较排序后的路径集合 | 1500 组（n≤12，值含负数）+ 3000 深链「恰一条」与「差一凑不出」 |
| Code04 Balanced | `heightBrute` + `balancedBrute` 的 `O(n²)` 暴力 | 2000 组（n≤12，true 746 / false 1254）+ 5000 深链应 false + 4095 节点完全二叉树应 true |
| Code05 ValidateBST | 中序序列是否严格递增（独立递归），两个版本都比 | 2000 组（n≤12，含重复值、`INT_MIN/INT_MAX`）+ 10000 节点递增链两版都应 true，链中改出一个重复值两版都应 false |
| Code06 TrimBST | 结果 = 「值在区间内的节点，父亲取最近的也在区间内的祖先」，比较完整边集（父亲值, 孩子值, 左右）+ 根 + 中序递增 | 1500 组（n≤20，随机 `[low,high]`）+ 10000 链只留 `[5000,5099]` 应剩 100 个 |
| Code07 HouseRobberIII | n≤12 时枚举全部 2^n 个节点子集，筛掉「父子同选」取最大权和 | 800 组 + 5000 深链用「路径最大权独立集」迭代 DP 交叉验证 |

另外每个 cpp 的演示 main 都单独跑过（`g++ -std=c++17 -O2 -Wall`，0 error / 0 warning）：

```
Code01 → 5      Code02 → 2      Code03 → 5 4 11 2 / 5 8 4 5
Code04 → true   Code05 → true true
Code06 → 1      Code07 → 7
```

## 本集小结

这七道题看起来杂，其实就三件事：

1. **递归返回值携带信息**。`Code01` 的返回值编码了「找到几个」，`Code04` 用全局 `balance` 编码「是否已失败」，`Code05` 用全局 `min/max` 编码「子树的值域」，`Code07` 用 `yes/no` 编码两个决策分支。想清楚「一次调用要向上交什么」，代码就只剩几行。
2. **利用树本身的性质剪枝**。BST 的 LCA 只走一条路（`O(h)` 而非 `O(n)`），验证 BST 用中序/值域，修剪 BST 删节点时只往一侧递归——这些都是「有序 ⇒ 只走一边」。
3. **回溯与结构修改的边界**。`Code03` 的 `path` 进出必须成对，`Code06` 的节点被删时「位置由谁顶替」必须分清 `return` 还是赋值。

C++ 侧真正的坑不在算法，而在 **`long` 的宽度**（`Code05`）和**同名 `TreeNode` 的冲突**（七个文件共用一次 include 时）——这两点都在文件里做了处理并写了注释。