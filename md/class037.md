# 037【必备】二叉树高频题目-下-不含树型dp

> 视频：[算法讲解037（B站 · 左程云）](https://www.bilibili.com/video/BV1194y16727)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：7 道二叉树题，全是 LeetCode 原题，没有一道要自己读输入。它们练的是同一件事——**递归函数的返回值（或沿途改的全局变量）里带着「子树的结论」，父节点只负责把左右两个结论拼起来**。这一集不碰树型 dp：那是「必备 · 动态规划」大章节的内容；换根 dp 和 AVL 的左旋右旋，则放到「扩展」课程里（PPT 第 1 页原话）。

**先学什么**：PPT 第 1 页标注的前置是「讲解013-队列用数组实现、讲解017~018-二叉树入门内容」，即 [013 队列和栈-链表、数组实现](../notes/class013.html)、[017 二叉树及其三种序的递归实现](../notes/class017.html)、[018 二叉树遍历的非递归实现和复杂度分析](../notes/class018.html)。上一集 [036 二叉树高频题目-上-不含树型dp](../notes/class036.html) 是这一集的前半，本集接着往下做。

**PPT 压成的三句话**（决定了 7 道题的分组）：

| 原话要点 | 本集对应 |
| --- | --- |
| 这一期和上一期只讲二叉树高频题，**不含树型 dp** | 全 7 题都是纯递归，没有「子树返回值 + 全局答案」之外的 dp 味道 |
| 树型 dp 放到【必备】动态规划大章节；换根 dp 放到【扩展】动态规划大章节 | Code07 打家劫舍 III 是本集最接近树型 dp 的一题，但只用后序带两个状态，不建转移表 |
| AVL 树的实现、左旋右旋放到【扩展】课程里讲 | 本集不涉及平衡调整，Code04 只判平衡 |

## 题目目录

- [二叉树的最近公共祖先（LeetCode 236）](#p1)
- [二叉搜索树的最近公共祖先（LeetCode 235）](#p2)
- [路径总和 II（LeetCode 113）](#p3)
- [平衡二叉树（LeetCode 110）](#p4)
- [验证二叉搜索树（LeetCode 98，两版）](#p5)
- [修剪二叉搜索树（LeetCode 669）](#p6)
- [打家劫舍 III（LeetCode 337）](#p7)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_LowestCommonAncestor.cpp](../cpp/class037/Code01_LowestCommonAncestor.cpp) | [LeetCode 236](https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-tree/) | `lowestCommonAncestor(root, p, q)` |
| [Code02_LowestCommonAncestorBinarySearch.cpp](../cpp/class037/Code02_LowestCommonAncestorBinarySearch.cpp) | [LeetCode 235](https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-search-tree/) | 同上，BST 版 |
| [Code03_PathSumII.cpp](../cpp/class037/Code03_PathSumII.cpp) | [LeetCode 113](https://leetcode.cn/problems/path-sum-ii/) | `pathSum(root, aim)` |
| [Code04_BalancedBinaryTree.cpp](../cpp/class037/Code04_BalancedBinaryTree.cpp) | [LeetCode 110](https://leetcode.cn/problems/balanced-binary-tree/) | `isBalanced(root)` |
| [Code05_ValidateBinarySearchTree.cpp](../cpp/class037/Code05_ValidateBinarySearchTree.cpp) | [LeetCode 98](https://leetcode.cn/problems/validate-binary-search-tree/) | `isValidBST1/2` |
| [Code06_TrimBinarySearchTree.cpp](../cpp/class037/Code06_TrimBinarySearchTree.cpp) | [LeetCode 669](https://leetcode.cn/problems/trim-a-binary-search-tree/) | `trimBST(cur, low, high)` |
| [Code07_HouseRobberIII.cpp](../cpp/class037/Code07_HouseRobberIII.cpp) | [LeetCode 337](https://leetcode.cn/problems/house-robber-iii/) | `rob(root)` |
| [tests.cpp](../cpp/class037/tests.cpp) | — | `#define NO_MAIN` 后 include 全部，7 组对拍 |

---

## 一、Code01：二叉树的最近公共祖先（LeetCode 236）

**关键观察**：p、q 在 `root` 这棵树里的位置只有三种：都在左子树、都在右子树、**分居两侧（或者其中一个就是 root 自己）**。前两种答案在那一侧，第三种答案就是 root。

**关键一步**（返回值同时表达「找到的节点」和「答案是它」）：

```cpp
if (root == nullptr || root == p || root == q) return root;   // 空 / 撞上目标
TreeNode* l = lowestCommonAncestor(root->left, p, q);
TreeNode* r = lowestCommonAncestor(root->right, p, q);
if (l != nullptr && r != nullptr) return root;                // 一边一个 → 自己是答案
return l != nullptr ? l : r;
```

**状态与不变量**：函数返回值的含义固定为「`root` 子树里，p 和 q 的最近公共祖先；如果只找到其中一个，就返回找到的那个；都没有则返回 `nullptr`」。**撞上 p 或 q 就直接 return，不再往下找**——因为再往下不可能有更近的公共祖先。

**为什么不需要「找到几个」的计数**：走到叶子回溯时，只有「一边空一边非空」和「两边都非空」两种有效局面，返回值已经把信息带全了。这是这道题最容易被写复杂的地方。

**边界与易错**：`p` 和 `q` 保证在树里（题面约定），所以不用处理「找不到」。自己写测试时如果乱传节点，会返回 `nullptr`。

**自测**：LeetCode 样例 1 的树 `[3,5,1,6,2,0,8,null,null,7,4]`，查 `p = 5`、`q = 4`，应输出 `5`（本次已运行，输出 `5`）。建议自测：`p = 5`、`q = 6` 应输出 `5`——**抓「撞上 p 就返回、忘了 p 可能是祖先」这种错**（写成先往下找完再判会多绕一层，逻辑对但返回错节点）。

**复杂度**：时间 `O(n)`（每个节点最多访问一次），空间 `O(h)` 递归栈，`h` 为树高。

---

## 二、Code02：二叉搜索树的最近公共祖先（LeetCode 235）

**关键观察**：普通树要用后序「等到左右都报信」，BST 有值域，可以**从上往下一条路走到底**：p、q 一定一左一右（或其中一个是当前节点）的那个节点，就是答案。

**关键一步**（一个 while，不需要递归）：

```cpp
while (root->val != p->val && root->val != q->val) {
    if (min(p->val, q->val) < root->val && root->val < max(p->val, q->val)) break;
    root = root->val < min(p->val, q->val) ? root->right : root->left;
}
return root;
```

**状态与不变量**：循环开始时，答案一定在 `root` 子树里。三种走法互斥：等于 p 或 q 直接停（这个节点就是答案）；值夹在两者中间就停（分居两侧）；否则整体落到一侧，往那一侧走。

**边界与易错**：p、q 谁大谁小不一定，所以**每次都要 `min/max`，不能默认 `p->val < q->val`**。另外注意和 Code01 的区别：这题不能直接套 Code01 的后序写法——能套，但会白跑另一侧，浪费 `O(n)`。

**自测**：LeetCode 样例 `[6,2,8,0,4,7,9,null,null,3,5]`，查 `p = 2`、`q = 5`，应输出 `2`（本次已运行，输出 `2`）。这里 `2` 本身就是 p，能抓到「先把两个都找到再算」的多余逻辑。

**复杂度**：时间 `O(h)`，空间 `O(1)`（迭代，没有递归栈）。

---

## 三、Code03：路径总和 II（LeetCode 113）

**关键观察**：这是本集第一道**带路径**的递归。路径用「一个 `vector` 加加减减」维护，答案必须是路径的**副本**——不能把同一个 `path` 的引用塞进答案数组。

**关键一步**（加 → 递归 → 撤，撤必须覆盖两条分支）：

```cpp
if (cur->left == nullptr && cur->right == nullptr) {          // 只认叶子
    if (cur->val + sum == aim) {
        path.push_back(cur->val);
        ans.push_back(path);                                  // 复制一份
        path.pop_back();
    }
} else {
    path.push_back(cur->val);
    if (cur->left)  f(cur->left,  aim, sum + cur->val, path, ans);
    if (cur->right) f(cur->right, aim, sum + cur->val, path, ans);
    path.pop_back();
}
```

**状态与不变量**：进入 `f(cur, ..., sum, path)` 时，`path` 里放的正好是「从根到 `cur` 的父亲」这条链，`sum` 是这条链的节点和。所以叶节点要判的是 `sum + cur->val == aim`，子节点调用时传的是 `sum + cur->val`。

**边界与易错**：① 必须**到叶子**才收答案，路径中途相等不能收；② `ans.push_back(path)` 是深拷贝，C++ 的 `vector` 拷贝构造天然做到，Java 里必须手写 `new ArrayList<>(path)`；③ 两个 `if` 都走完之后再 `pop_back`，不要在中间撤——撤早了兄弟分支的路径就断了。

**自测**：LeetCode 样例 `[5,4,8,11,null,13,4,7,2,null,null,5,1]`，`aim = 22`，应输出两条 `5 4 11 2` 和 `5 8 4 5`（本次已运行，输出正是这两行）。能抓到「收到非叶子路径」和「没复制、答案全变成最后一条路径」两种错。

**复杂度**：时间 `O(n²)` 最坏（每个叶子复制一条长 `O(n)` 的路径；路径总长 `O(n·h)`），空间 `O(h)` 递归栈 + 答案。

---

## 四、Code04：平衡二叉树（LeetCode 110）

**关键观察**：判平衡要在每个节点上比较左右子树高度，天然是**后序**：先拿到两个子树的高度，再判断、再往上报高度。朴素写法会对每个节点重复求高度，变成 `O(n²)`。

**关键一步**（全局标记 + 剪枝）：

```cpp
static int height(TreeNode* cur) {
    if (!balance || cur == nullptr) return 0;   // 已经不平衡，高度无所谓了
    int lh = height(cur->left), rh = height(cur->right);
    if (std::abs(lh - rh) > 1) balance = false;
    return std::max(lh, rh) + 1;
}
```

**状态与不变量**：`balance` 是「所有调用共享的答案」，`isBalanced` 每次进来**先重置成 `true`**，否则同一进程里第二次调用会带着上一次的 `false`。`height` 一旦发现 `balance == false` 立刻返回 0，剪掉剩余子树——这才是 `O(n)`。

**边界与易错**：① `inline static bool balance` 是类内定义（C++17），不用类外再定义一遍；② 空树返回 `true`；③ 判断条件是 `> 1` 不是 `>= 1`，高度差恰好 1 是平衡的。

**自测**：`[3,9,20,null,null,15,7]` 应输出 `true`（本次已运行，输出 `true`）。建议自测：`[1,2,2,3,3,null,null,4,4]` 应输出 `false`——抓「忘了重置 `balance`」和「判断写成 `>= 1`」。

**复杂度**：时间 `O(n)`，空间 `O(h)`。

---

## 五、Code05：验证二叉搜索树（LeetCode 98）——两版

**关键观察**：BST 的定义是**严格**的「左子树全部小于根、右子树全部大于根」。只比较父子两代是错的——孙子可能拐回区间外。

**为什么有两版**：

1. **中序版** `isValidBST1`：BST 的中序遍历严格递增。用数组手写栈做非递归中序，弹栈时和 `pre` 比较，`pre->val >= head->val` 直接 `false`。不用递归，省栈帧，适合深链。
2. **递归汇总版** `isValidBST2`：后序返回「子树的 min/max」，父节点判 `lmax < head->val && head->val < rmin`。两个全局 `min/max` 在函数返回时被写成该子树的极值，所以进入右子树前必须先把左子树的 `lmin/lmax` **存下来**，否则被右子树的递归覆盖。

**关键一步**（先存左、再存右、最后合）：

```cpp
bool lok = isValidBST2(head->left);
long long lmin = min, lmax = max;        // 左子树的极值，必须留住
bool rok = isValidBST2(head->right);
long long rmin = min, rmax = max;
return lok && rok && lmax < head->val && head->val < rmin;
```

**状态与不变量**：`isValidBST1` 里 `pre` 恒为「中序序列里上一个节点」；`isValidBST2` 里 `min/max` 恒为「刚返回的那棵子树的极值」，空节点时置成 `LLONG_MAX/LLONG_MIN` 让比较自然成立。

**边界与易错**：① 节点值可能取到 `INT_MIN/INT_MAX`，所以极值要用 64 位——**Java 的 `long` 是 64 位，C++ MinGW 的 `long` 只有 32 位，必须写 `long long`**；② 必须是严格递增，`>=` 就错（有重复值不是 BST）；③ `isValidBST1` 每次调用要把 `r = 0`；④ 手写栈数组要够大（题面节点数最多约 1e4，这里开 `10001`）。

**自测**：`[2,1,3]` 两版都应输出 `true`（本次已运行，输出两行 `true`）。建议自测：`[5,1,4,null,null,3,6]` 应输出 `false`——抓「只比父子」这个最典型的错。

**复杂度**：两版都是时间 `O(n)`；`isValidBST1` 空间 `O(n)` 的显式栈数组，`isValidBST2` 空间 `O(h)` 递归栈。

---

## 六、Code06：修剪二叉搜索树（LeetCode 669）

**关键观察**：节点 `< low` 时，它的**整棵左子树**都更小，全部要删；但它右子树里可能有合法节点，所以不能简单返回 `nullptr`，而要**继续往右修剪**，把修剪结果直接顶上来当返回值。

**关键一步**：

```cpp
if (cur->val < low)  return trimBST(cur->right, low, high);   // 左子树整体不要，右子树可能还有救
if (cur->val > high) return trimBST(cur->left,  low, high);
cur->left  = trimBST(cur->left,  low, high);
cur->right = trimBST(cur->right, low, high);
return cur;
```

**状态与不变量**：返回值恒为「`cur` 子树修剪后（可能换根）的新根」。合法节点必须把两个孩子的修剪结果**接回自己身上**，这一步漏了就等于只删了根没删干净。

**边界与易错**：① 越界节点那里是 `return`，不是「置空再返回父节点」——被提上来的子树要接到原来的位置上；② 空树返回 `nullptr`；③ 区间是闭区间 `[low, high]`。

**自测**：`[1,0,2]`，`low = 1`、`high = 2`，应输出 `1`（本次已运行，输出 `1`）。建议自测：`[3,0,4,null,2,null,null,1]`、`low = 1`、`high = 3`，应为 `[3,2,null,1]`——抓「越界节点的子树没接上」。

**复杂度**：时间 `O(n)`（每个节点最多访问一次，被整棵剪掉的子树不进入），空间 `O(h)`。

---

## 七、Code07：打家劫舍 III（LeetCode 337）

**关键观察**：树上相邻（父子）不能同时偷。对每个节点只关心两件事：**偷它**时子树的最大收益、**不偷它**时子树的最大收益。两个数都从孩子处后序汇上来。

**关键一步**（注意 `f(left)` 之后 `yes/no` 已经是左子树的结论）：

```cpp
int y = root->val, n = 0;
f(root->left);
y += no;                  // 偷 root → 左孩子只能不偷
n += std::max(yes, no);   // 不偷 root → 左孩子偷不偷都行
f(root->right);
y += no;
n += std::max(yes, no);
yes = y; no = n;          // 最后再写回全局，中间不能覆盖
```

**状态与不变量**：`f(x)` 返回后，全局 `yes` = 「以 x 为根的子树，偷 x 的最大收益」，`no` = 「不偷 x 的最大收益」。空节点两者都置 0。

**边界与易错**：① 累加顺序不能乱——`f(left)` 之后再读 `yes/no` 才是左孩子的值；② `y`、`n` 必须用局部变量攒，最后一次性写回 `yes/no`，中途写回会污染右子树的读取；③ 空节点要显式置 0，否则带着上一棵子树的值。

**自测**：`[3,2,3,null,3,null,1]` 应输出 `7`（本次已运行，输出 `7`，偷 3+3+1）。建议自测：只有一条左链 `[4,1,null,2,null,3]` 应输出 `7`（4+3）——抓「父子同偷」和「全局变量没清零」。

**复杂度**：时间 `O(n)`（每个节点一次后序），空间 `O(h)`。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `TreeNode` 放哪 | 原 Java 是 `public static class TreeNode`；C++ 里嵌进外层 `struct`，写成 `Code01_...::TreeNode`，否则 `tests.cpp` 同时 include 7 个 cpp 会重名冲突 |
| 类内静态变量 | `public static boolean balance` → `inline static bool balance = true;`（C++17 类内定义，不用再写一次类外定义） |
| `long` 的宽度 | Java `long` 64 位；MinGW 的 `long` 是 32 位。Code05 的 `min/max` 必须写 `long long`，否则 `INT_MIN/INT_MAX` 一类值直接判错 |
| `null` | → `nullptr`；`TreeNode*` 的判空写 `cur == nullptr` |
| 数组栈 | `TreeNode[] stack = new TreeNode[MAXN]` → `inline static TreeNode* stack[10001];`，`r` 当栈顶指针 |
| 返回集合 | `List<List<Integer>>` → `vector<vector<int>>`；`ans.add(new ArrayList<>(path))` → `ans.push_back(path)`（自动深拷贝） |
| 递归深度 | 本集测试含 5000~10000 节点的单链，编译要加 `"-Wl,--stack,268435456"`，否则 Windows 默认 1MB 栈直接崩 |
| 演示入口 | 原 Java 只有 LeetCode 方法没有 `main`；本项目的 `main` 全包在 `#ifndef NO_MAIN` 里，测试文件 `#define NO_MAIN` 后 include |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：7 个 cpp 逐个 `g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456"`，全部 exit 0，**0 error、0 warning**；`tests.cpp` 同参数编译同样 0 error、0 warning。
- demo main 本次实跑（真实输出，原样抄录）：
  - Code01（查 5 与 4）→ `5`
  - Code02（查 2 与 5）→ `2`
  - Code03（aim = 22）→ 两行：`5 4 11 2`、`5 8 4 5`
  - Code04（`[3,9,20,null,null,15,7]`）→ `true`
  - Code05（`[2,1,3]`，两版各一行）→ `true`、`true`
  - Code06（`[1,0,2]`，low 1 high 2）→ `1`
  - Code07（`[3,2,3,null,3,null,1]`）→ `7`
- `tests.cpp` 本次实跑输出：
  ```
  Code01 LCA 对拍 2000 组 + 单链边界 ok
  Code02 BST-LCA 对拍 1500 组 + 单链边界 ok
  Code03 PathSumII 对拍 1500 组 + 深链边界 ok
  Code04 Balanced 对拍 2000 组（true 746 / false 1254）+ 边界 ok
  Code05 ValidateBST 对拍 2000 组（合法 388 / 非法 1612）+ 10000 节点边界 ok
  Code06 TrimBST 对拍 1500 组（非空 1052）+ 10000 链边界 ok
  Code07 HouseRobberIII 对拍 800 组（子集暴力）+ 5000 链 DP 交叉验证 ok
  all pass
  ```
  检查方式是每题另写一份独立答案（父指针暴力、暴力枚举路径、`O(n²)` 逐点求高、独立中序取数组判增、递归重建后边集比对、子集枚举 + 迭代 DP），小数据随机对拍，再加单链/满二叉树/重复值/`INT_MIN`、`INT_MAX` 这类边界。
- 数据范围按题面录入（236/235 节点数约 1e5、113 不超过 5000、98 与 669、337 不超过 1e4），**未逐题回原站核对**：待核实。
- 没有改 `cpp/` 下任何文件。

</details>
